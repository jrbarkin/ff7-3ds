// src/ff7/src/battle/battle_fx_magic_despell.cpp
/* Magic Effect [23]: Despell (Japanese: デスペル Dispel, dev tag: "MAGIC/DETHPER" / Dethper) */
// Original: unknown (no retail __FILE__ path names this TU)
// Contents: Death Sentence (Dethper) magic effect: computes model normals, runs a countdown
//   timeline, and draws PSX fragment streams and camera-facing models.

/* C++ TU (retail .cpp); extern "C" keeps C symbol linkage. */
#include "lib/enums/sound.h"
#include "ff7/api/battle.h"
#include "ff7/battle_tasks.h"
#include "lib/api/graphics.h"
#include "ff7/api/menu.h"
#include "ff7/types/battle.h"
#include "lib/types/graphics.h"
#include "ff7/types/battle_magic.h"
#include "ff7/camera_script.h"
#include "ff7/gte.h"
#include <string.h>
extern "C" {

struct GfxPsxShortVertexSlot;
struct GfxPsxSpriteQuadState;
struct BattleFxModelDraw;

#pragma intrinsic(memset)
#pragma intrinsic(memcpy)


// clang-format off
// GLOBAL: FF7 0x008abf50
int g_BattleMagicDespellEffectData = 80;
unsigned char g_rawData_008abf54[4] = {0x43, 0xfe, 0xbd, 0x01};
// GLOBAL: FF7 0x008abf58
unsigned char g_rawData_008abf58[512] EXE_DATA;
// clang-format on
extern BattleFxDespellResourceNames g_BattleMagicDespellResourceNames;
// clang-format off
// GLOBAL: FF7 0x008ac158
int g_BattleMagicDespellResourceDefs = 80953;
int g_BattleMagicDespellResourceDefsHeadPtr[1] = {
    (int)g_BattleMagicDespellResourceNames.dethpe1TimA
};
// GLOBAL: FF7 0x008ac160
int g_BattleMagicDespellResourceDefsDataTail[25] EXE_DATA = {
    0x0, 0x0, 0x0, 0, (int)g_BattleMagicDespellResourceNames.dethpe1TimB, 0x0,
    0x0, 0x0, 0, (int)g_BattleMagicDespellResourceNames.dethp1Rsd, 0x0, 0x0,
    0x0, 0, (int)g_BattleMagicDespellResourceNames.dethp2Rsd, 0x0, 0x0, 0x0,
    0, (int)g_BattleMagicDespellResourceNames.light1Rsd, 0x0, 0x0, 0x0, 0x0,
    0
};
unsigned char g_rawData_008ac1c4[4] = {0x0d, 0x00, 0x13, 0x00};
// GLOBAL: FF7 0x008ac1c8
unsigned char g_BattleMagicDespellAngleTable[276] EXE_DATA;

unsigned char g_rawData_008ac2dc[4] = {0x75, 0x03, 0x7b, 0x03};
// GLOBAL: FF7 0x008ac2e0
unsigned char g_rawData_008ac2e0[1768] EXE_DATA;
// GLOBAL: FF7 0x008ac9c8
struct BattleMagicDespellReferenceVector g_BattleMagicDespellReferenceVector EXE_DATA;
// GLOBAL: FF7 0x008ac9f0
unsigned char g_rawData_008ac9f0[8] EXE_DATA;
// GLOBAL: FF7 0x008ac9f8
short g_BattleMagicDespellFrameThresholds[2] = {12, 16};
unsigned char g_rawData_008ac9fc[4] = {0x14, 0x00, 0x18, 0x00};
BattleFxDespellResourceNames g_BattleMagicDespellResourceNames = {
    "DETHPE_1.TIM",
    "DETHPE_1.TIM",
    "DETHP_1.RSD",
    "DETHP_2.RSD",
    "LIGHT_1.RSD"
};
// clang-format on

// clang-format off
// GLOBAL: FF7 0x00ba9e60
unsigned char g_BattleMagicDespellFragmentBuffer[16] = {0};
unsigned char g_bssPad_00ba9e70[4584] = {0};
// GLOBAL: FF7 0x00bab058
int g_BattleMagicDespellTargetCount = 0;
// GLOBAL: FF7 0x00bab05c
struct GfxTableCursor *g_BattleMagicDespellLoadedResTable = 0;
// clang-format on

/* Loads and registers resources for Death Sentence (Dethper). */
// FUNCTION: FF7 0x00575460
void __cdecl BattleFx_MagicLoadResDespell(void)
{
    GfxModelTableBank *stageSceneHandle;
    GfxResourceRequest reqBuffer;
    int kind;
    char pathText[200];
    GfxResourceRequest *pRequest;
    int *stepResourceDefsNode;

    if (g_pBattle3dScene != 0 && g_BattleMagicDespellLoadedResTable == 0) {
        kind = 5;
        stepResourceDefsNode = &g_BattleMagicDespellResourceDefs;
        stageSceneHandle = (GfxModelTableBank *)(g_pBattle3dScene->modelTableBank);
        pRequest = &reqBuffer;
        Gfx_InitResourceRequest(pRequest);
        pRequest->groupTag = 0;
        // STRING: FF7 0x008aca44
        pRequest->resourcePath = BattleFx_BuildResourcePath("magic/dethper", pathText);
        Gfx_LoadModelTableIfAbsent(kind, (int)stepResourceDefsNode, pRequest, &g_BattleMagicDespellLoadedResTable, stageSceneHandle);
    }
}

/* Entry point for the Death Sentence (Dethper) magic effect. */
// FUNCTION: FF7 0x005754f0
void __cdecl BattleFx_MagicEnterDespell(int targetMask, int actorIdx)
{
    BattleFx_MagicLoadResDespell();
    BattleFx_MagicBeginDespell(targetMask, actorIdx);
}

/* Initializes Death Sentence (Dethper) effect tasks. */
// FUNCTION: FF7 0x0057550a
void __cdecl BattleFx_MagicBeginDespell(int targetMask, int actorIdx)
{
    g_BattleFxDrawListBufferTaskSlotPtr = (unsigned char *)BATTLE_NEW_TASK_SLOT(BattleFx_SelectDrawListBuffer);
    Battle_CreateBitPatternCallbackTask(targetMask, actorIdx, 6, BattleFx_MagicSpawnDespellPerTarget);
    g_BattleMagicDespellTargetCount = 0;
}

/* Spawns per-target Death Sentence (Dethper) effect tasks. */
// FUNCTION: FF7 0x0057554d
void __cdecl BattleFx_MagicSpawnDespellPerTarget(int actor)
{
    BattleFxDespellMesh *mesh;
    int range;
    int scaleFixed, zDepth;
    BattleFxDespellTarget *pDethperTgt;
    BattleDespellCameraSprite *cameraSlot;

    pDethperTgt = (BattleFxDespellTarget *)BATTLE_NEW_TASK_SLOT(BattleFx_MagicDespellTimelineTask);
    Battle_GetBoneWorldPos(actor, g_BattleActorRecords[actor].targetBone, &pDethperTgt->pos.posX);
    zDepth = g_BattleActorRecords[actor].radius + 224;
    if (zDepth > 1266) {
        zDepth = 1266;
    }
    range = 500;
    scaleFixed = range << 12;
    pDethperTgt->angle = 0;
    pDethperTgt->angleSpeed = 0x30;
    pDethperTgt->zDepth = zDepth;
    pDethperTgt->scale = scaleFixed / 2000;
    pDethperTgt->targetIndex = actor;
    pDethperTgt->targetCount = g_BattleMagicDespellTargetCount;
    g_BattleMagicDespellTargetCount++;
    cameraSlot = (BattleDespellCameraSprite *)BATTLE_NEW_TASK_SLOT(BattleFx_MagicDespellCameraOffsetFadeModelTask);
    cameraSlot->pos = pDethperTgt->pos;
    cameraSlot->zDepth = pDethperTgt->zDepth;
    cameraSlot->scale = scaleFixed / 675;
    cameraSlot = (BattleDespellCameraSprite *)BATTLE_NEW_TASK_SLOT(BattleFx_MagicDespellSpawnCameraFacingModelsTask);
    cameraSlot->pos = pDethperTgt->pos;
    cameraSlot->zDepth = pDethperTgt->zDepth;
    cameraSlot->range = range;
    cameraSlot->scale = scaleFixed / 1900;
    cameraSlot->stage = 0;
    mesh = (BattleFxDespellMesh *)Gfx_GetPsxScratchpadPtr(0);
    mesh->meshData = &g_BattleMagicDespellEffectData;
    mesh->targetCount = pDethperTgt->targetCount;
    BattleFx_MagicDespellComputeMeshFaceNormals(mesh);
    Battle_DispatchSfxOpcodeDirect(SOUND_SFX_PLAY_1, Battle_ComputeScreenPanFromPosition(&pDethperTgt->pos.posX), 0x86);
}

/* Computes face normals for Death Sentence model geometry. */
// FUNCTION: FF7 0x00575721
void __cdecl BattleFx_MagicDespellComputeMeshFaceNormals(BattleFxDespellMesh *mesh)
{
    int *record;
    int base;

    base = (int)mesh->meshData + 4;
    record = (int *)(base + *mesh->meshData);
    mesh->normNum = 0;
    record = BattleFx_MagicDespellComputeTriangleNormals(mesh, base, record);
    record = BattleFx_MagicDespellComputeQuadNormals(mesh, base, record);
}

/* Computes surface normals for triangle primitives. */
// FUNCTION: FF7 0x0057577b
int * __cdecl BattleFx_MagicDespellComputeTriangleNormals(BattleFxDespellMesh *mesh, int base, int *packet)
{
    /* The unused locals keep the original frame size. */
    BattleFxTexturedTriRecord *triHead;
    int q;
    int r;
    int s;
    Vec3sPacked *nextPos;
    int triIndex;
    Vec3sPacked *vertexPointer;
    int frameFaceIndex;
    Vec3sPacked *vertexPrevious;
    int fragSlot, numTris;

    numTris = *packet & 0xFFFF;
    frameFaceIndex = mesh->normNum;
    fragSlot = mesh->targetCount;
    triHead = (BattleFxTexturedTriRecord *)(packet + 1);
    for (triIndex = 0; triIndex < numTris; triIndex++) {
        nextPos = (Vec3sPacked *)(base + triHead->vertexOffset0);
        vertexPointer = (Vec3sPacked *)(base + triHead->vertexOffset1);
        vertexPrevious = (Vec3sPacked *)(base + triHead->vertexOffset2);
        mesh->edge1.vx = vertexPointer->vx - vertexPrevious->vx;
        mesh->edge1.vy = vertexPointer->vy - vertexPrevious->vy;
        mesh->edge1.vz = vertexPointer->vz - vertexPrevious->vz;
        mesh->edge2.vx = nextPos->vx - vertexPointer->vx;
        mesh->edge2.vy = nextPos->vy - vertexPointer->vy;
        mesh->edge2.vz = nextPos->vz - vertexPointer->vz;
        ((BattleFxDespellFragmentPage *)g_BattleMagicDespellFragmentBuffer)[fragSlot].face[frameFaceIndex].posZ = 0;
        ((BattleFxDespellFragmentPage *)g_BattleMagicDespellFragmentBuffer)[fragSlot].face[frameFaceIndex].posY = 0;
        ((BattleFxDespellFragmentPage *)g_BattleMagicDespellFragmentBuffer)[fragSlot].face[frameFaceIndex].posX = 0;
        CrossProductFixed12(&mesh->edge1, &mesh->edge2, (VECTOR *)&mesh->normalX);
        NormalizeVectorFixed((VECTOR *)&mesh->normalX, (VECTOR *)&mesh->normalX);
        ((BattleFxDespellFragmentPage *)g_BattleMagicDespellFragmentBuffer)[fragSlot].face[frameFaceIndex].stepX = mesh->normalX * 0x180 >> 12;
        ((BattleFxDespellFragmentPage *)g_BattleMagicDespellFragmentBuffer)[fragSlot].face[frameFaceIndex].stepY = mesh->normalY * 0x180 >> 12;
        ((BattleFxDespellFragmentPage *)g_BattleMagicDespellFragmentBuffer)[fragSlot].face[frameFaceIndex].stepZ = mesh->normalZ * 0x180 >> 12;
        frameFaceIndex++;
        triHead++;
    }
    mesh->normNum = frameFaceIndex;
    return (int *)triHead;
}

/* Computes surface normals for quad primitives. */
// FUNCTION: FF7 0x005759b3
int * __cdecl BattleFx_MagicDespellComputeQuadNormals(BattleFxDespellMesh *mesh, int base, int *packet)
{
    /* The unused locals keep the original frame size. */
    BattleFxShardQuadSlot *curQuad;
    int q;
    int r;
    Vec3sPacked *nextVtx;
    int currIndex;
    Vec3sPacked *vertPointer;
    int normNum;
    Vec3sPacked *newPrevVertex;
    int x, bufPage, numQuads, a;

    numQuads = *packet & 0xFFFF;
    normNum = mesh->normNum;
    bufPage = mesh->targetCount;
    curQuad = (BattleFxShardQuadSlot *)(packet + 1);
    for (currIndex = 0; currIndex < numQuads; currIndex++) {
        nextVtx = (Vec3sPacked *)(base + curQuad->vertex0Offset);
        vertPointer = (Vec3sPacked *)(base + curQuad->vertex1Offset);
        newPrevVertex = (Vec3sPacked *)(base + curQuad->vertex2Offset);
        mesh->edge1.vx = vertPointer->vx - newPrevVertex->vx;
        mesh->edge1.vy = vertPointer->vy - newPrevVertex->vy;
        mesh->edge1.vz = vertPointer->vz - newPrevVertex->vz;
        mesh->edge2.vx = nextVtx->vx - vertPointer->vx;
        mesh->edge2.vy = nextVtx->vy - vertPointer->vy;
        mesh->edge2.vz = nextVtx->vz - vertPointer->vz;
        ((BattleFxDespellFragmentPage *)g_BattleMagicDespellFragmentBuffer)[bufPage].face[normNum].posZ = 0;
        ((BattleFxDespellFragmentPage *)g_BattleMagicDespellFragmentBuffer)[bufPage].face[normNum].posY = 0;
        ((BattleFxDespellFragmentPage *)g_BattleMagicDespellFragmentBuffer)[bufPage].face[normNum].posX = 0;
        CrossProductFixed12(&mesh->edge1, &mesh->edge2, (VECTOR *)&mesh->normalX);
        NormalizeVectorFixed((VECTOR *)&mesh->normalX, (VECTOR *)&mesh->normalX);
        ((BattleFxDespellFragmentPage *)g_BattleMagicDespellFragmentBuffer)[bufPage].face[normNum].stepX = mesh->normalX * 0x180 >> 12;
        ((BattleFxDespellFragmentPage *)g_BattleMagicDespellFragmentBuffer)[bufPage].face[normNum].stepY = mesh->normalY * 0x180 >> 12;
        ((BattleFxDespellFragmentPage *)g_BattleMagicDespellFragmentBuffer)[bufPage].face[normNum].stepZ = mesh->normalZ * 0x180 >> 12;
        normNum++;
        curQuad++;
    }
    mesh->normNum = normNum;
    return (int *)curQuad;
}

/* Main timeline task controlling Death Sentence countdown and effect progression. */
// FUNCTION: FF7 0x00575beb
void __cdecl BattleFx_MagicDespellTimelineTask(void)
{
#pragma pack(push, 1)
    /* Locals by stack slot: see FRAME UNION in lib/codegen.h. */
    union {
        unsigned char storage[160];
        SVECTOR rot;
        struct { unsigned char pad_to_8[0x8]; BattleFxDespellTimelineSlot *slot; };
        struct { unsigned char pad_to_C[0xC]; SVECTOR offset; };
        struct { unsigned char pad_to_14[0x14]; VECTOR rel; };
        struct { unsigned char pad_to_24[0x24]; BattleFxDespellFragment *timelineRecord; };
        struct { unsigned char pad_to_28[0x28]; PsxMatrix axisMatrix; };
        struct { unsigned char pad_to_48[0x48]; PsxMatrix rotMatrix; };
        struct { unsigned char pad_to_68[0x68]; VECTOR axis; };
        struct { unsigned char pad_to_78[0x78]; VECTOR relNorm; };
        struct { unsigned char pad_to_88[0x88]; int angleBetween; };
        struct { unsigned char pad_to_8C[0x8C]; BattleFxModelDraw *drawModel; };
        struct { unsigned char pad_to_90[0x90]; VECTOR scaleArg; };
    } frame;
#pragma pack(pop)

    frame.slot = (BattleFxDespellTimelineSlot *)BATTLE_CURRENT_TASK_SLOT;
    frame.rot.vx = 0;
    frame.rot.vy = frame.slot->angle;
    frame.rot.vz = 0;
    RotMatrixXYZ(&frame.rot, &frame.rotMatrix);
    frame.offset.vx = 0;
    frame.offset.vy = 0;
    frame.offset.vz = -frame.slot->offsetZ;
    frame.rel.vx = g_BattleCameraPosition.cameraPosX - frame.slot->posX;
    frame.rel.vy = 0;
    frame.rel.vz = g_BattleCameraPosZ - frame.slot->posZ;
    NormalizeVectorFixed(&frame.rel, &frame.relNorm);
    frame.angleBetween = ComputeAngleBetweenVectors(&g_BattleMagicDespellReferenceVector.vector0, &frame.relNorm, &frame.axis);
    Gte_BuildAxisAngleMatrix(frame.angleBetween, &frame.axisMatrix, &frame.axis);
    ConcatMatrixPreservingTranslation(&frame.axisMatrix, &frame.rotMatrix, &frame.rotMatrix);
    ApplyMatrixToSVectorInt32(&frame.axisMatrix, &frame.offset, frame.rotMatrix.t);
    frame.rotMatrix.t[0] += frame.slot->posX;
    frame.rotMatrix.t[1] += frame.slot->posY;
    frame.rotMatrix.t[2] += frame.slot->posZ;
    frame.scaleArg.vz = frame.slot->scale;
    frame.scaleArg.vy = frame.scaleArg.vz;
    frame.scaleArg.vx = frame.scaleArg.vy;
    ScaleMatrix(&frame.rotMatrix, &frame.scaleArg);
    MultiplyMatrix(&g_BattleCameraTransform, &frame.rotMatrix, &frame.rotMatrix);
    SetRotMatrix(&frame.rotMatrix);
    SetTransMatrix(&frame.rotMatrix);
    if (frame.slot->frameCounter < 33) {
        frame.drawModel = (BattleFxModelDraw *)Gfx_GetPsxScratchpadPtr(0);
        frame.drawModel->modelGroup = Gfx_ModelTableGetRenderObject(3, g_BattleMagicDespellLoadedResTable);
        frame.drawModel->flags = 8;
        frame.drawModel->uvScroll = 0;
        frame.drawModel->fadeLevel = 128;
        frame.drawModel->stateFlags = 0x20;
        frame.drawModel->texturePageBits = 0;
        if (frame.slot->frameCounter < 8) {
            frame.drawModel->fadeLevel -= (short)(8 - frame.slot->frameCounter << 4);
        }
        g_BattleFxActiveDrawListPtr = BattleFx_SubmitModelDraw(frame.drawModel, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleFxActiveDrawListPtr);
    } else {
        RefreshGlobalTransformState();
        Gfx_SetPsxPrimQuadState(9, 1, (GfxPsxSpriteQuadState *)(Gfx_ModelTableGetSpriteObject(0, g_BattleMagicDespellLoadedResTable)));
        Gfx_SetPsxPrimQuadState(0xB, 1, (GfxPsxSpriteQuadState *)(Gfx_ModelTableGetSpriteObject(1, g_BattleMagicDespellLoadedResTable)));
        frame.timelineRecord = (BattleFxDespellFragment *)Gfx_GetPsxScratchpadPtr(0);
        frame.timelineRecord->effectData = &g_BattleMagicDespellEffectData;
        frame.timelineRecord->drawList = g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED;
        frame.timelineRecord->scaleShift = 0xC;
        frame.timelineRecord->primPtr = Gfx_GetPsxPacketScratchPtr();
        frame.timelineRecord->pageSlot = frame.slot->fragmentSlot;
        g_BattleFxActiveDrawListPtr = BattleFx_MagicDespellDrawPsxFragmentStream(frame.timelineRecord, frame.slot->frameCounter - 0x21);
    }
    if (frame.slot->frameCounter >= 53) {
        frame.slot->ownerSlot = BATTLE_TASK_FREE;
    }
    if (g_BattleIsPaused != 0) {
        return;
    }
    if (frame.slot->frameCounter == 44) {
        Battle_PostActorHitOrHurtMessage(frame.slot->actorIndex);
    }
    if (frame.slot->frameCounter == 31) {
        BattleFx_StartScreenFlashRamp(1);
    }
    if (frame.slot->frameCounter == 32) {
        BattleFx_FadeOutScreenFlashRamp(4);
    }
    frame.slot->angle += frame.slot->angleSpeed;
    (frame.slot->frameCounter)++;
}

/* Renders PSX polygon fragment stream for Death Sentence. */
// FUNCTION: FF7 0x00575fb7
int __cdecl BattleFx_MagicDespellDrawPsxFragmentStream(BattleFxDespellFragment *fragment, int shade)
{
    int dataBase;
    int *triPacket;

    dataBase = (int)fragment->effectData + 4;
    triPacket = (int *)(dataBase + *fragment->effectData);
    fragment->flags = *triPacket & 0xFFFF0000;
    fragment->bufferIdx = 0;
    triPacket = BattleFx_MagicDespellDrawPsxTexturedFragmentTriangles(fragment, (unsigned char *)dataBase, triPacket, shade);
    triPacket = BattleFx_MagicDespellDrawPsxTexturedFragmentQuads(fragment, (unsigned char *)dataBase, triPacket, shade);
    return fragment->primPtr;
}

/* Renders textured triangle fragments for Death Sentence. */
// FUNCTION: FF7 0x0057602f
int * __cdecl BattleFx_MagicDespellDrawPsxTexturedFragmentTriangles(BattleFxDespellFragment *fragment, unsigned char *vertexBase, int *packet, int shade)
{
    /* The unused locals keep the original frame size. */
    int auxColor;
    BattleFxTexturedTriRecord *recordPtr;
    int xDelta;
    BattleFxDespellTexturedTriPrim *stepPrim;
    int fragY, fragZ, rawIndex, bufferIdx, pageSlot, y, numTris, scaleShift;

    numTris = *packet & 0xFFFF;
    bufferIdx = fragment->bufferIdx;
    pageSlot = fragment->pageSlot;
    scaleShift = 0xE - fragment->scaleShift;
    if (shade >= 4) {
        auxColor = (shade - 4) * 657930;
        if (auxColor > 0x808080) {
            auxColor = 0x808080;
        }
        auxColor = 0x808080 - auxColor | 0x26000000;
    } else {
        auxColor = 0x26808080;
    }
    recordPtr = (BattleFxTexturedTriRecord *)(packet + 1);
    stepPrim = (BattleFxDespellTexturedTriPrim *)(fragment->primPtr);
    for (rawIndex = 0; rawIndex < numTris; rawIndex++, bufferIdx++, recordPtr++) {
        fragment->vertex[0] = *(BattleFxDespellVertex *)(vertexBase + recordPtr->vertexOffset0);
        fragment->vertex[1] = *(BattleFxDespellVertex *)(vertexBase + recordPtr->vertexOffset1);
        fragment->vertex[2] = *(BattleFxDespellVertex *)(vertexBase + recordPtr->vertexOffset2);
        xDelta = ((BattleFxDespellFragmentPage *)g_BattleMagicDespellFragmentBuffer)[pageSlot].face[bufferIdx].posX;
        fragY = ((BattleFxDespellFragmentPage *)g_BattleMagicDespellFragmentBuffer)[pageSlot].face[bufferIdx].posY;
        fragZ = ((BattleFxDespellFragmentPage *)g_BattleMagicDespellFragmentBuffer)[pageSlot].face[bufferIdx].posZ;
        if (g_BattleIsPaused == 0) {
            ((BattleFxDespellFragmentPage *)g_BattleMagicDespellFragmentBuffer)[pageSlot].face[bufferIdx].posX += ((BattleFxDespellFragmentPage *)g_BattleMagicDespellFragmentBuffer)[pageSlot].face[bufferIdx].stepX;
            ((BattleFxDespellFragmentPage *)g_BattleMagicDespellFragmentBuffer)[pageSlot].face[bufferIdx].posY += ((BattleFxDespellFragmentPage *)g_BattleMagicDespellFragmentBuffer)[pageSlot].face[bufferIdx].stepY;
            ((BattleFxDespellFragmentPage *)g_BattleMagicDespellFragmentBuffer)[pageSlot].face[bufferIdx].posZ += ((BattleFxDespellFragmentPage *)g_BattleMagicDespellFragmentBuffer)[pageSlot].face[bufferIdx].stepZ;
        }
        fragment->vertex[0].x += xDelta;
        fragment->vertex[0].y += fragY;
        fragment->vertex[0].z += fragZ;
        fragment->vertex[1].x += xDelta;
        fragment->vertex[1].y += fragY;
        fragment->vertex[1].z += fragZ;
        fragment->vertex[2].x += xDelta;
        fragment->vertex[2].y += fragY;
        fragment->vertex[2].z += fragZ;
        StoreDeferredDrawArgs(fragment->vertex, fragment->vertex + 1, fragment->vertex + 2);
        ApplyDeferredDrawArgs();
        stepPrim->colorCmd = stepPrim->colorCmd & 0xFFFFFF | 0x7000000;
        stepPrim->colorVec.cd = 0x24;
        stepPrim->color = auxColor;
        stepPrim->flags = recordPtr->uv1 | fragment->flags;
        stepPrim->uv0Clut = recordPtr->uv0Clut;
        stepPrim->uv2 = recordPtr->uv2;
        Gfx_PsxStoreFrontFacing(&fragment->frontFacing);
        Gfx_ReadTransformOrderingDepth2(&fragment->orderingDepth);
        Gfx_DrawPsxPrimitive(stepPrim);
    }
    fragment->bufferIdx = bufferIdx;
    return (int *)recordPtr;
}

/* Renders textured quad fragments for Death Sentence. */
// FUNCTION: FF7 0x0057640d
int * __cdecl BattleFx_MagicDespellDrawPsxTexturedFragmentQuads(BattleFxDespellFragment *fragment, unsigned char *vertexBase, int *quadList, int fadeLevel)
{
    /* The unused locals keep the original frame size. */
    int auxColor;
    BattleFxShardQuadSlot *recordPtr;
    int velX;
    BattleFxDespellTexturedQuadPrim *stepPrim;
    int srcDeltaY, dz4, quadIndex, mainSlotIndex, x, y, numQuads, depthLevel;

    numQuads = *quadList & 0xFFFF;
    mainSlotIndex = fragment->bufferIdx;
    x = fragment->pageSlot;
    depthLevel = 0xE - fragment->scaleShift;
    if (fadeLevel >= 4) {
        auxColor = (fadeLevel - 4) * 657930;
        if (auxColor > 0x808080) {
            auxColor = 0x808080;
        }
        auxColor = 0x808080 - auxColor | 0x2E000000;
    } else {
        auxColor = 0x2E808080;
    }
    recordPtr = (BattleFxShardQuadSlot *)(quadList + 1);
    stepPrim = (BattleFxDespellTexturedQuadPrim *)(fragment->primPtr);
    for (quadIndex = 0; quadIndex < numQuads; quadIndex++, mainSlotIndex++, recordPtr++) {
        fragment->vertex[0] = *(BattleFxDespellVertex *)(vertexBase + recordPtr->vertex0Offset);
        fragment->vertex[1] = *(BattleFxDespellVertex *)(vertexBase + recordPtr->vertex1Offset);
        fragment->vertex[2] = *(BattleFxDespellVertex *)(vertexBase + recordPtr->vertex2Offset);
        fragment->vertex[3] = *(BattleFxDespellVertex *)(vertexBase + recordPtr->vertex3Offset);
        velX = ((BattleFxDespellFragmentPage *)g_BattleMagicDespellFragmentBuffer)[x].face[mainSlotIndex].posX;
        srcDeltaY = ((BattleFxDespellFragmentPage *)g_BattleMagicDespellFragmentBuffer)[x].face[mainSlotIndex].posY;
        dz4 = ((BattleFxDespellFragmentPage *)g_BattleMagicDespellFragmentBuffer)[x].face[mainSlotIndex].posZ;
        if (g_BattleIsPaused == 0) {
            ((BattleFxDespellFragmentPage *)g_BattleMagicDespellFragmentBuffer)[x].face[mainSlotIndex].posX += ((BattleFxDespellFragmentPage *)g_BattleMagicDespellFragmentBuffer)[x].face[mainSlotIndex].stepX;
            ((BattleFxDespellFragmentPage *)g_BattleMagicDespellFragmentBuffer)[x].face[mainSlotIndex].posY += ((BattleFxDespellFragmentPage *)g_BattleMagicDespellFragmentBuffer)[x].face[mainSlotIndex].stepY;
            ((BattleFxDespellFragmentPage *)g_BattleMagicDespellFragmentBuffer)[x].face[mainSlotIndex].posZ += ((BattleFxDespellFragmentPage *)g_BattleMagicDespellFragmentBuffer)[x].face[mainSlotIndex].stepZ;
        }
        fragment->vertex[0].x += velX;
        fragment->vertex[0].y += srcDeltaY;
        fragment->vertex[0].z += dz4;
        fragment->vertex[1].x += velX;
        fragment->vertex[1].y += srcDeltaY;
        fragment->vertex[1].z += dz4;
        fragment->vertex[2].x += velX;
        fragment->vertex[2].y += srcDeltaY;
        fragment->vertex[2].z += dz4;
        fragment->vertex[3].x += velX;
        fragment->vertex[3].y += srcDeltaY;
        fragment->vertex[3].z += dz4;
        StoreDeferredDrawArgs(fragment->vertex, fragment->vertex + 1, fragment->vertex + 2);
        ApplyDeferredDrawArgs();
        stepPrim->colorCmd = stepPrim->colorCmd & 0xFFFFFF | 0x9000000;
        stepPrim->colorVec.cd = 0x2C;
        stepPrim->color = auxColor;
        stepPrim->flags = recordPtr->flags | fragment->flags;
        stepPrim->uv0Clut = recordPtr->uv0Clut;
        stepPrim->uv2 = recordPtr->uv2;
        stepPrim->uv3 = recordPtr->uv3;
        Gfx_PsxStoreFrontFacing(&fragment->frontFacing);
        SetPendingResourceHandle((GfxPsxShortVertexSlot *)&fragment->vertex[3]);
        ApplyPendingResourceHandle();
        Gfx_ReadTransformOrderingDepth2(&fragment->orderingDepth);
        Gfx_DrawPsxPrimitive(stepPrim);
    }
    fragment->bufferIdx = mainSlotIndex;
    return (int *)recordPtr;
}

/* Animates camera-facing fading model for Death Sentence. */
// FUNCTION: FF7 0x0057687a
void __cdecl BattleFx_MagicDespellCameraOffsetFadeModelTask(void)
{
#pragma pack(push, 1)
    /* Locals by stack slot: see FRAME UNION in lib/codegen.h. */
    union {
        unsigned char storage[124];
        struct { unsigned char pad_to_8[0x8]; BattleFxDespellFadeModelSlot *slot; };
        struct { unsigned char pad_to_C[0xC]; SVECTOR pos; };
        struct { unsigned char pad_to_14[0x14]; VECTOR rel; };
        struct { unsigned char pad_to_24[0x24]; PsxMatrix axisMatrix; };
        struct { unsigned char pad_to_44[0x44]; VECTOR axis; };
        struct { unsigned char pad_to_54[0x54]; VECTOR relNorm; };
        struct { unsigned char pad_to_64[0x64]; int angleBetween; };
        struct { unsigned char pad_to_68[0x68]; BattleFxModelDraw *drawModel; };
    } frame;
#pragma pack(pop)

    frame.slot = (BattleFxDespellFadeModelSlot *)BATTLE_CURRENT_TASK_SLOT;
    frame.pos.vx = 0;
    frame.pos.vy = 0;
    frame.pos.vz = -frame.slot->offsetZ;
    frame.rel.vx = g_BattleCameraPosition.cameraPosX - frame.slot->posX;
    frame.rel.vy = 0;
    frame.rel.vz = g_BattleCameraPosZ - frame.slot->posZ;
    NormalizeVectorFixed(&frame.rel, &frame.relNorm);
    frame.angleBetween = ComputeAngleBetweenVectors(&g_BattleMagicDespellReferenceVector.vector1, &frame.relNorm, &frame.axis);
    Gte_BuildAxisAngleMatrix(frame.angleBetween, &frame.axisMatrix, &frame.axis);
    TransformVectorToInt16(&frame.axisMatrix, &frame.pos, &frame.pos.vx);
    frame.pos.vx += frame.slot->posX;
    frame.pos.vy += frame.slot->posY;
    frame.pos.vz += frame.slot->posZ;
    BattleFx_InstallBillboardMatrix(&frame.pos, (short)frame.slot->scale, 0);
    frame.drawModel = (BattleFxModelDraw *)Gfx_GetPsxScratchpadPtr(0);
    frame.drawModel->modelGroup = Gfx_ModelTableGetRenderObject(4, g_BattleMagicDespellLoadedResTable);
    frame.drawModel->flags = 0x88;
    frame.drawModel->uvScroll = 0;
    frame.drawModel->fadeLevel = 0;
    frame.drawModel->stateFlags = 0;
    frame.drawModel->texturePageBits = 0;
    if (frame.slot->frameCounter < 8) {
        frame.drawModel->fadeLevel = 8 - frame.slot->frameCounter << 9;
    } else if (frame.slot->frameCounter >= 43) {
        frame.drawModel->fadeLevel = frame.slot->frameCounter - 43 << 9;
    }
    if (frame.drawModel->fadeLevel > 4096) {
        frame.drawModel->fadeLevel = 4096;
    }
    SetDrawColorRGB(0, 0, 0);
    g_BattleFxActiveDrawListPtr = BattleFx_SubmitModelDraw(frame.drawModel, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleFxActiveDrawListPtr);
    if (frame.slot->frameCounter >= 51) {
        frame.slot->ownerSlot = BATTLE_TASK_FREE;
    }
    if (g_BattleIsPaused != 0) {
        return;
    }
    (frame.slot->frameCounter)++;
}

/* Spawns camera-facing model tasks for Death Sentence. */
// FUNCTION: FF7 0x00576a84
void __cdecl BattleFx_MagicDespellSpawnCameraFacingModelsTask(void)
{
    BattleFxMagicDespellModelState *pChild;
    BattleFxDespellModelSpawner *task;

    if (g_BattleIsPaused != 0) {
        return;
    }
    task = (BattleFxDespellModelSpawner *)BATTLE_CURRENT_TASK_SLOT;
    if (task->frameCount == g_BattleMagicDespellFrameThresholds[task->stage] && task->stage < 4) {
        pChild = (BattleFxMagicDespellModelState *)BATTLE_NEW_TASK_SLOT(BattleFx_MagicDespellDrawCameraFacingModelTask);
        pChild->pos = task->pos;
        pChild->angle = task->stage << 10;
        pChild->angleSpeed = 0x80;
        pChild->offsetZ = task->zDepth;
        pChild->size = (task->size >> 1) + (task->size >> 2);
        pChild->scale = task->scale;
        pChild->tiltSpeed = task->size >> 3;
        pChild->duration = 24 - g_BattleMagicDespellFrameThresholds[task->stage] + 26;
        pChild->stage = task->stage;
        (task->stage)++;
    }
    if (task->stage >= 4) {
        task->ownerSlot = BATTLE_TASK_FREE;
    }
    (task->frameCount)++;
}

/* Animates and renders camera-facing model for Death Sentence. */
// FUNCTION: FF7 0x00576bd6
void __cdecl BattleFx_MagicDespellDrawCameraFacingModelTask(void)
{
#pragma pack(push, 1)
    /* Locals by stack slot: see FRAME UNION in lib/codegen.h. */
    union {
        unsigned char storage[156];
        SVECTOR rot;
        struct { unsigned char pad_to_8[0x8]; BattleFxDespellBillboardSlot *slot; };
        struct { unsigned char pad_to_C[0xC]; SVECTOR offset; };
        struct { unsigned char pad_to_14[0x14]; VECTOR rel; };
        struct { unsigned char pad_to_24[0x24]; PsxMatrix axisMatrix; };
        struct { unsigned char pad_to_44[0x44]; PsxMatrix rotMatrix; };
        struct { unsigned char pad_to_64[0x64]; VECTOR axis; };
        struct { unsigned char pad_to_74[0x74]; VECTOR relNorm; };
        struct { unsigned char pad_to_84[0x84]; int angleBetween; };
        struct { unsigned char pad_to_88[0x88]; BattleFxModelDraw *drawModel; };
        struct { unsigned char pad_to_8C[0x8C]; VECTOR scaleArg; };
    } frame;
#pragma pack(pop)

    frame.slot = (BattleFxDespellBillboardSlot *)BATTLE_CURRENT_TASK_SLOT;
    frame.rot.vx = 0;
    frame.rot.vy = 0;
    frame.rot.vz = frame.slot->angle;
    RotMatrixXYZ(&frame.rot, &frame.rotMatrix);
    frame.offset.vx = 0;
    frame.offset.vy = -frame.slot->tilt;
    frame.offset.vz = -frame.slot->offsetZ;
    TransformVectorToInt16(&frame.rotMatrix, &frame.offset, &frame.offset.vx);
    frame.rel.vx = g_BattleCameraPosition.cameraPosX - frame.slot->posX;
    frame.rel.vy = 0;
    frame.rel.vz = g_BattleCameraPosZ - frame.slot->posZ;
    NormalizeVectorFixed(&frame.rel, &frame.relNorm);
    frame.angleBetween = ComputeAngleBetweenVectors((VECTOR *)&g_BattleMagicDespellReferenceVector.vector2, &frame.relNorm, &frame.axis);
    Gte_BuildAxisAngleMatrix(frame.angleBetween, &frame.axisMatrix, &frame.axis);
    ConcatMatrixPreservingTranslation(&frame.axisMatrix, &frame.rotMatrix, &frame.rotMatrix);
    ApplyMatrixToSVectorInt32(&frame.axisMatrix, &frame.offset, frame.rotMatrix.t);
    frame.rotMatrix.t[0] += frame.slot->posX;
    frame.rotMatrix.t[1] += frame.slot->posY;
    frame.rotMatrix.t[2] += frame.slot->posZ;
    frame.scaleArg.vz = frame.slot->scale;
    frame.scaleArg.vy = frame.scaleArg.vz;
    frame.scaleArg.vx = frame.scaleArg.vy;
    ScaleMatrix(&frame.rotMatrix, &frame.scaleArg);
    MultiplyMatrix(&g_BattleCameraTransform, &frame.rotMatrix, &frame.rotMatrix);
    SetRotMatrix(&frame.rotMatrix);
    SetTransMatrix(&frame.rotMatrix);
    frame.drawModel = (BattleFxModelDraw *)Gfx_GetPsxScratchpadPtr(0);
    frame.drawModel->modelGroup = Gfx_ModelTableGetRenderObject(2, g_BattleMagicDespellLoadedResTable);
    frame.drawModel->flags = 8;
    frame.drawModel->uvScroll = 0;
    frame.drawModel->fadeLevel = 128;
    frame.drawModel->stateFlags = 0x20;
    frame.drawModel->texturePageBits = 0;
    if (frame.slot->frameCounter < 8) {
        frame.drawModel->fadeLevel -= (short)(8 - frame.slot->frameCounter << 4);
    } else if (frame.slot->frameCounter >= frame.slot->duration - 8) {
        frame.drawModel->fadeLevel -= (short)(frame.slot->frameCounter - (frame.slot->duration - 8) << 4);
    }
    g_BattleFxActiveDrawListPtr = BattleFx_SubmitModelDraw(frame.drawModel, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleFxActiveDrawListPtr);
    if (frame.slot->frameCounter >= frame.slot->duration) {
        frame.slot->ownerSlot = BATTLE_TASK_FREE;
    }
    if (g_BattleIsPaused != 0) {
        return;
    }
    if (frame.slot->frameCounter >= frame.slot->duration - 0x11) {
        frame.slot->angle += frame.slot->angleSpeed;
        frame.slot->tilt += frame.slot->tiltSpeed;
    }
    (frame.slot->frameCounter)++;
}
} /* extern "C" */
