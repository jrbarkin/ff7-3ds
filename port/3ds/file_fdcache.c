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
    int n = read(fd, dst, size);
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
        return read(fd, dst, size);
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
        return write(fd, src, size);
    }
    p->winLen = 0;
    int n = -1;
    if (lseek(fd, p->pos, SEEK_SET) >= 0) {
        n = write(fd, src, size);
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
