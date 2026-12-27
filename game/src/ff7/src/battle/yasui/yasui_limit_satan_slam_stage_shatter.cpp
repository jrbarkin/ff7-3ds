// src/ff7/src/battle/yasui/yasui_limit_satan_slam_stage_shatter.cpp
// Limit Break [69, 78] (Vincent Lv 4 Chaos): Satan Slam (Japanese: サタンスラム, dev tag: "limit2/satan" / Satan)
// Original: unknown (no retail __FILE__ path names this TU)
// Contents: Satan (Bahamut Zero) limit break effect: the stage mesh is set up, deformed, shattered
//   into fragments and drawn as PSX primitives, with trailed energy particles, a camera script and
//   screen flashes.

// clang-format off
/* C++ TU (retail .cpp); extern "C" keeps C symbol linkage. */
#include "lib/enums/sound.h"
#include "ff7/api/battle.h"
#include "ff7/battle_tasks.h"
#include "lib/api/graphics.h"
#include "ff7/api/menu.h"
#include "ff7/types/battle.h"
#include "ff7/camera_script.h"
#include "lib/types/graphics.h"
#include "ff7/types/battle_boss.h"
#include "lib/codegen.h"
#include "lib/enums/graphics.h"
#include <string.h>
#include <stdlib.h>
#include "ff7/enums/battle.h"
extern "C" {

// clang-format on

struct GfxPsxShortVertexSlot;
struct GfxPsxSpriteQuadState;
struct BattleFxModelDraw;

#pragma intrinsic(memcpy)
#pragma intrinsic(memset)
#pragma intrinsic(abs)
// clang-format off
// GLOBAL: FF7 0x007e36c0
struct YasuiLimitSatanSlamWorkingMeshBlob g_YasuiLimitSatanSlamWorkingMeshBlob EXE_DATA;
// GLOBAL: FF7 0x007e6250
unsigned char g_YasuiLimitSatanSlamMeshVertexSpanHeader[2474] EXE_DATA;
unsigned char g_rawData_007e6bfc[4] = {0x00, 0x00, 0x20, 0x00};
// GLOBAL: FF7 0x007e6c00
unsigned char g_rawData_007e6c00[10756] EXE_DATA;
// GLOBAL: FF7 0x007e9608
struct YasuiLimitSatanSlamSourceMeshAndPoseBlob g_YasuiLimitSatanSlamSourceMeshAndPoseBlob EXE_DATA;
// GLOBAL: FF7 0x007ec198
int g_YasuiLimitSatanSlamResourceHeader = 0x00192A39;
int g_YasuiLimitSatanSlamResourceHeaderHeadPtr[1] = {
    (int)((char *)&g_YasuiLimitSatanSlamStageShatterResourceNames + 0x18)
};
// GLOBAL: FF7 0x007ec1a0
int g_YasuiLimitSatanSlamResourceHeaderDataTail[14] EXE_DATA = {
    (int)((char *)&g_YasuiLimitSatanSlamStageShatterResourceNames + 0x24), 0x0, 0x0, 0, (int)((char *)&g_YasuiLimitSatanSlamStageShatterResourceNames + 0x30), 0x0,
    0x0, 0x0, 0, (int)((char *)&g_YasuiLimitSatanSlamStageShatterResourceNames + 0x3c), 0x0, 0x0,
    0x0, 0x0
};
// GLOBAL: FF7 0x007ec1d8
YasuiLimitSatanSlamSpawnRecord g_YasuiLimitSatanSlamParticleSpawnTable[8] EXE_DATA;
// GLOBAL: FF7 0x007ec398
unsigned char g_YasuiLimitSatanSlamInitialParticleVelocity[16] EXE_DATA;
// GLOBAL: FF7 0x007ec3a8
int g_YasuiLimitSatanSlamOffscreenSlot0 = (-1);
// GLOBAL: FF7 0x007ec3ac
int g_YasuiLimitSatanSlamOffscreenSlot1 = (-1);
// GLOBAL: FF7 0x007ec3b0
int g_YasuiLimitSatanSlamCameraScript = 129;
// GLOBAL: FF7 0x007ec3b8
unsigned char g_rawData_007ec3b8[104] EXE_DATA;
// GLOBAL: FF7 0x007ec420
struct YasuiLimitSatanSlamSpriteRequest g_YasuiLimitSatanSlamSpriteRequest EXE_DATA;
// GLOBAL: FF7 0x007ec430
struct YasuiLimitSatanSlamOffscreenViewportPos g_YasuiLimitSatanSlamOffscreenViewportPos = {768, 0};
// GLOBAL: FF7 0x007ec434
struct YasuiLimitSatanSlamOffscreenViewportSize g_YasuiLimitSatanSlamOffscreenViewportSize = {192, 256};
// GLOBAL: FF7 0x007ec438
unsigned char g_YasuiLimitSatanSlamStageShatterResourceNames[72] EXE_DATA;
// GLOBAL: FF7 0x00a39918
int g_YasuiLimitSatanSlamMeshGridCells[14][9] = {0};
// GLOBAL: FF7 0x00a39b10
int g_YasuiLimitSatanSlamCellGridEntryCount = 0;
unsigned char g_bssPad_00a39b14[4] = {0};
// The cell-grid entries BattleFx_LimitSatanSlamBuildMeshCellGrid fills: each grid cell of
// g_YasuiLimitSatanSlamMeshGridCells heads a list of them.
// GLOBAL: FF7 0x00a39b18
YasuiLimitSatanCellGridEntries g_YasuiLimitSatanSlamCellGridEntries = {0};
// Camera-script operand table: negative operand -k reads element k of the shorts based at
// g_YasuiLimitSatanSlamCameraScriptShortTable.battleLimitSatanCameraOperandTable.
// GLOBAL: FF7 0x00a3cbe8
struct YasuiLimitSatanSlamCameraScriptShortTable g_YasuiLimitSatanSlamCameraScriptShortTable = {0};
unsigned char g_bssPad_00a3cbf0[20] = {0};
// GLOBAL: FF7 0x00a3cc04
int g_YasuiLimitSatanSlamParticleRecordCursor = 0;
// GLOBAL: FF7 0x00a3cc08
YasuiLimitSatanSlamParticle g_YasuiLimitSatanSlamParticleRecords[8] = {0};
// GLOBAL: FF7 0x00a3d0c8
CameraScriptTrack g_YasuiLimitSatanSlamCameraFocus = {0};
unsigned char g_bssPad_00a3d0f4[4] = {0};
// Head of the contiguous YasuiLimitSatanSlamFragment array indexed as
// g_YasuiLimitSatanSlamFragments[i] across the following .bss span.
// GLOBAL: FF7 0x00a3d0f8
struct YasuiLimitSatanSlamFragment g_YasuiLimitSatanSlamFragmentRecords = {0};
#define g_YasuiLimitSatanSlamFragments (&g_YasuiLimitSatanSlamFragmentRecords)
unsigned char g_bssPad_00a3d110[12480] = {0};
// GLOBAL: FF7 0x00a401d0
BattleFxLimitSatanSlamTrailRing g_YasuiLimitSatanSlamTrailRingBuffers[8] = {0};
// GLOBAL: FF7 0x00a40330
Int64Pair g_YasuiLimitSatanSlamTrailPoints[8][8] = {0};
// GLOBAL: FF7 0x00a40530
int g_YasuiLimitSatanSlamTargetMask = 0;
unsigned char g_bssPad_00a40534[4] = {0};
// GLOBAL: FF7 0x00a40538
unsigned char g_YasuiLimitSatanSlamVertexDeltas[2470] = {0};
// GLOBAL: FF7 0x00a40ee0
int g_YasuiLimitSatanSlamSourceActor = 0;
// GLOBAL: FF7 0x00a40ee4
int g_YasuiLimitSatanSlamMirrorFlag = 0;
unsigned char g_bssPad_00a40ee8[8] = {0};
// GLOBAL: FF7 0x00a40ef0
CameraScriptTrack * g_pYasuiLimitSatanCameraTrack = 0;
unsigned char g_bssPad_00a40ef4[4] = {0};
unsigned char g_bssPad_00a40ef8[88] = {0};
// GLOBAL: FF7 0x00a40f50
CameraScriptTrack * g_pYasuiLimitSatanCameraOther = 0;
unsigned char g_bssPad_00a40f54[4] = {0};
// GLOBAL: FF7 0x00a40f58
PsxMatrix g_YasuiLimitSatanSlamTransformMatrix = {0};
// GLOBAL: FF7 0x00a40f78
CameraScriptTrack g_YasuiLimitSatanSlamCameraEye = {0};
unsigned char g_bssPad_00a40fa4[4] = {0};
// GLOBAL: FF7 0x00a40fa8
BattleFxLimitSatanSlamSavedActorPos g_YasuiLimitSatanSlamSavedActorPositions[10] = {0};
// GLOBAL: FF7 0x00a40ff8
int g_YasuiLimitSatanSlamStateFlags = 0;
unsigned char g_bssPad_00a40ffc[4] = {0};
// g_YasuiLimitSatanSlamSavedActorFlags is indexed by the code as an array (read by
// BattleFx_LimitSatanSlamSetupStage, BattleFx_LimitSatanSlamTimelineTask). The span runs to the next named
// definition of the TU; the TU's pieces inside 0xa41000..0xa4100c are aliases.
// GLOBAL: FF7 0x00a41000
unsigned char g_YasuiLimitSatanSlamSavedActorFlags[12] = {0};
// GLOBAL: FF7 0x00a4100c
struct GfxTableCursor *g_YasuiLimitSatanSlamResourceHandle = 0;
// GLOBAL: FF7 0x00a41010
int g_YasuiLimitSatanSlamMeshTimeStep = 0;
unsigned char g_bssPad_00a41014[4] = {0};
// clang-format on


/* Loads Satan (Limit 2: Bahamut Zero) effect resources into the global handle if absent. */
// FUNCTION: FF7 0x0045c030
void __cdecl BattleFx_LimitLoadResSatanSlam(void)
{
    GfxModelTableBank *bits;
    GfxResourceRequest requestStorage;
    int kind;
    char pathBuffer[200];
    GfxResourceRequest *requestPtr;
    int def;

    if (g_pBattle3dScene != 0 && g_YasuiLimitSatanSlamResourceHandle == 0) {
        kind = 3;
        def = (int)&g_YasuiLimitSatanSlamResourceHeader;
        bits = (GfxModelTableBank *)(g_pBattle3dScene->modelTableBank);
        requestPtr = &requestStorage;
        Gfx_InitResourceRequest(requestPtr);
        requestPtr->groupTag = 0;
        // STRING: FF7 0x007ec480
        requestPtr->resourcePath = BattleFx_BuildResourcePath("limit2/satan", pathBuffer);
        Gfx_LoadModelTableIfAbsent(kind, def, requestPtr, &g_YasuiLimitSatanSlamResourceHandle, bits);
    }
}

/* Entry point for the primary Satan limit effect; initializes mesh blob and triggers effect. */
// FUNCTION: FF7 0x0045c0c0
int __cdecl BattleFx_LimitEnterSatanSlam(int targetMask, int actorIdx)
{
    memcpy(&g_YasuiLimitSatanSlamWorkingMeshBlob, &g_YasuiLimitSatanSlamSourceMeshAndPoseBlob, sizeof(g_YasuiLimitSatanSlamSourceMeshAndPoseBlob));
    g_YasuiLimitSatanSlamStateFlags = 0;
    g_YasuiLimitSatanSlamParticleSpawnTable[0].spawnFrame = 0;
    g_YasuiLimitSatanSlamParticleSpawnTable[1].spawnFrame = 1;
    g_YasuiLimitSatanSlamParticleSpawnTable[2].spawnFrame = 5;
    g_YasuiLimitSatanSlamParticleSpawnTable[3].spawnFrame = 7;
    g_YasuiLimitSatanSlamParticleSpawnTable[4].spawnFrame = 9;
    g_YasuiLimitSatanSlamParticleSpawnTable[5].spawnFrame = -1;
    g_YasuiLimitSatanSlamParticleSpawnTable[6].spawnFrame = -1;
    g_YasuiLimitSatanSlamParticleSpawnTable[7].spawnFrame = -1;
    g_BattleFxActiveDrawListPtr = Gfx_GetPsxPacketScratchPtr();
    BattleFx_LimitLoadResSatanSlam();
    BattleFx_LimitBeginSatanSlam(targetMask, actorIdx);
    return 0;
}

/* Alternate entry point for the Satan limit effect. */
// FUNCTION: FF7 0x0045c155
int __cdecl BattleFx_LimitEnterSatanSlamAlt(int targetMask, int actorIdx)
{
    memcpy(&g_YasuiLimitSatanSlamWorkingMeshBlob, &g_YasuiLimitSatanSlamSourceMeshAndPoseBlob, sizeof(g_YasuiLimitSatanSlamSourceMeshAndPoseBlob));
    g_YasuiLimitSatanSlamStateFlags = 0;
    g_YasuiLimitSatanSlamParticleSpawnTable[0].spawnFrame = 0;
    g_YasuiLimitSatanSlamParticleSpawnTable[1].spawnFrame = 1;
    g_YasuiLimitSatanSlamParticleSpawnTable[2].spawnFrame = 5;
    g_YasuiLimitSatanSlamParticleSpawnTable[3].spawnFrame = 7;
    g_YasuiLimitSatanSlamParticleSpawnTable[4].spawnFrame = 9;
    g_YasuiLimitSatanSlamParticleSpawnTable[5].spawnFrame = -1;
    g_YasuiLimitSatanSlamParticleSpawnTable[6].spawnFrame = -1;
    g_YasuiLimitSatanSlamParticleSpawnTable[7].spawnFrame = -1;
    g_BattleFxActiveDrawListPtr = Gfx_GetPsxPacketScratchPtr();
    BattleFx_LimitLoadResSatanSlam();
    BattleFx_LimitBeginSatanSlamAlt(targetMask, actorIdx);
    return 0;
}

/* Initializes Satan limit effect parameters and spawns stage setup task. */
// FUNCTION: FF7 0x0045c1ea
void __cdecl BattleFx_LimitBeginSatanSlam(int targetMask, int actorIdx)
{
    struct BattleTaskSlot *slot;

    *(int *)&g_BattleFxDrawListBufferTaskSlotPtr = (int)&g_BattleTaskSlotBuffer.secondarySlots[(short)Battle_AllocateSecondaryResourceSlot(BattleFx_SatanSlamRootWatchdogTask)];
    slot = BATTLE_NEW_TASK_SLOT(BattleFx_LimitSatanSlamMaskedRetireTask);
    ((BattleFxSatanSlamRetireTask *)slot)->stateMask = 0x40;
    Battle_AllocateResourceSlot(BattleFx_LimitSatanSlamSetupStage);
    g_YasuiLimitSatanSlamTargetMask = targetMask;
    g_YasuiLimitSatanSlamSourceActor = actorIdx;
    g_YasuiLimitSatanSlamStateFlags = 0;
    g_BattleScriptEffectFlag = 1;
}

/* Sets up the stage mesh, builds spatial grid, and queues offscreen render requests. */
// FUNCTION: FF7 0x0045c263
void __cdecl BattleFx_LimitSatanSlamSetupStage(void)
{
    short rotAngles[3];
    BattleFxSatanSlamMeshSetup *meshBlockPtr;
    int yaw;
    BattleFxSatanSlamStageRecord *pStage;

    if (g_BattleUiScalingMode != 2) {
        g_YasuiLimitSatanSlamOffscreenViewportPos.offscreenViewportX = *(short *)&g_BattleViewportOriginX;
        g_YasuiLimitSatanSlamOffscreenViewportPos.battleLimitSatanOffscreenViewportY = *(short *)&g_BattleViewportOriginY;
        (g_YasuiLimitSatanSlamOffscreenViewportSize.viewportWidth) = 96;
        g_YasuiLimitSatanSlamOffscreenViewportSize.battleLimitSatanOffscreenViewportHeight = 128;
    } else {
        g_YasuiLimitSatanSlamOffscreenViewportPos.offscreenViewportX = *(short *)&g_BattleViewportOriginX;
        g_YasuiLimitSatanSlamOffscreenViewportPos.battleLimitSatanOffscreenViewportY = *(short *)&g_BattleViewportOriginY;
        (g_YasuiLimitSatanSlamOffscreenViewportSize.viewportWidth) = 192;
        g_YasuiLimitSatanSlamOffscreenViewportSize.battleLimitSatanOffscreenViewportHeight = 256;
    }
    pStage = (BattleFxSatanSlamStageRecord *)BATTLE_CURRENT_TASK_SLOT;
    pStage->ownerSlot = BATTLE_TASK_FREE;
    pStage = (BattleFxSatanSlamStageRecord *)&g_BattleTaskSlotBuffer.secondarySlots[(short)Battle_AllocateSecondaryResourceSlot(BattleFx_LimitSatanSlamTimelineTask)];
    Battle_GetActorMaskCentroid(g_YasuiLimitSatanSlamTargetMask, &pStage->stageOffsetX);
    pStage->posY = 0;
    pStage->stage = SATAN_STAGE_WAIT;
    pStage->startTimer = 362;
    yaw = g_BattleActorRecords[g_YasuiLimitSatanSlamSourceActor].yaw;
    if (yaw >= 0x400 && yaw < 0xC00) {
        g_YasuiLimitSatanSlamMirrorFlag = 0;
    } else {
        g_YasuiLimitSatanSlamMirrorFlag = 1;
    }
    rotAngles[0] = 0;
    rotAngles[1] = g_YasuiLimitSatanSlamMirrorFlag << 11;
    rotAngles[2] = 0;
    RotMatrixXYZ(rotAngles, &g_YasuiLimitSatanSlamTransformMatrix);
    g_YasuiLimitSatanSlamTransformMatrix.t[0] = pStage->stageOffsetX;
    g_YasuiLimitSatanSlamTransformMatrix.t[1] = 0;
    g_YasuiLimitSatanSlamTransformMatrix.t[2] = pStage->stageOffsetY;
    BattleFx_LimitSatanSlamQueueStageOffscreenRequests((BattleFxOffscreenCaptureReq *)&g_YasuiLimitSatanSlamOffscreenViewportPos);
    for (yaw = 0; yaw < 0xA; (yaw)++) {
        *(Int64Pair *)&g_YasuiLimitSatanSlamSavedActorPositions[yaw] = *(Int64Pair *)&g_BattleActorRecords[yaw].posX;
        g_YasuiLimitSatanSlamSavedActorFlags[yaw] = g_BattleActorRecords[yaw].drawFlags;
    }
    meshBlockPtr = (BattleFxSatanSlamMeshSetup *)Gfx_GetPsxScratchpadPtr(0);
    meshBlockPtr->workingMeshBlob = (int)&g_YasuiLimitSatanSlamWorkingMeshBlob;
    BattleFx_LimitSatanSlamBuildMeshCellGrid(meshBlockPtr);
    BattleFx_LimitSatanSlamComputeVertexDeltas((struct SVECTOR *)&g_YasuiLimitSatanSlamWorkingMeshBlob.battleLimitSatanPoseVertexBuffer, (struct SVECTOR *)&g_YasuiLimitSatanSlamMeshVertexSpanHeader[4], (struct BattleFxShatterMeshDelta *)&g_YasuiLimitSatanSlamVertexDeltas);
    BattleFx_LimitSatanSlamResetParticleRecords();
    BattleFx_LimitSatanSlamResetTrailRingBuffers();
    meshBlockPtr->vertexSpan = (short *)&g_YasuiLimitSatanSlamMeshVertexSpanHeader[4];
    BattleFx_LimitSatanSlamBuildFragmentRecords(meshBlockPtr);
    BattleFx_SatanSlamSpawnCameraScript((int)&g_YasuiLimitSatanSlamCameraScript, &g_YasuiLimitSatanSlamTransformMatrix, g_YasuiLimitSatanSlamSourceActor);
}

/* Builds triangle and quad fragment records from mesh polygon lists. */
// FUNCTION: FF7 0x0045c497
void __cdecl BattleFx_LimitSatanSlamBuildFragmentRecords(BattleFxSatanSlamMeshSetup *state)
{
    int vertexBase;
    BattleFxSatanSlamFragmentRecord *recordPtr;

    vertexBase = (int)state->vertexSpan;
    recordPtr = (BattleFxSatanSlamFragmentRecord *)((state->workingMeshBlob + 4) + *(int *)state->workingMeshBlob);
    state->fragmentCount = 0;
    recordPtr = (BattleFxSatanSlamFragmentRecord *)(BattleFx_LimitSatanSlamBuildTriangleFragmentRecords(state, vertexBase, recordPtr));
    recordPtr = (BattleFxSatanSlamFragmentRecord *)(BattleFx_LimitSatanSlamBuildQuadFragmentRecords(state, vertexBase, recordPtr));
}

/* Computes centroids and motion parameters for triangle fragments. */
// FUNCTION: FF7 0x0045c4f5
int __cdecl BattleFx_LimitSatanSlamBuildTriangleFragmentRecords(BattleFxSatanSlamMeshSetup *state, int vertexBase, struct BattleFxSatanSlamFragmentRecord *recordBlock)
{
    int centroidX;
    YasuiSatanSlamTriangleRecord *record;
    int centroidY;
    Vec3sPacked *vertex;
    int sumZ;
    int distSq;
    int randomFlags;
    int fragmentIdx;
    int index;
    int padField; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    int recordCount;

    recordCount = *(int *)recordBlock & 0xFFFF;
    fragmentIdx = state->fragmentCount;
    record = (YasuiSatanSlamTriangleRecord *)((char *)recordBlock + 4);
    distSq = 0x4D85C;
    for (index = 0; index < recordCount; index++) {
        vertex = (Vec3sPacked *)(vertexBase + record->vertexOffset0);
        centroidX = vertex->vx;
        centroidY = vertex->vy;
        sumZ = vertex->vz;
        vertex = (Vec3sPacked *)(vertexBase + record->vertexOffset1);
        centroidX += vertex->vx;
        centroidY += vertex->vy;
        sumZ += vertex->vz;
        vertex = (Vec3sPacked *)(vertexBase + record->vertexOffset2);
        centroidX += vertex->vx;
        centroidY += vertex->vy;
        sumZ += vertex->vz;
        centroidX = centroidX / 3;
        centroidY = centroidY / 3;
        sumZ = sumZ / 3;
        g_YasuiLimitSatanSlamFragments[fragmentIdx].posX = centroidX;
        g_YasuiLimitSatanSlamFragments[fragmentIdx].posY = centroidY;
        g_YasuiLimitSatanSlamFragments[fragmentIdx].posZ = sumZ;
        centroidY += 2254;
        centroidY = centroidY * centroidY / distSq;
        g_YasuiLimitSatanSlamFragments[fragmentIdx].centroidY = centroidY;
        centroidY >>= 1;
        g_YasuiLimitSatanSlamFragments[fragmentIdx].timer = 0;
        g_YasuiLimitSatanSlamFragments[fragmentIdx].driftZ = 0;
        g_YasuiLimitSatanSlamFragments[fragmentIdx].driftY = 0;
        g_YasuiLimitSatanSlamFragments[fragmentIdx].driftX = 0;
        randomFlags = rand();
        if ((randomFlags & 0x800) != 0) {
            g_YasuiLimitSatanSlamFragments[fragmentIdx].velocityX = (randomFlags & 7) * 12;
        } else {
            g_YasuiLimitSatanSlamFragments[fragmentIdx].velocityX = -((randomFlags & 7) * 12);
        }
        g_YasuiLimitSatanSlamFragments[fragmentIdx].offsetY = 0;
        if ((randomFlags & 0x204080) != 0) {
            g_YasuiLimitSatanSlamFragments[fragmentIdx].velocityZ = (randomFlags >> 3 & 7) * 12;
        } else {
            g_YasuiLimitSatanSlamFragments[fragmentIdx].velocityZ = -((randomFlags >> 3 & 7) * 12);
        }
        g_YasuiLimitSatanSlamFragments[fragmentIdx].velocityY = -((centroidY + 28) * ((randomFlags & 7) + 2));
        fragmentIdx++;
        record++;
    }
    state->fragmentCount = fragmentIdx;
    return (int)record;
}

/* Computes centroids and motion parameters for quad fragments. */
// FUNCTION: FF7 0x0045c792
int __cdecl BattleFx_LimitSatanSlamBuildQuadFragmentRecords(BattleFxSatanSlamMeshSetup *fxState, int vertexBase, struct BattleFxSatanSlamFragmentRecord *quadBlob)
{
    BattleFxSatanSlamQuadRecord *ent;
    int posX;
    int posY;
    int posZ;
    int i;
    BattleFxSatanSlamFragmentRecord *vertex;
    int rnd;
    int fragCount;
    int padField; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    int bytesDiv;
    int numQuads;

    numQuads = *(int *)quadBlob;
    fragCount = fxState->fragmentCount;
    ent = (BattleFxSatanSlamQuadRecord *)((char *)quadBlob + 4);
    bytesDiv = 0x4D85C;
    for (i = 0; i < numQuads; i++) {
        vertex = (BattleFxSatanSlamFragmentRecord *)(vertexBase + ent->vertexOffset0);
        posX = vertex->posX;
        posY = vertex->posY;
        posZ = vertex->posZ;
        vertex = (BattleFxSatanSlamFragmentRecord *)(vertexBase + ent->vertexOffset1);
        posX += vertex->posX;
        posY += vertex->posY;
        posZ += vertex->posZ;
        vertex = (BattleFxSatanSlamFragmentRecord *)(vertexBase + ent->vertexOffset2);
        posX += vertex->posX;
        posY += vertex->posY;
        posZ += vertex->posZ;
        vertex = (BattleFxSatanSlamFragmentRecord *)(vertexBase + ent->vertexOffset3);
        posX += vertex->posX;
        posY += vertex->posY;
        posZ += vertex->posZ;
        posX /= 4;
        posY /= 4;
        posZ /= 4;
        g_YasuiLimitSatanSlamFragments[fragCount].posX = posX;
        g_YasuiLimitSatanSlamFragments[fragCount].posY = posY;
        g_YasuiLimitSatanSlamFragments[fragCount].posZ = posZ;
        posY += 2254;
        posY = posY * posY / bytesDiv;
        g_YasuiLimitSatanSlamFragments[fragCount].centroidY = posY;
        posY >>= 1;
        g_YasuiLimitSatanSlamFragments[fragCount].timer = 0;
        g_YasuiLimitSatanSlamFragments[fragCount].driftZ = 0;
        g_YasuiLimitSatanSlamFragments[fragCount].driftY = 0;
        g_YasuiLimitSatanSlamFragments[fragCount].driftX = 0;
        rnd = rand();
        if ((rnd & 0x800) != 0) {
            g_YasuiLimitSatanSlamFragments[fragCount].velocityX = (rnd & 7) * 12;
        } else {
            g_YasuiLimitSatanSlamFragments[fragCount].velocityX = -((rnd & 7) * 12);
        }
        g_YasuiLimitSatanSlamFragments[fragCount].offsetY = 0;
        if ((rnd & 0x204080) != 0) {
            g_YasuiLimitSatanSlamFragments[fragCount].velocityZ = (rnd >> 3 & 7) * 12;
        } else {
            g_YasuiLimitSatanSlamFragments[fragCount].velocityZ = -((rnd >> 3 & 7) * 12);
        }
        g_YasuiLimitSatanSlamFragments[fragCount].velocityY = -((posY + 28) * ((rnd & 7) + 2));
        fragCount++;
        ent++;
    }
    fxState->fragmentCount = fragCount;
    return (int)ent;
}

/* Clears spatial cell grid and indexes mesh polygons into cells. */
// FUNCTION: FF7 0x0045ca67
void __cdecl BattleFx_LimitSatanSlamBuildMeshCellGrid(BattleFxSatanSlamMeshSetup *meshPtr)
{
    int cursor;
    int rowIdx;
    int padLocal; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    int colIdx;
    int base;

    g_YasuiLimitSatanSlamCellGridEntryCount = 0;
    for (rowIdx = 0; rowIdx < 14; rowIdx++) {
        for (colIdx = 0; colIdx < 9; colIdx++) {
            g_YasuiLimitSatanSlamMeshGridCells[rowIdx][colIdx] = 1;
        }
    }
    for (rowIdx = 0; rowIdx < 1042; rowIdx++) {
        g_YasuiLimitSatanSlamCellGridEntries.entries[rowIdx].cellHead = 1;
    }
    base = meshPtr->workingMeshBlob + 4;
    cursor = base + *(int *)meshPtr->workingMeshBlob;
    cursor = BattleFx_LimitSatanSlamIndexTrianglesIntoCellGrid((BattleFxLimitSatanSlamMeshState *)meshPtr, (char *)base, cursor);
    cursor = BattleFx_LimitSatanSlamIndexQuadsIntoCellGrid((BattleFxLimitSatanSlamMeshState *)meshPtr, (char *)base, cursor);
}

/* Indexes mesh triangles into spatial cell grid based on XZ bounding cell. */
// FUNCTION: FF7 0x0045cb36
int __cdecl BattleFx_LimitSatanSlamIndexTrianglesIntoCellGrid(BattleFxLimitSatanSlamMeshState *triState, char *vertexBase, int triBlob)
{
    YasuiSatanSlamTriangleRecord *ent;
    int cellX;
    int cellZ;
    int index;
    int numTris;
    int padField[2]; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */

    numTris = *(int *)triBlob & 0xFFFF;
    ent = (YasuiSatanSlamTriangleRecord *)(triBlob + 4);
    for (index = 0; index < numTris; index++, ent++) {
        triState->v0 = *(SVECTOR *)(vertexBase + ent->vertexOffset0);
        triState->v1 = *(SVECTOR *)(vertexBase + ent->vertexOffset1);
        triState->v2 = *(SVECTOR *)(vertexBase + ent->vertexOffset2);
        cellX = triState->v0x + triState->v1x + triState->v2x;
        cellX = cellX / 3;
        cellZ = triState->v0z + triState->v1z + triState->v2z;
        cellZ = cellZ / 3;
        cellX += 2184;
        cellZ += 3696;
        cellX /= 512;
        cellZ /= 512;
        if (g_YasuiLimitSatanSlamMeshGridCells[cellZ][cellX] != 1) {
            g_YasuiLimitSatanSlamCellGridEntries.entries[g_YasuiLimitSatanSlamCellGridEntryCount].cellHead = g_YasuiLimitSatanSlamMeshGridCells[cellZ][cellX];
        }
        g_YasuiLimitSatanSlamMeshGridCells[cellZ][cellX] = g_YasuiLimitSatanSlamCellGridEntryCount * 0xC + (int)&g_YasuiLimitSatanSlamCellGridEntries;
        g_YasuiLimitSatanSlamCellGridEntries.entries[g_YasuiLimitSatanSlamCellGridEntryCount].primRef = (int)ent;
        g_YasuiLimitSatanSlamCellGridEntries.entries[g_YasuiLimitSatanSlamCellGridEntryCount].kind = 0;
        g_YasuiLimitSatanSlamCellGridEntryCount++;
    }
    return (int)ent;
}

/* Indexes mesh quads into spatial cell grid based on XZ bounding cell. */
// FUNCTION: FF7 0x0045ccf2
int __cdecl BattleFx_LimitSatanSlamIndexQuadsIntoCellGrid(BattleFxLimitSatanSlamMeshState *quadState, char *vertexBase, int quadBlob)
{
    BattleFxSatanSlamQuadRecord *ent;
    int cellX;
    int cellZ;
    int index;
    int padField[2]; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    int numQuads;

    numQuads = *(int *)quadBlob & 0xFFFF;
    ent = (BattleFxSatanSlamQuadRecord *)(quadBlob + 4);
    for (index = 0; index < numQuads; index++, ent++) {
        quadState->v0 = *(SVECTOR *)(vertexBase + ent->vertexOffset0);
        quadState->v1 = *(SVECTOR *)(vertexBase + ent->vertexOffset1);
        quadState->v2 = *(SVECTOR *)(vertexBase + ent->vertexOffset2);
        quadState->v3 = *(SVECTOR *)(vertexBase + ent->vertexOffset3);
        cellX = quadState->v0x + quadState->v1x + quadState->v2x + quadState->v3x;
        cellX /= 4;
        cellZ = quadState->v0z + quadState->v1z + quadState->v2z + quadState->v3z;
        cellZ /= 4;
        cellX += 2184;
        cellZ += 3696;
        cellX /= 512;
        cellZ /= 512;
        if (g_YasuiLimitSatanSlamMeshGridCells[cellZ][cellX] != 1) {
            g_YasuiLimitSatanSlamCellGridEntries.entries[g_YasuiLimitSatanSlamCellGridEntryCount].cellHead = g_YasuiLimitSatanSlamMeshGridCells[cellZ][cellX];
        }
        g_YasuiLimitSatanSlamMeshGridCells[cellZ][cellX] = g_YasuiLimitSatanSlamCellGridEntryCount * 0xC + (int)&g_YasuiLimitSatanSlamCellGridEntries;
        g_YasuiLimitSatanSlamCellGridEntries.entries[g_YasuiLimitSatanSlamCellGridEntryCount].primRef = (int)ent;
        g_YasuiLimitSatanSlamCellGridEntries.entries[g_YasuiLimitSatanSlamCellGridEntryCount].kind = 1;
        g_YasuiLimitSatanSlamCellGridEntryCount++;
    }
    return (int)ent;
}

/* Spawns the secondary task running the Satan camera script. */
// FUNCTION: FF7 0x0045ceea
void __cdecl BattleFx_SatanSlamSpawnCameraScript(int scriptPtr, PsxMatrix *state, int mode)
{
    BattleFxSatanSlamCameraSlot *task;

    task = (BattleFxSatanSlamCameraSlot *)(&g_BattleTaskSlotBuffer.secondarySlots[(short)Battle_AllocateSecondaryResourceSlot(BattleFx_SatanSlamRunCameraScript)]);
    task->scriptAddr = scriptPtr;
    task->state = (int)state;
    task->mode = mode;
}

/* Executes bytecode camera script controlling eye and focus interpolation. */
// FUNCTION: FF7 0x0045cf2a
void __cdecl BattleFx_SatanSlamRunCameraScript(void)
{
    /* VC5 hash order fixes the slots: p=easing, q=wide vector, r=task,
       s=transform flags, t=track index, u/w=scratch vectors. v and x retain
       the original unused frame space (v is the easing-loop index in the
       nine-command dialect). The opcode i follows that space. */
    CameraScriptTask *taskPtr;
    int *wideVec;
    int easedVal;
    int projFlags;
    int trackIndex;
    int v;
    CameraScriptVector *vecA;
    CameraScriptVector *vecB;
    int x[66];
    short opcode;

    taskPtr = (CameraScriptTask *)&g_BattleTaskSlotBuffer.secondarySlots[g_BattleSecondaryTaskActiveSlotIdx];
    if (g_YasuiLimitSatanSlamStateFlags & 0x80) {
        taskPtr->active = -1;
        return;
    }
    vecA = (CameraScriptVector *)Gfx_GetPsxScratchpadPtr(0);
    vecB = vecA + 1;
    wideVec = (int *)(vecB + 1);
    if (g_BattleIsPaused == 0) {
        if (taskPtr->initialized == 0) {
            g_YasuiLimitSatanSlamCameraEye.frames = 0;
            g_YasuiLimitSatanSlamCameraFocus.frames = 0;
            g_YasuiLimitSatanSlamCameraEye.actor = -1;
            g_YasuiLimitSatanSlamCameraFocus.actor = -1;
            taskPtr->initialized = 1;
        }
        while (g_YasuiLimitSatanSlamCameraEye.frames == 0 || g_YasuiLimitSatanSlamCameraFocus.frames == 0) {
            opcode = *taskPtr->cursor++;
            if (opcode & 0x40) {
                g_pYasuiLimitSatanCameraTrack = &g_YasuiLimitSatanSlamCameraEye;
                g_pYasuiLimitSatanCameraOther = &g_YasuiLimitSatanSlamCameraFocus;
            } else {
                g_pYasuiLimitSatanCameraTrack = &g_YasuiLimitSatanSlamCameraFocus;
                g_pYasuiLimitSatanCameraOther = &g_YasuiLimitSatanSlamCameraEye;
            }
            g_pYasuiLimitSatanCameraTrack->mode = opcode & ~0xc0;
            switch (g_pYasuiLimitSatanCameraTrack->mode) {
            case SUMMON_CAMERA_WAIT:
                g_pYasuiLimitSatanCameraTrack->frames = BattleFx_SatanSlamReadCameraScriptOperand(&taskPtr->cursor);
                break;
            case SUMMON_CAMERA_SET_POSITION:
                g_pYasuiLimitSatanCameraTrack->position.x = *taskPtr->cursor++;
                g_pYasuiLimitSatanCameraTrack->position.y = *taskPtr->cursor++;
                g_pYasuiLimitSatanCameraTrack->position.z = *taskPtr->cursor++;
                break;
            case SUMMON_CAMERA_MOVE_LINEAR:
                g_pYasuiLimitSatanCameraTrack->frames = BattleFx_SatanSlamReadCameraScriptOperand(&taskPtr->cursor);
                g_pYasuiLimitSatanCameraTrack->velocity.x = (*taskPtr->cursor++ - g_pYasuiLimitSatanCameraTrack->position.x) / g_pYasuiLimitSatanCameraTrack->frames;
                g_pYasuiLimitSatanCameraTrack->velocity.y = (*taskPtr->cursor++ - g_pYasuiLimitSatanCameraTrack->position.y) / g_pYasuiLimitSatanCameraTrack->frames;
                g_pYasuiLimitSatanCameraTrack->velocity.z = (*taskPtr->cursor++ - g_pYasuiLimitSatanCameraTrack->position.z) / g_pYasuiLimitSatanCameraTrack->frames;
                break;
            case SUMMON_CAMERA_MOVE_ORBIT:
                vecA->x = g_pYasuiLimitSatanCameraOther->position.x - g_pYasuiLimitSatanCameraTrack->position.x;
                vecA->y = g_pYasuiLimitSatanCameraOther->position.y - g_pYasuiLimitSatanCameraTrack->position.y;
                vecA->z = g_pYasuiLimitSatanCameraOther->position.z - g_pYasuiLimitSatanCameraTrack->position.z;
                g_pYasuiLimitSatanCameraTrack->distance = SqrtToInt(vecA->x * vecA->x + vecA->y * vecA->y + vecA->z * vecA->z);
                g_pYasuiLimitSatanCameraTrack->base = g_pYasuiLimitSatanCameraTrack->position;
                g_pYasuiLimitSatanCameraTrack->frames = BattleFx_SatanSlamReadCameraScriptOperand(&taskPtr->cursor);
                vecA->x = *taskPtr->cursor++;
                vecA->y = *taskPtr->cursor++;
                vecA->z = *taskPtr->cursor++;
                g_pYasuiLimitSatanCameraTrack->velocity.x = (vecA->x - g_pYasuiLimitSatanCameraTrack->position.x) / g_pYasuiLimitSatanCameraTrack->frames;
                g_pYasuiLimitSatanCameraTrack->velocity.y = (vecA->y - g_pYasuiLimitSatanCameraTrack->position.y) / g_pYasuiLimitSatanCameraTrack->frames;
                g_pYasuiLimitSatanCameraTrack->velocity.z = (vecA->z - g_pYasuiLimitSatanCameraTrack->position.z) / g_pYasuiLimitSatanCameraTrack->frames;
                switch (g_pYasuiLimitSatanCameraOther->mode) {
                case SUMMON_CAMERA_MOVE_LINEAR:
                    vecB->x = g_pYasuiLimitSatanCameraOther->position.x + g_pYasuiLimitSatanCameraOther->velocity.x * g_pYasuiLimitSatanCameraTrack->frames;
                    vecB->y = g_pYasuiLimitSatanCameraOther->position.y + g_pYasuiLimitSatanCameraOther->velocity.y * g_pYasuiLimitSatanCameraTrack->frames;
                    vecB->z = g_pYasuiLimitSatanCameraOther->position.z + g_pYasuiLimitSatanCameraOther->velocity.z * g_pYasuiLimitSatanCameraTrack->frames;
                    break;
                default:
                    vecB->x = g_pYasuiLimitSatanCameraOther->position.x;
                    vecB->y = g_pYasuiLimitSatanCameraOther->position.y;
                    vecB->z = g_pYasuiLimitSatanCameraOther->position.z;
                    break;
                }
                vecA->x -= vecB->x;
                vecA->y -= vecB->y;
                vecA->z -= vecB->z;
                g_pYasuiLimitSatanCameraTrack->delta = (SqrtToInt(vecA->x * vecA->x + vecA->y * vecA->y + vecA->z * vecA->z) - g_pYasuiLimitSatanCameraTrack->distance) / g_pYasuiLimitSatanCameraTrack->frames;
                break;
            case SUMMON_CAMERA_MOVE_ACCEL:
                g_pYasuiLimitSatanCameraTrack->frames = BattleFx_SatanSlamReadCameraScriptOperand(&taskPtr->cursor);
                vecA->x = *taskPtr->cursor++ - g_pYasuiLimitSatanCameraTrack->position.x;
                vecA->y = *taskPtr->cursor++ - g_pYasuiLimitSatanCameraTrack->position.y;
                vecA->z = *taskPtr->cursor++ - g_pYasuiLimitSatanCameraTrack->position.z;
                g_pYasuiLimitSatanCameraTrack->base.x = ((vecA->x - g_pYasuiLimitSatanCameraTrack->velocity.x * g_pYasuiLimitSatanCameraTrack->frames) * 2) / (g_pYasuiLimitSatanCameraTrack->frames * g_pYasuiLimitSatanCameraTrack->frames);
                g_pYasuiLimitSatanCameraTrack->base.y = ((vecA->y - g_pYasuiLimitSatanCameraTrack->velocity.y * g_pYasuiLimitSatanCameraTrack->frames) * 2) / (g_pYasuiLimitSatanCameraTrack->frames * g_pYasuiLimitSatanCameraTrack->frames);
                g_pYasuiLimitSatanCameraTrack->base.z = ((vecA->z - g_pYasuiLimitSatanCameraTrack->velocity.z * g_pYasuiLimitSatanCameraTrack->frames) * 2) / (g_pYasuiLimitSatanCameraTrack->frames * g_pYasuiLimitSatanCameraTrack->frames);
                break;
            case SUMMON_CAMERA_MOVE_EASED:
                g_pYasuiLimitSatanCameraTrack->frames = BattleFx_SatanSlamReadCameraScriptOperand(&taskPtr->cursor);
                g_pYasuiLimitSatanCameraTrack->easing = *taskPtr->cursor++;
                g_pYasuiLimitSatanCameraTrack->distance = 0;
                g_pYasuiLimitSatanCameraTrack->delta = 0x1000 / g_pYasuiLimitSatanCameraTrack->frames;
                g_pYasuiLimitSatanCameraTrack->base.x = g_pYasuiLimitSatanCameraTrack->position.x;
                g_pYasuiLimitSatanCameraTrack->base.y = g_pYasuiLimitSatanCameraTrack->position.y;
                g_pYasuiLimitSatanCameraTrack->base.z = g_pYasuiLimitSatanCameraTrack->position.z;
                g_pYasuiLimitSatanCameraTrack->velocity.x = *taskPtr->cursor++ - g_pYasuiLimitSatanCameraTrack->position.x;
                g_pYasuiLimitSatanCameraTrack->velocity.y = *taskPtr->cursor++ - g_pYasuiLimitSatanCameraTrack->position.y;
                g_pYasuiLimitSatanCameraTrack->velocity.z = *taskPtr->cursor++ - g_pYasuiLimitSatanCameraTrack->position.z;
                break;
            case SUMMON_CAMERA_ATTACH_BONE:
                if ((g_pYasuiLimitSatanCameraTrack->actor = *taskPtr->cursor++) == 0)
                    g_pYasuiLimitSatanCameraTrack->actor = taskPtr->actor;
                g_pYasuiLimitSatanCameraTrack->bone = *taskPtr->cursor++;
                break;
            case SUMMON_CAMERA_DETACH:
                g_pYasuiLimitSatanCameraTrack->actor = -1;
                break;
            case SUMMON_CAMERA_WAIT_NO_WRITEBACK:
                g_pYasuiLimitSatanCameraTrack->frames = BattleFx_SatanSlamReadCameraScriptOperand(&taskPtr->cursor);
                break;
            case SUMMON_CAMERA_SET_SCRIPT_VALUE:
                g_BattleCameraScriptValue = *taskPtr->cursor++;
                break;
            default:
                taskPtr->active = -1;
                return;
            }
        }
        g_pYasuiLimitSatanCameraTrack = &g_YasuiLimitSatanSlamCameraEye;
        g_pYasuiLimitSatanCameraOther = &g_YasuiLimitSatanSlamCameraFocus;
        for (trackIndex = 0; trackIndex < 2; trackIndex++) {
            switch (g_pYasuiLimitSatanCameraTrack->mode) {
            case SUMMON_CAMERA_WAIT:
                break;
            case SUMMON_CAMERA_MOVE_ACCEL:
                g_pYasuiLimitSatanCameraTrack->velocity.x += g_pYasuiLimitSatanCameraTrack->base.x;
                g_pYasuiLimitSatanCameraTrack->velocity.y += g_pYasuiLimitSatanCameraTrack->base.y;
                g_pYasuiLimitSatanCameraTrack->velocity.z += g_pYasuiLimitSatanCameraTrack->base.z;
            case SUMMON_CAMERA_MOVE_LINEAR:
                g_pYasuiLimitSatanCameraTrack->position.x += g_pYasuiLimitSatanCameraTrack->velocity.x;
                g_pYasuiLimitSatanCameraTrack->position.y += g_pYasuiLimitSatanCameraTrack->velocity.y;
                g_pYasuiLimitSatanCameraTrack->position.z += g_pYasuiLimitSatanCameraTrack->velocity.z;
                break;
            case SUMMON_CAMERA_MOVE_ORBIT:
                g_pYasuiLimitSatanCameraTrack->base.x += g_pYasuiLimitSatanCameraTrack->velocity.x;
                g_pYasuiLimitSatanCameraTrack->base.y += g_pYasuiLimitSatanCameraTrack->velocity.y;
                g_pYasuiLimitSatanCameraTrack->base.z += g_pYasuiLimitSatanCameraTrack->velocity.z;
                g_pYasuiLimitSatanCameraTrack->distance += g_pYasuiLimitSatanCameraTrack->delta;
                wideVec[0] = g_pYasuiLimitSatanCameraOther->position.x - g_pYasuiLimitSatanCameraTrack->base.x;
                wideVec[1] = g_pYasuiLimitSatanCameraOther->position.y - g_pYasuiLimitSatanCameraTrack->base.y;
                wideVec[2] = g_pYasuiLimitSatanCameraOther->position.z - g_pYasuiLimitSatanCameraTrack->base.z;
                VectorNormalToSVector(wideVec, (short *)vecA);
                g_pYasuiLimitSatanCameraTrack->position.x = g_pYasuiLimitSatanCameraOther->position.x - ((vecA->x * g_pYasuiLimitSatanCameraTrack->distance) >> 12);
                g_pYasuiLimitSatanCameraTrack->position.y = g_pYasuiLimitSatanCameraOther->position.y - ((vecA->y * g_pYasuiLimitSatanCameraTrack->distance) >> 12);
                g_pYasuiLimitSatanCameraTrack->position.z = g_pYasuiLimitSatanCameraOther->position.z - ((vecA->z * g_pYasuiLimitSatanCameraTrack->distance) >> 12);
                break;
            case SUMMON_CAMERA_MOVE_EASED:
                g_pYasuiLimitSatanCameraTrack->distance += g_pYasuiLimitSatanCameraTrack->delta;
                easedVal = g_pYasuiLimitSatanCameraTrack->distance;
                easedVal = BattleFx_SatanSlamApplyCameraEasing(easedVal, g_pYasuiLimitSatanCameraTrack->easing);
                g_pYasuiLimitSatanCameraTrack->position.x = g_pYasuiLimitSatanCameraTrack->base.x + ((g_pYasuiLimitSatanCameraTrack->velocity.x * easedVal) >> 12);
                g_pYasuiLimitSatanCameraTrack->position.y = g_pYasuiLimitSatanCameraTrack->base.y + ((g_pYasuiLimitSatanCameraTrack->velocity.y * easedVal) >> 12);
                g_pYasuiLimitSatanCameraTrack->position.z = g_pYasuiLimitSatanCameraTrack->base.z + ((g_pYasuiLimitSatanCameraTrack->velocity.z * easedVal) >> 12);
                break;
            }
            g_pYasuiLimitSatanCameraTrack->frames--;
            g_pYasuiLimitSatanCameraTrack = &g_YasuiLimitSatanSlamCameraFocus;
            g_pYasuiLimitSatanCameraOther = &g_YasuiLimitSatanSlamCameraEye;
        }
    }
    if (taskPtr->matrix) {
        if (g_YasuiLimitSatanSlamCameraEye.mode != SUMMON_CAMERA_WAIT_NO_WRITEBACK) {
            SetRotMatrix((void *)taskPtr->matrix);
            SetTransMatrix((void *)taskPtr->matrix);
            if (g_YasuiLimitSatanSlamCameraEye.actor == -1) {
                RotTransPoint(&g_YasuiLimitSatanSlamCameraEye.position, wideVec, &projFlags);
                g_BattleCameraPosition.cameraPosX = wideVec[0];
                g_BattleCameraPosition.cameraPosY = wideVec[1];
                g_BattleCameraPosZ = wideVec[2];
            } else {
                RotateSVectorByInstalledMatrix(&g_YasuiLimitSatanSlamCameraEye.position, wideVec);
                if (g_YasuiLimitSatanSlamCameraEye.bone != -1) {
                    Battle_GetBoneWorldPos(g_YasuiLimitSatanSlamCameraEye.actor, g_YasuiLimitSatanSlamCameraEye.bone, (short *)vecA);
                } else {
                    vecA->x = g_BattleActorRecords[g_YasuiLimitSatanSlamCameraEye.actor].posX;
                    vecA->y = g_BattleActorRecords[g_YasuiLimitSatanSlamCameraEye.actor].posY;
                    vecA->z = g_BattleActorRecords[g_YasuiLimitSatanSlamCameraEye.actor].posZ;
                }
                g_BattleCameraPosition.cameraPosX = wideVec[0] + vecA->x;
                g_BattleCameraPosition.cameraPosY = wideVec[1] + vecA->y;
                g_BattleCameraPosZ = wideVec[2] + vecA->z;
                SetRotMatrix((void *)taskPtr->matrix);
                SetTransMatrix((void *)taskPtr->matrix);
            }
        }
        if (g_YasuiLimitSatanSlamCameraFocus.mode != SUMMON_CAMERA_WAIT_NO_WRITEBACK) {
            if (g_YasuiLimitSatanSlamCameraFocus.actor == -1) {
                RotTransPoint(&g_YasuiLimitSatanSlamCameraFocus.position, wideVec, &projFlags);
                g_BattleCameraFocalPoint.focalPointX = wideVec[0];
                g_BattleCameraFocalPoint.focalPointY = wideVec[1];
                g_BattleCameraFocusZ = wideVec[2];
            } else {
                RotateSVectorByInstalledMatrix(&g_YasuiLimitSatanSlamCameraFocus.position, wideVec);
                if (g_YasuiLimitSatanSlamCameraFocus.bone != -1) {
                    Battle_GetBoneWorldPos(g_YasuiLimitSatanSlamCameraFocus.actor, g_YasuiLimitSatanSlamCameraFocus.bone, (short *)vecA);
                } else {
                    vecA->x = g_BattleActorRecords[g_YasuiLimitSatanSlamCameraFocus.actor].posX;
                    vecA->y = g_BattleActorRecords[g_YasuiLimitSatanSlamCameraFocus.actor].posY;
                    vecA->z = g_BattleActorRecords[g_YasuiLimitSatanSlamCameraFocus.actor].posZ;
                }
                g_BattleCameraFocalPoint.focalPointX = wideVec[0] + vecA->x;
                g_BattleCameraFocalPoint.focalPointY = wideVec[1] + vecA->y;
                g_BattleCameraFocusZ = wideVec[2] + vecA->z;
            }
        }
    } else {
        if (g_YasuiLimitSatanSlamCameraEye.mode != SUMMON_CAMERA_WAIT_NO_WRITEBACK) {
            *(int *)&g_BattleCameraPosition = *(int *)&g_YasuiLimitSatanSlamCameraEye.position;
            *(int *)&g_BattleCameraPosZ = *(int *)&g_YasuiLimitSatanSlamCameraEye.position.z;
        }
        if (g_YasuiLimitSatanSlamCameraFocus.mode != SUMMON_CAMERA_WAIT_NO_WRITEBACK) {
            *(int *)&g_BattleCameraFocalPoint = *(int *)&g_YasuiLimitSatanSlamCameraFocus.position;
            *(int *)&g_BattleCameraFocusZ = *(int *)&g_YasuiLimitSatanSlamCameraFocus.position.z;
        }
    }
}

/* Reads a camera script operand, resolving negative indices from the table. */
// FUNCTION: FF7 0x0045de8e
short __cdecl BattleFx_SatanSlamReadCameraScriptOperand(short **cursor)
{
    int operand;

    operand = **cursor;
    *cursor += 1;
    if (operand < 0) {
        operand = (&g_YasuiLimitSatanSlamCameraScriptShortTable.battleLimitSatanCameraOperandTable)[-operand];
    }
    return (short)operand;
}

/* Computes ease-in / ease-out curve interpolation for camera movement. */
// FUNCTION: FF7 0x0045dec8
int __cdecl BattleFx_SatanSlamApplyCameraEasing(int value, int amount)
{
    int i;
    int blend;
    int initial;

    initial = value;
    if (amount > 0) {
        blend = amount >> 8;
        for (i = 0; i < blend; i++) {
            value = SinFixed(value / 4);
        }
    } else if (amount < 0) {
        amount = -amount;
        blend = amount >> 8;
        value = 0x1000 - value;
        for (i = 0; i < blend; i++) {
            value = SinFixed(value / 4);
        }
        value = 0x1000 - value;
    } else {
        return value;
    }
    blend = (amount & 0xFF) + 1;
    value = value * blend + initial * (0x100 - blend) >> 8;
    return value;
}

/* Resets the 8 trail point ring buffers. */
// FUNCTION: FF7 0x0045dfb4
void __cdecl BattleFx_LimitSatanSlamResetTrailRingBuffers(void)
{
    int ringIndex;
    int entryIndex;
    int padWord; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */

    for (ringIndex = 0; ringIndex < 8; ringIndex++) {
        g_YasuiLimitSatanSlamTrailRingBuffers[ringIndex].count = 0;
        g_YasuiLimitSatanSlamTrailRingBuffers[ringIndex].startIndex = 0;
        g_YasuiLimitSatanSlamTrailRingBuffers[ringIndex].writeIndex = 0;
        for (entryIndex = 0; entryIndex < 8; entryIndex++) {
            g_YasuiLimitSatanSlamTrailRingBuffers[ringIndex].points[entryIndex] = 0;
        }
    }
}

/* Resets particle record table and clears active particle count. */
// FUNCTION: FF7 0x0045e036
void __cdecl BattleFx_LimitSatanSlamResetParticleRecords(void)
{
    int p;
    int spareValue[2]; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */

    g_YasuiLimitSatanSlamParticleRecordCursor = 0;
    for (p = 0; p < 8; p++) {
        g_YasuiLimitSatanSlamParticleRecords[p].flags = 0;
    }
}

/* Requests offscreen render targets for rendering the stage mesh background. */
// FUNCTION: FF7 0x0045e077
void __cdecl BattleFx_LimitSatanSlamQueueStageOffscreenRequests(BattleFxOffscreenCaptureReq *record)
{
#pragma pack(push, 1)
    /* Locals by stack slot: see FRAME UNION in lib/codegen.h. */
    union {
        unsigned char storage[76];
        int stageId;
        struct { unsigned char pad_to_4[0x4]; GfxOffscreenRequest *request; };
        struct { unsigned char pad_to_8[0x8]; PsxMatrix matrix; };
        struct { unsigned char pad_to_28[0x28]; int divisorY; };
        struct { unsigned char pad_to_2C[0x2C]; int divisorX; };
        struct { unsigned char pad_to_30[0x30]; short angles[3]; };
        struct { unsigned char pad_to_38[0x38]; int scale[3]; };
        struct { unsigned char pad_to_48[0x48]; int zOffset; };
    } frame;
#pragma pack(pop)

    frame.divisorX = 23;
    frame.divisorY = 28;
    frame.zOffset = 5;
    if (g_YasuiLimitSatanSlamMirrorFlag != 0) {
        frame.angles[0] = 0x400 /* 90 deg */;
        frame.angles[1] = 0x800 /* 180 deg */;
        frame.angles[2] = 0;
        frame.matrix.t[0] = g_YasuiLimitSatanSlamTransformMatrix.t[0] / frame.divisorX;
        frame.matrix.t[1] = -(g_YasuiLimitSatanSlamTransformMatrix.t[2] / frame.divisorY) - frame.zOffset;
    } else {
        frame.angles[0] = 0x400 /* 90 deg */;
        frame.angles[1] = 0;
        frame.angles[2] = 0;
        frame.matrix.t[0] = -(g_YasuiLimitSatanSlamTransformMatrix.t[0] / frame.divisorX);
        frame.matrix.t[1] = g_YasuiLimitSatanSlamTransformMatrix.t[2] / frame.divisorY - frame.zOffset;
    }
    frame.matrix.t[2] = 0x200;
    RotMatrixXYZ(frame.angles, &frame.matrix);
    frame.scale[0] = 0x1000 / frame.divisorX;
    frame.scale[2] = 0x1000 / frame.divisorY;
    frame.scale[1] = 1;
    ScaleMatrix(&frame.matrix, frame.scale);
    SetRotMatrix(&frame.matrix);
    SetTransMatrix(&frame.matrix);
    if (g_pBattle3dScene != 0 && g_pBattle3dScene->stageId != 0) {
        frame.stageId = g_pBattle3dScene->stageId;
        frame.request = (GfxOffscreenRequest *)Battle3d_AcquireOffscreenRequest();
        if (frame.request != 0) {
            frame.request->kind = GFX_OFFSCREEN_REQUEST_MESH;
            frame.request->mesh = (int)BattleStage_GetPartMesh(1, (struct Battle3dStageRecord *)frame.stageId);
            GtePsxMatrixToFloat4x4Transposed(&frame.matrix, (char *)frame.request + 0x88);
            frame.request->pageFillEnabled = 0;
            frame.request->renderKind = 0xC;
            frame.request->blendMode = BLEND_ADDITIVE;
            frame.request->blendMode = BLEND_NONE;
            frame.request->viewportX = record->viewportX;
            frame.request->viewportY = record->viewportY;
            frame.request->viewportW = record->viewportW;
            frame.request->viewportH = record->viewportH;
            frame.request->pageFillStepX = 1;
            frame.request->pageFillStepY = 1;
            g_YasuiLimitSatanSlamOffscreenSlot0 = frame.request->slotIndex;
        }
        frame.request = (GfxOffscreenRequest *)Battle3d_AcquireOffscreenRequest();
        if (frame.request != 0) {
            frame.request->kind = GFX_OFFSCREEN_REQUEST_MESH;
            frame.request->mesh = (int)BattleStage_GetPartMesh(1, (struct Battle3dStageRecord *)frame.stageId);
            GtePsxMatrixToFloat4x4Transposed(&frame.matrix, (char *)frame.request + 0x88);
            frame.request->pageFillEnabled = 0;
            frame.request->renderKind = 4;
            frame.request->blendMode = BLEND_ADDITIVE;
            frame.request->blendMode = BLEND_NONE;
            frame.request->viewportX = record->viewportX;
            frame.request->viewportY = record->viewportY;
            frame.request->viewportW = record->viewportW;
            frame.request->viewportH = record->viewportH;
            frame.request->pageFillStepX = 1;
            frame.request->pageFillStepY = 1;
            g_YasuiLimitSatanSlamOffscreenSlot1 = frame.request->slotIndex;
        }
    }
}

/* Computes per-vertex translation deltas between working mesh and reference pose. */
// FUNCTION: FF7 0x0045e343
void __cdecl BattleFx_LimitSatanSlamComputeVertexDeltas(SVECTOR *refPose, SVECTOR *workVertices, BattleFxShatterMeshDelta *deltas)
{
    int i;

    for (i = 0; i < 309; i++) {
        deltas[i].deltaX = workVertices[i].vx - refPose[i].vx;
        deltas[i].deltaY = workVertices[i].vy - refPose[i].vy;
        deltas[i].deltaZ = workVertices[i].vz - refPose[i].vz;
    }
}

/* Master timeline controller task for Satan limit effect: handles screen flashes, audio, and phase dispatch. */
// FUNCTION: FF7 0x0045e3ce
void __cdecl BattleFx_LimitSatanSlamTimelineTask(void)
{
#pragma pack(push, 1)
    /* Locals by stack slot: see FRAME UNION in lib/codegen.h. */
    union {
        unsigned char storage[48];
        int quadHeight;
        struct { unsigned char pad_to_4[0x4]; int quadRaw0; };
        struct { unsigned char pad_to_8[0x8]; int quadY; };
        struct { unsigned char pad_to_C[0xC]; int quadX; };
        struct { unsigned char pad_to_10[0x10]; int quadTexY; };
        struct { unsigned char pad_to_14[0x14]; int quadTexX; };
        struct { unsigned char pad_to_18[0x18]; int quadRaw2; };
        struct { unsigned char pad_to_1C[0x1C]; int quadWidth; };
        struct { unsigned char pad_to_20[0x20]; BattleFxLimitSatanSlamState *state; };
        struct { unsigned char pad_to_24[0x24]; BattleFxLimitSatanSlamStageSlot *stageSlot; };
        struct { unsigned char pad_to_28[0x28]; int actorIdx; };
        struct { unsigned char pad_to_2C[0x2C]; short level; };
    } frame;
#pragma pack(pop)

    if (g_BattleIsPaused != 0) {
        return;
    }
    if (DEAD_IN_RETAIL) {
        frame.quadX = g_YasuiLimitSatanSlamMeshTimeStep % 512;
        g_YasuiLimitSatanSlamMeshTimeStep++;
        frame.quadY = 0;
        frame.quadWidth = 256;
        frame.quadHeight = 256;
        frame.quadTexX = 0;
        frame.quadTexY = 0;
        frame.quadRaw0 = 0;
        frame.quadRaw2 = -1;
        if (Battle3d_GetOffscreenRenderObject(g_YasuiLimitSatanSlamOffscreenSlot0) != 0) {
            Gfx_EmitPsxTexturedSpriteQuad(frame.quadX, frame.quadY, frame.quadWidth, frame.quadHeight, frame.quadTexX, frame.quadTexY, frame.quadRaw0, FLOAT_ONE_BITS, frame.quadRaw2, 0,
                                          (GfxPsxSpriteQuadState *)Battle3d_GetOffscreenRenderObject(g_YasuiLimitSatanSlamOffscreenSlot0));
        }
    }
    frame.state = (BattleFxLimitSatanSlamState *)&g_BattleTaskSlotBuffer.secondarySlots[g_BattleSecondaryTaskActiveSlotIdx];
    switch (frame.state->stage) {
    case SATAN_STAGE_WAIT:
        if (frame.state->timer < 15) {
            break;
        }
        frame.state->stage = SATAN_STAGE_START_MESH;
    case SATAN_STAGE_START_MESH:
        frame.stageSlot = (BattleFxLimitSatanSlamStageSlot *)&g_BattleTaskSlotBuffer.secondarySlots[(short)Battle_AllocateSecondaryResourceSlot(BattleFx_LimitSatanSlamStageMeshTimelineTask)];
        frame.stageSlot->centroid = frame.state->centroid;
        frame.stageSlot->index = 0;
        frame.stageSlot->stage = SATAN_MESH_STAGE_RISE;
        frame.state->stage = SATAN_STAGE_RUNNING;
        break;
    }
    if (g_YasuiLimitSatanSlamStateFlags & 0x10000000) {
        g_YasuiLimitSatanSlamStateFlags &= 0xEFFFFFFF;
        frame.state->startTimer = frame.state->timer;
    }
    if (frame.state->timer < 16) {
        frame.level = 0;
    } else if (frame.state->timer >= 16 && frame.state->timer < 32) {
        g_BattleFxTimelineState.red = g_BattleFxTimelineState.channel1 = g_BattleFxTimelineState.channel2 = 0;
        frame.level = (frame.state->timer - 0x10) << 7;
    } else if (frame.state->timer >= frame.state->startTimer) {
        frame.level = 0x800 - ((frame.state->timer - frame.state->startTimer) << 8);
    } else {
        frame.level = 0x800;
    }
    if (frame.state->timer == 41) {
        for (frame.actorIdx = 0; frame.actorIdx < 10; frame.actorIdx++) {
            if (g_YasuiLimitSatanSlamTargetMask & (1 << frame.actorIdx)) {
                Battle_PostActorHitOrHurtMessage(frame.actorIdx);
            }
        }
    }
    if (frame.state->timer == 97 && (g_YasuiLimitSatanSlamStateFlags & 0x20000000) == 0) {
        for (frame.actorIdx = 0; frame.actorIdx < 10; frame.actorIdx++) {
            if (g_YasuiLimitSatanSlamTargetMask & (1 << frame.actorIdx)) {
                Battle_PostActorHitOrHurtMessage(frame.actorIdx);
            }
        }
    }
    if (frame.state->timer >= frame.state->startTimer + 8) {
        if ((g_YasuiLimitSatanSlamStateFlags & 0x20000000) == 0) {
            for (frame.actorIdx = 0; frame.actorIdx < 10; frame.actorIdx++) {
                g_BattleActorRecords[frame.actorIdx].posY = g_YasuiLimitSatanSlamSavedActorPositions[frame.actorIdx].posY;
                if ((g_YasuiLimitSatanSlamSavedActorFlags[frame.actorIdx] & 0x10) == 0) {
                    g_BattleActorRecords[frame.actorIdx].drawFlags &= 0xEF;
                }
            }
        }
        frame.level = 0;
        frame.state->ownerSlot = BATTLE_TASK_FREE;
        g_YasuiLimitSatanSlamStateFlags |= 0x800000C0;
        g_BattleScriptEffectFlag = 0;
        if (g_YasuiLimitSatanSlamOffscreenSlot0 >= 0) {
            Battle3d_ReleaseOffscreenSlot(g_YasuiLimitSatanSlamOffscreenSlot0);
            g_YasuiLimitSatanSlamOffscreenSlot0 = -1;
        }
        if (g_YasuiLimitSatanSlamOffscreenSlot1 >= 0) {
            Battle3d_ReleaseOffscreenSlot(g_YasuiLimitSatanSlamOffscreenSlot1);
            g_YasuiLimitSatanSlamOffscreenSlot1 = -1;
        }
    }
    g_BattleFxTimelineState.startValue = frame.level;
    frame.state->timer++;
}

/* Timeline task animating stage mesh deformation, texturing, and fragment transitions. */
// FUNCTION: FF7 0x0045e79c
void __cdecl BattleFx_LimitSatanSlamStageMeshTimelineTask(void)
{
#pragma pack(push, 1)
    /* Locals by stack slot: see FRAME UNION in lib/codegen.h. */
    union {
        unsigned char storage[92];
        PsxMatrix matrix;
        struct {
            unsigned char pad[76];
            int scale[3];
        } vectors;
        struct { unsigned char pad_to_20[0x20]; BattleFxLimitSatanSlamStageSlot *stageSlot; };
        struct { unsigned char pad_to_24[0x24]; BattleFxSatanSlamStageTask *stageTask; };
        struct { unsigned char pad_to_28[0x28]; int rangeEnd; };
        struct { unsigned char pad_to_30[0x30]; int fraction; };
        struct { unsigned char pad_to_34[0x34]; BattleFxLimitSatanSlamMeshState *meshState; };
        struct { unsigned char pad_to_3C[0x3C]; int deltaScale; };
        struct { unsigned char pad_to_48[0x48]; int rangeStart; };
    } frame;
#pragma pack(pop)

    frame.stageSlot = (BattleFxLimitSatanSlamStageSlot *)&g_BattleTaskSlotBuffer.secondarySlots[g_BattleSecondaryTaskActiveSlotIdx];
    frame.meshState = (BattleFxLimitSatanSlamMeshState *)Gfx_GetPsxScratchpadPtr(0);
    switch (frame.stageSlot->stage) {
    case SATAN_MESH_STAGE_RISE:
        frame.rangeStart = frame.stageSlot->index * 219;
        frame.rangeEnd = (frame.stageSlot->index + 1) * 219;
        frame.fraction = frame.stageSlot->index << 8;
        if (g_BattleIsPaused != 0) {
            break;
        }
        if (frame.stageSlot->index == 0) {
            Battle_DispatchSfxOpcodeDirect(SOUND_SFX_PLAY_1, Battle_ComputePanForEntity(g_YasuiLimitSatanSlamTargetMask), 0x14C);
        }
        if (frame.stageSlot->index < 16) {
            break;
        }
        frame.stageSlot->stage = SATAN_MESH_STAGE_HOLD;
        frame.stageSlot->index = 0;
    case SATAN_MESH_STAGE_HOLD:
        frame.rangeEnd = 3510;
        frame.rangeStart = frame.rangeEnd;
        frame.fraction = 0x1000;
        if (g_BattleIsPaused != 0) {
            break;
        }
        if (frame.stageSlot->index == 4) {
            frame.stageTask = (BattleFxSatanSlamStageTask *)BATTLE_NEW_TASK_SLOT(BattleFx_LimitSatanSlamMirroredBurstModelsTask);
            frame.stageTask->scale = 0;
            frame.stageTask->scaleStep = 0xE49;
            Battle_DispatchSfxOpcodeDirect(SOUND_SFX_PLAY_1, Battle_ComputePanForEntity(g_YasuiLimitSatanSlamTargetMask), 0x189);
        }
        if (frame.stageSlot->index == 21) {
            g_YasuiLimitSatanSlamStateFlags |= 0x40000040;
            (frame.stageSlot->index)++;
        }
        if (frame.stageSlot->index < 32) {
            break;
        }
        if ((g_YasuiLimitSatanSlamStateFlags & 0x20000000) != 0) {
            frame.stageSlot->stage = SATAN_MESH_STAGE_SHATTER;
        } else {
            frame.stageSlot->stage = SATAN_MESH_STAGE_DEFORM;
        }
        frame.stageSlot->index = 0;
        break;
    case SATAN_MESH_STAGE_DEFORM:
        frame.rangeEnd = 3510;
        frame.rangeStart = frame.rangeEnd;
        frame.fraction = 0x1000;
        if (g_BattleIsPaused != 0) {
            break;
        }
        if (frame.stageSlot->index == 1) {
            Battle_DispatchSfxOpcodeDirect(SOUND_SFX_PLAY_1, Battle_ComputePanForEntity(g_YasuiLimitSatanSlamTargetMask), 0x14B);
        }
        frame.deltaScale = frame.stageSlot->index << 8;
        BattleFx_LimitSatanSlamCopyMeshPoseVertices(&g_YasuiLimitSatanSlamSourceMeshAndPoseBlob.poseVertexBuffer);
        BattleFx_LimitSatanSlamAddScaledVertexDeltas((struct SVECTOR *)&g_YasuiLimitSatanSlamWorkingMeshBlob.battleLimitSatanPoseVertexBuffer, (struct BattleFxShatterMeshDelta *)&g_YasuiLimitSatanSlamVertexDeltas, 309, frame.deltaScale);
        if (frame.stageSlot->index < 16) {
            break;
        }
        frame.stageSlot->stage = SATAN_MESH_STAGE_PARTICLES;
        frame.stageSlot->index = 0;
    case SATAN_MESH_STAGE_PARTICLES:
        frame.rangeEnd = 3510;
        frame.rangeStart = frame.rangeEnd;
        frame.fraction = 0x1000;
        if (g_BattleIsPaused != 0) {
            break;
        }
        if (frame.stageSlot->index == 0) {
            Battle_DispatchSfxOpcodeDirect(SOUND_SFX_PLAY_1, Battle_ComputePanForEntity(g_YasuiLimitSatanSlamTargetMask), 0x1A5);
        }
        if (frame.stageSlot->index == 6) {
            frame.stageTask = (BattleFxSatanSlamStageTask *)BATTLE_NEW_TASK_SLOT(BattleFx_LimitSatanSlamSpawnTrailedParticlesTask);
        }
        if (frame.stageSlot->index < 70) {
            break;
        }
        frame.stageSlot->stage = SATAN_MESH_STAGE_SHATTER;
        frame.stageSlot->index = 0;
        break;
    case SATAN_MESH_STAGE_SHATTER:
        frame.rangeStart = 3510;
        frame.rangeEnd = 3510 - (frame.stageSlot->index + 1) * 109;
        if (frame.rangeEnd < 0) {
            frame.rangeEnd = 0;
        }
        if (g_BattleIsPaused != 0) {
            break;
        }
        if (frame.stageSlot->index == 1) {
            Battle_DispatchSfxOpcodeDirect(SOUND_SFX_PLAY_1, Battle_ComputePanForEntity(g_YasuiLimitSatanSlamTargetMask), 0x152);
        }
        if (frame.stageSlot->index <= 32) {
            break;
        }
        frame.stageSlot->stage = SATAN_MESH_STAGE_CLEAR;
        frame.stageSlot->index = 0;
        break;
    case SATAN_MESH_STAGE_CLEAR:
        frame.fraction = 0;
        frame.rangeEnd = frame.fraction;
        frame.rangeStart = frame.rangeEnd;
        if (g_BattleIsPaused != 0) {
            break;
        }
        if (frame.stageSlot->index < 2) {
            break;
        }
        frame.stageSlot->stage = SATAN_MESH_STAGE_DONE;
        frame.stageSlot->index = 0;
    case SATAN_MESH_STAGE_DONE:
        frame.fraction = 0;
        frame.rangeEnd = frame.fraction;
        frame.rangeStart = frame.rangeEnd;
        frame.stageSlot->ownerSlot = BATTLE_TASK_FREE;
        g_YasuiLimitSatanSlamStateFlags |= 0x10000000;
    }
    frame.matrix = g_YasuiLimitSatanSlamTransformMatrix;
    frame.vectors.scale[2] = 0x1000 /* 1.0 */;
    frame.vectors.scale[0] = frame.vectors.scale[2];
    frame.vectors.scale[1] = frame.rangeStart;
    ScaleMatrix(&frame.matrix, &frame.vectors.scale[0]);
    frame.meshState->meshBlob = (int)&g_YasuiLimitSatanSlamWorkingMeshBlob;
    frame.meshState->drawList = g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED;
    frame.meshState->otShift = 0xC;
    frame.meshState->primCursor = g_BattleFxActiveDrawListPtr;
    if (frame.stageSlot->stage < SATAN_MESH_STAGE_SHATTER) {
        MultiplyMatrix((void *)g_BattleCameraTransform.matrix, &frame.matrix, &frame.matrix);
        SetRotMatrix(&frame.matrix);
        SetTransMatrix(&frame.matrix);
        RefreshGlobalTransformState();
        frame.meshState->drawMode = 2;
        frame.meshState->shade = 0x80808080;
        Gfx_SetPsxPrimQuadState(GFX_PSX_PRIM_POLY_FT3, BLEND_NONE, (GfxPsxSpriteQuadState *)Battle3d_GetOffscreenRenderObject(g_YasuiLimitSatanSlamOffscreenSlot1));
        Gfx_SetPsxPrimQuadState(GFX_PSX_PRIM_POLY_FT3, BLEND_ADDITIVE, (GfxPsxSpriteQuadState *)Battle3d_GetOffscreenRenderObject(g_YasuiLimitSatanSlamOffscreenSlot1));
        Gfx_SetPsxPrimQuadState(GFX_PSX_PRIM_POLY_FT4, BLEND_NONE, (GfxPsxSpriteQuadState *)Battle3d_GetOffscreenRenderObject(g_YasuiLimitSatanSlamOffscreenSlot0));
        Gfx_SetPsxPrimQuadState(GFX_PSX_PRIM_POLY_FT4, BLEND_ADDITIVE, (GfxPsxSpriteQuadState *)Battle3d_GetOffscreenRenderObject(g_YasuiLimitSatanSlamOffscreenSlot0));
        g_BattleFxActiveDrawListPtr = BattleFx_LimitSatanSlamDrawPsxMesh(frame.meshState, frame.fraction);
    } else {
        MultiplyMatrix((void *)g_BattleCameraTransform.matrix, &frame.matrix, &frame.meshState->cameraMatrix);
        SetDrawColorRGB(0, 0, 0);
        Gfx_SetPsxPrimQuadState(GFX_PSX_PRIM_POLY_FT3, BLEND_NONE, (GfxPsxSpriteQuadState *)Battle3d_GetOffscreenRenderObject(g_YasuiLimitSatanSlamOffscreenSlot1));
        Gfx_SetPsxPrimQuadState(GFX_PSX_PRIM_POLY_FT3, BLEND_ADDITIVE, (GfxPsxSpriteQuadState *)Battle3d_GetOffscreenRenderObject(g_YasuiLimitSatanSlamOffscreenSlot1));
        Gfx_SetPsxPrimQuadState(GFX_PSX_PRIM_POLY_FT4, BLEND_NONE, (GfxPsxSpriteQuadState *)Battle3d_GetOffscreenRenderObject(g_YasuiLimitSatanSlamOffscreenSlot0));
        Gfx_SetPsxPrimQuadState(GFX_PSX_PRIM_POLY_FT4, BLEND_ADDITIVE, (GfxPsxSpriteQuadState *)Battle3d_GetOffscreenRenderObject(g_YasuiLimitSatanSlamOffscreenSlot0));
        g_BattleFxActiveDrawListPtr = BattleFx_LimitSatanSlamDrawPsxFragmentMesh(frame.meshState, frame.stageSlot->index + 4);
    }
    BattleFx_LimitSatanSlamSetActorHeightsFromMesh(frame.meshState, frame.rangeEnd);
    if (g_BattleIsPaused != 0) {
        return;
    }
    (frame.stageSlot->timer)++;
    (frame.stageSlot->index)++;
}

/* Accumulates scaled vertex deltas into target mesh vertex buffer. */
// FUNCTION: FF7 0x0045edef
void __cdecl BattleFx_LimitSatanSlamAddScaledVertexDeltas(SVECTOR *target, BattleFxShatterMeshDelta *deltas, int count, int factor)
{
    int i;

    for (i = 0; i < count; i++) {
        target[i].vx += (short)(deltas[i].deltaX * factor >> 12);
        target[i].vy += (short)(deltas[i].deltaY * factor >> 12);
        target[i].vz += (short)(deltas[i].deltaZ * factor >> 12);
    }
}

/* Draws textured triangles and quads of the Satan stage mesh. */
// FUNCTION: FF7 0x0045ee98
int __cdecl BattleFx_LimitSatanSlamDrawPsxMesh(BattleFxLimitSatanSlamMeshState *meshState, int lighting)
{
    char *vertBase;
    int cursor;

    vertBase = (char *)meshState->meshBlob + 4;
    cursor = (int)(vertBase + *(int *)meshState->meshBlob);
    meshState->baseFlags = *(int *)cursor & 0xFFFF0000;
    cursor = BattleFx_LimitSatanSlamDrawPsxTexturedTriangles(meshState, vertBase, cursor, lighting);
    cursor = BattleFx_LimitSatanSlamDrawPsxTexturedQuads(meshState, vertBase, cursor, lighting);
    return meshState->primCursor;
}

/* Transforms and submits textured PSX triangles for the stage mesh. */
// FUNCTION: FF7 0x0045ef06
int __cdecl BattleFx_LimitSatanSlamDrawPsxTexturedTriangles(BattleFxLimitSatanSlamMeshState *meshState, char *vertexBase, int triBlob, int lighting)
{
    int level;
    int shift;
    YasuiSatanSlamTriangleRecord *entry;
    YasuiSatanSlamTriPrim *primPointer;
    int index;
    int numTriangles;
    int padStorage; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    int mode;

    numTriangles = *(int *)triBlob & 0xFFFF;
    mode = meshState->drawMode;
    shift = 0xE - meshState->otShift;
    entry = (YasuiSatanSlamTriangleRecord *)(triBlob + 4);
    primPointer = (YasuiSatanSlamTriPrim *)Gfx_GetPsxPacketScratchPtr();
    for (index = 0; index < numTriangles; index++, entry++) {
        meshState->v0 = *(SVECTOR *)(vertexBase + entry->vertexOffset0);
        meshState->v1 = *(SVECTOR *)(vertexBase + entry->vertexOffset1);
        meshState->v2 = *(SVECTOR *)(vertexBase + entry->vertexOffset2);
        StoreDeferredDrawArgs(&meshState->v0x, &meshState->v1x, &meshState->v2x);
        ApplyDeferredDrawArgs();
        primPointer->tag = primPointer->tag & 0xFFFFFF | 0x7000000;
        primPointer->primFlags = entry->primFlags | meshState->baseFlags;
        primPointer->color0 = entry->color0;
        Gfx_PsxStoreClearFlag(&meshState->flags);
        if ((meshState->flags & 0x60000) != 0) {
            continue;
        }
        primPointer->color1 = entry->color1;
        Gfx_PsxStoreFrontFacing(&meshState->translucency);
        if (meshState->translucency > 0 || (mode & 1) != 0) {
            Gfx_ReadTransformOrderingDepth2(&meshState->orderingDepth);
            level = entry->textureIndex & 0xFF;
            if ((mode & 2) != 0) {
                SetDrawColorRGB(level, level, level);
            } else {
                meshState->shade = level << 0x10 | level << 8 | level;
            }
            Gfx_ShadePsxVertexColor((CVECTOR *)&meshState->shade, lighting, (CVECTOR *)((int)primPointer + 4));
            primPointer->command = 0x24;
            if (g_BattleUiScalingMode != 2) {
                primPointer->u0 >>= 1;
                primPointer->v0 >>= 1;
                primPointer->u1 >>= 1;
                primPointer->v1 >>= 1;
                primPointer->u2 >>= 1;
                primPointer->v2 >>= 1;
            }
            Gfx_DrawPsxPrimitive(primPointer);
        }
    }
    meshState->primCursor = (int)primPointer;
    return (int)entry;
}

/* Transforms and submits textured PSX quads for the stage mesh. */
// FUNCTION: FF7 0x0045f167
int __cdecl BattleFx_LimitSatanSlamDrawPsxTexturedQuads(BattleFxLimitSatanSlamMeshState *meshState, char *vertexBase, int quadBlob, int lighting)
{
    int level;
    int shift;
    BattleFxSatanSlamQuadRecord *entry;
    BattleFxSatanSlamTexturedQuadPrim *primPointer;
    int index;
    int numQuads;
    int padStorage; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    int mode;

    numQuads = *(int *)quadBlob;
    mode = meshState->drawMode;
    shift = 0xE - meshState->otShift;
    entry = (BattleFxSatanSlamQuadRecord *)(quadBlob + 4);
    primPointer = (BattleFxSatanSlamTexturedQuadPrim *)Gfx_GetPsxPacketScratchPtr();
    for (index = 0; index < numQuads; index++, entry++) {
        meshState->v0 = *(SVECTOR *)(vertexBase + entry->vertexOffset0);
        meshState->v1 = *(SVECTOR *)(vertexBase + entry->vertexOffset1);
        meshState->v2 = *(SVECTOR *)(vertexBase + entry->vertexOffset2);
        meshState->v3 = *(SVECTOR *)(vertexBase + entry->vertexOffset3);
        StoreDeferredDrawArgs(&meshState->v0x, &meshState->v1x, &meshState->v2x);
        ApplyDeferredDrawArgs();
        primPointer->tag = primPointer->tag & 0xFFFFFF | 0x9000000;
        primPointer->flags = entry->flags | meshState->baseFlags;
        primPointer->color0 = entry->color0;
        Gfx_PsxStoreClearFlag(&meshState->flags);
        if ((meshState->flags & 0x60000) != 0) {
            continue;
        }
        primPointer->color1 = entry->color1;
        primPointer->color2 = entry->color2;
        Gfx_PsxStoreFrontFacing(&meshState->translucency);
        if (meshState->translucency > 0 || (mode & 1) != 0) {
            SetPendingResourceHandle((GfxPsxShortVertexSlot *)&meshState->v3x);
            ApplyPendingResourceHandle();
            Gfx_ReadTransformOrderingDepth2(&meshState->orderingDepth);
            if (meshState->orderingDepth > 0) {
                level = entry->level & 0xFF;
                if ((mode & 2) != 0) {
                    SetDrawColorRGB(level, level, level);
                } else {
                    meshState->shade = level << 0x10 | level << 8 | level;
                }
                Gfx_ShadePsxVertexColor((CVECTOR *)&meshState->shade, lighting, (CVECTOR *)((int)primPointer + 4));
                primPointer->code = 0x2C;
                if (g_BattleUiScalingMode != 2) {
                    primPointer->u0 >>= 1;
                    primPointer->v0 >>= 1;
                    primPointer->u1 >>= 1;
                    primPointer->v1 >>= 1;
                    primPointer->u2 >>= 1;
                    primPointer->v2 >>= 1;
                    primPointer->u3 >>= 1;
                    primPointer->v3 >>= 1;
                }
                Gfx_DrawPsxPrimitive(primPointer);
            }
        }
    }
    meshState->primCursor = (int)primPointer;
    return (int)entry;
}

/* Draws exploding mesh fragment triangles and quads. */
// FUNCTION: FF7 0x0045f431
int __cdecl BattleFx_LimitSatanSlamDrawPsxFragmentMesh(BattleFxLimitSatanSlamMeshState *meshState, int lighting)
{
    BattleFxSatanSlamFragmentPrimitive *fragPrim;
    char *base;

    base = (char *)meshState->meshBlob + 4;
    fragPrim = (BattleFxSatanSlamFragmentPrimitive *)(base + *(int *)meshState->meshBlob);
    meshState->baseFlags = *(int *)fragPrim & 0xFFFF0000;
    meshState->fragmentIndex = 0;
    fragPrim = (BattleFxSatanSlamFragmentPrimitive *)BattleFx_LimitSatanSlamDrawPsxTexturedFragmentTriangles(meshState, base, fragPrim, lighting);
    fragPrim = (BattleFxSatanSlamFragmentPrimitive *)BattleFx_LimitSatanSlamDrawPsxTexturedFragmentQuads(meshState, base, fragPrim, lighting);
    return meshState->primCursor;
}

/* Transforms and renders textured shattering triangle fragments. */
// FUNCTION: FF7 0x0045f4a9
int __cdecl BattleFx_LimitSatanSlamDrawPsxTexturedFragmentTriangles(BattleFxLimitSatanSlamMeshState *meshState, char *vertexBase, struct BattleFxSatanSlamFragmentPrimitive *fragBlob, int maxAge)
{
    int idx;
    YasuiSatanSlamTriPrim *primPtr;
    int cmdId;
    YasuiSatanSlamTriangleRecord *fragPointer;
    int zShift;
    int level;
    int fragIndex;
    int fade;
    int fragCount;

    fragCount = *(int *)fragBlob & 0xFFFF;
    fragIndex = meshState->fragmentIndex;
    zShift = 14 - meshState->otShift;
    fragPointer = (YasuiSatanSlamTriangleRecord *)((int)fragBlob + 4);
    primPtr = (YasuiSatanSlamTriPrim *)Gfx_GetPsxPacketScratchPtr();
    for (idx = 0; idx < fragCount; idx++, fragIndex++, fragPointer++) {
        if (g_YasuiLimitSatanSlamFragments[fragIndex].timer >= 12) {
            continue;
        }
        meshState->delta = *(SVECTOR *)&g_YasuiLimitSatanSlamFragments[fragIndex];
        meshState->v0 = *(SVECTOR *)(vertexBase + fragPointer->vertexOffset0);
        meshState->v0x -= meshState->deltaX;
        meshState->v0y -= meshState->deltaY;
        meshState->v0z -= meshState->deltaZ;
        meshState->v1 = *(SVECTOR *)(vertexBase + fragPointer->vertexOffset1);
        meshState->v1x -= meshState->deltaX;
        meshState->v1y -= meshState->deltaY;
        meshState->v1z -= meshState->deltaZ;
        meshState->v2 = *(SVECTOR *)(vertexBase + fragPointer->vertexOffset2);
        meshState->v2x -= meshState->deltaX;
        meshState->v2y -= meshState->deltaY;
        meshState->v2z -= meshState->deltaZ;
        meshState->fragmentMatrix.t[0] = meshState->deltaX;
        meshState->fragmentMatrix.t[1] = meshState->deltaY + g_YasuiLimitSatanSlamFragments[fragIndex].offsetY;
        meshState->fragmentMatrix.t[2] = meshState->deltaZ;
        if (g_YasuiLimitSatanSlamFragments[fragIndex].centroidY < maxAge && g_BattleIsPaused == 0) {
            g_YasuiLimitSatanSlamFragments[fragIndex].driftX += g_YasuiLimitSatanSlamFragments[fragIndex].velocityX;
            g_YasuiLimitSatanSlamFragments[fragIndex].driftZ += g_YasuiLimitSatanSlamFragments[fragIndex].velocityZ;
            g_YasuiLimitSatanSlamFragments[fragIndex].offsetY += g_YasuiLimitSatanSlamFragments[fragIndex].velocityY;
            (g_YasuiLimitSatanSlamFragments[fragIndex].timer)++;
        }
        RotMatrixXYZ(&g_YasuiLimitSatanSlamFragments[fragIndex].driftX, &meshState->fragmentMatrix);
        MultiplyMatrix(&meshState->cameraMatrix, &meshState->fragmentMatrix, &meshState->fragmentMatrix);
        SetRotMatrix(&meshState->fragmentMatrix);
        SetTransMatrix(&meshState->fragmentMatrix);
        RefreshGlobalTransformState();
        StoreDeferredDrawArgs(&meshState->v0x, &meshState->v1x, &meshState->v2x);
        ApplyDeferredDrawArgs();
        primPtr->tag = primPtr->tag & 0xFFFFFF | 0x7000000;
        primPtr->primFlags = fragPointer->primFlags | meshState->baseFlags;
        primPtr->color0 = fragPointer->color0;
        if (g_YasuiLimitSatanSlamFragments[fragIndex].timer <= 4) {
            fade = 0;
            cmdId = 0x24;
        } else {
            fade = (g_YasuiLimitSatanSlamFragments[fragIndex].timer - 4) << 9;
            cmdId = 0x26;
        }
        Gfx_PsxStoreClearFlag(&meshState->flags);
        if ((meshState->flags & 0x60000) != 0) {
            g_YasuiLimitSatanSlamFragments[fragIndex].timer = 12;
            continue;
        }
        primPtr->color1 = fragPointer->color1;
        Gfx_PsxStoreFrontFacing(&meshState->translucency);
        if (meshState->translucency != 0) {
            Gfx_ReadTransformOrderingDepth2(&meshState->orderingDepth);
            level = fragPointer->textureIndex & 0xFF;
            meshState->shade = level << 0x10 | level << 8 | level;
            Gfx_ShadePsxVertexColor((CVECTOR *)&meshState->shade, fade, (CVECTOR *)((int)primPtr + 4));
            primPtr->command = cmdId;
            if (g_BattleUiScalingMode != 2) {
                primPtr->u0 >>= 1;
                primPtr->v0 >>= 1;
                primPtr->u1 >>= 1;
                primPtr->v1 >>= 1;
                primPtr->u2 >>= 1;
                primPtr->v2 >>= 1;
            }
            Gfx_DrawPsxPrimitive(primPtr);
        }
    }
    meshState->fragmentIndex = fragIndex;
    meshState->primCursor = (int)primPtr;
    return (int)fragPointer;
}

/* Transforms and renders textured shattering quad fragments. */
// FUNCTION: FF7 0x0045f9a7
int __cdecl BattleFx_LimitSatanSlamDrawPsxTexturedFragmentQuads(BattleFxLimitSatanSlamMeshState *meshState, char *vertexBase, struct BattleFxSatanSlamFragmentPrimitive *fragmentBlock, int maxAge)
{
    int phaseLimit;
    int value;
    BattleFxSatanSlamQuadRecord *record;
    int primCode;
    BattleFxSatanSlamTexturedQuadPrim *primitive;
    int i;
    int blend;
    int fragmentIndex;
    int numFragments;

    numFragments = *(int *)fragmentBlock;
    fragmentIndex = meshState->fragmentIndex;
    phaseLimit = 14 - meshState->otShift;
    record = (BattleFxSatanSlamQuadRecord *)((int)fragmentBlock + 4);
    primitive = (BattleFxSatanSlamTexturedQuadPrim *)Gfx_GetPsxPacketScratchPtr();
    for (i = 0; i < numFragments; i++, fragmentIndex++, record++) {
        if (g_YasuiLimitSatanSlamFragments[fragmentIndex].timer >= 12) {
            continue;
        }
        meshState->delta = *(SVECTOR *)&g_YasuiLimitSatanSlamFragments[fragmentIndex];
        meshState->v0 = *(SVECTOR *)(vertexBase + record->vertexOffset0);
        meshState->v0x -= meshState->deltaX;
        meshState->v0y -= meshState->deltaY;
        meshState->v0z -= meshState->deltaZ;
        meshState->v1 = *(SVECTOR *)(vertexBase + record->vertexOffset1);
        meshState->v1x -= meshState->deltaX;
        meshState->v1y -= meshState->deltaY;
        meshState->v1z -= meshState->deltaZ;
        meshState->v2 = *(SVECTOR *)(vertexBase + record->vertexOffset2);
        meshState->v2x -= meshState->deltaX;
        meshState->v2y -= meshState->deltaY;
        meshState->v2z -= meshState->deltaZ;
        meshState->v3 = *(SVECTOR *)(vertexBase + record->vertexOffset3);
        meshState->v3x -= meshState->deltaX;
        meshState->v3y -= meshState->deltaY;
        meshState->v3z -= meshState->deltaZ;
        meshState->fragmentMatrix.t[0] = meshState->deltaX;
        meshState->fragmentMatrix.t[1] = meshState->deltaY + g_YasuiLimitSatanSlamFragments[fragmentIndex].offsetY;
        meshState->fragmentMatrix.t[2] = meshState->deltaZ;
        if (g_YasuiLimitSatanSlamFragments[fragmentIndex].centroidY < maxAge && g_BattleIsPaused == 0) {
            g_YasuiLimitSatanSlamFragments[fragmentIndex].driftX += g_YasuiLimitSatanSlamFragments[fragmentIndex].velocityX;
            g_YasuiLimitSatanSlamFragments[fragmentIndex].driftZ += g_YasuiLimitSatanSlamFragments[fragmentIndex].velocityZ;
            g_YasuiLimitSatanSlamFragments[fragmentIndex].offsetY += g_YasuiLimitSatanSlamFragments[fragmentIndex].velocityY;
            (g_YasuiLimitSatanSlamFragments[fragmentIndex].timer)++;
        }
        RotMatrixXYZ(&g_YasuiLimitSatanSlamFragments[fragmentIndex].driftX, &meshState->fragmentMatrix);
        MultiplyMatrix(&meshState->cameraMatrix, &meshState->fragmentMatrix, &meshState->fragmentMatrix);
        SetRotMatrix(&meshState->fragmentMatrix);
        SetTransMatrix(&meshState->fragmentMatrix);
        RefreshGlobalTransformState();
        StoreDeferredDrawArgs(&meshState->v0x, &meshState->v1x, &meshState->v2x);
        ApplyDeferredDrawArgs();
        primitive->tag = primitive->tag & 0xFFFFFF | 0x9000000;
        primitive->flags = record->flags | meshState->baseFlags;
        primitive->color0 = record->color0;
        if (g_YasuiLimitSatanSlamFragments[fragmentIndex].timer <= 4) {
            blend = 0;
            primCode = 0x2C;
        } else {
            blend = (g_YasuiLimitSatanSlamFragments[fragmentIndex].timer - 4) << 9;
            primCode = 0x2E;
        }
        Gfx_PsxStoreClearFlag(&meshState->flags);
        if ((meshState->flags & 0x60000) != 0) {
            g_YasuiLimitSatanSlamFragments[fragmentIndex].timer = 12;
            continue;
        }
        primitive->color1 = record->color1;
        primitive->color2 = record->color2;
        Gfx_PsxStoreFrontFacing(&meshState->translucency);
        if (meshState->translucency != 0) {
            SetPendingResourceHandle((GfxPsxShortVertexSlot *)&meshState->v3x);
            ApplyPendingResourceHandle();
            Gfx_ReadTransformOrderingDepth2(&meshState->orderingDepth);
            value = record->level & 0xFF;
            meshState->shade = value << 0x10 | value << 8 | value;
            Gfx_ShadePsxVertexColor((CVECTOR *)&meshState->shade, blend, (CVECTOR *)((int)primitive + 4));
            primitive->code = primCode;
            if (g_BattleUiScalingMode != 2) {
                primitive->u0 >>= 1;
                primitive->v0 >>= 1;
                primitive->u1 >>= 1;
                primitive->v1 >>= 1;
                primitive->u2 >>= 1;
                primitive->v2 >>= 1;
                primitive->u3 >>= 1;
                primitive->v3 >>= 1;
            }
            Gfx_DrawPsxPrimitive(primitive);
        }
    }
    meshState->fragmentIndex = fragmentIndex;
    meshState->primCursor = (int)primitive;
    return (int)record;
}

/* Spawns trailed energy particle tasks from configured emission points. */
// FUNCTION: FF7 0x0045ff5c
void __cdecl BattleFx_LimitSatanSlamSpawnTrailedParticlesTask(void)
{
#pragma pack(push, 1)
    /* Locals by stack slot: see FRAME UNION in lib/codegen.h. */
    union {
        unsigned char storage[44];
        BattleFxLimitSatanSlamTrailSpawn *task;
        struct { unsigned char pad_to_4[0x4]; BattleFxSatanSlamTrailParticle *particleTask; };
        struct { unsigned char pad_to_8[0x8]; int direction[3]; };
        struct { unsigned char pad_to_1C[0x1C]; int particleIdx; };
        struct { unsigned char pad_to_20[0x20]; int spawnIdx; };
        struct { unsigned char pad_to_24[0x24]; short position[3]; };
    } frame;
#pragma pack(pop)

    if (g_BattleIsPaused != 0) {
        return;
    }
    frame.task = (BattleFxLimitSatanSlamTrailSpawn *)BATTLE_CURRENT_TASK_SLOT;
    if (frame.task->spawnKind >= 0 && frame.task->spawnKind < 0xA) {
        frame.particleIdx = g_YasuiLimitSatanSlamParticleRecordCursor;
        for (frame.spawnIdx = 0; frame.spawnIdx < 8; frame.spawnIdx++) {
            if (g_YasuiLimitSatanSlamParticleSpawnTable[frame.spawnIdx].spawnFrame != frame.task->spawnKind) {
                continue;
            }
            g_YasuiLimitSatanSlamParticleSpawnTable[frame.spawnIdx].spawnFrame = 0xFFFFFFFF;
            frame.particleTask = (BattleFxSatanSlamTrailParticle *)BATTLE_NEW_TASK_SLOT(BattleFx_LimitSatanSlamTrailedParticleTask);
            frame.particleTask->scaleZ = 0x1B85;
            frame.particleTask->recordIndex = frame.spawnIdx;
            frame.particleTask->state = 0;
            frame.particleTask->particleIndex = frame.particleIdx;
            g_YasuiLimitSatanSlamParticleRecords[frame.particleIdx].flags |= 0x4000000;
            TransformVectorToInt16(&g_YasuiLimitSatanSlamTransformMatrix, g_YasuiLimitSatanSlamParticleSpawnTable[frame.spawnIdx].position, frame.position);
            g_YasuiLimitSatanSlamParticleRecords[frame.particleIdx].posX = frame.position[0] + g_YasuiLimitSatanSlamTransformMatrix.t[0];
            g_YasuiLimitSatanSlamParticleRecords[frame.particleIdx].posY = frame.position[1] + g_YasuiLimitSatanSlamTransformMatrix.t[1];
            g_YasuiLimitSatanSlamParticleRecords[frame.particleIdx].posZ = frame.position[2] + g_YasuiLimitSatanSlamTransformMatrix.t[2];
            TransformVectorToInt16(&g_YasuiLimitSatanSlamTransformMatrix, g_YasuiLimitSatanSlamParticleSpawnTable[frame.spawnIdx].mirrorPosition, frame.position);
            g_YasuiLimitSatanSlamParticleRecords[frame.particleIdx].trailX = frame.position[0] + g_YasuiLimitSatanSlamTransformMatrix.t[0];
            g_YasuiLimitSatanSlamParticleRecords[frame.particleIdx].trailY = frame.position[1] + g_YasuiLimitSatanSlamTransformMatrix.t[1];
            g_YasuiLimitSatanSlamParticleRecords[frame.particleIdx].trailZ = frame.position[2] + g_YasuiLimitSatanSlamTransformMatrix.t[2];
            NormalizeVectorFixed(g_YasuiLimitSatanSlamParticleSpawnTable[frame.spawnIdx].direction, frame.direction);
            TransformVectorToInt32(&g_YasuiLimitSatanSlamTransformMatrix, frame.direction, &g_YasuiLimitSatanSlamParticleRecords[frame.particleIdx].velocityX);
            g_YasuiLimitSatanSlamParticleRecords[frame.particleIdx].steerThetaLimit = g_YasuiLimitSatanSlamParticleSpawnTable[frame.spawnIdx].steerThetaLimit;
            g_YasuiLimitSatanSlamParticleRecords[frame.particleIdx].distanceLimit = g_YasuiLimitSatanSlamParticleSpawnTable[frame.spawnIdx].distanceLimit;
            g_YasuiLimitSatanSlamParticleRecords[frame.particleIdx].arriveDistance = 1200;
            TransformVectorToInt32(&g_YasuiLimitSatanSlamTransformMatrix, (int *)&g_YasuiLimitSatanSlamInitialParticleVelocity, &g_YasuiLimitSatanSlamParticleRecords[frame.particleIdx].launchDirX);
            g_YasuiLimitSatanSlamTrailPoints[frame.particleIdx][0] = *(Int64Pair *)&g_YasuiLimitSatanSlamParticleRecords[frame.particleIdx].posX;
            BattleFx_LimitSatanSlamPushTrailPoint(&g_YasuiLimitSatanSlamTrailRingBuffers[frame.particleIdx], (int)g_YasuiLimitSatanSlamTrailPoints[frame.particleIdx]);
            frame.particleIdx++;
        }
        g_YasuiLimitSatanSlamParticleRecordCursor = frame.particleIdx;
    }
    if (frame.task->spawnKind >= 0xC) {
        frame.task->spawnKey = 0xFFFF;
    }
    frame.task->spawnKind++;
}

/* Appends a new point to a particle trail ring buffer. */
// FUNCTION: FF7 0x00460258
void __cdecl BattleFx_LimitSatanSlamPushTrailPoint(BattleFxLimitSatanSlamTrailRing *ring, int point)
{
    int tail;
    int head;
    int count;

    head = ring->writeIndex;
    tail = ring->startIndex;
    count = ring->count;
    ring->points[head] = point;
    head++;
    count++;
    if (count >= 8) {
        count = 8;
    }
    if (head >= 8) {
        head = 0;
    }
    if (head == tail) {
        tail++;
        count--;
        if (count < 0) {
            count = 0;
        }
        if (tail >= 8) {
            tail = 0;
        }
    }
    ring->writeIndex = head;
    ring->startIndex = tail;
    ring->count = count;
}

/* Updates physics, trails, and rendering for an individual energy projectile. */
// FUNCTION: FF7 0x00460303
void __cdecl BattleFx_LimitSatanSlamTrailedParticleTask(void)
{
#pragma pack(push, 1)
    /* Locals by stack slot: see FRAME UNION in lib/codegen.h. */
    union {
        unsigned char storage[128];
        PsxMatrix matrix;
        struct {
            unsigned char pad[40];
            int direction[3];
        } direction;
        struct {
            unsigned char pad[72];
            short position[3];
        } position;
        struct {
            unsigned char pad[108];
            int scale[3];
        } scale;
        struct {
            int value;
        } at128;
        struct { unsigned char pad_to_12[0x12]; int posX; };
        struct { unsigned char pad_to_16[0x16]; int posY; };
        struct { unsigned char pad_to_1A[0x1A]; int posZ; };
        struct { unsigned char pad_to_20[0x20]; BattleFxSatanSlamTrailParticle *trailTask; };
        struct { unsigned char pad_to_24[0x24]; BattleFxLimitSatanSlamTrailRing *trailRing; };
        struct {
            unsigned char pad[40];
            int value;
        } at88;
        struct {
            unsigned char pad[44];
            int value;
        } at84;
        struct {
            unsigned char pad[48];
            int value;
        } at80;
        struct { unsigned char pad_to_38[0x38]; int tmpStep; };
        struct { unsigned char pad_to_3C[0x3C]; int billboardScale; };
        struct { unsigned char pad_to_40[0x40]; int ringIndex; };
        struct { unsigned char pad_to_44[0x44]; YasuiLimitSatanSlamParticle *particle; };
        struct {
            unsigned char pad[72];
            short value;
        } at56;
        struct {
            unsigned char pad[74];
            short value;
        } at54;
        struct {
            unsigned char pad[76];
            short value;
        } at52;
        struct { unsigned char pad_to_68[0x68]; BattleFxModelDraw *modelDraw; };
        struct {
            unsigned char pad[108];
            int value;
        } at20;
        struct {
            unsigned char pad[112];
            int value;
        } at16;
        struct {
            unsigned char pad[116];
            int value;
        } at12;
        struct { unsigned char pad_to_7C[0x7C]; char spriteFrameIndex; };
    } frame; /* Stack frame layout: see FRAME UNION in lib/codegen.h. */
#pragma pack(pop)

    g_YasuiLimitSatanSlamSpriteRequest.spriteGroup = (BattleFxSpriteGroup *)Gfx_ModelTableGetLoadedRecord(0, g_YasuiLimitSatanSlamResourceHandle);
    g_YasuiLimitSatanSlamSpriteRequest.resourceHandle = Gfx_ModelTableGetSpriteObject(0, g_YasuiLimitSatanSlamResourceHandle);
    frame.trailTask = (BattleFxSatanSlamTrailParticle *)BATTLE_CURRENT_TASK_SLOT;
    frame.particle = &g_YasuiLimitSatanSlamParticleRecords[frame.trailTask->particleIndex];
    frame.trailRing = &g_YasuiLimitSatanSlamTrailRingBuffers[frame.trailTask->particleIndex];
    if (g_BattleIsPaused == 0) {
        BattleFx_LimitSatanSlamSteerParticleTowardTarget(frame.particle);
        g_YasuiLimitSatanSlamTrailPoints[frame.trailTask->particleIndex][frame.trailRing->writeIndex] = *(Int64Pair *)&frame.particle->posX;
        BattleFx_LimitSatanSlamPushTrailPoint(frame.trailRing, (int)&g_YasuiLimitSatanSlamTrailPoints[frame.trailTask->particleIndex][frame.trailRing->writeIndex]);
    }
    switch (frame.trailTask->state) {
    case BATTLE_TASK_FRAME_FIRST:
        if (frame.particle->flags < 0) {
            TransformVectorToInt16(&g_YasuiLimitSatanSlamTransformMatrix, g_YasuiLimitSatanSlamParticleSpawnTable[frame.trailTask->recordIndex].targetPosition, &frame.position.position[0]);
            frame.position.position[0] += *(short *)&g_YasuiLimitSatanSlamTransformMatrix.t[0];
            frame.position.position[1] += *(short *)&g_YasuiLimitSatanSlamTransformMatrix.t[1];
            frame.position.position[2] += *(short *)&g_YasuiLimitSatanSlamTransformMatrix.t[2];
            frame.direction.direction[0] = frame.position.position[0] - frame.particle->posX;
            frame.direction.direction[1] = 0;
            frame.direction.direction[2] = frame.position.position[2] - frame.particle->posZ;
            NormalizeVectorFixed(&frame.direction.direction[0], &frame.direction.direction[0]);
            frame.tmpStep = 1200;
            frame.particle->trailX = frame.particle->posX + (frame.tmpStep * frame.direction.direction[0] >> 12);
            frame.particle->trailY = frame.particle->posY;
            frame.particle->trailZ = frame.particle->posZ + (frame.tmpStep * frame.direction.direction[2] >> 12);
            frame.particle->steerThetaLimit = g_YasuiLimitSatanSlamParticleSpawnTable[frame.trailTask->recordIndex].retargetThetaLimit;
            frame.particle->flags |= 0x40000000;
            frame.trailTask->state = 1;
        }
        break;
    case BATTLE_TASK_FRAME_UPDATE:
        frame.particle->trailY -= 5;
    }
    frame.matrix = g_YasuiLimitSatanSlamTransformMatrix;
    ConcatMatrixInPlace(&frame.particle->orientation, &frame.matrix);
    frame.posX = frame.particle->posX;
    frame.posY = frame.particle->posY;
    frame.posZ = frame.particle->posZ;
    frame.scale.scale[2] = frame.trailTask->scaleZ;
    frame.scale.scale[1] = frame.scale.scale[2];
    frame.scale.scale[0] = frame.scale.scale[1];
    ScaleMatrix(&frame.matrix, &frame.scale.scale[0]);
    MultiplyMatrix((void *)g_BattleCameraTransform.matrix, &frame.matrix, &frame.matrix);
    SetRotMatrix(&frame.matrix);
    SetTransMatrix(&frame.matrix);
    frame.modelDraw = (BattleFxModelDraw *)Gfx_GetPsxScratchpadPtr(0);
    frame.modelDraw->modelGroup = Gfx_ModelTableGetRenderObject(2, g_YasuiLimitSatanSlamResourceHandle);
    frame.modelDraw->flags = 0x88;
    frame.modelDraw->uvScroll = 0;
    frame.modelDraw->stateFlags = 0;
    frame.modelDraw->texturePageBits = 0;
    if (frame.trailTask->frame >= 43) {
        frame.ringIndex = frame.trailTask->frame - 43;
        frame.modelDraw->fadeLevel = frame.ringIndex * 341;
        frame.spriteFrameIndex = 64 - frame.ringIndex * 5;
    } else {
        frame.modelDraw->fadeLevel = 0;
        frame.spriteFrameIndex = 64;
    }
    SetDrawColorRGB(0, 0, 0);
    g_BattleFxActiveDrawListPtr = BattleFx_SubmitModelDraw(frame.modelDraw, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleFxActiveDrawListPtr);
    g_YasuiLimitSatanSlamSpriteRequest.frameIndex = frame.spriteFrameIndex;
    g_YasuiLimitSatanSlamSpriteRequest.frameByte1 = g_YasuiLimitSatanSlamSpriteRequest.frameIndex;
    g_YasuiLimitSatanSlamSpriteRequest.frameByte0 = g_YasuiLimitSatanSlamSpriteRequest.frameByte1;
    frame.billboardScale = 0x1F40;
    frame.ringIndex = frame.trailRing->startIndex;
    for (frame.tmpStep = 0; frame.tmpStep < frame.trailRing->count; frame.ringIndex++, frame.tmpStep++) {
        if (frame.ringIndex >= 8) {
            frame.ringIndex = 0;
        }
        g_YasuiLimitSatanSlamSpriteRequest.scale = frame.tmpStep << 1;
        BattleFx_InstallBillboardMatrix((void *)frame.trailRing->points[frame.ringIndex], *(short *)&frame.billboardScale, -(frame.billboardScale >> 4));
        g_BattleFxActiveDrawListPtr = BattleFx_SubmitSpriteDraw(&g_YasuiLimitSatanSlamSpriteRequest, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleFxActiveDrawListPtr);
    }
    if (frame.trailTask->frame >= 55) {
        frame.trailTask->ownerSlot = BATTLE_TASK_FREE;
    }
    if (g_BattleIsPaused != 0) {
        return;
    }
    (frame.trailTask->frame)++;
}

/* Computes homing steering vector toward target entity. */
// FUNCTION: FF7 0x00460760
void __cdecl BattleFx_LimitSatanSlamSteerParticleTowardTarget(YasuiLimitSatanSlamParticle *particle)
{
    VECTOR axis;
    int distance;
    VECTOR dirVec;
    PsxMatrix secondMatrix;
    int turnAngle;
    PsxMatrix matrix;
    int theta;

    particle->deltaX = particle->trailX - particle->posX;
    particle->deltaY = particle->trailY - particle->posY;
    particle->deltaZ = particle->trailZ - particle->posZ;
    distance = NormalizeVectorFixed(&particle->deltaX, &particle->deltaX);
    distance = SqrtToInt(distance);
    if (distance <= particle->arriveDistance) {
        if ((particle->flags & 0x40000000) == 0) {
            particle->flags |= 0x80000000;
        }
    } else {
        particle->flags &= 0x3FFFFFFF;
    }
    particle->steerDistanceCopy = distance;
    if ((particle->flags & 0x8000000) != 0 && distance > particle->distanceLimit) {
        distance = particle->distanceLimit;
    }
    distance = particle->distanceLimit;
    particle->steerDistance = distance;
    theta = ComputeAngleBetweenVectors(&particle->velocity, &particle->delta, &dirVec);
    particle->steerThetaCopy = theta;
    if ((particle->flags & 0x4000000) != 0 && particle->steerThetaLimit < theta) {
        theta = particle->steerThetaLimit;
    }
    particle->steerTheta = theta;
    Gte_BuildAxisAngleMatrix(theta, &matrix, &dirVec);
    TransformVectorToInt32(&matrix, &particle->velocityX, &particle->velocityX);
    *(Int64Pair *)&particle->prevX = *(Int64Pair *)&particle->posX;
    particle->posX += (short)(distance * particle->velocityX >> 12);
    particle->posY += (short)(distance * particle->velocityY >> 12);
    particle->posZ += (short)(distance * particle->velocityZ >> 12);
    if ((particle->flags & 0x10000000) != 0) {
        turnAngle = ComputeAngleBetweenVectors(&particle->launchDir, &particle->velocity, &dirVec);
        Gte_BuildAxisAngleMatrix(turnAngle, &particle->orientation, &dirVec);
    } else {
        dirVec.vx = particle->velocityX;
        dirVec.vy = 0;
        dirVec.vz = particle->velocityZ;
        NormalizeVectorFixed(&dirVec, &dirVec);
        turnAngle = ComputeAngleBetweenVectors(&particle->launchDir, &dirVec, &axis);
        Gte_BuildAxisAngleMatrix(turnAngle, &matrix, &axis);
        turnAngle = ComputeAngleBetweenVectors(&dirVec, &particle->velocity, &axis);
        Gte_BuildAxisAngleMatrix(turnAngle, &secondMatrix, &axis);
        ConcatMatrixPreservingTranslation(&secondMatrix, &matrix, &particle->orientation);
    }
}

/* Submits model draws for mirrored burst effect objects. */
// FUNCTION: FF7 0x00460a1d
void __cdecl BattleFx_LimitSatanSlamMirroredBurstModelsTask(void)
{
#pragma pack(push, 1)
    /* Locals by stack slot: see FRAME UNION in lib/codegen.h. */
    union {
        unsigned char storage[116];
        PsxMatrix matrix;
        struct { unsigned char pad_to_1E[0x1E]; int matrixPad; };
        struct { unsigned char pad_to_20[0x20]; int offset; };
        struct { unsigned char pad_to_24[0x24]; BattleFxMirroredBurstRecord *burst; };
        struct { unsigned char pad_to_28[0x28]; int pointA[4]; };
        struct { unsigned char pad_to_38[0x38]; int direction[3]; };
        struct { unsigned char pad_to_48[0x48]; short angles[3]; };
        struct { unsigned char pad_to_50[0x50]; int pointB[4]; };
        struct { unsigned char pad_to_60[0x60]; BattleFxLimitSatanSlamBurstState *state; };
        struct { unsigned char pad_to_64[0x64]; int scale[3]; };
    } frame;
#pragma pack(pop)

    frame.burst = (BattleFxMirroredBurstRecord *)BATTLE_CURRENT_TASK_SLOT;
    frame.angles[0] = 0;
    frame.angles[1] = 0;
    frame.angles[2] = 0;
    RotMatrixXYZ(frame.angles, &frame.matrix);
    frame.pointA[0] = 0xFFFFFC9A;
    frame.pointA[1] = 0xFFFFFAA6;
    frame.pointA[2] = 0xFFFFFC36;
    frame.pointB[0] = 0x366;
    frame.pointB[1] = 0xFFFFFAA6;
    frame.pointB[2] = 0xFFFFFC36;
    frame.scale[2] = frame.burst->position;
    frame.scale[1] = frame.scale[2];
    frame.scale[0] = frame.scale[1];
    ScaleMatrix(&frame.matrix, frame.scale);
    TransformVectorToInt32(&g_YasuiLimitSatanSlamTransformMatrix, frame.pointA, frame.pointA);
    TransformVectorToInt32(&g_YasuiLimitSatanSlamTransformMatrix, frame.pointB, frame.pointB);
    frame.pointA[0] += g_YasuiLimitSatanSlamTransformMatrix.t[0];
    frame.pointA[1] += g_YasuiLimitSatanSlamTransformMatrix.t[1];
    frame.pointA[2] += g_YasuiLimitSatanSlamTransformMatrix.t[2];
    frame.pointB[0] += g_YasuiLimitSatanSlamTransformMatrix.t[0];
    frame.pointB[1] += g_YasuiLimitSatanSlamTransformMatrix.t[1];
    frame.pointB[2] += g_YasuiLimitSatanSlamTransformMatrix.t[2];
    TransformVectorToInt32((PsxMatrix *)g_BattleCameraTransform.matrix, frame.pointA, frame.pointA);
    TransformVectorToInt32((PsxMatrix *)g_BattleCameraTransform.matrix, frame.pointB, frame.pointB);
    frame.pointA[0] += g_BattleCameraTransform.translation[0];
    frame.pointA[1] += g_BattleCameraTransform.translation[1];
    frame.pointA[2] += g_BattleCameraTransform.translation[2];
    frame.pointB[0] += g_BattleCameraTransform.translation[0];
    frame.pointB[1] += g_BattleCameraTransform.translation[1];
    frame.pointB[2] += g_BattleCameraTransform.translation[2];
    frame.offset = -(frame.burst->position >> 3);
    NormalizeVectorFixed(frame.pointA, frame.direction);
    frame.pointA[0] += frame.offset * frame.direction[0] >> 12;
    frame.pointA[1] += frame.offset * frame.direction[1] >> 12;
    frame.pointA[2] += frame.offset * frame.direction[2] >> 12;
    NormalizeVectorFixed(frame.pointB, frame.direction);
    frame.pointB[0] += frame.offset * frame.direction[0] >> 12;
    frame.pointB[1] += frame.offset * frame.direction[1] >> 12;
    frame.pointB[2] += frame.offset * frame.direction[2] >> 12;
    SetRotMatrix(&frame.matrix);
    frame.state = (BattleFxLimitSatanSlamBurstState *)Gfx_GetPsxScratchpadPtr(0);
    frame.state->tableField = Gfx_ModelTableGetRenderObject(1, g_YasuiLimitSatanSlamResourceHandle);
    frame.state->drawFlags = 0x88;
    frame.state->uvScroll = 0;
    frame.state->fadeLevel = 0;
    frame.state->stateFlags = 0;
    frame.state->texturePageBits = 0;
    SetDrawColorRGB(0, 0, 0);
    frame.matrix.t[0] = frame.pointA[0];
    frame.matrix.t[1] = frame.pointA[1];
    frame.matrix.t[2] = frame.pointA[2];
    frame.matrixPad = frame.pointA[3];
    SetTransMatrix(&frame.matrix);
    g_BattleFxActiveDrawListPtr = BattleFx_SubmitModelDraw((BattleFxModelDraw *)frame.state, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleFxActiveDrawListPtr);
    frame.matrix.t[0] = frame.pointB[0];
    frame.matrix.t[1] = frame.pointB[1];
    frame.matrix.t[2] = frame.pointB[2];
    frame.matrixPad = frame.pointB[3];
    SetTransMatrix(&frame.matrix);
    g_BattleFxActiveDrawListPtr = BattleFx_SubmitModelDraw((BattleFxModelDraw *)frame.state, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleFxActiveDrawListPtr);
    if (frame.burst->step >= 12) {
        frame.burst->ownerSlot = BATTLE_TASK_FREE;
    }
    if (g_BattleIsPaused != 0) {
        return;
    }
    if (frame.burst->step < 4) {
        frame.burst->position += frame.burst->velocity;
    } else {
        frame.burst->position >>= 1;
    }
    frame.burst->step++;
}

/* Copies pose vertex positions from working mesh buffer. */
// FUNCTION: FF7 0x00460d8a
void __cdecl BattleFx_LimitSatanSlamCopyMeshPoseVertices(void *src)
{
    int i;
    Int64Pair *destination;

    destination = (Int64Pair *)&g_YasuiLimitSatanSlamWorkingMeshBlob.battleLimitSatanPoseVertexBuffer;
    for (i = 0; i < 309; i++) {
        destination[i] = ((Int64Pair *)src)[i];
    }
}

/* Adjusts actor heights to conform to deformed stage mesh surface. */
// FUNCTION: FF7 0x00460dd4
void __cdecl BattleFx_LimitSatanSlamSetActorHeightsFromMesh(BattleFxLimitSatanSlamMeshState *meshState, int heightScale)
{
    int maxHeight;
    BattleFxSatanSlamActorSurface *surfaceRec;
    int workXMax;
    int actorIdx;
    int heightDelta;
    int minX;
    int stackWords; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    int minZ;

    meshState->meshBlob = (int)&g_YasuiLimitSatanSlamWorkingMeshBlob;
    meshState->drawMode = g_YasuiLimitSatanSlamMirrorFlag;
    if (g_YasuiLimitSatanSlamMirrorFlag != 0) {
        minX = g_YasuiLimitSatanSlamTransformMatrix.t[0] - 2184;
        workXMax = g_YasuiLimitSatanSlamTransformMatrix.t[0] + 2184;
        minZ = g_YasuiLimitSatanSlamTransformMatrix.t[2] - 3416;
        maxHeight = g_YasuiLimitSatanSlamTransformMatrix.t[2] + 3696;
    } else {
        minX = g_YasuiLimitSatanSlamTransformMatrix.t[0] - 2184;
        workXMax = g_YasuiLimitSatanSlamTransformMatrix.t[0] + 2184;
        minZ = g_YasuiLimitSatanSlamTransformMatrix.t[2] - 3696;
        maxHeight = g_YasuiLimitSatanSlamTransformMatrix.t[2] + 3416;
    }
    for (actorIdx = 0; actorIdx < 10; actorIdx++) {
        surfaceRec = (BattleFxSatanSlamActorSurface *)&g_BattleActorRecords[actorIdx].posX;
        if (surfaceRec->posX >= minX && surfaceRec->posX <= workXMax && surfaceRec->posZ >= minZ && surfaceRec->posZ <= maxHeight) {
            BattleFx_LimitSatanSlamFindMeshSurfaceNearPoint(meshState, surfaceRec);
            if (meshState->hitCount != 0) {
                meshState->height = g_YasuiLimitSatanSlamSavedActorPositions[actorIdx].posY;
                heightDelta = (short)Gte_PlaneHeightDelta((Vec3sPacked *)&meshState->surfaceIndex, (Vec3sPacked *)&meshState->hitX, (BattlePlaneNormal *)&meshState->normalX);
                heightDelta = heightDelta * heightScale >> 12;
                g_BattleActorRecords[actorIdx].posY = g_YasuiLimitSatanSlamSavedActorPositions[actorIdx].posY - heightDelta;
                if (heightDelta != 0) {
                    g_BattleActorRecords[actorIdx].drawFlags |= 0x10;
                } else if ((g_YasuiLimitSatanSlamSavedActorFlags[actorIdx] & 0x10) == 0) {
                    g_BattleActorRecords[actorIdx].drawFlags &= 0xEF;
                }
            }
        }
    }
}

/* Queries mesh cell grid to find triangle/quad surface height below a point. */
// FUNCTION: FF7 0x00460fc6
void __cdecl BattleFx_LimitSatanSlamFindMeshSurfaceNearPoint(BattleFxLimitSatanSlamMeshState *meshState, BattleFxSatanSlamActorSurface *surface)
{
    BattleFxSatanSlamMeshGridNode *node;
    int stepEndColUnit;
    int heightSum;
    int isHit;
    int ix;
    int row;
    int gridY;
    int colLo;
    int rowLo;
    int colTemp;
    int rowTemp;
    int curMinCol;
    int rowMin;
    int bestHeight;
    int colIndex8;
    BattleFxShardTriSlot *vertexRec;
    int rowLast;
    char *vertBase;
    int lowCol;
    int clampedHighCol;
    int rowHiTemp;
    int rowHi;

    vertBase = (char *)meshState->meshBlob + 4;
    colIndex8 = surface->posX - g_YasuiLimitSatanSlamTransformMatrix.t[0];
    bestHeight = 1;
    gridY = surface->posZ - g_YasuiLimitSatanSlamTransformMatrix.t[2];
    if (meshState->drawMode != 0) {
        colIndex8 *= -1;
        gridY *= -1;
    }
    meshState->surfaceIndex = colIndex8;
    meshState->height = surface->height;
    meshState->gridY = gridY;
    colIndex8 += 2184;
    gridY += 3696;
    colIndex8 = colIndex8 / 512;
    gridY = gridY / 512;
    curMinCol = colIndex8 - 1;
    stepEndColUnit = colIndex8 + 2;
    rowMin = gridY - 1;
    rowLast = gridY + 2;
    if (curMinCol < 0) {
        lowCol = 0;
    } else {
        if (curMinCol > 8) {
            colLo = 8;
        } else {
            colLo = curMinCol;
        }
        lowCol = colLo;
    }
    curMinCol = lowCol;
    if (stepEndColUnit < 0) {
        clampedHighCol = 0;
    } else {
        if (stepEndColUnit > 8) {
            colTemp = 8;
        } else {
            colTemp = stepEndColUnit;
        }
        clampedHighCol = colTemp;
    }
    stepEndColUnit = clampedHighCol;
    if (rowMin < 0) {
        rowLo = 0;
    } else {
        if (rowMin > 13) {
            rowTemp = 13;
        } else {
            rowTemp = rowMin;
        }
        rowLo = rowTemp;
    }
    rowMin = rowLo;
    if (rowLast < 0) {
        rowHi = 0;
    } else {
        if (rowLast > 13) {
            rowHiTemp = 0xD;
        } else {
            rowHiTemp = rowLast;
        }
        rowHi = rowHiTemp;
    }
    rowLast = rowHi;
    meshState->candidateCount = 0;
    meshState->hitCount = 0;
    for (row = rowMin; row < rowLast; row++) {
        for (ix = curMinCol; ix < stepEndColUnit; ix++) {
            if (g_YasuiLimitSatanSlamMeshGridCells[row][ix] == 1) {
                continue;
            }
            meshState->candidateCount++;
            node = (BattleFxSatanSlamMeshGridNode *)(g_YasuiLimitSatanSlamMeshGridCells[row][ix]);
            for (;;) {
                vertexRec = (BattleFxShardTriSlot *)(node->vertexRecord);
                meshState->v0 = *(SVECTOR *)(vertBase + vertexRec->vertex0Offset);
                meshState->v1 = *(SVECTOR *)(vertBase + vertexRec->vertex1Offset);
                meshState->v2 = *(SVECTOR *)(vertBase + vertexRec->vertex2Offset);
                meshState->v3 = *(SVECTOR *)(vertBase + vertexRec->vertex3Offset);
                isHit = BattleFx_LimitSatanSlamPointInTriangleXZ(&meshState->surface, &meshState->v0, &meshState->v1, &meshState->v2);
                heightSum = meshState->v0y + meshState->v1y + meshState->v2y;
                if (node->isQuad != 0) {
                    if (isHit == 0) {
                        isHit = BattleFx_LimitSatanSlamPointInTriangleXZ(&meshState->surface, &meshState->v1, &meshState->v3, &meshState->v2);
                    }
                    heightSum += meshState->v3y;
                    heightSum = heightSum / 4;
                } else {
                    heightSum = heightSum / 3;
                }
                if (isHit == 1 && heightSum < bestHeight) {
                    meshState->edge1X = meshState->v1x - meshState->v2x;
                    meshState->edge1Y = meshState->v1y - meshState->v2y;
                    meshState->edge1Z = meshState->v1z - meshState->v2z;
                    meshState->edge2X = meshState->v0x - meshState->v1x;
                    meshState->edge2Y = meshState->v0y - meshState->v1y;
                    meshState->edge2Z = meshState->v0z - meshState->v1z;
                    CrossProductFixed12(&meshState->edge1, &meshState->edge2, &meshState->normal);
                    if (meshState->normalY <= 0) {
                        NormalizeVectorFixed(&meshState->normalX, &meshState->normalX);
                        bestHeight = heightSum;
                        meshState->hit = meshState->v0;
                        meshState->hitCount++;
                    }
                }
                if (node->child == 1) {
                    break;
                }
                node = (BattleFxSatanSlamMeshGridNode *)(node->child);
            }
        }
    }
}

/* Tests whether a 2D point lies inside a triangle on the XZ plane. */
// FUNCTION: FF7 0x0046147e
int __cdecl BattleFx_LimitSatanSlamPointInTriangleXZ(SVECTOR *pointA, SVECTOR *pointB, SVECTOR *pointC, SVECTOR *pointD)
{
    int cross2;
    int localEdgeA;
    int cross3;

    localEdgeA = (pointA->vx - pointB->vx) * -(pointC->vz - pointB->vz) + (pointA->vz - pointB->vz) * (pointC->vx - pointB->vx);
    cross2 = (pointA->vx - pointC->vx) * -(pointD->vz - pointC->vz) + (pointA->vz - pointC->vz) * (pointD->vx - pointC->vx);
    cross3 = (pointA->vx - pointD->vx) * -(pointB->vz - pointD->vz) + (pointA->vz - pointD->vz) * (pointB->vx - pointD->vx);
    if (localEdgeA == 0) {
        localEdgeA = 0xFFFFFFFF;
    }
    if (cross2 == 0) {
        cross2 = 0xFFFFFFFF;
    }
    if (cross3 == 0) {
        cross3 = 0xFFFFFFFF;
    }
    localEdgeA = localEdgeA & cross2 & cross3;
    return localEdgeA < 0;
}

/* Retires effect task when target actor mask is cleared. */
// FUNCTION: FF7 0x004615a1
void __cdecl BattleFx_LimitSatanSlamMaskedRetireTask(void)
{
    BattleFxSatanSlamRetireTask *task;

    task = (BattleFxSatanSlamRetireTask *)BATTLE_CURRENT_TASK_SLOT;
    if ((g_YasuiLimitSatanSlamStateFlags & task->stateMask) != 0) {
        task->ownerSlot = BATTLE_TASK_FREE;
    }
}

/* Watchdog task ensuring cleanup of Satan limit resources upon completion. */
// FUNCTION: FF7 0x004615d5
void __cdecl BattleFx_SatanSlamRootWatchdogTask(void)
{
    if (g_YasuiLimitSatanSlamStateFlags < 0) {
        *(int *)((char *)*(int *)&g_BattleFxDrawListBufferTaskSlotPtr) = 0xFFFFFFFF;
    }
}

/* Alternate entry point triggering Satan limit sequence. */
// FUNCTION: FF7 0x004615ee
void __cdecl BattleFx_LimitBeginSatanSlamAlt(int targetMask, int actorIdx)
{
    struct BattleTaskSlot *effect;

    effect = BATTLE_NEW_TASK_SLOT(BattleFx_LimitSatanSlamMaskedRetireTask);
    ((BattleFxSatanSlamRetireTask *)effect)->stateMask = 0x80;
    g_YasuiLimitSatanSlamStateFlags &= 0xBFFFFFFF;
    if (targetMask == 1 << actorIdx) {
        g_YasuiLimitSatanSlamStateFlags |= 0x20000000;
    }
    g_YasuiLimitSatanSlamTargetMask = targetMask;
    g_YasuiLimitSatanSlamSourceActor = actorIdx;
}
} /* extern "C" */
