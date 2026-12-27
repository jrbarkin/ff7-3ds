// src/ff7/src/battle/myoshiok/lasboss3.cpp
/* Enemy Special Attack [143, 147]: Super Nova & Safer Sephiroth Stage (orig. lasboss3.cpp, weapon/s_nova) */
// Original: C:\FF7\src\battle\myoshiok\lasboss3.cpp
// Contents: Battle effect code for the SNova boss attack: its camera script, flash and sprite
//   tasks, approach point field and triangle-ranking model effects.
/* C++ TU (retail .cpp); extern "C" keeps C symbol linkage. */
#include "lib/enums/sound.h"
#include "lib/api/mem.h"
#include "ff7/battle_tasks.h"
#include "ff7/types/battle.h"
#include "ff7/types/battle_boss.h"
#include "lib/types/graphics.h"
#include "lib/codegen.h"
#include "ff7/battle.h"
#include "lib/crt.h"
#include "ff7/api/battle.h"
#include "lib/api/graphics.h"
#include "ff7/api/menu.h"
#include "lib/api/file.h"
#include "lib/api/sound.h"
#include <stdlib.h>
#include "ff7/camera_script.h"

struct GfxRotationAngles2;
struct GfxPsxSpriteQuadState;

/* Wave 4 Owned Global Compatibility Bridge */
extern "C" {

// clang-format off
// GLOBAL: FF7 0x007c33a0
short g_SuperNova_ParticleVelocityDampingQ12 = 3584;
// The programmer's message (unreferenced). Two arrays, not one: the second starts 8-aligned at
// g_FromHideji (0x7c33d0) after six zero bytes, which VC5 inserts before a global of 8 B or more.
// GLOBAL: FF7 0x007c33a8
char g_ThanxAriko[] = "great special thanx to you, ARIKO";
// GLOBAL: FF7 0x007c33d0
char g_FromHideji[] = "from your husband, HIDEJI";
// GLOBAL: FF7 0x007c33f0
unsigned char g_SuperNova_TriangleMeshResource27[10280] EXE_DATA;
// GLOBAL: FF7 0x007c5c18
struct Vec3sPacked g_SuperNova_JupiterVertexRecordsA[1440] EXE_DATA;
// GLOBAL: FF7 0x007c7dd8
struct Vec3sPacked g_SuperNova_JupiterVertexRecordsB[1440] EXE_DATA;
// GLOBAL: FF7 0x007c9f98
unsigned char g_SuperNova_Keyframe0VertexPositions[4992] EXE_DATA;
// GLOBAL: FF7 0x007cb318
unsigned char g_SuperNova_Keyframe1VertexPositions[4992] EXE_DATA;
// GLOBAL: FF7 0x007cc698
unsigned char g_SuperNova_Keyframe2VertexPositions[4992] EXE_DATA;
// GLOBAL: FF7 0x007cda18
unsigned char g_SuperNova_Keyframe3VertexPositions[4992] EXE_DATA;
// GLOBAL: FF7 0x007ced98
unsigned char g_SuperNova_Keyframe4VertexPositions[4992] EXE_DATA;
// GLOBAL: FF7 0x007d0118
unsigned char g_SuperNova_Keyframe5VertexPositions[4992] EXE_DATA;
// GLOBAL: FF7 0x007d1498
unsigned char g_SuperNova_Keyframe6VertexPositions[4992] EXE_DATA;
// GLOBAL: FF7 0x007d2818
unsigned char g_SuperNova_Keyframe7VertexPositions[4992] EXE_DATA;
// GLOBAL: FF7 0x007d3b98
unsigned char g_SuperNova_TriangleMeshResource29[6436] EXE_DATA;
// GLOBAL: FF7 0x007d54c0
unsigned char g_SuperNova_TriangleMeshResource2B[6440] EXE_DATA;
// GLOBAL: FF7 0x007d6de8
unsigned int g_SuperNova_ResourceTable[279] EXE_DATA = {
    0, (unsigned int)"sta_neb.TIM", 0x00000000, 0x00000000, 0x00000000,
    0, (unsigned int)"pluto_1.rsd", 0x00000000, 0x00000000, 0x00000000,
    0, (unsigned int)"saturn_1.rsd", 0x00000000, 0x00000000, 0x00000000,
    0, (unsigned int)"saturn_2.rsd", 0x00000000, 0x00000000, 0x00000000,
    0, (unsigned int)"s_ring1.rsd", 0x00000000, 0x00000000, 0x00000000,
    0, (unsigned int)"ice_1.rsd", 0x00000000, 0x00000000, 0x00000000,
    0, (unsigned int)"ice_2.rsd", 0x00000000, 0x00000000, 0x00000000,
    0, (unsigned int)"ice_3.rsd", 0x00000000, 0x00000000, 0x00000000,
    0, (unsigned int)"bomb_1.rsd", 0x00000000, 0x00000000, 0x00000000,
    0, (unsigned int)"jupiter1.rsd", 0x00000000, 0x00000000, 0x00000000,
    0, (unsigned int)"line_1.rsd", 0x00000000, 0x00000000, 0x00000000,
    0, (unsigned int)"flash_1.rsd", 0x00000000, 0x00000000, 0x00000000,
    0, (unsigned int)"inseki_1.rsd", 0x00000000, 0x00000000, 0x00000000,
    0, (unsigned int)"earth_1.rsd", 0x00000000, 0x00000000, 0x00000000,
    0, (unsigned int)"mars_1.rsd", 0x00000000, 0x00000000, 0x00000000,
    0, (unsigned int)"tim.tim", (unsigned int)"sun_1.spt", 0x00000000, 0x00000000,
    0, (unsigned int)"mercury1.tim", (unsigned int)"mercury1.spt", 0x00000000, 0x00000000,
    0, (unsigned int)"lens_1.tim", (unsigned int)"lens_1.spt", 0x00000000, 0x00000000,
    0, (unsigned int)"sun_1.rsd", 0x00000000, 0x00000000, 0x00000000,
    0, (unsigned int)"corona_1.rsd", 0x00000000, 0x00000000, 0x00000000,
    0, (unsigned int)"sun_x.rsd", 0x00000000, 0x00000000, 0x00000000,
    0, (unsigned int)"corona_2.rsd", 0x00000000, 0x00000000, 0x00000000,
    0, (unsigned int)"corona_3.rsd", 0x00000000, 0x00000000, 0x00000000,
    0, (unsigned int)"exp_1.rsd", 0x00000000, 0x00000000, 0x00000000,
    0, (unsigned int)"exp_2.rsd", 0x00000000, 0x00000000, 0x00000000,
    0, (unsigned int)"exp_3.rsd", 0x00000000, 0x00000000, 0x00000000,
    0, (unsigned int)"exp_4.rsd", 0x00000000, 0x00000000, 0x00000000,
    0, (unsigned int)"ring_1.rsd", 0x00000000, 0x00000000, 0x00000000,
    0, (unsigned int)"mercury2.rsd", 0x00000000, 0x00000000, 0x00000000,
    0, (unsigned int)"venus_1.rsd", 0x00000000, 0x00000000, 0x00000000,
    0, (unsigned int)"earth_2.rsd", 0x00000000, 0x00000000, 0x00000000,
    0, (unsigned int)"rock_1.rsd", 0x00000000, 0x00000000, 0x00000000,
    0, (unsigned int)"rock_2.rsd", 0x00000000, 0x00000000, 0x00000000,
    0, (unsigned int)"rock_3.rsd", 0x00000000, 0x00000000, 0x00000000,
    0, (unsigned int)"nova_1.tim", (unsigned int)"nova_1.spt", 0x00000000, 0x00000000,
    0, (unsigned int)"nova_2.tim", (unsigned int)"nova_2.spt", 0x00000000, 0x00000000,
    0, (unsigned int)"nova_3.rsd", 0x00000000, 0x00000000, 0x00000000,
    0, (unsigned int)"sta_neb.tim", (unsigned int)"star_1.spt", 0x00000000, 0x00000000,
    0, (unsigned int)"sun_x.rsd", 0x00000000, 0x00000000, 0x00000000,
    0, (unsigned int)"PLUTO_1.TIM", 0x00000000, 0x00000000, 0x00000000,
    0, (unsigned int)"PLUTO_1.TIM", 0x00000000, 0x00000000, 0x00000000,
    0, (unsigned int)"mercury2.TIM", 0x00000000, 0x00000000, 0x00000000,
    0, (unsigned int)"mercury2.TIM", 0x00000000, 0x00000000, 0x00000000,
    0, (unsigned int)"venus_1.TIM", 0x00000000, 0x00000000, 0x00000000,
    0, (unsigned int)"venus_1.TIM", 0x00000000, 0x00000000, 0x00000000,
    0, (unsigned int)"cosmo_1.rsd", 0x00000000, 0x00000000, 0x00000000,
    0, (unsigned int)"name_1.tim", (unsigned int)"name_1.spt", 0x00000000, 0x00000000,
    0, (unsigned int)"galaxy_1.rsd", 0x00000000, 0x00000000, 0x00000000,
    0, (unsigned int)"comet_1.rsd", 0x00000000, 0x00000000, 0x00000000,
    0, (unsigned int)"tendou_1.tim", (unsigned int)"tendou_1.spt", 0x00000000, 0x00000000,
    0, (unsigned int)"formula1.tim", (unsigned int)"formula1.spt", 0x00000000, 0x00000000,
    0, (unsigned int)"formula1.tim", (unsigned int)"formula2.spt", 0x00000000, 0x00000000,
    0, (unsigned int)"formula1.tim", (unsigned int)"formula3.spt", 0x00000000, 0x00000000,
    0, (unsigned int)"formula1.tim", (unsigned int)"formula4.spt", 0x00000000, 0x00000000,
    0, (unsigned int)"STAGE572.TIM", 0x00000000, 0x00000000, 0x00000000,
    0, (unsigned int)"STAGE572.TIM", 0x00000000, 0x00000000};
// GLOBAL: FF7 0x007d7248
unsigned char g_SuperNova_TaskScriptWords[808] EXE_DATA;
// GLOBAL: FF7 0x007d7570
short g_SuperNova_WhiteFlashPhase = 20;
// GLOBAL: FF7 0x007d7578
unsigned char g_SuperNova_DotScatterProjectionMatrix[30] EXE_DATA;
// GLOBAL: FF7 0x007d7598
struct BattleFxSpriteRequest g_SuperNova_AnimatedSpriteRequest EXE_DATA;
// GLOBAL: FF7 0x007d75a8
struct BattleFxSpriteRequest g_SuperNova_SpriteDrawRequest EXE_DATA;
// GLOBAL: FF7 0x007d75b8
int g_SuperNova_SpriteResourceRowByEmitter[2] EXE_DATA;
// GLOBAL: FF7 0x007d75c0
int g_SuperNova_UnitScaleFixed12[3] EXE_DATA;
// GLOBAL: FF7 0x007d75d0
struct BattleFxSpriteRequest g_SuperNova_SpriteDrawArgs EXE_DATA;
// GLOBAL: FF7 0x007d75e0
int g_SuperNova_SpriteScale[3] EXE_DATA;
// GLOBAL: FF7 0x007d75f0
struct BattleFxSpriteRequest g_SuperNova_MainSlotSpriteRequest EXE_DATA;
// GLOBAL: FF7 0x007d7600
int g_SuperNova_MainSlotSpriteUnitScale[3] EXE_DATA;
// GLOBAL: FF7 0x007d7610
struct SuperNova_ModelDrawHead g_SuperNova_Resource24ModelDrawRequest EXE_DATA;
// GLOBAL: FF7 0x007d7620
int g_SuperNova_Resource24ScaleFixed12Vector[3] EXE_DATA;
// GLOBAL: FF7 0x007d7630
struct BattleFxSpriteRequest g_SuperNovaCounterRotatingSpriteRequest EXE_DATA;
// GLOBAL: FF7 0x007d7640
int g_SuperNova_SpriteScaleVector[3] EXE_DATA;
// GLOBAL: FF7 0x007d7650
struct BattleFxSpriteRequest g_SuperNovaFadingSpriteRequest EXE_DATA;
// GLOBAL: FF7 0x007d7660
int g_SuperNova_UnitFixed12Scale[3] EXE_DATA;
// GLOBAL: FF7 0x007d7670
struct SuperNova_ModelDrawHead g_SuperNova_MainModelParticleDrawRequest EXE_DATA;
// GLOBAL: FF7 0x007d7680
int g_SuperNova_MainModelParticleResourceFieldOffsets[3] EXE_DATA;
// GLOBAL: FF7 0x007d7690
struct SuperNova_ModelDrawHead g_SuperNova_Model26ParticleDrawRequest EXE_DATA;
// GLOBAL: FF7 0x007d76a0
struct SuperNova_ModelDrawHead g_SuperNova_Model1EParticleDrawRequest EXE_DATA;
// GLOBAL: FF7 0x007d76b0
int g_SuperNova_Model1EParticleScaleVector[3] EXE_DATA;
// GLOBAL: FF7 0x007d76c0
struct Vec3sPacked g_SuperNova_Model1EParticleRotationVector EXE_DATA;
// GLOBAL: FF7 0x007d76c8
struct SuperNova_ModelDrawHead g_SuperNova_Model1DParticleDrawRequest EXE_DATA;
// GLOBAL: FF7 0x007d76d8
struct SuperNova_ModelDrawHead g_SuperNova_Model1DGeometryDrawRequest EXE_DATA;
// GLOBAL: FF7 0x007d76e8
int g_SuperNova_Model1DParticleScaleVector[3] EXE_DATA;
// GLOBAL: FF7 0x007d76f8
struct Vec3sPacked g_SuperNova_Model1DParticleRotationVector EXE_DATA;
// GLOBAL: FF7 0x007d7700
struct SuperNova_ModelDrawHead g_SuperNova_Model1CParticleDrawRequest EXE_DATA;
// GLOBAL: FF7 0x007d7710
struct SuperNova_ModelDrawHead g_SuperNova_Model1CGeometryDrawRequest EXE_DATA;
// GLOBAL: FF7 0x007d7720
int g_SuperNova_Model1CParticleScaleVector[3] EXE_DATA;
// GLOBAL: FF7 0x007d7730
struct Vec3sPacked g_SuperNova_Model1CParticleRotationVector EXE_DATA;
// GLOBAL: FF7 0x007d7738
struct SuperNova_ModelDrawHead g_SuperNova_FrameChoiceModelDrawRequest EXE_DATA;
// GLOBAL: FF7 0x007d7748
int g_SuperNova_FrameChoiceModelFieldByFrame[6] EXE_DATA;
// GLOBAL: FF7 0x007d7760
struct SuperNova_ModelDrawHead g_SuperNova_SineBillboardDrawRequest EXE_DATA;
// GLOBAL: FF7 0x007d7770
struct SuperNova_ModelDrawHead g_SuperNova_OrientedBillboardDrawRequest EXE_DATA;
// GLOBAL: FF7 0x007d7780
struct SuperNova_ModelDrawHead g_SuperNova_FourPassDrawRequest EXE_DATA;
// GLOBAL: FF7 0x007d7790
unsigned char *g_SuperNova_SupernovaFramePointers[8] = {g_SuperNova_Keyframe0VertexPositions, g_SuperNova_Keyframe1VertexPositions, g_SuperNova_Keyframe2VertexPositions, g_SuperNova_Keyframe3VertexPositions, g_SuperNova_Keyframe4VertexPositions, g_SuperNova_Keyframe5VertexPositions, g_SuperNova_Keyframe6VertexPositions, g_SuperNova_Keyframe7VertexPositions};
// GLOBAL: FF7 0x007d77b0
struct SuperNova_ModelDrawHead g_SuperNova_ModelDrawRequestA EXE_DATA;
// GLOBAL: FF7 0x007d77c0
struct SuperNova_ModelDrawHead g_SuperNova_ModelDrawRequestB EXE_DATA;
// GLOBAL: FF7 0x007d77d0
struct Vec3sPacked g_SuperNova_RotationAnglesA EXE_DATA;
// GLOBAL: FF7 0x007d77d8
struct Vec3sPacked g_SuperNova_RotationAnglesB EXE_DATA;
// GLOBAL: FF7 0x007d77e0
struct BattleFxSpriteRequest g_SuperNova_TrailSpriteDrawRequest EXE_DATA;
// GLOBAL: FF7 0x007d77f0
int g_SuperNova_FrameToSpriteSelector[8] EXE_DATA;
// GLOBAL: FF7 0x007d7810
int g_SuperNova_SpriteUniformScaleFixed12[4] EXE_DATA;
// GLOBAL: FF7 0x007d7820
struct SuperNova_ModelDrawHead g_SuperNova_Resource0CModelDrawRequest EXE_DATA;
// GLOBAL: FF7 0x007d7830
int g_SuperNova_Resource0CModelUniformScaleFixed12[4] EXE_DATA;
// GLOBAL: FF7 0x007d7840
struct GfxRotationAngles2 g_SuperNova_Resource0CModelZYXAngles EXE_DATA;
// GLOBAL: FF7 0x007d7848
struct SuperNova_ModelDrawHead g_SuperNova_ModelDrawRequest EXE_DATA;
// GLOBAL: FF7 0x007d7858
struct Vec3sPacked g_SuperNova_ModelResourceRotationAngles EXE_DATA;
// GLOBAL: FF7 0x007d7860
int g_SuperNova_ModelResourceVariantResourceIds[2] EXE_DATA;
// GLOBAL: FF7 0x007d7868
struct BattleFxSpriteRequest g_SuperNova_ModelSpriteDrawRequest EXE_DATA;
// GLOBAL: FF7 0x007d7878
int g_SuperNova_SpriteResourceVariantIds[2] EXE_DATA;
// GLOBAL: FF7 0x007d7880
struct SuperNova_ModelDrawHead g_SuperNova_ModelResource0B_DrawRequest EXE_DATA;
// GLOBAL: FF7 0x007d7890
struct SuperNova_ModelDrawHead g_SuperNova_ModelDrawRequestResource0B EXE_DATA;
// GLOBAL: FF7 0x007d78a0
struct SuperNova_ModelDrawHead g_SuperNova_ModelDrawRequestResource0A EXE_DATA;
// GLOBAL: FF7 0x007d78b0
int g_SuperNova_ModelScaleXYZResource0A[3] EXE_DATA;
// GLOBAL: FF7 0x007d78c0
struct SuperNova_ModelDrawHead g_SuperNova_ModelDrawRequestResource09 EXE_DATA;
// GLOBAL: FF7 0x007d78d0
struct GfxRotationAngles2 g_SuperNova_Model9_ZYXRotationAngles EXE_DATA;
// GLOBAL: FF7 0x007d78d8
struct SuperNova_ModelDrawHead g_SuperNova_ModelDrawRequestResource08 EXE_DATA;
// GLOBAL: FF7 0x007d78e8
int g_SuperNova_ModelScaleXYZResourceDynamic[3] EXE_DATA;
// GLOBAL: FF7 0x007d78f8
struct SuperNova_ModelDrawHead g_SuperNova_ModelDrawRequestResourceSet EXE_DATA;
// GLOBAL: FF7 0x007d7908
int g_SuperNova_ModelResourceIds[3] EXE_DATA;
// GLOBAL: FF7 0x007d7918
int g_SuperNova_ModelScaleXYZResource04[3] EXE_DATA;
// GLOBAL: FF7 0x007d7928
struct SuperNova_ModelDrawHead g_SuperNova_ModelDrawRequestResource04 EXE_DATA;
// GLOBAL: FF7 0x007d7938
struct GfxRotationAngles2 g_SuperNova_ModelRotationZYXResource04 EXE_DATA;
// GLOBAL: FF7 0x007d7940
int g_SuperNova_ModelScaleXYZResourceAlreadyLoaded[3] EXE_DATA;
// GLOBAL: FF7 0x007d7950
struct SuperNova_ModelDrawHead g_SuperNova_ModelDrawRequestPreloaded EXE_DATA;
// GLOBAL: FF7 0x007d7960
struct GfxRotationAngles2 g_SuperNova_ModelRotationZYXResourcePreloaded EXE_DATA;
// GLOBAL: FF7 0x007d7968
int g_SuperNova_ModelScaleXYZResources03And02[3] EXE_DATA;
// GLOBAL: FF7 0x007d7978
struct SuperNova_ModelDrawHead g_SuperNova_ModelDrawRequestResources03And02 EXE_DATA;
// GLOBAL: FF7 0x007d7988
struct GfxRotationAngles2 g_SuperNova_ModelRotationZYXResources03And02 EXE_DATA;
// GLOBAL: FF7 0x007d7990
struct BattleFxSpriteRequest g_SuperNova_Resource2E_SpriteDrawRequest EXE_DATA;
// GLOBAL: FF7 0x007d79a0
int g_SuperNova_Resource2E_ScaleFixed12[4] EXE_DATA;
// clang-format off
// GLOBAL: FF7 0x007d79b0
extern "C" { int g_SuperNova_Resource2EScaleVector[4] EXE_DATA; }
// clang-format on
// Draw records submitted by BattleFx_SubmitModelDraw / BattleFx_SuperNovaDrawRankedTriangleMesh, 16 bytes each: A and C
// are SuperNova_ModelDrawHead records; B is read as the BattleFxSuperNovaGeometry of the ranked triangle mesh.
// clang-format off
// GLOBAL: FF7 0x007d79c0
extern "C" { struct SuperNova_ModelDrawHead g_SuperNova_MeshDrawCommandRecordA EXE_DATA; }
// GLOBAL: FF7 0x007d79d0
extern "C" { int g_SuperNova_MeshDrawCommandRecordB[4] EXE_DATA; }
// GLOBAL: FF7 0x007d79e0
extern "C" { struct SuperNova_ModelDrawHead g_SuperNova_MeshDrawCommandRecordC EXE_DATA; }
// GLOBAL: FF7 0x007d79f0
extern "C" { short g_SuperNova_MeshDrawOffsetVector[4] EXE_DATA; }
// clang-format on
// GLOBAL: FF7 0x007d79f8
struct SuperNova_ModelDrawHead g_SuperNova_Model2F_DrawDescriptor EXE_DATA;
// GLOBAL: FF7 0x007d7a08
struct BattleFxSpriteRequest g_SuperNova_Sprite31_DrawDescriptor EXE_DATA;
// GLOBAL: FF7 0x007d7a18
int g_SuperNova_Sprite31_UnitScale[4] EXE_DATA;
// GLOBAL: FF7 0x007d7a28
short g_SuperNova_AngleSpreadRangeA[2] = {16, 128};
// GLOBAL: FF7 0x007d7a2c
short g_SuperNova_AngleSpreadRangeB[2] = {64, 127};
// clang-format off
// GLOBAL: FF7 0x007d7a30
extern "C" { int g_SuperNova_BaseScaleVector[4] EXE_DATA; }
// clang-format on
// GLOBAL: FF7 0x007d7a40
struct SuperNova_ModelDrawHead g_SuperNova_Model2DResourceDrawRequest EXE_DATA;
// GLOBAL: FF7 0x007d7a50
struct Vec3sPacked g_SuperNova_Event41RotationShorts EXE_DATA;
// GLOBAL: FF7 0x007d7a58
struct Vec3sPacked g_SuperNova_Event9BRotationShorts EXE_DATA;
unsigned char g_bssPad_009aeb00[4] = {0};
// GLOBAL: FF7 0x009aeb04
int g_SuperNova_AllocatedHeapBuffer = 0;
unsigned char g_bssPad_009aeb08[4] = {0};
// GLOBAL: FF7 0x009aeb0c
BattleFxShatterMeshDelta *g_SuperNova_TriangleRecordsBuffer = 0;
unsigned char g_bssPad_009aeb10[16] = {0};
// GLOBAL: FF7 0x009aeb20
BattleFxEulerAngles16 g_SuperNova_BaseRotationAngles = {0};
unsigned char g_bssPad_009aeb28[12] = {0};
// GLOBAL: FF7 0x009aeb34
struct BattleFxSuperNovaVariantModelState *g_pSuperNovaVariantModelTask = 0;
unsigned char g_bssPad_009aeb38[24] = {0};
// GLOBAL: FF7 0x009aeb50
unsigned short g_SuperNova_CameraScriptState[10] = {0};
unsigned char g_bssPad_009aeb64[4] = {0};
unsigned char g_bssPad_009aeb68[20] = {0};
// The 12-entry camera-script operand table of the Supernova effect
// (BattleFx_SuperNovaReadCameraScriptOperand): a negative operand p reads entry -p - 1.
// GLOBAL: FF7 0x009aeb80
short g_SuperNova_CameraScriptOperands[12] = {0};
unsigned char g_bssPad_009aeb98[120840] = {0};
// GLOBAL: FF7 0x009cc3a0
short g_SuperNova_RankedTriangleBuffer1[512] = {0};
// GLOBAL: FF7 0x009cc7a0
short g_SuperNova_RankedTriangleBuffer2[512] = {0};
// GLOBAL: FF7 0x009ccba0
unsigned char g_SuperNova_RankedTriangleMeshIndices1[4094] = {0};
// GLOBAL: FF7 0x009cdba0
unsigned char g_SuperNova_RankedTriangleMeshIndices2[4094] = {0};
unsigned char g_bssPad_009ceba0[120832] = {0};
// GLOBAL: FF7 0x009ec3a0
short g_SuperNova_RankedTriangleSubBuffer1[320] = {0};
unsigned char g_bssPad_009ec620[384] = {0};
// GLOBAL: FF7 0x009ec7a0
short g_SuperNova_RankedTriangleSubBuffer2[320] = {0};
unsigned char g_bssPad_009eca20[384] = {0};
// GLOBAL: FF7 0x009ecba0
unsigned char g_SuperNova_RankedTriangleSubMeshIndices1[2558] = {0};
unsigned char g_bssPad_009ed5a0[1536] = {0};
// GLOBAL: FF7 0x009edba0
unsigned char g_SuperNova_RankedTriangleSubMeshIndices2[2558] = {0};
unsigned char g_bssPad_009ee5a0[1536] = {0};
// GLOBAL: FF7 0x009eeba0
short *g_SuperNova_ActiveTriangleBufferPtr = 0;
unsigned char g_bssPad_009eeba4[4] = {0};
unsigned char g_bssPad_009eeba8[8] = {0};
// GLOBAL: FF7 0x009eebb0
int g_SuperNova_VariantModelHandoffState = 0;
unsigned char g_bssPad_009eebb4[4] = {0};
// 256 SuperNova_ApproachingPointField records of 12 bytes, plus 4 trailing bytes the code does not
// address. The span runs to the next named definition of the TU; the TU's pieces inside
// 0x9eebb8..0x9ef7bc are aliases.
// GLOBAL: FF7 0x009eebb8
unsigned char g_SuperNova_ApproachingPointFieldBuffer[0xc04] = {0};
// GLOBAL: FF7 0x009ef7bc
struct BattleFxSuperNovaDisplacement2 *g_SuperNova_ActiveMeshIndicesPtr = 0;
unsigned char g_bssPad_009ef7c0[8] = {0};
// GLOBAL: FF7 0x009ef7c8
struct SuperNova_CameraScriptScratchPointA g_SuperNova_CameraScriptScratchPointA = {0};
unsigned char g_bssPad_009ef7cc[4] = {0};
unsigned char g_bssPad_009ef7d0[4] = {0};
// GLOBAL: FF7 0x009ef7d4
struct SuperNova_CameraScriptScratchPointB g_SuperNova_CameraScriptScratchPointB = {0};
// GLOBAL: FF7 0x009ef7d8
int g_SuperNova_CameraScriptRotTransResultA = 0;
// GLOBAL: FF7 0x009ef7dc
int g_SuperNova_CameraScriptTargetZ = 0;
unsigned char g_bssPad_009ef7e0[28] = {0};
// GLOBAL: FF7 0x009ef7fc
struct Vec3sPacked *g_SuperNova_ActiveVertexRecordsBPtr = 0;
unsigned char g_bssPad_009ef800[16] = {0};
// GLOBAL: FF7 0x009ef810
struct BattleFxSuperNovaPointPrim *g_SuperNova_RenderStateBlock = 0;
unsigned char g_bssPad_009ef814[4] = {0};
unsigned char g_bssPad_009ef818[4] = {0};
// GLOBAL: FF7 0x009ef81c
short g_SuperNova_StateParam1 = 0;
unsigned char g_bssPad_009ef820[24] = {0};
// GLOBAL: FF7 0x009ef838
struct BattleFxSuperNovaPointPrim *g_SuperNova_RenderStatePrev = 0;
// GLOBAL: FF7 0x009ef83c
struct BattleFxSuperNovaPointPrim *g_SuperNova_RenderStateCopy = 0;
// GLOBAL: FF7 0x009ef840
short g_SuperNova_AngleSpreadActive = 0;
unsigned char g_bssPad_009ef844[4] = {0};
unsigned char g_bssPad_009ef848[12] = {0};
// GLOBAL: FF7 0x009ef854
short g_SuperNova_StateParam2 = 0;
unsigned char g_bssPad_009ef858[16] = {0};
// GLOBAL: FF7 0x009ef868
BattleFxCameraOrbitState *g_pSuperNovaCameraTrack = 0;
// GLOBAL: FF7 0x009ef86c
struct BattleFxSuperNovaHandoff *g_SuperNova_VariantModelHandoffOffset = 0;
unsigned char g_bssPad_009ef870[8] = {0};
// GLOBAL: FF7 0x009ef878
BattleFxCameraOrbitState *g_SuperNova_CameraScriptPointPtr = 0;
unsigned char g_bssPad_009ef87c[4] = {0};
unsigned char g_bssPad_009ef880[8] = {0};
// GLOBAL: FF7 0x009ef888
short *g_SuperNova_ActiveTriangleSubBufferPtr = 0;
// GLOBAL: FF7 0x009ef88c
short g_SuperNova_AngleSpreadCounter = 0;
unsigned char g_bssPad_009ef890[36] = {0};
// GLOBAL: FF7 0x009ef8b4
int g_SuperNova_MorphBlendOffset = 0;
// clang-format off
// GLOBAL: FF7 0x009ef8b8
int g_SuperNova_VariantModelHandoffFlag = 0;
unsigned char g_bssPad_009ef8bc[4] = {0};
// clang-format on
unsigned char g_bssPad_009ef8c0[40] = {0};
// GLOBAL: FF7 0x009ef8e8
short g_SuperNova_CameraEasingCoeffs[3] = {0};
// GLOBAL: FF7 0x009ef8f0
struct SuperNova_CameraScriptScratchPointA g_SuperNova_CameraScriptScratchPointC = {0};
unsigned char g_bssPad_009ef8f4[4] = {0};
unsigned char g_bssPad_009ef8f8[4] = {0};
// GLOBAL: FF7 0x009ef8fc
struct SuperNova_CameraScriptScratchPointB g_SuperNova_CameraScriptScratchPointD = {0};
// GLOBAL: FF7 0x009ef900
int g_SuperNova_CameraScriptRotTransResultB = 0;
// GLOBAL: FF7 0x009ef904
int g_SuperNova_CameraScriptEyeZ = 0;
unsigned char g_bssPad_009ef908[24] = {0};
// GLOBAL: FF7 0x009ef920
struct SuperNova_CameraEasingState g_SuperNova_CameraEasingState = {0};
unsigned char g_bssPad_009ef948[20] = {0};
// GLOBAL: FF7 0x009ef95c
struct Vec3sPacked *g_SuperNova_ActiveVertexRecordsAPtr = 0;
// GLOBAL: FF7 0x009ef960
int g_SuperNova_InitialScaleX = 0;
// GLOBAL: FF7 0x009ef964
int g_SuperNova_InitialScaleY = 0;
// GLOBAL: FF7 0x009ef968
int g_SuperNova_InitialScaleZ = 0;
unsigned char g_bssPad_009ef96c[4] = {0};
unsigned char g_bssPad_009ef970[8] = {0};
// GLOBAL: FF7 0x009ef978
int g_SuperNova_InitialStepX = 0;
// GLOBAL: FF7 0x009ef97c
int g_SuperNova_InitialStepY = 0;
// GLOBAL: FF7 0x009ef980
int g_SuperNova_InitialStepZ = 0;
unsigned char g_bssPad_009ef984[4] = {0};
unsigned char g_bssPad_009ef988[8] = {0};
// GLOBAL: FF7 0x009ef990
unsigned char g_SuperNova_PointFieldVertexArray[1598] = {0};
unsigned char g_bssPad_009effd0[20] = {0};
// GLOBAL: FF7 0x009effe4
int g_SuperNova_TriangleRankingSourcePtr = 0;
// GLOBAL: FF7 0x009effe8
short g_SuperNova_TriangleRankingCount = 0;
unsigned char g_bssPad_009effec[4] = {0};
// GLOBAL: FF7 0x009efff0
short g_SuperNova_PointFieldTaskTable[200] = {0};
// GLOBAL: FF7 0x009f0180
int g_SuperNova_BlendThirdsCounter = 0;
unsigned char g_bssPad_009f0184[4] = {0};
// GLOBAL: FF7 0x009f0188
struct GfxTableCursor *g_SuperNova_ResourceHandle = 0;
// GLOBAL: FF7 0x009f018c
short g_SuperNova_WhiteFlashAlpha = 0;
// clang-format off
// GLOBAL: FF7 0x009f0190
short g_SuperNova_TimedSpriteFadeTaskParams[3] = {0};
// GLOBAL: FF7 0x009f0198
short g_SuperNova_PulsingSpriteTaskParams[3] = {0};
// GLOBAL: FF7 0x009f01a0
short g_SuperNova_DecelSpriteTaskParams[3] = {0};
// GLOBAL: FF7 0x009f01a8
int g_SuperNova_FadingSpinningTaskParams = 0;
// clang-format on
// GLOBAL: FF7 0x009f01ac
short g_SuperNova_FadingSpinningYawStep = 0;
// clang-format off
// GLOBAL: FF7 0x009f01b0
short g_SuperNova_CounterRotSpriteTaskParams[3] = {0};
// GLOBAL: FF7 0x009f01b8
int g_SuperNova_SineOrientedTaskParams = 0;
unsigned char g_bssPad_009f01bc[4] = {0};
unsigned char g_bssPad_009f01c0[8] = {0};
// GLOBAL: FF7 0x009f01c8
int g_SuperNova_TrailingSpriteTaskParamsA = 0;
unsigned char g_bssPad_009f01cc[4] = {0};
// GLOBAL: FF7 0x009f01d0
int g_SuperNova_TrailingSpriteTaskParamsB = 0;
unsigned char g_bssPad_009f01d4[4] = {0};
// GLOBAL: FF7 0x009f01d8
int g_SuperNova_BillboardSpriteTaskParams = 0;
unsigned char g_bssPad_009f01dc[4] = {0};
// GLOBAL: FF7 0x009f01e0
int g_SuperNova_SineScaledModelTaskParams = 0;
unsigned char g_bssPad_009f01e4[4] = {0};
unsigned char g_bssPad_009f01e8[8] = {0};
// GLOBAL: FF7 0x009f01f0
short g_SuperNova_FixedPoseModelPairTaskParams[3] = {0};
// GLOBAL: FF7 0x009f01f8
int g_SuperNova_ShatteringModel27TaskParams = 0;
unsigned char g_bssPad_009f01fc[4] = {0};
// GLOBAL: FF7 0x009f0200
short g_SuperNova_GrowingTumblingTaskParams[3] = {0};
// GLOBAL: FF7 0x009f0208
short g_SuperNova_ProjectedQuadTaskParams[3] = {0};
// GLOBAL: FF7 0x009f0210
int g_SuperNova_PointFieldBackdropTaskParams = 0;
unsigned char g_bssPad_009f0214[4] = {0};
unsigned char g_bssPad_009f0218[8] = {0};
// GLOBAL: FF7 0x009f0220
int g_SuperNova_InitStateTaskHandle = 0;
// clang-format on



// When the battle scene exists and g_SuperNova_ResourceHandle is zero, destroys its seffect render
// objects, calls BattleStage_FreePartMesh for entries 6/7 and builds weapon/s_nova. Creates
// resource 0x38 with g_SuperNova_ResourceTable metadata, type-zero/default-duration options and
// scene context 0x4C, then loads the eleven retained sound IDs into buffer zero. Otherwise does
// nothing. Destruction precedes resource creation.
// FUNCTION: FF7 0x00439a00
void __cdecl BattleFx_WeaponLoadResSuperNova(void)
{
    GfxModelTableBank *sceneContext;
    GfxResourceRequest requestStorage;
    int kind;
    int pathBuffer[50];
    GfxResourceRequest *pRequest;
    int resourceTable;

    if (g_pBattle3dScene != 0 && g_SuperNova_ResourceHandle == 0) {
        Battle3d_DestroySeffectRenderObjects(((int)g_pBattle3dScene));
        BattleStage_FreePartMesh(6, g_pBattle3dScene->stageId);
        BattleStage_FreePartMesh(7, g_pBattle3dScene->stageId);
        kind = 0x38;
        resourceTable = (int)&g_SuperNova_ResourceTable;
        sceneContext = (GfxModelTableBank *)(g_pBattle3dScene->modelTableBank);
        pRequest = &requestStorage;
        Gfx_InitResourceRequest(pRequest);
        pRequest->groupTag = 0;
        // STRING: FF7 0x007d7df0
        pRequest->resourcePath = BattleFx_BuildResourcePath("weapon/s_nova", (char *)(pathBuffer));
        Gfx_LoadModelTableIfAbsent(kind, resourceTable, pRequest, &g_SuperNova_ResourceHandle, sceneContext);
        SfxLoadIntoBuffer(SFX_ID_LASBOSS_WING, 0);
        SfxLoadIntoBuffer(SFX_ID_LASBOSS_RUMBLE, 0);
        SfxLoadIntoBuffer(SFX_ID_LASBOSS_BEAM, 0);
        SfxLoadIntoBuffer(SFX_ID_EXPLOSION_IMPACT, 0);
        SfxLoadIntoBuffer(0xA3, 0);
        SfxLoadIntoBuffer(SFX_ID_SEPHIROTH_HUM, 0);
        SfxLoadIntoBuffer(SFX_ID_LASBOSS_SHATTER, 0);
        SfxLoadIntoBuffer(SFX_ID_LASBOSS_SHOCK, 0);
        SfxLoadIntoBuffer(SFX_ID_LASBOSS_FLARE, 0);
        SfxLoadIntoBuffer(SFX_ID_GARYOTEN_WIND, 0);
        SfxLoadIntoBuffer(SFX_ID_LASBOSS_FINALE, 0);
    }
}

// A pure forwarder: calls BattleFx_SuperNovaInitState(stateParam1, stateParam2) and returns nothing of its own.
// FUNCTION: FF7 0x00439b71
void __cdecl BattleFx_WeaponEnterSuperNova(int stateParam1, int stateParam2)
{
    BattleFx_SuperNovaInitState(stateParam1, stateParam2);
}

// Stores both arguments, allocates callback BattleFx_SuperNovaWaitForAngleSpreadTask (0x439C6B), builds
// and clears translation of a rotation matrix, loads SNova resources, stores a
// BattleFx_SuperNovaLoadStage57Dat result and render-state pointers, saves ten actor flag bytes as
// words, clears two globals, and sets g_BattleScriptEffectFlag to one.
// FUNCTION: FF7 0x00439b86
void __cdecl BattleFx_SuperNovaInitState(int param1, int param2)
{
    short p;
    int q; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */

    g_SuperNova_StateParam1 = param1;
    g_SuperNova_StateParam2 = param2;
    Battle_AllocateResourceSlot(BattleFx_SuperNovaWaitForAngleSpreadTask);
    RotMatrix(&g_SuperNova_InitStateTaskHandle, &g_SuperNova_CameraEasingState.easedValue);
    g_SuperNova_CameraEasingState.transZ = 0;
    g_SuperNova_CameraEasingState.transY = g_SuperNova_CameraEasingState.transZ;
    g_SuperNova_CameraEasingState.transX = g_SuperNova_CameraEasingState.transY;
    BattleFx_WeaponLoadResSuperNova();
    g_SuperNova_AllocatedHeapBuffer = BattleFx_SuperNovaLoadStage57Dat();
    g_SuperNova_RenderStateBlock = (struct BattleFxSuperNovaPointPrim *)(Gfx_GetPsxPacketScratchPtr());
    g_SuperNova_RenderStateCopy = g_SuperNova_RenderStateBlock;
    g_SuperNova_RenderStatePrev = g_SuperNova_RenderStateCopy;
    for (p = 0; p < 10; p++) {
        g_SuperNova_CameraScriptState[p] = (short)*(unsigned char *)&g_BattleActorRecords[p].drawFlags;
    }
    g_SuperNova_AngleSpreadActive = 0;
    g_SuperNova_AngleSpreadCounter = 0;
    g_BattleScriptEffectFlag = 1;
}

// Returns while paused. Computes the shortest masked twelve-bit angular separation for all three
// pairs among g_BattleStageNodes[1].rotZ, g_BattleStageNodes[2].rotZ and
// g_BattleStageNodes[3].rotZ, counting pairs above 0x100. If any pair exceeds that threshold calls
// BattleFx_SuperNovaSpawnCameraScript with the retained data pointers, schedules BattleFx_SuperNovaMainTask
// and retires the current main slot. Aligned pairs leave the slot active with no counter change.
// FUNCTION: FF7 0x00439c6b
void __cdecl BattleFx_SuperNovaWaitForAngleSpreadTask(void)
{
    BattleTaskSlot *taskSlot;
    short farPairs;
    short spread;
    int diffA;
    int diffB;
    int diffC;

    taskSlot = BATTLE_CURRENT_TASK_SLOT;
    if (g_BattleIsPaused != 0) {
        return;
    }
    farPairs = 0;
    if ((g_BattleStageNodes[1].rotZ & 0xFFF) - (g_BattleStageNodes[2].rotZ & 0xFFF) >= 0) {
        diffA = (g_BattleStageNodes[1].rotZ & 0xFFF) - (g_BattleStageNodes[2].rotZ & 0xFFF);
    } else {
        diffA = -((g_BattleStageNodes[1].rotZ & 0xFFF) - (g_BattleStageNodes[2].rotZ & 0xFFF));
    }
    spread = diffA;
    if (spread > 2048) {
        spread = 4096 - spread;
    }
    if (spread > 256) {
        farPairs++;
    }
    if ((g_BattleStageNodes[1].rotZ & 0xFFF) - (g_BattleStageNodes[3].rotZ & 0xFFF) >= 0) {
        diffB = (g_BattleStageNodes[1].rotZ & 0xFFF) - (g_BattleStageNodes[3].rotZ & 0xFFF);
    } else {
        diffB = -((g_BattleStageNodes[1].rotZ & 0xFFF) - (g_BattleStageNodes[3].rotZ & 0xFFF));
    }
    spread = diffB;
    if (spread > 2048) {
        spread = 4096 - spread;
    }
    if (spread > 256) {
        farPairs++;
    }
    if ((g_BattleStageNodes[2].rotZ & 0xFFF) - (g_BattleStageNodes[3].rotZ & 0xFFF) >= 0) {
        diffC = (g_BattleStageNodes[2].rotZ & 0xFFF) - (g_BattleStageNodes[3].rotZ & 0xFFF);
    } else {
        diffC = -((g_BattleStageNodes[2].rotZ & 0xFFF) - (g_BattleStageNodes[3].rotZ & 0xFFF));
    }
    spread = diffC;
    if (spread > 2048) {
        spread = 4096 - spread;
    }
    if (spread > 256) {
        farPairs++;
    }
    if (farPairs != 0) {
        BattleFx_SuperNovaSpawnCameraScript((int)&g_SuperNova_TaskScriptWords, (int)&g_SuperNova_CameraEasingState.easedValue, g_SuperNova_StateParam2);
        Battle_AllocateResourceSlot(BattleFx_SuperNovaMainTask);
        taskSlot->ownerSlot = BATTLE_TASK_FREE;
    }
}

// Allocates a 0x20-byte resource slot for BattleFx_SuperNovaRunCameraScript and stores scriptWords as its
// script cursor, matrixPtr as its matrix pointer and delay as its attach point.
// FUNCTION: FF7 0x00439ea0
void __cdecl BattleFx_SuperNovaSpawnCameraScript(int scriptWords, int matrixPtr, int delay)
{
    BattleFxSuperNovaCameraScriptState *slot;

    slot = (BattleFxSuperNovaCameraScriptState *)BATTLE_NEW_TASK_SLOT(BattleFx_SuperNovaRunCameraScript);
    slot->scriptCursor = scriptWords;
    slot->matrixPtr = matrixPtr;
    slot->attachPoint = delay;
}

// Interprets two shared position channels from the current main-slot word script. While unpaused
// initializes their counters/attachments once, consumes commands until both channel delays are
// nonzero and selects channel using command mask 0x40, removing masks 0xC0 for dispatch. Commands
// set waits, positions, linear velocity, acceleration, relative normalized travel, interpolated
// travel, actor/bone attachment, screen distance or mode 9; unknown commands retire and return.
// Advances each channel using its mode, with acceleration falling through to velocity, relative
// travel using the other channel position, and mode-5 easing through
// BattleFx_SuperNovaApplyCameraEasing, then decrements both delays. Afterwards, even while paused,
// publishes two output positions unless their mode is 9, either directly or through the slot matrix
// plus optional actor/bone attachment. Zero delays can keep consuming commands and negative delays
// continue decrementing.
// FUNCTION: FF7 0x00439ee0
void __cdecl BattleFx_SuperNovaRunCameraScript(void)
{
    int easedVal;
    BattleFxSuperNovaCameraScriptState *scriptState;
    BattleFxSuperNovaCameraDelta *delta;
    int projFlag;
    int channel;
    short cmd;
    Vec3sPacked *targetVecPtr;
    SVECTOR *workVec;

    scriptState = (BattleFxSuperNovaCameraScriptState *)BATTLE_CURRENT_TASK_SLOT;
    workVec = (SVECTOR *)Gfx_GetPsxScratchpadPtr(0);
    targetVecPtr = (Vec3sPacked *)((int)workVec + 8);
    delta = (BattleFxSuperNovaCameraDelta *)((int)targetVecPtr + 8);
    if (g_BattleIsPaused == 0) {
        if (scriptState->initialized == 0) {
            g_SuperNova_CameraScriptScratchPointC.waiting = 0;
            g_SuperNova_CameraScriptScratchPointA.waiting = 0;
            g_SuperNova_CameraScriptScratchPointD.attachBone = 0xFFFF;
            g_SuperNova_CameraScriptScratchPointB.attachBone = 0xFFFF;
            scriptState->initialized = 1;
        }
        while (g_SuperNova_CameraScriptScratchPointC.waiting == 0 || g_SuperNova_CameraScriptScratchPointA.waiting == 0) {
            cmd = *(short *)scriptState->scriptCursor;
            scriptState->scriptCursor += 2;
            if ((cmd & 0x40) != 0) {
                g_pSuperNovaCameraTrack = (struct BattleFxCameraOrbitState *)&g_SuperNova_CameraScriptScratchPointC;
                g_SuperNova_CameraScriptPointPtr = (struct BattleFxCameraOrbitState *)&g_SuperNova_CameraScriptScratchPointA;
            } else {
                g_pSuperNovaCameraTrack = (struct BattleFxCameraOrbitState *)&g_SuperNova_CameraScriptScratchPointA;
                g_SuperNova_CameraScriptPointPtr = (struct BattleFxCameraOrbitState *)&g_SuperNova_CameraScriptScratchPointC;
            }
            g_pSuperNovaCameraTrack->mode = cmd & ~0xC0;
            switch (g_pSuperNovaCameraTrack->mode) {
            case SUMMON_CAMERA_WAIT:
                g_pSuperNovaCameraTrack->stepCount = BattleFx_SuperNovaReadCameraScriptOperand(&scriptState->scriptCursor);
                break;
            case SUMMON_CAMERA_SET_POSITION:
                g_pSuperNovaCameraTrack->posX = *(short *)scriptState->scriptCursor;
                scriptState->scriptCursor += 2;
                g_pSuperNovaCameraTrack->posY = *(short *)scriptState->scriptCursor;
                scriptState->scriptCursor += 2;
                g_pSuperNovaCameraTrack->posZ = *(short *)scriptState->scriptCursor;
                scriptState->scriptCursor += 2;
                break;
            case SUMMON_CAMERA_MOVE_LINEAR:
                g_pSuperNovaCameraTrack->stepCount = BattleFx_SuperNovaReadCameraScriptOperand(&scriptState->scriptCursor);
                g_pSuperNovaCameraTrack->stepX = (*(short *)scriptState->scriptCursor - g_pSuperNovaCameraTrack->posX) / g_pSuperNovaCameraTrack->stepCount;
                scriptState->scriptCursor += 2;
                g_pSuperNovaCameraTrack->stepY = (*(short *)scriptState->scriptCursor - g_pSuperNovaCameraTrack->posY) / g_pSuperNovaCameraTrack->stepCount;
                scriptState->scriptCursor += 2;
                g_pSuperNovaCameraTrack->stepZ = (*(short *)scriptState->scriptCursor - g_pSuperNovaCameraTrack->posZ) / g_pSuperNovaCameraTrack->stepCount;
                scriptState->scriptCursor += 2;
                break;
            case SUMMON_CAMERA_MOVE_ORBIT:
                workVec->vx = g_SuperNova_CameraScriptPointPtr->posX - g_pSuperNovaCameraTrack->posX;
                workVec->vy = g_SuperNova_CameraScriptPointPtr->posY - g_pSuperNovaCameraTrack->posY;
                workVec->vz = g_SuperNova_CameraScriptPointPtr->posZ - g_pSuperNovaCameraTrack->posZ;
                g_pSuperNovaCameraTrack->progress = SqrtToInt(workVec->vx * workVec->vx + workVec->vy * workVec->vy + workVec->vz * workVec->vz);
                *(Int64Pair *)&g_pSuperNovaCameraTrack->deltaX = *(Int64Pair *)&g_pSuperNovaCameraTrack->posX;
                g_pSuperNovaCameraTrack->stepCount = BattleFx_SuperNovaReadCameraScriptOperand(&scriptState->scriptCursor);
                workVec->vx = *(short *)scriptState->scriptCursor;
                scriptState->scriptCursor += 2;
                workVec->vy = *(short *)scriptState->scriptCursor;
                scriptState->scriptCursor += 2;
                workVec->vz = *(short *)scriptState->scriptCursor;
                scriptState->scriptCursor += 2;
                g_pSuperNovaCameraTrack->stepX = (workVec->vx - g_pSuperNovaCameraTrack->posX) / g_pSuperNovaCameraTrack->stepCount;
                g_pSuperNovaCameraTrack->stepY = (workVec->vy - g_pSuperNovaCameraTrack->posY) / g_pSuperNovaCameraTrack->stepCount;
                g_pSuperNovaCameraTrack->stepZ = (workVec->vz - g_pSuperNovaCameraTrack->posZ) / g_pSuperNovaCameraTrack->stepCount;
                switch (g_SuperNova_CameraScriptPointPtr->mode) {
                case SUMMON_CAMERA_MOVE_LINEAR:
                    targetVecPtr->vx = g_SuperNova_CameraScriptPointPtr->posX + g_SuperNova_CameraScriptPointPtr->stepX * g_SuperNova_CameraScriptPointPtr->stepCount;
                    targetVecPtr->vy = g_SuperNova_CameraScriptPointPtr->posY + g_SuperNova_CameraScriptPointPtr->stepY * g_SuperNova_CameraScriptPointPtr->stepCount;
                    targetVecPtr->vz = g_SuperNova_CameraScriptPointPtr->posZ + g_SuperNova_CameraScriptPointPtr->stepZ * g_SuperNova_CameraScriptPointPtr->stepCount;
                    break;
                default:
                    targetVecPtr->vx = g_SuperNova_CameraScriptPointPtr->posX;
                    targetVecPtr->vy = g_SuperNova_CameraScriptPointPtr->posY;
                    targetVecPtr->vz = g_SuperNova_CameraScriptPointPtr->posZ;
                }
                workVec->vx -= targetVecPtr->vx;
                workVec->vy -= targetVecPtr->vy;
                workVec->vz -= targetVecPtr->vz;
                g_pSuperNovaCameraTrack->stepSize = (SqrtToInt(workVec->vx * workVec->vx + workVec->vy * workVec->vy + workVec->vz * workVec->vz) - g_pSuperNovaCameraTrack->progress) / g_pSuperNovaCameraTrack->stepCount;
                break;
            case SUMMON_CAMERA_MOVE_ACCEL:
                g_pSuperNovaCameraTrack->stepCount = BattleFx_SuperNovaReadCameraScriptOperand(&scriptState->scriptCursor);
                workVec->vx = *(short *)scriptState->scriptCursor - g_pSuperNovaCameraTrack->posX;
                scriptState->scriptCursor += 2;
                workVec->vy = *(short *)scriptState->scriptCursor - g_pSuperNovaCameraTrack->posY;
                scriptState->scriptCursor += 2;
                workVec->vz = *(short *)scriptState->scriptCursor - g_pSuperNovaCameraTrack->posZ;
                scriptState->scriptCursor += 2;
                g_pSuperNovaCameraTrack->deltaX = (workVec->vx - g_pSuperNovaCameraTrack->stepX * g_pSuperNovaCameraTrack->stepCount << 1) / (g_pSuperNovaCameraTrack->stepCount * g_pSuperNovaCameraTrack->stepCount);
                g_pSuperNovaCameraTrack->deltaY = (workVec->vy - g_pSuperNovaCameraTrack->stepY * g_pSuperNovaCameraTrack->stepCount << 1) / (g_pSuperNovaCameraTrack->stepCount * g_pSuperNovaCameraTrack->stepCount);
                g_pSuperNovaCameraTrack->deltaZ = (workVec->vz - g_pSuperNovaCameraTrack->stepZ * g_pSuperNovaCameraTrack->stepCount << 1) / (g_pSuperNovaCameraTrack->stepCount * g_pSuperNovaCameraTrack->stepCount);
                break;
            case SUMMON_CAMERA_MOVE_EASED:
                g_pSuperNovaCameraTrack->stepCount = BattleFx_SuperNovaReadCameraScriptOperand(&scriptState->scriptCursor);
                g_pSuperNovaCameraTrack[1].mode = *(short *)scriptState->scriptCursor;
                scriptState->scriptCursor += 2;
                g_pSuperNovaCameraTrack->progress = 0;
                g_pSuperNovaCameraTrack->stepSize = 4096 / g_pSuperNovaCameraTrack->stepCount;
                g_pSuperNovaCameraTrack->deltaX = g_pSuperNovaCameraTrack->posX;
                g_pSuperNovaCameraTrack->deltaY = g_pSuperNovaCameraTrack->posY;
                g_pSuperNovaCameraTrack->deltaZ = g_pSuperNovaCameraTrack->posZ;
                g_pSuperNovaCameraTrack->stepX = *(short *)scriptState->scriptCursor - g_pSuperNovaCameraTrack->posX;
                scriptState->scriptCursor += 2;
                g_pSuperNovaCameraTrack->stepY = *(short *)scriptState->scriptCursor - g_pSuperNovaCameraTrack->posY;
                scriptState->scriptCursor += 2;
                g_pSuperNovaCameraTrack->stepZ = *(short *)scriptState->scriptCursor - g_pSuperNovaCameraTrack->posZ;
                scriptState->scriptCursor += 2;
                break;
            case SUMMON_CAMERA_ATTACH_BONE:
                if ((g_pSuperNovaCameraTrack->attachPoint = *(*(short **)&scriptState->scriptCursor)++) == 0) {
                    g_pSuperNovaCameraTrack->attachPoint = scriptState->attachPoint;
                }
                g_pSuperNovaCameraTrack->attachIndex = *(short *)scriptState->scriptCursor;
                scriptState->scriptCursor += 2;
                break;
            case SUMMON_CAMERA_DETACH:
                g_pSuperNovaCameraTrack->attachPoint = 0xFFFF;
                break;
            case SUMMON_CAMERA_WAIT_NO_WRITEBACK:
                g_pSuperNovaCameraTrack->stepCount = BattleFx_SuperNovaReadCameraScriptOperand(&scriptState->scriptCursor);
                break;
            case SUMMON_CAMERA_SET_SCRIPT_VALUE:
                g_BattleCameraScriptValue = *(short *)scriptState->scriptCursor;
                scriptState->scriptCursor += 2;
                break;
            default:
                scriptState->ownerSlot = BATTLE_TASK_FREE;
                return;
            }
        }
        g_pSuperNovaCameraTrack = (struct BattleFxCameraOrbitState *)&g_SuperNova_CameraScriptScratchPointC;
        g_SuperNova_CameraScriptPointPtr = (struct BattleFxCameraOrbitState *)&g_SuperNova_CameraScriptScratchPointA;
        for (channel = 0; channel < 2; channel++) {
            switch (g_pSuperNovaCameraTrack->mode) {
            case SUMMON_CAMERA_WAIT:
                break;
            case SUMMON_CAMERA_MOVE_ACCEL:
                g_pSuperNovaCameraTrack->stepX += g_pSuperNovaCameraTrack->deltaX;
                g_pSuperNovaCameraTrack->stepY += g_pSuperNovaCameraTrack->deltaY;
                g_pSuperNovaCameraTrack->stepZ += g_pSuperNovaCameraTrack->deltaZ;
            case SUMMON_CAMERA_MOVE_LINEAR:
                g_pSuperNovaCameraTrack->posX += g_pSuperNovaCameraTrack->stepX;
                g_pSuperNovaCameraTrack->posY += g_pSuperNovaCameraTrack->stepY;
                g_pSuperNovaCameraTrack->posZ += g_pSuperNovaCameraTrack->stepZ;
                break;
            case SUMMON_CAMERA_MOVE_ORBIT:
                g_pSuperNovaCameraTrack->deltaX += g_pSuperNovaCameraTrack->stepX;
                g_pSuperNovaCameraTrack->deltaY += g_pSuperNovaCameraTrack->stepY;
                g_pSuperNovaCameraTrack->deltaZ += g_pSuperNovaCameraTrack->stepZ;
                g_pSuperNovaCameraTrack->progress += g_pSuperNovaCameraTrack->stepSize;
                delta->deltaX = g_SuperNova_CameraScriptPointPtr->posX - g_pSuperNovaCameraTrack->deltaX;
                delta->deltaY = g_SuperNova_CameraScriptPointPtr->posY - g_pSuperNovaCameraTrack->deltaY;
                delta->deltaZ = g_SuperNova_CameraScriptPointPtr->posZ - g_pSuperNovaCameraTrack->deltaZ;
                VectorNormalToSVector((int *)delta, (short *)workVec);
                g_pSuperNovaCameraTrack->posX = g_SuperNova_CameraScriptPointPtr->posX - (workVec->vx * g_pSuperNovaCameraTrack->progress >> 12);
                g_pSuperNovaCameraTrack->posY = g_SuperNova_CameraScriptPointPtr->posY - (workVec->vy * g_pSuperNovaCameraTrack->progress >> 12);
                g_pSuperNovaCameraTrack->posZ = g_SuperNova_CameraScriptPointPtr->posZ - (workVec->vz * g_pSuperNovaCameraTrack->progress >> 12);
                break;
            case SUMMON_CAMERA_MOVE_EASED:
                g_pSuperNovaCameraTrack->progress += g_pSuperNovaCameraTrack->stepSize;
                easedVal = g_pSuperNovaCameraTrack->progress;
                easedVal = BattleFx_SuperNovaApplyCameraEasing(easedVal, g_pSuperNovaCameraTrack[1].mode);
                g_pSuperNovaCameraTrack->posX = g_pSuperNovaCameraTrack->deltaX + (g_pSuperNovaCameraTrack->stepX * easedVal >> 12);
                g_pSuperNovaCameraTrack->posY = g_pSuperNovaCameraTrack->deltaY + (g_pSuperNovaCameraTrack->stepY * easedVal >> 12);
                g_pSuperNovaCameraTrack->posZ = g_pSuperNovaCameraTrack->deltaZ + (g_pSuperNovaCameraTrack->stepZ * easedVal >> 12);
            }
            (g_pSuperNovaCameraTrack->stepCount)--;
            g_pSuperNovaCameraTrack = (struct BattleFxCameraOrbitState *)&g_SuperNova_CameraScriptScratchPointA;
            g_SuperNova_CameraScriptPointPtr = (struct BattleFxCameraOrbitState *)&g_SuperNova_CameraScriptScratchPointC;
        }
    }
    if (scriptState->matrixPtr != 0) {
        if (g_SuperNova_CameraScriptScratchPointC.status != SUMMON_CAMERA_WAIT_NO_WRITEBACK) {
            SetRotMatrix((void *)scriptState->matrixPtr);
            SetTransMatrix((void *)scriptState->matrixPtr);
            if (g_SuperNova_CameraScriptScratchPointD.attachBone == -1) {
                RotTransPoint(&g_SuperNova_CameraScriptRotTransResultB, (int *)delta, &projFlag);
                g_BattleCameraPosition.cameraPosX = *(short *)&delta->deltaX;
                g_BattleCameraPosition.cameraPosY = *(short *)&delta->deltaY;
                g_BattleCameraPosZ = *(short *)&delta->deltaZ;
            } else {
                RotateSVectorByInstalledMatrix(&g_SuperNova_CameraScriptRotTransResultB, delta);
                if (g_SuperNova_CameraScriptScratchPointD.boneIdx != -1) {
                    Battle_GetBoneWorldPos(g_SuperNova_CameraScriptScratchPointD.attachBone, g_SuperNova_CameraScriptScratchPointD.boneIdx, (short *)workVec);
                } else {
                    workVec->vx = g_BattleActorRecords[g_SuperNova_CameraScriptScratchPointD.attachBone].posX;
                    workVec->vy = g_BattleActorRecords[g_SuperNova_CameraScriptScratchPointD.attachBone].posY;
                    workVec->vz = g_BattleActorRecords[g_SuperNova_CameraScriptScratchPointD.attachBone].posZ;
                }
                g_BattleCameraPosition.cameraPosX = delta->deltaX + workVec->vx;
                g_BattleCameraPosition.cameraPosY = delta->deltaY + workVec->vy;
                g_BattleCameraPosZ = delta->deltaZ + workVec->vz;
                SetRotMatrix((void *)scriptState->matrixPtr);
                SetTransMatrix((void *)scriptState->matrixPtr);
            }
        }
        if (g_SuperNova_CameraScriptScratchPointA.status != SUMMON_CAMERA_WAIT_NO_WRITEBACK) {
            if (g_SuperNova_CameraScriptScratchPointB.attachBone == -1) {
                RotTransPoint(&g_SuperNova_CameraScriptRotTransResultA, (int *)delta, &projFlag);
                g_BattleCameraFocalPoint.focalPointX = *(short *)&delta->deltaX;
                g_BattleCameraFocalPoint.focalPointY = *(short *)&delta->deltaY;
                g_BattleCameraFocusZ = *(short *)&delta->deltaZ;
            } else {
                RotateSVectorByInstalledMatrix(&g_SuperNova_CameraScriptRotTransResultA, delta);
                if (g_SuperNova_CameraScriptScratchPointB.boneIdx != -1) {
                    Battle_GetBoneWorldPos(g_SuperNova_CameraScriptScratchPointB.attachBone, g_SuperNova_CameraScriptScratchPointB.boneIdx, (short *)workVec);
                } else {
                    workVec->vx = g_BattleActorRecords[g_SuperNova_CameraScriptScratchPointB.attachBone].posX;
                    workVec->vy = g_BattleActorRecords[g_SuperNova_CameraScriptScratchPointB.attachBone].posY;
                    workVec->vz = g_BattleActorRecords[g_SuperNova_CameraScriptScratchPointB.attachBone].posZ;
                }
                g_BattleCameraFocalPoint.focalPointX = delta->deltaX + workVec->vx;
                g_BattleCameraFocalPoint.focalPointY = delta->deltaY + workVec->vy;
                g_BattleCameraFocusZ = delta->deltaZ + workVec->vz;
            }
        }
    } else {
        if (g_SuperNova_CameraScriptScratchPointC.status != SUMMON_CAMERA_WAIT_NO_WRITEBACK) {
            *(int *)&g_BattleCameraPosition = g_SuperNova_CameraScriptRotTransResultB;
            *(int *)&g_BattleCameraPosZ = g_SuperNova_CameraScriptEyeZ;
        }
        if (g_SuperNova_CameraScriptScratchPointA.status != SUMMON_CAMERA_WAIT_NO_WRITEBACK) {
            *(int *)&g_BattleCameraFocalPoint = g_SuperNova_CameraScriptRotTransResultA;
            *(int *)&g_BattleCameraFocusZ = g_SuperNova_CameraScriptTargetZ;
        }
    }
}

// Fetches the next operand from a bytecode stream: reads the short at the pointer stored at *pScriptPtr,
// advances that stored pointer by 2, and if the value is negative uses its negation minus one as
// an index into g_SuperNova_CameraScriptOperands, returning that entry instead. A non-negative value is
// returned as an immediate.
// FUNCTION: FF7 0x0043ae02
short __cdecl BattleFx_SuperNovaReadCameraScriptOperand(void *pScriptPtr)
{
    int val;

    val = *(short *)((char *)*(int *)pScriptPtr);
    *(int *)pScriptPtr += 2;
    if (val < 0) {
        val = g_SuperNova_CameraScriptOperands[-val - 1];
    }
    return (short)val;
}

// Repeatedly applies SinFixed(value divided by four) for the magnitude of easingParam shifted eight,
// using complemented input/output when easingParam is nonpositive; blends the transformed and original
// value using weight (easingParam low byte plus one) and returns the eight-bit-shifted result.
// FUNCTION: FF7 0x0043ae3c
int __cdecl BattleFx_SuperNovaApplyCameraEasing(int value, int easingParam)
{
    int iteration;
    int origValue;
    int passCount;

    origValue = value;
    if (easingParam > 0) {
        passCount = easingParam >> 8;
        for (iteration = 0; iteration < passCount; iteration++) {
            value = SinFixed(value / 4);
        }
    } else {
        easingParam = -easingParam;
        passCount = easingParam >> 8;
        value = 0x1000 - value;
        for (iteration = 0; iteration < passCount; iteration++) {
            value = SinFixed(value / 4);
        }
        value = 0x1000 - value;
    }
    passCount = (easingParam & 0xFF) + 1;
    value = value * passCount + origValue * (0x100 - passCount) >> 8;
    return value;
}
int __cdecl TransformVectorToInt16(void *matrix, void *input, void *output);
// External views of storage defined elsewhere.

/* Wave 4 Owned Global Compatibility Bridge */

// Empty conditions preserve VC5 register choices without emitting instructions.
// Keep the signed remainder by one: /Od emits the original CDQ/XOR/SUB sequence.
// FUNCTION: FF7 0x0043af1b
void __cdecl BattleFx_SuperNovaMainTask(void)
{
#pragma pack(push, 1)
    /* The prologue reserves 336 bytes. Locals by stack slot: see FRAME UNION in lib/codegen.h.
     * The unaccessed interval is retained; its original local types are unknown. */
    union {
        unsigned char storage[336];
        Vec3sPacked rotation;
        struct { unsigned char pad_to_C[0xC]; Vec3sPacked vec; };
        struct { unsigned char pad_to_14[0x14]; PsxMatrix matrix; };
        struct { unsigned char pad_to_134[0x134]; BattleFxSuperNovaState *slot; };
        struct { unsigned char pad_to_13C[0x13C]; short actorIndex; };
        struct { unsigned char pad_to_144[0x144]; BattleFxSuperNovaTaskState *task; };
        struct { unsigned char pad_to_148[0x148]; short waitFrames; };
        struct { unsigned char pad_to_14C[0x14C]; short frameNumber; };
    } frame;
#pragma pack(pop)

    frame.task = (BattleFxSuperNovaTaskState *)BATTLE_CURRENT_TASK_SLOT;
    if (g_BattleIsPaused != 0) {
        return;
    }
    frame.frameNumber = frame.task->counter - 1;
    frame.frameNumber = frame.frameNumber;
    if (frame.frameNumber < 20) {
        if (frame.frameNumber == 1) {
            Battle_DispatchSfxOpcodeDirect(SOUND_SFX_PLAY_CH1, 0x40, 0x29);
        }
        if (frame.frameNumber == 0) {
            g_SuperNova_ActiveTriangleSubBufferPtr = g_SuperNova_RankedTriangleSubBuffer1;
            g_SuperNova_ActiveTriangleBufferPtr = g_SuperNova_RankedTriangleSubBuffer2;
            g_SuperNova_ActiveMeshIndicesPtr = (struct BattleFxSuperNovaDisplacement2 *)&g_SuperNova_RankedTriangleSubMeshIndices1;
            g_SuperNova_TriangleRecordsBuffer = (struct BattleFxShatterMeshDelta *)&g_SuperNova_RankedTriangleSubMeshIndices2;
            g_BattleActorRecords[g_SuperNova_StateParam2].stateFlags = g_BattleActorRecords[g_SuperNova_StateParam2].stateFlags | 2;
        }
        if (frame.frameNumber == 1) {
            frame.vec.vx = 0;
            frame.vec.vy = 0;
            frame.vec.vz = 0x8300;
            BattleFx_SuperNovaBeginTriangleRanking(g_SuperNova_AllocatedHeapBuffer + (*(int *)((char *)g_SuperNova_AllocatedHeapBuffer + 0x1C) & 0x7FFFFFFF), &frame.vec);
        }
        if (REG_ALLOC_HINT) {
        }
        if (frame.frameNumber == 19) {
            g_BattleStageHideFlags |= 7;
        }
    } else {
        frame.frameNumber -= 20;
        if (frame.frameNumber < 60) {
            if (frame.frameNumber == 0) {
                Battle_DispatchSfxOpcodeDirect(SOUND_SFX_PLAY_1, 0x40, 0x2E4);
                Battle_DispatchSfxOpcodeDirect(SOUND_SFX_PLAY_CH1, 0x40, 0x1F7);
                Battle_DispatchSfxOpcodeDirect(SOUND_SFX_PLAY_CH2, 0x40, 0x2A4);
            }
            if (frame.frameNumber == 0) {
                frame.slot = (BattleFxSuperNovaState *)BATTLE_NEW_TASK_SLOT(Battle3d_EffectSpinStageNode3Task);
                BattleFx_SuperNovaInitPointField();
                Battle_AllocateResourceSlot(BattleFx_SuperNovaDrawPointFieldTask);
                g_SuperNova_AngleSpreadActive = 1;
                frame.slot = (BattleFxSuperNovaState *)BATTLE_NEW_TASK_SLOT(BattleFx_SuperNovaPointFieldBackdropModelTask);
                frame.slot->velocityX = 0;
                frame.slot->velocityY = 0;
                frame.slot->velocityZ = 0;
                frame.slot = (BattleFxSuperNovaState *)BATTLE_NEW_TASK_SLOT(BattleFx_SuperNovaProjectedQuadTask);
                frame.slot->velocityX = 3000;
                frame.slot->velocityY = 0;
                frame.slot->velocityZ = 3000;
                frame.slot->timer = 0;
                frame.slot = (BattleFxSuperNovaState *)BATTLE_NEW_TASK_SLOT(BattleFx_SuperNovaProjectedQuadTask);
                frame.slot->velocityX = 0xF830;
                frame.slot->velocityY = 0;
                frame.slot->velocityZ = 0xF830;
                frame.slot->timer = 1;
            }
        } else {
            frame.frameNumber -= 60;
            if (frame.frameNumber < 20) {
                if (frame.frameNumber == 19) {
                    for (frame.actorIndex = 0; frame.actorIndex < 10; frame.actorIndex++) {
                        g_BattleActorRecords[frame.actorIndex].drawFlags |= 6;
                    }
                }
            } else {
                frame.frameNumber -= 20;
                if (frame.frameNumber < 60) {
                    if (frame.frameNumber == 10) {
                        Battle_DispatchSfxOpcodeDirect(SOUND_SFX_PLAY_CH1, 0x40, 0x2D4);
                    }
                    if (frame.frameNumber == 10) {
                        frame.slot = (BattleFxSuperNovaState *)BATTLE_NEW_TASK_SLOT(BattleFx_SuperNovaRisingFadingSpriteTask);
                        frame.slot->velocityX = 0;
                        frame.slot->velocityY = 400;
                        frame.slot->velocityZ = 4000;
                    }
                } else {
                    frame.frameNumber -= 60;
                    if (frame.frameNumber < 75) {
                        if (frame.frameNumber == 0) {
                            Battle_DispatchSfxOpcodeDirect(SOUND_SFX_PLAY_CH1, 0x40, 0x2A8);
                        }
                        if (frame.frameNumber == 0) {
                            frame.slot = (BattleFxSuperNovaState *)BATTLE_NEW_TASK_SLOT(BattleFx_SuperNovaDeceleratingSpriteEmitterTask);
                            frame.slot->timer = 0;
                        }
                        if (frame.frameNumber == 50) {
                            frame.slot = (BattleFxSuperNovaState *)BATTLE_NEW_TASK_SLOT(BattleFx_SuperNovaPulsingSpriteEmitterTask);
                            frame.slot->timer = 0;
                        }
                    } else {
                        frame.frameNumber -= 75;
                        if (frame.frameNumber < 90) {
                            if (frame.frameNumber == 0) {
                                Battle_DispatchSfxOpcodeDirect(SOUND_SFX_PLAY_CH2, 0x40, 0x132);
                            }
                            if (frame.frameNumber == 0) {
                                frame.slot = (BattleFxSuperNovaState *)BATTLE_NEW_TASK_SLOT(BattleFx_SuperNovaTimedSpriteFadeTask);
                                frame.slot->velocityX = 0xFD44;
                                frame.slot->velocityY = 0xFE70;
                                frame.slot->velocityZ = 4000;
                                frame.slot->timer = 0;
                                frame.slot->duration = 30;
                            }
                            if (frame.frameNumber == 30) {
                                frame.slot = (BattleFxSuperNovaState *)BATTLE_NEW_TASK_SLOT(BattleFx_SuperNovaTimedSpriteFadeTask);
                                frame.slot->velocityX = 0;
                                frame.slot->velocityY = 100;
                                frame.slot->velocityZ = 4000;
                                frame.slot->timer = 1;
                                frame.slot->duration = 30;
                            }
                            if (frame.frameNumber == 0) {
                                frame.slot = (BattleFxSuperNovaState *)BATTLE_NEW_TASK_SLOT(BattleFx_SuperNovaSpinningModelPairTask);
                                frame.slot->velocityX = 0;
                                frame.slot->velocityY = 0xEC78;
                                frame.slot->velocityZ = 0xD8F0;
                                frame.slot->angleX = 0xFFFF;
                                frame.slot->angleY = 0x1B;
                                frame.slot->spinRate = 0xFFCA;
                                g_SuperNova_InitialScaleX = 0x1000 /* 1.0 */;
                                g_SuperNova_InitialScaleY = 0x1000 /* 1.0 */;
                                g_SuperNova_InitialScaleZ = 0;
                                g_SuperNova_InitialStepX = 4096;
                                g_SuperNova_InitialStepY = 4096;
                                g_SuperNova_InitialStepZ = 4096;
                                frame.slot->phase = 0x5A;
                            }
                        } else {
                            frame.frameNumber -= 90;
                            if (frame.frameNumber < 135) {
                                if (frame.frameNumber == 0) {
                                    Battle_DispatchSfxOpcodeDirect(SOUND_SFX_PLAY_CH3, 0x40, 0x28C);
                                }
                                if (frame.frameNumber == 15) {
                                    Battle_DispatchSfxOpcodeDirect(SOUND_SFX_PLAY_CH1, 0x40, 0x132);
                                }
                                if (frame.frameNumber == 115) {
                                    Battle_DispatchSfxOpcodeDirect(SOUND_SFX_PLAY_CH1, 0x40, 0x130);
                                }
                                if (frame.frameNumber == 0) {
                                    frame.slot = (BattleFxSuperNovaState *)BATTLE_NEW_TASK_SLOT(BattleFx_SuperNovaGrowingTumblingModelTask);
                                    g_SuperNova_BaseRotationAngles.angleX = 0x100 /* 22.5 deg */;
                                    g_SuperNova_BaseRotationAngles.angleY = 0;
                                    g_SuperNova_BaseRotationAngles.angleZ = 0;
                                    frame.slot->velocityX = 0;
                                    frame.slot->velocityY = 0;
                                    frame.slot->velocityZ = 0xB1E0;
                                    frame.slot->angleX = 0;
                                    frame.slot->angleY = 0;
                                    frame.slot->spinRate = 0x800 /* 180 deg */;
                                    frame.slot = (BattleFxSuperNovaState *)BATTLE_NEW_TASK_SLOT(BattleFx_SuperNovaSpinningModelPairTask);
                                    frame.slot->velocityX = 0xFF6A;
                                    frame.slot->velocityY = 0xF60A;
                                    frame.slot->velocityZ = 0xC5CC;
                                    frame.slot->angleX = 0xFFFF;
                                    frame.slot->angleY = 0x1B;
                                    frame.slot->spinRate = 0xFFCA;
                                    g_SuperNova_InitialScaleX = 0x1000 /* 1.0 */;
                                    g_SuperNova_InitialScaleY = 0x1000 /* 1.0 */;
                                    g_SuperNova_InitialScaleZ = 0x1000 /* 1.0 */;
                                    g_SuperNova_InitialStepX = 0;
                                    g_SuperNova_InitialStepY = 0;
                                    g_SuperNova_InitialStepZ = 0;
                                    frame.slot->phase = 0x5A;
                                }
                                if (frame.frameNumber == 115) {
                                    frame.slot = (BattleFxSuperNovaState *)BATTLE_NEW_TASK_SLOT(BattleFx_SuperNovaWhiteFlashPulseTask);
                                    frame.slot->timer = 60;
                                }
                            } else {
                                frame.frameNumber -= 135;
                                if (frame.frameNumber < 20) {
                                    if (REG_ALLOC_HINT) {
                                    }
                                    if (frame.frameNumber == 9) {
                                        g_SuperNova_ModelDrawRequestResource09.modelGroup = Gfx_ModelTableGetRenderObject(9, g_SuperNova_ResourceHandle);
                                        g_SuperNova_ActiveVertexRecordsAPtr = g_SuperNova_JupiterVertexRecordsA;
                                        g_SuperNova_ActiveVertexRecordsBPtr = g_SuperNova_JupiterVertexRecordsB;
                                        g_SuperNova_MorphBlendOffset = 0;
                                        if (g_SuperNova_ModelDrawRequestResource09.modelGroup != 0) {
                                            Gfx_ForEachPolygonSetPart((DxGroupPartCallback)BattleFx_SuperNovaBlendPolygonPartPositionFixed8, *(int *)((char *)g_SuperNova_ModelDrawRequestResource09.modelGroup + 4));
                                        }
                                    }
                                } else {
                                    if (REG_ALLOC_HINT) {
                                    }
                                    if (REG_ALLOC_HINT) {
                                    }
                                    frame.frameNumber -= 20;
                                    if (frame.frameNumber < 85) {
                                        if (frame.frameNumber == 0) {
                                            Battle_DispatchSfxOpcodeDirect(SOUND_SFX_PLAY_1, 0x40, 0x2E5);
                                        }
                                        if (frame.frameNumber == 30) {
                                            Battle_DispatchSfxOpcodeDirect(SOUND_SFX_PLAY_CH1, 0x40, 0x1B5);
                                        }
                                        if (frame.frameNumber == 50) {
                                            Battle_DispatchSfxOpcodeDirect(SOUND_SFX_PLAY_CH1, 0x40, 0x291);
                                        }
                                        if (frame.frameNumber == 0) {
                                            g_SuperNova_ActiveTriangleSubBufferPtr = g_SuperNova_RankedTriangleBuffer1;
                                            g_SuperNova_ActiveTriangleBufferPtr = g_SuperNova_RankedTriangleBuffer2;
                                            g_SuperNova_ActiveMeshIndicesPtr = (struct BattleFxSuperNovaDisplacement2 *)&g_SuperNova_RankedTriangleMeshIndices1;
                                            g_SuperNova_TriangleRecordsBuffer = (struct BattleFxShatterMeshDelta *)&g_SuperNova_RankedTriangleMeshIndices2;
                                            frame.slot = (BattleFxSuperNovaState *)BATTLE_NEW_TASK_SLOT(BattleFx_SuperNovaShatteringModel27Task);
                                            frame.slot->velocityX = 0;
                                            frame.slot->velocityY = 0;
                                            frame.slot->velocityZ = 0;
                                            frame.vec.vx = 0;
                                            frame.vec.vy = 0;
                                            frame.vec.vz = 10000;
                                            BattleFx_SuperNovaBeginTriangleRanking((int)&g_SuperNova_TriangleMeshResource27, &frame.vec);
                                            frame.slot = (BattleFxSuperNovaState *)BATTLE_NEW_TASK_SLOT(BattleFx_SuperNovaSpinningModelPairTask);
                                            frame.slot->velocityX = 0;
                                            frame.slot->velocityY = 0;
                                            frame.slot->velocityZ = 12000;
                                            frame.slot->angleX = 0;
                                            frame.slot->angleY = 0;
                                            frame.slot->spinRate = 0xFF10;
                                            frame.slot->phase = 0x55;
                                            g_SuperNova_InitialScaleX = 0x3F00 /* 3.9375 */;
                                            g_SuperNova_InitialScaleY = 0x3F00 /* 3.9375 */;
                                            g_SuperNova_InitialScaleZ = 0x3F00 /* 3.9375 */;
                                            g_SuperNova_InitialStepX = 0;
                                            g_SuperNova_InitialStepY = 0;
                                            g_SuperNova_InitialStepZ = 0;
                                        }
                                        if (frame.frameNumber == 20) {
                                            frame.slot = (BattleFxSuperNovaState *)BATTLE_NEW_TASK_SLOT(BattleFx_SuperNovaFadingSpriteBlendTask);
                                            frame.slot->velocityX = 500;
                                            frame.slot->velocityY = 200;
                                            frame.slot->velocityZ = 4000;
                                            frame.slot->timer = 0;
                                        }
                                        if (frame.frameNumber == 50) {
                                            frame.slot = (BattleFxSuperNovaState *)BATTLE_NEW_TASK_SLOT(BattleFx_SuperNovaSineScaledModelWithShortTask);
                                            frame.slot->velocityX = 0;
                                            frame.slot->velocityY = 0;
                                            frame.slot->velocityZ = 0;
                                            frame.slot->scale = 0x3000 /* 3.0 */;
                                        }
                                    } else {
                                        if (REG_ALLOC_HINT) {
                                        }
                                        if (REG_ALLOC_HINT) {
                                        }
                                        frame.frameNumber -= 85;
                                        if (frame.frameNumber < 50) {
                                            if (frame.frameNumber == 0) {
                                                Battle_DispatchSfxOpcodeDirect(SOUND_SFX_PLAY_CH1, 0x40, 0x6F);
                                            }
                                            if (frame.frameNumber == 0) {
                                                frame.slot = (BattleFxSuperNovaState *)BATTLE_NEW_TASK_SLOT(BattleFx_SuperNovaFixedPoseModelPairTask);
                                                frame.slot->velocityX = 0;
                                                frame.slot->velocityY = 0;
                                                frame.slot->velocityZ = 0;
                                            }
                                            if (frame.frameNumber == 0) {
                                                frame.slot = (BattleFxSuperNovaState *)BATTLE_NEW_TASK_SLOT(BattleFx_SuperNovaFadingSpriteBlendTask);
                                                frame.slot->velocityX = 500;
                                                frame.slot->velocityY = 200;
                                                frame.slot->velocityZ = 4000;
                                                frame.slot->timer = 1;
                                            }
                                        } else {
                                            if (REG_ALLOC_HINT) {
                                            }
                                            if (REG_ALLOC_HINT) {
                                            }
                                            frame.frameNumber -= 50;
                                            if (frame.frameNumber < 95) {
                                                if (frame.frameNumber == 40) {
                                                    Battle_DispatchSfxOpcodeDirect(SOUND_SFX_PLAY_CH1, 0x40, 0x1B5);
                                                }
                                                if (frame.frameNumber == 70 || (frame.frameNumber == 75 || frame.frameNumber == 80)) {
                                                    Battle_DispatchSfxOpcodeDirect(SOUND_SFX_PLAY_CH1, 0x40, 0xFA);
                                                }
                                                if (frame.frameNumber == 0) {
                                                    frame.slot = (BattleFxSuperNovaState *)BATTLE_NEW_TASK_SLOT(BattleFx_SuperNovaFixedPosePreloadedModelTask);
                                                    frame.slot->velocityX = 0;
                                                    frame.slot->velocityY = 0;
                                                    frame.slot->velocityZ = 0;
                                                    frame.rotation.vx = 0;
                                                    frame.rotation.vy = 0;
                                                    frame.rotation.vz = 0x100 /* 22.5 deg */;
                                                    RotMatrixXYZ(&frame.rotation, &frame.matrix);
                                                    frame.slot = (BattleFxSuperNovaState *)BATTLE_NEW_TASK_SLOT(BattleFx_SuperNovaFixedPoseModel4Task);
                                                    frame.vec.vx = 2000;
                                                    frame.vec.vy = 0;
                                                    frame.vec.vz = 0;
                                                    TransformVectorToInt16(&frame.matrix, &frame.vec, &frame.vec);
                                                    frame.slot->velocityX = frame.vec.vx;
                                                    frame.slot->velocityY = frame.vec.vy;
                                                    frame.slot->velocityZ = frame.vec.vz + 2000;
                                                    for (frame.actorIndex = 0; frame.actorIndex < 32; frame.actorIndex++) {
                                                        frame.slot = (BattleFxSuperNovaState *)BATTLE_NEW_TASK_SLOT(BattleFx_SuperNovaVariantModelHandoffTask);
                                                        frame.slot->velocityX = frame.actorIndex * 130 - 580;
                                                        frame.slot->velocityY = (rand() % 500) * 2 - 500;
                                                        frame.slot->velocityZ = (rand() % 2500) * 2 + 1000;
                                                        frame.slot->angleX = rand() % 0x400;
                                                        frame.slot->angleY = rand() % 0x400;
                                                        frame.slot->spinRate = rand() % 0x400;
                                                        TransformVectorToInt16(&frame.matrix, &frame.slot->velocityX, &frame.slot->velocityX);
                                                        frame.slot->timer = rand() % 3;
                                                        frame.slot->phase = (frame.actorIndex * 0x18 >> 4) + 0x2D;
                                                    }
                                                    frame.slot = (BattleFxSuperNovaState *)BATTLE_NEW_TASK_SLOT(BattleFx_SuperNovaSpinningModelPairTask);
                                                    g_SuperNova_VariantModelHandoffState = (int)frame.slot;
                                                    frame.slot->velocityX = 0xBF94;
                                                    frame.slot->velocityY = 0;
                                                    frame.slot->velocityZ = 0xEE93;
                                                    TransformVectorToInt16(&frame.matrix, &frame.slot->velocityX, &frame.slot->velocityX);
                                                    frame.slot->angleX = 0x6400 /* 2250 deg */;
                                                    frame.slot->angleY = 0;
                                                    frame.slot->spinRate = 0x3E80;
                                                    TransformVectorToInt16(&frame.matrix, &frame.slot->angleX, &frame.slot->angleX);
                                                    frame.slot->angleX = (frame.slot->angleX - frame.slot->velocityX) / 95;
                                                    frame.slot->angleY = (frame.slot->angleY - frame.slot->velocityY) / 95;
                                                    frame.slot->spinRate = (frame.slot->spinRate - frame.slot->velocityZ) / 95;
                                                    frame.slot->phase = 0x5F;
                                                    g_SuperNova_InitialScaleX = 0x4F00 /* 4.9375 */;
                                                    g_SuperNova_InitialScaleY = 0x4F00 /* 4.9375 */;
                                                    g_SuperNova_InitialScaleZ = 0x7E00 /* 7.875 */;
                                                    g_SuperNova_InitialStepX = 20224;
                                                    g_SuperNova_InitialStepY = 20224;
                                                    g_SuperNova_InitialStepZ = 32256;
                                                }
                                            } else {
                                                if (REG_ALLOC_HINT) {
                                                }
                                                frame.frameNumber -= 95;
                                                if (frame.frameNumber < 140) {
                                                    if (frame.frameNumber == 0) {
                                                        Battle_DispatchSfxOpcodeDirect(SOUND_SFX_PLAY_CH1, 0x40, 0x117);
                                                        Battle_DispatchSfxOpcodeDirect(SOUND_SFX_PLAY_CH2, 0x40, 0x73);
                                                    }
                                                    if (frame.frameNumber == 70) {
                                                        Battle_DispatchSfxOpcodeDirect(SOUND_SFX_PLAY_CH3, 0x40, 0xA3);
                                                    }
                                                    if (frame.frameNumber == 100) {
                                                        Battle_DispatchSfxOpcodeDirect(SOUND_SFX_PLAY_CH1, 0x40, 0x82);
                                                    }
                                                    if (frame.frameNumber == 0) {
                                                        frame.slot = (BattleFxSuperNovaState *)BATTLE_NEW_TASK_SLOT(BattleFx_SuperNovaGrowingMorphingModelTask);
                                                        frame.slot->velocityX = 0;
                                                        frame.slot->velocityY = 0;
                                                        frame.slot->velocityZ = 0;
                                                        frame.slot = (BattleFxSuperNovaState *)BATTLE_NEW_TASK_SLOT(BattleFx_SuperNovaSpinningModelPairTask);
                                                        frame.slot->velocityX = 0;
                                                        frame.slot->velocityY = 0;
                                                        frame.slot->velocityZ = 25000;
                                                        frame.slot->angleX = 0;
                                                        frame.slot->angleY = 0;
                                                        frame.slot->spinRate = 0xFE9B;
                                                        frame.slot->phase = 0x64;
                                                        g_SuperNova_InitialScaleX = 0x1000 /* 1.0 */;
                                                        g_SuperNova_InitialScaleY = 0x1000 /* 1.0 */;
                                                        g_SuperNova_InitialScaleZ = 0x2000 /* 2.0 */;
                                                        g_SuperNova_InitialStepX = 4096;
                                                        g_SuperNova_InitialStepY = 4096;
                                                        g_SuperNova_InitialStepZ = 8192;
                                                    }
                                                    if (frame.frameNumber == 5) {
                                                        frame.slot = (BattleFxSuperNovaState *)BATTLE_NEW_TASK_SLOT(BattleFx_SuperNovaFadingSpriteBlendTask);
                                                        frame.slot->velocityX = 500;
                                                        frame.slot->velocityY = 200;
                                                        frame.slot->velocityZ = 4000;
                                                        frame.slot->timer = 2;
                                                    }
                                                    if (frame.frameNumber >= 100 && frame.frameNumber < 130 && (frame.frameNumber % 1) == 0) {
                                                        frame.slot = (BattleFxSuperNovaState *)BATTLE_NEW_TASK_SLOT(BattleFx_SuperNovaSineScaledRotatedModelTask);
                                                        frame.slot->velocityX = 0;
                                                        frame.slot->velocityY = 0;
                                                        frame.slot->velocityZ = 0;
                                                        frame.slot->angleX = 0x200 - (rand() % 0x400);
                                                        frame.slot->angleY = 0;
                                                        frame.slot->spinRate = rand() % 0x1000;
                                                        frame.slot->scale = rand() % 0x1F00 + 0x6000;
                                                    }
                                                    if (frame.frameNumber == 120) {
                                                        frame.slot = (BattleFxSuperNovaState *)BATTLE_NEW_TASK_SLOT(BattleFx_SuperNovaSineScaledModelTask);
                                                        frame.slot->velocityX = 0;
                                                        frame.slot->velocityY = 0;
                                                        frame.slot->velocityZ = 0;
                                                        frame.slot->scale = 0x7F00 /* 7.9375 */;
                                                    }
                                                    if (frame.frameNumber == 139) {
                                                        frame.slot = (BattleFxSuperNovaState *)BATTLE_NEW_TASK_SLOT(BattleFx_SuperNovaWhiteFlashFadeOutTask);
                                                        frame.slot->timer = 40;
                                                    }
                                                } else {
                                                    frame.frameNumber -= 140;
                                                    if (frame.frameNumber < 20) { /* empty first arm: lib/codegen.h */
                                                    } else {
                                                        frame.frameNumber -= 20;
                                                        if (frame.frameNumber < 120) {
                                                            if (frame.frameNumber == 0) {
                                                                Battle_DispatchSfxOpcodeDirect(SOUND_SFX_PLAY_CH1, 0x40, 0x23C);
                                                            }
                                                            if (frame.frameNumber == 90) {
                                                                Battle_DispatchSfxOpcodeDirect(SOUND_SFX_PLAY_CH1, 0x40, 0x189);
                                                            }
                                                            if (frame.frameNumber == 0) {
                                                                frame.slot = (BattleFxSuperNovaState *)BATTLE_NEW_TASK_SLOT(BattleFx_SuperNovaBillboardSpriteTask);
                                                                frame.slot->velocityX = 0;
                                                                frame.slot->velocityY = 0;
                                                                frame.slot->velocityZ = 0;
                                                                frame.slot->scale = 0x3000 /* 3.0 */;
                                                                frame.slot->timer = 0;
                                                                frame.slot = (BattleFxSuperNovaState *)BATTLE_NEW_TASK_SLOT(BattleFx_SuperNovaBillboardSpriteTask);
                                                                frame.slot->velocityX = 1500;
                                                                frame.slot->velocityY = 600;
                                                                frame.slot->velocityZ = 2000;
                                                                frame.slot->scale = 0x2000 /* 2.0 */;
                                                                frame.slot->timer = 1;
                                                                frame.slot = (BattleFxSuperNovaState *)BATTLE_NEW_TASK_SLOT(BattleFx_SuperNovaIndexedModelTask);
                                                                frame.slot->velocityX = 0xF8F8;
                                                                frame.slot->velocityY = 0;
                                                                frame.slot->velocityZ = 8000;
                                                                frame.slot->scale = 0x4000 /* 4.0 */;
                                                                frame.slot->timer = 0;
                                                                frame.slot = (BattleFxSuperNovaState *)BATTLE_NEW_TASK_SLOT(BattleFx_SuperNovaIndexedModelTask);
                                                                frame.slot->velocityX = 1800;
                                                                frame.slot->velocityY = 0xFDA8;
                                                                frame.slot->velocityZ = 12000;
                                                                frame.slot->scale = 0x4000 /* 4.0 */;
                                                                frame.slot->timer = 1;
                                                                frame.slot = (BattleFxSuperNovaState *)BATTLE_NEW_TASK_SLOT(BattleFx_SuperNovaRelocatingModelTask);
                                                                frame.slot->velocityX = 0xFF38;
                                                                frame.slot->velocityY = 400;
                                                                frame.slot->velocityZ = 15000;
                                                                frame.slot = (BattleFxSuperNovaState *)BATTLE_NEW_TASK_SLOT(BattleFx_SuperNovaSpinningModelPairTask);
                                                                frame.slot->velocityX = 400;
                                                                frame.slot->velocityY = 800;
                                                                frame.slot->velocityZ = 20000;
                                                                frame.slot->angleX = 0xFFFB;
                                                                frame.slot->angleY = 0xFFF6;
                                                                frame.slot->spinRate = 0xFEA8;
                                                                frame.slot->phase = 0x3C;
                                                                g_SuperNova_InitialScaleX = 0x3000 /* 3.0 */;
                                                                g_SuperNova_InitialScaleY = 0x3000 /* 3.0 */;
                                                                g_SuperNova_InitialScaleZ = 0x6000 /* 6.0 */;
                                                                g_SuperNova_InitialStepX = 0;
                                                                g_SuperNova_InitialStepY = 0;
                                                                g_SuperNova_InitialStepZ = 0;
                                                            }
                                                            if (REG_ALLOC_HINT) {
                                                            }
                                                            if (frame.frameNumber == 90) {
                                                                frame.slot = (BattleFxSuperNovaState *)BATTLE_NEW_TASK_SLOT(BattleFx_SuperNovaTrailingSpritesTask);
                                                                frame.slot->velocityX = 0;
                                                                frame.slot->velocityY = 0;
                                                                frame.slot->velocityZ = 0;
                                                                frame.slot->angleX = 0x12C;
                                                                frame.slot->angleY = 0xFED4;
                                                                frame.slot->spinRate = 0xFED4;
                                                                frame.slot = (BattleFxSuperNovaState *)BATTLE_NEW_TASK_SLOT(BattleFx_SuperNovaWhiteFlashFadeOutTask);
                                                                frame.slot->timer = 20;
                                                            }
                                                            if (frame.frameNumber == 119) {
                                                                g_SuperNova_BlendThirdsCounter = 0;
                                                                g_SuperNova_CameraEasingState.thirdIndex = 1;
                                                                g_SuperNova_ModelDrawRequestA.modelGroup = Gfx_ModelTableGetRenderObject(18, g_SuperNova_ResourceHandle);
                                                                if (g_SuperNova_ModelDrawRequestA.modelGroup != 0) {
                                                                    Gfx_ForEachPolygonSetPart((DxGroupPartCallback)BattleFx_SuperNovaBlendPolygonPartPositionThirds, *(int *)((char *)g_SuperNova_ModelDrawRequestA.modelGroup + 4));
                                                                }
                                                            }
                                                        } else {
                                                            frame.frameNumber -= 120;
                                                            if (frame.frameNumber < 22) {
                                                                if (frame.frameNumber == 0) {
                                                                    Battle_DispatchSfxOpcodeDirect(SOUND_SFX_PLAY_CH1, 0x40, 0x17F);
                                                                }
                                                                if (frame.frameNumber == 0) {
                                                                    frame.slot = (BattleFxSuperNovaState *)BATTLE_NEW_TASK_SLOT(BattleFx_SuperNovaTwoModelPolygonPartTask);
                                                                    frame.slot->velocityX = 0;
                                                                    frame.slot->velocityY = 0;
                                                                    frame.slot->velocityZ = 0;
                                                                }
                                                            } else {
                                                                frame.frameNumber -= 22;
                                                                if (frame.frameNumber < 365) {
                                                                    if (frame.frameNumber == 8) {
                                                                        Battle_DispatchSfxOpcodeDirect(SOUND_SFX_PLAY_CH1, 0x40, 0x182);
                                                                        Battle_DispatchSfxOpcodeDirect(SOUND_SFX_PLAY_CH2, 0x40, 0x2E7);
                                                                    }
                                                                    if (frame.frameNumber == 0) {
                                                                        g_SuperNova_ActiveTriangleSubBufferPtr = g_SuperNova_RankedTriangleSubBuffer1;
                                                                        g_SuperNova_ActiveTriangleBufferPtr = g_SuperNova_RankedTriangleSubBuffer2;
                                                                        g_SuperNova_ActiveMeshIndicesPtr = (struct BattleFxSuperNovaDisplacement2 *)&g_SuperNova_RankedTriangleSubMeshIndices1;
                                                                        g_SuperNova_TriangleRecordsBuffer = (struct BattleFxShatterMeshDelta *)&g_SuperNova_RankedTriangleSubMeshIndices2;
                                                                        frame.slot = (BattleFxSuperNovaState *)BATTLE_NEW_TASK_SLOT(BattleFx_SuperNovaFourPassModelTask);
                                                                        frame.slot->velocityX = 0;
                                                                        frame.slot->velocityY = 0;
                                                                        frame.slot->velocityZ = 0;
                                                                        frame.slot->scale = 0x200 /* 0.125 */;
                                                                    }
                                                                    if (frame.frameNumber == 8) {
                                                                        frame.slot = (BattleFxSuperNovaState *)BATTLE_NEW_TASK_SLOT(BattleFx_SuperNovaSineOrientedModelTask);
                                                                        frame.slot->velocityX = 0;
                                                                        frame.slot->velocityY = 0;
                                                                        frame.slot->velocityZ = 0;
                                                                    }
                                                                    if (frame.frameNumber == 10) {
                                                                        frame.slot = (BattleFxSuperNovaState *)BATTLE_NEW_TASK_SLOT(BattleFx_SuperNovaSineScaledBillboardModelTask);
                                                                        frame.slot->velocityX = 0;
                                                                        frame.slot->velocityY = 0;
                                                                        frame.slot->velocityZ = 0;
                                                                    }
                                                                    if (frame.frameNumber == 18) {
                                                                        frame.slot = (BattleFxSuperNovaState *)BATTLE_NEW_TASK_SLOT(BattleFx_SuperNovaFlashModelSequenceTask);
                                                                        frame.slot->velocityX = 0;
                                                                        frame.slot->velocityY = 0;
                                                                        frame.slot->velocityZ = 0;
                                                                    }
                                                                    if (frame.frameNumber == 65) {
                                                                        frame.slot = (BattleFxSuperNovaState *)BATTLE_NEW_TASK_SLOT(BattleFx_SuperNovaFadingSpriteBlendTask);
                                                                        frame.slot->velocityX = 500;
                                                                        frame.slot->velocityY = 200;
                                                                        frame.slot->velocityZ = 4000;
                                                                        frame.slot->timer = 3;
                                                                    }
                                                                    if (frame.frameNumber == 65) {
                                                                        frame.slot = (BattleFxSuperNovaState *)BATTLE_NEW_TASK_SLOT(BattleFx_SuperNovaShatteringModel29Task);
                                                                        frame.slot->velocityX = 0;
                                                                        frame.slot->velocityY = 0;
                                                                        frame.slot->velocityZ = 900;
                                                                        frame.vec.vx = 0;
                                                                        frame.vec.vy = 0;
                                                                        frame.vec.vz = 32000;
                                                                        RotMatrixXYZ(&g_SuperNova_Event41RotationShorts, &frame.matrix);
                                                                        TransformVectorToInt16(&frame.matrix, &frame.vec, &frame.vec);
                                                                        BattleFx_SuperNovaBeginTriangleRanking((int)&g_SuperNova_TriangleMeshResource29, &frame.vec);
                                                                    }
                                                                    if (frame.frameNumber == 155) {
                                                                        frame.slot = (BattleFxSuperNovaState *)BATTLE_NEW_TASK_SLOT(BattleFx_SuperNovaFadingSpriteBlendTask);
                                                                        frame.slot->velocityX = 500;
                                                                        frame.slot->velocityY = 200;
                                                                        frame.slot->velocityZ = 4000;
                                                                        frame.slot->timer = 4;
                                                                    }
                                                                    if (frame.frameNumber == 155) {
                                                                        frame.slot = (BattleFxSuperNovaState *)BATTLE_NEW_TASK_SLOT(BattleFx_SuperNovaShatteringModel2BTask);
                                                                        frame.slot->velocityX = 0;
                                                                        frame.slot->velocityY = 0;
                                                                        frame.slot->velocityZ = 1650;
                                                                        frame.vec.vx = 0;
                                                                        frame.vec.vy = 0;
                                                                        frame.vec.vz = 0x8300;
                                                                        RotMatrixXYZ(&g_SuperNova_Event9BRotationShorts, &frame.matrix);
                                                                        TransformVectorToInt16(&frame.matrix, &frame.vec, &frame.vec);
                                                                        BattleFx_SuperNovaBeginTriangleRanking((int)&g_SuperNova_TriangleMeshResource2B, &frame.vec);
                                                                    }
                                                                    if (frame.frameNumber == 245) {
                                                                        frame.slot = (BattleFxSuperNovaState *)BATTLE_NEW_TASK_SLOT(BattleFx_SuperNovaStaticModelTask);
                                                                        frame.slot->velocityX = 0;
                                                                        frame.slot->velocityY = 0;
                                                                        frame.slot->velocityZ = 3500;
                                                                    }
                                                                    if (frame.frameNumber == 345) {
                                                                        frame.slot = (BattleFxSuperNovaState *)BATTLE_NEW_TASK_SLOT(BattleFx_SuperNovaWhiteFlashPulseTask);
                                                                        frame.slot->timer = 60;
                                                                    }
                                                                } else {
                                                                    frame.frameNumber -= 365;
                                                                    if (frame.frameNumber < 20) {
                                                                        if (frame.frameNumber == 0) {
                                                                            for (frame.actorIndex = 0; frame.actorIndex < 10; frame.actorIndex++) {
                                                                                g_BattleActorRecords[frame.actorIndex].drawFlags = *(char *)&g_SuperNova_CameraScriptState[frame.actorIndex];
                                                                                g_BattleActorRecords[frame.actorIndex].stateFlags = g_BattleActorRecords[frame.actorIndex].stateFlags | 4;
                                                                            }
                                                                            g_SuperNova_AngleSpreadActive = 0;
                                                                        }
                                                                    } else {
                                                                        if (REG_ALLOC_HINT) {
                                                                        }
                                                                        if (REG_ALLOC_HINT) {
                                                                        }
                                                                        frame.frameNumber -= 20;
                                                                        if (frame.frameNumber < 240) {
                                                                            if (REG_ALLOC_HINT) {
                                                                            }
                                                                            if (frame.frameNumber == 0) {
                                                                                frame.slot = (BattleFxSuperNovaState *)BATTLE_NEW_TASK_SLOT(BattleFx_SuperNovaExpandingModelEmitterTask);
                                                                                frame.slot->velocityX = 0;
                                                                                frame.slot->velocityY = 0xF060;
                                                                                frame.slot->velocityZ = 0xE0C0;
                                                                                frame.slot->scale = 0x2000 /* 2.0 */;
                                                                                frame.slot = (BattleFxSuperNovaState *)BATTLE_NEW_TASK_SLOT(BattleFx_SuperNovaDampedParticleModelEmitterTask);
                                                                            }
                                                                            if (frame.frameNumber >= 140) {
                                                                                frame.waitFrames = frame.frameNumber - 140;
                                                                                if (frame.waitFrames == 0) {
                                                                                    for (frame.actorIndex = 0; frame.actorIndex < 3; frame.actorIndex++) {
                                                                                        g_SuperNova_CameraEasingCoeffs[frame.actorIndex] = g_BattleActorRecords[frame.actorIndex].posZ;
                                                                                    }
                                                                                }
                                                                                for (frame.actorIndex = 0; frame.actorIndex < 3; frame.actorIndex++) {
                                                                                    if ((frame.frameNumber + frame.actorIndex & 1) != 0) {
                                                                                        g_BattleActorRecords[frame.actorIndex].posZ = g_SuperNova_CameraEasingCoeffs[frame.actorIndex] + frame.waitFrames * 500 / 100 + 10;
                                                                                    } else {
                                                                                        g_BattleActorRecords[frame.actorIndex].posZ = g_SuperNova_CameraEasingCoeffs[frame.actorIndex] + frame.waitFrames * 500 / 100 + -10;
                                                                                    }
                                                                                }
                                                                                if (frame.frameNumber == 239) {
                                                                                    for (frame.actorIndex = 0; frame.actorIndex < 3; frame.actorIndex++) {
                                                                                        g_BattleActorRecords[frame.actorIndex].posZ = g_SuperNova_CameraEasingCoeffs[frame.actorIndex];
                                                                                    }
                                                                                }
                                                                            }
                                                                            if (frame.frameNumber == 220) {
                                                                                frame.slot = (BattleFxSuperNovaState *)BATTLE_NEW_TASK_SLOT(BattleFx_SuperNovaWhiteFlashPulseTask);
                                                                                frame.slot->timer = 50;
                                                                            }
                                                                        } else {
                                                                            frame.frameNumber -= 240;
                                                                            if (frame.frameNumber < 10) {
                                                                                if (REG_ALLOC_HINT) {
                                                                                }
                                                                                if (frame.frameNumber == 9) {
                                                                                    for (frame.actorIndex = 0; frame.actorIndex < 256; frame.actorIndex++) {
                                                                                        ((SuperNova_ApproachingPointField *)(g_SuperNova_ApproachingPointFieldBuffer))[frame.actorIndex].state = 0;
                                                                                    }
                                                                                }
                                                                            } else {
                                                                                frame.frameNumber -= 10;
                                                                                if (frame.frameNumber < 70) {
                                                                                    if (frame.frameNumber == 0) {
                                                                                        Battle_DispatchSfxOpcodeDirect(SOUND_SFX_PLAY_CH2, 0x40, 0);
                                                                                        Battle_DispatchSfxOpcodeDirect(SOUND_SFX_PLAY_1, 0x40, 0x2E6);
                                                                                        Battle_DispatchSfxOpcodeDirect(SOUND_SFX_PLAY_CH2, 0x40, 0x2B0);
                                                                                    }
                                                                                    if (frame.frameNumber == 0) {
                                                                                        frame.slot = (BattleFxSuperNovaState *)BATTLE_NEW_TASK_SLOT(BattleFx_SuperNovaFadingSpriteTask);
                                                                                        frame.slot = (BattleFxSuperNovaState *)BATTLE_NEW_TASK_SLOT(BattleFx_SuperNovaCounterRotatingSpritePairTask);
                                                                                        frame.slot = (BattleFxSuperNovaState *)BATTLE_NEW_TASK_SLOT(BattleFx_SuperNovaFadingSpinningModelTask);
                                                                                        frame.slot = (BattleFxSuperNovaState *)BATTLE_NEW_TASK_SLOT(BattleFx_SuperNovaApproachingPointFieldTask);
                                                                                        g_BattleFxTimelineState.channel2 = 0;
                                                                                        g_BattleFxTimelineState.channel1 = g_BattleFxTimelineState.channel2;
                                                                                        g_BattleFxTimelineState.red = g_BattleFxTimelineState.channel1;
                                                                                        Battle_StartFixedPointRamp(0x1000, 1);
                                                                                    }
                                                                                    if (frame.frameNumber == 30) {
                                                                                        for (frame.actorIndex = 0; frame.actorIndex < 10; frame.actorIndex++) {
                                                                                            if ((g_SuperNova_StateParam1 & 1 << frame.actorIndex) != 0) {
                                                                                                Battle_PostActorHitOrHurtMessage(frame.actorIndex);
                                                                                            }
                                                                                        }
                                                                                    }
                                                                                    if (REG_ALLOC_HINT) {
                                                                                    }
                                                                                    if (frame.frameNumber == 69) {
                                                                                        g_SuperNova_AngleSpreadCounter = 1;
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
            }
        }
    }
    (frame.task->counter)++;
    if (g_SuperNova_AngleSpreadCounter != 0) {
        Battle_StartFixedPointRamp(0, 30);
        g_BattleStageHideFlags &= 0xF8;
        g_BattleScriptEffectFlag = 0;
        frame.task->ownerSlot = BATTLE_TASK_FREE;
        // STRING: FF7 0x007d7e00
        GameHeapFree((void *)g_SuperNova_AllocatedHeapBuffer, "C:\\FF7\\src\\battle\\myoshiok\\lasboss3.cpp", 4900);
        Sfx_ReleaseCachedBuffer(0x132, 0xF);
        Sfx_ReleaseCachedBuffer(0x130, 0xF);
        Battle_EffectFreeGroupTag0();
        Battle3d_CreateSeffectRenderObjects(g_pBattle3dScene);
    }
}

// Per-frame step for the current task slot, read as a BattleFxWhiteFlashRecord (ownerSlot, frameCount
// and the endFrame limit). Builds a grey level
// SinFixed(g_SuperNova_WhiteFlashPhase * 0x33) * 0xFF >> 12 and passes it as all three channels to
// BattleFx_FlashScreenWhite, storing the returned draw pointer in g_BattleOverlayDrawListHead. Returns before
// advancing when g_BattleIsPaused is nonzero; otherwise decrements g_SuperNova_WhiteFlashPhase once the counter is
// within 0x14 of the limit, bumps the counter, and on reaching the limit resets g_SuperNova_WhiteFlashPhase to
// 0x14 and kills the slot by storing BATTLE_TASK_FREE in ownerSlot.
// FUNCTION: FF7 0x0043cc4d
void __cdecl BattleFx_SuperNovaWhiteFlashFadeOutTask(void)
{
    unsigned short greyLevel;
    BattleFxWhiteFlashRecord *pFlash;

    pFlash = (BattleFxWhiteFlashRecord *)BATTLE_CURRENT_TASK_SLOT;
    greyLevel = SinFixed(g_SuperNova_WhiteFlashPhase * 51) * 0xFF >> 12;
    g_BattleOverlayDrawListHead = BattleFx_FlashScreenWhite((char)greyLevel, (char)greyLevel, (char)greyLevel);
    if (g_BattleIsPaused != 0) {
        return;
    }
    if (pFlash->frameCount >= pFlash->endFrame - 0x14) {
        g_SuperNova_WhiteFlashPhase--;
    }
    (pFlash->frameCount)++;
    if (pFlash->frameCount == pFlash->endFrame) {
        g_SuperNova_WhiteFlashPhase = 0x14;
        pFlash->ownerSlot = BATTLE_TASK_FREE;
    }
}

// Same white-flash step as BattleFx_SuperNovaWhiteFlashFadeOutTask but driven by g_SuperNova_WhiteFlashAlpha: the grey level is
// SinFixed(g_SuperNova_WhiteFlashAlpha * 0x33) * 0xFF >> 12 fed to BattleFx_FlashScreenWhite into g_BattleOverlayDrawListHead.
// Unless g_BattleIsPaused is set it ramps g_SuperNova_WhiteFlashAlpha up while frame is below 0x14
// and down once frame is within 0x14 of frameCount, bumps frame, and stores
// BATTLE_TASK_FREE in ownerSlot when frame reaches frameCount. Unlike BattleFx_SuperNovaWhiteFlashFadeOutTask it does not reset the
// counter global.
// FUNCTION: FF7 0x0043cd0c
void __cdecl BattleFx_SuperNovaWhiteFlashPulseTask(void)
{
    unsigned short greyLevel;
    BattleFxSuperNovaFlashPulse *pFlash;

    pFlash = (BattleFxSuperNovaFlashPulse *)BATTLE_CURRENT_TASK_SLOT;
    greyLevel = SinFixed(g_SuperNova_WhiteFlashAlpha * 51) * 0xFF >> 12;
    g_BattleOverlayDrawListHead = BattleFx_FlashScreenWhite((char)greyLevel, (char)greyLevel, (char)greyLevel);
    if (g_BattleIsPaused != 0) {
        return;
    }
    if (pFlash->frame < 20) {
        g_SuperNova_WhiteFlashAlpha++;
    }
    if (pFlash->frame >= pFlash->frameCount - 0x14) {
        g_SuperNova_WhiteFlashAlpha--;
    }
    (pFlash->frame)++;
    if (pFlash->frame == pFlash->frameCount) {
        pFlash->ownerSlot = BATTLE_TASK_FREE;
    }
}

// Draws active-state-one entries among 256 twelve-byte records through the retained primitive,
// using intensity 0x80 until main-slot count sixty then a fixed cosine ramp. Saves geometry offset,
// installs offset 160/90 and g_SuperNova_DotScatterProjectionMatrix matrix, projects each active
// point and submits only for positive projection, then restores the offset before checking pause.
// While unpaused calls BattleFx_SuperNovaClaimApproachingPointRecord eight times, subtracts 600 from
// the retained coordinate of every nonzero-state entry, advances its age and clears state at
// exactly twenty. Advances the main counter and retires at exactly seventy; other nonzero record
// states update but do not draw.
// FUNCTION: FF7 0x0043cde0
void __cdecl BattleFx_SuperNovaApproachingPointFieldTask(void)
{
    BattleTaskSlot *taskPtr;
    int keepY;
    int savedOffsetX;
    short pointIdx;
    short intensity;
    int projX;
    int projY;
    BattleFxSuperNovaPointPrim *pDrawPrim;
    int projDepth;

    taskPtr = BATTLE_CURRENT_TASK_SLOT;
    intensity = taskPtr->frameCounter - 0x3C;
    if (intensity < 0) {
        intensity = 0x80;
    } else {
        intensity = CosFixed(intensity * 102) << 7 >> 12;
    }
    GetGeomOffset(&savedOffsetX, &keepY);
    SetGeomOffset(0xA0, 0x5A);
    SetRotMatrix(g_SuperNova_DotScatterProjectionMatrix);
    SetTransMatrix(g_SuperNova_DotScatterProjectionMatrix);
    RefreshGlobalTransformState();
    for (pointIdx = 0; pointIdx < 256; pointIdx++) {
        if (((SuperNova_ApproachingPointField *)(g_SuperNova_ApproachingPointFieldBuffer))[pointIdx].state == 1) {
            pDrawPrim = g_SuperNova_RenderStateBlock;
            projDepth = RotTransPers((SVECTOR *)&((SuperNova_ApproachingPointField *)(g_SuperNova_ApproachingPointFieldBuffer))[pointIdx].posX, &pDrawPrim->screenX, &projX, &projY);
            if (projDepth > 0) {
                pDrawPrim->commandWord = pDrawPrim->commandWord & 0xFFFFFF | 0x2000000;
                pDrawPrim->command = 0x68;
                pDrawPrim->colorB = intensity;
                pDrawPrim->colorG = intensity;
                pDrawPrim->colorR = intensity;
                Gfx_DrawPsxPrimitive(pDrawPrim);
            }
        }
    }
    SetGeomOffset(savedOffsetX, keepY);
    if (g_BattleIsPaused != 0) {
        return;
    }
    for (pointIdx = 0; pointIdx < 8; pointIdx++) {
        BattleFx_SuperNovaClaimApproachingPointRecord();
    }
    for (pointIdx = 0; pointIdx < 256; pointIdx++) {
        if (((SuperNova_ApproachingPointField *)(g_SuperNova_ApproachingPointFieldBuffer))[pointIdx].state != 0) {
            ((SuperNova_ApproachingPointField *)(g_SuperNova_ApproachingPointFieldBuffer))[pointIdx].posZ -= 600;
            (((SuperNova_ApproachingPointField *)(g_SuperNova_ApproachingPointFieldBuffer))[pointIdx].counter)++;
            if (((SuperNova_ApproachingPointField *)(g_SuperNova_ApproachingPointFieldBuffer))[pointIdx].counter == 20) {
                ((SuperNova_ApproachingPointField *)(g_SuperNova_ApproachingPointFieldBuffer))[pointIdx].state = 0;
            }
        }
    }
    (taskPtr->frameCounter)++;
    if (taskPtr->frameCounter == 70) {
        taskPtr->ownerSlot = BATTLE_TASK_FREE;
    }
}

// Initializes the first free of 256 twelve-byte g_SuperNova_ApproachingPointFieldBuffer records: state 1, counter zero,
// randomized posX and posY in -1500..1499, and posZ set to 0x2EE0. An additional rand()%4096
// result is computed and discarded.
// FUNCTION: FF7 0x0043d02d
void __cdecl BattleFx_SuperNovaClaimApproachingPointRecord(void)
{
    short discard;
    short index;

    for (index = 0; index < 256; index++) {
        if (((SuperNova_ApproachingPointField *)(g_SuperNova_ApproachingPointFieldBuffer))[index].state == 0) {
            discard = (rand() % 4096);
            ((SuperNova_ApproachingPointField *)(g_SuperNova_ApproachingPointFieldBuffer))[index].state = 1;
            ((SuperNova_ApproachingPointField *)(g_SuperNova_ApproachingPointFieldBuffer))[index].counter = 0;
            ((SuperNova_ApproachingPointField *)(g_SuperNova_ApproachingPointFieldBuffer))[index].posX = rand() % 3000 - 1500;
            ((SuperNova_ApproachingPointField *)(g_SuperNova_ApproachingPointFieldBuffer))[index].posY = rand() % 3000 - 1500;
            ((SuperNova_ApproachingPointField *)(g_SuperNova_ApproachingPointFieldBuffer))[index].posZ = 12000;
            return;
        }
    }
}

// Stores meshSourcePtr in g_SuperNova_TriangleRankingSourcePtr, reads a count word from its relative-offset block into
// g_SuperNova_TriangleRankingCount, allocates a BattleFx_SuperNovaRankTrianglesByDistanceTask slot, and copies centerPosPtr into its centerX/centerY/centerZ.
// FUNCTION: FF7 0x0043d101
void __cdecl BattleFx_SuperNovaBeginTriangleRanking(int meshSourcePtr, Vec3sPacked *centerPosPtr)
{
    int dataStart;
    int countAddr;
    BattleFxSuperNovaRankCenter *rankCenter;

    g_SuperNova_TriangleRankingSourcePtr = meshSourcePtr;
    dataStart = g_SuperNova_TriangleRankingSourcePtr + 4;
    countAddr = dataStart + *(int *)g_SuperNova_TriangleRankingSourcePtr;
    g_SuperNova_TriangleRankingCount = *(short *)countAddr;
    rankCenter = (BattleFxSuperNovaRankCenter *)BATTLE_NEW_TASK_SLOT(BattleFx_SuperNovaRankTrianglesByDistanceTask);
    rankCenter->centerX = centerPosPtr->vx;
    rankCenter->centerY = centerPosPtr->vy;
    rankCenter->centerZ = centerPosPtr->vz;
}

// On main-slot counter zero clears the retained selection flags and two position arrays for
// g_SuperNova_TriangleRankingCount entries, then increments the counter. Later processes up to 64 output ranks per
// invocation, searching every unselected candidate for the minimum unsigned squared distance from
// the task position. Candidate point calculation averages its indexed vertex with two triples
// already present in the data-block scratch; this function does not initialize those scratch
// triples. Stores each chosen index and marks it selected, advancing the task counter afterwards.
// When output progress reaches the entry count clears all selection flags and retires.
// Data/vertex/rank extents are unchecked, signed short progress can wrap and r has no
// initialization when a search has no candidate.
// FUNCTION: FF7 0x0043d17e
void __cdecl BattleFx_SuperNovaRankTrianglesByDistanceTask(void)
{
    BattleFxIce3MultiTexturedShard *pCentroid;
    int blockBase;
    Vec3sPacked *vertC;
    BattleFxSuperNovaCameraDelta *deltaPtr;
    int stackWords; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    int indexTable;
    short candidate;
    short outRank;
    short batchEnd;
    int minDist;
    short firstRank;
    Vec3sPacked *scratchA;
    Vec3sPacked *pScratchB;
    short bestIndex;
    int squaredDist;
    SuperNovaRankTriangle *task;

    task = (SuperNovaRankTriangle *)BATTLE_CURRENT_TASK_SLOT;
    if (task->frameCount == 0) {
        for (outRank = 0; outRank < g_SuperNova_TriangleRankingCount; outRank++) {
            g_SuperNova_ActiveTriangleBufferPtr[outRank] = 0;
            g_SuperNova_TriangleRecordsBuffer[outRank].deltaZ = 0;
            g_SuperNova_TriangleRecordsBuffer[outRank].deltaY = 0;
            g_SuperNova_TriangleRecordsBuffer[outRank].deltaX = 0;
            g_SuperNova_ActiveMeshIndicesPtr[outRank].dispZ = 0;
            g_SuperNova_ActiveMeshIndicesPtr[outRank].dispY = 0;
            g_SuperNova_ActiveMeshIndicesPtr[outRank].dispX = 0;
        }
        (task->frameCount)++;
    } else {
        scratchA = (Vec3sPacked *)Gfx_GetPsxScratchpadPtr(0);
        pScratchB = (Vec3sPacked *)((int)scratchA + 8);
        vertC = (Vec3sPacked *)((int)pScratchB + 8);
        pCentroid = (BattleFxIce3MultiTexturedShard *)((int)vertC + 8);
        deltaPtr = (BattleFxSuperNovaCameraDelta *)((int)pCentroid + 8);
        blockBase = g_SuperNova_TriangleRankingSourcePtr + 4;
        indexTable = blockBase + *(int *)g_SuperNova_TriangleRankingSourcePtr;
        indexTable += 4;
        firstRank = task->frameCount - 1 << 6;
        batchEnd = firstRank + 0x40;
        if (batchEnd > g_SuperNova_TriangleRankingCount) {
            batchEnd = g_SuperNova_TriangleRankingCount;
        }
        for (outRank = firstRank; outRank < batchEnd; outRank++) {
            minDist = 0xFFFFFFFF;
            for (candidate = 0; candidate < g_SuperNova_TriangleRankingCount; candidate++) {
                if (g_SuperNova_ActiveTriangleBufferPtr[candidate] == 0) {
                    scratchA = (Vec3sPacked *)(blockBase + *(short *)((char *)indexTable + (candidate << 3) * 2));
                    pCentroid->centroidX = (scratchA->vx + pScratchB->vx + vertC->vx) / 3;
                    pCentroid->centroidY = (scratchA->vy + pScratchB->vy + vertC->vy) / 3;
                    pCentroid->centroidZ = (scratchA->vz + pScratchB->vz + vertC->vz) / 3;
                    deltaPtr->deltaX = pCentroid->centroidX - task->centerX;
                    deltaPtr->deltaY = pCentroid->centroidY - task->centerY;
                    deltaPtr->deltaZ = pCentroid->centroidZ - task->centerZ;
                    squaredDist = deltaPtr->deltaX * deltaPtr->deltaX + deltaPtr->deltaY * deltaPtr->deltaY + deltaPtr->deltaZ * deltaPtr->deltaZ;
                    if ((unsigned int)squaredDist < (unsigned int)minDist) {
                        minDist = squaredDist;
                        bestIndex = candidate;
                    }
                }
            }
            g_SuperNova_ActiveTriangleSubBufferPtr[outRank] = bestIndex;
            g_SuperNova_ActiveTriangleBufferPtr[bestIndex] = 1;
        }
        (task->frameCount)++;
        if (outRank == g_SuperNova_TriangleRankingCount) {
            for (outRank = 0; outRank < g_SuperNova_TriangleRankingCount; outRank++) {
                g_SuperNova_ActiveTriangleBufferPtr[outRank] = 0;
            }
            task->ownerSlot = BATTLE_TASK_FREE;
        }
    }
}

// Builds a matrix from g_SuperNova_TimedSpriteFadeTaskParams rotation, g_SuperNova_UnitScaleFixed12
// scale and main-slot position, selects both resource fields through the slot index in
// g_SuperNova_SpriteResourceRowByEmitter, and draws with equal RGB from
// SinFixed((0x800 / duration) times counter) scaled by 128. Clamps only above 128, retaining
// negative-to-byte conversion. Drawing precedes pause; while unpaused increments the counter and
// retires only at equality with duration. The packed frame retains matrix layout.
// FUNCTION: FF7 0x0043d4df
void __cdecl BattleFx_SuperNovaTimedSpriteFadeTask(void)
{
#pragma pack(push, 1)
    /* Locals by stack slot: see FRAME UNION in lib/codegen.h. */
    union {
        unsigned char storage[40];
        PsxMatrix matrix;
        struct { unsigned char pad_to_20[0x20]; short alpha; };
        struct { unsigned char pad_to_24[0x24]; BattleFxSuperNovaSpriteFade *spriteFade; };
    } frame;
#pragma pack(pop)

    frame.spriteFade = (BattleFxSuperNovaSpriteFade *)BATTLE_CURRENT_TASK_SLOT;
    RotMatrixXYZ(&g_SuperNova_TimedSpriteFadeTaskParams, &frame.matrix);
    ScaleMatrix(&frame.matrix, g_SuperNova_UnitScaleFixed12);
    frame.matrix.t[0] = frame.spriteFade->posX;
    frame.matrix.t[1] = frame.spriteFade->posY;
    frame.matrix.t[2] = frame.spriteFade->posZ;
    SetRotMatrix(&frame.matrix);
    SetTransMatrix(&frame.matrix);
    g_SuperNova_SpriteDrawRequest.spriteGroup = (struct BattleFxSpriteGroup *)Gfx_ModelTableGetLoadedRecord(g_SuperNova_SpriteResourceRowByEmitter[frame.spriteFade->resourceRowIndex], g_SuperNova_ResourceHandle);
    g_SuperNova_SpriteDrawRequest.drawObj = Gfx_ModelTableGetSpriteObject(g_SuperNova_SpriteResourceRowByEmitter[frame.spriteFade->resourceRowIndex], g_SuperNova_ResourceHandle);
    frame.alpha = SinFixed(0x800 / frame.spriteFade->frameCount * frame.spriteFade->frameIndex) << 7 >> 12;
    if (frame.alpha > 0x80) {
        frame.alpha = 0x80;
    }
    g_SuperNova_SpriteDrawRequest.colorB = *(char *)&frame.alpha;
    g_SuperNova_SpriteDrawRequest.colorG = g_SuperNova_SpriteDrawRequest.colorB;
    g_SuperNova_SpriteDrawRequest.colorR = g_SuperNova_SpriteDrawRequest.colorG;
    g_BattleOverlayDrawListHead = BattleFx_SubmitSpriteDraw(&g_SuperNova_SpriteDrawRequest.spriteGroup, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleOverlayDrawListHead);
    if (g_BattleIsPaused != 0) {
        return;
    }
    (frame.spriteFade->frameIndex)++;
    if (frame.spriteFade->frameIndex == frame.spriteFade->frameCount) {
        frame.spriteFade->ownerSlot = BATTLE_TASK_FREE;
    }
}

// When unpaused allocates BattleFx_SuperNovaPulsingSpriteTask every fifth counter value with X 200, Z 4000, Y derived
// from the emission index with an extra 140 at index three, and that index as the sprite's spriteIndex;
// increments the index and retires the emitter at four, then advances its counter.
// FUNCTION: FF7 0x0043d654
void __cdecl BattleFx_SuperNovaPulsingSpriteEmitterTask(void)
{
    BattleFxNovaPulsingEmitter *sprite;
    SuperNovaPulseSpriteSlot *slot;

    slot = (SuperNovaPulseSpriteSlot *)BATTLE_CURRENT_TASK_SLOT;
    if (g_BattleIsPaused != 0) {
        return;
    }
    if (slot->frameCount % 5 == 0) {
        sprite = (BattleFxNovaPulsingEmitter *)BATTLE_NEW_TASK_SLOT(BattleFx_SuperNovaPulsingSpriteTask);
        sprite->posX = 200;
        sprite->posY = slot->spriteIndex * 140 + (slot->spriteIndex - 3 != 0 ? 0 : 140) + -300;
        sprite->posZ = 4000;
        sprite->spriteIndex = slot->spriteIndex;
        (slot->spriteIndex)++;
        if (slot->spriteIndex == 4) {
            slot->ownerSlot = BATTLE_TASK_FREE;
        }
    }
    (slot->frameCount)++;
}

// Builds a matrix from g_SuperNova_PulsingSpriteTaskParams rotation, g_SuperNova_SpriteScale scale
// and main-slot position, selects resource fields 0x34 and writes the retained slot frame short.
// Draws with equal RGB from SinFixed(counter times 0x44) scaled by 128, clamping only above 128 and
// retaining negative-to-byte conversion. Drawing precedes pause; while unpaused increments the
// counter and retires only at exactly thirty; the packed frame retains matrix layout.
// FUNCTION: FF7 0x0043d73e
void __cdecl BattleFx_SuperNovaPulsingSpriteTask(void)
{
#pragma pack(push, 1)
    /* Locals by stack slot: see FRAME UNION in lib/codegen.h. */
    union {
        unsigned char storage[40];
        PsxMatrix matrix;
        struct { unsigned char pad_to_20[0x20]; short alpha; };
        struct { unsigned char pad_to_24[0x24]; SuperNovaPulsingSprite *pulsingSprite; };
    } frame;
#pragma pack(pop)

    frame.pulsingSprite = (SuperNovaPulsingSprite *)BATTLE_CURRENT_TASK_SLOT;
    RotMatrixXYZ(&g_SuperNova_PulsingSpriteTaskParams, &frame.matrix);
    ScaleMatrix(&frame.matrix, g_SuperNova_SpriteScale);
    frame.matrix.t[0] = frame.pulsingSprite->posX;
    frame.matrix.t[1] = frame.pulsingSprite->posY;
    frame.matrix.t[2] = frame.pulsingSprite->posZ;
    SetRotMatrix(&frame.matrix);
    SetTransMatrix(&frame.matrix);
    g_SuperNova_SpriteDrawArgs.spriteGroup = (struct BattleFxSpriteGroup *)Gfx_ModelTableGetLoadedRecord(52, g_SuperNova_ResourceHandle);
    g_SuperNova_SpriteDrawArgs.drawObj = Gfx_ModelTableGetSpriteObject(52, g_SuperNova_ResourceHandle);
    g_SuperNova_SpriteDrawArgs.frame = frame.pulsingSprite->spriteIndex;
    frame.alpha = SinFixed(frame.pulsingSprite->frameCount * 68) << 7 >> 12;
    if (frame.alpha > 0x80) {
        frame.alpha = 0x80;
    }
    g_SuperNova_SpriteDrawArgs.colorB = *(char *)&frame.alpha;
    g_SuperNova_SpriteDrawArgs.colorG = g_SuperNova_SpriteDrawArgs.colorB;
    g_SuperNova_SpriteDrawArgs.colorR = g_SuperNova_SpriteDrawArgs.colorG;
    g_BattleOverlayDrawListHead = BattleFx_SubmitSpriteDraw(&g_SuperNova_SpriteDrawArgs.spriteGroup, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleOverlayDrawListHead);
    if (g_BattleIsPaused != 0) {
        return;
    }
    (frame.pulsingSprite->frameCount)++;
    if (frame.pulsingSprite->frameCount == 30) {
        frame.pulsingSprite->ownerSlot = BATTLE_TASK_FREE;
    }
}

// When unpaused allocates BattleFx_SuperNovaDeceleratingSpriteTask every tenth counter value with X -3000, Y emission-index
// times 100 minus 800, Z 4000, velocityX 350, frameCounter emission-index times ten, frameCount
// the emission index and a cleared moveCount; retires the emitter when the updated index is four and advances its
// counter.
// FUNCTION: FF7 0x0043d892
void __cdecl BattleFx_SuperNovaDeceleratingSpriteEmitterTask(void)
{
    BattleFxSuperNovaDecelSprite *sprite;
    BattleFxSuperNovaEmitterSlot *slot;

    slot = (BattleFxSuperNovaEmitterSlot *)BATTLE_CURRENT_TASK_SLOT;
    if (g_BattleIsPaused != 0) {
        return;
    }
    if (slot->timer % 10 == 0) {
        sprite = (BattleFxSuperNovaDecelSprite *)BATTLE_NEW_TASK_SLOT(BattleFx_SuperNovaDeceleratingSpriteTask);
        sprite->posX = 0xF448;
        sprite->posY = slot->index * 100 - 800;
        sprite->posZ = 4000;
        sprite->velocityX = 350;
        sprite->frameCounter = slot->index * 10;
        sprite->frameCount = slot->index;
        sprite->moveCount = 0;
        (slot->index)++;
        if (slot->index == 4) {
            slot->ownerSlot = BATTLE_TASK_FREE;
        }
    }
    (slot->timer)++;
}

// Builds a scaled matrix from g_SuperNova_DecelSpriteTaskParams and the main-slot position,
// refreshes transform state and draws sprite resource 0x32 at the retained slot frame. Equal RGB
// follows CosFixed(counter times 0x14) scaled by 256, clamped only above 128. Drawing precedes
// pause; while unpaused postincrements the movement count and for its prior values below eight adds
// X velocity and reduces that velocity by its signed quotient over eight. Advances the frame
// counter and retires only at exactly fifty. Negative colour narrows to bytes.
// FUNCTION: FF7 0x0043d984
void __cdecl BattleFx_SuperNovaDeceleratingSpriteTask(void)
{
#pragma pack(push, 1)
    /* Locals by stack slot: see FRAME UNION in lib/codegen.h. */
    union {
        unsigned char storage[40];
        PsxMatrix matrix;
        struct { unsigned char pad_to_20[0x20]; short alpha; };
        struct { unsigned char pad_to_24[0x24]; BattleFxSuperNovaDecelSpriteRecord *decelSprite; };
    } frame;
#pragma pack(pop)

    frame.decelSprite = (BattleFxSuperNovaDecelSpriteRecord *)BATTLE_CURRENT_TASK_SLOT;
    RotMatrixXYZ(&g_SuperNova_DecelSpriteTaskParams, &frame.matrix);
    ScaleMatrix(&frame.matrix, g_SuperNova_MainSlotSpriteUnitScale);
    frame.matrix.t[0] = frame.decelSprite->posA;
    frame.matrix.t[1] = frame.decelSprite->posB;
    frame.matrix.t[2] = frame.decelSprite->posC;
    SetRotMatrix(&frame.matrix);
    SetTransMatrix(&frame.matrix);
    RefreshGlobalTransformState();
    g_SuperNova_MainSlotSpriteRequest.spriteGroup = (struct BattleFxSpriteGroup *)Gfx_ModelTableGetLoadedRecord(50, g_SuperNova_ResourceHandle);
    g_SuperNova_MainSlotSpriteRequest.drawObj = Gfx_ModelTableGetSpriteObject(50, g_SuperNova_ResourceHandle);
    g_SuperNova_MainSlotSpriteRequest.frame = frame.decelSprite->spriteValue;
    frame.alpha = CosFixed(frame.decelSprite->frameCount * 20) << 8 >> 12;
    if (frame.alpha > 0x80) {
        frame.alpha = 0x80;
    }
    g_SuperNova_MainSlotSpriteRequest.colorB = *(char *)&frame.alpha;
    g_SuperNova_MainSlotSpriteRequest.colorG = g_SuperNova_MainSlotSpriteRequest.colorB;
    g_SuperNova_MainSlotSpriteRequest.colorR = g_SuperNova_MainSlotSpriteRequest.colorG;
    g_BattleOverlayDrawListHead = BattleFx_SubmitSpriteDraw(&g_SuperNova_MainSlotSpriteRequest.spriteGroup, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleOverlayDrawListHead);
    if (g_BattleIsPaused != 0) {
        return;
    }
    if ((frame.decelSprite->timer)++ < 8) {
        frame.decelSprite->posA += frame.decelSprite->velA;
        frame.decelSprite->velA -= (short)(frame.decelSprite->velA / 8);
    }
    (frame.decelSprite->frameCount)++;
    if (frame.decelSprite->frameCount == 50) {
        frame.decelSprite->ownerSlot = BATTLE_TASK_FREE;
    }
}

// Draws model resource 0x24 with colour short 128 until main-slot count sixty, then a fixed cosine
// ramp. Saves geometry offset, installs 160/90, derives rotation from the counter times four and
// g_SuperNova_FadingSpinningTaskParams, applies retained scale and translation (0,0,4000), submits
// and restores the offset. Drawing precedes pause; while unpaused increments the counter and
// retires only at exactly seventy.
// FUNCTION: FF7 0x0043db31
void __cdecl BattleFx_SuperNovaFadingSpinningModelTask(void)
{
#pragma pack(push, 1)
    /* Locals by stack slot: see FRAME UNION in lib/codegen.h. */
    union {
        unsigned char storage[48];
        PsxMatrix matrix;
        struct { unsigned char pad_to_20[0x20]; int geomOffsetY; };
        struct { unsigned char pad_to_24[0x24]; int geomOffsetX; };
        struct { unsigned char pad_to_28[0x28]; short colour; };
        struct { unsigned char pad_to_2C[0x2C]; BattleTaskSlot *fadingSpin; };
    } frame;
#pragma pack(pop)

    frame.fadingSpin = BATTLE_CURRENT_TASK_SLOT;
    frame.colour = frame.fadingSpin->frameCounter - 0x3C;
    if (frame.colour < 0) {
        frame.colour = 0x80;
    } else {
        frame.colour = CosFixed(frame.colour * 102) << 7 >> 12;
    }
    GetGeomOffset(&frame.geomOffsetX, &frame.geomOffsetY);
    SetGeomOffset(0xA0, 0x5A);
    g_SuperNova_FadingSpinningYawStep = frame.fadingSpin->frameCounter << 2;
    RotMatrixXYZ(&g_SuperNova_FadingSpinningTaskParams, &frame.matrix);
    ScaleMatrix(&frame.matrix, g_SuperNova_Resource24ScaleFixed12Vector);
    frame.matrix.t[0] = 0;
    frame.matrix.t[1] = 0;
    frame.matrix.t[2] = 0xFA0;
    SetRotMatrix(&frame.matrix);
    SetTransMatrix(&frame.matrix);
    g_SuperNova_Resource24ModelDrawRequest.modelGroup = Gfx_ModelTableGetRenderObject(36, g_SuperNova_ResourceHandle);
    g_SuperNova_Resource24ModelDrawRequest.fadeLevel = frame.colour;
    g_BattleOverlayDrawListHead = BattleFx_SubmitModelDraw(&g_SuperNova_Resource24ModelDrawRequest, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleOverlayDrawListHead);
    SetGeomOffset(frame.geomOffsetX, frame.geomOffsetY);
    if (g_BattleIsPaused != 0) {
        return;
    }
    (frame.fadingSpin->frameCounter)++;
    if (frame.fadingSpin->frameCounter == 70) {
        frame.fadingSpin->ownerSlot = BATTLE_TASK_FREE;
    }
}

// Draws sprite resource 0x23 twice with opposite counter-times-eight rotations, retained scale and
// translation (0,0,6000), using ordering destination offset 0x4070 and argument one.
// Saves/restores geometry offset around 160/90. The second draw writes equal RGB 128 until count
// sixty then a fixed cosine ramp; the first draw uses the shared descriptor colour already present
// before that write. Drawing precedes pause; while unpaused increments the counter and retires
// only at exactly seventy.
// FUNCTION: FF7 0x0043dc8d
void __cdecl BattleFx_SuperNovaCounterRotatingSpritePairTask(void)
{
#pragma pack(push, 1)
    /* Locals by stack slot: see FRAME UNION in lib/codegen.h. */
    union {
        unsigned char storage[56];
        SVECTOR rotX;
        struct { unsigned char pad_to_8[0x8]; PsxMatrix matrix; };
        struct { unsigned char pad_to_28[0x28]; int geomOffsetY; };
        struct { unsigned char pad_to_2C[0x2C]; int geomOffsetX; };
        struct { unsigned char pad_to_30[0x30]; short alpha; };
        struct { unsigned char pad_to_34[0x34]; BattleFxBlasterFlashSlot *counterRot; };
    } frame;
#pragma pack(pop)

    frame.counterRot = (BattleFxBlasterFlashSlot *)BATTLE_CURRENT_TASK_SLOT;
    frame.alpha = frame.counterRot->phase - 0x3C;
    if (frame.alpha < 0) {
        frame.alpha = 0x80;
    } else {
        frame.alpha = CosFixed(frame.alpha * 102) << 7 >> 12;
    }
    GetGeomOffset(&frame.geomOffsetX, &frame.geomOffsetY);
    SetGeomOffset(0xA0, 0x5A);
    frame.rotX.vx = 0;
    frame.rotX.vy = 0;
    frame.rotX.vz = frame.counterRot->phase << 3;
    RotMatrixXYZ(&frame.rotX, &frame.matrix);
    ScaleMatrix(&frame.matrix, g_SuperNova_SpriteScaleVector);
    frame.matrix.t[0] = 0;
    frame.matrix.t[1] = 0;
    frame.matrix.t[2] = 0x1770;
    SetRotMatrix(&frame.matrix);
    SetTransMatrix(&frame.matrix);
    g_SuperNovaCounterRotatingSpriteRequest.spriteGroup = (struct BattleFxSpriteGroup *)Gfx_ModelTableGetLoadedRecord(35, g_SuperNova_ResourceHandle);
    g_SuperNovaCounterRotatingSpriteRequest.drawObj = Gfx_ModelTableGetSpriteObject(35, g_SuperNova_ResourceHandle);
    g_BattleOverlayDrawListHead = BattleFx_SubmitSpriteDraw(&g_SuperNovaCounterRotatingSpriteRequest.spriteGroup, g_BattleCurrentOrderingTable + BATTLE_OT_AFTER_SORTED_0, 1, g_BattleOverlayDrawListHead);
    frame.rotX.vx = 0;
    frame.rotX.vy = 0;
    frame.rotX.vz = -frame.counterRot->phase << 3;
    RotMatrixXYZ(&frame.rotX, &frame.matrix);
    ScaleMatrix(&frame.matrix, g_SuperNova_SpriteScaleVector);
    frame.matrix.t[0] = 0;
    frame.matrix.t[1] = 0;
    frame.matrix.t[2] = 0x1770;
    SetRotMatrix(&frame.matrix);
    SetTransMatrix(&frame.matrix);
    g_SuperNovaCounterRotatingSpriteRequest.colorB = *(char *)&frame.alpha;
    g_SuperNovaCounterRotatingSpriteRequest.colorG = g_SuperNovaCounterRotatingSpriteRequest.colorB;
    g_SuperNovaCounterRotatingSpriteRequest.colorR = g_SuperNovaCounterRotatingSpriteRequest.colorG;
    g_BattleOverlayDrawListHead = BattleFx_SubmitSpriteDraw(&g_SuperNovaCounterRotatingSpriteRequest.spriteGroup, g_BattleCurrentOrderingTable + BATTLE_OT_AFTER_SORTED_0, 1, g_BattleOverlayDrawListHead);
    SetGeomOffset(frame.geomOffsetX, frame.geomOffsetY);
    if (g_BattleIsPaused != 0) {
        return;
    }
    (frame.counterRot->phase)++;
    if (frame.counterRot->phase == 0x46) {
        frame.counterRot->ownerSlot = BATTLE_TASK_FREE;
    }
}

// Draws sprite resource 0x22 with equal RGB 128 until main-slot count sixty then a fixed cosine
// ramp. Saves geometry offset, installs 160/90, applies g_SuperNova_CounterRotSpriteTaskParams
// rotation, g_SuperNova_UnitFixed12Scale scale and translation (0,0,6000), submits to
// destination offset 0x4070 with argument one and restores the offset. Drawing precedes pause;
// while unpaused increments the counter and retires only at exactly seventy.
// FUNCTION: FF7 0x0043deb0
void __cdecl BattleFx_SuperNovaFadingSpriteTask(void)
{
#pragma pack(push, 1)
    /* Locals by stack slot: see FRAME UNION in lib/codegen.h. */
    union {
        unsigned char storage[52];
        struct { unsigned char pad_to_4[0x4]; PsxMatrix matrix; };
        struct { unsigned char pad_to_24[0x24]; int geomOffsetY; };
        struct { unsigned char pad_to_28[0x28]; int geomOffsetX; };
        struct { unsigned char pad_to_2C[0x2C]; short alpha; };
        struct { unsigned char pad_to_30[0x30]; BattleTaskSlot *fadingSprite; };
    } frame;
#pragma pack(pop)

    frame.fadingSprite = BATTLE_CURRENT_TASK_SLOT;
    frame.alpha = frame.fadingSprite->frameCounter - 0x3C;
    if (frame.alpha < 0) {
        frame.alpha = 0x80;
    } else {
        frame.alpha = CosFixed(frame.alpha * 102) << 7 >> 12;
    }
    GetGeomOffset(&frame.geomOffsetX, &frame.geomOffsetY);
    SetGeomOffset(0xA0, 0x5A);
    RotMatrixXYZ(&g_SuperNova_CounterRotSpriteTaskParams, &frame.matrix);
    ScaleMatrix(&frame.matrix, g_SuperNova_UnitFixed12Scale);
    frame.matrix.t[0] = 0;
    frame.matrix.t[1] = 0;
    frame.matrix.t[2] = 0x1770;
    SetRotMatrix(&frame.matrix);
    SetTransMatrix(&frame.matrix);
    g_SuperNovaFadingSpriteRequest.spriteGroup = (struct BattleFxSpriteGroup *)Gfx_ModelTableGetLoadedRecord(34, g_SuperNova_ResourceHandle);
    g_SuperNovaFadingSpriteRequest.drawObj = Gfx_ModelTableGetSpriteObject(34, g_SuperNova_ResourceHandle);
    g_SuperNovaFadingSpriteRequest.colorB = *(char *)&frame.alpha;
    g_SuperNovaFadingSpriteRequest.colorG = g_SuperNovaFadingSpriteRequest.colorB;
    g_SuperNovaFadingSpriteRequest.colorR = g_SuperNovaFadingSpriteRequest.colorG;
    g_BattleOverlayDrawListHead = BattleFx_SubmitSpriteDraw(&g_SuperNovaFadingSpriteRequest.spriteGroup, g_BattleCurrentOrderingTable + BATTLE_OT_AFTER_SORTED_0, 1, g_BattleOverlayDrawListHead);
    SetGeomOffset(frame.geomOffsetX, frame.geomOffsetY);
    if (g_BattleIsPaused != 0) {
        return;
    }
    (frame.fadingSprite->frameCounter)++;
    if (frame.fadingSprite->frameCounter == 70) {
        frame.fadingSprite->ownerSlot = BATTLE_TASK_FREE;
    }
}

// Returns while paused; otherwise emits BattleFx_SuperNovaDampedParticleModelTask on even main-slot
// counters. Before count 140 uses X -3000 through 2999, Y zero, Z -1000 through 2999, zero X/Z
// velocity, negative Y velocity -500 through -1999, scale 0x800 through 0x3FFF, random model index
// zero through two and duration twenty. At and after 140 sets global damping
// g_SuperNova_ParticleVelocityDampingQ12 to 0xF00 and uses X -5000 through 4999, Y -500 through -1,
// Z -2000 through -1, Y velocity -50 through -249, positive Z velocity 381 through 780 and scale
// 0x400 through 0x2FFF. Increments the emitter counter and retires only at exactly 220; disabled
// constant branches do not consume randomness.
// FUNCTION: FF7 0x0043e028
void __cdecl BattleFx_SuperNovaDampedParticleModelEmitterTask(void)
{
    BattleTaskSlot *taskPtr;
    short zRoll;
    int scaleValue;
    BattleFxSuperNovaDampedParticle *particle;
    int height;

    taskPtr = BATTLE_CURRENT_TASK_SLOT;
    if (g_BattleIsPaused != 0) {
        return;
    }
    if (taskPtr->frameCounter < 140) {
        if ((taskPtr->frameCounter % 2) == 0) {
            particle = (BattleFxSuperNovaDampedParticle *)BATTLE_NEW_TASK_SLOT(BattleFx_SuperNovaDampedParticleModelTask);
            zRoll = rand() % 0xFA0;
            particle->posX = rand() % 6000 - 3000;
            particle->posY = 0;
            particle->posZ = zRoll - 1000;
            particle->velocityX = 0;
            particle->velocityY = 0xFFFFFE0C - rand() % 1500;
            particle->velocityZ = 0;
            if (DEAD_IN_RETAIL != 0) {
                scaleValue = 0x4000 /* 4.0 */;
            } else {
                scaleValue = rand() % 0x3800 + 0x800;
            }
            particle->scale = scaleValue;
            particle->gravity = 0;
            particle->resourceIndex = rand() % 3;
            particle->duration = 20;
        }
    } else {
        g_SuperNova_ParticleVelocityDampingQ12 = 0xF00;
        if ((taskPtr->frameCounter % 2) == 0) {
            particle = (BattleFxSuperNovaDampedParticle *)BATTLE_NEW_TASK_SLOT(BattleFx_SuperNovaDampedParticleModelTask);
            particle->posX = rand() % 10000 - 5000;
            if (DEAD_IN_RETAIL != 0) {
                height = 0;
            } else {
                height = rand() % 500 - 500;
            }
            particle->posY = height;
            particle->posZ = rand() % 2000 - 2000;
            particle->velocityX = 0;
            particle->velocityY = 0xFFFFFFCE - rand() % 200;
            particle->velocityZ = 780 - rand() % 400;
            particle->scale = rand() % 0x2C00 + 0x400;
            particle->gravity = 0;
            particle->resourceIndex = rand() % 3;
            particle->duration = 20;
        }
    }
    (taskPtr->frameCounter)++;
    if (taskPtr->frameCounter == 220) {
        taskPtr->ownerSlot = BATTLE_TASK_FREE;
    }
}

// Draws the current main model particle with counter-derived rotation, uniform saved scale and
// position composed with g_BattleCameraTransform. Selects its resource through the slot index;
// before the final eight duration counts uses mode zero/brightness 128, otherwise mode eight and a
// remaining-time sine brightness. Drawing precedes pause. While unpaused damps all velocity shorts
// by g_SuperNova_ParticleVelocityDampingQ12 shifted by twelve, adds saved Y acceleration, advances
// position and counter, and retires only at equality with duration. Packed frame retains
// matrix/vector layout.
// FUNCTION: FF7 0x0043e2b5
void __cdecl BattleFx_SuperNovaDampedParticleModelTask(void)
{
#pragma pack(push, 1)
    /* Locals by stack slot: see FRAME UNION in lib/codegen.h. */
    union {
        unsigned char storage[64];
        SVECTOR rotX;
        struct { unsigned char pad_to_8[0x8]; PsxMatrix rotMatrix; };
        struct { unsigned char pad_to_28[0x28]; short remaining; };
        struct { unsigned char pad_to_2C[0x2C]; BattleFxSuperNovaDampedParticle *particle; };
        struct { unsigned char pad_to_30[0x30]; VECTOR scaleX; };
    } frame;
#pragma pack(pop)

    frame.particle = (BattleFxSuperNovaDampedParticle *)BATTLE_CURRENT_TASK_SLOT;
    frame.rotX.vx = frame.particle->timer * -0x100;
    frame.rotX.vy = frame.particle->timer * 0x64;
    frame.rotX.vz = frame.particle->timer * 0x14;
    RotMatrix(&frame.rotX, &frame.rotMatrix);
    frame.scaleX.vz = frame.particle->scale;
    frame.scaleX.vy = frame.scaleX.vz;
    frame.scaleX.vx = frame.scaleX.vy;
    ScaleMatrix(&frame.rotMatrix, &frame.scaleX);
    frame.rotMatrix.t[0] = frame.particle->posX;
    frame.rotMatrix.t[1] = frame.particle->posY;
    frame.rotMatrix.t[2] = frame.particle->posZ;
    MultiplyMatrix(&g_BattleCameraTransform, &frame.rotMatrix, &frame.rotMatrix);
    SetRotMatrix(&frame.rotMatrix);
    SetTransMatrix(&frame.rotMatrix);
    g_SuperNova_MainModelParticleDrawRequest.modelGroup = Gfx_ModelTableGetRenderObject(g_SuperNova_MainModelParticleResourceFieldOffsets[frame.particle->resourceIndex], g_SuperNova_ResourceHandle);
    if (frame.particle->timer < frame.particle->duration - 8) {
        g_SuperNova_MainModelParticleDrawRequest.flags = 0;
        g_SuperNova_MainModelParticleDrawRequest.fadeLevel = 128;
    } else {
        frame.remaining = frame.particle->duration - frame.particle->timer;
        g_SuperNova_MainModelParticleDrawRequest.flags = 8;
        g_SuperNova_MainModelParticleDrawRequest.fadeLevel = SinFixed(frame.remaining << 7) << 7 >> 12;
    }
    g_BattleOverlayDrawListHead = BattleFx_SubmitModelDraw(&g_SuperNova_MainModelParticleDrawRequest, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleOverlayDrawListHead);
    if (g_BattleIsPaused != 0) {
        return;
    }
    frame.particle->velocityX = frame.particle->velocityX * g_SuperNova_ParticleVelocityDampingQ12 >> 12;
    frame.particle->velocityY = frame.particle->velocityY * g_SuperNova_ParticleVelocityDampingQ12 >> 12;
    frame.particle->velocityZ = frame.particle->velocityZ * g_SuperNova_ParticleVelocityDampingQ12 >> 12;
    frame.particle->velocityY += frame.particle->gravity;
    frame.particle->posX += frame.particle->velocityX;
    frame.particle->posY += frame.particle->velocityY;
    frame.particle->posZ += frame.particle->velocityZ;
    (frame.particle->timer)++;
    if (frame.particle->timer == frame.particle->duration) {
        frame.particle->ownerSlot = BATTLE_TASK_FREE;
    }
}

// Draws model resource 0x26 twice at the main-slot position/uniform scale composed with
// g_BattleCameraTransform, using different counter-derived rotations, modes zero/eight and ordering
// destinations 0x406C/0x50 with brightness 128. Drawing precedes pause. While unpaused emits three
// BattleFx_SuperNovaGravitySpriteParticleTask tasks at random yaw -1024 through 1023, using radius half
// the current scale plus 500 and rotated velocity radius 200, with emitted Y fixed zero. Increases
// the parent scale by 64, advances its counter and retires only at exactly 240; packed frame
// retains matrix/vector layout.
// FUNCTION: FF7 0x0043e50c
void __cdecl BattleFx_SuperNovaExpandingModelEmitterTask(void)
{
#pragma pack(push, 1)
    /* Locals by stack slot: see FRAME UNION in lib/codegen.h. */
    union {
        unsigned char storage[112];
        SVECTOR rotX;
        struct { unsigned char pad_to_C[0xC]; SVECTOR vecX; };
        struct { unsigned char pad_to_14[0x14]; PsxMatrix rotMatrix; };
        struct { unsigned char pad_to_34[0x34]; BattleFxPositionedSpriteSlot *child; };
        struct { unsigned char pad_to_38[0x38]; short emitIndex; };
        struct { unsigned char pad_to_3C[0x3C]; BattleFxSuperNovaEmitter *emitter; };
        struct { unsigned char pad_to_60[0x60]; VECTOR scaleX; };
    } frame;
#pragma pack(pop)

    frame.emitter = (BattleFxSuperNovaEmitter *)BATTLE_CURRENT_TASK_SLOT;
    frame.rotX.vx = frame.emitter->frameCounter << 5;
    frame.rotX.vy = frame.emitter->frameCounter << 4;
    frame.rotX.vz = 0;
    RotMatrix(&frame.rotX, &frame.rotMatrix);
    frame.scaleX.vz = frame.emitter->radius;
    frame.scaleX.vy = frame.scaleX.vz;
    frame.scaleX.vx = frame.scaleX.vy;
    ScaleMatrix(&frame.rotMatrix, &frame.scaleX);
    frame.rotMatrix.t[0] = frame.emitter->posX;
    frame.rotMatrix.t[1] = frame.emitter->posY;
    frame.rotMatrix.t[2] = frame.emitter->posZ;
    MultiplyMatrix(&g_BattleCameraTransform, &frame.rotMatrix, &frame.rotMatrix);
    SetRotMatrix(&frame.rotMatrix);
    SetTransMatrix(&frame.rotMatrix);
    g_SuperNova_Model26ParticleDrawRequest.modelGroup = Gfx_ModelTableGetRenderObject(38, g_SuperNova_ResourceHandle);
    g_SuperNova_Model26ParticleDrawRequest.flags = 0;
    g_SuperNova_Model26ParticleDrawRequest.fadeLevel = 128;
    g_BattleOverlayDrawListHead = BattleFx_SubmitModelDraw(&g_SuperNova_Model26ParticleDrawRequest, g_BattleCurrentOrderingTable + BATTLE_OT_SORTED_LAST, 0, g_BattleOverlayDrawListHead);
    frame.rotX.vx = frame.emitter->frameCounter << 5;
    frame.rotX.vy = frame.emitter->frameCounter * -0x20;
    frame.rotX.vz = 0;
    RotMatrix(&frame.rotX, &frame.rotMatrix);
    frame.scaleX.vz = frame.emitter->radius;
    frame.scaleX.vy = frame.scaleX.vz;
    frame.scaleX.vx = frame.scaleX.vy;
    ScaleMatrix(&frame.rotMatrix, &frame.scaleX);
    frame.rotMatrix.t[0] = frame.emitter->posX;
    frame.rotMatrix.t[1] = frame.emitter->posY;
    frame.rotMatrix.t[2] = frame.emitter->posZ;
    MultiplyMatrix(&g_BattleCameraTransform, &frame.rotMatrix, &frame.rotMatrix);
    SetRotMatrix(&frame.rotMatrix);
    SetTransMatrix(&frame.rotMatrix);
    g_SuperNova_Model26ParticleDrawRequest.modelGroup = Gfx_ModelTableGetRenderObject(38, g_SuperNova_ResourceHandle);
    g_SuperNova_Model26ParticleDrawRequest.flags = 8;
    g_SuperNova_Model26ParticleDrawRequest.fadeLevel = 128;
    g_BattleOverlayDrawListHead = BattleFx_SubmitModelDraw(&g_SuperNova_Model26ParticleDrawRequest, g_BattleCurrentOrderingTable + 0x50, 0xC, g_BattleOverlayDrawListHead);
    if (g_BattleIsPaused != 0) {
        return;
    }
    for (frame.emitIndex = 0; frame.emitIndex < 3; frame.emitIndex++) {
        frame.child = (BattleFxPositionedSpriteSlot *)BATTLE_NEW_TASK_SLOT(BattleFx_SuperNovaGravitySpriteParticleTask);
        frame.rotX.vx = 0;
        frame.rotX.vy = (rand() % 2048) - 0x400;
        frame.rotX.vz = 0;
        RotMatrixXYZ(&frame.rotX, &frame.rotMatrix);
        frame.vecX.vx = 0;
        frame.vecX.vy = 0;
        frame.vecX.vz = (frame.emitter->radius) / 2 + 500;
        TransformVectorToInt16(&frame.rotMatrix, &frame.vecX, &frame.vecX);
        frame.child->posX = frame.emitter->posX + frame.vecX.vx;
        frame.child->posY = 0;
        frame.child->posZ = frame.emitter->posZ + frame.vecX.vz;
        frame.vecX.vx = 0;
        frame.vecX.vy = 0;
        frame.vecX.vz = 200;
        TransformVectorToInt16(&frame.rotMatrix, &frame.vecX, (void *)((int)frame.child + 0xC));
    }
    frame.emitter->radius += 64;
    (frame.emitter->frameCounter)++;
    if (frame.emitter->frameCounter == 240) {
        frame.emitter->endFlag = 0xFFFF;
    }
}

// Per-frame step for the current effect slot. Installs a billboard matrix from the slot position
// at scale 0x1000, loads table entry 0x25 of g_SuperNova_ResourceHandle into the animated
// sprite request and g_SuperNova_AnimatedSpriteRequest.drawObj via Gfx_ModelTableGetLoadedRecord and
// Gfx_ModelTableGetSpriteObject, and submits that sprite on the overlay draw list at
// g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, chained through g_BattleOverlayDrawListHead. Unless
// g_BattleIsPaused is set, it integrates the position by the velocities, subtracts 0x32 from velY
// each frame, bumps frame and kills the slot (ownerSlot = BATTLE_TASK_FREE) on frame 0x14.
// FUNCTION: FF7 0x0043e85e
void __cdecl BattleFx_SuperNovaGravitySpriteParticleTask(void)
{
    BattleLimitCosmoMemoryProjectile *task;

    task = (BattleLimitCosmoMemoryProjectile *)BATTLE_CURRENT_TASK_SLOT;
    BattleFx_InstallBillboardMatrix(&task->posX, 0x1000 /* 1.0 */, 0);
    g_SuperNova_AnimatedSpriteRequest.spriteGroup = (struct BattleFxSpriteGroup *)Gfx_ModelTableGetLoadedRecord(37, g_SuperNova_ResourceHandle);
    g_SuperNova_AnimatedSpriteRequest.drawObj = Gfx_ModelTableGetSpriteObject(37, g_SuperNova_ResourceHandle);
    g_BattleOverlayDrawListHead = BattleFx_SubmitSpriteDraw(&g_SuperNova_AnimatedSpriteRequest, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleOverlayDrawListHead);
    if (g_BattleIsPaused != 0) {
        return;
    }
    task->posX += task->velX;
    task->posY += task->velY;
    task->posZ += task->velZ;
    task->velY += -50;
    (task->frame)++;
    if (task->frame == 20) {
        task->ownerSlot = BATTLE_TASK_FREE;
    }
}

// Draws model resource 0x1E with g_SuperNova_Model1EParticleRotationVector rotation,
// g_SuperNova_Model1EParticleScaleVector scale and the current main-slot position composed with
// g_BattleCameraTransform. Drawing precedes pause; while unpaused advances the counter and retires
// only at exactly 119.
// FUNCTION: FF7 0x0043e962
void __cdecl BattleFx_SuperNovaStaticModelTask(void)
{
#pragma pack(push, 1)
    /* Locals by stack slot: see FRAME UNION in lib/codegen.h. */
    union {
        unsigned char storage[72];
        struct { unsigned char pad_to_4[0x4]; PsxMatrix rotMatrix; };
        struct { unsigned char pad_to_24[0x24]; BattleFxEnergyOrbTrailModel *record; };
    } frame;
#pragma pack(pop)

    frame.record = (BattleFxEnergyOrbTrailModel *)BATTLE_CURRENT_TASK_SLOT;
    RotMatrix(&g_SuperNova_Model1EParticleRotationVector, &frame.rotMatrix);
    ScaleMatrix(&frame.rotMatrix, g_SuperNova_Model1EParticleScaleVector);
    frame.rotMatrix.t[0] = frame.record->posX;
    frame.rotMatrix.t[1] = frame.record->posY;
    frame.rotMatrix.t[2] = frame.record->posZ;
    MultiplyMatrix(&g_BattleCameraTransform, &frame.rotMatrix, &frame.rotMatrix);
    SetRotMatrix(&frame.rotMatrix);
    SetTransMatrix(&frame.rotMatrix);
    g_SuperNova_Model1EParticleDrawRequest.modelGroup = Gfx_ModelTableGetRenderObject(30, g_SuperNova_ResourceHandle);
    g_BattleOverlayDrawListHead = BattleFx_SubmitModelDraw(&g_SuperNova_Model1EParticleDrawRequest, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleOverlayDrawListHead);
    if (g_BattleIsPaused != 0) {
        return;
    }
    (frame.record->frameCount)++;
    if (frame.record->frameCount == 119) {
        frame.record->ownerSlot = BATTLE_TASK_FREE;
    }
}

// Selects model resource 0x1D and retained geometry pointer, building its scaled main-slot
// transform. Through count thirty submits the ordinary model; afterwards sets resource 0x2B opcode
// 9 to four and calls BattleFx_SuperNovaDrawRankedTriangleMesh with the displacement/selection arrays and matrix. Drawing
// precedes pause. While unpaused at count thirty initializes geometry through BattleFx_SuperNovaSeedTriangleDeltas, and
// from thirty through 45 marks twenty ranked entries per invocation selected. At every count at
// least thirty calls BattleFx_SuperNovaStepScatteringTriangles, then advances the counter and retires only at exactly ninety.
// FUNCTION: FF7 0x0043ea59
void __cdecl BattleFx_SuperNovaShatteringModel2BTask(void)
{
#pragma pack(push, 1)
    /* Locals by stack slot: see FRAME UNION in lib/codegen.h. */
    union {
        unsigned char storage[80];
        struct { unsigned char pad_to_4[0x4]; PsxMatrix rotMatrix; };
        struct { unsigned char pad_to_24[0x24]; short entryIndex; };
        struct { unsigned char pad_to_28[0x28]; short groupIndex; };
        struct { unsigned char pad_to_2C[0x2C]; BattleFxCosmoMemoryRingSlot *record; };
    } frame;
#pragma pack(pop)

    frame.record = (BattleFxCosmoMemoryRingSlot *)BATTLE_CURRENT_TASK_SLOT;
    g_SuperNova_Model1DGeometryDrawRequest.modelGroup = (int)&g_SuperNova_TriangleMeshResource2B;
    g_SuperNova_Model1DParticleDrawRequest.modelGroup = Gfx_ModelTableGetRenderObject(29, g_SuperNova_ResourceHandle);
    RotMatrix(&g_SuperNova_Model1DParticleRotationVector, &frame.rotMatrix);
    ScaleMatrix(&frame.rotMatrix, g_SuperNova_Model1DParticleScaleVector);
    frame.rotMatrix.t[0] = frame.record->posX;
    frame.rotMatrix.t[1] = frame.record->posY;
    frame.rotMatrix.t[2] = frame.record->posZ;
    MultiplyMatrix(&g_BattleCameraTransform, &frame.rotMatrix, &frame.rotMatrix);
    if (frame.record->timer <= 30) {
        SetRotMatrix(&frame.rotMatrix);
        SetTransMatrix(&frame.rotMatrix);
        g_BattleOverlayDrawListHead = BattleFx_SubmitModelDraw(&g_SuperNova_Model1DParticleDrawRequest, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleOverlayDrawListHead);
    } else {
        Gfx_SetPsxPrimQuadState(9, 4, (GfxPsxSpriteQuadState *)(Gfx_ModelTableGetSpriteObject(43, g_SuperNova_ResourceHandle)));
        g_BattleOverlayDrawListHead = BattleFx_SuperNovaDrawRankedTriangleMesh((struct BattleFxSuperNovaGeometry *)&g_SuperNova_Model1DGeometryDrawRequest, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleOverlayDrawListHead, (struct Vec3sPacked *)g_SuperNova_ActiveMeshIndicesPtr, g_SuperNova_ActiveTriangleBufferPtr, &frame.rotMatrix);
    }
    if (g_BattleIsPaused != 0) {
        return;
    }
    if (frame.record->timer == 30) {
        BattleFx_SuperNovaSeedTriangleDeltas((int)&g_SuperNova_TriangleMeshResource2B, 2);
    }
    if (frame.record->timer >= 30 && frame.record->timer < 46) {
        frame.groupIndex = frame.record->timer - 0x1E;
        for (frame.entryIndex = 0; frame.entryIndex < 20; frame.entryIndex++) {
            g_SuperNova_ActiveTriangleBufferPtr[g_SuperNova_ActiveTriangleSubBufferPtr[frame.groupIndex * 0x14 + frame.entryIndex]] = 1;
        }
    }
    if (frame.record->timer >= 30) {
        BattleFx_SuperNovaStepScatteringTriangles();
    }
    (frame.record->timer)++;
    if (frame.record->timer == 90) {
        frame.record->ownerSlot = BATTLE_TASK_FREE;
    }
}

// Draws signed-count triangle records from `geometry`. For each uses its three signed
// vertex offsets to compute a short centroid and centered triples, rotates from the corresponding
// `selection` short, adds the eight-byte-stride `displacement` and composes with `node`.
// Installs/project-transforms the three vertices; when queried flags lack 0x60000 and the other
// query is positive or selection is positive, fills the retained PSX triangle with record texture
// words and descriptor/record brightness then submits it. Advances displacement by eight and
// triangle record by sixteen, returning the retained render-state block pointer. unusedArg2/unusedArg3/unusedArg4
// are unused here.
// FUNCTION: FF7 0x0043ec51
int __cdecl BattleFx_SuperNovaDrawRankedTriangleMesh(BattleFxSuperNovaGeometry *geometry, int unusedArg2, int unusedArg3, int unusedArg4, Vec3sPacked *displacement, short *selection, void *node)
{
    int recordBase;
    short textureWord;
    Vec3sPacked *vertB;
    int padGap; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    short brightness;
    BattleFxTriangleScratch *scratchBlk;
    BattleFxRankedTriangleRecord *recordCursor;
    int padWord[2]; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    int i;
    PsxMatrix *rotation;
    int padField; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    int unused; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    Vec3sPacked *vertexAPtr;
    int numberTriList;
    Vec3sPacked *vertC;
    int capBits;
    int supported[2];
    BattleFxTriangleRenderBlock *renderBlock;
    int outElems[2];
    PsxMatrix *composedMatrix;
    int scratchPtr;

    scratchBlk = (BattleFxTriangleScratch *)Gfx_GetPsxScratchpadPtr(0);
    rotation = (PsxMatrix *)((int)scratchBlk + 0x28);
    composedMatrix = (PsxMatrix *)((int)rotation + 0x1E);
    scratchPtr = (int)composedMatrix + 0x1E;
    recordBase = geometry->recordBlock + 4;
    recordCursor = (BattleFxRankedTriangleRecord *)(recordBase + *(int *)geometry->recordBlock);
    renderBlock = (BattleFxTriangleRenderBlock *)Gfx_GetPsxPacketScratchPtr();
    numberTriList = recordCursor->numberTriList;
    recordCursor = (BattleFxRankedTriangleRecord *)((char *)recordCursor + 2);
    textureWord = recordCursor->numberTriList & 0x19F | geometry->textureBits;
    recordCursor = (BattleFxRankedTriangleRecord *)((char *)recordCursor + 2);
    for (i = 0; i < numberTriList; i++) {
        vertexAPtr = (Vec3sPacked *)(recordBase + recordCursor->numberTriList);
        vertB = (Vec3sPacked *)(recordBase + recordCursor->vertexBOffset);
        vertC = (Vec3sPacked *)(recordBase + recordCursor->vertexCOffset);
        scratchBlk->deltaAX = selection[i] << 8;
        scratchBlk->deltaAY = selection[i] << 7;
        scratchBlk->deltaAZ = 0;
        RotMatrixXYZ(scratchBlk, rotation);
        scratchBlk->centroidX = (vertexAPtr->vx + vertB->vx + vertC->vx) / 3;
        scratchBlk->centroidY = (vertexAPtr->vy + vertB->vy + vertC->vy) / 3;
        scratchBlk->centroidZ = (vertexAPtr->vz + vertB->vz + vertC->vz) / 3;
        scratchBlk->deltaAX = vertexAPtr->vx - scratchBlk->centroidX;
        scratchBlk->deltaAY = vertexAPtr->vy - scratchBlk->centroidY;
        scratchBlk->deltaAZ = vertexAPtr->vz - scratchBlk->centroidZ;
        scratchBlk->deltaBX = vertB->vx - scratchBlk->centroidX;
        scratchBlk->deltaBY = vertB->vy - scratchBlk->centroidY;
        scratchBlk->deltaBZ = vertB->vz - scratchBlk->centroidZ;
        scratchBlk->deltaCX = vertC->vx - scratchBlk->centroidX;
        scratchBlk->deltaCY = vertC->vy - scratchBlk->centroidY;
        scratchBlk->deltaCZ = vertC->vz - scratchBlk->centroidZ;
        rotation->t[0] = scratchBlk->centroidX + displacement->vx;
        rotation->t[1] = scratchBlk->centroidY + displacement->vy;
        rotation->t[2] = scratchBlk->centroidZ + displacement->vz;
        MultiplyMatrix(node, rotation, composedMatrix);
        SetRotMatrix(composedMatrix);
        SetTransMatrix(composedMatrix);
        RefreshGlobalTransformState();
        StoreDeferredDrawArgs(scratchBlk, (char *)scratchBlk + 8, (char *)scratchBlk + 0x10);
        ApplyDeferredDrawArgs();
        Gfx_PsxStoreClearFlag(&capBits);
        if ((capBits & 0x60000) == 0) {
            Gfx_PsxStoreFrontFacing(supported);
            if (supported[0] > 0 || selection[i] > 0) {
                renderBlock->opcode = 0x7000000;
                Gfx_ReadTransformOrderingDepth2(outElems);
                renderBlock->uv0Clut = recordCursor->uv0Clut;
                renderBlock->triangleCount = recordCursor[1].numberTriList;
                renderBlock->vertexBOffset = recordCursor[1].vertexBOffset;
                renderBlock->textureWord = textureWord;
                if ((geometry->flags & 0x80) != 0) {
                    brightness = recordCursor->brightness & 0xFF;
                    renderBlock->color = brightness << 0x10 | 0x24000000 | brightness << 8 | brightness;
                } else {
                    brightness = geometry->brightness;
                    renderBlock->color = brightness << 0x10 | 0x24000000 | brightness << 8 | brightness;
                }
                Gfx_DrawPsxPrimitive(renderBlock);
            }
        }
        displacement = (Vec3sPacked *)((char *)displacement + 8);
        recordCursor = (BattleFxRankedTriangleRecord *)((char *)recordCursor + 0x10);
    }
    return (int)renderBlock;
}

// Stores meshSourcePtr as the current data pointer, locates its relative table header and signed record
// count, then follows each stride-16 short offset and divides its coordinate triple by divisor into
// eight-byte g_SuperNova_TriangleRecordsBuffer records; no zero-divisor guard appears.
// FUNCTION: FF7 0x0043f050
void __cdecl BattleFx_SuperNovaSeedTriangleDeltas(int meshSourcePtr, short divisor)
{
    short triCnt;
    int dataBase;
    Vec3sPacked *vertex;
    int tablePtr;
    short index;
    int padField; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */

    g_SuperNova_TriangleRankingSourcePtr = meshSourcePtr;
    dataBase = g_SuperNova_TriangleRankingSourcePtr + 4;
    tablePtr = dataBase + *(int *)g_SuperNova_TriangleRankingSourcePtr;
    triCnt = *(short *)tablePtr;
    tablePtr += 4;
    for (index = 0; index < triCnt; index++) {
        vertex = (Vec3sPacked *)(dataBase + *(short *)((char *)tablePtr + (index << 3) * 2));
        g_SuperNova_TriangleRecordsBuffer[index].deltaX = vertex->vx / divisor;
        g_SuperNova_TriangleRecordsBuffer[index].deltaY = vertex->vy / divisor;
        g_SuperNova_TriangleRecordsBuffer[index].deltaZ = vertex->vz / divisor;
    }
}

// For each active g_SuperNova_ActiveTriangleBufferPtr word, adds three g_SuperNova_TriangleRecordsBuffer delta words to matching g_SuperNova_ActiveMeshIndicesPtr
// position words, subtracts one tenth from each delta, and increments the active word.
// FUNCTION: FF7 0x0043f11f
void __cdecl BattleFx_SuperNovaStepScatteringTriangles(void)
{
    short i;

    for (i = 0; i < g_SuperNova_TriangleRankingCount; i++) {
        if (g_SuperNova_ActiveTriangleBufferPtr[i] > 0) {
            g_SuperNova_ActiveMeshIndicesPtr[i].dispX += g_SuperNova_TriangleRecordsBuffer[i].deltaX;
            g_SuperNova_ActiveMeshIndicesPtr[i].dispY += g_SuperNova_TriangleRecordsBuffer[i].deltaY;
            g_SuperNova_ActiveMeshIndicesPtr[i].dispZ += g_SuperNova_TriangleRecordsBuffer[i].deltaZ;
            g_SuperNova_TriangleRecordsBuffer[i].deltaX -= (short)(g_SuperNova_TriangleRecordsBuffer[i].deltaX / 10);
            g_SuperNova_TriangleRecordsBuffer[i].deltaY -= (short)(g_SuperNova_TriangleRecordsBuffer[i].deltaY / 10);
            g_SuperNova_TriangleRecordsBuffer[i].deltaZ -= (short)(g_SuperNova_TriangleRecordsBuffer[i].deltaZ / 10);
            (g_SuperNova_ActiveTriangleBufferPtr[i])++;
        }
    }
}

// Selects model resource 0x1C and geometry g_SuperNova_TriangleMeshResource29, building its scaled main-slot transform.
// Through count thirty submits the ordinary model; afterwards sets resource 0x29 opcode 9 to four
// and calls BattleFx_SuperNovaDrawRankedTriangleMesh with displacement/selection arrays and matrix. Drawing precedes pause.
// While unpaused at count thirty initializes geometry through BattleFx_SuperNovaSeedTriangleDeltas, and
// from thirty through 45 marks twenty ranked entries per invocation selected. At every count at
// least thirty calls BattleFx_SuperNovaStepScatteringTriangles, then advances the counter and retires
// only at exactly ninety.
// FUNCTION: FF7 0x0043f2ae
void __cdecl BattleFx_SuperNovaShatteringModel29Task(void)
{
#pragma pack(push, 1)
    /* Locals by stack slot: see FRAME UNION in lib/codegen.h. */
    union {
        unsigned char storage[80];
        struct { unsigned char pad_to_4[0x4]; PsxMatrix rotMatrix; };
        struct { unsigned char pad_to_24[0x24]; short entryIndex; };
        struct { unsigned char pad_to_28[0x28]; short groupIndex; };
        struct { unsigned char pad_to_2C[0x2C]; BattleFxCosmoMemoryRingSlot *record; };
    } frame;
#pragma pack(pop)

    frame.record = (BattleFxCosmoMemoryRingSlot *)BATTLE_CURRENT_TASK_SLOT;
    g_SuperNova_Model1CGeometryDrawRequest.modelGroup = (int)&g_SuperNova_TriangleMeshResource29;
    g_SuperNova_Model1CParticleDrawRequest.modelGroup = Gfx_ModelTableGetRenderObject(28, g_SuperNova_ResourceHandle);
    RotMatrix(&g_SuperNova_Model1CParticleRotationVector, &frame.rotMatrix);
    ScaleMatrix(&frame.rotMatrix, g_SuperNova_Model1CParticleScaleVector);
    frame.rotMatrix.t[0] = frame.record->posX;
    frame.rotMatrix.t[1] = frame.record->posY;
    frame.rotMatrix.t[2] = frame.record->posZ;
    MultiplyMatrix(&g_BattleCameraTransform, &frame.rotMatrix, &frame.rotMatrix);
    if (frame.record->timer <= 30) {
        SetRotMatrix(&frame.rotMatrix);
        SetTransMatrix(&frame.rotMatrix);
        g_BattleOverlayDrawListHead = BattleFx_SubmitModelDraw(&g_SuperNova_Model1CParticleDrawRequest, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleOverlayDrawListHead);
    } else {
        Gfx_SetPsxPrimQuadState(9, 4, (GfxPsxSpriteQuadState *)(Gfx_ModelTableGetSpriteObject(41, g_SuperNova_ResourceHandle)));
        g_BattleOverlayDrawListHead = BattleFx_SuperNovaDrawRankedTriangleMesh((struct BattleFxSuperNovaGeometry *)&g_SuperNova_Model1CGeometryDrawRequest, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleOverlayDrawListHead, (struct Vec3sPacked *)g_SuperNova_ActiveMeshIndicesPtr, g_SuperNova_ActiveTriangleBufferPtr, &frame.rotMatrix);
    }
    if (g_BattleIsPaused != 0) {
        return;
    }
    if (frame.record->timer == 30) {
        BattleFx_SuperNovaSeedTriangleDeltas((int)&g_SuperNova_TriangleMeshResource29, 2);
    }
    if (frame.record->timer >= 30 && frame.record->timer < 46) {
        frame.groupIndex = frame.record->timer - 0x1E;
        for (frame.entryIndex = 0; frame.entryIndex < 20; frame.entryIndex++) {
            g_SuperNova_ActiveTriangleBufferPtr[g_SuperNova_ActiveTriangleSubBufferPtr[frame.groupIndex * 0x14 + frame.entryIndex]] = 1;
        }
    }
    if (frame.record->timer >= 30) {
        BattleFx_SuperNovaStepScatteringTriangles();
    }
    (frame.record->timer)++;
    if (frame.record->timer == 90) {
        frame.record->ownerSlot = BATTLE_TASK_FREE;
    }
}

// Per-frame step for the current effect slot. On frame 1 it emits a full white flash,
// BattleFx_FlashScreenWhite(0xFF, 0xFF, 0xFF) into g_BattleOverlayDrawListHead; on every other frame it installs
// the billboard matrix from the slot position at scale 0x7F00, takes the model id from the table at
// g_SuperNova_FrameChoiceModelFieldByFrame indexed by the frame counter, sets g_SuperNova_FrameChoiceModelDrawRequest.fadeLevel to 0x1000 on frame 4 and 0
// otherwise, and submits a model draw with BattleFx_SubmitModelDraw(g_BattleCurrentOrderingTable + BATTLE_OT_AFTER_SORTED_5, 3).
// Unless g_BattleIsPaused is set it bumps frameCounter and kills the slot with BATTLE_TASK_FREE in
// ownerSlot on frame 6.
// FUNCTION: FF7 0x0043f4a6
void __cdecl BattleFx_SuperNovaFlashModelSequenceTask(void)
{
    BattleTaskSlot *task;

    task = BATTLE_CURRENT_TASK_SLOT;
    if (task->frameCounter == 1) {
        g_BattleOverlayDrawListHead = BattleFx_FlashScreenWhite(0xFF, 0xFF, 0xFF);
    } else {
        BattleFx_InstallBillboardMatrix((short *)task->data, 0x7F00 /* 7.9375 */, 0);
        g_SuperNova_FrameChoiceModelDrawRequest.modelGroup = Gfx_ModelTableGetRenderObject(g_SuperNova_FrameChoiceModelFieldByFrame[task->frameCounter], g_SuperNova_ResourceHandle);
        g_SuperNova_FrameChoiceModelDrawRequest.fadeLevel = (task->frameCounter - 4 != 0 ? 0xFFFFF000 : 0) + 4096;
        g_BattleOverlayDrawListHead = BattleFx_SubmitModelDraw(&g_SuperNova_FrameChoiceModelDrawRequest, g_BattleCurrentOrderingTable + BATTLE_OT_AFTER_SORTED_5, 3, g_BattleOverlayDrawListHead);
    }
    if (g_BattleIsPaused != 0) {
        return;
    }
    (task->frameCounter)++;
    if (task->frameCounter == 6) {
        task->ownerSlot = BATTLE_TASK_FREE;
    }
}

// Builds a sine-scaled billboard for the current slot, reads model field 0x1B, and submits its
// draw while clearing g_SuperNova_SineBillboardDrawRequest.fadeLevel; when unpaused advances the slot counter and retires it exactly
// at 8.
// FUNCTION: FF7 0x0043f59c
void __cdecl BattleFx_SuperNovaSineScaledBillboardModelTask(void)
{
    BattleFxSuperNovaSineBillboardTask *task;

    task = (BattleFxSuperNovaSineBillboardTask *)BATTLE_CURRENT_TASK_SLOT;
    BattleFx_InstallBillboardMatrix(&task->billboardMatrix, SinFixed(task->frame << 7) * 0x3000 /* 3.0 */ >> 12, 0xFFFFFC18);
    g_SuperNova_SineBillboardDrawRequest.fadeLevel = 0;
    g_SuperNova_SineBillboardDrawRequest.modelGroup = Gfx_ModelTableGetRenderObject(27, g_SuperNova_ResourceHandle);
    g_BattleOverlayDrawListHead = BattleFx_SubmitModelDraw(&g_SuperNova_SineBillboardDrawRequest, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleOverlayDrawListHead);
    if (g_BattleIsPaused != 0) {
        return;
    }
    (task->frame)++;
    if (task->frame == 8) {
        task->ownerSlot = BATTLE_TASK_FREE;
    }
}

// Computes sine/cosine-based matrix inputs from the current-slot counter, installs an oriented
// matrix with scale -1000, clears g_SuperNova_OrientedBillboardDrawRequest.fadeLevel, submits model field 0xB, and when unpaused
// advances the counter and retires the slot exactly at eight.
// FUNCTION: FF7 0x0043f65e
void __cdecl BattleFx_SuperNovaSineOrientedModelTask(void)
{
    VECTOR sinComp;
    BattleTaskSlot *task;

    task = BATTLE_CURRENT_TASK_SLOT;
    sinComp.vx = SinFixed(task->frameCounter << 7) << 12 >> 12;
    sinComp.vy = CosFixed(task->frameCounter << 7) << 5 >> 12;
    sinComp.vz = 0;
    BattleFx_InstallOrientedMatrixScaled(task->data, &g_SuperNova_SineOrientedTaskParams, &sinComp, 0xFFFFFC18);
    g_SuperNova_OrientedBillboardDrawRequest.fadeLevel = 0;
    g_SuperNova_OrientedBillboardDrawRequest.modelGroup = Gfx_ModelTableGetRenderObject(11, g_SuperNova_ResourceHandle);
    g_BattleOverlayDrawListHead = BattleFx_SubmitModelDraw(&g_SuperNova_OrientedBillboardDrawRequest, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleOverlayDrawListHead);
    if (g_BattleIsPaused != 0) {
        return;
    }
    (task->frameCounter)++;
    if (task->frameCounter == 8) {
        task->ownerSlot = BATTLE_TASK_FREE;
    }
}

// Draws four model passes at the main-slot position: resource 0x26 twice with uniform slot scale,
// different counter-derived rotations, brightness 128 and modes zero/eight, then resources
// 0x15/0x16 with opposite rotations, brightness 64 and scale multiplied by 0xF80 shifted by
// twelve. Draws before pause; while unpaused increases scale by eighteen only from count 24
// onward, increments the counter and retires only at exactly 364.
// FUNCTION: FF7 0x0043f74d
void __cdecl BattleFx_SuperNovaFourPassModelTask(void)
{
#pragma pack(push, 1)
    /* Locals by stack slot: see FRAME UNION in lib/codegen.h. */
    union {
        unsigned char storage[96];
        short rotX;
        struct { unsigned char pad_to_2[0x2]; short rotY; };
        struct { unsigned char pad_to_4[0x4]; short rotZ; };
        struct { unsigned char pad_to_C[0xC]; PsxMatrix rotMatrix; };
        struct { unsigned char pad_to_2C[0x2C]; BattleFxSuperNovaPassSlot *passSlot; };
        struct { unsigned char pad_to_50[0x50]; VECTOR scaleX; };
    } frame;
#pragma pack(pop)

    frame.passSlot = (BattleFxSuperNovaPassSlot *)BATTLE_CURRENT_TASK_SLOT;
    frame.rotX = frame.passSlot->frameCounter << 5;
    frame.rotY = frame.passSlot->frameCounter << 4;
    frame.rotZ = 0;
    RotMatrix(&frame.rotX, &frame.rotMatrix);
    frame.scaleX.vz = frame.passSlot->scale;
    frame.scaleX.vy = frame.scaleX.vz;
    frame.scaleX.vx = frame.scaleX.vy;
    ScaleMatrix(&frame.rotMatrix, &frame.scaleX);
    frame.rotMatrix.t[0] = frame.passSlot->posX;
    frame.rotMatrix.t[1] = frame.passSlot->posY;
    frame.rotMatrix.t[2] = frame.passSlot->posZ;
    MultiplyMatrix(&g_BattleCameraTransform, &frame.rotMatrix, &frame.rotMatrix);
    SetRotMatrix(&frame.rotMatrix);
    SetTransMatrix(&frame.rotMatrix);
    g_SuperNova_FourPassDrawRequest.modelGroup = Gfx_ModelTableGetRenderObject(38, g_SuperNova_ResourceHandle);
    g_SuperNova_FourPassDrawRequest.flags = 0;
    g_SuperNova_FourPassDrawRequest.fadeLevel = 128;
    g_BattleOverlayDrawListHead = BattleFx_SubmitModelDraw(&g_SuperNova_FourPassDrawRequest, g_BattleCurrentOrderingTable + 0xF0, 0xC, g_BattleOverlayDrawListHead);
    frame.rotX = frame.passSlot->frameCounter << 5;
    frame.rotY = frame.passSlot->frameCounter * -0x20;
    frame.rotZ = 0;
    RotMatrix(&frame.rotX, &frame.rotMatrix);
    frame.scaleX.vz = frame.passSlot->scale;
    frame.scaleX.vy = frame.scaleX.vz;
    frame.scaleX.vx = frame.scaleX.vy;
    ScaleMatrix(&frame.rotMatrix, &frame.scaleX);
    frame.rotMatrix.t[0] = frame.passSlot->posX;
    frame.rotMatrix.t[1] = frame.passSlot->posY;
    frame.rotMatrix.t[2] = frame.passSlot->posZ;
    MultiplyMatrix(&g_BattleCameraTransform, &frame.rotMatrix, &frame.rotMatrix);
    SetRotMatrix(&frame.rotMatrix);
    SetTransMatrix(&frame.rotMatrix);
    g_SuperNova_FourPassDrawRequest.modelGroup = Gfx_ModelTableGetRenderObject(38, g_SuperNova_ResourceHandle);
    g_SuperNova_FourPassDrawRequest.flags = 8;
    g_SuperNova_FourPassDrawRequest.fadeLevel = 128;
    g_BattleOverlayDrawListHead = BattleFx_SubmitModelDraw(&g_SuperNova_FourPassDrawRequest, g_BattleCurrentOrderingTable + 0x50, 0xC, g_BattleOverlayDrawListHead);
    frame.rotX = 0;
    frame.rotY = 0;
    frame.rotZ = frame.passSlot->frameCounter << 4;
    BattleFx_InstallOrientedMatrixUniform(&frame.passSlot->posX, &frame.rotX, frame.passSlot->scale * 0xF80 >> 12, 0);
    g_SuperNova_FourPassDrawRequest.modelGroup = Gfx_ModelTableGetRenderObject(21, g_SuperNova_ResourceHandle);
    g_SuperNova_FourPassDrawRequest.fadeLevel = 64;
    g_BattleOverlayDrawListHead = BattleFx_SubmitModelDraw(&g_SuperNova_FourPassDrawRequest, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleOverlayDrawListHead);
    frame.rotX = 0;
    frame.rotY = 0;
    frame.rotZ = frame.passSlot->frameCounter * -0x10;
    BattleFx_InstallOrientedMatrixUniform(&frame.passSlot->posX, &frame.rotX, frame.passSlot->scale * 0xF80 >> 12, 0);
    g_SuperNova_FourPassDrawRequest.modelGroup = Gfx_ModelTableGetRenderObject(22, g_SuperNova_ResourceHandle);
    g_SuperNova_FourPassDrawRequest.fadeLevel = 64;
    g_BattleOverlayDrawListHead = BattleFx_SubmitModelDraw(&g_SuperNova_FourPassDrawRequest, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleOverlayDrawListHead);
    if (g_BattleIsPaused != 0) {
        return;
    }
    if (frame.passSlot->frameCounter >= 24) {
        frame.passSlot->scale += 0x12;
    }
    (frame.passSlot->frameCounter)++;
    if (frame.passSlot->frameCounter == 364) {
        frame.passSlot->ownerSlot = BATTLE_TASK_FREE;
    }
}

// Interpolates one keyframed position. Takes the two short triples at
// g_SuperNova_SupernovaFramePointers[g_SuperNova_BlendThirdsCounter] + vertexIndex * 8 and
// g_SuperNova_SupernovaFramePointers[g_SuperNova_BlendThirdsCounter + 1] + vertexIndex * 8
// (records of stride 8 holding x, y and z shorts) and blends them with weight g_SuperNova_CameraEasingState.thirdIndex / 3, writing
// the three results as floats to the t, u and v members of outPositionsPtr. unusedArg2 is unused.
// FUNCTION: FF7 0x0043faa6
void __cdecl BattleFx_SuperNovaBlendPolygonPartPositionThirds(int vertexIndex, int unusedArg2, BattleFxSuperNovaPosFixed8 *outPositionsPtr)
{
    Vec3sPacked *startPoint;
    Vec3sPacked *endPoint;
    int blendWeight;
    int stackWords; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    int outX;
    int outY;
    int outZ;

    startPoint = (Vec3sPacked *)(g_SuperNova_SupernovaFramePointers[g_SuperNova_BlendThirdsCounter] + vertexIndex * 8);
    endPoint = (Vec3sPacked *)((&g_SuperNova_SupernovaFramePointers[1])[g_SuperNova_BlendThirdsCounter] + vertexIndex * 8);
    blendWeight = g_SuperNova_CameraEasingState.thirdIndex;
    outX = startPoint->vx + (endPoint->vx - startPoint->vx) * blendWeight / 3;
    outPositionsPtr->t = outX;
    outY = startPoint->vy + (endPoint->vy - startPoint->vy) * blendWeight / 3;
    outPositionsPtr->u = outY;
    outZ = startPoint->vz + (endPoint->vz - startPoint->vz) * blendWeight / 3;
    outPositionsPtr->v = outZ;
}

// Draws model resource 0x12 with retained rotation, scale 0x4000 and sine brightness plus 127,
// then resource 0x13 with its separate rotation, scale 0x3C00, black draw colour and mode 0x88.
// Both transforms use the task position composed with g_BattleCameraTransform; the first rotation
// helper is called twice. Drawing precedes pause. While unpaused increments count, retires at
// exactly twenty, returns at twenty-one, otherwise publishes count quotient/remainder by three and
// invokes BattleFx_SuperNovaBlendPolygonPartPositionThirds on each polygon part when resource 0x12
// exists.
// FUNCTION: FF7 0x0043fb75
void __cdecl BattleFx_SuperNovaTwoModelPolygonPartTask(void)
{
#pragma pack(push, 1)
    /* Locals by stack slot: see FRAME UNION in lib/codegen.h. */
    union {
        unsigned char storage[100];
        struct { unsigned char pad_to_8[0x8]; PsxMatrix matrix; };
        struct { unsigned char pad_to_34[0x34]; BattleFxSuperNovaTwoModelPolygonRecord *polygonRecord; };
        struct { unsigned char pad_to_54[0x54]; VECTOR scaleX; };
    } frame;
#pragma pack(pop)

    frame.polygonRecord = (BattleFxSuperNovaTwoModelPolygonRecord *)BATTLE_CURRENT_TASK_SLOT;
    RotMatrix(&g_SuperNova_RotationAnglesA, &frame.matrix);
    frame.scaleX.vz = 0x4000 /* 4.0 */;
    frame.scaleX.vy = frame.scaleX.vz;
    frame.scaleX.vx = frame.scaleX.vy;
    RotMatrix(&g_SuperNova_RotationAnglesA, &frame.matrix);
    ScaleMatrix(&frame.matrix, &frame.scaleX);
    frame.matrix.t[0] = frame.polygonRecord->posA;
    frame.matrix.t[1] = frame.polygonRecord->posB;
    frame.matrix.t[2] = frame.polygonRecord->posC;
    MultiplyMatrix(&g_BattleCameraTransform, &frame.matrix, &frame.matrix);
    SetRotMatrix(&frame.matrix);
    SetTransMatrix(&frame.matrix);
    g_SuperNova_ModelDrawRequestA.flags = 0;
    g_SuperNova_ModelDrawRequestA.modelGroup = Gfx_ModelTableGetRenderObject(18, g_SuperNova_ResourceHandle);
    g_SuperNova_ModelDrawRequestA.fadeLevel = (SinFixed(frame.polygonRecord->frameCount * 46) << 7 >> 12) + 127;
    g_BattleOverlayDrawListHead = BattleFx_SubmitModelDraw(&g_SuperNova_ModelDrawRequestA, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleOverlayDrawListHead);
    RotMatrix(&g_SuperNova_RotationAnglesB, &frame.matrix);
    frame.scaleX.vz = 0x3C00 /* 3.75 */;
    frame.scaleX.vy = frame.scaleX.vz;
    frame.scaleX.vx = frame.scaleX.vy;
    ScaleMatrix(&frame.matrix, &frame.scaleX);
    frame.matrix.t[0] = frame.polygonRecord->posA;
    frame.matrix.t[1] = frame.polygonRecord->posB;
    frame.matrix.t[2] = frame.polygonRecord->posC;
    MultiplyMatrix(&g_BattleCameraTransform, &frame.matrix, &frame.matrix);
    SetRotMatrix(&frame.matrix);
    SetTransMatrix(&frame.matrix);
    SetDrawColorRGB(0, 0, 0);
    g_SuperNova_ModelDrawRequestB.flags = 0x88;
    g_SuperNova_ModelDrawRequestB.modelGroup = Gfx_ModelTableGetRenderObject(19, g_SuperNova_ResourceHandle);
    g_SuperNova_ModelDrawRequestB.fadeLevel = 0;
    g_BattleOverlayDrawListHead = BattleFx_SubmitModelDraw(&g_SuperNova_ModelDrawRequestB, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleOverlayDrawListHead);
    if (g_BattleIsPaused != 0) {
        return;
    }
    (frame.polygonRecord->frameCount)++;
    if (frame.polygonRecord->frameCount == 20) {
        frame.polygonRecord->ownerSlot = BATTLE_TASK_FREE;
    } else {
        if (frame.polygonRecord->frameCount == 21) {
            return;
        }
        g_SuperNova_ModelDrawRequestA.modelGroup = Gfx_ModelTableGetRenderObject(18, g_SuperNova_ResourceHandle);
        g_SuperNova_BlendThirdsCounter = frame.polygonRecord->frameCount / 3;
        g_SuperNova_CameraEasingState.thirdIndex = frame.polygonRecord->frameCount % 3;
        if (g_SuperNova_ModelDrawRequestA.modelGroup != 0) {
            Gfx_ForEachPolygonSetPart((DxGroupPartCallback)BattleFx_SuperNovaBlendPolygonPartPositionThirds, *(int *)((char *)g_SuperNova_ModelDrawRequestA.modelGroup + 4));
        }
    }
}

// Transforms g_SuperNova_TrailingSpriteTaskParamsA through the retained view matrix and draws six
// sprite copies along fractions one-sixth through six-sixths of the current task displacement. Each
// uses g_SuperNova_TrailingSpriteTaskParamsB rotation, retained scale, resource 0x11 and indexed
// frame values minus one, with equal RGB from a counter cosine and ordering destination
// 0x4084/argument three. Drawing precedes pause. While unpaused reduces each velocity by its signed
// quotient over six, advances displacement/counter and retires only at exactly thirty; packed frame
// retains matrix/vector layout.
// FUNCTION: FF7 0x0043fe07
void __cdecl BattleFx_SuperNovaTrailingSpritesTask(void)
{
#pragma pack(push, 1)
    /* Locals by stack slot: see FRAME UNION in lib/codegen.h. */
    union {
        unsigned char storage[52];
        int viewDepth;
        struct { unsigned char pad_to_4[0x4]; short viewX; };
        struct { unsigned char pad_to_6[0x6]; short viewY; };
        struct { unsigned char pad_to_8[0x8]; short viewZ; };
        struct { unsigned char pad_to_C[0xC]; PsxMatrix spriteMatrix; };
        struct { unsigned char pad_to_2C[0x2C]; short step; };
        struct { unsigned char pad_to_30[0x30]; BattleFxSuperNovaTrailSprite *trailSprite; };
    } frame;
#pragma pack(pop)

    frame.trailSprite = (BattleFxSuperNovaTrailSprite *)BATTLE_CURRENT_TASK_SLOT;
    SetRotMatrix(&g_BattleCameraTransform);
    SetTransMatrix(&g_BattleCameraTransform);
    RotTransPointToInt16(&g_SuperNova_TrailingSpriteTaskParamsA, &frame.viewX, &frame.viewDepth);
    for (frame.step = 1; frame.step < 7; frame.step++) {
        RotMatrixXYZ(&g_SuperNova_TrailingSpriteTaskParamsB, &frame.spriteMatrix);
        ScaleMatrix(&frame.spriteMatrix, g_SuperNova_SpriteUniformScaleFixed12);
        frame.spriteMatrix.t[0] = frame.viewX + frame.trailSprite->posA * frame.step / 6;
        frame.spriteMatrix.t[1] = frame.viewY + frame.trailSprite->posB * frame.step / 6;
        frame.spriteMatrix.t[2] = frame.viewZ + frame.trailSprite->posC * frame.step / 6;
        SetRotMatrix(&frame.spriteMatrix);
        SetTransMatrix(&frame.spriteMatrix);
        g_SuperNova_TrailSpriteDrawRequest.spriteGroup = (struct BattleFxSpriteGroup *)Gfx_ModelTableGetLoadedRecord(17, g_SuperNova_ResourceHandle);
        g_SuperNova_TrailSpriteDrawRequest.drawObj = Gfx_ModelTableGetSpriteObject(17, g_SuperNova_ResourceHandle);
        g_SuperNova_TrailSpriteDrawRequest.frame = (g_SuperNova_FrameToSpriteSelector[frame.step] - 1) | 0x8000;
        g_SuperNova_TrailSpriteDrawRequest.uvPacked = g_SuperNova_FrameToSpriteSelector[frame.step] - 1 << 6;
        g_SuperNova_TrailSpriteDrawRequest.colorB = CosFixed(frame.trailSprite->frame * 34) << 7 >> 12;
        g_SuperNova_TrailSpriteDrawRequest.colorG = g_SuperNova_TrailSpriteDrawRequest.colorB;
        g_SuperNova_TrailSpriteDrawRequest.colorR = g_SuperNova_TrailSpriteDrawRequest.colorG;
        g_BattleOverlayDrawListHead = BattleFx_SubmitSpriteDraw(&g_SuperNova_TrailSpriteDrawRequest, g_BattleCurrentOrderingTable + BATTLE_OT_AFTER_SORTED_5, 3, g_BattleOverlayDrawListHead);
    }
    if (g_BattleIsPaused != 0) {
        return;
    }
    frame.trailSprite->velA -= (short)(frame.trailSprite->velA / 6);
    frame.trailSprite->velB -= (short)(frame.trailSprite->velB / 6);
    frame.trailSprite->velC -= (short)(frame.trailSprite->velC / 6);
    frame.trailSprite->posA += frame.trailSprite->velA;
    frame.trailSprite->posB += frame.trailSprite->velB;
    frame.trailSprite->posC += frame.trailSprite->velC;
    (frame.trailSprite->frame)++;
    if (frame.trailSprite->frame == 30) {
        frame.trailSprite->endFlag = 0xFFFF;
    }
}

// Draws model resource 0xC using g_SuperNova_Resource0CModelZYXAngles ZYX rotation,
// g_SuperNova_Resource0CModelUniformScaleFixed12 scale and main-slot position composed with
// g_BattleCameraTransform. Drawing precedes pause. While unpaused at prior count ninety replaces
// position with (-200,900,16000), then increments count and retires only at exactly 118. Thus the
// relocation first affects the following draw.
// FUNCTION: FF7 0x0044009f
void __cdecl BattleFx_SuperNovaRelocatingModelTask(void)
{
#pragma pack(push, 1)
    /* Locals by stack slot: see FRAME UNION in lib/codegen.h. */
    union {
        unsigned char storage[72];
        struct { unsigned char pad_to_4[0x4]; PsxMatrix matrix; };
        struct { unsigned char pad_to_24[0x24]; BattleFxCosmoMemoryExpandingModel *relocatingModel; };
    } frame;
#pragma pack(pop)

    frame.relocatingModel = (BattleFxCosmoMemoryExpandingModel *)BATTLE_CURRENT_TASK_SLOT;
    RotMatrixZYX((SVECTOR *)&g_SuperNova_Resource0CModelZYXAngles, &frame.matrix);
    ScaleMatrix(&frame.matrix, g_SuperNova_Resource0CModelUniformScaleFixed12);
    frame.matrix.t[0] = frame.relocatingModel->posX;
    frame.matrix.t[1] = frame.relocatingModel->posY;
    frame.matrix.t[2] = frame.relocatingModel->posZ;
    MultiplyMatrix(&g_BattleCameraTransform, &frame.matrix, &frame.matrix);
    SetRotMatrix(&frame.matrix);
    SetTransMatrix(&frame.matrix);
    g_SuperNova_Resource0CModelDrawRequest.modelGroup = Gfx_ModelTableGetRenderObject(12, g_SuperNova_ResourceHandle);
    g_BattleOverlayDrawListHead = BattleFx_SubmitModelDraw(&g_SuperNova_Resource0CModelDrawRequest, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleOverlayDrawListHead);
    if (g_BattleIsPaused != 0) {
        return;
    }
    if (frame.relocatingModel->frame == 90) {
        frame.relocatingModel->posX = 0xFF38;
        frame.relocatingModel->posY = 900;
        frame.relocatingModel->posZ = 16000;
    }
    (frame.relocatingModel->frame)++;
    if (frame.relocatingModel->frame == 118) {
        frame.relocatingModel->ownerSlot = BATTLE_TASK_FREE;
    }
}

// Draws the model resource indexed by the slot short through g_SuperNova_ModelResourceVariantResourceIds, using g_SuperNova_ModelResourceRotationAngles
// rotation, uniform saved scale and task position composed with g_BattleCameraTransform. Drawing precedes
// pause; while unpaused increments the counter and retires only at exactly 118.
// FUNCTION: FF7 0x004401bd
void __cdecl BattleFx_SuperNovaIndexedModelTask(void)
{
#pragma pack(push, 1)
    /* Locals by stack slot: see FRAME UNION in lib/codegen.h. */
    union {
        unsigned char storage[56];
        PsxMatrix matrix;
        struct { unsigned char pad_to_24[0x24]; BattleFxSuperNovaModelSlot *modelSlot; };
        struct { unsigned char pad_to_28[0x28]; VECTOR scaleX; };
    } frame;
#pragma pack(pop)

    frame.modelSlot = (BattleFxSuperNovaModelSlot *)BATTLE_CURRENT_TASK_SLOT;
    frame.scaleX.vz = frame.modelSlot->scale;
    frame.scaleX.vy = frame.scaleX.vz;
    frame.scaleX.vx = frame.scaleX.vy;
    RotMatrix(&g_SuperNova_ModelResourceRotationAngles, &frame.matrix);
    ScaleMatrix(&frame.matrix, &frame.scaleX);
    frame.matrix.t[0] = frame.modelSlot->posX;
    frame.matrix.t[1] = frame.modelSlot->posY;
    frame.matrix.t[2] = frame.modelSlot->posZ;
    MultiplyMatrix(&g_BattleCameraTransform, &frame.matrix, &frame.matrix);
    SetRotMatrix(&frame.matrix);
    SetTransMatrix(&frame.matrix);
    g_SuperNova_ModelDrawRequest.modelGroup = Gfx_ModelTableGetRenderObject(g_SuperNova_ModelResourceVariantResourceIds[frame.modelSlot->modelVariant], g_SuperNova_ResourceHandle);
    g_BattleOverlayDrawListHead = BattleFx_SubmitModelDraw(&g_SuperNova_ModelDrawRequest, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleOverlayDrawListHead);
    if (g_BattleIsPaused != 0) {
        return;
    }
    (frame.modelSlot->timer)++;
    if (frame.modelSlot->timer == 118) {
        frame.modelSlot->ownerSlot = BATTLE_TASK_FREE;
    }
}

// Per-frame step for the current effect slot. Installs a billboard matrix from the slot position
// with the scale taken from angle. When variantIndex is zero it also writes 0x4E20 into the
// returned matrix's transZ and calls SetTransMatrix on it. Loads the sprite fields
// g_SuperNova_ModelSpriteDrawRequest.spriteGroup and g_SuperNova_ModelSpriteDrawRequest.drawObj from
// table id g_SuperNova_SpriteResourceVariantIds[variantIndex] of g_SuperNova_ResourceHandle, then
// submits them on the overlay draw list at g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, chained through
// g_BattleOverlayDrawListHead. Unless g_BattleIsPaused is set, it bumps frame and kills the slot
// (ownerSlot = BATTLE_TASK_FREE) on frame 0x76.
// FUNCTION: FF7 0x004402d5
void __cdecl BattleFx_SuperNovaBillboardSpriteTask(void)
{
    BattleFxSuperNovaBillboardSprite *sprite;
    PsxMatrix *matrix;

    sprite = (BattleFxSuperNovaBillboardSprite *)BATTLE_CURRENT_TASK_SLOT;
    matrix = (PsxMatrix *)BattleFx_InstallBillboardMatrix(&sprite->posX, (short)sprite->angle, 0);
    if (sprite->variantIndex == 0) {
        matrix->t[2] = 0x4E20;
        SetTransMatrix(matrix);
    }
    g_SuperNova_ModelSpriteDrawRequest.spriteGroup = (struct BattleFxSpriteGroup *)Gfx_ModelTableGetLoadedRecord(g_SuperNova_SpriteResourceVariantIds[sprite->variantIndex], g_SuperNova_ResourceHandle);
    g_SuperNova_ModelSpriteDrawRequest.drawObj = Gfx_ModelTableGetSpriteObject(g_SuperNova_SpriteResourceVariantIds[sprite->variantIndex], g_SuperNova_ResourceHandle);
    g_BattleOverlayDrawListHead = BattleFx_SubmitSpriteDraw(&g_SuperNova_ModelSpriteDrawRequest, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleOverlayDrawListHead);
    if (g_BattleIsPaused != 0) {
        return;
    }
    (sprite->frame)++;
    if (sprite->frame == 118) {
        sprite->ownerSlot = BATTLE_TASK_FREE;
    }
}

// Transforms the main-slot position through g_BattleCameraTransform into the packed matrix
// translation, applies g_SuperNova_BillboardSpriteTaskParams rotation and uniform scale from
// SinFixed(counter times 0x33) times the saved short shifted by twelve. Sets black draw colour and
// submits model resource 0xB to destination offset 0x4084/argument three. Drawing precedes pause;
// while unpaused advances count and retires only at exactly twenty; packed frame retains
// matrix/vector layout.
// FUNCTION: FF7 0x004403cb
void __cdecl BattleFx_SuperNovaSineScaledModelTask(void)
{
#pragma pack(push, 1)
    /* Locals by stack slot: see FRAME UNION in lib/codegen.h. */
    union {
        unsigned char storage[88];
        int viewDepth;
        struct { unsigned char pad_to_4[0x4]; PsxMatrix matrix; };
        struct { unsigned char pad_to_24[0x24]; BattleFxSuperNovaSineScaledModelTask *sineTask; };
        struct { unsigned char pad_to_48[0x48]; VECTOR scaleX; };
    } frame;
#pragma pack(pop)

    frame.sineTask = (BattleFxSuperNovaSineScaledModelTask *)BATTLE_CURRENT_TASK_SLOT;
    SetRotMatrix(&g_BattleCameraTransform);
    SetTransMatrix(&g_BattleCameraTransform);
    RotTransPoint(&frame.sineTask->posX, frame.matrix.t, &frame.viewDepth);
    RotMatrix(&g_SuperNova_BillboardSpriteTaskParams, &frame.matrix);
    frame.scaleX.vz = SinFixed(frame.sineTask->frame * 0x33) * frame.sineTask->amplitude >> 12;
    frame.scaleX.vy = frame.scaleX.vz;
    frame.scaleX.vx = frame.scaleX.vy;
    ScaleMatrix(&frame.matrix, &frame.scaleX);
    SetRotMatrix(&frame.matrix);
    SetTransMatrix(&frame.matrix);
    g_SuperNova_ModelResource0B_DrawRequest.modelGroup = Gfx_ModelTableGetRenderObject(11, g_SuperNova_ResourceHandle);
    SetDrawColorRGB(0, 0, 0);
    g_BattleOverlayDrawListHead = BattleFx_SubmitModelDraw(&g_SuperNova_ModelResource0B_DrawRequest, g_BattleCurrentOrderingTable + BATTLE_OT_AFTER_SORTED_5, 3, g_BattleOverlayDrawListHead);
    if (g_BattleIsPaused != 0) {
        return;
    }
    (frame.sineTask->frame)++;
    if (frame.sineTask->frame == 20) {
        frame.sineTask->ownerSlot = BATTLE_TASK_FREE;
    }
}

// Transforms the main-slot position through g_BattleCameraTransform into the packed matrix
// translation, applies g_SuperNova_SineScaledModelTaskParams rotation and uniform sine scale from
// counter times 0x22 multiplied by saved scale shifted by twelve. Writes the corresponding retained
// sine short, sets black colour and submits model resource 0xB to destination offset
// 0x4084/argument three. Drawing precedes pause; while unpaused advances count and retires only at
// exactly thirty; packed frame retains matrix/vector layout.
// FUNCTION: FF7 0x004404fe
void __cdecl BattleFx_SuperNovaSineScaledModelWithShortTask(void)
{
#pragma pack(push, 1)
    /* Locals by stack slot: see FRAME UNION in lib/codegen.h. */
    union {
        unsigned char storage[88];
        int viewDepth;
        struct { unsigned char pad_to_4[0x4]; PsxMatrix matrix; };
        struct { unsigned char pad_to_24[0x24]; BattleFxSineScaledModelRecord *sineRecord; };
        struct { unsigned char pad_to_48[0x48]; VECTOR scaleX; };
    } frame;
#pragma pack(pop)

    frame.sineRecord = (BattleFxSineScaledModelRecord *)BATTLE_CURRENT_TASK_SLOT;
    SetRotMatrix(&g_BattleCameraTransform);
    SetTransMatrix(&g_BattleCameraTransform);
    RotTransPoint(&frame.sineRecord->posX, frame.matrix.t, &frame.viewDepth);
    RotMatrix(&g_SuperNova_SineScaledModelTaskParams, &frame.matrix);
    frame.scaleX.vz = SinFixed(frame.sineRecord->phase * 0x22) * frame.sineRecord->amplitude >> 12;
    frame.scaleX.vy = frame.scaleX.vz;
    frame.scaleX.vx = frame.scaleX.vy;
    ScaleMatrix(&frame.matrix, &frame.scaleX);
    SetRotMatrix(&frame.matrix);
    SetTransMatrix(&frame.matrix);
    g_SuperNova_ModelDrawRequestResource0B.fadeLevel = SinFixed(frame.sineRecord->phase * 34) << 12 >> 12;
    g_SuperNova_ModelDrawRequestResource0B.modelGroup = Gfx_ModelTableGetRenderObject(11, g_SuperNova_ResourceHandle);
    SetDrawColorRGB(0, 0, 0);
    g_BattleOverlayDrawListHead = BattleFx_SubmitModelDraw(&g_SuperNova_ModelDrawRequestResource0B, g_BattleCurrentOrderingTable + BATTLE_OT_AFTER_SORTED_5, 3, g_BattleOverlayDrawListHead);
    if (g_BattleIsPaused != 0) {
        return;
    }
    (frame.sineRecord->phase)++;
    if (frame.sineRecord->phase == 0x1E) {
        frame.sineRecord->ownerSlot = BATTLE_TASK_FREE;
    }
}

// Transforms the main-slot position through g_BattleCameraTransform and applies its saved ZYX
// rotation triple. Writes only g_SuperNova_ModelScaleXYZResource0A with sine scale from counter
// times 0x2D and the saved scale, then passes that global address as the scale vector, leaving the
// other two components at their existing values. Writes the retained sine short from counter times
// 0x16, sets black colour and draws model resource 0xA. Drawing precedes pause; while unpaused
// advances count and retires only at exactly 45.
// FUNCTION: FF7 0x00440651
void __cdecl BattleFx_SuperNovaSineScaledRotatedModelTask(void)
{
#pragma pack(push, 1)
    /* Locals by stack slot: see FRAME UNION in lib/codegen.h. */
    union {
        unsigned char storage[72];
        int viewDepth;
        struct { unsigned char pad_to_4[0x4]; PsxMatrix matrix; };
        struct { unsigned char pad_to_24[0x24]; BattleFxSineScaledModelRecord *sineRotated; };
    } frame;
#pragma pack(pop)

    frame.sineRotated = (BattleFxSineScaledModelRecord *)BATTLE_CURRENT_TASK_SLOT;
    SetRotMatrix(&g_BattleCameraTransform);
    SetTransMatrix(&g_BattleCameraTransform);
    RotTransPoint(&frame.sineRotated->posX, frame.matrix.t, &frame.viewDepth);
    RotMatrixZYX((SVECTOR *)&frame.sineRotated->rotX, &frame.matrix);
    g_SuperNova_ModelScaleXYZResource0A[0] = SinFixed(frame.sineRotated->phase * 45) * frame.sineRotated->amplitude >> 12;
    ScaleMatrix(&frame.matrix, g_SuperNova_ModelScaleXYZResource0A);
    SetRotMatrix(&frame.matrix);
    SetTransMatrix(&frame.matrix);
    g_SuperNova_ModelDrawRequestResource0A.fadeLevel = SinFixed(frame.sineRotated->phase * 22) << 12 >> 12;
    g_SuperNova_ModelDrawRequestResource0A.modelGroup = Gfx_ModelTableGetRenderObject(10, g_SuperNova_ResourceHandle);
    SetDrawColorRGB(0, 0, 0);
    g_BattleOverlayDrawListHead = BattleFx_SubmitModelDraw(&g_SuperNova_ModelDrawRequestResource0A, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleOverlayDrawListHead);
    if (g_BattleIsPaused != 0) {
        return;
    }
    (frame.sineRotated->phase)++;
    if (frame.sineRotated->phase == 0x2D) {
        frame.sineRotated->ownerSlot = BATTLE_TASK_FREE;
    }
}

// Interpolates one keyframed position, the same shape as BattleFx_SuperNovaBlendPolygonPartPositionThirds with different sources: the
// short triples at g_SuperNova_ActiveVertexRecordsAPtr + vertexIndex * 8 and g_SuperNova_ActiveVertexRecordsBPtr + vertexIndex * 8 (stride 8, x, y and z
// shorts) blended with the 8-bit fixed-point weight g_SuperNova_MorphBlendOffset, the product shifted right by
// 8. Results are stored as floats in the t, u and v members of outPositionsPtr. unusedArg2 is unused.
// FUNCTION: FF7 0x0044079a
void __cdecl BattleFx_SuperNovaBlendPolygonPartPositionFixed8(int vertexIndex, int unusedArg2, BattleFxSuperNovaPosFixed8 *outPositionsPtr)
{
    Vec3sPacked *startPoint;
    Vec3sPacked *endPoint;
    int blendWeight;
    int stackWords; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    int outX;
    int outY;
    int outZ;

    startPoint = (Vec3sPacked *)(((int)g_SuperNova_ActiveVertexRecordsAPtr) + vertexIndex * 8);
    endPoint = (Vec3sPacked *)(((int)g_SuperNova_ActiveVertexRecordsBPtr) + vertexIndex * 8);
    blendWeight = g_SuperNova_MorphBlendOffset;
    outX = startPoint->vx + ((endPoint->vx - startPoint->vx) * blendWeight >> 8);
    outPositionsPtr->t = outX;
    outY = startPoint->vy + ((endPoint->vy - startPoint->vy) * blendWeight >> 8);
    outPositionsPtr->u = outY;
    outZ = startPoint->vz + ((endPoint->vz - startPoint->vz) * blendWeight >> 8);
    outPositionsPtr->v = outZ;
}

// Draws model resource 9 with uniform scale rising to 0x4000 over the first seventy counter values
// and adding 128 per count thereafter, using retained ZYX rotation and task position composed with
// g_BattleCameraTransform. At counts at least 85 updates its descriptor short along the retained
// linear ramp; earlier calls retain its existing value. Drawing precedes pause. While unpaused from
// count seventy advances g_SuperNova_MorphBlendOffset by half its positive difference from 256 and
// applies BattleFx_SuperNovaBlendPolygonPartPositionFixed8 to resource polygon parts, then increments
// count and retires only at exactly 139; packed frame retains matrix/vector layout.
// FUNCTION: FF7 0x0044084a
void __cdecl BattleFx_SuperNovaGrowingMorphingModelTask(void)
{
#pragma pack(push, 1)
    /* Locals by stack slot: see FRAME UNION in lib/codegen.h. */
    union {
        unsigned char storage[96];
        int growTime;
        struct { unsigned char pad_to_4[0x4]; PsxMatrix poseMatrix; };
        struct { unsigned char pad_to_2C[0x2C]; short tmpDelta; };
        struct { unsigned char pad_to_30[0x30]; BattleFxCosmoMemoryRingSlot *growRecord; };
        struct { unsigned char pad_to_50[0x50]; VECTOR scaleX; };
    } frame;
#pragma pack(pop)

    frame.growRecord = (BattleFxCosmoMemoryRingSlot *)BATTLE_CURRENT_TASK_SLOT;
    if (frame.growRecord->timer < 70) {
        frame.growTime = frame.growRecord->timer;
    } else {
        frame.growTime = 70;
    }
    frame.tmpDelta = *(short *)&frame.growTime;
    frame.scaleX.vx = (frame.tmpDelta << 14) / 70;
    frame.scaleX.vy = (frame.tmpDelta << 14) / 70;
    frame.scaleX.vz = (frame.tmpDelta << 14) / 70;
    frame.tmpDelta = frame.growRecord->timer - 0x46;
    if (frame.tmpDelta > 0) {
        frame.scaleX.vx += frame.tmpDelta << 7;
        frame.scaleX.vy += frame.tmpDelta << 7;
        frame.scaleX.vz += frame.tmpDelta << 7;
    }
    RotMatrixZYX((SVECTOR *)&g_SuperNova_Model9_ZYXRotationAngles, &frame.poseMatrix);
    ScaleMatrix(&frame.poseMatrix, &frame.scaleX);
    frame.poseMatrix.t[0] = frame.growRecord->posX;
    frame.poseMatrix.t[1] = frame.growRecord->posY;
    frame.poseMatrix.t[2] = frame.growRecord->posZ;
    MultiplyMatrix(&g_BattleCameraTransform, &frame.poseMatrix, &frame.poseMatrix);
    SetRotMatrix(&frame.poseMatrix);
    SetTransMatrix(&frame.poseMatrix);
    if (frame.growRecord->timer >= 85) {
        g_SuperNova_ModelDrawRequestResource09.fadeLevel = (frame.growRecord->timer - 85) * 127 / 54 + 128;
    }
    g_SuperNova_ModelDrawRequestResource09.modelGroup = Gfx_ModelTableGetRenderObject(9, g_SuperNova_ResourceHandle);
    g_BattleOverlayDrawListHead = BattleFx_SubmitModelDraw(&g_SuperNova_ModelDrawRequestResource09.modelGroup, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleOverlayDrawListHead);
    if (g_BattleIsPaused != 0) {
        return;
    }
    if (frame.growRecord->timer >= 70) {
        frame.tmpDelta = (0x100 - g_SuperNova_MorphBlendOffset) / 2;
        if (frame.tmpDelta > 0) {
            g_SuperNova_MorphBlendOffset += frame.tmpDelta;
            if (g_SuperNova_ModelDrawRequestResource09.modelGroup != 0) {
                Gfx_ForEachPolygonSetPart((DxGroupPartCallback)BattleFx_SuperNovaBlendPolygonPartPositionFixed8, *(int *)((char *)g_SuperNova_ModelDrawRequestResource09.modelGroup + 4));
            }
        }
    }
    (frame.growRecord->timer)++;
    if (frame.growRecord->timer == 139) {
        frame.growRecord->ownerSlot = BATTLE_TASK_FREE;
    }
}

// Saves the current main slot globally and on count zero points g_pSuperNovaVariantModelTask
// to g_SuperNova_VariantModelHandoffFlag. Uses that pointer rotation, retained scale and task
// position composed with g_BattleCameraTransform to draw the model resource indexed by the slot
// short through g_SuperNova_ModelResourceIds. Drawing precedes pause. While unpaused increments
// count and at equality with the saved threshold allocates
// BattleFx_SuperNovaEasingBillboardModelTask, replaces g_pSuperNovaVariantModelTask with
// the new slot, copies its position, clears its two extra shorts and retires the original.
// FUNCTION: FF7 0x00440a6c
void __cdecl BattleFx_SuperNovaVariantModelHandoffTask(void)
{
#pragma pack(push, 1)
    /* Locals by stack slot: see FRAME UNION in lib/codegen.h. */
    union {
        unsigned char storage[32];
        PsxMatrix poseMatrix;
    } frame;
#pragma pack(pop)

    g_SuperNova_VariantModelHandoffOffset = (struct BattleFxSuperNovaHandoff *)BATTLE_CURRENT_TASK_SLOT;
    if (g_SuperNova_VariantModelHandoffOffset->counter == 0) {
        g_pSuperNovaVariantModelTask = (struct BattleFxSuperNovaVariantModelState *)&g_SuperNova_VariantModelHandoffFlag;
    }
    RotMatrix(&g_pSuperNovaVariantModelTask->angleX, &frame.poseMatrix);
    ScaleMatrix(&frame.poseMatrix, g_SuperNova_ModelScaleXYZResourceDynamic);
    frame.poseMatrix.t[0] = g_SuperNova_VariantModelHandoffOffset->resourceIndex;
    frame.poseMatrix.t[1] = g_SuperNova_VariantModelHandoffOffset->handoffWordA;
    frame.poseMatrix.t[2] = g_SuperNova_VariantModelHandoffOffset->handoffWordB;
    MultiplyMatrix(&g_BattleCameraTransform, &frame.poseMatrix, &frame.poseMatrix);
    SetRotMatrix(&frame.poseMatrix);
    SetTransMatrix(&frame.poseMatrix);
    g_SuperNova_ModelDrawRequestResourceSet.modelGroup = Gfx_ModelTableGetRenderObject(g_SuperNova_ModelResourceIds[g_SuperNova_VariantModelHandoffOffset[1].resourceIndex], g_SuperNova_ResourceHandle);
    g_BattleOverlayDrawListHead = BattleFx_SubmitModelDraw(&g_SuperNova_ModelDrawRequestResourceSet, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleOverlayDrawListHead);
    if (g_BattleIsPaused != 0) {
        return;
    }
    (g_SuperNova_VariantModelHandoffOffset->counter)++;
    if (g_SuperNova_VariantModelHandoffOffset->counter == g_SuperNova_VariantModelHandoffOffset[1].handoffWordB) {
        g_pSuperNovaVariantModelTask = (struct BattleFxSuperNovaVariantModelState *)((int)BATTLE_NEW_TASK_SLOT(BattleFx_SuperNovaEasingBillboardModelTask));
        g_pSuperNovaVariantModelTask->resourceIndex = g_SuperNova_VariantModelHandoffOffset->resourceIndex;
        g_pSuperNovaVariantModelTask->posY = g_SuperNova_VariantModelHandoffOffset->handoffWordA;
        g_pSuperNovaVariantModelTask->posZ = g_SuperNova_VariantModelHandoffOffset->handoffWordB;
        g_pSuperNovaVariantModelTask->scale = 0;
        g_pSuperNovaVariantModelTask->clearedWord = 0;
        g_SuperNova_VariantModelHandoffOffset->ownerSlot = BATTLE_TASK_FREE;
    }
}

// Installs the slot billboard, selects model field 8, clears g_SuperNova_ModelDrawRequestResource08.fadeLevel and draw color, then
// submits the model. When unpaused moves the slot scale one quarter toward 0x1000 and retires it
// if the word pointed to by g_SuperNova_VariantModelHandoffState is zero.
// FUNCTION: FF7 0x00440c22
void __cdecl BattleFx_SuperNovaEasingBillboardModelTask(void)
{
    BattleFxSuperNovaEasingBillboardTask *task;

    task = (BattleFxSuperNovaEasingBillboardTask *)BATTLE_CURRENT_TASK_SLOT;
    BattleFx_InstallBillboardMatrix(&task->billboardMatrix, (short)task->easedValue, 0xFFFFFE0C);
    g_SuperNova_ModelDrawRequestResource08.modelGroup = Gfx_ModelTableGetRenderObject(8, g_SuperNova_ResourceHandle);
    g_SuperNova_ModelDrawRequestResource08.fadeLevel = 0;
    SetDrawColorRGB(0, 0, 0);
    g_BattleOverlayDrawListHead = BattleFx_SubmitModelDraw(&g_SuperNova_ModelDrawRequestResource08, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleOverlayDrawListHead);
    if (g_BattleIsPaused != 0) {
        return;
    }
    task->easedValue += (short)((0x1000 - task->easedValue) / 4);
    if (*(short *)g_SuperNova_VariantModelHandoffState == 0) {
        task->ownerSlot = BATTLE_TASK_FREE;
    }
}

// Draws model resource 4 with g_SuperNova_ModelRotationZYXResource04 ZYX rotation,
// g_SuperNova_ModelScaleXYZResource04 scale and the current main-slot position composed with
// g_BattleCameraTransform. Drawing precedes pause; while unpaused increments count and retires only
// at exactly 95.
// FUNCTION: FF7 0x00440cf5
void __cdecl BattleFx_SuperNovaFixedPoseModel4Task(void)
{
#pragma pack(push, 1)
    /* Locals by stack slot: see FRAME UNION in lib/codegen.h. */
    union {
        unsigned char storage[40];
        PsxMatrix poseMatrix;
        struct { unsigned char pad_to_24[0x24]; BattleFxFixedPoseModel4Record *modelRecord; };
    } frame;
#pragma pack(pop)

    frame.modelRecord = (BattleFxFixedPoseModel4Record *)BATTLE_CURRENT_TASK_SLOT;
    RotMatrixZYX((SVECTOR *)&g_SuperNova_ModelRotationZYXResource04, &frame.poseMatrix);
    ScaleMatrix(&frame.poseMatrix, g_SuperNova_ModelScaleXYZResource04);
    frame.poseMatrix.t[0] = frame.modelRecord->posX;
    frame.poseMatrix.t[1] = frame.modelRecord->posY;
    frame.poseMatrix.t[2] = frame.modelRecord->posZ;
    MultiplyMatrix(&g_BattleCameraTransform, &frame.poseMatrix, &frame.poseMatrix);
    SetRotMatrix(&frame.poseMatrix);
    SetTransMatrix(&frame.poseMatrix);
    g_SuperNova_ModelDrawRequestResource04.modelGroup = Gfx_ModelTableGetRenderObject(4, g_SuperNova_ResourceHandle);
    g_BattleOverlayDrawListHead = BattleFx_SubmitModelDraw(&g_SuperNova_ModelDrawRequestResource04, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleOverlayDrawListHead);
    if (g_BattleIsPaused != 0) {
        return;
    }
    (frame.modelRecord->frameCount)++;
    if (frame.modelRecord->frameCount == 95) {
        frame.modelRecord->ownerSlot = BATTLE_TASK_FREE;
    }
}

// Draws the model descriptor already held in g_SuperNova_ModelDrawRequestPreloaded with
// g_SuperNova_ModelRotationZYXResourcePreloaded ZYX rotation,
// g_SuperNova_ModelScaleXYZResourceAlreadyLoaded scale and the current main-slot position composed
// with g_BattleCameraTransform. Drawing precedes pause; while unpaused increments count and retires
// only at exactly 95.
// FUNCTION: FF7 0x00440dec
void __cdecl BattleFx_SuperNovaFixedPosePreloadedModelTask(void)
{
#pragma pack(push, 1)
    /* Locals by stack slot: see FRAME UNION in lib/codegen.h. */
    union {
        unsigned char storage[40];
        PsxMatrix poseMatrix;
        struct { unsigned char pad_to_24[0x24]; BattleFxEnergyOrbTrailModel *preloadedRecord; };
    } frame;
#pragma pack(pop)

    frame.preloadedRecord = (BattleFxEnergyOrbTrailModel *)BATTLE_CURRENT_TASK_SLOT;
    RotMatrixZYX((SVECTOR *)&g_SuperNova_ModelRotationZYXResourcePreloaded, &frame.poseMatrix);
    ScaleMatrix(&frame.poseMatrix, g_SuperNova_ModelScaleXYZResourceAlreadyLoaded);
    frame.poseMatrix.t[0] = frame.preloadedRecord->posX;
    frame.poseMatrix.t[1] = frame.preloadedRecord->posY;
    frame.poseMatrix.t[2] = frame.preloadedRecord->posZ;
    MultiplyMatrix(&g_BattleCameraTransform, &frame.poseMatrix, &frame.poseMatrix);
    SetRotMatrix(&frame.poseMatrix);
    SetTransMatrix(&frame.poseMatrix);
    g_BattleOverlayDrawListHead = BattleFx_SubmitModelDraw(&g_SuperNova_ModelDrawRequestPreloaded, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleOverlayDrawListHead);
    if (g_BattleIsPaused != 0) {
        return;
    }
    (frame.preloadedRecord->frameCount)++;
    if (frame.preloadedRecord->frameCount == 95) {
        frame.preloadedRecord->ownerSlot = BATTLE_TASK_FREE;
    }
}

// Draws model resources 3 and 2 using the same g_SuperNova_ModelRotationZYXResources03And02 ZYX
// rotation, g_SuperNova_ModelScaleXYZResources03And02 scale and main-slot position composed with
// g_BattleCameraTransform, replacing the shared descriptor resource between submissions. Drawing
// precedes pause; while unpaused increments count and retires only at exactly 48.
// FUNCTION: FF7 0x00440ecd
void __cdecl BattleFx_SuperNovaFixedPoseModelPairTask(void)
{
#pragma pack(push, 1)
    /* Locals by stack slot: see FRAME UNION in lib/codegen.h. */
    union {
        unsigned char storage[48];
        PsxMatrix poseMatrix;
        struct { unsigned char pad_to_2C[0x2C]; BattleFxEnergyOrbTrailModel *pairRecord; };
    } frame;
#pragma pack(pop)

    frame.pairRecord = (BattleFxEnergyOrbTrailModel *)BATTLE_CURRENT_TASK_SLOT;
    RotMatrixZYX((SVECTOR *)&g_SuperNova_ModelRotationZYXResources03And02, &frame.poseMatrix);
    ScaleMatrix(&frame.poseMatrix, g_SuperNova_ModelScaleXYZResources03And02);
    frame.poseMatrix.t[0] = frame.pairRecord->posX;
    frame.poseMatrix.t[1] = frame.pairRecord->posY;
    frame.poseMatrix.t[2] = frame.pairRecord->posZ;
    MultiplyMatrix(&g_BattleCameraTransform, &frame.poseMatrix, &frame.poseMatrix);
    SetRotMatrix(&frame.poseMatrix);
    SetTransMatrix(&frame.poseMatrix);
    g_SuperNova_ModelDrawRequestResources03And02.modelGroup = Gfx_ModelTableGetRenderObject(3, g_SuperNova_ResourceHandle);
    g_BattleOverlayDrawListHead = BattleFx_SubmitModelDraw(&g_SuperNova_ModelDrawRequestResources03And02, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleOverlayDrawListHead);
    g_SuperNova_ModelDrawRequestResources03And02.modelGroup = Gfx_ModelTableGetRenderObject(2, g_SuperNova_ResourceHandle);
    g_BattleOverlayDrawListHead = BattleFx_SubmitModelDraw(&g_SuperNova_ModelDrawRequestResources03And02, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleOverlayDrawListHead);
    if (g_BattleIsPaused != 0) {
        return;
    }
    (frame.pairRecord->frameCount)++;
    if (frame.pairRecord->frameCount == 48) {
        frame.pairRecord->ownerSlot = BATTLE_TASK_FREE;
    }
}

// Draws sprite resource 0x2E with g_SuperNova_FixedPoseModelPairTaskParams rotation,
// g_SuperNova_Resource2E_ScaleFixed12 scale and main-slot position, without composing with the view
// matrix here. Sets the retained blend-factor pair, equal RGB from a counter-times-0x44 sine scaled
// by 512 and clamped only above 128, and the saved slot frame short; submits to destination
// 0x4084/argument three. Drawing precedes pause; while unpaused advances count and retires only at
// exactly thirty. Negative colour narrows to bytes.
// FUNCTION: FF7 0x00440ffe
void __cdecl BattleFx_SuperNovaFadingSpriteBlendTask(void)
{
#pragma pack(push, 1)
    /* Locals by stack slot: see FRAME UNION in lib/codegen.h. */
    union {
        unsigned char storage[40];
        short fadeLevel;
        struct { unsigned char pad_to_4[0x4]; PsxMatrix poseMatrix; };
        struct { unsigned char pad_to_24[0x24]; BattleFxSuperNovaFadeSprite *fadeRecord; };
    } frame;
#pragma pack(pop)

    frame.fadeRecord = (BattleFxSuperNovaFadeSprite *)BATTLE_CURRENT_TASK_SLOT;
    g_SuperNova_Resource2E_SpriteDrawRequest.spriteGroup = (struct BattleFxSpriteGroup *)Gfx_ModelTableGetLoadedRecord(46, g_SuperNova_ResourceHandle);
    g_SuperNova_Resource2E_SpriteDrawRequest.drawObj = Gfx_ModelTableGetSpriteObject(46, g_SuperNova_ResourceHandle);
    RotMatrixXYZ(&g_SuperNova_FixedPoseModelPairTaskParams, &frame.poseMatrix);
    ScaleMatrix(&frame.poseMatrix, g_SuperNova_Resource2E_ScaleFixed12);
    frame.poseMatrix.t[0] = frame.fadeRecord->posX;
    frame.poseMatrix.t[1] = frame.fadeRecord->posY;
    frame.poseMatrix.t[2] = frame.fadeRecord->posZ;
    SetRotMatrix(&frame.poseMatrix);
    SetTransMatrix(&frame.poseMatrix);
    frame.fadeLevel = SinFixed(frame.fadeRecord->timer * 68) << 9 >> 12;
    if (frame.fadeLevel > 128) {
        frame.fadeLevel = 128;
    }
    Gfx_SetBlendFactorPair(FLOAT_0_999_BITS, FLOAT_ONE_BITS);
    g_SuperNova_Resource2E_SpriteDrawRequest.colorB = *(char *)&frame.fadeLevel;
    g_SuperNova_Resource2E_SpriteDrawRequest.colorG = g_SuperNova_Resource2E_SpriteDrawRequest.colorB;
    g_SuperNova_Resource2E_SpriteDrawRequest.colorR = g_SuperNova_Resource2E_SpriteDrawRequest.colorG;
    g_SuperNova_Resource2E_SpriteDrawRequest.frame = frame.fadeRecord->spriteFrame;
    g_BattleOverlayDrawListHead = BattleFx_SubmitSpriteDraw(&g_SuperNova_Resource2E_SpriteDrawRequest.spriteGroup, g_BattleCurrentOrderingTable + BATTLE_OT_AFTER_SORTED_5, 3, g_BattleOverlayDrawListHead);
    if (g_BattleIsPaused != 0) {
        return;
    }
    (frame.fadeRecord->timer)++;
    if (frame.fadeRecord->timer == 30) {
        frame.fadeRecord->ownerSlot = BATTLE_TASK_FREE;
    }
}

// Clears both shared resource descriptor pointers and builds the scaled main-slot transform.
// Through count fifty selects/draws model resource 1; afterwards sets geometry
// g_SuperNova_TriangleMeshResource27, sets resource 0x27 opcode 9 to four and draws through
// BattleFx_SuperNovaDrawRankedTriangleMesh with displacement/selection arrays. Drawing precedes pause.
// While unpaused at exactly fifty initializes geometry and marks 512 ranked entries selected, calls
// BattleFx_SuperNovaStepScatteringTriangles from fifty onward, then advances count and retires only at
// exactly 83.
// FUNCTION: FF7 0x00441166
void __cdecl BattleFx_SuperNovaShatteringModel27Task(void)
{
#pragma pack(push, 1)
    /* Locals by stack slot: see FRAME UNION in lib/codegen.h. */
    union {
        unsigned char storage[48];
        PsxMatrix poseMatrix;
        struct { unsigned char pad_to_24[0x24]; short entryIndex; };
        struct { unsigned char pad_to_28[0x28]; short rowIndex; };
        struct { unsigned char pad_to_2C[0x2C]; BattleFxCosmoMemoryRingSlot *shatterRecord; };
    } frame;
#pragma pack(pop)

    frame.shatterRecord = (BattleFxCosmoMemoryRingSlot *)BATTLE_CURRENT_TASK_SLOT;
    g_SuperNova_MeshDrawCommandRecordA.modelGroup = 0;
    g_SuperNova_MeshDrawCommandRecordB[0] = 0;
    RotMatrix(&g_SuperNova_ShatteringModel27TaskParams, &frame.poseMatrix);
    ScaleMatrix(&frame.poseMatrix, &g_SuperNova_Resource2EScaleVector);
    frame.poseMatrix.t[0] = frame.shatterRecord->posX;
    frame.poseMatrix.t[1] = frame.shatterRecord->posY;
    frame.poseMatrix.t[2] = frame.shatterRecord->posZ;
    MultiplyMatrix(&g_BattleCameraTransform, &frame.poseMatrix, &frame.poseMatrix);
    if (frame.shatterRecord->timer <= 50) {
        g_SuperNova_MeshDrawCommandRecordA.modelGroup = Gfx_ModelTableGetRenderObject(1, g_SuperNova_ResourceHandle);
        SetRotMatrix(&frame.poseMatrix);
        SetTransMatrix(&frame.poseMatrix);
        g_BattleOverlayDrawListHead = BattleFx_SubmitModelDraw(&g_SuperNova_MeshDrawCommandRecordA, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleOverlayDrawListHead);
    } else {
        g_SuperNova_MeshDrawCommandRecordB[0] = (int)&g_SuperNova_TriangleMeshResource27;
        Gfx_SetPsxPrimQuadState(9, 4, (GfxPsxSpriteQuadState *)(Gfx_ModelTableGetSpriteObject(39, g_SuperNova_ResourceHandle)));
        g_BattleOverlayDrawListHead = BattleFx_SuperNovaDrawRankedTriangleMesh((struct BattleFxSuperNovaGeometry *)&g_SuperNova_MeshDrawCommandRecordB, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleOverlayDrawListHead, (struct Vec3sPacked *)g_SuperNova_ActiveMeshIndicesPtr, g_SuperNova_ActiveTriangleBufferPtr, &frame.poseMatrix);
    }
    if (g_BattleIsPaused != 0) {
        return;
    }
    if (frame.shatterRecord->timer == 50) {
        BattleFx_SuperNovaSeedTriangleDeltas((int)&g_SuperNova_TriangleMeshResource27, 2);
    }
    if (frame.shatterRecord->timer >= 50 && frame.shatterRecord->timer < 51) {
        frame.rowIndex = frame.shatterRecord->timer - 50;
        for (frame.entryIndex = 0; frame.entryIndex < 512; frame.entryIndex++) {
            g_SuperNova_ActiveTriangleBufferPtr[g_SuperNova_ActiveTriangleSubBufferPtr[(frame.rowIndex << 9) + frame.entryIndex]] = 1;
        }
    }
    if (frame.shatterRecord->timer >= 50) {
        BattleFx_SuperNovaStepScatteringTriangles();
    }
    (frame.shatterRecord->timer)++;
    if (frame.shatterRecord->timer == 83) {
        frame.shatterRecord->ownerSlot = BATTLE_TASK_FREE;
    }
}

// Builds a look basis from task velocity and draws model resource 0x30 twice with opposite
// counter-times-32 retained rotation. First pass linearly interpolates three scale components
// between g_SuperNova_InitialScaleX and g_SuperNova_InitialStepX using counter/duration; second
// subtracts each scale signed quotient over three. Both use task position composed with
// g_BattleCameraTransform. Drawing precedes pause; while unpaused adds the velocity triple to
// position, advances count and retires only at equality with duration; packed frame retains
// matrix/vector layout.
// FUNCTION: FF7 0x00441375
void __cdecl BattleFx_SuperNovaSpinningModelPairTask(void)
{
#pragma pack(push, 1)
    /* Locals by stack slot: see FRAME UNION in lib/codegen.h. */
    union {
        unsigned char storage[88];
        PsxMatrix drawMatrix;
        struct { unsigned char pad_to_24[0x24]; BattleFxSuperNovaSpinSlot *slot; };
        struct { unsigned char pad_to_28[0x28]; PsxMatrix lookBasis; };
        struct { unsigned char pad_to_48[0x48]; VECTOR scaleX; };
    } frame;
#pragma pack(pop)

    frame.slot = (BattleFxSuperNovaSpinSlot *)BATTLE_CURRENT_TASK_SLOT;
    Gte_BuildLookBasisFromDirection(&frame.slot->spinStepX, (short *)(&frame.lookBasis));
    g_SuperNova_MeshDrawOffsetVector[2] = frame.slot->step << 5;
    RotMatrix(&g_SuperNova_MeshDrawOffsetVector, &frame.drawMatrix);
    ConcatMatrixPreservingTranslation(&frame.lookBasis, &frame.drawMatrix, &frame.drawMatrix);
    frame.scaleX.vx = g_SuperNova_InitialScaleX + (g_SuperNova_InitialStepX - g_SuperNova_InitialScaleX) * frame.slot->step / frame.slot->stepTotal;
    frame.scaleX.vy = g_SuperNova_InitialScaleY + (g_SuperNova_InitialStepY - g_SuperNova_InitialScaleY) * frame.slot->step / frame.slot->stepTotal;
    frame.scaleX.vz = g_SuperNova_InitialScaleZ + (g_SuperNova_InitialStepZ - g_SuperNova_InitialScaleZ) * frame.slot->step / frame.slot->stepTotal;
    ScaleMatrix(&frame.drawMatrix, &frame.scaleX);
    frame.drawMatrix.t[0] = frame.slot->spinX;
    frame.drawMatrix.t[1] = frame.slot->spinY;
    frame.drawMatrix.t[2] = frame.slot->spinZ;
    MultiplyMatrix(&g_BattleCameraTransform, &frame.drawMatrix, &frame.drawMatrix);
    SetRotMatrix(&frame.drawMatrix);
    SetTransMatrix(&frame.drawMatrix);
    g_SuperNova_MeshDrawCommandRecordC.modelGroup = Gfx_ModelTableGetRenderObject(48, g_SuperNova_ResourceHandle);
    g_BattleOverlayDrawListHead = BattleFx_SubmitModelDraw(&g_SuperNova_MeshDrawCommandRecordC, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleOverlayDrawListHead);
    g_SuperNova_MeshDrawOffsetVector[2] = -frame.slot->step << 5;
    RotMatrix(&g_SuperNova_MeshDrawOffsetVector, &frame.drawMatrix);
    ConcatMatrixPreservingTranslation(&frame.lookBasis, &frame.drawMatrix, &frame.drawMatrix);
    frame.scaleX.vx -= frame.scaleX.vx / 3;
    frame.scaleX.vy -= frame.scaleX.vy / 3;
    frame.scaleX.vz -= frame.scaleX.vz / 3;
    ScaleMatrix(&frame.drawMatrix, &frame.scaleX);
    frame.drawMatrix.t[0] = frame.slot->spinX;
    frame.drawMatrix.t[1] = frame.slot->spinY;
    frame.drawMatrix.t[2] = frame.slot->spinZ;
    MultiplyMatrix(&g_BattleCameraTransform, &frame.drawMatrix, &frame.drawMatrix);
    SetRotMatrix(&frame.drawMatrix);
    SetTransMatrix(&frame.drawMatrix);
    g_SuperNova_MeshDrawCommandRecordC.modelGroup = Gfx_ModelTableGetRenderObject(48, g_SuperNova_ResourceHandle);
    g_BattleOverlayDrawListHead = BattleFx_SubmitModelDraw(&g_SuperNova_MeshDrawCommandRecordC, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleOverlayDrawListHead);
    if (g_BattleIsPaused != 0) {
        return;
    }
    frame.slot->spinX += frame.slot->spinStepX;
    frame.slot->spinY += frame.slot->spinStepY;
    frame.slot->spinZ += frame.slot->spinStepZ;
    (frame.slot->step)++;
    if (frame.slot->step == frame.slot->stepTotal) {
        frame.slot->ownerSlot = BATTLE_TASK_FREE;
    }
}

// Draws model resource 0x2F with uniform scale growing to 0x6000 through count ninety, combining
// task rotation with g_SuperNova_BaseRotationAngles rotation and task position through
// g_BattleCameraTransform. Drawing precedes pause; while unpaused subtracts eight from task second
// rotation component, subtracts three/adds two from the global first/third rotation components and
// advances count, retiring only at exactly 135. Retains self-assignments of the other rotation
// shorts; packed frame retains matrix/vector layout.
// FUNCTION: FF7 0x0044166b
void __cdecl BattleFx_SuperNovaGrowingTumblingModelTask(void)
{
#pragma pack(push, 1)
    /* Locals by stack slot: see FRAME UNION in lib/codegen.h. */
    union {
        unsigned char storage[108];
        int clampedCount;
        struct { unsigned char pad_to_4[0x4]; PsxMatrix taskMatrix; };
        struct { unsigned char pad_to_28[0x28]; short countShort; };
        struct { unsigned char pad_to_38[0x38]; BattleFxSuperNovaTumblingModelRecord *record; };
        struct { unsigned char pad_to_3C[0x3C]; PsxMatrix baseMatrix; };
        struct { unsigned char pad_to_5C[0x5C]; VECTOR scaleX; };
    } frame;
#pragma pack(pop)

    frame.record = (BattleFxSuperNovaTumblingModelRecord *)BATTLE_CURRENT_TASK_SLOT;
    if (frame.record->frameCount < 90) {
        frame.clampedCount = frame.record->frameCount;
    } else {
        frame.clampedCount = 90;
    }
    frame.countShort = *(short *)&frame.clampedCount;
    frame.scaleX.vx = frame.countShort * 0x6000 / 90;
    frame.scaleX.vy = frame.countShort * 0x6000 / 90;
    frame.scaleX.vz = frame.countShort * 0x6000 / 90;
    RotMatrix(&frame.record->rotX, &frame.taskMatrix);
    RotMatrix(&g_SuperNova_BaseRotationAngles.angleX, &frame.baseMatrix);
    ConcatMatrixInPlace(&frame.baseMatrix, &frame.taskMatrix);
    ScaleMatrix(&frame.taskMatrix, &frame.scaleX);
    frame.taskMatrix.t[0] = frame.record->posA;
    frame.taskMatrix.t[1] = frame.record->posB;
    frame.taskMatrix.t[2] = frame.record->posC;
    MultiplyMatrix(&g_BattleCameraTransform, &frame.taskMatrix, &frame.baseMatrix);
    SetRotMatrix(&frame.baseMatrix);
    SetTransMatrix(&frame.baseMatrix);
    g_SuperNova_Model2F_DrawDescriptor.modelGroup = Gfx_ModelTableGetRenderObject(47, g_SuperNova_ResourceHandle);
    g_BattleOverlayDrawListHead = BattleFx_SubmitModelDraw(&g_SuperNova_Model2F_DrawDescriptor, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleOverlayDrawListHead);
    if (g_BattleIsPaused != 0) {
        return;
    }
    frame.record->rotX = frame.record->rotX;
    frame.record->rotY += 0xFFF8;
    frame.record->rotZ = frame.record->rotZ;
    g_SuperNova_BaseRotationAngles.angleX += -3;
    g_SuperNova_BaseRotationAngles.angleY = g_SuperNova_BaseRotationAngles.angleY;
    g_SuperNova_BaseRotationAngles.angleZ += 2;
    (frame.record->frameCount)++;
    if (frame.record->frameCount == 135) {
        frame.record->ownerSlot = BATTLE_TASK_FREE;
    }
}

// Draws sprite resource 0x31 with g_SuperNova_GrowingTumblingTaskParams XYZ rotation, retained scale
// and main-slot position, without view composition here. Equal RGB follows a counter-times-0x22
// sine scaled by 128 and clamped only above 128, retaining negative-to-byte conversion; submits to
// destination 0x4070/argument one. Drawing precedes pause; while unpaused subtracts twenty from
// task Y, advances count and retires only at exactly sixty.
// FUNCTION: FF7 0x0044184d
void __cdecl BattleFx_SuperNovaRisingFadingSpriteTask(void)
{
#pragma pack(push, 1)
    /* Locals by stack slot: see FRAME UNION in lib/codegen.h. */
    union {
        unsigned char storage[40];
        short alpha;
        struct { unsigned char pad_to_4[0x4]; PsxMatrix drawMatrix; };
        struct { unsigned char pad_to_24[0x24]; BattleFxSuperNovaRisingSprite *sprite; };
    } frame;
#pragma pack(pop)

    frame.sprite = (BattleFxSuperNovaRisingSprite *)BATTLE_CURRENT_TASK_SLOT;
    RotMatrixXYZ(&g_SuperNova_GrowingTumblingTaskParams, &frame.drawMatrix);
    ScaleMatrix(&frame.drawMatrix, g_SuperNova_Sprite31_UnitScale);
    frame.drawMatrix.t[0] = frame.sprite->posX;
    frame.drawMatrix.t[1] = frame.sprite->posY;
    frame.drawMatrix.t[2] = frame.sprite->posZ;
    SetRotMatrix(&frame.drawMatrix);
    SetTransMatrix(&frame.drawMatrix);
    frame.alpha = SinFixed(frame.sprite->timer * 34) << 7 >> 12;
    if (frame.alpha > 0x80) {
        frame.alpha = 0x80;
    }
    g_SuperNova_Sprite31_DrawDescriptor.spriteGroup = (struct BattleFxSpriteGroup *)Gfx_ModelTableGetLoadedRecord(49, g_SuperNova_ResourceHandle);
    g_SuperNova_Sprite31_DrawDescriptor.drawObj = Gfx_ModelTableGetSpriteObject(49, g_SuperNova_ResourceHandle);
    g_SuperNova_Sprite31_DrawDescriptor.colorB = *(char *)&frame.alpha;
    g_SuperNova_Sprite31_DrawDescriptor.colorG = g_SuperNova_Sprite31_DrawDescriptor.colorB;
    g_SuperNova_Sprite31_DrawDescriptor.colorR = g_SuperNova_Sprite31_DrawDescriptor.colorG;
    g_BattleOverlayDrawListHead = BattleFx_SubmitSpriteDraw(&g_SuperNova_Sprite31_DrawDescriptor.spriteGroup, g_BattleCurrentOrderingTable + BATTLE_OT_AFTER_SORTED_0, 1, g_BattleOverlayDrawListHead);
    if (g_BattleIsPaused != 0) {
        return;
    }
    frame.sprite->posY -= 20;
    (frame.sprite->timer)++;
    if (frame.sprite->timer == 60) {
        frame.sprite->ownerSlot = BATTLE_TASK_FREE;
    }
}

// Composes g_SuperNova_ProjectedQuadTaskParams rotation with g_BattleCameraTransform, clears
// translation and projects the main-slot point. For positive projection with flags lacking 0x60000
// builds a tinted textured PSX quad from the indexed texture words and size tables, sets
// resource-zero opcode 0xB to one, assigns the same projected NDC Z/W pair to all four blend-factor
// corners and submits. Drawing precedes pause; while unpaused increments the counter and retires
// whenever g_SuperNova_AngleSpreadActive is zero. Packed frame retains matrix/projection layout.
// FUNCTION: FF7 0x004419a7
void __cdecl BattleFx_SuperNovaProjectedQuadTask(void)
{
#pragma pack(push, 1)
    /* Locals by stack slot: see FRAME UNION in lib/codegen.h. */
    union {
        unsigned char storage[176];
        int projFlags;
        struct { unsigned char pad_to_4[0x4]; PsxMatrix drawMatrix; };
        struct { unsigned char pad_to_28[0x28]; int projResult; };
        struct { unsigned char pad_to_2C[0x2C]; short clutBase; };
        struct { unsigned char pad_to_30[0x30]; BattleFxSuperNovaQuadBlock *quad; };
        struct { unsigned char pad_to_3C[0x3C]; float ndcZ; };
        struct { unsigned char pad_to_40[0x40]; float ndcW; };
        struct { unsigned char pad_to_50[0x50]; float cornerZ1; };
        struct { unsigned char pad_to_54[0x54]; float cornerW1; };
        struct { unsigned char pad_to_64[0x64]; float cornerZ2; };
        struct { unsigned char pad_to_68[0x68]; float cornerW2; };
        struct { unsigned char pad_to_74[0x74]; float cornerZ3; };
        struct { unsigned char pad_to_78[0x78]; float cornerW3; };
        struct { unsigned char pad_to_7C[0x7C]; int projAux; };
        struct { unsigned char pad_to_84[0x84]; BattleFxSuperNovaQuadRecord *record; };
        struct { unsigned char pad_to_A8[0xA8]; short texturePage; };
    } frame;
#pragma pack(pop)
    frame.record = (BattleFxSuperNovaQuadRecord *)BATTLE_CURRENT_TASK_SLOT;
    frame.texturePage = 0x3B;
    frame.clutBase = 0x7F88;
    RotMatrixXYZ(&g_SuperNova_ProjectedQuadTaskParams, &frame.drawMatrix);
    ConcatMatrixPreservingTranslation(&g_BattleCameraTransform, &frame.drawMatrix, &frame.drawMatrix);
    frame.drawMatrix.t[2] = 0;
    frame.drawMatrix.t[1] = frame.drawMatrix.t[2];
    frame.drawMatrix.t[0] = frame.drawMatrix.t[1];
    SetRotMatrix(&frame.drawMatrix);
    SetTransMatrix(&frame.drawMatrix);
    RefreshGlobalTransformState();
    frame.quad = (BattleFxSuperNovaQuadBlock *)Gfx_GetPsxPacketScratchPtr();
    frame.projResult = ProjectPointHardware(&frame.record->posX, &frame.quad->screenX0, &frame.projAux, &frame.projFlags);
    frame.ndcZ = GetLastProjectedNdcZ();
    frame.cornerZ1 = frame.ndcZ;
    frame.cornerZ2 = frame.cornerZ1;
    frame.cornerZ3 = frame.cornerZ2;
    frame.ndcW = GetLastProjectedNdcW();
    frame.cornerW1 = frame.ndcW;
    frame.cornerW2 = frame.cornerW1;
    frame.cornerW3 = frame.cornerW2;
    if (frame.projResult > 0 && (frame.projFlags & 0x60000) == 0) {
        frame.quad->colorCodeWord = 0x2E808080;
        frame.quad->tag = 0x9000000;
        frame.quad->clut = frame.clutBase + (frame.record->spreadIndex << 6);
        frame.quad->texturePage = frame.texturePage;
        frame.quad->u2 = 0;
        frame.quad->u0 = 0;
        frame.quad->u3 = *(char *)((char *)&g_SuperNova_AngleSpreadRangeB + frame.record->spreadIndex * 2);
        frame.quad->u1 = frame.quad->u3;
        frame.quad->v1 = *(char *)((char *)&g_SuperNova_AngleSpreadRangeA + frame.record->spreadIndex * 2);
        frame.quad->v0 = frame.quad->v1;
        frame.quad->v3 = g_SuperNova_AngleSpreadRangeA[frame.record->spreadIndex] + g_SuperNova_AngleSpreadRangeB[frame.record->spreadIndex];
        frame.quad->v2 = frame.quad->v3;
        frame.quad->screenX2 = frame.quad->screenX0;
        frame.quad->screenX3 = frame.quad->screenX0 + g_SuperNova_AngleSpreadRangeB[frame.record->spreadIndex];
        frame.quad->screenX1 = frame.quad->screenX3;
        frame.quad->screenY1 = frame.quad->screenY0;
        frame.quad->screenY3 = frame.quad->screenY0 + g_SuperNova_AngleSpreadRangeB[frame.record->spreadIndex];
        frame.quad->screenY2 = frame.quad->screenY3;
        Gfx_SetPsxPrimQuadState(0xB, 1, (GfxPsxSpriteQuadState *)(Gfx_ModelTableGetSpriteObject(0, g_SuperNova_ResourceHandle)));
        Gfx_SetBlendFactorQuad(frame.cornerZ3, frame.cornerW3, frame.cornerZ1, frame.cornerW1, frame.cornerZ2, frame.cornerW2, frame.ndcZ, frame.ndcW);
        Gfx_DrawPsxPrimitive(frame.quad);
    }
    if (g_BattleIsPaused != 0) {
        return;
    }
    (frame.record->frameCount)++;
    if (g_SuperNova_AngleSpreadActive == 0) {
        frame.record->ownerSlot = BATTLE_TASK_FREE;
    }
}

// Fills 200 eight-byte-stride point entries by rotating a Z vector of random radius 10000 through
// 29999 with two random angles zero through 4095 and zero third angle. For each writes a separate
// short combining a random value zero through four with a random value zero through two shifted by
// four. Consumes five rand calls per entry with no pause check; packed frame retains matrix/vector
// layout.
// FUNCTION: FF7 0x00441c7e
void __cdecl BattleFx_SuperNovaInitPointField(void)
{
#pragma pack(push, 1)
    /* Locals by stack slot: see FRAME UNION in lib/codegen.h. */
    union {
        unsigned char storage[56];
        SVECTOR angleX;
        struct { unsigned char pad_to_8[0x8]; SVECTOR vecX; };
        struct { unsigned char pad_to_10[0x10]; PsxMatrix rotMatrix; };
        struct { unsigned char pad_to_30[0x30]; short pointIndex; };
    } frame;
#pragma pack(pop)

    for (frame.pointIndex = 0; frame.pointIndex < 200; frame.pointIndex++) {
        frame.vecX.vx = 0;
        frame.vecX.vy = 0;
        frame.vecX.vz = rand() % 20000 + 10000;
        frame.angleX.vx = (rand() % 4096);
        frame.angleX.vy = (rand() % 4096);
        frame.angleX.vz = 0;
        RotMatrixXYZ(&frame.angleX, &frame.rotMatrix);
        TransformVectorToInt16(&frame.rotMatrix, &frame.vecX, (void *)(frame.pointIndex * 8 + (char *)&g_SuperNova_PointFieldVertexArray));
        g_SuperNova_PointFieldTaskTable[frame.pointIndex] = rand() % 5 + (rand() % 3 << 4);
    }
}

// Draws 200 retained points in each of four quarter-turn views, composing XYZ rotation with
// g_BattleCameraTransform and clearing translation. For positive projection with flags lacking
// 0x60000 builds a tinted sixteen-by-sixteen textured PSX quad from the indexed packed texture
// value, sets resource-zero opcode 0xB to one, copies the projected NDC Z/W pair to all four
// blend-factor corners and submits. Drawing precedes pause; while unpaused increments the counter
// and retires whenever g_SuperNova_AngleSpreadActive is zero; packed frame retains matrix/projection
// layout.
// FUNCTION: FF7 0x00441d63
void __cdecl BattleFx_SuperNovaDrawPointFieldTask(void)
{
#pragma pack(push, 1)
    /* Locals by stack slot: see FRAME UNION in lib/codegen.h. */
    union {
        unsigned char storage[192];
        SVECTOR angleX;
        struct { unsigned char pad_to_8[0x8]; int projFlags; };
        struct { unsigned char pad_to_14[0x14]; PsxMatrix drawMatrix; };
        struct { unsigned char pad_to_38[0x38]; int projResult; };
        struct { unsigned char pad_to_3C[0x3C]; short clutBase; };
        struct { unsigned char pad_to_40[0x40]; BattleFxSuperNovaPointField *quad; };
        struct { unsigned char pad_to_4C[0x4C]; float ndcZ; };
        struct { unsigned char pad_to_50[0x50]; float ndcW; };
        struct { unsigned char pad_to_54[0x54]; short pointIndex; };
        struct { unsigned char pad_to_60[0x60]; float cornerZ1; };
        struct { unsigned char pad_to_64[0x64]; float cornerW1; };
        struct { unsigned char pad_to_68[0x68]; short viewIndex; };
        struct { unsigned char pad_to_74[0x74]; float cornerZ2; };
        struct { unsigned char pad_to_78[0x78]; float cornerW2; };
        struct { unsigned char pad_to_84[0x84]; float cornerZ3; };
        struct { unsigned char pad_to_88[0x88]; float cornerW3; };
        struct { unsigned char pad_to_8C[0x8C]; int projAux; };
        struct { unsigned char pad_to_90[0x90]; short texU; };
        struct { unsigned char pad_to_94[0x94]; BattleTaskSlot *task; };
        struct { unsigned char pad_to_B8[0xB8]; short texturePage; };
    } frame;
#pragma pack(pop)
    frame.task = BATTLE_CURRENT_TASK_SLOT;
    frame.texturePage = 0x3B;
    frame.clutBase = 0x7848;
    for (frame.viewIndex = 0; frame.viewIndex < 4; frame.viewIndex++) {
        frame.angleX.vx = 0;
        frame.angleX.vy = frame.viewIndex << 10;
        frame.angleX.vz = 0;
        RotMatrixXYZ(&frame.angleX, &frame.drawMatrix);
        ConcatMatrixPreservingTranslation(&g_BattleCameraTransform, &frame.drawMatrix, &frame.drawMatrix);
        frame.drawMatrix.t[2] = 0;
        frame.drawMatrix.t[1] = frame.drawMatrix.t[2];
        frame.drawMatrix.t[0] = frame.drawMatrix.t[1];
        SetRotMatrix(&frame.drawMatrix);
        SetTransMatrix(&frame.drawMatrix);
        RefreshGlobalTransformState();
        for (frame.pointIndex = 0; frame.pointIndex < 200; frame.pointIndex++) {
            frame.quad = (BattleFxSuperNovaPointField *)Gfx_GetPsxPacketScratchPtr();
            frame.projResult = ProjectPointHardware((void *)(frame.pointIndex * 8 + (char *)&g_SuperNova_PointFieldVertexArray), &frame.quad->x0, &frame.projAux, &frame.projFlags);
            frame.ndcZ = GetLastProjectedNdcZ();
            frame.cornerZ1 = frame.ndcZ;
            frame.cornerZ2 = frame.cornerZ1;
            frame.cornerZ3 = frame.cornerZ2;
            frame.ndcW = GetLastProjectedNdcW();
            frame.cornerW1 = frame.ndcW;
            frame.cornerW2 = frame.cornerW1;
            frame.cornerW3 = frame.cornerW2;
            if (frame.projResult > 0 && (frame.projFlags & 0x60000) == 0) {
                frame.quad->colorCommand = 0x2E808080;
                frame.quad->tag = 0x9000000;
                frame.quad->clut = frame.clutBase + (g_SuperNova_PointFieldTaskTable[frame.pointIndex] & 0xF0) * 4;
                frame.quad->texturePage = frame.texturePage;
                frame.texU = (g_SuperNova_PointFieldTaskTable[frame.pointIndex] & 0xF) << 4;
                frame.quad->u2 = *(char *)&frame.texU;
                frame.quad->u0 = *(char *)&frame.texU;
                frame.quad->u3 = frame.texU + 0x10;
                frame.quad->u1 = frame.quad->u3;
                frame.quad->v1 = 0;
                frame.quad->v0 = 0;
                frame.quad->v3 = 0x10;
                frame.quad->v2 = 0x10;
                frame.quad->x2 = frame.quad->x0 - 8;
                frame.quad->x0 = frame.quad->x2;
                frame.quad->x3 = frame.quad->x0 + 16;
                frame.quad->x1 = frame.quad->x3;
                frame.quad->y1 = frame.quad->y0 - 8;
                frame.quad->y0 = frame.quad->y1;
                frame.quad->y3 = frame.quad->y0 + 16;
                frame.quad->y2 = frame.quad->y3;
                Gfx_SetPsxPrimQuadState(0xB, 1, (GfxPsxSpriteQuadState *)(Gfx_ModelTableGetSpriteObject(0, g_SuperNova_ResourceHandle)));
                Gfx_SetBlendFactorQuad(frame.cornerZ3, frame.cornerW3, frame.cornerZ1, frame.cornerW1, frame.cornerZ2, frame.cornerW2, frame.ndcZ, frame.ndcW);
                Gfx_DrawPsxPrimitive(frame.quad);
            }
        }
    }
    if (g_BattleIsPaused != 0) {
        return;
    }
    (frame.task->frameCounter)++;
    if (g_SuperNova_AngleSpreadActive == 0) {
        frame.task->ownerSlot = BATTLE_TASK_FREE;
    }
}

// Draws model resource 0x2D using g_SuperNova_PointFieldBackdropTaskParams rotation and
// g_SuperNova_BaseScaleVector scale, composing with g_BattleCameraTransform and replacing
// translation with (0,0,2000). Submits to destination offset 0x4070/argument one before checking
// pause. While unpaused retires whenever g_SuperNova_AngleSpreadActive is zero; does not advance a
// counter here.
// FUNCTION: FF7 0x0044209c
void __cdecl BattleFx_SuperNovaPointFieldBackdropModelTask(void)
{
#pragma pack(push, 1)
    /* Locals by stack slot: see FRAME UNION in lib/codegen.h. */
    union {
        unsigned char storage[36];
        PsxMatrix modelMatrix;
        struct { unsigned char pad_to_20[0x20]; BattleTaskSlot *taskSlot; };
    } frame;
#pragma pack(pop)

    frame.taskSlot = BATTLE_CURRENT_TASK_SLOT;
    g_SuperNova_Model2DResourceDrawRequest.modelGroup = Gfx_ModelTableGetRenderObject(45, g_SuperNova_ResourceHandle);
    RotMatrix(&g_SuperNova_PointFieldBackdropTaskParams, &frame.modelMatrix);
    ScaleMatrix(&frame.modelMatrix, &g_SuperNova_BaseScaleVector);
    ConcatMatrixPreservingTranslation(&g_BattleCameraTransform, &frame.modelMatrix, &frame.modelMatrix);
    frame.modelMatrix.t[1] = 0;
    frame.modelMatrix.t[0] = frame.modelMatrix.t[1];
    frame.modelMatrix.t[2] = 0x7D0;
    SetRotMatrix(&frame.modelMatrix);
    SetTransMatrix(&frame.modelMatrix);
    g_BattleOverlayDrawListHead = BattleFx_SubmitModelDraw(&g_SuperNova_Model2DResourceDrawRequest, g_BattleCurrentOrderingTable + BATTLE_OT_AFTER_SORTED_0, 1, g_BattleOverlayDrawListHead);
    if (g_BattleIsPaused != 0) {
        return;
    }
    if (g_SuperNova_AngleSpreadActive == 0) {
        frame.taskSlot->ownerSlot = BATTLE_TASK_FREE;
    }
}

// Advances the global rotation and submits composed stage-node geometry before the pause check.
// When unpaused and the counter is below forty moves two indexed point Z words and marks them
// active, calls BattleFx_SuperNovaStepScatteringTrianglesZOnly, advances the counter, and retires the slot exactly at sixty.
// FUNCTION: FF7 0x00442179
void __cdecl Battle3d_EffectSpinStageNode3Task(void)
{
    int padSlot[3]; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    int padBlock[5]; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    BattleTaskSlot *x;
    int y; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */

    x = BATTLE_CURRENT_TASK_SLOT;
    g_BattleStageNodes[3].rotZ += 4;
    g_BattleStageNodes[3].posY = 0xF63C;
    RotMatrix(&g_BattleStageNodes[3].rotX, (void *)g_BattleStageNodes[3].matrix);
    Battle3d_ComposeEffectNode((Battle3dNode *)g_BattleStageNodes[3].matrix);
    Battle3d_SubmitEffectPrimitiveAtNode(8, g_BattleCurrentOrderingTable + BATTLE_OT_AFTER_SORTED_0, 0, 0, (void *)g_BattleStageNodes[3].matrix);
    if (g_BattleIsPaused != 0) {
        return;
    }
    if (x->frameCounter < 40) {
        g_SuperNova_TriangleRecordsBuffer[g_SuperNova_ActiveTriangleSubBufferPtr[x->frameCounter << 1]].deltaZ = -(x->frameCounter + 1) * 30;
        g_SuperNova_ActiveTriangleBufferPtr[g_SuperNova_ActiveTriangleSubBufferPtr[x->frameCounter << 1]] = 1;
        g_SuperNova_TriangleRecordsBuffer[g_SuperNova_ActiveTriangleSubBufferPtr[(x->frameCounter << 1) + 1]].deltaZ = -(x->frameCounter + 1) * 30;
        g_SuperNova_ActiveTriangleBufferPtr[g_SuperNova_ActiveTriangleSubBufferPtr[(x->frameCounter << 1) + 1]] = 1;
    }
    BattleFx_SuperNovaStepScatteringTrianglesZOnly();
    (x->frameCounter)++;
    if (x->frameCounter == 60) {
        x->ownerSlot = BATTLE_TASK_FREE;
    }
}

// For each positive g_SuperNova_ActiveTriangleBufferPtr word, adds the matching deltaZ of g_SuperNova_TriangleRecordsBuffer to
// g_SuperNova_ActiveMeshIndicesPtr dispZ and increments the active word.
// FUNCTION: FF7 0x004422d3
void __cdecl BattleFx_SuperNovaStepScatteringTrianglesZOnly(void)
{
    short i;

    for (i = 0; i < g_SuperNova_TriangleRankingCount; i++) {
        if (g_SuperNova_ActiveTriangleBufferPtr[i] > 0) {
            g_SuperNova_ActiveMeshIndicesPtr[i].dispZ += g_SuperNova_TriangleRecordsBuffer[i].deltaZ;
            (g_SuperNova_ActiveTriangleBufferPtr[i])++;
        }
    }
}

// Copies the matrix referenced by the node's parentMatrix into shared context scratch, concatenates the node
// transform into it, installs that transform and transforms the node position into the node's translation, then
// installs the original node rotation/translation matrices.
// FUNCTION: FF7 0x00442361
void __cdecl Battle3d_ComposeEffectNode(Battle3dNode *node)
{
    BattleActorAnimState *scratch;
    int transOut;
    scratch = g_BattleActor_BufferPtr;
    *(int *)scratch = node->parentMatrix;
    *(PsxMatrix *)((int)scratch + 4) = *(PsxMatrix *)*(int *)scratch;
    ConcatMatrixInPlace((char *)scratch + 4, node);
    SetRotMatrix((char *)scratch + 4);
    SetTransMatrix((char *)scratch + 4);
    RotTransPoint(&node->posX, node->translation, &transOut);
    SetRotMatrix(node);
    SetTransMatrix(node);
}

// Resolves the indexed relative primitive offset and its high-bit flag, initializes a shared
// request with flags 0x180 plus renderFlags and fade controls, sets two model texture states, and appends
// the primitive through Battle3d_DrawShrinkingSpinningTriangles with caller lists and node `node`.
// FUNCTION: FF7 0x004423f9
void __cdecl Battle3d_SubmitEffectPrimitiveAtNode(int primitiveIndex, int unusedArg2, int unusedArg3, int renderFlags, void *node)
{
    int highFlag;
    int primAddress;
    int unusedSpace[8]; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    BattleEffectPrimitive *request;

    request = g_BattleActor_Offset00c06328;
    if ((*(int *)((char *)g_SuperNova_AllocatedHeapBuffer + primitiveIndex * 4 + 4) & 0x80000000) != 0) {
        highFlag = 8;
    } else {
        highFlag = 0;
    }
    primAddress = g_SuperNova_AllocatedHeapBuffer + (*(int *)((char *)g_SuperNova_AllocatedHeapBuffer + primitiveIndex * 4 + 4) & 0x7FFFFFFF);
    request->primitive = primAddress;
    request->flags = highFlag | 0x180 | renderFlags;
    request->clearedWordB = 0;
    request->clearedWordA = 0;
    request->startValue = g_BattleFxTimelineState.startValue;
    request->stateFlags = 0x20;
    Gfx_SetPsxPrimQuadState(9, 4, (GfxPsxSpriteQuadState *)(Gfx_ModelTableGetSpriteObject(54, g_SuperNova_ResourceHandle)));
    Gfx_SetPsxPrimQuadState(9, 1, (GfxPsxSpriteQuadState *)(Gfx_ModelTableGetSpriteObject(55, g_SuperNova_ResourceHandle)));
    g_BattleOverlayDrawListHead = Battle3d_DrawShrinkingSpinningTriangles((struct BattleFxShrinkGeometry *)request, unusedArg2, unusedArg3, g_BattleOverlayDrawListHead, (struct Vec3sPacked *)g_SuperNova_ActiveMeshIndicesPtr, g_SuperNova_ActiveTriangleBufferPtr, node);
}

// Processes signed-count triangle records from geometry, skipping each whose signed selection
// is at least twenty. For other records rotates from selection and applies uniform scale
// 4096 minus selection times 200, centers the three indexed vertices at their short centroid, adds
// the eight-byte-stride displacement and composes with node. Installs/projects the vertices;
// when queried flags lack 0x60000 and the other query is positive or selection is positive, fills
// the PSX triangle with record texture words and descriptor/record brightness and submits it.
// Advances displacement by eight and record by sixteen even for skipped triangles, returning the
// render-state block pointer. unusedArg2/unusedArg3/unusedArg4 are unused here; negative selections
// pass the threshold and increase scale.
// FUNCTION: FF7 0x004424fc
int __cdecl Battle3d_DrawShrinkingSpinningTriangles(BattleFxShrinkGeometry *geometry, int unusedArg2, int unusedArg3, int unusedArg4, Vec3sPacked *displacement, short *selection, void *node)
{
    Battle3dShrinkScale *scale;
    int recordBase;
    short textureWord;
    short brightness;
    int padSpace; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    BattleFxRankedTriangleRecord *recordCursor;
    int padWord[2]; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    int capBits;
    int i;
    PsxMatrix *rotation;
    int padField; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    Vec3sPacked *vertB;
    int unused; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    Vec3sPacked *vertC;
    int stepTriCount;
    int supported[2];
    BattleFxTriangleScratch *workChunk;
    BattleFxTriangleRenderBlock *renderBlock;
    int elementNumber[2];
    PsxMatrix *composedMatrix;
    Vec3sPacked *vertA;

    workChunk = (BattleFxTriangleScratch *)Gfx_GetPsxScratchpadPtr(0);
    rotation = (PsxMatrix *)((int)workChunk + 0x28);
    composedMatrix = (PsxMatrix *)((int)rotation + 0x1E);
    scale = (Battle3dShrinkScale *)((int)composedMatrix + 0x1E);
    recordBase = geometry->blockPtr + 4;
    recordCursor = (BattleFxRankedTriangleRecord *)(recordBase + *(int *)geometry->blockPtr);
    renderBlock = (BattleFxTriangleRenderBlock *)Gfx_GetPsxPacketScratchPtr();
    stepTriCount = recordCursor->numberTriList;
    recordCursor = (BattleFxRankedTriangleRecord *)((char *)recordCursor + 2);
    textureWord = recordCursor->numberTriList & 0x19F | geometry->textureBits;
    recordCursor = (BattleFxRankedTriangleRecord *)((char *)recordCursor + 2);
    for (i = 0; i < stepTriCount; i++) {
        vertA = (Vec3sPacked *)(recordBase + recordCursor->numberTriList);
        vertB = (Vec3sPacked *)(recordBase + recordCursor->vertexBOffset);
        vertC = (Vec3sPacked *)(recordBase + recordCursor->vertexCOffset);
        if (selection[i] < 0x14) {
            workChunk->deltaAX = selection[i] << 8;
            workChunk->deltaAY = selection[i] << 7;
            workChunk->deltaAZ = 0;
            RotMatrixXYZ(workChunk, rotation);
            scale->nextScale = 0x1000 - selection[i] * 0xC8;
            scale->scale = scale->nextScale;
            scale->prevScale = scale->scale;
            ScaleMatrix(rotation, scale);
            workChunk->centroidX = (vertA->vx + vertB->vx + vertC->vx) / 3;
            workChunk->centroidY = (vertA->vy + vertB->vy + vertC->vy) / 3;
            workChunk->centroidZ = (vertA->vz + vertB->vz + vertC->vz) / 3;
            workChunk->deltaAX = vertA->vx - workChunk->centroidX;
            workChunk->deltaAY = vertA->vy - workChunk->centroidY;
            workChunk->deltaAZ = vertA->vz - workChunk->centroidZ;
            workChunk->deltaBX = vertB->vx - workChunk->centroidX;
            workChunk->deltaBY = vertB->vy - workChunk->centroidY;
            workChunk->deltaBZ = vertB->vz - workChunk->centroidZ;
            workChunk->deltaCX = vertC->vx - workChunk->centroidX;
            workChunk->deltaCY = vertC->vy - workChunk->centroidY;
            workChunk->deltaCZ = vertC->vz - workChunk->centroidZ;
            rotation->t[0] = workChunk->centroidX + displacement->vx;
            rotation->t[1] = workChunk->centroidY + displacement->vy;
            rotation->t[2] = workChunk->centroidZ + displacement->vz;
            MultiplyMatrix(node, rotation, composedMatrix);
            SetRotMatrix(composedMatrix);
            SetTransMatrix(composedMatrix);
            RefreshGlobalTransformState();
            StoreDeferredDrawArgs(workChunk, (char *)workChunk + 8, (char *)workChunk + 0x10);
            ApplyDeferredDrawArgs();
            Gfx_PsxStoreClearFlag(&capBits);
            if ((capBits & 0x60000) == 0) {
                Gfx_PsxStoreFrontFacing(supported);
                if (supported[0] > 0 || selection[i] > 0) {
                    renderBlock->opcode = 0x7000000;
                    Gfx_ReadTransformOrderingDepth2(elementNumber);
                    renderBlock->uv0Clut = recordCursor->uv0Clut;
                    renderBlock->triangleCount = recordCursor[1].numberTriList;
                    renderBlock->vertexBOffset = recordCursor[1].vertexBOffset;
                    renderBlock->textureWord = textureWord;
                    if ((geometry->flags & 0x80) != 0) {
                        brightness = recordCursor->brightness & 0xFF;
                        renderBlock->color = brightness << 0x10 | 0x24000000 | brightness << 8 | brightness;
                    } else {
                        brightness = geometry->brightness;
                        renderBlock->color = brightness << 0x10 | 0x24000000 | brightness << 8 | brightness;
                    }
                    Gfx_DrawPsxPrimitive(renderBlock);
                }
            }
        }
        displacement = (Vec3sPacked *)((char *)displacement + 8);
        recordCursor = (BattleFxRankedTriangleRecord *)((char *)recordCursor + 0x10);
    }
    return (int)renderBlock;
}

// Pushes the battle data directory using the addressed local directory buffer, calls LoadDiskFile
// for STAGE57.DAT with the addressed output local, restores the directory and returns the loader
// result. No failure branch occurs between load and directory restoration.
// FUNCTION: FF7 0x00442952
int __cdecl BattleFx_SuperNovaLoadStage57Dat(void)
{
    int dirState[51];
    int loadBuf;
    int res;

    res = 0;
    Battle_PushDataDirectory(dirState);
    // STRING: FF7 0x007d7e28
    res = (int)LoadDiskFile(&loadBuf, (void *)("STAGE57.DAT"));
    Battle_PopDataDirectory(dirState);
    return res;
}
} /* extern "C" */
