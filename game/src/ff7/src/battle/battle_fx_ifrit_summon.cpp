// src/ff7/src/battle/battle_fx_ifrit_summon.cpp
// Original: unknown (no retail __FILE__ path names this TU)
// Contents: Runs the Ifrit summon sequence: loading, the camera script with easing, the timeline,
//   morphing and twin-rotating flame models, spark particles, animated flame sprites, heat-warp
//   screen strips and the summon actor's leap movement.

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
#include "ff7/enums/main.h"
#include "lib/enums/graphics.h"

// PORT(arm): float args must be passed as their IEEE bits in int registers (retail /Od passed them on the stack as ints to an (int,int) callee).
static inline int PortFloatBits(float f) { int i; memcpy(&i, &f, sizeof(i)); return i; }
extern "C" {

struct GfxRotationAngles2;
struct GfxPsxShortVertexSlot;
struct GfxPsxSpriteQuadState;
struct BattleFxIfritPsxMesh;
struct BattleFxModelDraw;

#pragma intrinsic(abs)

// clang-format off
// GLOBAL: FF7 0x008b8650
unsigned char g_BattleFxIfritSummonSfxGroups[64] EXE_DATA;
// GLOBAL: FF7 0x008b8690
// PORT(arm): retail literal 0x008B8650 was the address of g_BattleFxIfritSummonSfxGroups; point at the port symbol.
int g_BattleSummonIfritSoundGroups = (int)&g_BattleFxIfritSummonSfxGroups;
int g_BattleSummonIfritSoundGroupsHeadPtr[1] = {
    (int)((char *)&g_BattleFxIfritSummonSfxGroups + 0x10)
};
int g_BattleSummonIfritSoundGroupsDataTail[4] = {
    (int)((char *)&g_BattleFxIfritSummonSfxGroups + 0x20), (int)((char *)&g_BattleFxIfritSummonSfxGroups + 0x30), 0x0, 0x0
};
// GLOBAL: FF7 0x008b86a8
struct SVECTOR g_BattleSummonIfritMeshSource1[609] EXE_DATA;
// GLOBAL: FF7 0x008b99b0
unsigned char g_BattleSummonIfritMeshSource2[4872] EXE_DATA;
// GLOBAL: FF7 0x008bacb8
unsigned char g_BattleSummonIfritMeshSource3[1614] EXE_DATA;
// GLOBAL: FF7 0x008bb308
unsigned char g_BattleSummonIfritMeshSource4[1614] EXE_DATA;
// GLOBAL: FF7 0x008bb958
unsigned char g_BattleSummonIfritMeshSource5[1614] EXE_DATA;
// GLOBAL: FF7 0x008bbfa8
unsigned char g_BattleSummonIfritMeshSource6[1614] EXE_DATA;
// GLOBAL: FF7 0x008bc5f8
unsigned char g_BattleSummonIfritMeshSource7[1614] EXE_DATA;
// GLOBAL: FF7 0x008bcc48
unsigned char g_BattleSummonIfritMeshSource8[1614] EXE_DATA;
// GLOBAL: FF7 0x008bd298
unsigned char g_BattleSummonIfritMeshSource9[1614] EXE_DATA;
// GLOBAL: FF7 0x008bd8e8
unsigned char g_BattleSummonIfritMeshSource10[1614] EXE_DATA;
// GLOBAL: FF7 0x008bdf38
unsigned char g_BattleSummonIfritMeshSource11[1614] EXE_DATA;
unsigned char g_BattleFxIfritSummonDataPool[4] = {0x48, 0x04, 0x00, 0x00};
// GLOBAL: FF7 0x008be58c
int g_BattleSummonIfritResourceDefs = 0x09B709B7;
// GLOBAL: FF7 0x008be590
unsigned char g_rawData_008be590[6488] EXE_DATA;
// GLOBAL: FF7 0x008bfee8
int g_BattleSummonIfritCameraScript1 = 0x004B00B1;
int g_BattleSummonIfritCameraScript1HeadPtr[1] = {
    (int)((char *)&g_BattleFxIfritSummonResourceNames + 0x0)
};
// GLOBAL: FF7 0x008bfef0
int g_BattleSummonIfritCameraScript1DataTail[113] EXE_DATA = {
    0x0, 0x0, 0x0, 0, (int)((char *)&g_BattleFxIfritSummonResourceNames + 0xc), 0x0,
    0x0, 0x0, 0, (int)((char *)&g_BattleFxIfritSummonResourceNames + 0x18), 0x0, 0x0,
    0x0, 0, (int)((char *)&g_BattleFxIfritSummonResourceNames + 0x24), 0x0, 0x0, 0x0,
    0, (int)((char *)&g_BattleFxIfritSummonResourceNames + 0x30), (int)((char *)&g_BattleFxIfritSummonResourceNames + 0x40), 0x0, 0x0, 0,
    (int)((char *)&g_BattleFxIfritSummonResourceNames + 0x4c), (int)((char *)&g_BattleFxIfritSummonResourceNames + 0x5c), 0x0, 0x0, 0, (int)((char *)&g_BattleFxIfritSummonResourceNames + 0x68),
    (int)((char *)&g_BattleFxIfritSummonResourceNames + 0x78), 0x0, 0x0, 0, (int)((char *)&g_BattleFxIfritSummonResourceNames + 0x84), (int)((char *)&g_BattleFxIfritSummonResourceNames + 0x94),
    0x0, 0x0, 0, (int)((char *)&g_BattleFxIfritSummonResourceNames + 0xa0), (int)((char *)&g_BattleFxIfritSummonResourceNames + 0xb0), 0x0,
    0x0, 0, (int)((char *)&g_BattleFxIfritSummonResourceNames + 0xbc), (int)((char *)&g_BattleFxIfritSummonResourceNames + 0xcc), 0x0, 0x0,
    0, (int)((char *)&g_BattleFxIfritSummonResourceNames + 0xd8), (int)((char *)&g_BattleFxIfritSummonResourceNames + 0xe8), 0x0, 0x0, 0,
    (int)((char *)&g_BattleFxIfritSummonResourceNames + 0xf4), (int)((char *)&g_BattleFxIfritSummonResourceNames + 0x104), 0x0, 0x0, 0, (int)((char *)&g_BattleFxIfritSummonResourceNames + 0x110),
    (int)((char *)&g_BattleFxIfritSummonResourceNames + 0x120), 0x0, 0x0, 0, (int)((char *)&g_BattleFxIfritSummonResourceNames + 0x12c), 0x0,
    0x0, 0x0, 0, (int)((char *)&g_BattleFxIfritSummonResourceNames + 0x138), (int)((char *)&g_BattleFxIfritSummonResourceNames + 0x148), 0x0,
    0x0, 0, (int)((char *)&g_BattleFxIfritSummonResourceNames + 0x154), 0x0, 0x0, 0x0,
    0, (int)((char *)&g_BattleFxIfritSummonResourceNames + 0x160), 0x0, 0x0, 0x0, 0,
    (int)((char *)&g_BattleFxIfritSummonResourceNames + 0x16c), 0x0, 0x0, 0x0, 0, (int)((char *)&g_BattleFxIfritSummonResourceNames + 0x178),
    0x0, 0x0, 0x0, 0, (int)((char *)&g_BattleFxIfritSummonResourceNames + 0x184), 0x0,
    0x0, 0x0, 0, (int)((char *)&g_BattleFxIfritSummonResourceNames + 0x190), 0x0, 0x0,
    0x0, 0, (int)((char *)&g_BattleFxIfritSummonResourceNames + 0x19c), 0x0, 0x0, 0x0,
    0, (int)((char *)&g_BattleFxIfritSummonResourceNames + 0x1a8), 0x0, 0x0, 0x0
};
// GLOBAL: FF7 0x008c00b4
int g_BattleSummonIfritWarpSlot1 = -1;
// GLOBAL: FF7 0x008c00b8
int g_BattleSummonIfritWarpSlot2 = -1;
// GLOBAL: FF7 0x008c00bc
int g_BattleSummonIfritWarpSlot3 = -1;
// GLOBAL: FF7 0x008c00c0
unsigned char g_BattleSummonIfritCameraTrack1[232] EXE_DATA;
// GLOBAL: FF7 0x008c01a8
unsigned char g_BattleSummonIfritCameraTrack2[240] EXE_DATA;
// GLOBAL: FF7 0x008c0298
unsigned int g_BattleSummonIfritModelReq1[4] EXE_DATA = {(unsigned int)&g_BattleSummonIfritMeshSource1, 0, 0x00000000, 0};
// GLOBAL: FF7 0x008c02a8
unsigned char g_BattleSummonIfritModelColor1[8] EXE_DATA;
// GLOBAL: FF7 0x008c02b0
unsigned char g_rawData_008c02b0[8] EXE_DATA;
// GLOBAL: FF7 0x008c02b8
short g_BattleSummonIfritModelScale1[4] EXE_DATA;
// GLOBAL: FF7 0x008c02c0
short g_BattleSummonIfritScaleParam1 = 4096;
// GLOBAL: FF7 0x008c02c8
short g_BattleSummonIfritModelIndices1[8] EXE_DATA;
// GLOBAL: FF7 0x008c02d8
unsigned char *g_BattleSummonIfritMorphPoses[9] = {g_BattleSummonIfritMeshSource3, g_BattleSummonIfritMeshSource4, g_BattleSummonIfritMeshSource5, g_BattleSummonIfritMeshSource6, g_BattleSummonIfritMeshSource7, g_BattleSummonIfritMeshSource8, g_BattleSummonIfritMeshSource9, g_BattleSummonIfritMeshSource10, g_BattleSummonIfritMeshSource11};
// GLOBAL: FF7 0x008c0300
unsigned char g_BattleSummonIfritModelColor2[12] EXE_DATA;
unsigned char g_rawData_008c030c[4] = {0x20, 0x00, 0x00, 0x00};
// GLOBAL: FF7 0x008c0310
short g_BattleSummonIfritModelScale2[4] EXE_DATA;
// GLOBAL: FF7 0x008c0318
short g_BattleSummonIfritScaleParam2 = 4096;
// GLOBAL: FF7 0x008c0320
struct BattleFxIfritTwinModelReq g_BattleSummonIfritModelReq3 EXE_DATA;
unsigned char g_rawData_008c034c[4] = {0x20, 0x00, 0x00, 0x00};
// GLOBAL: FF7 0x008c0350
short g_BattleSummonIfritModelScale3[4] EXE_DATA;
// GLOBAL: FF7 0x008c0358
short g_BattleSummonIfritScaleParam3 = 4096;
// GLOBAL: FF7 0x008c0360
unsigned char g_BattleSummonIfritSpriteDrawReq1[16] EXE_DATA;
// GLOBAL: FF7 0x008c0370
unsigned char g_BattleSummonIfritParticleConfig[16] EXE_DATA;
// The animated flame sprites' draw request: [0] and [1] take the sprite and its texture from the
// model table; MultiplyMatrix reads a matrix from [4] on, into g_BattleSummonIfritTransformMatrix2.
// GLOBAL: FF7 0x008c0380
int g_BattleSummonIfritTransformMatrix1[6] EXE_DATA;

// GLOBAL: FF7 0x008c0398
BattleFxIfritSpriteTransform g_BattleSummonIfritTransformMatrix2 EXE_DATA;

// GLOBAL: FF7 0x008c03b0
int g_BattleSummonIfritRotAngles1[3] EXE_DATA = {
    (int)((char *)&g_BattleFxIfritSummonDataPool + 0x0), 0, 0x0
};
unsigned char g_rawData_008c03bc[4] = {0x20, 0x00, 0x00, 0x00};
// GLOBAL: FF7 0x008c03c0
unsigned char g_BattleSummonIfritSpriteDrawReq2[16] EXE_DATA;
// GLOBAL: FF7 0x008c03d0
unsigned char g_BattleSummonIfritSpriteDrawReq3[16] EXE_DATA;
// GLOBAL: FF7 0x008c03e0
BattleFxIfritShakeOffset g_BattleSummonIfritActorShakeParams[2] EXE_DATA;
// GLOBAL: FF7 0x008c03f0
short g_BattleSummonIfritActorMoveParams[4] EXE_DATA;
unsigned char g_BattleFxIfritSummonResourceNames[436] =
    "CIRCLE.RSD\0\0"
    "FLAME_2.RSD\0"
    "FLAME_1.RSD\0"
    "RING_1.RSD\0\0"
    "IFLEET00.TIM\0\0\0\0"
    "FLAME_A.SPT\0"
    "IFLEET00.TIM\0\0\0\0"
    "FLAME_B.SPT\0"
    "IFLEET00.TIM\0\0\0\0"
    "FLAME_C.SPT\0"
    "IFLEET00.TIM\0\0\0\0"
    "FLAME_D.SPT\0"
    "IFLEET00.TIM\0\0\0\0"
    "FLAME_E.SPT\0"
    "IFLEET01.TIM\0\0\0\0"
    "FLAME_F.SPT\0"
    "IFLEET01.TIM\0\0\0\0"
    "FLAME_G.SPT\0"
    "IFLEET01.TIM\0\0\0\0"
    "FLAME_H.SPT\0"
    "IFLEET01.TIM\0\0\0\0"
    "FLAME_I.SPT\0"
    "EXP_2.RSD\0\0\0"
    "IFLEET03.TIM\0\0\0\0"
    "SMOKE_1.SPT\0"
    "FLAME_1.TIM\0"
    "FLAME_1.TIM\0"
    "FLAME_1.TIM\0"
    "FLAME_1.TIM\0"
    "GRAUND.TIM\0\0"
    "GRAUND.TIM\0\0"
    "GRAUND.TIM\0\0"
    "GRAUND.TIM";
// The per-vertex steps BattleFx_SummonIfritMorphMeshTask adds to the body mesh on its way to the
// next pose.
// GLOBAL: FF7 0x00bcb948
struct BattleFxIfritMorphStep g_BattleSummonIfritMeshVertexBuffer[203] = {0};

// The spinning mesh's matrix, followed by the table a camera-script operand -k reads as element k
// of g_BattleSummonIfritMeshState.table; the code indexes past the table's declared size.
// GLOBAL: FF7 0x00bcbfa0
BattleFxIfritMeshState g_BattleSummonIfritMeshState = {0};

unsigned char g_bssPad_00bcbfc0[20] = {0};
// GLOBAL: FF7 0x00bcbfd4
unsigned char g_BattleSummonIfritSpinReady = 0;
unsigned char g_bssPad_00bcbfd8[8] = {0};
// GLOBAL: FF7 0x00bcbfe0
unsigned char g_BattleSummonIfritStripPackets = 0;
unsigned char g_bssPad_00bcbfe4[4] = {0};
unsigned char g_bssPad_00bcbfe8[1672] = {0};
// GLOBAL: FF7 0x00bcc670
BattleFxIfritStripPacket *g_BattleSummonIfritStripCursor = 0;
unsigned char g_bssPad_00bcc674[4] = {0};
// GLOBAL: FF7 0x00bcc678
CameraScriptTrack g_BattleSummonIfritCameraFocus = {0};
// GLOBAL: FF7 0x00bcc6a4
unsigned char g_BattleSummonIfritTimelineReady = 0;
// GLOBAL: FF7 0x00bcc6a8
BattleFxPosition3s *g_BattleSummonIfritActorPosScratch = 0;
// GLOBAL: FF7 0x00bcc6ac
BattleFxIfritPulseMatrix *g_BattleSummonIfritPulseMatrix = 0;
// GLOBAL: FF7 0x00bcc6b0
int g_BattleSummonIfritTargetMask = 0;
// GLOBAL: FF7 0x00bcc6b4
unsigned char g_BattleSummonIfritBillboardReady = 0;
// GLOBAL: FF7 0x00bcc6b8
struct GfxRotationAngles2 g_BattleSummonIfritSpinAngles = {0};
// GLOBAL: FF7 0x00bcc6c0
struct BattleFxIfritShakeAmplitude *g_BattleSummonIfritBillboardStep = 0;
// GLOBAL: FF7 0x00bcc6c4
void *g_BattleSummonIfritSpinMatrix = 0;
// GLOBAL: FF7 0x00bcc6c8
PsxMatrix g_BattleSummonIfritViewMatrix = {0};
// GLOBAL: FF7 0x00bcc6e8
CameraScriptTrack *g_pBattleSummonIfritCameraTrack = 0;
// GLOBAL: FF7 0x00bcc6ec
CameraScriptTrack *g_pBattleSummonIfritCameraOther = 0;
// GLOBAL: FF7 0x00bcc6f0
int g_BattleSummonIfritSpinScaleX = 0;
// GLOBAL: FF7 0x00bcc6f4
int g_BattleSummonIfritSpinScaleY = 0;
// GLOBAL: FF7 0x00bcc6f8
int g_BattleSummonIfritSpinScaleZ = 0;
unsigned char g_bssPad_00bcc6fc[4] = {0};
// GLOBAL: FF7 0x00bcc700
BattleFxIfritTimelineState *g_BattleSummonIfritTimelineState = 0;
unsigned char g_bssPad_00bcc704[4] = {0};
// GLOBAL: FF7 0x00bcc708
struct BattleFxIfritBasisMatrix g_BattleSummonIfritBasisMatrix = {0};
// GLOBAL: FF7 0x00bcc728
unsigned char g_BattleSummonIfritPulseReady = 0;
unsigned char g_bssPad_00bcc72c[4] = {0};
// GLOBAL: FF7 0x00bcc730
CameraScriptTrack g_BattleSummonIfritCameraEye = {0};
unsigned char g_bssPad_00bcc75c[4] = {0};
// GLOBAL: FF7 0x00bcc760
short g_BattleSummonIfritModelPosition[3] = {0};
// GLOBAL: FF7 0x00bcc768
unsigned char g_BattleSummonIfritRotMatrix[32] = {0};
// GLOBAL: FF7 0x00bcc788
unsigned char g_BattleSummonIfritMoveReady = 0;
// GLOBAL: FF7 0x00bcc78c
struct GfxTableCursor *g_BattleSummonIfritLoadedRes = 0;
// GLOBAL: FF7 0x00bcc790
short g_BattleSummonIfritFacingAngles[3] = {0};
// GLOBAL: FF7 0x00bcc798
unsigned char g_BattleSummonIfritTargetCentroid[4] = {0};
unsigned char g_bssPad_00bcc79c[4] = {0};
// clang-format on

#pragma intrinsic(memset)
#pragma intrinsic(memcpy)


/*
 * Loads resources and registers sound groups for Ifrit summon.
 */
// FUNCTION: FF7 0x00592720
void __cdecl BattleFx_SummonLoadResIfrit(void)
{
    char pathScratch[200];
    GfxModelTableBank *loadFlags;
    GfxResourceRequest requestStorage;
    int typeId;
    GfxResourceRequest *requestPtr;
    int scriptPtr;

    if (g_pBattle3dScene != 0 && g_BattleSummonIfritLoadedRes == 0) {
        typeId = 0x17;
        scriptPtr = (int)&g_BattleSummonIfritCameraScript1;
        loadFlags = (GfxModelTableBank *)(g_pBattle3dScene->modelTableBank);
        requestPtr = &requestStorage;
        Gfx_InitResourceRequest(requestPtr);
        requestPtr->groupTag = 0;
        // STRING: FF7 0x008c05ac
        requestPtr->resourcePath = (char *)BattleFx_BuildResourcePath("SUMMON/IFU", pathScratch);
        Gfx_LoadModelTableIfAbsent(typeId, scriptPtr, requestPtr, &g_BattleSummonIfritLoadedRes, loadFlags);
        SfxRegisterSoundGroups((struct SoundGroup **)&g_BattleSummonIfritSoundGroups);
    }
}

/*
 * Starts the Ifrit summon: restores the body mesh from its pristine copy, resets the basis, model
 * position, spin angles, spin scale and mesh matrix, loads the resources and calls
 * BattleFx_SummonBeginIfrit.
 */
// FUNCTION: FF7 0x005927c1
int __cdecl BattleFx_SummonEnterIfrit(int targetMask, int actorIdx)
{
    memcpy(g_BattleSummonIfritMeshSource1, g_BattleSummonIfritMeshSource2, 4872);
    g_BattleSummonIfritFacingAngles[2] = 0;
    g_BattleSummonIfritFacingAngles[1] = g_BattleSummonIfritFacingAngles[2];
    g_BattleSummonIfritFacingAngles[0] = g_BattleSummonIfritFacingAngles[1];
    memset(&g_BattleSummonIfritBasisMatrix, 0, 30);
    g_BattleSummonIfritBasisMatrix.matrixM22 = 0xfd00;
    g_BattleSummonIfritBasisMatrix.matrixM00 = g_BattleSummonIfritBasisMatrix.matrixM22;
    g_BattleSummonIfritBasisMatrix.matrixM11 = 0x300;
    g_BattleSummonIfritBasisMatrix.y.transY = -1000;
    g_BattleSummonIfritModelPosition[2] = 0;
    g_BattleSummonIfritModelPosition[1] = g_BattleSummonIfritModelPosition[2];
    g_BattleSummonIfritModelPosition[0] = g_BattleSummonIfritModelPosition[1];
    g_BattleSummonIfritSpinScaleY = 0x400 /* 0.25 */;
    g_BattleSummonIfritSpinScaleX = g_BattleSummonIfritSpinScaleY;
    g_BattleSummonIfritSpinScaleZ = 0x100 /* 0.0625 */;
    g_BattleSummonIfritSpinAngles.angleX = 0x100 /* 22.5 deg */;
    g_BattleSummonIfritSpinAngles.angleY = 0x800 /* 180 deg */;
    g_BattleSummonIfritSpinAngles.angleZ = 0;
    memset(&g_BattleSummonIfritMeshState, 0, 30);
    g_BattleSummonIfritMeshState.matrixM22 = 0x400;
    g_BattleSummonIfritMeshState.matrixM11 = g_BattleSummonIfritMeshState.matrixM22;
    g_BattleSummonIfritMeshState.matrixM00 = g_BattleSummonIfritMeshState.matrixM11;
    g_BattleSummonIfritMeshState.transX = 0;
    g_BattleSummonIfritMeshState.transY = -2500;
    g_BattleSummonIfritMeshState.transZ = 1500;
    BattleFx_SummonLoadResIfrit();
    BattleFx_SummonBeginIfrit(targetMask, actorIdx);
    return 0;
}

/*
 * Places the summon 5000 units along Z from the targets' centroid (+5000 and turned half a circle
 * when the centroid's Z is below actor actorIndex's, -5000 otherwise), builds
 * g_BattleSummonIfritRotMatrix, starts the timeline task and one of the two camera scripts at
 * random, and sets stage hide flag 8.
 */
// FUNCTION: FF7 0x005928fe
void __cdecl BattleFx_SummonBeginIfrit(int targetMask, int actorIdx)
{
    short *block;

    block = (short *)Gfx_GetPsxScratchpadPtr(0);
    (*(int *)((char *)&g_BattleSummonIfritRotMatrix + 22)) = 0;
    (*(int *)((char *)&g_BattleSummonIfritRotMatrix + 18)) = (*(int *)((char *)&g_BattleSummonIfritRotMatrix + 22));
    Battle_GetActorMaskCentroid(g_BattleSummonIfritTargetMask = targetMask, block);
    if (block[2] < g_BattleActorRecords[actorIdx].posZ) {
        (*(int *)((char *)&g_BattleSummonIfritRotMatrix + 26)) = block[2] + 0x1388;
        g_BattleSummonIfritFacingAngles[1] = 0x800 /* 180 deg */;
    } else {
        (*(int *)((char *)&g_BattleSummonIfritRotMatrix + 26)) = block[2] - 0x1388;
    }
    RotMatrix((SVECTOR *)g_BattleSummonIfritFacingAngles, (PsxMatrix *)g_BattleSummonIfritRotMatrix);
    Battle_AllocateResourceSlot(BattleFx_SummonIfritTimelineTask);
    if ((rand() & 0x100) != 0) {
        BattleFx_IfritSpawnCameraScript(&g_BattleSummonIfritCameraTrack1, &g_BattleSummonIfritRotMatrix, actorIdx);
    } else {
        BattleFx_IfritSpawnCameraScript(&g_BattleSummonIfritCameraTrack2, &g_BattleSummonIfritRotMatrix, actorIdx);
    }
    g_BattleStageHideFlags |= 8;
}

/*
 * Spawns camera script execution task for Ifrit.
 */
// FUNCTION: FF7 0x005929f6
void __cdecl BattleFx_IfritSpawnCameraScript(void *cameraTrack, void *rotMatrix, int actorIndex)
{
    BattleFxIfritCameraTask *effectPtr;

    effectPtr = (BattleFxIfritCameraTask *)BATTLE_NEW_TASK_SLOT(BattleFx_IfritRunCameraScript);
    effectPtr->cameraTrack = (int)cameraTrack;
    effectPtr->rotMatrix = (int)rotMatrix;
    effectPtr->actorIndex = actorIndex;
}

/*
 * Interpreter task executing Ifrit camera script commands.
 */
// FUNCTION: FF7 0x00592a36
void __cdecl BattleFx_IfritRunCameraScript(void)
{
    /* v and x are unused; they keep the original frame's size. */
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

    taskPtr = (CameraScriptTask *)BATTLE_CURRENT_TASK_SLOT;
    vecA = (CameraScriptVector *)Gfx_GetPsxScratchpadPtr(0);
    vecB = vecA + 1;
    wideVec = (int *)(vecB + 1);
    if (g_BattleIsPaused == 0) {
        if (taskPtr->initialized == 0) {
            g_BattleSummonIfritCameraEye.frames = 0;
            g_BattleSummonIfritCameraFocus.frames = 0;
            g_BattleSummonIfritCameraEye.actor = -1;
            g_BattleSummonIfritCameraFocus.actor = -1;
            taskPtr->initialized = 1;
        }
        while (g_BattleSummonIfritCameraEye.frames == 0 || g_BattleSummonIfritCameraFocus.frames == 0) {
            opcode = *taskPtr->cursor++;
            if (opcode & 0x40) {
                g_pBattleSummonIfritCameraTrack = &g_BattleSummonIfritCameraEye;
                g_pBattleSummonIfritCameraOther = &g_BattleSummonIfritCameraFocus;
            } else {
                g_pBattleSummonIfritCameraTrack = &g_BattleSummonIfritCameraFocus;
                g_pBattleSummonIfritCameraOther = &g_BattleSummonIfritCameraEye;
            }
            g_pBattleSummonIfritCameraTrack->mode = opcode & ~0xc0;
            switch (g_pBattleSummonIfritCameraTrack->mode) {
            case SUMMON_CAMERA_WAIT:
                g_pBattleSummonIfritCameraTrack->frames = BattleFx_IfritReadCameraScriptOperand(&taskPtr->cursor);
                break;
            case SUMMON_CAMERA_SET_POSITION:
                g_pBattleSummonIfritCameraTrack->position.x = *taskPtr->cursor++;
                g_pBattleSummonIfritCameraTrack->position.y = *taskPtr->cursor++;
                g_pBattleSummonIfritCameraTrack->position.z = *taskPtr->cursor++;
                break;
            case SUMMON_CAMERA_MOVE_LINEAR:
                g_pBattleSummonIfritCameraTrack->frames = BattleFx_IfritReadCameraScriptOperand(&taskPtr->cursor);
                g_pBattleSummonIfritCameraTrack->velocity.x = (*taskPtr->cursor++ - g_pBattleSummonIfritCameraTrack->position.x) / g_pBattleSummonIfritCameraTrack->frames;
                g_pBattleSummonIfritCameraTrack->velocity.y = (*taskPtr->cursor++ - g_pBattleSummonIfritCameraTrack->position.y) / g_pBattleSummonIfritCameraTrack->frames;
                g_pBattleSummonIfritCameraTrack->velocity.z = (*taskPtr->cursor++ - g_pBattleSummonIfritCameraTrack->position.z) / g_pBattleSummonIfritCameraTrack->frames;
                break;
            case SUMMON_CAMERA_MOVE_ORBIT:
                vecA->x = g_pBattleSummonIfritCameraOther->position.x - g_pBattleSummonIfritCameraTrack->position.x;
                vecA->y = g_pBattleSummonIfritCameraOther->position.y - g_pBattleSummonIfritCameraTrack->position.y;
                vecA->z = g_pBattleSummonIfritCameraOther->position.z - g_pBattleSummonIfritCameraTrack->position.z;
                g_pBattleSummonIfritCameraTrack->distance = SqrtToInt(vecA->x * vecA->x + vecA->y * vecA->y + vecA->z * vecA->z);
                g_pBattleSummonIfritCameraTrack->base = g_pBattleSummonIfritCameraTrack->position;
                g_pBattleSummonIfritCameraTrack->frames = BattleFx_IfritReadCameraScriptOperand(&taskPtr->cursor);
                vecA->x = *taskPtr->cursor++;
                vecA->y = *taskPtr->cursor++;
                vecA->z = *taskPtr->cursor++;
                g_pBattleSummonIfritCameraTrack->velocity.x = (vecA->x - g_pBattleSummonIfritCameraTrack->position.x) / g_pBattleSummonIfritCameraTrack->frames;
                g_pBattleSummonIfritCameraTrack->velocity.y = (vecA->y - g_pBattleSummonIfritCameraTrack->position.y) / g_pBattleSummonIfritCameraTrack->frames;
                g_pBattleSummonIfritCameraTrack->velocity.z = (vecA->z - g_pBattleSummonIfritCameraTrack->position.z) / g_pBattleSummonIfritCameraTrack->frames;
                switch (g_pBattleSummonIfritCameraOther->mode) {
                case SUMMON_CAMERA_MOVE_LINEAR:
                    vecB->x = g_pBattleSummonIfritCameraOther->position.x + g_pBattleSummonIfritCameraOther->velocity.x * g_pBattleSummonIfritCameraOther->frames;
                    vecB->y = g_pBattleSummonIfritCameraOther->position.y + g_pBattleSummonIfritCameraOther->velocity.y * g_pBattleSummonIfritCameraOther->frames;
                    vecB->z = g_pBattleSummonIfritCameraOther->position.z + g_pBattleSummonIfritCameraOther->velocity.z * g_pBattleSummonIfritCameraOther->frames;
                    break;
                default:
                    vecB->x = g_pBattleSummonIfritCameraOther->position.x;
                    vecB->y = g_pBattleSummonIfritCameraOther->position.y;
                    vecB->z = g_pBattleSummonIfritCameraOther->position.z;
                    break;
                }
                vecA->x -= vecB->x;
                vecA->y -= vecB->y;
                vecA->z -= vecB->z;
                g_pBattleSummonIfritCameraTrack->delta = (SqrtToInt(vecA->x * vecA->x + vecA->y * vecA->y + vecA->z * vecA->z) - g_pBattleSummonIfritCameraTrack->distance) / g_pBattleSummonIfritCameraTrack->frames;
                break;
            case SUMMON_CAMERA_MOVE_ACCEL:
                g_pBattleSummonIfritCameraTrack->frames = BattleFx_IfritReadCameraScriptOperand(&taskPtr->cursor);
                vecA->x = *taskPtr->cursor++ - g_pBattleSummonIfritCameraTrack->position.x;
                vecA->y = *taskPtr->cursor++ - g_pBattleSummonIfritCameraTrack->position.y;
                vecA->z = *taskPtr->cursor++ - g_pBattleSummonIfritCameraTrack->position.z;
                g_pBattleSummonIfritCameraTrack->base.x = ((vecA->x - g_pBattleSummonIfritCameraTrack->velocity.x * g_pBattleSummonIfritCameraTrack->frames) * 2) / (g_pBattleSummonIfritCameraTrack->frames * g_pBattleSummonIfritCameraTrack->frames);
                g_pBattleSummonIfritCameraTrack->base.y = ((vecA->y - g_pBattleSummonIfritCameraTrack->velocity.y * g_pBattleSummonIfritCameraTrack->frames) * 2) / (g_pBattleSummonIfritCameraTrack->frames * g_pBattleSummonIfritCameraTrack->frames);
                g_pBattleSummonIfritCameraTrack->base.z = ((vecA->z - g_pBattleSummonIfritCameraTrack->velocity.z * g_pBattleSummonIfritCameraTrack->frames) * 2) / (g_pBattleSummonIfritCameraTrack->frames * g_pBattleSummonIfritCameraTrack->frames);
                break;
            case SUMMON_CAMERA_MOVE_EASED:
                g_pBattleSummonIfritCameraTrack->frames = BattleFx_IfritReadCameraScriptOperand(&taskPtr->cursor);
                g_pBattleSummonIfritCameraTrack->easing = *taskPtr->cursor++;
                g_pBattleSummonIfritCameraTrack->distance = 0;
                g_pBattleSummonIfritCameraTrack->delta = 0x1000 / g_pBattleSummonIfritCameraTrack->frames;
                g_pBattleSummonIfritCameraTrack->base.x = g_pBattleSummonIfritCameraTrack->position.x;
                g_pBattleSummonIfritCameraTrack->base.y = g_pBattleSummonIfritCameraTrack->position.y;
                g_pBattleSummonIfritCameraTrack->base.z = g_pBattleSummonIfritCameraTrack->position.z;
                g_pBattleSummonIfritCameraTrack->velocity.x = *taskPtr->cursor++ - g_pBattleSummonIfritCameraTrack->position.x;
                g_pBattleSummonIfritCameraTrack->velocity.y = *taskPtr->cursor++ - g_pBattleSummonIfritCameraTrack->position.y;
                g_pBattleSummonIfritCameraTrack->velocity.z = *taskPtr->cursor++ - g_pBattleSummonIfritCameraTrack->position.z;
                break;
            case SUMMON_CAMERA_ATTACH_BONE:
                if ((g_pBattleSummonIfritCameraTrack->actor = *taskPtr->cursor++) == 0)
                    g_pBattleSummonIfritCameraTrack->actor = taskPtr->actor;
                g_pBattleSummonIfritCameraTrack->bone = *taskPtr->cursor++;
                break;
            case SUMMON_CAMERA_DETACH:
                g_pBattleSummonIfritCameraTrack->actor = -1;
                break;
            case SUMMON_CAMERA_WAIT_NO_WRITEBACK:
                g_pBattleSummonIfritCameraTrack->frames = BattleFx_IfritReadCameraScriptOperand(&taskPtr->cursor);
                break;
            case SUMMON_CAMERA_SET_SCRIPT_VALUE:
                g_BattleCameraScriptValue = *taskPtr->cursor++;
                break;
            default:
                taskPtr->active = BATTLE_TASK_FREE;
                return;
            }
        }
        g_pBattleSummonIfritCameraTrack = &g_BattleSummonIfritCameraEye;
        g_pBattleSummonIfritCameraOther = &g_BattleSummonIfritCameraFocus;
        for (trackIndex = 0; trackIndex < 2; trackIndex++) {
            switch (g_pBattleSummonIfritCameraTrack->mode) {
            case SUMMON_CAMERA_WAIT:
                break;
            case SUMMON_CAMERA_MOVE_ACCEL:
                g_pBattleSummonIfritCameraTrack->velocity.x += g_pBattleSummonIfritCameraTrack->base.x;
                g_pBattleSummonIfritCameraTrack->velocity.y += g_pBattleSummonIfritCameraTrack->base.y;
                g_pBattleSummonIfritCameraTrack->velocity.z += g_pBattleSummonIfritCameraTrack->base.z;
            case SUMMON_CAMERA_MOVE_LINEAR:
                g_pBattleSummonIfritCameraTrack->position.x += g_pBattleSummonIfritCameraTrack->velocity.x;
                g_pBattleSummonIfritCameraTrack->position.y += g_pBattleSummonIfritCameraTrack->velocity.y;
                g_pBattleSummonIfritCameraTrack->position.z += g_pBattleSummonIfritCameraTrack->velocity.z;
                break;
            case SUMMON_CAMERA_MOVE_ORBIT:
                g_pBattleSummonIfritCameraTrack->base.x += g_pBattleSummonIfritCameraTrack->velocity.x;
                g_pBattleSummonIfritCameraTrack->base.y += g_pBattleSummonIfritCameraTrack->velocity.y;
                g_pBattleSummonIfritCameraTrack->base.z += g_pBattleSummonIfritCameraTrack->velocity.z;
                g_pBattleSummonIfritCameraTrack->distance += g_pBattleSummonIfritCameraTrack->delta;
                wideVec[0] = g_pBattleSummonIfritCameraOther->position.x - g_pBattleSummonIfritCameraTrack->base.x;
                wideVec[1] = g_pBattleSummonIfritCameraOther->position.y - g_pBattleSummonIfritCameraTrack->base.y;
                wideVec[2] = g_pBattleSummonIfritCameraOther->position.z - g_pBattleSummonIfritCameraTrack->base.z;
                VectorNormalToSVector(wideVec, (short *)vecA);
                g_pBattleSummonIfritCameraTrack->position.x = g_pBattleSummonIfritCameraOther->position.x - ((vecA->x * g_pBattleSummonIfritCameraTrack->distance) >> 12);
                g_pBattleSummonIfritCameraTrack->position.y = g_pBattleSummonIfritCameraOther->position.y - ((vecA->y * g_pBattleSummonIfritCameraTrack->distance) >> 12);
                g_pBattleSummonIfritCameraTrack->position.z = g_pBattleSummonIfritCameraOther->position.z - ((vecA->z * g_pBattleSummonIfritCameraTrack->distance) >> 12);
                break;
            case SUMMON_CAMERA_MOVE_EASED:
                g_pBattleSummonIfritCameraTrack->distance += g_pBattleSummonIfritCameraTrack->delta;
                eased = g_pBattleSummonIfritCameraTrack->distance;
                eased = BattleFx_IfritApplyCameraEasing(eased, g_pBattleSummonIfritCameraTrack->easing);
                g_pBattleSummonIfritCameraTrack->position.x = g_pBattleSummonIfritCameraTrack->base.x + ((g_pBattleSummonIfritCameraTrack->velocity.x * eased) >> 12);
                g_pBattleSummonIfritCameraTrack->position.y = g_pBattleSummonIfritCameraTrack->base.y + ((g_pBattleSummonIfritCameraTrack->velocity.y * eased) >> 12);
                g_pBattleSummonIfritCameraTrack->position.z = g_pBattleSummonIfritCameraTrack->base.z + ((g_pBattleSummonIfritCameraTrack->velocity.z * eased) >> 12);
                break;
            }
            g_pBattleSummonIfritCameraTrack->frames--;
            g_pBattleSummonIfritCameraTrack = &g_BattleSummonIfritCameraFocus;
            g_pBattleSummonIfritCameraOther = &g_BattleSummonIfritCameraEye;
        }
    }
    if (taskPtr->matrix) {
        if (g_BattleSummonIfritCameraEye.mode != SUMMON_CAMERA_WAIT_NO_WRITEBACK) {
            SetRotMatrix((void *)taskPtr->matrix);
            SetTransMatrix((void *)taskPtr->matrix);
            if (g_BattleSummonIfritCameraEye.actor == -1) {
                RotTransPoint(&g_BattleSummonIfritCameraEye.position, wideVec, &bits);
                g_BattleCameraPosition.cameraPosX = wideVec[0];
                g_BattleCameraPosition.cameraPosY = wideVec[1];
                g_BattleCameraPosZ = wideVec[2];
            } else {
                RotateSVectorByInstalledMatrix(&g_BattleSummonIfritCameraEye.position, wideVec);
                if (g_BattleSummonIfritCameraEye.bone != -1) {
                    Battle_GetBoneWorldPos(g_BattleSummonIfritCameraEye.actor, g_BattleSummonIfritCameraEye.bone, (short *)vecA);
                } else {
                    vecA->x = g_BattleActorRecords[g_BattleSummonIfritCameraEye.actor].posX;
                    vecA->y = g_BattleActorRecords[g_BattleSummonIfritCameraEye.actor].posY;
                    vecA->z = g_BattleActorRecords[g_BattleSummonIfritCameraEye.actor].posZ;
                }
                g_BattleCameraPosition.cameraPosX = wideVec[0] + vecA->x;
                g_BattleCameraPosition.cameraPosY = wideVec[1] + vecA->y;
                g_BattleCameraPosZ = wideVec[2] + vecA->z;
                SetRotMatrix((void *)taskPtr->matrix);
                SetTransMatrix((void *)taskPtr->matrix);
            }
        }
        if (g_BattleSummonIfritCameraFocus.mode != SUMMON_CAMERA_WAIT_NO_WRITEBACK) {
            if (g_BattleSummonIfritCameraFocus.actor == -1) {
                RotTransPoint(&g_BattleSummonIfritCameraFocus.position, wideVec, &bits);
                g_BattleCameraFocalPoint.focalPointX = wideVec[0];
                g_BattleCameraFocalPoint.focalPointY = wideVec[1];
                g_BattleCameraFocusZ = wideVec[2];
            } else {
                RotateSVectorByInstalledMatrix(&g_BattleSummonIfritCameraFocus.position, wideVec);
                if (g_BattleSummonIfritCameraFocus.bone != -1) {
                    Battle_GetBoneWorldPos(g_BattleSummonIfritCameraFocus.actor, g_BattleSummonIfritCameraFocus.bone, (short *)vecA);
                } else {
                    vecA->x = g_BattleActorRecords[g_BattleSummonIfritCameraFocus.actor].posX;
                    vecA->y = g_BattleActorRecords[g_BattleSummonIfritCameraFocus.actor].posY;
                    vecA->z = g_BattleActorRecords[g_BattleSummonIfritCameraFocus.actor].posZ;
                }
                g_BattleCameraFocalPoint.focalPointX = wideVec[0] + vecA->x;
                g_BattleCameraFocalPoint.focalPointY = wideVec[1] + vecA->y;
                g_BattleCameraFocusZ = wideVec[2] + vecA->z;
            }
        }
    } else {
        if (g_BattleSummonIfritCameraEye.mode != SUMMON_CAMERA_WAIT_NO_WRITEBACK) {
            *(int *)&g_BattleCameraPosition = *(int *)&g_BattleSummonIfritCameraEye.position;
            *(int *)&g_BattleCameraPosZ = *(int *)&g_BattleSummonIfritCameraEye.position.z;
        }
        if (g_BattleSummonIfritCameraFocus.mode != SUMMON_CAMERA_WAIT_NO_WRITEBACK) {
            *(int *)&g_BattleCameraFocalPoint = *(int *)&g_BattleSummonIfritCameraFocus.position;
            // PORT(arm): 4-byte store into a 2-byte short clobbered the adjacent g_BattleNewTargetMask; store 16 bits.
            g_BattleCameraFocusZ = (short)g_BattleSummonIfritCameraFocus.position.z;
        }
    }
}

/*
 * Reads one operand from the camera script and advances the cursor; a negative operand -k reads
 * element k of g_BattleSummonIfritMeshState.table instead.
 */
// FUNCTION: FF7 0x0059397c
short __cdecl BattleFx_IfritReadCameraScriptOperand(short **cursorPtr)
{
    int operand;

    operand = **cursorPtr;
    (*cursorPtr)++;
    if (operand < 0) {
        operand = g_BattleSummonIfritMeshState.table[-operand];
    }
    return (short)operand;
}

/*
 * Applies easing interpolation to camera script coordinates.
 */
// FUNCTION: FF7 0x005939b6
int __cdecl BattleFx_IfritApplyCameraEasing(int value, int easeAmount)
{
    int i;
    int origValue;
    int passes;

    origValue = value;
    if (easeAmount > 0) {
        passes = easeAmount >> 8;
        for (i = 0; i < passes; i++) {
            value = SinFixed(value / 4);
        }
    } else {
        easeAmount = -easeAmount;
        passes = easeAmount >> 8;
        value = 0x1000 - value;
        for (i = 0; i < passes; i++) {
            value = SinFixed(value / 4);
        }
        value = 0x1000 - value;
    }
    passes = (easeAmount & 0xFF) + 1;
    value = (value * passes + origValue * (0x100 - passes)) >> 8;
    return value;
}

/*
 * Main timeline task controlling Ifrit animation, fire effects, and camera.
 */
// FUNCTION: FF7 0x00593a95
void __cdecl BattleFx_SummonIfritTimelineTask(void)
{
    int stage;
    BattleFxSummonIfritRingRecord *ringRecord;
    BattleTaskSlot *taskPtr;
    int i;
    BattleFxIfritTimeline *pSubtask;

    taskPtr = BATTLE_CURRENT_TASK_SLOT;
    if ((g_BattleSummonIfritTimelineReady & 1) == 0) {
        g_BattleSummonIfritTimelineReady |= 1;
        g_BattleSummonIfritTimelineState = (BattleFxIfritTimelineState *)Gfx_GetPsxScratchpadPtr(0);
    }
    MultiplyMatrix(&g_BattleCameraTransform, g_BattleSummonIfritRotMatrix, &g_BattleSummonIfritViewMatrix);
    if (g_BattleIsPaused != 0) {
        return;
    }
    stage = taskPtr->frameCounter;
    if (stage < 4) {
        if (stage == 0) {
            Battle_StartFixedPointRamp(0x400, 4);
            g_BattleFxTimelineState.red = 0x80;
            g_BattleFxTimelineState.channel1 = 0;
            g_BattleFxTimelineState.channel2 = 0;
        }
    } else {
        stage -= 4;
        if (stage < 10) {
            if (stage == 0) {
                Battle_AllocateResourceSlot(BattleFx_SummonIfritMorphMeshTask);
                Battle_DispatchSfxOpcodeDirect(SOUND_SFX_PLAY_3, 0x40, 0);
            }
        } else {
            stage -= 10;
            if (stage < 10) {
                if (stage == 0) {
                    ringRecord = (BattleFxSummonIfritRingRecord *)Battle_AllocSceneMessage(1);
                    ringRecord->rotX = *(short *)((char *)&g_BattleSummonIfritRotMatrix + 18);
                    ringRecord->rotY = *(short *)((char *)&g_BattleSummonIfritRotMatrix + 22);
                    ringRecord->rotZ = *(short *)((char *)&g_BattleSummonIfritRotMatrix + 26);
                    ringRecord->angleY = g_BattleSummonIfritFacingAngles[1] ^ 0x800;
                    Battle_AllocateResourceSlot(BattleFx_SummonIfritGrowFadeModelTask);
                    Battle_AllocateResourceSlot(BattleFx_SummonIfritTwinRotatingModelTask);
                    Battle_AllocateResourceSlot(BattleFx_SummonIfritMoveSummonActorTask);
                }
            } else {
                stage -= 10;
                if (stage < 20) { /* empty first arm: lib/codegen.h */
                } else {
                    stage -= 20;
                    if (stage < 50) {
                        if (stage == 0) {
                            Battle_DispatchSfxOpcodeDirect(SOUND_SFX_PLAY_3, 0x40, 1);
                        }
                        if (stage < 5) {
                            pSubtask = (BattleFxIfritTimeline *)BATTLE_NEW_TASK_SLOT(BattleFx_SummonIfritPulsingFadeModelTask);
                            pSubtask->posX = 0;
                            pSubtask->posY = rand() % 1000 - 3500;
                            pSubtask->posZ = 0;
                            pSubtask->shakeX = 0;
                            pSubtask->shakeY = rand() & 0xFFF;
                            pSubtask->shakeZ = 0;
                            pSubtask->scale = rand() % 0x80 + 0x180;
                        }
                    } else {
                        stage -= 50;
                        if (stage < 21) {
                            if (stage == 0) {
                                Battle_DispatchSfxOpcodeDirect(SOUND_SFX_PLAY_3, 0x40, 2);
                                Sfx_ReleaseCachedBuffer(0x1AC, 0);
                                Sfx_ReleaseCachedBuffer(0x1AD, 0);
                                Sfx_ReleaseCachedBuffer(0x1AE, 0);
                            }
                        } else {
                            stage -= 21;
                            if (stage < 29) {
                                Battle3d_GetActorAttachMatrix(3, 5, (PsxMatrix *)((int)g_BattleActorRecords[3].boneNodes5));
                                Battle_ComposeMatrixRelativeToCamera((short *)&g_BattleCameraTransform, g_BattleActorRecords[3].boneNodes5, (PsxMatrix *)g_BattleSummonIfritTimelineState);
                                SetRotMatrix((void *)g_BattleSummonIfritTimelineState);
                                SetTransMatrix(g_BattleSummonIfritTimelineState);
                                RotTransPoint(&g_BattleSummonIfritActorMoveParams, (char *)g_BattleSummonIfritTimelineState + 0x1E, (char *)g_BattleSummonIfritTimelineState + 0x30);
                                for (i = 0; i < 2; i++) {
                                    pSubtask = (BattleFxIfritTimeline *)BATTLE_NEW_TASK_SLOT(BattleFx_SummonIfritBillboardSpriteTask);
                                    pSubtask->posX = g_BattleSummonIfritTimelineState->transformedX;
                                    pSubtask->posY = g_BattleSummonIfritTimelineState->transformedY;
                                    pSubtask->posZ = g_BattleSummonIfritTimelineState->transformedZ;
                                    pSubtask->shakeX = g_BattleSummonIfritActorShakeParams[i].x + rand() % 10 + -5;
                                    pSubtask->shakeY = g_BattleSummonIfritActorShakeParams[i].y + rand() % 10 + -5;
                                    pSubtask->shakeZ = g_BattleSummonIfritActorShakeParams[i].z + rand() % 10 + -5;
                                    pSubtask->scale = rand() % 0x200 + 0x200;
                                }
                            } else {
                                stage -= 29;
                                if (stage < 18) {
                                    if (stage == 0) {
                                        Battle_AllocateResourceSlot(BattleFx_SummonIfritSpinningMeshTask);
                                    }
                                } else {
                                    stage -= 18;
                                    if (stage < 20) {
                                        if (stage == 0) {
                                            Battle_AllocateResourceSlot(BattleFx_SummonIfritDrawMeshSpawnParticlesTask);
                                        }
                                        if (stage == 0) {
                                            Battle_DispatchSfxOpcodeDirect(SOUND_SFX_PLAY_3, 0x40, 3);
                                            Sfx_ReleaseCachedBuffer(0x1AF, 1);
                                            Sfx_ReleaseCachedBuffer(0x1B0, 1);
                                            Sfx_ReleaseCachedBuffer(0x1B1, 1);
                                        }
                                    } else {
                                        stage -= 20;
                                        if (stage < 15) {
                                            if (stage == 0) {
                                                Battle_AllocateResourceSlot(BattleFx_SummonIfritSpawnAnimatedSpritesTask);
                                                ringRecord = (BattleFxSummonIfritRingRecord *)Battle_AllocSceneMessage(2);
                                            }
                                        } else {
                                            stage -= 15;
                                            if (stage < 15) {
                                                if (stage == 0) {
                                                    for (i = 0; i < 10; i++) {
                                                        if ((g_BattleSummonIfritTargetMask & 1 << i) != 0) {
                                                            Battle_PostActorHitOrHurtMessage(i);
                                                        }
                                                    }
                                                    Battle_AllocateResourceSlot(BattleFx_SummonIfritScreenStripWarpTask);
                                                }
                                            } else {
                                                Battle_StartFixedPointRamp(0, 4);
                                                g_BattleStageHideFlags = 0;
                                                taskPtr->ownerSlot = BATTLE_TASK_FREE;
                                                if (g_BattleSummonIfritWarpSlot1 >= 0) {
                                                    Battle3d_ReleaseOffscreenSlot(g_BattleSummonIfritWarpSlot1);
                                                    g_BattleSummonIfritWarpSlot1 = 0xFFFFFFFF;
                                                }
                                                if (g_BattleSummonIfritWarpSlot2 >= 0) {
                                                    Battle3d_ReleaseOffscreenSlot(g_BattleSummonIfritWarpSlot2);
                                                    g_BattleSummonIfritWarpSlot2 = 0xFFFFFFFF;
                                                }
                                                if (g_BattleSummonIfritWarpSlot3 >= 0) {
                                                    Battle3d_ReleaseOffscreenSlot(g_BattleSummonIfritWarpSlot3);
                                                    g_BattleSummonIfritWarpSlot3 = 0xFFFFFFFF;
                                                }
                                                Sfx_ReleaseCachedBuffer(0x1B2, 2);
                                                Sfx_ReleaseCachedBuffer(0x1B3, 2);
                                                Sfx_ReleaseCachedBuffer(0x1B4, 2);
                                                Sfx_ReleaseCachedBuffer(0x1B5, 3);
                                                Sfx_ReleaseCachedBuffer(0x1B6, 3);
                                                Sfx_ReleaseCachedBuffer(0x1B7, 3);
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
 * Morphs Ifrit body mesh vertices across keyframe poses.
 */
// FUNCTION: FF7 0x005940b2
void __cdecl BattleFx_SummonIfritMorphMeshTask(void)
{
    int frameCount;
    BattleFxPhaseControllerTask *task;
    int vertexIndex;
    SVECTOR *pSrcPose;
    SVECTOR *cur;
    void *dataBlock;

    task = (BattleFxPhaseControllerTask *)BATTLE_CURRENT_TASK_SLOT;
    dataBlock = (void *)Gfx_GetPsxScratchpadPtr(0);
    frameCount = task->frameCount;
    if (frameCount < 10) {
        g_BattleSummonIfritModelIndices1[0] = (frameCount << 12) / 10;
        g_BattleSummonIfritScaleParam1 = g_BattleSummonIfritModelIndices1[0];
        g_BattleSummonIfritModelScale1[0] = g_BattleSummonIfritScaleParam1;
    } else {
        frameCount -= 10;
        if (frameCount < 30) {
            g_BattleSummonIfritModelIndices1[0] = 0x1000;
            g_BattleSummonIfritScaleParam1 = g_BattleSummonIfritModelIndices1[0];
            g_BattleSummonIfritModelScale1[0] = g_BattleSummonIfritScaleParam1;
        } else {
            task->stage = BATTLE_TASK_FREE;
            return;
        }
    }
    MultiplyMatrix(g_BattleSummonIfritRotMatrix, g_BattleSummonIfritModelScale1, dataBlock);
    MultiplyMatrix(&g_BattleCameraTransform, dataBlock, dataBlock);
    SetRotMatrix(dataBlock);
    SetTransMatrix(dataBlock);
    (*(int *)&g_BattleSummonIfritModelColor1) = Gfx_ModelTableGetRenderObject(0, g_BattleSummonIfritLoadedRes);
    RefreshGlobalTransformState();
    Gfx_SetPsxPrimQuadState(9, 4, (GfxPsxSpriteQuadState *)(Gfx_ModelTableGetSpriteObject(19, g_BattleSummonIfritLoadedRes)));
    Gfx_SetPsxPrimQuadState(9, 1, (GfxPsxSpriteQuadState *)(Gfx_ModelTableGetSpriteObject(20, g_BattleSummonIfritLoadedRes)));
    Gfx_SetPsxPrimQuadState(0xB, 4, (GfxPsxSpriteQuadState *)(Gfx_ModelTableGetSpriteObject(21, g_BattleSummonIfritLoadedRes)));
    Gfx_SetPsxPrimQuadState(0xB, 1, (GfxPsxSpriteQuadState *)(Gfx_ModelTableGetSpriteObject(22, g_BattleSummonIfritLoadedRes)));
    g_BattleOverlayDrawListHead = BattleFx_SummonIfritDrawPsxMesh((BattleFxIfritPsxMesh *)&g_BattleSummonIfritModelReq1, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleOverlayDrawListHead);
    g_BattleOverlayDrawListHead = BattleFx_SubmitModelDraw((BattleFxModelDraw *)&g_BattleSummonIfritModelColor1, g_BattleCurrentOrderingTable + BATTLE_OT_SORTED_LAST, 0, g_BattleOverlayDrawListHead);
    if (g_BattleIsPaused == 0) {
        frameCount = task->frameCount;
        if (frameCount < 36) {
            if (frameCount % 4 == 0) {
                pSrcPose = (SVECTOR *)g_BattleSummonIfritMorphPoses[frameCount / 4];
                cur = (SVECTOR *)(((unsigned char *)g_BattleSummonIfritMeshSource1) + 4);
                for (vertexIndex = 0; vertexIndex < 202; vertexIndex++) {
                    g_BattleSummonIfritMeshVertexBuffer[vertexIndex].stepX = (pSrcPose->vx - cur->vx) / 4;
                    g_BattleSummonIfritMeshVertexBuffer[vertexIndex].stepY = (pSrcPose->vy - cur->vy) / 4;
                    g_BattleSummonIfritMeshVertexBuffer[vertexIndex].stepZ = (pSrcPose->vz - cur->vz) / 4;
                    pSrcPose++;
                    cur++;
                }
            }
            cur = (SVECTOR *)(((unsigned char *)g_BattleSummonIfritMeshSource1) + 4);
            for (vertexIndex = 0; vertexIndex < 202; vertexIndex++) {
                cur->vx += g_BattleSummonIfritMeshVertexBuffer[vertexIndex].stepX;
                cur->vy += g_BattleSummonIfritMeshVertexBuffer[vertexIndex].stepY;
                cur->vz += g_BattleSummonIfritMeshVertexBuffer[vertexIndex].stepZ;
                cur++;
            }
        }
        (task->frameCount)++;
    }
}

/*
 * Transforms and draws a PSX mesh (see BattleFxIfritMeshStream): its flat textured
 * triangles and quads, then its gouraud triangles and quads, each culled by the GTE flags and,
 * unless flag 0x20 is set, by facing. Returns the last primitive written.
 */
// FUNCTION: FF7 0x005943fb
int __cdecl BattleFx_SummonIfritDrawPsxMesh(BattleFxIfritPsxMesh *ifritMesh, int orderingTable, int depthShift, int packetCursor)
{
    int vertA;
    int vertB;
    int dataBase;
    BattleFxPsxQuadPacket *polyE;
    int capability;
    BattleFxIfritMeshCursorPrim *primBuffer;
    int iPart;
    int bytes;
    BattleFxIfritMeshCursorPrim *linePrim;
    int padField; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    int unused; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    unsigned short attribBits;
    int numPrims;
    int pointerC;
    int shadeValue[2];
    int status;
    BattleFxIfritMeshStream *entPtr;
    BattleFxPsxQuadPacket *lastPrim;

    dataBase = ifritMesh->dataPtr + 4;
    entPtr = (BattleFxIfritMeshStream *)(dataBase + *(int *)ifritMesh->dataPtr);
    primBuffer = (BattleFxIfritMeshCursorPrim *)Gfx_GetPsxPacketScratchPtr();
    numPrims = entPtr->count;
    entPtr = (BattleFxIfritMeshStream *)((char *)entPtr + 2);
    attribBits = entPtr->attributes & 0x19F | ifritMesh->attributeBits;
    entPtr = (BattleFxIfritMeshStream *)((char *)entPtr + 2);
    vertA = dataBase + entPtr->vertexA;
    vertB = dataBase + entPtr->vertexB;
    pointerC = dataBase + entPtr->vertexC;
    for (iPart = 0; iPart < numPrims; iPart++) {
        StoreDeferredDrawArgs((void *)vertA, (void *)vertB, (void *)pointerC);
        ApplyDeferredDrawArgs();
        vertA = dataBase + entPtr->ft3.nextVertex[0];
        vertB = dataBase + entPtr->ft3.nextVertex[1];
        pointerC = dataBase + entPtr->ft3.nextVertex[2];
        Gfx_PsxStoreClearFlag(&capability);
        if ((capability & 0x60000) == 0) {
            if ((ifritMesh->flags & 0x20) != 0) {
                status = 1;
            } else {
                Gfx_PsxStoreFrontFacing(&status);
            }
            if (status > 0) {
                primBuffer->tag = 0x7000000;
                Gfx_ReadTransformOrderingDepth2(&bytes);
                primBuffer->uvClut = entPtr->ft3.uvClut;
                primBuffer->uv1 = entPtr->ft3.uv1;
                primBuffer->uv2 = entPtr->ft3.uv2;
                primBuffer->tpage = attribBits;
                if ((ifritMesh->flags & 0x80) != 0) {
                    shadeValue[0] = entPtr->shade & 0xFF;
                    shadeValue[0] = shadeValue[0] << 0x10 | 0x24000000 | shadeValue[0] << 8 | shadeValue[0];
                    if (ifritMesh->vertexShade != 0) {
                        Gfx_ShadePsxVertexColor((CVECTOR *)shadeValue, ifritMesh->vertexShade, (CVECTOR *)&primBuffer->shade);
                        primBuffer->primCode = 0x24;
                    } else {
                        primBuffer->shade = shadeValue[0];
                    }
                } else {
                    primBuffer->shade = shadeValue[0] << 0x10 | 0x24000000 | shadeValue[0] << 8 | shadeValue[0];
                }
                if ((ifritMesh->flags & 8) != 0) {
                    primBuffer->primCode |= 2;
                }
                Gfx_DrawPsxPrimitive(primBuffer);
            }
        }
        entPtr = (BattleFxIfritMeshStream *)((char *)entPtr + 0x10);
    }
    numPrims = entPtr->count;
    entPtr = (BattleFxIfritMeshStream *)((char *)entPtr + 4);
    linePrim = (BattleFxIfritMeshCursorPrim *)primBuffer;
    vertA = dataBase + entPtr->vertexA;
    vertB = dataBase + entPtr->vertexB;
    pointerC = dataBase + entPtr->vertexC;
    for (iPart = 0; iPart < numPrims; iPart++) {
        StoreDeferredDrawArgs((void *)vertA, (void *)vertB, (void *)pointerC);
        ApplyDeferredDrawArgs();
        vertA = dataBase + entPtr->ft4.nextVertex[0];
        vertB = dataBase + entPtr->ft4.nextVertex[1];
        pointerC = dataBase + entPtr->ft4.nextVertex[2];
        Gfx_PsxStoreClearFlag(&capability);
        if ((capability & 0x60000) == 0) {
            if ((ifritMesh->flags & 0x20) != 0) {
                status = 1;
            } else {
                Gfx_PsxStoreFrontFacing(&status);
            }
            if (status >= 0) {
                SetPendingResourceHandle((GfxPsxShortVertexSlot *)(dataBase + entPtr->vertexD));
                ApplyPendingResourceHandle();
                Gfx_ReadTransformOrderingDepth2(&bytes);
                linePrim->tag = 0x9000000;
                linePrim->uvClut = entPtr->ft4.uvClut;
                linePrim->uv1 = entPtr->ft4.uv1;
                linePrim->uv2 = entPtr->ft4.uv2;
                linePrim->uv3 = entPtr->ft4.uv3;
                linePrim->tpage = attribBits;
                if ((ifritMesh->flags & 0x80) != 0) {
                    shadeValue[0] = entPtr->ft4.shade & 0xFF;
                    shadeValue[0] = shadeValue[0] << 0x10 | 0x2C000000 | shadeValue[0] << 8 | shadeValue[0];
                    if (ifritMesh->vertexShade != 0) {
                        Gfx_ShadePsxVertexColor((CVECTOR *)shadeValue, ifritMesh->vertexShade, (CVECTOR *)&linePrim->shade);
                        linePrim->primCode = 0x2C;
                    } else {
                        linePrim->shade = shadeValue[0];
                    }
                } else {
                    shadeValue[0] = ifritMesh->vertexShade & 0xFF;
                    linePrim->shade = shadeValue[0] << 0x10 | 0x2C000000 | shadeValue[0] << 8 | shadeValue[0];
                }
                if ((ifritMesh->flags & 8) != 0) {
                    linePrim->primCode |= 2;
                }
                Gfx_DrawPsxPrimitive(linePrim);
            }
        }
        entPtr = (BattleFxIfritMeshStream *)((char *)entPtr + 0x14);
    }
    numPrims = entPtr->count;
    entPtr = (BattleFxIfritMeshStream *)((char *)entPtr + 4);
    polyE = (BattleFxPsxQuadPacket *)linePrim;
    vertA = dataBase + entPtr->vertexA;
    vertB = dataBase + entPtr->vertexB;
    pointerC = dataBase + entPtr->vertexC;
    for (iPart = 0; iPart < numPrims; iPart++) {
        StoreDeferredDrawArgs((void *)vertA, (void *)vertB, (void *)pointerC);
        ApplyDeferredDrawArgs();
        vertA = dataBase + entPtr->g3.nextVertex[0];
        vertB = dataBase + entPtr->g3.nextVertex[1];
        pointerC = dataBase + entPtr->g3.nextVertex[2];
        Gfx_PsxStoreClearFlag(&capability);
        if ((capability & 0x60000) == 0) {
            if ((ifritMesh->flags & 0x20) != 0) {
                status = 1;
            } else {
                Gfx_PsxStoreFrontFacing(&status);
            }
            if (status >= 0) {
                polyE->tag = 0x6000000;
                Gfx_ReadTransformOrderingDepth2(&bytes);
                if (ifritMesh->vertexShade != 0) {
                    Gfx_ShadePsxTriVertexColors((CVECTOR *)&entPtr->g3.color0, (CVECTOR *)&entPtr->g3.color1, (CVECTOR *)&entPtr->g3.color2, ifritMesh->vertexShade, (CVECTOR *)&polyE->primWord, (CVECTOR *)&polyE->color1, (CVECTOR *)&polyE->color2);
                } else {
                    polyE->primWord = entPtr->g3.color0;
                    polyE->color1 = entPtr->g3.color1;
                    polyE->color2 = entPtr->g3.color2;
                }
                if ((ifritMesh->flags & 8) != 0) {
                    polyE->primCode |= 2;
                }
                Gfx_DrawPsxPrimitive(polyE);
            }
        }
        entPtr = (BattleFxIfritMeshStream *)((char *)entPtr + 0x14);
    }
    numPrims = entPtr->count;
    entPtr = (BattleFxIfritMeshStream *)((char *)entPtr + 4);
    lastPrim = (BattleFxPsxQuadPacket *)polyE;
    vertA = dataBase + entPtr->vertexA;
    vertB = dataBase + entPtr->vertexB;
    pointerC = dataBase + entPtr->vertexC;
    for (iPart = 0; iPart < numPrims; iPart++) {
        StoreDeferredDrawArgs((void *)vertA, (void *)vertB, (void *)pointerC);
        ApplyDeferredDrawArgs();
        vertA = dataBase + entPtr->g4.nextVertex[0];
        vertB = dataBase + entPtr->g4.nextVertex[1];
        pointerC = dataBase + entPtr->g4.nextVertex[2];
        Gfx_PsxStoreClearFlag(&capability);
        if ((capability & 0x60000) == 0) {
            if ((ifritMesh->flags & 0x20) != 0) {
                status = 1;
            } else {
                Gfx_PsxStoreFrontFacing(&status);
            }
            if (status >= 0) {
                SetPendingResourceHandle((GfxPsxShortVertexSlot *)(dataBase + entPtr->vertexD));
                ApplyPendingResourceHandle();
                Gfx_ReadTransformOrderingDepth2(&bytes);
                lastPrim->tag = 0x8000000;
                if (ifritMesh->vertexShade != 0) {
                    Gfx_ShadePsxTriVertexColors((CVECTOR *)&entPtr->g4.color0, (CVECTOR *)&entPtr->g4.color1, (CVECTOR *)&entPtr->g4.color2, ifritMesh->vertexShade, (CVECTOR *)&lastPrim->primWord, (CVECTOR *)&lastPrim->color1, (CVECTOR *)&lastPrim->color2);
                    Gfx_ShadePsxVertexColor((CVECTOR *)&entPtr->g4.color3, ifritMesh->vertexShade, (CVECTOR *)&lastPrim->color3);
                } else {
                    lastPrim->primWord = entPtr->g4.color0;
                    lastPrim->color1 = entPtr->g4.color1;
                    lastPrim->color2 = entPtr->g4.color2;
                    lastPrim->color3 = entPtr->g4.color3;
                }
                if ((ifritMesh->flags & 8) != 0) {
                    lastPrim->primCode |= 2;
                }
                Gfx_DrawPsxPrimitive(lastPrim);
            }
        }
        entPtr = (BattleFxIfritMeshStream *)((char *)entPtr + 0x18);
    }
    return (int)lastPrim;
}

/*
 * Updates and renders expanding and fading fire model for Ifrit.
 */
// FUNCTION: FF7 0x00594c07
void __cdecl BattleFx_SummonIfritGrowFadeModelTask(void)
{
    int frameCount;
    BattleTaskSlot *task;
    void *matrix;

    task = BATTLE_CURRENT_TASK_SLOT;
    matrix = (void *)Gfx_GetPsxScratchpadPtr(0);
    (*(int *)&g_BattleSummonIfritModelColor2) = Gfx_ModelTableGetRenderObject(1, g_BattleSummonIfritLoadedRes);
    frameCount = task->frameCounter;
    if (frameCount < 10) {
        (*(short *)&g_BattleSummonIfritModelReq3) = (frameCount << 11) / 0xA + 0x2000;
        g_BattleSummonIfritModelScale2[0] = (*(short *)&g_BattleSummonIfritModelReq3);
        g_BattleSummonIfritScaleParam2 = frameCount * 0x3000 / 10;
        (((BattleFxModelDraw *)&g_BattleSummonIfritModelColor2)->fadeLevel) = 0;
    } else {
        frameCount -= 10;
        if (frameCount < 5) {
            (*(short *)&g_BattleSummonIfritModelReq3) = 0x2800;
            g_BattleSummonIfritModelScale2[0] = (*(short *)&g_BattleSummonIfritModelReq3);
            g_BattleSummonIfritScaleParam2 = 0x3000 /* 3.0 */;
            (((BattleFxModelDraw *)&g_BattleSummonIfritModelColor2)->fadeLevel) = (frameCount << 12) / 5;
        } else {
            task->ownerSlot = BATTLE_TASK_FREE;
            return;
        }
    }
    MultiplyMatrix(g_BattleSummonIfritRotMatrix, g_BattleSummonIfritModelScale2, matrix);
    MultiplyMatrix(&g_BattleCameraTransform, matrix, matrix);
    SetRotMatrix(matrix);
    SetTransMatrix(matrix);
    SetDrawColorRGB(0, 0, 0);
    g_BattleOverlayDrawListHead = BattleFx_SubmitModelDraw((BattleFxModelDraw *)&g_BattleSummonIfritModelColor2, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleOverlayDrawListHead);
    if (g_BattleIsPaused == 0) {
        (task->frameCounter)++;
    }
}

/*
 * Updates and renders counter-rotating twin flame models for Ifrit.
 */
// FUNCTION: FF7 0x00594d82
void __cdecl BattleFx_SummonIfritTwinRotatingModelTask(void)
{
    int stage;
    int turn;
    BattleFxVector3 *scaleA;
    BattleFxVector3 *scaleB;
    BattleFxLimitStardustRayQuadState *task;
    struct BattleFxExpandingModelTask *matrix;

    task = (BattleFxLimitStardustRayQuadState *)BATTLE_CURRENT_TASK_SLOT;
    (g_BattleSummonIfritModelReq3.rotatingModel) = Gfx_ModelTableGetRenderObject(2, g_BattleSummonIfritLoadedRes);
    matrix = (struct BattleFxExpandingModelTask *)Gfx_GetPsxScratchpadPtr(0);
    scaleA = (BattleFxVector3 *)((char *)matrix + 0x1E);
    scaleB = (BattleFxVector3 *)((int)scaleA + 0x10);
    stage = task->index;
    if (stage < 30) {
        scaleA->z = 0x1A00 /* 1.625 */;
        scaleA->y = 0x1A00 /* 1.625 */;
        scaleA->x = 0x1A00 /* 1.625 */;
        scaleB->z = 0x1C00 /* 1.75 */;
        scaleB->y = 0x1C00 /* 1.75 */;
        scaleB->x = 0x1C00 /* 1.75 */;
        (g_BattleSummonIfritModelReq3.rotateStep) = 0;
        turn = stage * -0x7D0 / 30 - 0x4B0;
    } else {
        stage -= 30;
        if (stage < 50) {
            scaleA->y = (stage * 0x5000 / 50 + 0x1000) * 0x1A00 /* 1.625 */ >> 12;
            scaleA->z = ((stage << 12) / 50 + 0x1000) * 0x1A00 /* 1.625 */ >> 12;
            scaleA->x = scaleA->z;
            scaleB->x = (stage * 0x5000 / 50 + 0x1000) * 0x1C00 /* 1.75 */ >> 12;
            scaleB->z = ((stage << 12) / 50 + 0x1000) * 0x1C00 /* 1.75 */ >> 12;
            scaleB->y = scaleB->z;
            (g_BattleSummonIfritModelReq3.rotateStep) = (stage << 12) / 50;
            turn = -0xC80;
        } else {
            task->ownerSlot = BATTLE_TASK_FREE;
            return;
        }
    }
    SetDrawColorRGB(0, 0, 0);
    (((BattleFxTimelineState *)&g_BattleSummonIfritTargetCentroid)->wheelAngle) = task->index << 6;
    RotMatrix((SVECTOR *)&g_BattleSummonIfritTargetCentroid, matrix);
    ScaleMatrixL(matrix, (VECTOR *)scaleA);
    matrix->angleX = 0;
    matrix->angleY = turn;
    matrix->angleZ = 0;
    MultiplyMatrix(&g_BattleSummonIfritViewMatrix, matrix, matrix);
    SetRotMatrix(matrix);
    SetTransMatrix(matrix);
    g_BattleOverlayDrawListHead = BattleFx_SubmitModelDraw((BattleFxModelDraw *)&g_BattleSummonIfritModelReq3.rotatingModel, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleOverlayDrawListHead);
    (((BattleFxTimelineState *)&g_BattleSummonIfritTargetCentroid)->wheelAngle) = task->index << 6;
    RotMatrix((SVECTOR *)&g_BattleSummonIfritTargetCentroid, matrix);
    ScaleMatrixL(matrix, (VECTOR *)scaleB);
    matrix->angleX = 0;
    matrix->angleY = turn;
    matrix->angleZ = 0;
    MultiplyMatrix(&g_BattleSummonIfritViewMatrix, matrix, matrix);
    SetRotMatrix(matrix);
    SetTransMatrix(matrix);
    g_BattleOverlayDrawListHead = BattleFx_SubmitModelDraw((BattleFxModelDraw *)&g_BattleSummonIfritModelReq3.rotatingModel, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleOverlayDrawListHead);
    if (g_BattleIsPaused == 0) {
        (task->index)++;
    }
}

/*
 * Renders mesh and emits point particles along bounding edges.
 */
// FUNCTION: FF7 0x00595092
void __cdecl BattleFx_SummonIfritDrawMeshSpawnParticlesTask(void)
{
    BattleFxPosition3s *pPos;
    int stage;
    BattleFxPhaseControllerTask *taskPtr;
    int screenZ;
    BattleFxIfritMeshParticleRecord *edgeRecordPtr;
    SVECTOR *resourceDef;
    int i;
    BattleFxIfritParticle *pNewSlot;
    char *baseMatrix;
    char *cameraMatrix;

    taskPtr = (BattleFxPhaseControllerTask *)BATTLE_CURRENT_TASK_SLOT;
    baseMatrix = (char *)Gfx_GetPsxScratchpadPtr(0);
    cameraMatrix = baseMatrix + 0x1E;
    edgeRecordPtr = (BattleFxIfritMeshParticleRecord *)(cameraMatrix + 0x1E);
    pPos = (BattleFxPosition3s *)((int)edgeRecordPtr + 8);
    stage = taskPtr->frameCount;
    if (stage < 20) {
        (g_BattleSummonIfritBasisMatrix.matrixM22) = -(stage * 5376 / 20 + 0x300);
        g_BattleSummonIfritBasisMatrix.transZ = stage * 30000 / 20 - 5000;
    } else {
        taskPtr->stage = BATTLE_TASK_FREE;
        return;
    }
    MultiplyMatrix(g_BattleSummonIfritRotMatrix, &g_BattleSummonIfritBasisMatrix, baseMatrix);
    MultiplyMatrix(&g_BattleCameraTransform, baseMatrix, cameraMatrix);
    SetRotMatrix(cameraMatrix);
    SetTransMatrix(cameraMatrix);
    RefreshGlobalTransformState();
    Gfx_SetPsxPrimQuadState(9, 4, (GfxPsxSpriteQuadState *)(Gfx_ModelTableGetSpriteObject(15, g_BattleSummonIfritLoadedRes)));
    Gfx_SetPsxPrimQuadState(9, 1, (GfxPsxSpriteQuadState *)(Gfx_ModelTableGetSpriteObject(16, g_BattleSummonIfritLoadedRes)));
    Gfx_SetPsxPrimQuadState(0xB, 4, (GfxPsxSpriteQuadState *)(Gfx_ModelTableGetSpriteObject(17, g_BattleSummonIfritLoadedRes)));
    Gfx_SetPsxPrimQuadState(0xB, 1, (GfxPsxSpriteQuadState *)(Gfx_ModelTableGetSpriteObject(18, g_BattleSummonIfritLoadedRes)));
    g_BattleOverlayDrawListHead = BattleFx_SummonIfritDrawPsxMesh((BattleFxIfritPsxMesh *)&g_BattleSummonIfritParticleConfig, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleOverlayDrawListHead);
    if (g_BattleIsPaused == 0) {
        if (taskPtr->frameCount % 2 == 0) {
            pNewSlot = (BattleFxIfritParticle *)BATTLE_NEW_TASK_SLOT(BattleFx_SummonIfritScaleFadeModelTask);
            pNewSlot->posX = (g_BattleSummonIfritBasisMatrix.posX);
            pNewSlot->posY = (g_BattleSummonIfritBasisMatrix.y.posY);
            pNewSlot->posZ = g_BattleSummonIfritBasisMatrix.transZ - 1000;
            pNewSlot->screenX = rand() % 256 + 768;
            pNewSlot->screenY = rand() % 512 + 1024;
        }
        SetRotMatrix(baseMatrix);
        SetTransMatrix(baseMatrix);
        for (i = 0; i < 15; i++) {
            pNewSlot = (BattleFxIfritParticle *)BATTLE_NEW_TASK_SLOT(BattleFx_SummonIfritPointParticleTask);
            resourceDef = (SVECTOR *)&g_BattleSummonIfritResourceDefs;
            resourceDef += rand() % 137;
            RotTransPoint(resourceDef, (int *)pPos, &screenZ);
            pNewSlot->posX = pPos->posX;
            pNewSlot->posY = pPos->posY;
            pNewSlot->posZ = pPos->posZ;
            edgeRecordPtr->halfExtentX = resourceDef->vx / 2;
            edgeRecordPtr->halfExtentY = resourceDef->vy / 2;
            edgeRecordPtr->jitterZ = rand() % 50;
            RotateSVectorByInstalledMatrix((void *)edgeRecordPtr, pPos);
            pNewSlot->screenX = pPos->posX;
            pNewSlot->screenY = pPos->posY;
            pNewSlot->velocityZ = pPos->posZ;
            pNewSlot->frameCounter = 15;
        }
        (taskPtr->frameCount)++;
    }
}

/*
 * Updates physics and lifecycle of an Ifrit fire spark particle.
 */
// FUNCTION: FF7 0x005953fd
void __cdecl BattleFx_SummonIfritPointParticleTask(void)
{
    struct {
        struct BattleFxIfritPointDotPrim *primitive;
        int depth;
        int data;
        int flags;
        struct BattleFxIfritPointDotSlot *slot;
        int projected;
    } frame; /* Stack frame layout: see FRAME UNION in lib/codegen.h. */
    frame.slot = (struct BattleFxIfritPointDotSlot *)BATTLE_CURRENT_TASK_SLOT;
    frame.data = Gfx_GetPsxScratchpadPtr(0);
    frame.primitive = (struct BattleFxIfritPointDotPrim *)Gfx_GetPsxPacketScratchPtr();
    SetRotMatrix(&g_BattleCameraTransform);
    SetTransMatrix(&g_BattleCameraTransform);
    frame.depth = ProjectPointHardware(&frame.slot->posX, &frame.primitive->x, &frame.projected, &frame.flags);
    if (frame.primitive->x < g_BattleViewportOriginX ||
        frame.primitive->x > g_BattleViewportMaxX ||
        frame.primitive->y < g_BattleViewportOriginY ||
        frame.primitive->y > (*(int *)&g_BattleViewportMaxY)) {
        frame.slot->ownerSlot = BATTLE_TASK_FREE;
        return;
    }
    if ((frame.flags & 0x60000) == 0) {
        /* Retail caller prototype (float, float) -> void preserved for /Od argument promotion on `Gfx_SetBlendFactorPair`. */
// PORT(arm): pass the float bit patterns as ints through the real prototype (hard-float ABI would use s0/s1).
        { float ndcZ = GetLastProjectedNdcZ(), ndcW = GetLastProjectedNdcW(); int zBits, wBits; memcpy(&zBits, &ndcZ, 4); memcpy(&wBits, &ndcW, 4); Gfx_SetBlendFactorPair(zBits, wBits); }
        frame.primitive->tag = frame.primitive->tag & 0xffffff | 0x03000000;
        frame.primitive->code = 0x60;
        frame.primitive->r = 0xff;
        frame.primitive->g = rand() & 0xff;
        frame.primitive->b = 0;
        frame.primitive->w = (short)g_BattleUiScale;
        frame.primitive->h = (short)g_BattleUiScale;
        Gfx_DrawPsxPrimitive(frame.primitive);
        g_BattleOverlayDrawListHead = (int)frame.primitive;
    }
    if (g_BattleIsPaused == 0) {
        frame.slot->posX += frame.slot->velocityX;
        frame.slot->posY += frame.slot->velocityY;
        frame.slot->posZ += frame.slot->velocityZ;
        frame.slot->velocityX = frame.slot->velocityX * 0xe00 /* 0.875 */ >> 12;
        frame.slot->velocityY = frame.slot->velocityY * 0xe00 /* 0.875 */ >> 12;
        frame.slot->velocityZ = frame.slot->velocityZ * 0xe00 /* 0.875 */ >> 12;
        --frame.slot->framesLeft;
        if (frame.slot->framesLeft == 0) {
            frame.slot->ownerSlot = BATTLE_TASK_FREE;
        }
    }
}

/*
 * Updates and renders scaled fading model for Ifrit.
 */
// FUNCTION: FF7 0x00595601
void __cdecl BattleFx_SummonIfritScaleFadeModelTask(void)
{
    int frameCount;
    BattleFxIfritScaleFade *task;
    void *matrix;

    task = (BattleFxIfritScaleFade *)BATTLE_CURRENT_TASK_SLOT;
    matrix = (void *)Gfx_GetPsxScratchpadPtr(0);
    (g_BattleSummonIfritModelReq3.scaleFadeModel) = Gfx_ModelTableGetRenderObject(3, g_BattleSummonIfritLoadedRes);
    frameCount = task->frame;
    if (frameCount < 5) {
        (g_BattleSummonIfritModelReq3.fadeStep) = 0;
    } else {
        frameCount -= 5;
        if (frameCount < 5) {
            (g_BattleSummonIfritModelReq3.fadeStep) = (frameCount << 12) / 5;
        } else {
            task->ownerSlot = BATTLE_TASK_FREE;
            return;
        }
    }
    g_BattleSummonIfritScaleParam3 = (task->targetA - 0x300) * task->frame / 10 + 0x300;
    g_BattleSummonIfritModelScale3[0] = g_BattleSummonIfritScaleParam3;
    (*(short *)&g_BattleSummonIfritSpriteDrawReq1) = (task->targetB - 0x300) * task->frame / 0xA + 0x300;
    (*(int *)((char *)&g_BattleSummonIfritSpriteDrawReq1 + 2)) = task->posX;
    (*(int *)((char *)&g_BattleSummonIfritSpriteDrawReq1 + 6)) = task->posY;
    (*(int *)((char *)&g_BattleSummonIfritSpriteDrawReq1 + 10)) = task->posZ;
    MultiplyMatrix(&g_BattleSummonIfritViewMatrix, (short *)&g_BattleSummonIfritModelScale3, matrix);
    SetRotMatrix(matrix);
    SetTransMatrix(matrix);
    SetDrawColorRGB(0, 0, 0);
    g_BattleOverlayDrawListHead = BattleFx_SubmitModelDraw((BattleFxModelDraw *)&g_BattleSummonIfritModelReq3.scaleFadeModel, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleOverlayDrawListHead);
    if (g_BattleIsPaused == 0) {
        (task->frame)++;
    }
}

/*
 * Spawns animated fire sprites around Ifrit impact point.
 */
// FUNCTION: FF7 0x00595791
void __cdecl BattleFx_SummonIfritSpawnAnimatedSpritesTask(void)
{
    BattleTaskSlot *taskPtr;
    int i;
    BattleFxSummonIfritAnimatedSprite *child;

    taskPtr = BATTLE_CURRENT_TASK_SLOT;
    if (g_BattleIsPaused != 0) {
        return;
    }
    for (i = 0; i < 3; i++) {
        child = (BattleFxSummonIfritAnimatedSprite *)BATTLE_NEW_TASK_SLOT(BattleFx_SummonIfritAnimatedSpriteTask);
        child->posX = rand() % 6000 - 3000;
        child->posY = rand() % 10000;
        child->sizeW = rand() % 4096 + 6144;
        child->sizeH = rand() % 4096 + 6144;
    }
    (taskPtr->frameCounter)++;
    if (taskPtr->frameCounter >= 6) {
        taskPtr->ownerSlot = BATTLE_TASK_FREE;
    }
}

/*
 * Updates and renders animated flame sprite for Ifrit.
 */
// FUNCTION: FF7 0x0059588c
void __cdecl BattleFx_SummonIfritAnimatedSpriteTask(void)
{
#pragma pack(push, 1)
    /* Locals by stack slot: see FRAME UNION in lib/codegen.h. */
    union {
        unsigned char storage[44];
        void *transform;
        struct { unsigned char pad_to_4[0x4]; int tableKeys[9]; };
        struct { unsigned char pad_to_28[0x28]; BattleFxIfritSpriteRecord *spriteRec; };
    } frame;
#pragma pack(pop)

    frame.spriteRec = (BattleFxIfritSpriteRecord *)BATTLE_CURRENT_TASK_SLOT;
    frame.tableKeys[0] = 4;
    frame.tableKeys[1] = 5;
    frame.tableKeys[2] = 6;
    frame.tableKeys[3] = 7;
    frame.tableKeys[4] = 8;
    frame.tableKeys[5] = 9;
    frame.tableKeys[6] = 0xA;
    frame.tableKeys[7] = 0xB;
    frame.tableKeys[8] = 0xC;
    frame.transform = (void *)Gfx_GetPsxScratchpadPtr(0);
    g_BattleSummonIfritTransformMatrix2.posX = frame.spriteRec->posX;
    g_BattleSummonIfritTransformMatrix2.posY = 0;
    g_BattleSummonIfritTransformMatrix2.posZ = frame.spriteRec->posZ;
    g_BattleSummonIfritTransformMatrix2.m02 = frame.spriteRec->sizeW;
    g_BattleSummonIfritTransformMatrix2.m00 = frame.spriteRec->sizeH;
    MultiplyMatrix(&g_BattleSummonIfritViewMatrix, &g_BattleSummonIfritTransformMatrix1[4], frame.transform);
    SetRotMatrix(frame.transform);
    SetTransMatrix(frame.transform);
    g_BattleSummonIfritTransformMatrix1[0] = Gfx_ModelTableGetLoadedRecord(frame.tableKeys[frame.spriteRec->frameIndex % 9], g_BattleSummonIfritLoadedRes);
    g_BattleSummonIfritTransformMatrix1[1] = Gfx_ModelTableGetSpriteObject(frame.tableKeys[frame.spriteRec->frameIndex % 9], g_BattleSummonIfritLoadedRes);
    g_BattleOverlayDrawListHead = BattleFx_SubmitSpriteDraw(&g_BattleSummonIfritTransformMatrix1, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleOverlayDrawListHead);
    if (g_BattleIsPaused == 0) {
        (frame.spriteRec->frameIndex)++;
        if (frame.spriteRec->frameIndex >= 9) {
            frame.spriteRec->ownerSlot = BATTLE_TASK_FREE;
        }
    }
}

/*
 * The heat-warp effect: on the first frame builds 42 horizontal strips over three captured screen
 * rectangles and requests their offscreen captures (g_BattleSummonIfritWarpSlot1..3); on later
 * frames shifts each strip sideways by a sine of its height, fades it and draws it.
 */
// FUNCTION: FF7 0x00595a05
void __cdecl BattleFx_SummonIfritScreenStripWarpTask(void)
{
    /* Original frame: three packed rectangles, seven scalar slots, one request.
       The four ternaries and the switch allocate the final five compiler slots. */
    struct {
        struct BattleFxIfritStripWarpReq *request;
        short third[4];
        short second[4];
        short first[4];
        char shade;
        char pad[3];
        int bottom;
        int top;
        int initIndex;
        int drawIndex;
        BattleTaskSlot *task;
        int frame;
    } local; /* Stack frame layout: see FRAME UNION in lib/codegen.h. */

#define STRIP_INIT(right)                                   \
    g_BattleSummonIfritStripCursor->tag = 0x09000000;          \
    g_BattleSummonIfritStripCursor->colorCode = 0x2e8080ff;    \
    g_BattleSummonIfritStripCursor->tpage = 0x10c;             \
    g_BattleSummonIfritStripCursor->u2 = 1;                    \
    g_BattleSummonIfritStripCursor->u0 = 1;                    \
    g_BattleSummonIfritStripCursor->u3 = right;                \
    g_BattleSummonIfritStripCursor->u1 = right
#define STRIP_Y(base)                                                                                  \
    g_BattleSummonIfritStripCursor->v3 = (unsigned char)local.bottom;                                     \
    g_BattleSummonIfritStripCursor->v2 = (unsigned char)local.bottom;                                     \
    g_BattleSummonIfritStripCursor->y1 = (local.top + base) * g_BattleUiScale + g_BattleViewportOriginY;    \
    g_BattleSummonIfritStripCursor->y0 = g_BattleSummonIfritStripCursor->y1;                                 \
    g_BattleSummonIfritStripCursor->y3 = (local.bottom + base) * g_BattleUiScale + g_BattleViewportOriginY; \
    g_BattleSummonIfritStripCursor->y2 = g_BattleSummonIfritStripCursor->y3;                                 \
    g_BattleSummonIfritStripCursor++
#define STRIP_REQUEST(rect, handle)          \
    local.request->kind = 0;                 \
    local.request->pageFillEnabled = 1;                 \
    local.request->renderKind = 12;                \
    local.request->blendMode = BLEND_NONE;                 \
    local.request->rectX = local.rect[0];    \
    local.request->rectY = local.rect[1];    \
    local.request->rectW = local.rect[2];    \
    local.request->rectH = local.rect[3];    \
    local.request->scaleX = g_BattleUiScale; \
    local.request->scaleY = g_BattleUiScale; \
    handle = local.request->slot
#define STRIP_DRAW(handle)                                                                                    \
    g_BattleSummonIfritStripCursor->x0 = g_BattleSummonIfritStripCursor->x0 * g_BattleUiScale + g_BattleViewportOriginX; \
    g_BattleSummonIfritStripCursor->x1 = g_BattleSummonIfritStripCursor->x1 * g_BattleUiScale + g_BattleViewportOriginX; \
    g_BattleSummonIfritStripCursor->x2 = g_BattleSummonIfritStripCursor->x2 * g_BattleUiScale + g_BattleViewportOriginX; \
    g_BattleSummonIfritStripCursor->x3 = g_BattleSummonIfritStripCursor->x3 * g_BattleUiScale + g_BattleViewportOriginX; \
    Gfx_SetPsxPrimQuadState(11, 4, (GfxPsxSpriteQuadState *)Battle3d_GetOffscreenRenderObject(handle)); \
    Gfx_SetPsxPrimQuadState(11, 1, (GfxPsxSpriteQuadState *)Battle3d_GetOffscreenRenderObject(handle)); \
    Gfx_SetBlendFactorPair(FLOAT_0_1_BITS, FLOAT_ONE_BITS); \
    Gfx_DrawPsxPrimitive(g_BattleSummonIfritStripCursor);                                                   \
    g_BattleSummonIfritStripCursor++

    local.task = BATTLE_CURRENT_TASK_SLOT;
    if (local.task->frameCounter == 0) {
        g_BattleSummonIfritStripCursor = (BattleFxIfritStripPacket *)&g_BattleSummonIfritStripPackets;
        for (local.initIndex = 0; local.initIndex < 21; local.initIndex++) {
            local.top = local.initIndex * 8;
            local.bottom = local.initIndex < 20 ? local.initIndex * 8 + 8 : 166;
            STRIP_INIT(254);
            g_BattleSummonIfritStripCursor->v1 = (unsigned char)local.top;
            g_BattleSummonIfritStripCursor->v0 = (unsigned char)local.top;
            STRIP_Y(0);
        }
        for (local.initIndex = 0; local.initIndex < 11; local.initIndex++) {
            local.top = local.initIndex * 8;
            local.bottom = local.initIndex * 8 + 8;
            STRIP_INIT(64);
            if (local.initIndex == 0) {
                g_BattleSummonIfritStripCursor->v1 = 1;
                g_BattleSummonIfritStripCursor->v0 = 1;
            } else {
                g_BattleSummonIfritStripCursor->v1 = (unsigned char)local.top;
                g_BattleSummonIfritStripCursor->v0 = (unsigned char)local.top;
            }
            STRIP_Y(0);
        }
        for (local.initIndex = 0; local.initIndex < 10; local.initIndex++) {
            local.top = local.initIndex * 8;
            local.bottom = local.initIndex < 9 ? local.initIndex * 8 + 8 : 78;
            STRIP_INIT(64);
            if (local.initIndex == 0) {
                g_BattleSummonIfritStripCursor->v1 = 1;
                g_BattleSummonIfritStripCursor->v0 = 1;
            } else {
                g_BattleSummonIfritStripCursor->v1 = (unsigned char)local.top;
                g_BattleSummonIfritStripCursor->v0 = (unsigned char)local.top;
            }
            STRIP_Y(88);
        }
        local.first[0] = 0;
        local.first[1] = 0;
        local.first[2] = 256;
        local.first[3] = 166;
        local.second[0] = 512;
        local.second[1] = 0;
        local.second[2] = 65;
        local.second[3] = 88;
        local.third[0] = 512;
        local.third[1] = 176;
        local.third[2] = 65;
        local.third[3] = 88;
        switch (g_BattleUiScalingMode) {
        case MAIN_GRAPHICS_MODE_320X240:
            local.second[0] = 256;
            local.third[0] = 256;
            local.third[1] = 88;
            break;
        case MAIN_GRAPHICS_MODE_320X240_CENTERED:
            local.first[0] = (short)g_BattleViewportOriginX;
            local.first[1] = (short)g_BattleViewportOriginY;
            local.second[0] = g_BattleViewportOriginX + 256;
            local.second[1] = (short)g_BattleViewportOriginY;
            local.third[0] = g_BattleViewportOriginX + 256;
            local.third[1] = g_BattleViewportOriginY + 88;
            break;
        default:
            local.first[0] = 0;
            local.first[1] = 0;
            local.second[0] = 512;
            local.second[1] = 0;
            local.third[0] = 512;
            local.third[1] = 176;
        }
        if (g_pBattle3dScene) {
            local.request = (struct BattleFxIfritStripWarpReq *)Battle3d_AcquireOffscreenRequest();
            if (local.request) {
                if (g_BattleModeTransition == 0)
                    local.request->pageFillMode = 0;
                STRIP_REQUEST(first, g_BattleSummonIfritWarpSlot1);
            }
            local.request = (struct BattleFxIfritStripWarpReq *)Battle3d_AcquireOffscreenRequest();
            if (local.request) {
                local.request->pageFillMode = 0;
                STRIP_REQUEST(second, g_BattleSummonIfritWarpSlot2);
            }
            local.request = (struct BattleFxIfritStripWarpReq *)Battle3d_AcquireOffscreenRequest();
            if (local.request) {
                local.request->pageFillMode = 0;
                local.request->kind = 0;
                local.request->pageFillEnabled = 1;
                local.request->renderKind = 12;
                local.request->blendMode = BLEND_ADDITIVE;
                local.request->blendMode = BLEND_NONE;
                local.request->rectX = local.third[0];
                local.request->rectY = local.third[1];
                local.request->rectW = local.third[2];
                local.request->rectH = local.third[3];
                local.request->scaleX = g_BattleUiScale;
                local.request->scaleY = g_BattleUiScale;
                g_BattleSummonIfritWarpSlot3 = local.request->slot;
            }
        }
    }
    local.frame = local.task->frameCounter;
    if (local.frame < 5)
        local.shade = local.frame * 127 / 5 + 128;
    else if ((local.frame -= 5) < 5)
        local.shade = local.frame * -127 / 5 + 255;
    else {
        local.task->ownerSlot = BATTLE_TASK_FREE;
        return;
    }
    if (local.task->frameCounter) {
        BattleFx_FlashScreenWhite(local.shade - 128, 0, 0);
        g_BattleSummonIfritStripCursor = (BattleFxIfritStripPacket *)&g_BattleSummonIfritStripPackets;
        for (local.drawIndex = 0; local.drawIndex < 21; local.drawIndex++) {
            local.top = local.drawIndex * 8;
            local.bottom = local.drawIndex < 20 ? local.drawIndex * 8 + 8 : 166;
            g_BattleSummonIfritStripCursor->r = local.shade;
            g_BattleSummonIfritStripCursor->x0 = (SinFixed((local.top + local.task->frameCounter * 8) * 64) + 512) >> 10;
            g_BattleSummonIfritStripCursor->x1 = g_BattleSummonIfritStripCursor->x0 + 255;
            g_BattleSummonIfritStripCursor->x2 = (SinFixed((local.bottom + local.task->frameCounter * 8) * 64) + 512) >> 10;
            g_BattleSummonIfritStripCursor->x3 = g_BattleSummonIfritStripCursor->x2 + 255;
            STRIP_DRAW(g_BattleSummonIfritWarpSlot1);
        }
        for (local.drawIndex = 0; local.drawIndex < 11; local.drawIndex++) {
            local.top = local.drawIndex * 8;
            local.bottom = local.drawIndex * 8 + 8;
            g_BattleSummonIfritStripCursor->r = local.shade;
            g_BattleSummonIfritStripCursor->x0 = ((SinFixed((local.top + local.task->frameCounter * 8) * 64) + 512) >> 10) + 255;
            g_BattleSummonIfritStripCursor->x1 = g_BattleSummonIfritStripCursor->x0 + 65;
            g_BattleSummonIfritStripCursor->x2 = ((SinFixed((local.bottom + local.task->frameCounter * 8) * 64) + 512) >> 10) + 255;
            g_BattleSummonIfritStripCursor->x3 = g_BattleSummonIfritStripCursor->x2 + 65;
            STRIP_DRAW(g_BattleSummonIfritWarpSlot2);
        }
        for (local.drawIndex = 0; local.drawIndex < 10; local.drawIndex++) {
            local.top = local.drawIndex * 8 + 88;
            local.bottom = local.drawIndex < 9 ? local.drawIndex * 8 + 96 : 166;
            g_BattleSummonIfritStripCursor->r = local.shade;
            g_BattleSummonIfritStripCursor->x0 = ((SinFixed((local.top + local.task->frameCounter * 8) * 64) + 512) >> 10) + 255;
            g_BattleSummonIfritStripCursor->x1 = g_BattleSummonIfritStripCursor->x0 + 65;
            g_BattleSummonIfritStripCursor->x2 = ((SinFixed((local.bottom + local.task->frameCounter * 8) * 64) + 512) >> 10) + 255;
            g_BattleSummonIfritStripCursor->x3 = g_BattleSummonIfritStripCursor->x2 + 65;
            STRIP_DRAW(g_BattleSummonIfritWarpSlot3);
        }
    }
    if (!g_BattleIsPaused)
        local.task->frameCounter++;
#undef STRIP_INIT
#undef STRIP_Y
#undef STRIP_REQUEST
#undef STRIP_DRAW
}

/*
 * Animates summon actor world movement and leap trajectory for Ifrit.
 */
// FUNCTION: FF7 0x00596702
void __cdecl BattleFx_SummonIfritMoveSummonActorTask(void)
{
    int frameCount;
    BattleTaskSlot *task;

    task = BATTLE_CURRENT_TASK_SLOT;
    if ((g_BattleSummonIfritMoveReady & 1) == 0) {
        g_BattleSummonIfritMoveReady |= 1;
        g_BattleSummonIfritActorPosScratch = (BattleFxPosition3s *)Gfx_GetPsxScratchpadPtr(0);
    }
    if (g_BattleIsPaused != 0) {
        return;
    }
    frameCount = task->frameCounter;
    if (frameCount < 30) {
        g_BattleSummonIfritModelPosition[1] = frameCount * -0x7D0 / 30;
    } else {
        frameCount -= 30;
        if (frameCount < 100) { /* empty first arm: lib/codegen.h */
        } else {
            frameCount -= 100;
            if (frameCount < 15) {
                g_BattleSummonIfritModelPosition[0] = g_BattleSummonIfritModelPosition[0];
                g_BattleSummonIfritModelPosition[1] += -0xA;
                g_BattleSummonIfritModelPosition[2] += 0xFFEC;
            } else {
                frameCount -= 15;
                if (frameCount < 3) {
                    g_BattleSummonIfritModelPosition[0] = g_BattleSummonIfritModelPosition[0];
                    g_BattleSummonIfritModelPosition[1] += 0x3E8;
                    g_BattleSummonIfritModelPosition[2] += 0x7D0;
                } else {
                    frameCount -= 3;
                    if (frameCount < 20) {
                        g_BattleSummonIfritModelPosition[0] = 0;
                        g_BattleSummonIfritModelPosition[1] = 0x1F4;
                        g_BattleSummonIfritModelPosition[2] = frameCount * 30000 / 20 - 0x1388;
                    } else {
                        task->ownerSlot = BATTLE_TASK_FREE;
                        return;
                    }
                }
            }
        }
    }
    SetRotMatrix((PsxMatrix *)g_BattleSummonIfritRotMatrix);
    SetTransMatrix(g_BattleSummonIfritRotMatrix);
    RotTransPoint(&g_BattleSummonIfritModelPosition[0], (int *)g_BattleSummonIfritActorPosScratch, (char *)g_BattleSummonIfritActorPosScratch + 0x10);
    g_BattleActorRecords[3].posX = g_BattleSummonIfritActorPosScratch->posX;
    g_BattleActorRecords[3].posY = g_BattleSummonIfritActorPosScratch->posY;
    g_BattleActorRecords[3].posZ = g_BattleSummonIfritActorPosScratch->posZ;
    (task->frameCounter)++;
}

/*
 * Updates and renders spinning flame mesh for Ifrit.
 */
// FUNCTION: FF7 0x005968e3
void __cdecl BattleFx_SummonIfritSpinningMeshTask(void)
{
    int frameCount;
    BattleTaskSlot *task;
    int bytes;

    task = BATTLE_CURRENT_TASK_SLOT;
    if ((g_BattleSummonIfritSpinReady & 1) == 0) {
        g_BattleSummonIfritSpinReady |= 1;
        g_BattleSummonIfritSpinMatrix = (void *)Gfx_GetPsxScratchpadPtr(0);
    }
    bytes = ((task->frameCounter & 1) != 0 ? 0xFFFFF800 : 0) + 0x800;
    frameCount = task->frameCounter;
    if (frameCount < 15) {
        bytes = (bytes - 0x1000) * frameCount / 15 + 0x1000;
        if (g_BattleIsPaused == 0) {
            g_BattleSummonIfritMeshState.transX = g_BattleSummonIfritMeshState.transX;
            g_BattleSummonIfritMeshState.transY -= 10;
            g_BattleSummonIfritMeshState.transZ -= 20;
        }
    } else {
        frameCount -= 15;
        if (frameCount < 3) {
            bytes = 0;
            if (g_BattleIsPaused == 0) {
                g_BattleSummonIfritMeshState.transX = g_BattleSummonIfritMeshState.transX;
                g_BattleSummonIfritMeshState.transY += 1000;
                g_BattleSummonIfritMeshState.transZ += 2000;
            }
        } else {
            task->ownerSlot = BATTLE_TASK_FREE;
            return;
        }
    }
    RotMatrix((SVECTOR *)&g_BattleSummonIfritSpinAngles, (PsxMatrix *)&g_BattleSummonIfritMeshState);
    ScaleMatrix(&g_BattleSummonIfritMeshState, &g_BattleSummonIfritSpinScaleX);
    MultiplyMatrix(&g_BattleSummonIfritViewMatrix, &g_BattleSummonIfritMeshState, g_BattleSummonIfritSpinMatrix);
    SetRotMatrix(g_BattleSummonIfritSpinMatrix);
    SetTransMatrix(g_BattleSummonIfritSpinMatrix);
    SetDrawColorRGB(0, 0, 0);
    (*(short *)((char *)&g_BattleSummonIfritRotAngles1 + 10)) = bytes;
    RefreshGlobalTransformState();
    Gfx_SetPsxPrimQuadState(9, 4, (GfxPsxSpriteQuadState *)(Gfx_ModelTableGetSpriteObject(15, g_BattleSummonIfritLoadedRes)));
    Gfx_SetPsxPrimQuadState(9, 1, (GfxPsxSpriteQuadState *)(Gfx_ModelTableGetSpriteObject(16, g_BattleSummonIfritLoadedRes)));
    Gfx_SetPsxPrimQuadState(0xB, 4, (GfxPsxSpriteQuadState *)(Gfx_ModelTableGetSpriteObject(17, g_BattleSummonIfritLoadedRes)));
    Gfx_SetPsxPrimQuadState(0xB, 1, (GfxPsxSpriteQuadState *)(Gfx_ModelTableGetSpriteObject(18, g_BattleSummonIfritLoadedRes)));
    g_BattleOverlayDrawListHead = BattleFx_SummonIfritDrawPsxMesh((BattleFxIfritPsxMesh *)&g_BattleSummonIfritRotAngles1, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleOverlayDrawListHead);
    if (g_BattleIsPaused == 0) {
        (task->frameCounter)++;
        g_BattleSummonIfritSpinAngles.angleZ += (short)(task->frameCounter * 0x30 / 18 + 0x10);
        g_BattleSummonIfritSpinScaleZ = task->frameCounter * 0x700 / 15 + 0x100;
    }
}

/*
 * Updates and renders pulsing fade model for Ifrit.
 */
// FUNCTION: FF7 0x00596b7e
void __cdecl BattleFx_SummonIfritPulsingFadeModelTask(void)
{
    int frameCount;
    BattleFxIfritPulseState *task;
    int pulsePhase;

    task = (BattleFxIfritPulseState *)BATTLE_CURRENT_TASK_SLOT;
    if ((g_BattleSummonIfritPulseReady & 1) == 0) {
        g_BattleSummonIfritPulseReady |= 1;
        g_BattleSummonIfritPulseMatrix = (BattleFxIfritPulseMatrix *)Gfx_GetPsxScratchpadPtr(0);
    }
    (*(int *)&g_BattleSummonIfritSpriteDrawReq2) = Gfx_ModelTableGetRenderObject(13, g_BattleSummonIfritLoadedRes);
    frameCount = task->frame;
    if (frameCount < 10) {
        (((BattleFxModelDraw *)&g_BattleSummonIfritSpriteDrawReq2)->fadeLevel) = frameCount * -0x1000 / 0xA + 0x1000;
    } else {
        frameCount -= 10;
        if (frameCount < 10) {
            (((BattleFxModelDraw *)&g_BattleSummonIfritSpriteDrawReq2)->fadeLevel) = (frameCount << 12) / 0xA;
        } else {
            task->ownerSlot = BATTLE_TASK_FREE;
            return;
        }
    }
    pulsePhase = (task->frame << 12) / 20;
    g_BattleSummonIfritPulseMatrix->scaleZ = task->amplitude * ((SinFixed(pulsePhase / 4) * 0x3000 /* 3.0 */ >> 12) + 0x1000) >> 12;
    g_BattleSummonIfritPulseMatrix->scaleX = g_BattleSummonIfritPulseMatrix->scaleZ;
    g_BattleSummonIfritPulseMatrix->scaleY = task->amplitude;
    RotMatrix((SVECTOR *)&task->angleX, (PsxMatrix *)g_BattleSummonIfritPulseMatrix);
    g_BattleSummonIfritPulseMatrix->transX = task->posX;
    g_BattleSummonIfritPulseMatrix->transY = task->posY;
    g_BattleSummonIfritPulseMatrix->transZ = task->posZ;
    ScaleMatrix(g_BattleSummonIfritPulseMatrix, &g_BattleSummonIfritPulseMatrix->scaleX);
    MultiplyMatrix(&g_BattleSummonIfritViewMatrix, g_BattleSummonIfritPulseMatrix, g_BattleSummonIfritPulseMatrix);
    SetRotMatrix(g_BattleSummonIfritPulseMatrix);
    SetTransMatrix(g_BattleSummonIfritPulseMatrix);
    SetDrawColorRGB(0, 0, 0);
    g_BattleOverlayDrawListHead = BattleFx_SubmitModelDraw((BattleFxModelDraw *)&g_BattleSummonIfritSpriteDrawReq2, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleOverlayDrawListHead);
    if (g_BattleIsPaused == 0) {
        (task->frame)++;
        task->phase += 0x80;
    }
}

/*
 * Updates and renders billboard flame sprite for Ifrit.
 */
// FUNCTION: FF7 0x00596da5
void __cdecl BattleFx_SummonIfritBillboardSpriteTask(void)
{
    BattleFxBillboardSpriteSlot *task;

    task = (BattleFxBillboardSpriteSlot *)BATTLE_CURRENT_TASK_SLOT;
    if ((g_BattleSummonIfritBillboardReady & 1) == 0) {
        g_BattleSummonIfritBillboardReady |= 1;
        g_BattleSummonIfritBillboardStep = (struct BattleFxIfritShakeAmplitude *)Gfx_GetPsxScratchpadPtr(0);
    }
    (*(int *)&g_BattleSummonIfritSpriteDrawReq3) = Gfx_ModelTableGetLoadedRecord(14, g_BattleSummonIfritLoadedRes);
    (((BattleFxWeapon4BoneReq *)&g_BattleSummonIfritSpriteDrawReq3)->drawObj) = Gfx_ModelTableGetSpriteObject(14, g_BattleSummonIfritLoadedRes);
    BattleFx_InstallBillboardMatrix(&task->posX, (short)task->scale, 0);
    (((BattleFxWeapon4BoneReq *)&g_BattleSummonIfritSpriteDrawReq3)->frame) = task->frame;
    g_BattleOverlayDrawListHead = BattleFx_SubmitSpriteDraw(&g_BattleSummonIfritSpriteDrawReq3, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleOverlayDrawListHead);
    if (g_BattleIsPaused == 0) {
        (task->frame)++;
        if (task->frame >= 16) {
            task->ownerSlot = BATTLE_TASK_FREE;
        } else {
            TransformVectorToInt16((PsxMatrix *)g_BattleSummonIfritRotMatrix, (SVECTOR *)&task->velocityX, &g_BattleSummonIfritBillboardStep->amplitudeX);
            task->posX -= g_BattleSummonIfritBillboardStep->amplitudeX;
            task->posY += g_BattleSummonIfritBillboardStep->amplitudeY;
            task->posZ -= g_BattleSummonIfritBillboardStep->amplitudeZ;
            task->velocityX = task->velocityX * 0xF00 /* 0.9375 */ >> 12;
            task->velocityY = task->velocityY * 0xF00 /* 0.9375 */ >> 12;
            task->velocityZ = (task->velocityZ * 0xF00 /* 0.9375 */ >> 12) + 5;
        }
    }
}
} /* extern "C" */
