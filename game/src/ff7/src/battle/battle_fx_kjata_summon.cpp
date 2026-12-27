// src/ff7/src/battle/battle_fx_kjata_summon.cpp
/* Summon [8]: Kjata (Japanese: クジャタ Kujata, dev tag: "SUMMON/KUJATA") */
// Original: unknown (no retail __FILE__ path names this TU)
// Contents: Runs the Kjata summon sequence: camera script decoding with easing, the timeline,
//   branching trail and triangle rendering, colour fades, black model flashes, ring-grid waves and
//   fragment sprites. Together they drive the whole summon effect.

/* C++ TU (retail .cpp); extern "C" keeps C symbol linkage. */
#include "lib/enums/sound.h"
#include "ff7/api/battle.h"
#include "ff7/battle_tasks.h"
#include "lib/api/graphics.h"
#include "ff7/api/menu.h"

#include "ff7/types/battle.h"
#include "lib/types/graphics.h"
#include "lib/types/polygon.h"
#include "ff7/camera_script.h"
#include <stdlib.h>
#include <string.h>
#include "lib/api/sound.h"
#include "ff7/types/battle_summon.h"
#include "ff7/enums/battle.h"
#include "lib/codegen.h"
#include "lib/enums/graphics.h"
extern "C" {
struct GfxPsxSpriteQuadState;
struct BattleFxModelDraw;


// clang-format off
// GLOBAL: FF7 0x00857ca0
unsigned char g_BattleFxKjataSummonSfxGroups[64] EXE_DATA;
// GLOBAL: FF7 0x00857ce0
int g_BattleSummonKjataResourceTable = 0x00857CA0;
// clang-format on
int g_BattleSummonKjataResourceTableHeadPtr[1] = {
    (int)&g_BattleFxKjataSummonSfxGroups[0x10]};
int g_BattleSummonKjataResourceTableDataTail[3] = {
    (int)&g_BattleFxKjataSummonSfxGroups[0x20], (int)&g_BattleFxKjataSummonSfxGroups[0x30], 0x0};
// clang-format off
// GLOBAL: FF7 0x00857cf8
struct BattleSummonKjataVertexData1 g_BattleSummonKjataVertexData1 EXE_DATA;
// clang-format on
// GLOBAL: FF7 0x00859320
unsigned char g_BattleSummonKjataVertexData2[5668] EXE_DATA;
// GLOBAL: FF7 0x0085a948
unsigned char g_BattleSummonKjataNormalData1[2240] EXE_DATA;
// GLOBAL: FF7 0x0085b208
unsigned char g_BattleSummonKjataNormalData2[2240] EXE_DATA;
// GLOBAL: FF7 0x0085bac8
unsigned char g_BattleSummonKjataAnimationBlob[127168] EXE_DATA;
// GLOBAL: FF7 0x0087ab88
unsigned int g_BattleSummonKjataResourceDefs[155] EXE_DATA = {0, (unsigned int)"BOMB_1.RSD", 0x00000000, 0x00000000, 0x00000000, 0, (unsigned int)"FIRE_1.RSD", 0x00000000, 0x00000000, 0x00000000, 0, (unsigned int)"FIRE_2.RSD", 0x00000000, 0x00000000, 0x00000000, 0, (unsigned int)"FLASH_1.RSD", 0x00000000, 0x00000000, 0x00000000, 0, (unsigned int)"LINE_1.RSD", 0x00000000, 0x00000000, 0x00000000, 0, (unsigned int)"LINE_2.RSD", 0x00000000, 0x00000000, 0x00000000, 0, (unsigned int)"SONIC_1.RSD", 0x00000000, 0x00000000, 0x00000000, 0, (unsigned int)"KUJATA00.TIM", (unsigned int)"EXP1.SPT", 0x00000000, 0x00000000, 0, (unsigned int)"KUJATA01.TIM", (unsigned int)"EXP10.SPT", 0x00000000, 0x00000000, 0, (unsigned int)"KUJATA01.TIM", (unsigned int)"EXP11.SPT", 0x00000000, 0x00000000, 0, (unsigned int)"KUJATA01.TIM", (unsigned int)"EXP12.SPT", 0x00000000, 0x00000000, 0, (unsigned int)"KUJATA01.TIM", (unsigned int)"EXP13.SPT", 0x00000000, 0x00000000, 0, (unsigned int)"KUJATA01.TIM", (unsigned int)"EXP14.SPT", 0x00000000, 0x00000000, 0, (unsigned int)"KUJATA01.TIM", (unsigned int)"EXP15.SPT", 0x00000000, 0x00000000, 0, (unsigned int)"KUJATA01.TIM", (unsigned int)"EXP16.SPT", 0x00000000, 0x00000000, 0, (unsigned int)"KUJATA00.TIM", (unsigned int)"EXP2.SPT", 0x00000000, 0x00000000, 0, (unsigned int)"KUJATA00.TIM", (unsigned int)"EXP3.SPT", 0x00000000, 0x00000000, 0, (unsigned int)"KUJATA00.TIM", (unsigned int)"EXP4.SPT", 0x00000000, 0x00000000, 0, (unsigned int)"KUJATA00.TIM", (unsigned int)"EXP5.SPT", 0x00000000, 0x00000000, 0, (unsigned int)"KUJATA00.TIM", (unsigned int)"EXP6.SPT", 0x00000000, 0x00000000, 0, (unsigned int)"KUJATA00.TIM", (unsigned int)"EXP7.SPT", 0x00000000, 0x00000000, 0, (unsigned int)"KUJATA00.TIM", (unsigned int)"EXP8.SPT", 0x00000000, 0x00000000, 0, (unsigned int)"KUJATA01.TIM", (unsigned int)"EXP9.SPT", 0x00000000, 0x00000000, 0, 0x00000000, (unsigned int)"JO_C01.SPT", 0x00000000, 0x00000000, 0, (unsigned int)"ICE_1.TIM", 0x00000000, 0x00000000, 0x00000000, 0, (unsigned int)"ICE_1.TIM", 0x00000000, 0x00000000, 0x00000000, 0, (unsigned int)"ICE_1.TIM", 0x00000000, 0x00000000, 0x00000000, 0, (unsigned int)"ICE_1.TIM", 0x00000000, 0x00000000, 0x00000000, 0, (unsigned int)"KUJATA00.TIM", 0x00000000, 0x00000000, 0x00000000, 0, (unsigned int)"KUJATA00.TIM", 0x00000000, 0x00000000, 0x00000000, 0, (unsigned int)"KUJATA00.TIM", 0x00000000, 0x00000000, 0x00000000};
// GLOBAL: FF7 0x0087adf8
int g_BattleSummonKjataBoneIndices[16] EXE_DATA;
// GLOBAL: FF7 0x0087ae38
BattleFxKjataDraw g_BattleSummonKjataModelDataDescriptors EXE_DATA = {(int)&g_BattleSummonKjataVertexData1.triangleOffset, 0, {0}, 0, 0};
// clang-format off
// GLOBAL: FF7 0x0087ae48
int g_BattleSummonKjataScaleFixed12 = 4096;
// clang-format on
// GLOBAL: FF7 0x0087ae50
struct BattleSummonKjataOffsetVector g_BattleSummonKjataOffsetVector EXE_DATA;
// GLOBAL: FF7 0x0087ae70
unsigned char g_rawData_0087ae70[8] EXE_DATA;
// GLOBAL: FF7 0x0087ae78
int g_BattleSummonKjataOffscreenSlot = (-1);
// GLOBAL: FF7 0x0087ae80
unsigned char g_BattleSummonKjataCameraScript1[386] EXE_DATA;
// GLOBAL: FF7 0x0087b008
unsigned char g_BattleSummonKjataCameraScript2[392] EXE_DATA;
// clang-format off
// GLOBAL: FF7 0x0087b190
struct BattleSummonKjataSpriteRequest1 g_BattleSummonKjataSpriteRequest1 EXE_DATA;
// GLOBAL: FF7 0x0087b1a0
BattleSummonKjataColorEntry g_BattleSummonKjataColorTable[32] EXE_DATA;
// clang-format on
// g_BattleSummonKjataColorData is indexed by the code as an array (read by
// BattleFx_SummonKjataBuildTrailTriangleArrays). The span runs to the next named definition of the
// TU; the TU's pieces inside 0x87b2a0..0x87b2a8 are aliases.
// GLOBAL: FF7 0x0087b2a0
unsigned char g_BattleSummonKjataColorData[0x8] EXE_DATA;
// GLOBAL: FF7 0x0087b2a8
struct BattleSummonKjataModelDescriptorObject g_BattleSummonKjataModelDescriptor EXE_DATA;
// GLOBAL: FF7 0x0087b310
struct BattleSummonKjataSpriteRequest2 g_BattleSummonKjataSpriteRequest2 EXE_DATA;
unsigned char g_rawData_0087b324[4] = {0x20, 0x00, 0x00, 0x00};
// clang-format off
// GLOBAL: FF7 0x0087b328
struct BattleSummonKjataModelDrawRequest1 g_BattleSummonKjataModelDrawRequest1 EXE_DATA;
// clang-format on
// GLOBAL: FF7 0x0087b340
struct BattleSummonKjataSpriteRequest3 g_BattleSummonKjataSpriteRequest3 EXE_DATA;
unsigned char g_rawData_0087b364[4] = {0x20, 0x00, 0x00, 0x00};
// clang-format off
// GLOBAL: FF7 0x0087b368
int g_BattleSummonKjataScale1 = 4096;
// clang-format on
// GLOBAL: FF7 0x0087b370
unsigned char g_rawData_0087b370[24] EXE_DATA;
// clang-format off
// GLOBAL: FF7 0x0087b388
int g_BattleSummonKjataScale2 = 4096;
// clang-format on
// GLOBAL: FF7 0x0087b390
unsigned char g_rawData_0087b390[24] EXE_DATA;
// clang-format off
// GLOBAL: FF7 0x0087b3a8
int g_BattleSummonKjataScale3 = 4096;
// GLOBAL: FF7 0x0087b3b0
struct BattleFxKjataScaleFadeRequest g_BattleSummonKjataModelDrawRequest2 EXE_DATA;
#define g_BattleSummonKjataScalingModelDraw (((BattleSummonKjataModelDrawRequest2 *)&g_BattleSummonKjataModelDrawRequest2)->scalingModelDraw)
#define g_BattleSummonKjataScalingModelScale (((BattleSummonKjataModelDrawRequest2 *)&g_BattleSummonKjataModelDrawRequest2)->scalingModelScale)
unsigned char g_rawData_0087b3e4[4] = {0x20, 0x00, 0x00, 0x00};
// GLOBAL: FF7 0x0087b3e8
unsigned int g_BattleSummonKjataDrawHandleDescriptor[4] EXE_DATA = {(unsigned int)&g_BattleSummonKjataNormalData1, 0, 0, 0};
// GLOBAL: FF7 0x0087b3f8
unsigned char g_BattleSummonKjataEffectDescriptor[32] EXE_DATA;
// GLOBAL: FF7 0x0087b418
struct BattleSummonKjataTransform g_BattleSummonKjataTransformMatrix EXE_DATA;
// GLOBAL: FF7 0x0087b438
struct CVECTOR g_BattleSummonKjataColorValues[2] EXE_DATA;
// GLOBAL: FF7 0x0087b440
unsigned char g_rawData_0087b440[48] EXE_DATA;
// GLOBAL: FF7 0x0087b470
int g_BattleSummonKjataLightFactor = 0x00803000;
// GLOBAL: FF7 0x0087b474
int g_BattleSummonKjataLightIntensity = 128;
// GLOBAL: FF7 0x0087b478
unsigned char g_BattleSummonKjataInitialPosition[6] EXE_DATA;
// GLOBAL: FF7 0x00b49df0
unsigned char g_BattleSummonKjataBranchingTrailInitFlag = 0;
// GLOBAL: FF7 0x00b49df4
struct BattleFxKjataFragment *g_BattleSummonKjataFragment = 0;
// GLOBAL: FF7 0x00b49df8
struct BattleFxKjataWaveTargets *g_BattleSummonKjataWaveTargets = 0;
// GLOBAL: FF7 0x00b49dfc
char g_BattleSummonKjataTimelineInitFlag = 0;
// GLOBAL: FF7 0x00b49e00
int g_BattleSummonKjataSpawnAngle = 0;
// GLOBAL: FF7 0x00b49e04
struct Vec3sPacked *g_BattleSummonKjataState = 0;
// GLOBAL: FF7 0x00b49e08
BattleSummonKjataTrailNode g_BattleSummonKjataNodeData[150] = {0};
// GLOBAL: FF7 0x00b4a9c0
unsigned char g_BattleSummonKjataDescentInitFlag = 0;
// GLOBAL: FF7 0x00b4a9c4
struct BattleFxKjataTrailQuad *g_BattleSummonKjataTrailQuad = 0;
// GLOBAL: FF7 0x00b4a9c8
unsigned char g_BattleSummonKjataCameraFlag1 = 0;
// GLOBAL: FF7 0x00b4a9cc
struct BattleSummonKjataCameraData g_BattleSummonKjataCameraData = {0};
unsigned char g_bssPad_00b4a9d0[24] = {0};
// GLOBAL: FF7 0x00b4a9e8
struct BattleSpecialSnowstormScaleVector g_BattleSummonKjataScratchVec1 = {0};
// GLOBAL: FF7 0x00b4a9ec
struct BattleSpecialSnowstormScaleVector g_BattleSummonKjataScratchVec2 = {0};
// GLOBAL: FF7 0x00b4a9f0
unsigned char g_BattleSummonKjataCounterRotateInitFlag = 0;
// GLOBAL: FF7 0x00b4a9f4
unsigned char g_BattleSummonKjataScalingModelInitFlag = 0;
// GLOBAL: FF7 0x00b4a9f8
struct BattleFxKjataTrailRecord *g_BattleSummonKjataLoadedResIndex = 0;
// GLOBAL: FF7 0x00b4a9fc
int g_BattleSummonKjataWaveBank = 0;
// GLOBAL: FF7 0x00b4aa00
BattleFxKjataBlackGrowState *g_BattleSummonKjataDrawHandle = 0;
unsigned char g_bssPad_00b4aa04[4] = {0};
// GLOBAL: FF7 0x00b4aa08
struct BattleSpecialSnowstormScaleVector g_BattleSummonKjataCentroid = {0};
// GLOBAL: FF7 0x00b4aa0c
struct BattleSummonKjataUnusedState g_BattleSummonKjataUnused = {0};
// GLOBAL: FF7 0x00b4aa10
BattleFxKjataBlackGrowState *g_BattleSummonKjataSpinningScratch = 0;
// GLOBAL: FF7 0x00b4aa14
char g_BattleSummonKjataCameraFlag2 = 0;
// GLOBAL: FF7 0x00b4aa18
struct BattleFxTimelineState *g_BattleSummonKjataBeamScratch = 0;
// GLOBAL: FF7 0x00b4aa1c
struct BattleFxFragmentNormalScratch *g_BattleSummonKjataNormalScratch = 0;
// GLOBAL: FF7 0x00b4aa20
unsigned char g_BattleSummonKjataCameraFlag3 = 0;
unsigned char g_bssPad_00b4aa24[4] = {0};
// GLOBAL: FF7 0x00b4aa28
CameraScriptTrack KjataCameraFocus = {0};
unsigned char g_bssPad_00b4aa54[4] = {0};
// GLOBAL: FF7 0x00b4aa58
BattleSummonKjataParticleState *g_BattleSummonKjataParticleState = 0;
// GLOBAL: FF7 0x00b4aa5c
BattleFxKjataBlackGrowState *g_BattleSummonKjataTempVector = 0;
// GLOBAL: FF7 0x00b4aa60
unsigned char g_BattleSummonKjataCameraFlag5 = 0;
// GLOBAL: FF7 0x00b4aa64
int g_BattleSummonKjataActorIdx = 0;
// GLOBAL: FF7 0x00b4aa68
unsigned char g_BattleSummonKjataCameraFlag6 = 0;
unsigned char g_bssPad_00b4aa6c[4] = {0};
// GLOBAL: FF7 0x00b4aa70
SVECTOR g_BattleSummonKjataCameraTable = {0};
// GLOBAL: FF7 0x00b4aa78
char g_BattleSummonKjataCameraFlag7 = 0;
// GLOBAL: FF7 0x00b4aa7c
int g_BattleSummonKjataRotation = 0;
// GLOBAL: FF7 0x00b4aa80
struct BattleSummonKjataTrailRecord *g_BattleSummonKjataScratchVector = 0;
// GLOBAL: FF7 0x00b4aa84
CameraScriptTrack *KjataCameraTrack = 0;
// GLOBAL: FF7 0x00b4aa88
PsxMatrix g_BattleSummonKjataBillboardMatrix = {0};
unsigned char g_bssPad_00b4aaa8[4] = {0};
// GLOBAL: FF7 0x00b4aaac
BattleFxKjataScalingState *g_BattleSummonKjataTargetRef = 0;
// GLOBAL: FF7 0x00b4aab0
CameraScriptTrack *KjataCameraOther = 0;
// GLOBAL: FF7 0x00b4aab4
struct BattleFxKjataTrailState *g_BattleSummonKjataTargetActorIdx = 0;
// GLOBAL: FF7 0x00b4aab8
BattleFxKjataScalingState *g_BattleSummonKjataTimer = 0;
unsigned char g_bssPad_00b4aabc[4] = {0};
// GLOBAL: FF7 0x00b4aac0
BattleFxKjataTrailRecord g_BattleSummonKjataLoadedResTable[10] = {0};
// GLOBAL: FF7 0x00b4ab38
unsigned char g_BattleSummonKjataBlackModelInitFlag = 0;
// GLOBAL: FF7 0x00b4ab3c
int g_BattleSummonKjataCoord = 0;
// GLOBAL: FF7 0x00b4ab40
unsigned char g_BattleSummonKjataFragmentSpritesInitFlag = 0;
unsigned char g_bssPad_00b4ab44[4] = {0};
// GLOBAL: FF7 0x00b4ab48
struct BattleFxKjataHopTarget *g_BattleSummonKjataHopTarget = 0;
// GLOBAL: FF7 0x00b4ab4c
struct BattleFxPosition3s *g_BattleSummonKjataPosition = 0;
// GLOBAL: FF7 0x00b4ab50
unsigned char g_BattleSummonKjataTargetWaveInitFlag = 0;
// GLOBAL: FF7 0x00b4ab54
struct SVECTOR *g_BattleSummonKjataDeltaVector = 0;
// g_BattleSummonKjataParticleBuffer is indexed by the code as an array (read by
// BattleFx_SummonKjataClearParticleSpriteRecords). The span runs to the next named definition of
// the TU; the TU's pieces inside 0xb4ab58..0xb4b2d8 are aliases.
// GLOBAL: FF7 0x00b4ab58
struct BattleSummonKjataParticle g_BattleSummonKjataParticleBuffer[240] = {0};
// GLOBAL: FF7 0x00b4b2d8
CameraScriptTrack KjataCameraEye = {0};
// GLOBAL: FF7 0x00b4b304
struct BattleFxKjataEffectState *g_BattleSummonKjataEffectState = 0;
// GLOBAL: FF7 0x00b4b308
int g_BattleSummonKjataCounterRotateScale = 0;
unsigned char g_bssPad_00b4b30c[4] = {0};
// GLOBAL: FF7 0x00b4b310
PsxMatrix g_BattleSummonKjataLightMatrix = {0};
// GLOBAL: FF7 0x00b4b330
int g_BattleSummonKjataTrailNodeCount = 0;
// GLOBAL: FF7 0x00b4b334
int g_BattleSummonKjataParticleIndex = 0;
// GLOBAL: FF7 0x00b4b338
unsigned char g_BattleSummonKjataRingGridWaveInitFlag = 0;
// GLOBAL: FF7 0x00b4b33c
struct GfxTableCursor *g_BattleSummonKjataTableCursor = 0;
// GLOBAL: FF7 0x00b4b340
short g_BattleSummonKjataQuad[2] = {0};
unsigned char g_bssPad_00b4b344[4] = {0};
// GLOBAL: FF7 0x00b4b348
short g_BattleSummonKjataShort = 0;
unsigned char g_bssPad_00b4b34c[4] = {0};
// GLOBAL: FF7 0x00b4b350
BattleSummonKjataMatrixTail g_BattleSummonKjataData = {0};
unsigned char g_bssPad_00b4b360[4] = {0};
// GLOBAL: FF7 0x00b4b364
int g_BattleSummonKjataLoadedResTable2 = 0;
// clang-format on

#pragma function(memcpy)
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

// If the battle context exists and the Kjata resource handle is zero, initializes a default-
// duration record, builds SUMMON/KJATA, requests resource type 31 using the scene's model-table
// bank and registers its sound groups. The record lives in a block of stack locals.
// FUNCTION: FF7 0x004f97f0
void __cdecl BattleFx_SummonLoadResKjata(void)
{
    GfxModelTableBank *context;
    GfxResourceRequest requestBuffer;
    int kind;
    char pathSize[200];
    GfxResourceRequest *pReq;
    int defsPtr;

    if (g_pBattle3dScene != 0 && g_BattleSummonKjataTableCursor == 0) {
        kind = 0x1F;
        defsPtr = (int)&g_BattleSummonKjataResourceDefs;
        context = (GfxModelTableBank *)(g_pBattle3dScene->modelTableBank);
        pReq = &requestBuffer;
        Gfx_InitResourceRequest(pReq);
        pReq->groupTag = 0;
        // STRING: FF7 0x0087b700
        pReq->resourcePath = BattleFx_BuildResourcePath("SUMMON/KJATA", pathSize);
        Gfx_LoadModelTableIfAbsent(kind, defsPtr, pReq, &g_BattleSummonKjataTableCursor, context);
        SfxRegisterSoundGroups((struct SoundGroup **)&g_BattleSummonKjataResourceTable);
    }
}

#pragma intrinsic(memcpy)
// Restores the 0x1624-byte vertex data g_BattleSummonKjataVertexData1 from g_BattleSummonKjataVertexData2,
// clears three translation ints, three rotation shorts and seven shared state values, then loads
// the Kjata resources. Calls BattleFx_SummonBeginKjata with both arguments and returns zero.
// FUNCTION: FF7 0x004f9891
int __cdecl BattleFx_SummonEnterKjata(int targetMask, int actorIdx)
{
    memcpy((void *)&(g_BattleSummonKjataVertexData1.triangleOffset), (void *)&g_BattleSummonKjataVertexData2, 5668);
    g_BattleSummonKjataLightMatrix.t[2] = 0;
    g_BattleSummonKjataLightMatrix.t[1] = g_BattleSummonKjataLightMatrix.t[2];
    g_BattleSummonKjataLightMatrix.t[0] = g_BattleSummonKjataLightMatrix.t[1];
    g_BattleSummonKjataCameraTable.vz = 0;
    g_BattleSummonKjataCameraTable.vy = g_BattleSummonKjataCameraTable.vz;
    g_BattleSummonKjataCameraTable.vx = g_BattleSummonKjataCameraTable.vy;
    g_BattleSummonKjataTrailNodeCount = 0;
    g_BattleSummonKjataLoadedResIndex = 0;
    g_BattleSummonKjataParticleIndex = 0;
    g_BattleSummonKjataWaveBank = 0;
    g_BattleSummonKjataSpawnAngle = 0;
    BattleFx_SummonLoadResKjata();
    BattleFx_SummonBeginKjata(targetMask, actorIdx);
    return 0;
}
#pragma function(memcpy)

// Starts an effect for actor actorSlot: stores actorIndex into g_BattleSummonKjataActorIdx
// and fetches the actor mask centroid for it into a local short[3]; if its z is below
// the short at g_BattleActorRecords[actorSlot].posZ, g_BattleSummonKjataCameraTable.vy is set to 0x800. Builds
// the rotation matrix g_BattleSummonKjataLightMatrix from the angles in
// g_BattleSummonKjataCameraTable, stores the centroid z into its translation, points
// g_BattleSummonKjataRotation at g_BattleSummonKjataNormalData1 and
// g_BattleSummonKjataCoord at that + 0x8C0, then calls BattleFx_KjataSpawnCameraScript
// with either g_BattleSummonKjataCameraScript1 or g_BattleSummonKjataCameraScript2
// (chosen on rand() & 0x100), the matrix and actorSlot. Finally allocates a slot for
// BattleFx_SummonKjataTimelineTask and sets bit 3 of g_BattleStageHideFlags.
// FUNCTION: FF7 0x004f9937
void __cdecl BattleFx_SummonBeginKjata(int targetMask, int actorIdx)
{
    short centroid[3];

    Battle_GetActorMaskCentroid(g_BattleSummonKjataActorIdx = targetMask, centroid);
    if (centroid[2] < g_BattleActorRecords[actorIdx].posZ) {
        g_BattleSummonKjataCameraTable.vy = 2048;
    }
    RotMatrix(&g_BattleSummonKjataCameraTable, &g_BattleSummonKjataLightMatrix);
    g_BattleSummonKjataLightMatrix.t[2] = centroid[2];
    g_BattleSummonKjataRotation = ((int)&g_BattleSummonKjataNormalData1);
    g_BattleSummonKjataCoord = g_BattleSummonKjataRotation + 0x8C0;
    if ((rand() & 0x100) != 0) {
        BattleFx_KjataSpawnCameraScript(&g_BattleSummonKjataCameraScript1, (int)&g_BattleSummonKjataLightMatrix, actorIdx);
    } else {
        BattleFx_KjataSpawnCameraScript(&g_BattleSummonKjataCameraScript2, (int)&g_BattleSummonKjataLightMatrix, actorIdx);
    }
    Battle_AllocateResourceSlot(BattleFx_SummonKjataTimelineTask);
    g_BattleStageHideFlags |= 8;
}

// Allocates a task slot for BattleFx_KjataRunCameraScript and stores the script and matrix pointers
// as dwords in scriptData and matrixPtr, and the actor slot as a word in actorSlot.
// FUNCTION: FF7 0x004f9a0d
void __cdecl BattleFx_KjataSpawnCameraScript(void *script, int matrix, int actorSlot)
{
    BattleFxKjataCameraTask *entry;

    entry = (BattleFxKjataCameraTask *)BATTLE_NEW_TASK_SLOT(BattleFx_KjataRunCameraScript);
    entry->scriptData = (int)script;
    entry->matrixPtr = matrix;
    entry->actorSlot = actorSlot;
}

// Decodes the Kjata camera script into eye/focus tracks until both have nonzero durations,
// supporting holds, absolute positions, linear/accelerated motion, distance-preserving motion,
// eased interpolation, actor/bone attachment and output suppression. Unpaused calls initialize
// tracks, advance motion and decrement both durations; paused calls still write camera outputs.
// Matrix output rotates/translates absolute positions or adds actor/bone positions, while
// no-matrix output copies track positions directly. Unknown modes retire and return.
// FUNCTION: FF7 0x004f9a4d
void __cdecl BattleFx_KjataRunCameraScript(void)
{
    /* VC5 hash order fixes the slots: p=easing, q=wide vector, r=task,
       s=transform flags, t=track index, u/w=scratch vectors. v and x retain
       the original unused frame space (v is the easing-loop index in the
       nine-command dialect). The opcode i follows that space. */
    CameraScriptTask *taskPtr;
    int *wideVec;
    int eased;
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
            KjataCameraEye.frames = 0;
            KjataCameraFocus.frames = 0;
            KjataCameraEye.actor = -1;
            KjataCameraFocus.actor = -1;
            taskPtr->initialized = 1;
        }
        while (KjataCameraEye.frames == 0 || KjataCameraFocus.frames == 0) {
            opcode = *taskPtr->cursor++;
            if (opcode & SUMMON_CAMERA_OP_EYE) {
                KjataCameraTrack = &KjataCameraEye;
                KjataCameraOther = &KjataCameraFocus;
            } else {
                KjataCameraTrack = &KjataCameraFocus;
                KjataCameraOther = &KjataCameraEye;
            }
            KjataCameraTrack->mode = opcode & ~0xc0;
            switch (KjataCameraTrack->mode) {
            case SUMMON_CAMERA_WAIT:
                KjataCameraTrack->frames = BattleFx_KjataReadCameraScriptOperand(&taskPtr->cursor);
                break;
            case SUMMON_CAMERA_SET_POSITION:
                KjataCameraTrack->position.x = *taskPtr->cursor++;
                KjataCameraTrack->position.y = *taskPtr->cursor++;
                KjataCameraTrack->position.z = *taskPtr->cursor++;
                break;
            case SUMMON_CAMERA_MOVE_LINEAR:
                KjataCameraTrack->frames = BattleFx_KjataReadCameraScriptOperand(&taskPtr->cursor);
                KjataCameraTrack->velocity.x = (*taskPtr->cursor++ - KjataCameraTrack->position.x) / KjataCameraTrack->frames;
                KjataCameraTrack->velocity.y = (*taskPtr->cursor++ - KjataCameraTrack->position.y) / KjataCameraTrack->frames;
                KjataCameraTrack->velocity.z = (*taskPtr->cursor++ - KjataCameraTrack->position.z) / KjataCameraTrack->frames;
                break;
            case SUMMON_CAMERA_MOVE_ORBIT:
                vecA->x = KjataCameraOther->position.x - KjataCameraTrack->position.x;
                vecA->y = KjataCameraOther->position.y - KjataCameraTrack->position.y;
                vecA->z = KjataCameraOther->position.z - KjataCameraTrack->position.z;
                KjataCameraTrack->distance = SqrtToInt(vecA->x * vecA->x + vecA->y * vecA->y + vecA->z * vecA->z);
                KjataCameraTrack->base = KjataCameraTrack->position;
                KjataCameraTrack->frames = BattleFx_KjataReadCameraScriptOperand(&taskPtr->cursor);
                vecA->x = *taskPtr->cursor++;
                vecA->y = *taskPtr->cursor++;
                vecA->z = *taskPtr->cursor++;
                KjataCameraTrack->velocity.x = (vecA->x - KjataCameraTrack->position.x) / KjataCameraTrack->frames;
                KjataCameraTrack->velocity.y = (vecA->y - KjataCameraTrack->position.y) / KjataCameraTrack->frames;
                KjataCameraTrack->velocity.z = (vecA->z - KjataCameraTrack->position.z) / KjataCameraTrack->frames;
                switch (KjataCameraOther->mode) {
                case SUMMON_CAMERA_MOVE_LINEAR:
                    vecB->x = KjataCameraOther->position.x + KjataCameraOther->velocity.x * KjataCameraOther->frames;
                    vecB->y = KjataCameraOther->position.y + KjataCameraOther->velocity.y * KjataCameraOther->frames;
                    vecB->z = KjataCameraOther->position.z + KjataCameraOther->velocity.z * KjataCameraOther->frames;
                    break;
                default:
                    vecB->x = KjataCameraOther->position.x;
                    vecB->y = KjataCameraOther->position.y;
                    vecB->z = KjataCameraOther->position.z;
                    break;
                }
                vecA->x -= vecB->x;
                vecA->y -= vecB->y;
                vecA->z -= vecB->z;
                KjataCameraTrack->delta = (SqrtToInt(vecA->x * vecA->x + vecA->y * vecA->y + vecA->z * vecA->z) - KjataCameraTrack->distance) / KjataCameraTrack->frames;
                break;
            case SUMMON_CAMERA_MOVE_ACCEL:
                KjataCameraTrack->frames = BattleFx_KjataReadCameraScriptOperand(&taskPtr->cursor);
                vecA->x = *taskPtr->cursor++ - KjataCameraTrack->position.x;
                vecA->y = *taskPtr->cursor++ - KjataCameraTrack->position.y;
                vecA->z = *taskPtr->cursor++ - KjataCameraTrack->position.z;
                KjataCameraTrack->base.x = ((vecA->x - KjataCameraTrack->velocity.x * KjataCameraTrack->frames) * 2) / (KjataCameraTrack->frames * KjataCameraTrack->frames);
                KjataCameraTrack->base.y = ((vecA->y - KjataCameraTrack->velocity.y * KjataCameraTrack->frames) * 2) / (KjataCameraTrack->frames * KjataCameraTrack->frames);
                KjataCameraTrack->base.z = ((vecA->z - KjataCameraTrack->velocity.z * KjataCameraTrack->frames) * 2) / (KjataCameraTrack->frames * KjataCameraTrack->frames);
                break;
            case SUMMON_CAMERA_MOVE_EASED:
                KjataCameraTrack->frames = BattleFx_KjataReadCameraScriptOperand(&taskPtr->cursor);
                KjataCameraTrack->easing = *taskPtr->cursor++;
                KjataCameraTrack->distance = 0;
                KjataCameraTrack->delta = 0x1000 / KjataCameraTrack->frames;
                KjataCameraTrack->base.x = KjataCameraTrack->position.x;
                KjataCameraTrack->base.y = KjataCameraTrack->position.y;
                KjataCameraTrack->base.z = KjataCameraTrack->position.z;
                KjataCameraTrack->velocity.x = *taskPtr->cursor++ - KjataCameraTrack->position.x;
                KjataCameraTrack->velocity.y = *taskPtr->cursor++ - KjataCameraTrack->position.y;
                KjataCameraTrack->velocity.z = *taskPtr->cursor++ - KjataCameraTrack->position.z;
                break;
            case SUMMON_CAMERA_ATTACH_BONE:
                if ((KjataCameraTrack->actor = *taskPtr->cursor++) == 0)
                    KjataCameraTrack->actor = taskPtr->actor;
                KjataCameraTrack->bone = *taskPtr->cursor++;
                break;
            case SUMMON_CAMERA_DETACH:
                KjataCameraTrack->actor = -1;
                break;
            case SUMMON_CAMERA_WAIT_NO_WRITEBACK:
                KjataCameraTrack->frames = BattleFx_KjataReadCameraScriptOperand(&taskPtr->cursor);
                break;
            case SUMMON_CAMERA_SET_SCRIPT_VALUE:
                g_BattleCameraScriptValue = *taskPtr->cursor++;
                break;
            default:
                taskPtr->active = -1;
                return;
            }
        }
        KjataCameraTrack = &KjataCameraEye;
        KjataCameraOther = &KjataCameraFocus;
        for (trackIndex = 0; trackIndex < 2; trackIndex++) {
            switch (KjataCameraTrack->mode) {
            case SUMMON_CAMERA_WAIT:
                break;
            case SUMMON_CAMERA_MOVE_ACCEL:
                KjataCameraTrack->velocity.x += KjataCameraTrack->base.x;
                KjataCameraTrack->velocity.y += KjataCameraTrack->base.y;
                KjataCameraTrack->velocity.z += KjataCameraTrack->base.z;
            case SUMMON_CAMERA_MOVE_LINEAR:
                KjataCameraTrack->position.x += KjataCameraTrack->velocity.x;
                KjataCameraTrack->position.y += KjataCameraTrack->velocity.y;
                KjataCameraTrack->position.z += KjataCameraTrack->velocity.z;
                break;
            case SUMMON_CAMERA_MOVE_ORBIT:
                KjataCameraTrack->base.x += KjataCameraTrack->velocity.x;
                KjataCameraTrack->base.y += KjataCameraTrack->velocity.y;
                KjataCameraTrack->base.z += KjataCameraTrack->velocity.z;
                KjataCameraTrack->distance += KjataCameraTrack->delta;
                wideVec[0] = KjataCameraOther->position.x - KjataCameraTrack->base.x;
                wideVec[1] = KjataCameraOther->position.y - KjataCameraTrack->base.y;
                wideVec[2] = KjataCameraOther->position.z - KjataCameraTrack->base.z;
                VectorNormalToSVector(wideVec, (short *)vecA);
                KjataCameraTrack->position.x = KjataCameraOther->position.x - ((vecA->x * KjataCameraTrack->distance) >> 12);
                KjataCameraTrack->position.y = KjataCameraOther->position.y - ((vecA->y * KjataCameraTrack->distance) >> 12);
                KjataCameraTrack->position.z = KjataCameraOther->position.z - ((vecA->z * KjataCameraTrack->distance) >> 12);
                break;
            case SUMMON_CAMERA_MOVE_EASED:
                KjataCameraTrack->distance += KjataCameraTrack->delta;
                eased = KjataCameraTrack->distance;
                eased = BattleFx_KjataApplyCameraEasing(eased, KjataCameraTrack->easing);
                KjataCameraTrack->position.x = KjataCameraTrack->base.x + ((KjataCameraTrack->velocity.x * eased) >> 12);
                KjataCameraTrack->position.y = KjataCameraTrack->base.y + ((KjataCameraTrack->velocity.y * eased) >> 12);
                KjataCameraTrack->position.z = KjataCameraTrack->base.z + ((KjataCameraTrack->velocity.z * eased) >> 12);
                break;
            }
            KjataCameraTrack->frames--;
            KjataCameraTrack = &KjataCameraFocus;
            KjataCameraOther = &KjataCameraEye;
        }
    }
    if (taskPtr->matrix) {
        if (KjataCameraEye.mode != 9) {
            SetRotMatrix((void *)taskPtr->matrix);
            SetTransMatrix((void *)taskPtr->matrix);
            if (KjataCameraEye.actor == -1) {
                RotTransPoint(&KjataCameraEye.position, wideVec, &bits);
                g_BattleCameraPosition.cameraPosX = wideVec[0];
                g_BattleCameraPosition.cameraPosY = wideVec[1];
                g_BattleCameraPosZ = wideVec[2];
            } else {
                RotateSVectorByInstalledMatrix(&KjataCameraEye.position, wideVec);
                if (KjataCameraEye.bone != -1) {
                    Battle_GetBoneWorldPos(KjataCameraEye.actor, KjataCameraEye.bone, (short *)vecA);
                } else {
                    vecA->x = g_BattleActorRecords[KjataCameraEye.actor].posX;
                    vecA->y = g_BattleActorRecords[KjataCameraEye.actor].posY;
                    vecA->z = g_BattleActorRecords[KjataCameraEye.actor].posZ;
                }
                g_BattleCameraPosition.cameraPosX = wideVec[0] + vecA->x;
                g_BattleCameraPosition.cameraPosY = wideVec[1] + vecA->y;
                g_BattleCameraPosZ = wideVec[2] + vecA->z;
                SetRotMatrix((void *)taskPtr->matrix);
                SetTransMatrix((void *)taskPtr->matrix);
            }
        }
        if (KjataCameraFocus.mode != 9) {
            if (KjataCameraFocus.actor == -1) {
                RotTransPoint(&KjataCameraFocus.position, wideVec, &bits);
                g_BattleCameraFocalPoint.focalPointX = wideVec[0];
                g_BattleCameraFocalPoint.focalPointY = wideVec[1];
                g_BattleCameraFocusZ = wideVec[2];
            } else {
                RotateSVectorByInstalledMatrix(&KjataCameraFocus.position, wideVec);
                if (KjataCameraFocus.bone != -1) {
                    Battle_GetBoneWorldPos(KjataCameraFocus.actor, KjataCameraFocus.bone, (short *)vecA);
                } else {
                    vecA->x = g_BattleActorRecords[KjataCameraFocus.actor].posX;
                    vecA->y = g_BattleActorRecords[KjataCameraFocus.actor].posY;
                    vecA->z = g_BattleActorRecords[KjataCameraFocus.actor].posZ;
                }
                g_BattleCameraFocalPoint.focalPointX = wideVec[0] + vecA->x;
                g_BattleCameraFocalPoint.focalPointY = wideVec[1] + vecA->y;
                g_BattleCameraFocusZ = wideVec[2] + vecA->z;
            }
        }
    } else {
        if (KjataCameraEye.mode != 9) {
            *(int *)&g_BattleCameraPosition = *(int *)&KjataCameraEye.position;
            *(int *)&g_BattleCameraPosZ = *(int *)&KjataCameraEye.position.z;
        }
        if (KjataCameraFocus.mode != 9) {
            *(int *)&g_BattleCameraFocalPoint = *(int *)&KjataCameraFocus.position;
            *(int *)&g_BattleCameraFocusZ = *(int *)&KjataCameraFocus.position.z;
        }
    }
}

// Reads one short through the cursor pointer held at *cursor and advances that cursor by two bytes.
// A negative value is used as a negated index into the short table at
// &g_BattleSummonKjataCameraData.operandTable and that entry is returned instead. Identical body to
// BattleFx_AlexanderReadCameraScriptOperand and BattleFx_FatChocoboReadCameraScriptOperand, which
// differ only in the table base.
// FUNCTION: FF7 0x004fa993
short __cdecl BattleFx_KjataReadCameraScriptOperand(void *cursor)
{
    int operand;

    operand = *(short *)((char *)*(int *)cursor);
    *(int *)cursor += 2;
    if (operand < 0) {
        operand = (&g_BattleSummonKjataCameraData.operandTable)[-operand];
    }
    return (short)operand;
}

// Iterated fixed-point easing. Keeps the original value in a local, then applies SinFixed(value / 4)
// easeParam>>8 times when easeParam > 0; when easeParam <= 0 it negates easeParam, reflects value as 0x1000 - value,
// iterates the same way, and reflects back. Finally blends the result with the original value
// using weight (easeParam & 0xFF) + 1 out of 0x100 and returns (value*w + orig*(0x100-w)) >> 8.
// FUNCTION: FF7 0x004fa9cd
int __cdecl BattleFx_KjataApplyCameraEasing(int value, int easeParam)
{
    int weight;
    int i;
    int orig;

    orig = value;
    if (easeParam > 0) {
        weight = easeParam >> 8;
        for (i = 0; i < weight; i++) {
            value = SinFixed(value / 4);
        }
    } else {
        easeParam = -easeParam;
        weight = easeParam >> 8;
        value = 0x1000 - value;
        for (i = 0; i < weight; i++) {
            value = SinFixed(value / 4);
        }
        value = 0x1000 - value;
    }
    weight = (easeParam & 0xFF) + 1;
    value = value * weight + orig * (0x100 - weight) >> 8;
    return value;
}

// Initializes a shared scratch pointer once and recomputes the combined effect matrix even while
// paused. Unpaused calls use nested age phases to schedule callbacks, camera scripts, ramps, sound
// groups, ring records and texture/model effects; later phases release cached sounds and apply
// typed records to a target mask. The common tail subtracts 45 from the residual phase age even
// when an earlier phase matched, so its events and retirement follow that residual rather than a
// separate absolute timer. Retirement clears the global byte, releases an active offscreen slot
// and six cached sounds, then still increments age.
// FUNCTION: FF7 0x004faaac
void __cdecl BattleFx_SummonKjataTimelineTask(void)
{
    int padSlot[2]; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    int frameCount;
    int stackWords; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    BattleFxKjataTimelineState *pSubtask;
    int stackGap; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    int targetIndex;
    BattleFxKjataTimelineRecord *pRecord;
    BattleTaskSlot *task;

    task = BATTLE_CURRENT_TASK_SLOT;
    if ((*(unsigned char *)&g_BattleSummonKjataTimelineInitFlag & 1) == 0) {
        g_BattleSummonKjataTimelineInitFlag |= 1;
        g_BattleSummonKjataPosition = (struct BattleFxPosition3s *)(Gfx_GetPsxScratchpadPtr(0));
    }
    MultiplyMatrix((void *)g_BattleCameraTransform.matrix, &g_BattleSummonKjataLightMatrix, &g_BattleSummonKjataBillboardMatrix);
    if (g_BattleIsPaused != 0) {
        return;
    }
    frameCount = task->frameCounter;
    if (frameCount < 5) {
        if (frameCount == 0) {
            g_BattleFxTimelineState.red = 0x40;
            g_BattleFxTimelineState.channel1 = 0x40;
            g_BattleFxTimelineState.channel2 = 0;
            Battle_StartFixedPointRamp(0xA00, 5);
            Battle_AllocateResourceSlot(BattleFx_SummonKjataScreenFlashPulseTask);
        }
    } else {
        frameCount -= 5;
        if (frameCount < 10) {
            if (frameCount == 0) {
                pSubtask = (BattleFxKjataTimelineState *)BATTLE_NEW_TASK_SLOT(BattleFx_SummonKjataSpawnBranchingTrailsTask);
                pSubtask->ownerSlot = 0xA;
                pSubtask = (BattleFxKjataTimelineState *)BATTLE_NEW_TASK_SLOT(BattleFx_SummonKjataTrailRenderAndBlendTask);
                pSubtask = (BattleFxKjataTimelineState *)BATTLE_NEW_TASK_SLOT(BattleFx_SummonKjataBlackFlashSpawnTask);
            }
            if (frameCount == 5) {
                Battle_DispatchSfxOpcodeDirect(SOUND_SFX_PLAY_3, 0x40, 1);
            }
        } else {
            frameCount -= 10;
            if (frameCount < 35) {
                if (frameCount == 0) {
                    Battle_AllocateResourceSlot(BattleFx_SummonKjataComputeTriangleNormalsTask);
                }
            } else {
                frameCount -= 35;
                if (frameCount < 30) {
                    if (frameCount == 15) {
                        BattleFx_SummonKjataSpawnColorFade(&g_BattleSummonKjataLightFactor, 5);
                        pSubtask = (BattleFxKjataTimelineState *)BATTLE_NEW_TASK_SLOT(BattleFx_SummonKjataFragmentedMeshTask);
                    }
                } else {
                    frameCount -= 30;
                    if (frameCount < 20) {
                        if (frameCount == 10) {
                            pSubtask = (BattleFxKjataTimelineState *)BATTLE_NEW_TASK_SLOT(BattleFx_SummonKjataSpawnBlackModelsTask);
                            Battle_DispatchSfxOpcodeDirect(SOUND_SFX_PLAY_3, 0x40, 0);
                        }
                        if (frameCount == 15) {
                            pSubtask = (BattleFxKjataTimelineState *)BATTLE_NEW_TASK_SLOT(BattleFx_SummonKjataBlackModelExpandingTask);
                            pSubtask->posX = 0;
                            pSubtask->posY = 0xFC18;
                            pSubtask->posZ = 0;
                        }
                    } else {
                        frameCount -= 20;
                        if (frameCount < 20) { /* empty first arm: lib/codegen.h */
                        } else {
                            frameCount -= 20;
                            if (frameCount < 15) {
                                if (frameCount == 0) {
                                    BattleFx_SummonKjataSpawnColorFade(&g_BattleSummonKjataLightIntensity, 5);
                                    pSubtask = (BattleFxKjataTimelineState *)BATTLE_NEW_TASK_SLOT(BattleFx_SummonKjataFragmentSpritesTask);
                                }
                            } else {
                                frameCount -= 15;
                                if (frameCount < 30) {
                                    if (frameCount == 0) {
                                        pSubtask = (BattleFxKjataTimelineState *)BATTLE_NEW_TASK_SLOT(BattleFx_SummonKjataBlackModel1ScalingFadeTask);
                                        pSubtask->posZ = 0;
                                        pSubtask->posY = 0;
                                        pSubtask->posX = 0;
                                        pSubtask->rotZ = 0;
                                        pSubtask->rotY = 0;
                                        pSubtask->rotX = 0;
                                        pSubtask = (BattleFxKjataTimelineState *)BATTLE_NEW_TASK_SLOT(BattleFx_SummonKjataSpawnStretchingFadeModelsTask);
                                        pSubtask = (BattleFxKjataTimelineState *)BATTLE_NEW_TASK_SLOT(BattleFx_SummonKjataSpawnScalingFadeModelsTask);
                                    }
                                } else {
                                    frameCount -= 30;
                                    if (frameCount < 25) {
                                        if (frameCount == 0) {
                                            BattleFx_SummonKjataSpawnColorFade(&g_BattleSummonKjataLoadedResTable2, 5);
                                            BattleFx_SummonKjataClearParticleSpriteRecords();
                                            pSubtask = (BattleFxKjataTimelineState *)BATTLE_NEW_TASK_SLOT(BattleFx_SummonKjataSpawnSpriteParticlesTask);
                                        }
                                        if (frameCount == 1) {
                                            pSubtask = (BattleFxKjataTimelineState *)BATTLE_NEW_TASK_SLOT(BattleFx_SummonKjataParticleSpriteArrayTask);
                                        }
                                        if (frameCount == 0) {
                                            pRecord = (BattleFxKjataTimelineRecord *)Battle_AllocSceneMessage(7);
                                            pRecord->phase = 4;
                                            pRecord->normalData = (int)&g_BattleSummonKjataNormalData1;
                                        }
                                        if (frameCount == 15) {
                                            Battle_DispatchSfxOpcodeDirect(SOUND_SFX_PLAY_3, 0x40, 2);
                                            Sfx_ReleaseCachedBuffer(0x26F, 1);
                                            Sfx_ReleaseCachedBuffer(0x270, 1);
                                            Sfx_ReleaseCachedBuffer(0x271, 1);
                                        }
                                    } else {
                                        frameCount -= 25;
                                        if (frameCount < 25) { /* empty first arm: lib/codegen.h */
                                        } else {
                                            frameCount -= 25;
                                            if (frameCount < 15) {
                                                if (frameCount == 0) {
                                                    pSubtask = (BattleFxKjataTimelineState *)BATTLE_NEW_TASK_SLOT(BattleFx_SummonKjataCounterRotatingModelsTask);
                                                    pSubtask = (BattleFxKjataTimelineState *)BATTLE_NEW_TASK_SLOT(BattleFx_SummonKjataSpawnScalingModelsTask);
                                                }
                                                if (frameCount == 14) {
                                                    pRecord = (BattleFxKjataTimelineRecord *)Battle_AllocSceneMessage(1);
                                                    SetRotMatrix(&g_BattleSummonKjataLightMatrix);
                                                    SetTransMatrix(&g_BattleSummonKjataLightMatrix);
                                                    RotTransPoint((int *)&g_BattleSummonKjataInitialPosition, g_BattleSummonKjataPosition, (char *)g_BattleSummonKjataPosition + 0x10);
                                                    pRecord->posX = g_BattleSummonKjataPosition->posX;
                                                    pRecord->posY = g_BattleSummonKjataPosition->posY;
                                                    pRecord->posZ = g_BattleSummonKjataPosition->posZ;
                                                    pRecord->phase = g_BattleSummonKjataCameraTable.vy + 0x800;
                                                    g_BattleActorRecords[3].scale = 0xD00 /* 0.8125 */;
                                                }
                                            } else {
                                                frameCount -= 15;
                                                if (frameCount < 30) {
                                                    if (frameCount == 0) {
                                                        Battle_StartFixedPointRamp(0, 10);
                                                    }
                                                } else {
                                                    frameCount -= 30;
                                                    if (frameCount < 45) {
                                                        if (frameCount == 0) {
                                                            Battle_AllocateResourceSlot(BattleFx_SummonKjataRingGridWaveTask);
                                                            Battle_CreateBitPatternCallbackTask(BATTLE_ACTOR_MASK_ENEMIES, 0, 0, BattleFx_SummonSpawnKjataWaveHeightPerTarget);
                                                        }
                                                        if (frameCount == 8) {
                                                            BattleFx_SummonBeginKjataJitterEnvelope(0x78, 0, 20, 10);
                                                            Battle_DispatchSfxOpcodeDirect(SOUND_SFX_PLAY_3, 0x40, 3);
                                                            Sfx_ReleaseCachedBuffer(0x272, 0);
                                                            Sfx_ReleaseCachedBuffer(0x273, 0);
                                                            Sfx_ReleaseCachedBuffer(0x274, 0);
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
    frameCount -= 45;
    if (frameCount < 30) {
        if (frameCount == 0) {
            for (targetIndex = 0; targetIndex < 0xA; targetIndex++) {
                if ((g_BattleSummonKjataActorIdx & 1 << targetIndex) != 0) {
                    Battle_PostActorHitOrHurtMessage(targetIndex);
                }
            }
        }
        if (frameCount == 28) {
            pRecord = (BattleFxKjataTimelineRecord *)Battle_AllocSceneMessage(2);
        }
    } else {
        g_BattleStageHideFlags = 0;
        task->ownerSlot = BATTLE_TASK_FREE;
        if (g_BattleSummonKjataOffscreenSlot >= 0) {
            Battle3d_ReleaseOffscreenSlot(g_BattleSummonKjataOffscreenSlot);
            g_BattleSummonKjataOffscreenSlot = 0xFFFFFFFF;
        }
        Sfx_ReleaseCachedBuffer(0x275, 2);
        Sfx_ReleaseCachedBuffer(0x276, 2);
        Sfx_ReleaseCachedBuffer(0x277, 2);
        Sfx_ReleaseCachedBuffer(0x278, 3);
        Sfx_ReleaseCachedBuffer(0x279, 3);
        Sfx_ReleaseCachedBuffer(0x27A, 3);
    }
    (task->frameCounter)++;
}

// Allocates BattleFx_SummonKjataColorFadeTask with the three g_BattleFxTimelineState colour bytes, the
// target colour from valuePtr, fadeProgress zero and fadeStep 0x1000 / duration (no zero guard).
// FUNCTION: FF7 0x004fb16f
void __cdecl BattleFx_SummonKjataSpawnColorFade(void *valuePtr, int duration)
{
    BattleFxKjataColorFade *entry;

    entry = (BattleFxKjataColorFade *)BATTLE_NEW_TASK_SLOT(BattleFx_SummonKjataColorFadeTask);
    entry->colorChannel0 = g_BattleFxTimelineState.red;
    entry->colorChannel1 = g_BattleFxTimelineState.channel1;
    entry->colorChannel2 = g_BattleFxTimelineState.channel2;
    *(Int32Value *)((char *)entry + 8) = *(Int32Value *)valuePtr;
    entry->fadeProgress = 0;
    entry->fadeStep = 4096 / duration;
}

// When unpaused adds fadeStep to fadeProgress, clamps it at 0x1000 and retires the slot there. Sets
// the draw colour from the slot's start colour, shades the target colour by fadeProgress and
// copies the three result bytes to g_BattleFxTimelineState; there is no frame counter.
// FUNCTION: FF7 0x004fb1d9
void __cdecl BattleFx_SummonKjataColorFadeTask(void)
{
    BattleFxKjataColorFade *p;
    char color[4];

    p = (BattleFxKjataColorFade *)BATTLE_CURRENT_TASK_SLOT;
    if (g_BattleIsPaused != 0) {
        return;
    }
    p->fadeProgress += p->fadeStep;
    if (p->fadeProgress >= 4096) {
        p->fadeProgress = 4096;
        p->ownerSlot = BATTLE_TASK_FREE;
    }
    SetDrawColorRGB(p->colorR,
                    p->colorG,
                    p->colorB);
    Gfx_ShadePsxVertexColor((CVECTOR *)((int)p + 4), p->fadeProgress, (CVECTOR *)color);
    g_BattleFxTimelineState.red = color[0];
    g_BattleFxTimelineState.channel1 = color[1];
    g_BattleFxTimelineState.channel2 = color[2];
}

// When unpaused emits up to two particle callbacks per call from Y -10000, advancing a shared
// angle by a random step and assigning random radial horizontal velocity with vertical velocity
// 1000. The age modulo 1 test is always true and the constant false branch always selects random
// radius 100 through 799. Each emission decrements the controller slot field used as its remaining
// count; reaching zero retires and returns before age increment.
// FUNCTION: FF7 0x004fb293
void __cdecl BattleFx_SummonKjataSpawnBranchingTrailsTask(void)
{
    int speed;
    BattleFxKjataBranchTrailTask *taskPtr;
    int choice;
    BattleFxKjataBranchTrail *particle;
    int i;

    taskPtr = (BattleFxKjataBranchTrailTask *)BATTLE_CURRENT_TASK_SLOT;
    if (g_BattleIsPaused != 0) {
        return;
    }
    if (taskPtr->frameCount % 1 == 0) {
        for (i = 0; i < 2; i++) {
            particle = (BattleFxKjataBranchTrail *)BATTLE_NEW_TASK_SLOT(BattleFx_SummonKjataBranchingTrailTask);
            particle->posZ = 0;
            particle->posX = 0;
            particle->posY = 0xD8F0;
            g_BattleSummonKjataSpawnAngle = g_BattleSummonKjataSpawnAngle + (rand() & 0x3FF) + 0x200;
            if (DEAD_IN_RETAIL != 0) {
                choice = 0x320;
            } else {
                choice = rand() % 700 + 100;
            }
            speed = choice;
            particle->velocityX = speed * SinFixed(g_BattleSummonKjataSpawnAngle) >> 12;
            particle->velocityY = 1000;
            particle->velocityZ = speed * CosFixed(g_BattleSummonKjataSpawnAngle) >> 12;
            particle->branchTimer = 10;
            (taskPtr->timer)--;
            if (taskPtr->timer == 0) {
                taskPtr->timer = 0xFFFF;
                return;
            }
        }
    }
    (taskPtr->frameCount)++;
}

// Initializes shared scratch once, then returns while paused. On age 0 creates a root trail record
// and auxiliary record, retaining its index in the slot. Each call attempts two motion/trail steps
// with horizontal velocity multiplied by 7/8, random record dimensions and predecessor links. At
// age 14 retires and returns; when its step countdown reaches zero, walks random predecessor
// depth, resets position and rotates the predecessor difference into a new velocity. The
// predecessor walk reuses the outer loop variable, changing that loop termination.
// FUNCTION: FF7 0x004fb3fc
void __cdecl BattleFx_SummonKjataBranchingTrailTask(void)
{
    int walkDepth;
    BattleSummonKjataTrailNode *curNode;
    BattleFxKjataTrailSegment *pTaskSlot;
    BattleFxKjataTrailRecord *pTrailRecord;
    int i;
    int stackWords; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    int rootX;
    int rootY;
    int extentY;
    int calcStepX;
    int swingAngle;

    pTaskSlot = (BattleFxKjataTrailSegment *)BATTLE_CURRENT_TASK_SLOT;
    if ((g_BattleSummonKjataBranchingTrailInitFlag & 1) == 0) {
        g_BattleSummonKjataBranchingTrailInitFlag |= 1;
        g_BattleSummonKjataDeltaVector = (struct SVECTOR *)(Gfx_GetPsxScratchpadPtr(0));
    }
    if (g_BattleIsPaused != 0) {
        return;
    }
    curNode = &g_BattleSummonKjataNodeData[g_BattleSummonKjataTrailNodeCount];
    if (pTaskSlot->age == 0) {
        curNode->branchIndex = 0;
        curNode->randomSeed = (rand() & 0xF) + 16;
        curNode->resIndex = *(char *)&g_BattleSummonKjataLoadedResIndex;
        curNode->savedPosX = pTaskSlot->posX;
        curNode->savedPosY = pTaskSlot->posY;
        curNode->savedPosZ = pTaskSlot->posZ;
        curNode->swayOffset = 0;
        curNode->posZ = 0;
        if (DEAD_IN_RETAIL != 0) {
            rootX = 500;
        } else {
            rootX = rand() % 500;
        }
        curNode->posX = rootX;
        if (DEAD_IN_RETAIL != 0) {
            rootY = 1500;
        } else {
            rootY = rand() % 300 + 1200;
        }
        curNode->posY = rootY;
        curNode->flags = 0;
        curNode++;
        pTrailRecord = (BattleFxKjataTrailRecord *)(((int)g_BattleSummonKjataLoadedResIndex) * 0xC + (char *)&g_BattleSummonKjataLoadedResTable);
        pTrailRecord->angleB = 0;
        pTrailRecord->angleA = 0;
        pTrailRecord->angleC = 0;
        pTrailRecord->angleD = 0;
        pTaskSlot->branchIndex = *(short *)&g_BattleSummonKjataTrailNodeCount;
        g_BattleSummonKjataTrailNodeCount++;
        (*(int *)&g_BattleSummonKjataLoadedResIndex)++;
    }
    for (i = 0; i < 2; i++) {
        pTaskSlot->posX += pTaskSlot->velocityX;
        pTaskSlot->posY += pTaskSlot->velocityY;
        pTaskSlot->posZ += pTaskSlot->velocityZ;
        pTaskSlot->velocityX = pTaskSlot->velocityX * 0xE00 /* 0.875 */ >> 12;
        pTaskSlot->velocityZ = pTaskSlot->velocityZ * 0xE00 /* 0.875 */ >> 12;
        curNode->branchIndex = *(char *)&pTaskSlot->branchIndex;
        curNode->randomSeed = (rand() & 0xF) | 0x10;
        curNode->savedPosX = pTaskSlot->posX;
        curNode->savedPosY = pTaskSlot->posY;
        curNode->savedPosZ = pTaskSlot->posZ;
        curNode->swayOffset = 0;
        curNode->posZ = 0;
        if (DEAD_IN_RETAIL != 0) {
            calcStepX = 500;
        } else {
            calcStepX = rand() % 500;
        }
        curNode->posX = calcStepX;
        if (DEAD_IN_RETAIL != 0) {
            extentY = 1500;
        } else {
            extentY = rand() % 300 + 1200;
        }
        curNode->posY = extentY;
        curNode->flags = 0;
        g_BattleSummonKjataNodeData[pTaskSlot->branchIndex].randomSeed &= 0xF;
        pTaskSlot->branchIndex = *(short *)&g_BattleSummonKjataTrailNodeCount;
        g_BattleSummonKjataTrailNodeCount++;
        (pTaskSlot->age)++;
        if (pTaskSlot->age >= 14) {
            pTaskSlot->branchIndex = 0xFFFF;
            return;
        }
        (pTaskSlot->timer)--;
        if (pTaskSlot->timer == 0) {
            if (pTaskSlot->age == 10) {
                curNode->randomSeed &= 0xF;
                curNode->flags = 0x80;
            }
            walkDepth = rand() % (0xE - pTaskSlot->age) + 1;
            for (i = 0; i < walkDepth + 1; i++) {
                pTaskSlot->branchIndex = g_BattleSummonKjataNodeData[pTaskSlot->branchIndex].branchIndex;
            }
            pTaskSlot->posX = g_BattleSummonKjataNodeData[pTaskSlot->branchIndex].savedPosX;
            pTaskSlot->posY = g_BattleSummonKjataNodeData[pTaskSlot->branchIndex].savedPosY;
            pTaskSlot->posZ = g_BattleSummonKjataNodeData[pTaskSlot->branchIndex].savedPosZ;
            g_BattleSummonKjataDeltaVector->vx = pTaskSlot->posX - g_BattleSummonKjataNodeData[g_BattleSummonKjataNodeData[pTaskSlot->branchIndex].branchIndex].savedPosX;
            g_BattleSummonKjataDeltaVector->vy = pTaskSlot->posY - g_BattleSummonKjataNodeData[g_BattleSummonKjataNodeData[pTaskSlot->branchIndex].branchIndex].savedPosY;
            g_BattleSummonKjataDeltaVector->vz = pTaskSlot->posZ - g_BattleSummonKjataNodeData[g_BattleSummonKjataNodeData[pTaskSlot->branchIndex].branchIndex].savedPosZ;
            g_BattleSummonKjataDeltaVector[1].vx = 0;
            g_BattleSummonKjataDeltaVector[1].vy = 0;
            if (DEAD_IN_RETAIL != 0) {
                swingAngle = 0x200 /* 45 deg */;
            } else {
                swingAngle = rand() % 0x180 + 0x80;
            }
            g_BattleSummonKjataDeltaVector[1].vz = swingAngle;
            if (g_BattleSummonKjataDeltaVector->vx < 0) {
                g_BattleSummonKjataDeltaVector[1].vz = -g_BattleSummonKjataDeltaVector[1].vz;
            }
            RotMatrix(&g_BattleSummonKjataDeltaVector[1], (int *)&g_BattleSummonKjataDeltaVector[2]);
            TransformVectorToInt16((void *)&g_BattleSummonKjataDeltaVector[2], (void *)g_BattleSummonKjataDeltaVector, (void *)&pTaskSlot->velocityX);
            pTaskSlot->timer = walkDepth;
        }
        curNode++;
    }
}

// Initializes shared scratch once. Through age 44 updates the effect only when unpaused but
// renders it regardless; ages 45 through 59 perform a setup at age 45 and render an eased
// interpolation with rotating unit-scale matrix and two texture-state selections. Age-45 setup can
// repeat while paused. Ages at least 60 retire and return; only age advancement is paused.
// FUNCTION: FF7 0x004fb963
void __cdecl BattleFx_SummonKjataTrailRenderAndBlendTask(void)
{
    int stage;
    int eased;
    BattleTaskSlot *taskPtr;
    int progress;
    int unused; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    int fadeIn;
    int lateProgress;

    taskPtr = BATTLE_CURRENT_TASK_SLOT;
    if ((g_BattleSummonKjataDescentInitFlag & 1) == 0) {
        g_BattleSummonKjataDescentInitFlag |= 1;
        g_BattleSummonKjataTargetActorIdx = (struct BattleFxKjataTrailState *)(Gfx_GetPsxScratchpadPtr(0));
    }
    stage = taskPtr->frameCounter;
    if (stage < 45) {
        if (g_BattleIsPaused == 0) {
            BattleFx_SummonKjataUpdateTrailRecords();
        }
        BattleFx_SummonKjataDrawBranchingTrailQuads();
    } else {
        stage -= 45;
        if (stage < 15) {
            if (stage == 0) {
                BattleFx_SummonKjataBuildTrailTriangleArrays();
            }
            progress = (stage << 12) / 15;
            eased = BattleFx_KjataApplyCameraEasing(progress, 0x3C0);
            if (progress < 2048) {
                lateProgress = 0;
            } else {
                lateProgress = progress - 0x800;
            }
            fadeIn = lateProgress;
            MultiplyMatrix(&g_BattleSummonKjataBillboardMatrix, &g_BattleSummonKjataScaleFixed12, &g_BattleSummonKjataTargetActorIdx->worldMatrix);
            g_BattleSummonKjataTargetActorIdx->rotX = (progress * 0) >> 12;
            g_BattleSummonKjataTargetActorIdx->rotY = progress << 12 >> 12;
            g_BattleSummonKjataTargetActorIdx->rotZ = (progress * 0) >> 12;
            RotMatrix((SVECTOR *)g_BattleSummonKjataTargetActorIdx, (int *)&g_BattleSummonKjataTargetActorIdx->localMatrix);
            g_BattleSummonKjataTargetActorIdx->nextValue = ((progress * 0) >> 12) + 0x1000;
            g_BattleSummonKjataTargetActorIdx->currValue = g_BattleSummonKjataTargetActorIdx->nextValue;
            g_BattleSummonKjataTargetActorIdx->prevValue = g_BattleSummonKjataTargetActorIdx->currValue;
            ScaleMatrix((int *)&g_BattleSummonKjataTargetActorIdx->localMatrix, &g_BattleSummonKjataTargetActorIdx->prevValue);
            Gfx_SetPsxPrimQuadState(9, 4, (GfxPsxSpriteQuadState *)(Gfx_ModelTableGetSpriteObject(29, g_BattleSummonKjataTableCursor)));
            Gfx_SetPsxPrimQuadState(9, 1, (GfxPsxSpriteQuadState *)(Gfx_ModelTableGetSpriteObject(30, g_BattleSummonKjataTableCursor)));
            g_BattleOverlayDrawListHead = BattleFx_SummonKjataDrawBlendedTriangles(&g_BattleSummonKjataModelDataDescriptors, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleOverlayDrawListHead, g_BattleSummonKjataState, (struct Vec3sPacked *)(g_BattleSummonKjataCoord), g_BattleSummonKjataScratchVector, (short)eased, (short)fadeIn, &g_BattleSummonKjataTargetActorIdx->worldMatrix, (struct BattleFxOffsetTriMeshDesc *)&g_BattleSummonKjataTargetActorIdx->localMatrix);
        } else {
            taskPtr->ownerSlot = BATTLE_TASK_FREE;
            return;
        }
    }
    if (g_BattleIsPaused == 0) {
        (taskPtr->frameCounter)++;
    }
}

// Processes the packed triangle list by computing each centroid and local vertex offsets,
// interpolating its translation between paired position arrays, and transforming its vertices. For
// triangles without transform flags 0x60000, prepares a shaded overlay and, only when shade is
// nonzero, submits that overlay plus a complementary shaded textured primitive. Advances all
// packed arrays and returns the render-state pointer; reserved2 through reserved4 are unused in
// this representation.
// FUNCTION: FF7 0x004fbbac
int __cdecl BattleFx_SummonKjataDrawBlendedTriangles(BattleFxKjataDraw *draw, int reserved2, int reserved3, int reserved4, Vec3sPacked *trailSamples, Vec3sPacked *positions, BattleSummonKjataTrailRecord *trailRecords, short blend, short shade, void *worldMatrix, struct BattleFxOffsetTriMeshDesc *translation)
{
    Vec3sPacked *pointAPtr;
    Vec3sPacked *pVertB;
    Vec3sPacked *pVertC;
    int caps[2];
    int tmp[2];
    BattleFxKjataOffsetTriangle *triPtr;
    int bytes;
    int matrixBuffer;
    int padField; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    BattleFxKjataBlendedPacket *packet;
    int unusedSpace; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    int meshStart;
    unsigned short polyAttr;
    int cnt;
    BattleFxKjataSpriteTriangle *rec;
    int i;

    SetDrawColorRGB(0, 0, 0);
    triPtr = (BattleFxKjataOffsetTriangle *)Gfx_GetPsxScratchpadPtr(0xC0);
    matrixBuffer = (int)triPtr + 0x28;
    meshStart = draw->meshData + 4;
    rec = (BattleFxKjataSpriteTriangle *)(meshStart + *(int *)draw->meshData);
    packet = (BattleFxKjataBlendedPacket *)Gfx_GetPsxPacketScratchPtr();
    cnt = rec->flags;
    rec = (BattleFxKjataSpriteTriangle *)((char *)rec + 2);
    polyAttr = rec->flags & 0x19F | draw->polyFlags;
    rec = (BattleFxKjataSpriteTriangle *)((char *)rec + 2);
    pointAPtr = (Vec3sPacked *)(meshStart + rec->flags);
    pVertB = (Vec3sPacked *)(meshStart + rec->vertexBOffset);
    pVertC = (Vec3sPacked *)(meshStart + rec->vertexCOffset);
    for (i = 0; i < cnt; i++) {
        triPtr->centroidX = (pointAPtr->vx + pVertB->vx + pVertC->vx) / 3;
        triPtr->centroidY = (pointAPtr->vy + pVertB->vy + pVertC->vy) / 3;
        triPtr->centroidZ = (pointAPtr->vz + pVertB->vz + pVertC->vz) / 3;
        triPtr->v0X = pointAPtr->vx - triPtr->centroidX;
        triPtr->v0Y = pointAPtr->vy - triPtr->centroidY;
        triPtr->v0Z = pointAPtr->vz - triPtr->centroidZ;
        triPtr->v1X = pVertB->vx - triPtr->centroidX;
        triPtr->v1Y = pVertB->vy - triPtr->centroidY;
        triPtr->v1Z = pVertB->vz - triPtr->centroidZ;
        triPtr->v2X = pVertC->vx - triPtr->centroidX;
        triPtr->v2Y = pVertC->vy - triPtr->centroidY;
        triPtr->v2Z = pVertC->vz - triPtr->centroidZ;
        translation->transX = (triPtr->centroidX + positions->vx) * blend + trailSamples->vx * (4096 - blend) >> 12;
        translation->transY = (triPtr->centroidY + positions->vy) * blend + trailSamples->vy * (4096 - blend) >> 12;
        translation->transZ = (triPtr->centroidZ + positions->vz) * blend + trailSamples->vz * (4096 - blend) >> 12;
        trailSamples = (Vec3sPacked *)((char *)trailSamples + 8);
        positions = (Vec3sPacked *)((char *)positions + 8);
        MultiplyMatrix(worldMatrix, translation, (void *)matrixBuffer);
        SetRotMatrix((void *)matrixBuffer);
        SetTransMatrix((void *)matrixBuffer);
        RefreshGlobalTransformState();
        StoreDeferredDrawArgs(triPtr, (char *)triPtr + 8, (char *)triPtr + 0x10);
        ApplyDeferredDrawArgs();
        pointAPtr = (Vec3sPacked *)(meshStart + rec[1].flags);
        pVertB = (Vec3sPacked *)(meshStart + rec[1].vertexBOffset);
        pVertC = (Vec3sPacked *)(meshStart + rec[1].vertexCOffset);
        Gfx_PsxStoreClearFlag(caps);
        if ((caps[0] & 0x60000) == 0) {
            packet->tag = 0x7000000;
            Gfx_ReadTransformOrderingDepth2(&bytes);
            packet->polyAttr = 0x2C;
            tmp[0] = 0x808080;
            Gfx_ShadePsxVertexColor((CVECTOR *)tmp, shade, (CVECTOR *)tmp);
            packet->colorCmd = tmp[0] | 0x26000000;
            packet->packedWord = trailRecords->colorIndex | 0x78080000;
            packet->vertexOffsetA = trailRecords->vertexOffsetA;
            packet->vertexOffsetB = trailRecords->vertexOffsetB;
            if (shade != 0) {
                packet->tag = 0x7000000;
                Gfx_DrawPsxPrimitive(packet);
                packet->polyAttr = polyAttr;
                tmp[0] = rec->color;
                tmp[0] = tmp[0] | tmp[0] << 8 | tmp[0] << 16;
                Gfx_ShadePsxVertexColor((CVECTOR *)tmp, 0x1000 - shade, (CVECTOR *)tmp);
                packet->colorCmd = tmp[0] | 0x26000000;
                packet->packedWord = rec->packedWord;
                packet->vertexOffsetA = rec->vertexOffsetA;
                packet->vertexOffsetB = rec->vertexOffsetB;
                Gfx_DrawPsxPrimitive(packet);
            }
        }
        rec++;
        trailRecords++;
    }
    return (int)packet;
}

// Builds oscillating positions for all global trail records and draws textured quads between each
// nonzero predecessor and current point using the combined matrix, skipping clipped geometry.
// Unpaused flagged records emit a particle every third flag count and increment that count with
// its high bit retained. A root record can reach the emission branch without populating quad
// scratch, so that branch may use prior scratch coordinates. Rendering still occurs while paused.
// FUNCTION: FF7 0x004fc048
void __cdecl BattleFx_SummonKjataDrawBranchingTrailQuads(void)
{
#pragma pack(push, 1)
    /* Locals by stack slot: see FRAME UNION in lib/codegen.h. */
    union {
        unsigned char storage[1244];
        int emitValue;
        struct { unsigned char pad_to_4[0x4]; BattleFxKjataTrailPacket *packet; };
        struct { unsigned char pad_to_8[0x8]; BattleFxRadialLivewireSlot *spawnRec; };
        struct { unsigned char pad_to_10[0x10]; int recordIndex; };
        struct { unsigned char pad_to_14[0x14]; BattleSummonKjataTrailNode *predNode; };
        struct { unsigned char pad_to_18[0x18]; SVECTOR branchVerts[150]; };
        struct { unsigned char pad_to_4C8[0x4C8]; char modeBit; };
        struct { unsigned char pad_to_4CC[0x4CC]; int modeFlags; };
        struct { unsigned char pad_to_4D0[0x4D0]; char modeOffset; };
        struct { unsigned char pad_to_4D4[0x4D4]; BattleFxKjataTrailBranch *trailBranch; };
        struct { unsigned char pad_to_4D8[0x4D8]; int predIndex; };
    } frame;
#pragma pack(pop)

    if ((*(unsigned char *)&g_BattleSummonKjataCameraFlag7 & 1) == 0) {
        g_BattleSummonKjataCameraFlag7 |= 1;
        g_BattleSummonKjataTrailQuad = (struct BattleFxKjataTrailQuad *)(Gfx_GetPsxScratchpadPtr(0));
    }
    frame.packet = (BattleFxKjataTrailPacket *)Gfx_GetPsxPacketScratchPtr();
    SetRotMatrix(&g_BattleSummonKjataBillboardMatrix);
    SetTransMatrix(&g_BattleSummonKjataBillboardMatrix);
    RefreshGlobalTransformState();
    frame.trailBranch = (BattleFxKjataTrailBranch *)g_BattleSummonKjataNodeData;
    for (frame.recordIndex = 0; frame.recordIndex < g_BattleSummonKjataTrailNodeCount; frame.recordIndex++) {
        frame.branchVerts[frame.recordIndex].vx = frame.trailBranch->baseX + (SinFixed(frame.trailBranch->angle) * frame.trailBranch->length >> 12) + (SinFixed(frame.trailBranch->branchAngle) * frame.trailBranch->length >> 12);
        frame.branchVerts[frame.recordIndex].vy = frame.trailBranch->baseY;
        frame.branchVerts[frame.recordIndex].vz = frame.trailBranch->baseZ + (CosFixed(frame.trailBranch->angle) * frame.trailBranch->length >> 12) + (CosFixed(frame.trailBranch->branchAngle) * frame.trailBranch->length >> 12);
        frame.predIndex = frame.trailBranch->active;
        if (frame.predIndex != 0) {
            frame.predNode = &g_BattleSummonKjataNodeData[frame.predIndex];
            g_BattleSummonKjataTrailQuad->x0 = frame.branchVerts[frame.predIndex].vx - (frame.trailBranch->trailWidth / 2);
            g_BattleSummonKjataTrailQuad->x1 = g_BattleSummonKjataTrailQuad->x0 + frame.trailBranch->trailWidth;
            g_BattleSummonKjataTrailQuad->y1 = frame.branchVerts[frame.predIndex].vy;
            g_BattleSummonKjataTrailQuad->y0 = g_BattleSummonKjataTrailQuad->y1;
            g_BattleSummonKjataTrailQuad->z1 = frame.branchVerts[frame.predIndex].vz;
            g_BattleSummonKjataTrailQuad->z0 = g_BattleSummonKjataTrailQuad->z1;
            g_BattleSummonKjataTrailQuad->x2 = frame.branchVerts[frame.recordIndex].vx - (frame.trailBranch->trailWidth / 2);
            g_BattleSummonKjataTrailQuad->x3 = g_BattleSummonKjataTrailQuad->x2 + frame.trailBranch->trailWidth;
            g_BattleSummonKjataTrailQuad->y3 = frame.branchVerts[frame.recordIndex].vy;
            g_BattleSummonKjataTrailQuad->y2 = g_BattleSummonKjataTrailQuad->y3;
            g_BattleSummonKjataTrailQuad->z3 = frame.branchVerts[frame.recordIndex].vz;
            g_BattleSummonKjataTrailQuad->z2 = g_BattleSummonKjataTrailQuad->z3;
            g_BattleSummonKjataTrailQuad->depth = Gfx_TransformQuadReturnDepth((void *)(((int)g_BattleSummonKjataTrailQuad)), (SVECTOR *)(((int)g_BattleSummonKjataTrailQuad) + 8), (SVECTOR *)(((int)g_BattleSummonKjataTrailQuad) + 0x10), (SVECTOR *)(((int)g_BattleSummonKjataTrailQuad) + 0x18), (int *)(((int)g_BattleSummonKjataTrailQuad) + 0x54), (int *)(((int)g_BattleSummonKjataTrailQuad) + 0x58));
            if ((g_BattleSummonKjataTrailQuad->flags & 0x60000) == 0) {
                frame.modeFlags = frame.trailBranch->modeFlags;
                frame.modeOffset = (frame.trailBranch->modeFlags & 3) << 6;
                frame.modeBit = (frame.trailBranch->modeFlags & 4) << 4;
                frame.packet->tag = 0x9000000;
                frame.packet->colorCommand = 0x2E808080;
                frame.packet->uv0Clut = g_BattleSummonKjataColorTable[frame.modeFlags].uv0 | 0x78080000;
                frame.packet->uv1Tpage = g_BattleSummonKjataColorTable[frame.modeFlags].uv1 | 0x2C0000;
                frame.packet->uv2 = g_BattleSummonKjataColorTable[frame.modeFlags].uv2;
                frame.packet->uv3 = g_BattleSummonKjataColorTable[frame.modeFlags].uv3;
                Gfx_SetPsxPrimQuadState(0xB, 1, (GfxPsxSpriteQuadState *)(Gfx_ModelTableGetSpriteObject(28, g_BattleSummonKjataTableCursor)));
                Gfx_DrawPsxPrimitive(frame.packet);
            }
        }
        if (frame.trailBranch->frameCounter != 0 && g_BattleIsPaused == 0) {
            if ((frame.trailBranch->frameCounter & 0x7F) % 3 == 0) {
                frame.spawnRec = (BattleFxRadialLivewireSlot *)BATTLE_NEW_TASK_SLOT(BattleFx_SummonKjataTrailAnimatedSpriteTask);
                frame.spawnRec->posX = (g_BattleSummonKjataTrailQuad->x2 + g_BattleSummonKjataTrailQuad->x3) / 2;
                frame.spawnRec->posY = g_BattleSummonKjataTrailQuad->y2;
                frame.spawnRec->posZ = g_BattleSummonKjataTrailQuad->z2;
                if (DEAD_IN_RETAIL != 0) {
                    frame.emitValue = 0x7000;
                } else {
                    frame.emitValue = rand() % 4096 + 24576;
                }
                frame.spawnRec->scaleOrVariant = *(short *)&frame.emitValue;
            }
            frame.trailBranch->frameCounter = (frame.trailBranch->frameCounter + 1) | 0x80;
        }
        frame.trailBranch++;
    }
    g_BattleOverlayDrawListHead = (int)frame.packet;
}

// One frame of a battle effect step on the slot at &g_BattleHitLivewireEmitterRecords +
// (g_BattleActiveTaskSlotIdx << 5). Fills the draw request block at
// &g_BattleSummonKjataSpriteRequest1: g_BattleSummonKjataSpriteRequest1 from
// Gfx_ModelTableGetLoadedRecord(23, g_BattleSummonKjataTableCursor) and
// g_BattleSummonKjataSpriteRequest1.trailSpriteObject from Battle3d_GetSceneRenderObject(3,
// g_pBattle3dScene), positions it with
// BattleFx_SummonKjataInstallSpriteMatrix(the slot's position, its spriteScale, -0x3E8), and stores the
// frame counter with bit 15 set into g_BattleSummonKjataSpriteRequest1.trailSpriteFlags, then
// appends it with BattleFx_SubmitSpriteDraw(&g_BattleSummonKjataSpriteRequest1,
// g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleOverlayDrawListHead) and keeps the returned
// list head in g_BattleOverlayDrawListHead. While g_BattleIsPaused is zero and the resource
// resolved it advances spriteIndex and frees the slot once it reaches the sprite's frame count.
// FUNCTION: FF7 0x004fc52c
void __cdecl BattleFx_SummonKjataTrailAnimatedSpriteTask(void)
{
    BattleFxKjataTrailSpriteTask *task;

    task = (BattleFxKjataTrailSpriteTask *)BATTLE_CURRENT_TASK_SLOT;
    (g_BattleSummonKjataSpriteRequest1.trailSpriteGroup) = Gfx_ModelTableGetLoadedRecord(23, g_BattleSummonKjataTableCursor);
    g_BattleSummonKjataSpriteRequest1.trailSpriteObject = Battle3d_GetSceneRenderObject(3, g_pBattle3dScene);
    BattleFx_SummonKjataInstallSpriteMatrix((char *)task + 4, (short)task->spriteScale, 0xFFFFFC18);
    g_BattleSummonKjataSpriteRequest1.trailSpriteFlags = task->spriteIndex | 0x8000;
    g_BattleOverlayDrawListHead = BattleFx_SubmitSpriteDraw(&(g_BattleSummonKjataSpriteRequest1.trailSpriteGroup), g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleOverlayDrawListHead);
    if (g_BattleIsPaused == 0 && (g_BattleSummonKjataSpriteRequest1.trailSpriteGroup) != 0) {
        (task->spriteIndex)++;
        if (task->spriteIndex >= *(int *)((char *)*(int *)(g_BattleSummonKjataSpriteRequest1.trailSpriteGroup) + 4)) {
            task->ownerSlot = BATTLE_TASK_FREE;
        }
    }
}

// Builds a translation matrix in g_BattleSummonKjataQuad. Writes offsetX into its diagonal (the
// first short of g_BattleSummonKjataQuad, g_BattleSummonKjataShort and g_BattleSummonKjataData.m22),
// loads g_BattleSummonKjataBillboardMatrix into the GTE and transforms vec with RotTransPoint into
// the translation g_BattleSummonKjataData.t. When scale is nonzero it normalizes that vector with
// NormalizeVectorFixed and adds unit * scale (Q12, >> 12) to each of the three.
// Installs g_BattleSummonKjataQuad with SetRotMatrix/SetTransMatrix and returns it.
// FUNCTION: FF7 0x004fc606
int __cdecl BattleFx_SummonKjataInstallSpriteMatrix(void *vec, short offsetX, int scale)
{
    int result;
    VECTOR normal;

    g_BattleSummonKjataData.m22 = offsetX;
    g_BattleSummonKjataShort = g_BattleSummonKjataData.m22;
    g_BattleSummonKjataQuad[0] = g_BattleSummonKjataShort;
    SetRotMatrix(&g_BattleSummonKjataBillboardMatrix);
    SetTransMatrix(&g_BattleSummonKjataBillboardMatrix);
    RotTransPoint(vec, g_BattleSummonKjataData.t, &result);
    if (scale != 0) {
        NormalizeVectorFixed(g_BattleSummonKjataData.t, &normal);
        g_BattleSummonKjataData.t[0] += normal.vx * scale >> 12;
        g_BattleSummonKjataData.t[1] += normal.vy * scale >> 12;
        g_BattleSummonKjataData.t[2] += normal.vz * scale >> 12;
    }
    SetRotMatrix(&g_BattleSummonKjataQuad);
    SetTransMatrix(&g_BattleSummonKjataQuad);
    return (int)&g_BattleSummonKjataQuad;
}

// Traverses the g_BattleSummonKjataNodeData stride-twenty records in reverse up to the shared count. Root records
// randomize indexed phase shorts and a low-nibble byte, integrate sine-derived offsets and compute
// two sine-derived size shorts; linked records copy position and one size from their indexed
// source, add 100 to the other size and combine their retained bit 0x10 with the source low
// nibble. No pause or link-bound guard appears.
// FUNCTION: FF7 0x004fc6e1
void __cdecl BattleFx_SummonKjataUpdateTrailRecords(void)
{
    int linkIndex;
    BattleSummonKjataTrailNode *curNode;
    BattleFxKjataTrailRecord *pTrailRecord;
    int i;
    BattleSummonKjataTrailNode *srcNode;

    curNode = &g_BattleSummonKjataNodeData[g_BattleSummonKjataTrailNodeCount];
    for (i = 0; i < g_BattleSummonKjataTrailNodeCount; i++) {
        curNode = (BattleSummonKjataTrailNode *)((char *)curNode - 0x14);
        linkIndex = curNode->branchIndex;
        if (linkIndex == 0) {
            pTrailRecord = (BattleFxKjataTrailRecord *)(*(unsigned char *)&curNode->resIndex * 0xC + (char *)&g_BattleSummonKjataLoadedResTable);
            pTrailRecord->angleA += (short)(rand() % 0x200 - 0x100);
            pTrailRecord->angleB += (short)(rand() % 0x200 - 0x100);
            pTrailRecord->angleC += (short)(rand() % 512 - 256);
            pTrailRecord->phaseX += (short)(SinFixed(pTrailRecord->angleC) << 8 >> 12);
            pTrailRecord->angleD += (short)(rand() % 0x20 - 0x10);
            pTrailRecord->phaseY += (short)(SinFixed(pTrailRecord->angleD) << 8 >> 12);
            curNode->randomSeed = rand() & 0xF;
            curNode->posZ += (short)(SinFixed(pTrailRecord->angleA) << 8 >> 12);
            curNode->swayOffset += (short)(SinFixed(pTrailRecord->angleB) << 8 >> 12);
            curNode->posX = (SinFixed(pTrailRecord->phaseX) * 0xFA >> 12) + 250;
            curNode->posY = (SinFixed(pTrailRecord->phaseY) * 0x96 >> 12) + 1350;
        } else {
            srcNode = &g_BattleSummonKjataNodeData[linkIndex];
            curNode->posZ = srcNode->posZ;
            curNode->swayOffset = srcNode->swayOffset;
            curNode->posX = srcNode->posX + 100;
            curNode->posY = srcNode->posY;
            curNode->randomSeed = *(unsigned char *)&curNode->randomSeed & 0x10 | *(unsigned char *)&srcNode->randomSeed & 0xF;
        }
    }
}

// Initializes shared effect vectors and three output arrays, then traverses trail records with
// nonzero predecessor links. For each such record writes two identical oscillating positions,
// corresponding quarter-scaled translated positions and three texture coordinates per copy derived
// from the record texture bits. Advances output/source pointers without bounds checks; the
// predecessor value gates inclusion but is not otherwise followed here.
// FUNCTION: FF7 0x004fc94d
void __cdecl BattleFx_SummonKjataBuildTrailTriangleArrays(void)
{
    int padWord[63]; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    int spareBlock[17]; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    int frameField[21]; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    int slotBlock[22]; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    int slotWords[17]; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    int emptyWords[7]; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    int padEntry[154]; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    Vec3sPacked *positionPtr;
    int cornerIdx;
    unsigned short texBits;
    int copyIndex;
    int trailIdx;
    short recFlags;
    BattleFxKjataTrailBranch *branch;
    Vec3sPacked *samplePtr;
    Vec3sPacked *triStart;
    int recOut;
    int padSlot; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */

    (g_BattleSummonKjataCentroid.x) = 0;
    g_BattleSummonKjataCentroid.y = 0xFDA8;
    (g_BattleSummonKjataUnused.auxVecX) = 0;
    g_BattleSummonKjataUnused.auxVecY = 600;
    (g_BattleSummonKjataScratchVec1.x) = 0xFC18;
    g_BattleSummonKjataScratchVec1.y = 0xFE0C;
    (g_BattleSummonKjataScratchVec2.x) = 0;
    g_BattleSummonKjataScratchVec2.y = 0xFE0C;
    g_BattleSummonKjataState = (Vec3sPacked *)&g_BattleSummonKjataNormalData2;
    samplePtr = g_BattleSummonKjataState;
    g_BattleSummonKjataCoord = (int)&g_BattleSummonKjataAnimationBlob;
    positionPtr = (Vec3sPacked *)(g_BattleSummonKjataCoord);
    triStart = (Vec3sPacked *)(g_BattleSummonKjataRotation);
    g_BattleSummonKjataScratchVector = (BattleSummonKjataTrailRecord *)(g_BattleSummonKjataCoord + 0x1A40);
    recOut = (int)g_BattleSummonKjataScratchVector;
    branch = (BattleFxKjataTrailBranch *)g_BattleSummonKjataNodeData;
    for (trailIdx = 0; trailIdx < g_BattleSummonKjataTrailNodeCount; trailIdx++) {
        if (branch->active != 0) {
            for (copyIndex = 0; copyIndex < 2; copyIndex++) {
                samplePtr->vx = branch->baseX + (SinFixed(branch->angle) * branch->length >> 12) + (SinFixed(branch->branchAngle) * branch->length >> 12);
                samplePtr->vy = branch->baseY;
                samplePtr->vz = branch->baseZ + (CosFixed(branch->angle) * branch->length >> 12) + (CosFixed(branch->branchAngle) * branch->length >> 12);
                positionPtr->vx = triStart->vx + (samplePtr->vx << 10 >> 12);
                positionPtr->vy = triStart->vy + (samplePtr->vy << 10 >> 12);
                positionPtr->vz = triStart->vz + (samplePtr->vz << 10 >> 12);
                recFlags = *(unsigned char *)&g_BattleSummonKjataNodeData[trailIdx].randomSeed;
                texBits = ((recFlags & 3) << 6) + ((recFlags & 4) << 12);
                for (cornerIdx = 0; cornerIdx < 3; cornerIdx++) {
                    ((BattleSummonKjataTrailRecord *)recOut)->colorIndex = *(unsigned short *)((char *)&g_BattleSummonKjataColorData + (copyIndex * 6 + cornerIdx * 2)) + texBits;
                    recOut += 2;
                }
                samplePtr = (Vec3sPacked *)((char *)samplePtr + 8);
                positionPtr = (Vec3sPacked *)((char *)positionPtr + 8);
                triStart = (Vec3sPacked *)((char *)triStart + 8);
            }
        }
        branch++;
    }
}

// Per-frame step of the current task slot. Unless g_BattleIsPaused is set: once the frame counter
// has reached 10 and while it is below 0x48, on every even step it allocates a
// BattleFx_SummonKjataBlackModelFlashTask slot with X and Y set to rand() % 400 - 200 and a scale of
// rand() % 96 + 32; at 0x48 or above it frees the slot. Every unpaused call advances the counter.
// FUNCTION: FF7 0x004fcc1c
void __cdecl BattleFx_SummonKjataBlackFlashSpawnTask(void)
{
    int stage;
    int padSlot; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    BattleTaskSlot *taskPtr;
    int unusedSpace; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    BattleFxKjataBlackModelFlashTask *flash;
    int intensity;

    taskPtr = BATTLE_CURRENT_TASK_SLOT;
    if (g_BattleIsPaused != 0) {
        return;
    }
    stage = taskPtr->frameCounter;
    if (stage < 10) { /* empty first arm: lib/codegen.h */
    } else {
        stage -= 10;
        if (stage < 62) {
            if (stage % 2 == 0) {
                flash = (BattleFxKjataBlackModelFlashTask *)BATTLE_NEW_TASK_SLOT(BattleFx_SummonKjataBlackModelFlashTask);
                flash->offsetX = rand() % 400 - 200;
                flash->offsetY = rand() % 400 - 200;
                if (DEAD_IN_RETAIL) {
                    intensity = 0x80;
                } else {
                    intensity = rand() % 96 + 32;
                }
                flash->flashLevel = intensity;
            }
        } else {
            taskPtr->ownerSlot = BATTLE_TASK_FREE;
        }
    }
    (taskPtr->frameCounter)++;
}

// Draws resource model 3 in the alternate draw chain with black color, uniform scale and slot X/Y
// translation. Age 0 has zero scale/intensity; ages 1 and 2 use the stored scale and intensity 0
// or 2048. Ages at least 3 retire and return before drawing; only age advancement is paused.
// FUNCTION: FF7 0x004fcd1d
void __cdecl BattleFx_SummonKjataBlackModelFlashTask(void)
{
    int scale;
    int age;
    int intensity;
    BattleFxKjataBlackFlash *pSlot;

    pSlot = (BattleFxKjataBlackFlash *)BATTLE_CURRENT_TASK_SLOT;
    g_BattleSummonKjataModelDescriptor.blackModelRequest = Gfx_ModelTableGetRenderObject(3, g_BattleSummonKjataTableCursor);
    age = pSlot->frameIndex;
    if (age < 1) {
        intensity = age << 12;
        scale = pSlot->flashLevel * intensity >> 12;
        g_BattleSummonKjataModelDescriptor.blackModelFlashWord = 0;
    } else {
        age--;
        if (age < 2) {
            intensity = (age << 12) / 2;
            scale = pSlot->flashLevel;
            g_BattleSummonKjataModelDescriptor.blackModelFlashWord = intensity;
        } else {
            pSlot->ownerSlot = BATTLE_TASK_FREE;
            return;
        }
    }
    g_BattleSummonKjataModelDescriptor.blackModelRot3 = scale;
    g_BattleSummonKjataModelDescriptor.blackModelRot2 = g_BattleSummonKjataModelDescriptor.blackModelRot3;
    g_BattleSummonKjataModelDescriptor.blackModelRot1 = g_BattleSummonKjataModelDescriptor.blackModelRot2;
    g_BattleSummonKjataModelDescriptor.blackModelTransformA = pSlot->transformA;
    g_BattleSummonKjataModelDescriptor.blackModelTransformB = pSlot->transformB;
    SetRotMatrix(&g_BattleSummonKjataModelDescriptor.blackModelRot1);
    SetTransMatrix(&g_BattleSummonKjataModelDescriptor.blackModelRot1);
    SetDrawColorRGB(0, 0, 0);
    g_BattleOverlayDrawListHead = BattleFx_SubmitModelDraw((BattleFxModelDraw *)&g_BattleSummonKjataModelDescriptor.blackModelRequest, g_BattleCurrentOrderingTable + BATTLE_OT_AFTER_SORTED_5, 0, g_BattleOverlayDrawListHead);
    if (g_BattleIsPaused == 0) {
        (pSlot->frameIndex)++;
    }
}

// For every packed triangle computes an edge cross product, repeatedly halves its components into
// the range -16384 through 16384, normalizes it and writes a short vector of length 2000 into the
// shared output array. The constant true branch makes the alternative modulo-zero expression
// unreachable. Retires the current slot after processing and does not check pause.
// FUNCTION: FF7 0x004fce71
void __cdecl BattleFx_SummonKjataComputeTriangleNormalsTask(void)
{
    Vec3sPacked *pVertB;
    BattleFxKjataTriangleOffsets *trianglePtr;
    Vec3sPacked *vertA;
    Vec3sPacked *pVertMid;
    int taskSlot;
    int triIndex;
    int baseAddr;
    short numberTris;
    int len;
    Vec3sPacked *pOutNormal;
    int lengthPick;

    taskSlot = (int)BATTLE_CURRENT_TASK_SLOT;
    if ((g_BattleSummonKjataCameraFlag3 & 1) == 0) {
        g_BattleSummonKjataCameraFlag3 |= 1;
        g_BattleSummonKjataNormalScratch = (struct BattleFxFragmentNormalScratch *)(Gfx_GetPsxScratchpadPtr(0));
    }
    baseAddr = (int)&g_BattleSummonKjataVertexData1.basePointer;
    trianglePtr = (BattleFxKjataTriangleOffsets *)(baseAddr + (((BattleSummonKjataVertexData1 *)&(g_BattleSummonKjataVertexData1.triangleOffset))->triangleOffset));
    g_BattleSummonKjataRotation = (int)&g_BattleSummonKjataNormalData1;
    pOutNormal = (Vec3sPacked *)(g_BattleSummonKjataRotation);
    numberTris = trianglePtr->vertexBOffset;
    trianglePtr = (BattleFxKjataTriangleOffsets *)((char *)trianglePtr + 4);
    for (triIndex = 0; triIndex < numberTris; triIndex++) {
        pVertB = (Vec3sPacked *)(baseAddr + trianglePtr->vertexBOffset);
        pVertMid = (Vec3sPacked *)(baseAddr + trianglePtr->normalOffset);
        vertA = (Vec3sPacked *)(baseAddr + trianglePtr->vertexAOffset);
        g_BattleSummonKjataNormalScratch->edgeAX = vertA->vx - pVertMid->vx;
        g_BattleSummonKjataNormalScratch->edgeAY = vertA->vy - pVertMid->vy;
        g_BattleSummonKjataNormalScratch->edgeAZ = vertA->vz - pVertMid->vz;
        g_BattleSummonKjataNormalScratch->edgeBX = pVertMid->vx - pVertB->vx;
        g_BattleSummonKjataNormalScratch->edgeBY = pVertMid->vy - pVertB->vy;
        g_BattleSummonKjataNormalScratch->edgeBZ = pVertMid->vz - pVertB->vz;
        CrossProductInt((VECTOR *)&g_BattleSummonKjataNormalScratch->edgeAX, (VECTOR *)&g_BattleSummonKjataNormalScratch->edgeBX, &g_BattleSummonKjataNormalScratch->crossX);
        while (g_BattleSummonKjataNormalScratch->crossX < -16384 || (g_BattleSummonKjataNormalScratch->crossX > 16384 || (g_BattleSummonKjataNormalScratch->crossY < -16384 || (g_BattleSummonKjataNormalScratch->crossY > 16384 || (g_BattleSummonKjataNormalScratch->crossZ < -16384 || g_BattleSummonKjataNormalScratch->crossZ > 16384))))) {
            g_BattleSummonKjataNormalScratch->crossX >>= 1;
            g_BattleSummonKjataNormalScratch->crossY >>= 1;
            g_BattleSummonKjataNormalScratch->crossZ >>= 1;
        }
        NormalizeVectorFixed(&g_BattleSummonKjataNormalScratch->crossX, &g_BattleSummonKjataNormalScratch->crossX);
        if (1 != 0) { /* Constant condition kept for /Od branch layout; see lib/codegen.h. */
            lengthPick = 2000;
        } else {
            lengthPick = rand() % 0 + 2000;
        }
        len = lengthPick;
        pOutNormal->vx = g_BattleSummonKjataNormalScratch->crossX * len >> 12;
        pOutNormal->vy = g_BattleSummonKjataNormalScratch->crossY * len >> 12;
        pOutNormal->vz = g_BattleSummonKjataNormalScratch->crossZ * len >> 12;
        trianglePtr = (BattleFxKjataTriangleOffsets *)((char *)trianglePtr + 0x10);
        pOutNormal = (Vec3sPacked *)((char *)pOutNormal + 8);
    }
    *(short *)taskSlot = 0xFFFF;
}

// Initializes scratch once and recomputes the combined matrix on every call. Ages 0 through 14
// render an eased transition with a disappearing Y rotation; ages 15 through 34 render the fixed
// mesh with four texture-state selections; ages 35 through 54 render a rotating, shrinking eased
// transition. Ages at least 55 retire and return. All rendering and state changes occur while
// paused, with only age advancement frozen.
// FUNCTION: FF7 0x004fd128
void __cdecl BattleFx_SummonKjataFragmentedMeshTask(void)
{
    int stage;
    int eased;
    int unusedSpace; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    BattleTaskSlot *taskPtr;
    int progress;
    int fadeAmount;
    int yaw;
    int halfFade;
    int fadeTail;

    taskPtr = BATTLE_CURRENT_TASK_SLOT;
    if ((g_BattleSummonKjataCameraFlag1 & 1) == 0) {
        g_BattleSummonKjataCameraFlag1 |= 1;
        g_BattleSummonKjataFragment = (struct BattleFxKjataFragment *)(Gfx_GetPsxScratchpadPtr(0));
    }
    MultiplyMatrix(&g_BattleSummonKjataBillboardMatrix, &g_BattleSummonKjataScaleFixed12, &g_BattleSummonKjataFragment->worldMatrix);
    stage = taskPtr->frameCounter;
    if (stage < 15) {
        progress = (stage << 12) / 15;
        eased = 0x1000 - BattleFx_KjataApplyCameraEasing(progress, 0xFFFFFD01);
        if (progress < 2048) {
            halfFade = 2048 - progress;
        } else {
            halfFade = 0;
        }
        fadeAmount = halfFade;
        if (progress >= 3072) {
            g_BattleSummonKjataFragment->offsetZ = 0;
            g_BattleSummonKjataFragment->offsetY = 0;
            g_BattleSummonKjataFragment->offsetX = 0;
        } else {
            yaw = 0x800 - (progress << 12) / 3072;
            g_BattleSummonKjataFragment->offsetX = UNFOLDED(0) >> 12;
            g_BattleSummonKjataFragment->offsetY = yaw << 12 >> 12;
            g_BattleSummonKjataFragment->offsetZ = UNFOLDED(0) >> 12;
        }
        RotMatrix((SVECTOR *)g_BattleSummonKjataFragment, (int *)&g_BattleSummonKjataFragment->localMatrix);
        g_BattleSummonKjataFragment->nextValue = (UNFOLDED(0) >> 12) + 0x1000;
        g_BattleSummonKjataFragment->value = g_BattleSummonKjataFragment->nextValue;
        g_BattleSummonKjataFragment->prevValue = g_BattleSummonKjataFragment->value;
        ScaleMatrix((int *)&g_BattleSummonKjataFragment->localMatrix, &g_BattleSummonKjataFragment->prevValue);
        Gfx_SetPsxPrimQuadState(9, 4, (GfxPsxSpriteQuadState *)(Gfx_ModelTableGetSpriteObject(24, g_BattleSummonKjataTableCursor)));
        Gfx_SetPsxPrimQuadState(9, 1, (GfxPsxSpriteQuadState *)(Gfx_ModelTableGetSpriteObject(25, g_BattleSummonKjataTableCursor)));
        g_BattleOverlayDrawListHead = BattleFx_SummonKjataDrawOffsetTriangles(&g_BattleSummonKjataModelDataDescriptors, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleOverlayDrawListHead, (struct Vec3sPacked *)(g_BattleSummonKjataCoord), g_BattleSummonKjataScratchVector, (short)eased, (short)fadeAmount, &g_BattleSummonKjataFragment->worldMatrix, (struct BattleFxOffsetTriMeshDesc *)&g_BattleSummonKjataFragment->localMatrix);
    } else {
        stage -= 15;
        if (stage < 20) {
            SetRotMatrix(&g_BattleSummonKjataFragment->worldMatrix);
            SetTransMatrix(&g_BattleSummonKjataFragment->worldMatrix);
            RefreshGlobalTransformState();
            Gfx_SetPsxPrimQuadState(9, 4, (GfxPsxSpriteQuadState *)(Gfx_ModelTableGetSpriteObject(24, g_BattleSummonKjataTableCursor)));
            Gfx_SetPsxPrimQuadState(9, 1, (GfxPsxSpriteQuadState *)(Gfx_ModelTableGetSpriteObject(25, g_BattleSummonKjataTableCursor)));
            Gfx_SetPsxPrimQuadState(0xB, 4, (GfxPsxSpriteQuadState *)(Gfx_ModelTableGetSpriteObject(26, g_BattleSummonKjataTableCursor)));
            Gfx_SetPsxPrimQuadState(0xB, 1, (GfxPsxSpriteQuadState *)(Gfx_ModelTableGetSpriteObject(27, g_BattleSummonKjataTableCursor)));
            g_BattleOverlayDrawListHead = BattleFx_SummonKjataDrawPsxMesh(&g_BattleSummonKjataModelDataDescriptors, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleOverlayDrawListHead);
        } else {
            stage -= 20;
            if (stage < 20) {
                progress = (stage << 12) / 20;
                eased = BattleFx_KjataApplyCameraEasing(progress, 0x2FF);
                if (progress < 2048) {
                    fadeTail = 0;
                } else {
                    fadeTail = progress * 2 - 4096;
                }
                fadeAmount = fadeTail;
                g_BattleSummonKjataFragment->offsetX = progress << 12 >> 12;
                g_BattleSummonKjataFragment->offsetY = progress << 13 >> 12;
                g_BattleSummonKjataFragment->offsetZ = UNFOLDED(0) >> 12;
                RotMatrix((SVECTOR *)g_BattleSummonKjataFragment, (int *)&g_BattleSummonKjataFragment->localMatrix);
                g_BattleSummonKjataFragment->nextValue = (fadeAmount * -0x800 /* 0.5 */ >> 12) + 0x1000;
                g_BattleSummonKjataFragment->value = g_BattleSummonKjataFragment->nextValue;
                g_BattleSummonKjataFragment->prevValue = g_BattleSummonKjataFragment->value;
                ScaleMatrix((int *)&g_BattleSummonKjataFragment->localMatrix, &g_BattleSummonKjataFragment->prevValue);
                Gfx_SetPsxPrimQuadState(9, 4, (GfxPsxSpriteQuadState *)(Gfx_ModelTableGetSpriteObject(24, g_BattleSummonKjataTableCursor)));
                Gfx_SetPsxPrimQuadState(9, 1, (GfxPsxSpriteQuadState *)(Gfx_ModelTableGetSpriteObject(25, g_BattleSummonKjataTableCursor)));
                g_BattleOverlayDrawListHead = BattleFx_SummonKjataDrawOffsetTrianglesWithSprites(&g_BattleSummonKjataModelDataDescriptors, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleOverlayDrawListHead, (struct Vec3sPacked *)(g_BattleSummonKjataRotation), (short)eased, (short)fadeAmount, &g_BattleSummonKjataFragment->worldMatrix, (struct BattleFxOffsetTriMeshDesc *)&g_BattleSummonKjataFragment->localMatrix);
            } else {
                taskPtr->ownerSlot = BATTLE_TASK_FREE;
                return;
            }
        }
    }
    if (g_BattleIsPaused == 0) {
        (taskPtr->frameCounter)++;
    }
}

// Processes packed triangles by subtracting each centroid from its vertices and translating it by a
// per-triangle vector scaled by scale. Combines matrices and transforms the local triangle, skips
// transform flags 0x60000, then submits a texture primitive shaded by shade and, when shade is
// nonzero, a complementary shaded overlay using the parallel texture-coordinate array. Returns the
// render-state pointer; reserved2 through reserved4 are unused here.
// FUNCTION: FF7 0x004fd5e6
int __cdecl BattleFx_SummonKjataDrawOffsetTriangles(BattleFxKjataDraw *draw, int reserved2, int reserved3, int reserved4, Vec3sPacked *positions, BattleSummonKjataTrailRecord *trailRecords, short scale, short shade, void *worldMatrix, struct BattleFxOffsetTriMeshDesc *translation)
{
    Vec3sPacked *vertA;
    Vec3sPacked *vertB;
    int color[2];
    int count;
    int capFlags[2];
    int index;
    int bytes;
    int matrixBuffer;
    int padField; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    BattleFxKjataOffsetPacket *packet;
    int unused; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    Vec3sPacked *vertC;
    int workMeshBase;
    unsigned short polyAttrib;
    BattleFxKjataOffsetTriangle *pTriangle;
    BattleFxKjataSpriteTriangle *triRecPointer;

    SetDrawColorRGB(0, 0, 0);
    pTriangle = (BattleFxKjataOffsetTriangle *)Gfx_GetPsxScratchpadPtr(0xC0);
    matrixBuffer = (int)pTriangle + 0x28;
    workMeshBase = draw->meshData + 4;
    triRecPointer = (BattleFxKjataSpriteTriangle *)(workMeshBase + *(int *)draw->meshData);
    packet = (BattleFxKjataOffsetPacket *)Gfx_GetPsxPacketScratchPtr();
    count = triRecPointer->flags;
    triRecPointer = (BattleFxKjataSpriteTriangle *)((char *)triRecPointer + 2);
    polyAttrib = triRecPointer->flags & 0x19F | draw->polyFlags;
    triRecPointer = (BattleFxKjataSpriteTriangle *)((char *)triRecPointer + 2);
    vertA = (Vec3sPacked *)(workMeshBase + triRecPointer->flags);
    vertB = (Vec3sPacked *)(workMeshBase + triRecPointer->vertexBOffset);
    vertC = (Vec3sPacked *)(workMeshBase + triRecPointer->vertexCOffset);
    for (index = 0; index < count; index++) {
        pTriangle->centroidX = (vertA->vx + vertB->vx + vertC->vx) / 3;
        pTriangle->centroidY = (vertA->vy + vertB->vy + vertC->vy) / 3;
        pTriangle->centroidZ = (vertA->vz + vertB->vz + vertC->vz) / 3;
        pTriangle->v0X = vertA->vx - pTriangle->centroidX;
        pTriangle->v0Y = vertA->vy - pTriangle->centroidY;
        pTriangle->v0Z = vertA->vz - pTriangle->centroidZ;
        pTriangle->v1X = vertB->vx - pTriangle->centroidX;
        pTriangle->v1Y = vertB->vy - pTriangle->centroidY;
        pTriangle->v1Z = vertB->vz - pTriangle->centroidZ;
        pTriangle->v2X = vertC->vx - pTriangle->centroidX;
        pTriangle->v2Y = vertC->vy - pTriangle->centroidY;
        pTriangle->v2Z = vertC->vz - pTriangle->centroidZ;
        translation->transX = pTriangle->centroidX + (positions->vx * scale >> 12);
        translation->transY = pTriangle->centroidY + (positions->vy * scale >> 12);
        translation->transZ = pTriangle->centroidZ + (positions->vz * scale >> 12);
        positions = (Vec3sPacked *)((char *)positions + 8);
        MultiplyMatrix(worldMatrix, translation, (void *)matrixBuffer);
        SetRotMatrix((void *)matrixBuffer);
        SetTransMatrix((void *)matrixBuffer);
        RefreshGlobalTransformState();
        StoreDeferredDrawArgs(pTriangle, (char *)pTriangle + 8, (char *)pTriangle + 0x10);
        ApplyDeferredDrawArgs();
        vertA = (Vec3sPacked *)(workMeshBase + triRecPointer[1].flags);
        vertB = (Vec3sPacked *)(workMeshBase + triRecPointer[1].vertexBOffset);
        vertC = (Vec3sPacked *)(workMeshBase + triRecPointer[1].vertexCOffset);
        Gfx_PsxStoreClearFlag(capFlags);
        if ((capFlags[0] & 0x60000) == 0) {
            packet->tag = 0x7000000;
            Gfx_ReadTransformOrderingDepth2(&bytes);
            packet->polyAttrib = polyAttrib;
            color[0] = triRecPointer->color;
            color[0] = color[0] | color[0] << 8 | color[0] << 16;
            Gfx_ShadePsxVertexColor((CVECTOR *)color, shade, (CVECTOR *)color);
            packet->colorCmd = color[0] | 0x26000000;
            packet->packedWord = triRecPointer->packedWord;
            packet->vertexOffsetA = triRecPointer->vertexOffsetA;
            packet->vertexOffsetB = triRecPointer->vertexOffsetB;
            Gfx_DrawPsxPrimitive(packet);
            if (shade != 0) {
                packet->tag = 0x7000000;
                packet->polyAttrib = 0x2C;
                color[0] = 0x808080;
                Gfx_ShadePsxVertexColor((CVECTOR *)color, 0x1000 - shade, (CVECTOR *)color);
                packet->colorCmd = color[0] | 0x26000000;
                packet->packedWord = trailRecords->colorIndex | 0x78080000;
                packet->vertexOffsetA = trailRecords->vertexOffsetA;
                packet->vertexOffsetB = trailRecords->vertexOffsetB;
                Gfx_DrawPsxPrimitive(packet);
            }
        }
        triRecPointer++;
        trailRecords++;
    }
    return (int)packet;
}

// Processes packed triangles with centroid-relative vertices and translations offset by the
// corresponding vector times scale. For triangles without transform flags 0x60000, draws a textured
// primitive shaded by shade; even-numbered triangles additionally submit resource sprite 7 when
// shade is nonzero using a diagonal matrix derived from twice shade. Returns the updated render
// pointer. reserved2 through reserved4 are unused here.
// FUNCTION: FF7 0x004fda2f
int __cdecl BattleFx_SummonKjataDrawOffsetTrianglesWithSprites(BattleFxKjataDraw *draw, int reserved2, int reserved3, int reserved4, Vec3sPacked *offsets, short scale, short shade, void *worldMatrix, struct BattleFxOffsetTriMeshDesc *translation)
{
    Vec3sPacked *vertA;
    int meshOrigin;
    unsigned short polyFlagMask;
    int color[2];
    int capFlags[2];
    int index;
    int bytes;
    BattleRotationMatrix *matrixBuffer;
    int padField; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    BattleFxKjataSpritePacket *packet;
    Vec3sPacked *vertB;
    int unused; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    int count;
    Vec3sPacked *vertC;
    BattleFxKjataOffsetTriangle *pTriangle;
    BattleFxKjataSpriteTriangle *triRecPointer;

    g_BattleSummonKjataOffsetVector.spriteOffsetX = Gfx_ModelTableGetLoadedRecord(7, g_BattleSummonKjataTableCursor);
    g_BattleSummonKjataOffsetVector.spriteOffsetY = Gfx_ModelTableGetSpriteObject(7, g_BattleSummonKjataTableCursor);
    SetDrawColorRGB(0, 0, 0);
    pTriangle = (BattleFxKjataOffsetTriangle *)Gfx_GetPsxScratchpadPtr(0xC0);
    matrixBuffer = (BattleRotationMatrix *)((int)pTriangle + 0x28);
    meshOrigin = draw->meshData + 4;
    triRecPointer = (BattleFxKjataSpriteTriangle *)(meshOrigin + *(int *)draw->meshData);
    packet = (BattleFxKjataSpritePacket *)Gfx_GetPsxPacketScratchPtr();
    count = triRecPointer->flags;
    triRecPointer = (BattleFxKjataSpriteTriangle *)((char *)triRecPointer + 2);
    polyFlagMask = triRecPointer->flags & 0x19F | draw->polyFlags;
    triRecPointer = (BattleFxKjataSpriteTriangle *)((char *)triRecPointer + 2);
    vertA = (Vec3sPacked *)(meshOrigin + triRecPointer->flags);
    vertB = (Vec3sPacked *)(meshOrigin + triRecPointer->vertexBOffset);
    vertC = (Vec3sPacked *)(meshOrigin + triRecPointer->vertexCOffset);
    for (index = 0; index < count; index++) {
        pTriangle->centroidX = (vertA->vx + vertB->vx + vertC->vx) / 3;
        pTriangle->centroidY = (vertA->vy + vertB->vy + vertC->vy) / 3;
        pTriangle->centroidZ = (vertA->vz + vertB->vz + vertC->vz) / 3;
        pTriangle->v0X = vertA->vx - pTriangle->centroidX;
        pTriangle->v0Y = vertA->vy - pTriangle->centroidY;
        pTriangle->v0Z = vertA->vz - pTriangle->centroidZ;
        pTriangle->v1X = vertB->vx - pTriangle->centroidX;
        pTriangle->v1Y = vertB->vy - pTriangle->centroidY;
        pTriangle->v1Z = vertB->vz - pTriangle->centroidZ;
        pTriangle->v2X = vertC->vx - pTriangle->centroidX;
        pTriangle->v2Y = vertC->vy - pTriangle->centroidY;
        pTriangle->v2Z = vertC->vz - pTriangle->centroidZ;
        translation->transX = pTriangle->centroidX + (offsets->vx * scale >> 12);
        translation->transY = pTriangle->centroidY + (offsets->vy * scale >> 12);
        translation->transZ = pTriangle->centroidZ + (offsets->vz * scale >> 12);
        offsets = (Vec3sPacked *)((char *)offsets + 8);
        MultiplyMatrix(worldMatrix, translation, matrixBuffer);
        SetRotMatrix((void *)matrixBuffer);
        SetTransMatrix(matrixBuffer);
        RefreshGlobalTransformState();
        StoreDeferredDrawArgs(pTriangle, (char *)pTriangle + 8, (char *)pTriangle + 0x10);
        ApplyDeferredDrawArgs();
        vertA = (Vec3sPacked *)(meshOrigin + triRecPointer[1].flags);
        vertB = (Vec3sPacked *)(meshOrigin + triRecPointer[1].vertexBOffset);
        vertC = (Vec3sPacked *)(meshOrigin + triRecPointer[1].vertexCOffset);
        Gfx_PsxStoreClearFlag(capFlags);
        if ((capFlags[0] & 0x60000) == 0) {
            packet->tag = 0x7000000;
            Gfx_ReadTransformOrderingDepth2(&bytes);
            packet->polyFlagMask = polyFlagMask;
            color[0] = triRecPointer->color;
            color[0] = color[0] | color[0] << 8 | color[0] << 16;
            Gfx_ShadePsxVertexColor((CVECTOR *)color, shade, (CVECTOR *)color);
            packet->command = color[0] | 0x26000000;
            packet->packedWord = triRecPointer->packedWord;
            packet->vertexOffsetA = triRecPointer->vertexOffsetA;
            packet->vertexOffsetB = triRecPointer->vertexOffsetB;
            Gfx_DrawPsxPrimitive(packet);
            if (shade != 0 && (index & 1) == 0) {
                matrixBuffer->m22 = shade << 13 >> 12;
                matrixBuffer->m11 = matrixBuffer->m22;
                matrixBuffer->m00 = matrixBuffer->m11;
                matrixBuffer->m21 = 0;
                matrixBuffer->m20 = 0;
                matrixBuffer->m12 = 0;
                matrixBuffer->m10 = 0;
                matrixBuffer->m02 = 0;
                matrixBuffer->m01 = 0;
                SetRotMatrix((void *)matrixBuffer);
                RefreshGlobalTransformState();
                packet = (BattleFxKjataSpritePacket *)(BattleFx_SubmitSpriteDraw(&g_BattleSummonKjataOffsetVector.spriteOffsetX, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, (int)packet));
            }
        }
        triRecPointer++;
    }
    return (int)packet;
}

// Walks four packed primitive sections, transforms referenced vertices, skips transform flags
// 0x60000 and applies facing acceptance, optional color shading and flag-8 translucency before
// drawing textured triangles/quads and colored triangles/quads. The first section requires a
// strictly positive facing result, later sections accept zero. In the first section with flag 0x80
// clear, its color uses local t before this path initializes it, so the reconstructed color is
// indeterminate. Returns the render-state pointer.
// FUNCTION: FF7 0x004fdec0
int __cdecl BattleFx_SummonKjataDrawPsxMesh(BattleFxKjataDraw *kjataDraw, int orderingTable, int depthShift, int packetCursor)
{
    int vertA;
    int vertB;
    BattleFxKjataPsxPacket *workTriPrim;
    int color;
    int padGap; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    int capFlags;
    BattleFxKjataMeshCursor src;
    BattleFxKjataPrim *status;
    int numSize;
    BattleFxKjataPrim *primB;
    int padField; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    int unused; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    int count;
    int vertC;
    int workMeshBase;
    unsigned short bits;
    int facing;
    BattleFxKjataPsxPacket *prevPrim;
    int index;

    workMeshBase = kjataDraw->meshData + 4;
    src.addr = workMeshBase + *(int *)kjataDraw->meshData;
    status = (BattleFxKjataPrim *)Gfx_GetPsxPacketScratchPtr();
    count = src.stream->vertAOffset;
    src.addr += 2;
    bits = src.stream->vertAOffset & 0x19F | kjataDraw->polyFlags;
    src.addr += 2;
    vertA = workMeshBase + src.stream->vertAOffset;
    vertB = workMeshBase + src.stream->vertBOffset;
    vertC = workMeshBase + src.stream->vertCOffset;
    for (index = 0; index < count; index++) {
        StoreDeferredDrawArgs((void *)vertA, (void *)vertB, (void *)vertC);
        ApplyDeferredDrawArgs();
        vertA = workMeshBase + src.stream->vertAltOffset;
        vertB = workMeshBase + src.stream->vertDOffset;
        vertC = workMeshBase + src.stream->vertEOffset;
        Gfx_PsxStoreClearFlag(&capFlags);
        if ((capFlags & 0x60000) == 0) {
            if ((kjataDraw->flags & BATTLE_FX_BZ_MORPH_DOUBLE_SIDED) != 0) {
                facing = 1;
            } else {
                Gfx_PsxStoreFrontFacing(&facing);
            }
            if (facing > 0) {
                status->tag = 0x7000000;
                Gfx_ReadTransformOrderingDepth2(&numSize);
                status->primWord = src.stream->primWord;
                status->cmdWord = src.stream->cmdWord;
                status->attrWord = src.stream->attrWord;
                status->bits = bits;
                if ((kjataDraw->flags & BATTLE_FX_BZ_MORPH_FACE_GREY) != 0) {
                    color = src.stream->resourceOffset & 0xFF;
                    color = color << 0x10 | 0x24000000 | color << 8 | color;
                    if (kjataDraw->vertexShade != 0) {
                        Gfx_ShadePsxVertexColor((CVECTOR *)&color, kjataDraw->vertexShade, &status->color);
                        status->colorCode = 0x24;
                    } else {
                        status->colorCmd = color;
                    }
                } else {
                    status->colorCmd = color << 0x10 | 0x24000000 | color << 8 | color;
                }
                if ((kjataDraw->flags & BATTLE_FX_BZ_MORPH_SEMI_TRANSPARENT) != 0) {
                    status->colorCode |= 2;
                }
                Gfx_DrawPsxPrimitive(status);
            }
        }
        src.addr += 0x10;
    }
    count = src.stream->vertAOffset;
    src.addr += 4;
    primB = (BattleFxKjataPrim *)status;
    vertA = workMeshBase + src.stream->vertAOffset;
    vertB = workMeshBase + src.stream->vertBOffset;
    vertC = workMeshBase + src.stream->vertCOffset;
    for (index = 0; index < count; index++) {
        StoreDeferredDrawArgs((void *)vertA, (void *)vertB, (void *)vertC);
        ApplyDeferredDrawArgs();
        vertA = workMeshBase + src.stream->vertEOffset;
        vertB = workMeshBase + src.stream->vertFOffset;
        vertC = workMeshBase + src.stream->vertGOffset;
        Gfx_PsxStoreClearFlag(&capFlags);
        if ((capFlags & 0x60000) == 0) {
            if ((kjataDraw->flags & BATTLE_FX_BZ_MORPH_DOUBLE_SIDED) != 0) {
                facing = 1;
            } else {
                Gfx_PsxStoreFrontFacing(&facing);
            }
            if (facing >= 0) {
                SetPendingResourceHandle((GfxPsxShortVertexSlot *)(workMeshBase + src.stream->resourceOffset));
                ApplyPendingResourceHandle();
                Gfx_ReadTransformOrderingDepth2(&numSize);
                primB->tag = 0x9000000;
                primB->primWord = src.stream->primWord;
                primB->cmdWord = src.stream->cmdWord;
                primB->attrWord = src.stream->attrWord;
                primB->vertAltOffset = src.stream->vertAltOffset;
                primB->bits = bits;
                if ((kjataDraw->flags & BATTLE_FX_BZ_MORPH_FACE_GREY) != 0) {
                    color = src.stream->vertDOffset & 0xFF;
                    color = color << 0x10 | 0x2C000000 | color << 8 | color;
                    if (kjataDraw->vertexShade != 0) {
                        Gfx_ShadePsxVertexColor((CVECTOR *)&color, kjataDraw->vertexShade, &primB->color);
                        primB->colorCode = 0x2C;
                    } else {
                        primB->colorCmd = color;
                    }
                } else {
                    color = kjataDraw->vertexShade & 0xFF;
                    primB->colorCmd = color << 0x10 | 0x2C000000 | color << 8 | color;
                }
                if ((kjataDraw->flags & BATTLE_FX_BZ_MORPH_SEMI_TRANSPARENT) != 0) {
                    primB->colorCode |= 2;
                }
                Gfx_DrawPsxPrimitive(primB);
            }
        }
        src.addr += 0x14;
    }
    count = src.stream->vertAOffset;
    src.addr += 4;
    workTriPrim = (BattleFxKjataPsxPacket *)primB;
    vertA = workMeshBase + src.stream->vertAOffset;
    vertB = workMeshBase + src.stream->vertBOffset;
    vertC = workMeshBase + src.stream->vertCOffset;
    for (index = 0; index < count; index++) {
        StoreDeferredDrawArgs((void *)vertA, (void *)vertB, (void *)vertC);
        ApplyDeferredDrawArgs();
        vertA = workMeshBase + src.stream->vertEOffset;
        vertB = workMeshBase + src.stream->vertFOffset;
        vertC = workMeshBase + src.stream->vertGOffset;
        Gfx_PsxStoreClearFlag(&capFlags);
        if ((capFlags & 0x60000) == 0) {
            if ((kjataDraw->flags & BATTLE_FX_BZ_MORPH_DOUBLE_SIDED) != 0) {
                facing = 1;
            } else {
                Gfx_PsxStoreFrontFacing(&facing);
            }
            if (facing >= 0) {
                workTriPrim->tag = 0x6000000;
                Gfx_ReadTransformOrderingDepth2(&numSize);
                if (kjataDraw->vertexShade != 0) {
                    Gfx_ShadePsxTriVertexColors((CVECTOR *)(src.addr + 8), (CVECTOR *)(src.addr + 0xC), (CVECTOR *)(src.addr + 0x10), kjataDraw->vertexShade, &workTriPrim->color0, &workTriPrim->color1, &workTriPrim->color2);
                } else {
                    workTriPrim->primWord = src.stream->primWord;
                    workTriPrim->headerWord = src.record->headerWord;
                    workTriPrim->colorWord = src.record->colorWord;
                }
                if ((kjataDraw->flags & BATTLE_FX_BZ_MORPH_SEMI_TRANSPARENT) != 0) {
                    workTriPrim->code |= 2;
                }
                Gfx_DrawPsxPrimitive(workTriPrim);
            }
        }
        src.addr += 0x14;
    }
    count = src.stream->vertAOffset;
    src.addr += 4;
    prevPrim = (BattleFxKjataPsxPacket *)workTriPrim;
    vertA = workMeshBase + src.stream->vertAOffset;
    vertB = workMeshBase + src.stream->vertBOffset;
    vertC = workMeshBase + src.stream->vertCOffset;
    for (index = 0; index < count; index++) {
        StoreDeferredDrawArgs((void *)vertA, (void *)vertB, (void *)vertC);
        ApplyDeferredDrawArgs();
        vertA = workMeshBase + src.stream->vertGOffset;
        vertB = workMeshBase + src.stream->nextVertBOffset;
        vertC = workMeshBase + src.stream->nextVertCOffset;
        Gfx_PsxStoreClearFlag(&capFlags);
        if ((capFlags & 0x60000) == 0) {
            if ((kjataDraw->flags & BATTLE_FX_BZ_MORPH_DOUBLE_SIDED) != 0) {
                facing = 1;
            } else {
                Gfx_PsxStoreFrontFacing(&facing);
            }
            if (facing >= 0) {
                SetPendingResourceHandle((GfxPsxShortVertexSlot *)(workMeshBase + src.stream->resourceOffset));
                ApplyPendingResourceHandle();
                Gfx_ReadTransformOrderingDepth2(&numSize);
                prevPrim->tag = 0x8000000;
                if (kjataDraw->vertexShade != 0) {
                    Gfx_ShadePsxTriVertexColors((CVECTOR *)(src.addr + 8), (CVECTOR *)(src.addr + 0xC), (CVECTOR *)(src.addr + 0x10), kjataDraw->vertexShade, &prevPrim->color0, &prevPrim->color1, &prevPrim->color2);
                    Gfx_ShadePsxVertexColor((CVECTOR *)(src.addr + 0x14), kjataDraw->vertexShade, &prevPrim->color3);
                } else {
                    prevPrim->primWord = src.stream->primWord;
                    prevPrim->headerWord = src.record->headerWord;
                    prevPrim->colorWord = src.record->colorWord;
                    prevPrim->vertexColor3 = src.record->vertexColor3;
                }
                if ((kjataDraw->flags & BATTLE_FX_BZ_MORPH_SEMI_TRANSPARENT) != 0) {
                    prevPrim->code |= 2;
                }
                Gfx_DrawPsxPrimitive(prevPrim);
            }
        }
        src.addr += 0x18;
    }
    return (int)prevPrim;
}

// Spawner for the current effect slot (its record in g_BattleTaskSlotBuffer.mainSlots), returning
// while g_BattleIsPaused is set. Each frame it allocates three
// BattleFx_SummonKjataBlackModelGrowingTask slots with posX 0, posY 0xFC18 (-0x3E8), posZ 0, rotX =
// rand() % 1024 + 256, randomValue = rand() & 0xFFF and rotZ 0. The DEAD_IN_RETAIL branch, which
// would set rotX to 0x500, is dead in retail. The frame counter timer advances each frame, and the
// slot retires once it reaches 5 or more.
// FUNCTION: FF7 0x004fe6cc
void __cdecl BattleFx_SummonKjataSpawnBlackModelsTask(void)
{
    BattleFxKjataBlackModelSpawnSlot *modelPtr;
    int modelIndex;
    BattleFxKjataScalingModelsTask *taskPtr;
    int tilt;

    taskPtr = (BattleFxKjataScalingModelsTask *)BATTLE_CURRENT_TASK_SLOT;
    if (g_BattleIsPaused != 0) {
        return;
    }
    for (modelIndex = 0; modelIndex < 3; modelIndex++) {
        modelPtr = (BattleFxKjataBlackModelSpawnSlot *)BATTLE_NEW_TASK_SLOT(BattleFx_SummonKjataBlackModelGrowingTask);
        modelPtr->posX = 0;
        modelPtr->posY = 0xFC18;
        modelPtr->posZ = 0;
        if (DEAD_IN_RETAIL) {
            tilt = 0x500;
        } else {
            tilt = rand() % 1024 + 256;
        }
        modelPtr->rotX = tilt;
        modelPtr->randomValue = rand() & 0xFFF;
        modelPtr->rotZ = 0;
    }
    (taskPtr->timer)++;
    if (taskPtr->timer >= 5) {
        taskPtr->stepIndex = 0xFFFF;
    }
}

// Draws resource model 4 with black color and slot rotation/position combined with the effect
// matrix. Ages 0 through 2 grow X scale toward 16384 while Y/Z remain 16384; ages 3 through 5 hold
// scale and increase intensity from 0 toward 4096. Ages at least 6 retire and return before
// drawing; only age advancement is paused.
// FUNCTION: FF7 0x004fe7c5
void __cdecl BattleFx_SummonKjataBlackModelGrowingTask(void)
{
    int frameCount;
    BattleFxKjataBlackModelGrowSlot *task;
    int ratio;

    task = (BattleFxKjataBlackModelGrowSlot *)BATTLE_CURRENT_TASK_SLOT;
    if ((g_BattleSummonKjataBlackModelInitFlag & 1) == 0) {
        g_BattleSummonKjataBlackModelInitFlag |= 1;
        g_BattleSummonKjataSpinningScratch = (BattleFxKjataBlackGrowState *)Gfx_GetPsxScratchpadPtr(0);
    }
    g_BattleSummonKjataModelDescriptor.growingModelDraw = Gfx_ModelTableGetRenderObject(4, g_BattleSummonKjataTableCursor);
    g_BattleSummonKjataSpinningScratch->scaleZ = 0x4000 /* 4.0 */;
    g_BattleSummonKjataSpinningScratch->scaleY = 0x4000 /* 4.0 */;
    frameCount = task->frameCount;
    if (frameCount < 3) {
        ratio = (frameCount << 12) / 3;
        g_BattleSummonKjataSpinningScratch->scaleX = ratio << 14 >> 12;
        g_BattleSummonKjataModelDescriptor.growingModelParam = 0;
    } else {
        frameCount -= 3;
        if (frameCount < 3) {
            ratio = (frameCount << 12) / 3;
            g_BattleSummonKjataSpinningScratch->scaleX = 0x4000 /* 4.0 */;
            g_BattleSummonKjataModelDescriptor.growingModelParam = ratio;
        } else {
            task->stepIndex = 0xFFFF;
            return;
        }
    }
    RotMatrix(&task->angles, (int *)&g_BattleSummonKjataSpinningScratch->matrix);
    g_BattleSummonKjataSpinningScratch->matrix.t[0] = task->posX;
    g_BattleSummonKjataSpinningScratch->matrix.t[1] = task->posY;
    g_BattleSummonKjataSpinningScratch->matrix.t[2] = task->posZ;
    ScaleMatrix(&g_BattleSummonKjataSpinningScratch->matrix, g_BattleSummonKjataSpinningScratch);
    MultiplyMatrix(&g_BattleSummonKjataBillboardMatrix, &g_BattleSummonKjataSpinningScratch->matrix, &g_BattleSummonKjataSpinningScratch->matrix);
    SetRotMatrix(&g_BattleSummonKjataSpinningScratch->matrix);
    SetTransMatrix(&g_BattleSummonKjataSpinningScratch->matrix);
    SetDrawColorRGB(0, 0, 0);
    g_BattleOverlayDrawListHead = BattleFx_SubmitModelDraw((BattleFxModelDraw *)&g_BattleSummonKjataModelDescriptor.growingModelDraw, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleOverlayDrawListHead);
    if (g_BattleIsPaused == 0) {
        (task->frameCount)++;
    }
}

// Two-phase scale/offset tick on the current task slot. Loads the model of
// g_BattleSummonKjataModelDescriptor from Gfx_ModelTableGetRenderObject(3, g_BattleSummonKjataTableCursor). For
// counters 0..4 it computes f = counter*0x1000/5, a scale of (f*0x5800 >> 12) + 0x800 and an offset
// of 0; for counters 5..9 the scale is 0x6000 and the offset is f; past that it frees the slot and
// returns. It then calls SetDrawColorRGB(0,0,0), stores the offset in the descriptor, positions the
// model with BattleFx_SummonKjataInstallSpriteMatrix(the slot's position, scale, 0), submits it after
// the sorted entries of g_BattleCurrentOrderingTable, and advances the counter unless g_BattleIsPaused is set.
// FUNCTION: FF7 0x004fe9b0
void __cdecl BattleFx_SummonKjataBlackModelExpandingTask(void)
{
    int scale;
    int frameCount;
    BattleTaskSlot *task;
    int fadeOffset;
    int ratio;

    task = BATTLE_CURRENT_TASK_SLOT;
    ((BattleSummonKjataModelDescriptor *)&g_BattleSummonKjataModelDescriptor)->modelRecord = Gfx_ModelTableGetRenderObject(3, g_BattleSummonKjataTableCursor);
    frameCount = task->frameCounter;
    if (frameCount < 5) {
        ratio = (frameCount << 12) / 5;
        scale = ((ratio * 0x5800) >> 12) + 0x800;
        fadeOffset = 0;
    } else {
        frameCount -= 5;
        if (frameCount < 5) {
            ratio = (frameCount << 12) / 5;
            scale = 0x6000 /* 6.0 */;
            fadeOffset = ratio;
        } else {
            task->ownerSlot = BATTLE_TASK_FREE;
            return;
        }
    }
    SetDrawColorRGB(0, 0, 0);
    ((BattleSummonKjataModelDescriptor *)&g_BattleSummonKjataModelDescriptor)->fadeLevel = fadeOffset;
    BattleFx_SummonKjataInstallSpriteMatrix(task->data, (short)scale, 0);
    g_BattleOverlayDrawListHead = BattleFx_SubmitModelDraw((BattleFxModelDraw *)(((int)&g_BattleSummonKjataModelDescriptor + 80)), g_BattleCurrentOrderingTable + BATTLE_OT_AFTER_SORTED_5, 0, g_BattleOverlayDrawListHead);
    if (g_BattleIsPaused == 0) {
        (task->frameCounter)++;
    }
}

// Lazily acquires data block zero and selects sprite field seven. For counters below twenty-five
// derives a decreasing eased fraction, composes shared matrices into the data block and builds a
// zero-rotation matrix before calling BattleFx_SummonKjataDrawTriangleFragmentSprites with those matrices and resource pointer. At
// twenty-five or above retires before drawing even while paused; otherwise advances only when
// unpaused.
// FUNCTION: FF7 0x004feace
void __cdecl BattleFx_SummonKjataFragmentSpritesTask(void)
{
    int stage;
    int eased;
    BattleTaskSlot *taskPtr;
    int progress;

    taskPtr = BATTLE_CURRENT_TASK_SLOT;
    if ((g_BattleSummonKjataFragmentSpritesInitFlag & 1) == 0) {
        g_BattleSummonKjataFragmentSpritesInitFlag |= 1;
        g_BattleSummonKjataBeamScratch = (struct BattleFxTimelineState *)(Gfx_GetPsxScratchpadPtr(0));
    }
    g_BattleSummonKjataModelDescriptor.fragmentRequest = Gfx_ModelTableGetLoadedRecord(7, g_BattleSummonKjataTableCursor);
    g_BattleSummonKjataModelDescriptor.fragmentSpriteAux = Gfx_ModelTableGetSpriteObject(7, g_BattleSummonKjataTableCursor);
    stage = taskPtr->frameCounter;
    if (stage < 25) {
        progress = (stage << 12) / 25;
        eased = 0x1000 - BattleFx_KjataApplyCameraEasing(progress, 0xFFFFFE80);
    } else {
        taskPtr->ownerSlot = BATTLE_TASK_FREE;
        return;
    }
    MultiplyMatrix(&g_BattleSummonKjataBillboardMatrix, &g_BattleSummonKjataScaleFixed12, (void *)(((int)g_BattleSummonKjataBeamScratch) + 8));
    g_BattleSummonKjataBeamScratch->vecX = 0;
    g_BattleSummonKjataBeamScratch->wheelAngle = 0;
    g_BattleSummonKjataBeamScratch->spinSpeed = 0;
    RotMatrix((SVECTOR *)((int)g_BattleSummonKjataBeamScratch), (char *)g_BattleSummonKjataBeamScratch + 0x26);
    g_BattleOverlayDrawListHead = BattleFx_SummonKjataDrawTriangleFragmentSprites(&g_BattleSummonKjataModelDataDescriptors, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleOverlayDrawListHead, (struct Vec3sPacked *)(g_BattleSummonKjataRotation), (short)eased, ((int)g_BattleSummonKjataBeamScratch) + 8, (struct BattleFxOffsetTriMeshDesc *)(((int)g_BattleSummonKjataBeamScratch) + 0x26), &g_BattleSummonKjataModelDescriptor.fragmentRequest);
    if (g_BattleIsPaused == 0) {
        (taskPtr->frameCounter)++;
    }
}

// For every other packed triangle, computes centroid-relative vertices and translates the centroid
// plus its corresponding offset by scale with a 12-bit shift. Advances triangle records by 32 bytes
// and offsets by 16 bytes, combines matrices, then overwrites rotation with diagonal scale 8192 and
// submits the supplied sprite. Returns the updated draw head. unusedA/unusedB and the computed flag
// word are unused.
// FUNCTION: FF7 0x004fec48
int __cdecl BattleFx_SummonKjataDrawTriangleFragmentSprites(BattleFxKjataDraw *kjataDraw, int unusedA, int unusedB, int drawHead, Vec3sPacked *offsets, short scale, int matrix, struct BattleFxOffsetTriMeshDesc *localMatrix, void *sprite)
{
    int unusedSpace; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    Vec3sPacked *vertQ;
    int padGap[4]; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    int count;
    Vec3sPacked *vertC;
    int i;
    BattleFxKjataOffsetTriangle *pFragment;
    int stackWords; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    int padLocal; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    BattleRotationMatrix *matrixOut;
    Vec3sPacked *vertP;
    int workMeshBase;
    unsigned short bits;
    BattleFxKjataFragmentRecord *record;

    pFragment = (BattleFxKjataOffsetTriangle *)Gfx_GetPsxScratchpadPtr(0xC0);
    matrixOut = (BattleRotationMatrix *)((int)pFragment + 0x28);
    workMeshBase = kjataDraw->meshData + 4;
    record = (BattleFxKjataFragmentRecord *)(workMeshBase + *(int *)kjataDraw->meshData);
    count = record->primWord;
    record = (BattleFxKjataFragmentRecord *)((char *)record + 2);
    bits = record->primWord & 0x19F | kjataDraw->polyFlags;
    record = (BattleFxKjataFragmentRecord *)((char *)record + 2);
    for (i = 0; i < count; i += 2) {
        vertP = (Vec3sPacked *)(workMeshBase + record->primWord);
        vertQ = (Vec3sPacked *)(workMeshBase + record->vertexOffsetQ);
        vertC = (Vec3sPacked *)(workMeshBase + record->vertexOffsetC);
        pFragment->centroidX = (vertP->vx + vertQ->vx + vertC->vx) / 3;
        pFragment->centroidY = (vertP->vy + vertQ->vy + vertC->vy) / 3;
        pFragment->centroidZ = (vertP->vz + vertQ->vz + vertC->vz) / 3;
        pFragment->v0X = vertP->vx - pFragment->centroidX;
        pFragment->v0Y = vertP->vy - pFragment->centroidY;
        pFragment->v0Z = vertP->vz - pFragment->centroidZ;
        pFragment->v1X = vertQ->vx - pFragment->centroidX;
        pFragment->v1Y = vertQ->vy - pFragment->centroidY;
        pFragment->v1Z = vertQ->vz - pFragment->centroidZ;
        pFragment->v2X = vertC->vx - pFragment->centroidX;
        pFragment->v2Y = vertC->vy - pFragment->centroidY;
        pFragment->v2Z = vertC->vz - pFragment->centroidZ;
        localMatrix->transX = (pFragment->centroidX + offsets->vx) * scale >> 12;
        localMatrix->transY = (pFragment->centroidY + offsets->vy) * scale >> 12;
        localMatrix->transZ = (pFragment->centroidZ + offsets->vz) * scale >> 12;
        offsets = (Vec3sPacked *)((char *)offsets + 0x10);
        MultiplyMatrix((void *)matrix, localMatrix, matrixOut);
        matrixOut->m22 = 0x2000;
        matrixOut->m11 = 0x2000;
        matrixOut->m00 = 0x2000;
        matrixOut->m21 = 0;
        matrixOut->m20 = 0;
        matrixOut->m12 = 0;
        matrixOut->m10 = 0;
        matrixOut->m02 = 0;
        matrixOut->m01 = 0;
        SetRotMatrix((void *)matrixOut);
        SetTransMatrix(matrixOut);
        RefreshGlobalTransformState();
        drawHead = BattleFx_SubmitSpriteDraw(sprite, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, drawHead);
        record = (BattleFxKjataFragmentRecord *)((char *)record + 0x20);
    }
    return drawHead;
}

// Draws resource model 1 with black color, slot rotation/position and uniform scale growing over
// ages 0 through 9 then held at 4608. Intensity falls over ages 0 through 9, holds zero through
// age 29 and rises through age 39. Ages at least 40 retire before the later scale logic, making
// its printed divide-by-zero branch unreachable. Unpaused calls add 80 to Y rotation and increment
// age; paused calls still draw.
// FUNCTION: FF7 0x004fef5a
void __cdecl BattleFx_SummonKjataBlackModel1ScalingFadeTask(void)
{
    int scale;
    int frameCount;
    BattleFxKjataBlackModel1Fade *task;
    int ratio;

    task = (BattleFxKjataBlackModel1Fade *)BATTLE_CURRENT_TASK_SLOT;
    if ((g_BattleSummonKjataCameraFlag5 & 1) == 0) {
        g_BattleSummonKjataCameraFlag5 |= 1;
        g_BattleSummonKjataDrawHandle = (BattleFxKjataBlackGrowState *)Gfx_GetPsxScratchpadPtr(0);
    }
    g_BattleSummonKjataSpriteRequest2.blackModel1Draw = Gfx_ModelTableGetRenderObject(1, g_BattleSummonKjataTableCursor);
    frameCount = task->frameCount;
    if (frameCount < 10) {
        ratio = (frameCount << 12) / 10;
        g_BattleSummonKjataSpriteRequest2.blackModel1Inverse = 0x1000 - ratio;
    } else {
        frameCount -= 10;
        if (frameCount < 20) {
            g_BattleSummonKjataSpriteRequest2.blackModel1Inverse = 0;
        } else {
            frameCount -= 20;
            if (frameCount < 10) {
                ratio = (frameCount << 12) / 10;
                g_BattleSummonKjataSpriteRequest2.blackModel1Inverse = ratio;
            } else {
                task->stepIndex = 0xFFFF;
                return;
            }
        }
    }
    frameCount = task->frameCount;
    if (frameCount < 10) {
        ratio = (frameCount << 12) / 10;
        scale = ratio * 0x1200 /* 1.125 */ >> 12;
    } else {
        frameCount -= 10;
        if (frameCount < 30) {
            scale = 0x1200 /* 1.125 */;
        } else {
            frameCount -= 30;
            if (frameCount < 0) {
                ratio = (frameCount << 12) / 0;
                scale = (ratio * -0x1200 /* 1.125 */ >> 12) + 0x1200;
            }
        }
    }
    RotMatrix(&task->angles, (int *)&g_BattleSummonKjataDrawHandle->matrix);
    g_BattleSummonKjataDrawHandle->matrix.t[0] = task->x;
    g_BattleSummonKjataDrawHandle->matrix.t[1] = task->y;
    g_BattleSummonKjataDrawHandle->matrix.t[2] = task->z;
    g_BattleSummonKjataDrawHandle->scaleZ = scale;
    g_BattleSummonKjataDrawHandle->scaleY = scale;
    g_BattleSummonKjataDrawHandle->scaleX = scale;
    ScaleMatrix(&g_BattleSummonKjataDrawHandle->matrix, g_BattleSummonKjataDrawHandle);
    MultiplyMatrix(&g_BattleSummonKjataBillboardMatrix, &g_BattleSummonKjataDrawHandle->matrix, &g_BattleSummonKjataDrawHandle->matrix);
    SetRotMatrix(&g_BattleSummonKjataDrawHandle->matrix);
    SetTransMatrix(&g_BattleSummonKjataDrawHandle->matrix);
    SetDrawColorRGB(0, 0, 0);
    g_BattleOverlayDrawListHead = BattleFx_SubmitModelDraw((BattleFxModelDraw *)&g_BattleSummonKjataSpriteRequest2.blackModel1Draw, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleOverlayDrawListHead);
    if (g_BattleIsPaused == 0) {
        task->fadeLevel += 80;
        (task->frameCount)++;
    }
}

// When unpaused on even counters allocates BattleFx_SummonKjataBlackModel2StretchingFadeTask at a random radial XZ position with radius
// 1000 through 1499, Y zero and three rotation shorts zero. Advances the parent counter and at
// thirty or above adds 0x40 to the parent's angle and retires; the constant-false radius branch is
// unused.
// FUNCTION: FF7 0x004ff1e2
void __cdecl BattleFx_SummonKjataSpawnStretchingFadeModelsTask(void)
{
    int heading;
    BattleFxKjataStretchFadeSlot *modelPtr;
    BattleFxKjataStretchFadeTask *taskPtr;
    int distance;
    int pick;

    taskPtr = (BattleFxKjataStretchFadeTask *)BATTLE_CURRENT_TASK_SLOT;
    if (g_BattleIsPaused != 0) {
        return;
    }
    if (taskPtr->frameCount % 2 == 0) {
        modelPtr = (BattleFxKjataStretchFadeSlot *)BATTLE_NEW_TASK_SLOT(BattleFx_SummonKjataBlackModel2StretchingFadeTask);
        heading = rand() & 0xFFF;
        if (DEAD_IN_RETAIL != 0) {
            pick = 0x5DC;
        } else {
            pick = rand() % 500 + 1000;
        }
        distance = pick;
        modelPtr->velocitySin = distance * SinFixed(heading) >> 12;
        modelPtr->posY = 0;
        modelPtr->velocityCos = distance * CosFixed(heading) >> 12;
        modelPtr->rotZ = 0;
        modelPtr->rotY = 0;
        modelPtr->rotX = 0;
    }
    (taskPtr->frameCount)++;
    if (taskPtr->frameCount >= 30) {
        taskPtr->stretchAmount += 64;
        taskPtr->stepIndex = 0xFFFF;
    }
}

// Draws resource model 2 with black color, slot rotation/position and horizontal/vertical scales
// growing toward 8192/6144 over 15 ages. Intensity falls for ages 0 through 4, holds zero through
// age 9 and rises through age 14. Ages at least 15 retire and return before later scale branches,
// making their printed divide-by-zero expression unreachable. Unpaused calls add 80 to Y rotation
// and increment age; paused calls still draw.
// FUNCTION: FF7 0x004ff311
void __cdecl BattleFx_SummonKjataBlackModel2StretchingFadeTask(void)
{
    int stage;
    int scaleH;
    int vertScale;
    BattleFxKjataBlackModel1Fade *task;
    int ratio;

    task = (BattleFxKjataBlackModel1Fade *)BATTLE_CURRENT_TASK_SLOT;
    if ((*(unsigned char *)&g_BattleSummonKjataCameraFlag2 & 1) == 0) {
        g_BattleSummonKjataCameraFlag2 |= 1;
        g_BattleSummonKjataTempVector = (BattleFxKjataBlackGrowState *)Gfx_GetPsxScratchpadPtr(0);
    }
    (g_BattleSummonKjataModelDrawRequest1.blackModel2Resource) = Gfx_ModelTableGetRenderObject(2, g_BattleSummonKjataTableCursor);
    stage = task->frameCount;
    if (stage < 5) {
        ratio = (stage << 12) / 5;
        g_BattleSummonKjataModelDrawRequest1.blackModel2Stretch = 0x1000 - ratio;
    } else {
        stage -= 5;
        if (stage < 5) {
            g_BattleSummonKjataModelDrawRequest1.blackModel2Stretch = 0;
        } else {
            stage -= 5;
            if (stage < 5) {
                ratio = (stage << 12) / 5;
                g_BattleSummonKjataModelDrawRequest1.blackModel2Stretch = ratio;
            } else {
                task->stepIndex = 0xFFFF;
                return;
            }
        }
    }
    stage = task->frameCount;
    if (stage < 15) {
        ratio = (stage << 12) / 15;
        scaleH = ratio << 13 >> 12;
        vertScale = ratio * 0x1800 /* 1.5 */ >> 12;
    } else {
        stage -= 15;
        if (stage < 0) {
            scaleH = 0x2000 /* 2.0 */;
            vertScale = 0x1800 /* 1.5 */;
        } else {
            stage = stage;
            if (stage < 0) {
                ratio = (stage << 12) / 0;
                scaleH = (ratio * -0x2000 /* 2.0 */ >> 12) + 0x2000;
                vertScale = (ratio * -0x1800 /* 1.5 */ >> 12) + 0x1800;
            }
        }
    }
    RotMatrix(&task->angles, (int *)&g_BattleSummonKjataTempVector->matrix);
    g_BattleSummonKjataTempVector->matrix.t[0] = task->x;
    g_BattleSummonKjataTempVector->matrix.t[1] = task->y;
    g_BattleSummonKjataTempVector->matrix.t[2] = task->z;
    g_BattleSummonKjataTempVector->scaleZ = scaleH;
    g_BattleSummonKjataTempVector->scaleX = scaleH;
    g_BattleSummonKjataTempVector->scaleY = vertScale;
    ScaleMatrix(&g_BattleSummonKjataTempVector->matrix, g_BattleSummonKjataTempVector);
    MultiplyMatrix(&g_BattleSummonKjataBillboardMatrix, &g_BattleSummonKjataTempVector->matrix, &g_BattleSummonKjataTempVector->matrix);
    SetRotMatrix(&g_BattleSummonKjataTempVector->matrix);
    SetTransMatrix(&g_BattleSummonKjataTempVector->matrix);
    SetDrawColorRGB(0, 0, 0);
    g_BattleOverlayDrawListHead = BattleFx_SubmitModelDraw((BattleFxModelDraw *)&g_BattleSummonKjataModelDrawRequest1, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleOverlayDrawListHead);
    if (g_BattleIsPaused == 0) {
        task->fadeLevel += 80;
        (task->frameCount)++;
    }
}

// Mechanical clear: zeroes the first short of each of the 160 records of 0xC-byte stride starting
// at &g_BattleSummonKjataParticleBuffer.
// FUNCTION: FF7 0x004ff5be
void __cdecl BattleFx_SummonKjataClearParticleSpriteRecords(void)
{
    int i;

    for (i = 0; i < 160; i++) {
        *(short *)((char *)&g_BattleSummonKjataParticleBuffer + i * 0xC) = 0;
    }
}

// Scans 160 particle records and draws each active record as a fixed-scale 10240 sprite
// transformed through the effect matrix, choosing its resource frame from the record age. Unpaused
// calls advance the record age, clear it at age 16 and lower Y by 50. Retires the controller only
// when no records were active at the start of the scan, so clearing the final particles takes
// effect on its next call. Rendering continues while paused.
// FUNCTION: FF7 0x004ff5f2
void __cdecl BattleFx_SummonKjataParticleSpriteArrayTask(void)
{
    int taskPtr;
    BattleSummonKjataParticle *particle;
    int i;
    int activeCnt;

    taskPtr = (int)BATTLE_CURRENT_TASK_SLOT;
    if ((g_BattleSummonKjataCameraData.flags & 1) == 0) {
        (*(char *)&g_BattleSummonKjataCameraData) |= 1;
        g_BattleSummonKjataParticleState = (BattleSummonKjataParticleState *)Gfx_GetPsxScratchpadPtr(0);
    }
    g_BattleSummonKjataParticleState->m22 = 0x2800;
    g_BattleSummonKjataParticleState->m11 = 0x2800;
    g_BattleSummonKjataParticleState->m00 = 0x2800;
    g_BattleSummonKjataParticleState->m21 = 0;
    g_BattleSummonKjataParticleState->m20 = 0;
    g_BattleSummonKjataParticleState->m12 = 0;
    g_BattleSummonKjataParticleState->m10 = 0;
    g_BattleSummonKjataParticleState->m02 = 0;
    g_BattleSummonKjataParticleState->m01 = 0;
    g_BattleSummonKjataParticleState->color = 0x2E808080;
    g_BattleSummonKjataParticleState->spriteIndex = 0;
    activeCnt = 0;
    particle = g_BattleSummonKjataParticleBuffer;
    for (i = 0; i < 160; i++) {
        if (particle->pending != 0) {
            SetRotMatrix(&g_BattleSummonKjataBillboardMatrix);
            SetTransMatrix(&g_BattleSummonKjataBillboardMatrix);
            RotTransPoint((void *)((char *)particle + 4), (char *)g_BattleSummonKjataParticleState + 0x12, (char *)g_BattleSummonKjataParticleState + 0x20);
            SetRotMatrix((void *)g_BattleSummonKjataParticleState);
            SetTransMatrix(g_BattleSummonKjataParticleState);
            g_BattleSummonKjataParticleState->spriteResource = Gfx_ModelTableGetLoadedRecord(g_BattleSummonKjataBoneIndices[particle->frame], g_BattleSummonKjataTableCursor);
            g_BattleSummonKjataParticleState->drawObject = Gfx_ModelTableGetSpriteObject(g_BattleSummonKjataBoneIndices[particle->frame], g_BattleSummonKjataTableCursor);
            g_BattleOverlayDrawListHead = BattleFx_SubmitSpriteDraw(&g_BattleSummonKjataParticleState->spriteResource, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleOverlayDrawListHead);
            if (g_BattleIsPaused == 0) {
                (particle->frame)++;
                if (particle->frame >= 16) {
                    particle->pending = 0;
                }
                particle->posY -= 50;
            }
            activeCnt++;
        }
        particle = (BattleSummonKjataParticle *)((char *)particle + 0xC);
    }
    if (activeCnt == 0) {
        *(short *)taskPtr = 0xFFFF;
    }
}

// Per-frame spawner for the current effect slot (its record in g_BattleTaskSlotBuffer.mainSlots),
// returning at once while g_BattleIsPaused is set. The test stepIndex % 1 == 0 is always true, so
// every unpaused frame allocates a BattleFx_SummonKjataHoppingSpriteTask. That task gets ownerSlot,
// posX, height and posZ zeroed, a random angle p = rand() & 0xFFF, dirX = SinFixed(p), dirY = 0 and
// dirZ = CosFixed(p). stepIndex then advances, and the slot retires (ownerSlot 0xFFFF) once it
// reaches 10.
// FUNCTION: FF7 0x004ff82e
void __cdecl BattleFx_SummonKjataSpawnSpriteParticlesTask(void)
{
    BattleTaskSlot *pTaskSlot;
    BattleFxKjataParticle *particle;
    int angle;

    pTaskSlot = BATTLE_CURRENT_TASK_SLOT;
    if (g_BattleIsPaused != 0) {
        return;
    }
    if (pTaskSlot->frameCounter % 1 == 0) {
        particle = (BattleFxKjataParticle *)BATTLE_NEW_TASK_SLOT(BattleFx_SummonKjataHoppingSpriteTask);
        particle->ownerSlot = 0;
        particle->posZ = 0;
        particle->height = 0;
        particle->posX = 0;
        angle = rand() & 0xFFF;
        particle->dirX = SinFixed(angle);
        particle->dirY = 0;
        particle->dirZ = CosFixed(angle);
    }
    pTaskSlot->frameCounter += 1;
    if (pTaskSlot->frameCounter >= 10) {
        pTaskSlot->ownerSlot = BATTLE_TASK_FREE;
    }
}

// Draws resource sprite 7 at fixed billboard scale 10240. Unpaused calls use a 12-age cycle to
// blend direction toward the fixed X/Z endpoint, choose a random vertical arc height and move for
// ten ages followed by two ground-level ages, invoking a position helper before drawing. At cycle
// boundaries a slot counter at least 3 retires and returns; the guarded division by 3 minus the
// counter therefore avoids zero for ordinary nonnegative counters. Pause freezes movement, helper
// and age but still draws.
// FUNCTION: FF7 0x004ff912
void __cdecl BattleFx_SummonKjataHoppingSpriteTask(void)
{
    int distance;
    int arcPhase;
    BattleFxKjataHoppingSprite *taskPtr;
    int hopPhase;
    int heightPick;

    taskPtr = (BattleFxKjataHoppingSprite *)BATTLE_CURRENT_TASK_SLOT;
    if ((g_BattleSummonKjataCameraFlag6 & 1) == 0) {
        g_BattleSummonKjataCameraFlag6 |= 1;
        g_BattleSummonKjataHopTarget = (struct BattleFxKjataHopTarget *)(Gfx_GetPsxScratchpadPtr(0));
    }
    g_BattleSummonKjataModelDrawRequest1.hoppingSpriteRequest = Gfx_ModelTableGetLoadedRecord(7, (GfxTableCursor *)((int)g_BattleSummonKjataTableCursor));
    g_BattleSummonKjataModelDrawRequest1.hoppingSpriteAux = Gfx_ModelTableGetSpriteObject(7, (GfxTableCursor *)((int)g_BattleSummonKjataTableCursor));
    if (g_BattleIsPaused == 0) {
        hopPhase = taskPtr->tick % 12;
        if (hopPhase == 0) {
            if (taskPtr->stage >= 3) {
                taskPtr->stage = 0xFFFF;
                return;
            }
            arcPhase = (taskPtr->stage << 12) / 2;
            g_BattleSummonKjataHopTarget->endX = -taskPtr->posX;
            g_BattleSummonKjataHopTarget->endY = 0;
            g_BattleSummonKjataHopTarget->endZ = 0xFFFFEC78 - taskPtr->posZ;
            distance = SqrtToInt(VectorNormalToSVector((int *)(((int)g_BattleSummonKjataHopTarget) + 8), (short *)((int)g_BattleSummonKjataHopTarget)));
            distance = distance * (8192 - arcPhase) >> 12;
            taskPtr->velocityX = taskPtr->velocityX * (4096 - arcPhase) + g_BattleSummonKjataHopTarget->targetX * arcPhase >> 12;
            taskPtr->posY = taskPtr->posY * (4096 - arcPhase) + g_BattleSummonKjataHopTarget->targetY * arcPhase >> 12;
            taskPtr->velocityZ = taskPtr->velocityZ * (4096 - arcPhase) + g_BattleSummonKjataHopTarget->targetZ * arcPhase >> 12;
            arcPhase = 0x1000 / (3 - taskPtr->stage);
            taskPtr->travelTime = distance * arcPhase / 10 >> 12;
            if (DEAD_IN_RETAIL != 0) {
                heightPick = 3000;
            } else {
                heightPick = rand() % 1000 + 2000;
            }
            taskPtr->hopHeight = heightPick;
            (taskPtr->stage)++;
        }
        if (hopPhase < 10) {
            arcPhase = (hopPhase << 12) / 10;
            taskPtr->posX += (short)(taskPtr->velocityX * taskPtr->travelTime >> 12);
            taskPtr->height = -taskPtr->hopHeight * SinFixed(arcPhase / 2) >> 12;
            taskPtr->posZ += (short)(taskPtr->velocityZ * taskPtr->travelTime >> 12);
        } else {
            taskPtr->height = 0;
        }
        BattleFx_SummonKjataClaimParticleSpriteRecord((char *)taskPtr + 4);
    }
    BattleFx_SummonKjataInstallSpriteMatrix((char *)taskPtr + 4, 0x2800, 0);
    g_BattleOverlayDrawListHead = BattleFx_SubmitSpriteDraw(&g_BattleSummonKjataModelDrawRequest1.hoppingSpriteRequest, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleOverlayDrawListHead);
    if (g_BattleIsPaused == 0) {
        (taskPtr->tick)++;
    }
}

// Allocates the next entry of the 0xA0-record ring of 0xC-byte records at &g_BattleSummonKjataParticleBuffer, using the
// cursor g_BattleSummonKjataParticleIndex and post-incrementing it modulo 0xA0. Sets the record's first short to 1 and
// second short to 0, copies eight bytes from payload into record+4, and returns the record address.
// FUNCTION: FF7 0x004ffc3b
int __cdecl BattleFx_SummonKjataClaimParticleSpriteRecord(void *payload)
{
    BattleFxKjataParticleSprite *record;

    record = (BattleFxKjataParticleSprite *)(g_BattleSummonKjataParticleIndex * 0xC + (char *)&g_BattleSummonKjataParticleBuffer);
    g_BattleSummonKjataParticleIndex++;
    g_BattleSummonKjataParticleIndex = g_BattleSummonKjataParticleIndex % 160;
    record->active = 1;
    record->frame = 0;
    *(Int64Pair *)((char *)record + 4) = *(Int64Pair *)payload;
    return (int)record;
}

// Draws two copies of resource model 0 and one model 6 with separately combined matrices and eased
// uniform scale, storing the scale globally for dependent effects. Ages 0 through 19 use zero
// intensity; ages 20 through 29 increase intensity, with the second model-0 copy using half that
// value plus 2048. Ages at least 30 retire and return; a negative age would enter the printed
// divide-by-zero branch. Unpaused calls rotate the first two matrices in opposite directions by 64
// and advance age.
// FUNCTION: FF7 0x004ffc9a
void __cdecl BattleFx_SummonKjataCounterRotatingModelsTask(void)
{
    int scale;
    int frameCount;
    int stackWords; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    BattleTaskSlot *task;
    int ratio;
    int rotAngle;

    task = BATTLE_CURRENT_TASK_SLOT;
    if ((g_BattleSummonKjataCounterRotateInitFlag & 1) == 0) {
        g_BattleSummonKjataCounterRotateInitFlag |= 1;
        g_BattleSummonKjataTargetRef = (BattleFxKjataScalingState *)Gfx_GetPsxScratchpadPtr(0);
    }
    g_BattleSummonKjataSpriteRequest3.counterModelDraw = Gfx_ModelTableGetRenderObject(0, g_BattleSummonKjataTableCursor);
    g_BattleSummonKjataSpriteRequest3.counterModelPart = Gfx_ModelTableGetRenderObject(6, g_BattleSummonKjataTableCursor);
    frameCount = task->frameCounter;
    if (frameCount < 0) {
        ratio = (frameCount << 12) / 0;
        rotAngle = 0x1000 - ratio;
    } else {
        frameCount = frameCount;
        if (frameCount < 20) {
            rotAngle = 0;
        } else {
            frameCount -= 20;
            if (frameCount < 10) {
                ratio = (frameCount << 12) / 10;
                rotAngle = ratio;
            } else {
                task->ownerSlot = BATTLE_TASK_FREE;
                return;
            }
        }
    }
    frameCount = task->frameCounter;
    if (frameCount < 30) {
        ratio = (frameCount << 12) / 30;
        ratio = BattleFx_KjataApplyCameraEasing(ratio, 0x2FF);
        scale = ratio * 0x1400 /* 1.25 */ >> 12;
    } else {
        frameCount -= 30;
        if (frameCount < 0) {
            scale = 0x1400 /* 1.25 */;
        } else {
            frameCount = frameCount;
            if (frameCount < 0) {
                ratio = (frameCount << 12) / 0;
                scale = (ratio * -0x1400 /* 1.25 */ >> 12) + 0x1400;
            }
        }
    }
    SetDrawColorRGB(0, 0, 0);
    g_BattleSummonKjataTargetRef->scaleZ = scale;
    g_BattleSummonKjataTargetRef->scaleY = scale;
    g_BattleSummonKjataTargetRef->scale = scale;
    g_BattleSummonKjataCounterRotateScale = scale;
    MultiplyMatrix(&g_BattleSummonKjataBillboardMatrix, &g_BattleSummonKjataScale1, &g_BattleSummonKjataTargetRef->matrix);
    ScaleMatrix(&g_BattleSummonKjataTargetRef->matrix, g_BattleSummonKjataTargetRef);
    g_BattleSummonKjataSpriteRequest3.counterRotationAngle = rotAngle;
    SetRotMatrix(&g_BattleSummonKjataTargetRef->matrix);
    SetTransMatrix(&g_BattleSummonKjataTargetRef->matrix);
    g_BattleOverlayDrawListHead = BattleFx_SubmitModelDraw((BattleFxModelDraw *)&g_BattleSummonKjataSpriteRequest3.counterModelDraw, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleOverlayDrawListHead);
    MultiplyMatrix(&g_BattleSummonKjataBillboardMatrix, &g_BattleSummonKjataScale2, &g_BattleSummonKjataTargetRef->matrix);
    ScaleMatrix(&g_BattleSummonKjataTargetRef->matrix, g_BattleSummonKjataTargetRef);
    g_BattleSummonKjataSpriteRequest3.counterRotationAngle = (rotAngle / 2) + 0x800;
    SetRotMatrix(&g_BattleSummonKjataTargetRef->matrix);
    SetTransMatrix(&g_BattleSummonKjataTargetRef->matrix);
    g_BattleOverlayDrawListHead = BattleFx_SubmitModelDraw((BattleFxModelDraw *)&g_BattleSummonKjataSpriteRequest3.counterModelDraw, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleOverlayDrawListHead);
    MultiplyMatrix(&g_BattleSummonKjataBillboardMatrix, &g_BattleSummonKjataScale3, &g_BattleSummonKjataTargetRef->matrix);
    ScaleMatrix(&g_BattleSummonKjataTargetRef->matrix, g_BattleSummonKjataTargetRef);
    g_BattleSummonKjataSpriteRequest3.counterRotationPhase = rotAngle;
    SetRotMatrix(&g_BattleSummonKjataTargetRef->matrix);
    SetTransMatrix(&g_BattleSummonKjataTargetRef->matrix);
    g_BattleOverlayDrawListHead = BattleFx_SubmitModelDraw((BattleFxModelDraw *)&g_BattleSummonKjataSpriteRequest3.counterModelPart, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleOverlayDrawListHead);
    if (g_BattleIsPaused == 0) {
        RotateMatrixY(0x40, &g_BattleSummonKjataScale1);
        RotateMatrixY(-0x40, &g_BattleSummonKjataScale2);
        (task->frameCounter)++;
    }
}

#pragma intrinsic(memset)
#pragma intrinsic(memcpy)

// These local macros preserve the packed union member tokens while keeping
// FUNCTION markers below the 16-bit source-line limit of the VC5 PDB.

// src/lib/src/graphics/render.cpp
// src/lib/src/sound/sound.cpp


// Spawner for the current effect slot (its record in g_BattleTaskSlotBuffer.mainSlots), returning
// while g_BattleIsPaused is set. Each unpaused frame it allocates one
// BattleFx_SummonKjataScalingModelTask with a random angle a = rand() & 0xFFF, dirSin = SinFixed(a)
// * 0x111C >> 12, dirCos = CosFixed(a) * 0x111C >> 12, rotX 0xFF00 (-0x100), angle = a and rotZ 0.
// The timer advances each frame, and the slot retires (stepIndex 0xFFFF) once it reaches 0x14.
// FUNCTION: FF7 0x0050001f
void __cdecl BattleFx_SummonKjataSpawnScalingModelsTask(void)
{
    BattleFxKjataScalingRecord *modelPtr;
    int modelIndex;
    BattleFxKjataScalingModelsTask *taskPtr;
    int heading;

    taskPtr = (BattleFxKjataScalingModelsTask *)BATTLE_CURRENT_TASK_SLOT;
    if (g_BattleIsPaused != 0) {
        return;
    }
    for (modelIndex = 0; modelIndex < 1; modelIndex++) {
        modelPtr = (BattleFxKjataScalingRecord *)BATTLE_NEW_TASK_SLOT(BattleFx_SummonKjataScalingModelTask);
        heading = rand() & 0xFFF;
        modelPtr->dirSin = SinFixed(heading) * 0x111C >> 12;
        modelPtr->dirCos = CosFixed(heading) * 0x111C >> 12;
        modelPtr->rotX = 0xFF00 /* 5737.5 deg */;
        modelPtr->angle = heading;
        modelPtr->rotZ = 0;
    }
    (taskPtr->timer)++;
    if (taskPtr->timer >= 20) {
        taskPtr->stepIndex = 0xFFFF;
    }
}

/*
 * Battle task that scales, rotates, and submits Kjata's elemental core model.
 */
// FUNCTION: FF7 0x00500110
void __cdecl BattleFx_SummonKjataScalingModelTask(void)
{
    int p; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    int frameCount;
    BattleFxKjataScalingTask *task;
    int ratio;

    task = (BattleFxKjataScalingTask *)BATTLE_CURRENT_TASK_SLOT;
    if ((g_BattleSummonKjataScalingModelInitFlag & 1) == 0) {
        g_BattleSummonKjataScalingModelInitFlag |= 1;
        g_BattleSummonKjataTimer = (BattleFxKjataScalingState *)Gfx_GetPsxScratchpadPtr(0);
    }
    g_BattleSummonKjataScalingModelDraw = Gfx_ModelTableGetRenderObject(5, g_BattleSummonKjataTableCursor);
    g_BattleSummonKjataTimer->scaleZ = 0x2000 /* 2.0 */;
    g_BattleSummonKjataTimer->scaleY = 0x2000 /* 2.0 */;
    frameCount = task->frameCount;
    if (frameCount < 3) {
        ratio = (frameCount << 12) / 3;
        g_BattleSummonKjataTimer->scale = ratio << 13 >> 12;
        g_BattleSummonKjataScalingModelScale = 0;
    } else {
        frameCount -= 3;
        if (frameCount < 5) {
            ratio = (frameCount << 12) / 5;
            g_BattleSummonKjataTimer->scale = 0x2000 /* 2.0 */;
            g_BattleSummonKjataScalingModelScale = ratio;
        } else {
            task->stepIndex = 0xFFFF;
            return;
        }
    }
    RotMatrix(&task->angles, &g_BattleSummonKjataTimer->matrix);
    g_BattleSummonKjataTimer->matrix.t[0] = task->dirSin * g_BattleSummonKjataCounterRotateScale >> 12;
    g_BattleSummonKjataTimer->matrix.t[1] = 0;
    g_BattleSummonKjataTimer->matrix.t[2] = (task->dirCos * g_BattleSummonKjataCounterRotateScale >> 12) - 0x1388;
    MultiplyMatrix(&g_BattleSummonKjataBillboardMatrix, &g_BattleSummonKjataTimer->matrix, &g_BattleSummonKjataTimer->matrix);
    ScaleMatrix(&g_BattleSummonKjataTimer->matrix, g_BattleSummonKjataTimer);
    SetRotMatrix(&g_BattleSummonKjataTimer->matrix);
    SetTransMatrix(&g_BattleSummonKjataTimer->matrix);
    SetDrawColorRGB(0, 0, 0);
    g_BattleOverlayDrawListHead = BattleFx_SubmitModelDraw((BattleFxModelDraw *)&g_BattleSummonKjataScalingModelDraw, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleOverlayDrawListHead);
    if (g_BattleIsPaused == 0) {
        (task->frameCount)++;
    }
}

// Spawner for the scaling-fade models, returning while g_BattleIsPaused is set. On every second
// frame (frameCount % 2 == 0) it allocates a BattleFx_SummonKjataScalingFadeModelTask with a random
// angle p = rand() & 0xFFF and a radius t = rand() % 1000 + 500. Its posX is t * SinFixed(p) >>
// 12, posZ is t * CosFixed(p) >> 12, posY is rand() % 1000 - 1000, and scale is rand() % 3584 +
// 0x200. The branches guarded by the constant 0 != 0 select 0x5DC, 0 and 0x1000 instead, so they
// are dead. frameCount advances each frame, and the slot retires (stage 0xFFFF) once it reaches
// 0x1E.
// FUNCTION: FF7 0x00500313
void __cdecl BattleFx_SummonKjataSpawnScalingFadeModelsTask(void)
{
    int heading, distance;
    BattleFxAscentSpriteSlot *fadeSlot;
    BattleFxPhaseControllerTask *taskSlot;
    int pick, dropPick, scalePick;

    taskSlot = (BattleFxPhaseControllerTask *)BATTLE_CURRENT_TASK_SLOT;
    if (g_BattleIsPaused != 0) {
        return;
    }
    if (taskSlot->frameCount % 2 == 0) {
        fadeSlot = (BattleFxAscentSpriteSlot *)BATTLE_NEW_TASK_SLOT(BattleFx_SummonKjataScalingFadeModelTask);
        heading = rand() & 0xFFF;
        if (DEAD_IN_RETAIL != 0) {
            pick = 0x5DC;
        } else {
            pick = rand() % 1000 + 500;
        }
        distance = pick;
        fadeSlot->posX = distance * SinFixed(heading) >> 12;
        if (DEAD_IN_RETAIL != 0) {
            dropPick = 0;
        } else {
            dropPick = rand() % 1000 - 1000;
        }
        fadeSlot->posY = dropPick;
        fadeSlot->posZ = distance * CosFixed(heading) >> 12;
        if (DEAD_IN_RETAIL != 0) {
            scalePick = 0x1000 /* 1.0 */;
        } else {
            scalePick = rand() % 0xE00 + 0x200;
        }
        fadeSlot->scale = scalePick;
    }
    (taskSlot->frameCount)++;
    if (taskSlot->frameCount >= 30) {
        taskSlot->stage = 0xFFFF;
    }
}

// Per-frame handler for the current task slot. Stores Gfx_ModelTableGetRenderObject(3,
// g_BattleSummonKjataTableCursor) in g_BattleSummonKjataModelDrawRequest2.modelGroup. For frames 0..1
// the scale is the slot's fadeLevel * ((frame << 12) / 2) >> 12 with 0 written to the request's x;
// for frames 2..5 the scale is fadeLevel itself and x gets ((frame-2) << 12) / 4; from frame 6 it
// frees the slot and returns. Then it positions the model at the slot, draws it black into the
// depth-sorted ordering table at shift 0xC, and unless g_BattleIsPaused is set advances the frame.
// FUNCTION: FF7 0x0050046c
void __cdecl BattleFx_SummonKjataScalingFadeModelTask(void)
{
    int scale;
    BattleFxKjataScalingFadeTask *rec;
    int stage, ratio;

    rec = (BattleFxKjataScalingFadeTask *)BATTLE_CURRENT_TASK_SLOT;
    g_BattleSummonKjataModelDrawRequest2.modelGroup = Gfx_ModelTableGetRenderObject(3, g_BattleSummonKjataTableCursor);
    stage = rec->frameCount;
    if (stage < 2) {
        ratio = (stage << 12) / 2;
        scale = rec->fadeLevel * ratio >> 12;
        g_BattleSummonKjataModelDrawRequest2.x = 0;
    } else {
        stage -= 2;
        if (stage < 4) {
            ratio = (stage << 12) / 4;
            scale = rec->fadeLevel;
            g_BattleSummonKjataModelDrawRequest2.x = (short)ratio;
        } else {
            rec->stepIndex = 0xFFFF;
            return;
        }
    }
    BattleFx_SummonKjataInstallSpriteMatrix((char *)rec + 4, (short)scale, 0);
    SetDrawColorRGB(0, 0, 0);
    g_BattleOverlayDrawListHead = BattleFx_SubmitModelDraw((BattleFxModelDraw *)(((int)&g_BattleSummonKjataModelDrawRequest2 + 40)), g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleOverlayDrawListHead);
    if (g_BattleIsPaused == 0) {
        (rec->frameCount)++;
    }
}

// Per-frame wave task for the Kjata ring grid. On first use it sets the flag bit in
// g_BattleSummonKjataRingGridWaveInitFlag and loads g_BattleSummonKjataEffectState from
// Gfx_GetPsxScratchpadPtr(0). Below stepIndex 0xD it only builds the offscreen request and the ring grid
// mesh, the latter at step 0. From step 0xD the wave height history is scrolled, but only while
// unpaused: 30 frames of a sine ripple whose amplitude falls from 0x3E8 to 0, then 32 frames at
// 0, after which the slot retires (ownerSlot 0xFFFF) and returns. Otherwise, paused or not, it sets
// the draw colour from g_BattleFxTimelineState, computes the shade word with the 0x2C000000 tag,
// and draws each ring grid cell whose depth flags are clear.
// FUNCTION: FF7 0x0050057f
void __cdecl BattleFx_SummonKjataRingGridWaveTask(void)
{
    int frameIndex;
    int localAmplitude;
    BattleTaskSlot *taskPtr;
    int angle;
    BattleFxSummonKjataRingWave *pWaveCell;
    int i;
    int j;
    int shade;

    taskPtr = BATTLE_CURRENT_TASK_SLOT;
    if ((g_BattleSummonKjataRingGridWaveInitFlag & 1) == 0) {
        g_BattleSummonKjataRingGridWaveInitFlag |= 1;
        g_BattleSummonKjataEffectState = (struct BattleFxKjataEffectState *)(Gfx_GetPsxScratchpadPtr(0));
    }
    frameIndex = taskPtr->frameCounter;
    if (frameIndex < 13) {
        if (frameIndex == 0) {
            BattleFx_SummonKjataBuildAndQueueStageOffscreenRequest();
            BattleFx_SummonKjataBuildRingGridMesh();
        }
    } else {
        if (g_BattleIsPaused == 0) {
            frameIndex -= 13;
            if (frameIndex < 30) {
                for (i = 0; i < 1; i++) {
                    angle = (frameIndex + i << 12) / 30;
                    localAmplitude = (angle * -1000 >> 12) + 0x3E8;
                    BattleFx_SummonKjataScrollWaveHeightHistory(-((SinFixed(angle * 5) + 0x1000) / 2) * localAmplitude >> 12);
                }
            } else {
                frameIndex -= 30;
                if (frameIndex < 32) {
                    for (i = 0; i < 1; i++) {
                        BattleFx_SummonKjataScrollWaveHeightHistory(0);
                    }
                } else {
                    taskPtr->ownerSlot = BATTLE_TASK_FREE;
                    return;
                }
            }
        }
        SetDrawColorRGB(g_BattleFxTimelineState.red, g_BattleFxTimelineState.channel1, g_BattleFxTimelineState.channel2);
        Gfx_ShadePsxVertexColor(g_BattleSummonKjataColorValues, g_BattleFxTimelineState.startValue, (CVECTOR *)&shade);
        shade = shade & 0xFFFFFF | 0x2C000000;
        SetRotMatrix(&g_BattleSummonKjataBillboardMatrix);
        SetTransMatrix(&g_BattleSummonKjataBillboardMatrix);
        g_BattleSummonKjataWaveBank = 0;
        RefreshGlobalTransformState();
        Gfx_SetPsxPrimQuadState(0xB, 4, (GfxPsxSpriteQuadState *)Battle3d_GetOffscreenRenderObject(g_BattleSummonKjataOffscreenSlot));
        for (i = 0; i < 32; i++) {
            for (j = 0; j < 16; j++) {
                pWaveCell = (BattleFxSummonKjataRingWave *)(0x1080 + g_BattleSummonKjataDrawHandleDescriptor[0] + i * 0x600 + j * 0x60);
                g_BattleSummonKjataEffectState->depth = Gfx_TransformQuadReturnDepth((void *)pWaveCell->vertexA, (SVECTOR *)(pWaveCell->vertexB), (SVECTOR *)(pWaveCell->quadC), (SVECTOR *)(pWaveCell->quadD), (int *)(((int)g_BattleSummonKjataEffectState) + 4), (int *)(((int)g_BattleSummonKjataEffectState) + 8));
                if ((g_BattleSummonKjataEffectState->flags & 0x60000) == 0) {
                    *(int *)((char *)pWaveCell + g_BattleSummonKjataWaveBank * 0x28 + 0x14) = shade;
                    Gfx_DrawPsxPrimitive((char *)pWaveCell + g_BattleSummonKjataWaveBank * 0x28 + 0x10);
                }
            }
        }
        g_BattleSummonKjataWaveBank ^= 1;
    }
    if (g_BattleIsPaused == 0) {
        (taskPtr->frameCounter)++;
    }
}

// Fills the viewport in g_BattleSummonKjataTransformMatrix from g_BattleViewportOriginX and
// g_BattleViewportOriginY with a size of 0x80 (0x100 when g_BattleUiScalingMode == 2), copies the first
// short of g_BattleSummonKjataLightMatrix into the transform matrix and the effect descriptor, sets the
// transform's translation to the light matrix's z translation or its negation depending on
// g_BattleSummonKjataCameraTable.vy, multiplies the two matrices into a 0x20-byte local,
// and hands that matrix and the viewport to BattleFx_SummonKjataQueueStageOffscreenRequest.
// FUNCTION: FF7 0x00500858
void __cdecl BattleFx_SummonKjataBuildAndQueueStageOffscreenRequest(void)
{
    int m[8];

    if (g_BattleUiScalingMode != 2) {
        g_BattleSummonKjataTransformMatrix.viewportOriginX = *(short *)&g_BattleViewportOriginX;
        g_BattleSummonKjataTransformMatrix.viewportOriginY = *(short *)&g_BattleViewportOriginY;
        g_BattleSummonKjataTransformMatrix.scale = 0x80;
        g_BattleSummonKjataTransformMatrix.prevScale = g_BattleSummonKjataTransformMatrix.scale;
    } else {
        g_BattleSummonKjataTransformMatrix.viewportOriginX = *(short *)&g_BattleViewportOriginX;
        g_BattleSummonKjataTransformMatrix.viewportOriginY = *(short *)&g_BattleViewportOriginY;
        g_BattleSummonKjataTransformMatrix.scale = 0x100 /* 0.0625 */;
        g_BattleSummonKjataTransformMatrix.prevScale = g_BattleSummonKjataTransformMatrix.scale;
    }
    g_BattleSummonKjataTransformMatrix.m11 = g_BattleSummonKjataLightMatrix.m[0][0];
    *(short *)((char *)&g_BattleSummonKjataEffectDescriptor + 0x18) = g_BattleSummonKjataTransformMatrix.m11;
    if (g_BattleSummonKjataCameraTable.vy != 0) {
        *(int *)((char *)&g_BattleSummonKjataTransformMatrix + 0x12) = g_BattleSummonKjataLightMatrix.t[2];
    } else {
        *(int *)((char *)&g_BattleSummonKjataTransformMatrix + 0x12) = -g_BattleSummonKjataLightMatrix.t[2];
    }
    MultiplyMatrix(&g_BattleSummonKjataDrawHandleDescriptor[2], (char *)&g_BattleSummonKjataEffectDescriptor + 0x18, m);
    BattleFx_SummonKjataQueueStageOffscreenRequest((int)m, (BattleFxSummonViewport *)(((char *)&g_BattleSummonKjataTransformMatrix + 0x18)));
}

// Installs the supplied matrix and, only with nonnull stage pointer and its first pointer,
// acquires an offscreen request. On successful acquisition sets its part mesh, converted float
// matrix, modes and viewport, writes blendMode 1 then 4, and saves the request's slot in
// g_BattleSummonKjataOffscreenSlot.
// FUNCTION: FF7 0x00500935
void __cdecl BattleFx_SummonKjataQueueStageOffscreenRequest(int matrix, BattleFxSummonViewport *viewport)
{
    GfxOffscreenRequest *request;
    int stageData;

    SetRotMatrix((void *)matrix);
    SetTransMatrix((void *)matrix);
    if (g_pBattle3dScene != 0 && g_pBattle3dScene->stageId != 0) {
        stageData = g_pBattle3dScene->stageId;
        request = (GfxOffscreenRequest *)Battle3d_AcquireOffscreenRequest();
        if (request != 0) {
            request->kind = 1;
            request->mesh = (int)BattleStage_GetPartMesh(1, (Battle3dStageRecord *)stageData);
            GtePsxMatrixToFloat4x4Transposed((void *)matrix, (char *)request + 0x88);
            request->pageFillEnabled = 1;
            request->renderKind = 0xC;
            request->blendMode = BLEND_ADDITIVE;
            request->blendMode = BLEND_NONE;
            request->viewportX = viewport->x;
            request->viewportY = viewport->y;
            request->viewportW = viewport->w;
            request->viewportH = viewport->h;
            request->pageFillStepX = 1;
            request->pageFillStepY = 1;
            g_BattleSummonKjataOffscreenSlot = request->slotIndex;
        }
    }
}

/*
 * Builds the radial 32x16 ring-grid vertex and UV mesh used by the Kjata ground wave.
 */
// FUNCTION: FF7 0x00500a5e
void __cdecl BattleFx_SummonKjataBuildRingGridMesh(void)
{
    int loopInnerRad, texRadius, loopRingIndex;
    BattleFxShardTriVerts *cellPtr;
    int column, angleStart, k, angleNext, clampedRadius, ringScale8;

    for (loopRingIndex = 0; loopRingIndex < 32; loopRingIndex++) {
        loopInnerRad = loopRingIndex << 2;
        if (loopInnerRad + 4 < 128) {
            clampedRadius = loopInnerRad + 4;
        } else {
            clampedRadius = 0x7F;
        }
        texRadius = clampedRadius;
        for (column = 0; column < 16; column++) {
            cellPtr = (BattleFxShardTriVerts *)(0x1080 + g_BattleSummonKjataDrawHandleDescriptor[0] + loopRingIndex * 0x600 + column * 0x60);
            cellPtr->vertex0 = g_BattleSummonKjataDrawHandleDescriptor[0] + (loopRingIndex << 7) + column * 8;
            cellPtr->vertex1 = g_BattleSummonKjataDrawHandleDescriptor[0] + (loopRingIndex << 7) + (column + 1) % 16 * 8;
            cellPtr->vertex2 = g_BattleSummonKjataDrawHandleDescriptor[0] + (loopRingIndex + 1 << 7) + column * 8;
            cellPtr->vertex3 = g_BattleSummonKjataDrawHandleDescriptor[0] + (loopRingIndex + 1 << 7) + (column + 1) % 16 * 8;
            angleStart = (column << 12) / 16;
            angleNext = ((column + 1) << 12) / 16;
            for (k = 0; k < 1; k++) {
                ((BattleFxKjataRingVertex *)cellPtr)[k].tag = 0x9000000;
                ((BattleFxKjataRingVertex *)cellPtr)[k].texU = (loopInnerRad * SinFixed(angleStart) >> 12) + 0x80;
                ((BattleFxKjataRingVertex *)cellPtr)[k].texV = (loopInnerRad * CosFixed(angleStart) >> 12) + 0x80;
                ((BattleFxKjataRingVertex *)cellPtr)[k].texU2 = (loopInnerRad * SinFixed(angleNext) >> 12) + 0x80;
                ((BattleFxKjataRingVertex *)cellPtr)[k].texV2 = (loopInnerRad * CosFixed(angleNext) >> 12) + 0x80;
                *(char *)((char *)cellPtr + k * 0x28 + 0x2C) = (texRadius * SinFixed(angleStart) >> 12) + 0x80;
                *(char *)((char *)cellPtr + k * 0x28 + 0x2D) = (texRadius * CosFixed(angleStart) >> 12) + 0x80;
                *(char *)((char *)cellPtr + k * 0x28 + 0x34) = (texRadius * SinFixed(angleNext) >> 12) + 0x80;
                *(char *)((char *)cellPtr + k * 0x28 + 0x35) = (texRadius * CosFixed(angleNext) >> 12) + 0x80;
                ((BattleFxKjataRingVertex *)cellPtr)[k].texPage = 0x12C;
                if (g_BattleUiScalingMode != 2) {
                    *(unsigned char *)&((BattleFxKjataRingVertex *)cellPtr)[k].texU >>= 1;
                    *(unsigned char *)&((BattleFxKjataRingVertex *)cellPtr)[k].texV >>= 1;
                    *(unsigned char *)&((BattleFxKjataRingVertex *)cellPtr)[k].texU2 >>= 1;
                    *(unsigned char *)&((BattleFxKjataRingVertex *)cellPtr)[k].texV2 >>= 1;
                    *(unsigned char *)((char *)cellPtr + k * 0x28 + 0x2C) >>= 1;
                    *(unsigned char *)((char *)cellPtr + k * 0x28 + 0x2D) >>= 1;
                    *(unsigned char *)((char *)cellPtr + k * 0x28 + 0x34) >>= 1;
                    *(unsigned char *)((char *)cellPtr + k * 0x28 + 0x35) >>= 1;
                }
            }
        }
    }
    for (loopRingIndex = 0; loopRingIndex < 33; loopRingIndex++) {
        if (loopRingIndex < 32) {
            ringScale8 = (loopRingIndex << 2) * 0x60;
        } else {
            ringScale8 = 0x2FA0;
        }
        loopInnerRad = ringScale8;
        for (column = 0; column < 16; column++) {
            angleStart = (column << 12) / 16;
            *(short *)((char *)(g_BattleSummonKjataDrawHandleDescriptor[0] + (loopRingIndex << 7)) + column * 8) = loopInnerRad * SinFixed(angleStart) >> 12;
            *(short *)((char *)(g_BattleSummonKjataDrawHandleDescriptor[0] + (loopRingIndex << 7)) + column * 8 + 2) = 0;
            *(short *)((char *)(g_BattleSummonKjataDrawHandleDescriptor[0] + (loopRingIndex << 7)) + column * 8 + 4) = (-loopInnerRad * CosFixed(angleStart) >> 12) - 0x1388;
        }
    }
}

// Scrolls a 0x21-row history buffer at g_BattleSummonKjataDrawHandleDescriptor down by one row: for rows 0x20 down to 1 it
// copies the short at +2 of each of the sixteen 8-byte entries (row stride 0x80) from the row
// above, then writes height into that same field of all sixteen entries of row 0.
// FUNCTION: FF7 0x00500f06
void __cdecl BattleFx_SummonKjataScrollWaveHeightHistory(int height)
{
    int row, column;

    for (row = 32; row > 0; row--) {
        for (column = 0; column < 16; column++) {
            *(short *)((char *)(g_BattleSummonKjataDrawHandleDescriptor[0] + (row << 7)) + column * 8 + 2) = *(short *)((char *)(g_BattleSummonKjataDrawHandleDescriptor[0] + (row - 1 << 7)) + column * 8 + 2);
        }
    }
    for (row = 0; row < 16; row++) {
        *(short *)((char *)g_BattleSummonKjataDrawHandleDescriptor[0] + row * 8 + 2) = height;
    }
}

// Allocates a slot for BattleFx_SummonKjataTargetWaveHeightTask and stores actor (the set bit of the
// enemy mask 0x3F0) in its first word.
// FUNCTION: FF7 0x00500f9f
void __cdecl BattleFx_SummonSpawnKjataWaveHeightPerTarget(int actor)
{
    int slot;

    slot = (int)BATTLE_NEW_TASK_SLOT(BattleFx_SummonKjataTargetWaveHeightTask);
    *(short *)slot = actor;
}

/*
 * Battle task that displaces a targeted actor's vertical position along the Kjata shockwave.
 */
// FUNCTION: FF7 0x00500fcc
void __cdecl BattleFx_SummonKjataTargetWaveHeightTask(void)
{
    int fraction, dist;
    BattleFxKjataWaveTarget *task;
    BattleActorWaveFields *actor;

    task = (BattleFxKjataWaveTarget *)BATTLE_CURRENT_TASK_SLOT;
    actor = (BattleActorWaveFields *)&g_BattleActorRecords[task->actorIndex].modelId;
    if ((g_BattleSummonKjataTargetWaveInitFlag & 1) == 0) {
        g_BattleSummonKjataTargetWaveInitFlag |= 1;
        g_BattleSummonKjataWaveTargets = (struct BattleFxKjataWaveTargets *)(Gfx_GetPsxScratchpadPtr(0));
    }
    if (g_BattleIsPaused != 0) {
        return;
    }
    if (task->frame == 0) {
        task->savedHeight = actor->waveHeight;
        task->savedFlags = actor->flags;
    }
    g_BattleSummonKjataWaveTargets->waveOffsetY = 0;
    g_BattleSummonKjataWaveTargets->waveOffsetA = 0;
    g_BattleSummonKjataWaveTargets->waveOffsetB = 0xEC78;
    TransformVectorToInt16(&g_BattleSummonKjataLightMatrix, (void *)((int)g_BattleSummonKjataWaveTargets), (void *)((int)g_BattleSummonKjataWaveTargets));
    g_BattleSummonKjataWaveTargets->heightA = actor->posX - (g_BattleSummonKjataWaveTargets->waveOffsetA + g_BattleSummonKjataLightMatrix.t[0]);
    g_BattleSummonKjataWaveTargets->actorOffsetY = 0;
    g_BattleSummonKjataWaveTargets->heightB = actor->posZ - (g_BattleSummonKjataWaveTargets->waveOffsetB + g_BattleSummonKjataLightMatrix.t[2]);
    dist = SqrtToInt(NormalizeVectorFixed((char *)g_BattleSummonKjataWaveTargets + 8, (char *)g_BattleSummonKjataWaveTargets + 8));
    fraction = (dist % 384 << 12) / 384;
    dist = dist / 384;
    actor->waveHeight = ((BattleFxKjataDrawHandle *)g_BattleSummonKjataDrawHandleDescriptor[0])[dist].height * (4096 - fraction) + ((BattleFxKjataDrawHandle *)g_BattleSummonKjataDrawHandleDescriptor[0])[dist + 1].height * fraction >> 12;
    if (actor->waveHeight != task->savedHeight) {
        *(char *)&actor->flags |= 0x10;
    }
    (task->frame)++;
    if (task->frame >= 75) {
        actor->waveHeight = task->savedHeight;
        actor->flags = actor->flags & 0xFFFFFFEF | task->savedFlags & 0x10;
        task->actorIndex = 0xFFFF;
    }
}

// Allocates BattleFx_SummonKjataJitterEnvelopeTask and stores the four arguments in it.
// FUNCTION: FF7 0x005011ff
void __cdecl BattleFx_SummonBeginKjataJitterEnvelope(int amplitude, int duration, int holdFrames, int fadeStep)
{
    BattleFxSummonJitterEnvelope *slot;

    slot = (BattleFxSummonJitterEnvelope *)BATTLE_NEW_TASK_SLOT(BattleFx_SummonKjataJitterEnvelopeTask);
    slot->param1 = amplitude;
    slot->param2 = duration;
    slot->param3 = holdFrames;
    slot->param4 = fadeStep;
}

// Camera jitter envelope that returns while g_BattleIsPaused is set. The displacement rises with
// frameCount over riseFrames, holds at amplitude for holdFrames, then falls over fallFrames, scaled
// by the frame's ratio within each phase. After the fall it sets ownerSlot to 0xFFFF, clears
// g_BattleCameraTransform.posY and returns. Otherwise it sets g_BattleCameraTransform.posY to the
// displacement, alternating in sign by the parity of frameCount, and advances frameCount.
// FUNCTION: FF7 0x0050124e
void __cdecl BattleFx_SummonKjataJitterEnvelopeTask(void)
{
    struct {
        int ratio;
        BattleFxJitterEnvelope *p;
        int frame;
        int value;
    } local; /* Stack frame layout: see FRAME UNION in lib/codegen.h. */

    local.p = (BattleFxJitterEnvelope *)BATTLE_CURRENT_TASK_SLOT;
    if (g_BattleIsPaused != 0) {
        return;
    }
    local.frame = local.p->frameCount;
    if (local.frame < local.p->riseFrames) {
        local.ratio = (local.frame << 12) / local.p->riseFrames;
        local.value = local.p->amplitude * local.ratio >> 12;
    } else {
        local.frame -= local.p->riseFrames;
        if (local.frame < local.p->holdFrames) {
            local.value = local.p->amplitude;
        } else {
            local.frame -= local.p->holdFrames;
            if (local.frame < local.p->fallFrames) {
                local.ratio = (local.frame << 12) / local.p->fallFrames;
                local.value = local.p->amplitude * (0x1000 - local.ratio) >> 12;
            } else {
                local.p->ownerSlot = 0xFFFF;
                g_BattleCameraTransform.posY = 0;
                return;
            }
        }
    }
    g_BattleCameraTransform.posY = (local.p->frameCount & 1) ? local.value : -local.value;
    (local.p->frameCount)++;
}

// One frame of the screen flash pulse on the current task slot; returns without advancing while
// g_BattleIsPaused is nonzero. On frame 0 it calls BattleFx_StartScreenFlashRamp(7), on frame 0xC
// BattleFx_FadeOutScreenFlashRamp(10) and frees the slot. The frame counter advances each frame.
// FUNCTION: FF7 0x00501377
void __cdecl BattleFx_SummonKjataScreenFlashPulseTask(void)
{
    BattleFxPhaseControllerTask *task;

    task = (BattleFxPhaseControllerTask *)BATTLE_CURRENT_TASK_SLOT;
    if (g_BattleIsPaused != 0) {
        return;
    }
    if (task->frameCount == 0) {
        BattleFx_StartScreenFlashRamp(7);
    }
    if (task->frameCount == 12) {
        BattleFx_FadeOutScreenFlashRamp(10);
        task->stage = 0xFFFF;
    }
    (task->frameCount)++;
}
} /* extern "C" */
