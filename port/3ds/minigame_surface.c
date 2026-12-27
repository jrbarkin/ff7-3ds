/* Software stand-in for the DirectDraw offscreen surfaces the Chocobo and Fort Condor
 * minigames create. A surface is a system-memory 16-bit pixel buffer with an optional source
 * color key. Only surfaces created here are accepted; the engine's primary/back surfaces
 * (DirectDraw objects that no longer exist on the 3DS) are rejected, so callers that try to lock
 * or blit them fail safely.
 * PORT-STUB(minigame): the back/primary surfaces are not real; code that locks or blits them
 * does nothing until the graphics driver exposes a CPU framebuffer for them. */
#include <stdlib.h>
#include <string.h>
#include "platform.h"
#include "win32_compat.h"

#define MINI_SURFACE_MAGIC 0x4d535246u

struct MiniSurface {
    unsigned int magic;
    struct MiniSurface *next;
    int width, height, pitch;
    unsigned int colorKey;
    int colorKeyOn;
    unsigned short *bits;
};

static struct MiniSurface *s_list;

static struct MiniSurface *find(LPDIRECTDRAWSURFACE s)
{
    struct MiniSurface *p;
    for (p = s_list; p; p = p->next)
        if (p == s && p->magic == MINI_SURFACE_MAGIC) return p;
    return 0;
}

LPDIRECTDRAWSURFACE mini_surface_create(int width, int height)
{
    struct MiniSurface *s;
    if (width <= 0 || height <= 0) return 0;
    s = (struct MiniSurface *)calloc(1, sizeof(*s));
    if (!s) return 0;
    s->bits = (unsigned short *)calloc((size_t)width * (size_t)height, 2);
    if (!s->bits) { free(s); return 0; }
    s->magic = MINI_SURFACE_MAGIC;
    s->width = width;
    s->height = height;
    s->pitch = width * 2;
    s->next = s_list;
    s_list = s;
    return s;
}

void mini_surface_destroy(LPDIRECTDRAWSURFACE surf)
{
    struct MiniSurface **pp, *s = find(surf);
    if (!s) return;
    for (pp = &s_list; *pp != s; pp = &(*pp)->next) {}
    *pp = s->next;
    s->magic = 0;
    free(s->bits);
    free(s);
}

int mini_surface_lock(LPDIRECTDRAWSURFACE surf, void **bits, unsigned int *pitch)
{
    struct MiniSurface *s = find(surf);
    if (!s) return 0;
    *bits = s->bits;
    *pitch = (unsigned int)s->pitch;
    return 1;
}

void mini_surface_unlock(LPDIRECTDRAWSURFACE surf) { (void)surf; }

void mini_surface_set_color_key(LPDIRECTDRAWSURFACE surf, unsigned int colour, unsigned int flags)
{
    struct MiniSurface *s = find(surf);
    if (!s || !(flags & DDCKEY_SRCBLT)) return;
    s->colorKey = colour & 0xffff;
    s->colorKeyOn = 1;
}

static int clip_copy(struct MiniSurface *d, int dx, int dy, struct MiniSurface *s, int sx, int sy, int w, int h, int useKey)
{
    int x, y;
    if (sx < 0) { dx -= sx; w += sx; sx = 0; }
    if (sy < 0) { dy -= sy; h += sy; sy = 0; }
    if (dx < 0) { sx -= dx; w += dx; dx = 0; }
    if (dy < 0) { sy -= dy; h += dy; dy = 0; }
    if (sx + w > s->width) w = s->width - sx;
    if (sy + h > s->height) h = s->height - sy;
    if (dx + w > d->width) w = d->width - dx;
    if (dy + h > d->height) h = d->height - dy;
    if (w <= 0 || h <= 0) return 1;
    for (y = 0; y < h; y++) {
        const unsigned short *sp = s->bits + (size_t)(sy + y) * (size_t)s->width + sx;
        unsigned short *dp = d->bits + (size_t)(dy + y) * (size_t)d->width + dx;
        if (!useKey) {
            memmove(dp, sp, (size_t)w * 2);
        } else {
            for (x = 0; x < w; x++)
                if (sp[x] != s->colorKey) dp[x] = sp[x];
        }
    }
    return 1;
}

int mini_surface_blt(LPDIRECTDRAWSURFACE dst, LPDIRECTDRAWSURFACE src, const RECT *srcRect, const RECT *dstRect, unsigned int flags, const DDBLTFX *fx)
{
    struct MiniSurface *d = find(dst), *s;
    int dx, dy, w, h, x, y;
    int sx, sy, sw, sh;
    if (!d) return 0;
    dx = dstRect ? dstRect->left : 0;
    dy = dstRect ? dstRect->top : 0;
    w = dstRect ? dstRect->right - dstRect->left : d->width;
    h = dstRect ? dstRect->bottom - dstRect->top : d->height;
    if (flags & DDBLT_COLORFILL) {
        unsigned short c = fx ? (unsigned short)fx->dwFillColor : 0;
        if (dx < 0) { w += dx; dx = 0; }
        if (dy < 0) { h += dy; dy = 0; }
        if (dx + w > d->width) w = d->width - dx;
        if (dy + h > d->height) h = d->height - dy;
        for (y = 0; y < h; y++)
            for (x = 0; x < w; x++) d->bits[(size_t)(dy + y) * (size_t)d->width + dx + x] = c;
        return 1;
    }
    s = find(src);
    if (!s) return 0;
    /* Same-size copy only; DirectDraw's stretch is not needed by the minigames' use. */
    sx = srcRect ? srcRect->left : 0;
    sy = srcRect ? srcRect->top : 0;
    sw = srcRect ? srcRect->right - srcRect->left : s->width;
    sh = srcRect ? srcRect->bottom - srcRect->top : s->height;
    if (sw < w) w = sw;
    if (sh < h) h = sh;
    return clip_copy(d, dx, dy, s, sx, sy, w, h, (flags & DDBLT_KEYSRC) && s->colorKeyOn);
}

int mini_surface_blt_fast(LPDIRECTDRAWSURFACE dst, int x, int y, LPDIRECTDRAWSURFACE src, const RECT *srcRect, unsigned int flags)
{
    struct MiniSurface *d = find(dst), *s = find(src);
    int sx, sy, sw, sh;
    if (!d || !s) return 0;
    sx = srcRect ? srcRect->left : 0;
    sy = srcRect ? srcRect->top : 0;
    sw = srcRect ? srcRect->right - srcRect->left : s->width;
    sh = srcRect ? srcRect->bottom - srcRect->top : s->height;
    return clip_copy(d, x, y, s, sx, sy, sw, sh, (flags & DDBLTFAST_SRCCOLORKEY) && s->colorKeyOn);
}
