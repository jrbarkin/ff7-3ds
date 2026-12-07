/* Buffered file descriptors: see file_fdcache.h. */
#include "file_fdcache.h"
#include "platform.h"

#include <3ds.h>
#include <fcntl.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

#define PFD_MAX 256
#define PFD_WINDOW (64 * 1024)

typedef struct {
    int open;       /* tracked by this layer */
    int writable;   /* opened for writing: no read-ahead, writes go straight through */
    long pos;       /* logical position the game sees */
    long winStart;  /* file offset of win[0] */
    int winLen;     /* valid bytes in win */
    unsigned char *win;
} Pfd;

static Pfd s_fd[PFD_MAX];
static RecursiveLock s_lock;
static int s_lockReady;

static void lock(void)
{
    if (!s_lockReady) {
        RecursiveLock_Init(&s_lock);
        s_lockReady = 1;
    }
    RecursiveLock_Lock(&s_lock);
}

static void unlock(void)
{
    RecursiveLock_Unlock(&s_lock);
}

static Pfd *get(int fd)
{
    return (fd >= 0 && fd < PFD_MAX && s_fd[fd].open) ? &s_fd[fd] : 0;
}

/* PORT(hardware): read() and write() hand their buffer to the FS system module by IPC, and the kernel maps it
 * into that process. On a real 3DS a buffer that isn't mapped here (NULL above all) makes the kernel panic
 * inside fs: Luma reports an ARM11 prefetch abort in process "fs", and the console has to be rebooted.
 * Azahar only logs "unmapped ReadBlock @ 0x00000000" and carries on.
 *
 * The decomp does write from NULL: Pfile_WriteBinaryEx writes polygonCount * 4 bytes of polygonColors, a
 * pointer that is 0 for the primitive meshes. That is every TF2D.P .. SGT3D.P at boot (4 bytes each) and 16 more
 * later (8 bytes each). The PC's .P files hold zeros there: the Steam Edition's cache/tf2d.p is byte-identical to
 * Azahar's past the header's run-time pointers. So a NULL source writes zeros. Any other unmapped or
 * unreadable buffer is refused, and the call returns -1 and logs an ASSERT FAILED line.
 * tools/azahar_log_check.py fails a run whose emulator log shows an unmapped access. */
static int range_mapped(const void *ptr, unsigned int size, int needWrite)
{
    u32 a = (u32)ptr;
    u32 end = a + size;
    if (size == 0)
        return 1;
    if (!ptr || end < a)
        return 0;
    while (a < end) {
        MemInfo mi;
        PageInfo pi;
        if (R_FAILED(svcQueryMemory(&mi, &pi, a)))
            return 0;
        if (mi.state == MEMSTATE_FREE || mi.state == MEMSTATE_RESERVED || mi.state == MEMSTATE_IO ||
            mi.state == MEMSTATE_LOCKED)
            return 0;
        if (!(mi.perm & MEMPERM_READ) || (needWrite && !(mi.perm & MEMPERM_WRITE)))
            return 0;
        if (mi.base_addr + mi.size <= a)
            return 0; /* no progress: treat as unmapped */
        a = mi.base_addr + mi.size;
    }
    return 1;
}

static unsigned char s_zeros[256]; /* in .bss, an ordinary IPC-mappable buffer */
static int s_nullWrites;

static int checked_write(int fd, const void *src, unsigned int size)
{
    if (size == 0)
        return write(fd, src, 0);
    if (!src) {
        if (s_nullWrites++ == 0)
            plat_log("file: write of %u bytes from NULL, written as zeros like the PC's .P files (logged once)", size);
        unsigned int done = 0;
        while (done < size) {
            unsigned int chunk = size - done < sizeof(s_zeros) ? size - done : (unsigned int)sizeof(s_zeros);
            int n = write(fd, s_zeros, chunk);
            if (n <= 0)
                return done ? (int)done : n;
            done += (unsigned int)n;
        }
        return (int)done;
    }
    if (!range_mapped(src, size, 0)) {
        plat_log("file: ASSERT FAILED write of %u bytes from unmapped %p refused (it would panic the kernel)", size, src);
        return -1;
    }
    return write(fd, src, size);
}

static int checked_read(int fd, void *dst, unsigned int size)
{
    if (size && !range_mapped(dst, size, 1)) {
        plat_log("file: ASSERT FAILED read of %u bytes into unmapped %p refused (it would panic the kernel)", size, dst);
        return -1;
    }
    return read(fd, dst, size);
}

int pfd_open(const char *path, int flags, int mode)
{
    int fd = open(path, flags, mode);
    if (fd < 0 || fd >= PFD_MAX)
        return fd;
    lock();
    Pfd *p = &s_fd[fd];
    free(p->win);
    memset(p, 0, sizeof(*p));
    p->open = 1;
    p->writable = (flags & O_ACCMODE) != O_RDONLY;
    unlock();
    return fd;
}

int pfd_close(int fd)
{
    lock();
    Pfd *p = get(fd);
    if (p) {
        free(p->win);
        memset(p, 0, sizeof(*p));
    }
    unlock();
    return close(fd);
}

/* Read straight from the file at the logical position, bypassing the window. */
static int direct_read(int fd, Pfd *p, void *dst, unsigned int size)
{
    if (lseek(fd, p->pos, SEEK_SET) < 0)
        return -1;
    int n = checked_read(fd, dst, size);
    if (n > 0)
        p->pos += n;
    return n;
}

static int pfd_read_impl(int fd, void *dst, unsigned int size)
{
    lock();
    Pfd *p = get(fd);
    if (!p) {
        unlock();
        return checked_read(fd, dst, size);
    }
    if (!dst && size) {
        unlock();
        plat_log("file: ASSERT FAILED read of %u bytes into NULL refused", size);
        return -1;
    }
    int result;
    if (p->writable || size >= PFD_WINDOW / 2) {
        p->winLen = 0;
        result = direct_read(fd, p, dst, size);
        unlock();
        return result;
    }
    if (!p->win) {
        p->win = (unsigned char *)malloc(PFD_WINDOW);
        if (!p->win) {
            result = direct_read(fd, p, dst, size);
            unlock();
            return result;
        }
    }
    unsigned char *out = (unsigned char *)dst;
    unsigned int done = 0;
    while (done < size) {
        long off = p->pos - p->winStart;
        if (p->winLen <= 0 || off < 0 || off >= p->winLen) {
            if (lseek(fd, p->pos, SEEK_SET) < 0)
                break;
            int n = read(fd, p->win, PFD_WINDOW);
            if (n <= 0) {
                p->winLen = 0;
                break; /* end of file or error */
            }
            p->winStart = p->pos;
            p->winLen = n;
            off = 0;
        }
        unsigned int avail = (unsigned int)(p->winLen - off);
        unsigned int take = size - done < avail ? size - done : avail;
        memcpy(out + done, p->win + off, take);
        done += take;
        p->pos += take;
    }
    unlock();
    return (int)done;
}

/* PORT(perf): every SD read is timed for the performance log (no-op under -DPERF_OFF). */
int pfd_read(int fd, void *dst, unsigned int size)
{
#ifdef PERF_OFF
    return pfd_read_impl(fd, dst, size);
#else
    uint64_t t0 = svcGetSystemTick();
    int n = pfd_read_impl(fd, dst, size);
    plat_perf_note_sd(n > 0 ? (uint32_t)n : 0, (uint32_t)(svcGetSystemTick() - t0));
    return n;
#endif
}

int pfd_write(int fd, const void *src, unsigned int size)
{
    lock();
    Pfd *p = get(fd);
    if (!p) {
        unlock();
        return checked_write(fd, src, size);
    }
    p->winLen = 0;
    int n = -1;
    if (lseek(fd, p->pos, SEEK_SET) >= 0) {
        n = checked_write(fd, src, size);
        if (n > 0)
            p->pos += n;
    }
    unlock();
    return n;
}

long pfd_lseek(int fd, long offset, int whence)
{
    lock();
    Pfd *p = get(fd);
    if (!p) {
        unlock();
        return lseek(fd, offset, whence);
    }
    long np;
    if (whence == SEEK_SET) {
        np = offset;
    } else if (whence == SEEK_CUR) {
        np = p->pos + offset;
    } else {
        struct stat st;
        if (fstat(fd, &st) != 0) {
            unlock();
            return -1;
        }
        np = (long)st.st_size + offset;
    }
    if (np < 0) {
        unlock();
        return -1;
    }
    p->pos = np;
    unlock();
    return np;
}
