// src/ff7/src/battle/battle_fx_magic_ice3_multi.cpp
/* Magic Effect [32 multi-target]: Ice3 Multi-Target (Japanese: ブリザガ Blizzaga, dev tag: "MAGIC/BRIZAG2" / Brizag2) */
// Original: unknown (no retail __FILE__ path names this TU)
// Contents: Second Brizag magic effect: builds debris from model topology, then draws and animates
//   the shattering mesh and debris, converging models, directed sprites and a spiral ribbon.
/* C++ TU (retail .cpp); extern "C" keeps C symbol linkage. */
#include "lib/enums/sound.h"
#include "ff7/types/battle.h"
#include "lib/types/graphics.h"
#include "lib/codegen.h"
#include "ff7/types/battle_magic.h"
#include "ff7/battle_tasks.h"
#include "lib/types/polygon.h"
#include "ff7/camera_script.h"
#include <stdlib.h>
#include <string.h>
#include "ff7/api/battle.h"
#include "ff7/api/menu.h"
#include "lib/api/sound.h"
#include "lib/api/graphics.h"
extern "C" {

#pragma intrinsic(memset)

// clang-format off
// GLOBAL: FF7 0x007fce88
unsigned char g_BattleMagicIce3MultiMesh1[5156] EXE_DATA;
// GLOBAL: FF7 0x007fe2b0
unsigned char g_BattleMagicIce3MultiMesh2[5084] EXE_DATA;
// GLOBAL: FF7 0x007ff690
unsigned int g_BattleMagicIce3MultiResourceDef[40] EXE_DATA = {0, (unsigned int)"ice.TIM", 0x00000000, 0x00000000, 0x00000000, 0, (unsigned int)"ice.TIM", 0x00000000, 0x00000000, 0x00000000, 0, (unsigned int)"brizag1.TIM", 0x00000000, 0x00000000, 0x00000000, 0, (unsigned int)"brizag2.TIM", 0x00000000, 0x00000000, 0x00000000, 0, (unsigned int)"smoke_1.TIM", (unsigned int)"smoke1.SPT", 0x00000000, 0x00000000, 0, (unsigned int)"smoke_2.TIM", (unsigned int)"smoke2.SPT", 0x00000000, 0x00000000, 0, (unsigned int)"brizag_1.RSD", 0x00000000, 0x00000000, 0x00000000, 0, (unsigned int)"SONIC.RSD", 0x00000000, 0x00000000, 0x00000000};
// GLOBAL: FF7 0x007ff730
int g_BattleMagicIce3MultiVertexColorLut[32] EXE_DATA;
// GLOBAL: FF7 0x007ff7b0
BattleMagicIce3MultiRibbonSpawn g_BattleMagicIce3MultiRibbonSpawnTable[18] EXE_DATA;
// GLOBAL: FF7 0x007ff9f0
unsigned char g_BattleMagicIce3MultiSpriteQuadDrawReqBase[8] EXE_DATA;
// GLOBAL: FF7 0x007ff9f8
unsigned char g_BattleMagicIce3MultiSpriteQuadDrawReqColors[8] EXE_DATA;
// GLOBAL: FF7 0x007ffa00
unsigned char g_BattleMagicIce3MultiSpriteQuadDrawReqTail[144] EXE_DATA;
// GLOBAL: FF7 0x007ffa90
int g_BattleMagicIce3MultiSpriteQuadDrawIndexTable[30] EXE_DATA;
// The up vector (-Y, 1.0 in 4.12) the directed sprites measure their direction from.
// GLOBAL: FF7 0x007ffb08
VECTOR g_BattleMagicIce3MultiUpVector EXE_DATA;
// GLOBAL: FF7 0x007ffb18
int g_BattleMagicIce3MultiResIdx1 = 2;
// GLOBAL: FF7 0x007ffb1c
int g_BattleMagicIce3MultiResIdx2 = 3;
// GLOBAL: FF7 0x007ffb20
unsigned char g_rawData_007ffb20[16] EXE_DATA;
// GLOBAL: FF7 0x007ffb30
BattleFxSpriteRequest g_BattleMagicIce3MultiSpriteDrawRequest EXE_DATA;
// GLOBAL: FF7 0x007ffb40
unsigned char g_rawData_007ffb40[16] EXE_DATA;
// GLOBAL: FF7 0x007ffb50
short g_BattleMagicIce3MultiConvergingXBase[6] EXE_DATA;
// GLOBAL: FF7 0x007ffb60
short g_BattleMagicIce3MultiConvergingYBase[6] EXE_DATA;
// GLOBAL: FF7 0x007ffb70
short g_BattleMagicIce3MultiConvergingStageIndex[7] EXE_DATA;
// GLOBAL: FF7 0x007ffb80
short g_BattleMagicIce3MultiConvergingStepTable[6] EXE_DATA;
// GLOBAL: FF7 0x007ffb90
short g_BattleMagicIce3MultiConvergingXOffset[6] EXE_DATA;
// GLOBAL: FF7 0x007ffba0
short g_BattleMagicIce3MultiConvergingYOffset[6] EXE_DATA;
// clang-format on

#pragma intrinsic(memcpy)
#pragma function(memcpy)

// clang-format off
// GLOBAL: FF7 0x00aafad0
int *g_BattleMagicIce3MultiDrawListTaskSlot = 0;
unsigned char g_bssPad_00aafad4[4] = {0};
// GLOBAL: FF7 0x00aafad8
int g_BattleMagicIce3MultiDebrisRecord1 = 0;
unsigned char g_bssPad_00aafadc[4] = {0};
unsigned char g_bssPad_00aafae0[10232] = {0};
// GLOBAL: FF7 0x00ab22d8
int g_BattleMagicIce3MultiInitDoneFlag = 0;
unsigned char g_bssPad_00ab22dc[4] = {0};
unsigned char g_bssPad_00ab22e0[3552] = {0};
// GLOBAL: FF7 0x00ab30c0
int g_BattleMagicIce3MultiDebrisRecord2 = 0;
unsigned char g_bssPad_00ab30c4[4] = {0};
unsigned char g_bssPad_00ab30c8[7672] = {0};
// GLOBAL: FF7 0x00ab4ec0
int g_BattleMagicIce3MultiDrawBufferA = 0;
unsigned char g_bssPad_00ab4ec4[4] = {0};
unsigned char g_bssPad_00ab4ec8[34808] = {0};
// GLOBAL: FF7 0x00abd6c0
int g_BattleMagicIce3MultiDrawBufferB = 0;
unsigned char g_bssPad_00abd6c4[4] = {0};
unsigned char g_bssPad_00abd6c8[34808] = {0};
// GLOBAL: FF7 0x00ac5ec0
int g_BattleMagicIce3MultiDrawBufferCurrent = 0;
// GLOBAL: FF7 0x00ac5ec4
int g_BattleMagicIce3MultiTargetMask = 0;
// GLOBAL: FF7 0x00ac5ec8
BattleMagicBrizag2CentroidPos g_BattleMagicIce3MultiCentroidPos = {0};
// GLOBAL: FF7 0x00ac5ed0
struct GfxTableCursor *g_BattleMagicIce3MultiLoadedResTable = 0;
unsigned char g_bssPad_00ac5ed4[4] = {0};
// clang-format on

// When the scene pointer is nonzero and g_BattleMagicIce3MultiLoadedResTable is zero, initializes a
// local resource record with default duration, clears its first field and builds the magic/brizag2
// path into its field eight. Calls Gfx_LoadModelTableIfAbsent with type eight, descriptor
// g_BattleMagicIce3MultiResourceDef, the local record, cache g_BattleMagicIce3MultiLoadedResTable and
// scene field 0x4C. Otherwise does nothing. Resource helpers determine allocation and failure
// behavior.
// FUNCTION: FF7 0x0049b040
void __cdecl BattleFx_MagicLoadResIce3Multi(void)
{
    GfxModelTableBank *context;
    GfxResourceRequest requestRecord;
    int resultType;
    char pathState[200];
    GfxResourceRequest *request;
    int descriptor;

    if (g_pBattle3dScene != 0 && g_BattleMagicIce3MultiLoadedResTable == 0) {
        resultType = 8;
        descriptor = (int)&g_BattleMagicIce3MultiResourceDef;
        context = (GfxModelTableBank *)(g_pBattle3dScene->modelTableBank);
        request = &requestRecord;
        Gfx_InitResourceRequest(request);
        request->groupTag = 0;
        // STRING: FF7 0x007ffc20
        request->resourcePath = BattleFx_BuildResourcePath("magic/brizag2", pathState);
        Gfx_LoadModelTableIfAbsent(resultType, descriptor, request, &g_BattleMagicIce3MultiLoadedResTable, context);
    }
}

// Calls BattleFx_MagicLoadResIce3Multi, then BattleFx_MagicBeginIce3Multi with both arguments.
// FUNCTION: FF7 0x0049b0d0
void __cdecl BattleFx_MagicLoadAndBeginIce3Multi(int targetMask, int actorIdx)
{
    BattleFx_MagicLoadResIce3Multi();
    BattleFx_MagicBeginIce3Multi(targetMask, actorIdx);
}

// Stores the allocated BattleFx_MagicIce3MultiSelectDrawListBufferTask slot address in g_BattleMagicIce3MultiDrawListTaskSlot, allocates a slot for
// BattleFx_MagicIce3MultiSetupTask, stores targetMask in g_BattleMagicIce3MultiTargetMask, and clears g_BattleMagicIce3MultiInitDoneFlag.
// FUNCTION: FF7 0x0049b0ea
void __cdecl BattleFx_MagicBeginIce3Multi(int targetMask, int actorIdx)
{
    g_BattleMagicIce3MultiDrawListTaskSlot = (int *)BATTLE_NEW_TASK_SLOT(BattleFx_MagicIce3MultiSelectDrawListBufferTask);
    Battle_AllocateResourceSlot(BattleFx_MagicIce3MultiSetupTask);
    g_BattleMagicIce3MultiTargetMask = targetMask;
    g_BattleMagicIce3MultiInitDoneFlag = 0;
}

// Sets g_BattleMagicIce3MultiDrawBufferCurrent to the address of g_BattleMagicIce3MultiDrawBufferA when g_BattleDrawFrameParity is zero and to g_BattleMagicIce3MultiDrawBufferB
// otherwise, then, if g_BattleSecondaryTaskActiveCount is 1 or less, stores -1 through the pointer g_BattleMagicIce3MultiDrawListTaskSlot.
// FUNCTION: FF7 0x0049b12c
void __cdecl BattleFx_MagicIce3MultiSelectDrawListBufferTask(void)
{
    int val;

    if (g_BattleDrawFrameParity == 0) {
        val = (int)&g_BattleMagicIce3MultiDrawBufferA;
    } else {
        val = (int)&g_BattleMagicIce3MultiDrawBufferB;
    }
    g_BattleMagicIce3MultiDrawBufferCurrent = val;
    if (g_BattleSecondaryTaskActiveCount <= 1) {
        *g_BattleMagicIce3MultiDrawListTaskSlot = 0xFFFFFFFF;
    }
}

// Retires the current slot, allocates BattleFx_MagicIce3MultiTimelineTask with the g_BattleMagicIce3MultiTargetMask actor-mask centroid,
// overrides Y with -1536 and effectScale with 0x900, copies eight position bytes to g_BattleMagicIce3MultiCentroidPos,
// and dispatches opcode 0x29 with entity pan and sound 0xA3.
// FUNCTION: FF7 0x0049b16d
void __cdecl BattleFx_MagicIce3MultiSetupTask(void)
{
    BattleMagicIce3MultiSlot *task;

    task = (BattleMagicIce3MultiSlot *)BATTLE_CURRENT_TASK_SLOT;
    task->ownerSlot = BATTLE_TASK_FREE;
    task = (BattleMagicIce3MultiSlot *)BATTLE_NEW_TASK_SLOT(BattleFx_MagicIce3MultiTimelineTask);
    Battle_GetActorMaskCentroid(g_BattleMagicIce3MultiTargetMask, (short *)&task->pos);
    task->posY = 0xFA00;
    task->effectScale = 0x900 /* 0.5625 */;
    g_BattleMagicIce3MultiCentroidPos.pair = task->pos;
    Battle_DispatchSfxOpcodeDirect(SOUND_SFX_PLAY_CH2, Battle_ComputePanForEntity(g_BattleMagicIce3MultiTargetMask), 0xA3);
}

// Returns while paused. First four counts scan eighteen thirty-two-byte table records and schedule
// BattleFx_MagicIce3MultiSpiralRibbonTask for matching start counts, copying seven data words. At
// count twenty schedules BattleFx_MagicIce3MultiSpawnConvergingModelsTask with copied eight-byte
// position, saved elapsed and stageIndex zero; at eighteen schedules
// BattleFx_MagicIce3MultiShatterModelTask with ground Y, timer zero, rate saved value shifted
// twelve divided successively by 0x226/eighteen and dispatches sound 0x1DF using
// Battle_ComputePanForEntity(g_BattleMagicIce3MultiTargetMask). At 28 schedules
// BattleFx_MagicIce3MultiFadingSpriteLineTask and calls BattleFx_MagicIce3MultiBuildDebrisFromMesh
// twice through scratch with separate mesh/output pointers and Y parameters 900/300. At 52
// schedules BattleFx_MagicIce3MultiShatterOffsetModelTask with Y minus 350, saved scale divided by
// 1100 and fields -6000/3000; at 54 schedules BattleFx_MagicIce3MultiExpandingGroundModelTask with
// ground Y and saved scale divided by 1200 then three; at 53 schedules
// BattleFx_MagicIce3MultiSpawnDirectedSpritesTask with saved scale. All copy eight position bytes
// before overrides. Sets unsigned screen ramp to count times 204 below ten while clearing RGB,
// holds 2048 until sixty, then subtracts elapsed times 204. At 62 allocates typed records for
// selected ten actor bits; at seventy and later forces ramp zero and retires. Writes ramp and
// increments count even after retirement.
// FUNCTION: FF7 0x0049b206
void __cdecl BattleFx_MagicIce3MultiTimelineTask(void)
{
    unsigned short level;
    BattleFxIce3MultiSpiralRibbon *ribbonPtr;
    BattleFxIce3MultiDebris *debris;
    int actorIdx;
    BattleFxIce3MultiSlot *pChild;
    BattleFxIce3MultiTimelineSlot *task;

    if (g_BattleIsPaused != 0) {
        return;
    }
    task = (BattleFxIce3MultiTimelineSlot *)BATTLE_CURRENT_TASK_SLOT;
    if (task->timer < 4) {
        for (actorIdx = 0; actorIdx < 18; actorIdx++) {
            if (task->timer == g_BattleMagicIce3MultiRibbonSpawnTable[actorIdx].startFrame) {
                ribbonPtr = (BattleFxIce3MultiSpiralRibbon *)BATTLE_NEW_TASK_SLOT(BattleFx_MagicIce3MultiSpiralRibbonTask);
                ribbonPtr->param0 = g_BattleMagicIce3MultiRibbonSpawnTable[actorIdx].param0;
                ribbonPtr->param1 = g_BattleMagicIce3MultiRibbonSpawnTable[actorIdx].param1;
                ribbonPtr->param2 = g_BattleMagicIce3MultiRibbonSpawnTable[actorIdx].param2;
                ribbonPtr->param3 = g_BattleMagicIce3MultiRibbonSpawnTable[actorIdx].param3;
                ribbonPtr->param4 = g_BattleMagicIce3MultiRibbonSpawnTable[actorIdx].param4;
                ribbonPtr->param5 = g_BattleMagicIce3MultiRibbonSpawnTable[actorIdx].param5;
                ribbonPtr->colorIndex = g_BattleMagicIce3MultiRibbonSpawnTable[actorIdx].colorIndex;
            }
        }
    }
    if (task->timer == 20) {
        pChild = (BattleFxIce3MultiSlot *)BATTLE_NEW_TASK_SLOT(BattleFx_MagicIce3MultiSpawnConvergingModelsTask);
        pChild->pos = task->pos;
        pChild->elapsed = task->elapsed;
        pChild->stageIndex = 0;
    }
    if (task->timer == 18) {
        pChild = (BattleFxIce3MultiSlot *)BATTLE_NEW_TASK_SLOT(BattleFx_MagicIce3MultiShatterModelTask);
        pChild->pos = task->pos;
        pChild->timer = 0;
        pChild->elapsed = 0;
        pChild->stepSize = (task->elapsed << 12) / 550 / 18;
        Battle_DispatchSfxOpcodeDirect(SOUND_SFX_PLAY_CH1, Battle_ComputePanForEntity(g_BattleMagicIce3MultiTargetMask), 0x1DF);
    }
    if (task->timer == 28) {
        pChild = (BattleFxIce3MultiSlot *)BATTLE_NEW_TASK_SLOT(BattleFx_MagicIce3MultiFadingSpriteLineTask);
        pChild->pos = task->pos;
        debris = (BattleFxIce3MultiDebris *)Gfx_GetPsxScratchpadPtr(0);
        debris->meshPtr = (int)&g_BattleMagicIce3MultiMesh1;
        debris->debrisPtr = (BattleFxBrizagDebrisShadedTri *)&g_BattleMagicIce3MultiDebrisRecord1;
        debris->prevX = 0;
        debris->prevY = 900;
        debris->prevZ = 0;
        BattleFx_MagicIce3MultiBuildDebrisFromMesh(debris);
        debris->meshPtr = (int)&g_BattleMagicIce3MultiMesh2;
        debris->debrisPtr = (BattleFxBrizagDebrisShadedTri *)&g_BattleMagicIce3MultiDebrisRecord2;
        debris->prevX = 0;
        debris->prevY = 300;
        debris->prevZ = 0;
        BattleFx_MagicIce3MultiBuildDebrisFromMesh(debris);
    }
    if (task->timer == 52) {
        pChild = (BattleFxIce3MultiSlot *)BATTLE_NEW_TASK_SLOT(BattleFx_MagicIce3MultiShatterOffsetModelTask);
        pChild->pos = task->pos;
        pChild->timer -= 350;
        pChild->elapsed = (task->elapsed << 12) / 1100;
        pChild->yOffset = 0xE890;
        pChild->yOffsetStep = 0xBB8;
    }
    if (task->timer == 54) {
        pChild = (BattleFxIce3MultiSlot *)BATTLE_NEW_TASK_SLOT(BattleFx_MagicIce3MultiExpandingGroundModelTask);
        pChild->pos = task->pos;
        pChild->timer = 0;
        pChild->elapsed = 0;
        pChild->stepSize = (task->elapsed << 12) / 1200 / 3;
    }
    if (task->timer == 53) {
        pChild = (BattleFxIce3MultiSlot *)BATTLE_NEW_TASK_SLOT(BattleFx_MagicIce3MultiSpawnDirectedSpritesTask);
        pChild->pos = task->pos;
        pChild->elapsed = task->elapsed;
    }
    if (task->timer < 10) {
        g_BattleFxTimelineState.channel2 = 0;
        g_BattleFxTimelineState.channel1 = g_BattleFxTimelineState.channel2;
        g_BattleFxTimelineState.red = g_BattleFxTimelineState.channel1;
        level = task->timer * 204;
    } else if (task->timer >= 60) {
        level = 0x800 - (task->timer - 0x3C) * 204;
    } else {
        level = 0x800;
    }
    if (task->timer == 62) {
        for (actorIdx = 0; actorIdx < 10; actorIdx++) {
            if ((g_BattleMagicIce3MultiTargetMask & 1 << actorIdx) != 0) {
                Battle_PostActorHitOrHurtMessage(actorIdx);
            }
        }
    }
    if (task->timer >= 70) {
        level = 0;
        task->ownerSlot = BATTLE_TASK_FREE;
    }
    g_BattleFxTimelineState.startValue = level;
    (task->timer)++;
}

// Derives q/p from the object first pointer and relative-offset dword, passes p successively
// through BattleFx_MagicIce3MultiBuildDebrisFromTexturedTriangles, BattleFx_MagicIce3MultiBuildDebrisFromTexturedQuads, BattleFx_MagicIce3MultiBuildDebrisFromShadedTriangles and BattleFx_MagicIce3MultiBuildDebrisFromShadedQuads, and returns no result.
// FUNCTION: FF7 0x0049b6da
void __cdecl BattleFx_MagicIce3MultiBuildDebrisFromMesh(BattleFxIce3MultiDebris *debris)
{
    int vertBase;
    int cursor;

    vertBase = debris->meshPtr + 4;
    cursor = vertBase + *(int *)debris->meshPtr;
    cursor = BattleFx_MagicIce3MultiBuildDebrisFromTexturedTriangles(debris, vertBase, cursor);
    cursor = BattleFx_MagicIce3MultiBuildDebrisFromTexturedQuads(debris, vertBase, cursor);
    cursor = BattleFx_MagicIce3MultiBuildDebrisFromShadedTriangles(debris, vertBase, cursor);
    cursor = BattleFx_MagicIce3MultiBuildDebrisFromShadedQuads(debris, vertBase, cursor);
}

// Reads low-sixteen-bit triangle count from topology and appends forty-byte records through debris->debrisPtr
// while walking sixteen-byte topology records. Uses unsigned short byte offsets into
// vertexBase to average three signed XYZ vertices, writes centroid and clears angleX through
// flag and offsetX through offsetZ. One random value provides X/Z spin magnitudes zero through 112 in
// steps sixteen, with signs tested by bits 0x800 and mask 0x204080 respectively. Forms centroid
// minus signed debris prevX/prevY/prevZ in wide scratch, normalizes in place and uses
// returned value shifted twelve plus random zero through 159 plus 132 to set three narrowed
// velocity shorts. Sets lifetime short 72 through 171, advances output pointer and finally stores
// it back and returns advanced topology pointer.
// FUNCTION: FF7 0x0049b758
int __cdecl BattleFx_MagicIce3MultiBuildDebrisFromTexturedTriangles(BattleFxIce3MultiDebris *debris, int vertexBase, int topology)
{
    int cursor;
    int centroidX;
    int centroidY;
    int i;
    BattleFxIce3MultiTexturedShard *vertex;
    int sumZ;
    int stackWords; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    int len;
    int padLocal; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    int rnd;
    int numTris;
    BattleFxBrizagDebrisShadedTri *dest;

    numTris = *(int *)topology & 0xFFFF;
    cursor = topology + 4;
    dest = debris->debrisPtr;
    for (i = 0; i < numTris; i++, cursor += 0x10, dest++) {
        vertex = (BattleFxIce3MultiTexturedShard *)(vertexBase + ((BattleFxDeBarrierDrawOffsets *)cursor)->vertexOffset0);
        centroidX = vertex->centroidX;
        centroidY = vertex->centroidY;
        sumZ = vertex->centroidZ;
        vertex = (BattleFxIce3MultiTexturedShard *)(vertexBase + ((BattleFxDeBarrierDrawOffsets *)cursor)->vertexOffset1);
        centroidX += vertex->centroidX;
        centroidY += vertex->centroidY;
        sumZ += vertex->centroidZ;
        vertex = (BattleFxIce3MultiTexturedShard *)(vertexBase + ((BattleFxDeBarrierDrawOffsets *)cursor)->vertexOffset2);
        centroidX += vertex->centroidX;
        centroidY += vertex->centroidY;
        sumZ += vertex->centroidZ;
        centroidX = centroidX / 3;
        centroidY = centroidY / 3;
        sumZ = sumZ / 3;
        dest->centerX = centroidX;
        dest->centerY = centroidY;
        dest->centerZ = sumZ;
        dest->flag = 0;
        dest->angleZ = 0;
        dest->angleY = 0;
        dest->angleX = 0;
        rnd = rand();
        dest->angleStepX = (rnd & 7) << 4;
        dest->angleStepZ = (rnd >> 3 & 7) << 4;
        if ((rnd & 0x800) != 0) {
            dest->angleStepX *= -1;
        }
        if ((rnd & 0x204080) != 0) {
            dest->angleStepZ *= -1;
        }
        dest->offsetZ = 0;
        dest->offsetY = 0;
        dest->offsetX = 0;
        debris->deltaX = centroidX - debris->prevX;
        debris->deltaY = centroidY - debris->prevY;
        debris->deltaZ = sumZ - debris->prevZ;
        len = NormalizeVectorFixed(&debris->delta, &debris->delta);
        len >>= 12;
        len = len + rand() % 160 + 132;
        dest->velocityX = len * debris->deltaX >> 12;
        dest->velocityY = len * debris->deltaY >> 12;
        dest->velocityZ = len * debris->deltaZ >> 12;
        dest->accelY = rand() % 100 + 72;
    }
    debris->debrisPtr = dest;
    return cursor;
}

// Reads low-sixteen-bit quad count from topology and appends forty-byte records through debris->debrisPtr
// while walking twenty-byte topology records. Uses unsigned short byte offsets into
// vertexBase to average four signed XYZ vertices, writes centroid and clears angleX through
// flag and offsetX through offsetZ. One random value provides X/Z spin magnitudes zero through 112 in
// steps sixteen, with signs tested by bits 0x800 and mask 0x204080 respectively. Forms centroid
// minus signed debris prevX/prevY/prevZ in wide scratch, normalizes in place and uses
// returned value shifted twelve plus random zero through 159 plus 132 to set three narrowed
// velocity shorts. Sets lifetime short 72 through 171, advances output pointer and finally stores
// it back and returns advanced topology pointer.
// FUNCTION: FF7 0x0049ba41
int __cdecl BattleFx_MagicIce3MultiBuildDebrisFromTexturedQuads(BattleFxIce3MultiDebris *debris, int vertexBase, int topology)
{
    int cursor;
    int sumX;
    int sumY;
    int i;
    Vec3sPacked *entry;
    int sumZ;
    int stackWords; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    int padLocal; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    int rnd;
    int normScale;
    int numQuads;
    BattleFxBrizagDebrisShadedTri *dest;

    numQuads = *(int *)topology & 0xFFFF;
    cursor = topology + 4;
    dest = debris->debrisPtr;
    for (i = 0; i < numQuads; i++, cursor += 0x14, dest++) {
        entry = (Vec3sPacked *)(vertexBase + ((BattleFxSatanSlamIndexEntry *)cursor)->vertexOffset0);
        sumX = entry->vx;
        sumY = entry->vy;
        sumZ = entry->vz;
        entry = (Vec3sPacked *)(vertexBase + ((BattleFxSatanSlamIndexEntry *)cursor)->vertexOffset1);
        sumX += entry->vx;
        sumY += entry->vy;
        sumZ += entry->vz;
        entry = (Vec3sPacked *)(vertexBase + ((BattleFxSatanSlamIndexEntry *)cursor)->vertexOffset2);
        sumX += entry->vx;
        sumY += entry->vy;
        sumZ += entry->vz;
        entry = (Vec3sPacked *)(vertexBase + ((BattleFxSatanSlamIndexEntry *)cursor)->vertexOffset3);
        sumX += entry->vx;
        sumY += entry->vy;
        sumZ += entry->vz;
        sumX /= 4;
        sumY /= 4;
        sumZ /= 4;
        dest->centerX = sumX;
        dest->centerY = sumY;
        dest->centerZ = sumZ;
        dest->flag = 0;
        dest->angleZ = 0;
        dest->angleY = 0;
        dest->angleX = 0;
        rnd = rand();
        dest->angleStepX = (rnd & 7) << 4;
        dest->angleStepZ = (rnd >> 3 & 7) << 4;
        if ((rnd & 0x800) != 0) {
            dest->angleStepX *= -1;
        }
        if ((rnd & 0x204080) != 0) {
            dest->angleStepZ *= -1;
        }
        dest->offsetZ = 0;
        dest->offsetY = 0;
        dest->offsetX = 0;
        debris->deltaX = sumX - debris->prevX;
        debris->deltaY = sumY - debris->prevY;
        debris->deltaZ = sumZ - debris->prevZ;
        normScale = NormalizeVectorFixed(&debris->delta, &debris->delta);
        normScale >>= 12;
        normScale = normScale + rand() % 0xA0 + 0x84;
        dest->velocityX = normScale * debris->deltaX >> 12;
        dest->velocityY = normScale * debris->deltaY >> 12;
        dest->velocityZ = normScale * debris->deltaZ >> 12;
        dest->accelY = rand() % 100 + 72;
    }
    debris->debrisPtr = dest;
    return cursor;
}

// Reads low-sixteen-bit triangle count from triangles and appends forty-byte records through debris->debrisPtr
// while walking twenty-byte topology records. Uses unsigned short byte offsets into
// vertexBase to average three signed XYZ vertices, writes centroid and clears angleX through
// flag and offsetX through offsetZ. One random value provides X/Z spin magnitudes zero through 112 in
// steps sixteen, with signs tested by bits 0x800 and mask 0x204080 respectively. Forms centroid
// minus signed debris prevX/prevY/prevZ in wide scratch, normalizes in place and uses
// returned value shifted twelve plus random zero through 159 plus 132 to set three narrowed
// velocity shorts. Sets lifetime short 72 through 171, advances output pointer and finally stores
// it back and returns advanced topology pointer.
// FUNCTION: FF7 0x0049bd6a
int __cdecl BattleFx_MagicIce3MultiBuildDebrisFromShadedTriangles(BattleFxIce3MultiDebris *debris, int vertexBase, int triangles)
{
    int cursor;
    int sumX;
    int sumY;
    int i;
    Vec3sPacked *entry;
    int sumZ;
    int stackWords; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    int padLocal; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    int rnd;
    int normScale;
    int numTris;
    BattleFxBrizagDebrisShadedTri *dest;

    numTris = *(int *)triangles & 0xFFFF;
    cursor = triangles + 4;
    dest = debris->debrisPtr;
    for (i = 0; i < numTris; i++, cursor += 0x14, dest++) {
        entry = (Vec3sPacked *)(vertexBase + ((BattleFxDeBarrierDrawOffsets *)cursor)->vertexOffset0);
        sumX = entry->vx;
        sumY = entry->vy;
        sumZ = entry->vz;
        entry = (Vec3sPacked *)(vertexBase + ((BattleFxDeBarrierDrawOffsets *)cursor)->vertexOffset1);
        sumX += entry->vx;
        sumY += entry->vy;
        sumZ += entry->vz;
        entry = (Vec3sPacked *)(vertexBase + ((BattleFxDeBarrierDrawOffsets *)cursor)->vertexOffset2);
        sumX += entry->vx;
        sumY += entry->vy;
        sumZ += entry->vz;
        sumX = sumX / 3;
        sumY = sumY / 3;
        sumZ = sumZ / 3;
        dest->centerX = sumX;
        dest->centerY = sumY;
        dest->centerZ = sumZ;
        dest->flag = 0;
        dest->angleZ = 0;
        dest->angleY = 0;
        dest->angleX = 0;
        rnd = rand();
        dest->angleStepX = (rnd & 7) << 4;
        dest->angleStepZ = (rnd >> 3 & 7) << 4;
        if ((rnd & 0x800) != 0) {
            dest->angleStepX *= -1;
        }
        if ((rnd & 0x204080) != 0) {
            dest->angleStepZ *= -1;
        }
        dest->offsetZ = 0;
        dest->offsetY = 0;
        dest->offsetX = 0;
        debris->deltaX = sumX - debris->prevX;
        debris->deltaY = sumY - debris->prevY;
        debris->deltaZ = sumZ - debris->prevZ;
        normScale = NormalizeVectorFixed(&debris->delta, &debris->delta);
        normScale >>= 12;
        normScale = normScale + rand() % 0xA0 + 0x84;
        dest->velocityX = normScale * debris->deltaX >> 12;
        dest->velocityY = normScale * debris->deltaY >> 12;
        dest->velocityZ = normScale * debris->deltaZ >> 12;
        dest->accelY = rand() % 100 + 72;
    }
    debris->debrisPtr = dest;
    return cursor;
}

// Reads low-sixteen-bit quad count from quads and appends forty-byte records through debris field
// 0x2C while walking twenty-four-byte topology records. Uses unsigned short byte offsets into
// vertexBase to average four signed XYZ vertices, writes centroid and clears angleX through
// flag and offsetX through offsetZ. One random value provides X/Z spin magnitudes zero through 112 in
// steps sixteen, with signs tested by bits 0x800 and mask 0x204080 respectively. Forms centroid
// minus signed debris prevX/prevY/prevZ in wide scratch, normalizes in place and uses
// returned value shifted twelve plus random zero through 159 plus 132 to set three narrowed
// velocity shorts. Sets lifetime short 72 through 171, advances output pointer and finally stores
// it back and returns advanced topology pointer.
// FUNCTION: FF7 0x0049c053
int __cdecl BattleFx_MagicIce3MultiBuildDebrisFromShadedQuads(BattleFxIce3MultiDebris *debris, int vertexBase, int quads)
{
    int cursor;
    int sumX;
    int sumY;
    int i;
    Vec3sPacked *entry;
    int sumZ;
    int stackWords; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    int padLocal; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    int rnd;
    int normScale;
    int numQuads;
    BattleFxBrizagDebrisShadedTri *dest;

    numQuads = *(int *)quads & 0xFFFF;
    cursor = quads + 4;
    dest = debris->debrisPtr;
    for (i = 0; i < numQuads; i++, cursor += 0x18, dest++) {
        entry = (Vec3sPacked *)(vertexBase + ((BattleFxSatanSlamIndexEntry *)cursor)->vertexOffset0);
        sumX = entry->vx;
        sumY = entry->vy;
        sumZ = entry->vz;
        entry = (Vec3sPacked *)(vertexBase + ((BattleFxSatanSlamIndexEntry *)cursor)->vertexOffset1);
        sumX += entry->vx;
        sumY += entry->vy;
        sumZ += entry->vz;
        entry = (Vec3sPacked *)(vertexBase + ((BattleFxSatanSlamIndexEntry *)cursor)->vertexOffset2);
        sumX += entry->vx;
        sumY += entry->vy;
        sumZ += entry->vz;
        entry = (Vec3sPacked *)(vertexBase + ((BattleFxSatanSlamIndexEntry *)cursor)->vertexOffset3);
        sumX += entry->vx;
        sumY += entry->vy;
        sumZ += entry->vz;
        sumX /= 4;
        sumY /= 4;
        sumZ /= 4;
        dest->centerX = sumX;
        dest->centerY = sumY;
        dest->centerZ = sumZ;
        dest->flag = 0;
        dest->angleZ = 0;
        dest->angleY = 0;
        dest->angleX = 0;
        rnd = rand();
        dest->angleStepX = (rnd & 7) << 4;
        dest->angleStepZ = (rnd >> 3 & 7) << 4;
        if ((rnd & 0x800) != 0) {
            dest->angleStepX *= -1;
        }
        if ((rnd & 0x204080) != 0) {
            dest->angleStepZ *= -1;
        }
        dest->offsetZ = 0;
        dest->offsetY = 0;
        dest->offsetX = 0;
        debris->deltaX = sumX - debris->prevX;
        debris->deltaY = sumY - debris->prevY;
        debris->deltaZ = sumZ - debris->prevZ;
        normScale = NormalizeVectorFixed(&debris->delta, &debris->delta);
        normScale >>= 12;
        normScale = normScale + rand() % 0xA0 + 0x84;
        dest->velocityX = normScale * debris->deltaX >> 12;
        dest->velocityY = normScale * debris->deltaY >> 12;
        dest->velocityZ = normScale * debris->deltaZ >> 12;
        dest->accelY = rand() % 100 + 72;
    }
    debris->debrisPtr = dest;
    return cursor;
}

// Forms wide horizontal direction from saved task position toward camera eye, normalizes it in
// place and derives extent from square root of the normalization return divided by three then
// doubled. Rotates that direction about Y by negative count times four minus twenty. Builds a
// narrowed endpoint at task X/Z plus rotated direction times extent shifted twelve and Y plus 224
// minus count times eighteen. Colour byte rises by count times twenty-one below six, holds 128
// until ten, then falls by elapsed times sixteen. Calls BattleFx_MagicIce3MultiDrawSpriteLine from saved task position to
// this endpoint using the signed byte value. Marks task retired at count eighteen or later before
// checking pause; while paused returns after drawing/retirement, otherwise increments count.
// FUNCTION: FF7 0x0049c37c
void __cdecl BattleFx_MagicIce3MultiFadingSpriteLineTask(void)
{
#pragma pack(push, 1)
    /* Locals by stack slot: see FRAME UNION in lib/codegen.h. */
    union {
        unsigned char storage[76];
        PsxMatrix rotMatrix;
        struct { unsigned char pad_to_20[0x20]; BattleFxCosmoMemoryTriSpin *fadeLine; };
        struct { unsigned char pad_to_24[0x24]; SVECTOR endX; };
        struct { unsigned char pad_to_2C[0x2C]; int extent; };
        struct { unsigned char pad_to_30[0x30]; VECTOR dirX; };
        struct { unsigned char pad_to_40[0x40]; SVECTOR rotX; };
        struct { unsigned char pad_to_48[0x48]; char fadeColour; };
    } frame;
#pragma pack(pop)

    frame.fadeLine = (BattleFxCosmoMemoryTriSpin *)BATTLE_CURRENT_TASK_SLOT;
    frame.dirX.vx = g_BattleCameraPosition.cameraPosX - frame.fadeLine->posX;
    frame.dirX.vy = 0;
    frame.dirX.vz = g_BattleCameraPosZ - frame.fadeLine->posZ;
    frame.extent = NormalizeVectorFixed(&frame.dirX, &frame.dirX);
    frame.extent = SqrtToInt(frame.extent) / 3 << 1;
    frame.rotX.vx = 0;
    frame.rotX.vy = -(frame.fadeLine->step << 2) - 0x14;
    frame.rotX.vz = 0;
    RotMatrixXYZ(&frame.rotX, &frame.rotMatrix);
    TransformVectorToInt32(&frame.rotMatrix, &frame.dirX, &frame.dirX);
    frame.endX.vx = frame.fadeLine->posX + (frame.extent * frame.dirX.vx >> 12);
    frame.endX.vy = frame.fadeLine->posY + 224 - frame.fadeLine->step * 18;
    frame.endX.vz = frame.fadeLine->posZ + (frame.extent * frame.dirX.vz >> 12);
    if (frame.fadeLine->step < 6) {
        frame.fadeColour = frame.fadeLine->step * 21;
    } else if (frame.fadeLine->step >= 10) {
        frame.fadeColour = 0x80 - (frame.fadeLine->step - 0xA << 4);
    } else {
        frame.fadeColour = 0x80;
    }
    BattleFx_MagicIce3MultiDrawSpriteLine((Vec3sPacked *)((int)frame.fadeLine + 4), (Vec3sPacked *)&frame.endX, (char)frame.fadeColour);
    if (frame.fadeLine->step >= 18) {
        frame.fadeLine->ownerSlot = BATTLE_TASK_FREE;
    }
    if (g_BattleIsPaused != 0) {
        return;
    }
    (frame.fadeLine->step)++;
}

// Forms and normalizes wide direction from origin to target, taking square root of the
// normalization return as extent. Iterates ten triplets of
// g_BattleMagicIce3MultiSpriteQuadDrawIndexTable/94/98: position is origin plus normalized direction
// times extent and the triplet fraction, narrowed to shorts. Writes color to equal RGB bytes of the
// indexed twenty-byte retained descriptor. Installs billboard using low short of the triplet size
// and negative size shifted right four, refreshes descriptor field sixteen from Brizag resource
// index g_BattleMagicIce3MultiResIdx2 when descriptor index exceeds three or
// g_BattleMagicIce3MultiResIdx1 otherwise, then submits a sprite quad at destination plus 0x70 with
// shift twelve, chaining g_BattleMagicIce3MultiDrawBufferCurrent.
// FUNCTION: FF7 0x0049c50e
void __cdecl BattleFx_MagicIce3MultiDrawSpriteLine(Vec3sPacked *origin, Vec3sPacked *target, char color)
{
#pragma pack(push, 1)
    /* Locals by stack slot: see FRAME UNION in lib/codegen.h. */
    union {
        unsigned char storage[44];
        SVECTOR pointX;
        struct { unsigned char pad_to_8[0x8]; int extent; };
        struct { unsigned char pad_to_C[0xC]; VECTOR dirX; };
        struct { unsigned char pad_to_24[0x24]; int tableIndex; };
        struct { unsigned char pad_to_28[0x28]; int tmpFraction; };
    } frame;
#pragma pack(pop)

    frame.dirX.vx = target->vx - origin->vx;
    frame.dirX.vy = target->vy - origin->vy;
    frame.dirX.vz = target->vz - origin->vz;
    frame.extent = NormalizeVectorFixed(&frame.dirX, &frame.dirX);
    frame.extent = SqrtToInt(frame.extent);
    for (frame.tableIndex = 0; frame.tableIndex < 30; frame.tableIndex += 3) {
        frame.tmpFraction = frame.extent * (&g_BattleMagicIce3MultiSpriteQuadDrawIndexTable[1])[frame.tableIndex] >> 12;
        frame.pointX.vx = origin->vx + (frame.tmpFraction * frame.dirX.vx >> 12);
        frame.pointX.vy = origin->vy + (frame.tmpFraction * frame.dirX.vy >> 12);
        frame.pointX.vz = origin->vz + (frame.tmpFraction * frame.dirX.vz >> 12);
        *(char *)((char *)&(((BattleMagicIce3MultiQuadColors *)((char *)&g_BattleMagicIce3MultiSpriteQuadDrawReqColors))->colorB) + g_BattleMagicIce3MultiSpriteQuadDrawIndexTable[frame.tableIndex] * 0x14) = color;
        *(char *)((char *)&(((BattleMagicIce3MultiQuadColors *)((char *)&g_BattleMagicIce3MultiSpriteQuadDrawReqColors))->colorG) + g_BattleMagicIce3MultiSpriteQuadDrawIndexTable[frame.tableIndex] * 0x14) = color;
        *(char *)((char *)((char *)&g_BattleMagicIce3MultiSpriteQuadDrawReqColors) + g_BattleMagicIce3MultiSpriteQuadDrawIndexTable[frame.tableIndex] * 0x14) = color;
        frame.tmpFraction = (&g_BattleMagicIce3MultiSpriteQuadDrawIndexTable[2])[frame.tableIndex];
        BattleFx_InstallBillboardMatrix(&frame.pointX, *(short *)&frame.tmpFraction, -(frame.tmpFraction >> 4));
        if (g_BattleMagicIce3MultiSpriteQuadDrawIndexTable[frame.tableIndex] > 3) {
            ((BattleMagicIce3MultiQuadSlot *)&g_BattleMagicIce3MultiSpriteQuadDrawReqTail)[g_BattleMagicIce3MultiSpriteQuadDrawIndexTable[frame.tableIndex]].quadState = Gfx_ModelTableGetSpriteObject(g_BattleMagicIce3MultiResIdx2, g_BattleMagicIce3MultiLoadedResTable);
        } else {
            ((BattleMagicIce3MultiQuadSlot *)&g_BattleMagicIce3MultiSpriteQuadDrawReqTail)[g_BattleMagicIce3MultiSpriteQuadDrawIndexTable[frame.tableIndex]].quadState = Gfx_ModelTableGetSpriteObject(g_BattleMagicIce3MultiResIdx1, g_BattleMagicIce3MultiLoadedResTable);
        }
        g_BattleMagicIce3MultiDrawBufferCurrent = BattleFx_SubmitSpriteQuadDraw((BattleFxSpriteQuadRequest *)(g_BattleMagicIce3MultiSpriteQuadDrawIndexTable[frame.tableIndex] * 0x14 + (char *)&g_BattleMagicIce3MultiSpriteQuadDrawReqBase), g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleMagicIce3MultiDrawBufferCurrent);
    }
}

// Builds identity rotation with saved task XYZ translation and uniform scale from scale.
// Acquires scratch and configures mesh g_BattleMagicIce3MultiMesh2, destination plus 0x70, shift twelve, render-
// state pointer and flag zero. Sets black colour and binds Brizag resource fields zero/one through
// opcode nine/eleven field one. Below count 36 composes g_BattleCameraTransform into local matrix,
// installs/refreshes and calls BattleFx_MagicIce3MultiDrawMesh with zero; later refreshes transform state first,
// composes into scratch->baseMatrix, sets record pointer g_BattleMagicIce3MultiDebrisRecord2 and calls BattleFx_MagicIce3MultiDrawDebris with
// zero. Saves either return to g_BattleMagicIce3MultiDrawBufferCurrent. At count fifty or later retires before pause check;
// while unpaused additionally grows scale by saved rate only below eighteen, then advances count.
// FUNCTION: FF7 0x0049c6e4
void __cdecl BattleFx_MagicIce3MultiShatterModelTask(void)
{
#pragma pack(push, 1)
    /* Locals by stack slot: see FRAME UNION in lib/codegen.h. */
    union {
        unsigned char storage[68];
        PsxMatrix modelMatrix;
        struct { unsigned char pad_to_20[0x20]; BattleFxIce3MultiShatterSlot *shatterSlot; };
        struct { unsigned char pad_to_24[0x24]; BattleFxIce3MultiShatter *scratch; };
        struct { unsigned char pad_to_28[0x28]; SVECTOR rotX; };
        struct { unsigned char pad_to_30[0x30]; VECTOR scaleZ; };
        struct { unsigned char pad_to_40[0x40]; int drawFlag; };
    } frame;
#pragma pack(pop)

    frame.shatterSlot = (BattleFxIce3MultiShatterSlot *)BATTLE_CURRENT_TASK_SLOT;
    frame.rotX.vx = 0;
    frame.rotX.vy = 0;
    frame.rotX.vz = 0;
    RotMatrixXYZ(&frame.rotX, &frame.modelMatrix);
    frame.modelMatrix.t[0] = frame.shatterSlot->posX;
    frame.modelMatrix.t[1] = frame.shatterSlot->posY;
    frame.modelMatrix.t[2] = frame.shatterSlot->posZ;
    frame.scaleZ.vz = frame.shatterSlot->scale;
    frame.scaleZ.vy = frame.scaleZ.vz;
    frame.scaleZ.vx = frame.scaleZ.vy;
    ScaleMatrix(&frame.modelMatrix, &frame.scaleZ);
    frame.scratch = (BattleFxIce3MultiShatter *)Gfx_GetPsxScratchpadPtr(0);
    frame.scratch->meshData = (int)&g_BattleMagicIce3MultiMesh2;
    frame.scratch->otBucket = g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED;
    frame.scratch->otShift = 0xC;
    frame.scratch->renderState = Gfx_GetPsxPacketScratchPtr();
    frame.scratch->clearedFlag = 0;
    SetDrawColorRGB(0, 0, 0);
    Gfx_SetPsxPrimQuadState(9, 1, (GfxPsxSpriteQuadState *)(Gfx_ModelTableGetSpriteObject(0, g_BattleMagicIce3MultiLoadedResTable)));
    Gfx_SetPsxPrimQuadState(0xB, 1, (GfxPsxSpriteQuadState *)(Gfx_ModelTableGetSpriteObject(1, g_BattleMagicIce3MultiLoadedResTable)));
    if (frame.shatterSlot->frame < 36) {
        MultiplyMatrix(&g_BattleCameraTransform, &frame.modelMatrix, &frame.modelMatrix);
        SetRotMatrix(&frame.modelMatrix);
        SetTransMatrix(&frame.modelMatrix);
        RefreshGlobalTransformState();
        frame.drawFlag = 0;
        g_BattleMagicIce3MultiDrawBufferCurrent = BattleFx_MagicIce3MultiDrawMesh(frame.scratch, frame.drawFlag);
    } else {
        RefreshGlobalTransformState();
        MultiplyMatrix(&g_BattleCameraTransform, &frame.modelMatrix, &frame.scratch->baseMatrix);
        frame.scratch->debris = (BattleFxBrizagDebrisShadedTri *)&g_BattleMagicIce3MultiDebrisRecord2;
        g_BattleMagicIce3MultiDrawBufferCurrent = BattleFx_MagicIce3MultiDrawDebris(frame.scratch, 0);
    }
    if (frame.shatterSlot->frame >= 50) {
        frame.shatterSlot->slotTag = 0xFFFF;
    }
    if (g_BattleIsPaused != 0) {
        return;
    }
    if (frame.shatterSlot->frame < 18) {
        frame.shatterSlot->scale += frame.shatterSlot->scaleStep;
    }
    (frame.shatterSlot->frame)++;
}

// signature: inferred from call sites
// Derives q/p from the object first pointer and relative-offset dword, stores header high 16 bits
// in primFlags, passes p successively through BattleFx_MagicIce3MultiDrawMeshTexturedTriangles, BattleFx_MagicIce3MultiDrawMeshTexturedQuads, BattleFx_MagicIce3MultiDrawMeshShadedTriangles and
// BattleFx_MagicIce3MultiDrawMeshShadedQuads with shade, and returns the renderState cursor.
// FUNCTION: FF7 0x0049c8de
int __cdecl BattleFx_MagicIce3MultiDrawMesh(BattleFxIce3MultiShatter *shatter, int shade)
{
    int sectionPtr;
    int base;

    base = shatter->meshData + 4;
    sectionPtr = base + *(int *)shatter->meshData;
    shatter->primFlags = *(int *)sectionPtr & 0xffff0000;
    sectionPtr = BattleFx_MagicIce3MultiDrawMeshTexturedTriangles(shatter, base, sectionPtr, shade);
    sectionPtr = BattleFx_MagicIce3MultiDrawMeshTexturedQuads(shatter, base, sectionPtr, shade);
    sectionPtr = BattleFx_MagicIce3MultiDrawMeshShadedTriangles(shatter, base, sectionPtr, shade);
    sectionPtr = BattleFx_MagicIce3MultiDrawMeshShadedQuads(shatter, base, sectionPtr, shade);
    return shatter->renderState;
}

// Walks low-sixteen-bit triangle count and sixteen-byte topology records from triangles. Copies each
// unsigned-offset eight-byte vertex from vertexBase into shatter->vertex0 to vertex2 and transforms through
// deferred draw arguments. Updates shared primitive header command length seven, combined
// record/descriptor page fields and UVs before requiring positive orientation. Accepted triangles
// query depth, expand record low-byte grey into RGB, shade it with tint, set command from record
// high byte OR 0x24 and submit. Returns advanced topology pointer. Arg1 field eight participates
// only in an unused local calculation; no transform-flag rejection or UV halving appears here.
// FUNCTION: FF7 0x0049c982
int __cdecl BattleFx_MagicIce3MultiDrawMeshTexturedTriangles(BattleFxIce3MultiShatter *shatter, int vertexBase, int triangles, int tint)
{
    int level;
    int shift;
    BattleFxIce3MultiMeshTriangle *record;
    BattleMeshTexturedPrimitive *primitive;
    int i;
    int stackWords[2]; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    int numTris;

    numTris = *(int *)triangles & 0xFFFF;
    shift = 0xE - shatter->otShift;
    record = (BattleFxIce3MultiMeshTriangle *)(triangles + 4);
    primitive = (BattleMeshTexturedPrimitive *)shatter->renderState;
    for (i = 0; i < numTris; i++, record++) {
        shatter->vertex0 = *(Int64Pair *)((char *)vertexBase + record->vertex0Offset);
        shatter->vertex1 = *(Int64Pair *)((char *)vertexBase + record->vertex1Offset);
        shatter->vertex2 = *(Int64Pair *)((char *)vertexBase + record->vertex2Offset);
        StoreDeferredDrawArgs(&shatter->vertex0, &shatter->vertex1, &shatter->vertex2);
        ApplyDeferredDrawArgs();
        primitive->tag = primitive->tag & 0xFFFFFF | 0x7000000;
        primitive->primFlags = record->flags | shatter->primFlags;
        primitive->uvWord0 = record->uv0Clut;
        primitive->uvWord2 = record->uv2;
        Gfx_PsxStoreFrontFacing(&shatter->timer);
        if (shatter->timer > 0) {
            Gfx_ReadTransformOrderingDepth2(&shatter->orderingDepth);
            level = record->packedCommand & 0xFF;
            shatter->color = level << 0x10 | level << 8 | level;
            Gfx_ShadePsxVertexColor((CVECTOR *)&shatter->color, tint, (CVECTOR *)primitive->rgb);
            primitive->command = record->packedCommand >> 8 | 0x24;
            Gfx_DrawPsxPrimitive(primitive);
        }
    }
    return (int)record;
}

// Walks low-sixteen-bit quad count and twenty-byte topology records from quads. Copies four
// unsigned-offset eight-byte vertices from vertexBase into shatter->vertex0 to vertex3 and transforms the
// first three. Updates shared primitive header command length nine, combined record/descriptor
// page fields and four UV pairs before requiring positive orientation. Accepted quads transform
// the fourth scratch vertex, query depth, expand record low-byte grey into RGB, shade it with
// tint, set command from record high byte OR 0x2C and submit. Writes the same primitive pointer
// back into shatter->renderState and returns advanced topology pointer. Arg1 field eight participates
// only in an unused local calculation; no transform-flag rejection or UV halving appears here.
// FUNCTION: FF7 0x0049cb47
int __cdecl BattleFx_MagicIce3MultiDrawMeshTexturedQuads(BattleFxIce3MultiShatter *shatter, int vertexBase, int quads, int tint)
{
    int level;
    int shift;
    BattleFxBrizagMeshDesc *record;
    BattleFxFire3MultiPsxQuad *primitive;
    int i;
    int stackWords[2]; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    int numQuads;

    numQuads = *(int *)quads & 0xFFFF;
    shift = 0xE - shatter->otShift;
    record = (BattleFxBrizagMeshDesc *)(quads + 4);
    primitive = (BattleFxFire3MultiPsxQuad *)shatter->renderState;
    for (i = 0; i < numQuads; i++, record++) {
        shatter->vertex0 = *(Int64Pair *)((char *)vertexBase + record->vertex0Offset);
        shatter->vertex1 = *(Int64Pair *)((char *)vertexBase + record->vertex1Offset);
        shatter->vertex2 = *(Int64Pair *)((char *)vertexBase + record->vertex2Offset);
        shatter->vertex3 = *(Int64Pair *)((char *)vertexBase + record->vertex3Offset);
        StoreDeferredDrawArgs(&shatter->vertex0, &shatter->vertex1, &shatter->vertex2);
        ApplyDeferredDrawArgs();
        primitive->tag = primitive->tag & 0xFFFFFF | 0x9000000;
        primitive->flags = record->flags | shatter->primFlags;
        primitive->uv0Clut = record->uv0Clut;
        primitive->uv2 = record->uv2;
        primitive->uv3 = record->uv3;
        Gfx_PsxStoreFrontFacing(&shatter->timer);
        if (shatter->timer > 0) {
            SetPendingResourceHandle((GfxPsxShortVertexSlot *)&shatter->vertex3);
            ApplyPendingResourceHandle();
            Gfx_ReadTransformOrderingDepth2(&shatter->orderingDepth);
            level = record->packedCommand & 0xFF;
            shatter->color = level << 0x10 | level << 8 | level;
            Gfx_ShadePsxVertexColor((CVECTOR *)&shatter->color, tint, (CVECTOR *)primitive->rgb);
            primitive->primCode = (record->packedCommand >> 8) | 0x2C;
            Gfx_DrawPsxPrimitive(primitive);
        }
    }
    shatter->renderState = (int)primitive;
    return (int)record;
}

// Traverses the signed full dword count of stride-twenty triangle records, copies three unsigned-
// offset vertex records into context scratch and applies deferred transform/flag operations.
// For positive shatter->timer shades three vertex colors into a reused primitive buffer, sets its
// tag/opcode and draws; returns the advanced input cursor without advancing the primitive buffer.
// FUNCTION: FF7 0x0049cd60
int __cdecl BattleFx_MagicIce3MultiDrawMeshShadedTriangles(BattleFxIce3MultiShatter *shatter, int vertexBase, int triangles, int tint)
{
    int shift;
    BattleFxIce3MultiMeshTriangleRecord *record;
    BattleShatterPrimitive *primitive;
    int i;
    int stackWords; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    int numTris;

    numTris = *(int *)triangles;
    shift = 0xE - shatter->otShift;
    record = (BattleFxIce3MultiMeshTriangleRecord *)(triangles + 4);
    primitive = (BattleShatterPrimitive *)shatter->renderState;
    for (i = 0; i < numTris; i++, record++) {
        shatter->vertex0 = *(Int64Pair *)((char *)vertexBase + record->vertexOffset0);
        shatter->vertex1 = *(Int64Pair *)((char *)vertexBase + record->vertexOffset1);
        shatter->vertex2 = *(Int64Pair *)((char *)vertexBase + record->vertexOffset2);
        StoreDeferredDrawArgs(&shatter->vertex0, &shatter->vertex1, &shatter->vertex2);
        ApplyDeferredDrawArgs();
        Gfx_PsxStoreFrontFacing(&shatter->timer);
        if (shatter->timer > 0) {
            Gfx_ReadTransformOrderingDepth2(&shatter->orderingDepth);
            Gfx_ShadePsxTriVertexColors((CVECTOR *)&record->commandWord, (CVECTOR *)&record->color1, (CVECTOR *)&record->color2, tint, (CVECTOR *)((int)primitive + 4), (CVECTOR *)((int)primitive + 0xC), (CVECTOR *)((int)primitive + 0x14));
            primitive->tag = primitive->tag & 0xFFFFFF | 0x6000000;
            primitive->command = record->commandWord >> 0x18 | 0x30;
            Gfx_DrawPsxPrimitive(primitive);
        }
    }
    return (int)record;
}

// Traverses the low-sixteen-bit count of stride-0x18 quadrilateral records, copies four unsigned-
// offset vertex records into context scratch and applies deferred transform/flag operations.
// For positive shatter->timer applies the fourth point, shades four colors into a reused primitive
// buffer, sets its tag/opcode and draws; returns the advanced input cursor without advancing the
// primitive buffer.
// FUNCTION: FF7 0x0049cede
int __cdecl BattleFx_MagicIce3MultiDrawMeshShadedQuads(BattleFxIce3MultiShatter *shatter, int vertexBase, int quads, int tint)
{
    int shift;
    BattleFxShadedQuadRecord *record;
    BattleShatterPrimitive *primitive;
    int i;
    int stackWords; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    int numQuads;

    numQuads = *(int *)quads & 0xFFFF;
    shift = 0xE - shatter->otShift;
    record = (BattleFxShadedQuadRecord *)(quads + 4);
    primitive = (BattleShatterPrimitive *)shatter->renderState;
    for (i = 0; i < numQuads; i++, record++) {
        shatter->vertex0 = *(Int64Pair *)((char *)vertexBase + record->vertexOffset0);
        shatter->vertex1 = *(Int64Pair *)((char *)vertexBase + record->vertexOffset1);
        shatter->vertex2 = *(Int64Pair *)((char *)vertexBase + record->vertexOffset2);
        shatter->vertex3 = *(Int64Pair *)((char *)vertexBase + record->vertexOffset3);
        StoreDeferredDrawArgs(&shatter->vertex0, &shatter->vertex1, &shatter->vertex2);
        ApplyDeferredDrawArgs();
        Gfx_PsxStoreFrontFacing(&shatter->timer);
        if (shatter->timer > 0) {
            SetPendingResourceHandle((GfxPsxShortVertexSlot *)&shatter->vertex3);
            ApplyPendingResourceHandle();
            Gfx_ReadTransformOrderingDepth2(&shatter->orderingDepth);
            Gfx_ShadePsxTriVertexColors((CVECTOR *)&record->colorCommand, (CVECTOR *)&record->color1, (CVECTOR *)&record->color2, tint, (CVECTOR *)((int)primitive + 4), (CVECTOR *)((int)primitive + 0xC), (CVECTOR *)((int)primitive + 0x14));
            Gfx_ShadePsxVertexColor((CVECTOR *)&record->color3, tint, (CVECTOR *)((int)primitive + 0x1C));
            primitive->tag = primitive->tag & 0xFFFFFF | 0x8000000;
            primitive->command = record->colorCommand >> 0x18 | 0x38;
            Gfx_DrawPsxPrimitive(primitive);
        }
    }
    return (int)record;
}

// signature: inferred from call sites
// Derives q/p from the object first pointer and relative-offset dword, stores header high 16 bits
// in primFlags, passes p successively through BattleFx_MagicIce3MultiDrawDebrisTexturedTriangles, BattleFx_MagicIce3MultiDrawDebrisTexturedQuads, BattleFx_MagicIce3MultiDrawDebrisShadedTriangles and
// BattleFx_MagicIce3MultiDrawDebrisShadedQuads with shade, and returns the renderState cursor.
// FUNCTION: FF7 0x0049d0bb
int __cdecl BattleFx_MagicIce3MultiDrawDebris(BattleFxIce3MultiShatter *debris, int shade)
{
    int sectionPtr;
    int base;

    base = debris->meshData + 4;
    sectionPtr = base + *(int *)debris->meshData;
    debris->primFlags = *(int *)sectionPtr & 0xffff0000;
    sectionPtr = BattleFx_MagicIce3MultiDrawDebrisTexturedTriangles(debris, base, sectionPtr, shade);
    sectionPtr = BattleFx_MagicIce3MultiDrawDebrisTexturedQuads(debris, base, sectionPtr, shade);
    sectionPtr = BattleFx_MagicIce3MultiDrawDebrisShadedTriangles(debris, base, sectionPtr, shade);
    sectionPtr = BattleFx_MagicIce3MultiDrawDebrisShadedQuads(debris, base, sectionPtr, shade);
    return debris->renderState;
}

// Walks low-sixteen-bit triangle count with sixteen-byte topology and forty-byte animation records
// from shatter->debris, skipping pieces whose flag is nonzero. Copies centroid and unsigned-
// offset eight-byte vertices, subtracting narrowed centroid from vertex XYZ. Sets local matrix
// translation from centroid plus pre-update displacement. Unpaused advances X/Z angles, XYZ
// displacement, Y velocity by accelY and that field by its arithmetic sixteenth; builds
// rotation afterward, so current angles combine with old displacement. Composes shatter->baseMatrix,
// installs/refreshes and transforms vertices. Writes textured primitive command 0x26686868 and
// UV/page fields. Transform flags 0x60000 permanently set the piece flag one even while paused;
// otherwise any nonzero orientation is accepted, depth queried and primitive submitted. Stores
// advanced animation pointer and returns advanced topology pointer. Arg4 is unused.
// FUNCTION: FF7 0x0049d15f
int __cdecl BattleFx_MagicIce3MultiDrawDebrisTexturedTriangles(BattleFxIce3MultiShatter *shatter, int vertexBase, int topology, int reserved)
{
    int padSlot; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    BattleFxTexturedTriRecord *recordPtr;
    int stage;
    BattleFxBrizagDebrisShadedTri *debris;
    BattleDebrisTexturedPrimitive *prim;
    int triCnt;
    int unusedWord[2]; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    int i;

    triCnt = *(int *)topology & 0xFFFF;
    stage = 14 - shatter->otShift;
    recordPtr = (BattleFxTexturedTriRecord *)(topology + 4);
    debris = shatter->debris;
    prim = (BattleDebrisTexturedPrimitive *)shatter->renderState;
    for (i = 0; i < triCnt; i++, recordPtr++, debris++) {
        if (debris->flag != 0) {
            continue;
        }
        shatter->delta = debris->center;
        shatter->vertex0 = *(Int64Pair *)((char *)vertexBase + recordPtr->vertexOffset0);
        shatter->vertex0X -= shatter->deltaX;
        shatter->vertex0Y -= shatter->deltaY;
        shatter->vertex0Z -= shatter->deltaZ;
        shatter->vertex1 = *(Int64Pair *)((char *)vertexBase + recordPtr->vertexOffset1);
        shatter->vertex1X -= shatter->deltaX;
        shatter->vertex1Y -= shatter->deltaY;
        shatter->vertex1Z -= shatter->deltaZ;
        shatter->vertex2 = *(Int64Pair *)((char *)vertexBase + recordPtr->vertexOffset2);
        shatter->vertex2X -= shatter->deltaX;
        shatter->vertex2Y -= shatter->deltaY;
        shatter->vertex2Z -= shatter->deltaZ;
        shatter->posX = shatter->deltaX + debris->offsetX;
        shatter->posY = shatter->deltaY + debris->offsetY;
        shatter->posZ = shatter->deltaZ + debris->offsetZ;
        if (g_BattleIsPaused == 0) {
            debris->angleX += debris->angleStepX;
            debris->angleZ += debris->angleStepZ;
            debris->offsetX += debris->velocityX;
            debris->offsetY += debris->velocityY;
            debris->offsetZ += debris->velocityZ;
            debris->velocityY += debris->accelY;
            debris->accelY += (short)(debris->accelY >> 4);
        }
        RotMatrixXYZ(&debris->angleX, &shatter->pieceMatrix);
        MultiplyMatrix(&shatter->baseMatrix, &shatter->pieceMatrix, &shatter->pieceMatrix);
        SetRotMatrix(&shatter->pieceMatrix);
        SetTransMatrix(&shatter->pieceMatrix);
        RefreshGlobalTransformState();
        StoreDeferredDrawArgs(&shatter->vertex0, &shatter->vertex1, &shatter->vertex2);
        ApplyDeferredDrawArgs();
        prim->tag = prim->tag & 0xFFFFFF | 0x7000000;
        prim->colorCommand = 0x26686868;
        prim->primFlags = recordPtr->uv1 | shatter->primFlags;
        prim->uv0Clut = recordPtr->uv0Clut;
        Gfx_PsxStoreClearFlag(&shatter->flags);
        if ((shatter->flags & 0x60000) != 0) {
            debris->flag = 1;
            continue;
        }
        prim->uv2 = recordPtr->uv2;
        Gfx_PsxStoreFrontFacing(&shatter->timer);
        if (shatter->timer != 0) {
            Gfx_ReadTransformOrderingDepth2(&shatter->orderingDepth);
            Gfx_DrawPsxPrimitive(prim);
        }
    }
    shatter->debris = debris;
    return (int)recordPtr;
}

// Walks signed full-word quad count with twenty-byte topology and forty-byte animation records
// from shatter->debris, skipping pieces whose flag is nonzero. Copies centroid and four
// unsigned-offset eight-byte vertices, subtracting narrowed centroid from XYZ. Sets matrix
// translation from centroid plus pre-update displacement. Unpaused advances X/Z angles, XYZ
// displacement, Y velocity by accelY and that field by its arithmetic sixteenth; builds
// rotation afterward, combining current angles with old displacement. Composes shatter->baseMatrix,
// installs/refreshes and transforms first three vertices. Writes textured command 0x2E686868 and
// UV/page fields. Transform flags 0x60000 permanently set the piece flag one even while paused;
// otherwise any nonzero orientation is accepted, fourth vertex transformed, depth queried and
// primitive submitted. Stores advanced animation pointer and returns advanced topology pointer.
// Arg4 is unused.
// FUNCTION: FF7 0x0049d598
int __cdecl BattleFx_MagicIce3MultiDrawDebrisTexturedQuads(BattleFxIce3MultiShatter *shatter, int vertexBase, int quadList, int reserved)
{
    int padSlot; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    BattleFxShardQuadSlot *recordPtr;
    int stage;
    BattleFxBrizagDebrisShadedTri *debris;
    BattleFxIce3MultiDebrisQuad *prim;
    int i;
    int stackWords[2]; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    int numQuads;

    numQuads = *(int *)quadList;
    stage = 14 - shatter->otShift;
    recordPtr = (BattleFxShardQuadSlot *)(quadList + 4);
    debris = shatter->debris;
    prim = (BattleFxIce3MultiDebrisQuad *)shatter->renderState;
    for (i = 0; i < numQuads; i++, recordPtr++, debris++) {
        if (debris->flag != 0) {
            continue;
        }
        shatter->delta = debris->center;
        shatter->vertex0 = *(Int64Pair *)((char *)vertexBase + recordPtr->vertex0Offset);
        shatter->vertex0X -= shatter->deltaX;
        shatter->vertex0Y -= shatter->deltaY;
        shatter->vertex0Z -= shatter->deltaZ;
        shatter->vertex1 = *(Int64Pair *)((char *)vertexBase + recordPtr->vertex1Offset);
        shatter->vertex1X -= shatter->deltaX;
        shatter->vertex1Y -= shatter->deltaY;
        shatter->vertex1Z -= shatter->deltaZ;
        shatter->vertex2 = *(Int64Pair *)((char *)vertexBase + recordPtr->vertex2Offset);
        shatter->vertex2X -= shatter->deltaX;
        shatter->vertex2Y -= shatter->deltaY;
        shatter->vertex2Z -= shatter->deltaZ;
        shatter->vertex3 = *(Int64Pair *)((char *)vertexBase + recordPtr->vertex3Offset);
        shatter->vertex3X -= shatter->deltaX;
        shatter->vertex3Y -= shatter->deltaY;
        shatter->vertex3Z -= shatter->deltaZ;
        shatter->posX = shatter->deltaX + debris->offsetX;
        shatter->posY = shatter->deltaY + debris->offsetY;
        shatter->posZ = shatter->deltaZ + debris->offsetZ;
        if (g_BattleIsPaused == 0) {
            debris->angleX += debris->angleStepX;
            debris->angleZ += debris->angleStepZ;
            debris->offsetX += debris->velocityX;
            debris->offsetY += debris->velocityY;
            debris->offsetZ += debris->velocityZ;
            debris->velocityY += debris->accelY;
            debris->accelY += (short)(debris->accelY >> 4);
        }
        RotMatrixXYZ(&debris->angleX, &shatter->pieceMatrix);
        MultiplyMatrix(&shatter->baseMatrix, &shatter->pieceMatrix, &shatter->pieceMatrix);
        SetRotMatrix(&shatter->pieceMatrix);
        SetTransMatrix(&shatter->pieceMatrix);
        RefreshGlobalTransformState();
        StoreDeferredDrawArgs(&shatter->vertex0, &shatter->vertex1, &shatter->vertex2);
        ApplyDeferredDrawArgs();
        prim->tag = prim->tag & 0xFFFFFF | 0x9000000;
        prim->primColor = 0x2E686868;
        prim->flags = recordPtr->flags | shatter->primFlags;
        prim->uv0Clut = recordPtr->uv0Clut;
        Gfx_PsxStoreClearFlag(&shatter->flags);
        if ((shatter->flags & 0x60000) != 0) {
            debris->flag = 1;
            continue;
        }
        prim->uv2 = recordPtr->uv2;
        prim->uv3 = recordPtr->uv3;
        Gfx_PsxStoreFrontFacing(&shatter->timer);
        if (shatter->timer != 0) {
            SetPendingResourceHandle((GfxPsxShortVertexSlot *)&shatter->vertex3);
            ApplyPendingResourceHandle();
            Gfx_ReadTransformOrderingDepth2(&shatter->orderingDepth);
            Gfx_DrawPsxPrimitive(prim);
        }
    }
    shatter->debris = debris;
    return (int)recordPtr;
}

// Walks signed full-word triangle count with twenty-byte topology and forty-byte animation records
// from shatter->debris, skipping pieces whose flag is nonzero. Copies centroid and three
// unsigned-offset eight-byte vertices, subtracting narrowed centroid from XYZ. Sets matrix
// translation from centroid plus pre-update displacement. Unpaused advances X/Z angles, XYZ
// displacement, Y velocity by accelY and that field by its arithmetic sixteenth; builds
// rotation afterward, combining current angles with old displacement. Composes shatter->baseMatrix,
// installs/refreshes and transforms vertices. Copies three record colour words to shared primitive
// and sets command 0x32/header length six. Transform flags 0x60000 permanently set the piece flag one
// even while paused; otherwise any nonzero orientation is accepted, depth queried and primitive
// submitted. Stores advanced animation pointer and returns advanced topology pointer. Arg4 is
// unused.
// FUNCTION: FF7 0x0049da6c
int __cdecl BattleFx_MagicIce3MultiDrawDebrisShadedTriangles(BattleFxIce3MultiShatter *shatter, int vertexBase, int triList, int reserved)
{
    BattleFxBrizagShadedTriRecord *recordPtr;
    int stage;
    BattleFxBrizagDebrisShadedTri *debris;
    BattleFxPsxPolygonPacket *prim;
    int triCnt;
    int unusedWord; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    int i;

    triCnt = *(int *)triList;
    stage = 14 - shatter->otShift;
    recordPtr = (BattleFxBrizagShadedTriRecord *)(triList + 4);
    debris = shatter->debris;
    prim = (BattleFxPsxPolygonPacket *)shatter->renderState;
    for (i = 0; i < triCnt; i++, recordPtr++, debris++) {
        if (debris->flag != 0) {
            continue;
        }
        shatter->delta = debris->center;
        shatter->vertex0 = *(Int64Pair *)((char *)vertexBase + recordPtr->vertexOffset0);
        shatter->vertex0X -= shatter->deltaX;
        shatter->vertex0Y -= shatter->deltaY;
        shatter->vertex0Z -= shatter->deltaZ;
        shatter->vertex1 = *(Int64Pair *)((char *)vertexBase + recordPtr->vertexOffset1);
        shatter->vertex1X -= shatter->deltaX;
        shatter->vertex1Y -= shatter->deltaY;
        shatter->vertex1Z -= shatter->deltaZ;
        shatter->vertex2 = *(Int64Pair *)((char *)vertexBase + recordPtr->vertexOffset2);
        shatter->vertex2X -= shatter->deltaX;
        shatter->vertex2Y -= shatter->deltaY;
        shatter->vertex2Z -= shatter->deltaZ;
        shatter->posX = shatter->deltaX + debris->offsetX;
        shatter->posY = shatter->deltaY + debris->offsetY;
        shatter->posZ = shatter->deltaZ + debris->offsetZ;
        if (g_BattleIsPaused == 0) {
            debris->angleX += debris->angleStepX;
            debris->angleZ += debris->angleStepZ;
            debris->offsetX += debris->velocityX;
            debris->offsetY += debris->velocityY;
            debris->offsetZ += debris->velocityZ;
            debris->velocityY += debris->accelY;
            debris->accelY += (short)(debris->accelY >> 4);
        }
        RotMatrixXYZ(&debris->angleX, &shatter->pieceMatrix);
        MultiplyMatrix(&shatter->baseMatrix, &shatter->pieceMatrix, &shatter->pieceMatrix);
        SetRotMatrix(&shatter->pieceMatrix);
        SetTransMatrix(&shatter->pieceMatrix);
        RefreshGlobalTransformState();
        StoreDeferredDrawArgs(&shatter->vertex0, &shatter->vertex1, &shatter->vertex2);
        ApplyDeferredDrawArgs();
        prim->colorCmd = recordPtr->color0;
        prim->color1 = recordPtr->color1;
        prim->color2 = recordPtr->color2;
        prim->tag = prim->tag & 0xFFFFFF | 0x6000000;
        ((BattleShatterPrimitive *)prim)->command = 0x32;
        Gfx_PsxStoreClearFlag(&shatter->flags);
        if ((shatter->flags & 0x60000) != 0) {
            debris->flag = 1;
            continue;
        }
        Gfx_PsxStoreFrontFacing(&shatter->timer);
        if (shatter->timer != 0) {
            Gfx_ReadTransformOrderingDepth2(&shatter->orderingDepth);
            Gfx_DrawPsxPrimitive(prim);
        }
    }
    shatter->debris = debris;
    return (int)recordPtr;
}

// Walks signed full-word quad count with twenty-four-byte topology and forty-byte animation records
// from shatter->debris, skipping pieces whose flag is nonzero. Copies centroid and four
// unsigned-offset eight-byte vertices, subtracting narrowed centroid from XYZ. Sets matrix
// translation from centroid plus pre-update displacement. Unpaused advances X/Z angles, XYZ
// displacement, Y velocity by accelY and that field by its arithmetic sixteenth; builds
// rotation afterward, combining current angles with old displacement. Composes shatter->baseMatrix,
// installs/refreshes and transforms first three vertices. Copies four record colour words to shared
// primitive and sets command 0x3A/header length eight. Transform flags 0x60000 permanently set
// the piece flag one even while paused; otherwise any nonzero orientation is accepted, fourth vertex
// transformed, depth queried and primitive submitted. Stores advanced animation pointer and returns
// advanced topology pointer. Arg4 is unused.
// FUNCTION: FF7 0x0049de92
int __cdecl BattleFx_MagicIce3MultiDrawDebrisShadedQuads(BattleFxIce3MultiShatter *shatter, int vertexBase, int quadList, int reserved)
{
    BattleFxFaigaGouraudQuadRecord *recordPtr;
    int stage;
    BattleFxBrizagDebrisShadedTri *debris;
    BattleFxRubyTentaclesMeshPacket *prim;
    int i;
    int stackWords; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    int numQuads;

    numQuads = *(int *)quadList;
    stage = 14 - shatter->otShift;
    recordPtr = (BattleFxFaigaGouraudQuadRecord *)(quadList + 4);
    debris = shatter->debris;
    prim = (BattleFxRubyTentaclesMeshPacket *)shatter->renderState;
    for (i = 0; i < numQuads; i++, recordPtr++, debris++) {
        if (debris->flag != 0) {
            continue;
        }
        shatter->delta = debris->center;
        shatter->vertex0 = *(Int64Pair *)((char *)vertexBase + recordPtr->vertex0Offset);
        shatter->vertex0X -= shatter->deltaX;
        shatter->vertex0Y -= shatter->deltaY;
        shatter->vertex0Z -= shatter->deltaZ;
        shatter->vertex1 = *(Int64Pair *)((char *)vertexBase + recordPtr->vertex1Offset);
        shatter->vertex1X -= shatter->deltaX;
        shatter->vertex1Y -= shatter->deltaY;
        shatter->vertex1Z -= shatter->deltaZ;
        shatter->vertex2 = *(Int64Pair *)((char *)vertexBase + recordPtr->vertex2Offset);
        shatter->vertex2X -= shatter->deltaX;
        shatter->vertex2Y -= shatter->deltaY;
        shatter->vertex2Z -= shatter->deltaZ;
        shatter->vertex3 = *(Int64Pair *)((char *)vertexBase + recordPtr->vertex3Offset);
        shatter->vertex3X -= shatter->deltaX;
        shatter->vertex3Y -= shatter->deltaY;
        shatter->vertex3Z -= shatter->deltaZ;
        shatter->posX = shatter->deltaX + debris->offsetX;
        shatter->posY = shatter->deltaY + debris->offsetY;
        shatter->posZ = shatter->deltaZ + debris->offsetZ;
        if (g_BattleIsPaused == 0) {
            debris->angleX += debris->angleStepX;
            debris->angleZ += debris->angleStepZ;
            debris->offsetX += debris->velocityX;
            debris->offsetY += debris->velocityY;
            debris->offsetZ += debris->velocityZ;
            debris->velocityY += debris->accelY;
            debris->accelY += (short)(debris->accelY >> 4);
        }
        RotMatrixXYZ(&debris->angleX, &shatter->pieceMatrix);
        MultiplyMatrix(&shatter->baseMatrix, &shatter->pieceMatrix, &shatter->pieceMatrix);
        SetRotMatrix(&shatter->pieceMatrix);
        SetTransMatrix(&shatter->pieceMatrix);
        RefreshGlobalTransformState();
        StoreDeferredDrawArgs(&shatter->vertex0, &shatter->vertex1, &shatter->vertex2);
        ApplyDeferredDrawArgs();
        prim->color0 = recordPtr->color0;
        prim->color1 = recordPtr->color1;
        prim->color2 = recordPtr->color2;
        prim->color3 = recordPtr->color3;
        prim->tag = prim->tag & 0xFFFFFF | 0x8000000;
        ((BattleShatterPrimitive *)prim)->command = 0x3A;
        Gfx_PsxStoreClearFlag(&shatter->flags);
        if ((shatter->flags & 0x60000) != 0) {
            debris->flag = 1;
            continue;
        }
        Gfx_PsxStoreFrontFacing(&shatter->timer);
        if (shatter->timer != 0) {
            SetPendingResourceHandle((GfxPsxShortVertexSlot *)&shatter->vertex3);
            ApplyPendingResourceHandle();
            Gfx_ReadTransformOrderingDepth2(&shatter->orderingDepth);
            Gfx_DrawPsxPrimitive(prim);
        }
    }
    shatter->debris = debris;
    return (int)recordPtr;
}

// Builds identity rotation with saved task XYZ translation plus velocity in Y and uniform scale
// from scale. Acquires scratch and configures mesh g_BattleMagicIce3MultiMesh1, destination plus
// 0x70, shift twelve, render-state pointer and flag zero. Sets black colour and binds Brizag
// resource fields zero/one through opcode nine/eleven field one. Below count two composes
// g_BattleCameraTransform into local matrix, installs/refreshes and calls
// BattleFx_MagicIce3MultiDrawMesh with zero; later refreshes first, composes into scratch->baseMatrix,
// sets record pointer g_BattleMagicIce3MultiDebrisRecord1 and calls BattleFx_MagicIce3MultiDrawDebris
// with zero. Saves either return to g_BattleMagicIce3MultiDrawBufferCurrent. At count sixteen or
// later retires before pause check; unpaused changes velocity by acceleration only below two, then
// advances count.
// FUNCTION: FF7 0x0049e356
void __cdecl BattleFx_MagicIce3MultiShatterOffsetModelTask(void)
{
#pragma pack(push, 1)
    /* Locals by stack slot: see FRAME UNION in lib/codegen.h. */
    union {
        unsigned char storage[68];
        PsxMatrix modelMatrix;
        struct { unsigned char pad_to_20[0x20]; BattleFxIce3MultiShatterRecord *shatterRecord; };
        struct { unsigned char pad_to_24[0x24]; BattleFxIce3MultiShatter *scratch; };
        struct { unsigned char pad_to_28[0x28]; SVECTOR rotX; };
        struct { unsigned char pad_to_30[0x30]; VECTOR scaleZ; };
        struct { unsigned char pad_to_40[0x40]; int drawFlag; };
    } frame;
#pragma pack(pop)

    frame.shatterRecord = (BattleFxIce3MultiShatterRecord *)BATTLE_CURRENT_TASK_SLOT;
    frame.rotX.vx = 0;
    frame.rotX.vy = 0;
    frame.rotX.vz = 0;
    RotMatrixXYZ(&frame.rotX, &frame.modelMatrix);
    frame.modelMatrix.t[0] = frame.shatterRecord->posX;
    frame.modelMatrix.t[1] = frame.shatterRecord->origin + frame.shatterRecord->velocity;
    frame.modelMatrix.t[2] = frame.shatterRecord->posZ;
    frame.scaleZ.vz = frame.shatterRecord->scale;
    frame.scaleZ.vy = frame.scaleZ.vz;
    frame.scaleZ.vx = frame.scaleZ.vy;
    ScaleMatrix(&frame.modelMatrix, &frame.scaleZ);
    frame.scratch = (BattleFxIce3MultiShatter *)Gfx_GetPsxScratchpadPtr(0);
    frame.scratch->meshData = (int)&g_BattleMagicIce3MultiMesh1;
    frame.scratch->otBucket = g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED;
    frame.scratch->otShift = 0xC;
    frame.scratch->renderState = Gfx_GetPsxPacketScratchPtr();
    frame.scratch->clearedFlag = 0;
    SetDrawColorRGB(0, 0, 0);
    Gfx_SetPsxPrimQuadState(9, 1, (GfxPsxSpriteQuadState *)(Gfx_ModelTableGetSpriteObject(0, g_BattleMagicIce3MultiLoadedResTable)));
    Gfx_SetPsxPrimQuadState(0xB, 1, (GfxPsxSpriteQuadState *)(Gfx_ModelTableGetSpriteObject(1, g_BattleMagicIce3MultiLoadedResTable)));
    if (frame.shatterRecord->step < 2) {
        MultiplyMatrix(&g_BattleCameraTransform, &frame.modelMatrix, &frame.modelMatrix);
        SetRotMatrix(&frame.modelMatrix);
        SetTransMatrix(&frame.modelMatrix);
        RefreshGlobalTransformState();
        frame.drawFlag = 0;
        g_BattleMagicIce3MultiDrawBufferCurrent = BattleFx_MagicIce3MultiDrawMesh(frame.scratch, frame.drawFlag);
    } else {
        RefreshGlobalTransformState();
        MultiplyMatrix(&g_BattleCameraTransform, &frame.modelMatrix, &frame.scratch->baseMatrix);
        frame.scratch->debris = (BattleFxBrizagDebrisShadedTri *)&g_BattleMagicIce3MultiDebrisRecord1;
        g_BattleMagicIce3MultiDrawBufferCurrent = BattleFx_MagicIce3MultiDrawDebris(frame.scratch, 0);
    }
    if (frame.shatterRecord->step >= 16) {
        frame.shatterRecord->ownerSlot = BATTLE_TASK_FREE;
    }
    if (g_BattleIsPaused != 0) {
        return;
    }
    if (frame.shatterRecord->step < 2) {
        frame.shatterRecord->velocity += frame.shatterRecord->acceleration;
    }
    (frame.shatterRecord->step)++;
}

// Builds rotation (-1024,0,0), saved task XYZ translation and uniform scale from scale,
// composes g_BattleCameraTransform and installs. Acquires scratch descriptor, refreshes Brizag resource field
// seven, sets flags 0x88 and clears shorts eight through fourteen; from count four sets descriptor
// short ten to elapsed shifted nine. Sets black colour and submits into g_BattleCurrentOrderingTable plus 0x70
// with shift twelve, chaining g_BattleMagicIce3MultiDrawBufferCurrent. At count twelve or later retires before pause check.
// While unpaused still adds saved rate 0x12 to scale and increments count after retirement; drawing
// and descriptor changes remain active while paused.
// FUNCTION: FF7 0x0049e558
void __cdecl BattleFx_MagicIce3MultiExpandingGroundModelTask(void)
{
#pragma pack(push, 1)
    /* Locals by stack slot: see FRAME UNION in lib/codegen.h. */
    union {
        unsigned char storage[64];
        PsxMatrix modelMatrix;
        struct { unsigned char pad_to_20[0x20]; BattleFxGrowingModelSlot *groundSlot; };
        struct { unsigned char pad_to_24[0x24]; SVECTOR rotX; };
        struct { unsigned char pad_to_2C[0x2C]; BattleFxModelDraw *modelDraw; };
        struct { unsigned char pad_to_30[0x30]; VECTOR scaleVec; };
    } frame;
#pragma pack(pop)

    frame.groundSlot = (BattleFxGrowingModelSlot *)BATTLE_CURRENT_TASK_SLOT;
    frame.rotX.vx = 0xFC00 /* 5670 deg */;
    frame.rotX.vy = 0;
    frame.rotX.vz = 0;
    RotMatrix(&frame.rotX, &frame.modelMatrix);
    frame.modelMatrix.t[0] = frame.groundSlot->posX;
    frame.modelMatrix.t[1] = frame.groundSlot->posY;
    frame.modelMatrix.t[2] = frame.groundSlot->posZ;
    frame.scaleVec.vz = frame.groundSlot->growth;
    frame.scaleVec.vy = frame.scaleVec.vz;
    frame.scaleVec.vx = frame.scaleVec.vy;
    ScaleMatrix(&frame.modelMatrix, &frame.scaleVec);
    MultiplyMatrix(&g_BattleCameraTransform, &frame.modelMatrix, &frame.modelMatrix);
    SetRotMatrix(&frame.modelMatrix);
    SetTransMatrix(&frame.modelMatrix);
    frame.modelDraw = (BattleFxModelDraw *)Gfx_GetPsxScratchpadPtr(0);
    frame.modelDraw->modelGroup = Gfx_ModelTableGetRenderObject(7, g_BattleMagicIce3MultiLoadedResTable);
    frame.modelDraw->flags = 0x88;
    frame.modelDraw->uvScroll = 0;
    frame.modelDraw->fadeLevel = 0;
    frame.modelDraw->stateFlags = 0;
    frame.modelDraw->texturePageBits = 0;
    if (frame.groundSlot->frame >= 4) {
        frame.modelDraw->fadeLevel = frame.groundSlot->frame - 4 << 9;
    }
    SetDrawColorRGB(0, 0, 0);
    g_BattleMagicIce3MultiDrawBufferCurrent = BattleFx_SubmitModelDraw(frame.modelDraw, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleMagicIce3MultiDrawBufferCurrent);
    if (frame.groundSlot->frame >= 12) {
        frame.groundSlot->slotTag = 0xFFFF;
    }
    if (g_BattleIsPaused != 0) {
        return;
    }
    frame.groundSlot->growth += frame.groundSlot->growthStep;
    (frame.groundSlot->frame)++;
}

// Returns while paused. Uses signed stageIndex to read g_BattleMagicIce3MultiConvergingStageIndex before testing
// index less than six; on matching count upper-clamps saved scale to thousand and converts it to a
// fraction over 1250. Emits six records per stage: stages below three allocate BattleFx_MagicIce3MultiConvergingFadeModelTask with
// random size 4000 through 5999, table duration plus size low bits and size/duration rate; later
// stages allocate BattleFx_MagicIce3MultiConvergingModelTask with the same size/rate formula and lifetime 24 minus table start.
// Copies eight position bytes, sets two angles from six-direction and stage tables, and writes
// scale fraction. Advances stage after emission. At count 24 starts flash ramp one; at 26
// fades ramp four and retires, then count still increments.
// FUNCTION: FF7 0x0049e6f3
void __cdecl BattleFx_MagicIce3MultiSpawnConvergingModelsTask(void)
{
    int loop;
    int clamped;
    int wave;
    int scaleFrac;
    BattleFxMagicIce3MultiConvergeState *pSlot;
    BattleFxIce3MultiConvergingModel *pSub;

    if (g_BattleIsPaused != 0) {
        return;
    }
    pSlot = (BattleFxMagicIce3MultiConvergeState *)BATTLE_CURRENT_TASK_SLOT;
    wave = pSlot->stageIndex;
    if (pSlot->stage == g_BattleMagicIce3MultiConvergingStageIndex[wave] && wave < 6) {
        clamped = pSlot->savedScale;
        if (clamped > 1000) {
            clamped = 0x3E8;
        }
        scaleFrac = (clamped << 12) / 1250;
        for (loop = 0; loop < 6; loop++) {
            if (wave < 3) {
                pSub = (BattleFxIce3MultiConvergingModel *)BATTLE_NEW_TASK_SLOT(BattleFx_MagicIce3MultiConvergingFadeModelTask);
                pSub->decay = rand() % 2000 + 4000;
                pSub->convergeStart = g_BattleMagicIce3MultiConvergingStepTable[wave] + (pSub->decay & 3);
                pSub->decayStep = pSub->decay / pSub->convergeStart;
            } else {
                pSub = (BattleFxIce3MultiConvergingModel *)BATTLE_NEW_TASK_SLOT(BattleFx_MagicIce3MultiConvergingModelTask);
                pSub->decay = rand() % 2000 + 4000;
                pSub->decayStep = pSub->decay / (g_BattleMagicIce3MultiConvergingStepTable[wave] + (pSub->decay & 3));
                pSub->convergeStart = 0x18 - g_BattleMagicIce3MultiConvergingStageIndex[wave];
            }
            pSub->pos = pSlot->pos;
            pSub->angleX = g_BattleMagicIce3MultiConvergingXBase[loop] + g_BattleMagicIce3MultiConvergingXOffset[wave];
            pSub->angleY = g_BattleMagicIce3MultiConvergingYBase[loop] + g_BattleMagicIce3MultiConvergingYOffset[wave];
            pSub->scale = scaleFrac;
        }
        wave++;
        pSlot->stageIndex = wave;
    }
    if (pSlot->stage == 24) {
        BattleFx_StartScreenFlashRamp(1);
    } else if (pSlot->stage == 26) {
        BattleFx_FadeOutScreenFlashRamp(4);
        pSlot->ownerSlot = BATTLE_TASK_FREE;
    }
    (pSlot->stage)++;
}

// Builds rotation from saved task X/Y angles with Z zero, transforms local vector (0,negative field
// 0x14,0) to wide translation and adds saved task XYZ. Scales uniformly by scale, composes
// g_BattleCameraTransform and installs. Acquires descriptor scratch, refreshes Brizag field six and
// writes flags eight with shorts zero/128/32/zero at eight through fourteen, then submits at
// destination plus 0x70 with shift twelve, chaining g_BattleMagicIce3MultiDrawBufferCurrent. Marks
// retired when count reaches saved lifetime before pause check. Unpaused still subtracts rate 0x16
// from radius 0x14, clamps negative result zero and advances count after retirement.
// FUNCTION: FF7 0x0049e93a
void __cdecl BattleFx_MagicIce3MultiConvergingModelTask(void)
{
#pragma pack(push, 1)
    /* Locals by stack slot: see FRAME UNION in lib/codegen.h. */
    union {
        unsigned char storage[112];
        SVECTOR rotX;
        struct { unsigned char pad_to_8[0x8]; BattleMagicIce3MultiConverging *converging; };
        struct { unsigned char pad_to_C[0xC]; SVECTOR localX; };
        struct { unsigned char pad_to_34[0x34]; int modelMatrix; };
        struct { unsigned char pad_to_46[0x46]; VECTOR posX; };
        struct { unsigned char pad_to_5C[0x5C]; BattleFxModelDraw *modelDraw; };
        struct { unsigned char pad_to_60[0x60]; VECTOR scaleVec; };
    } frame;
#pragma pack(pop)

    frame.converging = (BattleMagicIce3MultiConverging *)BATTLE_CURRENT_TASK_SLOT;
    frame.rotX.vx = frame.converging->angleX;
    frame.rotX.vy = frame.converging->angleY;
    frame.rotX.vz = 0;
    RotMatrix(&frame.rotX, &frame.modelMatrix);
    frame.localX.vx = 0;
    frame.localX.vy = -frame.converging->radius;
    frame.localX.vz = 0;
    ApplyMatrixToSVectorInt32(&frame.modelMatrix, &frame.localX, &frame.posX);
    frame.posX.vx += frame.converging->stepX;
    frame.posX.vy += frame.converging->stepY;
    frame.posX.vz += frame.converging->stepZ;
    frame.scaleVec.vz = frame.converging->scale;
    frame.scaleVec.vy = frame.scaleVec.vz;
    frame.scaleVec.vx = frame.scaleVec.vy;
    ScaleMatrix(&frame.modelMatrix, &frame.scaleVec);
    MultiplyMatrix(&g_BattleCameraTransform, &frame.modelMatrix, &frame.modelMatrix);
    SetRotMatrix(&frame.modelMatrix);
    SetTransMatrix(&frame.modelMatrix);
    frame.modelDraw = (BattleFxModelDraw *)Gfx_GetPsxScratchpadPtr(0);
    frame.modelDraw->modelGroup = Gfx_ModelTableGetRenderObject(6, g_BattleMagicIce3MultiLoadedResTable);
    frame.modelDraw->flags = 8;
    frame.modelDraw->uvScroll = 0;
    frame.modelDraw->fadeLevel = 128;
    frame.modelDraw->stateFlags = 0x20;
    frame.modelDraw->texturePageBits = 0;
    g_BattleMagicIce3MultiDrawBufferCurrent = BattleFx_SubmitModelDraw(frame.modelDraw, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleMagicIce3MultiDrawBufferCurrent);
    if (frame.converging->frame >= frame.converging->duration) {
        frame.converging->ownerSlot = BATTLE_TASK_FREE;
    }
    if (g_BattleIsPaused != 0) {
        return;
    }
    frame.converging->radius -= frame.converging->radiusStep;
    if (frame.converging->radius < 0) {
        frame.converging->radius = 0;
    }
    (frame.converging->frame)++;
}

// Builds rotation from saved task X/Y angles with Z zero, transforms local vector (0,negative field
// 0x14,0) to wide translation and adds task XYZ. Scales uniformly by scale, composes
// g_BattleCameraTransform and installs. Acquires descriptor scratch, sets flags eight with shorts
// zero/128/32/zero at eight through fourteen and from saved duration subtracts elapsed times
// twenty-one from short ten without clamping. Refreshes Brizag field six and submits at destination
// plus 0x70 with shift twelve, chaining g_BattleMagicIce3MultiDrawBufferCurrent. Retires at saved
// duration plus six before pause check. Unpaused still subtracts rate 0x16 from radius 0x14, clamps
// negative result zero and advances count after retirement.
// FUNCTION: FF7 0x0049eb06
void __cdecl BattleFx_MagicIce3MultiConvergingFadeModelTask(void)
{
#pragma pack(push, 1)
    /* Locals by stack slot: see FRAME UNION in lib/codegen.h. */
    union {
        unsigned char storage[112];
        SVECTOR angleX;
        struct { unsigned char pad_to_8[0x8]; BattleFxIce3MultiConvergingModel *brizagTask; };
        struct { unsigned char pad_to_C[0xC]; SVECTOR localVecX; };
        struct { unsigned char pad_to_34[0x34]; int rotMatrix; };
        struct { unsigned char pad_to_46[0x46]; VECTOR transX; };
        struct { unsigned char pad_to_5C[0x5C]; BattleFxModelDraw *drawItem; };
        struct { unsigned char pad_to_60[0x60]; VECTOR tmpScaleX; };
    } frame;
#pragma pack(pop)

    frame.brizagTask = (BattleFxIce3MultiConvergingModel *)BATTLE_CURRENT_TASK_SLOT;
    frame.angleX.vx = frame.brizagTask->angleX;
    frame.angleX.vy = frame.brizagTask->angleY;
    frame.angleX.vz = 0;
    RotMatrix(&frame.angleX, &frame.rotMatrix);
    frame.localVecX.vx = 0;
    frame.localVecX.vy = -frame.brizagTask->decay;
    frame.localVecX.vz = 0;
    ApplyMatrixToSVectorInt32(&frame.rotMatrix, &frame.localVecX, &frame.transX);
    frame.transX.vx += frame.brizagTask->centerX;
    frame.transX.vy += frame.brizagTask->centerY;
    frame.transX.vz += frame.brizagTask->centerZ;
    frame.tmpScaleX.vz = frame.brizagTask->scale;
    frame.tmpScaleX.vy = frame.tmpScaleX.vz;
    frame.tmpScaleX.vx = frame.tmpScaleX.vy;
    ScaleMatrix(&frame.rotMatrix, &frame.tmpScaleX);
    MultiplyMatrix(&g_BattleCameraTransform, &frame.rotMatrix, &frame.rotMatrix);
    SetRotMatrix(&frame.rotMatrix);
    SetTransMatrix(&frame.rotMatrix);
    frame.drawItem = (BattleFxModelDraw *)Gfx_GetPsxScratchpadPtr(0);
    frame.drawItem->flags = 8;
    frame.drawItem->uvScroll = 0;
    frame.drawItem->fadeLevel = 128;
    frame.drawItem->stateFlags = 0x20;
    frame.drawItem->texturePageBits = 0;
    if (frame.brizagTask->timer >= frame.brizagTask->convergeStart) {
        frame.drawItem->fadeLevel -= (short)((frame.brizagTask->timer - frame.brizagTask->convergeStart) * 21);
    }
    frame.drawItem->modelGroup = Gfx_ModelTableGetRenderObject(6, g_BattleMagicIce3MultiLoadedResTable);
    g_BattleMagicIce3MultiDrawBufferCurrent = BattleFx_SubmitModelDraw(frame.drawItem, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleMagicIce3MultiDrawBufferCurrent);
    if (frame.brizagTask->timer >= frame.brizagTask->convergeStart + 6) {
        frame.brizagTask->ownerSlot = BATTLE_TASK_FREE;
    }
    if (g_BattleIsPaused != 0) {
        return;
    }
    frame.brizagTask->decay -= frame.brizagTask->decayStep;
    if (frame.brizagTask->decay < 0) {
        frame.brizagTask->decay = 0;
    }
    (frame.brizagTask->timer)++;
}

// Returns while paused. Counts one through nine emit eight BattleFx_MagicIce3MultiDirectedSpriteTask
// records each. Forms random direction components X/Z -2048 through 2047 and Y zero through -2047
// in separate locals, passes address of the first to NormalizeVectorFixed in place, then chooses
// radius from saved size arithmetic-halved plus rand remainder by its further half. Adds
// direction-scaled radius to saved X/Z, uses scaled Y directly without saved Y and copies sixteen
// bytes starting at that local into direction. Sets scale from 11200 times random
// 0xA00 through 0x1AFF shifted twelve and speed random 130 through 339. Retires at sixteen or
// later, then increments count.
// FUNCTION: FF7 0x0049ed0a
void __cdecl BattleFx_MagicIce3MultiSpawnDirectedSpritesTask(void)
{
    int half;
    int radiusVal;
    VECTOR rx;
    int randMul;
    int baseScale;
    int range;
    BattleFxMagicIce3MultiDirectedSprite *task;
    int stackWords; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    BattleFxDirectedSprite *pSprite;
    int i6;

    task = (BattleFxMagicIce3MultiDirectedSprite *)BATTLE_CURRENT_TASK_SLOT;
    if (g_BattleIsPaused != 0) {
        return;
    }
    if (task->frameIndex >= 1 && task->frameIndex <= 9) {
        half = task->size >> 1;
        range = half >> 1;
        baseScale = 0x2BC0;
        for (i6 = 0; i6 < 8; i6++) {
            pSprite = (BattleFxDirectedSprite *)BATTLE_NEW_TASK_SLOT(BattleFx_MagicIce3MultiDirectedSpriteTask);
            rx.vx = rand() % 4096 - 2048;
            rx.vy = -(rand() % 2048);
            rx.vz = rand() % 4096 - 2048;
            NormalizeVectorFixed(&rx, &rx);
            radiusVal = half + rand() % range;
            pSprite->posX = task->posX + (radiusVal * rx.vx >> 12);
            pSprite->posY = radiusVal * rx.vy >> 12;
            pSprite->posZ = task->posZ + (radiusVal * rx.vz >> 12);
            pSprite->direction = rx;
            randMul = rand() % 4352 + 2560;
            pSprite->scale = baseScale * randMul >> 12;
            pSprite->speed = rand() % 210 + 130;
        }
    }
    if (task->frameIndex >= 16) {
        task->ownerSlot = BATTLE_TASK_FREE;
    }
    (task->frameIndex)++;
}

// Per-frame handler for the current battle-effect slot at g_BattleHitLivewireEmitterRecords + g_BattleActiveTaskSlotIdx * 0x20.
// Copies the direction at record->direction into a scratch block from Gfx_GetPsxScratchpadPtr(0), as its velocity, gets
// the angle to g_BattleMagicIce3MultiUpVector with ComputeAngleBetweenVectors and builds the rotation with
// Gte_BuildAxisAngleMatrix, loads posX/posY/posZ from the record and one uniform scale from its scale,
// then ScaleMatrix, MultiplyMatrix against g_BattleCameraTransform, SetRotMatrix and SetTransMatrix. Row 4 of
// g_BattleMagicIce3MultiLoadedResTable goes to the spriteGroup and drawObj of g_BattleMagicIce3MultiSpriteDrawRequest and the sprite is submitted into
// g_BattleMagicIce3MultiDrawBufferCurrent; the slot retires with 0xFFFF in ownerSlot at frame 7. Unless g_BattleIsPaused is set it
// advances the position by the record speed times the direction vector, Q12 (>> 12), and
// increments the frame counter.
// FUNCTION: FF7 0x0049eee7
void __cdecl BattleFx_MagicIce3MultiDirectedSpriteTask(void)
{
    int theta;
    int spd;
    int unused; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    BattleFxDirectedSpriteState *work;
    BattleFxIce3MultiDirectedSprite *task;

    task = (BattleFxIce3MultiDirectedSprite *)BATTLE_CURRENT_TASK_SLOT;
    work = (BattleFxDirectedSpriteState *)Gfx_GetPsxScratchpadPtr(0);
    work->velocity = task->direction;
    theta = ComputeAngleBetweenVectors(&g_BattleMagicIce3MultiUpVector, &work->velocity, &work->axis);
    Gte_BuildAxisAngleMatrix(theta, &work->matrix, &work->axis);
    work->savedX = task->posX;
    work->savedY = task->posY;
    work->savedZ = task->posZ;
    work->newValue = task->scale;
    work->oldValue = work->newValue;
    work->olderValue = work->oldValue;
    ScaleMatrix(&work->matrix, &work->olderValue);
    MultiplyMatrix(&g_BattleCameraTransform, &work->matrix, &work->matrix);
    SetRotMatrix(&work->matrix);
    SetTransMatrix(&work->matrix);
    g_BattleMagicIce3MultiSpriteDrawRequest.frame = task->spriteFrame;
    g_BattleMagicIce3MultiSpriteDrawRequest.spriteGroup = (BattleFxSpriteGroup *)Gfx_ModelTableGetLoadedRecord(4, g_BattleMagicIce3MultiLoadedResTable);
    g_BattleMagicIce3MultiSpriteDrawRequest.drawObj = Gfx_ModelTableGetSpriteObject(4, g_BattleMagicIce3MultiLoadedResTable);
    g_BattleMagicIce3MultiDrawBufferCurrent = BattleFx_SubmitSpriteDraw(&g_BattleMagicIce3MultiSpriteDrawRequest, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleMagicIce3MultiDrawBufferCurrent);
    if (task->spriteFrame >= 7) {
        task->ownerSlot = BATTLE_TASK_FREE;
    }
    if (g_BattleIsPaused != 0) {
        return;
    }
    spd = task->speed;
    task->posX += (short)(spd * work->velocityX >> 12);
    task->posY += (short)(spd * work->velocityY >> 12);
    task->posZ += (short)(spd * work->velocityZ >> 12);
    (task->spriteFrame)++;
}

// Acquires scratch and two adjacent shared primitive buffers. Builds outer Y rotation from task
// field six, translation from global X/Z and task field four, composes g_BattleCameraTransform and
// builds inner Y rotation from the inner angle. Forms three starting points using width 0x1A and spacing
// 0x1C about radius 0x18; reads four colours through signed task table index 0x1E. From saved fade
// start shades them with (4096 divided by saved duration) times elapsed; otherwise first six counts
// shade by 4096 minus count times 0x2AA. Iterates signed segment count 0xA, repeatedly rotating the
// three points and carrying narrowed results forward. Projects two triangles for each pair of
// quads, captures three helper output pairs from each projection and computes symmetric segment
// weight using integer half-count as divisor. No projection/front-facing acceptance test appears.
// Writes paired gouraud quad coordinates/colours, uses retained lighting/interpolation helpers and
// sets distinct blend-factor quadruples before submitting both reused buffers. Saves first buffer
// pointer to g_BattleMagicIce3MultiDrawBufferCurrent. At saved lifetime retires before pause check.
// Unpaused changes outer angle only when old segment count reaches saved maximum, adds segment
// growth and clamps by lower-two test then saved maximum, then advances count.
// FUNCTION: FF7 0x0049f10e
void __cdecl BattleFx_MagicIce3MultiSpiralRibbonTask(void)
{
#pragma pack(push, 1)
    /* Locals by stack slot: see FRAME UNION in lib/codegen.h. */
    union {
        unsigned char storage[100];
        struct { unsigned char pad_to_2[0x2]; short tmpAngle; };
        struct { unsigned char pad_to_4[0x4]; int newAngle; };
        struct { unsigned char pad_to_8[0x8]; GfxProjectedVertexRecord *projRecordB; };
        struct { unsigned char pad_to_C[0xC]; GfxProjectedVertexRecord *projRecordA; };
        struct { unsigned char pad_to_10[0x10]; int projB2BlendB; };
        struct { unsigned char pad_to_14[0x14]; int projA1BlendB; };
        struct { unsigned char pad_to_18[0x18]; int projA0BlendB; };
        struct { unsigned char pad_to_1C[0x1C]; int projA2BlendA; };
        struct { unsigned char pad_to_20[0x20]; int projB2BlendA; };
        struct { unsigned char pad_to_24[0x24]; int projA1BlendA; };
        struct { unsigned char pad_to_28[0x28]; int projA0BlendA; };
        struct { unsigned char pad_to_2C[0x2C]; int projB1BlendB; };
        struct { unsigned char pad_to_30[0x30]; int projB0BlendB; };
        struct { unsigned char pad_to_34[0x34]; int projB1BlendA; };
        struct { unsigned char pad_to_38[0x38]; int projB0BlendA; };
        struct { unsigned char pad_to_3C[0x3C]; int projA2BlendB; };
        struct { unsigned char pad_to_40[0x40]; BattleFxSpiralRibbonTask *ribbonTask; };
        struct { unsigned char pad_to_44[0x44]; int halfCount; };
        struct { unsigned char pad_to_48[0x48]; BattleFxIce3MultiRibbonHead *ribbonTail; };
        struct { unsigned char pad_to_4C[0x4C]; int segmentCount; };
        struct { unsigned char pad_to_50[0x50]; int segmentIndex; };
        struct { unsigned char pad_to_54[0x54]; BattleFxIce3MultiRibbonHead *ribbonHead; };
        struct { unsigned char pad_to_5C[0x5C]; BattleFxSpiralRibbon *ribbonData; };
        struct { unsigned char pad_to_60[0x60]; int shadeWeight; };
    } frame;
#pragma pack(pop)

    frame.ribbonTask = (BattleFxSpiralRibbonTask *)BATTLE_CURRENT_TASK_SLOT;
    frame.ribbonData = (BattleFxSpiralRibbon *)Gfx_GetPsxScratchpadPtr(0);
    frame.ribbonHead = (BattleFxIce3MultiRibbonHead *)Gfx_GetPsxPacketScratchPtr();
    frame.ribbonData->outerAngleX = 0;
    frame.ribbonData->outerAngleY = frame.ribbonTask->outerAngleY;
    frame.ribbonData->outerAngleZ = 0;
    RotMatrixXYZ(&frame.ribbonData->outerAngleX, frame.ribbonData->outerMatrix);
    frame.ribbonData->outerTransX = g_BattleMagicIce3MultiCentroidPos.x;
    frame.ribbonData->outerTransY = frame.ribbonTask->posY;
    frame.ribbonData->outerTransZ = g_BattleMagicIce3MultiCentroidPos.z;
    MultiplyMatrix(&g_BattleCameraTransform, frame.ribbonData->outerMatrix, frame.ribbonData->outerMatrix);
    frame.ribbonData->innerAngleX = 0;
    frame.ribbonData->innerAngleY = frame.ribbonTask->innerAngleY;
    frame.ribbonData->innerAngleZ = 0;
    RotMatrixXYZ(&frame.ribbonData->innerAngleX, frame.ribbonData->innerMatrix);
    frame.ribbonData->pos0X = frame.ribbonTask->baseX;
    frame.ribbonData->pos0Y = 0;
    frame.ribbonData->pos0Z = 0;
    frame.ribbonData->pos1X = frame.ribbonTask->baseX - frame.ribbonTask->offsetX - frame.ribbonTask->offsetX;
    frame.ribbonData->pos1Y = -frame.ribbonTask->offsetY;
    frame.ribbonData->pos1Z = 0;
    frame.ribbonData->pos2X = frame.ribbonTask->baseX - frame.ribbonTask->offsetX;
    frame.ribbonData->pos2Y = frame.ribbonTask->offsetY;
    frame.ribbonData->pos2Z = 0;
    frame.ribbonData->colorBase = g_BattleMagicIce3MultiVertexColorLut[frame.ribbonTask->colorIndex];
    frame.ribbonData->colorPrimary = (&g_BattleMagicIce3MultiVertexColorLut[1])[frame.ribbonTask->colorIndex];
    frame.ribbonData->colorSecondary = (&g_BattleMagicIce3MultiVertexColorLut[2])[frame.ribbonTask->colorIndex];
    frame.ribbonData->colorTertiary = (&g_BattleMagicIce3MultiVertexColorLut[3])[frame.ribbonTask->colorIndex];
    if (frame.ribbonTask->frameCount >= frame.ribbonTask->startFrame) {
        frame.shadeWeight = 0x1000 / frame.ribbonTask->duration * (frame.ribbonTask->frameCount - frame.ribbonTask->startFrame);
        SetDrawColorRGB(0, 0, 0);
        Gfx_ShadePsxTriVertexColors((CVECTOR *)&frame.ribbonData->colorBase, (CVECTOR *)&frame.ribbonData->colorPrimary, (CVECTOR *)&frame.ribbonData->colorSecondary, frame.shadeWeight, (CVECTOR *)&frame.ribbonData->colorBase, (CVECTOR *)&frame.ribbonData->colorPrimary, (CVECTOR *)&frame.ribbonData->colorSecondary);
        Gfx_ShadePsxVertexColor((CVECTOR *)&frame.ribbonData->colorTertiary, frame.shadeWeight, (CVECTOR *)&frame.ribbonData->colorTertiary);
    } else if (frame.ribbonTask->frameCount < 6) {
        frame.shadeWeight = 0x1000 - frame.ribbonTask->frameCount * 682;
        SetDrawColorRGB(0, 0, 0);
        Gfx_ShadePsxTriVertexColors((CVECTOR *)&frame.ribbonData->colorBase, (CVECTOR *)&frame.ribbonData->colorPrimary, (CVECTOR *)&frame.ribbonData->colorSecondary, frame.shadeWeight, (CVECTOR *)&frame.ribbonData->colorBase, (CVECTOR *)&frame.ribbonData->colorPrimary, (CVECTOR *)&frame.ribbonData->colorSecondary);
        Gfx_ShadePsxVertexColor((CVECTOR *)&frame.ribbonData->colorTertiary, frame.shadeWeight, (CVECTOR *)&frame.ribbonData->colorTertiary);
    }
    *(Int32Value *)&frame.ribbonData->primColorA = *(Int32Value *)&frame.ribbonData->colorBase;
    *(Int32Value *)&frame.ribbonData->primColorB = *(Int32Value *)&frame.ribbonData->colorSecondary;
    frame.segmentCount = frame.ribbonTask->segmentCount;
    frame.halfCount = frame.segmentCount / 2;
    SetTransMatrix(frame.ribbonData->outerMatrix);
    for (frame.segmentIndex = 0; frame.segmentIndex < frame.segmentCount; frame.segmentIndex++) {
        frame.ribbonData->rotIn0 = frame.ribbonData->pos0;
        SetRotMatrix(frame.ribbonData->innerMatrix);
        Gfx_SetPendingVertexInput(&frame.ribbonData->rotIn0);
        Gfx_RotatePendingVectorByInstalledMatrix();
        frame.ribbonTail = (BattleFxIce3MultiRibbonHead *)(frame.ribbonHead + 1);
        frame.ribbonData->rotIn1 = frame.ribbonData->pos1;
        Gfx_ReadRotatedVector((GfxExecPosition *)&frame.ribbonData->baseX);
        Gfx_SetPendingVertexInput(&frame.ribbonData->rotIn1);
        Gfx_RotatePendingVectorByInstalledMatrix();
        frame.ribbonData->pos0X = frame.ribbonData->baseX;
        frame.ribbonData->pos0Y = frame.ribbonData->baseY;
        frame.ribbonData->pos0Z = frame.ribbonData->baseZ;
        frame.ribbonData->rotIn2 = frame.ribbonData->pos2;
        Gfx_ReadRotatedVector((GfxExecPosition *)&frame.ribbonData->baseX);
        Gfx_SetPendingVertexInput(&frame.ribbonData->rotIn2);
        Gfx_RotatePendingVectorByInstalledMatrix();
        frame.ribbonData->pos1X = frame.ribbonData->baseX;
        frame.ribbonData->pos1Y = frame.ribbonData->baseY;
        frame.ribbonData->pos1Z = frame.ribbonData->baseZ;
        Gfx_ReadRotatedVector((GfxExecPosition *)&frame.ribbonData->baseX);
        frame.ribbonData->pos2X = frame.ribbonData->baseX;
        frame.ribbonData->pos2Y = frame.ribbonData->baseY;
        frame.ribbonData->pos2Z = frame.ribbonData->baseZ;
        SetRotMatrix(frame.ribbonData->outerMatrix);
        RefreshGlobalTransformState();
        frame.ribbonData->projectedDepth = Gfx_ProjectTriangleToScreen(&frame.ribbonData->rotIn0, (SVECTOR *)&frame.ribbonData->pos0, (SVECTOR *)&frame.ribbonData->pos2, &frame.ribbonTail->vertex0, &frame.ribbonTail->vertex1, &frame.ribbonTail->vertex3, &frame.ribbonData->projectScratchA, &frame.ribbonData->projectScratchB);
        frame.projRecordA = (GfxProjectedVertexRecord *)Gfx_GetProjectedVertexRecord(0);
        frame.projA0BlendA = frame.projRecordA->blendFactorA;
        frame.projA0BlendB = frame.projRecordA->blendFactorB;
        frame.projRecordA = (GfxProjectedVertexRecord *)Gfx_GetProjectedVertexRecord(1);
        frame.projA1BlendA = frame.projRecordA->blendFactorA;
        frame.projA1BlendB = frame.projRecordA->blendFactorB;
        frame.projRecordA = (GfxProjectedVertexRecord *)Gfx_GetProjectedVertexRecord(2);
        frame.projA2BlendA = frame.projRecordA->blendFactorA;
        frame.projA2BlendB = frame.projRecordA->blendFactorB;
        if (frame.segmentIndex < frame.halfCount) {
            frame.shadeWeight = (frame.segmentIndex + 1 << 12) / frame.halfCount;
        } else {
            frame.shadeWeight = (frame.segmentCount - frame.segmentIndex << 12) / frame.halfCount;
        }
        frame.ribbonData->projectedDepth = Gfx_ProjectTriangleToScreen(&frame.ribbonData->rotIn1, (SVECTOR *)&frame.ribbonData->pos1, (SVECTOR *)&frame.ribbonData->rotIn2, &frame.ribbonHead->vertex0, &frame.ribbonHead->vertex1, &frame.ribbonTail->vertex2, &frame.ribbonData->projectScratchA, &frame.ribbonData->projectScratchB);
        frame.projRecordB = (GfxProjectedVertexRecord *)Gfx_GetProjectedVertexRecord(0);
        frame.projB0BlendA = frame.projRecordB->blendFactorA;
        frame.projB0BlendB = frame.projRecordB->blendFactorB;
        frame.projRecordB = (GfxProjectedVertexRecord *)Gfx_GetProjectedVertexRecord(1);
        frame.projB1BlendA = frame.projRecordB->blendFactorA;
        frame.projB1BlendB = frame.projRecordB->blendFactorB;
        frame.projRecordB = (GfxProjectedVertexRecord *)Gfx_GetProjectedVertexRecord(2);
        frame.projB2BlendA = frame.projRecordB->blendFactorA;
        frame.projB2BlendB = frame.projRecordB->blendFactorB;
        frame.ribbonHead->vertex2 = frame.ribbonTail->vertex0;
        frame.ribbonHead->vertex3 = frame.ribbonTail->vertex1;
        frame.ribbonHead->tag = frame.ribbonHead->tag & 0xFFFFFF | 0x8000000;
        ((BattleShatterPrimitive *)frame.ribbonHead)->command = 0x38;
        frame.ribbonTail->tag = frame.ribbonTail->tag & 0xFFFFFF | 0x8000000;
        ((BattleShatterPrimitive *)frame.ribbonTail)->command = 0x38;
        Gfx_ReadTransformOrderingDepth2(&frame.ribbonData->projectedDepth);
        SetDrawColorRGB(frame.ribbonData->primaryR, frame.ribbonData->primaryG, frame.ribbonData->primaryB);
        Gfx_SetPendingColorRgb((GfxPsxRgbColorIn *)&frame.ribbonData->colorBase);
        Gfx_SetPendingShadeWeight(frame.shadeWeight);
        Gfx_ShadePendingColor();
        frame.ribbonHead->color0 = frame.ribbonData->primColorA | 0x3A000000;
        frame.ribbonHead->color2 = frame.ribbonData->primColorB;
        frame.ribbonTail->color0 = frame.ribbonData->primColorB | 0x3A000000;
        frame.ribbonTail->color2 = frame.ribbonData->primColorA;
        Gfx_ReadPendingColorRgb((GfxPsxRgbColorIn *)&frame.ribbonData->primColorA);
        SetDrawColorRGB(frame.ribbonData->tertiaryR, frame.ribbonData->tertiaryG, frame.ribbonData->tertiaryB);
        Gfx_SetPendingColorRgb((GfxPsxRgbColorIn *)&frame.ribbonData->colorSecondary);
        Gfx_ShadePendingColor();
        frame.ribbonHead->color1 = frame.ribbonData->primColorA;
        frame.ribbonTail->color3 = frame.ribbonData->primColorA;
        Gfx_ReadPendingColorRgb((GfxPsxRgbColorIn *)&frame.ribbonData->primColorB);
        frame.ribbonHead->color3 = frame.ribbonData->primColorB;
        frame.ribbonTail->color1 = frame.ribbonData->primColorB;
        Gfx_SetBlendFactorQuad(*(float *)&frame.projB0BlendA, *(float *)&frame.projB0BlendB, *(float *)&frame.projB1BlendA, *(float *)&frame.projB1BlendB, *(float *)&frame.projA0BlendA, *(float *)&frame.projA0BlendB, *(float *)&frame.projA1BlendA, *(float *)&frame.projA1BlendB);
        Gfx_DrawPsxPrimitive(frame.ribbonHead);
        Gfx_SetBlendFactorQuad(*(float *)&frame.projA0BlendA, *(float *)&frame.projA0BlendB, *(float *)&frame.projA1BlendA, *(float *)&frame.projA1BlendB, *(float *)&frame.projB2BlendA, *(float *)&frame.projB2BlendB, *(float *)&frame.projA2BlendA, *(float *)&frame.projA2BlendB);
        Gfx_DrawPsxPrimitive(frame.ribbonTail);
    }
    g_BattleMagicIce3MultiDrawBufferCurrent = (int)frame.ribbonHead;
    if (frame.ribbonTask->frameCount >= frame.ribbonTask->endFrame) {
        frame.ribbonTask->ownerSlot = BATTLE_TASK_FREE;
    }
    if (g_BattleIsPaused != 0) {
        return;
    }
    if (frame.ribbonTask->segmentCount >= frame.ribbonTask->segmentLimit) {
        frame.ribbonTask->outerAngleY += frame.ribbonTask->outerAngleStepY;
    }
    frame.ribbonTask->segmentCount += frame.ribbonTask->segmentStep;
    if (frame.ribbonTask->segmentCount < 2) {
        frame.newAngle = 2;
    } else {
        if (frame.ribbonTask->segmentCount > frame.ribbonTask->segmentLimit) {
            frame.tmpAngle = frame.ribbonTask->segmentLimit;
        } else {
            frame.tmpAngle = frame.ribbonTask->segmentCount;
        }
        frame.newAngle = frame.tmpAngle;
    }
    frame.ribbonTask->segmentCount = *(short *)&frame.newAngle;
    (frame.ribbonTask->frameCount)++;
}
} /* extern "C" */
