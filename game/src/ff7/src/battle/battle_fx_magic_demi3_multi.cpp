// src/ff7/src/battle/battle_fx_magic_demi3_multi.cpp
/* Magic Effect [44 multi-target]: Demi3 Multi-Target (Japanese: グラビガ Graviga, dev tag: "MAGIC/GRAV5" / Grav5) */
// Original: unknown (no retail __FILE__ path names this TU)
// Contents: Battle visual effect for the Grav5 magic: converging quad sprites, stretched oriented
//   models, a ring burst with sound, a deformed PSX mesh, and a black background mesh.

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
extern "C" {

struct GfxPsxShortVertexSlot;
struct BattleFxDemi3MultiMeshDraw;
struct BattleFxModelDraw;

#pragma intrinsic(abs)

// clang-format off
extern BattleFxDemi3MultiResourcePaths g_BattleMagicDemi3MultiResourcePaths;
// GLOBAL: FF7 0x008f20a0
unsigned char g_BattleMagicDemi3Multi_MeshData[3032] EXE_DATA;

// GLOBAL: FF7 0x008f2c78
unsigned int g_BattleMagicDemi3MultiResourceRequests[25] EXE_DATA = {0, (unsigned int)g_BattleMagicDemi3MultiResourcePaths.gravig00Tim, (unsigned int)g_BattleMagicDemi3MultiResourcePaths.elec4Spt, 0x00000000, 0x00000000, 0, (unsigned int)g_BattleMagicDemi3MultiResourcePaths.gravig01Tim, 0x00000000, 0x00000000, 0x00000000, 0, (unsigned int)g_BattleMagicDemi3MultiResourcePaths.gravig02Tim, 0x00000000, 0x00000000, 0x00000000, 0, (unsigned int)g_BattleMagicDemi3MultiResourcePaths.grav2Rsd, 0x00000000, 0x00000000, 0x00000000, 0, (unsigned int)g_BattleMagicDemi3MultiResourcePaths.tama1Tim, 0x00000000, 0x00000000, 0x00000000};
// GLOBAL: FF7 0x008f2ce0
BattleFxDemi3MultiModelReq g_BattleMagicDemi3Multi_DrawArgs1 EXE_DATA;

// GLOBAL: FF7 0x008f2cf0
unsigned char g_BattleMagicDemi3Multi_DrawArg2[8] EXE_DATA;
// GLOBAL: FF7 0x008f2cf8
BattleFxDemi3MultiSpriteDrawRequest g_BattleMagicDemi3Multi_SpriteDrawReq1 EXE_DATA;

// GLOBAL: FF7 0x008f2d04
int g_BattleMagicDemi3Multi_DrawColor = 0x00808080;
// GLOBAL: FF7 0x008f2d08
BattleFxDemi3MultiMeshRequest g_BattleMagicDemi3MultiMeshRequest EXE_DATA = {(unsigned int)g_BattleMagicDemi3Multi_MeshData, 0, 0, 0, 0, 0};
// GLOBAL: FF7 0x008f2d18
BattleMagicDemi3Multi_SpriteDrawReq2 g_BattleMagicDemi3MultiSpriteDrawReq2 EXE_DATA;

// GLOBAL: FF7 0x008f2d28
int g_BattleMagicDemi3MultiUniformScaleVector[3] EXE_DATA;
// GLOBAL: FF7 0x008f2d38
int g_BattleMagicDemi3MultiMirroredScaleVector[3] EXE_DATA;
// GLOBAL: FF7 0x008f2d48
BattleFxDemi3MultiMeshRequest g_BattleMagicDemi3MultiSecondaryMeshRequest EXE_DATA = {(unsigned int)&g_BattleMagicDemi3Multi_MeshData[1472], 0, 0, 0, 0, 0};
// GLOBAL: FF7 0x008f2d58
BattleFxDemi3MultiResourcePaths g_BattleMagicDemi3MultiResourcePaths = {
    "GRAVIG00.TIM",
    "ELEC_4.SPT",
    "GRAVIG01.TIM",
    "GRAVIG02.TIM",
    "GRAV_2.RSD",
    "TAMA_1.TIM"
};
// clang-format on
#pragma intrinsic(memset)
#pragma intrinsic(memcpy)


// clang-format off
// GLOBAL: FF7 0x00bd5b60
int g_BattleMagicDemi3Multi_PacketCursor = 0;
// GLOBAL: FF7 0x00bd5b64
int g_BattleMagicDemi3Multi_ActorMask = 0;
// GLOBAL: FF7 0x00bd5b68
int g_BattleMagicDemi3Multi_PushLength = 0;
unsigned char g_bssPad_00bd5b6c[4] = {0};
// GLOBAL: FF7 0x00bd5b70
BattleFxDemi3MultiCoords g_BattleMagicDemi3Multi_Coords = {0};
// GLOBAL: FF7 0x00bd5b78
struct GfxTableCursor *g_BattleMagicDemi3Multi_LoadedRes2 = 0;
unsigned char g_bssPad_00bd5b7c[4] = {0};
// GLOBAL: FF7 0x00bd5b80
unsigned char g_BattleMagicDemi3Multi_StepCounter[4] = {0};
unsigned char g_bssPad_00bd5b84[4] = {0};
// clang-format on

/*
 * Loads resources for the Grav5 magic effect when not already loaded.
 */
// FUNCTION: FF7 0x005a7dd0
void __cdecl BattleFx_MagicLoadResDemi3Multi(void)
{
    GfxModelTableBank *parentHandle;
    GfxResourceRequest requestRecord;
    int kind;
    char pathBuffer[200];
    GfxResourceRequest *pReq;
    unsigned int *requestTable;

    if (g_pBattle3dScene != 0 && g_BattleMagicDemi3Multi_LoadedRes2 == 0) {
        kind = 5;
        requestTable = g_BattleMagicDemi3MultiResourceRequests;
        parentHandle = (GfxModelTableBank *)(g_pBattle3dScene->modelTableBank);
        pReq = &requestRecord;
        Gfx_InitResourceRequest(pReq);
        pReq->groupTag = 0;
        // STRING: FF7 0x008f2dac
        pReq->resourcePath = BattleFx_BuildResourcePath("MAGIC/GRAV5", pathBuffer);
        Gfx_LoadModelTableIfAbsent(kind, (int)requestTable, pReq, &g_BattleMagicDemi3Multi_LoadedRes2, parentHandle);
    }
}

/*
 * Loads resources and begins execution of Grav5 magic effect.
 */
// FUNCTION: FF7 0x005a7e60
void __cdecl BattleFx_MagicLoadAndBeginDemi3Multi(int actor, int param)
{
    BattleFx_MagicLoadResDemi3Multi();
    BattleFx_MagicBeginDemi3Multi(actor, param);
}

/*
 * Initializes target selection and allocates Grav5 timeline task.
 */
// FUNCTION: FF7 0x005a7e7a
void __cdecl BattleFx_MagicBeginDemi3Multi(int actor, int param)
{
    Battle_AllocateResourceSlot(BattleFx_MagicDemi3MultiWaitRampEndTask);
    g_BattleMagicDemi3Multi_PacketCursor = Gfx_GetPsxPacketScratchPtr();
    Battle_GetActorMaskCentroid(g_BattleMagicDemi3Multi_ActorMask = actor, &g_BattleMagicDemi3Multi_Coords.posX);
    g_BattleMagicDemi3Multi_Coords.posY += 0xFC18;
    Battle_AllocateResourceSlot(BattleFx_MagicDemi3MultiTimelineTask);
    Battle_DispatchSfxOpcodeDirect(SOUND_SFX_PLAY_1, Battle_ComputePanForEntity(actor), 0x93);
}

/*
 * Timeline task managing mesh, particle, and ring burst effects for Grav5.
 */
// FUNCTION: FF7 0x005a7eee
void __cdecl BattleFx_MagicDemi3MultiTimelineTask(void)
{
    BattleTaskSlot *taskPtr;
    int unusedSpace; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    int i;
    int stackWords; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    BattleFxDemi3MultiCoordTaskSlot *newTask;

    taskPtr = BATTLE_CURRENT_TASK_SLOT;
    if (g_BattleIsPaused != 0) {
        return;
    }
    if (taskPtr->frameCounter == 0) {
        Battle_StartFixedPointRamp(0x800, 4);
        g_BattleFxTimelineState.red = 0x80;
        g_BattleFxTimelineState.channel1 = 0x80;
        g_BattleFxTimelineState.channel2 = 0x80;
    }
    if (taskPtr->frameCounter == 4) {
        Battle_AllocateResourceSlot(BattleFx_MagicDemi3MultiConvergingParticleSpawnTask);
    }
    if (taskPtr->frameCounter == 4) {
        newTask = (BattleFxDemi3MultiCoordTaskSlot *)BATTLE_NEW_TASK_SLOT(BattleFx_MagicDemi3MultiScaledSpriteMeshTask);
        newTask->coords = g_BattleMagicDemi3Multi_Coords;
    }
    if (taskPtr->frameCounter == 10) {
        newTask = (BattleFxDemi3MultiCoordTaskSlot *)BATTLE_NEW_TASK_SLOT(BattleFx_MagicDemi3MultiStretchedLookModelTask);
        newTask->coords = g_BattleMagicDemi3Multi_Coords;
    }
    if (taskPtr->frameCounter == 54) {
        Battle_AllocateResourceSlot(BattleFx_MagicDemi3MultiSpawnBlackMeshTask);
    }
    if (taskPtr->frameCounter == 69) {
        for (i = 0; i < 10; i++) {
            if ((g_BattleMagicDemi3Multi_ActorMask & 1 << i) != 0) {
                Battle_PostActorHitOrHurtMessage(i);
            }
        }
    }
    if (taskPtr->frameCounter == 69) {
        taskPtr->ownerSlot = BATTLE_TASK_FREE;
    }
    (taskPtr->frameCounter)++;
}

/*
 * Renders and animates stretched oriented model effect for Grav5.
 */
// FUNCTION: FF7 0x005a8063
void __cdecl BattleFx_MagicDemi3MultiStretchedLookModelTask(void)
{
    BattleFxDemi3MultiCoordTaskSlot *pTaskSlot;
    BattleDemi3MultiStretchStep *stepVector;
    int phaseFrame;
    Vec3sPacked *posPtr;
    int i;
    PsxMatrix *matrix;
    PsxMatrix *spinMatrix;

    pTaskSlot = (BattleFxDemi3MultiCoordTaskSlot *)BATTLE_CURRENT_TASK_SLOT;
    g_BattleMagicDemi3Multi_DrawArgs1.modelGroup = Gfx_ModelTableGetRenderObject(3, g_BattleMagicDemi3Multi_LoadedRes2);
    posPtr = (Vec3sPacked *)Gfx_GetPsxScratchpadPtr(0);
    matrix = (PsxMatrix *)((int)posPtr + 8);
    spinMatrix = matrix + 1;
    stepVector = (BattleDemi3MultiStretchStep *)(spinMatrix + 1);
    phaseFrame = pTaskSlot->frameCounter;
    if (phaseFrame < 15) {
        g_BattleMagicDemi3Multi_DrawArgs1.fadeLevel = phaseFrame * -4096 / 15 + 4096;
    } else {
        phaseFrame -= 15;
        if (phaseFrame < 30) {
            g_BattleMagicDemi3Multi_DrawArgs1.fadeLevel = 0;
        } else {
            phaseFrame -= 30;
            if (phaseFrame < 10) {
                g_BattleMagicDemi3Multi_DrawArgs1.fadeLevel = (phaseFrame << 12) / 10;
            } else {
                pTaskSlot->ownerSlot = BATTLE_TASK_FREE;
                return;
            }
        }
    }
    TransformVectorToInt16((PsxMatrix *)g_BattleCameraTransform.matrix, (SVECTOR *)&pTaskSlot->coords, &posPtr->vx);
    posPtr->vx += g_BattleCameraTransform.translation[0];
    posPtr->vy += g_BattleCameraTransform.translation[1];
    posPtr->vz += g_BattleCameraTransform.translation[2];
    Gte_BuildLookBasisFromDirection(&posPtr->vx, &matrix->m[0][0]);
    stepVector->stepX = 2500;
    stepVector->stepY = 2500;
    stepVector->stepZ = 16384;
    ScaleMatrix(matrix, stepVector);
    (*(short *)&g_BattleMagicDemi3Multi_StepCounter) = 1024;
    (((BattleFxTimelineState *)&g_BattleMagicDemi3Multi_StepCounter)->wheelAngle) = pTaskSlot->frameCounter * 0x18;
    RotMatrixXYZ((short *)&g_BattleMagicDemi3Multi_StepCounter, spinMatrix);
    ConcatMatrixPreservingTranslation(matrix, spinMatrix, matrix);
    matrix->t[0] = posPtr->vx;
    matrix->t[1] = posPtr->vy;
    matrix->t[2] = posPtr->vz;
    SetRotMatrix(matrix);
    posPtr->vx = 0;
    posPtr->vy = 0;
    posPtr->vz = 0xFC18;
    RotateSVectorByInstalledMatrix((void *)posPtr, stepVector);
    for (i = 0; i < 1; i++) {
        SetTransMatrix(matrix);
        g_BattleMagicDemi3Multi_PacketCursor = BattleFx_SubmitModelDraw((BattleFxModelDraw *)&g_BattleMagicDemi3Multi_DrawArgs1, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleMagicDemi3Multi_PacketCursor);
        matrix->t[0] += stepVector->stepX;
        matrix->t[1] += stepVector->stepY;
        matrix->t[2] += stepVector->stepZ;
    }
    if (g_BattleIsPaused == 0) {
        (pTaskSlot->frameCounter)++;
    }
}

/*
 * Spawns converging quad sprite particles toward target center for Grav5.
 */
// FUNCTION: FF7 0x005a8301
void __cdecl BattleFx_MagicDemi3MultiConvergingParticleSpawnTask(void)
{
    int spawnFrame;
    BattleFxDemi3MultiSpawnSlot *taskPtr;
    Vec3sPacked *offset;
    int i;
    BattleFxDemi3MultiEmitterSlot *child;
    PsxMatrix *matrix;
    BattleFxConvergeParticleInit *rotation;

    taskPtr = (BattleFxDemi3MultiSpawnSlot *)BATTLE_CURRENT_TASK_SLOT;
    offset = (Vec3sPacked *)Gfx_GetPsxScratchpadPtr(0);
    rotation = (BattleFxConvergeParticleInit *)((int)offset + 8);
    matrix = (PsxMatrix *)((int)rotation + 8);
    if (g_BattleIsPaused != 0) {
        return;
    }
    spawnFrame = taskPtr->spawnCounter;
    if (spawnFrame < 15) {
        for (i = 0; i < 2; i++) {
            child = (BattleFxDemi3MultiEmitterSlot *)BATTLE_NEW_TASK_SLOT(BattleFx_MagicDemi3MultiFadingQuadSpriteTask);
            offset->vx = rand() % 3000 + 3000;
            offset->vy = 0;
            offset->vz = 0;
            rotation->angleX = 0;
            rotation->startAngle = rand() & 0xFFF;
            rotation->startOffset = rand() % 2560 - 256;
            RotMatrix((SVECTOR *)rotation, matrix);
            TransformVectorToInt16(matrix, (SVECTOR *)offset, &offset->vx);
            child->coords.posX = g_BattleMagicDemi3Multi_Coords.posX + offset->vx;
            child->coords.posY = g_BattleMagicDemi3Multi_Coords.posY + offset->vy;
            child->coords.posZ = g_BattleMagicDemi3Multi_Coords.posZ + offset->vz;
            child->velocityX = -offset->vx / 10;
            child->velocityY = -offset->vy / 10;
            child->velocityZ = -offset->vz / 10;
        }
    } else {
        spawnFrame -= 15;
        if (spawnFrame < 10) { /* empty first arm: lib/codegen.h */
        } else {
            for (i = 0; i < 3; i++) {
                child = (BattleFxDemi3MultiEmitterSlot *)BATTLE_NEW_TASK_SLOT(BattleFx_MagicDemi3MultiRingBurstTask);
                child->coords = g_BattleMagicDemi3Multi_Coords;
                child->velocityX = (i << 9) / 3;
                child->velocityY = 0;
                child->velocityZ = (i << 11) / 3;
            }
            taskPtr->ownerSlot = BATTLE_TASK_FREE;
        }
    }
    (taskPtr->spawnCounter)++;
}

/*
 * Renders and moves a converging quad sprite particle for Grav5.
 */
// FUNCTION: FF7 0x005a855b
void __cdecl BattleFx_MagicDemi3MultiFadingQuadSpriteTask(void)
{
    BattleFxMeteorModelSlot *slot;
    int t;
    unsigned char rgb[3];

    slot = (BattleFxMeteorModelSlot *)BATTLE_CURRENT_TASK_SLOT;
    t = slot->frameCount;
    if (t < 5) {
        rgb[2] = (t << 7) / 5;
        rgb[1] = rgb[2];
        rgb[0] = rgb[1];
    } else {
        t -= 5;
        if (t < 5) {
            rgb[2] = 0x80;
            rgb[1] = rgb[2];
            rgb[0] = rgb[1];
        } else {
            slot->ownerSlot = BATTLE_TASK_FREE;
            return;
        }
    }
    if (g_BattleIsPaused == 0) {
        (slot->frameCount)++;
        slot->posX += slot->velocityX;
        slot->posY += slot->velocityY;
        slot->posZ += slot->velocityZ;
    }
    BattleFx_MagicDemi3MultiDrawQuadSprite((Vec3sPacked *)&slot->posX, (BattleFxSpriteColor *)rgb, -0xE);
}

/*
 * Submits a textured quad sprite primitive for Grav5.
 */
// FUNCTION: FF7 0x005a8643
void __cdecl BattleFx_MagicDemi3MultiDrawQuadSprite(Vec3sPacked *vertexOffset, BattleFxSpriteColor *color, int flags)
{
    g_BattleMagicDemi3Multi_SpriteDrawReq1.quadState = Gfx_ModelTableGetSpriteObject(4, g_BattleMagicDemi3Multi_LoadedRes2);
    BattleFx_InstallBillboardMatrix((void *)vertexOffset, 0x900 /* 0.5625 */, flags);
    g_BattleMagicDemi3Multi_SpriteDrawReq1.colorR = color->colorR;
    g_BattleMagicDemi3Multi_SpriteDrawReq1.colorG = color->colorG;
    g_BattleMagicDemi3Multi_SpriteDrawReq1.colorB = color->colorB;
    g_BattleMagicDemi3Multi_PacketCursor = BattleFx_SubmitSpriteQuadDraw((BattleFxSpriteQuadRequest *)&g_BattleMagicDemi3Multi_DrawArg2, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleMagicDemi3Multi_PacketCursor);
}

/*
 * Spawns expanding ring particles and plays sound effect for Grav5.
 */
// FUNCTION: FF7 0x005a86b8
void __cdecl BattleFx_MagicDemi3MultiRingBurstTask(void)
{
    int speed;
    int stepCount;
    int j;
    Vec3sPacked *pVec;
    BattleFxDemi3MultiRingBurst *task;
    BattleDemi3MultiRingBurstParticle *child;
    PsxMatrix *matrix;
    int radius;

    task = (BattleFxDemi3MultiRingBurst *)BATTLE_CURRENT_TASK_SLOT;
    pVec = (Vec3sPacked *)Gfx_GetPsxScratchpadPtr(0);
    matrix = (PsxMatrix *)((int)pVec + 8);
    stepCount = task->step;
    if (stepCount < 5) {
        radius = stepCount * 1000 / 5;
    } else {
        stepCount -= 5;
        if (stepCount < 20) {
            radius = 1000;
        } else {
            RotMatrix((SVECTOR *)&task->angleX, matrix);
            for (j = 0; j < 12; j++) {
                child = (BattleDemi3MultiRingBurstParticle *)BATTLE_NEW_TASK_SLOT(BattleFx_MagicDemi3MultiBurstQuadFadeOutTask);
                pVec->vx = SinFixed((j << 12) / 12) * 0x3E8 >> 12;
                pVec->vy = 0;
                pVec->vz = CosFixed((j << 12) / 12) * 0x3E8 >> 12;
                TransformVectorToInt16(matrix, (void *)pVec, (void *)pVec);
                child->posX = pVec->vx + task->velocityX;
                child->posY = pVec->vy + task->velocityY;
                child->posZ = pVec->vz + task->velocityZ;
                speed = rand() % 1792 + 1280;
                child->scaledOffsetX = pVec->vx * speed >> 12;
                child->scaledOffsetY = pVec->vy * speed >> 12;
                child->scaledOffsetZ = pVec->vz * speed >> 12;
            }
            task->ownerSlot = BATTLE_TASK_FREE;
            return;
        }
    }
    RotMatrix((SVECTOR *)&task->angleX, matrix);
    for (j = 0; j < 12; j++) {
        pVec->vx = radius * SinFixed((j << 12) / 12) >> 12;
        pVec->vy = 0;
        pVec->vz = radius * CosFixed((j << 12) / 12) >> 12;
        TransformVectorToInt16(matrix, (void *)pVec, (void *)pVec);
        pVec->vx += task->velocityX;
        pVec->vy += task->velocityY;
        pVec->vz += task->velocityZ;
        BattleFx_MagicDemi3MultiDrawQuadSprite(pVec, (BattleFxSpriteColor *)&g_BattleMagicDemi3Multi_DrawColor, g_BattleMagicDemi3Multi_PushLength - 0xE);
    }
    if (g_BattleIsPaused == 0) {
        (task->step)++;
        task->angleX += 8;
        task->angleY += 0x80;
        task->angleZ += 0x20;
    }
}

/*
 * Renders and fades out expanding ring burst quad for Grav5.
 */
// FUNCTION: FF7 0x005a89d6
void __cdecl BattleFx_MagicDemi3MultiBurstQuadFadeOutTask(void)
{
    BattleFxMeteorModelSlot *slot;
    int t;
    unsigned char rgb[3];

    slot = (BattleFxMeteorModelSlot *)BATTLE_CURRENT_TASK_SLOT;
    t = slot->frameCount;
    if (t < 10) {
        rgb[2] = 0x80;
        rgb[1] = rgb[2];
        rgb[0] = rgb[1];
    } else {
        t -= 0xA;
        if (t < 5) {
            rgb[2] = (t * -0x80) / 5 + 0x80;
            rgb[1] = rgb[2];
            rgb[0] = rgb[1];
        } else {
            slot->ownerSlot = BATTLE_TASK_FREE;
            return;
        }
    }
    if (g_BattleIsPaused == 0) {
        (slot->frameCount)++;
        slot->posX += slot->velocityX;
        slot->posY += slot->velocityY;
        slot->posZ += slot->velocityZ;
    }
    BattleFx_MagicDemi3MultiDrawQuadSprite((Vec3sPacked *)&slot->posX, (BattleFxSpriteColor *)rgb, -0xE);
}

// Updates three sprite fields when its resource is nonnull, computes 15-call rise, 35-call hold,
// 15-call fall scale and retires before draw at 65. Installs billboard and draws two separately
// scaled sprite copies with frame offsets zero/five modulo resource count, restores original
// rotation and submits another model. Advances only unpaused; resource frame count zero divides by
// zero.
// FUNCTION: FF7 0x005a8ac3
void __cdecl BattleFx_MagicDemi3MultiScaledSpriteMeshTask(void)
{
    struct {
        PsxMatrix *output;
        BattleTaskSlot *slot;
        int time;
        int scale;
        PsxMatrix *matrix;
    } frame; /* Stack frame layout: see FRAME UNION in lib/codegen.h. */
    frame.slot = BATTLE_CURRENT_TASK_SLOT;
    g_BattleMagicDemi3MultiSpriteDrawReq2.drawReq = (BattleFxMagicDemi3MultiDrawReq *)Gfx_ModelTableGetLoadedRecord(0, g_BattleMagicDemi3Multi_LoadedRes2);
    g_BattleMagicDemi3MultiSpriteDrawReq2.spriteObject = Gfx_ModelTableGetSpriteObject(0, g_BattleMagicDemi3Multi_LoadedRes2);
    if (g_BattleMagicDemi3MultiSpriteDrawReq2.drawReq != 0) {
        g_BattleMagicDemi3MultiSpriteDrawReq2.drawReq->drawObj0 = Gfx_ModelTableGetSpriteObject(0, g_BattleMagicDemi3Multi_LoadedRes2);
        g_BattleMagicDemi3MultiSpriteDrawReq2.drawReq->drawObj1 = Gfx_ModelTableGetSpriteObject(1, g_BattleMagicDemi3Multi_LoadedRes2);
        g_BattleMagicDemi3MultiSpriteDrawReq2.drawReq->drawObj2 = Gfx_ModelTableGetSpriteObject(2, g_BattleMagicDemi3Multi_LoadedRes2);
    }
    frame.output = (PsxMatrix *)Gfx_GetPsxScratchpadPtr(0);
    frame.time = frame.slot->frameCounter;
    if (frame.time < 15)
        frame.scale = frame.time * 0x3000 / 15;
    else {
        frame.time -= 15;
        if (frame.time < 35)
            frame.scale = 0x3000 /* 3.0 */;
        else {
            frame.time -= 35;
            if (frame.time < 15)
                frame.scale = frame.time * -0x3000 / 15 + 0x3000;
            else {
                frame.slot->ownerSlot = BATTLE_TASK_FREE;
                return;
            }
        }
    }
    g_BattleMagicDemi3Multi_PushLength = frame.scale * -500 >> 12;
    frame.matrix = (PsxMatrix *)BattleFx_InstallBillboardMatrix((short *)frame.slot->data, (short)frame.scale, g_BattleMagicDemi3Multi_PushLength);
    *frame.output = *frame.matrix;
    ScaleMatrix(frame.output, &g_BattleMagicDemi3MultiUniformScaleVector);
    SetRotMatrix(frame.output);
    if (g_BattleMagicDemi3MultiSpriteDrawReq2.drawReq != 0)
        g_BattleMagicDemi3MultiSpriteDrawReq2.frameSelector = frame.slot->frameCounter % g_BattleMagicDemi3MultiSpriteDrawReq2.drawReq->frameTable->frameCount;
    else
        g_BattleMagicDemi3MultiSpriteDrawReq2.frameSelector = 0;
    g_BattleMagicDemi3Multi_PacketCursor = BattleFx_SubmitSpriteDraw(&g_BattleMagicDemi3MultiSpriteDrawReq2, g_BattleCurrentOrderingTable + 0x6c, 12, g_BattleMagicDemi3Multi_PacketCursor);
    *frame.output = *frame.matrix;
    ScaleMatrix(frame.output, &g_BattleMagicDemi3MultiMirroredScaleVector);
    SetRotMatrix(frame.output);
    if (g_BattleMagicDemi3MultiSpriteDrawReq2.drawReq != 0)
        g_BattleMagicDemi3MultiSpriteDrawReq2.frameSelector = (frame.slot->frameCounter + 5) % g_BattleMagicDemi3MultiSpriteDrawReq2.drawReq->frameTable->frameCount;
    else
        g_BattleMagicDemi3MultiSpriteDrawReq2.frameSelector = 0;
    g_BattleMagicDemi3Multi_PacketCursor = BattleFx_SubmitSpriteDraw(&g_BattleMagicDemi3MultiSpriteDrawReq2, g_BattleCurrentOrderingTable + 0x6c, 12, g_BattleMagicDemi3Multi_PacketCursor);
    SetRotMatrix(frame.matrix);
    RefreshGlobalTransformState();
    g_BattleMagicDemi3Multi_PacketCursor = BattleFx_MagicDemi3MultiDrawPsxMesh((BattleFxDemi3MultiMeshDraw *)&g_BattleMagicDemi3MultiMeshRequest, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 12, g_BattleMagicDemi3Multi_PacketCursor);
    if (g_BattleIsPaused == 0)
        ++frame.slot->frameCounter;
}

/*
 * Renders deformed PSX mesh with lighting and Gouraud shading for Grav5.
 */
// FUNCTION: FF7 0x005a8d68
int __cdecl BattleFx_MagicDemi3MultiDrawPsxMesh(BattleFxDemi3MultiMeshDraw *meshDraw, int orderingTable, int depthShift, int packetCursor)
{
    unsigned short flags;
    int corner1;
    int origin;
    int padWord; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    BattleFxDemi3MultiPsxPacket *mainPolyPtr;
    int capFlags;
    int i;
    BattleFxDemi3MultiPsxMesh *psxMeshPtr;
    int padLocal; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    BattleFxDemi3MultiRenderState *renderStatus;
    int numElements;
    int padSlot; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    int ptA;
    int vertC;
    int primCount;
    int supportLevel;
    BattleFxDemi3MultiPacket *primitive;
    BattleFxPsxMeshData *dataPointer;

    origin = meshDraw->meshPayload + 4;
    dataPointer = (BattleFxPsxMeshData *)(origin + *(int *)meshDraw->meshPayload);
    renderStatus = (BattleFxDemi3MultiRenderState *)Gfx_GetPsxPacketScratchPtr();
    primCount = dataPointer->primCount;
    dataPointer = (BattleFxPsxMeshData *)((int)dataPointer + 2);
    flags = dataPointer->primCount & 0x1F | meshDraw->flagBits;
    dataPointer = (BattleFxPsxMeshData *)((int)dataPointer + 2);
    ptA = origin + dataPointer->primCount;
    corner1 = origin + dataPointer->corner1Offset;
    vertC = origin + dataPointer->vertCOffset;
    for (i = 0; i < primCount; i++) {
        StoreDeferredDrawArgs((const void *)ptA, (const void *)corner1, (const void *)vertC);
        ApplyDeferredDrawArgs();
        ptA = origin + dataPointer->ptAOffset;
        corner1 = origin + dataPointer->pointOffsetB;
        vertC = origin + dataPointer->vertexOffsetA;
        Gfx_PsxStoreClearFlag(&capFlags);
        if ((capFlags & 0x60000) == 0) {
            Gfx_PsxStoreFrontFacing(&supportLevel);
            if (supportLevel > 0) {
                renderStatus->tag = 0x7000000;
                Gfx_ReadTransformOrderingDepth2(&numElements);
                renderStatus->primWord = dataPointer->primWord;
                renderStatus->uv1 = dataPointer->uv1;
                renderStatus->uv2 = dataPointer->uv2;
                renderStatus->flags = flags;
                renderStatus->primCommand = 0x24808080;
                Gfx_DrawPsxPrimitive(renderStatus);
            }
        }
        dataPointer = (BattleFxPsxMeshData *)((int)dataPointer + 0x10);
    }
    primCount = dataPointer->primCount;
    dataPointer = (BattleFxPsxMeshData *)((int)dataPointer + 4);
    renderStatus = (BattleFxDemi3MultiRenderState *)Gfx_GetPsxPacketScratchPtr();
    psxMeshPtr = (BattleFxDemi3MultiPsxMesh *)renderStatus; // PORT(arm): retail aliased both names to the same register
    ptA = origin + dataPointer->primCount;
    corner1 = origin + dataPointer->corner1Offset;
    vertC = origin + dataPointer->vertCOffset;
    for (i = 0; i < primCount; i++) {
        StoreDeferredDrawArgs((const void *)ptA, (const void *)corner1, (const void *)vertC);
        ApplyDeferredDrawArgs();
        ptA = origin + dataPointer->vertexOffsetA;
        corner1 = origin + dataPointer->cornerOffset;
        vertC = origin + dataPointer->vertexOffsetB;
        Gfx_PsxStoreClearFlag(&capFlags);
        if ((capFlags & 0x60000) == 0) {
            Gfx_PsxStoreFrontFacing(&supportLevel);
            if (supportLevel >= 0) {
                SetPendingResourceHandle((GfxPsxShortVertexSlot *)(origin + dataPointer->vertexSlotOffset));
                ApplyPendingResourceHandle();
                Gfx_ReadTransformOrderingDepth2(&numElements);
                psxMeshPtr->tag = 0x9000000;
                psxMeshPtr->primWord = dataPointer->primWord;
                psxMeshPtr->uv1 = dataPointer->uv1;
                psxMeshPtr->uv2 = dataPointer->uv2;
                psxMeshPtr->ptAOffset = dataPointer->ptAOffset;
                psxMeshPtr->flags = flags;
                psxMeshPtr->primColor = 0x2C808080;
                Gfx_DrawPsxPrimitive(psxMeshPtr);
            }
        }
        dataPointer = (BattleFxPsxMeshData *)((int)dataPointer + 0x14);
    }
    primCount = dataPointer->primCount;
    dataPointer = (BattleFxPsxMeshData *)((int)dataPointer + 4);
    primitive = (BattleFxDemi3MultiPacket *)Gfx_GetPsxPacketScratchPtr();
    ptA = origin + dataPointer->primCount;
    corner1 = origin + dataPointer->corner1Offset;
    vertC = origin + dataPointer->vertCOffset;
    for (i = 0; i < primCount; i++) {
        StoreDeferredDrawArgs((const void *)ptA, (const void *)corner1, (const void *)vertC);
        ApplyDeferredDrawArgs();
        ptA = origin + dataPointer->vertexOffsetA;
        corner1 = origin + dataPointer->cornerOffset;
        vertC = origin + dataPointer->vertexOffsetB;
        Gfx_PsxStoreClearFlag(&capFlags);
        if ((capFlags & 0x60000) == 0) {
            Gfx_PsxStoreFrontFacing(&supportLevel);
            if (supportLevel >= 0) {
                Gfx_ReadTransformOrderingDepth2(&numElements);
                primitive->tag = 0x6000000;
                if (meshDraw->shade > 0) {
                    Gfx_ShadePsxTriVertexColors(&dataPointer->color0, &dataPointer->color1, &dataPointer->color2, meshDraw->shade, &primitive->color0, &primitive->color1, &primitive->color2);
                    primitive->color0.cd = 0x32;
                } else {
                    primitive->primCommand = dataPointer->primWord | 0x2000000;
                    primitive->primColor = dataPointer->primColor;
                    primitive->shadeColor = dataPointer->shadeColor;
                }
                Gfx_DrawPsxPrimitive(primitive);
            }
        }
        dataPointer = (BattleFxPsxMeshData *)((int)dataPointer + 0x14);
    }
    primCount = dataPointer->primCount;
    dataPointer = (BattleFxPsxMeshData *)((int)dataPointer + 4);
    mainPolyPtr = (BattleFxDemi3MultiPsxPacket *)Gfx_GetPsxPacketScratchPtr();
    ptA = origin + dataPointer->primCount;
    corner1 = origin + dataPointer->corner1Offset;
    vertC = origin + dataPointer->vertCOffset;
    for (i = 0; i < primCount; i++) {
        StoreDeferredDrawArgs((const void *)ptA, (const void *)corner1, (const void *)vertC);
        ApplyDeferredDrawArgs();
        ptA = origin + dataPointer->vertexOffsetB;
        corner1 = origin + dataPointer->nextVertexOffsetB;
        vertC = origin + dataPointer->nextVertexOffsetC;
        Gfx_PsxStoreClearFlag(&capFlags);
        if ((capFlags & 0x60000) == 0) {
            Gfx_PsxStoreFrontFacing(&supportLevel);
            if (supportLevel >= 0) {
                SetPendingResourceHandle((GfxPsxShortVertexSlot *)(origin + dataPointer->vertexSlotOffset));
                ApplyPendingResourceHandle();
                Gfx_ReadTransformOrderingDepth2(&numElements);
                mainPolyPtr->tag = 0x8000000;
                if (meshDraw->shade > 0) {
                    Gfx_ShadePsxTriVertexColors(&dataPointer->color0, &dataPointer->color1, &dataPointer->color2, meshDraw->shade, &mainPolyPtr->color0, &mainPolyPtr->color1, &mainPolyPtr->color2);
                    Gfx_ShadePsxVertexColor(&dataPointer->color3Vec, meshDraw->shade, &mainPolyPtr->color3Vec);
                    mainPolyPtr->color0.cd = 0x3A;
                } else {
                    mainPolyPtr->primCommand = dataPointer->primWord | 0x2000000;
                    mainPolyPtr->primColor = dataPointer->primColor;
                    mainPolyPtr->shadeColor = dataPointer->shadeColor;
                    mainPolyPtr->color3 = dataPointer->color3;
                }
                Gfx_DrawPsxPrimitive(mainPolyPtr);
            }
        }
        dataPointer = (BattleFxPsxMeshData *)((int)dataPointer + 0x18);
    }
    return (int)mainPolyPtr;
}

/*
 * Allocates background mesh task for Grav5 effect.
 */
// FUNCTION: FF7 0x005a93a9
void __cdecl BattleFx_MagicDemi3MultiSpawnBlackMeshTask(void)
{
    int unused; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    BattleFxDemi3MultiSpawnSlot *task;
    BattleFxDemi3MultiBlackMeshSlot *pMesh;

    task = (BattleFxDemi3MultiSpawnSlot *)BATTLE_CURRENT_TASK_SLOT;
    if (g_BattleIsPaused != 0) {
        return;
    }
    if (task->spawnCounter % 4 == 0) {
        pMesh = (BattleFxDemi3MultiBlackMeshSlot *)BATTLE_NEW_TASK_SLOT(BattleFx_MagicDemi3MultiBlackMeshTask);
        pMesh->coords = g_BattleMagicDemi3Multi_Coords;
        pMesh->rotX = (rand() & 0x3FF) - 0x200;
        pMesh->rotY = 0;
        pMesh->rotZ = (rand() & 0x3FF) - 0x200;
    }
    task->spawnCounter += 1;
    if (task->spawnCounter >= 16) {
        task->ownerSlot = BATTLE_TASK_FREE;
    }
}

/*
 * Renders background black mesh geometry for Grav5.
 */
// FUNCTION: FF7 0x005a9477
void __cdecl BattleFx_MagicDemi3MultiBlackMeshTask(void)
{
    int unused; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    int phaseFrame;
    BattleDemi3MultiBlackMeshRecord *scaleRecord;
    BattleFxDemi3MultiBlackMeshSlot *task;
    PsxMatrix *matrix;

    task = (BattleFxDemi3MultiBlackMeshSlot *)BATTLE_CURRENT_TASK_SLOT;
    matrix = (PsxMatrix *)Gfx_GetPsxScratchpadPtr(0);
    scaleRecord = (BattleDemi3MultiBlackMeshRecord *)(matrix + 1);
    phaseFrame = task->frameCounter;
    if (phaseFrame < 1) {
        g_BattleMagicDemi3MultiSecondaryMeshRequest.shade = 0;
    } else {
        phaseFrame--;
        if (phaseFrame < 15) {
            g_BattleMagicDemi3MultiSecondaryMeshRequest.shade = (phaseFrame << 12) / 15;
        } else {
            task->ownerSlot = BATTLE_TASK_FREE;
            return;
        }
    }
    scaleRecord->current = task->frameCounter * 0x6000 / 16;
    scaleRecord->previous = scaleRecord->current;
    scaleRecord->oldest = scaleRecord->previous;
    RotMatrix((SVECTOR *)&task->rotX, matrix);
    ScaleMatrix(matrix, scaleRecord);
    matrix->t[0] = task->coords.posX;
    matrix->t[1] = task->coords.posY;
    matrix->t[2] = task->coords.posZ;
    MultiplyMatrix((void *)g_BattleCameraTransform.matrix, matrix, matrix);
    SetRotMatrix(matrix);
    SetTransMatrix(matrix);
    RefreshGlobalTransformState();
    SetDrawColorRGB(0, 0, 0);
    g_BattleMagicDemi3Multi_PacketCursor = BattleFx_MagicDemi3MultiDrawPsxMesh((BattleFxDemi3MultiMeshDraw *)&g_BattleMagicDemi3MultiSecondaryMeshRequest, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleMagicDemi3Multi_PacketCursor);
    if (g_BattleIsPaused == 0) {
        (task->frameCounter)++;
    }
}

/*
 * Waits for color ramp to complete before terminating Grav5 effect.
 */
// FUNCTION: FF7 0x005a95f5
void __cdecl BattleFx_MagicDemi3MultiWaitRampEndTask(void)
{
    BattleTaskSlot *task;

    task = BATTLE_CURRENT_TASK_SLOT;
    if (g_BattleSecondaryTaskActiveCount <= 1) {
        Battle_StartFixedPointRamp(0, 4);
        task->ownerSlot = BATTLE_TASK_FREE;
    }
}
} /* extern "C" */
