/* Win32/DirectX/CRT types and constants needed only by the "file" area. Owned by that area.
 *
 * Types and constants of the MSVC CRT file layer (struct _finddata_t, _A_* attributes, _O_BINARY)
 * plus the declarations of the port's native file services (port/3ds/file_*.c). The old CRT
 * spellings _splitpath, _makepath, _getcwd, _chdir, _mkdir and _unlink are renamed to those
 * services by macro, so code of other areas that still uses them compiles and runs natively. */
#pragma once

/* Pull the newlib headers in first, so the renaming macros at the end cannot hit their prototypes. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/stat.h>

#ifdef __cplusplus
extern "C" {
#endif

/* <io.h> findfirst types. Fields are 32-bit like MSVC's 32-bit time_t version, whatever time_t is here. */
#define _A_NORMAL 0x00
#define _A_RDONLY 0x01
#define _A_HIDDEN 0x02
#define _A_SYSTEM 0x04
#define _A_SUBDIR 0x10
#define _A_ARCH 0x20

struct _finddata_t {
    unsigned attrib;
    long time_create;
    long time_access;
    long time_write;
    unsigned long size;
    char name[260];
};

/* <fcntl.h> value the game passes to FileOpenLL; the native code ignores the text/binary distinction. */
#define _O_BINARY 0x8000

/* port/3ds/file_dir.c: directory enumeration with Windows wildcard semantics on a mapped directory. */
long plat_findfirst(const char *pattern, struct _finddata_t *found); /* -1 when nothing matches */
int plat_findnext(long handle, struct _finddata_t *found);           /* 0, or -1 at the end */
int plat_findclose(long handle);

/* port/3ds/file_paths.c */
void plat_splitpath(const char *path, char *drive, char *dir, char *fname, char *ext);
void plat_makepath(char *path, const char *drive, const char *dir, const char *fname, const char *ext);
/* The game's current directory is virtual (a mapped sdmc: path); nothing calls the OS chdir. */
char *plat_file_getcwd(char *buf, int cap);
int plat_file_chdir(const char *dir);   /* 0, or -1 when the mapped directory does not exist */
int plat_file_mkdir(const char *dir);   /* creates missing parents too; 0, or -1 (also when it exists) */
int plat_file_unlink(const char *path); /* 0, or -1 */
/* Create the parent directories of an already mapped path (for writes). */
void plat_file_mkparents(const char *mapped_path);

#ifdef __cplusplus
}
#endif

#define _splitpath plat_splitpath
#define _makepath plat_makepath
#define _getcwd plat_file_getcwd
#define _chdir plat_file_chdir
#define _mkdir plat_file_mkdir
#define _unlink plat_file_unlink
