// src/ff7/src/battle/battle_fx_summon_titan.cpp
// Original: unknown (no retail __FILE__ path names this TU)
// Contents: Battle effect for the Titan summon: the earth lift and shatter sequence, with its
//   camera script, camera shake, fragmenting and tumbling earth meshes, and debris and dust
//   sprites.

/* C++ TU (retail .cpp); extern "C" keeps C symbol linkage. */
#include "lib/enums/sound.h"
#include "ff7/battle_tasks.h"
#include "ff7/types/battle.h"
#include "ff7/types/battle_summon.h"
#include "lib/types/graphics.h"
#include "ff7/enums/battle.h"
#include "ff7/api/battle.h"
#include "lib/api/graphics.h"
#include "ff7/api/menu.h"
#include <stdlib.h>
#include "ff7/camera_script.h"
#include <string.h>
#include "lib/api/sound.h"
#include "lib/codegen.h"
extern "C" {

struct BattleOrthoMatrix;
struct GfxRotationAngles2;
struct BattleFxSummonTitanMeshInstance;
struct GfxPsxShortVertexSlot;
struct GfxPsxSpriteQuadState;
struct BattleFxModelDraw;
struct BattleFxTitanMeshInstance;

#pragma intrinsic(abs)

// clang-format off
// GLOBAL: FF7 0x008c4b20
unsigned char g_BattleFxSummonTitanSfxGroups[64] EXE_DATA;
// GLOBAL: FF7 0x008c4b60
// PORT(arm): retail literal 0x008C4B20 was the address of g_BattleFxSummonTitanSfxGroups; use the port symbol.
int g_BattleSummonTitanSoundGroups = (int)&g_BattleFxSummonTitanSfxGroups;
int g_BattleSummonTitanSoundGroupsHeadPtr[1] = {
    (int)((char *)&g_BattleFxSummonTitanSfxGroups + 0x10)
};
int g_BattleSummonTitanSoundGroupsDataTail[4] = {
    (int)((char *)&g_BattleFxSummonTitanSfxGroups + 0x20), (int)((char *)&g_BattleFxSummonTitanSfxGroups + 0x30), 0x0, 0x0
};
/* PSX mesh of the earth plate: the size of its vertex block, the vertices, then the primitive
   lists the mesh draws read. The even-numbered copy restores the odd one each cast. */
typedef struct {
    int vertexBytes;
    SVECTOR vertices[101];
    unsigned char prims[2752];
} BattleSummonTitanPlateMesh;
// GLOBAL: FF7 0x008c4b78
BattleSummonTitanPlateMesh g_BattleSummonTitanMeshSource1 EXE_DATA;
// GLOBAL: FF7 0x008c5968
BattleSummonTitanPlateMesh g_BattleSummonTitanMeshSource2 EXE_DATA;
// GLOBAL: FF7 0x008c6758
short g_BattleSummonTitanTargetVertexTable[404] EXE_DATA;
/* PSX mesh of the lifted rock: the size of its vertex block, the vertices, then the primitive
   lists the mesh draws read. The even-numbered copy restores the odd one each cast. */
typedef struct {
    int vertexBytes;
    SVECTOR vertices[108];
    unsigned char prims[3312];
} BattleSummonTitanRockMesh;
// GLOBAL: FF7 0x008c6a80
BattleSummonTitanRockMesh g_BattleSummonTitanMeshSource3 EXE_DATA;
// GLOBAL: FF7 0x008c7ad8
BattleSummonTitanRockMesh g_BattleSummonTitanMeshSource4 EXE_DATA;
/* PSX mesh of the debris: the size of its vertex block, the vertices, then the primitive
   lists the mesh draws read. The even-numbered copy restores the odd one each cast. */
typedef struct {
    int vertexBytes;
    SVECTOR vertices[32];
    unsigned char prims[636];
} BattleSummonTitanDebrisMeshData;
// GLOBAL: FF7 0x008c8b30
BattleSummonTitanDebrisMeshData g_BattleSummonTitanMeshSource5 EXE_DATA;
// GLOBAL: FF7 0x008c8eb0
BattleSummonTitanDebrisMeshData g_BattleSummonTitanMeshSource6 EXE_DATA;
// GLOBAL: FF7 0x008c9230
unsigned char g_BattleSummonTitanVertexNormalList[160] EXE_DATA;
// GLOBAL: FF7 0x008c92d0
unsigned int g_BattleSummonTitanResourceDefs[15] EXE_DATA = {0, (unsigned int)"GROUND_3.RSD", 0x00000000, 0x00000000, 0x00000000, 0, 0x00000000, (unsigned int)"KEMU_1.SPT", 0x00000000, 0x00000000, 0, (unsigned int)"TITAN.TIM", (unsigned int)"SMOKE_1.SPT", 0x00000000, 0x00000000};
// GLOBAL: FF7 0x008c9310
unsigned char g_BattleSummonTitanScaleVector[16] EXE_DATA;
// GLOBAL: FF7 0x008c9320
unsigned char g_BattleSummonTitanCameraScript1 = 0x41;
unsigned char g_rawData_008c9324[4] = {0x18, 0xfc, 0xf0, 0xd8};
// GLOBAL: FF7 0x008c9328
unsigned char g_rawData_008c9328[264] EXE_DATA;
// GLOBAL: FF7 0x008c9430
unsigned char g_BattleSummonTitanCameraScript2 = 0x41;
unsigned char g_rawData_008c9434[4] = {0x18, 0xfc, 0xf0, 0xd8};
// GLOBAL: FF7 0x008c9438
unsigned char g_rawData_008c9438[288] EXE_DATA;
// GLOBAL: FF7 0x008c9558
int g_BattleSummonTitanCameraTrackTerm1 = (-1);
// GLOBAL: FF7 0x008c955c
int g_BattleSummonTitanCameraTrackTerm2 = (-1);
// GLOBAL: FF7 0x008c9560
int g_BattleSummonTitanCameraTrackTerm3 = (-1);
// GLOBAL: FF7 0x008c9564
int g_BattleSummonTitanCameraTrackTerm4 = (-1);
// GLOBAL: FF7 0x008c9568
PsxMatrix g_BattleSummonTitanCameraTrack1 EXE_DATA;
// GLOBAL: FF7 0x008c9588
PsxMatrix g_BattleSummonTitanCameraTrack2 EXE_DATA;
/* The billboard dust sprite request, followed by the earth plate's mesh instance. */
typedef struct {
    BattleSummonTitanModelRequest sprite;
    BattleFxTitanMeshInstance mesh;
} BattleSummonTitanPlateDraw;
// GLOBAL: FF7 0x008c95a8
BattleSummonTitanPlateDraw g_BattleSummonTitanModelReq1 EXE_DATA = {{0, 0, 0, 0}, {(int)&g_BattleSummonTitanMeshSource1, 0, {0, 0}, 0, 0}};
/* The earth plate's model draw and its transform, followed by the first two words of the debris
   sprite request that g_BattleSummonTitanModelColor1 completes. */
typedef struct {
    int modelGroup;
    int flags;
    short uvScroll;
    short fadeLevel;
    short stateFlags;
    short texturePageBits;
    PsxMatrix transform;
    int spriteAnimTable;
    int spriteScene;
} BattleSummonTitanPlateModel;
// GLOBAL: FF7 0x008c95c8
BattleSummonTitanPlateModel g_BattleSummonTitanModelReq2 EXE_DATA;

/* The rest of the debris sprite request: its colour and frame. */
typedef struct {
    int color;
    short spriteIndex;
    short pad_06;
} BattleSummonTitanSpriteTail;
// GLOBAL: FF7 0x008c9600
BattleSummonTitanSpriteTail g_BattleSummonTitanModelColor1 EXE_DATA;

// GLOBAL: FF7 0x008c9608
short g_BattleSummonTitanOffsetZ = -512;
// GLOBAL: FF7 0x008c9610
struct SVECTOR g_BattleSummonTitanRotAngles1 EXE_DATA;
// GLOBAL: FF7 0x008c9618
unsigned char g_BattleSummonTitanRotStep1[16] EXE_DATA;
/* The debris mesh instance; its page bits are the word after it. */
typedef struct {
    int meshData;
    int flags;
    unsigned char pad_08[0x2];
    short progress;
} BattleSummonTitanDebrisMesh;
// GLOBAL: FF7 0x008c9628
BattleSummonTitanDebrisMesh g_BattleSummonTitanSpriteReq1 EXE_DATA = {(int)&g_BattleSummonTitanVertexNormalList, 0, {0, 0}, 0};

unsigned char g_rawData_008c9634[4] = {0x20, 0x00, 0x00, 0x00};
// GLOBAL: FF7 0x008c9638
int g_BattleSummonTitanScaleRate1 = 4096;
/* The end of a scale matrix that starts at the int before it: m[1][1] to m[2][2] and the
   translation, which the point-sprite and fragment tasks set. */
#pragma pack(push, 2)
typedef struct {
    short m[5];
    int t[3];
    short pad_16;
} BattleSummonTitanMatrixTail;
#pragma pack(pop)
// GLOBAL: FF7 0x008c9640
BattleSummonTitanMatrixTail g_BattleSummonTitanTransformMatrix1 EXE_DATA;

/* A mesh instance of the lifted rock or the debris. */
typedef struct {
    BattleFxTitanMeshInstance mesh;
} BattleSummonTitanMeshDraw;
// GLOBAL: FF7 0x008c9658
BattleSummonTitanMeshDraw g_BattleSummonTitanModelReq3 EXE_DATA = {{(int)&g_BattleSummonTitanMeshSource3, 0, {0, 0}, 0, 0}};
// GLOBAL: FF7 0x008c9668
BattleSummonTitanMeshDraw g_BattleSummonTitanModelReq4 EXE_DATA = {{(int)&g_BattleSummonTitanMeshSource5, 0, {0, 0}, 0, 0}};

// GLOBAL: FF7 0x008c9678
int g_BattleSummonTitanScaleRate2 = 4096;
// GLOBAL: FF7 0x008c9680
BattleSummonTitanMatrixTail g_BattleSummonTitanTransformMatrix2 EXE_DATA;

// GLOBAL: FF7 0x008c9698
struct BattleFxTitanOffscreenRequest g_BattleSummonTitanJitterParams EXE_DATA;
// GLOBAL: FF7 0x008c96a0
struct Vec3sPacked g_BattleSummonTitanCameraShakeLimits EXE_DATA;
// GLOBAL: FF7 0x008c96a8
struct Vec3sPacked g_BattleSummonTitanCameraShakeParams EXE_DATA;
// GLOBAL: FF7 0x008c96b0
unsigned char g_rawData_008c96b0[20] EXE_DATA;
unsigned char g_rawData_008c96c4[4] = {0x01, 0x00, 0x00, 0x00};
// GLOBAL: FF7 0x00bccce0
struct BattleSummonTitanFragment g_BattleSummonTitanFragments[171] = {0};
unsigned char g_bssPad_00bce4ec[4] = {0};
// The stage tilt angles (X, Y, Z). A camera-script operand -k reads the short at index 3 + k,
// which lies past these angles in the storage that follows them.
// GLOBAL: FF7 0x00bce4f0
short g_BattleSummonTitanTiltAngles[4] = {0};

unsigned char g_bssPad_00bce4f8[20] = {0};
// GLOBAL: FF7 0x00bce50c
int g_BattleSummonTitanTiltActorMask = 0;
// GLOBAL: FF7 0x00bce510
PsxMatrix g_BattleSummonTitanBasisMatrix = {0};
// GLOBAL: FF7 0x00bce530
CameraScriptTrack g_BattleSummonTitanCameraFocus = {0};
// GLOBAL: FF7 0x00bce55c
int g_BattleSummonTitanTargetMask = 0;
// GLOBAL: FF7 0x00bce560
struct BattleFxThrowTrailPoint g_BattleSummonTitanActorPositions[10] = {0};
// GLOBAL: FF7 0x00bce5b0
CameraScriptTrack * g_pBattleSummonTitanCameraTrack = 0;
// GLOBAL: FF7 0x00bce5b4
CameraScriptTrack * g_pBattleSummonTitanCameraOther = 0;
// GLOBAL: FF7 0x00bce5b8
struct BattleTitanFragmentVertex g_BattleSummonTitanRotatingFragmentVertexBuffer[204] = {0};
// GLOBAL: FF7 0x00bd0268
SVECTOR g_BattleSummonTitanInterpSourceRecords[101] = {0};
// GLOBAL: FF7 0x00bd0590
CameraScriptTrack g_BattleSummonTitanCameraEye = {0};
// GLOBAL: FF7 0x00bd05bc
struct GfxTableCursor *g_pBattleSummonTitanModelTable = 0;
// GLOBAL: FF7 0x00bd05c0
struct GfxRotationAngles2 g_BattleSummonTitanStageRotation = {0};
// GLOBAL: FF7 0x00bd05c8
struct BattleFxTitanCameraShake *g_pBattleSummonTitanCameraShake = 0;
unsigned char g_bssPad_00bd05cc[4] = {0};
// clang-format on

#pragma intrinsic(memset)
#pragma intrinsic(memcpy)


/*
 * Loads resources and registers sound groups for Titan summon.
 */
// FUNCTION: FF7 0x0059b090
void __cdecl BattleFx_SummonLoadResTitan(void)
{
    GfxModelTableBank *parent;
    GfxResourceRequest requestStorage;
    int kind;
    char pathBuffer[200];
    GfxResourceRequest *pRequest;
    int resourceTable;

    if (g_pBattle3dScene != 0 && g_pBattleSummonTitanModelTable == 0) {
        kind = 3;
        resourceTable = (int)&g_BattleSummonTitanResourceDefs;
        parent = (GfxModelTableBank *)(g_pBattle3dScene->modelTableBank);
        pRequest = &requestStorage;
        Gfx_InitResourceRequest(pRequest);
        pRequest->groupTag = 0;
        // STRING: FF7 0x008c96fc
        pRequest->resourcePath = BattleFx_BuildResourcePath("SUMMON/TAITAN", pathBuffer);
        Gfx_LoadModelTableIfAbsent(kind, resourceTable, pRequest, &g_pBattleSummonTitanModelTable, parent);
        SfxRegisterSoundGroups((struct SoundGroup **)&g_BattleSummonTitanSoundGroups);
    }
}

/*
 * Blends vertex position triples using fixed-point weights for Titan.
 */
// FUNCTION: FF7 0x0059b131
void __cdecl BattleFx_SummonTitanBlendVertexPositions(short *posA, short *posB, int weightA, int weightB, short *outPos)
{
    struct {
        int b2;
        int a2;
        int b1;
        int a1;
        int b0;
        int a0;
        float scale2;
        float scale1;
    } frame; /* Stack frame layout: see FRAME UNION in lib/codegen.h. */

    frame.scale1 = (float)weightA / 4096.0f;
    frame.scale2 = (float)weightB / 4096.0f;
    frame.a0 = posA[0];
    outPos[0] = (short)((float)frame.a0 * frame.scale1 + (float)(frame.b0 = posB[0]) * frame.scale2);
    frame.a1 = posA[1];
    outPos[1] = (short)((float)frame.a1 * frame.scale1 + (float)(frame.b1 = posB[1]) * frame.scale2);
    frame.a2 = posA[2];
    outPos[2] = (short)((float)frame.a2 * frame.scale1 + (float)(frame.b2 = posB[2]) * frame.scale2);
}

/*
 * Starts the Titan summon: restores the three meshes from their pristine copies, levels the stage,
 * loads the resources and begins the sequence.
 */
// FUNCTION: FF7 0x0059b1da
int __cdecl BattleFx_SummonEnterTitan(int targetMask, int actorIdx)
{
    memcpy(&g_BattleSummonTitanMeshSource1, &g_BattleSummonTitanMeshSource2, 3564);
    memcpy(&g_BattleSummonTitanMeshSource3, &g_BattleSummonTitanMeshSource4, 4180);
    memcpy(&g_BattleSummonTitanMeshSource5, &g_BattleSummonTitanMeshSource6, 896);
    g_BattleSummonTitanTiltAngles[2] = 0;
    g_BattleSummonTitanTiltAngles[1] = g_BattleSummonTitanTiltAngles[2];
    g_BattleSummonTitanTiltAngles[0] = g_BattleSummonTitanTiltAngles[1];
    g_BattleSummonTitanStageRotation.angleZ = 0;
    g_BattleSummonTitanStageRotation.angleY = g_BattleSummonTitanStageRotation.angleZ;
    g_BattleSummonTitanStageRotation.angleX = g_BattleSummonTitanStageRotation.angleY;
    BattleFx_SummonLoadResTitan();
    BattleFx_SummonBeginTitan(targetMask, actorIdx);
    return 0;
}

/*
 * Initializes Titan summon sequence and schedules timeline task.
 */
// FUNCTION: FF7 0x0059b273
void __cdecl BattleFx_SummonBeginTitan(int targetMask, int actorIdx)
{
    int slot;
    int stackWords[13]; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    int stackGap[3]; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    SVECTOR centroidBuf;
    int otherSlot;

    g_BattleSummonTitanBasisMatrix.t[1] = 0;
    g_BattleSummonTitanBasisMatrix.t[0] = g_BattleSummonTitanBasisMatrix.t[1];
    Battle_GetActorMaskCentroid((g_BattleSummonTitanTargetMask = targetMask), &centroidBuf.vx);
    if (centroidBuf.vz < g_BattleActorRecords[actorIdx].posZ) {
        g_BattleSummonTitanBasisMatrix.t[2] = centroidBuf.vz + 0xBB8;
        g_BattleSummonTitanStageRotation.angleY = 0x800 /* 180 deg */;
    } else {
        g_BattleSummonTitanBasisMatrix.t[2] = centroidBuf.vz - 0xBB8;
    }
    RotMatrix((SVECTOR *)&g_BattleSummonTitanStageRotation, &g_BattleSummonTitanBasisMatrix);
    BattleFx_SummonTitanInitFragmentVelocitiesFromNormals();
    BattleFx_SummonTitanInitFragmentVelocitiesFromVertexXZ();
    Battle_AllocateResourceSlot(BattleFx_SummonTitanTimelineTask);
    g_BattleSummonTitanTiltActorMask = g_BattleTimelineTargetMask;
    for (slot = 4; slot < 10; slot++) {
        *(Int64Pair *)&g_BattleSummonTitanActorPositions[slot] = *(Int64Pair *)&g_BattleActorRecords[slot].posX;
        if ((g_BattleTimelineTargetMask & 1 << slot) == 0) {
            for (otherSlot = 4; otherSlot < 10; otherSlot++) {
                if (slot != otherSlot && (g_BattleTimelineTargetMask & 1 << otherSlot) != 0 && g_BattleActorRecords[slot].posX == g_BattleActorRecords[otherSlot].posX && g_BattleActorRecords[slot].posZ == g_BattleActorRecords[otherSlot].posZ) {
                    g_BattleSummonTitanTiltActorMask |= 1 << slot;
                }
            }
        }
    }
    if ((rand() & 0x100) != 0) {
        BattleFx_TitanSpawnCameraScript(&g_BattleSummonTitanCameraScript1, &g_BattleSummonTitanBasisMatrix, actorIdx);
    } else {
        BattleFx_TitanSpawnCameraScript(&g_BattleSummonTitanCameraScript2, &g_BattleSummonTitanBasisMatrix, actorIdx);
    }
    g_BattleStageHideFlags |= 8;
}

/*
 * Starts a task that runs a Titan camera script relative to the stage basis.
 */
// FUNCTION: FF7 0x0059b470
void __cdecl BattleFx_TitanSpawnCameraScript(void *script, void *basis, int slot)
{
    BattleFxTitanCameraTask *task;

    task = (BattleFxTitanCameraTask *)BATTLE_NEW_TASK_SLOT(BattleFx_TitanRunCameraScript);
    task->cameraScript = (int)script;
    task->basis = (int)basis;
    task->slot = slot;
}

/*
 * Interpreter task executing Titan camera script commands.
 */
// FUNCTION: FF7 0x0059b4b0
void __cdecl BattleFx_TitanRunCameraScript(void)
{
    CameraScriptTask *taskPtr;
    int *wideVec;
    int eased;
    CameraScriptVector *scratchVector;
    int trackIndex;
    int bits;
    CameraScriptVector *predictVec;
    int v; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    int x[66];
    short opcode;

    taskPtr = (CameraScriptTask *)BATTLE_CURRENT_TASK_SLOT;
    scratchVector = (CameraScriptVector *)Gfx_GetPsxScratchpadPtr(0);
    predictVec = scratchVector + 1;
    wideVec = (int *)(predictVec + 1);
    if (g_BattleIsPaused == 0) {
        if (taskPtr->initialized == 0) {
            g_BattleSummonTitanCameraEye.frames = 0;
            g_BattleSummonTitanCameraFocus.frames = 0;
            g_BattleSummonTitanCameraEye.actor = -1;
            g_BattleSummonTitanCameraFocus.actor = -1;
            taskPtr->initialized = 1;
        }
        while (g_BattleSummonTitanCameraEye.frames == 0 || g_BattleSummonTitanCameraFocus.frames == 0) {
            opcode = *taskPtr->cursor++;
            if (opcode & 0x40) {
                g_pBattleSummonTitanCameraTrack = &g_BattleSummonTitanCameraEye;
                g_pBattleSummonTitanCameraOther = &g_BattleSummonTitanCameraFocus;
            } else {
                g_pBattleSummonTitanCameraTrack = &g_BattleSummonTitanCameraFocus;
                g_pBattleSummonTitanCameraOther = &g_BattleSummonTitanCameraEye;
            }
            g_pBattleSummonTitanCameraTrack->mode = opcode & ~0xc0;
            switch (g_pBattleSummonTitanCameraTrack->mode) {
            case SUMMON_CAMERA_WAIT:
                g_pBattleSummonTitanCameraTrack->frames = BattleFx_TitanReadCameraScriptOperand(&taskPtr->cursor);
                break;
            case SUMMON_CAMERA_SET_POSITION:
                g_pBattleSummonTitanCameraTrack->position.x = *taskPtr->cursor++;
                g_pBattleSummonTitanCameraTrack->position.y = *taskPtr->cursor++;
                g_pBattleSummonTitanCameraTrack->position.z = *taskPtr->cursor++;
                break;
            case SUMMON_CAMERA_MOVE_LINEAR:
                g_pBattleSummonTitanCameraTrack->frames = BattleFx_TitanReadCameraScriptOperand(&taskPtr->cursor);
                g_pBattleSummonTitanCameraTrack->velocity.x = (*taskPtr->cursor++ - g_pBattleSummonTitanCameraTrack->position.x) / g_pBattleSummonTitanCameraTrack->frames;
                g_pBattleSummonTitanCameraTrack->velocity.y = (*taskPtr->cursor++ - g_pBattleSummonTitanCameraTrack->position.y) / g_pBattleSummonTitanCameraTrack->frames;
                g_pBattleSummonTitanCameraTrack->velocity.z = (*taskPtr->cursor++ - g_pBattleSummonTitanCameraTrack->position.z) / g_pBattleSummonTitanCameraTrack->frames;
                break;
            case SUMMON_CAMERA_MOVE_ORBIT:
                scratchVector->x = g_pBattleSummonTitanCameraOther->position.x - g_pBattleSummonTitanCameraTrack->position.x;
                scratchVector->y = g_pBattleSummonTitanCameraOther->position.y - g_pBattleSummonTitanCameraTrack->position.y;
                scratchVector->z = g_pBattleSummonTitanCameraOther->position.z - g_pBattleSummonTitanCameraTrack->position.z;
                g_pBattleSummonTitanCameraTrack->distance = SqrtToInt(scratchVector->x * scratchVector->x + scratchVector->y * scratchVector->y + scratchVector->z * scratchVector->z);
                g_pBattleSummonTitanCameraTrack->base = g_pBattleSummonTitanCameraTrack->position;
                g_pBattleSummonTitanCameraTrack->frames = BattleFx_TitanReadCameraScriptOperand(&taskPtr->cursor);
                scratchVector->x = *taskPtr->cursor++;
                scratchVector->y = *taskPtr->cursor++;
                scratchVector->z = *taskPtr->cursor++;
                g_pBattleSummonTitanCameraTrack->velocity.x = (scratchVector->x - g_pBattleSummonTitanCameraTrack->position.x) / g_pBattleSummonTitanCameraTrack->frames;
                g_pBattleSummonTitanCameraTrack->velocity.y = (scratchVector->y - g_pBattleSummonTitanCameraTrack->position.y) / g_pBattleSummonTitanCameraTrack->frames;
                g_pBattleSummonTitanCameraTrack->velocity.z = (scratchVector->z - g_pBattleSummonTitanCameraTrack->position.z) / g_pBattleSummonTitanCameraTrack->frames;
                switch (g_pBattleSummonTitanCameraOther->mode) {
                case SUMMON_CAMERA_MOVE_LINEAR:
                    predictVec->x = g_pBattleSummonTitanCameraOther->position.x + g_pBattleSummonTitanCameraOther->velocity.x * g_pBattleSummonTitanCameraOther->frames;
                    predictVec->y = g_pBattleSummonTitanCameraOther->position.y + g_pBattleSummonTitanCameraOther->velocity.y * g_pBattleSummonTitanCameraOther->frames;
                    predictVec->z = g_pBattleSummonTitanCameraOther->position.z + g_pBattleSummonTitanCameraOther->velocity.z * g_pBattleSummonTitanCameraOther->frames;
                    break;
                default:
                    predictVec->x = g_pBattleSummonTitanCameraOther->position.x;
                    predictVec->y = g_pBattleSummonTitanCameraOther->position.y;
                    predictVec->z = g_pBattleSummonTitanCameraOther->position.z;
                    break;
                }
                scratchVector->x -= predictVec->x;
                scratchVector->y -= predictVec->y;
                scratchVector->z -= predictVec->z;
                g_pBattleSummonTitanCameraTrack->delta = (SqrtToInt(scratchVector->x * scratchVector->x + scratchVector->y * scratchVector->y + scratchVector->z * scratchVector->z) - g_pBattleSummonTitanCameraTrack->distance) / g_pBattleSummonTitanCameraTrack->frames;
                break;
            case SUMMON_CAMERA_MOVE_ACCEL:
                g_pBattleSummonTitanCameraTrack->frames = BattleFx_TitanReadCameraScriptOperand(&taskPtr->cursor);
                scratchVector->x = *taskPtr->cursor++ - g_pBattleSummonTitanCameraTrack->position.x;
                scratchVector->y = *taskPtr->cursor++ - g_pBattleSummonTitanCameraTrack->position.y;
                scratchVector->z = *taskPtr->cursor++ - g_pBattleSummonTitanCameraTrack->position.z;
                g_pBattleSummonTitanCameraTrack->base.x = ((scratchVector->x - g_pBattleSummonTitanCameraTrack->velocity.x * g_pBattleSummonTitanCameraTrack->frames) * 2) / (g_pBattleSummonTitanCameraTrack->frames * g_pBattleSummonTitanCameraTrack->frames);
                g_pBattleSummonTitanCameraTrack->base.y = ((scratchVector->y - g_pBattleSummonTitanCameraTrack->velocity.y * g_pBattleSummonTitanCameraTrack->frames) * 2) / (g_pBattleSummonTitanCameraTrack->frames * g_pBattleSummonTitanCameraTrack->frames);
                g_pBattleSummonTitanCameraTrack->base.z = ((scratchVector->z - g_pBattleSummonTitanCameraTrack->velocity.z * g_pBattleSummonTitanCameraTrack->frames) * 2) / (g_pBattleSummonTitanCameraTrack->frames * g_pBattleSummonTitanCameraTrack->frames);
                break;
            case SUMMON_CAMERA_MOVE_EASED:
                g_pBattleSummonTitanCameraTrack->frames = BattleFx_TitanReadCameraScriptOperand(&taskPtr->cursor);
                g_pBattleSummonTitanCameraTrack->easing = *taskPtr->cursor++;
                g_pBattleSummonTitanCameraTrack->distance = 0;
                g_pBattleSummonTitanCameraTrack->delta = 0x1000 / g_pBattleSummonTitanCameraTrack->frames;
                g_pBattleSummonTitanCameraTrack->base.x = g_pBattleSummonTitanCameraTrack->position.x;
                g_pBattleSummonTitanCameraTrack->base.y = g_pBattleSummonTitanCameraTrack->position.y;
                g_pBattleSummonTitanCameraTrack->base.z = g_pBattleSummonTitanCameraTrack->position.z;
                g_pBattleSummonTitanCameraTrack->velocity.x = *taskPtr->cursor++ - g_pBattleSummonTitanCameraTrack->position.x;
                g_pBattleSummonTitanCameraTrack->velocity.y = *taskPtr->cursor++ - g_pBattleSummonTitanCameraTrack->position.y;
                g_pBattleSummonTitanCameraTrack->velocity.z = *taskPtr->cursor++ - g_pBattleSummonTitanCameraTrack->position.z;
                break;
            case SUMMON_CAMERA_ATTACH_BONE:
                if ((g_pBattleSummonTitanCameraTrack->actor = *taskPtr->cursor++) == 0)
                    g_pBattleSummonTitanCameraTrack->actor = taskPtr->actor;
                g_pBattleSummonTitanCameraTrack->bone = *taskPtr->cursor++;
                break;
            case SUMMON_CAMERA_DETACH:
                g_pBattleSummonTitanCameraTrack->actor = -1;
                break;
            case SUMMON_CAMERA_WAIT_NO_WRITEBACK:
                g_pBattleSummonTitanCameraTrack->frames = BattleFx_TitanReadCameraScriptOperand(&taskPtr->cursor);
                break;
            case SUMMON_CAMERA_SET_SCRIPT_VALUE:
                g_BattleCameraScriptValue = *taskPtr->cursor++;
                break;
            default:
                taskPtr->active = -1;
                return;
            }
        }
        g_pBattleSummonTitanCameraTrack = &g_BattleSummonTitanCameraEye;
        g_pBattleSummonTitanCameraOther = &g_BattleSummonTitanCameraFocus;
        for (trackIndex = 0; trackIndex < 2; trackIndex++) {
            switch (g_pBattleSummonTitanCameraTrack->mode) {
            case SUMMON_CAMERA_WAIT:
                break;
            case SUMMON_CAMERA_MOVE_ACCEL:
                g_pBattleSummonTitanCameraTrack->velocity.x += g_pBattleSummonTitanCameraTrack->base.x;
                g_pBattleSummonTitanCameraTrack->velocity.y += g_pBattleSummonTitanCameraTrack->base.y;
                g_pBattleSummonTitanCameraTrack->velocity.z += g_pBattleSummonTitanCameraTrack->base.z;
            case SUMMON_CAMERA_MOVE_LINEAR:
                g_pBattleSummonTitanCameraTrack->position.x += g_pBattleSummonTitanCameraTrack->velocity.x;
                g_pBattleSummonTitanCameraTrack->position.y += g_pBattleSummonTitanCameraTrack->velocity.y;
                g_pBattleSummonTitanCameraTrack->position.z += g_pBattleSummonTitanCameraTrack->velocity.z;
                break;
            case SUMMON_CAMERA_MOVE_ORBIT:
                g_pBattleSummonTitanCameraTrack->base.x += g_pBattleSummonTitanCameraTrack->velocity.x;
                g_pBattleSummonTitanCameraTrack->base.y += g_pBattleSummonTitanCameraTrack->velocity.y;
                g_pBattleSummonTitanCameraTrack->base.z += g_pBattleSummonTitanCameraTrack->velocity.z;
                g_pBattleSummonTitanCameraTrack->distance += g_pBattleSummonTitanCameraTrack->delta;
                wideVec[0] = g_pBattleSummonTitanCameraOther->position.x - g_pBattleSummonTitanCameraTrack->base.x;
                wideVec[1] = g_pBattleSummonTitanCameraOther->position.y - g_pBattleSummonTitanCameraTrack->base.y;
                wideVec[2] = g_pBattleSummonTitanCameraOther->position.z - g_pBattleSummonTitanCameraTrack->base.z;
                VectorNormalToSVector(wideVec, (short *)scratchVector);
                g_pBattleSummonTitanCameraTrack->position.x = g_pBattleSummonTitanCameraOther->position.x - ((scratchVector->x * g_pBattleSummonTitanCameraTrack->distance) >> 12);
                g_pBattleSummonTitanCameraTrack->position.y = g_pBattleSummonTitanCameraOther->position.y - ((scratchVector->y * g_pBattleSummonTitanCameraTrack->distance) >> 12);
                g_pBattleSummonTitanCameraTrack->position.z = g_pBattleSummonTitanCameraOther->position.z - ((scratchVector->z * g_pBattleSummonTitanCameraTrack->distance) >> 12);
                break;
            case SUMMON_CAMERA_MOVE_EASED:
                g_pBattleSummonTitanCameraTrack->distance += g_pBattleSummonTitanCameraTrack->delta;
                eased = g_pBattleSummonTitanCameraTrack->distance;
                eased = BattleFx_TitanApplyCameraEasing(eased, g_pBattleSummonTitanCameraTrack->easing);
                g_pBattleSummonTitanCameraTrack->position.x = g_pBattleSummonTitanCameraTrack->base.x + ((g_pBattleSummonTitanCameraTrack->velocity.x * eased) >> 12);
                g_pBattleSummonTitanCameraTrack->position.y = g_pBattleSummonTitanCameraTrack->base.y + ((g_pBattleSummonTitanCameraTrack->velocity.y * eased) >> 12);
                g_pBattleSummonTitanCameraTrack->position.z = g_pBattleSummonTitanCameraTrack->base.z + ((g_pBattleSummonTitanCameraTrack->velocity.z * eased) >> 12);
                break;
            }
            g_pBattleSummonTitanCameraTrack->frames--;
            g_pBattleSummonTitanCameraTrack = &g_BattleSummonTitanCameraFocus;
            g_pBattleSummonTitanCameraOther = &g_BattleSummonTitanCameraEye;
        }
    }
    if (taskPtr->matrix) {
        if (g_BattleSummonTitanCameraEye.mode != SUMMON_CAMERA_WAIT_NO_WRITEBACK) {
            SetRotMatrix((void *)taskPtr->matrix);
            SetTransMatrix((void *)taskPtr->matrix);
            if (g_BattleSummonTitanCameraEye.actor == -1) {
                RotTransPoint(&g_BattleSummonTitanCameraEye.position, wideVec, &bits);
                g_BattleCameraPosition.cameraPosX = wideVec[0];
                g_BattleCameraPosition.cameraPosY = wideVec[1];
                g_BattleCameraPosZ = wideVec[2];
            } else {
                RotateSVectorByInstalledMatrix(&g_BattleSummonTitanCameraEye.position, wideVec);
                if (g_BattleSummonTitanCameraEye.bone != -1) {
                    Battle_GetBoneWorldPos(g_BattleSummonTitanCameraEye.actor, g_BattleSummonTitanCameraEye.bone, (short *)scratchVector);
                } else {
                    scratchVector->x = g_BattleActorRecords[g_BattleSummonTitanCameraEye.actor].posX;
                    scratchVector->y = g_BattleActorRecords[g_BattleSummonTitanCameraEye.actor].posY;
                    scratchVector->z = g_BattleActorRecords[g_BattleSummonTitanCameraEye.actor].posZ;
                }
                g_BattleCameraPosition.cameraPosX = wideVec[0] + scratchVector->x;
                g_BattleCameraPosition.cameraPosY = wideVec[1] + scratchVector->y;
                g_BattleCameraPosZ = wideVec[2] + scratchVector->z;
                SetRotMatrix((void *)taskPtr->matrix);
                SetTransMatrix((void *)taskPtr->matrix);
            }
        }
        if (g_BattleSummonTitanCameraFocus.mode != SUMMON_CAMERA_WAIT_NO_WRITEBACK) {
            if (g_BattleSummonTitanCameraFocus.actor == -1) {
                RotTransPoint(&g_BattleSummonTitanCameraFocus.position, wideVec, &bits);
                g_BattleCameraFocalPoint.focalPointX = wideVec[0];
                g_BattleCameraFocalPoint.focalPointY = wideVec[1];
                g_BattleCameraFocusZ = wideVec[2];
            } else {
                RotateSVectorByInstalledMatrix(&g_BattleSummonTitanCameraFocus.position, wideVec);
                if (g_BattleSummonTitanCameraFocus.bone != -1) {
                    Battle_GetBoneWorldPos(g_BattleSummonTitanCameraFocus.actor, g_BattleSummonTitanCameraFocus.bone, (short *)scratchVector);
                } else {
                    scratchVector->x = g_BattleActorRecords[g_BattleSummonTitanCameraFocus.actor].posX;
                    scratchVector->y = g_BattleActorRecords[g_BattleSummonTitanCameraFocus.actor].posY;
                    scratchVector->z = g_BattleActorRecords[g_BattleSummonTitanCameraFocus.actor].posZ;
                }
                g_BattleCameraFocalPoint.focalPointX = wideVec[0] + scratchVector->x;
                g_BattleCameraFocalPoint.focalPointY = wideVec[1] + scratchVector->y;
                g_BattleCameraFocusZ = wideVec[2] + scratchVector->z;
            }
        }
    } else {
        if (g_BattleSummonTitanCameraEye.mode != SUMMON_CAMERA_WAIT_NO_WRITEBACK) {
            *(int *)&g_BattleCameraPosition = *(int *)&g_BattleSummonTitanCameraEye.position;
            *(int *)&g_BattleCameraPosZ = *(int *)&g_BattleSummonTitanCameraEye.position.z;
        }
        if (g_BattleSummonTitanCameraFocus.mode != SUMMON_CAMERA_WAIT_NO_WRITEBACK) {
            *(int *)&g_BattleCameraFocalPoint = *(int *)&g_BattleSummonTitanCameraFocus.position;
            *(int *)&g_BattleCameraFocusZ = *(int *)&g_BattleSummonTitanCameraFocus.position.z;
        }
    }
}

/*
 * Reads the next camera-script operand; a negative operand -k reads the short at index 3 + k
 * of g_BattleSummonTitanTiltAngles instead.
 */
// FUNCTION: FF7 0x0059c3f6
short __cdecl BattleFx_TitanReadCameraScriptOperand(short **cursor)
{
    int operand;

    operand = **cursor;
    *cursor += 1;
    if (operand < 0) {
        operand = (&g_BattleSummonTitanTiltAngles[3])[-operand];
    }
    return (short)operand;
}

/*
 * Applies easing interpolation to camera script coordinates.
 */
// FUNCTION: FF7 0x0059c430
int __cdecl BattleFx_TitanApplyCameraEasing(int value, int easing)
{
    int iterations;
    int idx;
    int original;

    original = value;
    if (easing > 0) {
        iterations = easing >> 8;
        for (idx = 0; idx < iterations; idx++) {
            value = SinFixed(value / 4);
        }
    } else {
        easing = -easing;
        iterations = easing >> 8;
        value = 0x1000 - value;
        for (idx = 0; idx < iterations; idx++) {
            value = SinFixed(value / 4);
        }
        value = 0x1000 - value;
    }
    iterations = (easing & 0xFF) + 1;
    value = (value * iterations + original * (0x100 - iterations)) >> 8;
    return value;
}

/*
 * Main timeline task controlling Titan earth lift and shatter sequence.
 */
// FUNCTION: FF7 0x0059c50f
void __cdecl BattleFx_SummonTitanTimelineTask(void)
{
    int scratchAddr;
    int frameIndex;
    BattleFxSummonTitanRingRecord *ringRecord;
    int tail;
    BattleTaskSlot *taskPtr;
    int actorIndex;
    BattleFxPositionedSpriteSlot *pSubtask;

    taskPtr = BATTLE_CURRENT_TASK_SLOT;
    if (g_BattleIsPaused != 0) {
        return;
    }
    scratchAddr = Gfx_GetPsxScratchpadPtr(0);
    tail = scratchAddr + 0x10;
    frameIndex = taskPtr->frameCounter;
    if (frameIndex < 4) {
        if (frameIndex == 3) {
            if (g_BattleUiScalingMode != 2) {
                g_BattleSummonTitanJitterParams.posX = *(short *)&g_BattleViewportOriginX;
                g_BattleSummonTitanJitterParams.posY = *(short *)&g_BattleViewportOriginY;
                g_BattleSummonTitanJitterParams.posZ = 96;
                g_BattleSummonTitanJitterParams.sourceIndex = 128;
            } else {
                g_BattleSummonTitanJitterParams.posX = *(short *)&g_BattleViewportOriginX;
                g_BattleSummonTitanJitterParams.posY = *(short *)&g_BattleViewportOriginY;
                g_BattleSummonTitanJitterParams.posZ = 192;
                g_BattleSummonTitanJitterParams.sourceIndex = 256;
            }
            BattleFx_SummonTitanQueueStageOffscreenRequests(&g_BattleSummonTitanCameraShakeLimits, &g_BattleSummonTitanJitterParams);
        }
    } else {
        frameIndex -= 4;
        if (frameIndex < 15) {
            if (frameIndex == 0) {
                Battle_AllocateResourceSlot(BattleFx_SummonTitanFragmentingMeshTask);
                BattleFx_SummonTitanSetCameraShakeWithDecay(0xA, 0);
                Battle_DispatchSfxOpcodeDirect(SOUND_SFX_PLAY_3, 0x40, 1);
            }
            if (frameIndex == 10) {
                BattleFx_SummonTitanSetCameraShakeWithDecay(0, 0);
            }
        } else {
            frameIndex -= 15;
            if (frameIndex < 25) {
                if (frameIndex == 0) {
                    ringRecord = (BattleFxSummonTitanRingRecord *)Battle_AllocSceneMessage(1);
                    ringRecord->transX = *(short *)&g_BattleSummonTitanBasisMatrix.t[0];
                    ringRecord->flags = 0;
                    ringRecord->transZ = *(short *)&g_BattleSummonTitanBasisMatrix.t[2];
                    ringRecord->angleY = g_BattleSummonTitanStageRotation.angleY ^ 0x800;
                    Battle_DispatchSfxOpcodeDirect(SOUND_SFX_PLAY_3, 0x40, 0);
                }
            } else {
                frameIndex -= 25;
                if (frameIndex < 20) { /* empty first arm: lib/codegen.h */
                } else {
                    frameIndex -= 20;
                    if (frameIndex < 15) {
                        if (frameIndex == 10) {
                            BattleFx_SummonTitanSetCameraShakeWithDecay(0xA, 0);
                        }
                    } else {
                        frameIndex -= 15;
                        if (frameIndex < 10) { /* empty first arm: lib/codegen.h */
                        } else {
                            frameIndex -= 10;
                            if (frameIndex < 10) {
                                if (frameIndex == 9) {
                                    BattleFx_SummonTitanQueueStageOffscreenRequests(&g_BattleSummonTitanCameraShakeParams, &g_BattleSummonTitanJitterParams);
                                }
                            } else {
                                frameIndex -= 10;
                                if (frameIndex < 30) {
                                    if (frameIndex == 0) {
                                        pSubtask = (BattleFxPositionedSpriteSlot *)BATTLE_NEW_TASK_SLOT(BattleFx_SummonTitanRotatingFragmentMeshTask);
                                        pSubtask->posX = 0;
                                        pSubtask->posY = 0;
                                        pSubtask->posZ = 5000;
                                    }
                                    if (frameIndex == 10) {
                                        BattleFx_SummonTitanSetCameraShakeWithDecay(0, 0);
                                    }
                                } else {
                                    frameIndex -= 30;
                                    if (frameIndex < 5) { /* empty first arm: lib/codegen.h */
                                    } else {
                                        frameIndex -= 5;
                                        if (frameIndex < 15) {
                                            if (frameIndex == 0) {
                                                ringRecord = (BattleFxSummonTitanRingRecord *)Battle_AllocSceneMessage(2);
                                                Battle_DispatchSfxOpcodeDirect(SOUND_SFX_PLAY_3, 0x40, 2);
                                                Sfx_ReleaseCachedBuffer(0x14C, 1);
                                                Sfx_ReleaseCachedBuffer(0x14D, 1);
                                                Sfx_ReleaseCachedBuffer(0x14E, 1);
                                            }
                                        } else {
                                            frameIndex -= 15;
                                            if (frameIndex < 10) { /* empty first arm: lib/codegen.h */
                                            } else {
                                                frameIndex -= 10;
                                                if (frameIndex < 5) { /* empty first arm: lib/codegen.h */
                                                } else {
                                                    frameIndex -= 5;
                                                    if (frameIndex < 15) {
                                                        if (frameIndex == 0) {
                                                            for (actorIndex = 0; actorIndex < 10; actorIndex++) {
                                                                if ((g_BattleSummonTitanTiltActorMask & 1 << actorIndex) != 0) {
                                                                    *(Int64Pair *)&g_BattleActorRecords[actorIndex].posX = *(Int64Pair *)&g_BattleSummonTitanActorPositions[actorIndex];
                                                                    g_BattleActorRecords[actorIndex].rotX = 0;
                                                                }
                                                            }
                                                            BattleFx_SummonTitanSetCameraShakeWithDecay(0x64, 6);
                                                            Battle_DispatchSfxOpcodeDirect(SOUND_SFX_PLAY_3, 0x40, 3);
                                                            Sfx_ReleaseCachedBuffer(0x149, 0);
                                                            Sfx_ReleaseCachedBuffer(0x14A, 0);
                                                            Sfx_ReleaseCachedBuffer(0x14B, 0);
                                                        }
                                                    } else {
                                                        frameIndex -= 20;
                                                        if (frameIndex < 20) {
                                                            if (frameIndex == 0) {
                                                                for (actorIndex = 0; actorIndex < 10; actorIndex++) {
                                                                    if ((g_BattleSummonTitanTargetMask & 1 << actorIndex) != 0) {
                                                                        Battle_PostActorHitOrHurtMessage(actorIndex);
                                                                    }
                                                                }
                                                            }
                                                        } else {
                                                            BattleFx_SummonTitanSetCameraShakeWithDecay(0, 0);
                                                            g_BattleStageHideFlags = 0;
                                                            taskPtr->ownerSlot = BATTLE_TASK_FREE;
                                                            if (g_BattleSummonTitanCameraTrackTerm2 >= 0) {
                                                                Battle3d_ReleaseOffscreenSlot(g_BattleSummonTitanCameraTrackTerm2);
                                                                g_BattleSummonTitanCameraTrackTerm2 = 0xFFFFFFFF;
                                                            }
                                                            if (g_BattleSummonTitanCameraTrackTerm1 >= 0) {
                                                                Battle3d_ReleaseOffscreenSlot(g_BattleSummonTitanCameraTrackTerm1);
                                                                g_BattleSummonTitanCameraTrackTerm1 = 0xFFFFFFFF;
                                                            }
                                                            if (g_BattleSummonTitanCameraTrackTerm4 >= 0) {
                                                                Battle3d_ReleaseOffscreenSlot(g_BattleSummonTitanCameraTrackTerm4);
                                                                g_BattleSummonTitanCameraTrackTerm4 = 0xFFFFFFFF;
                                                            }
                                                            if (g_BattleSummonTitanCameraTrackTerm3 >= 0) {
                                                                Battle3d_ReleaseOffscreenSlot(g_BattleSummonTitanCameraTrackTerm3);
                                                                g_BattleSummonTitanCameraTrackTerm3 = 0xFFFFFFFF;
                                                            }
                                                            Sfx_ReleaseCachedBuffer(0x14F, 2);
                                                            Sfx_ReleaseCachedBuffer(0x150, 2);
                                                            Sfx_ReleaseCachedBuffer(0x151, 2);
                                                            Sfx_ReleaseCachedBuffer(0x152, 3);
                                                            Sfx_ReleaseCachedBuffer(0x153, 3);
                                                            Sfx_ReleaseCachedBuffer(0x154, 3);
                                                        }
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    (taskPtr->frameCounter)++;
}

/*
 * Configures decaying camera shake parameters for Titan ground impact.
 */
// FUNCTION: FF7 0x0059ca56
void __cdecl BattleFx_SummonTitanSetCameraShakeWithDecay(int amplitude, int decay)
{
    if (amplitude != 0) {
        if (g_pBattleSummonTitanCameraShake == 0) {
            g_pBattleSummonTitanCameraShake = (BattleFxTitanCameraShake *)BATTLE_NEW_TASK_SLOT(BattleFx_SummonTitanCameraShakeWithDecayTask);
        }
        g_pBattleSummonTitanCameraShake->amplitude = amplitude;
        g_pBattleSummonTitanCameraShake->decay = decay;
    } else if (g_pBattleSummonTitanCameraShake != 0) {
        g_pBattleSummonTitanCameraShake->amplitude = 0xFFFF;
        g_pBattleSummonTitanCameraShake = 0;
    }
}

/*
 * Updates decaying camera shake displacement for Titan.
 */
// FUNCTION: FF7 0x0059cac1
void __cdecl BattleFx_SummonTitanCameraShakeWithDecayTask(void)
{
    BattleFxTitanCameraShake *task;

    task = (BattleFxTitanCameraShake *)BATTLE_CURRENT_TASK_SLOT;
    if (task->amplitude == -1) {
        return;
    }
    if ((task->frame & 1) != 0) {
        g_BattleCameraPosition.cameraPosY += task->amplitude;
        g_BattleCameraFocalPoint.focalPointY += task->amplitude;
    } else {
        g_BattleCameraPosition.cameraPosY -= task->amplitude;
        g_BattleCameraFocalPoint.focalPointY -= task->amplitude;
    }
    if (g_BattleIsPaused == 0) {
        task->amplitude -= task->decay;
        if (task->amplitude < 0) {
            task->amplitude = 0;
        }
        (task->frame)++;
    }
}

/*
 * Queues offscreen drawing and stage render requests for Titan.
 */
// FUNCTION: FF7 0x0059cb8a
void __cdecl BattleFx_SummonTitanQueueStageOffscreenRequests(Vec3sPacked *stageVec, BattleFxTitanOffscreenRequest *offscreenReq)
{
    PsxMatrix *cameraTrack;
    Battle3dSummonTitanRequest *req;
    int stageHandle;

    if (g_BattleSummonTitanStageRotation.angleY == 0) {
        g_BattleSummonTitanCameraTrack1.t[0] = -stageVec->vx - g_BattleSummonTitanBasisMatrix.t[0];
        g_BattleSummonTitanCameraTrack1.t[1] = -stageVec->vz - g_BattleSummonTitanBasisMatrix.t[2];
        g_BattleSummonTitanCameraTrack1.t[2] = stageVec->vy;
        cameraTrack = &g_BattleSummonTitanCameraTrack1;
    } else {
        g_BattleSummonTitanCameraTrack2.t[0] = stageVec->vx - g_BattleSummonTitanBasisMatrix.t[0];
        g_BattleSummonTitanCameraTrack2.t[1] = stageVec->vz - g_BattleSummonTitanBasisMatrix.t[2];
        g_BattleSummonTitanCameraTrack2.t[2] = stageVec->vy;
        cameraTrack = &g_BattleSummonTitanCameraTrack2;
    }
    SetRotMatrix(cameraTrack);
    SetTransMatrix(cameraTrack);
    if (((int)g_pBattle3dScene) != 0 && g_pBattle3dScene->stageId != 0) {
        stageHandle = g_pBattle3dScene->stageId;
        req = (Battle3dSummonTitanRequest *)Battle3d_AcquireOffscreenRequest();
        if (req != 0) {
            req->isActive = 1;
            req->partMesh = (int)BattleStage_GetPartMesh(1, (struct Battle3dStageRecord *)stageHandle);
            GtePsxMatrixToFloat4x4Transposed(cameraTrack, req->transform);
            req->isOffscreen = 0;
            req->requestKind = 0xC;
            req->requestStage = 4;
            req->posX = offscreenReq->posX;
            req->posY = offscreenReq->posY;
            req->posZ = offscreenReq->posZ;
            req->sourceIndex = offscreenReq->sourceIndex;
            req->isReady = 1;
            req->isQueued = 1;
            g_BattleSummonTitanCameraTrackTerm2 = req->cameraTrackTerm;
        }
        req = (Battle3dSummonTitanRequest *)Battle3d_AcquireOffscreenRequest();
        if (req != 0) {
            req->isActive = 1;
            req->partMesh = (int)BattleStage_GetPartMesh(1, (struct Battle3dStageRecord *)stageHandle);
            GtePsxMatrixToFloat4x4Transposed(cameraTrack, req->transform);
            req->isOffscreen = 0;
            req->requestKind = 0xC;
            req->requestStage = 1;
            req->posX = offscreenReq->posX;
            req->posY = offscreenReq->posY;
            req->posZ = offscreenReq->posZ;
            req->sourceIndex = offscreenReq->sourceIndex;
            req->isReady = 1;
            req->isQueued = 1;
            g_BattleSummonTitanCameraTrackTerm4 = req->cameraTrackTerm;
        }
        req = (Battle3dSummonTitanRequest *)Battle3d_AcquireOffscreenRequest();
        if (req != 0) {
            req->isActive = 1;
            req->partMesh = (int)BattleStage_GetPartMesh(1, (struct Battle3dStageRecord *)stageHandle);
            GtePsxMatrixToFloat4x4Transposed(cameraTrack, req->transform);
            req->isOffscreen = 1;
            req->requestKind = 4;
            req->requestStage = 4;
            req->posX = offscreenReq->posX;
            req->posY = offscreenReq->posY;
            req->posZ = offscreenReq->posZ;
            req->sourceIndex = offscreenReq->sourceIndex;
            req->isReady = 1;
            req->isQueued = 1;
            g_BattleSummonTitanCameraTrackTerm1 = req->cameraTrackTerm;
        }
        req = (Battle3dSummonTitanRequest *)Battle3d_AcquireOffscreenRequest();
        if (req != 0) {
            req->isActive = 1;
            req->partMesh = (int)BattleStage_GetPartMesh(1, (struct Battle3dStageRecord *)stageHandle);
            GtePsxMatrixToFloat4x4Transposed(cameraTrack, req->transform);
            req->isOffscreen = 1;
            req->requestKind = 4;
            req->requestStage = 1;
            req->posX = offscreenReq->posX;
            req->posY = offscreenReq->posY;
            req->posZ = offscreenReq->posZ;
            req->sourceIndex = offscreenReq->sourceIndex;
            req->isReady = 1;
            req->isQueued = 1;
            g_BattleSummonTitanCameraTrackTerm3 = req->cameraTrackTerm;
        }
    }
}

/*
 * Task updating earth plate fragmentation mesh vertices for Titan.
 */
// FUNCTION: FF7 0x0059cf9f
void __cdecl BattleFx_SummonTitanFragmentingMeshTask(void)
{
    int frameCount;
    BattleFxTitanFragmentTask *task;
    PsxMatrix *matrix;
    int vertexIndex;
    int padField; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    SVECTOR *meshVertices;

    task = (BattleFxTitanFragmentTask *)BATTLE_CURRENT_TASK_SLOT;
    g_BattleSummonTitanModelReq2.modelGroup = Gfx_ModelTableGetRenderObject(0, g_pBattleSummonTitanModelTable);
    matrix = (PsxMatrix *)Gfx_GetPsxScratchpadPtr(0);
    if (task->frameCount == 0) {
        meshVertices = g_BattleSummonTitanMeshSource1.vertices;
        for (vertexIndex = 0; vertexIndex < 101; vertexIndex++) {
            g_BattleSummonTitanInterpSourceRecords[vertexIndex] = meshVertices[vertexIndex];
        }
        task->sourceWeight = 0x1000;
        task->targetWeight = 0x500;
    }
    MultiplyMatrix(&g_BattleSummonTitanBasisMatrix, &g_BattleSummonTitanModelReq2.transform, matrix);
    MultiplyMatrix(&g_BattleCameraTransform, matrix, matrix);
    frameCount = task->frameCount;
    if (frameCount < 15) {
        SetRotMatrix(matrix);
        SetTransMatrix(matrix);
        RefreshGlobalTransformState();
        Gfx_SetPsxPrimQuadState(9, 4, (GfxPsxSpriteQuadState *)Battle3d_GetOffscreenRenderObject(g_BattleSummonTitanCameraTrackTerm1));
        Gfx_SetPsxPrimQuadState(9, 1, (GfxPsxSpriteQuadState *)Battle3d_GetOffscreenRenderObject(g_BattleSummonTitanCameraTrackTerm1));
        g_BattleOverlayDrawListHead = BattleFx_SummonTitanDrawPsxMesh(&g_BattleSummonTitanModelReq1.mesh, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleOverlayDrawListHead);
    } else {
        frameCount -= 15;
        if (frameCount < 60) {
            SetDrawColorRGB(0, 0, 0);
            if (frameCount > 19) {
                Gfx_SetPsxPrimQuadState(9, 4, (GfxPsxSpriteQuadState *)Battle3d_GetOffscreenRenderObject(g_BattleSummonTitanCameraTrackTerm3));
                Gfx_SetPsxPrimQuadState(9, 1, (GfxPsxSpriteQuadState *)Battle3d_GetOffscreenRenderObject(g_BattleSummonTitanCameraTrackTerm3));
            } else {
                Gfx_SetPsxPrimQuadState(9, 4, (GfxPsxSpriteQuadState *)Battle3d_GetOffscreenRenderObject(g_BattleSummonTitanCameraTrackTerm1));
                Gfx_SetPsxPrimQuadState(9, 1, (GfxPsxSpriteQuadState *)Battle3d_GetOffscreenRenderObject(g_BattleSummonTitanCameraTrackTerm1));
            }
            g_BattleOverlayDrawListHead = BattleFx_SummonTitanDrawPsxTexturedFragmentTriangles((BattleFxSummonTitanMeshInstance *)&g_BattleSummonTitanModelReq1.mesh, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleOverlayDrawListHead, matrix, g_BattleSummonTitanFragments);
            SetRotMatrix(matrix);
            SetTransMatrix(matrix);
            g_BattleOverlayDrawListHead = BattleFx_SubmitModelDraw((BattleFxModelDraw *)&g_BattleSummonTitanModelReq2, g_BattleCurrentOrderingTable + BATTLE_OT_SORTED_LAST, 0, g_BattleOverlayDrawListHead);
        } else {
            task->ownerSlot = BATTLE_TASK_FREE;
            return;
        }
    }
    if (g_BattleIsPaused == 0) {
        frameCount = task->frameCount;
        if (frameCount < 10) {
            task->sourceWeight -= task->targetWeight;
            task->targetWeight += 0xFF6C;
            meshVertices = g_BattleSummonTitanMeshSource1.vertices;
            for (vertexIndex = 0; vertexIndex < 101; vertexIndex++) {
                BattleFx_SummonTitanBlendVertexPositions((short *)(vertexIndex * 8 + (int)&g_BattleSummonTitanInterpSourceRecords), (short *)(vertexIndex * 8 + (int)&g_BattleSummonTitanTargetVertexTable), task->sourceWeight, 0x1000 - task->sourceWeight, (short *)((int)meshVertices + vertexIndex * 8));
            }
        } else {
            frameCount -= 10;
            if (frameCount < 5) { /* empty first arm: lib/codegen.h */
            } else {
                frameCount -= 5;
                if (frameCount < 41) {
                    BattleFx_SummonTitanSpawnScatterSprites();
                }
                if (frameCount < 4) {
                    for (vertexIndex = frameCount; vertexIndex < 171; vertexIndex += 4) {
                        g_BattleSummonTitanFragments[vertexIndex].shade = 0x63;
                    }
                }
                for (vertexIndex = 0; vertexIndex < 171; vertexIndex++) {
                    if (g_BattleSummonTitanFragments[vertexIndex].shade != 0) {
                        g_BattleSummonTitanFragments[vertexIndex].offsetX += g_BattleSummonTitanFragments[vertexIndex].velocityX;
                        g_BattleSummonTitanFragments[vertexIndex].offsetY += g_BattleSummonTitanFragments[vertexIndex].velocityY;
                        g_BattleSummonTitanFragments[vertexIndex].offsetZ += g_BattleSummonTitanFragments[vertexIndex].velocityZ;
                        g_BattleSummonTitanFragments[vertexIndex].velocityY += 50;
                        g_BattleSummonTitanFragments[vertexIndex].rotX += g_BattleSummonTitanFragments[vertexIndex].spinX;
                        g_BattleSummonTitanFragments[vertexIndex].rotY += g_BattleSummonTitanFragments[vertexIndex].spinY;
                        g_BattleSummonTitanFragments[vertexIndex].rotZ += g_BattleSummonTitanFragments[vertexIndex].spinZ;
                        if (g_BattleSummonTitanFragments[vertexIndex].shade < 0x1000) {
                            g_BattleSummonTitanFragments[vertexIndex].shade += 0x63;
                        }
                    }
                }
            }
        }
        (task->frameCount)++;
    }
}

/*
 * Transforms and renders PSX mesh geometry for Titan.
 */
// FUNCTION: FF7 0x0059d494
int __cdecl BattleFx_SummonTitanDrawPsxMesh(BattleFxTitanMeshInstance *meshInst, int orderingTable, int depthBias, int listHead)
{
    int vertA;
    int meshOrigin;
    unsigned short tpageWord;
    int count;
    BattleFxTitanPsxMeshPacket *texCmdPtr;
    int capBits;
    int supported;
    int i;
    int stackWords; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    BattleFxTitanPsxMeshPacket *packetB;
    int countOut;
    int vertB;
    int unused; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    int vertC;
    BattleFxTitanPsxMeshPacket *polyPtrPtr;
    short colorByte;
    int padWord; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    BattleFxTitanMeshStream *entry;
    BattleFxTitanMeshPrim *primPointer;

    meshOrigin = meshInst->meshData + 4;
    entry = (BattleFxTitanMeshStream *)(meshOrigin + *(int *)meshInst->meshData);
    primPointer = (BattleFxTitanMeshPrim *)Gfx_GetPsxPacketScratchPtr();
    count = entry->headerWord;
    entry = (BattleFxTitanMeshStream *)((char *)entry + 2);
    tpageWord = entry->headerWord & 0x19F | meshInst->pageBits;
    entry = (BattleFxTitanMeshStream *)((char *)entry + 2);
    vertA = meshOrigin + entry->headerWord;
    vertB = meshOrigin + entry->vertexIndexB;
    vertC = meshOrigin + entry->vertexIndexC;
    for (i = 0; i < count; i++) {
        StoreDeferredDrawArgs((void *)vertA, (void *)vertB, (void *)vertC);
        ApplyDeferredDrawArgs();
        vertA = meshOrigin + entry->vertexIndexA;
        vertB = meshOrigin + entry->nextVertBOrShade;
        vertC = meshOrigin + entry->nextVertCOrA;
        Gfx_PsxStoreClearFlag(&capBits);
        if ((capBits & 0x60000) == 0) {
            Gfx_PsxStoreFrontFacing(&supported);
            if (supported > 0) {
                primPointer->tag = 0x7000000;
                Gfx_ReadTransformOrderingDepth2(&countOut);
                primPointer->primWord = entry->primWord;
                primPointer->uvWordA = entry->uvWordA;
                primPointer->uvWordB = entry->uvWordB;
                primPointer->texPage = tpageWord;
                if (g_BattleUiScalingMode != 2) {
                    primPointer->texU0 >>= 1;
                    primPointer->texV0 >>= 1;
                    primPointer->texU1 >>= 1;
                    primPointer->texV1 >>= 1;
                    primPointer->texU2 >>= 1;
                    primPointer->texV2 >>= 1;
                }
                if ((meshInst->flags & 0x80) != 0) {
                    colorByte = entry->colorWord & 0xFF;
                    primPointer->colorCmd = colorByte << 0x10 | 0x24000000 | colorByte << 8 | colorByte;
                } else {
                    primPointer->colorCmd = 0x24808080;
                }
                Gfx_DrawPsxPrimitive(primPointer);
            }
        }
        entry = (BattleFxTitanMeshStream *)((char *)entry + 0x10);
    }
    count = entry->headerWord;
    entry = (BattleFxTitanMeshStream *)((char *)entry + 4);
    packetB = (BattleFxTitanPsxMeshPacket *)primPointer;
    vertA = meshOrigin + entry->headerWord;
    vertB = meshOrigin + entry->vertexIndexB;
    vertC = meshOrigin + entry->vertexIndexC;
    for (i = 0; i < count; i++) {
        StoreDeferredDrawArgs((void *)vertA, (void *)vertB, (void *)vertC);
        ApplyDeferredDrawArgs();
        vertA = meshOrigin + entry->nextVertCOrA;
        vertB = meshOrigin + entry->nextVertB;
        vertC = meshOrigin + entry->nextVertCOrQuadA;
        Gfx_PsxStoreClearFlag(&capBits);
        if ((capBits & 0x60000) == 0) {
            Gfx_PsxStoreFrontFacing(&supported);
            if (supported >= 0) {
                SetPendingResourceHandle((GfxPsxShortVertexSlot *)(meshOrigin + entry->colorWord));
                ApplyPendingResourceHandle();
                Gfx_ReadTransformOrderingDepth2(&countOut);
                packetB->tag = 0x9000000;
                packetB->primWord = entry->primWord;
                packetB->uv1 = entry->uvWordA;
                packetB->uv2 = entry->uvWordB;
                packetB->vertexIndexA = entry->vertexIndexA;
                packetB->tpage = tpageWord;
                if (g_BattleUiScalingMode != 2) {
                    packetB->texU0 >>= 1;
                    packetB->texV0 >>= 1;
                    packetB->texU1 >>= 1;
                    packetB->texV1 >>= 1;
                    packetB->texU2 >>= 1;
                    packetB->texV2 >>= 1;
                    packetB->texU3 >>= 1;
                    packetB->texV3 >>= 1;
                }
                if ((meshInst->flags & 0x80) != 0) {
                    colorByte = entry->nextVertBOrShade & 0xFF;
                    packetB->colorCmd = colorByte << 0x10 | 0x2C000000 | colorByte << 8 | colorByte;
                } else {
                    packetB->colorCmd = 0x2C808080;
                }
                Gfx_DrawPsxPrimitive(packetB);
            }
        }
        entry = (BattleFxTitanMeshStream *)((char *)entry + 0x14);
    }
    count = entry->headerWord;
    entry = (BattleFxTitanMeshStream *)((char *)entry + 4);
    polyPtrPtr = (BattleFxTitanPsxMeshPacket *)packetB;
    vertA = meshOrigin + entry->headerWord;
    vertB = meshOrigin + entry->vertexIndexB;
    vertC = meshOrigin + entry->vertexIndexC;
    for (i = 0; i < count; i++) {
        StoreDeferredDrawArgs((void *)vertA, (void *)vertB, (void *)vertC);
        ApplyDeferredDrawArgs();
        vertA = meshOrigin + entry->nextVertCOrA;
        vertB = meshOrigin + entry->nextVertB;
        vertC = meshOrigin + entry->nextVertCOrQuadA;
        Gfx_PsxStoreClearFlag(&capBits);
        if ((capBits & 0x60000) == 0) {
            Gfx_PsxStoreFrontFacing(&supported);
            if (supported >= 0) {
                polyPtrPtr->tag = 0x6000000;
                Gfx_ReadTransformOrderingDepth2(&countOut);
                polyPtrPtr->colorCmd = entry->primWord;
                polyPtrPtr->primWord = entry->color1;
                polyPtrPtr->uvWordA = entry->color2;
                Gfx_DrawPsxPrimitive(polyPtrPtr);
            }
        }
        entry = (BattleFxTitanMeshStream *)((char *)entry + 0x14);
    }
    count = entry->headerWord;
    entry = (BattleFxTitanMeshStream *)((char *)entry + 4);
    texCmdPtr = polyPtrPtr;
    vertA = meshOrigin + entry->headerWord;
    vertB = meshOrigin + entry->vertexIndexB;
    vertC = meshOrigin + entry->vertexIndexC;
    for (i = 0; i < count; i++) {
        StoreDeferredDrawArgs((void *)vertA, (void *)vertB, (void *)vertC);
        ApplyDeferredDrawArgs();
        vertA = meshOrigin + entry->nextVertCOrQuadA;
        vertB = meshOrigin + entry->nextQuadVertB;
        vertC = meshOrigin + entry->nextQuadVertC;
        Gfx_PsxStoreClearFlag(&capBits);
        if ((capBits & 0x60000) == 0) {
            Gfx_PsxStoreFrontFacing(&supported);
            if (supported >= 0) {
                SetPendingResourceHandle((GfxPsxShortVertexSlot *)(meshOrigin + entry->colorWord));
                ApplyPendingResourceHandle();
                Gfx_ReadTransformOrderingDepth2(&countOut);
                texCmdPtr->tag = 0x8000000;
                texCmdPtr->colorCmd = entry->primWord;
                texCmdPtr->primWord = entry->color1;
                texCmdPtr->uvWordA = entry->color2;
                texCmdPtr->uvWordB = entry->color3;
                Gfx_DrawPsxPrimitive(texCmdPtr);
            }
        }
        entry = (BattleFxTitanMeshStream *)((char *)entry + 0x18);
    }
    return (int)texCmdPtr;
}

/*
 * Draws textured fragment triangle primitives for shattered Titan earth.
 */
// FUNCTION: FF7 0x0059db61
int __cdecl BattleFx_SummonTitanDrawPsxTexturedFragmentTriangles(BattleFxSummonTitanMeshInstance *meshInst, int unusedArg2, int unusedArg3, int unusedArg4, PsxMatrix *transformMatrixPtr, BattleSummonTitanFragment *fragment)
{
    int padSlot; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    int meshAddress;
    BattleFxTitanTriangleRef *vertRefsPtr;
    int capFlags;
    BattleFxPsxTexturedQuad *quadPointer;
    int index;
    int numSize;
    BattleFxPsxTexturedFragmentPrim *workPrim;
    int padField; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    BattleFxPsxTexturedFragmentPrim *packet;
    struct BattleFxOffsetTriMeshDesc *matrixBuffer;
    unsigned short pageWord;
    int count;
    int capVal;
    int colorVal;
    BattleFxTitanFragmentCentroid *centroid;
    int vertIndex;

    centroid = (BattleFxTitanFragmentCentroid *)Gfx_GetPsxScratchpadPtr(0x80);
    matrixBuffer = (struct BattleFxOffsetTriMeshDesc *)((int)centroid + 0x28);
    vertRefsPtr = (BattleFxTitanTriangleRef *)((char *)matrixBuffer + 0x1E);
    meshAddress = meshInst->meshData + 4;
    quadPointer = (BattleFxPsxTexturedQuad *)(meshAddress + *(int *)meshInst->meshData);
    packet = (BattleFxPsxTexturedFragmentPrim *)Gfx_GetPsxPacketScratchPtr();
    count = quadPointer->flags;
    quadPointer = (BattleFxPsxTexturedQuad *)((char *)quadPointer + 2);
    pageWord = quadPointer->flags & 0x19F | meshInst->pageBits;
    quadPointer = (BattleFxPsxTexturedQuad *)((char *)quadPointer + 2);
    vertRefsPtr->vertex[0] = (Vec3sPacked *)(meshAddress + quadPointer->flags);
    vertRefsPtr->vertex[1] = (Vec3sPacked *)(meshAddress + quadPointer->vertex1);
    vertRefsPtr->vertex[2] = (Vec3sPacked *)(meshAddress + quadPointer->vertex2);
    for (index = 0; index < count; index++) {
        centroid->centroidX = (vertRefsPtr->vertex[0]->vx + vertRefsPtr->vertex[1]->vx + vertRefsPtr->vertex[2]->vx) / 3;
        centroid->centroidY = (vertRefsPtr->vertex[0]->vy + vertRefsPtr->vertex[1]->vy + vertRefsPtr->vertex[2]->vy) / 3;
        centroid->centroidZ = (vertRefsPtr->vertex[0]->vz + vertRefsPtr->vertex[1]->vz + vertRefsPtr->vertex[2]->vz) / 3;
        for (vertIndex = 0; vertIndex < 3; vertIndex++) {
            centroid->offsets[vertIndex].vx = vertRefsPtr->vertex[vertIndex]->vx - centroid->centroidX;
            centroid->offsets[vertIndex].vy = vertRefsPtr->vertex[vertIndex]->vy - centroid->centroidY;
            centroid->offsets[vertIndex].vz = vertRefsPtr->vertex[vertIndex]->vz - centroid->centroidZ;
        }
        RotMatrix(&fragment->rot, matrixBuffer);
        matrixBuffer->transX = centroid->centroidX + fragment->offsetX;
        matrixBuffer->transY = centroid->centroidY + fragment->offsetY;
        matrixBuffer->transZ = centroid->centroidZ + fragment->offsetZ;
        if (matrixBuffer->transY > 0) {
            fragment->velocityX = 0;
            fragment->velocityY = 0;
            matrixBuffer->transY = 0;
        }
        ScaleMatrix(matrixBuffer, &g_BattleSummonTitanScaleVector);
        MultiplyMatrix(transformMatrixPtr, matrixBuffer, matrixBuffer);
        SetRotMatrix(matrixBuffer);
        SetTransMatrix(matrixBuffer);
        RefreshGlobalTransformState();
        StoreDeferredDrawArgs(centroid, (char *)centroid + 8, (char *)centroid + 0x10);
        ApplyDeferredDrawArgs();
        vertRefsPtr->vertex[0] = (Vec3sPacked *)(meshAddress + quadPointer->offsetC);
        vertRefsPtr->vertex[1] = (Vec3sPacked *)(meshAddress + quadPointer->offsetD);
        vertRefsPtr->vertex[2] = (Vec3sPacked *)(meshAddress + quadPointer[1].flags);
        Gfx_PsxStoreClearFlag(&capFlags);
        if ((capFlags & 0x60000) == 0 && fragment->shade < 0x1000) {
            packet->tag = 0x7000000;
            Gfx_ReadTransformOrderingDepth2(&numSize);
            packet->colorWord = quadPointer->colorWord;
            packet->uvWord0 = quadPointer->uvWord0;
            packet->uvWord1 = quadPointer->uvWord1;
            packet->texturePage = pageWord;
            if (g_BattleUiScalingMode != 2) {
                packet->texU0 >>= 1;
                packet->texV0 >>= 1;
                packet->texU1 >>= 1;
                packet->texV1 >>= 1;
                packet->texU2 >>= 1;
                packet->texV2 >>= 1;
            }
            colorVal = quadPointer->vertex3;
            colorVal = colorVal << 0x10 | colorVal << 8 | colorVal;
            if (fragment->shade < 0x800) {
                packet->color = colorVal | 0x24000000;
            } else {
                Gfx_ShadePsxVertexColor((CVECTOR *)&colorVal, fragment->shade, &packet->colorRgb);
                packet->colorRgb.cd = 0x26;
            }
            Gfx_DrawPsxPrimitive(packet);
        }
        fragment++;
        quadPointer = (BattleFxPsxTexturedQuad *)((char *)quadPointer + 0x10);
    }
    return (int)packet;
    /* The original retains this unreachable quad loop after the early return. */
    count = quadPointer->flags;
    quadPointer = (BattleFxPsxTexturedQuad *)((char *)quadPointer + 4);
    workPrim = (BattleFxPsxTexturedFragmentPrim *)packet;
    vertRefsPtr->vertex[0] = (Vec3sPacked *)(meshAddress + quadPointer->flags);
    vertRefsPtr->vertex[1] = (Vec3sPacked *)(meshAddress + quadPointer->vertex1);
    vertRefsPtr->vertex[2] = (Vec3sPacked *)(meshAddress + quadPointer->vertex2);
    for (index = 0; index < count; index++) {
        StoreDeferredDrawArgs(vertRefsPtr->vertex[0], vertRefsPtr->vertex[1], vertRefsPtr->vertex[2]);
        ApplyDeferredDrawArgs();
        vertRefsPtr->vertex[0] = (Vec3sPacked *)(meshAddress + quadPointer[1].flags);
        vertRefsPtr->vertex[1] = (Vec3sPacked *)(meshAddress + quadPointer[1].vertex1);
        vertRefsPtr->vertex[2] = (Vec3sPacked *)(meshAddress + quadPointer[1].vertex2);
        Gfx_PsxStoreClearFlag(&capFlags);
        if ((capFlags & 0x60000) == 0) {
            Gfx_PsxStoreFrontFacing(&capVal);
            if (capVal >= 0) {
                SetPendingResourceHandle((GfxPsxShortVertexSlot *)(meshAddress + quadPointer->vertex3));
                ApplyPendingResourceHandle();
                Gfx_ReadTransformOrderingDepth2(&numSize);
                workPrim->tag = 0x9000000;
                workPrim->colorWord = quadPointer->colorWord;
                workPrim->uvWord0 = quadPointer->uvWord0;
                workPrim->uvWord1 = quadPointer->uvWord1;
                workPrim->offsetC = quadPointer->offsetC;
                workPrim->texturePage = pageWord;
                if (g_BattleUiScalingMode != 2) {
                    workPrim->texU0 >>= 1;
                    workPrim->texV0 >>= 1;
                    workPrim->texU1 >>= 1;
                    workPrim->texV1 >>= 1;
                    workPrim->texU2 >>= 1;
                    workPrim->texV2 >>= 1;
                    workPrim->texU3 >>= 1;
                    workPrim->texV3 >>= 1;
                }
                if ((meshInst->flags & 0x80) != 0) {
                    colorVal = quadPointer->offsetD & 0xFF;
                    workPrim->color = colorVal << 0x10 | 0x2C000000 | colorVal << 8 | colorVal;
                } else {
                    workPrim->color = 0x2C808080;
                }
                Gfx_DrawPsxPrimitive(workPrim);
            }
        }
        quadPointer++;
    }
    return (int)workPrim;
}

/*
 * Spawns scattering dust and rock sprites around Titan impact.
 */
// FUNCTION: FF7 0x0059e192
void __cdecl BattleFx_SummonTitanSpawnScatterSprites(void)
{
    int angle;
    BattleFxPosition3s *pPosition;
    Vec3sPacked *offset;
    int flagsAddr;
    int i;
    int radius;
    BattleFxSummonTitanScatterSprite *pSprite;

    pPosition = (BattleFxPosition3s *)Gfx_GetPsxScratchpadPtr(192);
    flagsAddr = (int)pPosition + 0x10;
    offset = (Vec3sPacked *)(flagsAddr + 4);
    SetRotMatrix(&g_BattleSummonTitanBasisMatrix);
    SetTransMatrix(&g_BattleSummonTitanBasisMatrix);
    offset->vy = 0;
    for (i = 0; i < 5; i++) {
        pSprite = (BattleFxSummonTitanScatterSprite *)BATTLE_NEW_TASK_SLOT(BattleFx_SummonTitanBillboardSpriteTask);
        radius = rand() % 1500 + 500;
        angle = rand() & 0xFFF;
        offset->vx = radius * SinFixed(angle) >> 12;
        offset->vz = radius * CosFixed(angle) >> 12;
        RotTransPoint((void *)offset, (int *)pPosition, (void *)flagsAddr);
        pSprite->posX = pPosition->posX;
        pSprite->posY = pPosition->posY;
        pSprite->posZ = pPosition->posZ;
        pSprite->lifetime = rand() % 20480 + 12288;
    }
}

/*
 * Updates and renders billboard dust sprite for Titan.
 */
// FUNCTION: FF7 0x0059e2cf
void __cdecl BattleFx_SummonTitanBillboardSpriteTask(void)
{
    BattleFxTitanBillboardSpriteTask *task;

    task = (BattleFxTitanBillboardSpriteTask *)BATTLE_CURRENT_TASK_SLOT;
    g_BattleSummonTitanModelReq1.sprite.animTable = Gfx_ModelTableGetLoadedRecord(1, g_pBattleSummonTitanModelTable);
    g_BattleSummonTitanModelReq1.sprite.sceneField = Battle3d_GetSceneRenderObject(1, g_pBattle3dScene);
    BattleFx_InstallBillboardMatrix((void *)((int)task + 4), (short)task->scale, -128);
    g_BattleSummonTitanModelReq1.sprite.spriteIndex = task->spriteIndex;
    g_BattleOverlayDrawListHead = BattleFx_SubmitSpriteDraw(&g_BattleSummonTitanModelReq1.sprite, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleOverlayDrawListHead);
    if (g_BattleIsPaused == 0) {
        (task->spriteIndex)++;
        if (g_BattleSummonTitanModelReq1.sprite.animTable != 0 && task->spriteIndex >= *(int *)((char *)*(int *)g_BattleSummonTitanModelReq1.sprite.animTable + 4)) {
            task->ownerSlot = BATTLE_TASK_FREE;
        }
    }
}

/*
 * Updates physics and rotation of fragmented earth mesh for Titan.
 */
// FUNCTION: FF7 0x0059e3a3
void __cdecl BattleFx_SummonTitanRotatingFragmentMeshTask(void)
{
    int count;
    BattleFxTitanFragmentVector *pPosition;
    int flagsAddr;
    BattleFxCounterSpinState *pTaskSlot;
    int i;
    BattleFxTitanFragmentRecord *child;
    struct BattleFxShardTransformBatch *matrix;
    int sourceTable;
    PsxMatrix *cameraMatrix;

    pTaskSlot = (BattleFxCounterSpinState *)BATTLE_CURRENT_TASK_SLOT;
    matrix = (struct BattleFxShardTransformBatch *)Gfx_GetPsxScratchpadPtr(0);
    cameraMatrix = (PsxMatrix *)((int)matrix + 0x1E);
    pPosition = (BattleFxTitanFragmentVector *)((int)cameraMatrix + 0x1E);
    flagsAddr = (int)pPosition + 0x10;
    count = pTaskSlot->frameCount;
    if (count < 10) {
        if (count == 0) {
            child = (BattleFxTitanFragmentRecord *)BATTLE_NEW_TASK_SLOT(BattleFx_SummonTitanSpawnTablePointSpritesTask);
            *(Int64Pair *)((char *)child + 4) = *(Int64Pair *)((char *)pTaskSlot + 4);
        }
        g_BattleSummonTitanTiltAngles[0] = -((count + 1) * 0xB0 / 10);
        BattleFx_SummonTitanRotateSelectedActorPositions((struct GfxRotationAngles2 *)g_BattleSummonTitanTiltAngles, 0);
        g_BattleSummonTitanTiltAngles[0] = -(count * 0xB0 / 10);
    } else {
        count -= 10;
        if (count < 20) {
            g_BattleSummonTitanTiltAngles[0] = 0xFF50;
            BattleFx_SummonTitanRotateSelectedActorPositions((struct GfxRotationAngles2 *)g_BattleSummonTitanTiltAngles, 0);
        } else {
            count -= 20;
            if (count < 35) {
                g_BattleSummonTitanTiltAngles[0] = -(((count + 1) * (count + 1) * 3) / 2 + 0xB0);
                BattleFx_SummonTitanRotateSelectedActorPositions((struct GfxRotationAngles2 *)g_BattleSummonTitanTiltAngles, count);
                g_BattleSummonTitanTiltAngles[0] = -(count * count * 3 / 2 + 0xB0);
            } else {
                count -= 35;
                if (count == 0) {
                    child = (BattleFxTitanFragmentRecord *)BATTLE_NEW_TASK_SLOT(BattleFx_SummonTitanSpawnDirectedSpritesTask);
                    *(Int64Pair *)((char *)child + 4) = *(Int64Pair *)((char *)pTaskSlot + 4);
                }
            }
        }
    }
    RotMatrixXYZ(g_BattleSummonTitanTiltAngles, matrix);
    matrix->posX = pTaskSlot->x;
    g_BattleSummonTitanTransformMatrix2.t[0] = matrix->posX;
    matrix->posY = pTaskSlot->y;
    g_BattleSummonTitanTransformMatrix2.t[1] = matrix->posY;
    matrix->posZ = pTaskSlot->z;
    g_BattleSummonTitanTransformMatrix2.t[2] = matrix->posZ;
    MultiplyMatrix(&g_BattleSummonTitanBasisMatrix, matrix, matrix);
    MultiplyMatrix(&g_BattleCameraTransform, matrix, cameraMatrix);
    count = pTaskSlot->frameCount;
    if (count < 65) {
        SetRotMatrix(cameraMatrix);
        SetTransMatrix(cameraMatrix);
        RefreshGlobalTransformState();
        Gfx_SetPsxPrimQuadState(9, 4, (GfxPsxSpriteQuadState *)Battle3d_GetOffscreenRenderObject(g_BattleSummonTitanCameraTrackTerm1));
        Gfx_SetPsxPrimQuadState(0xB, 4, (GfxPsxSpriteQuadState *)Battle3d_GetOffscreenRenderObject(g_BattleSummonTitanCameraTrackTerm2));
        g_BattleOverlayDrawListHead = BattleFx_SummonTitanDrawPsxMesh(&g_BattleSummonTitanModelReq3.mesh, g_BattleCurrentOrderingTable + 0xB0, 0xC, g_BattleOverlayDrawListHead);
        g_BattleSummonTitanModelReq4.mesh.progress = 0;
    } else {
        count -= 65;
        if (count < 15) {
            SetDrawColorRGB(0, 0, 0);
            Gfx_SetPsxPrimQuadState(9, 1, (GfxPsxSpriteQuadState *)Battle3d_GetOffscreenRenderObject(g_BattleSummonTitanCameraTrackTerm3));
            Gfx_SetPsxPrimQuadState(0xB, 1, (GfxPsxSpriteQuadState *)Battle3d_GetOffscreenRenderObject(g_BattleSummonTitanCameraTrackTerm4));
            g_BattleOverlayDrawListHead = BattleFx_SummonTitanDrawPsxTexturedFragmentMesh(&g_BattleSummonTitanModelReq3.mesh, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleOverlayDrawListHead, cameraMatrix, g_BattleSummonTitanRotatingFragmentVertexBuffer);
            g_BattleSummonTitanModelReq4.mesh.progress = (count << 12) / 15;
        } else {
            pTaskSlot->ownerSlot = BATTLE_TASK_FREE;
        }
    }
    MultiplyMatrix(&g_BattleSummonTitanBasisMatrix, &g_BattleSummonTitanScaleRate2, cameraMatrix);
    MultiplyMatrix(&g_BattleCameraTransform, cameraMatrix, cameraMatrix);
    SetRotMatrix(cameraMatrix);
    SetTransMatrix(cameraMatrix);
    RefreshGlobalTransformState();
    Gfx_SetPsxPrimQuadState(9, 1, (GfxPsxSpriteQuadState *)Battle3d_GetOffscreenRenderObject(g_BattleSummonTitanCameraTrackTerm3));
    Gfx_SetPsxPrimQuadState(0xB, 1, (GfxPsxSpriteQuadState *)Battle3d_GetOffscreenRenderObject(g_BattleSummonTitanCameraTrackTerm4));
    g_BattleOverlayDrawListHead = BattleFx_SummonTitanDrawPsxMesh(&g_BattleSummonTitanModelReq4.mesh, g_BattleCurrentOrderingTable + BATTLE_OT_SORTED_LAST, 0, g_BattleOverlayDrawListHead);
    if (g_BattleIsPaused == 0) {
        count = pTaskSlot->frameCount;
        if (count < 64) {
            SetRotMatrix(matrix);
            SetTransMatrix(matrix);
            sourceTable = (int)g_BattleSummonTitanMeshSource3.vertices;
            for (i = 0; i < 2; i++) {
                child = (BattleFxTitanFragmentRecord *)BATTLE_NEW_TASK_SLOT(BattleFx_SummonTitanBouncingDebrisTask);
                RotTransPoint((void *)(sourceTable + rand() % 108 * 8), (int *)pPosition, (void *)flagsAddr);
                child->posA = pPosition->posA;
                child->posB = pPosition->posB;
                child->posC = pPosition->posC;
                child->velX = 0;
                child->velY = 0;
                child->velZ = 0;
                child->angleA = rand() & 0xFF;
                child->angleB = rand() & 0xFF;
                child->angleC = rand() & 0xFF;
                child->rateA = rand() & 0xF;
                child->rateB = rand() & 0xF;
                child->rateC = rand() & 0xF;
                child->rotSpeed = rand() % 0xC00 + 0x400;
            }
        } else {
            count -= 64;
            if (count < 15) {
                for (i = 0; i < 204; i++) {
                    g_BattleSummonTitanRotatingFragmentVertexBuffer[i].posX += g_BattleSummonTitanRotatingFragmentVertexBuffer[i].velocityX;
                    g_BattleSummonTitanRotatingFragmentVertexBuffer[i].posY += g_BattleSummonTitanRotatingFragmentVertexBuffer[i].velocityY;
                    g_BattleSummonTitanRotatingFragmentVertexBuffer[i].posZ += g_BattleSummonTitanRotatingFragmentVertexBuffer[i].velocityZ;
                    g_BattleSummonTitanRotatingFragmentVertexBuffer[i].velocityX = g_BattleSummonTitanRotatingFragmentVertexBuffer[i].velocityX * 0xF00 /* 0.9375 */ >> 12;
                    g_BattleSummonTitanRotatingFragmentVertexBuffer[i].velocityY = g_BattleSummonTitanRotatingFragmentVertexBuffer[i].velocityY * 0xF00 /* 0.9375 */ >> 12;
                    g_BattleSummonTitanRotatingFragmentVertexBuffer[i].velocityZ = g_BattleSummonTitanRotatingFragmentVertexBuffer[i].velocityZ * 0xF00 /* 0.9375 */ >> 12;
                    g_BattleSummonTitanRotatingFragmentVertexBuffer[i].rotationX += g_BattleSummonTitanRotatingFragmentVertexBuffer[i].rotationSpeedX;
                    g_BattleSummonTitanRotatingFragmentVertexBuffer[i].rotationY += g_BattleSummonTitanRotatingFragmentVertexBuffer[i].rotationSpeedY;
                    g_BattleSummonTitanRotatingFragmentVertexBuffer[i].rotationZ += g_BattleSummonTitanRotatingFragmentVertexBuffer[i].rotationSpeedZ;
                    g_BattleSummonTitanRotatingFragmentVertexBuffer[i].angle += 0x111;
                }
            }
        }
        (pTaskSlot->frameCount)++;
    }
}

/*
 * Draws textured PSX fragment mesh polygons for Titan.
 */
// FUNCTION: FF7 0x0059eac3
int __cdecl BattleFx_SummonTitanDrawPsxTexturedFragmentMesh(BattleFxTitanMeshInstance *meshInst, int unusedArg2, int unusedArg3, int unusedArg4, PsxMatrix *transformMatrixPtr, BattleTitanFragmentVertex *fragment)
{
    int meshOrigin;
    unsigned short tpageWord;
    BattleFxTitanQuadRef *vertRefsPtr;
    int capFlags[2];
    int i;
    BattleTitanFragmentMesh *centerData;
    BattleFxPsxTexturedFragmentPrim *workPrim;
    int padField; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    BattleFxPsxTexturedFragmentPrim *packet;
    struct BattleFxOffsetTriMeshDesc *matrixBuffer;
    int bytesOut;
    int unused; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    int count;
    int colorVal;
    BattleFxPsxTexturedQuad *quadPointer;
    int vertexIndex;

    centerData = (BattleTitanFragmentMesh *)Gfx_GetPsxScratchpadPtr(128);
    matrixBuffer = (struct BattleFxOffsetTriMeshDesc *)((int)centerData + 0x28);
    vertRefsPtr = (BattleFxTitanQuadRef *)((char *)matrixBuffer + 0x1E);
    meshOrigin = meshInst->meshData + 4;
    quadPointer = (BattleFxPsxTexturedQuad *)(meshOrigin + *(int *)meshInst->meshData);
    packet = (BattleFxPsxTexturedFragmentPrim *)Gfx_GetPsxPacketScratchPtr();
    count = quadPointer->flags;
    quadPointer = (BattleFxPsxTexturedQuad *)((char *)quadPointer + 2);
    tpageWord = quadPointer->flags & 0x19F | meshInst->pageBits;
    quadPointer = (BattleFxPsxTexturedQuad *)((char *)quadPointer + 2);
    vertRefsPtr->vertex[0] = (Vec3sPacked *)(meshOrigin + quadPointer->flags);
    vertRefsPtr->vertex[1] = (Vec3sPacked *)(meshOrigin + quadPointer->vertex1);
    vertRefsPtr->vertex[2] = (Vec3sPacked *)(meshOrigin + quadPointer->vertex2);
    for (i = 0; i < count; i++) {
        centerData->centerX = (vertRefsPtr->vertex[0]->vx + vertRefsPtr->vertex[1]->vx + vertRefsPtr->vertex[2]->vx) / 3;
        centerData->centerY = (vertRefsPtr->vertex[0]->vy + vertRefsPtr->vertex[1]->vy + vertRefsPtr->vertex[2]->vy) / 3;
        centerData->centerZ = (vertRefsPtr->vertex[0]->vz + vertRefsPtr->vertex[1]->vz + vertRefsPtr->vertex[2]->vz) / 3;
        for (vertexIndex = 0; vertexIndex < 3; vertexIndex++) {
            centerData->offsets[vertexIndex].vx = vertRefsPtr->vertex[vertexIndex]->vx - centerData->centerX;
            centerData->offsets[vertexIndex].vy = vertRefsPtr->vertex[vertexIndex]->vy - centerData->centerY;
            centerData->offsets[vertexIndex].vz = vertRefsPtr->vertex[vertexIndex]->vz - centerData->centerZ;
        }
        RotMatrix(&fragment->rotation, matrixBuffer);
        matrixBuffer->transX = centerData->centerX + fragment->posX;
        matrixBuffer->transY = centerData->centerY + fragment->posY;
        matrixBuffer->transZ = centerData->centerZ + fragment->posZ;
        MultiplyMatrix(transformMatrixPtr, matrixBuffer, matrixBuffer);
        SetRotMatrix(matrixBuffer);
        SetTransMatrix(matrixBuffer);
        RefreshGlobalTransformState();
        StoreDeferredDrawArgs(centerData, (char *)centerData + 8, (char *)centerData + 0x10);
        ApplyDeferredDrawArgs();
        vertRefsPtr->vertex[0] = (Vec3sPacked *)(meshOrigin + quadPointer->offsetC);
        vertRefsPtr->vertex[1] = (Vec3sPacked *)(meshOrigin + quadPointer->offsetD);
        vertRefsPtr->vertex[2] = (Vec3sPacked *)(meshOrigin + quadPointer[1].flags);
        Gfx_PsxStoreClearFlag(capFlags);
        if ((capFlags[0] & 0x60000) == 0 && fragment->angle < 0x1000) {
            packet->tag = 0x7000000;
            Gfx_ReadTransformOrderingDepth2(&bytesOut);
            packet->colorWord = quadPointer->colorWord;
            packet->uvWord0 = quadPointer->uvWord0;
            packet->uvWord1 = quadPointer->uvWord1;
            packet->texturePage = tpageWord;
            if (g_BattleUiScalingMode != 2) {
                packet->texU0 >>= 1;
                packet->texV0 >>= 1;
                packet->texU1 >>= 1;
                packet->texV1 >>= 1;
                packet->texU2 >>= 1;
                packet->texV2 >>= 1;
            }
            colorVal = quadPointer->vertex3;
            colorVal = colorVal << 0x10 | colorVal << 8 | colorVal;
            if (fragment->angle < 0x800) {
                packet->color = colorVal | 0x24000000;
            } else {
                Gfx_ShadePsxVertexColor((CVECTOR *)&colorVal, fragment->angle, &packet->colorRgb);
                packet->colorRgb.cd = 0x26;
            }
            Gfx_DrawPsxPrimitive(packet);
        }
        fragment++;
        quadPointer = (BattleFxPsxTexturedQuad *)((char *)quadPointer + 0x10);
    }
    count = quadPointer->flags;
    quadPointer = (BattleFxPsxTexturedQuad *)((char *)quadPointer + 4);
    workPrim = (BattleFxPsxTexturedFragmentPrim *)packet;
    vertRefsPtr->vertex[0] = (Vec3sPacked *)(meshOrigin + quadPointer->flags);
    vertRefsPtr->vertex[1] = (Vec3sPacked *)(meshOrigin + quadPointer->vertex1);
    vertRefsPtr->vertex[2] = (Vec3sPacked *)(meshOrigin + quadPointer->vertex2);
    vertRefsPtr->vertex[3] = (Vec3sPacked *)(meshOrigin + quadPointer->vertex3);
    for (i = 0; i < count; i++) {
        centerData->centerX = (vertRefsPtr->vertex[0]->vx + vertRefsPtr->vertex[1]->vx + vertRefsPtr->vertex[2]->vx + vertRefsPtr->vertex[3]->vx) / 4;
        centerData->centerY = (vertRefsPtr->vertex[0]->vy + vertRefsPtr->vertex[1]->vy + vertRefsPtr->vertex[2]->vy + vertRefsPtr->vertex[3]->vy) / 4;
        centerData->centerZ = (vertRefsPtr->vertex[0]->vz + vertRefsPtr->vertex[1]->vz + vertRefsPtr->vertex[2]->vz + vertRefsPtr->vertex[3]->vz) / 4;
        for (vertexIndex = 0; vertexIndex < 4; vertexIndex++) {
            centerData->offsets[vertexIndex].vx = vertRefsPtr->vertex[vertexIndex]->vx - centerData->centerX;
            centerData->offsets[vertexIndex].vy = vertRefsPtr->vertex[vertexIndex]->vy - centerData->centerY;
            centerData->offsets[vertexIndex].vz = vertRefsPtr->vertex[vertexIndex]->vz - centerData->centerZ;
        }
        RotMatrix(&fragment->rotation, matrixBuffer);
        matrixBuffer->transX = centerData->centerX + fragment->posX;
        matrixBuffer->transY = centerData->centerY + fragment->posY;
        matrixBuffer->transZ = centerData->centerZ + fragment->posZ;
        MultiplyMatrix(transformMatrixPtr, matrixBuffer, matrixBuffer);
        SetRotMatrix(matrixBuffer);
        SetTransMatrix(matrixBuffer);
        RefreshGlobalTransformState();
        StoreDeferredDrawArgs(centerData, (char *)centerData + 8, (char *)centerData + 0x10);
        ApplyDeferredDrawArgs();
        vertRefsPtr->vertex[0] = (Vec3sPacked *)(meshOrigin + quadPointer[1].flags);
        vertRefsPtr->vertex[1] = (Vec3sPacked *)(meshOrigin + quadPointer[1].vertex1);
        vertRefsPtr->vertex[2] = (Vec3sPacked *)(meshOrigin + quadPointer[1].vertex2);
        vertRefsPtr->vertex[3] = (Vec3sPacked *)(meshOrigin + quadPointer[1].vertex3);
        Gfx_PsxStoreClearFlag(capFlags);
        if ((capFlags[0] & 0x60000) == 0) {
            SetPendingResourceHandle((GfxPsxShortVertexSlot *)((int)centerData + 0x18));
            ApplyPendingResourceHandle();
            Gfx_ReadTransformOrderingDepth2(&bytesOut);
            workPrim->tag = 0x9000000;
            workPrim->colorWord = quadPointer->colorWord;
            workPrim->uvWord0 = quadPointer->uvWord0;
            workPrim->uvWord1 = quadPointer->uvWord1;
            workPrim->offsetC = quadPointer->offsetC;
            workPrim->texturePage = tpageWord;
            if (g_BattleUiScalingMode != 2) {
                workPrim->texU0 >>= 1;
                workPrim->texV0 >>= 1;
                workPrim->texU1 >>= 1;
                workPrim->texV1 >>= 1;
                workPrim->texU2 >>= 1;
                workPrim->texV2 >>= 1;
                workPrim->texU3 >>= 1;
                workPrim->texV3 >>= 1;
            }
            colorVal = quadPointer->offsetD & 0xFF;
            colorVal = colorVal << 0x10 | colorVal << 8 | colorVal;
            if (fragment->angle < 0x800) {
                workPrim->color = colorVal | 0x2C000000;
            } else {
                Gfx_ShadePsxVertexColor((CVECTOR *)&colorVal, fragment->angle, &workPrim->colorRgb);
                workPrim->colorRgb.cd = 0x2E;
            }
            Gfx_DrawPsxPrimitive(workPrim);
        }
        quadPointer++;
        fragment++;
    }
    return (int)workPrim;
}

/*
 * Spawns directed rock debris sprites along impact normals for Titan.
 */
// FUNCTION: FF7 0x0059f2e8
void __cdecl BattleFx_SummonTitanSpawnDirectedSpritesTask(void)
{
    BattleFxRingGridPoint *gridPointPtr;
    BattleFxPosition3s *position;
    BattleFxEnergyOrbTrailModel *taskSlot;
    int bits;
    int j;
    Vec3sPacked *localPoint;
    int pointCnt;
    struct BattleFxTitanSpriteBurstTask *matrix;
    int tablePtr;
    BattleFxTitanDirectedSprite *pSprite;

    taskSlot = (BattleFxEnergyOrbTrailModel *)BATTLE_CURRENT_TASK_SLOT;
    if (g_BattleIsPaused != 0) {
        return;
    }
    matrix = (struct BattleFxTitanSpriteBurstTask *)Gfx_GetPsxScratchpadPtr(0);
    position = (BattleFxPosition3s *)((char *)matrix + 0x1E);
    localPoint = (Vec3sPacked *)((int)position + 0x10);
    tablePtr = (int)g_BattleSummonTitanMeshSource5.vertices;
    pointCnt = g_BattleSummonTitanMeshSource5.vertexBytes / 8;
    RotMatrix(&g_BattleSummonTitanRotAngles1, matrix);
    matrix->normalX = taskSlot->posX + 0;
    matrix->normalY = taskSlot->posY + 0;
    matrix->normalZ = taskSlot->posZ + 0;
    MultiplyMatrix(&g_BattleSummonTitanBasisMatrix, matrix, matrix);
    ScaleMatrix(matrix, &g_BattleSummonTitanRotStep1);
    SetRotMatrix(matrix);
    SetTransMatrix(matrix);
    for (j = 0; j < 10; j++) {
        pSprite = (BattleFxTitanDirectedSprite *)BATTLE_NEW_TASK_SLOT(BattleFx_SummonTitanDirectedSpriteTask);
        gridPointPtr = (BattleFxRingGridPoint *)(tablePtr + rand() % pointCnt * 8);
        localPoint->vx = gridPointPtr->posX + rand() % 600 + -300;
        localPoint->vy = 0;
        localPoint->vz = gridPointPtr->posZ + rand() % 600 + -300;
        if (g_BattleSummonTitanStageRotation.angleY == 0) {
            pSprite->velocityX = localPoint->vx;
            pSprite->velocityY = 0;
            pSprite->velocityZ = -localPoint->vz;
        } else {
            pSprite->velocityX = -localPoint->vx;
            pSprite->velocityY = 0;
            pSprite->velocityZ = localPoint->vz;
        }
        RotTransPoint((void *)localPoint, (int *)position, &bits);
        pSprite->posX = position->posX;
        pSprite->posY = position->posY;
        pSprite->posZ = position->posZ;
        pSprite->scale = rand() % 0x2800 + 0x2800;
        pSprite->angleX = -(rand() % 0x200 + 0x200);
    }
    (taskSlot->frameCount)++;
    if (taskSlot->frameCount >= 6) {
        taskSlot->ownerSlot = BATTLE_TASK_FREE;
    }
}

/*
 * Updates physics and renders directed rock debris sprite for Titan.
 */
// FUNCTION: FF7 0x0059f555
void __cdecl BattleFx_SummonTitanDirectedSpriteTask(void)
{
    PsxMatrix *rotMatrix;
    PsxMatrix *mtx;
    BattleFxTitanSpriteRecord *taskPtr;
    BattleFxScaleHistoryRing *scaleHistory;

    taskPtr = (BattleFxTitanSpriteRecord *)BATTLE_CURRENT_TASK_SLOT;
    g_BattleSummonTitanModelReq2.spriteAnimTable = Gfx_ModelTableGetLoadedRecord(2, g_pBattleSummonTitanModelTable);
    g_BattleSummonTitanModelReq2.spriteScene = Gfx_ModelTableGetSpriteObject(2, g_pBattleSummonTitanModelTable);
    mtx = (PsxMatrix *)Gfx_GetPsxScratchpadPtr(0);
    rotMatrix = (PsxMatrix *)((int)mtx + 0x1E);
    scaleHistory = (BattleFxScaleHistoryRing *)((int)rotMatrix + 0x1E);
    Gte_BuildLookBasisFromDirection(taskPtr->velocity, mtx->m[0]);
    g_BattleSummonTitanOffsetZ = taskPtr->offsetZ;
    RotMatrix((SVECTOR *)&g_BattleSummonTitanOffsetZ, rotMatrix);
    ConcatMatrixIntoFirst(mtx, rotMatrix);
    mtx->t[0] = taskPtr->posX;
    mtx->t[1] = taskPtr->posY;
    mtx->t[2] = taskPtr->posZ;
    MultiplyMatrix(&g_BattleCameraTransform, mtx, mtx);
    Gte_OrthonormaliseFromYAxis((BattleOrthoMatrix *)mtx);
    scaleHistory->historyNewest = taskPtr->historyNewest;
    scaleHistory->historyMiddle = scaleHistory->historyNewest;
    scaleHistory->historyOldest = scaleHistory->historyMiddle;
    ScaleMatrix(mtx, scaleHistory);
    SetRotMatrix(mtx);
    SetTransMatrix(mtx);
    g_BattleSummonTitanModelColor1.spriteIndex = taskPtr->frameCount;
    g_BattleOverlayDrawListHead = BattleFx_SubmitSpriteDraw(&g_BattleSummonTitanModelReq2.spriteAnimTable, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleOverlayDrawListHead);
    if (g_BattleIsPaused == 0) {
        (taskPtr->frameCount)++;
        if (g_BattleSummonTitanModelReq2.spriteAnimTable != 0 && taskPtr->frameCount >= *(int *)((char *)*(int *)g_BattleSummonTitanModelReq2.spriteAnimTable + 4)) {
            taskPtr->ownerSlot = BATTLE_TASK_FREE;
        }
    }
}

/*
 * Updates bouncing trajectory and rendering for Titan rock debris.
 */
// FUNCTION: FF7 0x0059f707
void __cdecl BattleFx_SummonTitanBouncingDebrisTask(void)
{
    BattleFxScaleHistoryRing *scaleHistoryPtr;
    int frameCount;
    BattleFxTitanDebris *task;
    struct BattleFxShardTransformBatch *matrix;
    BattleFxEulerAngles16 *rotation;

    task = (BattleFxTitanDebris *)BATTLE_CURRENT_TASK_SLOT;
    rotation = (BattleFxEulerAngles16 *)Gfx_GetPsxScratchpadPtr(0);
    matrix = (struct BattleFxShardTransformBatch *)((int)rotation + 8);
    scaleHistoryPtr = (BattleFxScaleHistoryRing *)((char *)matrix + 0x1E);
    if (g_BattleIsPaused == 0) {
        task->angleX += task->spinX;
        task->angleY += task->spinY;
        task->angleZ += task->spinZ;
        task->posX += task->velX;
        task->posY += task->velY;
        if (task->posY > 0) {
            task->posY = -task->posY;
            task->velY = -task->velY >> 2;
        }
        task->velY += 20;
    }
    frameCount = task->frame;
    if (frameCount < 10) {
        g_BattleSummonTitanSpriteReq1.flags = 0x80;
        g_BattleSummonTitanSpriteReq1.progress = 0;
        Gfx_SetPsxPrimQuadState(9, 4, (GfxPsxSpriteQuadState *)Battle3d_GetOffscreenRenderObject(g_BattleSummonTitanCameraTrackTerm1));
        Gfx_SetPsxPrimQuadState(0xB, 4, (GfxPsxSpriteQuadState *)Battle3d_GetOffscreenRenderObject(g_BattleSummonTitanCameraTrackTerm2));
    } else {
        frameCount -= 10;
        if (frameCount < 5) {
            g_BattleSummonTitanSpriteReq1.flags = 0x88;
            g_BattleSummonTitanSpriteReq1.progress = (frameCount << 11) / 5 + 0x800;
            Gfx_SetPsxPrimQuadState(9, 1, (GfxPsxSpriteQuadState *)Battle3d_GetOffscreenRenderObject(g_BattleSummonTitanCameraTrackTerm3));
            Gfx_SetPsxPrimQuadState(0xB, 1, (GfxPsxSpriteQuadState *)Battle3d_GetOffscreenRenderObject(g_BattleSummonTitanCameraTrackTerm4));
        } else {
            task->ownerSlot = BATTLE_TASK_FREE;
            return;
        }
    }
    rotation->angleX = *(unsigned char *)&task->angleX << 4;
    rotation->angleY = *(unsigned char *)&task->angleY << 4;
    rotation->angleZ = *(unsigned char *)&task->angleZ << 4;
    RotMatrix((SVECTOR *)rotation, matrix);
    scaleHistoryPtr->historyNewest = task->historyNewest;
    scaleHistoryPtr->historyMiddle = scaleHistoryPtr->historyNewest;
    scaleHistoryPtr->historyOldest = scaleHistoryPtr->historyMiddle;
    ScaleMatrix(matrix, scaleHistoryPtr);
    matrix->posX = task->posX;
    matrix->posY = task->posY;
    matrix->posZ = task->posZ;
    MultiplyMatrix(&g_BattleCameraTransform, matrix, matrix);
    SetRotMatrix(matrix);
    SetTransMatrix(matrix);
    SetDrawColorRGB(0, 0, 0);
    RefreshGlobalTransformState();
    g_BattleOverlayDrawListHead = BattleFx_SummonTitanDrawPsxMesh((BattleFxTitanMeshInstance *)&g_BattleSummonTitanSpriteReq1, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleOverlayDrawListHead);
    if (g_BattleIsPaused == 0) {
        (task->frame)++;
    }
}

/*
 * Rotates affected battle actor world positions during Titan stage tilt.
 */
// FUNCTION: FF7 0x0059f9e8
void __cdecl BattleFx_SummonTitanRotateSelectedActorPositions(GfxRotationAngles2 *rotVec, int tiltStep)
{
    Vec3sPacked *vecPtr;
    int slot;
    PsxMatrix *rotBuffer;
    PsxMatrix *secondMtx;

    rotBuffer = (PsxMatrix *)Gfx_GetPsxScratchpadPtr(0xC0);
    secondMtx = (PsxMatrix *)((int)rotBuffer + 0x1E);
    vecPtr = (Vec3sPacked *)((int)secondMtx + 0x1E);
    TransposeMatrix(&g_BattleSummonTitanBasisMatrix, rotBuffer);
    RotMatrix((SVECTOR *)rotVec, secondMtx);
    for (slot = 4; slot < 10; slot++) {
        if ((g_BattleSummonTitanTiltActorMask & 1 << slot) != 0) {
            vecPtr->vx = g_BattleSummonTitanActorPositions[slot].posX - g_BattleSummonTitanBasisMatrix.t[0];
            vecPtr->vy = g_BattleSummonTitanActorPositions[slot].posY - g_BattleSummonTitanBasisMatrix.t[1];
            vecPtr->vz = g_BattleSummonTitanActorPositions[slot].posZ - g_BattleSummonTitanBasisMatrix.t[2];
            TransformVectorToInt16(rotBuffer, (void *)vecPtr, (void *)vecPtr);
            vecPtr->vz += (short)(tiltStep * 100 - 5000);
            if (vecPtr->vz < 0) {
                TransformVectorToInt16(secondMtx, (void *)vecPtr, (void *)vecPtr);
                vecPtr->vz += 5000;
                TransformVectorToInt16(&g_BattleSummonTitanBasisMatrix, (void *)vecPtr, (void *)vecPtr);
                g_BattleActorRecords[slot].posX = vecPtr->vx + g_BattleSummonTitanBasisMatrix.t[0];
                g_BattleActorRecords[slot].posY = vecPtr->vy + g_BattleSummonTitanBasisMatrix.t[1];
                g_BattleActorRecords[slot].posZ = vecPtr->vz + g_BattleSummonTitanBasisMatrix.t[2];
            }
            g_BattleActorRecords[slot].rotX = -rotVec->angleX;
        }
    }
}

/*
 * Spawns table-driven point spark sprites for Titan impact.
 */
// FUNCTION: FF7 0x0059fba0
void __cdecl BattleFx_SummonTitanSpawnTablePointSpritesTask(void)
{
    int pointCount;
    BattleFxPosition3s *position;
    int meshPoints;
    int flagsAddress;
    BattleFxSummonTitanPointSpriteTask *taskSlot;
    int i;
    PsxMatrix *matrix;
    BattleFxSummonTitanScatterSprite *pSprite;

    taskSlot = (BattleFxSummonTitanPointSpriteTask *)BATTLE_CURRENT_TASK_SLOT;
    matrix = (PsxMatrix *)Gfx_GetPsxScratchpadPtr(0);
    position = (BattleFxPosition3s *)((int)matrix + 0x1E);
    flagsAddress = (int)position + 0x10;
    pointCount = g_BattleSummonTitanMeshSource5.vertexBytes / 8;
    meshPoints = (int)g_BattleSummonTitanMeshSource5.vertices;
    g_BattleSummonTitanTransformMatrix1.t[0] = taskSlot->posX;
    g_BattleSummonTitanTransformMatrix1.t[1] = taskSlot->posY;
    g_BattleSummonTitanTransformMatrix1.t[2] = taskSlot->posZ;
    MultiplyMatrix(&g_BattleSummonTitanBasisMatrix, &g_BattleSummonTitanScaleRate1, matrix);
    SetRotMatrix(matrix);
    SetTransMatrix(matrix);
    for (i = 0; i < 30; i++) {
        pSprite = (BattleFxSummonTitanScatterSprite *)BATTLE_NEW_TASK_SLOT(BattleFx_SummonTitanBillboardSpriteTask);
        RotTransPoint((void *)(meshPoints + rand() % pointCount * 8), (int *)position, (void *)flagsAddress);
        pSprite->posX = position->posX;
        pSprite->posY = position->posY;
        pSprite->posZ = position->posZ;
        pSprite->lifetime = rand() % 4096 + 8192;
    }
    taskSlot->stage = 0xFFFF;
}

/*
 * Initializes fragment velocities from surface normals for Titan mesh.
 */
// FUNCTION: FF7 0x0059fcf4
void __cdecl BattleFx_SummonTitanInitFragmentVelocitiesFromNormals(void)
{
    int targetTable;
    Vec3sPacked *pointBPtr;
    Vec3sPacked *cornerA;
    BattleFxTitanFragmentOffsets *faceOffsets;
    int spareValue; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    int faceCount;
    Vec3sPacked *pPointC;
    int faceIdx;
    BattleFxFragmentNormalScratch *normalScratch;
    BattleSummonTitanFragment *fragment;

    normalScratch = (BattleFxFragmentNormalScratch *)Gfx_GetPsxScratchpadPtr(0);
    targetTable = (int)&g_BattleSummonTitanTargetVertexTable;
    faceOffsets = (BattleFxTitanFragmentOffsets *)((g_BattleSummonTitanMeshSource1.vertexBytes / 4) * 4 + (int)g_BattleSummonTitanMeshSource1.vertices);
    fragment = g_BattleSummonTitanFragments;
    faceCount = faceOffsets->vertexPOffset;
    faceOffsets = (BattleFxTitanFragmentOffsets *)((char *)faceOffsets + 4);
    for (faceIdx = 0; faceIdx < faceCount; faceIdx++) {
        fragment->offsetZ = 0;
        fragment->offsetY = 0;
        fragment->offsetX = 0;
        cornerA = (Vec3sPacked *)(targetTable + faceOffsets->vertexPOffset);
        pointBPtr = (Vec3sPacked *)(targetTable + faceOffsets->vertexQOffset);
        pPointC = (Vec3sPacked *)(targetTable + faceOffsets->vertexSOffset);
        normalScratch->edgeAX = pointBPtr->vx - cornerA->vx;
        normalScratch->edgeAY = pointBPtr->vy - cornerA->vy;
        normalScratch->edgeAZ = pointBPtr->vz - cornerA->vz;
        normalScratch->edgeBX = pPointC->vx - pointBPtr->vx;
        normalScratch->edgeBY = pPointC->vy - pointBPtr->vy;
        normalScratch->edgeBZ = pPointC->vz - pointBPtr->vz;
        CrossProductInt((struct VECTOR *)normalScratch, (VECTOR *)((int)normalScratch + 0x10), (char *)normalScratch + 0x20);
        while (normalScratch->crossX < -16384 || (normalScratch->crossX > 16384 || (normalScratch->crossY < -16384 || (normalScratch->crossY > 16384 || (normalScratch->crossZ < -16384 || normalScratch->crossZ > 16384))))) {
            normalScratch->crossX >>= 1;
            normalScratch->crossY >>= 1;
            normalScratch->crossZ >>= 1;
        }
        NormalizeVectorFixed((char *)normalScratch + 0x20, (char *)normalScratch + 0x20);
        fragment->velocityX = -normalScratch->crossX * 0xC8 >> 12;
        fragment->velocityY = -normalScratch->crossY * 0xC8 >> 12;
        fragment->velocityZ = -normalScratch->crossZ * 0xC8 >> 12;
        fragment->shade = 0;
        fragment->rotZ = 0;
        fragment->rotY = 0;
        fragment->rotX = 0;
        fragment->spinX = rand() & 0xFF;
        fragment->spinY = rand() & 0xFF;
        fragment->spinZ = rand() & 0xFF;
        fragment++;
        faceOffsets = (BattleFxTitanFragmentOffsets *)((char *)faceOffsets + 0x10);
    }
}

/*
 * Initializes fragment velocities from vertex XZ positions for Titan mesh.
 */
// FUNCTION: FF7 0x0059ff80
void __cdecl BattleFx_SummonTitanInitFragmentVelocitiesFromVertexXZ(void)
{
    BattleFxSummonTitanVertexVelocity *vertexVelocityPtr;
    int tableBase;
    int cursor;
    int entryCnt;
    int entryIndex;
    BattleTitanFragmentVertex *fragment;

    tableBase = (int)g_BattleSummonTitanMeshSource3.vertices;
    cursor = tableBase + g_BattleSummonTitanMeshSource3.vertexBytes;
    fragment = g_BattleSummonTitanRotatingFragmentVertexBuffer;
    entryCnt = *(short *)cursor;
    cursor += 4;
    for (entryIndex = 0; entryIndex < entryCnt; entryIndex++) {
        vertexVelocityPtr = (BattleFxSummonTitanVertexVelocity *)(tableBase + *(short *)cursor);
        fragment->posZ = 0;
        fragment->posY = 0;
        fragment->posX = 0;
        fragment->velocityX = vertexVelocityPtr->velocityX >> 5;
        fragment->velocityY = rand() % 190 + 10;
        fragment->velocityZ = vertexVelocityPtr->velocityZ >> 5;
        fragment->rotationZ = 0;
        fragment->rotationY = 0;
        fragment->rotationX = 0;
        fragment->rotationSpeedX = rand() & 0xFF;
        fragment->rotationSpeedY = rand() & 0xFF;
        fragment->rotationSpeedZ = rand() & 0xFF;
        fragment->angle = 0;
        fragment++;
        cursor += 0x10;
    }
    entryCnt = *(short *)cursor;
    cursor += 4;
    for (entryIndex = 0; entryIndex < entryCnt; entryIndex++) {
        vertexVelocityPtr = (BattleFxSummonTitanVertexVelocity *)(tableBase + *(short *)cursor);
        fragment->posZ = 0;
        fragment->posY = 0;
        fragment->posX = 0;
        fragment->velocityX = vertexVelocityPtr->velocityX >> 4;
        fragment->velocityY = rand() % 190 + 10;
        fragment->velocityZ = vertexVelocityPtr->velocityZ >> 4;
        fragment->rotationZ = 0;
        fragment->rotationY = 0;
        fragment->rotationX = 0;
        fragment->rotationSpeedX = rand() & 0xFF;
        fragment->rotationSpeedY = rand() & 0xFF;
        fragment->rotationSpeedZ = rand() & 0xFF;
        fragment->angle = 0;
        fragment++;
        cursor += 0x14;
    }
}
} /* extern "C" */
