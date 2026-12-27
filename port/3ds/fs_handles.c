/* The SD files we hold open (GitHub issue #6).
 *
 * While our title is suspended, the HOME Menu opens its Play Coins file (shared extdata, gamecoin.dat). On a New
 * 3DS that open failed with 0xD860466C (FS module, "out of resource"), and the HOME Menu panics on it. The FS
 * system module serves all programs, and we held 12 to 15 SD files open in it, all the time.
 *
 * So the Makefile wraps libctru's file calls, under newlib's open and fopen and every other user. FSUSER_OpenFile
 * hands out a stand-in handle and keeps the archive, path and flags; the file behind it can be closed at any time
 * between two calls and is opened again by the next one. The position is not FS's business: libctru's SD device and
 * each call here give the offset, and stdio's and file_fdcache.c's buffers stay in our memory.
 *
 *   - plat_fs_suspend closes every file (writable ones flushed first). While suspended a call closes its file again
 *     before it returns: no thread waits for the resume, which could be the thread that has to resume.
 *   - At most FS_RO_LIMIT read-only files are open at once; the least recently used one is closed first. Writable
 *     files (ff7.log, the perf CSV, saves) are only closed by a suspend.
 *   - A read that fails crashes the game. An open that FS refuses closes our other idle read-only files and is tried
 *     again for about 1 s (open_retry). A reopen does so for every error but "not found", a first open only for "out
 *     of resource": the game asks for files that don't exist.
 *   - A reopen never creates a file. One that still fails (file removed, card pulled) fails that call, is logged once
 *     per file and tried again by the next call.
 *   - The archive stays open: libctru's sdmc device keeps its FS_Archive value and cannot be given a new one
 *     without unmounting the device under the open descriptors.
 *
 * Nothing here calls plat_log directly (the log is one of these files): messages wait for plat_fs_poll.
 * tools/fs_handles_test.c tests this file on the host; FS_COUNT counts what is really open. */
#include <3ds.h>
#include <stdio.h>
#include <string.h>

#include "fs_handles.h"
#include "platform.h"

#ifndef FS_RO_LIMIT
#define FS_RO_LIMIT 4
#endif

#define SLOTS 64
#define PATH_BYTES 520
#define NAME_LEN 56
#define STANDIN 0xFD000000u /* kernel handles stay below 0x80000000, pseudo-handles are 0xFFFF8xxx */
#define NOTES 8
#define OPEN_RETRIES 10 /* pauses of 1, 2, 4 ... 512 ms: 1023 ms in all */

typedef struct {
    LightLock io;  /* held around every real call on this file */
    int inited;    /* io is initialised */
    u32 id;        /* the stand-in handle; 0 = the slot is free */
    Handle real;   /* 0 = closed for now */
    FS_Archive archive;
    u32 flags, attributes;
    FS_PathType type;
    u32 path_size;
    u8 path[PATH_BYTES];
    u64 size;      /* read-only files: the size at the open, to notice a file changed during a suspend */
    unsigned epoch; /* the suspends counted when the size was last looked at */
    unsigned stamp;
    int failed;    /* the last reopen failed (and was noted) */
} File;

typedef struct {
    const char *what;
    Result rc;
    char name[NAME_LEN + 1];
} Note;

static File g_file[SLOTS];
static LightLock g_table = 1; /* slots, stamps, notes; a leaf lock: nothing is waited for while it is held */
static unsigned g_clock, g_generation;
static volatile unsigned g_suspends;
static volatile int g_suspended;
static Note g_note[NOTES];
static unsigned g_notes, g_notes_dropped;

Result __real_FSUSER_OpenFile(Handle *out, FS_Archive archive, FS_Path path, u32 openFlags, u32 attributes);
Result __real_FSFILE_Read(Handle handle, u32 *bytesRead, u64 offset, void *buffer, u32 size);
Result __real_FSFILE_Write(Handle handle, u32 *bytesWritten, u64 offset, const void *buffer, u32 size, u32 flags);
Result __real_FSFILE_GetSize(Handle handle, u64 *size);
Result __real_FSFILE_SetSize(Handle handle, u64 size);
Result __real_FSFILE_Flush(Handle handle);
Result __real_FSFILE_Close(Handle handle);

/* The last NAME_LEN characters of an FS path, as ASCII. */
static void path_name(char *out, FS_PathType type, const void *data, u32 size)
{
    char full[PATH_BYTES / 2 + 1];
    unsigned n = 0, i;

    if (type == PATH_ASCII) {
        const char *s = (const char *)data;
        for (i = 0; i < size && s[i] && n < sizeof(full) - 1; i++)
            full[n++] = (s[i] >= 32 && s[i] < 127) ? s[i] : '?';
    } else if (type == PATH_UTF16) {
        const u16 *s = (const u16 *)data;
        for (i = 0; i < size / 2 && s[i] && n < sizeof(full) - 1; i++)
            full[n++] = (s[i] >= 32 && s[i] < 127) ? (char)s[i] : '?';
    }
    full[n] = 0;
    i = n > NAME_LEN ? n - NAME_LEN : 0;
    memcpy(out, full + i, n - i + 1);
}

/* ---- FS_COUNT: what is really open ------------------------------------------------------------- */

#ifdef FS_COUNT
#define MAX_HELD 256
#define RECENCY 10

enum { K_FILE = 1, K_DIR, K_ARCHIVE };

typedef struct {
    u64 handle;
    u8 kind; /* 0 = free */
    char name[NAME_LEN + 1];
} Held;

static LightLock g_count = 1; /* a leaf lock */
static Held g_held[MAX_HELD];
static int g_files, g_peak, g_untracked;
static unsigned g_opens, g_opens_marked;
static unsigned g_reopens;
static u64 g_reopen_ticks, g_reopen_max;
static File *g_order[SLOTS]; /* read-only files, most recently used first (guarded by g_table) */
static unsigned g_order_n, g_recency[RECENCY + 1];

static void held_add(u64 handle, int kind, FS_Path path)
{
    char name[NAME_LEN + 1];
    int i;

    path_name(name, path.type, path.data, path.size);
    LightLock_Lock(&g_count);
    for (i = 0; i < MAX_HELD && g_held[i].kind; i++)
        ;
    if (i == MAX_HELD) {
        g_untracked++;
    } else {
        g_held[i].handle = handle;
        g_held[i].kind = (u8)kind;
        memcpy(g_held[i].name, name, sizeof(name));
        if (kind == K_FILE) {
            g_opens++;
            if (++g_files > g_peak)
                g_peak = g_files;
        }
    }
    LightLock_Unlock(&g_count);
}

/* Before the real close, so another thread that gets the same handle value can't lose its entry. */
static void held_del(u64 handle, int kind)
{
    int i;

    LightLock_Lock(&g_count);
    for (i = 0; i < MAX_HELD; i++) {
        if (g_held[i].kind == kind && g_held[i].handle == handle) {
            g_held[i].kind = 0;
            if (kind == K_FILE)
                g_files--;
            break;
        }
    }
    LightLock_Unlock(&g_count);
}

/* How far down the recency order a used read-only file was: with a limit of k, a use at depth k or more is a
 * reopen. One run so gives the reopen count of every limit. g_table is held. */
static void used_recency(File *f)
{
    unsigned i;

    for (i = 0; i < g_order_n && g_order[i] != f; i++)
        ;
    if (i == g_order_n) {
        if (g_order_n == SLOTS)
            return;
        g_order_n++;
    } else {
        g_recency[i < RECENCY ? i : RECENCY]++;
    }
    memmove(g_order + 1, g_order, i * sizeof(g_order[0]));
    g_order[0] = f;
}

static void forget_recency(File *f)
{
    unsigned i;

    for (i = 0; i < g_order_n; i++) {
        if (g_order[i] == f) {
            memmove(g_order + i, g_order + i + 1, (g_order_n - i - 1) * sizeof(g_order[0]));
            g_order_n--;
            return;
        }
    }
}

void plat_fs_report(const char *when, const char *context)
{
    static Held snap[MAX_HELD];
    int i, n[4] = {0}, peak, untracked;
    unsigned opens;

    LightLock_Lock(&g_count);
    memcpy(snap, g_held, sizeof(snap));
    peak = g_peak;
    g_peak = g_files;
    untracked = g_untracked;
    opens = g_opens - g_opens_marked;
    g_opens_marked = g_opens;
    LightLock_Unlock(&g_count);
    for (i = 0; i < MAX_HELD; i++)
        n[snap[i].kind]++;
    plat_log("fs: %s: held files=%d dirs=%d archives=%d peak=%d opened=%u (%s)%s", when, n[K_FILE], n[K_DIR],
             n[K_ARCHIVE], peak, opens, context, untracked ? " TABLE OVERFLOWED" : "");
    for (i = 0; i < MAX_HELD; i++) {
        static const char *const kinds[] = {"", "file", "dir", "archive"};
        if (snap[i].kind)
            plat_log("fs:   held %s %s", kinds[snap[i].kind], snap[i].name);
    }
}
#else
#define held_add(handle, kind, path) ((void)(path))
#define held_del(handle, kind) ((void)0)
#define used_recency(f) ((void)0)
#define forget_recency(f) ((void)0)
#endif

/* ---- stand-in handles --------------------------------------------------------------------------- */

static void note(const char *what, Result rc, const File *f)
{
    LightLock_Lock(&g_table);
    if (g_notes < NOTES) {
        Note *n = &g_note[g_notes++];
        n->what = what;
        n->rc = rc;
        path_name(n->name, f->type, f->path, f->path_size);
    } else {
        g_notes_dropped++;
    }
    LightLock_Unlock(&g_table);
}

static int writable(const File *f)
{
    return (f->flags & FS_OPEN_WRITE) != 0;
}

/* f->io is held for these. */
static Result open_real(File *f, u32 flags)
{
    FS_Path path = {f->type, f->path_size, f->path};
    Handle h = 0;
    Result rc = __real_FSUSER_OpenFile(&h, f->archive, path, flags, f->attributes);

    if (R_SUCCEEDED(rc)) {
        f->real = h;
        held_add(h, K_FILE, path);
    }
    return rc;
}

static Result close_real(File *f)
{
    Handle h = f->real;

    if (!h)
        return 0;
    f->real = 0;
    held_del(h, K_FILE);
    return __real_FSFILE_Close(h);
}

/* Closes a file that stays usable: its data reaches the card first. */
static void drop(File *f)
{
    Result rc;

    if (!f->real)
        return;
    if (writable(f)) {
        rc = __real_FSFILE_Flush(f->real);
        if (R_FAILED(rc))
            note("flush before close failed", rc, f);
    }
    rc = close_real(f);
    if (R_FAILED(rc))
        note("close failed", rc, f);
}

/* Closes least recently used read-only files until fewer than `limit` others are open. A file another thread is
 * using is passed over (never waited for), so the limit can be exceeded for a moment. */
static void make_room(const File *self, int limit)
{
    u64 busy = 0;

    for (;;) {
        File *oldest = NULL;
        int i, open = 0;

        LightLock_Lock(&g_table);
        for (i = 0; i < SLOTS; i++) {
            File *v = &g_file[i];
            if (v == self || !v->id || !v->real || writable(v))
                continue;
            open++;
            if (!(busy >> i & 1) && (!oldest || v->stamp < oldest->stamp))
                oldest = v;
        }
        LightLock_Unlock(&g_table);
        if (open < limit || !oldest)
            return;
        if (LightLock_TryLock(&oldest->io) == 0) {
            drop(oldest);
            LightLock_Unlock(&oldest->io);
        }
        busy |= (u64)1 << (oldest - g_file);
    }
}

/* open_real, tried again when FS refuses, with our other idle read-only files closed. only_short: retry nothing but
 * "out of resource"; else everything but "not found". f->io stays held, so a suspend meanwhile waits for this. */
static Result open_retry(File *f, u32 flags, int only_short)
{
    Result rc = open_real(f, flags), first = rc;
    int i;

    for (i = 0; i < OPEN_RETRIES && R_FAILED(rc); i++) {
        if (only_short ? R_SUMMARY(rc) != RS_OUTOFRESOURCE : R_SUMMARY(rc) == RS_NOTFOUND)
            break;
        make_room(f, 1);
        svcSleepThread((s64)1000000 << i);
        rc = open_real(f, flags);
    }
    if (i && R_SUCCEEDED(rc))
        note("opened on a retry", first, f);
    return rc;
}

static Result reopen(File *f)
{
    Result rc;
    u64 size;
    unsigned epoch = __atomic_load_n(&g_suspends, __ATOMIC_SEQ_CST);
#ifdef FS_COUNT
    u64 t0;
#endif

    if (f->real)
        return 0;
    if (!writable(f))
        make_room(f, FS_RO_LIMIT);
#ifdef FS_COUNT
    t0 = svcGetSystemTick();
#endif
    rc = open_retry(f, f->flags & ~FS_OPEN_CREATE, 0);
    if (R_FAILED(rc)) {
        if (!f->failed)
            note("cannot reopen (reads and writes of it fail until it can be)", rc, f);
        f->failed = 1;
        return rc;
    }
#ifdef FS_COUNT
    t0 = svcGetSystemTick() - t0;
    LightLock_Lock(&g_count);
    g_reopens++;
    g_reopen_ticks += t0;
    if (t0 > g_reopen_max)
        g_reopen_max = t0;
    LightLock_Unlock(&g_count);
#endif
    if (f->failed)
        note("reopened after a failure", rc, f);
    f->failed = 0;
    if (!writable(f) && f->epoch != epoch) {
        f->epoch = epoch;
        if (R_SUCCEEDED(__real_FSFILE_GetSize(f->real, &size)) && size != f->size) {
            f->size = size;
            note("changed while suspended", 0, f);
        }
    }
    return 0;
}

static File *lookup(Handle h)
{
    unsigned slot = h & 0xFF;

    if ((h & 0xFF000000u) != STANDIN || slot >= SLOTS || g_file[slot].id != h)
        return NULL;
    return &g_file[slot];
}

/* Locks the file and makes sure it is open. On failure nothing is locked. */
static Result begin(File *f, Handle h)
{
    Result rc;

    LightLock_Lock(&f->io);
    rc = f->id == h ? reopen(f) : (Result)0xD8E007F7; /* closed meanwhile: an invalid handle */
    if (R_FAILED(rc))
        LightLock_Unlock(&f->io);
    return rc;
}

static void end(File *f)
{
    LightLock_Lock(&g_table);
    f->stamp = ++g_clock;
    if (!writable(f))
        used_recency(f);
    LightLock_Unlock(&g_table);
    if (__atomic_load_n(&g_suspended, __ATOMIC_SEQ_CST))
        drop(f);
    LightLock_Unlock(&f->io);
}

Result __wrap_FSUSER_OpenFile(Handle *out, FS_Archive archive, FS_Path path, u32 openFlags, u32 attributes)
{
    File *f = NULL;
    Result rc;
    int i;

    LightLock_Lock(&g_table);
    for (i = 0; i < SLOTS && path.size <= PATH_BYTES; i++) {
        if (!g_file[i].id) {
            f = &g_file[i];
            if (!f->inited) {
                LightLock_Init(&f->io);
                f->inited = 1;
            }
            f->id = STANDIN | (++g_generation & 0xFFFF) << 8 | (unsigned)i;
            f->stamp = ++g_clock;
            break;
        }
    }
    LightLock_Unlock(&g_table);
    if (!f) {
        /* More files at once than the table holds, or an over-long path: a plain handle, which no suspend closes. */
        rc = __real_FSUSER_OpenFile(out, archive, path, openFlags, attributes);
        if (R_SUCCEEDED(rc)) {
            static const File none;
            note("no stand-in handle for a file: a suspend leaves it open", 0, &none);
            held_add(*out, K_FILE, path);
        }
        return rc;
    }

    LightLock_Lock(&f->io);
    f->real = 0;
    f->archive = archive;
    f->flags = openFlags;
    f->attributes = attributes;
    f->type = path.type;
    f->path_size = path.size;
    memcpy(f->path, path.data, path.size);
    f->size = 0;
    f->failed = 0;
    if (!writable(f))
        make_room(f, FS_RO_LIMIT);
    rc = open_retry(f, openFlags, 1);
    if (R_SUCCEEDED(rc)) {
        if (!writable(f) && R_SUCCEEDED(__real_FSFILE_GetSize(f->real, &f->size)))
            f->epoch = __atomic_load_n(&g_suspends, __ATOMIC_SEQ_CST);
        *out = f->id;
        end(f); /* unlocks */
    } else {
        LightLock_Lock(&g_table);
        f->id = 0;
        LightLock_Unlock(&g_table);
        LightLock_Unlock(&f->io);
    }
    return rc;
}

Result __wrap_FSFILE_Close(Handle handle)
{
    File *f = lookup(handle);
    Result rc = 0;

    if (!f) {
        held_del(handle, K_FILE);
        return __real_FSFILE_Close(handle);
    }
    LightLock_Lock(&f->io);
    if (f->id == handle) {
        rc = close_real(f);
        LightLock_Lock(&g_table);
        forget_recency(f);
        f->id = 0;
        LightLock_Unlock(&g_table);
    }
    LightLock_Unlock(&f->io);
    return rc;
}

Result __wrap_FSFILE_Read(Handle handle, u32 *bytesRead, u64 offset, void *buffer, u32 size)
{
    File *f = lookup(handle);
    Result rc;

    if (!f)
        return __real_FSFILE_Read(handle, bytesRead, offset, buffer, size);
    rc = begin(f, handle);
    if (R_FAILED(rc)) {
        if (bytesRead)
            *bytesRead = 0;
        return rc;
    }
    rc = __real_FSFILE_Read(f->real, bytesRead, offset, buffer, size);
    end(f);
    return rc;
}

Result __wrap_FSFILE_Write(Handle handle, u32 *bytesWritten, u64 offset, const void *buffer, u32 size, u32 flags)
{
    File *f = lookup(handle);
    Result rc;

    if (!f)
        return __real_FSFILE_Write(handle, bytesWritten, offset, buffer, size, flags);
    rc = begin(f, handle);
    if (R_FAILED(rc)) {
        if (bytesWritten)
            *bytesWritten = 0;
        return rc;
    }
    rc = __real_FSFILE_Write(f->real, bytesWritten, offset, buffer, size, flags);
    end(f);
    return rc;
}

Result __wrap_FSFILE_GetSize(Handle handle, u64 *size)
{
    File *f = lookup(handle);
    Result rc;

    if (!f)
        return __real_FSFILE_GetSize(handle, size);
    rc = begin(f, handle);
    if (R_FAILED(rc))
        return rc;
    rc = __real_FSFILE_GetSize(f->real, size);
    end(f);
    return rc;
}

Result __wrap_FSFILE_SetSize(Handle handle, u64 size)
{
    File *f = lookup(handle);
    Result rc;

    if (!f)
        return __real_FSFILE_SetSize(handle, size);
    rc = begin(f, handle);
    if (R_FAILED(rc))
        return rc;
    rc = __real_FSFILE_SetSize(f->real, size);
    end(f);
    return rc;
}

Result __wrap_FSFILE_Flush(Handle handle)
{
    File *f = lookup(handle);
    Result rc = 0;

    if (!f)
        return __real_FSFILE_Flush(handle);
    LightLock_Lock(&f->io);
    if (f->id == handle && f->real) /* a file closed for now was flushed before the close */
        rc = __real_FSFILE_Flush(f->real);
    LightLock_Unlock(&f->io);
    return rc;
}

/* ---- suspend ------------------------------------------------------------------------------------ */

static void log_notes(void)
{
    Note copy[NOTES];
    unsigned i, n, dropped;

    LightLock_Lock(&g_table);
    n = g_notes;
    dropped = g_notes_dropped;
    memcpy(copy, g_note, n * sizeof(copy[0]));
    g_notes = g_notes_dropped = 0;
    LightLock_Unlock(&g_table);
    for (i = 0; i < n; i++)
        plat_log("fs: %s: %s (0x%08lX)", copy[i].name, copy[i].what, (unsigned long)copy[i].rc);
    if (dropped)
        plat_log("fs: %u more messages dropped", dropped);
}

void plat_fs_suspend(int why)
{
    int i, inited, closed = 0;
    uint32_t t0 = plat_ticks_ms();

    __atomic_or_fetch(&g_suspended, why, __ATOMIC_SEQ_CST); /* before the locks: every later call closes itself */
    __atomic_add_fetch(&g_suspends, 1, __ATOMIC_SEQ_CST);
    for (i = 0; i < SLOTS; i++) {
        File *f = &g_file[i];
        LightLock_Lock(&g_table);
        inited = f->inited;
        LightLock_Unlock(&g_table);
        if (!inited)
            continue;
        LightLock_Lock(&f->io); /* waits for a read or write in flight */
        closed += f->real != 0;
        drop(f);
        LightLock_Unlock(&f->io);
    }
    log_notes();
    /* In every build: a console's ff7.log then shows that the files were closed, and how long it took. */
    plat_log("fs: closed %d files for the suspend in %lu ms", closed, (unsigned long)(plat_ticks_ms() - t0));
}

void plat_fs_resume(int why)
{
    __atomic_and_fetch(&g_suspended, ~why, __ATOMIC_SEQ_CST);
    log_notes();
}

void plat_fs_poll(int game_mode)
{
    log_notes();
#ifdef FS_COUNT
    {
        static int last_mode = -1;
        static uint32_t last_ms;
        static unsigned last_reopens;
        uint32_t now = plat_ticks_ms();

        if (game_mode != last_mode || now - last_ms >= 10000) {
            unsigned r[RECENCY + 1], reopens, i;
            unsigned long long total, max;
            char text[128];
            int n = 0;

            LightLock_Lock(&g_table);
            memcpy(r, g_recency, sizeof(r));
            LightLock_Unlock(&g_table);
            LightLock_Lock(&g_count);
            reopens = g_reopens;
            total = g_reopen_ticks * 1000000ull / SYSCLOCK_ARM11;
            max = g_reopen_max * 1000000ull / SYSCLOCK_ARM11;
            LightLock_Unlock(&g_count);
            for (i = 0; i <= RECENCY && n < (int)sizeof(text); i++)
                n += snprintf(text + n, sizeof(text) - n, " %u", r[i]);
            plat_log("fs: stats: t=%lu mode %d -> %d: reopens=%u (+%u) us=%llu max_us=%llu limit=%d; uses of an already "
                     "used read-only file by recency depth 0..%d+:%s", (unsigned long)now, last_mode, game_mode,
                     reopens, reopens - last_reopens, total, max, FS_RO_LIMIT, RECENCY, text);
            last_mode = game_mode;
            last_ms = now;
            last_reopens = reopens;
        }
    }
#else
    (void)game_mode;
#endif
}

/* ---- FS_COUNT: the other calls that hold something in the FS module ------------------------------ */

#ifdef FS_COUNT
Result __real_FSUSER_OpenFileDirectly(Handle *out, FS_ArchiveID archiveId, FS_Path archivePath, FS_Path filePath,
                                      u32 openFlags, u32 attributes);
Result __real_FSUSER_OpenDirectory(Handle *out, FS_Archive archive, FS_Path path);
Result __real_FSDIR_Close(Handle handle);
Result __real_FSUSER_OpenArchive(FS_Archive *archive, FS_ArchiveID id, FS_Path path);
Result __real_FSUSER_CloseArchive(FS_Archive archive);

Result __wrap_FSUSER_OpenFileDirectly(Handle *out, FS_ArchiveID archiveId, FS_Path archivePath, FS_Path filePath,
                                      u32 openFlags, u32 attributes)
{
    Result rc = __real_FSUSER_OpenFileDirectly(out, archiveId, archivePath, filePath, openFlags, attributes);
    if (R_SUCCEEDED(rc))
        held_add(*out, K_FILE, filePath);
    return rc;
}

Result __wrap_FSUSER_OpenDirectory(Handle *out, FS_Archive archive, FS_Path path)
{
    Result rc = __real_FSUSER_OpenDirectory(out, archive, path);
    if (R_SUCCEEDED(rc))
        held_add(*out, K_DIR, path);
    return rc;
}

Result __wrap_FSDIR_Close(Handle handle)
{
    held_del(handle, K_DIR);
    return __real_FSDIR_Close(handle);
}

Result __wrap_FSUSER_OpenArchive(FS_Archive *archive, FS_ArchiveID id, FS_Path path)
{
    Result rc = __real_FSUSER_OpenArchive(archive, id, path);
    if (R_SUCCEEDED(rc))
        held_add(*archive, K_ARCHIVE, path);
    return rc;
}

Result __wrap_FSUSER_CloseArchive(FS_Archive archive)
{
    held_del(archive, K_ARCHIVE);
    return __real_FSUSER_CloseArchive(archive);
}
#endif
