// src/ff7/field/src/ad_list.cpp
// Original: C:\FF7\field\src\ad_list.cpp
// First 137 bytes are file-anchored; the extension is inferred from native layout.

/* C++ TU (retail .cpp); extern "C" keeps C symbol linkage. */
#include "ff7/api/field.h"
#include "lib/codegen.h"

#include "lib/api/mem.h"
#include "ff7/types/field.h"
#include "lib/types/graphics.h"
#include "lib/api/graphics.h"
#ifdef GFX_TRACE
#include "gfx_native.h"
#endif
extern "C" {

/* Small negative texture-coordinate bias (-7/4096, 0xBAE00000) used by the fallback renderer. */
#ifdef STEREO_MEASURE /* PORT(stereo): Stage 5c.0, the per-layer tile depth tally (port/3ds/stereo_measure.cpp) */
#include "gfx_native.h"
#define SM_TILE(z) gfxn_sm_tile((int)((z) * 1000000.0f))
#else
#define SM_TILE(z) ((void)0)
#endif
#define FIELD_AD_LIST_CORNER_BIAS (-0.001708984375f)

// clang-format off
// GLOBAL: FF7 0x00d00010
float g_FieldAdListMatrix_00 = 0.0f;
// GLOBAL: FF7 0x00d00014
float g_FieldAdListMatrix_01 = 0.0f;
// GLOBAL: FF7 0x00d00018
float g_FieldAdListMatrix_02 = 0.0f;
// GLOBAL: FF7 0x00d0001c
float g_FieldAdListMatrix_03 = 0.0f;
// GLOBAL: FF7 0x00d00020
float g_FieldAdListMatrix_10 = 0.0f;
// GLOBAL: FF7 0x00d00024
float g_FieldAdListMatrix_11 = 0.0f;
// GLOBAL: FF7 0x00d00028
float g_FieldAdListMatrix_12 = 0.0f;
// GLOBAL: FF7 0x00d0002c
float g_FieldAdListMatrix_13 = 0.0f;
// GLOBAL: FF7 0x00d00030
float g_FieldAdListMatrix_20 = 0.0f;
// GLOBAL: FF7 0x00d00034
float g_FieldAdListMatrix_21 = 0.0f;
// GLOBAL: FF7 0x00d00038
float g_FieldAdListMatrix_22 = 0.0f;
// GLOBAL: FF7 0x00d0003c
float g_FieldAdListMatrix_23 = 0.0f;
// GLOBAL: FF7 0x00d00040
float g_FieldAdListMatrix_30 = 0.0f;
// GLOBAL: FF7 0x00d00044
float g_FieldAdListMatrix_31 = 0.0f;
// GLOBAL: FF7 0x00d00048
float g_FieldAdListMatrix_32 = 0.0f;
// GLOBAL: FF7 0x00d0004c
float g_FieldAdListMatrix_33 = 0.0f;
// GLOBAL: FF7 0x00d00050
FieldAdListBank *g_pFieldAdListBuffer = 0;
unsigned char g_bssPad_00d00054[4] = {0};
// clang-format on

/*
 * Reallocates the field's 0x3F0A8-byte list block at g_pFieldAdListBuffer, freeing the previous one,
 * initialises it through Field_ResetAdListBankCounts and returns 1; 0 when the allocation failed.
 */
// FUNCTION: FF7 0x006463f0
int __cdecl Field_AllocAdListBuffer(void)
{
    if (g_pFieldAdListBuffer != 0) {
        // STRING: FF7 0x00907f64
        GameHeapFree(g_pFieldAdListBuffer, "C:\\FF7\\field\\src\\ad_list.cpp", 154);
    }
    // STRING: FF7 0x00907f84
    g_pFieldAdListBuffer = (FieldAdListBank *)GameHeapAllocRaw(258216, "C:\\FF7\\field\\src\\ad_list.cpp", 157);
    if (g_pFieldAdListBuffer == 0) {
        return 0;
    } else {
        Field_ResetAdListBankCounts();
        return 1;
    }
}

/*
 * Frees the ad_list buffer g_pFieldAdListBuffer if allocated.
 */
// FUNCTION: FF7 0x00646449
void __cdecl Field_FreeAdListBuffer(void)
{
    if (g_pFieldAdListBuffer != 0) {
        // STRING: FF7 0x00907fa4
        GameHeapFree(g_pFieldAdListBuffer, "C:\\FF7\\field\\src\\ad_list.cpp", 171);
        g_pFieldAdListBuffer = 0;
    }
}

/*
 * Empties the 42 (0x2A) banks of the ad list: sets every bank's entry count to 0 when the buffer exists.
 */
// FUNCTION: FF7 0x00646479
void __cdecl Field_ResetAdListBankCounts(void)
{
    int i;

    if (g_pFieldAdListBuffer != 0) {
        for (i = 0; i < 42; i++) {
            g_pFieldAdListBuffer[i].count = 0;
        }
    }
}

// Appends one tile to a bank of g_pFieldAdListBuffer, at the index given by the bank's current count.
// The entry gets posX (g_FieldDisplayOffsetX + offsetX), posY (g_FieldDisplayHeight + offsetY), depth,
// texU (attrB) and texV (attrC) as floats, and attrD as an int. The count is then incremented.
// FUNCTION: FF7 0x006464ba
void __cdecl Field_EmitBackgroundTile(float offsetX, float offsetY, float depthBits, float attrB, float attrC, int attrD, int bank)
{
    SM_TILE(depthBits);
    g_pFieldAdListBuffer[bank].entries[g_pFieldAdListBuffer[bank].count].posX = g_FieldDisplayOffsetX + offsetX;
    g_pFieldAdListBuffer[bank].entries[g_pFieldAdListBuffer[bank].count].posY = g_FieldDisplayHeight + offsetY;
    g_pFieldAdListBuffer[bank].entries[g_pFieldAdListBuffer[bank].count].depth = depthBits;
    g_pFieldAdListBuffer[bank].entries[g_pFieldAdListBuffer[bank].count].texU = attrB;
    g_pFieldAdListBuffer[bank].entries[g_pFieldAdListBuffer[bank].count].texV = attrC;
    g_pFieldAdListBuffer[bank].entries[g_pFieldAdListBuffer[bank].count].attrD = attrD;
    (g_pFieldAdListBuffer[bank].count)++;
}

/*
 * Builds the background tiles' quads for the frame: for each of the 42 background layers with
 * entries in g_pFieldAdListBuffer, acquires that many quads in the layer's batch node and writes
 * four vertices per tile from its position and depth, with rhw 1, the fade colour g_FieldFxFadeColor
 * and texture coordinates scaled by 1/16 (1/8 and a doubled x scale for a layer with hasDoubleSizeTiles
 * set). The corner offsets g_FieldAdListMatrix_* are a small negative bias (FIELD_AD_LIST_CORNER_BIAS) when the
 * engine context runs its fallback renderer, else zero.
 */
// FUNCTION: FF7 0x006465fb
void __cdecl Field_BuildBackgroundQuads(void)
{
    float texStep;
    GfxEngineContext *context;
    int entry;
    GfxTlVertex *pTlVertex;
    GfxTlVertex *lowerRight;
    GfxTlVertex *upperRightPtr;
    GfxTlVertex *lowerRemaining;
    GfxTlVertex *upperLeftPtr;
    GfxTlVertex *pBottomRight;
    GfxTlVertex *pTrVertex;
    GfxTlVertex *bottomLeftPtr;
    float quadSize;
    int bgLayer;

    context = GetEngineContext();
    if (context->fallbackFlag != 0 && context->fallbackUsed == 0) {
        g_FieldAdListMatrix_00 = FIELD_AD_LIST_CORNER_BIAS;
        g_FieldAdListMatrix_01 = FIELD_AD_LIST_CORNER_BIAS;
        g_FieldAdListMatrix_02 = 0.0f;
        g_FieldAdListMatrix_03 = 0.0f;
        g_FieldAdListMatrix_21 = FIELD_AD_LIST_CORNER_BIAS;
        g_FieldAdListMatrix_20 = FIELD_AD_LIST_CORNER_BIAS;
        g_FieldAdListMatrix_23 = 0.0f;
        g_FieldAdListMatrix_22 = 0.0f;
        g_FieldAdListMatrix_10 = FIELD_AD_LIST_CORNER_BIAS;
        g_FieldAdListMatrix_11 = FIELD_AD_LIST_CORNER_BIAS;
        g_FieldAdListMatrix_12 = 0.0f;
        g_FieldAdListMatrix_13 = 0.0f;
        g_FieldAdListMatrix_30 = FIELD_AD_LIST_CORNER_BIAS;
        g_FieldAdListMatrix_32 = FIELD_AD_LIST_CORNER_BIAS;
        g_FieldAdListMatrix_31 = 0.0f;
        g_FieldAdListMatrix_33 = 0.0f;
    } else {
        g_FieldAdListMatrix_00 = 0.0f;
        g_FieldAdListMatrix_01 = 0.0f;
        g_FieldAdListMatrix_02 = 0.0f;
        g_FieldAdListMatrix_03 = 0.0f;
        g_FieldAdListMatrix_21 = 0.0f;
        g_FieldAdListMatrix_20 = 0.0f;
        g_FieldAdListMatrix_23 = 0.0f;
        g_FieldAdListMatrix_22 = 0.0f;
        g_FieldAdListMatrix_10 = 0.0f;
        g_FieldAdListMatrix_11 = 0.0f;
        g_FieldAdListMatrix_12 = 0.0f;
        g_FieldAdListMatrix_13 = 0.0f;
        g_FieldAdListMatrix_30 = 0.0f;
        g_FieldAdListMatrix_32 = 0.0f;
        g_FieldAdListMatrix_31 = 0.0f;
        g_FieldAdListMatrix_33 = 0.0f;
    }
    for (bgLayer = 0; bgLayer < 0x2A; bgLayer++) {
        if (g_pFieldAdListBuffer[bgLayer].count > 0) {
            if (g_FieldLayers[bgLayer]->hasDoubleSizeTiles == 0) {
                texStep = 0.0625f;
                quadSize = g_FieldDisplayScaleX;
            } else {
                texStep = 0.125f;
                quadSize = g_FieldDisplayScaleX * 2.0f;
            }
            if (AcquireBatchNode(g_pFieldAdListBuffer[bgLayer].count, g_FieldLayers[bgLayer]->batch) != 0) {
                if (g_FieldLayers[bgLayer]->bytesPerPixel != 2) {
                    for (entry = 0; entry < g_pFieldAdListBuffer[bgLayer].count; entry++) {
                        *g_FieldLayers[bgLayer]->batch->colorSignedBytePtr = g_pFieldAdListBuffer[bgLayer].entries[entry].attrDByte;
                        g_FieldLayers[bgLayer]->batch->texturePage = g_pFieldAdListBuffer[bgLayer].entries[entry].attrD;
                        pTlVertex = g_FieldLayers[bgLayer]->batch->vertices;
                        pTlVertex->xBits = g_pFieldAdListBuffer[bgLayer].entries[entry].posXBits;
                        pTlVertex->yBits = g_pFieldAdListBuffer[bgLayer].entries[entry].posYBits;
                        pTlVertex->zBits = g_pFieldAdListBuffer[bgLayer].entries[entry].depthBits;
                        pTlVertex->rhwBits = FLOAT_ONE_BITS;
                        pTlVertex->color = g_FieldFxFadeColor;
                        pTlVertex->specular = 0xFF000000;
                        pTlVertex->u = g_pFieldAdListBuffer[bgLayer].entries[entry].texU + g_FieldAdListMatrix_00;
                        pTlVertex->v = g_pFieldAdListBuffer[bgLayer].entries[entry].texV + g_FieldAdListMatrix_21;
                        bottomLeftPtr = &g_FieldLayers[bgLayer]->batch->vertices[1];
                        bottomLeftPtr->xBits = g_pFieldAdListBuffer[bgLayer].entries[entry].posXBits;
                        bottomLeftPtr->y = g_pFieldAdListBuffer[bgLayer].entries[entry].posY + quadSize;
                        bottomLeftPtr->zBits = g_pFieldAdListBuffer[bgLayer].entries[entry].depthBits;
                        bottomLeftPtr->rhwBits = FLOAT_ONE_BITS;
                        bottomLeftPtr->color = g_FieldFxFadeColor;
                        bottomLeftPtr->specular = 0xFF000000;
                        bottomLeftPtr->u = g_pFieldAdListBuffer[bgLayer].entries[entry].texU + g_FieldAdListMatrix_01;
                        bottomLeftPtr->v = g_pFieldAdListBuffer[bgLayer].entries[entry].texV + g_FieldAdListMatrix_20 + texStep;
                        pTrVertex = &g_FieldLayers[bgLayer]->batch->vertices[2];
                        pTrVertex->x = g_pFieldAdListBuffer[bgLayer].entries[entry].posX + quadSize;
                        pTrVertex->yBits = g_pFieldAdListBuffer[bgLayer].entries[entry].posYBits;
                        pTrVertex->zBits = g_pFieldAdListBuffer[bgLayer].entries[entry].depthBits;
                        pTrVertex->rhwBits = FLOAT_ONE_BITS;
                        pTrVertex->color = g_FieldFxFadeColor;
                        pTrVertex->specular = 0xFF000000;
                        pTrVertex->u = g_pFieldAdListBuffer[bgLayer].entries[entry].texU + texStep + g_FieldAdListMatrix_02;
                        pTrVertex->v = g_pFieldAdListBuffer[bgLayer].entries[entry].texV + g_FieldAdListMatrix_23;
                        pBottomRight = &g_FieldLayers[bgLayer]->batch->vertices[3];
                        pBottomRight->x = g_pFieldAdListBuffer[bgLayer].entries[entry].posX + quadSize;
                        pBottomRight->y = g_pFieldAdListBuffer[bgLayer].entries[entry].posY + quadSize;
                        pBottomRight->zBits = g_pFieldAdListBuffer[bgLayer].entries[entry].depthBits;
                        pBottomRight->rhwBits = FLOAT_ONE_BITS;
                        pBottomRight->color = g_FieldFxFadeColor;
                        pBottomRight->specular = 0xFF000000;
                        pBottomRight->u = g_pFieldAdListBuffer[bgLayer].entries[entry].texU + g_FieldAdListMatrix_03 + texStep;
                        pBottomRight->v = g_pFieldAdListBuffer[bgLayer].entries[entry].texV + g_FieldAdListMatrix_22 + texStep;
                        g_FieldLayers[bgLayer]->batch->vertexCursor += g_FieldLayers[bgLayer]->batch->cursorStep;
                        g_FieldLayers[bgLayer]->batch->colorSignedBytePtr++;
                    }
                } else {
                    for (entry = 0; entry < g_pFieldAdListBuffer[bgLayer].count; entry++) {
                        upperLeftPtr = g_FieldLayers[bgLayer]->batch->vertices;
                        upperLeftPtr->xBits = g_pFieldAdListBuffer[bgLayer].entries[entry].posXBits;
                        upperLeftPtr->yBits = g_pFieldAdListBuffer[bgLayer].entries[entry].posYBits;
                        upperLeftPtr->zBits = g_pFieldAdListBuffer[bgLayer].entries[entry].depthBits;
                        upperLeftPtr->rhwBits = FLOAT_ONE_BITS;
                        upperLeftPtr->color = g_FieldFxFadeColor;
                        upperLeftPtr->specular = 0xFF000000;
                        upperLeftPtr->u = g_pFieldAdListBuffer[bgLayer].entries[entry].texU + g_FieldAdListMatrix_10;
                        upperLeftPtr->v = g_pFieldAdListBuffer[bgLayer].entries[entry].texV + g_FieldAdListMatrix_30;
                        lowerRemaining = &g_FieldLayers[bgLayer]->batch->vertices[1];
                        lowerRemaining->xBits = g_pFieldAdListBuffer[bgLayer].entries[entry].posXBits;
                        lowerRemaining->y = g_pFieldAdListBuffer[bgLayer].entries[entry].posY + quadSize;
                        lowerRemaining->zBits = g_pFieldAdListBuffer[bgLayer].entries[entry].depthBits;
                        lowerRemaining->rhwBits = FLOAT_ONE_BITS;
                        lowerRemaining->color = g_FieldFxFadeColor;
                        lowerRemaining->specular = 0xFF000000;
                        lowerRemaining->u = g_pFieldAdListBuffer[bgLayer].entries[entry].texU + g_FieldAdListMatrix_11;
                        lowerRemaining->v = g_pFieldAdListBuffer[bgLayer].entries[entry].texV + texStep + g_FieldAdListMatrix_32;
                        upperRightPtr = &g_FieldLayers[bgLayer]->batch->vertices[2];
                        upperRightPtr->x = g_pFieldAdListBuffer[bgLayer].entries[entry].posX + quadSize;
                        upperRightPtr->yBits = g_pFieldAdListBuffer[bgLayer].entries[entry].posYBits;
                        upperRightPtr->zBits = g_pFieldAdListBuffer[bgLayer].entries[entry].depthBits;
                        upperRightPtr->rhwBits = FLOAT_ONE_BITS;
                        upperRightPtr->color = g_FieldFxFadeColor;
                        upperRightPtr->specular = 0xFF000000;
                        upperRightPtr->u = g_pFieldAdListBuffer[bgLayer].entries[entry].texU + texStep + g_FieldAdListMatrix_12;
                        upperRightPtr->v = g_pFieldAdListBuffer[bgLayer].entries[entry].texV + g_FieldAdListMatrix_31;
                        lowerRight = &g_FieldLayers[bgLayer]->batch->vertices[3];
                        lowerRight->x = g_pFieldAdListBuffer[bgLayer].entries[entry].posX + quadSize;
                        lowerRight->y = g_pFieldAdListBuffer[bgLayer].entries[entry].posY + quadSize;
                        lowerRight->zBits = g_pFieldAdListBuffer[bgLayer].entries[entry].depthBits;
                        lowerRight->rhwBits = FLOAT_ONE_BITS;
                        lowerRight->color = g_FieldFxFadeColor;
                        lowerRight->specular = 0xFF000000;
                        lowerRight->u = g_pFieldAdListBuffer[bgLayer].entries[entry].texU + texStep + g_FieldAdListMatrix_13;
                        lowerRight->v = g_pFieldAdListBuffer[bgLayer].entries[entry].texV + texStep + g_FieldAdListMatrix_33;
                        g_FieldLayers[bgLayer]->batch->vertexCursor += g_FieldLayers[bgLayer]->batch->cursorStep;
                    }
                }
            }
            g_FieldLayers[bgLayer]->built = 1;
        }
    }
}

#ifdef GFX_TRACE
/*
 * PORT(gfx trace): the field background trace of GFX_TRACE builds (port/3ds/gfx_native.h, tools/scroll_check.py).
 * phase 0, at the end of Field_UpdateCameraScroll: the scroll and model projection offset the camera update
 * computed. phase 1, before the background page draws: the values the background and the models are drawn
 * with. phase 2, after them: the bounds of the tiles emitted this frame (enabled pages) and the field viewport.
 */
void __cdecl Field_TraceBackground(int phase)
{
    int v[8] = {0};
    int bank, entry, tiles;
    float x0, y0, x1, y1, size;

    if (phase == 0 || phase == 1) {
        v[0] = g_FieldBgLayer2ScrollX;
        v[1] = g_FieldBgLayer2ScrollY;
        v[2] = g_FieldBgLayer3ScrollX;
        v[3] = g_FieldBgLayer3ScrollY;
        v[4] = g_FieldBgLayer4ScrollX;
        v[5] = g_FieldBgLayer4ScrollY;
        v[6] = phase == 0 ? g_FieldPaletteTargetOrgX : g_FieldPaletteCurrentOrgX;
        v[7] = phase == 0 ? g_FieldPaletteTargetOrgY : g_FieldPaletteCurrentOrgY;
        gfxn_trace_bg_set(phase == 0 ? GFXN_BGT_LOGIC : GFXN_BGT_DRAWN, v);
        if (phase == 1) {
            gfxn_trace_bg_mark(1);
        }
        return;
    }
    gfxn_trace_bg_mark(0);
    tiles = 0;
    x0 = y0 = x1 = y1 = 0.0f;
    if (g_pFieldAdListBuffer != 0) {
        for (bank = 0; bank < 0x2A; bank++) {
            if (g_FieldLayers[bank]->enabled == 0) {
                continue;
            }
            size = g_FieldLayers[bank]->hasDoubleSizeTiles != 0 ? g_FieldDisplayScaleX * 2.0f : g_FieldDisplayScaleX;
            for (entry = 0; entry < g_pFieldAdListBuffer[bank].count; entry++) {
                FieldAdListEntry *e = &g_pFieldAdListBuffer[bank].entries[entry];
                if (tiles == 0 || e->posX < x0) x0 = e->posX;
                if (tiles == 0 || e->posY < y0) y0 = e->posY;
                if (tiles == 0 || e->posX + size > x1) x1 = e->posX + size;
                if (tiles == 0 || e->posY + size > y1) y1 = e->posY + size;
                tiles++;
            }
        }
    }
    v[0] = (int)x0;
    v[1] = (int)y0;
    v[2] = (int)x1;
    v[3] = (int)y1;
    v[4] = tiles;
    gfxn_trace_bg_set(GFXN_BGT_EXPECT, v);
    v[0] = g_FieldViewportX;
    v[1] = g_FieldViewportY;
    v[2] = g_FieldViewportWidth;
    v[3] = g_FieldViewportHeight;
    v[4] = 0;
    gfxn_trace_bg_set(GFXN_BGT_VP, v);
}
#endif
} /* extern "C" */
