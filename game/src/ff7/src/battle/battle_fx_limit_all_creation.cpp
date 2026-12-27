// src/ff7/src/battle/battle_fx_limit_all_creation.cpp
// Limit Break [55] (Yuffie Lv 4): All Creation (Japanese: 森羅万象, dev tag: "LIMIT3/SINRA" / Sinra)
// Original: unknown (no retail __FILE__ path names this TU)
// Contents: Dragon Dive (Sinra) limit break effect: it loads the resources, then drives a master
//   timeline with shrinking and scaling model tasks and a screen flash. It also sets the blend
//   polygon vertices for the effect.
/* C++ TU (retail .cpp); extern "C" keeps C symbol linkage. */
#include "ff7/types/battle.h"
#include "ff7/types/battle_limit.h"
#include "ff7/battle_tasks.h"
#include "lib/types/graphics.h"
#include "lib/codegen.h"
#include "ff7/api/battle.h"
#include "lib/api/graphics.h"
#include "ff7/api/menu.h"
#include "lib/types/polygon.h"
#include "ff7/camera_script.h"
#include <string.h>
#include "lib/api/sound.h"
extern "C" {

// clang-format off
// GLOBAL: FF7 0x008091b8
unsigned char g_BattleLimitAllCreationPolygonMesh[1952] EXE_DATA;
// GLOBAL: FF7 0x00809958
unsigned int g_BattleLimitAllCreationResourceDef[10] EXE_DATA = {0, (unsigned int)"SONIC.RSD", 0x00000000, 0x00000000, 0x00000000, 0, (unsigned int)"EXPLO_1.RSD", 0x00000000, 0x00000000, 0x00000000};
// GLOBAL: FF7 0x00809980
unsigned char g_BattleLimitAllCreationRotAngles1[6] EXE_DATA;
// clang-format off
// clang-format on
// GLOBAL: FF7 0x00809988
BattleLimitAllCreationModelReq2 g_BattleLimitAllCreationModelReq1 EXE_DATA;
// GLOBAL: FF7 0x00809998
struct BattleLimitAllCreationRotAngles2 g_BattleLimitAllCreationRotAngles2 EXE_DATA;
// GLOBAL: FF7 0x008099a0
struct BattleLimitAllCreationModelReq2 g_BattleLimitAllCreationModelReq2 EXE_DATA;
// GLOBAL: FF7 0x008099b0
short g_BattleLimitAllCreationScale1[2] = {240, 0};
// GLOBAL: FF7 0x008099b4
short g_BattleLimitAllCreationScale2 = 240;
// GLOBAL: FF7 0x00af0438
int g_BattleLimitAllCreationBlendStep = 0;
unsigned char g_bssPad_00af043c[4] = {0};
// GLOBAL: FF7 0x00af0440
short g_BattleLimitAllCreationState40 = 0;
// GLOBAL: FF7 0x00af0444
short g_BattleLimitAllCreationState44 = 0;
// GLOBAL: FF7 0x00af0448
int g_BattleLimitAllCreationDrawListHandle = 0;
// GLOBAL: FF7 0x00af044c
short g_BattleLimitAllCreationTargets = 0;
// GLOBAL: FF7 0x00af0450
struct GfxTableCursor *g_BattleLimitAllCreationLoadedRes = 0;
// GLOBAL: FF7 0x00af0454
int g_BattleLimitAllCreationActorPos = 0;
// GLOBAL: FF7 0x00af0458
int g_BattleLimitAllCreationPos58 = 0;
// GLOBAL: FF7 0x00af045c
int g_BattleLimitAllCreationPos5C = 0;
// GLOBAL: FF7 0x00af0460
int g_BattleLimitAllCreationPos60 = 0;
unsigned char g_bssPad_00af0464[4] = {0};
// clang-format on

#pragma intrinsic(memset)



#pragma intrinsic(memcpy)
#pragma function(memcpy)

/*
 * Loads Dragon Dive / Sinra limit break effect resources (LIMIT3/SINRA).
 */
// FUNCTION: FF7 0x004b2f40
void __cdecl BattleFx_LimitLoadResAllCreation(void)
{
    GfxModelTableBank *ownerHandle;
    GfxResourceRequest recordBuf;
    int kind;
    char pathText[200];
    GfxResourceRequest *pRequest;
    int stepResourceDef;

    if (g_pBattle3dScene != 0 && g_BattleLimitAllCreationLoadedRes == 0) {
        kind = 2;
        stepResourceDef = (int)&g_BattleLimitAllCreationResourceDef;
        ownerHandle = (GfxModelTableBank *)(g_pBattle3dScene->modelTableBank);
        pRequest = &recordBuf;
        Gfx_InitResourceRequest(pRequest);
        pRequest->groupTag = 0;
        // STRING: FF7 0x008099d0
        pRequest->resourcePath = BattleFx_BuildResourcePath("LIMIT3/SINRA", pathText);
        Gfx_LoadModelTableIfAbsent(kind, stepResourceDef, pRequest, &g_BattleLimitAllCreationLoadedRes, ownerHandle);
    }
}

/*
 * Sets blend polygon vertices for Sinra effect.
 */
// FUNCTION: FF7 0x004b2fd0
void __cdecl BattleFx_LimitAllCreationBlendPolygonSetVertices(int index, int unusedArg, BattleFxHellBomberEndVertex *dst)
{
    Vec3sPacked *vert;
    int x0;
    float frac;
    Vec3sPacked *targetPointer;
    int offsetX;
    int originZ;
    int offsetY;
    int y0;
    int distZ;

    frac = g_BattleLimitAllCreationBlendStep / 4.0f;
    vert = (Vec3sPacked *)(index * 8 + (char *)&g_BattleLimitAllCreationPolygonMesh);
    targetPointer = (Vec3sPacked *)(index * 8 + (int)((char *)&g_BattleLimitAllCreationPolygonMesh + 0x3d0));
    x0 = vert->vx;
    dst->posX = x0 + (offsetX = targetPointer->vx - vert->vx) * frac;
    y0 = vert->vy;
    dst->posY = y0 + (offsetY = targetPointer->vy - vert->vy) * frac;
    originZ = vert->vz;
    dst->posZ = originZ + (distZ = targetPointer->vz - vert->vz) * frac;
}

/*
 * Entry point for Dragon Dive / Sinra limit break effect.
 */
// FUNCTION: FF7 0x004b3089
int __cdecl BattleFx_LimitEnterAllCreation(int targetMask, int actorIdx)
{
    int val;

    BattleFx_LimitLoadResAllCreation();
    val = Gfx_ModelTableGetRenderObject(1, g_BattleLimitAllCreationLoadedRes);
    if (val != 0) {
        g_BattleLimitAllCreationBlendStep = 0;
        Gfx_ForEachPolygonSetPart((DxGroupPartCallback)BattleFx_LimitAllCreationBlendPolygonSetVertices, *(int *)((char *)val + 4));
    }
    BattleFx_LimitBeginAllCreation(targetMask, actorIdx);
    return 0;
}

/*
 * Begins Dragon Dive / Sinra effect sequence.
 */
// FUNCTION: FF7 0x004b30df
void __cdecl BattleFx_LimitBeginAllCreation(int targetMask, int actorIdx)
{
    BattleFxAllCreationRecord *slot;

    g_BattleLimitAllCreationTargets = targetMask;
    Battle_GetActorMaskCentroid(targetMask, &g_BattleLimitAllCreationState40);
    slot = (BattleFxAllCreationRecord *)BATTLE_NEW_TASK_SLOT(BattleFx_LimitAllCreationTimelineTask);
    slot->battlerIndex = actorIdx;
    g_BattleScriptEffectFlag = 1;
}

/*
 * Master timeline task for Dragon Dive / Sinra effect.
 */
// FUNCTION: FF7 0x004b3130
void __cdecl BattleFx_LimitAllCreationTimelineTask(void)
{
    int p;
    int q;
    BattleFxAllCreationRecord *taskPtr;
    int s;
    short newActor;
    BattleFxAllCreationOrbitSlot *orbitPtr;
    int v;
    int w;
    int x;
    int y;
    int z;
    int a;
    int b;
    int c;
    int d;
    int e;
    int f;
    int g;
    int h;
    int j;
    int k;
    int m;

    taskPtr = (BattleFxAllCreationRecord *)BATTLE_CURRENT_TASK_SLOT;
    if (g_BattleIsPaused != 0) {
        return;
    }
    if (taskPtr->step == 40) {
        Battle_GetBoneWorldPos(taskPtr->battlerIndex, g_BattleActorRecords[taskPtr->battlerIndex].targetBone, &taskPtr->posX);
        taskPtr->baseY -= 0xC8;
        taskPtr->angle = ArcTangentFixed(g_BattleLimitAllCreationState40 - taskPtr->posX, g_BattleLimitAllCreationState44 - taskPtr->posY);
        orbitPtr = (BattleFxAllCreationOrbitSlot *)BATTLE_NEW_TASK_SLOT(BattleFx_LimitAllCreationScalingModelTask);
        orbitPtr->angle = taskPtr->angle;
        orbitPtr->velX = SinFixed(taskPtr->angle) * 0x78 >> 12;
        orbitPtr->velZ = CosFixed(taskPtr->angle) * 0x78 >> 12;
        orbitPtr->posX = taskPtr->posX;
        orbitPtr->posY = taskPtr->baseY;
        orbitPtr->posZ = taskPtr->posY;
        orbitPtr->posX += (short)(orbitPtr->velX * 3);
        orbitPtr->posZ += (short)(orbitPtr->velZ * 3);
        g_BattleFxTimelineState.channel2 = 0x18;
        g_BattleFxTimelineState.channel1 = g_BattleFxTimelineState.channel2;
        g_BattleFxTimelineState.red = g_BattleFxTimelineState.channel1;
        Battle_StartFixedPointRamp(0x1000, 40);
        Battle_PlaySfxPannedToActor(0x136, (short)taskPtr->battlerIndex, 0);
    }
    if (taskPtr->step >= 40 && taskPtr->step < 70 && taskPtr->step % 10 == 0) {
        orbitPtr = (BattleFxAllCreationOrbitSlot *)BATTLE_NEW_TASK_SLOT(BattleFx_LimitAllCreationShrinkingModelTask);
        orbitPtr->posX = taskPtr->posX;
        orbitPtr->posY = 0;
        orbitPtr->posZ = taskPtr->posY;
    }
    if (taskPtr->step == 85) {
        Battle_AllocateResourceSlot(BattleFx_LimitAllCreationScreenFlashTask);
        Battle_PlaySfxPannedToActor(0x176, (short)taskPtr->battlerIndex, 0);
    }
    if (taskPtr->step == 155) {
        for (newActor = 0; newActor < 10; newActor++) {
            if ((g_BattleLimitAllCreationTargets & 1 << newActor) != 0) {
                Battle_PostActorHitOrHurtMessage(newActor);
            }
        }
    }
    (taskPtr->step)++;
    if (taskPtr->step == 185) {
        Battle_StartFixedPointRamp(0, 10);
        g_BattleScriptEffectFlag = 0;
        taskPtr->ownerSlot = BATTLE_TASK_FREE;
    }
}

/*
 * Shrinking 3D model task for Sinra effect.
 */
// FUNCTION: FF7 0x004b3410
void __cdecl BattleFx_LimitAllCreationShrinkingModelTask(void)
{
#pragma pack(push, 1)
    /* Locals by stack slot: see FRAME UNION in lib/codegen.h. */
    union {
        unsigned char storage[84];
        PsxMatrix rotMatrix;
        struct { unsigned char pad_to_20[0x20]; BattleFxLimitCosmoMemoryGrowState *shrinkRecord; };
        struct { unsigned char pad_to_24[0x24]; PsxMatrix combinedMatrix; };
        struct { unsigned char pad_to_44[0x44]; VECTOR scaleX; };
    } frame;
#pragma pack(pop)

    frame.shrinkRecord = (BattleFxLimitCosmoMemoryGrowState *)BATTLE_CURRENT_TASK_SLOT;
    g_BattleLimitAllCreationModelReq1.polySet = Gfx_ModelTableGetRenderObject(0, g_BattleLimitAllCreationLoadedRes);
    RotMatrixXYZ((int *)&g_BattleLimitAllCreationRotAngles1, &frame.rotMatrix);
    frame.scaleX.vz = 0x6000 - frame.shrinkRecord->frameIndex * 0x4B0;
    frame.scaleX.vy = frame.scaleX.vz;
    frame.scaleX.vx = frame.scaleX.vy;
    ScaleMatrix(&frame.rotMatrix, &frame.scaleX);
    frame.rotMatrix.t[0] = frame.shrinkRecord->posX;
    frame.rotMatrix.t[1] = frame.shrinkRecord->posY;
    frame.rotMatrix.t[2] = frame.shrinkRecord->posZ;
    MultiplyMatrix(&g_BattleCameraTransform, &frame.rotMatrix, &frame.combinedMatrix);
    SetRotMatrix(&frame.combinedMatrix);
    SetTransMatrix(&frame.combinedMatrix);
    SetDrawColorRGB(0, 0, 0);
    g_BattleLimitAllCreationModelReq1.actorPos = 4096 - frame.shrinkRecord->frameIndex * 200;
    g_BattleLimitAllCreationDrawListHandle = BattleFx_SubmitModelDraw((BattleFxModelDraw *)&g_BattleLimitAllCreationModelReq1, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleLimitAllCreationDrawListHandle);
    if (g_BattleIsPaused != 0) {
        return;
    }
    (frame.shrinkRecord->frameIndex)++;
    if (frame.shrinkRecord->frameIndex == 20) {
        frame.shrinkRecord->ownerSlot = BATTLE_TASK_FREE;
    }
}

/*
 * Scaling 3D model task for Sinra effect.
 */
// FUNCTION: FF7 0x004b3552
void __cdecl BattleFx_LimitAllCreationScalingModelTask(void)
{
#pragma pack(push, 1)
    /* Locals by stack slot: see FRAME UNION in lib/codegen.h. */
    union {
        unsigned char storage[116];
        struct { unsigned char pad_to_8[0x8]; PsxMatrix rotMatrix; };
        struct { unsigned char pad_to_30[0x30]; short blendIndex; };
        struct { unsigned char pad_to_34[0x34]; BattleLimitAllCreationScaling *scalingRecord; };
        struct { unsigned char pad_to_38[0x38]; PsxMatrix combinedMatrix; };
    } frame;
#pragma pack(pop)

    frame.scalingRecord = (BattleLimitAllCreationScaling *)BATTLE_CURRENT_TASK_SLOT;
    (g_BattleLimitAllCreationModelReq2.polySet) = Gfx_ModelTableGetRenderObject(1, g_BattleLimitAllCreationLoadedRes);
    g_BattleLimitAllCreationRotAngles2.angle2 = frame.scalingRecord->frame << 6;
    RotMatrixXYZ((short *)&g_BattleLimitAllCreationRotAngles2, &frame.rotMatrix);
    RotateMatrixY(frame.scalingRecord->angleY, &frame.rotMatrix);
    ScaleMatrix(&frame.rotMatrix, &g_BattleLimitAllCreationPos58);
    frame.rotMatrix.t[0] = frame.scalingRecord->posX;
    frame.rotMatrix.t[1] = frame.scalingRecord->posY;
    frame.rotMatrix.t[2] = frame.scalingRecord->posZ;
    MultiplyMatrix(&g_BattleCameraTransform, &frame.rotMatrix, &frame.combinedMatrix);
    SetRotMatrix(&frame.combinedMatrix);
    SetTransMatrix(&frame.combinedMatrix);
    SetDrawColorRGB(0, 0, 0);
    g_BattleLimitAllCreationModelReq2.actorPos = g_BattleLimitAllCreationActorPos;
    g_BattleLimitAllCreationDrawListHandle = BattleFx_SubmitModelDraw((BattleFxModelDraw *)&g_BattleLimitAllCreationModelReq2, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleLimitAllCreationDrawListHandle);
    if (g_BattleIsPaused != 0) {
        return;
    }
    if (frame.scalingRecord->frame < 40) {
        g_BattleLimitAllCreationPos60 = SinFixed(frame.scalingRecord->frame * 25) * 0xE10 >> 12;
        g_BattleLimitAllCreationPos5C = g_BattleLimitAllCreationPos60;
        g_BattleLimitAllCreationPos58 = g_BattleLimitAllCreationPos5C;
    }
    if (frame.scalingRecord->frame >= 45 && frame.scalingRecord->frame < 70) {
        frame.blendIndex = frame.scalingRecord->frame - 0x2D;
        if (frame.blendIndex < 4) {
            g_BattleLimitAllCreationBlendStep = frame.blendIndex + 1;
            if ((g_BattleLimitAllCreationModelReq2.polySet) != 0) {
                Gfx_ForEachPolygonSetPart((DxGroupPartCallback)BattleFx_LimitAllCreationBlendPolygonSetVertices, *(int *)((char *)(g_BattleLimitAllCreationModelReq2.polySet) + 4));
            }
        } else {
            g_BattleLimitAllCreationPos5C += 0x320;
        }
    }
    if (frame.scalingRecord->frame >= 70) {
        g_BattleLimitAllCreationPos60 -= 180;
        g_BattleLimitAllCreationPos58 = g_BattleLimitAllCreationPos60;
    }
    if (frame.scalingRecord->frame == 80) {
        g_BattleLimitAllCreationModelReq2.flags |= 8;
    }
    if (REG_ALLOC_HINT) {
    }
    if (REG_ALLOC_HINT) {
    }
    (frame.scalingRecord->frame)++;
    if (frame.scalingRecord->frame == 90) {
        frame.scalingRecord->ownerSlot = BATTLE_TASK_FREE;
    }
}

/*
 * Screen flash task for Sinra effect.
 */
// FUNCTION: FF7 0x004b377d
void __cdecl BattleFx_LimitAllCreationScreenFlashTask(void)
{
    BattleTaskSlot *taskPtr;
    short brightness;

    taskPtr = BATTLE_CURRENT_TASK_SLOT;
    brightness = g_BattleLimitAllCreationScale1[0] + g_BattleLimitAllCreationScale2;
    if (brightness > 240) {
        brightness = 0xF0;
    }
    g_BattleOverlayDrawListHead = BattleFx_FlashScreenWhite((char)brightness, *(char *)&g_BattleLimitAllCreationScale2, *(char *)&g_BattleLimitAllCreationScale2);
    if (g_BattleIsPaused != 0) {
        return;
    }
    if (taskPtr->frameCounter < 30) {
        g_BattleLimitAllCreationScale2 -= 8;
    }
    if (taskPtr->frameCounter >= 30 && taskPtr->frameCounter < 40) {
        g_BattleLimitAllCreationScale2 += 0x18;
    }
    if (taskPtr->frameCounter >= 55) {
        g_BattleLimitAllCreationScale2 -= 8;
    }
    if (g_BattleLimitAllCreationScale1[0] > 0) {
        g_BattleLimitAllCreationScale1[0] -= 6;
    }
    (taskPtr->frameCounter)++;
    if (taskPtr->frameCounter == 86) {
        taskPtr->ownerSlot = BATTLE_TASK_FREE;
    }
}
} /* extern "C" */
