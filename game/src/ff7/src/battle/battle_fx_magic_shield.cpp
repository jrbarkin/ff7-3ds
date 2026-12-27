// src/ff7/src/battle/battle_fx_magic_shield.cpp
/* Magic Effect [51]: Shield (Japanese: シールド, dev tag: "MAGIC/SEALD" / Seald) */
// Original: unknown (no retail __FILE__ path names this TU)
// Contents: Seald magic effect: spins and scales models over computed face velocities and draws PSX
//   textured triangles from data blocks.

/* C++ TU (retail .cpp); extern "C" keeps C symbol linkage. */
#include "lib/enums/sound.h"
#include "ff7/api/battle.h"
#include "ff7/battle_tasks.h"
#include "lib/api/graphics.h"
#include "ff7/api/menu.h"
#include "ff7/types/battle.h"
#include "lib/codegen.h"
#include "ff7/types/battle_magic.h"
#include "lib/types/graphics.h"
#include "ff7/camera_script.h"
#include <string.h>
#include <stdlib.h>
extern "C" {

struct GfxPsxSpriteQuadState;
struct BattleFxModelDraw;

// clang-format off
// GLOBAL: FF7 0x008a11c8
unsigned int g_BattleMagicShieldResourceDefs[20] EXE_DATA = {0, (unsigned int)((char *)&g_BattleMagicShieldModelMeshBlob + 0x1224), 0x00000000, 0x00000000, 0x00000000, 0, (unsigned int)&g_BattleMagicShieldResNameTimRsd, 0x00000000, 0x00000000, 0x00000000, 0, (unsigned int)((char *)&g_BattleMagicShieldResNameTimRsd + 0xc), 0x00000000, 0x00000000, 0x00000000, 0, (unsigned int)&g_BattleMagicShieldResNameRsd2, 0x00000000, 0x00000000, 0x00000000};
// GLOBAL: FF7 0x008a1218
unsigned char g_BattleMagicShieldModelMeshBlob[4654] EXE_DATA;
// GLOBAL: FF7 0x008a2448
unsigned char g_BattleMagicShieldResNameTimRsd[22] =
    "SEALD.TIM\0\0\0"
    "SEALD.rsd";
// GLOBAL: FF7 0x008a2460
unsigned char g_BattleMagicShieldResNameRsd2[11] = "SEALD2.rsd";
// GLOBAL: FF7 0x00b61ae8
int g_BattleMagicShieldTargetActor = 0;
unsigned char g_bssPad_00b61aec[4] = {0};
unsigned char g_bssPad_00b61af0[8] = {0};
// GLOBAL: FF7 0x00b61af8
unsigned char g_BattleMagicShieldMotionData[16] = {0};
unsigned char g_bssPad_00b61b08[6120] = {0};
// GLOBAL: FF7 0x00b632f0
struct GfxTableCursor *g_BattleMagicShieldLoadedResTable = 0;
unsigned char g_bssPad_00b632f4[4] = {0};
// clang-format on

#pragma intrinsic(memset)
#pragma intrinsic(memcpy)


/*
 * When the engine context exists and g_BattleMagicShieldLoadedResTable is empty, builds magic/seald with a default-
 * duration record and creates resource type 4 using g_BattleMagicShieldResourceDefs.
 */
// FUNCTION: FF7 0x00532b10
void __cdecl BattleFx_MagicLoadResShield(void)
{
    GfxModelTableBank *ownerHandle;
    GfxResourceRequest recordBuf;
    int kind;
    char resourceName[200];
    GfxResourceRequest *pRequest;
    int sealdDefs;

    if (g_pBattle3dScene != 0 && g_BattleMagicShieldLoadedResTable == 0) {
        kind = 4;
        sealdDefs = (int)&g_BattleMagicShieldResourceDefs;
        ownerHandle = (GfxModelTableBank *)(g_pBattle3dScene->modelTableBank);
        pRequest = &recordBuf;
        Gfx_InitResourceRequest(pRequest);
        pRequest->groupTag = 0;
        // STRING: FF7 0x008a246c
        pRequest->resourcePath = BattleFx_BuildResourcePath("magic/seald", resourceName);
        Gfx_LoadModelTableIfAbsent(kind, sealdDefs, pRequest, &g_BattleMagicShieldLoadedResTable, ownerHandle);
    }
}

/*
 * Entry point for the Seald magic effect: calls BattleFx_MagicLoadResShield, then forwards both
 * arguments to BattleFx_MagicBeginShield.
 */
// FUNCTION: FF7 0x00532ba0
void __cdecl BattleFx_MagicEnterShield(int targetMask, int actorIdx)
{
    BattleFx_MagicLoadResShield();
    BattleFx_MagicBeginShield(targetMask, actorIdx);
}

/*
 * Allocates BattleFx_SelectDrawListBuffer and stores its slot address, records the first set bit
 * among the low ten bits of targetMask if one exists, allocates BattleFx_MagicShieldSetupTask, and dispatches opcode 0x20
 * with targetMask entity pan and sound 0x16D.
 */
// FUNCTION: FF7 0x00532bba
void __cdecl BattleFx_MagicBeginShield(int targetMask, int actorIdx)
{
    int bitIdx, count;

    *(int *)&g_BattleFxDrawListBufferTaskSlotPtr = (int)BATTLE_NEW_TASK_SLOT(BattleFx_SelectDrawListBuffer);
    bitIdx = 0;
    count = 0;
    for (; bitIdx < 0xA; bitIdx++) {
        if ((targetMask & 1 << bitIdx) != 0) {
            count++;
            if (count == 1) {
                g_BattleMagicShieldTargetActor = bitIdx;
            }
        }
    }
    Battle_AllocateResourceSlot(BattleFx_MagicShieldSetupTask);
    Battle_DispatchSfxOpcodeDirect(SOUND_SFX_PLAY_1, Battle_ComputePanForEntity(targetMask), 0x16D);
}

// Retires the current slot and allocates a replacement that runs BattleFx_MagicShieldTimelineTask.
// The replacement's pos is the world position of g_BattleMagicShieldTargetActor's targetBone. Its
// scaledModelScale and tumblingModelScale come from that actor's radius plus 0x120, clamped to 0x76C:
// scaledModelScale = (v << 12) / 1000 and, after adding 0x240, tumblingModelScale = (v << 12) / 0x1A9.
// Finally the scratch block's dataBlock is set to g_BattleMagicShieldModelMeshBlob and passed to
// BattleFx_MagicShieldComputeFaceVelocitiesFromBlock.
// FUNCTION: FF7 0x00532c56
void __cdecl BattleFx_MagicShieldSetupTask(void)
{
    BattleMagicShieldTaskSlot *task;
    int size;
    BattleFxMagicShieldFace *face;

    task = (BattleMagicShieldTaskSlot *)BATTLE_CURRENT_TASK_SLOT;
    task->ownerSlot = -1;
    task = (BattleMagicShieldTaskSlot *)BATTLE_NEW_TASK_SLOT(BattleFx_MagicShieldTimelineTask);
    Battle_GetBoneWorldPos(g_BattleMagicShieldTargetActor, g_BattleActorRecords[g_BattleMagicShieldTargetActor].targetBone, task->pos);
    size = g_BattleActorRecords[g_BattleMagicShieldTargetActor].radius + 288;
    if (size > 1900) {
        size = 1900;
    }
    task->scaledModelScale = (size << 12) / 1000;
    size = size + 576;
    task->tumblingModelScale = (size << 12) / 425;
    face = (BattleFxMagicShieldFace *)Gfx_GetPsxScratchpadPtr(0);
    face->dataBlock = (int)&g_BattleMagicShieldModelMeshBlob;
    BattleFx_MagicShieldComputeFaceVelocitiesFromBlock((BattleFxMagicShieldFace *)face);
}

/*
 * Takes the vertex base (dataBlock + 4) and the face list header that follows the vertices, resets
 * faceIndex, and computes the face velocities from them.
 */
// FUNCTION: FF7 0x00532d42
void __cdecl BattleFx_MagicShieldComputeFaceVelocitiesFromBlock(BattleFxMagicShieldFace *face)
{
    BattleMagicShieldFaceList *listHeader;
    int vertexBase;

    vertexBase = face->dataBlock + 4;
    listHeader = (BattleMagicShieldFaceList *)(vertexBase + *(int *)face->dataBlock);
    face->faceIndex = 0;
    listHeader = (BattleMagicShieldFaceList *)BattleFx_MagicShieldComputeFaceVelocities(face, vertexBase, listHeader);
}

/*
 * For each face in the list, derives the face normal from its edges and stores a random outward velocity
 * and a per-frame acceleration in the motion table. Returns the end of the list.
 */
// FUNCTION: FF7 0x00532d85
int __cdecl BattleFx_MagicShieldComputeFaceVelocities(BattleFxMagicShieldFace *face, int vertexBase, struct BattleMagicShieldFaceList *listHeader)
{
    BattleFxShieldVertexOffsets *entIter;
    int q; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    int r; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    Vec3sPacked *neighborB;
    int faceIdx;
    Vec3sPacked *vertex;
    int motionIdx;
    Vec3sPacked *prevVert;
    int velocity;
    int twistRate;
    int currFaceCount;
    int a; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */

    currFaceCount = *(int *)listHeader & 0xFFFF;
    motionIdx = face->faceIndex;
    entIter = (BattleFxShieldVertexOffsets *)((char *)listHeader + 4);
    for (faceIdx = 0; faceIdx < currFaceCount; faceIdx++) {
        neighborB = (Vec3sPacked *)(vertexBase + entIter->neighborOffset);
        vertex = (Vec3sPacked *)(vertexBase + entIter->vertexOffset);
        prevVert = (Vec3sPacked *)(vertexBase + entIter->prevVertexOffset);
        face->edgeFromPrevX = vertex->vx - prevVert->vx;
        face->edgeFromPrevY = vertex->vy - prevVert->vy;
        face->edgeFromPrevZ = vertex->vz - prevVert->vz;
        face->edgeToNextX = neighborB->vx - vertex->vx;
        face->edgeToNextY = neighborB->vy - vertex->vy;
        face->edgeToNextZ = neighborB->vz - vertex->vz;
        velocity = rand() % 4000 + 1000;
        twistRate = velocity / 12;
        CrossProductFixed12((VECTOR *)&face->edgeFromPrevX, (VECTOR *)&face->edgeToNextX, (VECTOR *)&face->normalX);
        NormalizeVectorFixed(&face->normalX, &face->normalX);
        if (faceIdx < 128) {
            face->normalX = -face->normalX;
            face->normalY = -face->normalY;
            face->normalZ = -face->normalZ;
        }
        ((MagicShieldFaceMotion *)&g_BattleMagicShieldMotionData)[motionIdx].velocityX = face->normalX * velocity >> 12;
        ((MagicShieldFaceMotion *)&g_BattleMagicShieldMotionData)[motionIdx].velocityY = face->normalY * velocity >> 12;
        ((MagicShieldFaceMotion *)&g_BattleMagicShieldMotionData)[motionIdx].velocityZ = face->normalZ * velocity >> 12;
        ((MagicShieldFaceMotion *)&g_BattleMagicShieldMotionData)[motionIdx].accelX = face->normalX * twistRate >> 12;
        ((MagicShieldFaceMotion *)&g_BattleMagicShieldMotionData)[motionIdx].accelY = face->normalY * twistRate >> 12;
        ((MagicShieldFaceMotion *)&g_BattleMagicShieldMotionData)[motionIdx].accelZ = face->normalZ * twistRate >> 12;
        motionIdx++;
        entIter++;
    }
    face->faceIndex = motionIdx;
    return (int)entIter;
}

/*
 * Timeline of the Seald effect: spawns the scaled model at step 1, flashes the screen at steps 14 and 16,
 * spawns the tumbling model at step 15, allocates a record for the target at step 32 and retires at step 44.
 */
// FUNCTION: FF7 0x00533005
void __cdecl BattleFx_MagicShieldTimelineTask(void)
{
    BattleFxMagicShieldParticleState *pChild;
    BattleFxShieldTaskSlot *task;

    task = (BattleFxShieldTaskSlot *)BATTLE_CURRENT_TASK_SLOT;
    if (g_BattleIsPaused != 0) {
        return;
    }
    if (task->step == 1) {
        pChild = (BattleFxMagicShieldParticleState *)BATTLE_NEW_TASK_SLOT(BattleFx_MagicShieldScaledModelTask);
        pChild->pos = task->pos;
        pChild->scale = task->modelScale;
    }
    if (task->step == 14) {
        BattleFx_StartScreenFlashRamp(1);
    }
    if (task->step == 16) {
        BattleFx_FadeOutScreenFlashRamp(3);
    }
    if (task->step == 15) {
        pChild = (BattleFxMagicShieldParticleState *)BATTLE_NEW_TASK_SLOT(BattleFx_MagicShieldTumblingModelTask);
        pChild->pos = task->pos;
        pChild->angleX = 0;
        pChild->angleStepX = (rand() % 16) + 42;
        pChild->angleY = 0x10;
        pChild->angleStepY = (rand() % 8) + 8;
        pChild->angleZ = 4;
        pChild->angleStepZ = rand() % 24 + 32;
        pChild->scale = task->tumbleScale;
    }
    if (task->step == 32) {
        Battle_PostActorHitOrHurtMessage(g_BattleMagicShieldTargetActor);
    }
    if (task->step >= 44) {
        task->ownerSlot = BATTLE_TASK_FREE;
    }
    (task->step)++;
}

/*
 * Draws the tumbling Seald model for 24 frames, rotating by the slot's per-axis velocities and fading
 * in from frame 12.
 */
// FUNCTION: FF7 0x00533199
void __cdecl BattleFx_MagicShieldTumblingModelTask(void)
{
#pragma pack(push, 1)
    /* Locals by stack slot: see FRAME UNION in lib/codegen.h. */
    union {
        unsigned char storage[64];
        SVECTOR angleX;
        struct { unsigned char pad_to_8[0x8]; BattleFxShieldTumblingModelSlot *tumbleSlot; };
        struct { unsigned char pad_to_C[0xC]; PsxMatrix rotMatrix; };
        struct { unsigned char pad_to_2C[0x2C]; BattleFxModelDraw *drawItem; };
        struct { unsigned char pad_to_30[0x30]; VECTOR tmpScaleX; };
    } frame;
#pragma pack(pop)

    frame.tumbleSlot = (BattleFxShieldTumblingModelSlot *)BATTLE_CURRENT_TASK_SLOT;
    frame.angleX.vx = frame.tumbleSlot->positionA;
    frame.angleX.vy = frame.tumbleSlot->positionB;
    frame.angleX.vz = frame.tumbleSlot->positionC;
    RotMatrixXYZ(&frame.angleX, &frame.rotMatrix);
    frame.rotMatrix.t[0] = frame.tumbleSlot->posX;
    frame.rotMatrix.t[1] = frame.tumbleSlot->posY;
    frame.rotMatrix.t[2] = frame.tumbleSlot->posZ;
    frame.tmpScaleX.vz = frame.tumbleSlot->scale;
    frame.tmpScaleX.vy = frame.tmpScaleX.vz;
    frame.tmpScaleX.vx = frame.tmpScaleX.vy;
    ScaleMatrix(&frame.rotMatrix, &frame.tmpScaleX);
    MultiplyMatrix(&g_BattleCameraTransform, &frame.rotMatrix, &frame.rotMatrix);
    SetRotMatrix(&frame.rotMatrix);
    SetTransMatrix(&frame.rotMatrix);
    frame.drawItem = (BattleFxModelDraw *)Gfx_GetPsxScratchpadPtr(0);
    frame.drawItem->modelGroup = Gfx_ModelTableGetRenderObject(3, g_BattleMagicShieldLoadedResTable);
    frame.drawItem->flags = 0x88;
    frame.drawItem->uvScroll = 0;
    frame.drawItem->fadeLevel = 0;
    frame.drawItem->stateFlags = 0;
    frame.drawItem->texturePageBits = 0;
    if (frame.tumbleSlot->frameCounter >= 12) {
        frame.drawItem->fadeLevel = (frame.tumbleSlot->frameCounter - 12) * 341;
    }
    SetDrawColorRGB(0, 0, 0);
    g_BattleFxActiveDrawListPtr = BattleFx_SubmitModelDraw((BattleFxModelDraw *)frame.drawItem, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleFxActiveDrawListPtr);
    if (frame.tumbleSlot->frameCounter >= 24) {
        frame.tumbleSlot->ownerSlot = BATTLE_TASK_FREE;
    }
    if (g_BattleIsPaused != 0) {
        return;
    }
    frame.tumbleSlot->positionA += frame.tumbleSlot->velocityA;
    frame.tumbleSlot->positionB += frame.tumbleSlot->velocityB;
    frame.tumbleSlot->positionC += frame.tumbleSlot->velocityC;
    (frame.tumbleSlot->frameCounter)++;
}

/*
 * Draws the scaled Seald model; before frame 12 it draws the mesh as PSX textured triangles instead.
 * Retires at frame 14.
 */
// FUNCTION: FF7 0x00533370
void __cdecl BattleFx_MagicShieldScaledModelTask(void)
{
#pragma pack(push, 1)
    /* Locals by stack slot: see FRAME UNION in lib/codegen.h. */
    union {
        unsigned char storage[76];
        SVECTOR angleX;
        struct { unsigned char pad_to_8[0x8]; BattleFxBlasterForwardBurstSlot *scaledSlot; };
        struct { unsigned char pad_to_14[0x14]; BattleFxShieldTriangleBlock *triangleBlock; };
        struct { unsigned char pad_to_18[0x18]; PsxMatrix rotMatrix; };
        struct { unsigned char pad_to_38[0x38]; BattleFxModelDraw *drawItem; };
        struct { unsigned char pad_to_3C[0x3C]; VECTOR tmpScaleX; };
    } frame;
#pragma pack(pop)

    frame.scaledSlot = (BattleFxBlasterForwardBurstSlot *)BATTLE_CURRENT_TASK_SLOT;
    frame.angleX.vx = 0;
    frame.angleX.vy = 0;
    frame.angleX.vz = 0;
    RotMatrixXYZ(&frame.angleX, &frame.rotMatrix);
    frame.rotMatrix.t[0] = frame.scaledSlot->posX;
    frame.rotMatrix.t[1] = frame.scaledSlot->posY;
    frame.rotMatrix.t[2] = frame.scaledSlot->posZ;
    frame.tmpScaleX.vz = frame.scaledSlot->extent;
    frame.tmpScaleX.vy = frame.tmpScaleX.vz;
    frame.tmpScaleX.vx = frame.tmpScaleX.vy;
    ScaleMatrix(&frame.rotMatrix, &frame.tmpScaleX);
    MultiplyMatrix(&g_BattleCameraTransform, &frame.rotMatrix, &frame.rotMatrix);
    SetRotMatrix(&frame.rotMatrix);
    SetTransMatrix(&frame.rotMatrix);
    if (frame.scaledSlot->frameCounter >= 12) {
        frame.drawItem = (BattleFxModelDraw *)Gfx_GetPsxScratchpadPtr(0);
        frame.drawItem->modelGroup = Gfx_ModelTableGetRenderObject(2, g_BattleMagicShieldLoadedResTable);
        frame.drawItem->flags = 8;
        frame.drawItem->uvScroll = 0;
        frame.drawItem->fadeLevel = 128;
        frame.drawItem->stateFlags = 0x20;
        frame.drawItem->texturePageBits = 0;
        g_BattleFxActiveDrawListPtr = BattleFx_SubmitModelDraw((BattleFxModelDraw *)frame.drawItem, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleFxActiveDrawListPtr);
    } else {
        RefreshGlobalTransformState();
        Gfx_SetPsxPrimQuadState(9, 1, (GfxPsxSpriteQuadState *)(Gfx_ModelTableGetSpriteObject(0, g_BattleMagicShieldLoadedResTable)));
        Gfx_SetPsxPrimQuadState(0xB, 1, (GfxPsxSpriteQuadState *)(Gfx_ModelTableGetSpriteObject(1, g_BattleMagicShieldLoadedResTable)));
        frame.triangleBlock = (BattleFxShieldTriangleBlock *)Gfx_GetPsxScratchpadPtr(0);
        frame.triangleBlock->blockPtr = (int)&g_BattleMagicShieldModelMeshBlob;
        frame.triangleBlock->orderingTableSlot = g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED;
        frame.triangleBlock->countdown = 12;
        frame.triangleBlock->renderStateBlock = Gfx_GetPsxPacketScratchPtr();
        g_BattleFxActiveDrawListPtr = BattleFx_MagicShieldDrawPsxTexturedTrianglesFromBlock((BattleFxShieldTriangleBlock *)frame.triangleBlock, frame.scaledSlot->frameCounter);
    }
    if (frame.scaledSlot->frameCounter >= 14) {
        frame.scaledSlot->ownerSlot = BATTLE_TASK_FREE;
    }
    if (g_BattleIsPaused != 0) {
        return;
    }
    (frame.scaledSlot->frameCounter)++;
}

// Locates the list header, which lies after the vertices at blockPtr + 4. It stores that header's
// high-word mask, unshifted, in flags and clears frameNumber. It then calls
// BattleFx_MagicShieldDrawPsxTexturedTriangles with the block, the vertex base, the header and the
// extra argument, and returns renderStateBlock.
// FUNCTION: FF7 0x0053356c
int __cdecl BattleFx_MagicShieldDrawPsxTexturedTrianglesFromBlock(BattleFxShieldTriangleBlock *block, int extra)
{
    int listHeader, vertexBase;

    vertexBase = block->blockPtr + 4;
    listHeader = vertexBase + *(int *)block->blockPtr;
    block->flags = *(int *)listHeader & 0xFFFF0000;
    block->frameNumber = 0;
    listHeader = BattleFx_MagicShieldDrawPsxTexturedTriangles(block, vertexBase, listHeader, extra);
    return block->renderStateBlock;
}

/*
 * Draws each textured triangle of the list, moving its three vertices by that face's motion velocity.
 */
// FUNCTION: FF7 0x005335c9
int __cdecl BattleFx_MagicShieldDrawPsxTexturedTriangles(BattleFxShieldTriangleBlock *block, int vertices, int records, int fadeLevel)
{
    int auxColor;
    int recordPtr;
    int velX;
    BattleFxShieldTexturedTriPrim *stepPrim;
    int srcDeltaY;
    int dz4;
    int triSlot;
    int frameNumber;
    int x; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    int y; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    int numTris;
    int a;

    numTris = *(int *)records & 0xFFFF;
    frameNumber = block->frameNumber;
    a = 0xE - block->countdown;
    if (fadeLevel < 8) {
        auxColor = fadeLevel * 986895;
        auxColor |= 0x26000000;
    } else {
        auxColor = 0x26808080;
    }
    recordPtr = records + 4;
    stepPrim = (BattleFxShieldTexturedTriPrim *)block->renderStateBlock;
    for (triSlot = 0; triSlot < numTris; triSlot++, frameNumber++, recordPtr += 0x10) {
        *(Int64Pair *)&block->vertex0X = *(Int64Pair *)((char *)vertices + ((BattleFxShieldTexturedTriRecord *)recordPtr)->vertexOffset0);
        *(Int64Pair *)&block->vertex1X = *(Int64Pair *)((char *)vertices + ((BattleFxShieldTexturedTriRecord *)recordPtr)->vertexOffset1);
        *(Int64Pair *)&block->vertex2X = *(Int64Pair *)((char *)vertices + ((BattleFxShieldTexturedTriRecord *)recordPtr)->vertexOffset2);
        velX = ((MagicShieldFaceMotion *)&g_BattleMagicShieldMotionData)[frameNumber].velocityX;
        srcDeltaY = ((MagicShieldFaceMotion *)&g_BattleMagicShieldMotionData)[frameNumber].velocityY;
        dz4 = ((MagicShieldFaceMotion *)&g_BattleMagicShieldMotionData)[frameNumber].velocityZ;
        if (g_BattleIsPaused == 0) {
            ((MagicShieldFaceMotion *)&g_BattleMagicShieldMotionData)[frameNumber].velocityX -= ((MagicShieldFaceMotion *)&g_BattleMagicShieldMotionData)[frameNumber].accelX;
            ((MagicShieldFaceMotion *)&g_BattleMagicShieldMotionData)[frameNumber].velocityY -= ((MagicShieldFaceMotion *)&g_BattleMagicShieldMotionData)[frameNumber].accelY;
            ((MagicShieldFaceMotion *)&g_BattleMagicShieldMotionData)[frameNumber].velocityZ -= ((MagicShieldFaceMotion *)&g_BattleMagicShieldMotionData)[frameNumber].accelZ;
        }
        block->vertex0X += velX;
        block->vertex0Y += srcDeltaY;
        block->vertex0Z += dz4;
        block->vertex1X += velX;
        block->vertex1Y += srcDeltaY;
        block->vertex1Z += dz4;
        block->vertex2X += velX;
        block->vertex2Y += srcDeltaY;
        block->vertex2Z += dz4;
        StoreDeferredDrawArgs(&block->vertex0X, &block->vertex1X, &block->vertex2X);
        ApplyDeferredDrawArgs();
        stepPrim->tag = stepPrim->tag & 0xFFFFFF | 0x7000000;
        *(char *)((char *)stepPrim + 7) = 0x24;
        stepPrim->color = auxColor;
        stepPrim->flags = ((BattleFxShieldTexturedTriRecord *)recordPtr)->flags | block->flags;
        stepPrim->color0 = ((BattleFxShieldTexturedTriRecord *)recordPtr)->color0;
        stepPrim->color1 = ((BattleFxShieldTexturedTriRecord *)recordPtr)->color1;
        Gfx_PsxStoreFrontFacing(&block->frontFacing);
        Gfx_ReadTransformOrderingDepth2(&block->orderingDepth);
        Gfx_DrawPsxPrimitive(stepPrim);
    }
    block->frameNumber = frameNumber;
    block->renderStateBlock = (int)stepPrim;
    return recordPtr;
}
} /* extern "C" */
