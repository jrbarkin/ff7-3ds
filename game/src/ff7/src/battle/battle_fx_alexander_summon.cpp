// src/ff7/src/battle/battle_fx_alexander_summon.cpp
// Original: unknown (no retail __FILE__ path names this TU)
// Contents: Runs the Alexander summon sequence: loading and entering the model, its camera script,
//   timeline and screen shakes, morphing mesh, shard and sprite spawners, and the mesh drawing
//   routines. Together they produce the whole effect.

/* C++ TU (retail .cpp); extern "C" keeps C symbol linkage. */
#include "lib/enums/sound.h"
#include "ff7/api/battle.h"
#include "ff7/battle_tasks.h"
#include "lib/api/graphics.h"
#include "ff7/api/menu.h"
#include "ff7/types/battle.h"
#include "ff7/types/battle_summon.h"
#include "lib/types/graphics.h"
#include "ff7/enums/battle.h"
#include "lib/codegen.h"
#include "ff7/camera_script.h"
#include <string.h>
#include <stdlib.h>
#include "lib/api/sound.h"
extern "C" {

struct GfxPsxShortVertexSlot;
struct GfxPsxSpriteQuadState;
struct BattleFxModelDraw;
struct BattleFxPsxMeshDraw;
struct BattleFxShardQuad;
struct Vec3sPacked;
struct BattleFxProceduralMesh;

// clang-format on

// clang-format off
// GLOBAL: FF7 0x0087b710
unsigned char g_BattleFxAlexanderSummonSfxGroups[64] EXE_DATA;
// GLOBAL: FF7 0x0087b750
int g_BattleSummonAlexanderResourceTable = 0x0087B710;
int g_BattleSummonAlexanderResourceTableHeadPtr[1] = {
    (int)((char *)&g_BattleFxAlexanderSummonSfxGroups + 0x10)
};
// clang-format on

// clang-format off
int g_BattleSummonAlexanderResourceTableDataTail[3] = {
    (int)((char *)&g_BattleFxAlexanderSummonSfxGroups + 0x20), (int)((char *)&g_BattleFxAlexanderSummonSfxGroups + 0x30), 0x0
};
// GLOBAL: FF7 0x0087b768
unsigned char g_BattleSummonAlexanderVertexBlob1[21400] EXE_DATA;
// GLOBAL: FF7 0x00880b00
unsigned char g_BattleSummonAlexanderVertexBlob2[21396] EXE_DATA;
// GLOBAL: FF7 0x00885e98
unsigned char g_BattleSummonAlexanderPoseFrame1[7094] EXE_DATA;
// GLOBAL: FF7 0x00887a50
unsigned char g_BattleSummonAlexanderPoseFrame2[7094] EXE_DATA;
// GLOBAL: FF7 0x00889608
unsigned char g_BattleSummonAlexanderPoseFrame3[7094] EXE_DATA;
// GLOBAL: FF7 0x0088b1c0
unsigned char g_BattleSummonAlexanderPoseFrame4[7094] EXE_DATA;
// GLOBAL: FF7 0x0088cd78
unsigned char g_BattleSummonAlexanderPoseFrame5[7094] EXE_DATA;
// GLOBAL: FF7 0x0088e930
unsigned char g_BattleSummonAlexanderPoseFrame6[7094] EXE_DATA;
// GLOBAL: FF7 0x008904e8
unsigned char g_BattleSummonAlexanderPoseFrame7[7094] EXE_DATA;
// GLOBAL: FF7 0x008920a0
unsigned char g_BattleSummonAlexanderPoseFrame8[7094] EXE_DATA;
// GLOBAL: FF7 0x00893c58
unsigned char g_BattleSummonAlexanderPoseFrame9[7094] EXE_DATA;
// GLOBAL: FF7 0x00895810
unsigned char g_BattleSummonAlexanderPoseFrame10[7094] EXE_DATA;
// GLOBAL: FF7 0x008973c8
unsigned char g_BattleFxAlexanderSummonDataPool[1320] EXE_DATA;
// GLOBAL: FF7 0x008978f0
unsigned int g_BattleSummonAlexanderResourceDefs[75] EXE_DATA = {0, (unsigned int)"FLASH_1.RSD", 0x00000000, 0x00000000, 0x00000000, 0, (unsigned int)"EXP_1.RSD", 0x00000000, 0x00000000, 0x00000000, 0, (unsigned int)"ALEX1.TIM", (unsigned int)"SMOKE_1.SPT", 0x00000000, 0x00000000, 0, (unsigned int)"ALEX2_00.TIM", (unsigned int)"EXP_1A.SPT", 0x00000000, 0x00000000, 0, (unsigned int)"ALEX2_00.TIM", (unsigned int)"EXP_2.SPT", 0x00000000, 0x00000000, 0, (unsigned int)"ALEX2_00.TIM", (unsigned int)"EXP_3.SPT", 0x00000000, 0x00000000, 0, (unsigned int)"ALEX2_00.TIM", (unsigned int)"EXP_4.SPT", 0x00000000, 0x00000000, 0, (unsigned int)"ALEX2_01.TIM", (unsigned int)"EXP_5.SPT", 0x00000000, 0x00000000, 0, (unsigned int)"ALEX2_01.TIM", (unsigned int)"EXP_6.SPT", 0x00000000, 0x00000000, 0, (unsigned int)"ALEX2_01.TIM", (unsigned int)"EXP_7.SPT", 0x00000000, 0x00000000, 0, (unsigned int)"ALEX2_01.TIM", (unsigned int)"EXP_8.SPT", 0x00000000, 0x00000000, 0, (unsigned int)"ALEX2_02.TIM", (unsigned int)"EXP_9.SPT", 0x00000000, 0x00000000, 0, (unsigned int)"ALEX2_02.TIM", (unsigned int)"EXP_10.SPT", 0x00000000, 0x00000000, 0, (unsigned int)"ALEX2_02.TIM", (unsigned int)"EXP_11.SPT", 0x00000000, 0x00000000, 0, (unsigned int)"ALEX2_02.TIM", (unsigned int)"EXP_12.SPT", 0x00000000, 0x00000000};
// GLOBAL: FF7 0x00897a1c
int g_BattleSummonAlexanderOffscreenSlot1 = (-1);
// GLOBAL: FF7 0x00897a20
int g_BattleSummonAlexanderOffscreenSlot2 = (-1);
// GLOBAL: FF7 0x00897a24
int g_BattleSummonAlexanderOffscreenSlot3 = (-1);
// GLOBAL: FF7 0x00897a28
int g_BattleSummonAlexanderOffscreenSlot4 = (-1);
// GLOBAL: FF7 0x00897a30
unsigned char g_BattleSummonAlexanderCameraScript1[288] EXE_DATA;
// GLOBAL: FF7 0x00897b50
unsigned char g_BattleSummonAlexanderCameraScript2[308] EXE_DATA;
unsigned char g_rawData_00897c84[4] = {0x00, 0xfa, 0x00, 0xf8};
/* The matrices around the stage transform: the tail of the camera matrix that starts in the last
 * words of g_BattleSummonAlexanderCameraScript2, then the first four elements of the stage matrix,
 * which ends in g_BattleSummonAlexanderTransformMatrix. */
#pragma pack(push, 2)
typedef struct {
    short cameraMatrixTail[5]; /* m11..m22 */
    int cameraTranslation[3];
    unsigned char pad_16[0x2];
    short stageMatrixHead[4]; /* m00, m01, m02, m10 */
} BattleSummonAlexanderMatrixSeam;
#pragma pack(pop)
// GLOBAL: FF7 0x00897c88
BattleSummonAlexanderMatrixSeam g_BattleSummonAlexanderMatrixSeam EXE_DATA;
// clang-format on

// clang-format off
// GLOBAL: FF7 0x00897ca8
struct BattleFxAlexanderTransform g_BattleSummonAlexanderTransformMatrix EXE_DATA;
// GLOBAL: FF7 0x00897cc8
unsigned int g_BattleSummonAlexanderMeshSourceDescriptor[4] EXE_DATA = {(unsigned int)&g_BattleSummonAlexanderVertexBlob1, 0, 0, 0};
// GLOBAL: FF7 0x00897cd8
PsxMatrix g_BattleSummonAlexanderInitialMatrix EXE_DATA;
// GLOBAL: FF7 0x00897cf8
unsigned int g_BattleSummonAlexanderPoseTable[12] = {(unsigned int)&g_BattleSummonAlexanderPoseFrame1, (unsigned int)&g_BattleSummonAlexanderPoseFrame2, (unsigned int)&g_BattleSummonAlexanderPoseFrame3, (unsigned int)&g_BattleSummonAlexanderPoseFrame4, (unsigned int)&g_BattleSummonAlexanderPoseFrame5, (unsigned int)&g_BattleSummonAlexanderPoseFrame6, (unsigned int)&g_BattleSummonAlexanderPoseFrame7, (unsigned int)&g_BattleSummonAlexanderPoseFrame8, (unsigned int)&g_BattleSummonAlexanderPoseFrame9, (unsigned int)&g_BattleSummonAlexanderPoseFrame10, 0, 0};
// GLOBAL: FF7 0x00897d28
struct BattleSummonAlexanderSpriteRequest1 g_BattleSummonAlexanderSpriteRequest1 EXE_DATA;
unsigned char g_rawData_00897d3c[4] = {0x20, 0x00, 0x00, 0x00};
// clang-format on

// clang-format off
// GLOBAL: FF7 0x00897d40
int g_BattleSummonAlexanderResourceSubTable = 0x008973C8;
int g_BattleSummonAlexanderResourceSubTableHeadPtr[1] = {
    (int)((char *)&g_BattleFxAlexanderSummonDataPool + 0x1b8)
};
// clang-format on

// clang-format off
// GLOBAL: FF7 0x00897d48
int g_BattleSummonAlexanderSubTableDesc[4] = {
    (int)((char *)&g_BattleFxAlexanderSummonDataPool + 0x370), 0x0, 0x0, 0x0
};
// GLOBAL: FF7 0x00897d58
BattleFxQuadCornerColors g_BattleSummonAlexanderSpriteRequest2 EXE_DATA;
// GLOBAL: FF7 0x00897d60
struct BattleSummonAlexanderDefaultPosition g_BattleSummonAlexanderDefaultPosition EXE_DATA;
unsigned char g_rawData_00897d6c[4] = {0xc4, 0x09, 0x00, 0x00};
// GLOBAL: FF7 0x00897d70
struct BattleSummonAlexanderModelRequest g_BattleSummonAlexanderModelDrawRequest EXE_DATA;
unsigned char g_rawData_00897d84[4] = {0x20, 0x00, 0x00, 0x00};
// GLOBAL: FF7 0x00897d88
unsigned char g_rawData_00897d88[152] EXE_DATA;
// clang-format on

// clang-format off
// GLOBAL: FF7 0x00897e20
struct BattleSummonAlexanderAnimConfig g_BattleSummonAlexanderAnimConfig EXE_DATA;
unsigned char g_rawData_00897e3c[4] = {0x20, 0x00, 0x00, 0x00};
// clang-format on

// clang-format off
// GLOBAL: FF7 0x00897e40
short g_BattleSummonAlexanderScaleFixed12 = 4096;
// GLOBAL: FF7 0x00897e48
short g_BattleSummonAlexanderScaleVector[4] EXE_DATA;
// GLOBAL: FF7 0x00897e50
short g_BattleSummonAlexanderScaleFactor = 4096;
// GLOBAL: FF7 0x00897e58
unsigned char g_rawData_00897e58[8] EXE_DATA;
// GLOBAL: FF7 0x00897e60
int g_BattleSummonAlexanderBoneIndices[12] EXE_DATA;
// GLOBAL: FF7 0x00897e90
BattleFxMatrixBuildDesc g_BattleSummonAlexanderMatrixConfig EXE_DATA;
// GLOBAL: FF7 0x00897ea0
int g_BattleSummonAlexanderBaseDistance = 10240;
// GLOBAL: FF7 0x00897ea8
struct BattleSummonAlexanderEffectDescriptor2 g_BattleSummonAlexanderEffectDescriptor2 EXE_DATA;
unsigned char g_rawData_00897ecc[4] = {0x20, 0x00, 0x00, 0x00};
// clang-format on

// clang-format off
// GLOBAL: FF7 0x00897ed0
int g_BattleSummonAlexanderResourceSubTable2 = 0x008973C8;
int g_BattleSummonAlexanderResourceSubTable2HeadPtr[1] = {
    (int)((char *)&g_BattleFxAlexanderSummonDataPool + 0x1b8)
};
// clang-format on

// clang-format off
// GLOBAL: FF7 0x00897ed8
int g_BattleSummonAlexanderSubTableDesc2[6] EXE_DATA = {
    (int)((char *)&g_BattleFxAlexanderSummonDataPool + 0x370), 0x0, 0, 0, 0, 0
};
// clang-format on
#pragma intrinsic(memset)
#pragma intrinsic(memcpy)


// When the engine context exists and the Alexander cache is empty, builds SUMMON/ALEXAND with a
// default-duration record, creates resource type 15 using g_BattleSummonAlexanderResourceDefs, and registers g_BattleSummonAlexanderResourceTable
// sound groups.
// FUNCTION: FF7 0x005013f0
void __cdecl BattleFx_SummonLoadResAlexander(void)
{
    GfxModelTableBank *newSceneField;
    GfxResourceRequest requestSlot;
    int kind;
    char pathText[200];
    GfxResourceRequest *pRequest;
    int resourceTable;

    if (g_pBattle3dScene != 0 && g_BattleSummonAlexanderTableCursor == 0) {
        kind = 0xF;
        resourceTable = (int)&g_BattleSummonAlexanderResourceDefs;
        newSceneField = (GfxModelTableBank *)(g_pBattle3dScene->modelTableBank);
        pRequest = &requestSlot;
        Gfx_InitResourceRequest(pRequest);
        pRequest->groupTag = 0;
        // STRING: FF7 0x00898070
        pRequest->resourcePath = (char *)BattleFx_BuildResourcePath("SUMMON/ALEXAND", pathText);
        Gfx_LoadModelTableIfAbsent(kind, resourceTable, pRequest, &g_BattleSummonAlexanderTableCursor, newSceneField);
        SfxRegisterSoundGroups((struct SoundGroup **)&g_BattleSummonAlexanderResourceTable);
    }
}

// Copies 0x5394 bytes from g_BattleSummonAlexanderVertexBlob2 to g_BattleSummonAlexanderVertexBlob1, clears two global word triples and
// g_BattleSummonAlexanderTargetParam1, loads Alexander resources, calls BattleFx_SummonBeginAlexander with both arguments, and returns
// zero.
// FUNCTION: FF7 0x00501491
int __cdecl BattleFx_SummonEnterAlexander(int targetMask, int actorIdx)
{
    int p; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    int q; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */

    memcpy((void *)&g_BattleSummonAlexanderVertexBlob1, (void *)&g_BattleSummonAlexanderVertexBlob2, 21396);
    g_BattleSummonAlexanderBillboardMatrix.transZ = 0;
    g_BattleSummonAlexanderBillboardMatrix.transY = g_BattleSummonAlexanderBillboardMatrix.transZ;
    g_BattleSummonAlexanderBillboardMatrix.transX = g_BattleSummonAlexanderBillboardMatrix.transY;
    g_BattleSummonAlexanderRotationZ = 0;
    ((BattleFxTimeDamageOrbitRing *)&g_BattleSummonAlexanderDword)->screenY = g_BattleSummonAlexanderRotationZ;
    ((BattleFxTimeDamageOrbitRing *)&g_BattleSummonAlexanderDword)->screenX = ((BattleFxTimeDamageOrbitRing *)&g_BattleSummonAlexanderDword)->screenY;
    g_BattleSummonAlexanderTargetParam1 = 0;
    BattleFx_SummonLoadResAlexander();
    BattleFx_SummonBeginAlexander(targetMask, actorIdx);
    return 0;
}

// Finds the selected actor-mask XZ bounding-box midpoint and writes midpoint Z plus 5000 when below
// the actorIndex actor Z, otherwise minus 5000, setting rotation 0x800 only in the first branch.
// Builds the matrix, calls BattleFx_SummonAlexanderClearCallbackRecords, schedules
// BattleFx_SummonAlexanderRunCallbackRecordsTask, chooses camera script
// g_BattleSummonAlexanderCameraScript1 or g_BattleSummonAlexanderCameraScript2 with rand,
// schedules BattleFx_SummonAlexanderTimelineTask and sets flag mask eight.
// Original native stack layout supplies midpoint Z through the third centroid output short into p;
// separately declared C locals do not guarantee this adjacency.
// FUNCTION: FF7 0x00501514
void __cdecl BattleFx_SummonBeginAlexander(int targetMask, int actorIdx)
{
    SVECTOR centroid;

    Battle_GetActorMaskCentroid(g_BattleSummonAlexanderTimer = targetMask, &centroid.vx);
    if (centroid.vz < g_BattleActorRecords[actorIdx].posZ) {
        ((BattleFxTimeDamageOrbitRing *)&g_BattleSummonAlexanderDword)->screenY = 2048;
        g_BattleSummonAlexanderBillboardMatrix.transZ = centroid.vz + 5000;
    } else {
        g_BattleSummonAlexanderBillboardMatrix.transZ = centroid.vz - 5000;
    }
    RotMatrix((SVECTOR *)&g_BattleSummonAlexanderDword, &(g_BattleSummonAlexanderBillboardMatrix.rotation));
    BattleFx_SummonAlexanderClearCallbackRecords();
    Battle_AllocateResourceSlot(BattleFx_SummonAlexanderRunCallbackRecordsTask);
    if ((rand() & 0x100) != 0) {
        BattleFx_AlexanderSpawnCameraScript(&g_BattleSummonAlexanderCameraScript1, &(g_BattleSummonAlexanderBillboardMatrix.rotation), actorIdx);
    } else {
        BattleFx_AlexanderSpawnCameraScript(&g_BattleSummonAlexanderCameraScript2, &(g_BattleSummonAlexanderBillboardMatrix.rotation), actorIdx);
    }
    Battle_AllocateResourceSlot(BattleFx_SummonAlexanderTimelineTask);
    g_BattleStageHideFlags |= 8;
}

// Allocates a task slot for BattleFx_AlexanderRunCameraScript and fills it in. The script and
// matrix pointers are stored as 32-bit values in scriptData and matrixPtr, and the actor index is
// stored as a word in actorIdx.
// FUNCTION: FF7 0x005015f7
void __cdecl BattleFx_AlexanderSpawnCameraScript(void *script, void *matrix, int actorIndex)
{
    BattleFxGreatGospelCameraSlot *slot;

    slot = (BattleFxGreatGospelCameraSlot *)BATTLE_NEW_TASK_SLOT(BattleFx_AlexanderRunCameraScript);
    slot->scriptData = (int)script;
    slot->matrixPtr = (int)matrix;
    slot->actorIdx = actorIndex;
}

// Runs the camera script of the Alexander summon as a battle task, and does nothing while
// g_BattleIsPaused is set. Each loop pass reads one opcode from the task's script cursor. The mode
// is the opcode with bits 0xC0 cleared, and bit 0x40 chooses which actor's state the mode applies
// to: the main actor when set, the target actor otherwise. The loop continues while either actor is
// not ready. Unreferenced local arrays preserve the retail VC5 /Od stack frame layout.
// FUNCTION: FF7 0x00501637
void __cdecl BattleFx_AlexanderRunCameraScript(void)
{
    int pass;
    short opcode;
    int padField[42]; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    int padHole[6]; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    int unusedPad[16]; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    Vec3sPacked *offsetVec;
    int pOut;
    SVECTOR *scriptBlockPtr;
    int easing;
    BattleFxTimelineScriptTask *task;
    BattleFxDebrisSpawnTask *dirVec;

    task = (BattleFxTimelineScriptTask *)BATTLE_CURRENT_TASK_SLOT;
    scriptBlockPtr = (SVECTOR *)Gfx_GetPsxScratchpadPtr(0);
    offsetVec = (Vec3sPacked *)((int)scriptBlockPtr + 8);
    dirVec = (BattleFxDebrisSpawnTask *)((int)offsetVec + 8);
    if (g_BattleIsPaused == 0) {
        if (task->initialized == 0) {
            (g_BattleSummonAlexanderActor.stepCount) = 0;
            (g_BattleSummonAlexanderTargetActor.stepCount) = 0;
            (g_BattleSummonAlexanderActor.attachPoint) = 0xFFFF;
            (g_BattleSummonAlexanderTargetActor.attachPoint) = 0xFFFF;
            task->initialized = 1;
        }
        while ((g_BattleSummonAlexanderActor.stepCount) == 0 || (g_BattleSummonAlexanderTargetActor.stepCount) == 0) {
            opcode = *task->script;
            task->script++;
            if ((opcode & SUMMON_CAMERA_OP_EYE) != 0) {
                g_BattleSummonAlexanderCameraState = &g_BattleSummonAlexanderActor;
                g_BattleSummonAlexanderCameraScratch = (struct BattleFxCameraBasisScratch *)&g_BattleSummonAlexanderTargetActor;
            } else {
                g_BattleSummonAlexanderCameraState = &g_BattleSummonAlexanderTargetActor;
                g_BattleSummonAlexanderCameraScratch = (struct BattleFxCameraBasisScratch *)&g_BattleSummonAlexanderActor;
            }
            g_BattleSummonAlexanderCameraState->mode = opcode & ~0xC0;
            switch (g_BattleSummonAlexanderCameraState->mode) {
            case SUMMON_CAMERA_WAIT:
                g_BattleSummonAlexanderCameraState->stepCount = BattleFx_AlexanderReadCameraScriptOperand(&task->script);
                break;
            case SUMMON_CAMERA_SET_POSITION:
                g_BattleSummonAlexanderCameraState->posX = *task->script;
                task->script++;
                g_BattleSummonAlexanderCameraState->posY = *task->script;
                task->script++;
                g_BattleSummonAlexanderCameraState->posZ = *task->script;
                task->script++;
                break;
            case SUMMON_CAMERA_MOVE_LINEAR:
                g_BattleSummonAlexanderCameraState->stepCount = BattleFx_AlexanderReadCameraScriptOperand(&task->script);
                g_BattleSummonAlexanderCameraState->stepX = (*task->script - g_BattleSummonAlexanderCameraState->posX) / g_BattleSummonAlexanderCameraState->stepCount;
                task->script++;
                g_BattleSummonAlexanderCameraState->stepY = (*task->script - g_BattleSummonAlexanderCameraState->posY) / g_BattleSummonAlexanderCameraState->stepCount;
                task->script++;
                g_BattleSummonAlexanderCameraState->stepZ = (*task->script - g_BattleSummonAlexanderCameraState->posZ) / g_BattleSummonAlexanderCameraState->stepCount;
                task->script++;
                break;
            case SUMMON_CAMERA_MOVE_ORBIT:
                scriptBlockPtr->vx = g_BattleSummonAlexanderCameraScratch->posX - g_BattleSummonAlexanderCameraState->posX;
                scriptBlockPtr->vy = g_BattleSummonAlexanderCameraScratch->posY - g_BattleSummonAlexanderCameraState->posY;
                scriptBlockPtr->vz = g_BattleSummonAlexanderCameraScratch->posZ - g_BattleSummonAlexanderCameraState->posZ;
                g_BattleSummonAlexanderCameraState->progress = SqrtToInt(scriptBlockPtr->vx * scriptBlockPtr->vx + scriptBlockPtr->vy * scriptBlockPtr->vy + scriptBlockPtr->vz * scriptBlockPtr->vz);
                g_BattleSummonAlexanderCameraState->delta = g_BattleSummonAlexanderCameraState->pos;
                g_BattleSummonAlexanderCameraState->stepCount = BattleFx_AlexanderReadCameraScriptOperand(&task->script);
                scriptBlockPtr->vx = *task->script;
                task->script++;
                scriptBlockPtr->vy = *task->script;
                task->script++;
                scriptBlockPtr->vz = *task->script;
                task->script++;
                g_BattleSummonAlexanderCameraState->stepX = (scriptBlockPtr->vx - g_BattleSummonAlexanderCameraState->posX) / g_BattleSummonAlexanderCameraState->stepCount;
                g_BattleSummonAlexanderCameraState->stepY = (scriptBlockPtr->vy - g_BattleSummonAlexanderCameraState->posY) / g_BattleSummonAlexanderCameraState->stepCount;
                g_BattleSummonAlexanderCameraState->stepZ = (scriptBlockPtr->vz - g_BattleSummonAlexanderCameraState->posZ) / g_BattleSummonAlexanderCameraState->stepCount;
                switch (g_BattleSummonAlexanderCameraScratch->mode) {
                case SUMMON_CAMERA_MOVE_LINEAR:
                    /* The original reads the other track's steps 4 bytes past stepX, stepY and stepZ
                     * (BattleFxCameraBasisScratch is that view); kept as it is. */
                    offsetVec->vx = g_BattleSummonAlexanderCameraScratch->posX + g_BattleSummonAlexanderCameraScratch->frameCounter * g_BattleSummonAlexanderCameraScratch->velocity;
                    offsetVec->vy = g_BattleSummonAlexanderCameraScratch->posY + g_BattleSummonAlexanderCameraScratch[1].mode * g_BattleSummonAlexanderCameraScratch->velocity;
                    offsetVec->vz = g_BattleSummonAlexanderCameraScratch->posZ + g_BattleSummonAlexanderCameraScratch[1].velocity * g_BattleSummonAlexanderCameraScratch->velocity;
                    break;
                default:
                    offsetVec->vx = g_BattleSummonAlexanderCameraScratch->posX;
                    offsetVec->vy = g_BattleSummonAlexanderCameraScratch->posY;
                    offsetVec->vz = g_BattleSummonAlexanderCameraScratch->posZ;
                }
                scriptBlockPtr->vx -= offsetVec->vx;
                scriptBlockPtr->vy -= offsetVec->vy;
                scriptBlockPtr->vz -= offsetVec->vz;
                g_BattleSummonAlexanderCameraState->stepSize = (SqrtToInt(scriptBlockPtr->vx * scriptBlockPtr->vx + scriptBlockPtr->vy * scriptBlockPtr->vy + scriptBlockPtr->vz * scriptBlockPtr->vz) - g_BattleSummonAlexanderCameraState->progress) / g_BattleSummonAlexanderCameraState->stepCount;
                break;
            case SUMMON_CAMERA_MOVE_ACCEL:
                g_BattleSummonAlexanderCameraState->stepCount = BattleFx_AlexanderReadCameraScriptOperand(&task->script);
                scriptBlockPtr->vx = *task->script - g_BattleSummonAlexanderCameraState->posX;
                task->script++;
                scriptBlockPtr->vy = *task->script - g_BattleSummonAlexanderCameraState->posY;
                task->script++;
                scriptBlockPtr->vz = *task->script - g_BattleSummonAlexanderCameraState->posZ;
                task->script++;
                g_BattleSummonAlexanderCameraState->deltaX = (scriptBlockPtr->vx - g_BattleSummonAlexanderCameraState->stepX * g_BattleSummonAlexanderCameraState->stepCount << 1) / (g_BattleSummonAlexanderCameraState->stepCount * g_BattleSummonAlexanderCameraState->stepCount);
                g_BattleSummonAlexanderCameraState->deltaY = (scriptBlockPtr->vy - g_BattleSummonAlexanderCameraState->stepY * g_BattleSummonAlexanderCameraState->stepCount << 1) / (g_BattleSummonAlexanderCameraState->stepCount * g_BattleSummonAlexanderCameraState->stepCount);
                g_BattleSummonAlexanderCameraState->deltaZ = (scriptBlockPtr->vz - g_BattleSummonAlexanderCameraState->stepZ * g_BattleSummonAlexanderCameraState->stepCount << 1) / (g_BattleSummonAlexanderCameraState->stepCount * g_BattleSummonAlexanderCameraState->stepCount);
                break;
            case SUMMON_CAMERA_MOVE_EASED:
                g_BattleSummonAlexanderCameraState->stepCount = BattleFx_AlexanderReadCameraScriptOperand(&task->script);
                g_BattleSummonAlexanderCameraState->progress = 0;
                g_BattleSummonAlexanderCameraState->stepSize = 4096 / g_BattleSummonAlexanderCameraState->stepCount;
                g_BattleSummonAlexanderCameraState->deltaX = g_BattleSummonAlexanderCameraState->posX;
                g_BattleSummonAlexanderCameraState->deltaY = g_BattleSummonAlexanderCameraState->posY;
                g_BattleSummonAlexanderCameraState->deltaZ = g_BattleSummonAlexanderCameraState->posZ;
                g_BattleSummonAlexanderCameraState->stepX = *task->script - g_BattleSummonAlexanderCameraState->posX;
                task->script++;
                g_BattleSummonAlexanderCameraState->stepY = *task->script - g_BattleSummonAlexanderCameraState->posY;
                task->script++;
                g_BattleSummonAlexanderCameraState->stepZ = *task->script - g_BattleSummonAlexanderCameraState->posZ;
                task->script++;
                break;
            case SUMMON_CAMERA_ATTACH_BONE:
                if ((g_BattleSummonAlexanderCameraState->attachPoint = *task->script++) == 0) {
                    g_BattleSummonAlexanderCameraState->attachPoint = task->scriptWord;
                }
                g_BattleSummonAlexanderCameraState->attachIndex = *task->script;
                task->script++;
                break;
            case SUMMON_CAMERA_DETACH:
                g_BattleSummonAlexanderCameraState->attachPoint = 0xFFFF;
                break;
            case SUMMON_CAMERA_HOLD_OUTPUT:
                g_BattleSummonAlexanderCameraState->stepCount = BattleFx_AlexanderReadCameraScriptOperand(&task->script);
                break;
            default:
                task->ownerSlot = BATTLE_TASK_FREE;
                return;
            }
        }
        g_BattleSummonAlexanderCameraState = &g_BattleSummonAlexanderActor;
        g_BattleSummonAlexanderCameraScratch = (struct BattleFxCameraBasisScratch *)&g_BattleSummonAlexanderTargetActor;
        for (pass = 0; pass < 2; pass++) {
            switch (g_BattleSummonAlexanderCameraState->mode) {
            case SUMMON_CAMERA_WAIT:
                break;
            case SUMMON_CAMERA_MOVE_ACCEL:
                g_BattleSummonAlexanderCameraState->stepX += g_BattleSummonAlexanderCameraState->deltaX;
                g_BattleSummonAlexanderCameraState->stepY += g_BattleSummonAlexanderCameraState->deltaY;
                g_BattleSummonAlexanderCameraState->stepZ += g_BattleSummonAlexanderCameraState->deltaZ;
            case SUMMON_CAMERA_MOVE_LINEAR:
                g_BattleSummonAlexanderCameraState->posX += g_BattleSummonAlexanderCameraState->stepX;
                g_BattleSummonAlexanderCameraState->posY += g_BattleSummonAlexanderCameraState->stepY;
                g_BattleSummonAlexanderCameraState->posZ += g_BattleSummonAlexanderCameraState->stepZ;
                break;
            case SUMMON_CAMERA_MOVE_ORBIT:
                g_BattleSummonAlexanderCameraState->deltaX += g_BattleSummonAlexanderCameraState->stepX;
                g_BattleSummonAlexanderCameraState->deltaY += g_BattleSummonAlexanderCameraState->stepY;
                g_BattleSummonAlexanderCameraState->deltaZ += g_BattleSummonAlexanderCameraState->stepZ;
                g_BattleSummonAlexanderCameraState->progress += g_BattleSummonAlexanderCameraState->stepSize;
                dirVec->offsetX = g_BattleSummonAlexanderCameraScratch->posX - g_BattleSummonAlexanderCameraState->deltaX;
                dirVec->offsetY = g_BattleSummonAlexanderCameraScratch->posY - g_BattleSummonAlexanderCameraState->deltaY;
                dirVec->offsetZ = g_BattleSummonAlexanderCameraScratch->posZ - g_BattleSummonAlexanderCameraState->deltaZ;
                VectorNormalToSVector((int *)dirVec, (short *)scriptBlockPtr);
                g_BattleSummonAlexanderCameraState->posX = g_BattleSummonAlexanderCameraScratch->posX - (scriptBlockPtr->vx * g_BattleSummonAlexanderCameraState->progress >> 12);
                g_BattleSummonAlexanderCameraState->posY = g_BattleSummonAlexanderCameraScratch->posY - (scriptBlockPtr->vy * g_BattleSummonAlexanderCameraState->progress >> 12);
                g_BattleSummonAlexanderCameraState->posZ = g_BattleSummonAlexanderCameraScratch->posZ - (scriptBlockPtr->vz * g_BattleSummonAlexanderCameraState->progress >> 12);
                break;
            case SUMMON_CAMERA_MOVE_EASED:
                g_BattleSummonAlexanderCameraState->progress += g_BattleSummonAlexanderCameraState->stepSize;
                easing = g_BattleSummonAlexanderCameraState->progress;
                easing = SinFixed(SinFixed(easing / 4) / 4);
                g_BattleSummonAlexanderCameraState->posX = g_BattleSummonAlexanderCameraState->deltaX + (g_BattleSummonAlexanderCameraState->stepX * easing >> 12);
                g_BattleSummonAlexanderCameraState->posY = g_BattleSummonAlexanderCameraState->deltaY + (g_BattleSummonAlexanderCameraState->stepY * easing >> 12);
                g_BattleSummonAlexanderCameraState->posZ = g_BattleSummonAlexanderCameraState->deltaZ + (g_BattleSummonAlexanderCameraState->stepZ * easing >> 12);
            }
            (g_BattleSummonAlexanderCameraState->stepCount)--;
            g_BattleSummonAlexanderCameraState = &g_BattleSummonAlexanderTargetActor;
            g_BattleSummonAlexanderCameraScratch = (struct BattleFxCameraBasisScratch *)&g_BattleSummonAlexanderActor;
        }
    }
    if (task->matrix != 0) {
        if ((g_BattleSummonAlexanderActor.mode) != 8) {
            SetRotMatrix((void *)task->matrix);
            SetTransMatrix((void *)task->matrix);
            if ((g_BattleSummonAlexanderActor.attachPoint) == -1) {
                RotTransPoint(&(g_BattleSummonAlexanderActor.pos.lo), (int *)dirVec, &pOut);
                g_BattleCameraPosition.cameraPosX = *(short *)&dirVec->offsetX;
                g_BattleCameraPosition.cameraPosY = *(short *)&dirVec->offsetY;
                g_BattleCameraPosZ = *(short *)&dirVec->offsetZ;
            } else {
                RotateSVectorByInstalledMatrix(&(g_BattleSummonAlexanderActor.pos.lo), dirVec);
                if ((g_BattleSummonAlexanderActor.attachIndex) != -1) {
                    Battle_GetBoneWorldPos((g_BattleSummonAlexanderActor.attachPoint), (g_BattleSummonAlexanderActor.attachIndex), (short *)scriptBlockPtr);
                } else {
                    scriptBlockPtr->vx = g_BattleActorRecords[(g_BattleSummonAlexanderActor.attachPoint)].posX;
                    scriptBlockPtr->vy = g_BattleActorRecords[(g_BattleSummonAlexanderActor.attachPoint)].posY;
                    scriptBlockPtr->vz = g_BattleActorRecords[(g_BattleSummonAlexanderActor.attachPoint)].posZ;
                }
                g_BattleCameraPosition.cameraPosX = dirVec->offsetX + scriptBlockPtr->vx;
                g_BattleCameraPosition.cameraPosY = dirVec->offsetY + scriptBlockPtr->vy;
                g_BattleCameraPosZ = dirVec->offsetZ + scriptBlockPtr->vz;
                SetRotMatrix((void *)task->matrix);
                SetTransMatrix((void *)task->matrix);
            }
        }
        if ((g_BattleSummonAlexanderTargetActor.mode) != 8) {
            if ((g_BattleSummonAlexanderTargetActor.attachPoint) == -1) {
                RotTransPoint(&(g_BattleSummonAlexanderTargetActor.pos.lo), (int *)dirVec, &pOut);
                g_BattleCameraFocalPoint.focalPointX = *(short *)&dirVec->offsetX;
                g_BattleCameraFocalPoint.focalPointY = *(short *)&dirVec->offsetY;
                g_BattleCameraFocusZ = *(short *)&dirVec->offsetZ;
            } else {
                RotateSVectorByInstalledMatrix(&(g_BattleSummonAlexanderTargetActor.pos.lo), dirVec);
                if ((g_BattleSummonAlexanderTargetActor.attachIndex) != -1) {
                    Battle_GetBoneWorldPos((g_BattleSummonAlexanderTargetActor.attachPoint), (g_BattleSummonAlexanderTargetActor.attachIndex), (short *)scriptBlockPtr);
                } else {
                    scriptBlockPtr->vx = g_BattleActorRecords[(g_BattleSummonAlexanderTargetActor.attachPoint)].posX;
                    scriptBlockPtr->vy = g_BattleActorRecords[(g_BattleSummonAlexanderTargetActor.attachPoint)].posY;
                    scriptBlockPtr->vz = g_BattleActorRecords[(g_BattleSummonAlexanderTargetActor.attachPoint)].posZ;
                }
                g_BattleCameraFocalPoint.focalPointX = dirVec->offsetX + scriptBlockPtr->vx;
                g_BattleCameraFocalPoint.focalPointY = dirVec->offsetY + scriptBlockPtr->vy;
                g_BattleCameraFocusZ = dirVec->offsetZ + scriptBlockPtr->vz;
            }
        }
    } else {
        if ((g_BattleSummonAlexanderActor.mode) != 8) {
            *(int *)&g_BattleCameraPosition = (g_BattleSummonAlexanderActor.pos.lo);
            *(int *)&g_BattleCameraPosZ = (g_BattleSummonAlexanderActor.pos.hi);
        }
        if ((g_BattleSummonAlexanderTargetActor.mode) != 8) {
            *(int *)&g_BattleCameraFocalPoint = (g_BattleSummonAlexanderTargetActor.pos.lo);
            *(int *)&g_BattleCameraFocusZ = (g_BattleSummonAlexanderTargetActor.pos.hi);
        }
    }
}

// Reads one short through the cursor pointer held at *cursorPtr and advances that cursor by two
// bytes. A negative value is used as a negated index into the short table at
// &g_BattleSummonAlexanderTable.operandTable and that entry is returned instead. Identical body to
// BattleFx_KjataReadCameraScriptOperand and BattleFx_FatChocoboReadCameraScriptOperand, which
// differ only in the table base.
// FUNCTION: FF7 0x00502546
short __cdecl BattleFx_AlexanderReadCameraScriptOperand(short **cursorPtr)
{
    int value;

    value = **cursorPtr;
    (*cursorPtr)++;
    if (value < 0) {
        value = (&g_BattleSummonAlexanderTable.operandTable)[-value];
    }
    return (short)value;
}

// Mechanical clear: zeroes 0xC8 ints starting at &g_BattleSummonAlexanderVertexBuffer.
// FUNCTION: FF7 0x00502580
void __cdecl BattleFx_SummonAlexanderClearCallbackRecords(void)
{
    int i;

    for (i = 0; i < 200; i++) {
        g_BattleSummonAlexanderVertexBuffer[i] = 0;
    }
}

// Scans two hundred callback entries, invokes each nonnull callback on its stride-0x18 record at
// g_BattleSummonAlexanderParticleBuffer, clears the callback when record word zero becomes -1 and counts surviving entries.
// Retires the owning slot when none survive and g_BattleSecondaryTaskActiveCount is one or less; no pause guard
// appears.
// FUNCTION: FF7 0x005025b3
void __cdecl BattleFx_SummonAlexanderRunCallbackRecordsTask(void)
{
    struct {
        int recordIndex;
        int slot;
        int active;
    } frame; /* Stack frame layout: see FRAME UNION in lib/codegen.h. */

    frame.slot = (int)BATTLE_CURRENT_TASK_SLOT;
    frame.active = 0;
    for (frame.recordIndex = 0; frame.recordIndex < 200; frame.recordIndex++) {
        if (g_BattleSummonAlexanderVertexBuffer[frame.recordIndex] != 0) {
            g_BattleSummonAlexanderVertexBuffer[frame.recordIndex]((int)&g_BattleSummonAlexanderParticleBuffer.records[frame.recordIndex]);
            if (g_BattleSummonAlexanderParticleBuffer.records[frame.recordIndex].state == -1) {
                g_BattleSummonAlexanderVertexBuffer[frame.recordIndex] = 0;
            } else {
                frame.active++;
            }
        }
    }
    if (frame.active == 0 && g_BattleSecondaryTaskActiveCount <= 1) {
        *(short *)frame.slot = -1;
    }
}

// Drives the timeline of the Alexander summon from the task's frameCount. Frame 0x69 resets the red
// and channel fields of the timeline state and starts a fixed-point ramp. Frame 0 queues the
// stage's offscreen requests, and frame 5 starts the morphing mesh, swirling sprite and camera
// shake tasks and sends sound opcode 0x22. Every call first multiplies the camera transform by the
// billboard matrix into the light matrix, even while the battle is paused, and then returns without
// advancing the timeline if it is paused. Branches tested against a constant zero are never taken.
// FUNCTION: FF7 0x0050265e
void __cdecl BattleFx_SummonAlexanderTimelineTask(void)
{
    int heading;
    BattleFxPhaseControllerTask *taskEnt;
    int row;
    BattleFxSummonAlexanderSlot *slotPointer;
    int sourceX, posYValue, rate, vertexSpeed, dropRate, newYMagnitude, offsetZ, stage;
    BattleFxRingWaveSlot *ringRecord;
    int subIndex, nextFillColor, destinationColX, spriteBytesY, lifeLen, workLife, radialDist, span, reach, increment, magAmt, flagWord, liftAmt, bytesX, sourceY, subTimeout, dropAmount, yVel;

    taskEnt = (BattleFxPhaseControllerTask *)BATTLE_CURRENT_TASK_SLOT;
    if ((g_BattleFxSummonAlexanderTimelineTaskInit & 1) == 0) {
        g_BattleFxSummonAlexanderTimelineTaskInit |= 1;
        g_BattleSummonAlexanderOffset = (BattleFxShortOffsetVec *)Gfx_GetPsxScratchpadPtr(0);
    }
    MultiplyMatrix(&g_BattleCameraTransform, &(g_BattleSummonAlexanderBillboardMatrix.rotation), &g_BattleSummonAlexanderLightMatrix);
    if (g_BattleIsPaused != 0) {
        return;
    }
    if (DEAD_IN_RETAIL != 0) {
        destinationColX = g_BattleSummonAlexanderLoadedResTable2 % 512;
        g_BattleSummonAlexanderLoadedResTable2++;
        posYValue = 100;
        bytesX = 256;
        spriteBytesY = 256;
        sourceX = 0;
        sourceY = 0;
        flagWord = 0;
        nextFillColor = 0xFFFFFFFF;
        if (Battle3d_GetOffscreenRenderObject(g_BattleSummonAlexanderOffscreenSlot1) != 0) {
            Gfx_EmitPsxTexturedSpriteQuad(destinationColX, posYValue, bytesX, spriteBytesY, sourceX, sourceY, flagWord, FLOAT_ONE_BITS, nextFillColor, 0, (GfxPsxSpriteQuadState *)Battle3d_GetOffscreenRenderObject(g_BattleSummonAlexanderOffscreenSlot1));
        }
        destinationColX = (g_BattleSummonAlexanderLoadedResTable2 + 256) % 512;
        if (Battle3d_GetOffscreenRenderObject(g_BattleSummonAlexanderOffscreenSlot2) != 0) {
            Gfx_EmitPsxTexturedSpriteQuad(destinationColX, posYValue, bytesX, spriteBytesY, sourceX, sourceY, flagWord, FLOAT_ONE_BITS, nextFillColor, 0, (GfxPsxSpriteQuadState *)Battle3d_GetOffscreenRenderObject(g_BattleSummonAlexanderOffscreenSlot2));
        }
    }
    if (taskEnt->frameCount == 105) {
        g_BattleFxTimelineState.red = 0;
        g_BattleFxTimelineState.channel1 = 0;
        g_BattleFxTimelineState.channel2 = 0;
        Battle_StartFixedPointRamp(0x400, 50);
    }
    stage = taskEnt->frameCount;
    if (stage < 5) {
        if (stage == 0) {
            BattleFx_SummonAlexanderBuildAndQueueStageOffscreenRequests();
        }
    } else {
        stage -= 5;
        if (stage < 10) {
            if (stage == 0) {
                slotPointer = (BattleFxSummonAlexanderSlot *)BATTLE_NEW_TASK_SLOT(BattleFx_SummonAlexanderMorphingMeshTask);
                slotPointer = (BattleFxSummonAlexanderSlot *)BATTLE_NEW_TASK_SLOT(BattleFx_SummonAlexanderSpawnSwirlingSpritesTask);
                slotPointer = (BattleFxSummonAlexanderSlot *)BATTLE_NEW_TASK_SLOT(BattleFx_SummonAlexanderCameraYThenZShakeTask);
            }
            if (stage == 0) {
                Battle_DispatchSfxOpcodeDirect(SOUND_SFX_PLAY_3, 0x40, 0);
            }
        } else {
            stage -= 10;
            if (stage < 30) {
                if (stage == 28) {
                    ringRecord = (BattleFxRingWaveSlot *)Battle_AllocSceneMessage(1);
                    ringRecord->flags = 0;
                    ringRecord->lifetime = 20000;
                    ringRecord->transZ = *(short *)&g_BattleSummonAlexanderBillboardMatrix.transZ;
                    ringRecord->angleY = ((BattleFxTimeDamageOrbitRing *)&g_BattleSummonAlexanderDword)->screenY + 0x800;
                }
                if (stage == 29) {
                    g_BattleActorRecords[3].tintB = 0;
                    g_BattleActorRecords[3].tintG = g_BattleActorRecords[3].tintB;
                    g_BattleActorRecords[3].tintR = g_BattleActorRecords[3].tintG;
                    g_BattleActorRecords[3].tintPhase = 0x1000;
                    Battle_AllocateResourceSlot(BattleFx_SummonAlexanderEaseOffsetsTask);
                }
            } else {
                stage -= 30;
                if (stage < 30) { /* empty first arm: lib/codegen.h */
                } else {
                    stage -= 30;
                    if (stage < 30) {
                        if (stage == 0) {
                            slotPointer = (BattleFxSummonAlexanderSlot *)BATTLE_NEW_TASK_SLOT(BattleFx_SummonAlexanderSpawnShardsTask);
                        }
                        if (stage == 10) {
                            Battle_DispatchSfxOpcodeDirect(SOUND_SFX_PLAY_3, 0x40, 1);
                        }
                    } else {
                        stage -= 30;
                        if (stage < 40) {
                            if (stage == 0) {
                                slotPointer = (BattleFxSummonAlexanderSlot *)BATTLE_NEW_TASK_SLOT(BattleFx_SummonAlexanderSpawnYStepAnimatedSpritesTask);
                            }
                        } else {
                            stage -= 40;
                            if (stage < 10) { /* empty first arm: lib/codegen.h */
                            } else {
                                stage -= 10;
                                if (stage < 35) {
                                    if (stage == 24) {
                                        slotPointer = (BattleFxSummonAlexanderSlot *)BATTLE_NEW_TASK_SLOT(BattleFx_SummonAlexanderCameraDecayShakeTask);
                                    }
                                    if (stage == 24) {
                                        for (row = 0; row < 20; row++) {
                                            for (subIndex = 0; subIndex < 2; subIndex++) {
                                                slotPointer = (BattleFxSummonAlexanderSlot *)BATTLE_NEW_TASK_SLOT(BattleFx_SummonAlexanderDampedDriftSpriteTask);
                                                heading = (row << 12) / 20 + rand() % 0xCC;
                                                slotPointer->heading = *(short *)((char *)&(*(int *)((char *)&g_BattleSummonAlexanderSubTableDesc2 + 0x8)) + subIndex * 8) + (SinFixed(heading) * 0x320 >> 12);
                                                slotPointer->spinRate = 0;
                                                slotPointer->yVel = *(short *)((char *)&(*(int *)((char *)&g_BattleSummonAlexanderSubTableDesc2 + 0xc)) + subIndex * 8) + (CosFixed(heading) * 0x320 >> 12);
                                                if (DEAD_IN_RETAIL != 0) {
                                                    rate = 0x64;
                                                } else {
                                                    rate = rand() % 50 + 50;
                                                }
                                                magAmt = rate;
                                                slotPointer->velocityX = magAmt * SinFixed(heading) >> 12;
                                                if (DEAD_IN_RETAIL != 0) {
                                                    liftAmt = 0x32;
                                                } else {
                                                    liftAmt = rand() % 20 + 30;
                                                }
                                                slotPointer->liftStep = -liftAmt;
                                                slotPointer->velocityZ = magAmt * CosFixed(heading) >> 12;
                                                if (DEAD_IN_RETAIL != 0) {
                                                    lifeLen = 16384;
                                                } else {
                                                    lifeLen = (rand()) % 8192 + 8192;
                                                }
                                                slotPointer->life = lifeLen;
                                            }
                                        }
                                    }
                                    if (stage == 0) {
                                        Battle_DispatchSfxOpcodeDirect(SOUND_SFX_PLAY_3, 0x40, 2);
                                        Sfx_ReleaseCachedBuffer(0x20D, 0);
                                        Sfx_ReleaseCachedBuffer(0x20E, 0);
                                        Sfx_ReleaseCachedBuffer(0x20F, 0);
                                    }
                                } else {
                                    stage -= 35;
                                    if (stage < 25) {
                                        if (stage == 0) {
                                            slotPointer = (BattleFxSummonAlexanderSlot *)BATTLE_NEW_TASK_SLOT(BattleFx_SummonAlexanderSpawnRadialSparkSpritesTask);
                                        }
                                    } else {
                                        stage -= 25;
                                        if (stage < 30) {
                                            if (stage == 0) {
                                                slotPointer = (BattleFxSummonAlexanderSlot *)BATTLE_NEW_TASK_SLOT(BattleFx_SummonAlexanderSpawnPrimitivePairsTask);
                                                slotPointer->variant = 0;
                                                slotPointer->heading = rand() & 0xFFF;
                                                heading = slotPointer->heading;
                                                slotPointer->velocityX = 119;
                                                slotPointer->spinRate = (rand()) % 0x800 - 0x400;
                                                if (DEAD_IN_RETAIL != 0) {
                                                    vertexSpeed = 12288;
                                                } else {
                                                    vertexSpeed = (rand()) % 8192 + 4096;
                                                }
                                                slotPointer->liftStep = -vertexSpeed / 30;
                                                if (DEAD_IN_RETAIL != 0) {
                                                    yVel = 640;
                                                } else {
                                                    yVel = (rand()) % 256 + 384;
                                                }
                                                slotPointer->yVel = yVel;
                                                if (DEAD_IN_RETAIL != 0) {
                                                    workLife = 2000;
                                                } else {
                                                    workLife = rand() % 1000 + 1000;
                                                }
                                                slotPointer->life = workLife;
                                                slotPointer = (BattleFxSummonAlexanderSlot *)BATTLE_NEW_TASK_SLOT(BattleFx_SummonAlexanderSpawnPrimitivePairsTask);
                                                slotPointer->variant = 1;
                                                slotPointer->heading = heading + (rand() & 0x7FF) + 0x400;
                                                slotPointer->velocityX = 119;
                                                slotPointer->spinRate = (rand()) % 0x800 - 0x400;
                                                if (DEAD_IN_RETAIL != 0) {
                                                    dropRate = 0x3000;
                                                } else {
                                                    dropRate = (rand()) % 8192 + 4096;
                                                }
                                                slotPointer->liftStep = dropRate / 30;
                                                if (DEAD_IN_RETAIL != 0) {
                                                    newYMagnitude = 640;
                                                } else {
                                                    newYMagnitude = (rand()) % 256 + 384;
                                                }
                                                slotPointer->yVel = -newYMagnitude;
                                                if (DEAD_IN_RETAIL != 0) {
                                                    subTimeout = 0x7D0;
                                                } else {
                                                    subTimeout = rand() % 1000 + 1000;
                                                }
                                                slotPointer->life = subTimeout;
                                                Battle_DispatchSfxOpcodeDirect(SOUND_SFX_PLAY_3, 0x40, 3);
                                                Sfx_ReleaseCachedBuffer(0x210, 1);
                                                Sfx_ReleaseCachedBuffer(0x211, 1);
                                                Sfx_ReleaseCachedBuffer(0x212, 1);
                                            }
                                        } else {
                                            stage -= 30;
                                            if (stage < 5) {
                                                if (stage == 0) {
                                                    slotPointer = (BattleFxSummonAlexanderSlot *)BATTLE_NEW_TASK_SLOT(BattleFx_SummonAlexanderScalingModelTask);
                                                    slotPointer->heading = 0;
                                                    slotPointer->spinRate = 0;
                                                    slotPointer->yVel = 5000;
                                                    slotPointer = (BattleFxSummonAlexanderSlot *)BATTLE_NEW_TASK_SLOT(BattleFx_SummonAlexanderSpawnScalingMeshesTask);
                                                }
                                            } else {
                                                stage -= 5;
                                                if (stage < 20) {
                                                    if (stage == 0) {
                                                        slotPointer = (BattleFxSummonAlexanderSlot *)BATTLE_NEW_TASK_SLOT(BattleFx_SummonAlexanderGrowingModelTask);
                                                        for (row = 0; row < 40; row++) {
                                                            slotPointer = (BattleFxSummonAlexanderSlot *)BATTLE_NEW_TASK_SLOT(BattleFx_SummonAlexanderScatteredShardMeshTask);
                                                            slotPointer->variant = rand() % 3;
                                                            heading = rand() & 0xFFF;
                                                            if (DEAD_IN_RETAIL != 0) {
                                                                radialDist = 5000;
                                                            } else {
                                                                radialDist = rand() % 4500 + 500;
                                                            }
                                                            magAmt = radialDist;
                                                            slotPointer->heading = magAmt * SinFixed(heading) >> 12;
                                                            slotPointer->spinRate = 0;
                                                            slotPointer->yVel = (magAmt * CosFixed(heading) >> 12) + 5000;
                                                            if (DEAD_IN_RETAIL != 0) {
                                                                offsetZ = 0x2BC;
                                                            } else {
                                                                offsetZ = rand() % 600 + 100;
                                                            }
                                                            slotPointer->liftStep = -offsetZ;
                                                            if (DEAD_IN_RETAIL != 0) {
                                                                dropAmount = 800;
                                                            } else {
                                                                dropAmount = rand() % 600 + 200;
                                                            }
                                                            slotPointer->dropAmount = -dropAmount;
                                                            if (DEAD_IN_RETAIL != 0) {
                                                                span = 0x250;
                                                            } else {
                                                                span = (rand()) % 512 + 80;
                                                            }
                                                            slotPointer->life = span;
                                                            slotPointer->anglesPacked = rand() & 0xFFFFFF;
                                                        }
                                                        for (row = 0; row < 100; row++) {
                                                            heading = rand() & 0xFFF;
                                                            if (DEAD_IN_RETAIL != 0) {
                                                                reach = 0x1388;
                                                            } else {
                                                                reach = rand() % 4500 + 500;
                                                            }
                                                            magAmt = reach;
                                                            g_BattleSummonAlexanderOffset->offsetX = magAmt * SinFixed(heading) >> 12;
                                                            g_BattleSummonAlexanderOffset->offsetZ = (magAmt * CosFixed(heading) >> 12) + 0x1388;
                                                            for (subIndex = 0; subIndex < 3; subIndex++) {
                                                                if (DEAD_IN_RETAIL != 0) {
                                                                    increment = 0x700;
                                                                } else {
                                                                    increment = rand() % 1280 + 512;
                                                                }
                                                                heading += increment;
                                                                *(short *)((char *)&(g_BattleSummonAlexanderSubState.vertexAX) + (row * 0x18 + subIndex * 8)) = g_BattleSummonAlexanderOffset->offsetX + (SinFixed(heading) * 0x3E8 >> 12);
                                                                *(short *)((char *)&g_BattleSummonAlexanderSubState.vertexAY + (row * 0x18 + subIndex * 8)) = 0;
                                                                *(short *)((char *)&g_BattleSummonAlexanderSubState.vertexAZ + (row * 0x18 + subIndex * 8)) = g_BattleSummonAlexanderOffset->offsetZ + (CosFixed(heading) * 0x3E8 >> 12);
                                                            }
                                                        }
                                                        Battle_AllocateResourceSlot(BattleFx_SummonAlexanderFlatTrianglesTask);
                                                    }
                                                } else {
                                                    stage -= 20;
                                                    if (stage < 21) {
                                                        if (stage == 0) {
                                                            slotPointer = (BattleFxSummonAlexanderSlot *)BATTLE_NEW_TASK_SLOT(BattleFx_SummonAlexanderAnimatedSpriteTask);
                                                        }
                                                        if (stage == 2) {
                                                            BattleFx_StartScreenFlashRamp(10);
                                                        }
                                                        if (stage == 19) {
                                                            Battle_StartFixedPointRamp(0, 1);
                                                            Battle_AllocSceneMessage(2);
                                                        }
                                                    } else {
                                                        g_BattleStageHideFlags = 0;
                                                        BattleFx_FadeOutScreenFlashRamp(8);
                                                        for (row = 0; row < 10; row++) {
                                                            if ((g_BattleSummonAlexanderTimer & 1 << row) != 0) {
                                                                Battle_PostActorHitOrHurtMessage(row);
                                                            }
                                                        }
                                                        taskEnt->stage = 0xFFFF;
                                                        if (g_BattleSummonAlexanderOffscreenSlot1 >= 0) {
                                                            Battle3d_ReleaseOffscreenSlot(g_BattleSummonAlexanderOffscreenSlot1);
                                                            g_BattleSummonAlexanderOffscreenSlot1 = 0xFFFFFFFF;
                                                        }
                                                        if (g_BattleSummonAlexanderOffscreenSlot3 >= 0) {
                                                            Battle3d_ReleaseOffscreenSlot(g_BattleSummonAlexanderOffscreenSlot3);
                                                            g_BattleSummonAlexanderOffscreenSlot3 = 0xFFFFFFFF;
                                                        }
                                                        if (g_BattleSummonAlexanderOffscreenSlot2 >= 0) {
                                                            Battle3d_ReleaseOffscreenSlot(g_BattleSummonAlexanderOffscreenSlot2);
                                                            g_BattleSummonAlexanderOffscreenSlot2 = 0xFFFFFFFF;
                                                        }
                                                        if (g_BattleSummonAlexanderOffscreenSlot4 >= 0) {
                                                            Battle3d_ReleaseOffscreenSlot(g_BattleSummonAlexanderOffscreenSlot4);
                                                            g_BattleSummonAlexanderOffscreenSlot4 = 0xFFFFFFFF;
                                                        }
                                                        Sfx_ReleaseCachedBuffer(0x213, 2);
                                                        Sfx_ReleaseCachedBuffer(0x214, 2);
                                                        Sfx_ReleaseCachedBuffer(0x215, 2);
                                                        Sfx_ReleaseCachedBuffer(0x216, 3);
                                                        Sfx_ReleaseCachedBuffer(0x217, 3);
                                                        Sfx_ReleaseCachedBuffer(0x218, 3);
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
    (taskEnt->frameCount)++;
}

// Camera shake for the Alexander summon, in three phases: the Y shake first, then the Z shake, then
// an ease-out of the Y shake. Frames 0 to 0x27 set the Y offset to 0x32, frames 0x28 to 0x45 set
// the Z amplitude to 0x32, and the last ten frames ease the Y offset down. On odd frames the
// offsets are added to the camera position and focal point, and on even frames they are subtracted,
// so the camera oscillates. After the last frame the task sets stage to 0xFFFF and returns. Nothing
// changes while the battle is paused.
// FUNCTION: FF7 0x005033f5
void __cdecl BattleFx_SummonAlexanderCameraYThenZShakeTask(void)
{
    int phaseFrame;
    int easeRatio;
    BattleFxPhaseControllerTask *task;

    task = (BattleFxPhaseControllerTask *)BATTLE_CURRENT_TASK_SLOT;
    if (g_BattleIsPaused != 0) {
        return;
    }
    g_BattleSummonAlexanderShakeAmplitude = 0;
    g_BattleSummonAlexanderShakeOffset = g_BattleSummonAlexanderShakeAmplitude;
    phaseFrame = task->frameCount;
    if (phaseFrame < 40) {
        g_BattleSummonAlexanderShakeOffset = 0x32;
    } else {
        phaseFrame -= 40;
        if (phaseFrame < 30) {
            g_BattleSummonAlexanderShakeAmplitude = 0x32;
        } else {
            phaseFrame -= 30;
            if (phaseFrame < 10) {
                easeRatio = (phaseFrame << 12) / 10;
                g_BattleSummonAlexanderShakeOffset = (0x1000 - easeRatio) * 0x32 >> 12;
            } else {
                task->stage = 0xFFFF;
                return;
            }
        }
    }
    if ((task->frameCount & 1) != 0) {
        g_BattleCameraPosition.cameraPosY += *(short *)&g_BattleSummonAlexanderShakeOffset;
        g_BattleCameraFocalPoint.focalPointY += *(short *)&g_BattleSummonAlexanderShakeOffset;
        g_BattleCameraPosZ += *(short *)&g_BattleSummonAlexanderShakeAmplitude;
        g_BattleCameraFocusZ += *(short *)&g_BattleSummonAlexanderShakeAmplitude;
    } else {
        g_BattleCameraPosition.cameraPosY -= *(short *)&g_BattleSummonAlexanderShakeOffset;
        g_BattleCameraFocalPoint.focalPointY -= *(short *)&g_BattleSummonAlexanderShakeOffset;
        g_BattleCameraPosZ -= *(short *)&g_BattleSummonAlexanderShakeAmplitude;
        g_BattleCameraFocusZ -= *(short *)&g_BattleSummonAlexanderShakeAmplitude;
    }
    (task->frameCount)++;
}

// Sets up g_BattleSummonAlexanderTransformMatrix: originX/originY from g_BattleViewportOriginX and
// g_BattleViewportOriginY, and scaleX/scaleY 0xC0/0x100 when g_BattleUiScalingMode == 2, else
// 0x60/0x80. Copies the billboard matrix's first element into billboardX and into the first element
// of the stage matrix (g_BattleSummonAlexanderMatrixSeam.stageMatrixHead), stores
// g_BattleSummonAlexanderBillboardMatrix.transZ (negated when the summon's Y rotation is zero) into
// translation[2], multiplies the camera matrix that ends the camera script by the stage matrix into
// a stack matrix with MultiplyMatrix, and passes that matrix and the transform's offscreen request to
// BattleFx_SummonAlexanderQueueStageOffscreenRequests.
// FUNCTION: FF7 0x00503576
void __cdecl BattleFx_SummonAlexanderBuildAndQueueStageOffscreenRequests(void)
{
    int m[8];

    if (g_BattleUiScalingMode == 2) {
        g_BattleSummonAlexanderTransformMatrix.originX = *(short *)&g_BattleViewportOriginX;
        g_BattleSummonAlexanderTransformMatrix.originY = *(short *)&g_BattleViewportOriginY;
        g_BattleSummonAlexanderTransformMatrix.scaleX = 0xC0;
        g_BattleSummonAlexanderTransformMatrix.scaleY = 0x100 /* 0.0625 */;
    } else {
        g_BattleSummonAlexanderTransformMatrix.originX = *(short *)&g_BattleViewportOriginX;
        g_BattleSummonAlexanderTransformMatrix.originY = *(short *)&g_BattleViewportOriginY;
        g_BattleSummonAlexanderTransformMatrix.scaleX = 0x60;
        g_BattleSummonAlexanderTransformMatrix.scaleY = 0x80;
    }
    g_BattleSummonAlexanderTransformMatrix.billboardX = *(short *)&(g_BattleSummonAlexanderBillboardMatrix.rotation);
    g_BattleSummonAlexanderMatrixSeam.stageMatrixHead[0] = g_BattleSummonAlexanderTransformMatrix.billboardX;
    if (((BattleFxTimeDamageOrbitRing *)&g_BattleSummonAlexanderDword)->screenY != 0) {
        g_BattleSummonAlexanderTransformMatrix.translation[2] = g_BattleSummonAlexanderBillboardMatrix.transZ;
    } else {
        g_BattleSummonAlexanderTransformMatrix.translation[2] = -g_BattleSummonAlexanderBillboardMatrix.transZ;
    }
    MultiplyMatrix(&g_BattleSummonAlexanderCameraScript2[304], g_BattleSummonAlexanderMatrixSeam.stageMatrixHead, m);
    BattleFx_SummonAlexanderQueueStageOffscreenRequests((int)m, (BattleFxOffscreenCaptureReq *)&g_BattleSummonAlexanderTransformMatrix.originX);
}

// Queues the offscreen render requests for one stage of the Alexander summon. The matrix argument
// is loaded as the GTE rotation and translation matrix. If a 3D scene with a stage is set, each
// request takes the stage's part mesh 1, stores the matrix transposed in its own block, and copies
// the four short values of params into its fields. Four requests are made, with modes 4, 1, 4 and a
// fourth one, and each request's offscreen slot is kept in one of the
// g_BattleSummonAlexanderOffscreenSlot1..4 variables.
// FUNCTION: FF7 0x0050364d
void __cdecl BattleFx_SummonAlexanderQueueStageOffscreenRequests(int matrix, BattleFxOffscreenCaptureReq *params)
{
    BattleOffscreenRequest *offscreenReq;
    int scene;

    SetRotMatrix((void *)matrix);
    SetTransMatrix((void *)matrix);
    if (g_pBattle3dScene != 0 && g_pBattle3dScene->stageId != 0) {
        scene = g_pBattle3dScene->stageId;
        offscreenReq = (BattleOffscreenRequest *)Battle3d_AcquireOffscreenRequest();
        if (offscreenReq != 0) {
            offscreenReq->drawKind = 1;
            offscreenReq->partMesh = (int)BattleStage_GetPartMesh(1, (Battle3dStageRecord *)scene);
            GtePsxMatrixToFloat4x4Transposed((void *)matrix, (char *)offscreenReq + 0x88);
            offscreenReq->colorKeyEnabled = 0;
            offscreenReq->renderKind = 0xC;
            offscreenReq->mode = 4;
            offscreenReq->viewportX = params->viewportX;
            offscreenReq->viewportY = params->viewportY;
            offscreenReq->viewportW = params->viewportW;
            offscreenReq->viewportH = params->viewportH;
            offscreenReq->sampleStepX = 1;
            offscreenReq->sampleStepY = 1;
            g_BattleSummonAlexanderOffscreenSlot2 = offscreenReq->offscreenSlot;
        }
        offscreenReq = (BattleOffscreenRequest *)Battle3d_AcquireOffscreenRequest();
        if (offscreenReq != 0) {
            offscreenReq->drawKind = 1;
            offscreenReq->partMesh = (int)BattleStage_GetPartMesh(1, (Battle3dStageRecord *)scene);
            GtePsxMatrixToFloat4x4Transposed((void *)matrix, (char *)offscreenReq + 0x88);
            offscreenReq->colorKeyEnabled = 0;
            offscreenReq->renderKind = 0xC;
            offscreenReq->mode = 1;
            offscreenReq->viewportX = params->viewportX;
            offscreenReq->viewportY = params->viewportY;
            offscreenReq->viewportW = params->viewportW;
            offscreenReq->viewportH = params->viewportH;
            offscreenReq->sampleStepX = 1;
            offscreenReq->sampleStepY = 1;
            g_BattleSummonAlexanderOffscreenSlot4 = offscreenReq->offscreenSlot;
        }
        offscreenReq = (BattleOffscreenRequest *)Battle3d_AcquireOffscreenRequest();
        if (offscreenReq != 0) {
            offscreenReq->drawKind = 1;
            offscreenReq->partMesh = (int)BattleStage_GetPartMesh(1, (Battle3dStageRecord *)scene);
            GtePsxMatrixToFloat4x4Transposed((void *)matrix, (char *)offscreenReq + 0x88);
            offscreenReq->colorKeyEnabled = 0;
            offscreenReq->renderKind = 4;
            offscreenReq->mode = 4;
            offscreenReq->viewportX = params->viewportX;
            offscreenReq->viewportY = params->viewportY;
            offscreenReq->viewportW = params->viewportW;
            offscreenReq->viewportH = params->viewportH;
            offscreenReq->sampleStepX = 1;
            offscreenReq->sampleStepY = 1;
            g_BattleSummonAlexanderOffscreenSlot1 = offscreenReq->offscreenSlot;
        }
        offscreenReq = (BattleOffscreenRequest *)Battle3d_AcquireOffscreenRequest();
        if (offscreenReq != 0) {
            offscreenReq->drawKind = 1;
            offscreenReq->partMesh = (int)BattleStage_GetPartMesh(1, (Battle3dStageRecord *)scene);
            GtePsxMatrixToFloat4x4Transposed((void *)matrix, (char *)offscreenReq + 0x88);
            offscreenReq->colorKeyEnabled = 0;
            offscreenReq->renderKind = 4;
            offscreenReq->mode = 1;
            offscreenReq->viewportX = params->viewportX;
            offscreenReq->viewportY = params->viewportY;
            offscreenReq->viewportW = params->viewportW;
            offscreenReq->viewportH = params->viewportH;
            offscreenReq->sampleStepX = 1;
            offscreenReq->sampleStepY = 1;
            g_BattleSummonAlexanderOffscreenSlot3 = offscreenReq->offscreenSlot;
        }
    }
}

// Morphing mesh task for the Alexander summon. A stepIndex of 0 does nothing. For the first 0x28
// steps, the morph deltas are recomputed every fourth step from the pose table, and the base
// vertices are blended toward the next pose with a 12-bit fraction. Every step then composes the
// light and initial matrices into the composed matrix, sets the GTE matrices, and draws the mesh
// with depth shading. After step 0x63 the task retires itself by setting ownerSlot to 0xFFFF. The
// unreferenced padding locals preserve the retail VC5 /Od stack frame layout.
// FUNCTION: FF7 0x005039e5
void __cdecl BattleFx_SummonAlexanderMorphingMeshTask(void)
{
    int unusedSpace; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    int stepIdx;
    int segIdx;
    BattleTaskSlot *taskSlot;
    int padEntry; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    int blendFraction;
    int zero;
    int stackWords; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    int lerp;
    int meshIdx;

    taskSlot = BATTLE_CURRENT_TASK_SLOT;
    meshIdx = 0;
    if ((g_BattleFxSummonAlexanderMorphingMeshTaskInit & 1) == 0) {
        g_BattleFxSummonAlexanderMorphingMeshTaskInit |= 1;
        g_BattleSummonAlexanderComposedMatrix = (struct BattleFxAlexanderMatrixEntry *)(Gfx_GetPsxScratchpadPtr(0));
    }
    stepIdx = taskSlot->frameCounter;
    if (stepIdx == 0) { /* empty first arm: lib/codegen.h */
    } else {
        stepIdx--;
        if (stepIdx < 40) {
            if ((stepIdx % 4) == 0) {
                BattleFx_SummonAlexanderComputeMorphDeltas(&g_BattleSummonAlexanderVertexBlob1, (struct Vec3sPacked *)g_BattleSummonAlexanderPoseTable[stepIdx / 4], (struct SVECTOR *)&g_BattleSummonAlexanderInterpolatedPose);
            }
            blendFraction = (((stepIdx % 4) + 1) << 12) / 4;
            BattleFx_SummonAlexanderApplyMorphBlend(&g_BattleSummonAlexanderVertexBlob1, (struct Vec3sPacked *)g_BattleSummonAlexanderPoseTable[stepIdx / 4], (struct SVECTOR *)&g_BattleSummonAlexanderInterpolatedPose, blendFraction);
        } else {
            stepIdx -= 40;
            if (stepIdx < 60) { /* empty first arm: lib/codegen.h */
            } else {
                taskSlot->ownerSlot = BATTLE_TASK_FREE;
                return;
            }
        }
        MultiplyMatrix(&g_BattleSummonAlexanderLightMatrix, &g_BattleSummonAlexanderInitialMatrix, (void *)(((int)g_BattleSummonAlexanderComposedMatrix) + 0x20));
        SetRotMatrix((void *)(((int)g_BattleSummonAlexanderComposedMatrix) + 0x20));
        SetTransMatrix((void *)(((int)g_BattleSummonAlexanderComposedMatrix) + 0x20));
        RefreshGlobalTransformState();
        Gfx_SetPsxPrimQuadState(9, 4, (GfxPsxSpriteQuadState *)Battle3d_GetOffscreenRenderObject(g_BattleSummonAlexanderOffscreenSlot1));
        Gfx_SetPsxPrimQuadState(9, 1, (GfxPsxSpriteQuadState *)Battle3d_GetOffscreenRenderObject(g_BattleSummonAlexanderOffscreenSlot1));
        Gfx_SetPsxPrimQuadState(0xB, 4, (GfxPsxSpriteQuadState *)Battle3d_GetOffscreenRenderObject(g_BattleSummonAlexanderOffscreenSlot2));
        Gfx_SetPsxPrimQuadState(0xB, 1, (GfxPsxSpriteQuadState *)Battle3d_GetOffscreenRenderObject(g_BattleSummonAlexanderOffscreenSlot2));
        SetDrawColorRGB(0, 0, 0);
        g_BattleOverlayDrawListHead = BattleFx_AlexanderDrawPsxMeshDepthShaded((BattleFxPsxMeshDraw *)&g_BattleSummonAlexanderMeshSourceDescriptor, (meshIdx << 10) + (int)&g_BattleSummonAlexanderDescentInitFlag, 8, g_BattleOverlayDrawListHead);
        g_BattleSummonAlexanderComposedMatrix[3].posY = 0;
        g_BattleSummonAlexanderComposedMatrix[2].posY = 0;
        g_BattleSummonAlexanderComposedMatrix[1].posY = 0;
        g_BattleSummonAlexanderComposedMatrix->posY = 0;
        zero = 0;
        for (segIdx = 0; segIdx < 2; segIdx++) {
            lerp = (segIdx << 12) / 2;
            g_BattleSummonAlexanderComposedMatrix[1].posZ = (lerp * 0x2E88 >> 12) - 5860;
            g_BattleSummonAlexanderComposedMatrix->posZ = g_BattleSummonAlexanderComposedMatrix[1].posZ;
            lerp = ((segIdx + 1) << 12) / 2;
            g_BattleSummonAlexanderComposedMatrix[3].posZ = (lerp * 0x2E88 >> 12) - 5860;
            g_BattleSummonAlexanderComposedMatrix[2].posZ = g_BattleSummonAlexanderComposedMatrix[3].posZ;
        }
    }
    if (g_BattleIsPaused == 0) {
        (taskSlot->frameCounter)++;
    }
}

// For the byte count at target divided by eight, subtracts corresponding base coordinate triples
// from the triples following the target header and writes the differences to eight-byte deltas
// records.
// FUNCTION: FF7 0x00503cda
void __cdecl BattleFx_SummonAlexanderComputeMorphDeltas(void *target, Vec3sPacked *base, SVECTOR *deltas)
{
    Vec3sPacked *cursor;
    int vertCnt;
    int i;

    vertCnt = *(int *)target / 8;
    cursor = (Vec3sPacked *)((char *)target + 4);
    for (i = 0; i < vertCnt; i++) {
        deltas->vx = cursor->vx - base->vx;
        deltas->vy = cursor->vy - base->vy;
        deltas->vz = cursor->vz - base->vz;
        cursor = (Vec3sPacked *)((char *)cursor + 8);
        base = (Vec3sPacked *)((char *)base + 8);
        deltas++;
    }
}

// For the byte count at dst divided by eight, rewrites the coordinate triples following its
// header as base coordinates plus deltas differences scaled by (0x1000 - blend) with a twelve-bit
// shift.
// FUNCTION: FF7 0x00503d77
void __cdecl BattleFx_SummonAlexanderApplyMorphBlend(void *dst, Vec3sPacked *base, SVECTOR *deltas, int blend)
{
    Vec3sPacked *outVert;
    int vertCnt;
    int i;

    vertCnt = *(int *)dst / 8;
    outVert = (Vec3sPacked *)((char *)dst + 4);
    blend = 0x1000 - blend;
    for (i = 0; i < vertCnt; i++) {
        outVert->vx = base->vx + (deltas->vx * blend >> 12);
        outVert->vy = base->vy + (deltas->vy * blend >> 12);
        outVert->vz = base->vz + (deltas->vz * blend >> 12);
        outVert = (Vec3sPacked *)((char *)outVert + 8);
        base = (Vec3sPacked *)((char *)base + 8);
        deltas++;
    }
}

// Draws a PSX mesh as depth-shaded textured primitives into the render state block. The mesh stream
// gives the polygon count, the attribute bits and three vertex offsets per polygon, and the
// smallest Z of each polygon's vertices is computed for depth. A transform-flag check runs per polygon.
// When the mesh flag 0x20 is set, the front-facing value is taken as 1 without a query. Unless
// g_BattleUiScalingMode is 2, the colour and texture-coordinate bytes of each packet are halved.
// Unreferenced padding locals preserve the retail VC5 /Od stack frame layout.
// FUNCTION: FF7 0x00503e37
int __cdecl BattleFx_AlexanderDrawPsxMeshDepthShaded(BattleFxPsxMeshDraw *meshDraw, int orderingTable, int depthShift, int packetCursor)
{
    int ptA;
    int ptB;
    int meshAddress;
    int stepNumPolys;
    int curShadeRgbWords[2];
    int curCapSupported;
    BattleFxPsxQuadPacket *gradPrim;
    short nextMinZ;
    GfxPsxTexturedQuad *packetOut;
    int y; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    int elemCnt;
    int a; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    short attr8;
    int vertC8;
    BattleFxPsxQuadPacket *workTriPrim;
    int calcCapFlags;
    int pIdx;
    BattleFxAlexanderDepthMeshStream *readPointer;
    GfxPsxTexturedQuad *texturePrim;

    meshAddress = meshDraw->dataPtr + 4;
    readPointer = (BattleFxAlexanderDepthMeshStream *)(meshAddress + *(int *)meshDraw->dataPtr);
    packetOut = (GfxPsxTexturedQuad *)Gfx_GetPsxPacketScratchPtr();
    stepNumPolys = readPointer->streamWord;
    readPointer = (BattleFxAlexanderDepthMeshStream *)((char *)readPointer + 2);
    attr8 = readPointer->streamWord & 0x19F | meshDraw->attrBits;
    readPointer = (BattleFxAlexanderDepthMeshStream *)((char *)readPointer + 2);
    ptA = meshAddress + readPointer->streamWord;
    ptB = meshAddress + readPointer->offsetB;
    vertC8 = meshAddress + readPointer->vertexOffset;
    for (pIdx = 0; pIdx < stepNumPolys; pIdx++) {
        StoreDeferredDrawArgs((void *)ptA, (void *)ptB, (void *)vertC8);
        ApplyDeferredDrawArgs();
        if (*(short *)((char *)ptA + 2) < *(short *)((char *)ptB + 2) && *(short *)((char *)ptA + 2) < *(short *)((char *)vertC8 + 2)) {
            nextMinZ = *(short *)((char *)ptA + 2);
        } else if (*(short *)((char *)ptB + 2) < *(short *)((char *)vertC8 + 2)) {
            nextMinZ = *(short *)((char *)ptB + 2);
        } else {
            nextMinZ = *(short *)((char *)vertC8 + 2);
        }
        ptA = meshAddress + readPointer->offsetA;
        ptB = meshAddress + readPointer->shadeOrOffset;
        vertC8 = meshAddress + readPointer->offsetC;
        Gfx_PsxStoreClearFlag(&calcCapFlags);
        if ((calcCapFlags & 0x60000) == 0) {
            if ((meshDraw->flags & BATTLE_FX_BZ_MORPH_DOUBLE_SIDED) != 0) {
                curCapSupported = 1;
            } else {
                Gfx_PsxStoreFrontFacing(&curCapSupported);
            }
            if (curCapSupported > 0) {
                packetOut->tag = 0x7000000;
                Gfx_ReadTransformOrderingDepth2(&elemCnt);
                packetOut->uv0Clut = readPointer->primWord;
                packetOut->uv1 = readPointer->uvWord0;
                packetOut->uv2 = readPointer->uvWord1;
                packetOut->texturePage = attr8;
                if (g_BattleUiScalingMode != 2) {
                    packetOut->u0 >>= 1;
                    packetOut->v0 >>= 1;
                    packetOut->u1 >>= 1;
                    packetOut->v1 >>= 1;
                    packetOut->u2 >>= 1;
                    packetOut->v2 >>= 1;
                }
                if ((meshDraw->flags & BATTLE_FX_BZ_MORPH_FACE_GREY) != 0) {
                    curShadeRgbWords[0] = readPointer->handleOffset & 0xFF;
                    curShadeRgbWords[0] = curShadeRgbWords[0] << 0x10 | 0x24000000 | curShadeRgbWords[0] << 8 | curShadeRgbWords[0];
                    if (nextMinZ != 0) {
                        Gfx_ShadePsxVertexColor((CVECTOR *)curShadeRgbWords, nextMinZ >> 2, &packetOut->colorVec);
                        packetOut->code = 0x24;
                    } else {
                        packetOut->color = curShadeRgbWords[0];
                    }
                } else {
                    packetOut->color = curShadeRgbWords[0] << 0x10 | 0x24000000 | curShadeRgbWords[0] << 8 | curShadeRgbWords[0];
                }
                if ((meshDraw->flags & BATTLE_FX_BZ_MORPH_SEMI_TRANSPARENT) != 0) {
                    packetOut->code |= 2;
                }
                Gfx_DrawPsxPrimitive(packetOut);
            }
        }
        readPointer = (BattleFxAlexanderDepthMeshStream *)((char *)readPointer + 0x10);
    }
    stepNumPolys = readPointer->streamWord;
    readPointer = (BattleFxAlexanderDepthMeshStream *)((char *)readPointer + 4);
    texturePrim = packetOut;
    ptA = meshAddress + readPointer->streamWord;
    ptB = meshAddress + readPointer->offsetB;
    vertC8 = meshAddress + readPointer->vertexOffset;
    for (pIdx = 0; pIdx < stepNumPolys; pIdx++) {
        StoreDeferredDrawArgs((void *)ptA, (void *)ptB, (void *)vertC8);
        ApplyDeferredDrawArgs();
        if (*(short *)((char *)ptA + 2) < *(short *)((char *)ptB + 2) && *(short *)((char *)ptA + 2) < *(short *)((char *)vertC8 + 2)) {
            nextMinZ = *(short *)((char *)ptA + 2);
        } else if (*(short *)((char *)ptB + 2) < *(short *)((char *)vertC8 + 2)) {
            nextMinZ = *(short *)((char *)ptB + 2);
        } else {
            nextMinZ = *(short *)((char *)vertC8 + 2);
        }
        ptA = meshAddress + readPointer->offsetC;
        ptB = meshAddress + readPointer->nextOffsetB;
        vertC8 = meshAddress + readPointer->offsetD;
        Gfx_PsxStoreClearFlag(&calcCapFlags);
        if ((calcCapFlags & 0x60000) == 0) {
            if ((meshDraw->flags & BATTLE_FX_BZ_MORPH_DOUBLE_SIDED) != 0) {
                curCapSupported = 1;
            } else {
                Gfx_PsxStoreFrontFacing(&curCapSupported);
            }
            if (curCapSupported >= 0) {
                SetPendingResourceHandle((GfxPsxShortVertexSlot *)(meshAddress + readPointer->handleOffset));
                ApplyPendingResourceHandle();
                Gfx_ReadTransformOrderingDepth2(&elemCnt);
                texturePrim->tag = 0x9000000;
                texturePrim->uv0Clut = readPointer->primWord;
                texturePrim->uv1 = readPointer->uvWord0;
                texturePrim->uv2 = readPointer->uvWord1;
                texturePrim->uv3 = readPointer->offsetA;
                texturePrim->texturePage = attr8;
                if (g_BattleUiScalingMode != 2) {
                    texturePrim->u0 >>= 1;
                    texturePrim->v0 >>= 1;
                    texturePrim->u1 >>= 1;
                    texturePrim->v1 >>= 1;
                    texturePrim->u2 >>= 1;
                    texturePrim->v2 >>= 1;
                    texturePrim->u3 >>= 1;
                    texturePrim->v3 >>= 1;
                }
                if ((meshDraw->flags & BATTLE_FX_BZ_MORPH_FACE_GREY) != 0) {
                    curShadeRgbWords[0] = readPointer->shadeOrOffset & 0xFF;
                    curShadeRgbWords[0] = curShadeRgbWords[0] << 0x10 | 0x2C000000 | curShadeRgbWords[0] << 8 | curShadeRgbWords[0];
                    if (nextMinZ != 0) {
                        Gfx_ShadePsxVertexColor((CVECTOR *)curShadeRgbWords, nextMinZ >> 2, &texturePrim->colorVec);
                        texturePrim->code = 0x2C;
                    } else {
                        texturePrim->color = curShadeRgbWords[0];
                    }
                } else {
                    curShadeRgbWords[0] = meshDraw->shade & 0xFF;
                    texturePrim->color = curShadeRgbWords[0] << 0x10 | 0x2C000000 | curShadeRgbWords[0] << 8 | curShadeRgbWords[0];
                }
                if ((meshDraw->flags & BATTLE_FX_BZ_MORPH_SEMI_TRANSPARENT) != 0) {
                    texturePrim->code |= 2;
                }
                Gfx_DrawPsxPrimitive(texturePrim);
            }
        }
        readPointer = (BattleFxAlexanderDepthMeshStream *)((char *)readPointer + 0x14);
    }
    stepNumPolys = readPointer->streamWord;
    readPointer = (BattleFxAlexanderDepthMeshStream *)((char *)readPointer + 4);
    workTriPrim = (BattleFxPsxQuadPacket *)texturePrim;
    ptA = meshAddress + readPointer->streamWord;
    ptB = meshAddress + readPointer->offsetB;
    vertC8 = meshAddress + readPointer->vertexOffset;
    for (pIdx = 0; pIdx < stepNumPolys; pIdx++) {
        StoreDeferredDrawArgs((void *)ptA, (void *)ptB, (void *)vertC8);
        ApplyDeferredDrawArgs();
        ptA = meshAddress + readPointer->offsetC;
        ptB = meshAddress + readPointer->nextOffsetB;
        vertC8 = meshAddress + readPointer->offsetD;
        Gfx_PsxStoreClearFlag(&calcCapFlags);
        if ((calcCapFlags & 0x60000) == 0) {
            if ((meshDraw->flags & BATTLE_FX_BZ_MORPH_DOUBLE_SIDED) != 0) {
                curCapSupported = 1;
            } else {
                Gfx_PsxStoreFrontFacing(&curCapSupported);
            }
            if (curCapSupported >= 0) {
                workTriPrim->tag = 0x6000000;
                Gfx_ReadTransformOrderingDepth2(&elemCnt);
                if (meshDraw->shade != 0) {
                    Gfx_ShadePsxTriVertexColors((CVECTOR *)&readPointer->primWord, (CVECTOR *)&readPointer->color1, (CVECTOR *)&readPointer->color2, meshDraw->shade, (CVECTOR *)&workTriPrim->primWord, (CVECTOR *)&workTriPrim->color1, (CVECTOR *)&workTriPrim->color2);
                } else {
                    workTriPrim->primWord = readPointer->primWord;
                    workTriPrim->color1 = readPointer->color1;
                    workTriPrim->color2 = readPointer->color2;
                }
                if ((meshDraw->flags & BATTLE_FX_BZ_MORPH_SEMI_TRANSPARENT) != 0) {
                    workTriPrim->primCode |= 2;
                }
                Gfx_DrawPsxPrimitive(workTriPrim);
            }
        }
        readPointer = (BattleFxAlexanderDepthMeshStream *)((char *)readPointer + 0x14);
    }
    stepNumPolys = readPointer->streamWord;
    readPointer = (BattleFxAlexanderDepthMeshStream *)((char *)readPointer + 4);
    gradPrim = (BattleFxPsxQuadPacket *)workTriPrim;
    ptA = meshAddress + readPointer->streamWord;
    ptB = meshAddress + readPointer->offsetB;
    vertC8 = meshAddress + readPointer->vertexOffset;
    for (pIdx = 0; pIdx < stepNumPolys; pIdx++) {
        StoreDeferredDrawArgs((void *)ptA, (void *)ptB, (void *)vertC8);
        ApplyDeferredDrawArgs();
        ptA = meshAddress + readPointer->offsetD;
        ptB = meshAddress + readPointer->gouraudQuadOffsetB;
        vertC8 = meshAddress + readPointer->gouraudQuadOffsetC;
        Gfx_PsxStoreClearFlag(&calcCapFlags);
        if ((calcCapFlags & 0x60000) == 0) {
            if ((meshDraw->flags & BATTLE_FX_BZ_MORPH_DOUBLE_SIDED) != 0) {
                curCapSupported = 1;
            } else {
                Gfx_PsxStoreFrontFacing(&curCapSupported);
            }
            if (curCapSupported >= 0) {
                SetPendingResourceHandle((GfxPsxShortVertexSlot *)(meshAddress + readPointer->handleOffset));
                ApplyPendingResourceHandle();
                Gfx_ReadTransformOrderingDepth2(&elemCnt);
                gradPrim->tag = 0x8000000;
                if (meshDraw->shade != 0) {
                    Gfx_ShadePsxTriVertexColors((CVECTOR *)&readPointer->primWord, (CVECTOR *)&readPointer->color1, (CVECTOR *)&readPointer->color2, meshDraw->shade, (CVECTOR *)&gradPrim->primWord, (CVECTOR *)&gradPrim->color1, (CVECTOR *)&gradPrim->color2);
                    Gfx_ShadePsxVertexColor((CVECTOR *)((char *)readPointer + 0x28), meshDraw->shade, (CVECTOR *)&gradPrim->color3);
                } else {
                    gradPrim->primWord = readPointer->primWord;
                    gradPrim->color1 = readPointer->color1;
                    gradPrim->color2 = readPointer->color2;
                    gradPrim->color3 = readPointer->color3;
                }
                if ((meshDraw->flags & BATTLE_FX_BZ_MORPH_SEMI_TRANSPARENT) != 0) {
                    gradPrim->primCode |= 2;
                }
                Gfx_DrawPsxPrimitive(gradPrim);
            }
        }
        readPointer = (BattleFxAlexanderDepthMeshStream *)((char *)readPointer + 0x18);
    }
    return (int)gradPrim;
}

// Spawns the swirling sprites of the Alexander summon while the battle is not paused. Each call
// claims a number of sprite records that depends on frameCount: one before frame 10, two until
// frame 40, four until frame 70, and six after that. Each record gets a random start position in
// one of three regions, a negative Y velocity, a negative X velocity and a random scale. The
// 0 test selects a fixed value in place of each random draw. Once frameCount reaches 140,
// the task sets stage to -1.
// FUNCTION: FF7 0x005047ca
void __cdecl BattleFx_SummonAlexanderSpawnSwirlingSpritesTask(void)
{
    int p, frameAmount;
    BattleFxPhaseControllerTask *taskPtr;
    int s, spawnIdx8, spawnCount;
    BattleFxAlexanderSprite *pSprite;

    taskPtr = (BattleFxPhaseControllerTask *)BATTLE_CURRENT_TASK_SLOT;
    if ((g_BattleFxSummonAlexanderSpawnSwirlingSpritesTaskInit & 1) == 0) {
        g_BattleFxSummonAlexanderSpawnSwirlingSpritesTaskInit |= 1;
        g_BattleSummonAlexanderActorIdx = Gfx_GetPsxScratchpadPtr(0);
    }
    if (g_BattleIsPaused != 0) {
        return;
    }
    frameAmount = taskPtr->frameCount;
    if (frameAmount < 10) {
        spawnCount = 1;
    } else {
        frameAmount -= 10;
        if (frameAmount < 30) {
            spawnCount = 2;
        } else {
            frameAmount -= 30;
            if (frameAmount < 30) {
                spawnCount = 4;
            } else {
                spawnCount = 6;
            }
        }
    }
    for (spawnIdx8 = 0; spawnIdx8 < spawnCount; spawnIdx8++) {
        pSprite = (BattleFxAlexanderSprite *)(BattleFx_SummonAlexanderClaimSpriteRecord((int)BattleFx_SummonAlexanderSwirlingSpriteRecordTask));
        pSprite->timer = 0;
        /* Uniform 3-way random branch (0..2). */
        switch (rand() % 3) {
        case 0:
            pSprite->posX = UNFOLDED(0) ? 6000 : rand() % 4000 + 2000;
            pSprite->posY = UNFOLDED(0) ? 6000 : rand() % 12000 - 6000;
            break;
        case 1:
            pSprite->posX = -(UNFOLDED(0) ? 6000 : rand() % 4000 + 2000);
            pSprite->posY = UNFOLDED(0) ? 6000 : rand() % 12000 - 6000;
            break;
        case 2:
            pSprite->posX = UNFOLDED(0) ? 6000 : rand() % 12000 - 6000;
            pSprite->posY = UNFOLDED(0) ? 6000 : rand() % 4000 + 2000;
        }
        pSprite->velocityY = -(UNFOLDED(0) ? 100 : rand() % 80 + 20);
        pSprite->velocityX = -(UNFOLDED(0) ? 64 : rand() % 64);
        pSprite->scale = UNFOLDED(0) ? 20480 : rand() % 14336 + 6144;
    }
    (taskPtr->frameCount)++;
    if (taskPtr->frameCount >= 140) {
        taskPtr->stage = -1;
    }
}

// Claims the first zero g_BattleSummonAlexanderVertexBuffer entry among 200 by storing tag, clears the first two words
// of its stride-24 g_BattleSummonAlexanderParticleBuffer record, and returns that record address; returns zero when full.
// FUNCTION: FF7 0x00504ab8
int __cdecl BattleFx_SummonAlexanderClaimSpriteRecord(int tag)
{
    int index;

    for (index = 0; index < 200; index++) {
        if (g_BattleSummonAlexanderVertexBuffer[index] == 0) {
            g_BattleSummonAlexanderVertexBuffer[index] = (void(__cdecl *)(int))tag;
            g_BattleSummonAlexanderParticleBuffer.records[index].state = 0;
            g_BattleSummonAlexanderParticleBuffer.records[index].word = 0;
            return (int)&g_BattleSummonAlexanderParticleBuffer.records[index];
        }
    }
    return 0;
}

// Per-frame task for one swirling sprite. It draws the sprite on every call, with its index as the
// frame and its scale. It advances the sprite only while the battle is not paused: the index is
// incremented, and once it exceeds g_BattleSummonAlexanderTargetActorIdx the record is retired by
// writing 0xFFFF into ownerSlot. Otherwise phase grows by phaseStep, and offsetX and offsetY are rotated
// by angle with SinFixed and CosFixed in 12-bit fixed point. The Z component (offsetY) uses the
// newly written X value (offsetX) rather than the previous one.
// FUNCTION: FF7 0x00504b24
void __cdecl BattleFx_SummonAlexanderSwirlingSpriteRecordTask(BattleFxSwirlingSprite *sprite)
{
    int sinAngle, cosine;

    BattleFx_SummonAlexanderDrawAnimatedSprite((char *)sprite + 4, sprite->index, sprite->scale);
    if (g_BattleIsPaused == 0) {
        (sprite->index)++;
        if (sprite->index > g_BattleSummonAlexanderTargetActorIdx) {
            sprite->ownerSlot = BATTLE_TASK_FREE;
        } else {
            sprite->phase += sprite->phaseStep;
            sinAngle = SinFixed(sprite->angle);
            cosine = CosFixed(sprite->angle);
            sprite->offsetX = (cosine * sprite->offsetX + sinAngle * sprite->offsetY) >> 12;
            sprite->offsetY = (-sinAngle * sprite->offsetX + cosine * sprite->offsetY) >> 12;
        }
    }
}

// Builds and submits one sprite draw. Resolves g_BattleSummonAlexanderPoseTable[10] and g_BattleSummonAlexanderPoseTable[11] from
// Gfx_ModelTableGetLoadedRecord(2, g_BattleSummonAlexanderTableCursor) and Gfx_ModelTableGetSpriteObject(2, g_BattleSummonAlexanderTableCursor), caches
// the animation's frame count (the second int of the record that entry points to) into g_BattleSummonAlexanderTargetActorIdx, positions the request
// with BattleFx_SummonAlexanderInstallSpriteMatrix(point, scale, 0), stores frameIndex into g_BattleSummonAlexanderSpriteRequest1.frameIndex, and appends it with
// BattleFx_SubmitSpriteDraw(&g_BattleSummonAlexanderPoseTable[10], g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleOverlayDrawListHead), keeping the
// returned list head in g_BattleOverlayDrawListHead.
// FUNCTION: FF7 0x00504c14
void __cdecl BattleFx_SummonAlexanderDrawAnimatedSprite(void *point, int frameIndex, int scale)
{
    g_BattleSummonAlexanderPoseTable[10] = Gfx_ModelTableGetLoadedRecord(2, g_BattleSummonAlexanderTableCursor);
    g_BattleSummonAlexanderPoseTable[11] = Gfx_ModelTableGetSpriteObject(2, g_BattleSummonAlexanderTableCursor);
    g_BattleSummonAlexanderTargetActorIdx = *(int *)((char *)*(int *)g_BattleSummonAlexanderPoseTable[10] + 4);
    BattleFx_SummonAlexanderInstallSpriteMatrix(point, (short)scale, 0);
    g_BattleSummonAlexanderSpriteRequest1.frameIndex = frameIndex;
    g_BattleOverlayDrawListHead = BattleFx_SubmitSpriteDraw(&g_BattleSummonAlexanderPoseTable[10], g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleOverlayDrawListHead);
}

// Copies value into g_BattleSummonAlexanderSpriteRecord.value, g_BattleSummonAlexanderSpriteScaleY
// and g_BattleSummonAlexanderQuad, installs g_BattleSummonAlexanderLightMatrix with
// SetRotMatrix/SetTransMatrix, rotates the point point into g_BattleSummonAlexanderSpriteRecord's
// x/y/z with RotTransPoint, and when distance is non-zero pushes that vector along its own
// normalised direction (NormalizeVectorFixed) by distance in 4.12 fixed point. Then installs
// g_BattleSummonAlexanderQuad as the matrix and returns its address.
// FUNCTION: FF7 0x00504c97
int __cdecl BattleFx_SummonAlexanderInstallSpriteMatrix(void *point, short value, int distance)
{
    int t; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    int depth;
    int direction[3];

    g_BattleSummonAlexanderSpriteRecord.value = value;
    g_BattleSummonAlexanderSpriteScaleY = g_BattleSummonAlexanderSpriteRecord.value;
    *(short *)&g_BattleSummonAlexanderQuad = g_BattleSummonAlexanderSpriteScaleY;
    SetRotMatrix(&g_BattleSummonAlexanderLightMatrix);
    SetTransMatrix(&g_BattleSummonAlexanderLightMatrix);
    RotTransPoint(point, &g_BattleSummonAlexanderSpriteRecord.x, &depth);
    if (distance != 0) {
        NormalizeVectorFixed(&g_BattleSummonAlexanderSpriteRecord.x, direction);
        g_BattleSummonAlexanderSpriteRecord.x += direction[0] * distance >> 12;
        g_BattleSummonAlexanderSpriteRecord.y += direction[1] * distance >> 12;
        g_BattleSummonAlexanderSpriteRecord.z += direction[2] * distance >> 12;
    }
    SetRotMatrix(&g_BattleSummonAlexanderQuad);
    SetTransMatrix(&g_BattleSummonAlexanderQuad);
    return (int)&g_BattleSummonAlexanderQuad;
}

// Spawns three shard mesh tasks per frame for the Alexander summon. Each shard gets a random
// variant, a random angle p, and a position at that angle around a point whose Y comes from actor
// record 3. Its velocity points along the same angle, with a random speed, and it gets a random
// value in scale. The task spawns only while the battle is not paused, and after its timer reaches
// 0x32 it retires itself by setting ownerSlot to 0xFFFF. Branches tested against a constant zero
// are never taken.
// FUNCTION: FF7 0x00504d72
void __cdecl BattleFx_SummonAlexanderSpawnShardsTask(void)
{
    BattleTaskSlot *localTaskSlot;
    int heading;
    int speed, shardIdx;
    BattleFxAlexanderShardSlot *shard;
    int thetaRand, yRand, magRand, scaleDraw;

    localTaskSlot = BATTLE_CURRENT_TASK_SLOT;
    if ((g_BattleFxSummonAlexanderSpawnShardsTaskInit & 1) == 0) {
        g_BattleFxSummonAlexanderSpawnShardsTaskInit |= 1;
        g_BattleSummonAlexanderDrawHandle = Gfx_GetPsxScratchpadPtr(0);
    }
    if (g_BattleIsPaused != 0) {
        return;
    }
    for (shardIdx = 0; shardIdx < 3; shardIdx++) {
        shard = (BattleFxAlexanderShardSlot *)BATTLE_NEW_TASK_SLOT(BattleFx_SummonAlexanderShardMeshTask);
        shard->variant = rand() % 3;
        if (DEAD_IN_RETAIL != 0) {
            thetaRand = 0xB00 /* 247.5 deg */;
        } else {
            thetaRand = rand() % 0xE00 - 0x300;
        }
        heading = thetaRand;
        shard->posX = CosFixed(heading) * 0xBB8 >> 12;
        if (DEAD_IN_RETAIL != 0) {
            yRand = 0xFFFFF448;
        } else {
            yRand = rand() % 4000 - 7000;
        }
        shard->posY = yRand + g_BattleActorRecords[3].posY;
        shard->posZ = (SinFixed(heading) * 0x5DC >> 12) - 500;
        if (DEAD_IN_RETAIL != 0) {
            magRand = 0x96;
        } else {
            magRand = rand() % 70 + 80;
        }
        speed = magRand;
        shard->velocityX = speed * CosFixed(heading) >> 12;
        shard->velocityY = 0;
        shard->velocityZ = speed * SinFixed(heading) >> 12;
        if (DEAD_IN_RETAIL != 0) {
            scaleDraw = 0x150;
        } else {
            scaleDraw = (rand() % 256) + 0x50;
        }
        shard->scale = scaleDraw;
    }
    (localTaskSlot->frameCounter)++;
    if (localTaskSlot->frameCounter >= 50) {
        localTaskSlot->ownerSlot = BATTLE_TASK_FREE;
    }
}

// Per-frame task for the shard-mesh stage of Alexander's summon. The first call fetches a data
// block for the shard rotation. Frames 0 to 9 use shard flag 0x80 and draw two offscreen sprite
// states. Frames 10 to 14 use flag 0x88 with a 12-bit fraction that rises from 0 to 4/5. After
// frame 14 the task sets resourceIndex to 0xFFFF, which ends it, and returns without drawing.
// Otherwise the shard's angles build a rotation matrix, its position is copied in, and the mesh is
// drawn with the light matrix applied. While the battle is not paused, the task moves the shard by
// its velocity, decays its X and Z velocity, adds a fixed step to its Y velocity, and ends the task
// once posY is above zero.
// FUNCTION: FF7 0x00504f7d
void __cdecl BattleFx_SummonAlexanderShardMeshTask(void)
{
    int localFrame;
    BattleFxSummonAlexanderShard *shardPtr;

    shardPtr = (BattleFxSummonAlexanderShard *)BATTLE_CURRENT_TASK_SLOT;
    if ((g_BattleFxSummonAlexanderShardMeshTaskInit & 1) == 0) {
        g_BattleFxSummonAlexanderShardMeshTaskInit |= 1;
        g_BattleSummonAlexanderShardRotation = (BattleFxAlexanderShardScratch *)Gfx_GetPsxScratchpadPtr(0);
    }
    localFrame = shardPtr->frame;
    if (localFrame < 10) {
        g_BattleSummonAlexanderSpriteRequest1.shardMeshFlags = 0x80;
        g_BattleSummonAlexanderSpriteRequest1.shardFraction = 0;
        Gfx_SetPsxPrimQuadState(9, 4, (GfxPsxSpriteQuadState *)Battle3d_GetOffscreenRenderObject(g_BattleSummonAlexanderOffscreenSlot1));
        Gfx_SetPsxPrimQuadState(0xB, 4, (GfxPsxSpriteQuadState *)Battle3d_GetOffscreenRenderObject(g_BattleSummonAlexanderOffscreenSlot2));
    } else {
        localFrame -= 10;
        if (localFrame < 5) {
            g_BattleSummonAlexanderSpriteRequest1.shardMeshFlags = 0x88;
            g_BattleSummonAlexanderSpriteRequest1.shardFraction = (localFrame << 12) / 5;
            Gfx_SetPsxPrimQuadState(9, 1, (GfxPsxSpriteQuadState *)Battle3d_GetOffscreenRenderObject(g_BattleSummonAlexanderOffscreenSlot3));
            Gfx_SetPsxPrimQuadState(0xB, 1, (GfxPsxSpriteQuadState *)Battle3d_GetOffscreenRenderObject(g_BattleSummonAlexanderOffscreenSlot4));
        } else {
            shardPtr->resourceIndex = 0xFFFF;
            return;
        }
    }
    g_BattleSummonAlexanderShardRotation->angleX = shardPtr->angleX << 4;
    g_BattleSummonAlexanderShardRotation->angleY = shardPtr->angleY << 4;
    g_BattleSummonAlexanderShardRotation->angleZ = shardPtr->angleZ << 4;
    RotMatrixXYZ(g_BattleSummonAlexanderShardRotation, &g_BattleSummonAlexanderShardRotation->matrix);
    g_BattleSummonAlexanderShardRotation->matrix.t[0] = shardPtr->posX;
    g_BattleSummonAlexanderShardRotation->matrix.t[1] = shardPtr->posY;
    g_BattleSummonAlexanderShardRotation->matrix.t[2] = shardPtr->posZ;
    g_BattleSummonAlexanderShardRotation->scaleZ = shardPtr->newRotation;
    g_BattleSummonAlexanderShardRotation->scaleY = g_BattleSummonAlexanderShardRotation->scaleZ;
    g_BattleSummonAlexanderShardRotation->scaleX = g_BattleSummonAlexanderShardRotation->scaleY;
    ScaleMatrix(&g_BattleSummonAlexanderShardRotation->matrix, &g_BattleSummonAlexanderShardRotation->scaleX);
    MultiplyMatrix(&g_BattleSummonAlexanderLightMatrix, &g_BattleSummonAlexanderShardRotation->matrix, &g_BattleSummonAlexanderShardRotation->matrix);
    SetRotMatrix(&g_BattleSummonAlexanderShardRotation->matrix);
    SetTransMatrix(&g_BattleSummonAlexanderShardRotation->matrix);
    g_BattleSummonAlexanderSpriteRequest1.shardMeshPtr = g_BattleSummonAlexanderResourceSubTablePtrs[shardPtr->resourceIndex];
    SetDrawColorRGB(0, 0, 0);
    RefreshGlobalTransformState();
    g_BattleOverlayDrawListHead = BattleFx_AlexanderDrawPsxMesh((BattleFxProceduralMesh *)&g_BattleSummonAlexanderSpriteRequest1.shardMeshPtr, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleOverlayDrawListHead);
    if (g_BattleIsPaused == 0) {
        (shardPtr->frame)++;
        shardPtr->posX += shardPtr->velocityX;
        shardPtr->posY += shardPtr->velocityY;
        if (shardPtr->posY > 0) {
            shardPtr->resourceIndex = 0xFFFF;
        } else {
            shardPtr->posZ += shardPtr->velocityZ;
            shardPtr->velocityX = shardPtr->velocityX * 0xF00 /* 0.9375 */ >> 12;
            shardPtr->velocityY = (shardPtr->velocityY * 0xF00 /* 0.9375 */ >> 12) + 50;
            shardPtr->velocityZ = shardPtr->velocityZ * 0xF00 /* 0.9375 */ >> 12;
            *(char *)&shardPtr->angleX += 8;
            *(char *)&shardPtr->angleY += 0x10;
            *(char *)&shardPtr->angleZ += 0x20;
        }
    }
}

/*
 * Transforms and submits textured PSX polygon packets from an Alexander summon mesh stream.
 */
// FUNCTION: FF7 0x005052e1
int __cdecl BattleFx_AlexanderDrawPsxMesh(BattleFxProceduralMesh *psxMesh, int orderingTable, int depthShift, int packetCursor)
{
    int cornerA;
    int ptB;
    int blobBase;
    int primSum;
    int selColorWord[2];
    int levelCap;
    BattleFxPsxQuadPacket *curPacketDEntry;
    int primIdx;
    int x; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    GfxPsxTexturedQuad *packetB;
    int bytesOut;
    int a; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    unsigned short modeWord;
    int localVertexC;
    BattleFxPsxQuadPacket *currTriPacket;
    int calcCapFlags;
    BattleFxAlexanderMeshStream *readPointer;
    GfxPsxTexturedQuad *packetOut;

    blobBase = psxMesh->meshData + 4;
    readPointer = (BattleFxAlexanderMeshStream *)(blobBase + *(int *)psxMesh->meshData);
    packetOut = (GfxPsxTexturedQuad *)Gfx_GetPsxPacketScratchPtr();
    primSum = readPointer->primSum;
    readPointer = (BattleFxAlexanderMeshStream *)((char *)readPointer + 2);
    modeWord = readPointer->primSum & 0x19F | psxMesh->attrBits;
    readPointer = (BattleFxAlexanderMeshStream *)((char *)readPointer + 2);
    cornerA = blobBase + readPointer->primSum;
    ptB = blobBase + readPointer->offsetQ;
    localVertexC = blobBase + readPointer->offsetVertex;
    for (primIdx = 0; primIdx < primSum; primIdx++) {
        StoreDeferredDrawArgs((void *)cornerA, (void *)ptB, (void *)localVertexC);
        ApplyDeferredDrawArgs();
        cornerA = blobBase + readPointer->offsetP;
        ptB = blobBase + readPointer->shadeOrOffset;
        localVertexC = blobBase + readPointer->nextOffsetA;
        Gfx_PsxStoreClearFlag(&calcCapFlags);
        if ((calcCapFlags & 0x60000) == 0) {
            if ((psxMesh->flags & BATTLE_FX_BZ_MORPH_DOUBLE_SIDED) != 0) {
                levelCap = 1;
            } else {
                Gfx_PsxStoreFrontFacing(&levelCap);
            }
            if (levelCap > 0) {
                packetOut->tag = 0x7000000;
                Gfx_ReadTransformOrderingDepth2(&bytesOut);
                packetOut->uv0Clut = readPointer->primWord;
                packetOut->uv1 = readPointer->uvWord0;
                packetOut->uv2 = readPointer->uvWord1;
                packetOut->texturePage = modeWord;
                if (g_BattleUiScalingMode != 2) {
                    packetOut->u0 >>= 1;
                    packetOut->v0 >>= 1;
                    packetOut->u1 >>= 1;
                    packetOut->v1 >>= 1;
                    packetOut->u2 >>= 1;
                    packetOut->v2 >>= 1;
                }
                if ((psxMesh->flags & BATTLE_FX_BZ_MORPH_FACE_GREY) != 0) {
                    selColorWord[0] = readPointer->offsetHandle & 0xFF;
                    selColorWord[0] = selColorWord[0] << 0x10 | 0x24000000 | selColorWord[0] << 8 | selColorWord[0];
                    if (psxMesh->vertexShade != 0) {
                        Gfx_ShadePsxVertexColor((CVECTOR *)selColorWord, psxMesh->vertexShade, &packetOut->colorVec);
                        packetOut->code = 0x24;
                    } else {
                        packetOut->color = selColorWord[0];
                    }
                } else {
                    packetOut->color = selColorWord[0] << 0x10 | 0x24000000 | selColorWord[0] << 8 | selColorWord[0];
                }
                if ((psxMesh->flags & BATTLE_FX_BZ_MORPH_SEMI_TRANSPARENT) != 0) {
                    packetOut->code |= 2;
                }
                Gfx_DrawPsxPrimitive(packetOut);
            }
        }
        readPointer = (BattleFxAlexanderMeshStream *)((char *)readPointer + 0x10);
    }
    primSum = readPointer->primSum;
    readPointer = (BattleFxAlexanderMeshStream *)((char *)readPointer + 4);
    packetB = packetOut;
    cornerA = blobBase + readPointer->primSum;
    ptB = blobBase + readPointer->offsetQ;
    localVertexC = blobBase + readPointer->offsetVertex;
    for (primIdx = 0; primIdx < primSum; primIdx++) {
        StoreDeferredDrawArgs((void *)cornerA, (void *)ptB, (void *)localVertexC);
        ApplyDeferredDrawArgs();
        cornerA = blobBase + readPointer->nextOffsetA;
        ptB = blobBase + readPointer->nextOffsetB;
        localVertexC = blobBase + readPointer->nextOffsetC;
        Gfx_PsxStoreClearFlag(&calcCapFlags);
        if ((calcCapFlags & 0x60000) == 0) {
            if ((psxMesh->flags & BATTLE_FX_BZ_MORPH_DOUBLE_SIDED) != 0) {
                levelCap = 1;
            } else {
                Gfx_PsxStoreFrontFacing(&levelCap);
            }
            if (levelCap >= 0) {
                SetPendingResourceHandle((GfxPsxShortVertexSlot *)(blobBase + readPointer->offsetHandle));
                ApplyPendingResourceHandle();
                Gfx_ReadTransformOrderingDepth2(&bytesOut);
                packetB->tag = 0x9000000;
                packetB->uv0Clut = readPointer->primWord;
                packetB->uv1 = readPointer->uvWord0;
                packetB->uv2 = readPointer->uvWord1;
                packetB->uv3 = readPointer->offsetP;
                packetB->texturePage = modeWord;
                if (g_BattleUiScalingMode != 2) {
                    packetB->u0 >>= 1;
                    packetB->v0 >>= 1;
                    packetB->u1 >>= 1;
                    packetB->v1 >>= 1;
                    packetB->u2 >>= 1;
                    packetB->v2 >>= 1;
                    packetB->u3 >>= 1;
                    packetB->v3 >>= 1;
                }
                if ((psxMesh->flags & BATTLE_FX_BZ_MORPH_FACE_GREY) != 0) {
                    selColorWord[0] = readPointer->shadeOrOffset & 0xFF;
                    selColorWord[0] = selColorWord[0] << 0x10 | 0x2C000000 | selColorWord[0] << 8 | selColorWord[0];
                    if (psxMesh->vertexShade != 0) {
                        Gfx_ShadePsxVertexColor((CVECTOR *)selColorWord, psxMesh->vertexShade, &packetB->colorVec);
                        packetB->code = 0x2C;
                    } else {
                        packetB->color = selColorWord[0];
                    }
                } else {
                    selColorWord[0] = psxMesh->vertexShade & 0xFF;
                    packetB->color = selColorWord[0] << 0x10 | 0x2C000000 | selColorWord[0] << 8 | selColorWord[0];
                }
                if ((psxMesh->flags & BATTLE_FX_BZ_MORPH_SEMI_TRANSPARENT) != 0) {
                    packetB->code |= 2;
                }
                Gfx_DrawPsxPrimitive(packetB);
            }
        }
        readPointer = (BattleFxAlexanderMeshStream *)((char *)readPointer + 0x14);
    }
    primSum = readPointer->primSum;
    readPointer = (BattleFxAlexanderMeshStream *)((char *)readPointer + 4);
    currTriPacket = (BattleFxPsxQuadPacket *)packetB;
    cornerA = blobBase + readPointer->primSum;
    ptB = blobBase + readPointer->offsetQ;
    localVertexC = blobBase + readPointer->offsetVertex;
    for (primIdx = 0; primIdx < primSum; primIdx++) {
        StoreDeferredDrawArgs((void *)cornerA, (void *)ptB, (void *)localVertexC);
        ApplyDeferredDrawArgs();
        cornerA = blobBase + readPointer->nextOffsetA;
        ptB = blobBase + readPointer->nextOffsetB;
        localVertexC = blobBase + readPointer->nextOffsetC;
        Gfx_PsxStoreClearFlag(&calcCapFlags);
        if ((calcCapFlags & 0x60000) == 0) {
            if ((psxMesh->flags & BATTLE_FX_BZ_MORPH_DOUBLE_SIDED) != 0) {
                levelCap = 1;
            } else {
                Gfx_PsxStoreFrontFacing(&levelCap);
            }
            if (levelCap >= 0) {
                currTriPacket->tag = 0x6000000;
                Gfx_ReadTransformOrderingDepth2(&bytesOut);
                if (psxMesh->vertexShade != 0) {
                    Gfx_ShadePsxTriVertexColors((CVECTOR *)&readPointer->primWord, (CVECTOR *)&readPointer->color1, (CVECTOR *)&readPointer->color2, psxMesh->vertexShade, (CVECTOR *)&currTriPacket->primWord, (CVECTOR *)&currTriPacket->color1, (CVECTOR *)&currTriPacket->color2);
                } else {
                    currTriPacket->primWord = readPointer->primWord;
                    currTriPacket->color1 = readPointer->color1;
                    currTriPacket->color2 = readPointer->color2;
                }
                if ((psxMesh->flags & BATTLE_FX_BZ_MORPH_SEMI_TRANSPARENT) != 0) {
                    currTriPacket->primCode |= 2;
                }
                Gfx_DrawPsxPrimitive(currTriPacket);
            }
        }
        readPointer = (BattleFxAlexanderMeshStream *)((char *)readPointer + 0x14);
    }
    primSum = readPointer->primSum;
    readPointer = (BattleFxAlexanderMeshStream *)((char *)readPointer + 4);
    curPacketDEntry = (BattleFxPsxQuadPacket *)currTriPacket;
    cornerA = blobBase + readPointer->primSum;
    ptB = blobBase + readPointer->offsetQ;
    localVertexC = blobBase + readPointer->offsetVertex;
    for (primIdx = 0; primIdx < primSum; primIdx++) {
        StoreDeferredDrawArgs((void *)cornerA, (void *)ptB, (void *)localVertexC);
        ApplyDeferredDrawArgs();
        cornerA = blobBase + readPointer->nextOffsetC;
        ptB = blobBase + readPointer->gouraudQuadOffsetB;
        localVertexC = blobBase + readPointer->gouraudQuadOffsetC;
        Gfx_PsxStoreClearFlag(&calcCapFlags);
        if ((calcCapFlags & 0x60000) == 0) {
            if ((psxMesh->flags & BATTLE_FX_BZ_MORPH_DOUBLE_SIDED) != 0) {
                levelCap = 1;
            } else {
                Gfx_PsxStoreFrontFacing(&levelCap);
            }
            if (levelCap >= 0) {
                SetPendingResourceHandle((GfxPsxShortVertexSlot *)(blobBase + readPointer->offsetHandle));
                ApplyPendingResourceHandle();
                Gfx_ReadTransformOrderingDepth2(&bytesOut);
                curPacketDEntry->tag = 0x8000000;
                if (psxMesh->vertexShade != 0) {
                    Gfx_ShadePsxTriVertexColors((CVECTOR *)&readPointer->primWord, (CVECTOR *)&readPointer->color1, (CVECTOR *)&readPointer->color2, psxMesh->vertexShade, (CVECTOR *)&curPacketDEntry->primWord, (CVECTOR *)&curPacketDEntry->color1, (CVECTOR *)&curPacketDEntry->color2);
                    Gfx_ShadePsxVertexColor((CVECTOR *)&readPointer->color3, psxMesh->vertexShade, (CVECTOR *)&curPacketDEntry->color3);
                } else {
                    curPacketDEntry->primWord = readPointer->primWord;
                    curPacketDEntry->color1 = readPointer->color1;
                    curPacketDEntry->color2 = readPointer->color2;
                    curPacketDEntry->color3 = readPointer->color3;
                }
                if ((psxMesh->flags & BATTLE_FX_BZ_MORPH_SEMI_TRANSPARENT) != 0) {
                    curPacketDEntry->primCode |= 2;
                }
                Gfx_DrawPsxPrimitive(curPacketDEntry);
            }
        }
        readPointer = (BattleFxAlexanderMeshStream *)((char *)readPointer + 0x18);
    }
    return (int)curPacketDEntry;
}

// When unpaused allocates four BattleFx_SummonAlexanderYStepAnimatedSpriteRecordTask records with half-turn random angles, X from cosine
// times 3000, Z from sine times 1500 minus 500, Y -6000 through -1001 and scale 0x1000 through
// 0x3FFF. Advances the parent counter and retires at forty-five or above; constant-false Y and
// scale branches are unused.
// FUNCTION: FF7 0x00505bc3
void __cdecl BattleFx_SummonAlexanderSpawnYStepAnimatedSpritesTask(void)
{
    int spriteIndex;
    BattleTaskSlot *taskPtr;
    int theta;
    BattleFxAlexanderSprite *sprite;
    int yRand, scaleValue;

    taskPtr = BATTLE_CURRENT_TASK_SLOT;
    if (g_BattleIsPaused != 0) {
        return;
    }
    for (spriteIndex = 0; spriteIndex < 4; spriteIndex++) {
        sprite = (BattleFxAlexanderSprite *)(BattleFx_SummonAlexanderClaimSpriteRecord((int)BattleFx_SummonAlexanderYStepAnimatedSpriteRecordTask));
        theta = rand() & 0x7FF;
        sprite->posX = CosFixed(theta) * 0xBB8 >> 12;
        if (DEAD_IN_RETAIL != 0) {
            yRand = 0xFFFFFC18;
        } else {
            yRand = rand() % 5000 - 6000;
        }
        sprite->timer = yRand;
        sprite->posY = (SinFixed(theta) * 0x5DC >> 12) - 500;
        if (DEAD_IN_RETAIL != 0) {
            scaleValue = 0x4000 /* 4.0 */;
        } else {
            scaleValue = rand() % 0x3000 + 0x1000;
        }
        sprite->scale = scaleValue;
    }
    (taskPtr->frameCounter)++;
    if (taskPtr->frameCounter >= 45) {
        taskPtr->ownerSlot = BATTLE_TASK_FREE;
    }
}

// One frame of the effect whose 0x20-byte slot is passed directly as record. Draws it with
// BattleFx_SummonAlexanderDrawAnimatedSprite(the position block after the first two shorts,
// frameCount, the angle of the following record), and while g_BattleIsPaused is zero advances
// frameCount, writing 0xFFFF to angularVelocity (the first short) once it reaches
// g_BattleSummonAlexanderTargetActorIdx and otherwise adding 0x82 to angle.
// FUNCTION: FF7 0x00505cf1
void __cdecl BattleFx_SummonAlexanderYStepAnimatedSpriteRecordTask(BattleFxRisingSpriteParticle *record)
{
    BattleFx_SummonAlexanderDrawAnimatedSprite((char *)record + 4, record->frameCount, record[1].angle);
    if (g_BattleIsPaused == 0) {
        (record->frameCount)++;
        if (record->frameCount >= g_BattleSummonAlexanderTargetActorIdx) {
            record->angularVelocity = 0xFFFF;
        } else {
            record->angle += 0x82;
        }
    }
}

// Screen shake over ten frames on the slot at &g_BattleHitLivewireEmitterRecords + (g_BattleActiveTaskSlotIdx << 5); does nothing
// while g_BattleIsPaused is nonzero. Each frame computes (counter << 12) / 0xA, subtracts it from
// 0x1000 and scales by 0x28 with a 12-bit shift, giving a counter-derived amplitude that starts at
// 0x28, then adds it to g_BattleCameraPosition.cameraPosY and g_BattleCameraFocalPoint.focalPointY on odd frames and
// subtracts it on even frames. Retires the slot with 0xFFFF after advancing the counter to 0xA or
// above.
// FUNCTION: FF7 0x00505d5f
void __cdecl BattleFx_SummonAlexanderCameraDecayShakeTask(void)
{
    BattleTaskSlot *taskPtr;
    int amplitude;

    taskPtr = BATTLE_CURRENT_TASK_SLOT;
    if (g_BattleIsPaused != 0) {
        return;
    }
    amplitude = (taskPtr->frameCounter << 12) / 10;
    amplitude = (0x1000 - amplitude) * 0x28 >> 12;
    if ((taskPtr->frameCounter & 1) != 0) {
        g_BattleCameraPosition.cameraPosY += amplitude;
        g_BattleCameraFocalPoint.focalPointY += amplitude;
    } else {
        g_BattleCameraPosition.cameraPosY -= amplitude;
        g_BattleCameraFocalPoint.focalPointY -= amplitude;
    }
    (taskPtr->frameCounter)++;
    if (taskPtr->frameCounter >= 10) {
        taskPtr->ownerSlot = BATTLE_TASK_FREE;
    }
}

// Draws the current slot through BattleFx_SummonAlexanderDrawAnimatedSprite before checking pause. When unpaused advances the
// counter and retires at or above g_BattleSummonAlexanderTargetActorIdx before motion; surviving slots integrate XYZ and
// damp only X/Z velocity by 0xF00/0x1000.
// FUNCTION: FF7 0x00505e2e
void __cdecl BattleFx_SummonAlexanderDampedDriftSpriteTask(void)
{
    BattleSummonAlexanderDriftSprite *task;

    task = (BattleSummonAlexanderDriftSprite *)BATTLE_CURRENT_TASK_SLOT;
    BattleFx_SummonAlexanderDrawAnimatedSprite((char *)task + 4, task->frame, task->scale);
    if (g_BattleIsPaused == 0) {
        (task->frame)++;
        if (task->frame >= g_BattleSummonAlexanderTargetActorIdx) {
            task->ownerSlot = BATTLE_TASK_FREE;
        } else {
            task->posX += task->velocityX;
            task->posY += task->velocityY;
            task->posZ += task->velocityZ;
            task->velocityX = task->velocityX * 0xF00 /* 0.9375 */ >> 12;
            task->velocityZ = task->velocityZ * 0xF00 /* 0.9375 */ >> 12;
        }
    }
}

/*
 * Battle task that spawns radial spark billboard sprites along Alexander's three beam lanes.
 */
// FUNCTION: FF7 0x00505f0e
void __cdecl BattleFx_SummonAlexanderSpawnRadialSparkSpritesTask(void)
{
    int p;
    BattleTaskSlot *taskSlot;
    int laneIndex;
    BattleFxRadialLivewireSlot *sparkPtr;
    int deltaRand, periodDraw, rotVal, sizeRand;
    taskSlot = BATTLE_CURRENT_TASK_SLOT;
    if ((g_BattleFxSummonAlexanderSpawnRadialSparkSpritesTaskInit & 1) == 0) {
        g_BattleFxSummonAlexanderSpawnRadialSparkSpritesTaskInit |= 1;
        g_BattleSummonAlexanderBeamScratch = (BattleFxTimelineState *)Gfx_GetPsxScratchpadPtr(0);
    }
    if (g_BattleIsPaused != 0) {
        return;
    }
    if (taskSlot->frameCounter == 0) {
        for (laneIndex = 0; laneIndex < 3; laneIndex++) {
            g_BattleSummonAlexanderAngles[laneIndex] = 0;
        }
    }
    for (laneIndex = 0; laneIndex < 3; laneIndex++) {
        if (g_BattleSummonAlexanderAngles[laneIndex]-- == 0) {
            if (DEAD_IN_RETAIL != 0)
                deltaRand = 0x700;
            else
                deltaRand = rand() % 1536 + 256;
            g_BattleSummonAlexanderPosDelta[laneIndex] = deltaRand;
            if (DEAD_IN_RETAIL != 0)
                periodDraw = 5;
            else
                periodDraw = rand() % 3 + 2;
            g_BattleSummonAlexanderAngles[laneIndex] = periodDraw;
            if (DEAD_IN_RETAIL != 0)
                rotVal = 0x190;
            else
                rotVal = rand() % 0x12C + 0x64;
            g_BattleSummonAlexanderRotation[laneIndex] = rotVal;
        }
        g_BattleSummonAlexanderBeamScratch->vecX = 0;
        g_BattleSummonAlexanderBeamScratch->wheelAngle = g_BattleSummonAlexanderPosDelta[laneIndex];
        g_BattleSummonAlexanderBeamScratch->spinSpeed = -0x120;
        RotMatrix((SVECTOR *)g_BattleSummonAlexanderBeamScratch, (char *)g_BattleSummonAlexanderBeamScratch + 8);
        sparkPtr = (BattleFxRadialLivewireSlot *)(BattleFx_SummonAlexanderClaimSpriteRecord((int)BattleFx_SummonAlexanderRadialSparkSpriteRecordTask));
        g_BattleSummonAlexanderBeamScratch->vecX = -300;
        g_BattleSummonAlexanderBeamScratch->wheelAngle = 0;
        g_BattleSummonAlexanderBeamScratch->spinSpeed = 0;
        TransformVectorToInt16((void *)((int)g_BattleSummonAlexanderBeamScratch + 8), (void *)g_BattleSummonAlexanderBeamScratch, (void *)g_BattleSummonAlexanderBeamScratch);
        sparkPtr->posX = g_BattleSummonAlexanderBeamScratch->vecX + (g_BattleSummonAlexanderDefaultPosition.sparkOriginX);
        sparkPtr->posY = g_BattleSummonAlexanderBeamScratch->wheelAngle + g_BattleSummonAlexanderDefaultPosition.sparkOriginY;
        sparkPtr->posZ = g_BattleSummonAlexanderBeamScratch->spinSpeed + g_BattleSummonAlexanderDefaultPosition.sparkOriginZ;
        g_BattleSummonAlexanderBeamScratch->vecX = -g_BattleSummonAlexanderRotation[laneIndex];
        g_BattleSummonAlexanderBeamScratch->wheelAngle = 0;
        g_BattleSummonAlexanderBeamScratch->spinSpeed = 0;
        TransformVectorToInt16((void *)((int)g_BattleSummonAlexanderBeamScratch + 8), (void *)g_BattleSummonAlexanderBeamScratch, (void *)((int)sparkPtr + 0xC));
        if (DEAD_IN_RETAIL != 0)
            sizeRand = 6144;
        else
            sizeRand = rand() % 2048 + 4096;
        sparkPtr->scaleOrVariant = sizeRand;
    }
    (taskSlot->frameCounter)++;
    if (taskSlot->frameCounter >= 5) {
        taskSlot->ownerSlot = BATTLE_TASK_FREE;
    }
}

// Selects sprite field two, installs its position and scale through BattleFx_SummonAlexanderInstallSpriteMatrix and draws with a
// counter-derived request short ORed with 0x8000 before checking pause. When unpaused advances and
// retires at ten or above before motion; surviving records integrate XYZ and damp all velocity
// components by 0xE00/0x1000.
// FUNCTION: FF7 0x00506205
void __cdecl BattleFx_SummonAlexanderRadialSparkSpriteRecordTask(BattleFxRadialLivewire *record)
{
    (*(int *)((char *)&g_BattleSummonAlexanderSubTableDesc + 0x8)) = Gfx_ModelTableGetLoadedRecord(2, g_BattleSummonAlexanderTableCursor);
    (*(int *)((char *)&g_BattleSummonAlexanderSubTableDesc + 0xc)) = Gfx_ModelTableGetSpriteObject(2, g_BattleSummonAlexanderTableCursor);
    BattleFx_SummonAlexanderInstallSpriteMatrix((char *)record + 4, (short)record->scale, 0);
    g_BattleSummonAlexanderSpriteRequest2.spriteFrame = record->frame * g_BattleSummonAlexanderTargetActorIdx / 0xA | 0x8000;
    g_BattleOverlayDrawListHead = BattleFx_SubmitSpriteDraw(&(*(int *)((char *)&g_BattleSummonAlexanderSubTableDesc + 0x8)), g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleOverlayDrawListHead);
    if (g_BattleIsPaused == 0) {
        (record->frame)++;
        if (record->frame >= 10) {
            record->spriteIndex = 0xFFFF;
        } else {
            record->posX += record->velocityX;
            record->posY += record->velocityY;
            record->posZ += record->velocityZ;
            record->velocityX = record->velocityX * 0xE00 /* 0.875 */ >> 12;
            record->velocityY = record->velocityY * 0xE00 /* 0.875 */ >> 12;
            record->velocityZ = record->velocityZ * 0xE00 /* 0.875 */ >> 12;
        }
    }
}

/*
 * Battle task that emits paired beam primitives along the active Alexander summon timeline.
 */
// FUNCTION: FF7 0x00506350
void __cdecl BattleFx_SummonAlexanderSpawnPrimitivePairsTask(void)
{
    int rampIdx;
    int q; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    BattleFxAlexanderPairTask *taskPtr;
    int side;
    BattleFxAlexanderPrimitivePair *pairPtr;

    taskPtr = (BattleFxAlexanderPairTask *)BATTLE_CURRENT_TASK_SLOT;
    if ((g_BattleFxSummonAlexanderSpawnPrimitivePairsTaskInit & 1) == 0) {
        g_BattleFxSummonAlexanderSpawnPrimitivePairsTaskInit |= 1;
        g_BattleSummonAlexanderTimelineState = (struct BattleFxTimelineState *)(Gfx_GetPsxScratchpadPtr(0));
    }
    if (g_BattleIsPaused != 0) {
        return;
    }
    g_BattleSummonAlexanderTimelineState->vecX = 0;
    g_BattleSummonAlexanderTimelineState->wheelAngle = taskPtr->wheelAngle;
    g_BattleSummonAlexanderTimelineState->spinSpeed = 0;
    RotMatrix((SVECTOR *)g_BattleSummonAlexanderTimelineState, (char *)g_BattleSummonAlexanderTimelineState + 0x10);
    for (side = 0; side < 2; side++) {
        g_BattleSummonAlexanderTimelineState->posX = CosFixed(taskPtr->angleA) * 0xBB8 >> 12;
        g_BattleSummonAlexanderTimelineState->vecY = 0;
        g_BattleSummonAlexanderTimelineState->posY = (SinFixed(taskPtr->angleA) * 0x3E8 >> 12) + (taskPtr->amplitude * SinFixed(taskPtr->angleB) >> 12);
        TransformVectorToInt16((void *)(((int)g_BattleSummonAlexanderTimelineState) + 0x10), (void *)(((int)g_BattleSummonAlexanderTimelineState) + 8), (void *)(((int)g_BattleSummonAlexanderTimelineState) + 8));
        g_BattleSummonAlexanderTimelineState->posY += 5000;
        taskPtr->angleA += taskPtr->angleStepA;
        taskPtr->angleB += taskPtr->angleStepB;
        g_BattleSummonAlexanderTimelineState->vecX = CosFixed(taskPtr->angleA) * 0xBB8 >> 12;
        g_BattleSummonAlexanderTimelineState->wheelAngle = 0;
        g_BattleSummonAlexanderTimelineState->spinSpeed = (SinFixed(taskPtr->angleA) * 0x3E8 >> 12) + (taskPtr->amplitude * SinFixed(taskPtr->angleB) >> 12);
        TransformVectorToInt16((void *)(((int)g_BattleSummonAlexanderTimelineState) + 0x10), (void *)((int)g_BattleSummonAlexanderTimelineState), (void *)((int)g_BattleSummonAlexanderTimelineState));
        g_BattleSummonAlexanderTimelineState->spinSpeed += 0x1388;
        pairPtr = (BattleFxAlexanderPrimitivePair *)BATTLE_NEW_TASK_SLOT(BattleFx_SummonAlexanderGradientTriangleTask);
        pairPtr->pairIndex = taskPtr->pendingPairIndex;
        pairPtr->side = 1 - side;
        if (taskPtr->pairIndex < 10) {
            pairPtr->stepA = 0;
            pairPtr->stepB = 0;
        } else {
            rampIdx = side + taskPtr->pairIndex * 2 + -20;
            pairPtr->stepB = (rampIdx << 12) / 10;
            rampIdx++;
            pairPtr->stepA = (rampIdx << 12) / 10;
        }
        pairPtr->cornerA = *(SVECTOR *)g_BattleSummonAlexanderTimelineState;
        pairPtr->cornerB = *(SVECTOR *)&g_BattleSummonAlexanderTimelineState->posX;
        pairPtr = (BattleFxAlexanderPrimitivePair *)BATTLE_NEW_TASK_SLOT(BattleFx_SummonAlexanderGradientStripQuadsTask);
        pairPtr->pairIndex = taskPtr->pairIndex;
        pairPtr->cornerA = *(SVECTOR *)g_BattleSummonAlexanderTimelineState;
        pairPtr->cornerB = *(SVECTOR *)&g_BattleSummonAlexanderTimelineState->posX;
    }
    (taskPtr->pairIndex)++;
    if (taskPtr->pairIndex >= 15) {
        taskPtr->pendingPairIndex = 0xFFFF;
    }
}

// Per-frame task that draws one gradient-shaded triangle of Alexander's summon. The first call
// fetches a data block as the triangle state. Each frame it sets bit 2 of byte 7 of the render
// state, sets the matrices, and transforms the triangle at pointIndex. The draw is skipped when the
// transform result has bits 0x60000 set. Otherwise each blend value moves toward 0x1000 by step/6
// and (step + 1)/6, both are converted to packed colours, written into the primitive, and drawn.
// While not paused, the task advances step by 2, and when step reaches 6 it sets pointIndex to
// 0xFFFF to end the task.
// FUNCTION: FF7 0x005066c7
void __cdecl BattleFx_SummonAlexanderGradientTriangleTask(void)
{
    int p;
    int curMixedB;
    int r; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    BattleFxAlexanderGradientState *taskSlot;
    int frac;
    int packedB;
    int wordA;
    int colorA;

    taskSlot = (BattleFxAlexanderGradientState *)BATTLE_CURRENT_TASK_SLOT;
    if ((g_BattleFxSummonAlexanderGradientTriangleTaskInit & 1) == 0) {
        g_BattleFxSummonAlexanderGradientTriangleTaskInit |= 1;
        g_BattleSummonAlexanderTriangleState = Gfx_GetPsxScratchpadPtr(0);
    }
    g_pBattleSummonAlexanderGradientTriPacket = (BattleFxPsxGouraudTriPacket *)Gfx_GetPsxPacketScratchPtr();
    g_pBattleSummonAlexanderGradientTriPacket->code |= 2;
    SetRotMatrix(&g_BattleSummonAlexanderLightMatrix);
    SetTransMatrix(&g_BattleSummonAlexanderLightMatrix);
    RefreshGlobalTransformState();
    Gfx_TransformTriangleReturnDepth((void *)(taskSlot->pointIndex * 8 + ((int)&g_BattleSummonAlexanderDefaultPosition + 8)), &taskSlot->cornerA, &taskSlot->cornerB, (void *)(g_BattleSummonAlexanderTriangleState + 4), (void *)(g_BattleSummonAlexanderTriangleState + 8));
    if ((*(int *)((char *)g_BattleSummonAlexanderTriangleState + 8) & 0x60000) == 0) {
        frac = (taskSlot->step << 12) / 6;
        p = taskSlot->blendA + ((0x1000 - taskSlot->blendA) * frac >> 12);
        frac = (taskSlot->step + 1 << 12) / 6;
        curMixedB = taskSlot->blendB + ((0x1000 - taskSlot->blendB) * frac >> 12);
        colorA = BattleFx_SummonAlexanderGradientToPackedColor(p);
        wordA = colorA;
        packedB = BattleFx_SummonAlexanderGradientToPackedColor(curMixedB);
        g_pBattleSummonAlexanderGradientTriPacket->colorWord0 = wordA | 0x32000000;
        g_pBattleSummonAlexanderGradientTriPacket->colorWord1 = colorA;
        g_pBattleSummonAlexanderGradientTriPacket->colorWord2 = packedB;
        g_pBattleSummonAlexanderGradientTriPacket->tag = 0x6000000;
        Gfx_DrawPsxPrimitive(g_pBattleSummonAlexanderGradientTriPacket);
        g_BattleOverlayDrawListHead = (int)g_pBattleSummonAlexanderGradientTriPacket;
    }
    if (g_BattleIsPaused == 0) {
        taskSlot->step += 2;
        if (taskSlot->step >= 6) {
            taskSlot->pointIndex = 0xFFFF;
        }
    }
}

// Maps a 0..0xFFF hue-like value in hue onto a packed 0x00BBGGRR colour: three 0x555-wide bands
// each scale hue*3 by fixed constants (>>12) with per-band offsets into three unsigned char
// lanes, returned as b | c<<8 | a<<16. Returns 0 for hue >= 4095.
// FUNCTION: FF7 0x005068ae
int __cdecl BattleFx_SummonAlexanderGradientToPackedColor(int hue)
{
    unsigned char highByte;
    unsigned char red;
    unsigned char green;

    if (hue < 1365) {
        hue = hue * 3;
        red = (hue * -0x80 >> 12) + 0x80;
        green = (hue * -0x40 >> 12) + 0x80;
        highByte = (hue * 0 >> 12) + 0x80;
    } else {
        hue = hue - 0x555;
        if (hue < 1365) {
            hue = hue * 3;
            red = (hue * 0x20 >> 12) + 0;
            green = (hue * -0x40 >> 12) + 0x40;
            highByte = (hue * -0x40 >> 12) + 0x80;
        } else {
            hue = hue - 0x555;
            if (hue < 1365) {
                hue = hue * 3;
                red = (hue * -0x20 >> 12) + 0x20;
                green = (hue * 0 >> 12) + 0;
                highByte = (hue * -0x40 >> 12) + 0x40;
            } else {
                return 0;
            }
        }
    }
    return red | (green << 8) | (highByte << 16);
}

// Per-frame task that draws the gradient strip of two quads of Alexander's summon. The first call
// fetches a data block as the quad state. Each frame it sets bit 2 of byte 7 of the render state
// and sets the matrices. It picks a width offset s and a colour r from stepCount plus startIndex.
// Below 15 it uses s = 0x64 and grey 0x808080. From 15 to 29, s rises toward 0x64 + 0x384 and the
// green and blue channels fade to zero while red stays at 0x80. From 30 on, s is 0x3E8 and r is
// 0x80. The strip is transformed and drawn twice, with the colour words built from r. The second
// pass moves the depth, level, start and end fields by s again.
// FUNCTION: FF7 0x005069ba
void __cdecl BattleFx_SummonAlexanderGradientStripQuadsTask(void)
{
    int stepIdx;
    BattleFxAlexanderStripTask *taskSlot;
    int color, wOffset, ratio;

    taskSlot = (BattleFxAlexanderStripTask *)BATTLE_CURRENT_TASK_SLOT;
    if ((g_BattleFxSummonAlexanderGradientStripQuadsTaskInit & 1) == 0) {
        g_BattleFxSummonAlexanderGradientStripQuadsTaskInit |= 1;
        g_BattleSummonAlexanderStripQuad = (struct BattleFxShardQuad *)(Gfx_GetPsxScratchpadPtr(0));
    }
    g_pBattleSummonAlexanderStripPacket = (BattleFxAlexanderGradient *)Gfx_GetPsxPacketScratchPtr();
    g_pBattleSummonAlexanderStripPacket->code |= 2;
    SetRotMatrix(&g_BattleSummonAlexanderLightMatrix);
    SetTransMatrix(&g_BattleSummonAlexanderLightMatrix);
    RefreshGlobalTransformState();
    stepIdx = taskSlot->stepCount + taskSlot->startIndex;
    if (stepIdx < 15) {
        wOffset = 0x64;
        color = 0x808080;
    } else {
        stepIdx -= 15;
        if (stepIdx < 15) {
            ratio = (stepIdx << 12) / 15;
            wOffset = (ratio * 0x384 >> 12) + 0x64;
            color = (ratio * 0 >> 12) + 0x80 | (ratio * -0x80 >> 12) + 0x80 << 8 | (ratio * -0x80 >> 12) + 0x80 << 16;
        } else {
            wOffset = 0x3E8;
            color = 0x80;
        }
    }
    g_BattleSummonAlexanderStripQuad->corner2X = taskSlot->corner2X;
    g_BattleSummonAlexanderStripQuad->corner0X = g_BattleSummonAlexanderStripQuad->corner2X;
    g_BattleSummonAlexanderStripQuad->depth = taskSlot->corner0X - wOffset;
    g_BattleSummonAlexanderStripQuad->stripLevel = taskSlot->corner0X;
    g_BattleSummonAlexanderStripQuad->corner2Y = 0;
    g_BattleSummonAlexanderStripQuad->corner0Y = 0;
    g_BattleSummonAlexanderStripQuad->corner3X = taskSlot->corner3X;
    g_BattleSummonAlexanderStripQuad->corner1X = g_BattleSummonAlexanderStripQuad->corner3X;
    g_BattleSummonAlexanderStripQuad->stripStart = taskSlot->corner1X - wOffset;
    g_BattleSummonAlexanderStripQuad->stripEnd = taskSlot->corner1X;
    g_BattleSummonAlexanderStripQuad->corner3Y = 0;
    g_BattleSummonAlexanderStripQuad->corner1Y = 0;
    Gfx_TransformQuadReturnDepthAlt((SVECTOR *)((int)g_BattleSummonAlexanderStripQuad), (SVECTOR *)(((int)g_BattleSummonAlexanderStripQuad) + 8), (SVECTOR *)(((int)g_BattleSummonAlexanderStripQuad) + 0x10), (SVECTOR *)(((int)g_BattleSummonAlexanderStripQuad) + 0x18), (int *)(((int)g_BattleSummonAlexanderStripQuad) + 0x20), (int *)(((int)g_BattleSummonAlexanderStripQuad) + 0x24));
    if ((g_BattleSummonAlexanderStripQuad->flags & 0x60000) == 0) {
        g_pBattleSummonAlexanderStripPacket->tag = 0x8000000;
        g_pBattleSummonAlexanderStripPacket->colorWord1 = 0x3A000000;
        g_pBattleSummonAlexanderStripPacket->colorWord0 = 0x3A000000;
        g_pBattleSummonAlexanderStripPacket->colorWord3 = color;
        g_pBattleSummonAlexanderStripPacket->colorWord2 = color;
        Gfx_DrawPsxPrimitive(g_pBattleSummonAlexanderStripPacket);
    }
    g_BattleSummonAlexanderStripQuad->depth += wOffset;
    g_BattleSummonAlexanderStripQuad->stripLevel += wOffset;
    g_BattleSummonAlexanderStripQuad->stripStart += wOffset;
    g_BattleSummonAlexanderStripQuad->stripEnd += wOffset;
    Gfx_TransformQuadReturnDepthAlt((SVECTOR *)((int)g_BattleSummonAlexanderStripQuad), (SVECTOR *)(((int)g_BattleSummonAlexanderStripQuad) + 8), (SVECTOR *)(((int)g_BattleSummonAlexanderStripQuad) + 0x10), (SVECTOR *)(((int)g_BattleSummonAlexanderStripQuad) + 0x18), (int *)(((int)g_BattleSummonAlexanderStripQuad) + 0x20), (int *)(((int)g_BattleSummonAlexanderStripQuad) + 0x24));
    if ((g_BattleSummonAlexanderStripQuad->flags & 0x60000) == 0) {
        g_pBattleSummonAlexanderStripPacket->tag = 0x8000000;
        g_pBattleSummonAlexanderStripPacket->colorWord1 = color | 0x3A000000;
        g_pBattleSummonAlexanderStripPacket->colorWord0 = g_pBattleSummonAlexanderStripPacket->colorWord1;
        g_pBattleSummonAlexanderStripPacket->colorWord3 = 0x3A000000;
        g_pBattleSummonAlexanderStripPacket->colorWord2 = 0x3A000000;
        Gfx_DrawPsxPrimitive(g_pBattleSummonAlexanderStripPacket);
    }
    g_BattleOverlayDrawListHead = (int)g_pBattleSummonAlexanderStripPacket;
    if (g_BattleIsPaused == 0) {
        (taskSlot->stepCount)++;
        if (taskSlot->stepCount + taskSlot->startIndex >= 35) {
            taskSlot->startIndex = 0xFFFF;
        }
    }
}

// Per-frame handler for the current battle-effect slot (a 0x20-byte task record). Stores
// Gfx_ModelTableGetRenderObject(0, g_BattleSummonAlexanderTableCursor) in
// g_BattleSummonAlexanderModelDrawRequest.tableValue. Below frame 5 it zeroes the request's scale;
// from frame 5 on it retires the slot (stage 0xFFFF) and returns. The branch between them, which
// writes ((frame - 5) << 12) / 0 (a literal division by zero), needs frame - 5 < 0 and is never
// taken. Then computes w = (frame << 12) / 5 and r = (w * 0x5B00 >> 12) + 0x500, calls
// BattleFx_SummonAlexanderInstallSpriteMatrix(slot + 4, r, 0) and SetDrawColorRGB(0, 0, 0), submits
// the request's draw with BattleFx_SubmitModelDraw into the OT bucket
// g_BattleCurrentOrderingTable + BATTLE_OT_AFTER_SORTED_5 (shift 0, cursor g_BattleOverlayDrawListHead), and
// increments the frame counter unless g_BattleIsPaused is set.
// FUNCTION: FF7 0x00506d87
void __cdecl BattleFx_SummonAlexanderScalingModelTask(void)
{
    int scale, nextFrame;
    BattleFxPhaseControllerTask *rec;
    int frac;

    rec = (BattleFxPhaseControllerTask *)BATTLE_CURRENT_TASK_SLOT;
    g_BattleSummonAlexanderModelDrawRequest.tableValue = Gfx_ModelTableGetRenderObject(0, g_BattleSummonAlexanderTableCursor);
    nextFrame = rec->frameCount;
    if (nextFrame < 5) {
        g_BattleSummonAlexanderModelDrawRequest.scale = 0;
    } else {
        nextFrame -= 5;
        if (nextFrame < 0) {
            frac = (nextFrame << 12) / 0;
            g_BattleSummonAlexanderModelDrawRequest.scale = frac;
        } else {
            rec->stage = 0xFFFF;
            return;
        }
    }
    frac = (rec->frameCount << 12) / 5;
    scale = (frac * 0x5B00 /* 5.6875 */ >> 12) + 0x500;
    BattleFx_SummonAlexanderInstallSpriteMatrix((char *)rec + 4, scale, 0);
    SetDrawColorRGB(0, 0, 0);
    g_BattleOverlayDrawListHead = BattleFx_SubmitModelDraw((BattleFxModelDraw *)(((char *)&g_BattleSummonAlexanderModelDrawRequest + 0x8)), g_BattleCurrentOrderingTable + BATTLE_OT_AFTER_SORTED_5, 0, g_BattleOverlayDrawListHead);
    if (g_BattleIsPaused == 0) {
        rec->frameCount += 1;
    }
}

// When unpaused allocates three BattleFx_SummonAlexanderScalingMeshTask slots with sector-derived random angles, radial XZ at
// radius 1000 shifted Z by 5000 and Y zero. Stores negative speed 512 through 767, angle, zero and
// scale 0x1000 through 0x1FFF; advances the parent counter and retires at three or above.
// Constant-false speed and scale branches are unused.
// FUNCTION: FF7 0x00506e9d
void __cdecl BattleFx_SummonAlexanderSpawnScalingMeshesTask(void)
{
    int angle;
    BattleTaskSlot *task;
    int meshIdx;
    BattleFxAlexanderScalingMesh *pMesh;
    int speedValue, bytesDraw;

    task = BATTLE_CURRENT_TASK_SLOT;
    if (g_BattleIsPaused != 0) {
        return;
    }
    for (meshIdx = 0; meshIdx < 3; meshIdx++) {
        pMesh = (BattleFxAlexanderScalingMesh *)BATTLE_NEW_TASK_SLOT(BattleFx_SummonAlexanderScalingMeshTask);
        angle = meshIdx * 0xE00 / 3 + rand() % 0x4AA + -0x100;
        pMesh->x = SinFixed(angle) * 0x3E8 >> 12;
        pMesh->y = 0;
        pMesh->z = (CosFixed(angle) * 0x3E8 >> 12) + 5000;
        if (DEAD_IN_RETAIL != 0) {
            speedValue = 768;
        } else {
            speedValue = rand() % 256 + 512;
        }
        pMesh->speed = -speedValue;
        pMesh->angle = angle;
        pMesh->rotZ = 0;
        if (DEAD_IN_RETAIL != 0) {
            bytesDraw = 0x2000;
        } else {
            bytesDraw = rand() % 4096 + 4096;
        }
        pMesh->scale = bytesDraw;
    }
    (task->frameCounter)++;
    if (task->frameCounter >= 3) {
        task->ownerSlot = BATTLE_TASK_FREE;
    }
}

// Per-frame task that scales and draws the mesh of Alexander's summon through the global animation
// config. The first call fetches a data block for the transform matrix and sets its scale fields to
// 0x1000. For the first five frames the scale grows as q->scale times frame/5 and scalingMeshParam
// is 0. For the next five frames the scale holds at q->scale and scalingMeshParam takes the same
// fraction. After ten frames the task sets ownerSlot to 0xFFFF and returns. Each frame the rotation
// comes from the mesh's speed, angle and rotZ members and the translation from x, y and z. The matrix is scaled, multiplied with the
// light matrix, set, and the mesh is drawn. While not paused, the frame counter advances.
// FUNCTION: FF7 0x0050701d
void __cdecl BattleFx_SummonAlexanderScalingMeshTask(void)
{
    int localFrame;
    BattleFxAlexanderScalingMesh *mesh;
    int ratio;

    mesh = (BattleFxAlexanderScalingMesh *)BATTLE_CURRENT_TASK_SLOT;
    if ((g_BattleFxSummonAlexanderScalingMeshTaskInit & 1) == 0) {
        g_BattleFxSummonAlexanderScalingMeshTaskInit |= 1;
        g_BattleSummonAlexanderTable.scalingScratch = (BattleFxAlexanderScalingScratch *)Gfx_GetPsxScratchpadPtr(0);
    }
    g_BattleSummonAlexanderTable.scalingScratch->scaleZ = 0x1000 /* 1.0 */;
    g_BattleSummonAlexanderTable.scalingScratch->scaleY = 0x1000 /* 1.0 */;
    localFrame = mesh->frameCount;
    if (localFrame < 5) {
        ratio = (localFrame << 12) / 5;
        g_BattleSummonAlexanderTable.scalingScratch->scaleX = mesh->scale * ratio >> 12;
        g_BattleSummonAlexanderAnimConfig.scalingMeshParam = 0;
    } else {
        localFrame -= 5;
        if (localFrame < 5) {
            ratio = (localFrame << 12) / 5;
            g_BattleSummonAlexanderTable.scalingScratch->scaleX = mesh->scale;
            g_BattleSummonAlexanderAnimConfig.scalingMeshParam = ratio << 12 >> 12;
        } else {
            mesh->ownerSlot = BATTLE_TASK_FREE;
            return;
        }
    }
    RotMatrix((SVECTOR *)((int)mesh + 0xC), &g_BattleSummonAlexanderTable.scalingScratch->matrix);
    g_BattleSummonAlexanderTable.scalingScratch->matrix.t[0] = mesh->x;
    g_BattleSummonAlexanderTable.scalingScratch->matrix.t[1] = mesh->y;
    g_BattleSummonAlexanderTable.scalingScratch->matrix.t[2] = mesh->z;
    ScaleMatrix(&g_BattleSummonAlexanderTable.scalingScratch->matrix, &g_BattleSummonAlexanderTable.scalingScratch->scaleX);
    MultiplyMatrix(&g_BattleSummonAlexanderLightMatrix, &g_BattleSummonAlexanderTable.scalingScratch->matrix, &g_BattleSummonAlexanderTable.scalingScratch->matrix);
    SetRotMatrix(&g_BattleSummonAlexanderTable.scalingScratch->matrix);
    SetTransMatrix(&g_BattleSummonAlexanderTable.scalingScratch->matrix);
    SetDrawColorRGB(0, 0, 0);
    g_BattleOverlayDrawListHead = BattleFx_AlexanderDrawPsxMesh((BattleFxProceduralMesh *)&g_BattleSummonAlexanderAnimConfig, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleOverlayDrawListHead);
    if (g_BattleIsPaused == 0) {
        (mesh->frameCount)++;
    }
}

/*
 * Battle task that scales and draws the expanding Alexander judgment dome model.
 */
// FUNCTION: FF7 0x005071f7
void __cdecl BattleFx_SummonAlexanderGrowingModelTask(void)
{
    BattleFxPhaseControllerTask *taskPtr;
    int nextFrame;
    int iteration, ramp, wave;

    taskPtr = (BattleFxPhaseControllerTask *)BATTLE_CURRENT_TASK_SLOT;
    if ((g_BattleFxSummonAlexanderGrowingModelTaskInit & 1) == 0) {
        g_BattleFxSummonAlexanderGrowingModelTaskInit |= 1;
        g_pBattleSummonAlexanderGrowingModelMatrix = (PsxMatrix *)Gfx_GetPsxScratchpadPtr(0);
    }
    g_BattleSummonAlexanderAnimConfig.growingModelDraw = Gfx_ModelTableGetRenderObject(1, g_BattleSummonAlexanderTableCursor);
    nextFrame = taskPtr->frameCount;
    if (nextFrame < 15) {
        g_BattleSummonAlexanderAnimConfig.growthFraction = 0;
    } else {
        nextFrame -= 15;
        if (nextFrame < 10) {
            g_BattleSummonAlexanderAnimConfig.growthFraction = (nextFrame << 12) / 10;
        } else {
            taskPtr->stage = 0xFFFF;
            return;
        }
    }
    ramp = (taskPtr->frameCount << 12) / 25;
    wave = ramp;
    for (iteration = 0; iteration < 4; iteration++) {
        wave = SinFixed(wave / 4);
    }
    ramp = (wave * 0x600 /* 0.375 */ >> 12) + (ramp * 0xA00 /* 0.625 */ >> 12);
    g_BattleSummonAlexanderScaleFactor = (ramp * 0 >> 12) + 0x2500;
    g_BattleSummonAlexanderScaleFixed12 = g_BattleSummonAlexanderScaleFactor;
    (*(short *)&g_BattleSummonAlexanderScaleVector) = ramp * 0x3500 /* 3.3125 */ >> 12;
    MultiplyMatrix(&g_BattleSummonAlexanderLightMatrix, &g_BattleSummonAlexanderScaleFixed12, g_pBattleSummonAlexanderGrowingModelMatrix);
    SetRotMatrix(g_pBattleSummonAlexanderGrowingModelMatrix);
    SetTransMatrix(g_pBattleSummonAlexanderGrowingModelMatrix);
    SetDrawColorRGB(0, 0, 0);
    g_BattleOverlayDrawListHead = BattleFx_SubmitModelDraw((BattleFxModelDraw *)&g_BattleSummonAlexanderAnimConfig.growingModelDraw, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleOverlayDrawListHead);
    if (g_BattleIsPaused == 0) {
        (taskPtr->frameCount)++;
    }
}

// One frame of a twelve-frame sprite animation on the slot at &g_BattleHitLivewireEmitterRecords + (g_BattleActiveTaskSlotIdx << 5).
// It uses the slot's frame counter, sign-extended through a shift pair, as an index
// into the int table at &g_BattleSummonAlexanderBoneIndices, retires the slot with 0xFFFF once that index reaches 0xC,
// and otherwise installs the matrix at &g_BattleSummonAlexanderBaseDistance as both rotation and translation, resolves
// the indexed entry through Gfx_ModelTableGetLoadedRecord and Gfx_ModelTableGetSpriteObject against
// g_BattleSummonAlexanderTableCursor into g_BattleSummonAlexanderMatrixConfig/g_BattleSummonAlexanderMatrixConfig.drawObj, and appends the draw with BattleFx_SubmitSpriteDraw
// at g_BattleCurrentOrderingTable + BATTLE_OT_AFTER_SORTED_5 with mode 0. The counter only advances while g_BattleIsPaused is zero.
// FUNCTION: FF7 0x005073c3
void __cdecl BattleFx_SummonAlexanderAnimatedSpriteTask(void)
{
    int frameIdx;
    BattleTaskSlot *task;

    task = BATTLE_CURRENT_TASK_SLOT;
    frameIdx = task->frameCounter << 8 >> 8;
    if (frameIdx >= 12) {
        task->ownerSlot = BATTLE_TASK_FREE;
    } else {
        SetRotMatrix(&g_BattleSummonAlexanderBaseDistance);
        SetTransMatrix(&g_BattleSummonAlexanderBaseDistance);
        (g_BattleSummonAlexanderMatrixConfig.spriteGroup) = (BattleFxSpriteGroup *)Gfx_ModelTableGetLoadedRecord(g_BattleSummonAlexanderBoneIndices[frameIdx], g_BattleSummonAlexanderTableCursor);
        g_BattleSummonAlexanderMatrixConfig.drawObj = Gfx_ModelTableGetSpriteObject(g_BattleSummonAlexanderBoneIndices[frameIdx], g_BattleSummonAlexanderTableCursor);
        g_BattleOverlayDrawListHead = BattleFx_SubmitSpriteDraw(&g_BattleSummonAlexanderMatrixConfig, g_BattleCurrentOrderingTable + BATTLE_OT_AFTER_SORTED_5, 0, g_BattleOverlayDrawListHead);
        if (g_BattleIsPaused == 0) {
            (task->frameCounter)++;
        }
    }
}

// Per-frame task for the Alexander shards. Its first call sets bit 1 of the table flag byte and
// loads the rotation record from Gfx_GetPsxScratchpadPtr(0). Frames 0 to 7 use flags 0x80 with scatter
// fraction 0 and the first pair of offscreen objects. Frames 8 to 13 use flags 0x88, a scatter
// fraction of (frame - 8) / 6 in 12-bit fixed point, and the second pair. From frame 14 it sets
// meshIndex to 0xFFFF and returns, which retires the slot. Unless the game is paused it advances
// the frame, moves posY by velocityY - 0x1E, decays velocityY by 0xD00 and adds 4, 8 and 0x15 to
// the angles.
// FUNCTION: FF7 0x0050749f
void __cdecl BattleFx_SummonAlexanderScatteredShardMeshTask(void)
{
    int localFrame;
    BattleFxAlexanderShardRecord *shardPtr;

    shardPtr = (BattleFxAlexanderShardRecord *)BATTLE_CURRENT_TASK_SLOT;
    if ((*(unsigned char *)&g_BattleSummonAlexanderTable.shardTaskInit & 1) == 0) {
        g_BattleSummonAlexanderTable.shardTaskInit |= 1;
        g_BattleSummonAlexanderScatterRotation = (BattleFxAlexanderShardScratch *)Gfx_GetPsxScratchpadPtr(0);
    }
    localFrame = shardPtr->frame;
    if (localFrame < 8) {
        g_BattleSummonAlexanderEffectDescriptor2.scatterMeshFlags = 0x80;
        g_BattleSummonAlexanderEffectDescriptor2.scatterFraction = 0;
        Gfx_SetPsxPrimQuadState(9, 4, (GfxPsxSpriteQuadState *)Battle3d_GetOffscreenRenderObject(g_BattleSummonAlexanderOffscreenSlot1));
        Gfx_SetPsxPrimQuadState(0xB, 4, (GfxPsxSpriteQuadState *)Battle3d_GetOffscreenRenderObject(g_BattleSummonAlexanderOffscreenSlot2));
    } else {
        localFrame -= 8;
        if (localFrame < 6) {
            g_BattleSummonAlexanderEffectDescriptor2.scatterMeshFlags = 0x88;
            g_BattleSummonAlexanderEffectDescriptor2.scatterFraction = (localFrame << 12) / 6;
            Gfx_SetPsxPrimQuadState(9, 1, (GfxPsxSpriteQuadState *)Battle3d_GetOffscreenRenderObject(g_BattleSummonAlexanderOffscreenSlot3));
            Gfx_SetPsxPrimQuadState(0xB, 1, (GfxPsxSpriteQuadState *)Battle3d_GetOffscreenRenderObject(g_BattleSummonAlexanderOffscreenSlot4));
        } else {
            shardPtr->meshIndex = 0xFFFF;
            return;
        }
    }
    g_BattleSummonAlexanderScatterRotation->angleX = shardPtr->angleX << 4;
    g_BattleSummonAlexanderScatterRotation->angleY = shardPtr->angleY << 4;
    g_BattleSummonAlexanderScatterRotation->angleZ = shardPtr->angleZ << 4;
    RotMatrixXYZ(g_BattleSummonAlexanderScatterRotation, &g_BattleSummonAlexanderScatterRotation->matrix);
    g_BattleSummonAlexanderScatterRotation->matrix.t[0] = shardPtr->posX;
    g_BattleSummonAlexanderScatterRotation->matrix.t[1] = shardPtr->posY;
    g_BattleSummonAlexanderScatterRotation->matrix.t[2] = shardPtr->posZ;
    g_BattleSummonAlexanderScatterRotation->scaleZ = shardPtr->rotation;
    g_BattleSummonAlexanderScatterRotation->scaleY = g_BattleSummonAlexanderScatterRotation->scaleZ;
    g_BattleSummonAlexanderScatterRotation->scaleX = g_BattleSummonAlexanderScatterRotation->scaleY;
    ScaleMatrix(&g_BattleSummonAlexanderScatterRotation->matrix, &g_BattleSummonAlexanderScatterRotation->scaleX);
    MultiplyMatrix(&g_BattleSummonAlexanderLightMatrix, &g_BattleSummonAlexanderScatterRotation->matrix, &g_BattleSummonAlexanderScatterRotation->matrix);
    SetRotMatrix(&g_BattleSummonAlexanderScatterRotation->matrix);
    SetTransMatrix(&g_BattleSummonAlexanderScatterRotation->matrix);
    g_BattleSummonAlexanderEffectDescriptor2.scatterMeshPtr = g_BattleSummonAlexanderResourceSubTable2Ptrs[shardPtr->meshIndex];
    SetDrawColorRGB(0, 0, 0);
    RefreshGlobalTransformState();
    g_BattleOverlayDrawListHead = BattleFx_AlexanderDrawPsxMesh((BattleFxProceduralMesh *)&g_BattleSummonAlexanderEffectDescriptor2.scatterMeshPtr, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleOverlayDrawListHead);
    if (g_BattleIsPaused == 0) {
        (shardPtr->frame)++;
        shardPtr->posY += (short)(shardPtr->velocityY - 30);
        shardPtr->velocityY = shardPtr->velocityY * 0xD00 /* 0.8125 */ >> 12;
        *(char *)&shardPtr->angleX += 4;
        *(char *)&shardPtr->angleY += 8;
        *(char *)&shardPtr->angleZ += 0x15;
    }
}

// Lazily acquires data block zero, sets the semi-transparency bit of the render state's GPU code and installs the shared
// matrix, then refreshes transforms. Processes one hundred stride-0x18 triples through
// Gfx_TransformTriangleReturnDepthAlt and draws each primitive whose result flags lack mask 0x60000, writing fixed
// primitive words into the render state. Saves that state as the list head; when unpaused advances
// and retires at forty-one or above.
// FUNCTION: FF7 0x00507792
void __cdecl BattleFx_SummonAlexanderFlatTrianglesTask(void)
{
    BattleTaskSlot *taskPtr;
    int triIdx;
    BattleFxFlatTriBlock *renderState;

    taskPtr = BATTLE_CURRENT_TASK_SLOT;
    if ((g_BattleFxSummonAlexanderFlatTrianglesTaskInit & 1) == 0) {
        g_BattleFxSummonAlexanderFlatTrianglesTaskInit |= 1;
        g_BattleSummonAlexanderBlendTimer = Gfx_GetPsxScratchpadPtr(0);
    }
    renderState = (BattleFxFlatTriBlock *)Gfx_GetPsxPacketScratchPtr();
    renderState->code |= 2;
    SetRotMatrix(&g_BattleSummonAlexanderLightMatrix);
    SetTransMatrix(&g_BattleSummonAlexanderLightMatrix);
    RefreshGlobalTransformState();
    for (triIdx = 0; triIdx < 100; triIdx++) {
        Gfx_TransformTriangleReturnDepthAlt((void *)(triIdx * 0x18 + (char *)&(g_BattleSummonAlexanderSubState.vertexAX)), (SVECTOR *)(triIdx * 0x18 + (char *)&g_BattleSummonAlexanderSubState.vertexB), (SVECTOR *)(triIdx * 0x18 + (char *)&g_BattleSummonAlexanderSubState.vertexC), (void *)g_BattleSummonAlexanderBlendTimer, (void *)(g_BattleSummonAlexanderBlendTimer + 4));
        if ((*(int *)((char *)g_BattleSummonAlexanderBlendTimer + 4) & 0x60000) == 0) {
            renderState->lengthTag = 0x4000000;
            renderState->colorCmd = 0x20000000;
            Gfx_DrawPsxPrimitive(renderState);
        }
    }
    g_BattleOverlayDrawListHead = (int)renderState;
    if (g_BattleIsPaused == 0) {
        (taskPtr->frameCounter)++;
        if (taskPtr->frameCounter >= 41) {
            taskPtr->ownerSlot = BATTLE_TASK_FREE;
        }
    }
}

// Per-frame task that eases actor record 3 for the Alexander summon. It does nothing while the game
// is paused. Before frame 0x1E it eases scale and tintPhase. From frame 0x1E to 0x27 it moves posZ
// by an eased step, adding it on odd frames and subtracting it on even ones; outside that range
// posZ is the billboard Z value. Below frame 0x28 posY follows a sine curve; for five frames after
// that it rises by 0xC8 each frame. Then it sets ownerSlot to 0xFFFF and returns without advancing
// the frame.
// FUNCTION: FF7 0x005078d8
void __cdecl BattleFx_SummonAlexanderEaseOffsetsTask(void)
{
    int localFrame;
    BattleTaskSlot *pTaskSlot;
    int iter, easedValue;

    pTaskSlot = BATTLE_CURRENT_TASK_SLOT;
    if (g_BattleIsPaused != 0) {
        return;
    }
    if (pTaskSlot->frameCounter >= 30 && pTaskSlot->frameCounter < 40) {
        localFrame = pTaskSlot->frameCounter - 30;
        easedValue = (localFrame << 12) / 10;
        if ((pTaskSlot->frameCounter & 1) != 0) {
            g_BattleActorRecords[3].posZ = g_BattleSummonAlexanderBillboardMatrix.transZ + (easedValue * 0x3E8 >> 12);
        } else {
            g_BattleActorRecords[3].posZ = g_BattleSummonAlexanderBillboardMatrix.transZ - (easedValue * 0x3E8 >> 12);
        }
    } else {
        g_BattleActorRecords[3].posZ = *(short *)&g_BattleSummonAlexanderBillboardMatrix.transZ;
    }
    if (pTaskSlot->frameCounter < 30) {
        easedValue = (pTaskSlot->frameCounter + 1 << 12) / 30;
        easedValue = 0x1000 - easedValue;
        for (iter = 0; iter < 2; iter++) {
            easedValue = SinFixed(easedValue / 4);
        }
        easedValue = 0x1000 - easedValue;
        g_BattleActorRecords[3].scale = (easedValue << 11 >> 12) + 0x800;
        g_BattleActorRecords[3].tintPhase = 0x1000 - easedValue;
    }
    localFrame = pTaskSlot->frameCounter;
    if (localFrame < 40) {
        easedValue = (localFrame + 1 << 12) / 40;
        easedValue = 0x1000 - easedValue;
        for (iter = 0; iter < 2; iter++) {
            easedValue = SinFixed(easedValue / 4);
        }
        easedValue = 0x1000 - easedValue;
        g_BattleActorRecords[3].posY = (easedValue * -21000 >> 12) + 20000;
    } else {
        localFrame -= 40;
        if (localFrame < 5) {
            g_BattleActorRecords[3].posY += 200;
        } else {
            pTaskSlot->ownerSlot = BATTLE_TASK_FREE;
            return;
        }
    }
    (pTaskSlot->frameCounter)++;
}

// clang-format off
// GLOBAL: FF7 0x00b4b368
unsigned char g_BattleFxSummonAlexanderSpawnShardsTaskInit = 0;
// GLOBAL: FF7 0x00b4b36c
unsigned char g_BattleFxSummonAlexanderMorphingMeshTaskInit = 0;
// GLOBAL: FF7 0x00b4b370
void (__cdecl *g_BattleSummonAlexanderVertexBuffer[200])(int) = {0};
// GLOBAL: FF7 0x00b4b690
unsigned char g_BattleFxSummonAlexanderSpawnRadialSparkSpritesTaskInit = 0;
// GLOBAL: FF7 0x00b4b694
int g_BattleSummonAlexanderShakeAmplitude = 0;
// GLOBAL: FF7 0x00b4b698
unsigned char g_BattleSummonAlexanderInterpolatedPose[7094] = {0};
// The table a camera-script operand -k reads as element k of the shorts based at
// g_BattleSummonAlexanderTable.operandTable. The code indexes that table past its declared size, into the
// storage that follows it.
// GLOBAL: FF7 0x00b4d250
struct BattleSummonAlexanderTable g_BattleSummonAlexanderTable = {0};
unsigned char g_bssPad_00b4d258[20] = {0};
// GLOBAL: FF7 0x00b4d26c
unsigned char g_BattleFxSummonAlexanderSpawnSwirlingSpritesTaskInit = 0;
unsigned char g_bssPad_00b4d270[192] = {0};
// GLOBAL: FF7 0x00b4d330
char g_BattleSummonAlexanderDescentInitFlag = 0;
unsigned char g_bssPad_00b4d334[4] = {0};
unsigned char g_bssPad_00b4d338[2040] = {0};
// GLOBAL: FF7 0x00b4db30
struct BattleFxAlexanderMatrixEntry *g_BattleSummonAlexanderComposedMatrix = 0;
// GLOBAL: FF7 0x00b4db34
int g_BattleSummonAlexanderDrawHandle = 0;
// GLOBAL: FF7 0x00b4db38
int g_BattleSummonAlexanderBlendTimer = 0;
// GLOBAL: FF7 0x00b4db3c
unsigned char g_BattleFxSummonAlexanderShardMeshTaskInit = 0;
// GLOBAL: FF7 0x00b4db40
BattleFxAlexanderShardScratch *g_BattleSummonAlexanderScatterRotation = 0;
// GLOBAL: FF7 0x00b4db44
int g_BattleSummonAlexanderActorIdx = 0;
// GLOBAL: FF7 0x00b4db48
BattleFxCameraOrbitState g_BattleSummonAlexanderTargetActor = {0};
// GLOBAL: FF7 0x00b4db70
unsigned char g_BattleFxSummonAlexanderGrowingModelTaskInit = 0;
// GLOBAL: FF7 0x00b4db74
unsigned char g_BattleFxSummonAlexanderGradientTriangleTaskInit = 0;
// GLOBAL: FF7 0x00b4db78
int g_BattleSummonAlexanderTimer = 0;
// GLOBAL: FF7 0x00b4db7c
unsigned char g_BattleFxSummonAlexanderGradientStripQuadsTaskInit = 0;
// GLOBAL: FF7 0x00b4db80
short g_BattleSummonAlexanderRotation[3] = {0};
// GLOBAL: FF7 0x00b4db88
struct BattleFxAlexanderGradient *g_pBattleSummonAlexanderStripPacket = 0;
// GLOBAL: FF7 0x00b4db8c
int g_BattleSummonAlexanderTargetActorIdx = 0;
// GLOBAL: FF7 0x00b4db90
int g_BattleSummonAlexanderTargetParam1 = 0;
// GLOBAL: FF7 0x00b4db94
PsxMatrix *g_pBattleSummonAlexanderGrowingModelMatrix = 0;
// GLOBAL: FF7 0x00b4db98
short g_BattleSummonAlexanderPosDelta[3] = {0};
// GLOBAL: FF7 0x00b4dba0
BattleFxActorBoneMatrixBuf g_BattleSummonAlexanderBillboardMatrix = {0};
// GLOBAL: FF7 0x00b4dbc0
BattleFxCameraOrbitState *g_BattleSummonAlexanderCameraState = 0;
// GLOBAL: FF7 0x00b4dbc4
BattleFxTimelineState *g_BattleSummonAlexanderBeamScratch = 0;
// GLOBAL: FF7 0x00b4dbc8
BattleFxCameraBasisScratch *g_BattleSummonAlexanderCameraScratch = 0;
// GLOBAL: FF7 0x00b4dbcc
BattleFxAlexanderShardScratch *g_BattleSummonAlexanderShardRotation = 0;
// GLOBAL: FF7 0x00b4dbd0
PsxMatrix g_BattleSummonAlexanderLightMatrix = {0};
// GLOBAL: FF7 0x00b4dbf0
struct BattleFxShardQuad *g_BattleSummonAlexanderStripQuad = 0;
unsigned char g_bssPad_00b4dbf4[4] = {0};
// g_BattleSummonAlexanderSubState starts a field of 24-byte triangles of 8-byte points that the
// code walks as base + i * 0x18; it indexes past the declared size into the storage that follows.
// GLOBAL: FF7 0x00b4dbf8
struct BattleSummonAlexanderSubState g_BattleSummonAlexanderSubState = {0};
unsigned char g_bssPad_00b4dc10[2376] = {0};
// GLOBAL: FF7 0x00b4e558
unsigned char g_BattleFxSummonAlexanderTimelineTaskInit = 0;
// GLOBAL: FF7 0x00b4e55c
int g_BattleSummonAlexanderShakeOffset = 0;
// GLOBAL: FF7 0x00b4e560
struct BattleFxPsxGouraudTriPacket *g_pBattleSummonAlexanderGradientTriPacket = 0;
// GLOBAL: FF7 0x00b4e564
BattleFxShortOffsetVec *g_BattleSummonAlexanderOffset = 0;
// GLOBAL: FF7 0x00b4e568
int g_BattleSummonAlexanderTriangleState = 0;
unsigned char g_bssPad_00b4e56c[4] = {0};
// GLOBAL: FF7 0x00b4e570
struct BattleSummonAlexanderParticleBuffer g_BattleSummonAlexanderParticleBuffer = {0};
// GLOBAL: FF7 0x00b4f830
unsigned char g_BattleFxSummonAlexanderSpawnPrimitivePairsTaskInit = 0;
unsigned char g_bssPad_00b4f834[4] = {0};
// GLOBAL: FF7 0x00b4f838
BattleFxCameraOrbitState g_BattleSummonAlexanderActor = {0};
// GLOBAL: FF7 0x00b4f860
short g_BattleSummonAlexanderAngles[3] = {0};
// GLOBAL: FF7 0x00b4f868
struct BattleFxTimelineState *g_BattleSummonAlexanderTimelineState = 0;
// GLOBAL: FF7 0x00b4f86c
unsigned char g_BattleFxSummonAlexanderFlatTrianglesTaskInit = 0;
// GLOBAL: FF7 0x00b4f870
unsigned char g_BattleFxSummonAlexanderScalingMeshTaskInit = 0;
// GLOBAL: FF7 0x00b4f874
struct GfxTableCursor *g_BattleSummonAlexanderTableCursor = 0;
// GLOBAL: FF7 0x00b4f878
int g_BattleSummonAlexanderDword = 0;
// GLOBAL: FF7 0x00b4f87c
short g_BattleSummonAlexanderRotationZ = 0;
// GLOBAL: FF7 0x00b4f880
unsigned char g_BattleSummonAlexanderQuad[4] = {0};
unsigned char g_bssPad_00b4f884[4] = {0};
// GLOBAL: FF7 0x00b4f888
short g_BattleSummonAlexanderSpriteScaleY = 0;
unsigned char g_bssPad_00b4f88c[4] = {0};
// GLOBAL: FF7 0x00b4f890
struct BattleFxAlexanderSpritePoint g_BattleSummonAlexanderSpriteRecord = {0};
// GLOBAL: FF7 0x00b4f8a0
int g_BattleSummonAlexanderLoadedResTable2 = 0;
unsigned char g_bssPad_00b4f8a4[4] = {0};
// clang-format on
} /* extern "C" */
