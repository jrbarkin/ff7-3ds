/* The few symbols of the DirectDraw software rasterizer that code still in the 3DS build calls.
 * The rasterizer itself (game/src/lib/src/graphics/sw/ and graphics_raster_ files,
 * graphics_surface_pixel_raster.cpp) is excluded by the lead; the 3DS draws through the Citro3D
 * driver. Written in C without the decomp headers: the functions keep the decomp's names and
 * cdecl argument lists (32-bit ints carry surface addresses, as in the decomp). */
#include <stdint.h>
#include <string.h>

#include "platform.h"

/* GfxEngineContext::rasterBase at +0x930 points at a software surface record; its width and
 * height ints sit at +0x24 and +0x28 (SwSurfaceInfo). The Citro3D driver never sets it. */
#define ENGINE_RASTER_BASE_OFFSET 0x930
#define SURFACE_WIDTH_OFFSET 0x24
#define SURFACE_HEIGHT_OFFSET 0x28

/* Retrieves surface dimensions from the engine context: writes {width, height} to sizeOut and
 * returns 1, or returns 0 when no software surface record exists (always, on the 3DS). */
int Blit_CopyContextSurfaceSize(void *sizeOut, void *engine)
{
    char *surface = *(char **)((char *)engine + ENGINE_RASTER_BASE_OFFSET);

    if (surface == 0) {
        return 0;
    }
    memcpy((char *)sizeOut, surface + SURFACE_WIDTH_OFFSET, 4);
    memcpy((char *)sizeOut + 4, surface + SURFACE_HEIGHT_OFFSET, 4);
    return 1;
}

static char *surface_origin(int base, int x, int y, int pitch)
{
    return (char *)(uintptr_t)(uint32_t)base + (int)((int64_t)y * pitch) + x * 2;
}

/* Copies a rectangle of a 16-bit surface as dwords: widthBytes>>1 dwords per row (at least one),
 * height rows (at least one). Rows advance by their own pitch. Retail's do-while loops. */
void Gfx_CopySurfaceRectDwords(int widthBytes, int height, int srcX, int srcY, int srcPitch, int srcBase,
                               int dstX, int dstY, int dstPitch, int dstBase)
{
    char *src = surface_origin(srcBase, srcX, srcY, srcPitch);
    char *dst = surface_origin(dstBase, dstX, dstY, dstPitch);
    uint32_t dwords = (uint32_t)widthBytes >> 1;

    if ((int32_t)dwords < 1) {
        dwords = 1;
    }
    do {
        memcpy(dst, src, (size_t)dwords * 4);
        src += srcPitch;
        dst += dstPitch;
        height--;
    } while (height > 0);
}

/* Copies a 16-bit rectangle at 2x scale: every source pixel becomes two pixels on two
 * destination rows. widthPixels (at least one) pixels per row, height (at least one) rows. */
void Gfx_CopySurfaceRectDoubled16(int widthPixels, int height, int srcX, int srcY, int srcPitch, int srcBase,
                                  int dstX, int dstY, int dstPitch, int dstBase)
{
    char *src = surface_origin(srcBase, srcX, srcY, srcPitch);
    char *dst = surface_origin(dstBase, dstX, dstY, dstPitch);

    do {
        char *s = src;
        char *d0 = dst;
        char *d1 = dst + dstPitch;
        int n = widthPixels;

        do {
            uint16_t px;
            uint32_t both;

            memcpy(&px, s, 2);
            s += 2;
            both = ((uint32_t)px << 16) | px;
            memcpy(d0, &both, 4);
            d0 += 4;
            memcpy(d1, &both, 4);
            d1 += 4;
            n--;
        } while (n > 0);
        src += srcPitch;
        dst += dstPitch * 2;
        height--;
    } while (height > 0);
}

/* The decomp defines Gfx_DebugPrint in lib/src/graphics/dx_dbg.cpp (shell area). The brief lists
 * it as defined by the excluded sw_vert.cpp (which only calls it), so a weak fallback keeps the
 * symbol defined here; dx_dbg.cpp's strong definition wins at link time when it is built. */
__attribute__((weak)) void Gfx_DebugPrint(const char *message)
{
    plat_log("%s", message);
}

/*
 * Weak fallback for Matrix4x4Invert. The real definition lives in
 * game/src/lib/src/graphics/dx_mat.cpp (gfx area) and wins at link time; this
 * one only exists so the asm objects (snobo_clipper) never see it undefined
 * while dx_mat.cpp is still being ported. Same contract: general 4x4 inverse
 * (cofactors / determinant) of the 16 floats at `matrix` written to `output`;
 * returns 1 on success, 0 (output untouched) when the determinant is 0.
 */
__attribute__((weak)) int Matrix4x4Invert(int matrix, void *output)
{
    const float *m = (const float *)(unsigned long)matrix;
    float *out = (float *)output;
    double a[16], inv[16], det;
    int i;

    for (i = 0; i < 16; i++)
        a[i] = m[i];

    inv[0]  =  a[5]*a[10]*a[15] - a[5]*a[11]*a[14] - a[9]*a[6]*a[15] + a[9]*a[7]*a[14] + a[13]*a[6]*a[11] - a[13]*a[7]*a[10];
    inv[4]  = -a[4]*a[10]*a[15] + a[4]*a[11]*a[14] + a[8]*a[6]*a[15] - a[8]*a[7]*a[14] - a[12]*a[6]*a[11] + a[12]*a[7]*a[10];
    inv[8]  =  a[4]*a[9]*a[15] - a[4]*a[11]*a[13] - a[8]*a[5]*a[15] + a[8]*a[7]*a[13] + a[12]*a[5]*a[11] - a[12]*a[7]*a[9];
    inv[12] = -a[4]*a[9]*a[14] + a[4]*a[10]*a[13] + a[8]*a[5]*a[14] - a[8]*a[6]*a[13] - a[12]*a[5]*a[10] + a[12]*a[6]*a[9];
    inv[1]  = -a[1]*a[10]*a[15] + a[1]*a[11]*a[14] + a[9]*a[2]*a[15] - a[9]*a[3]*a[14] - a[13]*a[2]*a[11] + a[13]*a[3]*a[10];
    inv[5]  =  a[0]*a[10]*a[15] - a[0]*a[11]*a[14] - a[8]*a[2]*a[15] + a[8]*a[3]*a[14] + a[12]*a[2]*a[11] - a[12]*a[3]*a[10];
    inv[9]  = -a[0]*a[9]*a[15] + a[0]*a[11]*a[13] + a[8]*a[1]*a[15] - a[8]*a[3]*a[13] - a[12]*a[1]*a[11] + a[12]*a[3]*a[9];
    inv[13] =  a[0]*a[9]*a[14] - a[0]*a[10]*a[13] - a[8]*a[1]*a[14] + a[8]*a[2]*a[13] + a[12]*a[1]*a[10] - a[12]*a[2]*a[9];
    inv[2]  =  a[1]*a[6]*a[15] - a[1]*a[7]*a[14] - a[5]*a[2]*a[15] + a[5]*a[3]*a[14] + a[13]*a[2]*a[7] - a[13]*a[3]*a[6];
    inv[6]  = -a[0]*a[6]*a[15] + a[0]*a[7]*a[14] + a[4]*a[2]*a[15] - a[4]*a[3]*a[14] - a[12]*a[2]*a[7] + a[12]*a[3]*a[6];
    inv[10] =  a[0]*a[5]*a[15] - a[0]*a[7]*a[13] - a[4]*a[1]*a[15] + a[4]*a[3]*a[13] + a[12]*a[1]*a[7] - a[12]*a[3]*a[5];
    inv[14] = -a[0]*a[5]*a[14] + a[0]*a[6]*a[13] + a[4]*a[1]*a[14] - a[4]*a[2]*a[13] - a[12]*a[1]*a[6] + a[12]*a[2]*a[5];
    inv[3]  = -a[1]*a[6]*a[11] + a[1]*a[7]*a[10] + a[5]*a[2]*a[11] - a[5]*a[3]*a[10] - a[9]*a[2]*a[7] + a[9]*a[3]*a[6];
    inv[7]  =  a[0]*a[6]*a[11] - a[0]*a[7]*a[10] - a[4]*a[2]*a[11] + a[4]*a[3]*a[10] + a[8]*a[2]*a[7] - a[8]*a[3]*a[6];
    inv[11] = -a[0]*a[5]*a[11] + a[0]*a[7]*a[9] + a[4]*a[1]*a[11] - a[4]*a[3]*a[9] - a[8]*a[1]*a[7] + a[8]*a[3]*a[5];
    inv[15] =  a[0]*a[5]*a[10] - a[0]*a[6]*a[9] - a[4]*a[1]*a[10] + a[4]*a[2]*a[9] + a[8]*a[1]*a[6] - a[8]*a[2]*a[5];

    det = a[0]*inv[0] + a[1]*inv[4] + a[2]*inv[8] + a[3]*inv[12];
    if ((float)det == 0.0f)
        return 0;
    for (i = 0; i < 16; i++)
        out[i] = (float)(inv[i] / det);
    return 1;
}
