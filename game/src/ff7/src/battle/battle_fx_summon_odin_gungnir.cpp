// src/ff7/src/battle/battle_fx_summon_odin_gungnir.cpp
// Original: unknown (no retail __FILE__ path names this TU)
// Contents: Odin Gungnir summon effect: loads its resources and runs a camera script alongside the
//   Odin timeline. A pool of sprite callbacks drives falling, damped and fading particles, while
//   growing, pulsing and billboard models, flash and color-ramp overlays, and the actor fade are
//   separate tasks.
/* C++ TU (retail .cpp); extern "C" keeps C symbol linkage. */
#include "lib/enums/sound.h"
#include "ff7/types/battle.h"
#include "ff7/types/battle_summon.h"
#include "lib/codegen.h"
#include "ff7/battle_tasks.h"
#include "lib/types/graphics.h"
#include "ff7/enums/battle.h"
#include "ff7/api/battle.h"
#include "lib/api/graphics.h"
#include "ff7/api/menu.h"
#include "lib/types/polygon.h"
#include "ff7/camera_script.h"
#include <stdlib.h>
#include <string.h>
#include "lib/api/sound.h"
extern "C" {

// clang-format off
// GLOBAL: FF7 0x007ffda0
unsigned char g_BattleSummonOdinGSoundGroup0[16] EXE_DATA;
// GLOBAL: FF7 0x007ffdb0
unsigned char g_BattleSummonOdinGSoundGroup1[16] EXE_DATA;
// GLOBAL: FF7 0x007ffdc0
unsigned char g_BattleSummonOdinGSoundGroup2[16] EXE_DATA;
// GLOBAL: FF7 0x007ffdd0
unsigned char g_BattleSummonOdinGSoundGroup3[16] EXE_DATA;
// GLOBAL: FF7 0x007ffde0
unsigned char g_BattleSummonOdinGSoundGroup4[16] EXE_DATA;
// clang-format on
// GLOBAL: FF7 0x007ffdf0
unsigned int g_BattleSummonOdinGSoundGroupPointers[6] = {(unsigned int)&g_BattleSummonOdinGSoundGroup0, (unsigned int)&g_BattleSummonOdinGSoundGroup1, (unsigned int)&g_BattleSummonOdinGSoundGroup2, (unsigned int)&g_BattleSummonOdinGSoundGroup3, (unsigned int)&g_BattleSummonOdinGSoundGroup4, 0x00000000};
// clang-format off
// GLOBAL: FF7 0x007ffe08
int g_BattleSummonOdinGVertexDeltasParam1 = 1728;
// clang-format on
unsigned char g_rawData_007ffe0c[4] = {0xe8, 0x03, 0x01, 0x00};
// clang-format off
// GLOBAL: FF7 0x007ffe10
unsigned char g_rawData_007ffe10[500] EXE_DATA;
// clang-format on

unsigned char g_rawData_00800004[4] = {0xe0, 0xfb, 0x01, 0x00};
// clang-format off
// GLOBAL: FF7 0x00800008
unsigned char g_rawData_00800008[56] EXE_DATA;
// GLOBAL: FF7 0x00800040
int g_BattleSummonOdinGVertexDeltasData1 = 1093;
// clang-format on
unsigned char g_rawData_00800044[4] = {0x1b, 0x01, 0x01, 0x00};
// clang-format off
// GLOBAL: FF7 0x00800048
unsigned char g_rawData_00800048[2044] EXE_DATA;
// clang-format on
unsigned char g_rawData_00800844[4] = {0x48, 0x01, 0x20, 0x02};
// clang-format off
// GLOBAL: FF7 0x00800848
unsigned char g_rawData_00800848[2968] EXE_DATA;
// clang-format on

// clang-format off
// GLOBAL: FF7 0x008013e0
int g_BattleSummonOdinGVertexDeltasParam2 = 1728;
// clang-format on
unsigned char g_rawData_008013e4[4] = {0xe8, 0x03, 0x01, 0x00};
// clang-format off
// GLOBAL: FF7 0x008013e8
unsigned char g_rawData_008013e8[3128] EXE_DATA;
// GLOBAL: FF7 0x00802020
int g_BattleSummonOdinGVertexDeltasData2 = 0x0080AA7E;
// clang-format on
unsigned char g_rawData_00802024[4] = {0x30, 0x02, 0x38, 0x02};
// clang-format off
// GLOBAL: FF7 0x00802028
unsigned char g_rawData_00802028[2444] EXE_DATA;
// clang-format on

// GLOBAL: FF7 0x008029b8
short g_BattleSummonOdinGVertexDeltasTable1[863] EXE_DATA;
// GLOBAL: FF7 0x00803078
short g_BattleSummonOdinGVertexDeltasTable2[863] EXE_DATA;
// clang-format off
// GLOBAL: FF7 0x00803738
int g_BattleSummonOdinGResourceDef = 0x00C840B6;
// clang-format on
int g_BattleSummonOdinGResourceDefHeadPtr[1] = {
    (int)&g_BattleFxSummonOdinGungnirResourceNames[0x0]};
// clang-format off
// GLOBAL: FF7 0x00803740
int g_BattleSummonOdinGResourceDefDataTail[58] EXE_DATA = {
    0x0, 0x0, 0x0, 0, (int)&g_BattleFxSummonOdinGungnirResourceNames[0xc], 0x0,
    0x0, 0x0, 0, (int)&g_BattleFxSummonOdinGungnirResourceNames[0x18], 0x0, 0x0,
    0x0, 0, (int)&g_BattleFxSummonOdinGungnirResourceNames[0x24], 0x0, 0x0, 0x0,
    0, (int)&g_BattleFxSummonOdinGungnirResourceNames[0x30], 0x0, 0x0, 0x0, 0,
    (int)&g_BattleFxSummonOdinGungnirResourceNames[0x3c], (int)&g_BattleFxSummonOdinGungnirResourceNames[0x48], 0x0, 0x0, 0, (int)&g_BattleFxSummonOdinGungnirResourceNames[0x54],
    (int)&g_BattleFxSummonOdinGungnirResourceNames[0x60], 0x0, 0x0, 0, (int)&g_BattleFxSummonOdinGungnirResourceNames[0x70], (int)&g_BattleFxSummonOdinGungnirResourceNames[0x7c],
    0x0, 0x0, 0, (int)&g_BattleFxSummonOdinGungnirResourceNames[0x88], 0x0, 0x0,
    0x0, 0, (int)&g_BattleFxSummonOdinGungnirResourceNames[0x90], 0x0, 0x0, 0x0,
    0, (int)&g_BattleFxSummonOdinGungnirResourceNames[0x9c], (int)&g_BattleFxSummonOdinGungnirResourceNames[0xac], 0x0, 0x0, 0,
    (int)&g_BattleFxSummonOdinGungnirResourceNames[0xbc], 0x0, 0x0, 0x0
};
// GLOBAL: FF7 0x00803828
unsigned char g_BattleSummonOdinGCameraScript1[336] EXE_DATA;
// GLOBAL: FF7 0x00803978
int g_BattleSummonOdinGCameraScript2[2] EXE_DATA;
// GLOBAL: FF7 0x00803980
unsigned char g_rawData_00803980[324] EXE_DATA;
// clang-format on
// GLOBAL: FF7 0x00803ac4
BattleSummonOdinGungnirParticle *g_BattleSummonOdinParticleRecordPool = (BattleSummonOdinGungnirParticle *)&g_BattleSummonOdinGParticleRecordPool;
// clang-format off
// GLOBAL: FF7 0x00803ac8
struct BattleSummonOdinGAnimDataAC8 g_BattleSummonOdinGParticleSprite EXE_DATA;
// GLOBAL: FF7 0x00803ad8
unsigned char g_rawData_00803ad8[32] EXE_DATA;
// GLOBAL: FF7 0x00803af8
struct BattleSummonOdinGAnimDataAF8 g_BattleSummonOdinGFadingSprite EXE_DATA;
// GLOBAL: FF7 0x00803b08
PsxMatrix g_BattleSummonOdinGBillboardMatrix EXE_DATA;
// GLOBAL: FF7 0x00803b28
struct BattleSpecMizufukiSpriteRequest2 g_BattleSummonOdinGAttachmentSprite EXE_DATA;
// GLOBAL: FF7 0x00803b38
PsxMatrix g_BattleSummonOdinGParticleMatrix EXE_DATA;
// GLOBAL: FF7 0x00803b58
struct BattleSpecMizufukiSpriteRequest2 g_BattleSummonOdinGDebrisSprite EXE_DATA;
// GLOBAL: FF7 0x00803b68
PsxMatrix g_BattleSummonOdinGDebrisMatrix EXE_DATA;
// GLOBAL: FF7 0x00803b88
struct BattleSummonOdinGAnimDataB88 g_BattleSummonOdinGSpinningModelA EXE_DATA;
// GLOBAL: FF7 0x00803b98
struct BattleSummonOdinGAnimDataB88 g_BattleSummonOdinGSpinningModelB EXE_DATA;
// clang-format on
// GLOBAL: FF7 0x00803ba8
PsxMatrix g_BattleSummonOdinGLeftMatrix EXE_DATA;
// clang-format off
// GLOBAL: FF7 0x00803bc8
PsxMatrix g_BattleSummonOdinGRightMatrix EXE_DATA;
// The viewport header (left, top, right and bottom shorts) and the 16-byte primitive record the code clears with an intrinsic
// memset: VC5 stores to absolute addresses only through a member designator, so the record is a member.
typedef struct BattleOdinViewport {
    unsigned char header[8];
    short left;
    short top;
    short right;
    short bottom;
    int record[4];
} BattleOdinViewport;
// GLOBAL: FF7 0x00803be8
BattleOdinViewport g_BattleSummonOdinGPrimitiveRecords EXE_DATA;
// GLOBAL: FF7 0x00803c08
struct BattleSummonOdinGAnimDataB88 g_BattleSummonOdinGGrowingModel EXE_DATA;
// GLOBAL: FF7 0x00803c18
struct BattleSummonOdinGAnimDataB88 g_BattleSummonOdinGPulsingModel EXE_DATA;
// GLOBAL: FF7 0x00803c28
struct BattleSummonOdinGSpriteDrawRequest g_BattleSummonOdinGSpriteDrawRequest EXE_DATA;

// clang-format on
unsigned char g_rawData_00803c5c[4] = {0xa8, 0x00, 0x00, 0x00};
// The ramp model's draw words and its scale matrix: the ramp task writes the same scale to the
// three diagonal entries.
typedef struct {
    int drawMode;
    int drawFlags;
    short scale[3][3];
    short pad;
} BattleOdinRampScale;
// GLOBAL: FF7 0x00803c60
BattleOdinRampScale g_BattleSummonOdinGAnimDataC60 EXE_DATA;

unsigned char g_rawData_00803c7c[4] = {0x00, 0x00, 0x30, 0xf8};
// GLOBAL: FF7 0x00803c80
unsigned char g_rawData_00803c80[8] EXE_DATA;
// clang-format off
// GLOBAL: FF7 0x00803c88
int g_BattleSummonOdinGAnimDataC88 = 2000;
// clang-format on
unsigned char g_rawData_00803c8c[4] = {0x9c, 0xff, 0x00, 0x00};
// clang-format off
// GLOBAL: FF7 0x00803c90
int g_BattleSummonOdinGAnimDataC90 = 2000;
// clang-format on
unsigned char g_rawData_00803c94[4] = {0x64, 0x00, 0x00, 0x00};
// clang-format off
// GLOBAL: FF7 0x00803c98
int g_BattleSummonOdinGAnimDataC98 = 4000;
// clang-format on
unsigned char g_rawData_00803c9c[4] = {0xd4, 0xfe, 0x00, 0x00};
// clang-format off
// GLOBAL: FF7 0x00803ca0
struct SVECTOR g_BattleSummonOdinGAnimDataCA0[2] EXE_DATA;

// GLOBAL: FF7 0x00803cb0
int g_BattleSummonOdinGVarCB0 = 3000;
// clang-format on
// GLOBAL: FF7 0x00803cb4
short g_BattleSummonOdinGVarCB4 = (-300);
// clang-format off
// GLOBAL: FF7 0x00803cb8
int g_BattleSummonOdinGVarCB8 = 3000;
// clang-format on
// GLOBAL: FF7 0x00803cbc
short g_BattleSummonOdinGVarCBC = 300;
// clang-format off
// GLOBAL: FF7 0x00803cc0
struct BattleSummonOdinGAnimDataCC0 g_BattleSummonOdinGAnimatedSprite EXE_DATA;
// clang-format on
// GLOBAL: FF7 0x00803cd0
short g_BattleSummonOdinGTaskTimingSchedule[8] EXE_DATA;
// clang-format off
// GLOBAL: FF7 0x00803ce0
struct BattleFxOdinGungnirAnimData g_BattleSummonOdinGAnimDataCE0 EXE_DATA;

// clang-format on
unsigned char g_rawData_00803cf4[4] = {0x80, 0x00, 0x00, 0x00};
// GLOBAL: FF7 0x00803cf8
unsigned char g_rawData_00803cf8[8] EXE_DATA;
// GLOBAL: FF7 0x00803d00
unsigned char g_BattleSummonOdinGAnimDataD00[16] EXE_DATA;
// clang-format off
// GLOBAL: FF7 0x00803d10
struct BattleSummonOdinGAnimDataD10 g_BattleSummonOdinGTaskTransformMatrix EXE_DATA;
// GLOBAL: FF7 0x00803d30
int g_BattleSummonOdinGAnimDataD30[2] EXE_DATA;
// GLOBAL: FF7 0x00803d38
int g_BattleSummonOdinGAnimDataD38 = 0x0A790000;
// GLOBAL: FF7 0x00803d40
short g_BattleSummonOdinGVectorD40[4] EXE_DATA;
// clang-format on
// GLOBAL: FF7 0x00803d48
int g_BattleSummonOdinGTimelinePairs[8] EXE_DATA;
// GLOBAL: FF7 0x00803d68
short g_BattleSummonOdinGAnimDataD68[4] EXE_DATA;
// clang-format off
// GLOBAL: FF7 0x00803d70
unsigned char g_BattleFxSummonOdinGungnirResourceNames[200] EXE_DATA;
// GLOBAL: FF7 0x00ac60a0
unsigned char g_BattleSummonOdinTimelineScratchReady = 0;
// GLOBAL: FF7 0x00ac60a4
unsigned char g_BattleSummonOdinTriangleScratchReady = 0;
// GLOBAL: FF7 0x00ac60a8
int g_BattleSummonOdinGStateA8 = 0;
// GLOBAL: FF7 0x00ac60ac
unsigned char g_BattleSummonOdinGTaskSlotAC[4] = {0};
// GLOBAL: FF7 0x00ac60b0
unsigned char g_BattleSummonOdinRampScratchReady = 0;
// GLOBAL: FF7 0x00ac60b4
PsxMatrix *g_pBattleSummonOdinRampMatrix = 0;
// GLOBAL: FF7 0x00ac60b8
void (__cdecl *g_BattleSummonOdinGParticleBuffer[500])(int) = {0};
// The target actor, then the base of the camera script's operand pool: a negative operand -n reads
// operandPool[n].
typedef struct {
    int actorIdx;
    short pad4;
    short operandPool[1];
} BattleOdinTargetActor;
// GLOBAL: FF7 0x00ac6888
BattleOdinTargetActor g_BattleSummonOdinGTargetActorIdx = {0};
unsigned char g_bssPad_00ac6890[24] = {0};
// One Gouraud-shaded quad primitive: the ordering tag, then a colour word (code in the top byte) and
// a screen position for each corner.
typedef struct {
    int tag;
    int color0;
    int xy0;
    int color1;
    int xy1;
    int color2;
    int xy2;
    int color3;
    int xy3;
} BattleOdinGouraudQuad;
// Four banks of sixteen quads, initialised by BattleFx_SummonOdinGungnirSpinningModelPairTask.
// GLOBAL: FF7 0x00ac68a8
BattleOdinGouraudQuad g_BattleSummonOdinGRecordBuffer1[4][16] = {0};
// GLOBAL: FF7 0x00ac71a8
unsigned char g_BattleSummonOdinGTaskSlot71A8[0x4] = {0};
unsigned char g_bssPad_00ac71ac[4] = {0};
unsigned char g_bssPad_00ac71b0[1720] = {0};
// GLOBAL: FF7 0x00ac7868
BattleFxOdinGungnirScratchBlock *g_BattleSummonOdinTriangleDataBlock = 0;
// GLOBAL: FF7 0x00ac786c
unsigned char g_BattleSummonOdinFlashViewportReady = 0;
// GLOBAL: FF7 0x00ac7870
struct BattleFxOdinTrailState *g_pBattleSummonOdinTrailState = 0;
unsigned char g_bssPad_00ac7874[4] = {0};
// GLOBAL: FF7 0x00ac7878
unsigned char g_BattleSummonOdinGParticleRecordPool[9998] = {0};
unsigned char g_bssPad_00ac9f88[122096] = {0};
// The first word of a camera track (BattleFxCameraOrbitState): the rest of the track follows in
// separate objects.
typedef struct {
    short mode;
    short stepCount;
} BattleOdinCameraTrackHead;
// GLOBAL: FF7 0x00ae7c78
BattleOdinCameraTrackHead g_BattleSummonOdinFocusTrackHead = {0};
unsigned char g_bssPad_00ae7c7c[4] = {0};
unsigned char g_bssPad_00ae7c80[4] = {0};
// GLOBAL: FF7 0x00ae7c84
struct BattleSummonOdinGVectorD4EC g_BattleSummonOdinFocusTrackAttach = {0};
// GLOBAL: FF7 0x00ae7c88
int g_BattleSummonOdinFocusTrackPosXY = 0;
// GLOBAL: FF7 0x00ae7c8c
int g_BattleSummonOdinFocusTrackPosZ = 0;
unsigned char g_bssPad_00ae7c90[20] = {0};
// GLOBAL: FF7 0x00ae7ca4
struct BattleFxTimelineState *g_BattleSummonOdinGVar7CA4 = 0;
unsigned char g_bssPad_00ae7ca8[4] = {0};
// GLOBAL: FF7 0x00ae7cac
struct BattleFxOdinSpawnOrigin *g_BattleSummonOdinGVar7CAC = 0;
// GLOBAL: FF7 0x00ae7cb0
struct BattleOdinGungnirSprite g_BattleSummonOdinGMatrixBuffer7CB0[15] = {0};
unsigned char g_bssPad_00ae7d64[4] = {0};
unsigned char g_bssPad_00ae7d68[13312] = {0};
// GLOBAL: FF7 0x00aeb168
struct BattleSummonOdinGMatrixB168 g_BattleSummonOdinGMatrixB168 = {0};
unsigned char g_bssPad_00aeb188[8] = {0};
// GLOBAL: FF7 0x00aeb190
// PORT(bounds): one PsxMatrix.
short g_BattleSummonOdinGParamB190[16] = {0};
#define g_BattleSummonOdinGParamB198 (g_BattleSummonOdinGParamB190[4])
// The last diagonal entry and the translation of the packed matrix that starts at
// g_BattleSummonOdinGParamB190.
#pragma pack(push, 2)
typedef struct {
    short m22;
    int tx;
    int ty;
    int tz;
    short pad;
} BattleOdinPackedMatrixTail;
#pragma pack(pop)
#define g_BattleSummonOdinGParamB1A0 (*(BattleOdinPackedMatrixTail *)&g_BattleSummonOdinGParamB190[8])
// GLOBAL: FF7 0x00aeb1b0
struct BattleFxOdinGungnirFadeState *g_BattleSummonOdinGVarB1B0 = 0;
// GLOBAL: FF7 0x00aeb1b4
BattleFxCameraOrbitState *g_pBattleSummonOdinCameraTrack = 0;
// GLOBAL: FF7 0x00aeb1b8
BattleFxCameraOrbitState *g_pBattleSummonOdinCameraOther = 0;
// GLOBAL: FF7 0x00aeb1bc
int g_BattleSummonOdinGVarB1BC = 0;
// GLOBAL: FF7 0x00aeb1c0
struct Vec3sPacked *g_BattleSummonOdinGVarB1C0 = 0;
// GLOBAL: FF7 0x00aeb1c4
unsigned char g_BattleSummonOdinRingScratchReady = 0;
// GLOBAL: FF7 0x00aeb1c8
unsigned char g_BattleSummonOdinPoolScratchReady = 0;
unsigned char g_bssPad_00aeb1cc[4] = {0};
// GLOBAL: FF7 0x00aeb1d0
unsigned char g_BattleSummonOdinGTaskSlotB1D0[0x4] = {0};
unsigned char g_bssPad_00aeb1d4[4] = {0};
unsigned char g_bssPad_00aeb1d8[1724] = {0};
// GLOBAL: FF7 0x00aeb894
unsigned char g_BattleSummonOdinQuadScratchReady = 0;
// GLOBAL: FF7 0x00aeb898
BattleFxOdinGungnirScratchBlock *g_BattleSummonOdinQuadDataBlock = 0;
// GLOBAL: FF7 0x00aeb89c
struct BattleFxBladeBeamTrailPoint *g_BattleSummonOdinGVarB89C = 0;
// The two alternating banks of the spear trail's endpoints.
// GLOBAL: FF7 0x00aeb8a0
struct BattleFxOdinTrailSlot g_BattleSummonOdinGTaskStateB8A0[2] = {0};

// g_BattleSummonOdinGAnimTableB8C0 is indexed by the code as an array (read by
// BattleFx_SummonOdinGungnirPoolParticleEmitterTask). The span runs to the next named definition of
// the TU; the TU's pieces inside 0xaeb8c0..0xaed4e0 are aliases.
// GLOBAL: FF7 0x00aeb8c0
BattleFxOdinGungnirPoolParticle g_BattleSummonOdinGAnimTableB8C0[360] = {0};
// GLOBAL: FF7 0x00aed4e0
BattleOdinCameraTrackHead g_BattleSummonOdinEyeTrackHead = {0};
unsigned char g_bssPad_00aed4e4[4] = {0};
unsigned char g_bssPad_00aed4e8[4] = {0};
// GLOBAL: FF7 0x00aed4ec
struct BattleSummonOdinGVectorD4EC g_BattleSummonOdinEyeTrackAttach = {0};
// GLOBAL: FF7 0x00aed4f0
int g_BattleSummonOdinEyeTrackPosXY = 0;
// GLOBAL: FF7 0x00aed4f4
int g_BattleSummonOdinEyeTrackPosZ = 0;
unsigned char g_bssPad_00aed4f8[20] = {0};
// GLOBAL: FF7 0x00aed50c
unsigned char g_BattleSummonOdinFadeScratchReady = 0;
// GLOBAL: FF7 0x00aed510
unsigned char g_BattleSummonOdinSpawnScratchReady = 0;
// GLOBAL: FF7 0x00aed514
unsigned char g_BattleSummonOdinTrailScratchReady = 0;
// GLOBAL: FF7 0x00aed518
unsigned char g_BattleSummonOdinSpinViewportReady = 0;
unsigned char g_bssPad_00aed51c[4] = {0};
// GLOBAL: FF7 0x00aed520
struct GfxTableCursor *g_BattleSummonOdinGLoadedResTable = 0;
unsigned char g_bssPad_00aed524[4] = {0};
// GLOBAL: FF7 0x00aed528
struct GfxRotationAngles2 g_BattleSummonOdinGInitialAngles = {0};
// GLOBAL: FF7 0x00aed530
PsxMatrix g_BattleSummonOdinGMatrixD530 = {0};
// GLOBAL: FF7 0x00aed550
short g_BattleSummonOdinGTaskSlotD550[2] = {0};
unsigned char g_bssPad_00aed554[4] = {0};
// GLOBAL: FF7 0x00aed558
short g_BattleSummonOdinGTimerD558 = 0;
unsigned char g_bssPad_00aed55c[4] = {0};
// GLOBAL: FF7 0x00aed560
BattleFxOdinGungnirPlacedPoint g_BattleSummonOdinGSpriteReqD560 = {0};
// GLOBAL: FF7 0x00aed570
int g_BattleSummonOdinGTaskSlotD570 = 0;
// GLOBAL: FF7 0x00aed574
int g_BattleSummonOdinGVarD574 = 0;
unsigned char g_bssPad_00aed578[4] = {0};
// GLOBAL: FF7 0x00aed57c
int g_BattleSummonOdinGVarD57C = 0;
// GLOBAL: FF7 0x00aed580
int g_BattleSummonOdinGVarD580 = 0;
// GLOBAL: FF7 0x00aed584
int g_BattleSummonOdinGVarD584 = 0;
// GLOBAL: FF7 0x00aed588
int g_BattleSummonOdinGVarD588 = 0;
// GLOBAL: FF7 0x00aed58c
int g_BattleSummonOdinGVarD58C = 0;
// GLOBAL: FF7 0x00aed590
int g_BattleSummonOdinGVarD590 = 0;
unsigned char g_bssPad_00aed594[4] = {0};
// clang-format on

#pragma intrinsic(memset)

#pragma intrinsic(memcpy)
#pragma function(memcpy)

// For a nonnull battle scene and absent g_BattleSummonOdinGLoadedResTable resource, initializes a default-duration
// record using SUMMON/odin1 path, creates resource category 0xC through g_BattleSummonOdinGResourceDef with the
// scene's model table bank, and registers g_BattleSummonOdinGSoundGroupPointers sound groups.
// FUNCTION: FF7 0x004a0a40
void __cdecl BattleFx_SummonLoadResOdinGungnir(void)
{
    GfxModelTableBank *stage;
    GfxResourceRequest requestSlot;
    int kind;
    char pathText[200];
    GfxResourceRequest *pRequest;
    int resourceTable;

    if (g_pBattle3dScene != 0 && g_BattleSummonOdinGLoadedResTable == 0) {
        kind = 0xC;
        resourceTable = (int)&g_BattleSummonOdinGResourceDef;
        stage = (GfxModelTableBank *)g_pBattle3dScene->modelTableBank;
        pRequest = &requestSlot;
        Gfx_InitResourceRequest(pRequest);
        ((BattleFxDiamondCardResource *)pRequest)->groupTag = 0;
        // STRING: FF7 0x00803e38
        ((BattleFxDiamondCardResource *)pRequest)->resourcePath = (int)BattleFx_BuildResourcePath("SUMMON/odin1", pathText);
        Gfx_LoadModelTableIfAbsent(kind, resourceTable, pRequest, &g_BattleSummonOdinGLoadedResTable, stage);
        SfxRegisterSoundGroups((struct SoundGroup **)&g_BattleSummonOdinGSoundGroupPointers);
    }
}

// Clears g_BattleSummonOdinGInitialAngles and three 30-byte matrices, sets the spear matrix's
// diagonal (g_BattleSummonOdinGParamB190[0], g_BattleSummonOdinGParamB198 and
// g_BattleSummonOdinGParamB1A0.m22) to 0x1000/-0x1000/-0x1000, calls BattleFx_SummonBeginOdinGungnir
// with both arguments, and returns zero.
// FUNCTION: FF7 0x004a0ae1
int __cdecl BattleFx_SummonEnterOdinGungnir(int targetMask, int actorIdx)
{
    g_BattleSummonOdinGInitialAngles.angleZ = 0;
    g_BattleSummonOdinGInitialAngles.angleY = g_BattleSummonOdinGInitialAngles.angleZ;
    g_BattleSummonOdinGInitialAngles.angleX = g_BattleSummonOdinGInitialAngles.angleY;
    memset(&g_BattleSummonOdinGMatrixD530, 0, 0x1E);
    memset(&g_BattleSummonOdinGMatrixB168, 0, 0x1E);
    memset(g_BattleSummonOdinGParamB190, 0, 0x1E);
    g_BattleSummonOdinGParamB190[0] = 0x1000;
    g_BattleSummonOdinGParamB1A0.m22 = 0xF000;
    g_BattleSummonOdinGParamB198 = g_BattleSummonOdinGParamB1A0.m22;
    BattleFx_SummonBeginOdinGungnir(targetMask, actorIdx);
    return 0;
}

// Refreshes render-state chain and loads Odin Gungnir resources. Selects the first of ten actorMask
// actor bits into g_BattleSummonOdinGTargetActorIdx, retaining prior selection if none; obtains its
// target-bone position into position; positionZ, which the code compares with actorIndex's Z, is a
// separate local the call never writes. If it is greater writes it minus 3400 to matrix Z;
// otherwise sets angle 0x800 and writes it plus 3400. Writes position's low short as matrix X and
// builds rotation, preserving conditional angle retention. Calls
// BattleFx_SummonOdinGungnirComputeVertexDeltas for two distinct mesh/table/output groups, clears
// g_BattleSummonOdinGStateA8 and visits parts of nonnull resource fields zero/one with separate
// callbacks. Schedules BattleFx_SummonOdinGungnirTimelineTask with eight copied output bytes,
// consumes rand bit 0x100 to choose g_BattleSummonOdinGCameraScript1 or 2 and sets stage-hide flag
// eight.
// FUNCTION: FF7 0x004a0b6d
void __cdecl BattleFx_SummonBeginOdinGungnir(int targetMask, int casterIdx)
{
    SVECTOR position;
    int slot;
    int slotPtr;
    int partEntry;

    g_BattleOverlayDrawListHead = Gfx_GetPsxPacketScratchPtr();
    BattleFx_SummonLoadResOdinGungnir();
    for (slot = 0; slot < 10; slot++) {
        if ((targetMask & 1 << slot) != 0) {
            g_BattleSummonOdinGTargetActorIdx.actorIdx = slot;
            break;
        }
    }
    Battle_GetBoneWorldPos(g_BattleSummonOdinGTargetActorIdx.actorIdx, g_BattleActorRecords[g_BattleSummonOdinGTargetActorIdx.actorIdx].targetBone, &position.vx);
    if (position.vz > g_BattleActorRecords[casterIdx].posZ) {
        g_BattleSummonOdinGMatrixD530.t[2] = position.vz - 0xD48;
    } else {
        g_BattleSummonOdinGInitialAngles.angleY = 0x800 /* 180 deg */;
        g_BattleSummonOdinGMatrixD530.t[2] = position.vz + 0xD48;
    }
    g_BattleSummonOdinGMatrixD530.t[0] = position.vx;
    RotMatrix((SVECTOR *)&g_BattleSummonOdinGInitialAngles, &g_BattleSummonOdinGMatrixD530);
    BattleFx_SummonOdinGungnirComputeVertexDeltas(&g_BattleSummonOdinGVertexDeltasParam1, (struct Vec3sPacked *)g_BattleSummonOdinGVertexDeltasTable1, (struct Vec3sPacked *)&g_BattleSummonOdinGTaskSlot71A8);
    BattleFx_SummonOdinGungnirComputeVertexDeltas(&g_BattleSummonOdinGVertexDeltasParam2, (struct Vec3sPacked *)g_BattleSummonOdinGVertexDeltasTable2, (struct Vec3sPacked *)&g_BattleSummonOdinGTaskSlotB1D0);
    g_BattleSummonOdinGStateA8 = 0;
    partEntry = Gfx_ModelTableGetRenderObject(0, g_BattleSummonOdinGLoadedResTable);
    if (partEntry != 0) {
        Gfx_ForEachPolygonSetPart((DxGroupPartCallback)BattleFx_SummonOdinGungnirBlendPolygonSetVerticesResource0, *(int *)((char *)partEntry + 4));
    }
    partEntry = Gfx_ModelTableGetRenderObject(1, g_BattleSummonOdinGLoadedResTable);
    if (partEntry != 0) {
        Gfx_ForEachPolygonSetPart((DxGroupPartCallback)BattleFx_SummonOdinGungnirBlendPolygonSetVerticesResource1, *(int *)((char *)partEntry + 4));
    }
    slotPtr = (int)BATTLE_NEW_TASK_SLOT(BattleFx_SummonOdinGungnirTimelineTask);
    *(Int64Pair *)((char *)slotPtr + 4) = *(Int64Pair *)(&position);
    if ((rand() & 0x100) != 0) {
        BattleFx_OdinGungnirSpawnCameraScript(&g_BattleSummonOdinGCameraScript1, (int)&g_BattleSummonOdinGMatrixD530, casterIdx);
    } else {
        BattleFx_OdinGungnirSpawnCameraScript(&g_BattleSummonOdinGCameraScript2, (int)&g_BattleSummonOdinGMatrixD530, casterIdx);
    }
    g_BattleStageHideFlags |= 8;
}

// Blends two short vectors selected by vertexIndex and writes the result as three floats at outVec.
// The base vector is entry vertexIndex of g_BattleSummonOdinGVertexDeltasTable1, the offset entry
// vertexIndex of g_BattleSummonOdinGTaskSlot71A8, and the weight is
// (0x1000 - g_BattleSummonOdinGStateA8) applied Q12 (>> 12) to the offset. unused is not read.
// FUNCTION: FF7 0x004a0d45
void __cdecl BattleFx_SummonOdinGungnirBlendPolygonSetVerticesResource0(int vertexIndex, int unused, BattleFxHellBomberEndVertex *outVec)
{
    int factor;
    Vec3sPacked *ofsRef;
    int blendX;
    int padBlock; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    Vec3sPacked *basePointer;
    int blendedY;
    int blendedZ;

    basePointer = (Vec3sPacked *)(vertexIndex * 8 + (int)g_BattleSummonOdinGVertexDeltasTable1);
    ofsRef = (Vec3sPacked *)(vertexIndex * 8 + (char *)&g_BattleSummonOdinGTaskSlot71A8);
    factor = 0x1000 - g_BattleSummonOdinGStateA8;
    blendX = basePointer->vx + (ofsRef->vx * factor >> 12);
    outVec->posX = blendX;
    blendedY = basePointer->vy + (ofsRef->vy * factor >> 12);
    outVec->posY = blendedY;
    blendedZ = basePointer->vz + (ofsRef->vz * factor >> 12);
    outVec->posZ = blendedZ;
}

// Identical in shape to BattleFx_SummonOdinGungnirBlendPolygonSetVerticesResource0 with different
// tables: base vector entry vertexIndex of g_BattleSummonOdinGVertexDeltasTable2,
// offset entry vertexIndex of g_BattleSummonOdinGTaskSlotB1D0, weighted by (0x1000 -
// g_BattleSummonOdinGStateA8) Q12 (>> 12), written as three floats at outVec. unused is not read.
// FUNCTION: FF7 0x004a0ddd
void __cdecl BattleFx_SummonOdinGungnirBlendPolygonSetVerticesResource1(int vertexIndex, int unused, BattleFxHellBomberEndVertex *outVec)
{
    int factor;
    Vec3sPacked *ofsRef;
    int blendX;
    int padBlock; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    Vec3sPacked *basePointer;
    int blendedY;
    int blendedZ;

    basePointer = (Vec3sPacked *)(vertexIndex * 8 + (int)g_BattleSummonOdinGVertexDeltasTable2);
    ofsRef = (Vec3sPacked *)(vertexIndex * 8 + (char *)&g_BattleSummonOdinGTaskSlotB1D0);
    factor = 0x1000 - g_BattleSummonOdinGStateA8;
    blendX = basePointer->vx + (ofsRef->vx * factor >> 12);
    outVec->posX = blendX;
    blendedY = basePointer->vy + (ofsRef->vy * factor >> 12);
    outVec->posY = blendedY;
    blendedZ = basePointer->vz + (ofsRef->vz * factor >> 12);
    outVec->posZ = blendedZ;
}

// Uses the initial sourceBlock dword divided by eight as a record count, subtracts three offsetTable words from
// three words of each sourceBlock+4 eight-byte record into dst, and advances all record pointers by
// eight; padding words are untouched.
// FUNCTION: FF7 0x004a0e75
void __cdecl BattleFx_SummonOdinGungnirComputeVertexDeltas(void *sourceBlock, Vec3sPacked *offsetTable, Vec3sPacked *dst)
{
    Vec3sPacked *sourceRecord;
    int count;
    int index;

    count = *(int *)sourceBlock / 8;
    sourceRecord = (Vec3sPacked *)((int)sourceBlock + 4);
    for (index = 0; index < count; index++) {
        dst->vx = sourceRecord->vx - offsetTable->vx;
        dst->vy = sourceRecord->vy - offsetTable->vy;
        dst->vz = sourceRecord->vz - offsetTable->vz;
        sourceRecord = (Vec3sPacked *)((char *)sourceRecord + 8);
        offsetTable = (Vec3sPacked *)((char *)offsetTable + 8);
        dst = (Vec3sPacked *)((char *)dst + 8);
    }
}

// Allocates a 0x20-byte resource slot for BattleFx_OdinGungnirRunCameraScript and stores the camera
// script and the matrix as dwords and the actor index as a word in it.
// FUNCTION: FF7 0x004a0f12
void __cdecl BattleFx_OdinGungnirSpawnCameraScript(void *cameraScript, int matrix, int actorIndex)
{
    BattleFxCameraTrackSlot *slotPtr;

    slotPtr = (BattleFxCameraTrackSlot *)BATTLE_NEW_TASK_SLOT(BattleFx_OdinGungnirRunCameraScript);
    slotPtr->cameraScript = (int)cameraScript;
    slotPtr->matrix = matrix;
    slotPtr->actorIndex = actorIndex;
}

// Acquires scratch and while unpaused initializes eye/focus durations zero and actor selectors -1
// once. Reads short script commands until both durations nonzero; bit 0x40 selects eye and masking
// 0xC0 selects hold, position, linear target, distance target, acceleration, easing, actor/bone
// attachment, detach or output hold mode eight. Attachment zero uses task actor without changing
// offsets; detach clears selector only. Invalid opcode retires/returns. Distance setup narrows
// differences/predicted other-track endpoint before square-root sums and uses other linear track
// remaining duration; acceleration computes doubled residual over duration squared; easing saves
// base/delta with fraction step 4096/duration. Updates eye then focus, acceleration before linear
// movement, distance base/radius before normalized placement and easing fraction before
// evaluation, decrementing durations. Output also requires unpaused state. With task matrix,
// unattached positions transform fully and attached offsets rotate then add world bone/actor
// position; eye installs/restores matrix, focus uses installed state and can depend on prior state
// when eye mode eight. Without matrix copies position groups directly, ignoring attachments; mode
// eight preserves output.
// FUNCTION: FF7 0x004a0f52
void __cdecl BattleFx_OdinGungnirRunCameraScript(void)
{
    BattleFxSuperNovaCameraScriptState *state;
    int padLocal[45]; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    int unusedStorage[6]; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    int spareSlots[15]; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    Vec3sPacked *offsetPtr;
    int stackWords; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    short opcode;
    BattleFxDebrisSpawnTask *camVector;
    SVECTOR *scratchVec;
    int fraction;
    int track;
    int rotRes;

    state = (BattleFxSuperNovaCameraScriptState *)BATTLE_CURRENT_TASK_SLOT;
    scratchVec = (SVECTOR *)Gfx_GetPsxScratchpadPtr(0);
    offsetPtr = (Vec3sPacked *)((int)scratchVec + 8);
    camVector = (BattleFxDebrisSpawnTask *)((int)offsetPtr + 8);
    if (g_BattleIsPaused == 0) {
        if (state->initialized == 0) {
            g_BattleSummonOdinEyeTrackHead.stepCount = 0;
            g_BattleSummonOdinFocusTrackHead.stepCount = 0;
            (g_BattleSummonOdinEyeTrackAttach.actorIndex) = 0xFFFF;
            (g_BattleSummonOdinFocusTrackAttach.actorIndex) = 0xFFFF;
            state->initialized = 1;
        }
        while (g_BattleSummonOdinEyeTrackHead.stepCount == 0 || g_BattleSummonOdinFocusTrackHead.stepCount == 0) {
            opcode = *(short *)state->scriptCursor;
            state->scriptCursor += 2;
            if ((opcode & 0x40) != 0) {
                g_pBattleSummonOdinCameraTrack = (BattleFxCameraOrbitState *)&g_BattleSummonOdinEyeTrackHead;
                g_pBattleSummonOdinCameraOther = (BattleFxCameraOrbitState *)&g_BattleSummonOdinFocusTrackHead;
            } else {
                g_pBattleSummonOdinCameraTrack = (BattleFxCameraOrbitState *)&g_BattleSummonOdinFocusTrackHead;
                g_pBattleSummonOdinCameraOther = (BattleFxCameraOrbitState *)&g_BattleSummonOdinEyeTrackHead;
            }
            g_pBattleSummonOdinCameraTrack->mode = opcode & ~0xC0;
            switch (g_pBattleSummonOdinCameraTrack->mode) {
            case SUMMON_CAMERA_WAIT:
                g_pBattleSummonOdinCameraTrack->stepCount = BattleFx_OdinGungnirReadCameraScriptOperand(&state->scriptCursor);
                break;
            case SUMMON_CAMERA_SET_POSITION:
                g_pBattleSummonOdinCameraTrack->posX = *(short *)state->scriptCursor;
                state->scriptCursor += 2;
                g_pBattleSummonOdinCameraTrack->posY = *(short *)state->scriptCursor;
                state->scriptCursor += 2;
                g_pBattleSummonOdinCameraTrack->posZ = *(short *)state->scriptCursor;
                state->scriptCursor += 2;
                break;
            case SUMMON_CAMERA_MOVE_LINEAR:
                g_pBattleSummonOdinCameraTrack->stepCount = BattleFx_OdinGungnirReadCameraScriptOperand(&state->scriptCursor);
                g_pBattleSummonOdinCameraTrack->stepX = (*(short *)state->scriptCursor - g_pBattleSummonOdinCameraTrack->posX) / g_pBattleSummonOdinCameraTrack->stepCount;
                state->scriptCursor += 2;
                g_pBattleSummonOdinCameraTrack->stepY = (*(short *)state->scriptCursor - g_pBattleSummonOdinCameraTrack->posY) / g_pBattleSummonOdinCameraTrack->stepCount;
                state->scriptCursor += 2;
                g_pBattleSummonOdinCameraTrack->stepZ = (*(short *)state->scriptCursor - g_pBattleSummonOdinCameraTrack->posZ) / g_pBattleSummonOdinCameraTrack->stepCount;
                state->scriptCursor += 2;
                break;
            case SUMMON_CAMERA_MOVE_ORBIT:
                scratchVec->vx = g_pBattleSummonOdinCameraOther->posX - g_pBattleSummonOdinCameraTrack->posX;
                scratchVec->vy = g_pBattleSummonOdinCameraOther->posY - g_pBattleSummonOdinCameraTrack->posY;
                scratchVec->vz = g_pBattleSummonOdinCameraOther->posZ - g_pBattleSummonOdinCameraTrack->posZ;
                g_pBattleSummonOdinCameraTrack->progress = SqrtToInt(scratchVec->vx * scratchVec->vx + scratchVec->vy * scratchVec->vy + scratchVec->vz * scratchVec->vz);
                g_pBattleSummonOdinCameraTrack->delta = g_pBattleSummonOdinCameraTrack->pos;
                g_pBattleSummonOdinCameraTrack->stepCount = BattleFx_OdinGungnirReadCameraScriptOperand(&state->scriptCursor);
                scratchVec->vx = *(short *)state->scriptCursor;
                state->scriptCursor += 2;
                scratchVec->vy = *(short *)state->scriptCursor;
                state->scriptCursor += 2;
                scratchVec->vz = *(short *)state->scriptCursor;
                state->scriptCursor += 2;
                g_pBattleSummonOdinCameraTrack->stepX = (scratchVec->vx - g_pBattleSummonOdinCameraTrack->posX) / g_pBattleSummonOdinCameraTrack->stepCount;
                g_pBattleSummonOdinCameraTrack->stepY = (scratchVec->vy - g_pBattleSummonOdinCameraTrack->posY) / g_pBattleSummonOdinCameraTrack->stepCount;
                g_pBattleSummonOdinCameraTrack->stepZ = (scratchVec->vz - g_pBattleSummonOdinCameraTrack->posZ) / g_pBattleSummonOdinCameraTrack->stepCount;
                switch (g_pBattleSummonOdinCameraOther->mode) {
                case SUMMON_CAMERA_MOVE_LINEAR:
                    offsetPtr->vx = g_pBattleSummonOdinCameraOther->posX + g_pBattleSummonOdinCameraOther->stepX * g_pBattleSummonOdinCameraOther->stepCount;
                    offsetPtr->vy = g_pBattleSummonOdinCameraOther->posY + g_pBattleSummonOdinCameraOther->stepY * g_pBattleSummonOdinCameraOther->stepCount;
                    offsetPtr->vz = g_pBattleSummonOdinCameraOther->posZ + g_pBattleSummonOdinCameraOther->stepZ * g_pBattleSummonOdinCameraOther->stepCount;
                    break;
                default:
                    offsetPtr->vx = g_pBattleSummonOdinCameraOther->posX;
                    offsetPtr->vy = g_pBattleSummonOdinCameraOther->posY;
                    offsetPtr->vz = g_pBattleSummonOdinCameraOther->posZ;
                }
                scratchVec->vx -= offsetPtr->vx;
                scratchVec->vy -= offsetPtr->vy;
                scratchVec->vz -= offsetPtr->vz;
                g_pBattleSummonOdinCameraTrack->stepSize = (SqrtToInt(scratchVec->vx * scratchVec->vx + scratchVec->vy * scratchVec->vy + scratchVec->vz * scratchVec->vz) - g_pBattleSummonOdinCameraTrack->progress) / g_pBattleSummonOdinCameraTrack->stepCount;
                break;
            case SUMMON_CAMERA_MOVE_ACCEL:
                g_pBattleSummonOdinCameraTrack->stepCount = BattleFx_OdinGungnirReadCameraScriptOperand(&state->scriptCursor);
                scratchVec->vx = *(short *)state->scriptCursor - g_pBattleSummonOdinCameraTrack->posX;
                state->scriptCursor += 2;
                scratchVec->vy = *(short *)state->scriptCursor - g_pBattleSummonOdinCameraTrack->posY;
                state->scriptCursor += 2;
                scratchVec->vz = *(short *)state->scriptCursor - g_pBattleSummonOdinCameraTrack->posZ;
                state->scriptCursor += 2;
                g_pBattleSummonOdinCameraTrack->deltaX = (scratchVec->vx - g_pBattleSummonOdinCameraTrack->stepX * g_pBattleSummonOdinCameraTrack->stepCount << 1) / (g_pBattleSummonOdinCameraTrack->stepCount * g_pBattleSummonOdinCameraTrack->stepCount);
                g_pBattleSummonOdinCameraTrack->deltaY = (scratchVec->vy - g_pBattleSummonOdinCameraTrack->stepY * g_pBattleSummonOdinCameraTrack->stepCount << 1) / (g_pBattleSummonOdinCameraTrack->stepCount * g_pBattleSummonOdinCameraTrack->stepCount);
                g_pBattleSummonOdinCameraTrack->deltaZ = (scratchVec->vz - g_pBattleSummonOdinCameraTrack->stepZ * g_pBattleSummonOdinCameraTrack->stepCount << 1) / (g_pBattleSummonOdinCameraTrack->stepCount * g_pBattleSummonOdinCameraTrack->stepCount);
                break;
            case SUMMON_CAMERA_MOVE_EASED:
                g_pBattleSummonOdinCameraTrack->stepCount = BattleFx_OdinGungnirReadCameraScriptOperand(&state->scriptCursor);
                g_pBattleSummonOdinCameraTrack[1].mode = *(short *)state->scriptCursor;
                state->scriptCursor += 2;
                g_pBattleSummonOdinCameraTrack->progress = 0;
                g_pBattleSummonOdinCameraTrack->stepSize = 4096 / g_pBattleSummonOdinCameraTrack->stepCount;
                g_pBattleSummonOdinCameraTrack->deltaX = g_pBattleSummonOdinCameraTrack->posX;
                g_pBattleSummonOdinCameraTrack->deltaY = g_pBattleSummonOdinCameraTrack->posY;
                g_pBattleSummonOdinCameraTrack->deltaZ = g_pBattleSummonOdinCameraTrack->posZ;
                g_pBattleSummonOdinCameraTrack->stepX = *(short *)state->scriptCursor - g_pBattleSummonOdinCameraTrack->posX;
                state->scriptCursor += 2;
                g_pBattleSummonOdinCameraTrack->stepY = *(short *)state->scriptCursor - g_pBattleSummonOdinCameraTrack->posY;
                state->scriptCursor += 2;
                g_pBattleSummonOdinCameraTrack->stepZ = *(short *)state->scriptCursor - g_pBattleSummonOdinCameraTrack->posZ;
                state->scriptCursor += 2;
                break;
            case SUMMON_CAMERA_ATTACH_BONE:
                if ((g_pBattleSummonOdinCameraTrack->attachPoint = *(*(short **)&state->scriptCursor)++) == 0) {
                    g_pBattleSummonOdinCameraTrack->attachPoint = state->attachPoint;
                }
                g_pBattleSummonOdinCameraTrack->attachIndex = *(short *)state->scriptCursor;
                state->scriptCursor += 2;
                break;
            case SUMMON_CAMERA_DETACH:
                g_pBattleSummonOdinCameraTrack->attachPoint = 0xFFFF;
                break;
            case SUMMON_CAMERA_HOLD_OUTPUT:
                g_pBattleSummonOdinCameraTrack->stepCount = BattleFx_OdinGungnirReadCameraScriptOperand(&state->scriptCursor);
                break;
            default:
                state->ownerSlot = BATTLE_TASK_FREE;
                return;
            }
        }
        g_pBattleSummonOdinCameraTrack = (BattleFxCameraOrbitState *)&g_BattleSummonOdinEyeTrackHead;
        g_pBattleSummonOdinCameraOther = (BattleFxCameraOrbitState *)&g_BattleSummonOdinFocusTrackHead;
        for (track = 0; track < 2; track++) {
            switch (g_pBattleSummonOdinCameraTrack->mode) {
            case SUMMON_CAMERA_WAIT:
                break;
            case SUMMON_CAMERA_MOVE_ACCEL:
                g_pBattleSummonOdinCameraTrack->stepX += g_pBattleSummonOdinCameraTrack->deltaX;
                g_pBattleSummonOdinCameraTrack->stepY += g_pBattleSummonOdinCameraTrack->deltaY;
                g_pBattleSummonOdinCameraTrack->stepZ += g_pBattleSummonOdinCameraTrack->deltaZ;
            case SUMMON_CAMERA_MOVE_LINEAR:
                g_pBattleSummonOdinCameraTrack->posX += g_pBattleSummonOdinCameraTrack->stepX;
                g_pBattleSummonOdinCameraTrack->posY += g_pBattleSummonOdinCameraTrack->stepY;
                g_pBattleSummonOdinCameraTrack->posZ += g_pBattleSummonOdinCameraTrack->stepZ;
                break;
            case SUMMON_CAMERA_MOVE_ORBIT:
                g_pBattleSummonOdinCameraTrack->deltaX += g_pBattleSummonOdinCameraTrack->stepX;
                g_pBattleSummonOdinCameraTrack->deltaY += g_pBattleSummonOdinCameraTrack->stepY;
                g_pBattleSummonOdinCameraTrack->deltaZ += g_pBattleSummonOdinCameraTrack->stepZ;
                g_pBattleSummonOdinCameraTrack->progress += g_pBattleSummonOdinCameraTrack->stepSize;
                camVector->offsetX = g_pBattleSummonOdinCameraOther->posX - g_pBattleSummonOdinCameraTrack->deltaX;
                camVector->offsetY = g_pBattleSummonOdinCameraOther->posY - g_pBattleSummonOdinCameraTrack->deltaY;
                camVector->offsetZ = g_pBattleSummonOdinCameraOther->posZ - g_pBattleSummonOdinCameraTrack->deltaZ;
                VectorNormalToSVector((int *)camVector, (short *)scratchVec);
                g_pBattleSummonOdinCameraTrack->posX = g_pBattleSummonOdinCameraOther->posX - (scratchVec->vx * g_pBattleSummonOdinCameraTrack->progress >> 12);
                g_pBattleSummonOdinCameraTrack->posY = g_pBattleSummonOdinCameraOther->posY - (scratchVec->vy * g_pBattleSummonOdinCameraTrack->progress >> 12);
                g_pBattleSummonOdinCameraTrack->posZ = g_pBattleSummonOdinCameraOther->posZ - (scratchVec->vz * g_pBattleSummonOdinCameraTrack->progress >> 12);
                break;
            case SUMMON_CAMERA_MOVE_EASED:
                g_pBattleSummonOdinCameraTrack->progress += g_pBattleSummonOdinCameraTrack->stepSize;
                fraction = g_pBattleSummonOdinCameraTrack->progress;
                fraction = BattleFx_OdinGungnirApplyCameraEasing(fraction, g_pBattleSummonOdinCameraTrack[1].mode);
                g_pBattleSummonOdinCameraTrack->posX = g_pBattleSummonOdinCameraTrack->deltaX + (g_pBattleSummonOdinCameraTrack->stepX * fraction >> 12);
                g_pBattleSummonOdinCameraTrack->posY = g_pBattleSummonOdinCameraTrack->deltaY + (g_pBattleSummonOdinCameraTrack->stepY * fraction >> 12);
                g_pBattleSummonOdinCameraTrack->posZ = g_pBattleSummonOdinCameraTrack->deltaZ + (g_pBattleSummonOdinCameraTrack->stepZ * fraction >> 12);
            }
            (g_pBattleSummonOdinCameraTrack->stepCount)--;
            g_pBattleSummonOdinCameraTrack = (BattleFxCameraOrbitState *)&g_BattleSummonOdinFocusTrackHead;
            g_pBattleSummonOdinCameraOther = (BattleFxCameraOrbitState *)&g_BattleSummonOdinEyeTrackHead;
        }
    }
    if (g_BattleIsPaused == 0) {
        if (state->matrixPtr != 0) {
            if (g_BattleSummonOdinEyeTrackHead.mode != SUMMON_CAMERA_HOLD_OUTPUT) {
                SetRotMatrix((void *)state->matrixPtr);
                SetTransMatrix((void *)state->matrixPtr);
                if ((g_BattleSummonOdinEyeTrackAttach.actorIndex) == -1) {
                    RotTransPoint(&g_BattleSummonOdinEyeTrackPosXY, (int *)camVector, &rotRes);
                    g_BattleCameraPosition.cameraPosX = *(short *)&camVector->offsetX;
                    g_BattleCameraPosition.cameraPosY = *(short *)&camVector->offsetY;
                    g_BattleCameraPosZ = *(short *)&camVector->offsetZ;
                } else {
                    RotateSVectorByInstalledMatrix(&g_BattleSummonOdinEyeTrackPosXY, (void *)camVector);
                    if ((g_BattleSummonOdinEyeTrackAttach.boneIndex) != -1) {
                        Battle_GetBoneWorldPos((g_BattleSummonOdinEyeTrackAttach.actorIndex), (g_BattleSummonOdinEyeTrackAttach.boneIndex), (short *)scratchVec);
                    } else {
                        scratchVec->vx = g_BattleActorRecords[(g_BattleSummonOdinEyeTrackAttach.actorIndex)].posX;
                        scratchVec->vy = g_BattleActorRecords[(g_BattleSummonOdinEyeTrackAttach.actorIndex)].posY;
                        scratchVec->vz = g_BattleActorRecords[(g_BattleSummonOdinEyeTrackAttach.actorIndex)].posZ;
                    }
                    g_BattleCameraPosition.cameraPosX = camVector->offsetX + scratchVec->vx;
                    g_BattleCameraPosition.cameraPosY = camVector->offsetY + scratchVec->vy;
                    g_BattleCameraPosZ = camVector->offsetZ + scratchVec->vz;
                    SetRotMatrix((void *)state->matrixPtr);
                    SetTransMatrix((void *)state->matrixPtr);
                }
            }
            if (g_BattleSummonOdinFocusTrackHead.mode != SUMMON_CAMERA_HOLD_OUTPUT) {
                if ((g_BattleSummonOdinFocusTrackAttach.actorIndex) == -1) {
                    RotTransPoint(&g_BattleSummonOdinFocusTrackPosXY, (int *)camVector, &rotRes);
                    g_BattleCameraFocalPoint.focalPointX = *(short *)&camVector->offsetX;
                    g_BattleCameraFocalPoint.focalPointY = *(short *)&camVector->offsetY;
                    g_BattleCameraFocusZ = *(short *)&camVector->offsetZ;
                } else {
                    RotateSVectorByInstalledMatrix(&g_BattleSummonOdinFocusTrackPosXY, (void *)camVector);
                    if ((g_BattleSummonOdinFocusTrackAttach.boneIndex) != -1) {
                        Battle_GetBoneWorldPos((g_BattleSummonOdinFocusTrackAttach.actorIndex), (g_BattleSummonOdinFocusTrackAttach.boneIndex), (short *)scratchVec);
                    } else {
                        scratchVec->vx = g_BattleActorRecords[(g_BattleSummonOdinFocusTrackAttach.actorIndex)].posX;
                        scratchVec->vy = g_BattleActorRecords[(g_BattleSummonOdinFocusTrackAttach.actorIndex)].posY;
                        scratchVec->vz = g_BattleActorRecords[(g_BattleSummonOdinFocusTrackAttach.actorIndex)].posZ;
                    }
                    g_BattleCameraFocalPoint.focalPointX = camVector->offsetX + scratchVec->vx;
                    g_BattleCameraFocalPoint.focalPointY = camVector->offsetY + scratchVec->vy;
                    g_BattleCameraFocusZ = camVector->offsetZ + scratchVec->vz;
                }
            }
        } else {
            if (g_BattleSummonOdinEyeTrackHead.mode != SUMMON_CAMERA_HOLD_OUTPUT) {
                *(int *)&g_BattleCameraPosition = g_BattleSummonOdinEyeTrackPosXY;
                *(int *)&g_BattleCameraPosZ = g_BattleSummonOdinEyeTrackPosZ;
            }
            if (g_BattleSummonOdinFocusTrackHead.mode != SUMMON_CAMERA_HOLD_OUTPUT) {
                *(int *)&g_BattleCameraFocalPoint = g_BattleSummonOdinFocusTrackPosXY;
                *(int *)&g_BattleCameraFocusZ = g_BattleSummonOdinFocusTrackPosZ;
            }
        }
    }
}

// Same token reader as BattleFx_NeoBahamutReadCameraScriptOperand with the pool at g_BattleSummonOdinGTargetActorIdx + 6: reads a short from the cursor
// at cursor, advances it by 2, and resolves a negative token as
// `((short *)((char *)&g_BattleSummonOdinGTargetActorIdx + 6))[-token]`.
// FUNCTION: FF7 0x004a1e83
short __cdecl BattleFx_OdinGungnirReadCameraScriptOperand(int *cursor)
{
    int token;

    token = *(short *)*cursor;
    *cursor += 2;
    if (token < 0) {
        token = g_BattleSummonOdinGTargetActorIdx.operandPool[-token];
    }
    return (short)token;
}

// Fixed-point easing helper: phase is a 0..0x1000 phase, packed packs a signed repeat count in bits
// 8+ and a blend weight in the low byte. Applies SinFixed(phase / 4) count times (mirrored through
// 0x1000 - phase when the count is negative) and returns the result blended with the original phase
// by weight/256. Pure function; touches no globals.
// FUNCTION: FF7 0x004a1ebd
int __cdecl BattleFx_OdinGungnirApplyCameraEasing(int phase, int packed)
{
    int i;
    int iterCount;
    int orig;

    orig = phase;
    iterCount = packed >> 8;
    if (iterCount > 0) {
        for (i = 0; i < iterCount; i++) {
            phase = SinFixed(phase / 4);
        }
    } else {
        phase = 0x1000 - phase;
        for (i = 0; i < -iterCount; i++) {
            phase = SinFixed(phase / 4);
        }
        phase = 0x1000 - phase;
    }
    iterCount = packed & 0xFF;
    phase = (phase * iterCount + orig * (0x100 - iterCount)) >> 8;
    return phase;
}

// Composes g_BattleCameraTransform with the Odin matrix into g_BattleSummonOdinGMatrixB168
// before pause return. At count five schedules
// BattleFx_SummonOdinGungnirRampHoldScaleModelTask/004a27cc/004a4be6, clears last variant and
// dispatches sound stage zero. At twenty schedules
// BattleFx_SummonOdinGungnirSpawnPooledFadingSpritesTask, starts ramp 0xFF0 over 110 and sets RGB
// (16,16,0). At 99 schedules BattleFx_SummonOdinGungnirActorFadeMoveTask; at hundred schedules
// BattleFx_SummonOdinGungnirAttachedModelPairTrailTask/004a3362; at 130 schedules
// BattleFx_SummonOdinGungnirSpawnPooledDampedSpritesTask and dispatches opcode 0x21 stage one. At
// 190 dispatches stage two and releases buffers 0x253 through 0x255. At 261 starts alternate camera
// (128,128,18); at 279 sets g_BattleCameraScriptValue 0x200; at 280 schedules
// BattleFx_SummonOdinGungnirSpinningModelPairTask and clears g_BattleSummonOdinGStateA8.
// Counts 300 through 314 evaluate four nested quarter-scaled sines, update control scale and emit
// BattleFx_SummonOdinGungnirFadingGouraudQuadTask at (0,-22000,0), retained random angle, fixed Z
// angle 0x380/scale4096 and random rate hundred through 299; entry dispatches stage three/releases
// 0x256/257. Counts 315 through 339 emit BattleFx_SummonOdinGungnirFadingGouraudTriangleTask at
// (0,-9000,3400), retained random angle, random Z angle 0x280 through 0x2FF, scale 0x4000 and
// random rate; entry schedules BattleFx_SummonOdinGungnirScreenColorRampTask and last starts
// alternate camera (256,256,15). At 354 resets camera flag 0x200; at 355 emits four
// table-position/size BattleFx_SummonOdinGungnirGrowingModelTask with random Y angle. At 365
// schedules BattleFx_SummonOdinGungnirPulsingModelTask/004a4171, copies saved eight-byte position
// to latter and emits twenty radial BattleFx_SummonOdinGungnirAnimatedBillboardSpriteTask at
// (0,0,3400) with random angular offsets/speeds and scale 0x4000, calls
// BattleFx_SummonOdinGungnirSpawnShakeEnvelope(200,0,0,10), allocates selected actor typed record,
// dispatches stage four and releases 0x258 through 0x25A. At 395 and later clears flags,
// retires/releases 0x25B through 0x260; count still advances.
// FUNCTION: FF7 0x004a1f8a
void __cdecl BattleFx_SummonOdinGungnirTimelineTask(void)
{
    int stage;
    int angleOffset;
    BattleTaskSlot *taskPtr;
    int radialSpeed;
    BattleFxOdinGungnirRecord *pRecord;
    int spawnIdx;
    int stackWords; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */

    taskPtr = BATTLE_CURRENT_TASK_SLOT;
    MultiplyMatrix(g_BattleCameraTransform.matrix, &g_BattleSummonOdinGMatrixD530, &g_BattleSummonOdinGMatrixB168);
    if (g_BattleIsPaused != 0) {
        return;
    }
    stage = taskPtr->frameCounter;
    if (stage < 5) { /* empty first arm: lib/codegen.h */
    } else {
        stage -= 5;
        if (stage < 65) {
            if (stage == 0) {
                pRecord = (BattleFxOdinGungnirRecord *)BATTLE_NEW_TASK_SLOT(BattleFx_SummonOdinGungnirRampHoldScaleModelTask);
                pRecord = (BattleFxOdinGungnirRecord *)BATTLE_NEW_TASK_SLOT(BattleFx_SummonOdinGungnirPoolParticleEmitterTask);
                pRecord = (BattleFxOdinGungnirRecord *)BATTLE_NEW_TASK_SLOT(BattleFx_SummonOdinGungnirFlashOverlayTask);
                pRecord->ownerSlot = 0;
            }
            if (stage == 15) {
                pRecord = (BattleFxOdinGungnirRecord *)BATTLE_NEW_TASK_SLOT(BattleFx_SummonOdinGungnirSpawnPooledFadingSpritesTask);
                Battle_StartFixedPointRamp(0xFF0, 110);
                g_BattleFxTimelineState.red = 0x10;
                g_BattleFxTimelineState.channel1 = 0x10;
                g_BattleFxTimelineState.channel2 = 0;
            }
            if (stage == 0) {
                Battle_DispatchSfxOpcodeDirect(SOUND_SFX_PLAY_3, 0x40, 0);
            }
        } else {
            stage -= 65;
            if (stage < 15) { /* empty first arm: lib/codegen.h */
            } else {
                stage -= 15;
                if (stage < 15) {
                    if (stage == 14) {
                        pRecord = (BattleFxOdinGungnirRecord *)BATTLE_NEW_TASK_SLOT(BattleFx_SummonOdinGungnirActorFadeMoveTask);
                    }
                } else {
                    stage -= 15;
                    if (stage < 15) {
                        if (stage == 0) {
                            Battle_AllocateResourceSlot(BattleFx_SummonOdinGungnirAttachedModelPairTrailTask);
                            Battle_AllocateResourceSlot(BattleFx_SummonOdinGungnirSpawnPooledFallingSpritesTask);
                        }
                    } else {
                        stage -= 15;
                        if (stage < 15) { /* empty first arm: lib/codegen.h */
                        } else {
                            stage -= 15;
                            if (stage < 60) {
                                if (stage == 0) {
                                    Battle_AllocateResourceSlot(BattleFx_SummonOdinGungnirSpawnPooledDampedSpritesTask);
                                }
                                if (stage == 0) {
                                    Battle_DispatchSfxOpcodeDirect(SOUND_SFX_PLAY_2, 0x40, 1);
                                }
                            } else {
                                stage -= 60;
                                if (stage < 15) {
                                    if (stage == 0) {
                                        Battle_DispatchSfxOpcodeDirect(SOUND_SFX_PLAY_3, 0x40, 2);
                                        Sfx_ReleaseCachedBuffer(0x253, 0);
                                        Sfx_ReleaseCachedBuffer(0x254, 0);
                                        Sfx_ReleaseCachedBuffer(0x255, 0);
                                    }
                                } else {
                                    stage -= 15;
                                    if (stage < 25) { /* empty first arm: lib/codegen.h */
                                    } else {
                                        stage -= 25;
                                        if (stage < 20) { /* empty first arm: lib/codegen.h */
                                        } else {
                                            stage -= 20;
                                            if (stage < 12) {
                                                if (stage == 11) {
                                                    BattleFx_Odin1AltSpawnCameraScript(0x80, 0x80, 0x12);
                                                }
                                            } else {
                                                stage -= 12;
                                                if (stage < 18) {
                                                    if (stage == 17) {
                                                        g_BattleCameraScriptValue = 0x200;
                                                    }
                                                } else {
                                                    stage -= 18;
                                                    if (stage < 20) {
                                                        if (stage == 0) {
                                                            pRecord = (BattleFxOdinGungnirRecord *)BATTLE_NEW_TASK_SLOT(BattleFx_SummonOdinGungnirSpinningModelPairTask);
                                                            g_BattleSummonOdinGStateA8 = 0;
                                                        }
                                                    } else {
                                                        stage -= 20;
                                                        if (stage < 15) {
                                                            g_BattleSummonOdinGStateA8 = (stage << 12) / 15;
                                                            g_BattleSummonOdinGStateA8 = SinFixed(SinFixed(SinFixed(SinFixed(g_BattleSummonOdinGStateA8 / 4) / 4) / 4) / 4);
                                                            *(int *)&g_BattleSummonOdinGTaskSlotAC = (g_BattleSummonOdinGStateA8 * -0x100 /* 0.0625 */ >> 12) + 0x400;
                                                            pRecord = (BattleFxOdinGungnirRecord *)BATTLE_NEW_TASK_SLOT(BattleFx_SummonOdinGungnirFadingGouraudQuadTask);
                                                            pRecord->ownerSlot = stage;
                                                            pRecord->posX = 0;
                                                            pRecord->posY = 0xAA10;
                                                            pRecord->posZ = 0;
                                                            pRecord->sinOffset = 0;
                                                            g_BattleSummonOdinGVarD590 = g_BattleSummonOdinGVarD590 + (rand() & 0x7FF) + 1024;
                                                            pRecord->phase = *(short *)&g_BattleSummonOdinGVarD590;
                                                            pRecord->rotZOrCosOffset = 0x380;
                                                            pRecord->scale = 0x1000 /* 1.0 */;
                                                            pRecord->duration = rand() % 200 + 100;
                                                            if (stage == 0) {
                                                                Battle_DispatchSfxOpcodeDirect(SOUND_SFX_PLAY_3, 0x40, 3);
                                                                Sfx_ReleaseCachedBuffer(0x256, 1);
                                                                Sfx_ReleaseCachedBuffer(0x257, 1);
                                                            }
                                                        } else {
                                                            stage -= 15;
                                                            if (stage < 25) {
                                                                if (stage == 0) {
                                                                    Battle_AllocateResourceSlot(BattleFx_SummonOdinGungnirScreenColorRampTask);
                                                                }
                                                                pRecord = (BattleFxOdinGungnirRecord *)BATTLE_NEW_TASK_SLOT(BattleFx_SummonOdinGungnirFadingGouraudTriangleTask);
                                                                pRecord->ownerSlot = stage;
                                                                pRecord->posX = 0;
                                                                pRecord->posY = 0xDCD8;
                                                                pRecord->posZ = 3400;
                                                                pRecord->sinOffset = 0;
                                                                g_BattleSummonOdinGVarD590 = g_BattleSummonOdinGVarD590 + (rand() & 0x7FF) + 1024;
                                                                pRecord->phase = *(short *)&g_BattleSummonOdinGVarD590;
                                                                pRecord->rotZOrCosOffset = (rand() & 0x7F) + 640;
                                                                pRecord->scale = 0x4000 /* 4.0 */;
                                                                pRecord->duration = rand() % 200 + 100;
                                                                if (stage == 24) {
                                                                    BattleFx_Odin1AltSpawnCameraScript(0x100, 0x100, 0xF);
                                                                }
                                                            } else {
                                                                stage -= 25;
                                                                if (stage < 15) {
                                                                    if (stage == 14) {
                                                                        g_BattleCameraScriptValue = 0x200;
                                                                    }
                                                                } else {
                                                                    stage -= 15;
                                                                    if (stage < 10) {
                                                                        if (stage == 0) {
                                                                            for (spawnIdx = 0; spawnIdx < 4; spawnIdx++) {
                                                                                pRecord = (BattleFxOdinGungnirRecord *)BATTLE_NEW_TASK_SLOT(BattleFx_SummonOdinGungnirGrowingModelTask);
                                                                                *(Int64Pair *)&pRecord->posX = *(Int64Pair *)((char *)&g_BattleSummonOdinGTimelinePairs + spawnIdx * 8);
                                                                                pRecord->sinOffset = 0;
                                                                                pRecord->phase = rand() & 0xFFF;
                                                                                pRecord->rotZOrCosOffset = 0;
                                                                                pRecord->scale = g_BattleSummonOdinGAnimDataD68[spawnIdx];
                                                                            }
                                                                        }
                                                                    } else {
                                                                        stage -= 10;
                                                                        if (stage < 30) {
                                                                            if (stage == 0) {
                                                                                pRecord = (BattleFxOdinGungnirRecord *)BATTLE_NEW_TASK_SLOT(BattleFx_SummonOdinGungnirPulsingModelTask);
                                                                                pRecord = (BattleFxOdinGungnirRecord *)BATTLE_NEW_TASK_SLOT(BattleFx_SummonOdinGungnirBillboardGrowingModelTask);
                                                                                *(Int64Pair *)&pRecord->posX = *(Int64Pair *)taskPtr->data;
                                                                                for (spawnIdx = 0; spawnIdx < 20; spawnIdx++) {
                                                                                    pRecord = (BattleFxOdinGungnirRecord *)BATTLE_NEW_TASK_SLOT(BattleFx_SummonOdinGungnirAnimatedBillboardSpriteTask);
                                                                                    pRecord->posX = 0;
                                                                                    pRecord->posY = 0;
                                                                                    pRecord->posZ = 3400;
                                                                                    angleOffset = (spawnIdx << 12) / 20 + rand() % 204;
                                                                                    radialSpeed = rand() % 200 + 200;
                                                                                    pRecord->sinOffset = SinFixed(angleOffset) * radialSpeed >> 12;
                                                                                    pRecord->phase = 0;
                                                                                    pRecord->rotZOrCosOffset = CosFixed(angleOffset) * radialSpeed >> 12;
                                                                                    pRecord->scale = 0x4000 /* 4.0 */;
                                                                                }
                                                                                BattleFx_SummonOdinGungnirSpawnShakeEnvelope(0xC8, 0, 0, 10);
                                                                                Battle_PostActorHitOrHurtMessage(g_BattleSummonOdinGTargetActorIdx.actorIdx);
                                                                            }
                                                                            if (stage == 0) {
                                                                                Battle_DispatchSfxOpcodeDirect(SOUND_SFX_PLAY_3, 0x40, 4);
                                                                                Sfx_ReleaseCachedBuffer(0x258, 2);
                                                                                Sfx_ReleaseCachedBuffer(0x259, 2);
                                                                                Sfx_ReleaseCachedBuffer(0x25A, 2);
                                                                            }
                                                                        } else {
                                                                            g_BattleStageHideFlags = 0;
                                                                            taskPtr->ownerSlot = BATTLE_TASK_FREE;
                                                                            Sfx_ReleaseCachedBuffer(0x25B, 3);
                                                                            Sfx_ReleaseCachedBuffer(0x25C, 3);
                                                                            Sfx_ReleaseCachedBuffer(0x25D, 3);
                                                                            Sfx_ReleaseCachedBuffer(0x25E, 4);
                                                                            Sfx_ReleaseCachedBuffer(0x25F, 4);
                                                                            Sfx_ReleaseCachedBuffer(0x260, 4);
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
                }
            }
        }
    }
    (taskPtr->frameCounter)++;
}

// Unpaused count zero marks the 360 pool particles of g_BattleSummonOdinGAnimTableB8C0
// inactive. Emission base is 128 for 110 counts, ramps toward 0xF00 over fifteen then
// holds 120; later retires/returns before visiting the pool. Local emission term adds low byte of
// base times count to base, consumes it in 256 steps and discards remainder. Each overwrites the
// next g_BattleSummonOdinGTaskSlotD570 circular slot, clears first/count shorts, sets random X
// -4500 through 4499, Y -5000 through -4501, Z zero through 4999 and fields 0xC zero,0xE 500,0x10
// -50, leaving other fields unchanged. Advances task count after emission. Then both paused and
// active calls BattleFx_SummonOdinGungnirUpdateDrawPoolParticle for each noninactive pool entry.
// Initialization leaves ring cursor retained.
// FUNCTION: FF7 0x004a27cc
void __cdecl BattleFx_SummonOdinGungnirPoolParticleEmitterTask(void)
{
    int padSlot[2]; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    int stage;
    int stackWords; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    BattleTaskSlot *task;
    int ratio;
    int poolIdx;
    int emission;
    int zRand;
    int xRand;
    BattleFxOdinGungnirPoolParticle *newParticle;

    task = BATTLE_CURRENT_TASK_SLOT;
    if (g_BattleIsPaused == 0) {
        if (task->frameCounter == 0) {
            for (poolIdx = 0; poolIdx < 360; poolIdx++) {
                g_BattleSummonOdinGAnimTableB8C0[poolIdx].state = 0xFFFF;
            }
        }
        stage = task->frameCounter;
        if (stage < 110) {
            emission = 0x80;
        } else {
            stage -= 110;
            if (stage < 15) {
                ratio = (stage << 12) / 15;
                emission = (ratio * 0xE80 >> 12) + 0x80;
            } else {
                stage -= 15;
                if (stage < 120) {
                    emission = 0xF00;
                } else {
                    task->ownerSlot = BATTLE_TASK_FREE;
                    return;
                }
            }
        }
        emission = (emission * task->frameCounter & 0xFF) + emission;
        while (emission >= 256) {
            newParticle = &g_BattleSummonOdinGAnimTableB8C0[g_BattleSummonOdinGTaskSlotD570];
            g_BattleSummonOdinGTaskSlotD570 = (g_BattleSummonOdinGTaskSlotD570 + 1) % 360;
            newParticle->state = 0;
            newParticle->clearedWord = 0;
            if (DEAD_IN_RETAIL != 0) {
                xRand = 4500;
            } else {
                xRand = rand() % 9000 - 4500;
            }
            newParticle->posX = xRand;
            newParticle->posY = rand() % 500 - 5000;
            if (DEAD_IN_RETAIL != 0) {
                zRand = 5000;
            } else {
                zRand = rand() % 5000;
            }
            newParticle->posZ = zRand;
            newParticle->velocityX = 0;
            newParticle->velocityY = 500;
            newParticle->velocityZ = 0xFFCE;
            emission -= 0x100;
        }
        (task->frameCounter)++;
    }
    for (poolIdx = 0; poolIdx < 360; poolIdx++) {
        if (g_BattleSummonOdinGAnimTableB8C0[poolIdx].state != -1) {
            BattleFx_SummonOdinGungnirUpdateDrawPoolParticle((BattleFxOdinGungnirParticle *)&g_BattleSummonOdinGAnimTableB8C0[poolIdx]);
        }
    }
}

// Lazily acquires data block zero and selects sprite field ten, computes a trial position as
// record position plus velocity and retires immediately when trial Y is positive even while
// paused. Otherwise installs the shared transform, requests projected coordinates and draws a grey
// primitive when flag mask 0x60000 is clear; writes the trial position back only when unpaused.
// FUNCTION: FF7 0x004a29f9
void __cdecl BattleFx_SummonOdinGungnirUpdateDrawPoolParticle(BattleFxOdinGungnirParticle *particle)
{
    BattleFxOdinGungnirRenderStatePacket *packet;

    if ((g_BattleSummonOdinPoolScratchReady & 1) == 0) {
        g_BattleSummonOdinPoolScratchReady |= 1;
        g_BattleSummonOdinGVarB89C = (struct BattleFxBladeBeamTrailPoint *)(Gfx_GetPsxScratchpadPtr(0));
    }
    (g_BattleSummonOdinGParticleSprite.spriteResource) = Gfx_ModelTableGetLoadedRecord(10, g_BattleSummonOdinGLoadedResTable);
    g_BattleSummonOdinGParticleSprite.drawObject = Gfx_ModelTableGetSpriteObject(10, g_BattleSummonOdinGLoadedResTable);
    g_BattleSummonOdinGVarB89C->posX = particle->posX + particle->velocityX;
    g_BattleSummonOdinGVarB89C->posY = particle->posY + particle->velocityY;
    g_BattleSummonOdinGVarB89C->posZ = particle->posZ + particle->velocityZ;
    if (g_BattleSummonOdinGVarB89C->posY > 0) {
        particle->state = 0xFFFF;
    } else {
        SetRotMatrix(&(g_BattleSummonOdinGMatrixB168.matrix));
        SetTransMatrix(&(g_BattleSummonOdinGMatrixB168.matrix));
        RefreshGlobalTransformState();
        packet = (BattleFxOdinGungnirRenderStatePacket *)Gfx_GetPsxPacketScratchPtr();
        g_BattleSummonOdinGVarB89C->depth = Gfx_TransformTriangleReturnDepthAlt((char *)particle + 4, (SVECTOR *)g_BattleSummonOdinGVarB89C, (SVECTOR *)g_BattleSummonOdinGVarB89C, (void *)(((int)g_BattleSummonOdinGVarB89C) + 0x2C), (void *)(((int)g_BattleSummonOdinGVarB89C) + 0x30));
        if ((g_BattleSummonOdinGVarB89C->flags & 0x60000) == 0) {
            packet->tag = 0x4000000;
            packet->polyCommand = 0x52000000;
            packet->colorWord = 0x808080;
            Gfx_DrawPsxPrimitive(packet);
        }
        if (g_BattleIsPaused == 0) {
            particle->posY = g_BattleSummonOdinGVarB89C->posY;
            particle->posX = g_BattleSummonOdinGVarB89C->posX;
            particle->posZ = g_BattleSummonOdinGVarB89C->posZ;
        }
    }
}

// Allocates a task slot for BattleFx_SummonOdinGungnirShakeEnvelopeTask and stores its four
// arguments in it as words.
// FUNCTION: FF7 0x004a2b96
void __cdecl BattleFx_SummonOdinGungnirSpawnShakeEnvelope(int amplitude, int decay, int frequency, int duration)
{
    BattleFxOdinGungnirShakeEnvelope *record;

    record = (BattleFxOdinGungnirShakeEnvelope *)BATTLE_NEW_TASK_SLOT(BattleFx_SummonOdinGungnirShakeEnvelopeTask);
    record->amplitude = amplitude;
    record->decay = decay;
    record->frequency = frequency;
    record->duration = duration;
}

// Returns while paused. Uses signed task amplitude and three saved durations to ramp amplitude up
// with a 4096 fraction, hold it, then ramp down. Writes positive value to
// g_BattleCameraTransform.posZ on odd count and negative value on even count, then advances count.
// When all three phases are exhausted retires, clears g_BattleCameraTransform.posZ and returns
// without advancing.
// FUNCTION: FF7 0x004a2be5
void __cdecl BattleFx_SummonOdinGungnirShakeEnvelopeTask(void)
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
                g_BattleCameraTransform.posZ = 0;
                return;
            }
        }
    }
    g_BattleCameraTransform.posZ = (local.p->frameCount & 1) ? local.value : -local.value;
    (local.p->frameCount)++;
}

// Acquires retained scratch before pause return. Count zero clears fifteen indexed countdown
// shorts, calls BattleFx_SummonOdinGungnirClearPooledSpriteCallbacks and allocates BattleFx_SummonOdinGungnirPooledSpriteDispatchTask. Below eighty chooses one five-entry group
// by count modulo three; each acquires BattleFx_SummonOdinGungnirPooledFadingSpriteTask record through BattleFx_SummonOdinGungnirClaimPooledSpriteRecord, saves parent
// count and random position X -100 through 99, Y -2100 through -1901, Z -3100 through -2901.
// Indexed WORD postfix decrement preserves the original pre-update comparison: only old countdown
// zero refreshes retained random angle accumulator, middle angle 0x400, angle 0x180 through 0x1FF,
// magnitude hundred through 149 and countdown three/four. Builds indexed rotation and transforms
// local Y magnitude to record velocity, then increments retained first angle 0x100. At eighty or
// later retires but still increments count.
// FUNCTION: FF7 0x004a2d0e
void __cdecl BattleFx_SummonOdinGungnirSpawnPooledFadingSpritesTask(void)
{
    int stage;
    BattleFxPooledSpriteSpawner *taskPtr;
    BattleFxOdinGungnirPooledSprite *sprite;
    int unused; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    int entryIdx;
    int tiltAngle;
    int groupFirst;
    int magnitude;
    int countdown;

    taskPtr = (BattleFxPooledSpriteSpawner *)BATTLE_CURRENT_TASK_SLOT;
    if ((g_BattleSummonOdinFadeScratchReady & 1) == 0) {
        g_BattleSummonOdinFadeScratchReady |= 1;
        g_BattleSummonOdinGVarB1B0 = (struct BattleFxOdinGungnirFadeState *)(Gfx_GetPsxScratchpadPtr(0));
    }
    if (g_BattleIsPaused != 0) {
        return;
    }
    if (taskPtr->cycleIndex == 0) {
        for (entryIdx = 0; entryIdx < 15; entryIdx++) {
            g_BattleSummonOdinGMatrixBuffer7CB0[entryIdx].timer = 0;
        }
        BattleFx_SummonOdinGungnirClearPooledSpriteCallbacks();
        Battle_AllocateResourceSlot(BattleFx_SummonOdinGungnirPooledSpriteDispatchTask);
    }
    stage = taskPtr->cycleIndex;
    if (stage < 80) {
        groupFirst = taskPtr->cycleIndex % 3 * 5;
        for (entryIdx = groupFirst; entryIdx < groupFirst + 5; entryIdx++) {
            sprite = (BattleFxOdinGungnirPooledSprite *)(BattleFx_SummonOdinGungnirClaimPooledSpriteRecord((int)BattleFx_SummonOdinGungnirPooledFadingSpriteTask));
            sprite->cycleIndex = taskPtr->cycleIndex;
            sprite->posX = rand() % 200 - 100;
            sprite->posY = rand() % 200 - 2100;
            sprite->posZ = rand() % 200 - 3100;
            if ((g_BattleSummonOdinGMatrixBuffer7CB0[entryIdx].timer)-- == 0) {
                g_BattleSummonOdinGVarB1BC = g_BattleSummonOdinGVarB1BC + (rand() & 0x7FF) + 1024;
                g_BattleSummonOdinGMatrixBuffer7CB0[entryIdx].phase = *(short *)&g_BattleSummonOdinGVarB1BC;
                g_BattleSummonOdinGMatrixBuffer7CB0[entryIdx].rotationY = 0x400 /* 90 deg */;
                if (DEAD_IN_RETAIL != 0) {
                    tiltAngle = 0x200 /* 45 deg */;
                } else {
                    tiltAngle = rand() % 0x80 + 0x180;
                }
                g_BattleSummonOdinGMatrixBuffer7CB0[entryIdx].rotationZ = tiltAngle;
                if (DEAD_IN_RETAIL != 0) {
                    magnitude = 0x96;
                } else {
                    magnitude = rand() % 50 + 100;
                }
                g_BattleSummonOdinGMatrixBuffer7CB0[entryIdx].fadeLevel = magnitude;
                if (DEAD_IN_RETAIL != 0) {
                    countdown = 5;
                } else {
                    countdown = rand() % 2 + 3;
                }
                g_BattleSummonOdinGMatrixBuffer7CB0[entryIdx].timer = countdown;
            }
            RotMatrix((SVECTOR *)&g_BattleSummonOdinGMatrixBuffer7CB0[entryIdx], &g_BattleSummonOdinGVarB1B0->matrix);
            g_BattleSummonOdinGVarB1B0->vectorX = 0;
            g_BattleSummonOdinGVarB1B0->fadeLevel = g_BattleSummonOdinGMatrixBuffer7CB0[entryIdx].fadeLevel;
            g_BattleSummonOdinGVarB1B0->vectorZ = 0;
            TransformVectorToInt16(&g_BattleSummonOdinGVarB1B0->matrix, (void *)g_BattleSummonOdinGVarB1B0, (char *)sprite + 0xC);
            g_BattleSummonOdinGMatrixBuffer7CB0[entryIdx].phase += 0x100;
        }
    } else {
        taskPtr->ownerSlot = BATTLE_TASK_FREE;
    }
    (taskPtr->cycleIndex)++;
}

// Zeroes 0x1F4 (500) ints starting at g_BattleSummonOdinGParticleBuffer. Mechanical; nothing else is touched.
// FUNCTION: FF7 0x004a301e
void __cdecl BattleFx_SummonOdinGungnirClearPooledSpriteCallbacks(void)
{
    int i;

    for (i = 0; i < 500; i++) {
        g_BattleSummonOdinGParticleBuffer[i] = 0;
    }
}

// Claims the first zero g_BattleSummonOdinGParticleBuffer entry among 500 by storing owner, clears the first two words
// of its g_BattleSummonOdinParticleRecordPool record at stride 0x14, and returns that address; returns zero when full.
// FUNCTION: FF7 0x004a3051
int __cdecl BattleFx_SummonOdinGungnirClaimPooledSpriteRecord(int owner)
{
    int i;

    for (i = 0; i < 500; i++) {
        if (g_BattleSummonOdinGParticleBuffer[i] == 0) {
            g_BattleSummonOdinGParticleBuffer[i] = (void(__cdecl *)(int))owner;
            g_BattleSummonOdinParticleRecordPool[i].state = 0;
            g_BattleSummonOdinParticleRecordPool[i].aux = 0;
            return (int)&g_BattleSummonOdinParticleRecordPool[i];
        }
    }
    return 0;
}

// Scans five hundred callbacks, invokes each nonnull callback on its stride-twenty record through
// g_BattleSummonOdinParticleRecordPool, clears the callback when the record first short becomes -1 and counts surviving
// entries. Retires the owning slot when none survive and g_BattleSecondaryTaskActiveCount is one or less; no pause
// guard appears.
// FUNCTION: FF7 0x004a30c6
void __cdecl BattleFx_SummonOdinGungnirPooledSpriteDispatchTask(void)
{
    struct {
        int i;
        BattleTaskSlot *slot;
        int active;
    } frame; /* Stack frame layout: see FRAME UNION in lib/codegen.h. */

    frame.slot = BATTLE_CURRENT_TASK_SLOT;
    frame.active = 0;
    for (frame.i = 0; frame.i < 500; frame.i++) {
        if (g_BattleSummonOdinGParticleBuffer[frame.i] != 0) {
            g_BattleSummonOdinGParticleBuffer[frame.i]((int)&g_BattleSummonOdinParticleRecordPool[frame.i]);
            if (g_BattleSummonOdinParticleRecordPool[frame.i].state == -1) {
                g_BattleSummonOdinGParticleBuffer[frame.i] = 0;
            } else {
                frame.active++;
            }
        }
    }
    if (frame.active == 0 && g_BattleSecondaryTaskActiveCount <= 1) {
        frame.slot->ownerSlot = -1;
    }
}

// Refreshes Odin Gungnir sprite resource field six, transforms task XYZ through matrix
// g_BattleSummonOdinGMatrixB168 into retained billboard translation without testing
// flags, then installs g_BattleSummonOdinGBillboardMatrix. Sum of local count and saved parent
// count holds colour/command 0x2E202020 below eighty; later fades equal colour bytes from 32 over
// fifteen, leaving command byte retained. Submits at destination plus 0x70 with shift twelve,
// chaining g_BattleOverlayDrawListHead. Unpaused advances count and retires at local 45 or combined
// 95 before movement; otherwise advances XYZ by saved velocity, damps X/Y velocity by 0xFF0 and
// grows Z velocity by 0x1040 shifted twelve.
// FUNCTION: FF7 0x004a3177
void __cdecl BattleFx_SummonOdinGungnirPooledFadingSpriteTask(BattleFxOdinSpriteTask *task)
{
    int unused; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    int otz;
    int combined;
    int fade;

    (g_BattleSummonOdinGFadingSprite.spriteResource) = Gfx_ModelTableGetLoadedRecord(6, g_BattleSummonOdinGLoadedResTable);
    g_BattleSummonOdinGFadingSprite.drawObject = Gfx_ModelTableGetSpriteObject(6, g_BattleSummonOdinGLoadedResTable);
    SetRotMatrix(&(g_BattleSummonOdinGMatrixB168.matrix));
    SetTransMatrix(&(g_BattleSummonOdinGMatrixB168.matrix));
    RotTransPoint(&task->posX, g_BattleSummonOdinGBillboardMatrix.t, &otz);
    SetRotMatrix(&g_BattleSummonOdinGBillboardMatrix);
    SetTransMatrix(&g_BattleSummonOdinGBillboardMatrix);
    combined = task->frameCount + task->frameOffset;
    if (combined >= 80) {
        combined -= 0x50;
        fade = (combined << 12) / 15;
        g_BattleSummonOdinGFadingSprite.colorB = (fade * -0x20 >> 12) + 0x20;
        g_BattleSummonOdinGFadingSprite.colorG = g_BattleSummonOdinGFadingSprite.colorB;
        g_BattleSummonOdinGFadingSprite.colorR = g_BattleSummonOdinGFadingSprite.colorG;
    } else {
        g_BattleSummonOdinGFadingSprite.packedColor = 0x2E202020;
    }
    g_BattleOverlayDrawListHead = BattleFx_SubmitSpriteDraw(&g_BattleSummonOdinGFadingSprite, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleOverlayDrawListHead);
    if (g_BattleIsPaused == 0) {
        (task->frameCount)++;
        if (task->frameCount >= 45) {
            task->frameOffset = 0xFFFF;
        } else if (task->frameCount + task->frameOffset >= 0x5F) {
            task->frameOffset = 0xFFFF;
        } else {
            task->posX += task->velX;
            task->posY += task->velY;
            task->posZ += task->velZ;
            task->velX = task->velX * 0xFF0 >> 12;
            task->velY = task->velY * 0xFF0 >> 12;
            task->velZ = task->velZ * 0x1040 >> 12;
        }
    }
}

// Acquires retained scratch before pause return. Transposes matrix g_BattleSummonOdinGMatrixB168
// into scratch and installs it, then acquires three
// BattleFx_SummonOdinGungnirPooledFallingSpriteTask records through
// BattleFx_SummonOdinGungnirClaimPooledSpriteRecord. Each selects random actor-three attachment
// index modulo g_BattleActorRecords[3].boneCount when nonzero, otherwise zero, and calls
// Battle3d_GetActorAttachMatrix into its retained 0x34-byte matrix entry. Narrows attachment
// translation minus g_BattleSummonOdinGMatrixB168.matrixOriginX/17e/182 into scratch vector,
// rotates it through installed matrix state, then adds random offsets X -1200 through -801, Y -200
// through 199 and Z 300 through 699 into record XYZ. Advances count and retires at thirty.
// FUNCTION: FF7 0x004a3362
void __cdecl BattleFx_SummonOdinGungnirSpawnPooledFallingSpritesTask(void)
{
    int spriteIndex;
    BattleTaskSlot *taskPtr;
    BattleFxOdinGungnirPooledSprite *sprite;
    int attachIndex;

    taskPtr = BATTLE_CURRENT_TASK_SLOT;
    if ((g_BattleSummonOdinSpawnScratchReady & 1) == 0) {
        g_BattleSummonOdinSpawnScratchReady |= 1;
        g_BattleSummonOdinGVar7CAC = (struct BattleFxOdinSpawnOrigin *)(Gfx_GetPsxScratchpadPtr(0));
    }
    if (g_BattleIsPaused != 0) {
        return;
    }
    TransposeMatrix(&(g_BattleSummonOdinGMatrixB168.matrix), &g_BattleSummonOdinGVar7CAC->matrix);
    SetRotMatrix(&g_BattleSummonOdinGVar7CAC->matrix);
    SetTransMatrix(&g_BattleSummonOdinGVar7CAC->matrix);
    for (spriteIndex = 0; spriteIndex < 3; spriteIndex++) {
        sprite = (BattleFxOdinGungnirPooledSprite *)(BattleFx_SummonOdinGungnirClaimPooledSpriteRecord((int)BattleFx_SummonOdinGungnirPooledFallingSpriteTask));
        if (g_BattleActorRecords[3].boneCount != 0) {
            attachIndex = rand() % g_BattleActorRecords[3].boneCount;
        } else {
            attachIndex = 0;
        }
        Battle3d_GetActorAttachMatrix(3, attachIndex, (PsxMatrix *)(attachIndex * 0x34 + (int)g_BattleActorRecords[3].boneNodes));
        g_BattleSummonOdinGVar7CAC->actorDeltaX = ((PsxMatrix *)(g_BattleActorRecords[3].boneNodes + attachIndex * 0x34))->t[0] - g_BattleSummonOdinGMatrixB168.matrixOriginX;
        g_BattleSummonOdinGVar7CAC->actorDeltaY = ((PsxMatrix *)(g_BattleActorRecords[3].boneNodes + attachIndex * 0x34))->t[1] - g_BattleSummonOdinGMatrixB168.matrixOriginY;
        g_BattleSummonOdinGVar7CAC->actorDeltaZ = ((PsxMatrix *)(g_BattleActorRecords[3].boneNodes + attachIndex * 0x34))->t[2] - g_BattleSummonOdinGMatrixB168.matrixOriginZ;
        RotateSVectorByInstalledMatrix((void *)g_BattleSummonOdinGVar7CAC, &g_BattleSummonOdinGVar7CAC->centerX);
        sprite->posX = g_BattleSummonOdinGVar7CAC->centerX + rand() % 400 + -1200;
        sprite->posY = g_BattleSummonOdinGVar7CAC->centerY + rand() % 400 + -200;
        sprite->posZ = g_BattleSummonOdinGVar7CAC->centerZ + rand() % 400 + 300;
    }
    (taskPtr->frameCounter)++;
    if (taskPtr->frameCounter >= 30) {
        taskPtr->ownerSlot = BATTLE_TASK_FREE;
    }
}

// Selects sprite field six, transforms the record point through the shared matrix into request
// translation, installs the request matrix and draws using the counter. When unpaused with a
// nonnull sprite advances and retires exactly at its frame count before motion; otherwise leaves X
// unchanged, lowers Y by twenty and Z by forty.
// FUNCTION: FF7 0x004a355f
void __cdecl BattleFx_SummonOdinGungnirPooledFallingSpriteTask(BattleOdinFallingSprite *record)
{
    struct {
        int unused0;
        int flag;
        int unused1;
        int unused2;
    } local; /* Stack frame layout: see FRAME UNION in lib/codegen.h. */

    (g_BattleSummonOdinGAttachmentSprite.spriteResource) = Gfx_ModelTableGetLoadedRecord(6, g_BattleSummonOdinGLoadedResTable);
    g_BattleSummonOdinGAttachmentSprite.drawObj = Gfx_ModelTableGetSpriteObject(6, g_BattleSummonOdinGLoadedResTable);
    SetRotMatrix(&g_BattleSummonOdinGMatrixB168);
    SetTransMatrix(&g_BattleSummonOdinGMatrixB168);
    RotTransPoint(&record->posX, g_BattleSummonOdinGParticleMatrix.t, &local.flag);
    SetRotMatrix(&g_BattleSummonOdinGParticleMatrix);
    SetTransMatrix(&g_BattleSummonOdinGParticleMatrix);
    g_BattleSummonOdinGAttachmentSprite.frame = record->frame;
    g_BattleOverlayDrawListHead = BattleFx_SubmitSpriteDraw((int *)&g_BattleSummonOdinGAttachmentSprite, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleOverlayDrawListHead);
    if (g_BattleIsPaused == 0) {
        if ((g_BattleSummonOdinGAttachmentSprite.spriteResource) != 0) {
            (record->frame)++;
            if (record->frame == *(int *)((char *)*(int *)(g_BattleSummonOdinGAttachmentSprite.spriteResource) + 4)) {
                record->ownerSlot = BATTLE_TASK_FREE;
                return;
            }
        }
        record->posX = record->posX;
        record->fallSpeed += -20;
        record->posY += -40;
    }
}

// Acquires retained scratch before pause return. Emits five
// BattleFx_SummonOdinGungnirPooledDampedSpriteTask records through
// BattleFx_SummonOdinGungnirClaimPooledSpriteRecord with random rotation X 256 through 511, Y -512
// through 511 and Z zero. Places record at ground X/Z from sine/cosine of that Y angle times random
// radius 300 through 499 shifted twelve. Builds the rotation, replaces scratch vector with
// (0,0,random 200 through 299) and transforms it to three record velocity shorts. Advances count
// and retires at five.
// FUNCTION: FF7 0x004a3689
void __cdecl BattleFx_SummonOdinGungnirSpawnPooledDampedSpritesTask(void)
{
    int spriteIndex;
    BattleTaskSlot *taskPtr;
    int distance;
    int unusedSpace; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    BattleFxOdinGungnirPooledSprite *sprite;
    int randRadius;
    int yawRoll;
    int randPitch;
    int randVel;

    taskPtr = BATTLE_CURRENT_TASK_SLOT;
    if ((g_BattleSummonOdinTimelineScratchReady & 1) == 0) {
        g_BattleSummonOdinTimelineScratchReady |= 1;
        g_BattleSummonOdinGVar7CA4 = (struct BattleFxTimelineState *)(Gfx_GetPsxScratchpadPtr(0));
    }
    if (g_BattleIsPaused != 0) {
        return;
    }
    for (spriteIndex = 0; spriteIndex < 5; spriteIndex++) {
        sprite = (BattleFxOdinGungnirPooledSprite *)(BattleFx_SummonOdinGungnirClaimPooledSpriteRecord((int)BattleFx_SummonOdinGungnirPooledDampedSpriteTask));
        if (DEAD_IN_RETAIL != 0) {
            randPitch = 0x200 /* 45 deg */;
        } else {
            randPitch = rand() % 0x100 + 0x100;
        }
        g_BattleSummonOdinGVar7CA4->vecX = randPitch;
        if (DEAD_IN_RETAIL != 0) {
            yawRoll = 0x200 /* 45 deg */;
        } else {
            yawRoll = rand() % 0x400 - 0x200;
        }
        g_BattleSummonOdinGVar7CA4->wheelAngle = yawRoll;
        g_BattleSummonOdinGVar7CA4->spinSpeed = 0;
        if (DEAD_IN_RETAIL != 0) {
            randRadius = 500;
        } else {
            randRadius = rand() % 200 + 300;
        }
        distance = randRadius;
        sprite->posX = distance * SinFixed(g_BattleSummonOdinGVar7CA4->wheelAngle) >> 12;
        sprite->posY = 0;
        sprite->posZ = distance * CosFixed(g_BattleSummonOdinGVar7CA4->wheelAngle) >> 12;
        RotMatrix((SVECTOR *)((int)g_BattleSummonOdinGVar7CA4), (void *)(((int)g_BattleSummonOdinGVar7CA4) + 0x18));
        g_BattleSummonOdinGVar7CA4->vecX = 0;
        g_BattleSummonOdinGVar7CA4->wheelAngle = 0;
        if (DEAD_IN_RETAIL != 0) {
            randVel = 300;
        } else {
            randVel = rand() % 100 + 200;
        }
        g_BattleSummonOdinGVar7CA4->spinSpeed = randVel;
        TransformVectorToInt16((void *)(((int)g_BattleSummonOdinGVar7CA4) + 0x18), (void *)((int)g_BattleSummonOdinGVar7CA4), (char *)sprite + 0xC);
    }
    (taskPtr->frameCounter)++;
    if (taskPtr->frameCounter >= 5) {
        taskPtr->ownerSlot = BATTLE_TASK_FREE;
    }
}

// Selects sprite field six, transforms the record point through the shared matrix into request
// translation, installs the request matrix and draws using the counter. When unpaused with a
// nonnull sprite advances and retires exactly at its frame count before motion; otherwise
// integrates position, damps X/Z velocity by 0xF00/0x1000 and grows Y velocity by 0x1080/0x1000.
// FUNCTION: FF7 0x004a38ab
void __cdecl BattleFx_SummonOdinGungnirPooledDampedSpriteTask(BattleFxOdinDebrisSprite *record)
{
    int depth[3];
    int unused; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */

    (g_BattleSummonOdinGDebrisSprite.spriteResource) = Gfx_ModelTableGetLoadedRecord(6, g_BattleSummonOdinGLoadedResTable);
    g_BattleSummonOdinGDebrisSprite.drawObj = Gfx_ModelTableGetSpriteObject(6, g_BattleSummonOdinGLoadedResTable);
    SetRotMatrix(&(g_BattleSummonOdinGMatrixB168.matrix));
    SetTransMatrix(&(g_BattleSummonOdinGMatrixB168.matrix));
    RotTransPoint(&record->posX, g_BattleSummonOdinGDebrisMatrix.t, depth);
    SetRotMatrix(&g_BattleSummonOdinGDebrisMatrix);
    SetTransMatrix(&g_BattleSummonOdinGDebrisMatrix);
    g_BattleSummonOdinGDebrisSprite.frame = record->frame;
    g_BattleOverlayDrawListHead = BattleFx_SubmitSpriteDraw(&g_BattleSummonOdinGDebrisSprite, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleOverlayDrawListHead);
    if (g_BattleIsPaused == 0) {
        if ((g_BattleSummonOdinGDebrisSprite.spriteResource) != 0) {
            (record->frame)++;
            if (record->frame == *(int *)((char *)*(int *)(g_BattleSummonOdinGDebrisSprite.spriteResource) + 4)) {
                record->spriteIndex = 0xFFFF;
                return;
            }
        }
        {
            record->posX += record->velocityX;
            record->posY += record->velocityY;
            record->posZ += record->velocityZ;
            record->velocityX = record->velocityX * 0xF00 /* 0.9375 */ >> 12;
            record->velocityY = record->velocityY * 0x1080 >> 12;
            record->velocityZ = record->velocityZ * 0xF00 /* 0.9375 */ >> 12;
        }
    }
}

// Once captures viewport shorts into g_BattleSummonOdinGPrimitiveRecords.left through bottom and clears
// sixteen trailing bytes; refreshes Odin resource fields zero/one and acquires scratch. Unpaused
// count zero resets retained Y translation to -100 and initializes four banks of sixteen gouraud
// quad records with orange alternating vertex colours/zero others. First twenty counts increment
// retained Y translation by five even while paused and set both descriptor terms 0xC00. Next
// fifteen fade those terms over five then clear them; only while unpaused rotates two retained
// matrices about Y by plus/minus eight, sets g_BattleSummonOdinGVarD574 0xFF8000 and visits nonnull
// model parts through separate callbacks. Later retires/returns before draw. Sets black colour,
// composes each retained matrix with g_BattleSummonOdinGMatrixB168, installs and draws
// both resources at destination plus 0x70 with shift twelve, chaining g_BattleOverlayDrawListHead.
// Sets blend pair (0x3F7FF972,0x3F800000) and draws indexed retained primitive at
// g_BattleSummonOdinGPrimitiveRecords plus g_BattleSummonOdinGVarD57C shifted four. Only count
// advancement is pause-gated.
// FUNCTION: FF7 0x004a3a2e
void __cdecl BattleFx_SummonOdinGungnirSpinningModelPairTask(void)
{
    int padSlot[2]; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    int stage;
    int fadeProgress;
    int vectorSlot;
    int bankIdx;
    int totalFraction;
    int mtx;
    int recIndex;
    PsxMatrix *scratchBlock;
    int blockA;
    int blockB;
    int unusedSpace; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    BattleTaskSlot *taskPtr;

    taskPtr = BATTLE_CURRENT_TASK_SLOT;
    if ((g_BattleSummonOdinSpinViewportReady & 1) == 0) {
        g_BattleSummonOdinSpinViewportReady |= 1;
        g_BattleSummonOdinGPrimitiveRecords.left = *(short *)&g_BattleViewportOriginX;
        g_BattleSummonOdinGPrimitiveRecords.top = *(short *)&g_BattleViewportOriginY;
        g_BattleSummonOdinGPrimitiveRecords.right = *(short *)&g_BattleViewportWidth;
        g_BattleSummonOdinGPrimitiveRecords.bottom = *(short *)&g_BattleSceneViewportHeight;
        memset(g_BattleSummonOdinGPrimitiveRecords.record, 0, 16);
    }
    (g_BattleSummonOdinGSpinningModelA.modelResource) = Gfx_ModelTableGetRenderObject(0, g_BattleSummonOdinGLoadedResTable);
    (g_BattleSummonOdinGSpinningModelB.modelResource) = Gfx_ModelTableGetRenderObject(1, g_BattleSummonOdinGLoadedResTable);
    scratchBlock = (PsxMatrix *)Gfx_GetPsxScratchpadPtr(0);
    mtx = (int)scratchBlock + 0x1E;
    vectorSlot = mtx + 8;
    blockA = vectorSlot + 8;
    blockB = blockA + 8;
    if (g_BattleIsPaused == 0 && taskPtr->frameCounter == 0) {
        g_BattleSummonOdinGRightMatrix.t[0] = 0xFFFFFF9C;
        for (bankIdx = 0; bankIdx < 4; bankIdx++) {
            for (recIndex = 0; recIndex < 16; recIndex++) {
                g_BattleSummonOdinGRecordBuffer1[bankIdx][recIndex].tag = 0x8000000;
                g_BattleSummonOdinGRecordBuffer1[bankIdx][recIndex].color0 = 0x3AFFC040;
                g_BattleSummonOdinGRecordBuffer1[bankIdx][recIndex].color1 = 0;
                g_BattleSummonOdinGRecordBuffer1[bankIdx][recIndex].color2 = 0x3AFFC040;
                g_BattleSummonOdinGRecordBuffer1[bankIdx][recIndex].color3 = 0;
            }
        }
    }
    stage = taskPtr->frameCounter;
    if (stage < 20) {
        g_BattleSummonOdinGRightMatrix.t[0] += 5;
        g_BattleSummonOdinGSpinningModelB.fadeLevel = 3072;
        g_BattleSummonOdinGSpinningModelA.fadeLevel = g_BattleSummonOdinGSpinningModelB.fadeLevel;
    } else {
        stage -= 20;
        if (stage < 15) {
            totalFraction = (stage << 12) / 15;
            if (stage < 5) {
                fadeProgress = (stage << 12) / 5;
                g_BattleSummonOdinGSpinningModelB.fadeLevel = (fadeProgress * -0xC00 /* 0.75 */ >> 12) + 3072;
                g_BattleSummonOdinGSpinningModelA.fadeLevel = g_BattleSummonOdinGSpinningModelB.fadeLevel;
            } else {
                g_BattleSummonOdinGSpinningModelA.fadeLevel = 0;
                g_BattleSummonOdinGSpinningModelB.fadeLevel = 0;
            }
            if (g_BattleIsPaused == 0) {
                RotateMatrixY(8, &g_BattleSummonOdinGLeftMatrix);
                RotateMatrixY(-8, &g_BattleSummonOdinGRightMatrix);
                g_BattleSummonOdinGVarD574 = 0xFF8000;
                if ((g_BattleSummonOdinGSpinningModelA.modelResource) != 0) {
                    Gfx_ForEachPolygonSetPart((DxGroupPartCallback)BattleFx_SummonOdinGungnirBlendPolygonSetVerticesResource0, *(int *)((char *)(g_BattleSummonOdinGSpinningModelA.modelResource) + 4));
                }
                if ((g_BattleSummonOdinGSpinningModelB.modelResource) != 0) {
                    Gfx_ForEachPolygonSetPart((DxGroupPartCallback)BattleFx_SummonOdinGungnirBlendPolygonSetVerticesResource1, *(int *)((char *)(g_BattleSummonOdinGSpinningModelB.modelResource) + 4));
                }
            }
        } else {
            taskPtr->ownerSlot = BATTLE_TASK_FREE;
            return;
        }
    }
    SetDrawColorRGB(0, 0, 0);
    MultiplyMatrix(&(g_BattleSummonOdinGMatrixB168.matrix), &g_BattleSummonOdinGLeftMatrix, scratchBlock);
    SetRotMatrix(scratchBlock);
    SetTransMatrix(scratchBlock);
    g_BattleOverlayDrawListHead = BattleFx_SubmitModelDraw((BattleFxModelDraw *)&g_BattleSummonOdinGSpinningModelA, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleOverlayDrawListHead);
    MultiplyMatrix(&(g_BattleSummonOdinGMatrixB168.matrix), &g_BattleSummonOdinGRightMatrix, scratchBlock);
    SetRotMatrix(scratchBlock);
    SetTransMatrix(scratchBlock);
    g_BattleOverlayDrawListHead = BattleFx_SubmitModelDraw((BattleFxModelDraw *)&g_BattleSummonOdinGSpinningModelB, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleOverlayDrawListHead);
    Gfx_SetBlendFactorPair(FLOAT_0_9999_BITS, FLOAT_ONE_BITS);
    Gfx_DrawPsxPrimitive((g_BattleSummonOdinGVarD57C << 4) + (char *)&g_BattleSummonOdinGPrimitiveRecords);
    if (g_BattleIsPaused == 0) {
        (taskPtr->frameCounter)++;
    }
}

// Refreshes Odin Gungnir resource field two and acquires scratch matrix/scale vector. Descriptor
// term falls from 4096 over five counts then rises over five, retaining a negative-only empty hold
// branch; later retires before drawing/pause. Uniform scale is saved size times (4096 plus count
// shifted eleven divided by ten) shifted twelve. Builds saved rotation and XYZ translation, scales,
// composes matrix g_BattleSummonOdinGMatrixB168 and installs. Sets black colour and
// submits at destination plus 0x70 with shift twelve, chaining g_BattleOverlayDrawListHead.
// Unpaused increments count, adds 0x80 to task Y angle and subtracts fifty from Y position.
// FUNCTION: FF7 0x004a3e2b
void __cdecl BattleFx_SummonOdinGungnirGrowingModelTask(void)
{
    int stage;
    BattleFxFixedScaleVec *pScaleVector;
    BattleFxOdinGungnirGrowingModel *taskSlot;
    int uniformScale;
    BattleFxOdinGungnirScratchBlock *matrix;

    taskSlot = (BattleFxOdinGungnirGrowingModel *)BATTLE_CURRENT_TASK_SLOT;
    (g_BattleSummonOdinGGrowingModel.modelResource) = Gfx_ModelTableGetRenderObject(2, g_BattleSummonOdinGLoadedResTable);
    matrix = (BattleFxOdinGungnirScratchBlock *)Gfx_GetPsxScratchpadPtr(0);
    pScaleVector = &matrix->scale;
    stage = taskSlot->frameIndex;
    if (stage < 5) {
        g_BattleSummonOdinGGrowingModel.fadeLevel = stage * -4096 / 5 + 4096;
    } else {
        stage -= 5;
        if (stage < 0) {
            g_BattleSummonOdinGGrowingModel.fadeLevel = 0;
        } else {
            stage = stage;
            if (stage < 5) {
                g_BattleSummonOdinGGrowingModel.fadeLevel = (stage << 12) / 5;
            } else {
                taskSlot->ownerSlot = BATTLE_TASK_FREE;
                return;
            }
        }
    }
    uniformScale = (taskSlot->frameIndex << 11) / 10 + 0x1000;
    uniformScale = taskSlot->scaleFactor * uniformScale >> 12;
    pScaleVector->scaleZ = uniformScale;
    pScaleVector->scaleY = uniformScale;
    pScaleVector->scaleX = uniformScale;
    RotMatrixXYZ((SVECTOR *)&taskSlot->rotationX, &matrix->matrix);
    matrix->matrix.t[0] = taskSlot->posX;
    matrix->matrix.t[1] = taskSlot->posY;
    matrix->matrix.t[2] = taskSlot->posZ;
    ScaleMatrix(&matrix->matrix, pScaleVector);
    MultiplyMatrix(&(g_BattleSummonOdinGMatrixB168.matrix), &matrix->matrix, &matrix->matrix);
    SetRotMatrix(&matrix->matrix);
    SetTransMatrix(&matrix->matrix);
    SetDrawColorRGB(0, 0, 0);
    g_BattleOverlayDrawListHead = BattleFx_SubmitModelDraw((BattleFxModelDraw *)&g_BattleSummonOdinGGrowingModel, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleOverlayDrawListHead);
    if (g_BattleIsPaused == 0) {
        (taskSlot->frameIndex)++;
        taskSlot->angle += 0x80;
        taskSlot->posY += -50;
    }
}

// Selects model field four and acquires data block zero; holds the request short zero below
// counter five, ramps it for the next ten, and retires at fifteen or above before drawing even
// while paused. Derives equal scales from sine of the counter ratio divided by four, composes with
// the shared matrix, draws and advances only when unpaused.
// FUNCTION: FF7 0x004a401b
void __cdecl BattleFx_SummonOdinGungnirPulsingModelTask(void)
{
    int scale;
    int stage;
    BattleTaskSlot *task;
    PsxMatrix *matrixBlock;

    task = BATTLE_CURRENT_TASK_SLOT;
    (g_BattleSummonOdinGPulsingModel.modelResource) = Gfx_ModelTableGetRenderObject(4, g_BattleSummonOdinGLoadedResTable);
    matrixBlock = (PsxMatrix *)Gfx_GetPsxScratchpadPtr(0);
    stage = task->frameCounter;
    if (stage < 5) {
        g_BattleSummonOdinGPulsingModel.fadeLevel = 0;
    } else {
        stage -= 5;
        if (stage < 10) {
            g_BattleSummonOdinGPulsingModel.fadeLevel = (stage << 12) / 10;
        } else {
            task->ownerSlot = BATTLE_TASK_FREE;
            return;
        }
    }
    scale = (task->frameCounter << 12) / 15;
    scale = SinFixed(scale / 4);
    g_BattleSummonOdinGSpriteDrawRequest.pulseScale[2][2] = scale * 0x3000 /* 3.0 */ >> 12;
    g_BattleSummonOdinGSpriteDrawRequest.pulseScale[1][1] = g_BattleSummonOdinGSpriteDrawRequest.pulseScale[2][2];
    g_BattleSummonOdinGSpriteDrawRequest.pulseScale[0][0] = g_BattleSummonOdinGSpriteDrawRequest.pulseScale[1][1];
    MultiplyMatrix(&(g_BattleSummonOdinGMatrixB168.matrix), g_BattleSummonOdinGSpriteDrawRequest.pulseScale, matrixBlock);
    SetRotMatrix(matrixBlock);
    SetTransMatrix(matrixBlock);
    g_BattleOverlayDrawListHead = BattleFx_SubmitModelDraw((BattleFxModelDraw *)&g_BattleSummonOdinGPulsingModel, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleOverlayDrawListHead);
    if (g_BattleIsPaused == 0) {
        (task->frameCounter)++;
    }
}

// Per-frame handler for the current task slot. Loads the growing model's resource
// (g_BattleSummonOdinGSpriteDrawRequest.growingModelResource) from Gfx_ModelTableGetRenderObject(3,
// g_BattleSummonOdinGLoadedResTable); for frames 0-4 zeroes its fade and scales up by frame<<14/5,
// for frames 5-9 sets the fade to (frame-5)<<12/5 with scale 0x4000, and otherwise frees the slot.
// Installs the billboard matrix at the slot's position with that scale, submits the model draw
// after the sorted ordering table (chain g_BattleOverlayDrawListHead), and advances the frame
// counter unless g_BattleIsPaused is set.
// FUNCTION: FF7 0x004a4171
void __cdecl BattleFx_SummonOdinGungnirBillboardGrowingModelTask(void)
{
    int stage;
    int scale;
    BattleFxExpandingSpriteTask *task;

    task = (BattleFxExpandingSpriteTask *)BATTLE_CURRENT_TASK_SLOT;
    g_BattleSummonOdinGSpriteDrawRequest.growingModelResource = Gfx_ModelTableGetRenderObject(3, g_BattleSummonOdinGLoadedResTable);
    stage = task->frameCount;
    if (stage < 5) {
        g_BattleSummonOdinGSpriteDrawRequest.scale = 0;
        scale = (stage << 14) / 5;
    } else {
        stage -= 5;
        if (stage < 5) {
            g_BattleSummonOdinGSpriteDrawRequest.scale = (stage << 12) / 5;
            scale = 0x4000 /* 4.0 */;
        } else {
            task->ownerSlot = -1;
            return;
        }
    }
    BattleFx_InstallBillboardMatrix(&task->billboardMatrix, (short)scale, 0);
    g_BattleOverlayDrawListHead = BattleFx_SubmitModelDraw((BattleFxModelDraw *)&g_BattleSummonOdinGSpriteDrawRequest.growingModelResource, g_BattleCurrentOrderingTable + BATTLE_OT_AFTER_SORTED_5, 0,
                                                     g_BattleOverlayDrawListHead);
    if (g_BattleIsPaused == 0) {
        task->frameCount += 1;
    }
}

// Acquires retained scratch once and refreshes Odin Gungnir resource field eight. Ramps value from
// zero toward 0xC00 over fifteen counts, holds 110 and fades over sixty; later retires before
// drawing/pause. Writes that value to three diagonal shorts of retained matrix
// g_BattleSummonOdinGAnimDataC60 + 8, leaving its other fields unchanged, composes matrix
// g_BattleSummonOdinGMatrixB168 into scratch and installs. Sets black colour and
// submits at destination plus 0x70 with shift twelve, chaining g_BattleOverlayDrawListHead. Only
// count advancement is pause-gated.
// FUNCTION: FF7 0x004a425f
void __cdecl BattleFx_SummonOdinGungnirRampHoldScaleModelTask(void)
{
    int frameCount;
    int scaleValue;
    BattleTaskSlot *task;
    int fixedFraction;

    task = BATTLE_CURRENT_TASK_SLOT;
    if ((g_BattleSummonOdinRampScratchReady & 1) == 0) {
        g_BattleSummonOdinRampScratchReady |= 1;
        g_pBattleSummonOdinRampMatrix = (PsxMatrix *)Gfx_GetPsxScratchpadPtr(0);
    }
    (g_BattleSummonOdinGSpriteDrawRequest.rampModelResource) = Gfx_ModelTableGetRenderObject(8, g_BattleSummonOdinGLoadedResTable);
    frameCount = task->frameCounter;
    if (frameCount < 15) {
        fixedFraction = (frameCount << 12) / 15;
        scaleValue = fixedFraction * 0xC00 /* 0.75 */ >> 12;
    } else {
        frameCount -= 15;
        if (frameCount < 110) {
            scaleValue = 0xC00 /* 0.75 */;
        } else {
            frameCount -= 110;
            if (frameCount < 60) {
                fixedFraction = (frameCount << 12) / 60;
                scaleValue = (0x1000 - fixedFraction) * 0xC00 /* 0.75 */ >> 12;
            } else {
                task->ownerSlot = BATTLE_TASK_FREE;
                return;
            }
        }
    }
    g_BattleSummonOdinGAnimDataC60.scale[2][2] = scaleValue;
    g_BattleSummonOdinGAnimDataC60.scale[1][1] = g_BattleSummonOdinGAnimDataC60.scale[2][2];
    g_BattleSummonOdinGAnimDataC60.scale[0][0] = g_BattleSummonOdinGAnimDataC60.scale[1][1];
    MultiplyMatrix(&(g_BattleSummonOdinGMatrixB168.matrix), (void *)g_BattleSummonOdinGAnimDataC60.scale, g_pBattleSummonOdinRampMatrix);
    SetRotMatrix(g_pBattleSummonOdinRampMatrix);
    SetTransMatrix(g_pBattleSummonOdinRampMatrix);
    SetDrawColorRGB(0, 0, 0);
    g_BattleOverlayDrawListHead = BattleFx_SubmitModelDraw((BattleFxModelDraw *)&g_BattleSummonOdinGSpriteDrawRequest.rampModelResource, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleOverlayDrawListHead);
    if (g_BattleIsPaused == 0) {
        (task->frameCounter)++;
    }
}

// Acquires retained scratch and render-state primitive. Ramps equal RGB at third/fourth vertex
// fields from zero toward 255 over five counts and falls over five; later retires before
// draw/pause. Overwrites task Z angle with g_BattleSummonOdinGTaskSlotAC, builds saved rotation/XYZ
// translation, scales uniformly by task 0x14 and composes matrix g_BattleSummonOdinGMatrixB168
// g_BattleSummonOdinGMatrixB168. Installs/refreshes and projects four fixed points into retained projection state.
// When flags 0x60000 are clear writes header length eight and black command/colour words 0x3A000000
// at first two vertices and submits the shared primitive. Only count advancement is pause-gated;
// after increment additionally retires when count plus first task short reaches fifteen.
// FUNCTION: FF7 0x004a43f5
void __cdecl BattleFx_SummonOdinGungnirFadingGouraudQuadTask(void)
{
    BattleFxOdinGungnirFadeQuadPrim *prim;
    BattleFxOdinGungnirFadeQuad *taskSlot;
    int cnt;
    int fixedFraction;

    taskSlot = (BattleFxOdinGungnirFadeQuad *)BATTLE_CURRENT_TASK_SLOT;
    if ((g_BattleSummonOdinQuadScratchReady & 1) == 0) {
        g_BattleSummonOdinQuadScratchReady |= 1;
        g_BattleSummonOdinQuadDataBlock = (BattleFxOdinGungnirScratchBlock *)Gfx_GetPsxScratchpadPtr(0);
    }
    prim = (BattleFxOdinGungnirFadeQuadPrim *)Gfx_GetPsxPacketScratchPtr();
    cnt = taskSlot->frame;
    if (cnt < 5) {
        fixedFraction = (cnt << 12) / 5;
        prim->colorR = fixedFraction * 0xFF >> 12;
        prim->colorRCopy = prim->colorR;
        prim->colorG = fixedFraction * 0xFF >> 12;
        prim->colorGCopy = prim->colorG;
        prim->colorB = fixedFraction * 0xFF >> 12;
        prim->colorBCopy = prim->colorB;
    } else {
        cnt -= 5;
        if (cnt < 5) {
            fixedFraction = (cnt << 12) / 5;
            prim->colorR = (fixedFraction * -0xFF >> 12) + 0xFF;
            prim->colorRCopy = prim->colorR;
            prim->colorG = (fixedFraction * -0xFF >> 12) + 0xFF;
            prim->colorGCopy = prim->colorG;
            prim->colorB = (fixedFraction * -0xFF >> 12) + 0xFF;
            prim->colorBCopy = prim->colorB;
        } else {
            taskSlot->ownerSlot = BATTLE_TASK_FREE;
            return;
        }
    }
    taskSlot->rotationZ = (*(short *)&g_BattleSummonOdinGTaskSlotAC);
    RotMatrix((SVECTOR *)&taskSlot->rotationX, &g_BattleSummonOdinQuadDataBlock->matrix);
    g_BattleSummonOdinQuadDataBlock->matrix.t[0] = taskSlot->posX;
    g_BattleSummonOdinQuadDataBlock->matrix.t[1] = taskSlot->posY;
    g_BattleSummonOdinQuadDataBlock->matrix.t[2] = taskSlot->posZ;
    g_BattleSummonOdinQuadDataBlock->scale.scaleZ = taskSlot->scale;
    g_BattleSummonOdinQuadDataBlock->scale.scaleY = g_BattleSummonOdinQuadDataBlock->scale.scaleZ;
    g_BattleSummonOdinQuadDataBlock->scale.scaleX = g_BattleSummonOdinQuadDataBlock->scale.scaleY;
    ScaleMatrix(&g_BattleSummonOdinQuadDataBlock->matrix, &g_BattleSummonOdinQuadDataBlock->scale);
    MultiplyMatrix(&(g_BattleSummonOdinGMatrixB168.matrix), &g_BattleSummonOdinQuadDataBlock->matrix, &g_BattleSummonOdinQuadDataBlock->matrix);
    SetRotMatrix(&g_BattleSummonOdinQuadDataBlock->matrix);
    SetTransMatrix(&g_BattleSummonOdinQuadDataBlock->matrix);
    RefreshGlobalTransformState();
    g_BattleSummonOdinQuadDataBlock->depth = Gfx_TransformQuadReturnDepth(&g_BattleSummonOdinGAnimDataC88, (SVECTOR *)&g_BattleSummonOdinGAnimDataC90, (SVECTOR *)&g_BattleSummonOdinGAnimDataC98, g_BattleSummonOdinGAnimDataCA0, (int *)&g_BattleSummonOdinQuadDataBlock->projectedA, (int *)&g_BattleSummonOdinQuadDataBlock->clipFlags);
    if ((g_BattleSummonOdinQuadDataBlock->clipFlags & 0x60000) == 0) {
        prim->tag = 0x8000000;
        prim->color1 = 0x3A000000;
        prim->color0 = 0x3A000000;
        Gfx_DrawPsxPrimitive(prim);
    }
    if (g_BattleIsPaused == 0) {
        (taskSlot->frame)++;
        if (taskSlot->frame + taskSlot->ownerSlot >= 15) {
            taskSlot->ownerSlot = BATTLE_TASK_FREE;
        }
    }
}

// Acquires retained scratch and render-state primitive. Ramps equal first-vertex RGB from zero
// toward 255 over five counts and falls over five; later retires before draw/pause. Builds saved
// rotation/XYZ translation, scales uniformly by task 0x14 and composes matrix
// g_BattleSummonOdinGMatrixB168. Installs/refreshes, writes two retained point Y
// shorts to negative/positive task width 0x16 and projects three points. When flags 0x60000 are
// clear sets primitive header length six, command 0x32 and other two colour words 0x32000000, then
// submits. Only count advancement is pause-gated; after increment additionally retires when count
// plus first task short reaches twenty-five.
// FUNCTION: FF7 0x004a46e7
void __cdecl BattleFx_SummonOdinGungnirFadingGouraudTriangleTask(void)
{
    BattleFxOdinGungnirGouraudTriangle *prim;
    BattleFxOdinGungnirTriangleTask *taskSlot;
    int cnt;
    int fixedFraction;

    taskSlot = (BattleFxOdinGungnirTriangleTask *)BATTLE_CURRENT_TASK_SLOT;
    if ((g_BattleSummonOdinTriangleScratchReady & 1) == 0) {
        g_BattleSummonOdinTriangleScratchReady |= 1;
        g_BattleSummonOdinTriangleDataBlock = (BattleFxOdinGungnirScratchBlock *)Gfx_GetPsxScratchpadPtr(0);
    }
    prim = (BattleFxOdinGungnirGouraudTriangle *)Gfx_GetPsxPacketScratchPtr();
    cnt = taskSlot->frameCount;
    if (cnt < 5) {
        fixedFraction = (cnt << 12) / 5;
        prim->colorR = fixedFraction * 0xFF >> 12;
        prim->colorG = fixedFraction * 0xFF >> 12;
        prim->colorB = fixedFraction * 0xFF >> 12;
    } else {
        cnt -= 5;
        if (cnt < 5) {
            fixedFraction = (cnt << 12) / 5;
            prim->colorR = (fixedFraction * -0xFF >> 12) + 0xFF;
            prim->colorG = (fixedFraction * -0xFF >> 12) + 0xFF;
            prim->colorB = (fixedFraction * -0xFF >> 12) + 0xFF;
        } else {
            taskSlot->ownerSlot = BATTLE_TASK_FREE;
            return;
        }
    }
    RotMatrix((SVECTOR *)&taskSlot->rotationX, &g_BattleSummonOdinTriangleDataBlock->matrix);
    g_BattleSummonOdinTriangleDataBlock->matrix.t[0] = taskSlot->posX;
    g_BattleSummonOdinTriangleDataBlock->matrix.t[1] = taskSlot->posY;
    g_BattleSummonOdinTriangleDataBlock->matrix.t[2] = taskSlot->posZ;
    g_BattleSummonOdinTriangleDataBlock->scale.scaleZ = taskSlot->scale;
    g_BattleSummonOdinTriangleDataBlock->scale.scaleY = g_BattleSummonOdinTriangleDataBlock->scale.scaleZ;
    g_BattleSummonOdinTriangleDataBlock->scale.scaleX = g_BattleSummonOdinTriangleDataBlock->scale.scaleY;
    ScaleMatrix(&g_BattleSummonOdinTriangleDataBlock->matrix, &g_BattleSummonOdinTriangleDataBlock->scale);
    MultiplyMatrix(&(g_BattleSummonOdinGMatrixB168.matrix), &g_BattleSummonOdinTriangleDataBlock->matrix, &g_BattleSummonOdinTriangleDataBlock->matrix);
    SetRotMatrix(&g_BattleSummonOdinTriangleDataBlock->matrix);
    SetTransMatrix(&g_BattleSummonOdinTriangleDataBlock->matrix);
    RefreshGlobalTransformState();
    g_BattleSummonOdinGVarCB4 = -taskSlot->spread;
    g_BattleSummonOdinGVarCBC = taskSlot->spread;
    g_BattleSummonOdinTriangleDataBlock->depth = Gfx_TransformTriangleReturnDepthAlt((char *)&g_BattleSummonOdinGAnimDataCA0 + 0x8, (SVECTOR *)&g_BattleSummonOdinGVarCB0, (SVECTOR *)&g_BattleSummonOdinGVarCB8, &g_BattleSummonOdinTriangleDataBlock->projectedA, &g_BattleSummonOdinTriangleDataBlock->clipFlags);
    if ((g_BattleSummonOdinTriangleDataBlock->clipFlags & 0x60000) == 0) {
        prim->tag = 0x6000000;
        prim->polyCommand = 0x32;
        prim->color1 = 0x32000000;
        prim->color2 = 0x32000000;
        Gfx_DrawPsxPrimitive(prim);
    }
    if (g_BattleIsPaused == 0) {
        (taskSlot->frameCount)++;
        if (taskSlot->frameCount + taskSlot->ownerSlot >= 25) {
            taskSlot->ownerSlot = BATTLE_TASK_FREE;
        }
    }
}

// Selects sprite field seven and installs the slot's position through
// BattleFx_SummonOdinGungnirInstallBillboardMatrix with the slot's angle and a derived negative
// push, draws with the counter, then sets the request's flag word to one. When unpaused with a nonnull sprite advances and retires exactly at its frame count before
// motion; otherwise integrates position, damps X/Z by 0xE00/0x1000 and subtracts fifteen from Y
// velocity.
// FUNCTION: FF7 0x004a499f
void __cdecl BattleFx_SummonOdinGungnirAnimatedBillboardSpriteTask(void)
{
    BattleFxOdinSpriteRecord *task;

    task = (BattleFxOdinSpriteRecord *)BATTLE_CURRENT_TASK_SLOT;
    (g_BattleSummonOdinGAnimatedSprite.spriteResource) = Gfx_ModelTableGetLoadedRecord(7, g_BattleSummonOdinGLoadedResTable);
    g_BattleSummonOdinGAnimatedSprite.drawObject = Gfx_ModelTableGetSpriteObject(7, g_BattleSummonOdinGLoadedResTable);
    BattleFx_SummonOdinGungnirInstallBillboardMatrix(&task->posX, (short)task->angle, task->angle * -0x10 >> 9);
    g_BattleSummonOdinGAnimatedSprite.frame = task->spriteIndex;
    g_BattleOverlayDrawListHead = BattleFx_SubmitSpriteDraw(&g_BattleSummonOdinGAnimatedSprite, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleOverlayDrawListHead);
    g_BattleSummonOdinGAnimatedSprite.uvPacked = 1;
    if (g_BattleIsPaused == 0) {
        if ((g_BattleSummonOdinGAnimatedSprite.spriteResource) != 0) {
            (task->spriteIndex)++;
            if (task->spriteIndex == *(int *)((char *)*(int *)(g_BattleSummonOdinGAnimatedSprite.spriteResource) + 4)) {
                task->ownerSlot = BATTLE_TASK_FREE;
                return;
            }
        }
        {
            task->posX += task->velX;
            task->posY += task->velY;
            task->posZ += task->velZ;
            task->velX = task->velX * 0xE00 /* 0.875 */ >> 12;
            task->velY += -15;
            task->velZ = task->velZ * 0xE00 /* 0.875 */ >> 12;
        }
    }
}

// Builds a scaled placement matrix starting at g_BattleSummonOdinGTaskSlotD550: writes angle into
// the three diagonal rotation shorts, installs g_BattleSummonOdinGMatrixB168 with
// SetRotMatrix/SetTransMatrix, transforms vector into the translation
// (g_BattleSummonOdinGSpriteReqD560.posX on) with RotTransPoint, and when push is non-zero
// normalises that translation with NormalizeVectorFixed and pushes it out along its own direction
// by push in 4.12 fixed point. Installs the result with SetRotMatrix/SetTransMatrix and returns its
// address.
// FUNCTION: FF7 0x004a4b0b
int __cdecl BattleFx_SummonOdinGungnirInstallBillboardMatrix(void *vector, short angle, int push)
{
    int depth;
    int unused; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    int dir[3];

    g_BattleSummonOdinGSpriteReqD560.stateWord = angle;
    g_BattleSummonOdinGTimerD558 = g_BattleSummonOdinGSpriteReqD560.stateWord;
    g_BattleSummonOdinGTaskSlotD550[0] = g_BattleSummonOdinGTimerD558;
    SetRotMatrix(&g_BattleSummonOdinGMatrixB168);
    SetTransMatrix(&g_BattleSummonOdinGMatrixB168);
    RotTransPoint(vector, &g_BattleSummonOdinGSpriteReqD560.posX, &depth);
    if (push != 0) {
        NormalizeVectorFixed(&g_BattleSummonOdinGSpriteReqD560.posX, (int *)dir);
        g_BattleSummonOdinGSpriteReqD560.posX += dir[0] * push >> 12;
        g_BattleSummonOdinGSpriteReqD560.posY += dir[1] * push >> 12;
        g_BattleSummonOdinGSpriteReqD560.posZ += dir[2] * push >> 12;
    }
    SetRotMatrix(&g_BattleSummonOdinGTaskSlotD550);
    SetTransMatrix(&g_BattleSummonOdinGTaskSlotD550);
    return (int)g_BattleSummonOdinGTaskSlotD550;
}

// Once captures viewport shorts into g_BattleSummonOdinGAnimDataCE0.viewportOriginX
// through cee. Uses first task short as index into g_BattleSummonOdinGTaskTimingSchedule timing
// table; sentinel -1 retires/returns only when retained intensity g_BattleSummonOdinGVarD584 is
// zero. Otherwise matching count sets intensity 0xFFFF and advances table index, even while paused.
// When intensity nonzero writes its high byte into equal RGB of retained primitive bank selected by
// g_BattleSummonOdinGVarD580, sets blend pair (0x3E4CCCCD,0x3F800000), submits and subtracts 0x8000
// with negative clamp zero. Only task count advancement is pause-gated.
// FUNCTION: FF7 0x004a4be6
void __cdecl BattleFx_SummonOdinGungnirFlashOverlayTask(void)
{
    BattleFxFlashOverlaySlot *task;

    task = (BattleFxFlashOverlaySlot *)BATTLE_CURRENT_TASK_SLOT;
    if ((g_BattleSummonOdinFlashViewportReady & 1) == 0) {
        g_BattleSummonOdinFlashViewportReady |= 1;
        (g_BattleSummonOdinGAnimDataCE0.viewportOriginX) = *(short *)&g_BattleViewportOriginX;
        (g_BattleSummonOdinGAnimDataCE0.viewportOriginY) = *(short *)&g_BattleViewportOriginY;
        (g_BattleSummonOdinGAnimDataCE0.viewportWidth) = *(short *)&g_BattleViewportWidth;
        (g_BattleSummonOdinGAnimDataCE0.viewportHeight) = *(short *)&g_BattleSceneViewportHeight;
    }
    if (g_BattleSummonOdinGTaskTimingSchedule[task->scheduleIndex] == -1) {
        if (g_BattleSummonOdinGVarD584 == 0) {
            task->scheduleIndex = 0xFFFF;
            return;
        }
    } else if (task->timer == g_BattleSummonOdinGTaskTimingSchedule[task->scheduleIndex]) {
        g_BattleSummonOdinGVarD584 = 0xFFFF;
        (task->scheduleIndex)++;
    }
    if (g_BattleSummonOdinGVarD584 != 0) {
        ((BattleSummonOdinGFlashA *)&g_BattleSummonOdinGAnimDataCE0)[g_BattleSummonOdinGVarD580].colorB = g_BattleSummonOdinGVarD584 >> 8;
        ((BattleSummonOdinGFlashA *)&g_BattleSummonOdinGAnimDataCE0)[g_BattleSummonOdinGVarD580].colorG = ((BattleSummonOdinGFlashA *)&g_BattleSummonOdinGAnimDataCE0)[g_BattleSummonOdinGVarD580].colorB;
        ((BattleSummonOdinGFlashA *)&g_BattleSummonOdinGAnimDataCE0)[g_BattleSummonOdinGVarD580].colorR = ((BattleSummonOdinGFlashA *)&g_BattleSummonOdinGAnimDataCE0)[g_BattleSummonOdinGVarD580].colorG;
        Gfx_SetBlendFactorPair(FLOAT_0_2_BITS, FLOAT_ONE_BITS);
        Gfx_DrawPsxPrimitive((g_BattleSummonOdinGVarD580 << 4) + (char *)&g_BattleSummonOdinGAnimDataCE0);
        g_BattleSummonOdinGVarD584 -= 0x8000;
        if (g_BattleSummonOdinGVarD584 < 0) {
            g_BattleSummonOdinGVarD584 = 0;
        }
    }
    if (g_BattleIsPaused == 0) {
        (task->timer)++;
    }
}

// Returns while paused. Over fifteen counts ramps signed value from 0xFF0 toward -4096, holds
// -4096 for ten, then raises toward zero over forty using the original shift-twelve/right-twelve
// expression. Positive value sets screen RGB (16,16,0) and its narrowed magnitude; zero or
// negative sets all RGB bytes -1 and narrowed negated magnitude. After phases clears ramp
// magnitude, retires and returns without count advancement, leaving RGB retained. Active count
// increments afterward.
// FUNCTION: FF7 0x004a4d7c
void __cdecl BattleFx_SummonOdinGungnirScreenColorRampTask(void)
{
    struct {
        int value;
        int ratio;
        BattleTaskSlot *p;
        int frame;
    } local; /* Stack frame layout: see FRAME UNION in lib/codegen.h. */

    local.p = BATTLE_CURRENT_TASK_SLOT;
    if (g_BattleIsPaused != 0) {
        return;
    }
    local.frame = local.p->frameCounter;
    if (local.frame < 15) {
        local.ratio = (local.frame << 12) / 15;
        local.value = (local.ratio * -0x1FF0 >> 12) + 0xFF0;
    } else {
        local.frame -= 15;
        if (local.frame < 10) {
            local.value = -0x1000;
        } else {
            local.frame -= 10;
            if (local.frame < 40) {
                local.ratio = (local.frame << 12) / 40;
                local.value = (local.ratio << 12 >> 12) - 0x1000;
            } else {
                g_BattleFxTimelineState.startValue = 0;
                local.p->ownerSlot = 0xFFFF;
                return;
            }
        }
    }
    if (local.value > 0) {
        g_BattleFxTimelineState.red = 0x10;
        g_BattleFxTimelineState.channel1 = 0x10;
        g_BattleFxTimelineState.channel2 = 0;
        g_BattleFxTimelineState.startValue = (short)local.value;
    } else {
        g_BattleFxTimelineState.red = -1;
        g_BattleFxTimelineState.channel1 = -1;
        g_BattleFxTimelineState.channel2 = -1;
        g_BattleFxTimelineState.startValue = (short)-local.value;
    }
    if (g_BattleIsPaused == 0) {
        (local.p->frameCounter)++;
    }
}

// Allocates a slot for BattleFx_Odin1AltRunCameraScript and stores the three arguments as words at
// +4, +6, and +8.
// FUNCTION: FF7 0x004a4ea6
void __cdecl BattleFx_Odin1AltSpawnCameraScript(int posX, int posY, int posZ)
{
    BattleFxPositionedSpriteSlot *slot;

    slot = (BattleFxPositionedSpriteSlot *)BATTLE_NEW_TASK_SLOT(BattleFx_Odin1AltRunCameraScript);
    slot->posX = posX;
    slot->posY = posY;
    slot->posZ = posZ;
}

// Interpolates g_BattleCameraScriptValue between current-slot words +4 and +6 using counter/duration in 12-bit
// fixed point; when unpaused increments counter and retires it once counter>=duration. The
// interpolation divides by duration before the pause check.
// FUNCTION: FF7 0x004a4eea
void __cdecl BattleFx_Odin1AltRunCameraScript(void)
{
    BattleFxOdinAltLerpTask *task;
    int fixedFraction;

    task = (BattleFxOdinAltLerpTask *)BATTLE_CURRENT_TASK_SLOT;
    fixedFraction = (task->frame << 12) / task->duration;
    g_BattleCameraScriptValue = task->startValue + ((task->endValue - task->startValue) * fixedFraction >> 12);
    if (g_BattleIsPaused == 0) {
        (task->frame)++;
        if (task->frame >= task->duration) {
            task->ownerSlot = BATTLE_TASK_FREE;
        }
    }
}

// Acquires retained scratch, resets render-state chain, refreshes Odin resources nine/eleven and
// gets actor-three attachment eight. First 162 counts use attachment matrix directly. Next eighteen
// on entry compose it relative to g_BattleSummonOdinGMatrixB168, save translation, set
// X rotation 0x7CB and displacement from its sine/cosine times 30000; unpaused eases translation
// with -0x380, while all calls ease uniform scale from 4096 using -0x280 and reset trail flag. Next
// 35 on entry use X rotation 0x540, displacement from radius 7000 extended by 35/20 and starting
// position ending at (0,-20000,0); unpaused eases translation with 0x1FF, all calls ease scale from
// 0xF000 toward 0x200 with 0x4FF and compose retained correction matrix. Next 45 only advance count
// when unpaused and return before draws/trail. Final 35 on entry set position (0,-17700,3400),
// identity rotation and reset trail; first five unpaused raise Y by 3000. Later retire/return.
// Active draws install selected matrix and submit both resources to destination plus 0x70/0x30 with
// shift twelve. Compose relative matrix, transform two endpoints without testing flags into
// alternating trail banks and toggle bank even paused. When previous trail flag set, project four
// endpoints through g_BattleSummonOdinGMatrixB168 and submit black/purple gouraud quad if flags 0x60000 clear; then
// set trail flag. Count advancement alone is pause-gated after draw.
// FUNCTION: FF7 0x004a4f7b
void __cdecl BattleFx_SummonOdinGungnirAttachedModelPairTrailTask(void)
{
    int ease;
    int unused; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    BattleFxPsxPolygonPrim *prim;
    BattleFxMeteorModelSlot *taskSlot;
    PsxMatrix *pAttachMat;
    int cnt;
    PsxMatrix *drawMatrixPtr;

    taskSlot = (BattleFxMeteorModelSlot *)BATTLE_CURRENT_TASK_SLOT;
    pAttachMat = (PsxMatrix *)&g_BattleActorRecords[3].boneNodes5[0x9c];
    if ((g_BattleSummonOdinTrailScratchReady & 1) == 0) {
        g_BattleSummonOdinTrailScratchReady |= 1;
        g_pBattleSummonOdinTrailState = (struct BattleFxOdinTrailState *)(Gfx_GetPsxScratchpadPtr(0));
    }
    g_BattleOverlayDrawListHead = Gfx_GetPsxPacketScratchPtr();
    (g_BattleSummonOdinGAnimDataCE0.modelGroup) = Gfx_ModelTableGetRenderObject(9, g_BattleSummonOdinGLoadedResTable);
    (*(int *)&g_BattleSummonOdinGAnimDataD00) = Gfx_ModelTableGetRenderObject(11, g_BattleSummonOdinGLoadedResTable);
    Battle3d_GetActorAttachMatrix(3, 8, pAttachMat);
    cnt = taskSlot->frameCount;
    if (cnt < 162) {
        drawMatrixPtr = pAttachMat;
    } else {
        cnt -= 162;
        if (cnt < 18) {
            if (cnt == 0) {
                Battle_ComposeMatrixRelativeToCamera((short *)&(g_BattleSummonOdinGMatrixB168.matrix), (void *)pAttachMat, (PsxMatrix *)g_BattleSummonOdinGParamB190);
                taskSlot->posX = *(short *)&g_BattleSummonOdinGParamB1A0.tx;
                taskSlot->posY = *(short *)&g_BattleSummonOdinGParamB1A0.ty;
                taskSlot->posZ = *(short *)&g_BattleSummonOdinGParamB1A0.tz;
                g_pBattleSummonOdinTrailState->rotationX = 0x7CB;
                g_pBattleSummonOdinTrailState->rotationY = 0;
                g_pBattleSummonOdinTrailState->rotationZ = 0;
                RotMatrix((SVECTOR *)g_pBattleSummonOdinTrailState, (int *)&g_BattleSummonOdinGParamB190);
                taskSlot->velocityX = 0;
                taskSlot->velocityY = CosFixed(1995) * 0x7530 >> 12;
                taskSlot->velocityZ = SinFixed(1995) * 0x7530 >> 12;
            }
            if (g_BattleIsPaused == 0) {
                ease = (cnt << 12) / 18;
                ease = BattleFx_OdinGungnirApplyCameraEasing(ease, 0xFFFFFC80);
                g_BattleSummonOdinGParamB1A0.tx = taskSlot->posX + (taskSlot->velocityX * ease >> 12);
                g_BattleSummonOdinGParamB1A0.ty = taskSlot->posY + (taskSlot->velocityY * ease >> 12);
                g_BattleSummonOdinGParamB1A0.tz = taskSlot->posZ + (taskSlot->velocityZ * ease >> 12);
            }
            MultiplyMatrix(&(g_BattleSummonOdinGMatrixB168.matrix), (int *)&g_BattleSummonOdinGParamB190, &g_pBattleSummonOdinTrailState->matrix);
            ease = (cnt << 12) / 18;
            ease = BattleFx_OdinGungnirApplyCameraEasing(ease, 0xFFFFFD80);
            g_pBattleSummonOdinTrailState->pointZ = (ease << 13 >> 12) + 4096;
            g_pBattleSummonOdinTrailState->pointY = g_pBattleSummonOdinTrailState->pointZ;
            g_pBattleSummonOdinTrailState->pointX = g_pBattleSummonOdinTrailState->pointY;
            ScaleMatrix(&g_pBattleSummonOdinTrailState->matrix, &g_pBattleSummonOdinTrailState->pointX);
            drawMatrixPtr = &g_pBattleSummonOdinTrailState->matrix;
            g_BattleSummonOdinGVarD58C = 0;
        } else {
            cnt -= 18;
            if (cnt < 35) {
                if (cnt == 0) {
                    g_pBattleSummonOdinTrailState->rotationX = 0x540;
                    g_pBattleSummonOdinTrailState->rotationY = 0;
                    g_pBattleSummonOdinTrailState->rotationZ = 0;
                    RotMatrix((SVECTOR *)g_pBattleSummonOdinTrailState, (int *)&g_BattleSummonOdinGParamB190);
                    taskSlot->velocityX = 0;
                    taskSlot->velocityY = CosFixed(1344) * 0x1B58 >> 12;
                    taskSlot->velocityZ = SinFixed(1344) * 0x1B58 >> 12;
                    taskSlot->posX = 0;
                    taskSlot->posY = 0xFFFFB1E0 - taskSlot->velocityY;
                    taskSlot->posZ = 0 - taskSlot->velocityZ;
                    taskSlot->velocityX = 0;
                    taskSlot->velocityY = taskSlot->velocityY * 35 / 20;
                    taskSlot->velocityZ = taskSlot->velocityZ * 35 / 20;
                    g_BattleSummonOdinGVarD58C = 0;
                }
                if (g_BattleIsPaused == 0) {
                    ease = (cnt << 12) / 35;
                    ease = BattleFx_OdinGungnirApplyCameraEasing(ease, 0x1FF);
                    g_BattleSummonOdinGParamB1A0.tx = taskSlot->posX + (taskSlot->velocityX * ease >> 12);
                    g_BattleSummonOdinGParamB1A0.ty = taskSlot->posY + (taskSlot->velocityY * ease >> 12);
                    g_BattleSummonOdinGParamB1A0.tz = taskSlot->posZ + (taskSlot->velocityZ * ease >> 12);
                }
                MultiplyMatrix(&(g_BattleSummonOdinGMatrixB168.matrix), (int *)&g_BattleSummonOdinGParamB190, &g_pBattleSummonOdinTrailState->matrix);
                ease = (cnt << 12) / 35;
                ease = BattleFx_OdinGungnirApplyCameraEasing(ease, 0x4FF);
                g_pBattleSummonOdinTrailState->pointZ = (ease * -0xEE00 /* 14.875 */ >> 12) + 0xF000;
                g_pBattleSummonOdinTrailState->pointY = g_pBattleSummonOdinTrailState->pointZ;
                g_pBattleSummonOdinTrailState->pointX = g_pBattleSummonOdinTrailState->pointY;
                ScaleMatrix(&g_pBattleSummonOdinTrailState->matrix, &g_pBattleSummonOdinTrailState->pointX);
                g_BattleSummonOdinGTaskTransformMatrix.transY = 2681 - (g_pBattleSummonOdinTrailState->pointY * 0xA79 >> 12);
                MultiplyMatrix(&g_pBattleSummonOdinTrailState->matrix, (int *)&g_BattleSummonOdinGTaskTransformMatrix, &g_pBattleSummonOdinTrailState->matrix);
                drawMatrixPtr = &g_pBattleSummonOdinTrailState->matrix;
            } else {
                cnt -= 35;
                if (cnt < 45) {
                    if (g_BattleIsPaused == 0) {
                        (taskSlot->frameCount)++;
                    }
                    return;
                }
                cnt -= 45;
                if (cnt < 35) {
                    if (cnt == 0) {
                        g_BattleSummonOdinGParamB1A0.tx = 0;
                        g_BattleSummonOdinGParamB1A0.ty = 0xFFFFBADC;
                        g_BattleSummonOdinGParamB1A0.tz = 0xD48;
                        g_pBattleSummonOdinTrailState->rotationX = 0;
                        g_pBattleSummonOdinTrailState->rotationY = 0;
                        g_pBattleSummonOdinTrailState->rotationZ = 0;
                        RotMatrix((SVECTOR *)g_pBattleSummonOdinTrailState, (int *)&g_BattleSummonOdinGParamB190);
                        g_BattleSummonOdinGVarD58C = 0;
                    }
                    if (cnt < 5 && g_BattleIsPaused == 0) {
                        g_BattleSummonOdinGParamB1A0.ty += 0xBB8;
                    }
                    MultiplyMatrix(&(g_BattleSummonOdinGMatrixB168.matrix), (int *)&g_BattleSummonOdinGParamB190, &g_pBattleSummonOdinTrailState->matrix);
                    drawMatrixPtr = &g_pBattleSummonOdinTrailState->matrix;
                } else {
                    taskSlot->ownerSlot = BATTLE_TASK_FREE;
                    return;
                }
            }
        }
    }
    SetRotMatrix(drawMatrixPtr);
    SetTransMatrix(drawMatrixPtr);
    g_BattleOverlayDrawListHead = BattleFx_SubmitModelDraw((BattleFxModelDraw *)(((char *)&g_BattleSummonOdinGAnimDataCE0 + 0x10)), g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleOverlayDrawListHead);
    g_BattleOverlayDrawListHead = BattleFx_SubmitModelDraw((BattleFxModelDraw *)&g_BattleSummonOdinGAnimDataD00, g_BattleCurrentOrderingTable + 0x30, 0xC, g_BattleOverlayDrawListHead);
    Battle_ComposeMatrixRelativeToCamera((short *)&(g_BattleSummonOdinGMatrixB168.matrix), (void *)drawMatrixPtr, &g_pBattleSummonOdinTrailState->matrix);
    SetRotMatrix(&g_pBattleSummonOdinTrailState->matrix);
    SetTransMatrix(&g_pBattleSummonOdinTrailState->matrix);
    RefreshGlobalTransformState();
    RotTransPoint((int *)&g_BattleSummonOdinGAnimDataD30, &g_pBattleSummonOdinTrailState->pointX, &g_pBattleSummonOdinTrailState->flags);
    g_BattleSummonOdinGTaskStateB8A0[g_BattleSummonOdinGVarD588].start.vx = *(short *)&g_pBattleSummonOdinTrailState->pointX;
    g_BattleSummonOdinGTaskStateB8A0[g_BattleSummonOdinGVarD588].start.vy = *(short *)&g_pBattleSummonOdinTrailState->pointY;
    g_BattleSummonOdinGTaskStateB8A0[g_BattleSummonOdinGVarD588].start.vz = *(short *)&g_pBattleSummonOdinTrailState->pointZ;
    RotTransPoint(&g_BattleSummonOdinGAnimDataD38, &g_pBattleSummonOdinTrailState->pointX, &g_pBattleSummonOdinTrailState->flags);
    g_BattleSummonOdinGTaskStateB8A0[g_BattleSummonOdinGVarD588].end.vx = *(short *)&g_pBattleSummonOdinTrailState->pointX;
    g_BattleSummonOdinGTaskStateB8A0[g_BattleSummonOdinGVarD588].end.vy = *(short *)&g_pBattleSummonOdinTrailState->pointY;
    g_BattleSummonOdinGTaskStateB8A0[g_BattleSummonOdinGVarD588].end.vz = *(short *)&g_pBattleSummonOdinTrailState->pointZ;
    g_BattleSummonOdinGVarD588 ^= 1;
    if (g_BattleSummonOdinGVarD58C != 0) {
        SetRotMatrix(&(g_BattleSummonOdinGMatrixB168.matrix));
        SetTransMatrix(&(g_BattleSummonOdinGMatrixB168.matrix));
        RefreshGlobalTransformState();
        prim = (BattleFxPsxPolygonPrim *)Gfx_GetPsxPacketScratchPtr();
        g_pBattleSummonOdinTrailState->depth = Gfx_TransformQuadReturnDepth(&g_BattleSummonOdinGTaskStateB8A0[g_BattleSummonOdinGVarD588].start, &g_BattleSummonOdinGTaskStateB8A0[g_BattleSummonOdinGVarD588].end, &g_BattleSummonOdinGTaskStateB8A0[g_BattleSummonOdinGVarD588 ^ 1].start, &g_BattleSummonOdinGTaskStateB8A0[g_BattleSummonOdinGVarD588 ^ 1].end, &g_pBattleSummonOdinTrailState->interp, &g_pBattleSummonOdinTrailState->flags);
        if ((g_pBattleSummonOdinTrailState->flags & 0x60000) == 0) {
            prim->tag = 0x8000000;
            prim->color1 = 0x3A000000;
            prim->colorCmd = 0x3A000000;
            prim->color3 = 0x3A400080;
            prim->color2 = 0x3A400080;
            Gfx_DrawPsxPrimitive(prim);
        }
    }
    g_BattleSummonOdinGVarD58C = 1;
    if (g_BattleIsPaused == 0) {
        (taskSlot->frameCount)++;
    }
}

// Acquires retained scratch before pause return. Count zero sets retained point Y -1000/Z -3000,
// allocates ring record one at its rotation through Odin matrix plus translation with angle saved Y
// plus 0x800, and clears three actor colour bytes. First thirty counts fade actor short 0x14 using
// count plus one fraction, retaining duplicate duration test, and advance point Y/Z by 33/100.
// Holds next 150; at count 180 sets actor byte 0x25 bit two, holds 35, then clears it at 215. At
// 239 allocates ring record two and retires. All active paths rotate retained point through
// g_BattleSummonOdinGMatrixD530, add translation to actor XYZ shorts and increment count, including
// after retirement and later empty-duration values.
// FUNCTION: FF7 0x004a584d
void __cdecl BattleFx_SummonOdinGungnirActorFadeMoveTask(void)
{
    int frameCount;
    BattleTaskSlot *task;
    BattleActorFadeDescentRecord *actor;
    BattleFxLightRigSlot *pRingRecord;

    task = BATTLE_CURRENT_TASK_SLOT;
    actor = (BattleActorFadeDescentRecord *)&g_BattleActorRecords[3].modelId;
    if ((g_BattleSummonOdinRingScratchReady & 1) == 0) {
        g_BattleSummonOdinRingScratchReady |= 1;
        g_BattleSummonOdinGVarB1C0 = (Vec3sPacked *)Gfx_GetPsxScratchpadPtr(0);
    }
    if (g_BattleIsPaused != 0) {
        return;
    }
    frameCount = task->frameCounter;
    if (frameCount == 0) {
        g_BattleSummonOdinGVectorD40[1] = 0xFC18;
        g_BattleSummonOdinGVectorD40[2] = 0xF448;
        pRingRecord = (BattleFxLightRigSlot *)Battle_AllocSceneMessage(1);
        TransformVectorToInt16(&g_BattleSummonOdinGMatrixD530, &g_BattleSummonOdinGVectorD40, (void *)g_BattleSummonOdinGVarB1C0);
        pRingRecord->posX = g_BattleSummonOdinGMatrixD530.t[0] + g_BattleSummonOdinGVarB1C0->vx;
        pRingRecord->posY = g_BattleSummonOdinGMatrixD530.t[1] + g_BattleSummonOdinGVarB1C0->vy;
        pRingRecord->posZ = g_BattleSummonOdinGMatrixD530.t[2] + g_BattleSummonOdinGVarB1C0->vz;
        pRingRecord->rotationY = g_BattleSummonOdinGInitialAngles.angleY + 0x800;
        actor->tintB = 0;
        actor->tintG = 0;
        actor->tintR = 0;
    }
    if (frameCount < 30) {
        if (frameCount < 30) {
            actor->fadeLevel = ((frameCount + 1 << 12) / 30 * -0x1000 /* 1.0 */ >> 12) + 4096;
        }
        g_BattleSummonOdinGVectorD40[1] += 0x21;
        g_BattleSummonOdinGVectorD40[2] += 0x64;
    } else {
        frameCount -= 30;
        if (frameCount < 150) { /* empty first arm: lib/codegen.h */
        } else {
            frameCount -= 150;
            if (frameCount < 35) {
                if (frameCount == 0) {
                    actor->flags |= 2;
                }
            } else {
                frameCount -= 35;
                if (frameCount < 40) {
                    if (frameCount == 0) {
                        actor->flags &= 0xFD;
                    }
                    if (frameCount == 24) {
                        Battle_AllocSceneMessage(2);
                        task->ownerSlot = BATTLE_TASK_FREE;
                    }
                }
            }
        }
    }
    TransformVectorToInt16(&g_BattleSummonOdinGMatrixD530, &g_BattleSummonOdinGVectorD40, (void *)g_BattleSummonOdinGVarB1C0);
    actor->posA = g_BattleSummonOdinGMatrixD530.t[0] + g_BattleSummonOdinGVarB1C0->vx;
    actor->posB = g_BattleSummonOdinGMatrixD530.t[1] + g_BattleSummonOdinGVarB1C0->vy;
    actor->posC = g_BattleSummonOdinGMatrixD530.t[2] + g_BattleSummonOdinGVarB1C0->vz;
    (task->frameCounter)++;
}
} /* extern "C" */
