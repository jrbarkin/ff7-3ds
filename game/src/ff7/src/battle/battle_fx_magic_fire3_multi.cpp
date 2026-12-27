// src/ff7/src/battle/battle_fx_magic_fire3_multi.cpp
/* Magic Effect [29 multi-target]: Fire3 Multi-Target (Japanese: ファイガ Firaga, dev tag: "MAGIC/FAIGA3" / Faiga3) */
// Original: unknown (no retail __FILE__ path names this TU)
// Contents: Faiga3 magic effect: fire pillars and an explosion timeline, with growing, flashing and
//   spinning shrinking models and the PSX mesh drawing routines that render them.

/* C++ TU (retail .cpp); extern "C" keeps C symbol linkage. */
#include "lib/enums/sound.h"
#include "ff7/api/battle.h"
#include "ff7/battle_tasks.h"
#include "lib/api/graphics.h"
#include "ff7/api/menu.h"
#include "ff7/types/battle.h"
#include "ff7/types/battle_magic.h"
#include "ff7/camera_script.h"
#include "lib/types/graphics.h"
#include <string.h>
#include <stdlib.h>
#include "lib/codegen.h"
extern "C" {

struct GfxPsxShortVertexSlot;
struct GfxPsxSpriteQuadState;
struct BattleFxModelDraw;
#pragma intrinsic(memset)
#pragma intrinsic(memcpy)

// clang-format off

// GLOBAL: FF7 0x008a9070
unsigned char g_BattleMagicFire3MultiPsxMeshBlob[5084] EXE_DATA;
// GLOBAL: FF7 0x008aa450
unsigned int g_BattleMagicFire3MultiResourceDef[20] EXE_DATA = {0, (unsigned int)&g_BattleMagicFire3MultiTextureNames, 0x00000000, 0x00000000, 0x00000000, 0, (unsigned int)((char *)&g_BattleMagicFire3MultiTextureNames + 0xc), 0x00000000, 0x00000000, 0x00000000, 0, (unsigned int)&g_BattleMagicFire3MultiModelNames, 0x00000000, 0x00000000, 0x00000000, 0, (unsigned int)((char *)&g_BattleMagicFire3MultiModelNames + 0xc), 0x00000000, 0x00000000, 0x00000000};
// GLOBAL: FF7 0x008aa4a0
unsigned char g_BattleMagicFire3MultiTextureNames[23] =
    "EXPL_1.TIM\0\0"
    "EXPL_1.TIM";
// GLOBAL: FF7 0x008aa4b8
unsigned char g_BattleMagicFire3MultiModelNames[24] =
    "LIGHT_1.RSD\0"
    "LIGHT_2.RSD";
// GLOBAL: FF7 0x00ba4a40
int g_BattleMagicFire3MultiTargetMask = 0;
// GLOBAL: FF7 0x00ba4a44
struct GfxTableCursor *g_BattleMagicFire3MultiLoadedRes = 0;
// clang-format on


/*
 * Loads resources for the Faiga3 magic effect when not already loaded.
 */
// FUNCTION: FF7 0x0056d880
void __cdecl BattleFx_MagicLoadResFire3Multi(void)
{
    GfxModelTableBank *sceneBase;
    GfxResourceRequest reqBuffer;
    int kind;
    char pathText[200];
    GfxResourceRequest *pRequest;
    int stepResourceDef;

    if (g_pBattle3dScene != 0 && g_BattleMagicFire3MultiLoadedRes == 0) {
        kind = 4;
        stepResourceDef = (int)&g_BattleMagicFire3MultiResourceDef;
        sceneBase = (GfxModelTableBank *)(g_pBattle3dScene->modelTableBank);
        pRequest = &reqBuffer;
        Gfx_InitResourceRequest(pRequest);
        pRequest->groupTag = 0;
        // STRING: FF7 0x008aa4d0
        pRequest->resourcePath = BattleFx_BuildResourcePath("magic/faiga3", pathText);
        Gfx_LoadModelTableIfAbsent(kind, stepResourceDef, pRequest, &g_BattleMagicFire3MultiLoadedRes, sceneBase);
    }
}

/*
 * Entry point for the Faiga3 magic effect.
 */
// FUNCTION: FF7 0x0056d910
void __cdecl BattleFx_MagicEnterFire3Multi(int targetMask, int actorIdx)
{
    BattleFx_MagicLoadResFire3Multi();
    BattleFx_MagicBeginFire3Multi(targetMask, actorIdx);
}

/*
 * Initializes and begins the Faiga3 magic effect.
 */
// FUNCTION: FF7 0x0056d92a
void __cdecl BattleFx_MagicBeginFire3Multi(int targetMask, int actorIdx)
{
    *(int *)&g_BattleFxDrawListBufferTaskSlotPtr = (int)BATTLE_NEW_TASK_SLOT(BattleFx_SelectDrawListBuffer);
    Battle_AllocateResourceSlot(BattleFx_MagicFire3MultiSetupTask);
    g_BattleMagicFire3MultiTargetMask = targetMask;
    Battle_DispatchSfxOpcodeDirect(SOUND_SFX_PLAY_1, Battle_ComputePanForEntity(targetMask), 0xA9);
}

/*
 * Setup task initializing Faiga3 fire pillars and explosion models.
 */
// FUNCTION: FF7 0x0056d97e
void __cdecl BattleFx_MagicFire3MultiSetupTask(void)
{
    int activeSize, actorIdx, radiusQ12, count, solo;
    BattleFxFire3SetupRecord *timelinePtr;
    BattleFxMagicFire3MultiSetupState *task;

    actorIdx = 0;
    for (count = 0; actorIdx < 10; actorIdx++) {
        if ((g_BattleMagicFire3MultiTargetMask & 1 << actorIdx) != 0) {
            count++;
            if (count == 1) {
                solo = actorIdx;
            }
        }
    }
    task = (BattleFxMagicFire3MultiSetupState *)BATTLE_CURRENT_TASK_SLOT;
    task->ownerSlot = BATTLE_TASK_FREE;
    task = (BattleFxMagicFire3MultiSetupState *)BATTLE_NEW_TASK_SLOT(BattleFx_MagicFire3MultiFlashModelTask);
    count = 2;
    if (count == 1) {
        Battle_GetBoneWorldPos(solo, g_BattleActorRecords[solo].targetBone, (short *)&task->pos);
        activeSize = g_BattleActorRecords[solo].radius + 256;
        if (activeSize > 1900) {
            activeSize = 1900;
        }
    } else {
        Battle_GetActorMaskCentroid(g_BattleMagicFire3MultiTargetMask, (short *)&task->pos);
        task->pos.y = 0xF900;
        activeSize = 1536;
    }
    radiusQ12 = activeSize << 12;
    task->scale = 0x2ABD;
    task->scaleStep = task->scale / 8;
    task->startScale = task->scale;
    task->halfRadius = activeSize >> 1;
    timelinePtr = (BattleFxFire3SetupRecord *)BATTLE_NEW_TASK_SLOT(BattleFx_MagicFire3MultiTimelineTask);
    timelinePtr->pos = task->pos;
    timelinePtr->radius = activeSize;
    timelinePtr = (BattleFxFire3SetupRecord *)BATTLE_NEW_TASK_SLOT(BattleFx_MagicFire3MultiSpawnShrinkingSpinModelsTask);
    timelinePtr->pos = task->pos;
    timelinePtr->radius = activeSize;
    timelinePtr->angle = 0;
    timelinePtr->angleStep = 0x80;
}

/*
 * Timeline task coordinating the fire pillar and explosion stages of Faiga3.
 */
// FUNCTION: FF7 0x0056db52
void __cdecl BattleFx_MagicFire3MultiTimelineTask(void)
{
    short ramp;
    int i, extent;
    BattleFxFire3TaskSlot *selfPtr;
    BattleFxFire3MultiTimelineRecord *child;

    if (g_BattleIsPaused != 0) {
        return;
    }
    selfPtr = (BattleFxFire3TaskSlot *)BATTLE_CURRENT_TASK_SLOT;
    if (selfPtr->step == 32) {
        extent = selfPtr->radius << 12;
        child = (BattleFxFire3MultiTimelineRecord *)BATTLE_NEW_TASK_SLOT(BattleFx_MagicFire3MultiGrowingFadePsxModelTask);
        child->pos = selfPtr->pos;
        child->scale = 0;
        child->speed = (extent / 1300) / 2;
        child = (BattleFxFire3MultiTimelineRecord *)BATTLE_NEW_TASK_SLOT(BattleFx_MagicFire3MultiGrowingFadeModelTask);
        child->pos = selfPtr->pos;
        child->scale = 0;
        child->speed = (extent / 1450) / 2;
    }
    if (selfPtr->step < 8) {
        g_BattleFxTimelineState.red = 0x20;
        g_BattleFxTimelineState.channel2 = 0;
        g_BattleFxTimelineState.channel1 = g_BattleFxTimelineState.channel2;
        ramp = selfPtr->step * 448;
    } else if (selfPtr->step >= 58) {
        ramp = 0xE00 - (selfPtr->step - 0x3A) * 597;
        if (ramp < 0) {
            ramp = 0;
        }
    } else {
        ramp = 0xE00;
    }
    if (selfPtr->step == 57) {
        for (i = 0; i < 10; i++) {
            if ((g_BattleMagicFire3MultiTargetMask & 1 << i) != 0) {
                Battle_PostActorHitOrHurtMessage(i);
            }
        }
    }
    if (selfPtr->step >= 66) {
        ramp = 0;
        g_BattleFxTimelineState.red = ramp;
        selfPtr->ownerSlot = BATTLE_TASK_FREE;
    }
    g_BattleFxTimelineState.startValue = ramp;
    (selfPtr->step)++;
}

/*
 * Task animating a growing and fading PSX model for Faiga3.
 */
// FUNCTION: FF7 0x0056dd32
void __cdecl BattleFx_MagicFire3MultiGrowingFadePsxModelTask(void)
{
    int level, q, r, s, t, u, v;
    BattleFxFire3MultiFadeSlot *slotPtr;
    BattleFxFaigaMeshRecord *recPtr;
    int y, z, a, b, c, d, e, f, g;

    slotPtr = (BattleFxFire3MultiFadeSlot *)BATTLE_CURRENT_TASK_SLOT;
    BattleFx_InstallBillboardMatrix((short *)&slotPtr->pos, (short)slotPtr->value, 0);
    if (slotPtr->step >= 12) {
        level = (slotPtr->step - 0xC) * 341;
    } else {
        level = 0;
    }
    recPtr = (BattleFxFaigaMeshRecord *)Gfx_GetPsxScratchpadPtr(0);
    recPtr->meshBlob = (int)&g_BattleMagicFire3MultiPsxMeshBlob;
    recPtr->drawListHandle = g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED;
    recPtr->scaleShift = 0xC;
    recPtr->renderState = Gfx_GetPsxPacketScratchPtr();
    SetDrawColorRGB(0, 0, 0);
    RefreshGlobalTransformState();
    Gfx_SetPsxPrimQuadState(9, 1, (GfxPsxSpriteQuadState *)(Gfx_ModelTableGetSpriteObject(0, g_BattleMagicFire3MultiLoadedRes)));
    Gfx_SetPsxPrimQuadState(0xB, 1, (GfxPsxSpriteQuadState *)(Gfx_ModelTableGetSpriteObject(1, g_BattleMagicFire3MultiLoadedRes)));
    g_BattleFxActiveDrawListPtr = BattleFx_MagicFire3MultiDrawPsxMesh((BattleFxFaigaMeshRecord *)recPtr, level);
    if (slotPtr->step >= 24) {
        slotPtr->ownerSlot = BATTLE_TASK_FREE;
    }
    if (g_BattleIsPaused != 0) {
        return;
    }
    slotPtr->value += slotPtr->velocity;
    slotPtr->velocity -= (short)(slotPtr->velocity >> 3);
    (slotPtr->step)++;
}

/*
 * Dispatches and renders a PSX polygon mesh for Faiga3.
 */
// FUNCTION: FF7 0x0056de8e
int __cdecl BattleFx_MagicFire3MultiDrawPsxMesh(BattleFxFaigaMeshRecord *mesh, int shadeScale)
{
    int cursor, dataBase;

    dataBase = mesh->meshBlob + 4;
    cursor = dataBase + *(int *)mesh->meshBlob;
    mesh->packedBits = *(int *)cursor & 0xFFFF0000;
    mesh->clearedWord = 0;
    cursor = BattleFx_MagicFire3MultiDrawPsxTexturedTriangles(mesh, dataBase, cursor, shadeScale);
    cursor = BattleFx_MagicFire3MultiDrawPsxTexturedQuads(mesh, dataBase, cursor, shadeScale);
    cursor = BattleFx_MagicFire3MultiDrawPsxGouraudTriangles(mesh, dataBase, cursor, shadeScale);
    cursor = BattleFx_MagicFire3MultiDrawPsxGouraudQuads(mesh, dataBase, cursor, shadeScale);
    return mesh->renderState;
}

/*
 * Renders textured triangle polygons from a PSX mesh packet for Faiga3.
 */
// FUNCTION: FF7 0x0056df3c
int __cdecl BattleFx_MagicFire3MultiDrawPsxTexturedTriangles(BattleFxFaigaMeshRecord *mesh, int vertexBase, int packetCursor, int shadeScale)
{
    int level, pickedShiftAmt;
    BattleFaigaTriangleRecord *triNode;
    BattleFaigaTexturedPrimitive *texOutPtr;
    int triSel, u, v, numTris;

    numTris = *(int *)packetCursor & 0xFFFF;
    pickedShiftAmt = 0xE - mesh->scaleShift;
    triNode = (BattleFaigaTriangleRecord *)(packetCursor + 4);
    texOutPtr = (BattleFaigaTexturedPrimitive *)mesh->renderState;
    for (triSel = 0; triSel < numTris; triSel++, u++, triNode++) {
        mesh->vertices[0] = *(ShadowInt64Pair *)((char *)vertexBase + triNode->vertexOffset0);
        mesh->vertices[1] = *(ShadowInt64Pair *)((char *)vertexBase + triNode->vertexOffset1);
        mesh->vertices[2] = *(ShadowInt64Pair *)((char *)vertexBase + triNode->vertexOffset2);
        StoreDeferredDrawArgs(&mesh->vertices[0], &mesh->vertices[1], &mesh->vertices[2]);
        ApplyDeferredDrawArgs();
        texOutPtr->tag = texOutPtr->tag & 0xFFFFFF | 0x7000000;
        texOutPtr->packedBits = triNode->uv1 | mesh->packedBits;
        texOutPtr->uv0Clut = triNode->uv0Clut;
        texOutPtr->uv2 = triNode->uv2;
        Gfx_PsxStoreFrontFacing((int *)((char *)&mesh->primCount));
        if (mesh->primCount > 0) {
            Gfx_ReadTransformOrderingDepth2((int *)((char *)&mesh->orderingDepth));
            level = triNode->textureIndex & 0xFF;
            mesh->color = level << 0x10 | level << 8 | level;
            Gfx_ShadePsxVertexColor((CVECTOR *)&mesh->color, shadeScale, (CVECTOR *)texOutPtr->rgb);
            texOutPtr->command = 0x26;
            Gfx_DrawPsxPrimitive(texOutPtr);
        }
    }
    mesh->renderState = (int)texOutPtr;
    return (int)triNode;
}

/*
 * Renders textured quad polygons from a PSX mesh packet for Faiga3.
 */
// FUNCTION: FF7 0x0056e0ea
int __cdecl BattleFx_MagicFire3MultiDrawPsxTexturedQuads(BattleFxFaigaMeshRecord *mesh, int vertexBase, int packet, int shade)
{
    int val, scaleShift;
    BattleFxFaigaQuadRecord *quadPtr;
    BattleFxFire3MultiPsxQuad *faigaQuad;
    int currIndex, numberEmitted, v, numQuads;

    numQuads = *(int *)packet & 0xFFFF;
    scaleShift = 0xE - mesh->scaleShift;
    quadPtr = (BattleFxFaigaQuadRecord *)(packet + 4);
    faigaQuad = (BattleFxFire3MultiPsxQuad *)mesh->renderState;
    for (currIndex = 0; currIndex < numQuads; currIndex++, numberEmitted++, quadPtr++) {
        mesh->vertices[0] = *(ShadowInt64Pair *)((char *)vertexBase + quadPtr->vertexOffset0);
        mesh->vertices[1] = *(ShadowInt64Pair *)((char *)vertexBase + quadPtr->vertexOffset1);
        mesh->vertices[2] = *(ShadowInt64Pair *)((char *)vertexBase + quadPtr->vertexOffset2);
        mesh->vertices[3] = *(ShadowInt64Pair *)((char *)vertexBase + quadPtr->vertexOffset3);
        StoreDeferredDrawArgs(&mesh->vertices[0], &mesh->vertices[1], &mesh->vertices[2]);
        ApplyDeferredDrawArgs();
        faigaQuad->tag = faigaQuad->tag & 0xFFFFFF | 0x9000000;
        faigaQuad->flags = quadPtr->flags | mesh->packedBits;
        faigaQuad->uv0Clut = quadPtr->uv0Clut;
        faigaQuad->uv2 = quadPtr->uv2;
        faigaQuad->uv3 = quadPtr->uv3;
        Gfx_PsxStoreFrontFacing((int *)((char *)&mesh->primCount));
        if (mesh->primCount > 0) {
            SetPendingResourceHandle((GfxPsxShortVertexSlot *)&mesh->vertices[3]);
            ApplyPendingResourceHandle();
            Gfx_ReadTransformOrderingDepth2((int *)((char *)&mesh->orderingDepth));
            val = quadPtr->shadeLevel & 0xFF;
            mesh->color = val << 0x10 | val << 8 | val;
            Gfx_ShadePsxVertexColor((CVECTOR *)&mesh->color, shade, (CVECTOR *)faigaQuad->rgb);
            faigaQuad->primCode = 0x2E;
            Gfx_DrawPsxPrimitive(faigaQuad);
        }
    }
    mesh->renderState = (int)faigaQuad;
    return (int)quadPtr;
}

/*
 * Renders Gouraud-shaded triangle polygons from a PSX mesh packet for Faiga3.
 */
// FUNCTION: FF7 0x0056e2d6
int __cdecl BattleFx_MagicFire3MultiDrawPsxGouraudTriangles(BattleFxFaigaMeshRecord *mesh, int vertexBase, int packet, int shade)
{
    int scaleShift;
    BattleFxBrizagShadedTriRecord *cursor;
    BattleFxPsxPolygonPacket *prim;
    int triIndex, drawCount, triCnt;

    triCnt = *(int *)packet;
    scaleShift = 0xE - mesh->scaleShift;
    cursor = (BattleFxBrizagShadedTriRecord *)(packet + 4);
    prim = (BattleFxPsxPolygonPacket *)mesh->renderState;
    for (triIndex = 0; triIndex < triCnt; triIndex++, drawCount++, cursor++) {
        mesh->vertices[0] = *(ShadowInt64Pair *)((char *)vertexBase + cursor->vertexOffset0);
        mesh->vertices[1] = *(ShadowInt64Pair *)((char *)vertexBase + cursor->vertexOffset1);
        mesh->vertices[2] = *(ShadowInt64Pair *)((char *)vertexBase + cursor->vertexOffset2);
        StoreDeferredDrawArgs(&mesh->vertices[0], &mesh->vertices[1], &mesh->vertices[2]);
        ApplyDeferredDrawArgs();
        prim->colorCmd = cursor->color0;
        prim->color1 = cursor->color1;
        prim->color2 = cursor->color2;
        Gfx_PsxStoreFrontFacing((int *)((char *)&mesh->primCount));
        if (mesh->primCount > 0) {
            Gfx_ReadTransformOrderingDepth2((int *)((char *)&mesh->orderingDepth));
            Gfx_ShadePsxTriVertexColors((CVECTOR *)&cursor->color0, (CVECTOR *)&cursor->color1, (CVECTOR *)&cursor->color2, shade, (CVECTOR *)&prim->colorCmd, (CVECTOR *)&prim->color1, (CVECTOR *)&prim->color2);
            prim->tag = prim->tag & 0xFFFFFF | 0x6000000;
            prim->gpuCode = 0x32;
            Gfx_DrawPsxPrimitive(prim);
        }
    }
    mesh->renderState = (int)prim;
    return (int)cursor;
}

/*
 * Renders Gouraud-shaded quad polygons from a PSX mesh packet for Faiga3.
 */
// FUNCTION: FF7 0x0056e468
int __cdecl BattleFx_MagicFire3MultiDrawPsxGouraudQuads(BattleFxFaigaMeshRecord *mesh, int vertexBase, int packet, int shade)
{
    int scaleShift;
    BattleFxFaigaGouraudQuadRecord *cursor;
    BattleFxRubyTentaclesMeshPacket *prim;
    int i, drawCnt, numQuads;

    numQuads = *(int *)packet & 0xFFFF;
    scaleShift = 0xE - mesh->scaleShift;
    cursor = (BattleFxFaigaGouraudQuadRecord *)(packet + 4);
    prim = (BattleFxRubyTentaclesMeshPacket *)mesh->renderState;
    for (i = 0; i < numQuads; i++, drawCnt++, cursor++) {
        mesh->vertices[0] = *(ShadowInt64Pair *)((char *)vertexBase + cursor->vertex0Offset);
        mesh->vertices[1] = *(ShadowInt64Pair *)((char *)vertexBase + cursor->vertex1Offset);
        mesh->vertices[2] = *(ShadowInt64Pair *)((char *)vertexBase + cursor->vertex2Offset);
        mesh->vertices[3] = *(ShadowInt64Pair *)((char *)vertexBase + cursor->vertex3Offset);
        StoreDeferredDrawArgs(&mesh->vertices[0], &mesh->vertices[1], &mesh->vertices[2]);
        ApplyDeferredDrawArgs();
        prim->color0 = cursor->color0;
        prim->color1 = cursor->color1;
        prim->color2 = cursor->color2;
        prim->color3 = cursor->color3;
        Gfx_PsxStoreFrontFacing((int *)((char *)&mesh->primCount));
        if (mesh->primCount > 0) {
            SetPendingResourceHandle((GfxPsxShortVertexSlot *)&mesh->vertices[3]);
            ApplyPendingResourceHandle();
            Gfx_ReadTransformOrderingDepth2((int *)((char *)&mesh->orderingDepth));
            Gfx_ShadePsxTriVertexColors((CVECTOR *)&cursor->color0, (CVECTOR *)&cursor->color1, (CVECTOR *)&cursor->color2, shade, (CVECTOR *)&prim->color0, (CVECTOR *)&prim->color1, (CVECTOR *)&prim->color2);
            Gfx_ShadePsxVertexColor((CVECTOR *)&cursor->color3, shade, (CVECTOR *)&prim->color3);
            prim->tag = prim->tag & 0xFFFFFF | 0x8000000;
            prim->gpuCode = 0x3A;
            Gfx_DrawPsxPrimitive(prim);
        }
    }
    mesh->renderState = (int)prim;
    return (int)cursor;
}

/*
 * Task animating a growing and fading 3D model for Faiga3.
 */
// FUNCTION: FF7 0x0056e65a
void __cdecl BattleFx_MagicFire3MultiGrowingFadeModelTask(void)
{
#pragma pack(push, 1)
    /* Locals by stack slot: see FRAME UNION in lib/codegen.h. */
    union {
        unsigned char storage[64];
        SVECTOR rotX;
        struct { unsigned char pad_to_8[0x8]; BattleFxFire3MultiGrowingFadeModelSlot *slot; };
        struct { unsigned char pad_to_C[0xC]; PsxMatrix rotMatrix; };
        struct { unsigned char pad_to_2C[0x2C]; BattleFxModelDraw *drawModel; };
        struct { unsigned char pad_to_30[0x30]; VECTOR scaleArg; };
    } frame;
#pragma pack(pop)

    frame.slot = (BattleFxFire3MultiGrowingFadeModelSlot *)BATTLE_CURRENT_TASK_SLOT;
    frame.rotX.vx = 0xFC00 /* 5670 deg */;
    frame.rotX.vy = 0;
    frame.rotX.vz = 0;
    RotMatrixXYZ(&frame.rotX, &frame.rotMatrix);
    frame.rotMatrix.t[0] = frame.slot->posX;
    frame.rotMatrix.t[1] = 0;
    frame.rotMatrix.t[2] = frame.slot->posZ;
    frame.scaleArg.vz = frame.slot->scale;
    frame.scaleArg.vy = frame.scaleArg.vz;
    frame.scaleArg.vx = frame.scaleArg.vy;
    ScaleMatrix(&frame.rotMatrix, &frame.scaleArg);
    MultiplyMatrix(&g_BattleCameraTransform, &frame.rotMatrix, &frame.rotMatrix);
    SetRotMatrix(&frame.rotMatrix);
    SetTransMatrix(&frame.rotMatrix);
    frame.drawModel = (BattleFxModelDraw *)Gfx_GetPsxScratchpadPtr(0);
    frame.drawModel->modelGroup = Gfx_ModelTableGetRenderObject(3, g_BattleMagicFire3MultiLoadedRes);
    frame.drawModel->flags = 0x88;
    frame.drawModel->uvScroll = 0;
    frame.drawModel->stateFlags = 0;
    frame.drawModel->texturePageBits = 0;
    if (frame.slot->frameCounter < 6) {
        frame.drawModel->fadeLevel = 4096 - frame.slot->frameCounter * 597;
    } else if (frame.slot->frameCounter >= 12) {
        frame.drawModel->fadeLevel = (frame.slot->frameCounter - 12) * 298;
    } else {
        frame.drawModel->fadeLevel = 512;
    }
    SetDrawColorRGB(0, 0, 0);
    g_BattleFxActiveDrawListPtr = BattleFx_SubmitModelDraw((BattleFxModelDraw *)frame.drawModel, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleFxActiveDrawListPtr);
    if (frame.slot->frameCounter >= 24) {
        frame.slot->ownerSlot = BATTLE_TASK_FREE;
    }
    if (g_BattleIsPaused != 0) {
        return;
    }
    frame.slot->scale += frame.slot->scaleStep;
    (frame.slot->frameCounter)++;
}

/*
 * Task animating a flashing 3D model effect for Faiga3.
 */
// FUNCTION: FF7 0x0056e81e
void __cdecl BattleFx_MagicFire3MultiFlashModelTask(void)
{
    int p, q;
    BattleFxModelDraw *modelPtr;
    int s, t, u, v, w;
    BattleFxFire3MultiFlash *slotPtr;
    int y, z, a, b, c, d, e;

    slotPtr = (BattleFxFire3MultiFlash *)BATTLE_CURRENT_TASK_SLOT;
    BattleFx_InstallBillboardMatrix((short *)&slotPtr->pos, (short)slotPtr->size, -(slotPtr->size >> 3));
    modelPtr = (BattleFxModelDraw *)Gfx_GetPsxScratchpadPtr(0);
    modelPtr->modelGroup = Gfx_ModelTableGetRenderObject(2, g_BattleMagicFire3MultiLoadedRes);
    modelPtr->flags = 0x88;
    modelPtr->uvScroll = 0;
    modelPtr->fadeLevel = 0;
    modelPtr->stateFlags = 0;
    modelPtr->texturePageBits = 0;
    g_BattleFxActiveDrawListPtr = BattleFx_SubmitModelDraw((BattleFxModelDraw *)modelPtr, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleFxActiveDrawListPtr);
    if (slotPtr->phase >= 12) {
        slotPtr->ownerSlot = BATTLE_TASK_FREE;
    }
    if (g_BattleIsPaused != 0) {
        return;
    }
    /* Numeric pillar timeline tick index (0..11). */
    switch (slotPtr->phase) {
    case BATTLE_FIRE3_TICK_SHRINK_0:
    case BATTLE_FIRE3_TICK_SHRINK_1:
        slotPtr->size -= slotPtr->shrinkStep;
        break;
    case BATTLE_FIRE3_TICK_FLASH_START_1:
        BattleFx_StartScreenFlashRamp(1);
        slotPtr->size -= slotPtr->shrinkStep;
        break;
    case BATTLE_FIRE3_TICK_FLASH_FADE_1:
        BattleFx_FadeOutScreenFlashRamp(2);
        slotPtr->size -= slotPtr->shrinkStep;
        break;
    case BATTLE_FIRE3_TICK_RESET_LEVEL:
        slotPtr->size = slotPtr->startSize;
        break;
    case BATTLE_FIRE3_TICK_SHRINK_2:
        slotPtr->size -= slotPtr->shrinkStep;
        break;
    case BATTLE_FIRE3_TICK_FLASH_START_2:
        BattleFx_StartScreenFlashRamp(1);
        slotPtr->size -= slotPtr->shrinkStep;
        break;
    case BATTLE_FIRE3_TICK_FLASH_FADE_2:
        BattleFx_FadeOutScreenFlashRamp(4);
    case BATTLE_FIRE3_TICK_SHRINK_3:
    case BATTLE_FIRE3_TICK_SHRINK_4:
    case BATTLE_FIRE3_TICK_SHRINK_5:
    case BATTLE_FIRE3_TICK_SHRINK_6:
        slotPtr->size -= slotPtr->shrinkStep;
    }
    (slotPtr->phase)++;
}

/*
 * Spawns shrinking and spinning fire models for Faiga3.
 */
// FUNCTION: FF7 0x0056ea1d
void __cdecl BattleFx_MagicFire3MultiSpawnShrinkingSpinModelsTask(void)
{
    int i6, offsetMax, w, scaleFrac, angleRoll;
    BattleFxFire33SpinModel *selfPtr;
    BattleFaigaShrinkingSpinModel *child;

    selfPtr = (BattleFxFire33SpinModel *)BATTLE_CURRENT_TASK_SLOT;
    if (g_BattleIsPaused != 0) {
        return;
    }
    if (selfPtr->frameCount >= 3 && selfPtr->frameCount <= 34) {
        offsetMax = selfPtr->radius;
        scaleFrac = (offsetMax << 12) / 2000;
        offsetMax += offsetMax >> 1;
        w = offsetMax << 1;
        for (i6 = 0; i6 < 3; i6++) {
            child = (BattleFaigaShrinkingSpinModel *)BATTLE_NEW_TASK_SLOT(BattleFx_MagicFire3MultiShrinkingSpinModelTask);
            child->pos = selfPtr->pos;
            child->pos.x += (short)(rand() % w - offsetMax);
            child->pos.y += (short)(rand() % w - offsetMax);
            child->pos.z += (short)(rand() % w - offsetMax);
            angleRoll = selfPtr->angle + rand() % 0x1000 + 0x800;
            child->scale = angleRoll * scaleFrac >> 12;
            child->scaleStep = child->scale / 6;
        }
        selfPtr->angle += selfPtr->angleStep;
    }
    if (selfPtr->frameCount >= 46) {
        selfPtr->ownerSlot = BATTLE_TASK_FREE;
    }
    (selfPtr->frameCount)++;
}

/*
 * Task animating an individual shrinking and spinning fire model for Faiga3.
 */
// FUNCTION: FF7 0x0056ebc7
void __cdecl BattleFx_MagicFire3MultiShrinkingSpinModelTask(void)
{
    int p, q;
    BattleFxModelDraw *modelPtr;
    int s, t, u, v, w;
    BattleFxMagicFire3MultiSpinState *slotPtr;
    int y, z, a, b, c, d, e;

    slotPtr = (BattleFxMagicFire3MultiSpinState *)BATTLE_CURRENT_TASK_SLOT;
    BattleFx_InstallBillboardMatrix((short *)&slotPtr->pos, (short)slotPtr->scale, -(slotPtr->scale >> 3));
    modelPtr = (BattleFxModelDraw *)Gfx_GetPsxScratchpadPtr(0);
    modelPtr->modelGroup = Gfx_ModelTableGetRenderObject(2, g_BattleMagicFire3MultiLoadedRes);
    modelPtr->flags = 0x88;
    modelPtr->uvScroll = 0;
    modelPtr->fadeLevel = 0;
    modelPtr->stateFlags = 0;
    modelPtr->texturePageBits = 0;
    modelPtr->fadeLevel = slotPtr->frameIndex * 682;
    SetDrawColorRGB(0, 0, 0);
    g_BattleFxActiveDrawListPtr = BattleFx_SubmitModelDraw((BattleFxModelDraw *)modelPtr, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleFxActiveDrawListPtr);
    if (slotPtr->frameIndex >= 5) {
        slotPtr->ownerSlot = BATTLE_TASK_FREE;
    }
    if (g_BattleIsPaused != 0) {
        return;
    }
    slotPtr->scale -= slotPtr->scaleStep;
    (slotPtr->frameIndex)++;
}
} /* extern "C" */
