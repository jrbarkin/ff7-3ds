/* Buffered file descriptors for the decomp's low-level file layer (is_lib.cpp, file.cpp).
 *
 * The game reads archives a few bytes at a time (LGP tables of contents in 20-byte records,
 * 2- and 4-byte fields). On the 3DS every read() on an sdmc: descriptor is a filesystem
 * service round trip, so unbuffered access makes opening flevel.lgp take minutes. These
 * wrappers keep a read-ahead window per descriptor and track the file position themselves.
 * Semantics match POSIX open/read/write/lseek/close for the calls the game makes. */
#ifndef FF7_3DS_FILE_FDCACHE_H
#define FF7_3DS_FILE_FDCACHE_H

#ifdef __cplusplus
extern "C" {
#endif

int pfd_open(const char *path, int flags, int mode);
int pfd_close(int fd);
int pfd_read(int fd, void *dst, unsigned int size);
int pfd_write(int fd, const void *src, unsigned int size);
long pfd_lseek(int fd, long offset, int whence);

#ifdef __cplusplus
}
#endif

#endif
