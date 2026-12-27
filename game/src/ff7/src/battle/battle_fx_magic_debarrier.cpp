// src/ff7/src/battle/battle_fx_magic_debarrier.cpp
/* Magic Effect [22]: DeBarrier (Japanese: デバリア, dev tag: "MAGIC/DEBARIA" / Debaria) */
// Original: unknown (no retail __FILE__ path names this TU)
// Contents: De-Barrier (Debaria) magic effect: shatters the barrier model into fragments with Euler
//   rotations and physics, draws them, and flashes a billboard.

/* C++ TU (retail .cpp); extern "C" keeps C symbol linkage. */
#include "lib/enums/sound.h"
#include "ff7/api/battle.h"
#include "ff7/battle_tasks.h"
#include "lib/api/graphics.h"
#include "ff7/api/menu.h"
#include "ff7/types/battle.h"
#include "ff7/types/battle_magic.h"
#include "lib/types/graphics.h"
#include "ff7/camera_script.h"
#include <string.h>
#include <stdlib.h>
#include "lib/codegen.h"
extern "C" {

struct BattleFxModelDraw;

// clang-format off
// GLOBAL: FF7 0x008acc60
unsigned char g_BattleMagicDeBarrierFragmentMeshDesc[1632] EXE_DATA;
// GLOBAL: FF7 0x008ad2c0
unsigned int g_BattleMagicDeBarrierResourceDefs[5] EXE_DATA = {0, (unsigned int)&g_BattleMagicDeBarrierModelNameLight1, 0x00000000, 0x00000000, 0x00000000};
// GLOBAL: FF7 0x008ad2d8
unsigned char g_BattleMagicDeBarrierSineTable[2050] EXE_DATA;
// GLOBAL: FF7 0x008adae0
short g_BattleMagicDeBarrierRotationSpeedTable[19] EXE_DATA;
// GLOBAL: FF7 0x008adb08
unsigned char g_BattleMagicDeBarrierModelNameLight1[12] = "light_1.rsd";
// GLOBAL: FF7 0x00bab0c8
BattleMagicDeBarrierFragmentStates g_BattleMagicDeBarrierFragmentStates[8] = {0};
// GLOBAL: FF7 0x00bae0c8
int g_BattleMagicDeBarrierTargetIndex = 0;
// GLOBAL: FF7 0x00bae0cc
struct GfxTableCursor *g_BattleMagicDeBarrierLoadedResTable = 0;
// clang-format on

#pragma intrinsic(memset)
#pragma intrinsic(memcpy)


/* Loads and registers resources for the De-Barrier (Debaria) effect. */
// FUNCTION: FF7 0x00578520
void __cdecl BattleFx_MagicLoadResDeBarrier(void)
{
    GfxModelTableBank *poolPointer;
    GfxResourceRequest reqBuffer;
    int kind;
    char pathText[200];
    GfxResourceRequest *pRequest;
    int resourceTable;

    if (g_pBattle3dScene != 0 && g_BattleMagicDeBarrierLoadedResTable == 0) {
        kind = 1;
        resourceTable = (int)&g_BattleMagicDeBarrierResourceDefs;
        poolPointer = (GfxModelTableBank *)(g_pBattle3dScene->modelTableBank);
        pRequest = &reqBuffer;
        Gfx_InitResourceRequest(pRequest);
        pRequest->groupTag = 0;
        // STRING: FF7 0x008adb14
        pRequest->resourcePath = BattleFx_BuildResourcePath("magic/debaria", pathText);
        Gfx_LoadModelTableIfAbsent(kind, resourceTable, pRequest, &g_BattleMagicDeBarrierLoadedResTable, poolPointer);
    }
}

/* Entry point for the De-Barrier (Debaria) magic effect. */
// FUNCTION: FF7 0x005785b0
void __cdecl BattleFx_MagicEnterDeBarrier(int targetMask, int actorIdx)
{
    BattleFx_MagicLoadResDeBarrier();
    BattleFx_MagicBeginDeBarrier(targetMask, actorIdx);
}

/* Initializes De-Barrier (Debaria) effect tasks and audio. */
// FUNCTION: FF7 0x005785ca
void __cdecl BattleFx_MagicBeginDeBarrier(int targetMask, int actorIdx)
{
    *(int *)&g_BattleFxDrawListBufferTaskSlotPtr = (int)BATTLE_NEW_TASK_SLOT(BattleFx_SelectDrawListBuffer);
    Battle_CreateBitPatternCallbackTask(targetMask, actorIdx, 3, BattleFx_MagicSpawnDeBarrierPerTarget);
    g_BattleMagicDeBarrierTargetIndex = 0;
}

/* Spawns per-target De-Barrier (Debaria) shatter tasks. */
// FUNCTION: FF7 0x0057860d
void __cdecl BattleFx_MagicSpawnDeBarrierPerTarget(int actor)
{
    int value;
    BattleFxDeBarrierShatter *shatterPtr;
    int scaledExtent;
    BattleFxDeBarrierSpawnRecord *shatterTask;
    BattleFxDeBarrierFlashTask *flashTask;

    flashTask = (BattleFxDeBarrierFlashTask *)BATTLE_NEW_TASK_SLOT(BattleFx_MagicDeBarrierFlashBillboardModelTask);
    shatterTask = (BattleFxDeBarrierSpawnRecord *)BATTLE_NEW_TASK_SLOT(BattleFx_MagicDeBarrierShatterModelTask);
    Battle_GetBoneWorldPos(actor, g_BattleActorRecords[actor].targetBone, (short *)((char *)flashTask + 4));
    *(Int64Pair *)((char *)shatterTask + 4) = *(Int64Pair *)((char *)flashTask + 4);
    shatterTask->yaw = g_BattleActorRecords[actor].yaw;
    flashTask->yaw = shatterTask->yaw;
    value = g_BattleActorRecords[actor].radius + 0xE0;
    if (value > 1900) {
        value = 0x76C;
    }
    shatterTask->zOffset = value;
    flashTask->angle = value;
    flashTask->angle += 0xFA;
    if (value > 1266) {
        value = 0x4F2;
    }
    scaledExtent = value << 12;
    flashTask->extent = scaledExtent / 375;
    shatterTask->scaledExtent = scaledExtent / 500;
    shatterTask->targetIndex = actor;
    shatterTask->bufBank = *(short *)&g_BattleMagicDeBarrierTargetIndex;
    g_BattleMagicDeBarrierTargetIndex++;
    shatterPtr = (BattleFxDeBarrierShatter *)Gfx_GetPsxScratchpadPtr(0);
    shatterPtr->meshPayload = (int)&g_BattleMagicDeBarrierFragmentMeshDesc;
    shatterPtr->bufBank = shatterTask->bufBank;
    BattleFx_MagicDeBarrierInitShatterModel(shatterPtr);
    Battle_DispatchSfxOpcodeDirect(SOUND_SFX_PLAY_1, Battle_ComputeScreenPanFromPosition((char *)flashTask + 4), 0x7F);
}

/* Initializes shatter model geometry and fragment records for De-Barrier. */
// FUNCTION: FF7 0x005787aa
void __cdecl BattleFx_MagicDeBarrierInitShatterModel(BattleFxDeBarrierShatter *shatter)
{
    int fragBlock, vertBase;

    vertBase = shatter->meshPayload + 4;
    fragBlock = vertBase + *(int *)shatter->meshPayload;
    shatter->fragNo = 0;
    fragBlock += 8;
    fragBlock = BattleFx_MagicDeBarrierInitShatterFragments(shatter, vertBase, fragBlock);
}

/* Initializes fragment velocities and orientations from mesh vertices. */
// FUNCTION: FF7 0x005787f6
int __cdecl BattleFx_MagicDeBarrierInitShatterFragments(BattleFxDeBarrierShatter *shatter, int vertexBase, int fragList)
{
    BattleFxDeBarrierDrawOffsets *recordPtr;
    int positionY;
    int zCenter;
    BattleFxDeBarrierShatterFragment *vert;
    int index8, fragNo, seed, divVal, junk, bufBank, numFragments, dstAvgX;

    numFragments = *(int *)fragList;
    fragNo = shatter->fragNo;
    junk = 0xC;
    bufBank = shatter->bufBank;
    recordPtr = (BattleFxDeBarrierDrawOffsets *)(fragList + 4);
    divVal = 0x61A8;
    for (index8 = 0; index8 < numFragments; index8++) {
        vert = (BattleFxDeBarrierShatterFragment *)(vertexBase + recordPtr->vertexOffset0);
        dstAvgX = vert->positionX;
        positionY = vert->positionY;
        zCenter = vert->zCenter;
        vert = (BattleFxDeBarrierShatterFragment *)(vertexBase + recordPtr->vertexOffset1);
        dstAvgX += vert->positionX;
        positionY += vert->positionY;
        zCenter += vert->zCenter;
        vert = (BattleFxDeBarrierShatterFragment *)(vertexBase + recordPtr->vertexOffset2);
        dstAvgX += vert->positionX;
        positionY += vert->positionY;
        zCenter += vert->zCenter;
        dstAvgX = dstAvgX / 3;
        positionY = positionY / 3;
        zCenter = zCenter / 3;
        g_BattleMagicDeBarrierFragmentStates[bufBank].shards[fragNo].posX = dstAvgX;
        g_BattleMagicDeBarrierFragmentStates[bufBank].shards[fragNo].posY = positionY;
        g_BattleMagicDeBarrierFragmentStates[bufBank].shards[fragNo].posZ = zCenter;
        zCenter = zCenter * zCenter / divVal;
        g_BattleMagicDeBarrierFragmentStates[bufBank].shards[fragNo].depth = 0xA - zCenter;
        g_BattleMagicDeBarrierFragmentStates[bufBank].shards[fragNo].age = 0;
        g_BattleMagicDeBarrierFragmentStates[bufBank].shards[fragNo].angleZ = 0;
        g_BattleMagicDeBarrierFragmentStates[bufBank].shards[fragNo].angleY = 0;
        g_BattleMagicDeBarrierFragmentStates[bufBank].shards[fragNo].angleX = 0;
        seed = rand();
        if ((seed & 0x800) != 0) {
            g_BattleMagicDeBarrierFragmentStates[bufBank].shards[fragNo].spinX = (seed & 7) * 0xC;
        } else {
            g_BattleMagicDeBarrierFragmentStates[bufBank].shards[fragNo].spinX = -((seed & 7) * 0xC);
        }
        g_BattleMagicDeBarrierFragmentStates[bufBank].shards[fragNo].velY = 0;
        if ((seed & 0x204080) != 0) {
            g_BattleMagicDeBarrierFragmentStates[bufBank].shards[fragNo].spinZ = (seed >> 3 & 7) * 0xC;
        } else {
            g_BattleMagicDeBarrierFragmentStates[bufBank].shards[fragNo].spinZ = -((seed >> 3 & 7) * 0xC);
        }
        g_BattleMagicDeBarrierFragmentStates[bufBank].shards[fragNo].accelY = (zCenter + 8) * ((seed & 3) + 8);
        fragNo++;
        recordPtr = (BattleFxDeBarrierDrawOffsets *)((char *)recordPtr + 0x14);
    }
    shatter->fragNo = fragNo;
    return (int)recordPtr;
}

/* Animates shattering barrier model and updating fragment physics. */
// FUNCTION: FF7 0x00578b17
void __cdecl BattleFx_MagicDeBarrierShatterModelTask(void)
{
#pragma pack(push, 1)
    /* Locals by stack slot: see FRAME UNION in lib/codegen.h. */
    union {
        unsigned char storage[76];
        SVECTOR rotX;
        struct { unsigned char pad_to_8[0x8]; BattleFxDeBarrierShatterModelSlot *slot; };
        struct { unsigned char pad_to_C[0xC]; SVECTOR offsetX; };
        struct { unsigned char pad_to_14[0x14]; BattleFxDeBarrierShatterDesc *drawBlock; };
        struct { unsigned char pad_to_18[0x18]; int rotMatrix; };
        struct { unsigned char pad_to_2A[0x2A]; VECTOR posX; };
    } frame;
#pragma pack(pop)

    frame.slot = (BattleFxDeBarrierShatterModelSlot *)BATTLE_CURRENT_TASK_SLOT;
    SetDrawColorRGB(0, 0, 0);
    frame.drawBlock = (BattleFxDeBarrierShatterDesc *)Gfx_GetPsxScratchpadPtr(0);
    frame.drawBlock->meshDesc = (int)&g_BattleMagicDeBarrierFragmentMeshDesc;
    frame.drawBlock->drawListHandle = g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED;
    frame.drawBlock->otShift = 0xC;
    frame.drawBlock->primCursor = Gfx_GetPsxPacketScratchPtr();
    frame.drawBlock->bankIndex = frame.slot->bankIndex;
    frame.rotX.vx = 0;
    frame.rotX.vy = frame.slot->yaw;
    frame.rotX.vz = 0;
    RotMatrixXYZ(&frame.rotX, &frame.rotMatrix);
    frame.offsetX.vx = 0;
    frame.offsetX.vy = 0;
    frame.offsetX.vz = -frame.slot->offsetDistance;
    ApplyMatrixToSVectorInt32(&frame.rotMatrix, &frame.offsetX, &frame.posX);
    frame.posX.vx += frame.slot->velA;
    frame.posX.vy += frame.slot->velB;
    frame.posX.vz += frame.slot->velC;
    MultiplyMatrix(&g_BattleCameraTransform, &frame.rotMatrix, frame.drawBlock->modelMatrix);
    frame.drawBlock->curValue = frame.slot->scale;
    frame.drawBlock->prevValue = frame.drawBlock->curValue;
    frame.drawBlock->scaleX = frame.drawBlock->prevValue;
    ScaleMatrix(frame.drawBlock->modelMatrix, &frame.drawBlock->scaleX);
    g_BattleFxActiveDrawListPtr = BattleFx_MagicDeBarrierDrawShatterModel(frame.drawBlock, frame.slot->frameCounter);
    if (frame.slot->frameCounter >= 30) {
        frame.slot->ownerSlot = BATTLE_TASK_FREE;
    }
    if (g_BattleIsPaused != 0) {
        return;
    }
    if (frame.slot->frameCounter == 22) {
        Battle_PostActorHitOrHurtMessage(frame.slot->actorIndex);
    }
    (frame.slot->frameCounter)++;
}

/* Renders shattering barrier model fragments. */
// FUNCTION: FF7 0x00578cc5
int __cdecl BattleFx_MagicDeBarrierDrawShatterModel(BattleFxDeBarrierShatterDesc *shatter, int fadeLevel)
{
    int vertexBase, fragBlock;

    vertexBase = shatter->meshDesc + 4;
    fragBlock = vertexBase + *(int *)shatter->meshDesc;
    shatter->headerHighWord = *(int *)fragBlock & 0xFFFF0000;
    shatter->shardIndex = 0;
    fragBlock += 8;
    fragBlock = BattleFx_MagicDeBarrierDrawShatterFragments(shatter, vertexBase, fragBlock, fadeLevel);
    return shatter->primCursor;
}

/* Renders transformed fragment triangles for De-Barrier. */
// FUNCTION: FF7 0x00578d2b
int __cdecl BattleFx_MagicDeBarrierDrawShatterFragments(BattleFxDeBarrierShatterDesc *fragment, int vertexBase, int fragList, int threshold)
{
    int scale;
    int padSlot; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    int recordPtr;
    BattleEffectGouraudPrim *prim;
    int spare;
    int i;
    int spinSpeed;
    int bankIndex;
    int padLocal; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    int slotIdx;
    int numFragments;

    numFragments = *(int *)fragList;
    slotIdx = fragment->shardIndex;
    bankIndex = fragment->bankIndex;
    scale = 0xE - fragment->otShift;
    spare = fragment->scaleX;
    recordPtr = fragList + 4;
    prim = (BattleEffectGouraudPrim *)(fragment->primCursor);
    for (i = 0; i < numFragments; i++, slotIdx++, recordPtr += 0x14) {
        if (g_BattleMagicDeBarrierFragmentStates[bankIndex].shards[slotIdx].age >= 18) {
            continue;
        }
        if (g_BattleMagicDeBarrierFragmentStates[bankIndex].shards[slotIdx].depth >= threshold) {
            continue;
        }
        *(Int64Pair *)&fragment->deltaX = *(Int64Pair *)&g_BattleMagicDeBarrierFragmentStates[bankIndex].shards[slotIdx].posX;
        *(Int64Pair *)&fragment->posX = *(Int64Pair *)((char *)vertexBase + ((BattleFxDeBarrierDrawOffsets *)recordPtr)->vertexOffset0);
        fragment->posX -= fragment->deltaX;
        fragment->posY -= fragment->deltaY;
        fragment->posZ -= fragment->deltaZ;
        *(Int64Pair *)&fragment->offsetX = *(Int64Pair *)((char *)vertexBase + ((BattleFxDeBarrierDrawOffsets *)recordPtr)->vertexOffset1);
        fragment->offsetX -= fragment->deltaX;
        fragment->offsetY -= fragment->deltaY;
        fragment->offsetZ -= fragment->deltaZ;
        *(Int64Pair *)&fragment->offset2X = *(Int64Pair *)((char *)vertexBase + ((BattleFxDeBarrierDrawOffsets *)recordPtr)->vertexOffset2);
        fragment->offset2X -= fragment->deltaX;
        fragment->offset2Y -= fragment->deltaY;
        fragment->offset2Z -= fragment->deltaZ;
        fragment->prevDeltaX = fragment->deltaX;
        fragment->prevDeltaY = fragment->deltaY;
        fragment->prevDeltaZ = fragment->deltaZ;
        if (g_BattleMagicDeBarrierFragmentStates[bankIndex].shards[slotIdx].depth < threshold) {
            fragment->prevDeltaZ += g_BattleMagicDeBarrierFragmentStates[bankIndex].shards[slotIdx].velY;
            if (g_BattleIsPaused == 0) {
                g_BattleMagicDeBarrierFragmentStates[bankIndex].shards[slotIdx].angleX += g_BattleMagicDeBarrierFragmentStates[bankIndex].shards[slotIdx].spinX;
                g_BattleMagicDeBarrierFragmentStates[bankIndex].shards[slotIdx].angleZ += g_BattleMagicDeBarrierFragmentStates[bankIndex].shards[slotIdx].spinZ;
                g_BattleMagicDeBarrierFragmentStates[bankIndex].shards[slotIdx].velY += g_BattleMagicDeBarrierFragmentStates[bankIndex].shards[slotIdx].accelY;
                (g_BattleMagicDeBarrierFragmentStates[bankIndex].shards[slotIdx].age)++;
            }
        }
        BattleFx_MagicDeBarrierBuildEulerRotationMatrix((BattleFxEulerAngles16 *)&g_BattleMagicDeBarrierFragmentStates[bankIndex].shards[slotIdx].angleX, (BattleRotationMatrix *)fragment->transformRot, &fragment->scaleX);
        MultiplyMatrix(fragment->modelMatrix, fragment->transformRot, fragment->transformRot);
        SetRotMatrix((struct PsxMatrix *)fragment->transformRot);
        SetTransMatrix((struct PsxMatrix *)fragment->transformRot);
        RefreshGlobalTransformState();
        StoreDeferredDrawArgs(&fragment->posX, &fragment->offsetX, &fragment->offset2X);
        ApplyDeferredDrawArgs();
        prim->tag = prim->tag & 0xFFFFFF | 0x6000000;
        prim->gpuCode = 0x30;
        spinSpeed = g_BattleMagicDeBarrierRotationSpeedTable[g_BattleMagicDeBarrierFragmentStates[bankIndex].shards[slotIdx].age];
        Gfx_PsxStoreFrontFacing(&fragment->frontFacing);
        Gfx_ReadTransformOrderingDepth2(&fragment->orderingDepth);
        Gfx_ShadePsxTriVertexColors((CVECTOR *)(recordPtr + 8), (CVECTOR *)(recordPtr + 0xC), (CVECTOR *)(recordPtr + 0x10), spinSpeed, (CVECTOR *)((int)prim + 4), (CVECTOR *)((int)prim + 0xC), (CVECTOR *)((int)prim + 0x14));
        prim->gpuCode = 0x32;
        Gfx_DrawPsxPrimitive(prim);
    }
    fragment->shardIndex = slotIdx;
    return recordPtr;
}

/* Builds rotation matrix from Euler angles for shatter fragments. */
// FUNCTION: FF7 0x00579257
void __cdecl BattleFx_MagicDeBarrierBuildEulerRotationMatrix(BattleFxEulerAngles16 *angles, BattleRotationMatrix *matrix, void *scale)
{
    int cosATerm, sinX, cos1, rawNegSinB, cosC, subSinZ, tmpA, tmpB;

    cosATerm = BattleFx_MagicDeBarrierCosineLookup(angles->angleX);
    cos1 = BattleFx_MagicDeBarrierCosineLookup(angles->angleY);
    cosC = BattleFx_MagicDeBarrierCosineLookup(angles->angleZ);
    sinX = BattleFx_MagicDeBarrierSineLookup(angles->angleX);
    rawNegSinB = -BattleFx_MagicDeBarrierSineLookup(angles->angleY);
    subSinZ = BattleFx_MagicDeBarrierSineLookup(angles->angleZ);
    tmpA = cosC * rawNegSinB >> 12;
    tmpB = subSinZ * rawNegSinB >> 12;
    matrix->m00 = cosC * cos1 >> 12;
    matrix->m10 = (subSinZ * cosATerm >> 12) - (tmpA * sinX >> 12);
    matrix->m20 = (subSinZ * sinX >> 12) + (tmpA * cosATerm >> 12);
    matrix->m01 = -subSinZ * cos1 >> 12;
    matrix->m11 = (cosC * cosATerm >> 12) + (tmpB * sinX >> 12);
    matrix->m21 = (cosC * sinX >> 12) - (tmpB * cosATerm >> 12);
    matrix->m02 = -rawNegSinB;
    matrix->m12 = -cos1 * sinX >> 12;
    matrix->m22 = cos1 * cosATerm >> 12;
}

/* Computes trigonometric sine from table lookup. */
// FUNCTION: FF7 0x005793b4
int __cdecl BattleFx_MagicDeBarrierSineLookup(int angle)
{
    struct {
        int neg;
        int result;
        short pad;
        short value;
    } local; /* Stack frame layout: see FRAME UNION in lib/codegen.h. */

    angle &= 0xFFF;
    if (angle < 0x800) {
        if (angle < 0x400) {
            local.value = ((short *)&g_BattleMagicDeBarrierSineTable)[angle];
        } else {
            local.value = ((short *)&g_BattleMagicDeBarrierSineTable)[0x800 - angle];
        }
        local.result = local.value;
    } else {
        if (angle < 0xC00) {
            local.neg = -((short *)&g_BattleMagicDeBarrierSineTable)[angle - 2048];
        } else {
            local.neg = -((short *)&g_BattleMagicDeBarrierSineTable)[0x1000 - angle];
        }
        local.result = local.neg;
    }
    return local.result;
}

/* Computes trigonometric cosine from table lookup. */
// FUNCTION: FF7 0x00579442
int __cdecl BattleFx_MagicDeBarrierCosineLookup(int angle)
{
    int sample, res, negValue;

    angle &= 0xFFF;
    if (angle < 0x800) {
        if (angle < 0x400) {
            sample = ((short *)&g_BattleMagicDeBarrierSineTable)[0x400 - angle];
        } else {
            sample = -((short *)&g_BattleMagicDeBarrierSineTable)[angle - 1024];
        }
        res = sample;
    } else {
        if (angle < 0xC00) {
            negValue = -((short *)&g_BattleMagicDeBarrierSineTable)[0xC00 - angle];
        } else {
            negValue = ((short *)&g_BattleMagicDeBarrierSineTable)[angle - 3072];
        }
        res = negValue;
    }
    return res;
}

/* Animates flashing billboard model task for De-Barrier. */
// FUNCTION: FF7 0x005794cd
void __cdecl BattleFx_MagicDeBarrierFlashBillboardModelTask(void)
{
#pragma pack(push, 1)
    /* Locals by stack slot: see FRAME UNION in lib/codegen.h. */
    union {
        unsigned char storage[100];
        SVECTOR rotX;
        struct { unsigned char pad_to_8[0x8]; BattleFxDeBarrierFlashBillboardModelSlot *slot; };
        struct { unsigned char pad_to_C[0xC]; SVECTOR posX; };
        struct { unsigned char pad_to_34[0x34]; PsxMatrix rotMatrix; };
        struct { unsigned char pad_to_5C[0x5C]; BattleFxModelDraw *drawModel; };
        struct { unsigned char pad_to_60[0x60]; short flashLevel; };
    } frame;
#pragma pack(pop)

    frame.slot = (BattleFxDeBarrierFlashBillboardModelSlot *)BATTLE_CURRENT_TASK_SLOT;
    frame.rotX.vx = 0;
    frame.rotX.vy = frame.slot->yaw;
    frame.rotX.vz = 0;
    RotMatrixXYZ(&frame.rotX, &frame.rotMatrix);
    frame.posX.vx = 0;
    frame.posX.vy = 0;
    frame.posX.vz = -frame.slot->offsetDistance;
    TransformVectorToInt16(&frame.rotMatrix, &frame.posX, &frame.posX.vx);
    frame.posX.vx += frame.slot->velA;
    frame.posX.vy += frame.slot->velB;
    frame.posX.vz += frame.slot->velC;
    /* Numeric shatter frame counter (0..3). */
    switch (frame.slot->frameCounter) {
    case 0:
        frame.flashLevel = frame.slot->flashLevel >> 1;
        break;
    case 1:
    case 2:
        frame.flashLevel = frame.slot->flashLevel;
        break;
    case 3:
        frame.flashLevel = frame.slot->flashLevel >> 1;
        break;
    default:
        frame.flashLevel = 0;
    }
    BattleFx_InstallBillboardMatrix(&frame.posX, (short)frame.flashLevel, 0);
    frame.drawModel = (BattleFxModelDraw *)Gfx_GetPsxScratchpadPtr(0);
    frame.drawModel->modelGroup = Gfx_ModelTableGetRenderObject(0, g_BattleMagicDeBarrierLoadedResTable);
    frame.drawModel->flags = 0x88;
    frame.drawModel->uvScroll = 0;
    frame.drawModel->fadeLevel = 0;
    frame.drawModel->stateFlags = 0;
    frame.drawModel->texturePageBits = 0;
    g_BattleFxActiveDrawListPtr = BattleFx_SubmitModelDraw((BattleFxModelDraw *)frame.drawModel, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleFxActiveDrawListPtr);
    if (frame.slot->frameCounter >= 3) {
        frame.slot->ownerSlot = BATTLE_TASK_FREE;
    }
    if (g_BattleIsPaused != 0) {
        return;
    }
    if (frame.slot->frameCounter == 1) {
        BattleFx_StartScreenFlashRamp(1);
    }
    if (frame.slot->frameCounter == 2) {
        BattleFx_FadeOutScreenFlashRamp(1);
    }
    (frame.slot->frameCounter)++;
}
} /* extern "C" */
