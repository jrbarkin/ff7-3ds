/* Host test of port/3ds/tex_tile.h: the direct RGB565 upload (tex_tile_rgb565) must write exactly the bytes of
 * the general path, NSurface::convert's ARGB expansion of the pixels (copied below from port/3ds/gfx_com.cpp)
 * tiled by tex_tile_argb as GFXN_TEX_RGB565. Random pixels; the movie's 256x256 and 64x256 surfaces, padded
 * sizes and an unaligned source (the texel-by-texel branch). tools/ci_selftests.py builds and runs it:
 *     cc -O2 -Wall -I port/3ds tools/tex_tile_test.c -o tex_tile_test && ./tex_tile_test
 * Prints one line per case; exits 1 if any texel differs. */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "tex_tile.h"

/* port/3ds/gfx_com.cpp's expand, verbatim. */
static inline uint32_t expand(uint32_t v, int bits)
{
    if (bits >= 8)
        return v >> (bits - 8);
    if (bits == 0)
        return 0;
    uint32_t r = v << (8 - bits);
    r |= r >> bits;
    if (bits <= 2)
        r |= r >> (2 * bits);
    return r > 255 ? 255 : r;
}

/* NSurface::convert's loop for a 16-bit, non-indexed, unkeyed source with masks F800/07E0/001F and no alpha. */
static void convert_argb(uint32_t *out, const uint8_t *mem, int w, int h, int pitch)
{
    const unsigned rm = 0xF800, gm = 0x07E0, bm = 0x001F;
    const int rb = 5, gb = 6, bb = 5, rs = 11, gs = 5, bs = 0;
    for (int y = 0; y < h; y++) {
        const uint8_t *row = mem + (size_t)y * pitch;
        uint32_t *o = out + (size_t)y * w;
        for (int x = 0; x < w; x++) {
            uint32_t px, a = 255, r, g, b;
            uint16_t v;
            memcpy(&v, row + (size_t)x * 2, 2);
            px = v;
            r = expand((px & rm) >> rs, rb);
            g = expand((px & gm) >> gs, gb);
            b = expand((px & bm) >> bs, bb);
            o[x] = (a << 24) | (r << 16) | (g << 8) | b;
        }
    }
}

static int pow2_at_least(int n)
{
    int p = 8;
    while (p < n)
        p <<= 1;
    return p;
}

static uint32_t rng = 0x12345678u;
static uint32_t next(void)
{
    rng = rng * 1664525u + 1013904223u;
    return rng >> 8;
}

static const uint16_t extremes[4] = {0x0000, 0xFFFF, 0xF800, 0x07E0};

static int run_case(int w, int h, int pitch, int offset, int reps)
{
    const int tw = pow2_at_least(w), th = pow2_at_least(h);
    uint8_t *buf = (uint8_t *)malloc((size_t)pitch * h + 8);
    uint32_t *argb = (uint32_t *)malloc((size_t)w * h * 4);
    uint16_t *ref = (uint16_t *)malloc((size_t)tw * th * 2);
    uint16_t *got = (uint16_t *)malloc((size_t)tw * th * 2);
    long bad = 0;
    for (int rep = 0; rep < reps; rep++) {
        uint8_t *mem = buf + offset;
        for (size_t i = 0; i < (size_t)pitch * h; i++)
            mem[i] = (uint8_t)next();
        if (rep == 0) /* the extremes */
            for (int x = 0; x < w && x < 4; x++)
                memcpy(mem + x * 2, &extremes[x], 2);
        convert_argb(argb, mem, w, h, pitch);
        memset(ref, 0xA5, (size_t)tw * th * 2);
        memset(got, 0x5A, (size_t)tw * th * 2);
        tex_tile_argb(ref, TEX_TILE_RGB565, tw, th, w, h, argb);
        tex_tile_rgb565(got, tw, th, mem, w, h, pitch);
        for (int i = 0; i < tw * th; i++)
            if (memcmp(ref + i, got + i, 2) != 0)
                bad++;
    }
    printf("%s %dx%d in %dx%d, pitch %d, offset %d, %d images: %ld texels differ\n", bad ? "FAIL" : "ok  ", w, h, tw, th,
           pitch, offset, reps, bad);
    free(buf);
    free(argb);
    free(ref);
    free(got);
    return bad != 0;
}

int main(void)
{
    int fails = 0;
    fails += run_case(256, 256, 512, 0, 8); /* the movie's sts1 */
    fails += run_case(64, 256, 128, 0, 8);  /* the movie's sts2 */
    fails += run_case(256, 256, 520, 2, 4); /* unaligned: texel by texel */
    fails += run_case(40, 24, 80, 0, 8);    /* padded to 64x32 */
    fails += run_case(320, 224, 640, 0, 2); /* padded to 512x256 */
    fails += run_case(8, 8, 16, 0, 64);
    return fails ? 1 : 0;
}
