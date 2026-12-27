// src/ff7/src/battle/battle_fx_special_petrify_effect.cpp
/* Enemy Special Attack [87]: Petrify / Stone Stare (orig. SPECIAL/SEKIKA, 石化) */
// Original: unknown (no retail __FILE__ path names this TU)
// Contents: Battle special effect 'Sekika': loads its resources, spawns a per-target timeline task,
//   and runs the particle, sprite, growing-model, orbit, spiral and per-face offset model sub-tasks
//   that make up the effect.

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

struct BattleFxPetrifyDrawPrim;
struct BattleFxFreezeBreathDrawRecord;
struct GfxPsxSpriteQuadState;
struct BattleFxModelDraw;
#pragma intrinsic(memset)
#pragma intrinsic(memcpy)

// clang-format off
// GLOBAL: FF7 0x0089b0b8
unsigned char g_rawData_0089b0b8[8] EXE_DATA;
// GLOBAL: FF7 0x0089b0c0
unsigned char g_rawData_0089b0c0[332] EXE_DATA;
unsigned char g_rawData_0089b20c[4] = {0x07, 0x00, 0x2e, 0x00};
// GLOBAL: FF7 0x0089b210
unsigned char g_rawData_0089b210[128] EXE_DATA;
// GLOBAL: FF7 0x0089b290
unsigned char g_BattleFxSpecialPetrifyEffectDataPool[8] EXE_DATA;
// GLOBAL: FF7 0x0089b298
unsigned char g_rawData_0089b298[332] EXE_DATA;
unsigned char g_rawData_0089b3e4[4] = {0x0e, 0x00, 0x2e, 0x00};
// GLOBAL: FF7 0x0089b3e8
unsigned char g_rawData_0089b3e8[240] EXE_DATA;
// GLOBAL: FF7 0x0089b4d8
unsigned char g_BattleFxSpecialPetrifyEffectDataPool2[8] EXE_DATA;
// GLOBAL: FF7 0x0089b4e0
unsigned char g_rawData_0089b4e0[332] EXE_DATA;
unsigned char g_rawData_0089b62c[4] = {0x15, 0x00, 0x2e, 0x00};
// GLOBAL: FF7 0x0089b630
unsigned char g_rawData_0089b630[352] EXE_DATA;
// GLOBAL: FF7 0x0089b790
unsigned char g_BattleFxSpecialPetrifyEffectDataPool3[8] EXE_DATA;
// GLOBAL: FF7 0x0089b798
unsigned char g_rawData_0089b798[332] EXE_DATA;
unsigned char g_rawData_0089b8e4[4] = {0x21, 0x00, 0x2e, 0x00};
// GLOBAL: FF7 0x0089b8e8
unsigned char g_rawData_0089b8e8[544] EXE_DATA;
// GLOBAL: FF7 0x0089bb08
unsigned char g_BattleFxSpecialPetrifyEffectDataPool4[8] EXE_DATA;
// GLOBAL: FF7 0x0089bb10
unsigned char g_rawData_0089bb10[332] EXE_DATA;
unsigned char g_rawData_0089bc5c[4] = {0x35, 0x00, 0x2e, 0x00};
// GLOBAL: FF7 0x0089bc60
unsigned char g_rawData_0089bc60[864] EXE_DATA;
// GLOBAL: FF7 0x0089bfc0
unsigned char g_BattleFxSpecialPetrifyEffectDataPool5[8] EXE_DATA;
// GLOBAL: FF7 0x0089bfc8
unsigned char g_rawData_0089bfc8[332] EXE_DATA;
unsigned char g_rawData_0089c114[4] = {0x41, 0x00, 0x2e, 0x00};
// GLOBAL: FF7 0x0089c118
unsigned char g_rawData_0089c118[1056] EXE_DATA;
// GLOBAL: FF7 0x0089c538
unsigned char g_BattleFxSpecialPetrifyEffectDataPool6[8] EXE_DATA;
// GLOBAL: FF7 0x0089c540
unsigned char g_rawData_0089c540[332] EXE_DATA;
unsigned char g_rawData_0089c68c[4] = {0x47, 0x00, 0x2e, 0x00};
// GLOBAL: FF7 0x0089c690
unsigned char g_rawData_0089c690[1152] EXE_DATA;
// GLOBAL: FF7 0x0089cb10
unsigned char g_BattleFxSpecialPetrifyEffectDataPool7[8] EXE_DATA;
// GLOBAL: FF7 0x0089cb18
unsigned char g_rawData_0089cb18[336] EXE_DATA;
// GLOBAL: FF7 0x0089cc68
unsigned char g_rawData_0089cc68[1296] EXE_DATA;
// GLOBAL: FF7 0x0089d178
int g_BattleSpecPetrifyResourceDef = 0x001900B1;
int g_BattleSpecPetrifyResourceDefHeadPtr[1] = {
    (int)((char *)&g_BattleFxSpecialPetrifyEffectResourceNames + 0x0)
};
// GLOBAL: FF7 0x0089d180
int g_BattleSpecPetrifyResourceDefDataTail[88] EXE_DATA = {
    0x0, 0x0, 0x0, 0, (int)((char *)&g_BattleFxSpecialPetrifyEffectResourceNames + 0xc), 0x0,
    0x0, 0x0, 0, (int)((char *)&g_BattleFxSpecialPetrifyEffectResourceNames + 0x18), 0x0, 0x0,
    0x0, 0, (int)((char *)&g_BattleFxSpecialPetrifyEffectResourceNames + 0x24), 0x0, 0x0, 0x0,
    0, (int)((char *)&g_BattleFxSpecialPetrifyEffectResourceNames + 0x2c), 0x0, 0x0, 0x0, 0,
    (int)((char *)&g_BattleFxSpecialPetrifyEffectResourceNames + 0x34), 0x0, 0x0, 0x0, 0, (int)((char *)&g_BattleFxSpecialPetrifyEffectResourceNames + 0x3c),
    0x0, 0x0, 0x0, 0, (int)((char *)&g_BattleFxSpecialPetrifyEffectResourceNames + 0x44), 0x0,
    0x0, 0x0, 0, (int)((char *)&g_BattleFxSpecialPetrifyEffectResourceNames + 0x4c), 0x0, 0x0,
    0x0, 0, (int)((char *)&g_BattleFxSpecialPetrifyEffectResourceNames + 0x54), 0x0, 0x0, 0x0,
    0, (int)((char *)&g_BattleFxSpecialPetrifyEffectResourceNames + 0x5c), 0x0, 0x0, 0x0, 0,
    (int)((char *)&g_BattleFxSpecialPetrifyEffectResourceNames + 0x64), (int)((char *)&g_BattleFxSpecialPetrifyEffectResourceNames + 0x70), 0x0, 0x0, 0, (int)((char *)&g_BattleFxSpecialPetrifyEffectResourceNames + 0x7c),
    (int)((char *)&g_BattleFxSpecialPetrifyEffectResourceNames + 0x88), 0x0, 0x0, 0, (int)((char *)&g_BattleFxSpecialPetrifyEffectResourceNames + 0x94), (int)((char *)&g_BattleFxSpecialPetrifyEffectResourceNames + 0xa0),
    0x0, 0x0, 0, (int)((char *)&g_BattleFxSpecialPetrifyEffectResourceNames + 0xac), (int)((char *)&g_BattleFxSpecialPetrifyEffectResourceNames + 0xb8), 0x0,
    0x0, 0, (int)((char *)&g_BattleFxSpecialPetrifyEffectResourceNames + 0xc4), (int)((char *)&g_BattleFxSpecialPetrifyEffectResourceNames + 0xd0), 0x0, 0x0,
    0, 0x0, (int)((char *)&g_BattleFxSpecialPetrifyEffectResourceNames + 0xdc), 0x0, 0x0, 0,
    (int)((char *)&g_BattleFxSpecialPetrifyEffectResourceNames + 0xe8), 0x0, 0x0, 0x0
};
// GLOBAL: FF7 0x0089d2e0
struct BattleSpecPetrifySpriteRequest1 g_BattleSpecPetrifySpriteRequest1 EXE_DATA;
// Resource indices of the three variant sprites, selected by the sprite's animIndex.
// GLOBAL: FF7 0x0089d300
int g_BattleSpecPetrifyAnimData1[4] EXE_DATA;
// clang-format off
#undef g_BattleSpecPetrifySpriteRequest2
// GLOBAL: FF7 0x0089d310
struct BattleSpecPetrifySpriteRequest2 g_BattleSpecPetrifySpriteRequest2 EXE_DATA;
unsigned char g_rawData_0089d33c[4] = {0x20, 0x00, 0x00, 0x00};
// GLOBAL: FF7 0x0089d340
int g_BattleSpecPetrifyGrowingModelAngles = 64512;
// GLOBAL: FF7 0x0089d348
struct BattleSpecPetrifySpriteRequest3 g_BattleSpecPetrifySpriteRequest3 EXE_DATA;
unsigned char g_rawData_0089d374[4] = {0x20, 0x00, 0x00, 0x00};
// clang-format on
// GLOBAL: FF7 0x0089d378
int g_BattleSpecPetrifyFaceOffsetTable = 0x0089B0B8;
#define g_BattleSpecPetrifyFaceOffsets (&g_BattleSpecPetrifyFaceOffsetTable)
int g_BattleSpecPetrifyFaceOffsetTableHeadPtr[1] = {
    (int)((char *)&g_BattleFxSpecialPetrifyEffectDataPool + 0x0)
};
int g_BattleSpecPetrifyFaceOffsetTableDataTail[6] = {
    (int)((char *)&g_BattleFxSpecialPetrifyEffectDataPool2 + 0x0), (int)((char *)&g_BattleFxSpecialPetrifyEffectDataPool3 + 0x0), (int)((char *)&g_BattleFxSpecialPetrifyEffectDataPool4 + 0x0), (int)((char *)&g_BattleFxSpecialPetrifyEffectDataPool5 + 0x0), (int)((char *)&g_BattleFxSpecialPetrifyEffectDataPool6 + 0x0), (int)((char *)&g_BattleFxSpecialPetrifyEffectDataPool7 + 0x0)
};
// Model resource indices of the per-face model's growth frames, indexed by frame >> 1 (capped at 7).
// GLOBAL: FF7 0x0089d398
int g_BattleSpecPetrifyAnimData2[8] EXE_DATA;
// clang-format off
// GLOBAL: FF7 0x0089d3b8
struct BattleSpecPetrifySpriteRequest4 g_BattleSpecPetrifySpriteRequest4 EXE_DATA;
unsigned char g_BattleFxSpecialPetrifyEffectResourceNames[244] =
    "SARCHI.RSD\0\0"
    "SARCHI1.RSD\0"
    "HIKARI.RSD\0\0"
    "KO1.RSD\0"
    "KO2.RSD\0"
    "KO3.RSD\0"
    "KO4.RSD\0"
    "KO5.RSD\0"
    "KO6.RSD\0"
    "KO7.RSD\0"
    "KO8.RSD\0"
    "HIT1.TIM\0\0\0\0"
    "HIT11.SPT\0\0\0"
    "BAKU1.TIM\0\0\0"
    "BAKU11.SPT\0\0"
    "HIKARI1.TIM\0"
    "HIKARI1.SPT\0"
    "HIKARI1.TIM\0"
    "HIKARI2.SPT\0"
    "HIKARI1.TIM\0"
    "HIKARI3.SPT\0"
    "JO_A.SPT\0\0\0\0"
    "ISI1.TIM";
// clang-format on
// Velocities of the 128 bouncing particles (x, y, z per particle).
// GLOBAL: FF7 0x00b5a868
struct BattlePetrifyParticle g_BattleSpecPetrifyBuffer1[129] = {0};
// GLOBAL: FF7 0x00b5ac70
PsxMatrix g_BattleSpecPetrifyLookBasis = {0};
// GLOBAL: FF7 0x00b5ac90
struct BattleSpecPetrifyCoordData g_BattleSpecPetrifyCoordData = {0};
// GLOBAL: FF7 0x00b5ac94
short g_BattleSpecPetrifyDeltaZ = 0;
// Positions of the 128 bouncing particles (x, y, z per particle); also the face offsets of the per-face model.
// GLOBAL: FF7 0x00b5ac98
struct BattlePetrifyParticle g_BattleSpecPetrifyBuffer2[130] = {0};
// GLOBAL: FF7 0x00b5b0a8
int g_BattleSpecPetrifyDrawListHead = 0;
unsigned char g_bssPad_00b5b0ac[4] = {0};
unsigned char g_bssPad_00b5b0b0[8] = {0};
// GLOBAL: FF7 0x00b5b0b8
struct GfxTableCursor *g_BattleSpecPetrifyLoadedResTable = 0;
// GLOBAL: FF7 0x00b5b0bc
short g_BattleSpecPetrifyActiveCount = 0;
// GLOBAL: FF7 0x00b5b0c0
int g_BattleSpecPetrifyFaceSpinAngles = 0;
unsigned char g_bssPad_00b5b0c4[4] = {0};
// clang-format on


/*
 * Loads the SPECIAL/SEKIKA model table, unless the battle scene is missing or the table is already
 * loaded: builds a default-duration request and creates resource type 18 from
 * g_BattleSpecPetrifyResourceDef.
 */
// FUNCTION: FF7 0x0051c410
void __cdecl BattleFx_SpecialLoadResPetrify(void)
{
    GfxModelTableBank *ownerHandle;
    GfxResourceRequest recBlock;
    int kind;
    char pathDstBuf[200];
    GfxResourceRequest *pRequest;
    int resourceDefAddr;

    if (g_pBattle3dScene != 0 && g_BattleSpecPetrifyLoadedResTable == 0) {
        kind = 0x12;
        resourceDefAddr = (int)&g_BattleSpecPetrifyResourceDef;
        ownerHandle = (GfxModelTableBank *)(g_pBattle3dScene->modelTableBank);
        pRequest = &recBlock;
        Gfx_InitResourceRequest(pRequest);
        pRequest->groupTag = 0;
        // STRING: FF7 0x0089d4bc
        pRequest->resourcePath = BattleFx_BuildResourcePath("SPECIAL/SEKIKA", pathDstBuf);
        Gfx_LoadModelTableIfAbsent(kind, resourceDefAddr, pRequest, &g_BattleSpecPetrifyLoadedResTable, ownerHandle);
    }
}

/*
 * Entry point of the Sekika special effect: loads its resources, clears
 * g_BattleSpecPetrifyActiveCount, then starts the effect for actorMask and sourceIndex.
 */
// FUNCTION: FF7 0x0051c4a0
void __cdecl BattleFx_SpecialEnterPetrify(int targetMask, int actorIdx)
{
    BattleFx_SpecialLoadResPetrify();
    g_BattleSpecPetrifyActiveCount = 0;
    BattleFx_SpecialBeginPetrify(targetMask, actorIdx);
}

/*
 * Queues BattleFx_SpecialSpawnPetrifyPerTarget for each actor in actorMask (interval 4),
 * clears the timeline's color channels, starts a fixed-point ramp to 0x1000 over ten frames, plays
 * the opening sound panned to sourceIndex and seeds the particle velocities.
 */
// FUNCTION: FF7 0x0051c4c3
void __cdecl BattleFx_SpecialBeginPetrify(int targetMask, int actorIdx)
{
    int p, q, r;

    Battle_CreateBitPatternCallbackTask(targetMask, actorIdx, 4, BattleFx_SpecialSpawnPetrifyPerTarget);
    g_BattleFxTimelineState.channel2 = 0;
    g_BattleFxTimelineState.channel1 = g_BattleFxTimelineState.channel2;
    g_BattleFxTimelineState.red = g_BattleFxTimelineState.channel1;
    Battle_StartFixedPointRamp(0x1000, 10);
    Battle_PlaySfxPannedToActor(0x62, (short)actorIdx, 0x40);
    BattleFx_SpecialPetrifyInitParticleVelocities();
}

/*
 * Resets the 128 bouncing particles: each starts at the origin with a random launch velocity, x and
 * z from a random angle and a radius below 180, and y a random upward speed of 100 to 199.
 */
// FUNCTION: FF7 0x0051c526
void __cdecl BattleFx_SpecialPetrifyInitParticleVelocities(void)
{
    short i, rad, angle;

    for (i = 0; i < 128; i++) {
        rad = rand() % 180;
        angle = rand() % 0x1000;
        g_BattleSpecPetrifyBuffer2[i].z = 0;
        g_BattleSpecPetrifyBuffer2[i].y = 0;
        g_BattleSpecPetrifyBuffer2[i].x = 0;
        g_BattleSpecPetrifyBuffer1[i].x = CosFixed(angle) * rad >> 12;
        g_BattleSpecPetrifyBuffer1[i].z = SinFixed(angle) * rad >> 12;
        g_BattleSpecPetrifyBuffer1[i].y = -rand() % 100 - 100;
    }
}

// Allocates a BattleFx_SpecialPetrifyTimelineTask slot and fills it: the start point is the world
// position of the target's bone34 and the end point the world position of the actor's targetBone
// (both via Battle_GetBoneWorldPos), and the actor is stored in the slot. The direction from start
// to end goes to Gte_BuildLookBasisFromDirection, which fills g_BattleSpecPetrifyLookBasis. It then
// plays sound 0x62 panned to the target.
// FUNCTION: FF7 0x0051c60f
void __cdecl BattleFx_SpecialSpawnPetrifyPerTarget(int actor, int targetIndex)
{
    short direction[3];
    BattleFxPetrifyTimeline *timeline;

    timeline = (BattleFxPetrifyTimeline *)BATTLE_NEW_TASK_SLOT(BattleFx_SpecialPetrifyTimelineTask);
    Battle_GetBoneWorldPos(targetIndex, g_BattleActorRecords[targetIndex].bone34, &timeline->startX);
    Battle_GetBoneWorldPos(actor, g_BattleActorRecords[actor].targetBone, &timeline->endX);
    timeline->actorIndex = actor;
    direction[0] = timeline->endX - timeline->startX;
    direction[1] = timeline->endY - timeline->startY;
    direction[2] = timeline->endZ - timeline->startZ;
    Gte_BuildLookBasisFromDirection(direction, (short *)&g_BattleSpecPetrifyLookBasis);
    Battle_PlaySfxPannedToActor(0x62, targetIndex, 0);
}

/*
 * Per-target timeline of the effect. On its first frame it measures the start-to-end path and
 * spawns four spiral model tasks along it. From frame 0x2D it spawns the growing model, from 0x2D
 * to 0x38 a variant sprite each frame, at 0x37 the per-face model and the orbit spawner, and at
 * 0x55 the typed record; it retires itself at frame 0x64 and ramps the fixed-point value back to 0.
 */
// FUNCTION: FF7 0x0051c6e5
void __cdecl BattleFx_SpecialPetrifyTimelineTask(void)
{
#pragma pack(push, 1)
    /* Locals by stack slot: see FRAME UNION in lib/codegen.h. */
    union {
        unsigned char storage[72];
        SVECTOR rotAngleX;
        struct { unsigned char pad_to_8[0x8]; int transFlag; };
        struct { unsigned char pad_to_C[0xC]; SVECTOR offsetCos; };
        struct { unsigned char pad_to_14[0x14]; PsxMatrix rotMatrix; };
        struct { unsigned char pad_to_34[0x34]; BattleFxPetrifyTimelineSpawnSlot *spawnSlot; };
        struct { unsigned char pad_to_38[0x38]; short spawnIndex; };
        struct { unsigned char pad_to_3C[0x3C]; BattleFxOilTimelineSlot *timelineSlot; };
        struct { unsigned char pad_to_40[0x40]; short randAngle; };
        struct { unsigned char pad_to_44[0x44]; short pathLength; };
    } frame;
#pragma pack(pop)

    frame.timelineSlot = (BattleFxOilTimelineSlot *)BATTLE_CURRENT_TASK_SLOT;
    if (g_BattleIsPaused != 0) {
        return;
    }
    if (frame.timelineSlot->frameCounter == 0) {
        (g_BattleSpecPetrifyCoordData.deltaX) = frame.timelineSlot->endX - frame.timelineSlot->startX;
        g_BattleSpecPetrifyCoordData.deltaY = frame.timelineSlot->endY - frame.timelineSlot->startY;
        g_BattleSpecPetrifyDeltaZ = frame.timelineSlot->endZ - frame.timelineSlot->startZ;
        frame.pathLength = SqrtToInt((g_BattleSpecPetrifyCoordData.deltaX) * (g_BattleSpecPetrifyCoordData.deltaX) + g_BattleSpecPetrifyCoordData.deltaY * g_BattleSpecPetrifyCoordData.deltaY + g_BattleSpecPetrifyDeltaZ * g_BattleSpecPetrifyDeltaZ);
        for (frame.spawnIndex = 0; frame.spawnIndex < 4; frame.spawnIndex++) {
            frame.spawnSlot = (BattleFxPetrifyTimelineSpawnSlot *)BATTLE_NEW_TASK_SLOT(BattleFx_SpecialPetrifySpiralModelTask);
            frame.spawnSlot->posX = frame.timelineSlot->startX;
            frame.spawnSlot->posY = frame.timelineSlot->startY;
            frame.spawnSlot->posZ = frame.timelineSlot->startZ;
            frame.spawnSlot->angle = ArcTangentFixed(frame.timelineSlot->endX - frame.timelineSlot->startX, frame.timelineSlot->endZ - frame.timelineSlot->startZ);
            frame.spawnSlot->scale = frame.pathLength * 0x1500 / 2800;
            frame.spawnSlot->variant = frame.spawnIndex;
            frame.spawnSlot->pathLength = frame.pathLength;
        }
    }
    if (frame.timelineSlot->frameCounter == 45) {
        frame.spawnSlot = (BattleFxPetrifyTimelineSpawnSlot *)BATTLE_NEW_TASK_SLOT(BattleFx_SpecialPetrifyGrowingModelTask);
        Battle_GetBoneWorldPos(frame.timelineSlot->actorIndex, g_BattleActorRecords[frame.timelineSlot->actorIndex].targetBone, &frame.spawnSlot->posX);
        Battle_PlaySfxPannedToActor(0x188, (short)frame.timelineSlot->actorIndex, 0);
    }
    if (frame.timelineSlot->frameCounter >= 45 && frame.timelineSlot->frameCounter < 57) {
        frame.spawnSlot = (BattleFxPetrifyTimelineSpawnSlot *)BATTLE_NEW_TASK_SLOT(BattleFx_SpecialPetrifyVariantSpriteTask);
        Battle_GetBoneWorldPos(frame.timelineSlot->actorIndex, g_BattleActorRecords[frame.timelineSlot->actorIndex].targetBone, &frame.spawnSlot->posX);
        frame.spawnSlot->posX += (short)(rand() % 1200 - 600);
        frame.spawnSlot->posY += (short)(rand() % 1200 - 600);
        frame.spawnSlot->posZ += (short)(rand() % 1200 - 600);
        frame.spawnSlot->variant = rand() % 3;
        frame.spawnSlot->scale = (rand() % 3 << 11) + 0x1000;
        frame.randAngle = (rand() % 4096);
        frame.offsetCos.vx = CosFixed(frame.randAngle) * 0x3C >> 12;
        frame.offsetCos.vy = SinFixed(frame.randAngle) * 0x3C >> 12;
        frame.offsetCos.vz = 0;
        frame.rotAngleX.vz = 0;
        frame.rotAngleX.vx = frame.rotAngleX.vz;
        frame.rotAngleX.vy = (rand() % 4096);
        RotMatrix(&frame.rotAngleX, &frame.rotMatrix);
        frame.rotMatrix.t[2] = 0;
        frame.rotMatrix.t[1] = frame.rotMatrix.t[2];
        frame.rotMatrix.t[0] = frame.rotMatrix.t[1];
        SetRotMatrix(&frame.rotMatrix);
        SetTransMatrix(&frame.rotMatrix);
        RotTransPointToInt16(&frame.offsetCos, &((BattleFxPetrifyVariantSprite *)frame.spawnSlot)->velocityX, &frame.transFlag);
    }
    if (frame.timelineSlot->frameCounter == 55) {
        frame.spawnSlot = (BattleFxPetrifyTimelineSpawnSlot *)BATTLE_NEW_TASK_SLOT(BattleFx_SpecialPetrifyPerFaceOffsetModelTask);
        Battle_GetBoneWorldPos(frame.timelineSlot->actorIndex, g_BattleActorRecords[frame.timelineSlot->actorIndex].targetBone, &frame.spawnSlot->posX);
        frame.spawnSlot = (BattleFxPetrifyTimelineSpawnSlot *)BATTLE_NEW_TASK_SLOT(BattleFx_SpecialPetrifySpawnOrbitSpritesTask);
        Battle_GetBoneWorldPos(frame.timelineSlot->actorIndex, g_BattleActorRecords[frame.timelineSlot->actorIndex].targetBone, &frame.spawnSlot->posX);
        frame.spawnSlot->posY -= 1400;
        Battle_PlaySfxPannedToActor(0x13C, (short)frame.timelineSlot->actorIndex, 0);
    }
    if (frame.timelineSlot->frameCounter == 85) {
        Battle_PostActorHitOrHurtMessage(frame.timelineSlot->actorIndex);
        Battle_PlaySfxPannedToActor(0x189, (short)frame.timelineSlot->actorIndex, 0);
    }
    (frame.timelineSlot->frameCounter)++;
    if (frame.timelineSlot->frameCounter == 100) {
        frame.timelineSlot->ownerSlot = BATTLE_TASK_FREE;
        Battle_StartFixedPointRamp(0, 10);
    }
}

/*
 * Per-frame tick of one variant sprite: installs the billboard matrix at its position with scale
 * 0x1800, picks the sprite group and draw object of its animIndex from g_BattleSpecPetrifyAnimData1,
 * and chains the draw onto g_BattleSpecPetrifyDrawListHead. While the battle is not paused it adds
 * the velocity to the position and advances the step, retiring the sprite when the step reaches
 * the sprite group's frame count.
 */
// FUNCTION: FF7 0x0051cbd3
void __cdecl BattleFx_SpecialPetrifyVariantSpriteTask(void)
{
    BattleFxPetrifyVariantSprite *task;

    task = (BattleFxPetrifyVariantSprite *)BATTLE_CURRENT_TASK_SLOT;
    BattleFx_InstallBillboardMatrix(&task->posX, 0x1800 /* 1.5 */, 0);
    g_BattleSpecPetrifySpriteRequest1.sprite[1].frame = task->step;
    g_BattleSpecPetrifySpriteRequest1.sprite[1].spriteGroup = (BattleFxSpriteGroup *)Gfx_ModelTableGetLoadedRecord(g_BattleSpecPetrifyAnimData1[task->animIndex], g_BattleSpecPetrifyLoadedResTable);
    g_BattleSpecPetrifySpriteRequest1.sprite[1].drawObj = Gfx_ModelTableGetSpriteObject(g_BattleSpecPetrifyAnimData1[task->animIndex], g_BattleSpecPetrifyLoadedResTable);
    g_BattleSpecPetrifyDrawListHead = BattleFx_SubmitSpriteDraw(&g_BattleSpecPetrifySpriteRequest1.sprite[1], g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleSpecPetrifyDrawListHead);
    if (g_BattleIsPaused == 0) {
        task->posX += task->velocityX;
        task->posY += task->velocityY;
        task->posZ += task->velocityZ;
        if (g_BattleSpecPetrifySpriteRequest1.sprite[1].spriteGroup != 0) {
            (task->step)++;
            if (task->step == ((BattlePetrifySpriteGroup *)g_BattleSpecPetrifySpriteRequest1.sprite[1].spriteGroup)->header->frameCount) {
                task->ownerSlot = BATTLE_TASK_FREE;
            }
        }
    }
}

/*
 * Draws the growing model at its bone position, scaled up with the frame counter and tilted by
 * g_BattleSpecPetrifyGrowingModelAngles, and retires it after 15 frames.
 */
// FUNCTION: FF7 0x0051ccfc
void __cdecl BattleFx_SpecialPetrifyGrowingModelTask(void)
{
#pragma pack(push, 1)
    /* Locals by stack slot: see FRAME UNION in lib/codegen.h. */
    union {
        unsigned char storage[92];
        int transDepth;
        struct { unsigned char pad_to_4[0x4]; PsxMatrix rotMatrix; };
        struct { unsigned char pad_to_28[0x28]; PsxMatrix matrixBase; };
        struct { unsigned char pad_to_48[0x48]; short axisIndex; };
        struct { unsigned char pad_to_50[0x50]; BattleFxPetrifyGrowingModelSlot *growingModel; };
    } frame;
#pragma pack(pop)

    frame.growingModel = (BattleFxPetrifyGrowingModelSlot *)BATTLE_CURRENT_TASK_SLOT;
    g_BattleSpecPetrifySpriteRequest2.modelRecord = Gfx_ModelTableGetRenderObject(2, g_BattleSpecPetrifyLoadedResTable);
    for (frame.axisIndex = 0; frame.axisIndex < 3; frame.axisIndex++) {
        frame.matrixBase.m[2][frame.axisIndex] = 0;
        frame.matrixBase.m[1][frame.axisIndex] = 0;
        frame.matrixBase.m[0][frame.axisIndex] = 0;
    }
    SetRotMatrix(&g_BattleCameraTransform);
    SetTransMatrix(&g_BattleCameraTransform);
    RotTransPoint(&frame.growingModel->posX, frame.matrixBase.t, &frame.transDepth);
    frame.matrixBase.m[2][2] = frame.growingModel->frameCounter * 600 + 0x800;
    frame.matrixBase.m[1][1] = frame.matrixBase.m[2][2];
    frame.matrixBase.m[0][0] = frame.matrixBase.m[1][1];
    RotMatrix((SVECTOR *)&g_BattleSpecPetrifyGrowingModelAngles, &frame.rotMatrix);
    ConcatMatrixIntoFirst(&frame.matrixBase, &frame.rotMatrix);
    SetRotMatrix(&frame.matrixBase);
    SetTransMatrix(&frame.matrixBase);
    SetDrawColorRGB(0, 0, 0);
    g_BattleSpecPetrifySpriteRequest2.req2Word42 = frame.growingModel->frameCounter << 8;
    g_BattleSpecPetrifyDrawListHead = BattleFx_SubmitModelDraw((BattleFxModelDraw *)&g_BattleSpecPetrifySpriteRequest2.modelRecord, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleSpecPetrifyDrawListHead);
    if (g_BattleIsPaused != 0) {
        return;
    }
    (frame.growingModel->frameCounter)++;
    if (frame.growingModel->frameCounter == 15) {
        frame.growingModel->ownerSlot = BATTLE_TASK_FREE;
    }
}

// Orbit spawner tick; does nothing while g_BattleIsPaused is set. It raises posY by 0xBE, then
// allocates three BattleFx_SpecialPetrifyOrbitSpriteTask children that start at the spawner's
// position with a random phase and a radius of (SinFixed(orbitStep << 7) * 0x320 + 0x190) >> 12.
// The orbitStep advances, and the spawner is retired when it reaches 0xF.
// FUNCTION: FF7 0x0051ce76
void __cdecl BattleFx_SpecialPetrifySpawnOrbitSpritesTask(void)
{
    BattleFxPetrifyOrbitSlot *spawnerPtr;
    BattlePetrifyOrbitRecord *pOrbit;
    short childIndex;

    spawnerPtr = (BattleFxPetrifyOrbitSlot *)BATTLE_CURRENT_TASK_SLOT;
    if (g_BattleIsPaused != 0) {
        return;
    }
    spawnerPtr->posY += 190;
    for (childIndex = 0; childIndex < 3; childIndex++) {
        pOrbit = (BattlePetrifyOrbitRecord *)BATTLE_NEW_TASK_SLOT(BattleFx_SpecialPetrifyOrbitSpriteTask);
        pOrbit->posX = spawnerPtr->posX;
        pOrbit->posY = spawnerPtr->posY;
        pOrbit->posZ = spawnerPtr->posZ;
        pOrbit->phase = rand() % 4096;
        pOrbit->radius = (SinFixed(spawnerPtr->orbitStep << 7) * 800 + 400) >> 12;
    }
    (spawnerPtr->orbitStep)++;
    if (spawnerPtr->orbitStep == 15) {
        spawnerPtr->ownerSlot = BATTLE_TASK_FREE;
    }
}

/*
 * Per-frame tick of one orbiting sprite: places it on a circle around its center (the angle
 * advances by 0x100 a frame while posY drops by 0x32), draws it with the billboard matrix at scale 0x2000, and
 * retires it when its step reaches the sprite group's frame count.
 */
// FUNCTION: FF7 0x0051cf89
void __cdecl BattleFx_SpecialPetrifyOrbitSpriteTask(void)
{
#pragma pack(push, 1)
    /* Locals by stack slot: see FRAME UNION in lib/codegen.h. */
    union {
        unsigned char storage[12];
        SVECTOR orbitX;
        struct { unsigned char pad_to_8[0x8]; BattleFxPetrifyOrbitSprite *orbitSprite; };
    } frame;
#pragma pack(pop)

    frame.orbitSprite = (BattleFxPetrifyOrbitSprite *)BATTLE_CURRENT_TASK_SLOT;
    g_BattleSpecPetrifySpriteRequest2.sprite[0].spriteGroup = (BattleFxSpriteGroup *)Gfx_ModelTableGetLoadedRecord(16, g_BattleSpecPetrifyLoadedResTable);
    g_BattleSpecPetrifySpriteRequest2.sprite[0].drawObj = Battle3d_GetSceneRenderObject(1, g_pBattle3dScene);
    frame.orbitX.vx = frame.orbitSprite->centerX + (CosFixed(frame.orbitSprite->angle) * frame.orbitSprite->radius >> 12);
    frame.orbitX.vz = frame.orbitSprite->centerZ + (SinFixed(frame.orbitSprite->angle) * frame.orbitSprite->radius >> 12);
    frame.orbitX.vy = frame.orbitSprite->posY;
    BattleFx_InstallBillboardMatrix(&frame.orbitX, 0x2000 /* 2.0 */, 0);
    g_BattleSpecPetrifySpriteRequest2.sprite[0].frame = frame.orbitSprite->step;
    g_BattleSpecPetrifyDrawListHead = BattleFx_SubmitSpriteDraw(&g_BattleSpecPetrifySpriteRequest2, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleSpecPetrifyDrawListHead);
    if (g_BattleIsPaused == 0) {
        frame.orbitSprite->posY -= 50;
        frame.orbitSprite->angle += 0x100 /* 22.5 deg */;
        if (g_BattleSpecPetrifySpriteRequest2.sprite[0].spriteGroup != 0) {
            (frame.orbitSprite->step)++;
            if (frame.orbitSprite->step == ((BattlePetrifySpriteGroup *)g_BattleSpecPetrifySpriteRequest2.sprite[0].spriteGroup)->header->frameCount) {
                frame.orbitSprite->ownerSlot = BATTLE_TASK_FREE;
            }
        }
    }
}

/*
 * Draws the per-face model, spun by g_BattleSpecPetrifyFaceSpinAngles: whole until frame 0x1E, then
 * with each face moved by g_BattleSpecPetrifyBuffer2 and the model tilting over. At frame 0x1E it
 * spawns 24 falling sprites and from then on updates the bouncing particles; it retires at 0x2D.
 */
// FUNCTION: FF7 0x0051d0de
void __cdecl BattleFx_SpecialPetrifyPerFaceOffsetModelTask(void)
{
#pragma pack(push, 1)
    /* Locals by stack slot: see FRAME UNION in lib/codegen.h. */
    union {
        unsigned char storage[92];
        int animIndex;
        struct { unsigned char pad_to_4[0x4]; int paramIndex; };
        struct { unsigned char pad_to_8[0x8]; PsxMatrix spinMatrix; };
        struct { unsigned char pad_to_28[0x28]; int transformMatrix; };
        struct { unsigned char pad_to_3A[0x3A]; int offsetX; };
        struct { unsigned char pad_to_3E[0x3E]; int offsetY; };
        struct { unsigned char pad_to_42[0x42]; int offsetZ; };
        struct { unsigned char pad_to_48[0x48]; BattleFxPetrifyFallingSpriteSlot *fallingSlot; };
        struct { unsigned char pad_to_4C[0x4C]; short spriteIndex; };
        struct { unsigned char pad_to_50[0x50]; BattleFxPetrifyPerFaceOffsetModelSlot *modelSlot; };
        struct { unsigned char pad_to_54[0x54]; short radius; };
        struct { unsigned char pad_to_58[0x58]; short angle; };
    } frame;
#pragma pack(pop)

    frame.modelSlot = (BattleFxPetrifyPerFaceOffsetModelSlot *)BATTLE_CURRENT_TASK_SLOT;
    RotMatrix((SVECTOR *)&g_BattleSpecPetrifyFaceSpinAngles, &frame.transformMatrix);
    ScaleMatrix(&frame.transformMatrix, (int *)&g_BattleSpecPetrifySpriteRequest3);
    frame.offsetX = frame.modelSlot->offsetX;
    frame.offsetY = frame.modelSlot->offsetY;
    frame.offsetZ = frame.modelSlot->offsetZ;
    MultiplyMatrix(&g_BattleCameraTransform, &frame.transformMatrix, &frame.transformMatrix);
    if (frame.modelSlot->frameCounter < 30) {
        SetRotMatrix(&frame.transformMatrix);
        SetTransMatrix(&frame.transformMatrix);
        if (frame.modelSlot->frameCounter < 16) {
            frame.paramIndex = frame.modelSlot->frameCounter >> 1;
        } else {
            frame.paramIndex = 7;
        }
        g_BattleSpecPetrifySpriteRequest3.faceOffsetRecord = g_BattleSpecPetrifyFaceOffsets[frame.paramIndex];
        if (frame.modelSlot->frameCounter < 16) {
            frame.animIndex = frame.modelSlot->frameCounter >> 1;
        } else {
            frame.animIndex = 7;
        }
        g_BattleSpecPetrifySpriteRequest3.req3Model16 = Gfx_ModelTableGetRenderObject(g_BattleSpecPetrifyAnimData2[frame.animIndex], g_BattleSpecPetrifyLoadedResTable);
        g_BattleSpecPetrifyDrawListHead = BattleFx_SubmitModelDraw((BattleFxModelDraw *)&g_BattleSpecPetrifySpriteRequest3.req3Model16, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleSpecPetrifyDrawListHead);
    } else {
        g_BattleSpecPetrifySpriteRequest3.req3Word42 = 0x80 - (frame.modelSlot->frameCounter * 8 + -0xF0);
        RotMatrix((SVECTOR *)&g_BattleSpecPetrifyFaceSpinAngles, &frame.spinMatrix);
        RotateMatrixX(frame.modelSlot->frameCounter - 0x1E << 8, &frame.spinMatrix);
        Gfx_SetPsxPrimQuadState(9, 4, (GfxPsxSpriteQuadState *)(Gfx_ModelTableGetSpriteObject(17, g_BattleSpecPetrifyLoadedResTable)));
        g_BattleSpecPetrifyDrawListHead = BattleFx_SpecialPetrifyDrawPerFaceOffsetModel((BattleFxFreezeBreathDrawRecord *)&g_BattleSpecPetrifySpriteRequest3.faceOffsetRecord, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, (BattleFxPetrifyDrawPrim *)g_BattleSpecPetrifyDrawListHead, (struct Vec3sPacked *)&g_BattleSpecPetrifyBuffer2, &frame.transformMatrix, (struct BattleFxOffsetTriMeshDesc *)&frame.spinMatrix);
    }
    if (g_BattleIsPaused != 0) {
        return;
    }
    if (frame.modelSlot->frameCounter == 30) {
        for (frame.spriteIndex = 0; frame.spriteIndex < 24; frame.spriteIndex++) {
            frame.fallingSlot = (BattleFxPetrifyFallingSpriteSlot *)BATTLE_NEW_TASK_SLOT(BattleFx_SpecialPetrifyFallingSpriteTask);
            frame.fallingSlot->posX = frame.modelSlot->offsetX;
            frame.fallingSlot->posY = frame.modelSlot->offsetY;
            frame.fallingSlot->posZ = frame.modelSlot->offsetZ;
            frame.angle = (rand() % 4096);
            frame.radius = rand() % 400;
            frame.fallingSlot->offsetCos = CosFixed(frame.angle) * frame.radius >> 12;
            frame.fallingSlot->offsetSin = SinFixed(frame.angle) * frame.radius >> 12;
            frame.fallingSlot->randomVelocity = -rand() % 400;
        }
    }
    if (frame.modelSlot->frameCounter >= 30) {
        BattleFx_SpecialPetrifyUpdateBouncingParticles();
    }
    (frame.modelSlot->frameCounter)++;
    if (frame.modelSlot->frameCounter == 45) {
        frame.modelSlot->ownerSlot = BATTLE_TASK_FREE;
    }
}

/*
 * Draws a model face by face, first its textured triangles, then its shaded ones: each face is
 * centered on its centroid, moved by the matching entry of faceOffsets and transformed by matrix
 * before its primitive is emitted.
 */
// FUNCTION: FF7 0x0051d3e4
int __cdecl BattleFx_SpecialPetrifyDrawPerFaceOffsetModel(BattleFxFreezeBreathDrawRecord *drawRecord, int reserved2, int reserved3, BattleFxPetrifyDrawPrim *reserved4, Vec3sPacked *faceOffsets, void *matrix, struct BattleFxOffsetTriMeshDesc *transVec)
{
    Vec3sPacked *cornerA;
    unsigned short tpage;
    int srcModelBase, faceTotal;
    BattleFxPetrifyDrawPrim *currPrimB;
    int capData;
    BattleFxPsxTexturedQuad *walkOfs;
    int faceIdx;
    int x;
    int matrixOut;
    int bytes;
    Vec3sPacked *ptB;
    int a;
    Vec3sPacked *pVertC;
    int d, e;
    short brightness;
    BattleFxFaceOffsets *pFaceBuf;
    BattleFxPetrifyDrawPrim *packetOut;

    pFaceBuf = (BattleFxFaceOffsets *)Gfx_GetPsxScratchpadPtr(0xC0);
    matrixOut = (int)pFaceBuf + 0x28;
    srcModelBase = drawRecord->modelData + 4;
    walkOfs = (BattleFxPsxTexturedQuad *)(srcModelBase + *(int *)drawRecord->modelData);
    packetOut = (BattleFxPetrifyDrawPrim *)Gfx_GetPsxPacketScratchPtr();
    faceTotal = walkOfs->flags;
    walkOfs = (BattleFxPsxTexturedQuad *)((char *)walkOfs + 2);
    tpage = walkOfs->flags & 0x19F | drawRecord->textureFlags;
    walkOfs = (BattleFxPsxTexturedQuad *)((char *)walkOfs + 2);
    cornerA = (Vec3sPacked *)(srcModelBase + walkOfs->flags);
    ptB = (Vec3sPacked *)(srcModelBase + walkOfs->vertex1);
    pVertC = (Vec3sPacked *)(srcModelBase + walkOfs->vertex2);
    for (faceIdx = 0; faceIdx < faceTotal; faceIdx++) {
        pFaceBuf->centroidX = (cornerA->vx + ptB->vx + pVertC->vx) / 3;
        pFaceBuf->centroidY = (cornerA->vy + ptB->vy + pVertC->vy) / 3;
        pFaceBuf->centroidZ = (cornerA->vz + ptB->vz + pVertC->vz) / 3;
        pFaceBuf->vertex0X = cornerA->vx - pFaceBuf->centroidX;
        pFaceBuf->vertex0Y = cornerA->vy - pFaceBuf->centroidY;
        pFaceBuf->vertex0Z = cornerA->vz - pFaceBuf->centroidZ;
        pFaceBuf->vertex1X = ptB->vx - pFaceBuf->centroidX;
        pFaceBuf->vertex1Y = ptB->vy - pFaceBuf->centroidY;
        pFaceBuf->vertex1Z = ptB->vz - pFaceBuf->centroidZ;
        pFaceBuf->vertex2X = pVertC->vx - pFaceBuf->centroidX;
        pFaceBuf->vertex2Y = pVertC->vy - pFaceBuf->centroidY;
        pFaceBuf->vertex2Z = pVertC->vz - pFaceBuf->centroidZ;
        transVec->transX = pFaceBuf->centroidX + faceOffsets->vx;
        transVec->transY = pFaceBuf->centroidY + faceOffsets->vy;
        transVec->transZ = pFaceBuf->centroidZ + faceOffsets->vz;
        faceOffsets = (Vec3sPacked *)((char *)faceOffsets + 8);
        MultiplyMatrix(matrix, transVec, (void *)matrixOut);
        SetRotMatrix((void *)matrixOut);
        SetTransMatrix((void *)matrixOut);
        RefreshGlobalTransformState();
        StoreDeferredDrawArgs(&pFaceBuf->vertex0X, &pFaceBuf->vertex1X, &pFaceBuf->vertex2X);
        ApplyDeferredDrawArgs();
        cornerA = (Vec3sPacked *)(srcModelBase + walkOfs->offsetC);
        ptB = (Vec3sPacked *)(srcModelBase + walkOfs->offsetD);
        pVertC = (Vec3sPacked *)(srcModelBase + walkOfs[1].flags);
        Gfx_PsxStoreClearFlag(&capData);
        if ((capData & 0x60000) == 0) {
            packetOut->tag = 0x7000000;
            Gfx_ReadTransformOrderingDepth2(&bytes);
            packetOut->colorWord = walkOfs->colorWord;
            packetOut->uvWord0 = walkOfs->uvWord0;
            packetOut->uvWord1 = walkOfs->uvWord1;
            packetOut->tpageWord = tpage;
            if ((drawRecord->drawFlags & 0x80) != 0) {
                brightness = walkOfs->vertex3 & 0xFF;
                packetOut->colorCommand = brightness << 0x10 | 0x24000000 | brightness << 8 | brightness;
            } else {
                brightness = drawRecord->shade;
                packetOut->colorCommand = brightness << 0x10 | 0x24000000 | brightness << 8 | brightness;
            }
            packetOut->polyCommand |= (char)((drawRecord->drawFlags & 8) != 0 ? 2 : 0);
            Gfx_DrawPsxPrimitive(packetOut);
        }
        walkOfs = (BattleFxPsxTexturedQuad *)((char *)walkOfs + 0x10);
    }
    walkOfs = (BattleFxPsxTexturedQuad *)((char *)walkOfs + 4);
    faceTotal = walkOfs->flags;
    walkOfs = (BattleFxPsxTexturedQuad *)((char *)walkOfs + 4);
    currPrimB = (BattleFxPetrifyDrawPrim *)packetOut;
    cornerA = (Vec3sPacked *)(srcModelBase + walkOfs->flags);
    ptB = (Vec3sPacked *)(srcModelBase + walkOfs->vertex1);
    pVertC = (Vec3sPacked *)(srcModelBase + walkOfs->vertex2);
    for (faceIdx = 0; faceIdx < faceTotal; faceIdx++) {
        pFaceBuf->centroidX = (cornerA->vx + ptB->vx + pVertC->vx) / 3;
        pFaceBuf->centroidY = (cornerA->vy + ptB->vy + pVertC->vy) / 3;
        pFaceBuf->centroidZ = (cornerA->vz + ptB->vz + pVertC->vz) / 3;
        pFaceBuf->vertex0X = cornerA->vx - pFaceBuf->centroidX;
        pFaceBuf->vertex0Y = cornerA->vy - pFaceBuf->centroidY;
        pFaceBuf->vertex0Z = cornerA->vz - pFaceBuf->centroidZ;
        pFaceBuf->vertex1X = ptB->vx - pFaceBuf->centroidX;
        pFaceBuf->vertex1Y = ptB->vy - pFaceBuf->centroidY;
        pFaceBuf->vertex1Z = ptB->vz - pFaceBuf->centroidZ;
        pFaceBuf->vertex2X = pVertC->vx - pFaceBuf->centroidX;
        pFaceBuf->vertex2Y = pVertC->vy - pFaceBuf->centroidY;
        pFaceBuf->vertex2Z = pVertC->vz - pFaceBuf->centroidZ;
        transVec->transX = pFaceBuf->centroidX + faceOffsets->vx;
        transVec->transY = pFaceBuf->centroidY + faceOffsets->vy;
        transVec->transZ = pFaceBuf->centroidZ + faceOffsets->vz;
        faceOffsets = (Vec3sPacked *)((char *)faceOffsets + 8);
        MultiplyMatrix(matrix, transVec, (void *)matrixOut);
        SetRotMatrix((void *)matrixOut);
        SetTransMatrix((void *)matrixOut);
        RefreshGlobalTransformState();
        StoreDeferredDrawArgs(&pFaceBuf->vertex0X, &pFaceBuf->vertex1X, &pFaceBuf->vertex2X);
        ApplyDeferredDrawArgs();
        cornerA = (Vec3sPacked *)(srcModelBase + walkOfs[1].flags);
        ptB = (Vec3sPacked *)(srcModelBase + walkOfs[1].vertex1);
        pVertC = (Vec3sPacked *)(srcModelBase + walkOfs[1].vertex2);
        Gfx_PsxStoreClearFlag(&capData);
        if ((capData & 0x60000) == 0) {
            currPrimB->tag = 0x6000000;
            Gfx_ReadTransformOrderingDepth2(&bytes);
            Gfx_ShadePsxTriVertexColors((CVECTOR *)((char *)walkOfs + 8), (CVECTOR *)((char *)walkOfs + 0xC), (CVECTOR *)((char *)walkOfs + 0x10), drawRecord->shade, (CVECTOR *)((int)currPrimB + 4), (CVECTOR *)((int)currPrimB + 0xC), (CVECTOR *)((int)currPrimB + 0x14));
            currPrimB->polyCommand = ((drawRecord->drawFlags & 8) != 0 ? 2 : 0) + 0x30;
            Gfx_DrawPsxPrimitive(currPrimB);
        }
        walkOfs++;
    }
    return (int)currPrimB;
}

/*
 * Per-frame tick of one falling sprite: installs the billboard matrix at its position with scale
 * 0x3000 and chains its draw onto g_BattleSpecPetrifyDrawListHead. While the battle is not paused it
 * adds the velocity to the position, adds 0x14 to the y velocity (gravity) and advances the frame,
 * retiring the sprite when the frame reaches the sprite group's frame count.
 */
// FUNCTION: FF7 0x0051daca
void __cdecl BattleFx_SpecialPetrifyFallingSpriteTask(void)
{
    BattleFxPulseOfLifeSprite *task;

    task = (BattleFxPulseOfLifeSprite *)BATTLE_CURRENT_TASK_SLOT;
    g_BattleSpecPetrifySpriteRequest2.sprite[1].spriteGroup = (BattleFxSpriteGroup *)Gfx_ModelTableGetLoadedRecord(16, g_BattleSpecPetrifyLoadedResTable);
    g_BattleSpecPetrifySpriteRequest2.sprite[1].drawObj = Battle3d_GetSceneRenderObject(1, g_pBattle3dScene);
    BattleFx_InstallBillboardMatrix(&task->posX, 0x3000 /* 3.0 */, 0);
    g_BattleSpecPetrifySpriteRequest2.sprite[1].frame = task->frame;
    g_BattleSpecPetrifyDrawListHead = BattleFx_SubmitSpriteDraw(&g_BattleSpecPetrifySpriteRequest2.sprite[1], g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleSpecPetrifyDrawListHead);
    if (g_BattleIsPaused == 0) {
        task->posX += task->velocityX;
        task->posY += task->velocityY;
        task->posZ += task->velocityZ;
        task->velocityY += 20;
        if (g_BattleSpecPetrifySpriteRequest2.sprite[1].spriteGroup != 0) {
            (task->frame)++;
            if (task->frame == ((BattlePetrifySpriteGroup *)g_BattleSpecPetrifySpriteRequest2.sprite[1].spriteGroup)->header->frameCount) {
                task->ownerSlot = BATTLE_TASK_FREE;
            }
        }
    }
}

/*
 * Adds the 128 velocity triples to their position triples, increases each y velocity by 20, and
 * whenever the new y position is positive clamps it to zero and negates the y velocity.
 */
// FUNCTION: FF7 0x0051dbf0
void __cdecl BattleFx_SpecialPetrifyUpdateBouncingParticles(void)
{
    short i;

    for (i = 0; i < 128; i++) {
        g_BattleSpecPetrifyBuffer2[i].x += g_BattleSpecPetrifyBuffer1[i].x;
        g_BattleSpecPetrifyBuffer2[i].y += g_BattleSpecPetrifyBuffer1[i].y;
        g_BattleSpecPetrifyBuffer2[i].z += g_BattleSpecPetrifyBuffer1[i].z;
        g_BattleSpecPetrifyBuffer1[i].y += 20;
        if (g_BattleSpecPetrifyBuffer2[i].y > 0) {
            g_BattleSpecPetrifyBuffer2[i].y = 0;
            g_BattleSpecPetrifyBuffer1[i].y = -g_BattleSpecPetrifyBuffer1[i].y;
        }
    }
}

/*
 * One arm of the spiral: draws the spiral model along the path with a sine-driven twist and, on
 * even arms, spawns a two-phase sprite at the arm's far end. It retires after 32 frames.
 */
// FUNCTION: FF7 0x0051dce1
void __cdecl BattleFx_SpecialPetrifySpiralModelTask(void)
{
#pragma pack(push, 1)
    /* Locals by stack slot: see FRAME UNION in lib/codegen.h. */
    union {
        unsigned char storage[132];
        int spriteParam;
        struct { unsigned char pad_to_4[0x4]; SVECTOR angleX; };
        struct { unsigned char pad_to_C[0xC]; SVECTOR pointX; };
        struct { unsigned char pad_to_14[0x14]; PsxMatrix spiralMatrix; };
        struct { unsigned char pad_to_34[0x34]; BattleFxPetrifyTwoPhaseSpriteSlot *twoPhaseSlot; };
        struct { unsigned char pad_to_40[0x40]; int rotatedPoint; };
        struct { unsigned char pad_to_44[0x44]; SVECTOR baseAngleX; };
        struct { unsigned char pad_to_4C[0x4C]; BattleFxPetrifySpiralModelSlot *spiralSlot; };
        struct { unsigned char pad_to_70[0x70]; short armSign; };
        struct { unsigned char pad_to_74[0x74]; VECTOR scaleVector; };
    } frame;
#pragma pack(pop)

    frame.spiralSlot = (BattleFxPetrifySpiralModelSlot *)BATTLE_CURRENT_TASK_SLOT;
    frame.armSign = (frame.spiralSlot->spiralArm >> 1) * 2 - 1;
    frame.angleX.vx = SinFixed(frame.spiralSlot->frameCounter << 8) / 40 * frame.armSign;
    frame.baseAngleX.vx = frame.angleX.vx;
    frame.angleX.vy = (SinFixed(frame.spiralSlot->frameCounter << 7) >> 5) * frame.armSign;
    frame.baseAngleX.vy = frame.angleX.vy;
    frame.angleX.vz = 0;
    frame.baseAngleX.vz = frame.angleX.vz;
    frame.angleX.vx -= 0x400 /* 90 deg */;
    RotMatrix(&frame.angleX, &frame.spiralMatrix);
    ConcatMatrixPreservingTranslation(&g_BattleSpecPetrifyLookBasis, &frame.spiralMatrix, &frame.spiralMatrix);
    frame.scaleVector.vy = frame.spiralSlot->scaledPathLength;
    frame.scaleVector.vz = 0x3000 /* 3.0 */;
    frame.scaleVector.vx = frame.scaleVector.vz;
    ScaleMatrix(&frame.spiralMatrix, &frame.scaleVector);
    frame.spiralMatrix.t[0] = frame.spiralSlot->offsetX;
    frame.spiralMatrix.t[1] = frame.spiralSlot->offsetY;
    frame.spiralMatrix.t[2] = frame.spiralSlot->offsetZ;
    MultiplyMatrix(&g_BattleCameraTransform, &frame.spiralMatrix, &frame.spiralMatrix);
    SetRotMatrix(&frame.spiralMatrix);
    SetTransMatrix(&frame.spiralMatrix);
    SetDrawColorRGB(0, 0, 0);
    if ((frame.spiralSlot->spiralArm % 2) == 0) {
        (g_BattleSpecPetrifySpriteRequest4.model) = Gfx_ModelTableGetRenderObject(1, g_BattleSpecPetrifyLoadedResTable);
    } else {
        (g_BattleSpecPetrifySpriteRequest4.model) = Gfx_ModelTableGetRenderObject(0, g_BattleSpecPetrifyLoadedResTable);
    }
    if ((frame.spiralSlot->spiralArm % 2) == 0) {
        frame.spriteParam = 0x1000 - (g_BattleSpecPetrifyActiveCount << 5);
    } else {
        frame.spriteParam = 0x1000 - g_BattleSpecPetrifyActiveCount * 24;
    }
    g_BattleSpecPetrifySpriteRequest4.req4Word10 = *(short *)&frame.spriteParam;
    g_BattleSpecPetrifyDrawListHead = BattleFx_SubmitModelDraw((BattleFxModelDraw *)&g_BattleSpecPetrifySpriteRequest4, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleSpecPetrifyDrawListHead);
    if (g_BattleIsPaused != 0) {
        return;
    }
    if ((frame.spiralSlot->spiralArm % 2) == 0) {
        frame.twoPhaseSlot = (BattleFxPetrifyTwoPhaseSpriteSlot *)BATTLE_NEW_TASK_SLOT(BattleFx_SpecialPetrifyTwoPhaseSpriteTask);
        frame.twoPhaseSlot->offsetX = frame.spiralSlot->offsetX;
        frame.twoPhaseSlot->offsetY = frame.spiralSlot->offsetY;
        frame.twoPhaseSlot->offsetZ = frame.spiralSlot->offsetZ;
        frame.pointX.vx = 0;
        frame.pointX.vy = 0;
        frame.pointX.vz = frame.spiralSlot->pathLength;
        RotMatrix(&frame.baseAngleX, &frame.spiralMatrix);
        ConcatMatrixPreservingTranslation(&g_BattleSpecPetrifyLookBasis, &frame.spiralMatrix, &frame.spiralMatrix);
        frame.spiralMatrix.t[0] = frame.twoPhaseSlot->offsetX;
        frame.spiralMatrix.t[1] = frame.twoPhaseSlot->offsetY;
        frame.spiralMatrix.t[2] = frame.twoPhaseSlot->offsetZ;
        SetRotMatrix(&frame.spiralMatrix);
        SetTransMatrix(&frame.spiralMatrix);
        RotTransPointToInt16(&frame.pointX, &frame.twoPhaseSlot->offsetX, &frame.rotatedPoint);
        frame.twoPhaseSlot->clearedWordA = 0;
        frame.twoPhaseSlot->headingAngleY = frame.spiralSlot->headingAngleY;
        frame.twoPhaseSlot->clearedWordB = 0;
        frame.twoPhaseSlot->phase = 0;
    }
    if (frame.spiralSlot->frameCounter < 8) {
        g_BattleSpecPetrifyActiveCount++;
    }
    if (frame.spiralSlot->frameCounter > 24) {
        g_BattleSpecPetrifyActiveCount--;
    }
    (frame.spiralSlot->frameCounter)++;
    if (frame.spiralSlot->frameCounter == 32) {
        frame.spiralSlot->ownerSlot = BATTLE_TASK_FREE;
    }
}

/*
 * Per-frame tick of one two-phase sprite: installs the billboard matrix at its position with scale
 * 0x2400, loads the sprite of animation 0xB in phase 0 or 0xC in phase 1, and chains its draw onto
 * g_BattleSpecPetrifyDrawListHead. While the battle is not paused it advances the frame; at the
 * sprite group's frame count it switches to phase 1 and restarts, or retires after phase 1.
 */
// FUNCTION: FF7 0x0051e068
void __cdecl BattleFx_SpecialPetrifyTwoPhaseSpriteTask(void)
{
    BattleFxPetrifyTwoPhaseSpriteSlot *task;

    task = (BattleFxPetrifyTwoPhaseSpriteSlot *)BATTLE_CURRENT_TASK_SLOT;
    BattleFx_InstallBillboardMatrix(&task->offsetX, 0x2400 /* 2.25 */, 0);
    if (task->phase == 0) {
        g_BattleSpecPetrifySpriteRequest1.sprite[0].spriteGroup = (BattleFxSpriteGroup *)Gfx_ModelTableGetLoadedRecord(11, g_BattleSpecPetrifyLoadedResTable);
        g_BattleSpecPetrifySpriteRequest1.sprite[0].drawObj = Gfx_ModelTableGetSpriteObject(11, g_BattleSpecPetrifyLoadedResTable);
    } else {
        g_BattleSpecPetrifySpriteRequest1.sprite[0].spriteGroup = (BattleFxSpriteGroup *)Gfx_ModelTableGetLoadedRecord(12, g_BattleSpecPetrifyLoadedResTable);
        g_BattleSpecPetrifySpriteRequest1.sprite[0].drawObj = Gfx_ModelTableGetSpriteObject(12, g_BattleSpecPetrifyLoadedResTable);
    }
    g_BattleSpecPetrifySpriteRequest1.sprite[0].frame = task->frameCounter;
    g_BattleSpecPetrifyDrawListHead = BattleFx_SubmitSpriteDraw(&g_BattleSpecPetrifySpriteRequest1.sprite[0], g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleSpecPetrifyDrawListHead);
    if (g_BattleIsPaused == 0 && g_BattleSpecPetrifySpriteRequest1.sprite[0].spriteGroup != 0) {
        (task->frameCounter)++;
        if (task->frameCounter >= ((BattlePetrifySpriteGroup *)g_BattleSpecPetrifySpriteRequest1.sprite[0].spriteGroup)->header->frameCount) {
            if (task->phase == 0) {
                task->phase = 1;
                task->frameCounter = 0;
            } else {
                task->ownerSlot = BATTLE_TASK_FREE;
            }
        }
    }
}
} /* extern "C" */
