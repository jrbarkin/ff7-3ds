// src/ff7/src/battle/battle_fx_magic_ice3.cpp
/* Magic Effect [32]: Ice3 (Japanese: ブリザガ Blizzaga, dev tag: "MAGIC/BRIZAG" / Brizag) */
// Original: unknown (no retail __FILE__ path names this TU)
// Contents: Blizzaga (Brizag) magic effect: single-target and group ice shatter models with
//   fragment motion, converging models and a spiral ribbon, driven by target timelines.
/* C++ TU (retail .cpp); extern "C" keeps C symbol linkage. */
#include "lib/enums/sound.h"
#include "ff7/types/battle.h"
#include "ff7/types/battle_magic.h"
#include "ff7/battle_tasks.h"
#include "lib/types/graphics.h"
#include "ff7/api/battle.h"
#include "lib/api/graphics.h"
#include "ff7/api/menu.h"
#include "ff7/camera_script.h"
#include <string.h>
#include <stdlib.h>
#include "lib/codegen.h"
extern "C" {

/* Loads and registers resources for Blizzaga (Brizag). */
// FUNCTION: FF7 0x0057b630
void __cdecl BattleFx_MagicLoadResIce3(void)
{
    GfxModelTableBank *parentScene;
    GfxResourceRequest reqBuffer;
    int kind;
    char resPathBuf[200];
    GfxResourceRequest *pRequest;
    int resourceDefsWord;

    if (g_pBattle3dScene != 0 && g_BattleMagicIce3LoadedResTable == 0) {
        kind = 2;
        resourceDefsWord = (int)&g_BattleMagicIce3ResourceDefs;
        parentScene = (GfxModelTableBank *)(g_pBattle3dScene->modelTableBank);
        pRequest = &reqBuffer;
        Gfx_InitResourceRequest(pRequest);
        pRequest->groupTag = 0;
        // STRING: FF7 0x008affa4
        pRequest->resourcePath = BattleFx_BuildResourcePath("magic/brizag", resPathBuf);
        Gfx_LoadModelTableIfAbsent(kind, resourceDefsWord, pRequest, &g_BattleMagicIce3LoadedResTable, parentScene);
    }
}

#pragma intrinsic(memset)
#pragma intrinsic(memcpy)

// clang-format off
// GLOBAL: FF7 0x008ade10
unsigned char g_BattleMagicIce3MeshDesc[5672] EXE_DATA;
// GLOBAL: FF7 0x008af438
int g_BattleMagicIce3ResourceDefs = 0x001900B1;
int g_BattleMagicIce3ResourceDefsHeadPtr[1] = {
    (int)((char *)&g_BattleFxMagicIce3ResourceNames + 0x4)
};
// GLOBAL: FF7 0x008af440
int g_BattleMagicIce3ResourceDefsDataTail[8] EXE_DATA = {
    0x0, 0x0, 0x0, 0, (int)((char *)&g_BattleFxMagicIce3ResourceNames + 0x14), 0x0,
    0x0, 0x0
};
// Ribbon colours (R, G, B, 0): the spiral ribbon reads four consecutive colours starting at the
// index in its task slot.
// GLOBAL: FF7 0x008af460
int g_BattleMagicIce3ColorTable[32] EXE_DATA;
// 18 ribbons: BattleFx_MagicIce3GroupTimelineTask starts each at its spawn frame.
// GLOBAL: FF7 0x008af4e0
BattleMagicIce3Keyframe g_BattleMagicIce3KeyframeTable[18] EXE_DATA;
// GLOBAL: FF7 0x008af720
short g_BattleMagicIce3SineTable[1030] EXE_DATA;
unsigned char g_rawData_008aff2c[4] = {0x00, 0x0c, 0x00, 0x04};
// GLOBAL: FF7 0x008aff30
struct BattleMagicIce3CoordOffsets1 g_BattleMagicIce3CoordOffsets1 EXE_DATA;
// GLOBAL: FF7 0x008aff40
unsigned char g_rawData_008aff40[8] EXE_DATA;
// GLOBAL: FF7 0x008aff48
short g_BattleMagicIce3FrameThresholds[2] = {1, 2};
unsigned char g_rawData_008aff4c[4] = {0x03, 0x00, 0x07, 0x00};
// GLOBAL: FF7 0x008aff50
struct BattleMagicIce3CoordOffsets1 g_BattleMagicIce3CoordOffsets2 EXE_DATA;
// GLOBAL: FF7 0x008aff60
struct BattleMagicIce3CoordOffsets3 g_BattleMagicIce3CoordOffsets3 EXE_DATA;
unsigned char g_rawData_008aff6c[4] = {0x80, 0xfe, 0x00, 0x00};
// GLOBAL: FF7 0x008aff70
unsigned char g_rawData_008aff70[8] EXE_DATA;
// GLOBAL: FF7 0x008aff78
short g_BattleMagicIce3OffsetDeltas[2] = {256, -256};
unsigned char g_rawData_008aff7c[4] = {0x00, 0x02, 0x00, 0x00};
// GLOBAL: FF7 0x008aff80
unsigned char g_BattleFxMagicIce3ResourceNames[36] EXE_DATA;
// One record per mesh triangle: its offset, spin and velocity while it flies apart.
// GLOBAL: FF7 0x00baf000
struct BattleMagicIce3Fragment g_BattleMagicIce3FragmentBuffer[256] = {0};
// GLOBAL: FF7 0x00bb0800
int g_BattleMagicIce3TargetMask = 0;
unsigned char g_bssPad_00bb0804[4] = {0};
// GLOBAL: FF7 0x00bb0808
BattleMagicBrizagPos g_BattleMagicIce3Centroid = {0};
// GLOBAL: FF7 0x00bb0810
struct GfxTableCursor *g_BattleMagicIce3LoadedResTable = 0;
// clang-format on

/* Entry point for the Blizzaga (Brizag) magic effect. */
// FUNCTION: FF7 0x0057b6c0
void __cdecl BattleFx_MagicEnterIce3(int targetMask, int actorIdx)
{
    BattleFx_MagicLoadResIce3();
    BattleFx_MagicBeginIce3(targetMask, actorIdx);
}

/* Initializes Blizzaga (Brizag) effect tasks and audio. */
// FUNCTION: FF7 0x0057b6da
void __cdecl BattleFx_MagicBeginIce3(int targetMask, int actorIdx)
{
    *(int *)&g_BattleFxDrawListBufferTaskSlotPtr = (int)BATTLE_NEW_TASK_SLOT(BattleFx_SelectDrawListBuffer);
    Battle_AllocateResourceSlot(BattleFx_MagicIce3SetupTask);
    g_BattleMagicIce3TargetMask = targetMask;
}

/* Sets up target centroid and spawns single or group tasks for Blizzaga. */
// FUNCTION: FF7 0x0057b712
void __cdecl BattleFx_MagicIce3SetupTask(void)
{
    int actorIdx;
    BattleFxMagicIce3Fragment *desc;
    int count, solo;
    BattleFxIce3Task *task;

    actorIdx = 0;
    for (count = 0; actorIdx < 10; actorIdx++) {
        if ((g_BattleMagicIce3TargetMask & 1 << actorIdx) != 0) {
            count++;
            if (count == 1) {
                solo = actorIdx;
            }
        }
    }
    task = (BattleFxIce3Task *)BATTLE_CURRENT_TASK_SLOT;
    task->ownerSlot = BATTLE_TASK_FREE;
    desc = (BattleFxMagicIce3Fragment *)Gfx_GetPsxScratchpadPtr(0);
    desc->dataBlock = (int)&g_BattleMagicIce3MeshDesc;
    desc->duration = 10;
    desc->distBias = 12;
    if (count == 1) {
        task = (BattleFxIce3Task *)BATTLE_NEW_TASK_SLOT(BattleFx_MagicIce3TargetTimelineTask);
        Battle_GetBoneWorldPos(solo, g_BattleActorRecords[solo].targetBone, &task->pos.x);
        task->radius = g_BattleActorRecords[solo].radius + 256;
        if (task->radius > 1644) {
            task->radius = 1644;
        }
        task->stageIndex = 0;
        task->isGroup = 0;
        BattleFx_MagicIce3InitSingleTargetShatterModel(desc);
        Battle_DispatchSfxOpcodeDirect(SOUND_SFX_PLAY_1, Battle_ComputePanForEntity(g_BattleMagicIce3TargetMask), 0x79);
    } else {
        task = (BattleFxIce3Task *)BATTLE_NEW_TASK_SLOT(BattleFx_MagicIce3GroupTimelineTask);
        Battle_GetActorMaskCentroid(g_BattleMagicIce3TargetMask, &task->pos.x);
        task->pos.y = 0xFB00;
        task->radius = 1792;
        g_BattleMagicIce3Centroid = task->pos;
        BattleFx_MagicIce3InitGroupShatterModel((BattleFxMagicIce3Fragment *)desc);
        Battle_DispatchSfxOpcodeDirect(SOUND_SFX_PLAY_CH2, Battle_ComputePanForEntity(g_BattleMagicIce3TargetMask), 0xA3);
    }
}

/* Initializes single-target ice shatter model for Blizzaga. */
// FUNCTION: FF7 0x0057b8ec
void __cdecl BattleFx_MagicIce3InitSingleTargetShatterModel(BattleFxMagicIce3Fragment *fragment)
{
    int cursor, dataBase;

    dataBase = fragment->dataBlock + 4;
    cursor = dataBase + *(int *)fragment->dataBlock;
    fragment->fragmentIndex = 0;
    cursor += 8;
    cursor = BattleFx_MagicIce3InitSingleTargetFragmentMotion(fragment, dataBase, cursor);
}

/* Initializes fragment motion vectors for single-target ice shatter. */
// FUNCTION: FF7 0x0057b938
int __cdecl BattleFx_MagicIce3InitSingleTargetFragmentMotion(BattleFxMagicIce3Fragment *fragment, int blockBase, int entryBlock)
{
    BattleFxIce3MotionOffsets *cursor;
    int vertSumX;
    int yTally;
    int vertexZ;
    BattleFxIce3FragmentMotion *pMotionVec;
    int i, bufIndex, rnd, ratio, distBias, numFragments;

    numFragments = *(int *)entryBlock;
    bufIndex = fragment->fragmentIndex;
    distBias = fragment->distBias;
    cursor = (BattleFxIce3MotionOffsets *)(entryBlock + 4);
    ratio = 0x49DA40 / fragment->duration;
    for (i = 0; i < numFragments; i++) {
        pMotionVec = (BattleFxIce3FragmentMotion *)(blockBase + cursor->blockOffset0);
        vertSumX = pMotionVec->vertSumX;
        yTally = pMotionVec->yTally;
        vertexZ = pMotionVec->vertexZ;
        pMotionVec = (BattleFxIce3FragmentMotion *)(blockBase + cursor->blockOffset1);
        vertSumX += pMotionVec->vertSumX;
        yTally += pMotionVec->yTally;
        vertexZ += pMotionVec->vertexZ;
        pMotionVec = (BattleFxIce3FragmentMotion *)(blockBase + cursor->blockOffset2);
        vertSumX += pMotionVec->vertSumX;
        yTally += pMotionVec->yTally;
        vertexZ += pMotionVec->vertexZ;
        vertSumX = vertSumX / 3;
        yTally = yTally / 3;
        vertexZ = vertexZ / 3;
        g_BattleMagicIce3FragmentBuffer[bufIndex].positionX = vertSumX;
        g_BattleMagicIce3FragmentBuffer[bufIndex].positionY = yTally;
        g_BattleMagicIce3FragmentBuffer[bufIndex].positionZ = vertexZ;
        yTally += 2200;
        yTally = yTally * yTally / ratio;
        g_BattleMagicIce3FragmentBuffer[bufIndex].yTally = yTally;
        g_BattleMagicIce3FragmentBuffer[bufIndex].fadeCounter = 0;
        g_BattleMagicIce3FragmentBuffer[bufIndex].rotationZ = 0;
        g_BattleMagicIce3FragmentBuffer[bufIndex].rotationY = 0;
        g_BattleMagicIce3FragmentBuffer[bufIndex].rotationX = 0;
        rnd = rand();
        if ((rnd & 0x800) != 0) {
            g_BattleMagicIce3FragmentBuffer[bufIndex].velocityX = (rnd & 7) * 12;
        } else {
            g_BattleMagicIce3FragmentBuffer[bufIndex].velocityX = -((rnd & 7) * 12);
        }
        g_BattleMagicIce3FragmentBuffer[bufIndex].velocityY = 0;
        if ((rnd & 0x204080) != 0) {
            g_BattleMagicIce3FragmentBuffer[bufIndex].velocityZ = (rnd >> 3 & 7) * 12;
        } else {
            g_BattleMagicIce3FragmentBuffer[bufIndex].velocityZ = -((rnd >> 3 & 7) * 12);
        }
        g_BattleMagicIce3FragmentBuffer[bufIndex].accelerationY = -((yTally + distBias) * ((rnd & 3) + 2));
        bufIndex++;
        cursor++;
    }
    fragment->fragmentIndex = bufIndex;
    return (int)cursor;
}

/* Initializes group ice shatter model for Blizzaga. */
// FUNCTION: FF7 0x0057bbd6
void __cdecl BattleFx_MagicIce3InitGroupShatterModel(BattleFxMagicIce3Fragment *fragment)
{
    int cursor, dataBase;

    dataBase = fragment->dataBlock + 4;
    cursor = dataBase + *(int *)fragment->dataBlock;
    fragment->fragmentIndex = 0;
    cursor += 8;
    cursor = BattleFx_MagicIce3InitFragmentMotionFromNormals(fragment, dataBase, cursor);
}

/* Initializes group fragment motion vectors from face normals. */
// FUNCTION: FF7 0x0057bc22
int __cdecl BattleFx_MagicIce3InitFragmentMotionFromNormals(BattleFxMagicIce3Fragment *fragment, int blockBase, int entryBlock)
{
    BattleFxIce3NormalOffsets *entryPtr;
    Vec3sPacked *pointA;
    int faceIdx;
    Vec3sPacked *vertBPtr;
    int bufIdx;
    Vec3sPacked *pointerC;
    int rnd, numTris;

    numTris = *(int *)entryBlock;
    bufIdx = fragment->fragmentIndex;
    entryPtr = (BattleFxIce3NormalOffsets *)(entryBlock + 4);
    for (faceIdx = 0; faceIdx < numTris; faceIdx++) {
        pointA = (Vec3sPacked *)(blockBase + entryPtr->vertexAOffset);
        vertBPtr = (Vec3sPacked *)(blockBase + entryPtr->vertexBOffset);
        pointerC = (Vec3sPacked *)(blockBase + entryPtr->vertexCOffset);
        fragment->edgeBcX = vertBPtr->vx - pointerC->vx;
        fragment->edgeBcY = vertBPtr->vy - pointerC->vy;
        fragment->edgeBcZ = vertBPtr->vz - pointerC->vz;
        fragment->edgeAbX = pointA->vx - vertBPtr->vx;
        fragment->edgeAbY = pointA->vy - vertBPtr->vy;
        fragment->edgeAbZ = pointA->vz - vertBPtr->vz;
        CrossProductFixed12(&fragment->edgeBc, &fragment->edgeAb, &fragment->normal);
        NormalizeVectorFixed(&fragment->normalX, &fragment->normalX);
        g_BattleMagicIce3FragmentBuffer[bufIdx].positionZ = 0;
        g_BattleMagicIce3FragmentBuffer[bufIdx].positionY = 0;
        g_BattleMagicIce3FragmentBuffer[bufIdx].positionX = 0;
        if (faceIdx < 128) {
            fragment->normalX = -fragment->normalX;
            fragment->normalY = -fragment->normalY;
            fragment->normalZ = -fragment->normalZ;
        }
        rnd = rand() % 120 + 280;
        g_BattleMagicIce3FragmentBuffer[bufIdx].rotationX = fragment->normalX * rnd >> 12;
        g_BattleMagicIce3FragmentBuffer[bufIdx].rotationY = fragment->normalY * rnd >> 12;
        g_BattleMagicIce3FragmentBuffer[bufIdx].rotationZ = fragment->normalZ * rnd >> 12;
        rnd = rand() % 12 + 9;
        g_BattleMagicIce3FragmentBuffer[bufIdx].velocityX = fragment->normalX * rnd >> 12;
        g_BattleMagicIce3FragmentBuffer[bufIdx].velocityY = fragment->normalY * rnd >> 12;
        g_BattleMagicIce3FragmentBuffer[bufIdx].velocityZ = fragment->normalZ * rnd >> 12;
        bufIdx++;
        entryPtr++;
    }
    fragment->fragmentIndex = bufIdx;
    return (int)entryPtr;
}

/* Main timeline task controlling target ice formation and shatter events. */
// FUNCTION: FF7 0x0057becd
void __cdecl BattleFx_MagicIce3TargetTimelineTask(void)
{
    int clampedRatio, loop, wave;
    BattleFxMagicIce3Target *selfPtr;
    BattleFxIce3Target *child;
    int scaled;

    if (g_BattleIsPaused != 0) {
        return;
    }
    selfPtr = (BattleFxMagicIce3Target *)BATTLE_CURRENT_TASK_SLOT;
    wave = selfPtr->index;
    if (selfPtr->step == g_BattleMagicIce3FrameThresholds[wave] && wave < 6) {
        clampedRatio = selfPtr->ratio;
        if (clampedRatio > 1000) {
            clampedRatio = 0x3E8;
        }
        scaled = (clampedRatio << 12) / 1250;
        for (loop = 0; loop < 6; loop++) {
            if (wave < 3) {
                child = (BattleFxIce3Target *)BATTLE_NEW_TASK_SLOT(BattleFx_MagicIce3ConvergingFadeModelTask);
                child->duration = rand() % 2000 + 4000;
                child->stepDivisor = (&g_BattleMagicIce3CoordOffsets2.values)[wave] + (child->duration & 3);
                child->stepSize = child->duration / child->stepDivisor;
            } else {
                child = (BattleFxIce3Target *)BATTLE_NEW_TASK_SLOT(BattleFx_MagicIce3ConvergingModelTask);
                child->duration = rand() % 2000 + 4000;
                child->stepSize = child->duration / ((&g_BattleMagicIce3CoordOffsets2.values)[wave] + (child->duration & 3));
                child->stepDivisor = 24 - g_BattleMagicIce3FrameThresholds[wave];
            }
            child->pos = selfPtr->pos;
            child->angleX = (&g_BattleMagicIce3SineTable[0x404])[loop] + (&g_BattleMagicIce3CoordOffsets3.values)[wave];
            child->angleY = (&g_BattleMagicIce3CoordOffsets1.values)[loop] + g_BattleMagicIce3OffsetDeltas[wave];
            child->ratio = scaled;
        }
        wave++;
        selfPtr->index = wave;
    }
    if (selfPtr->step == 24) {
        BattleFx_StartScreenFlashRamp(1);
    } else if (selfPtr->step == 26) {
        BattleFx_FadeOutScreenFlashRamp(4);
        if (selfPtr->active != 0) {
            child = (BattleFxIce3Target *)BATTLE_NEW_TASK_SLOT(BattleFx_MagicIce3GroupShatterModelTask);
        } else {
            child = (BattleFxIce3Target *)BATTLE_NEW_TASK_SLOT(BattleFx_MagicIce3SingleTargetShatterModelTask);
        }
        child->pos = selfPtr->pos;
        child->ratio = (selfPtr->ratio << 12) / 1000;
        selfPtr->ownerSlot = BATTLE_TASK_FREE;
    }
    if (selfPtr->active == 0) {
        if (selfPtr->step < 10) {
            g_BattleFxTimelineState.channel2 = 0;
            g_BattleFxTimelineState.channel1 = g_BattleFxTimelineState.channel2;
            g_BattleFxTimelineState.red = g_BattleFxTimelineState.channel1;
            g_BattleFxTimelineState.startValue = selfPtr->step * 204;
        } else {
            g_BattleFxTimelineState.startValue = 0x800;
        }
    }
    (selfPtr->step)++;
}

/* Animates single-target ice shatter model physics. */
// FUNCTION: FF7 0x0057c1dd
void __cdecl BattleFx_MagicIce3SingleTargetShatterModelTask(void)
{
#pragma pack(push, 1)
    /* Locals by stack slot: see FRAME UNION in lib/codegen.h. */
    union {
        unsigned char storage[76];
        SVECTOR rotX;
        struct { unsigned char pad_to_8[0x8]; BattleMagicIce3SingleShatter *slot; };
        struct { unsigned char pad_to_C[0xC]; BattleIce3Shatter *shatterBlock; };
        struct { unsigned char pad_to_10[0x10]; int targetIndex; };
        struct { unsigned char pad_to_14[0x14]; PsxMatrix rotMatrix; };
        struct { unsigned char pad_to_34[0x34]; BattleFxModelDraw *drawModel; };
        struct { unsigned char pad_to_38[0x38]; VECTOR scaleArg; };
        struct { unsigned char pad_to_48[0x48]; short fadeLevel; };
    } frame;
#pragma pack(pop)

    frame.slot = (BattleMagicIce3SingleShatter *)BATTLE_CURRENT_TASK_SLOT;
    SetDrawColorRGB(0, 0, 0);
    if (frame.slot->frame < 11) {
        frame.rotX.vx = 0;
        frame.rotX.vy = 0;
        frame.rotX.vz = 0;
        RotMatrixXYZ(&frame.rotX, &frame.rotMatrix);
        frame.rotMatrix.t[0] = frame.slot->pos.x;
        frame.rotMatrix.t[1] = frame.slot->pos.y;
        frame.rotMatrix.t[2] = frame.slot->pos.z;
        frame.scaleArg.vz = frame.slot->scale;
        frame.scaleArg.vy = frame.scaleArg.vz;
        frame.scaleArg.vx = frame.scaleArg.vy;
        ScaleMatrix(&frame.rotMatrix, &frame.scaleArg);
        MultiplyMatrix(&g_BattleCameraTransform, &frame.rotMatrix, &frame.rotMatrix);
        SetRotMatrix(&frame.rotMatrix);
        SetTransMatrix(&frame.rotMatrix);
        RefreshGlobalTransformState();
        if (frame.slot->frame < 8) {
            frame.fadeLevel = 4096 - (frame.slot->frame << 9);
            if (frame.fadeLevel < 0) {
                frame.fadeLevel = 0;
            }
        } else {
            frame.fadeLevel = 0;
        }
        frame.drawModel = (BattleFxModelDraw *)Gfx_GetPsxScratchpadPtr(0);
        frame.drawModel->modelGroup = Gfx_ModelTableGetRenderObject(1, g_BattleMagicIce3LoadedResTable);
        frame.drawModel->flags = 0x88;
        frame.drawModel->uvScroll = 0;
        frame.drawModel->fadeLevel = frame.fadeLevel;
        frame.drawModel->stateFlags = 0x20;
        frame.drawModel->texturePageBits = 0;
        g_BattleFxActiveDrawListPtr = BattleFx_SubmitModelDraw(frame.drawModel, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleFxActiveDrawListPtr);
    } else {
        frame.shatterBlock = (BattleIce3Shatter *)Gfx_GetPsxScratchpadPtr(0);
        frame.shatterBlock->meshDesc = (int)&g_BattleMagicIce3MeshDesc;
        frame.shatterBlock->drawList = g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED;
        frame.shatterBlock->otShift = 0xC;
        frame.shatterBlock->renderState = Gfx_GetPsxPacketScratchPtr();
        frame.shatterBlock->fadeStartFrame = 3;
        frame.shatterBlock->cameraMatrix = *(PsxMatrix *)&g_BattleCameraTransform;
        frame.shatterBlock->scaleZ = frame.slot->scale;
        frame.shatterBlock->scaleY = frame.shatterBlock->scaleZ;
        frame.shatterBlock->scaleX = frame.shatterBlock->scaleY;
        frame.shatterBlock->base = frame.slot->pos.pair;
        g_BattleFxActiveDrawListPtr = BattleFx_MagicIce3DrawSingleTargetShatterModel(frame.shatterBlock, frame.slot->frame - 5);
    }
    if (frame.slot->frame >= 23) {
        frame.fadeLevel = 2048 - (frame.slot->frame - 23) * 204;
        if (frame.fadeLevel < 0) {
            frame.fadeLevel = 0;
        }
    } else {
        frame.fadeLevel = 2048;
    }
    if (frame.slot->frame >= 33) {
        frame.fadeLevel = 0;
        frame.slot->ownerSlot = BATTLE_TASK_FREE;
    }
    g_BattleFxTimelineState.startValue = frame.fadeLevel;
    if (g_BattleIsPaused != 0) {
        return;
    }
    if (frame.slot->frame == 15) {
        for (frame.targetIndex = 0; frame.targetIndex < 0xA; frame.targetIndex++) {
            if ((g_BattleMagicIce3TargetMask & 1 << frame.targetIndex) != 0) {
                Battle_PostActorHitOrHurtMessage(frame.targetIndex);
            }
        }
    }
    (frame.slot->frame)++;
}

/* Renders single-target ice shatter model. */
// FUNCTION: FF7 0x0057c4de
int __cdecl BattleFx_MagicIce3DrawSingleTargetShatterModel(BattleIce3Shatter *shatter, int threshold)
{
    int cursor, meshBase;

    meshBase = shatter->meshDesc + 4;
    cursor = meshBase + *(int *)shatter->meshDesc;
    shatter->highWordMask = *(int *)cursor & 0xFFFF0000;
    shatter->fragmentIndex = 0;
    cursor += 8;
    cursor = BattleFx_MagicIce3DrawSingleTargetShatterFragments(shatter, meshBase, cursor, threshold);
    return shatter->renderState;
}

/* Renders transformed fragment triangles for single-target ice shatter. */
// FUNCTION: FF7 0x0057c544
int __cdecl BattleFx_MagicIce3DrawSingleTargetShatterFragments(BattleIce3Shatter *shatter, int blockBase, int entryBlock, int threshold)
{
    int p; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    int shiftAmount8;
    BattleFxShatterEntry *readCurrent;
    int auxFadeStart;
    BattleEffectGouraudPrim *prim;
    int u;
    int entryIndex;
    int fragCurrent;
    int x; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    int shade;
    int numFragments;

    numFragments = *(int *)entryBlock;
    fragCurrent = shatter->fragmentIndex;
    shiftAmount8 = 14 - shatter->otShift;
    u = shatter->scaleX;
    auxFadeStart = shatter->fadeStartFrame;
    readCurrent = (BattleFxShatterEntry *)(entryBlock + 4);
    prim = (BattleEffectGouraudPrim *)shatter->renderState;
    for (entryIndex = 0; entryIndex < numFragments; entryIndex++, fragCurrent++, readCurrent++) {
        if (g_BattleMagicIce3FragmentBuffer[fragCurrent].fadeCounter >= auxFadeStart + 7) {
            continue;
        }
        shatter->velocity = g_BattleMagicIce3FragmentBuffer[fragCurrent].position;
        shatter->fragment0 = *(ShadowInt64Pair *)(blockBase + readCurrent->fragOffsetA);
        shatter->fragment0X -= shatter->velocityX;
        shatter->fragment0Y -= shatter->velocityY;
        shatter->fragment0Z -= shatter->velocityZ;
        shatter->fragment1 = *(ShadowInt64Pair *)(blockBase + readCurrent->fragOffsetB);
        shatter->fragment1X -= shatter->velocityX;
        shatter->fragment1Y -= shatter->velocityY;
        shatter->fragment1Z -= shatter->velocityZ;
        shatter->fragment2 = *(ShadowInt64Pair *)(blockBase + readCurrent->fragOffsetC);
        shatter->fragment2X -= shatter->velocityX;
        shatter->fragment2Y -= shatter->velocityY;
        shatter->fragment2Z -= shatter->velocityZ;
        shatter->matrix.t[0] = (shatter->velocityX * u >> 12) + shatter->baseX;
        shatter->matrix.t[1] = (shatter->velocityY * u >> 12) + shatter->baseY;
        shatter->matrix.t[2] = (shatter->velocityZ * u >> 12) + shatter->baseZ;
        if (g_BattleMagicIce3FragmentBuffer[fragCurrent].yTally < threshold) {
            shatter->matrix.t[1] += g_BattleMagicIce3FragmentBuffer[fragCurrent].velocityY;
            if (g_BattleIsPaused == 0) {
                g_BattleMagicIce3FragmentBuffer[fragCurrent].rotationX += g_BattleMagicIce3FragmentBuffer[fragCurrent].velocityX;
                g_BattleMagicIce3FragmentBuffer[fragCurrent].rotationZ += g_BattleMagicIce3FragmentBuffer[fragCurrent].velocityZ;
                g_BattleMagicIce3FragmentBuffer[fragCurrent].velocityY += g_BattleMagicIce3FragmentBuffer[fragCurrent].accelerationY;
                (g_BattleMagicIce3FragmentBuffer[fragCurrent].fadeCounter)++;
            }
        }
        BattleFx_MagicIce3BuildScaledEulerRotationMatrix((BattleFxEulerAngles16 *)&g_BattleMagicIce3FragmentBuffer[fragCurrent].rotationX, (BattleRotationMatrix *)shatter->matrix.m, (BattleFxFixedScaleVec *)&shatter->scaleX);
        MultiplyMatrix(&shatter->cameraMatrix, &shatter->matrix, &shatter->matrix);
        SetRotMatrix(&shatter->matrix);
        SetTransMatrix(&shatter->matrix);
        RefreshGlobalTransformState();
        StoreDeferredDrawArgs(&shatter->fragment0, &shatter->fragment1, &shatter->fragment2);
        ApplyDeferredDrawArgs();
        prim->tag = prim->tag & 0xFFFFFF | 0x6000000;
        prim->gpuCode = 0x30;
        if (g_BattleMagicIce3FragmentBuffer[fragCurrent].fadeCounter <= auxFadeStart) {
            shade = 0;
        } else {
            shade = (g_BattleMagicIce3FragmentBuffer[fragCurrent].fadeCounter - auxFadeStart) * 585;
        }
        Gfx_PsxStoreFrontFacing(&shatter->fragmentCount);
        if (shatter->fragmentCount > 0) {
            Gfx_ReadTransformOrderingDepth2(&shatter->orderingDepth);
            Gfx_ShadePsxTriVertexColors(&readCurrent->colorA, &readCurrent->colorB, &readCurrent->colorC, shade, (CVECTOR *)((int)prim + 4), (CVECTOR *)((int)prim + 0xC), (CVECTOR *)((int)prim + 0x14));
            prim->gpuCode = 0x32;
            Gfx_DrawPsxPrimitive(prim);
        }
    }
    shatter->fragmentIndex = fragCurrent;
    shatter->renderState = (int)prim;
    return (int)readCurrent;
}

/* Builds scaled Euler rotation matrix for ice fragments. */
// FUNCTION: FF7 0x0057ca12
void __cdecl BattleFx_MagicIce3BuildScaledEulerRotationMatrix(BattleFxEulerAngles16 *angles, BattleRotationMatrix *matrix, BattleFxFixedScaleVec *scaleVec)
{
    int workCosX, sinPitch, cosRotY, negSinY, cosRoll, sinZ, scaleA, scaleB, zScale;

    workCosX = BattleFx_MagicIce3CosineLookup(angles->angleX);
    cosRotY = BattleFx_MagicIce3CosineLookup(angles->angleY);
    cosRoll = BattleFx_MagicIce3CosineLookup(angles->angleZ);
    sinPitch = BattleFx_MagicIce3SineLookup(angles->angleX);
    negSinY = -BattleFx_MagicIce3SineLookup(angles->angleY);
    sinZ = BattleFx_MagicIce3SineLookup(angles->angleZ);
    scaleA = scaleVec->scaleX;
    scaleB = scaleVec->scaleY;
    zScale = scaleVec->scaleZ;
    matrix->m00 = (cosRoll * cosRotY >> 12) * scaleA >> 12;
    matrix->m10 = ((sinZ * workCosX >> 12) - ((cosRoll * negSinY >> 12) * sinPitch >> 12)) * scaleA >> 12;
    matrix->m20 = ((sinZ * sinPitch >> 12) + ((cosRoll * negSinY >> 12) * workCosX >> 12)) * scaleA >> 12;
    matrix->m01 = (-sinZ * cosRotY >> 12) * scaleB >> 12;
    matrix->m11 = ((cosRoll * workCosX >> 12) + ((sinZ * negSinY >> 12) * sinPitch >> 12)) * scaleB >> 12;
    matrix->m21 = ((cosRoll * sinPitch >> 12) - ((sinZ * negSinY >> 12) * workCosX >> 12)) * scaleB >> 12;
    matrix->m02 = -negSinY * zScale >> 12;
    matrix->m12 = (-cosRotY * sinPitch >> 12) * zScale >> 12;
    matrix->m22 = (cosRotY * workCosX >> 12) * zScale >> 12;
}

/* Computes trigonometric sine from table lookup for Blizzaga. */
// FUNCTION: FF7 0x0057cbca
int __cdecl BattleFx_MagicIce3SineLookup(int angle)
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
            local.value = g_BattleMagicIce3SineTable[angle];
        } else {
            local.value = g_BattleMagicIce3SineTable[0x800 - angle];
        }
        local.result = local.value;
    } else {
        if (angle < 0xC00) {
            local.neg = -g_BattleMagicIce3SineTable[angle - 2048];
        } else {
            local.neg = -g_BattleMagicIce3SineTable[0x1000 - angle];
        }
        local.result = local.neg;
    }
    return local.result;
}

/* Computes trigonometric cosine from table lookup for Blizzaga. */
// FUNCTION: FF7 0x0057cc58
int __cdecl BattleFx_MagicIce3CosineLookup(int angle)
{
    int value, res, tailValue;

    angle &= 0xFFF;
    if (angle < 0x800) {
        if (angle < 0x400) {
            value = g_BattleMagicIce3SineTable[0x400 - angle];
        } else {
            value = -g_BattleMagicIce3SineTable[angle - 1024];
        }
        res = value;
    } else {
        if (angle < 0xC00) {
            tailValue = -g_BattleMagicIce3SineTable[0xC00 - angle];
        } else {
            tailValue = g_BattleMagicIce3SineTable[angle - 3072];
        }
        res = tailValue;
    }
    return res;
}

/* Animates group ice shatter model physics. */
// FUNCTION: FF7 0x0057cce3
void __cdecl BattleFx_MagicIce3GroupShatterModelTask(void)
{
#pragma pack(push, 1)
    /* Locals by stack slot: see FRAME UNION in lib/codegen.h. */
    union {
        unsigned char storage[76];
        SVECTOR rotX;
        struct { unsigned char pad_to_8[0x8]; BattleMagicIce3GroupShatter *shatterSlot; };
        struct { unsigned char pad_to_C[0xC]; BattleFxMagicIce3ShatterDraw *shatterDraw; };
        struct { unsigned char pad_to_10[0x10]; int targetIndex; };
        struct { unsigned char pad_to_14[0x14]; PsxMatrix matrix; };
        struct { unsigned char pad_to_34[0x34]; BattleFxModelDraw *modelDraw; };
        struct { unsigned char pad_to_38[0x38]; VECTOR scaleX; };
        struct { unsigned char pad_to_48[0x48]; short fadeLevel; };
    } frame;
#pragma pack(pop)

    frame.shatterSlot = (BattleMagicIce3GroupShatter *)BATTLE_CURRENT_TASK_SLOT;
    SetDrawColorRGB(0, 0, 0);
    if (frame.shatterSlot->phase < 2) {
        frame.rotX.vx = 0;
        frame.rotX.vy = 0;
        frame.rotX.vz = 0;
        RotMatrixXYZ(&frame.rotX, &frame.matrix);
        frame.matrix.t[0] = frame.shatterSlot->pos.x;
        frame.matrix.t[1] = frame.shatterSlot->pos.y;
        frame.matrix.t[2] = frame.shatterSlot->pos.z;
        frame.scaleX.vz = frame.shatterSlot->scale;
        frame.scaleX.vy = frame.scaleX.vz;
        frame.scaleX.vx = frame.scaleX.vy;
        ScaleMatrix(&frame.matrix, &frame.scaleX);
        MultiplyMatrix(&g_BattleCameraTransform, &frame.matrix, &frame.matrix);
        SetRotMatrix(&frame.matrix);
        SetTransMatrix(&frame.matrix);
        if (frame.shatterSlot->phase < 2) {
            frame.fadeLevel = 4096 - (frame.shatterSlot->phase << 11);
            if (frame.fadeLevel < 0) {
                frame.fadeLevel = 0;
            }
        } else {
            frame.fadeLevel = 0;
        }
        frame.modelDraw = (BattleFxModelDraw *)Gfx_GetPsxScratchpadPtr(0);
        frame.modelDraw->modelGroup = Gfx_ModelTableGetRenderObject(1, g_BattleMagicIce3LoadedResTable);
        frame.modelDraw->flags = 0x88;
        frame.modelDraw->uvScroll = 0;
        frame.modelDraw->fadeLevel = frame.fadeLevel;
        frame.modelDraw->stateFlags = 0x20;
        frame.modelDraw->texturePageBits = 0;
        g_BattleFxActiveDrawListPtr = BattleFx_SubmitModelDraw(frame.modelDraw, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleFxActiveDrawListPtr);
    } else {
        RefreshGlobalTransformState();
        frame.shatterDraw = (BattleFxMagicIce3ShatterDraw *)Gfx_GetPsxScratchpadPtr(0);
        frame.shatterDraw->dataBlock = (int)&g_BattleMagicIce3MeshDesc;
        frame.shatterDraw->drawListHandle = g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED;
        frame.shatterDraw->otShift = 0xC;
        frame.shatterDraw->primitive = Gfx_GetPsxPacketScratchPtr();
        frame.shatterDraw->cameraMatrix = *(PsxMatrix *)&g_BattleCameraTransform;
        frame.shatterDraw->scaleZ = frame.shatterSlot->scale;
        frame.shatterDraw->scaleY = frame.shatterDraw->scaleZ;
        frame.shatterDraw->scaleX = frame.shatterDraw->scaleY;
        frame.shatterDraw->pos = frame.shatterSlot->pos.pair;
        g_BattleFxActiveDrawListPtr = BattleFx_MagicIce3DrawGroupShatterModel((BattleFxMagicIce3ShatterDraw *)frame.shatterDraw, frame.shatterSlot->phase - 2);
    }
    if (frame.shatterSlot->phase >= 23) {
        frame.fadeLevel = 2048 - (frame.shatterSlot->phase - 23) * 204;
        if (frame.fadeLevel < 0) {
            frame.fadeLevel = 0;
        }
    } else {
        frame.fadeLevel = 2048;
    }
    if (frame.shatterSlot->phase >= 34) {
        frame.fadeLevel = 0;
        frame.shatterSlot->ownerSlot = BATTLE_TASK_FREE;
    }
    g_BattleFxTimelineState.startValue = frame.fadeLevel;
    if (g_BattleIsPaused != 0) {
        return;
    }
    if (frame.shatterSlot->phase == 8) {
        for (frame.targetIndex = 0; frame.targetIndex < 0xA; frame.targetIndex++) {
            if ((g_BattleMagicIce3TargetMask & 1 << frame.targetIndex) != 0) {
                Battle_PostActorHitOrHurtMessage(frame.targetIndex);
            }
        }
    }
    (frame.shatterSlot->phase)++;
}

/* Renders group ice shatter model. */
// FUNCTION: FF7 0x0057cfd8
int __cdecl BattleFx_MagicIce3DrawGroupShatterModel(BattleFxMagicIce3ShatterDraw *shatter, int threshold)
{
    int cursor, meshBase;

    meshBase = shatter->dataBlock + 4;
    cursor = meshBase + *(int *)shatter->dataBlock;
    shatter->highWordMask = *(int *)cursor & 0xFFFF0000;
    shatter->fragIx = 0;
    shatter->matrix.m[2][2] = shatter->scaleX << 12 >> 12;
    shatter->matrix.m[1][1] = shatter->matrix.m[2][2];
    shatter->matrix.m[0][0] = shatter->matrix.m[1][1];
    shatter->matrix.m[2][1] = 0;
    shatter->matrix.m[2][0] = 0;
    shatter->matrix.m[1][2] = 0;
    shatter->matrix.m[1][0] = 0;
    shatter->matrix.m[0][2] = 0;
    shatter->matrix.m[0][1] = 0;
    shatter->matrix.t[0] = shatter->posX;
    shatter->matrix.t[1] = shatter->posY;
    shatter->matrix.t[2] = shatter->posZ;
    MultiplyMatrix(&shatter->cameraMatrix, &shatter->matrix, &shatter->matrix);
    SetRotMatrix(&shatter->matrix);
    SetTransMatrix(&shatter->matrix);
    RefreshGlobalTransformState();
    cursor += 8;
    cursor = BattleFx_MagicIce3DrawPsxGouraudFragmentTriangles(shatter, meshBase, cursor, threshold);
    return shatter->primitive;
}

/* Renders Gouraud-shaded fragment triangles for group ice shatter. */
// FUNCTION: FF7 0x0057d113
int __cdecl BattleFx_MagicIce3DrawPsxGouraudFragmentTriangles(BattleFxMagicIce3ShatterDraw *shatter, int blockBase, int entryBlock, int threshold)
{
    int shAmt;
    BattleFxShatterEntry *entryPtr;
    int bufferX;
    BattleShatterPrimitive *primitive;
    int bufY, bufZ, index, fragIx, shadeVal, numFragments;

    numFragments = *(int *)entryBlock;
    fragIx = shatter->fragIx;
    shAmt = 0xE - shatter->otShift;
    if (threshold <= 6) {
        shadeVal = 0;
    } else {
        shadeVal = threshold - 6 << 9;
    }
    entryPtr = (BattleFxShatterEntry *)(entryBlock + 4);
    primitive = (BattleShatterPrimitive *)shatter->primitive;
    for (index = 0; index < numFragments; index++, fragIx++, entryPtr++) {
        shatter->vertex0 = *(ShadowInt64Pair *)(blockBase + entryPtr->fragOffsetA);
        shatter->vertex1 = *(ShadowInt64Pair *)(blockBase + entryPtr->fragOffsetB);
        shatter->vertex2 = *(ShadowInt64Pair *)(blockBase + entryPtr->fragOffsetC);
        bufferX = g_BattleMagicIce3FragmentBuffer[fragIx].positionX;
        bufY = g_BattleMagicIce3FragmentBuffer[fragIx].positionY;
        bufZ = g_BattleMagicIce3FragmentBuffer[fragIx].positionZ;
        if (g_BattleIsPaused == 0) {
            g_BattleMagicIce3FragmentBuffer[fragIx].positionX += g_BattleMagicIce3FragmentBuffer[fragIx].rotationX;
            g_BattleMagicIce3FragmentBuffer[fragIx].positionY += g_BattleMagicIce3FragmentBuffer[fragIx].rotationY;
            g_BattleMagicIce3FragmentBuffer[fragIx].positionZ += g_BattleMagicIce3FragmentBuffer[fragIx].rotationZ;
            g_BattleMagicIce3FragmentBuffer[fragIx].rotationX -= g_BattleMagicIce3FragmentBuffer[fragIx].velocityX;
            g_BattleMagicIce3FragmentBuffer[fragIx].rotationY -= g_BattleMagicIce3FragmentBuffer[fragIx].velocityY;
            g_BattleMagicIce3FragmentBuffer[fragIx].rotationZ -= g_BattleMagicIce3FragmentBuffer[fragIx].velocityZ;
        }
        shatter->vertex0X += bufferX;
        shatter->vertex0Y += bufY;
        shatter->vertex0Z += bufZ;
        shatter->vertex1X += bufferX;
        shatter->vertex1Y += bufY;
        shatter->vertex1Z += bufZ;
        shatter->vertex2X += bufferX;
        shatter->vertex2Y += bufY;
        shatter->vertex2Z += bufZ;
        StoreDeferredDrawArgs(&shatter->vertex0, &shatter->vertex1, &shatter->vertex2);
        ApplyDeferredDrawArgs();
        Gfx_PsxStoreFrontFacing(&shatter->frontFacing);
        if (shatter->frontFacing > 0) {
            Gfx_ReadTransformOrderingDepth2(&shatter->orderingDepth);
            Gfx_ShadePsxTriVertexColors(&entryPtr->colorA, &entryPtr->colorB, &entryPtr->colorC, shadeVal, (CVECTOR *)((int)primitive + 4), (CVECTOR *)((int)primitive + 0xC), (CVECTOR *)((int)primitive + 0x14));
            primitive->tag = primitive->tag & 0xFFFFFF | 0x6000000;
            primitive->command = 0x32;
            Gfx_DrawPsxPrimitive(primitive);
        }
    }
    shatter->fragIx = fragIx;
    shatter->primitive = (int)primitive;
    return (int)entryPtr;
}

/* Animates converging ice model task for Blizzaga. */
// FUNCTION: FF7 0x0057d4ca
void __cdecl BattleFx_MagicIce3ConvergingModelTask(void)
{
#pragma pack(push, 1)
    /* Locals by stack slot: see FRAME UNION in lib/codegen.h. */
    union {
        unsigned char storage[112];
        SVECTOR rotX;
        struct { unsigned char pad_to_8[0x8]; BattleFxIce3ConvergingModelSlot *convergeSlot; };
        struct { unsigned char pad_to_C[0xC]; SVECTOR vecX; };
        struct { unsigned char pad_to_34[0x34]; int matrix; };
        struct { unsigned char pad_to_46[0x46]; VECTOR posX; };
        struct { unsigned char pad_to_5C[0x5C]; BattleFxModelDraw *modelDraw; };
        struct { unsigned char pad_to_60[0x60]; VECTOR scaleX; };
    } frame;
#pragma pack(pop)

    frame.convergeSlot = (BattleFxIce3ConvergingModelSlot *)BATTLE_CURRENT_TASK_SLOT;
    frame.rotX.vx = frame.convergeSlot->angleX;
    frame.rotX.vy = frame.convergeSlot->angleY;
    frame.rotX.vz = 0;
    RotMatrix(&frame.rotX, &frame.matrix);
    frame.vecX.vx = 0;
    frame.vecX.vy = -frame.convergeSlot->decay;
    frame.vecX.vz = 0;
    ApplyMatrixToSVectorInt32(&frame.matrix, &frame.vecX, &frame.posX);
    frame.posX.vx += frame.convergeSlot->centerX;
    frame.posX.vy += frame.convergeSlot->centerY;
    frame.posX.vz += frame.convergeSlot->centerZ;
    frame.scaleX.vz = frame.convergeSlot->scale;
    frame.scaleX.vy = frame.scaleX.vz;
    frame.scaleX.vx = frame.scaleX.vy;
    ScaleMatrix(&frame.matrix, &frame.scaleX);
    MultiplyMatrix(&g_BattleCameraTransform, &frame.matrix, &frame.matrix);
    SetRotMatrix(&frame.matrix);
    SetTransMatrix(&frame.matrix);
    frame.modelDraw = (BattleFxModelDraw *)Gfx_GetPsxScratchpadPtr(0);
    frame.modelDraw->modelGroup = Gfx_ModelTableGetRenderObject(0, g_BattleMagicIce3LoadedResTable);
    frame.modelDraw->flags = 8;
    frame.modelDraw->uvScroll = 0;
    frame.modelDraw->fadeLevel = 128;
    frame.modelDraw->stateFlags = 0x20;
    frame.modelDraw->texturePageBits = 0;
    g_BattleFxActiveDrawListPtr = BattleFx_SubmitModelDraw((BattleFxModelDraw *)frame.modelDraw, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleFxActiveDrawListPtr);
    if (frame.convergeSlot->frameCounter >= frame.convergeSlot->convergeStart) {
        frame.convergeSlot->ownerSlot = BATTLE_TASK_FREE;
    }
    if (g_BattleIsPaused != 0) {
        return;
    }
    frame.convergeSlot->decay -= frame.convergeSlot->decayStep;
    if (frame.convergeSlot->decay < 0) {
        frame.convergeSlot->decay = 0;
    }
    (frame.convergeSlot->frameCounter)++;
}

/* Animates converging and fading ice model task for Blizzaga. */
// FUNCTION: FF7 0x0057d696
void __cdecl BattleFx_MagicIce3ConvergingFadeModelTask(void)
{
#pragma pack(push, 1)
    /* Locals by stack slot: see FRAME UNION in lib/codegen.h. */
    union {
        unsigned char storage[112];
        SVECTOR rotX;
        struct { unsigned char pad_to_8[0x8]; BattleFxIce3ConvergingFadeModelSlot *convergeFadeSlot; };
        struct { unsigned char pad_to_C[0xC]; SVECTOR vecX; };
        struct { unsigned char pad_to_34[0x34]; int matrix; };
        struct { unsigned char pad_to_46[0x46]; VECTOR posX; };
        struct { unsigned char pad_to_5C[0x5C]; BattleFxModelDraw *modelDraw; };
        struct { unsigned char pad_to_60[0x60]; VECTOR scaleX; };
    } frame;
#pragma pack(pop)

    frame.convergeFadeSlot = (BattleFxIce3ConvergingFadeModelSlot *)BATTLE_CURRENT_TASK_SLOT;
    frame.rotX.vx = frame.convergeFadeSlot->angleX;
    frame.rotX.vy = frame.convergeFadeSlot->angleY;
    frame.rotX.vz = 0;
    RotMatrix(&frame.rotX, &frame.matrix);
    frame.vecX.vx = 0;
    frame.vecX.vy = -frame.convergeFadeSlot->decay;
    frame.vecX.vz = 0;
    ApplyMatrixToSVectorInt32(&frame.matrix, &frame.vecX, &frame.posX);
    frame.posX.vx += frame.convergeFadeSlot->centerX;
    frame.posX.vy += frame.convergeFadeSlot->centerY;
    frame.posX.vz += frame.convergeFadeSlot->centerZ;
    frame.scaleX.vz = frame.convergeFadeSlot->scale;
    frame.scaleX.vy = frame.scaleX.vz;
    frame.scaleX.vx = frame.scaleX.vy;
    ScaleMatrix(&frame.matrix, &frame.scaleX);
    MultiplyMatrix(&g_BattleCameraTransform, &frame.matrix, &frame.matrix);
    SetRotMatrix(&frame.matrix);
    SetTransMatrix(&frame.matrix);
    frame.modelDraw = (BattleFxModelDraw *)Gfx_GetPsxScratchpadPtr(0);
    frame.modelDraw->modelGroup = Gfx_ModelTableGetRenderObject(0, g_BattleMagicIce3LoadedResTable);
    frame.modelDraw->flags = 8;
    frame.modelDraw->uvScroll = 0;
    frame.modelDraw->fadeLevel = 128;
    frame.modelDraw->stateFlags = 0x20;
    frame.modelDraw->texturePageBits = 0;
    if (frame.convergeFadeSlot->frameCounter >= frame.convergeFadeSlot->fadeStart) {
        frame.modelDraw->fadeLevel -= (short)((frame.convergeFadeSlot->frameCounter - frame.convergeFadeSlot->fadeStart) * 21);
    }
    g_BattleFxActiveDrawListPtr = BattleFx_SubmitModelDraw((BattleFxModelDraw *)frame.modelDraw, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleFxActiveDrawListPtr);
    if (frame.convergeFadeSlot->frameCounter >= frame.convergeFadeSlot->fadeStart + 6) {
        frame.convergeFadeSlot->ownerSlot = BATTLE_TASK_FREE;
    }
    if (g_BattleIsPaused != 0) {
        return;
    }
    frame.convergeFadeSlot->decay -= frame.convergeFadeSlot->decayStep;
    if (frame.convergeFadeSlot->decay < 0) {
        frame.convergeFadeSlot->decay = 0;
    }
    (frame.convergeFadeSlot->frameCounter)++;
}

/* Group timeline task controlling multi-target Blizzaga sequence. */
// FUNCTION: FF7 0x0057d89b
void __cdecl BattleFx_MagicIce3GroupTimelineTask(void)
{
    BattleMagicIce3GroupSlot *targetPtr;
    BattleFxIce3GroupRecord *ribbon;
    int keyIdx;
    BattleFxIce3GroupTimeline *task;

    if (g_BattleIsPaused != 0) {
        return;
    }
    task = (BattleFxIce3GroupTimeline *)BATTLE_CURRENT_TASK_SLOT;
    if (task->frameCount < 4) {
        for (keyIdx = 0; keyIdx < 0x12; keyIdx++) {
            if (task->frameCount == g_BattleMagicIce3KeyframeTable[keyIdx].spawnFrame) {
                ribbon = (BattleFxIce3GroupRecord *)BATTLE_NEW_TASK_SLOT(BattleFx_MagicIce3SpiralRibbonTask);
                ribbon->params[0] = g_BattleMagicIce3KeyframeTable[keyIdx].words[0];
                ribbon->params[1] = g_BattleMagicIce3KeyframeTable[keyIdx].words[1];
                ribbon->params[2] = g_BattleMagicIce3KeyframeTable[keyIdx].words[2];
                ribbon->params[3] = g_BattleMagicIce3KeyframeTable[keyIdx].words[3];
                ribbon->params[4] = g_BattleMagicIce3KeyframeTable[keyIdx].words[4];
                ribbon->params[5] = g_BattleMagicIce3KeyframeTable[keyIdx].words[5];
                ribbon->params[6] = g_BattleMagicIce3KeyframeTable[keyIdx].words[6];
            }
        }
    }
    if (task->frameCount == 20) {
        targetPtr = (BattleMagicIce3GroupSlot *)BATTLE_NEW_TASK_SLOT(BattleFx_MagicIce3TargetTimelineTask);
        targetPtr->pos = task->pos;
        targetPtr->ratio = task->radius;
        targetPtr->isGroupTarget = 1;
        targetPtr->thresholdIndex = 0;
        Battle_DispatchSfxOpcodeDirect(SOUND_SFX_PLAY_CH1, Battle_ComputePanForEntity(g_BattleMagicIce3TargetMask), 0x79);
    }
    if (task->frameCount < 10) {
        g_BattleFxTimelineState.channel2 = 0;
        g_BattleFxTimelineState.channel1 = g_BattleFxTimelineState.channel2;
        g_BattleFxTimelineState.red = g_BattleFxTimelineState.channel1;
        g_BattleFxTimelineState.startValue = task->frameCount * 204;
    } else {
        g_BattleFxTimelineState.startValue = 0x800;
    }
    if (task->frameCount >= 50) {
        task->ownerSlot = BATTLE_TASK_FREE;
    }
    (task->frameCount)++;
}

/* Animates spiral ribbon trail task for Blizzaga. */
// FUNCTION: FF7 0x0057da93
void __cdecl BattleFx_MagicIce3SpiralRibbonTask(void)
{
#pragma pack(push, 1)
    /* Locals by stack slot: see FRAME UNION in lib/codegen.h. */
    union {
        unsigned char storage[116];
        struct { unsigned char pad_to_2[0x2]; short tmpProgress; };
        struct { unsigned char pad_to_4[0x4]; int nextProgress; };
        struct { unsigned char pad_to_8[0x8]; BattleFxIce3SpiralRibbonSlot *ribbonSlot; };
        struct { unsigned char pad_to_30[0x30]; int halfCount; };
        struct { unsigned char pad_to_34[0x34]; BattleFxIce3RibbonTail *ribbonTail; };
        struct { unsigned char pad_to_38[0x38]; int segmentCount; };
        struct { unsigned char pad_to_60[0x60]; int segmentIndex; };
        struct { unsigned char pad_to_64[0x64]; BattleFxIce3RibbonHead *ribbonHead; };
        struct { unsigned char pad_to_6C[0x6C]; BattleFxSpiralRibbon *ribbon; };
        struct { unsigned char pad_to_70[0x70]; int shadeLevel; };
    } frame;
#pragma pack(pop)

    frame.ribbonSlot = (BattleFxIce3SpiralRibbonSlot *)BATTLE_CURRENT_TASK_SLOT;
    frame.ribbon = (BattleFxSpiralRibbon *)Gfx_GetPsxScratchpadPtr(0);
    frame.ribbonHead = (BattleFxIce3RibbonHead *)Gfx_GetPsxPacketScratchPtr();
    frame.ribbon->outerAngleX = 0;
    frame.ribbon->outerAngleY = frame.ribbonSlot->angle;
    frame.ribbon->outerAngleZ = 0;
    RotMatrixXYZ(frame.ribbon, frame.ribbon->outerMatrix);
    frame.ribbon->outerTransX = g_BattleMagicIce3Centroid.x;
    frame.ribbon->outerTransY = frame.ribbonSlot->posY;
    frame.ribbon->outerTransZ = g_BattleMagicIce3Centroid.z;
    MultiplyMatrix(&g_BattleCameraTransform, frame.ribbon->outerMatrix, frame.ribbon->outerMatrix);
    frame.ribbon->innerAngleX = 0;
    frame.ribbon->innerAngleY = frame.ribbonSlot->segmentTwistY;
    frame.ribbon->innerAngleZ = 0;
    RotMatrixXYZ(&frame.ribbon->innerAngleX, frame.ribbon->innerMatrix);
    frame.ribbon->pos0X = frame.ribbonSlot->baseX;
    frame.ribbon->pos0Y = 0;
    frame.ribbon->pos0Z = 0;
    frame.ribbon->pos1X = frame.ribbonSlot->baseX - frame.ribbonSlot->offsetX - frame.ribbonSlot->offsetX;
    frame.ribbon->pos1Y = -frame.ribbonSlot->offsetY;
    frame.ribbon->pos1Z = 0;
    frame.ribbon->pos2X = frame.ribbonSlot->baseX - frame.ribbonSlot->offsetX;
    frame.ribbon->pos2Y = frame.ribbonSlot->offsetY;
    frame.ribbon->pos2Z = 0;
    frame.ribbon->colorBase = g_BattleMagicIce3ColorTable[frame.ribbonSlot->colorIndex];
    frame.ribbon->colorPrimary = (&g_BattleMagicIce3ColorTable[1])[frame.ribbonSlot->colorIndex];
    frame.ribbon->colorSecondary = (&g_BattleMagicIce3ColorTable[2])[frame.ribbonSlot->colorIndex];
    frame.ribbon->colorTertiary = (&g_BattleMagicIce3ColorTable[3])[frame.ribbonSlot->colorIndex];
    if (frame.ribbonSlot->frameCounter >= frame.ribbonSlot->startFrame) {
        frame.shadeLevel = 0x1000 / frame.ribbonSlot->duration * (frame.ribbonSlot->frameCounter - frame.ribbonSlot->startFrame);
        SetDrawColorRGB(0, 0, 0);
        Gfx_ShadePsxTriVertexColors((CVECTOR *)&frame.ribbon->colorBase, (CVECTOR *)&frame.ribbon->colorPrimary, (CVECTOR *)&frame.ribbon->colorSecondary, frame.shadeLevel, (CVECTOR *)&frame.ribbon->colorBase, (CVECTOR *)&frame.ribbon->colorPrimary, (CVECTOR *)&frame.ribbon->colorSecondary);
        Gfx_ShadePsxVertexColor((CVECTOR *)&frame.ribbon->colorTertiary, frame.shadeLevel, (CVECTOR *)&frame.ribbon->colorTertiary);
    } else if (frame.ribbonSlot->frameCounter < 6) {
        frame.shadeLevel = 0x1000 - frame.ribbonSlot->frameCounter * 682;
        SetDrawColorRGB(0, 0, 0);
        Gfx_ShadePsxTriVertexColors((CVECTOR *)&frame.ribbon->colorBase, (CVECTOR *)&frame.ribbon->colorPrimary, (CVECTOR *)&frame.ribbon->colorSecondary, frame.shadeLevel, (CVECTOR *)&frame.ribbon->colorBase, (CVECTOR *)&frame.ribbon->colorPrimary, (CVECTOR *)&frame.ribbon->colorSecondary);
        Gfx_ShadePsxVertexColor((CVECTOR *)&frame.ribbon->colorTertiary, frame.shadeLevel, (CVECTOR *)&frame.ribbon->colorTertiary);
    }
    *(PackedColorWord *)&frame.ribbon->primColorA = *(PackedColorWord *)&frame.ribbon->colorBase;
    *(PackedColorWord *)&frame.ribbon->primColorB = *(PackedColorWord *)&frame.ribbon->colorSecondary;
    frame.segmentCount = frame.ribbonSlot->progress;
    frame.halfCount = frame.segmentCount / 2;
    SetTransMatrix(frame.ribbon->outerMatrix);
    for (frame.segmentIndex = 0; frame.segmentIndex < frame.segmentCount; frame.segmentIndex++) {
        frame.ribbon->rotIn0 = frame.ribbon->pos0;
        SetRotMatrix(frame.ribbon->innerMatrix);
        Gfx_SetPendingVertexInput(&frame.ribbon->rotIn0);
        Gfx_RotatePendingVectorByInstalledMatrix();
        frame.ribbonTail = (BattleFxIce3RibbonTail *)(frame.ribbonHead + 1);
        frame.ribbon->rotIn1 = frame.ribbon->pos1;
        Gfx_ReadRotatedVector((GfxExecPosition *)&frame.ribbon->baseX);
        Gfx_SetPendingVertexInput(&frame.ribbon->rotIn1);
        Gfx_RotatePendingVectorByInstalledMatrix();
        frame.ribbon->pos0X = frame.ribbon->baseX;
        frame.ribbon->pos0Y = frame.ribbon->baseY;
        frame.ribbon->pos0Z = frame.ribbon->baseZ;
        frame.ribbon->rotIn2 = frame.ribbon->pos2;
        Gfx_ReadRotatedVector((GfxExecPosition *)&frame.ribbon->baseX);
        Gfx_SetPendingVertexInput(&frame.ribbon->rotIn2);
        Gfx_RotatePendingVectorByInstalledMatrix();
        frame.ribbon->pos1X = frame.ribbon->baseX;
        frame.ribbon->pos1Y = frame.ribbon->baseY;
        frame.ribbon->pos1Z = frame.ribbon->baseZ;
        Gfx_ReadRotatedVector((GfxExecPosition *)&frame.ribbon->baseX);
        frame.ribbon->pos2X = frame.ribbon->baseX;
        frame.ribbon->pos2Y = frame.ribbon->baseY;
        frame.ribbon->pos2Z = frame.ribbon->baseZ;
        SetRotMatrix(frame.ribbon->outerMatrix);
        RefreshGlobalTransformState();
        StoreDeferredDrawArgs(&frame.ribbon->rotIn0, &frame.ribbon->pos0, &frame.ribbon->pos2);
        ApplyDeferredDrawArgs();
        if (frame.segmentIndex < frame.halfCount) {
            frame.shadeLevel = (frame.segmentIndex + 1 << 12) / frame.halfCount;
        } else {
            frame.shadeLevel = (frame.segmentCount - frame.segmentIndex << 12) / frame.halfCount;
        }
        StoreDeferredDrawArgs(&frame.ribbon->rotIn1, &frame.ribbon->pos1, &frame.ribbon->rotIn2);
        ApplyDeferredDrawArgs();
        frame.ribbonHead->vertex2Xy = frame.ribbonTail->vertex0Xy;
        frame.ribbonHead->vertex3Xy = frame.ribbonTail->vertex1Xy;
        frame.ribbonHead->tag = frame.ribbonHead->tag & 0xFFFFFF | 0x8000000;
        frame.ribbonHead->code = 0x38;
        frame.ribbonTail->tag = frame.ribbonTail->tag & 0xFFFFFF | 0x8000000;
        frame.ribbonTail->code = 0x38;
        Gfx_ReadTransformOrderingDepth2(&frame.ribbon->projectedDepth);
        SetDrawColorRGB(frame.ribbon->primaryR, frame.ribbon->primaryG, frame.ribbon->primaryB);
        Gfx_SetPendingColorRgb((GfxPsxRgbColorIn *)&frame.ribbon->colorBase);
        Gfx_SetPendingShadeWeight(frame.shadeLevel);
        Gfx_ShadePendingColor();
        frame.ribbonHead->color0Cmd = frame.ribbon->primColorA | 0x3A000000;
        frame.ribbonHead->color2 = frame.ribbon->primColorB;
        frame.ribbonTail->color0Cmd = frame.ribbon->primColorB | 0x3A000000;
        frame.ribbonTail->color = frame.ribbon->primColorA;
        Gfx_ReadPendingColorRgb((GfxPsxRgbColorIn *)&frame.ribbon->primColorA);
        SetDrawColorRGB(frame.ribbon->tertiaryR, frame.ribbon->tertiaryG, frame.ribbon->tertiaryB);
        Gfx_SetPendingColorRgb((GfxPsxRgbColorIn *)&frame.ribbon->colorSecondary);
        Gfx_ShadePendingColor();
        frame.ribbonHead->color = frame.ribbon->primColorA;
        frame.ribbonTail->color3 = frame.ribbon->primColorA;
        Gfx_ReadPendingColorRgb((GfxPsxRgbColorIn *)&frame.ribbon->primColorB);
        frame.ribbonHead->color3 = frame.ribbon->primColorB;
        frame.ribbonTail->color1 = frame.ribbon->primColorB;
        Gfx_DrawPsxPrimitive(frame.ribbonHead);
        Gfx_DrawPsxPrimitive(frame.ribbonTail);
    }
    g_BattleFxActiveDrawListPtr = (int)frame.ribbonHead;
    if (frame.ribbonSlot->frameCounter >= frame.ribbonSlot->endFrame) {
        frame.ribbonSlot->ownerSlot = BATTLE_TASK_FREE;
    }
    if (g_BattleIsPaused != 0) {
        return;
    }
    if (frame.ribbonSlot->progress >= frame.ribbonSlot->progressLimit) {
        frame.ribbonSlot->angle += frame.ribbonSlot->angleStep;
    }
    frame.ribbonSlot->progress += frame.ribbonSlot->progressStep;
    if (frame.ribbonSlot->progress < 2) {
        frame.nextProgress = 2;
    } else {
        if (frame.ribbonSlot->progress > frame.ribbonSlot->progressLimit) {
            frame.tmpProgress = frame.ribbonSlot->progressLimit;
        } else {
            frame.tmpProgress = frame.ribbonSlot->progress;
        }
        frame.nextProgress = frame.tmpProgress;
    }
    frame.ribbonSlot->progress = *(short *)&frame.nextProgress;
    (frame.ribbonSlot->frameCounter)++;
}
} /* extern "C" */
