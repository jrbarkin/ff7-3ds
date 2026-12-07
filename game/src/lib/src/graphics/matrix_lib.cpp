// src/lib/src/graphics/matrix_lib.cpp
// Original: unknown (no retail __FILE__ path names this TU)
// Contents: Matrix routines written as assembly or x87 code: identity, multiply, concatenate, rotate and
//   transform.

/* C++ TU (retail .cpp); extern "C" keeps C symbol linkage. */
#include <string.h>
#include "lib/api/graphics.h"
#include "lib/api/mem.h"
#include "lib/types/polygon.h"
#include "lib/api/polygon.h"
extern "C" {

/*
 * Assembly writes float one at the four diagonal4x4 entries and zero to all twelve others, forming
 * identity across 64 bytes.
 */
// FUNCTION: FF7 0x0066c4f0
void __cdecl SetIdentityMatrix4x4(void *matrix)
{
    float *m = (float *)matrix;
    int i;
    for (i = 0; i < 16; i++) {
        m[i] = 0.0f;
    }
    m[0] = 1.0f;
    m[5] = 1.0f;
    m[10] = 1.0f;
    m[15] = 1.0f;
}

/*
 * Assembly zeroes indices 3, 7, 11, 12, 13, 14 and writes float one at 15, preserving the
 * leading3x3 rotation entries.
 */
// FUNCTION: FF7 0x0066c53c
void __cdecl ClearMatrixTranslationAndW(void *m)
{
    float *f = (float *)m;
    f[3] = 0.0f;
    f[7] = 0.0f;
    f[11] = 0.0f;
    f[12] = 0.0f;
    f[13] = 0.0f;
    f[14] = 0.0f;
    f[15] = 1.0f;
}

/*
 * Uses a scheduled x87 instruction sequence to multiply only the upper-left three-by-three blocks
 * of a and b, storing the nine row-by-column sums at output offsets 0/4/8, 0x10/0x14/0x18, and
 * 0x20/0x24/0x28. Leaves the remaining seven floats of the nominal four-by-four output untouched.
 * Reads timestamp counters before and after and computes their difference into a local eight-byte
 * buffer without exposing it. Input/output aliasing is not generally safe because stores occur
 * before all source reads.
 */
// FUNCTION: FF7 0x0066c56e
void __cdecl MultiplyMatrix4x4Core(void *a, void *b, void *out)
{
    /* x87 ran at 53-bit precision: products and sums in double, rounded to float on store.
     * Results go through a temporary so out may alias a or b. The retail RDTSC profiling pair
     * around the asm only fed an unused local and is dropped. */
    const float *fa = (const float *)a;
    const float *fb = (const float *)b;
    float t[12];
    int r, c;
    for (r = 0; r < 3; r++) {
        for (c = 0; c < 3; c++) {
            t[r * 4 + c] = (float)((double)fa[r * 4] * fb[c] + (double)fa[r * 4 + 1] * fb[4 + c] + (double)fa[r * 4 + 2] * fb[8 + c]);
        }
    }
    for (r = 0; r < 3; r++) {
        for (c = 0; c < 3; c++) {
            ((float *)out)[r * 4 + c] = t[r * 4 + c];
        }
    }
}

/*
 * Writes all 16 output floats as the product of a and the transpose of b: each result is a dot
 * product between an a row and a b row. Uses a single scheduled x87 assembly block without calls
 * or temporary output storage; overlapping output with either input can overwrite elements before
 * later loads.
 */
// FUNCTION: FF7 0x0066c6cd
void __cdecl MultiplyMatrix4x4ByTranspose(void *a, void *b, void *out)
{
    const float *fa = (const float *)a;
    const float *fb = (const float *)b;
    float t[16];
    int r, c;
    for (r = 0; r < 4; r++) {
        for (c = 0; c < 4; c++) {
            t[r * 4 + c] = (float)(((double)fa[r * 4] * fb[c * 4] + (double)fa[r * 4 + 1] * fb[c * 4 + 1]) +
                                   ((double)fa[r * 4 + 2] * fb[c * 4 + 2] + (double)fa[r * 4 + 3] * fb[c * 4 + 3]));
        }
    }
    memcpy(out, t, sizeof(t));
}

// Writes all sixteen floats of out with the full 4x4 product of a and b, where out[i][j] is the dot
// product of row i of a and column j of b. It is one hand-scheduled FPU __asm block, and the
// function has no locals and no calls.
// FUNCTION: FF7 0x0066c984
void __cdecl MultiplyMatrix4x4Full(void *a, void *b, void *out)
{
    const float *fa = (const float *)a;
    const float *fb = (const float *)b;
    float t[16];
    int r, c;
    for (r = 0; r < 4; r++) {
        for (c = 0; c < 4; c++) {
            t[r * 4 + c] = (float)(((double)fa[r * 4] * fb[c] + (double)fa[r * 4 + 1] * fb[4 + c]) +
                                   ((double)fa[r * 4 + 2] * fb[8 + c] + (double)fa[r * 4 + 3] * fb[12 + c]));
        }
    }
    memcpy(out, t, sizeof(t));
}

// Concatenates two affine 4x4 float matrices into out. The 3x3 block at offsets 0..8, 0x10..0x18
// and 0x20..0x28 is a's 3x3 block times b's 3x3 block. The translation row at 0x30, 0x34 and 0x38
// is a's translation row through b's 3x3 block plus b's translation row. The fourth column at 0xC,
// 0x1C, 0x2C and 0x3C is never written. It is one hand-scheduled FPU __asm block.
// FUNCTION: FF7 0x0066cc3b
void __cdecl ConcatAffineMatrix4x4(void *a, void *b, void *out)
{
    const float *fa = (const float *)a;
    const float *fb = (const float *)b;
    float t[12];
    int r, c;
    for (r = 0; r < 4; r++) {
        for (c = 0; c < 3; c++) {
            double s = (double)fa[r * 4] * fb[c] + (double)fa[r * 4 + 1] * fb[4 + c] + (double)fa[r * 4 + 2] * fb[8 + c];
            if (r == 3) {
                s += fb[12 + c];
            }
            t[r * 3 + c] = (float)s;
        }
    }
    /* column 3 (0xC, 0x1C, 0x2C, 0x3C) is never written */
    for (r = 0; r < 4; r++) {
        for (c = 0; c < 3; c++) {
            ((float *)out)[r * 4 + c] = t[r * 3 + c];
        }
    }
}

/*
 * Assembly computes three row-vector dot products against matrix columns using the input float x,
 * y, z and stores three floats. Translation and fourth components are ignored; x87 operation order
 * is explicit.
 */
// FUNCTION: FF7 0x0066cdd6
void __cdecl RotateVector3RowVec(void *matrix, void *point, void *out)
{
    const float *m = (const float *)matrix;
    const float *p = (const float *)point;
    float x = p[0], y = p[1], z = p[2];
    float *o = (float *)out;
    int j;
    float t[3];
    for (j = 0; j < 3; j++) {
        t[j] = (float)((double)m[j] * x + (double)m[4 + j] * y + (double)m[8 + j] * z);
    }
    o[0] = t[0];
    o[1] = t[1];
    o[2] = t[2];
}

/*
 * x87 assembly multiplies input XYZ by four columns of4x4 float matrix plus translation and stores
 * four output floats, with explicit staged multiply/add order and interleaved stores. Does not
 * read input W; point/matrix alias with output can affect later rereads. Extended precision and
 * rounding follow x87 stores.
 */
// FUNCTION: FF7 0x0066ce40
void __cdecl TransformPointByMatrix4x4(void *matrix, void *point, void *out)
{
    const float *m = (const float *)matrix;
    const float *p = (const float *)point;
    float x = p[0], y = p[1], z = p[2];
    float *o = (float *)out;
    int j;
    float t[4];
    for (j = 0; j < 4; j++) {
        t[j] = (float)((double)m[j] * x + (double)m[4 + j] * y + (double)m[8 + j] * z + m[12 + j]);
    }
    o[0] = t[0];
    o[1] = t[1];
    o[2] = t[2];
    o[3] = t[3];
}

/*
 * Assembly computes row-vector three-component rotation and adds matrix translation floats at
 * 0x30, 0x34, 0x38 before storing output x, y, z. Fourth components are ignored; x87 order is
 * explicit.
 */
// FUNCTION: FF7 0x0066ced8
void __cdecl TransformPoint3RowVec(void *matrix, void *point, void *out)
{
    const float *m = (const float *)matrix;
    const float *p = (const float *)point;
    float x = p[0], y = p[1], z = p[2];
    float *o = (float *)out;
    int j;
    float t[3];
    for (j = 0; j < 3; j++) {
        t[j] = (float)((double)m[j] * x + (double)m[4 + j] * y + (double)m[8 + j] * z + m[12 + j]);
    }
    o[0] = t[0];
    o[1] = t[1];
    o[2] = t[2];
}

/*
 * Assembly computes only point dot matrix column z plus translation 0x38 and stores out+eight.
 * Other output components are untouched.
 */
// FUNCTION: FF7 0x0066cf4d
void __cdecl TransformPointDepthOnly(float *matrix, float *point, float *out)
{
    out[2] = (float)((double)matrix[2] * point[0] + (double)matrix[6] * point[1] + (double)matrix[10] * point[2] + matrix[14]);
}

/*
 * Assembly computes three column-vector dot products against matrix rows from input float x, y, z
 * and stores three floats without translation. x87 order is explicit.
 */
// FUNCTION: FF7 0x0066cf7e
void __cdecl RotateVector3ColVec(void *matrix, void *point, void *out)
{
    const float *m = (const float *)matrix;
    const float *p = (const float *)point;
    float x = p[0], y = p[1], z = p[2];
    float *o = (float *)out;
    int j;
    float t[3];
    for (j = 0; j < 3; j++) {
        t[j] = (float)((double)m[j * 4] * x + (double)m[j * 4 + 1] * y + (double)m[j * 4 + 2] * z);
    }
    o[0] = t[0];
    o[1] = t[1];
    o[2] = t[2];
}

/*
 * Assembly computes three column-vector rotation dot products and adds translation floats at 0xC,
 * 0x1C, 0x2C, then stores output x, y, z. Fourth components are ignored; x87 order is explicit.
 */
// FUNCTION: FF7 0x0066cfe8
void __cdecl TransformPoint3ColVec(float *matrix, float *point, float *out)
{
    float x = point[0], y = point[1], z = point[2];
    int j;
    float t[3];
    for (j = 0; j < 3; j++) {
        t[j] = (float)((double)matrix[j * 4] * x + (double)matrix[j * 4 + 1] * y + (double)matrix[j * 4 + 2] * z + matrix[j * 4 + 3]);
    }
    out[0] = t[0];
    out[1] = t[1];
    out[2] = t[2];
}
} /* extern "C" */
