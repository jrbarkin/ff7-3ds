// src/ff7/src/battle/battle_fx_magic_bio3.cpp
/* Magic Effect [41]: Bio3 (Japanese: バイオガ Bioga, dev tag: "MAGIC/BIO3") */
// Original: unknown (no retail __FILE__ path names this TU)
// Contents: Battle visual effect for the Bio3 magic: a wobbling, deformed PSX mesh with Gouraud
//   shading, a pulsing scaled model, and rising fading sprites for each target.

/* C++ TU (retail .cpp); extern "C" keeps C symbol linkage. */
#include "ff7/battle_tasks.h"
#include "lib/enums/sound.h"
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
struct GfxPsxShortVertexSlot;
struct GfxPsxSpriteQuadState;
struct BattleFxProceduralMesh;
struct BattleFxModelDraw;
// GLOBAL: FF7 0x008df840
unsigned char g_BattleFxMagicBio3DataPool[41728] EXE_DATA;
// GLOBAL: FF7 0x008e9b40
int g_BattleMagicBio3_ResourceDef = 0x008DF840;
#define g_BattleMagicBio3_ResourceDefs (&g_BattleMagicBio3_ResourceDef)
// clang-format off
int g_BattleMagicBio3_ResourceDefHeadPtr[1] = {
    (int)((char *)&g_BattleFxMagicBio3DataPool + 0xa30)
};
int g_BattleMagicBio3_ResourceDefDataTail[14] = {
    (int)((char *)&g_BattleFxMagicBio3DataPool + 0x1460), (int)((char *)&g_BattleFxMagicBio3DataPool + 0x1e90), (int)((char *)&g_BattleFxMagicBio3DataPool + 0x28c0), (int)((char *)&g_BattleFxMagicBio3DataPool + 0x32f0), (int)((char *)&g_BattleFxMagicBio3DataPool + 0x3d20), (int)((char *)&g_BattleFxMagicBio3DataPool + 0x4750),
    (int)((char *)&g_BattleFxMagicBio3DataPool + 0x5180), (int)((char *)&g_BattleFxMagicBio3DataPool + 0x5bb0), (int)((char *)&g_BattleFxMagicBio3DataPool + 0x65e0), (int)((char *)&g_BattleFxMagicBio3DataPool + 0x7010), (int)((char *)&g_BattleFxMagicBio3DataPool + 0x7a40), (int)((char *)&g_BattleFxMagicBio3DataPool + 0x8470),
    (int)((char *)&g_BattleFxMagicBio3DataPool + 0x8ea0), (int)((char *)&g_BattleFxMagicBio3DataPool + 0x98d0)
};
// GLOBAL: FF7 0x008e9b80
unsigned char g_rawData_008e9b80[676] EXE_DATA;
unsigned char g_rawData_008e9e24[4] = {0x00, 0x00, 0x0c, 0x00};
// GLOBAL: FF7 0x008e9e28
unsigned char g_rawData_008e9e28[1292] EXE_DATA;
// GLOBAL: FF7 0x008ea338
unsigned char g_BattleFxMagicBio3DataPool2[700] EXE_DATA;
unsigned char g_rawData_008ea5f4[4] = {0x00, 0x00, 0x0c, 0x00};
// GLOBAL: FF7 0x008ea5f8
unsigned char g_rawData_008ea5f8[1332] EXE_DATA;
// GLOBAL: FF7 0x008eab30
unsigned char g_BattleFxMagicBio3DataPool3[700] EXE_DATA;
unsigned char g_rawData_008eadec[4] = {0x00, 0x00, 0x0d, 0x00};
// GLOBAL: FF7 0x008eadf0
unsigned char g_rawData_008eadf0[1308] EXE_DATA;
// GLOBAL: FF7 0x008eb310
unsigned char g_BattleFxMagicBio3DataPool4[644] EXE_DATA;
unsigned char g_rawData_008eb594[4] = {0x00, 0x00, 0x0e, 0x00};
// GLOBAL: FF7 0x008eb598
unsigned char g_rawData_008eb598[1256] EXE_DATA;
// GLOBAL: FF7 0x008eba80
unsigned char g_rawData_008eba80[676] EXE_DATA;
unsigned char g_rawData_008ebd24[4] = {0x00, 0x00, 0x0c, 0x00};
// GLOBAL: FF7 0x008ebd28
unsigned char g_rawData_008ebd28[1292] EXE_DATA;
// GLOBAL: FF7 0x008ec238
unsigned char g_BattleFxMagicBio3DataPool5[700] EXE_DATA;
unsigned char g_rawData_008ec4f4[4] = {0x00, 0x00, 0x0c, 0x00};
// GLOBAL: FF7 0x008ec4f8
unsigned char g_rawData_008ec4f8[1332] EXE_DATA;
// GLOBAL: FF7 0x008eca30
unsigned char g_BattleFxMagicBio3DataPool6[700] EXE_DATA;
unsigned char g_rawData_008eccec[4] = {0x00, 0x00, 0x0d, 0x00};
// GLOBAL: FF7 0x008eccf0
unsigned char g_rawData_008eccf0[1308] EXE_DATA;
// GLOBAL: FF7 0x008ed210
unsigned char g_BattleFxMagicBio3DataPool7[644] EXE_DATA;
unsigned char g_rawData_008ed494[4] = {0x00, 0x00, 0x0e, 0x00};
// GLOBAL: FF7 0x008ed498
unsigned char g_rawData_008ed498[1256] EXE_DATA;
// GLOBAL: FF7 0x008ed980
int g_BattleMagicBio3_ResourceRequests = 0x006400B1;
int g_BattleMagicBio3_ResourceRequestsHeadPtr[1] = {
    (int)((char *)&g_BattleFxMagicBio3ResourceNames + 0x0)
};
// GLOBAL: FF7 0x008ed988
int g_BattleMagicBio3_ResourceRequestsDataTail[48] EXE_DATA = {
    0x0, 0x0, 0x0, 0, (int)((char *)&g_BattleFxMagicBio3ResourceNames + 0x8), (int)((char *)&g_BattleFxMagicBio3ResourceNames + 0x18),
    0x0, 0x0, 0, (int)((char *)&g_BattleFxMagicBio3ResourceNames + 0x24), 0x0, 0x0,
    0x0, 0, (int)((char *)&g_BattleFxMagicBio3ResourceNames + 0x34), 0x0, 0x0, 0x0,
    0, (int)((char *)&g_BattleFxMagicBio3ResourceNames + 0x44), 0x0, 0x0, 0x0, 0,
    (int)((char *)&g_BattleFxMagicBio3ResourceNames + 0x54), 0x0, 0x0, 0x0, 0, (int)((char *)&g_BattleFxMagicBio3ResourceNames + 0x64),
    0x0, 0x0, 0x0, 0, (int)((char *)&g_BattleFxMagicBio3ResourceNames + 0x74), 0x0,
    0x0, 0x0, 0, (int)((char *)&g_BattleFxMagicBio3ResourceNames + 0x84), 0x0, 0x0,
    0x0, 0, (int)((char *)&g_BattleFxMagicBio3ResourceNames + 0x94), 0x0, 0x0, 0x0
};
// GLOBAL: FF7 0x008eda48
unsigned char g_BattleMagicBio3_ModelData1[8] EXE_DATA;
// clang-format on
// GLOBAL: FF7 0x008eda50
unsigned char g_rawData_008eda50[8] EXE_DATA;
// GLOBAL: FF7 0x008eda58
int g_BattleMagicBio3_ModelTable1 = 0x008E9B80;
#define g_BattleMagicBio3_ModelTable1Ptrs (&g_BattleMagicBio3_ModelTable1)
int g_BattleMagicBio3_ModelTable1HeadPtr[1] = {
    (int)((char *)&g_BattleFxMagicBio3DataPool2 + 0x0)};
int g_BattleMagicBio3_ModelTable1DataTail[2] = {
    (int)((char *)&g_BattleFxMagicBio3DataPool3 + 0x0), (int)((char *)&g_BattleFxMagicBio3DataPool4 + 0x0)};
// GLOBAL: FF7 0x008eda68
int g_BattleMagicBio3_ModelTable2 = 0x008EBA80;
#define g_BattleMagicBio3_ModelTable2Ptrs (&g_BattleMagicBio3_ModelTable2)
int g_BattleMagicBio3_ModelTable2HeadPtr[1] = {
    (int)((char *)&g_BattleFxMagicBio3DataPool5 + 0x0)};
int g_BattleMagicBio3_ModelTable2DataTail[2] = {
    (int)((char *)&g_BattleFxMagicBio3DataPool6 + 0x0), (int)((char *)&g_BattleFxMagicBio3DataPool7 + 0x0)};
// unbounded indexed reads). The span runs to the next named definition of the TU; the TU's pieces
// inside 0x8eda78..0x8eda88 are aliases.
// GLOBAL: FF7 0x008eda78
int g_BattleMagicBio3_Indices1[4] EXE_DATA;
// unbounded indexed reads). The span runs to the next named definition of the TU; the TU's pieces
// inside 0x8eda88..0x8eda98 are aliases.
// GLOBAL: FF7 0x008eda88
int g_BattleMagicBio3_Indices2[4] EXE_DATA;
// GLOBAL: FF7 0x008eda98
// PORT(arm): retail placed this 8 bytes before the next global (matrix overlay); GCC packs 4. Keep 8-byte spacing.
short __attribute__((aligned(8))) g_BattleMagicBio3_WobbleMatrix = 4096;
// GLOBAL: FF7 0x008edaa0
// PORT(arm): retail placed this 8 bytes before the next global (matrix overlay); GCC packs 4. Keep 8-byte spacing.
short __attribute__((aligned(8))) g_BattleMagicBio3_WobbleMatrixM11[4] EXE_DATA;
// clang-format off
// GLOBAL: FF7 0x008edaa8
unsigned char g_rawData_008edaa8[16] EXE_DATA;
// GLOBAL: FF7 0x008edab8
unsigned char g_BattleMagicBio3_ModelData2[8] EXE_DATA;
// GLOBAL: FF7 0x008edac0
unsigned char g_rawData_008edac0[8] EXE_DATA;
// GLOBAL: FF7 0x008edac8
struct BattleMagicBio3_SpriteDrawReq1 g_BattleMagicBio3_SpriteDrawReq1 EXE_DATA;
// GLOBAL: FF7 0x008edae8
struct BattleMagicBio3_SpriteDrawReq2 g_BattleMagicBio3_SpriteDrawReq2 EXE_DATA;
// GLOBAL: FF7 0x008edb00
struct BattleMagicBio3_SpriteDrawReq3 g_BattleMagicBio3_SpriteDrawReq3 EXE_DATA;
unsigned char g_BattleFxMagicBio3ResourceNames[164] =
    "00.RSD\0\0"
    "BIOGA102.TIM\0\0\0\0"
    "BIO_A.SPT\0\0\0"
    "BIOGA100.TIM\0\0\0\0"
    "BIOGA100.TIM\0\0\0\0"
    "BIOGA100.TIM\0\0\0\0"
    "BIOGA100.TIM\0\0\0\0"
    "BIOGA101.TIM\0\0\0\0"
    "BIOGA101.TIM\0\0\0\0"
    "BIOGA102.TIM\0\0\0\0"
    "BIOGA102.TIM";
// clang-format on
// GLOBAL: FF7 0x00bd5b04
int g_BattleMagicBio3_DrawListHandle = 0;
// GLOBAL: FF7 0x00bd5b08
int g_BattleMagicBio3_PolySetIndex = 0;
// GLOBAL: FF7 0x00bd5b0c
struct GfxTableCursor *g_BattleMagicBio3_LoadedModelTable = 0;
// clang-format on

#pragma intrinsic(abs)

#pragma intrinsic(memset)
#pragma intrinsic(memcpy)


/*
 * Loads resources for the Bio3 magic effect when not already loaded.
 */
// FUNCTION: FF7 0x005a2e60
void __cdecl BattleFx_MagicLoadResBio3(void)
{
    char pathBuf[200];
    GfxResourceRequest requestStorage;
    int kind;
    GfxModelTableBank *gfxCtx;
    GfxResourceRequest *requestPtr;
    int def;

    if (g_pBattle3dScene != 0 && g_BattleMagicBio3_LoadedModelTable == 0) {
        kind = 0xA;
        def = (int)&g_BattleMagicBio3_ResourceRequests;
        gfxCtx = (GfxModelTableBank *)(g_pBattle3dScene->modelTableBank);
        requestPtr = &requestStorage;
        Gfx_InitResourceRequest(requestPtr);
        requestPtr->groupTag = 0;
        // STRING: FF7 0x008edbac
        requestPtr->resourcePath = BattleFx_BuildResourcePath("MAGIC/BIO3", pathBuf);
        Gfx_LoadModelTableIfAbsent(kind, def, requestPtr, &g_BattleMagicBio3_LoadedModelTable, gfxCtx);
    }
}

/*
 * Entry point for Bio3 magic effect initializing execution.
 */
// FUNCTION: FF7 0x005a2ef0
void __cdecl BattleFx_MagicEnterBio3(int targetMask, int actorIdx)
{
    int entry;

    BattleFx_MagicLoadResBio3();
    entry = Gfx_ModelTableGetRenderObject(0, g_BattleMagicBio3_LoadedModelTable);
    if (entry != 0) {
        g_BattleMagicBio3_PolySetIndex = 0;
        Gfx_ForEachPolygonSetPart((DxGroupPartCallback)BattleFx_MagicBio3ReadPolygonSetVertexFloat, *(int *)((char *)entry + 4));
    }
    BattleFx_MagicBeginBio3(targetMask, actorIdx);
}

/*
 * Reads and converts a vertex float from a polygon set for Bio3.
 */
// FUNCTION: FF7 0x005a2f44
void __cdecl BattleFx_MagicBio3ReadPolygonSetVertexFloat(int index, int userData, BattleFxHellBomberEndVertex *outVec)
{
    int polySet;
    int yVal;
    int coordinateX;
    Vec3sPacked *vertexPointer;
    int zVal;

    polySet = g_BattleMagicBio3_ResourceDefs[g_BattleMagicBio3_PolySetIndex];
    vertexPointer = (Vec3sPacked *)(polySet + index * 8);
    coordinateX = vertexPointer->vx;
    outVec->posX = coordinateX;
    yVal = vertexPointer->vy;
    outVec->posY = yVal;
    zVal = vertexPointer->vz;
    outVec->posZ = zVal;
}

/*
 * Initializes targets and spawns timeline tasks for Bio3.
 */
// FUNCTION: FF7 0x005a2fa0
void __cdecl BattleFx_MagicBeginBio3(int targetMask, int actorIdx)
{
    int padSlot[3]; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */

    Battle_CreateBitPatternCallbackTask(targetMask, actorIdx, 0, BattleFx_MagicSpawnBio3PerTarget);
    Battle_DispatchSfxOpcodeDirect(SOUND_SFX_PLAY_1, Battle_ComputePanForEntity(targetMask), 0x5A);
}

/*
 * Spawns Bio3 wobbling mesh task for a single target.
 */
// FUNCTION: FF7 0x005a2fda
void __cdecl BattleFx_MagicSpawnBio3PerTarget(int actor)
{
    BattleFxBio3Task *task;

    task = (BattleFxBio3Task *)BATTLE_NEW_TASK_SLOT(BattleFx_MagicBio3TimelineTask);
    task->targetIndex = actor;
    Battle_GetBoneWorldPos(actor, g_BattleActorRecords[actor].targetBone, &task->posX);
    task->effectSize = Battle_GetActorScaledEffectSize(actor);
}

/*
 * Timeline task managing model scaling and sprite emission for Bio3.
 */
// FUNCTION: FF7 0x005a303f
void __cdecl BattleFx_MagicBio3TimelineTask(void)
{
    int stackWords; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    BattleFxBio3Slot *task;
    BattleFxBio3TimelineRecord *child;

    task = (BattleFxBio3Slot *)BATTLE_CURRENT_TASK_SLOT;
    if (g_BattleIsPaused != 0) {
        return;
    }
    if (task->step == 0) {
        child = (BattleFxBio3TimelineRecord *)BATTLE_NEW_TASK_SLOT(BattleFx_MagicBio3PulsingScaledModelTask);
        child->pos = task->base;
        child->scale = task->scale;
    }
    if (task->step >= 0 && task->step < 8 && task->step % 2 == 0) {
        child = (BattleFxBio3TimelineRecord *)BATTLE_NEW_TASK_SLOT(BattleFx_MagicBio3WobblingMeshTask);
        child->timer = task->step / 2;
        child->posX = task->baseX + (rand() % 2048) + -1024;
        child->posY = task->baseY + (rand() % 2048) + -1024;
        child->posZ = task->baseZ + (rand() % 2048) + -1024;
        child->scale = task->scale;
    }
    if (task->step == 0) {
        child = (BattleFxBio3TimelineRecord *)BATTLE_NEW_TASK_SLOT(BattleFx_MagicBio3RisingFadeSpriteEmitterTask);
        child->pos = task->base;
        child->scale = task->scale;
    }
    if (task->step == 30) {
        Battle_PostActorHitOrHurtMessage(task->recordType);
    }
    if (task->step == 30) {
        task->ownerSlot = BATTLE_TASK_FREE;
    }
    (task->step)++;
}

/*
 * Updates and animates the wobbling mesh deformation task for Bio3.
 */
// FUNCTION: FF7 0x005a322c
void __cdecl BattleFx_MagicBio3WobblingMeshTask(void)
{
    int stage;
    BattleFxMagicBio3Wobble *taskPtr;
    int calc;
    int i;
    int limit;
    BattleMagicBio3WobbleOffset *offsetsPtr;
    int clampedScale;
    BattleMagicBio3WobbleBase *pBases;
    int angleClamp;

    taskPtr = (BattleFxMagicBio3Wobble *)BATTLE_CURRENT_TASK_SLOT;
    g_BattleMagicBio3_WobbleMatrix = (SinFixed((taskPtr->phase + taskPtr->ownerSlot * 3) * 273) << 9 >> 12) + 0x1200;
    g_BattleMagicBio3_WobbleMatrixM11[0] = (SinFixed((taskPtr->phase + taskPtr->ownerSlot * 3) * 409) << 9 >> 12) + 0x1200;
    stage = taskPtr->phase;
    if (stage < 5) {
        g_BattleMagicBio3_WobbleMatrix = g_BattleMagicBio3_WobbleMatrix * taskPtr->phase / 5;
        g_BattleMagicBio3_WobbleMatrixM11[0] = g_BattleMagicBio3_WobbleMatrixM11[0] * taskPtr->phase / 5;
    } else {
        stage -= 5;
        if (stage < 20) { /* empty first arm: lib/codegen.h */
        } else {
            stage -= 20;
            if (stage < 10) {
                g_BattleMagicBio3_WobbleMatrix = g_BattleMagicBio3_WobbleMatrix * (0xA - stage) / 10;
                g_BattleMagicBio3_WobbleMatrixM11[0] = g_BattleMagicBio3_WobbleMatrixM11[0] * (0xA - stage) / 10;
            } else {
                taskPtr->ownerSlot = BATTLE_TASK_FREE;
                return;
            }
        }
    }
    calc = g_BattleMagicBio3_WobbleMatrix * taskPtr->ratio >> 12;
    if (calc <= 32767) {
        clampedScale = calc;
    } else {
        clampedScale = 0x7FFF;
    }
    g_BattleMagicBio3_WobbleMatrix = clampedScale;
    calc = g_BattleMagicBio3_WobbleMatrixM11[0] * taskPtr->ratio >> 12;
    if (calc <= 32767) {
        angleClamp = calc;
    } else {
        angleClamp = 0x7FFF;
    }
    g_BattleMagicBio3_WobbleMatrixM11[0] = angleClamp;
    offsetsPtr = (BattleMagicBio3WobbleOffset *)(g_BattleMagicBio3_ModelTable1Ptrs[taskPtr->ownerSlot] + 4);
    pBases = (BattleMagicBio3WobbleBase *)(g_BattleMagicBio3_ModelTable2Ptrs[taskPtr->ownerSlot] + 4);
    limit = *(int *)g_BattleMagicBio3_ModelTable1Ptrs[taskPtr->ownerSlot] / 8;
    for (i = 0; i < limit; i++) {
        offsetsPtr[i].offsetX = pBases[i].baseX + (SinFixed(i * 500 + taskPtr->phase * 300) * 0x32 >> 12);
        offsetsPtr[i].offsetY = pBases[i].baseY + (CosFixed(0) * 0 >> 12);
    }
    BattleFx_MakeViewSpacePointPushed(&taskPtr->posX, 0, (Vec3sPacked *)&g_BattleMagicBio3_WobbleMatrix);
    SetRotMatrix(&g_BattleMagicBio3_WobbleMatrix);
    SetTransMatrix(&g_BattleMagicBio3_WobbleMatrix);
    (*(int *)&g_BattleMagicBio3_ModelData1) = g_BattleMagicBio3_ModelTable1Ptrs[taskPtr->ownerSlot];
    RefreshGlobalTransformState();
    Gfx_SetPsxPrimQuadState(0xB, 4, (GfxPsxSpriteQuadState *)(Gfx_ModelTableGetSpriteObject(g_BattleMagicBio3_Indices1[taskPtr->ownerSlot], g_BattleMagicBio3_LoadedModelTable)));
    Gfx_SetPsxPrimQuadState(0xB, 1, (GfxPsxSpriteQuadState *)(Gfx_ModelTableGetSpriteObject(g_BattleMagicBio3_Indices2[taskPtr->ownerSlot], g_BattleMagicBio3_LoadedModelTable)));
    g_BattleMagicBio3_DrawListHandle = BattleFx_MagicBio3DrawPsxMesh((BattleFxProceduralMesh *)&g_BattleMagicBio3_ModelData1, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleMagicBio3_DrawListHandle);
    if (g_BattleIsPaused == 0) {
        (taskPtr->phase)++;
    }
}

/*
 * Renders the deformed PSX mesh with lighting and Gouraud shading for Bio3.
 */
// FUNCTION: FF7 0x005a357e
int __cdecl BattleFx_MagicBio3DrawPsxMesh(BattleFxProceduralMesh *mesh, int orderingTable, int depthShift, int packetCursor)
{
    int vtxA;
    int vtxB;
    int dataBase;
    int status;
    BattleFxBio3PsxPacket *localPrimC;
    BattleFxBio3PsxPacket *lastPrim;
    int bytes;
    BattleFxBio3Prim *primB;
    int padField; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    BattleFxBio3Prim *statusWord;
    int unused; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    unsigned short bits;
    int numPrims;
    int pC;
    int shade[2];
    int capMask;
    int n;
    BattleMagicBio3MeshRecord *dataPtr;

    dataBase = mesh->meshData + 4;
    dataPtr = (BattleMagicBio3MeshRecord *)(dataBase + *(int *)mesh->meshData);
    statusWord = (BattleFxBio3Prim *)Gfx_GetPsxPacketScratchPtr();
    numPrims = dataPtr->numPrims;
    dataPtr = (BattleMagicBio3MeshRecord *)((int)dataPtr + 2);
    bits = dataPtr->numPrims & 0x19F | mesh->attrBits;
    dataPtr = (BattleMagicBio3MeshRecord *)((int)dataPtr + 2);
    vtxA = dataBase + dataPtr->numPrims;
    vtxB = dataBase + dataPtr->vertexBOffset;
    pC = dataBase + dataPtr->vertexCOffset;
    for (n = 0; n < numPrims; n++) {
        StoreDeferredDrawArgs((const void *)vtxA, (const void *)vtxB, (const void *)pC);
        ApplyDeferredDrawArgs();
        vtxA = dataBase + dataPtr->vertexAOffset;
        vtxB = dataBase + dataPtr->shadeB;
        pC = dataBase + dataPtr->primOffset;
        Gfx_PsxStoreClearFlag(&capMask);
        if ((capMask & 0x60000) == 0) {
            if ((mesh->flags & 0x20) != 0) {
                status = 1;
            } else {
                Gfx_PsxStoreFrontFacing(&status);
            }
            if (status > 0) {
                statusWord->tag = 0x7000000;
                Gfx_ReadTransformOrderingDepth2(&bytes);
                statusWord->primWord = dataPtr->primWord;
                statusWord->vertexX = dataPtr->primParamA;
                statusWord->vertexY = dataPtr->primParamB;
                statusWord->bits = bits;
                if ((mesh->flags & 0x80) != 0) {
                    shade[0] = dataPtr->shadeA & 0xFF;
                    shade[0] = shade[0] << 0x10 | 0x24000000 | shade[0] << 8 | shade[0];
                    if (mesh->vertexShade != 0) {
                        Gfx_ShadePsxVertexColor((CVECTOR *)shade, mesh->vertexShade, &statusWord->color);
                        statusWord->color.cd = 0x24;
                    } else {
                        statusWord->colorCmd = shade[0];
                    }
                } else {
                    // PORT(arm): shade[0] was uninitialised here; retail's stack held vertexShade (see second pass).
                    shade[0] = mesh->vertexShade & 0xFF;
                    statusWord->colorCmd = shade[0] << 0x10 | 0x24000000 | shade[0] << 8 | shade[0];
                }
                if ((mesh->flags & 8) != 0) {
                    statusWord->color.cd |= 2;
                }
                Gfx_DrawPsxPrimitive(statusWord);
            }
        }
        dataPtr = (BattleMagicBio3MeshRecord *)((int)dataPtr + 0x10);
    }
    numPrims = dataPtr->numPrims;
    dataPtr = (BattleMagicBio3MeshRecord *)((int)dataPtr + 4);
    primB = statusWord;
    vtxA = dataBase + dataPtr->numPrims;
    vtxB = dataBase + dataPtr->vertexBOffset;
    pC = dataBase + dataPtr->vertexCOffset;
    for (n = 0; n < numPrims; n++) {
        StoreDeferredDrawArgs((const void *)vtxA, (const void *)vtxB, (const void *)pC);
        ApplyDeferredDrawArgs();
        vtxA = dataBase + dataPtr->primOffset;
        vtxB = dataBase + dataPtr->altVertexOffset;
        pC = dataBase + dataPtr->altPrimOffset;
        Gfx_PsxStoreClearFlag(&capMask);
        if ((capMask & 0x60000) == 0) {
            if ((mesh->flags & 0x20) != 0) {
                status = 1;
            } else {
                Gfx_PsxStoreFrontFacing(&status);
            }
            if (status >= 0) {
                SetPendingResourceHandle((GfxPsxShortVertexSlot *)(dataBase + dataPtr->shadeA));
                ApplyPendingResourceHandle();
                Gfx_ReadTransformOrderingDepth2(&bytes);
                primB->tag = 0x9000000;
                primB->primWord = dataPtr->primWord;
                primB->vertexX = dataPtr->primParamA;
                primB->vertexY = dataPtr->primParamB;
                primB->vertexAOffset = dataPtr->vertexAOffset;
                primB->bits = bits;
                if ((mesh->flags & 0x80) != 0) {
                    shade[0] = dataPtr->shadeB & 0xFF;
                    shade[0] = shade[0] << 0x10 | 0x2C000000 | shade[0] << 8 | shade[0];
                    if (mesh->vertexShade != 0) {
                        Gfx_ShadePsxVertexColor((CVECTOR *)shade, mesh->vertexShade, &primB->color);
                        primB->color.cd = 0x2C;
                    } else {
                        primB->colorCmd = shade[0];
                    }
                } else {
                    shade[0] = mesh->vertexShade & 0xFF;
                    primB->colorCmd = shade[0] << 0x10 | 0x2C000000 | shade[0] << 8 | shade[0];
                }
                if ((mesh->flags & 8) != 0) {
                    primB->color.cd |= 2;
                }
                Gfx_DrawPsxPrimitive(primB);
            }
        }
        dataPtr = (BattleMagicBio3MeshRecord *)((int)dataPtr + 0x14);
    }
    numPrims = dataPtr->numPrims;
    dataPtr = (BattleMagicBio3MeshRecord *)((int)dataPtr + 4);
    localPrimC = (BattleFxBio3PsxPacket *)primB;
    vtxA = dataBase + dataPtr->numPrims;
    vtxB = dataBase + dataPtr->vertexBOffset;
    pC = dataBase + dataPtr->vertexCOffset;
    for (n = 0; n < numPrims; n++) {
        StoreDeferredDrawArgs((const void *)vtxA, (const void *)vtxB, (const void *)pC);
        ApplyDeferredDrawArgs();
        vtxA = dataBase + dataPtr->primOffset;
        vtxB = dataBase + dataPtr->altVertexOffset;
        pC = dataBase + dataPtr->altPrimOffset;
        Gfx_PsxStoreClearFlag(&capMask);
        if ((capMask & 0x60000) == 0) {
            if ((mesh->flags & 0x20) != 0) {
                status = 1;
            } else {
                Gfx_PsxStoreFrontFacing(&status);
            }
            if (status >= 0) {
                localPrimC->tag = 0x6000000;
                Gfx_ReadTransformOrderingDepth2(&bytes);
                if (mesh->vertexShade != 0) {
                    Gfx_ShadePsxTriVertexColors(&dataPtr->color0, &dataPtr->color1, &dataPtr->color2, mesh->vertexShade, &localPrimC->color0, &localPrimC->color1, &localPrimC->color2);
                } else {
                    localPrimC->primWord = dataPtr->primWord;
                    localPrimC->colorWord = dataPtr->colorWord;
                    localPrimC->coordWord = dataPtr->coordWord;
                }
                if ((mesh->flags & 8) != 0) {
                    localPrimC->color0.cd |= 2;
                }
                Gfx_DrawPsxPrimitive(localPrimC);
            }
        }
        dataPtr = (BattleMagicBio3MeshRecord *)((int)dataPtr + 0x14);
    }
    numPrims = dataPtr->numPrims;
    dataPtr = (BattleMagicBio3MeshRecord *)((int)dataPtr + 4);
    lastPrim = localPrimC;
    vtxA = dataBase + dataPtr->numPrims;
    vtxB = dataBase + dataPtr->vertexBOffset;
    pC = dataBase + dataPtr->vertexCOffset;
    for (n = 0; n < numPrims; n++) {
        StoreDeferredDrawArgs((const void *)vtxA, (const void *)vtxB, (const void *)pC);
        ApplyDeferredDrawArgs();
        vtxA = dataBase + dataPtr->altPrimOffset;
        vtxB = dataBase + dataPtr->nextVertexBOffset;
        pC = dataBase + dataPtr->nextVertexCOffset;
        Gfx_PsxStoreClearFlag(&capMask);
        if ((capMask & 0x60000) == 0) {
            if ((mesh->flags & 0x20) != 0) {
                status = 1;
            } else {
                Gfx_PsxStoreFrontFacing(&status);
            }
            if (status >= 0) {
                SetPendingResourceHandle((GfxPsxShortVertexSlot *)(dataBase + dataPtr->shadeA));
                ApplyPendingResourceHandle();
                Gfx_ReadTransformOrderingDepth2(&bytes);
                lastPrim->tag = 0x8000000;
                if (mesh->vertexShade != 0) {
                    Gfx_ShadePsxTriVertexColors(&dataPtr->color0, &dataPtr->color1, &dataPtr->color2, mesh->vertexShade, &lastPrim->color0, &lastPrim->color1, &lastPrim->color2);
                    Gfx_ShadePsxVertexColor(&dataPtr->color3Vec, mesh->vertexShade, (CVECTOR *)&lastPrim->color3);
                } else {
                    lastPrim->primWord = dataPtr->primWord;
                    lastPrim->colorWord = dataPtr->colorWord;
                    lastPrim->coordWord = dataPtr->coordWord;
                    lastPrim->color3 = dataPtr->color3;
                }
                if ((mesh->flags & 8) != 0) {
                    lastPrim->color0.cd |= 2;
                }
                Gfx_DrawPsxPrimitive(lastPrim);
            }
        }
        dataPtr = (BattleMagicBio3MeshRecord *)((int)dataPtr + 0x18);
    }
    return (int)lastPrim;
}

/*
 * Renders and animates the pulsing scaled model effect for Bio3.
 */
// FUNCTION: FF7 0x005a3d8a
void __cdecl BattleFx_MagicBio3PulsingScaledModelTask(void)
{
    BattleFxFixedScaleVec *scaleVecPtr;
    int stage;
    int sinScale;
    int envelope;
    int stackWords[2]; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    BattleFxBio3PulsingModel *task;
    int padLocal; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    PsxMatrix *matrix;
    int clamped8;

    task = (BattleFxBio3PulsingModel *)BATTLE_CURRENT_TASK_SLOT;
    (*(int *)&g_BattleMagicBio3_ModelData2) = Gfx_ModelTableGetRenderObject(0, g_BattleMagicBio3_LoadedModelTable);
    matrix = (PsxMatrix *)Gfx_GetPsxScratchpadPtr(0);
    scaleVecPtr = (BattleFxFixedScaleVec *)((int)matrix + 0x1E);
    sinScale = (SinFixed(task->phase * 0x111) << 8 >> 13) + 0xE80;
    stage = task->phase;
    if (stage < 10) {
        envelope = (stage << 12) / 10;
    } else {
        stage -= 10;
        if (stage < 20) {
            envelope = 0x1000;
        } else {
            stage -= 20;
            if (stage < 10) {
                envelope = stage * -0x1000 / 10 + 0x1000;
            } else {
                task->ownerSlot = BATTLE_TASK_FREE;
                return;
            }
        }
    }
    sinScale = (sinScale * envelope >> 12) * task->scale >> 12;
    if (sinScale < 0x7FFF) {
        clamped8 = sinScale;
    } else {
        clamped8 = 0x7FFF;
    }
    scaleVecPtr->scaleZ = clamped8;
    scaleVecPtr->scaleY = clamped8;
    scaleVecPtr->scaleX = clamped8;
    if (g_BattleIsPaused == 0) {
        g_BattleMagicBio3_PolySetIndex = task->phase & 0xF;
        Gfx_ForEachPolygonSetPart((DxGroupPartCallback)BattleFx_MagicBio3ReadPolygonSetVertexFloat, *(int *)((char *)(*(int *)&g_BattleMagicBio3_ModelData2) + 4));
    }
    g_BattleMagicBio3_SpriteDrawReq1.transX = task->posX;
    g_BattleMagicBio3_SpriteDrawReq1.transY = task->posY;
    g_BattleMagicBio3_SpriteDrawReq1.transZ = task->posZ;
    MultiplyMatrix(&g_BattleCameraTransform, &g_BattleMagicBio3_SpriteDrawReq1, matrix);
    ScaleMatrix(matrix, scaleVecPtr);
    SetRotMatrix(matrix);
    SetTransMatrix(matrix);
    g_BattleMagicBio3_DrawListHandle = BattleFx_SubmitModelDraw((BattleFxModelDraw *)&g_BattleMagicBio3_ModelData2, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleMagicBio3_DrawListHandle);
    if (g_BattleIsPaused == 0) {
        (task->phase)++;
    }
}

/*
 * Emits rising fading sprite particles around target entities for Bio3.
 */
// FUNCTION: FF7 0x005a3f8c
void __cdecl BattleFx_MagicBio3RisingFadeSpriteEmitterTask(void)
{
    int sizeVal;
    BattleFxBio3RisingSpriteEmitter *taskPtr;
    BattleMagicBio3RisingSpriteRecord *sprite;
    int clamped;

    taskPtr = (BattleFxBio3RisingSpriteEmitter *)BATTLE_CURRENT_TASK_SLOT;
    if (g_BattleIsPaused != 0) {
        return;
    }
    if (taskPtr->frameCount % 1 == 0) {
        sprite = (BattleMagicBio3RisingSpriteRecord *)BATTLE_NEW_TASK_SLOT(BattleFx_MagicBio3RisingFadeSpriteTask);
        sprite->posX = taskPtr->posX + ((rand() % 2000 - 1000) * taskPtr->spread >> 12);
        sprite->heightY = 0;
        sprite->posY = taskPtr->posY + ((rand() % 2000 - 1000) * taskPtr->spread >> 12);
        sizeVal = (rand() % 2560 + 4096) * taskPtr->spread >> 12;
        if (sizeVal < 32768) {
            clamped = sizeVal;
        } else {
            clamped = 0x7FFF;
        }
        sprite->size = clamped;
        sprite->riseSpeed = rand() % 140 + 10;
    }
    (taskPtr->frameCount)++;
    if (taskPtr->frameCount >= 30) {
        taskPtr->ownerSlot = BATTLE_TASK_FREE;
    }
}

/*
 * Renders and steps a rising fading sprite particle for Bio3.
 */
// FUNCTION: FF7 0x005a40dd
void __cdecl BattleFx_MagicBio3RisingFadeSpriteTask(void)
{
    int localFrame;
    BattleFxBioRisingFadeSprite *task;

    task = (BattleFxBioRisingFadeSprite *)BATTLE_CURRENT_TASK_SLOT;
    g_BattleMagicBio3_SpriteDrawReq2.table = Gfx_ModelTableGetLoadedRecord(1, g_BattleMagicBio3_LoadedModelTable);
    g_BattleMagicBio3_SpriteDrawReq2.tableAlt = Gfx_ModelTableGetSpriteObject(1, g_BattleMagicBio3_LoadedModelTable);
    localFrame = task->frame;
    if (localFrame < 10) {
        g_BattleMagicBio3_SpriteDrawReq3.colorWord = 0x2C808080;
    } else {
        localFrame -= 10;
        if (localFrame < 10) {
            g_BattleMagicBio3_SpriteDrawReq3.code = 0x2E;
            g_BattleMagicBio3_SpriteDrawReq3.colorB = localFrame * -0x80 / 10 + 0x80;
            g_BattleMagicBio3_SpriteDrawReq3.colorG = g_BattleMagicBio3_SpriteDrawReq3.colorB;
            g_BattleMagicBio3_SpriteDrawReq3.colorR = g_BattleMagicBio3_SpriteDrawReq3.colorG;
        } else {
            task->ownerSlot = BATTLE_TASK_FREE;
            return;
        }
    }
    g_BattleMagicBio3_SpriteDrawReq3.frame = task->frame % 7;
    BattleFx_InstallBillboardMatrix(&task->posX, (short)task->size, 0);
    g_BattleMagicBio3_DrawListHandle = BattleFx_SubmitSpriteDraw(&g_BattleMagicBio3_SpriteDrawReq2.table, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleMagicBio3_DrawListHandle);
    if (g_BattleIsPaused == 0) {
        (task->frame)++;
        task->posY -= task->riseSpeed;
    }
}
} /* extern "C" */
