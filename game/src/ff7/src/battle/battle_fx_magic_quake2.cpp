// src/ff7/src/battle/battle_fx_magic_quake2.cpp
/* Magic Effect [37]: Quake2 (Japanese: クエイラ Quakera, dev tag: "MAGIC/QUEIR" / Queir) */
// Original: unknown (no retail __FILE__ path names this TU)
// Contents: Battle visual effect for the Queir magic: it builds exploding shard particles from a
//   mesh, then drives single-target or multi-target timeline tasks with shard bursts, shrinking and
//   growing models, and fading quads.

/* C++ TU (retail .cpp); extern "C" keeps C symbol linkage. */
#include "lib/enums/sound.h"
#include "ff7/battle_tasks.h"
#include "ff7/types/battle.h"
#include "lib/types/graphics.h"
#include "ff7/types/battle_magic.h"
#include <stdlib.h>
#include "ff7/camera_script.h"
#include <string.h>
#include "ff7/api/battle.h"
#include "lib/api/graphics.h"
#include "ff7/api/menu.h"
#include "lib/codegen.h"
extern "C" {

struct GfxPsxShortVertexSlot;
struct BattleRotationMatrix;
struct BattleFxEulerAngles16;
struct GfxPsxSpriteQuadState;
struct BattleFxModelDraw;

#pragma intrinsic(abs)

// clang-format off
// GLOBAL: FF7 0x008b1ea0
unsigned char g_BattleMagicQuake2MeshBurstPayload[2656] EXE_DATA;
// GLOBAL: FF7 0x008b2900
int g_BattleMagicQuake2ResourceDefs = 79929;
int g_BattleMagicQuake2ResourceDefsHeadPtr[1] = {
    (int)&g_BattleFxMagicQuake2ResourceNames[0x10]
};
// GLOBAL: FF7 0x008b2908
int g_BattleMagicQuake2ResourceDefsDataTail[54] EXE_DATA = {
    0x0, 0x0, 0x0, 0, (int)&g_BattleFxMagicQuake2ResourceNames[0x1c], 0x0,
    0x0, 0x0, 0, (int)&g_BattleFxMagicQuake2ResourceNames[0x28], 0x0, 0x0,
    0x0, 0, (int)&g_BattleFxMagicQuake2ResourceNames[0x34], 0x0, 0x0, 0x0,
    0, (int)&g_BattleFxMagicQuake2ResourceNames[0x40], 0x0, 0x0, 0x0, 0,
    (int)&g_BattleFxMagicQuake2ResourceNames[0x4c], 0x0, 0x0, 0x0, 0, (int)&g_BattleFxMagicQuake2ResourceNames[0x58],
    0x0, 0x0, 0x0, 0, (int)&g_BattleFxMagicQuake2ResourceNames[0x64], 0x0,
    0x0, 0x0, 0, (int)&g_BattleFxMagicQuake2ResourceNames[0x70], 0x0, 0x0,
    0x0, 0, (int)&g_BattleFxMagicQuake2ResourceNames[0x7c], 0x0, 0x0, 0x0,
    0, (int)&g_BattleFxMagicQuake2ResourceNames[0x88], 0x0, 0x0, 0x0, 0x0
};
// GLOBAL: FF7 0x008b29e0
short g_BattleMagicQueirSineTable[1025] EXE_DATA;
// GLOBAL: FF7 0x008b31e8
unsigned char g_BattleMagicQuake2SpriteDrawReq[8] EXE_DATA;
// GLOBAL: FF7 0x008b31f0
unsigned char g_BattleMagicQuake2ModelConfig[28] EXE_DATA;
// GLOBAL: FF7 0x008b3210
unsigned char g_BattleFxMagicQuake2ResourceNames[148] EXE_DATA;
// GLOBAL: FF7 0x00bb1460
struct BattleMagicQuake2Shard g_BattleMagicQuake2ShardRecords[96] = {0};
// GLOBAL: FF7 0x00bb1d60
int g_BattleMagicQuake2TargetMask = 0;
// GLOBAL: FF7 0x00bb1d64
struct GfxTableCursor *g_BattleMagicQuake2LoadedResTable = 0;
// clang-format on

#pragma intrinsic(memset)
#pragma intrinsic(memcpy)


/*
 * Loads resources for the Queir magic effect.
 */
// FUNCTION: FF7 0x00585330
void __cdecl BattleFx_MagicLoadResQuake2(void)
{
    GfxResourceRequest requestData;
    GfxModelTableBank *context;
    int defCount;
    char pathBuffer[200];
    GfxResourceRequest *resourceRequest;
    int resultDefRecs;

    if (g_pBattle3dScene != 0 && g_BattleMagicQuake2LoadedResTable == 0) {
        defCount = 11;
        resultDefRecs = (int)&g_BattleMagicQuake2ResourceDefs;
        context = (GfxModelTableBank *)(g_pBattle3dScene->modelTableBank);
        resourceRequest = &requestData;
        Gfx_InitResourceRequest(resourceRequest);
        resourceRequest->groupTag = 0;
        // STRING: FF7 0x008b32a4
        resourceRequest->resourcePath = BattleFx_BuildResourcePath("magic/queir", pathBuffer);
        Gfx_LoadModelTableIfAbsent(defCount, resultDefRecs, resourceRequest, &g_BattleMagicQuake2LoadedResTable, context);
    }
}

/*
 * Entry point for the Queir magic effect.
 */
// FUNCTION: FF7 0x005853c0
void __cdecl BattleFx_MagicEnterQuake2(int targetMask, int actorIdx)
{
    BattleFx_MagicLoadResQuake2();
    BattleFx_MagicBeginQuake2(targetMask, actorIdx);
}

/*
 * Initializes Queir effect and schedules timeline selection task.
 */
// FUNCTION: FF7 0x005853da
void __cdecl BattleFx_MagicBeginQuake2(int targetMask, int actorIdx)
{
    *(int *)&g_BattleFxDrawListBufferTaskSlotPtr = (int)BATTLE_NEW_TASK_SLOT(BattleFx_SelectDrawListBuffer);
    Battle_AllocateResourceSlot(BattleFx_MagicQuake2SelectTimelineTask);
    g_BattleMagicQuake2TargetMask = targetMask;
}

/*
 * Selects single- or multi-target Queir timeline task.
 */
// FUNCTION: FF7 0x00585412
void __cdecl BattleFx_MagicQuake2SelectTimelineTask(void)
{
    BattleFxQuake2ShardBurst *shards;
    int idx;
    int targetCount;
    BattleFxQuake2SelectTask *task;
    int firstTarget;

    idx = 0;
    for (targetCount = 0; idx < 10; idx++) {
        if ((g_BattleMagicQuake2TargetMask & 1 << idx) != 0) {
            targetCount++;
            if (targetCount == 1) {
                firstTarget = idx;
            }
        }
    }
    task = (BattleFxQuake2SelectTask *)BATTLE_CURRENT_TASK_SLOT;
    task->ownerSlot = BATTLE_TASK_FREE;
    if (targetCount == 1) {
        task = (BattleFxQuake2SelectTask *)BATTLE_NEW_TASK_SLOT(BattleFx_MagicQuake2SingleTargetTimelineTask);
        task->phase = 0;
        Battle_GetBoneWorldPos(firstTarget, g_BattleActorRecords[firstTarget].targetBone, &task->posX);
        task->originY = 0;
        task->size = g_BattleActorRecords[firstTarget].radius + 224;
        if (task->size > 1900) {
            task->size = 1900;
        }
        Battle_DispatchSfxOpcodeDirect(SOUND_SFX_PLAY_1, Battle_ComputePanForEntity(g_BattleMagicQuake2TargetMask), 0x40);
    } else {
        task = (BattleFxQuake2SelectTask *)BATTLE_NEW_TASK_SLOT(BattleFx_MagicQuake2MultiTargetTimelineTask);
        task->phase = 0;
        Battle_GetActorMaskCentroid(g_BattleMagicQuake2TargetMask, &task->posX);
        task->size = 1120;
        shards = (BattleFxQuake2ShardBurst *)Gfx_GetPsxScratchpadPtr(0);
        shards->meshPayload = (int)&g_BattleMagicQuake2MeshBurstPayload;
        BattleFx_MagicQuake2BuildShardRecords(shards);
        Battle_DispatchSfxOpcodeDirect(SOUND_SFX_PLAY_1, Battle_ComputePanForEntity(g_BattleMagicQuake2TargetMask), 0xD4);
    }
}

/*
 * Builds triangle and quad shard records for Queir mesh.
 */
// FUNCTION: FF7 0x005855b7
void __cdecl BattleFx_MagicQuake2BuildShardRecords(BattleFxQuake2ShardBurst *burst)
{
    int meshBase;
    BattleFxQuake2ShardRecord *records;

    meshBase = burst->meshPayload + 4;
    records = (BattleFxQuake2ShardRecord *)(meshBase + *(int *)burst->meshPayload);
    burst->shardIndex = 0;
    records = (BattleFxQuake2ShardRecord *)BattleFx_MagicQuake2BuildTriangleShardRecords(burst, meshBase, records);
    records = (BattleFxQuake2ShardRecord *)BattleFx_MagicQuake2BuildQuadShardRecords(burst, meshBase, records);
}

/*
 * Builds triangle shard particle records for Queir.
 */
// FUNCTION: FF7 0x00585611
int __cdecl BattleFx_MagicQuake2BuildTriangleShardRecords(BattleFxQuake2ShardBurst *burst, int meshBase, struct BattleFxQuake2ShardRecord *recordHeader)
{
    BattleFxQuake2ShardRecord *recordPtr;
    int sumX;
    int sumY;
    int shardIndex;
    int i;
    Vec3sPacked *vertex;
    int sumZ;
    int rnd;
    int normDivisor;
    int numTris;

    numTris = *(int *)recordHeader & 0xFFFF;
    shardIndex = burst->shardIndex;
    recordPtr = (BattleFxQuake2ShardRecord *)((char *)recordHeader + 4);
    normDivisor = 0x24B90;
    for (i = 0; i < numTris; i++) {
        vertex = (Vec3sPacked *)(meshBase + recordPtr->shardOffset0);
        sumX = vertex->vx;
        sumY = vertex->vy;
        sumZ = vertex->vz;
        vertex = (Vec3sPacked *)(meshBase + recordPtr->shardOffset1);
        sumX += vertex->vx;
        sumY += vertex->vy;
        sumZ += vertex->vz;
        vertex = (Vec3sPacked *)(meshBase + recordPtr->shardOffset2);
        sumX += vertex->vx;
        sumY += vertex->vy;
        sumZ += vertex->vz;
        sumX = sumX / 3;
        sumY = sumY / 3;
        sumZ = sumZ / 3;
        g_BattleMagicQuake2ShardRecords[shardIndex].positionX = sumX;
        g_BattleMagicQuake2ShardRecords[shardIndex].centroidY = sumY;
        g_BattleMagicQuake2ShardRecords[shardIndex].centroidZ = sumZ;
        sumY = (sumX * sumX + sumZ * sumZ) / normDivisor;
        g_BattleMagicQuake2ShardRecords[shardIndex].positionY = sumY;
        g_BattleMagicQuake2ShardRecords[shardIndex].fadeCounter = 0;
        g_BattleMagicQuake2ShardRecords[shardIndex].rotationZ = 0;
        g_BattleMagicQuake2ShardRecords[shardIndex].rotationY = 0;
        g_BattleMagicQuake2ShardRecords[shardIndex].rotationX = 0;
        rnd = rand();
        if ((rnd & 0x800) != 0) {
            g_BattleMagicQuake2ShardRecords[shardIndex].rotationSpeedX = (rnd & 7) << 4;
        } else {
            g_BattleMagicQuake2ShardRecords[shardIndex].rotationSpeedX = -((rnd & 7) << 4);
        }
        g_BattleMagicQuake2ShardRecords[shardIndex].offsetY = 0;
        if ((rnd & 0x204080) != 0) {
            g_BattleMagicQuake2ShardRecords[shardIndex].rotationSpeedZ = (rnd >> 3 & 7) << 4;
        } else {
            g_BattleMagicQuake2ShardRecords[shardIndex].rotationSpeedZ = -((rnd >> 3 & 7) << 4);
        }
        g_BattleMagicQuake2ShardRecords[shardIndex].fallSpeed = (28 - sumY) * ((rnd & 1) + 3);
        shardIndex++;
        recordPtr += 2;
    }
    burst->shardIndex = shardIndex;
    return (int)recordPtr;
}

/*
 * Builds quad shard particle records for Queir.
 */
// FUNCTION: FF7 0x005858a1
int __cdecl BattleFx_MagicQuake2BuildQuadShardRecords(BattleFxQuake2ShardBurst *burst, int base, struct BattleFxQuake2ShardRecord *recordList)
{
    BattleFxQuake2ShardRecord *recordPtr;
    int sumX;
    int sumY;
    int i;
    Vec3sPacked *entry;
    int sumZ;
    int numberRecords;
    int normFactor;
    int rnd;
    int dstIndex;

    numberRecords = *(int *)recordList & 0xFFFF;
    dstIndex = burst->shardIndex;
    recordPtr = (BattleFxQuake2ShardRecord *)((char *)recordList + 4);
    normFactor = 0x24B90;
    for (i = 0; i < numberRecords; i++) {
        entry = (Vec3sPacked *)(base + recordPtr->shardOffset0);
        sumX = entry->vx;
        sumY = entry->vy;
        sumZ = entry->vz;
        entry = (Vec3sPacked *)(base + recordPtr->shardOffset1);
        sumX += entry->vx;
        sumY += entry->vy;
        sumZ += entry->vz;
        entry = (Vec3sPacked *)(base + recordPtr->shardOffset2);
        sumX += entry->vx;
        sumY += entry->vy;
        sumZ += entry->vz;
        entry = (Vec3sPacked *)(base + recordPtr->shardOffset3);
        sumX += entry->vx;
        sumY += entry->vy;
        sumZ += entry->vz;
        sumX /= 4;
        sumY /= 4;
        sumZ /= 4;
        g_BattleMagicQuake2ShardRecords[dstIndex].positionX = sumX;
        g_BattleMagicQuake2ShardRecords[dstIndex].centroidY = sumY;
        g_BattleMagicQuake2ShardRecords[dstIndex].centroidZ = sumZ;
        sumY = (sumX * sumX + sumZ * sumZ) / normFactor;
        g_BattleMagicQuake2ShardRecords[dstIndex].positionY = sumY;
        g_BattleMagicQuake2ShardRecords[dstIndex].fadeCounter = 0;
        g_BattleMagicQuake2ShardRecords[dstIndex].rotationZ = 0;
        g_BattleMagicQuake2ShardRecords[dstIndex].rotationY = 0;
        g_BattleMagicQuake2ShardRecords[dstIndex].rotationX = 0;
        rnd = rand();
        if ((rnd & 0x800) != 0) {
            g_BattleMagicQuake2ShardRecords[dstIndex].rotationSpeedX = (rnd & 7) << 4;
        } else {
            g_BattleMagicQuake2ShardRecords[dstIndex].rotationSpeedX = -((rnd & 7) << 4);
        }
        g_BattleMagicQuake2ShardRecords[dstIndex].offsetY = 0;
        if ((rnd & 0x204080) != 0) {
            g_BattleMagicQuake2ShardRecords[dstIndex].rotationSpeedZ = (rnd >> 3 & 7) << 4;
        } else {
            g_BattleMagicQuake2ShardRecords[dstIndex].rotationSpeedZ = -((rnd >> 3 & 7) << 4);
        }
        g_BattleMagicQuake2ShardRecords[dstIndex].fallSpeed = (28 - sumY) * ((rnd & 1) + 3);
        dstIndex++;
        recordPtr = (BattleFxQuake2ShardRecord *)((char *)recordPtr + 0x14);
    }
    burst->shardIndex = dstIndex;
    return (int)recordPtr;
}

/*
 * Timeline task driving multi-target Queir effect.
 */
// FUNCTION: FF7 0x00585b73
void __cdecl BattleFx_MagicQuake2MultiTargetTimelineTask(void)
{
    BattleFxQuake2TimelineRecord *record;
    BattleFxQuake2TimelineTask *task;

    if (g_BattleIsPaused != 0) {
        return;
    }
    task = (BattleFxQuake2TimelineTask *)BATTLE_CURRENT_TASK_SLOT;
    /* Numeric timeline step index. */
    switch (task->phase) {
    case 0:
        if (task->frameCount < 1) {
            break;
        }
        (task->phase)++;
        record = (BattleFxQuake2TimelineRecord *)BATTLE_NEW_TASK_SLOT(BattleFx_MagicQuake2FadingModelTask);
        record->fadeStart = 23;
        *(Int64Pair *)&record->posX = *(Int64Pair *)&task->posX;
        record->spinAngleY = 0;
        record->baseAngleY = 0x100 /* 22.5 deg */;
        record->size = task->size << 1;
        record->sizeStep = 0;
        record->fadeLevel = 0;
        record->fadeStep = 186;
        record->isActive = 1;
        break;
    case 1:
        if (task->frameCount < 5) {
            break;
        }
        (task->phase)++;
        record = (BattleFxQuake2TimelineRecord *)BATTLE_NEW_TASK_SLOT(BattleFx_MagicQuake2FadingModelTask);
        record->fadeStart = 25;
        *(Int64Pair *)&record->posX = *(Int64Pair *)&task->posX;
        record->spinAngleY = 0;
        record->baseAngleY = 0x900 /* 202.5 deg */;
        record->size = task->size << 1;
        record->sizeStep = 0;
        record->fadeLevel = 0;
        record->fadeStep = 195;
        record->isActive = 1;
        break;
    case 2:
        if (task->frameCount < 10) {
            break;
        }
        (task->phase)++;
        record = (BattleFxQuake2TimelineRecord *)BATTLE_NEW_TASK_SLOT(BattleFx_MagicQuake2FadingModelTask);
        record->fadeStart = 26;
        *(Int64Pair *)&record->posX = *(Int64Pair *)&task->posX;
        record->spinAngleY = 0;
        record->baseAngleY = 0x100 /* 22.5 deg */;
        record->size = task->size;
        record->sizeStep = 0;
        record->fadeLevel = 0;
        record->fadeStep = 273;
        record->isActive = 1;
        break;
    case 3:
        if (task->frameCount < 14) {
            break;
        }
        (task->phase)++;
        record = (BattleFxQuake2TimelineRecord *)BATTLE_NEW_TASK_SLOT(BattleFx_MagicQuake2FadingModelTask);
        record->fadeStart = 27;
        *(Int64Pair *)&record->posX = *(Int64Pair *)&task->posX;
        record->spinAngleY = 0;
        record->baseAngleY = 0x900 /* 202.5 deg */;
        record->size = task->size;
        record->sizeStep = 0;
        record->fadeLevel = 0;
        record->fadeStep = 315;
        record->isActive = 1;
        break;
    case 4:
        if (task->frameCount < 20) {
            break;
        }
        (task->phase)++;
        record = (BattleFxQuake2TimelineRecord *)BATTLE_NEW_TASK_SLOT(BattleFx_MagicQuake2ShrinkingSquareTask);
        record->posX = task->posX + task->size;
        record->posY = 0;
        record->posZ = task->posZ + task->size - (task->size >> 2);
        break;
    case 5:
        if (task->frameCount < 26) {
            break;
        }
        (task->phase)++;
        record = (BattleFxQuake2TimelineRecord *)BATTLE_NEW_TASK_SLOT(BattleFx_MagicQuake2ShrinkingSquareTask);
        record->posX = task->posX - task->size - (task->size >> 2);
        record->posY = 0;
        record->posZ = task->posZ + task->size - (task->size >> 3);
        break;
    case 6:
        if (task->frameCount < 30) {
            break;
        }
        (task->phase)++;
        record = (BattleFxQuake2TimelineRecord *)BATTLE_NEW_TASK_SLOT(BattleFx_MagicQuake2ShrinkingSquareTask);
        record->posX = task->posX + (task->size >> 1);
        record->posY = 0;
        record->posZ = task->posZ - task->size - (task->size >> 3);
        break;
    case 7:
        (task->phase)++;
        record = (BattleFxQuake2TimelineRecord *)BATTLE_NEW_TASK_SLOT(BattleFx_MagicQuake2ShardBurstTask);
        *(Int64Pair *)&record->posX = *(Int64Pair *)&task->posX;
        record->size = 0;
        record->sizeStep = (task->size + 896) / 24;
    default:
        task->ownerSlot = BATTLE_TASK_FREE;
    }
    (task->frameCount)++;
}

#pragma pack(push, 1)

/*
 * Updates and animates exploding shard particles for Queir.
 */
// FUNCTION: FF7 0x0058608a
void __cdecl BattleFx_MagicQuake2ShardBurstTask(void)
{
    struct {
        short rotation[3];
        short pad;
        BattleFxQuake2BurstTask *slot;
        BattleFxDebrisParticle *output;
        int choice;
        int shardIndex;
        BattleFxQuake2Shard *buffer;
        int scale;
        PsxMatrix matrix;
        short pad2;
        BattleFxModelDraw *packet;
        int vector[3];
        int unused;
    } frame; /* Stack frame layout: see FRAME UNION in lib/codegen.h. */
    frame.slot = (BattleFxQuake2BurstTask *)BATTLE_CURRENT_TASK_SLOT;
    if (frame.slot->frame < 32) {
        frame.rotation[2] = 0;
        frame.rotation[1] = frame.rotation[2];
        frame.rotation[0] = frame.rotation[1];
        RotMatrixXYZ((void *)frame.rotation, &frame.matrix);
        frame.matrix.t[0] = frame.slot->posX;
        frame.matrix.t[1] = frame.slot->posY;
        frame.matrix.t[2] = frame.slot->posZ;
        frame.scale = (frame.slot->size << 12) / 1900;
        frame.scale = frame.scale < 0 ? 0 : frame.scale > 0x1000 ? 0x1000
                                                                 : frame.scale;
        if (frame.slot->frame < 24 && g_BattleIsPaused == 0)
            frame.slot->size += frame.slot->sizeStep;
        frame.vector[2] = frame.scale;
        frame.vector[1] = frame.vector[2];
        frame.vector[0] = frame.vector[1];
        ScaleMatrix(&frame.matrix, (void *)frame.vector);
        MultiplyMatrix(&g_BattleCameraTransform, &frame.matrix, &frame.matrix);
        SetRotMatrix(&frame.matrix);
        SetTransMatrix(&frame.matrix);
        frame.packet = (BattleFxModelDraw *)Gfx_GetPsxScratchpadPtr(0);
        frame.packet->modelGroup = Gfx_ModelTableGetRenderObject(8, g_BattleMagicQuake2LoadedResTable);
        frame.packet->flags = 0;
        frame.packet->uvScroll = 0;
        frame.packet->fadeLevel = 128;
        frame.packet->stateFlags = 0;
        frame.packet->texturePageBits = 0;
        g_BattleFxActiveDrawListPtr = BattleFx_SubmitModelDraw(frame.packet, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 12, g_BattleFxActiveDrawListPtr);
    } else {
        SetRotMatrix(&g_BattleCameraTransform);
        SetTransMatrix(&g_BattleCameraTransform);
        RefreshGlobalTransformState();
        Gfx_SetPsxPrimQuadState(9, 1, (GfxPsxSpriteQuadState *)(Gfx_ModelTableGetSpriteObject(4, g_BattleMagicQuake2LoadedResTable)));
        Gfx_SetPsxPrimQuadState(11, 1, (GfxPsxSpriteQuadState *)(Gfx_ModelTableGetSpriteObject(5, g_BattleMagicQuake2LoadedResTable)));
        Gfx_SetPsxPrimQuadState(9, 4, (GfxPsxSpriteQuadState *)(Gfx_ModelTableGetSpriteObject(9, g_BattleMagicQuake2LoadedResTable)));
        Gfx_SetPsxPrimQuadState(11, 4, (GfxPsxSpriteQuadState *)(Gfx_ModelTableGetSpriteObject(10, g_BattleMagicQuake2LoadedResTable)));
        frame.buffer = (BattleFxQuake2Shard *)Gfx_GetPsxScratchpadPtr(0);
        frame.buffer->meshBase = (int)&g_BattleMagicQuake2MeshBurstPayload;
        frame.buffer->orderingTable = g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED;
        frame.buffer->drawMode = 12;
        frame.buffer->primitive = Gfx_GetPsxPacketScratchPtr();
        frame.buffer->cameraMatrix = *(PsxMatrix *)(int *)&g_BattleCameraTransform;
        *(BattleSchedulePair *)&frame.buffer->burstPos = *(BattleSchedulePair *)&frame.slot->posX;
        g_BattleFxActiveDrawListPtr = BattleFx_MagicQuake2DrawShardMesh(frame.buffer, frame.slot->frame - 28);
    }
    if (frame.slot->frame >= 74)
        frame.slot->ownerSlot = -1;
    if (g_BattleIsPaused == 0) {
        if (frame.slot->frame == 32) {
            for (frame.scale = 0; frame.scale < 10; frame.scale++)
                if (g_BattleMagicQuake2TargetMask & (1 << frame.scale))
                    Battle_PostActorHitOrHurtMessage(frame.scale);
        }
        ++frame.slot->frame;
        if (frame.slot->frame < 24) {
            frame.choice = rand() % 4;
            for (frame.shardIndex = 0; frame.shardIndex < 4; frame.shardIndex++) {
                frame.output = (BattleFxDebrisParticle *)&g_BattleTaskSlotBuffer.mainSlots[Battle_AllocateResourceSlot(BattleFx_MagicQuake2FadingQuadParticleTask)];
                frame.scale = frame.slot->size;
                frame.output->posX = frame.slot->posX + rand() % (frame.scale * 2) - frame.scale;
                frame.output->position = frame.slot->posY - rand() % (frame.slot->size >> 3);
                frame.output->posZ = frame.slot->posZ + rand() % (frame.scale * 2) - frame.scale;
                frame.output->fadeWord = ((frame.choice + frame.shardIndex) & 3) << 5;
                frame.output->heightOffset = (rand() % 4) * 1365 + 2048;
                frame.output->velocity = frame.output->fadeWord + frame.slot->frame * 2 - 384;
                frame.output->acceleration = rand() % 12 + frame.slot->frame + 12;
                frame.output->fadeWord += 0x80;
            }
        }
    }
}
#pragma pack(pop)

/*
 * Submits triangle and quad shard meshes for drawing.
 */
// FUNCTION: FF7 0x0058651f
int __cdecl BattleFx_MagicQuake2DrawShardMesh(BattleFxQuake2Shard *shard, int threshold)
{
    int vertexBase;
    int triangleList;

    vertexBase = shard->meshBase + 4;
    triangleList = vertexBase + **(int **)shard;
    shard->flags = *(int *)triangleList & 0xFFFF0000;
    shard->recordIndex = 0;
    triangleList = BattleFx_MagicQuake2DrawShardTriangles(shard, (void *)vertexBase, triangleList, threshold);
    triangleList = BattleFx_MagicQuake2DrawShardQuads(shard, (void *)vertexBase, triangleList, threshold);
    return shard->primitive;
}

/*
 * Renders animated triangle shards for Queir mesh.
 */
// FUNCTION: FF7 0x00586597
int __cdecl BattleFx_MagicQuake2DrawShardTriangles(BattleFxQuake2Shard *shard, void *vertexBase, int triList, int threshold)
{
    int colorWord;
    int bias;
    BattleFxTexturedTriRecord *recordPointer;
    BattleFxShardTriPrim *primPointer;
    int fadeOffset;
    int index;
    int counter;
    int numTris;

    numTris = *(int *)triList & 0xFFFF;
    index = shard->recordIndex;
    fadeOffset = 0;
    bias = 0xE - shard->drawMode;
    colorWord = 0x24808080;
    recordPointer = (BattleFxTexturedTriRecord *)(triList + 4);
    primPointer = (BattleFxShardTriPrim *)(shard->primitive);
    for (counter = 0; counter < numTris; counter++, index++, recordPointer++) {
        if (g_BattleMagicQuake2ShardRecords[index].fadeCounter >= 7) {
            fadeOffset = (g_BattleMagicQuake2ShardRecords[index].fadeCounter - 7) * 394758;
            if (fadeOffset > 0x808080) {
                continue;
            }
        }
        *(Int64Pair *)&shard->baseX = *(Int64Pair *)&g_BattleMagicQuake2ShardRecords[index].positionX;
        *(Int64Pair *)&shard->point0X = *(Int64Pair *)((char *)vertexBase + recordPointer->vertexOffset0);
        shard->point0X -= shard->baseX;
        shard->point0Y -= shard->baseY;
        shard->point0Z -= shard->baseZ;
        *(Int64Pair *)&shard->point1X = *(Int64Pair *)((char *)vertexBase + recordPointer->vertexOffset1);
        shard->point1X -= shard->baseX;
        shard->point1Y -= shard->baseY;
        shard->point1Z -= shard->baseZ;
        *(Int64Pair *)&shard->point2X = *(Int64Pair *)((char *)vertexBase + recordPointer->vertexOffset2);
        shard->point2X -= shard->baseX;
        shard->point2Y -= shard->baseY;
        shard->point2Z -= shard->baseZ;
        shard->posX = shard->baseX;
        shard->posZ = shard->baseZ;
        if (g_BattleMagicQuake2ShardRecords[index].positionY < threshold) {
            shard->posY = shard->baseY + g_BattleMagicQuake2ShardRecords[index].offsetY;
            if (g_BattleIsPaused == 0) {
                g_BattleMagicQuake2ShardRecords[index].rotationX += g_BattleMagicQuake2ShardRecords[index].rotationSpeedX;
                g_BattleMagicQuake2ShardRecords[index].rotationZ += g_BattleMagicQuake2ShardRecords[index].rotationSpeedZ;
                g_BattleMagicQuake2ShardRecords[index].offsetY -= g_BattleMagicQuake2ShardRecords[index].fallSpeed;
                (g_BattleMagicQuake2ShardRecords[index].fadeCounter)++;
            }
        } else {
            shard->posY = shard->baseY;
        }
        BattleFx_MagicQuake2BuildRotationMatrix((BattleFxEulerAngles16 *)&g_BattleMagicQuake2ShardRecords[index].rotationX, &shard->rotation);
        MultiplyMatrix(&shard->cameraMatrix, &shard->rotation, &shard->rotation);
        ApplyMatrixToSVectorInt32(&shard->cameraMatrix, &shard->burstPos, &shard->offsetX);
        shard->posX += shard->offsetX;
        shard->posY += shard->offsetY;
        shard->posZ += shard->offsetZ;
        SetRotMatrix(&shard->rotation);
        SetTransMatrix(&shard->rotation);
        RefreshGlobalTransformState();
        StoreDeferredDrawArgs(&shard->point0X, &shard->point1X, &shard->point2X);
        ApplyDeferredDrawArgs();
        primPointer->tag = primPointer->tag & 0xFFFFFF | 0x7000000;
        primPointer->gpuCode = 0x24;
        if (g_BattleMagicQuake2ShardRecords[index].fadeCounter < 7) {
            primPointer->color = colorWord;
        } else {
            primPointer->color = colorWord - fadeOffset | 0x26000000;
        }
        primPointer->flags = recordPointer->uv1 | shard->flags;
        primPointer->uv0Clut = recordPointer->uv0Clut;
        primPointer->uv2 = recordPointer->uv2;
        Gfx_PsxStoreFrontFacing(&shard->frontFacing);
        if (shard->frontFacing > 0) {
            Gfx_ReadTransformOrderingDepth2(&shard->orderingDepth);
            Gfx_DrawPsxPrimitive(primPointer);
        }
    }
    shard->recordIndex = index;
    shard->primitive = (int)primPointer;
    return (int)recordPointer;
}

/*
 * Builds rotation matrix from three Euler angles for Queir shards.
 */
// FUNCTION: FF7 0x00586a8b
int __cdecl BattleFx_MagicQuake2BuildRotationMatrix(BattleFxEulerAngles16 *angles, BattleRotationMatrix *matrix)
{
    int cx;
    int cy;
    int sx;
    int cz;
    int sy;
    int sz;

    cx = BattleFx_MagicQuake2LookupCosine(angles->angleX);
    cy = BattleFx_MagicQuake2LookupCosine(angles->angleY);
    cz = BattleFx_MagicQuake2LookupCosine(angles->angleZ);
    sx = BattleFx_MagicQuake2LookupSine(angles->angleX);
    sy = -BattleFx_MagicQuake2LookupSine(angles->angleY);
    sz = BattleFx_MagicQuake2LookupSine(angles->angleZ);
    matrix->m00 = cz * cy >> 12;
    matrix->m10 = (sz * cx >> 12) - ((cz * sy >> 12) * sx >> 12);
    matrix->m20 = (sz * sx >> 12) + ((cz * sy >> 12) * cx >> 12);
    matrix->m01 = -sz * cy >> 12;
    matrix->m11 = (cz * cx >> 12) + ((sz * sy >> 12) * sx >> 12);
    matrix->m21 = (cz * sx >> 12) - ((sz * sy >> 12) * cx >> 12);
    matrix->m02 = -sy;
    matrix->m12 = -cy * sx >> 12;
    matrix->m22 = cy * cx >> 12;
    return (int)matrix;
}

/*
 * Sine table lookup helper with symmetry folding for Queir.
 */
// FUNCTION: FF7 0x00586bed
int __cdecl BattleFx_MagicQuake2LookupSine(int angle)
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
            local.value = g_BattleMagicQueirSineTable[angle];
        } else {
            local.value = g_BattleMagicQueirSineTable[0x800 - angle];
        }
        local.result = local.value;
    } else {
        if (angle < 0xC00) {
            local.neg = -g_BattleMagicQueirSineTable[angle - 2048];
        } else {
            local.neg = -g_BattleMagicQueirSineTable[0x1000 - angle];
        }
        local.result = local.neg;
    }
    return local.result;
}

/*
 * Cosine table lookup helper with symmetry folding for Queir.
 */
// FUNCTION: FF7 0x00586c7b
int __cdecl BattleFx_MagicQuake2LookupCosine(int angle)
{
    int sample;
    int res;
    int upperValue;

    angle &= 0xFFF;
    if (angle < 0x800) {
        if (angle < 0x400) {
            sample = g_BattleMagicQueirSineTable[0x400 - angle];
        } else {
            sample = -g_BattleMagicQueirSineTable[angle - 1024];
        }
        res = sample;
    } else {
        if (angle < 0xC00) {
            upperValue = -g_BattleMagicQueirSineTable[0xC00 - angle];
        } else {
            upperValue = g_BattleMagicQueirSineTable[angle - 3072];
        }
        res = upperValue;
    }
    return res;
}

/*
 * Renders animated quad shards for Queir mesh.
 */
// FUNCTION: FF7 0x00586d06
int __cdecl BattleFx_MagicQuake2DrawShardQuads(BattleFxQuake2Shard *shard, void *vertexBase, int quadList, int threshold)
{
    int colorWord;
    int bias;
    BattleFxShardQuadSlot *recordPointer;
    BattleFxShardQuadPrim *primPointer;
    int fadeOffset;
    int index;
    int counter;
    int numQuads;

    numQuads = *(int *)quadList & 0xFFFF;
    index = shard->recordIndex;
    fadeOffset = 0;
    bias = 0xE - shard->drawMode;
    colorWord = 0x2C808080;
    recordPointer = (BattleFxShardQuadSlot *)(quadList + 4);
    primPointer = (BattleFxShardQuadPrim *)(shard->primitive);
    for (counter = 0; counter < numQuads; counter++, index++, recordPointer++) {
        if (g_BattleMagicQuake2ShardRecords[index].fadeCounter >= 7) {
            fadeOffset = (g_BattleMagicQuake2ShardRecords[index].fadeCounter - 7) * 394758;
            if (fadeOffset > 0x808080) {
                continue;
            }
        }
        *(Int64Pair *)&shard->baseX = *(Int64Pair *)&g_BattleMagicQuake2ShardRecords[index].positionX;
        *(Int64Pair *)&shard->point0X = *(Int64Pair *)((char *)vertexBase + recordPointer->vertex0Offset);
        shard->point0X -= shard->baseX;
        shard->point0Y -= shard->baseY;
        shard->point0Z -= shard->baseZ;
        *(Int64Pair *)&shard->point1X = *(Int64Pair *)((char *)vertexBase + recordPointer->vertex1Offset);
        shard->point1X -= shard->baseX;
        shard->point1Y -= shard->baseY;
        shard->point1Z -= shard->baseZ;
        *(Int64Pair *)&shard->point2X = *(Int64Pair *)((char *)vertexBase + recordPointer->vertex2Offset);
        shard->point2X -= shard->baseX;
        shard->point2Y -= shard->baseY;
        shard->point2Z -= shard->baseZ;
        *(Int64Pair *)&shard->point3X = *(Int64Pair *)((char *)vertexBase + recordPointer->vertex3Offset);
        shard->point3X -= shard->baseX;
        shard->point3Y -= shard->baseY;
        shard->point3Z -= shard->baseZ;
        shard->posX = shard->baseX;
        shard->posZ = shard->baseZ;
        if (g_BattleMagicQuake2ShardRecords[index].positionY < threshold) {
            shard->posY = shard->baseY + g_BattleMagicQuake2ShardRecords[index].offsetY;
            if (g_BattleIsPaused == 0) {
                g_BattleMagicQuake2ShardRecords[index].rotationX += g_BattleMagicQuake2ShardRecords[index].rotationSpeedX;
                g_BattleMagicQuake2ShardRecords[index].rotationZ += g_BattleMagicQuake2ShardRecords[index].rotationSpeedZ;
                g_BattleMagicQuake2ShardRecords[index].offsetY -= g_BattleMagicQuake2ShardRecords[index].fallSpeed;
                (g_BattleMagicQuake2ShardRecords[index].fadeCounter)++;
            }
        } else {
            shard->posY = shard->baseY;
        }
        BattleFx_MagicQuake2BuildRotationMatrix((BattleFxEulerAngles16 *)&g_BattleMagicQuake2ShardRecords[index].rotationX, &shard->rotation);
        MultiplyMatrix(&shard->cameraMatrix, &shard->rotation, &shard->rotation);
        ApplyMatrixToSVectorInt32(&shard->cameraMatrix, &shard->burstPos, &shard->offsetX);
        shard->posX += shard->offsetX;
        shard->posY += shard->offsetY;
        shard->posZ += shard->offsetZ;
        SetRotMatrix(&shard->rotation);
        SetTransMatrix(&shard->rotation);
        RefreshGlobalTransformState();
        StoreDeferredDrawArgs(&shard->point0X, &shard->point1X, &shard->point2X);
        ApplyDeferredDrawArgs();
        primPointer->tag = primPointer->tag & 0xFFFFFF | 0x9000000;
        primPointer->gpuCode = 0x2C;
        if (g_BattleMagicQuake2ShardRecords[index].fadeCounter < 7) {
            primPointer->color = colorWord;
        } else {
            primPointer->color = colorWord - fadeOffset | 0x2E000000;
        }
        primPointer->flags = recordPointer->flags | shard->flags;
        primPointer->uv0Clut = recordPointer->uv0Clut;
        primPointer->uv2 = recordPointer->uv2;
        primPointer->uv3 = recordPointer->uv3;
        Gfx_PsxStoreFrontFacing(&shard->frontFacing);
        if (shard->frontFacing > 0) {
            SetPendingResourceHandle((GfxPsxShortVertexSlot *)&shard->point3X);
            ApplyPendingResourceHandle();
            Gfx_ReadTransformOrderingDepth2(&shard->orderingDepth);
            Gfx_DrawPsxPrimitive(primPointer);
        }
    }
    shard->recordIndex = index;
    shard->primitive = (int)primPointer;
    return (int)recordPointer;
}

/*
 * Updates physics and renders fading quad particles for Queir.
 */
// FUNCTION: FF7 0x0058729b
void __cdecl BattleFx_MagicQuake2FadingQuadParticleTask(void)
{
    int color;
    BattleFxDebrisParticle *particle;

    particle = (BattleFxDebrisParticle *)BATTLE_CURRENT_TASK_SLOT;
    (((BattleSpriteQuadRequest *)&g_BattleMagicQuake2SpriteDrawReq)->fadeLevel) = particle->fadeLevel;
    (((BattleMagicQuake2QuadConfig *)&g_BattleMagicQuake2ModelConfig)->heightOffset) = particle->heightOffset;
    (((BattleMagicQuake2QuadConfig *)&g_BattleMagicQuake2ModelConfig)->heightOffsetB) = particle->heightOffset;
    BattleFx_MakeViewSpacePointPushed(&particle->posX, -(particle->heightOffset >> 4), (Vec3sPacked *)(((char *)&g_BattleMagicQuake2ModelConfig + 16)));
    SetRotMatrix((void *)((char *)&g_BattleMagicQuake2ModelConfig + 16));
    SetTransMatrix((char *)&g_BattleMagicQuake2ModelConfig + 16);
    if (particle->step > 3) {
        color = 0x2E808080;
        color -= (particle->step - 4) * 2105376;
        (*(int *)&g_BattleMagicQuake2ModelConfig) = color;
        (((BattleMagicQuake2QuadConfig *)&g_BattleMagicQuake2ModelConfig)->resourceEntry) = Gfx_ModelTableGetSpriteObject(3, g_BattleMagicQuake2LoadedResTable);
    } else {
        (((BattleMagicQuake2QuadConfig *)&g_BattleMagicQuake2ModelConfig)->resourceEntry) = Gfx_ModelTableGetSpriteObject(2, g_BattleMagicQuake2LoadedResTable);
    }
    g_BattleFxActiveDrawListPtr = BattleFx_SubmitSpriteQuadDraw((BattleFxSpriteQuadRequest *)&g_BattleMagicQuake2SpriteDrawReq, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleFxActiveDrawListPtr);
    if (g_BattleIsPaused == 0) {
        particle->position += particle->velocity;
        particle->velocity += particle->acceleration;
        (particle->step)++;
        if (particle->step > 7) {
            particle->ownerSlot = BATTLE_TASK_FREE;
        }
    }
}

/*
 * Updates and renders shrinking square model for Queir.
 */
// FUNCTION: FF7 0x005873fa
void __cdecl BattleFx_MagicQuake2ShrinkingSquareTask(void)
{
#pragma pack(push, 1)
    /* Locals by stack slot: see FRAME UNION in lib/codegen.h. */
    union {
        unsigned char storage[116];
        SVECTOR rotX;
        struct { unsigned char pad_to_8[0x8]; int depthOutB; };
        struct { unsigned char pad_to_C[0xC]; BattleFxCosmoMemoryTriSpin *squareTask; };
        struct { unsigned char pad_to_10[0x10]; SVECTOR stripDx; };
        struct { unsigned char pad_to_18[0x18]; int shrinkScale; };
        struct { unsigned char pad_to_1C[0x1C]; SVECTOR shardCx; };
        struct { unsigned char pad_to_24[0x24]; SVECTOR stripBx; };
        struct { unsigned char pad_to_2C[0x2C]; BattleFxGroundTilePacket *shrinkPacket; };
        struct { unsigned char pad_to_30[0x30]; SVECTOR shardAx; };
        struct { unsigned char pad_to_38[0x38]; PsxMatrix modelMatrix; };
        struct { unsigned char pad_to_58[0x58]; int depthResult; };
        struct { unsigned char pad_to_5C[0x5C]; int depthOutA; };
        struct { unsigned char pad_to_64[0x64]; VECTOR scaleVec; };
    } frame;
#pragma pack(pop)

    frame.squareTask = (BattleFxCosmoMemoryTriSpin *)BATTLE_CURRENT_TASK_SLOT;
    frame.rotX.vx = 0;
    frame.rotX.vy = 0;
    frame.rotX.vz = 0;
    RotMatrixXYZ(&frame.rotX, &frame.modelMatrix);
    frame.modelMatrix.t[0] = frame.squareTask->posX;
    frame.modelMatrix.t[1] = frame.squareTask->posY;
    frame.modelMatrix.t[2] = frame.squareTask->posZ;
    frame.shrinkScale = 0x1000 /* 1.0 */;
    if (frame.squareTask->step >= 1) {
        frame.shrinkScale -= frame.squareTask->step - 1 << 11;
    }
    frame.scaleVec.vx = frame.shrinkScale;
    frame.scaleVec.vy = frame.shrinkScale;
    frame.scaleVec.vz = frame.shrinkScale;
    ScaleMatrix(&frame.modelMatrix, &frame.scaleVec);
    MultiplyMatrix(&g_BattleCameraTransform, &frame.modelMatrix, &frame.modelMatrix);
    SetRotMatrix(&frame.modelMatrix);
    SetTransMatrix(&frame.modelMatrix);
    RefreshGlobalTransformState();
    frame.shrinkPacket = (BattleFxGroundTilePacket *)Gfx_GetPsxPacketScratchPtr();
    frame.shardAx.vx = 0xF600;
    frame.shardAx.vy = 0;
    frame.shardAx.vz = 2560;
    frame.stripBx.vx = 2560;
    frame.stripBx.vy = 0;
    frame.stripBx.vz = 2560;
    frame.shardCx.vx = 0xF600;
    frame.shardCx.vy = 0;
    frame.shardCx.vz = 0xF600;
    frame.stripDx.vx = 2560;
    frame.stripDx.vy = 0;
    frame.stripDx.vz = 0xF600;
    Gfx_SetPsxPrimQuadState(0xB, 1, (GfxPsxSpriteQuadState *)(Gfx_ModelTableGetSpriteObject(1, g_BattleMagicQuake2LoadedResTable)));
    frame.depthResult = Gfx_TransformQuadReturnDepth(&frame.shardAx, &frame.stripBx, &frame.shardCx, &frame.stripDx, &frame.depthOutA, &frame.depthOutB);
    frame.shrinkPacket->tag = frame.shrinkPacket->tag & 0xFFFFFF | 0x9000000;
    frame.shrinkPacket->gpuCode = 0x2C;
    frame.shrinkPacket->command = 0x2E808080;
    frame.shrinkPacket->tpage = 0x2D;
    frame.shrinkPacket->clut = 0x7888;
    frame.shrinkPacket->uv0 = 0x8000;
    frame.shrinkPacket->uv1 = 0x8080;
    frame.shrinkPacket->uv2 = 0xFF00;
    frame.shrinkPacket->uv3 = 0xFF80;
    Gfx_DrawPsxPrimitive(frame.shrinkPacket);
    if (frame.squareTask->step >= 3) {
        frame.squareTask->ownerSlot = BATTLE_TASK_FREE;
    }
    if (g_BattleIsPaused == 0) {
        (frame.squareTask->step)++;
    }
}

/*
 * Updates and renders fading model for Queir.
 */
// FUNCTION: FF7 0x005875fd
void __cdecl BattleFx_MagicQuake2FadingModelTask(void)
{
#pragma pack(push, 1)
    /* Locals by stack slot: see FRAME UNION in lib/codegen.h. */
    union {
        unsigned char storage[72];
        int modelGroup;
        struct { unsigned char pad_to_4[0x4]; SVECTOR rotX; };
        struct { unsigned char pad_to_C[0xC]; BattleFxQuake2FadeSlot *fadeSlot; };
        struct { unsigned char pad_to_10[0x10]; int fadeScale; };
        struct { unsigned char pad_to_14[0x14]; PsxMatrix modelMatrix; };
        struct { unsigned char pad_to_34[0x34]; BattleFxModelDraw *modelDraw; };
        struct { unsigned char pad_to_38[0x38]; VECTOR scaleVec; };
    } frame;
#pragma pack(pop)

    frame.fadeSlot = (BattleFxQuake2FadeSlot *)BATTLE_CURRENT_TASK_SLOT;
    frame.rotX.vx = 0;
    frame.rotX.vy = frame.fadeSlot->spinAngleY + frame.fadeSlot->baseAngleY;
    frame.rotX.vz = 0;
    RotMatrixXYZ(&frame.rotX, &frame.modelMatrix);
    frame.modelMatrix.t[0] = frame.fadeSlot->posX;
    frame.modelMatrix.t[1] = frame.fadeSlot->posY;
    frame.modelMatrix.t[2] = frame.fadeSlot->posZ;
    frame.fadeScale = (frame.fadeSlot->modelSize << 12) / 2500;
    frame.scaleVec.vx = frame.fadeScale;
    frame.scaleVec.vy = frame.fadeSlot->fadeLevel;
    frame.scaleVec.vz = frame.fadeScale;
    ScaleMatrix(&frame.modelMatrix, &frame.scaleVec);
    MultiplyMatrix(&g_BattleCameraTransform, &frame.modelMatrix, &frame.modelMatrix);
    SetRotMatrix(&frame.modelMatrix);
    SetTransMatrix(&frame.modelMatrix);
    frame.modelDraw = (BattleFxModelDraw *)Gfx_GetPsxScratchpadPtr(0);
    frame.modelDraw->flags = 8;
    frame.modelDraw->uvScroll = 0;
    frame.modelDraw->fadeLevel = 128;
    frame.modelDraw->stateFlags = 0x20;
    frame.modelDraw->texturePageBits = 0;
    if (frame.fadeSlot->altModelEnabled != 0) {
        frame.modelGroup = Gfx_ModelTableGetRenderObject(7, g_BattleMagicQuake2LoadedResTable);
    } else {
        frame.modelGroup = Gfx_ModelTableGetRenderObject(6, g_BattleMagicQuake2LoadedResTable);
    }
    frame.modelDraw->modelGroup = frame.modelGroup;
    if (frame.fadeSlot->timer > frame.fadeSlot->fadeStart) {
        frame.fadeScale = frame.fadeSlot->timer - frame.fadeSlot->fadeStart << 4;
        if (frame.fadeScale > 0x80) {
            frame.fadeScale = 0x80;
        }
        frame.modelDraw->fadeLevel -= *(short *)&frame.fadeScale;
    }
    g_BattleFxActiveDrawListPtr = BattleFx_SubmitModelDraw(frame.modelDraw, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleFxActiveDrawListPtr);
    if (frame.fadeSlot->timer >= frame.fadeSlot->fadeStart + 8) {
        frame.fadeSlot->ownerSlot = BATTLE_TASK_FREE;
    }
    if (g_BattleIsPaused != 0) {
        return;
    }
    frame.fadeSlot->spinAngleY -= 0x20;
    frame.fadeSlot->fadeLevel += frame.fadeSlot->fadeStep;
    if (frame.fadeSlot->fadeLevel > 4096) {
        frame.fadeSlot->fadeLevel = 4096;
    }
    (frame.fadeSlot->timer)++;
}

/*
 * Timeline task driving single-target Queir effect.
 */
// FUNCTION: FF7 0x0058782f
void __cdecl BattleFx_MagicQuake2SingleTargetTimelineTask(void)
{
    BattleFxMagicQuake2Timeline *pChild;
    BattleFxQuake2SingleTarget *task;

    if (g_BattleIsPaused != 0) {
        return;
    }
    task = (BattleFxQuake2SingleTarget *)BATTLE_CURRENT_TASK_SLOT;
    /* Numeric timeline step index. */
    switch (task->phase) {
    case 0:
        if (task->stage < 1) {
            break;
        }
        (task->phase)++;
        pChild = (BattleFxMagicQuake2Timeline *)BATTLE_NEW_TASK_SLOT(BattleFx_MagicQuake2FadingModelTask);
        pChild->frameCount = 23;
        *(Int64Pair *)&pChild->posX = *(Int64Pair *)&task->posX;
        pChild->spinAngle = 0;
        pChild->scale = 0x100 /* 0.0625 */;
        pChild->progress = task->progress;
        pChild->stepSize = 0;
        pChild->fadeLevel = 0;
        pChild->shade = 0xBA;
        pChild->clearedWord = 0;
        break;
    case 1:
        if (task->stage < 5) {
            break;
        }
        (task->phase)++;
        pChild = (BattleFxMagicQuake2Timeline *)BATTLE_NEW_TASK_SLOT(BattleFx_MagicQuake2FadingModelTask);
        pChild->frameCount = 26;
        *(Int64Pair *)&pChild->posX = *(Int64Pair *)&task->posX;
        pChild->spinAngle = 0;
        pChild->scale = 0x900 /* 0.5625 */;
        pChild->progress = task->progress;
        pChild->stepSize = 0;
        pChild->fadeLevel = 0;
        pChild->shade = 0xC3;
        pChild->clearedWord = 0;
        break;
    case 2:
        if (task->stage < 18) {
            break;
        }
        (task->phase)++;
        pChild = (BattleFxMagicQuake2Timeline *)BATTLE_NEW_TASK_SLOT(BattleFx_MagicQuake2GrowShrinkModelTask);
        *(Int64Pair *)&pChild->posX = *(Int64Pair *)&task->posX;
        pChild->progress = 0;
        pChild->stepSize = task->progress / 6;
        break;
    default:
        task->ownerSlot = BATTLE_TASK_FREE;
    }
    (task->stage)++;
}

/*
 * Updates and renders expanding and shrinking model for Queir.
 */
// FUNCTION: FF7 0x00587a50
void __cdecl BattleFx_MagicQuake2GrowShrinkModelTask(void)
{
#pragma pack(push, 1)
    /* Locals by stack slot: see FRAME UNION in lib/codegen.h. */
    union {
        unsigned char storage[76];
        int tmpClamp;
        struct { unsigned char pad_to_4[0x4]; int clampedScale; };
        struct { unsigned char pad_to_8[0x8]; SVECTOR rotX; };
        struct { unsigned char pad_to_10[0x10]; BattleFxQuake2GrowShrinkModel *growModel; };
        struct { unsigned char pad_to_14[0x14]; int growScale; };
        struct { unsigned char pad_to_18[0x18]; PsxMatrix modelMatrix; };
        struct { unsigned char pad_to_38[0x38]; BattleFxModelDraw *modelDraw; };
        struct { unsigned char pad_to_3C[0x3C]; VECTOR scaleVec; };
    } frame;
#pragma pack(pop)

    frame.growModel = (BattleFxQuake2GrowShrinkModel *)BATTLE_CURRENT_TASK_SLOT;
    frame.rotX.vz = 0;
    frame.rotX.vy = frame.rotX.vz;
    frame.rotX.vx = frame.rotX.vy;
    RotMatrixXYZ(&frame.rotX, &frame.modelMatrix);
    frame.modelMatrix.t[0] = frame.growModel->posX;
    frame.modelMatrix.t[1] = frame.growModel->posY;
    frame.modelMatrix.t[2] = frame.growModel->posZ;
    frame.growScale = (frame.growModel->scale << 12) / 1900;
    if (frame.growScale < 0) {
        frame.clampedScale = 0;
    } else {
        if (frame.growScale > 0x1000) {
            frame.tmpClamp = 0x1000;
        } else {
            frame.tmpClamp = frame.growScale;
        }
        frame.clampedScale = frame.tmpClamp;
    }
    frame.growScale = frame.clampedScale;
    frame.scaleVec.vz = frame.growScale;
    frame.scaleVec.vy = frame.scaleVec.vz;
    frame.scaleVec.vx = frame.scaleVec.vy;
    ScaleMatrix(&frame.modelMatrix, &frame.scaleVec);
    if (g_BattleIsPaused == 0) {
        if (frame.growModel->phase < 6) {
            frame.growModel->scale += frame.growModel->scaleStep;
        } else if (frame.growModel->phase >= 18) {
            frame.growModel->scale -= frame.growModel->scaleStep;
        }
    }
    MultiplyMatrix(&g_BattleCameraTransform, &frame.modelMatrix, &frame.modelMatrix);
    SetRotMatrix(&frame.modelMatrix);
    SetTransMatrix(&frame.modelMatrix);
    frame.modelDraw = (BattleFxModelDraw *)Gfx_GetPsxScratchpadPtr(0);
    frame.modelDraw->flags = 0;
    frame.modelDraw->uvScroll = 0;
    frame.modelDraw->fadeLevel = 128;
    frame.modelDraw->stateFlags = 0;
    frame.modelDraw->texturePageBits = 0;
    frame.modelDraw->modelGroup = Gfx_ModelTableGetRenderObject(8, g_BattleMagicQuake2LoadedResTable);
    g_BattleFxActiveDrawListPtr = BattleFx_SubmitModelDraw(frame.modelDraw, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleFxActiveDrawListPtr);
    if (frame.growModel->phase >= 24) {
        frame.growModel->ownerSlot = BATTLE_TASK_FREE;
    }
    if (g_BattleIsPaused == 0) {
        if (frame.growModel->phase == 0x12) {
            for (frame.growScale = 0; frame.growScale < 0xA; frame.growScale++) {
                if ((g_BattleMagicQuake2TargetMask & 1 << frame.growScale) != 0) {
                    Battle_PostActorHitOrHurtMessage(frame.growScale);
                }
            }
        }
        (frame.growModel->phase)++;
    }
}
} /* extern "C" */
