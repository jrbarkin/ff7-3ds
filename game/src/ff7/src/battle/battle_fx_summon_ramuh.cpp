// src/ff7/src/battle/battle_fx_summon_ramuh.cpp
// Original: unknown (no retail __FILE__ path names this TU)
// Contents: Battle effect for the Ramuh summon: loads its resources, runs the camera script and
//   timeline, and draws lightning sprites, billboards, morphing and tumbling meshes, and camera
//   shake.

/* C++ TU (retail .cpp); extern "C" keeps C symbol linkage. */
#include "lib/enums/sound.h"
#include "ff7/battle_tasks.h"
#include "ff7/types/battle.h"
#include "lib/types/graphics.h"
#include "lib/codegen.h"
#include "ff7/types/battle_summon.h"
#include "ff7/api/battle.h"
#include "lib/api/graphics.h"
#include "ff7/api/menu.h"
#include "ff7/enums/battle.h"
#include <stdlib.h>
#include "ff7/camera_script.h"
#include <string.h>
#include "lib/api/sound.h"
extern "C" {

// clang-format off
struct BattleOrthoMatrix;
struct BattleFxRamuhPsxSpriteHeader;
struct GfxPsxShortVertexSlot;
struct GfxPsxSpriteQuadState;
struct BattleFxModelDraw;
struct BattleFxProceduralMesh;
// GLOBAL: FF7 0x008c05b8
unsigned char g_BattleSummonRamuhSoundData[80] EXE_DATA;
// clang-format on
// GLOBAL: FF7 0x008c0608
unsigned int g_BattleSummonRamuhSoundGroups[6] = {(unsigned int)&g_BattleSummonRamuhSoundData, (unsigned int)((char *)&g_BattleSummonRamuhSoundData + 16), (unsigned int)((char *)&g_BattleSummonRamuhSoundData + 32), (unsigned int)((char *)&g_BattleSummonRamuhSoundData + 48), (unsigned int)((char *)&g_BattleSummonRamuhSoundData + 64), 0x00000000};
// clang-format off
// GLOBAL: FF7 0x008c0620
unsigned char g_BattleFxSummonRamuhDataPool[184] EXE_DATA;
// GLOBAL: FF7 0x008c06d8
unsigned char g_BattleSummonRamuhSpriteColor1[4] = {0x23, 0x20, 0x00, 0x00};
unsigned char g_rawData_008c06dc[4] = {0x04, 0x00, 0x00, 0x00};
// GLOBAL: FF7 0x008c06e0
unsigned char g_rawData_008c06e0[96] EXE_DATA;
// GLOBAL: FF7 0x008c0740
unsigned char g_BattleSummonRamuhSpriteColor2[4] = {0x23, 0x20, 0x00, 0x00};
unsigned char g_rawData_008c0744[4] = {0x04, 0x00, 0x00, 0x00};
// GLOBAL: FF7 0x008c0748
unsigned char g_BattleSummonRamuhResourceDefs[104] EXE_DATA;
// GLOBAL: FF7 0x008c07b0
unsigned char g_rawData_008c07b0[684] EXE_DATA;
// GLOBAL: FF7 0x008c0a60
struct BattleSummonRamuhMeshSource1 g_BattleSummonRamuhMeshSource1 EXE_DATA;
// clang-format on
// GLOBAL: FF7 0x008c1f88
unsigned char g_BattleSummonRamuhMeshSource2[5412] EXE_DATA;
// clang-format off
// GLOBAL: FF7 0x008c34b0
unsigned char g_BattleSummonRamuhMeshSource3[1086] EXE_DATA;
// GLOBAL: FF7 0x008c38f0
unsigned char g_BattleFxSummonRamuhDataPool2[1084] EXE_DATA;
// clang-format off
unsigned char g_rawData_008c3d2c[4] = {0x48, 0xfe, 0x00, 0x00};
// GLOBAL: FF7 0x008c3d30
unsigned char g_BattleSummonRamuhMeshSource4[1086] EXE_DATA;
// GLOBAL: FF7 0x008c4170
unsigned char g_BattleSummonRamuhMeshSource5[1086] EXE_DATA;
// clang-format on
// GLOBAL: FF7 0x008c45b0
unsigned int g_BattleSummonRamuhResourceFileList[90] EXE_DATA = {0, (unsigned int)"LAMU00.TIM", 0x00000000, 0x00000000, 0x00000000, 0, (unsigned int)"LAMU00.TIM", 0x00000000, 0x00000000, 0x00000000, 0, (unsigned int)"STONE_1.RSD", 0x00000000, 0x00000000, 0x00000000, 0, (unsigned int)"STONE_1.RSD", 0x00000000, 0x00000000, 0x00000000, 0, (unsigned int)"STONE_2.RSD", 0x00000000, 0x00000000, 0x00000000, 0, (unsigned int)"LAMU01.TIM", (unsigned int)"SMOKE_1.SPT", 0x00000000, 0x00000000, 0, (unsigned int)"LAMU02.TIM", 0x00000000, 0x00000000, 0x00000000, 0, (unsigned int)"LAMU02.TIM", 0x00000000, 0x00000000, 0x00000000, 0, (unsigned int)"LAMU03.TIM", 0x00000000, 0x00000000, 0x00000000, 0, (unsigned int)"LAMU03.TIM", 0x00000000, 0x00000000, 0x00000000, 0, (unsigned int)"LAMU00.TIM", (unsigned int)"HOUDEN_2.SPT", 0x00000000, 0x00000000, 0, (unsigned int)"LAMU00.TIM", 0x00000000, 0x00000000, 0x00000000, 0, (unsigned int)"LAMU00.TIM", 0x00000000, 0x00000000, 0x00000000, 0, 0x00000000, (unsigned int)"JO_C04.SPT", 0x00000000, 0x00000000, 0, (unsigned int)"ROCK.TIM", 0x00000000, 0x00000000, 0x00000000, 0, (unsigned int)"ROCK.TIM", 0x00000000, 0x00000000, 0x00000000, 0, (unsigned int)"ROCK.TIM", 0x00000000, 0x00000000, 0x00000000, 0, (unsigned int)"ROCK.TIM", 0x00000000, 0x00000000, 0x00000000};
// GLOBAL: FF7 0x008c4718
BattleFxEulerAngles16 *g_pBattleSummonRamuhOrigin = (struct BattleFxEulerAngles16 *)9177916;
// clang-format off
// GLOBAL: FF7 0x008c4720
struct BattleSummonRamuhRotXYZ g_BattleSummonRamuhRotXYZ EXE_DATA;
// GLOBAL: FF7 0x008c4728
char g_BattleSummonRamuhCameraScript1[4] = {0x41, 0x00, 0x20, 0xd1};
unsigned char g_rawData_008c472c[4] = {0x18, 0xfc, 0x88, 0x13};
// GLOBAL: FF7 0x008c4730
unsigned char g_rawData_008c4730[192] EXE_DATA;
// GLOBAL: FF7 0x008c47f0
char g_BattleSummonRamuhCameraScript2[4] = {0x41, 0x00, 0xf0, 0xd8};
unsigned char g_rawData_008c47f4[4] = {0x0c, 0xfe, 0xb8, 0x0b};
// GLOBAL: FF7 0x008c47f8
unsigned char g_rawData_008c47f8[224] EXE_DATA;
// GLOBAL: FF7 0x008c48d8
struct BattleSummonRamuhSpriteReq1 g_BattleSummonRamuhSpriteReq1 EXE_DATA;
// GLOBAL: FF7 0x008c48f0
int g_BattleSummonRamuhRotAngles1[3] EXE_DATA = {
    (int)((char *)&g_BattleFxSummonRamuhDataPool + 0x0), 0, 0x0
};
// GLOBAL: FF7 0x008c4900
struct BattleSummonRamuhTransformMatrix1 g_BattleSummonRamuhTransformMatrix1 EXE_DATA;
// GLOBAL: FF7 0x008c4928
int g_BattleSummonRamuhRotAngles2[3] EXE_DATA = {
    0, 0x0, (int)((char *)&(g_BattleSummonRamuhMeshSource1.polygonOffset) + 0x0)
};
unsigned char g_rawData_008c4934[4] = {0x80, 0x00, 0x00, 0x00};
// GLOBAL: FF7 0x008c4938
short g_BattleSummonRamuhModelReq1[8] EXE_DATA;
// GLOBAL: FF7 0x008c4948
int g_BattleSummonRamuhModelIndices1[7] EXE_DATA = {
    0, 0x0, 0, 0x0, 0x0, 0x0,
    (int)((char *)&g_BattleSummonRamuhMeshSource3 + 0x0)
};
int g_BattleSummonRamuhModelIndices1HeadPtr[1] = {
    (int)((char *)&g_BattleFxSummonRamuhDataPool2 + 0x0)
};
int g_BattleSummonRamuhModelIndices1DataTail[2] = {
    (int)((char *)&g_BattleSummonRamuhMeshSource4 + 0x0), (int)((char *)&g_BattleSummonRamuhMeshSource5 + 0x0)
};
// clang-format on
/* The Ramuh lightning sprites: the frame counts of the eight mesh-morph steps, the flash sprite the expanding-sprite
 * task draws (recordCount picks its animation frame), the bolt sprite the scaled billboard task
 * draws (its block pointer alternates between two sprite sets, its colour fades out and
 * recordCount picks the frame), then the first words of the spark quad request, which runs on
 * into the globals that follow. */
typedef struct {
    short morphStepFrames[8];
    BattleFxRamuhPsxSpriteHeader flash;
    short pad_1C[2];
    BattleFxRamuhPsxSpriteHeader bolt;
    short pad_2C[2];
    short sparkOffsetX;
    short sparkOffsetY;
} BattleSummonRamuhSpriteFrameTable;
// GLOBAL: FF7 0x008c4970
BattleSummonRamuhSpriteFrameTable g_BattleSummonRamuhSpriteFrameTable EXE_DATA;
// clang-format off
unsigned char g_rawData_008c49a4[4] = {0x00, 0x00, 0x1f, 0x1f};
/* The tail of the spark quad request that starts at g_BattleSummonRamuhSpriteFrameTable.sparkOffsetX,
 * then the first four elements of the bolt's matrix, which ends in g_BattleSummonRamuhSpriteTransform1. */
typedef struct {
    unsigned char colorRGB[3];
    unsigned char code;
    short flags;
    short cellWord;
    int quadState;
    unsigned char pad_0C[0x4];
    short matrixHead[4];
} BattleSummonRamuhSparkQuadTail;
// GLOBAL: FF7 0x008c49a8
BattleSummonRamuhSparkQuadTail g_BattleSummonRamuhSparkQuadTail EXE_DATA;
// GLOBAL: FF7 0x008c49c0
struct BattleSummonRamuhSpriteTransform1 g_BattleSummonRamuhSpriteTransform1 EXE_DATA;
// clang-format off
// GLOBAL: FF7 0x008c49e0
struct BattleSummonRamuhSpriteColor4 g_BattleSummonRamuhSpriteColor4 EXE_DATA;
/* The tail of the angled-sprite draw request that starts at g_BattleSummonRamuhSpriteColor4.frameTable:
 * colour, animation frame and the sprite's scale-and-position matrix. */
typedef struct {
    unsigned char colorRGB[3];
    unsigned char code;
    short frameIndex;
    unsigned char pad_06[0x2];
    PsxMatrix matrix;
    unsigned char pad_26[0x2];
} BattleSummonRamuhAngledSpriteRequest;
// GLOBAL: FF7 0x008c49f0
BattleSummonRamuhAngledSpriteRequest g_BattleSummonRamuhAngledSpriteRequest EXE_DATA;
// GLOBAL: FF7 0x008c4a18
unsigned char g_BattleSummonRamuhModelDrawReq2[8] EXE_DATA;
// clang-format on
// The camera-script operand table of the Ramuh summon: a negative operand p makes
// BattleFx_RamuhReadCameraScriptOperand read entry -p - 1 (the code addresses it 2 bytes before
// its head).
// GLOBAL: FF7 0x00bcc7a0
short g_BattleSummonRamuhActorPosOffsets[12] = {0};
// GLOBAL: FF7 0x00bcc7b8
BattleFxOffsetTriMeshDesc g_BattleSummonRamuhBasisMatrix = {0};
// GLOBAL: FF7 0x00bcc7d8
struct BattleSummonRamuhSavedActor g_BattleSummonRamuhSavedActorBitmasks = {0};
// GLOBAL: FF7 0x00bcc800
int g_BattleSummonRamuhActorIdx = 0;
unsigned char g_bssPad_00bcc804[4] = {0};
// GLOBAL: FF7 0x00bcc808
Int64Pair g_BattleSummonRamuhActorPositions[10] = {0};
// GLOBAL: FF7 0x00bcc858
unsigned char g_BattleSummonRamuhActorShakeDeltas[4] = {0};
unsigned char g_bssPad_00bcc85c[4] = {0};
unsigned char g_bssPad_00bcc860[1080] = {0};
// GLOBAL: FF7 0x00bccc98
BattleFxCameraOrbitState *g_pBattleSummonRamuhCameraTrack = 0;
// GLOBAL: FF7 0x00bccc9c
BattleFxCameraOrbitState *g_pBattleSummonRamuhCameraOther = 0;
// GLOBAL: FF7 0x00bccca0
struct BattleSummonRamuhCameraSlot g_BattleSummonRamuhMeshDeltaBuffer = {0};
// GLOBAL: FF7 0x00bcccc8
struct GfxTableCursor *g_BattleSummonRamuhLoadedRes = 0;
unsigned char g_bssPad_00bccccc[4] = {0};
// GLOBAL: FF7 0x00bcccd0
struct BattleSummonRamuhParticleColor g_BattleSummonRamuhParticleColor = {0};
// GLOBAL: FF7 0x00bcccd4
short g_BattleSummonRamuhEffectScale = 0;
// GLOBAL: FF7 0x00bcccd8
BattleFxRamuhCameraShakeSlot *g_BattleSummonRamuhTargetMask = 0;
// GLOBAL: FF7 0x00bcccdc
BattleFxSummonRamuhActorShake *g_BattleSummonRamuhDrawListHandle = 0;
// clang-format on

#pragma intrinsic(abs)

#pragma intrinsic(memset)
#pragma intrinsic(memcpy)

// clang-format off
#define g_BattleSummonRamuhFourFrameIndex (*(short *)((char *)&g_BattleSummonRamuhRotAngles1 + 8))
// clang-format on


// clang-format off
// clang-format on

/*
 * Loads resources and registers sound groups for Ramuh summon.
 */
// FUNCTION: FF7 0x00596f50
void __cdecl BattleFx_SummonLoadResRamuh(void)
{
    char pathOut[200];
    GfxModelTableBank *param;
    GfxResourceRequest record;
    int resultType;
    GfxResourceRequest *request;
    int resultList;

    if (g_pBattle3dScene != 0 && g_BattleSummonRamuhLoadedRes == 0) {
        resultType = 0x12;
        resultList = (int)&g_BattleSummonRamuhResourceFileList;
        param = (GfxModelTableBank *)(g_pBattle3dScene->modelTableBank);
        request = &record;
        Gfx_InitResourceRequest(request);
        request->groupTag = 0;
        // STRING: FF7 0x008c4b14
        request->resourcePath = BattleFx_BuildResourcePath("SUMMON/LAMU", pathOut);
        Gfx_LoadModelTableIfAbsent(resultType, resultList, request, &g_BattleSummonRamuhLoadedRes, param);
        SfxRegisterSoundGroups((struct SoundGroup **)&g_BattleSummonRamuhSoundGroups);
    }
}

/*
 * Entry point for Ramuh summon effect.
 */
// FUNCTION: FF7 0x00596ff1
int __cdecl BattleFx_SummonEnterRamuh(int targetMask, int actorIdx)
{
    memcpy((void *)&(g_BattleSummonRamuhMeshSource1.polygonOffset), (void *)&g_BattleSummonRamuhMeshSource2, 5412);
    g_pBattleSummonRamuhOrigin = (struct BattleFxEulerAngles16 *)&g_BattleSummonRamuhMeshSource1.cameraScriptData;
    g_BattleSummonRamuhEffectScale = 0;
    g_BattleSummonRamuhParticleColor.effectScale = g_BattleSummonRamuhEffectScale;
    (g_BattleSummonRamuhParticleColor.particleFacing) = g_BattleSummonRamuhParticleColor.effectScale;
    g_BattleSummonRamuhRotXYZ.z = 0;
    (g_BattleSummonRamuhRotXYZ.angleX) = g_BattleSummonRamuhRotXYZ.z;
    g_BattleSummonRamuhRotXYZ.y = 0xE69C;
    BattleFx_SummonLoadResRamuh();
    BattleFx_SummonBeginRamuh(targetMask, actorIdx);
    return 0;
}

/*
 * Initializes Ramuh summon sequence and schedules timeline task.
 */
// FUNCTION: FF7 0x0059706f
void __cdecl BattleFx_SummonBeginRamuh(int targetMask, int actorIdx)
{
    int i;
    Vec3sPacked *centroid;

    centroid = (Vec3sPacked *)Gfx_GetPsxScratchpadPtr(0);
    g_BattleSummonRamuhBasisMatrix.transY = 0;
    g_BattleSummonRamuhBasisMatrix.transX = g_BattleSummonRamuhBasisMatrix.transY;
    Battle_GetActorMaskCentroid(g_BattleSummonRamuhActorIdx = targetMask, (short *)centroid);
    if (centroid->vz < g_BattleActorRecords[actorIdx].posZ) {
        g_BattleSummonRamuhBasisMatrix.transZ = centroid->vz + 5000;
        g_BattleSummonRamuhParticleColor.effectScale = 0x800 /* 0.5 */;
    } else {
        g_BattleSummonRamuhBasisMatrix.transZ = centroid->vz - 5000;
        g_BattleSummonRamuhParticleColor.effectScale = 0;
    }
    RotMatrix((SVECTOR *)&g_BattleSummonRamuhParticleColor, &g_BattleSummonRamuhBasisMatrix);
    for (i = 0; i < 10; i++) {
        if ((g_BattleSummonRamuhActorIdx & 1 << i) != 0) {
            g_BattleSummonRamuhActorPositions[i] = *(Int64Pair *)&g_BattleActorRecords[i].posX;
        }
    }
    Battle_AllocateResourceSlot(BattleFx_SummonRamuhTimelineTask);
    if ((rand() & 0x100) != 0) {
        BattleFx_RamuhSpawnCameraScript(&g_BattleSummonRamuhCameraScript1, &g_BattleSummonRamuhBasisMatrix, actorIdx);
    } else {
        BattleFx_RamuhSpawnCameraScript(&g_BattleSummonRamuhCameraScript2, &g_BattleSummonRamuhBasisMatrix, actorIdx);
    }
    g_BattleStageHideFlags |= 8;
}

/*
 * Spawns camera script execution task for Ramuh.
 */
// FUNCTION: FF7 0x005971c6
void __cdecl BattleFx_RamuhSpawnCameraScript(void *script, void *matrix, int actorSlot)
{
    BattleFxRamuhCameraTask *task;

    task = (BattleFxRamuhCameraTask *)BATTLE_NEW_TASK_SLOT(BattleFx_RamuhRunCameraScript);
    task->cameraScript = (int)script;
    task->matrix = (int)matrix;
    task->actorSlot = actorSlot;
}

/*
 * Interpreter task executing Ramuh camera script commands.
 */
// FUNCTION: FF7 0x00597206
void __cdecl BattleFx_RamuhRunCameraScript(void)
{
    BattleFxTimelineScriptTask *pTaskPtr;
    short opcode;
    int padField[42]; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    int padHole[6]; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    Vec3sPacked *offsetPointer;
    int unusedPad[16]; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    BattleFxDebrisSpawnTask *pVector;
    SVECTOR *deltaVec;
    int easeVal;
    int track;
    int outPos;

    pTaskPtr = (BattleFxTimelineScriptTask *)BATTLE_CURRENT_TASK_SLOT;
    deltaVec = (SVECTOR *)Gfx_GetPsxScratchpadPtr(0);
    offsetPointer = (Vec3sPacked *)((int)deltaVec + 8);
    pVector = (BattleFxDebrisSpawnTask *)((int)offsetPointer + 8);
    if (g_BattleIsPaused == 0) {
        if (pTaskPtr->initialized == 0) {
            g_BattleSummonRamuhMeshDeltaBuffer.frameCount = 0;
            g_BattleSummonRamuhSavedActorBitmasks.frameCount = 0;
            (g_BattleSummonRamuhMeshDeltaBuffer.boneIndex) = 0xFFFF;
            (g_BattleSummonRamuhSavedActorBitmasks.boneIndex) = 0xFFFF;
            pTaskPtr->initialized = 1;
        }
        while (g_BattleSummonRamuhMeshDeltaBuffer.frameCount == 0 || g_BattleSummonRamuhSavedActorBitmasks.frameCount == 0) {
            opcode = *pTaskPtr->script;
            pTaskPtr->script++;
            if ((opcode & 0x40) != 0) {
                g_pBattleSummonRamuhCameraTrack = (struct BattleFxCameraOrbitState *)&g_BattleSummonRamuhMeshDeltaBuffer;
                g_pBattleSummonRamuhCameraOther = (struct BattleFxCameraOrbitState *)&g_BattleSummonRamuhSavedActorBitmasks;
            } else {
                g_pBattleSummonRamuhCameraTrack = (struct BattleFxCameraOrbitState *)&g_BattleSummonRamuhSavedActorBitmasks;
                g_pBattleSummonRamuhCameraOther = (struct BattleFxCameraOrbitState *)&g_BattleSummonRamuhMeshDeltaBuffer;
            }
            g_pBattleSummonRamuhCameraTrack->mode = opcode & ~0xC0;
            switch (g_pBattleSummonRamuhCameraTrack->mode) {
            case SUMMON_CAMERA_WAIT:
                g_pBattleSummonRamuhCameraTrack->stepCount = BattleFx_RamuhReadCameraScriptOperand(&pTaskPtr->script);
                break;
            case SUMMON_CAMERA_SET_POSITION:
                g_pBattleSummonRamuhCameraTrack->posX = *pTaskPtr->script;
                pTaskPtr->script++;
                g_pBattleSummonRamuhCameraTrack->posY = *pTaskPtr->script;
                pTaskPtr->script++;
                g_pBattleSummonRamuhCameraTrack->posZ = *pTaskPtr->script;
                pTaskPtr->script++;
                break;
            case SUMMON_CAMERA_MOVE_LINEAR:
                g_pBattleSummonRamuhCameraTrack->stepCount = BattleFx_RamuhReadCameraScriptOperand(&pTaskPtr->script);
                g_pBattleSummonRamuhCameraTrack->stepX = (*pTaskPtr->script - g_pBattleSummonRamuhCameraTrack->posX) / g_pBattleSummonRamuhCameraTrack->stepCount;
                pTaskPtr->script++;
                g_pBattleSummonRamuhCameraTrack->stepY = (*pTaskPtr->script - g_pBattleSummonRamuhCameraTrack->posY) / g_pBattleSummonRamuhCameraTrack->stepCount;
                pTaskPtr->script++;
                g_pBattleSummonRamuhCameraTrack->stepZ = (*pTaskPtr->script - g_pBattleSummonRamuhCameraTrack->posZ) / g_pBattleSummonRamuhCameraTrack->stepCount;
                pTaskPtr->script++;
                break;
            case SUMMON_CAMERA_MOVE_ORBIT:
                deltaVec->vx = g_pBattleSummonRamuhCameraOther->posX - g_pBattleSummonRamuhCameraTrack->posX;
                deltaVec->vy = g_pBattleSummonRamuhCameraOther->posY - g_pBattleSummonRamuhCameraTrack->posY;
                deltaVec->vz = g_pBattleSummonRamuhCameraOther->posZ - g_pBattleSummonRamuhCameraTrack->posZ;
                g_pBattleSummonRamuhCameraTrack->progress = SqrtToInt(deltaVec->vx * deltaVec->vx + deltaVec->vy * deltaVec->vy + deltaVec->vz * deltaVec->vz);
                g_pBattleSummonRamuhCameraTrack->delta = g_pBattleSummonRamuhCameraTrack->pos;
                g_pBattleSummonRamuhCameraTrack->stepCount = BattleFx_RamuhReadCameraScriptOperand(&pTaskPtr->script);
                deltaVec->vx = *pTaskPtr->script;
                pTaskPtr->script++;
                deltaVec->vy = *pTaskPtr->script;
                pTaskPtr->script++;
                deltaVec->vz = *pTaskPtr->script;
                pTaskPtr->script++;
                g_pBattleSummonRamuhCameraTrack->stepX = (deltaVec->vx - g_pBattleSummonRamuhCameraTrack->posX) / g_pBattleSummonRamuhCameraTrack->stepCount;
                g_pBattleSummonRamuhCameraTrack->stepY = (deltaVec->vy - g_pBattleSummonRamuhCameraTrack->posY) / g_pBattleSummonRamuhCameraTrack->stepCount;
                g_pBattleSummonRamuhCameraTrack->stepZ = (deltaVec->vz - g_pBattleSummonRamuhCameraTrack->posZ) / g_pBattleSummonRamuhCameraTrack->stepCount;
                switch (g_pBattleSummonRamuhCameraOther->mode) {
                case SUMMON_CAMERA_MOVE_LINEAR:
                    offsetPointer->vx = g_pBattleSummonRamuhCameraOther->posX + g_pBattleSummonRamuhCameraOther->stepX * g_pBattleSummonRamuhCameraOther->stepCount;
                    offsetPointer->vy = g_pBattleSummonRamuhCameraOther->posY + g_pBattleSummonRamuhCameraOther->stepY * g_pBattleSummonRamuhCameraOther->stepCount;
                    offsetPointer->vz = g_pBattleSummonRamuhCameraOther->posZ + g_pBattleSummonRamuhCameraOther->stepZ * g_pBattleSummonRamuhCameraOther->stepCount;
                    break;
                default:
                    offsetPointer->vx = g_pBattleSummonRamuhCameraOther->posX;
                    offsetPointer->vy = g_pBattleSummonRamuhCameraOther->posY;
                    offsetPointer->vz = g_pBattleSummonRamuhCameraOther->posZ;
                }
                deltaVec->vx -= offsetPointer->vx;
                deltaVec->vy -= offsetPointer->vy;
                deltaVec->vz -= offsetPointer->vz;
                g_pBattleSummonRamuhCameraTrack->stepSize = (SqrtToInt(deltaVec->vx * deltaVec->vx + deltaVec->vy * deltaVec->vy + deltaVec->vz * deltaVec->vz) - g_pBattleSummonRamuhCameraTrack->progress) / g_pBattleSummonRamuhCameraTrack->stepCount;
                break;
            case SUMMON_CAMERA_MOVE_ACCEL:
                g_pBattleSummonRamuhCameraTrack->stepCount = BattleFx_RamuhReadCameraScriptOperand(&pTaskPtr->script);
                deltaVec->vx = *pTaskPtr->script - g_pBattleSummonRamuhCameraTrack->posX;
                pTaskPtr->script++;
                deltaVec->vy = *pTaskPtr->script - g_pBattleSummonRamuhCameraTrack->posY;
                pTaskPtr->script++;
                deltaVec->vz = *pTaskPtr->script - g_pBattleSummonRamuhCameraTrack->posZ;
                pTaskPtr->script++;
                g_pBattleSummonRamuhCameraTrack->deltaX = (deltaVec->vx - g_pBattleSummonRamuhCameraTrack->stepX * g_pBattleSummonRamuhCameraTrack->stepCount << 1) / (g_pBattleSummonRamuhCameraTrack->stepCount * g_pBattleSummonRamuhCameraTrack->stepCount);
                g_pBattleSummonRamuhCameraTrack->deltaY = (deltaVec->vy - g_pBattleSummonRamuhCameraTrack->stepY * g_pBattleSummonRamuhCameraTrack->stepCount << 1) / (g_pBattleSummonRamuhCameraTrack->stepCount * g_pBattleSummonRamuhCameraTrack->stepCount);
                g_pBattleSummonRamuhCameraTrack->deltaZ = (deltaVec->vz - g_pBattleSummonRamuhCameraTrack->stepZ * g_pBattleSummonRamuhCameraTrack->stepCount << 1) / (g_pBattleSummonRamuhCameraTrack->stepCount * g_pBattleSummonRamuhCameraTrack->stepCount);
                break;
            case SUMMON_CAMERA_MOVE_EASED:
                g_pBattleSummonRamuhCameraTrack->stepCount = BattleFx_RamuhReadCameraScriptOperand(&pTaskPtr->script);
                g_pBattleSummonRamuhCameraTrack->progress = 0;
                g_pBattleSummonRamuhCameraTrack->stepSize = 4096 / g_pBattleSummonRamuhCameraTrack->stepCount;
                g_pBattleSummonRamuhCameraTrack->deltaX = g_pBattleSummonRamuhCameraTrack->posX;
                g_pBattleSummonRamuhCameraTrack->deltaY = g_pBattleSummonRamuhCameraTrack->posY;
                g_pBattleSummonRamuhCameraTrack->deltaZ = g_pBattleSummonRamuhCameraTrack->posZ;
                g_pBattleSummonRamuhCameraTrack->stepX = *pTaskPtr->script - g_pBattleSummonRamuhCameraTrack->posX;
                pTaskPtr->script++;
                g_pBattleSummonRamuhCameraTrack->stepY = *pTaskPtr->script - g_pBattleSummonRamuhCameraTrack->posY;
                pTaskPtr->script++;
                g_pBattleSummonRamuhCameraTrack->stepZ = *pTaskPtr->script - g_pBattleSummonRamuhCameraTrack->posZ;
                pTaskPtr->script++;
                break;
            case SUMMON_CAMERA_ATTACH_BONE:
                if ((g_pBattleSummonRamuhCameraTrack->attachPoint = *pTaskPtr->script++) == 0) {
                    g_pBattleSummonRamuhCameraTrack->attachPoint = pTaskPtr->scriptWord;
                }
                g_pBattleSummonRamuhCameraTrack->attachIndex = *pTaskPtr->script;
                pTaskPtr->script++;
                break;
            case SUMMON_CAMERA_DETACH:
                g_pBattleSummonRamuhCameraTrack->attachPoint = 0xFFFF;
                break;
            default:
                pTaskPtr->ownerSlot = BATTLE_TASK_FREE;
                return;
            }
        }
        g_pBattleSummonRamuhCameraTrack = (struct BattleFxCameraOrbitState *)&g_BattleSummonRamuhMeshDeltaBuffer;
        g_pBattleSummonRamuhCameraOther = (struct BattleFxCameraOrbitState *)&g_BattleSummonRamuhSavedActorBitmasks;
        for (track = 0; track < 2; track++) {
            switch (g_pBattleSummonRamuhCameraTrack->mode) {
            case SUMMON_CAMERA_WAIT:
                break;
            case SUMMON_CAMERA_MOVE_ACCEL:
                g_pBattleSummonRamuhCameraTrack->stepX += g_pBattleSummonRamuhCameraTrack->deltaX;
                g_pBattleSummonRamuhCameraTrack->stepY += g_pBattleSummonRamuhCameraTrack->deltaY;
                g_pBattleSummonRamuhCameraTrack->stepZ += g_pBattleSummonRamuhCameraTrack->deltaZ;
            case SUMMON_CAMERA_MOVE_LINEAR:
                g_pBattleSummonRamuhCameraTrack->posX += g_pBattleSummonRamuhCameraTrack->stepX;
                g_pBattleSummonRamuhCameraTrack->posY += g_pBattleSummonRamuhCameraTrack->stepY;
                g_pBattleSummonRamuhCameraTrack->posZ += g_pBattleSummonRamuhCameraTrack->stepZ;
                break;
            case SUMMON_CAMERA_MOVE_ORBIT:
                g_pBattleSummonRamuhCameraTrack->deltaX += g_pBattleSummonRamuhCameraTrack->stepX;
                g_pBattleSummonRamuhCameraTrack->deltaY += g_pBattleSummonRamuhCameraTrack->stepY;
                g_pBattleSummonRamuhCameraTrack->deltaZ += g_pBattleSummonRamuhCameraTrack->stepZ;
                g_pBattleSummonRamuhCameraTrack->progress += g_pBattleSummonRamuhCameraTrack->stepSize;
                pVector->offsetX = g_pBattleSummonRamuhCameraOther->posX - g_pBattleSummonRamuhCameraTrack->deltaX;
                pVector->offsetY = g_pBattleSummonRamuhCameraOther->posY - g_pBattleSummonRamuhCameraTrack->deltaY;
                pVector->offsetZ = g_pBattleSummonRamuhCameraOther->posZ - g_pBattleSummonRamuhCameraTrack->deltaZ;
                VectorNormalToSVector((int *)pVector, (short *)deltaVec);
                g_pBattleSummonRamuhCameraTrack->posX = g_pBattleSummonRamuhCameraOther->posX - (deltaVec->vx * g_pBattleSummonRamuhCameraTrack->progress >> 12);
                g_pBattleSummonRamuhCameraTrack->posY = g_pBattleSummonRamuhCameraOther->posY - (deltaVec->vy * g_pBattleSummonRamuhCameraTrack->progress >> 12);
                g_pBattleSummonRamuhCameraTrack->posZ = g_pBattleSummonRamuhCameraOther->posZ - (deltaVec->vz * g_pBattleSummonRamuhCameraTrack->progress >> 12);
                break;
            case SUMMON_CAMERA_MOVE_EASED:
                g_pBattleSummonRamuhCameraTrack->progress += g_pBattleSummonRamuhCameraTrack->stepSize;
                easeVal = g_pBattleSummonRamuhCameraTrack->progress;
                easeVal = SinFixed(SinFixed(easeVal / 4) / 4);
                g_pBattleSummonRamuhCameraTrack->posX = g_pBattleSummonRamuhCameraTrack->deltaX + (g_pBattleSummonRamuhCameraTrack->stepX * easeVal >> 12);
                g_pBattleSummonRamuhCameraTrack->posY = g_pBattleSummonRamuhCameraTrack->deltaY + (g_pBattleSummonRamuhCameraTrack->stepY * easeVal >> 12);
                g_pBattleSummonRamuhCameraTrack->posZ = g_pBattleSummonRamuhCameraTrack->deltaZ + (g_pBattleSummonRamuhCameraTrack->stepZ * easeVal >> 12);
            }
            (g_pBattleSummonRamuhCameraTrack->stepCount)--;
            g_pBattleSummonRamuhCameraTrack = (struct BattleFxCameraOrbitState *)&g_BattleSummonRamuhSavedActorBitmasks;
            g_pBattleSummonRamuhCameraOther = (struct BattleFxCameraOrbitState *)&g_BattleSummonRamuhMeshDeltaBuffer;
        }
    } else {
        return;
    }
    if (pTaskPtr->matrix != 0) {
        SetRotMatrix((void *)pTaskPtr->matrix);
        SetTransMatrix((void *)pTaskPtr->matrix);
        if ((g_BattleSummonRamuhMeshDeltaBuffer.boneIndex) == -1) {
            RotTransPoint(&(g_BattleSummonRamuhMeshDeltaBuffer.cameraPos), (int *)pVector, &outPos);
            g_BattleCameraPosition.cameraPosX = (short)pVector->offsetX;
            g_BattleCameraPosition.cameraPosY = (short)pVector->offsetY;
            g_BattleCameraPosZ = (short)pVector->offsetZ;
        } else {
            RotateSVectorByInstalledMatrix(&(g_BattleSummonRamuhMeshDeltaBuffer.cameraPos), pVector);
            if ((g_BattleSummonRamuhMeshDeltaBuffer.secondBoneIndex) != -1) {
                Battle_GetBoneWorldPos((g_BattleSummonRamuhMeshDeltaBuffer.boneIndex), (g_BattleSummonRamuhMeshDeltaBuffer.secondBoneIndex), (short *)deltaVec);
            } else {
                deltaVec->vx = g_BattleActorRecords[(g_BattleSummonRamuhMeshDeltaBuffer.boneIndex)].posX;
                deltaVec->vy = g_BattleActorRecords[(g_BattleSummonRamuhMeshDeltaBuffer.boneIndex)].posY;
                deltaVec->vz = g_BattleActorRecords[(g_BattleSummonRamuhMeshDeltaBuffer.boneIndex)].posZ;
            }
            g_BattleCameraPosition.cameraPosX = pVector->offsetX + deltaVec->vx;
            g_BattleCameraPosition.cameraPosY = pVector->offsetY + deltaVec->vy;
            g_BattleCameraPosZ = pVector->offsetZ + deltaVec->vz;
            SetRotMatrix((void *)pTaskPtr->matrix);
            SetTransMatrix((void *)pTaskPtr->matrix);
        }
        if ((g_BattleSummonRamuhSavedActorBitmasks.boneIndex) == -1) {
            RotTransPoint(&(g_BattleSummonRamuhSavedActorBitmasks.focalPoint), (int *)pVector, &outPos);
            g_BattleCameraFocalPoint.focalPointX = (short)pVector->offsetX;
            g_BattleCameraFocalPoint.focalPointY = (short)pVector->offsetY;
            g_BattleCameraFocusZ = (short)pVector->offsetZ;
        } else {
            RotateSVectorByInstalledMatrix(&(g_BattleSummonRamuhSavedActorBitmasks.focalPoint), pVector);
            if ((g_BattleSummonRamuhSavedActorBitmasks.secondBoneIndex) != -1) {
                Battle_GetBoneWorldPos((g_BattleSummonRamuhSavedActorBitmasks.boneIndex), (g_BattleSummonRamuhSavedActorBitmasks.secondBoneIndex), (short *)deltaVec);
            } else {
                deltaVec->vx = g_BattleActorRecords[(g_BattleSummonRamuhSavedActorBitmasks.boneIndex)].posX;
                deltaVec->vy = g_BattleActorRecords[(g_BattleSummonRamuhSavedActorBitmasks.boneIndex)].posY;
                deltaVec->vz = g_BattleActorRecords[(g_BattleSummonRamuhSavedActorBitmasks.boneIndex)].posZ;
            }
            g_BattleCameraFocalPoint.focalPointX = pVector->offsetX + deltaVec->vx;
            g_BattleCameraFocalPoint.focalPointY = pVector->offsetY + deltaVec->vy;
            g_BattleCameraFocusZ = pVector->offsetZ + deltaVec->vz;
        }
    } else {
        *(int *)&g_BattleCameraPosition = (g_BattleSummonRamuhMeshDeltaBuffer.cameraPos);
        *(int *)&g_BattleCameraPosZ = (g_BattleSummonRamuhMeshDeltaBuffer.cameraPosZ);
        *(int *)&g_BattleCameraFocalPoint = (g_BattleSummonRamuhSavedActorBitmasks.focalPoint);
        *(int *)&g_BattleCameraFocusZ = (g_BattleSummonRamuhSavedActorBitmasks.focalPointZ);
    }
}

/*
 * Reads operand from Ramuh camera script stream.
 */
// FUNCTION: FF7 0x005980c7
short __cdecl BattleFx_RamuhReadCameraScriptOperand(short **cursor)
{
    int value;

    value = **cursor;
    (*cursor)++;
    if (value < 0) {
        value = g_BattleSummonRamuhActorPosOffsets[-value - 1];
    }
    return (short)value;
}

/*
 * Main timeline task controlling Ramuh animation, lightning, and camera.
 */
// FUNCTION: FF7 0x00598101
void __cdecl BattleFx_SummonRamuhTimelineTask(void)
{
    int frameIndex;
    BattleFxPosition3s *position;
    BattleTaskSlot *taskSlot;
    int bits;
    BattleFxSummonRamuhRingRecord *ringRec;
    BattleFxEulerAngles16 *pAngles;
    int actorIndex;
    BattleFxRamuhTimelineRecord *spawned;

    taskSlot = BATTLE_CURRENT_TASK_SLOT;
    if (g_BattleIsPaused != 0) {
        return;
    }
    pAngles = (BattleFxEulerAngles16 *)Gfx_GetPsxScratchpadPtr(0);
    position = (BattleFxPosition3s *)((int)pAngles + 8);
    frameIndex = taskSlot->frameCounter;
    if (frameIndex < 4) {
        if (frameIndex == 0) {
            Battle_StartFixedPointRamp(0x800, 4);
            g_BattleFxTimelineState.red = 0;
            g_BattleFxTimelineState.channel1 = 0;
            g_BattleFxTimelineState.channel2 = 0;
        }
    } else {
        frameIndex -= 4;
        if (frameIndex < 15) {
            if (frameIndex == 0) {
                spawned = (BattleFxRamuhTimelineRecord *)BATTLE_NEW_TASK_SLOT(BattleFx_SummonRamuhFourFrameSpriteSetTask);
                spawned->posZ = 0;
                spawned->posY = 0;
                spawned->posX = 0;
                spawned->rotZ = 0;
                spawned->rotY = 0;
                spawned->rotX = 0;
                spawned->timer = 15;
                Battle_DispatchSfxOpcodeDirect(SOUND_SFX_PLAY_3, 0x40, 1);
            }
            if (frameIndex % 4 == 0) {
                spawned = (BattleFxRamuhTimelineRecord *)BATTLE_NEW_TASK_SLOT(BattleFx_SummonRamuhQuadBillboardTask);
                pAngles->angleX = g_pBattleSummonRamuhOrigin->angleX + rand() % 0x64 + -0x32;
                pAngles->angleY = g_pBattleSummonRamuhOrigin->angleY;
                pAngles->angleZ = g_pBattleSummonRamuhOrigin->angleZ + rand() % 0x64 + -0x32;
                SetRotMatrix((int *)&g_BattleSummonRamuhBasisMatrix);
                SetTransMatrix(&g_BattleSummonRamuhBasisMatrix);
                RotTransPoint((void *)pAngles, (int *)position, &bits);
                spawned->posX = position->posX;
                spawned->posY = position->posY;
                spawned->posZ = position->posZ;
            }
        } else {
            frameIndex -= 15;
            if (frameIndex < 5) { /* empty first arm: lib/codegen.h */
            } else {
                frameIndex -= 5;
                if (frameIndex < 10) {
                    if (frameIndex == 0) {
                        Battle_AllocateResourceSlot(BattleFx_SummonRamuhSpawnBurstChildrenTask);
                        Battle_DispatchSfxOpcodeDirect(SOUND_SFX_PLAY_3, 0x40, 0);
                    }
                } else {
                    frameIndex -= 10;
                    if (frameIndex < 10) {
                        if (frameIndex == 0) {
                            spawned = (BattleFxRamuhTimelineRecord *)BATTLE_NEW_TASK_SLOT(BattleFx_SummonRamuhMorphingMeshTask);
                            spawned->ownerSlot = 0;
                            BattleFx_SummonRamuhSetCameraShakeAmplitude(0x32);
                        }
                    } else {
                        frameIndex -= 10;
                        if (frameIndex < 45) {
                            if (frameIndex == 0) {
                                BattleFx_SummonRamuhSetCameraShakeAmplitude(0x1E);
                            }
                        } else {
                            frameIndex -= 45;
                            if (frameIndex < 15) {
                                if (frameIndex == 0) {
                                    BattleFx_SummonRamuhSetCameraShakeAmplitude(0xA);
                                }
                                if (frameIndex == 14) {
                                    BattleFx_StartScreenFlashRamp(1);
                                }
                            } else {
                                frameIndex -= 15;
                                if (frameIndex < 50) {
                                    if (frameIndex == 0) {
                                        BattleFx_SummonRamuhSetCameraShakeAmplitude(0);
                                        BattleFx_FadeOutScreenFlashRamp(10);
                                        ringRec = (BattleFxSummonRamuhRingRecord *)Battle_AllocSceneMessage(1);
                                        ringRec->transX = *(short *)&g_BattleSummonRamuhBasisMatrix.transX;
                                        ringRec->angleY = g_pBattleSummonRamuhOrigin->angleY;
                                        ringRec->transZ = *(short *)&g_BattleSummonRamuhBasisMatrix.transZ;
                                        ringRec->facing = g_BattleSummonRamuhParticleColor.effectScale ^ 0x800;
                                        Battle_DispatchSfxOpcodeDirect(SOUND_SFX_PLAY_3, 0x40, 2);
                                    }
                                    if (frameIndex == 10) {
                                        Battle_DispatchSfxOpcodeDirect(SOUND_SFX_PLAY_3, 0x40, 3);
                                    }
                                } else {
                                    frameIndex -= 50;
                                    if (frameIndex < 30) {
                                        if (frameIndex == 0) {
                                            g_pBattleSummonRamuhOrigin = (struct BattleFxEulerAngles16 *)&g_BattleSummonRamuhRotXYZ;
                                        }
                                        BattleFx_SummonRamuhTransformAttachPointToEffectSpace();
                                    } else {
                                        frameIndex -= 30;
                                        if (frameIndex < 10) {
                                            BattleFx_SummonRamuhTransformAttachPointToEffectSpace();
                                            if (frameIndex == 0) {
                                                spawned = (BattleFxRamuhTimelineRecord *)BATTLE_NEW_TASK_SLOT(BattleFx_SummonRamuhExpandingSpriteSetTask);
                                                pAngles->angleX = (g_BattleSummonRamuhRotXYZ.angleX);
                                                pAngles->angleY = g_BattleSummonRamuhRotXYZ.y;
                                                pAngles->angleZ = g_BattleSummonRamuhRotXYZ.z;
                                                SetRotMatrix((int *)&g_BattleSummonRamuhBasisMatrix);
                                                SetTransMatrix(&g_BattleSummonRamuhBasisMatrix);
                                                RotTransPoint((void *)pAngles, (int *)position, &bits);
                                                spawned->posX = position->posX;
                                                spawned->posY = position->posY;
                                                spawned->posZ = position->posZ;
                                                spawned = (BattleFxRamuhTimelineRecord *)BATTLE_NEW_TASK_SLOT(BattleFx_SummonRamuhRadialLineBurstTask);
                                                spawned->posX = position->posX;
                                                spawned->posY = position->posY;
                                                spawned->posZ = position->posZ;
                                                Battle_DispatchSfxOpcodeDirect(SOUND_SFX_PLAY_3, 0x40, 4);
                                            }
                                        } else {
                                            frameIndex -= 10;
                                            if (frameIndex < 15) {
                                                if (frameIndex == 0) {
                                                    Battle_AllocateResourceSlot(BattleFx_SummonRamuhSpawnEightModelsTask);
                                                    Battle_AllocateResourceSlot(BattleFx_SummonRamuhSpawnAngledSpritesTask);
                                                }
                                            } else {
                                                frameIndex -= 15;
                                                if (frameIndex < 30) {
                                                    if (frameIndex == 0) {
                                                        ringRec = (BattleFxSummonRamuhRingRecord *)Battle_AllocSceneMessage(2);
                                                        BattleFx_SummonRamuhSetActorShakeAmplitude(0x32);
                                                    }
                                                } else {
                                                    frameIndex -= 30;
                                                    if (frameIndex < 20) {
                                                        if (frameIndex == 0) {
                                                            BattleFx_SummonRamuhSetActorShakeAmplitude(0);
                                                            for (actorIndex = 0; actorIndex < 10; actorIndex++) {
                                                                if ((g_BattleSummonRamuhActorIdx & 1 << actorIndex) != 0) {
                                                                    spawned = (BattleFxRamuhTimelineRecord *)BATTLE_NEW_TASK_SLOT(BattleFx_SummonRamuhFadingBillboardSpriteTask);
                                                                    Battle_GetBoneWorldPos(actorIndex, g_BattleActorRecords[actorIndex].targetBone, (short *)((int)spawned + 4));
                                                                    Battle_PostActorHitOrHurtMessage(actorIndex);
                                                                    *(Int64Pair *)&g_BattleActorRecords[actorIndex].posX = g_BattleSummonRamuhActorPositions[actorIndex];
                                                                }
                                                            }
                                                        }
                                                    } else {
                                                        Battle_StartFixedPointRamp(0, 4);
                                                        g_BattleStageHideFlags = 0;
                                                        taskSlot->ownerSlot = BATTLE_TASK_FREE;
                                                        Sfx_ReleaseCachedBuffer(0x13A, 0xF);
                                                        Sfx_ReleaseCachedBuffer(0x13B, 0xF);
                                                        Sfx_ReleaseCachedBuffer(0x13C, 0xF);
                                                        Sfx_ReleaseCachedBuffer(0x13D, 0xF);
                                                        Sfx_ReleaseCachedBuffer(0x13E, 0xF);
                                                        Sfx_ReleaseCachedBuffer(0x13F, 0xF);
                                                        Sfx_ReleaseCachedBuffer(0x140, 0xF);
                                                        Sfx_ReleaseCachedBuffer(0x141, 0xF);
                                                        Sfx_ReleaseCachedBuffer(0x142, 0xF);
                                                        Sfx_ReleaseCachedBuffer(0x143, 0xF);
                                                        Sfx_ReleaseCachedBuffer(0x144, 0xF);
                                                        Sfx_ReleaseCachedBuffer(0x145, 0xF);
                                                        Sfx_ReleaseCachedBuffer(0x146, 0xF);
                                                        Sfx_ReleaseCachedBuffer(0x147, 0xF);
                                                        Sfx_ReleaseCachedBuffer(0x148, 0xF);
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
    (taskSlot->frameCounter)++;
}

/*
 * Configures camera shake amplitude for Ramuh impact.
 */
// FUNCTION: FF7 0x005987f3
void __cdecl BattleFx_SummonRamuhSetCameraShakeAmplitude(int amplitude)
{
    if (amplitude != 0) {
        if (g_BattleSummonRamuhTargetMask == 0) {
            g_BattleSummonRamuhTargetMask = (BattleFxRamuhCameraShakeSlot *)BATTLE_NEW_TASK_SLOT(BattleFx_SummonRamuhCameraShakeTask);
        }
        g_BattleSummonRamuhTargetMask->shakeOffset = amplitude;
    } else if (g_BattleSummonRamuhTargetMask != 0) {
        g_BattleSummonRamuhTargetMask->shakeOffset = 0xFFFF;
    }
}

/*
 * Updates decaying camera shake displacement for Ramuh.
 */
// FUNCTION: FF7 0x00598846
void __cdecl BattleFx_SummonRamuhCameraShakeTask(void)
{
    BattleFxRamuhCameraShakeSlot *task;

    task = (BattleFxRamuhCameraShakeSlot *)BATTLE_CURRENT_TASK_SLOT;
    if ((task->frameCount & 1) != 0) {
        g_BattleCameraPosition.cameraPosX += task->shakeOffset;
        g_BattleCameraFocalPoint.focalPointX += task->shakeOffset;
    } else {
        g_BattleCameraPosition.cameraPosX -= task->shakeOffset;
        g_BattleCameraFocalPoint.focalPointX -= task->shakeOffset;
    }
    if (g_BattleIsPaused == 0) {
        (task->frameCount)++;
    }
}

/*
 * Updates and renders quad billboard lightning bolt for Ramuh.
 */
// FUNCTION: FF7 0x005988dc
void __cdecl BattleFx_SummonRamuhQuadBillboardTask(void)
{
    BattleFxRamuhQuadBillboardTask *task;

    task = (BattleFxRamuhQuadBillboardTask *)BATTLE_CURRENT_TASK_SLOT;
    g_BattleSummonRamuhSpriteReq1.object = Battle3d_GetSceneRenderObject(3, g_pBattle3dScene);
    task->cameraAngleY = g_pBattleSummonRamuhOrigin->angleY;
    g_BattleSummonRamuhSpriteReq1.uvOffset = task->spriteIndex << 5;
    BattleFx_InstallBillboardMatrix((void *)((int)task + 4), 0x4000 /* 4.0 */, -128);
    g_BattleOverlayDrawListHead = BattleFx_SubmitSpriteQuadDraw((BattleFxSpriteQuadRequest *)&g_BattleSummonRamuhSpriteReq1, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleOverlayDrawListHead);
    if (g_BattleIsPaused == 0) {
        (task->spriteIndex)++;
        if (task->spriteIndex >= 8) {
            task->ownerSlot = BATTLE_TASK_FREE;
        }
    }
}

/*
 * Updates and renders four-frame animated sprite set for Ramuh.
 */
// FUNCTION: FF7 0x00598997
void __cdecl BattleFx_SummonRamuhFourFrameSpriteSetTask(void)
{
    BattleFxPhaseControllerTask *task;
    PsxMatrix *matrix;

    task = (BattleFxPhaseControllerTask *)BATTLE_CURRENT_TASK_SLOT;
    matrix = (PsxMatrix *)Gfx_GetPsxScratchpadPtr(0);
    RotMatrix((SVECTOR *)((int)task + 0xC), matrix);
    matrix->t[0] = g_pBattleSummonRamuhOrigin->angleX;
    matrix->t[1] = g_pBattleSummonRamuhOrigin->angleY;
    matrix->t[2] = g_pBattleSummonRamuhOrigin->angleZ;
    MultiplyMatrix(&g_BattleSummonRamuhBasisMatrix, matrix, matrix);
    MultiplyMatrix(&g_BattleCameraTransform, matrix, matrix);
    Gte_OrthonormaliseFromYAxis((BattleOrthoMatrix *)matrix);
    ScaleMatrix(matrix, &g_BattleSummonRamuhTransformMatrix1);
    SetRotMatrix(matrix);
    SetTransMatrix(matrix);
    RefreshGlobalTransformState();
    Gfx_SetPsxPrimQuadState(0xB, 4, (GfxPsxSpriteQuadState *)(Gfx_ModelTableGetSpriteObject(0, g_BattleSummonRamuhLoadedRes)));
    Gfx_SetPsxPrimQuadState(0xB, 1, (GfxPsxSpriteQuadState *)(Gfx_ModelTableGetSpriteObject(1, g_BattleSummonRamuhLoadedRes)));
    g_BattleSummonRamuhFourFrameIndex = 3 - (task->frameCount & 3);
    g_BattleOverlayDrawListHead = BattleFx_SummonRamuhDrawPsxSpriteRecords((BattleFxRamuhPsxSpriteHeader *)&g_BattleSummonRamuhRotAngles1, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleOverlayDrawListHead);
    if (g_BattleIsPaused == 0) {
        (task->frameCount)--;
        if (task->frameCount == 0) {
            task->stage = 0xFFFF;
        }
    }
}

/*
 * Draws PSX sprite records for Ramuh lightning effects.
 */
// FUNCTION: FF7 0x00598b0a
int __cdecl BattleFx_SummonRamuhDrawPsxSpriteRecords(BattleFxRamuhPsxSpriteHeader *header, int orderingTable, int depthShift, int packetCursor)
{
    int flags;
    int val;
    short width;
    short h;
    BattleFxRamuhSpriteRecord *pRecord;
    BattleFxRamuhSpriteBlock *blockPointer;
    int index;
    int entryCount;
    int padField; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    BattleFxRamuhSpritePacket *packet;
    int depthOut;

    pRecord = (BattleFxRamuhSpriteRecord *)Gfx_GetPsxScratchpadPtr(0xC0);
    packet = (BattleFxRamuhSpritePacket *)Gfx_GetPsxPacketScratchPtr();
    blockPointer = (BattleFxRamuhSpriteBlock *)(header->blockOffset + 8);
    for (index = 0; index < header->recordCount; index++) {
        blockPointer = (BattleFxRamuhSpriteBlock *)((char *)blockPointer + blockPointer->entryCount * 0xA * 2 + 4);
    }
    entryCount = blockPointer->entryCount;
    blockPointer = (BattleFxRamuhSpriteBlock *)((char *)blockPointer + 4);
    for (index = 0; index < entryCount; index++) {
        width = blockPointer->widthPair & 0xFF;
        h = blockPointer->heightPair & 0xFF;
        pRecord->startX = blockPointer->posX << 3;
        pRecord->posX = pRecord->startX;
        pRecord->endX = blockPointer->posX + width << 3;
        pRecord->targetX = pRecord->endX;
        pRecord->startY = blockPointer->posY << 3;
        pRecord->posY = pRecord->startY;
        pRecord->endY = blockPointer->posY + h << 3;
        pRecord->targetY = pRecord->endY;
        pRecord->vertex3Z = 0;
        pRecord->vertex2Z = 0;
        pRecord->vertex1Z = 0;
        pRecord->posZ = 0;
        depthOut = Gfx_TransformQuadReturnDepth(pRecord, (SVECTOR *)((int)pRecord + 8), (SVECTOR *)((int)pRecord + 0x10), (SVECTOR *)((int)pRecord + 0x18), &val, &flags);
        if ((flags & 0x60000) == 0) {
            packet->packetTag = 0x9000000;
            packet->colorWord = header->colorWord;
            packet->clut = blockPointer->clut;
            packet->tpage = blockPointer->tpage;
            flags = blockPointer->flags;
            if ((flags & 0x200) != 0) {
                width = blockPointer->widthPair >> 8 & 0xFF;
                h = blockPointer->heightPair >> 8 & 0xFF;
            }
            if ((flags & 1) != 0) {
                packet->u0 = blockPointer->texU + width + -1;
                packet->packetU0 = packet->u0;
                packet->u1 = (char)blockPointer->texU;
                packet->packetU1 = packet->u1;
            } else {
                packet->u0 = (char)blockPointer->texU;
                packet->packetU0 = packet->u0;
                packet->u1 = blockPointer->texU + width;
                packet->packetU1 = packet->u1;
            }
            if ((flags & 2) != 0) {
                packet->v0 = blockPointer->texV + h + -1;
                packet->packetV0 = packet->v0;
                packet->v1 = (char)blockPointer->texV;
                packet->packetV1 = packet->v1;
            } else {
                packet->v0 = (char)blockPointer->texV;
                packet->packetV0 = packet->v0;
                packet->v1 = blockPointer->texV + h;
                packet->packetV1 = packet->v1;
            }
            Gfx_DrawPsxPrimitive(packet);
        }
        blockPointer++;
    }
    return (int)packet;
}

/*
 * Spawns particle burst child tasks around Ramuh impact.
 */
// FUNCTION: FF7 0x00598e29
void __cdecl BattleFx_SummonRamuhSpawnBurstChildrenTask(void)
{
    BattleFxPosition3s *position;
    BattleTaskSlot *taskSlot;
    int bits;
    BattleFxEulerAngles16 *pAngles;
    BattleFxRamuhBurstChild *child;

    taskSlot = BATTLE_CURRENT_TASK_SLOT;
    pAngles = (BattleFxEulerAngles16 *)Gfx_GetPsxScratchpadPtr(0);
    position = (BattleFxPosition3s *)((int)pAngles + 8);
    if (g_BattleIsPaused != 0) {
        return;
    }
    if (taskSlot->frameCounter % 1 == 0) {
        child = (BattleFxRamuhBurstChild *)BATTLE_NEW_TASK_SLOT(BattleFx_SummonRamuhFourFrameSpriteSetTask);
        child->posZ = 0;
        child->posY = 0;
        child->posX = 0;
        child->velX = (rand() & 0x3FF) - 512;
        child->velY = 0;
        child->velZ = (rand() & 0x3FF) - 512;
        child->frameCounter = 3;
    }
    if (taskSlot->frameCounter % 4 == 0) {
        child = (BattleFxRamuhBurstChild *)BATTLE_NEW_TASK_SLOT(BattleFx_SummonRamuhQuadBillboardTask);
        pAngles->angleX = g_pBattleSummonRamuhOrigin->angleX + rand() % 0x64 + -0x32;
        pAngles->angleY = g_pBattleSummonRamuhOrigin->angleY;
        pAngles->angleZ = g_pBattleSummonRamuhOrigin->angleZ + rand() % 0x64 + -0x32;
        SetRotMatrix((int *)&g_BattleSummonRamuhBasisMatrix);
        SetTransMatrix(&g_BattleSummonRamuhBasisMatrix);
        RotTransPoint((void *)pAngles, (int *)position, &bits);
        child->posX = position->posX;
        child->posY = position->posY;
        child->posZ = position->posZ;
    }
    (taskSlot->frameCounter)++;
    if (taskSlot->frameCounter >= 157) {
        taskSlot->ownerSlot = BATTLE_TASK_FREE;
    }
}

/*
 * Morphs Ramuh body mesh vertices across keyframe poses.
 */
// FUNCTION: FF7 0x00599004
void __cdecl BattleFx_SummonRamuhMorphingMeshTask(void)
{
    int randScale;
    BattleFxRamuhMorphRecord *taskSlot;
    BattleFxPosition3s *screenPointPtr;
    int unused; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    int bits;
    Vec3sPacked *vertex;
    int i;
    PsxMatrix *matrix;
    Vec3sPacked *pOffsetVec;
    int padField; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    BattleFxRamuhMorphParticle *pDebris;

    taskSlot = (BattleFxRamuhMorphRecord *)BATTLE_CURRENT_TASK_SLOT;
    matrix = (PsxMatrix *)Gfx_GetPsxScratchpadPtr(0);
    pOffsetVec = (Vec3sPacked *)(matrix + 1);
    screenPointPtr = (BattleFxPosition3s *)((int)pOffsetVec + 8);
    MultiplyMatrix(&g_BattleSummonRamuhBasisMatrix, &g_BattleSummonRamuhModelReq1[4], matrix);
    MultiplyMatrix(&g_BattleCameraTransform, matrix, matrix);
    SetRotMatrix(matrix);
    SetTransMatrix(matrix);
    RefreshGlobalTransformState();
    Gfx_SetPsxPrimQuadState(9, 4, (GfxPsxSpriteQuadState *)(Gfx_ModelTableGetSpriteObject(14, g_BattleSummonRamuhLoadedRes)));
    Gfx_SetPsxPrimQuadState(9, 1, (GfxPsxSpriteQuadState *)(Gfx_ModelTableGetSpriteObject(15, g_BattleSummonRamuhLoadedRes)));
    Gfx_SetPsxPrimQuadState(0xB, 4, (GfxPsxSpriteQuadState *)(Gfx_ModelTableGetSpriteObject(16, g_BattleSummonRamuhLoadedRes)));
    Gfx_SetPsxPrimQuadState(0xB, 1, (GfxPsxSpriteQuadState *)(Gfx_ModelTableGetSpriteObject(17, g_BattleSummonRamuhLoadedRes)));
    g_BattleOverlayDrawListHead = BattleFx_SummonRamuhDrawPsxMesh((BattleFxProceduralMesh *)&g_BattleSummonRamuhRotAngles2[2], g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleOverlayDrawListHead);
    if (g_BattleIsPaused == 0) {
        while (taskSlot->spriteFrame == 0) {
            if (taskSlot->tableIndex == 8) {
                taskSlot->tableIndex = 0xFFFF;
                return;
            }
            taskSlot->spriteFrame = g_BattleSummonRamuhSpriteFrameTable.morphStepFrames[taskSlot->tableIndex];
            if (taskSlot->spriteFrame != 0 && (taskSlot->tableIndex & 1) == 0) {
                BattleFx_SummonRamuhComputeMeshVertexDeltas((struct Vec3sPacked *)&g_BattleSummonRamuhMeshSource1.vertexBase, (struct Vec3sPacked *)(&g_BattleSummonRamuhModelIndices1[6])[taskSlot->tableIndex >> 1], (struct Vec3sPacked *)&g_BattleSummonRamuhActorShakeDeltas, g_BattleSummonRamuhSpriteFrameTable.morphStepFrames[taskSlot->tableIndex]);
            }
            (taskSlot->tableIndex)++;
        }
        if ((taskSlot->tableIndex & 1) == 1) {
            BattleFx_SummonRamuhAddMeshVertexDeltas((struct Vec3sPacked *)&g_BattleSummonRamuhMeshSource1.vertexBase, (struct Vec3sPacked *)&g_BattleSummonRamuhActorShakeDeltas);
        }
        (taskSlot->spriteFrame)--;
        if (taskSlot->tableIndex < 8) {
            for (i = 0; i < 3; i++) {
                vertex = (Vec3sPacked *)(rand() % 136 * 8 + (char *)&g_BattleSummonRamuhMeshSource1.vertexBase);
                pDebris = (BattleFxRamuhMorphParticle *)BATTLE_NEW_TASK_SLOT(BattleFx_SummonRamuhTumblingModelTask);
                pDebris->posX = vertex->vx;
                pDebris->posY = vertex->vy;
                pDebris->posZ = vertex->vz;
                randScale = rand() % 0x100;
                pDebris->velocityX = vertex->vx * randScale >> 12;
                pDebris->velocityY = -(rand() % 100 + 200);
                pDebris->velocityZ = vertex->vz * randScale >> 12;
                pDebris->spinX = (rand() & 0xF) - 8;
                pDebris->spinY = (rand() & 0xF) - 8;
                pDebris->spinZ = (rand() & 0xF) - 8;
                pDebris->scale = rand() % 0x1000 + 0x1000;
            }
            SetRotMatrix((int *)&g_BattleSummonRamuhBasisMatrix);
            SetTransMatrix(&g_BattleSummonRamuhBasisMatrix);
            for (i = 0; i < 3; i++) {
                pDebris = (BattleFxRamuhMorphParticle *)BATTLE_NEW_TASK_SLOT(BattleFx_SummonRamuhBillboardSpriteTask);
                randScale = rand() & 0xFFF;
                pOffsetVec->vx = SinFixed(randScale) * 0x9C4 >> 12;
                pOffsetVec->vy = 0;
                pOffsetVec->vz = CosFixed(randScale) * 0x9C4 >> 12;
                RotTransPoint((void *)pOffsetVec, (int *)screenPointPtr, &bits);
                pDebris->posX = screenPointPtr->posX;
                pDebris->posY = screenPointPtr->posY;
                pDebris->posZ = screenPointPtr->posZ;
                pDebris->scale = rand() % 0x3000 + 0x1000;
            }
        }
    }
}

/*
 * Transforms and renders PSX mesh primitives for Ramuh.
 */
// FUNCTION: FF7 0x00599431
int __cdecl BattleFx_SummonRamuhDrawPsxMesh(BattleFxProceduralMesh *mesh, int orderingTable, int depthShift, int packetCursor)
{
    unsigned short flags;
    int vertIdxB;
    int origin;
    int color[2];
    int state;
    BattleFxRamuhPsxPacket *primitive;
    int i;
    BattleFxRamuhMeshCursorPrim *packetB;
    int padLocal; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    int byteBytes;
    int padSlot; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    int idxFirst;
    int count;
    int vertC;
    int enabled;
    BattleFxRamuhPsxPacket *triPacketC;
    BattleFxRamuhMeshStream *dataPointer;
    BattleFxRamuhMeshCursorPrim *packetPtrA;

    origin = mesh->meshData + 4;
    dataPointer = (BattleFxRamuhMeshStream *)(origin + *(int *)mesh->meshData);
    packetPtrA = (BattleFxRamuhMeshCursorPrim *)Gfx_GetPsxPacketScratchPtr();
    count = dataPointer->countFlags;
    dataPointer = (BattleFxRamuhMeshStream *)((char *)dataPointer + 2);
    flags = dataPointer->countFlags & 0x19F | mesh->attrBits;
    dataPointer = (BattleFxRamuhMeshStream *)((char *)dataPointer + 2);
    idxFirst = origin + dataPointer->countFlags;
    vertIdxB = origin + dataPointer->vertexIndexB;
    vertC = origin + dataPointer->vertexIndexC;
    for (i = 0; i < count; i++) {
        StoreDeferredDrawArgs((void *)idxFirst, (void *)vertIdxB, (void *)vertC);
        ApplyDeferredDrawArgs();
        idxFirst = origin + dataPointer->firstIndex;
        vertIdxB = origin + dataPointer->packedColor;
        vertC = origin + dataPointer->thirdIndex;
        Gfx_PsxStoreClearFlag(&state);
        if ((state & 0x60000) == 0) {
            if ((mesh->flags & 0x20) != 0) {
                enabled = 1;
            } else {
                Gfx_PsxStoreFrontFacing(&enabled);
            }
            if (enabled > 0) {
                packetPtrA->tag = 0x7000000;
                Gfx_ReadTransformOrderingDepth2(&byteBytes);
                packetPtrA->primWord = dataPointer->primWord;
                packetPtrA->uvWord1 = dataPointer->uvWord1;
                packetPtrA->uvWord2 = dataPointer->uvWord2;
                packetPtrA->flags = flags;
                if ((mesh->flags & 0x80) != 0) {
                    color[0] = dataPointer->colorOffset & 0xFF;
                    color[0] = color[0] << 0x10 | 0x24000000 | color[0] << 8 | color[0];
                    if (mesh->vertexShade != 0) {
                        Gfx_ShadePsxVertexColor((CVECTOR *)color, mesh->vertexShade, &packetPtrA->colorVec);
                        packetPtrA->colorVec.cd = 0x24;
                    } else {
                        packetPtrA->color = color[0];
                    }
                } else {
                    packetPtrA->color = color[0] << 0x10 | 0x24000000 | color[0] << 8 | color[0];
                }
                if ((mesh->flags & 8) != 0) {
                    packetPtrA->colorVec.cd |= 2;
                }
                Gfx_DrawPsxPrimitive(packetPtrA);
            }
        }
        dataPointer = (BattleFxRamuhMeshStream *)((char *)dataPointer + 0x10);
    }
    count = dataPointer->countFlags;
    dataPointer = (BattleFxRamuhMeshStream *)((char *)dataPointer + 4);
    packetB = (BattleFxRamuhMeshCursorPrim *)packetPtrA;
    idxFirst = origin + dataPointer->countFlags;
    vertIdxB = origin + dataPointer->vertexIndexB;
    vertC = origin + dataPointer->vertexIndexC;
    for (i = 0; i < count; i++) {
        StoreDeferredDrawArgs((void *)idxFirst, (void *)vertIdxB, (void *)vertC);
        ApplyDeferredDrawArgs();
        idxFirst = origin + dataPointer->thirdIndex;
        vertIdxB = origin + dataPointer->secondIndex;
        vertC = origin + dataPointer->fourthIndex;
        Gfx_PsxStoreClearFlag(&state);
        if ((state & 0x60000) == 0) {
            if ((mesh->flags & 0x20) != 0) {
                enabled = 1;
            } else {
                Gfx_PsxStoreFrontFacing(&enabled);
            }
            if (enabled >= 0) {
                SetPendingResourceHandle((GfxPsxShortVertexSlot *)(origin + dataPointer->colorOffset));
                ApplyPendingResourceHandle();
                Gfx_ReadTransformOrderingDepth2(&byteBytes);
                packetB->tag = 0x9000000;
                packetB->primWord = dataPointer->primWord;
                packetB->uvWord1 = dataPointer->uvWord1;
                packetB->uvWord2 = dataPointer->uvWord2;
                packetB->firstIndex = dataPointer->firstIndex;
                packetB->flags = flags;
                if ((mesh->flags & 0x80) != 0) {
                    color[0] = dataPointer->packedColor & 0xFF;
                    color[0] = color[0] << 0x10 | 0x2C000000 | color[0] << 8 | color[0];
                    if (mesh->vertexShade != 0) {
                        Gfx_ShadePsxVertexColor((CVECTOR *)color, mesh->vertexShade, &packetB->colorVec);
                        packetB->colorVec.cd = 0x2C;
                    } else {
                        packetB->color = color[0];
                    }
                } else {
                    color[0] = mesh->vertexShade & 0xFF;
                    packetB->color = color[0] << 0x10 | 0x2C000000 | color[0] << 8 | color[0];
                }
                if ((mesh->flags & 8) != 0) {
                    packetB->colorVec.cd |= 2;
                }
                Gfx_DrawPsxPrimitive(packetB);
            }
        }
        dataPointer = (BattleFxRamuhMeshStream *)((char *)dataPointer + 0x14);
    }
    count = dataPointer->countFlags;
    dataPointer = (BattleFxRamuhMeshStream *)((char *)dataPointer + 4);
    triPacketC = (BattleFxRamuhPsxPacket *)packetB;
    idxFirst = origin + dataPointer->countFlags;
    vertIdxB = origin + dataPointer->vertexIndexB;
    vertC = origin + dataPointer->vertexIndexC;
    for (i = 0; i < count; i++) {
        StoreDeferredDrawArgs((void *)idxFirst, (void *)vertIdxB, (void *)vertC);
        ApplyDeferredDrawArgs();
        idxFirst = origin + dataPointer->thirdIndex;
        vertIdxB = origin + dataPointer->secondIndex;
        vertC = origin + dataPointer->fourthIndex;
        Gfx_PsxStoreClearFlag(&state);
        if ((state & 0x60000) == 0) {
            if ((mesh->flags & 0x20) != 0) {
                enabled = 1;
            } else {
                Gfx_PsxStoreFrontFacing(&enabled);
            }
            if (enabled >= 0) {
                triPacketC->tag = 0x6000000;
                Gfx_ReadTransformOrderingDepth2(&byteBytes);
                if (mesh->vertexShade != 0) {
                    Gfx_ShadePsxTriVertexColors((CVECTOR *)&dataPointer->primWord, (CVECTOR *)&dataPointer->color1, (CVECTOR *)&dataPointer->color2, mesh->vertexShade, &triPacketC->colorVec, (CVECTOR *)&triPacketC->uvWord0, (CVECTOR *)&triPacketC->uvWord1);
                } else {
                    triPacketC->primWord = dataPointer->primWord;
                    triPacketC->uvWord0 = dataPointer->color1;
                    triPacketC->uvWord1 = dataPointer->color2;
                }
                if ((mesh->flags & 8) != 0) {
                    triPacketC->colorVec.cd |= 2;
                }
                Gfx_DrawPsxPrimitive(triPacketC);
            }
        }
        dataPointer = (BattleFxRamuhMeshStream *)((char *)dataPointer + 0x14);
    }
    count = dataPointer->countFlags;
    dataPointer = (BattleFxRamuhMeshStream *)((char *)dataPointer + 4);
    primitive = (BattleFxRamuhPsxPacket *)triPacketC;
    idxFirst = origin + dataPointer->countFlags;
    vertIdxB = origin + dataPointer->vertexIndexB;
    vertC = origin + dataPointer->vertexIndexC;
    for (i = 0; i < count; i++) {
        StoreDeferredDrawArgs((void *)idxFirst, (void *)vertIdxB, (void *)vertC);
        ApplyDeferredDrawArgs();
        idxFirst = origin + dataPointer->fourthIndex;
        vertIdxB = origin + dataPointer->vertexOffsetB;
        vertC = origin + dataPointer->vertexOffsetC;
        Gfx_PsxStoreClearFlag(&state);
        if ((state & 0x60000) == 0) {
            if ((mesh->flags & 0x20) != 0) {
                enabled = 1;
            } else {
                Gfx_PsxStoreFrontFacing(&enabled);
            }
            if (enabled >= 0) {
                SetPendingResourceHandle((GfxPsxShortVertexSlot *)(origin + dataPointer->colorOffset));
                ApplyPendingResourceHandle();
                Gfx_ReadTransformOrderingDepth2(&byteBytes);
                primitive->tag = 0x8000000;
                if (mesh->vertexShade != 0) {
                    Gfx_ShadePsxTriVertexColors((CVECTOR *)&dataPointer->primWord, (CVECTOR *)&dataPointer->color1, (CVECTOR *)&dataPointer->color2, mesh->vertexShade, &primitive->colorVec, (CVECTOR *)&primitive->uvWord0, (CVECTOR *)&primitive->uvWord1);
                    Gfx_ShadePsxVertexColor((CVECTOR *)&dataPointer->color3, mesh->vertexShade, (CVECTOR *)&primitive->uvWord2);
                } else {
                    primitive->primWord = dataPointer->primWord;
                    primitive->uvWord0 = dataPointer->color1;
                    primitive->uvWord1 = dataPointer->color2;
                    primitive->uvWord2 = dataPointer->color3;
                }
                if ((mesh->flags & 8) != 0) {
                    primitive->colorVec.cd |= 2;
                }
                Gfx_DrawPsxPrimitive(primitive);
            }
        }
        dataPointer = (BattleFxRamuhMeshStream *)((char *)dataPointer + 0x18);
    }
    return (int)primitive;
}

/*
 * Updates and renders tumbling debris model for Ramuh.
 */
// FUNCTION: FF7 0x00599c3d
void __cdecl BattleFx_SummonRamuhTumblingModelTask(void)
{
    BattleFxScaleHistoryRing *scaleHistoryPtr;
    int frameCount;
    BattleFxRamuhTumbleSlot *task;
    PsxMatrix *matrix;
    BattleFxEulerAngles16 *rotation;

    task = (BattleFxRamuhTumbleSlot *)BATTLE_CURRENT_TASK_SLOT;
    matrix = (PsxMatrix *)Gfx_GetPsxScratchpadPtr(0);
    rotation = (BattleFxEulerAngles16 *)(matrix + 1);
    scaleHistoryPtr = (BattleFxScaleHistoryRing *)((int)rotation + 8);
    frameCount = task->frameCount;
    if (frameCount < 8) {
        g_BattleSummonRamuhTransformMatrix1.flagWord = 0x80;
        g_BattleSummonRamuhTransformMatrix1.fixedFraction = 0;
        g_BattleSummonRamuhTransformMatrix1.fieldPtr = Gfx_ModelTableGetRenderObject(2, g_BattleSummonRamuhLoadedRes);
    } else {
        frameCount -= 8;
        if (frameCount < 4) {
            g_BattleSummonRamuhTransformMatrix1.flagWord = 0x88;
            g_BattleSummonRamuhTransformMatrix1.fixedFraction = (frameCount << 12) / 4;
            g_BattleSummonRamuhTransformMatrix1.fieldPtr = Gfx_ModelTableGetRenderObject(3, g_BattleSummonRamuhLoadedRes);
        } else {
            task->ownerSlot = BATTLE_TASK_FREE;
            return;
        }
    }
    rotation->angleX = task->rotX << 4;
    rotation->angleY = task->rotY << 4;
    rotation->angleZ = task->rotZ << 4;
    RotMatrix((SVECTOR *)rotation, matrix);
    scaleHistoryPtr->historyNewest = task->historyNewest;
    scaleHistoryPtr->historyMiddle = scaleHistoryPtr->historyNewest;
    scaleHistoryPtr->historyOldest = scaleHistoryPtr->historyMiddle;
    ScaleMatrix(matrix, scaleHistoryPtr);
    matrix->t[0] = task->posX;
    matrix->t[1] = task->posY;
    matrix->t[2] = task->posZ;
    MultiplyMatrix(&g_BattleSummonRamuhBasisMatrix, matrix, matrix);
    MultiplyMatrix(&g_BattleCameraTransform, matrix, matrix);
    SetRotMatrix(matrix);
    SetTransMatrix(matrix);
    g_BattleOverlayDrawListHead = BattleFx_SubmitModelDraw((BattleFxModelDraw *)&g_BattleSummonRamuhTransformMatrix1.fieldPtr, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleOverlayDrawListHead);
    if (g_BattleIsPaused == 0) {
        (task->frameCount)++;
        task->posX += task->velocityX;
        task->posY += task->velocityY;
        task->posZ += task->velocityZ;
        task->rotX += task->rotVelX;
        task->rotY += task->rotVelY;
        task->rotZ += task->rotVelZ;
    }
}

/*
 * Updates and renders billboard spark sprite for Ramuh.
 */
// FUNCTION: FF7 0x00599ea3
void __cdecl BattleFx_SummonRamuhBillboardSpriteTask(void)
{
    BattleFxRamuhBillboardSpriteTask *task;

    task = (BattleFxRamuhBillboardSpriteTask *)BATTLE_CURRENT_TASK_SLOT;
    g_BattleSummonRamuhTransformMatrix1.spriteGroup = (BattleFxSpriteGroup *)Gfx_ModelTableGetLoadedRecord(5, g_BattleSummonRamuhLoadedRes);
    g_BattleSummonRamuhTransformMatrix1.drawObj = Gfx_ModelTableGetSpriteObject(5, g_BattleSummonRamuhLoadedRes);
    BattleFx_InstallBillboardMatrix((void *)((int)task + 4), (short)task->scale, 0xFFFFFC18);
    (*(short *)((char *)&g_BattleSummonRamuhRotAngles2 + 0x4)) = task->spriteIndex;
    g_BattleOverlayDrawListHead = BattleFx_SubmitSpriteDraw(&g_BattleSummonRamuhTransformMatrix1.spriteGroup, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleOverlayDrawListHead);
    if (g_BattleIsPaused == 0 && g_BattleSummonRamuhTransformMatrix1.spriteGroup != 0) {
        (task->spriteIndex)++;
        if (task->spriteIndex >= g_BattleSummonRamuhTransformMatrix1.spriteGroup->header->frameCount) {
            task->ownerSlot = BATTLE_TASK_FREE;
        }
    }
}

/*
 * Computes mesh vertex coordinate deltas between two Ramuh poses.
 */
// FUNCTION: FF7 0x00599f7a
void __cdecl BattleFx_SummonRamuhComputeMeshVertexDeltas(Vec3sPacked *poseA, Vec3sPacked *poseB, Vec3sPacked *deltas, int divisor)
{
    int i;

    for (i = 0; i < 136; i++) {
        deltas->vx = (poseB->vx - poseA->vx) / divisor;
        deltas->vy = (poseB->vy - poseA->vy) / divisor;
        deltas->vz = (poseB->vz - poseA->vz) / divisor;
        poseA = (Vec3sPacked *)((char *)poseA + 8);
        poseB = (Vec3sPacked *)((char *)poseB + 8);
        deltas = (Vec3sPacked *)((char *)deltas + 8);
    }
}

/*
 * Accumulates vertex deltas into Ramuh mesh buffer.
 */
// FUNCTION: FF7 0x0059a008
void __cdecl BattleFx_SummonRamuhAddMeshVertexDeltas(Vec3sPacked *dest, Vec3sPacked *deltas)
{
    int i;

    for (i = 0; i < 136; i++) {
        dest->vx += deltas->vx;
        dest->vy += deltas->vy;
        dest->vz += deltas->vz;
        dest = (Vec3sPacked *)((char *)dest + 8);
        deltas = (Vec3sPacked *)((char *)deltas + 8);
    }
}

/*
 * Updates and renders expanding lightning sprite set for Ramuh.
 */
// FUNCTION: FF7 0x0059a07b
void __cdecl BattleFx_SummonRamuhExpandingSpriteSetTask(void)
{
    int frameCount;
    int scale;
    BattleFxExpandingSpriteTask *task;

    task = (BattleFxExpandingSpriteTask *)BATTLE_CURRENT_TASK_SLOT;
    frameCount = task->frameCount;
    if (frameCount < 5) {
        scale = (frameCount << 11) / 5;
    } else {
        task->ownerSlot = -1;
        return;
    }
    BattleFx_InstallBillboardMatrix(&task->billboardMatrix, (short)scale, 0);
    RefreshGlobalTransformState();
    Gfx_SetPsxPrimQuadState(0xB, 4, (GfxPsxSpriteQuadState *)(Gfx_ModelTableGetSpriteObject(11, g_BattleSummonRamuhLoadedRes)));
    Gfx_SetPsxPrimQuadState(0xB, 1, (GfxPsxSpriteQuadState *)(Gfx_ModelTableGetSpriteObject(12, g_BattleSummonRamuhLoadedRes)));
    g_BattleSummonRamuhSpriteFrameTable.flash.recordCount = task->frameCount % (char)g_BattleSummonRamuhResourceDefs[0x64];
    g_BattleOverlayDrawListHead = BattleFx_SummonRamuhDrawPsxSpriteRecordsShift5(&g_BattleSummonRamuhSpriteFrameTable.flash, g_BattleCurrentOrderingTable + BATTLE_OT_AFTER_SORTED_5, 0, g_BattleOverlayDrawListHead);
    if (g_BattleIsPaused == 0) {
        task->frameCount += 1;
    }
}

/*
 * Draws PSX sprite records shifted by 5 bits for Ramuh.
 */
// FUNCTION: FF7 0x0059a179
int __cdecl BattleFx_SummonRamuhDrawPsxSpriteRecordsShift5(BattleFxRamuhPsxSpriteHeader *header, int orderingTable, int depthShift, int packetCursor)
{
    int flags;
    int val;
    short width;
    short h;
    BattleFxRamuhSpriteRecord *pRecord;
    BattleFxRamuhSpriteBlock *blockPointer;
    int index;
    int depthVal;
    int entryCount;
    int padField; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    BattleFxRamuhSpritePacket *packet;

    pRecord = (BattleFxRamuhSpriteRecord *)Gfx_GetPsxScratchpadPtr(0xC0);
    packet = (BattleFxRamuhSpritePacket *)Gfx_GetPsxPacketScratchPtr();
    blockPointer = (BattleFxRamuhSpriteBlock *)(header->blockOffset + 8);
    for (index = 0; index < header->recordCount; index++) {
        blockPointer = (BattleFxRamuhSpriteBlock *)((char *)blockPointer + blockPointer->entryCount * 0xA * 2 + 4);
    }
    entryCount = blockPointer->entryCount;
    blockPointer = (BattleFxRamuhSpriteBlock *)((char *)blockPointer + 4);
    for (index = 0; index < entryCount; index++) {
        width = blockPointer->widthPair & 0xFF;
        h = blockPointer->heightPair & 0xFF;
        pRecord->startX = blockPointer->posX << 5;
        pRecord->posX = pRecord->startX;
        pRecord->endX = blockPointer->posX + width << 5;
        pRecord->targetX = pRecord->endX;
        pRecord->startY = blockPointer->posY << 5;
        pRecord->posY = pRecord->startY;
        pRecord->endY = blockPointer->posY + h << 5;
        pRecord->targetY = pRecord->endY;
        pRecord->vertex3Z = 0;
        pRecord->vertex2Z = 0;
        pRecord->vertex1Z = 0;
        pRecord->posZ = 0;
        depthVal = Gfx_TransformQuadReturnDepth(pRecord, (SVECTOR *)((int)pRecord + 8), (SVECTOR *)((int)pRecord + 0x10), (SVECTOR *)((int)pRecord + 0x18), &val, &flags);
        if ((flags & 0x60000) == 0) {
            packet->packetTag = 0x9000000;
            packet->colorWord = header->colorWord;
            packet->clut = blockPointer->clut;
            packet->tpage = blockPointer->tpage;
            flags = blockPointer->flags;
            if ((flags & 0x200) != 0) {
                width = blockPointer->widthPair >> 8 & 0xFF;
                h = blockPointer->heightPair >> 8 & 0xFF;
            }
            if ((flags & 1) != 0) {
                packet->u0 = blockPointer->texU + width + -1;
                packet->packetU0 = packet->u0;
                packet->u1 = (char)blockPointer->texU;
                packet->packetU1 = packet->u1;
            } else {
                packet->u0 = (char)blockPointer->texU;
                packet->packetU0 = packet->u0;
                packet->u1 = blockPointer->texU + width;
                packet->packetU1 = packet->u1;
            }
            if ((flags & 2) != 0) {
                packet->v0 = blockPointer->texV + h + -1;
                packet->packetV0 = packet->v0;
                packet->v1 = (char)blockPointer->texV;
                packet->packetV1 = packet->v1;
            } else {
                packet->v0 = (char)blockPointer->texV;
                packet->packetV0 = packet->v0;
                packet->v1 = blockPointer->texV + h;
                packet->packetV1 = packet->v1;
            }
            Gfx_DrawPsxPrimitive(packet);
        }
        blockPointer++;
    }
    return (int)packet;
}

/*
 * Updates radial line burst lightning task for Ramuh.
 */
// FUNCTION: FF7 0x0059a498
void __cdecl BattleFx_SummonRamuhRadialLineBurstTask(void)
{
    int billboardScale;
    BattleTaskSlot *taskSlot;
    int cnt;
    int color;

    taskSlot = BATTLE_CURRENT_TASK_SLOT;
    cnt = taskSlot->frameCounter;
    if (cnt < 10) {
        billboardScale = (cnt << 11) / 5;
        color = 0x3200FFFF;
    } else {
        cnt -= 10;
        if (cnt < 5) {
            color = cnt * -0xFF / 5 + 0xFF;
            color = color << 8 | 0x32000000 | color;
            billboardScale = 0x2000 /* 2.0 */;
        } else {
            taskSlot->ownerSlot = BATTLE_TASK_FREE;
            return;
        }
    }
    BattleFx_InstallBillboardMatrix((void *)((int)taskSlot + 4), billboardScale, 0);
    RefreshGlobalTransformState();
    BattleFx_SummonRamuhDrawRadialLineBurst(color);
    if (g_BattleIsPaused == 0) {
        taskSlot->frameCounter += 1;
    }
}

/*
 * Transforms and submits 3D radial line burst geometry for Ramuh.
 */
// FUNCTION: FF7 0x0059a570
void __cdecl BattleFx_SummonRamuhDrawRadialLineBurst(int color)
{
    struct {
        int scratch0;
        int i;
        Vec3sPacked *block;
        struct BattleFxRamuhLineBurstPrim *primitive;
        int scratch1;
        int angle;
        int output;
        int input;
        int projected;
    } frame; /* Stack frame layout: see FRAME UNION in lib/codegen.h. */

    frame.block = (Vec3sPacked *)Gfx_GetPsxScratchpadPtr(0);
    frame.input = (int)frame.block + 8;
    frame.output = frame.input + 4;
    frame.angle = 0;
    frame.block->vx = 0;
    frame.block->vy = 0;
    frame.block->vz = 0;
    frame.scratch0 = ProjectPointHardware(frame.block, (short *)frame.input, &frame.projected, &frame.scratch1) >> 2;
    frame.block->vy = 1600;
    ProjectPointHardware(frame.block, (short *)frame.output, &frame.projected, &frame.scratch1);
    frame.primitive = (struct BattleFxRamuhLineBurstPrim *)Gfx_GetPsxPacketScratchPtr();
    for (frame.i = 0; frame.i < 16; frame.i++) {
        frame.angle += 0x100 /* 22.5 deg */;
        frame.primitive->header = 0x6000000;
        frame.primitive->color0 = color;
        frame.primitive->color2 = 0;
        frame.primitive->color1 = 0;
        frame.primitive->xy0 = *(int *)frame.input;
        frame.primitive->xy1 = *(int *)frame.output;
        frame.block->vx = SinFixed(frame.angle) * 0x640 >> 12;
        frame.block->vy = CosFixed(frame.angle) * 0x640 >> 12;
        ProjectPointHardware(frame.block, (short *)frame.output, &frame.projected, &frame.scratch1);
        frame.primitive->xy2 = *(int *)frame.output;
        /* Retail caller prototype (float, float) -> void preserved for /Od argument promotion on `Gfx_SetBlendFactorPair`. */
        { /* PORT(arm): pass float bits as int through the real (int,int) prototype; hard-float ABI would use s0/s1 */ float z_ = GetLastProjectedNdcZ(), w_ = GetLastProjectedNdcW(); int zb_, wb_; memcpy(&zb_, &z_, 4); memcpy(&wb_, &w_, 4); Gfx_SetBlendFactorPair(zb_, wb_); }
        Gfx_DrawPsxPrimitive(frame.primitive);
    }
    g_BattleOverlayDrawListHead = (int)frame.primitive;
}

/*
 * Spawns eight tumbling model pieces around Ramuh impact.
 */
// FUNCTION: FF7 0x0059a6f2
void __cdecl BattleFx_SummonRamuhSpawnEightModelsTask(void)
{
    int selfAddr;
    int spawnIndex;
    BattleFxRamuhModelSlot *child;

    selfAddr = (int)BATTLE_CURRENT_TASK_SLOT;
    if (g_BattleIsPaused != 0) {
        return;
    }
    for (spawnIndex = 0; spawnIndex < 8; spawnIndex++) {
        child = (BattleFxRamuhModelSlot *)BATTLE_NEW_TASK_SLOT(BattleFx_SummonRamuhScaledSpriteSetBillboardTask);
        child->clearedWordC = 0;
        child->clearedWordB = 0;
        child->clearedWordA = 0;
        child->spinRate = rand() % 0x1B0 - 0x600;
        child->angle = (spawnIndex << 12) / 8 + rand() % 0x100;
        child->angleZ = 0;
    }
    *(short *)selfAddr = 0xFFFF;
}

/*
 * Updates and renders scaled billboard sprite set for Ramuh.
 */
// FUNCTION: FF7 0x0059a7d0
void __cdecl BattleFx_SummonRamuhScaledSpriteSetBillboardTask(void)
{
    int bits;
    BattleFxRamuhScaledSpriteTask *taskSlotPtr;
    BattleFxScaleHistoryRing *scaleHistory;
    int count;
    BattleFxSourcePoint *sourcePoint;
    PsxMatrix *matrix;

    taskSlotPtr = (BattleFxRamuhScaledSpriteTask *)BATTLE_CURRENT_TASK_SLOT;
    g_BattleSummonRamuhSparkQuadTail.quadState = Battle3d_GetSceneRenderObject(3, g_pBattle3dScene);
    matrix = (PsxMatrix *)Gfx_GetPsxScratchpadPtr(0);
    scaleHistory = (BattleFxScaleHistoryRing *)(matrix + 1);
    sourcePoint = (BattleFxSourcePoint *)((int)scaleHistory + 0x10);
    count = taskSlotPtr->frameCount;
    if (count < 2) {
        scaleHistory->historyNewest = count * 0x7000 / 2;
        scaleHistory->historyMiddle = scaleHistory->historyNewest;
        scaleHistory->historyOldest = scaleHistory->historyMiddle;
        g_BattleSummonRamuhSpriteFrameTable.bolt.colorB = (char)0x80;
        g_BattleSummonRamuhSpriteFrameTable.bolt.colorG = g_BattleSummonRamuhSpriteFrameTable.bolt.colorB;
        g_BattleSummonRamuhSpriteFrameTable.bolt.colorR = g_BattleSummonRamuhSpriteFrameTable.bolt.colorG;
    } else {
        count -= 2;
        if (count < 38) {
            scaleHistory->historyNewest = 0x7000 /* 7.0 */;
            scaleHistory->historyMiddle = 0x7000 /* 7.0 */;
            scaleHistory->historyOldest = 0x7000 /* 7.0 */;
            g_BattleSummonRamuhSpriteFrameTable.bolt.colorB = (char)0x80;
            g_BattleSummonRamuhSpriteFrameTable.bolt.colorG = g_BattleSummonRamuhSpriteFrameTable.bolt.colorB;
            g_BattleSummonRamuhSpriteFrameTable.bolt.colorR = g_BattleSummonRamuhSpriteFrameTable.bolt.colorG;
        } else {
            count -= 38;
            if (count < 5) {
                scaleHistory->historyNewest = 0x7000 /* 7.0 */;
                scaleHistory->historyMiddle = 0x7000 /* 7.0 */;
                scaleHistory->historyOldest = 0x7000 /* 7.0 */;
                g_BattleSummonRamuhSpriteFrameTable.bolt.colorB = (char)(count * -0x80 / 5 + 0x80);
                g_BattleSummonRamuhSpriteFrameTable.bolt.colorG = g_BattleSummonRamuhSpriteFrameTable.bolt.colorB;
                g_BattleSummonRamuhSpriteFrameTable.bolt.colorR = g_BattleSummonRamuhSpriteFrameTable.bolt.colorG;
            } else {
                taskSlotPtr->ownerSlot = BATTLE_TASK_FREE;
                return;
            }
        }
    }
    RotMatrix((SVECTOR *)((int)taskSlotPtr + 0xC), matrix);
    matrix->t[0] = g_pBattleSummonRamuhOrigin->angleX;
    matrix->t[1] = g_pBattleSummonRamuhOrigin->angleY;
    matrix->t[2] = g_pBattleSummonRamuhOrigin->angleZ;
    MultiplyMatrix(&g_BattleSummonRamuhBasisMatrix, matrix, matrix);
    MultiplyMatrix(&g_BattleCameraTransform, matrix, matrix);
    Gte_OrthonormaliseFromYAxis((BattleOrthoMatrix *)matrix);
    ScaleMatrix(matrix, scaleHistory);
    SetRotMatrix(matrix);
    SetTransMatrix(matrix);
    RefreshGlobalTransformState();
    g_BattleSummonRamuhSpriteFrameTable.bolt.recordCount = taskSlotPtr->frameCount & 7;
    if (g_BattleSummonRamuhSpriteFrameTable.bolt.recordCount < 4) {
        g_BattleSummonRamuhSpriteFrameTable.bolt.blockOffset = (int)&g_BattleSummonRamuhSpriteColor1;
        Gfx_SetPsxPrimQuadState(0xB, 4, (GfxPsxSpriteQuadState *)(Gfx_ModelTableGetSpriteObject(6, g_BattleSummonRamuhLoadedRes)));
        Gfx_SetPsxPrimQuadState(0xB, 1, (GfxPsxSpriteQuadState *)(Gfx_ModelTableGetSpriteObject(7, g_BattleSummonRamuhLoadedRes)));
    } else {
        g_BattleSummonRamuhSpriteFrameTable.bolt.blockOffset = (int)&g_BattleSummonRamuhSpriteColor2;
        g_BattleSummonRamuhSpriteFrameTable.bolt.recordCount -= 4;
        Gfx_SetPsxPrimQuadState(0xB, 4, (GfxPsxSpriteQuadState *)(Gfx_ModelTableGetSpriteObject(8, g_BattleSummonRamuhLoadedRes)));
        Gfx_SetPsxPrimQuadState(0xB, 1, (GfxPsxSpriteQuadState *)(Gfx_ModelTableGetSpriteObject(9, g_BattleSummonRamuhLoadedRes)));
    }
    g_BattleOverlayDrawListHead = BattleFx_SummonRamuhDrawPsxSpriteRecords(&g_BattleSummonRamuhSpriteFrameTable.bolt, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC,
                                                                     g_BattleOverlayDrawListHead);
    sourcePoint->x = 0;
    sourcePoint->y = (short)0xF840;
    sourcePoint->z = 0;
    RotTransPoint((void *)sourcePoint, g_BattleSummonRamuhSpriteTransform1.translation, &bits);
    SetRotMatrix((PsxMatrix *)g_BattleSummonRamuhSparkQuadTail.matrixHead);
    SetTransMatrix(g_BattleSummonRamuhSparkQuadTail.matrixHead);
    g_BattleOverlayDrawListHead = BattleFx_SubmitSpriteQuadDraw((BattleFxSpriteQuadRequest *)&g_BattleSummonRamuhSpriteFrameTable.sparkOffsetX, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED,
                                                          0xC, g_BattleOverlayDrawListHead);
    if (g_BattleIsPaused == 0) {
        taskSlotPtr->angle += 0x50;
        (taskSlotPtr->frameCount)++;
    }
}

/*
 * Updates and renders fading billboard spark sprite for Ramuh.
 */
// FUNCTION: FF7 0x0059ab54
void __cdecl BattleFx_SummonRamuhFadingBillboardSpriteTask(void)
{
    int frameCount;
    BattleFxPhaseControllerTask *task;

    task = (BattleFxPhaseControllerTask *)BATTLE_CURRENT_TASK_SLOT;
    g_BattleSummonRamuhSpriteTransform1.fieldPtr = Gfx_ModelTableGetLoadedRecord(10, g_BattleSummonRamuhLoadedRes);
    g_BattleSummonRamuhSpriteTransform1.secondPtr = Gfx_ModelTableGetSpriteObject(10, g_BattleSummonRamuhLoadedRes);
    frameCount = task->frameCount;
    if (frameCount < 0) {
        g_BattleSummonRamuhSpriteColor4.colorB = 0x80;
        g_BattleSummonRamuhSpriteColor4.colorG = g_BattleSummonRamuhSpriteColor4.colorB;
        (g_BattleSummonRamuhSpriteColor4.colorR) = g_BattleSummonRamuhSpriteColor4.colorG;
    } else {
        frameCount = frameCount;
        if (frameCount < 20) {
            g_BattleSummonRamuhSpriteColor4.colorB = frameCount * -0x80 / 20 + 0x80;
            g_BattleSummonRamuhSpriteColor4.colorG = g_BattleSummonRamuhSpriteColor4.colorB;
            (g_BattleSummonRamuhSpriteColor4.colorR) = g_BattleSummonRamuhSpriteColor4.colorG;
        } else {
            task->stage = 0xFFFF;
            return;
        }
    }
    BattleFx_InstallBillboardMatrix((void *)((int)task + 4), 0x4000 /* 4.0 */, 0xFFFFFE0C);
    if (g_BattleSummonRamuhSpriteTransform1.fieldPtr != 0) {
        g_BattleSummonRamuhSpriteColor4.frameIndex = task->frameCount % *(int *)((char *)*(int *)g_BattleSummonRamuhSpriteTransform1.fieldPtr + 4);
    } else {
        g_BattleSummonRamuhSpriteColor4.frameIndex = 0;
    }
    g_BattleOverlayDrawListHead = BattleFx_SubmitSpriteDraw(&g_BattleSummonRamuhSpriteTransform1.fieldPtr, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleOverlayDrawListHead);
    if (g_BattleIsPaused == 0) {
        (task->frameCount)++;
    }
}

/*
 * Spawns angled lightning sprites around Ramuh targets.
 */
// FUNCTION: FF7 0x0059ac9d
void __cdecl BattleFx_SummonRamuhSpawnAngledSpritesTask(void)
{
    int spawnIdx;
    BattleTaskSlot *task;
    BattleFxSummonRamuhAngledSprite *child;

    task = BATTLE_CURRENT_TASK_SLOT;
    if (g_BattleIsPaused != 0) {
        return;
    }
    for (spawnIdx = 0; spawnIdx < 2; spawnIdx++) {
        child = (BattleFxSummonRamuhAngledSprite *)BATTLE_NEW_TASK_SLOT(BattleFx_SummonRamuhAngledSpriteTask);
        child->posX = rand() % 2560 - 1280;
        child->posY = rand() % 1920 - 960;
        child->scale = 0x1000 /* 1.0 */;
        child->sizeW = rand() % 3072 + 1024;
    }
    (task->frameCounter)++;
    if (task->frameCounter >= 45) {
        task->ownerSlot = BATTLE_TASK_FREE;
    }
}

/*
 * Updates and renders angled lightning sprite for Ramuh.
 */
// FUNCTION: FF7 0x0059ad7f
void __cdecl BattleFx_SummonRamuhAngledSpriteTask(void)
{
    BattleFxRamuhAngledSprite *a;

    a = (BattleFxRamuhAngledSprite *)BATTLE_CURRENT_TASK_SLOT;
    g_BattleSummonRamuhSpriteColor4.frameTable = Gfx_ModelTableGetLoadedRecord(13, g_BattleSummonRamuhLoadedRes);
    g_BattleSummonRamuhSpriteColor4.spriteValue = Gfx_ModelTableGetSpriteObject(13, g_BattleSummonRamuhLoadedRes);
    g_BattleSummonRamuhAngledSpriteRequest.matrix.m[1][1] = a->color;
    g_BattleSummonRamuhAngledSpriteRequest.matrix.m[0][0] = g_BattleSummonRamuhAngledSpriteRequest.matrix.m[1][1];
    g_BattleSummonRamuhAngledSpriteRequest.matrix.t[0] = a->posX;
    g_BattleSummonRamuhAngledSpriteRequest.matrix.t[1] = a->posY;
    g_BattleSummonRamuhAngledSpriteRequest.matrix.t[2] = a->posZ;
    SetRotMatrix(&g_BattleSummonRamuhAngledSpriteRequest.matrix);
    SetTransMatrix(&g_BattleSummonRamuhAngledSpriteRequest.matrix);
    g_BattleSummonRamuhAngledSpriteRequest.frameIndex = a->frameIndex;
    g_BattleOverlayDrawListHead = BattleFx_SubmitSpriteDraw(&g_BattleSummonRamuhSpriteColor4.frameTable, g_BattleCurrentOrderingTable + BATTLE_OT_AFTER_SORTED_5, 0, g_BattleOverlayDrawListHead);
    if (g_BattleIsPaused == 0) {
        (a->frameIndex)++;
        if (g_BattleSummonRamuhSpriteColor4.frameTable != 0) {
            if (a->frameIndex >= *(int *)(*(int *)g_BattleSummonRamuhSpriteColor4.frameTable + 4)) {
                a->ownerSlot = BATTLE_TASK_FREE;
            }
        }
    }
}

/*
 * Transforms actor attach point into Ramuh effect local space.
 */
// FUNCTION: FF7 0x0059ae98
void __cdecl BattleFx_SummonRamuhTransformAttachPointToEffectSpace(void)
{
    int gteFlags;
    int attachMtx[8];
    VECTOR attachX;

    Battle3d_GetActorAttachMatrix(3, 45, (PsxMatrix *)&g_BattleActorRecords[3].boneNodes5[0x820]);
    Battle_ComposeMatrixRelativeToCamera((short *)&g_BattleCameraTransform, &g_BattleActorRecords[3].boneNodes5[0x820], (PsxMatrix *)attachMtx);
    SetRotMatrix(attachMtx);
    SetTransMatrix(attachMtx);
    RotTransPoint((int *)&g_BattleSummonRamuhModelDrawReq2, &attachX.vx, &gteFlags);
    attachX.vx -= g_BattleSummonRamuhBasisMatrix.transX;
    attachX.vy -= g_BattleSummonRamuhBasisMatrix.transY;
    attachX.vz -= g_BattleSummonRamuhBasisMatrix.transZ;
    TransposeMatrix(&g_BattleSummonRamuhBasisMatrix, attachMtx);
    TransformVectorToInt32((PsxMatrix *)attachMtx, &attachX, &attachX);
    (g_BattleSummonRamuhRotXYZ.angleX) = attachX.vx;
    g_BattleSummonRamuhRotXYZ.y = attachX.vy;
    g_BattleSummonRamuhRotXYZ.z = attachX.vz;
}

/*
 * Configures actor shake amplitude during Ramuh strike.
 */
// FUNCTION: FF7 0x0059af5f
void __cdecl BattleFx_SummonRamuhSetActorShakeAmplitude(int amplitude)
{
    if (amplitude != 0) {
        if (g_BattleSummonRamuhDrawListHandle == 0) {
            g_BattleSummonRamuhDrawListHandle = (BattleFxSummonRamuhActorShake *)BATTLE_NEW_TASK_SLOT(BattleFx_SummonRamuhActorShakeTask);
        }
        g_BattleSummonRamuhDrawListHandle->shakeX = amplitude;
    } else if (g_BattleSummonRamuhDrawListHandle != 0) {
        g_BattleSummonRamuhDrawListHandle->shakeX = 0xFFFF;
        g_BattleSummonRamuhDrawListHandle = 0;
    }
}

/*
 * Applies decaying position jitter shake to affected actors for Ramuh.
 */
// FUNCTION: FF7 0x0059afbc
void __cdecl BattleFx_SummonRamuhActorShakeTask(void)
{
    BattleFxSummonRamuhActorShake *taskPtr;
    int actorIndex;

    taskPtr = (BattleFxSummonRamuhActorShake *)BATTLE_CURRENT_TASK_SLOT;
    for (actorIndex = 0; actorIndex < 10; actorIndex++) {
        if ((g_BattleSummonRamuhActorIdx & 1 << actorIndex) != 0) {
            if ((taskPtr->frameCount & 1) != 0) {
                g_BattleActorRecords[actorIndex].posX += taskPtr->shakeX;
            } else {
                g_BattleActorRecords[actorIndex].posX -= taskPtr->shakeX;
            }
        }
    }
    if (g_BattleIsPaused == 0) {
        (taskPtr->frameCount)++;
    }
}
} /* extern "C" */
