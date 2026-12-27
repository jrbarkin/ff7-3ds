/* Win32/DirectX/CRT types and constants needed only by the "minigame" area. Owned by that area.
 * Types and constants only. The software surface behind LPDIRECTDRAWSURFACE lives in
 * port/3ds/minigame_surface.c and has its own (non-Windows) names. */
#pragma once

#include <string.h>

/* ---- DirectDraw surface stand-in: a system-memory 16-bit pixel buffer ---- */
struct MiniSurface;
typedef struct MiniSurface *LPDIRECTDRAWSURFACE;

typedef struct _MINI_DDCOLORKEY {
    DWORD dwColorSpaceLowValue;
    DWORD dwColorSpaceHighValue;
} DDCOLORKEY;

typedef struct _MINI_DDBLTFX {
    DWORD dwSize;
    DWORD dwDDFX;
    DWORD dwFillColor;
} DDBLTFX, *LPDDBLTFX;

#define DDBLT_COLORFILL 0x00000400
#define DDBLT_KEYSRC 0x00008000
#define DDBLTFAST_SRCCOLORKEY 0x00000001
#define DDCKEY_SRCBLT 0x00000008

#ifdef __cplusplus
extern "C" {
#endif
/* port/3ds/minigame_surface.c. Every function accepts a null or unknown surface and fails safely. */
LPDIRECTDRAWSURFACE mini_surface_create(int width, int height);
void mini_surface_destroy(LPDIRECTDRAWSURFACE s);
int mini_surface_lock(LPDIRECTDRAWSURFACE s, void **bits, unsigned int *pitch); /* nonzero on success */
void mini_surface_unlock(LPDIRECTDRAWSURFACE s);
void mini_surface_set_color_key(LPDIRECTDRAWSURFACE s, unsigned int colour, unsigned int flags);
/* Returns 1 on success, 0 on failure. srcRect/dstRect may be null (whole surface). */
int mini_surface_blt(LPDIRECTDRAWSURFACE dst, LPDIRECTDRAWSURFACE src, const RECT *srcRect, const RECT *dstRect, unsigned int flags, const DDBLTFX *fx);
int mini_surface_blt_fast(LPDIRECTDRAWSURFACE dst, int x, int y, LPDIRECTDRAWSURFACE src, const RECT *srcRect, unsigned int flags);
#ifdef __cplusplus
}
#endif

/* ---- MSVC CRT _splitpath, as an inline helper (no libc equivalent) ---- */
static inline void mini_splitpath(const char *path, char *drive, char *dir, char *fname, char *ext)
{
    const char *p = path, *lastSep = 0, *lastDot = 0, *rest, *q;
    size_t n;
    if (drive) drive[0] = 0;
    if (dir) dir[0] = 0;
    if (fname) fname[0] = 0;
    if (ext) ext[0] = 0;
    if (p[0] && p[1] == ':') {
        if (drive) { drive[0] = p[0]; drive[1] = ':'; drive[2] = 0; }
        p += 2;
    }
    for (rest = p; *rest; rest++) {
        if (*rest == '\\' || *rest == '/') lastSep = rest;
    }
    rest = lastSep ? lastSep + 1 : p;
    if (lastSep && dir) {
        n = (size_t)(lastSep + 1 - p);
        memcpy(dir, p, n);
        dir[n] = 0;
    }
    for (q = rest; *q; q++) if (*q == '.') lastDot = q;
    n = lastDot ? (size_t)(lastDot - rest) : strlen(rest);
    if (fname) { memcpy(fname, rest, n); fname[n] = 0; }
    if (lastDot && ext) strcpy(ext, lastDot);
}
#ifdef _splitpath
#undef _splitpath
#endif
#define _splitpath mini_splitpath

/* RECT setter (replaces the Win32 SetRect import). */
static inline void mini_set_rect(void *rect, int left, int top, int right, int bottom)
{
    int *r = (int *)rect; /* a RECT, or a layout-identical four-int struct as the condor code declares */
    r[0] = left;
    r[1] = top;
    r[2] = right;
    r[3] = bottom;
}
