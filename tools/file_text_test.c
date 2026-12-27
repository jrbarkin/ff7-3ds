/* Host test of the file layer's text mode (OpenFileEx's FILE_OPEN_READ_TEXT). The PC opens such a file with _O_TEXT:
 * a read turns CR LF into LF and stops at Ctrl-Z, while sizes and seek positions stay those of the bytes on disk.
 * Compiles the real port/3ds/file_fdcache.c; TEXT_OPEN_FLAGS and BINARY_OPEN_FLAGS are what OpenFileEx passes for
 * the two read modes, which tools/ci_selftests.py reads from game/src/lib/src/file/file.cpp. Built and run there:
 *     cc -DPERF_OFF -DTEXT_OPEN_FLAGS=... -DBINARY_OPEN_FLAGS=... -I tools/host_stubs -I port/3ds \
 *        tools/file_text_test.c port/3ds/file_fdcache.c -o file_text_test && ./file_text_test SCRATCH_FILE
 * Prints one line per case; exits 1 if any fails. No game data: the contents are made up. */
#include <fcntl.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

#include <3ds.h>

#include "file_fdcache.h"
#include "platform.h"

void plat_log(const char *fmt, ...)
{
    va_list ap;
    va_start(ap, fmt);
    vprintf(fmt, ap);
    va_end(ap);
    putchar('\n');
}

int svcQueryMemory(MemInfo *info, PageInfo *page, u32 addr)
{
    (void)page;
    (void)addr;
    info->base_addr = 0;
    info->size = UINTPTR_MAX;
    info->perm = MEMPERM_READ | MEMPERM_WRITE;
    info->state = MEMSTATE_PRIVATE;
    return 0;
}

static const char *path;
static int failures;

static void check(const char *name, int ok)
{
    printf("%s %s\n", ok ? "ok  " : "FAIL", name);
    failures += !ok;
}

static void put_file(const void *data, size_t n)
{
    FILE *f = fopen(path, "wb");
    if (!f || fwrite(data, 1, n, f) != n || fclose(f) != 0) {
        printf("FAIL cannot write %s\n", path);
        exit(1);
    }
}

/* One name, the way MusicLoadWaveNameIndex (sound.cpp) reads music.idx: a byte at a time up to the LF. */
static void read_name(int fd, char *name)
{
    int length = 0;
    do {
        if (!pfd_read(fd, &name[length++], 1))
            break;
    } while (name[length - 1] != 10);
    name[length - 1] = 0;
}

/* The file read to its end in chunks of `chunk` bytes (0: sizes that change from call to call). */
static size_t read_all(int flags, unsigned chunk, unsigned char *out)
{
    static const unsigned sizes[] = {1, 2, 3, 1, 7, 4096, 5, 40000, 2};
    int fd = pfd_open(path, flags, S_IRUSR);
    size_t total = 0;
    for (unsigned i = 0;; i++) {
        int n = pfd_read(fd, out + total, chunk ? chunk : sizes[i % (sizeof(sizes) / sizeof(sizes[0]))]);
        if (n <= 0)
            break;
        total += (size_t)n;
    }
    pfd_close(fd);
    return total;
}

/* A read of exactly `size` bytes returns exactly `want`. */
static int gives(int fd, unsigned size, const char *want)
{
    char got[64];
    int n = pfd_read(fd, got, size);
    return n == (int)strlen(want) && memcmp(got, want, (size_t)n) == 0;
}

int main(int argc, char **argv)
{
    if (argc != 2)
        return 2;
    path = argv[1];

    static const char index[] = "aa\r\nwind\r\nlast\r\n";
    put_file(index, sizeof(index) - 1);
    {
        char a[20], b[20], c[20], end[20];
        int fd = pfd_open(path, TEXT_OPEN_FLAGS, S_IRUSR);
        read_name(fd, a);
        long after_first = pfd_lseek(fd, 0, SEEK_CUR);
        read_name(fd, b);
        read_name(fd, c);
        read_name(fd, end);
        check("text: an index with CR LF gives names without a carriage return",
              !strcmp(a, "aa") && !strcmp(b, "wind") && !strcmp(c, "last") && !strcmp(end, ""));
        check("text: the position counts the bytes on disk", after_first == 4);
        check("text: the end of the file is the size on disk", pfd_lseek(fd, 0, SEEK_END) == (long)sizeof(index) - 1);
        pfd_lseek(fd, 4, SEEK_SET);
        read_name(fd, b);
        check("text: a seek goes to a byte on disk", !strcmp(b, "wind"));
        pfd_close(fd);
        fd = pfd_open(path, TEXT_OPEN_FLAGS, S_IRUSR);
        check("text: a read returns the translated count, less than asked", gives(fd, 10, "aa\nwind\n"));
        pfd_close(fd);
        fd = pfd_open(path, BINARY_OPEN_FLAGS, S_IRUSR);
        check("binary: the bytes are unchanged", gives(fd, 10, "aa\r\nwind\r\n"));
        pfd_close(fd);
    }

    put_file("ab\r\ncd\re\r", 9);
    {
        int fd = pfd_open(path, TEXT_OPEN_FLAGS, S_IRUSR);
        check("text: a chunk ending between CR and LF drops the CR", gives(fd, 3, "ab") && gives(fd, 1, "\n"));
        check("text: a lone CR stays, also at a chunk's end and at the end of the file",
              gives(fd, 3, "cd\r") && gives(fd, 8, "e\r") && gives(fd, 8, ""));
        pfd_close(fd);
    }

    put_file("ab\x1a" "cd", 5);
    {
        int fd = pfd_open(path, TEXT_OPEN_FLAGS, S_IRUSR);
        check("text: Ctrl-Z ends the file", gives(fd, 1, "a") && gives(fd, 8, "b") && gives(fd, 8, ""));
        pfd_lseek(fd, 3, SEEK_SET);
        check("text: a seek clears the Ctrl-Z end", gives(fd, 8, "cd"));
        pfd_close(fd);
    }

    /* Longer than the cache's 64 KiB window, dense in CR and LF, in several chunk sizes. */
    {
        enum { N = 200000 };
        static const char alphabet[] = "ab\r\n";
        static unsigned char data[N], want[N], got[N + 40000];
        unsigned seed = 12345, m = 0;
        for (int i = 0; i < N; i++) {
            seed = seed * 1103515245u + 12345u;
            data[i] = (unsigned char)alphabet[(seed >> 16) & 3];
        }
        for (int i = 0; i < N; i++)
            if (!(data[i] == '\r' && i + 1 < N && data[i + 1] == '\n'))
                want[m++] = data[i];
        put_file(data, N);
        static const unsigned chunks[] = {0, 1, 2, 3, 4096, 40000};
        int ok = 1;
        for (unsigned i = 0; i < sizeof(chunks) / sizeof(chunks[0]); i++)
            ok &= read_all(TEXT_OPEN_FLAGS, chunks[i], got) == m && !memcmp(got, want, m);
        check("text: 200000 bytes in any chunk sizes are the file with CR LF made LF", ok);
        ok = read_all(BINARY_OPEN_FLAGS, 0, got) == N && !memcmp(got, data, N);
        check("binary: 200000 bytes are unchanged", ok);
    }

    unlink(path);
    return failures != 0;
}
