// src/ff7/src/battle/battle_fx_magic_bio3_multi.cpp
/* Magic Effect [41 multi-target]: Bio3 Multi-Target (Japanese: バイオガ Bioga, dev tag: "MAGIC/BIO4" / Bio4) */
// Original: unknown (no retail __FILE__ path names this TU)
// Contents: Battle visual effect for the Bio4 magic: a pulsing growing model, rising fading
//   sprites, and six-frame sprite bursts emitted around each target.

/* C++ TU (retail .cpp); extern "C" keeps C symbol linkage. */
#include "lib/enums/sound.h"
#include "ff7/battle_tasks.h"
#include "ff7/types/battle.h"
#include "ff7/types/battle_magic.h"
#include "ff7/api/battle.h"
#include "lib/api/graphics.h"
#include "ff7/api/menu.h"
#include "lib/types/graphics.h"
#include <stdlib.h>
#include "ff7/camera_script.h"
#include <string.h>
#include "lib/codegen.h"
extern "C" {

// clang-format off
struct BattleFxModelDraw;
// clang-format on

#pragma intrinsic(abs)

#pragma intrinsic(memset)
#pragma intrinsic(memcpy)

// clang-format off
// clang-format on


// clang-format off
unsigned char g_rawData_008c9978[4] = {0x00, 0x00, 0xfb, 0xfb};
unsigned char g_rawData_008c997c[4] = {0xd8, 0xfd, 0x00, 0x00};
// GLOBAL: FF7 0x008c9980
unsigned char g_BattleFxMagicBio3MultiDataPool[89512] EXE_DATA;
// GLOBAL: FF7 0x008df728
int g_BattleMagicBio3Multi_ResourceDef = 0x008C9978;
int g_BattleMagicBio3Multi_ResourceDefHeadPtr[1] = {
    (int)((char *)&g_BattleFxMagicBio3MultiDataPool + 0x1748)
};
int g_BattleMagicBio3Multi_ResourceDefDataTail[14] = {
    (int)((char *)&g_BattleFxMagicBio3MultiDataPool + 0x2e98), (int)((char *)&g_BattleFxMagicBio3MultiDataPool + 0x45e8), (int)((char *)&g_BattleFxMagicBio3MultiDataPool + 0x5d38), (int)((char *)&g_BattleFxMagicBio3MultiDataPool + 0x7488), (int)((char *)&g_BattleFxMagicBio3MultiDataPool + 0x8bd8), (int)((char *)&g_BattleFxMagicBio3MultiDataPool + 0xa328),
    (int)((char *)&g_BattleFxMagicBio3MultiDataPool + 0xba78), (int)((char *)&g_BattleFxMagicBio3MultiDataPool + 0xd1c8), (int)((char *)&g_BattleFxMagicBio3MultiDataPool + 0xe918), (int)((char *)&g_BattleFxMagicBio3MultiDataPool + 0x10068), (int)((char *)&g_BattleFxMagicBio3MultiDataPool + 0x117b8), (int)((char *)&g_BattleFxMagicBio3MultiDataPool + 0x12f08),
    (int)((char *)&g_BattleFxMagicBio3MultiDataPool + 0x14658), 0x0
};
// GLOBAL: FF7 0x008df768
int g_BattleMagicBio3Multi_ResourceRequests = 0x006400B1;
int g_BattleMagicBio3Multi_ResourceRequestsHeadPtr[1] = {
    (int)((char *)&g_BattleFxMagicBio3MultiResourceNames + 0x0)
};
// GLOBAL: FF7 0x008df770
int g_BattleMagicBio3Multi_ResourceRequestsDataTail[14] EXE_DATA = {
    0x0, 0x0, 0x0, 0, (int)((char *)&g_BattleFxMagicBio3MultiResourceNames + 0x8), (int)((char *)&g_BattleFxMagicBio3MultiResourceNames + 0x14),
    0x0, 0x0, 0, (int)((char *)&g_BattleFxMagicBio3MultiResourceNames + 0x20), (int)((char *)&g_BattleFxMagicBio3MultiResourceNames + 0x2c), 0x0,
    0x0, 0x0
};
// GLOBAL: FF7 0x008df7a8
struct BattleMagicBio3Multi_ModelData1 g_BattleMagicBio3Multi_ModelData1 EXE_DATA;
unsigned char g_rawData_008df7b4[4] = {0x20, 0x00, 0x00, 0x00};
// GLOBAL: FF7 0x008df7b8
short g_BattleMagicBio3Multi_InitialAngles[4] EXE_DATA;
// GLOBAL: FF7 0x008df7c0
// PORT(arm): retail placed this 8 bytes before the next global (matrix overlay); GCC packs 4. Keep 8-byte spacing.
short __attribute__((aligned(8))) g_BattleMagicBio3Multi_InitialScale = 8192;
// GLOBAL: FF7 0x008df7c8
// PORT(arm): retail placed this 8 bytes before the next global (matrix overlay); GCC packs 4. Keep 8-byte spacing.
struct BattleMagicBio3Multi_SpriteDrawReq1 __attribute__((aligned(8))) g_BattleMagicBio3Multi_SpriteDrawReq1 EXE_DATA;
// GLOBAL: FF7 0x008df7e0
struct BattleMagicBio3Multi_SpriteDrawReq2 g_BattleMagicBio3Multi_SpriteDrawReq2 EXE_DATA;
unsigned char g_BattleFxMagicBio3MultiResourceNames[60] =
    "01.RSD\0\0"
    "BIOGA2.TIM\0\0"
    "BIO_A.SPT\0\0\0"
    "BIOGA2.TIM\0\0"
    "BUBBLE_C.SPT";
// GLOBAL: FF7 0x00bd5ae8
struct Vec3sPacked *g_BattleMagicBio3Multi_TargetMask = 0;
// GLOBAL: FF7 0x00bd5aec
int g_BattleMagicBio3Multi_LoadedRes = 0;
// GLOBAL: FF7 0x00bd5af0
int g_BattleMagicBio3Multi_EffectState = 0;
unsigned char g_bssPad_00bd5af4[4] = {0};
// GLOBAL: FF7 0x00bd5af8
struct Int64Pair g_BattleMagicBio3Multi_TargetCentroid = {0};
// GLOBAL: FF7 0x00bd5b00
struct GfxTableCursor *g_pBattleMagicBio3MultiTableCursor = 0;
// clang-format on

/*
 * Loads resources for the Bio4 magic effect when not already loaded.
 */
// FUNCTION: FF7 0x005a2570
void __cdecl BattleFx_MagicLoadResBio3Multi(void)
{
    char pathBuf[200];
    GfxResourceRequest requestStorage;
    int kind;
    GfxModelTableBank *gfxCtx;
    GfxResourceRequest *requestPtr;
    int def;

    if (g_pBattle3dScene != 0 && g_pBattleMagicBio3MultiTableCursor == 0) {
        kind = 3;
        def = (int)&g_BattleMagicBio3Multi_ResourceRequests;
        gfxCtx = (GfxModelTableBank *)(g_pBattle3dScene->modelTableBank);
        requestPtr = &requestStorage;
        Gfx_InitResourceRequest(requestPtr);
        requestPtr->groupTag = 0;
        // STRING: FF7 0x008df834
        requestPtr->resourcePath = (char *)BattleFx_BuildResourcePath("MAGIC/BIO4", pathBuf);
        Gfx_LoadModelTableIfAbsent(kind, def, requestPtr, &g_pBattleMagicBio3MultiTableCursor, gfxCtx);
    }
}

/*
 * Reads and converts a vertex float from a polygon set for Bio4.
 */
// FUNCTION: FF7 0x005a2600
void __cdecl BattleFx_MagicBio3MultiReadPolygonSetVertexFloat(int index, int userData, BattleFxHellBomberEndVertex *outVec)
{
    int yVal;
    int coordinateX;
    Vec3sPacked *vertexPointer;
    int zVal;

    vertexPointer = (Vec3sPacked *)(((int)g_BattleMagicBio3Multi_TargetMask) + index * 8);
    coordinateX = vertexPointer->vx;
    outVec->posX = coordinateX;
    yVal = vertexPointer->vy;
    outVec->posY = yVal;
    zVal = vertexPointer->vz;
    outVec->posZ = zVal;
}

/*
 * Entry point for Bio4 magic effect initializing execution.
 */
// FUNCTION: FF7 0x005a2650
void __cdecl BattleFx_MagicEnterBio3Multi(int targetMask, int actorIdx)
{
    int entry;

    BattleFx_MagicLoadResBio3Multi();
    entry = Gfx_ModelTableGetRenderObject(0, g_pBattleMagicBio3MultiTableCursor);
    g_BattleMagicBio3Multi_TargetMask = (Vec3sPacked *)g_BattleMagicBio3Multi_ResourceDef;
    Gfx_ForEachPolygonSetPart((DxGroupPartCallback)BattleFx_MagicBio3MultiReadPolygonSetVertexFloat, *(int *)((char *)entry + 4));
    BattleFx_MagicBeginBio3Multi(targetMask, actorIdx);
}

/*
 * Initializes target selection and allocates Bio4 timeline task.
 */
// FUNCTION: FF7 0x005a26a0
void __cdecl BattleFx_MagicBeginBio3Multi(int actorMask, int actorIdx)
{
    int padSlot[2]; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */

    Battle_GetActorMaskCentroid(g_BattleMagicBio3Multi_EffectState = actorMask, (short *)&g_BattleMagicBio3Multi_TargetCentroid);
    Battle_AllocateResourceSlot(BattleFx_MagicBio3MultiTimelineTask);
}

/*
 * Timeline task managing model and sprite spawning for Bio4.
 */
// FUNCTION: FF7 0x005a26d3
void __cdecl BattleFx_MagicBio3MultiTimelineTask(void)
{
    int unused; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    BattleTaskSlot *taskSlot;
    int t;
    BattleBio3MultiParticle *particle;
    int i;

    taskSlot = BATTLE_CURRENT_TASK_SLOT;
    if (g_BattleIsPaused != 0) {
        return;
    }
    if (taskSlot->frameCounter == 0) {
        Battle_StartFixedPointRamp(0x800, 5);
        g_BattleFxTimelineState.red = 0;
        g_BattleFxTimelineState.channel1 = 0x50;
        g_BattleFxTimelineState.channel2 = 0;
    }
    t = taskSlot->frameCounter - 5;
    if (t == 0) {
        Battle_DispatchSfxOpcodeDirect(SOUND_SFX_PLAY_1, Battle_ComputePanForEntity(g_BattleMagicBio3Multi_EffectState), 0x52);
    }
    if (t == 0) {
        particle = (BattleBio3MultiParticle *)BATTLE_NEW_TASK_SLOT(BattleFx_MagicBio3MultiPulsingGrowingModelTask);
        *(Int64Pair *)((char *)particle + 8) = *(Int64Pair *)&g_BattleMagicBio3Multi_TargetCentroid;
    }
    if (t >= 0 && t < 15 && t % 2 == 0) {
        particle = (BattleBio3MultiParticle *)BATTLE_NEW_TASK_SLOT(BattleFx_MagicBio3MultiRisingFadeSpriteTask);
        particle->posX = *(short *)&g_BattleMagicBio3Multi_TargetCentroid + rand() % 4000 + -2000;
        particle->height = 0;
        particle->posY = ((short *)&g_BattleMagicBio3Multi_TargetCentroid)[2] + rand() % 4000 + -2000;
        particle->size = rand() % 6912 + 5376;
        particle->riseSpeed = rand() % 50 + 50;
    }
    if (t == 0) {
        for (i = 0; i < 10; i++) {
            if ((g_BattleMagicBio3Multi_EffectState & 1 << i) != 0) {
                particle = (BattleBio3MultiParticle *)BATTLE_NEW_TASK_SLOT(BattleFx_MagicBio3MultiSixFrameSpriteEmitterTask);
                particle->actorIndex = i;
            }
        }
    }
    if (t == 0x14) {
        for (i = 0; i < 10; i++) {
            if ((g_BattleMagicBio3Multi_EffectState & 1 << i) != 0) {
                Battle_PostActorHitOrHurtMessage(i);
            }
        }
    }
    if (t == 0x1E) {
        Battle_StartFixedPointRamp(0, 5);
        taskSlot->ownerSlot = BATTLE_TASK_FREE;
    }
    taskSlot->frameCounter++;
}

/*
 * Renders and animates the pulsing growing model effect for Bio4.
 */
// FUNCTION: FF7 0x005a2923
void __cdecl BattleFx_MagicBio3MultiPulsingGrowingModelTask(void)
{
    int padSlot[2]; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    int localFrame;
    int stackWords; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    BattleFxBio3MultiPulseSlot *task;
    int block;

    task = (BattleFxBio3MultiPulseSlot *)BATTLE_CURRENT_TASK_SLOT;
    block = Gfx_GetPsxScratchpadPtr(0);
    g_BattleMagicBio3Multi_ModelData1.scale = ((SinFixed((task->frame % 5 << 12) / 5) + 0x1000) * 0x9F >> 13) + 0x60;
    g_BattleMagicBio3Multi_InitialAngles[0] = task->frame * 0x2500 / 30 + 0xB00;
    g_BattleMagicBio3Multi_InitialScale = task->frame * 0x1A00 / 30 + 0xB00;
    g_BattleMagicBio3Multi_SpriteDrawReq1.scaleZ = task->frame * 0x2500 / 30 + 0xB00;
    localFrame = task->frame;
    if (localFrame < 20) { /* empty first arm: lib/codegen.h */
    } else {
        localFrame -= 20;
        if (localFrame < 10) {
            g_BattleMagicBio3Multi_ModelData1.scale = g_BattleMagicBio3Multi_ModelData1.scale * (0xA - localFrame) / 10;
        } else {
            task->ownerSlot = BATTLE_TASK_FREE;
            return;
        }
    }
    g_BattleMagicBio3Multi_ModelData1.modelGroup = Gfx_ModelTableGetRenderObject(0, g_pBattleMagicBio3MultiTableCursor);
    g_BattleMagicBio3Multi_TargetMask = (Vec3sPacked *)g_BattleMagicBio3Multi_ResourceDefs[task->frame % 15];
    Gfx_ForEachPolygonSetPart((DxGroupPartCallback)BattleFx_MagicBio3MultiReadPolygonSetVertexFloat, *(int *)((char *)g_BattleMagicBio3Multi_ModelData1.modelGroup + 4));
    g_BattleMagicBio3Multi_SpriteDrawReq1.value1 = task->drawReqValue1;
    g_BattleMagicBio3Multi_SpriteDrawReq1.value2 = task->drawReqValue2;
    MultiplyMatrix(&g_BattleCameraTransform, g_BattleMagicBio3Multi_InitialAngles, (void *)block);
    SetRotMatrix((void *)block);
    SetTransMatrix((void *)block);
    g_BattleMagicBio3Multi_LoadedRes = BattleFx_SubmitModelDraw((BattleFxModelDraw *)&g_BattleMagicBio3Multi_ModelData1.modelGroup, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleMagicBio3Multi_LoadedRes);
    if (g_BattleIsPaused == 0) {
        task->frame++;
    }
}

/*
 * Renders and animates a rising fading sprite for Bio4.
 */
// FUNCTION: FF7 0x005a2b08
void __cdecl BattleFx_MagicBio3MultiRisingFadeSpriteTask(void)
{
    int localFrame;
    BattleFxBioRisingFadeSprite *task;

    task = (BattleFxBioRisingFadeSprite *)BATTLE_CURRENT_TASK_SLOT;
    g_BattleMagicBio3Multi_SpriteDrawReq1.table = Gfx_ModelTableGetLoadedRecord(1, g_pBattleMagicBio3MultiTableCursor);
    g_BattleMagicBio3Multi_SpriteDrawReq1.tableAlt = Gfx_ModelTableGetSpriteObject(1, g_pBattleMagicBio3MultiTableCursor);
    localFrame = task->frame;
    if (localFrame < 10) {
        *(int *)&g_BattleMagicBio3Multi_SpriteDrawReq2 = 0x2C808080;
    } else {
        localFrame -= 10;
        if (localFrame < 15) {
            g_BattleMagicBio3Multi_SpriteDrawReq2.code = 0x2E;
            g_BattleMagicBio3Multi_SpriteDrawReq2.colorB = localFrame * -0x80 / 15 + 0x80;
            g_BattleMagicBio3Multi_SpriteDrawReq2.colorG = g_BattleMagicBio3Multi_SpriteDrawReq2.colorB;
            ((unsigned char *)&g_BattleMagicBio3Multi_SpriteDrawReq2)[0] = g_BattleMagicBio3Multi_SpriteDrawReq2.colorG;
        } else {
            task->ownerSlot = BATTLE_TASK_FREE;
            return;
        }
    }
    g_BattleMagicBio3Multi_SpriteDrawReq2.frame = task->frame % 7;
    BattleFx_InstallBillboardMatrix((void *)((int)task + 8), (short)task->size, 0);
    g_BattleMagicBio3Multi_LoadedRes = BattleFx_SubmitSpriteDraw(&g_BattleMagicBio3Multi_SpriteDrawReq1.table, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleMagicBio3Multi_LoadedRes);
    if (g_BattleIsPaused == 0) {
        task->frame++;
        task->posY -= task->riseSpeed;
    }
}

/*
 * Emits six-frame sprite bursts around target entities for Bio4.
 */
// FUNCTION: FF7 0x005a2c45
void __cdecl BattleFx_MagicBio3MultiSixFrameSpriteEmitterTask(void)
{
    int frame;
    BattleMagicBio3MultiEmitterRecord *task;
    BattleFxBio3MultiSpriteRecord *pSprite;

    task = (BattleMagicBio3MultiEmitterRecord *)BATTLE_CURRENT_TASK_SLOT;
    if (g_BattleIsPaused != 0) {
        return;
    }
    frame = task->frame;
    if (frame < 25) {
        if (frame % 2 == 0) {
            pSprite = (BattleFxBio3MultiSpriteRecord *)BATTLE_NEW_TASK_SLOT(BattleFx_MagicBio3MultiSixFrameSpriteTask);
            Battle_GetBoneWorldPos(task->actorIndex, g_BattleActorRecords[task->actorIndex].targetBone, (short *)((int)pSprite + 8));
            pSprite->posX += (short)(rand() % 1000 - 500);
            pSprite->posY += (short)(rand() % 1000 - 500);
            pSprite->posZ += (short)(rand() % 1000 - 500);
            pSprite->scale = rand() % 0x1000 + 0x1000;
        }
    } else {
        task->ownerSlot = BATTLE_TASK_FREE;
        return;
    }
    task->frame++;
}

/*
 * Renders and steps an animated six-frame sprite for Bio4.
 */
// FUNCTION: FF7 0x005a2d8e
void __cdecl BattleFx_MagicBio3MultiSixFrameSpriteTask(void)
{
    BattleFxStardustRayBillboardSprite *task;

    task = (BattleFxStardustRayBillboardSprite *)BATTLE_CURRENT_TASK_SLOT;
    g_BattleMagicBio3Multi_SpriteDrawReq2.table = Gfx_ModelTableGetLoadedRecord(2, g_pBattleMagicBio3MultiTableCursor);
    g_BattleMagicBio3Multi_SpriteDrawReq2.tableAlt = Gfx_ModelTableGetSpriteObject(2, g_pBattleMagicBio3MultiTableCursor);
    g_BattleMagicBio3Multi_SpriteDrawReq2.word = task->frame;
    BattleFx_InstallBillboardMatrix((void *)((int)task + 8), (short)task->scale, 0);
    g_BattleMagicBio3Multi_LoadedRes = BattleFx_SubmitSpriteDraw(&g_BattleMagicBio3Multi_SpriteDrawReq2.table, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleMagicBio3Multi_LoadedRes);
    if (g_BattleIsPaused == 0) {
        task->frame++;
        if (task->frame >= 6) {
            task->ownerSlot = BATTLE_TASK_FREE;
        }
    }
}
} /* extern "C" */
