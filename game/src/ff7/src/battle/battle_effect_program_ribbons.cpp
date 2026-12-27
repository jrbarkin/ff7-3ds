// src/ff7/src/battle/battle_effect_program_ribbons.cpp
// Original: unknown (no retail __FILE__ path names this TU)
// Contents: Tifa limit effect and the battle actor effect programs: ribbon and trail buffers that
//   record control and path points, gradient-shaded quads, and the program callbacks that run timed
//   battle effects such as trails, models and projectiles.

/* C++ TU (retail .cpp); extern "C" keeps C symbol linkage. */
#include "lib/enums/sound.h"
#include "ff7/types/battle.h"
#include "lib/types/graphics.h"
#include "lib/types/polygon.h"
#include "ff7/camera_script.h"
#include <stdlib.h>
#include <string.h>
#include "ff7/api/battle.h"
#include "ff7/api/menu.h"
#include "lib/api/sound.h"
#include "lib/api/graphics.h"
#include "ff7/battle_tasks.h"
#include "ff7/types/battle_fx.h"
#include "lib/codegen.h"
#include "ff7/enums/battle.h"
#include "lib/enums/graphics.h"
extern "C" {
#pragma function(memcpy)
// clang-format off
// GLOBAL: FF7 0x00830a78
unsigned char g_BattleLimitTifaPolygonBlob[14104] EXE_DATA;
// GLOBAL: FF7 0x00834190
unsigned char g_BattleLimitTifaAnimFrame0[2358] EXE_DATA;
// GLOBAL: FF7 0x00834ac8
unsigned char g_BattleLimitTifaAnimFrame1[2358] EXE_DATA;
// GLOBAL: FF7 0x00835400
unsigned char g_BattleLimitTifaAnimFrame2[2358] EXE_DATA;
// GLOBAL: FF7 0x00835d38
unsigned char g_BattleLimitTifaAnimFrame3[2358] EXE_DATA;
// GLOBAL: FF7 0x00836670
unsigned char g_BattleLimitTifaAnimFrame4[2358] EXE_DATA;
// GLOBAL: FF7 0x00836fa8
unsigned char g_BattleLimitTifaAnimFrame5[2358] EXE_DATA;
// GLOBAL: FF7 0x008378e0
unsigned char g_BattleLimitTifaAnimFrame6[2358] EXE_DATA;
// GLOBAL: FF7 0x00838218
unsigned char g_BattleLimitTifaAnimFrame7[2358] EXE_DATA;
// GLOBAL: FF7 0x00838b50
unsigned char g_BattleLimitTifaAnimFrame8[2358] EXE_DATA;
// GLOBAL: FF7 0x00839488
unsigned char g_BattleLimitTifaAnimFrame9[2358] EXE_DATA;
// GLOBAL: FF7 0x00839dc0
unsigned char g_BattleLimitTifaAnimFrame10[2358] EXE_DATA;
// GLOBAL: FF7 0x0083a6f8
unsigned char g_BattleLimitTifaAnimFrame11[2358] EXE_DATA;
// GLOBAL: FF7 0x0083b030
unsigned int g_BattleLimitTifaResourceDefs[80] EXE_DATA = {0, (unsigned int)&g_BattleLimitTifaResFilenameHit1, (unsigned int)&g_BattleLimitTifaResFilenameHit1[0xc], 0x00000000, 0x00000000, 0, (unsigned int)&g_BattleLimitTifaResFilenameHit2, (unsigned int)&g_BattleLimitTifaResFilenameHit2[0xc], 0x00000000, 0x00000000, 0, (unsigned int)&g_BattleLimitTifaResFilenameWater, (unsigned int)&g_BattleLimitTifaResFilenameWater[0xc], 0x00000000, 0x00000000, 0, (unsigned int)&g_BattleLimitTifaResFilename01Rsd, 0x00000000, 0x00000000, 0x00000000, 0, (unsigned int)&g_BattleLimitTifaResFilenameExp1, 0x00000000, 0x00000000, 0x00000000, 0, (unsigned int)&g_BattleLimitTifaResFilenameExp1[0xc], 0x00000000, 0x00000000, 0x00000000, 0, (unsigned int)&g_BattleLimitTifaResFilenameMete, 0x00000000, 0x00000000, 0x00000000, 0, (unsigned int)&g_BattleLimitTifaResFilenameMete[0xc], 0x00000000, 0x00000000, 0x00000000, 0, (unsigned int)&g_BattleLimitTifaResFilenameSoni, 0x00000000, 0x00000000, 0x00000000, 0, (unsigned int)&g_BattleLimitTifaResFilenameSoni[0xc], 0x00000000, 0x00000000, 0x00000000, 0, (unsigned int)&g_BattleLimitTifaResFilenameWate2, 0x00000000, 0x00000000, 0x00000000, 0, (unsigned int)&g_BattleLimitTifaResFilenameWate2[0xc], 0x00000000, 0x00000000, 0x00000000, 0, (unsigned int)&g_BattleLimitTifaResFilenameExp2, 0x00000000, 0x00000000, 0x00000000, 0, (unsigned int)&g_BattleLimitTifaResFilenameExp2[0xc], 0x00000000, 0x00000000, 0x00000000, 0, (unsigned int)&g_BattleLimitTifaResFilenameRock, 0x00000000, 0x00000000, 0x00000000, 0, (unsigned int)&g_BattleLimitTifaResFilenameRock[0xc], 0x00000000, 0x00000000, 0x00000000};
// GLOBAL: FF7 0x0083b170
unsigned int g_BattleLimitTifaFramePointers[13] = {(unsigned int)&g_BattleLimitTifaPolygonBlob[4], (unsigned int)&g_BattleLimitTifaAnimFrame0, (unsigned int)&g_BattleLimitTifaAnimFrame1, (unsigned int)&g_BattleLimitTifaAnimFrame2, (unsigned int)&g_BattleLimitTifaAnimFrame3, (unsigned int)&g_BattleLimitTifaAnimFrame4, (unsigned int)&g_BattleLimitTifaAnimFrame5, (unsigned int)&g_BattleLimitTifaAnimFrame6, (unsigned int)&g_BattleLimitTifaAnimFrame7, (unsigned int)&g_BattleLimitTifaAnimFrame8, (unsigned int)&g_BattleLimitTifaAnimFrame9, (unsigned int)&g_BattleLimitTifaAnimFrame10, (unsigned int)&g_BattleLimitTifaAnimFrame11};
// GLOBAL: FF7 0x0083b1a4
int g_BattleLimitTifaNegativeOne = (-1);
// GLOBAL: FF7 0x0083b1a8
struct BattleLimitTifaParamVector1 g_BattleLimitTifaParamVector1 EXE_DATA;
// GLOBAL: FF7 0x0083b1b8
struct BattleLimitTifaParamVector1 g_BattleLimitTifaParamVector2 EXE_DATA;
// GLOBAL: FF7 0x0083b1c8
unsigned char g_rawData_0083b1c8[16] EXE_DATA;
// GLOBAL: FF7 0x0083b1d8
int g_BattleLimitTifaQuadColors1[6] EXE_DATA;
// GLOBAL: FF7 0x0083b1f0
int g_BattleLimitTifaQuadColors2[8] EXE_DATA;
// The sprite draw record the code submits; its three colour bytes are written as chars.
// GLOBAL: FF7 0x0083b210
struct BattleLimitTifaQuadColors3 g_BattleLimitTifaQuadColors3 EXE_DATA;
// The effect steps that drop a falling particle: the first and last bound the range, and
// g_BattleLimitTifaHeightDeltas gives the height for the matching index.
// GLOBAL: FF7 0x0083b220
int g_BattleLimitTifaStepIndices[6] EXE_DATA;
// GLOBAL: FF7 0x0083b238
int g_BattleLimitTifaHeightDeltas[6] EXE_DATA;
// GLOBAL: FF7 0x0083b250
struct VECTOR g_BattleLimitTifaVector1 EXE_DATA;
// GLOBAL: FF7 0x0083b260
int g_BattleLimitTifaVector2[4] EXE_DATA;
// GLOBAL: FF7 0x0083b270
struct BattleStageViewSize g_BattleLimitTifaAngleOffsets EXE_DATA;
// GLOBAL: FF7 0x0083b278
int g_BattleLimitTifaScaleOffsets1[3] EXE_DATA;
// GLOBAL: FF7 0x0083b288
int g_BattleLimitTifaScaleOffsets2[3] EXE_DATA;
unsigned char g_rawData_0083b294[4] = {0x00, 0x80, 0x00, 0x80};
// GLOBAL: FF7 0x0083b298
unsigned char g_rawData_0083b298[16] EXE_DATA;
// GLOBAL: FF7 0x0083b2a8
unsigned char g_BattleLimitTifaResFilenameHit1[22] =
    "hit_1.tim\0\0\0"
    "hit_1.spt";
// GLOBAL: FF7 0x0083b2c0
unsigned char g_BattleLimitTifaResFilenameHit2[22] =
    "hit_2.tim\0\0\0"
    "hit_2.spt";
// GLOBAL: FF7 0x0083b2d8
unsigned char g_BattleLimitTifaResFilenameWater[24] =
    "water_2.tim\0"
    "water_2.spt";
// GLOBAL: FF7 0x0083b2f0
unsigned char g_BattleLimitTifaResFilename01Rsd[7] = "01.rsd";
// GLOBAL: FF7 0x0083b2f8
unsigned char g_BattleLimitTifaResFilenameExp1[22] =
    "exp_1.rsd\0\0\0"
    "hit_3.rsd";
// GLOBAL: FF7 0x0083b310
unsigned char g_BattleLimitTifaResFilenameMete[23] =
    "meteo_1.rsd\0"
    "ring_2.rsd";
// GLOBAL: FF7 0x0083b328
unsigned char g_BattleLimitTifaResFilenameSoni[24] =
    "sonic_1.rsd\0"
    "water_1.rsd";
// GLOBAL: FF7 0x0083b340
unsigned char g_BattleLimitTifaResFilenameWate2[22] =
    "water_2.rsd\0"
    "EXP_2.RSD";
// GLOBAL: FF7 0x0083b358
unsigned char g_BattleLimitTifaResFilenameExp2[23] =
    "EXP_3.RSD\0\0\0"
    "ROCK_1.RSD";
// GLOBAL: FF7 0x0083b370
unsigned char g_BattleLimitTifaResFilenameRock[23] =
    "ROCK_2.RSD\0\0"
    "ROCK_3.RSD";
// GLOBAL: FF7 0x00b44fc0
int g_BattleLimitTifaNormalVec1[3] = {0};
unsigned char g_bssPad_00b44fcc[4] = {0};
// A position as three shorts and a pad, also copied whole as an Int64Pair.
typedef union {
    Int64Pair pair;
    struct {
        short x;
        short y;
        short z;
        short pad;
    };
} BattleLimitTifaPos;
// GLOBAL: FF7 0x00b44fd0
BattleLimitTifaPos g_BattleLimitTifaTargetPos1 = {0};
// GLOBAL: FF7 0x00b44fd8
struct Int64Pair g_BattleLimitTifaTargetPos2 = {0};
// GLOBAL: FF7 0x00b44fe0
int g_BattleLimitTifaDeltaVec[3] = {0};
unsigned char g_bssPad_00b44fec[4] = {0};
// GLOBAL: FF7 0x00b44ff0
int g_BattleLimitTifaNormalVec2[3] = {0};
unsigned char g_bssPad_00b44ffc[4] = {0};
// GLOBAL: FF7 0x00b45000
struct BattleFxRibbonParticle *g_pBattleLimitTifaParticlePool = 0;
unsigned char g_bssPad_00b45004[4] = {0};
// GLOBAL: FF7 0x00b45008
int g_BattleLimitTifaAttachPos = 0;
// GLOBAL: FF7 0x00b4500c
short g_BattleLimitTifaSoundPosZ = 0;
// GLOBAL: FF7 0x00b45010
int g_BattleLimitTifaDrawListHandle2 = 0;
// GLOBAL: FF7 0x00b45014
int g_BattleLimitTifaActiveRibbonHead = 0;
// GLOBAL: FF7 0x00b45018
int g_BattleLimitTifaRibbonNextSlot = 0;
unsigned char g_bssPad_00b4501c[4] = {0};
// GLOBAL: FF7 0x00b45020
struct BattleLimitTifaRibbon g_BattleLimitTifaRibbonInstances[8] = {0};
// GLOBAL: FF7 0x00b456e0
int g_BattleLimitTifaTargetLoopIndex = 0;
unsigned char g_bssPad_00b456e4[4] = {0};
// GLOBAL: FF7 0x00b456e8
BattleLimitTifaPos g_BattleLimitTifaActorBonePos = {0};
// GLOBAL: FF7 0x00b456f0
unsigned char g_BattleLimitTifaRingPointsBuffer1[254] = {0};
// GLOBAL: FF7 0x00b457f0
int g_BattleLimitTifaParticleTracks = 0;
unsigned char g_bssPad_00b457f4[4] = {0};
unsigned char g_bssPad_00b457f8[3064] = {0};
// GLOBAL: FF7 0x00b463f0
unsigned char g_BattleLimitTifaRingPointsBuffer2[254] = {0};
// GLOBAL: FF7 0x00b464f0
BattleLimitTifaPos g_BattleLimitTifaTargetCentroidPair = {0};
// GLOBAL: FF7 0x00b464f8
int g_BattleLimitTifaTargetMask = 0;
unsigned char g_bssPad_00b464fc[4] = {0};
// GLOBAL: FF7 0x00b46500
int g_BattleLimitTifaBasisVec1[3] = {0};
unsigned char g_bssPad_00b4650c[4] = {0};
// GLOBAL: FF7 0x00b46510
int g_BattleLimitTifaDrawListHandle1 = 0;
unsigned char g_bssPad_00b46514[4] = {0};
// GLOBAL: FF7 0x00b46518
struct BattleLimitTifaRingPoint g_BattleLimitTifaRingPointsBuffer3[32] = {0};
// GLOBAL: FF7 0x00b46618
int g_BattleLimitTifaActorIdx = 0;
unsigned char g_bssPad_00b4661c[4] = {0};
// GLOBAL: FF7 0x00b46620
short g_BattleLimitTifaBonePos[3] = {0, 0, 0};
// GLOBAL: FF7 0x00b46628
int g_BattleLimitTifaSortedTargetIndices[10] = {0};
// GLOBAL: FF7 0x00b46650
int g_BattleLimitTifaRibbonPointCount0 = 0;
// GLOBAL: FF7 0x00b46654
int g_BattleLimitTifaRibbonPointCount2 = 0;
// GLOBAL: FF7 0x00b46658
int g_BattleLimitTifaBasisVec2[3] = {0};
unsigned char g_bssPad_00b46664[4] = {0};
// GLOBAL: FF7 0x00b46668
unsigned char g_BattleLimitTifaActorActiveStates[10] = {0};
// GLOBAL: FF7 0x00b46674
unsigned char g_BattleLimitTifaTargetState = 0;
// GLOBAL: FF7 0x00b46678
short g_BattleLimitTifaTargetBonePos[3] = {0};
// GLOBAL: FF7 0x00b46680
int g_BattleLimitTifaCrossVec[3] = {0};
unsigned char g_bssPad_00b4668c[4] = {0};
// GLOBAL: FF7 0x00b46690
struct BattleLimitTifaRibbonPointBuffer0 g_BattleLimitTifaRibbonPointBuffer0 = {0};
unsigned char g_bssPad_00b46694[4] = {0};
// The control points of the two ribbons, twenty each.
// GLOBAL: FF7 0x00b46698
SVECTOR g_BattleLimitTifaRibbonPointBuffer1[2][20] = {0};
// The first path point; the ribbons' path points (sixty a ribbon) run on through the objects
// after it.
// GLOBAL: FF7 0x00b467d8
SVECTOR g_BattleLimitTifaRibbonPointBuffer2 = {0};
// GLOBAL: FF7 0x00b467e0
unsigned char g_BattleLimitTifaRibbonPointBuffer3[0x4] = {0};
unsigned char g_bssPad_00b467e4[4] = {0};
unsigned char g_bssPad_00b467e8[464] = {0};
// GLOBAL: FF7 0x00b469b8
unsigned char g_BattleLimitTifaDeferredDrawArgs[0x4] = {0};
unsigned char g_bssPad_00b469bc[4] = {0};
// GLOBAL: FF7 0x00b469c0
unsigned char g_BattleLimitTifaPendingResource[4] = {0};
unsigned char g_bssPad_00b469c4[4] = {0};
unsigned char g_bssPad_00b469c8[464] = {0};
// GLOBAL: FF7 0x00b46b98
struct BattleLimitTifaRelativeVec g_BattleLimitTifaRelativeVec = {0};
// GLOBAL: FF7 0x00b46ba0
short g_BattleLimitTifaVelocityX = 0;
// GLOBAL: FF7 0x00b46ba4
short g_BattleLimitTifaVelocityZ = 0;
// GLOBAL: FF7 0x00b46ba8
int g_BattleLimitTifaRenderStatePtr = 0;
unsigned char g_bssPad_00b46bac[4] = {0};
unsigned char g_bssPad_00b46bb0[2392] = {0};
// GLOBAL: FF7 0x00b47508
int g_BattleLimitTifaRibbonPointCount1 = 0;
#define g_BattleLimitTifaRibbonPointCounts0 (&g_BattleLimitTifaRibbonPointCount0)
#define g_BattleLimitTifaRibbonPointCounts1 (&g_BattleLimitTifaRibbonPointCount1)
// GLOBAL: FF7 0x00b4750c
int g_BattleLimitTifaRibbonPointCount3 = 0;
// GLOBAL: FF7 0x00b47510
int g_BattleLimitTifaRibbonPointCount4 = 0;
// GLOBAL: FF7 0x00b47514
struct GfxTableCursor *g_BattleLimitTifaLoadedResTable = 0;
// clang-format on

#pragma data_seg(".data$u4c_orbit")
#pragma bss_seg(".data$u4c_orbit")
#pragma data_seg(".bss$u4c_orbit_slot")
#pragma bss_seg(".bss$u4c_orbit_slot")
#pragma data_seg(".bss$u4c_orbit_flag")
#pragma bss_seg(".bss$u4c_orbit_flag")
#pragma data_seg()
#pragma bss_seg()

#pragma intrinsic(memset)
#pragma function(memset)

// When the battle scene is present and the resource table is not loaded yet, prepares a
// default-duration request with group tag zero and path limit2/tifa1, then loads resource kind 16
// from g_BattleLimitTifaResourceDefs into g_BattleLimitTifaLoadedResTable through the scene's
// model table bank.
// FUNCTION: FF7 0x004e1580
void __cdecl BattleFx_LimitLoadResTifa1(void)
{
    GfxModelTableBank *context;
    GfxResourceRequest requestBuffer;
    int kind;
    char pathBuffer[200];
    GfxResourceRequest *request;
    int defPtr;

    if (g_pBattle3dScene != 0 && g_BattleLimitTifaLoadedResTable == 0) {
        kind = 0x10;
        defPtr = (int)&g_BattleLimitTifaResourceDefs;
        context = (GfxModelTableBank *)(g_pBattle3dScene->modelTableBank);
        request = &requestBuffer;
        Gfx_InitResourceRequest(request);
        request->groupTag = 0;
        // STRING: FF7 0x0083b388
        request->resourcePath = BattleFx_BuildResourcePath("limit2/tifa1", pathBuffer);
        Gfx_LoadModelTableIfAbsent(kind, defPtr, request, &g_BattleLimitTifaLoadedResTable, context);
    }
}

/*
 * Calls BattleFx_LimitTifaInitRingPointTables with both arguments and returns zero.
 */
// FUNCTION: FF7 0x004e1610
int __cdecl Battle_LimitFx21_LimFast(int targetMask, int actorIdx)
{
    BattleFx_LimitTifaInitRingPointTables(targetMask, actorIdx);
    return 0;
}

/*
 * Calls Battle_SpawnActorEffectProgramTask with both arguments and selector 1.
 */
// FUNCTION: FF7 0x004e1627
void __cdecl Battle_MotionOpStartEffectProgram0(int targetMask, int actorIdx)
{
    Battle_SpawnActorEffectProgramTask(targetMask, actorIdx, 1);
}

/*
 * Calls Battle_SpawnActorEffectProgramTask with both arguments and selector 2.
 */
// FUNCTION: FF7 0x004e163e
void __cdecl Battle_MotionOpStartEffectProgram1(int targetMask, int actorIdx)
{
    Battle_SpawnActorEffectProgramTask(targetMask, actorIdx, 2);
}

/*
 * Calls Battle_SpawnActorEffectProgramTask with both arguments and selector 3.
 */
// FUNCTION: FF7 0x004e1655
void __cdecl Battle_MotionOpStartEffectProgram2(int targetMask, int actorIdx)
{
    Battle_SpawnActorEffectProgramTask(targetMask, actorIdx, 3);
}

/*
 * Calls Battle_SpawnActorEffectProgramTask with both arguments and selector 4.
 */
// FUNCTION: FF7 0x004e166c
void __cdecl Battle_MotionOpStartEffectProgram3(int targetMask, int actorIdx)
{
    Battle_SpawnActorEffectProgramTask(targetMask, actorIdx, 4);
}

/*
 * Calls Battle_SpawnActorEffectProgramTask with both arguments and selector 5.
 */
// FUNCTION: FF7 0x004e1683
void __cdecl Battle_MotionOpStartEffectProgram4(int targetMask, int actorIdx)
{
    Battle_SpawnActorEffectProgramTask(targetMask, actorIdx, 5);
}

/*
 * Calls Battle_SpawnActorEffectProgramTask with both arguments and selector 6.
 */
// FUNCTION: FF7 0x004e169a
void __cdecl Battle_MotionOpStartEffectProgram5(int targetMask, int actorIdx)
{
    Battle_SpawnActorEffectProgramTask(targetMask, actorIdx, 6);
}

/*
 * Calls Battle_SpawnActorEffectProgramTask with both arguments and selector 7.
 */
// FUNCTION: FF7 0x004e16b1
void __cdecl Battle_MotionOpStartEffectProgram6(int targetMask, int actorIdx)
{
    Battle_SpawnActorEffectProgramTask(targetMask, actorIdx, 7);
}

/*
 * Mechanical reset: zeroes the five counters g_BattleLimitTifaRibbonPointCount0, g_BattleLimitTifaRibbonPointCount1, g_BattleLimitTifaRibbonPointCount2,
 * g_BattleLimitTifaRibbonPointCount3 and g_BattleLimitTifaRibbonPointCount4 through a chain of assignments from a single zero, which is why
 * they read as copies of each other.
 */
// FUNCTION: FF7 0x004e16c8
void __cdecl Battle_EffectProgramResetRibbonBuffers(void)
{
    g_BattleLimitTifaRibbonPointCount0 = 0;
    g_BattleLimitTifaRibbonPointCount1 = g_BattleLimitTifaRibbonPointCount0;
    g_BattleLimitTifaRibbonPointCount2 = g_BattleLimitTifaRibbonPointCount1;
    g_BattleLimitTifaRibbonPointCount3 = g_BattleLimitTifaRibbonPointCount2;
    g_BattleLimitTifaRibbonPointCount4 = g_BattleLimitTifaRibbonPointCount3;
}

/*
 * Appends pointData to ribbon ribbonIdx's control points (g_BattleLimitTifaRibbonPointBuffer1,
 * twenty a ribbon) and increments that ribbon's count, one of the ints from
 * g_BattleLimitTifaRibbonPointCount1 on.
 */
// FUNCTION: FF7 0x004e1703
void __cdecl Battle_EffectProgramAppendRibbonControlPoint(int ribbonIdx, Vec3sPacked *pointData)
{
    g_BattleLimitTifaRibbonPointBuffer1[ribbonIdx][g_BattleLimitTifaRibbonPointCounts1[ribbonIdx]].vx = pointData->vx;
    g_BattleLimitTifaRibbonPointBuffer1[ribbonIdx][g_BattleLimitTifaRibbonPointCounts1[ribbonIdx]].vy = pointData->vy;
    g_BattleLimitTifaRibbonPointBuffer1[ribbonIdx][g_BattleLimitTifaRibbonPointCounts1[ribbonIdx]].vz = pointData->vz;
    (g_BattleLimitTifaRibbonPointCounts1[ribbonIdx])++;
}

/*
 * The same append into ribbon ribbonIdx's path points, sixty a ribbon from
 * g_BattleLimitTifaRibbonPointBuffer2 on, counted by the ints from g_BattleLimitTifaRibbonPointCount0 on.
 */
// FUNCTION: FF7 0x004e1784
void __cdecl Battle_EffectProgramAppendRibbonPathPoint(int ribbonIdx, Vec3sPacked *pointData)
{
    *(short *)((char *)&g_BattleLimitTifaRibbonPointBuffer2 + (ribbonIdx * 0x1E0 + g_BattleLimitTifaRibbonPointCounts0[ribbonIdx] * 8)) = pointData->vx;
    *(short *)((char *)&g_BattleLimitTifaRibbonPointBuffer2.vy + (ribbonIdx * 0x1E0 + g_BattleLimitTifaRibbonPointCounts0[ribbonIdx] * 8)) = pointData->vy;
    *(short *)((char *)&g_BattleLimitTifaRibbonPointBuffer2.vz + (ribbonIdx * 0x1E0 + g_BattleLimitTifaRibbonPointCounts0[ribbonIdx] * 8)) = pointData->vz;
    (g_BattleLimitTifaRibbonPointCounts0[ribbonIdx])++;
}

/*
 * If the selected path has no prior points, delegates directly to the point initializer. Otherwise
 * first appends the previous point, computes normalized center-relative old and new vectors, their
 * lengths and intervening axis/angle, and divides the angle by pt2. For more than one step,
 * decrements step count when above three, interpolates radius and appends intermediate axis-angle
 * rotated points. Finally appends and initializes the requested endpoint.
 */
// FUNCTION: FF7 0x004e1805
void __cdecl Battle_EffectProgramAppendRibbonArcPoints(int ribbonIdx, Vec3sPacked *pt0, Vec3sPacked *pt1, int pt2)
{
#pragma pack(push, 1)
    /* Locals by stack slot: see FRAME UNION in lib/codegen.h. */
    union {
        unsigned char storage[164];
        Vec3sPacked *lastPoint;
        struct { unsigned char pad_to_4[0x4]; PsxMatrix axisMatrix; };
        struct { unsigned char pad_to_2C[0x2C]; VECTOR oldVecX; };
        struct { unsigned char pad_to_3C[0x3C]; SVECTOR interpX; };
        struct { unsigned char pad_to_48[0x48]; int radiusStep; };
        struct { unsigned char pad_to_4C[0x4C]; int oldRadius; };
        struct { unsigned char pad_to_58[0x58]; VECTOR rotatedX; };
        struct { unsigned char pad_to_68[0x68]; int curRadius; };
        struct { unsigned char pad_to_6C[0x6C]; VECTOR newVecX; };
        struct { unsigned char pad_to_7C[0x7C]; VECTOR axis; };
        struct { unsigned char pad_to_90[0x90]; int stepIndex; };
        struct { unsigned char pad_to_94[0x94]; int stepCount; };
        struct { unsigned char pad_to_98[0x98]; int angle; };
    } frame;
#pragma pack(pop)

    if (g_BattleLimitTifaRibbonPointCounts1[ribbonIdx] == 0) {
        Battle_EffectProgramAppendRibbonControlPoint(ribbonIdx, pt0);
    } else {
        Battle_EffectProgramAppendRibbonPathPoint(ribbonIdx, (Vec3sPacked *)(ribbonIdx * 0xA0 + g_BattleLimitTifaRibbonPointCounts1[ribbonIdx] * 8 + (char *)&g_BattleLimitTifaRibbonPointBuffer0));
        frame.lastPoint = (Vec3sPacked *)(ribbonIdx * 0xA0 + g_BattleLimitTifaRibbonPointCounts1[ribbonIdx] * 8 + (char *)&g_BattleLimitTifaRibbonPointBuffer0);
        frame.newVecX.vx = frame.lastPoint->vx - pt1->vx;
        frame.newVecX.vy = frame.lastPoint->vy - pt1->vy;
        frame.newVecX.vz = frame.lastPoint->vz - pt1->vz;
        frame.curRadius = NormalizeVectorFixed(&frame.newVecX, &frame.newVecX);
        frame.curRadius = SqrtToInt(frame.curRadius);
        frame.oldVecX.vx = pt0->vx - pt1->vx;
        frame.oldVecX.vy = pt0->vy - pt1->vy;
        frame.oldVecX.vz = pt0->vz - pt1->vz;
        frame.oldRadius = NormalizeVectorFixed(&frame.oldVecX, &frame.oldVecX);
        frame.oldRadius = SqrtToInt(frame.oldRadius);
        frame.angle = ComputeAngleBetweenVectors(&frame.newVecX, &frame.oldVecX, &frame.axis);
        frame.stepCount = frame.angle / pt2;
        if (frame.stepCount > 1) {
            if (frame.stepCount > 3) {
                frame.stepCount--;
            }
            frame.radiusStep = (frame.oldRadius - frame.curRadius) / frame.stepCount;
            for (frame.stepIndex = 1; frame.stepIndex < frame.stepCount; frame.stepIndex++) {
                frame.curRadius += frame.radiusStep;
                Gte_BuildAxisAngleMatrix(frame.stepIndex * pt2, &frame.axisMatrix, &frame.axis);
                TransformVectorToInt32(&frame.axisMatrix, &frame.newVecX, &frame.rotatedX);
                frame.interpX.vx = (frame.curRadius * frame.rotatedX.vx >> 12) + pt1->vx;
                frame.interpX.vy = (frame.curRadius * frame.rotatedX.vy >> 12) + pt1->vy;
                frame.interpX.vz = (frame.curRadius * frame.rotatedX.vz >> 12) + pt1->vz;
                Battle_EffectProgramAppendRibbonPathPoint(ribbonIdx, (Vec3sPacked *)&frame.interpX);
            }
        }
        Battle_EffectProgramAppendRibbonPathPoint(ribbonIdx, pt0);
        Battle_EffectProgramAppendRibbonControlPoint(ribbonIdx, pt0);
    }
}

/*
 * Computes a byte gradient step as 256 divided by the active point span, then traverses
 * consecutive point pairs, installs deferred draw arguments and queries transform flags. For
 * pairs lacking flags 0x60000, installs the next resource, reads an unused ordering depth, fills
 * a 0x3A gradient primitive with success-dependent color progression and draws it. Skipped pairs
 * do not advance the color accumulator.
 */
// FUNCTION: FF7 0x004e1a4f
void __cdecl Battle_EffectProgramDrawRibbonGradientQuads(void)
{
    int unusedValue[8]; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    BattleGpuGradientQuad *prim;
    int reservedSlots; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    int capFlags;
    int elemCount[9];
    int colorAccum;
    int colorIncr;
    int pairIndex;
    int unused; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */

    colorIncr = 0x100 / (g_BattleLimitTifaRibbonPointCount0 - g_BattleLimitTifaRibbonPointCount4);
    prim = (BattleGpuGradientQuad *)Gfx_GetPsxPacketScratchPtr();
    colorAccum = 0;
    for (pairIndex = g_BattleLimitTifaRibbonPointCount4; pairIndex < g_BattleLimitTifaRibbonPointCount0 - 1; pairIndex++) {
        StoreDeferredDrawArgs(pairIndex * 8 + (char *)&g_BattleLimitTifaRibbonPointBuffer2, pairIndex * 8 + (char *)&g_BattleLimitTifaRibbonPointBuffer3, pairIndex * 8 + (char *)&g_BattleLimitTifaDeferredDrawArgs);
        ApplyDeferredDrawArgs();
        Gfx_PsxStoreClearFlag(&capFlags);
        if ((capFlags & 0x60000) == 0) {
            SetPendingResourceHandle((GfxPsxShortVertexSlot *)(pairIndex * 8 + (char *)&g_BattleLimitTifaPendingResource));
            ApplyPendingResourceHandle();
            Gfx_ReadTransformOrderingDepth2(elemCount);
            prim->command = 0x3A;
            prim->tag = 0x8000000;
            prim->vertex0Red = colorAccum;
            prim->vertex2Red = 0;
            prim->vertex1Red = colorAccum + colorIncr;
            prim->vertex3Red = 0;
            prim->vertex0Green = colorAccum;
            prim->vertex2Green = 0;
            prim->vertex1Green = colorAccum + colorIncr;
            prim->vertex3Green = 0;
            prim->vertex0Blue = colorAccum;
            prim->vertex2Blue = colorAccum;
            prim->vertex1Blue = colorAccum + colorIncr;
            prim->vertex3Blue = colorAccum + colorIncr;
            colorAccum += colorIncr;
            prim->command |= 2;
            Gfx_DrawPsxPrimitive(prim);
        }
    }
}

/*
 * Initialises the Tifa limit effect: points both g_BattleLimitTifaActiveRibbonHead and g_pBattleLimitTifaParticlePool at the buffer
 * &g_BattleLimitTifaRenderStatePtr, takes two draw lists from Gfx_GetPsxPacketScratchPtr into g_BattleLimitTifaDrawListHandle1 and g_BattleLimitTifaDrawListHandle2,
 * loads the resources with BattleFx_LimitLoadResTifa1, then builds three point tables with
 * BattleFx_LimitTifaFillRingPointBuffer(8, 256), BattleFx_LimitTifaFillRingPointsIntoBuffer(32, 512, &g_BattleLimitTifaRingPointsBuffer2) and BattleFx_LimitTifaFillRingPointsIntoBuffer(32, 384,
 * &g_BattleLimitTifaRingPointsBuffer1).
 */
// FUNCTION: FF7 0x004e1bbc
void __cdecl BattleFx_LimitTifaInitRingPointTables(int targetMask, int actorIdx)
{
    g_BattleLimitTifaActiveRibbonHead = (int)&g_BattleLimitTifaRenderStatePtr;
    g_pBattleLimitTifaParticlePool = (struct BattleFxRibbonParticle *)g_BattleLimitTifaActiveRibbonHead;
    g_BattleLimitTifaDrawListHandle1 = Gfx_GetPsxPacketScratchPtr();
    g_BattleLimitTifaDrawListHandle2 = Gfx_GetPsxPacketScratchPtr();
    BattleFx_LimitLoadResTifa1();
    BattleFx_LimitTifaFillRingPointBuffer(8, 256);
    BattleFx_LimitTifaFillRingPointsIntoBuffer(32, 512, (struct BattleLimitTifaRingPoint *)&g_BattleLimitTifaRingPointsBuffer2);
    BattleFx_LimitTifaFillRingPointsIntoBuffer(32, 384, (struct BattleLimitTifaRingPoint *)&g_BattleLimitTifaRingPointsBuffer1);
}

/*
 * Fills a ring of count points of the given radius into g_BattleLimitTifaRingPointsBuffer3: for
 * each i it stores x = radius * CosFixed(step * i) >> 12, y = radius * SinFixed(step * i) >> 12
 * and a zero z, where step is 0x1000 / count and 0x1000 is a full turn in the game's angle
 * units (the >> 12 undoes the 4096-unit fixed point of the sine table).
 */
// FUNCTION: FF7 0x004e1c25
void __cdecl BattleFx_LimitTifaFillRingPointBuffer(int count, int radius)
{
    int pointIndex;
    int angleStep;

    angleStep = 0x1000 / count;
    for (pointIndex = 0; pointIndex < count; pointIndex++) {
        g_BattleLimitTifaRingPointsBuffer3[pointIndex].x = radius * CosFixed(angleStep * pointIndex) >> 12;
        g_BattleLimitTifaRingPointsBuffer3[pointIndex].y = radius * SinFixed(angleStep * pointIndex) >> 12;
        g_BattleLimitTifaRingPointsBuffer3[pointIndex].z = 0;
    }
}

/*
 * Divides a fixed-point full turn by count and writes count radius-radius cosine/sine coordinate
 * triples into eight-byte output records with Z zero; the source has no zero-count guard.
 */
// FUNCTION: FF7 0x004e1cac
void __cdecl BattleFx_LimitTifaFillRingPointsIntoBuffer(int count, int radius, BattleLimitTifaRingPoint *buffer)
{
    int pointIndex;
    int angleStep;

    angleStep = 0x1000 / count;
    for (pointIndex = 0; pointIndex < count; pointIndex++) {
        buffer[pointIndex].x = radius * CosFixed(angleStep * pointIndex) >> 12;
        buffer[pointIndex].y = radius * SinFixed(angleStep * pointIndex) >> 12;
        buffer[pointIndex].z = 0;
    }
}

/*
 * Selects and allocates one of seven actor-effect program callbacks for buffer values 1 through 7;
 * program 7 also sets a shared flag. Stores the first actor in count mask, program number and zero
 * in the slot, then updates global mask, radius and reset state. Case zero and unsupported values
 * leave the slot pointer uninitialized yet still write through it.
 */
// FUNCTION: FF7 0x004e1d32
void __cdecl Battle_SpawnActorEffectProgramTask(int targetMask, int actorIdx, int programIdx)
{
    BattleEffectProgramSlot *slot;

    switch (programIdx) {
    case BATTLE_EFFECT_PROGRAM_NONE:
        break;
    case BATTLE_EFFECT_PROGRAM_BEAT_RUSH:
        slot = (BattleEffectProgramSlot *)BATTLE_NEW_TASK_SLOT(Battle_EffectProgram1Step);
        break;
    case BATTLE_EFFECT_PROGRAM_SOMERSAULT:
        slot = (BattleEffectProgramSlot *)BATTLE_NEW_TASK_SLOT(Battle_EffectProgram2Step);
        break;
    case BATTLE_EFFECT_PROGRAM_WATERKICK:
        slot = (BattleEffectProgramSlot *)BATTLE_NEW_TASK_SLOT(Battle_EffectProgram3Step);
        break;
    case BATTLE_EFFECT_PROGRAM_METEODRIVE:
        slot = (BattleEffectProgramSlot *)BATTLE_NEW_TASK_SLOT(Battle_EffectProgram4Step);
        break;
    case BATTLE_EFFECT_PROGRAM_DOLPHIN_BLOW:
        slot = (BattleEffectProgramSlot *)BATTLE_NEW_TASK_SLOT(Battle_EffectProgram5Step);
        break;
    case BATTLE_EFFECT_PROGRAM_METEOR_STRIKE:
        slot = (BattleEffectProgramSlot *)BATTLE_NEW_TASK_SLOT(Battle_EffectProgram6Step);
        break;
    case BATTLE_EFFECT_PROGRAM_FINAL_HEAVEN:
        slot = (BattleEffectProgramSlot *)BATTLE_NEW_TASK_SLOT(Battle_EffectProgram7Step);
        g_BattleScriptEffectFlag = 1;
    }
    slot->targetActor = Battle_FirstActorInMask(targetMask);
    slot->programIndex = programIdx;
    slot->clearedState = 0;
    g_BattleLimitTifaTargetMask = targetMask;
    g_BattleLimitTifaActorIdx = actorIdx;
    g_BattleLimitTifaRibbonNextSlot = 0;
}

/*
 * Returns when paused. At ages 5, 9 and 12 spawns a randomized attached effect with age-dependent
 * scale and sound; ages 5 and 12 also spawn an actor scale ramp, and age 12 dispatches a typed
 * actor record. Ages 1 and 7 allocate a trail callback and initialize three consecutive ring
 * records, wrapping the global ring cursor at 8 after each initialization. The callback records
 * only the starting ring index, so subsequent consumers may address adjacent records without
 * wrapping. Retires at age at least 20, then increments age.
 */
// FUNCTION: FF7 0x004e1e98
void __cdecl Battle_EffectProgram1Step(void)
{
    int baseScale;
    BattleEffectProgram1Data *blockPointer;
    BattleFxProgram1Slot *curSlot;
    BattleFxRibbonStep *spawnedStepPtr;
    int padLocal; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    int jitterScale;

    if (g_BattleIsPaused != 0) {
        return;
    }
    curSlot = (BattleFxProgram1Slot *)BATTLE_CURRENT_TASK_SLOT;
    blockPointer = (BattleEffectProgram1Data *)Gfx_GetPsxScratchpadPtr(0);
    if (curSlot->step == 5 || (curSlot->step == 9 || curSlot->step == 12)) {
        spawnedStepPtr = (BattleFxRibbonStep *)BATTLE_NEW_TASK_SLOT(Battle_EffectProgramAnimatedSpriteEntry0Task);
        blockPointer->offsetX = 0;
        blockPointer->offsetY = 0;
        blockPointer->offsetZ = 0xFED4;
        Battle_ComputeAttachPointCameraOffset(g_BattleLimitTifaActorIdx, 0x20, (short *)((int)blockPointer + 0x34), (short *)((int)spawnedStepPtr + 4));
        spawnedStepPtr->posX += (short)(rand() % 100 - 50);
        spawnedStepPtr->posY += (short)(rand() % 100 - 50);
        spawnedStepPtr->posZ += (short)(rand() % 100 - 50);
        baseScale = 0x1400;
        if (curSlot->step == 12) {
            jitterScale = rand() % 0x600 + 0x1000;
        } else {
            jitterScale = rand() % 0x800 + 0xA00;
        }
        spawnedStepPtr->scale = baseScale * jitterScale >> 12;
        spawnedStepPtr->segmentCount = 2;
        Battle_DispatchSfxOpcodeDirect(SOUND_SFX_PLAY_1, Battle_ComputeScreenPanFromPosition(&spawnedStepPtr->posX), 0x15B);
    }
    if (curSlot->step == 1) {
        spawnedStepPtr = (BattleFxRibbonStep *)BATTLE_NEW_TASK_SLOT(Battle_EffectProgramTrailTask);
        spawnedStepPtr->segmentCount = *(short *)&g_BattleLimitTifaRibbonNextSlot;
        spawnedStepPtr->sideCount = 4;
        g_BattleLimitTifaRibbonInstances[g_BattleLimitTifaRibbonNextSlot].lifetime = 0;
        g_BattleLimitTifaRibbonInstances[g_BattleLimitTifaRibbonNextSlot].head = 0;
        g_BattleLimitTifaRibbonInstances[g_BattleLimitTifaRibbonNextSlot].sampleSlot = 0;
        g_BattleLimitTifaRibbonInstances[g_BattleLimitTifaRibbonNextSlot].sampleCount = 5;
        g_BattleLimitTifaRibbonNextSlot++;
        if (g_BattleLimitTifaRibbonNextSlot >= 8) {
            g_BattleLimitTifaRibbonNextSlot = 0;
        }
        g_BattleLimitTifaRibbonInstances[g_BattleLimitTifaRibbonNextSlot].lifetime = 0;
        g_BattleLimitTifaRibbonInstances[g_BattleLimitTifaRibbonNextSlot].head = 0;
        g_BattleLimitTifaRibbonInstances[g_BattleLimitTifaRibbonNextSlot].sampleSlot = 0;
        g_BattleLimitTifaRibbonInstances[g_BattleLimitTifaRibbonNextSlot].sampleCount = 5;
        g_BattleLimitTifaRibbonNextSlot++;
        if (g_BattleLimitTifaRibbonNextSlot >= 8) {
            g_BattleLimitTifaRibbonNextSlot = 0;
        }
        g_BattleLimitTifaRibbonInstances[g_BattleLimitTifaRibbonNextSlot].lifetime = 0;
        g_BattleLimitTifaRibbonInstances[g_BattleLimitTifaRibbonNextSlot].head = 0;
        g_BattleLimitTifaRibbonInstances[g_BattleLimitTifaRibbonNextSlot].sampleSlot = 0;
        g_BattleLimitTifaRibbonInstances[g_BattleLimitTifaRibbonNextSlot].sampleCount = 5;
        g_BattleLimitTifaRibbonNextSlot++;
        if (g_BattleLimitTifaRibbonNextSlot >= 8) {
            g_BattleLimitTifaRibbonNextSlot = 0;
        }
    }
    if (curSlot->step == 7) {
        spawnedStepPtr = (BattleFxRibbonStep *)BATTLE_NEW_TASK_SLOT(Battle_EffectProgramTrailTask);
        spawnedStepPtr->segmentCount = *(short *)&g_BattleLimitTifaRibbonNextSlot;
        spawnedStepPtr->sideCount = 6;
        g_BattleLimitTifaRibbonInstances[g_BattleLimitTifaRibbonNextSlot].lifetime = 0;
        g_BattleLimitTifaRibbonInstances[g_BattleLimitTifaRibbonNextSlot].head = 0;
        g_BattleLimitTifaRibbonInstances[g_BattleLimitTifaRibbonNextSlot].sampleSlot = 0;
        g_BattleLimitTifaRibbonInstances[g_BattleLimitTifaRibbonNextSlot].sampleCount = 7;
        g_BattleLimitTifaRibbonNextSlot++;
        if (g_BattleLimitTifaRibbonNextSlot >= 8) {
            g_BattleLimitTifaRibbonNextSlot = 0;
        }
        g_BattleLimitTifaRibbonInstances[g_BattleLimitTifaRibbonNextSlot].lifetime = 0;
        g_BattleLimitTifaRibbonInstances[g_BattleLimitTifaRibbonNextSlot].head = 0;
        g_BattleLimitTifaRibbonInstances[g_BattleLimitTifaRibbonNextSlot].sampleSlot = 0;
        g_BattleLimitTifaRibbonInstances[g_BattleLimitTifaRibbonNextSlot].sampleCount = 7;
        g_BattleLimitTifaRibbonNextSlot++;
        if (g_BattleLimitTifaRibbonNextSlot >= 8) {
            g_BattleLimitTifaRibbonNextSlot = 0;
        }
        g_BattleLimitTifaRibbonInstances[g_BattleLimitTifaRibbonNextSlot].lifetime = 0;
        g_BattleLimitTifaRibbonInstances[g_BattleLimitTifaRibbonNextSlot].head = 0;
        g_BattleLimitTifaRibbonInstances[g_BattleLimitTifaRibbonNextSlot].sampleSlot = 0;
        g_BattleLimitTifaRibbonInstances[g_BattleLimitTifaRibbonNextSlot].sampleCount = 7;
        g_BattleLimitTifaRibbonNextSlot++;
        if (g_BattleLimitTifaRibbonNextSlot >= 8) {
            g_BattleLimitTifaRibbonNextSlot = 0;
        }
    }
    if (curSlot->step == 5 || curSlot->step == 12) {
        Battle_SpawnActorScaleRampTask(g_BattleLimitTifaActorIdx);
    }
    if (curSlot->step == 12) {
        Battle_PostActorHitOrHurtMessage(curSlot->recordType);
    }
    if (curSlot->step >= 20) {
        curSlot->ownerSlot = BATTLE_TASK_FREE;
    }
    (curSlot->step)++;
}

/*
 * Obtains the selected actor attachment matrix, subtracts global translation from its position and
 * rotates that difference through the transposed global matrix. Composes the transposed global and
 * attachment matrices, transforms pOffset through the result into pOut and adds the rotated
 * difference to its three shorts.
 */
// FUNCTION: FF7 0x004e23f1
void __cdecl Battle_ComputeAttachPointCameraOffset(int actorIdx, int attachBone, short *pOffset, short *pOut)
{
    struct {
        PsxMatrix combined;
        char pad0[2];
        short direction[4];
        PsxMatrix transpose;
        char pad1[2];
        PsxMatrix attach;
        char pad2[2];
    } frame; /* Stack frame layout: see FRAME UNION in lib/codegen.h. */

    Battle3d_GetActorAttachMatrix(actorIdx, attachBone, (PsxMatrix *)&frame.attach);
    frame.direction[0] = frame.attach.t[0] - (g_BattleCameraTransform.translation[0]);
    frame.direction[1] = frame.attach.t[1] - (g_BattleCameraTransform.translation[1]);
    frame.direction[2] = frame.attach.t[2] - (g_BattleCameraTransform.translation[2]);
    TransposeMatrix(g_BattleCameraTransform.matrix, &frame.transpose);
    TransformVectorToInt16(&frame.transpose, (void *)frame.direction, frame.direction);
    ConcatMatrixPreservingTranslation(&frame.transpose, &frame.attach, &frame.combined);
    TransformVectorToInt16(&frame.combined, (void *)pOffset, pOut);
    pOut[0] += frame.direction[0];
    pOut[1] += frame.direction[1];
    pOut[2] += frame.direction[2];
}

/*
 * Per-frame tick of an effect sprite on the current task slot. Fills g_BattleLimitTifaParamVector1
 * (table entry and resource) from key 0 of g_BattleLimitTifaLoadedResTable, sets its frameIndex to
 * the slot's frameIndex with bit 0x8000 forced on and its scale to the slot's spriteScale shifted
 * left 6, installs the billboard matrix at the slot's position with the slot's scale and third
 * argument -(scale >> 3), and chains the draw through BattleFx_SubmitSpriteDraw into
 * g_BattleLimitTifaDrawListHandle2. It frees the slot once the counter reaches 7, and advances the
 * counter only while g_BattleIsPaused is zero.
 */
// FUNCTION: FF7 0x004e24b7
void __cdecl Battle_EffectProgramAnimatedSpriteEntry0Task(void)
{
    BattleFxProgramSpriteSlotA *task;

    task = (BattleFxProgramSpriteSlotA *)BATTLE_CURRENT_TASK_SLOT;
    (g_BattleLimitTifaParamVector1.tableEntry) = Gfx_ModelTableGetLoadedRecord(0, g_BattleLimitTifaLoadedResTable);
    g_BattleLimitTifaParamVector1.resource = Gfx_ModelTableGetSpriteObject(0, g_BattleLimitTifaLoadedResTable);
    g_BattleLimitTifaParamVector1.frameIndex = task->frameIndex | 0x8000;
    g_BattleLimitTifaParamVector1.scale = task->spriteScale << 6;
    BattleFx_InstallBillboardMatrix(&task->posX, (short)task->scale, -(task->scale >> 3));
    g_BattleLimitTifaDrawListHandle2 = BattleFx_SubmitSpriteDraw(&g_BattleLimitTifaParamVector1, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleLimitTifaDrawListHandle2);
    if (task->frameIndex >= 7) {
        task->ownerSlot = BATTLE_TASK_FREE;
    }
    if (g_BattleIsPaused != 0) {
        return;
    }
    (task->frameIndex)++;
}

/*
 * Uses three adjacent trail ring records and buffers from the stored starting index. While
 * unpaused and before the duration, computes three attachment offsets and appends trail points;
 * the first attachment result is written to attachOut but the first appended buffer is not filled
 * from it, and the second and third buffer writes use the first record index. Age zero advances to
 * one even while paused and emits nothing. Later calls install transforms and colors and draw
 * consecutive trail sections from ring pointers, copying prior transformed points between
 * sections. Drawing precedes the pause return. After duration, advances all three heads, reduces
 * counts, wraps all heads together based only on the first record, and retires when its count
 * reaches zero; then increments age.
 */
// FUNCTION: FF7 0x004e259a
void __cdecl Battle_EffectProgramTrailTask(void)
{
    int trackAddressB;
    int headIndex;
    int nextIndex;
    BattleLimitTifaRibbon *pSecondRibbon;
    int unusedWord; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    int attachOut[2];
    BattleFxTifaRibbonTrail *task;
    int sectionTotal;
    BattleLimitTifaRibbon *firstRibbonPtr;
    BattleLimitTifaRibbon *ribbonC;
    int stackWords; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    int trackEnd;
    BattleFxTrailState *state;
    int currSectionIdx;
    int trackA;

    task = (BattleFxTifaRibbonTrail *)BATTLE_CURRENT_TASK_SLOT;
    state = (BattleFxTrailState *)Gfx_GetPsxScratchpadPtr(0);
    firstRibbonPtr = &g_BattleLimitTifaRibbonInstances[task->ribbonIndex];
    pSecondRibbon = &g_BattleLimitTifaRibbonInstances[task->ribbonIndex + 1];
    ribbonC = &g_BattleLimitTifaRibbonInstances[task->ribbonIndex + 2];
    trackA = task->ribbonIndex * 0x180 + (int)&g_BattleLimitTifaParticleTracks;
    trackAddressB = (task->ribbonIndex + 1) * 0x180 + (int)&g_BattleLimitTifaParticleTracks;
    trackEnd = (task->ribbonIndex + 2) * 0x180 + (int)&g_BattleLimitTifaParticleTracks;
    if (g_BattleIsPaused == 0 && task->frame < task->duration) {
        state->velocityX = 0xFF56;
        state->velocityY = 0;
        state->velocityZ = 0xFFB0;
        Battle_ComputeAttachPointCameraOffset(g_BattleLimitTifaActorIdx, 0x20, (short *)&state->velocityX, (short *)attachOut);
        Battle_EffectProgramPushTrailRingEntry(firstRibbonPtr, trackA + firstRibbonPtr->sampleSlot * 8);
        state->velocityX = 0xFF92;
        state->velocityY = 0xFF88;
        state->velocityZ = 0xFFB0;
        Battle_ComputeAttachPointCameraOffset(g_BattleLimitTifaActorIdx, 0x20, (short *)&state->velocityX, (short *)(trackAddressB + firstRibbonPtr->sampleSlot * 8));
        Battle_EffectProgramPushTrailRingEntry(pSecondRibbon, trackAddressB + pSecondRibbon->sampleSlot * 8);
        state->velocityX = 0xFF92;
        state->velocityY = 120;
        state->velocityZ = 0xFFB0;
        Battle_ComputeAttachPointCameraOffset(g_BattleLimitTifaActorIdx, 0x20, (short *)&state->velocityX, (short *)(trackEnd + firstRibbonPtr->sampleSlot * 8));
        Battle_EffectProgramPushTrailRingEntry(ribbonC, trackEnd + ribbonC->sampleSlot * 8);
    }
    if (task->frame == 0) {
        (task->frame)++;
    } else {
        SetRotMatrix((void *)g_BattleCameraTransform.matrix);
        SetTransMatrix(g_BattleCameraTransform.matrix);
        RefreshGlobalTransformState();
        state->headBlendColor = 0x201010;
        state->headColor = 0x60000;
        state->headSourceColor = 0x60000;
        state->tailBlendColor = 0x785858;
        state->tailColor = 0x280202;
        state->tailSourceColor = 0x280202;
        headIndex = firstRibbonPtr->head;
        sectionTotal = firstRibbonPtr->lifetime - 1;
        Battle_EffectProgramProjectTrailSectionPoints(state, pSecondRibbon->samples[headIndex], ribbonC->samples[headIndex], firstRibbonPtr->samples[headIndex]);
        for (currSectionIdx = 1; currSectionIdx <= sectionTotal; headIndex++, currSectionIdx++) {
            if (headIndex >= firstRibbonPtr->sampleCount) {
                headIndex = 0;
            }
            nextIndex = headIndex + 1;
            if (nextIndex >= firstRibbonPtr->sampleCount) {
                nextIndex = 0;
            }
            state->prevX = state->posX;
            state->prevY = state->posY;
            state->prevZ = state->posZ;
            state->prevVertexA = state->vertexA;
            state->prevVertexB = state->vertexB;
            state->prevVertexC = state->vertexC;
            state->previousSection = state->currentSection;
            state->prevHeadColor = state->headColor;
            state->prevTailColor = state->tailColor;
            Battle_EffectProgramProjectTrailSectionPoints(state, pSecondRibbon->samples[nextIndex], ribbonC->samples[nextIndex], firstRibbonPtr->samples[nextIndex]);
            Battle_EffectProgramDrawTrailSectionQuads(state, currSectionIdx, sectionTotal);
        }
        if (g_BattleIsPaused != 0) {
            return;
        }
        if (task->frame >= task->duration) {
            (firstRibbonPtr->head)++;
            (pSecondRibbon->head)++;
            (ribbonC->head)++;
            (firstRibbonPtr->lifetime)--;
            (pSecondRibbon->lifetime)--;
            (ribbonC->lifetime)--;
            if (firstRibbonPtr->head >= firstRibbonPtr->sampleCount) {
                ribbonC->head = 0;
                pSecondRibbon->head = 0;
                firstRibbonPtr->head = 0;
            }
            if (firstRibbonPtr->lifetime == 0) {
                task->ownerSlot = BATTLE_TASK_FREE;
            }
        }
        (task->frame)++;
    }
}

/*
 * Computes an integer shading fraction as 4096 divided by totalSections times sectionIdx, shades two current
 * endpoint colors, and combines them with two prior endpoint colors. Draws two 0x3A gradient
 * primitives using two overlapping sets of four transformed point slots, then records the
 * render-state pointer globally. A calculated average depth is unused.
 */
// FUNCTION: FF7 0x004e2a81
void __cdecl Battle_EffectProgramDrawTrailSectionQuads(BattleFxTrailState *context, int sectionIdx, int totalSections)
{
    int headColorVal;
    int tailShade;
    BattleFxRibbonColor *ribbonColor;
    BattleEffectTrailQuad *quadPtr;
    int oldHead;
    int oldTail;
    int unused; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    int shadeFraction;
    int avgDepth;

    shadeFraction = 0x1000 / totalSections * sectionIdx;
    ribbonColor = (BattleFxRibbonColor *)&context->headBlendColor;
    SetDrawColorRGB(ribbonColor->colorR, ribbonColor->colorG, ribbonColor->colorB);
    Gfx_ShadePsxVertexColor((CVECTOR *)&context->headSourceColor, shadeFraction, (CVECTOR *)&context->headColor);
    headColorVal = context->headColor;
    oldHead = context->prevHeadColor;
    ribbonColor = (BattleFxRibbonColor *)&context->tailBlendColor;
    SetDrawColorRGB(ribbonColor->colorR, ribbonColor->colorG, ribbonColor->colorB);
    Gfx_ShadePsxVertexColor((CVECTOR *)&context->tailSourceColor, shadeFraction, (CVECTOR *)&context->tailColor);
    tailShade = context->tailColor;
    oldTail = context->prevTailColor;
    quadPtr = (BattleEffectTrailQuad *)Gfx_GetPsxPacketScratchPtr();
    avgDepth = context->currentSection + context->previousSection >> 1 >> 2;
    quadPtr->cornerA = headColorVal;
    quadPtr->cornerB = tailShade;
    quadPtr->cornerC = oldHead;
    quadPtr->cornerD = oldTail;
    quadPtr->tag = quadPtr->tag & 0xFFFFFF | 0x8000000;
    quadPtr->code = 0x3A;
    Gfx_SetVertexSlotClipRect(0, (struct GfxHomogeneousVec4 *)&context->vertexA);
    Gfx_SetVertexSlotClipRect(1, (struct GfxHomogeneousVec4 *)&context->vertexC);
    Gfx_SetVertexSlotClipRect(2, (struct GfxHomogeneousVec4 *)&context->prevVertexA);
    Gfx_SetVertexSlotClipRect(3, (struct GfxHomogeneousVec4 *)&context->prevVertexC);
    Gfx_DrawPsxPrimitive(quadPtr);
    quadPtr->cornerA = tailShade;
    quadPtr->cornerB = headColorVal;
    quadPtr->cornerC = oldTail;
    quadPtr->cornerD = oldHead;
    quadPtr->tag = quadPtr->tag & 0xFFFFFF | 0x8000000;
    quadPtr->code = 0x3A;
    Gfx_SetVertexSlotClipRect(0, (struct GfxHomogeneousVec4 *)&context->vertexC);
    Gfx_SetVertexSlotClipRect(1, (struct GfxHomogeneousVec4 *)&context->vertexB);
    Gfx_SetVertexSlotClipRect(2, (struct GfxHomogeneousVec4 *)&context->prevVertexC);
    Gfx_SetVertexSlotClipRect(3, (struct GfxHomogeneousVec4 *)&context->prevVertexB);
    Gfx_DrawPsxPrimitive(quadPtr);
    g_BattleLimitTifaDrawListHandle2 = (int)quadPtr;
}

// Draw helper for a trail's section points. It passes pt0, pt1 and pt2 to StoreDeferredDrawArgs and
// commits them with ApplyDeferredDrawArgs. It then reads vertex slots 0, 1 and 2 into
// context->vertexA, vertexB and vertexC with Gfx_ReadVertexSlotVector, and finishes with
// Gfx_ReadTransformOrderingDepth into context->currentSection.
// FUNCTION: FF7 0x004e2cbe
void __cdecl Battle_EffectProgramProjectTrailSectionPoints(BattleFxTrailState *context, int pt0, int pt1, int pt2)
{
    StoreDeferredDrawArgs((void *)pt0, (void *)pt1, (void *)pt2);
    ApplyDeferredDrawArgs();
    Gfx_ReadVertexSlotVector(0, (struct GfxHomogeneousVec4 *)&context->vertexA);
    Gfx_ReadVertexSlotVector(1, (struct GfxHomogeneousVec4 *)&context->vertexB);
    Gfx_ReadVertexSlotVector(2, (struct GfxHomogeneousVec4 *)&context->vertexC);
    Gfx_ReadTransformOrderingDepth(&context->currentSection);
}

// Pushes pointData into the trail ring buffer. The previous lastSample moves into prevSample, and
// the current sampleSlot becomes lastSample, the samples[] slot pointData is stored in. The write slot then advances and wraps to 0 at sampleCount, and the count in lifetime is
// incremented and saturates at sampleCount. When the write slot catches head, head advances with a
// wrap and lifetime drops by one, discarding the oldest entry. sampleSlot, head, lifetime and
// sampleCount are all written back on exit.
// FUNCTION: FF7 0x004e2d26
void __cdecl Battle_EffectProgramPushTrailRingEntry(BattleLimitTifaRibbon *ringRecord, int pointData)
{
    int writeSlot;
    int count;
    int headIndex;
    int capacity;

    ringRecord->prevSample = ringRecord->lastSample;
    ringRecord->lastSample = ringRecord->sampleSlot;
    writeSlot = ringRecord->lastSample;
    headIndex = ringRecord->head;
    count = ringRecord->lifetime;
    capacity = ringRecord->sampleCount;
    ringRecord->samples[writeSlot] = pointData;
    writeSlot++;
    count++;
    if (writeSlot >= capacity) {
        writeSlot = 0;
    }
    if (count >= capacity) {
        count = capacity;
    }
    if (writeSlot == headIndex) {
        headIndex++;
        count--;
        if (headIndex >= capacity) {
            headIndex = 0;
        }
    }
    ringRecord->sampleSlot = writeSlot;
    ringRecord->head = headIndex;
    ringRecord->lifetime = count;
    ringRecord->sampleCount = capacity;
}

/*
 * Returns when paused and dispatches timed actor-effect events. Age 11 spawns a six-step trail
 * callback and resets its shared state. Age 12 obtains an actor bone, raises its Y to an
 * attachment point if needed, spawns a randomized attached effect and two sounds, and separately
 * starts a particle controller after clearing 100 particle slots. Ages 12 and 13 each allocate
 * eight effects with random normalized directions, radii and rotated perpendicular vectors. Age 13
 * dispatches a typed actor record; age 14 spawns a position effect and an actor scale ramp.
 * Retires at age at least 28, then increments age. Vector/matrix helpers use adjacent scalar
 * locals as reconstructed multi-field storage.
 */
// FUNCTION: FF7 0x004e2df3
void __cdecl Battle_EffectProgram2Step(void)
{
    int stepIdx;
    BattleEffectProgram2Chunk *chunkPointer;
    int padGap; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    BattleEffectRotatingTriangle *pTriangle;
    int unusedEntry[2]; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    VECTOR rotatedX;
    int angle;
    VECTOR axisX;
    BattleFxProgram2Effect *pG;
    int panVal;
    PsxMatrix axisMatrix;
    BattleFxProgram2Particle *pParticleRecord;

    if (g_BattleIsPaused != 0) {
        return;
    }
    pG = (BattleFxProgram2Effect *)BATTLE_CURRENT_TASK_SLOT;
    chunkPointer = (BattleEffectProgram2Chunk *)Gfx_GetPsxScratchpadPtr(0);
    if (pG->step == 12) {
        Battle_GetBoneWorldPos(pG->actorIndex, g_BattleActorRecords[pG->actorIndex].targetBone, (short *)&pG->posX);
        pParticleRecord = (BattleFxProgram2Particle *)BATTLE_NEW_TASK_SLOT(Battle_EffectProgramAnimatedSpriteEntry0Task);
        chunkPointer->offsetX = 0;
        chunkPointer->offsetY = 0;
        chunkPointer->offsetZ = 0;
        Battle_ComputeAttachPointCameraOffset(g_BattleLimitTifaActorIdx, 0x17, (short *)((int)chunkPointer + 0x34), (short *)((int)chunkPointer + 0x3C));
        if (pG->peakValue < chunkPointer->peakValue) {
            pG->peakValue = chunkPointer->peakValue;
        }
        pParticleRecord->pos = pG->pos;
        pParticleRecord->posX += (short)(rand() % 100 - 50);
        pParticleRecord->posY += (short)(rand() % 100 - 50);
        pParticleRecord->posZ += (short)(rand() % 100 - 50);
        stepIdx = 5120;
        angle = rand() % 0x800 + 0x1000;
        pParticleRecord->scale = stepIdx * angle >> 12;
        pParticleRecord->mode = 1;
        panVal = Battle_ComputeScreenPanFromPosition(&pG->posX);
        Battle_DispatchSfxOpcodeDirect(SOUND_SFX_PLAY_CH1, panVal, 0x125);
        Battle_DispatchSfxOpcodeDirect(SOUND_SFX_PLAY_CH2, panVal, 0xE7);
    }
    if (pG->step == 12) {
        pParticleRecord = (BattleFxProgram2Particle *)BATTLE_NEW_TASK_SLOT(Battle_EffectProgramParticleEmitterTask);
        pParticleRecord->pos = pG->pos;
        pParticleRecord->scale = 0x32;
        pParticleRecord->speed = 140;
        pParticleRecord->startFrame = 3;
        pParticleRecord->emitCount = 20;
        pParticleRecord->mode = 8;
        pParticleRecord->phase = 5;
        for (stepIdx = 0; stepIdx < 100; stepIdx++) {
            g_pBattleLimitTifaParticlePool[stepIdx].active = 0;
        }
    }
    if (pG->step >= 12 && pG->step <= 13) {
        g_BattleLimitTifaTargetCentroidPair.pair = pG->pos;
        for (stepIdx = 0; stepIdx < 8; stepIdx++) {
            pTriangle = (BattleEffectRotatingTriangle *)BATTLE_NEW_TASK_SLOT(Battle_EffectProgramRandomRotatingTriangleTask);
            pTriangle->lifetime = 3;
            pTriangle->driftEnabled = 0;
            axisX.vx = rand() % 4096 - 2048;
            axisX.vy = rand() % 4096 - 2048;
            axisX.vz = rand() % 4096 - 2048;
            NormalizeVectorFixed(&axisX, &axisX);
            pTriangle->axisX = axisX.vx;
            pTriangle->yComp = axisX.vy;
            pTriangle->dirZ = axisX.vz;
            pTriangle->size = rand() % 32 + 16;
            pTriangle->counterReload = rand() % 100 + 400;
            pTriangle->counter = pTriangle->counterReload;
            pTriangle->counterBReload = rand() % 200 + 900;
            pTriangle->counterB = pTriangle->counterBReload;
            rotatedX.vx = -axisX.vy - axisX.vz;
            rotatedX.vy = axisX.vx - axisX.vz;
            rotatedX.vz = axisX.vx + axisX.vy;
            NormalizeVectorFixed(&rotatedX, &rotatedX);
            angle = rand() % 0x1000;
            Gte_BuildAxisAngleMatrix(angle, &axisMatrix, &axisX);
            TransformVectorToInt32(&axisMatrix, &rotatedX, &rotatedX);
            pTriangle->rotatedX = rotatedX.vx;
            pTriangle->rotatedY = rotatedX.vy;
            pTriangle->vectorZ = rotatedX.vz;
        }
    }
    if (pG->step == 14) {
        pParticleRecord = (BattleFxProgram2Particle *)BATTLE_NEW_TASK_SLOT(Battle_EffectProgramTableScaledBillboardModelTask);
        pParticleRecord->pos = pG->pos;
        pParticleRecord->scale = 0x1000 /* 1.0 */;
    }
    if (pG->step == 11) {
        pParticleRecord = (BattleFxProgram2Particle *)BATTLE_NEW_TASK_SLOT(Battle_EffectProgram2RibbonTask);
        pParticleRecord->phase = 6;
        Battle_EffectProgramResetRibbonBuffers();
    }
    if (pG->step == 14) {
        Battle_SpawnActorScaleRampTask(g_BattleLimitTifaActorIdx);
    }
    if (pG->step == 13) {
        Battle_PostActorHitOrHurtMessage(pG->actorIndex);
    }
    if (pG->step >= 28) {
        pG->ownerSlot = BATTLE_TASK_FREE;
    }
    (pG->step)++;
}

/*
 * One frame of a battle effect on the current task slot: scales the slot's size by the fixed-point
 * factor from g_BattleLimitTifaQuadColors1 for its frame counter (>> 12) and installs that with
 * BattleFx_InstallBillboardMatrix at the slot's position, scale and -(scale >> 4). Builds a model
 * draw in data block 0 from Gfx_ModelTableGetRenderObject(5, g_BattleLimitTifaLoadedResTable) with flags
 * 0x88 and its other words zeroed, and chains it through BattleFx_SubmitModelDraw into
 * g_BattleLimitTifaDrawListHandle2. Frees the slot once the counter reaches 4, and advances the
 * counter unless g_BattleIsPaused is set.
 */
// FUNCTION: FF7 0x004e3338
void __cdecl Battle_EffectProgramTableScaledBillboardModelTask(void)
{
    BattleFxModelDraw *modelDraw;
    BattleScaledBillboardRecord *pBillboard;
    int scaled;

    pBillboard = (BattleScaledBillboardRecord *)BATTLE_CURRENT_TASK_SLOT;
    scaled = pBillboard->scale * g_BattleLimitTifaQuadColors1[pBillboard->colorIndex] >> 12;
    BattleFx_InstallBillboardMatrix(&pBillboard->posX, (short)scaled, -(scaled >> 4));
    modelDraw = (BattleFxModelDraw *)Gfx_GetPsxScratchpadPtr(0);
    modelDraw->modelGroup = Gfx_ModelTableGetRenderObject(5, g_BattleLimitTifaLoadedResTable);
    modelDraw->flags = 0x88;
    modelDraw->uvScroll = 0;
    modelDraw->fadeLevel = 0;
    modelDraw->stateFlags = 0;
    modelDraw->texturePageBits = 0;
    g_BattleLimitTifaDrawListHandle2 = BattleFx_SubmitModelDraw(modelDraw, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleLimitTifaDrawListHandle2);
    if (pBillboard->colorIndex >= 4) {
        pBillboard->ownerSlot = BATTLE_TASK_FREE;
    }
    if (g_BattleIsPaused != 0) {
        return;
    }
    (pBillboard->colorIndex)++;
}

/*
 * Visits 100 active particle records, installs billboards and draws when the returned transform
 * field is positive. When unpaused, advances each particle by velocity, shrinks its size by twice
 * age, clears it at the controller lifetime threshold and increments particle age. Drawing occurs
 * while paused, but controller retirement and spawning are skipped. Retires the controller at its
 * age threshold, then can still spawn particles if its separate spawn threshold permits. Spawns
 * into the first free slots using random normalized directions, speed, color variation and size; a
 * full pool stops spawning. Increments controller age last. Random speed modulus can be zero, and
 * pointer bounds, unaligned transform reads.
 */
// FUNCTION: FF7 0x004e3436
void __cdecl Battle_EffectProgramParticleEmitterTask(void)
{
    PsxMatrix *matrixResult;
    int particle;
    BattleFxRibbonEmitterData *blockPointer;
    int tempValue;
    int startScale;
    int freeIdx;
    BattleFxParticleEmitter *emitterTask;
    int padField[2]; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */

    emitterTask = (BattleFxParticleEmitter *)BATTLE_CURRENT_TASK_SLOT;
    blockPointer = (BattleFxRibbonEmitterData *)Gfx_GetPsxScratchpadPtr(0);
    blockPointer->particleBase = 0x523020;
    blockPointer->color = 0x100402;
    for (particle = 0; particle < 100; particle++) {
        if (g_pBattleLimitTifaParticlePool[particle].active != 0) {
            matrixResult = (PsxMatrix *)BattleFx_InstallBillboardMatrix(&g_pBattleLimitTifaParticlePool[particle].posX, (short)g_pBattleLimitTifaParticlePool[particle].scale, -(g_pBattleLimitTifaParticlePool[particle].scale >> 3));
            tempValue = blockPointer->particleBase + g_pBattleLimitTifaParticlePool[particle].phase;
            if (matrixResult->t[2] > 0) {
                Battle_EffectProgramDrawGradientTriangleFan(blockPointer, 8, tempValue, blockPointer->color);
            }
            if (g_BattleIsPaused == 0) {
                g_pBattleLimitTifaParticlePool[particle].posX += g_pBattleLimitTifaParticlePool[particle].velocityX;
                g_pBattleLimitTifaParticlePool[particle].posY += g_pBattleLimitTifaParticlePool[particle].velocityY;
                g_pBattleLimitTifaParticlePool[particle].posZ += g_pBattleLimitTifaParticlePool[particle].velocityZ;
                g_pBattleLimitTifaParticlePool[particle].scale -= (short)(g_pBattleLimitTifaParticlePool[particle].age << 1);
                if (g_pBattleLimitTifaParticlePool[particle].age >= emitterTask->lifetime) {
                    g_pBattleLimitTifaParticlePool[particle].active = 0;
                }
                (g_pBattleLimitTifaParticlePool[particle].age)++;
            }
        }
    }
    if (g_BattleIsPaused != 0) {
        return;
    }
    if (emitterTask->frame >= emitterTask->endFrame) {
        emitterTask->slotTag = 0xFFFF;
    }
    if (emitterTask->frame < emitterTask->startFrame) {
        startScale = (emitterTask->baseScale << 12) / 256;
        for (particle = 0; particle < emitterTask->emitCount; particle++) {
            for (freeIdx = 0; freeIdx < 100 && g_pBattleLimitTifaParticlePool[freeIdx].active != 0; freeIdx++) {
            }
            if (freeIdx >= 100) {
                break;
            }
            g_pBattleLimitTifaParticlePool[freeIdx].active = 1;
            g_pBattleLimitTifaParticlePool[freeIdx].age = 0;
            *(Int64Pair *)&g_pBattleLimitTifaParticlePool[freeIdx].posX = emitterTask->pos;
            blockPointer->spreadX = ((rand()) % 4096) - 2048;
            blockPointer->spreadY = ((rand()) % 4096) - 2048;
            blockPointer->spreadZ = ((rand()) % 4096) - 2048;
            NormalizeVectorFixed((char *)blockPointer + 0x118, (char *)blockPointer + 0x118);
            tempValue = emitterTask->speed + rand() % (emitterTask->speed >> 1);
            g_pBattleLimitTifaParticlePool[freeIdx].velocityX = tempValue * blockPointer->spreadX >> 12;
            g_pBattleLimitTifaParticlePool[freeIdx].velocityY = tempValue * blockPointer->spreadY >> 12;
            g_pBattleLimitTifaParticlePool[freeIdx].velocityZ = tempValue * blockPointer->spreadZ >> 12;
            g_pBattleLimitTifaParticlePool[freeIdx].phase = rand() % 48;
            tempValue = ((rand()) % 2048) + 2560;
            g_pBattleLimitTifaParticlePool[freeIdx].scale = startScale * tempValue >> 12;
        }
    }
    (emitterTask->frame)++;
}

/*
 * Transforms the zero center and the initial perimeter point, then draws vertexCount gradient
 * triangles forming a closed fan, wrapping the final perimeter index to zero. Each triangle uses
 * the angle word at the center and color at the two perimeter points, writes primitive command 0x32 and stores the
 * render-state pointer globally. Also copies block color state each iteration. Helpers write
 * transformed multi-field values through scalar locals. Nonpositive segment counts draw nothing.
 */
// FUNCTION: FF7 0x004e38ce
void __cdecl Battle_EffectProgramDrawGradientTriangleFan(BattleFxRibbonEmitterData *context, int vertexCount, int angle, int color)
{
    BattleGradientFanPacket *pFanPacket;
    GfxClipVec4 curX;
    int index;
    GfxClipVec4 priorX;
    GfxClipVec4 centerPoint;

    RefreshGlobalTransformState();
    context->originZ = 0;
    context->originY = 0;
    context->originX = 0;
    Gfx_SetPendingVertexInput(&context->originX);
    Gfx_TransformPendingVertexSlot0();
    Gfx_ReadTransformOrderingDepth(&context->orderingDepth);
    Gfx_ReadVertexSlotVector(0, (struct GfxHomogeneousVec4 *)&centerPoint);
    pFanPacket = (BattleGradientFanPacket *)Gfx_GetPsxPacketScratchPtr();
    Gfx_SetPendingVertexInput(&g_BattleLimitTifaRingPointsBuffer3);
    Gfx_TransformPendingVertexSlot0();
    Gfx_ReadVertexSlotVector(0, (struct GfxHomogeneousVec4 *)&curX);
    for (index = 1; index <= vertexCount; index++) {
        context->unusedCopiedWord = context->unusedSourceWord;
        priorX.xBits = curX.xBits;
        priorX.yBits = curX.yBits;
        priorX.zBits = curX.zBits;
        priorX.wBits = curX.wBits;
        Gfx_SetPendingVertexInput((index != vertexCount ? index : 0) * 8 + (char *)&g_BattleLimitTifaRingPointsBuffer3);
        Gfx_TransformPendingVertexSlot0();
        Gfx_ReadVertexSlotVector(0, (struct GfxHomogeneousVec4 *)&curX);
        Gfx_SetVertexSlotClipRect(0, (struct GfxHomogeneousVec4 *)&centerPoint);
        Gfx_SetVertexSlotClipRect(1, (struct GfxHomogeneousVec4 *)&curX);
        Gfx_SetVertexSlotClipRect(2, (struct GfxHomogeneousVec4 *)&priorX);
        pFanPacket->angle = angle;
        pFanPacket->color2 = color;
        pFanPacket->color = color;
        pFanPacket->tag = pFanPacket->tag & 0xFFFFFF | 0x6000000;
        pFanPacket->code = 0x32;
        Gfx_DrawPsxPrimitive(pFanPacket);
    }
    g_BattleLimitTifaDrawListHandle2 = (int)pFanPacket;
}

/*
 * Constructs two points from a shared origin, slot direction and radii, installs camera transforms
 * and draws a colored triangle when the transform helper returns positive. Records the render
 * pointer and retires at age at least the slot lifetime before checking pause, so retirement still
 * occurs while paused. When unpaused, grows then shrinks one radius around half lifetime, advances
 * the other radius, randomly rotates the tangent around the direction, optionally adjusts and
 * renormalizes direction, and increments age.
 */
// FUNCTION: FF7 0x004e3a44
void __cdecl Battle_EffectProgramRandomRotatingTriangleTask(void)
{
#pragma pack(push, 1)
    /* Locals by stack slot: see FRAME UNION in lib/codegen.h. */
    union {
        unsigned char storage[96];
        int triOutB;
        struct { unsigned char pad_to_4[0x4]; PsxMatrix rotMatrix; };
        struct { unsigned char pad_to_24[0x24]; BattleFxRotatingTriangle *triangle; };
        struct { unsigned char pad_to_28[0x28]; VECTOR ampX; };
        struct { unsigned char pad_to_3C[0x3C]; int randomAngle; };
        struct { unsigned char pad_to_40[0x40]; int tmpFactor; };
        struct { unsigned char pad_to_44[0x44]; SVECTOR pointBX; };
        struct { unsigned char pad_to_4C[0x4C]; short pointAX; };
        struct { unsigned char pad_to_4E[0x4E]; short pointAY; };
        struct { unsigned char pad_to_50[0x50]; short pointAZ; };
        struct { unsigned char pad_to_54[0x54]; BattleFxPsxPolygonPacket *triPacket; };
        struct { unsigned char pad_to_58[0x58]; int transformDepth; };
        struct { unsigned char pad_to_5C[0x5C]; int triOutA; };
    } frame;
#pragma pack(pop)

    frame.triangle = (BattleFxRotatingTriangle *)BATTLE_CURRENT_TASK_SLOT;
    frame.tmpFactor = frame.triangle->spin;
    frame.pointAX = g_BattleLimitTifaTargetCentroidPair.x + (frame.tmpFactor * frame.triangle->ampX >> 12);
    frame.pointAY = g_BattleLimitTifaTargetCentroidPair.y + (frame.tmpFactor * frame.triangle->ampY >> 12);
    frame.pointAZ = g_BattleLimitTifaTargetCentroidPair.z + (frame.tmpFactor * frame.triangle->ampZ >> 12);
    frame.tmpFactor = frame.triangle->angle;
    frame.pointBX.vx = frame.pointAX + (frame.tmpFactor * frame.triangle->driftX >> 12);
    frame.pointBX.vy = frame.pointAY + (frame.tmpFactor * frame.triangle->driftY >> 12);
    frame.pointBX.vz = frame.pointAZ + (frame.tmpFactor * frame.triangle->driftZ >> 12);
    SetRotMatrix((void *)g_BattleCameraTransform.matrix);
    SetTransMatrix(g_BattleCameraTransform.matrix);
    RefreshGlobalTransformState();
    frame.triPacket = (BattleFxPsxPolygonPacket *)Gfx_GetPsxPacketScratchPtr();
    frame.transformDepth = Gfx_TransformTriangleReturnDepth((int *)&g_BattleLimitTifaTargetCentroidPair.x, (SVECTOR *)&frame.pointAX, &frame.pointBX, &frame.triOutA, &frame.triOutB);
    if (frame.transformDepth > 0) {
        frame.triPacket->colorCmd = 0xA08080;
        frame.triPacket->color1 = 0x40404;
        frame.triPacket->color2 = 0x40404;
        frame.triPacket->tag = frame.triPacket->tag & 0xFFFFFF | 0x6000000;
        frame.triPacket->gpuCode = 0x32;
        Gfx_DrawPsxPrimitive(frame.triPacket);
    }
    g_BattleLimitTifaDrawListHandle2 = (int)frame.triPacket;
    if (frame.triangle->frame >= frame.triangle->lifetime) {
        frame.triangle->ownerSlot = BATTLE_TASK_FREE;
    }
    if (g_BattleIsPaused != 0) {
        return;
    }
    if (frame.triangle->frame < frame.triangle->lifetime >> 1) {
        frame.triangle->angle += frame.triangle->angleStep;
    } else {
        frame.triangle->angle -= frame.triangle->angleStep;
    }
    frame.triangle->spin += frame.triangle->spinStep;
    frame.ampX.vx = frame.triangle->ampX;
    frame.ampX.vy = frame.triangle->ampY;
    frame.ampX.vz = frame.triangle->ampZ;
    frame.randomAngle = rand() % 0x3C + 0x1E;
    Gte_BuildAxisAngleMatrix(frame.randomAngle, &frame.rotMatrix, &frame.ampX);
    TransformVectorToInt16(&frame.rotMatrix, (char *)frame.triangle + 0xC, (char *)frame.triangle + 0xC);
    if (frame.triangle->driftEnabled != 0) {
        frame.tmpFactor = frame.triangle->driftScale;
        frame.pointAX += (short)(frame.tmpFactor * frame.triangle->driftX >> 12);
        frame.pointAY += (short)(frame.tmpFactor * frame.triangle->driftY >> 12);
        frame.pointAZ += (short)(frame.tmpFactor * frame.triangle->driftZ >> 12);
        frame.pointAX -= g_BattleLimitTifaTargetCentroidPair.x;
        frame.pointAY -= g_BattleLimitTifaTargetCentroidPair.y;
        frame.pointAZ -= g_BattleLimitTifaTargetCentroidPair.z;
        VectorNormalSVectorToSVector(&frame.pointAX, (short *)((int)frame.triangle + 4));
    }
    (frame.triangle->frame)++;
}

/*
 * While unpaused and below duration, obtains two actor attachment points, normalizes their
 * separation and appends path points at distances 600 and 300 with angle step 0xC0. Age zero
 * increments even while paused and does not draw. Later calls install camera transforms and draw
 * the shared path before the pause return. After duration, advances the shared starting index by
 * four each frame and retires when it reaches the final point minus one, then increments age.
 */
// FUNCTION: FF7 0x004e3d51
void __cdecl Battle_EffectProgram2RibbonTask(void)
{
#pragma pack(push, 1)
    /* Locals by stack slot: see FRAME UNION in lib/codegen.h. */
    union {
        unsigned char storage[108];
        BattleFxProgram2RibbonState *ribbonState;
        struct { unsigned char pad_to_20[0x20]; VECTOR deltaX; };
        struct { unsigned char pad_to_44[0x44]; BattleEffectRibbonRecord *ribbonRecord; };
        struct { unsigned char pad_to_48[0x48]; short ribbon1PosX; };
        struct { unsigned char pad_to_4A[0x4A]; short ribbon1PosY; };
        struct { unsigned char pad_to_4C[0x4C]; short ribbon1PosZ; };
        struct { unsigned char pad_to_54[0x54]; short ribbon0PosX; };
        struct { unsigned char pad_to_56[0x56]; short ribbon0PosY; };
        struct { unsigned char pad_to_58[0x58]; short ribbon0PosZ; };
    } frame;
#pragma pack(pop)

    frame.ribbonState = (BattleFxProgram2RibbonState *)BATTLE_CURRENT_TASK_SLOT;
    frame.ribbonRecord = (BattleEffectRibbonRecord *)Gfx_GetPsxScratchpadPtr(0);
    if (g_BattleIsPaused == 0 && frame.ribbonState->frameIndex < frame.ribbonState->frameCount) {
        frame.ribbonRecord->attachOffsetX = 0;
        frame.ribbonRecord->attachOffsetY = 0;
        frame.ribbonRecord->attachOffsetZ = 0;
        Battle_ComputeAttachPointCameraOffset(g_BattleLimitTifaActorIdx, 1, (short *)((int)frame.ribbonRecord + 0x34), (short *)((int)frame.ribbonRecord + 0x4C));
        frame.ribbonRecord->attachOffsetX = 0;
        frame.ribbonRecord->attachOffsetY = 0;
        frame.ribbonRecord->attachOffsetZ = 0;
        Battle_ComputeAttachPointCameraOffset(g_BattleLimitTifaActorIdx, 0x17, (short *)((int)frame.ribbonRecord + 0x34), (short *)((int)frame.ribbonRecord + 0x44));
        frame.deltaX.vx = frame.ribbonRecord->endX - frame.ribbonRecord->startX;
        frame.deltaX.vy = frame.ribbonRecord->endY - frame.ribbonRecord->startY;
        frame.deltaX.vz = frame.ribbonRecord->endZ - frame.ribbonRecord->startZ;
        NormalizeVectorFixed(&frame.deltaX, &frame.deltaX);
        frame.ribbonRecord->posX = frame.ribbonRecord->startX + (frame.deltaX.vx * 0x258 >> 12);
        frame.ribbon0PosX = frame.ribbonRecord->posX;
        frame.ribbonRecord->posY = frame.ribbonRecord->startY + (frame.deltaX.vy * 0x258 >> 12);
        frame.ribbon0PosY = frame.ribbonRecord->posY;
        frame.ribbonRecord->posZ = frame.ribbonRecord->startZ + (frame.deltaX.vz * 0x258 >> 12);
        frame.ribbon0PosZ = frame.ribbonRecord->posZ;
        Battle_EffectProgramAppendRibbonArcPoints(0, (Vec3sPacked *)((int)frame.ribbonRecord + 0x3C), (Vec3sPacked *)((int)frame.ribbonRecord + 0x4C), 0xC0);
        frame.ribbonRecord->posX = frame.ribbonRecord->startX + (frame.deltaX.vx * 0x12C >> 12);
        frame.ribbon1PosX = frame.ribbonRecord->posX;
        frame.ribbonRecord->posY = frame.ribbonRecord->startY + (frame.deltaX.vy * 0x12C >> 12);
        frame.ribbon1PosY = frame.ribbonRecord->posY;
        frame.ribbonRecord->posZ = frame.ribbonRecord->startZ + (frame.deltaX.vz * 0x12C >> 12);
        frame.ribbon1PosZ = frame.ribbonRecord->posZ;
        Battle_EffectProgramAppendRibbonArcPoints(1, (Vec3sPacked *)((int)frame.ribbonRecord + 0x3C), (Vec3sPacked *)((int)frame.ribbonRecord + 0x4C), 0xC0);
    }
    if (frame.ribbonState->frameIndex == 0) {
        (frame.ribbonState->frameIndex)++;
    } else {
        SetRotMatrix((void *)g_BattleCameraTransform.matrix);
        SetTransMatrix(g_BattleCameraTransform.matrix);
        RefreshGlobalTransformState();
        Battle_EffectProgramDrawRibbonGradientQuads();
        if (g_BattleIsPaused != 0) {
            return;
        }
        if (frame.ribbonState->frameIndex >= frame.ribbonState->frameCount) {
            g_BattleLimitTifaRibbonPointCount4 += 4;
            if (g_BattleLimitTifaRibbonPointCount4 >= g_BattleLimitTifaRibbonPointCount0 - 1) {
                frame.ribbonState->ownerSlot = BATTLE_TASK_FREE;
            }
        }
        (frame.ribbonState->frameIndex)++;
    }
}

/*
 * Returns when paused. At age zero starts a seven-step trail, resets its state and plays a panned
 * sound. Age 5 obtains attachment and bone positions, changes Y, starts a particle controller and
 * clears 100 particle slots. Age 6 creates a randomized attached effect and six through nine
 * nearby effects, plays a sound, starts a growing/fading effect and dispatches a typed actor
 * record. Age 8 starts a second effect with different parameters. Retires at age at least 16, then
 * increments age. Event tests are independent.
 */
// FUNCTION: FF7 0x004e401e
void __cdecl Battle_EffectProgram3Step(void)
{
    int idx;
    int spriteCnt;
    BattleEffectProgram1Data *effectDataPtr;
    int baseValue;
    BattleFxProgram3Record *pNewRecord;
    int randValueB;
    BattleFxProgram3Slot *currentSlot;

    if (g_BattleIsPaused != 0) {
        return;
    }
    currentSlot = (BattleFxProgram3Slot *)BATTLE_CURRENT_TASK_SLOT;
    effectDataPtr = (BattleEffectProgram1Data *)Gfx_GetPsxScratchpadPtr(0);
    if (currentSlot->step == 6) {
        pNewRecord = (BattleFxProgram3Record *)BATTLE_NEW_TASK_SLOT(Battle_EffectProgramAnimatedSpriteEntry0Task);
        pNewRecord->pos = currentSlot->pos;
        pNewRecord->posX += (short)(rand() % 100 - 50);
        pNewRecord->posY += (short)(rand() % 100 - 50);
        pNewRecord->posZ += (short)(rand() % 100 - 50);
        idx = 5120;
        spriteCnt = rand() % 2048 + 4352;
        pNewRecord->speed = idx * spriteCnt >> 12;
        pNewRecord->mode = 1;
        spriteCnt = rand() % 4 + 6;
        for (idx = 0; idx < spriteCnt; idx++) {
            pNewRecord = (BattleFxProgram3Record *)BATTLE_NEW_TASK_SLOT(Battle_EffectProgramAnimatedSpriteEntry1Task);
            pNewRecord->pos = currentSlot->pos;
            pNewRecord->posX += (short)(rand() % 700 - 350);
            pNewRecord->posY += (short)(rand() % 700 - 350);
            pNewRecord->posZ += (short)(rand() % 700 - 350);
            baseValue = 0xDC0;
            randValueB = rand() % 1280 + 2560;
            pNewRecord->speed = baseValue * randValueB >> 12;
            pNewRecord->mode = 1;
        }
        Battle_DispatchSfxOpcodeDirect(SOUND_SFX_PLAY_1, Battle_ComputeScreenPanFromPosition(&currentSlot->posX), 0x125);
    }
    if (currentSlot->step == 5) {
        effectDataPtr->offsetX = 0;
        effectDataPtr->offsetY = 0xC8;
        effectDataPtr->offsetZ = 0;
        Battle_ComputeAttachPointCameraOffset(g_BattleLimitTifaActorIdx, 0x17, (short *)((int)effectDataPtr + 0x34), (short *)&g_BattleLimitTifaTargetCentroidPair);
        Battle_GetBoneWorldPos(currentSlot->targetIndex, g_BattleActorRecords[currentSlot->targetIndex].targetBone, (short *)((int)currentSlot + 4));
        currentSlot->offsetY = g_BattleLimitTifaTargetCentroidPair.y - 0x140;
        pNewRecord = (BattleFxProgram3Record *)BATTLE_NEW_TASK_SLOT(Battle_EffectProgramParticleEmitterTask);
        pNewRecord->pos = currentSlot->pos;
        pNewRecord->speed = 50;
        pNewRecord->radialSpeed = 270;
        pNewRecord->startFrame = 3;
        pNewRecord->emitCount = 20;
        pNewRecord->mode = 0xA;
        pNewRecord->phase = 6;
        for (idx = 0; idx < 100; idx++) {
            g_pBattleLimitTifaParticlePool[idx].active = 0;
        }
    }
    if (currentSlot->step == 6) {
        pNewRecord = (BattleFxProgram3Record *)BATTLE_NEW_TASK_SLOT(Battle_EffectProgram3ExpandingFadeRingTask);
        pNewRecord->pos = currentSlot->pos;
        pNewRecord->radialSpeed = 2933;
        pNewRecord->speed = 2933;
        pNewRecord->mode = 9;
        pNewRecord->phase = 5;
    }
    if (currentSlot->step == 8) {
        pNewRecord = (BattleFxProgram3Record *)BATTLE_NEW_TASK_SLOT(Battle_EffectProgram3ExpandingFadeRingTask);
        pNewRecord->pos = currentSlot->pos;
        pNewRecord->radialSpeed = 2200;
        pNewRecord->speed = 2200;
        pNewRecord->mode = 7;
        pNewRecord->phase = 3;
    }
    if (currentSlot->step == 0) {
        pNewRecord = (BattleFxProgram3Record *)BATTLE_NEW_TASK_SLOT(Battle_EffectProgram3RibbonTask);
        pNewRecord->phase = 7;
        Battle_EffectProgramResetRibbonBuffers();
        Battle_DispatchSfxOpcodeDirect(SOUND_SFX_PLAY_1, Battle_ComputePanForEntity(g_BattleLimitTifaTargetMask), 0xE7);
    }
    if (currentSlot->step == 6) {
        Battle_PostActorHitOrHurtMessage(currentSlot->targetIndex);
    }
    if (currentSlot->step >= 16) {
        currentSlot->ownerSlot = BATTLE_TASK_FREE;
    }
    (currentSlot->step)++;
}

/*
 * One frame of a battle effect, drawing the sprite record g_BattleLimitTifaParamVector2: fills its
 * table entry and resource from key 1 of g_BattleLimitTifaLoadedResTable, sets its frameIndex to
 * the slot's frame counter with bit 15 set and its scale to the slot's spriteScale shifted left 6,
 * installs the billboard matrix with the slot's size and -(size >> 3), and chains the sprite through
 * BattleFx_SubmitSpriteDraw into g_BattleLimitTifaDrawListHandle2. Frees the slot at frame 7 and
 * advances the counter unless g_BattleIsPaused is set.
 */
// FUNCTION: FF7 0x004e44c6
void __cdecl Battle_EffectProgramAnimatedSpriteEntry1Task(void)
{
    BattleFxProgramSpriteSlotA *task;

    task = (BattleFxProgramSpriteSlotA *)BATTLE_CURRENT_TASK_SLOT;
    (g_BattleLimitTifaParamVector2.tableEntry) = Gfx_ModelTableGetLoadedRecord(1, g_BattleLimitTifaLoadedResTable);
    g_BattleLimitTifaParamVector2.resource = Gfx_ModelTableGetSpriteObject(1, g_BattleLimitTifaLoadedResTable);
    g_BattleLimitTifaParamVector2.frameIndex = task->frameIndex | 0x8000;
    g_BattleLimitTifaParamVector2.scale = task->spriteScale << 6;
    BattleFx_InstallBillboardMatrix(&task->posX, (short)task->scale, -(task->scale >> 3));
    g_BattleLimitTifaDrawListHandle2 = BattleFx_SubmitSpriteDraw(&g_BattleLimitTifaParamVector2, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleLimitTifaDrawListHandle2);
    if (task->frameIndex >= 7) {
        task->ownerSlot = BATTLE_TASK_FREE;
    }
    if (g_BattleIsPaused != 0) {
        return;
    }
    (task->frameIndex)++;
}

/*
 * Draws a fading billboard using the slot size and negative one-eighth offset. Before the fade
 * start the blend is zero; afterward it uses 4096 divided by lifetime minus fade start, multiplied
 * by elapsed fade frames. Shades two fixed colors and draws a 32-segment effect only for a
 * positive matrix-result field. Retires at age at least lifetime before checking pause, so paused
 * calls still draw and retire. When unpaused, adds velocity to size, decreases velocity by its
 * arithmetic quarter and increments age. Equal fade start and lifetime cause division by zero.
 */
// FUNCTION: FF7 0x004e45a9
void __cdecl Battle_EffectProgram3ExpandingFadeRingTask(void)
{
    int fadeBlend;
    int headSource;
    int currShadedB;
    BattleFxFadeRingBlock *fadeBlock;
    int srcColorB;
    BattleFxExpandingFadeRing *ringTaskPtr;
    PsxMatrix *matrixRes;
    int headShaded;

    ringTaskPtr = (BattleFxExpandingFadeRing *)BATTLE_CURRENT_TASK_SLOT;
    fadeBlock = (BattleFxFadeRingBlock *)Gfx_GetPsxScratchpadPtr(0);
    matrixRes = (PsxMatrix *)BattleFx_InstallBillboardMatrix(&ringTaskPtr->posX, (short)ringTaskPtr->radius, -(ringTaskPtr->radius >> 3));
    if (ringTaskPtr->frame >= ringTaskPtr->startFrame) {
        fadeBlend = 0x1000 / (ringTaskPtr->endFrame - ringTaskPtr->startFrame) * (ringTaskPtr->frame - ringTaskPtr->startFrame);
    } else {
        fadeBlend = 0;
    }
    headSource = 0x785858;
    srcColorB = 0x280202;
    SetDrawColorRGB(0, 0, 0);
    Gfx_ShadePsxVertexColor((CVECTOR *)&headSource, fadeBlend, (CVECTOR *)&headShaded);
    Gfx_ShadePsxVertexColor((CVECTOR *)&srcColorB, fadeBlend, (CVECTOR *)&currShadedB);
    if (matrixRes->t[2] > 0) {
        Battle_EffectProgramDrawGradientQuadRing(fadeBlock, 32, headShaded, currShadedB);
    }
    if (ringTaskPtr->frame >= ringTaskPtr->endFrame) {
        ringTaskPtr->ownerSlot = BATTLE_TASK_FREE;
    }
    if (g_BattleIsPaused != 0) {
        return;
    }
    ringTaskPtr->radius += ringTaskPtr->radiusSpeed;
    ringTaskPtr->radiusSpeed -= (short)(ringTaskPtr->radiusSpeed >> 2);
    (ringTaskPtr->frame)++;
}

/*
 * Transforms initial points from two perimeter tables, then draws vertexCount gradient quads
 * connecting successive pairs from those tables. The final segment wraps both indices to zero. Each
 * quad uses the angle word on one perimeter and color on the other, command 0x3A, and four clip slots; block color
 * state is copied per segment and the render pointer is saved globally. Nonpositive counts draw
 * nothing. Multi-field transform results use adjacent scalar locals.
 */
// FUNCTION: FF7 0x004e470f
void __cdecl Battle_EffectProgramDrawGradientQuadRing(BattleFxFadeRingBlock *context, int vertexCount, int angle, int color)
{
    GfxClipVec4 ringInnerX;
    GfxClipVec4 previousOutX;
    int quadIndex;
    BattleGradientRingPrim *quadPrim;
    GfxClipVec4 ringOuterX;
    GfxClipVec4 priorInnerX;

    quadPrim = (BattleGradientRingPrim *)Gfx_GetPsxPacketScratchPtr();
    Gfx_SetPendingVertexInput(&g_BattleLimitTifaRingPointsBuffer2);
    Gfx_TransformPendingVertexSlot0();
    Gfx_ReadVertexSlotVector(0, (struct GfxHomogeneousVec4 *)&ringOuterX);
    Gfx_SetPendingVertexInput(&g_BattleLimitTifaRingPointsBuffer1);
    Gfx_TransformPendingVertexSlot0();
    Gfx_ReadVertexSlotVector(0, (struct GfxHomogeneousVec4 *)&ringInnerX);
    Gfx_ReadTransformOrderingDepth(&context->orderingDepth);
    for (quadIndex = 1; quadIndex <= vertexCount; quadIndex++) {
        context->copiedStateA = context->unusedStateA;
        context->copiedStateB = context->unusedStateB;
        previousOutX.xBits = ringOuterX.xBits;
        previousOutX.yBits = ringOuterX.yBits;
        previousOutX.zBits = ringOuterX.zBits;
        previousOutX.wBits = ringOuterX.wBits;
        priorInnerX.xBits = ringInnerX.xBits;
        priorInnerX.yBits = ringInnerX.yBits;
        priorInnerX.zBits = ringInnerX.zBits;
        priorInnerX.wBits = ringInnerX.wBits;
        Gfx_SetPendingVertexInput((quadIndex != vertexCount ? quadIndex : 0) * 8 + (char *)&g_BattleLimitTifaRingPointsBuffer2);
        Gfx_TransformPendingVertexSlot0();
        Gfx_ReadVertexSlotVector(0, (struct GfxHomogeneousVec4 *)&ringOuterX);
        Gfx_SetPendingVertexInput((quadIndex != vertexCount ? quadIndex : 0) * 8 + (char *)&g_BattleLimitTifaRingPointsBuffer1);
        Gfx_TransformPendingVertexSlot0();
        Gfx_ReadVertexSlotVector(0, (struct GfxHomogeneousVec4 *)&ringInnerX);
        Gfx_SetVertexSlotClipRect(0, (struct GfxHomogeneousVec4 *)&previousOutX);
        Gfx_SetVertexSlotClipRect(1, (struct GfxHomogeneousVec4 *)&ringOuterX);
        Gfx_SetVertexSlotClipRect(2, (struct GfxHomogeneousVec4 *)&priorInnerX);
        Gfx_SetVertexSlotClipRect(3, (struct GfxHomogeneousVec4 *)&ringInnerX);
        quadPrim->angleB = angle;
        quadPrim->angleA = angle;
        quadPrim->colorB = color;
        quadPrim->colorA = color;
        quadPrim->tag = quadPrim->tag & 0xFFFFFF | 0x8000000;
        quadPrim->code = 0x3A;
        Gfx_DrawPsxPrimitive(quadPrim);
    }
    g_BattleLimitTifaDrawListHandle2 = (int)quadPrim;
}

/*
 * When unpaused, obtains attachment points 16 and 23, zeros the first Y, normalizes their
 * horizontal delta and extends the second X/Z by 300 before appending path zero. Recomputes point
 * 23, sets Y to -60 and appends path one, then writes Y -10 after that call. Age zero increments
 * even when paused and does not draw. Later calls draw the path, retire at age at least 12 before
 * the pause return, and, when unpaused past duration, advance the shared path start by four and
 * retire at the final point boundary; age increments last.
 */
// FUNCTION: FF7 0x004e48d4
void __cdecl Battle_EffectProgram3RibbonTask(void)
{
    int padSlot[3]; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    int unusedSpace[3]; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    VECTOR diffA;
    int stackWords[6]; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    BattleFxProgram2RibbonState *ribbonTaskPtr;
    BattleFxRibbonState *ribbonState;

    ribbonTaskPtr = (BattleFxProgram2RibbonState *)BATTLE_CURRENT_TASK_SLOT;
    ribbonState = (BattleFxRibbonState *)Gfx_GetPsxScratchpadPtr(0);
    if (g_BattleIsPaused == 0) {
        ribbonState->originX = 0;
        ribbonState->originY = 0;
        ribbonState->originZ = 0;
        Battle_ComputeAttachPointCameraOffset(g_BattleLimitTifaActorIdx, 0x10, (short *)((int)ribbonState + 0x34), (short *)((int)ribbonState + 0x4C));
        ribbonState->targetY = 0;
        ribbonState->originX = 0;
        ribbonState->originY = 0;
        ribbonState->originZ = 0;
        Battle_ComputeAttachPointCameraOffset(g_BattleLimitTifaActorIdx, 0x17, (short *)((int)ribbonState + 0x34), (short *)((int)ribbonState + 0x44));
        diffA.vx = ribbonState->currentA - ribbonState->targetA;
        diffA.vy = 0;
        diffA.vz = ribbonState->currentB - ribbonState->targetB;
        NormalizeVectorFixed(&diffA, &diffA);
        ribbonState->currentA += (short)(diffA.vx * 0x12C >> 12);
        ribbonState->currentB += (short)(diffA.vz * 0x12C >> 12);
        Battle_EffectProgramAppendRibbonArcPoints(0, (Vec3sPacked *)((int)ribbonState + 0x44), (Vec3sPacked *)((int)ribbonState + 0x4C), 0x80);
        ribbonState->originX = 0;
        ribbonState->originY = 0;
        ribbonState->originZ = 0;
        Battle_ComputeAttachPointCameraOffset(g_BattleLimitTifaActorIdx, 0x17, (short *)((int)ribbonState + 0x34), (short *)((int)ribbonState + 0x44));
        ribbonState->posY = 0xFFC4;
        Battle_EffectProgramAppendRibbonArcPoints(1, (Vec3sPacked *)((int)ribbonState + 0x44), (Vec3sPacked *)((int)ribbonState + 0x4C), 0x80);
        ribbonState->posY = 0xFFF6;
    }
    if (ribbonTaskPtr->frameIndex == 0) {
        (ribbonTaskPtr->frameIndex)++;
    } else {
        SetRotMatrix((void *)g_BattleCameraTransform.matrix);
        SetTransMatrix(g_BattleCameraTransform.matrix);
        RefreshGlobalTransformState();
        Battle_EffectProgramDrawRibbonGradientQuads();
        if (ribbonTaskPtr->frameIndex >= 12) {
            ribbonTaskPtr->ownerSlot = BATTLE_TASK_FREE;
        }
        if (g_BattleIsPaused != 0) {
            return;
        }
        if (ribbonTaskPtr->frameIndex >= ribbonTaskPtr->frameCount) {
            g_BattleLimitTifaRibbonPointCount4 += 4;
            if (g_BattleLimitTifaRibbonPointCount4 >= g_BattleLimitTifaRibbonPointCount0 - 1) {
                ribbonTaskPtr->ownerSlot = BATTLE_TASK_FREE;
            }
        }
        (ribbonTaskPtr->frameIndex)++;
    }
}

/*
 * Returns when paused. Age zero spawns an actor motion callback. Age 34 starts an actor scale ramp
 * and helper operation; age 36 plays a panned sound. Age 42 spawns a scaled model effect and
 * sound, and ages 42 and 43 each create six random effects around the shared position using
 * actor-derived ranges. Ages 43 through 46 alternate a shared matrix offset between zero and 160;
 * age 43 dispatches a typed actor record. At age at least 47 clears the offset and retires, then
 * increments age.
 */
// FUNCTION: FF7 0x004e4b3b
void __cdecl Battle_EffectProgram4Step(void)
{
    int sizeValue;
    int blockPointer;
    BattleFxProgram4Particle *newEffect;
    int unusedEntry; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    int loopHalfRadius;
    int randomScale;
    int doubleRadius;
    int radius;
    BattleFxEffectProgram *pOwnSlot;

    if (g_BattleIsPaused != 0) {
        return;
    }
    pOwnSlot = (BattleFxEffectProgram *)BATTLE_CURRENT_TASK_SLOT;
    blockPointer = Gfx_GetPsxScratchpadPtr(0);
    if (pOwnSlot->step == 0) {
        newEffect = (BattleFxProgram4Particle *)BATTLE_NEW_TASK_SLOT(Battle_EffectProgram4ActorOrbitTask);
        newEffect->battlerIndex = pOwnSlot->battlerIndex;
    }
    if (pOwnSlot->step == 36) {
        Battle_DispatchSfxOpcodeDirect(SOUND_SFX_PLAY_1, Battle_ComputeScreenPanFromPosition(&g_BattleLimitTifaAttachPos), 0xE7);
    }
    if (pOwnSlot->step == 42) {
        sizeValue = g_BattleActorRecords[pOwnSlot->battlerIndex].radius + 320;
        newEffect = (BattleFxProgram4Particle *)BATTLE_NEW_TASK_SLOT(Battle_EffectProgram4ExpandingFadeModelTask);
        newEffect->pos = *(Int64Pair *)&g_BattleLimitTifaAttachPos;
        newEffect->posY = 0;
        newEffect->targetValue = ((sizeValue << 12) / 900) / 4;
        newEffect->currentValue = newEffect->targetValue;
        newEffect->timer = 10;
        newEffect->fadeStart = 6;
        Battle_DispatchSfxOpcodeDirect(SOUND_SFX_PLAY_1, Battle_ComputeScreenPanFromPosition(&g_BattleLimitTifaAttachPos), 0x14);
    }
    if (pOwnSlot->step >= 42 && pOwnSlot->step <= 43) {
        radius = g_BattleActorRecords[pOwnSlot->battlerIndex].radius + 320;
        doubleRadius = radius << 1;
        loopHalfRadius = radius >> 1;
        if (loopHalfRadius < 320) {
            loopHalfRadius = 320;
        }
        for (sizeValue = 0; sizeValue < 6; sizeValue++) {
            newEffect = (BattleFxProgram4Particle *)BATTLE_NEW_TASK_SLOT(Battle_EffectProgramAnimatedSpriteEntry1Task);
            newEffect->posX = *(short *)&g_BattleLimitTifaAttachPos + rand() % doubleRadius - radius;
            newEffect->posY = -(rand() % radius);
            newEffect->posZ = ((BattleFxVertex *)&g_BattleLimitTifaAttachPos)->baseZ + rand() % doubleRadius - radius;
            randomScale = rand() % 0xA00 + 0x800;
            newEffect->currentValue = (((loopHalfRadius << 12) / 256) * randomScale) >> 12;
            newEffect->timer = 0;
        }
    }
    if (pOwnSlot->step == 34) {
        Battle_SpawnActorScaleRampTask(g_BattleLimitTifaActorIdx);
        Battle_EffectProgramSpawnBoneWorldSpritePair(1);
    }
    if (pOwnSlot->step >= 43 && pOwnSlot->step <= 46) {
        g_BattleCameraTransform.posY = (pOwnSlot->step & 1) * 160;
    }
    if (pOwnSlot->step == 43) {
        Battle_PostActorHitOrHurtMessage(pOwnSlot->battlerIndex);
    }
    if (pOwnSlot->step >= 47) {
        g_BattleCameraTransform.posY = 0;
        pOwnSlot->ownerSlot = BATTLE_TASK_FREE;
    }
    (pOwnSlot->step)++;
}

/*
 * Gets bone 0x17 when boneIdx is nonzero or bone 0x10 otherwise, spawns a world sprite there,
 * randomly offsets X/Z by -50 through 49 and Y by zero through 29, and spawns a second sprite.
 */
// FUNCTION: FF7 0x004e4e51
void __cdecl Battle_EffectProgramSpawnBoneWorldSpritePair(int boneIdx)
{
    short pos[4];

    if (boneIdx != 0) {
        Battle_GetBoneWorldPos(g_BattleLimitTifaActorIdx, 0x17, pos);
    } else {
        Battle_GetBoneWorldPos(g_BattleLimitTifaActorIdx, 0x10, pos);
    }
    Battle_SpawnWorldSpriteTask((Vec3sPacked *)pos, 4096, 4096);
    pos[0] += rand() % 100 - 50;
    pos[1] += rand() % 30;
    pos[2] += rand() % 100 - 50;
    Battle_SpawnWorldSpriteTask((Vec3sPacked *)pos, 4096, 4096);
}

/*
 * Builds an identity rotation with the slot translation and uniform size, composes the camera
 * matrix, and submits table model 7 through a zero-initialized draw descriptor with flag 0x88.
 * After fade start writes a blend proportional to age minus start using lifetime minus start as
 * divisor. Retires at age at least lifetime before checking pause, so paused calls still draw and
 * retire. When unpaused, grows size by velocity and increments age. Equal lifetime and fade start
 * divide by zero.
 */
// FUNCTION: FF7 0x004e4f06
void __cdecl Battle_EffectProgram4ExpandingFadeModelTask(void)
{
#pragma pack(push, 1)
    /* Locals by stack slot: see FRAME UNION in lib/codegen.h. */
    union {
        unsigned char storage[64];
        PsxMatrix rotMatrix;
        struct { unsigned char pad_to_20[0x20]; BattleFxExpandingFadeRing *fadeSlot; };
        struct { unsigned char pad_to_24[0x24]; SVECTOR rotX; };
        struct { unsigned char pad_to_2C[0x2C]; BattleFxModelDraw *drawDesc; };
        struct { unsigned char pad_to_30[0x30]; VECTOR scaleX; };
    } frame;
#pragma pack(pop)

    frame.fadeSlot = (BattleFxExpandingFadeRing *)BATTLE_CURRENT_TASK_SLOT;
    frame.rotX.vx = 0;
    frame.rotX.vy = 0;
    frame.rotX.vz = 0;
    RotMatrixXYZ(&frame.rotX, &frame.rotMatrix);
    frame.rotMatrix.t[0] = frame.fadeSlot->posX;
    frame.rotMatrix.t[1] = frame.fadeSlot->posY;
    frame.rotMatrix.t[2] = frame.fadeSlot->posZ;
    frame.scaleX.vz = frame.fadeSlot->radius;
    frame.scaleX.vy = frame.scaleX.vz;
    frame.scaleX.vx = frame.scaleX.vy;
    ScaleMatrix(&frame.rotMatrix, &frame.scaleX);
    MultiplyMatrix(g_BattleCameraTransform.matrix, &frame.rotMatrix, &frame.rotMatrix);
    SetRotMatrix(&frame.rotMatrix);
    SetTransMatrix(&frame.rotMatrix);
    frame.drawDesc = (BattleFxModelDraw *)Gfx_GetPsxScratchpadPtr(0);
    frame.drawDesc->modelGroup = Gfx_ModelTableGetRenderObject(7, g_BattleLimitTifaLoadedResTable);
    frame.drawDesc->flags = 0x88;
    frame.drawDesc->uvScroll = 0;
    frame.drawDesc->fadeLevel = 0;
    frame.drawDesc->stateFlags = 0;
    frame.drawDesc->texturePageBits = 0;
    if (frame.fadeSlot->frame >= frame.fadeSlot->startFrame) {
        frame.drawDesc->fadeLevel = 4096 / (frame.fadeSlot->endFrame - frame.fadeSlot->startFrame) * (frame.fadeSlot->frame - frame.fadeSlot->startFrame);
    }
    SetDrawColorRGB(0, 0, 0);
    g_BattleLimitTifaDrawListHandle2 = BattleFx_SubmitModelDraw(frame.drawDesc, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleLimitTifaDrawListHandle2);
    if (frame.fadeSlot->frame >= frame.fadeSlot->endFrame) {
        frame.fadeSlot->ownerSlot = BATTLE_TASK_FREE;
    }
    if (g_BattleIsPaused != 0) {
        return;
    }
    frame.fadeSlot->radius += frame.fadeSlot->radiusSpeed;
    (frame.fadeSlot->frame)++;
}

/*
 * Returns when paused. At age zero saves the selected actor position/rotation and flag bits, sets
 * flags 0x11, and records other actors sharing its X/Z while setting their flags. At age one
 * computes attachment-derived anchor, rotation axis and signed angle step, then repeats anchor
 * computation in the shared continuation. Later calls rotate the actor around the saved anchor,
 * move it toward the attachment, and copy position/rotation to the recorded peers; rotation
 * advances only before age 15. At age at least 47 restores the saved position/rotation to the
 * actor and all peers, clears only flag bits absent in each saved flag byte, and retires, then
 * increments age. Peers receive the selected actor saved transform rather than individually saved
 * transforms.
 */
// FUNCTION: FF7 0x004e50ca
void __cdecl Battle_EffectProgram4ActorOrbitTask(void)
{
#pragma pack(push, 1)
    /* Locals by stack slot: see FRAME UNION in lib/codegen.h. */
    union {
        unsigned char storage[104];
        PsxMatrix rotMatrix;
        struct { unsigned char pad_to_20[0x20]; BattleFxActorOrbit *orbitSlot; };
        struct { unsigned char pad_to_28[0x28]; int tmpDot; };
        struct { unsigned char pad_to_2C[0x2C]; int recordIndex; };
        struct { unsigned char pad_to_30[0x30]; short anchorX; };
        struct { unsigned char pad_to_32[0x32]; short anchorY; };
        struct { unsigned char pad_to_34[0x34]; short anchorZ; };
        struct { unsigned char pad_to_38[0x38]; int posX; };
        struct { unsigned char pad_to_3A[0x3A]; short posY; };
        struct { unsigned char pad_to_3C[0x3C]; int posZ; };
        struct { unsigned char pad_to_60[0x60]; SVECTOR rotatedX; };
    } frame;
#pragma pack(pop)

    if (g_BattleIsPaused != 0) {
        return;
    }
    frame.orbitSlot = (BattleFxActorOrbit *)BATTLE_CURRENT_TASK_SLOT;
    if (frame.orbitSlot->phase == 0) {
        g_BattleLimitTifaTargetPos1.pair = *(Int64Pair *)&g_BattleActorRecords[frame.orbitSlot->actorIndex].posX;
        g_BattleLimitTifaTargetPos2 = *(Int64Pair *)&g_BattleActorRecords[frame.orbitSlot->actorIndex].rotX;
        g_BattleLimitTifaTargetState = g_BattleActorRecords[frame.orbitSlot->actorIndex].drawFlags;
        g_BattleActorRecords[frame.orbitSlot->actorIndex].yaw = g_BattleActorRecords[frame.orbitSlot->actorIndex].facing;
        g_BattleActorRecords[frame.orbitSlot->actorIndex].drawFlags |= 0x11;
        frame.recordIndex = 0;
        for (g_BattleLimitTifaTargetLoopIndex = 0; frame.recordIndex < 10; frame.recordIndex++) {
            if (frame.recordIndex == frame.orbitSlot->actorIndex) {
                continue;
            }
            if (g_BattleActorRecords[frame.recordIndex].posX != g_BattleLimitTifaTargetPos1.x) {
                continue;
            }
            if (g_BattleActorRecords[frame.recordIndex].posZ != g_BattleLimitTifaTargetPos1.z) {
                continue;
            }
            g_BattleLimitTifaActorActiveStates[frame.recordIndex] = g_BattleActorRecords[frame.recordIndex].drawFlags;
            g_BattleActorRecords[frame.recordIndex].drawFlags |= 0x11;
            g_BattleLimitTifaSortedTargetIndices[g_BattleLimitTifaTargetLoopIndex] = frame.recordIndex;
            g_BattleLimitTifaTargetLoopIndex++;
        }
        (frame.orbitSlot->phase)++;
    } else {
        if (frame.orbitSlot->phase == 1) {
            frame.anchorX = 0;
            frame.anchorY = 0;
            frame.anchorZ = -100;
            Battle_ComputeAttachPointCameraOffset(g_BattleLimitTifaActorIdx, 0x20, &frame.anchorX, (short *)&g_BattleLimitTifaAttachPos);
            Battle_GetBoneWorldPos(g_BattleLimitTifaActorIdx, 0x1C, &frame.anchorX);
            *(short *)&g_BattleLimitTifaAttachPos += (short)((frame.anchorX - *(short *)&g_BattleLimitTifaAttachPos) / 4);
            ((BattleFxVertex *)&g_BattleLimitTifaAttachPos)->baseY += (short)((frame.anchorY - ((BattleFxVertex *)&g_BattleLimitTifaAttachPos)->baseY) / 4);
            ((BattleFxVertex *)&g_BattleLimitTifaAttachPos)->baseZ += (short)((frame.anchorZ - ((BattleFxVertex *)&g_BattleLimitTifaAttachPos)->baseZ) / 4);
            Battle_GetBoneWorldPos(frame.orbitSlot->actorIndex, g_BattleActorRecords[frame.orbitSlot->actorIndex].altBone, &g_BattleLimitTifaTargetBonePos[0]);
            g_BattleLimitTifaBasisVec1[0] = 0;
            g_BattleLimitTifaBasisVec1[1] = 0x1000;
            g_BattleLimitTifaBasisVec1[2] = 0;
            g_BattleLimitTifaBasisVec2[0] = 0;
            g_BattleLimitTifaBasisVec2[1] = g_BattleLimitTifaTargetBonePos[1] - g_BattleLimitTifaTargetPos1.y;
            g_BattleLimitTifaBasisVec2[2] = g_BattleLimitTifaTargetBonePos[2] - g_BattleLimitTifaTargetPos1.z;
            if (g_BattleLimitTifaBasisVec2[2] == 0) {
                g_BattleLimitTifaBasisVec2[2] = 0xFFFFFFFF;
            }
            NormalizeVectorFixed(&g_BattleLimitTifaBasisVec2[0], &g_BattleLimitTifaNormalVec2[0]);
            frame.recordIndex = ComputeAngleBetweenVectors((VECTOR *)(&g_BattleLimitTifaNormalVec2[0]), (VECTOR *)(&g_BattleLimitTifaBasisVec1[0]), (VECTOR *)(&g_BattleLimitTifaCrossVec[0]));
            g_BattleLimitTifaDeltaVec[0] = g_BattleActorRecords[g_BattleLimitTifaActorIdx].posX - g_BattleLimitTifaTargetPos1.x;
            g_BattleLimitTifaDeltaVec[1] = g_BattleActorRecords[g_BattleLimitTifaActorIdx].posY;
            g_BattleLimitTifaDeltaVec[2] = g_BattleActorRecords[g_BattleLimitTifaActorIdx].posZ - g_BattleLimitTifaTargetPos1.z;
            NormalizeVectorFixed(&g_BattleLimitTifaDeltaVec[0], &g_BattleLimitTifaNormalVec1[0]);
            frame.tmpDot = g_BattleLimitTifaDeltaVec[1] * g_BattleLimitTifaBasisVec2[1] + g_BattleLimitTifaDeltaVec[2] * g_BattleLimitTifaBasisVec2[2];
            if (frame.tmpDot <= 0) {
                g_BattleLimitTifaCrossVec[0] = -g_BattleLimitTifaCrossVec[0];
                g_BattleLimitTifaCrossVec[1] = -g_BattleLimitTifaCrossVec[1];
                g_BattleLimitTifaCrossVec[2] = -g_BattleLimitTifaCrossVec[2];
                frame.recordIndex = 4096 - frame.recordIndex;
                g_BattleLimitTifaRelativeVec.flag = 1;
            } else {
                g_BattleLimitTifaRelativeVec.flag = 0;
            }
            frame.orbitSlot->rotStepX = frame.recordIndex / 14;
        }
        frame.anchorX = 0;
        frame.anchorY = 0;
        frame.anchorZ = -100;
        Battle_ComputeAttachPointCameraOffset(g_BattleLimitTifaActorIdx, 0x20, &frame.anchorX, (short *)&g_BattleLimitTifaAttachPos);
        Battle_GetBoneWorldPos(g_BattleLimitTifaActorIdx, 0x1C, &frame.anchorX);
        *(short *)&g_BattleLimitTifaAttachPos += (short)((frame.anchorX - *(short *)&g_BattleLimitTifaAttachPos) / 4);
        ((BattleFxVertex *)&g_BattleLimitTifaAttachPos)->baseY += (short)((frame.anchorY - ((BattleFxVertex *)&g_BattleLimitTifaAttachPos)->baseY) / 4);
        ((BattleFxVertex *)&g_BattleLimitTifaAttachPos)->baseZ += (short)((frame.anchorZ - ((BattleFxVertex *)&g_BattleLimitTifaAttachPos)->baseZ) / 4);
        g_BattleLimitTifaRelativeVec.x = *(short *)&g_BattleLimitTifaAttachPos - g_BattleLimitTifaTargetBonePos[0];
        g_BattleLimitTifaRelativeVec.y = ((BattleFxVertex *)&g_BattleLimitTifaAttachPos)->baseY - g_BattleLimitTifaTargetBonePos[1];
        g_BattleLimitTifaRelativeVec.z = ((BattleFxVertex *)&g_BattleLimitTifaAttachPos)->baseZ - g_BattleLimitTifaTargetBonePos[2];
        if (frame.orbitSlot->phase < 15) {
            g_BattleActorRecords[frame.orbitSlot->actorIndex].rotX += frame.orbitSlot->rotStepX;
        }
        Gte_BuildAxisAngleMatrix(g_BattleActorRecords[frame.orbitSlot->actorIndex].rotX, &frame.rotMatrix, (VECTOR *)(&g_BattleLimitTifaCrossVec[0]));
        frame.anchorX = g_BattleLimitTifaTargetBonePos[0] - g_BattleLimitTifaTargetPos1.x;
        frame.anchorY = g_BattleLimitTifaTargetBonePos[1] - g_BattleLimitTifaTargetPos1.y;
        frame.anchorZ = g_BattleLimitTifaTargetBonePos[2] - g_BattleLimitTifaTargetPos1.z;
        TransformVectorToInt16(&frame.rotMatrix, &frame.anchorX, &frame.rotatedX.vx);
        *(short *)&frame.posX = g_BattleLimitTifaTargetPos1.x + frame.anchorX - frame.rotatedX.vx + g_BattleLimitTifaRelativeVec.x;
        frame.posY = g_BattleLimitTifaTargetPos1.y + frame.anchorY - frame.rotatedX.vy + g_BattleLimitTifaRelativeVec.y;
        *(short *)&frame.posZ = g_BattleLimitTifaTargetPos1.z + frame.anchorZ - frame.rotatedX.vz + g_BattleLimitTifaRelativeVec.z;
        *(Int64Pair *)&g_BattleActorRecords[frame.orbitSlot->actorIndex].posX = *(Int64Pair *)(&frame.posX);
        for (frame.recordIndex = 0; frame.recordIndex < g_BattleLimitTifaTargetLoopIndex; frame.recordIndex++) {
            *(Int64Pair *)&g_BattleActorRecords[g_BattleLimitTifaSortedTargetIndices[frame.recordIndex]].posX = *(Int64Pair *)&g_BattleActorRecords[frame.orbitSlot->actorIndex].posX;
            *(Int64Pair *)&g_BattleActorRecords[g_BattleLimitTifaSortedTargetIndices[frame.recordIndex]].rotX = *(Int64Pair *)&g_BattleActorRecords[frame.orbitSlot->actorIndex].rotX;
        }
        if (frame.orbitSlot->phase >= 47) {
            *(Int64Pair *)&g_BattleActorRecords[frame.orbitSlot->actorIndex].posX = g_BattleLimitTifaTargetPos1.pair;
            *(Int64Pair *)&g_BattleActorRecords[frame.orbitSlot->actorIndex].rotX = g_BattleLimitTifaTargetPos2;
            if ((g_BattleLimitTifaTargetState & 0x10) == 0) {
                g_BattleActorRecords[frame.orbitSlot->actorIndex].drawFlags &= 0xEF;
            }
            if ((g_BattleLimitTifaTargetState & 1) == 0) {
                g_BattleActorRecords[frame.orbitSlot->actorIndex].drawFlags &= 0xFE;
            }
            frame.orbitSlot->ownerSlot = BATTLE_TASK_FREE;
            for (frame.recordIndex = 0; frame.recordIndex < g_BattleLimitTifaTargetLoopIndex; frame.recordIndex++) {
                frame.tmpDot = g_BattleLimitTifaSortedTargetIndices[frame.recordIndex];
                *(Int64Pair *)&g_BattleActorRecords[frame.tmpDot].posX = g_BattleLimitTifaTargetPos1.pair;
                *(Int64Pair *)&g_BattleActorRecords[frame.tmpDot].rotX = g_BattleLimitTifaTargetPos2;
                if ((g_BattleLimitTifaActorActiveStates[frame.tmpDot] & 0x10) == 0) {
                    g_BattleActorRecords[frame.tmpDot].drawFlags &= 0xEF;
                }
                if ((g_BattleLimitTifaActorActiveStates[frame.tmpDot] & 1) == 0) {
                    g_BattleActorRecords[frame.tmpDot].drawFlags &= 0xFE;
                }
            }
        }
        (frame.orbitSlot->phase)++;
    }
}

/*
 * Returns when paused and refreshes an actor bone position. At age 10 clamps actor size, stores it
 * and starts three scaled effects behind the actor with different motion and fade parameters, then
 * plays a sound. Ages 10 through 13 each spawn eighteen randomized vertical particles using
 * clamped actor dimensions. During a table-defined age interval, six equality tests spawn further
 * effects at randomized X/Z and table-selected Y. Ages 10 and 16 start an actor scale ramp and
 * helper; age 11 dispatches a typed actor record. Retires at age at least 23, then increments age.
 * The first spawned Y is modified without being explicitly initialized here.
 */
// FUNCTION: FF7 0x004e5962
void __cdecl Battle_EffectProgram5Step(void)
{
    int heading;
    int hRange;
    int spreadX;
    int ofsDistance;
    int sizeVal;
    int selBlockPtr;
    int riseAccel;
    int upSpeed;
    BattleFxTifaParticle *tifaParticle;
    BattleFxLimitTifaFadeParticle *pFadeChild;
    BattleFxEffectProgram *currentSlot;

    if (g_BattleIsPaused != 0) {
        return;
    }
    currentSlot = (BattleFxEffectProgram *)BATTLE_CURRENT_TASK_SLOT;
    selBlockPtr = Gfx_GetPsxScratchpadPtr(0);
    Battle_GetBoneWorldPos(g_BattleLimitTifaActorIdx, 1, &g_BattleLimitTifaActorBonePos.x);
    if (currentSlot->step == 10) {
        heading = g_BattleActorRecords[g_BattleLimitTifaActorIdx].yaw;
        sizeVal = g_BattleActorRecords[g_BattleLimitTifaActorIdx].radius + 50;
        if (sizeVal > 1600) {
            sizeVal = 1600;
        }
        if (sizeVal < 256) {
            sizeVal = 256;
        }
        currentSlot->offset = sizeVal;
        pFadeChild = (BattleFxLimitTifaFadeParticle *)BATTLE_NEW_TASK_SLOT(Battle_EffectProgram5AnimatedFadeModelTask);
        ofsDistance = -(sizeVal * 300 / 256);
        pFadeChild->posX = g_BattleLimitTifaActorBonePos.x + (ofsDistance * SinFixed(heading) >> 12);
        pFadeChild->posZ = g_BattleLimitTifaActorBonePos.z + (ofsDistance * CosFixed(heading) >> 12);
        pFadeChild->posY -= (short)(sizeVal * 400 / 256);
        pFadeChild->velocityX = (g_BattleLimitTifaActorBonePos.x - pFadeChild->posX) / 20;
        pFadeChild->velocityY = sizeVal * -480 / 256;
        pFadeChild->velocityZ = (g_BattleLimitTifaActorBonePos.z - pFadeChild->posZ) / 20;
        pFadeChild->accelY = sizeVal * 60 / 256;
        pFadeChild->scale = (sizeVal << 12) / 256;
        pFadeChild->angle = 0;
        pFadeChild->angularVelocity = 5;
        pFadeChild->lifetime = 20;
        pFadeChild->phase = 0xE;
        tifaParticle = (BattleFxTifaParticle *)BATTLE_NEW_TASK_SLOT(Battle_EffectProgram5GrowingStretchFadeModelTask);
        ofsDistance = -(sizeVal * 300 / 256);
        tifaParticle->posX = g_BattleLimitTifaActorBonePos.x + (ofsDistance * SinFixed(heading) >> 12);
        tifaParticle->posY = 0;
        tifaParticle->posZ = g_BattleLimitTifaActorBonePos.z + (ofsDistance * CosFixed(heading) >> 12);
        tifaParticle->speed = (sizeVal << 12) / 750;
        tifaParticle->velocityY = tifaParticle->speed / 3;
        tifaParticle->velocityX = tifaParticle->velocityY;
        tifaParticle->verticalSpeed = -(tifaParticle->speed / 24);
        tifaParticle->lifetime = 20;
        tifaParticle->stepTimer = 14;
        tifaParticle = (BattleFxTifaParticle *)BATTLE_NEW_TASK_SLOT(Battle_EffectProgram5GrowingFadeModelTask);
        ofsDistance = -(sizeVal * 300 / 256);
        tifaParticle->posX = g_BattleLimitTifaActorBonePos.x + (ofsDistance * SinFixed(heading) >> 12);
        tifaParticle->posY = 0;
        tifaParticle->posZ = g_BattleLimitTifaActorBonePos.z + (ofsDistance * CosFixed(heading) >> 12);
        tifaParticle->velocityY = (sizeVal << 12) / 450 / 3;
        tifaParticle->velocityX = tifaParticle->velocityY;
        tifaParticle->lifetime = 20;
        tifaParticle->stepTimer = 14;
        Battle_DispatchSfxOpcodeDirect(SOUND_SFX_PLAY_1, Battle_ComputeScreenPanFromPosition(&g_BattleLimitTifaActorBonePos), 0x196);
    }
    if (currentSlot->step >= 10 && currentSlot->step <= 13) {
        heading = g_BattleActorRecords[g_BattleLimitTifaActorIdx].yaw;
        sizeVal = g_BattleActorRecords[g_BattleLimitTifaActorIdx].radius;
        if (sizeVal > 1266) {
            sizeVal = 1266;
        }
        if (sizeVal < 256) {
            sizeVal = 256;
        }
        ofsDistance = -(currentSlot->offset * 300 / 256);
        g_BattleLimitTifaTargetCentroidPair.x = g_BattleLimitTifaActorBonePos.x + (ofsDistance * SinFixed(heading) >> 12);
        g_BattleLimitTifaTargetCentroidPair.z = g_BattleLimitTifaActorBonePos.z + (ofsDistance * CosFixed(heading) >> 12);
        spreadX = sizeVal * 580 / 256;
        upSpeed = sizeVal * 470 / 256;
        riseAccel = sizeVal * 58 / 256;
        hRange = sizeVal * 300 / 256;
        for (heading = 0; heading < 0x12; heading++) {
            pFadeChild = (BattleFxLimitTifaFadeParticle *)BATTLE_NEW_TASK_SLOT(Battle_EffectProgram5RisingFadeSpriteTask);
            pFadeChild->posX = g_BattleLimitTifaTargetCentroidPair.x + rand() % (spreadX << 1) - spreadX;
            pFadeChild->posY = -(rand() % hRange);
            pFadeChild->posZ = g_BattleLimitTifaTargetCentroidPair.z + rand() % (spreadX << 1) - spreadX;
            pFadeChild->velocityY = -(upSpeed + rand() % (upSpeed >> 2));
            pFadeChild->accelY = riseAccel + rand() % (riseAccel >> 2);
            ofsDistance = rand() % 1280 + 1792;
            pFadeChild->scale = ((sizeVal << 11) / 256) * ofsDistance >> 12;
            pFadeChild->lifetime = 10;
            pFadeChild->phase = rand() % 4;
        }
    }
    if (currentSlot->step >= g_BattleLimitTifaStepIndices[0] && currentSlot->step <= g_BattleLimitTifaStepIndices[5]) {
        Battle_GetBoneWorldPos(currentSlot->battlerIndex, g_BattleActorRecords[currentSlot->battlerIndex].targetBone, &g_BattleLimitTifaTargetCentroidPair.x);
        for (heading = 0; heading < 6; heading++) {
            if (currentSlot->step == g_BattleLimitTifaStepIndices[heading]) {
                tifaParticle = (BattleFxTifaParticle *)BATTLE_NEW_TASK_SLOT(Battle_EffectProgramTableScaledBillboardModelTask);
                tifaParticle->posX = g_BattleLimitTifaTargetCentroidPair.x + rand() % 500 + -250;
                tifaParticle->posY = *(short *)&g_BattleLimitTifaHeightDeltas[heading];
                tifaParticle->posZ = g_BattleLimitTifaTargetCentroidPair.z + rand() % 500 + -250;
                sizeVal = rand() % 1024 + 3328;
                tifaParticle->velocityX = sizeVal * 0x999 >> 12;
            }
        }
    }
    if (currentSlot->step == 10 || currentSlot->step == 16) {
        Battle_SpawnActorScaleRampTask(g_BattleLimitTifaActorIdx);
        Battle_EffectProgramSpawnBoneWorldSpritePair(1);
    }
    if (currentSlot->step == 11) {
        Battle_PostActorHitOrHurtMessage(currentSlot->battlerIndex);
    }
    if (currentSlot->step >= 23) {
        currentSlot->ownerSlot = BATTLE_TASK_FREE;
    }
    (currentSlot->step)++;
}

/*
 * Before the stored delay, advances age only while unpaused and emits nothing. Afterward draws a
 * billboard sprite with grayscale byte 128 minus sixteen times age beyond two, then retires at age
 * at least lifetime before checking pause. When unpaused, integrates Y, adds acceleration to
 * vertical velocity, halves positive velocity, grows acceleration by its arithmetic thirty-second
 * and increments age. Color can wrap on byte conversion.
 */
// FUNCTION: FF7 0x004e6128
void __cdecl Battle_EffectProgram5RisingFadeSpriteTask(void)
{
    unsigned char grayLevel;
    BattleFxRisingFadeSprite *spriteRecordPtr;

    spriteRecordPtr = (BattleFxRisingFadeSprite *)BATTLE_CURRENT_TASK_SLOT;
    if (spriteRecordPtr->timer < spriteRecordPtr->lifetime) {
        if (g_BattleIsPaused == 0) {
            (spriteRecordPtr->timer)++;
        }
    } else {
        if (spriteRecordPtr->timer >= 2) {
            grayLevel = 0x80 - (spriteRecordPtr->timer - 2 << 4);
        } else {
            grayLevel = 0x80;
        }
        g_BattleLimitTifaQuadColors3.fadeHistoryNewest = grayLevel;
        g_BattleLimitTifaQuadColors3.fadeHistoryMiddle = g_BattleLimitTifaQuadColors3.fadeHistoryNewest;
        g_BattleLimitTifaQuadColors3.fadeHistoryOldest = g_BattleLimitTifaQuadColors3.fadeHistoryMiddle;
        BattleFx_InstallBillboardMatrix(&spriteRecordPtr->posX, (short)spriteRecordPtr->scale, -(spriteRecordPtr->scale >> 3));
        g_BattleLimitTifaDrawListHandle2 = BattleFx_SubmitSpriteDraw(&g_BattleLimitTifaQuadColors3, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleLimitTifaDrawListHandle2);
        if (spriteRecordPtr->timer >= spriteRecordPtr->delay) {
            spriteRecordPtr->ownerSlot = BATTLE_TASK_FREE;
        }
        if (g_BattleIsPaused != 0) {
            return;
        }
        spriteRecordPtr->height += spriteRecordPtr->riseSpeed;
        spriteRecordPtr->riseSpeed += spriteRecordPtr->riseAccel;
        if (spriteRecordPtr->riseSpeed > 0) {
            spriteRecordPtr->riseSpeed >>= 1;
        }
        spriteRecordPtr->riseAccel += (short)(spriteRecordPtr->riseAccel >> 5);
        (spriteRecordPtr->timer)++;
    }
}

/*
 * Builds a camera-composed uniformly scaled model at the slot position and submits table entry 10
 * with flag 8 and base shading 128/32. After fade start reduces the first shading value using
 * integer 128 divided by lifetime minus start times elapsed age. Draws and retires at lifetime
 * before pause. When unpaused grows scale by velocity, decays velocity by its arithmetic eighth
 * and increments age. Equal fade start and lifetime divide by zero.
 */
// FUNCTION: FF7 0x004e62a5
void __cdecl Battle_EffectProgram5GrowingFadeModelTask(void)
{
#pragma pack(push, 1)
    /* Locals by stack slot: see FRAME UNION in lib/codegen.h. */
    union {
        unsigned char storage[64];
        PsxMatrix rotMatrix;
        struct { unsigned char pad_to_20[0x20]; BattleFxGrowingFadeModel *growSlot; };
        struct { unsigned char pad_to_24[0x24]; SVECTOR rotX; };
        struct { unsigned char pad_to_2C[0x2C]; BattleFxModelDraw *drawDesc; };
        struct { unsigned char pad_to_30[0x30]; VECTOR scaleX; };
    } frame;
#pragma pack(pop)

    frame.growSlot = (BattleFxGrowingFadeModel *)BATTLE_CURRENT_TASK_SLOT;
    frame.rotX.vx = 0;
    frame.rotX.vy = 0;
    frame.rotX.vz = 0;
    RotMatrixXYZ(&frame.rotX, &frame.rotMatrix);
    frame.rotMatrix.t[0] = frame.growSlot->posX;
    frame.rotMatrix.t[1] = frame.growSlot->posY;
    frame.rotMatrix.t[2] = frame.growSlot->posZ;
    frame.scaleX.vz = frame.growSlot->scale;
    frame.scaleX.vy = frame.scaleX.vz;
    frame.scaleX.vx = frame.scaleX.vy;
    ScaleMatrix(&frame.rotMatrix, &frame.scaleX);
    MultiplyMatrix(g_BattleCameraTransform.matrix, &frame.rotMatrix, &frame.rotMatrix);
    SetRotMatrix(&frame.rotMatrix);
    SetTransMatrix(&frame.rotMatrix);
    frame.drawDesc = (BattleFxModelDraw *)Gfx_GetPsxScratchpadPtr(0);
    frame.drawDesc->modelGroup = Gfx_ModelTableGetRenderObject(10, g_BattleLimitTifaLoadedResTable);
    frame.drawDesc->flags = 8;
    frame.drawDesc->uvScroll = 0;
    frame.drawDesc->fadeLevel = 128;
    frame.drawDesc->stateFlags = 0x20;
    frame.drawDesc->texturePageBits = 0;
    if (frame.growSlot->timer >= frame.growSlot->fadeStart) {
        frame.drawDesc->fadeLevel = 128 - 128 / (frame.growSlot->fadeEnd - frame.growSlot->fadeStart) * (frame.growSlot->timer - frame.growSlot->fadeStart);
    }
    g_BattleLimitTifaDrawListHandle2 = BattleFx_SubmitModelDraw(frame.drawDesc, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleLimitTifaDrawListHandle2);
    if (frame.growSlot->timer >= frame.growSlot->fadeEnd) {
        frame.growSlot->ownerSlot = BATTLE_TASK_FREE;
    }
    if (g_BattleIsPaused != 0) {
        return;
    }
    frame.growSlot->scale += frame.growSlot->scaleStep;
    frame.growSlot->scaleStep -= (short)(frame.growSlot->scaleStep >> 3);
    (frame.growSlot->timer)++;
}

/*
 * Builds a camera-composed model at the slot position with equal X/Z scale and separately stored Y
 * scale, and submits table entry 9 with flag 8 and base shading 128/32. After fade start reduces
 * shading using integer 128 divided by lifetime minus start times elapsed age. Draws and retires
 * before pause. When unpaused grows X/Z scale, decays its velocity by an arithmetic eighth,
 * advances Y scale by its own velocity and increments age.
 */
// FUNCTION: FF7 0x004e647d
void __cdecl Battle_EffectProgram5GrowingStretchFadeModelTask(void)
{
#pragma pack(push, 1)
    /* Locals by stack slot: see FRAME UNION in lib/codegen.h. */
    union {
        unsigned char storage[64];
        PsxMatrix rotMatrix;
        struct { unsigned char pad_to_20[0x20]; BattleFxStretchFadeSlot *stretchSlot; };
        struct { unsigned char pad_to_24[0x24]; SVECTOR rotX; };
        struct { unsigned char pad_to_2C[0x2C]; BattleFxModelDraw *drawDesc; };
        struct { unsigned char pad_to_30[0x30]; VECTOR scaleX; };
    } frame;
#pragma pack(pop)

    frame.stretchSlot = (BattleFxStretchFadeSlot *)BATTLE_CURRENT_TASK_SLOT;
    frame.rotX.vx = 0;
    frame.rotX.vy = 0;
    frame.rotX.vz = 0;
    RotMatrixXYZ(&frame.rotX, &frame.rotMatrix);
    frame.rotMatrix.t[0] = frame.stretchSlot->posX;
    frame.rotMatrix.t[1] = frame.stretchSlot->posY;
    frame.rotMatrix.t[2] = frame.stretchSlot->posZ;
    frame.scaleX.vz = frame.stretchSlot->scaleXZ;
    frame.scaleX.vx = frame.scaleX.vz;
    frame.scaleX.vy = frame.stretchSlot->scaleY;
    ScaleMatrix(&frame.rotMatrix, &frame.scaleX);
    MultiplyMatrix(g_BattleCameraTransform.matrix, &frame.rotMatrix, &frame.rotMatrix);
    SetRotMatrix(&frame.rotMatrix);
    SetTransMatrix(&frame.rotMatrix);
    frame.drawDesc = (BattleFxModelDraw *)Gfx_GetPsxScratchpadPtr(0);
    frame.drawDesc->modelGroup = Gfx_ModelTableGetRenderObject(9, g_BattleLimitTifaLoadedResTable);
    frame.drawDesc->flags = 8;
    frame.drawDesc->uvScroll = 0;
    frame.drawDesc->fadeLevel = 128;
    frame.drawDesc->stateFlags = 0x20;
    frame.drawDesc->texturePageBits = 0;
    if (frame.stretchSlot->timer >= frame.stretchSlot->fadeStart) {
        frame.drawDesc->fadeLevel = 128 - 128 / (frame.stretchSlot->fadeEnd - frame.stretchSlot->fadeStart) * (frame.stretchSlot->timer - frame.stretchSlot->fadeStart);
    }
    g_BattleLimitTifaDrawListHandle2 = BattleFx_SubmitModelDraw(frame.drawDesc, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleLimitTifaDrawListHandle2);
    if (frame.stretchSlot->timer >= frame.stretchSlot->fadeEnd) {
        frame.stretchSlot->ownerSlot = BATTLE_TASK_FREE;
    }
    if (g_BattleIsPaused != 0) {
        return;
    }
    frame.stretchSlot->scaleXZ += frame.stretchSlot->scaleXZVelocity;
    frame.stretchSlot->scaleXZVelocity -= (short)(frame.stretchSlot->scaleXZVelocity >> 3);
    frame.stretchSlot->scaleY += frame.stretchSlot->scaleYVelocity;
    (frame.stretchSlot->timer)++;
}

/*
 * Builds rotation from slot angle and actor heading plus 0x800, applies uniform scale and
 * translation and installs its camera composition. Selects an animation table entry using age
 * capped above at 12, builds a draw record, and calls the model helper with a lifetime-based fade
 * fraction. Draws and retires before pause. When unpaused integrates XYZ and vertical
 * acceleration, quarters positive vertical velocity, increases acceleration by one-fourteenth, and
 * from age 8 advances angle and its acceleration before incrementing age. Negative ages are not
 * capped; equal fade start and lifetime divide by zero.
 */
// FUNCTION: FF7 0x004e666e
void __cdecl Battle_EffectProgram5AnimatedFadeModelTask(void)
{
#pragma pack(push, 1)
    /* Locals by stack slot: see FRAME UNION in lib/codegen.h. */
    union {
        unsigned char storage[76];
        int animFrame;
        struct { unsigned char pad_to_4[0x4]; PsxMatrix rotMatrix; };
        struct { unsigned char pad_to_24[0x24]; BattleFxAnimatedFadeModel *animSlot; };
        struct { unsigned char pad_to_28[0x28]; BattleFxProgram5Context *drawCtx; };
        struct { unsigned char pad_to_2C[0x2C]; SVECTOR angle; };
        struct { unsigned char pad_to_38[0x38]; VECTOR scaleX; };
        struct { unsigned char pad_to_48[0x48]; int fadeLevel; };
    } frame;
#pragma pack(pop)

    frame.animSlot = (BattleFxAnimatedFadeModel *)BATTLE_CURRENT_TASK_SLOT;
    frame.angle.vx = frame.animSlot->angleX;
    frame.angle.vy = g_BattleActorRecords[g_BattleLimitTifaActorIdx].yaw + 0x800;
    frame.angle.vz = 0;
    RotMatrix(&frame.angle, &frame.rotMatrix);
    frame.rotMatrix.t[0] = frame.animSlot->posX;
    frame.rotMatrix.t[1] = frame.animSlot->posY;
    frame.rotMatrix.t[2] = frame.animSlot->posZ;
    frame.scaleX.vz = frame.animSlot->scale;
    frame.scaleX.vy = frame.scaleX.vz;
    frame.scaleX.vx = frame.scaleX.vy;
    ScaleMatrix(&frame.rotMatrix, &frame.scaleX);
    MultiplyMatrix(g_BattleCameraTransform.matrix, &frame.rotMatrix, &frame.rotMatrix);
    SetRotMatrix(&frame.rotMatrix);
    SetTransMatrix(&frame.rotMatrix);
    RefreshGlobalTransformState();
    frame.drawCtx = (BattleFxProgram5Context *)Gfx_GetPsxScratchpadPtr(0);
    if (frame.animSlot->frame > 12) {
        frame.animFrame = 12;
    } else {
        frame.animFrame = frame.animSlot->frame;
    }
    frame.drawCtx->frameData = g_BattleLimitTifaFramePointers[frame.animFrame];
    frame.drawCtx->polygonBlob = (int)g_BattleLimitTifaPolygonBlob;
    frame.drawCtx->drawListHandle = g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED;
    frame.drawCtx->drawMode = 0xC;
    frame.drawCtx->drawListHandle2 = g_BattleLimitTifaDrawListHandle2;
    frame.drawCtx->drawListHandle2 = g_BattleLimitTifaDrawListHandle2;
    if (frame.animSlot->frame >= frame.animSlot->fadeStart) {
        frame.fadeLevel = 4096 / (frame.animSlot->fadeEnd - frame.animSlot->fadeStart) * (frame.animSlot->frame - frame.animSlot->fadeStart);
    } else {
        frame.fadeLevel = 0;
    }
    SetDrawColorRGB(0, 0, 0);
    g_BattleLimitTifaDrawListHandle2 = Battle_EffectProgram5DrawPsxModel(frame.drawCtx, frame.fadeLevel);
    if (frame.animSlot->frame >= frame.animSlot->fadeEnd) {
        frame.animSlot->ownerSlot = BATTLE_TASK_FREE;
    }
    if (g_BattleIsPaused != 0) {
        return;
    }
    frame.animSlot->posX += frame.animSlot->velocityX;
    frame.animSlot->posY += frame.animSlot->velocityY;
    frame.animSlot->posZ += frame.animSlot->velocityZ;
    frame.animSlot->velocityY += frame.animSlot->accelY;
    if (frame.animSlot->velocityY > 0) {
        frame.animSlot->velocityY >>= 2;
    }
    frame.animSlot->accelY += (short)(frame.animSlot->accelY / 14);
    if (frame.animSlot->frame >= 8) {
        frame.animSlot->angleX += frame.animSlot->angleXVelocity;
        frame.animSlot->angleXVelocity += 5;
    }
    (frame.animSlot->frame)++;
}

/*
 * Locates the header after modelData's polygon blob, stores its high-word mask in
 * modelData->highWordMask, skips eight bytes, draws the triangles with
 * Battle_EffectProgram5DrawPsxGouraudTriangles(modelData, transformMatrix, ...) and returns the
 * pointer past them.
 */
// FUNCTION: FF7 0x004e691f
int __cdecl Battle_EffectProgram5DrawPsxModel(BattleFxProgram5Context *modelData, int transformMatrix)
{
    int headerPtr;
    int frameData;

    frameData = modelData->frameData;
    headerPtr = 4 + modelData->polygonBlob + *(int *)modelData->polygonBlob;
    modelData->highWordMask = *(int *)headerPtr & 0xFFFF0000;
    headerPtr += 4;
    headerPtr += 4;
    headerPtr = Battle_EffectProgram5DrawPsxGouraudTriangles(modelData, frameData, headerPtr, transformMatrix);
    return modelData->drawListHandle2;
}

/*
 * Walks the triangle list at triangles (a count word, then 0x14-byte records) and draws each. Per
 * triangle it passes the three vertices at vertices plus the record's vertex offsets to
 * StoreDeferredDrawArgs then ApplyDeferredDrawArgs, stores the front-facing test in context->count,
 * and when it is positive reads the ordering depth into context->orderingDepth, shades the record's
 * three vertex colours into context's Gouraud primitive with blend blendMode, sets the primitive's
 * top tag byte to 6 and its code to 0x32 (blended) or 0x30, and draws it. Computes
 * 0xE - context->drawMode into a local it never reads. Returns the walk pointer just past the last
 * triangle.
 */
// FUNCTION: FF7 0x004e698a
int __cdecl Battle_EffectProgram5DrawPsxGouraudTriangles(BattleFxProgram5Context *context, int vertices, int triangles, int blendMode)
{
    int modeDelta;
    int triCursor;
    int triCnt;
    int unusedWord; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    int triangleIndex;
    BattleEffectGouraudPrim *pGouraudPrim;

    triCnt = *(int *)triangles;
    modeDelta = 0xE - context->drawMode;
    triCursor = triangles + 4;
    pGouraudPrim = (BattleEffectGouraudPrim *)context->drawListHandle2;
    for (triangleIndex = 0; triangleIndex < triCnt; triangleIndex++, triCursor += 0x14) {
        StoreDeferredDrawArgs((void *)(vertices + ((BattleFxGouraudIndices *)triCursor)->vertexA), (void *)(vertices + ((BattleFxGouraudIndices *)triCursor)->vertexB), (void *)(vertices + ((BattleFxGouraudIndices *)triCursor)->vertexC));
        ApplyDeferredDrawArgs();
        Gfx_PsxStoreFrontFacing(&context->count);
        if (context->count > 0) {
            Gfx_ReadTransformOrderingDepth2(&context->orderingDepth);
            Gfx_ShadePsxTriVertexColors((CVECTOR *)(triCursor + 8), (CVECTOR *)(triCursor + 0xC), (CVECTOR *)(triCursor + 0x10), blendMode, (CVECTOR *)pGouraudPrim->color0Rgb, (CVECTOR *)&pGouraudPrim->color1, (CVECTOR *)&pGouraudPrim->color2);
            pGouraudPrim->tag = pGouraudPrim->tag & 0xFFFFFF | 0x6000000;
            if (blendMode != 0) {
                pGouraudPrim->gpuCode = 0x32;
            } else {
                pGouraudPrim->gpuCode = 0x30;
            }
            Gfx_DrawPsxPrimitive(pGouraudPrim);
        }
    }
    return triCursor;
}

/*
 * Returns when paused. Age zero starts actor motion; ages 9 and 31 play sounds. Age 45 starts an
 * actor-scaled effect and stores size capped above at 1900. Age 50 starts two oppositely rotating
 * effects and a third scaled effect at the saved position, plus a sound. Odd ages 51 through 59
 * spawn elevated fading effects with random sizes. Ages 28 and 58 start an actor scale ramp and
 * two helper operations; ages 49 through 56 alternate a shared matrix offset, and age 55
 * dispatches a typed actor record. At age at least 60 clears the offset and retires, then
 * increments age.
 */
// FUNCTION: FF7 0x004e6ab7
void __cdecl Battle_EffectProgram6Step(void)
{
    int rangeBytes;
    int data;
    int unused[2]; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    BattleFxProgram6Record *currentSlot;
    BattleFxProgram6Record *pChildRecord;

    if (g_BattleIsPaused != 0) {
        return;
    }
    currentSlot = (BattleFxProgram6Record *)BATTLE_CURRENT_TASK_SLOT;
    data = Gfx_GetPsxScratchpadPtr(0);
    if (currentSlot->step == 0) {
        pChildRecord = (BattleFxProgram6Record *)BATTLE_NEW_TASK_SLOT(Battle_EffectProgram6CarryTargetActorTask);
        pChildRecord->typeIndex = currentSlot->typeIndex;
    }
    if (currentSlot->step == 9) {
        Battle_DispatchSfxOpcodeDirect(SOUND_SFX_PLAY_1, Battle_ComputeScreenPanFromPosition(&g_BattleLimitTifaAttachPos), 0x15);
    } else if (currentSlot->step == 31) {
        Battle_DispatchSfxOpcodeDirect(SOUND_SFX_PLAY_1, Battle_ComputeScreenPanFromPosition(&g_BattleLimitTifaAttachPos), 0x21);
    }
    if (currentSlot->step == 45) {
        pChildRecord = (BattleFxProgram6Record *)BATTLE_NEW_TASK_SLOT(Battle_EffectProgram6AlignedModelTask);
        rangeBytes = g_BattleActorRecords[currentSlot->typeIndex].radius + 680;
        if (rangeBytes > 1900) {
            rangeBytes = 1900;
        }
        currentSlot->range = rangeBytes;
        pChildRecord->range = rangeBytes;
        pChildRecord->typeIndex = currentSlot->typeIndex;
        pChildRecord->duration = 5;
    }
    if (currentSlot->step == 50) {
        pChildRecord = (BattleFxProgram6Record *)BATTLE_NEW_TASK_SLOT(Battle_EffectProgram6SpinningGrowingFadeModelTask);
        pChildRecord->pos = g_BattleLimitTifaTargetPos1.pair;
        pChildRecord->posY = 0;
        pChildRecord->stepSize = (currentSlot->range << 12) / 900 / 3;
        pChildRecord->range = pChildRecord->stepSize;
        pChildRecord->angle = rand() % 0x1000;
        pChildRecord->speed = rand() % 180 + 262;
        pChildRecord->fadeLevel = 0;
        pChildRecord->duration = 18;
        pChildRecord->fadeStart = 12;
        pChildRecord = (BattleFxProgram6Record *)BATTLE_NEW_TASK_SLOT(Battle_EffectProgram6SpinningGrowingFadeModelTask);
        pChildRecord->pos = g_BattleLimitTifaTargetPos1.pair;
        pChildRecord->posY = 0;
        pChildRecord->stepSize = (currentSlot->range << 12) / 1100 / 3;
        pChildRecord->range = pChildRecord->stepSize;
        pChildRecord->angle = rand() % 0x1000;
        pChildRecord->speed = -(rand() % 180 + 262);
        pChildRecord->fadeLevel = 64;
        pChildRecord->duration = 18;
        pChildRecord->fadeStart = 12;
        pChildRecord = (BattleFxProgram6Record *)BATTLE_NEW_TASK_SLOT(Battle_EffectProgram6GrowingFadeModelTask);
        pChildRecord->pos = g_BattleLimitTifaTargetPos1.pair;
        pChildRecord->posY = 0;
        pChildRecord->stepSize = (currentSlot->range << 12) / 1130 / 3;
        pChildRecord->range = pChildRecord->stepSize;
        pChildRecord->duration = 18;
        pChildRecord->fadeStart = 12;
        Battle_DispatchSfxOpcodeDirect(SOUND_SFX_PLAY_1, Battle_ComputeScreenPanFromPosition(&g_BattleLimitTifaTargetPos1), 0xFA);
    }
    if (currentSlot->step >= 50 && currentSlot->step <= 60 && (currentSlot->step & 1) != 0) {
        pChildRecord = (BattleFxProgram6Record *)BATTLE_NEW_TASK_SLOT(Battle_EffectProgram6DecayingFadeModelTask);
        pChildRecord->posX = g_BattleLimitTifaTargetPos1.x;
        pChildRecord->posZ = g_BattleLimitTifaTargetPos1.z;
        rangeBytes = (currentSlot->step - 50) * (rand() % 55 + 190) + 290;
        pChildRecord->posY = -(currentSlot->range * rangeBytes / 800);
        rangeBytes = rand() % 300 + (currentSlot->step - 50) * (rand() % 25) + 220;
        pChildRecord->stepSize = ((currentSlot->range << 12) / rangeBytes) / 4;
        pChildRecord->range = pChildRecord->stepSize;
        pChildRecord->speed = 5;
        pChildRecord->duration = 10;
        pChildRecord->fadeStart = 4;
    }
    if (currentSlot->step == 28 || currentSlot->step == 58) {
        Battle_SpawnActorScaleRampTask(g_BattleLimitTifaActorIdx);
        Battle_EffectProgramSpawnBoneWorldSpritePair(1);
        Battle_EffectProgramSpawnBoneWorldSpritePair(0);
    }
    if (currentSlot->step >= 49 && currentSlot->step <= 56) {
        g_BattleCameraTransform.posY = (currentSlot->step & 1) * 250;
    }
    if (currentSlot->step == 55) {
        Battle_PostActorHitOrHurtMessage(currentSlot->typeIndex);
    }
    if (currentSlot->step >= 60) {
        g_BattleCameraTransform.posY = 0;
        currentSlot->ownerSlot = BATTLE_TASK_FREE;
    }
    (currentSlot->step)++;
}

/*
 * Draws camera-composed uniformly scaled table model 7 with descriptor flag 0x88 and black
 * shading. After fade start writes a lifetime-based blend, and retires at lifetime before the
 * pause return. When unpaused grows scale, reduces its velocity by velocity divided by the slot
 * decay divisor and increments age. Equal fade start and lifetime or zero decay divisor cause
 * division by zero.
 */
// FUNCTION: FF7 0x004e6fec
void __cdecl Battle_EffectProgram6DecayingFadeModelTask(void)
{
#pragma pack(push, 1)
    /* Locals by stack slot: see FRAME UNION in lib/codegen.h. */
    union {
        unsigned char storage[64];
        PsxMatrix rotMatrix;
        struct { unsigned char pad_to_20[0x20]; BattleFxDecayingFadeModel *decaySlot; };
        struct { unsigned char pad_to_24[0x24]; SVECTOR rotX; };
        struct { unsigned char pad_to_2C[0x2C]; BattleFxModelDraw *drawDesc; };
        struct { unsigned char pad_to_30[0x30]; VECTOR scaleX; };
    } frame;
#pragma pack(pop)

    frame.decaySlot = (BattleFxDecayingFadeModel *)BATTLE_CURRENT_TASK_SLOT;
    frame.rotX.vx = 0;
    frame.rotX.vy = 0;
    frame.rotX.vz = 0;
    RotMatrixXYZ(&frame.rotX, &frame.rotMatrix);
    frame.rotMatrix.t[0] = frame.decaySlot->posX;
    frame.rotMatrix.t[1] = frame.decaySlot->posY;
    frame.rotMatrix.t[2] = frame.decaySlot->posZ;
    frame.scaleX.vz = frame.decaySlot->scale;
    frame.scaleX.vy = frame.scaleX.vz;
    frame.scaleX.vx = frame.scaleX.vy;
    ScaleMatrix(&frame.rotMatrix, &frame.scaleX);
    MultiplyMatrix(g_BattleCameraTransform.matrix, &frame.rotMatrix, &frame.rotMatrix);
    SetRotMatrix(&frame.rotMatrix);
    SetTransMatrix(&frame.rotMatrix);
    frame.drawDesc = (BattleFxModelDraw *)Gfx_GetPsxScratchpadPtr(0);
    frame.drawDesc->modelGroup = Gfx_ModelTableGetRenderObject(7, g_BattleLimitTifaLoadedResTable);
    frame.drawDesc->flags = 0x88;
    frame.drawDesc->uvScroll = 0;
    frame.drawDesc->fadeLevel = 0;
    frame.drawDesc->stateFlags = 0;
    frame.drawDesc->texturePageBits = 0;
    if (frame.decaySlot->timer >= frame.decaySlot->fadeStart) {
        frame.drawDesc->fadeLevel = 4096 / (frame.decaySlot->fadeEnd - frame.decaySlot->fadeStart) * (frame.decaySlot->timer - frame.decaySlot->fadeStart);
    }
    SetDrawColorRGB(0, 0, 0);
    g_BattleLimitTifaDrawListHandle2 = BattleFx_SubmitModelDraw(frame.drawDesc, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleLimitTifaDrawListHandle2);
    if (frame.decaySlot->timer >= frame.decaySlot->fadeEnd) {
        frame.decaySlot->ownerSlot = BATTLE_TASK_FREE;
    }
    if (g_BattleIsPaused != 0) {
        return;
    }
    frame.decaySlot->scale += frame.decaySlot->scaleStep;
    frame.decaySlot->scaleStep -= (short)(frame.decaySlot->scaleStep / frame.decaySlot->decayDivisor);
    (frame.decaySlot->timer)++;
}

/*
 * Draws a camera-composed uniformly scaled table model 8 using flag 8 and base shading 128/32,
 * reducing shading after fade start by an integer lifetime-based step. Retires before pause. When
 * unpaused grows scale, reduces velocity by its signed one-sixth and increments age. Equal fade
 * start and lifetime cause division by zero.
 */
// FUNCTION: FF7 0x004e71d2
void __cdecl Battle_EffectProgram6GrowingFadeModelTask(void)
{
#pragma pack(push, 1)
    /* Locals by stack slot: see FRAME UNION in lib/codegen.h. */
    union {
        unsigned char storage[64];
        PsxMatrix rotMatrix;
        struct { unsigned char pad_to_20[0x20]; BattleFxGrowingFadeModel *growingFadeModel; };
        struct { unsigned char pad_to_24[0x24]; SVECTOR rotX; };
        struct { unsigned char pad_to_2C[0x2C]; BattleFxModelDraw *modelDraw; };
        struct { unsigned char pad_to_30[0x30]; VECTOR scaleX; };
    } frame;
#pragma pack(pop)

    frame.growingFadeModel = (BattleFxGrowingFadeModel *)BATTLE_CURRENT_TASK_SLOT;
    frame.rotX.vx = 0;
    frame.rotX.vy = 0;
    frame.rotX.vz = 0;
    RotMatrixXYZ(&frame.rotX, &frame.rotMatrix);
    frame.rotMatrix.t[0] = frame.growingFadeModel->posX;
    frame.rotMatrix.t[1] = frame.growingFadeModel->posY;
    frame.rotMatrix.t[2] = frame.growingFadeModel->posZ;
    frame.scaleX.vz = frame.growingFadeModel->scale;
    frame.scaleX.vy = frame.scaleX.vz;
    frame.scaleX.vx = frame.scaleX.vy;
    ScaleMatrix(&frame.rotMatrix, &frame.scaleX);
    MultiplyMatrix(g_BattleCameraTransform.matrix, &frame.rotMatrix, &frame.rotMatrix);
    SetRotMatrix(&frame.rotMatrix);
    SetTransMatrix(&frame.rotMatrix);
    frame.modelDraw = (BattleFxModelDraw *)Gfx_GetPsxScratchpadPtr(0);
    frame.modelDraw->modelGroup = Gfx_ModelTableGetRenderObject(8, g_BattleLimitTifaLoadedResTable);
    frame.modelDraw->flags = 8;
    frame.modelDraw->uvScroll = 0;
    frame.modelDraw->fadeLevel = 128;
    frame.modelDraw->stateFlags = 0x20;
    frame.modelDraw->texturePageBits = 0;
    if (frame.growingFadeModel->timer >= frame.growingFadeModel->fadeStart) {
        frame.modelDraw->fadeLevel = 128 - 128 / (frame.growingFadeModel->fadeEnd - frame.growingFadeModel->fadeStart) * (frame.growingFadeModel->timer - frame.growingFadeModel->fadeStart);
    }
    g_BattleLimitTifaDrawListHandle2 = BattleFx_SubmitModelDraw(frame.modelDraw, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleLimitTifaDrawListHandle2);
    if (frame.growingFadeModel->timer >= frame.growingFadeModel->fadeEnd) {
        frame.growingFadeModel->ownerSlot = BATTLE_TASK_FREE;
    }
    if (g_BattleIsPaused != 0) {
        return;
    }
    frame.growingFadeModel->scale += frame.growingFadeModel->scaleStep;
    frame.growingFadeModel->scaleStep -= (short)(frame.growingFadeModel->scaleStep / 6);
    (frame.growingFadeModel->timer)++;
}

/*
 * Draws camera-composed table model 4 rotated about Y, with equal X/Z scale and Y scale increased
 * by an arithmetic quarter. Uses flag 8, base shading 128/32 and the slot draw attribute, reducing
 * shading after fade start by an integer lifetime-based step. Retires before pause. When unpaused
 * grows scale, decays scale velocity by signed one-sixth, advances angle, decays angular velocity
 * by signed one-sixth and increments age.
 */
// FUNCTION: FF7 0x004e73af
void __cdecl Battle_EffectProgram6SpinningGrowingFadeModelTask(void)
{
#pragma pack(push, 1)
    /* Locals by stack slot: see FRAME UNION in lib/codegen.h. */
    union {
        unsigned char storage[64];
        PsxMatrix rotMatrix;
        struct { unsigned char pad_to_20[0x20]; BattleFxSpinGrowFadeRecord *spinGrowFadeRecord; };
        struct { unsigned char pad_to_24[0x24]; SVECTOR rotX; };
        struct { unsigned char pad_to_2C[0x2C]; BattleFxModelDraw *modelDraw; };
        struct { unsigned char pad_to_30[0x30]; VECTOR scaleX; };
    } frame;
#pragma pack(pop)

    frame.spinGrowFadeRecord = (BattleFxSpinGrowFadeRecord *)BATTLE_CURRENT_TASK_SLOT;
    frame.rotX.vx = 0;
    frame.rotX.vy = frame.spinGrowFadeRecord->angle;
    frame.rotX.vz = 0;
    RotMatrixXYZ(&frame.rotX, &frame.rotMatrix);
    frame.rotMatrix.t[0] = frame.spinGrowFadeRecord->posX;
    frame.rotMatrix.t[1] = frame.spinGrowFadeRecord->posY;
    frame.rotMatrix.t[2] = frame.spinGrowFadeRecord->posZ;
    frame.scaleX.vz = frame.spinGrowFadeRecord->scale;
    frame.scaleX.vy = frame.scaleX.vz;
    frame.scaleX.vx = frame.scaleX.vy;
    frame.scaleX.vy += frame.spinGrowFadeRecord->scale >> 2;
    ScaleMatrix(&frame.rotMatrix, &frame.scaleX);
    MultiplyMatrix(g_BattleCameraTransform.matrix, &frame.rotMatrix, &frame.rotMatrix);
    SetRotMatrix(&frame.rotMatrix);
    SetTransMatrix(&frame.rotMatrix);
    frame.modelDraw = (BattleFxModelDraw *)Gfx_GetPsxScratchpadPtr(0);
    frame.modelDraw->modelGroup = Gfx_ModelTableGetRenderObject(4, g_BattleLimitTifaLoadedResTable);
    frame.modelDraw->flags = 8;
    frame.modelDraw->uvScroll = 0;
    frame.modelDraw->fadeLevel = 128;
    frame.modelDraw->stateFlags = 0x20;
    frame.modelDraw->texturePageBits = frame.spinGrowFadeRecord->drawAttribute;
    if (frame.spinGrowFadeRecord->timer >= frame.spinGrowFadeRecord->fadeStart) {
        frame.modelDraw->fadeLevel = 128 - 128 / (frame.spinGrowFadeRecord->fadeEnd - frame.spinGrowFadeRecord->fadeStart) * (frame.spinGrowFadeRecord->timer - frame.spinGrowFadeRecord->fadeStart);
    }
    g_BattleLimitTifaDrawListHandle2 = BattleFx_SubmitModelDraw(frame.modelDraw, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleLimitTifaDrawListHandle2);
    if (frame.spinGrowFadeRecord->timer >= frame.spinGrowFadeRecord->fadeEnd) {
        frame.spinGrowFadeRecord->ownerSlot = BATTLE_TASK_FREE;
    }
    if (g_BattleIsPaused != 0) {
        return;
    }
    frame.spinGrowFadeRecord->scale += frame.spinGrowFadeRecord->growRate;
    frame.spinGrowFadeRecord->growRate -= (short)(frame.spinGrowFadeRecord->growRate / 6);
    frame.spinGrowFadeRecord->angle += frame.spinGrowFadeRecord->spinRate;
    frame.spinGrowFadeRecord->spinRate -= (short)(frame.spinGrowFadeRecord->spinRate / 6);
    (frame.spinGrowFadeRecord->timer)++;
}

/*
 * Reads the actor position, normalizes its direction toward the saved position and builds an
 * axis-angle alignment from a fixed reference. Places and uniformly scales table model 6 along
 * that direction, with a Y correction from shared anchor values, installs the camera composition
 * and draws using alternating age-parity attribute 0 or 64. Retires at age at least lifetime
 * before pause; only age increments when unpaused.
 */
// FUNCTION: FF7 0x004e75dc
void __cdecl Battle_EffectProgram6AlignedModelTask(void)
{
#pragma pack(push, 1)
    /* Locals by stack slot: see FRAME UNION in lib/codegen.h. */
    union {
        unsigned char storage[148];
        PsxMatrix modelMatrix;
        struct { unsigned char pad_to_20[0x20]; BattleFxAlignedModelSlot *alignedSlot; };
        struct { unsigned char pad_to_24[0x24]; int actorPosX; };
        struct { unsigned char pad_to_26[0x26]; short actorPosY; };
        struct { unsigned char pad_to_28[0x28]; int actorPosZ; };
        struct { unsigned char pad_to_2C[0x2C]; VECTOR dirX; };
        struct { unsigned char pad_to_44[0x44]; int tmpAngleOffset; };
        struct { unsigned char pad_to_48[0x48]; SVECTOR rotX; };
        struct { unsigned char pad_to_50[0x50]; PsxMatrix alignMatrix; };
        struct { unsigned char pad_to_70[0x70]; VECTOR alignAxis; };
        struct { unsigned char pad_to_80[0x80]; BattleFxModelDraw *modelDraw; };
        struct { unsigned char pad_to_84[0x84]; VECTOR scaleX; };
    } frame;
#pragma pack(pop)

    frame.alignedSlot = (BattleFxAlignedModelSlot *)BATTLE_CURRENT_TASK_SLOT;
    *(Int64Pair *)(&frame.actorPosX) = *(Int64Pair *)&g_BattleActorRecords[frame.alignedSlot->targetIndex].posX;
    frame.dirX.vx = g_BattleLimitTifaTargetPos1.x - g_BattleActorRecords[frame.alignedSlot->targetIndex].posX;
    frame.dirX.vy = g_BattleLimitTifaTargetPos1.y - g_BattleActorRecords[frame.alignedSlot->targetIndex].posY;
    frame.dirX.vz = g_BattleLimitTifaTargetPos1.z - g_BattleActorRecords[frame.alignedSlot->targetIndex].posZ;
    NormalizeVectorFixed(&frame.dirX, &frame.dirX);
    frame.tmpAngleOffset = ComputeAngleBetweenVectors(&g_BattleLimitTifaVector1, &frame.dirX, &frame.alignAxis);
    Gte_BuildAxisAngleMatrix(frame.tmpAngleOffset, &frame.alignMatrix, &frame.alignAxis);
    frame.tmpAngleOffset = frame.alignedSlot->range / 3 << 1;
    frame.rotX.vx = 0;
    frame.rotX.vy = 0;
    frame.rotX.vz = 0;
    RotMatrixXYZ(&frame.rotX, &frame.modelMatrix);
    frame.modelMatrix.t[0] = *(short *)&frame.actorPosX + (frame.tmpAngleOffset * frame.dirX.vx >> 12);
    frame.modelMatrix.t[1] = frame.actorPosY + (frame.tmpAngleOffset * frame.dirX.vy >> 12) - g_BattleLimitTifaTargetBonePos[1] + g_BattleLimitTifaRibbonPointBuffer0.targetBoneMaxY;
    frame.modelMatrix.t[2] = *(short *)&frame.actorPosZ + (frame.tmpAngleOffset * frame.dirX.vz >> 12);
    ConcatMatrixInPlace(&frame.alignMatrix, &frame.modelMatrix);
    frame.scaleX.vz = (frame.alignedSlot->range << 12) / 840;
    frame.scaleX.vy = frame.scaleX.vz;
    frame.scaleX.vx = frame.scaleX.vy;
    ScaleMatrix(&frame.modelMatrix, &frame.scaleX);
    MultiplyMatrix(g_BattleCameraTransform.matrix, &frame.modelMatrix, &frame.modelMatrix);
    SetRotMatrix(&frame.modelMatrix);
    SetTransMatrix(&frame.modelMatrix);
    frame.modelDraw = (BattleFxModelDraw *)Gfx_GetPsxScratchpadPtr(0);
    frame.modelDraw->modelGroup = Gfx_ModelTableGetRenderObject(6, g_BattleLimitTifaLoadedResTable);
    frame.modelDraw->flags = 8;
    frame.modelDraw->uvScroll = 0;
    frame.modelDraw->fadeLevel = 128;
    frame.modelDraw->stateFlags = 0x20;
    frame.modelDraw->texturePageBits = (frame.alignedSlot->frame & 1) << 6;
    g_BattleLimitTifaDrawListHandle2 = BattleFx_SubmitModelDraw(frame.modelDraw, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleLimitTifaDrawListHandle2);
    if (frame.alignedSlot->frame >= frame.alignedSlot->endFrame) {
        frame.alignedSlot->slotTag = 0xFFFF;
    }
    if (g_BattleIsPaused != 0) {
        return;
    }
    (frame.alignedSlot->frame)++;
}

/*
 * Returns when paused. Initially saves actor and source positions, rotation and flag bits,
 * computes shared vertical bounds including actors sharing X/Z, and sets actor/peer flags 0x11.
 * Later follows a source attachment through timed phases: source Y rises during ages 31 through 35
 * and falls during 48 through 56; selected actor follows the attachment from age 8 through 44,
 * changes heading from age 19, records a five-step return vector at 44, interpolates during 45
 * through 49 and then adopts the saved position with adjusted Y and rotation. Copies each
 * resulting transform to peers. At age at least 60 restores source Y and selected actor saved
 * transform to all peers, clears only previously absent flag bits and retires, then increments
 * age. Peer original transforms are not separately preserved.
 */
// FUNCTION: FF7 0x004e7875
void __cdecl Battle_EffectProgram6CarryTargetActorTask(void)
{
#pragma pack(push, 1)
    /* Locals by stack slot: see FRAME UNION in lib/codegen.h. */
    union {
        unsigned char storage[32];
        BattleLimitTifaEffectSlot *effectSlot;
        struct { unsigned char pad_to_8[0x8]; int peerActor; };
        struct { unsigned char pad_to_C[0xC]; int peerIndex; };
        struct { unsigned char pad_to_10[0x10]; short tmpBoneMinY; };
        struct { unsigned char pad_to_12[0x12]; short cameraOffsetY; };
        struct { unsigned char pad_to_14[0x14]; short tmpBoneMaxY; };
    } frame;
#pragma pack(pop)

    if (g_BattleIsPaused != 0) {
        return;
    }
    frame.effectSlot = (BattleLimitTifaEffectSlot *)BATTLE_CURRENT_TASK_SLOT;
    if (frame.effectSlot->timer == 0) {
        Battle_GetActorBoneYExtents((short)frame.effectSlot->actorIndex, (short *)&g_BattleLimitTifaTargetBonePos[1], &g_BattleLimitTifaRibbonPointBuffer0.targetBoneMaxY);
        g_BattleLimitTifaActorBonePos.pair = *(Int64Pair *)&g_BattleActorRecords[g_BattleLimitTifaActorIdx].posX;
        frame.effectSlot->riseStepY = 840;
        frame.effectSlot->fallStepY = 466;
        g_BattleLimitTifaTargetPos1.pair = *(Int64Pair *)&g_BattleActorRecords[frame.effectSlot->actorIndex].posX;
        g_BattleLimitTifaTargetPos2 = *(Int64Pair *)&g_BattleActorRecords[frame.effectSlot->actorIndex].rotX;
        g_BattleLimitTifaTargetState = g_BattleActorRecords[frame.effectSlot->actorIndex].drawFlags;
        g_BattleActorRecords[frame.effectSlot->actorIndex].drawFlags |= 0x11;
        frame.peerIndex = 0;
        for (g_BattleLimitTifaTargetLoopIndex = 0; frame.peerIndex < 10; frame.peerIndex++) {
            if (frame.peerIndex == frame.effectSlot->actorIndex) {
                continue;
            }
            if (g_BattleActorRecords[frame.peerIndex].posX != g_BattleLimitTifaTargetPos1.x) {
                continue;
            }
            if (g_BattleActorRecords[frame.peerIndex].posZ != g_BattleLimitTifaTargetPos1.z) {
                continue;
            }
            g_BattleLimitTifaActorActiveStates[frame.peerIndex] = g_BattleActorRecords[frame.peerIndex].drawFlags;
            g_BattleActorRecords[frame.peerIndex].drawFlags |= 0x11;
            g_BattleLimitTifaSortedTargetIndices[g_BattleLimitTifaTargetLoopIndex] = frame.peerIndex;
            g_BattleLimitTifaTargetLoopIndex++;
        }
        for (frame.peerIndex = 0; frame.peerIndex < g_BattleLimitTifaTargetLoopIndex; frame.peerIndex++) {
            Battle_GetActorBoneYExtents(*(short *)&g_BattleLimitTifaSortedTargetIndices[frame.peerIndex], &frame.tmpBoneMinY, &frame.tmpBoneMaxY);
            if (frame.tmpBoneMinY < g_BattleLimitTifaTargetBonePos[1]) {
                g_BattleLimitTifaTargetBonePos[1] = frame.tmpBoneMinY;
            }
            if (frame.tmpBoneMaxY > g_BattleLimitTifaRibbonPointBuffer0.targetBoneMaxY) {
                g_BattleLimitTifaRibbonPointBuffer0.targetBoneMaxY = frame.tmpBoneMaxY;
            }
        }
        (frame.effectSlot->timer)++;
    } else {
        frame.tmpBoneMinY = 0;
        frame.cameraOffsetY = 0;
        frame.tmpBoneMaxY = -100;
        Battle_ComputeAttachPointCameraOffset(g_BattleLimitTifaActorIdx, 0x20, &frame.tmpBoneMinY, (short *)&g_BattleLimitTifaAttachPos);
        if (frame.effectSlot->timer < 31) { /* empty first arm: lib/codegen.h */
        } else {
            if (frame.effectSlot->timer < 36) {
                g_BattleActorRecords[g_BattleLimitTifaActorIdx].posY -= frame.effectSlot->riseStepY;
                ((BattleFxVertex *)&g_BattleLimitTifaAttachPos)->baseY -= frame.effectSlot->riseStepY;
            } else if (frame.effectSlot->timer < 48) { /* empty first arm: lib/codegen.h */
            } else {
                if (frame.effectSlot->timer < 57) {
                    g_BattleActorRecords[g_BattleLimitTifaActorIdx].posY += frame.effectSlot->fallStepY;
                }
            }
        }
        if (frame.effectSlot->timer < 8) { /* empty first arm: lib/codegen.h */
        } else {
            if (frame.effectSlot->timer < 19) {
                *(Int64Pair *)&g_BattleActorRecords[frame.effectSlot->actorIndex].posX = *(Int64Pair *)(&g_BattleLimitTifaAttachPos);
                g_BattleActorRecords[frame.effectSlot->actorIndex].posY -= (short)(-g_BattleLimitTifaTargetPos1.y + g_BattleLimitTifaRibbonPointBuffer0.targetBoneMaxY);
            } else if (frame.effectSlot->timer <= 44) {
                *(Int64Pair *)&g_BattleActorRecords[frame.effectSlot->actorIndex].posX = *(Int64Pair *)(&g_BattleLimitTifaAttachPos);
                g_BattleActorRecords[frame.effectSlot->actorIndex].posY -= (short)(-g_BattleLimitTifaTargetPos1.y + g_BattleLimitTifaRibbonPointBuffer0.targetBoneMaxY);
                g_BattleActorRecords[frame.effectSlot->actorIndex].yaw = Battle_GetActorAnimAngle(g_BattleLimitTifaActorIdx);
                if (frame.effectSlot->timer == 30) {
                    g_BattleActorRecords[frame.effectSlot->actorIndex].posY -= frame.effectSlot->riseStepY;
                }
                if (frame.effectSlot->timer == 44) {
                    frame.effectSlot->pos = *(Int64Pair *)&g_BattleActorRecords[frame.effectSlot->actorIndex].posX;
                    frame.effectSlot->posY -= g_BattleLimitTifaRibbonPointBuffer0.targetBoneMaxY;
                    g_BattleLimitTifaRelativeVec.x = (g_BattleLimitTifaTargetPos1.x - g_BattleActorRecords[frame.effectSlot->actorIndex].posX) / 5;
                    g_BattleLimitTifaRelativeVec.y = -g_BattleActorRecords[frame.effectSlot->actorIndex].posY / 5;
                    g_BattleLimitTifaRelativeVec.z = (g_BattleLimitTifaTargetPos1.z - g_BattleActorRecords[frame.effectSlot->actorIndex].posZ) / 5;
                }
            } else if (frame.effectSlot->timer < 50) {
                frame.effectSlot->posX += g_BattleLimitTifaRelativeVec.x;
                frame.effectSlot->posY += g_BattleLimitTifaRelativeVec.y;
                frame.effectSlot->posZ += g_BattleLimitTifaRelativeVec.z;
                *(Int64Pair *)&g_BattleActorRecords[frame.effectSlot->actorIndex].posX = frame.effectSlot->pos;
                g_BattleActorRecords[frame.effectSlot->actorIndex].posY += (short)(g_BattleLimitTifaTargetBonePos[1] + g_BattleLimitTifaRibbonPointBuffer0.targetBoneMaxY);
                g_BattleActorRecords[frame.effectSlot->actorIndex].rotX = 0x800 /* 180 deg */;
            } else {
                *(Int64Pair *)&g_BattleActorRecords[frame.effectSlot->actorIndex].posX = g_BattleLimitTifaTargetPos1.pair;
                g_BattleActorRecords[frame.effectSlot->actorIndex].posY = g_BattleLimitTifaTargetBonePos[1];
                g_BattleActorRecords[frame.effectSlot->actorIndex].rotX = 0x800 /* 180 deg */;
                g_BattleActorRecords[frame.effectSlot->actorIndex].yaw += (short)(0x3C - frame.effectSlot->timer << 7);
            }
        }
        for (frame.peerIndex = 0; frame.peerIndex < g_BattleLimitTifaTargetLoopIndex; frame.peerIndex++) {
            *(Int64Pair *)&g_BattleActorRecords[g_BattleLimitTifaSortedTargetIndices[frame.peerIndex]].posX = *(Int64Pair *)&g_BattleActorRecords[frame.effectSlot->actorIndex].posX;
            *(Int64Pair *)&g_BattleActorRecords[g_BattleLimitTifaSortedTargetIndices[frame.peerIndex]].rotX = *(Int64Pair *)&g_BattleActorRecords[frame.effectSlot->actorIndex].rotX;
        }
        if (frame.effectSlot->timer >= 60) {
            g_BattleActorRecords[g_BattleLimitTifaActorIdx].posY = g_BattleLimitTifaActorBonePos.y;
            *(Int64Pair *)&g_BattleActorRecords[frame.effectSlot->actorIndex].posX = g_BattleLimitTifaTargetPos1.pair;
            *(Int64Pair *)&g_BattleActorRecords[frame.effectSlot->actorIndex].rotX = g_BattleLimitTifaTargetPos2;
            if ((g_BattleLimitTifaTargetState & 0x10) == 0) {
                g_BattleActorRecords[frame.effectSlot->actorIndex].drawFlags &= 0xEF;
            }
            if ((g_BattleLimitTifaTargetState & 1) == 0) {
                g_BattleActorRecords[frame.effectSlot->actorIndex].drawFlags &= 0xFE;
            }
            for (frame.peerIndex = 0; frame.peerIndex < g_BattleLimitTifaTargetLoopIndex; frame.peerIndex++) {
                frame.peerActor = g_BattleLimitTifaSortedTargetIndices[frame.peerIndex];
                *(Int64Pair *)&g_BattleActorRecords[frame.peerActor].posX = g_BattleLimitTifaTargetPos1.pair;
                *(Int64Pair *)&g_BattleActorRecords[frame.peerActor].rotX = g_BattleLimitTifaTargetPos2;
                if ((g_BattleLimitTifaActorActiveStates[frame.peerActor] & 0x10) == 0) {
                    g_BattleActorRecords[frame.peerActor].drawFlags &= 0xEF;
                }
                if ((g_BattleLimitTifaActorActiveStates[frame.peerActor] & 1) == 0) {
                    g_BattleActorRecords[frame.peerActor].drawFlags &= 0xFE;
                }
            }
            frame.effectSlot->ownerSlot = BATTLE_TASK_FREE;
        }
        (frame.effectSlot->timer)++;
    }
}

/*
 * Scans the selected actor bone count and obtains each bone position, accumulating minimum and
 * maximum Y shorts and storing them through pMinY/pMaxY. With no iterations writes the initial
 * sentinel values 0x7FFF and -32768; no actor-index guard appears.
 */
// FUNCTION: FF7 0x004e8165
void __cdecl Battle_GetActorBoneYExtents(short actorIdx, short *pMinY, short *pMaxY)
{
    struct {
        int max;
        int i;
        int min;
        short pos[4];
    } local; /* Stack frame layout: see FRAME UNION in lib/codegen.h. */

    local.min = 0x7FFF;
    local.max = 0xFFFF8000;
    for (local.i = 0;
         local.i < g_BattleActorRecords[actorIdx].boneCount;
         local.i++) {
        Battle_GetBoneWorldPos(actorIdx, local.i, local.pos);
        if (local.pos[1] < local.min) {
            local.min = local.pos[1];
        }
        if (local.pos[1] > local.max) {
            local.max = local.pos[1];
        }
    }
    *pMinY = local.min;
    *pMaxY = local.max;
}

/*
 * Refreshes the shared attachment position before checking pause. When unpaused runs a
 * timed program: starts a controller at age zero, emits up to six randomized particles per
 * frame during ages 12 through 61 subject to a shared count cap, and at age 68 freezes ten
 * actor records, prepares an offscreen request and actor displacement. Ages 68 through 70
 * emit seven direction effects each; age 82 clears actor freeze bits and starts/reset a
 * three-record trail, age 85 starts a large effect, and age 89 starts four effects, sound,
 * actor motion and a twelve-per-frame burst through age 94. Additional scale-ramp and
 * matrix-offset windows run independently, and source X/Z advances during ages 84 through
 * 86. Writes a fade ramp rising through age 15, held until 117 and falling afterward. At
 * age at least 125 clears offset and program flag, retires and releases a valid offscreen
 * slot.
 */
// FUNCTION: FF7 0x004e81f0
void __cdecl Battle_EffectProgram7Step(void)
{
#pragma pack(push, 1)
    /* Locals by stack slot: see FRAME UNION in lib/codegen.h. */
    union {
        unsigned char storage[128];
        PsxMatrix rotMatrix;
        struct { unsigned char pad_to_20[0x20]; BattleFxTifaLimitSlot *tifaSlot; };
        struct { unsigned char pad_to_24[0x24]; BattleFxProgram7Piece *piece; };
        struct { unsigned char pad_to_28[0x28]; BattleFxProgram7ArcPiece *arcPiece; };
        struct { unsigned char pad_to_2C[0x2C]; int randMagnitude; };
        struct { unsigned char pad_to_30[0x30]; int scaleRatio; };
        struct { unsigned char pad_to_34[0x34]; int variantIndex; };
        struct { unsigned char pad_to_38[0x38]; int dirX; };
        struct { unsigned char pad_to_3C[0x3C]; int dirY; };
        struct { unsigned char pad_to_40[0x40]; int dirZ; };
        struct { unsigned char pad_to_48[0x48]; int tmpStepCap; };
        struct { unsigned char pad_to_4C[0x4C]; int tmpMagnitude; };
        struct { unsigned char pad_to_50[0x50]; int dataBlock; };
        struct { unsigned char pad_to_54[0x54]; int emitIndex; };
        struct { unsigned char pad_to_58[0x58]; short attachOffsetX; };
        struct { unsigned char pad_to_5A[0x5A]; short attachOffsetY; };
        struct { unsigned char pad_to_5C[0x5C]; short attachOffsetZ; };
        struct { unsigned char pad_to_60[0x60]; short stagePosX; };
        struct { unsigned char pad_to_62[0x62]; short stagePosZ; };
        struct { unsigned char pad_to_64[0x64]; short stageAngle; };
        struct { unsigned char pad_to_66[0x66]; short angleStep; };
        struct { unsigned char pad_to_68[0x68]; int arcVecX; };
        struct { unsigned char pad_to_6C[0x6C]; int arcVecY; };
        struct { unsigned char pad_to_70[0x70]; int arcVecZ; };
        struct { unsigned char pad_to_78[0x78]; BattleEffectProgram7Record *ringRecord; };
        struct { unsigned char pad_to_7C[0x7C]; short fadeRamp; };
    } frame;
#pragma pack(pop)

    frame.attachOffsetX = 0;
    frame.attachOffsetY = 0;
    frame.attachOffsetZ = 0xFF4C;
    Battle_ComputeAttachPointCameraOffset(g_BattleLimitTifaActorIdx, 0x20, &frame.attachOffsetX, (short *)&g_BattleLimitTifaAttachPos);
    if (g_BattleIsPaused != 0) {
        return;
    }
    frame.tifaSlot = (BattleFxTifaLimitSlot *)BATTLE_CURRENT_TASK_SLOT;
    frame.dataBlock = Gfx_GetPsxScratchpadPtr(0);
    if (frame.tifaSlot->step == 0) {
        frame.piece = (BattleFxProgram7Piece *)BATTLE_NEW_TASK_SLOT(Battle_EffectProgram7OscillatingDiscTask);
        frame.piece->scaleOrSpeed = 0;
        frame.piece->scaleStep = 0x96;
        frame.piece->angleOrPull = 0;
        BattleFx_LimitTifaFillRingPointBuffer(32, 1024);
    }
    if (frame.tifaSlot->step == 12) {
        Battle_DispatchSfxOpcodeDirect(SOUND_SFX_PLAY_1, Battle_ComputeScreenPanFromPosition(&g_BattleLimitTifaAttachPos), 0x241);
    }
    if (frame.tifaSlot->step >= 12 && frame.tifaSlot->step <= 61) {
        frame.tmpStepCap = frame.tifaSlot->step >> 2;
        if (frame.tmpStepCap > 8) {
            frame.tmpStepCap = 8;
        }
        for (frame.emitIndex = 0; frame.emitIndex < 6; frame.emitIndex++) {
            if (g_BattleSecondaryTaskActiveCount >= 90) {
                break;
            }
            frame.piece = (BattleFxProgram7Piece *)BATTLE_NEW_TASK_SLOT(Battle_EffectProgram7ConvergingStreakTask);
            frame.piece->pos = *(Int64Pair *)(&g_BattleLimitTifaAttachPos);
            frame.dirX = rand() % 4096 - 2048;
            frame.dirY = rand() % 4096 - 2048;
            frame.dirZ = rand() % 4096 - 2048;
            NormalizeVectorFixed(&frame.dirX, &frame.dirX);
            frame.tmpMagnitude = frame.tifaSlot->step * 9 + rand() % 240 + 350;
            frame.piece->posX += (short)(frame.tmpMagnitude * frame.dirX >> 12);
            frame.piece->posY += (short)(frame.tmpMagnitude * frame.dirY >> 12);
            frame.piece->posZ += (short)(frame.tmpMagnitude * frame.dirZ >> 12);
            frame.piece->scaleOrSpeed = rand() % 100 + 210;
            frame.piece->scaleStep = (frame.tifaSlot->step >> 1) + (rand() % 0x10) + 0x10;
            frame.piece->angleOrPull = (frame.tifaSlot->step >> 1) + rand() % 26 + 22;
            frame.piece->rotStepOrShade = (frame.tifaSlot->step >> 1) + rand() % 56 + 10;
            frame.piece->fadeStartOrDur = 0x2710;
            frame.piece->fadeEndOrSlot = 0x2710;
        }
    }
    if (frame.tifaSlot->step == 68) {
        for (frame.emitIndex = 0; frame.emitIndex < 10; frame.emitIndex++) {
            *(short *)&g_BattleActorStates[frame.emitIndex].flags |= 2;
        }
        Battle_GetBoneWorldPos(frame.tifaSlot->actorIndex, g_BattleActorRecords[frame.tifaSlot->actorIndex].targetBone, (short *)((int)frame.tifaSlot + 4));
        frame.emitIndex = g_BattleActorRecords[frame.tifaSlot->actorIndex].radius + 300;
        if (frame.emitIndex < 1000) {
            frame.emitIndex = 1000;
        }
        if (frame.emitIndex > 1900) {
            frame.emitIndex = 1900;
        }
        frame.tifaSlot->effectRadius = frame.emitIndex + (frame.emitIndex >> 1);
        frame.stagePosX = frame.tifaSlot->posX;
        frame.stagePosZ = frame.tifaSlot->posZ;
        frame.angleStep = frame.emitIndex << 1;
        frame.stageAngle = frame.angleStep;
        Battle_EffectProgram7RequestStageOffscreenRender((BattleEffectStageCoords *)&frame.stagePosX, (BattleStageViewSize *)&g_BattleLimitTifaAngleOffsets);
        Battle_GetBoneWorldPos(g_BattleLimitTifaActorIdx, g_BattleActorRecords[g_BattleLimitTifaActorIdx].targetBone, &g_BattleLimitTifaActorBonePos.x);
        g_BattleLimitTifaVelocityX = (frame.tifaSlot->posX - g_BattleLimitTifaActorBonePos.x) / 3;
        g_BattleLimitTifaVelocityZ = (frame.tifaSlot->posZ - g_BattleLimitTifaActorBonePos.z) / 3;
        frame.ringRecord = (BattleEffectProgram7Record *)Battle_AllocSceneMessage(7);
        frame.ringRecord->messageParam = 0x1A;
        frame.ringRecord->clearedWord = 0;
    }
    if (frame.tifaSlot->step >= 68 && frame.tifaSlot->step <= 70) {
        (*(int *)&g_BattleLimitTifaTargetCentroidPair) = g_BattleLimitTifaAttachPos;
        *(int *)&g_BattleLimitTifaTargetCentroidPair.z = ((GfxPsxInputVertex *)&g_BattleLimitTifaAttachPos)->z;
        for (frame.emitIndex = 0; frame.emitIndex < 7; frame.emitIndex++) {
            frame.arcPiece = (BattleFxProgram7ArcPiece *)BATTLE_NEW_TASK_SLOT(Battle_EffectProgramRandomRotatingTriangleTask);
            frame.arcPiece->lifetime = 10;
            frame.arcPiece->driftOrFadeStart = 1;
            frame.dirX = rand() % 4096 - 2048;
            frame.dirY = rand() % 4096 - 2048;
            frame.dirZ = rand() % 4096 - 2048;
            NormalizeVectorFixed(&frame.dirX, &frame.dirX);
            frame.arcPiece->posX = *(short *)&frame.dirX;
            frame.arcPiece->posY = *(short *)&frame.dirY;
            frame.arcPiece->posZ = *(short *)&frame.dirZ;
            frame.arcPiece->driftOrAngleY = rand() % 0x60 + 0x7E;
            frame.arcPiece->angleStep = (rand() % 0x12C + 0x3E8) / frame.arcPiece->lifetime;
            frame.arcPiece->angleOrScale = frame.arcPiece->angleStep;
            frame.arcPiece->spinOrVariant = 0x1194;
            frame.arcPiece->spinStep = 0;
            frame.arcVecX = -frame.dirY - frame.dirZ;
            frame.arcVecY = frame.dirX - frame.dirZ;
            frame.arcVecZ = frame.dirX + frame.dirY;
            NormalizeVectorFixed(&frame.arcVecX, &frame.arcVecX);
            frame.tmpMagnitude = rand() % 4096;
            Gte_BuildAxisAngleMatrix(frame.tmpMagnitude, &frame.rotMatrix, (VECTOR *)&frame.dirX);
            TransformVectorToInt32(&frame.rotMatrix, &frame.arcVecX, &frame.arcVecX);
            frame.arcPiece->driftXOrAngleX = *(short *)&frame.arcVecX;
            frame.arcPiece->driftYOrVelY = *(short *)&frame.arcVecY;
            frame.arcPiece->driftZOrAngleZ = *(short *)&frame.arcVecZ;
        }
    }
    /* Folded conditions preserve VC5's register-selection state at the
     * next block. Neither condition emits an instruction. */
    if (REG_ALLOC_HINT) {
    }
    if (REG_ALLOC_HINT) {
    }
    if (frame.tifaSlot->step == 82) {
        for (frame.emitIndex = 0; frame.emitIndex < 10; frame.emitIndex++) {
            g_BattleActorStates[frame.emitIndex].flags &= ~2;
        }
    }
    if (frame.tifaSlot->step == 85) {
        frame.piece = (BattleFxProgram7Piece *)BATTLE_NEW_TASK_SLOT(Battle_EffectProgram7TableScaledBillboardModelTask);
        frame.piece->pos = frame.tifaSlot->pos;
        frame.piece->scaleOrSpeed = (frame.tifaSlot->effectRadius * 3 << 12) / 1000;
    }
    if (frame.tifaSlot->step == 89) {
        frame.piece = (BattleFxProgram7Piece *)BATTLE_NEW_TASK_SLOT(Battle_EffectProgram7GrowingFadeModelTask);
        frame.piece->pos = frame.tifaSlot->pos;
        frame.piece->posY = 0;
        frame.piece->scaleStep = (frame.tifaSlot->effectRadius << 12) / 1430 / 3;
        frame.piece->scaleOrSpeed = frame.piece->scaleStep;
        frame.piece->angleOrPull = rand() % 4096;
        frame.piece->fadeEndOrSlot = 0x12;
        frame.piece->fadeStartOrDur = 0xC;
        for (frame.emitIndex = 0; frame.emitIndex < 3; frame.emitIndex++) {
            frame.tmpStepCap = rand() % 100;
            frame.tmpMagnitude = 0x64 + frame.tifaSlot->effectRadius + frame.emitIndex * (frame.tmpStepCap + 0x64) + rand() % 200;
            frame.piece = (BattleFxProgram7Piece *)BATTLE_NEW_TASK_SLOT(Battle_EffectProgram7SpinningStretchFadeModelTask);
            frame.piece->pos = frame.tifaSlot->pos;
            frame.piece->posY = -(frame.emitIndex * (frame.tmpStepCap * 4 + 700) + rand() % 650 + 500);
            frame.piece->scaleY = 0x8F5;
            frame.piece->scaleStep = (frame.tmpMagnitude << 12) / 1250 / 3;
            frame.piece->scaleOrSpeed = frame.piece->scaleStep;
            frame.piece->angleOrPull = rand() % 4096;
            frame.piece->rotStepOrShade = rand() % 64 + 46;
            frame.piece->fadeEndOrSlot = 0x12;
            frame.piece->fadeStartOrDur = 0xC;
        }
        Battle_DispatchSfxOpcodeDirect(SOUND_SFX_PLAY_1, Battle_ComputeScreenPanFromPosition(&frame.tifaSlot->pos), 0x176);
    }
    if (frame.tifaSlot->step >= 89 && frame.tifaSlot->step <= 94) {
        frame.tmpMagnitude = frame.tifaSlot->effectRadius + (frame.tifaSlot->effectRadius >> 1);
        frame.tmpStepCap = frame.tmpMagnitude << 1;
        for (frame.emitIndex = 0; frame.emitIndex < 12; frame.emitIndex++) {
            frame.variantIndex = rand() % 3;
            frame.arcPiece = (BattleFxProgram7ArcPiece *)BATTLE_NEW_TASK_SLOT(Battle_EffectProgram7ArcingModelTask);
            frame.arcPiece->pos = frame.tifaSlot->pos;
            frame.arcPiece->posX += (short)(rand() % frame.tmpStepCap - frame.tmpMagnitude);
            frame.arcPiece->posY += (short)-(rand() % (frame.tmpMagnitude >> 2) + 450);
            frame.arcPiece->posZ += (short)(rand() % frame.tmpStepCap - frame.tmpMagnitude);
            frame.arcPiece->driftYOrVelY = -(rand() % 240 + 380);
            frame.arcPiece->accelerationY = rand() % 16 + 24;
            frame.arcPiece->driftZOrAngleZ = rand() % 0x1000;
            frame.arcPiece->driftXOrAngleX = frame.arcPiece->driftZOrAngleZ;
            frame.arcPiece->driftOrAngleY = frame.arcPiece->driftXOrAngleX;
            frame.arcPiece->angleStep = rand() % 0xB4 + 0x60;
            frame.arcPiece->spinStep = rand() % 0xC8 + 0x4E;
            frame.scaleRatio = (g_BattleLimitTifaScaleOffsets2[frame.variantIndex] << 12) / g_BattleLimitTifaScaleOffsets1[frame.variantIndex];
            frame.randMagnitude = rand() % 5632 + 1280;
            frame.arcPiece->angleOrScale = frame.scaleRatio * frame.randMagnitude >> 12;
            frame.arcPiece->spinOrVariant = *(short *)&frame.variantIndex;
            frame.arcPiece->lifetime = rand() % 10 + 12;
            frame.arcPiece->driftOrFadeStart = frame.arcPiece->lifetime - 6;
        }
    }
    if (frame.tifaSlot->step == 89) {
        frame.piece = (BattleFxProgram7Piece *)BATTLE_NEW_TASK_SLOT(Battle_EffectProgram7ActorTumbleTask);
        frame.piece->targetIndex = frame.tifaSlot->actorIndex;
    }
    if (frame.tifaSlot->step == 11 || frame.tifaSlot->step == 69) {
        Battle_SpawnActorScaleRampTask(g_BattleLimitTifaActorIdx);
    }
    if (frame.tifaSlot->step >= 82 && frame.tifaSlot->step <= 87) {
        Battle_SpawnActorScaleRampTask(g_BattleLimitTifaActorIdx);
    }
    if (frame.tifaSlot->step >= 85 && frame.tifaSlot->step <= 94) {
        g_BattleCameraTransform.posY = (frame.tifaSlot->step & 1) * 340;
    }
    if (frame.tifaSlot->step >= 84 && frame.tifaSlot->step <= 86) {
        g_BattleActorRecords[g_BattleLimitTifaActorIdx].posX += g_BattleLimitTifaVelocityX;
        g_BattleActorRecords[g_BattleLimitTifaActorIdx].posZ += g_BattleLimitTifaVelocityZ;
    }
    if (frame.tifaSlot->step == 82) {
        frame.piece = (BattleFxProgram7Piece *)BATTLE_NEW_TASK_SLOT(Battle_EffectProgram7RibbonTask);
        frame.piece->fadeEndOrSlot = *(short *)&g_BattleLimitTifaRibbonNextSlot;
        frame.piece->fadeStartOrDur = 0xA;
        g_BattleLimitTifaRibbonInstances[g_BattleLimitTifaRibbonNextSlot].lifetime = 0;
        g_BattleLimitTifaRibbonInstances[g_BattleLimitTifaRibbonNextSlot].head = 0;
        g_BattleLimitTifaRibbonInstances[g_BattleLimitTifaRibbonNextSlot].sampleSlot = 0;
        g_BattleLimitTifaRibbonInstances[g_BattleLimitTifaRibbonNextSlot].sampleCount = 15;
        g_BattleLimitTifaRibbonNextSlot++;
        if (g_BattleLimitTifaRibbonNextSlot >= 8) {
            g_BattleLimitTifaRibbonNextSlot = 0;
        }
        g_BattleLimitTifaRibbonInstances[g_BattleLimitTifaRibbonNextSlot].lifetime = 0;
        g_BattleLimitTifaRibbonInstances[g_BattleLimitTifaRibbonNextSlot].head = 0;
        g_BattleLimitTifaRibbonInstances[g_BattleLimitTifaRibbonNextSlot].sampleSlot = 0;
        g_BattleLimitTifaRibbonInstances[g_BattleLimitTifaRibbonNextSlot].sampleCount = 15;
        g_BattleLimitTifaRibbonNextSlot++;
        if (g_BattleLimitTifaRibbonNextSlot >= 8) {
            g_BattleLimitTifaRibbonNextSlot = 0;
        }
        g_BattleLimitTifaRibbonInstances[g_BattleLimitTifaRibbonNextSlot].lifetime = 0;
        g_BattleLimitTifaRibbonInstances[g_BattleLimitTifaRibbonNextSlot].head = 0;
        g_BattleLimitTifaRibbonInstances[g_BattleLimitTifaRibbonNextSlot].sampleSlot = 0;
        g_BattleLimitTifaRibbonInstances[g_BattleLimitTifaRibbonNextSlot].sampleCount = 15;
        g_BattleLimitTifaRibbonNextSlot++;
        if (g_BattleLimitTifaRibbonNextSlot >= 8) {
            g_BattleLimitTifaRibbonNextSlot = 0;
        }
        Battle_EffectProgramResetRibbonBuffers();
    }
    if (frame.tifaSlot->step < 16) {
        g_BattleFxTimelineState.channel2 = 0;
        g_BattleFxTimelineState.channel1 = g_BattleFxTimelineState.channel2;
        g_BattleFxTimelineState.red = g_BattleFxTimelineState.channel1;
        frame.fadeRamp = frame.tifaSlot->step << 7;
    } else if (frame.tifaSlot->step >= 117) {
        frame.fadeRamp = 2048 - (frame.tifaSlot->step - 117 << 8);
    } else {
        frame.fadeRamp = 2048;
    }
    if (frame.tifaSlot->step >= 125) {
        g_BattleCameraTransform.posY = 0;
        frame.fadeRamp = 0;
        frame.tifaSlot->ownerSlot = BATTLE_TASK_FREE;
        g_BattleScriptEffectFlag = 0;
        if (g_BattleLimitTifaNegativeOne >= 0) {
            Battle3d_ReleaseOffscreenSlot(g_BattleLimitTifaNegativeOne);
            g_BattleLimitTifaNegativeOne = 0xFFFFFFFF;
        }
    }
    g_BattleFxTimelineState.startValue = frame.fadeRamp;
    (frame.tifaSlot->step)++;
}

/*
 * Derives integer width and height ratios from two short rectangles, builds a heading-dependent
 * rotated/scaled matrix with translated center and depth 512, and installs it globally. If the
 * resource context and its stage mesh exist, acquires an offscreen request and, on success,
 * assigns stage part 1, the converted matrix, fixed mode fields and requested dimensions, then
 * caches the returned offscreen slot. The mode field at 0xD0 is assigned 1 then overwritten by 4.
 * Input dimensions and resulting zero ratios can cause division by zero before the context guard.
 */
// FUNCTION: FF7 0x004e907a
void __cdecl Battle_EffectProgram7RequestStageOffscreenRender(BattleEffectStageCoords *pMatrix, BattleStageViewSize *pAngles)
{
#pragma pack(push, 1)
    /* Locals by stack slot: see FRAME UNION in lib/codegen.h. */
    union {
        unsigned char storage[80];
        int stageId;
        struct { unsigned char pad_to_4[0x4]; GfxOffscreenRequest *offscreenRequest; };
        struct { unsigned char pad_to_8[0x8]; PsxMatrix stageMatrix; };
        struct { unsigned char pad_to_28[0x28]; int heightRatio; };
        struct { unsigned char pad_to_2C[0x2C]; int widthRatio; };
        struct { unsigned char pad_to_34[0x34]; int heading; };
        struct { unsigned char pad_to_38[0x38]; SVECTOR rotX; };
        struct { unsigned char pad_to_40[0x40]; VECTOR scaleX; };
    } frame;
#pragma pack(pop)

    frame.widthRatio = pMatrix->stageWidth / pAngles->width;
    frame.heightRatio = pMatrix->stageHeight / pAngles->height;
    frame.heading = g_BattleActorRecords[g_BattleLimitTifaActorIdx].yaw + 0x800 & 0xFFF;
    if (frame.heading != 0) {
        frame.rotX.vx = 0x400 /* 90 deg */;
        frame.rotX.vy = 0x800 /* 180 deg */;
        frame.rotX.vz = 0;
        frame.stageMatrix.t[0] = pMatrix->offsetX / frame.widthRatio;
        frame.stageMatrix.t[1] = -(pMatrix->offsetY / frame.heightRatio);
    } else {
        frame.rotX.vx = 0x400 /* 90 deg */;
        frame.rotX.vy = 0;
        frame.rotX.vz = 0;
        frame.stageMatrix.t[0] = -(pMatrix->offsetX / frame.widthRatio);
        frame.stageMatrix.t[1] = pMatrix->offsetY / frame.heightRatio;
    }
    frame.stageMatrix.t[2] = 0x200;
    RotMatrixXYZ(&frame.rotX, &frame.stageMatrix);
    frame.scaleX.vx = 0x1000 / frame.widthRatio;
    frame.scaleX.vz = 0x1000 / frame.heightRatio;
    frame.scaleX.vy = 1;
    ScaleMatrix(&frame.stageMatrix, &frame.scaleX);
    SetRotMatrix(&frame.stageMatrix);
    SetTransMatrix(&frame.stageMatrix);
    if (g_pBattle3dScene != 0 && g_pBattle3dScene->stageId != 0) {
        frame.stageId = g_pBattle3dScene->stageId;
        frame.offscreenRequest = (GfxOffscreenRequest *)Battle3d_AcquireOffscreenRequest();
        if (frame.offscreenRequest != 0) {
            frame.offscreenRequest->kind = 1;
            frame.offscreenRequest->mesh = (int)BattleStage_GetPartMesh(1, (struct Battle3dStageRecord *)frame.stageId);
            GtePsxMatrixToFloat4x4Transposed(&frame.stageMatrix, (char *)frame.offscreenRequest + 0x88);
            frame.offscreenRequest->pageFillEnabled = 1;
            frame.offscreenRequest->renderKind = 0xC;
            frame.offscreenRequest->blendMode = BLEND_ADDITIVE;
            frame.offscreenRequest->blendMode = BLEND_NONE;
            frame.offscreenRequest->viewportX = 0;
            frame.offscreenRequest->viewportY = 0;
            frame.offscreenRequest->viewportW = pAngles->width;
            frame.offscreenRequest->viewportH = pAngles->height;
            frame.offscreenRequest->pageFillStepX = 1;
            frame.offscreenRequest->pageFillStepY = 1;
            g_BattleLimitTifaNegativeOne = frame.offscreenRequest->slotIndex;
        }
    }
}

/*
 * One frame of a battle effect, the same body as Battle_EffectProgramTableScaledBillboardModelTask
 * with two constants changed: the fixed-point scale table is g_BattleLimitTifaQuadColors2 and the
 * effect retires at frame 2 instead of 4.
 */
// FUNCTION: FF7 0x004e9292
void __cdecl Battle_EffectProgram7TableScaledBillboardModelTask(void)
{
    BattleFxModelDraw *modelDraw;
    BattleScaledBillboardRecord *pBillboard;
    int scaled;

    pBillboard = (BattleScaledBillboardRecord *)BATTLE_CURRENT_TASK_SLOT;
    scaled = pBillboard->scale * g_BattleLimitTifaQuadColors2[pBillboard->colorIndex] >> 12;
    BattleFx_InstallBillboardMatrix(&pBillboard->posX, (short)scaled, -(scaled >> 4));
    modelDraw = (BattleFxModelDraw *)Gfx_GetPsxScratchpadPtr(0);
    modelDraw->modelGroup = Gfx_ModelTableGetRenderObject(5, g_BattleLimitTifaLoadedResTable);
    modelDraw->flags = 0x88;
    modelDraw->uvScroll = 0;
    modelDraw->fadeLevel = 0;
    modelDraw->stateFlags = 0;
    modelDraw->texturePageBits = 0;
    g_BattleLimitTifaDrawListHandle2 = BattleFx_SubmitModelDraw(modelDraw, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleLimitTifaDrawListHandle2);
    if (pBillboard->colorIndex >= 2) {
        pBillboard->ownerSlot = BATTLE_TASK_FREE;
    }
    if (g_BattleIsPaused != 0) {
        return;
    }
    (pBillboard->colorIndex)++;
}

/*
 * While unpaused and below duration, computes two attachment points and appends them to shared
 * paths zero and one; sets a third scratch offset without computing or appending that point. Age
 * zero increments even while paused and draws nothing. Later calls install camera transforms and
 * draw the shared path before the pause return; after duration advances its start by one and
 * retires at the last-point boundary, then increments age. Several calculated ring/buffer pointers
 * are unused.
 */
// FUNCTION: FF7 0x004e9390
void __cdecl Battle_EffectProgram7RibbonTask(void)
{
    int thirdTrackAddr;
    int padWord; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    BattleLimitTifaRibbon *firstRibbon;
    BattleLimitTifaRibbon *lastRibbonPtr;
    int unusedWord; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    BattleLimitTifaRibbon *pSecondRibbon;
    int spareEntry[2]; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    int trackA;
    BattleFxTifaRibbonTrail *task;
    int stackWords; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    int trackAddress1;
    int pointBuffer[2];
    int spareReserve; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    BattleEffectProgram1Data *taskBlockPtr;

    task = (BattleFxTifaRibbonTrail *)BATTLE_CURRENT_TASK_SLOT;
    taskBlockPtr = (BattleEffectProgram1Data *)Gfx_GetPsxScratchpadPtr(0);
    firstRibbon = &g_BattleLimitTifaRibbonInstances[task->ribbonIndex];
    pSecondRibbon = &g_BattleLimitTifaRibbonInstances[task->ribbonIndex + 1];
    lastRibbonPtr = &g_BattleLimitTifaRibbonInstances[task->ribbonIndex + 2];
    trackA = task->ribbonIndex * 0x180 + (int)&g_BattleLimitTifaParticleTracks;
    trackAddress1 = (task->ribbonIndex + 1) * 0x180 + (int)&g_BattleLimitTifaParticleTracks;
    thirdTrackAddr = (task->ribbonIndex + 2) * 0x180 + (int)&g_BattleLimitTifaParticleTracks;
    if (g_BattleIsPaused == 0 && task->frame < task->duration) {
        taskBlockPtr->offsetX = 0xFF56;
        taskBlockPtr->offsetY = 0;
        taskBlockPtr->offsetZ = 0xFF7E;
        Battle_ComputeAttachPointCameraOffset(g_BattleLimitTifaActorIdx, 0x20, (short *)((int)taskBlockPtr + 0x34), (short *)pointBuffer);
        Battle_EffectProgramAppendRibbonPathPoint(0, (Vec3sPacked *)pointBuffer);
        taskBlockPtr->offsetX = 0xFF92;
        taskBlockPtr->offsetY = 0xFF88;
        taskBlockPtr->offsetZ = 0xFF7E;
        Battle_ComputeAttachPointCameraOffset(g_BattleLimitTifaActorIdx, 0x20, (short *)((int)taskBlockPtr + 0x34), (short *)pointBuffer);
        Battle_EffectProgramAppendRibbonPathPoint(1, (Vec3sPacked *)pointBuffer);
        taskBlockPtr->offsetX = 0xFF92;
        taskBlockPtr->offsetY = 0x78;
        taskBlockPtr->offsetZ = 0xFF7E;
    }
    if (task->frame == 0) {
        (task->frame)++;
    } else {
        SetRotMatrix((void *)g_BattleCameraTransform.matrix);
        SetTransMatrix(g_BattleCameraTransform.matrix);
        RefreshGlobalTransformState();
        Battle_EffectProgramDrawRibbonGradientQuads();
        if (g_BattleIsPaused != 0) {
            return;
        }
        if (task->frame >= task->duration) {
            g_BattleLimitTifaRibbonPointCount4++;
            if (g_BattleLimitTifaRibbonPointCount4 >= g_BattleLimitTifaRibbonPointCount0 - 1) {
                task->ownerSlot = BATTLE_TASK_FREE;
            }
        }
        (task->frame)++;
    }
}

/*
 * Returns when paused. Initially saves selected actor transform and flags, flags actors sharing
 * X/Z, obtains actor bounds and a bone anchor, and randomizes rotation rates, vertical velocity
 * and acceleration. Later integrates vertical motion, accelerates it and rotates the actor around
 * the anchor. When motion returns above the saved level, resets position/rotation into a landing
 * state, zeroes rotation rates and dispatches a typed actor record; a shared offset then
 * alternates for six state steps. Copies transforms to peers. At age at least 31 clears the
 * offset, restores the selected actor saved transform to all peers, clears only initially absent
 * flag bits and retires, then increments age. Peer transforms are not individually saved.
 */
// FUNCTION: FF7 0x004e95ac
void __cdecl Battle_EffectProgram7ActorTumbleTask(void)
{
#pragma pack(push, 1)
    /* Locals by stack slot: see FRAME UNION in lib/codegen.h. */
    union {
        unsigned char storage[72];
        PsxMatrix rotMatrix;
        struct { unsigned char pad_to_20[0x20]; BattleActorTumble *tumbleSlot; };
        struct { unsigned char pad_to_28[0x28]; int peerIndex; };
        struct { unsigned char pad_to_2C[0x2C]; int actorIndex; };
        struct { unsigned char pad_to_30[0x30]; SVECTOR offsetX; };
        struct { unsigned char pad_to_38[0x38]; int landingX; };
        struct { unsigned char pad_to_3A[0x3A]; short landingY; };
        struct { unsigned char pad_to_3C[0x3C]; int landingZ; };
        struct { unsigned char pad_to_40[0x40]; SVECTOR rotatedX; };
    } frame;
#pragma pack(pop)

    if (g_BattleIsPaused != 0) {
        return;
    }
    frame.tumbleSlot = (BattleActorTumble *)BATTLE_CURRENT_TASK_SLOT;
    if (frame.tumbleSlot->frame == 0) {
        g_BattleLimitTifaTargetPos1.pair = *(Int64Pair *)&g_BattleActorRecords[frame.tumbleSlot->targetIndex].posX;
        g_BattleLimitTifaTargetPos2 = *(Int64Pair *)&g_BattleActorRecords[frame.tumbleSlot->targetIndex].rotX;
        g_BattleLimitTifaTargetState = g_BattleActorRecords[frame.tumbleSlot->targetIndex].drawFlags;
        g_BattleActorRecords[frame.tumbleSlot->targetIndex].drawFlags |= 0x11;
        frame.actorIndex = 0;
        for (g_BattleLimitTifaTargetLoopIndex = 0; frame.actorIndex < 10; frame.actorIndex++) {
            if (frame.actorIndex == frame.tumbleSlot->targetIndex) {
                continue;
            }
            if (g_BattleActorRecords[frame.actorIndex].posX != g_BattleLimitTifaTargetPos1.x) {
                continue;
            }
            if (g_BattleActorRecords[frame.actorIndex].posZ != g_BattleLimitTifaTargetPos1.z) {
                continue;
            }
            g_BattleLimitTifaActorActiveStates[frame.actorIndex] = g_BattleActorRecords[frame.actorIndex].drawFlags;
            g_BattleActorRecords[frame.actorIndex].drawFlags |= 0x11;
            g_BattleLimitTifaSortedTargetIndices[g_BattleLimitTifaTargetLoopIndex] = frame.actorIndex;
            g_BattleLimitTifaTargetLoopIndex++;
        }
        Battle_GetActorBoneYExtents((short)frame.tumbleSlot->targetIndex, &g_BattleLimitTifaTargetBonePos[0], (short *)&g_BattleLimitTifaRibbonPointBuffer0);
        Battle_GetBoneWorldPos(frame.tumbleSlot->targetIndex, g_BattleActorRecords[frame.tumbleSlot->targetIndex].targetBone, g_BattleLimitTifaBonePos);
        frame.tumbleSlot->velocityX = rand() % 180 + 168;
        frame.tumbleSlot->velocityZ = rand() % 208 + 150;
        frame.tumbleSlot->velocityY = -(rand() % 100 + 650);
        frame.tumbleSlot->gravity = rand() % 14 + 38;
        g_BattleLimitTifaRelativeVec.y = g_BattleLimitTifaTargetPos1.y;
        (frame.tumbleSlot->frame)++;
    } else {
        g_BattleLimitTifaRelativeVec.y += frame.tumbleSlot->velocityY;
        frame.tumbleSlot->velocityY += frame.tumbleSlot->gravity;
        frame.tumbleSlot->gravity += (short)(frame.tumbleSlot->gravity >> 4);
        g_BattleActorRecords[frame.tumbleSlot->targetIndex].rotX += frame.tumbleSlot->velocityX;
        g_BattleActorRecords[frame.tumbleSlot->targetIndex].rotZ += frame.tumbleSlot->velocityZ;
        RotMatrix((SVECTOR *)(&g_BattleActorRecords[frame.tumbleSlot->targetIndex].rotX), &frame.rotMatrix);
        frame.offsetX.vx = g_BattleLimitTifaBonePos[0] - g_BattleLimitTifaTargetPos1.x;
        frame.offsetX.vy = g_BattleLimitTifaBonePos[1] - g_BattleLimitTifaTargetPos1.y;
        frame.offsetX.vz = g_BattleLimitTifaBonePos[2] - g_BattleLimitTifaTargetPos1.z;
        TransformVectorToInt16(&frame.rotMatrix, &frame.offsetX, &frame.rotatedX.vx);
        *(short *)&frame.landingX = g_BattleLimitTifaTargetPos1.x + frame.offsetX.vx - frame.rotatedX.vx;
        frame.landingY = g_BattleLimitTifaTargetPos1.y + frame.offsetX.vy - frame.rotatedX.vy + g_BattleLimitTifaRelativeVec.y - g_BattleLimitTifaBonePos[1];
        *(short *)&frame.landingZ = g_BattleLimitTifaTargetPos1.z + frame.offsetX.vz - frame.rotatedX.vz;
        if (g_BattleLimitTifaRelativeVec.y < g_BattleLimitTifaTargetPos1.y && frame.tumbleSlot->velocityX != 0) {
            *(Int64Pair *)&g_BattleActorRecords[frame.tumbleSlot->targetIndex].posX = *(Int64Pair *)(&frame.landingX);
        } else if (frame.tumbleSlot->velocityX != 0 && frame.tumbleSlot->velocityZ != 0) {
            *(Int64Pair *)&g_BattleActorRecords[frame.tumbleSlot->targetIndex].posX = g_BattleLimitTifaTargetPos1.pair;
            g_BattleActorRecords[frame.tumbleSlot->targetIndex].posY = g_BattleLimitTifaTargetBonePos[1];
            g_BattleActorRecords[frame.tumbleSlot->targetIndex].rotX = 0x800 /* 180 deg */;
            g_BattleActorRecords[frame.tumbleSlot->targetIndex].yaw = frame.tumbleSlot->velocityX + frame.tumbleSlot->velocityZ << 2;
            g_BattleActorRecords[frame.tumbleSlot->targetIndex].rotZ = 0;
            frame.tumbleSlot->velocityZ = 0;
            frame.tumbleSlot->velocityX = 0;
            Battle_PostActorHitOrHurtMessage(frame.tumbleSlot->targetIndex);
        }
        if (frame.tumbleSlot->velocityZ < 6) {
            g_BattleCameraTransform.posY = (frame.tumbleSlot->frame & 1) * 300;
            (frame.tumbleSlot->velocityZ)++;
        } else if (frame.tumbleSlot->velocityZ < 8 && (frame.tumbleSlot->frame & 1) == 0) {
            g_BattleCameraTransform.posY = 0;
        }
        for (frame.actorIndex = 0; frame.actorIndex < g_BattleLimitTifaTargetLoopIndex; frame.actorIndex++) {
            *(Int64Pair *)&g_BattleActorRecords[g_BattleLimitTifaSortedTargetIndices[frame.actorIndex]].posX = *(Int64Pair *)&g_BattleActorRecords[frame.tumbleSlot->targetIndex].posX;
            *(Int64Pair *)&g_BattleActorRecords[g_BattleLimitTifaSortedTargetIndices[frame.actorIndex]].rotX = *(Int64Pair *)&g_BattleActorRecords[frame.tumbleSlot->targetIndex].rotX;
        }
        if (frame.tumbleSlot->frame >= 31) {
            g_BattleCameraTransform.posY = 0;
            *(Int64Pair *)&g_BattleActorRecords[frame.tumbleSlot->targetIndex].posX = g_BattleLimitTifaTargetPos1.pair;
            *(Int64Pair *)&g_BattleActorRecords[frame.tumbleSlot->targetIndex].rotX = g_BattleLimitTifaTargetPos2;
            if ((g_BattleLimitTifaTargetState & 0x10) == 0) {
                g_BattleActorRecords[frame.tumbleSlot->targetIndex].drawFlags &= 0xEF;
            }
            if ((g_BattleLimitTifaTargetState & 1) == 0) {
                g_BattleActorRecords[frame.tumbleSlot->targetIndex].drawFlags &= 0xFE;
            }
            for (frame.actorIndex = 0; frame.actorIndex < g_BattleLimitTifaTargetLoopIndex; frame.actorIndex++) {
                frame.peerIndex = g_BattleLimitTifaSortedTargetIndices[frame.actorIndex];
                *(Int64Pair *)&g_BattleActorRecords[frame.peerIndex].posX = g_BattleLimitTifaTargetPos1.pair;
                *(Int64Pair *)&g_BattleActorRecords[frame.peerIndex].rotX = g_BattleLimitTifaTargetPos2;
                if ((g_BattleLimitTifaActorActiveStates[frame.peerIndex] & 0x10) == 0) {
                    g_BattleActorRecords[frame.peerIndex].drawFlags &= 0xEF;
                }
                if ((g_BattleLimitTifaActorActiveStates[frame.peerIndex] & 1) == 0) {
                    g_BattleActorRecords[frame.peerIndex].drawFlags &= 0xFE;
                }
            }
            frame.tumbleSlot->ownerSlot = BATTLE_TASK_FREE;
        }
        (frame.tumbleSlot->frame)++;
    }
}

/*
 * Draws a rotated, uniformly scaled model selected by the slot variant with an offscreen texture
 * override, then always draws a flattened Y-zero copy with separate draw chaining and scale
 * shrinking during its last four frames. Retires if Y is positive or age reaches lifetime before
 * checking pause. When unpaused integrates Y and growing acceleration, advances two angles by
 * their velocities and increments age. Two calculated render-address values are unused.
 */
// FUNCTION: FF7 0x004e9d1d
void __cdecl Battle_EffectProgram7ArcingModelTask(void)
{
#pragma pack(push, 1)
    /* Locals by stack slot: see FRAME UNION in lib/codegen.h. */
    union {
        unsigned char storage[108];
        PsxMatrix rotMatrix;
        struct { unsigned char pad_to_20[0x20]; BattleFxArcingModel *arcingModel; };
        struct { unsigned char pad_to_24[0x24]; int drawListHandle; };
        struct { unsigned char pad_to_28[0x28]; int renderAddress; };
        struct { unsigned char pad_to_2C[0x2C]; SVECTOR angleX; };
        struct { unsigned char pad_to_34[0x34]; PsxMatrix flatRotMatrix; };
        struct { unsigned char pad_to_54[0x54]; int scale; };
        struct { unsigned char pad_to_58[0x58]; BattleFxModelDraw *modelDraw; };
        struct { unsigned char pad_to_5C[0x5C]; VECTOR scaleX; };
    } frame;
#pragma pack(pop)

    frame.arcingModel = (BattleFxArcingModel *)BATTLE_CURRENT_TASK_SLOT;
    frame.angleX.vx = frame.arcingModel->angleX;
    frame.angleX.vy = 0;
    frame.angleX.vz = frame.arcingModel->angleZ;
    RotMatrixXYZ(&frame.angleX, &frame.rotMatrix);
    frame.rotMatrix.t[0] = frame.arcingModel->posX;
    frame.rotMatrix.t[1] = frame.arcingModel->posY;
    frame.rotMatrix.t[2] = frame.arcingModel->posZ;
    frame.scaleX.vz = frame.arcingModel->amplitude;
    frame.scaleX.vy = frame.scaleX.vz;
    frame.scaleX.vx = frame.scaleX.vy;
    ScaleMatrix(&frame.rotMatrix, &frame.scaleX);
    MultiplyMatrix(g_BattleCameraTransform.matrix, &frame.rotMatrix, &frame.rotMatrix);
    SetRotMatrix(&frame.rotMatrix);
    SetTransMatrix(&frame.rotMatrix);
    frame.modelDraw = (BattleFxModelDraw *)Gfx_GetPsxScratchpadPtr(0);
    frame.modelDraw->modelGroup = Gfx_ModelTableGetRenderObject(g_BattleLimitTifaVector2[frame.arcingModel->tableIndex], g_BattleLimitTifaLoadedResTable);
    frame.modelDraw->flags = 0x80;
    frame.modelDraw->uvScroll = 0;
    frame.modelDraw->fadeLevel = 0;
    frame.modelDraw->stateFlags = 0x20;
    frame.modelDraw->texturePageBits = 0;
    SetDrawColorRGB(0, 0, 0);
    BattleFx_LatchDrawTextureOverride((int *)Battle3d_GetOffscreenRenderObject(g_BattleLimitTifaNegativeOne));
    g_BattleLimitTifaDrawListHandle2 = BattleFx_SubmitModelDraw(frame.modelDraw, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleLimitTifaDrawListHandle2);
    frame.renderAddress = (g_BattleDrawFrameParity != 0 ? 0x1C000 : 0) + 0x168000;
    frame.renderAddress += 0x1B000;
    frame.drawListHandle = g_BattleLimitTifaDrawListHandle1 & 0x7FFFFFFF;
    if (1 != 0) { /* Constant condition kept for /Od branch layout; see lib/codegen.h. */
        frame.angleX.vx = 0;
        frame.angleX.vy = frame.arcingModel->angleY;
        frame.angleX.vz = 0;
        RotMatrixXYZ(&frame.angleX, &frame.flatRotMatrix);
        frame.flatRotMatrix.t[0] = frame.arcingModel->posX;
        frame.flatRotMatrix.t[1] = 0;
        frame.flatRotMatrix.t[2] = frame.arcingModel->posZ;
        if (frame.arcingModel->frame < frame.arcingModel->duration - 4) {
            frame.scale = frame.arcingModel->amplitude;
        } else {
            frame.scale = frame.arcingModel->amplitude - (frame.arcingModel->amplitude / 4) * (frame.arcingModel->frame - (frame.arcingModel->duration - 4));
        }
        frame.scaleX.vz = frame.scale;
        frame.scaleX.vx = frame.scaleX.vz;
        frame.scaleX.vy = 0;
        ScaleMatrix(&frame.flatRotMatrix, &frame.scaleX);
        MultiplyMatrix(g_BattleCameraTransform.matrix, &frame.flatRotMatrix, &frame.flatRotMatrix);
        SetRotMatrix(&frame.flatRotMatrix);
        SetTransMatrix(&frame.flatRotMatrix);
        frame.modelDraw = (BattleFxModelDraw *)Gfx_GetPsxScratchpadPtr(0);
        frame.modelDraw->modelGroup = Gfx_ModelTableGetRenderObject(g_BattleLimitTifaVector2[frame.arcingModel->tableIndex], g_BattleLimitTifaLoadedResTable);
        frame.modelDraw->flags = 0x80;
        frame.modelDraw->uvScroll = 0;
        frame.modelDraw->fadeLevel = 4096;
        frame.modelDraw->stateFlags = 0x20;
        frame.modelDraw->texturePageBits = 0;
        SetDrawColorRGB(0, 0, 0);
        g_BattleLimitTifaDrawListHandle1 = BattleFx_SubmitModelDraw(frame.modelDraw, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleLimitTifaDrawListHandle1);
    }
    if (frame.arcingModel->posY > 0) {
        frame.arcingModel->ownerSlot = BATTLE_TASK_FREE;
    }
    if (frame.arcingModel->frame >= frame.arcingModel->duration) {
        frame.arcingModel->ownerSlot = BATTLE_TASK_FREE;
    }
    if (g_BattleIsPaused != 0) {
        return;
    }
    frame.arcingModel->posY += frame.arcingModel->velocityY;
    frame.arcingModel->velocityY += frame.arcingModel->accelY;
    frame.arcingModel->accelY += (short)(frame.arcingModel->accelY >> 4);
    frame.arcingModel->angleX += frame.arcingModel->angleXVelocity;
    frame.arcingModel->angleZ += frame.arcingModel->angleZVelocity;
    (frame.arcingModel->frame)++;
}

/*
 * Draws camera-composed table model 12 rotated about Y, with equal X/Z scale and separately stored
 * Y scale, flag 0x88 and black shading. After fade start applies a lifetime-based blend. Retires
 * before pause. When unpaused grows X/Z scale, decays its velocity by signed one-sixth, advances
 * angle by angular velocity and increments age. Equal fade start and lifetime divide by zero.
 */
// FUNCTION: FF7 0x004ea0f2
void __cdecl Battle_EffectProgram7SpinningStretchFadeModelTask(void)
{
#pragma pack(push, 1)
    /* Locals by stack slot: see FRAME UNION in lib/codegen.h. */
    union {
        unsigned char storage[64];
        PsxMatrix rotMatrix;
        struct { unsigned char pad_to_20[0x20]; BattleFxSpinStretchFade *spinState; };
        struct { unsigned char pad_to_24[0x24]; SVECTOR angleX; };
        struct { unsigned char pad_to_2C[0x2C]; BattleFxModelDraw *modelDraw; };
        struct { unsigned char pad_to_30[0x30]; VECTOR scaleX; };
    } frame;
#pragma pack(pop)

    frame.spinState = (BattleFxSpinStretchFade *)BATTLE_CURRENT_TASK_SLOT;
    frame.angleX.vx = 0;
    frame.angleX.vy = frame.spinState->rotY;
    frame.angleX.vz = 0;
    RotMatrixXYZ(&frame.angleX, &frame.rotMatrix);
    frame.rotMatrix.t[0] = frame.spinState->posX;
    frame.rotMatrix.t[1] = frame.spinState->posY;
    frame.rotMatrix.t[2] = frame.spinState->posZ;
    frame.scaleX.vz = frame.spinState->scaleXZ;
    frame.scaleX.vx = frame.scaleX.vz;
    frame.scaleX.vy = frame.spinState->scaleY;
    ScaleMatrix(&frame.rotMatrix, &frame.scaleX);
    MultiplyMatrix(g_BattleCameraTransform.matrix, &frame.rotMatrix, &frame.rotMatrix);
    SetRotMatrix(&frame.rotMatrix);
    SetTransMatrix(&frame.rotMatrix);
    frame.modelDraw = (BattleFxModelDraw *)Gfx_GetPsxScratchpadPtr(0);
    frame.modelDraw->modelGroup = Gfx_ModelTableGetRenderObject(12, g_BattleLimitTifaLoadedResTable);
    frame.modelDraw->flags = 0x88;
    frame.modelDraw->uvScroll = 0;
    frame.modelDraw->fadeLevel = 0;
    frame.modelDraw->stateFlags = 0;
    frame.modelDraw->texturePageBits = 0;
    if (frame.spinState->timer >= frame.spinState->fadeStart) {
        frame.modelDraw->fadeLevel = 4096 / (frame.spinState->fadeEnd - frame.spinState->fadeStart) * (frame.spinState->timer - frame.spinState->fadeStart);
    }
    SetDrawColorRGB(0, 0, 0);
    g_BattleLimitTifaDrawListHandle2 = BattleFx_SubmitModelDraw(frame.modelDraw, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleLimitTifaDrawListHandle2);
    if (frame.spinState->timer >= frame.spinState->fadeEnd) {
        frame.spinState->ownerSlot = BATTLE_TASK_FREE;
    }
    if (g_BattleIsPaused != 0) {
        return;
    }
    frame.spinState->scaleXZ += frame.spinState->scaleXZStep;
    frame.spinState->scaleXZStep -= (short)(frame.spinState->scaleXZStep / 6);
    frame.spinState->rotY += frame.spinState->rotYStep;
    (frame.spinState->timer)++;
}

/*
 * Draws camera-composed uniformly scaled table model 11 rotated about Y, with flag 8 and base
 * shading 128/32 reduced after fade start by an integer lifetime-based step. Retires before pause.
 * When unpaused grows scale, decays velocity by signed one-sixth and increments age; angle remains
 * fixed. Equal fade start and lifetime divide by zero.
 */
// FUNCTION: FF7 0x004ea2f4
void __cdecl Battle_EffectProgram7GrowingFadeModelTask(void)
{
#pragma pack(push, 1)
    /* Locals by stack slot: see FRAME UNION in lib/codegen.h. */
    union {
        unsigned char storage[64];
        PsxMatrix rotMatrix;
        struct { unsigned char pad_to_20[0x20]; BattleFxGrowingFadeModel *growState; };
        struct { unsigned char pad_to_24[0x24]; SVECTOR angleX; };
        struct { unsigned char pad_to_2C[0x2C]; BattleFxModelDraw *modelDraw; };
        struct { unsigned char pad_to_30[0x30]; VECTOR scaleX; };
    } frame;
#pragma pack(pop)

    frame.growState = (BattleFxGrowingFadeModel *)BATTLE_CURRENT_TASK_SLOT;
    frame.angleX.vx = 0;
    frame.angleX.vy = frame.growState->angleY;
    frame.angleX.vz = 0;
    RotMatrixXYZ(&frame.angleX, &frame.rotMatrix);
    frame.rotMatrix.t[0] = frame.growState->posX;
    frame.rotMatrix.t[1] = frame.growState->posY;
    frame.rotMatrix.t[2] = frame.growState->posZ;
    frame.scaleX.vz = frame.growState->scale;
    frame.scaleX.vy = frame.scaleX.vz;
    frame.scaleX.vx = frame.scaleX.vy;
    ScaleMatrix(&frame.rotMatrix, &frame.scaleX);
    MultiplyMatrix(g_BattleCameraTransform.matrix, &frame.rotMatrix, &frame.rotMatrix);
    SetRotMatrix(&frame.rotMatrix);
    SetTransMatrix(&frame.rotMatrix);
    frame.modelDraw = (BattleFxModelDraw *)Gfx_GetPsxScratchpadPtr(0);
    frame.modelDraw->modelGroup = Gfx_ModelTableGetRenderObject(11, g_BattleLimitTifaLoadedResTable);
    frame.modelDraw->flags = 8;
    frame.modelDraw->uvScroll = 0;
    frame.modelDraw->fadeLevel = 128;
    frame.modelDraw->stateFlags = 0x20;
    frame.modelDraw->texturePageBits = 0;
    if (frame.growState->timer >= frame.growState->fadeStart) {
        frame.modelDraw->fadeLevel = 128 - 128 / (frame.growState->fadeEnd - frame.growState->fadeStart) * (frame.growState->timer - frame.growState->fadeStart);
    }
    g_BattleLimitTifaDrawListHandle2 = BattleFx_SubmitModelDraw(frame.modelDraw, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleLimitTifaDrawListHandle2);
    if (frame.growState->timer >= frame.growState->fadeEnd) {
        frame.growState->ownerSlot = BATTLE_TASK_FREE;
    }
    if (g_BattleIsPaused != 0) {
        return;
    }
    frame.growState->scale += frame.growState->scaleStep;
    frame.growState->scaleStep -= (short)(frame.growState->scaleStep / 6);
    (frame.growState->timer)++;
}

/*
 * Idles until age 12, advancing age only when unpaused. Then shades two fixed colors with zero
 * blend until age 84 and a 1024-per-frame blend afterward, installs a billboard at the shared
 * position and draws a 32-segment fan. Retires at age at least 88 before pause. When unpaused,
 * grows size before age 18, adds a sine oscillation and advances angle through age 67, then decays
 * size by its arithmetic eighth and clamps negative size to zero; increments age last.
 */
// FUNCTION: FF7 0x004ea4d5
void __cdecl Battle_EffectProgram7OscillatingDiscTask(void)
{
    int litColorB;
    int amount;
    BattleFxRibbonEmitterData *fanData;
    int baseColorA;
    BattleFxOscillatingDiscRecord *pDisc;
    int nextShadedA;
    int baseColorB;

    pDisc = (BattleFxOscillatingDiscRecord *)BATTLE_CURRENT_TASK_SLOT;
    fanData = (BattleFxRibbonEmitterData *)Gfx_GetPsxScratchpadPtr(0);
    if (pDisc->timer < 12) {
        if (g_BattleIsPaused == 0) {
            (pDisc->timer)++;
        }
    } else {
        if (pDisc->timer >= 84) {
            amount = pDisc->timer - 84 << 10;
        } else {
            amount = 0;
        }
        baseColorA = 0x108888;
        baseColorB = 0x404;
        SetDrawColorRGB(0, 0, 0);
        Gfx_ShadePsxVertexColor((CVECTOR *)&baseColorA, amount, (CVECTOR *)&nextShadedA);
        Gfx_ShadePsxVertexColor((CVECTOR *)&baseColorB, amount, (CVECTOR *)&litColorB);
        BattleFx_InstallBillboardMatrix(&g_BattleLimitTifaAttachPos, (short)pDisc->position, -(pDisc->position >> 4));
        Battle_EffectProgramDrawGradientTriangleFan(fanData, 32, nextShadedA, litColorB);
        if (pDisc->timer >= 88) {
            pDisc->ownerSlot = BATTLE_TASK_FREE;
        }
        if (g_BattleIsPaused != 0) {
            return;
        }
        if (pDisc->timer < 18) {
            pDisc->position += pDisc->velocity;
        } else if (pDisc->timer < 68) {
            pDisc->position += (short)(SinFixed(pDisc->angle) * 0xF0 >> 12);
            pDisc->angle += 0x17C;
        } else {
            pDisc->position -= (short)(pDisc->position >> 3);
            if (pDisc->position < 0) {
                pDisc->position = 0;
            }
        }
        (pDisc->timer)++;
    }
}

/*
 * Normalizes the direction from the slot to the shared attachment and computes distance,
 * constructs a trailing endpoint using the stored length, and always draws a two-point primitive
 * with color derived from a slot counter. Updates previous/current short distances and retires
 * when distance is below 60, starts increasing, or length is negative, before checking pause. When
 * unpaused moves toward the attachment at stored speed, shrinks length, grows shrink velocity by
 * an arithmetic eighth and increments color/age counters. Transform query results are unused for
 * rejection.
 */
// FUNCTION: FF7 0x004ea6a0
void __cdecl Battle_EffectProgram7ConvergingStreakTask(void)
{
#pragma pack(push, 1)
    /* Locals by stack slot: see FRAME UNION in lib/codegen.h. */
    union {
        unsigned char storage[56];
        int vertexOutB;
        struct { unsigned char pad_to_4[0x4]; BattleFxConvergingStreak *streak; };
        struct { unsigned char pad_to_8[0x8]; SVECTOR endX; };
        struct { unsigned char pad_to_10[0x10]; VECTOR deltaX; };
        struct { unsigned char pad_to_24[0x24]; int color; };
        struct { unsigned char pad_to_28[0x28]; int distance; };
        struct { unsigned char pad_to_2C[0x2C]; BattleFxStreakPacket *streakPacket; };
        struct { unsigned char pad_to_30[0x30]; int depth; };
        struct { unsigned char pad_to_34[0x34]; int vertexOutA; };
    } frame;
#pragma pack(pop)

    frame.streak = (BattleFxConvergingStreak *)BATTLE_CURRENT_TASK_SLOT;
    frame.deltaX.vx = *(short *)&g_BattleLimitTifaAttachPos - frame.streak->posX;
    frame.deltaX.vy = ((BattleFxVertex *)&g_BattleLimitTifaAttachPos)->baseY - frame.streak->posY;
    frame.deltaX.vz = g_BattleLimitTifaSoundPosZ - frame.streak->posZ;
    frame.distance = NormalizeVectorFixed(&frame.deltaX, &frame.deltaX);
    frame.distance = SqrtToInt(frame.distance);
    frame.endX.vx = frame.streak->posX + (-frame.streak->speed * frame.deltaX.vx >> 12);
    frame.endX.vy = frame.streak->posY + (-frame.streak->speed * frame.deltaX.vy >> 12);
    frame.endX.vz = frame.streak->posZ + (-frame.streak->speed * frame.deltaX.vz >> 12);
    frame.color = frame.streak->colorCounter + 0x38 << 8 | 0x200020;
    SetRotMatrix((void *)g_BattleCameraTransform.matrix);
    SetTransMatrix(g_BattleCameraTransform.matrix);
    RefreshGlobalTransformState();
    frame.streakPacket = (BattleFxStreakPacket *)Gfx_GetPsxPacketScratchPtr();
    frame.depth = Gfx_TransformVertexSlot0ReturnDepth((char *)frame.streak + 4, &frame.vertexOutA, &frame.vertexOutB);
    Gfx_TransformVertexSlot1ReturnDepth((GfxPsxShortVertexSlot *)&frame.endX, &frame.vertexOutA, &frame.vertexOutB);
    frame.streakPacket->colorWord1 = frame.color;
    frame.streakPacket->colorWord0 = frame.color;
    frame.streakPacket->tag = frame.streakPacket->tag & 0xFFFFFF | 0x4000000;
    *(char *)((char *)frame.streakPacket + 7) = 0x52;
    Gfx_DrawPsxPrimitive(frame.streakPacket);
    frame.streak->prevDistance = frame.streak->distance;
    frame.streak->distance = *(short *)&frame.distance;
    if (frame.distance < 60 || (frame.streak->prevDistance < frame.streak->distance || frame.streak->speed < 0)) {
        frame.streak->ownerSlot = BATTLE_TASK_FREE;
    }
    if (g_BattleIsPaused != 0) {
        return;
    }
    frame.streak->posX += (short)(frame.streak->attraction * frame.deltaX.vx >> 12);
    frame.streak->posY += (short)(frame.streak->attraction * frame.deltaX.vy >> 12);
    frame.streak->posZ += (short)(frame.streak->attraction * frame.deltaX.vz >> 12);
    frame.streak->speed -= frame.streak->deceleration;
    frame.streak->deceleration += (short)(frame.streak->deceleration >> 3);
    (frame.streak->colorCounter)++;
    (frame.streak->timer)++;
}

/*
 * Returns the index of the lowest set bit of actorMask among bits 0 through 9. It walks all ten bits
 * counting how many are set but records the position only of the first, so with no bit set in the
 * low ten the return value is the uninitialized local.
 */
// FUNCTION: FF7 0x004ea919
int __cdecl Battle_FirstActorInMask(int actorMask)
{
    int bitIdx;
    int count;
    int firstBit;

    bitIdx = 0;
    for (count = 0; bitIdx < 0xA; bitIdx++) {
        if ((actorMask & 1 << bitIdx) != 0) {
            count++;
            if (count == 1) {
                firstBit = bitIdx;
            }
        }
    }
    return firstBit;
}
} /* extern "C" */
