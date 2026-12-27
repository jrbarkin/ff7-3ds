// src/ff7/src/battle/battle_fx_special_bad_mouth.cpp
/* Enemy Special Effect [idx 10]: BadMouth (JP: nonosi / 罵り (Insult/Curse), asset: "SPECIAL/NONOSI") — Bad mouth (0x2bc, Gremlin), Gimme (0x38a, Magic Pot) */
// Original: unknown (no retail __FILE__ path names this TU)
// Contents: Battle special effect for the Nonosi attack: it loads resources, initialises bouncing
//   fragment motion and spawns a per-target timeline that drives two animated sprite tasks, growing
//   and spinning models, and a fragmented model whose bouncing fragments are stepped each frame.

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

struct BattleFxBadMouthDrawPrim;
struct BattleFxModelDraw;
// clang-format off
// GLOBAL: FF7 0x008a5338
unsigned char g_BattleSpecialBadMouthDataBlob[2822] EXE_DATA;
// clang-format on
// GLOBAL: FF7 0x008a5e40
unsigned int g_BattleSpecialBadMouthResourceDefs[40] EXE_DATA = {0, (unsigned int)"MOZI1.RSD", 0x00000000, 0x00000000, 0x00000000, 0, (unsigned int)"MOZI2.RSD", 0x00000000, 0x00000000, 0x00000000, 0, (unsigned int)"MOZI3.RSD", 0x00000000, 0x00000000, 0x00000000, 0, (unsigned int)"MOZI4.RSD", 0x00000000, 0x00000000, 0x00000000, 0, (unsigned int)"MOZI5.RSD", 0x00000000, 0x00000000, 0x00000000, 0, (unsigned int)"WA.RSD", 0x00000000, 0x00000000, 0x00000000, 0, (unsigned int)"HASSYA1.TIM", (unsigned int)"HASSYA1.SPT", 0x00000000, 0x00000000, 0, 0x00000000, (unsigned int)"JO_C04.SPT", 0x00000000, 0x00000000};
// clang-format off
// GLOBAL: FF7 0x008a5ee0
struct BattleSpecialBadMouthColor1 g_BattleSpecialBadMouthColor1 EXE_DATA;
// GLOBAL: FF7 0x008a5ef0
struct BattleSpecialFallingRocksColor2 g_BattleSpecialBadMouthColor2 EXE_DATA;
// GLOBAL: FF7 0x008a5f00
struct BattleSpecialBadMouthModelReq1 g_BattleSpecialBadMouthModelReq1 EXE_DATA;
// GLOBAL: FF7 0x008a5f10
BattleFxFragmentedModelHeader g_BattleSpecialBadMouthModelReq2 EXE_DATA = {(int)&g_BattleSpecialBadMouthDataBlob, 0, {0, 0}, 0, 0};
// clang-format on
// GLOBAL: FF7 0x008a5f20
int g_BattleSpecialBadMouthScale[3] EXE_DATA;
// GLOBAL: FF7 0x008a5f30
unsigned char g_BattleSpecialBadMouthVector[8] EXE_DATA;
// GLOBAL: FF7 0x008a5f38
unsigned char g_rawData_008a5f38[8] EXE_DATA;
// GLOBAL: FF7 0x008a5f40
int g_BattleSpecialBadMouthModelIndices[5] EXE_DATA;
// clang-format on
#pragma intrinsic(memset)
#pragma intrinsic(memcpy)


// clang-format off
// GLOBAL: FF7 0x00b6e0b8
struct BattleFxBadMouthFragmentVelocity g_BattleSpecialBadMouthFragmentState1 = {0};
unsigned char g_bssPad_00b6e0c0[1016] = {0};
// GLOBAL: FF7 0x00b6e4b8
struct BattleFxBadMouthFragmentOffset g_BattleSpecialBadMouthFragmentState2 = {0};
unsigned char g_bssPad_00b6e4c0[1020] = {0};
// GLOBAL: FF7 0x00b6e8bc
int g_BattleSpecialBadMouthDrawListHead = 0;
// GLOBAL: FF7 0x00b6e8c0
struct GfxTableCursor *g_BattleSpecialBadMouthLoadedResTable = 0;
// GLOBAL: FF7 0x00b6e8c4
short g_BattleSpecialBadMouthFragmentSpawnedFlag = 0;
// GLOBAL: FF7 0x00b6e8c8
int g_BattleSpecialBadMouthGrowRotation = 0;
unsigned char g_bssPad_00b6e8cc[4] = {0};
// GLOBAL: FF7 0x00b6e8d0
int g_BattleSpecialBadMouthFragmentRotation = 0;
unsigned char g_bssPad_00b6e8d4[4] = {0};
// clang-format on

/*
 * Loads resources for the Nonosi special effect when not already loaded.
 */
// FUNCTION: FF7 0x00549d50
void __cdecl BattleFx_SpecialLoadResBadMouth(void)
{
    GfxModelTableBank *newSceneField;
    GfxResourceRequest requestSlot;
    int kind;
    char pathWorkBuffer[200];
    GfxResourceRequest *pRequest;
    int resourceDefsWord;

    if (g_pBattle3dScene != 0 && g_BattleSpecialBadMouthLoadedResTable == 0) {
        kind = 8;
        resourceDefsWord = (int)&g_BattleSpecialBadMouthResourceDefs;
        newSceneField = (GfxModelTableBank *)(g_pBattle3dScene->modelTableBank);
        pRequest = &requestSlot;
        Gfx_InitResourceRequest(pRequest);
        pRequest->groupTag = 0;
        // STRING: FF7 0x008a5fbc
        pRequest->resourcePath = BattleFx_BuildResourcePath("SPECIAL/NONOSI", pathWorkBuffer);
        Gfx_LoadModelTableIfAbsent(kind, resourceDefsWord, pRequest, &g_BattleSpecialBadMouthLoadedResTable, newSceneField);
    }
}

/*
 * Entry point for the Nonosi special effect, dispatching to begin.
 */
// FUNCTION: FF7 0x00549de0
void __cdecl BattleFx_SpecialEnterBadMouth(int targetMask, int actorIdx)
{
    BattleFx_SpecialLoadResBadMouth();
    g_BattleSpecialBadMouthFragmentSpawnedFlag = 0;
    BattleFx_SpecialBeginBadMouth(targetMask, actorIdx);
}

/*
 * Initializes and begins the Nonosi special effect for target actors.
 */
// FUNCTION: FF7 0x00549e03
void __cdecl BattleFx_SpecialBeginBadMouth(int targetMask, int actorIdx)
{
    Battle_CreateBitPatternCallbackTask(targetMask, actorIdx, 4, BattleFx_SpecialSpawnBadMouthPerTarget);
    Battle_PlaySfxPannedToActor(0x121, (short)actorIdx, 0x40);
    BattleFx_SpecialBadMouthInitFragmentMotion();
}

/*
 * Initializes bouncing fragment motion structures for Nonosi.
 */
// FUNCTION: FF7 0x00549e38
void __cdecl BattleFx_SpecialBadMouthInitFragmentMotion(void)
{
    int p, q;
    short r;

    for (r = 0; r < 128; r++) {
        ((BattleFxBadMouthFragmentOffset *)&g_BattleSpecialBadMouthFragmentState2)[r].posX = 0;
        ((BattleFxBadMouthFragmentOffset *)&g_BattleSpecialBadMouthFragmentState2)[r].posY = 0;
        ((BattleFxBadMouthFragmentOffset *)&g_BattleSpecialBadMouthFragmentState2)[r].fallPosition = 0;
        BattleFx_MakeRandomConeVector(0xFFFFFF6A, 50, (void *)(r * 8 + (int)&g_BattleSpecialBadMouthFragmentState1));
    }
}

/*
 * Spawns Nonosi effect instances for each targeted actor.
 */
// FUNCTION: FF7 0x00549ea9
void __cdecl BattleFx_SpecialSpawnBadMouthPerTarget(int actor, int sourceIndex)
{
    int p;
    BattleFxBadMouthPath *slotPtr;

    slotPtr = (BattleFxBadMouthPath *)BATTLE_NEW_TASK_SLOT(BattleFx_SpecialBadMouthTimelineTask);
    Battle_GetBoneWorldPos(sourceIndex, g_BattleActorRecords[sourceIndex].bone33, (short *)&slotPtr->startX);
    Battle_GetBoneWorldPos(actor, g_BattleActorRecords[actor].targetBone, (short *)&slotPtr->endX);
    slotPtr->actorIndex = actor;
}

/*
 * Timeline task controlling state progression for the Nonosi special effect.
 */
// FUNCTION: FF7 0x00549f21
void __cdecl BattleFx_SpecialBadMouthTimelineTask(void)
{
    int p, q;
    BattleFxBadMouthPath *taskPtr;
    short i9;
    int s;
    int u;
    BattleFxBadMouthParticle *spawned;

    taskPtr = (BattleFxBadMouthPath *)BATTLE_CURRENT_TASK_SLOT;
    if (g_BattleIsPaused != 0) {
        return;
    }
    if (taskPtr->step < 15 && taskPtr->step % 3 == 0) {
        spawned = (BattleFxBadMouthParticle *)BATTLE_NEW_TASK_SLOT(BattleFx_SpecialBadMouthSpinModelTask);
        spawned->posX = taskPtr->startX;
        spawned->posY = taskPtr->startY;
        spawned->posZ = taskPtr->startZ;
        spawned->velocityX = (taskPtr->endX - taskPtr->startX) / 20;
        spawned->velocityY = (taskPtr->endY - taskPtr->startY) / 20;
        spawned->velocityZ = (taskPtr->endZ - taskPtr->startZ) / 20;
        spawned->orbitAngle = 0;
        spawned->orbitRadius = 0;
        spawned->scale = 0x400 /* 0.25 */;
        spawned->spinPhase = 0;
        spawned->modelIndex = taskPtr->step / 3;
        spawned = (BattleFxBadMouthParticle *)&g_BattleTaskSlotBuffer.secondarySlots[(short)Battle_AllocateSecondaryResourceSlot(BattleFx_SpecialBadMouthRisingAnimatedSpriteTask)];
        spawned->posX = taskPtr->startX + rand() % 400 + -200;
        spawned->posY = taskPtr->startY + rand() % 400 + -200;
        spawned->posZ = taskPtr->startZ + rand() % 400 + -200;
    }
    if (taskPtr->step == 50) {
        spawned = (BattleFxBadMouthParticle *)BATTLE_NEW_TASK_SLOT(BattleFx_SpecialBadMouthGrowingModelTask);
        spawned->posX = taskPtr->endX;
        spawned->posY = taskPtr->endY;
        spawned->posZ = taskPtr->endZ;
    }
    if (taskPtr->step == 50) {
        Battle_PostActorHitOrHurtMessage(taskPtr->actorIndex);
    }
    if (taskPtr->step > 40 && taskPtr->step < 48) {
        for (i9 = 0; i9 < 2; i9++) {
            spawned = (BattleFxBadMouthParticle *)&g_BattleTaskSlotBuffer.secondarySlots[(short)Battle_AllocateSecondaryResourceSlot(BattleFx_SpecialBadMouthFixedAnimatedSpriteTask)];
            Battle_GetBoneWorldPos(taskPtr->actorIndex, g_BattleActorRecords[g_BattleSpecialActorId].targetBone, (short *)&spawned->posX);
            spawned->posX += (short)(rand() % 1000 - 500);
            spawned->posY += (short)(rand() % 1000 - 500);
            spawned->posZ += (short)(rand() % 1000 - 500);
        }
    }
    (taskPtr->step)++;
    if (taskPtr->step == 80) {
        taskPtr->ownerSlot = BATTLE_TASK_FREE;
    }
}

/*
 * Task to animate and render secondary sprites for Nonosi.
 */
// FUNCTION: FF7 0x0054a262
void __cdecl BattleFx_SpecialBadMouthFixedAnimatedSpriteTask(void)
{
    BattleTaskSlot *task;

    task = (BattleTaskSlot *)(&g_BattleTaskSlotBuffer.secondarySlots[g_BattleSecondaryTaskActiveSlotIdx]);
    (g_BattleSpecialBadMouthColor1.spriteResource) = Gfx_ModelTableGetLoadedRecord(7, g_BattleSpecialBadMouthLoadedResTable);
    g_BattleSpecialBadMouthColor1.drawObj = Battle3d_GetSceneRenderObject(3, g_pBattle3dScene);
    BattleFx_InstallBillboardMatrix((short *)task->data, 0x1000 /* 1.0 */, 0);
    g_BattleSpecialBadMouthColor1.frame = task->frameCounter;
    g_BattleOverlayDrawListHead = BattleFx_SubmitSpriteDraw(&g_BattleSpecialBadMouthColor1, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleOverlayDrawListHead);
    if (g_BattleIsPaused == 0 && (g_BattleSpecialBadMouthColor1.spriteResource) != 0) {
        (task->frameCounter)++;
        if (task->frameCounter >= *(int *)((char *)*(int *)(g_BattleSpecialBadMouthColor1.spriteResource) + 4)) {
            task->ownerSlot = BATTLE_TASK_FREE;
        }
    }
}

/*
 * Task to animate and render main sprites for Nonosi.
 */
// FUNCTION: FF7 0x0054a333
void __cdecl BattleFx_SpecialBadMouthRisingAnimatedSpriteTask(void)
{
    BattleFxSatelliteBeamBlackPuff *task;

    task = (BattleFxSatelliteBeamBlackPuff *)(&g_BattleTaskSlotBuffer.secondarySlots[g_BattleSecondaryTaskActiveSlotIdx]);
    (g_BattleSpecialBadMouthColor2.spriteResource) = Gfx_ModelTableGetLoadedRecord(6, g_BattleSpecialBadMouthLoadedResTable);
    g_BattleSpecialBadMouthColor2.drawObj = Gfx_ModelTableGetSpriteObject(6, g_BattleSpecialBadMouthLoadedResTable);
    BattleFx_InstallBillboardMatrix(&task->posX, 0x1800 /* 1.5 */, 0);
    g_BattleSpecialBadMouthColor2.frame = task->frame;
    g_BattleOverlayDrawListHead = BattleFx_SubmitSpriteDraw(&g_BattleSpecialBadMouthColor2, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleOverlayDrawListHead);
    if (g_BattleIsPaused == 0) {
        task->posY -= 20;
        if ((g_BattleSpecialBadMouthColor2.spriteResource) != 0) {
            (task->frame)++;
            if (task->frame >= *(int *)((char *)*(int *)(g_BattleSpecialBadMouthColor2.spriteResource) + 4)) {
                task->ownerSlot = BATTLE_TASK_FREE;
            }
        }
    }
}

/*
 * Task to animate and render growing models for the Nonosi effect.
 */
// FUNCTION: FF7 0x0054a416
void __cdecl BattleFx_SpecialBadMouthGrowingModelTask(void)
{
#pragma pack(push, 1)
    /* Locals by stack slot: see FRAME UNION in lib/codegen.h. */
    union {
        unsigned char storage[92];
        PsxMatrix localMatrix;
        struct { unsigned char pad_to_28[0x28]; BattleFxHellBomberGrowSlot *growSlot; };
        struct { unsigned char pad_to_2C[0x2C]; PsxMatrix drawMatrix; };
        struct { unsigned char pad_to_4C[0x4C]; VECTOR scaleX; };
    } frame;
#pragma pack(pop)

    frame.growSlot = (BattleFxHellBomberGrowSlot *)BATTLE_CURRENT_TASK_SLOT;
    (g_BattleSpecialBadMouthModelReq1.modelResField) = Gfx_ModelTableGetRenderObject(5, g_BattleSpecialBadMouthLoadedResTable);
    RotMatrix((SVECTOR *)&g_BattleSpecialBadMouthGrowRotation, &frame.localMatrix);
    frame.scaleX.vz = frame.growSlot->growStep * 0x640;
    frame.scaleX.vy = frame.scaleX.vz;
    frame.scaleX.vx = frame.scaleX.vy;
    ScaleMatrix(&frame.localMatrix, &frame.scaleX);
    frame.localMatrix.t[0] = frame.growSlot->posX;
    frame.localMatrix.t[1] = frame.growSlot->posY;
    frame.localMatrix.t[2] = frame.growSlot->posZ;
    MultiplyMatrix(&g_BattleCameraTransform, &frame.localMatrix, &frame.drawMatrix);
    SetRotMatrix(&frame.drawMatrix);
    SetTransMatrix(&frame.drawMatrix);
    SetDrawColorRGB(0, 0, 0);
    g_BattleSpecialBadMouthModelReq1.scale = 0x80 - frame.growSlot->growStep * 6;
    g_BattleSpecialBadMouthDrawListHead = BattleFx_SubmitModelDraw((BattleFxModelDraw *)&g_BattleSpecialBadMouthModelReq1, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleSpecialBadMouthDrawListHead);
    if (g_BattleIsPaused != 0) {
        return;
    }
    (frame.growSlot->growStep)++;
    if (frame.growSlot->growStep == 20) {
        frame.growSlot->ownerSlot = BATTLE_TASK_FREE;
    }
}

/*
 * Task to animate and render spinning models for the Nonosi effect.
 */
// FUNCTION: FF7 0x0054a54d
void __cdecl BattleFx_SpecialBadMouthSpinModelTask(void)
{
#pragma pack(push, 1)
    /* Locals by stack slot: see FRAME UNION in lib/codegen.h. */
    union {
        unsigned char storage[148];
        SVECTOR spinPhase;
        struct { unsigned char pad_to_8[0x8]; short orbitX; };
        struct { unsigned char pad_to_C[0xC]; short orbitZ; };
        struct { unsigned char pad_to_30[0x30]; PsxMatrix localMatrix; };
        struct { unsigned char pad_to_50[0x50]; BattleFxPositionedSpriteSlot *fragSlot; };
        struct { unsigned char pad_to_60[0x60]; BattleFxBadMouthSpinModelSlot *spinSlot; };
        struct { unsigned char pad_to_64[0x64]; PsxMatrix drawMatrix; };
        struct { unsigned char pad_to_84[0x84]; VECTOR scaleX; };
    } frame;
#pragma pack(pop)

    frame.spinSlot = (BattleFxBadMouthSpinModelSlot *)BATTLE_CURRENT_TASK_SLOT;
    frame.orbitX = SinFixed(frame.spinSlot->angle) * frame.spinSlot->radius >> 12;
    frame.orbitZ = CosFixed(frame.spinSlot->angle) * frame.spinSlot->radius >> 12;
    frame.spinPhase.vx = frame.spinSlot->spinPhase;
    frame.spinPhase.vy = frame.spinSlot->angle;
    frame.spinPhase.vz = 0;
    RotMatrix(&frame.spinPhase, &frame.localMatrix);
    frame.scaleX.vz = frame.spinSlot->spinAngle;
    frame.scaleX.vy = frame.scaleX.vz;
    frame.scaleX.vx = frame.scaleX.vy;
    ScaleMatrix(&frame.localMatrix, &frame.scaleX);
    frame.localMatrix.t[0] = frame.spinSlot->posX + frame.orbitX;
    frame.localMatrix.t[1] = frame.spinSlot->posY;
    frame.localMatrix.t[2] = frame.spinSlot->posZ + frame.orbitZ;
    MultiplyMatrix(&g_BattleCameraTransform, &frame.localMatrix, &frame.drawMatrix);
    SetDrawColorRGB(0, 0, 0);
    (*(int *)&g_BattleSpecialBadMouthVector) = Gfx_ModelTableGetRenderObject(g_BattleSpecialBadMouthModelIndices[frame.spinSlot->modelIndex], g_BattleSpecialBadMouthLoadedResTable);
    SetRotMatrix(&frame.drawMatrix);
    SetTransMatrix(&frame.drawMatrix);
    g_BattleSpecialBadMouthDrawListHead = BattleFx_SubmitModelDraw((BattleFxModelDraw *)&g_BattleSpecialBadMouthVector, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleSpecialBadMouthDrawListHead);
    if (g_BattleIsPaused != 0) {
        return;
    }
    if (frame.spinSlot->frameCounter < 20) {
        frame.spinSlot->posX += frame.spinSlot->velocityX;
        frame.spinSlot->posY += frame.spinSlot->velocityY;
        frame.spinSlot->posZ += frame.spinSlot->velocityZ;
        frame.spinSlot->spinAngle += 0xC0;
        frame.spinSlot->radius = SinFixed(frame.spinSlot->frameCounter * 0x3C) * 0x3E8 >> 12;
        frame.spinSlot->spinPhase += 0xBE;
    }
    if (frame.spinSlot->frameCounter >= 20 && frame.spinSlot->frameCounter <= 40) {
        frame.spinSlot->radius -= 0x1E;
    }
    if (frame.spinSlot->frameCounter == 40 && frame.spinSlot->modelIndex == 4) {
        frame.fragSlot = (BattleFxPositionedSpriteSlot *)BATTLE_NEW_TASK_SLOT(BattleFx_SpecialBadMouthFragmentedModelTask);
        frame.fragSlot->posX = frame.spinSlot->posX;
        frame.fragSlot->posY = frame.spinSlot->posY;
        frame.fragSlot->posZ = frame.spinSlot->posZ;
        frame.fragSlot->posY += 200;
        g_BattleSpecialBadMouthFragmentSpawnedFlag = 1;
    }
    if (g_BattleSpecialBadMouthFragmentSpawnedFlag == 1) {
        frame.spinSlot->ownerSlot = BATTLE_TASK_FREE;
    }
    frame.spinSlot->angle += 0x100 /* 22.5 deg */;
    (frame.spinSlot->frameCounter)++;
}

/*
 * Task managing fragmented model parts for the Nonosi effect.
 */
// FUNCTION: FF7 0x0054a846
void __cdecl BattleFx_SpecialBadMouthFragmentedModelTask(void)
{
#pragma pack(push, 1)
    /* Locals by stack slot: see FRAME UNION in lib/codegen.h. */
    union {
        unsigned char storage[108];
        PsxMatrix stepMatrix;
        struct { unsigned char pad_to_20[0x20]; PsxMatrix baseMatrix; };
        struct { unsigned char pad_to_40[0x40]; SVECTOR stepAngle; };
        struct { unsigned char pad_to_48[0x48]; BattleFxCosmoMemoryTriSpin *fragSlot; };
        struct { unsigned char pad_to_4C[0x4C]; int drawMatrix; };
    } frame;
#pragma pack(pop)

    frame.fragSlot = (BattleFxCosmoMemoryTriSpin *)BATTLE_CURRENT_TASK_SLOT;
    RotMatrix((SVECTOR *)&g_BattleSpecialBadMouthFragmentRotation, &frame.baseMatrix);
    ScaleMatrix(&frame.baseMatrix, g_BattleSpecialBadMouthScale);
    frame.baseMatrix.t[0] = frame.fragSlot->posX;
    frame.baseMatrix.t[1] = frame.fragSlot->posY;
    frame.baseMatrix.t[2] = frame.fragSlot->posZ;
    MultiplyMatrix(&g_BattleCameraTransform, &frame.baseMatrix, &frame.drawMatrix);
    SetDrawColorRGB(0, 0, 0);
    frame.stepAngle.vx = frame.fragSlot->step << 9;
    frame.stepAngle.vz = 0;
    frame.stepAngle.vy = frame.stepAngle.vz;
    RotMatrix(&frame.stepAngle, &frame.stepMatrix);
    g_BattleSpecialBadMouthModelReq2.brightness = frame.fragSlot->step * 200;
    g_BattleSpecialBadMouthDrawListHead = BattleFx_SpecialBadMouthDrawFragmentedModel(&g_BattleSpecialBadMouthModelReq2, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, (BattleFxBadMouthDrawPrim *)g_BattleSpecialBadMouthDrawListHead, (struct Vec3sPacked *)&(((BattleSpecialSpiderWebLineRecords *)&g_BattleSpecialBadMouthFragmentState2)->recordBase), &frame.drawMatrix, (struct BattleFxOffsetTriMeshDesc *)&frame.stepMatrix);
    if (g_BattleIsPaused != 0) {
        return;
    }
    BattleFx_SpecialBadMouthStepBouncingFragments();
    (frame.fragSlot->step)++;
    if (frame.fragSlot->step == 20) {
        frame.fragSlot->ownerSlot = BATTLE_TASK_FREE;
    }
}

/*
 * Renders a fragmented model segment for the Nonosi effect.
 */
// FUNCTION: FF7 0x0054a96f
int __cdecl BattleFx_SpecialBadMouthDrawFragmentedModel(BattleFxFragmentedModelHeader *header, int unusedArg2, int unusedArg3, BattleFxBadMouthDrawPrim *unusedArg4, Vec3sPacked *offsetTable, void *baseMatrix, struct BattleFxOffsetTriMeshDesc *localMatrix)
{
    Vec3sPacked *startVertex;
    Vec3sPacked *q;
    int blockBase, quadTotal;
    BattleFxBadMouthDrawPrim *primOutPointer;
    int supportFlags;
    BattleFxPsxTexturedQuad *tmpQuadCursor;
    int index8;
    int x;
    int matrix;
    int countOut;
    int a;
    unsigned short drawFlags8;
    Vec3sPacked *currThirdVertex;
    int d, e;
    short brightness;
    BattleFxFaceOffsets *pOffsetBlock;
    BattleFxBadMouthDrawPrim *drawState;

    pOffsetBlock = (BattleFxFaceOffsets *)Gfx_GetPsxScratchpadPtr(0xC0);
    matrix = (int)pOffsetBlock + 0x28;
    blockBase = header->blockOffset + 4;
    tmpQuadCursor = (BattleFxPsxTexturedQuad *)(blockBase + *(int *)header->blockOffset);
    drawState = (BattleFxBadMouthDrawPrim *)Gfx_GetPsxPacketScratchPtr();
    quadTotal = tmpQuadCursor->flags;
    tmpQuadCursor = (BattleFxPsxTexturedQuad *)((char *)tmpQuadCursor + 2);
    drawFlags8 = tmpQuadCursor->flags & 0x19F | header->polyFlags;
    tmpQuadCursor = (BattleFxPsxTexturedQuad *)((char *)tmpQuadCursor + 2);
    startVertex = (Vec3sPacked *)(blockBase + tmpQuadCursor->flags);
    q = (Vec3sPacked *)(blockBase + tmpQuadCursor->vertex1);
    currThirdVertex = (Vec3sPacked *)(blockBase + tmpQuadCursor->vertex2);
    for (index8 = 0; index8 < quadTotal; index8++) {
        pOffsetBlock->centroidX = (startVertex->vx + q->vx + currThirdVertex->vx) / 3;
        pOffsetBlock->centroidY = (startVertex->vy + q->vy + currThirdVertex->vy) / 3;
        pOffsetBlock->centroidZ = (startVertex->vz + q->vz + currThirdVertex->vz) / 3;
        pOffsetBlock->vertex0X = startVertex->vx - pOffsetBlock->centroidX;
        pOffsetBlock->vertex0Y = startVertex->vy - pOffsetBlock->centroidY;
        pOffsetBlock->vertex0Z = startVertex->vz - pOffsetBlock->centroidZ;
        pOffsetBlock->vertex1X = q->vx - pOffsetBlock->centroidX;
        pOffsetBlock->vertex1Y = q->vy - pOffsetBlock->centroidY;
        pOffsetBlock->vertex1Z = q->vz - pOffsetBlock->centroidZ;
        pOffsetBlock->vertex2X = currThirdVertex->vx - pOffsetBlock->centroidX;
        pOffsetBlock->vertex2Y = currThirdVertex->vy - pOffsetBlock->centroidY;
        pOffsetBlock->vertex2Z = currThirdVertex->vz - pOffsetBlock->centroidZ;
        localMatrix->transX = pOffsetBlock->centroidX + offsetTable->vx;
        localMatrix->transY = pOffsetBlock->centroidY + offsetTable->vy;
        localMatrix->transZ = pOffsetBlock->centroidZ + offsetTable->vz;
        offsetTable = (Vec3sPacked *)((char *)offsetTable + 8);
        MultiplyMatrix(baseMatrix, localMatrix, (void *)matrix);
        SetRotMatrix((void *)matrix);
        SetTransMatrix((void *)matrix);
        RefreshGlobalTransformState();
        StoreDeferredDrawArgs(pOffsetBlock, (char *)pOffsetBlock + 8, (char *)pOffsetBlock + 0x10);
        ApplyDeferredDrawArgs();
        startVertex = (Vec3sPacked *)(blockBase + tmpQuadCursor->offsetC);
        q = (Vec3sPacked *)(blockBase + tmpQuadCursor->offsetD);
        currThirdVertex = (Vec3sPacked *)(blockBase + tmpQuadCursor[1].flags);
        Gfx_PsxStoreClearFlag(&supportFlags);
        if ((supportFlags & 0x60000) == 0) {
            drawState->tag = 0x7000000;
            Gfx_ReadTransformOrderingDepth2(&countOut);
            drawState->colorWord = tmpQuadCursor->colorWord;
            drawState->uvWord0 = tmpQuadCursor->uvWord0;
            drawState->uvWord1 = tmpQuadCursor->uvWord1;
            drawState->drawFlags = drawFlags8;
            if ((header->flags & 0x80) != 0) {
                brightness = tmpQuadCursor->vertex3 & 0xFF;
                *(int *)((char *)drawState + 4) = brightness << 0x10 | 0x24000000 | brightness << 8 | brightness;
            } else {
                brightness = header->brightness;
                *(int *)((char *)drawState + 4) = brightness << 0x10 | 0x24000000 | brightness << 8 | brightness;
            }
            drawState->polyCommand |= (char)((header->flags & 8) != 0 ? 2 : 0);
            Gfx_DrawPsxPrimitive(drawState);
        }
        tmpQuadCursor = (BattleFxPsxTexturedQuad *)((char *)tmpQuadCursor + 0x10);
    }
    tmpQuadCursor = (BattleFxPsxTexturedQuad *)((char *)tmpQuadCursor + 4);
    quadTotal = tmpQuadCursor->flags;
    tmpQuadCursor = (BattleFxPsxTexturedQuad *)((char *)tmpQuadCursor + 4);
    primOutPointer = (BattleFxBadMouthDrawPrim *)drawState;
    startVertex = (Vec3sPacked *)(blockBase + tmpQuadCursor->flags);
    q = (Vec3sPacked *)(blockBase + tmpQuadCursor->vertex1);
    currThirdVertex = (Vec3sPacked *)(blockBase + tmpQuadCursor->vertex2);
    for (index8 = 0; index8 < quadTotal; index8++) {
        pOffsetBlock->centroidX = (startVertex->vx + q->vx + currThirdVertex->vx) / 3;
        pOffsetBlock->centroidY = (startVertex->vy + q->vy + currThirdVertex->vy) / 3;
        pOffsetBlock->centroidZ = (startVertex->vz + q->vz + currThirdVertex->vz) / 3;
        pOffsetBlock->vertex0X = startVertex->vx - pOffsetBlock->centroidX;
        pOffsetBlock->vertex0Y = startVertex->vy - pOffsetBlock->centroidY;
        pOffsetBlock->vertex0Z = startVertex->vz - pOffsetBlock->centroidZ;
        pOffsetBlock->vertex1X = q->vx - pOffsetBlock->centroidX;
        pOffsetBlock->vertex1Y = q->vy - pOffsetBlock->centroidY;
        pOffsetBlock->vertex1Z = q->vz - pOffsetBlock->centroidZ;
        pOffsetBlock->vertex2X = currThirdVertex->vx - pOffsetBlock->centroidX;
        pOffsetBlock->vertex2Y = currThirdVertex->vy - pOffsetBlock->centroidY;
        pOffsetBlock->vertex2Z = currThirdVertex->vz - pOffsetBlock->centroidZ;
        localMatrix->transX = pOffsetBlock->centroidX + offsetTable->vx;
        localMatrix->transY = pOffsetBlock->centroidY + offsetTable->vy;
        localMatrix->transZ = pOffsetBlock->centroidZ + offsetTable->vz;
        offsetTable = (Vec3sPacked *)((char *)offsetTable + 8);
        MultiplyMatrix(baseMatrix, localMatrix, (void *)matrix);
        SetRotMatrix((void *)matrix);
        SetTransMatrix((void *)matrix);
        RefreshGlobalTransformState();
        StoreDeferredDrawArgs(pOffsetBlock, (char *)pOffsetBlock + 8, (char *)pOffsetBlock + 0x10);
        ApplyDeferredDrawArgs();
        startVertex = (Vec3sPacked *)(blockBase + tmpQuadCursor[1].flags);
        q = (Vec3sPacked *)(blockBase + tmpQuadCursor[1].vertex1);
        currThirdVertex = (Vec3sPacked *)(blockBase + tmpQuadCursor[1].vertex2);
        Gfx_PsxStoreClearFlag(&supportFlags);
        if ((supportFlags & 0x60000) == 0) {
            primOutPointer->tag = 0x6000000;
            Gfx_ReadTransformOrderingDepth2(&countOut);
            Gfx_ShadePsxTriVertexColors((CVECTOR *)((char *)tmpQuadCursor + 8), (CVECTOR *)((char *)tmpQuadCursor + 0xC), (CVECTOR *)((char *)tmpQuadCursor + 0x10), header->brightness, (CVECTOR *)((int)primOutPointer + 4), (CVECTOR *)((int)primOutPointer + 0xC), (CVECTOR *)((int)primOutPointer + 0x14));
            primOutPointer->polyCommand = ((header->flags & 8) != 0 ? 2 : 0) + 0x30;
            Gfx_DrawPsxPrimitive(primOutPointer);
        }
        tmpQuadCursor++;
    }
    return (int)primOutPointer;
}

/*
 * Steps physics simulation for bouncing Nonosi model fragments.
 */
// FUNCTION: FF7 0x0054b055
void __cdecl BattleFx_SpecialBadMouthStepBouncingFragments(void)
{
    short i;

    for (i = 0; i < 128; i++) {
        ((BattleFxBadMouthFragmentOffset *)&g_BattleSpecialBadMouthFragmentState2)[i].fallPosition += ((BattleFxBadMouthFragmentVelocity *)&g_BattleSpecialBadMouthFragmentState1)[i].fallVelocity;
        ((BattleFxBadMouthFragmentOffset *)&g_BattleSpecialBadMouthFragmentState2)[i].posY += ((BattleFxBadMouthFragmentVelocity *)&g_BattleSpecialBadMouthFragmentState1)[i].velocityY;
        ((BattleFxBadMouthFragmentOffset *)&g_BattleSpecialBadMouthFragmentState2)[i].posX += ((BattleFxBadMouthFragmentVelocity *)&g_BattleSpecialBadMouthFragmentState1)[i].velocityX;
        ((BattleFxBadMouthFragmentVelocity *)&g_BattleSpecialBadMouthFragmentState1)[i].velocityY += 20;
        if (((BattleFxBadMouthFragmentOffset *)&g_BattleSpecialBadMouthFragmentState2)[i].posY > 0) {
            ((BattleFxBadMouthFragmentOffset *)&g_BattleSpecialBadMouthFragmentState2)[i].posY = 0;
            ((BattleFxBadMouthFragmentVelocity *)&g_BattleSpecialBadMouthFragmentState1)[i].velocityY = -((BattleFxBadMouthFragmentVelocity *)&g_BattleSpecialBadMouthFragmentState1)[i].velocityY;
        }
    }
}
} /* extern "C" */
