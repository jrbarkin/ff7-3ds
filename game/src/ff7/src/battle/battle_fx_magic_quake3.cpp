// src/ff7/src/battle/battle_fx_magic_quake3.cpp
/* Magic Effect [38]: Quake3 (Japanese: クエイガ Quakega, dev tag: "MAGIC/QUEIG" / Queig) */
// Original: unknown (no retail __FILE__ path names this TU)
// Contents: Battle visual effect for the Queig magic: it loads resources, builds triangle and quad
//   shard particles from a mesh, and runs single-target or multi-target timeline tasks that burst,
//   flatten, pulse and draw the shards with sine and cosine rotation helpers.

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
#include "lib/api/sound.h"
extern "C" {

struct BattleFxFixedScaleVec;
struct GfxPsxShortVertexSlot;
struct BattleRotationMatrix;
struct BattleFxEulerAngles16;
struct GfxPsxSpriteQuadState;
struct BattleFxQuake3MeshDraw;
struct BattleFxModelDraw;

#pragma intrinsic(abs)

// clang-format off
// GLOBAL: FF7 0x008b0370
unsigned char g_rawData_008b0370[16] EXE_DATA;
// GLOBAL: FF7 0x008b0380
int g_BattleMagicQuake3SoundGroups = 0x008B0370;
// GLOBAL: FF7 0x008b0388
struct BattleMagicQuake3MeshSource g_BattleMagicQuake3MeshPayload EXE_DATA;
// GLOBAL: FF7 0x008b1110
struct SVECTOR g_BattleMagicQuake3ReferenceVertices[97] EXE_DATA;
typedef struct {
    unsigned int descriptor;
    unsigned char *name;
    int reserved[3];
} BattleMagicQuake3ResourceDef;
// GLOBAL: FF7 0x008b1418
BattleMagicQuake3ResourceDef g_BattleMagicQuake3ResourceDefs[12] EXE_DATA = {
    {0, g_BattleMagicQuake3FilenamesLight1, {0, 0, 0}},
    {0, g_BattleMagicQuake3FilenamesLight1 + 0xc, {0, 0, 0}},
    {0, g_BattleMagicQuake3FilenamesLight2, {0, 0, 0}},
    {0, g_BattleMagicQuake3FilenamesLight2 + 0xc, {0, 0, 0}},
    {0, g_BattleMagicQuake3FilenamesSmoke, {0, 0, 0}},
    {0, g_BattleMagicQuake3FilenamesSmoke + 0xc, {0, 0, 0}},
    {0, g_BattleMagicQuake3FilenamesQueig1, {0, 0, 0}},
    {0, g_BattleMagicQuake3FilenamesQueig1 + 0xc, {0, 0, 0}},
    {0, g_BattleMagicQuake3FilenamesQueig0, {0, 0, 0}},
    {0, g_BattleMagicQuake3FilenamesQueig0 + 0xc, {0, 0, 0}},
    {0, g_BattleMagicQuake3FilenamesQueig0Alt, {0, 0, 0}},
    {0, g_BattleMagicQuake3FilenamesQueig0Alt + 0xc, {0, 0, 0}}
};
// GLOBAL: FF7 0x008b1508
short g_BattleMagicQueigSineTable[1025] EXE_DATA;
typedef struct {
    BattleSpriteQuadRequest request;
    unsigned char pad_14[0x4];
} BattleMagicQuake3SpriteDrawReq;
// GLOBAL: FF7 0x008b1d10
BattleMagicQuake3SpriteDrawReq g_BattleMagicQuake3SpriteDrawReq EXE_DATA;

// GLOBAL: FF7 0x008b1d28
short g_BattleMagicQuake3TransformMatrix[16] EXE_DATA;

// GLOBAL: FF7 0x008b1d48
int g_BattleMagicQuake3ModelIndices[4] EXE_DATA;
// GLOBAL: FF7 0x008b1d58
short g_BattleMagicQueigBurstFrameDelays1[12] EXE_DATA;
// GLOBAL: FF7 0x008b1d70
short g_BattleMagicQueigBurstScales1[12] EXE_DATA;
// GLOBAL: FF7 0x008b1d88
short g_BattleMagicQueigBurstScaleRates1[12] EXE_DATA;
// GLOBAL: FF7 0x008b1da0
short g_BattleMagicQueigBurstFrameDelays2[7] EXE_DATA;
// GLOBAL: FF7 0x008b1db0
short g_BattleMagicQueigBurstOffsetsX[7] EXE_DATA;
// GLOBAL: FF7 0x008b1dc0
short g_BattleMagicQueigBurstOffsetsZ[7] EXE_DATA;
// GLOBAL: FF7 0x008b1dd0
short g_BattleMagicQueigBurstFrameDelays3[8] EXE_DATA;
// GLOBAL: FF7 0x008b1de0
short g_BattleMagicQueigBurstScales3[8] EXE_DATA;
// GLOBAL: FF7 0x008b1df0
short g_BattleMagicQueigBurstScaleRates3[8] EXE_DATA;
// GLOBAL: FF7 0x008b1e00
unsigned char g_BattleMagicQuake3FilenamesLight1[24] EXE_DATA;
// GLOBAL: FF7 0x008b1e18
unsigned char g_BattleMagicQuake3FilenamesLight2[24] =
    "light_3.RSD\0"
    "light_4.RSD";
// GLOBAL: FF7 0x008b1e30
unsigned char g_BattleMagicQuake3FilenamesSmoke[24] =
    "smoke.RSD\0\0\0"
    "QUEIG01.TIM";
// GLOBAL: FF7 0x008b1e48
unsigned char g_BattleMagicQuake3FilenamesQueig1[24] =
    "QUEIG01.TIM\0"
    "QUEIG01.TIM";
// GLOBAL: FF7 0x008b1e60
unsigned char g_BattleMagicQuake3FilenamesQueig0[24] =
    "QUEIG00.TIM\0"
    "QUEIG00.TIM";
// GLOBAL: FF7 0x008b1e78
unsigned char g_BattleMagicQuake3FilenamesQueig0Alt[24] =
    "QUEIG00.TIM\0"
    "QUEIG00.TIM";
// GLOBAL: FF7 0x00bb0848
struct BattleMagicQuake3Shard g_BattleMagicQuake3ShardRecords[96] = {0};
// GLOBAL: FF7 0x00bb1148
int g_BattleMagicQuake3TargetMask = 0;
unsigned char g_bssPad_00bb114c[4] = {0};
// GLOBAL: FF7 0x00bb1150
BattleFxShatterMeshDelta g_BattleMagicQuake3MeshVertexDeltas[97] = {0};
// GLOBAL: FF7 0x00bb1458
struct GfxTableCursor *g_BattleMagicQuake3LoadedResTable = 0;
unsigned char g_bssPad_00bb145c[4] = {0};
// clang-format on

#pragma intrinsic(memset)
#pragma intrinsic(memcpy)


/*
 * Loads resources and registers sound groups for Queig.
 */
// FUNCTION: FF7 0x00581d50
void __cdecl BattleFx_MagicLoadResQuake3(void)
{
    char pathBuf[200];
    GfxResourceRequest requestBuf;
    int kind;
    GfxModelTableBank *sceneOwner;
    GfxResourceRequest *requestPtr;
    int defsTblRef;

    if (g_pBattle3dScene != 0 && g_BattleMagicQuake3LoadedResTable == 0) {
        kind = 0xC;
        defsTblRef = (int)g_BattleMagicQuake3ResourceDefs;
        sceneOwner = (GfxModelTableBank *)(g_pBattle3dScene->modelTableBank);
        requestPtr = &requestBuf;
        Gfx_InitResourceRequest(requestPtr);
        requestPtr->groupTag = 0;
        // STRING: FF7 0x008b1e90
        requestPtr->resourcePath = BattleFx_BuildResourcePath("magic/queig", pathBuf);
        Gfx_LoadModelTableIfAbsent(kind, defsTblRef, requestPtr, &g_BattleMagicQuake3LoadedResTable, sceneOwner);
        SfxRegisterSoundGroups((struct SoundGroup **)&g_BattleMagicQuake3SoundGroups);
    }
}

/*
 * Entry point for Queig magic effect.
 */
// FUNCTION: FF7 0x00581df1
void __cdecl BattleFx_MagicEnterQuake3(int targetMask, int actorIdx)
{
    BattleFx_MagicBeginQuake3(targetMask, actorIdx);
}

/*
 * Initializes Queig effect and schedules timeline selection task.
 */
// FUNCTION: FF7 0x00581e06
void __cdecl BattleFx_MagicBeginQuake3(int targetMask, int actorIdx)
{
    memset(g_BattleMagicQuake3MeshVertexDeltas, 0, 0x308);
    *(int *)&g_BattleFxDrawListBufferTaskSlotPtr = (int)BATTLE_NEW_TASK_SLOT(BattleFx_SelectDrawListBuffer);
    g_BattleFxActiveDrawListPtr = Gfx_GetPsxPacketScratchPtr();
    BattleFx_MagicLoadResQuake3();
    Battle_AllocateResourceSlot(BattleFx_MagicQuake3SelectTimelineTask);
    g_BattleMagicQuake3TargetMask = targetMask;
}

/*
 * Selects single- or multi-target Queig timeline task.
 */
// FUNCTION: FF7 0x00581e5d
void __cdecl BattleFx_MagicQuake3SelectTimelineTask(void)
{
    BattleFxQuake3ShardState *shards;
    int idx;
    int targetCount;
    BattleFxQuake3BurstTimeline *task;
    int firstTarget;

    idx = 0;
    for (targetCount = 0; idx < 10; idx++) {
        if ((g_BattleMagicQuake3TargetMask & 1 << idx) != 0) {
            targetCount++;
            if (targetCount == 1) {
                firstTarget = idx;
            }
        }
    }
    task = (BattleFxQuake3BurstTimeline *)BATTLE_CURRENT_TASK_SLOT;
    task->ownerSlot = BATTLE_TASK_FREE;
    shards = (BattleFxQuake3ShardState *)Gfx_GetPsxScratchpadPtr(0);
    shards->meshPayload = (int)&g_BattleMagicQuake3MeshPayload;
    shards->referenceVertices = (int)&g_BattleMagicQuake3ReferenceVertices;
    if (targetCount == 1) {
        task = (BattleFxQuake3BurstTimeline *)BATTLE_NEW_TASK_SLOT(BattleFx_MagicQuake3SingleTargetTimelineTask);
        task->burstIndexA = 0;
        Battle_GetBoneWorldPos(firstTarget, g_BattleActorRecords[firstTarget].targetBone, &task->originX);
        task->originY = 0;
        task->size = g_BattleActorRecords[firstTarget].radius + 512;
        if (task->size > 1900) {
            task->size = 1900;
        }
        shards->shardCount = 11;
        shards->baseVelocity = 8;
        Battle_DispatchSfxOpcodeDirect(SOUND_SFX_PLAY_1, Battle_ComputePanForEntity(g_BattleMagicQuake3TargetMask), 0x58);
    } else {
        task = (BattleFxQuake3BurstTimeline *)BATTLE_NEW_TASK_SLOT(BattleFx_MagicQuake3MultiTargetTimelineTask);
        task->burstIndexB = 0;
        task->burstIndexA = 0;
        Battle_GetActorMaskCentroid(g_BattleMagicQuake3TargetMask, &task->originX);
        task->size = 2048;
        shards->shardCount = 11;
        shards->baseVelocity = 0x10;
        Battle_DispatchSfxOpcodeDirect(SOUND_SFX_PLAY_2, Battle_ComputePanForEntity(g_BattleMagicQuake3TargetMask), 0);
    }
    BattleFx_MagicQuake3BuildShardRecords(shards);
    BattleFx_MagicQuake3CopyMeshVertices(g_BattleMagicQuake3MeshPayload.seedVertices);
}

/*
 * Builds triangle and quad shard records for Queig mesh.
 */
// FUNCTION: FF7 0x00582042
void __cdecl BattleFx_MagicQuake3BuildShardRecords(BattleFxQuake3ShardState *shardState)
{
    BattleFxShardTriSlot *pRecords;
    int refVertices;

    refVertices = shardState->referenceVertices;
    pRecords = (BattleFxShardTriSlot *)(shardState->meshPayload + 4 + *(int *)shardState->meshPayload);
    shardState->shardIndex = 0;
    pRecords = (BattleFxShardTriSlot *)BattleFx_MagicQuake3BuildTriangleShardRecords(shardState, refVertices, pRecords);
    pRecords = (BattleFxShardTriSlot *)BattleFx_MagicQuake3BuildQuadShardRecords(shardState, refVertices, pRecords);
}

/*
 * Builds triangle shard particle records for Queig.
 */
// FUNCTION: FF7 0x005820a0
int __cdecl BattleFx_MagicQuake3BuildTriangleShardRecords(BattleFxQuake3ShardState *shardState, int vertexBase, struct BattleFxShardTriSlot *records)
{
    int sumX;
    BattleFxTexturedTriRecord *recordCursor;
    int sumY;
    int shardIndex;
    int i;
    Vec3sPacked *vertex;
    int sumZ;
    int randomBits;
    int unitScale;
    int recordCount;
    int baseVelocity;

    recordCount = *(int *)records & 0xFFFF;
    shardIndex = shardState->shardIndex;
    baseVelocity = shardState->baseVelocity;
    recordCursor = (BattleFxTexturedTriRecord *)((char *)records + 4);
    unitScale = 0x2EBAE40 / shardState->shardCount;
    for (i = 0; i < recordCount; i++) {
        vertex = (Vec3sPacked *)(vertexBase + recordCursor->vertexOffset0);
        sumX = vertex->vx;
        sumY = vertex->vy;
        sumZ = vertex->vz;
        vertex = (Vec3sPacked *)(vertexBase + recordCursor->vertexOffset1);
        sumX += vertex->vx;
        sumY += vertex->vy;
        sumZ += vertex->vz;
        vertex = (Vec3sPacked *)(vertexBase + recordCursor->vertexOffset2);
        sumX += vertex->vx;
        sumY += vertex->vy;
        sumZ += vertex->vz;
        sumX = sumX / 3;
        sumY = sumY / 3;
        sumZ = sumZ / 3;
        g_BattleMagicQuake3ShardRecords[shardIndex].positionX = sumX;
        g_BattleMagicQuake3ShardRecords[shardIndex].centroidY = sumY;
        g_BattleMagicQuake3ShardRecords[shardIndex].centroidZ = sumZ;
        sumY = sumY * sumY / unitScale;
        g_BattleMagicQuake3ShardRecords[shardIndex].positionY = sumY;
        g_BattleMagicQuake3ShardRecords[shardIndex].fadeCounter = 0;
        g_BattleMagicQuake3ShardRecords[shardIndex].rotationZ = 0;
        g_BattleMagicQuake3ShardRecords[shardIndex].rotationY = 0;
        g_BattleMagicQuake3ShardRecords[shardIndex].rotationX = 0;
        randomBits = rand();
        if ((randomBits & 0x800) != 0) {
            g_BattleMagicQuake3ShardRecords[shardIndex].rotationSpeedX = (randomBits & 7) << 4;
        } else {
            g_BattleMagicQuake3ShardRecords[shardIndex].rotationSpeedX = -((randomBits & 7) << 4);
        }
        g_BattleMagicQuake3ShardRecords[shardIndex].velocityY = 0;
        if ((randomBits & 0x204080) != 0) {
            g_BattleMagicQuake3ShardRecords[shardIndex].rotationSpeedZ = (randomBits >> 3 & 7) << 4;
        } else {
            g_BattleMagicQuake3ShardRecords[shardIndex].rotationSpeedZ = -((randomBits >> 3 & 7) << 4);
        }
        g_BattleMagicQuake3ShardRecords[shardIndex].accelerationY = (sumY + baseVelocity) * ((randomBits & 1) + 3);
        shardIndex++;
        recordCursor++;
    }
    shardState->shardIndex = shardIndex;
    return (int)recordCursor;
}

/*
 * Builds quad shard particle records for Queig.
 */
// FUNCTION: FF7 0x00582338
int __cdecl BattleFx_MagicQuake3BuildQuadShardRecords(BattleFxQuake3ShardState *shardState, int vertexBase, struct BattleFxShardTriSlot *records)
{
    int sumX;
    BattleFxShardQuadSlot *recordCursor;
    int sumY;
    int shardIndex;
    int i;
    Vec3sPacked *vertex;
    int sumZ;
    int randomBits;
    int stageSpeedBase;
    int unitScale;
    int recordCount;

    recordCount = *(int *)records & 0xFFFF;
    shardIndex = shardState->shardIndex;
    stageSpeedBase = shardState->baseVelocity;
    recordCursor = (BattleFxShardQuadSlot *)((char *)records + 4);
    unitScale = 0x00A12BC4 / shardState->shardCount;
    for (i = 0; i < recordCount; i++) {
        vertex = (Vec3sPacked *)(vertexBase + recordCursor->vertex0Offset);
        sumX = vertex->vx;
        sumY = vertex->vy;
        sumZ = vertex->vz;
        vertex = (Vec3sPacked *)(vertexBase + recordCursor->vertex1Offset);
        sumX += vertex->vx;
        sumY += vertex->vy;
        sumZ += vertex->vz;
        vertex = (Vec3sPacked *)(vertexBase + recordCursor->vertex2Offset);
        sumX += vertex->vx;
        sumY += vertex->vy;
        sumZ += vertex->vz;
        vertex = (Vec3sPacked *)(vertexBase + recordCursor->vertex3Offset);
        sumX += vertex->vx;
        sumY += vertex->vy;
        sumZ += vertex->vz;
        sumX /= 4;
        sumY /= 4;
        sumZ /= 4;
        g_BattleMagicQuake3ShardRecords[shardIndex].positionX = sumX;
        g_BattleMagicQuake3ShardRecords[shardIndex].centroidY = sumY;
        g_BattleMagicQuake3ShardRecords[shardIndex].centroidZ = sumZ;
        sumY = sumY * sumY / unitScale;
        g_BattleMagicQuake3ShardRecords[shardIndex].positionY = sumY;
        g_BattleMagicQuake3ShardRecords[shardIndex].fadeCounter = 0;
        g_BattleMagicQuake3ShardRecords[shardIndex].rotationZ = 0;
        g_BattleMagicQuake3ShardRecords[shardIndex].rotationY = 0;
        g_BattleMagicQuake3ShardRecords[shardIndex].rotationX = 0;
        randomBits = rand();
        if ((randomBits & 0x800) != 0) {
            g_BattleMagicQuake3ShardRecords[shardIndex].rotationSpeedX = (randomBits & 7) << 4;
        } else {
            g_BattleMagicQuake3ShardRecords[shardIndex].rotationSpeedX = -((randomBits & 7) << 4);
        }
        g_BattleMagicQuake3ShardRecords[shardIndex].velocityY = 0;
        if ((randomBits & 0x204080) != 0) {
            g_BattleMagicQuake3ShardRecords[shardIndex].rotationSpeedZ = (randomBits >> 3 & 7) << 4;
        } else {
            g_BattleMagicQuake3ShardRecords[shardIndex].rotationSpeedZ = -((randomBits >> 3 & 7) << 4);
        }
        g_BattleMagicQuake3ShardRecords[shardIndex].accelerationY = (sumY + stageSpeedBase) * ((randomBits & 1) + 3);
        shardIndex++;
        recordCursor++;
    }
    shardState->shardIndex = shardIndex;
    return (int)recordCursor;
}

/*
 * Copies vertex records into Queig mesh buffer.
 */
// FUNCTION: FF7 0x00582610
void __cdecl BattleFx_MagicQuake3CopyMeshVertices(SVECTOR *srcVertices)
{
    int index;
    SVECTOR *dstVertices;

    dstVertices = g_BattleMagicQuake3MeshPayload.vertices;
    for (index = 0; index < 97; index++) {
        dstVertices[index] = srcVertices[index];
    }
}

/*
 * Timeline task driving multi-target Queig effect.
 */
// FUNCTION: FF7 0x00582657
void __cdecl BattleFx_MagicQuake3MultiTargetTimelineTask(void)
{
    BattleFxQuake3Burst *burstPtr;
    BattleFxQuake3RingSlot *ring;
    BattleFxQuake3BurstTimeline *taskPtr;

    if (g_BattleIsPaused)
        return;
    taskPtr = (BattleFxQuake3BurstTimeline *)&g_BattleTaskSlotBuffer.mainSlots[g_BattleActiveTaskSlotIdx];
    /* Numeric burst-delay table index. */
    switch (taskPtr->burstIndexA) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
        if (taskPtr->timer < g_BattleMagicQueigBurstFrameDelays1[taskPtr->burstIndexA])
            break;
        burstPtr = (BattleFxQuake3Burst *)BATTLE_NEW_TASK_SLOT(BattleFx_MagicQuake3PulsingIndexedModelTask);
        burstPtr->clearedWord = 0;
        *(BattleSchedulePair *)&burstPtr->posX = *(BattleSchedulePair *)&taskPtr->originX;
        burstPtr->angle = 0;
        burstPtr->scale = g_BattleMagicQueigBurstScales1[taskPtr->burstIndexA];
        burstPtr->radius = ((taskPtr->size * g_BattleMagicQueigBurstScaleRates1[taskPtr->burstIndexA] >> 12) << 12) / 2500;
        burstPtr->baseRadius = taskPtr->burstIndexA & 3;
        burstPtr->growStep = burstPtr->radius / 7;
        taskPtr->burstIndexA += 1;
        break;
    default:
        taskPtr->ownerSlot = BATTLE_TASK_FREE;
    }
    /* Numeric burst-delay table index. */
    switch (taskPtr->burstIndexB) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
        if (taskPtr->timer < g_BattleMagicQueigBurstFrameDelays2[taskPtr->burstIndexB])
            break;
        burstPtr = (BattleFxQuake3Burst *)BATTLE_NEW_TASK_SLOT(BattleFx_MagicQuake3GroundQuadTask);
        burstPtr->posX = taskPtr->originX + g_BattleMagicQueigBurstOffsetsX[taskPtr->burstIndexB];
        burstPtr->posY = 0;
        burstPtr->posZ = taskPtr->originZ + g_BattleMagicQueigBurstOffsetsZ[taskPtr->burstIndexB];
        taskPtr->burstIndexB += 1;
    }
    if (taskPtr->timer == 12) {
        burstPtr = (BattleFxQuake3Burst *)BATTLE_NEW_TASK_SLOT(BattleFx_MagicQuake3MultiTargetBurstModelTask);
        *(BattleSchedulePair *)&burstPtr->posX = *(BattleSchedulePair *)&taskPtr->originX;
        burstPtr->radius = 0;
        burstPtr->baseRadius = taskPtr->size / 12;
        burstPtr->morphWeight = 0;
        burstPtr->growStep = 1024;
        BattleFx_MagicQuake3BuildMeshVertexDeltas(g_BattleMagicQuake3MeshPayload.seedVertices, g_BattleMagicQuake3ReferenceVertices, g_BattleMagicQuake3MeshVertexDeltas);
        ring = (BattleFxQuake3RingSlot *)BATTLE_NEW_TASK_SLOT(BattleFx_MagicQuake3FlatteningRingModelTask);
        *(BattleSchedulePair *)&ring->posX = *(BattleSchedulePair *)&taskPtr->originX;
        ring->radius = burstPtr->baseRadius;
        ring->growth = burstPtr->baseRadius + (burstPtr->baseRadius >> 1);
    }
    taskPtr->timer += 1;
}

/*
 * Updates and renders flattening ring model for Queig.
 */
// FUNCTION: FF7 0x00582924
void __cdecl BattleFx_MagicQuake3FlatteningRingModelTask(void)
{
#pragma pack(push, 1)
    /* Locals by stack slot: see FRAME UNION in lib/codegen.h. */
    union {
        unsigned char storage[80];
        SVECTOR rotX;
        struct { unsigned char pad_to_8[0x8]; BattleFxQuake3RingSlot *ringSlot; };
        struct { unsigned char pad_to_14[0x14]; int flattenScale; };
        struct { unsigned char pad_to_18[0x18]; int ringScale; };
        struct { unsigned char pad_to_1C[0x1C]; PsxMatrix modelMatrix; };
        struct { unsigned char pad_to_3C[0x3C]; BattleFxModelDraw *modelDraw; };
        struct { unsigned char pad_to_40[0x40]; VECTOR scaleVec; };
    } frame;
#pragma pack(pop)

    frame.ringSlot = (BattleFxQuake3RingSlot *)BATTLE_CURRENT_TASK_SLOT;
    frame.rotX.vx = 0;
    frame.rotX.vy = 0;
    frame.rotX.vz = 0;
    RotMatrixXYZ(&frame.rotX, &frame.modelMatrix);
    frame.modelMatrix.t[0] = frame.ringSlot->posX;
    frame.modelMatrix.t[1] = frame.ringSlot->posY;
    frame.modelMatrix.t[2] = frame.ringSlot->posZ;
    frame.ringScale = (frame.ringSlot->radius << 11) / 1450;
    frame.flattenScale = 0x1000 - frame.ringSlot->step * 0x155;
    frame.scaleVec.vx = frame.ringScale;
    frame.scaleVec.vy = frame.flattenScale;
    frame.scaleVec.vz = frame.ringScale;
    ScaleMatrix(&frame.modelMatrix, &frame.scaleVec);
    MultiplyMatrix(&g_BattleCameraTransform, &frame.modelMatrix, &frame.modelMatrix);
    SetRotMatrix(&frame.modelMatrix);
    SetTransMatrix(&frame.modelMatrix);
    frame.modelDraw = (BattleFxModelDraw *)Gfx_GetPsxScratchpadPtr(0);
    frame.modelDraw->modelGroup = Gfx_ModelTableGetRenderObject(4, g_BattleMagicQuake3LoadedResTable);
    frame.modelDraw->flags = 8;
    frame.modelDraw->uvScroll = 0;
    frame.modelDraw->fadeLevel = 128;
    frame.modelDraw->stateFlags = 0x20;
    frame.modelDraw->texturePageBits = 0;
    g_BattleFxActiveDrawListPtr = BattleFx_SubmitModelDraw(frame.modelDraw, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleFxActiveDrawListPtr);
    if (frame.ringSlot->step >= 12) {
        frame.ringSlot->ownerSlot = BATTLE_TASK_FREE;
    }
    if (g_BattleIsPaused != 0) {
        return;
    }
    frame.ringSlot->radius += frame.ringSlot->growth;
    (frame.ringSlot->step)++;
}

/*
 * Computes vertex differences between two Queig mesh poses.
 */
// FUNCTION: FF7 0x00582ab9
void __cdecl BattleFx_MagicQuake3BuildMeshVertexDeltas(SVECTOR *prevPose, SVECTOR *nextPose, BattleFxShatterMeshDelta *deltas)
{
    int index;

    for (index = 0; index < 97; index++) {
        deltas[index].deltaX = nextPose[index].vx - prevPose[index].vx;
        deltas[index].deltaY = nextPose[index].vy - prevPose[index].vy;
        deltas[index].deltaZ = nextPose[index].vz - prevPose[index].vz;
    }
}

#pragma pack(push, 1)

/*
 * Multi-target burst model animation task for Queig.
 */
// FUNCTION: FF7 0x00582b41
void __cdecl BattleFx_MagicQuake3MultiTargetBurstModelTask(void)
{
    struct {
        short rotation[3];
        short pad;
        BattleFxQuake3Burst *slot;
        BattleFxDebrisParticle *output;
        int choice;
        int scaleY;
        BattleFxQuake3Shard *buffer;
        int scale;
        PsxMatrix matrix;
        short pad2;
        BattleFxQuake3MeshDraw *packet;
        int vector[3];
        int unused;
    } frame; /* Stack frame layout: see FRAME UNION in lib/codegen.h. */
    frame.slot = (BattleFxQuake3Burst *)BATTLE_CURRENT_TASK_SLOT;
    frame.scale = (frame.slot->radius << 12) / 1450;
    if (frame.slot->timer < 12)
        frame.scaleY = 16;
    else if (frame.slot->timer < 16)
        frame.scaleY = frame.scale - (frame.scale / 4) * (16 - frame.slot->timer);
    else
        frame.scaleY = frame.scale;
    if (frame.slot->timer < 26) {
        frame.rotation[2] = 0;
        frame.rotation[1] = frame.rotation[2];
        frame.rotation[0] = frame.rotation[1];
        RotMatrixXYZ(frame.rotation, &frame.matrix);
        frame.matrix.t[0] = frame.slot->posX;
        frame.matrix.t[1] = frame.slot->posY;
        frame.matrix.t[2] = frame.slot->posZ;
        frame.vector[0] = frame.scale;
        frame.vector[1] = frame.scaleY;
        frame.vector[2] = frame.scale;
        ScaleMatrix(&frame.matrix, (void *)frame.vector);
        MultiplyMatrix(&g_BattleCameraTransform, &frame.matrix, &frame.matrix);
        SetRotMatrix(&frame.matrix);
        SetTransMatrix(&frame.matrix);
        RefreshGlobalTransformState();
        frame.packet = (BattleFxQuake3MeshDraw *)Gfx_GetPsxScratchpadPtr(0);
        frame.packet->meshData = (int)&g_BattleMagicQuake3MeshPayload;
        frame.packet->flags = 0;
        frame.packet->unused08 = 0;
        frame.packet->vertexShade = 0x80;
        frame.packet->attrBits = 0;
        frame.packet->unused0E = 0;
        Gfx_SetPsxPrimQuadState(9, 4, (GfxPsxSpriteQuadState *)(Gfx_ModelTableGetSpriteObject(8, g_BattleMagicQuake3LoadedResTable)));
        Gfx_SetPsxPrimQuadState(9, 1, (GfxPsxSpriteQuadState *)(Gfx_ModelTableGetSpriteObject(9, g_BattleMagicQuake3LoadedResTable)));
        Gfx_SetPsxPrimQuadState(11, 4, (GfxPsxSpriteQuadState *)(Gfx_ModelTableGetSpriteObject(10, g_BattleMagicQuake3LoadedResTable)));
        Gfx_SetPsxPrimQuadState(11, 1, (GfxPsxSpriteQuadState *)(Gfx_ModelTableGetSpriteObject(11, g_BattleMagicQuake3LoadedResTable)));
        g_BattleFxActiveDrawListPtr = BattleFx_MagicQuake3DrawPsxMesh(frame.packet, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 12, g_BattleFxActiveDrawListPtr);
    } else {
        frame.buffer = (BattleFxQuake3Shard *)Gfx_GetPsxScratchpadPtr(0);
        frame.buffer->meshBase = (int)&g_BattleMagicQuake3MeshPayload;
        frame.buffer->orderingTable = g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED;
        frame.buffer->drawMode = 12;
        frame.buffer->primitive = g_BattleFxActiveDrawListPtr;
        frame.buffer->fadeStart = 3;
        frame.buffer->cameraMatrix = *(PsxMatrix *)(int *)&g_BattleCameraTransform;
        frame.buffer->scale.scaleZ = frame.scale;
        frame.buffer->scale.scaleY = frame.scale;
        frame.buffer->scale.scaleX = frame.scale;
        *(BattleSchedulePair *)&frame.buffer->baseX = *(BattleSchedulePair *)&frame.slot->posX;
        Gfx_SetPsxPrimQuadState(9, 4, (GfxPsxSpriteQuadState *)(Gfx_ModelTableGetSpriteObject(8, g_BattleMagicQuake3LoadedResTable)));
        Gfx_SetPsxPrimQuadState(9, 1, (GfxPsxSpriteQuadState *)(Gfx_ModelTableGetSpriteObject(9, g_BattleMagicQuake3LoadedResTable)));
        Gfx_SetPsxPrimQuadState(11, 4, (GfxPsxSpriteQuadState *)(Gfx_ModelTableGetSpriteObject(10, g_BattleMagicQuake3LoadedResTable)));
        Gfx_SetPsxPrimQuadState(11, 1, (GfxPsxSpriteQuadState *)(Gfx_ModelTableGetSpriteObject(11, g_BattleMagicQuake3LoadedResTable)));
        g_BattleFxActiveDrawListPtr = BattleFx_MagicQuake3DrawShardMesh(frame.buffer, frame.slot->timer - 26);
    }
    if (frame.slot->timer >= 45)
        frame.slot->ownerSlot = BATTLE_TASK_FREE;
    if (g_BattleIsPaused != 0)
        return;
    if (frame.slot->timer == 26) {
        for (frame.scale = 0; frame.scale < 10; frame.scale++) {
            if (g_BattleMagicQuake3TargetMask & (1 << frame.scale))
                Battle_PostActorHitOrHurtMessage(frame.scale);
        }
    }
    if (frame.slot->timer < 12) {
        frame.slot->radius += frame.slot->baseRadius;
        frame.choice = rand() % 4;
        frame.scale = frame.slot->radius >> 1;
        for (frame.scaleY = 0; frame.scaleY < 4; frame.scaleY++) {
            frame.output = (BattleFxDebrisParticle *)&g_BattleTaskSlotBuffer.mainSlots[Battle_AllocateResourceSlot(BattleFx_MagicQuake3FadingQuadParticleTask)];
            frame.output->posX = frame.slot->posX + rand() % (frame.scale * 2) - frame.scale;
            frame.output->position = frame.slot->posY - rand() % (frame.scale >> 3);
            frame.output->posZ = frame.slot->posZ + rand() % (frame.scale * 2) - frame.scale;
            frame.output->fadeWord = ((frame.choice + frame.scaleY) & 3) << 5;
            frame.output->heightOffset = (rand() % 4) * 1365 + 2048;
            frame.output->velocity = frame.output->fadeWord + frame.slot->timer * 2 - 384;
            frame.output->acceleration = rand() % 12 + frame.slot->timer + 12;
            frame.output->fadeWord += 0x80;
        }
    } else if (frame.slot->timer >= 15 && frame.slot->timer < 20) {
        BattleFx_MagicQuake3CopyMeshVertices(g_BattleMagicQuake3MeshPayload.seedVertices);
        BattleFx_MagicQuake3AddScaledMeshVertexDeltas(g_BattleMagicQuake3MeshPayload.vertices, g_BattleMagicQuake3MeshVertexDeltas, 97, frame.slot->morphWeight);
        frame.slot->morphWeight += frame.slot->growStep;
        if (frame.slot->morphWeight > 4096)
            frame.slot->morphWeight = 0x1000;
    }
    ++frame.slot->timer;
}
#pragma pack(pop)

/*
 * Draws PSX textured mesh geometry for Queig effect.
 */
// FUNCTION: FF7 0x005830c7
int __cdecl BattleFx_MagicQuake3DrawPsxMesh(BattleFxQuake3MeshDraw *mesh, int orderingTable, int depthShift, int packetCursor)
{
    int unusedSpace; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    int origin;
    unsigned short blendMode;
    int color[2];
    int state;
    BattleFxQuake3PsxPacket *primPrevious;
    int i;
    int padLocal; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    int bytes;
    BattleFxQuake3Prim *primB;
    int vert0;
    int vert1;
    int vert2;
    int numberEntries;
    BattleFxQuake3PsxPacket *triPtr;
    int capBits;
    BattleMagicQuake3MeshRecord *entry;
    BattleFxQuake3Prim *renderStatus;

    origin = mesh->meshData + 4;
    entry = (BattleMagicQuake3MeshRecord *)(origin + *(int *)mesh->meshData);
    renderStatus = (BattleFxQuake3Prim *)Gfx_GetPsxPacketScratchPtr();
    numberEntries = entry->numberEntries;
    entry = (BattleMagicQuake3MeshRecord *)((int)entry + 2);
    blendMode = entry->numberEntries & 0x19F | mesh->attrBits;
    entry = (BattleMagicQuake3MeshRecord *)((int)entry + 2);
    vert0 = origin + entry->numberEntries;
    vert1 = origin + entry->vertex1Offset;
    vert2 = origin + entry->vertex2Offset;
    for (i = 0; i < numberEntries; i++) {
        StoreDeferredDrawArgs((const void *)vert0, (const void *)vert1, (const void *)vert2);
        ApplyDeferredDrawArgs();
        vert0 = origin + entry->vertex0Offset;
        vert1 = origin + entry->colorB;
        vert2 = origin + entry->vertexDeltaA;
        Gfx_PsxStoreClearFlag(&capBits);
        if ((capBits & 0x60000) == 0) {
            if ((mesh->flags & BATTLE_FX_BZ_MORPH_DOUBLE_SIDED) != 0) {
                state = 1;
            } else {
                Gfx_PsxStoreFrontFacing(&state);
            }
            if (state > 0) {
                renderStatus->tag = 0x7000000;
                Gfx_ReadTransformOrderingDepth2(&bytes);
                renderStatus->primWord = entry->primWord;
                renderStatus->uvWord0 = entry->colorC;
                renderStatus->uvWord1 = entry->colorD;
                renderStatus->blendMode = blendMode;
                if ((mesh->flags & BATTLE_FX_BZ_MORPH_FACE_GREY) != 0) {
                    color[0] = entry->colorA & 0xFF;
                    color[0] = color[0] << 0x10 | 0x24000000 | color[0] << 8 | color[0];
                    if (mesh->vertexShade != 0) {
                        Gfx_ShadePsxVertexColor((CVECTOR *)color, mesh->vertexShade, (CVECTOR *)&renderStatus->colorCmd);
                        renderStatus->gpuCode = 0x24;
                    } else {
                        renderStatus->colorCmd = color[0];
                    }
                } else {
                    renderStatus->colorCmd = color[0] << 0x10 | 0x24000000 | color[0] << 8 | color[0];
                }
                if ((mesh->flags & BATTLE_FX_BZ_MORPH_SEMI_TRANSPARENT) != 0) {
                    renderStatus->gpuCode |= 2;
                }
                Gfx_DrawPsxPrimitive(renderStatus);
            }
        }
        entry = (BattleMagicQuake3MeshRecord *)((int)entry + 0x10);
    }
    numberEntries = entry->numberEntries;
    entry = (BattleMagicQuake3MeshRecord *)((int)entry + 4);
    primB = (BattleFxQuake3Prim *)renderStatus;
    vert0 = origin + entry->numberEntries;
    vert1 = origin + entry->vertex1Offset;
    vert2 = origin + entry->vertex2Offset;
    for (i = 0; i < numberEntries; i++) {
        StoreDeferredDrawArgs((const void *)vert0, (const void *)vert1, (const void *)vert2);
        ApplyDeferredDrawArgs();
        vert0 = origin + entry->vertexDeltaA;
        vert1 = origin + entry->vertexDeltaB;
        vert2 = origin + entry->vertexDeltaC;
        Gfx_PsxStoreClearFlag(&capBits);
        if ((capBits & 0x60000) == 0) {
            if ((mesh->flags & BATTLE_FX_BZ_MORPH_DOUBLE_SIDED) != 0) {
                state = 1;
            } else {
                Gfx_PsxStoreFrontFacing(&state);
            }
            if (state >= 0) {
                SetPendingResourceHandle((GfxPsxShortVertexSlot *)(origin + entry->colorA));
                ApplyPendingResourceHandle();
                Gfx_ReadTransformOrderingDepth2(&bytes);
                primB->tag = 0x9000000;
                primB->primWord = entry->primWord;
                primB->uvWord0 = entry->colorC;
                primB->uvWord1 = entry->colorD;
                primB->vertex0Offset = entry->vertex0Offset;
                primB->blendMode = blendMode;
                if ((mesh->flags & BATTLE_FX_BZ_MORPH_FACE_GREY) != 0) {
                    color[0] = entry->colorB & 0xFF;
                    color[0] = color[0] << 0x10 | 0x2C000000 | color[0] << 8 | color[0];
                    if (mesh->vertexShade != 0) {
                        Gfx_ShadePsxVertexColor((CVECTOR *)color, mesh->vertexShade, (CVECTOR *)&primB->colorCmd);
                        primB->gpuCode = 0x2C;
                    } else {
                        primB->colorCmd = color[0];
                    }
                } else {
                    color[0] = mesh->vertexShade & 0xFF;
                    primB->colorCmd = color[0] << 0x10 | 0x2C000000 | color[0] << 8 | color[0];
                }
                if ((mesh->flags & BATTLE_FX_BZ_MORPH_SEMI_TRANSPARENT) != 0) {
                    primB->gpuCode |= 2;
                }
                Gfx_DrawPsxPrimitive(primB);
            }
        }
        entry = (BattleMagicQuake3MeshRecord *)((int)entry + 0x14);
    }
    numberEntries = entry->numberEntries;
    entry = (BattleMagicQuake3MeshRecord *)((int)entry + 4);
    triPtr = (BattleFxQuake3PsxPacket *)primB;
    vert0 = origin + entry->numberEntries;
    vert1 = origin + entry->vertex1Offset;
    vert2 = origin + entry->vertex2Offset;
    for (i = 0; i < numberEntries; i++) {
        StoreDeferredDrawArgs((const void *)vert0, (const void *)vert1, (const void *)vert2);
        ApplyDeferredDrawArgs();
        vert0 = origin + entry->vertexDeltaA;
        vert1 = origin + entry->vertexDeltaB;
        vert2 = origin + entry->vertexDeltaC;
        Gfx_PsxStoreClearFlag(&capBits);
        if ((capBits & 0x60000) == 0) {
            if ((mesh->flags & BATTLE_FX_BZ_MORPH_DOUBLE_SIDED) != 0) {
                state = 1;
            } else {
                Gfx_PsxStoreFrontFacing(&state);
            }
            if (state >= 0) {
                triPtr->tag = 0x6000000;
                Gfx_ReadTransformOrderingDepth2(&bytes);
                if (mesh->vertexShade != 0) {
                    Gfx_ShadePsxTriVertexColors((CVECTOR *)((int)entry + 8), (CVECTOR *)((int)entry + 0xC), (CVECTOR *)((int)entry + 0x10), mesh->vertexShade, (CVECTOR *)&triPtr->colorCmd, (CVECTOR *)&triPtr->primWord, (CVECTOR *)&triPtr->texWord);
                } else {
                    triPtr->colorCmd = entry->primWord;
                    triPtr->primWord = entry->texturedPrimWord;
                    triPtr->texWord = entry->texWord;
                }
                if ((mesh->flags & BATTLE_FX_BZ_MORPH_SEMI_TRANSPARENT) != 0) {
                    triPtr->gpuCode |= 2;
                }
                Gfx_DrawPsxPrimitive(triPtr);
            }
        }
        entry = (BattleMagicQuake3MeshRecord *)((int)entry + 0x14);
    }
    numberEntries = entry->numberEntries;
    entry = (BattleMagicQuake3MeshRecord *)((int)entry + 4);
    primPrevious = (BattleFxQuake3PsxPacket *)triPtr;
    vert0 = origin + entry->numberEntries;
    vert1 = origin + entry->vertex1Offset;
    vert2 = origin + entry->vertex2Offset;
    for (i = 0; i < numberEntries; i++) {
        StoreDeferredDrawArgs((const void *)vert0, (const void *)vert1, (const void *)vert2);
        ApplyDeferredDrawArgs();
        vert0 = origin + entry->vertexDeltaC;
        vert1 = origin + entry->nextVertex1Offset;
        vert2 = origin + entry->nextVertex2Offset;
        Gfx_PsxStoreClearFlag(&capBits);
        if ((capBits & 0x60000) == 0) {
            if ((mesh->flags & BATTLE_FX_BZ_MORPH_DOUBLE_SIDED) != 0) {
                state = 1;
            } else {
                Gfx_PsxStoreFrontFacing(&state);
            }
            if (state >= 0) {
                SetPendingResourceHandle((GfxPsxShortVertexSlot *)(origin + entry->colorA));
                ApplyPendingResourceHandle();
                Gfx_ReadTransformOrderingDepth2(&bytes);
                primPrevious->tag = 0x8000000;
                if (mesh->vertexShade != 0) {
                    Gfx_ShadePsxTriVertexColors((CVECTOR *)((int)entry + 8), (CVECTOR *)((int)entry + 0xC), (CVECTOR *)((int)entry + 0x10), mesh->vertexShade, (CVECTOR *)&primPrevious->colorCmd, (CVECTOR *)&primPrevious->primWord, (CVECTOR *)&primPrevious->texWord);
                    Gfx_ShadePsxVertexColor((CVECTOR *)((int)entry + 0x14), mesh->vertexShade, (CVECTOR *)&primPrevious->texWord2);
                } else {
                    primPrevious->colorCmd = entry->primWord;
                    primPrevious->primWord = entry->texturedPrimWord;
                    primPrevious->texWord = entry->texWord;
                    primPrevious->texWord2 = entry->texWord2;
                }
                if ((mesh->flags & BATTLE_FX_BZ_MORPH_SEMI_TRANSPARENT) != 0) {
                    primPrevious->gpuCode |= 2;
                }
                Gfx_DrawPsxPrimitive(primPrevious);
            }
        }
        entry = (BattleMagicQuake3MeshRecord *)((int)entry + 0x18);
    }
    return (int)primPrevious;
}

/*
 * Accumulates scaled vertex deltas into Queig vertex array.
 */
// FUNCTION: FF7 0x005838d3
void __cdecl BattleFx_MagicQuake3AddScaledMeshVertexDeltas(SVECTOR *dstVertices, BattleFxShatterMeshDelta *srcDeltas, int count, int scale)
{
    int i;

    for (i = 0; i < count; i++) {
        dstVertices[i].vx += (short)(srcDeltas[i].deltaX * scale >> 12);
        dstVertices[i].vy += (short)(srcDeltas[i].deltaY * scale >> 12);
        dstVertices[i].vz += (short)(srcDeltas[i].deltaZ * scale >> 12);
    }
}

/*
 * Submits triangle and quad shard meshes for drawing.
 */
// FUNCTION: FF7 0x0058397c
int __cdecl BattleFx_MagicQuake3DrawShardMesh(BattleFxQuake3Shard *shard, int threshold)
{
    int base;
    int cursor;

    base = shard->meshBase + 4;
    cursor = base + *(int *)shard->meshBase;
    shard->flags = *(int *)cursor & 0xFFFF0000;
    shard->recordIndex = 0;
    cursor = BattleFx_MagicQuake3DrawShardTriangles(shard, (void *)base, cursor, threshold);
    cursor = BattleFx_MagicQuake3DrawShardQuads(shard, (void *)base, cursor, threshold);
    return shard->primitive;
}

/*
 * Renders animated triangle shards for Queig mesh.
 */
// FUNCTION: FF7 0x005839f4
int __cdecl BattleFx_MagicQuake3DrawShardTriangles(BattleFxQuake3Shard *shard, void *vertexBase, int meshData, int threshold)
{
    int shift;
    int colorWord;
    BattleFxTexturedTriRecord *record;
    int fadeStart;
    int stepFactor;
    BattleFxShardTriPrim *primitive;
    int shardIndex;
    int i;
    int fadeVal;
    int numTris;

    numTris = *(int *)meshData & 0xFFFF;
    shardIndex = shard->recordIndex;
    fadeVal = 0;
    shift = 0xE - shard->drawMode;
    colorWord = 0x24808080;
    stepFactor = shard->scale.scaleX;
    fadeStart = shard->fadeStart;
    record = (BattleFxTexturedTriRecord *)(meshData + 4);
    primitive = (BattleFxShardTriPrim *)Gfx_GetPsxPacketScratchPtr();
    for (i = 0; i < numTris; i++, shardIndex++, record++) {
        if (g_BattleMagicQuake3ShardRecords[shardIndex].fadeCounter >= fadeStart) {
            fadeVal = (g_BattleMagicQuake3ShardRecords[shardIndex].fadeCounter - fadeStart) * 0xA0A0A;
            if (fadeVal > 8421504) {
                continue;
            }
        }
        *(Int64Pair *)&shard->velocityX = *(Int64Pair *)&g_BattleMagicQuake3ShardRecords[shardIndex].positionX;
        *(Int64Pair *)&shard->point0X = *(Int64Pair *)((char *)vertexBase + record->vertexOffset0);
        shard->point0X -= shard->velocityX;
        shard->point0Y -= shard->velocityY;
        shard->point0Z -= shard->velocityZ;
        *(Int64Pair *)&shard->point1X = *(Int64Pair *)((char *)vertexBase + record->vertexOffset1);
        shard->point1X -= shard->velocityX;
        shard->point1Y -= shard->velocityY;
        shard->point1Z -= shard->velocityZ;
        *(Int64Pair *)&shard->point2X = *(Int64Pair *)((char *)vertexBase + record->vertexOffset2);
        shard->point2X -= shard->velocityX;
        shard->point2Y -= shard->velocityY;
        shard->point2Z -= shard->velocityZ;
        shard->posX = (shard->velocityX * stepFactor >> 12) + shard->baseX;
        shard->posY = (shard->velocityY * stepFactor >> 12) + shard->baseY;
        shard->posZ = (shard->velocityZ * stepFactor >> 12) + shard->baseZ;
        if (g_BattleMagicQuake3ShardRecords[shardIndex].positionY < threshold) {
            shard->posY += g_BattleMagicQuake3ShardRecords[shardIndex].velocityY;
            if (g_BattleIsPaused == 0) {
                g_BattleMagicQuake3ShardRecords[shardIndex].rotationX += g_BattleMagicQuake3ShardRecords[shardIndex].rotationSpeedX;
                g_BattleMagicQuake3ShardRecords[shardIndex].rotationZ += g_BattleMagicQuake3ShardRecords[shardIndex].rotationSpeedZ;
                g_BattleMagicQuake3ShardRecords[shardIndex].velocityY += g_BattleMagicQuake3ShardRecords[shardIndex].accelerationY;
                (g_BattleMagicQuake3ShardRecords[shardIndex].fadeCounter)++;
            }
        }
        BattleFx_MagicQuake3BuildScaledRotationMatrix((BattleFxEulerAngles16 *)&g_BattleMagicQuake3ShardRecords[shardIndex].rotationX, &shard->rotation, &shard->scale);
        MultiplyMatrix(&shard->cameraMatrix, &shard->rotation, &shard->rotation);
        SetRotMatrix(&shard->rotation);
        SetTransMatrix(&shard->rotation);
        RefreshGlobalTransformState();
        StoreDeferredDrawArgs(&shard->point0X, &shard->point1X, &shard->point2X);
        ApplyDeferredDrawArgs();
        primitive->tag = primitive->tag & 0xFFFFFF | 0x7000000;
        primitive->gpuCode = 0x24;
        if (g_BattleMagicQuake3ShardRecords[shardIndex].fadeCounter < fadeStart) {
            primitive->color = colorWord;
        } else {
            primitive->color = colorWord - fadeVal | 0x26000000;
        }
        primitive->flags = record->uv1 | shard->flags;
        primitive->uv0Clut = record->uv0Clut;
        primitive->uv2 = record->uv2;
        Gfx_PsxStoreFrontFacing(&shard->frontFacing);
        if (shard->frontFacing > 0) {
            Gfx_ReadTransformOrderingDepth2(&shard->orderingDepth);
            Gfx_DrawPsxPrimitive(primitive);
        }
    }
    shard->recordIndex = shardIndex;
    shard->primitive = (int)primitive;
    return (int)record;
}

/*
 * Builds scaled rotation matrix from three Euler angles.
 */
// FUNCTION: FF7 0x00583ee3
void __cdecl BattleFx_MagicQuake3BuildScaledRotationMatrix(BattleFxEulerAngles16 *angles, BattleRotationMatrix *matrix, BattleFxFixedScaleVec *scaleVec)
{
    int cosA;
    int cy;
    int sx;
    int cz;
    int sy;
    int sxScale;
    int sz;
    int zScale;
    int innerScaleY;

    cosA = BattleFx_MagicQuake3LookupCosine(angles->angleX);
    cy = BattleFx_MagicQuake3LookupCosine(angles->angleY);
    cz = BattleFx_MagicQuake3LookupCosine(angles->angleZ);
    sx = BattleFx_MagicQuake3LookupSine(angles->angleX);
    sy = -BattleFx_MagicQuake3LookupSine(angles->angleY);
    sz = BattleFx_MagicQuake3LookupSine(angles->angleZ);
    sxScale = scaleVec->scaleX;
    innerScaleY = scaleVec->scaleY;
    zScale = scaleVec->scaleZ;
    matrix->m00 = (cz * cy >> 12) * sxScale >> 12;
    matrix->m10 = ((sz * cosA >> 12) - ((cz * sy >> 12) * sx >> 12)) * sxScale >> 12;
    matrix->m20 = ((sz * sx >> 12) + ((cz * sy >> 12) * cosA >> 12)) * sxScale >> 12;
    matrix->m01 = (-sz * cy >> 12) * innerScaleY >> 12;
    matrix->m11 = ((cz * cosA >> 12) + ((sz * sy >> 12) * sx >> 12)) * innerScaleY >> 12;
    matrix->m21 = ((cz * sx >> 12) - ((sz * sy >> 12) * cosA >> 12)) * innerScaleY >> 12;
    matrix->m02 = -sy * zScale >> 12;
    matrix->m12 = (-cy * sx >> 12) * zScale >> 12;
    matrix->m22 = (cy * cosA >> 12) * zScale >> 12;
}

/*
 * Sine table lookup helper with symmetry folding.
 */
// FUNCTION: FF7 0x0058409b
int __cdecl BattleFx_MagicQuake3LookupSine(int angle)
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
            local.value = g_BattleMagicQueigSineTable[angle];
        } else {
            local.value = g_BattleMagicQueigSineTable[0x800 - angle];
        }
        local.result = local.value;
    } else {
        if (angle < 0xC00) {
            local.neg = -g_BattleMagicQueigSineTable[angle - 2048];
        } else {
            local.neg = -g_BattleMagicQueigSineTable[0x1000 - angle];
        }
        local.result = local.neg;
    }
    return local.result;
}

/*
 * Cosine table lookup helper with symmetry folding.
 */
// FUNCTION: FF7 0x00584129
int __cdecl BattleFx_MagicQuake3LookupCosine(int angle)
{
    int magnitude;
    int cosine;
    int negValue;

    angle &= 0xFFF;
    if (angle < 0x800) {
        if (angle < 0x400) {
            magnitude = g_BattleMagicQueigSineTable[0x400 - angle];
        } else {
            magnitude = -g_BattleMagicQueigSineTable[angle - 1024];
        }
        cosine = magnitude;
    } else {
        if (angle < 0xC00) {
            negValue = -g_BattleMagicQueigSineTable[0xC00 - angle];
        } else {
            negValue = g_BattleMagicQueigSineTable[angle - 3072];
        }
        cosine = negValue;
    }
    return cosine;
}

/*
 * Renders animated quad shards for Queig mesh.
 */
// FUNCTION: FF7 0x005841b4
int __cdecl BattleFx_MagicQuake3DrawShardQuads(BattleFxQuake3Shard *shard, void *vertexBase, int meshData, int threshold)
{
    int shift;
    int colorWord;
    BattleFxShardQuadSlot *record;
    int fadeStart;
    BattleFxShardQuadPrim *primitive;
    int shardIndex;
    int i;
    int speedScale;
    int fadeVal;
    int numQuads;

    numQuads = *(int *)meshData & 0xFFFF;
    shardIndex = shard->recordIndex;
    fadeVal = 0;
    shift = 0xE - shard->drawMode;
    colorWord = 0x2C808080;
    speedScale = shard->scale.scaleX;
    fadeStart = shard->fadeStart;
    record = (BattleFxShardQuadSlot *)(meshData + 4);
    primitive = (BattleFxShardQuadPrim *)Gfx_GetPsxPacketScratchPtr();
    for (i = 0; i < numQuads; i++, shardIndex++, record++) {
        if (g_BattleMagicQuake3ShardRecords[shardIndex].fadeCounter >= fadeStart) {
            fadeVal = (g_BattleMagicQuake3ShardRecords[shardIndex].fadeCounter - fadeStart) * 0xA0A0A;
            if (fadeVal > 8421504) {
                continue;
            }
        }
        *(Int64Pair *)&shard->velocityX = *(Int64Pair *)&g_BattleMagicQuake3ShardRecords[shardIndex].positionX;
        *(Int64Pair *)&shard->point0X = *(Int64Pair *)((char *)vertexBase + record->vertex0Offset);
        shard->point0X -= shard->velocityX;
        shard->point0Y -= shard->velocityY;
        shard->point0Z -= shard->velocityZ;
        *(Int64Pair *)&shard->point1X = *(Int64Pair *)((char *)vertexBase + record->vertex1Offset);
        shard->point1X -= shard->velocityX;
        shard->point1Y -= shard->velocityY;
        shard->point1Z -= shard->velocityZ;
        *(Int64Pair *)&shard->point2X = *(Int64Pair *)((char *)vertexBase + record->vertex2Offset);
        shard->point2X -= shard->velocityX;
        shard->point2Y -= shard->velocityY;
        shard->point2Z -= shard->velocityZ;
        *(Int64Pair *)&shard->point3X = *(Int64Pair *)((char *)vertexBase + record->vertex3Offset);
        shard->point3X -= shard->velocityX;
        shard->point3Y -= shard->velocityY;
        shard->point3Z -= shard->velocityZ;
        shard->posX = (shard->velocityX * speedScale >> 12) + shard->baseX;
        shard->posY = (shard->velocityY * speedScale >> 12) + shard->baseY;
        shard->posZ = (shard->velocityZ * speedScale >> 12) + shard->baseZ;
        if (g_BattleMagicQuake3ShardRecords[shardIndex].positionY < threshold) {
            shard->posY += g_BattleMagicQuake3ShardRecords[shardIndex].velocityY;
            if (g_BattleIsPaused == 0) {
                g_BattleMagicQuake3ShardRecords[shardIndex].rotationX += g_BattleMagicQuake3ShardRecords[shardIndex].rotationSpeedX;
                g_BattleMagicQuake3ShardRecords[shardIndex].rotationZ += g_BattleMagicQuake3ShardRecords[shardIndex].rotationSpeedZ;
                g_BattleMagicQuake3ShardRecords[shardIndex].velocityY += g_BattleMagicQuake3ShardRecords[shardIndex].accelerationY;
                (g_BattleMagicQuake3ShardRecords[shardIndex].fadeCounter)++;
            }
        }
        BattleFx_MagicQuake3BuildScaledRotationMatrix((BattleFxEulerAngles16 *)&g_BattleMagicQuake3ShardRecords[shardIndex].rotationX, &shard->rotation, &shard->scale);
        MultiplyMatrix(&shard->cameraMatrix, &shard->rotation, &shard->rotation);
        SetRotMatrix(&shard->rotation);
        SetTransMatrix(&shard->rotation);
        RefreshGlobalTransformState();
        StoreDeferredDrawArgs(&shard->point0X, &shard->point1X, &shard->point2X);
        ApplyDeferredDrawArgs();
        primitive->tag = primitive->tag & 0xFFFFFF | 0x9000000;
        primitive->gpuCode = 0x2C;
        if (g_BattleMagicQuake3ShardRecords[shardIndex].fadeCounter < fadeStart) {
            primitive->color = colorWord;
        } else {
            primitive->color = colorWord - fadeVal | 0x2E000000;
        }
        primitive->flags = record->flags | shard->flags;
        primitive->uv0Clut = record->uv0Clut;
        primitive->uv2 = record->uv2;
        primitive->uv3 = record->uv3;
        Gfx_PsxStoreFrontFacing(&shard->frontFacing);
        if (shard->frontFacing > 0) {
            SetPendingResourceHandle((GfxPsxShortVertexSlot *)&shard->point3X);
            ApplyPendingResourceHandle();
            Gfx_ReadTransformOrderingDepth2(&shard->orderingDepth);
            Gfx_DrawPsxPrimitive(primitive);
        }
    }
    shard->recordIndex = shardIndex;
    shard->primitive = (int)primitive;
    return (int)record;
}

/*
 * Updates physics and renders fading quad particles for Queig.
 */
// FUNCTION: FF7 0x00584744
void __cdecl BattleFx_MagicQuake3FadingQuadParticleTask(void)
{
    int color;
    BattleFxDebrisParticle *particle;

    particle = (BattleFxDebrisParticle *)BATTLE_CURRENT_TASK_SLOT;
    g_BattleMagicQuake3SpriteDrawReq.request.fadeLevel = particle->fadeLevel;
    g_BattleMagicQuake3TransformMatrix[0] = particle->heightOffset;
    g_BattleMagicQuake3TransformMatrix[4] = particle->heightOffset;
    BattleFx_MakeViewSpacePointPushed(&particle->posX, -(particle->heightOffset >> 4), (Vec3sPacked *)g_BattleMagicQuake3TransformMatrix);
    SetRotMatrix(g_BattleMagicQuake3TransformMatrix);
    SetTransMatrix(g_BattleMagicQuake3TransformMatrix);
    if (particle->step > 3) {
        color = 0x2E808080;
        color -= (particle->step - 4) * 2105376;
        g_BattleMagicQuake3SpriteDrawReq.request.sourcePtr = color;
    }
    g_BattleMagicQuake3SpriteDrawReq.request.resource = Gfx_ModelTableGetSpriteObject(5, g_BattleMagicQuake3LoadedResTable);
    g_BattleFxActiveDrawListPtr = BattleFx_SubmitSpriteQuadDraw((BattleFxSpriteQuadRequest *)&g_BattleMagicQuake3SpriteDrawReq.request, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleFxActiveDrawListPtr);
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
 * Renders ground-aligned textured quad for Queig.
 */
// FUNCTION: FF7 0x0058488b
void __cdecl BattleFx_MagicQuake3GroundQuadTask(void)
{
#pragma pack(push, 1)
    /* Locals by stack slot: see FRAME UNION in lib/codegen.h. */
    union {
        unsigned char storage[116];
        SVECTOR rotX;
        struct { unsigned char pad_to_8[0x8]; int projectOutB; };
        struct { unsigned char pad_to_C[0xC]; BattleFxQuake3GroundQuadRecord *groundRecord; };
        struct { unsigned char pad_to_10[0x10]; SVECTOR stripDx; };
        struct { unsigned char pad_to_1C[0x1C]; SVECTOR shardCx; };
        struct { unsigned char pad_to_24[0x24]; SVECTOR stripBx; };
        struct { unsigned char pad_to_2C[0x2C]; BattleFxGroundTilePacket *groundPacket; };
        struct { unsigned char pad_to_30[0x30]; SVECTOR shardAx; };
        struct { unsigned char pad_to_38[0x38]; PsxMatrix modelMatrix; };
        struct { unsigned char pad_to_58[0x58]; int projectResult; };
        struct { unsigned char pad_to_5C[0x5C]; int projectOutA; };
    } frame;
#pragma pack(pop)

    frame.groundRecord = (BattleFxQuake3GroundQuadRecord *)BATTLE_CURRENT_TASK_SLOT;
    frame.rotX.vx = 0;
    frame.rotX.vy = 0;
    frame.rotX.vz = 0;
    RotMatrixXYZ(&frame.rotX, &frame.modelMatrix);
    frame.modelMatrix.t[0] = frame.groundRecord->posX;
    frame.modelMatrix.t[1] = frame.groundRecord->posY;
    frame.modelMatrix.t[2] = frame.groundRecord->posZ;
    MultiplyMatrix(&g_BattleCameraTransform, &frame.modelMatrix, &frame.modelMatrix);
    SetRotMatrix(&frame.modelMatrix);
    SetTransMatrix(&frame.modelMatrix);
    RefreshGlobalTransformState();
    frame.groundPacket = (BattleFxGroundTilePacket *)g_BattleFxActiveDrawListPtr;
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
    frame.projectResult = Gfx_ProjectQuadToScreen(&frame.shardAx, &frame.stripBx, &frame.shardCx, &frame.stripDx, &frame.groundPacket->screenXy0, &frame.groundPacket->screenXy1, &frame.groundPacket->screenXy2, &frame.groundPacket->screenXy3, &frame.projectOutA, &frame.projectOutB);
    frame.groundPacket->tag = frame.groundPacket->tag & 0xFFFFFF | 0x9000000;
    frame.groundPacket->gpuCode = 0x2C;
    frame.groundPacket->command = 0x2E808080;
    frame.groundPacket->tpage = 0x2D;
    frame.groundPacket->clut = 0x7A88;
    frame.groundPacket->uv0 = 0x8000;
    frame.groundPacket->uv1 = 0x8080;
    frame.groundPacket->uv2 = 0xFF00;
    frame.groundPacket->uv3 = 0xFF80;
    Gfx_SetPsxPrimQuadState(0xB, 4, (GfxPsxSpriteQuadState *)(Gfx_ModelTableGetSpriteObject(6, g_BattleMagicQuake3LoadedResTable)));
    Gfx_SetPsxPrimQuadState(0xB, 1, (GfxPsxSpriteQuadState *)(Gfx_ModelTableGetSpriteObject(7, g_BattleMagicQuake3LoadedResTable)));
    Gfx_DrawPsxPrimitive(frame.groundPacket);
    g_BattleFxActiveDrawListPtr = (int)frame.groundPacket;
    frame.groundRecord->ownerSlot = BATTLE_TASK_FREE;
}

/*
 * Updates and renders pulsing indexed model for Queig.
 */
// FUNCTION: FF7 0x00584a5e
void __cdecl BattleFx_MagicQuake3PulsingIndexedModelTask(void)
{
#pragma pack(push, 1)
    /* Locals by stack slot: see FRAME UNION in lib/codegen.h. */
    union {
        unsigned char storage[76];
        SVECTOR rotX;
        struct { unsigned char pad_to_8[0x8]; BattleFxQuake3PulseRecord *pulseRecord; };
        struct { unsigned char pad_to_14[0x14]; int pulseLevel; };
        struct { unsigned char pad_to_18[0x18]; PsxMatrix modelMatrix; };
        struct { unsigned char pad_to_38[0x38]; BattleFxModelDraw *modelDraw; };
        struct { unsigned char pad_to_3C[0x3C]; VECTOR scaleVec; };
    } frame;
#pragma pack(pop)

    frame.pulseRecord = (BattleFxQuake3PulseRecord *)BATTLE_CURRENT_TASK_SLOT;
    frame.rotX.vx = 0;
    frame.rotX.vy = frame.pulseRecord->angle + frame.pulseRecord->angleOffset;
    frame.rotX.vz = 0;
    RotMatrixXYZ(&frame.rotX, &frame.modelMatrix);
    frame.modelMatrix.t[0] = frame.pulseRecord->posX;
    frame.modelMatrix.t[1] = frame.pulseRecord->posY;
    frame.modelMatrix.t[2] = frame.pulseRecord->posZ;
    if (frame.pulseRecord->timer < 7) {
        frame.pulseLevel = frame.pulseRecord->baseLevel - frame.pulseRecord->levelStep * (7 - frame.pulseRecord->timer);
    } else if (frame.pulseRecord->timer < 9) {
        frame.pulseLevel = frame.pulseRecord->baseLevel;
    } else {
        frame.pulseLevel = frame.pulseRecord->baseLevel - frame.pulseRecord->levelStep * (frame.pulseRecord->timer - 9);
    }
    frame.scaleVec.vx = frame.pulseLevel;
    frame.scaleVec.vy = 0x1000 /* 1.0 */;
    frame.scaleVec.vz = frame.pulseRecord->baseLevel;
    ScaleMatrix(&frame.modelMatrix, &frame.scaleVec);
    MultiplyMatrix(&g_BattleCameraTransform, &frame.modelMatrix, &frame.modelMatrix);
    SetRotMatrix(&frame.modelMatrix);
    SetTransMatrix(&frame.modelMatrix);
    frame.modelDraw = (BattleFxModelDraw *)Gfx_GetPsxScratchpadPtr(0);
    frame.modelDraw->modelGroup = Gfx_ModelTableGetRenderObject(g_BattleMagicQuake3ModelIndices[frame.pulseRecord->modelIndex], g_BattleMagicQuake3LoadedResTable);
    frame.modelDraw->flags = 8;
    frame.modelDraw->uvScroll = 0;
    frame.modelDraw->fadeLevel = 128;
    frame.modelDraw->stateFlags = 0x20;
    frame.modelDraw->texturePageBits = 0;
    g_BattleFxActiveDrawListPtr = BattleFx_SubmitModelDraw(frame.modelDraw, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleFxActiveDrawListPtr);
    if (frame.pulseRecord->timer >= 16) {
        frame.pulseRecord->ownerSlot = BATTLE_TASK_FREE;
    }
    if (g_BattleIsPaused != 0) {
        return;
    }
    frame.pulseRecord->angle -= 0x40;
    (frame.pulseRecord->timer)++;
}

/*
 * Timeline task driving single-target Queig effect.
 */
// FUNCTION: FF7 0x00584c4f
void __cdecl BattleFx_MagicQuake3SingleTargetTimelineTask(void)
{
    BattleFxQuake3BurstSprite *pBurst;
    BattleFxQuake3BurstTimeline *task;

    if (g_BattleIsPaused)
        return;
    task = (BattleFxQuake3BurstTimeline *)&g_BattleTaskSlotBuffer.mainSlots[g_BattleActiveTaskSlotIdx];
    /* Numeric burst-delay table index. */
    switch (task->burstIndexA) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
        if (task->timer < g_BattleMagicQueigBurstFrameDelays3[task->burstIndexA])
            break;
        pBurst = (BattleFxQuake3BurstSprite *)BATTLE_NEW_TASK_SLOT(BattleFx_MagicQuake3PulsingIndexedModelTask);
        pBurst->clearedWord = 0;
        *(BattleSchedulePair *)&pBurst->posX = *(BattleSchedulePair *)&task->originX;
        pBurst->angle = 0;
        pBurst->scale = g_BattleMagicQueigBurstScales3[task->burstIndexA];
        pBurst->burstSize = ((task->size * g_BattleMagicQueigBurstScaleRates3[task->burstIndexA] >> 12) << 12) / 2500;
        pBurst->burstIndex = task->burstIndexA & 3;
        pBurst->growStep = pBurst->burstSize / 7;
        task->burstIndexA += 1;
        break;
    default:
        task->ownerSlot = BATTLE_TASK_FREE;
    }
    if (task->timer == 8) {
        pBurst = (BattleFxQuake3BurstSprite *)BATTLE_NEW_TASK_SLOT(BattleFx_MagicQuake3SingleTargetBurstModelTask);
        *(BattleSchedulePair *)&pBurst->posX = *(BattleSchedulePair *)&task->originX;
        pBurst->burstSize = 0;
        pBurst->burstIndex = task->size / 12;
        pBurst->morphWeight = 0;
        pBurst->growStep = 1024;
        BattleFx_MagicQuake3BuildMeshVertexDeltas(g_BattleMagicQuake3MeshPayload.seedVertices, g_BattleMagicQuake3ReferenceVertices, g_BattleMagicQuake3MeshVertexDeltas);
    }
    task->timer += 1;
}

#pragma pack(push, 1)

/*
 * Single-target burst model animation task for Queig.
 */
// FUNCTION: FF7 0x00584e14
void __cdecl BattleFx_MagicQuake3SingleTargetBurstModelTask(void)
{
    struct {
        short rotation[3];
        short pad;
        BattleFxQuake3BurstSprite *slot;
        BattleFxDebrisParticle *output;
        int choice;
        int scaleY;
        BattleFxQuake3Shard *buffer;
        int scale;
        PsxMatrix matrix;
        short pad2;
        BattleFxQuake3MeshDraw *packet;
        int vector[3];
        int unused;
    } frame; /* Stack frame layout: see FRAME UNION in lib/codegen.h. */
    frame.slot = (BattleFxQuake3BurstSprite *)BATTLE_CURRENT_TASK_SLOT;
    frame.scale = (frame.slot->burstSize << 12) / 1450;
    if (frame.slot->timer < 12)
        frame.scaleY = 16;
    else if (frame.slot->timer < 16)
        frame.scaleY = frame.scale - (frame.scale / 4) * (16 - frame.slot->timer);
    else
        frame.scaleY = frame.scale;
    if (frame.slot->timer < 24) {
        frame.rotation[2] = 0;
        frame.rotation[1] = frame.rotation[2];
        frame.rotation[0] = frame.rotation[1];
        RotMatrixXYZ(frame.rotation, &frame.matrix);
        frame.matrix.t[0] = frame.slot->posX;
        frame.matrix.t[1] = frame.slot->posY;
        frame.matrix.t[2] = frame.slot->posZ;
        frame.vector[0] = frame.scale;
        frame.vector[1] = frame.scaleY;
        frame.vector[2] = frame.scale;
        ScaleMatrix(&frame.matrix, (void *)frame.vector);
        MultiplyMatrix(&g_BattleCameraTransform, &frame.matrix, &frame.matrix);
        SetRotMatrix(&frame.matrix);
        SetTransMatrix(&frame.matrix);
        RefreshGlobalTransformState();
        frame.packet = (BattleFxQuake3MeshDraw *)Gfx_GetPsxScratchpadPtr(0);
        frame.packet->meshData = (int)&g_BattleMagicQuake3MeshPayload;
        frame.packet->flags = 0;
        frame.packet->unused08 = 0;
        frame.packet->vertexShade = 0x80;
        frame.packet->attrBits = 0;
        frame.packet->unused0E = 0;
        Gfx_SetPsxPrimQuadState(9, 4, (GfxPsxSpriteQuadState *)(Gfx_ModelTableGetSpriteObject(8, g_BattleMagicQuake3LoadedResTable)));
        Gfx_SetPsxPrimQuadState(9, 1, (GfxPsxSpriteQuadState *)(Gfx_ModelTableGetSpriteObject(9, g_BattleMagicQuake3LoadedResTable)));
        Gfx_SetPsxPrimQuadState(11, 4, (GfxPsxSpriteQuadState *)(Gfx_ModelTableGetSpriteObject(10, g_BattleMagicQuake3LoadedResTable)));
        Gfx_SetPsxPrimQuadState(11, 1, (GfxPsxSpriteQuadState *)(Gfx_ModelTableGetSpriteObject(11, g_BattleMagicQuake3LoadedResTable)));
        g_BattleFxActiveDrawListPtr = BattleFx_MagicQuake3DrawPsxMesh(frame.packet, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 12, g_BattleFxActiveDrawListPtr);
    } else {
        frame.buffer = (BattleFxQuake3Shard *)Gfx_GetPsxScratchpadPtr(0);
        frame.buffer->meshBase = (int)&g_BattleMagicQuake3MeshPayload;
        frame.buffer->orderingTable = g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED;
        frame.buffer->drawMode = 12;
        frame.buffer->primitive = g_BattleFxActiveDrawListPtr;
        frame.buffer->fadeStart = 3;
        frame.buffer->cameraMatrix = *(PsxMatrix *)(int *)&g_BattleCameraTransform;
        frame.buffer->scale.scaleZ = frame.scale;
        frame.buffer->scale.scaleY = frame.scale;
        frame.buffer->scale.scaleX = frame.scale;
        *(BattleSchedulePair *)&frame.buffer->baseX = *(BattleSchedulePair *)&frame.slot->posX;
        g_BattleFxActiveDrawListPtr = BattleFx_MagicQuake3DrawShardMesh(frame.buffer, frame.slot->timer - 24);
    }
    if (frame.slot->timer >= 43)
        frame.slot->ownerSlot = BATTLE_TASK_FREE;
    if (g_BattleIsPaused != 0)
        return;
    if (frame.slot->timer == 24) {
        for (frame.scale = 0; frame.scale < 10; frame.scale++) {
            if (g_BattleMagicQuake3TargetMask & (1 << frame.scale))
                Battle_PostActorHitOrHurtMessage(frame.scale);
        }
    }
    if (frame.slot->timer < 12) {
        frame.slot->burstSize += frame.slot->burstIndex;
        frame.choice = rand() % 4;
        for (frame.scaleY = 0; frame.scaleY < 3; frame.scaleY++) {
            frame.output = (BattleFxDebrisParticle *)&g_BattleTaskSlotBuffer.mainSlots[Battle_AllocateResourceSlot(BattleFx_MagicQuake3FadingQuadParticleTask)];
            frame.scale = frame.slot->burstSize >> 1;
            frame.output->posX = frame.slot->posX + rand() % (frame.scale * 2) - frame.scale;
            frame.output->position = frame.slot->posY - rand() % (frame.scale >> 3);
            frame.output->posZ = frame.slot->posZ + rand() % (frame.scale * 2) - frame.scale;
            frame.output->fadeWord = ((frame.choice + frame.scaleY) & 3) << 5;
            frame.output->heightOffset = (rand() % 4) * 1365 + 1024;
            frame.output->velocity = frame.output->fadeWord + frame.slot->timer * 2 - 384;
            frame.output->acceleration = rand() % 12 + frame.slot->timer + 12;
            frame.output->fadeWord += 0x80;
        }
    } else if (frame.slot->timer >= 15 && frame.slot->timer < 20) {
        BattleFx_MagicQuake3CopyMeshVertices(g_BattleMagicQuake3MeshPayload.seedVertices);
        BattleFx_MagicQuake3AddScaledMeshVertexDeltas(g_BattleMagicQuake3MeshPayload.vertices, g_BattleMagicQuake3MeshVertexDeltas, 97, frame.slot->morphWeight);
        frame.slot->morphWeight += frame.slot->growStep;
        if (frame.slot->morphWeight > 4096)
            frame.slot->morphWeight = 0x1000;
    }
    ++frame.slot->timer;
}
} /* extern "C" */
