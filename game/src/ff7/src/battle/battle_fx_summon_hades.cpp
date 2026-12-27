// src/ff7/src/battle/battle_fx_summon_hades.cpp
// Original: unknown (no retail __FILE__ path names this TU)
// Contents: Hades summon effect: loads its resources, runs a camera script and a shared color fade,
//   and drives several timelines. Its tasks spawn and draw ribbons, sprite particle pools, tubes
//   and rings, and meshes clipped by radius or height, with PSX textured triangle and quad drawing.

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
#include "lib/types/polygon.h"
#include "ff7/camera_script.h"
#include <stdlib.h>
#include <string.h>
#include "lib/api/sound.h"
extern "C" {

#pragma intrinsic(memset)

// clang-format off
// GLOBAL: FF7 0x00809cd0
unsigned char g_BattleFxSummonHadesSfxGroups[64] EXE_DATA;
// GLOBAL: FF7 0x00809d10
// PORT(arm): retail literal 0x00809CD0 was the address of g_BattleFxSummonHadesSfxGroups; use the port symbol.
int g_BattleSummonHadesResourceDef = (int)&g_BattleFxSummonHadesSfxGroups;
int g_BattleSummonHadesResourceDefHeadPtr[1] = {
    (int)((char *)&g_BattleFxSummonHadesSfxGroups + 0x10)
};
// clang-format on

// clang-format off
int g_BattleSummonHadesResourceDefDataTail[4] = {
    (int)((char *)&g_BattleFxSummonHadesSfxGroups + 0x20), (int)((char *)&g_BattleFxSummonHadesSfxGroups + 0x30), 0x0, 0x0
};
// GLOBAL: FF7 0x00809d28
struct BattleSummonHadesMeshBlob g_BattleSummonHadesMeshBlob EXE_DATA;
// GLOBAL: FF7 0x00816208
unsigned char g_rawData_00816208[80960] EXE_DATA;
// GLOBAL: FF7 0x00829e48
unsigned char g_BattleSummonHadesVertexIndices[1900] EXE_DATA;
// GLOBAL: FF7 0x0082a5b8
unsigned char g_BattleSummonHadesVertexCoords[1568] EXE_DATA;
// GLOBAL: FF7 0x0082abd8
unsigned char g_BattleSummonHadesPolyCount[2440] EXE_DATA;
// GLOBAL: FF7 0x0082b560
int g_BattleSummonHadesVertexCount = 80956;
int g_BattleSummonHadesVertexCountHeadPtr[1] = {
    (int)((char *)&g_BattleFxSummonHadesResourceNames + 0x0)
};
// GLOBAL: FF7 0x0082b568
int g_BattleSummonHadesVertexCountDataTail[58] EXE_DATA = {
    0x0, 0x0, 0x0, 0, (int)((char *)&g_BattleFxSummonHadesResourceNames + 0xc), 0x0,
    0x0, 0x0, 0, (int)((char *)&g_BattleFxSummonHadesResourceNames + 0x18), 0x0, 0x0,
    0x0, 0, (int)((char *)&g_BattleFxSummonHadesResourceNames + 0x24), 0x0, 0x0, 0x0,
    0, (int)((char *)&g_BattleFxSummonHadesResourceNames + 0x30), (int)((char *)&g_BattleFxSummonHadesResourceNames + 0x3c), 0x0, 0x0, 0,
    (int)((char *)&g_BattleFxSummonHadesResourceNames + 0x48), (int)((char *)&g_BattleFxSummonHadesResourceNames + 0x54), 0x0, 0x0, 0, (int)((char *)&g_BattleFxSummonHadesResourceNames + 0x60),
    (int)((char *)&g_BattleFxSummonHadesResourceNames + 0x6c), 0x0, 0x0, 0, (int)((char *)&g_BattleFxSummonHadesResourceNames + 0x78), 0x0,
    0x0, 0x0, 0, (int)((char *)&g_BattleFxSummonHadesResourceNames + 0x84), 0x0, 0x0,
    0x0, 0, (int)((char *)&g_BattleFxSummonHadesResourceNames + 0x90), 0x0, 0x0, 0x0,
    0, (int)((char *)&g_BattleFxSummonHadesResourceNames + 0x9c), 0x0, 0x0, 0x0, 0,
    (int)((char *)&g_BattleFxSummonHadesResourceNames + 0xa8), 0x0, 0x0, 0x0
};
// GLOBAL: FF7 0x0082b650
int g_BattleSummonHadesColorBlob1[16] EXE_DATA;
// GLOBAL: FF7 0x0082b690
unsigned char g_BattleSummonHadesColorBlob2[320] EXE_DATA;
// GLOBAL: FF7 0x0082b7d0
int g_BattleSummonHadesColorBlob3[4] EXE_DATA;
// GLOBAL: FF7 0x0082b7e0
unsigned char g_BattleSummonHadesAnimBlob[362] EXE_DATA;
// GLOBAL: FF7 0x0082b950
unsigned char g_BattleSummonHadesSpriteReq1[14] EXE_DATA;
// GLOBAL: FF7 0x0082b960
unsigned char g_BattleSummonHadesSpriteReq2[14] EXE_DATA;
// GLOBAL: FF7 0x0082b970
int g_BattleSummonHadesModelReq1[4] EXE_DATA;
// GLOBAL: FF7 0x0082b980
struct BattleSummonHadesSpriteReq3 g_BattleSummonHadesSpriteReq3 EXE_DATA;
// GLOBAL: FF7 0x0082b990
int g_BattleSummonHadesFadingPairSpawnFrames[3] EXE_DATA;
// GLOBAL: FF7 0x0082b99c
int g_BattleSummonHadesFadingPairEndFrame = 17;
// GLOBAL: FF7 0x0082b9a0
int g_BattleSummonHadesRibbonBaseAngles[2] EXE_DATA;
// GLOBAL: FF7 0x0082b9a8
int g_BattleSummonHadesRibbonDrawColor[2] EXE_DATA;
// g_BattleSummonHadesRibbonSpawnFrames is indexed by the code as an array (read by
// BattleFx_SummonHadesRibbonSpawnerTask).
// GLOBAL: FF7 0x0082b9b0
struct BattleSummonHadesRibbonSpawnFrames g_BattleSummonHadesRibbonSpawnFrames EXE_DATA;
// GLOBAL: FF7 0x0082b9b8
struct BattleSummonHadesRadialData g_BattleSummonHadesRadialData EXE_DATA;
// GLOBAL: FF7 0x0082b9d0
struct BattleSummonHadesShrinkSpriteParams g_BattleSummonHadesShrinkSpriteParams EXE_DATA;
// GLOBAL: FF7 0x0082b9d8
int g_BattleSummonHadesClipMeshWidths[4] EXE_DATA;
// GLOBAL: FF7 0x0082b9e8
int g_BattleSummonHadesClipMeshHeights[4] EXE_DATA;
// GLOBAL: FF7 0x0082b9f8
unsigned char g_BattleSummonHadesClipMeshAngles[14] EXE_DATA;
// GLOBAL: FF7 0x0082ba08
unsigned char g_BattleSummonHadesClipMeshDurations[14] EXE_DATA;
// GLOBAL: FF7 0x0082ba18
unsigned char g_BattleSummonHadesClipMeshPosX[16] EXE_DATA;
// GLOBAL: FF7 0x0082ba28
unsigned char g_BattleSummonHadesClipMeshPosZ[14] EXE_DATA;
// GLOBAL: FF7 0x0082ba38
int g_BattleSummonHadesClipMeshSpawnFrames[3] EXE_DATA;
// GLOBAL: FF7 0x0082ba44
int g_BattleSummonHadesClipMeshEndFrame = 20;
// GLOBAL: FF7 0x0082ba48
unsigned char g_BattleSummonHadesClipMeshHeightTargets[14] EXE_DATA;
// GLOBAL: FF7 0x0082ba58
unsigned char g_BattleSummonHadesPairOffsetX[16] EXE_DATA;
// GLOBAL: FF7 0x0082ba68
unsigned char g_BattleSummonHadesPairOffsetZ[14] EXE_DATA;
// GLOBAL: FF7 0x0082ba78
unsigned char g_BattleSummonHadesPairAngleSteps[14] EXE_DATA;
// GLOBAL: FF7 0x0082ba88
struct BattleSummonHadesSpriteReq3 g_BattleSummonHadesPairSprite EXE_DATA;
// GLOBAL: FF7 0x0082ba98
int g_BattleSummonHadesTwoColorRibbonColor = 0x00686868;
// GLOBAL: FF7 0x0082ba9c
int g_BattleSummonHadesTwoColorRibbonDrawColor = 0x00300202;
// The tube task fades its shade from this colour to g_BattleSummonHadesTubeFullColor, then both
// to black.
// GLOBAL: FF7 0x0082baa0
CVECTOR g_BattleSummonHadesTubeFullColor = {0xff, 0xff, 0xff, 0};
// GLOBAL: FF7 0x0082baa4
CVECTOR g_BattleSummonHadesTubeShadeSource = {0, 0, 0x40, 0};
// GLOBAL: FF7 0x0082baa8
BattleSummonHadesColorState g_BattleSummonHadesColorState EXE_DATA;
// GLOBAL: FF7 0x0082bac0
struct BattleSummonHadesColorCycleSprite g_BattleSummonHadesColorCycleSprite EXE_DATA;
// GLOBAL: FF7 0x0082bad8
struct BattleSummonHadesColorCycleSpriteParams g_BattleSummonHadesColorCycleSpriteParams EXE_DATA;
unsigned char g_BattleFxSummonHadesResourceNames[180] =
    "MAGIC_A.TIM\0"
    "MAGIC_A.TIM\0"
    "STONE.TIM\0\0\0"
    "STONE.TIM\0\0\0"
    "FIRE_1.TIM\0\0"
    "FIRE_1.SPT\0\0"
    "FIRE_2.TIM\0\0"
    "FIRE_2.SPT\0\0"
    "SMOKE_1.TIM\0"
    "SMOKE_1.SPT\0"
    "erupt_2.rsd\0"
    "light_1.rsd\0"
    "light_1.rsd\0"
    "light_2.rsd\0"
    "ROPE_1.rsd";
// GLOBAL: FF7 0x00af1c40
short g_BattleSummonHadesRotatedShortMatrix[240] = {0};
unsigned char g_bssPad_00af1e20[32] = {0};
// GLOBAL: FF7 0x00af1e40
PsxMatrix g_BattleSummonHadesWorldMatrix = {0};
// GLOBAL: FF7 0x00af1e60
float g_BattleSummonHadesNdcW[32] = {0};
unsigned char g_bssPad_00af1ee0[128] = {0};
// GLOBAL: FF7 0x00af1f60
float g_BattleSummonHadesNdcZ[32] = {0};
unsigned char g_bssPad_00af1fe0[128] = {0};
// GLOBAL: FF7 0x00af2060
int g_BattleSummonHadesPrevNdcW[32] = {0};
unsigned char g_bssPad_00af20e0[128] = {0};
// GLOBAL: FF7 0x00af2160
int g_BattleSummonHadesPrevNdcZ[32] = {0};
// The table a camera-script operand -k reads as element k of the shorts based at
// g_BattleSummonHadesCameraScriptVars.operandTable.
// GLOBAL: FF7 0x00af21e0
struct BattleSummonHadesCameraScriptVars g_BattleSummonHadesCameraScriptVars = {0};
unsigned char g_bssPad_00af2260[20] = {0};
// GLOBAL: FF7 0x00af2274
struct BattleFxHadesSpriteParticle *g_BattleSummonHadesParticleBuffer = 0;
// GLOBAL: FF7 0x00af2278
int g_BattleSummonHadesRibbonIndex = 0;
unsigned char g_bssPad_00af227c[4] = {0};
// GLOBAL: FF7 0x00af2280
struct BattleFxHadesPositionHistory g_BattleSummonHadesPositionHistory[32] = {0};
// GLOBAL: FF7 0x00af4500
CameraScriptTrack g_BattleSummonHadesCameraFocus = {0};
unsigned char g_bssPad_00af452c[4] = {0};
// GLOBAL: FF7 0x00af4530
unsigned char g_BattleSummonHadesHistoryPoints[15912] = {0};
unsigned char g_bssPad_00af8358[472] = {0};
// GLOBAL: FF7 0x00af8530
struct BattleSummonHadesTimerState g_BattleSummonHadesTimerState = {0};
// GLOBAL: FF7 0x00af8558
struct BattleSummonHadesTargetState g_BattleSummonHadesTargetState = {0};
// GLOBAL: FF7 0x00af8580
struct BattleSummonHadesCirclePoint g_BattleSummonHadesCirclePoints[32] = {0};
unsigned char g_bssPad_00af8680[256] = {0};
// GLOBAL: FF7 0x00af8780
int g_BattleSummonHadesCircleVertices[32] = {0};
unsigned char g_bssPad_00af8800[128] = {0};
// GLOBAL: FF7 0x00af8880
int g_BattleSummonHadesPrevCircleVertices[32] = {0};
unsigned char g_bssPad_00af8900[128] = {0};
// GLOBAL: FF7 0x00af8980
int g_BattleSummonHadesCasterActor = 0;
// GLOBAL: FF7 0x00af8984
int g_BattleSummonHadesSpawnRadius = 0;
// GLOBAL: FF7 0x00af8988
CameraScriptTrack * g_pBattleSummonHadesCameraTrack = 0;
// GLOBAL: FF7 0x00af898c
CameraScriptTrack * g_pBattleSummonHadesCameraOther = 0;
// GLOBAL: FF7 0x00af8990
CameraScriptTrack g_BattleSummonHadesCameraEye = {0};
unsigned char g_bssPad_00af89bc[4] = {0};
// clang-format on
// The Hades model's local transform: the facing rotation scaled by 0xE00, raised by 0x681.
typedef struct {
    PsxMatrix matrix;
    short pad;
} BattleSummonHadesModelMatrix;
// clang-format off
// GLOBAL: FF7 0x00af89c0
BattleSummonHadesModelMatrix g_BattleSummonHadesModelMatrix = {0};
// GLOBAL: FF7 0x00af89e0
PsxMatrix g_BattleSummonHadesCombinedMatrix = {0};
// GLOBAL: FF7 0x00af8a00
struct GfxTableCursor *g_pBattleSummonHadesTableCursor = 0;
unsigned char g_bssPad_00af8a04[4] = {0};
// The facing rotation built from g_BattleSummonHadesFacingAngles; the 30-byte matrix runs on over the next objects.
// GLOBAL: FF7 0x00af8a08
int g_BattleSummonHadesFacingMatrix = 0;
unsigned char g_bssPad_00af8a0c[4] = {0};
unsigned char g_bssPad_00af8a10[16] = {0};
// GLOBAL: FF7 0x00af8a20
struct BattleSpecialSnowstormParticleData g_BattleSummonHadesPlacementZ = {0};
// The rotation the radius-clamped mesh task builds; the camera shake moves its t[1].
// GLOBAL: FF7 0x00af8a28
PsxMatrix g_BattleSummonHadesRotationMatrix = {0};
// GLOBAL: FF7 0x00af8a48
struct BattleLimitTifaRibbonPointBuffer0 g_BattleSummonHadesFacingAngles = {0};
unsigned char g_bssPad_00af8a4c[4] = {0};
// GLOBAL: FF7 0x00af8a50
int g_BattleSummonHadesFadeInColor = 0;
unsigned char g_bssPad_00af8a54[4] = {0};
// GLOBAL: FF7 0x00af8a58
short g_BattleSummonHadesFadingPairScaleMatrix = 0;
unsigned char g_bssPad_00af8a5c[4] = {0};
// GLOBAL: FF7 0x00af8a60
short g_BattleSummonHadesFadingPairScaleMatrixM11 = 0;
unsigned char g_bssPad_00af8a64[4] = {0};
// GLOBAL: FF7 0x00af8a68
short g_BattleSummonHadesFadingPairScaleMatrixM22 = 0;
unsigned char g_bssPad_00af8a6c[4] = {0};
unsigned char g_bssPad_00af8a70[8] = {0};
// GLOBAL: FF7 0x00af8a78
int g_BattleSummonHadesRibbonColor = 0;
// GLOBAL: FF7 0x00af8a7c
int g_BattleSummonHadesRibbonEndColor = 0;
// GLOBAL: FF7 0x00af8a80
int g_BattleSummonHadesRibbonEndDrawColor = 0;
unsigned char g_bssPad_00af8a84[4] = {0};
// GLOBAL: FF7 0x00af8a88
short g_BattleSummonHadesGrowScaleMatrix = 0;
unsigned char g_bssPad_00af8a8c[4] = {0};
// GLOBAL: FF7 0x00af8a90
short g_BattleSummonHadesGrowScaleMatrixM11 = 0;
unsigned char g_bssPad_00af8a94[4] = {0};
// GLOBAL: FF7 0x00af8a98
struct BattleSummonHadesGrowState g_BattleSummonHadesGrowState = {0};
// GLOBAL: FF7 0x00af8aa8
short g_BattleSummonHadesShrinkScaleMatrix = 0;
unsigned char g_bssPad_00af8aac[4] = {0};
// GLOBAL: FF7 0x00af8ab0
short g_BattleSummonHadesShrinkScaleMatrixM11 = 0;
unsigned char g_bssPad_00af8ab4[4] = {0};
// GLOBAL: FF7 0x00af8ab8
struct BattleSummonHadesShrinkState g_BattleSummonHadesShrinkState = {0};
// GLOBAL: FF7 0x00af8ac8
short g_BattleSummonHadesPairScaleMatrix = 0;
unsigned char g_bssPad_00af8acc[4] = {0};
// GLOBAL: FF7 0x00af8ad0
short g_BattleSummonHadesPairScaleMatrixM11 = 0;
unsigned char g_bssPad_00af8ad4[4] = {0};
// GLOBAL: FF7 0x00af8ad8
short g_BattleSummonHadesPairScaleMatrixM22 = 0;
unsigned char g_bssPad_00af8adc[4] = {0};
unsigned char g_bssPad_00af8ae0[8] = {0};
// GLOBAL: FF7 0x00af8ae8
unsigned char g_BattleSummonHadesRisingRingScaleMatrix[4] = {0};
unsigned char g_bssPad_00af8aec[4] = {0};
// GLOBAL: FF7 0x00af8af0
short g_BattleSummonHadesRisingRingScaleMatrixM11 = 0;
unsigned char g_bssPad_00af8af4[4] = {0};
// GLOBAL: FF7 0x00af8af8
unsigned char g_BattleSummonHadesRisingRingPosition[16] = {0};
// GLOBAL: FF7 0x00af8b08
short g_BattleSummonHadesColorCycleScaleMatrix = 0;
unsigned char g_bssPad_00af8b0c[4] = {0};
// GLOBAL: FF7 0x00af8b10
short g_BattleSummonHadesColorCycleScaleMatrixM11 = 0;
unsigned char g_bssPad_00af8b14[4] = {0};
// GLOBAL: FF7 0x00af8b18
struct BattleSummonHadesColorCycleState g_BattleSummonHadesColorCycleState = {0};
// clang-format on

#pragma intrinsic(memcpy)
#pragma function(memcpy)

/*
 * When the engine context exists and the Hades resource cache is empty, builds summon/hardeath
 * with a default-duration record, creates resource type 12 using g_BattleSummonHadesVertexCount, and registers
 * g_BattleSummonHadesResourceDef sound groups.
 */
// FUNCTION: FF7 0x004b62b0
void __cdecl BattleFx_SummonLoadResHades(void)
{
    GfxModelTableBank *stage;
    GfxResourceRequest requestSlot;
    int kind;
    char pathText[200];
    GfxResourceRequest *pRequest;
    int resourceTable;

    if (g_pBattle3dScene != 0 && g_pBattleSummonHadesTableCursor == 0) {
        kind = 0xC;
        resourceTable = (int)&g_BattleSummonHadesVertexCount;
        stage = (GfxModelTableBank *)g_pBattle3dScene->modelTableBank;
        pRequest = &requestSlot;
        Gfx_InitResourceRequest(pRequest);
        ((BattleFxDiamondCardResource *)pRequest)->groupTag = 0;
        // STRING: FF7 0x0082bb94
        ((BattleFxDiamondCardResource *)pRequest)->resourcePath = (int)BattleFx_BuildResourcePath("summon/hardeath", pathText);
        Gfx_LoadModelTableIfAbsent(kind, resourceTable, pRequest, &g_pBattleSummonHadesTableCursor, stage);
        SfxRegisterSoundGroups((struct SoundGroup **)&g_BattleSummonHadesResourceDef);
    }
}

/*
 * Calls BattleFx_SummonLoadResHades, then BattleFx_SummonBeginHades with both arguments, and returns zero.
 */
// FUNCTION: FF7 0x004b6351
int __cdecl BattleFx_SummonEnterHades(int targetMask, int actorIdx)
{
    BattleFx_SummonLoadResHades();
    BattleFx_SummonBeginHades(targetMask, actorIdx);
    return 0;
}

/*
 * Allocates a slot for BattleFx_SummonHadesSpawnTimeline, stores the address of g_BattleSummonHadesMeshBlob in g_BattleSummonHadesParticleBuffer, stores
 * the target mask in g_BattleSummonHadesTargetState and the caster in g_BattleSummonHadesCasterActor, and clears g_BattleSummonHadesTimerState.
 */
// FUNCTION: FF7 0x004b636d
void __cdecl BattleFx_SummonBeginHades(int targetMask, int actorIdx)
{
    Battle_AllocateResourceSlot(BattleFx_SummonHadesSpawnTimeline);
    g_BattleSummonHadesParticleBuffer = (BattleFxHadesSpriteParticle *)&g_BattleSummonHadesMeshBlob;
    (g_BattleSummonHadesTargetState.actorMask) = targetMask;
    g_BattleSummonHadesCasterActor = actorIdx;
    (g_BattleSummonHadesTimerState.timer) = 0;
}

/*
 * Retires the current task, starts the effect controller at the target-mask centroid and
 * initializes shared rotation/scale/translation matrices. Chooses the camera-side Z offset from
 * centroid and actor Z, initializes fifteen rotated rows of short values and invokes the shared
 * setup helper. Runs while paused. These shared relationships establish only a logical effect
 * group.
 */
// FUNCTION: FF7 0x004b63a4
void __cdecl BattleFx_SummonHadesSpawnTimeline(void)
{
#pragma pack(push, 1)
    /* Locals by stack slot: see FRAME UNION in lib/codegen.h. */
    union {
        unsigned char storage[44];
        BattleFxHadesSpawnRecord *spawnRecord;
        struct { unsigned char pad_to_4[0x4]; int blobCursor; };
        struct { unsigned char pad_to_8[0x8]; int colIndex; };
        struct { unsigned char pad_to_C[0xC]; int rowIndex; };
        struct { unsigned char pad_to_10[0x10]; SVECTOR angleX; };
        struct { unsigned char pad_to_18[0x18]; short blobValue; };
        struct { unsigned char pad_to_1C[0x1C]; VECTOR scaleVec; };
    } frame;
#pragma pack(pop)

    frame.spawnRecord = (BattleFxHadesSpawnRecord *)BATTLE_CURRENT_TASK_SLOT;
    frame.spawnRecord->ownerSlot = BATTLE_TASK_FREE;
    frame.spawnRecord = (BattleFxHadesSpawnRecord *)BATTLE_NEW_TASK_SLOT(BattleFx_SummonHadesTimelineTask);
    Battle_GetActorMaskCentroid((g_BattleSummonHadesTargetState.actorMask), (short *)((int)frame.spawnRecord + 4));
    RotMatrix((SVECTOR *)&g_BattleSummonHadesFacingAngles, &g_BattleSummonHadesModelMatrix.matrix);
    frame.scaleVec.vz = 0xE00 /* 0.875 */;
    frame.scaleVec.vy = frame.scaleVec.vz;
    frame.scaleVec.vx = frame.scaleVec.vy;
    ScaleMatrix(&g_BattleSummonHadesModelMatrix.matrix, &frame.scaleVec);
    g_BattleSummonHadesModelMatrix.matrix.t[0] = 0;
    g_BattleSummonHadesModelMatrix.matrix.t[1] = 0xFFFFF97F;
    g_BattleSummonHadesModelMatrix.matrix.t[2] = 0;
    if (frame.spawnRecord->posZ < g_BattleActorRecords[g_BattleSummonHadesCasterActor].posZ) {
        g_BattleSummonHadesPlacementZ.placementZ = frame.spawnRecord->posZ + 5500;
    } else {
        g_BattleSummonHadesFacingAngles.targetBoneMaxY = 0x800 /* 180 deg */;
        g_BattleSummonHadesPlacementZ.placementZ = frame.spawnRecord->posZ - 5500;
    }
    RotMatrix((SVECTOR *)&g_BattleSummonHadesFacingAngles, &g_BattleSummonHadesFacingMatrix);
    frame.angleX.vx = 0;
    frame.angleX.vy = 0x64;
    frame.angleX.vz = 0;
    RotMatrix(&frame.angleX, &g_BattleSummonHadesRotationMatrix);
    frame.blobCursor = (int)&g_BattleSummonHadesMeshBlob.meshHeader;
    for (frame.rowIndex = 0; frame.rowIndex < 15; frame.rowIndex++) {
        frame.blobValue = *(short *)frame.blobCursor;
        frame.blobCursor += 2;
        *(short *)((char *)&g_BattleSummonHadesRotatedShortMatrix + (frame.rowIndex << 5)) = 0;
        for (frame.colIndex = 0; frame.colIndex < 15; frame.colIndex++) {
            *(short *)((char *)&(*(short *)((char *)&g_BattleSummonHadesRotatedShortMatrix + 2)) + ((frame.colIndex << 5) + (frame.colIndex + frame.rowIndex) % 15 * 2)) = frame.blobValue;
        }
    }
    BattleFx_HadesSpawnCameraScript((int)&g_BattleSummonHadesAnimBlob, (int)&g_BattleSummonHadesFacingMatrix, g_BattleSummonHadesCasterActor);
}

// Allocates a 0x20-byte resource slot for BattleFx_HadesRunCameraScript and stores param1, param2
// and flags in it. flags is stored as a word.
// FUNCTION: FF7 0x004b6568
void __cdecl BattleFx_HadesSpawnCameraScript(int scriptA, int scriptB, int flags)
{
    BattleFxHadesCameraScriptSlot *entry;

    entry = (BattleFxHadesCameraScriptSlot *)BATTLE_NEW_TASK_SLOT(BattleFx_HadesRunCameraScript);
    entry->param1 = scriptA;
    entry->param2 = scriptB;
    entry->flags = flags;
}

/*
 * Interprets separate eye/focus tracks while unpaused until both have durations, supporting waits,
 * absolute positions, linear/radial/accelerated/eased movement, actor/bone anchors, anchor
 * clearing, a shared field command and mode-nine output suppression. Invalid commands retire
 * immediately. Advances both tracks, then publishes camera output even while paused, through the
 * task matrix or direct copies and optional actor/bone offsets.
 */
// FUNCTION: FF7 0x004b65a8
void __cdecl BattleFx_HadesRunCameraScript(void)
{
    /* VC5 hash order fixes the slots: p=easing, q=wide vector, r=task,
       s=transform flags, t=track index, u/w=scratch vectors. v and x retain
       the original unused frame space (v is the easing-loop index in the
       nine-command dialect). The opcode i follows that space. */
    CameraScriptTask *taskPtr;
    int *wideVec;
    int easedVal;
    int trackIndex;
    int bits;
    int v;
    CameraScriptVector *vecA;
    CameraScriptVector *vecB;
    int x[66];
    short opcode;

    taskPtr = (CameraScriptTask *)((char *)BATTLE_CURRENT_TASK_SLOT);
    vecA = (CameraScriptVector *)Gfx_GetPsxScratchpadPtr(0);
    vecB = vecA + 1;
    wideVec = (int *)(vecB + 1);
    if (g_BattleIsPaused == 0) {
        if (taskPtr->initialized == 0) {
            g_BattleSummonHadesCameraEye.frames = 0;
            g_BattleSummonHadesCameraFocus.frames = 0;
            g_BattleSummonHadesCameraEye.actor = -1;
            g_BattleSummonHadesCameraFocus.actor = -1;
            taskPtr->initialized = 1;
        }
        while (g_BattleSummonHadesCameraEye.frames == 0 || g_BattleSummonHadesCameraFocus.frames == 0) {
            opcode = *taskPtr->cursor++;
            if (opcode & 0x40) {
                g_pBattleSummonHadesCameraTrack = &g_BattleSummonHadesCameraEye;
                g_pBattleSummonHadesCameraOther = &g_BattleSummonHadesCameraFocus;
            } else {
                g_pBattleSummonHadesCameraTrack = &g_BattleSummonHadesCameraFocus;
                g_pBattleSummonHadesCameraOther = &g_BattleSummonHadesCameraEye;
            }
            g_pBattleSummonHadesCameraTrack->mode = opcode & ~0xc0;
            switch (g_pBattleSummonHadesCameraTrack->mode) {
            case SUMMON_CAMERA_WAIT:
                g_pBattleSummonHadesCameraTrack->frames = BattleFx_HadesReadCameraScriptOperand(&taskPtr->cursor);
                break;
            case SUMMON_CAMERA_SET_POSITION:
                g_pBattleSummonHadesCameraTrack->position.x = *taskPtr->cursor++;
                g_pBattleSummonHadesCameraTrack->position.y = *taskPtr->cursor++;
                g_pBattleSummonHadesCameraTrack->position.z = *taskPtr->cursor++;
                break;
            case SUMMON_CAMERA_MOVE_LINEAR:
                g_pBattleSummonHadesCameraTrack->frames = BattleFx_HadesReadCameraScriptOperand(&taskPtr->cursor);
                g_pBattleSummonHadesCameraTrack->velocity.x = (*taskPtr->cursor++ - g_pBattleSummonHadesCameraTrack->position.x) / g_pBattleSummonHadesCameraTrack->frames;
                g_pBattleSummonHadesCameraTrack->velocity.y = (*taskPtr->cursor++ - g_pBattleSummonHadesCameraTrack->position.y) / g_pBattleSummonHadesCameraTrack->frames;
                g_pBattleSummonHadesCameraTrack->velocity.z = (*taskPtr->cursor++ - g_pBattleSummonHadesCameraTrack->position.z) / g_pBattleSummonHadesCameraTrack->frames;
                break;
            case SUMMON_CAMERA_MOVE_ORBIT:
                vecA->x = g_pBattleSummonHadesCameraOther->position.x - g_pBattleSummonHadesCameraTrack->position.x;
                vecA->y = g_pBattleSummonHadesCameraOther->position.y - g_pBattleSummonHadesCameraTrack->position.y;
                vecA->z = g_pBattleSummonHadesCameraOther->position.z - g_pBattleSummonHadesCameraTrack->position.z;
                g_pBattleSummonHadesCameraTrack->distance = SqrtToInt(vecA->x * vecA->x + vecA->y * vecA->y + vecA->z * vecA->z);
                g_pBattleSummonHadesCameraTrack->base = g_pBattleSummonHadesCameraTrack->position;
                g_pBattleSummonHadesCameraTrack->frames = BattleFx_HadesReadCameraScriptOperand(&taskPtr->cursor);
                vecA->x = *taskPtr->cursor++;
                vecA->y = *taskPtr->cursor++;
                vecA->z = *taskPtr->cursor++;
                g_pBattleSummonHadesCameraTrack->velocity.x = (vecA->x - g_pBattleSummonHadesCameraTrack->position.x) / g_pBattleSummonHadesCameraTrack->frames;
                g_pBattleSummonHadesCameraTrack->velocity.y = (vecA->y - g_pBattleSummonHadesCameraTrack->position.y) / g_pBattleSummonHadesCameraTrack->frames;
                g_pBattleSummonHadesCameraTrack->velocity.z = (vecA->z - g_pBattleSummonHadesCameraTrack->position.z) / g_pBattleSummonHadesCameraTrack->frames;
                switch (g_pBattleSummonHadesCameraOther->mode) {
                case SUMMON_CAMERA_MOVE_LINEAR:
                    vecB->x = g_pBattleSummonHadesCameraOther->position.x + g_pBattleSummonHadesCameraOther->velocity.x * g_pBattleSummonHadesCameraTrack->frames;
                    vecB->y = g_pBattleSummonHadesCameraOther->position.y + g_pBattleSummonHadesCameraOther->velocity.y * g_pBattleSummonHadesCameraTrack->frames;
                    vecB->z = g_pBattleSummonHadesCameraOther->position.z + g_pBattleSummonHadesCameraOther->velocity.z * g_pBattleSummonHadesCameraTrack->frames;
                    break;
                default:
                    vecB->x = g_pBattleSummonHadesCameraOther->position.x;
                    vecB->y = g_pBattleSummonHadesCameraOther->position.y;
                    vecB->z = g_pBattleSummonHadesCameraOther->position.z;
                    break;
                }
                vecA->x -= vecB->x;
                vecA->y -= vecB->y;
                vecA->z -= vecB->z;
                g_pBattleSummonHadesCameraTrack->delta = (SqrtToInt(vecA->x * vecA->x + vecA->y * vecA->y + vecA->z * vecA->z) - g_pBattleSummonHadesCameraTrack->distance) / g_pBattleSummonHadesCameraTrack->frames;
                break;
            case SUMMON_CAMERA_MOVE_ACCEL:
                g_pBattleSummonHadesCameraTrack->frames = BattleFx_HadesReadCameraScriptOperand(&taskPtr->cursor);
                vecA->x = *taskPtr->cursor++ - g_pBattleSummonHadesCameraTrack->position.x;
                vecA->y = *taskPtr->cursor++ - g_pBattleSummonHadesCameraTrack->position.y;
                vecA->z = *taskPtr->cursor++ - g_pBattleSummonHadesCameraTrack->position.z;
                g_pBattleSummonHadesCameraTrack->base.x = ((vecA->x - g_pBattleSummonHadesCameraTrack->velocity.x * g_pBattleSummonHadesCameraTrack->frames) * 2) / (g_pBattleSummonHadesCameraTrack->frames * g_pBattleSummonHadesCameraTrack->frames);
                g_pBattleSummonHadesCameraTrack->base.y = ((vecA->y - g_pBattleSummonHadesCameraTrack->velocity.y * g_pBattleSummonHadesCameraTrack->frames) * 2) / (g_pBattleSummonHadesCameraTrack->frames * g_pBattleSummonHadesCameraTrack->frames);
                g_pBattleSummonHadesCameraTrack->base.z = ((vecA->z - g_pBattleSummonHadesCameraTrack->velocity.z * g_pBattleSummonHadesCameraTrack->frames) * 2) / (g_pBattleSummonHadesCameraTrack->frames * g_pBattleSummonHadesCameraTrack->frames);
                break;
            case SUMMON_CAMERA_MOVE_EASED:
                g_pBattleSummonHadesCameraTrack->frames = BattleFx_HadesReadCameraScriptOperand(&taskPtr->cursor);
                g_pBattleSummonHadesCameraTrack->easing = *taskPtr->cursor++;
                g_pBattleSummonHadesCameraTrack->distance = 0;
                g_pBattleSummonHadesCameraTrack->delta = 0x1000 / g_pBattleSummonHadesCameraTrack->frames;
                g_pBattleSummonHadesCameraTrack->base.x = g_pBattleSummonHadesCameraTrack->position.x;
                g_pBattleSummonHadesCameraTrack->base.y = g_pBattleSummonHadesCameraTrack->position.y;
                g_pBattleSummonHadesCameraTrack->base.z = g_pBattleSummonHadesCameraTrack->position.z;
                g_pBattleSummonHadesCameraTrack->velocity.x = *taskPtr->cursor++ - g_pBattleSummonHadesCameraTrack->position.x;
                g_pBattleSummonHadesCameraTrack->velocity.y = *taskPtr->cursor++ - g_pBattleSummonHadesCameraTrack->position.y;
                g_pBattleSummonHadesCameraTrack->velocity.z = *taskPtr->cursor++ - g_pBattleSummonHadesCameraTrack->position.z;
                break;
            case SUMMON_CAMERA_ATTACH_BONE:
                if ((g_pBattleSummonHadesCameraTrack->actor = *taskPtr->cursor++) == 0)
                    g_pBattleSummonHadesCameraTrack->actor = taskPtr->actor;
                g_pBattleSummonHadesCameraTrack->bone = *taskPtr->cursor++;
                break;
            case SUMMON_CAMERA_DETACH:
                g_pBattleSummonHadesCameraTrack->actor = -1;
                break;
            case SUMMON_CAMERA_WAIT_NO_WRITEBACK:
                g_pBattleSummonHadesCameraTrack->frames = BattleFx_HadesReadCameraScriptOperand(&taskPtr->cursor);
                break;
            case SUMMON_CAMERA_SET_SCRIPT_VALUE:
                g_BattleCameraScriptValue = *taskPtr->cursor++;
                break;
            default:
                taskPtr->active = -1;
                return;
            }
        }
        g_pBattleSummonHadesCameraTrack = &g_BattleSummonHadesCameraEye;
        g_pBattleSummonHadesCameraOther = &g_BattleSummonHadesCameraFocus;
        for (trackIndex = 0; trackIndex < 2; trackIndex++) {
            switch (g_pBattleSummonHadesCameraTrack->mode) {
            case SUMMON_CAMERA_WAIT:
                break;
            case SUMMON_CAMERA_MOVE_ACCEL:
                g_pBattleSummonHadesCameraTrack->velocity.x += g_pBattleSummonHadesCameraTrack->base.x;
                g_pBattleSummonHadesCameraTrack->velocity.y += g_pBattleSummonHadesCameraTrack->base.y;
                g_pBattleSummonHadesCameraTrack->velocity.z += g_pBattleSummonHadesCameraTrack->base.z;
            case SUMMON_CAMERA_MOVE_LINEAR:
                g_pBattleSummonHadesCameraTrack->position.x += g_pBattleSummonHadesCameraTrack->velocity.x;
                g_pBattleSummonHadesCameraTrack->position.y += g_pBattleSummonHadesCameraTrack->velocity.y;
                g_pBattleSummonHadesCameraTrack->position.z += g_pBattleSummonHadesCameraTrack->velocity.z;
                break;
            case SUMMON_CAMERA_MOVE_ORBIT:
                g_pBattleSummonHadesCameraTrack->base.x += g_pBattleSummonHadesCameraTrack->velocity.x;
                g_pBattleSummonHadesCameraTrack->base.y += g_pBattleSummonHadesCameraTrack->velocity.y;
                g_pBattleSummonHadesCameraTrack->base.z += g_pBattleSummonHadesCameraTrack->velocity.z;
                g_pBattleSummonHadesCameraTrack->distance += g_pBattleSummonHadesCameraTrack->delta;
                wideVec[0] = g_pBattleSummonHadesCameraOther->position.x - g_pBattleSummonHadesCameraTrack->base.x;
                wideVec[1] = g_pBattleSummonHadesCameraOther->position.y - g_pBattleSummonHadesCameraTrack->base.y;
                wideVec[2] = g_pBattleSummonHadesCameraOther->position.z - g_pBattleSummonHadesCameraTrack->base.z;
                VectorNormalToSVector(wideVec, (short *)vecA);
                g_pBattleSummonHadesCameraTrack->position.x = g_pBattleSummonHadesCameraOther->position.x - ((vecA->x * g_pBattleSummonHadesCameraTrack->distance) >> 12);
                g_pBattleSummonHadesCameraTrack->position.y = g_pBattleSummonHadesCameraOther->position.y - ((vecA->y * g_pBattleSummonHadesCameraTrack->distance) >> 12);
                g_pBattleSummonHadesCameraTrack->position.z = g_pBattleSummonHadesCameraOther->position.z - ((vecA->z * g_pBattleSummonHadesCameraTrack->distance) >> 12);
                break;
            case SUMMON_CAMERA_MOVE_EASED:
                g_pBattleSummonHadesCameraTrack->distance += g_pBattleSummonHadesCameraTrack->delta;
                easedVal = g_pBattleSummonHadesCameraTrack->distance;
                easedVal = BattleFx_HadesApplyCameraEasing(easedVal, g_pBattleSummonHadesCameraTrack->easing);
                g_pBattleSummonHadesCameraTrack->position.x = g_pBattleSummonHadesCameraTrack->base.x + ((g_pBattleSummonHadesCameraTrack->velocity.x * easedVal) >> 12);
                g_pBattleSummonHadesCameraTrack->position.y = g_pBattleSummonHadesCameraTrack->base.y + ((g_pBattleSummonHadesCameraTrack->velocity.y * easedVal) >> 12);
                g_pBattleSummonHadesCameraTrack->position.z = g_pBattleSummonHadesCameraTrack->base.z + ((g_pBattleSummonHadesCameraTrack->velocity.z * easedVal) >> 12);
                break;
            }
            g_pBattleSummonHadesCameraTrack->frames--;
            g_pBattleSummonHadesCameraTrack = &g_BattleSummonHadesCameraFocus;
            g_pBattleSummonHadesCameraOther = &g_BattleSummonHadesCameraEye;
        }
    }
    if (taskPtr->matrix) {
        if (g_BattleSummonHadesCameraEye.mode != 9) {
            SetRotMatrix(taskPtr->matrixPtr);
            SetTransMatrix(taskPtr->matrixPtr);
            if (g_BattleSummonHadesCameraEye.actor == -1) {
                RotTransPoint(&g_BattleSummonHadesCameraEye.position, wideVec, &bits);
                g_BattleCameraPosition.cameraPosX = wideVec[0];
                g_BattleCameraPosition.cameraPosY = wideVec[1];
                g_BattleCameraPosZ = wideVec[2];
            } else {
                RotateSVectorByInstalledMatrix(&g_BattleSummonHadesCameraEye.position, wideVec);
                if (g_BattleSummonHadesCameraEye.bone != -1) {
                    Battle_GetBoneWorldPos(g_BattleSummonHadesCameraEye.actor, g_BattleSummonHadesCameraEye.bone, (short *)vecA);
                } else {
                    vecA->x = g_BattleActorRecords[g_BattleSummonHadesCameraEye.actor].posX;
                    vecA->y = g_BattleActorRecords[g_BattleSummonHadesCameraEye.actor].posY;
                    vecA->z = g_BattleActorRecords[g_BattleSummonHadesCameraEye.actor].posZ;
                }
                g_BattleCameraPosition.cameraPosX = wideVec[0] + vecA->x;
                g_BattleCameraPosition.cameraPosY = wideVec[1] + vecA->y;
                g_BattleCameraPosZ = wideVec[2] + vecA->z;
                SetRotMatrix(taskPtr->matrixPtr);
                SetTransMatrix(taskPtr->matrixPtr);
            }
        }
        if (g_BattleSummonHadesCameraFocus.mode != 9) {
            if (g_BattleSummonHadesCameraFocus.actor == -1) {
                RotTransPoint(&g_BattleSummonHadesCameraFocus.position, wideVec, &bits);
                g_BattleCameraFocalPoint.focalPointX = wideVec[0];
                g_BattleCameraFocalPoint.focalPointY = wideVec[1];
                g_BattleCameraFocusZ = wideVec[2];
            } else {
                RotateSVectorByInstalledMatrix(&g_BattleSummonHadesCameraFocus.position, wideVec);
                if (g_BattleSummonHadesCameraFocus.bone != -1) {
                    Battle_GetBoneWorldPos(g_BattleSummonHadesCameraFocus.actor, g_BattleSummonHadesCameraFocus.bone, (short *)vecA);
                } else {
                    vecA->x = g_BattleActorRecords[g_BattleSummonHadesCameraFocus.actor].posX;
                    vecA->y = g_BattleActorRecords[g_BattleSummonHadesCameraFocus.actor].posY;
                    vecA->z = g_BattleActorRecords[g_BattleSummonHadesCameraFocus.actor].posZ;
                }
                g_BattleCameraFocalPoint.focalPointX = wideVec[0] + vecA->x;
                g_BattleCameraFocalPoint.focalPointY = wideVec[1] + vecA->y;
                g_BattleCameraFocusZ = wideVec[2] + vecA->z;
            }
        }
    } else {
        if (g_BattleSummonHadesCameraEye.mode != 9) {
            *(int *)&g_BattleCameraPosition = *(int *)&g_BattleSummonHadesCameraEye.position;
            *(int *)&g_BattleCameraPosZ = *(int *)&g_BattleSummonHadesCameraEye.position.z;
        }
        if (g_BattleSummonHadesCameraFocus.mode != 9) {
            *(int *)&g_BattleCameraFocalPoint = *(int *)&g_BattleSummonHadesCameraFocus.position;
            *(int *)&g_BattleCameraFocusZ = *(int *)&g_BattleSummonHadesCameraFocus.position.z;
        }
    }
}

/*
 * Fetches the next short from a script cursor: reads the short at *cursor, advances that pointer by
 * 2, and if the value is negative treats its negation as an index into the short table at
 * g_BattleSummonHadesCameraScriptVars.operandTable and returns that entry instead. So non-negative values are literals and negative
 * values are indirections through a variable table. Returns the resulting short.
 */
// FUNCTION: FF7 0x004b74ee
short __cdecl BattleFx_HadesReadCameraScriptOperand(void *cursor)
{
    int operand;

    operand = *(short *)((char *)*(int *)cursor);
    *(int *)cursor += 2;
    if (operand < 0) {
        operand = (&g_BattleSummonHadesCameraScriptVars.operandTable)[-operand];
    }
    return (short)operand;
}

/*
 * Fixed-point easing: repeatedly folds a (0..0x1000) through SinFixed(a/4) b>>8 times, mirrored
 * around 0x1000 when b is negative, then blends the result with the original a by the low byte of
 * b plus one, >> 8. Returns a unchanged when b is 0.
 */
// FUNCTION: FF7 0x004b7528
int __cdecl BattleFx_HadesApplyCameraEasing(int value, int easingSpec)
{
    int foldIndex;
    int base;
    int foldCnt;

    base = value;
    if (easingSpec > 0) {
        foldCnt = easingSpec >> 8;
        for (foldIndex = 0; foldIndex < foldCnt; foldIndex++) {
            value = SinFixed(value / 4);
        }
    } else if (easingSpec < 0) {
        easingSpec = -easingSpec;
        foldCnt = easingSpec >> 8;
        value = 0x1000 - value;
        for (foldIndex = 0; foldIndex < foldCnt; foldIndex++) {
            value = SinFixed(value / 4);
        }
        value = 0x1000 - value;
    } else {
        return value;
    }
    foldCnt = (easingSpec & 0xFF) + 1;
    value = (value * foldCnt + base * (0x100 - foldCnt)) >> 8;
    return value;
}

/*
 * Composes two shared camera/effect matrices before checking pause. Unpaused calls schedule
 * callbacks and sound-bank switches at successive phase starts, including particle/history
 * controllers, release three sound groups in intermediate phases and six sound buffers at final
 * cleanup. Retires only at the explicit final-phase offset 68, then advances age; phase timing
 * does not prove original TU membership.
 */
// FUNCTION: FF7 0x004b7614
void __cdecl BattleFx_SummonHadesTimelineTask(void)
{
    int stage;
    BattleTaskSlot *task;

    MultiplyMatrix((void *)g_BattleCameraTransform.matrix, &g_BattleSummonHadesFacingMatrix, &g_BattleSummonHadesWorldMatrix);
    MultiplyMatrix(&g_BattleSummonHadesWorldMatrix, &g_BattleSummonHadesModelMatrix.matrix, &g_BattleSummonHadesCombinedMatrix);
    if (g_BattleIsPaused != 0) {
        return;
    }
    task = BATTLE_CURRENT_TASK_SLOT;
    stage = task->frameCounter;
    if (stage < 5) {
        if (stage == 0) {
            Battle_AllocateResourceSlot(BattleFx_SummonHadesSharedColorFadeInTask);
        }
    } else {
        stage -= 5;
        if (stage < 40) {
            if (stage == 0) {
                Battle_AllocateResourceSlot(BattleFx_SummonHadesFadingSpriteModelPairEmitterTask);
                Battle_AllocateResourceSlot(BattleFx_SummonHadesRibbonSpawnerTask);
                Battle_DispatchSfxOpcodeDirect(SOUND_SFX_PLAY_3, 0x40, 0);
            }
        } else {
            stage -= 40;
            if (stage < 10) { /* empty first arm: lib/codegen.h */
            } else {
                stage -= 10;
                if (stage < 60) {
                    if (stage == 0) {
                        Battle_AllocateResourceSlot(BattleFx_SummonHadesRadiusClampedMeshSpawnTimeline);
                    }
                } else {
                    stage -= 60;
                    if (stage < 60) {
                        if (stage == 0) {
                            Battle_AllocateResourceSlot(BattleFx_SummonHadesHeightClippedMeshSpawnTimeline);
                        }
                    } else {
                        stage -= 60;
                        if (stage < 30) {
                            if (stage == 0) {
                                Battle_AllocateResourceSlot(BattleFx_SummonHadesSpriteModelPairSpawnTimeline);
                            }
                            if (stage == 3) {
                                Battle_DispatchSfxOpcodeDirect(SOUND_SFX_PLAY_3, 0x40, 1);
                            }
                        } else {
                            stage -= 30;
                            if (stage < 30) {
                                if (stage == 0) {
                                    g_BattleSummonHadesRibbonIndex = 0;
                                    Battle_AllocateResourceSlot(BattleFx_SummonHadesTwoColorRibbonSpawnTimeline);
                                    Battle_AllocateResourceSlot(BattleFx_SummonHadesTubeSpawnTimeline);
                                    Battle_AllocateResourceSlot(BattleFx_SummonHadesDelayedRingSpawnTask);
                                }
                            } else {
                                stage -= 30;
                                if (stage < 48) {
                                    if (stage == 41) {
                                        Battle_DispatchSfxOpcodeDirect(SOUND_SFX_PLAY_3, 0x40, 2);
                                        Sfx_ReleaseCachedBuffer(0x294, 0);
                                        Sfx_ReleaseCachedBuffer(0x295, 0);
                                        Sfx_ReleaseCachedBuffer(0x296, 0);
                                    }
                                } else {
                                    stage -= 48;
                                    if (stage < 62) { /* empty first arm: lib/codegen.h */
                                    } else {
                                        stage -= 62;
                                        if (stage < 30) {
                                            if (stage == 0) {
                                                Battle_AllocateResourceSlot(BattleFx_SummonHadesStretchingModelSpawnTimeline);
                                                Battle_AllocateResourceSlot(BattleFx_SummonHadesColorCyclingSpriteEmitterSpawnTimeline);
                                            }
                                            if (stage == 3) {
                                                Battle_DispatchSfxOpcodeDirect(SOUND_SFX_PLAY_3, 0x40, 3);
                                                Sfx_ReleaseCachedBuffer(0x297, 1);
                                                Sfx_ReleaseCachedBuffer(0x298, 1);
                                                Sfx_ReleaseCachedBuffer(0x299, 1);
                                            }
                                        } else {
                                            stage -= 30;
                                            if (stage < 999) {
                                                if (stage == 0) {
                                                    Battle_AllocateResourceSlot(BattleFx_SummonHadesSpriteParticlePoolSpawnTimeline);
                                                    Battle_AllocateResourceSlot(BattleFx_SummonHadesDelayedPerTargetSpawnTask);
                                                    Battle_AllocateResourceSlot(BattleFx_SummonHadesTargetRecordSpawnTimeline);
                                                }
                                                if (stage == 68) {
                                                    Battle_AllocateResourceSlot(BattleFx_SummonHadesSharedColorFadeOutTask);
                                                    task->ownerSlot = BATTLE_TASK_FREE;
                                                    Sfx_ReleaseCachedBuffer(0x29A, 2);
                                                    Sfx_ReleaseCachedBuffer(0x29B, 2);
                                                    Sfx_ReleaseCachedBuffer(0x29C, 2);
                                                    Sfx_ReleaseCachedBuffer(0x29D, 3);
                                                    Sfx_ReleaseCachedBuffer(0x29E, 3);
                                                    Sfx_ReleaseCachedBuffer(0x29F, 3);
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
    (task->frameCounter)++;
}

/*
 * When unpaused initializes g_BattleFxTimelineState from g_BattleSummonHadesFadeInColor at
 * counter zero, sets g_BattleFxTimelineState.startValue to counter times 0x180, retires the current
 * slot at counter seven or above, and advances its counter.
 */
// FUNCTION: FF7 0x004b7969
void __cdecl BattleFx_SummonHadesSharedColorFadeInTask(void)
{
    BattleTaskSlot *task;

    if (g_BattleIsPaused != 0) {
        return;
    }
    task = BATTLE_CURRENT_TASK_SLOT;
    if (task->frameCounter == 0) {
        *(int *)&g_BattleFxTimelineState.red = g_BattleSummonHadesFadeInColor;
    }
    g_BattleFxTimelineState.startValue = task->frameCounter * 384;
    if (task->frameCounter >= 7) {
        task->ownerSlot = BATTLE_TASK_FREE;
    }
    (task->frameCounter)++;
}

/*
 * Always composes the global and shared matrices into g_BattleSummonHadesWorldMatrix and
 * g_BattleSummonHadesCombinedMatrix before checking pause. When unpaused sets
 * g_BattleFxTimelineState.startValue to 0xC00 minus counter times 0x180; at counter seven or above
 * clears the three shared color bytes and retires, then increments the counter.
 */
// FUNCTION: FF7 0x004b79e1
void __cdecl BattleFx_SummonHadesSharedColorFadeOutTask(void)
{
    BattleTaskSlot *task;

    MultiplyMatrix((void *)g_BattleCameraTransform.matrix, &g_BattleSummonHadesFacingMatrix, &g_BattleSummonHadesWorldMatrix);
    MultiplyMatrix(&g_BattleSummonHadesWorldMatrix, &g_BattleSummonHadesModelMatrix.matrix, &g_BattleSummonHadesCombinedMatrix);
    if (g_BattleIsPaused != 0) {
        return;
    }
    task = BATTLE_CURRENT_TASK_SLOT;
    g_BattleFxTimelineState.startValue = 0xC00 - task->frameCounter * 384;
    if (task->frameCounter >= 7) {
        g_BattleFxTimelineState.channel2 = 0;
        g_BattleFxTimelineState.channel1 = g_BattleFxTimelineState.channel2;
        g_BattleFxTimelineState.red = g_BattleFxTimelineState.channel1;
        task->ownerSlot = BATTLE_TASK_FREE;
    }
    (task->frameCounter)++;
}

// Per-frame step for the current Hades emitter record, which does nothing while the battle is
// paused. For each i in 0 to 3 whose entry in the int table g_BattleSummonHadesFadingPairSpawnFrames equals
// stepIndex, it allocates a slot for BattleFx_SummonHadesFadingSpriteModelPairTask and seeds it:
// side = rand() % 2, oppositeSide = its inverse, variant = rand() % 8, angle = (rand() % 4) << 10
// and tableIndex = i. The record is retired (ownerSlot = BATTLE_TASK_FREE) once stepIndex reaches the int at
// g_BattleSummonHadesFadingPairEndFrame. Then stepIndex increments.
// FUNCTION: FF7 0x004b7a97
void __cdecl BattleFx_SummonHadesFadingSpriteModelPairEmitterTask(void)
{
    int entIdx;
    int a;
    int a7;
    BattleFxFadingPairEmitterSlot *pairPtr;
    BattleTaskSlot *emitter;

    if (g_BattleIsPaused != 0) {
        return;
    }
    emitter = BATTLE_CURRENT_TASK_SLOT;
    for (entIdx = 0; entIdx < 4; entIdx++) {
        if (emitter->frameCounter == g_BattleSummonHadesFadingPairSpawnFrames[entIdx]) {
            pairPtr = (BattleFxFadingPairEmitterSlot *)BATTLE_NEW_TASK_SLOT(BattleFx_SummonHadesFadingSpriteModelPairTask);
            pairPtr->side = rand() % 2;
            pairPtr->oppositeSide = pairPtr->side ^ 1;
            pairPtr->variant = rand() % 8;
            pairPtr->angle = (rand() % 4) << 10;
            pairPtr->tableIndex = entIdx;
        }
    }
    if (emitter->frameCounter >= g_BattleSummonHadesFadingPairEndFrame) {
        emitter->ownerSlot = BATTLE_TASK_FREE;
    }
    (emitter->frameCounter)++;
}

/*
 * Computes a table-oriented offset, composes shared transforms, then draws two scaled sprites with
 * texture phases four apart and a black sine-weighted model at an additional Y offset. Brightness
 * ramps in and fades relative to a table-selected lifetime. Shared completion retires before
 * pause; unpaused calls randomize orientations at selected texture phases and advance phase/age.
 * Packed vectors/matrices are explicit.
 */
// FUNCTION: FF7 0x004b7ba7
void __cdecl BattleFx_SummonHadesFadingSpriteModelPairTask(void)
{
#pragma pack(push, 1)
    /* Locals by stack slot: see FRAME UNION in lib/codegen.h. */
    union {
        unsigned char storage[140];
        int rotMatrix;
        struct { unsigned char pad_to_12[0x12]; GfxDirectionVec3 pointX; };
        struct { unsigned char pad_to_20[0x20]; BattleSummonHadesFadingSpriteRecord *fadeRecord; };
        struct { unsigned char pad_to_24[0x24]; SVECTOR localX; };
        struct { unsigned char pad_to_2C[0x2C]; VECTOR dirX; };
        struct { unsigned char pad_to_3C[0x3C]; int fadeComplement; };
        struct { unsigned char pad_to_40[0x40]; int offsetDistance; };
        struct { unsigned char pad_to_48[0x48]; SVECTOR angleX; };
        struct { unsigned char pad_to_50[0x50]; PsxMatrix combinedMatrix; };
        struct { unsigned char pad_to_70[0x70]; int tableIndex; };
        struct { unsigned char pad_to_74[0x74]; VECTOR scaleX; };
        struct { unsigned char pad_to_84[0x84]; int brightness; };
        struct { unsigned char pad_to_88[0x88]; BattleFxModelDraw *modelDraw; };
    } frame;
#pragma pack(pop)

    frame.fadeRecord = (BattleSummonHadesFadingSpriteRecord *)BATTLE_CURRENT_TASK_SLOT;
    frame.tableIndex = frame.fadeRecord->tableIndex;
    frame.angleX.vx = 0;
    frame.angleX.vy = *(short *)((char *)&g_BattleSummonHadesSpriteReq2 + frame.tableIndex * 4);
    frame.angleX.vz = 0;
    RotMatrixXYZ(&frame.angleX, &frame.rotMatrix);
    frame.localX.vx = 0;
    frame.localX.vy = 0xFF38;
    frame.localX.vz = 0xF5D8;
    ApplyMatrixToSVectorInt32(&frame.rotMatrix, &frame.localX, &frame.pointX);
    MultiplyMatrix(&g_BattleSummonHadesWorldMatrix, &g_BattleSummonHadesRotationMatrix, &frame.combinedMatrix);
    MultiplyMatrix(&frame.combinedMatrix, &frame.rotMatrix, &frame.rotMatrix);
    g_BattleSummonHadesSpriteReq3.frameIndex = ((frame.fadeRecord->index + frame.fadeRecord->indexOffset) % 8);
    if (frame.fadeRecord->index < 8) {
        *(char *)&frame.brightness = frame.fadeRecord->index * 0xA;
    } else if (frame.fadeRecord->index >= g_BattleSummonHadesModelReq1[frame.tableIndex] - 8) {
        *(char *)&frame.brightness = 0x50 - (frame.fadeRecord->index - (g_BattleSummonHadesModelReq1[frame.tableIndex] - 8)) * 0xA;
    } else {
        *(char *)&frame.brightness = 0x50;
    }
    g_BattleSummonHadesSpriteReq3.colorB = *(char *)&frame.brightness;
    g_BattleSummonHadesSpriteReq3.colorG = g_BattleSummonHadesSpriteReq3.colorB;
    g_BattleSummonHadesSpriteReq3.colorR = g_BattleSummonHadesSpriteReq3.colorG;
    frame.offsetDistance = 0x1C20;
    frame.scaleX.vz = frame.offsetDistance;
    frame.scaleX.vy = frame.scaleX.vz;
    frame.scaleX.vx = frame.scaleX.vy;
    frame.angleX.vx = 0;
    frame.angleX.vy = frame.fadeRecord->randomFlagA << 11;
    frame.angleX.vz = 0;
    RotMatrix(&frame.angleX, &frame.rotMatrix);
    ScaleMatrix(&frame.rotMatrix, &frame.scaleX);
    SetRotMatrix(&frame.rotMatrix);
    NormalizeVectorFixed((VECTOR *)&frame.pointX, &frame.dirX);
    frame.offsetDistance = -(frame.offsetDistance >> 3);
    frame.combinedMatrix.t[0] = frame.pointX.x + (frame.offsetDistance * frame.dirX.vx >> 12);
    frame.combinedMatrix.t[1] = frame.pointX.y + (frame.offsetDistance * frame.dirX.vy >> 12);
    frame.combinedMatrix.t[2] = frame.pointX.z + (frame.offsetDistance * frame.dirX.vz >> 12);
    SetTransMatrix(&frame.combinedMatrix);
    g_BattleSummonHadesSpriteReq3.texture = Gfx_ModelTableGetLoadedRecord(4, g_pBattleSummonHadesTableCursor);
    g_BattleSummonHadesSpriteReq3.clut = Gfx_ModelTableGetSpriteObject(4, g_pBattleSummonHadesTableCursor);
    g_BattleOverlayDrawListHead = BattleFx_SubmitSpriteDraw(&g_BattleSummonHadesSpriteReq3.texture, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleOverlayDrawListHead);
    g_BattleSummonHadesSpriteReq3.frameIndex = ((g_BattleSummonHadesSpriteReq3.frameIndex + 4) % 8);
    frame.angleX.vy = frame.fadeRecord->randomFlagB << 11;
    RotMatrix(&frame.angleX, &frame.rotMatrix);
    ScaleMatrix(&frame.rotMatrix, &frame.scaleX);
    SetRotMatrix(&frame.rotMatrix);
    g_BattleOverlayDrawListHead = BattleFx_SubmitSpriteDraw(&g_BattleSummonHadesSpriteReq3.texture, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleOverlayDrawListHead);
    frame.modelDraw = (BattleFxModelDraw *)Gfx_GetPsxScratchpadPtr(0);
    frame.modelDraw->modelGroup = Gfx_ModelTableGetRenderObject(10, g_pBattleSummonHadesTableCursor);
    frame.modelDraw->flags = 0x88;
    frame.modelDraw->uvScroll = 0;
    frame.modelDraw->fadeLevel = 4096 - ((frame.brightness & 0xFF) << 5);
    frame.modelDraw->stateFlags = 0;
    frame.modelDraw->texturePageBits = 0;
    frame.offsetDistance = SinFixed(frame.fadeRecord->angle);
    if (frame.offsetDistance < 0) {
        frame.offsetDistance = -frame.offsetDistance;
    }
    frame.offsetDistance += 0x300;
    if (frame.offsetDistance > 0x1000) {
        frame.offsetDistance = 0x1000;
    }
    frame.fadeComplement = 4096 - frame.modelDraw->fadeLevel;
    frame.modelDraw->fadeLevel = 4096 - (frame.offsetDistance * frame.fadeComplement >> 12);
    if (frame.modelDraw->fadeLevel < 0) {
        frame.modelDraw->fadeLevel = 0;
    }
    if (frame.modelDraw->fadeLevel > 4096) {
        frame.modelDraw->fadeLevel = 4096;
    }
    frame.offsetDistance = 0x2000;
    g_BattleSummonHadesFadingPairScaleMatrixM22 = *(short *)&frame.offsetDistance;
    g_BattleSummonHadesFadingPairScaleMatrixM11 = g_BattleSummonHadesFadingPairScaleMatrixM22;
    g_BattleSummonHadesFadingPairScaleMatrix = g_BattleSummonHadesFadingPairScaleMatrixM11;
    SetRotMatrix(&g_BattleSummonHadesFadingPairScaleMatrix);
    frame.combinedMatrix.t[0] = frame.combinedMatrix.t[0];
    frame.combinedMatrix.t[1] -= 0x32;
    SetTransMatrix(&frame.combinedMatrix);
    SetDrawColorRGB(0, 0, 0);
    g_BattleOverlayDrawListHead = BattleFx_SubmitModelDraw(frame.modelDraw, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleOverlayDrawListHead);
    if ((g_BattleSummonHadesTimerState.timer) < 0) {
        frame.fadeRecord->ownerSlot = BATTLE_TASK_FREE;
    }
    if (g_BattleIsPaused != 0) {
        return;
    }
    if (g_BattleSummonHadesSpriteReq3.frameIndex == 0) {
        frame.fadeRecord->randomFlagB = ((rand()) % 2);
    }
    if (g_BattleSummonHadesSpriteReq3.frameIndex == 4) {
        frame.fadeRecord->randomFlagA = ((rand()) % 2);
    }
    frame.fadeRecord->angle += *(short *)((char *)&g_BattleSummonHadesSpriteReq1 + frame.tableIndex * 4);
    (frame.fadeRecord->index)++;
}

/*
 * Per-frame handler for the current battle-effect slot; returns at once when g_BattleIsPaused is
 * set. For each i in 0..1 whose trigger frame g_BattleSummonHadesRibbonSpawnFrames[i] equals the slot's
 * frame counter it allocates a child slot for BattleFx_SummonHadesRibbonTask with angle 0 and
 * ribbonIndex i, and resets position history i of g_BattleSummonHadesPositionHistory (timer, step
 * and headIndex zero, stepLimit 0x2C). Retires the slot once the counter reaches
 * g_BattleSummonHadesRibbonSpawnFrames.ribbonThreshold, then increments the counter.
 */
// FUNCTION: FF7 0x004b809d
void __cdecl BattleFx_SummonHadesRibbonSpawnerTask(void)
{
    int idx;
    int b;
    int c;
    BattleFxHadesRibbonTask *ribbonTask;
    BattleTaskSlot *spawner;

    if (g_BattleIsPaused != 0) {
        return;
    }
    spawner = BATTLE_CURRENT_TASK_SLOT;
    for (idx = 0; idx < 2; idx++) {
        if (spawner->frameCounter == ((int *)&g_BattleSummonHadesRibbonSpawnFrames)[idx]) {
            ribbonTask = (BattleFxHadesRibbonTask *)BATTLE_NEW_TASK_SLOT(BattleFx_SummonHadesRibbonTask);
            ribbonTask->angle = 0;
            ribbonTask->ribbonIndex = idx;
            g_BattleSummonHadesPositionHistory[idx].timer = 0;
            g_BattleSummonHadesPositionHistory[idx].step = 0;
            g_BattleSummonHadesPositionHistory[idx].headIndex = 0;
            g_BattleSummonHadesPositionHistory[idx].stepLimit = 44;
        }
    }
    if (spawner->frameCounter >= g_BattleSummonHadesRibbonSpawnFrames.ribbonThreshold) {
        spawner->ownerSlot = BATTLE_TASK_FREE;
    }
    (spawner->frameCounter)++;
}

/*
 * Adds a rotated offset to the task-indexed circular history only when unpaused, but age zero
 * advances even while paused. Later draws vertical ribbon sections between consecutive history
 * entries using paired colors and blend factors, retiring from age sixty before pause. Unpaused
 * ages from forty drop up to two old entries after drawing and retire when only two remain, then
 * advance angle and age.
 */
// FUNCTION: FF7 0x004b81a2
void __cdecl BattleFx_SummonHadesRibbonTask(void)
{
    BattleFxHadesRibbon *pScratch;
    int cursor;
    int ribbonNum;
    int v;
    int calcSegmentIndex;
    int pointStore;
    int nextCursor;
    int w;
    BattleFxHadesPositionHistory *pHistory;
    BattleFxHadesRibbonTask *selfPtr;
    int segCnt;

    selfPtr = (BattleFxHadesRibbonTask *)BATTLE_CURRENT_TASK_SLOT;
    ribbonNum = selfPtr->ribbonIndex;
    pScratch = (BattleFxHadesRibbon *)Gfx_GetPsxScratchpadPtr(0);
    pHistory = &g_BattleSummonHadesPositionHistory[ribbonNum];
    pointStore = (ribbonNum << 9) + (int)&g_BattleSummonHadesHistoryPoints;
    pScratch->angleX = 0;
    pScratch->angle = g_BattleSummonHadesRibbonBaseAngles[ribbonNum] + selfPtr->angle;
    pScratch->angleZ = 0;
    RotMatrixXYZ(&pScratch->angleX, pScratch->rotMatrix);
    if (g_BattleIsPaused == 0) {
        pScratch->offsetX = 0;
        pScratch->offsetY = 0;
        pScratch->offsetZ = 0xF448;
        TransformVectorToInt16((void *)pScratch->rotMatrix, &pScratch->offsetX, (void *)(pointStore + pHistory->headIndex * 8));
        BattleFx_SummonHadesPushPositionHistory(pHistory, pointStore + pHistory->headIndex * 8);
    }
    if (selfPtr->frameIndex == 0) {
        (selfPtr->frameIndex)++;
    } else {
        SetRotMatrix(&g_BattleSummonHadesWorldMatrix);
        SetTransMatrix(&g_BattleSummonHadesWorldMatrix);
        RefreshGlobalTransformState();
        pScratch->drawColor = g_BattleSummonHadesRibbonDrawColor[0];
        pScratch->colorOne = g_BattleSummonHadesRibbonColor;
        pScratch->colorTwo = g_BattleSummonHadesRibbonColor;
        pScratch->endDrawColor = g_BattleSummonHadesRibbonEndDrawColor;
        pScratch->endColor = g_BattleSummonHadesRibbonEndColor;
        pScratch->endColorTwo = g_BattleSummonHadesRibbonEndColor;
        cursor = pHistory->step;
        segCnt = pHistory->timer - 1;
        pScratch->vertexPair = *pHistory->positions[cursor];
        pScratch->sideX = pScratch->vertexX;
        pScratch->sideY = pScratch->vertexY - 1000;
        pScratch->sideZ = pScratch->vertexZ;
        BattleFx_SummonHadesProjectRibbonVertices(pScratch, &pScratch->vertexX, &pScratch->sideVec, &pScratch->vertexVec);
        for (calcSegmentIndex = 1; calcSegmentIndex <= segCnt; cursor++, calcSegmentIndex++) {
            if (cursor >= pHistory->stepLimit) {
                cursor = 0;
            }
            nextCursor = cursor + 1;
            if (nextCursor >= pHistory->stepLimit) {
                nextCursor = 0;
            }
            pScratch->vertex2 = pScratch->vertex0;
            pScratch->vertex3 = pScratch->vertex1;
            pScratch->blendAInit = pScratch->blendA;
            pScratch->blendA2Init = pScratch->blendA2;
            pScratch->blendBInit = pScratch->blendB;
            pScratch->blendB2Init = pScratch->blendB2;
            pScratch->depthB = pScratch->depthA;
            pScratch->colorRemaining = pScratch->colorOne;
            pScratch->endColorAlt = pScratch->endColor;
            pScratch->vertexPair = *pHistory->positions[nextCursor];
            pScratch->sideX = pScratch->vertexX;
            pScratch->sideY = pScratch->vertexY - 1000;
            pScratch->sideZ = pScratch->vertexZ;
            BattleFx_SummonHadesProjectRibbonVertices(pScratch, &pScratch->vertexX, &pScratch->sideVec, &pScratch->vertexVec);
            BattleFx_SummonHadesDrawRibbonSegmentFourColorQuad(pScratch, calcSegmentIndex, segCnt);
        }
        if (selfPtr->frameIndex >= 60) {
            selfPtr->ownerSlot = BATTLE_TASK_FREE;
        }
        if (g_BattleIsPaused != 0) {
            return;
        }
        if (selfPtr->frameIndex >= 40) {
            for (cursor = 0; cursor < 2; cursor++) {
                (pHistory->step)++;
                if (pHistory->step >= pHistory->stepLimit) {
                    pHistory->step = 0;
                }
                (pHistory->timer)--;
                if (pHistory->timer <= 2) {
                    selfPtr->ownerSlot = BATTLE_TASK_FREE;
                    break;
                }
            }
        }
        selfPtr->angle += 0x50;
        (selfPtr->frameIndex)++;
    }
}

/*
 * Interpolates two scratch color pairs with fixed-12 factor (4096/steps)*step, then acquires one
 * quad packet. Draws only for positive averaged depth, copying current/previous projected corners,
 * setting opcode 0x3A and blend factors; publishes the acquired packet even when no draw occurs.
 */
// FUNCTION: FF7 0x004b85e1
void __cdecl BattleFx_SummonHadesDrawRibbonSegmentFourColorQuad(BattleFxHadesRibbon *ribbon, int step, int steps)
{
    int endColor;
    int stepColorA;
    BattleFxPsxGouraudPrim *record;
    int colorRemaining;
    int endColorAlt;
    int w;
    int mixFactor;
    BattleFxRibbonColor *colorSrcPtr;
    int avgDepth;

    mixFactor = 0x1000 / steps * step;
    colorSrcPtr = (BattleFxRibbonColor *)&ribbon->drawColor;
    SetDrawColorRGB(colorSrcPtr->colorR, colorSrcPtr->colorG, colorSrcPtr->colorB);
    Gfx_ShadePsxVertexColor(&ribbon->colorTwoVec, mixFactor, &ribbon->colorOneVec);
    stepColorA = ribbon->colorOne;
    colorRemaining = ribbon->colorRemaining;
    colorSrcPtr = (BattleFxRibbonColor *)&ribbon->endDrawColor;
    SetDrawColorRGB(colorSrcPtr->colorR, colorSrcPtr->colorG, colorSrcPtr->colorB);
    Gfx_ShadePsxVertexColor(&ribbon->endColorTwoVec, mixFactor, &ribbon->endColorVec);
    endColor = ribbon->endColor;
    endColorAlt = ribbon->endColorAlt;
    record = (BattleFxPsxGouraudPrim *)Gfx_GetPsxPacketScratchPtr();
    avgDepth = ribbon->depthA + ribbon->depthB >> 1 >> 2;
    if (avgDepth > 0) {
        record->vertex0 = ribbon->vertex0;
        record->vertex1 = ribbon->vertex1;
        record->vertex2 = ribbon->vertex2;
        record->vertex3 = ribbon->vertex3;
        record->color0 = stepColorA;
        record->color1 = endColor;
        record->color2 = colorRemaining;
        record->color3 = endColorAlt;
        record->tag = record->tag & 0xFFFFFF | 0x8000000;
        record->code = 0x3A;
        Gfx_SetBlendFactorQuad(*(float *)&ribbon->blendA, *(float *)&ribbon->blendB, *(float *)&ribbon->blendA2, *(float *)&ribbon->blendB2, *(float *)&ribbon->blendAInit, *(float *)&ribbon->blendBInit, *(float *)&ribbon->blendA2Init, *(float *)&ribbon->blendB2Init);
        Gfx_DrawPsxPrimitive(record);
    }
    g_BattleOverlayDrawListHead = (int)record;
}

// Projects the ribbon's triangle to the screen with Gfx_ProjectTriangleToScreenAlt, writing the
// ribbon's vertex0, vertex1 and vertexThird words, and stores the result as depthA. It then
// copies the two blend factors of each of the three Gfx_GetProjectedVertexRecord results (indices
// 0, 1 and 2) into the ribbon's blend fields.
// FUNCTION: FF7 0x004b87cd
void __cdecl BattleFx_SummonHadesProjectRibbonVertices(BattleFxHadesRibbon *ribbon, void *matrix, SVECTOR *points, SVECTOR *index)
{
    GfxProjectedVertexRecord *record;
    int depthOut;
    int flagsOut;

    ribbon->depthA = Gfx_ProjectTriangleToScreenAlt(matrix, points, index, &ribbon->vertex0, &ribbon->vertex1, &ribbon->vertexThird, &flagsOut, &depthOut);
    record = (GfxProjectedVertexRecord *)Gfx_GetProjectedVertexRecord(0);
    ribbon->blendA = record->blendFactorA;
    ribbon->blendB = record->blendFactorB;
    record = (GfxProjectedVertexRecord *)Gfx_GetProjectedVertexRecord(1);
    ribbon->blendA2 = record->blendFactorA;
    ribbon->blendB2 = record->blendFactorB;
    record = (GfxProjectedVertexRecord *)Gfx_GetProjectedVertexRecord(2);
    ribbon->blendFactorA = record->blendFactorA;
    ribbon->blendFactorB = record->blendFactorB;
}

// Pushes a position onto a ring buffer history. The header holds the write index (headIndex), the
// read index (step), the count (timer), the capacity (stepLimit) and the write index as it was
// before this push (prevHeadIndex). The positions array follows the header. The
// position is stored at the write index, which then advances, wrapping to 0 at capacity; the count
// is clamped to capacity. If the write index has caught up with the read index, the oldest entry is
// dropped by advancing the read index (wrapping to 0) and decrementing the count. The header words
// are written back at the end.
// FUNCTION: FF7 0x004b888f
void __cdecl BattleFx_SummonHadesPushPositionHistory(BattleFxHadesPositionHistory *history, int position)
{
    int headIndex;
    int readIndex;
    int capacity;
    int bytes;

    history->prevHeadIndex = history->headIndex;
    headIndex = history->prevHeadIndex;
    readIndex = history->step;
    bytes = history->timer;
    capacity = history->stepLimit;
    history->positions[headIndex] = (struct Int64Pair *)position;
    headIndex++;
    bytes++;
    if (headIndex >= capacity) {
        headIndex = 0;
    }
    if (bytes >= capacity) {
        bytes = capacity;
    }
    if (headIndex == readIndex) {
        readIndex++;
        bytes--;
        if (readIndex >= capacity) {
            readIndex = 0;
        }
    }
    history->headIndex = headIndex;
    history->step = readIndex;
    history->timer = bytes;
    history->stepLimit = capacity;
}

/*
 * When unpaused at age six, creates one phase-driven mesh task and one radial sprite task with
 * fixed parameters, clears the 300-entry particle pool and retires the current task. Every
 * unpaused call advances age.
 */
// FUNCTION: FF7 0x004b8950
void __cdecl BattleFx_SummonHadesRadiusClampedMeshSpawnTimeline(void)
{
    int idx;
    int q;
    int r;
    BattleSummonHadesMeshSpawnSlot *pChild;
    BattleTaskSlot *timeline;

    if (g_BattleIsPaused != 0) {
        return;
    }
    timeline = BATTLE_CURRENT_TASK_SLOT;
    if (timeline->frameCounter == 6) {
        pChild = (BattleSummonHadesMeshSpawnSlot *)BATTLE_NEW_TASK_SLOT(BattleFx_SummonHadesRadiusClampedMeshTask);
        pChild->radius = 0;
        pChild->radiusStep = 250;
        pChild->yawOrEmitSpeed = 0;
        pChild->yawSpeed = 0x4C;
        pChild->scaleYOrEmitCount = 0;
        pChild->meshRadius = 0;
        pChild->meshRadiusStep = 120;
        pChild->scaleYStep = 157;
        pChild = (BattleSummonHadesMeshSpawnSlot *)BATTLE_NEW_TASK_SLOT(BattleFx_SummonHadesGrowingRadialSpriteEmitterTask);
        pChild->centerZ = 0;
        pChild->centerX = 0;
        pChild->centerY = 0xFF92;
        pChild->yawOrEmitSpeed = 190;
        pChild->radiusStep = 0xFFF8;
        pChild->scaleYOrEmitCount = 4;
        pChild->stateIndex = 0;
        for (idx = 0; idx < 300; idx++) {
            g_BattleSummonHadesParticleBuffer[idx].age = 0;
        }
        timeline->ownerSlot = BATTLE_TASK_FREE;
    }
    (timeline->frameCounter)++;
}

/*
 * Draws active records in the selected 300-entry sprite pool using resource six and camera-composed
 * scale/position. Unpaused calls move/damp X/Z, grow scale and expire particles at fifteen; before
 * task age 54 emits radial records with a count capped before increment, so it can reach 25, and
 * decreases emission speed to zero. Retires the task at 72 and advances age. Matrix output starts
 * at separate scalar z.
 */
// FUNCTION: FF7 0x004b8a95
void __cdecl BattleFx_SummonHadesGrowingRadialSpriteEmitterTask(void)
{
    int idx;
    int q;
    int theta;
    BattleFxHadesGrowingEmitterRecord *taskSlot;
    PsxMatrix matrixOut;
    BattleFxHadesGrowParticle *particlePoolPtr;
    int sizeBase;
    int freeSlot;
    int spawnDist;

    taskSlot = (BattleFxHadesGrowingEmitterRecord *)BATTLE_CURRENT_TASK_SLOT;
    particlePoolPtr = (BattleFxHadesGrowParticle *)(((unsigned char *)((unsigned char *)g_BattleSummonHadesParticleBuffer)) + taskSlot->stateIndex * 0x1C20);
    (g_BattleSummonHadesRadialData.growRadialDraw) = Gfx_ModelTableGetLoadedRecord(6, g_pBattleSummonHadesTableCursor);
    g_BattleSummonHadesRadialData.growRadialLookup4 = Gfx_ModelTableGetSpriteObject(6, g_pBattleSummonHadesTableCursor);
    for (idx = 0; idx < 300; idx++) {
        if (particlePoolPtr[idx].active != 0) {
            g_BattleSummonHadesRadialData.growRadialFlags = particlePoolPtr[idx].frame | 0x8000;
            g_BattleSummonHadesRadialData.growRadialSize = 64;
            (g_BattleSummonHadesGrowState.radius) = particlePoolPtr[idx].radius;
            g_BattleSummonHadesGrowScaleMatrixM11 = (g_BattleSummonHadesGrowState.radius);
            g_BattleSummonHadesGrowScaleMatrix = g_BattleSummonHadesGrowScaleMatrixM11;
            g_BattleSummonHadesGrowState.growStateWord2 = particlePoolPtr[idx].posX;
            g_BattleSummonHadesGrowState.growStateWord6 = particlePoolPtr[idx].posY;
            g_BattleSummonHadesGrowState.growStateWord10 = particlePoolPtr[idx].posZ;
            MultiplyMatrix(&g_BattleSummonHadesWorldMatrix, &g_BattleSummonHadesGrowScaleMatrix, &matrixOut);
            SetRotMatrix(&g_BattleSummonHadesGrowScaleMatrix);
            SetTransMatrix(&matrixOut);
            g_BattleOverlayDrawListHead = BattleFx_SubmitSpriteDraw(&g_BattleSummonHadesRadialData, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleOverlayDrawListHead);
            if (g_BattleIsPaused == 0) {
                particlePoolPtr[idx].posX += particlePoolPtr[idx].velocityX;
                particlePoolPtr[idx].posZ += particlePoolPtr[idx].velocityZ;
                particlePoolPtr[idx].velocityX -= (short)(particlePoolPtr[idx].velocityX >> 3);
                particlePoolPtr[idx].velocityZ -= (short)(particlePoolPtr[idx].velocityZ >> 3);
                particlePoolPtr[idx].radius += 16;
                if (particlePoolPtr[idx].frame >= 15) {
                    particlePoolPtr[idx].active = 0;
                }
                (particlePoolPtr[idx].frame)++;
            }
        }
    }
    if (g_BattleIsPaused != 0) {
        return;
    }
    if (taskSlot->timer >= 72) {
        taskSlot->ownerSlot = BATTLE_TASK_FREE;
    }
    if (taskSlot->timer < 54) {
        sizeBase = 0x1900;
        if (taskSlot->emitCount > 24) {
            taskSlot->emitCount = 24;
        }
        (taskSlot->emitCount)++;
        for (idx = 0; idx < taskSlot->emitCount; idx++) {
            for (freeSlot = 0; freeSlot < 300 && particlePoolPtr[freeSlot].active != 0; freeSlot++) {
            }
            if (freeSlot >= 300) {
                break;
            }
            particlePoolPtr[freeSlot].active = 1;
            particlePoolPtr[freeSlot].frame = 0;
            theta = ((rand()) % 4096);
            spawnDist = g_BattleSummonHadesSpawnRadius + rand() % 240;
            particlePoolPtr[freeSlot].posX = taskSlot->centerX + (CosFixed(theta) * spawnDist >> 12);
            particlePoolPtr[freeSlot].posY = taskSlot->centerY - rand() % 40;
            particlePoolPtr[freeSlot].posZ = taskSlot->centerZ - (SinFixed(theta) * spawnDist >> 12);
            spawnDist = taskSlot->radius + rand() % 95 + 190;
            particlePoolPtr[freeSlot].velocityX = CosFixed(theta) * spawnDist >> 12;
            particlePoolPtr[freeSlot].velocityZ = -(SinFixed(theta) * spawnDist >> 12);
            theta = rand() % 0xD00 + 0x600;
            particlePoolPtr[freeSlot].radius = sizeBase * theta >> 12;
        }
        taskSlot->radius += taskSlot->radiusStep;
        if (taskSlot->radius < 0) {
            taskSlot->radius = 0;
        }
    }
    (taskSlot->timer)++;
}

/*
 * Builds and publishes the task Y rotation and a separately scaled camera transform, then submits
 * the mesh with two resource states through BattleFx_SummonHadesDrawPsxMeshRadiusClamped. Unpaused
 * calls progress through growth, hold, damping/vertical stretch, alternating flash and final wait
 * phases; only the final phase retires when the shared completion flag is negative. Drawing
 * continues while paused. Packed matrix storage is explicit.
 */
// FUNCTION: FF7 0x004b8f89
void __cdecl BattleFx_SummonHadesRadiusClampedMeshTask(void)
{
#pragma pack(push, 1)
    /* Locals by stack slot: see FRAME UNION in lib/codegen.h. */
    union {
        unsigned char storage[68];
        PsxMatrix taskMatrix;
        struct { unsigned char pad_to_20[0x20]; BattleFxHadesRadiusRecord *radiusRecord; };
        struct { unsigned char pad_to_24[0x24]; BattleFxHadesRingState *radiusMesh; };
        struct { unsigned char pad_to_28[0x28]; SVECTOR angleX; };
        struct { unsigned char pad_to_30[0x30]; int phaseLeft; };
        struct { unsigned char pad_to_34[0x34]; VECTOR scaleX; };
    } frame;
#pragma pack(pop)

    frame.radiusRecord = (BattleFxHadesRadiusRecord *)BATTLE_CURRENT_TASK_SLOT;
    frame.angleX.vx = 0;
    frame.angleX.vy = frame.radiusRecord->yaw + 0x64;
    frame.angleX.vz = 0;
    RotMatrixXYZ(&frame.angleX, &g_BattleSummonHadesRotationMatrix);
    *(PsxMatrix *)(&frame.taskMatrix) = g_BattleSummonHadesRotationMatrix;
    frame.taskMatrix.t[2] = 0;
    frame.taskMatrix.t[1] = frame.taskMatrix.t[2];
    frame.taskMatrix.t[0] = frame.taskMatrix.t[1];
    frame.scaleX.vz = 0x2000 /* 2.0 */;
    frame.scaleX.vx = frame.scaleX.vz;
    frame.scaleX.vy = frame.radiusRecord->scaleY;
    ScaleMatrix(&frame.taskMatrix, &frame.scaleX);
    MultiplyMatrix(&g_BattleSummonHadesWorldMatrix, &g_BattleSummonHadesRotationMatrix, &g_BattleSummonHadesTargetState.transMatrix);
    MultiplyMatrix(&g_BattleSummonHadesWorldMatrix, &frame.taskMatrix, &frame.taskMatrix);
    SetRotMatrix(&frame.taskMatrix);
    SetTransMatrix(&frame.taskMatrix);
    RefreshGlobalTransformState();
    frame.radiusMesh = (BattleFxHadesRingState *)Gfx_GetPsxScratchpadPtr(0);
    frame.radiusMesh->meshData = (int)&g_BattleSummonHadesVertexIndices;
    frame.radiusMesh->drawList = g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED;
    frame.radiusMesh->shift = 0xC;
    frame.radiusMesh->primPtr = Gfx_GetPsxPacketScratchPtr();
    Gfx_SetPsxPrimQuadState(9, 4, (GfxPsxSpriteQuadState *)(Gfx_ModelTableGetSpriteObject(0, g_pBattleSummonHadesTableCursor)));
    Gfx_SetPsxPrimQuadState(0xB, 4, (GfxPsxSpriteQuadState *)(Gfx_ModelTableGetSpriteObject(1, g_pBattleSummonHadesTableCursor)));
    g_BattleOverlayDrawListHead = BattleFx_SummonHadesDrawPsxMeshRadiusClamped(frame.radiusMesh, frame.radiusRecord->meshRadius);
    if (g_BattleIsPaused != 0) {
        return;
    }
    frame.phaseLeft = frame.radiusRecord->frameCount;
    if (frame.phaseLeft < 2) {
        frame.radiusRecord->radius += frame.radiusRecord->radiusStep;
        g_BattleSummonHadesSpawnRadius = 2 * (frame.radiusRecord->radius / 3) - 100;
    } else {
        frame.phaseLeft -= 2;
        if (frame.phaseLeft < 12) {
            frame.radiusRecord->meshRadius += frame.radiusRecord->meshRadiusStep;
            frame.radiusRecord->radius += frame.radiusRecord->radiusStep;
            g_BattleSummonHadesSpawnRadius = 2 * (frame.radiusRecord->radius / 3) - 100;
        } else {
            frame.phaseLeft -= 12;
            if (frame.phaseLeft < 8) {
                frame.radiusRecord->meshRadius = 1550;
                g_BattleCameraTransform.posY = (frame.radiusRecord->frameCount & 1) * 35;
                g_BattleSummonHadesSpawnRadius = 2 * (frame.radiusRecord->radius / 3) - 100;
            } else {
                frame.phaseLeft -= 8;
                if (frame.phaseLeft < 32) {
                    frame.radiusRecord->yaw += frame.radiusRecord->yawSpeed;
                    frame.radiusRecord->yawSpeed -= (short)(frame.radiusRecord->yawSpeed >> 3);
                    g_BattleSummonHadesRotationMatrix.t[1] = -(frame.phaseLeft * 0xC);
                    frame.radiusRecord->scaleY += frame.radiusRecord->scaleYStep;
                    g_BattleCameraTransform.posY = (frame.radiusRecord->frameCount & 1) * 70;
                } else {
                    frame.phaseLeft -= 32;
                    if (frame.phaseLeft < 34) {
                        g_BattleCameraTransform.posY = (frame.radiusRecord->frameCount & 1) * 70;
                    } else {
                        frame.phaseLeft -= 34;
                        if (frame.phaseLeft < 99) {
                            g_BattleCameraTransform.posY = 0;
                        } else if ((g_BattleSummonHadesTimerState.timer) < 0) {
                            frame.radiusRecord->ownerSlot = BATTLE_TASK_FREE;
                        }
                    }
                }
            }
        }
    }
    (frame.radiusRecord->frameCount)++;
}

/*
 * Locates a header relative to the object data pointer, stores its shifted high word in highWord,
 * passes the stream through BattleFx_SummonHadesDrawPsxTexturedTrianglesRadiusClamped then BattleFx_SummonHadesDrawPsxTexturedQuads, and returns the packet cursor primPtr.
 */
// FUNCTION: FF7 0x004b92c4
int __cdecl BattleFx_SummonHadesDrawPsxMeshRadiusClamped(BattleFxHadesRingState *object, int radius)
{
    int streamBase;
    int cursor;

    streamBase = object->meshData + 4;
    cursor = streamBase + **(int **)object;
    object->highWord = (*(int *)cursor & 0xFFFF0000) >> 16;
    cursor = BattleFx_SummonHadesDrawPsxTexturedTrianglesRadiusClamped(object, (char *)streamBase, cursor, radius);
    cursor = BattleFx_SummonHadesDrawPsxTexturedQuads(object, (char *)streamBase, cursor, radius);
    return object->primPtr;
}

/*
 * Visits the low-word count of sixteen-byte triangle records, normalizes two X/Z edges from their
 * third vertex and computes lengths. If the first length exceeds radius, moves both endpoints to
 * that radius and interpolates texture bytes using their individual lengths, without separately
 * testing the second length. Projects and draws opcode-0x24 triangles only when flags exclude
 * 0x60000 and orientation is positive; saves the reused packet and returns the next descriptor.
 */
// FUNCTION: FF7 0x004b9335
int __cdecl BattleFx_SummonHadesDrawPsxTexturedTrianglesRadiusClamped(BattleFxHadesRingState *scratch, char *vertexBase, int stream, int radius)
{
    int level;
    int val;
    BattleFxHadesTriangleRecord *cursor;
    BattleFxHadesTexTriPrim *prim;
    int triIdx;
    int edgeLengthB;
    int length;
    int w;
    int triCnt;

    triCnt = *(int *)stream & 0xFFFF;
    level = 0xE - scratch->shift;
    cursor = (BattleFxHadesTriangleRecord *)(stream + 4);
    prim = (BattleFxHadesTexTriPrim *)scratch->primPtr;
    for (triIdx = 0; triIdx < triCnt; triIdx++, cursor++) {
        *(Int64Pair *)&scratch->rimAX = *(Int64Pair *)(vertexBase + cursor->vertex0Offset);
        *(Int64Pair *)&scratch->rimBX = *(Int64Pair *)(vertexBase + cursor->vertex1Offset);
        *(Int64Pair *)&scratch->centerX = *(Int64Pair *)(vertexBase + cursor->vertex2Offset);
        scratch->attrA = cursor->attrA;
        scratch->attrB = cursor->attrB;
        scratch->centerValue = cursor->centerValue;
        scratch->rimAOffX = scratch->rimAX - scratch->centerX;
        scratch->rimAOffY = 0;
        scratch->rimAOffZ = scratch->rimAZ - scratch->centerZ;
        length = SqrtToInt(NormalizeVectorFixed(&scratch->rimAOffX, &scratch->rimAOffX));
        scratch->rimBOffX = scratch->rimBX - scratch->centerX;
        scratch->rimBOffY = 0;
        scratch->rimBOffZ = scratch->rimBZ - scratch->centerZ;
        edgeLengthB = SqrtToInt(NormalizeVectorFixed(&scratch->rimBOffX, &scratch->rimBOffX));
        if (length > radius) {
            scratch->rimAX = scratch->centerX + (radius * scratch->rimAOffX >> 12);
            scratch->rimAZ = scratch->centerZ + (radius * scratch->rimAOffZ >> 12);
            scratch->rimBX = scratch->centerX + (radius * scratch->rimBOffX >> 12);
            scratch->rimBZ = scratch->centerZ + (radius * scratch->rimBOffZ >> 12);
            val = radius * (scratch->texU0 - scratch->texU2) / length;
            scratch->texU0 = scratch->texU2 + val;
            val = radius * (scratch->texV0 - scratch->texV2) / length;
            scratch->texV0 = scratch->texV2 + val;
            val = radius * (scratch->texU1 - scratch->texU2) / edgeLengthB;
            scratch->texU1 = scratch->texU2 + val;
            val = radius * (scratch->texV1 - scratch->texV2) / edgeLengthB;
            scratch->texV1 = scratch->texV2 + val;
        }
        StoreDeferredDrawArgs(&scratch->rimAX, &scratch->rimBX, &scratch->centerX);
        ApplyDeferredDrawArgs();
        val = cursor->grayShade & 0xFF;
        prim->shade = val << 0x10 | val << 8 | val;
        prim->texturePage = scratch->texturePage;
        prim->clut = cursor->clut;
        prim->attrA = scratch->attrA;
        prim->attrB = scratch->attrB;
        prim->centerValue = scratch->centerValue;
        prim->tag = prim->tag & 0xFFFFFF | 0x7000000;
        prim->code = 0x24;
        Gfx_PsxStoreClearFlag(&scratch->flags);
        if ((scratch->flags & 0x60000) != 0) {
            continue;
        }
        Gfx_PsxStoreFrontFacing(&scratch->facing);
        if (scratch->facing > 0) {
            Gfx_ReadTransformOrderingDepth2(&scratch->orderingDepth);
            Gfx_DrawPsxPrimitive(prim);
        }
    }
    scratch->primPtr = (int)prim;
    return (int)cursor;
}

/*
 * Visits the full count of twenty-byte quad records, copies four indexed vertices and textured
 * gray packet fields, then projects the first three. Rejects flags containing 0x60000 and requires
 * positive orientation before projecting the fourth and drawing opcode 0x2C. Saves the reused
 * packet and returns the next descriptor.
 */
// FUNCTION: FF7 0x004b9780
int __cdecl BattleFx_SummonHadesDrawPsxTexturedQuads(BattleFxHadesRingState *state, char *vertexBase, int stream, int radius)
{
    int level;
    int val;
    int position;
    BattleFxHadesTexturedQuad *pPacket;
    BattleFxHadesQuadDesc *cursor;
    int u;
    int v;
    int numQuads;

    numQuads = *(int *)stream;
    level = 0xE - state->shift;
    cursor = (BattleFxHadesQuadDesc *)(stream + 4);
    pPacket = (BattleFxHadesTexturedQuad *)state->primPtr;
    for (position = 0; position < numQuads; position++, cursor++) {
        state->rimAPair = *(Int64Pair *)(vertexBase + cursor->vertex0Offset);
        state->rimBPair = *(Int64Pair *)(vertexBase + cursor->vertex1Offset);
        state->centerPair = *(Int64Pair *)(vertexBase + cursor->vertex2Offset);
        state->vertex3Pair = *(Int64Pair *)(vertexBase + cursor->vertex3Offset);
        StoreDeferredDrawArgs(&state->rimAX, &state->rimBX, &state->centerX);
        ApplyDeferredDrawArgs();
        val = cursor->grayShade & 0xFF;
        pPacket->shade = val << 0x10 | val << 8 | val;
        pPacket->attr = state->texturePage;
        pPacket->clut = cursor->clut;
        pPacket->texCoord0 = cursor->texCoord0;
        pPacket->texCoord1 = cursor->texCoord1;
        pPacket->texCoord2 = cursor->texCoord2;
        pPacket->texCoord3 = cursor->texCoord3;
        pPacket->tag = pPacket->tag & 0xFFFFFF | 0x9000000;
        pPacket->code = 0x2C;
        Gfx_PsxStoreClearFlag(&state->flags);
        if ((state->flags & 0x60000) != 0) {
            continue;
        }
        Gfx_PsxStoreFrontFacing(&state->facing);
        if (state->facing > 0) {
            SetPendingResourceHandle(&state->vertex3Slot);
            ApplyPendingResourceHandle();
            Gfx_ReadTransformOrderingDepth2(&state->orderingDepth);
            Gfx_DrawPsxPrimitive(pPacket);
        }
    }
    state->primPtr = (int)pPacket;
    return (int)cursor;
}

/*
 * When unpaused, compares age against four schedule entries and creates a table-position mesh task
 * plus a radial sprite task for each match, initializing distinct pool selectors and clearing each
 * 300-record pool. Retires at the shared final schedule threshold and advances age.
 */
// FUNCTION: FF7 0x004b997f
void __cdecl BattleFx_SummonHadesHeightClippedMeshSpawnTimeline(void)
{
    int entIdx;
    int r;
    int localClearIndex;
    BattleTaskSlot *timelinePtr;
    BattleFxSummonHadesTimeline *mesh;
    BattleFxHadesHeightClipTimeline *emitter;

    if (g_BattleIsPaused != 0) {
        return;
    }
    timelinePtr = BATTLE_CURRENT_TASK_SLOT;
    for (entIdx = 0; entIdx < 4; entIdx++) {
        if (timelinePtr->frameCounter == g_BattleSummonHadesClipMeshSpawnFrames[entIdx]) {
            mesh = (BattleFxSummonHadesTimeline *)BATTLE_NEW_TASK_SLOT(BattleFx_SummonHadesHeightClippedMeshTask);
            mesh->posX = *(short *)((char *)&g_BattleSummonHadesClipMeshPosX + entIdx * 4);
            mesh->heightTarget = *(short *)((char *)&g_BattleSummonHadesClipMeshHeightTargets + entIdx * 4);
            mesh->posZ = *(short *)((char *)&g_BattleSummonHadesClipMeshPosZ + entIdx * 4);
            mesh->offsetStep = -(mesh->heightTarget / 7);
            mesh->height = 0xF50B;
            mesh->heightStep = -(mesh->height / 7);
            mesh->index = entIdx;
            mesh->duration = *(short *)((char *)&g_BattleSummonHadesClipMeshDurations + entIdx * 4);
            emitter = (BattleFxHadesHeightClipTimeline *)BATTLE_NEW_TASK_SLOT(BattleFx_SummonHadesShrinkingRadialSpriteEmitterTask);
            *(Int64Pair *)((char *)emitter + 4) = *(Int64Pair *)((char *)mesh + 4);
            emitter->centerY = 0xFFBA;
            emitter->radius = 110;
            emitter->radiusStep = 0xFFF8;
            emitter->emitCount = 2;
            emitter->poolSelector = entIdx + 1;
            for (localClearIndex = 0; localClearIndex < 300; localClearIndex++) {
                *(short *)(((unsigned char *)((unsigned char *)g_BattleSummonHadesParticleBuffer)) + (entIdx + 1) * 0x1C20 + localClearIndex * 0x18) = 0;
            }
        }
    }
    if (timelinePtr->frameCounter >= g_BattleSummonHadesClipMeshEndFrame) {
        timelinePtr->ownerSlot = BATTLE_TASK_FREE;
    }
    (timelinePtr->frameCounter)++;
}

/*
 * Draws active records in the selected 300-entry pool using resource six and camera-composed
 * scale/position. Unpaused calls move/damp X/Z, grow scale and expire particles at fifteen; before
 * task age twenty emits randomized radial records with a count capped before increment, so it can
 * reach six, and decreases emission speed to zero. Retires at 36 and advances age. Matrix output
 * begins at separate scalar z.
 */
// FUNCTION: FF7 0x004b9b4f
void __cdecl BattleFx_SummonHadesShrinkingRadialSpriteEmitterTask(void)
{
    int idx;
    int q;
    int theta;
    BattleFxHadesGrowingEmitterRecord *taskSlot;
    PsxMatrix matrixOut;
    BattleFxHadesShrinkParticle *particlePoolPtr;
    int sizeBase;
    int freeSlot;
    int spawnDist;

    taskSlot = (BattleFxHadesGrowingEmitterRecord *)BATTLE_CURRENT_TASK_SLOT;
    particlePoolPtr = (BattleFxHadesShrinkParticle *)(((unsigned char *)((unsigned char *)g_BattleSummonHadesParticleBuffer)) + taskSlot->stateIndex * 0x1C20);
    g_BattleSummonHadesRadialData.shrinkRadialDraw = Gfx_ModelTableGetLoadedRecord(6, g_pBattleSummonHadesTableCursor);
    g_BattleSummonHadesRadialData.shrinkRadialLookup = Gfx_ModelTableGetSpriteObject(6, g_pBattleSummonHadesTableCursor);
    for (idx = 0; idx < 300; idx++) {
        if (particlePoolPtr[idx].active != 0) {
            g_BattleSummonHadesShrinkSpriteParams.shrinkRadialFlags = particlePoolPtr[idx].frame | 0x8000;
            g_BattleSummonHadesShrinkSpriteParams.shrinkRadialSize = 64;
            (g_BattleSummonHadesShrinkState.shrinkSize) = particlePoolPtr[idx].size;
            g_BattleSummonHadesShrinkScaleMatrixM11 = (g_BattleSummonHadesShrinkState.shrinkSize);
            g_BattleSummonHadesShrinkScaleMatrix = g_BattleSummonHadesShrinkScaleMatrixM11;
            g_BattleSummonHadesShrinkState.shrinkStateWord2 = particlePoolPtr[idx].posX;
            g_BattleSummonHadesShrinkState.shrinkStateWord6 = particlePoolPtr[idx].posY;
            g_BattleSummonHadesShrinkState.shrinkStateWord10 = particlePoolPtr[idx].posZ;
            MultiplyMatrix(&g_BattleSummonHadesWorldMatrix, &g_BattleSummonHadesShrinkScaleMatrix, &matrixOut);
            SetRotMatrix(&g_BattleSummonHadesShrinkScaleMatrix);
            SetTransMatrix(&matrixOut);
            g_BattleOverlayDrawListHead = BattleFx_SubmitSpriteDraw(&g_BattleSummonHadesRadialData.shrinkRadialDraw, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleOverlayDrawListHead);
            if (g_BattleIsPaused == 0) {
                particlePoolPtr[idx].posX += particlePoolPtr[idx].velocityX;
                particlePoolPtr[idx].posZ += particlePoolPtr[idx].velocityZ;
                particlePoolPtr[idx].velocityX -= (short)(particlePoolPtr[idx].velocityX >> 3);
                particlePoolPtr[idx].velocityZ -= (short)(particlePoolPtr[idx].velocityZ >> 3);
                particlePoolPtr[idx].size -= 8;
                if (particlePoolPtr[idx].frame >= 15) {
                    particlePoolPtr[idx].active = 0;
                }
                (particlePoolPtr[idx].frame)++;
            }
        }
    }
    if (g_BattleIsPaused != 0) {
        return;
    }
    if (taskSlot->timer >= 36) {
        taskSlot->ownerSlot = BATTLE_TASK_FREE;
    }
    if (taskSlot->timer < 20) {
        sizeBase = 0x1900;
        if (taskSlot->emitCount > 5) {
            taskSlot->emitCount = 5;
        }
        (taskSlot->emitCount)++;
        for (idx = 0; idx < taskSlot->emitCount; idx++) {
            for (freeSlot = 0; freeSlot < 300 && particlePoolPtr[freeSlot].active != 0; freeSlot++) {
            }
            if (freeSlot >= 300) {
                break;
            }
            particlePoolPtr[freeSlot].active = 1;
            particlePoolPtr[freeSlot].frame = 0;
            theta = ((rand()) % 4096);
            spawnDist = rand() % 90 + 180;
            particlePoolPtr[freeSlot].posX = taskSlot->centerX + (CosFixed(theta) * spawnDist >> 12);
            particlePoolPtr[freeSlot].posY = taskSlot->centerY - rand() % 30;
            particlePoolPtr[freeSlot].posZ = taskSlot->centerZ - (SinFixed(theta) * spawnDist >> 12);
            spawnDist = taskSlot->radius + rand() % 55 + 110;
            particlePoolPtr[freeSlot].velocityX = CosFixed(theta) * spawnDist >> 12;
            particlePoolPtr[freeSlot].velocityZ = -(SinFixed(theta) * spawnDist >> 12);
            theta = rand() % 0xB80 + 0x580;
            particlePoolPtr[freeSlot].size = sizeBase * theta >> 12;
        }
        taskSlot->radius += taskSlot->radiusStep;
        if (taskSlot->radius < 0) {
            taskSlot->radius = 0;
        }
    }
    (taskSlot->timer)++;
}

/*
 * Builds a table-selected Y rotation, task-position translation and nonuniform table scale in an
 * explicit packed frame, composes the camera and submits a two-resource mesh. Shared completion
 * retires before checking pause. Unpaused calls below the task threshold update/damp Y
 * displacement and clipping height with respective lower/upper zero clamps, then advance age.
 */
// FUNCTION: FF7 0x004ba03f
void __cdecl BattleFx_SummonHadesHeightClippedMeshTask(void)
{
#pragma pack(push, 1)
    /* Locals by stack slot: see FRAME UNION in lib/codegen.h. */
    union {
        unsigned char storage[68];
        PsxMatrix taskMatrix;
        struct { unsigned char pad_to_20[0x20]; BattleFxHeightClippedMesh *clipRecord; };
        struct { unsigned char pad_to_24[0x24]; BattleFxHadesRingState *clipMesh; };
        struct { unsigned char pad_to_28[0x28]; SVECTOR angleX; };
        struct { unsigned char pad_to_30[0x30]; int tableIndex; };
        struct { unsigned char pad_to_34[0x34]; VECTOR scaleX; };
    } frame;
#pragma pack(pop)

    frame.clipRecord = (BattleFxHeightClippedMesh *)BATTLE_CURRENT_TASK_SLOT;
    frame.tableIndex = frame.clipRecord->tableIndex;
    frame.angleX.vx = 0;
    frame.angleX.vy = *(short *)((char *)&g_BattleSummonHadesClipMeshAngles + frame.tableIndex * 4);
    frame.angleX.vz = 0;
    RotMatrixXYZ(&frame.angleX, &frame.taskMatrix);
    frame.taskMatrix.t[0] = frame.clipRecord->posX;
    frame.taskMatrix.t[1] = frame.clipRecord->offset;
    frame.taskMatrix.t[2] = frame.clipRecord->posZ;
    frame.scaleX.vz = (g_BattleSummonHadesClipMeshWidths[frame.tableIndex] << 12) / 320;
    frame.scaleX.vx = frame.scaleX.vz;
    frame.scaleX.vy = (g_BattleSummonHadesClipMeshHeights[frame.tableIndex] << 12) / 2805;
    ScaleMatrix(&frame.taskMatrix, &frame.scaleX);
    MultiplyMatrix(&g_BattleSummonHadesWorldMatrix, &frame.taskMatrix, &frame.taskMatrix);
    SetRotMatrix(&frame.taskMatrix);
    SetTransMatrix(&frame.taskMatrix);
    RefreshGlobalTransformState();
    frame.clipMesh = (BattleFxHadesRingState *)Gfx_GetPsxScratchpadPtr(0);
    frame.clipMesh->meshData = (int)&g_BattleSummonHadesVertexCoords;
    frame.clipMesh->drawList = g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED;
    frame.clipMesh->shift = 0xC;
    frame.clipMesh->primPtr = Gfx_GetPsxPacketScratchPtr();
    Gfx_SetPsxPrimQuadState(9, 4, (GfxPsxSpriteQuadState *)(Gfx_ModelTableGetSpriteObject(2, g_pBattleSummonHadesTableCursor)));
    Gfx_SetPsxPrimQuadState(0xB, 4, (GfxPsxSpriteQuadState *)(Gfx_ModelTableGetSpriteObject(3, g_pBattleSummonHadesTableCursor)));
    g_BattleOverlayDrawListHead = BattleFx_SummonHadesDrawPsxMeshHeightClipped(frame.clipMesh, frame.clipRecord->height);
    if ((g_BattleSummonHadesTimerState.timer) < 0) {
        frame.clipRecord->ownerSlot = BATTLE_TASK_FREE;
    }
    if (g_BattleIsPaused != 0) {
        return;
    }
    if (frame.clipRecord->elapsed < frame.clipRecord->duration) {
        frame.clipRecord->offset += frame.clipRecord->offsetStep;
        frame.clipRecord->offsetStep -= (short)(frame.clipRecord->offsetStep >> 3);
        if (frame.clipRecord->offset < 0) {
            frame.clipRecord->offset = 0;
        }
        frame.clipRecord->height += frame.clipRecord->heightStep;
        frame.clipRecord->heightStep -= (short)(frame.clipRecord->heightStep >> 3);
        if (frame.clipRecord->height > 0) {
            frame.clipRecord->height = 0;
        }
    }
    (frame.clipRecord->elapsed)++;
}

/*
 * Locates a header relative to the object data pointer, stores its shifted high word in highWord,
 * passes the stream through BattleFx_SummonHadesDrawPsxTexturedTrianglesHeightClipped then BattleFx_SummonHadesDrawPsxTexturedQuadsHeightClipped, and returns the packet cursor primPtr.
 */
// FUNCTION: FF7 0x004ba285
int __cdecl BattleFx_SummonHadesDrawPsxMeshHeightClipped(BattleFxHadesRingState *mesh, int height)
{
    int streamBase;
    BattleFxHadesPsxDrawCursor *cursor;

    streamBase = mesh->meshData + 4;
    cursor = (BattleFxHadesPsxDrawCursor *)(streamBase + **(int **)mesh);
    mesh->highWord = (*(int *)cursor & 0xFFFF0000) >> 16;
    cursor = (BattleFxHadesPsxDrawCursor *)BattleFx_SummonHadesDrawPsxTexturedTrianglesHeightClipped(mesh, streamBase, cursor, height);
    cursor = (BattleFxHadesPsxDrawCursor *)BattleFx_SummonHadesDrawPsxTexturedQuadsHeightClipped(mesh, (char *)streamBase, cursor, height);
    return mesh->primPtr;
}

/*
 * Visits the low-word count of sixteen-byte triangle records and skips each whose first vertex Y is
 * at least clipHeight. Copies the other two vertices, fills textured gray opcode-0x24 packet fields
 * and draws only when projected flags exclude 0x60000 and orientation is positive. Saves the reused
 * packet and returns the next descriptor. Other vertices are not height-clipped.
 */
// FUNCTION: FF7 0x004ba2f6
int __cdecl BattleFx_SummonHadesDrawPsxTexturedTrianglesHeightClipped(BattleFxHadesRingState *mesh, int vertexBase, struct BattleFxHadesPsxDrawCursor *stream, int clipHeight)
{
    int level;
    int val;
    BattleFxHadesPsxDrawCursor *cursor;
    BattleFxHadesClippedTexTriPrim *prim;
    int u;
    int triIdx;
    int v;
    int triCnt;

    triCnt = *(int *)stream & 0xFFFF;
    level = 0xE - mesh->shift;
    cursor = (BattleFxHadesPsxDrawCursor *)((int)stream + 4);
    prim = (BattleFxHadesClippedTexTriPrim *)mesh->primPtr;
    for (triIdx = 0; triIdx < triCnt; triIdx++, cursor++) {
        *(Int64Pair *)&mesh->rimAX = *(Int64Pair *)((char *)vertexBase + cursor->vertex0Offset);
        if (mesh->rimAY >= clipHeight) {
            continue;
        }
        *(Int64Pair *)&mesh->rimBX = *(Int64Pair *)((char *)vertexBase + cursor->vertex1Offset);
        *(Int64Pair *)&mesh->centerX = *(Int64Pair *)((char *)vertexBase + cursor->vertex2Offset);
        StoreDeferredDrawArgs(&mesh->rimAX, &mesh->rimBX, &mesh->centerX);
        ApplyDeferredDrawArgs();
        val = cursor->grayShade & 0xFF;
        prim->shade = val << 0x10 | val << 8 | val;
        prim->texturePage = mesh->texturePage;
        prim->clut = cursor->clut;
        prim->texCoord0 = cursor->texCoord0;
        prim->texCoord1 = cursor->texCoord1;
        prim->texCoord2 = cursor->texCoord2;
        prim->tagWord = prim->tagWord & 0xFFFFFF | 0x7000000;
        prim->code = 0x24;
        Gfx_PsxStoreClearFlag(&mesh->flags);
        if ((mesh->flags & 0x60000) != 0) {
            continue;
        }
        Gfx_PsxStoreFrontFacing(&mesh->facing);
        if (mesh->facing > 0) {
            Gfx_ReadTransformOrderingDepth2(&mesh->orderingDepth);
            Gfx_DrawPsxPrimitive(prim);
        }
    }
    mesh->primPtr = (int)prim;
    return (int)cursor;
}

/*
 * Visits the full count of twenty-byte quad records and classifies the first and third vertex Y
 * against threshold. Skips pairs both at or above the threshold; for a single upper endpoint sets its
 * paired Ys to threshold+1 and interpolates the associated texture bytes against the opposite endpoint.
 * Projects and draws opcode-44 quads only for clear transform flags and positive orientation,
 * then returns the next descriptor.
 */
// FUNCTION: FF7 0x004ba4ca
int __cdecl BattleFx_SummonHadesDrawPsxTexturedQuadsHeightClipped(BattleFxHadesRingState *state, char *vertexBase, void *descriptors, int threshold)
{
    int value;
    int shift;
    BattleFxHadesQuadDesc *quadDesc;
    BattleFxSummonHadesQuadPacket *primitive;
    int i;
    int yFirst;
    int ySecond;
    int numQuads;
    int clipMask;

    numQuads = *(int *)descriptors;
    shift = 0xE - state->shift;
    quadDesc = (BattleFxHadesQuadDesc *)((char *)descriptors + 4);
    primitive = (BattleFxSummonHadesQuadPacket *)state->primPtr;
    for (i = 0; i < numQuads; i++, quadDesc++) {
        state->rimAPair = *(Int64Pair *)(vertexBase + quadDesc->vertex0Offset);
        state->rimBPair = *(Int64Pair *)(vertexBase + quadDesc->vertex1Offset);
        state->centerPair = *(Int64Pair *)(vertexBase + quadDesc->vertex2Offset);
        state->vertex3Pair = *(Int64Pair *)(vertexBase + quadDesc->vertex3Offset);
        clipMask = 0;
        yFirst = state->rimAY;
        ySecond = state->centerY;
        if (yFirst >= threshold) {
            clipMask |= 1;
        }
        if (ySecond >= threshold) {
            clipMask |= 2;
        }
        if (clipMask == 3) {
            continue;
        }
        state->texCoord0 = quadDesc->texCoord0;
        state->texCoord1 = quadDesc->texCoord1;
        state->texCoord2 = quadDesc->texCoord2;
        state->texCoord3 = quadDesc->texCoord3;
        if (clipMask == 1) {
            state->rimBY = threshold + 1;
            state->rimAY = state->rimBY;
            value = (threshold - ySecond) * (state->texV0 - state->texV2) / (yFirst - ySecond);
            state->texV0 = state->texV2 + value;
            value = (threshold - ySecond) * (state->texV1 - state->texV3) / (yFirst - ySecond);
            state->texV1 = state->texV3 + value;
        } else if (clipMask == 2) {
            state->vertex3Y = threshold + 1;
            state->centerY = state->vertex3Y;
            value = (threshold - yFirst) * (state->texV2 - state->texV0) / (ySecond - yFirst);
            state->texV2 = state->texV0 + value;
            value = (threshold - yFirst) * (state->texV3 - state->texV1) / (ySecond - yFirst);
            state->texV3 = state->texV1 + value;
        }
        StoreDeferredDrawArgs(&state->rimAX, &state->rimBX, &state->centerX);
        ApplyDeferredDrawArgs();
        value = quadDesc->grayShade & 0xFF;
        primitive->colorRgb = value << 0x10 | value << 8 | value;
        primitive->tpage = state->texturePage;
        primitive->clut = quadDesc->clut;
        primitive->texCoord0 = state->texCoord0;
        primitive->texCoord1 = state->texCoord1;
        primitive->texCoord2 = state->texCoord2;
        primitive->texCoord3 = state->texCoord3;
        primitive->packetTag = primitive->packetTag & 0xFFFFFF | 0x9000000;
        primitive->code = 0x2C;
        Gfx_PsxStoreClearFlag(&state->flags);
        if ((state->flags & 0x60000) != 0) {
            continue;
        }
        Gfx_PsxStoreFrontFacing(&state->facing);
        if (state->facing > 0) {
            SetPendingResourceHandle(&state->vertex3Slot);
            ApplyPendingResourceHandle();
            Gfx_ReadTransformOrderingDepth2(&state->orderingDepth);
            Gfx_DrawPsxPrimitive(primitive);
        }
    }
    state->primPtr = (int)primitive;
    return (int)quadDesc;
}

/*
 * When unpaused exactly at counter two allocates BattleFx_SummonHadesOscillatingModelsTask (200 and 64 in its record),
 * then four BattleFx_SummonHadesSpriteModelPairTask slots with random paired flags, random index zero through seven, quarter-
 * turn angle and ordinal zero through three; retires the parent and increments its counter
 * afterward.
 */
// FUNCTION: FF7 0x004ba8c1
void __cdecl BattleFx_SummonHadesSpriteModelPairSpawnTimeline(void)
{
    int q;
    int pairIdx;
    int r;
    BattleFxHadesSpritePairSlot *pChild;
    BattleTaskSlot *timeline;

    if (g_BattleIsPaused != 0) {
        return;
    }
    timeline = BATTLE_CURRENT_TASK_SLOT;
    if (timeline->frameCounter == 2) {
        pChild = (BattleFxHadesSpritePairSlot *)BATTLE_NEW_TASK_SLOT(BattleFx_SummonHadesOscillatingModelsTask);
        pChild->oscillation = 0xC8;
        pChild->phase = 0x40;
        for (pairIdx = 0; pairIdx < 4; pairIdx++) {
            pChild = (BattleFxHadesSpritePairSlot *)BATTLE_NEW_TASK_SLOT(BattleFx_SummonHadesSpriteModelPairTask);
            pChild->side = rand() % 2;
            pChild->otherSide = pChild->side ^ 1;
            pChild->phaseOffset = rand() % 8;
            pChild->baseAngle = rand() % 4 << 10;
            pChild->pairIndex = pairIdx;
        }
        timeline->ownerSlot = BATTLE_TASK_FREE;
    }
    (timeline->frameCounter)++;
}

/*
 * Transforms a table-selected point through the shared effect matrix, offsets it along its
 * normalized direction and draws two differently rotated sprites with texture phases four apart.
 * Then renders a black model with a sine-weighted fade and an additional negative Y offset, using
 * explicit packed translation storage. Shared completion retires before pause; unpaused calls
 * randomize orientation on selected texture phases, advance the sine phase and age.
 */
// FUNCTION: FF7 0x004ba9ea
void __cdecl BattleFx_SummonHadesSpriteModelPairTask(void)
{
#pragma pack(push, 1)
    /* Locals by stack slot: see FRAME UNION in lib/codegen.h. */
    union {
        unsigned char storage[140];
        PsxMatrix rotMatrix;
        struct { unsigned char pad_to_20[0x20]; BattleFxHadesSpritePairRecord *pairRecord; };
        struct { unsigned char pad_to_24[0x24]; SVECTOR localX; };
        struct { unsigned char pad_to_2C[0x2C]; VECTOR dirZ; };
        struct { unsigned char pad_to_3C[0x3C]; int fadeComplement; };
        struct { unsigned char pad_to_40[0x40]; int offsetDistance; };
        struct { unsigned char pad_to_48[0x48]; SVECTOR angleX; };
        struct { unsigned char pad_to_50[0x50]; PsxMatrix transMatrix; };
        struct { unsigned char pad_to_70[0x70]; int tableIndex; };
        struct { unsigned char pad_to_74[0x74]; VECTOR scaleX; };
        struct { unsigned char pad_to_84[0x84]; int brightness; };
        struct { unsigned char pad_to_88[0x88]; BattleFxModelDraw *modelDraw; };
    } frame;
#pragma pack(pop)

    frame.pairRecord = (BattleFxHadesSpritePairRecord *)BATTLE_CURRENT_TASK_SLOT;
    frame.tableIndex = frame.pairRecord->tableIndex;
    frame.localX.vx = *(short *)((char *)&g_BattleSummonHadesPairOffsetX + frame.tableIndex * 4);
    frame.localX.vy = 10;
    frame.localX.vz = *(short *)((char *)&g_BattleSummonHadesPairOffsetZ + frame.tableIndex * 4);
    ApplyMatrixToSVectorInt32(&g_BattleSummonHadesTimerState.rotMatrix, &frame.localX, &frame.rotMatrix.t[0]);
    frame.rotMatrix.t[0] += g_BattleSummonHadesTimerState.rotMatrix.t[0];
    frame.rotMatrix.t[1] += g_BattleSummonHadesTimerState.rotMatrix.t[1];
    frame.rotMatrix.t[2] += g_BattleSummonHadesTimerState.rotMatrix.t[2];
    g_BattleSummonHadesPairSprite.frameIndex = ((frame.pairRecord->phase + frame.pairRecord->phaseOffset) % 8);
    if (frame.pairRecord->phase < 8) {
        *(char *)&frame.brightness = frame.pairRecord->phase * 0xA;
    } else {
        *(char *)&frame.brightness = 0x50;
    }
    g_BattleSummonHadesPairSprite.colorB = *(char *)&frame.brightness;
    g_BattleSummonHadesPairSprite.colorG = g_BattleSummonHadesPairSprite.colorB;
    g_BattleSummonHadesPairSprite.colorR = g_BattleSummonHadesPairSprite.colorG;
    frame.offsetDistance = 0x1900;
    frame.scaleX.vz = frame.offsetDistance;
    frame.scaleX.vy = frame.scaleX.vz;
    frame.scaleX.vx = frame.scaleX.vy;
    frame.angleX.vx = 0;
    frame.angleX.vy = frame.pairRecord->flipA << 11;
    frame.angleX.vz = 0;
    RotMatrix(&frame.angleX, &frame.rotMatrix);
    ScaleMatrix(&frame.rotMatrix, &frame.scaleX);
    SetRotMatrix(&frame.rotMatrix);
    NormalizeVectorFixed(&frame.rotMatrix.t[0], &frame.dirZ);
    frame.offsetDistance = -(frame.offsetDistance >> 3);
    frame.transMatrix.t[0] = frame.rotMatrix.t[0] + (frame.offsetDistance * frame.dirZ.vx >> 12);
    frame.transMatrix.t[1] = frame.rotMatrix.t[1] + (frame.offsetDistance * frame.dirZ.vy >> 12);
    frame.transMatrix.t[2] = frame.rotMatrix.t[2] + (frame.offsetDistance * frame.dirZ.vz >> 12);
    SetTransMatrix(&frame.transMatrix);
    g_BattleSummonHadesPairSprite.texture = Gfx_ModelTableGetLoadedRecord(4, g_pBattleSummonHadesTableCursor);
    g_BattleSummonHadesPairSprite.clut = Gfx_ModelTableGetSpriteObject(4, g_pBattleSummonHadesTableCursor);
    g_BattleOverlayDrawListHead = BattleFx_SubmitSpriteDraw(&g_BattleSummonHadesPairSprite.texture, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleOverlayDrawListHead);
    g_BattleSummonHadesPairSprite.frameIndex = ((g_BattleSummonHadesPairSprite.frameIndex + 4) % 8);
    frame.angleX.vy = frame.pairRecord->flipB << 11;
    RotMatrix(&frame.angleX, &frame.rotMatrix);
    ScaleMatrix(&frame.rotMatrix, &frame.scaleX);
    SetRotMatrix(&frame.rotMatrix);
    g_BattleOverlayDrawListHead = BattleFx_SubmitSpriteDraw(&g_BattleSummonHadesPairSprite.texture, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleOverlayDrawListHead);
    frame.modelDraw = (BattleFxModelDraw *)Gfx_GetPsxScratchpadPtr(0);
    frame.modelDraw->modelGroup = Gfx_ModelTableGetRenderObject(10, g_pBattleSummonHadesTableCursor);
    frame.modelDraw->flags = 0x88;
    frame.modelDraw->uvScroll = 0;
    frame.modelDraw->fadeLevel = 4096 - ((frame.brightness & 0xFF) << 6);
    frame.modelDraw->stateFlags = 0;
    frame.modelDraw->texturePageBits = 0;
    if (frame.modelDraw->fadeLevel < 0) {
        frame.modelDraw->fadeLevel = 0;
    }
    frame.offsetDistance = SinFixed(frame.pairRecord->angle);
    if (frame.offsetDistance < 0) {
        frame.offsetDistance = -frame.offsetDistance;
    }
    frame.offsetDistance += 0x300;
    if (frame.offsetDistance > 0x1000) {
        frame.offsetDistance = 0x1000;
    }
    frame.fadeComplement = 4096 - frame.modelDraw->fadeLevel;
    frame.modelDraw->fadeLevel = 4096 - (frame.offsetDistance * frame.fadeComplement >> 12);
    if (frame.modelDraw->fadeLevel < 0) {
        frame.modelDraw->fadeLevel = 0;
    }
    frame.offsetDistance = 0x1CCC;
    g_BattleSummonHadesPairScaleMatrixM22 = *(short *)&frame.offsetDistance;
    g_BattleSummonHadesPairScaleMatrixM11 = g_BattleSummonHadesPairScaleMatrixM22;
    g_BattleSummonHadesPairScaleMatrix = g_BattleSummonHadesPairScaleMatrixM11;
    SetRotMatrix(&g_BattleSummonHadesPairScaleMatrix);
    frame.transMatrix.t[0] = frame.transMatrix.t[0];
    frame.transMatrix.t[1] -= 0x32;
    SetTransMatrix(&frame.transMatrix);
    SetDrawColorRGB(0, 0, 0);
    g_BattleOverlayDrawListHead = BattleFx_SubmitModelDraw(frame.modelDraw, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleOverlayDrawListHead);
    if ((g_BattleSummonHadesTimerState.timer) < 0) {
        frame.pairRecord->ownerSlot = BATTLE_TASK_FREE;
    }
    if (g_BattleIsPaused != 0) {
        return;
    }
    if (g_BattleSummonHadesPairSprite.frameIndex == 0) {
        frame.pairRecord->flipB = ((rand()) % 2);
    }
    if (g_BattleSummonHadesPairSprite.frameIndex == 4) {
        frame.pairRecord->flipA = ((rand()) % 2);
    }
    frame.pairRecord->angle += *(short *)((char *)&g_BattleSummonHadesPairAngleSteps + frame.tableIndex * 4);
    (frame.pairRecord->phase)++;
}

/*
 * Composes fixed and task X-angle rotations, transforms an offset, shifts Y downward, scales and
 * publishes the shared camera matrix. Draws a black resource-eight model, substituting fading
 * resource nine before age twelve, then resource eleven with a second descriptor. Shared
 * completion retires before pause; unpaused calls derive the next X angle from a cosine, advance
 * phase and age. Packed extents are explicit.
 */
// FUNCTION: FF7 0x004bae74
void __cdecl BattleFx_SummonHadesOscillatingModelsTask(void)
{
#pragma pack(push, 1)
    /* Locals by stack slot: see FRAME UNION in lib/codegen.h. */
    union {
        unsigned char storage[104];
        int taskMatrix;
        struct { unsigned char pad_to_12[0x12]; GfxDirectionVec3 pointX; };
        struct { unsigned char pad_to_20[0x20]; BattleFxHadesOscillatingModel *oscillatorRecord; };
        struct { unsigned char pad_to_24[0x24]; SVECTOR localX; };
        struct { unsigned char pad_to_2C[0x2C]; SVECTOR angleX; };
        struct { unsigned char pad_to_34[0x34]; PsxMatrix oscillationMatrix; };
        struct { unsigned char pad_to_54[0x54]; BattleFxModelDraw *modelDraw; };
        struct { unsigned char pad_to_58[0x58]; VECTOR scaleX; };
    } frame;
#pragma pack(pop)

    frame.oscillatorRecord = (BattleFxHadesOscillatingModel *)BATTLE_CURRENT_TASK_SLOT;
    frame.angleX.vx = 0;
    frame.angleX.vy = 0x264;
    frame.angleX.vz = 0;
    RotMatrixXYZ(&frame.angleX, &frame.taskMatrix);
    frame.localX.vx = 0;
    frame.localX.vy = 2100;
    frame.localX.vz = 0;
    frame.angleX.vx = frame.oscillatorRecord->oscillation;
    frame.angleX.vy = 0x12C;
    frame.angleX.vz = 0;
    RotMatrix(&frame.angleX, &frame.oscillationMatrix);
    ConcatMatrixInPlace(&frame.oscillationMatrix, &frame.taskMatrix);
    ApplyMatrixToSVectorInt32(&frame.oscillationMatrix, &frame.localX, &frame.pointX);
    frame.pointX.y -= 6600;
    frame.scaleX.vz = 0x1656;
    frame.scaleX.vy = frame.scaleX.vz;
    frame.scaleX.vx = frame.scaleX.vy;
    ScaleMatrix(&frame.taskMatrix, &frame.scaleX);
    MultiplyMatrix(&g_BattleSummonHadesWorldMatrix, &frame.taskMatrix, &g_BattleSummonHadesTimerState.rotMatrix);
    SetRotMatrix(&g_BattleSummonHadesTimerState.rotMatrix);
    SetTransMatrix(&g_BattleSummonHadesTimerState.rotMatrix);
    frame.modelDraw = (BattleFxModelDraw *)Gfx_GetPsxScratchpadPtr(0);
    frame.modelDraw->modelGroup = Gfx_ModelTableGetRenderObject(8, g_pBattleSummonHadesTableCursor);
    frame.modelDraw->flags = 0x80;
    frame.modelDraw->uvScroll = 0;
    frame.modelDraw->fadeLevel = 0;
    frame.modelDraw->stateFlags = 0x20;
    frame.modelDraw->texturePageBits = 0;
    if (frame.oscillatorRecord->frameCount < 12) {
        frame.modelDraw->flags |= 8;
        frame.modelDraw->fadeLevel = 4096 - frame.oscillatorRecord->frameCount * 341;
        frame.modelDraw->modelGroup = Gfx_ModelTableGetRenderObject(9, g_pBattleSummonHadesTableCursor);
    }
    SetDrawColorRGB(0, 0, 0);
    g_BattleOverlayDrawListHead = BattleFx_SubmitModelDraw(frame.modelDraw, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleOverlayDrawListHead);
    frame.modelDraw->modelGroup = Gfx_ModelTableGetRenderObject(11, g_pBattleSummonHadesTableCursor);
    frame.modelDraw->flags = 0xA0;
    g_BattleOverlayDrawListHead = BattleFx_SubmitModelDraw(frame.modelDraw, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleOverlayDrawListHead);
    if ((g_BattleSummonHadesTimerState.timer) < 0) {
        frame.oscillatorRecord->ownerSlot = BATTLE_TASK_FREE;
    }
    if (g_BattleIsPaused != 0) {
        return;
    }
    frame.oscillatorRecord->oscillation = CosFixed(frame.oscillatorRecord->phase) * 0xC8 >> 12;
    frame.oscillatorRecord->phase += 0x40;
    (frame.oscillatorRecord->frameCount)++;
}

/*
 * When unpaused, initializes an emission count and creates up to five randomized ribbon tasks per
 * call during ages two through eighteen, increasing the count every third age and stopping at
 * shared count 31. Initializes each task direction, width, lifetime and fourteen-entry history
 * state. Retires at eighteen and advances age.
 */
// FUNCTION: FF7 0x004bb0df
void __cdecl BattleFx_SummonHadesTwoColorRibbonSpawnTimeline(void)
{
    int spawnLoop;
    int emitCount;
    int sizeRoll;
    BattleFxHadesRibbonSegment *segmentPtr;
    BattleFxHadesRibbonSpawner *spawner;

    if (g_BattleIsPaused != 0) {
        return;
    }
    spawner = (BattleFxHadesRibbonSpawner *)BATTLE_CURRENT_TASK_SLOT;
    if (spawner->frame == 0) {
        spawner->spawnIndex = 1;
    }
    if (spawner->frame >= 2 && spawner->frame <= 18) {
        emitCount = spawner->spawnIndex;
        sizeRoll = spawner->frame % 3;
        if (sizeRoll == 0) {
            (spawner->spawnIndex)++;
        }
        if (emitCount > 5) {
            emitCount = 5;
        }
        for (spawnLoop = 0; spawnLoop < emitCount; spawnLoop++) {
            if (g_BattleSummonHadesRibbonIndex >= 31) {
                break;
            }
            segmentPtr = (BattleFxHadesRibbonSegment *)BATTLE_NEW_TASK_SLOT(BattleFx_SummonHadesTwoColorRibbonTask);
            segmentPtr->initialVelocityZ = 0;
            segmentPtr->initialVelocityX = 0;
            segmentPtr->initialVelocityY = 0;
            segmentPtr->angleOffset = ((rand()) % 2048) + g_BattleSummonHadesRibbonIndex * 300;
            sizeRoll = rand() % 0x172 + spawner->frame + 0x82;
            segmentPtr->halfSize = sizeRoll / 2;
            segmentPtr->size = segmentPtr->halfSize;
            segmentPtr->duration = rand() % 1250 + 1550;
            segmentPtr->velocityY = -(rand() % 250 + 250);
            segmentPtr->spawnIndex = *(short *)&g_BattleSummonHadesRibbonIndex;
            segmentPtr->frameCount = ((rand()) % 4) + 4;
            g_BattleSummonHadesPositionHistory[g_BattleSummonHadesRibbonIndex].timer = 0;
            g_BattleSummonHadesPositionHistory[g_BattleSummonHadesRibbonIndex].step = 0;
            g_BattleSummonHadesPositionHistory[g_BattleSummonHadesRibbonIndex].headIndex = 0;
            g_BattleSummonHadesPositionHistory[g_BattleSummonHadesRibbonIndex].stepLimit = 14;
            g_BattleSummonHadesRibbonIndex++;
        }
    }
    if (spawner->frame >= 18) {
        spawner->ownerSlot = BATTLE_TASK_FREE;
    }
    (spawner->frame)++;
}

/*
 * Initializes the task-indexed ribbon history at age zero, even while paused, with a rotated offset
 * and stepped Y positions. Rotates two width endpoints, projects consecutive history entries and
 * draws shaded connecting quads through BattleFx_SummonHadesDrawRibbonSegmentTwoColorQuad. At the
 * task lifetime minus one decrements the shared count and retires before pause, so repeated paused
 * calls can repeat that decrement. Unpaused calls grow then shrink width and advance age.
 */
// FUNCTION: FF7 0x004bb335
void __cdecl BattleFx_SummonHadesTwoColorRibbonTask(void)
{
    BattleFxHadesRibbon *pRibbon;
    int historyIndex;
    int segment;
    SVECTOR *pPoints;
    int nextPosition;
    int u;
    int v;
    BattleFxHadesPositionHistory *pHistory;
    BattleFxHadesRibbonSlot *selfPtr;
    int segCnt;

    selfPtr = (BattleFxHadesRibbonSlot *)BATTLE_CURRENT_TASK_SLOT;
    pRibbon = (BattleFxHadesRibbon *)Gfx_GetPsxScratchpadPtr(0);
    pHistory = &g_BattleSummonHadesPositionHistory[selfPtr->stateIndex];
    pPoints = (SVECTOR *)((selfPtr->stateIndex << 9) + (char *)&g_BattleSummonHadesHistoryPoints);
    pRibbon->angleX = 0;
    pRibbon->angle = selfPtr->angle;
    pRibbon->angleZ = 0;
    RotMatrixXYZ(&pRibbon->angleX, pRibbon->rotMatrix);
    if (selfPtr->elapsed == 0) {
        pRibbon->offsetX = 0;
        pRibbon->offsetY = 0;
        pRibbon->offsetZ = -selfPtr->startRadius;
        TransformVectorToInt16((void *)pRibbon->rotMatrix, &pRibbon->offsetX, &pRibbon->offsetX);
        pRibbon->offsetX += selfPtr->velocityX;
        pRibbon->offsetY += selfPtr->velocityY;
        pRibbon->offsetZ += selfPtr->velocityZ;
        for (historyIndex = 0; historyIndex < pHistory->stepLimit - 1; historyIndex++) {
            pPoints[pHistory->headIndex].vx = pRibbon->offsetX;
            pPoints[pHistory->headIndex].vy = pRibbon->offsetY;
            pPoints[pHistory->headIndex].vz = pRibbon->offsetZ;
            BattleFx_SummonHadesPushPositionHistory(pHistory, (int)pPoints + pHistory->headIndex * 8);
            pRibbon->offsetY += selfPtr->stepY;
        }
    }
    pRibbon->offsetX = -(selfPtr->ribbonWidth >> 1);
    pRibbon->offsetY = 0;
    pRibbon->offsetZ = 0;
    pRibbon->halfWidth = selfPtr->ribbonWidth >> 1;
    pRibbon->vertexOffsetY = 0;
    pRibbon->vertexOffsetZ = 0;
    TransformVectorToInt16((void *)pRibbon->rotMatrix, &pRibbon->offsetX, &pRibbon->offsetX);
    TransformVectorToInt16((void *)pRibbon->rotMatrix, &pRibbon->halfWidth, &pRibbon->halfWidth);
    SetRotMatrix(&g_BattleSummonHadesWorldMatrix);
    SetTransMatrix(&g_BattleSummonHadesTargetState.transMatrix);
    RefreshGlobalTransformState();
    pRibbon->drawColor = g_BattleSummonHadesTwoColorRibbonDrawColor;
    pRibbon->colorOne = g_BattleSummonHadesTwoColorRibbonColor;
    pRibbon->colorTwo = g_BattleSummonHadesTwoColorRibbonColor;
    historyIndex = pHistory->step;
    segCnt = pHistory->timer - 1;
    pRibbon->basePair = *pHistory->positions[historyIndex];
    pRibbon->vertexX = pRibbon->baseX + pRibbon->offsetX;
    pRibbon->vertexY = pRibbon->baseY + pRibbon->offsetY;
    pRibbon->vertexZ = pRibbon->baseZ + pRibbon->offsetZ;
    pRibbon->sideX = pRibbon->baseX + pRibbon->halfWidth;
    pRibbon->sideY = pRibbon->baseY + pRibbon->vertexOffsetY;
    pRibbon->sideZ = pRibbon->baseZ + pRibbon->vertexOffsetZ;
    BattleFx_SummonHadesProjectRibbonVertices(pRibbon, &pRibbon->vertexX, &pRibbon->sideVec, &pRibbon->vertexVec);
    for (segment = 1; segment <= segCnt; historyIndex++, segment++) {
        if (historyIndex >= pHistory->stepLimit) {
            historyIndex = 0;
        }
        nextPosition = historyIndex + 1;
        if (nextPosition >= pHistory->stepLimit) {
            nextPosition = 0;
        }
        pRibbon->vertex2 = pRibbon->vertex0;
        pRibbon->vertex3 = pRibbon->vertex1;
        pRibbon->blendAInit = pRibbon->blendA;
        pRibbon->blendA2Init = pRibbon->blendA2;
        pRibbon->blendBInit = pRibbon->blendB;
        pRibbon->blendB2Init = pRibbon->blendB2;
        pRibbon->depthB = pRibbon->depthA;
        pRibbon->colorRemaining = pRibbon->colorOne;
        pRibbon->basePair = *pHistory->positions[nextPosition];
        pRibbon->vertexX = pRibbon->baseX + pRibbon->offsetX;
        pRibbon->vertexY = pRibbon->baseY + pRibbon->offsetY;
        pRibbon->vertexZ = pRibbon->baseZ + pRibbon->offsetZ;
        pRibbon->sideX = pRibbon->baseX + pRibbon->halfWidth;
        pRibbon->sideY = pRibbon->baseY + pRibbon->vertexOffsetY;
        pRibbon->sideZ = pRibbon->baseZ + pRibbon->vertexOffsetZ;
        BattleFx_SummonHadesProjectRibbonVertices(pRibbon, &pRibbon->vertexX, &pRibbon->sideVec, &pRibbon->vertexVec);
        BattleFx_SummonHadesDrawRibbonSegmentTwoColorQuad(pRibbon, segment, segCnt);
    }
    if (selfPtr->elapsed >= selfPtr->duration - 1) {
        g_BattleSummonHadesRibbonIndex--;
        selfPtr->ownerSlot = BATTLE_TASK_FREE;
    }
    if (g_BattleIsPaused != 0) {
        return;
    }
    if (selfPtr->elapsed < selfPtr->duration / 2) {
        selfPtr->ribbonWidth += selfPtr->widthStep;
    } else {
        selfPtr->ribbonWidth -= selfPtr->widthStep;
    }
    (selfPtr->elapsed)++;
}

/*
 * Computes shading weight as 0x1000 divided by divisor then multiplied by amount without a zero guard,
 * shades shared colors and acquires a render-state block. For a positive shifted average of the
 * ribbon's depthA and depthB copies four coordinates and paired colors into a quadrilateral primitive, sets
 * tag/opcode and blend factors and draws; always saves the acquired block in g_BattleOverlayDrawListHead.
 */
// FUNCTION: FF7 0x004bb8d4
void __cdecl BattleFx_SummonHadesDrawRibbonSegmentTwoColorQuad(BattleFxHadesRibbon *ribbon, int amount, int divisor)
{
    int scaledWeight;
    BattleFxRibbonColor *colorSrc;
    BattleFxPsxGouraudPrim *quad;
    int lowerColor;
    int colorOne;
    int u;
    int avgDepth;

    scaledWeight = 0x1000 / divisor * amount;
    colorSrc = (BattleFxRibbonColor *)&ribbon->drawColor;
    SetDrawColorRGB(colorSrc->colorR, colorSrc->colorG, colorSrc->colorB);
    Gfx_ShadePsxVertexColor(&ribbon->colorTwoVec, scaledWeight, &ribbon->colorOneVec);
    colorOne = ribbon->colorOne;
    lowerColor = ribbon->colorRemaining;
    quad = (BattleFxPsxGouraudPrim *)Gfx_GetPsxPacketScratchPtr();
    avgDepth = ribbon->depthA + ribbon->depthB >> 1 >> 2;
    if (avgDepth > 0) {
        quad->vertex0 = ribbon->vertex0;
        quad->vertex1 = ribbon->vertex1;
        quad->vertex2 = ribbon->vertex2;
        quad->vertex3 = ribbon->vertex3;
        quad->color0 = colorOne;
        quad->color1 = colorOne;
        quad->color2 = lowerColor;
        quad->color3 = lowerColor;
        quad->tag = quad->tag & 0xFFFFFF | 0x8000000;
        quad->code = 0x3A;
        Gfx_SetBlendFactorQuad(*(float *)&ribbon->blendA, *(float *)&ribbon->blendB, *(float *)&ribbon->blendA2, *(float *)&ribbon->blendB2, *(float *)&ribbon->blendAInit, *(float *)&ribbon->blendBInit, *(float *)&ribbon->blendA2Init, *(float *)&ribbon->blendB2Init);
        Gfx_DrawPsxPrimitive(quad);
    }
    g_BattleOverlayDrawListHead = (int)quad;
}

/*
 * Per-frame handler for the current battle-effect slot at g_BattleHitLivewireEmitterRecords +
 * g_BattleActiveTaskSlotIdx * 0x20; does nothing while the pause flag g_BattleIsPaused is set. On
 * frame 8 it allocates a new slot for BattleFx_SummonHadesTubeTask via Battle_AllocateResourceSlot, zeroes
 * its position to zero, sets its scrollSpeed to 0xF2B8 and stateIndex to 0x1F, clears the timer,
 * step and headIndex of position history g_BattleSummonHadesPositionHistory[0x1F], sets its
 * stepLimit to 5 and retires the current slot. Every call then advances the frame counter.
 */
// FUNCTION: FF7 0x004bba5c
void __cdecl BattleFx_SummonHadesTubeSpawnTimeline(void)
{
    BattleTaskSlot *task;
    BattleFxHadesTubeSpawnTimeline *tube;

    if (g_BattleIsPaused != 0) {
        return;
    }
    task = BATTLE_CURRENT_TASK_SLOT;
    if (task->frameCounter == 8) {
        tube = (BattleFxHadesTubeSpawnTimeline *)BATTLE_NEW_TASK_SLOT(BattleFx_SummonHadesTubeTask);
        tube->posZ = 0;
        tube->posX = 0;
        tube->posY = 0;
        tube->scrollSpeed = -3400;
        tube->stateIndex = 0x1F;
        g_BattleSummonHadesPositionHistory[0x1F].headIndex = g_BattleSummonHadesPositionHistory[0x1F].step = g_BattleSummonHadesPositionHistory[0x1F].timer = 0;
        g_BattleSummonHadesPositionHistory[0x1F].stepLimit = 5;
        task->ownerSlot = BATTLE_TASK_FREE;
    }
    (task->frameCounter)++;
}

/*
 * Adds task position to its circular history at unpaused age zero and ages two through four; age
 * zero advances even while paused. Later calls draw thirty-two-sided sections between history
 * points, copying projected/depth/blend arrays between sections. Unpaused phases move Y, shade
 * between two colors, hold and fade to black, then retire and advance age.
 */
// FUNCTION: FF7 0x004bbb24
void __cdecl BattleFx_SummonHadesTubeTask(void)
{
    int stage;
    int pts;
    int nIdx;
    BattleFxHadesTube *pTubeState;
    int curStep;
    int section;
    int vert;
    int w;
    int sectionCount;
    BattleFxHadesPositionHistory *pHistory;
    BattleFxHadesTubeTask *task;

    task = (BattleFxHadesTubeTask *)BATTLE_CURRENT_TASK_SLOT;
    pTubeState = (BattleFxHadesTube *)Gfx_GetPsxScratchpadPtr(0);
    pHistory = &g_BattleSummonHadesPositionHistory[task->stateIndex];
    pts = (task->stateIndex << 9) + (int)&g_BattleSummonHadesHistoryPoints;
    if (g_BattleIsPaused == 0 && (task->phase == 0 || task->phase >= 2 && task->phase < 5)) {
        *(Int64Pair *)(pts + pHistory->headIndex * 8) = *(Int64Pair *)&task->posX;
        BattleFx_SummonHadesPushPositionHistory(pHistory, pts + pHistory->headIndex * 8);
    }
    if (task->phase == 0) {
        (task->phase)++;
    } else {
        pTubeState->shadeWord = g_BattleSummonHadesColorState.tubeShade;
        pTubeState->colorStart = g_BattleSummonHadesColorState.tubeColor;
        pTubeState->colorWord = g_BattleSummonHadesColorState.tubeColor;
        curStep = pHistory->step;
        sectionCount = pHistory->timer - 1;
        *(Int64Pair *)&pTubeState->centerX = *pHistory->positions[curStep];
        BattleFx_SummonHadesLayoutCirclePoints(pTubeState, (Vec3sPacked *)&pTubeState->centerX, 32, 3000);
        SetRotMatrix(&g_BattleSummonHadesWorldMatrix);
        SetTransMatrix(&g_BattleSummonHadesTargetState.transMatrix);
        RefreshGlobalTransformState();
        BattleFx_SummonHadesProjectCirclePoints(pTubeState, 32);
        for (section = 1; section <= sectionCount; curStep++, section++) {
            if (curStep >= pHistory->stepLimit) {
                curStep = 0;
            }
            nIdx = curStep + 1;
            if (nIdx >= pHistory->stepLimit) {
                nIdx = 0;
            }
            pTubeState->prevProjected = pTubeState->projected;
            pTubeState->colorEnd = pTubeState->colorStart;
            *(Int64Pair *)&pTubeState->centerX = *pHistory->positions[nIdx];
            for (vert = 0; vert < 32; vert++) {
                g_BattleSummonHadesPrevCircleVertices[vert] = g_BattleSummonHadesCircleVertices[vert];
                g_BattleSummonHadesPrevNdcZ[vert] = *(int *)&g_BattleSummonHadesNdcZ[vert];
                g_BattleSummonHadesPrevNdcW[vert] = *(int *)&g_BattleSummonHadesNdcW[vert];
                g_BattleSummonHadesCirclePoints[vert].vy = pTubeState->circlePointY;
            }
            BattleFx_SummonHadesProjectCirclePoints(pTubeState, 32);
            BattleFx_SummonHadesDrawTubeSectionQuads(pTubeState, section, sectionCount, 32);
        }
        if (g_BattleIsPaused != 0) {
            return;
        }
        stage = task->phase;
        if (stage < 2) { /* empty first arm: lib/codegen.h */
        } else {
            stage -= 2;
            if (stage < 3) {
                task->scrollOffset += task->scrollSpeed;
            } else {
                stage -= 3;
                if (stage < 8) {
                    curStep = stage + 1 << 9;
                    if (curStep > 4096) {
                        curStep = 4096;
                    }
                    SetDrawColorRGB(g_BattleSummonHadesTubeFullColor.r, g_BattleSummonHadesTubeFullColor.g, g_BattleSummonHadesTubeFullColor.b);
                    Gfx_ShadePsxVertexColor(&g_BattleSummonHadesTubeShadeSource, curStep, (CVECTOR *)&g_BattleSummonHadesColorState.tubeShade);
                } else {
                    stage -= 8;
                    if (stage < 6) {
                        g_BattleSummonHadesTubeShadeSource = g_BattleSummonHadesTubeFullColor;
                    } else {
                        stage -= 6;
                        if (stage < 10) {
                            curStep = stage * 409;
                            SetDrawColorRGB(0, 0, 0);
                            Gfx_ShadePsxVertexColor(&g_BattleSummonHadesTubeFullColor, curStep, (CVECTOR *)&g_BattleSummonHadesColorState.tubeColor);
                            Gfx_ShadePsxVertexColor(&g_BattleSummonHadesTubeShadeSource, curStep, (CVECTOR *)&g_BattleSummonHadesColorState.tubeShade);
                        } else {
                            task->ownerSlot = BATTLE_TASK_FREE;
                        }
                    }
                }
            }
        }
        (task->phase)++;
    }
}

/*
 * Interpolates scratch colors with factor (4096/divisor)*amount, then visits sectionCount cyclic section edges.
 * For positive averaged depth, fills a reused opcode-0x3A quad from current and previous projected
 * arrays, applies their blend factors and draws; publishes the packet after the loop. Arg3 zero
 * divides by zero.
 */
// FUNCTION: FF7 0x004bbef6
void __cdecl BattleFx_SummonHadesDrawTubeSectionQuads(BattleFxHadesTube *tube, int amount, int divisor, int sectionCount)
{
    int colorEnd;
    int colorStart;
    BattleFxPsxGouraudPrim *packetPtr;
    BattleFxRibbonColor *rgbPtr;
    int index;
    int avgZ;
    int next;

    index = 4096 / divisor * amount;
    rgbPtr = (BattleFxRibbonColor *)&tube->shadeWord;
    SetDrawColorRGB(rgbPtr->colorR, rgbPtr->colorG, rgbPtr->colorB);
    Gfx_ShadePsxVertexColor((CVECTOR *)&tube->colorWord, index, (CVECTOR *)&tube->colorStart);
    colorStart = tube->colorStart;
    colorEnd = tube->colorEnd;
    packetPtr = (BattleFxPsxGouraudPrim *)Gfx_GetPsxPacketScratchPtr();
    for (index = 0; index < sectionCount; index++) {
        next = index + 1;
        if (next >= sectionCount) {
            next = 0;
        }
        avgZ = g_BattleSummonHadesCirclePoints[index].depth + g_BattleSummonHadesCirclePoints[next].depth >> 1 >> 2;
        if (avgZ > 0) {
            packetPtr->vertex0 = g_BattleSummonHadesCircleVertices[index];
            packetPtr->vertex1 = g_BattleSummonHadesCircleVertices[next];
            packetPtr->vertex2 = g_BattleSummonHadesPrevCircleVertices[index];
            packetPtr->vertex3 = g_BattleSummonHadesPrevCircleVertices[next];
            packetPtr->color0 = colorStart;
            packetPtr->color1 = colorStart;
            packetPtr->color2 = colorEnd;
            packetPtr->color3 = colorEnd;
            packetPtr->tag = packetPtr->tag & 0xFFFFFF | 0x8000000;
            packetPtr->code = 0x3A;
            Gfx_SetBlendFactorQuad(g_BattleSummonHadesNdcZ[index], g_BattleSummonHadesNdcW[index], g_BattleSummonHadesNdcZ[next], g_BattleSummonHadesNdcW[next], *(float *)&g_BattleSummonHadesPrevNdcZ[index], *(float *)&g_BattleSummonHadesPrevNdcW[index], *(float *)&g_BattleSummonHadesPrevNdcZ[next], *(float *)&g_BattleSummonHadesPrevNdcW[next]);
            Gfx_DrawPsxPrimitive(packetPtr);
        }
    }
    g_BattleOverlayDrawListHead = (int)packetPtr;
}

/*
 * Projects count points: entry 0 and then entries 1..count-1 of g_BattleSummonHadesCirclePoints
 * through ProjectPointHardware into the int array g_BattleSummonHadesCircleVertices (with a
 * 12-byte and a 4-byte scratch local), storing each call's result in tube->projected and the NDC
 * z/w floats into g_BattleSummonHadesNdcZ and g_BattleSummonHadesNdcW by index. Before each
 * projection from index 1 on, and once after the loop, the short in tube->projected is copied to
 * the depth member of the previous circle point. The first point is projected
 * unconditionally even when count is zero or negative; the final short store then uses index one.
 */
// FUNCTION: FF7 0x004bc0d6
void __cdecl BattleFx_SummonHadesProjectCirclePoints(BattleFxHadesTube *tube, int count)
{
    int scratch;
    int xyz[3];
    int idx;

    tube->projected = ProjectPointHardware(&g_BattleSummonHadesCirclePoints, (short *)g_BattleSummonHadesCircleVertices, xyz, &scratch);
    g_BattleSummonHadesNdcZ[0] = GetLastProjectedNdcZ();
    g_BattleSummonHadesNdcW[0] = GetLastProjectedNdcW();
    for (idx = 1; idx < count; idx++) {
        g_BattleSummonHadesCirclePoints[idx - 1].depth = *(short *)&tube->projected;
        tube->projected =
            ProjectPointHardware(&g_BattleSummonHadesCirclePoints[idx], (short *)&g_BattleSummonHadesCircleVertices[idx], xyz, &scratch);
        g_BattleSummonHadesNdcZ[idx] = GetLastProjectedNdcZ();
        g_BattleSummonHadesNdcW[idx] = GetLastProjectedNdcW();
    }
    g_BattleSummonHadesCirclePoints[idx - 1].depth = *(short *)&tube->projected;
}

// Lays out count points evenly on a circle of the given radius around the short triple center,
// writing them into g_BattleSummonHadesCirclePoints (x, y and z as shorts).
// tube is the scratch record. Its radius vector (radiusVectorX, radiusVectorY, radius) is set to
// (0, 0, radius), and its rotation triple (angleX, angle, angleZ) is zeroed. The Y angle step is
// 0x1000 / count, so 0x1000 is a full turn in the game's angle units. Each iteration adds the step
// to angle, builds rotMatrix with RotMatrixXYZ, rotates the radius vector into offsetX/Y/Z with
// TransformVectorToInt16, then adds the center's components.
// FUNCTION: FF7 0x004bc1a0
void __cdecl BattleFx_SummonHadesLayoutCirclePoints(BattleFxHadesTube *tube, Vec3sPacked *center, int count, int radius)
{
    int idx;
    int r;
    int angleIncrement;

    tube->radiusVectorY = 0;
    tube->radiusVectorX = 0;
    tube->radius = radius;
    tube->angleZ = 0;
    tube->angle = 0;
    tube->angleX = 0;
    angleIncrement = 0x1000 / count;
    for (idx = 0; idx < count; idx++) {
        tube->angle += angleIncrement;
        RotMatrixXYZ(&tube->angleX, tube->rotMatrix);
        TransformVectorToInt16((void *)tube->rotMatrix, &tube->radiusVectorX, &tube->offsetX);
        g_BattleSummonHadesCirclePoints[idx].vx = center->vx + tube->offsetX;
        g_BattleSummonHadesCirclePoints[idx].vy = center->vy + tube->offsetY;
        g_BattleSummonHadesCirclePoints[idx].vz = center->vz + tube->offsetZ;
    }
}

/*
 * When unpaused at counter twenty-six allocates a type-one ring record with X zero, Y -440, Z
 * g_BattleSummonHadesPlacementZ.placementZ plus or minus 0x36B selected by g_BattleSummonHadesFacingAngles.targetBoneMaxY, and the shared selector at +0x10. Sets
 * g_BattleActorRecords[3].scale to 0xE00, allocates
 * BattleFx_SummonHadesRisingRingSpriteEmitterSpawnTimeline and retires the parent, then increments
 * its counter.
 */
// FUNCTION: FF7 0x004bc2bd
void __cdecl BattleFx_SummonHadesDelayedRingSpawnTask(void)
{
    BattleFxHadesDelayedRingRecord *ring;
    BattleTaskSlot *task;
    int offsetZ;
    int signedOffset;

    if (g_BattleIsPaused != 0) {
        return;
    }
    task = BATTLE_CURRENT_TASK_SLOT;
    if (task->frameCounter == 26) {
        offsetZ = 0x36B;
        ring = (BattleFxHadesDelayedRingRecord *)Battle_AllocSceneMessage(1);
        ring->posX = 0;
        ring->posY = 0xFE48;
        if (g_BattleSummonHadesFacingAngles.targetBoneMaxY == 0) {
            signedOffset = offsetZ;
        } else {
            signedOffset = -offsetZ;
        }
        ring->posZ = g_BattleSummonHadesPlacementZ.placementZ + signedOffset;
        ring->selector = g_BattleSummonHadesFacingAngles.targetBoneMaxY;
        g_BattleActorRecords[3].scale = 0xE00 /* 0.875 */;
        Battle_AllocateResourceSlot(BattleFx_SummonHadesRisingRingSpriteEmitterSpawnTimeline);
        task->ownerSlot = BATTLE_TASK_FREE;
    }
    (task->frameCounter)++;
}

/*
 * Retires the current resource slot, allocates BattleFx_SummonHadesRisingRingSpriteEmitterTask, and clears the first word of 200
 * records at g_BattleSummonHadesParticleBuffer + 0x8CA0 with stride 0x18.
 */
// FUNCTION: FF7 0x004bc383
void __cdecl BattleFx_SummonHadesRisingRingSpriteEmitterSpawnTimeline(void)
{
    int slot;
    int task;

    task = (int)BATTLE_CURRENT_TASK_SLOT;
    *(short *)task = 0xFFFF;
    task = (int)BATTLE_NEW_TASK_SLOT(BattleFx_SummonHadesRisingRingSpriteEmitterTask);
    for (slot = 0; slot < 200; slot++) {
        *(short *)(((unsigned char *)((unsigned char *)g_BattleSummonHadesParticleBuffer)) + slot * 0x18 + 0x8CA0) = 0;
    }
}

/*
 * Per-frame handler for a 200-particle effect in the BattleFxHadesRisingRingParticle rows at
 * g_BattleSummonHadesParticleBuffer + 0x8CA0. Each live row picks a colour by its colorIndex from
 * g_BattleSummonHadesColorBlob1, builds a scaled matrix at g_BattleSummonHadesRisingRingScaleMatrix from
 * its scale and its position, composes it with g_BattleSummonHadesCombinedMatrix and submits it
 * through BattleFx_SubmitSpriteDraw; while unpaused it moves by its velocity (x and z decaying by a
 * sixteenth per frame, y gaining its rise term, which itself grows for the first five frames),
 * shrinks by its shrink rate, and dies at frame 15 or
 * when its scale goes negative. Then, still unpaused, the record retires once
 * g_BattleSummonHadesTimerState is negative, and 6..11 new particles start on a ring of radius
 * 0xB4..0x10D at a random angle, moving upward with random shrink rates.
 */
// FUNCTION: FF7 0x004bc3f6
void __cdecl BattleFx_SummonHadesRisingRingSpriteEmitterTask(void)
{
    int slot;
    int spawnCount;
    BattleFxHadesRisingRingParticle *particles;
    int ang;
    int baseLife;
    int emptyIdx;
    int ringRadius;
    BattleFxHadesRisingRing *task;
    int matrix[8];

    task = (BattleFxHadesRisingRing *)BATTLE_CURRENT_TASK_SLOT;
    particles = (BattleFxHadesRisingRingParticle *)(((unsigned char *)((unsigned char *)g_BattleSummonHadesParticleBuffer)) + 0x8CA0);
    g_BattleSummonHadesColorState.spriteTexture = Gfx_ModelTableGetLoadedRecord(6, g_pBattleSummonHadesTableCursor);
    g_BattleSummonHadesColorState.spriteClut = Gfx_ModelTableGetSpriteObject(6, g_pBattleSummonHadesTableCursor);
    for (slot = 0; slot < 200; slot++) {
        if (particles[slot].active != 0) {
            g_BattleSummonHadesColorState.spriteFrame = particles[slot].age;
            g_BattleSummonHadesColorState.spriteColor = g_BattleSummonHadesColorBlob1[particles[slot].colorIndex];
            *(short *)&g_BattleSummonHadesRisingRingScaleMatrix = g_BattleSummonHadesRisingRingScaleMatrixM11 = *(short *)&g_BattleSummonHadesRisingRingPosition =
                particles[slot].life;
            *(int *)((char *)&g_BattleSummonHadesRisingRingPosition + 0x2) = particles[slot].posX;
            *(int *)((char *)&g_BattleSummonHadesRisingRingPosition + 0x6) = particles[slot].posY;
            *(int *)((char *)&g_BattleSummonHadesRisingRingPosition + 0xa) = particles[slot].posZ;
            MultiplyMatrix(&g_BattleSummonHadesCombinedMatrix, &g_BattleSummonHadesRisingRingScaleMatrix, matrix);
            SetRotMatrix(&g_BattleSummonHadesRisingRingScaleMatrix);
            SetTransMatrix(matrix);
            g_BattleOverlayDrawListHead = BattleFx_SubmitSpriteDraw(&g_BattleSummonHadesColorState.spriteTexture,
                                                              g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleOverlayDrawListHead);
            if (g_BattleIsPaused == 0) {
                particles[slot].posX += particles[slot].velocityX;
                particles[slot].posY += particles[slot].velocityY;
                particles[slot].posZ += particles[slot].velocityZ;
                particles[slot].velocityX -= particles[slot].velocityX >> 4;
                particles[slot].velocityZ -= particles[slot].velocityZ >> 4;
                particles[slot].life -= particles[slot].lifeStep;
                particles[slot].velocityY += particles[slot].accelY;
                if (particles[slot].age < 5) {
                    (particles[slot].accelY)++;
                }
                if (particles[slot].age >= 15 || particles[slot].life < 0) {
                    particles[slot].active = 0;
                }
                (particles[slot].age)++;
            }
        }
    }
    if (g_BattleIsPaused != 0) {
        return;
    }
    if ((g_BattleSummonHadesTimerState.timer) < 0) {
        task->ownerSlot = BATTLE_TASK_FREE;
    }
    baseLife = 0x1040;
    baseLife = baseLife * 0xE00 /* 0.875 */ >> 12;
    spawnCount = rand() % 6 + 6;
    for (slot = 0; slot < spawnCount; slot++) {
        for (emptyIdx = 0; emptyIdx < 200 && particles[emptyIdx].active != 0; emptyIdx++) {
        }
        if (emptyIdx >= 200) {
            break;
        }
        particles[emptyIdx].active = 1;
        particles[emptyIdx].age = 0;
        ang = rand() % 4096;
        ringRadius = rand() % 90 + 180;
        particles[emptyIdx].posX = CosFixed(ang) * ringRadius >> 12;
        particles[emptyIdx].posY = -(rand() % 30 + 28);
        particles[emptyIdx].posZ = -(SinFixed(ang) * ringRadius >> 12);
        particles[emptyIdx].lifeStep = rand() % 16 + 8;
        ringRadius = rand() % 26 + 55;
        particles[emptyIdx].velocityX = CosFixed(ang) * ringRadius >> 12;
        particles[emptyIdx].velocityY = -(rand() % 12 + 24);
        particles[emptyIdx].velocityZ = -(SinFixed(ang) * ringRadius >> 12);
        particles[emptyIdx].accelY = rand() % 6 + 4;
        particles[emptyIdx].colorIndex = rand() % 16;
        ang = rand() % 1664 + 2112;
        particles[emptyIdx].life = baseLife * ang >> 12;
    }
    (task->counter)++;
}

// While unpaused, every sixth step from step 2 (stepIndex >= 2 and stepIndex % 6 == 2) allocates a
// BattleFx_SummonHadesStretchingModelTask with angleY set to 0 and scaleX and scaleY set to 0x400.
// The spawner retires once g_BattleSummonHadesTimerState is negative, and stepIndex then advances.
// FUNCTION: FF7 0x004bc9ad
void __cdecl BattleFx_SummonHadesStretchingModelSpawnTimeline(void)
{
    BattleFxHadesStretchingModelTask *model;
    BattleTaskSlot *task;

    if (g_BattleIsPaused != 0) {
        return;
    }
    task = BATTLE_CURRENT_TASK_SLOT;
    if (task->frameCounter >= 2 && task->frameCounter % 6 == 2) {
        model = (BattleFxHadesStretchingModelTask *)BATTLE_NEW_TASK_SLOT(BattleFx_SummonHadesStretchingModelTask);
        model->angleY = 0;
        model->scaleY = 0x400 /* 0.25 */;
        model->scaleX = 0x400 /* 0.25 */;
    }
    if ((g_BattleSummonHadesTimerState.timer) < 0) {
        task->ownerSlot = BATTLE_TASK_FREE;
    }
    (task->frameCounter)++;
}

/*
 * Retires immediately without drawing when shared completion is negative. Otherwise renders
 * resource seven with task Y angle, fixed X/Z scale and growing Y scale, composed with the shared
 * matrix; descriptor intensity decreases from age eight without clamping and retirement starts at
 * fourteen before pause. Unpaused calls grow/damp Y scale and advance age, leaving the angle
 * unchanged. Packed matrix extent is explicit.
 */
// FUNCTION: FF7 0x004bca54
void __cdecl BattleFx_SummonHadesStretchingModelTask(void)
{
#pragma pack(push, 1)
    /* Locals by stack slot: see FRAME UNION in lib/codegen.h. */
    union {
        unsigned char storage[64];
        PsxMatrix taskMatrix;
        struct { unsigned char pad_to_20[0x20]; BattleFxHadesStretching *stretchRecord; };
        struct { unsigned char pad_to_24[0x24]; SVECTOR angleX; };
        struct { unsigned char pad_to_2C[0x2C]; BattleFxModelDraw *modelDraw; };
        struct { unsigned char pad_to_30[0x30]; VECTOR scaleX; };
    } frame;
#pragma pack(pop)

    frame.stretchRecord = (BattleFxHadesStretching *)BATTLE_CURRENT_TASK_SLOT;
    if ((g_BattleSummonHadesTimerState.timer) < 0) {
        frame.stretchRecord->ownerSlot = BATTLE_TASK_FREE;
    } else {
        frame.angleX.vx = 0;
        frame.angleX.vy = frame.stretchRecord->angleY;
        frame.angleX.vz = 0;
        RotMatrixXYZ(&frame.angleX, &frame.taskMatrix);
        frame.taskMatrix.t[0] = 0;
        frame.taskMatrix.t[1] = 0;
        frame.taskMatrix.t[2] = 0;
        frame.scaleX.vz = 0x1000 /* 1.0 */;
        frame.scaleX.vx = frame.scaleX.vz;
        frame.scaleX.vy = frame.stretchRecord->offset;
        ScaleMatrix(&frame.taskMatrix, &frame.scaleX);
        MultiplyMatrix(&g_BattleSummonHadesCombinedMatrix, &frame.taskMatrix, &frame.taskMatrix);
        SetRotMatrix(&frame.taskMatrix);
        SetTransMatrix(&frame.taskMatrix);
        frame.modelDraw = (BattleFxModelDraw *)Gfx_GetPsxScratchpadPtr(0);
        frame.modelDraw->flags = 8;
        frame.modelDraw->uvScroll = 0;
        frame.modelDraw->fadeLevel = 128;
        frame.modelDraw->stateFlags = 0x20;
        frame.modelDraw->texturePageBits = 0;
        if (frame.stretchRecord->timer >= 8) {
            frame.modelDraw->fadeLevel -= (short)((frame.stretchRecord->timer - 8) * 21);
        }
        frame.modelDraw->modelGroup = Gfx_ModelTableGetRenderObject(7, g_pBattleSummonHadesTableCursor);
        g_BattleOverlayDrawListHead = BattleFx_SubmitModelDraw(frame.modelDraw, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleOverlayDrawListHead);
        if (frame.stretchRecord->timer >= 14) {
            frame.stretchRecord->ownerSlot = BATTLE_TASK_FREE;
        }
        if (g_BattleIsPaused != 0) {
            return;
        }
        frame.stretchRecord->angleY = frame.stretchRecord->angleY;
        frame.stretchRecord->offset += frame.stretchRecord->velocity;
        frame.stretchRecord->velocity -= (short)(frame.stretchRecord->velocity >> 3);
        (frame.stretchRecord->timer)++;
    }
}

/*
 * When unpaused exactly at counter two allocates BattleFx_SummonHadesColorCyclingSpriteEmitterTask, clears the first short of three
 * hundred stride-32 records through g_BattleSummonHadesParticleBuffer plus 0x9F60 and retires the parent; increments
 * its counter afterward.
 */
// FUNCTION: FF7 0x004bcc25
void __cdecl BattleFx_SummonHadesColorCyclingSpriteEmitterSpawnTimeline(void)
{
    int slot;
    int newSlot;
    BattleTaskSlot *task;

    if (g_BattleIsPaused != 0) {
        return;
    }
    task = BATTLE_CURRENT_TASK_SLOT;
    if (task->frameCounter == 2) {
        newSlot = (int)BATTLE_NEW_TASK_SLOT(BattleFx_SummonHadesColorCyclingSpriteEmitterTask);
        for (slot = 0; slot < 300; slot++) {
            *(short *)(((unsigned char *)((unsigned char *)g_BattleSummonHadesParticleBuffer)) + (slot << 5) + 0x9F60) = 0;
        }
        task->ownerSlot = BATTLE_TASK_FREE;
    }
    (task->frameCounter)++;
}

/*
 * Draws active records in the 300-entry thirty-two-byte pool with cycling sprite frame, alternating
 * color channels and shared-matrix composition. Unpaused calls move all axes, damp X/Z velocity and
 * vertical acceleration, grow size, oscillate color and expire particles at 23. Before task age 29
 * emits at least ten randomized records if space permits; then retires and advances age. Matrix
 * output begins at scalar z.
 */
// FUNCTION: FF7 0x004bccc7
void __cdecl BattleFx_SummonHadesColorCyclingSpriteEmitterTask(void)
{
    int idx;
    BattleTaskSlot *taskPtr;
    int distance;
    int theta;
    PsxMatrix matrixOut;
    BattleFxHadesColorEmitter *pParticleArray;
    int sizeBase;
    int freeSlot;
    int numNew;

    taskPtr = BATTLE_CURRENT_TASK_SLOT;
    pParticleArray = (BattleFxHadesColorEmitter *)(((unsigned char *)((unsigned char *)g_BattleSummonHadesParticleBuffer)) + 0x9F60);
    g_BattleSummonHadesColorCycleSprite.colorCycleDrawWord = Gfx_ModelTableGetLoadedRecord(6, g_pBattleSummonHadesTableCursor);
    g_BattleSummonHadesColorCycleSprite.colorCycleLookupB = Gfx_ModelTableGetSpriteObject(6, g_pBattleSummonHadesTableCursor);
    for (idx = 0; idx < 300; idx++) {
        if (pParticleArray[idx].active != 0) {
            g_BattleSummonHadesColorCycleSpriteParams.colorCycleNibble = pParticleArray[idx].cycleIndex & 0xF;
            (g_BattleSummonHadesColorCycleSpriteParams.spriteWord) = *(int *)((char *)pParticleArray + (idx << 5) + 0x14) | 0x2E000000;
            (g_BattleSummonHadesColorCycleState.cycleAngle) = pParticleArray[idx].angle;
            g_BattleSummonHadesColorCycleScaleMatrixM11 = (g_BattleSummonHadesColorCycleState.cycleAngle);
            g_BattleSummonHadesColorCycleScaleMatrix = g_BattleSummonHadesColorCycleScaleMatrixM11;
            g_BattleSummonHadesColorCycleState.cycleStateWord2 = pParticleArray[idx].posX;
            g_BattleSummonHadesColorCycleState.cycleStateWord6 = pParticleArray[idx].posY;
            g_BattleSummonHadesColorCycleState.cycleStateWord10 = pParticleArray[idx].posZ;
            MultiplyMatrix(&g_BattleSummonHadesCombinedMatrix, &g_BattleSummonHadesColorCycleScaleMatrix, &matrixOut);
            SetRotMatrix(&g_BattleSummonHadesColorCycleScaleMatrix);
            SetTransMatrix(&matrixOut);
            g_BattleOverlayDrawListHead = BattleFx_SubmitSpriteDraw(&g_BattleSummonHadesColorCycleSprite.colorCycleDrawWord, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleOverlayDrawListHead);
            if (g_BattleIsPaused == 0) {
                pParticleArray[idx].posX += pParticleArray[idx].velocityX;
                pParticleArray[idx].posY += pParticleArray[idx].velocityY;
                pParticleArray[idx].posZ += pParticleArray[idx].velocityZ;
                pParticleArray[idx].velocityX -= (short)(pParticleArray[idx].velocityX >> 6);
                pParticleArray[idx].velocityZ -= (short)(pParticleArray[idx].velocityZ >> 6);
                pParticleArray[idx].angle += pParticleArray[idx].angleStep;
                pParticleArray[idx].velocityY += pParticleArray[idx].accelY;
                pParticleArray[idx].accelY -= (short)(pParticleArray[idx].accelY >> 4);
                if (pParticleArray[idx].toggle != 0) {
                    pParticleArray[idx].fadeLevel -= pParticleArray[idx].fadeRate;
                    pParticleArray[idx].fadeValue += pParticleArray[idx].fadeRate;
                    if (pParticleArray[idx].fadeLevel < 0) {
                        pParticleArray[idx].fadeLevel = 0;
                        pParticleArray[idx].toggle ^= 1;
                    }
                } else {
                    pParticleArray[idx].fadeLevel += pParticleArray[idx].fadeRate;
                    pParticleArray[idx].fadeValue -= pParticleArray[idx].fadeRate;
                    if (pParticleArray[idx].fadeValue < 0) {
                        pParticleArray[idx].fadeValue = 0;
                        pParticleArray[idx].toggle ^= 1;
                    }
                }
                if (pParticleArray[idx].cycleIndex >= 23) {
                    pParticleArray[idx].active = 0;
                }
                (pParticleArray[idx].cycleIndex)++;
            }
        }
    }
    if (g_BattleIsPaused != 0) {
        return;
    }
    if (taskPtr->frameCounter >= 29) {
        taskPtr->ownerSlot = BATTLE_TASK_FREE;
    }
    if (taskPtr->frameCounter < 29) {
        sizeBase = 0x1B80;
        sizeBase = sizeBase * 0xE00 /* 0.875 */ >> 12;
        numNew = (59 - taskPtr->frameCounter) / 6 + rand() % 6;
        if (numNew < 10) {
            numNew = 10;
        }
        for (idx = 0; idx < numNew; idx++) {
            for (freeSlot = 0; freeSlot < 300 && pParticleArray[freeSlot].active != 0; freeSlot++) {
            }
            if (freeSlot >= 300) {
                break;
            }
            pParticleArray[freeSlot].active = 1;
            pParticleArray[freeSlot].cycleIndex = 0;
            theta = ((rand()) % 4096);
            distance = rand() % 400 + 60;
            pParticleArray[freeSlot].posX = CosFixed(theta) * distance >> 12;
            pParticleArray[freeSlot].posY = -(rand() % 110 + 35);
            pParticleArray[freeSlot].posZ = -(SinFixed(theta) * distance >> 12);
            pParticleArray[freeSlot].angleStep = ((rand()) % 16) + 0x20;
            distance = rand() % 80 + 115;
            pParticleArray[freeSlot].velocityX = CosFixed(theta) * distance >> 12;
            pParticleArray[freeSlot].velocityY = -(rand() % 150 + 400);
            pParticleArray[freeSlot].velocityZ = -(SinFixed(theta) * distance >> 12);
            pParticleArray[freeSlot].accelY = rand() % 14 + 28;
            distance = rand() % 6 + 6;
            pParticleArray[freeSlot].fadeLevel = 128;
            pParticleArray[freeSlot].fadeValue = 0;
            pParticleArray[freeSlot].fadeRate = 128 / distance;
            pParticleArray[freeSlot].toggle = 0;
            theta = rand() % 0xB00 + 0x800;
            pParticleArray[freeSlot].angle = sizeBase * theta >> 12;
        }
    }
    (taskPtr->frameCounter)++;
}

/*
 * When unpaused exactly at counter two allocates BattleFx_SummonHadesSpriteParticlePoolTask, clears the first short of three
 * hundred stride-32 records through g_BattleSummonHadesParticleBuffer plus 0x9F60 and retires the parent; increments
 * its counter afterward.
 */
// FUNCTION: FF7 0x004bd41f
void __cdecl BattleFx_SummonHadesSpriteParticlePoolSpawnTimeline(void)
{
    int slot;
    int poolTask;
    BattleTaskSlot *task;

    if (g_BattleIsPaused != 0) {
        return;
    }
    task = BATTLE_CURRENT_TASK_SLOT;
    if (task->frameCounter == 2) {
        poolTask = (int)BATTLE_NEW_TASK_SLOT(BattleFx_SummonHadesSpriteParticlePoolTask);
        for (slot = 0; slot < 300; slot++) {
            *(short *)(((unsigned char *)((unsigned char *)g_BattleSummonHadesParticleBuffer)) + (slot << 5) + 0x9F60) = 0;
        }
        task->ownerSlot = BATTLE_TASK_FREE;
    }
    (task->frameCounter)++;
}

/*
 * Copies the shared matrix into draw scratch, clears its extra rotation fields, selects resource
 * six and copies twenty table points before rendering the 430-record pool through BattleFx_SummonHadesUpdateDrawSpriteParticlePool.
 * Drawing and retirement at age 68 precede the pause return. Unpaused ages below forty initialize
 * free records with random positions, lifetime, color, velocity divisor and size, then advance age;
 * rand()%8 can leave the active flag zero.
 */
// FUNCTION: FF7 0x004bd4c1
void __cdecl BattleFx_SummonHadesSpriteParticlePoolTask(void)
{
    BattleFxHadesSpriteParticle *pParticleArray;
    int idx;
    BattleFxHadesParticlePool *pPoolBlock;
    int randScale;
    int sizeBase;
    int freeSlot;
    int numNew;
    int divisor;
    BattleTaskSlot *task;

    task = BATTLE_CURRENT_TASK_SLOT;
    pParticleArray = g_BattleSummonHadesParticleBuffer;
    pPoolBlock = (BattleFxHadesParticlePool *)Gfx_GetPsxScratchpadPtr(0);
    pPoolBlock->combinedMatrix = *&g_BattleSummonHadesCombinedMatrix;
    pPoolBlock->scaleMatrix21 = 0;
    pPoolBlock->scaleMatrix20 = 0;
    pPoolBlock->scaleMatrix12 = 0;
    pPoolBlock->scaleMatrix10 = 0;
    pPoolBlock->scaleMatrix02 = 0;
    pPoolBlock->scaleMatrix01 = 0;
    pPoolBlock->spriteRecord = Gfx_ModelTableGetLoadedRecord(6, g_pBattleSummonHadesTableCursor);
    pPoolBlock->spriteObject = Gfx_ModelTableGetSpriteObject(6, g_pBattleSummonHadesTableCursor);
    pPoolBlock->colorCmd = 0x2E686868;
    for (idx = 0; idx < 20; idx++) {
        *(BattleVec4i *)&pPoolBlock->anchors[idx] = *(BattleVec4i *)((idx << 4) + (char *)&g_BattleSummonHadesColorBlob2);
    }
    BattleFx_SummonHadesUpdateDrawSpriteParticlePool(pParticleArray, pPoolBlock);
    if (task->frameCounter >= 68) {
        task->ownerSlot = BATTLE_TASK_FREE;
    }
    if (g_BattleIsPaused != 0) {
        return;
    }
    if (task->frameCounter < 40) {
        sizeBase = 0x1B80;
        sizeBase = sizeBase * 0xE00 /* 0.875 */ >> 12;
        numNew = (80 - task->frameCounter) / 6 + rand() % 6;
        for (idx = 0; idx < numNew; idx++) {
            for (freeSlot = 0; freeSlot < 430; freeSlot++) {
                if (pParticleArray[freeSlot].age != 0) {
                    continue;
                }
                break;
            }
            if (freeSlot >= 430) {
                break;
            }
            pParticleArray[freeSlot].age = rand() % 8;
            pParticleArray[freeSlot].lifetime = pParticleArray[freeSlot].age + rand() % 14 + 16;
            pParticleArray[freeSlot].posX = rand() % 8000 - 4000;
            pParticleArray[freeSlot].posY = rand() % 2100 - 940;
            pParticleArray[freeSlot].posZ = -(rand() % 1500 + 400);
            divisor = rand() % 6 + 6;
            pParticleArray[freeSlot].brightness = 0x80;
            pParticleArray[freeSlot].brightnessLevel = 0;
            pParticleArray[freeSlot].brightnessRate = 0x80 / divisor;
            pParticleArray[freeSlot].toggle = 0;
            pParticleArray[freeSlot].anchorIndex = rand() % 40 + 22;
            randScale = rand() % 0xE00 + 0x800;
            pParticleArray[freeSlot].scale = sizeBase * randScale >> 12;
        }
    }
    (task->frameCounter)++;
}

/*
 * Scans 430 active records and twenty anchors, retaining the best Manhattan-distance index and the
 * previous best only when a new minimum appears, rather than a true second-nearest index. Unpaused
 * calls derive displacement from those anchors, update lifetime, size and alternating color
 * channels; paused calls use zero displacement but still rewrite position and draw. Transforms
 * each position through the scratch matrix and submits a billboard sprite.
 */
// FUNCTION: FF7 0x004bd818
void __cdecl BattleFx_SummonHadesUpdateDrawSpriteParticlePool(BattleFxHadesSpriteParticle *particles, BattleFxHadesParticlePool *work)
{
    int py;
    int partIdx;
    int anchorIdx;
    int s;
    int t;
    int posX;
    int yMove;
    int moveX;
    int magX;
    int magY;
    int magZ;
    int dz;
    int positionZ;

    for (partIdx = 0; partIdx < 430; partIdx++) {
        if (particles[partIdx].age == 0) {
            continue;
        }
        posX = particles[partIdx].posX;
        py = particles[partIdx].posY;
        positionZ = particles[partIdx].posZ;
        work->minMoveX = 0x7FFFFFFF;
        work->moveX = 0x7FFFFFFF;
        work->prevAnchorIndex = 0;
        work->anchorIndex = 0;
        for (anchorIdx = 0; anchorIdx < 20; anchorIdx++) {
            moveX = posX - work->anchors[anchorIdx].posX;
            if (moveX < 0) {
                magX = -moveX;
            } else {
                magX = moveX;
            }
            moveX = magX;
            yMove = py - work->anchors[anchorIdx].posY;
            if (yMove < 0) {
                magY = -yMove;
            } else {
                magY = yMove;
            }
            yMove = magY;
            dz = positionZ - work->anchors[anchorIdx].posZ;
            if (dz < 0) {
                magZ = -dz;
            } else {
                magZ = dz;
            }
            dz = magZ;
            moveX = moveX + yMove + dz;
            if (moveX < work->moveX) {
                if (work->moveX < work->minMoveX) {
                    work->minMoveX = work->moveX;
                    work->prevAnchorIndex = work->anchorIndex;
                }
                work->moveX = moveX;
                work->anchorIndex = anchorIdx;
            }
        }
        anchorIdx = particles[partIdx].anchorIndex;
        work->age = particles[partIdx].age & 0xF;
        work->colorCmd = particles[partIdx].colorWord | 0x2E000000;
        if (g_BattleIsPaused != 0) {
            dz = 0;
            yMove = dz;
            moveX = yMove;
        } else {
            moveX = work->anchors[work->anchorIndex].stepX / anchorIdx + (work->anchors[work->prevAnchorIndex].stepX >> 1) / anchorIdx;
            yMove = work->anchors[work->anchorIndex].stepY / anchorIdx + (work->anchors[work->prevAnchorIndex].stepY >> 1) / anchorIdx;
            dz = work->anchors[work->anchorIndex].stepZ / anchorIdx + (work->anchors[work->prevAnchorIndex].stepZ >> 1) / anchorIdx;
            (particles[partIdx].age)++;
            if (particles[partIdx].age >= particles[partIdx].lifetime) {
                if ((particles[partIdx].age & 0xF) == 15) {
                    particles[partIdx].age = 0;
                } else {
                    particles[partIdx].lifetime += (short)(15 - (particles[partIdx].age & 0xF));
                }
            }
            if (particles[partIdx].anchorIndex > 5) {
                (particles[partIdx].anchorIndex)--;
            }
            particles[partIdx].scale += (short)(particles[partIdx].scale >> 5);
            if (particles[partIdx].toggle != 0) {
                particles[partIdx].brightness -= particles[partIdx].brightnessRate;
                particles[partIdx].brightnessLevel += particles[partIdx].brightnessRate;
                if (particles[partIdx].brightness < 0) {
                    particles[partIdx].brightness = 0;
                    particles[partIdx].toggle ^= 1;
                }
            } else {
                particles[partIdx].brightness += particles[partIdx].brightnessRate;
                particles[partIdx].brightnessLevel -= particles[partIdx].brightnessRate;
                if (particles[partIdx].brightnessLevel < 0) {
                    particles[partIdx].brightnessLevel = 0;
                    particles[partIdx].toggle ^= 1;
                }
            }
        }
        work->scaleCurrent = particles[partIdx].scale;
        work->scalePrev = work->scaleCurrent;
        work->scalePrev2 = work->scalePrev;
        particles[partIdx].posX = posX + moveX;
        work->posX = particles[partIdx].posX;
        particles[partIdx].posY = py + yMove;
        work->posY = particles[partIdx].posY;
        particles[partIdx].posZ = positionZ + dz;
        work->posZ = particles[partIdx].posZ;
        TransformVectorToInt32(&work->combinedMatrix, &work->posX, &work->rotX);
        work->rotX += work->combinedMatrix.t[0];
        work->rotY += work->combinedMatrix.t[1];
        work->rotZ += work->combinedMatrix.t[2];
        SetRotMatrix(&work->scalePrev2);
        SetTransMatrix(&work->transX);
        g_BattleOverlayDrawListHead = BattleFx_SubmitSpriteDraw(&work->spriteRecord, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleOverlayDrawListHead);
    }
}

/*
 * When unpaused allocates a mode-two ring record and sets g_BattleSummonHadesTimerState bit 31 at counter one; at
 * counter two creates BattleFx_SummonSpawnHadesPerTarget actor-mask callbacks and retires the slot, then increments its
 * counter.
 */
// FUNCTION: FF7 0x004bde58
void __cdecl BattleFx_SummonHadesDelayedPerTargetSpawnTask(void)
{
    BattleTaskSlot *task;

    if (g_BattleIsPaused != 0) {
        return;
    }
    task = BATTLE_CURRENT_TASK_SLOT;
    if (task->frameCounter == 1) {
        Battle_AllocSceneMessage(2);
        (g_BattleSummonHadesTimerState.timer) |= 0x80000000;
    }
    if (task->frameCounter == 2) {
        Battle_CreateBitPatternCallbackTask((g_BattleSummonHadesTargetState.actorMask), g_BattleSummonHadesCasterActor, 2, BattleFx_SummonSpawnHadesPerTarget);
        task->ownerSlot = BATTLE_TASK_FREE;
    }
    (task->frameCounter)++;
}

/*
 * Allocates BattleFx_SummonHadesPaletteCyclingModelEmitterTask, fills its position from the actor
 * bone selected by g_BattleActorRecords[0].targetBone, and stores the actor word
 * g_BattleActorRecords[0].radius plus 0x100 capped above at 0x76C in slot +0x14.
 */
// FUNCTION: FF7 0x004bdeeb
void __cdecl BattleFx_SummonSpawnHadesPerTarget(int actor)
{
    int value;
    int effect;

    effect = (int)BATTLE_NEW_TASK_SLOT(BattleFx_SummonHadesPaletteCyclingModelEmitterTask);
    Battle_GetBoneWorldPos(actor, g_BattleActorRecords[actor].targetBone, (short *)(effect + 4));
    value = g_BattleActorRecords[actor].radius + 0x100;
    if (value > 1900) {
        value = 0x76C;
    }
    ((BattleFxPaletteCycleEmitter *)effect)->jitterRange = value;
}

/*
 * When unpaused at counters divisible by eleven allocates BattleFx_SummonHadesPaletteCyclingModelTask with eight-byte position
 * copy and Y jitter from the parent +0x14 modulus without a zero guard, random angle, random +0x12
 * forty through 139 and fixed control shorts. Retires at counter forty-four or above after that
 * emission check, then advances its counter.
 */
// FUNCTION: FF7 0x004bdf67
void __cdecl BattleFx_SummonHadesPaletteCyclingModelEmitterTask(void)
{
    BattleFxPaletteCycleEmitter *emitter;
    BattleFxHadesPaletteCycleSlot *modelTask;

    if (g_BattleIsPaused != 0) {
        return;
    }
    emitter = (BattleFxPaletteCycleEmitter *)BATTLE_CURRENT_TASK_SLOT;
    if (emitter->frameCount % 11 == 0) {
        modelTask = (BattleFxHadesPaletteCycleSlot *)BATTLE_NEW_TASK_SLOT(BattleFx_SummonHadesPaletteCyclingModelTask);
        *(Int64Pair *)((char *)modelTask + 4) = *(Int64Pair *)((char *)emitter + 4);
        modelTask->drift += (short)(rand() % emitter->jitterRange - (emitter->jitterRange >> 1));
        modelTask->phase = rand() % 4096;
        modelTask->lifetime = rand() % 100 + 40;
        modelTask->driftRange = 3604;
        modelTask->driftStep = modelTask->driftRange / 20;
        modelTask->colorIndex = 0;
        modelTask->cycleLength = 5;
    }
    if (emitter->frameCount >= 44) {
        emitter->ownerSlot = BATTLE_TASK_FREE;
    }
    (emitter->frameCount)++;
}

/*
 * Builds a Y-rotated uniformly scaled camera transform and cycles four palette entries before age
 * 22 using the task duration. Thereafter fixes the palette phase at 22 modulo duration, shades one
 * palette color, clears the other and passes an age-based blend to
 * BattleFx_SummonHadesDrawPsxMeshGouraud. Rendering and retirement at 28 precede the pause return;
 * unpaused calls advance palette at cycle end, angle, scale and age.
 */
// FUNCTION: FF7 0x004be08c
void __cdecl BattleFx_SummonHadesPaletteCyclingModelTask(void)
{
#pragma pack(push, 1)
    /* Locals by stack slot: see FRAME UNION in lib/codegen.h. */
    union {
        unsigned char storage[80];
        PsxMatrix transform;
        struct { unsigned char pad_to_20[0x20]; BattleFxHadesPaletteRecord *paletteRec; };
        struct { unsigned char pad_to_24[0x24]; int nextColorIndex; };
        struct { unsigned char pad_to_28[0x28]; BattleFxHadesRingState *gouraudState; };
        struct { unsigned char pad_to_2C[0x2C]; int colorIndex; };
        struct { unsigned char pad_to_30[0x30]; int cyclePhase; };
        struct { unsigned char pad_to_34[0x34]; SVECTOR angleX; };
        struct { unsigned char pad_to_3C[0x3C]; VECTOR scaleX; };
        struct { unsigned char pad_to_4C[0x4C]; int blend; };
    } frame;
#pragma pack(pop)

    frame.paletteRec = (BattleFxHadesPaletteRecord *)BATTLE_CURRENT_TASK_SLOT;
    frame.angleX.vx = 0;
    frame.angleX.vy = frame.paletteRec->angleY;
    frame.angleX.vz = 0;
    RotMatrixXYZ(&frame.angleX, &frame.transform);
    frame.transform.t[0] = frame.paletteRec->posX;
    frame.transform.t[1] = frame.paletteRec->posY;
    frame.transform.t[2] = frame.paletteRec->posZ;
    frame.scaleX.vz = frame.paletteRec->scale;
    frame.scaleX.vy = frame.scaleX.vz;
    frame.scaleX.vx = frame.scaleX.vy;
    ScaleMatrix(&frame.transform, &frame.scaleX);
    MultiplyMatrix((void *)g_BattleCameraTransform.matrix, &frame.transform, &frame.transform);
    SetRotMatrix(&frame.transform);
    SetTransMatrix(&frame.transform);
    RefreshGlobalTransformState();
    frame.gouraudState = (BattleFxHadesRingState *)Gfx_GetPsxScratchpadPtr(0);
    frame.gouraudState->meshData = (int)&g_BattleSummonHadesPolyCount;
    frame.gouraudState->drawList = g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED;
    frame.gouraudState->shift = 0xC;
    frame.gouraudState->primPtr = Gfx_GetPsxPacketScratchPtr();
    if (frame.paletteRec->frameCount < 22) {
        frame.cyclePhase = frame.paletteRec->frameCount % frame.paletteRec->cycleLength;
        frame.colorIndex = frame.paletteRec->colorIndex;
        frame.nextColorIndex = frame.colorIndex + 1;
        if (frame.nextColorIndex >= 4) {
            frame.nextColorIndex = 0;
        }
        frame.blend = 0x1000 / frame.paletteRec->cycleLength * frame.cyclePhase;
        frame.gouraudState->baseColor = g_BattleSummonHadesColorBlob3[frame.colorIndex];
        frame.gouraudState->nextColor = g_BattleSummonHadesColorBlob3[frame.nextColorIndex];
        if (frame.cyclePhase == frame.paletteRec->cycleLength - 1 && g_BattleIsPaused == 0) {
            (frame.paletteRec->colorIndex)++;
            if (frame.paletteRec->colorIndex >= 4) {
                frame.paletteRec->colorIndex = 0;
            }
        }
    } else {
        frame.cyclePhase = 22 % frame.paletteRec->cycleLength;
        frame.colorIndex = frame.paletteRec->colorIndex;
        frame.nextColorIndex = frame.colorIndex + 1;
        if (frame.nextColorIndex >= 4) {
            frame.nextColorIndex = 0;
        }
        frame.blend = 0x1000 / frame.paletteRec->cycleLength * frame.cyclePhase;
        frame.gouraudState->baseColor = g_BattleSummonHadesColorBlob3[frame.colorIndex];
        frame.gouraudState->nextColor = g_BattleSummonHadesColorBlob3[frame.nextColorIndex];
        SetDrawColorRGB(frame.gouraudState->colorR, frame.gouraudState->colorG, frame.gouraudState->colorB);
        Gfx_ShadePsxVertexColor((CVECTOR *)&frame.gouraudState->baseColor, frame.blend, (CVECTOR *)&frame.gouraudState->baseColor);
        frame.gouraudState->colorB = 0;
        frame.gouraudState->colorG = 0;
        frame.gouraudState->colorR = 0;
        frame.blend = (frame.paletteRec->frameCount - 0x16) * 682;
    }
    g_BattleOverlayDrawListHead = BattleFx_SummonHadesDrawPsxMeshGouraud(frame.gouraudState, frame.blend);
    if (frame.paletteRec->frameCount >= 28) {
        frame.paletteRec->ownerSlot = BATTLE_TASK_FREE;
    }
    if (g_BattleIsPaused != 0) {
        return;
    }
    frame.paletteRec->angleY += frame.paletteRec->angleYStep;
    frame.paletteRec->scale += frame.paletteRec->scaleStep;
    (frame.paletteRec->frameCount)++;
}

/*
 * Locates the data-relative header, stores its unshifted high-word mask in object->highWord, skips
 * twelve bytes and calls BattleFx_SummonHadesDrawPsxGouraudQuads, then returns object->primPtr.
 */
// FUNCTION: FF7 0x004be3a3
int __cdecl BattleFx_SummonHadesDrawPsxMeshGouraud(BattleFxHadesRingState *object, int shade)
{
    int dataBase;
    int quadList;

    dataBase = object->meshData + 4;
    quadList = dataBase + *(int *)object->meshData;
    object->highWord = *(int *)quadList & 0xFFFF0000;
    quadList += 0xC;
    quadList = BattleFx_SummonHadesDrawPsxGouraudQuads(object, dataBase, quadList, shade);
    return object->primPtr;
}

/*
 * Visits counted 24-byte quad records and copies four indexed eight-byte vertices into draw
 * scratch. Projects the first three and accepts any nonzero front-facing result, then projects the
 * fourth and shades nonzero vertex color bytes from two scratch colors using shade; zero bytes
 * become black. Reuses the primitive packet through opcode 0x3A, saves its pointer and returns the
 * next descriptor.
 */
// FUNCTION: FF7 0x004be3ff
int __cdecl BattleFx_SummonHadesDrawPsxGouraudQuads(BattleFxHadesRingState *state, int vertexBase, int quadList, int shade)
{
    BattleFxHadesGouraudQuadRecord *quad;
    int val;
    BattleFxHadesGouraudQuadPrim *prim;
    int quadIndex;
    int colorByte;
    int intensity;
    int numQuads;

    numQuads = *(int *)quadList;
    val = 0xE - state->shift;
    quad = (BattleFxHadesGouraudQuadRecord *)(quadList + 4);
    prim = (BattleFxHadesGouraudQuadPrim *)state->primPtr;
    for (quadIndex = 0; quadIndex < numQuads; quadIndex++, quad++) {
        state->rimAPair = *(Int64Pair *)((char *)vertexBase + quad->vertex0Offset);
        state->rimBPair = *(Int64Pair *)((char *)vertexBase + quad->vertex1Offset);
        state->centerPair = *(Int64Pair *)((char *)vertexBase + quad->vertex2Offset);
        state->vertex3Pair = *(Int64Pair *)((char *)vertexBase + quad->vertex3Offset);
        StoreDeferredDrawArgs(&state->rimAX, &state->rimBX, &state->centerX);
        ApplyDeferredDrawArgs();
        Gfx_PsxStoreFrontFacing(&state->facing);
        if (state->facing != 0) {
            SetPendingResourceHandle(&state->vertex3Slot);
            ApplyPendingResourceHandle();
            Gfx_ReadTransformOrderingDepth2(&state->orderingDepth);
            colorByte = quad->vertex0Color & 0xFF;
            if (colorByte != 0) {
                intensity = 0x1000 - (colorByte << 5);
                SetDrawColorRGB(0, 0, 0);
                Gfx_ShadePsxVertexColor(&state->baseColorVec, intensity, &state->tempColor);
                SetDrawColorRGB(state->colorR, state->colorG, state->colorB);
                Gfx_ShadePsxVertexColor(&state->tempColor, shade, &prim->color0Vec);
            } else {
                prim->color0 = 0;
            }
            colorByte = quad->vertex1Color & 0xFF;
            if (colorByte != 0) {
                intensity = 0x1000 - (colorByte << 5);
                SetDrawColorRGB(0, 0, 0);
                Gfx_ShadePsxVertexColor(&state->baseColorVec, intensity, &state->tempColor);
                SetDrawColorRGB(state->colorR, state->colorG, state->colorB);
                Gfx_ShadePsxVertexColor(&state->tempColor, shade, &prim->color1Vec);
            } else {
                prim->color1 = 0;
            }
            colorByte = quad->vertex2Color & 0xFF;
            if (colorByte != 0) {
                intensity = 0x1000 - (colorByte << 5);
                SetDrawColorRGB(0, 0, 0);
                Gfx_ShadePsxVertexColor(&state->baseColorVec, intensity, &state->tempColor);
                SetDrawColorRGB(state->colorR, state->colorG, state->colorB);
                Gfx_ShadePsxVertexColor(&state->tempColor, shade, &prim->color2Vec);
            } else {
                prim->color2 = 0;
            }
            colorByte = quad->vertex3Color & 0xFF;
            if (colorByte != 0) {
                intensity = 0x1000 - (colorByte << 5);
                SetDrawColorRGB(0, 0, 0);
                Gfx_ShadePsxVertexColor(&state->baseColorVec, intensity, &state->tempColor);
                SetDrawColorRGB(state->colorR, state->colorG, state->colorB);
                Gfx_ShadePsxVertexColor(&state->tempColor, shade, &prim->color3Vec);
            } else {
                prim->color3 = 0;
            }
            prim->tagWord = prim->tagWord & 0xFFFFFF | 0x8000000;
            prim->code = 0x3A;
            Gfx_DrawPsxPrimitive(prim);
        }
    }
    state->primPtr = (int)prim;
    return (int)quad;
}

/*
 * Creates each target's typed record (the hit) on a delay. Returns at once while g_BattleIsPaused
 * is set; otherwise, on frame 0x2A exactly, it walks bits 0 through 9 of
 * g_BattleSummonHadesTargetState.actorMask, calls Battle_PostActorHitOrHurtMessage(bit) for each set bit and retires
 * the task. The frame counter advances on every unpaused call.
 */
// FUNCTION: FF7 0x004be80c
void __cdecl BattleFx_SummonHadesTargetRecordSpawnTimeline(void)
{
    int bitIdx;
    BattleTaskSlot *task;

    if (g_BattleIsPaused != 0) {
        return;
    }
    task = BATTLE_CURRENT_TASK_SLOT;
    if (task->frameCounter == 42) {
        for (bitIdx = 0; bitIdx < 0xA; bitIdx++) {
            if (((g_BattleSummonHadesTargetState.actorMask) & 1 << bitIdx) != 0) {
                Battle_PostActorHitOrHurtMessage(bitIdx);
            }
        }
        task->ownerSlot = BATTLE_TASK_FREE;
    }
    (task->frameCounter)++;
}
} /* extern "C" */
