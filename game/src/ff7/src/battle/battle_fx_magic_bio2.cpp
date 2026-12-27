// src/ff7/src/battle/battle_fx_magic_bio2.cpp
/* Magic Effect [40]: Bio2 (Japanese: バイオラ Biora, dev tag: "MAGIC/BIO2") */
// Original: unknown (no retail __FILE__ path names this TU)
// Contents: Battle visual effect for the Bio2 magic: a wobbling, deformed PSX mesh with a six-frame
//   sprite and bursts of rising fading sprites around each target.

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
#include "lib/enums/graphics.h"
#include "lib/codegen.h"
extern "C" {

// clang-format off
struct GfxPsxShortVertexSlot;
struct GfxPsxSpriteQuadState;
struct BattleFxProceduralMesh;
// clang-format on

#pragma intrinsic(abs)

// clang-format off
// GLOBAL: FF7 0x008eddf0
unsigned char g_BattleMagicBio2_MeshFrame1A[676] EXE_DATA;
unsigned char g_rawData_008ee094[4] = {0x00, 0x00, 0x0c, 0x00};
// GLOBAL: FF7 0x008ee098
unsigned char g_rawData_008ee098[1296] EXE_DATA;
// GLOBAL: FF7 0x008ee5a8
unsigned char g_BattleMagicBio2_MeshFrame1B[676] EXE_DATA;
unsigned char g_rawData_008ee84c[4] = {0x00, 0x00, 0x0c, 0x00};
// GLOBAL: FF7 0x008ee850
unsigned char g_rawData_008ee850[1292] EXE_DATA;
// GLOBAL: FF7 0x008eed60
unsigned char g_BattleMagicBio2_MeshFrame2A[700] EXE_DATA;
unsigned char g_rawData_008ef01c[4] = {0x00, 0x00, 0x0c, 0x00};
// GLOBAL: FF7 0x008ef020
unsigned char g_rawData_008ef020[1332] EXE_DATA;
// GLOBAL: FF7 0x008ef558
unsigned char g_BattleMagicBio2_MeshFrame2B[700] EXE_DATA;
unsigned char g_rawData_008ef814[4] = {0x00, 0x00, 0x0c, 0x00};
// GLOBAL: FF7 0x008ef818
unsigned char g_rawData_008ef818[1332] EXE_DATA;
// GLOBAL: FF7 0x008efd50
unsigned char g_BattleMagicBio2_MeshFrame3A[700] EXE_DATA;
unsigned char g_rawData_008f000c[4] = {0x00, 0x00, 0x0d, 0x00};
// GLOBAL: FF7 0x008f0010
unsigned char g_rawData_008f0010[1308] EXE_DATA;
// GLOBAL: FF7 0x008f0530
unsigned char g_BattleMagicBio2_MeshFrame3B[700] EXE_DATA;
unsigned char g_rawData_008f07ec[4] = {0x00, 0x00, 0x0d, 0x00};
// GLOBAL: FF7 0x008f07f0
unsigned char g_rawData_008f07f0[1308] EXE_DATA;
// GLOBAL: FF7 0x008f0d10
unsigned char g_BattleMagicBio2_MeshFrame4A[644] EXE_DATA;
unsigned char g_rawData_008f0f94[4] = {0x00, 0x00, 0x0e, 0x00};
// GLOBAL: FF7 0x008f0f98
unsigned char g_rawData_008f0f98[1252] EXE_DATA;
// GLOBAL: FF7 0x008f1480
unsigned char g_BattleMagicBio2_MeshFrame4B[644] EXE_DATA;
unsigned char g_rawData_008f1704[4] = {0x00, 0x00, 0x0e, 0x00};
// GLOBAL: FF7 0x008f1708
unsigned char g_rawData_008f1708[1256] EXE_DATA;
// GLOBAL: FF7 0x008f1bf0
int g_BattleMagicBio2_ResourceDef = 0x00192A39;
int g_BattleMagicBio2_ResourceDefHeadPtr[1] = {
    (int)((char *)&g_BattleMagicBio2_FileNames + 0x0)
};
// GLOBAL: FF7 0x008f1bf8
int g_BattleMagicBio2_ResourceDefDataTail[48] EXE_DATA = {
    (int)((char *)&g_BattleMagicBio2_FileNames + 0xc), 0x0, 0x0, 0, (int)((char *)&g_BattleMagicBio2_FileNames + 0x1c), (int)((char *)&g_BattleMagicBio2_FileNames + 0x28),
    0x0, 0x0, 0, (int)((char *)&g_BattleMagicBio2_FileNames + 0x34), 0x0, 0x0,
    0x0, 0, (int)((char *)&g_BattleMagicBio2_FileNames + 0x40), 0x0, 0x0, 0x0,
    0, (int)((char *)&g_BattleMagicBio2_FileNames + 0x4c), 0x0, 0x0, 0x0, 0,
    (int)((char *)&g_BattleMagicBio2_FileNames + 0x58), 0x0, 0x0, 0x0, 0, (int)((char *)&g_BattleMagicBio2_FileNames + 0x64),
    0x0, 0x0, 0x0, 0, (int)((char *)&g_BattleMagicBio2_FileNames + 0x70), 0x0,
    0x0, 0x0, 0, (int)((char *)&g_BattleMagicBio2_FileNames + 0x7c), 0x0, 0x0,
    0x0, 0, (int)((char *)&g_BattleMagicBio2_FileNames + 0x88), 0x0, 0x0, 0x0
};
// GLOBAL: FF7 0x008f1cb8
BattleFxProceduralMesh g_BattleMagicBio2_MeshHeader EXE_DATA;
// GLOBAL: FF7 0x008f1cc8
unsigned char *g_BattleMagicBio2_MeshFramesA[4] = {g_BattleMagicBio2_MeshFrame1A, g_BattleMagicBio2_MeshFrame2A, g_BattleMagicBio2_MeshFrame3A, g_BattleMagicBio2_MeshFrame4A};
// GLOBAL: FF7 0x008f1cd8
unsigned char *g_BattleMagicBio2_MeshFramesB[4] = {g_BattleMagicBio2_MeshFrame1B, g_BattleMagicBio2_MeshFrame2B, g_BattleMagicBio2_MeshFrame3B, g_BattleMagicBio2_MeshFrame4B};
// GLOBAL: FF7 0x008f1ce8
int g_BattleMagicBio2_Indices1[4] EXE_DATA;
// GLOBAL: FF7 0x008f1cf8
int g_BattleMagicBio2_Indices2[4] EXE_DATA;
// GLOBAL: FF7 0x008f1d08
short g_BattleMagicBio2_InitialScale = 4096;
// GLOBAL: FF7 0x008f1d10
short g_BattleMagicBio2_InitialAngles[4] EXE_DATA;
// GLOBAL: FF7 0x008f1d18
unsigned char g_rawData_008f1d18[16] EXE_DATA;
// GLOBAL: FF7 0x008f1d28
BattleFxSpriteRequest g_BattleMagicBio2_SpriteDrawReq[2] EXE_DATA;
unsigned char g_BattleMagicBio2_FileNames[148] =
    "BIORA01.TIM\0"
    "BUBBLE_B.SPT\0\0\0\0"
    "BIORA02.TIM\0"
    "BIO_A.SPT\0\0\0"
    "BIORA00.TIM\0"
    "BIORA00.TIM\0"
    "BIORA00.TIM\0"
    "BIORA00.TIM\0"
    "BIORA01.TIM\0"
    "BIORA01.TIM\0"
    "BIORA02.TIM\0"
    "BIORA02.TIM";
// clang-format on
#pragma intrinsic(memset)
#pragma intrinsic(memcpy)


// clang-format off
// GLOBAL: FF7 0x00bd5b38
int g_BattleMagicBio2_LoadedRes = 0;
// GLOBAL: FF7 0x00bd5b3c
struct GfxTableCursor *g_BattleMagicBio2_TargetMask = 0;
// clang-format on

/*
 * Loads resources for the Bio2 magic effect when not already loaded.
 */
// FUNCTION: FF7 0x005a5520
void __cdecl BattleFx_MagicLoadResBio2(void)
{
    GfxModelTableBank *parentHandle;
    GfxResourceRequest requestRecord;
    int kind;
    char pathBuffer[200];
    GfxResourceRequest *pReq;
    int requestTable;

    if (g_pBattle3dScene != 0 && g_BattleMagicBio2_TargetMask == 0) {
        kind = 0xA;
        requestTable = (int)&g_BattleMagicBio2_ResourceDef;
        parentHandle = (GfxModelTableBank *)(g_pBattle3dScene->modelTableBank);
        pReq = &requestRecord;
        Gfx_InitResourceRequest(pReq);
        pReq->groupTag = 0;
        // STRING: FF7 0x008f1ddc
        pReq->resourcePath = BattleFx_BuildResourcePath("MAGIC/BIO2", pathBuffer);
        Gfx_LoadModelTableIfAbsent(kind, requestTable, pReq, &g_BattleMagicBio2_TargetMask, parentHandle);
    }
}

/*
 * Entry point for Bio2 magic effect initializing execution.
 */
// FUNCTION: FF7 0x005a55b0
void __cdecl BattleFx_MagicEnterBio2(int targetMask, int actorIdx)
{
    BattleFx_MagicLoadResBio2();
    BattleFx_MagicRegisterBio2PerTargetCallback(targetMask, actorIdx);
}

/*
 * Registers callback task for each target entity of Bio2.
 */
// FUNCTION: FF7 0x005a55ca
void __cdecl BattleFx_MagicRegisterBio2PerTargetCallback(int targetMask, int userData)
{
    Battle_CreateBitPatternCallbackTask(targetMask, userData, 4, BattleFx_MagicSpawnBio2PerTarget);
}

/*
 * Spawns Bio2 timeline task and mesh tasks for target.
 */
// FUNCTION: FF7 0x005a55e6
void __cdecl BattleFx_MagicSpawnBio2PerTarget(int actor, int param)
{
    BattleFxBio2Timeline *effect;

    effect = (BattleFxBio2Timeline *)BATTLE_NEW_TASK_SLOT(BattleFx_MagicBio2TimelineTask);
    effect->recordType = actor;
    effect->param = param;
    Battle_GetBoneWorldPos(actor, g_BattleActorRecords[actor].targetBone, &effect->posX);
    Battle_DispatchSfxOpcodeDirect(SOUND_SFX_PLAY_1, 0x40, 0x5A);
}

/*
 * Timeline task managing mesh animation and sprite spawning for Bio2.
 */
// FUNCTION: FF7 0x005a5651
void __cdecl BattleFx_MagicBio2TimelineTask(void)
{
    int padSlot[2]; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    BattleFxBio2Timeline *timeline;
    int padWord[2]; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    BattleFxBio2Task *child;

    timeline = (BattleFxBio2Timeline *)BATTLE_CURRENT_TASK_SLOT;
    if (g_BattleIsPaused != 0) {
        return;
    }
    if (timeline->timer >= 0 && timeline->timer < 8 && timeline->timer % 2 == 0) {
        child = (BattleFxBio2Task *)BATTLE_NEW_TASK_SLOT(BattleFx_MagicBio2WobblingMeshTask);
        child->ownerSlot = timeline->timer / 2;
        child->posX = timeline->posX + rand() % 1600 + -800;
        child->posY = timeline->posY + rand() % 1600 + -800;
        child->posZ = timeline->posZ + rand() % 1600 + -800;
    }
    if (timeline->timer >= 0 && timeline->timer < 20 && timeline->timer % 2 == 0) {
        child = (BattleFxBio2Task *)BATTLE_NEW_TASK_SLOT(BattleFx_MagicBio2SixFrameSpriteTask);
        child->posX = timeline->posX + rand() % 1200 + -600;
        child->posY = timeline->posY + rand() % 1200 + -600;
        child->posZ = timeline->posZ + rand() % 1200 + -600;
        child->scale = rand() % 0x1000 + 0x1000;
    }
    if (timeline->timer == 0) {
        child = (BattleFxBio2Task *)BATTLE_NEW_TASK_SLOT(BattleFx_MagicBio2SpawnRisingFadeSpritesTask);
        *(Int64Pair *)&child->posX = *(Int64Pair *)&timeline->posX;
    }
    if (timeline->timer == 20) {
        Battle_PostActorHitOrHurtMessage(timeline->recordType);
    }
    if (timeline->timer == 20) {
        timeline->ownerSlot = BATTLE_TASK_FREE;
    }
    (timeline->timer)++;
}

/*
 * Updates wobbling vertex coordinates for Bio2 mesh.
 */
// FUNCTION: FF7 0x005a58a3
void __cdecl BattleFx_MagicBio2WobblingMeshTask(void)
{
    int stage;
    BattleFxBio2WobbleState *taskPtr;
    int i;
    int limit;
    BattleMagicBio3WobbleOffset *offsetsPtr;
    BattleMagicBio3WobbleBase *pBases;

    taskPtr = (BattleFxBio2WobbleState *)BATTLE_CURRENT_TASK_SLOT;
    g_BattleMagicBio2_InitialScale = (SinFixed((taskPtr->step + taskPtr->phaseOffset * 3) * 0x111) * 0x50 >> 12) + 0x1000;
    g_BattleMagicBio2_InitialAngles[0] = (SinFixed((taskPtr->step + taskPtr->phaseOffset * 3) * 0x199) * 0x50 >> 12) + 0x1000;
    stage = taskPtr->step;
    if (stage < 5) {
        g_BattleMagicBio2_InitialScale = g_BattleMagicBio2_InitialScale * taskPtr->step / 5;
        g_BattleMagicBio2_InitialAngles[0] = g_BattleMagicBio2_InitialAngles[0] * taskPtr->step / 5;
    } else {
        stage -= 5;
        if (stage < 20) { /* empty first arm: lib/codegen.h */
        } else {
            stage -= 20;
            if (stage < 5) {
                g_BattleMagicBio2_InitialScale = g_BattleMagicBio2_InitialScale * (5 - stage) / 5;
                g_BattleMagicBio2_InitialAngles[0] = g_BattleMagicBio2_InitialAngles[0] * (5 - stage) / 5;
            } else {
                taskPtr->phaseOffset = 0xFFFF;
                return;
            }
        }
    }
    offsetsPtr = (BattleMagicBio3WobbleOffset *)(g_BattleMagicBio2_MeshFramesA[taskPtr->phaseOffset] + 4);
    pBases = (BattleMagicBio3WobbleBase *)(g_BattleMagicBio2_MeshFramesB[taskPtr->phaseOffset] + 4);
    limit = *(int *)g_BattleMagicBio2_MeshFramesA[taskPtr->phaseOffset] / 8;
    for (i = 0; i < limit; i++) {
        offsetsPtr[i].offsetX = pBases[i].baseX + (SinFixed(i * 500 + taskPtr->step * 300) * 0x32 >> 12);
        offsetsPtr[i].offsetY = pBases[i].baseY + (CosFixed(0) * 0 >> 12);
    }
    BattleFx_MakeViewSpacePointPushed(&taskPtr->posX, 0, (Vec3sPacked *)&g_BattleMagicBio2_InitialScale);
    SetRotMatrix(&g_BattleMagicBio2_InitialScale);
    SetTransMatrix(&g_BattleMagicBio2_InitialScale);
    g_BattleMagicBio2_MeshHeader.meshData = (int)g_BattleMagicBio2_MeshFramesA[taskPtr->phaseOffset];
    RefreshGlobalTransformState();
    Gfx_SetPsxPrimQuadState(0xB, 4, (GfxPsxSpriteQuadState *)(Gfx_ModelTableGetSpriteObject(g_BattleMagicBio2_Indices1[taskPtr->phaseOffset], g_BattleMagicBio2_TargetMask)));
    Gfx_SetPsxPrimQuadState(0xB, 1, (GfxPsxSpriteQuadState *)(Gfx_ModelTableGetSpriteObject(g_BattleMagicBio2_Indices2[taskPtr->phaseOffset], g_BattleMagicBio2_TargetMask)));
    g_BattleMagicBio2_LoadedRes = BattleFx_MagicBio2DrawPsxMesh(&g_BattleMagicBio2_MeshHeader, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleMagicBio2_LoadedRes);
    if (g_BattleIsPaused == 0) {
        (taskPtr->step)++;
    }
}

/*
 * Renders the deformed PSX mesh with lighting and Gouraud shading for Bio2.
 */
// FUNCTION: FF7 0x005a5b82
int __cdecl BattleFx_MagicBio2DrawPsxMesh(BattleFxProceduralMesh *mesh, int orderingTable, int depthShift, int packetCursor)
{
    int vtxA;
    int vtxB;
    int dataBase;
    int capsVal;
    int status;
    BattleFxBio3PsxPacket *lastPrim;
    int bytes;
    BattleFxBio2Prim *primB;
    int padField; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    BattleFxBio2Prim *workPrim;
    int unused; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    unsigned short bits;
    int numPrims;
    int pC;
    BattleFxBio3PsxPacket *localPrimC;
    int shade[2];
    int n;
    BattleMagicBio3MeshRecord *dataPtr;

    dataBase = mesh->meshData + 4;
    dataPtr = (BattleMagicBio3MeshRecord *)(dataBase + *(int *)mesh->meshData);
    workPrim = (BattleFxBio2Prim *)Gfx_GetPsxPacketScratchPtr();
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
        Gfx_PsxStoreClearFlag(&capsVal);
        if ((capsVal & 0x60000) == 0) {
            if ((mesh->flags & 0x20) != 0) {
                status = 1;
            } else {
                Gfx_PsxStoreFrontFacing(&status);
            }
            if (status > 0) {
                workPrim->tag = 0x7000000;
                Gfx_ReadTransformOrderingDepth2(&bytes);
                workPrim->primWord = dataPtr->primWord;
                workPrim->vertexX = dataPtr->primParamA;
                workPrim->vertexY = dataPtr->primParamB;
                workPrim->bits = bits;
                if ((mesh->flags & 0x80) != 0) {
                    shade[0] = dataPtr->shadeA & 0xFF;
                    shade[0] = shade[0] << 0x10 | 0x24000000 | shade[0] << 8 | shade[0];
                    if (mesh->vertexShade != 0) {
                        Gfx_ShadePsxVertexColor((CVECTOR *)shade, mesh->vertexShade, (CVECTOR *)&workPrim->colorCmd);
                        ((char *)&workPrim->colorCmd)[3] = 0x24;
                    } else {
                        workPrim->colorCmd = shade[0];
                    }
                } else {
                    shade[0] = mesh->vertexShade & 0xFF; // PORT(arm): shade[0] was uninitialised here (retail relied on residual stack); mirror the second stream. Unverified against retail.
                    workPrim->colorCmd = shade[0] << 0x10 | 0x24000000 | shade[0] << 8 | shade[0];
                }
                if ((mesh->flags & 8) != 0) {
                    ((char *)&workPrim->colorCmd)[3] |= 2;
                }
                Gfx_DrawPsxPrimitive(workPrim);
            }
        }
        dataPtr = (BattleMagicBio3MeshRecord *)((int)dataPtr + 0x10);
    }
    numPrims = dataPtr->numPrims;
    dataPtr = (BattleMagicBio3MeshRecord *)((int)dataPtr + 4);
    primB = (BattleFxBio2Prim *)workPrim;
    vtxA = dataBase + dataPtr->numPrims;
    vtxB = dataBase + dataPtr->vertexBOffset;
    pC = dataBase + dataPtr->vertexCOffset;
    for (n = 0; n < numPrims; n++) {
        StoreDeferredDrawArgs((const void *)vtxA, (const void *)vtxB, (const void *)pC);
        ApplyDeferredDrawArgs();
        vtxA = dataBase + dataPtr->primOffset;
        vtxB = dataBase + dataPtr->altVertexOffset;
        pC = dataBase + dataPtr->altPrimOffset;
        Gfx_PsxStoreClearFlag(&capsVal);
        if ((capsVal & 0x60000) == 0) {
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
                primB->uv3 = dataPtr->vertexAOffset;
                primB->bits = bits;
                if ((mesh->flags & 0x80) != 0) {
                    shade[0] = dataPtr->shadeB & 0xFF;
                    shade[0] = shade[0] << 0x10 | 0x2C000000 | shade[0] << 8 | shade[0];
                    if (mesh->vertexShade != 0) {
                        Gfx_ShadePsxVertexColor((CVECTOR *)shade, mesh->vertexShade, (CVECTOR *)&primB->colorCmd);
                        ((char *)&primB->colorCmd)[3] = 0x2C;
                    } else {
                        primB->colorCmd = shade[0];
                    }
                } else {
                    shade[0] = mesh->vertexShade & 0xFF;
                    primB->colorCmd = shade[0] << 0x10 | 0x2C000000 | shade[0] << 8 | shade[0];
                }
                if ((mesh->flags & 8) != 0) {
                    ((char *)&primB->colorCmd)[3] |= 2;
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
        Gfx_PsxStoreClearFlag(&capsVal);
        if ((capsVal & 0x60000) == 0) {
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
    lastPrim = (BattleFxBio3PsxPacket *)localPrimC;
    vtxA = dataBase + dataPtr->numPrims;
    vtxB = dataBase + dataPtr->vertexBOffset;
    pC = dataBase + dataPtr->vertexCOffset;
    for (n = 0; n < numPrims; n++) {
        StoreDeferredDrawArgs((const void *)vtxA, (const void *)vtxB, (const void *)pC);
        ApplyDeferredDrawArgs();
        vtxA = dataBase + dataPtr->altPrimOffset;
        vtxB = dataBase + dataPtr->nextVertexBOffset;
        pC = dataBase + dataPtr->nextVertexCOffset;
        Gfx_PsxStoreClearFlag(&capsVal);
        if ((capsVal & 0x60000) == 0) {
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
 * Renders and steps an animated six-frame sprite for Bio2.
 */
// FUNCTION: FF7 0x005a638e
void __cdecl BattleFx_MagicBio2SixFrameSpriteTask(void)
{
    BattleFxBio2Task *task;

    task = (BattleFxBio2Task *)BATTLE_CURRENT_TASK_SLOT;
    g_BattleMagicBio2_SpriteDrawReq[0].spriteGroup = (BattleFxSpriteGroup *)Gfx_ModelTableGetLoadedRecord(0, g_BattleMagicBio2_TargetMask);
    g_BattleMagicBio2_SpriteDrawReq[0].drawObj = Gfx_ModelTableGetSpriteObject(0, g_BattleMagicBio2_TargetMask);
    g_BattleMagicBio2_SpriteDrawReq[0].frame = task->frame;
    BattleFx_InstallBillboardMatrix(&task->posX, (short)task->scale, 0);
    g_BattleMagicBio2_LoadedRes = BattleFx_SubmitSpriteDraw(&g_BattleMagicBio2_SpriteDrawReq[0], g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleMagicBio2_LoadedRes);
    if (g_BattleIsPaused == 0) {
        (task->frame)++;
        if (task->frame >= 6) {
            task->ownerSlot = BATTLE_TASK_FREE;
        }
    }
}

/*
 * Emits rising fading sprite bursts around target entities for Bio2.
 */
// FUNCTION: FF7 0x005a6451
void __cdecl BattleFx_MagicBio2SpawnRisingFadeSpritesTask(void)
{
    BattleBio2SpawnState *task;
    BattleMagicBio3RisingSpriteRecord *pSprite;

    task = (BattleBio2SpawnState *)BATTLE_CURRENT_TASK_SLOT;
    if (g_BattleIsPaused != 0) {
        return;
    }
    if (task->frameIndex % 4 == 0) {
        pSprite = (BattleMagicBio3RisingSpriteRecord *)BATTLE_NEW_TASK_SLOT(BattleFx_MagicBio2RisingFadeSpriteTask);
        pSprite->posX = task->posX + rand() % 2000 - 1000;
        pSprite->heightY = 0;
        pSprite->posY = task->posZ + rand() % 2000 - 1000;
        pSprite->size = rand() % 1280 + 4096;
        pSprite->riseSpeed = rand() % 50 + 50;
    }
    (task->frameIndex)++;
    if (task->frameIndex >= 20) {
        task->ownerSlot = BATTLE_TASK_FREE;
    }
}

/*
 * Renders and animates a rising fading sprite for Bio2.
 */
// FUNCTION: FF7 0x005a655a
void __cdecl BattleFx_MagicBio2RisingFadeSpriteTask(void)
{
    int localFrame;
    BattleFxBioRisingFadeSprite *task;

    task = (BattleFxBioRisingFadeSprite *)BATTLE_CURRENT_TASK_SLOT;
    g_BattleMagicBio2_SpriteDrawReq[1].spriteGroup = (BattleFxSpriteGroup *)Gfx_ModelTableGetLoadedRecord(1, g_BattleMagicBio2_TargetMask);
    g_BattleMagicBio2_SpriteDrawReq[1].drawObj = Gfx_ModelTableGetSpriteObject(1, g_BattleMagicBio2_TargetMask);
    localFrame = task->frame;
    if (localFrame < 10) {
        *(int *)&g_BattleMagicBio2_SpriteDrawReq[1].colorR = 0x2C808080;
    } else {
        localFrame -= 10;
        if (localFrame < 10) {
            g_BattleMagicBio2_SpriteDrawReq[1].code = PSX_PRIM_POLY_FT4_TRANS;
            g_BattleMagicBio2_SpriteDrawReq[1].colorB = localFrame * -0x80 / 10 + 0x80;
            g_BattleMagicBio2_SpriteDrawReq[1].colorG = g_BattleMagicBio2_SpriteDrawReq[1].colorB;
            g_BattleMagicBio2_SpriteDrawReq[1].colorR = g_BattleMagicBio2_SpriteDrawReq[1].colorG;
        } else {
            task->ownerSlot = BATTLE_TASK_FREE;
            return;
        }
    }
    g_BattleMagicBio2_SpriteDrawReq[1].frame = task->frame % 7;
    BattleFx_InstallBillboardMatrix(&task->posX, (short)task->size, 0);
    g_BattleMagicBio2_LoadedRes = BattleFx_SubmitSpriteDraw(&g_BattleMagicBio2_SpriteDrawReq[1], g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleMagicBio2_LoadedRes);
    if (g_BattleIsPaused == 0) {
        (task->frame)++;
        task->posY -= task->riseSpeed;
    }
}
} /* extern "C" */
