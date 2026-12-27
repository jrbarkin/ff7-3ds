/* Texel tiling for the PICA200's textures: 8x8 tiles in rows from the top, Morton (Z) order inside a tile.
 * Plain C with no 3DS headers, so tools/tex_tile_test.c checks the two paths against each other on the host
 * (tools/ci_selftests.py builds and runs it). Owned by the gfx area; gfx_c3d.cpp is the only user on the console.
 *
 * tex_tile_argb is the general path (gfxn_tex_set_pixels): D3DCOLOR ARGB in, any of the four texture formats out.
 * tex_tile_rgb565 is the fast path (gfxn_tex_set_rgb565) for a 16-bit RGB565 source loaded into an RGB565
 * texture with no colour key, the movie's case: the texels are the source's own 16-bit values, only moved into
 * tile order. For that case it writes exactly the bytes the general path writes from NSurface::convert's ARGB
 * expansion (expanding 5 or 6 bits to 8 by repeating the top bits, then keeping the top 5 or 6, is the identity). */
#ifndef FF7_3DS_TEX_TILE_H
#define FF7_3DS_TEX_TILE_H

#include <stdint.h>
#include <string.h>

/* The texture formats, as gfx_native.h numbers them (GFXN_TEX_*). */
enum { TEX_TILE_RGBA8 = 0, TEX_TILE_RGBA4 = 1, TEX_TILE_RGB5A1 = 2, TEX_TILE_RGB565 = 3 };

static inline unsigned tex_morton8(unsigned x, unsigned y)
{
    return (x & 1) | ((y & 1) << 1) | ((x & 2) << 1) | ((y & 2) << 2) | ((x & 4) << 2) | ((y & 4) << 3);
}

/* argb: w x h, top row first. dst: the tw x th texture (tw, th multiples of 8, at least w and h); the last column
 * and row repeat into the padding. */
static inline void tex_tile_argb(void *dst, int fmt, int tw, int th, int w, int h, const uint32_t *argb)
{
    const int tilesX = tw / 8, tilesY = th / 8;
    for (int ty = 0; ty < tilesY; ty++) {
        for (int tx = 0; tx < tilesX; tx++) {
            unsigned base = (unsigned)(ty * tilesX + tx) * 64u;
            for (int y = 0; y < 8; y++) {
                int sy = ty * 8 + y;
                if (sy >= h) sy = h - 1;
                for (int x = 0; x < 8; x++) {
                    int sx = tx * 8 + x;
                    if (sx >= w) sx = w - 1;
                    uint32_t p = argb[sy * w + sx];
                    unsigned a = p >> 24, r = (p >> 16) & 255, gg = (p >> 8) & 255, b = p & 255;
                    unsigned at = base + tex_morton8((unsigned)x, (unsigned)y);
                    switch (fmt) {
                    case TEX_TILE_RGBA8:
                        ((uint32_t *)dst)[at] = (r << 24) | (gg << 16) | (b << 8) | a;
                        break;
                    case TEX_TILE_RGBA4:
                        ((uint16_t *)dst)[at] = (uint16_t)(((r >> 4) << 12) | ((gg >> 4) << 8) | ((b >> 4) << 4) | (a >> 4));
                        break;
                    case TEX_TILE_RGB565:
                        ((uint16_t *)dst)[at] = (uint16_t)(((r >> 3) << 11) | ((gg >> 2) << 5) | (b >> 3));
                        break;
                    default:
                        ((uint16_t *)dst)[at] = (uint16_t)(((r >> 3) << 11) | ((gg >> 3) << 6) | ((b >> 3) << 1) | (a >= 128 ? 1u : 0u));
                        break;
                    }
                }
            }
        }
    }
}

/* src: w x h RGB565 pixels, rows pitch bytes apart. dst: the tw x th RGB565 texture, padded as tex_tile_argb pads.
 * A source that fills the texture, with src and pitch 4-byte aligned (the movie's 256x256 and 64x256 surfaces),
 * moves two texels per word: in a tile, texels (2i, 2j), (2i+1, 2j), (2i, 2j+1), (2i+1, 2j+1) are four
 * consecutive halfwords, so each 2x2 block is the word at (2i, 2j) of row 2j followed by the same word of row
 * 2j+1. Anything else goes texel by texel. */
static inline void tex_tile_rgb565(uint16_t *dst, int tw, int th, const uint8_t *src, int w, int h, int pitch)
{
    const int tilesX = tw / 8, tilesY = th / 8;
    if (w == tw && h == th && ((uintptr_t)src & 3) == 0 && (pitch & 3) == 0 && ((uintptr_t)dst & 3) == 0) {
        uint32_t *d = (uint32_t *)dst;
        for (int ty = 0; ty < tilesY; ty++) {
            const uint8_t *band = src + (size_t)ty * 8 * (size_t)pitch;
            for (int tx = 0; tx < tilesX; tx++, d += 32) {
                const uint8_t *col = band + tx * 16;
                for (int by = 0; by < 4; by++) {
                    const uint32_t *r0 = (const uint32_t *)(const void *)(col + (size_t)(2 * by) * (size_t)pitch);
                    const uint32_t *r1 = (const uint32_t *)(const void *)(col + (size_t)(2 * by + 1) * (size_t)pitch);
                    for (int bx = 0; bx < 4; bx++) {
                        /* the block's first texel, (2bx, 2by), in halfwords: Morton bits 2..5; in words: half */
                        const unsigned k = (((unsigned)bx & 1) << 1) | (((unsigned)by & 1) << 2) | (((unsigned)bx & 2) << 2) |
                                           (((unsigned)by & 2) << 3);
                        d[k] = r0[bx];
                        d[k + 1] = r1[bx];
                    }
                }
            }
        }
        return;
    }
    for (int ty = 0; ty < tilesY; ty++) {
        for (int tx = 0; tx < tilesX; tx++) {
            uint16_t *base = dst + (size_t)(ty * tilesX + tx) * 64u;
            for (int y = 0; y < 8; y++) {
                int sy = ty * 8 + y;
                if (sy >= h) sy = h - 1;
                const uint8_t *row = src + (size_t)sy * (size_t)pitch;
                for (int x = 0; x < 8; x++) {
                    int sx = tx * 8 + x;
                    if (sx >= w) sx = w - 1;
                    uint16_t v;
                    memcpy(&v, row + (size_t)sx * 2, 2);
                    base[tex_morton8((unsigned)x, (unsigned)y)] = v;
                }
            }
        }
    }
}

#endif
