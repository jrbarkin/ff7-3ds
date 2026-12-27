// src/ff7/src/battle/battle_fx_limit_galian_beast.cpp
// Limit Break [62, 63, 64, 66, 68] (Vincent Lv 1-4): Galian Beast Transform & Beast Flare (Japanese: ギャリアンビースト / ビーストフレア, dev tag: "limit2/beast" / Beast)
// Original: unknown (no retail __FILE__ path names this TU)
// Contents: Beast limit effect: loads the beast model package and runs a master timeline that
//   flashes the screen, plays sounds and drives a spinning model pair, drawing the PSX meshes as
//   textured triangles.
/* C++ TU (retail .cpp); extern "C" keeps C symbol linkage. */
#include "lib/enums/sound.h"
#include "ff7/types/battle.h"
#include "lib/codegen.h"
#include "ff7/types/battle_limit.h"
#include "ff7/battle_tasks.h"
#include "lib/types/graphics.h"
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
// GLOBAL: FF7 0x00804660
unsigned char g_BattleLimitGalianBeastMeshBlob[6440] EXE_DATA;
// GLOBAL: FF7 0x00805f88
unsigned int g_BattleLimitGalianBeastResourceDef[10] EXE_DATA = {0, (unsigned int)"exp_1.TIM", 0, 0, 0, 0, (unsigned int)"exp_2.rsd", 0, 0, 0};
// GLOBAL: FF7 0x00805fb0
int g_BattleLimitGalianBeastForwardVector[3] EXE_DATA;
// GLOBAL: FF7 0x00805fc0
unsigned char g_rawData_00805fc0[24] EXE_DATA;
// The rotation angles of the spinning model pairs, indexed by pair.
// GLOBAL: FF7 0x00aef010
struct BattleFxGalianBeastAnglePair g_BattleLimitGalianBeastStatePool[16] = {0};
// GLOBAL: FF7 0x00aef090
int g_BattleLimitGalianBeastPoolCount = 0;
// GLOBAL: FF7 0x00aef094
int g_BattleLimitGalianBeastSoundPlayed = 0;
// GLOBAL: FF7 0x00aef098
struct BattleLimitGalianBeastSource g_BattleLimitGalianBeastSourcePos = {0};
// GLOBAL: FF7 0x00aef0a0
int g_BattleLimitGalianBeastActorMask = 0;
// GLOBAL: FF7 0x00aef0a4
int g_BattleLimitGalianBeastActorIndex = 0;
// GLOBAL: FF7 0x00aef0a8
struct GfxTableCursor *g_BattleLimitGalianBeastResources = 0;
// clang-format on

#pragma intrinsic(memcpy)
#pragma function(memcpy)

/*
 * Loads the "limit2/beast" resource package and model definitions.
 */
// FUNCTION: FF7 0x004aab50
void __cdecl BattleFx_LimitLoadResGalianBeast(void)
{
    GfxModelTableBank *sceneField;
    GfxResourceRequest requestRecord;
    int kind;
    char pathBuffer[200];
    GfxResourceRequest *pRecordPtr;
    int descriptor;

    if (g_pBattle3dScene != 0 && g_BattleLimitGalianBeastResources == 0) {
        kind = 2;
        descriptor = (int)&g_BattleLimitGalianBeastResourceDef;
        sceneField = (GfxModelTableBank *)(g_pBattle3dScene->modelTableBank);
        pRecordPtr = &requestRecord;
        Gfx_InitResourceRequest(pRecordPtr);
        pRecordPtr->groupTag = 0;
        // STRING: FF7 0x00805ff0
        pRecordPtr->resourcePath = BattleFx_BuildResourcePath("limit2/beast", pathBuffer);
        Gfx_LoadModelTableIfAbsent(kind, descriptor, pRecordPtr, &g_BattleLimitGalianBeastResources, sceneField);
    }
}

/*
 * Entry point for Beast limit effect; loads resources and begins effect.
 */
// FUNCTION: FF7 0x004aabe0
int __cdecl BattleFx_LimitEnterGalianBeast(int targetMask, int actorIdx)
{
    BattleFx_LimitLoadResGalianBeast();
    BattleFx_LimitBeginGalianBeast(targetMask, actorIdx);
    return 0;
}

/*
 * Sets up actor context, allocation flags, and spawns timeline task.
 */
// FUNCTION: FF7 0x004aabfc
void __cdecl BattleFx_LimitBeginGalianBeast(int targetMask, int actorIdx)
{
    *(int *)&g_BattleFxDrawListBufferTaskSlotPtr = (int)BATTLE_NEW_TASK_SLOT(BattleFx_SelectDrawListBuffer);
    Battle_AllocateResourceSlot(BattleFx_LimitGalianBeastSpawnTimeline);
    g_BattleLimitGalianBeastActorMask = targetMask;
    g_BattleLimitGalianBeastActorIndex = actorIdx;
    g_BattleLimitGalianBeastPoolCount = 0;
    g_BattleLimitGalianBeastSoundPlayed = 0;
}

/*
 * Spawns timeline task for beast effect at target actor bone position.
 */
// FUNCTION: FF7 0x004aac51
void __cdecl BattleFx_LimitGalianBeastSpawnTimeline(void)
{
    BattleFxLimitGalianBeastSlot *task;

    task = (BattleFxLimitGalianBeastSlot *)BATTLE_CURRENT_TASK_SLOT;
    task->ownerSlot = BATTLE_TASK_FREE;
    Battle_GetBoneWorldPos(g_BattleLimitGalianBeastActorIndex, g_BattleActorRecords[g_BattleLimitGalianBeastActorIndex].targetBone, &g_BattleLimitGalianBeastSourcePos.posX);
    task = (BattleFxLimitGalianBeastSlot *)BATTLE_NEW_TASK_SLOT(BattleFx_LimitGalianBeastTimelineTask);
    Battle_GetActorMaskCentroid(g_BattleLimitGalianBeastActorMask, &task->baseX);
    task->baseY = 0xFC80;
    task->spreadRadius = 1792;
    task->jitterRange = 448;
}

/*
 * Master timeline task coordinating screen flashes, sounds, and spinning model pair.
 */
// FUNCTION: FF7 0x004aace8
void __cdecl BattleFx_LimitGalianBeastTimelineTask(void)
{
#pragma pack(push, 1)
    /* Locals by stack slot: see FRAME UNION in lib/codegen.h. */
    union {
        unsigned char storage[88];
        PsxMatrix rotMatrix;
        struct { unsigned char pad_to_20[0x20]; BattleFxLimitGalianBeastSlot *beastSlot; };
        struct { unsigned char pad_to_24[0x24]; BattleFxLimitGalianBeastSpin *spinRec; };
        struct { unsigned char pad_to_28[0x28]; VECTOR dirX; };
        struct { unsigned char pad_to_38[0x38]; int spread; };
        struct { unsigned char pad_to_3C[0x3C]; int angle; };
        struct { unsigned char pad_to_40[0x40]; int spinIndex; };
        struct { unsigned char pad_to_44[0x44]; short spawnX; };
        struct { unsigned char pad_to_46[0x46]; short spawnY; };
        struct { unsigned char pad_to_48[0x48]; short spawnZ; };
        struct { unsigned char pad_to_4C[0x4C]; SVECTOR rotX; };
        struct { unsigned char pad_to_54[0x54]; short trailStartValue; };
    } frame;
#pragma pack(pop)

    if (g_BattleIsPaused != 0) {
        return;
    }
    frame.beastSlot = (BattleFxLimitGalianBeastSlot *)BATTLE_CURRENT_TASK_SLOT;
    if (frame.beastSlot->step == 25) {
        Battle_GetBoneWorldPos(g_BattleLimitGalianBeastActorIndex, g_BattleActorRecords[g_BattleLimitGalianBeastActorIndex].altBone, &g_BattleLimitGalianBeastSourcePos.posX);
        frame.angle = rand() % 0x1000;
        frame.rotX.vz = 0;
        frame.rotX.vx = frame.rotX.vz;
        for (frame.spinIndex = 0; frame.spinIndex < 4; frame.spinIndex++) {
            frame.angle = frame.angle + (rand() % 0x200) + 0x200;
            frame.rotX.vy = *(short *)&frame.angle;
            RotMatrixXYZ(&frame.rotX, &frame.rotMatrix);
            TransformVectorToInt32(&frame.rotMatrix, g_BattleLimitGalianBeastForwardVector, &frame.dirX);
            frame.spread = frame.beastSlot->spreadRadius + rand() % (frame.beastSlot->spreadRadius >> 1);
            frame.spawnX = frame.beastSlot->baseX + (frame.spread * frame.dirX.vx >> 12);
            frame.spawnY = frame.beastSlot->baseY + rand() % frame.beastSlot->jitterRange - (frame.beastSlot->jitterRange >> 1);
            frame.spawnZ = frame.beastSlot->baseZ + (frame.spread * frame.dirX.vz >> 12);
            frame.spinRec = (BattleFxLimitGalianBeastSpin *)BATTLE_NEW_TASK_SLOT(BattleFx_LimitGalianBeastSpinningModelPairTask);
            frame.spinRec->position = g_BattleLimitGalianBeastSourcePos.pair;
            frame.spinRec->bobAngle = rand() % 2 << 11;
            frame.spinRec->velX = (frame.spawnX - g_BattleLimitGalianBeastSourcePos.posX) / 6 << 1;
            frame.spinRec->velY = (frame.spawnY - g_BattleLimitGalianBeastSourcePos.posY) / 6;
            frame.spinRec->velZ = (frame.spawnZ - g_BattleLimitGalianBeastSourcePos.posZ) / 6 << 1;
            frame.spinRec->lifetime = rand() % 7 + frame.spinIndex;
            frame.spinRec->angle = rand() % 0x1000;
            frame.spinRec->spinVelocity = rand() % 0x140 + 0x100;
            frame.spinRec->scale = 0x1A00 /* 1.625 */;
            frame.spread = rand() % 1280 + 3328;
            frame.spinRec->scale = (frame.spinRec->scale * frame.spread >> 12) / 20;
            frame.spinRec->scaleVelocity = frame.spinRec->scale * 6;
            frame.spinRec->delayCount = 0;
            frame.spinRec->targetActor = *(short *)&g_BattleLimitGalianBeastPoolCount;
            g_BattleLimitGalianBeastStatePool[g_BattleLimitGalianBeastPoolCount].angleX = rand() % 0x1000;
            g_BattleLimitGalianBeastStatePool[g_BattleLimitGalianBeastPoolCount].angleZ = rand() % 0x1000;
            g_BattleLimitGalianBeastPoolCount++;
        }
        Battle_DispatchSfxOpcodeDirect(SOUND_SFX_PLAY_1, Battle_ComputeScreenPanFromPosition((int *)&g_BattleLimitGalianBeastSourcePos), 0x14D);
    }
    if (frame.beastSlot->step < 8) {
        g_BattleFxTimelineState.channel2 = 0;
        g_BattleFxTimelineState.channel1 = g_BattleFxTimelineState.channel2;
        g_BattleFxTimelineState.red = g_BattleFxTimelineState.channel1;
        frame.trailStartValue = 0;
    } else if (frame.beastSlot->step < 16) {
        frame.trailStartValue = (frame.beastSlot->step - 8) * 384;
    } else if (frame.beastSlot->step < 66) {
        frame.trailStartValue = 0xC00;
    } else {
        frame.trailStartValue = 0xC00 - (frame.beastSlot->step - 0x42) * 384;
    }
    if (frame.beastSlot->step == 62) {
        for (frame.spinIndex = 0; frame.spinIndex < 0xA; frame.spinIndex++) {
            if ((g_BattleLimitGalianBeastActorMask & 1 << frame.spinIndex) != 0) {
                Battle_PostActorHitOrHurtMessage(frame.spinIndex);
            }
        }
    }
    if (frame.beastSlot->step >= 74) {
        frame.trailStartValue = 0;
        frame.beastSlot->ownerSlot = BATTLE_TASK_FREE;
    }
    g_BattleFxTimelineState.startValue = frame.trailStartValue;
    (frame.beastSlot->step)++;
}

/*
 * Task managing spinning animated model pair with scaling and orientation.
 */
// FUNCTION: FF7 0x004ab110
void __cdecl BattleFx_LimitGalianBeastSpinningModelPairTask(void)
{
#pragma pack(push, 1)
    /* Locals by stack slot: see FRAME UNION in lib/codegen.h. */
    union {
        unsigned char storage[140];
        PsxMatrix spinMatrix;
        struct { unsigned char pad_to_20[0x20]; BattleFxGalianBeastSpinPairState *pairState; };
        struct { unsigned char pad_to_28[0x28]; BattleLimitGalianBeastModel *modelRec; };
        struct { unsigned char pad_to_30[0x30]; int sinValue; };
        struct { unsigned char pad_to_34[0x34]; PsxMatrix counterMatrix; };
        struct { unsigned char pad_to_54[0x54]; SVECTOR rotX; };
        struct { unsigned char pad_to_5C[0x5C]; PsxMatrix baseMatrix; };
        struct { unsigned char pad_to_7C[0x7C]; VECTOR scaleX; };
    } frame;
#pragma pack(pop)

    frame.pairState = (BattleFxGalianBeastSpinPairState *)BATTLE_CURRENT_TASK_SLOT;
    if (frame.pairState->count < frame.pairState->countLimit) {
        if (g_BattleIsPaused == 0) {
            (frame.pairState->count)++;
        }
    } else {
        frame.rotX.vx = 0;
        frame.rotX.vy = frame.pairState->spinAngleY;
        frame.rotX.vz = 0;
        RotMatrixXYZ(&frame.rotX, &frame.spinMatrix);
        frame.spinMatrix.t[0] = frame.pairState->posX;
        frame.spinMatrix.t[1] = frame.pairState->posY;
        frame.spinMatrix.t[2] = frame.pairState->posZ;
        frame.rotX.vx = 0;
        frame.rotX.vy = -(frame.pairState->spinAngleY >> 1) - 0x400;
        frame.rotX.vz = 0;
        RotMatrixXYZ(&frame.rotX, &frame.counterMatrix);
        frame.counterMatrix.t[0] = frame.pairState->posX;
        frame.counterMatrix.t[1] = frame.pairState->posY;
        frame.counterMatrix.t[2] = frame.pairState->posZ;
        frame.rotX.vx = g_BattleLimitGalianBeastStatePool[frame.pairState->poolIndex].angleX;
        frame.rotX.vy = 0;
        frame.rotX.vz = g_BattleLimitGalianBeastStatePool[frame.pairState->poolIndex].angleZ;
        RotMatrixXYZ(&frame.rotX, &frame.baseMatrix);
        ConcatMatrixInPlace(&frame.baseMatrix, &frame.spinMatrix);
        ConcatMatrixInPlace(&frame.baseMatrix, &frame.counterMatrix);
        frame.scaleX.vz = frame.pairState->scale;
        frame.scaleX.vy = frame.scaleX.vz;
        frame.scaleX.vx = frame.scaleX.vy;
        ScaleMatrix(&frame.spinMatrix, &frame.scaleX);
        frame.scaleX.vz = frame.pairState->scale / 3 << 1;
        frame.scaleX.vy = frame.scaleX.vz;
        frame.scaleX.vx = frame.scaleX.vy;
        ScaleMatrix(&frame.counterMatrix, &frame.scaleX);
        MultiplyMatrix(&g_BattleCameraTransform, &frame.spinMatrix, &frame.spinMatrix);
        SetRotMatrix(&frame.spinMatrix);
        SetTransMatrix(&frame.spinMatrix);
        RefreshGlobalTransformState();
        frame.modelRec = (BattleLimitGalianBeastModel *)Gfx_GetPsxScratchpadPtr(0);
        frame.modelRec->meshData = (int)&g_BattleLimitGalianBeastMeshBlob;
        frame.modelRec->drawList = g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED;
        frame.modelRec->otShift = 0xC;
        frame.modelRec->renderState = Gfx_GetPsxPacketScratchPtr();
        if (frame.pairState->phase >= 20) {
            frame.modelRec->baseColorB = 0x80;
            frame.modelRec->baseColorG = 0x80;
            frame.modelRec->baseColorR = 0x80;
            frame.modelRec->colorR = 0xC0;
            frame.modelRec->colorB = 0x40;
            frame.modelRec->colorG = 0x40;
            frame.modelRec->shade = (frame.pairState->phase - 0x14) * 186;
            if (frame.pairState->phase >= 26) {
                frame.modelRec->fadeWeight = frame.pairState->phase - 26 << 8;
            } else {
                frame.modelRec->fadeWeight = 0;
            }
        } else {
            frame.modelRec->baseColorB = 0x80;
            frame.modelRec->baseColorG = 0x80;
            frame.modelRec->baseColorR = 0x80;
            frame.modelRec->fadeWeight = 0;
            frame.modelRec->shade = 0;
        }
        Gfx_SetPsxPrimQuadState(9, 1, (GfxPsxSpriteQuadState *)(Gfx_ModelTableGetSpriteObject(0, g_BattleLimitGalianBeastResources)));
        g_BattleFxActiveDrawListPtr = BattleFx_LimitGalianBeastDrawPsxMesh(frame.modelRec);
        MultiplyMatrix(&g_BattleCameraTransform, &frame.counterMatrix, &frame.counterMatrix);
        SetRotMatrix(&frame.counterMatrix);
        SetTransMatrix(&frame.counterMatrix);
        RefreshGlobalTransformState();
        if (frame.pairState->phase >= 20) {
            frame.modelRec->baseColorB = 0x60;
            frame.modelRec->baseColorG = 0x60;
            frame.modelRec->baseColorR = 0x60;
            frame.modelRec->colorR = 0x50;
            frame.modelRec->colorB = 0x28;
            frame.modelRec->colorG = 0x28;
        }
        g_BattleFxActiveDrawListPtr = BattleFx_LimitGalianBeastDrawPsxMesh(frame.modelRec);
        if (frame.pairState->phase >= 42) {
            frame.pairState->ownerSlot = BATTLE_TASK_FREE;
        }
        if (g_BattleIsPaused != 0) {
            return;
        }
        frame.pairState->spinAngleY += frame.pairState->spinRateY;
        if (frame.pairState->phase < 6) {
            frame.pairState->posX += frame.pairState->velocityX;
            frame.pairState->posY += frame.pairState->velocityY;
            frame.pairState->posZ += frame.pairState->velocityZ;
            frame.pairState->velocityX -= (short)(frame.pairState->velocityX >> 2);
            frame.pairState->velocityZ -= (short)(frame.pairState->velocityZ >> 2);
        } else if (frame.pairState->phase < 20) {
            frame.sinValue = SinFixed(frame.pairState->angle);
            frame.pairState->angle += (short)(rand() % 0x2C + 0x96);
            frame.pairState->posY += (short)(frame.sinValue * 0x50 >> 12);
        } else {
            frame.pairState->spinRateY -= (short)(frame.pairState->spinRateY >> 3);
            frame.pairState->scale += frame.pairState->scaleRate;
            frame.pairState->scaleRate -= (short)(frame.pairState->scaleRate / 5);
            if (frame.pairState->scaleRate < 0) {
                frame.pairState->scaleRate = 0;
            }
        }
        if (frame.pairState->phase == 0x14 && g_BattleLimitGalianBeastSoundPlayed == 0) {
            Battle_DispatchSfxOpcodeDirect(SOUND_SFX_PLAY_1, Battle_ComputePanForEntity(g_BattleLimitGalianBeastActorMask), 0x175);
            g_BattleLimitGalianBeastSoundPlayed = 1;
        }
        (frame.pairState->phase)++;
    }
}

/*
 * Extracts vertex and polygon streams and dispatches textured triangle rendering.
 */
// FUNCTION: FF7 0x004ab688
int __cdecl BattleFx_LimitGalianBeastDrawPsxMesh(BattleLimitGalianBeastModel *meshDesc)
{
    int *polyStream;
    char *vertexStream;

    vertexStream = (char *)(meshDesc->meshData + 4);
    polyStream = (int *)(vertexStream + *(int *)meshDesc->meshData);
    meshDesc->flagMask = *polyStream & 0xFFFF0000;
    polyStream = (int *)BattleFx_LimitGalianBeastDrawPsxTexturedTriangles(meshDesc, vertexStream, polyStream);
    return meshDesc->renderState;
}

/*
 * Transforms vertices and submits textured PSX triangles to the render queue.
 */
// FUNCTION: FF7 0x004ab6d7
int __cdecl BattleFx_LimitGalianBeastDrawPsxTexturedTriangles(BattleLimitGalianBeastModel *meshDesc, char *vertList, int *triList)
{
    int otShift;
    int unusedSpace; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    BattleFxTexturedTriRecord *triPtr;
    BattleFxGalianBeastTexturedTriPrim *primitive;
    int triCnt;
    int unusedWord[2]; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    int i;

    triCnt = *triList & 0xFFFF;
    otShift = 0xE - meshDesc->otShift;
    triPtr = (BattleFxTexturedTriRecord *)(triList + 1);
    primitive = (BattleFxGalianBeastTexturedTriPrim *)meshDesc->renderState;
    for (i = 0; i < triCnt; i++, triPtr++) {
        meshDesc->vertex0 = *(Int64Pair *)(vertList + triPtr->vertexOffset0);
        meshDesc->vertex1 = *(Int64Pair *)(vertList + triPtr->vertexOffset1);
        meshDesc->vertex2 = *(Int64Pair *)(vertList + triPtr->vertexOffset2);
        StoreDeferredDrawArgs(&meshDesc->vertex0, &meshDesc->vertex1, &meshDesc->vertex2);
        ApplyDeferredDrawArgs();
        primitive->tag = primitive->tag & 0xFFFFFF | 0x7000000;
        primitive->flags = triPtr->uv1 | meshDesc->flagMask;
        primitive->uv0Clut = triPtr->uv0Clut;
        Gfx_PsxStoreClearFlag(&meshDesc->flags);
        if ((meshDesc->flags & 0x60000) != 0) {
            continue;
        }
        primitive->uv2 = triPtr->uv2;
        Gfx_PsxStoreFrontFacing(&meshDesc->frontFacing);
        if (meshDesc->frontFacing > 0) {
            Gfx_ReadTransformOrderingDepth2(&meshDesc->orderingDepth);
            SetDrawColorRGB(*(unsigned char *)&meshDesc->colorR, *(unsigned char *)&meshDesc->colorG, *(unsigned char *)&meshDesc->colorB);
            Gfx_ShadePsxVertexColor((CVECTOR *)&meshDesc->baseColorR, meshDesc->shade, (CVECTOR *)&meshDesc->shadedColor);
            if (meshDesc->fadeWeight != 0) {
                SetDrawColorRGB(0, 0, 0);
                Gfx_ShadePsxVertexColor((CVECTOR *)&meshDesc->shadedColor, meshDesc->fadeWeight, (CVECTOR *)&primitive->colorCmd);
                primitive->command = 0x26;
            } else {
                primitive->colorCmd = meshDesc->shadedColor;
                primitive->command = 0x26;
            }
            Gfx_DrawPsxPrimitive(primitive);
        }
    }
    meshDesc->renderState = (int)primitive;
    return (int)triPtr;
}
} /* extern "C" */
