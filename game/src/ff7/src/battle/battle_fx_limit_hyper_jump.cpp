// src/ff7/src/battle/battle_fx_limit_hyper_jump.cpp
// Limit Break [30] (Cid Lv 2-1): Hyper Jump (Japanese: ハイパージャンプ, dev tag: "LIMIT3/H_JUMP" / HJump)
// Original: unknown (no retail __FILE__ path names this TU)
// Contents: H-Jump limit effect: loads its resources, sets up particle velocities and a timeline
//   that resolves actor bone motion, then runs sprite, model and displaced-mesh tasks with particle
//   stepping.
/* C++ TU (retail .cpp); extern "C" keeps C symbol linkage. */
#include "ff7/types/battle.h"
#include "ff7/types/battle_limit.h"
#include "ff7/battle_tasks.h"
#include "lib/types/graphics.h"
#include "lib/codegen.h"
#include "lib/types/polygon.h"
#include "ff7/camera_script.h"
#include <stdlib.h>
#include <string.h>
#include "ff7/api/battle.h"
#include "ff7/api/menu.h"
#include "lib/api/sound.h"
#include "lib/api/graphics.h"
extern "C" {

#pragma intrinsic(memset)

// clang-format off
// GLOBAL: FF7 0x00806e68
unsigned char g_BattleFxLimitHyperJumpDataPool[3624] EXE_DATA;
// GLOBAL: FF7 0x00807c90
unsigned char g_BattleLimitHyperJumpMeshTable0[912] EXE_DATA;
/* Kept split: 0x00808020 + 96 == 0x00808080, which collides with RGB 0x808080 immediates. */
// GLOBAL: FF7 0x00808020
// PORT(arm): merged with the two following rawData arrays into one 912-byte object; BlendTo is indexed past 4 bytes and the linker no longer guarantees adjacency.
unsigned char g_BattleLimitHyperJumpMeshTable1[912] EXE_DATA;
// GLOBAL: FF7 0x008083b0
unsigned char g_BattleLimitHyperJumpMeshTable2[912] EXE_DATA;
// GLOBAL: FF7 0x00808740
unsigned char g_BattleLimitHyperJumpMeshTable3[912] EXE_DATA;
// GLOBAL: FF7 0x00808ad0
unsigned int g_BattleLimitHyperJumpModelLoadRows[50] EXE_DATA = {0, (unsigned int)"FORCE.RSD", 0x00000000, 0x00000000, 0x00000000, 0, (unsigned int)"KOU.RSD", 0x00000000, 0x00000000, 0x00000000, 0, (unsigned int)"HIKARI.RSD", 0x00000000, 0x00000000, 0x00000000, 0, (unsigned int)"WA.RSD", 0x00000000, 0x00000000, 0x00000000, 0, (unsigned int)"WA1.RSD", 0x00000000, 0x00000000, 0x00000000, 0, (unsigned int)"DOMU1.RSD", 0x00000000, 0x00000000, 0x00000000, 0, (unsigned int)"DOMU3.RSD", 0x00000000, 0x00000000, 0x00000000, 0, (unsigned int)"DOMU5.RSD", 0x00000000, 0x00000000, 0x00000000, 0, (unsigned int)"HYPER00.TIM", (unsigned int)"H_JUMP.SPT", 0x00000000, 0x00000000, 0, (unsigned int)"HYPER01.TIM", (unsigned int)"HJ_HIT.SPT", 0x00000000, 0x00000000};
// GLOBAL: FF7 0x00808b98
struct BattleLimitGreasedLightningSpriteRequest g_BattleLimitHyperJumpSpriteRequest1 EXE_DATA;
// GLOBAL: FF7 0x00808ba8
struct BattleLimitHyperJumpSpriteRequest2 g_BattleLimitHyperJumpSpriteRequest2 EXE_DATA;
// GLOBAL: FF7 0x00808bb8
struct BattleLimitHyperJumpModelReqA g_BattleLimitHyperJumpModelReqA EXE_DATA;
// GLOBAL: FF7 0x00808bd0
BattleLimitHJumpModelReqB g_BattleLimitHyperJumpModelReqB EXE_DATA = {
    0, {0, 0, 0, 0, 0, 0}, 0, {0, 0, 0, 0}, {0, 0, 0}, {0},
    0, {0, 0, 0, 0, 0, 0}, 0, {0, 0, 0, 0}, (int)((char *)&g_BattleFxLimitHyperJumpDataPool + 0x0),
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0}, {0}
};
// GLOBAL: FF7 0x00808c20
struct BattleLimitHyperJumpCompositeModelDrawReq g_BattleLimitHyperJumpCompositeModelDrawReq EXE_DATA;
// GLOBAL: FF7 0x00808c58
unsigned char g_BattleLimitHyperJumpModelReqC[20] EXE_DATA;
unsigned char g_rawData_00808c6c[4] = {0xe0, 0xfc, 0x00, 0x00};
// The velocity of each of the 176 particles.
// GLOBAL: FF7 0x00aef838
struct BattleLimitHyperJumpParticleVec g_BattleLimitHyperJumpParticleVelocities[176] = {0};
// GLOBAL: FF7 0x00aefdb8
struct BattleLimitHyperJumpParticleState1 g_BattleLimitHyperJumpPrevPosXY = {0};
// GLOBAL: FF7 0x00aefdbc
short g_BattleLimitHyperJumpPrevPosZ = 0;
// GLOBAL: FF7 0x00aefdc0
unsigned char g_BattleLimitHyperJumpBoneDeltaXY[4] = {0};
// GLOBAL: FF7 0x00aefdc4
short g_BattleLimitHyperJumpBoneDeltaZ = 0;
// The position of each of the 176 particles.
// GLOBAL: FF7 0x00aefdc8
struct BattleLimitHyperJumpParticleVec g_BattleLimitHyperJumpParticlePositions[176] = {0};
// GLOBAL: FF7 0x00af0348
int g_BattleLimitHyperJumpCentroid = 0;
unsigned char g_bssPad_00af034c[4] = {0};
// GLOBAL: FF7 0x00af0350
int g_BattleLimitHyperJumpDrawList = 0;
// GLOBAL: FF7 0x00af0354
short g_BattleLimitHyperJumpTargets = 0;
// GLOBAL: FF7 0x00af0358
int g_BattleLimitHyperJumpBlendFrom = 0;
// GLOBAL: FF7 0x00af035c
int g_BattleLimitHyperJumpBlendTo = 0;
// GLOBAL: FF7 0x00af0360
int g_BattleLimitHyperJumpBlendStep = 0;
// GLOBAL: FF7 0x00af0364
struct GfxTableCursor *g_BattleLimitHyperJumpResTable = 0;
// GLOBAL: FF7 0x00af0368
int g_BattleLimitHyperJumpZeroAnglesA = 0;
unsigned char g_bssPad_00af036c[4] = {0};
// GLOBAL: FF7 0x00af0370
int g_BattleLimitHyperJumpZeroAnglesB = 0;
unsigned char g_bssPad_00af0374[4] = {0};
// GLOBAL: FF7 0x00af0378
int g_BattleLimitHyperJumpGrowScaleX = 0;
// GLOBAL: FF7 0x00af037c
int g_BattleLimitHyperJumpGrowScaleY = 0;
// GLOBAL: FF7 0x00af0380
int g_BattleLimitHyperJumpGrowScaleZ = 0;
unsigned char g_bssPad_00af0384[4] = {0};
// GLOBAL: FF7 0x00af0388
int g_BattleLimitHyperJumpZeroAnglesC = 0;
unsigned char g_bssPad_00af038c[4] = {0};
// clang-format on

#pragma intrinsic(memcpy)
#pragma function(memcpy)

// Loads the LIMIT3/H_JUMP model table when the battle scene exists and the table is not loaded yet.
// FUNCTION: FF7 0x004afd20
void __cdecl BattleFx_LimitLoadResHyperJump(void)
{
    GfxModelTableBank *ownerHandle;
    GfxResourceRequest recordBuf;
    int kind;
    char pathText[200];
    GfxResourceRequest *pRequest;
    int loadRows8;

    if (g_pBattle3dScene != 0 && g_BattleLimitHyperJumpResTable == 0) {
        kind = 0xA;
        loadRows8 = (int)&g_BattleLimitHyperJumpModelLoadRows;
        ownerHandle = (GfxModelTableBank *)(g_pBattle3dScene->modelTableBank);
        pRequest = &recordBuf;
        Gfx_InitResourceRequest(pRequest);
        pRequest->groupTag = 0;
        // STRING: FF7 0x00808cf4
        pRequest->resourcePath = (char *)BattleFx_BuildResourcePath("LIMIT3/H_JUMP", pathText);
        Gfx_LoadModelTableIfAbsent(kind, loadRows8, pRequest, &g_BattleLimitHyperJumpResTable, ownerHandle);
    }
}

// Blends one vertex of a polygon set part: each of the three signed-short coordinates of row index of
// the g_BattleLimitHyperJumpBlendFrom table moves toward the same row of g_BattleLimitHyperJumpBlendTo by
// g_BattleLimitHyperJumpBlendStep / 20.0, and is stored as a float in dst. unusedArg is ignored and the
// factor is not clamped.
// FUNCTION: FF7 0x004afdb0
void __cdecl BattleFx_LimitHyperJumpBlendPolygonSetVertices(int index, int unusedArg, BattleFxHellBomberEndVertex *dst)
{
    float factor;
    Vec3sPacked *loadedRow;
    Vec3sPacked *actorRow;
    int x0;
    int offsetX;
    int originZ;
    int offsetY;
    int y0;
    int distZ;

    factor = g_BattleLimitHyperJumpBlendStep / 2e+01f;
    actorRow = (Vec3sPacked *)(g_BattleLimitHyperJumpBlendFrom + index * 8);
    loadedRow = (Vec3sPacked *)(g_BattleLimitHyperJumpBlendTo + index * 8);
    x0 = actorRow->vx;
    dst->posX = x0 + (offsetX = loadedRow->vx - actorRow->vx) * factor;
    y0 = actorRow->vy;
    dst->posY = y0 + (offsetY = loadedRow->vy - actorRow->vy) * factor;
    originZ = actorRow->vz;
    dst->posZ = originZ + (distZ = loadedRow->vz - actorRow->vz) * factor;
}

// Loads the H-Jump resources and resets the blend step, then blends the vertices of models five and
// six with their own pair of mesh tables (Gfx_ForEachPolygonSetPart with
// BattleFx_LimitHyperJumpBlendPolygonSetVertices), starts the effect and returns zero.
// FUNCTION: FF7 0x004afe6d
int __cdecl BattleFx_LimitEnterHyperJump(int targetMask, int actorIdx)
{
    int val;

    BattleFx_LimitLoadResHyperJump();
    g_BattleLimitHyperJumpBlendStep = 0;
    val = Gfx_ModelTableGetRenderObject(5, g_BattleLimitHyperJumpResTable);
    g_BattleLimitHyperJumpBlendFrom = (int)&g_BattleLimitHyperJumpMeshTable0;
    g_BattleLimitHyperJumpBlendTo = (int)&g_BattleLimitHyperJumpMeshTable1;
    if (val != 0) {
        Gfx_ForEachPolygonSetPart((DxGroupPartCallback)BattleFx_LimitHyperJumpBlendPolygonSetVertices, *(int *)((char *)val + 4));
    }
    val = Gfx_ModelTableGetRenderObject(6, g_BattleLimitHyperJumpResTable);
    g_BattleLimitHyperJumpBlendFrom = (int)&g_BattleLimitHyperJumpMeshTable2;
    g_BattleLimitHyperJumpBlendTo = (int)&g_BattleLimitHyperJumpMeshTable3;
    if (val != 0) {
        Gfx_ForEachPolygonSetPart((DxGroupPartCallback)BattleFx_LimitHyperJumpBlendPolygonSetVertices, *(int *)((char *)val + 4));
    }
    BattleFx_LimitBeginHyperJump(targetMask, actorIdx);
    return 0;
}

// Stores the target mask and the centroid of its actors, allocates the timeline task with the caster's
// actor index, and initialises the particle velocities.
// FUNCTION: FF7 0x004aff18
void __cdecl BattleFx_LimitBeginHyperJump(int targetMask, int actorIdx)
{
    struct BattleTaskSlot *slot;

    g_BattleLimitHyperJumpTargets = targetMask;
    Battle_GetActorMaskCentroid(targetMask, (short *)&g_BattleLimitHyperJumpCentroid);
    slot = BATTLE_NEW_TASK_SLOT(BattleFx_LimitHyperJumpTimelineTask);
    ((BattleFxLimitHyperJumpRecord *)slot)->actorIndex = actorIdx;
    BattleFx_LimitHyperJumpInitParticleVelocities();
}

// Initialises the 176 particles: each starts at the origin with a velocity of a random radius
// (rand() % 200) in a random direction (rand() % 4096) in the X/Z plane and an upward speed of
// -rand() % 100 - 100.
// FUNCTION: FF7 0x004aff67
void __cdecl BattleFx_LimitHyperJumpInitParticleVelocities(void)
{
    short angle;
    short index;
    short radius;

    for (index = 0; index < 176; index++) {
        radius = rand() % 200;
        angle = rand() % 0x1000;
        g_BattleLimitHyperJumpParticlePositions[index].z = 0;
        g_BattleLimitHyperJumpParticlePositions[index].y = 0;
        g_BattleLimitHyperJumpParticlePositions[index].x = 0;
        g_BattleLimitHyperJumpParticleVelocities[index].x = CosFixed(angle) * radius >> 12;
        g_BattleLimitHyperJumpParticleVelocities[index].z = SinFixed(angle) * radius >> 12;
        g_BattleLimitHyperJumpParticleVelocities[index].y = -rand() % 100 - 100;
    }
}

// Timeline of the H-Jump. While unpaused it tracks the caster's bone position and its per-frame
// displacement. Frame 0 loads the four sounds; 28, 54 and 60 start sounds and the bone-oriented model;
// at frame 60 it also starts the scaling, sprite, oscillating (eight) and growing models around the
// bone, with an extra scaling model on even frames up to 64, and from 60 to 79 three moving sprites
// per frame in random directions. Frame 80 allocates a record for each target and plays the final
// sound. Frame 100 retires the task and releases the sounds.
// FUNCTION: FF7 0x004b0050
void __cdecl BattleFx_LimitHyperJumpTimelineTask(void)
{
    short bone[4];
    short i8;
    short theta;
    int b[2];
    BattleFxLimitHyperJumpRecord *taskPtr;
    BattleFxLimitHyperJumpTask *pChild;
    int e[2];
    int g[3];

    taskPtr = (BattleFxLimitHyperJumpRecord *)BATTLE_CURRENT_TASK_SLOT;
    if (g_BattleIsPaused != 0) {
        return;
    }
    Battle_GetBoneWorldPos(taskPtr->actorIndex,
                           g_BattleActorRecords[taskPtr->actorIndex].targetBone, bone);
    *(short *)&g_BattleLimitHyperJumpBoneDeltaXY = bone[0] - g_BattleLimitHyperJumpPrevPosXY.prevPosX;
    *(short *)((char *)&g_BattleLimitHyperJumpBoneDeltaXY + 0x2) = bone[1] - g_BattleLimitHyperJumpPrevPosXY.prevPosY;
    g_BattleLimitHyperJumpBoneDeltaZ = bone[2] - g_BattleLimitHyperJumpPrevPosZ;
    g_BattleLimitHyperJumpPrevPosXY.prevPosX = bone[0];
    g_BattleLimitHyperJumpPrevPosXY.prevPosY = bone[1];
    g_BattleLimitHyperJumpPrevPosZ = bone[2];
    if (taskPtr->frame == 0) {
        SfxLoadIntoBuffer(0x30, 0);
        SfxLoadIntoBuffer(0xD4, 0);
        SfxLoadIntoBuffer(0x98, 0);
        SfxLoadIntoBuffer(0xFA, 0);
    }
    if (taskPtr->frame == 28) {
        Battle_PlaySfxPannedToActor(0x30, taskPtr->actorIndex, 0);
    }
    if (taskPtr->frame == 54) {
        pChild = (BattleFxLimitHyperJumpTask *)BATTLE_NEW_TASK_SLOT(BattleFx_LimitHyperJumpBoneOrientedModelTask);
        pChild->actorIndex = taskPtr->actorIndex;
        Battle_PlaySfxPannedToActor(0xD4, taskPtr->actorIndex, 0);
    }
    if (taskPtr->frame == 60) {
        Battle_GetBoneWorldPos(taskPtr->actorIndex,
                               g_BattleActorRecords[taskPtr->actorIndex].targetBone,
                               &taskPtr->posX);
        taskPtr->posY = 0;
        pChild = (BattleFxLimitHyperJumpTask *)BATTLE_NEW_TASK_SLOT(BattleFx_LimitHyperJumpScalingModelTask);
        pChild->posX = taskPtr->posX;
        pChild->posY = taskPtr->posY;
        pChild->posZ = taskPtr->posZ;
        pChild->direction = 0;
        pChild = (BattleFxLimitHyperJumpTask *)BATTLE_NEW_TASK_SLOT(BattleFx_LimitHyperJumpSpriteAnimationTask);
        pChild->posX = taskPtr->posX;
        pChild->posY = taskPtr->posY;
        pChild->posZ = taskPtr->posZ;
        for (i8 = 0; i8 < 8; i8++) {
            pChild = (BattleFxLimitHyperJumpTask *)BATTLE_NEW_TASK_SLOT(BattleFx_LimitHyperJumpOscillatingModelTask);
            pChild->posX = taskPtr->posX;
            pChild->posY = taskPtr->posY;
            pChild->posZ = taskPtr->posZ;
            pChild->velocityX = (i8 / 4 << 8) + 512;
            pChild->velocityY = i8 << 10;
            pChild->angleStep = 0x100 /* 22.5 deg */;
            pChild->spinAngle = 0x3E8;
            pChild->direction = i8 / 4 * 2 - 1;
        }
        pChild = (BattleFxLimitHyperJumpTask *)BATTLE_NEW_TASK_SLOT(BattleFx_LimitHyperJumpGrowingModelsTask);
        pChild->posX = taskPtr->posX;
        pChild->posY = taskPtr->posY;
        pChild->posZ = taskPtr->posZ;
        Battle_PlaySfxPannedToActor(0x98, taskPtr->actorIndex, 0);
    }
    if (taskPtr->frame >= 60 && taskPtr->frame < 66 && taskPtr->frame % 2 == 0) {
        pChild = (BattleFxLimitHyperJumpTask *)BATTLE_NEW_TASK_SLOT(BattleFx_LimitHyperJumpScalingModelTask);
        pChild->posX = taskPtr->posX;
        pChild->posY = taskPtr->posY;
        pChild->posZ = taskPtr->posZ;
        pChild->posY += ((short *)&((BattleFxModelDrawRequest *)&g_BattleLimitHyperJumpModelReqC)->resourceHandle)[(taskPtr->frame - 0x3C) / 2];
        pChild->direction = 1;
    }
    if (taskPtr->frame >= 60 && taskPtr->frame < 80) {
        for (i8 = 0; i8 < 3; i8++) {
            theta = rand() % 0x1000;
            pChild = (BattleFxLimitHyperJumpTask *)BATTLE_NEW_TASK_SLOT(BattleFx_LimitHyperJumpMovingSpriteTask);
            pChild->posX = taskPtr->posX;
            pChild->posY = taskPtr->posY;
            pChild->posZ = taskPtr->posZ;
            pChild->velocityX = SinFixed(theta) * 0x12C >> 12;
            pChild->velocityZ = CosFixed(theta) * 0x12C >> 12;
            pChild->velocityY = -rand() % 100;
        }
    }
    if (taskPtr->frame == 80) {
        for (i8 = 0; i8 < 10; i8++) {
            if ((g_BattleLimitHyperJumpTargets & 1 << i8) != 0) {
                Battle_PostActorHitOrHurtMessage(i8);
            }
        }
        Battle_PlaySfxPannedToActor(0xFA, taskPtr->actorIndex, 0);
    }
    (taskPtr->frame)++;
    if (taskPtr->frame == 100) {
        taskPtr->ownerSlot = BATTLE_TASK_FREE;
        Sfx_ReleaseCachedBuffer(0x30, 0xF);
        Sfx_ReleaseCachedBuffer(0xD4, 0xF);
        Sfx_ReleaseCachedBuffer(0x98, 0xF);
        Sfx_ReleaseCachedBuffer(0xFA, 0xF);
    }
}

// Draws the animated H-Jump sprite (resource table entry 9) as a billboard at the task's position. While
// unpaused the frame advances and the task retires at the animation's frame count.
// FUNCTION: FF7 0x004b060b
void __cdecl BattleFx_LimitHyperJumpSpriteAnimationTask(void)
{
    BattleFxPulseOfLifeSprite *task;

    task = (BattleFxPulseOfLifeSprite *)BATTLE_CURRENT_TASK_SLOT;
    (g_BattleLimitHyperJumpSpriteRequest1.spriteHandle) = Gfx_ModelTableGetLoadedRecord(9, g_BattleLimitHyperJumpResTable);
    g_BattleLimitHyperJumpSpriteRequest1.res = Gfx_ModelTableGetSpriteObject(9, g_BattleLimitHyperJumpResTable);
    BattleFx_InstallBillboardMatrix(&task->posX, 0x2000 /* 2.0 */, 0);
    g_BattleLimitHyperJumpSpriteRequest1.frame = task->frame;
    g_BattleOverlayDrawListHead = BattleFx_SubmitSpriteDraw(&g_BattleLimitHyperJumpSpriteRequest1, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleOverlayDrawListHead);
    if (g_BattleIsPaused == 0 && (g_BattleLimitHyperJumpSpriteRequest1.spriteHandle) != 0) {
        (task->frame)++;
        if (task->frame == *(int *)((char *)*(int *)(g_BattleLimitHyperJumpSpriteRequest1.spriteHandle) + 4)) {
            task->ownerSlot = BATTLE_TASK_FREE;
        }
    }
}

// Draws the moving H-Jump sprite (resource table entry 8) as a billboard at the task's position. While
// unpaused the position advances by the velocity, the frame advances, and the task retires at the
// animation's frame count.
// FUNCTION: FF7 0x004b06dc
void __cdecl BattleFx_LimitHyperJumpMovingSpriteTask(void)
{
    BattleFxPulseOfLifeSprite *task;

    task = (BattleFxPulseOfLifeSprite *)BATTLE_CURRENT_TASK_SLOT;
    (g_BattleLimitHyperJumpSpriteRequest2.spriteHandle) = Gfx_ModelTableGetLoadedRecord(8, g_BattleLimitHyperJumpResTable);
    g_BattleLimitHyperJumpSpriteRequest2.res = Gfx_ModelTableGetSpriteObject(8, g_BattleLimitHyperJumpResTable);
    BattleFx_InstallBillboardMatrix(&task->posX, 0x2000 /* 2.0 */, 0);
    g_BattleLimitHyperJumpSpriteRequest2.frame = task->frame;
    g_BattleOverlayDrawListHead = BattleFx_SubmitSpriteDraw(&g_BattleLimitHyperJumpSpriteRequest2, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleOverlayDrawListHead);
    if (g_BattleIsPaused == 0) {
        task->posX += task->velocityX;
        task->posY += task->velocityY;
        task->posZ += task->velocityZ;
        if ((g_BattleLimitHyperJumpSpriteRequest2.spriteHandle) != 0) {
            (task->frame)++;
            if (task->frame == *(int *)((char *)*(int *)(g_BattleLimitHyperJumpSpriteRequest2.spriteHandle) + 4)) {
                task->ownerSlot = BATTLE_TASK_FREE;
            }
        }
    }
}

// Draws a black model of the table entry selected by modelIndex, rotated by zero angles and scaled
// uniformly by timer * 0x4B0 at the task's position. Drawing continues while paused; otherwise the timer
// advances and the task retires at 20.
// FUNCTION: FF7 0x004b07ec
void __cdecl BattleFx_LimitHyperJumpScalingModelTask(void)
{
#pragma pack(push, 1)
    /* Locals by stack slot: see FRAME UNION in lib/codegen.h. */
    union {
        unsigned char storage[84];
        PsxMatrix rotMatrix;
        struct { unsigned char pad_to_20[0x20]; BattleFxHyperJumpSlot *taskSlot; };
        struct { unsigned char pad_to_24[0x24]; PsxMatrix composedMatrix; };
        struct { unsigned char pad_to_44[0x44]; VECTOR scaleX; };
    } frame;
#pragma pack(pop)

    frame.taskSlot = (BattleFxHyperJumpSlot *)BATTLE_CURRENT_TASK_SLOT;
    RotMatrixXYZ(&g_BattleLimitHyperJumpZeroAnglesA, &frame.rotMatrix);
    frame.scaleX.vz = frame.taskSlot->timer * 0x4B0;
    frame.scaleX.vy = frame.scaleX.vz;
    frame.scaleX.vx = frame.scaleX.vy;
    ScaleMatrix(&frame.rotMatrix, &frame.scaleX);
    frame.rotMatrix.t[0] = frame.taskSlot->posX;
    frame.rotMatrix.t[1] = frame.taskSlot->posY;
    frame.rotMatrix.t[2] = frame.taskSlot->posZ;
    MultiplyMatrix(&g_BattleCameraTransform, &frame.rotMatrix, &frame.composedMatrix);
    SetRotMatrix(&frame.composedMatrix);
    SetTransMatrix(&frame.composedMatrix);
    SetDrawColorRGB(0, 0, 0);
    g_BattleLimitHyperJumpModelReqA.timerStep = frame.taskSlot->timer * 200;
    (g_BattleLimitHyperJumpModelReqA.selectedRes) = Gfx_ModelTableGetRenderObject((&g_BattleLimitHyperJumpModelReqA.resArray)[frame.taskSlot->modelIndex], g_BattleLimitHyperJumpResTable);
    g_BattleLimitHyperJumpDrawList = BattleFx_SubmitModelDraw((BattleFxModelDraw *)&g_BattleLimitHyperJumpModelReqA, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleLimitHyperJumpDrawList);
    if (g_BattleIsPaused != 0) {
        return;
    }
    (frame.taskSlot->timer)++;
    if (frame.taskSlot->timer == 20) {
        frame.taskSlot->ownerSlot = BATTLE_TASK_FREE;
    }
}

// Draws model one oscillating: its X angle follows a sine of the step times the jump amplitude, its Y
// angle accumulates angleStep, and its scale grows by 0x78 per frame until step 20. The fade level is
// zero below step 20 and then rises. Drawing continues while paused; otherwise the step advances and
// the task retires at 40.
// FUNCTION: FF7 0x004b092d
void __cdecl BattleFx_LimitHyperJumpOscillatingModelTask(void)
{
#pragma pack(push, 1)
    /* Locals by stack slot: see FRAME UNION in lib/codegen.h. */
    union {
        unsigned char storage[80];
        int descriptorAngle;
        struct { unsigned char pad_to_4[0x4]; SVECTOR angleX; };
        struct { unsigned char pad_to_C[0xC]; PsxMatrix rotMatrix; };
        struct { unsigned char pad_to_2C[0x2C]; BattleFxLimitHyperJumpModel *taskSlot; };
        struct { unsigned char pad_to_30[0x30]; PsxMatrix composedMatrix; };
    } frame;
#pragma pack(pop)

    frame.taskSlot = (BattleFxLimitHyperJumpModel *)BATTLE_CURRENT_TASK_SLOT;
    g_BattleLimitHyperJumpModelReqB.modelRes = Gfx_ModelTableGetRenderObject(1, g_BattleLimitHyperJumpResTable);
    if (frame.taskSlot->step < 20) {
        frame.descriptorAngle = 0;
    } else {
        frame.descriptorAngle = (frame.taskSlot->step - 0x14) * 0xC8;
    }
    g_BattleLimitHyperJumpModelReqB.fadeLevel = *(short *)&frame.descriptorAngle;
    frame.angleX.vx = frame.taskSlot->jumpBase + (SinFixed(frame.taskSlot->step << 9) << 6 >> 12) * frame.taskSlot->jumpAmplitude;
    frame.angleX.vy = frame.taskSlot->angle;
    frame.angleX.vz = 0;
    RotMatrix(&frame.angleX, &frame.rotMatrix);
    g_BattleLimitHyperJumpModelReqB.scale[1] = frame.taskSlot->spinAngle;
    ScaleMatrix(&frame.rotMatrix, g_BattleLimitHyperJumpModelReqB.scale);
    frame.rotMatrix.t[0] = frame.taskSlot->posX;
    frame.rotMatrix.t[1] = frame.taskSlot->posY;
    frame.rotMatrix.t[2] = frame.taskSlot->posZ;
    MultiplyMatrix(&g_BattleCameraTransform, &frame.rotMatrix, &frame.composedMatrix);
    SetRotMatrix(&frame.composedMatrix);
    SetTransMatrix(&frame.composedMatrix);
    SetDrawColorRGB(0, 0, 0);
    g_BattleLimitHyperJumpDrawList = BattleFx_SubmitModelDraw((BattleFxModelDraw *)&g_BattleLimitHyperJumpModelReqB, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleLimitHyperJumpDrawList);
    if (g_BattleIsPaused != 0) {
        return;
    }
    if (frame.taskSlot->step < 20) {
        frame.taskSlot->spinAngle += 0x78;
    }
    frame.taskSlot->angle += frame.taskSlot->angleStep;
    (frame.taskSlot->step)++;
    if (frame.taskSlot->step == 40) {
        frame.taskSlot->ownerSlot = BATTLE_TASK_FREE;
    }
}

// Draws models five, six and two in black, scaled uniformly by frame * 0xC8 + 0x2000 at the task's
// position. While unpaused it blends the vertices of models five and six with their mesh tables. At frame
// 20 it starts the displaced-mesh task at the same position, plays a sound and retires.
// FUNCTION: FF7 0x004b0ae6
void __cdecl BattleFx_LimitHyperJumpGrowingModelsTask(void)
{
#pragma pack(push, 1)
    /* Locals by stack slot: see FRAME UNION in lib/codegen.h. */
    union {
        unsigned char storage[144];
        struct { unsigned char pad_to_24[0x24]; PsxMatrix rotMatrix; };
        struct { unsigned char pad_to_44[0x44]; BattleFxPositionedSpriteSlot *spawnedSlot; };
        struct { unsigned char pad_to_50[0x50]; BattleFxLimitHyperJumpRecord *taskSlot; };
        struct { unsigned char pad_to_54[0x54]; PsxMatrix composedMatrix; };
    } frame;
#pragma pack(pop)

    frame.taskSlot = (BattleFxLimitHyperJumpRecord *)BATTLE_CURRENT_TASK_SLOT;
    RotMatrix((SVECTOR *)&g_BattleLimitHyperJumpZeroAnglesC, &frame.rotMatrix);
    g_BattleLimitHyperJumpGrowScaleZ = frame.taskSlot->frame * 0xC8 + 0x2000;
    g_BattleLimitHyperJumpGrowScaleY = g_BattleLimitHyperJumpGrowScaleZ;
    g_BattleLimitHyperJumpGrowScaleX = g_BattleLimitHyperJumpGrowScaleY;
    ScaleMatrix(&frame.rotMatrix, &g_BattleLimitHyperJumpGrowScaleX);
    frame.rotMatrix.t[0] = frame.taskSlot->posX;
    frame.rotMatrix.t[1] = frame.taskSlot->posY;
    frame.rotMatrix.t[2] = frame.taskSlot->posZ;
    MultiplyMatrix(&g_BattleCameraTransform, &frame.rotMatrix, &frame.composedMatrix);
    SetRotMatrix(&frame.composedMatrix);
    SetTransMatrix(&frame.composedMatrix);
    SetDrawColorRGB(0, 0, 0);
    (g_BattleLimitHyperJumpCompositeModelDrawReq.modelHandle) = Gfx_ModelTableGetRenderObject(5, g_BattleLimitHyperJumpResTable);
    g_BattleLimitHyperJumpDrawList = BattleFx_SubmitModelDraw((BattleFxModelDraw *)&g_BattleLimitHyperJumpCompositeModelDrawReq, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleLimitHyperJumpDrawList);
    (g_BattleLimitHyperJumpCompositeModelDrawReq.modelHandle) = Gfx_ModelTableGetRenderObject(6, g_BattleLimitHyperJumpResTable);
    g_BattleLimitHyperJumpDrawList = BattleFx_SubmitModelDraw((BattleFxModelDraw *)&g_BattleLimitHyperJumpCompositeModelDrawReq, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleLimitHyperJumpDrawList);
    (g_BattleLimitHyperJumpCompositeModelDrawReq.modelHandle) = Gfx_ModelTableGetRenderObject(2, g_BattleLimitHyperJumpResTable);
    g_BattleLimitHyperJumpDrawList = BattleFx_SubmitModelDraw((BattleFxModelDraw *)&g_BattleLimitHyperJumpCompositeModelDrawReq, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleLimitHyperJumpDrawList);
    if (g_BattleIsPaused != 0) {
        return;
    }
    g_BattleLimitHyperJumpBlendStep = frame.taskSlot->frame + 1;
    (g_BattleLimitHyperJumpCompositeModelDrawReq.modelHandle) = Gfx_ModelTableGetRenderObject(5, g_BattleLimitHyperJumpResTable);
    g_BattleLimitHyperJumpBlendFrom = (int)&g_BattleLimitHyperJumpMeshTable0;
    g_BattleLimitHyperJumpBlendTo = (int)&g_BattleLimitHyperJumpMeshTable1;
    if ((g_BattleLimitHyperJumpCompositeModelDrawReq.modelHandle) != 0) {
        Gfx_ForEachPolygonSetPart((DxGroupPartCallback)BattleFx_LimitHyperJumpBlendPolygonSetVertices, *(int *)((char *)(g_BattleLimitHyperJumpCompositeModelDrawReq.modelHandle) + 4));
    }
    (g_BattleLimitHyperJumpCompositeModelDrawReq.modelHandle) = Gfx_ModelTableGetRenderObject(6, g_BattleLimitHyperJumpResTable);
    g_BattleLimitHyperJumpBlendFrom = (int)&g_BattleLimitHyperJumpMeshTable2;
    g_BattleLimitHyperJumpBlendTo = (int)&g_BattleLimitHyperJumpMeshTable3;
    if ((g_BattleLimitHyperJumpCompositeModelDrawReq.modelHandle) != 0) {
        Gfx_ForEachPolygonSetPart((DxGroupPartCallback)BattleFx_LimitHyperJumpBlendPolygonSetVertices, *(int *)((char *)(g_BattleLimitHyperJumpCompositeModelDrawReq.modelHandle) + 4));
    }
    (frame.taskSlot->frame)++;
    if (frame.taskSlot->frame == 20) {
        frame.spawnedSlot = (BattleFxPositionedSpriteSlot *)BATTLE_NEW_TASK_SLOT(BattleFx_LimitHyperJumpDisplacedMeshTask);
        frame.spawnedSlot->posX = frame.taskSlot->posX;
        frame.spawnedSlot->posY = frame.taskSlot->posY;
        frame.spawnedSlot->posZ = frame.taskSlot->posZ;
        Battle_PlaySfxPannedToActor(0x98, (short)frame.taskSlot->actorIndex, 0);
        frame.taskSlot->ownerSlot = BATTLE_TASK_FREE;
    }
}

// Draws the displaced mesh (model seven) with a fade alpha that decreases by 6 per frame, over a camera
// matrix and a second matrix rotated about X by the frame. While unpaused it steps the bouncing particles
// and advances the frame, retiring at 20. Drawing continues while paused.
// FUNCTION: FF7 0x004b0d93
void __cdecl BattleFx_LimitHyperJumpDisplacedMeshTask(void)
{
#pragma pack(push, 1)
    /* Locals by stack slot: see FRAME UNION in lib/codegen.h. */
    union {
        unsigned char storage[100];
        PsxMatrix xRotMatrix;
        struct { unsigned char pad_to_20[0x20]; PsxMatrix rotMatrix; };
        struct { unsigned char pad_to_40[0x40]; BattleFxLimitCosmoMemoryGrowState *taskSlot; };
        struct { unsigned char pad_to_44[0x44]; PsxMatrix composedMatrix; };
    } frame;
#pragma pack(pop)

    frame.taskSlot = (BattleFxLimitCosmoMemoryGrowState *)BATTLE_CURRENT_TASK_SLOT;
    g_BattleLimitHyperJumpModelReqB.res = Gfx_ModelTableGetRenderObject(7, g_BattleLimitHyperJumpResTable);
    RotMatrix((SVECTOR *)&g_BattleLimitHyperJumpZeroAnglesB, &frame.rotMatrix);
    ScaleMatrix(&frame.rotMatrix, g_BattleLimitHyperJumpModelReqB.scale2);
    frame.rotMatrix.t[0] = frame.taskSlot->posX;
    frame.rotMatrix.t[1] = frame.taskSlot->posY;
    frame.rotMatrix.t[2] = frame.taskSlot->posZ;
    MultiplyMatrix(&g_BattleCameraTransform, &frame.rotMatrix, &frame.composedMatrix);
    RotMatrix((SVECTOR *)&g_BattleLimitHyperJumpZeroAnglesB, &frame.xRotMatrix);
    RotateMatrixX(frame.taskSlot->frameIndex << 8, &frame.xRotMatrix);
    SetDrawColorRGB(0, 0, 0);
    g_BattleLimitHyperJumpModelReqB.fadeAlpha = 0x80 - frame.taskSlot->frameIndex * 6;
    g_BattleLimitHyperJumpDrawList = BattleFx_LimitHyperJumpDrawPsxDisplacedMesh((BattleFxPsxDisplacedMeshRequest *)&g_BattleLimitHyperJumpModelReqB.meshReq, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, (BattlePsxDisplacedMeshPoly *)g_BattleLimitHyperJumpDrawList, (struct Vec3sPacked *)&g_BattleLimitHyperJumpParticlePositions, &frame.composedMatrix, (struct BattleGteViewMatrixScratch *)&frame.xRotMatrix);
    if (g_BattleIsPaused != 0) {
        return;
    }
    BattleFx_LimitHyperJumpStepBouncingParticles();
    (frame.taskSlot->frameIndex)++;
    if (frame.taskSlot->frameIndex == 20) {
        frame.taskSlot->ownerSlot = BATTLE_TASK_FREE;
    }
}

// Draws the flat-textured and then the shaded triangles of a PSX mesh, each displaced by its entry of
// offsets: every triangle is centred on its centroid, translated by the centroid plus the offset, and
// drawn unless the transform's flags set 0x60000. The flat colour comes from the record or from the
// request's shade. Returns the last packet.
// FUNCTION: FF7 0x004b0ed1
int __cdecl BattleFx_LimitHyperJumpDrawPsxDisplacedMesh(BattleFxPsxDisplacedMeshRequest *request, int unusedArg2, int unusedArg3, BattlePsxDisplacedMeshPoly *unusedArg4, Vec3sPacked *offsets, void *rotMatrix, struct BattleGteViewMatrixScratch *transMatrix)
{
    int a;
    int d;
    int cnt;
    Vec3sPacked *curVertPtr;
    int bits;
    int e;
    int triIndex;
    YasuiBoulderThrowTriOffsets *scratchBuf;
    int elemCount;
    int outMatrix;
    int x;
    Vec3sPacked *vert0Ptr;
    int meshOrigin;
    unsigned short polyWord;
    Vec3sPacked *vertB;
    BattlePsxDisplacedMeshPoly *polyPointer;
    BattleFxPsxTexturedQuad *quadRec;
    short tone;
    BattlePsxDisplacedMeshPoly *drawState;

    scratchBuf = (YasuiBoulderThrowTriOffsets *)Gfx_GetPsxScratchpadPtr(0xC0);
    outMatrix = (int)scratchBuf + 0x28;
    meshOrigin = request->meshOffset + 4;
    quadRec = (BattleFxPsxTexturedQuad *)(meshOrigin + *(int *)request->meshOffset);
    drawState = (BattlePsxDisplacedMeshPoly *)Gfx_GetPsxPacketScratchPtr();
    cnt = quadRec->flags;
    quadRec = (BattleFxPsxTexturedQuad *)((char *)quadRec + 2);
    polyWord = quadRec->flags & 0x19F | request->flagBits;
    quadRec = (BattleFxPsxTexturedQuad *)((char *)quadRec + 2);
    vert0Ptr = (Vec3sPacked *)(meshOrigin + quadRec->flags);
    vertB = (Vec3sPacked *)(meshOrigin + quadRec->vertex1);
    curVertPtr = (Vec3sPacked *)(meshOrigin + quadRec->vertex2);
    for (triIndex = 0; triIndex < cnt; triIndex++) {
        scratchBuf->centerX = (vert0Ptr->vx + vertB->vx + curVertPtr->vx) / 3;
        scratchBuf->centerY = (vert0Ptr->vy + vertB->vy + curVertPtr->vy) / 3;
        scratchBuf->centerZ = (vert0Ptr->vz + vertB->vz + curVertPtr->vz) / 3;
        scratchBuf->rel0X = vert0Ptr->vx - scratchBuf->centerX;
        scratchBuf->rel0Y = vert0Ptr->vy - scratchBuf->centerY;
        scratchBuf->rel0Z = vert0Ptr->vz - scratchBuf->centerZ;
        scratchBuf->rel1X = vertB->vx - scratchBuf->centerX;
        scratchBuf->rel1Y = vertB->vy - scratchBuf->centerY;
        scratchBuf->rel1Z = vertB->vz - scratchBuf->centerZ;
        scratchBuf->rel2X = curVertPtr->vx - scratchBuf->centerX;
        scratchBuf->rel2Y = curVertPtr->vy - scratchBuf->centerY;
        scratchBuf->rel2Z = curVertPtr->vz - scratchBuf->centerZ;
        transMatrix->translateX = scratchBuf->centerX + offsets->vx;
        transMatrix->translateY = scratchBuf->centerY + offsets->vy;
        transMatrix->translateZ = scratchBuf->centerZ + offsets->vz;
        offsets = (Vec3sPacked *)((char *)offsets + 8);
        MultiplyMatrix(rotMatrix, transMatrix, (void *)outMatrix);
        SetRotMatrix((void *)outMatrix);
        SetTransMatrix((void *)outMatrix);
        RefreshGlobalTransformState();
        StoreDeferredDrawArgs(scratchBuf, (char *)scratchBuf + 8, (char *)scratchBuf + 0x10);
        ApplyDeferredDrawArgs();
        vert0Ptr = (Vec3sPacked *)(meshOrigin + quadRec->offsetC);
        vertB = (Vec3sPacked *)(meshOrigin + quadRec->offsetD);
        curVertPtr = (Vec3sPacked *)(meshOrigin + quadRec[1].flags);
        Gfx_PsxStoreClearFlag(&bits);
        if ((bits & 0x60000) == 0) {
            drawState->headerWord = 0x7000000;
            Gfx_ReadTransformOrderingDepth2(&elemCount);
            drawState->colorWord = quadRec->colorWord;
            drawState->uvWord0 = quadRec->uvWord0;
            drawState->uvWord1 = quadRec->uvWord1;
            drawState->polyWord = polyWord;
            if ((request->flags & 0x80) != 0) {
                tone = quadRec->vertex3 & 0xFF;
                *(int *)((char *)drawState + 4) = tone << 0x10 | 0x24000000 | tone << 8 | tone;
            } else {
                tone = request->shade;
                *(int *)((char *)drawState + 4) = tone << 0x10 | 0x24000000 | tone << 8 | tone;
            }
            drawState->command |= (char)((request->flags & 8) != 0 ? 2 : 0);
            Gfx_DrawPsxPrimitive(drawState);
        }
        quadRec = (BattleFxPsxTexturedQuad *)((char *)quadRec + 0x10);
    }
    quadRec = (BattleFxPsxTexturedQuad *)((char *)quadRec + 4);
    cnt = quadRec->flags;
    quadRec = (BattleFxPsxTexturedQuad *)((char *)quadRec + 4);
    polyPointer = (BattlePsxDisplacedMeshPoly *)drawState;
    vert0Ptr = (Vec3sPacked *)(meshOrigin + quadRec->flags);
    vertB = (Vec3sPacked *)(meshOrigin + quadRec->vertex1);
    curVertPtr = (Vec3sPacked *)(meshOrigin + quadRec->vertex2);
    for (triIndex = 0; triIndex < cnt; triIndex++) {
        scratchBuf->centerX = (vert0Ptr->vx + vertB->vx + curVertPtr->vx) / 3;
        scratchBuf->centerY = (vert0Ptr->vy + vertB->vy + curVertPtr->vy) / 3;
        scratchBuf->centerZ = (vert0Ptr->vz + vertB->vz + curVertPtr->vz) / 3;
        scratchBuf->rel0X = vert0Ptr->vx - scratchBuf->centerX;
        scratchBuf->rel0Y = vert0Ptr->vy - scratchBuf->centerY;
        scratchBuf->rel0Z = vert0Ptr->vz - scratchBuf->centerZ;
        scratchBuf->rel1X = vertB->vx - scratchBuf->centerX;
        scratchBuf->rel1Y = vertB->vy - scratchBuf->centerY;
        scratchBuf->rel1Z = vertB->vz - scratchBuf->centerZ;
        scratchBuf->rel2X = curVertPtr->vx - scratchBuf->centerX;
        scratchBuf->rel2Y = curVertPtr->vy - scratchBuf->centerY;
        scratchBuf->rel2Z = curVertPtr->vz - scratchBuf->centerZ;
        transMatrix->translateX = scratchBuf->centerX + offsets->vx;
        transMatrix->translateY = scratchBuf->centerY + offsets->vy;
        transMatrix->translateZ = scratchBuf->centerZ + offsets->vz;
        offsets = (Vec3sPacked *)((char *)offsets + 8);
        MultiplyMatrix(rotMatrix, transMatrix, (void *)outMatrix);
        SetRotMatrix((void *)outMatrix);
        SetTransMatrix((void *)outMatrix);
        RefreshGlobalTransformState();
        StoreDeferredDrawArgs(scratchBuf, (char *)scratchBuf + 8, (char *)scratchBuf + 0x10);
        ApplyDeferredDrawArgs();
        vert0Ptr = (Vec3sPacked *)(meshOrigin + quadRec[1].flags);
        vertB = (Vec3sPacked *)(meshOrigin + quadRec[1].vertex1);
        curVertPtr = (Vec3sPacked *)(meshOrigin + quadRec[1].vertex2);
        Gfx_PsxStoreClearFlag(&bits);
        if ((bits & 0x60000) == 0) {
            polyPointer->headerWord = 0x6000000;
            Gfx_ReadTransformOrderingDepth2(&elemCount);
            Gfx_ShadePsxTriVertexColors((CVECTOR *)((char *)quadRec + 8), (CVECTOR *)((char *)quadRec + 0xC), (CVECTOR *)((char *)quadRec + 0x10), request->shade, (CVECTOR *)((int)polyPointer + 4), (CVECTOR *)((int)polyPointer + 0xC), (CVECTOR *)((int)polyPointer + 0x14));
            polyPointer->command = ((request->flags & 8) != 0 ? 2 : 0) + 0x30;
            Gfx_DrawPsxPrimitive(polyPointer);
        }
        quadRec++;
    }
    return (int)polyPointer;
}

// Steps the 176 particles: each position advances by its velocity, the Y velocity gains 20, and when Y
// becomes positive it is clamped to zero and the Y velocity is negated.
// FUNCTION: FF7 0x004b15b7
void __cdecl BattleFx_LimitHyperJumpStepBouncingParticles(void)
{
    short i;

    for (i = 0; i < 176; i++) {
        g_BattleLimitHyperJumpParticlePositions[i].x += g_BattleLimitHyperJumpParticleVelocities[i].x;
        g_BattleLimitHyperJumpParticlePositions[i].y += g_BattleLimitHyperJumpParticleVelocities[i].y;
        g_BattleLimitHyperJumpParticlePositions[i].z += g_BattleLimitHyperJumpParticleVelocities[i].z;
        g_BattleLimitHyperJumpParticleVelocities[i].y += 20;
        if (g_BattleLimitHyperJumpParticlePositions[i].y > 0) {
            g_BattleLimitHyperJumpParticlePositions[i].y = 0;
            g_BattleLimitHyperJumpParticleVelocities[i].y = -g_BattleLimitHyperJumpParticleVelocities[i].y;
        }
    }
}

// Draws model zero in black at the position of the caster's secondary bone, oriented along the bone's
// per-frame displacement and scaled by the composite request's scale. Bone tracking and drawing continue
// while paused; otherwise the frame advances and the task retires at 6.
// FUNCTION: FF7 0x004b16a8
void __cdecl BattleFx_LimitHyperJumpBoneOrientedModelTask(void)
{
#pragma pack(push, 1)
    /* Locals by stack slot: see FRAME UNION in lib/codegen.h. */
    union {
        unsigned char storage[108];
        struct { unsigned char pad_to_8[0x8]; PsxMatrix rotMatrix; };
        struct { unsigned char pad_to_28[0x28]; BattleFxLimitHyperJumpBoneState *taskSlot; };
        struct { unsigned char pad_to_2C[0x2C]; PsxMatrix composedMatrix; };
        struct { unsigned char pad_to_4C[0x4C]; PsxMatrix lookBasis; };
    } frame;
#pragma pack(pop)

    frame.taskSlot = (BattleFxLimitHyperJumpBoneState *)BATTLE_CURRENT_TASK_SLOT;
    (*(int *)&g_BattleLimitHyperJumpModelReqC) = Gfx_ModelTableGetRenderObject(0, g_BattleLimitHyperJumpResTable);
    Battle_GetBoneWorldPos(frame.taskSlot->boneIndex, g_BattleActorRecords[frame.taskSlot->boneIndex].secondaryBone, &frame.taskSlot->posX);
    Gte_BuildLookBasisFromDirection((short *)&g_BattleLimitHyperJumpBoneDeltaXY, frame.lookBasis.m[0]);
    RotMatrix((SVECTOR *)&g_BattleLimitHyperJumpCompositeModelDrawReq.rotMatrix, &frame.rotMatrix);
    ConcatMatrixPreservingTranslation(&frame.lookBasis, &frame.rotMatrix, &frame.rotMatrix);
    ScaleMatrix(&frame.rotMatrix, &g_BattleLimitHyperJumpCompositeModelDrawReq.scaleMatrix);
    frame.rotMatrix.t[0] = frame.taskSlot->posX;
    frame.rotMatrix.t[1] = frame.taskSlot->posY;
    frame.rotMatrix.t[2] = frame.taskSlot->posZ;
    MultiplyMatrix(&g_BattleCameraTransform, &frame.rotMatrix, &frame.composedMatrix);
    SetRotMatrix(&frame.composedMatrix);
    SetTransMatrix(&frame.composedMatrix);
    SetDrawColorRGB(0, 0, 0);
    g_BattleLimitHyperJumpDrawList = BattleFx_SubmitModelDraw((BattleFxModelDraw *)&g_BattleLimitHyperJumpModelReqC, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleLimitHyperJumpDrawList);
    if (g_BattleIsPaused != 0) {
        return;
    }
    (frame.taskSlot->frameIndex)++;
    if (frame.taskSlot->frameIndex == 6) {
        frame.taskSlot->ownerSlot = BATTLE_TASK_FREE;
    }
}
} /* extern "C" */
