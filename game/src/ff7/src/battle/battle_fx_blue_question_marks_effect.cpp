// src/ff7/src/battle/battle_fx_blue_question_marks_effect.cpp
// Enemy Skill [16]: ???? (Japanese: ？？？？, dev tag: "blue/hatena" / Hatena)
// Original: unknown (no retail __FILE__ path names this TU)
// Contents: The ??? (Hatena) blue magic effect: a PSX-style textured and Gouraud mesh, drawn with
//   drifting question-mark sprites.

/* C++ TU (retail .cpp); extern "C" keeps C symbol linkage. */
#include "lib/enums/sound.h"
#include "ff7/api/battle.h"
#include "ff7/battle_tasks.h"
#include "lib/api/graphics.h"
#include "ff7/api/menu.h"
#include "ff7/types/battle.h"
#include "lib/codegen.h"
#include "ff7/types/battle_fx.h"
#include "ff7/camera_script.h"
#include "lib/types/graphics.h"
#include <string.h>
#include <stdlib.h>
extern "C" {

struct GfxPsxShortVertexSlot;
struct GfxPsxSpriteQuadState;
#pragma intrinsic(memset)
#pragma intrinsic(memcpy)


// clang-format off
// GLOBAL: FF7 0x008ab020
unsigned char g_BattleBlueQuestionMarksMeshDef[2744] EXE_DATA;
// GLOBAL: FF7 0x008abad8
short g_BattleBlueQuestionMarksMeshParams[2] = {2570, 10};
unsigned char g_rawData_008abadc[4] = {0x38, 0x02, 0xb8, 0x01};
// GLOBAL: FF7 0x008abae0
unsigned char g_rawData_008abae0[504] EXE_DATA;
// GLOBAL: FF7 0x00ba5f70
int g_BattleBlueQuestionMarksTargetIndex = 0;
// GLOBAL: FF7 0x00ba5f74
struct GfxTableCursor *g_BattleBlueQuestionMarksLoadedResTable = 0;
// GLOBAL: FF7 0x008abcd8
int g_BattleBlueQuestionMarksResourceDefs = 79929;
int g_BattleBlueQuestionMarksResourceDefsHeadPtr[1] = {
    (int)((char *)&g_BattleBlueQuestionMarksFileNames + 0x0)
};
// GLOBAL: FF7 0x008abce0
int g_BattleBlueQuestionMarksResourceDefsDataTail[8] EXE_DATA = {
    0x0, 0x0, 0x0, 0, (int)((char *)&g_BattleBlueQuestionMarksFileNames + 0x10), (int)((char *)&g_BattleBlueQuestionMarksFileNames + 0x20),
    0x0, 0x0
};
// clang-format on

// clang-format off
// GLOBAL: FF7 0x008abd00
BattleFxSpriteRequest g_BattleBlueQuestionMarksSpriteReq EXE_DATA;
unsigned char g_BattleBlueQuestionMarksFileNames[44] =
    "hatena_2.tim\0\0\0\0"
    "HATENA_1.TIM\0\0\0\0"
    "HATENA1.SPT";
// clang-format on

/* Loads ??? (Hatena) blue magic resources. */
// FUNCTION: FF7 0x00571e20
void __cdecl BattleFx_BlueLoadResQuestionMarks(void)
{
    GfxModelTableBank *stage;
    GfxResourceRequest reqBuffer;
    int kind;
    char nameWorkBuffer[200];
    GfxResourceRequest *pRequest;
    int resourceDefsWord;

    if (g_pBattle3dScene != 0 && g_BattleBlueQuestionMarksLoadedResTable == 0) {
        kind = 2;
        resourceDefsWord = (int)&g_BattleBlueQuestionMarksResourceDefs;
        stage = (GfxModelTableBank *)(g_pBattle3dScene->modelTableBank);
        pRequest = &reqBuffer;
        Gfx_InitResourceRequest(pRequest);
        pRequest->groupTag = 0;
        // STRING: FF7 0x008abd3c
        pRequest->resourcePath = BattleFx_BuildResourcePath("blue/hatena", nameWorkBuffer);
        Gfx_LoadModelTableIfAbsent(kind, resourceDefsWord, pRequest, &g_BattleBlueQuestionMarksLoadedResTable, stage);
    }
}

/* Entry point for ??? (Hatena) blue magic effect. */
// FUNCTION: FF7 0x00571eb0
void __cdecl BattleFx_BlueEnterQuestionMarks(int targetMask, int actorIdx)
{
    BattleFx_BlueLoadResQuestionMarks();
    BattleFx_BlueBeginQuestionMarks(targetMask, actorIdx);
}

/* Initializes setup task for ??? (Hatena). */
// FUNCTION: FF7 0x00571eca
void __cdecl BattleFx_BlueBeginQuestionMarks(int targetMask, int actorIdx)
{
    int idx, count;

    *(int *)&g_BattleFxDrawListBufferTaskSlotPtr = (int)BATTLE_NEW_TASK_SLOT(BattleFx_SelectDrawListBuffer);
    idx = 0;
    for (count = 0; idx < 10; idx++) {
        if ((targetMask & 1 << idx) != 0) {
            count++;
            if (count == 1) {
                g_BattleBlueQuestionMarksTargetIndex = idx;
            }
        }
    }
    Battle_AllocateResourceSlot(BattleFx_BlueQuestionMarksSetupTask);
    Battle_DispatchSfxOpcodeDirect(SOUND_SFX_PLAY_1, Battle_ComputePanForEntity(targetMask), 0x85);
}

/* Sets up target position and spawns timeline task for ??? (Hatena). */
// FUNCTION: FF7 0x00571f66
void __cdecl BattleFx_BlueQuestionMarksSetupTask(void)
{
    int p; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    BattleFxQuestionMarksDrifter *spawnTask;
    BattleFxQuestionMarksTimelineSlot *task;

    task = (BattleFxQuestionMarksTimelineSlot *)BATTLE_CURRENT_TASK_SLOT;
    task->ownerSlot = BATTLE_TASK_FREE;
    task = (BattleFxQuestionMarksTimelineSlot *)BATTLE_NEW_TASK_SLOT(BattleFx_BlueQuestionMarksTimelineTask);
    Battle_GetBoneWorldPos(g_BattleBlueQuestionMarksTargetIndex, g_BattleActorRecords[g_BattleBlueQuestionMarksTargetIndex].targetBone, (short *)&task->posX);
    task->baseY = 0;
    task->modelScale = 0xDB6;
    task->offset = 0xF254;
    task->velocity = 583;
    spawnTask = (BattleFxQuestionMarksDrifter *)BATTLE_NEW_TASK_SLOT(BattleFx_BlueQuestionMarksSpawnDriftingSpritesTask);
    *(Int64Pair *)&spawnTask->posX = *(Int64Pair *)&task->posX;
    spawnTask->spriteScale = 0x1B6D;
}

/* Drives timeline, renders mesh, and spawns drifting sprites for ??? (Hatena). */
// FUNCTION: FF7 0x0057202a
void __cdecl BattleFx_BlueQuestionMarksTimelineTask(void)
{
#pragma pack(push, 1)
    /* Locals by stack slot: see FRAME UNION in lib/codegen.h. */
    union {
        unsigned char storage[72];
        SVECTOR rotX;
        struct { unsigned char pad_to_8[0x8]; BattleFxQuestionMarksTimelineSlot *timelineSlot; };
        struct { unsigned char pad_to_C[0xC]; BattleFxBlueQuestionMarksDraw *hatenaDraw; };
        struct { unsigned char pad_to_14[0x14]; PsxMatrix matrix; };
        struct { unsigned char pad_to_38[0x38]; VECTOR scaleX; };
    } frame;
#pragma pack(pop)

    frame.timelineSlot = (BattleFxQuestionMarksTimelineSlot *)BATTLE_CURRENT_TASK_SLOT;
    frame.rotX.vx = 0;
    frame.rotX.vy = 0xABE;
    frame.rotX.vz = 0;
    RotMatrixXYZ(&frame.rotX, &frame.matrix);
    frame.matrix.t[0] = frame.timelineSlot->posX;
    frame.matrix.t[1] = frame.timelineSlot->baseY + frame.timelineSlot->offset;
    frame.matrix.t[2] = frame.timelineSlot->posZ;
    frame.scaleX.vz = frame.timelineSlot->modelScale;
    frame.scaleX.vy = frame.scaleX.vz;
    frame.scaleX.vx = frame.scaleX.vy;
    ScaleMatrix(&frame.matrix, &frame.scaleX);
    MultiplyMatrix(&g_BattleCameraTransform, &frame.matrix, &frame.matrix);
    SetRotMatrix(&frame.matrix);
    SetTransMatrix(&frame.matrix);
    RefreshGlobalTransformState();
    frame.hatenaDraw = (BattleFxBlueQuestionMarksDraw *)Gfx_GetPsxScratchpadPtr(0);
    frame.hatenaDraw->meshData = (int)&g_BattleBlueQuestionMarksMeshDef;
    frame.hatenaDraw->drawList = g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED;
    frame.hatenaDraw->stage = 12;
    frame.hatenaDraw->primCursor = Gfx_GetPsxPacketScratchPtr();
    Gfx_SetPsxPrimQuadState(9, 1, (GfxPsxSpriteQuadState *)(Gfx_ModelTableGetSpriteObject(0, g_BattleBlueQuestionMarksLoadedResTable)));
    Gfx_SetPsxPrimQuadState(0xB, 1, (GfxPsxSpriteQuadState *)(Gfx_ModelTableGetSpriteObject(0, g_BattleBlueQuestionMarksLoadedResTable)));
    g_BattleFxActiveDrawListPtr = BattleFx_BlueQuestionMarksDrawPsxMesh((BattleFxBlueQuestionMarksDraw *)frame.hatenaDraw);
    if (frame.timelineSlot->frameCounter >= 24) {
        frame.timelineSlot->ownerSlot = BATTLE_TASK_FREE;
    }
    if (g_BattleIsPaused != 0) {
        return;
    }
    if (frame.timelineSlot->frameCounter == 18) {
        Battle_PostActorHitOrHurtMessage(g_BattleBlueQuestionMarksTargetIndex);
    }
    if (frame.timelineSlot->frameCounter < 6) {
        frame.timelineSlot->offset += frame.timelineSlot->velocity;
    }
    if (frame.timelineSlot->frameCounter == 6) {
        Battle_DispatchSfxOpcodeDirect(SOUND_SFX_PLAY_1, Battle_ComputeScreenPanFromPosition(&frame.timelineSlot->posX), 0xA6);
    }
    (frame.timelineSlot->frameCounter)++;
}

/* Dispatches rendering of PSX textured and Gouraud primitives for mesh. */
// FUNCTION: FF7 0x00572208
int __cdecl BattleFx_BlueQuestionMarksDrawPsxMesh(BattleFxBlueQuestionMarksDraw *draw)
{
    int primBlock, vertBase;

    vertBase = draw->meshData + 4;
    primBlock = vertBase + *(int *)draw->meshData;
    draw->primFlags = *(int *)primBlock & 0xFFFF0000;
    draw->index = 0;
    primBlock = BattleFx_BlueQuestionMarksDrawPsxTexturedTriangles(draw, vertBase, primBlock);
    primBlock = BattleFx_BlueQuestionMarksDrawPsxTexturedQuads(draw, vertBase, primBlock);
    primBlock = BattleFx_BlueQuestionMarksDrawPsxGouraudTriangles(draw, vertBase, primBlock);
    primBlock = BattleFx_BlueQuestionMarksDrawPsxGouraudQuads(draw, vertBase, primBlock);
    return draw->primCursor;
}

/* Renders textured triangle primitives for PSX mesh. */
// FUNCTION: FF7 0x005722a6
int __cdecl BattleFx_BlueQuestionMarksDrawPsxTexturedTriangles(BattleFxBlueQuestionMarksDraw *draw, int vertexBase, int primBlock)
{
    int rgbTag;
    int orderOffset;
    BattleFxTexturedTriRecord *triLoc;
    BattleFxQuestionMarksTriPrim *pTriPrim;
    int cntIndex;
    int drawCursor;
    int v; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    int numPrims;

    numPrims = *(int *)primBlock & 0xFFFF;
    drawCursor = draw->index;
    orderOffset = 0xE - draw->stage;
    rgbTag = 0x26808080;
    triLoc = (BattleFxTexturedTriRecord *)(primBlock + 4);
    pTriPrim = (BattleFxQuestionMarksTriPrim *)draw->primCursor;
    for (cntIndex = 0; cntIndex < numPrims; cntIndex++, drawCursor++, triLoc++) {
        draw->vertices[0] = *(Int64Pair *)(vertexBase + triLoc->vertexOffset0);
        draw->vertices[1] = *(Int64Pair *)(vertexBase + triLoc->vertexOffset1);
        draw->vertices[2] = *(Int64Pair *)(vertexBase + triLoc->vertexOffset2);
        StoreDeferredDrawArgs(&draw->vertices[0], &draw->vertices[1], &draw->vertices[2]);
        ApplyDeferredDrawArgs();
        pTriPrim->tag = pTriPrim->tag & 0xFFFFFF | 0x7000000;
        pTriPrim->nextPrim = rgbTag;
        pTriPrim->texCoord1Tpage = triLoc->uv1 | draw->primFlags;
        pTriPrim->texCoord0Clut = triLoc->uv0Clut;
        pTriPrim->texCoord2 = triLoc->uv2;
        Gfx_PsxStoreFrontFacing(&draw->count);
        if (draw->count > 0) {
            Gfx_ReadTransformOrderingDepth2(&draw->orderingDepth);
            Gfx_DrawPsxPrimitive(pTriPrim);
        }
    }
    draw->index = drawCursor;
    draw->primCursor = (int)pTriPrim;
    return (int)triLoc;
}

/* Renders textured quad primitives for PSX mesh. */
// FUNCTION: FF7 0x0057242e
int __cdecl BattleFx_BlueQuestionMarksDrawPsxTexturedQuads(BattleFxBlueQuestionMarksDraw *draw, int vertexBase, int primBlock)
{
    int primCode8;
    int orderOffset;
    BattleFxQuestionMarksTexQuad *auxRecord;
    BattleFxQuestionMarksPrimQuad *pTriPrim;
    int k2;
    int u;
    int v; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    int numPrims;

    numPrims = *(int *)primBlock & 0xFFFF;
    u = draw->index;
    orderOffset = 0xE - draw->stage;
    primCode8 = 0x2E808080;
    auxRecord = (BattleFxQuestionMarksTexQuad *)(primBlock + 4);
    pTriPrim = (BattleFxQuestionMarksPrimQuad *)draw->primCursor;
    for (k2 = 0; k2 < numPrims; k2++, u++, auxRecord++) {
        draw->vertices[0] = *(Int64Pair *)(vertexBase + auxRecord->vertex0Offset);
        draw->vertices[1] = *(Int64Pair *)(vertexBase + auxRecord->vertex1Offset);
        draw->vertices[2] = *(Int64Pair *)(vertexBase + auxRecord->vertex2Offset);
        draw->vertices[3] = *(Int64Pair *)(vertexBase + auxRecord->vertex3Offset);
        StoreDeferredDrawArgs(&draw->vertices[0], &draw->vertices[1], &draw->vertices[2]);
        ApplyDeferredDrawArgs();
        pTriPrim->primTag = pTriPrim->primTag & 0xFFFFFF | 0x9000000;
        pTriPrim->code = primCode8;
        pTriPrim->texCoord1Tpage = auxRecord->texCoord1 | draw->primFlags;
        pTriPrim->texCoord0Clut = auxRecord->texCoord0Clut;
        pTriPrim->texCoord2 = auxRecord->texCoord2;
        pTriPrim->texCoord3 = auxRecord->texCoord3;
        Gfx_PsxStoreFrontFacing(&draw->count);
        if (draw->count > 0) {
            SetPendingResourceHandle((GfxPsxShortVertexSlot *)&draw->vertices[3]);
            ApplyPendingResourceHandle();
            Gfx_ReadTransformOrderingDepth2(&draw->orderingDepth);
            Gfx_DrawPsxPrimitive(pTriPrim);
        }
    }
    draw->index = u;
    draw->primCursor = (int)pTriPrim;
    return (int)auxRecord;
}

/* Renders Gouraud-shaded triangle primitives for PSX mesh. */
// FUNCTION: FF7 0x005725f4
int __cdecl BattleFx_BlueQuestionMarksDrawPsxGouraudTriangles(BattleFxBlueQuestionMarksDraw *draw, int vertexBase, int primBlock)
{
    int depthBias;
    BattleFxGouraudTriRecord *record;
    BattleFxQuestionMarksGouraudTriPrim *primPointer;
    int k, index, triMax;

    triMax = *(int *)primBlock;
    index = draw->index;
    depthBias = 0xE - draw->stage;
    record = (BattleFxGouraudTriRecord *)(primBlock + 4);
    primPointer = (BattleFxQuestionMarksGouraudTriPrim *)draw->primCursor;
    for (k = 0; k < triMax; k++, index++, record++) {
        draw->vertices[0] = *(Int64Pair *)(vertexBase + record->vertexOffset0);
        draw->vertices[1] = *(Int64Pair *)(vertexBase + record->vertexOffset1);
        draw->vertices[2] = *(Int64Pair *)(vertexBase + record->vertexOffset2);
        StoreDeferredDrawArgs(&draw->vertices[0], &draw->vertices[1], &draw->vertices[2]);
        ApplyDeferredDrawArgs();
        primPointer->color0 = record->color0;
        primPointer->color1 = record->color1;
        primPointer->color2 = record->color2;
        primPointer->tag = primPointer->tag & 0xFFFFFF | 0x6000000;
        ((char *)&primPointer->color0)[3] = 0x30; /* the colour word's command byte */
        Gfx_PsxStoreFrontFacing(&draw->count);
        if (draw->count > 0) {
            Gfx_ReadTransformOrderingDepth2(&draw->orderingDepth);
            Gfx_DrawPsxPrimitive(primPointer);
        }
    }
    draw->index = index;
    draw->primCursor = (int)primPointer;
    return (int)record;
}

/* Renders Gouraud-shaded quad primitives for PSX mesh. */
// FUNCTION: FF7 0x00572762
int __cdecl BattleFx_BlueQuestionMarksDrawPsxGouraudQuads(BattleFxBlueQuestionMarksDraw *draw, int vertexBase, int primBlock)
{
    int depthBias;
    BattleFxQuestionMarksGouraudQuad *record;
    BattleFxGouraudQuadPacket *primPointer;
    int k, index, drawCnt;

    drawCnt = *(int *)primBlock & 0xFFFF;
    index = draw->index;
    depthBias = 0xE - draw->stage;
    record = (BattleFxQuestionMarksGouraudQuad *)(primBlock + 4);
    primPointer = (BattleFxGouraudQuadPacket *)draw->primCursor;
    for (k = 0; k < drawCnt; k++, index++, record++) {
        draw->vertices[0] = *(Int64Pair *)(vertexBase + record->vertex0Offset);
        draw->vertices[1] = *(Int64Pair *)(vertexBase + record->vertex1Offset);
        draw->vertices[2] = *(Int64Pair *)(vertexBase + record->vertex2Offset);
        draw->vertices[3] = *(Int64Pair *)(vertexBase + record->vertex3Offset);
        StoreDeferredDrawArgs(&draw->vertices[0], &draw->vertices[1], &draw->vertices[2]);
        ApplyDeferredDrawArgs();
        primPointer->color0 = record->color0;
        primPointer->color1 = record->color1;
        primPointer->color2 = record->color2;
        primPointer->color3 = record->color3;
        primPointer->tag = primPointer->tag & 0xFFFFFF | 0x8000000;
        ((char *)&primPointer->color0)[3] = 0x38; /* the colour word's command byte */
        Gfx_PsxStoreFrontFacing(&draw->count);
        if (draw->count > 0) {
            SetPendingResourceHandle((GfxPsxShortVertexSlot *)&draw->vertices[3]);
            ApplyPendingResourceHandle();
            Gfx_ReadTransformOrderingDepth2(&draw->orderingDepth);
            Gfx_DrawPsxPrimitive(primPointer);
        }
    }
    draw->index = index;
    draw->primCursor = (int)primPointer;
    return (int)record;
}

/* Spawns drifting question mark sprite particles. */
// FUNCTION: FF7 0x00572912
void __cdecl BattleFx_BlueQuestionMarksSpawnDriftingSpritesTask(void)
{
    VECTOR nx;
    int i;
    int pace;
    int radius;
    BattleFxQuestionMarksDrifter *spawner;
    BattleFxQuestionMarksDriftSprite *pDriftSprite;

    spawner = (BattleFxQuestionMarksDrifter *)BATTLE_CURRENT_TASK_SLOT;
    if (g_BattleIsPaused != 0) {
        return;
    }
    if (spawner->step >= 6 && spawner->step <= 9) {
        for (i = 0; i < 20; i++) {
            pDriftSprite = (BattleFxQuestionMarksDriftSprite *)BATTLE_NEW_TASK_SLOT(BattleFx_BlueQuestionMarksDriftingAnimatedSpriteTask);
            nx.vx = rand() % 1800 - 900;
            nx.vy = 0;
            nx.vz = rand() % 1800 - 900;
            NormalizeVectorFixed(&nx, &nx);
            radius = rand() % 400 + 600;
            pDriftSprite->posX = spawner->posX + (radius * nx.vx >> 12);
            pDriftSprite->posY = 0;
            pDriftSprite->posZ = spawner->posZ + (radius * nx.vz >> 12);
            pDriftSprite->scale = spawner->spriteScale;
            pace = rand() % 32 + 100;
            pDriftSprite->velocityX = pace * nx.vx >> 12;
            pDriftSprite->velocityZ = pace * nx.vz >> 12;
        }
    }
    if (spawner->step >= 24) {
        spawner->ownerSlot = BATTLE_TASK_FREE;
    }
    (spawner->step)++;
}

/* Animates and submits drifting question mark sprite. */
// FUNCTION: FF7 0x00572a9f
void __cdecl BattleFx_BlueQuestionMarksDriftingAnimatedSpriteTask(void)
{
    BattleFxQuestionMarksDriftSprite *task;

    task = (BattleFxQuestionMarksDriftSprite *)BATTLE_CURRENT_TASK_SLOT;
    g_BattleBlueQuestionMarksSpriteReq.frame = task->timer;
    BattleFx_InstallBillboardMatrix(&task->posX, (short)task->scale, 0);
    g_BattleBlueQuestionMarksSpriteReq.spriteGroup = (BattleFxSpriteGroup *)Gfx_ModelTableGetLoadedRecord(1, g_BattleBlueQuestionMarksLoadedResTable);
    g_BattleBlueQuestionMarksSpriteReq.drawObj = Gfx_ModelTableGetSpriteObject(1, g_BattleBlueQuestionMarksLoadedResTable);
    g_BattleFxActiveDrawListPtr = BattleFx_SubmitSpriteDraw(&g_BattleBlueQuestionMarksSpriteReq.spriteGroup, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleFxActiveDrawListPtr);
    if (task->timer >= 11) {
        task->ownerSlot = BATTLE_TASK_FREE;
    }
    if (g_BattleIsPaused != 0) {
        return;
    }
    task->posX += task->velocityX;
    task->posZ += task->velocityZ;
    (task->timer)++;
}
} /* extern "C" */
