/* Buffered file descriptors for the decomp's low-level file layer (is_lib.cpp, file.cpp).
 *
 * The game reads archives a few bytes at a time (LGP tables of contents in 20-byte records,
 * 2- and 4-byte fields). On the 3DS every read() on an sdmc: descriptor is a filesystem
 * service round trip, so unbuffered access makes opening flevel.lgp take minutes. These
 * wrappers keep a read-ahead window per descriptor and track the file position themselves.
 * Semantics match POSIX open/read/write/lseek/close for the calls the game makes, plus the PC's text mode for
 * reads (PFD_O_TEXT). */
#ifndef FF7_3DS_FILE_FDCACHE_H
#define FF7_3DS_FILE_FDCACHE_H

#ifdef __cplusplus
extern "C" {
#endif

/* The PC's _O_TEXT, for a read-only pfd_open: a read turns CR LF into LF and stops at Ctrl-Z, so it may return fewer
 * bytes than asked before the end. Sizes and positions stay those of the bytes on disk, as the PC's _filelength,
 * _lseek and _tell give them. Not a newlib flag: pfd_open keeps it from open(). */
#define PFD_O_TEXT 0x40000000

int pfd_open(const char *path, int flags, int mode);
int pfd_close(int fd);
int pfd_read(int fd, void *dst, unsigned int size);
int pfd_write(int fd, const void *src, unsigned int size);
long pfd_lseek(int fd, long offset, int whence);

#ifdef __cplusplus
}
#endif

#endif
