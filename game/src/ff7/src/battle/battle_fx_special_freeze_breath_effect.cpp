// src/ff7/src/battle/battle_fx_special_freeze_breath_effect.cpp
/* Enemy Special Attack [95]: Freeze Breath (orig. SPECIAL/REITO, 冷凍) */
// Original: unknown (no retail __FILE__ path names this TU)
// Contents: Battle special effect 'Reito': a per-target timeline that sorts draw order, with
//   scaled, scattered and orbiting sprites, staged face-offset models, spinning emitters and a
//   moving model.

/* C++ TU (retail .cpp); extern "C" keeps C symbol linkage. */
#include "ff7/api/battle.h"
#include "ff7/battle_tasks.h"
#include "lib/api/graphics.h"
#include "ff7/api/menu.h"
#include "ff7/types/battle.h"
#include "ff7/types/battle_special.h"
#include "ff7/camera_script.h"
#include "lib/types/graphics.h"
#include <string.h>
#include <stdlib.h>
#include "lib/codegen.h"
extern "C" {

struct BattleFxFreezeBreathDrawPrim;
struct BattleFxFreezeBreathDrawRecord;
struct GfxPsxSpriteQuadState;
struct BattleFxModelDraw;
// clang-format off

// GLOBAL: FF7 0x0089fd58
unsigned int g_BattleSpecFreezeBreathResourceDefs[76] EXE_DATA = {0, (unsigned int)"GAN1.RSD", 0x00000000, 0x00000000, 0x00000000, 0, (unsigned int)"KO1.RSD", 0x00000000, 0x00000000, 0x00000000, 0, (unsigned int)"KO2.RSD", 0x00000000, 0x00000000, 0x00000000, 0, (unsigned int)"KO3.RSD", 0x00000000, 0x00000000, 0x00000000, 0, (unsigned int)"KO4.RSD", 0x00000000, 0x00000000, 0x00000000, 0, (unsigned int)"KO5.RSD", 0x00000000, 0x00000000, 0x00000000, 0, (unsigned int)"KO6.RSD", 0x00000000, 0x00000000, 0x00000000, 0, (unsigned int)"KO7.RSD", 0x00000000, 0x00000000, 0x00000000, 0, (unsigned int)"KO8.RSD", 0x00000000, 0x00000000, 0x00000000, 0, (unsigned int)"KEMU.RSD", 0x00000000, 0x00000000, 0x00000000, 0, (unsigned int)"BAKU1.TIM", (unsigned int)"BAKU1.SPT", 0x00000000, 0x00000000, 0, 0x00000000, (unsigned int)"JO_1.SPT", 0x00000000, 0x00000000, 0, (unsigned int)"HASSYA.TIM", (unsigned int)"HASSYA.SPT", 0x00000000, 0x00000000, 0, (unsigned int)"KO-2.TIM", 0x00000000, 0x00000000, 0x00000000, 0, (unsigned int)"KO-2.TIM", 0x00000000, 0x00000000, 0x00000000, 0x00000000};
// GLOBAL: FF7 0x0089fe88
int g_BattleSpecFreezeBreathWorkingTemplate = 336;
// GLOBAL: FF7 0x0089fe8c
int g_BattleSpecFreezeBreathTemplateField = (int)0xFE300000;
// GLOBAL: FF7 0x0089fe90
unsigned char g_rawData_0089fe90[1632] EXE_DATA;
// GLOBAL: FF7 0x008a04f0
int g_BattleSpecFreezeBreathInitialTemplate[409] EXE_DATA;
// GLOBAL: FF7 0x008a0b58
struct BattleSpecFreezeBreathSpriteReq g_BattleSpecFreezeBreathSpriteReq EXE_DATA;
// GLOBAL: FF7 0x008a0b68
int g_BattleSpecFreezeBreathRotAngles1 = (int)0xFC000000;
// GLOBAL: FF7 0x008a0b70
BattleSpecFreezeBreathScaleVector1 g_BattleSpecFreezeBreathScaleVector1 EXE_DATA;
// GLOBAL: FF7 0x008a0ba0
struct BattleSpecFreezeBreathScaleVector2 g_BattleSpecFreezeBreathScaleVector2 EXE_DATA;
unsigned char g_rawData_008a0bc4[4] = {0xa8, 0x00, 0x00, 0x00};
// GLOBAL: FF7 0x008a0bc8
unsigned char g_rawData_008a0bc8[8] EXE_DATA;
// The growing ice model's eight stage models.
// GLOBAL: FF7 0x008a0bd0
int g_BattleSpecFreezeBreathModelIndices[8] EXE_DATA;
// GLOBAL: FF7 0x008a0bf0
unsigned char g_BattleSpecFreezeBreathModelReq[8] EXE_DATA;
// GLOBAL: FF7 0x008a0bf8
unsigned char g_rawData_008a0bf8[8] EXE_DATA;
// GLOBAL: FF7 0x008a0c00
struct BattleSpecFreezeBreathScaleVector3 g_BattleSpecFreezeBreathScaleVector3 EXE_DATA;
unsigned char g_rawData_008a0c14[4] = {0x88, 0x00, 0x00, 0x00};
// GLOBAL: FF7 0x008a0c18
unsigned char g_rawData_008a0c18[8] EXE_DATA;
// GLOBAL: FF7 0x008a0c20
int g_BattleSpecFreezeBreathRotAngles2[2] EXE_DATA;
// GLOBAL: FF7 0x00b5e468
struct BattleSpecialHarrierLookMatrix g_BattleSpecFreezeBreathBasisMatrix = {0};
// Per-face flags: set while ordering a face, then once the face is released.
// GLOBAL: FF7 0x00b5e488
short g_BattleSpecFreezeBreathFaceActiveFlags[128] = {0};
// GLOBAL: FF7 0x00b5e588
BattleSpecFreezeBreathFaceIndex g_BattleSpecFreezeBreathFaceIndex = {0};
unsigned char g_bssPad_00b5e598[1020] = {0};
// GLOBAL: FF7 0x00b5e994
int g_BattleSpecFreezeBreathDrawListHead = 0;
// The faces in descending depth, the order in which they are released.
// GLOBAL: FF7 0x00b5e998
short g_BattleSpecFreezeBreathFaceOrder[128] = {0};
// GLOBAL: FF7 0x00b5ea98
struct GfxTableCursor *g_BattleSpecFreezeBreathLoadedResTable = 0;
unsigned char g_bssPad_00b5ea9c[4] = {0};
// GLOBAL: FF7 0x00b5eaa0
int g_BattleSpecFreezeBreathRotationVector = 0;
unsigned char g_bssPad_00b5eaa4[4] = {0};
unsigned char g_bssPad_00b5eaa8[8] = {0};
// clang-format on

#pragma intrinsic(memset)
#pragma intrinsic(memcpy)


/*
 * When the engine context exists and g_BattleSpecFreezeBreathLoadedResTable is empty, builds SPECIAL/REITO with a default-
 * duration record and creates resource type 15 using g_BattleSpecFreezeBreathResourceDefs.
 */
// FUNCTION: FF7 0x0052d8b0
void __cdecl BattleFx_SpecialLoadResFreezeBreath(void)
{
    GfxModelTableBank *curOwnerCtx;
    GfxResourceRequest currentRecord;
    int kind;
    char pathText[200];
    GfxResourceRequest *pRequest;
    int resourceDefsWord;

    if (g_pBattle3dScene != 0 && g_BattleSpecFreezeBreathLoadedResTable == 0) {
        kind = 0xF;
        resourceDefsWord = (int)&g_BattleSpecFreezeBreathResourceDefs;
        curOwnerCtx = (GfxModelTableBank *)(g_pBattle3dScene->modelTableBank);
        pRequest = &currentRecord;
        Gfx_InitResourceRequest(pRequest);
        pRequest->groupTag = 0;
        // STRING: FF7 0x008a0cd4
        pRequest->resourcePath = BattleFx_BuildResourcePath("SPECIAL/REITO", pathText);
        Gfx_LoadModelTableIfAbsent(kind, resourceDefsWord, pRequest, &g_BattleSpecFreezeBreathLoadedResTable, curOwnerCtx);
    }
}

/*
 * Restores the working ice mesh from g_BattleSpecFreezeBreathInitialTemplate, loads the resources, resets
 * the face release index and begins the effect.
 */
// FUNCTION: FF7 0x0052d940
void __cdecl BattleFx_SpecialEnterFreezeBreath(int targetMask, int actorIdx)
{
    *(FreezeBreathTemplate *)&g_BattleSpecFreezeBreathWorkingTemplate = *(FreezeBreathTemplate *)g_BattleSpecFreezeBreathInitialTemplate;
    BattleFx_SpecialLoadResFreezeBreath();
    g_BattleSpecFreezeBreathFaceIndex.faceIndex = 0;
    BattleFx_SpecialBeginFreezeBreath(targetMask, actorIdx);
}

/*
 * Creates mode-four BattleFx_SpecialSpawnFreezeBreathPerTarget actor-mask callbacks, dispatches (0x65, narrowed targetActor, 0), calls
 * BattleFx_SpecialFreezeBreathBuildDescendingOrder, sets the global color triple to (0, 0, 0x40), and starts a 0xC00 ramp with
 * duration argument ten.
 */
// FUNCTION: FF7 0x0052d978
void __cdecl BattleFx_SpecialBeginFreezeBreath(int targetMask, int actorIdx)
{
    Battle_CreateBitPatternCallbackTask(targetMask, actorIdx, 4, BattleFx_SpecialSpawnFreezeBreathPerTarget);
    Battle_PlaySfxPannedToActor(0x65, (short)actorIdx, 0);
    BattleFx_SpecialFreezeBreathBuildDescendingOrder();
    g_BattleFxTimelineState.channel1 = 0;
    g_BattleFxTimelineState.red = g_BattleFxTimelineState.channel1;
    g_BattleFxTimelineState.channel2 = 0x40;
    Battle_StartFixedPointRamp(0xC00, 10);
}

/*
 * Clears the face flags and offsets, then orders the mesh's 0x50 faces by descending depth (the
 * second short of each face's first vertex) into g_BattleSpecFreezeBreathFaceOrder.
 */
// FUNCTION: FF7 0x0052d9d1
void __cdecl BattleFx_SpecialFreezeBreathBuildDescendingOrder(void)
{
    int facePointer;
    short chosen;
    int meshAddress;
    short maxDepth;
    int table;
    short pass, faceIndex;

    for (pass = 0; pass < 80; pass++) {
        g_BattleSpecFreezeBreathFaceActiveFlags[pass] = 0;
        g_BattleSpecFreezeBreathFaceIndex.offsets[pass].z = 0;
        g_BattleSpecFreezeBreathFaceIndex.offsets[pass].y = 0;
        g_BattleSpecFreezeBreathFaceIndex.offsets[pass].x = 0;
    }
    meshAddress = (int)&g_BattleSpecFreezeBreathTemplateField;
    table = meshAddress + g_BattleSpecFreezeBreathWorkingTemplate;
    table += 4;
    for (pass = 0; pass < 80; pass++) {
        maxDepth = 0x8000;
        for (faceIndex = 0; faceIndex < 80; faceIndex++) {
            if (g_BattleSpecFreezeBreathFaceActiveFlags[faceIndex] == 0) {
                facePointer = meshAddress + *(short *)((char *)table + (faceIndex << 3) * 2);
                if (*(short *)((char *)facePointer + 2) > maxDepth) {
                    maxDepth = *(short *)((char *)facePointer + 2);
                    chosen = faceIndex;
                }
            }
        }
        g_BattleSpecFreezeBreathFaceOrder[pass] = chosen;
        g_BattleSpecFreezeBreathFaceActiveFlags[chosen] = 1;
    }
    for (pass = 0; pass < 80; pass++) {
        g_BattleSpecFreezeBreathFaceActiveFlags[pass] = 0;
    }
}

// Spawns a BattleFx_SpecialFreezeBreathTimelineTask slot for a source and target actor. The target's
// primary bone world position goes to the start position (startX, startY, startZ) and the source's
// target bone position to the end position. The source actor is stored in actor. The
// direction is the start-to-end difference divided by 8, which builds g_BattleSpecFreezeBreathBasisMatrix
// through Gte_BuildLookBasisFromDirection.
// FUNCTION: FF7 0x0052db2c
void __cdecl BattleFx_SpecialSpawnFreezeBreathPerTarget(int actor, int targetActor)
{
    BattleFxFreezeBreathTimeline *timelinePtr;
    short direction[3];

    timelinePtr = (BattleFxFreezeBreathTimeline *)BATTLE_NEW_TASK_SLOT(BattleFx_SpecialFreezeBreathTimelineTask);
    Battle_GetBoneWorldPos(targetActor, g_BattleActorRecords[targetActor].primaryBone, &timelinePtr->startX);
    Battle_GetBoneWorldPos(actor, g_BattleActorRecords[actor].targetBone, &timelinePtr->endX);
    timelinePtr->sourceActor = actor;
    direction[0] = (timelinePtr->endX - timelinePtr->startX) / 8;
    direction[1] = (timelinePtr->endY - timelinePtr->startY) / 8;
    direction[2] = (timelinePtr->endZ - timelinePtr->startZ) / 8;
    Gte_BuildLookBasisFromDirection(direction, (short *)&g_BattleSpecFreezeBreathBasisMatrix);
}

/*
 * Reito timeline: on frame 0 spawns the scaled sprite at the start, for 15 frames three moving
 * models a frame from the start towards the target, on frames 9 to 17 scattered sprites around the
 * target, at frame 13 the face-offset ice mesh and the spin models, at frame 65 the target's typed
 * record; at frame 70 it ramps the colour back and frees the slot.
 */
// FUNCTION: FF7 0x0052dc0c
void __cdecl BattleFx_SpecialFreezeBreathTimelineTask(void)
{
#pragma pack(push, 1)
    /* Locals by stack slot: see FRAME UNION in lib/codegen.h. */
    union {
        unsigned char storage[84];
        struct { unsigned char pad_to_8[0x8]; int depth; };
        struct { unsigned char pad_to_C[0xC]; SVECTOR offsetX; };
        struct { unsigned char pad_to_34[0x34]; BattleFxSpecialEnergyOrbSlot *spawnSlot; };
        struct { unsigned char pad_to_3C[0x3C]; short burstIndex; };
        struct { unsigned char pad_to_40[0x40]; short stepX; };
        struct { unsigned char pad_to_42[0x42]; short stepY; };
        struct { unsigned char pad_to_44[0x44]; short stepZ; };
        struct { unsigned char pad_to_48[0x48]; BattleFxOilTimelineSlot *timelineSlot; };
        struct { unsigned char pad_to_4C[0x4C]; SVECTOR orbitX; };
    } frame;
#pragma pack(pop)

    frame.timelineSlot = (BattleFxOilTimelineSlot *)BATTLE_CURRENT_TASK_SLOT;
    if (g_BattleIsPaused != 0) {
        return;
    }
    if (frame.timelineSlot->frameCounter == 0) {
        frame.offsetX.vx = 0;
        frame.offsetX.vy = 0;
        frame.offsetX.vz = 200;
        g_BattleSpecFreezeBreathBasisMatrix.transX = frame.timelineSlot->startX;
        g_BattleSpecFreezeBreathBasisMatrix.transY = frame.timelineSlot->startY;
        g_BattleSpecFreezeBreathBasisMatrix.transZ = frame.timelineSlot->startZ;
        SetRotMatrix(&g_BattleSpecFreezeBreathBasisMatrix);
        SetTransMatrix(&g_BattleSpecFreezeBreathBasisMatrix);
        RotTransPointToInt16(&frame.offsetX, (short *)((int)frame.timelineSlot + 4), &frame.depth);
        frame.spawnSlot = (BattleFxSpecialEnergyOrbSlot *)BATTLE_NEW_TASK_SLOT(BattleFx_SpecialFreezeBreathDrawScaledSpriteTask);
        frame.spawnSlot->posX = frame.timelineSlot->startX;
        frame.spawnSlot->posY = frame.timelineSlot->startY;
        frame.spawnSlot->posZ = frame.timelineSlot->startZ;
    }
    if (frame.timelineSlot->frameCounter < 15) {
        g_BattleSpecFreezeBreathBasisMatrix.transX = frame.timelineSlot->startX;
        g_BattleSpecFreezeBreathBasisMatrix.transY = frame.timelineSlot->startY;
        g_BattleSpecFreezeBreathBasisMatrix.transZ = frame.timelineSlot->startZ;
        SetRotMatrix(&g_BattleSpecFreezeBreathBasisMatrix);
        SetTransMatrix(&g_BattleSpecFreezeBreathBasisMatrix);
        frame.stepX = (frame.timelineSlot->endX - frame.timelineSlot->startX) / 8;
        frame.stepY = (frame.timelineSlot->endY - frame.timelineSlot->startY) / 8;
        frame.stepZ = (frame.timelineSlot->endZ - frame.timelineSlot->startZ) / 8;
        for (frame.burstIndex = 0; frame.burstIndex < 3; frame.burstIndex++) {
            frame.spawnSlot = (BattleFxSpecialEnergyOrbSlot *)BATTLE_NEW_TASK_SLOT(BattleFx_SpecialFreezeBreathMovingModelTask);
            frame.orbitX.vx = CosFixed((frame.timelineSlot->frameCounter << 9) + frame.burstIndex * 1365) * 0x50 >> 12;
            frame.orbitX.vy = SinFixed((frame.timelineSlot->frameCounter << 9) + frame.burstIndex * 1365) * 0x50 >> 12;
            frame.orbitX.vz = rand() % 100 - 50;
            RotTransPointToInt16(&frame.orbitX, (short *)((int)frame.spawnSlot + 4), &frame.depth);
            frame.spawnSlot->velocityX = frame.stepX;
            frame.spawnSlot->velocityY = frame.stepY;
            frame.spawnSlot->velocityZ = frame.stepZ;
        }
    }
    if (frame.timelineSlot->frameCounter > 8 && frame.timelineSlot->frameCounter < 18) {
        frame.spawnSlot = (BattleFxSpecialEnergyOrbSlot *)BATTLE_NEW_TASK_SLOT(BattleFx_SpecialFreezeBreathScatteredAnimatedSpriteTask);
        frame.spawnSlot->posX = frame.timelineSlot->endX + rand() % 800 + -400;
        frame.spawnSlot->posY = frame.timelineSlot->endY + rand() % 800 + -400;
        frame.spawnSlot->posZ = frame.timelineSlot->endZ + rand() % 800 + -400;
    }
    if (frame.timelineSlot->frameCounter == 13) {
        frame.spawnSlot = (BattleFxSpecialEnergyOrbSlot *)BATTLE_NEW_TASK_SLOT(BattleFx_SpecialFreezeBreathStagedFaceOffsetModelTask);
        frame.spawnSlot->posX = frame.timelineSlot->endX;
        frame.spawnSlot->posY = frame.timelineSlot->endY;
        frame.spawnSlot->posZ = frame.timelineSlot->endZ;
        frame.spawnSlot = (BattleFxSpecialEnergyOrbSlot *)BATTLE_NEW_TASK_SLOT(BattleFx_SpecialFreezeBreathSpinModelsEmitTask);
        frame.spawnSlot->posX = frame.timelineSlot->endX;
        frame.spawnSlot->posY = frame.timelineSlot->endY - 1400;
        frame.spawnSlot->posZ = frame.timelineSlot->endZ;
        Battle_PlaySfxPannedToActor(0x187, (short)frame.timelineSlot->actorIndex, 0);
    }
    if (frame.timelineSlot->frameCounter == 65) {
        Battle_PostActorHitOrHurtMessage(frame.timelineSlot->actorIndex);
    }
    (frame.timelineSlot->frameCounter)++;
    if (frame.timelineSlot->frameCounter == 70) {
        Battle_StartFixedPointRamp(0, 10);
        frame.timelineSlot->ownerSlot = BATTLE_TASK_FREE;
    }
}

/*
 * Draws the sprite of g_BattleSpecFreezeBreathSpriteReq at the slot, scaled by
 * g_BattleSpecFreezeBreathScaleVector1.scale, and frees the slot at frame 20.
 */
// FUNCTION: FF7 0x0052e026
void __cdecl BattleFx_SpecialFreezeBreathDrawScaledSpriteTask(void)
{
#pragma pack(push, 1)
    /* Locals by stack slot: see FRAME UNION in lib/codegen.h. */
    union {
        unsigned char storage[36];
        PsxMatrix matrix;
        struct { unsigned char pad_to_20[0x20]; BattleFxCosmoMemoryExpandingModel *sprite; };
    } frame;
#pragma pack(pop)

    frame.sprite = (BattleFxCosmoMemoryExpandingModel *)BATTLE_CURRENT_TASK_SLOT;
    (g_BattleSpecFreezeBreathSpriteReq.spriteResource) = Gfx_ModelTableGetLoadedRecord(12, g_BattleSpecFreezeBreathLoadedResTable);
    g_BattleSpecFreezeBreathSpriteReq.resourceHandle = Gfx_ModelTableGetSpriteObject(12, g_BattleSpecFreezeBreathLoadedResTable);
    RotMatrix((SVECTOR *)&g_BattleSpecFreezeBreathRotAngles1, &frame.matrix);
    ConcatMatrixPreservingTranslation(&g_BattleSpecFreezeBreathBasisMatrix, &frame.matrix, &frame.matrix);
    ScaleMatrix(&frame.matrix, &g_BattleSpecFreezeBreathScaleVector1.scale);
    frame.matrix.t[0] = frame.sprite->posX;
    frame.matrix.t[1] = frame.sprite->posY;
    frame.matrix.t[2] = frame.sprite->posZ;
    MultiplyMatrix(&g_BattleCameraTransform, &frame.matrix, &frame.matrix);
    SetRotMatrix(&frame.matrix);
    SetTransMatrix(&frame.matrix);
    g_BattleSpecFreezeBreathSpriteReq.frame = frame.sprite->frame % *(int *)((char *)*(int *)(g_BattleSpecFreezeBreathSpriteReq.spriteResource) + 4);
    g_BattleSpecFreezeBreathDrawListHead = BattleFx_SubmitSpriteDraw(&g_BattleSpecFreezeBreathSpriteReq, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleSpecFreezeBreathDrawListHead);
    if (g_BattleIsPaused == 0) {
        (frame.sprite->frame)++;
        if (frame.sprite->frame == 20) {
            frame.sprite->ownerSlot = BATTLE_TASK_FREE;
        }
    }
}

/*
 * Per-frame tick for the effect record at (g_BattleActiveTaskSlotIdx << 5) +
 * &g_BattleHitLivewireEmitterRecords using animation entry 0xA of resource
 * g_BattleSpecFreezeBreathLoadedResTable in g_BattleSpecFreezeBreathScaleVector1.scatterSprite, billboarded at
 * scale 0x1000, with the frame counter copied into the sprite's frame and
 * the draw chained into g_BattleSpecFreezeBreathDrawListHead. When unpaused with a nonnull sprite it
 * advances the counter and frees the slot when it equals the animation's frame count.
 */
// FUNCTION: FF7 0x0052e160
void __cdecl BattleFx_SpecialFreezeBreathScatteredAnimatedSpriteTask(void)
{
    BattleTaskSlot *task;

    task = BATTLE_CURRENT_TASK_SLOT;
    g_BattleSpecFreezeBreathScaleVector1.scatterSprite.spriteGroup = (BattleFxSpriteGroup *)Gfx_ModelTableGetLoadedRecord(10, g_BattleSpecFreezeBreathLoadedResTable);
    g_BattleSpecFreezeBreathScaleVector1.scatterSprite.drawObj = Gfx_ModelTableGetSpriteObject(10, g_BattleSpecFreezeBreathLoadedResTable);
    BattleFx_InstallBillboardMatrix((void *)((int)task + 4), 0x1000 /* 1.0 */, 0);
    g_BattleSpecFreezeBreathScaleVector1.scatterSprite.frame = task->frameCounter;
    g_BattleSpecFreezeBreathDrawListHead = BattleFx_SubmitSpriteDraw(&g_BattleSpecFreezeBreathScaleVector1.scatterSprite, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleSpecFreezeBreathDrawListHead);
    if (g_BattleIsPaused == 0 && g_BattleSpecFreezeBreathScaleVector1.scatterSprite.spriteGroup != 0) {
        (task->frameCounter)++;
        if (task->frameCounter == g_BattleSpecFreezeBreathScaleVector1.scatterSprite.spriteGroup->header->frameCount) {
            task->ownerSlot = BATTLE_TASK_FREE;
        }
    }
}

/*
 * Draws the growing ice model through its eight stages for 30 frames, then the ice mesh face by
 * face with each face's offset; past frame 30 it releases four more faces a frame and moves every
 * released face by 0x14 in Y.
 */
// FUNCTION: FF7 0x0052e231
void __cdecl BattleFx_SpecialFreezeBreathStagedFaceOffsetModelTask(void)
{
#pragma pack(push, 1)
    /* Locals by stack slot: see FRAME UNION in lib/codegen.h. */
    union {
        unsigned char storage[88];
        int modelIndex;
        struct { unsigned char pad_to_4[0x4]; PsxMatrix meshPosition; };
        struct { unsigned char pad_to_24[0x24]; int matrix; };
        struct { unsigned char pad_to_36[0x36]; int slotField04; };
        struct { unsigned char pad_to_3A[0x3A]; int slotField06; };
        struct { unsigned char pad_to_3E[0x3E]; int slotField08; };
        struct { unsigned char pad_to_48[0x48]; short faceLoop; };
        struct { unsigned char pad_to_4C[0x4C]; int templateBase; };
        struct { unsigned char pad_to_50[0x50]; BattleFxOilTargetModelSlot *slot; };
        struct { unsigned char pad_to_54[0x54]; int templateAddr; };
    } frame;
#pragma pack(pop)

    frame.slot = (BattleFxOilTargetModelSlot *)BATTLE_CURRENT_TASK_SLOT;
    RotMatrix((SVECTOR *)&g_BattleSpecFreezeBreathRotationVector, &frame.matrix);
    ScaleMatrix(&frame.matrix, (int *)&g_BattleSpecFreezeBreathScaleVector2);
    frame.slotField04 = frame.slot->posX;
    frame.slotField06 = frame.slot->posY;
    frame.slotField08 = frame.slot->posZ;
    MultiplyMatrix(&g_BattleCameraTransform, &frame.matrix, &frame.matrix);
    SetDrawColorRGB(0, 0, 0);
    if (frame.slot->frameCounter < 30) {
        SetRotMatrix(&frame.matrix);
        SetTransMatrix(&frame.matrix);
        if (frame.slot->frameCounter < 16) {
            frame.modelIndex = frame.slot->frameCounter >> 1;
        } else {
            frame.modelIndex = 7;
        }
        g_BattleSpecFreezeBreathScaleVector2.modelResource = Gfx_ModelTableGetRenderObject(g_BattleSpecFreezeBreathModelIndices[frame.modelIndex], g_BattleSpecFreezeBreathLoadedResTable);
        g_BattleSpecFreezeBreathDrawListHead = BattleFx_SubmitModelDraw((BattleFxModelDraw *)&g_BattleSpecFreezeBreathScaleVector2.modelResource, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleSpecFreezeBreathDrawListHead);
    } else {
        RotMatrix((SVECTOR *)&g_BattleSpecFreezeBreathRotationVector, &frame.meshPosition);
        g_BattleSpecFreezeBreathScaleVector2.meshTemplate = (int)&g_BattleSpecFreezeBreathWorkingTemplate;
        Gfx_SetPsxPrimQuadState(9, 4, (GfxPsxSpriteQuadState *)(Gfx_ModelTableGetSpriteObject(13, g_BattleSpecFreezeBreathLoadedResTable)));
        Gfx_SetPsxPrimQuadState(9, 1, (GfxPsxSpriteQuadState *)(Gfx_ModelTableGetSpriteObject(14, g_BattleSpecFreezeBreathLoadedResTable)));
        g_BattleSpecFreezeBreathDrawListHead = BattleFx_SpecialFreezeBreathDrawPerFaceOffsetMesh((BattleFxFreezeBreathDrawRecord *)&g_BattleSpecFreezeBreathScaleVector2.meshTemplate, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, (BattleFxFreezeBreathDrawPrim *)g_BattleSpecFreezeBreathDrawListHead, (Vec3sPacked *)g_BattleSpecFreezeBreathFaceIndex.offsets, &frame.matrix, (struct BattleFxShardTransformBatch *)&frame.meshPosition);
    }
    if (g_BattleIsPaused != 0) {
        return;
    }
    if (frame.slot->frameCounter >= 30) {
        if (g_BattleSpecFreezeBreathFaceIndex.faceIndex != 80) {
            for (frame.faceLoop = 0; frame.faceLoop < 4; frame.faceLoop++, g_BattleSpecFreezeBreathFaceIndex.faceIndex++) {
                g_BattleSpecFreezeBreathFaceActiveFlags[g_BattleSpecFreezeBreathFaceOrder[g_BattleSpecFreezeBreathFaceIndex.faceIndex]] = 1;
            }
        }
        frame.templateAddr = (int)&g_BattleSpecFreezeBreathTemplateField;
        frame.templateBase = frame.templateAddr + g_BattleSpecFreezeBreathWorkingTemplate;
        frame.templateBase += 4;
        for (frame.faceLoop = 0; frame.faceLoop < 80; frame.faceLoop++) {
            if (g_BattleSpecFreezeBreathFaceActiveFlags[frame.faceLoop] == 1) {
                g_BattleSpecFreezeBreathFaceIndex.offsets[frame.faceLoop].y += 20;
                if (*(short *)((char *)frame.templateBase + (frame.faceLoop << 3) * 2 + 6) != 0) {
                    *(short *)((char *)frame.templateBase + (frame.faceLoop << 3) * 2 + 6) -= 16;
                }
            }
        }
    }
    (frame.slot->frameCounter)++;
    if (frame.slot->frameCounter == 60) {
        frame.slot->ownerSlot = BATTLE_TASK_FREE;
    }
}

/*
 * Draws the ice mesh of drawRecord face by face, each face moved by its entry of offsetCursor, as
 * flat or textured triangles shaded by the draw record's brightness.
 */
// FUNCTION: FF7 0x0052e502
int __cdecl BattleFx_SpecialFreezeBreathDrawPerFaceOffsetMesh(BattleFxFreezeBreathDrawRecord *drawRecord, int unused, int unused3, BattleFxFreezeBreathDrawPrim *unused4, Vec3sPacked *offsetCursor, void *matrix, struct BattleFxShardTransformBatch *position)
{
    Vec3sPacked *startVertex;
    Vec3sPacked *vertBPointer;
    int modelPtr;
    int faceTotal;
    BattleFxFreezeBreathDrawPrim *prim;
    int curCapFlagsItems[2];
    BattleFxPsxTexturedQuad *curPointer;
    int faceIdx;
    int x; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    int scratchMtx;
    int numElements;
    int a; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    unsigned short primFlagBits;
    Vec3sPacked *localVertexC;
    int d; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    short brightness;
    BattleFxFaceOffsets *pOffsetBlock;
    BattleFxFreezeBreathDrawPrim *drawState;

    pOffsetBlock = (BattleFxFaceOffsets *)Gfx_GetPsxScratchpadPtr(0xC0);
    scratchMtx = (int)pOffsetBlock + 0x28;
    modelPtr = drawRecord->modelData + 4;
    curPointer = (BattleFxPsxTexturedQuad *)(modelPtr + *(int *)drawRecord->modelData);
    drawState = (BattleFxFreezeBreathDrawPrim *)Gfx_GetPsxPacketScratchPtr();
    faceTotal = curPointer->flags;
    curPointer = (BattleFxPsxTexturedQuad *)((char *)curPointer + 2);
    primFlagBits = curPointer->flags & 0x19F | drawRecord->textureFlags;
    curPointer = (BattleFxPsxTexturedQuad *)((char *)curPointer + 2);
    startVertex = (Vec3sPacked *)(modelPtr + curPointer->flags);
    vertBPointer = (Vec3sPacked *)(modelPtr + curPointer->vertex1);
    localVertexC = (Vec3sPacked *)(modelPtr + curPointer->vertex2);
    for (faceIdx = 0; faceIdx < faceTotal; faceIdx++) {
        pOffsetBlock->centroidX = (startVertex->vx + vertBPointer->vx + localVertexC->vx) / 3;
        pOffsetBlock->centroidY = (startVertex->vy + vertBPointer->vy + localVertexC->vy) / 3;
        pOffsetBlock->centroidZ = (startVertex->vz + vertBPointer->vz + localVertexC->vz) / 3;
        pOffsetBlock->vertex0X = startVertex->vx - pOffsetBlock->centroidX;
        pOffsetBlock->vertex0Y = startVertex->vy - pOffsetBlock->centroidY;
        pOffsetBlock->vertex0Z = startVertex->vz - pOffsetBlock->centroidZ;
        pOffsetBlock->vertex1X = vertBPointer->vx - pOffsetBlock->centroidX;
        pOffsetBlock->vertex1Y = vertBPointer->vy - pOffsetBlock->centroidY;
        pOffsetBlock->vertex1Z = vertBPointer->vz - pOffsetBlock->centroidZ;
        pOffsetBlock->vertex2X = localVertexC->vx - pOffsetBlock->centroidX;
        pOffsetBlock->vertex2Y = localVertexC->vy - pOffsetBlock->centroidY;
        pOffsetBlock->vertex2Z = localVertexC->vz - pOffsetBlock->centroidZ;
        position->posX = pOffsetBlock->centroidX + offsetCursor->vx;
        position->posY = pOffsetBlock->centroidY + offsetCursor->vy;
        position->posZ = pOffsetBlock->centroidZ + offsetCursor->vz;
        offsetCursor = (Vec3sPacked *)((char *)offsetCursor + 8);
        MultiplyMatrix(matrix, position, (void *)scratchMtx);
        SetRotMatrix((void *)scratchMtx);
        SetTransMatrix((void *)scratchMtx);
        RefreshGlobalTransformState();
        StoreDeferredDrawArgs(pOffsetBlock, (char *)pOffsetBlock + 8, (char *)pOffsetBlock + 0x10);
        ApplyDeferredDrawArgs();
        startVertex = (Vec3sPacked *)(modelPtr + curPointer->offsetC);
        vertBPointer = (Vec3sPacked *)(modelPtr + curPointer->offsetD);
        localVertexC = (Vec3sPacked *)(modelPtr + curPointer[1].flags);
        Gfx_PsxStoreClearFlag(curCapFlagsItems);
        if ((curCapFlagsItems[0] & 0x60000) == 0) {
            drawState->tag = 0x7000000;
            Gfx_ReadTransformOrderingDepth2(&numElements);
            drawState->colorWord = curPointer->colorWord;
            drawState->uvWord0 = curPointer->uvWord0;
            drawState->uvWord1 = curPointer->uvWord1;
            drawState->flagBits = primFlagBits;
            if ((drawRecord->drawFlags & 0x80) != 0) {
                brightness = curPointer->vertex3 & 0xFF;
                *(int *)((char *)drawState + 4) = brightness << 0x10 | 0x24000000 | brightness << 8 | brightness;
            } else {
                brightness = drawRecord->shade;
                *(int *)((char *)drawState + 4) = brightness << 0x10 | 0x24000000 | brightness << 8 | brightness;
            }
            drawState->polyCommand |= (char)((drawRecord->drawFlags & 8) != 0 ? 2 : 0);
            Gfx_DrawPsxPrimitive(drawState);
        }
        curPointer = (BattleFxPsxTexturedQuad *)((char *)curPointer + 0x10);
    }
    curPointer = (BattleFxPsxTexturedQuad *)((char *)curPointer + 4);
    faceTotal = curPointer->flags;
    curPointer = (BattleFxPsxTexturedQuad *)((char *)curPointer + 4);
    prim = (BattleFxFreezeBreathDrawPrim *)drawState;
    startVertex = (Vec3sPacked *)(modelPtr + curPointer->flags);
    vertBPointer = (Vec3sPacked *)(modelPtr + curPointer->vertex1);
    localVertexC = (Vec3sPacked *)(modelPtr + curPointer->vertex2);
    for (faceIdx = 0; faceIdx < faceTotal; faceIdx++) {
        pOffsetBlock->centroidX = (startVertex->vx + vertBPointer->vx + localVertexC->vx) / 3;
        pOffsetBlock->centroidY = (startVertex->vy + vertBPointer->vy + localVertexC->vy) / 3;
        pOffsetBlock->centroidZ = (startVertex->vz + vertBPointer->vz + localVertexC->vz) / 3;
        pOffsetBlock->vertex0X = startVertex->vx - pOffsetBlock->centroidX;
        pOffsetBlock->vertex0Y = startVertex->vy - pOffsetBlock->centroidY;
        pOffsetBlock->vertex0Z = startVertex->vz - pOffsetBlock->centroidZ;
        pOffsetBlock->vertex1X = vertBPointer->vx - pOffsetBlock->centroidX;
        pOffsetBlock->vertex1Y = vertBPointer->vy - pOffsetBlock->centroidY;
        pOffsetBlock->vertex1Z = vertBPointer->vz - pOffsetBlock->centroidZ;
        pOffsetBlock->vertex2X = localVertexC->vx - pOffsetBlock->centroidX;
        pOffsetBlock->vertex2Y = localVertexC->vy - pOffsetBlock->centroidY;
        pOffsetBlock->vertex2Z = localVertexC->vz - pOffsetBlock->centroidZ;
        position->posX = pOffsetBlock->centroidX + offsetCursor->vx;
        position->posY = pOffsetBlock->centroidY + offsetCursor->vy;
        position->posZ = pOffsetBlock->centroidZ + offsetCursor->vz;
        offsetCursor = (Vec3sPacked *)((char *)offsetCursor + 8);
        MultiplyMatrix(matrix, position, (void *)scratchMtx);
        SetRotMatrix((void *)scratchMtx);
        SetTransMatrix((void *)scratchMtx);
        RefreshGlobalTransformState();
        StoreDeferredDrawArgs(pOffsetBlock, (char *)pOffsetBlock + 8, (char *)pOffsetBlock + 0x10);
        ApplyDeferredDrawArgs();
        startVertex = (Vec3sPacked *)(modelPtr + curPointer[1].flags);
        vertBPointer = (Vec3sPacked *)(modelPtr + curPointer[1].vertex1);
        localVertexC = (Vec3sPacked *)(modelPtr + curPointer[1].vertex2);
        Gfx_PsxStoreClearFlag(curCapFlagsItems);
        if ((curCapFlagsItems[0] & 0x60000) == 0) {
            prim->tag = 0x6000000;
            Gfx_ReadTransformOrderingDepth2(&numElements);
            Gfx_ShadePsxTriVertexColors((CVECTOR *)((char *)curPointer + 8), (CVECTOR *)((char *)curPointer + 0xC), (CVECTOR *)((char *)curPointer + 0x10), drawRecord->shade, (CVECTOR *)((int)prim + 4), (CVECTOR *)((int)prim + 0xC), (CVECTOR *)((int)prim + 0x14));
            prim->polyCommand = ((drawRecord->drawFlags & 8) != 0 ? 2 : 0) + 0x30;
            Gfx_DrawPsxPrimitive(prim);
        }
        curPointer++;
    }
    return (int)prim;
}

/*
 * Draws the spin model twice, turning both ways and pulsing in width with the frame counter.
 */
// FUNCTION: FF7 0x0052ebe8
void __cdecl BattleFx_SpecialFreezeBreathSpinModelsEmitTask(void)
{
#pragma pack(push, 1)
    /* Locals by stack slot: see FRAME UNION in lib/codegen.h. */
    union {
        unsigned char storage[120];
        SVECTOR rotX;
        struct { unsigned char pad_to_8[0x8]; PsxMatrix matrix; };
        struct { unsigned char pad_to_28[0x28]; BattleFreezeBreathSpinModel *spinModel; };
        struct { unsigned char pad_to_2C[0x2C]; short spawnIndex; };
        struct { unsigned char pad_to_3C[0x3C]; BattleFxOilTargetModelSlot *emitSlot; };
        struct { unsigned char pad_to_68[0x68]; VECTOR scaleX; };
    } frame;
#pragma pack(pop)

    frame.emitSlot = (BattleFxOilTargetModelSlot *)BATTLE_CURRENT_TASK_SLOT;
    (*(int *)&g_BattleSpecFreezeBreathModelReq) = Gfx_ModelTableGetRenderObject(9, g_BattleSpecFreezeBreathLoadedResTable);
    frame.rotX.vz = 0;
    frame.rotX.vx = frame.rotX.vz;
    frame.rotX.vy = frame.emitSlot->frameCounter << 8;
    RotMatrix(&frame.rotX, &frame.matrix);
    frame.scaleX.vy = 0x3000 /* 3.0 */;
    frame.scaleX.vz = (SinFixed(frame.emitSlot->frameCounter << 7) << 14) + 0x2000 >> 12;
    frame.scaleX.vx = frame.scaleX.vz;
    ScaleMatrix(&frame.matrix, &frame.scaleX);
    frame.matrix.t[0] = frame.emitSlot->posX;
    frame.matrix.t[1] = frame.emitSlot->posY;
    frame.matrix.t[2] = frame.emitSlot->posZ;
    MultiplyMatrix(&g_BattleCameraTransform, &frame.matrix, &frame.matrix);
    SetRotMatrix(&frame.matrix);
    SetTransMatrix(&frame.matrix);
    g_BattleSpecFreezeBreathDrawListHead = BattleFx_SubmitModelDraw((BattleFxModelDraw *)&g_BattleSpecFreezeBreathModelReq, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleSpecFreezeBreathDrawListHead);
    frame.rotX.vz = 0;
    frame.rotX.vx = frame.rotX.vz;
    frame.rotX.vy = -frame.emitSlot->frameCounter << 8;
    RotMatrix(&frame.rotX, &frame.matrix);
    frame.scaleX.vz = SinFixed(frame.emitSlot->frameCounter << 7) * 0x3000 + 0x2000 >> 12;
    frame.scaleX.vx = frame.scaleX.vz;
    ScaleMatrix(&frame.matrix, &frame.scaleX);
    frame.matrix.t[0] = frame.emitSlot->posX;
    frame.matrix.t[1] = frame.emitSlot->posY;
    frame.matrix.t[2] = frame.emitSlot->posZ;
    MultiplyMatrix(&g_BattleCameraTransform, &frame.matrix, &frame.matrix);
    SetRotMatrix(&frame.matrix);
    SetTransMatrix(&frame.matrix);
    g_BattleSpecFreezeBreathDrawListHead = BattleFx_SubmitModelDraw((BattleFxModelDraw *)&g_BattleSpecFreezeBreathModelReq, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleSpecFreezeBreathDrawListHead);
    if (g_BattleIsPaused != 0) {
        return;
    }
    frame.emitSlot->posY += 190;
    for (frame.spawnIndex = 0; frame.spawnIndex < 3; frame.spawnIndex++) {
        frame.spinModel = (BattleFreezeBreathSpinModel *)BATTLE_NEW_TASK_SLOT(BattleFx_SpecialFreezeBreathOrbitingSpriteTask);
        frame.spinModel->posX = frame.emitSlot->posX;
        frame.spinModel->posZ = frame.emitSlot->posZ;
        frame.spinModel->posY = frame.emitSlot->posY;
        frame.spinModel->phase = (rand() % 4096);
        frame.spinModel->radius = SinFixed(frame.emitSlot->frameCounter << 7) * 800 + 400 >> 12;
    }
    (frame.emitSlot->frameCounter)++;
    if (frame.emitSlot->frameCounter == 15) {
        frame.emitSlot->ownerSlot = BATTLE_TASK_FREE;
    }
}

/*
 * Draws an animated sprite orbiting the slot's centre; when unpaused it turns by 0x100 a frame and
 * frees the slot at the sprite's last frame.
 */
// FUNCTION: FF7 0x0052eec2
void __cdecl BattleFx_SpecialFreezeBreathOrbitingSpriteTask(void)
{
#pragma pack(push, 1)
    /* Locals by stack slot: see FRAME UNION in lib/codegen.h. */
    union {
        unsigned char storage[12];
        SVECTOR posX;
        struct { unsigned char pad_to_8[0x8]; BattleFxFreezeBreathOrbitSprite *orbitSprite; };
    } frame;
#pragma pack(pop)

    frame.orbitSprite = (BattleFxFreezeBreathOrbitSprite *)BATTLE_CURRENT_TASK_SLOT;
    g_BattleSpecFreezeBreathScaleVector1.orbitSprite.spriteGroup = (BattleFxSpriteGroup *)Gfx_ModelTableGetLoadedRecord(11, g_BattleSpecFreezeBreathLoadedResTable);
    g_BattleSpecFreezeBreathScaleVector1.orbitSprite.drawObj = Battle3d_GetSceneRenderObject(1, g_pBattle3dScene);
    frame.posX.vx = frame.orbitSprite->centerX + (CosFixed(frame.orbitSprite->angle) * frame.orbitSprite->radius >> 12);
    frame.posX.vz = frame.orbitSprite->centerZ + (SinFixed(frame.orbitSprite->angle) * frame.orbitSprite->radius >> 12);
    frame.posX.vy = frame.orbitSprite->posY;
    BattleFx_InstallBillboardMatrix(&frame.posX, 0x2000 /* 2.0 */, 0);
    g_BattleSpecFreezeBreathScaleVector1.orbitSprite.frame = frame.orbitSprite->step;
    g_BattleSpecFreezeBreathDrawListHead = BattleFx_SubmitSpriteDraw(&g_BattleSpecFreezeBreathScaleVector1.orbitSprite, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleSpecFreezeBreathDrawListHead);
    if (g_BattleIsPaused == 0) {
        frame.orbitSprite->posY -= 50;
        frame.orbitSprite->angle += 0x100 /* 22.5 deg */;
        if (g_BattleSpecFreezeBreathScaleVector1.orbitSprite.spriteGroup != 0) {
            (frame.orbitSprite->step)++;
            if (frame.orbitSprite->step == g_BattleSpecFreezeBreathScaleVector1.orbitSprite.spriteGroup->header->frameCount) {
                frame.orbitSprite->ownerSlot = BATTLE_TASK_FREE;
            }
        }
    }
}

/*
 * Draws the moving model at the slot and moves it by its velocity; the slot is freed at frame 7.
 */
// FUNCTION: FF7 0x0052f017
void __cdecl BattleFx_SpecialFreezeBreathMovingModelTask(void)
{
#pragma pack(push, 1)
    /* Locals by stack slot: see FRAME UNION in lib/codegen.h. */
    union {
        unsigned char storage[84];
        PsxMatrix matrix;
        struct { unsigned char pad_to_30[0x30]; BattleFxHellBomberRocketSlot *movingSlot; };
    } frame;
#pragma pack(pop)

    frame.movingSlot = (BattleFxHellBomberRocketSlot *)BATTLE_CURRENT_TASK_SLOT;
    g_BattleSpecFreezeBreathScaleVector3.modelHandle = Gfx_ModelTableGetRenderObject(0, g_BattleSpecFreezeBreathLoadedResTable);
    RotMatrixXYZ(g_BattleSpecFreezeBreathRotAngles2, &frame.matrix);
    ConcatMatrixPreservingTranslation(&g_BattleSpecFreezeBreathBasisMatrix, &frame.matrix, &frame.matrix);
    ScaleMatrix(&frame.matrix, (int *)&g_BattleSpecFreezeBreathScaleVector3);
    frame.matrix.t[0] = frame.movingSlot->posX;
    frame.matrix.t[1] = frame.movingSlot->posY;
    frame.matrix.t[2] = frame.movingSlot->posZ;
    MultiplyMatrix(&g_BattleCameraTransform, &frame.matrix, &frame.matrix);
    SetRotMatrix(&frame.matrix);
    SetTransMatrix(&frame.matrix);
    SetDrawColorRGB(0, 0, 0);
    g_BattleSpecFreezeBreathDrawListHead = BattleFx_SubmitModelDraw((BattleFxModelDraw *)&g_BattleSpecFreezeBreathScaleVector3.modelHandle, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleSpecFreezeBreathDrawListHead);
    if (g_BattleIsPaused != 0) {
        return;
    }
    frame.movingSlot->posX += frame.movingSlot->velocityX;
    frame.movingSlot->posY += frame.movingSlot->velocityY;
    frame.movingSlot->posZ += frame.movingSlot->velocityZ;
    (frame.movingSlot->frameCounter)++;
    if (frame.movingSlot->frameCounter == 7) {
        frame.movingSlot->ownerSlot = BATTLE_TASK_FREE;
    }
}
} /* extern "C" */
