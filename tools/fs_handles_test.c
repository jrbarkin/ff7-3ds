/* Host test of port/3ds/fs_handles.c against a mock FS module: what stays open, and what survives a suspend.
 * Built and run by tools/ci_selftests.py. */
#include <3ds.h>
#include <pthread.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "fs_handles.h"

#define NFILES 80
#define NHANDLES 4096
#define FSIZE 4096
#define FS_SHORT ((Result)0xD860466C) /* "out of resource", what the console's HOME Menu got (issue #6) */
#define FS_NOT_FOUND ((Result)0xC8804478)

/* ---- the mock FS module ---- */
typedef struct {
    char name[32];
    int exists;
    u32 size;
    u8 data[FSIZE];
} Disk;

static Disk disk[NFILES];
static struct {
    int file, open, writable, dirty;
} h_tab[NHANDLES];
static pthread_mutex_t mock = PTHREAD_MUTEX_INITIALIZER;
static int opens_now, opens_total, bad_calls, unflushed, card_out, create_seen;
static char logged[1 << 16];
static int failures;
/* FS running short: the next fail_opens opens fail, so does every fail_every-th, and any while room files are open. */
static int fail_opens, fail_every, open_tries, room = NHANDLES;
static long long slept_ns;

static int find(const char *name)
{
    for (int i = 0; i < NFILES; i++)
        if (!strcmp(disk[i].name, name))
            return i;
    return -1;
}

Result __real_FSUSER_OpenFile(Handle *out, FS_Archive archive, FS_Path path, u32 flags, u32 attributes)
{
    (void)archive;
    (void)attributes;
    pthread_mutex_lock(&mock);
    int f = find((const char *)path.data);
    Result rc = -1;
    if (flags & FS_OPEN_CREATE)
        create_seen++;
    open_tries++;
    if (fail_opens > 0 || (fail_every && !(open_tries % fail_every)) || opens_now >= room) {
        if (fail_opens > 0)
            fail_opens--;
        pthread_mutex_unlock(&mock);
        return FS_SHORT;
    }
    if (!card_out && (f < 0 || (!disk[f].exists && !(flags & FS_OPEN_CREATE))))
        rc = FS_NOT_FOUND;
    if (!card_out && f >= 0 && !disk[f].exists && (flags & FS_OPEN_CREATE)) {
        disk[f].exists = 1;
        disk[f].size = 0;
    }
    if (!card_out && f >= 0 && disk[f].exists) {
        for (int i = 1; i < NHANDLES; i++) {
            if (!h_tab[i].open) {
                h_tab[i].open = 1;
                h_tab[i].file = f;
                h_tab[i].writable = (flags & FS_OPEN_WRITE) != 0;
                h_tab[i].dirty = 0;
                opens_now++;
                opens_total++;
                *out = (Handle)i;
                rc = 0;
                break;
            }
        }
    }
    pthread_mutex_unlock(&mock);
    return rc;
}

static int valid(Handle h)
{
    if (h < NHANDLES && h_tab[h].open)
        return 1;
    bad_calls++;
    return 0;
}

Result __real_FSFILE_Close(Handle h)
{
    pthread_mutex_lock(&mock);
    Result rc = -1;
    if (valid(h)) {
        unflushed += h_tab[h].dirty;
        h_tab[h].open = 0;
        opens_now--;
        rc = 0;
    }
    pthread_mutex_unlock(&mock);
    return rc;
}

Result __real_FSFILE_Read(Handle h, u32 *n, u64 off, void *buf, u32 size)
{
    pthread_mutex_lock(&mock);
    Result rc = -1;
    *n = 0;
    if (valid(h) && !card_out) {
        Disk *d = &disk[h_tab[h].file];
        if (off < d->size) {
            *n = size < d->size - off ? size : (u32)(d->size - off);
            memcpy(buf, d->data + off, *n);
        }
        rc = 0;
    }
    pthread_mutex_unlock(&mock);
    return rc;
}

Result __real_FSFILE_Write(Handle h, u32 *n, u64 off, const void *buf, u32 size, u32 flags)
{
    (void)flags;
    pthread_mutex_lock(&mock);
    Result rc = -1;
    *n = 0;
    if (valid(h) && !card_out && h_tab[h].writable && off + size <= FSIZE) {
        Disk *d = &disk[h_tab[h].file];
        memcpy(d->data + off, buf, size);
        if (off + size > d->size)
            d->size = (u32)(off + size);
        h_tab[h].dirty = 1;
        *n = size;
        rc = 0;
    }
    pthread_mutex_unlock(&mock);
    return rc;
}

Result __real_FSFILE_GetSize(Handle h, u64 *size)
{
    pthread_mutex_lock(&mock);
    Result rc = -1;
    if (valid(h) && !card_out) {
        *size = disk[h_tab[h].file].size;
        rc = 0;
    }
    pthread_mutex_unlock(&mock);
    return rc;
}

Result __real_FSFILE_SetSize(Handle h, u64 size)
{
    pthread_mutex_lock(&mock);
    Result rc = -1;
    if (valid(h) && !card_out) {
        disk[h_tab[h].file].size = (u32)size;
        rc = 0;
    }
    pthread_mutex_unlock(&mock);
    return rc;
}

Result __real_FSFILE_Flush(Handle h)
{
    pthread_mutex_lock(&mock);
    Result rc = -1;
    if (valid(h) && !card_out) {
        h_tab[h].dirty = 0;
        rc = 0;
    }
    pthread_mutex_unlock(&mock);
    return rc;
}

void plat_log(const char *fmt, ...)
{
    va_list ap;
    size_t n = strlen(logged);
    if (n + 256 > sizeof(logged))
        return; /* every suspend logs a line; the thread test suspends thousands of times */
    va_start(ap, fmt);
    vsnprintf(logged + n, sizeof(logged) - n - 2, fmt, ap);
    va_end(ap);
    strcat(logged, "\n");
}

uint32_t plat_ticks_ms(void)
{
    return 0;
}

void svcSleepThread(s64 ns)
{
    __atomic_add_fetch(&slept_ns, ns, __ATOMIC_SEQ_CST);
    sched_yield();
}

Result __wrap_FSUSER_OpenFile(Handle *out, FS_Archive archive, FS_Path path, u32 openFlags, u32 attributes);
Result __wrap_FSFILE_Read(Handle handle, u32 *bytesRead, u64 offset, void *buffer, u32 size);
Result __wrap_FSFILE_Write(Handle handle, u32 *bytesWritten, u64 offset, const void *buffer, u32 size, u32 flags);
Result __wrap_FSFILE_GetSize(Handle handle, u64 *size);
Result __wrap_FSFILE_Flush(Handle handle);
Result __wrap_FSFILE_Close(Handle handle);

/* ---- the test ---- */
static void check(const char *what, int ok)
{
    printf("%s %s\n", ok ? "ok  " : "FAIL", what);
    if (!ok)
        failures++;
}

static Handle open_file(int i, u32 flags)
{
    Handle h = 0;
    FS_Path p = {PATH_ASCII, (u32)strlen(disk[i].name) + 1, disk[i].name};
    return R_SUCCEEDED(__wrap_FSUSER_OpenFile(&h, 1, p, flags, 0)) ? h : 0;
}

/* 0 = the right bytes, 1 = wrong bytes, -1 = the call failed */
static int read_at(Handle h, int file, u32 off)
{
    u8 buf[64];
    u32 n = 99;
    if (R_FAILED(__wrap_FSFILE_Read(h, &n, off, buf, sizeof(buf))))
        return n == 0 ? -1 : 1;
    return n == sizeof(buf) && !memcmp(buf, disk[file].data + off, n) ? 0 : 1;
}

static int write_at(Handle h, u32 off, const char *text)
{
    u32 n = 0;
    return R_SUCCEEDED(__wrap_FSFILE_Write(h, &n, off, text, (u32)strlen(text), 0)) && n == strlen(text);
}

static int count_logged(const char *what)
{
    int n = 0;
    for (const char *p = logged; (p = strstr(p, what)); p++)
        n++;
    return n;
}

static Handle ro[16];
static volatile int stop;
static int thread_errors, suspends;

static void *reader(void *arg)
{
    unsigned seed = (unsigned)(uintptr_t)arg;
    for (int i = 0; i < 20000 || __atomic_load_n(&suspends, __ATOMIC_SEQ_CST) < 500; i++) {
        int f = rand_r(&seed) % 10;
        if (read_at(ro[f], f, (u32)(rand_r(&seed) % (FSIZE - 64))))
            __atomic_add_fetch(&thread_errors, 1, __ATOMIC_SEQ_CST);
    }
    return NULL;
}

static void *suspender(void *arg)
{
    (void)arg;
    while (!stop) {
        plat_fs_suspend(PLAT_FS_HOME);
        sched_yield();
        plat_fs_resume(PLAT_FS_HOME);
        __atomic_add_fetch(&suspends, 1, __ATOMIC_SEQ_CST);
        sched_yield();
    }
    return NULL;
}

int main(void)
{
    for (int i = 0; i < NFILES; i++) {
        snprintf(disk[i].name, sizeof(disk[i].name), "/data/file%02d.lgp", i);
        disk[i].exists = 1;
        disk[i].size = FSIZE;
        for (int j = 0; j < FSIZE; j++)
            disk[i].data[j] = (u8)(i * 7 + j * 13);
    }
    int lf = 20;
    disk[lf].size = 0;
    Handle log = open_file(lf, FS_OPEN_WRITE | FS_OPEN_CREATE);
    check("a writable file opens", log && write_at(log, 0, "one "));

    int ok = 1, most = 0;
    for (int i = 0; i < 12; i++)
        ok &= (ro[i] = open_file(i, FS_OPEN_READ)) != 0;
    for (int i = 0; i < 600; i++) {
        int f = (i * 5 + i / 7) % 12;
        ok &= read_at(ro[f], f, (u32)(i * 31 % (FSIZE - 64))) == 0;
        if (opens_now > most)
            most = opens_now;
    }
    check("12 files read in turn give their own bytes", ok);
    check("at most FS_RO_LIMIT read-only files and the writable one are open", most == FS_RO_LIMIT + 1);

    int before = opens_total;
    for (int i = 0; i < 100; i++)
        read_at(ro[i & 1], i & 1, 0);
    check("two files used in turn are not reopened", opens_total - before <= 2);

    write_at(log, 4, "two ");
    plat_fs_suspend(PLAT_FS_HOME);
    check("a suspend closes every file", opens_now == 0);
    check("... and logs how many it closed", count_logged("fs: closed 5 files for the suspend") == 1);
    check("the written file was flushed before its close", unflushed == 0);
    check("a read while suspended works and leaves nothing open", read_at(ro[3], 3, 100) == 0 && opens_now == 0);
    check("a write while suspended works, flushes and leaves nothing open",
          write_at(log, 8, "six ") && opens_now == 0 && unflushed == 0);
    Handle late = open_file(13, FS_OPEN_READ);
    check("a file opened while suspended works and is not kept open",
          late && opens_now == 0 && read_at(late, 13, 0) == 0 && opens_now == 0);
    __wrap_FSFILE_Close(late);
    plat_fs_suspend(PLAT_FS_SLEEP);
    plat_fs_resume(PLAT_FS_SLEEP);
    read_at(ro[0], 0, 0);
    check("after the lid opens, HOME still keeps files closed", opens_now == 0);
    plat_fs_resume(PLAT_FS_HOME);
    check("a resume opens nothing by itself", opens_now == 0);
    create_seen = 0;
    check("after the resume the files read and write at their positions",
          read_at(ro[5], 5, 512) == 0 && write_at(log, 12, "ten ") && opens_now == 2 &&
          !memcmp(disk[lf].data, "one two six ten ", 16) && disk[lf].size == 16);
    check("a reopen never asks to create the file", create_seen == 0);

    /* removed and changed while suspended */
    plat_fs_suspend(PLAT_FS_HOME);
    disk[1].exists = 0;
    disk[2].size = FSIZE - 8;
    disk[lf].exists = 0;
    plat_fs_resume(PLAT_FS_HOME);
    logged[0] = 0;
    before = opens_now;
    slept_ns = 0;
    ok = read_at(ro[1], 1, 0) == -1 && read_at(ro[1], 1, 0) == -1 && read_at(ro[1], 1, 0) == -1;
    check("a removed file fails each read and keeps nothing open", ok && opens_now == before);
    check("... at once: a file that is not there is not waited for", slept_ns == 0);
    check("a write to a removed file fails and does not create it", !write_at(log, 16, "x") && !disk[lf].exists);
    check("a changed file still reads", read_at(ro[2], 2, 0) == 0);
    plat_fs_poll(0);
    check("the failed reopen is logged once per file", count_logged("cannot reopen") == 2 &&
          count_logged("file01.lgp: cannot reopen") == 1);
    check("the changed size is logged", count_logged("file02.lgp: changed while suspended") == 1);
    disk[1].exists = 1;
    disk[2].size = FSIZE;
    check("a file that is back reads again", read_at(ro[1], 1, 64) == 0);

    card_out = 1;
    plat_fs_suspend(PLAT_FS_HOME);
    plat_fs_resume(PLAT_FS_HOME);
    ok = 1;
    for (int i = 0; i < 12; i++)
        ok &= read_at(ro[i], i, 0) == -1;
    check("with the card out every read fails, nothing is open", ok && opens_now == 0);
    card_out = 0;
    check("with the card back they read again", read_at(ro[7], 7, 0) == 0);

    /* FS short of resources: a read that fails crashes the game, so the open is tried again */
    plat_fs_suspend(PLAT_FS_HOME);
    plat_fs_resume(PLAT_FS_HOME);
    plat_fs_poll(0);
    logged[0] = 0;
    fail_opens = 3;
    check("a reopen that FS refuses 3 times still reads the right bytes", read_at(ro[0], 0, 128) == 0);
    fail_opens = 0;
    plat_fs_poll(0);
    check("... and the retry is logged", count_logged("file00.lgp: opened on a retry") == 1 &&
          count_logged("D860466C") == 1); /* the host's long sign-extends it */
    fail_opens = 3;
    Handle again = open_file(14, FS_OPEN_READ);
    fail_opens = 0;
    check("a first open that FS refuses 3 times succeeds", again && read_at(again, 14, 0) == 0);
    __wrap_FSFILE_Close(again);

    plat_fs_suspend(PLAT_FS_HOME);
    plat_fs_resume(PLAT_FS_HOME);
    for (int i = 0; i < FS_RO_LIMIT; i++)
        read_at(ro[i], i, 0);
    room = 1;
    check("a retry closes our other read-only files to make room", read_at(ro[6], 6, 0) == 0 && opens_now == 1);
    room = NHANDLES;

    fail_opens = 1000000;
    slept_ns = 0;
    ok = read_at(ro[7], 7, 0) == -1;
    check("an open that is always refused fails the read", ok);
    check("... after pauses of about 1 s in all", slept_ns >= 800000000LL && slept_ns <= 1500000000LL);
    fail_opens = 0;
    check("... and the next call reads again", read_at(ro[7], 7, 0) == 0);

    disk[15].exists = 0;
    slept_ns = 0;
    before = open_tries;
    check("a first open of a missing file is not tried again",
          !open_file(15, FS_OPEN_READ) && open_tries == before + 1 && slept_ns == 0);
    disk[15].exists = 1;
    card_out = 1;
    before = open_tries;
    check("a first open that fails for another reason is not tried again",
          !open_file(15, FS_OPEN_READ) && open_tries == before + 1 && slept_ns == 0);
    card_out = 0;

    plat_fs_suspend(PLAT_FS_HOME);
    ok = R_SUCCEEDED(__wrap_FSFILE_Close(ro[8]));
    plat_fs_resume(PLAT_FS_HOME);
    check("closing a file that is closed for now succeeds", ok);
    check("a closed stand-in handle is refused", read_at(ro[8], 8, 0) == -1);
    ro[8] = open_file(8, FS_OPEN_READ);
    bad_calls = 0; /* the refused handle went to FS, which refused it */

    pthread_t t[4], s;
    fail_every = 5;
    pthread_create(&s, NULL, suspender, NULL);
    for (int i = 0; i < 4; i++)
        pthread_create(&t[i], NULL, reader, (void *)(uintptr_t)(i + 1));
    for (int i = 0; i < 4; i++)
        pthread_join(t[i], NULL);
    stop = 1;
    pthread_join(s, NULL);
    fail_every = 0;
    check("4 threads reading while suspends close the files and FS refuses every 5th open get only right bytes",
          thread_errors == 0);
    check("... through 500 suspends or more", suspends >= 500);
    check("... with no call on a closed handle", bad_calls == 0);
    plat_fs_suspend(PLAT_FS_HOME);
    check("... and the last suspend leaves nothing open", opens_now == 0);
    plat_fs_resume(PLAT_FS_HOME);
    logged[0] = 0;

    static Handle many[NFILES];
    ok = 1;
    for (int i = 21; i < NFILES; i++)
        ok &= (many[i] = open_file(i, FS_OPEN_READ)) != 0 && read_at(many[i], i, 0) == 0;
    for (int i = 0; i < 16; i++)
        open_file(30, FS_OPEN_READ);
    check("more files than the table holds still open and read", ok);
    plat_fs_poll(0);
    check("... and that is logged", count_logged("no stand-in handle") > 0);

    printf("%d failure(s)\n", failures);
    return failures != 0;
}
