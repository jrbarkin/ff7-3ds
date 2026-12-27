/* Small native helpers for the field, battle and world-map code (area "field").
 * They replace the few CRT/Win32 calls those files made with plain C that behaves the same. Header
 * only (static inline) so decomp translation units, C and C++, can include it. */
#ifndef FF7_3DS_FIELD_SUPPORT_H
#define FF7_3DS_FIELD_SUPPORT_H

#include <string.h>
#include "win32/base.h"
#include "platform.h"

/* MSVC _splitpath semantics for the paths the game builds ("c:\ff7\field\x.hrc", "a/b.ext", "name"):
 * drive is "X:" when the path starts with a drive letter, dir is everything up to and including the
 * last slash, fname is the rest up to the last '.', ext is the last '.' and what follows. Any output
 * may be null. The caller's buffers are at least _MAX_DRIVE / _MAX_DIR / _MAX_FNAME / _MAX_EXT bytes. */
static inline void field_splitpath(const char *path, char *drive, char *dir, char *fname, char *ext)
{
    const char *p = path;
    const char *lastSlash = 0;
    const char *lastDot = 0;
    const char *q;
    size_t n;

    if (drive) {
        drive[0] = 0;
    }
    if (p[0] != 0 && p[1] == ':') {
        if (drive) {
            drive[0] = p[0];
            drive[1] = ':';
            drive[2] = 0;
        }
        p += 2;
    }
    for (q = p; *q; q++) {
        if (*q == '\\' || *q == '/') {
            lastSlash = q;
        }
    }
    if (lastSlash) {
        n = (size_t)(lastSlash + 1 - p);
        if (dir) {
            memcpy(dir, p, n);
            dir[n] = 0;
        }
        p = lastSlash + 1;
    } else if (dir) {
        dir[0] = 0;
    }
    for (q = p; *q; q++) {
        if (*q == '.') {
            lastDot = q;
        }
    }
    if (lastDot) {
        n = (size_t)(lastDot - p);
        if (fname) {
            memcpy(fname, p, n);
            fname[n] = 0;
        }
        if (ext) {
            strcpy(ext, lastDot);
        }
    } else {
        if (fname) {
            strcpy(fname, p);
        }
        if (ext) {
            ext[0] = 0;
        }
    }
}

/* Fills a RECT-shaped block of four 32-bit ints (left, top, right, bottom). */
static inline void field_setrect(void *rect, int left, int top, int right, int bottom)
{
    int *r = (int *)rect;

    r[0] = left;
    r[1] = top;
    r[2] = right;
    r[3] = bottom;
}

#endif
