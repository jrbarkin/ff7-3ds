// src/ff7/src/battle/battle_fx_shiva_summon.cpp
// Original: unknown (no retail __FILE__ path names this TU)
// Contents: Runs the Shiva summon sequence: loading, the camera script, an ice particle system with
//   force fields, sprite callbacks, shrinking and burst ice models, and triangle fragment
//   explosions with their draw helpers.

/* C++ TU (retail .cpp); extern "C" keeps C symbol linkage. */
#include "lib/enums/sound.h"
#include "lib/codegen.h"
#include "ff7/battle_tasks.h"
#include "ff7/types/battle.h"
#include "ff7/types/battle_summon.h"
#include "ff7/api/battle.h"
#include "lib/api/graphics.h"
#include "ff7/api/menu.h"
#include "lib/types/graphics.h"
#include "ff7/enums/battle.h"
#include <stdlib.h>
#include "ff7/camera_script.h"
#include <string.h>
#include "lib/api/sound.h"
extern "C" {

struct BattleOrthoMatrix;
struct BattleFxShivaTriangleModelBlock;
struct GfxPsxSpriteQuadState;
struct BattleFxModelDraw;
struct BattleFxShivaParticle;
struct BattleFxVector3;

#pragma intrinsic(abs)

// clang-format off
// GLOBAL: FF7 0x008b4410
unsigned char g_BattleSummonShivaSoundData[64] EXE_DATA;
// clang-format on
// GLOBAL: FF7 0x008b4450
unsigned int g_BattleSummonShivaSoundGroups[5] = {(unsigned int)&g_BattleSummonShivaSoundData, (unsigned int)((char *)&g_BattleSummonShivaSoundData + 16), (unsigned int)((char *)&g_BattleSummonShivaSoundData + 32), (unsigned int)((char *)&g_BattleSummonShivaSoundData + 48), 0x00000000};
// GLOBAL: FF7 0x008b4468
unsigned int g_BattleSummonShivaResourceDefs[69] EXE_DATA = {0, (unsigned int)"ICE_1.RSD", 0x00000000, 0x00000000, 0x00000000, 0, (unsigned int)"ICE_2.RSD", 0x00000000, 0x00000000, 0x00000000, 0, (unsigned int)"ICE_3.RSD", 0x00000000, 0x00000000, 0x00000000, 0, (unsigned int)"ISE_4.RSD", 0x00000000, 0x00000000, 0x00000000, 0, (unsigned int)"PARTIC_1.RSD", 0x00000000, 0x00000000, 0x00000000, 0, (unsigned int)"PARTIC_2.RSD", 0x00000000, 0x00000000, 0x00000000, 0, (unsigned int)"SPOT_1.RSD", 0x00000000, 0x00000000, 0x00000000, 0, (unsigned int)"STOME_1.RSD", 0x00000000, 0x00000000, 0x00000000, 0, (unsigned int)"STOME_2.RSD", 0x00000000, 0x00000000, 0x00000000, 0, (unsigned int)"SIVA02.TIM", (unsigned int)"KIRA_1.SPT", 0x00000000, 0x00000000, 0, (unsigned int)"SIVA03.TIM", (unsigned int)"SMOKE_1.SPT", 0x00000000, 0x00000000, 0, (unsigned int)"SIVA02.TIM", (unsigned int)"SNOW_1.SPT", 0x00000000, 0x00000000, 0, (unsigned int)"WATER1.TIM", 0x00000000, 0x00000000, 0x00000000, 0, (unsigned int)"WATER1.TIM", 0x00000000, 0x00000000};
// GLOBAL: FF7 0x008b4580
unsigned char g_BattleSummonShivaTransformMatrix1[16] EXE_DATA;
// clang-format off
// GLOBAL: FF7 0x008b4590
unsigned char g_BattleFxShivaSummonDataPool[15552] EXE_DATA;
// clang-format on

// GLOBAL: FF7 0x008b8250
// PORT(arm): retail 0x008B4590 is the start of the data pool; use the port symbol, not a retail absolute address.
int g_BattleSummonShivaModelOffset = (int)&g_BattleFxShivaSummonDataPool;
#define g_BattleSummonShivaModelOffsets (&g_BattleSummonShivaModelOffset)
int g_BattleSummonShivaModelOffsetHeadPtr[1] = {
    (int)((char *)&g_BattleFxShivaSummonDataPool + 0x2168)};
// clang-format off
// GLOBAL: FF7 0x008b8258
BattleSummonShivaTargetOffset g_BattleSummonShivaTargetOffset EXE_DATA = {
    {(int)((char *)&g_BattleFxShivaSummonDataPool + 0x2ce8), (int)((char *)&g_BattleFxShivaSummonDataPool + 0x34c8)}, {0, 0, 0, 0}
};
// GLOBAL: FF7 0x008b8268
unsigned char g_BattleSummonShivaCameraState[216] EXE_DATA;
// clang-format on

// clang-format off
// GLOBAL: FF7 0x008b8340
unsigned char g_BattleSummonShivaCameraTracksAlt[216] EXE_DATA;
// clang-format on

// clang-format off
// GLOBAL: FF7 0x008b8418
char g_BattleSummonShivaEasingType = 3;
// GLOBAL: FF7 0x008b8420
unsigned char g_rawData_008b8420[32] EXE_DATA;
// clang-format on

// clang-format off
// GLOBAL: FF7 0x008b8440
char g_BattleSummonShivaEasingParam = 2;
unsigned char g_rawData_008b8444[4] = {0x00, 0x00, 0x30, 0xf8};
// GLOBAL: FF7 0x008b8448
unsigned char g_rawData_008b8448[56] EXE_DATA;
// clang-format on

// clang-format off
// GLOBAL: FF7 0x008b8480
char g_BattleSummonShivaEasingMode = 3;
// GLOBAL: FF7 0x008b8488
struct BattleSummonShivaColorTable1 g_BattleSummonShivaColorTable1 EXE_DATA;
// GLOBAL: FF7 0x008b84b0
struct BattleSummonShivaColorTable2 g_BattleSummonShivaColorTable2 EXE_DATA;
// GLOBAL: FF7 0x008b84f0
struct BattleSummonShivaColorTable3 g_BattleSummonShivaColorTable3 EXE_DATA;
unsigned char g_rawData_008b84fc[4] = {0x80, 0x00, 0x00, 0x00};
// clang-format on

// clang-format off
// GLOBAL: FF7 0x008b8500
struct BattleSummonShivaForceFieldTable g_BattleSummonShivaForceFieldTable EXE_DATA;
// GLOBAL: FF7 0x008b8550
struct BattleSummonShivaParticleColor g_BattleSummonShivaParticleColor EXE_DATA;
// GLOBAL: FF7 0x008b8558
struct BattleSummonShivaRotXYZ g_BattleSummonShivaRotXYZ EXE_DATA;
unsigned char g_rawData_008b856c[4] = {0x0c, 0xfe, 0x00, 0x00};
// GLOBAL: FF7 0x00bbe208
struct BattleFxIce3MultiTexturedShard *g_BattleSummonShivaTargetCentroidX = 0;
// GLOBAL: FF7 0x00bbe20c
struct BattleSummonShivaForceField *g_pBattleSummonShivaActiveForceFields = 0;
// GLOBAL: FF7 0x00bbe210
struct BattleSummonShivaCentroidZ *g_BattleSummonShivaTargetCentroidZ = 0;
// Each *Init flag is set once its scratch pointer has been fetched from Gfx_GetPsxScratchpadPtr.
// GLOBAL: FF7 0x00bbe214
unsigned char g_BattleSummonShivaTargetCentroidZInit = 0;
// The Shiva sprite callbacks: 500 slots, run by BattleFx_SummonShivaRunSpriteCallbacksTask.
// GLOBAL: FF7 0x00bbe218
void (__cdecl *g_BattleSummonShivaParticleRecords[500])(int) = {0};
// GLOBAL: FF7 0x00bbe9e8
struct Int64Pair g_BattleSummonShivaParticleState = {0};
// GLOBAL: FF7 0x00bbe9f0
PsxMatrix g_BattleSummonShivaParticleIndex[616] = {0};
// GLOBAL: FF7 0x00bc3220
struct BattleSummonShivaSpriteCallbacks g_BattleSummonShivaSpriteCallbacks = {0};
unsigned char g_bssPad_00bc32a0[20] = {0};
// GLOBAL: FF7 0x00bc32b4
unsigned char g_BattleSummonShivaCameraScriptPtrInit = 0;
// GLOBAL: FF7 0x00bc32b8
unsigned char g_BattleSummonShivaTimelineStateInit = 0;
// GLOBAL: FF7 0x00bc32bc
struct BattleFxTimelineState *g_BattleSummonShivaCameraTargetActor = 0;
// GLOBAL: FF7 0x00bc32c0
struct BattleFxShivaParticleRecord2 *g_BattleSummonShivaCameraScriptPtr = 0;
// GLOBAL: FF7 0x00bc32c4
unsigned char g_BattleSummonShivaFragmentIndexInit = 0;
// GLOBAL: FF7 0x00bc32c8
PsxMatrix g_BattleSummonShivaCameraScriptDelay = {0};
// GLOBAL: FF7 0x00bc32e8
BattleFxShivaCameraScratch *g_BattleSummonShivaCameraShakeOffset = 0;
// GLOBAL: FF7 0x00bc32ec
struct BattleFxMatrixVector *g_BattleSummonShivaCameraShakeAmplitude = 0;
// Aliased as g_BattleSummonShivaCameraFocus below.
// GLOBAL: FF7 0x00bc32f0
CameraScriptTrack CameraFocus_0058e60d = {0};
#ifndef g_BattleSummonShivaCameraFocus
#define g_BattleSummonShivaCameraFocus CameraFocus_0058e60d
#endif
// GLOBAL: FF7 0x00bc331c
BattleFxShivaCameraScratch *g_BattleSummonShivaCameraMatrix = 0;
// GLOBAL: FF7 0x00bc3320
unsigned char g_BattleSummonShivaTargetCentroidXInit = 0;
unsigned char g_bssPad_00bc3324[4] = {0};
// GLOBAL: FF7 0x00bc3328
PsxMatrix g_BattleSummonShivaPieceMatrices[60] = {0};
// GLOBAL: FF7 0x00bc3a30
unsigned char g_BattleSummonShivaCameraTargetActorInit = 0;
// GLOBAL: FF7 0x00bc3a34
int g_BattleSummonShivaDrawListHandle = 0;
// GLOBAL: FF7 0x00bc3a38
unsigned char g_BattleSummonShivaCameraMatrixInit = 0;
// GLOBAL: FF7 0x00bc3a3c
unsigned char g_BattleSummonShivaCameraShakeAmplitudeInit = 0;
// GLOBAL: FF7 0x00bc3a40
int g_BattleSummonShivaLoadedRes = 0;
// GLOBAL: FF7 0x00bc3a44
int g_BattleSummonShivaBufferPtr = 0;
// GLOBAL: FF7 0x00bc3a48
CameraScriptTrack *g_pBattleSummonShivaCameraTrack = 0;
// GLOBAL: FF7 0x00bc3a4c
unsigned char g_BattleSummonShivaCameraShakeOffsetInit = 0;
// GLOBAL: FF7 0x00bc3a50
CameraScriptTrack *g_pBattleSummonShivaCameraOther = 0;
unsigned char g_bssPad_00bc3a54[4] = {0};
// GLOBAL: FF7 0x00bc3a58
BattleSummonShivaFragmentVertex g_BattleSummonShivaFragmentVertices[200] = {0};
// GLOBAL: FF7 0x00bc4d18
struct BattleSummonShivaFragmentColor g_BattleSummonShivaFragmentColor = {0};
// GLOBAL: FF7 0x00bc4d1c
short g_BattleSummonShivaFragmentAlpha = 0;
// GLOBAL: FF7 0x00bc4d20
unsigned char g_BattleSummonShivaRingRadiusInit = 0;
// GLOBAL: FF7 0x00bc4d24
struct BattleFxFragmentNormalScratch *g_pBattleSummonShivaNormalScratch = 0;
// The triangle fragments' motion records: 616 of 0x20 bytes.
// GLOBAL: FF7 0x00bc4d28
BattleFxShivaTriangleMotion g_BattleSummonShivaTriangleRecords[616] = {0};
// GLOBAL: FF7 0x00bc9a28
struct BattleSummonShivaTransformMatrix2 g_BattleSummonShivaTransformMatrix2 = {0};
// GLOBAL: FF7 0x00bc9a50
BattleFxShivaFragmentIndex *g_pBattleSummonShivaColorScratch = 0;
// GLOBAL: FF7 0x00bc9a54
unsigned char g_BattleSummonShivaTriangleScratchInit = 0;
// The 500 twelve-byte records the sprite callbacks draw; slot i of the callbacks gets record i.
// GLOBAL: FF7 0x00bc9a58
struct BattleFxSNovaApproachPoint g_BattleSummonShivaFragmentMatrices[500] = {0};
// Aliased as g_BattleSummonShivaCameraEye below.
// GLOBAL: FF7 0x00bcb1c8
CameraScriptTrack CameraEye_0058e60d = {0};
#ifndef g_BattleSummonShivaCameraEye
#define g_BattleSummonShivaCameraEye CameraEye_0058e60d
#endif
// GLOBAL: FF7 0x00bcb1f4
unsigned char g_BattleSummonShivaLoadedResInit = 0;
// The oriented sprites' 60 placed matrices, filled four per frame by BattleFx_SummonShivaSpawnOrientedSpritesTask.
// GLOBAL: FF7 0x00bcb1f8
BattleFxShivaPlacedMatrix g_BattleSummonShivaFieldRecords[60] = {0};
// GLOBAL: FF7 0x00bcb900
unsigned char g_BattleSummonShivaFragmentCounterInit = 0;
// GLOBAL: FF7 0x00bcb904
struct BattleFxShivaRingScratch *g_BattleSummonShivaRingRadius = 0;
// GLOBAL: FF7 0x00bcb908
struct GfxTableCursor *g_BattleSummonShivaRingAlpha = 0;
unsigned char g_bssPad_00bcb90c[4] = {0};
#undef g_BattleSummonShivaRingColor
// GLOBAL: FF7 0x00bcb910
struct BattleSummonShivaRingColor g_BattleSummonShivaRingColor = {0};
// GLOBAL: FF7 0x00bcb914
short g_BattleSummonShivaRingStep = 0;
// GLOBAL: FF7 0x00bcb918
int g_BattleSummonShivaRingState = 0;
// GLOBAL: FF7 0x00bcb91c
int g_BattleSummonShivaRingScale = 0;
// GLOBAL: FF7 0x00bcb920
int g_BattleSummonShivaRingGrowth = 0;
unsigned char g_bssPad_00bcb924[4] = {0};
// The billboard matrix is three objects: m[0][0], m[1][1], then m[2][2] with the translation.
// GLOBAL: FF7 0x00bcb928
unsigned char g_BattleSummonShivaBillboardMatrix[4] = {0};
unsigned char g_bssPad_00bcb92c[4] = {0};
// GLOBAL: FF7 0x00bcb930
short g_BattleSummonShivaBillboardScaleY = 0;
unsigned char g_bssPad_00bcb934[4] = {0};
// GLOBAL: FF7 0x00bcb938
BattleSummonShivaBillboardTail g_BattleSummonShivaBillboardTail = {0};
// clang-format on
#pragma intrinsic(memset)
#pragma intrinsic(memcpy)



/*
 * Loads resources and registers sound groups for Shiva summon.
 */
// FUNCTION: FF7 0x0058e370
void __cdecl BattleFx_SummonLoadResShiva(void)
{
    char pathBuf[200];
    GfxResourceRequest requestBuf;
    int typeId;
    GfxModelTableBank *sceneOwner;
    GfxResourceRequest *requestPtr;
    int def;

    if (g_pBattle3dScene != 0 && g_BattleSummonShivaRingAlpha == 0) {
        typeId = 0xE;
        def = (int)&g_BattleSummonShivaResourceDefs;
        sceneOwner = (GfxModelTableBank *)(g_pBattle3dScene->modelTableBank);
        requestPtr = &requestBuf;
        Gfx_InitResourceRequest(requestPtr);
        requestPtr->groupTag = 0;
        // STRING: FF7 0x008b8644
        requestPtr->resourcePath = BattleFx_BuildResourcePath("SUMMON/SIVA", pathBuf);
        Gfx_LoadModelTableIfAbsent(typeId, def, requestPtr, &g_BattleSummonShivaRingAlpha, sceneOwner);
        SfxRegisterSoundGroups((struct SoundGroup **)&g_BattleSummonShivaSoundGroups);
    }
}

/*
 * Entry point for Shiva summon effect.
 */
// FUNCTION: FF7 0x0058e411
int __cdecl BattleFx_SummonEnterShiva(int targetMask, int actorIdx)
{
    BattleFx_SummonLoadResShiva();
    g_BattleSummonShivaRingStep = 0;
    g_BattleSummonShivaRingColor.ringStep = g_BattleSummonShivaRingStep;
    g_BattleSummonShivaRingColor.ringColor = g_BattleSummonShivaRingColor.ringStep;
    ((short *)&g_BattleSummonShivaParticleState)[2] = 0;
    ((short *)&g_BattleSummonShivaParticleState)[1] = ((short *)&g_BattleSummonShivaParticleState)[2];
    ((short *)&g_BattleSummonShivaParticleState)[0] = ((short *)&g_BattleSummonShivaParticleState)[1];
    g_BattleSummonShivaBufferPtr = (int)&g_GfxPsxPacketScratch;
    g_BattleSummonShivaRingState = 0;
    g_BattleSummonShivaTransformMatrix2.matrix.t[2] = 0;
    g_BattleSummonShivaTransformMatrix2.matrix.t[1] = g_BattleSummonShivaTransformMatrix2.matrix.t[2];
    g_BattleSummonShivaTransformMatrix2.matrix.t[0] = g_BattleSummonShivaTransformMatrix2.matrix.t[1];
    g_BattleSummonShivaRingScale = 0;
    g_BattleSummonShivaRingGrowth = 0;
    g_BattleSummonShivaTargetOffset.vector.vx = 0;
    g_BattleSummonShivaTargetOffset.vector.vy = 0xF448;
    g_BattleSummonShivaTargetOffset.vector.vz = 0;
    BattleFx_SummonBeginShiva(targetMask, actorIdx);
    return 0;
}

/*
 * Initializes Shiva summon sequence and begins timeline.
 */
// FUNCTION: FF7 0x0058e4d8
void __cdecl BattleFx_SummonBeginShiva(int targetMask, int actorIdx)
{
    int unused[3]; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    SVECTOR centroidBuf;

    Battle_GetActorMaskCentroid(g_BattleSummonShivaDrawListHandle = targetMask, &centroidBuf.vx);
    if (centroidBuf.vz < g_BattleActorRecords[actorIdx].posZ) {
        g_BattleSummonShivaRingColor.ringStep = 2048;
        g_BattleSummonShivaTransformMatrix2.matrix.t[2] = centroidBuf.vz + 0x1388;
    } else {
        g_BattleSummonShivaTransformMatrix2.matrix.t[2] = centroidBuf.vz - 0x1388;
    }
    RotMatrix((SVECTOR *)&g_BattleSummonShivaRingColor, &g_BattleSummonShivaTransformMatrix2.matrix);
    BattleFx_SummonShivaClearParticleRecords();
    Battle_AllocateResourceSlot(BattleFx_SummonShivaMoveSummonActorTask);
    if ((rand() & 0x100) != 0) {
        BattleFx_ShivaSpawnCameraScript(&g_BattleSummonShivaCameraState, &g_BattleSummonShivaTransformMatrix2.matrix, actorIdx);
    } else {
        BattleFx_ShivaSpawnCameraScript(&g_BattleSummonShivaCameraTracksAlt, &g_BattleSummonShivaTransformMatrix2.matrix, actorIdx);
    }
    Battle_AllocateResourceSlot(BattleFx_SummonShivaTimelineTask);
    BattleFx_SummonShivaClearSpriteCallbacks();
    Battle_AllocateResourceSlot(BattleFx_SummonShivaRunSpriteCallbacksTask);
    g_BattleStageHideFlags |= 8;
}

/*
 * Spawns camera script execution task for Shiva.
 */
// FUNCTION: FF7 0x0058e5cd
void __cdecl BattleFx_ShivaSpawnCameraScript(void *scriptState, void *matrixPtr, int actorIndex)
{
    BattleFxShivaCameraTask *taskRecord;

    taskRecord = (BattleFxShivaCameraTask *)BATTLE_NEW_TASK_SLOT(BattleFx_ShivaRunCameraScript);
    taskRecord->scriptState = (int)scriptState;
    taskRecord->matrixPtr = (int)matrixPtr;
    taskRecord->actorIdx = actorIndex;
}

/*
 * Interpreter task executing Shiva camera script commands.
 */
// FUNCTION: FF7 0x0058e60d
void __cdecl BattleFx_ShivaRunCameraScript(void)
{
    CameraScriptTask *taskSlot;
    int *vec32;
    int easeVal;
    CameraScriptVector *scratchVector;
    int trackIndex;
    int bits;
    CameraScriptVector *baseScratchVec;
    int v; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    int x[66];
    short opcode;

    taskSlot = (CameraScriptTask *)BATTLE_CURRENT_TASK_SLOT;
    scratchVector = (CameraScriptVector *)Gfx_GetPsxScratchpadPtr(0);
    baseScratchVec = scratchVector + 1;
    vec32 = (int *)(baseScratchVec + 1);
    if (g_BattleIsPaused == 0) {
        if (taskSlot->initialized == 0) {
            g_BattleSummonShivaCameraEye.frames = 0;
            g_BattleSummonShivaCameraFocus.frames = 0;
            g_BattleSummonShivaCameraEye.actor = -1;
            g_BattleSummonShivaCameraFocus.actor = -1;
            taskSlot->initialized = 1;
        }
        while (g_BattleSummonShivaCameraEye.frames == 0 || g_BattleSummonShivaCameraFocus.frames == 0) {
            opcode = *taskSlot->cursor++;
            if (opcode & 0x40) {
                g_pBattleSummonShivaCameraTrack = &g_BattleSummonShivaCameraEye;
                g_pBattleSummonShivaCameraOther = &g_BattleSummonShivaCameraFocus;
            } else {
                g_pBattleSummonShivaCameraTrack = &g_BattleSummonShivaCameraFocus;
                g_pBattleSummonShivaCameraOther = &g_BattleSummonShivaCameraEye;
            }
            g_pBattleSummonShivaCameraTrack->mode = opcode & ~0xc0;
            switch (g_pBattleSummonShivaCameraTrack->mode) {
            case SUMMON_CAMERA_WAIT:
                g_pBattleSummonShivaCameraTrack->frames = BattleFx_ShivaReadCameraScriptOperand(&taskSlot->cursor);
                break;
            case SUMMON_CAMERA_SET_POSITION:
                g_pBattleSummonShivaCameraTrack->position.x = *taskSlot->cursor++;
                g_pBattleSummonShivaCameraTrack->position.y = *taskSlot->cursor++;
                g_pBattleSummonShivaCameraTrack->position.z = *taskSlot->cursor++;
                break;
            case SUMMON_CAMERA_MOVE_LINEAR:
                g_pBattleSummonShivaCameraTrack->frames = BattleFx_ShivaReadCameraScriptOperand(&taskSlot->cursor);
                g_pBattleSummonShivaCameraTrack->velocity.x = (*taskSlot->cursor++ - g_pBattleSummonShivaCameraTrack->position.x) / g_pBattleSummonShivaCameraTrack->frames;
                g_pBattleSummonShivaCameraTrack->velocity.y = (*taskSlot->cursor++ - g_pBattleSummonShivaCameraTrack->position.y) / g_pBattleSummonShivaCameraTrack->frames;
                g_pBattleSummonShivaCameraTrack->velocity.z = (*taskSlot->cursor++ - g_pBattleSummonShivaCameraTrack->position.z) / g_pBattleSummonShivaCameraTrack->frames;
                break;
            case SUMMON_CAMERA_MOVE_ORBIT:
                scratchVector->x = g_pBattleSummonShivaCameraOther->position.x - g_pBattleSummonShivaCameraTrack->position.x;
                scratchVector->y = g_pBattleSummonShivaCameraOther->position.y - g_pBattleSummonShivaCameraTrack->position.y;
                scratchVector->z = g_pBattleSummonShivaCameraOther->position.z - g_pBattleSummonShivaCameraTrack->position.z;
                g_pBattleSummonShivaCameraTrack->distance = SqrtToInt(scratchVector->x * scratchVector->x + scratchVector->y * scratchVector->y + scratchVector->z * scratchVector->z);
                g_pBattleSummonShivaCameraTrack->base = g_pBattleSummonShivaCameraTrack->position;
                g_pBattleSummonShivaCameraTrack->frames = BattleFx_ShivaReadCameraScriptOperand(&taskSlot->cursor);
                scratchVector->x = *taskSlot->cursor++;
                scratchVector->y = *taskSlot->cursor++;
                scratchVector->z = *taskSlot->cursor++;
                g_pBattleSummonShivaCameraTrack->velocity.x = (scratchVector->x - g_pBattleSummonShivaCameraTrack->position.x) / g_pBattleSummonShivaCameraTrack->frames;
                g_pBattleSummonShivaCameraTrack->velocity.y = (scratchVector->y - g_pBattleSummonShivaCameraTrack->position.y) / g_pBattleSummonShivaCameraTrack->frames;
                g_pBattleSummonShivaCameraTrack->velocity.z = (scratchVector->z - g_pBattleSummonShivaCameraTrack->position.z) / g_pBattleSummonShivaCameraTrack->frames;
                switch (g_pBattleSummonShivaCameraOther->mode) {
                case SUMMON_CAMERA_MOVE_LINEAR:
                    baseScratchVec->x = g_pBattleSummonShivaCameraOther->position.x + g_pBattleSummonShivaCameraOther->velocity.x * g_pBattleSummonShivaCameraOther->frames;
                    baseScratchVec->y = g_pBattleSummonShivaCameraOther->position.y + g_pBattleSummonShivaCameraOther->velocity.y * g_pBattleSummonShivaCameraOther->frames;
                    baseScratchVec->z = g_pBattleSummonShivaCameraOther->position.z + g_pBattleSummonShivaCameraOther->velocity.z * g_pBattleSummonShivaCameraOther->frames;
                    break;
                default:
                    baseScratchVec->x = g_pBattleSummonShivaCameraOther->position.x;
                    baseScratchVec->y = g_pBattleSummonShivaCameraOther->position.y;
                    baseScratchVec->z = g_pBattleSummonShivaCameraOther->position.z;
                    break;
                }
                scratchVector->x -= baseScratchVec->x;
                scratchVector->y -= baseScratchVec->y;
                scratchVector->z -= baseScratchVec->z;
                g_pBattleSummonShivaCameraTrack->delta = (SqrtToInt(scratchVector->x * scratchVector->x + scratchVector->y * scratchVector->y + scratchVector->z * scratchVector->z) - g_pBattleSummonShivaCameraTrack->distance) / g_pBattleSummonShivaCameraTrack->frames;
                break;
            case SUMMON_CAMERA_MOVE_ACCEL:
                g_pBattleSummonShivaCameraTrack->frames = BattleFx_ShivaReadCameraScriptOperand(&taskSlot->cursor);
                scratchVector->x = *taskSlot->cursor++ - g_pBattleSummonShivaCameraTrack->position.x;
                scratchVector->y = *taskSlot->cursor++ - g_pBattleSummonShivaCameraTrack->position.y;
                scratchVector->z = *taskSlot->cursor++ - g_pBattleSummonShivaCameraTrack->position.z;
                g_pBattleSummonShivaCameraTrack->base.x = ((scratchVector->x - g_pBattleSummonShivaCameraTrack->velocity.x * g_pBattleSummonShivaCameraTrack->frames) * 2) / (g_pBattleSummonShivaCameraTrack->frames * g_pBattleSummonShivaCameraTrack->frames);
                g_pBattleSummonShivaCameraTrack->base.y = ((scratchVector->y - g_pBattleSummonShivaCameraTrack->velocity.y * g_pBattleSummonShivaCameraTrack->frames) * 2) / (g_pBattleSummonShivaCameraTrack->frames * g_pBattleSummonShivaCameraTrack->frames);
                g_pBattleSummonShivaCameraTrack->base.z = ((scratchVector->z - g_pBattleSummonShivaCameraTrack->velocity.z * g_pBattleSummonShivaCameraTrack->frames) * 2) / (g_pBattleSummonShivaCameraTrack->frames * g_pBattleSummonShivaCameraTrack->frames);
                break;
            case SUMMON_CAMERA_MOVE_EASED:
                g_pBattleSummonShivaCameraTrack->frames = BattleFx_ShivaReadCameraScriptOperand(&taskSlot->cursor);
                g_pBattleSummonShivaCameraTrack->easing = *taskSlot->cursor++;
                g_pBattleSummonShivaCameraTrack->distance = 0;
                g_pBattleSummonShivaCameraTrack->delta = 0x1000 / g_pBattleSummonShivaCameraTrack->frames;
                g_pBattleSummonShivaCameraTrack->base.x = g_pBattleSummonShivaCameraTrack->position.x;
                g_pBattleSummonShivaCameraTrack->base.y = g_pBattleSummonShivaCameraTrack->position.y;
                g_pBattleSummonShivaCameraTrack->base.z = g_pBattleSummonShivaCameraTrack->position.z;
                g_pBattleSummonShivaCameraTrack->velocity.x = *taskSlot->cursor++ - g_pBattleSummonShivaCameraTrack->position.x;
                g_pBattleSummonShivaCameraTrack->velocity.y = *taskSlot->cursor++ - g_pBattleSummonShivaCameraTrack->position.y;
                g_pBattleSummonShivaCameraTrack->velocity.z = *taskSlot->cursor++ - g_pBattleSummonShivaCameraTrack->position.z;
                break;
            case SUMMON_CAMERA_ATTACH_BONE:
                if ((g_pBattleSummonShivaCameraTrack->actor = *taskSlot->cursor++) == 0)
                    g_pBattleSummonShivaCameraTrack->actor = taskSlot->actor;
                g_pBattleSummonShivaCameraTrack->bone = *taskSlot->cursor++;
                break;
            case SUMMON_CAMERA_DETACH:
                g_pBattleSummonShivaCameraTrack->actor = -1;
                break;
            case SUMMON_CAMERA_WAIT_NO_WRITEBACK:
                g_pBattleSummonShivaCameraTrack->frames = BattleFx_ShivaReadCameraScriptOperand(&taskSlot->cursor);
                break;
            case SUMMON_CAMERA_SET_SCRIPT_VALUE:
                g_BattleCameraScriptValue = *taskSlot->cursor++;
                break;
            default:
                taskSlot->active = -1;
                return;
            }
        }
        g_pBattleSummonShivaCameraTrack = &g_BattleSummonShivaCameraEye;
        g_pBattleSummonShivaCameraOther = &g_BattleSummonShivaCameraFocus;
        for (trackIndex = 0; trackIndex < 2; trackIndex++) {
            switch (g_pBattleSummonShivaCameraTrack->mode) {
            case SUMMON_CAMERA_WAIT:
                break;
            case SUMMON_CAMERA_MOVE_ACCEL:
                g_pBattleSummonShivaCameraTrack->velocity.x += g_pBattleSummonShivaCameraTrack->base.x;
                g_pBattleSummonShivaCameraTrack->velocity.y += g_pBattleSummonShivaCameraTrack->base.y;
                g_pBattleSummonShivaCameraTrack->velocity.z += g_pBattleSummonShivaCameraTrack->base.z;
            case SUMMON_CAMERA_MOVE_LINEAR:
                g_pBattleSummonShivaCameraTrack->position.x += g_pBattleSummonShivaCameraTrack->velocity.x;
                g_pBattleSummonShivaCameraTrack->position.y += g_pBattleSummonShivaCameraTrack->velocity.y;
                g_pBattleSummonShivaCameraTrack->position.z += g_pBattleSummonShivaCameraTrack->velocity.z;
                break;
            case SUMMON_CAMERA_MOVE_ORBIT:
                g_pBattleSummonShivaCameraTrack->base.x += g_pBattleSummonShivaCameraTrack->velocity.x;
                g_pBattleSummonShivaCameraTrack->base.y += g_pBattleSummonShivaCameraTrack->velocity.y;
                g_pBattleSummonShivaCameraTrack->base.z += g_pBattleSummonShivaCameraTrack->velocity.z;
                g_pBattleSummonShivaCameraTrack->distance += g_pBattleSummonShivaCameraTrack->delta;
                vec32[0] = g_pBattleSummonShivaCameraOther->position.x - g_pBattleSummonShivaCameraTrack->base.x;
                vec32[1] = g_pBattleSummonShivaCameraOther->position.y - g_pBattleSummonShivaCameraTrack->base.y;
                vec32[2] = g_pBattleSummonShivaCameraOther->position.z - g_pBattleSummonShivaCameraTrack->base.z;
                VectorNormalToSVector(vec32, (short *)scratchVector);
                g_pBattleSummonShivaCameraTrack->position.x = g_pBattleSummonShivaCameraOther->position.x - ((scratchVector->x * g_pBattleSummonShivaCameraTrack->distance) >> 12);
                g_pBattleSummonShivaCameraTrack->position.y = g_pBattleSummonShivaCameraOther->position.y - ((scratchVector->y * g_pBattleSummonShivaCameraTrack->distance) >> 12);
                g_pBattleSummonShivaCameraTrack->position.z = g_pBattleSummonShivaCameraOther->position.z - ((scratchVector->z * g_pBattleSummonShivaCameraTrack->distance) >> 12);
                break;
            case SUMMON_CAMERA_MOVE_EASED:
                g_pBattleSummonShivaCameraTrack->distance += g_pBattleSummonShivaCameraTrack->delta;
                easeVal = g_pBattleSummonShivaCameraTrack->distance;
                easeVal = BattleFx_ShivaApplyCameraEasing(easeVal, g_pBattleSummonShivaCameraTrack->easing);
                g_pBattleSummonShivaCameraTrack->position.x = g_pBattleSummonShivaCameraTrack->base.x + ((g_pBattleSummonShivaCameraTrack->velocity.x * easeVal) >> 12);
                g_pBattleSummonShivaCameraTrack->position.y = g_pBattleSummonShivaCameraTrack->base.y + ((g_pBattleSummonShivaCameraTrack->velocity.y * easeVal) >> 12);
                g_pBattleSummonShivaCameraTrack->position.z = g_pBattleSummonShivaCameraTrack->base.z + ((g_pBattleSummonShivaCameraTrack->velocity.z * easeVal) >> 12);
                break;
            }
            g_pBattleSummonShivaCameraTrack->frames--;
            g_pBattleSummonShivaCameraTrack = &g_BattleSummonShivaCameraFocus;
            g_pBattleSummonShivaCameraOther = &g_BattleSummonShivaCameraEye;
        }
    }
    if (g_BattleIsPaused == 0) {
        if (taskSlot->matrix) {
            if (g_BattleSummonShivaCameraEye.mode != SUMMON_CAMERA_WAIT_NO_WRITEBACK) {
                SetRotMatrix((void *)taskSlot->matrix);
                SetTransMatrix((void *)taskSlot->matrix);
                if (g_BattleSummonShivaCameraEye.actor == -1) {
                    RotTransPoint(&g_BattleSummonShivaCameraEye.position, vec32, &bits);
                    g_BattleCameraPosition.cameraPosX = vec32[0];
                    g_BattleCameraPosition.cameraPosY = vec32[1];
                    g_BattleCameraPosZ = vec32[2];
                } else {
                    RotateSVectorByInstalledMatrix(&g_BattleSummonShivaCameraEye.position, vec32);
                    if (g_BattleSummonShivaCameraEye.bone != -1) {
                        Battle_GetBoneWorldPos(g_BattleSummonShivaCameraEye.actor, g_BattleSummonShivaCameraEye.bone, (short *)scratchVector);
                    } else {
                        scratchVector->x = g_BattleActorRecords[g_BattleSummonShivaCameraEye.actor].posX;
                        scratchVector->y = g_BattleActorRecords[g_BattleSummonShivaCameraEye.actor].posY;
                        scratchVector->z = g_BattleActorRecords[g_BattleSummonShivaCameraEye.actor].posZ;
                    }
                    g_BattleCameraPosition.cameraPosX = vec32[0] + scratchVector->x;
                    g_BattleCameraPosition.cameraPosY = vec32[1] + scratchVector->y;
                    g_BattleCameraPosZ = vec32[2] + scratchVector->z;
                    SetRotMatrix((void *)taskSlot->matrix);
                    SetTransMatrix((void *)taskSlot->matrix);
                }
            }
            if (g_BattleSummonShivaCameraFocus.mode != SUMMON_CAMERA_WAIT_NO_WRITEBACK) {
                if (g_BattleSummonShivaCameraFocus.actor == -1) {
                    RotTransPoint(&g_BattleSummonShivaCameraFocus.position, vec32, &bits);
                    g_BattleCameraFocalPoint.focalPointX = vec32[0];
                    g_BattleCameraFocalPoint.focalPointY = vec32[1];
                    g_BattleCameraFocusZ = vec32[2];
                } else {
                    RotateSVectorByInstalledMatrix(&g_BattleSummonShivaCameraFocus.position, vec32);
                    if (g_BattleSummonShivaCameraFocus.bone != -1) {
                        Battle_GetBoneWorldPos(g_BattleSummonShivaCameraFocus.actor, g_BattleSummonShivaCameraFocus.bone, (short *)scratchVector);
                    } else {
                        scratchVector->x = g_BattleActorRecords[g_BattleSummonShivaCameraFocus.actor].posX;
                        scratchVector->y = g_BattleActorRecords[g_BattleSummonShivaCameraFocus.actor].posY;
                        scratchVector->z = g_BattleActorRecords[g_BattleSummonShivaCameraFocus.actor].posZ;
                    }
                    g_BattleCameraFocalPoint.focalPointX = vec32[0] + scratchVector->x;
                    g_BattleCameraFocalPoint.focalPointY = vec32[1] + scratchVector->y;
                    g_BattleCameraFocusZ = vec32[2] + scratchVector->z;
                }
            }
        } else {
            if (g_BattleSummonShivaCameraEye.mode != SUMMON_CAMERA_WAIT_NO_WRITEBACK) {
                *(int *)&g_BattleCameraPosition = *(int *)&g_BattleSummonShivaCameraEye.position;
                *(int *)&g_BattleCameraPosZ = *(int *)&g_BattleSummonShivaCameraEye.position.z;
            }
            if (g_BattleSummonShivaCameraFocus.mode != SUMMON_CAMERA_WAIT_NO_WRITEBACK) {
                *(int *)&g_BattleCameraFocalPoint = *(int *)&g_BattleSummonShivaCameraFocus.position;
                *(int *)&g_BattleCameraFocusZ = *(int *)&g_BattleSummonShivaCameraFocus.position.z;
            }
        }
    }
}

/*
 * Reads operand from Shiva camera script stream.
 */
// FUNCTION: FF7 0x0058f563
short __cdecl BattleFx_ShivaReadCameraScriptOperand(short **cursor)
{
    int operand;

    operand = **cursor;
    *cursor += 1;
    if (operand < 0) {
        operand = (&g_BattleSummonShivaSpriteCallbacks.cameraValueTable)[-operand];
    }
    return (short)operand;
}

/*
 * Applies easing interpolation to camera script coordinates.
 */
// FUNCTION: FF7 0x0058f59d
int __cdecl BattleFx_ShivaApplyCameraEasing(int value, int easeParam)
{
    int iterIndex;
    int src;
    int count;

    src = value;
    if (easeParam > 0) {
        count = easeParam >> 8;
        for (iterIndex = 0; iterIndex < count; iterIndex++) {
            value = SinFixed(value / 4);
        }
    } else {
        easeParam = -easeParam;
        count = easeParam >> 8;
        value = 0x1000 - value;
        for (iterIndex = 0; iterIndex < count; iterIndex++) {
            value = SinFixed(value / 4);
        }
        value = 0x1000 - value;
    }
    count = (easeParam & 0xFF) + 1;
    value = value * count + src * (0x100 - count) >> 8;
    return value;
}

/*
 * Clears and resets all Shiva particle records.
 */
// FUNCTION: FF7 0x0058f67c
void __cdecl BattleFx_SummonShivaClearParticleRecords(void)
{
    int i;

    for (i = 0; i < 200; i++) {
        g_BattleSummonShivaFragmentVertices[i].timer = 0;
    }
}

/*
 * Clears and resets all Shiva sprite callback records.
 */
// FUNCTION: FF7 0x0058f6b0
void __cdecl BattleFx_SummonShivaClearSpriteCallbacks(void)
{
    int i;

    for (i = 0; i < 500; i++) {
        g_BattleSummonShivaParticleRecords[i] = 0;
    }
}

/*
 * Dispatches active sprite callbacks for Shiva.
 */
// FUNCTION: FF7 0x0058f6e3
void __cdecl BattleFx_SummonShivaRunSpriteCallbacksTask(void)
{
    struct {
        int fragmentIndex;
        BattleTaskSlot *slot;
        int active;
    } frame; /* Stack frame layout: see FRAME UNION in lib/codegen.h. */

    frame.slot = BATTLE_CURRENT_TASK_SLOT;
    frame.active = 0;
    for (frame.fragmentIndex = 0; frame.fragmentIndex < 500; frame.fragmentIndex++) {
        if (g_BattleSummonShivaParticleRecords[frame.fragmentIndex] != 0) {
            g_BattleSummonShivaParticleRecords[frame.fragmentIndex]((int)&g_BattleSummonShivaFragmentMatrices[frame.fragmentIndex]);
            if (g_BattleSummonShivaFragmentMatrices[frame.fragmentIndex].state == -1) {
                g_BattleSummonShivaParticleRecords[frame.fragmentIndex] = 0;
            } else {
                frame.active++;
            }
        }
    }
    if (frame.active == 0 && g_BattleSecondaryTaskActiveCount <= 1) {
        frame.slot->ownerSlot = BATTLE_TASK_FREE;
    }
}

/*
 * Main timeline task controlling Shiva animation and particle fields.
 */
// FUNCTION: FF7 0x0058f78e
void __cdecl BattleFx_SummonShivaTimelineTask(void)
{
    int padWord[3]; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    BattleTaskSlot *pTaskSlot;
    int spareBlock[7]; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    int frameField[2]; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    int phaseFrame;
    int i;
    BattleFxPositionedSpriteSlot *pSubtask;
    BattleActorFadeDescentRecord *actor;

    pTaskSlot = BATTLE_CURRENT_TASK_SLOT;
    actor = (BattleActorFadeDescentRecord *)&g_BattleActorRecords[3].modelId;
    if ((g_BattleSummonShivaFragmentIndexInit & 1) == 0) {
        g_BattleSummonShivaFragmentIndexInit |= 1;
        g_pBattleSummonShivaColorScratch = (BattleFxShivaFragmentIndex *)Gfx_GetPsxScratchpadPtr(0);
    }
    MultiplyMatrix(&g_BattleCameraTransform, &g_BattleSummonShivaTransformMatrix2.matrix, &g_BattleSummonShivaCameraScriptDelay);
    Battle3d_GetActorAttachMatrix(3, 47, (PsxMatrix *)((int)actor + 0xB00));
    Battle_ComposeMatrixRelativeToCamera((short *)&g_BattleSummonShivaCameraScriptDelay, (void *)((int)actor + 0xB00), (PsxMatrix *)&g_pBattleSummonShivaColorScratch->matrix);
    TransformVectorToInt16((void *)&g_pBattleSummonShivaColorScratch->matrix, &g_BattleSummonShivaRotXYZ.byte, (void *)g_pBattleSummonShivaColorScratch);
    (g_BattleSummonShivaFragmentColor.fragmentColor) = g_pBattleSummonShivaColorScratch->colorOffset + g_pBattleSummonShivaColorScratch->matrix.transX;
    g_BattleSummonShivaFragmentColor.colorOffset = g_pBattleSummonShivaColorScratch->colorValueOffset + g_pBattleSummonShivaColorScratch->matrix.transY;
    g_BattleSummonShivaFragmentAlpha = g_pBattleSummonShivaColorScratch->alphaOffset + g_pBattleSummonShivaColorScratch->matrix.transZ;
    if (g_BattleIsPaused != 0) {
        return;
    }
    phaseFrame = pTaskSlot->frameCounter;
    if (phaseFrame < 5) {
        Battle_StartFixedPointRamp(0x800, 5);
        g_BattleFxTimelineState.channel2 = 0;
        g_BattleFxTimelineState.channel1 = g_BattleFxTimelineState.channel2;
        g_BattleFxTimelineState.red = g_BattleFxTimelineState.channel1;
    } else {
        phaseFrame -= 5;
        if (phaseFrame < 30) {
            if (phaseFrame == 0) {
                BattleFx_SummonShivaSetForceFieldTable((BattleFxShivaForceFieldEntry *)&g_BattleSummonShivaEasingType);
                Battle_AllocateResourceSlot(BattleFx_SummonShivaSpawnParticleRecordsTask);
                pSubtask = (BattleFxPositionedSpriteSlot *)BATTLE_NEW_TASK_SLOT(BattleFx_SummonShivaBlackModelFadeTask);
                pSubtask->posX = 0;
                pSubtask->posY = 0;
                pSubtask->posZ = 0;
            }
            if (phaseFrame == 0) {
                Battle_DispatchSfxOpcodeDirect(SOUND_SFX_PLAY_3, 0x40, 0);
            }
        } else {
            phaseFrame -= 30;
            if (phaseFrame < 30) { /* empty first arm: lib/codegen.h */
            } else {
                phaseFrame -= 30;
                if (phaseFrame < 20) { /* empty first arm: lib/codegen.h */
                } else {
                    phaseFrame -= 20;
                    if (phaseFrame < 25) {
                        if (phaseFrame == 0) {
                            Battle_DispatchSfxOpcodeDirect(SOUND_SFX_PLAY_2, 0x40, 1);
                        }
                    } else {
                        phaseFrame -= 25;
                        if (phaseFrame < 10) {
                            if (phaseFrame == 0) {
                                BattleFx_SummonShivaSetForceFieldTable((BattleFxShivaForceFieldEntry *)&g_BattleSummonShivaEasingParam);
                                Battle_AllocateResourceSlot(BattleFx_SummonShivaUpdateAttachPointTableTask);
                            }
                        } else {
                            phaseFrame -= 10;
                            if (phaseFrame < 0) { /* empty first arm: lib/codegen.h */
                            } else {
                                phaseFrame = phaseFrame;
                                if (phaseFrame < 50) {
                                    if (phaseFrame == 0) {
                                        pSubtask = (BattleFxPositionedSpriteSlot *)BATTLE_NEW_TASK_SLOT(BattleFx_SummonShivaSpawnShrinkingModelsTask);
                                    }
                                } else {
                                    phaseFrame -= 50;
                                    if (phaseFrame < 30) {
                                        if (phaseFrame == 0) {
                                            BattleFx_SummonShivaSetForceFieldTable((BattleFxShivaForceFieldEntry *)&g_BattleSummonShivaEasingMode);
                                            pSubtask = (BattleFxPositionedSpriteSlot *)BATTLE_NEW_TASK_SLOT(BattleFx_SummonShivaSpawnModelBurstTask);
                                        }
                                        if (phaseFrame == 0) {
                                            Battle_DispatchSfxOpcodeDirect(SOUND_SFX_PLAY_3, 0x40, 2);
                                            Sfx_ReleaseCachedBuffer(0x264, 0);
                                            Sfx_ReleaseCachedBuffer(0x265, 0);
                                            Sfx_ReleaseCachedBuffer(0x266, 0);
                                        }
                                    } else {
                                        phaseFrame -= 30;
                                        if (phaseFrame < 35) {
                                            if (phaseFrame == 0) {
                                                pSubtask = (BattleFxPositionedSpriteSlot *)BATTLE_NEW_TASK_SLOT(BattleFx_SummonShivaSpawnTriangleFragmentsTask);
                                                pSubtask = (BattleFxPositionedSpriteSlot *)BATTLE_NEW_TASK_SLOT(BattleFx_SummonShivaSpawnOrientedSpritesTask);
                                            }
                                            if (phaseFrame == 0) {
                                                Battle_DispatchSfxOpcodeDirect(SOUND_SFX_PLAY_3, 0x40, 3);
                                                Sfx_ReleaseCachedBuffer(0x267, 1);
                                                Sfx_ReleaseCachedBuffer(0x268, 1);
                                            }
                                        } else {
                                            phaseFrame -= 35;
                                            if (phaseFrame < 20) {
                                                if (phaseFrame == 0) {
                                                    for (i = 0; i < 10; i++) {
                                                        if ((g_BattleSummonShivaDrawListHandle & 1 << i) != 0) {
                                                            Battle_PostActorHitOrHurtMessage(i);
                                                        }
                                                    }
                                                }
                                            } else {
                                                Battle_StartFixedPointRamp(0, 4);
                                                g_BattleStageHideFlags = 0;
                                                pTaskSlot->ownerSlot = BATTLE_TASK_FREE;
                                                Sfx_ReleaseCachedBuffer(0x269, 2);
                                                Sfx_ReleaseCachedBuffer(0x26A, 2);
                                                Sfx_ReleaseCachedBuffer(0x26B, 2);
                                                Sfx_ReleaseCachedBuffer(0x26C, 3);
                                                Sfx_ReleaseCachedBuffer(0x26D, 3);
                                                Sfx_ReleaseCachedBuffer(0x26E, 3);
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
    (pTaskSlot->frameCounter)++;
}

/*
 * Configures force field acceleration parameters for Shiva particles.
 */
// FUNCTION: FF7 0x0058fc0e
void __cdecl BattleFx_SummonShivaSetForceFieldTable(BattleFxShivaForceFieldEntry *forceFieldTable)
{
    g_pBattleSummonShivaActiveForceFields = (struct BattleSummonShivaForceField *)forceFieldTable;
}

/*
 * Task generating and updating Shiva ice particle records.
 */
// FUNCTION: FF7 0x0058fc1b
void __cdecl BattleFx_SummonShivaSpawnParticleRecordsTask(void)
{
    BattleTaskSlot *taskPtr;
    int unusedSpace; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    int unused; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    BattleSummonShivaFragmentVertex *record;
    int i;

    taskPtr = BATTLE_CURRENT_TASK_SLOT;
    if ((g_BattleSummonShivaCameraScriptPtrInit & 1) == 0) {
        g_BattleSummonShivaCameraScriptPtrInit |= 1;
        g_BattleSummonShivaCameraScriptPtr = (BattleFxShivaParticleRecord2 *)Gfx_GetPsxScratchpadPtr(0);
    }
    if (g_BattleIsPaused == 0) {
        if (taskPtr->frameCounter < 165) {
            for (i = 0; i < 1; i++) {
                g_BattleSummonShivaCameraScriptPtr->spawnOffsetX = rand() % 6000 - 3000;
                g_BattleSummonShivaCameraScriptPtr->spawnOffsetY = 0xEC78;
                g_BattleSummonShivaCameraScriptPtr->spawnOffsetZ = rand() % 6000 - 3000;
                record = (BattleSummonShivaFragmentVertex *)BattleFx_SummonShivaClaimParticleRecord((Int64Pair *)g_BattleSummonShivaCameraScriptPtr, (Int64Pair *)&g_BattleSummonShivaParticleState, 0x64);
                record->update = BattleFx_SummonShivaDrawParticleSprite;
            }
        }
        if (taskPtr->frameCounter >= 105 && taskPtr->frameCounter < 165) {
            for (i = 0; i < 5; i++) {
                g_BattleSummonShivaCameraScriptPtr->spawnOffsetX = rand() % 10000 - 5000;
                g_BattleSummonShivaCameraScriptPtr->spawnOffsetY = rand() % 10000 - 7000;
                g_BattleSummonShivaCameraScriptPtr->spawnOffsetZ = rand() % 10000 - 5000;
                record = (BattleSummonShivaFragmentVertex *)BattleFx_SummonShivaClaimParticleRecord((Int64Pair *)g_BattleSummonShivaCameraScriptPtr, (Int64Pair *)&g_BattleSummonShivaParticleState, 0x14);
                record->update = BattleFx_SummonShivaDrawParticleDot;
            }
        }
        (taskPtr->frameCounter)++;
    }
    if (BattleFx_SummonShivaUpdateParticleRecords() == 0) {
        taskPtr->ownerSlot = BATTLE_TASK_FREE;
    }
}

/*
 * Updates physics and lifecycle of active Shiva particles.
 */
// FUNCTION: FF7 0x0058fdde
int __cdecl BattleFx_SummonShivaUpdateParticleRecords(void)
{
    int p, q;
    BattleFxBillboardVector *pNewPos;
    int i9, scratchPtr, u, activeCnt;
    activeCnt = 0;
    pNewPos = (BattleFxBillboardVector *)Gfx_GetPsxScratchpadPtr(0);
    scratchPtr = (int)pNewPos + 8;
    SetRotMatrix(&g_BattleCameraTransform);
    SetTransMatrix(&g_BattleCameraTransform);
    for (i9 = 0; i9 < 200; i9++) {
        if (g_BattleSummonShivaFragmentVertices[i9].timer != 0) {
            if (g_BattleIsPaused == 0)
                BattleFx_SummonShivaApplyForceFieldsToParticle((BattleFxShivaParticle *)&g_BattleSummonShivaFragmentVertices[i9]);
            pNewPos->posX = g_BattleSummonShivaFragmentVertices[i9].posX + g_BattleSummonShivaFragmentVertices[i9].velocityX;
            pNewPos->posY = g_BattleSummonShivaFragmentVertices[i9].posY + g_BattleSummonShivaFragmentVertices[i9].velocityY;
            pNewPos->posZ = g_BattleSummonShivaFragmentVertices[i9].posZ + g_BattleSummonShivaFragmentVertices[i9].velocityZ;
            g_BattleSummonShivaFragmentVertices[i9].update(pNewPos, (int)&g_BattleSummonShivaFragmentVertices[i9].posX, g_BattleSummonShivaFragmentVertices[i9].timer);
            if (g_BattleIsPaused == 0) {
                g_BattleSummonShivaFragmentVertices[i9].pos = *(Int64Pair *)pNewPos;
                g_BattleSummonShivaFragmentVertices[i9].velocityX -= g_BattleSummonShivaFragmentVertices[i9].velocityX >> 2;
                g_BattleSummonShivaFragmentVertices[i9].velocityY -= g_BattleSummonShivaFragmentVertices[i9].velocityY >> 2;
                g_BattleSummonShivaFragmentVertices[i9].velocityZ -= g_BattleSummonShivaFragmentVertices[i9].velocityZ >> 2;
                (g_BattleSummonShivaFragmentVertices[i9].timer)--;
                if (g_BattleSummonShivaFragmentVertices[i9].posX > 20000 || g_BattleSummonShivaFragmentVertices[i9].posX < -20000 || g_BattleSummonShivaFragmentVertices[i9].posZ > 20000 || g_BattleSummonShivaFragmentVertices[i9].posZ < -20000 || g_BattleSummonShivaFragmentVertices[i9].posY > 0)
                    g_BattleSummonShivaFragmentVertices[i9].timer = 0;
            }
            activeCnt++;
        }
    }
    return activeCnt;
}

/*
 * Applies force field accelerations to a Shiva particle.
 */
// FUNCTION: FF7 0x0059005b
void __cdecl BattleFx_SummonShivaApplyForceFieldsToParticle(BattleFxShivaParticle *particle)
{
    BattleFxVector3 *auxVec;
    int entryIndex;
    BattleFxShivaForceField *pForceField;
    int shiftCount;
    int length;
    int dot;
    BattleFxVector3 *dirVec;

    pForceField = (BattleFxShivaForceField *)Gfx_GetPsxScratchpadPtr(0);
    dirVec = (BattleFxVector3 *)((int)pForceField + 8);
    auxVec = (BattleFxVector3 *)((int)dirVec + 0x10);
    entryIndex = 0;
    while (g_pBattleSummonShivaActiveForceFields[entryIndex].kind != BATTLE_SHIVA_FORCE_END) {
        if ((particle->forceMask & 1 << entryIndex) != 0) {
            switch (g_pBattleSummonShivaActiveForceFields[entryIndex].kind) {
            case BATTLE_SHIVA_FORCE_NONE:
                break;
            case BATTLE_SHIVA_FORCE_REPEL_ALONG_DIR:
                dirVec->x = particle->posX - g_pBattleSummonShivaActiveForceFields[entryIndex].centerX;
                dirVec->y = particle->posY - g_pBattleSummonShivaActiveForceFields[entryIndex].centerY;
                dirVec->z = particle->posZ - g_pBattleSummonShivaActiveForceFields[entryIndex].centerZ;
                while (abs(dirVec->x) > 32767 || (abs(dirVec->y) > 32767 || abs(dirVec->z) > 32767)) {
                    dirVec->x = (dirVec->x) / 2;
                    dirVec->y = (dirVec->y) / 2;
                    dirVec->z = (dirVec->z) / 2;
                    shiftCount++;
                }
                length = VectorNormalToSVector((int *)dirVec, (short *)pForceField);
                if (length > 0) {
                    dot = pForceField->forceX * g_pBattleSummonShivaActiveForceFields[entryIndex].dirX + pForceField->forceY * g_pBattleSummonShivaActiveForceFields[entryIndex].dirY + pForceField->forceZ * g_pBattleSummonShivaActiveForceFields[entryIndex].dirZ;
                    if (dot > 0) {
                        dot = (dot >> 8) / SqrtToInt(length);
                        particle->velocityX += (short)((g_pBattleSummonShivaActiveForceFields[entryIndex].dirX + pForceField->forceX) * dot >> 10);
                        particle->velocityY += (short)((g_pBattleSummonShivaActiveForceFields[entryIndex].dirY + pForceField->forceY) * dot >> 10);
                        particle->velocityZ += (short)((g_pBattleSummonShivaActiveForceFields[entryIndex].dirZ + pForceField->forceZ) * dot >> 10);
                    }
                }
                break;
            case BATTLE_SHIVA_FORCE_ATTRACT:
                dirVec->x = g_pBattleSummonShivaActiveForceFields[entryIndex].centerX - particle->posX;
                dirVec->y = g_pBattleSummonShivaActiveForceFields[entryIndex].centerY - particle->posY;
                dirVec->z = g_pBattleSummonShivaActiveForceFields[entryIndex].centerZ - particle->posZ;
                VectorNormalToSVector((int *)dirVec, (short *)pForceField);
                particle->velocityX += (short)(pForceField->forceX * g_pBattleSummonShivaActiveForceFields[entryIndex].dirX >> 12);
                particle->velocityY += (short)(pForceField->forceY * g_pBattleSummonShivaActiveForceFields[entryIndex].dirY >> 12);
                particle->velocityZ += (short)(pForceField->forceZ * g_pBattleSummonShivaActiveForceFields[entryIndex].dirZ >> 12);
                break;
            case BATTLE_SHIVA_FORCE_CONSTANT:
                particle->velocityX += g_pBattleSummonShivaActiveForceFields[entryIndex].dirX;
                particle->velocityY += g_pBattleSummonShivaActiveForceFields[entryIndex].dirY;
                particle->velocityZ += g_pBattleSummonShivaActiveForceFields[entryIndex].dirZ;
                break;
            case BATTLE_SHIVA_FORCE_VORTEX:
                dirVec->x = g_pBattleSummonShivaActiveForceFields[entryIndex].centerX - particle->posX;
                dirVec->y = g_pBattleSummonShivaActiveForceFields[entryIndex].centerY - particle->posY;
                dirVec->z = g_pBattleSummonShivaActiveForceFields[entryIndex].centerZ - particle->posZ;
                NormalizeVectorFixed((int *)dirVec, (int *)dirVec);
                auxVec->x = g_pBattleSummonShivaActiveForceFields[entryIndex].dirX;
                auxVec->y = g_pBattleSummonShivaActiveForceFields[entryIndex].dirY;
                auxVec->z = g_pBattleSummonShivaActiveForceFields[entryIndex].dirZ;
                CrossProductFixed12((VECTOR *)dirVec, (VECTOR *)auxVec, (VECTOR *)dirVec);
                particle->velocityX += (short)(dirVec->x >> 4);
                particle->velocityY += (short)(dirVec->y >> 4);
                particle->velocityZ += (short)(dirVec->z >> 4);
            }
        }
        entryIndex++;
    }
}

/*
 * Allocates an available particle record slot for Shiva.
 */
// FUNCTION: FF7 0x0059057c
int __cdecl BattleFx_SummonShivaClaimParticleRecord(Int64Pair *firstPair, Int64Pair *secondPair, short state)
{
    int i;

    for (i = 0; i < 200; i++) {
        if (g_BattleSummonShivaFragmentVertices[i].timer == 0) {
            g_BattleSummonShivaFragmentVertices[i].pos = *firstPair;
            g_BattleSummonShivaFragmentVertices[i].vel = *secondPair;
            g_BattleSummonShivaFragmentVertices[i].forceMask = -1;
            g_BattleSummonShivaFragmentVertices[i].timer = state;
            return (int)&g_BattleSummonShivaFragmentVertices[i];
        }
    }
    return 0;
}

/*
 * Renders billboard sprite for a Shiva ice particle.
 */
// FUNCTION: FF7 0x00590615
void __cdecl BattleFx_SummonShivaDrawParticleSprite(void *particle, int extra, int age)
{
    g_BattleSummonShivaColorTable1.spriteGroup = (BattleFxSpriteGroup *)Gfx_ModelTableGetLoadedRecord(11, g_BattleSummonShivaRingAlpha);
    g_BattleSummonShivaColorTable1.drawObj = Gfx_ModelTableGetSpriteObject(11, g_BattleSummonShivaRingAlpha);
    BattleFx_SummonShivaInstallBillboardMatrix(particle, 4096, 0);
    g_BattleSummonShivaBufferPtr = BattleFx_SubmitSpriteDraw(&g_BattleSummonShivaColorTable1.spriteGroup, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleSummonShivaBufferPtr);
}

/*
 * Computes and sets billboard transformation matrix for Shiva.
 */
// FUNCTION: FF7 0x0059067c
int __cdecl BattleFx_SummonShivaInstallBillboardMatrix(void *vertexPtr, short ringRadius, int offsetScale)
{
    int transformedPoint;
    VECTOR dir;

    g_BattleSummonShivaBillboardTail.scaleZ = ringRadius;
    g_BattleSummonShivaBillboardScaleY = g_BattleSummonShivaBillboardTail.scaleZ;
    *(short *)&g_BattleSummonShivaBillboardMatrix = g_BattleSummonShivaBillboardScaleY;
    SetRotMatrix(&g_BattleSummonShivaCameraScriptDelay);
    SetTransMatrix(&g_BattleSummonShivaCameraScriptDelay);
    RotTransPoint(vertexPtr, &g_BattleSummonShivaBillboardTail.transX, &transformedPoint);
    if (offsetScale != 0) {
        NormalizeVectorFixed(&g_BattleSummonShivaBillboardTail.transX, &dir);
        g_BattleSummonShivaBillboardTail.transX += dir.vx * offsetScale >> 12;
        g_BattleSummonShivaBillboardTail.transY += dir.vy * offsetScale >> 12;
        g_BattleSummonShivaBillboardTail.transZ += dir.vz * offsetScale >> 12;
    }
    SetRotMatrix(&g_BattleSummonShivaBillboardMatrix);
    SetTransMatrix(&g_BattleSummonShivaBillboardMatrix);
    return (int)&g_BattleSummonShivaBillboardMatrix;
}

/*
 * Renders 3D point dot primitive for a Shiva particle.
 */
// FUNCTION: FF7 0x00590757
void __cdecl BattleFx_SummonShivaDrawParticleDot(void *vertexPtr, int extra, int age)
{
    int screenPosition;
    int color;
    int clipFlags;
    int zDepth;
    BattleFxShivaParticleDotPacket *packet;

    packet = (BattleFxShivaParticleDotPacket *)g_BattleSummonShivaBufferPtr;
    SetRotMatrix(&g_BattleSummonShivaCameraScriptDelay);
    SetTransMatrix(&g_BattleSummonShivaCameraScriptDelay);
    RefreshGlobalTransformState();
    zDepth = Gfx_TransformVertexSlot0ReturnDepth(vertexPtr, &screenPosition, &clipFlags);
    if ((clipFlags & 0x60000) == 0) {
        packet->tag = 0x3000000;
        color = (0x14 - age) * 8 + 0x14;
        color = color | color << 8 | color << 16;
        packet->colorWord = color | 0x62000000;
        packet->dotSize = 0x20002;
        Gfx_SetBlendFactorPair(0, FLOAT_ONE_BITS);
        Gfx_DrawPsxPrimitive(packet);
    }
}

/*
 * Updates and renders fading black backdrop model for Shiva.
 */
// FUNCTION: FF7 0x00590811
void __cdecl BattleFx_SummonShivaBlackModelFadeTask(void)
{
    struct {
        int scale;
        BattleTaskSlot *slot;
        int frame;
    } local; /* Stack frame layout: see FRAME UNION in lib/codegen.h. */

    local.slot = BATTLE_CURRENT_TASK_SLOT;
    ((BattleSummonShivaFadeRecord *)&g_BattleSummonShivaColorTable2)->alpha = Gfx_ModelTableGetRenderObject(6, g_BattleSummonShivaRingAlpha);
    local.frame = local.slot->frameCounter;
    if (local.frame < 30) {
        local.scale = (local.frame << 12) / 30;
        ((BattleSummonShivaFadeRecord *)&g_BattleSummonShivaColorTable2)->scale = 0x1000 - local.scale;
    } else {
        local.frame -= 30;
        if (local.frame < 50) {
            ((BattleSummonShivaFadeRecord *)&g_BattleSummonShivaColorTable2)->scale = 0;
        } else {
            local.frame -= 50;
            if (local.frame < 20) {
                local.scale = (local.frame << 12) / 20;
                ((BattleSummonShivaFadeRecord *)&g_BattleSummonShivaColorTable2)->scale = (short)local.scale;
            } else {
                local.slot->ownerSlot = BATTLE_TASK_FREE;
                return;
            }
        }
    }
    BattleFx_SummonShivaInstallBillboardMatrix(local.slot->data, 12288, 0x1F4);
    SetDrawColorRGB(0, 0, 0);
    g_BattleSummonShivaBufferPtr = BattleFx_SubmitModelDraw(
        (BattleFxModelDraw *)(((int)&g_BattleSummonShivaColorTable2 + 8)), g_BattleCurrentOrderingTable + BATTLE_OT_AFTER_SORTED_5, 0,
        g_BattleSummonShivaBufferPtr);
    if (g_BattleIsPaused == 0) {
        (local.slot->frameCounter)++;
    }
}

/*
 * Spawns shrinking ice crystal models for Shiva.
 */
// FUNCTION: FF7 0x00590931
void __cdecl BattleFx_SummonShivaSpawnShrinkingModelsTask(void)
{
    BattleTaskSlot *task;
    BattleFxShivaShrinkingFragment *child;

    task = BATTLE_CURRENT_TASK_SLOT;
    if (g_BattleIsPaused != 0) {
        return;
    }
    if (task->frameCounter == 0) {
        child = (BattleFxShivaShrinkingFragment *)BATTLE_NEW_TASK_SLOT(BattleFx_SummonShivaExpandingFadeModelTask);
        child->color = 0;
        child->colorOffset = 0xF448;
        child->alpha = 0x3E8;
    }
    if (task->frameCounter % 4 == 0) {
        child = (BattleFxShivaShrinkingFragment *)BATTLE_NEW_TASK_SLOT(BattleFx_SummonShivaShrinkingModelTask);
        child->color = (g_BattleSummonShivaFragmentColor.fragmentColor);
        child->colorOffset = g_BattleSummonShivaFragmentColor.colorOffset;
        child->alpha = g_BattleSummonShivaFragmentAlpha;
        child->angleA = rand() & 0xFFF;
        child->angleB = rand() & 0xFFF;
        child->angleC = rand() & 0xFFF;
    }
    (task->frameCounter)++;
    if (task->frameCounter >= 40) {
        task->ownerSlot = BATTLE_TASK_FREE;
    }
}

/*
 * Updates and renders expanding and fading ice model for Shiva.
 */
// FUNCTION: FF7 0x00590a54
void __cdecl BattleFx_SummonShivaExpandingFadeModelTask(void)
{
    int size;
    BattleTaskSlot *taskPtr;
    int time;
    int ramp;

    taskPtr = BATTLE_CURRENT_TASK_SLOT;
    g_BattleSummonShivaColorTable2.expandingTableValue = Gfx_ModelTableGetRenderObject(7, g_BattleSummonShivaRingAlpha);
    time = taskPtr->frameCounter;
    if (time < 50) {
        ramp = (time << 12) / 50;
        size = (ramp * 0xB80 >> 12) + 128;
        g_BattleSummonShivaColorTable2.expandingFadeShort = 0;
    } else {
        time -= 50;
        if (time < 15) {
            ramp = (time << 12) / 15;
            g_BattleSummonShivaColorTable2.expandingFadeShort = ramp;
            ramp = BattleFx_ShivaApplyCameraEasing(ramp, 0x3C0);
            size = (ramp * 0x3400 /* 3.25 */ >> 12) + 3072;
        } else {
            taskPtr->ownerSlot = BATTLE_TASK_FREE;
            return;
        }
    }
    BattleFx_SummonShivaInstallBillboardMatrix(&g_BattleSummonShivaFragmentColor, (short)size, 0xFFFFFE0C);
    SetDrawColorRGB(0, 0, 0);
    g_BattleSummonShivaBufferPtr = BattleFx_SubmitModelDraw((BattleFxModelDraw *)&g_BattleSummonShivaColorTable2.expandingTableValue, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleSummonShivaBufferPtr);
    if (g_BattleIsPaused == 0) {
        (taskPtr->frameCounter)++;
    }
}

/*
 * Updates and renders shrinking ice crystal model for Shiva.
 */
// FUNCTION: FF7 0x00590b8e
void __cdecl BattleFx_SummonShivaShrinkingModelTask(void)
{
    BattleFxPhaseControllerTask *taskPtr;
    int time;
    int ramp;

    taskPtr = (BattleFxPhaseControllerTask *)BATTLE_CURRENT_TASK_SLOT;
    if ((g_BattleSummonShivaCameraMatrixInit & 1) == 0) {
        g_BattleSummonShivaCameraMatrixInit |= 1;
        g_BattleSummonShivaCameraMatrix = (BattleFxShivaCameraScratch *)Gfx_GetPsxScratchpadPtr(0);
    }
    g_BattleSummonShivaColorTable2.shrinkingTableValue = Gfx_ModelTableGetRenderObject(8, g_BattleSummonShivaRingAlpha);
    time = taskPtr->frameCount;
    if (time < 8) {
        ramp = (time << 12) / 8;
        g_BattleSummonShivaColorTable2.shrinkingShort = 0x1000 - ramp;
    } else {
        time -= 8;
        if (time < 2) {
            g_BattleSummonShivaColorTable2.shrinkingShort = 0;
        } else {
            taskPtr->stage = BATTLE_TASK_FREE;
            return;
        }
    }
    RotMatrix((SVECTOR *)((int)taskPtr + 0xC), &g_BattleSummonShivaCameraMatrix->matrix);
    g_BattleSummonShivaCameraMatrix->matrix.transX = (g_BattleSummonShivaFragmentColor.fragmentColor);
    g_BattleSummonShivaCameraMatrix->matrix.transY = g_BattleSummonShivaFragmentColor.colorOffset;
    g_BattleSummonShivaCameraMatrix->matrix.transZ = g_BattleSummonShivaFragmentAlpha;
    ramp = (taskPtr->frameCount << 12) / 10;
    g_BattleSummonShivaCameraMatrix->scaleZ = (ramp * -0x3000 /* 3.0 */ >> 12) + 0x3000;
    g_BattleSummonShivaCameraMatrix->scaleY = g_BattleSummonShivaCameraMatrix->scaleZ;
    g_BattleSummonShivaCameraMatrix->scaleX = g_BattleSummonShivaCameraMatrix->scaleY;
    ScaleMatrix(&g_BattleSummonShivaCameraMatrix->matrix, g_BattleSummonShivaCameraMatrix);
    MultiplyMatrix(&g_BattleSummonShivaCameraScriptDelay, &g_BattleSummonShivaCameraMatrix->matrix, &g_BattleSummonShivaCameraMatrix->matrix);
    SetRotMatrix(&g_BattleSummonShivaCameraMatrix->matrix);
    SetTransMatrix(&g_BattleSummonShivaCameraMatrix->matrix);
    SetDrawColorRGB(0, 0, 0);
    g_BattleSummonShivaBufferPtr = BattleFx_SubmitModelDraw((BattleFxModelDraw *)&g_BattleSummonShivaColorTable2.shrinkingTableValue, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleSummonShivaBufferPtr);
    if (g_BattleIsPaused == 0) {
        (taskPtr->frameCount)++;
    }
}

/*
 * Spawns radial burst of ice model fragments for Shiva.
 */
// FUNCTION: FF7 0x00590d8a
void __cdecl BattleFx_SummonShivaSpawnModelBurstTask(void)
{
    BattleFxPhaseControllerTask *task;
    BattleFxShivaModelBurstRecord *pPiece;
    int accumulator;
    int velocity;
    int pitch;
    int bytes;

    task = (BattleFxPhaseControllerTask *)BATTLE_CURRENT_TASK_SLOT;
    if ((g_BattleSummonShivaCameraTargetActorInit & 1) == 0) {
        g_BattleSummonShivaCameraTargetActorInit |= 1;
        g_BattleSummonShivaCameraTargetActor = (struct BattleFxTimelineState *)(Gfx_GetPsxScratchpadPtr(0));
    }
    if (g_BattleIsPaused != 0) {
        return;
    }
    accumulator = (task->frameCount << 0xA & 0xFF) + 0x400;
    while (accumulator >= 256) {
        pPiece = (BattleFxShivaModelBurstRecord *)BATTLE_NEW_TASK_SLOT(BattleFx_SummonShivaModelBurstPieceTask);
        pPiece->posX = 0;
        pPiece->posY = 0xF448;
        pPiece->posZ = 1000;
        g_BattleSummonShivaCameraTargetActor->vecX = rand() & 0xFFF;
        g_BattleSummonShivaCameraTargetActor->wheelAngle = 0x400 /* 90 deg */;
        if (DEAD_IN_RETAIL != 0) {
            pitch = 0x200 /* 45 deg */;
        } else {
            pitch = rand() % 0x400 - 0x200;
        }
        g_BattleSummonShivaCameraTargetActor->spinSpeed = pitch;
        RotMatrix((SVECTOR *)g_BattleSummonShivaCameraTargetActor, (char *)g_BattleSummonShivaCameraTargetActor + 8);
        if (DEAD_IN_RETAIL != 0) {
            velocity = 2000;
        } else {
            velocity = rand() % 500 + 1500;
        }
        g_BattleSummonShivaCameraTargetActor->vecX = velocity;
        g_BattleSummonShivaCameraTargetActor->wheelAngle = 0;
        g_BattleSummonShivaCameraTargetActor->spinSpeed = 0;
        TransformVectorToInt16((void *)((int)g_BattleSummonShivaCameraTargetActor + 8), g_BattleSummonShivaCameraTargetActor, (char *)pPiece + 0xC);
        Gte_BuildLookBasisFromDirection((short *)((int)pPiece + 0xC), (short *)(g_BattleSummonShivaRingScale * 0x1E + (int)&g_BattleSummonShivaPieceMatrices));
        pPiece->orientationMatrix = g_BattleSummonShivaRingScale * 0x1E + (int)&g_BattleSummonShivaPieceMatrices;
        g_BattleSummonShivaRingScale = (g_BattleSummonShivaRingScale + 1) % 0x3C;
        if (DEAD_IN_RETAIL != 0) {
            bytes = 0x100;
        } else {
            bytes = rand() % 192 + 64;
        }
        pPiece->scale = bytes;
        accumulator -= 0x100;
    }
    (task->frameCount)++;
    if (task->frameCount >= 30) {
        task->stage = BATTLE_TASK_FREE;
    }
}

/*
 * Updates physics and renders a single burst piece model for Shiva.
 */
// FUNCTION: FF7 0x00590fc4
void __cdecl BattleFx_SummonShivaModelBurstPieceTask(void)
{
    BattleFxShivaBurstPiece *piece;
    int unusedValue; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    BattleFxPositionedSpriteSlot *sprite;
    int unused; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */

    piece = (BattleFxShivaBurstPiece *)BATTLE_CURRENT_TASK_SLOT;
    if ((g_BattleSummonShivaRingRadiusInit & 1) == 0) {
        g_BattleSummonShivaRingRadiusInit |= 1;
        g_BattleSummonShivaRingRadius = (struct BattleFxShivaRingScratch *)(Gfx_GetPsxScratchpadPtr(0));
    }
    g_BattleSummonShivaColorTable3.burstPieceTableValue = Gfx_ModelTableGetRenderObject(4, g_BattleSummonShivaRingAlpha);
    piece->model->transX = piece->posX + 0;
    piece->model->transY = piece->posY + 0;
    piece->model->transZ = piece->posZ + 0;
    MultiplyMatrix(&g_BattleSummonShivaCameraScriptDelay, piece->model, &g_BattleSummonShivaRingRadius->matrix);
    g_BattleSummonShivaRingRadius->scaleZ = piece->sample;
    g_BattleSummonShivaRingRadius->scaleY = g_BattleSummonShivaRingRadius->scaleZ;
    g_BattleSummonShivaRingRadius->scaleX = g_BattleSummonShivaRingRadius->scaleY;
    ScaleMatrix(&g_BattleSummonShivaRingRadius->matrix, &g_BattleSummonShivaRingRadius->scaleX);
    SetRotMatrix(&g_BattleSummonShivaRingRadius->matrix);
    SetTransMatrix(&g_BattleSummonShivaRingRadius->matrix);
    g_BattleSummonShivaBufferPtr = BattleFx_SubmitModelDraw((BattleFxModelDraw *)&g_BattleSummonShivaColorTable3.burstPieceTableValue, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleSummonShivaBufferPtr);
    if (g_BattleIsPaused == 0) {
        (piece->timer)++;
        if (piece->timer >= 15) {
            piece->ownerSlot = BATTLE_TASK_FREE;
        } else {
            piece->posX -= piece->velX;
            piece->posY -= piece->velY;
            piece->posZ -= piece->velZ;
            g_BattleSummonShivaRingState += 0xA0;
            while (g_BattleSummonShivaRingState >= 0x100) {
                sprite = (BattleFxPositionedSpriteSlot *)(BattleFx_SummonShivaClaimSpriteCallbackSlot((int)BattleFx_SummonShivaDrawAnimatedSprite));
                sprite->posX = piece->posX + rand() % 200 + -100;
                sprite->posY = piece->posY + rand() % 200 + -100;
                sprite->posZ = piece->posZ + rand() % 200 + -100;
                g_BattleSummonShivaRingState -= 0x100;
            }
        }
    }
}

/*
 * Allocates an available sprite callback slot for Shiva.
 */
// FUNCTION: FF7 0x00591228
int __cdecl BattleFx_SummonShivaClaimSpriteCallbackSlot(int callback)
{
    int slotIndex;

    for (slotIndex = 0; slotIndex < 500; slotIndex++) {
        if (g_BattleSummonShivaParticleRecords[slotIndex] == 0) {
            g_BattleSummonShivaParticleRecords[slotIndex] = (void (__cdecl *)(int))callback;
            g_BattleSummonShivaFragmentMatrices[slotIndex].state = 0;
            g_BattleSummonShivaFragmentMatrices[slotIndex].frameIndex = 0;
            return (int)&g_BattleSummonShivaFragmentMatrices[slotIndex];
        }
    }
    return 0;
}

/*
 * Renders animated sprite frame for Shiva callback.
 */
// FUNCTION: FF7 0x00591294
void __cdecl BattleFx_SummonShivaDrawAnimatedSprite(BattleFxShivaSpriteRecord *spriteRecord)
{
    g_BattleSummonShivaColorTable2.spriteGroup = (BattleFxSpriteGroup *)Gfx_ModelTableGetLoadedRecord(9, g_BattleSummonShivaRingAlpha);
    g_BattleSummonShivaColorTable2.drawObj = Gfx_ModelTableGetSpriteObject(9, g_BattleSummonShivaRingAlpha);
    BattleFx_SummonShivaInstallBillboardMatrix((char *)spriteRecord + 4, 8192, 0);
    g_BattleSummonShivaColorTable3.frameIndex = spriteRecord->frameIndex;
    g_BattleSummonShivaBufferPtr = BattleFx_SubmitSpriteDraw(&g_BattleSummonShivaColorTable2.spriteGroup, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleSummonShivaBufferPtr);
    if (g_BattleIsPaused == 0 && g_BattleSummonShivaColorTable2.spriteGroup != 0) {
        (spriteRecord->frameIndex)++;
        if (spriteRecord->frameIndex >= g_BattleSummonShivaColorTable2.spriteGroup->header->frameCount) {
            spriteRecord->ownerSlot = BATTLE_TASK_FREE;
        }
    }
}

/*
 * Spawns triangle fragment explosion tasks for Shiva.
 */
// FUNCTION: FF7 0x0059134f
void __cdecl BattleFx_SummonShivaSpawnTriangleFragmentsTask(void)
{
    BattleTaskSlot *taskSlot;
    int i;
    int variantIndex;
    BattleFxShivaTriangleFragment *newTask;

    taskSlot = BATTLE_CURRENT_TASK_SLOT;
    if (g_BattleIsPaused != 0) {
        return;
    }
    variantIndex = 0;
    for (i = 0; i < 4; i++) {
        newTask = (BattleFxShivaTriangleFragment *)BATTLE_NEW_TASK_SLOT(BattleFx_SummonShivaTriangleFragmentsTask);
        newTask->fragmentIndex = i;
        newTask->posZ = 0;
        newTask->posY = 0;
        newTask->posX = 0;
        newTask->velX = rand() % 256 - 128;
        newTask->velY = rand() % 256 - 128;
        newTask->velZ = rand() % 256 - 128;
        Gte_BuildLookBasisFromDirection(&g_BattleSummonShivaForceFieldTable.fragmentDirections[i].vx, g_BattleSummonShivaSpriteCallbacks.fragmentMatrices[i].m[0]);
        g_BattleSummonShivaSpriteCallbacks.fragmentMatrices[i].t[0] = g_BattleSummonShivaForceFieldTable.fragmentDirections[i].vx + 0;
        g_BattleSummonShivaSpriteCallbacks.fragmentMatrices[i].t[1] = g_BattleSummonShivaForceFieldTable.fragmentDirections[i].vy + 0;
        g_BattleSummonShivaSpriteCallbacks.fragmentMatrices[i].t[2] = g_BattleSummonShivaForceFieldTable.fragmentDirections[i].vz + 0;
        newTask->matrixPtr = (int)&g_BattleSummonShivaSpriteCallbacks.fragmentMatrices[i];
        newTask->variant = variantIndex;
        variantIndex = BattleFx_SummonShivaInitTriangleFragments(g_BattleSummonShivaModelOffsets[i], variantIndex);
    }
    taskSlot->ownerSlot = BATTLE_TASK_FREE;
}

/*
 * Initializes vertex coordinates and deltas for Shiva triangle fragments.
 */
// FUNCTION: FF7 0x005914e5
int __cdecl BattleFx_SummonShivaInitTriangleFragments(int resourceBlock, int recordIndex)
{
    Vec3sPacked *vertexP;
    int i;
    BattleFxShivaFragmentEntry *entry;
    int unusedWord; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    int triangleCnt;
    Vec3sPacked *pVertexS;
    int dataBase;
    Vec3sPacked *vertexQ;

    if ((g_BattleSummonShivaFragmentCounterInit & 1) == 0) {
        g_BattleSummonShivaFragmentCounterInit |= 1;
        g_pBattleSummonShivaNormalScratch = (struct BattleFxFragmentNormalScratch *)(Gfx_GetPsxScratchpadPtr(0xC0));
    }
    dataBase = resourceBlock + 4;
    entry = (BattleFxShivaFragmentEntry *)(dataBase + *(int *)resourceBlock);
    triangleCnt = entry->triangleCnt;
    entry = (BattleFxShivaFragmentEntry *)((char *)entry + 4);
    for (i = 0; i < triangleCnt; i++) {
        vertexP = (Vec3sPacked *)(dataBase + entry->triangleCnt);
        vertexQ = (Vec3sPacked *)(dataBase + entry->vertexQOffset);
        pVertexS = (Vec3sPacked *)(dataBase + entry->vertexSOffset);
        g_BattleSummonShivaTriangleRecords[recordIndex].posX = (vertexP->vx + vertexQ->vx + pVertexS->vx) / 3;
        g_BattleSummonShivaTriangleRecords[recordIndex].posY = (vertexP->vy + vertexQ->vy + pVertexS->vy) / 3;
        g_BattleSummonShivaTriangleRecords[recordIndex].posZ = (vertexP->vz + vertexQ->vz + pVertexS->vz) / 3;
        g_pBattleSummonShivaNormalScratch->edgeAX = vertexQ->vx - vertexP->vx;
        g_pBattleSummonShivaNormalScratch->edgeAY = vertexQ->vy - vertexP->vy;
        g_pBattleSummonShivaNormalScratch->edgeAZ = vertexQ->vz - vertexP->vz;
        g_pBattleSummonShivaNormalScratch->edgeBX = pVertexS->vx - vertexQ->vx;
        g_pBattleSummonShivaNormalScratch->edgeBY = pVertexS->vy - vertexQ->vy;
        g_pBattleSummonShivaNormalScratch->edgeBZ = pVertexS->vz - vertexQ->vz;
        CrossProductInt((VECTOR *)&g_pBattleSummonShivaNormalScratch->edgeAX, (VECTOR *)&g_pBattleSummonShivaNormalScratch->edgeBX, &g_pBattleSummonShivaNormalScratch->crossX);
        g_BattleSummonShivaTriangleRecords[recordIndex].velX = -g_pBattleSummonShivaNormalScratch->crossX * 0x60 >> 12;
        g_BattleSummonShivaTriangleRecords[recordIndex].velY = -g_pBattleSummonShivaNormalScratch->crossY * 0x60 >> 12;
        g_BattleSummonShivaTriangleRecords[recordIndex].velZ = -g_pBattleSummonShivaNormalScratch->crossZ * 0x60 >> 12;
        g_BattleSummonShivaTriangleRecords[recordIndex].angleZ = 0;
        g_BattleSummonShivaTriangleRecords[recordIndex].angleY = 0;
        g_BattleSummonShivaTriangleRecords[recordIndex].angleX = 0;
        g_BattleSummonShivaTriangleRecords[recordIndex].spinX = rand() % 0x100 - 0x80;
        g_BattleSummonShivaTriangleRecords[recordIndex].spinY = rand() % 0x100 - 0x80;
        g_BattleSummonShivaTriangleRecords[recordIndex].spinZ = rand() % 0x100 - 0x80;
        recordIndex++;
        entry = (BattleFxShivaFragmentEntry *)((char *)entry + 0x14);
    }
    return recordIndex;
}

/*
 * Updates physics and animation for Shiva triangle fragments.
 */
// FUNCTION: FF7 0x005917d5
void __cdecl BattleFx_SummonShivaTriangleFragmentsTask(void)
{
    BattleFxShivaTriangleFragment *taskPtr;
    int unusedSpace; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    int time;
    int ramp;
    int padWord[3]; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */

    taskPtr = (BattleFxShivaTriangleFragment *)BATTLE_CURRENT_TASK_SLOT;
    if ((g_BattleSummonShivaTargetCentroidZInit & 1) == 0) {
        g_BattleSummonShivaTargetCentroidZInit |= 1;
        g_BattleSummonShivaTargetCentroidZ = (struct BattleSummonShivaCentroidZ *)(Gfx_GetPsxScratchpadPtr(0));
    }
    g_BattleSummonShivaForceFieldTable.triangleModelOffset = g_BattleSummonShivaModelOffsets[taskPtr->fragmentIndex];
    g_BattleSummonShivaForceFieldTable.triangleTableValue = Gfx_ModelTableGetRenderObject(((int *)&g_BattleSummonShivaTransformMatrix1)[taskPtr->fragmentIndex], (GfxTableCursor *)((int)g_BattleSummonShivaRingAlpha));
    time = taskPtr->frameCount;
    if (time < 25) {
        g_BattleSummonShivaForceFieldTable.triangleFirstShort = 0;
        g_BattleSummonShivaForceFieldTable.triangleSecondShort = 0;
        if (time < 5) {
            ramp = (time << 12) / 5;
            g_BattleSummonShivaTargetCentroidZ->zCurrent = ramp * 0x1200 /* 1.125 */ >> 12;
            g_BattleSummonShivaTargetCentroidZ->zPrev = g_BattleSummonShivaTargetCentroidZ->zCurrent;
            g_BattleSummonShivaTargetCentroidZ->zPrev2 = g_BattleSummonShivaTargetCentroidZ->zPrev;
        } else {
            g_BattleSummonShivaTargetCentroidZ->zCurrent = 4608;
            g_BattleSummonShivaTargetCentroidZ->zPrev = 4608;
            g_BattleSummonShivaTargetCentroidZ->zPrev2 = 4608;
        }
        MultiplyMatrix(&g_BattleSummonShivaCameraScriptDelay, (void *)taskPtr->matrixPtr, &g_BattleSummonShivaTargetCentroidZ->matrix);
        ScaleMatrix(&g_BattleSummonShivaTargetCentroidZ->matrix, &g_BattleSummonShivaTargetCentroidZ->zPrev2);
        SetRotMatrix(&g_BattleSummonShivaTargetCentroidZ->matrix);
        SetTransMatrix(&g_BattleSummonShivaTargetCentroidZ->matrix);
        g_BattleSummonShivaBufferPtr = BattleFx_SubmitModelDraw((BattleFxModelDraw *)&g_BattleSummonShivaForceFieldTable.triangleTableValue, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleSummonShivaBufferPtr);
    } else {
        time -= 25;
        if (time < 30) {
            ramp = (time << 12) / 30;
            if (time == 0) {
                g_BattleSummonShivaTargetCentroidZ->zCurrent = 4608;
                g_BattleSummonShivaTargetCentroidZ->zPrev = 4608;
                g_BattleSummonShivaTargetCentroidZ->zPrev2 = 4608;
                ScaleMatrix((void *)taskPtr->matrixPtr, &g_BattleSummonShivaTargetCentroidZ->zPrev2);
            }
            RotMatrix((SVECTOR *)((int)taskPtr + 4), &g_BattleSummonShivaTargetCentroidZ->matrix);
            if (g_BattleIsPaused == 0) {
                taskPtr->posX += taskPtr->velX;
                taskPtr->posY += taskPtr->velY;
                taskPtr->posZ += taskPtr->velZ;
            }
            MultiplyMatrix(&g_BattleSummonShivaCameraScriptDelay, (void *)taskPtr->matrixPtr, &g_BattleSummonShivaTargetCentroidZ->matrix2);
            BattleFx_SummonShivaUpdateTriangleFragmentMatrices(g_BattleSummonShivaModelOffsets[taskPtr->fragmentIndex], taskPtr->variant, (struct BattleFxShardTransformBatch *)&g_BattleSummonShivaTargetCentroidZ->matrix, &g_BattleSummonShivaTargetCentroidZ->matrix2);
            SetDrawColorRGB(0, 0, 0);
            g_BattleSummonShivaForceFieldTable.triangleFirstShort = ramp;
            g_BattleSummonShivaForceFieldTable.triangleSecondShort = ramp;
            Gfx_SetPsxPrimQuadState(9, 4, (GfxPsxSpriteQuadState *)(Gfx_ModelTableGetSpriteObject(12, (GfxTableCursor *)((int)g_BattleSummonShivaRingAlpha))));
            Gfx_SetPsxPrimQuadState(9, 1, (GfxPsxSpriteQuadState *)(Gfx_ModelTableGetSpriteObject(13, (GfxTableCursor *)((int)g_BattleSummonShivaRingAlpha))));
            g_BattleSummonShivaBufferPtr = BattleFx_SummonShivaSubmitPerTriangleModel((BattleFxShivaTriangleModelBlock *)&g_BattleSummonShivaForceFieldTable.triangleModelOffset, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleSummonShivaBufferPtr, taskPtr->variant * 0x1E + (int)&g_BattleSummonShivaParticleIndex);
        } else {
            taskPtr->fragmentIndex = 0xFFFF;
            return;
        }
    }
    if (g_BattleIsPaused == 0) {
        (taskPtr->frameCount)++;
    }
}

/*
 * Submits transformed triangle fragment geometry for Shiva.
 */
// FUNCTION: FF7 0x00591b4d
int __cdecl BattleFx_SummonShivaSubmitPerTriangleModel(BattleFxShivaTriangleModelBlock *resourceBlock, int index, int param, int tint, int matrixPtr)
{
    int unusedSpace; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    int origin;
    int padBlock; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    int count;
    int clipFlags[3];
    int i;
    BattleShivaTriangleRecord *entry;
    int bytes[2];
    BattleFxShivaTrianglePacket *packet;
    Vec3sPacked *vertP;
    Vec3sPacked *vertQ;
    Vec3sPacked *vertC;

    if ((g_BattleSummonShivaTriangleScratchInit & 1) == 0) {
        g_BattleSummonShivaTriangleScratchInit |= 1;
        g_BattleSummonShivaTransformMatrix2.triangleScratch = (BattleFxTriBasisScratch *)Gfx_GetPsxScratchpadPtr(0xC0);
    }
    origin = resourceBlock->dataPtr + 4;
    entry = (BattleShivaTriangleRecord *)(origin + *(int *)resourceBlock->dataPtr);
    packet = (BattleFxShivaTrianglePacket *)Gfx_GetPsxPacketScratchPtr();
    count = entry->vertexPOffset;
    entry = (BattleShivaTriangleRecord *)((char *)entry + 4);
    vertP = (Vec3sPacked *)(origin + entry->vertexPOffset);
    vertQ = (Vec3sPacked *)(origin + entry->vertexQOffset);
    vertC = (Vec3sPacked *)(origin + entry->vertexCOffset);
    for (i = 0; i < count; i++) {
        g_BattleSummonShivaTransformMatrix2.triangleScratch[2].pDeltaX = (vertP->vx + vertQ->vx + vertC->vx) / 3;
        g_BattleSummonShivaTransformMatrix2.triangleScratch[2].pDeltaY = (vertP->vy + vertQ->vy + vertC->vy) / 3;
        g_BattleSummonShivaTransformMatrix2.triangleScratch[2].pDeltaZ = (vertP->vz + vertQ->vz + vertC->vz) / 3;
        g_BattleSummonShivaTransformMatrix2.triangleScratch->pDeltaX = vertP->vx - g_BattleSummonShivaTransformMatrix2.triangleScratch[2].pDeltaX;
        g_BattleSummonShivaTransformMatrix2.triangleScratch->pDeltaY = vertP->vy - g_BattleSummonShivaTransformMatrix2.triangleScratch[2].pDeltaY;
        g_BattleSummonShivaTransformMatrix2.triangleScratch->pDeltaZ = vertP->vz - g_BattleSummonShivaTransformMatrix2.triangleScratch[2].pDeltaZ;
        g_BattleSummonShivaTransformMatrix2.triangleScratch->qDeltaX = vertQ->vx - g_BattleSummonShivaTransformMatrix2.triangleScratch[2].pDeltaX;
        g_BattleSummonShivaTransformMatrix2.triangleScratch->qDeltaY = vertQ->vy - g_BattleSummonShivaTransformMatrix2.triangleScratch[2].pDeltaY;
        g_BattleSummonShivaTransformMatrix2.triangleScratch->qDeltaZ = vertQ->vz - g_BattleSummonShivaTransformMatrix2.triangleScratch[2].pDeltaZ;
        g_BattleSummonShivaTransformMatrix2.triangleScratch[1].pDeltaX = vertC->vx - g_BattleSummonShivaTransformMatrix2.triangleScratch[2].pDeltaX;
        g_BattleSummonShivaTransformMatrix2.triangleScratch[1].pDeltaY = vertC->vy - g_BattleSummonShivaTransformMatrix2.triangleScratch[2].pDeltaY;
        g_BattleSummonShivaTransformMatrix2.triangleScratch[1].pDeltaZ = vertC->vz - g_BattleSummonShivaTransformMatrix2.triangleScratch[2].pDeltaZ;
        SetRotMatrix((void *)matrixPtr);
        SetTransMatrix((void *)matrixPtr);
        matrixPtr += 0x1E;
        RefreshGlobalTransformState();
        StoreDeferredDrawArgs(g_BattleSummonShivaTransformMatrix2.triangleScratch, (char *)g_BattleSummonShivaTransformMatrix2.triangleScratch + 8, (char *)g_BattleSummonShivaTransformMatrix2.triangleScratch + 0x10);
        ApplyDeferredDrawArgs();
        vertP = (Vec3sPacked *)(origin + entry[1].vertexPOffset);
        vertQ = (Vec3sPacked *)(origin + entry[1].vertexQOffset);
        vertC = (Vec3sPacked *)(origin + entry[1].vertexCOffset);
        Gfx_PsxStoreClearFlag(clipFlags);
        if ((clipFlags[0] & 0x60000) == 0) {
            packet->tag = 0x7000000;
            Gfx_ReadTransformOrderingDepth2(bytes);
            packet->flags = entry->flags | 0x20;
            Gfx_ShadePsxVertexColor((CVECTOR *)((char *)entry + 0x10), resourceBlock->shade, (CVECTOR *)((int)packet + 4));
            packet->commandCode = 0x26;
            packet->uvClutWord = entry->uv0Clut;
            packet->uvWord1 = entry->uv1;
            packet->uvWord2 = entry->uv2;
            Gfx_DrawPsxPrimitive(packet);
        }
        entry++;
    }
    return (int)packet;
}

/*
 * Updates transformation matrices for Shiva triangle fragments.
 */
// FUNCTION: FF7 0x00591ea4
void __cdecl BattleFx_SummonShivaUpdateTriangleFragmentMatrices(int resourceBlock, int startIndex, struct BattleFxShardTransformBatch *positionPtr, void *matrix)
{
    int triangleCount;
    int dataStart;
    int cursor;
    int triIndex;

    if ((g_BattleSummonShivaLoadedResInit & 1) == 0) {
        g_BattleSummonShivaLoadedResInit |= 1;
        g_BattleSummonShivaLoadedRes = Gfx_GetPsxScratchpadPtr(0xC0);
    }
    dataStart = resourceBlock + 4;
    cursor = dataStart + *(int *)resourceBlock;
    triangleCount = *(short *)cursor;
    for (triIndex = startIndex; triIndex < startIndex + triangleCount; triIndex++) {
        if (g_BattleIsPaused == 0) {
            g_BattleSummonShivaTriangleRecords[triIndex].posX += g_BattleSummonShivaTriangleRecords[triIndex].velX;
            g_BattleSummonShivaTriangleRecords[triIndex].posY += g_BattleSummonShivaTriangleRecords[triIndex].velY;
            g_BattleSummonShivaTriangleRecords[triIndex].posZ += g_BattleSummonShivaTriangleRecords[triIndex].velZ;
            g_BattleSummonShivaTriangleRecords[triIndex].velX = g_BattleSummonShivaTriangleRecords[triIndex].velX * 0xE00 /* 0.875 */ >> 12;
            g_BattleSummonShivaTriangleRecords[triIndex].velY = g_BattleSummonShivaTriangleRecords[triIndex].velY * 0xE00 /* 0.875 */ >> 12;
            g_BattleSummonShivaTriangleRecords[triIndex].velZ = g_BattleSummonShivaTriangleRecords[triIndex].velZ * 0xE00 /* 0.875 */ >> 12;
        }
        positionPtr->posX = g_BattleSummonShivaTriangleRecords[triIndex].posX;
        positionPtr->posY = g_BattleSummonShivaTriangleRecords[triIndex].posY;
        positionPtr->posZ = g_BattleSummonShivaTriangleRecords[triIndex].posZ;
        MultiplyMatrix(matrix, positionPtr, (void *)(triIndex * 0x1E + (char *)&g_BattleSummonShivaParticleIndex));
    }
}

/*
 * Spawns oriented frost sprites around Shiva targets.
 */
// FUNCTION: FF7 0x00592063
void __cdecl BattleFx_SummonShivaSpawnOrientedSpritesTask(void)
{
    int spriteIndex;
    BattleTaskSlot *taskPtr;
    BattleFxShivaOrientedSprite *sprite;
    int spriteScale;

    taskPtr = BATTLE_CURRENT_TASK_SLOT;
    if ((g_BattleSummonShivaTimelineStateInit & 1) == 0) {
        g_BattleSummonShivaTimelineStateInit |= 1;
        g_BattleSummonShivaSpriteCallbacks.timelineState = (struct BattleFxTimelineState *)Gfx_GetPsxScratchpadPtr(0);
    }
    if (g_BattleIsPaused != 0) {
        return;
    }
    for (spriteIndex = 0; spriteIndex < 4; spriteIndex++) {
        sprite = (BattleFxShivaOrientedSprite *)BATTLE_NEW_TASK_SLOT(BattleFx_SummonShivaOrientedSpriteTask);
        g_BattleSummonShivaSpriteCallbacks.timelineState->vecX = g_BattleSummonShivaForceFieldTable.fragmentDirections[spriteIndex].vx + rand() % 1600 + -800;
        g_BattleSummonShivaSpriteCallbacks.timelineState->wheelAngle = 0;
        g_BattleSummonShivaSpriteCallbacks.timelineState->spinSpeed = g_BattleSummonShivaForceFieldTable.fragmentDirections[spriteIndex].vz + rand() % 0x640 + -0x320;
        Gte_BuildLookBasisFromDirection((short *)g_BattleSummonShivaSpriteCallbacks.timelineState, (short *)&g_BattleSummonShivaFieldRecords[g_BattleSummonShivaRingGrowth]);
        RotMatrix((SVECTOR *)&g_BattleSummonShivaRotXYZ, (char *)g_BattleSummonShivaSpriteCallbacks.timelineState + 8);
        ConcatMatrixIntoFirst(&g_BattleSummonShivaFieldRecords[g_BattleSummonShivaRingGrowth], (void *)((int)g_BattleSummonShivaSpriteCallbacks.timelineState + 8));
        g_BattleSummonShivaFieldRecords[g_BattleSummonShivaRingGrowth].transX = (int)g_BattleSummonShivaSpriteCallbacks.timelineState->vecX;
        g_BattleSummonShivaFieldRecords[g_BattleSummonShivaRingGrowth].transY = (int)g_BattleSummonShivaSpriteCallbacks.timelineState->wheelAngle;
        g_BattleSummonShivaFieldRecords[g_BattleSummonShivaRingGrowth].transZ = (int)g_BattleSummonShivaSpriteCallbacks.timelineState->spinSpeed;
        sprite->fieldRecordPtr = &g_BattleSummonShivaFieldRecords[g_BattleSummonShivaRingGrowth];
        if (DEAD_IN_RETAIL != 0) {
            spriteScale = 0x6000 /* 6.0 */;
        } else {
            spriteScale = rand() % 8192 + 0x4000;
        }
        sprite->scale = spriteScale;
        g_BattleSummonShivaRingGrowth++;
    }
    (taskPtr->frameCounter)++;
    if (taskPtr->frameCounter >= 15) {
        taskPtr->ownerSlot = BATTLE_TASK_FREE;
    }
}

/*
 * Updates and renders oriented frost sprite for Shiva.
 */
// FUNCTION: FF7 0x00592271
void __cdecl BattleFx_SummonShivaOrientedSpriteTask(void)
{
    BattleFxShivaOrientedSpriteSlot *task;

    task = (BattleFxShivaOrientedSpriteSlot *)BATTLE_CURRENT_TASK_SLOT;
    if ((g_BattleSummonShivaCameraShakeOffsetInit & 1) == 0) {
        g_BattleSummonShivaCameraShakeOffsetInit |= 1;
        g_BattleSummonShivaCameraShakeOffset = (BattleFxShivaCameraScratch *)(Gfx_GetPsxScratchpadPtr(0));
    }
    g_BattleSummonShivaForceFieldTable.orientedValueFirst = Gfx_ModelTableGetLoadedRecord(10, g_BattleSummonShivaRingAlpha);
    g_BattleSummonShivaForceFieldTable.orientedValueSecond = Gfx_ModelTableGetSpriteObject(10, g_BattleSummonShivaRingAlpha);
    MultiplyMatrix(&g_BattleSummonShivaCameraScriptDelay, task->matrix, &g_BattleSummonShivaCameraShakeOffset->matrix);
    Gte_OrthonormaliseFromYAxis((BattleOrthoMatrix *)&g_BattleSummonShivaCameraShakeOffset->matrix);
    g_BattleSummonShivaCameraShakeOffset->scaleZ = task->sample;
    g_BattleSummonShivaCameraShakeOffset->scaleY = g_BattleSummonShivaCameraShakeOffset->scaleZ;
    g_BattleSummonShivaCameraShakeOffset->scaleX = g_BattleSummonShivaCameraShakeOffset->scaleY;
    ScaleMatrix(&g_BattleSummonShivaCameraShakeOffset->matrix, g_BattleSummonShivaCameraShakeOffset);
    SetRotMatrix(&g_BattleSummonShivaCameraShakeOffset->matrix);
    SetTransMatrix(&g_BattleSummonShivaCameraShakeOffset->matrix);
    g_BattleSummonShivaParticleColor.frameIndex = task->frameIndex;
    g_BattleSummonShivaBufferPtr = BattleFx_SubmitSpriteDraw(&g_BattleSummonShivaForceFieldTable.orientedValueFirst, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleSummonShivaBufferPtr);
    if (g_BattleIsPaused == 0 && g_BattleSummonShivaForceFieldTable.orientedValueFirst != 0) {
        (task->frameIndex)++;
        if (task->frameIndex >= *(int *)((char *)*(int *)g_BattleSummonShivaForceFieldTable.orientedValueFirst + 4)) {
            task->ownerSlot = BATTLE_TASK_FREE;
        }
    }
}

/*
 * Updates actor attach point transformation tables for Shiva.
 */
// FUNCTION: FF7 0x005923f4
void __cdecl BattleFx_SummonShivaUpdateAttachPointTableTask(void)
{
    BattleTaskSlot *task;
    BattleActorFadeDescentRecord *actor;

    task = BATTLE_CURRENT_TASK_SLOT;
    actor = (BattleActorFadeDescentRecord *)&g_BattleActorRecords[3].modelId;
    if ((g_BattleSummonShivaCameraShakeAmplitudeInit & 1) == 0) {
        g_BattleSummonShivaCameraShakeAmplitudeInit |= 1;
        g_BattleSummonShivaCameraShakeAmplitude = (BattleFxMatrixVector *)Gfx_GetPsxScratchpadPtr(0);
    }
    Battle3d_GetActorAttachMatrix(3, 48, (PsxMatrix *)((int)actor + 0xB34));
    Battle_ComposeMatrixRelativeToCamera((short *)&g_BattleSummonShivaCameraScriptDelay, (void *)((int)actor + 0xB34), (PsxMatrix *)g_BattleSummonShivaCameraShakeAmplitude);
    g_pBattleSummonShivaActiveForceFields[1].centerX = g_BattleSummonShivaCameraShakeAmplitude->x;
    g_pBattleSummonShivaActiveForceFields[0].centerX = g_pBattleSummonShivaActiveForceFields[1].centerX;
    g_pBattleSummonShivaActiveForceFields[1].centerY = g_BattleSummonShivaCameraShakeAmplitude->y;
    g_pBattleSummonShivaActiveForceFields[0].centerY = g_pBattleSummonShivaActiveForceFields[1].centerY;
    g_pBattleSummonShivaActiveForceFields[1].centerZ = g_BattleSummonShivaCameraShakeAmplitude->z;
    g_pBattleSummonShivaActiveForceFields[0].centerZ = g_pBattleSummonShivaActiveForceFields[1].centerZ;
    TransformVectorToInt16(g_BattleSummonShivaCameraShakeAmplitude, &g_BattleSummonShivaRotXYZ.cameraShakeVector, &g_pBattleSummonShivaActiveForceFields[1].dirX);
    if (g_BattleIsPaused == 0) {
        (task->frameCounter)++;
        if (task->frameCounter >= 60) {
            task->ownerSlot = BATTLE_TASK_FREE;
        }
    }
}

/*
 * Spawns expanding frost ring particle records for Shiva.
 */
// FUNCTION: FF7 0x00592538
void __cdecl BattleFx_SummonShivaMoveSummonActorTask(void)
{
    BattleFxSummonShivaRingRecord *ring;
    BattleTaskSlot *taskPtr;
    int time;
    int unused; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    int ramp;
    BattleActorFadeDescentRecord *actor;

    taskPtr = BATTLE_CURRENT_TASK_SLOT;
    actor = (BattleActorFadeDescentRecord *)&g_BattleActorRecords[3].modelId;
    if ((g_BattleSummonShivaTargetCentroidXInit & 1) == 0) {
        g_BattleSummonShivaTargetCentroidXInit |= 1;
        g_BattleSummonShivaTargetCentroidX = (BattleFxIce3MultiTexturedShard *)Gfx_GetPsxScratchpadPtr(0);
    }
    if (g_BattleIsPaused != 0) {
        return;
    }
    time = taskPtr->frameCounter;
    if (time < 34) { /* empty first arm: lib/codegen.h */
    } else {
        time -= 34;
        if (time < 75) {
            if (time == 0) {
                ring = (BattleFxSummonShivaRingRecord *)Battle_AllocSceneMessage(1);
                TransformVectorToInt16(&g_BattleSummonShivaTransformMatrix2.matrix, &g_BattleSummonShivaTargetOffset.vector, (void *)g_BattleSummonShivaTargetCentroidX);
                ring->posX = g_BattleSummonShivaTargetCentroidX->centroidX + g_BattleSummonShivaTransformMatrix2.matrix.t[0];
                ring->posY = g_BattleSummonShivaTargetCentroidX->centroidY + g_BattleSummonShivaTransformMatrix2.matrix.t[1];
                ring->posZ = g_BattleSummonShivaTargetCentroidX->centroidZ + g_BattleSummonShivaTransformMatrix2.matrix.t[2];
                ring->colorWord = g_BattleSummonShivaRingColor.ringStep + 0x800;
                actor->fadeStep = 6144;
            }
            ramp = (time << 12) / 75;
            g_BattleSummonShivaTargetOffset.vector.vy = (ramp * 0x7D0 >> 12) - 3000;
        } else {
            time -= 75;
            if (time < 90 && time == 89) {
                Battle_AllocSceneMessage(2);
                taskPtr->ownerSlot = BATTLE_TASK_FREE;
            }
        }
    }
    TransformVectorToInt16(&g_BattleSummonShivaTransformMatrix2.matrix, &g_BattleSummonShivaTargetOffset.vector, (void *)g_BattleSummonShivaTargetCentroidX);
    actor->posA = g_BattleSummonShivaTargetCentroidX->centroidX + g_BattleSummonShivaTransformMatrix2.matrix.t[0];
    actor->posB = g_BattleSummonShivaTargetCentroidX->centroidY + g_BattleSummonShivaTransformMatrix2.matrix.t[1];
    actor->posC = g_BattleSummonShivaTargetCentroidX->centroidZ + g_BattleSummonShivaTransformMatrix2.matrix.t[2];
    (taskPtr->frameCounter)++;
}
} /* extern "C" */
