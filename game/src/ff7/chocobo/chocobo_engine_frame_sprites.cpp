// src/ff7/chocobo/chocobo_engine_frame_sprites.cpp
// Original: unknown (no retail __FILE__ path names this TU)
// Contents: Chocobo minigame engine glue and frame drawing: forwards engine context calls, paces
//   the frame loop, sets up animation players, sprite and HUD primitive emission, and runs the
//   per-frame draw and race sequence.

/* C++ TU (retail .cpp); extern "C" keeps C symbol linkage. */
#include "ff7/api/chocobo.h"
#include "lib/pfile.h"
#include "lib/codegen.h"
#include "lib/api/graphics.h"
#include "lib/api/polygon.h"
#include "ff7/api/menu.h"
#include "lib/api/mem.h"
#include "lib/api/sound.h"
#include "ff7/types/chocobo.h"
#include "lib/types/file.h"
#include "lib/types/graphics.h"
#include "lib/types/polygon.h"
#include "lib/enums/graphics.h"
#include <stdlib.h>
#include <windows.h>
#include <time.h>
#include <string.h>
#include <stdio.h>
#include <mmsystem.h>
#include "ff7/gte.h"
#include "ff7/savemap.h"
#include "ff7/enums/chocobo.h"
#include "lib/enums/sound.h"
#include "lib/enums/file.h"
extern "C" {
// clang-format off
// Text: "TEIOH" (FF7 text encoding, 0xFF-terminated).
// GLOBAL: FF7 0x0097c8a8
unsigned char g_ChocoboTeiohName[8] EXE_DATA;
// The four count-prefixed bet choice tables.
// GLOBAL: FF7 0x0097c8b0
struct ChocoboBetSlot g_ChocoboBetChoiceTable0[23] EXE_DATA;
// GLOBAL: FF7 0x0097c910
struct ChocoboBetSlot g_ChocoboBetChoiceTable1[21] EXE_DATA;
// GLOBAL: FF7 0x0097c968
struct ChocoboBetSlot g_ChocoboBetChoiceTable2[16] EXE_DATA;
// GLOBAL: FF7 0x0097c9a8
struct ChocoboBetSlot g_ChocoboBetChoiceTable3[10] EXE_DATA;
// The chocobo race prize names, 24 FF7-encoded records of 16 bytes (Sprint Shoes .. Ice Crystal), that
// Mini_ChocoboRaceDrawBetGridLegend indexes `<< 4`.
// Text: "Sprint Shoes" "Counter" "Magic Counter" "Precious Watch" "Ether" "Hero Drink" "Bolt Plume"
//       "Elixir" "Fire Fang" "Antarctic Wind" "Potion" "Phoenix Down" "Hyper" "Tranquilizer"
//       "Cat's Bell" "Enemy Away" "Sneak Attack" "Chocobracelet" "Swift Bolt" "Fire Veil"
//       "Megalixir" "Turbo Ether" "Hi-Potion" "Ice Crystal"
// GLOBAL: FF7 0x0097c9d0
unsigned char g_ChocoboRacePrizeNames[384] EXE_DATA;
// GLOBAL: FF7 0x0097cb50
unsigned char g_rawData_0097cb50[264] EXE_DATA;
// Encoded jockey name table read by ch_ddraw.c.
// GLOBAL: FF7 0x0097cc58
unsigned char g_ChocoboJockeyNames[328] EXE_DATA;
// A 16,384-byte table of shorts, read by credfile.c.
// GLOBAL: FF7 0x0097cda0
short g_ChocoboArcTanTable[8192] EXE_DATA;
// clang-format on
// Data only: the chocobo bet tables, prize and jockey names and the arctangent table.
} /* extern "C" */


struct FileOpenRequest;
extern "C" {

#pragma intrinsic(abs)

typedef struct PfileLoadOptions PfileLoadOptions;

#pragma intrinsic(strcpy, strcat)

struct GfxMatrix4x4;
// clang-format off
// GLOBAL: FF7 0x00e73dd0
char g_ChocoboTickFlag = 0;
unsigned char g_bssPad_00e73dd4[4] = {0};
unsigned char g_bssPad_00e73dd8[136] = {0};
// GLOBAL: FF7 0x00e73e60
GfxMatrix4x4 g_ChocoboContextMatrix = {0};
unsigned char g_bssPad_00e73ea0[64] = {0};
// GLOBAL: FF7 0x00e73ee0
double g_ChocoboFrameTimeAccum = 0.0;
// GLOBAL: FF7 0x00e73ee8
ChocoboCameraControl g_ChocoboCameraControlRecord = {0};
// clang-format on


#pragma data_seg(".data$u77_lut")
#pragma bss_seg(".data$u77_lut")
#pragma data_seg()
#pragma bss_seg()
/* Mechanical one-line forwarder: calls SetEngineContext(engineContext) and returns. */
// FUNCTION: FF7 0x00779c90
void __cdecl Mini_ChocoboSetEngineContext(int engineContext)
{
    SetEngineContext(engineContext);
}

// Calls GetEngineContext() and discards the result; the wrapper is declared void.
// FUNCTION: FF7 0x00779ca1
void __cdecl Mini_ChocoboGetEngineContext(void)
{
    GetEngineContext();
}
/* Mechanical one-line forwarder: calls RequestEngineQuit(quitCode). */
// FUNCTION: FF7 0x00779cab
void __cdecl Mini_ChocoboRequestQuit(int quitCode)
{
    RequestEngineQuit(quitCode);
}
/* Mechanical one-line forwarder: calls DestroyEngineContext(). */
// FUNCTION: FF7 0x00779cbc
void __cdecl Mini_ChocoboDestroyEngineContext(void)
{
    DestroyEngineContext();
}

// Measures timestamp elapsed from the frame start and busy-waits to the target frame duration.
// When a non-delayed frame is already late, stores its excess and marks delay; the following
// delayed frame waits against duration minus that excess and clears delay/excess. `context` is unused.
// FUNCTION: FF7 0x00779cc6
void __cdecl Mini_ChocoboWaitFrameSlice(struct GfxEngineContext *context)
{
    double elapsed;
    int delta[2];

    elapsed = 0.0;
    ReadTimestampCounter(&g_ChocoboTimestampNow);
    Sub64(&g_ChocoboTimestampNow, &g_ChocoboFrameStartTimestamp, (struct Timestamp64 *)delta);
    elapsed = CombineSplitValueToFloat((struct Timestamp64 *)delta);
    if (g_ChocoboFrameLate == 0) {
        if (elapsed <= g_ChocoboFrameDuration) {
            while (elapsed < g_ChocoboFrameDuration) {
                ReadTimestampCounter(&g_ChocoboTimestampNow);
                Sub64(&g_ChocoboTimestampNow, &g_ChocoboFrameStartTimestamp, (struct Timestamp64 *)delta);
                elapsed = CombineSplitValueToFloat((struct Timestamp64 *)delta);
            }
            g_ChocoboFrameLate = 0;
            ((int *)&g_ChocoboFrameTimeAccum)[0] = 0;
            ((int *)&g_ChocoboFrameTimeAccum)[1] = 0;
        } else {
            g_ChocoboFrameTimeAccum = elapsed - g_ChocoboFrameDuration;
            g_ChocoboFrameLate = 1;
        }
    } else {
        while (g_ChocoboFrameDuration - g_ChocoboFrameTimeAccum > elapsed) {
            ReadTimestampCounter(&g_ChocoboTimestampNow);
            Sub64(&g_ChocoboTimestampNow, &g_ChocoboFrameStartTimestamp, (struct Timestamp64 *)delta);
            elapsed = CombineSplitValueToFloat((struct Timestamp64 *)delta);
        }
        g_ChocoboFrameLate = 0;
        ((int *)&g_ChocoboFrameTimeAccum)[0] = 0;
        ((int *)&g_ChocoboFrameTimeAccum)[1] = 0;
    }
}
/* Ends a race frame: holds it to 30 fps and catches up after a late one. Called by
   Mini_ChocoboFrame (and Mini_ChocoboStepFrame) after the state machine ran and drew.
   g_ChocoboFramePacingOn, set on entry, turns pacing on; with it clear only the end-of-frame
   reset runs. g_ChocoboFrameLate is the late flag Mini_ChocoboWaitFrameSlice sets when a frame
   overran; while it is set Mini_ChocoboDrawFrame skips drawing, so that frame was logic only.
   With pacing on:
   - not late: busy-waits the rest of the frame slice;
   - late: waits the slice minus the overrun, clears the flag, resets the per-frame draw state,
     the racers' drawPending flags and the input latches, adds 1 to the context's tickCount,
     zeroes the frame start time and runs one extra step through Mini_ChocoboStepFrame (input,
     state machine, nested tick); returns at once if that step set g_ChocoboExitFlag, otherwise
     waits the slice again.
   Last, resets the per-frame draw state, the racers' drawPending flags and the input latches and
   zeroes g_ChocoboFrameStartTimestamp. */
// FUNCTION: FF7 0x00779e14
void __cdecl Mini_ChocoboTick(struct GfxEngineContext *context)
{
    int i;

    g_ChocoboTickFlag = 0;
    if (g_ChocoboFramePacingOn == 0) {
        Mini_ChocoboDebugOverlayNoOp(context);
    } else {
        if (g_ChocoboFrameLate == 0) {
            Mini_ChocoboDebugOverlayNoOp(context);
            g_ChocoboFrameLate = 0;
        } else {
            Mini_ChocoboWaitFrameSlice(context);
            g_ChocoboFrameLate = 0;
            Mini_ChocoboResetPerFrameDrawState(context);
            for (i = 0; i < (*(unsigned short *)&g_ChocoboRacerCounts); i++) {
                g_pChocoboRacerTable[i].drawPending = 0;
            }
            Mini_ChocoboClearInputLatches();
            context->framesThisSecond += 1.0;
            g_ChocoboFrameStartTimestamp.lo = 0;
            Mini_ChocoboStepFrame(context);
            if (g_ChocoboExitFlag != 0) {
                return;
            }
            Mini_ChocoboDebugOverlayNoOp(context);
        }
        Mini_ChocoboWaitFrameSlice(context);
    }
    Mini_ChocoboResetPerFrameDrawState(context);
    for (i = 0; i < (*(unsigned short *)&g_ChocoboRacerCounts); i++) {
        g_pChocoboRacerTable[i].drawPending = 0;
    }
    Mini_ChocoboClearInputLatches();
    g_ChocoboFrameStartTimestamp.lo = 0;
}
/* Seeds srand from context->randomSeed when nonzero, otherwise obtains the current time through a local and seeds srand with it. */
// FUNCTION: FF7 0x00779f59
void __cdecl Mini_ChocoboSeedRandomFromContext(struct GfxEngineContext *context)
{
    int timeValue;

    if (context->randomSeed != 0) {
        srand(context->randomSeed);
    } else {
        time_t now64; /* time_t is 64-bit on the 3DS; the original wrote a 32-bit long */
        time(&now64);
        timeValue = (int)now64;
        srand(timeValue);
    }
}

// Calls CreateEngineContext() and discards the returned context; the wrapper is declared void.
// FUNCTION: FF7 0x00779f99
void __cdecl Mini_ChocoboCreateEngineContext(void)
{
    CreateEngineContext();
}
/* Mechanical forwarder: passes both arguments straight to Mini_ChocoboInitEngineContextAndLoadAppCfg. */
// FUNCTION: FF7 0x00779fa3
void __cdecl Mini_ChocoboInitEngineContextWrapper(int context, int cfg)
{
    Mini_ChocoboInitEngineContextAndLoadAppCfg(context, cfg);
}
// Null-guarded setter for three fields. When record is non-null it stores value0, value1 and value2
// into its tailValue0, tailValue1 and tailValue2 members and does nothing else. The record has no named type.
// FUNCTION: FF7 0x00779fb8
void __cdecl Mini_ChocoboSetRecordTailFields(ChocoboRecordTail *record, int value0, int value1, int value2)
{
    if (record != 0) {
        record->tailValue0 = value0;
        record->tailValue1 = value1;
        record->tailValue2 = value2;
    }
}
/* Calls Gfx_SetContextMatrix with the address of its local matrix slot and context, then returns 1. */
// FUNCTION: FF7 0x00779fde
int __cdecl Mini_ChocoboSetContextMatrix(struct GfxEngineContext *context, int matrix)
{
    Gfx_SetContextMatrix(&matrix, context);
    return 1;
}
// Makes sure a chocobo entity has its skeleton player. Returns 0 for a null entity. For a nonnull
// entity whose animPlayer is absent, it initializes a native load-options block, sets its blend
// mode to blendMode, and calls Skel_LoadHrcAndCreatePlayer with modelName, zero, the entity, the
// options and the context. A nonzero returned handle is stored in animPlayer. Returns 1 for every
// nonnull entity, even when loading fails or an existing handle skips the load.
// FUNCTION: FF7 0x00779ff8
int __cdecl Mini_ChocoboLoadEntitySkeletonIfAbsent(struct GfxEngineContext *context, void *entity, int blendMode)
{
    AnimPlayerInstance *player;
    int bits;
    PfileLoadOptions *optionsPtr;
    PfileLoadOptions pfileOpts;
    int modelName;

    if (entity == 0) {
        return 0;
    } else {
        player = (AnimPlayerInstance *)(((ChocoboEntityRecord *)entity)->animPlayer);
        if (player == 0) {
            optionsPtr = &pfileOpts;
            Pfile_InitLoadOptions((struct PfileLoadOptions *)((int)optionsPtr));
            Pfile_SetLoadOptionsBlendMode(blendMode, (struct PfileLoadOptions *)((int)optionsPtr));
            bits = 0;
            modelName = ((ChocoboEntityRecord *)entity)->modelName;
            player = (AnimPlayerInstance *)Skel_LoadHrcAndCreatePlayer(modelName, bits, (PolygonSkeletonLoadSpec *)entity, (int)optionsPtr, context);
            if (player != 0) {
                ((ChocoboEntityRecord *)entity)->animPlayer = (int)player;
            }
        }
        return 1;
    }
}
/* Loads the skeleton hierarchy named by hrcName and attaches it. Reads g_ChocoboRetailFlag to choose the source: zero means Skel_LoadHrcFromDisk(0, hrcName), non-zero means Skel_LoadHrc(context + 0x40, 0, hrcName), so context+0x40 is the already-resident archive or context. On a non-null hierarchy it calls Skel_BuildHierarchyAndLoadParts(entity, hrc, context, loadFlags) then Skel_SetPartsVisible(1, hrc). Returns the hierarchy pointer, or 0 if the load failed. */
// FUNCTION: FF7 0x0077a092
int __cdecl Mini_ChocoboLoadHrcAndAttach(int hrcName, int entity, int context, struct GfxEngineContext *engine)
{
    PolygonSkelHierarchy *hrc;
    int zero;

    zero = 0;
    if (g_ChocoboRetailFlag == 0) {
        hrc = (PolygonSkelHierarchy *)Skel_LoadHrcFromDisk(zero, hrcName);
    } else {
        hrc = (PolygonSkelHierarchy *)Skel_LoadHrc(context + 0x40, zero, hrcName);
    }
    if (hrc != 0) {
        Skel_BuildHierarchyAndLoadParts(entity, hrc, (struct PfileLoadOptions *)context, (int)engine);
        Skel_SetPartsVisible(1, hrc);
    }
    return (int)hrc;
}
/* Creates an animation player with AnimPlayer_Create(context, 0, hrc, flags), and on success binds animation animIndex to it through Mini_ChocoboBindAnimation and clears the int at player+0x28. Returns the player pointer or 0. */
// FUNCTION: FF7 0x0077a10a
int __cdecl Mini_ChocoboCreateAnimPlayerAndBind(int context, PolygonSkelHierarchy *hrc, struct GfxEngineContext *engine, int animIndex)
{
    PolygonAnimPlayer *player;

    player = (PolygonAnimPlayer *)AnimPlayer_Create(context, 0, hrc, (int)engine);
    if (player != 0) {
        Mini_ChocoboBindAnimation(0, animIndex, player);
        player->tickEnabled = 0;
    }
    return (int)player;
}

// Splits the supplied animation path, replaces its extension with ".a",
// concatenates drive/directory/base/extension into a local path and compiles the original text to
// that output. On successful compilation loads the binary from disk when g_ChocoboRetailFlag is zero or
// through Anim_LoadBinary with context+0x40 otherwise. Returns zero on compile failure or the loader
// result; path concatenation uses fixed unchecked buffers.
// FUNCTION: FF7 0x0077a150
int __cdecl Mini_ChocoboCompileAndLoadAnimation(void *context, int srcPath)
{
    struct {
        char prefix[4];
        char part1[256];
        char part2[256];
        char part3[256];
        char path[256];
        int result;
    } frame; /* Stack frame layout: see FRAME UNION in lib/codegen.h. */

    frame.result = 0;
    _splitpath((const char *)srcPath, frame.prefix, frame.part2, frame.part1, frame.part3);
    // STRING: FF7 0x00980da0
    strcpy(frame.part3, (char *)(int)".a");
    strcpy(frame.path, frame.prefix);
    strcat(frame.path, frame.part2);
    strcat(frame.path, frame.part1);
    strcat(frame.path, frame.part3);
    if (Anim_CompileTextToBinary(srcPath, (int)frame.path) != 0) {
        if (g_ChocoboRetailFlag == 0) {
            frame.result = ((int (__cdecl *)(int))Anim_LoadBinaryFromDisk)((int)frame.path); /* reads eax after a void call, as the original does */
        } else {
            frame.result = Anim_LoadBinary((FileOpenRequest *)((char *)context + 0x40), (int)frame.path);
        }
    }
    return frame.result;
}
/* Forwards to AnimPlayer_BindAnimation(1, animation, player). ignored is accepted and never used. */
// FUNCTION: FF7 0x0077a2d2
void __cdecl Mini_ChocoboBindAnimation(int ignored, int animation, PolygonAnimPlayer *player)
{
    AnimPlayer_BindAnimation(1, animation, player);
}
/* Two-step constructor: Mini_ChocoboLoadHrcAndAttach(hrcName, entity, context, flags) for the skeleton, then Mini_ChocoboCreateAnimPlayerAndBind(owner, hrc, flags, animIndex) for the animation player over it. Returns the player, or 0 if either step failed. */
// FUNCTION: FF7 0x0077a2e9
int __cdecl Mini_ChocoboLoadHrcAndCreateAnimPlayer(int owner, int animIndex, int context, struct GfxEngineContext *engine, int hrcName, int entity)
{
    PolygonSkelHierarchy *hrc;
    PolygonAnimPlayer *player;

    player = 0;
    hrc = (PolygonSkelHierarchy *)Mini_ChocoboLoadHrcAndAttach(hrcName, entity, context, engine);
    if (hrc != 0) {
        player = (PolygonAnimPlayer *)Mini_ChocoboCreateAnimPlayerAndBind(owner, hrc, engine, animIndex);
    }
    return (int)player;
}

// Rejects a null record or an index at least the unsigned-short animation count. Otherwise binds
// the indexed animation pointer, stores the narrowed index in animId and prevAnimId, copies the
// player's frameCount to record->animIndex, and returns 1.
// FUNCTION: FF7 0x0077a339
int __cdecl Mini_ChocoboSelectAnimationIndex(ChocoboRacerEntry *record, int animIndex)
{
    if (record == 0) {
        return 0;
    } else if (animIndex >= record->animCount) {
        return 0;
    } else {
        Mini_ChocoboBindAnimation(0, *(int *)((char *)record->animTable + animIndex * 4), record->player);
        record->prevAnimId = animIndex;
        record->animId = animIndex;
        record->animIndex = record->player->frameCount;
        return 1;
    }
}

// Queues one sprite into the HUD render slot named by its slot field. g_ChocoboUiScaleFactor is the
// pixel scale for posX and posY, and the origin is g_ChocoboViewportOffsetX and
// g_ChocoboViewportOffsetY plus g_ChocoboViewportOffsetBase. The scaled width and height go beside
// the raw texWidth and texHeight, with texX and texY as the source UVs. depth, sprite[1].slot and
// the constant 1.0f go with the render object at g_ChocoboHudRenderObjects[slot]. Then that slot's
// slotUsedFlag and alternateFlag are set to 1.
// FUNCTION: FF7 0x0077a3a2
void __cdecl Mini_ChocoboEmitSpriteObject(ChocoboSpriteObject *sprite)
{
    Gfx_EmitTexturedRect(g_ChocoboViewportOffsetX + sprite->posX * g_ChocoboUiScaleFactor, g_ChocoboViewportOffsetY + sprite->posY * g_ChocoboUiScaleFactor + g_ChocoboViewportOffsetBase, sprite->texWidth * g_ChocoboUiScaleFactor, sprite->texHeight * g_ChocoboUiScaleFactor, sprite->texX, sprite->texY, sprite->texWidth, sprite->texHeight, sprite[1].slot, sprite->depth, FLOAT_ONE_BITS, (int)g_ChocoboHudRenderObjects[sprite->slot].renderObj);
    g_ChocoboHudRenderObjects[sprite->slot].slotUsedFlag = 1;
    g_ChocoboHudRenderObjects[sprite->slot].alternateFlag = 1;
}
/* For a successful indexed sprite-batch acquisition, copies primitive metadata and writes four scaled/offset rectangle vertices with depth, fixed colors/W and UV extents from the sprite. Marks its resource used on success and always clears the resource alternate flag. Resource indexing is unchecked. */
// FUNCTION: FF7 0x0077a469
void __cdecl Mini_ChocoboEmitSpriteBatchQuad(ChocoboSpriteRecord *hudState)
{
    GfxTlVertex *vertexA;
    GfxTlVertex *vertexB;
    GfxTlVertex *vertexDPtr;
    GfxTlVertex *vertexC;

    if (AcquireBatchNode(1, g_ChocoboHudRenderObjects[hudState->hudIndex].renderObj) != 0) {
        *(char *)g_ChocoboHudRenderObjects[hudState->hudIndex].renderObj->colorIndex = hudState->paletteByte;
        g_ChocoboHudRenderObjects[hudState->hudIndex].renderObj->paletteIndex = hudState->palette;
        vertexA = (GfxTlVertex *)(g_ChocoboHudRenderObjects[hudState->hudIndex].renderObj->vertexCursor);
        vertexA->x = (float)(g_ChocoboViewportOffsetX + hudState->uiX * g_ChocoboUiScaleFactor);
        vertexA->y = (float)(g_ChocoboViewportOffsetY + hudState->uiY * g_ChocoboUiScaleFactor + g_ChocoboViewportOffsetBase);
        vertexA->zBits = hudState->depth;
        vertexA->rhwBits = FLOAT_ONE_BITS;
        vertexA->color = 0x80FFFFFF;
        vertexA->specular = 0xFF000000;
        vertexA->uBits = hudState->texU;
        vertexA->vBits = hudState->texV;
        vertexB = (GfxTlVertex *)(g_ChocoboHudRenderObjects[hudState->hudIndex].renderObj->vertexCursor + 0x20);
        vertexB->x = (float)(g_ChocoboViewportOffsetX + hudState->uiX * g_ChocoboUiScaleFactor);
        vertexB->y = (float)((g_ChocoboViewportOffsetY + hudState->uiY * g_ChocoboUiScaleFactor) + (g_ChocoboViewportOffsetBase + hudState->uiOffsetY * g_ChocoboUiScaleFactor));
        vertexB->zBits = hudState->depth;
        vertexB->rhwBits = FLOAT_ONE_BITS;
        vertexB->color = 0x80FFFFFF;
        vertexB->specular = 0xFF000000;
        vertexB->uBits = hudState->texU;
        vertexB->v = hudState->texVBase + hudState->texVOffset;
        vertexC = (GfxTlVertex *)(g_ChocoboHudRenderObjects[hudState->hudIndex].renderObj->vertexCursor + 0x40);
        vertexC->x = (float)(g_ChocoboViewportOffsetX + hudState->uiX * g_ChocoboUiScaleFactor + hudState->uiOffsetX * g_ChocoboUiScaleFactor);
        vertexC->y = (float)(g_ChocoboViewportOffsetY + hudState->uiY * g_ChocoboUiScaleFactor + g_ChocoboViewportOffsetBase);
        vertexC->zBits = hudState->depth;
        vertexC->rhwBits = FLOAT_ONE_BITS;
        vertexC->color = 0x80FFFFFF;
        vertexC->specular = 0xFF000000;
        vertexC->u = hudState->texUBase + hudState->texUOffset;
        vertexC->vBits = hudState->texV;
        vertexDPtr = (GfxTlVertex *)(g_ChocoboHudRenderObjects[hudState->hudIndex].renderObj->vertexCursor + 0x60);
        vertexDPtr->x = (float)(g_ChocoboViewportOffsetX + hudState->uiX * g_ChocoboUiScaleFactor + hudState->uiOffsetX * g_ChocoboUiScaleFactor);
        vertexDPtr->y = (float)((g_ChocoboViewportOffsetY + hudState->uiY * g_ChocoboUiScaleFactor) + (g_ChocoboViewportOffsetBase + hudState->uiOffsetY * g_ChocoboUiScaleFactor));
        vertexDPtr->zBits = hudState->depth;
        vertexDPtr->rhwBits = FLOAT_ONE_BITS;
        vertexDPtr->color = 0x80FFFFFF;
        vertexDPtr->specular = 0xFF000000;
        vertexDPtr->u = hudState->texUBase + hudState->texUOffset;
        vertexDPtr->v = hudState->texVBase + hudState->texVOffset;
        g_ChocoboHudRenderObjects[hudState->hudIndex].slotUsedFlag = 1;
    }
    g_ChocoboHudRenderObjects[hudState->hudIndex].alternateFlag = 0;
}
// Flat-coloured variant of Mini_ChocoboEmitSpriteObject. The colour is 0x80000000 with colorR,
// colorG and colorB packed at bits 16, 8 and 0. It goes to Gfx_EmitFlatRect with the same scaled
// origin and rectangle as the textured version, and the render object comes from the slot at
// slotIndex in g_ChocoboHudRenderObjects. Then that slot's slotUsedFlag and alternateFlag are set
// to 1.
// FUNCTION: FF7 0x0077a7d0
void __cdecl Mini_ChocoboEmitFlatSpriteRect(ChocoboFlatSpriteRect *rect)
{
    int color;

    color = rect->colorR << 0x10 | 0x80000000 | rect->colorG << 8 | rect->colorB;
    Gfx_EmitFlatRect(g_ChocoboViewportOffsetX + rect->posX * g_ChocoboUiScaleFactor, g_ChocoboViewportOffsetY + rect->posY * g_ChocoboUiScaleFactor + g_ChocoboViewportOffsetBase, rect->height * g_ChocoboUiScaleFactor, rect[1].slotIndex * g_ChocoboUiScaleFactor, color, 0, rect->width, (int)g_ChocoboHudRenderObjects[rect->slotIndex].renderObj);
    g_ChocoboHudRenderObjects[rect->slotIndex].slotUsedFlag = 1;
    g_ChocoboHudRenderObjects[rect->slotIndex].alternateFlag = 1;
}
// Emits one corner-quad sprite batch for the kind in cornerSprite, using the batch node of its
// renderObjectIndex entry in g_ChocoboHudRenderObjects. Nothing is written if acquisition fails.
// The three RGB bytes are doubled, clamped to 0xFF and packed with alpha 0x80 into one colour, and
// the palette byte and the paletteWord state are copied in. Four vertices take corner positions scaled and
// offset by the viewport globals, with depth, reciprocal W 1, black specular and UVs from
// texUBase/texVBase plus texUOffset/texVOffset. The ready flag is set to 1 and its companion field
// to 0 after filling.
// FUNCTION: FF7 0x0077a89f
void __cdecl Mini_ChocoboEmitSpriteBatchCornerQuad(ChocoboSpriteRecord *cornerSprite)
{
    int blueVal;
    int red;
    int colour;
    int green;
    GfxTlVertex *pVertexA;
    GfxTlVertex *vertexB;
    GfxTlVertex *vertexDPtr;
    GfxTlVertex *vertexC;

    if (AcquireBatchNode(1, g_ChocoboHudRenderObjects[cornerSprite->renderObjectIndex].renderObj) != 0) {
        red = cornerSprite->uColorR << 1;
        if (red > 255) {
            red = 0xFF;
        }
        green = cornerSprite->uColorG << 1;
        if (green > 255) {
            green = 0xFF;
        }
        blueVal = cornerSprite->uColorB << 1;
        if (blueVal > 255) {
            blueVal = 0xFF;
        }
        colour = red << 0x10 | 0x80000000 | green << 8 | blueVal;
        *(char *)g_ChocoboHudRenderObjects[cornerSprite->renderObjectIndex].renderObj->colorIndex = cornerSprite->paletteByte;
        g_ChocoboHudRenderObjects[cornerSprite->renderObjectIndex].renderObj->paletteIndex = cornerSprite->palette;
        pVertexA = (GfxTlVertex *)(g_ChocoboHudRenderObjects[cornerSprite->renderObjectIndex].renderObj->vertexCursor);
        pVertexA->x = (float)(g_ChocoboViewportOffsetX + cornerSprite->uLeft * g_ChocoboUiScaleFactor);
        pVertexA->y = (float)(g_ChocoboViewportOffsetY + cornerSprite->uVertexAY * g_ChocoboUiScaleFactor) + g_ChocoboViewportOffsetBase;
        pVertexA->zBits = cornerSprite->depth;
        pVertexA->rhwBits = FLOAT_ONE_BITS;
        pVertexA->color = colour;
        pVertexA->specular = 0xFF000000;
        pVertexA->uBits = cornerSprite->texU;
        pVertexA->vBits = cornerSprite->texV;
        vertexB = (GfxTlVertex *)(g_ChocoboHudRenderObjects[cornerSprite->renderObjectIndex].renderObj->vertexCursor + 0x20);
        vertexB->x = (float)(g_ChocoboViewportOffsetX + cornerSprite->uVertexBX * g_ChocoboUiScaleFactor);
        vertexB->y = (float)(g_ChocoboViewportOffsetY + cornerSprite->uVertexBY * g_ChocoboUiScaleFactor) + g_ChocoboViewportOffsetBase;
        vertexB->zBits = cornerSprite->depth;
        vertexB->rhwBits = FLOAT_ONE_BITS;
        vertexB->color = colour;
        vertexB->specular = 0xFF000000;
        vertexB->uBits = cornerSprite->texU;
        vertexB->v = cornerSprite->texVBase + cornerSprite->texVOffset;
        vertexC = (GfxTlVertex *)(g_ChocoboHudRenderObjects[cornerSprite->renderObjectIndex].renderObj->vertexCursor + 0x40);
        vertexC->x = (float)(g_ChocoboViewportOffsetX + cornerSprite->uRight * g_ChocoboUiScaleFactor);
        vertexC->y = (float)(g_ChocoboViewportOffsetY + cornerSprite->uVertexCY * g_ChocoboUiScaleFactor) + g_ChocoboViewportOffsetBase;
        vertexC->zBits = cornerSprite->depth;
        vertexC->rhwBits = FLOAT_ONE_BITS;
        vertexC->color = colour;
        vertexC->specular = 0xFF000000;
        vertexC->u = cornerSprite->texUBase + cornerSprite->texUOffset;
        vertexC->vBits = cornerSprite->texV;
        vertexDPtr = (GfxTlVertex *)(g_ChocoboHudRenderObjects[cornerSprite->renderObjectIndex].renderObj->vertexCursor + 0x60);
        vertexDPtr->x = (float)(g_ChocoboViewportOffsetX + cornerSprite->uVertexDX * g_ChocoboUiScaleFactor);
        vertexDPtr->y = (float)(g_ChocoboViewportOffsetY + cornerSprite->uVertexDY * g_ChocoboUiScaleFactor) + g_ChocoboViewportOffsetBase;
        vertexDPtr->zBits = cornerSprite->depth;
        vertexDPtr->rhwBits = FLOAT_ONE_BITS;
        vertexDPtr->color = colour;
        vertexDPtr->specular = 0xFF000000;
        vertexDPtr->u = cornerSprite->texUBase + cornerSprite->texUOffset;
        vertexDPtr->v = cornerSprite->texVBase + cornerSprite->texVOffset;
        g_ChocoboHudRenderObjects[cornerSprite->renderObjectIndex].slotUsedFlag = 1;
        g_ChocoboHudRenderObjects[cornerSprite->renderObjectIndex].alternateFlag = 0;
    }
}
/* Doubles and clamps rect's colorR, colorG and colorB to 255, returning when all three saturate or when the unsigned-short horizontal span (right minus left) differs from outerWidth minus 2. The computed RGB values are used only for that all-white test. On acquiring g_ChocoboHudObj, draws an inset rectangle using global coordinate scale/offsets, dimensions width/height minus 7, fixed color 0x80404040 and depth bits 0x3B83126F, then sets g_ChocoboHudObjDirty to 1. */
// FUNCTION: FF7 0x0077ac35
void __cdecl Mini_ChocoboEmitInsetRect(ChocoboSpriteRecord *rect)
{
#pragma pack(push, 1)
    /* Locals by stack slot: see FRAME UNION in lib/codegen.h. */
    union {
        unsigned char storage[16];
        int doubledG;
        struct { unsigned char pad_to_4[0x4]; int insetColor; };
        struct { unsigned char pad_to_5[0x5]; char insetColorByte1; };
        struct { unsigned char pad_to_6[0x6]; char insetColorByte2; };
        struct { unsigned char pad_to_7[0x7]; char insetColorByte3; };
        struct { unsigned char pad_to_8[0x8]; int doubledR; };
        struct { unsigned char pad_to_C[0xC]; int doubledB; };
    } frame;
#pragma pack(pop)

    frame.doubledR = rect->uColorR << 1;
    if (frame.doubledR > 255) {
        frame.doubledR = 0xFF;
    }
    frame.doubledG = rect->uColorG << 1;
    if (frame.doubledG > 255) {
        frame.doubledG = 0xFF;
    }
    frame.doubledB = rect->uColorB << 1;
    if (frame.doubledB > 255) {
        frame.doubledB = 0xFF;
    }
    if (frame.doubledR == 0xFF && frame.doubledG == 0xFF && frame.doubledB == 0xFF) {
        return;
    } else if (rect->uRight - rect->uLeft != rect->outerWidth - 2) {
        return;
    }
    if (AcquireBatchNode(1, (void *)g_ChocoboHudObj) != 0) {
        *(char *)&frame.insetColor = 0x40;
        frame.insetColorByte1 = 0x40;
        frame.insetColorByte2 = 0x40;
        frame.insetColorByte3 = 0x80;
        Gfx_EmitFlatRect(g_ChocoboViewportOffsetX + (rect->uLeft + 2) * g_ChocoboUiScaleFactor, g_ChocoboViewportOffsetY + (rect->uVertexAY + 2) * g_ChocoboUiScaleFactor + g_ChocoboViewportOffsetBase, (rect->outerWidth - 7) * g_ChocoboUiScaleFactor, (rect->outerHeight - 7) * g_ChocoboUiScaleFactor, frame.insetColor, 0, 0x3B83126F, g_ChocoboHudObj);
        g_ChocoboHudObjDirty = 1;
    }
}
// If the batch node for quad->batchNode is acquired, copies colorByte and colorWord into
// the node's colour state, then writes four 32-byte vertices in the order corner0, corner2,
// corner1, corner3. Each position is scaled by g_ChocoboUiScaleFactor and offset by the viewport
// globals. Each vertex also takes depth, the raw UV dwords corner0U/corner0V, corner2U/corner2V, corner1U/corner1V and
// corner3U/corner3V, reciprocal W 1, diffuse 0xA0FFFFFF and black specular. Then quad->dirtyFlag is set to 1. A
// failed acquisition leaves all of these fields untouched.
// FUNCTION: FF7 0x0077ad89
void __cdecl Mini_ChocoboEmitSpriteBatchUvQuad(ChocoboSpriteQuad *quad)
{
    int padSlot[4]; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    GfxTlVertex *vertex0;
    GfxTlVertex *vertex1;
    GfxTlVertex *vertex2;
    GfxTlVertex *vertex3;

    if (AcquireBatchNode(1, quad->batchNode) != 0) {
        *(char *)quad->batchNode->colorIndex = quad->colorByte;
        quad->batchNode->paletteIndex = quad->colorWord;
        vertex0 = (GfxTlVertex *)(quad->batchNode->vertexCursor);
        vertex0->x = (float)(g_ChocoboViewportOffsetX + quad->corner0X * g_ChocoboUiScaleFactor);
        vertex0->y = (float)quad->corner0Y * g_ChocoboUiScaleFactor + g_ChocoboViewportOffsetY + g_ChocoboViewportOffsetBase;
        vertex0->zBits = quad->depth;
        vertex0->rhwBits = FLOAT_ONE_BITS;
        vertex0->color = 0xA0FFFFFF;
        vertex0->specular = 0xFF000000;
        vertex0->uBits = quad->corner0U;
        vertex0->vBits = quad->corner0V;
        vertex1 = (GfxTlVertex *)(quad->batchNode->vertexCursor + 0x20);
        vertex1->x = (float)(g_ChocoboViewportOffsetX + quad->corner2X * g_ChocoboUiScaleFactor);
        vertex1->y = (float)quad->corner2Y * g_ChocoboUiScaleFactor + g_ChocoboViewportOffsetY + g_ChocoboViewportOffsetBase;
        vertex1->zBits = quad->depth;
        vertex1->rhwBits = FLOAT_ONE_BITS;
        vertex1->color = 0xA0FFFFFF;
        vertex1->specular = 0xFF000000;
        vertex1->uBits = quad->corner2U;
        vertex1->vBits = quad->corner2V;
        vertex2 = (GfxTlVertex *)(quad->batchNode->vertexCursor + 0x40);
        vertex2->x = (float)(g_ChocoboViewportOffsetX + quad->corner1X * g_ChocoboUiScaleFactor);
        vertex2->y = (float)quad->corner1Y * g_ChocoboUiScaleFactor + g_ChocoboViewportOffsetY + g_ChocoboViewportOffsetBase;
        vertex2->zBits = quad->depth;
        vertex2->rhwBits = FLOAT_ONE_BITS;
        vertex2->color = 0xA0FFFFFF;
        vertex2->specular = 0xFF000000;
        vertex2->uBits = quad->corner1U;
        vertex2->vBits = quad->corner1V;
        vertex3 = (GfxTlVertex *)(quad->batchNode->vertexCursor + 0x60);
        vertex3->x = (float)(g_ChocoboViewportOffsetX + quad->corner3X * g_ChocoboUiScaleFactor);
        vertex3->y = (float)quad->corner3Y * g_ChocoboUiScaleFactor + g_ChocoboViewportOffsetY + g_ChocoboViewportOffsetBase;
        vertex3->zBits = quad->depth;
        vertex3->rhwBits = FLOAT_ONE_BITS;
        vertex3->color = 0xA0FFFFFF;
        vertex3->specular = 0xFF000000;
        vertex3->uBits = quad->corner3U;
        vertex3->vBits = quad->corner3V;
        quad->dirtyFlag = 1;
    }
}
// Mini_ChocoboEmitSpriteObject with doubled vertex colour. colorR, colorG and colorB are each
// shifted left one and clamped to 0xFF. The same scaled Gfx_EmitTexturedRect call is made, and the
// returned primitive's four vertices (stride 4 from +0x5C) get colorB at +0x5C, colorG at +0x5D,
// colorR at +0x5E and alpha 0xFF at +0x5F. Then the slot's slotUsedFlag and alternateFlag are set
// to 1.
// FUNCTION: FF7 0x0077b03e
void __cdecl Mini_ChocoboEmitSpriteObjectDoubledColor(ChocoboSpriteObject *object)
{
    int b;
    int red;
    int primitive;
    int green;
    unsigned short index;

    red = object->colorR << 1;
    if (red > 255) {
        red = 0xFF;
    }
    green = object->colorG << 1;
    if (green > 255) {
        green = 0xFF;
    }
    b = object->colorB << 1;
    if (b > 255) {
        b = 0xFF;
    }
    primitive = Gfx_EmitTexturedRect(g_ChocoboViewportOffsetX + object->posX * g_ChocoboUiScaleFactor, g_ChocoboViewportOffsetY + object->posY * g_ChocoboUiScaleFactor + g_ChocoboViewportOffsetBase, object->texWidth * g_ChocoboUiScaleFactor, object->texHeight * g_ChocoboUiScaleFactor, object->texX, object->texY, object->texWidth, object->texHeight, object[1].slot, object->depth, FLOAT_ONE_BITS, (int)g_ChocoboHudRenderObjects[object->slot].renderObj);
    for (index = 0; index < 4; index++) {
        *(char *)((char *)primitive + index * 4 + 0x5E) = red;
        *(char *)((char *)primitive + index * 4 + 0x5D) = green;
        *(char *)((char *)primitive + index * 4 + 0x5C) = b;
        *(char *)((char *)primitive + index * 4 + 0x5F) = 0xFF;
    }
    g_ChocoboHudRenderObjects[object->slot].slotUsedFlag = 1;
    g_ChocoboHudRenderObjects[object->slot].alternateFlag = 1;
}
/* Builds black packed color with alpha from the supplied byte and draws its scaled/offset rectangle through the indexed resource helper. Sets both used and alternate resource flags. The retained comparison of an unsigned byte above 0xFF cannot execute its clamp. */
// FUNCTION: FF7 0x0077b1ce
void __cdecl Mini_ChocoboEmitBlackSpriteRect(ChocoboBlackSpriteRect *rect)
{
#pragma pack(push, 1)
    /* Locals by stack slot: see FRAME UNION in lib/codegen.h. */
    union {
        unsigned char storage[4];
        int blackColor;
        struct { unsigned char pad_to_1[0x1]; char zeroByte3; };
        struct { unsigned char pad_to_2[0x2]; char zeroByte2; };
        struct { unsigned char pad_to_3[0x3]; char alpha; };
    } frame;
#pragma pack(pop)

    *(char *)&frame.blackColor = 0;
    frame.zeroByte3 = 0;
    frame.zeroByte2 = 0;
    if (*(unsigned char *)&rect->level > 255) {
        rect->level = 0xFF;
    }
    frame.alpha = rect->level;
    Gfx_EmitFlatRect(g_ChocoboViewportOffsetX + rect->posX * g_ChocoboUiScaleFactor, g_ChocoboViewportOffsetY + rect->posY * g_ChocoboUiScaleFactor + g_ChocoboViewportOffsetBase, rect->width * g_ChocoboUiScaleFactor, rect[1].slotIndex * g_ChocoboUiScaleFactor, frame.blackColor, 0, rect->depth, (int)g_ChocoboHudRenderObjects[rect->slotIndex].renderObj);
    g_ChocoboHudRenderObjects[rect->slotIndex].slotUsedFlag = 1;
    g_ChocoboHudRenderObjects[rect->slotIndex].alternateFlag = 1;
}
/* Per-frame reset: calls Mini_ChocoboEmptyDirtyHudRenderObjectBatches, Mini_ChocoboResetDirtyFixedRenderObjects and Mini_ChocoboClearSpriteObjectDirtyFlags with no arguments, then ResetFrameDrawPool(context) and ResetRenderPools(context). Purely a sequence of calls. */
// FUNCTION: FF7 0x0077b29e
void __cdecl Mini_ChocoboResetPerFrameDrawState(struct GfxEngineContext *context)
{
    Mini_ChocoboEmptyDirtyHudRenderObjectBatches();
    Mini_ChocoboResetDirtyFixedRenderObjects();
    Mini_ChocoboClearSpriteObjectDirtyFlags();
    ResetFrameDrawPool(context);
    ResetRenderPools(context);
}

// The minigame frame draw. Takes the context from GetEngineContext, stamps entry with
// ReadTimestampCounter, and returns at once if g_ChocoboFrameLate is set. Otherwise Gfx_BeginSceneCall
// and pass 0: with render state 2 off it walks the forty slots of the 0x1C-stride table at
// g_ChocoboHudRenderObjects (renderObj, alternateFlag draw-as-object, activeFlag present, slotUsedFlag dirty, readyFlag late) and
// emits each present, dirty, non-late slot through Gfx_DrawRenderObjectCall or
// Gfx_EmitPrimitiveBatchList; then Menu_EmitFontBatchLists, the three batch lists
// g_ChocoboSubmitTriangleRenderObj/g_ChocoboEmitTriangleRenderObj1/g_ChocoboEmitQuadRenderObj1
// gated on g_ChocoboSubmitTrianglesDirty/g_ChocoboEmitTriangleDirty1/g_ChocoboEmitQuadDirty1,
// Mini_ChocoboEmitSpriteObjectsGroup0, and Anim_DrawSkeletonFrame for every entry of the
// g_ChocoboRacerCounts-long array g_pChocoboRacerTable with drawPending set and additive
// clear. Pass 1 repeats it for the late half: g_ChocoboEmitTriangleRenderObj2 and
// g_ChocoboEmitQuadRenderObj2, the object g_ChocoboHudObj when g_ChocoboUiContext and
// g_ChocoboHudObjDirty are both set, Mini_ChocoboEmitSpriteObjectsGroup1, the slots with readyFlag non-
// zero and the skeletons with additive non-zero. Closes with Gfx_EndSceneCall and, when
// context->statsRecord is non-null, Sub64 of the two timestamps into its timeA.
// FUNCTION: FF7 0x0077b2ca
void __cdecl Mini_ChocoboDrawFrame(void)
{
    struct Timestamp64 endTime;
    GfxEngineContext *pEngine;
    unsigned short slotIndex;
    struct Timestamp64 startStamp;

    pEngine = GetEngineContext();
    ReadTimestampCounter(&startStamp);
    if (g_ChocoboFrameLate != 0) {
        return;
    }
    Gfx_BeginSceneCall(0, pEngine);
    Gfx_SetScenePassCall(GFX_SCENE_PASS_OPAQUE, (struct GfxEngineContext *)((int)pEngine));
    Gfx_SetRenderStateCall(RENDER_STATE_LINEAR_FILTER, 0, (struct GfxEngineContext *)((int)pEngine));
    for (slotIndex = 0; slotIndex < 40; slotIndex++) {
        if (g_ChocoboHudRenderObjects[slotIndex].activeFlag != 0 && g_ChocoboHudRenderObjects[slotIndex].slotUsedFlag != 0 && g_ChocoboHudRenderObjects[slotIndex].readyFlag == 0) {
            if (g_ChocoboHudRenderObjects[slotIndex].alternateFlag != 0) {
                Gfx_DrawRenderObjectCall(g_ChocoboHudRenderObjects[slotIndex].renderObj, pEngine);
            } else {
                Gfx_EmitPrimitiveBatchList(g_ChocoboHudRenderObjects[slotIndex].renderObj, pEngine);
            }
        }
    }
    Menu_EmitFontBatchLists(pEngine);
    if (g_ChocoboSubmitTrianglesDirty != 0) {
        Gfx_EmitPrimitiveBatchList(g_ChocoboSubmitTriangleRenderObj, pEngine);
    }
    if (g_ChocoboEmitTriangleDirty1 != 0) {
        Gfx_EmitPrimitiveBatchList(g_ChocoboEmitTriangleRenderObj1, pEngine);
    }
    if (g_ChocoboEmitQuadDirty1 != 0) {
        Gfx_EmitPrimitiveBatchList(g_ChocoboEmitQuadRenderObj1, pEngine);
    }
    Mini_ChocoboEmitSpriteObjectsGroup0(pEngine);
    Gfx_SetRenderStateCall(RENDER_STATE_LINEAR_FILTER, 1, (struct GfxEngineContext *)((int)pEngine));
    for (slotIndex = 0; slotIndex < (*(unsigned short *)&g_ChocoboRacerCounts); slotIndex++) {
        if (g_pChocoboRacerTable[slotIndex].drawPending != 0 && g_pChocoboRacerTable[slotIndex].additive == 0) {
            Anim_DrawSkeletonFrame(((ChocoboRacerModelRecord *)(g_pChocoboRacerTable[slotIndex].animPlayer))->model, (PolygonSkeletonAnim *)(((ChocoboRacerModelRecord *)(g_pChocoboRacerTable[slotIndex].animPlayer))->skeletonAnim), (PolygonBoneTransform *)(g_pChocoboRacerTable[slotIndex].animPlayer + 0x38), (PolygonAnimDraw *)(((ChocoboRacerModelRecord *)(g_pChocoboRacerTable[slotIndex].animPlayer))->animDraw), (GfxEngineContext *)(((ChocoboRacerModelRecord *)(g_pChocoboRacerTable[slotIndex].animPlayer))->engineContext));
        }
    }
    Gfx_SetScenePassCall(GFX_SCENE_PASS_TRANSLUCENT, (struct GfxEngineContext *)((int)pEngine));
    Gfx_SetRenderStateCall(RENDER_STATE_LINEAR_FILTER, 0, (struct GfxEngineContext *)((int)pEngine));
    if (g_ChocoboEmitTriangleDirty2 != 0) {
        Gfx_EmitPrimitiveBatchList(g_ChocoboEmitTriangleRenderObj2, pEngine);
    }
    if (g_ChocoboEmitQuadDirty2 != 0) {
        Gfx_EmitPrimitiveBatchList(g_ChocoboEmitQuadRenderObj2, pEngine);
    }
    if (g_ChocoboUiContext != 0 && g_ChocoboHudObjDirty != 0) {
        Gfx_DrawRenderObjectCall((GfxRenderObject *)g_ChocoboHudObj, pEngine);
    }
    Mini_ChocoboEmitSpriteObjectsGroup1(pEngine);
    for (slotIndex = 0; slotIndex < 40; slotIndex++) {
        if (g_ChocoboHudRenderObjects[slotIndex].activeFlag != 0 && g_ChocoboHudRenderObjects[slotIndex].slotUsedFlag != 0 && g_ChocoboHudRenderObjects[slotIndex].readyFlag != 0) {
            if (g_ChocoboHudRenderObjects[slotIndex].alternateFlag != 0) {
                Gfx_DrawRenderObjectCall(g_ChocoboHudRenderObjects[slotIndex].renderObj, pEngine);
            } else {
                Gfx_EmitPrimitiveBatchList(g_ChocoboHudRenderObjects[slotIndex].renderObj, pEngine);
            }
        }
    }
    Gfx_SetRenderStateCall(RENDER_STATE_LINEAR_FILTER, 1, (struct GfxEngineContext *)((int)pEngine));
    for (slotIndex = 0; slotIndex < (*(unsigned short *)&g_ChocoboRacerCounts); slotIndex++) {
        if (g_pChocoboRacerTable[slotIndex].drawPending != 0 && g_pChocoboRacerTable[slotIndex].additive != 0) {
            Anim_DrawSkeletonFrame(((ChocoboRacerModelRecord *)(g_pChocoboRacerTable[slotIndex].animPlayer))->model, (PolygonSkeletonAnim *)(((ChocoboRacerModelRecord *)(g_pChocoboRacerTable[slotIndex].animPlayer))->skeletonAnim), (PolygonBoneTransform *)(g_pChocoboRacerTable[slotIndex].animPlayer + 0x38), (PolygonAnimDraw *)(((ChocoboRacerModelRecord *)(g_pChocoboRacerTable[slotIndex].animPlayer))->animDraw), (GfxEngineContext *)(((ChocoboRacerModelRecord *)(g_pChocoboRacerTable[slotIndex].animPlayer))->engineContext));
        }
    }
    Gfx_EndSceneCall(pEngine);
    ReadTimestampCounter(&endTime);
    if (pEngine->statsRecord != 0) {
        Sub64(&endTime, &startStamp, &pEngine->statsRecord->timeA);
    }
}

// Syncs a display entry to its player object when animSelectFlag is set; a zero flag does nothing.
// dirty is set to 1 before and after the update. The unsigned-short value is passed to
// Mini_ChocoboSelectAnimationIndex, and the player's activeA, activeB and activeC are set to 1. The
// player's frame index is the lesser of the entry's position and animIndex minus one, with no lower
// clamp. yaw is converted to degrees by multiplying by 360/250, and the heading is its negative,
// plus 180 when uploaded is set. Rotation X is zero and rotation Z is fixed at -180. posX and posZ
// are copied as floats, and posY is copied or, when noGroundOffset is zero, has 10 subtracted.
// FUNCTION: FF7 0x0077b7e2
void __cdecl Mini_ChocoboSyncDisplayEntryToObject(ChocoboRacerEntry *entry)
{
    int padSlot[16]; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    int padWord[84]; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    float yawDegrees;

    if (entry->syncEnabled != 0) {
        entry->drawPending = 1;
        Mini_ChocoboSelectAnimationIndex(entry, *(unsigned short *)&entry->animId);
        entry->player->isActive = 1;
        entry->player->isPlaying = 1;
        entry->player->holdLastFrame = 1;
        if (entry->position >= entry->animIndex) {
            entry->player->frame = entry->animIndex - 1;
        } else {
            entry->player->frame = entry->position;
        }
        yawDegrees = (float)*(unsigned char *)&entry->yaw * 3.6e+02f / 2.5e+02f;
        entry->player->rotationX = 0;
        if (entry->headingFlipped == 0) {
            entry->player->rotationY = -yawDegrees;
        } else {
            entry->player->rotationY = -yawDegrees + 1.8e+02f;
        }
        entry->player->rotationZ = 0xC3340000;
        entry->player->posX = (float)entry->posX;
        if (entry->noGroundOffset != 0) {
            entry->player->posY = (float)entry->posY;
        } else {
            entry->player->posY = (float)(entry->posY - 10);
        }
        entry->player->posZ = (float)entry->posZ;
        entry->drawPending = 1;
    }
}
/* Mechanical forwarder: calls GtePsxMatrixToFloat4x4(psxMatrix, dstMatrix). */
// FUNCTION: FF7 0x0077b964
void __cdecl Mini_ChocoboConvertPsxMatrixToFloat4x4(PsxMatrix *psxMatrix, void *dstMatrix)
{
    GtePsxMatrixToFloat4x4(psxMatrix, (float *)(dstMatrix));
}
/* Adapter around TransformPointByMatrix4x4: copies x, y and z into three consecutive stack ints and passes their address as the point, with matrix matrix and destination dst, so callers can hand over x, y and z as separate arguments instead of an array. */
// FUNCTION: FF7 0x0077b979
void __cdecl Mini_ChocoboTransformPointXyzByMatrix(int matrix, int x, int y, int z, int dst)
{
    int pt[3];

    pt[0] = x;
    pt[1] = y;
    pt[2] = z;
    TransformPointByMatrix4x4((void *)matrix, pt, (void *)dst);
}
/* Copies the 64-byte block at g_ChocoboViewMatrix into g_ChocoboContextMatrix, then calls Gfx_SetContextMatrix(&g_ChocoboContextMatrix, index). The copy is a single 64-byte structure assignment. */
// FUNCTION: FF7 0x0077b9a9
void __cdecl Mini_ChocoboSnapshotViewMatrix(struct GfxEngineContext *context)
{
    g_ChocoboContextMatrix = *&g_ChocoboViewMatrix;
    Gfx_SetContextMatrix(&g_ChocoboContextMatrix, context);
}
// Projects a triangle and appends it to a batch. Transforms point0, point1 and point2 through
// matrix with TransformPointByMatrix4x4, and does nothing unless all three results have a positive
// fourth component. Otherwise it takes a node with AcquireBatchNode(1, batch) and fills three
// 0x20-byte vertices at node+0x70. Each vertex holds its transformed x, y and z, each multiplied by
// the reciprocal of that fourth component, the reciprocal as rhw, and value0, value1 or value2 as
// color.
// FUNCTION: FF7 0x0077b9d4
void __cdecl Mini_ChocoboAppendProjectedTriangle(int value0, int value1, int value2, int point0, int point1, int point2, int matrix, GfxRenderObject *batch)
{
    GfxHomogeneousVec4 corner0;
    GfxHomogeneousVec4 corner1;
    GfxHomogeneousVec4 corner2;
    float startRcpW;
    GfxTlVertex *vertexPtr1;
    float invWidth1;
    GfxTlVertex *vertex2;
    float recipWidthMeasure;
    GfxTlVertex *vertex0;

    TransformPointByMatrix4x4((void *)matrix, (void *)point0, &corner0);
    if (corner0.w > 0.0) {
        TransformPointByMatrix4x4((void *)matrix, (void *)point1, &corner1);
        if (corner1.w > 0.0) {
            TransformPointByMatrix4x4((void *)matrix, (void *)point2, &corner2);
            if (corner2.w > 0.0) {
                if (AcquireBatchNode(1, batch) != 0) {
                    startRcpW = 1.0f / corner0.w;
                    vertex0 = (GfxTlVertex *)(batch->vertexCursor);
                    vertex0->x = corner0.x * startRcpW;
                    vertex0->y = corner0.y * startRcpW;
                    vertex0->z = corner0.z * startRcpW;
                    vertex0->rhw = startRcpW;
                    vertex0->color = value0;
                    invWidth1 = 1.0f / corner1.w;
                    vertexPtr1 = (GfxTlVertex *)(batch->vertexCursor + 0x20);
                    vertexPtr1->x = corner1.x * invWidth1;
                    vertexPtr1->y = corner1.y * invWidth1;
                    vertexPtr1->z = corner1.z * invWidth1;
                    vertexPtr1->rhw = invWidth1;
                    vertexPtr1->color = value1;
                    recipWidthMeasure = 1.0f / corner2.w;
                    vertex2 = (GfxTlVertex *)(batch->vertexCursor + 0x40);
                    vertex2->x = corner2.x * recipWidthMeasure;
                    vertex2->y = corner2.y * recipWidthMeasure;
                    vertex2->z = corner2.z * recipWidthMeasure;
                    vertex2->rhw = recipWidthMeasure;
                    vertex2->color = value2;
                }
            }
        }
    }
}
// Unpacks a triangle record and passes it to Mini_ChocoboAppendProjectedTriangle. The three
// per-vertex values are the record's vertex0Value, vertex1Value and vertex2Value. The three points
// are the record itself, record+0xC and record+0x18. The matrix and batch arguments are forwarded
// unchanged.
// FUNCTION: FF7 0x0077bb50
void __cdecl Mini_ChocoboEmitTriangleRecord(int matrix, GfxRenderObject *batch, int record)
{
    Mini_ChocoboAppendProjectedTriangle(((ChocoboTriangleRecord *)record)->vertex0Value, ((ChocoboTriangleRecord *)record)->vertex1Value, ((ChocoboTriangleRecord *)record)->vertex2Value, record, record + 0xC, record + 0x18, matrix, batch);
}

// Converts three signed-short XYZ positions to three contiguous float vectors, forces each supplied
// color alpha to 255 and swaps its low and third bytes. Passes the converted colors and vectors
// with matrix and batch to Mini_ChocoboAppendProjectedTriangle. The packed union provides native
// color-byte aliases; performs no allocation, index or pointer checks.
// FUNCTION: FF7 0x0077bb8c
void __cdecl Mini_ChocoboEmitRawTriangle(int matrix, GfxRenderObject *batch, ChocoboShortPointDepth *point0, ChocoboShortPointDepth *point1, ChocoboShortPointDepth *point2, int color0, int color1, int color2)
{
#pragma pack(push, 1)
    /* Locals by stack slot: see FRAME UNION in lib/codegen.h. */
    union {
        unsigned char storage[52];
        GfxHomogeneousPoint vertex0;
        struct { unsigned char pad_to_C[0xC]; GfxHomogeneousPoint vertex2; };
        struct { unsigned char pad_to_18[0x18]; int triColor2; };
        struct { unsigned char pad_to_1A[0x1A]; char colorSwapByte2; };
        struct { unsigned char pad_to_1C[0x1C]; GfxHomogeneousPoint vertex1; };
        struct { unsigned char pad_to_28[0x28]; int triColor0; };
        struct { unsigned char pad_to_2A[0x2A]; char colorSwapByte0; };
        struct { unsigned char pad_to_2C[0x2C]; int triColor1; };
        struct { unsigned char pad_to_2E[0x2E]; char colorSwapByte1; };
        struct { unsigned char pad_to_30[0x30]; char swapTmp; };
    } frame;
#pragma pack(pop)

    frame.triColor0 = color0 | 0xFF000000;
    frame.swapTmp = *(char *)&frame.triColor0;
    *(char *)&frame.triColor0 = frame.colorSwapByte0;
    frame.colorSwapByte0 = frame.swapTmp;
    frame.triColor1 = color1 | 0xFF000000;
    frame.swapTmp = *(char *)&frame.triColor1;
    *(char *)&frame.triColor1 = frame.colorSwapByte1;
    frame.colorSwapByte1 = frame.swapTmp;
    frame.triColor2 = color2 | 0xFF000000;
    frame.swapTmp = *(char *)&frame.triColor2;
    *(char *)&frame.triColor2 = frame.colorSwapByte2;
    frame.colorSwapByte2 = frame.swapTmp;
    frame.vertex0.x = (float)point0->x;
    frame.vertex0.y = (float)point0->y;
    frame.vertex0.z = (float)point0->z;
    frame.vertex1.x = (float)point1->x;
    frame.vertex1.y = (float)point1->y;
    frame.vertex1.z = (float)point1->z;
    frame.vertex2.x = (float)point2->x;
    frame.vertex2.y = (float)point2->y;
    frame.vertex2.z = (float)point2->z;
    Mini_ChocoboAppendProjectedTriangle(frame.triColor0, frame.triColor1, frame.triColor2, (int)(&frame.vertex0), (int)(&frame.vertex1), (int)(&frame.vertex2), matrix, batch);
}
/* Transforms four caller points through matrix in sequence, stopping as soon as a homogeneous W is not positive. On four positive results and successful acquisition of batch, writes four 32-byte vertices with divided XYZ, reciprocal W and per-vertex colors value0 through value3. Does not initialize specular or UV fields here, and does not explicitly submit or advance the batch. */
// FUNCTION: FF7 0x0077bca4
void __cdecl Mini_ChocoboAppendProjectedQuad(int value0, int value1, int value2, int value3, int point0, int point1, int point2, int point3, int matrix, GfxRenderObject *batch)
{
    GfxHomogeneousVec4 corner0;
    GfxHomogeneousVec4 corner1;
    GfxHomogeneousVec4 corner2;
    GfxHomogeneousVec4 corner3;
    float invWFirst;
    GfxTlVertex *vertex0;
    GfxTlVertex *vertexPtr1;
    GfxTlVertex *vertex2;
    float invWidth1;
    float recipWidth2;
    GfxTlVertex *vertex3;
    float recipWidth3;

    TransformPointByMatrix4x4((void *)matrix, (void *)point0, &corner0);
    if (corner0.w > 0.0) {
        TransformPointByMatrix4x4((void *)matrix, (void *)point1, &corner1);
        if (corner1.w > 0.0) {
            TransformPointByMatrix4x4((void *)matrix, (void *)point2, &corner2);
            if (corner2.w > 0.0) {
                TransformPointByMatrix4x4((void *)matrix, (void *)point3, &corner3);
                if (corner3.w > 0.0) {
                    if (AcquireBatchNode(1, batch) != 0) {
                        invWFirst = 1.0f / corner0.w;
                        vertex0 = (GfxTlVertex *)(batch->vertexCursor);
                        vertex0->x = corner0.x * invWFirst;
                        vertex0->y = corner0.y * invWFirst;
                        vertex0->z = corner0.z * invWFirst;
                        vertex0->rhw = invWFirst;
                        vertex0->color = value0;
                        invWidth1 = 1.0f / corner1.w;
                        vertexPtr1 = (GfxTlVertex *)(batch->vertexCursor + 0x20);
                        vertexPtr1->x = corner1.x * invWidth1;
                        vertexPtr1->y = corner1.y * invWidth1;
                        vertexPtr1->z = corner1.z * invWidth1;
                        vertexPtr1->rhw = invWidth1;
                        vertexPtr1->color = value1;
                        recipWidth2 = 1.0f / corner2.w;
                        vertex2 = (GfxTlVertex *)(batch->vertexCursor + 0x40);
                        vertex2->x = corner2.x * recipWidth2;
                        vertex2->y = corner2.y * recipWidth2;
                        vertex2->z = corner2.z * recipWidth2;
                        vertex2->rhw = recipWidth2;
                        vertex2->color = value2;
                        recipWidth3 = 1.0f / corner3.w;
                        vertex3 = (GfxTlVertex *)(batch->vertexCursor + 0x60);
                        vertex3->x = corner3.x * recipWidth3;
                        vertex3->y = corner3.y * recipWidth3;
                        vertex3->z = corner3.z * recipWidth3;
                        vertex3->rhw = recipWidth3;
                        vertex3->color = value3;
                    }
                }
            }
        }
    }
}
/* Calls Mini_ChocoboAppendProjectedQuad with four per-vertex dwords from record+0x30 through +0x3c, four point addresses spaced twelve bytes from record, and the supplied matrix and batch arguments. */
// FUNCTION: FF7 0x0077be95
void __cdecl Mini_ChocoboEmitQuadRecord(int matrix, GfxRenderObject *batch, int record)
{
    Mini_ChocoboAppendProjectedQuad(((ChocoboProjectedQuadRecord *)record)->point0, ((ChocoboProjectedQuadRecord *)record)->point1, ((ChocoboProjectedQuadRecord *)record)->point2, ((ChocoboProjectedQuadRecord *)record)->point3, record, record + 0xC, record + 0x18, record + 0x24, matrix, batch);
}

// Converts four supplied signed-short XYZ triplets into local float vectors. Forces each supplied
// packed color alpha to 255 and swaps its byte 0 and byte 2, preserving the middle color byte.
// Passes the four converted colors and vector addresses to Mini_ChocoboAppendProjectedQuad followed by matrix and batch.
// Uses the packed local frame to preserve each contiguous vector and color layout; performs no
// validation or allocation.
// FUNCTION: FF7 0x0077bedf
void __cdecl Mini_ChocoboSubmitShortXyzQuadColors(int matrix, GfxRenderObject *batch, ChocoboShortPointDepth *point0, ChocoboShortPointDepth *point1, ChocoboShortPointDepth *point2, ChocoboShortPointDepth *point3, int color0, int color1, int color2, int color3)
{
#pragma pack(push, 1)
    /* Locals by stack slot: see FRAME UNION in lib/codegen.h. */
    union {
        unsigned char storage[68];
        GfxHomogeneousPoint vertex0;
        struct { unsigned char pad_to_C[0xC]; GfxHomogeneousPoint vertex2; };
        struct { unsigned char pad_to_18[0x18]; int triColor2; };
        struct { unsigned char pad_to_1A[0x1A]; char colorSwapByte2; };
        struct { unsigned char pad_to_1C[0x1C]; GfxHomogeneousPoint vertex1; };
        struct { unsigned char pad_to_28[0x28]; int triColor3; };
        struct { unsigned char pad_to_2A[0x2A]; char colorSwapByte3; };
        struct { unsigned char pad_to_2C[0x2C]; int triColor0; };
        struct { unsigned char pad_to_2E[0x2E]; char colorSwapByte0; };
        struct { unsigned char pad_to_30[0x30]; int triColor1; };
        struct { unsigned char pad_to_32[0x32]; char colorSwapByte1; };
        struct { unsigned char pad_to_34[0x34]; char swapTmp; };
        struct { unsigned char pad_to_38[0x38]; GfxHomogeneousPoint vertex3; };
    } frame;
#pragma pack(pop)

    frame.triColor0 = color0 | 0xFF000000;
    frame.swapTmp = *(char *)&frame.triColor0;
    *(char *)&frame.triColor0 = frame.colorSwapByte0;
    frame.colorSwapByte0 = frame.swapTmp;
    frame.triColor1 = color1 | 0xFF000000;
    frame.swapTmp = *(char *)&frame.triColor1;
    *(char *)&frame.triColor1 = frame.colorSwapByte1;
    frame.colorSwapByte1 = frame.swapTmp;
    frame.triColor2 = color2 | 0xFF000000;
    frame.swapTmp = *(char *)&frame.triColor2;
    *(char *)&frame.triColor2 = frame.colorSwapByte2;
    frame.colorSwapByte2 = frame.swapTmp;
    frame.triColor3 = color3 | 0xFF000000;
    frame.swapTmp = *(char *)&frame.triColor3;
    *(char *)&frame.triColor3 = frame.colorSwapByte3;
    frame.colorSwapByte3 = frame.swapTmp;
    frame.vertex0.x = (float)point0->x;
    frame.vertex0.y = (float)point0->y;
    frame.vertex0.z = (float)point0->z;
    frame.vertex1.x = (float)point1->x;
    frame.vertex1.y = (float)point1->y;
    frame.vertex1.z = (float)point1->z;
    frame.vertex2.x = (float)point2->x;
    frame.vertex2.y = (float)point2->y;
    frame.vertex2.z = (float)point2->z;
    frame.vertex3.x = (float)point3->x;
    frame.vertex3.y = (float)point3->y;
    frame.vertex3.z = (float)point3->z;
    Mini_ChocoboAppendProjectedQuad(frame.triColor0, frame.triColor1, frame.triColor2, frame.triColor3, (int)(&frame.vertex0), (int)(&frame.vertex1), (int)(&frame.vertex2), (int)(&frame.vertex3), matrix, batch);
}
/* Transforms four XYZ corners by matrix into homogeneous clip-space vectors, stopping as soon as a transformed W is nonpositive. If all four W values are positive and batch acquisition succeeds, fills four vertices with divided XYZ, reciprocal W, white diffuse color and raw UV pairs from quad. Specular fields and batch-pointer advancement are left untouched. */
// FUNCTION: FF7 0x0077c04b
void __cdecl Mini_ChocoboProjectQuadToBatch(ChocoboQuadUvs *quad, int matrix, GfxRenderObject *batch)
{
    GfxHomogeneousVec4 corner0;
    GfxHomogeneousVec4 corner1;
    GfxHomogeneousVec4 corner2;
    GfxHomogeneousVec4 corner3;
    int diffuse;
    float invWidth1;
    ChocoboQuadVertex *pVertex0;
    ChocoboQuadVertex *nextVertex;
    float recipWA;
    ChocoboQuadVertex *vertexB;
    float invWFourth;
    ChocoboQuadVertex *vertexC;
    float nodeOneOverW;

    diffuse = 0xFFFFFFFF;
    TransformPointByMatrix4x4((void *)matrix, &quad->corners[0], &corner0);
    if (corner0.w > 0.0) {
        TransformPointByMatrix4x4((void *)matrix, &quad->corners[1], &corner1);
        if (corner1.w > 0.0) {
            TransformPointByMatrix4x4((void *)matrix, &quad->corners[2], &corner2);
            if (corner2.w > 0.0) {
                TransformPointByMatrix4x4((void *)matrix, &quad->corners[3], &corner3);
                if (corner3.w > 0.0) {
                    if (AcquireBatchNode(1, batch) != 0) {
                        recipWA = 1.0f / corner0.w;
                        pVertex0 = (ChocoboQuadVertex *)(batch->vertexCursor);
                        pVertex0->x = corner0.x * recipWA;
                        pVertex0->y = corner0.y * recipWA;
                        pVertex0->z = corner0.z * recipWA;
                        pVertex0->w = recipWA;
                        pVertex0->diffuse = diffuse;
                        pVertex0->texU = quad->tex0U;
                        pVertex0->texV = quad->tex0V;
                        invWidth1 = 1.0f / corner1.w;
                        vertexB = (ChocoboQuadVertex *)(batch->vertexCursor + 0x20);
                        vertexB->x = corner1.x * invWidth1;
                        vertexB->y = corner1.y * invWidth1;
                        vertexB->z = corner1.z * invWidth1;
                        vertexB->w = invWidth1;
                        vertexB->diffuse = diffuse;
                        vertexB->texU = quad->tex1U;
                        vertexB->texV = quad->tex1V;
                        nodeOneOverW = 1.0f / corner2.w;
                        vertexC = (ChocoboQuadVertex *)(batch->vertexCursor + 0x40);
                        vertexC->x = corner2.x * nodeOneOverW;
                        vertexC->y = corner2.y * nodeOneOverW;
                        vertexC->z = corner2.z * nodeOneOverW;
                        vertexC->w = nodeOneOverW;
                        vertexC->diffuse = diffuse;
                        vertexC->texU = quad->tex2U;
                        vertexC->texV = quad->tex2V;
                        invWFourth = 1.0f / corner3.w;
                        nextVertex = (ChocoboQuadVertex *)(batch->vertexCursor + 0x60);
                        nextVertex->x = corner3.x * invWFourth;
                        nextVertex->y = corner3.y * invWFourth;
                        nextVertex->z = corner3.z * invWFourth;
                        nextVertex->w = invWFourth;
                        nextVertex->diffuse = diffuse;
                        nextVertex->texU = quad->tex3U;
                        nextVertex->texV = quad->tex3V;
                    }
                }
            }
        }
    }
}

// Converts a short XYZ point to float and transforms it through the supplied matrix.
// Returns transformed depth divided by positive W, or 0.9990000129f when W is nonpositive.
// FUNCTION: FF7 0x0077c2ac
float __cdecl Mini_ChocoboShortPointProjectedDepth(ChocoboShortPointDepth *point, int matrix)
{
    float invW;
    GfxHomogeneousVec4 projPt;
    int xRaw;
    GfxHomogeneousPoint srcPt;
    int yRaw;
    int zWord;

    xRaw = point->x;
    srcPt.x = xRaw;
    yRaw = point->y;
    srcPt.y = yRaw;
    zWord = point->z;
    srcPt.z = zWord;
    TransformPointByMatrix4x4((void *)matrix, &srcPt, &projPt);
    if (projPt.w > 0.0) {
        invW = 1.0f / projPt.w;
        return projPt.z * invW;
    } else {
        return 0.9990000128746033f;
    }
}

// Packs four short XYZ corner positions and four UV attribute pairs into a ChocoboQuadUvs
// record and forwards it to Mini_ChocoboProjectQuadToBatch.
// FUNCTION: FF7 0x0077c323
void __cdecl Mini_ChocoboSubmitShortQuadWithUvs(int matrix, GfxRenderObject *batch, ChocoboShortPointDepth *point0, ChocoboShortPointDepth *point1, ChocoboShortPointDepth *point2, ChocoboShortPointDepth *point3, int texU0, int texV0, int texU1, int texV1, int texU2, int texV2, int texU3, int texV3)
{
    ChocoboQuadUvs quad;

    quad.corners[0].x = (float)point0->x;
    quad.corners[0].y = (float)point0->y;
    quad.corners[0].z = (float)point0->z;
    quad.corners[1].x = (float)point1->x;
    quad.corners[1].y = (float)point1->y;
    quad.corners[1].z = (float)point1->z;
    quad.corners[2].x = (float)point2->x;
    quad.corners[2].y = (float)point2->y;
    quad.corners[2].z = (float)point2->z;
    quad.corners[3].x = (float)point3->x;
    quad.corners[3].y = (float)point3->y;
    quad.corners[3].z = (float)point3->z;
    quad.tex0U = texU0;
    quad.tex0V = texV0;
    quad.tex1U = texU1;
    quad.tex1V = texV1;
    quad.tex2U = texU2;
    quad.tex2V = texV2;
    quad.tex3U = texU3;
    quad.tex3V = texV3;
    Mini_ChocoboProjectQuadToBatch(&quad, matrix, batch);
}
/* Loads the race the field asked for, in five calls: Mini_ChocoboRaceInitFromSavemap reads the
   course variant, betting and race class from the savemap; Mini_ChocoboRaceInitRenderAndAssets
   (renderSetup, assetSetup) creates the render objects and loads chocobo.wat, the course sounds
   and the racer models; Mini_ChocoboRaceBuildRacers builds the six racers;
   Mini_ChocoboRaceSelectRacerStateAtRoutePoint(0, 0, 0) puts racer 0's working state at route
   point 0 of segment 0; Mini_ChocoboRaceSendSoundCommand23 sends sound command 0x23 with
   argument 0x40. Called once from Mini_ChocoboSetupCamera on module entry. */
// FUNCTION: FF7 0x0077c430
void __cdecl Mini_ChocoboStartRaceSequence(GfxEngineContext *renderSetup, void *assetSetup)
{
    Mini_ChocoboRaceInitFromSavemap();
    Mini_ChocoboRaceInitRenderAndAssets(renderSetup, assetSetup);
    Mini_ChocoboRaceBuildRacers();
    Mini_ChocoboRaceSelectRacerStateAtRoutePoint(0, 0, 0);
    Mini_ChocoboRaceSendSoundCommand23();
}

// Runs the racer module state machine until it reaches a frame-processing state. Initializes
// selection or starts directly according to the entry mode, sets up racing state and sound, then
// updates scene flags, racer motion/model records, HUD, input toggles and frame counters while
// racing. Fade-out or time/input conditions transition to results; assigns remaining zero-ranked
// racers successive ranks after reordering their progress/index pairs, dispatches results sound
// and either opens the result screen or writes the first racer rank minus one to the return byte
// and signals completion. Preserves the source self-assignment of the second model record
// previous-animation field and its unusual result sorting comparisons. Unsupported state values
// keep the outer loop running indefinitely.
// FUNCTION: FF7 0x0077c462
void __cdecl Mini_ChocoboRunRaceResultLoop(void)
{
#pragma pack(push, 1)
    /* Locals by stack slot: see FRAME UNION in lib/codegen.h. */
    union {
        unsigned char storage[112];
        int sortInner;
        struct { unsigned char pad_to_4[0x4]; int unrankedCount; };
        struct { unsigned char pad_to_8[0x8]; int nextRank; };
        struct { unsigned char pad_to_C[0xC]; int swapTmp; };
        struct { unsigned char pad_to_10[0x10]; int unrankedProgress[6]; };
        struct { unsigned char pad_to_28[0x28]; int unrankedRacers[6]; };
        struct { unsigned char pad_to_40[0x40]; ChocoboRacerEntry *racerRecord; };
        struct { unsigned char pad_to_48[0x48]; ChocoboRacerEntry *racerOneRecord; };
        struct { unsigned char pad_to_4C[0x4C]; int racerIndex; };
        struct { unsigned char pad_to_50[0x50]; int position; };
        struct { unsigned char pad_to_54[0x54]; int tmpCounter; };
        struct { unsigned char pad_to_58[0x58]; int startValueA; };
        struct { unsigned char pad_to_5C[0x5C]; int startValueB; };
        struct { unsigned char pad_to_60[0x60]; int tmpResult; };
        struct { unsigned char pad_to_64[0x64]; ChocoboRacer *segment; };
        struct { unsigned char pad_to_68[0x68]; int loopDone; };
        struct { unsigned char pad_to_6C[0x6C]; int segmentValue; };
    } frame;
#pragma pack(pop)

    frame.tmpCounter = 0;
    frame.startValueA = 0x190;
    frame.startValueB = 0x1E8;
    frame.tmpResult = 0;
    frame.loopDone = 0;
    while (frame.loopDone == 0) {
        switch (g_ChocoboRacePhase) {
        case CHOCOBO_RACE_PHASE_SETUP:
            if (gSavemap.chocoboRaceNoBetting == 0) {
                Mini_ChocoboRaceResetBetScreen();
                g_ChocoboRacePhase = CHOCOBO_RACE_PHASE_BET_SCREEN;
            } else {
                g_ChocoboRacePhase = CHOCOBO_RACE_PHASE_START;
            }
            frame.loopDone = 0;
            g_ChocoboCameraControlRecord.initialized = 0;
            break;
        case CHOCOBO_RACE_PHASE_BET_SCREEN:
            frame.loopDone = 1;
            Mini_ChocoboRaceUpdateBetScreen();
            break;
        case CHOCOBO_RACE_PHASE_START:
            frame.loopDone = 0;
            Mini_ChocoboResetRacerModelAngles();
            g_ChocoboViewedRacer = 0;
            g_ChocoboFadeLevel = 0xFF;
            g_ChocoboFadeStep = 0xFFFFFFF0;
            for (frame.racerIndex = 0; frame.racerIndex < 6; frame.racerIndex++) {
                if (g_ChocoboPlayerRides != 0 && g_ChocoboRacers[frame.racerIndex].lane == 0) {
                    continue;
                }
                g_ChocoboRacers[frame.racerIndex].stamina <<= 1;
                g_ChocoboRacers[frame.racerIndex].staminaMax <<= 1;
            }
            g_pChocoboSoundCommand->soundCommand = SOUND_MUSIC_PLAY;
            g_pChocoboSoundCommand->soundArg = 8;
            SoundDispatchCommand((short)g_pChocoboSoundCommand->soundCommand, g_pChocoboSoundCommand->soundArg, 0, 0, 0, 0, 0, 0, 0);
            g_ChocoboCameraControlRecord.clearedState1 = 0;
            g_ChocoboCameraControlRecord.clearedState0 = g_ChocoboCameraControlRecord.clearedState1;
            g_ChocoboFrameCounter = 0;
            g_ChocoboRacePhase = CHOCOBO_RACE_PHASE_RACE;
            g_ChocoboCameraControlRecord.initialized = 0;
            break;
        case CHOCOBO_RACE_PHASE_RACE:
            frame.loopDone = 1;
            if (g_ChocoboRaceTimer > 3000) {
                g_ChocoboFadeStep = 16;
                if (g_ChocoboCameraControlRecord.initialized == 0) {
                    g_pChocoboSoundCommand->soundCommand = SOUND_MUSIC_VOLUME_TRANS;
                    g_pChocoboSoundCommand->soundArg = 0x3C;
                    g_pChocoboSoundCommand->soundParam1 = 0;
                    SoundDispatchCommand((short)g_pChocoboSoundCommand->soundCommand, g_pChocoboSoundCommand->soundArg, g_pChocoboSoundCommand->soundParam1, 0, 0, 0, 0, 0, 0);
                    g_ChocoboCameraControlRecord.initialized = 1;
                }
            }
            g_ChocoboSpriteClearedWord = 0;
            Mini_ChocoboRaceUpdateCameraTargets();
            g_ChocoboCameraControlRecord.bufferPtr = &g_pChocoboCourseWaypoints[g_ChocoboRacers[g_ChocoboViewedRacer].segment];
            if (g_ChocoboCourseVariant == 1 && g_ChocoboRacers[g_ChocoboViewedRacer].segment > 53 && g_ChocoboRacers[g_ChocoboViewedRacer].segment < 155) {
                g_ChocoboCameraControlRecord.bufferPtr->cameraFlags = 1;
            }
            if ((g_ChocoboCameraControlRecord.bufferPtr->cameraFlags & 1) != 0) {
                Mini_ChocoboRaceSubmitCourseTriangles();
            }
            if ((g_ChocoboCameraControlRecord.bufferPtr->cameraFlags & 2) != 0) {
                (g_ChocoboCameraRecord.colorR) = g_ChocoboCameraControlRecord.bufferPtr->overlayColorR;
                (g_ChocoboCameraRecord.colorG) = g_ChocoboCameraControlRecord.bufferPtr->overlayColorG;
                (g_ChocoboCameraRecord.colorB) = g_ChocoboCameraControlRecord.bufferPtr->overlayColorB;
                Mini_ChocoboEmitFlatSpriteRect((struct ChocoboFlatSpriteRect *)&g_ChocoboCameraRecord);
            }
            Mini_ChocoboRaceRankAndUpdateRacers();
            Mini_ChocoboRaceSubmitCourseRingSpan();
            Mini_ChocoboAdvanceRingSpan();
            for (frame.racerIndex = 0; frame.racerIndex < 6; frame.racerIndex++) {
                if (g_ChocoboRacerOnScreen[frame.racerIndex] != 0) {
                    frame.segment = &g_ChocoboRacers[frame.racerIndex];
                    frame.segmentValue = frame.segment->targetIndex;
                    frame.position = frame.segment->animPhase >> 8;
                    frame.racerOneRecord = &g_pChocoboRacerTable[frame.segment->lane];
                    frame.racerRecord = &g_pChocoboRacerTable[frame.segment->tableIndex];
                    frame.racerOneRecord->prevAnimId = frame.racerOneRecord->animId;
                    frame.racerOneRecord->animId = *(short *)&frame.segmentValue;
                    frame.racerOneRecord->position = frame.position;
                    frame.racerRecord->prevAnimId = frame.racerRecord->prevAnimId;
                    frame.racerRecord->animId = *(short *)&frame.segmentValue;
                    frame.racerRecord->position = frame.position;
                    Mini_ChocoboSyncDisplayEntryToObject(frame.racerOneRecord);
                    Mini_ChocoboSyncDisplayEntryToObject(frame.racerRecord);
                }
            }
            g_ChocoboStartTimer++;
            if (g_ChocoboStartTimer == 60) {
                g_ChocoboRaceAdvanceEnabled = 0xFFFFFFFF;
                for (frame.racerIndex = 0; frame.racerIndex < 6; frame.racerIndex++) {
                    if (g_ChocoboRacers[frame.racerIndex].hasStartBoost != 0) {
                        g_ChocoboRacers[frame.racerIndex].dashTimer = 60;
                    } else {
                        g_ChocoboRacers[frame.racerIndex].dashTimer = 10;
                    }
                }
            }
            g_ChocoboPrevInputLatch = *(int *)&g_ChocoboPackedInputLatches;
            if ((*(int *)&g_ChocoboPackedInputLatches & INPUT_START) != 0 && g_ChocoboSkipPromptActive != 0) {
                g_ChocoboFadeStep = 16;
                g_pChocoboSoundCommand->soundCommand = SOUND_MUSIC_VOLUME_TRANS;
                g_pChocoboSoundCommand->soundArg = 0x3C;
                g_pChocoboSoundCommand->soundParam1 = 0;
                SoundDispatchCommand((short)g_pChocoboSoundCommand->soundCommand, g_pChocoboSoundCommand->soundArg, g_pChocoboSoundCommand->soundParam1, 0, 0, 0, 0, 0, 0);
            }
            Mini_ChocoboPackInputLatches();
            if (g_ChocoboPrevInputLatch != *(int *)&g_ChocoboPackedInputLatches && g_ChocoboPlayerRides != 0 && (*(int *)&g_ChocoboPackedInputLatches & INPUT_SELECT) != 0) {
                (g_ChocoboRacers[0].autoPilot) = (g_ChocoboRacers[0].autoPilot) == 0;
            }
            if (g_ChocoboCameraControlRecord.toggle != 0) {
                if ((*(int *)&g_ChocoboPackedInputLatches & INPUT_R1) != 0) {
                    g_ChocoboCameraControlRecord.toggle = g_ChocoboCameraControlRecord.toggle == 0;
                    g_ChocoboCameraControlRecord.frameCounter++;
                }
            } else if ((*(int *)&g_ChocoboPackedInputLatches & INPUT_R2) != 0) {
                g_ChocoboCameraControlRecord.toggle = g_ChocoboCameraControlRecord.toggle == 0;
                g_ChocoboCameraControlRecord.frameCounter++;
            }
            if (g_ChocoboPlayerRides != 0 && g_ChocoboCameraControlRecord.frameCounter > 10) {
                (g_ChocoboRacers[0].stamina) += (g_ChocoboRacers[0].staminaMax) / 150;
                if ((g_ChocoboRacers[0].stamina) > (g_ChocoboRacers[0].staminaMax)) {
                    (g_ChocoboRacers[0].stamina) = (g_ChocoboRacers[0].staminaMax);
                }
                g_ChocoboCameraControlRecord.frameCounter = 0;
            }
            if (g_ChocoboFadeLevel > 255 && g_ChocoboFadeStep > 0) {
                g_ChocoboFadeStep = 0;
                g_ChocoboRacePhase = CHOCOBO_RACE_PHASE_FINISH;
            }
            if (g_ChocoboRacePhase == CHOCOBO_RACE_PHASE_RACE) {
                g_ChocoboRacers[0].countdown--;
                g_ChocoboFrameCounter++;
                Mini_ChocoboSubmitRaceHud();
                Mini_ChocoboRaceUpdateFadeOverlay();
            }
            Mini_ChocoboDrawFrame();
            break;
        case CHOCOBO_RACE_PHASE_FINISH:
            frame.nextRank = 0;
            frame.unrankedCount = 0;
            frame.loopDone = 0;
            for (frame.racerIndex = 0; frame.racerIndex < 6; frame.racerIndex++) {
                if (g_ChocoboRacers[frame.racerIndex].place > frame.nextRank) {
                    frame.nextRank = g_ChocoboRacers[frame.racerIndex].place;
                }
            }
            frame.nextRank++;
            for (frame.racerIndex = 0; frame.racerIndex < 6; frame.racerIndex++) {
                if (g_ChocoboRacers[frame.racerIndex].place == 0) {
                    frame.unrankedRacers[frame.unrankedCount] = frame.racerIndex;
                    frame.unrankedProgress[frame.unrankedCount] = g_ChocoboRacers[frame.racerIndex].segment;
                    frame.unrankedCount++;
                }
            }
            for (frame.racerIndex = 0; frame.racerIndex < frame.unrankedCount; frame.racerIndex++) {
                for (frame.sortInner = 0; frame.sortInner < frame.unrankedCount - 1; frame.sortInner++) {
                    if (frame.unrankedProgress[frame.sortInner] < frame.unrankedProgress[frame.racerIndex]) {
                        frame.swapTmp = frame.unrankedProgress[frame.sortInner];
                        frame.unrankedProgress[frame.sortInner] = frame.unrankedProgress[frame.racerIndex];
                        frame.unrankedProgress[frame.racerIndex] = frame.swapTmp;
                        frame.swapTmp = frame.unrankedRacers[frame.sortInner];
                        frame.unrankedRacers[frame.sortInner] = frame.unrankedRacers[frame.racerIndex];
                        frame.unrankedRacers[frame.racerIndex] = frame.swapTmp;
                    }
                }
            }
            for (frame.racerIndex = 0; frame.racerIndex < frame.unrankedCount; frame.racerIndex++) {
                g_ChocoboRacers[frame.unrankedRacers[frame.racerIndex]].place = *(short *)&frame.nextRank;
                frame.nextRank++;
            }
            g_pChocoboSoundCommand->soundCommand = 0xE4;
            g_pChocoboSoundCommand->soundArg = 0x40;
            SoundDispatchCommand((short)g_pChocoboSoundCommand->soundCommand, g_pChocoboSoundCommand->soundArg, 0, 0, 0, 0, 0, 0, 0);
            if (gSavemap.chocoboRaceNoBetting == 0) {
                Mini_ChocoboRaceBeginResultScreen();
                g_ChocoboRacePhase = CHOCOBO_RACE_PHASE_RESULT_SCREEN;
            } else {
                g_ChocoboRacePhase = CHOCOBO_RACE_PHASE_EXIT;
            }
            break;
        case CHOCOBO_RACE_PHASE_RESULT_SCREEN:
            Mini_ChocoboRaceUpdateResultScreen();
            frame.loopDone = 1;
            break;
        case CHOCOBO_RACE_PHASE_EXIT:
            gSavemap.chocoboRacePlace = g_ChocoboRacers[0].place - 1;
            g_ChocoboExitFlag = 1;
            frame.loopDone = 1;
        }
    }
}

// Reads the element count from *(int *)g_ChocoboTrackData, reduces g_ChocoboCameraBaseSegment and g_ChocoboCameraTargetSegment modulo
// that count into two ring indices r and q, and hands the resulting span to Mini_ChocoboStepAnimatedRecordRange. When r
// is greater than q the span wraps the end of the ring, so it issues two calls, 0 to q and r to
// the count; otherwise a single call r to q.
// FUNCTION: FF7 0x0077ccff
void __cdecl Mini_ChocoboAdvanceRingSpan(void)
{
    int segmentCount;
    int endSegment;
    int startSegment;

    segmentCount = g_ChocoboTrackData->spriteTable;
    startSegment = (g_ChocoboCameraBaseSegment + segmentCount) % segmentCount;
    endSegment = (g_ChocoboCameraTargetSegment + segmentCount) % segmentCount;
    if (startSegment > endSegment) {
        Mini_ChocoboStepAnimatedRecordRange(0, endSegment);
        Mini_ChocoboStepAnimatedRecordRange(startSegment, segmentCount);
    } else {
        Mini_ChocoboStepAnimatedRecordRange(startSegment, endSegment);
    }
}
/* For each record in the half-open index range with a nonzero animation reference, copies position/color/frame values into its indexed render record and runs the update helper. Advances the source frame by its step, wraps to zero for loop flag two or clamps at its limit, and clamps negative frames to zero. Signed references and resource indices are unchecked. */
// FUNCTION: FF7 0x0077cd69
void __cdecl Mini_ChocoboStepAnimatedRecordRange(int start, int end)
{
    ChocoboRacerEntry *renderRecordPtr;
    ChocoboTrackRecord *pTrackRecord;
    int padSpace[2]; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    int recordIndex;
    int racerIdx;
    int animRef;

    for (recordIndex = start; recordIndex < end; recordIndex++) {
        animRef = g_pChocoboCourseWaypoints[recordIndex].animRef;
        if (animRef != 0) {
            pTrackRecord = (ChocoboTrackRecord *)(g_ChocoboTrackData->scenerySlots + (animRef - 1 << 4));
            racerIdx = pTrackRecord->racerIdx;
            renderRecordPtr = &g_pChocoboRacerTable[racerIdx];
            renderRecordPtr->posX = pTrackRecord->posX;
            renderRecordPtr->posY = pTrackRecord->posY;
            renderRecordPtr->posZ = pTrackRecord->posZ;
            renderRecordPtr->angleX = pTrackRecord->texU;
            renderRecordPtr->yaw = pTrackRecord->yaw;
            renderRecordPtr->angleZ = pTrackRecord->texV;
            renderRecordPtr->position = pTrackRecord->position;
            Mini_ChocoboSyncDisplayEntryToObject(renderRecordPtr);
            pTrackRecord->position += pTrackRecord->step;
            if (pTrackRecord->position >= renderRecordPtr->animIndex) {
                if ((pTrackRecord->flags & 2) != 0) {
                    pTrackRecord->position = 0;
                } else {
                    pTrackRecord->position = *(short *)&renderRecordPtr->animIndex;
                }
            }
            if (pTrackRecord->position < 0) {
                pTrackRecord->position = 0;
            }
        }
    }
}
// Resets the model angles of the six racers after the bet screen: for each ChocoboRacer, the
// model table entries at its lane and tableIndex get angleX 0xC0, yaw 0 and angleZ 0x80 (the bytes
// the bet screen spun, not the colour bytes +0x06..+0x08 of ChocoboRacerEntry).
// FUNCTION: FF7 0x0077cea9
void __cdecl Mini_ChocoboResetRacerModelAngles(void)
{
    ChocoboRacer *pRacer;
    int slot;
    ChocoboRacerEntry *laneEntry;
    ChocoboRacerEntry *tableEntry;

    for (slot = 0; slot < 6; slot++) {
        pRacer = &g_ChocoboRacers[slot];
        laneEntry = &g_pChocoboRacerTable[pRacer->lane];
        tableEntry = &g_pChocoboRacerTable[pRacer->tableIndex];
        laneEntry->angleX = 0xC0;
        tableEntry->angleX = 0xC0;
        laneEntry->yaw = 0;
        tableEntry->yaw = 0;
        laneEntry->angleZ = 0x80;
        tableEntry->angleZ = 0x80;
    }
}
} /* extern "C" */
