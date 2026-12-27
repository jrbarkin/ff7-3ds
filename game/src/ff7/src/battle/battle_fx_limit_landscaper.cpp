// src/ff7/src/battle/battle_fx_limit_landscaper.cpp
// Limit Break [51] (Yuffie Lv 2-1): Landscaper (Japanese: 抜山蓋世, dev tag: "LIMIT2/GAISEI" / Gaisei)
// Original: unknown (no retail __FILE__ path names this TU)
// Contents: Gaisei limit effect: loads its resources, saves actor positions, and runs the timeline,
//   fragment and model tasks that scatter, morph and drop the actor's mesh fragments, plus the
//   flash and camera shake.

/* C++ TU (retail .cpp); extern "C" keeps C symbol linkage. */
#include "ff7/api/battle.h"
#include "ff7/battle_tasks.h"
#include "lib/api/graphics.h"
#include "ff7/api/menu.h"
#include "ff7/types/battle.h"
#include "ff7/types/battle_limit.h"
#include "lib/types/graphics.h"
#include "lib/codegen.h"
#include "lib/types/polygon.h"
#include "ff7/camera_script.h"
#include <stdlib.h>
#include <string.h>
#include "lib/api/sound.h"
#include "lib/enums/graphics.h"
extern "C" {

// clang-format off
// GLOBAL: FF7 0x007f9c58
int g_BattleLimitLandscaperResourceDef = 0x006400B1;
int g_BattleLimitLandscaperResourceDefHeadPtr[1] = {
    (int)((char *)&g_BattleFxLimitLandscaperResourceNames + 0x18)
};
// GLOBAL: FF7 0x007f9c60
int g_BattleLimitLandscaperResourceDefDataTail[23] EXE_DATA = {
    0x0, 0x0, 0x0, 0, (int)((char *)&g_BattleFxLimitLandscaperResourceNames + 0x24), 0x0,
    0x0, 0x0, 0, (int)((char *)&g_BattleFxLimitLandscaperResourceNames + 0x30), (int)((char *)&g_BattleFxLimitLandscaperResourceNames + 0x40), 0x0,
    0x0, 0, (int)((char *)&g_BattleFxLimitLandscaperResourceNames + 0x4c), (int)((char *)&g_BattleFxLimitLandscaperResourceNames + 0x5c), 0x0, 0x0,
    0, (int)((char *)&g_BattleFxLimitLandscaperResourceNames + 0x68), (int)((char *)&g_BattleFxLimitLandscaperResourceNames + 0x78), 0x0, 0x0
};
// GLOBAL: FF7 0x007f9cc0
struct BattleLimitLandscaperMeshSourceBlob1 g_BattleLimitLandscaperMeshSourceBlob1 EXE_DATA;
// GLOBAL: FF7 0x007fa600
struct BattleLimitLandscaperMeshSourceBlob2 g_BattleLimitLandscaperMeshSourceBlob2 EXE_DATA;
unsigned char g_rawData_007fa82c[4] = {0x00, 0x00, 0x20, 0x00};
// GLOBAL: FF7 0x007fa830
unsigned char g_rawData_007fa830[2256] EXE_DATA;
// The mesh the fragment morph draws: blended each frame from the two source meshes.
// GLOBAL: FF7 0x007fb100
struct BattleLimitLandscaperMeshWorkingBlob g_BattleLimitLandscaperMeshWorkingBlob EXE_DATA;
// GLOBAL: FF7 0x007fba3c
int g_BattleLimitLandscaperOffscreenSlot = (-1);
// GLOBAL: FF7 0x007fba40
int g_BattleLimitLandscaperScaleFactor1[2] EXE_DATA;
// GLOBAL: FF7 0x007fba48
int g_BattleLimitLandscaperScaleFactor2[2] EXE_DATA;
// GLOBAL: FF7 0x007fba50
unsigned char g_BattleLimitLandscaperBaseDistance[8] EXE_DATA;
// GLOBAL: FF7 0x007fba58
struct BattleLimitLandscaperDrawRequest1 g_BattleLimitLandscaperDrawRequest1 EXE_DATA;
// GLOBAL: FF7 0x007fba78
struct BattleLimitLandscaperDrawRequest2 g_BattleLimitLandscaperDrawRequest2 EXE_DATA;
// clang-format on
// The rest of the animated sprite's draw request, whose texture and CLUT are
// g_BattleLimitLandscaperDrawRequest2.frameTable/spriteData: colour and primitive code, frame, flags.
typedef struct {
    unsigned char colour[4];
    short frameIndex;
    short flags;
} BattleLimitGaiseiSpriteTail;
// clang-format off
// GLOBAL: FF7 0x007fba88
BattleLimitGaiseiSpriteTail g_BattleLimitLandscaperColorVector EXE_DATA;
// The model draw requests of the growing and shrinking model tasks: the growing task's whole
// header, then the shrinking task's model, flags and fade level (its state flags follow in the next
// object).
typedef struct {
    BattleFxModelDrawHead growDraw;
    int shrinkModelGroup;
    int shrinkFlags;
    short shrinkUvScroll;
    short shrinkFadeLevel;
} BattleLimitGaiseiModelDraws;
// GLOBAL: FF7 0x007fba90
BattleLimitGaiseiModelDraws g_BattleLimitLandscaperTransformMatrix EXE_DATA;
unsigned char g_rawData_007fbaac[4] = {0x20, 0x00, 0x00, 0x00};
// GLOBAL: FF7 0x007fbab0
unsigned char g_BattleLimitLandscaperSpriteRequest[16] EXE_DATA;
// GLOBAL: FF7 0x007fbac0
unsigned char g_rawData_007fbac0[8] EXE_DATA;
// The mesh descriptor of g_BattleLimitLandscaperMeshWorkingBlob that the mesh draws take.
// GLOBAL: FF7 0x007fbac8
BattleFxLandscaperMesh g_BattleLimitLandscaperMesh EXE_DATA = {(int)&g_BattleLimitLandscaperMeshWorkingBlob, 0, {0, 0}, 0, 0};
// GLOBAL: FF7 0x007fbad8
short g_BattleLimitLandscaperTintColor1[2] = {0x340, 0};
// GLOBAL: FF7 0x007fbadc
short g_BattleLimitLandscaperTintColor2[2] = {0x100, 0x100};
// GLOBAL: FF7 0x007fbae0
short g_BattleLimitLandscaperModelPointers[4] EXE_DATA;
// GLOBAL: FF7 0x007fbae8
unsigned char g_BattleFxLimitLandscaperResourceNames[128] EXE_DATA;
// GLOBAL: FF7 0x00aaf198
struct BattleLimitLandscaperFragmentRecords g_BattleLimitLandscaperFragmentRecords = {0};
// GLOBAL: FF7 0x00aaf538
short g_BattleLimitLandscaperFlashLevel = 0;
unsigned char g_bssPad_00aaf53c[4] = {0};
// The fall position of each of the 112 fragments; BattleFx_LimitLandscaperUpdateFragmentPositions
// advances each one by the matching velocity in g_BattleLimitLandscaperFragmentRecords.
// GLOBAL: FF7 0x00aaf540
struct BattleLimitLandscaperFallState g_BattleLimitLandscaperActorFallData[112] = {0};
// GLOBAL: FF7 0x00aaf8c0
struct BattleLimitLandscaperCenterXY g_BattleLimitLandscaperCenter = {0};
// GLOBAL: FF7 0x00aaf8c4
short g_BattleLimitLandscaperCenterZ = 0;
// GLOBAL: FF7 0x00aaf8c8
int g_BattleLimitLandscaperDrawListHead = 0;
// GLOBAL: FF7 0x00aaf8cc
short g_BattleLimitLandscaperTargets = 0;
// For each of the ten actors, the index of the nearest point of g_BattleLimitLandscaperMeshWorkingBlob.
// GLOBAL: FF7 0x00aaf8d0
short g_BattleLimitLandscaperTargetPositions[12] = {0};
// Where each of the ten actors stood when the effect began; posY is the floor its fall stops at.
// GLOBAL: FF7 0x00aaf8e8
BattleLimitLandscaperSavedPosition g_BattleLimitLandscaperTargetSavePositions[10] = {0};
// GLOBAL: FF7 0x00aaf938
struct GfxTableCursor *g_BattleLimitLandscaperResTable = 0;
unsigned char g_bssPad_00aaf93c[4] = {0};
// GLOBAL: FF7 0x00aaf940
int g_BattleLimitLandscaperGrowAngles = 0;
unsigned char g_bssPad_00aaf944[4] = {0};
// GLOBAL: FF7 0x00aaf948
int g_BattleLimitLandscaperShrinkAngles = 0;
unsigned char g_bssPad_00aaf94c[4] = {0};
// GLOBAL: FF7 0x00aaf950
struct GfxRotationAngles2 g_BattleLimitLandscaperRotation = {0};
// GLOBAL: FF7 0x00aaf958
int g_BattleLimitLandscaperCentroid = 0;
unsigned char g_bssPad_00aaf95c[4] = {0};
// clang-format on

#pragma intrinsic(memset)

// When the scene pointer is nonzero and g_BattleLimitLandscaperResTable is zero, initializes a local
// resource record with default duration, clears its first field and builds the LIMIT2/GAISEI path
// into its field eight. Calls Gfx_LoadModelTableIfAbsent with type five, descriptor
// g_BattleLimitLandscaperResourceDef, the local record, cache g_BattleLimitLandscaperResTable and scene
// field 0x4C. Otherwise does nothing. The resource helpers determine allocation and failure
// behavior.
// FUNCTION: FF7 0x004943e0
void __cdecl BattleFx_LimitLoadResLandscaper(void)
{
    GfxModelTableBank *sceneContext;
    GfxResourceRequest record;
    int typeId;
    char pathOut[200];
    GfxResourceRequest *request;
    int descriptor;

    if (g_pBattle3dScene != 0 && g_BattleLimitLandscaperResTable == 0) {
        typeId = 5;
        descriptor = (int)&g_BattleLimitLandscaperResourceDef;
        sceneContext = (GfxModelTableBank *)(g_pBattle3dScene->modelTableBank);
        request = &record;
        Gfx_InitResourceRequest(request);
        request->groupTag = 0;
        // STRING: FF7 0x007fbb68
        request->resourcePath = BattleFx_BuildResourcePath("LIMIT2/GAISEI", pathOut);
        Gfx_LoadModelTableIfAbsent(typeId, descriptor, request, &g_BattleLimitLandscaperResTable, sceneContext);
    }
}

#pragma intrinsic(memcpy)
// Copies 0x93C bytes from g_BattleLimitLandscaperMeshSourceBlob1 to g_BattleLimitLandscaperMeshWorkingBlob, sets g_BattleLimitLandscaperFlashLevel to 0x80, loads Gaisei
// resources, calls BattleFx_LimitBeginLandscaper with both arguments, and returns zero.
// FUNCTION: FF7 0x00494470
int __cdecl BattleFx_LimitEnterLandscaper(int targetMask, int actorIdx)
{
    memcpy(&g_BattleLimitLandscaperMeshWorkingBlob, &g_BattleLimitLandscaperMeshSourceBlob1, 2364);
    g_BattleLimitLandscaperFlashLevel = 0x80;
    BattleFx_LimitLoadResLandscaper();
    BattleFx_LimitBeginLandscaper(targetMask, actorIdx);
    return 0;
}
#pragma function(memcpy)

// Stores the target mask, allocates BattleFx_LimitLandscaperTimelineTask with the actor's bone position,
// computes the targets' centroid into g_BattleLimitLandscaperCenter with X cleared, saves it (with
// g_BattleLimitLandscaperCenterZ) in g_BattleLimitLandscaperFragmentRecords.centerXSaved..centerZSaved, and calls
// BattleFx_LimitLandscaperSaveActorPositionsFindNearestPoint then
// BattleFx_LimitLandscaperInitFragmentTable.
// FUNCTION: FF7 0x004944aa
void __cdecl BattleFx_LimitBeginLandscaper(int targetMask, int actorIdx)
{
    BattleFxLandscaperTimeline *slot;

    g_BattleLimitLandscaperTargets = targetMask;
    slot = (BattleFxLandscaperTimeline *)BATTLE_NEW_TASK_SLOT(BattleFx_LimitLandscaperTimelineTask);
    slot->level = actorIdx;
    Battle_GetBoneWorldPos(actorIdx, g_BattleActorRecords[actorIdx].targetBone, &slot->posX);
    Battle_GetActorMaskCentroid(targetMask, (short *)&g_BattleLimitLandscaperCenter);
    (g_BattleLimitLandscaperCenter.posX) = 0;
    g_BattleLimitLandscaperFragmentRecords.centerXSaved = (g_BattleLimitLandscaperCenter.posX);
    g_BattleLimitLandscaperFragmentRecords.centerYSaved = g_BattleLimitLandscaperCenter.posY;
    g_BattleLimitLandscaperFragmentRecords.centerZSaved = g_BattleLimitLandscaperCenterZ;
    BattleFx_LimitLandscaperSaveActorPositionsFindNearestPoint();
    BattleFx_LimitLandscaperInitFragmentTable();
}

// For ten actors saves their three position shorts into eight-byte records at
// g_BattleLimitLandscaperTargetSavePositions, leaving each padding short unchanged. Subtracts
// g_BattleLimitLandscaperCenter.posX and g_BattleLimitLandscaperCenterZ from actor X/Z and scans g_BattleLimitLandscaperMeshWorkingBlob.ptr
// eight-byte points, with signed-short count g_BattleLimitLandscaperMeshWorkingBlob divided by eight.
// Chooses the first strictly smallest unsigned comparison of squared X/Z distance and stores its
// index at g_BattleLimitLandscaperTargetPositions. Actor Y is read then cleared locally and point Y is
// read but neither affects selection. Empty/nonpositive scans leave index zero.
// FUNCTION: FF7 0x00494551
void __cdecl BattleFx_LimitLandscaperSaveActorPositionsFindNearestPoint(void)
{
    short best;
    int zzDist;
    int unusedSpace; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    int padEntry; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    short pIdx;
    short actorSlot;
    int vertY;
    int padField; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    int ax6;
    int actorY;
    int activeActorZ;
    short pointCount;
    int tableAddr;
    int unused; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    Vec3sPacked *pointPtr;
    int xxDist;
    int ptZ;
    int pointX;
    int padHole; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    int minDist;

    pointCount = (g_BattleLimitLandscaperMeshWorkingBlob.progress) / 8;
    tableAddr = (int)&g_BattleLimitLandscaperMeshWorkingBlob.ptr;
    for (actorSlot = 0; actorSlot < 10; actorSlot++) {
        g_BattleLimitLandscaperTargetSavePositions[actorSlot].posX = g_BattleActorRecords[actorSlot].posX;
        g_BattleLimitLandscaperTargetSavePositions[actorSlot].posY = g_BattleActorRecords[actorSlot].posY;
        g_BattleLimitLandscaperTargetSavePositions[actorSlot].posZ = g_BattleActorRecords[actorSlot].posZ;
        ax6 = g_BattleActorRecords[actorSlot].posX;
        actorY = g_BattleActorRecords[actorSlot].posY;
        activeActorZ = g_BattleActorRecords[actorSlot].posZ;
        ax6 -= (g_BattleLimitLandscaperCenter.posX);
        actorY = 0;
        activeActorZ -= g_BattleLimitLandscaperCenterZ;
        minDist = 0xFFFFFFFF;
        best = 0;
        for (pIdx = 0; pIdx < pointCount; pIdx++) {
            pointPtr = (Vec3sPacked *)(tableAddr + (pIdx << 2) * 2);
            pointX = pointPtr->vx;
            vertY = pointPtr->vy;
            ptZ = pointPtr->vz;
            pointX -= ax6;
            ptZ -= activeActorZ;
            xxDist = pointX * pointX;
            zzDist = ptZ * ptZ;
            if ((unsigned int)minDist > (unsigned int)(xxDist + zzDist)) {
                minDist = xxDist + zzDist;
                best = pIdx;
            }
        }
        g_BattleLimitLandscaperTargetPositions[actorSlot] = best;
    }
}

// Clears three position words for each of 112 g_BattleLimitLandscaperActorFallData entries and generates a random cone
// vector with arguments -200 and 100 into the matching g_BattleLimitLandscaperFragmentRecords row.
// FUNCTION: FF7 0x00494705
void __cdecl BattleFx_LimitLandscaperInitFragmentTable(void)
{
    int padSlot[2]; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    short r;

    for (r = 0; r < 112; r++) {
        g_BattleLimitLandscaperActorFallData[r].posX = 0;
        g_BattleLimitLandscaperActorFallData[r].posY = 0;
        g_BattleLimitLandscaperActorFallData[r].fallPosition = 0;
        BattleFx_MakeRandomConeVector(0xFFFFFF38, 100, (short *)&g_BattleLimitLandscaperFragmentRecords.velocities[r]);
    }
}

// Returns while paused. At count 32 schedules BattleFx_LimitLandscaperTravelingSpriteEmitterTask from
// saved position with velocity toward g_BattleLimitLandscaperCenter.posX, .posY and
// g_BattleLimitLandscaperCenterZ divided by ten, dispatches
// 0x175 with saved level and allocates BattleFx_LimitLandscaperCameraShakeTask. At 42 schedules
// BattleFx_LimitLandscaperGrowingModelTask and BattleFx_LimitLandscaperShrinkingModelTask at that global
// point, allocates BattleFx_LimitLandscaperFlashShakeTask and dispatches 0xFA. At 56 copies screen
// origin into g_BattleLimitLandscaperTintColor1, sets both dimensions (g_BattleLimitLandscaperTintColor2) to 0x100 for mode two or 0x80
// otherwise and calls BattleFx_LimitLandscaperQueueStageOffscreenRequests. At 57 schedules
// BattleFx_LimitLandscaperFragmentMorphTask there and dispatches 0x1AC. Advances count and on exactly
// 112 retires, releases each nonnegative offscreen slot in g_BattleLimitLandscaperOffscreenSlot and
// g_BattleLimitLandscaperScaleFactor1 and resets it to -1.
// FUNCTION: FF7 0x00494773
void __cdecl BattleFx_LimitLandscaperTimelineTask(void)
{
    int padSlot[2]; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    int colorMask;
    int width;
    int unusedSpace[9]; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    int textureU;
    int leftEdge;
    BattleLimitLandscaperTimeline *newTaskPtr;
    int unusedField[3]; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    BattleFxLandscaperTimeline *taskPtr;
    int sourceV;
    int topEdge;
    int rotation;
    int height;

    taskPtr = (BattleFxLandscaperTimeline *)BATTLE_CURRENT_TASK_SLOT;
    if (g_BattleIsPaused != 0) {
        return;
    }
    if (DEAD_IN_RETAIL != 0) {
        leftEdge = g_BattleLimitLandscaperCentroid % 512;
        g_BattleLimitLandscaperCentroid++;
        topEdge = 100;
        width = 256;
        height = 256;
        textureU = 0;
        sourceV = 0;
        rotation = 0;
        colorMask = 0xFFFFFFFF;
        if (Battle3d_GetOffscreenRenderObject(g_BattleLimitLandscaperOffscreenSlot) != 0) {
            Gfx_EmitPsxTexturedSpriteQuad(leftEdge, topEdge, width, height, textureU, sourceV, rotation, FLOAT_ONE_BITS, colorMask, 0, (GfxPsxSpriteQuadState *)Battle3d_GetOffscreenRenderObject(g_BattleLimitLandscaperOffscreenSlot));
        }
    }
    if (taskPtr->step == 32) {
        newTaskPtr = (BattleLimitLandscaperTimeline *)BATTLE_NEW_TASK_SLOT(BattleFx_LimitLandscaperTravelingSpriteEmitterTask);
        newTaskPtr->posX = taskPtr->posX;
        newTaskPtr->posY = taskPtr->posY;
        newTaskPtr->posZ = taskPtr->posZ;
        newTaskPtr->posXStep = ((g_BattleLimitLandscaperCenter.posX) - taskPtr->posX) / 10;
        newTaskPtr->posYStep = (g_BattleLimitLandscaperCenter.posY - taskPtr->posY) / 10;
        newTaskPtr->posZStep = (g_BattleLimitLandscaperCenterZ - taskPtr->posZ) / 10;
        Battle_PlaySfxPannedToActor(0x175, (short)taskPtr->level, 0x40);
        Battle_AllocateResourceSlot(BattleFx_LimitLandscaperCameraShakeTask);
    }
    if (taskPtr->step == 42) {
        newTaskPtr = (BattleLimitLandscaperTimeline *)BATTLE_NEW_TASK_SLOT(BattleFx_LimitLandscaperGrowingModelTask);
        newTaskPtr->posX = (g_BattleLimitLandscaperCenter.posX);
        newTaskPtr->posY = g_BattleLimitLandscaperCenter.posY;
        newTaskPtr->posZ = g_BattleLimitLandscaperCenterZ;
        newTaskPtr = (BattleLimitLandscaperTimeline *)BATTLE_NEW_TASK_SLOT(BattleFx_LimitLandscaperShrinkingModelTask);
        newTaskPtr->posX = (g_BattleLimitLandscaperCenter.posX);
        newTaskPtr->posY = g_BattleLimitLandscaperCenter.posY;
        newTaskPtr->posZ = g_BattleLimitLandscaperCenterZ;
        Battle_AllocateResourceSlot(BattleFx_LimitLandscaperFlashShakeTask);
        Battle_PlaySfxPannedToActor(0xFA, -1, 0x40);
    }
    if (taskPtr->step == 56) {
        if (g_BattleUiScalingMode != 2) {
            g_BattleLimitLandscaperTintColor1[0] = *(short *)&g_BattleViewportOriginX;
            g_BattleLimitLandscaperTintColor1[1] = *(short *)&g_BattleViewportOriginY;
            g_BattleLimitLandscaperTintColor2[1] = 0x80;
            g_BattleLimitLandscaperTintColor2[0] = g_BattleLimitLandscaperTintColor2[1];
        } else {
            g_BattleLimitLandscaperTintColor1[0] = *(short *)&g_BattleViewportOriginX;
            g_BattleLimitLandscaperTintColor1[1] = *(short *)&g_BattleViewportOriginY;
            g_BattleLimitLandscaperTintColor2[1] = 0x100;
            g_BattleLimitLandscaperTintColor2[0] = g_BattleLimitLandscaperTintColor2[1];
        }
        BattleFx_LimitLandscaperQueueStageOffscreenRequests(g_BattleLimitLandscaperModelPointers, (BattleFxScreenRect *)g_BattleLimitLandscaperTintColor1);
    }
    if (taskPtr->step == 57) {
        newTaskPtr = (BattleLimitLandscaperTimeline *)BATTLE_NEW_TASK_SLOT(BattleFx_LimitLandscaperFragmentMorphTask);
        newTaskPtr->posX = (g_BattleLimitLandscaperCenter.posX);
        newTaskPtr->posY = g_BattleLimitLandscaperCenter.posY;
        newTaskPtr->posZ = g_BattleLimitLandscaperCenterZ;
        Battle_PlaySfxPannedToActor(0x1AC, -1, 0x40);
    }
    (taskPtr->step)++;
    if (taskPtr->step == 112) {
        taskPtr->ownerSlot = BATTLE_TASK_FREE;
        if (g_BattleLimitLandscaperOffscreenSlot >= 0) {
            Battle3d_ReleaseOffscreenSlot(g_BattleLimitLandscaperOffscreenSlot);
            g_BattleLimitLandscaperOffscreenSlot = 0xFFFFFFFF;
        }
        if (g_BattleLimitLandscaperScaleFactor1[0] >= 0) {
            Battle3d_ReleaseOffscreenSlot(g_BattleLimitLandscaperScaleFactor1[0]);
            g_BattleLimitLandscaperScaleFactor1[0] = 0xFFFFFFFF;
        }
    }
}

// Builds and scales a packed local matrix from g_BattleLimitLandscaperScaleFactor2 and
// g_BattleLimitLandscaperBaseDistance, sets translation from
// g_BattleLimitLandscaperFragmentRecords.centerXSaved/.centerZSaved and the second short of arg1, then
// installs it. When scene and its first pointer are nonzero, independently acquires two offscreen
// requests for stage part one, copying the matrix as transposed float form and four signed viewport
// shorts from arg2. Both set pageFillEnabled, pageFillStepX and pageFillStepY to one and renderKind
// to four; blendMode is four in the first and one in the second. Saves each successful request's
// slotIndex into g_BattleLimitLandscaperOffscreenSlot and g_BattleLimitLandscaperScaleFactor1 respectively. Failed acquisitions leave their global slot
// unchanged and do not prevent the second attempt. The matrix is installed before the scene pointer
// is checked.
// FUNCTION: FF7 0x00494b35
void __cdecl BattleFx_LimitLandscaperQueueStageOffscreenRequests(short *modelPointers, BattleFxScreenRect *viewport)
{
#pragma pack(push, 1)
    /* Locals by stack slot: see FRAME UNION in lib/codegen.h. */
    union {
        unsigned char storage[52];
        int stageId;
        struct { unsigned char pad_to_4[0x4]; GfxOffscreenRequest *request; };
        struct { unsigned char pad_to_8[0x8]; PsxMatrix gaiseiMatrix; };
    } frame;
#pragma pack(pop)

    RotMatrixXYZ(g_BattleLimitLandscaperScaleFactor2, &frame.gaiseiMatrix);
    ScaleMatrix(&frame.gaiseiMatrix, &g_BattleLimitLandscaperBaseDistance);
    frame.gaiseiMatrix.t[0] = g_BattleLimitLandscaperFragmentRecords.centerXSaved;
    frame.gaiseiMatrix.t[1] = g_BattleLimitLandscaperFragmentRecords.centerZSaved;
    frame.gaiseiMatrix.t[2] = modelPointers[1];
    SetRotMatrix(&frame.gaiseiMatrix);
    SetTransMatrix(&frame.gaiseiMatrix);
    if (g_pBattle3dScene != 0 && g_pBattle3dScene->stageId != 0) {
        frame.stageId = g_pBattle3dScene->stageId;
        frame.request = (GfxOffscreenRequest *)Battle3d_AcquireOffscreenRequest();
        if (frame.request != 0) {
            frame.request->kind = 1;
            frame.request->mesh = (int)BattleStage_GetPartMesh(1, (Battle3dStageRecord *)frame.stageId);
            GtePsxMatrixToFloat4x4Transposed(&frame.gaiseiMatrix, (char *)frame.request + 0x88);
            frame.request->pageFillEnabled = 1;
            frame.request->renderKind = 4;
            frame.request->blendMode = BLEND_NONE;
            frame.request->viewportX = viewport->x;
            frame.request->viewportY = viewport->y;
            frame.request->viewportW = viewport->width;
            frame.request->viewportH = viewport->height;
            frame.request->pageFillStepX = 1;
            frame.request->pageFillStepY = 1;
            g_BattleLimitLandscaperOffscreenSlot = frame.request->slotIndex;
        }
        frame.request = (GfxOffscreenRequest *)Battle3d_AcquireOffscreenRequest();
        if (frame.request != 0) {
            frame.request->kind = 1;
            frame.request->mesh = (int)BattleStage_GetPartMesh(1, (Battle3dStageRecord *)frame.stageId);
            GtePsxMatrixToFloat4x4Transposed(&frame.gaiseiMatrix, (char *)frame.request + 0x88);
            frame.request->pageFillEnabled = 1;
            frame.request->renderKind = 4;
            frame.request->blendMode = BLEND_ADDITIVE;
            frame.request->viewportX = viewport->x;
            frame.request->viewportY = viewport->y;
            frame.request->viewportW = viewport->width;
            frame.request->viewportH = viewport->height;
            frame.request->pageFillStepX = 1;
            frame.request->pageFillStepY = 1;
            g_BattleLimitLandscaperScaleFactor1[0] = frame.request->slotIndex;
        }
    }
}

// Returns while paused, advances task XYZ by saved velocity and emits two
// BattleFx_LimitLandscaperAnimatedSpriteTask records at the new position with velY zero and
// variants zero/one. Emits one BattleFx_LimitLandscaperBouncingSpriteTask at new X/Z with Y zero,
// random low-twelve-bit angle giving X/Z velocity of cosine/sine times hundred shifted twelve, Y
// velocity expressed as negative rand remainder modulo 200 minus hundred and variant zero through
// two. Advances count and retires on exactly ten.
// FUNCTION: FF7 0x00494d62
void __cdecl BattleFx_LimitLandscaperTravelingSpriteEmitterTask(void)
{
    BattleFxLandscaperEmitter *taskPtr;
    short angle;
    short i;
    BattleFxLimitLandscaperSprite *pSprite;

    taskPtr = (BattleFxLandscaperEmitter *)BATTLE_CURRENT_TASK_SLOT;
    if (g_BattleIsPaused != 0) {
        return;
    }
    taskPtr->posX += taskPtr->velX;
    taskPtr->posY += taskPtr->velY;
    taskPtr->posZ += taskPtr->velZ;
    for (i = 0; i < 2; i++) {
        pSprite = (BattleFxLimitLandscaperSprite *)BATTLE_NEW_TASK_SLOT(BattleFx_LimitLandscaperAnimatedSpriteTask);
        pSprite->posX = taskPtr->posX;
        pSprite->posY = taskPtr->posY;
        pSprite->posZ = taskPtr->posZ;
        pSprite->velY = 0;
        pSprite->spriteKind = i;
    }
    pSprite = (BattleFxLimitLandscaperSprite *)BATTLE_NEW_TASK_SLOT(BattleFx_LimitLandscaperBouncingSpriteTask);
    pSprite->posX = taskPtr->posX;
    pSprite->posZ = taskPtr->posZ;
    pSprite->posY = 0;
    angle = rand() % 0x1000;
    pSprite->velX = CosFixed(angle) * 0x64 >> 12;
    pSprite->velZ = SinFixed(angle) * 0x64 >> 12;
    pSprite->velY = -rand() % 200 - 100;
    pSprite->spriteKind = rand() % 3;
    (taskPtr->step)++;
    if (taskPtr->step == 10) {
        taskPtr->ownerSlot = BATTLE_TASK_FREE;
    }
}

// Refreshes Gaisei resource field four and clears three local matrix rotation rows. Uses intensity
// eight below count 22, otherwise thirty minus count. Transforms task position through
// g_BattleCameraTransform, constructs diagonal 0x800 rotation with saved Z angle and concatenates
// the matrices before installing. Writes variant, equal colour bytes intensity shifted four and
// command 0x2C when intensity is eight or 0x2E otherwise, then submits into
// g_BattleCurrentOrderingTable plus 0x70 with shift twelve. Returns after drawing while paused.
// Unpaused advances XYZ by velocity; when Y becomes positive clamps Y zero and reverses Y velocity,
// then adds twenty to it, advances Z angle by 0x200 and count, retiring on exactly thirty. It draws
// before it moves, the bounce is not damped and the lifetime test is an equality.
// FUNCTION: FF7 0x00494f26
void __cdecl BattleFx_LimitLandscaperBouncingSpriteTask(void)
{
#pragma pack(push, 1)
    /* Locals by stack slot: see FRAME UNION in lib/codegen.h. */
    union {
        unsigned char storage[92];
        int intensity;
        struct { unsigned char pad_to_4[0x4]; SVECTOR rotAngleX; };
        struct { unsigned char pad_to_C[0xC]; PsxMatrix rotMatrix; };
        struct { unsigned char pad_to_2C[0x2C]; short intensityCopy; };
        struct { unsigned char pad_to_30[0x30]; PsxMatrix localMatrix; };
        struct { unsigned char pad_to_50[0x50]; short rowIndex; };
        struct { unsigned char pad_to_54[0x54]; int screenDepth; };
        struct { unsigned char pad_to_58[0x58]; BattleFxLimitLandscaperSprite *sprite; };
    } frame;
#pragma pack(pop)

    frame.sprite = (BattleFxLimitLandscaperSprite *)BATTLE_CURRENT_TASK_SLOT;
    g_BattleLimitLandscaperDrawRequest1.gaiseiDrawReq1Resource = Gfx_ModelTableGetLoadedRecord(4, g_BattleLimitLandscaperResTable);
    g_BattleLimitLandscaperDrawRequest1.gaiseiDrawReq1Handle = Gfx_ModelTableGetSpriteObject(4, g_BattleLimitLandscaperResTable);
    for (frame.rowIndex = 0; frame.rowIndex < 3; frame.rowIndex++) {
        frame.localMatrix.m[2][frame.rowIndex] = 0;
        frame.localMatrix.m[1][frame.rowIndex] = 0;
        frame.localMatrix.m[0][frame.rowIndex] = 0;
    }
    if (frame.sprite->frame < 22) {
        frame.intensity = 8;
    } else {
        frame.intensity = 0x1E - frame.sprite->frame;
    }
    frame.intensityCopy = *(short *)&frame.intensity;
    frame.rotAngleX.vy = 0;
    frame.rotAngleX.vx = frame.rotAngleX.vy;
    frame.rotAngleX.vz = frame.sprite->angle;
    SetRotMatrix(&g_BattleCameraTransform);
    SetTransMatrix(&g_BattleCameraTransform);
    RotTransPoint((SVECTOR *)&frame.sprite->posX, frame.localMatrix.t, &frame.screenDepth);
    frame.localMatrix.m[2][2] = 0x800;
    frame.localMatrix.m[1][1] = frame.localMatrix.m[2][2];
    frame.localMatrix.m[0][0] = frame.localMatrix.m[1][1];
    RotMatrix(&frame.rotAngleX, &frame.rotMatrix);
    ConcatMatrixIntoFirst(&frame.localMatrix, &frame.rotMatrix);
    SetRotMatrix(&frame.localMatrix);
    SetTransMatrix(&frame.localMatrix);
    g_BattleLimitLandscaperDrawRequest2.kind = frame.sprite->spriteKind;
    g_BattleLimitLandscaperDrawRequest2.code = (frame.intensityCopy - 8 != 0 ? 2 : 0) + 0x2C;
    g_BattleLimitLandscaperDrawRequest2.colorB = frame.intensityCopy << 4;
    g_BattleLimitLandscaperDrawRequest2.colorG = g_BattleLimitLandscaperDrawRequest2.colorB;
    (g_BattleLimitLandscaperDrawRequest2.colorR) = g_BattleLimitLandscaperDrawRequest2.colorG;
    g_BattleOverlayDrawListHead = BattleFx_SubmitSpriteDraw(&g_BattleLimitLandscaperDrawRequest1.gaiseiDrawReq1Resource, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleOverlayDrawListHead);
    if (g_BattleIsPaused != 0) {
        return;
    }
    frame.sprite->posX += frame.sprite->velX;
    frame.sprite->posY += frame.sprite->velY;
    frame.sprite->posZ += frame.sprite->velZ;
    if (frame.sprite->posY > 0) {
        frame.sprite->posY = 0;
        frame.sprite->velY *= -1;
    }
    frame.sprite->velY += 20;
    frame.sprite->angle += 0x200 /* 45 deg */;
    (frame.sprite->frame)++;
    if (frame.sprite->frame == 30) {
        frame.sprite->ownerSlot = BATTLE_TASK_FREE;
    }
}

// Per-frame sprite handler for the current effect slot. Installs a billboard matrix for the slot's
// position at scale 0x2000, picks table index {2,3}[tableIndex] to fill
// g_BattleLimitLandscaperDrawRequest2.frameTable/.spriteData from
// Gfx_ModelTableGetLoadedRecord/Gfx_ModelTableGetSpriteObject on the table g_BattleLimitLandscaperResTable,
// copies the frame counter into g_BattleLimitLandscaperColorVector and submits the sprite into the
// packet cursor g_BattleLimitLandscaperDrawListHead. Unless g_BattleIsPaused is set it adds velY to
// posY, and when frameTable is non-null advances the frame counter and retires the slot once it
// reaches the frame count in the frame table.
// FUNCTION: FF7 0x004951a0
void __cdecl BattleFx_LimitLandscaperAnimatedSpriteTask(void)
{
    BattleFxLimitLandscaperSpriteState *taskPtr;
    int tableIds[2];

    taskPtr = (BattleFxLimitLandscaperSpriteState *)BATTLE_CURRENT_TASK_SLOT;
    tableIds[0] = 2;
    tableIds[1] = 3;
    BattleFx_InstallBillboardMatrix(&taskPtr->posX, 0x2000 /* 2.0 */, 0);
    g_BattleLimitLandscaperDrawRequest2.frameTable = Gfx_ModelTableGetLoadedRecord(tableIds[taskPtr->tableIndex], g_BattleLimitLandscaperResTable);
    g_BattleLimitLandscaperDrawRequest2.spriteData = Gfx_ModelTableGetSpriteObject(tableIds[taskPtr->tableIndex], g_BattleLimitLandscaperResTable);
    g_BattleLimitLandscaperColorVector.frameIndex = taskPtr->frameIndex;
    g_BattleLimitLandscaperDrawListHead = BattleFx_SubmitSpriteDraw(&g_BattleLimitLandscaperDrawRequest2.frameTable, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleLimitLandscaperDrawListHead);
    if (g_BattleIsPaused == 0) {
        taskPtr->posY += taskPtr->velY;
        if (g_BattleLimitLandscaperDrawRequest2.frameTable != 0) {
            (taskPtr->frameIndex)++;
            if (taskPtr->frameIndex >= *(int *)((char *)*(int *)g_BattleLimitLandscaperDrawRequest2.frameTable + 4)) {
                taskPtr->ownerSlot = BATTLE_TASK_FREE;
            }
        }
    }
}

// Refreshes Gaisei resource field one, builds rotation from g_BattleLimitLandscaperGrowAngles and scales
// uniformly by task count times thousand. Uses saved task XYZ translation, composes
// g_BattleCameraTransform and installs the result. Sets black draw colour, writes the fade level
// (count shifted eight) and submits into g_BattleCurrentOrderingTable plus 0x70 with shift
// twelve using g_BattleLimitLandscaperDrawListHead as chain. Returns after drawing while paused;
// otherwise advances count and retires on exactly fifteen.
// FUNCTION: FF7 0x004952a8
void __cdecl BattleFx_LimitLandscaperGrowingModelTask(void)
{
#pragma pack(push, 1)
    /* Locals by stack slot: see FRAME UNION in lib/codegen.h. */
    union {
        unsigned char storage[88];
        PsxMatrix rotMatrix;
        struct { unsigned char pad_to_24[0x24]; BattleFxLimitCosmoMemoryGrowState *growState; };
        struct { unsigned char pad_to_28[0x28]; PsxMatrix composedMatrix; };
        struct { unsigned char pad_to_48[0x48]; VECTOR scaleVec; };
    } frame;
#pragma pack(pop)

    frame.growState = (BattleFxLimitCosmoMemoryGrowState *)BATTLE_CURRENT_TASK_SLOT;
    g_BattleLimitLandscaperTransformMatrix.growDraw.modelGroup = Gfx_ModelTableGetRenderObject(1, g_BattleLimitLandscaperResTable);
    RotMatrixXYZ(&g_BattleLimitLandscaperGrowAngles, &frame.rotMatrix);
    frame.scaleVec.vz = frame.growState->frameIndex * 0x3E8;
    frame.scaleVec.vy = frame.scaleVec.vz;
    frame.scaleVec.vx = frame.scaleVec.vy;
    ScaleMatrix(&frame.rotMatrix, &frame.scaleVec);
    frame.rotMatrix.t[0] = frame.growState->posX;
    frame.rotMatrix.t[1] = frame.growState->posY;
    frame.rotMatrix.t[2] = frame.growState->posZ;
    MultiplyMatrix(&g_BattleCameraTransform, &frame.rotMatrix, &frame.composedMatrix);
    SetRotMatrix(&frame.composedMatrix);
    SetTransMatrix(&frame.composedMatrix);
    SetDrawColorRGB(0, 0, 0);
    g_BattleLimitLandscaperTransformMatrix.growDraw.fadeLevel = frame.growState->frameIndex << 8;
    g_BattleLimitLandscaperDrawListHead = BattleFx_SubmitModelDraw((BattleFxModelDraw *)&g_BattleLimitLandscaperTransformMatrix.growDraw, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleLimitLandscaperDrawListHead);
    if (g_BattleIsPaused != 0) {
        return;
    }
    (frame.growState->frameIndex)++;
    if (frame.growState->frameIndex == 15) {
        frame.growState->ownerSlot = BATTLE_TASK_FREE;
    }
}

// Refreshes Gaisei resource field zero, builds rotation from g_BattleLimitLandscaperShrinkAngles and scales uniformly by
// 0x4000 minus task count times thousand. Uses saved task XYZ translation, composes g_BattleCameraTransform
// and installs the result. Sets black draw colour, writes the fade level (count shifted eight)
// and submits into g_BattleCurrentOrderingTable plus 0x70 with shift twelve using g_BattleLimitLandscaperDrawListHead as chain. Returns
// after drawing while paused; otherwise advances count and retires on exactly fifteen.
// FUNCTION: FF7 0x004953d9
void __cdecl BattleFx_LimitLandscaperShrinkingModelTask(void)
{
#pragma pack(push, 1)
    /* Locals by stack slot: see FRAME UNION in lib/codegen.h. */
    union {
        unsigned char storage[88];
        PsxMatrix rotMatrix;
        struct { unsigned char pad_to_24[0x24]; BattleFxLimitCosmoMemoryGrowState *shrinkState; };
        struct { unsigned char pad_to_28[0x28]; PsxMatrix composedMatrix; };
        struct { unsigned char pad_to_48[0x48]; VECTOR scaleVec; };
    } frame;
#pragma pack(pop)

    frame.shrinkState = (BattleFxLimitCosmoMemoryGrowState *)BATTLE_CURRENT_TASK_SLOT;
    g_BattleLimitLandscaperTransformMatrix.shrinkModelGroup = Gfx_ModelTableGetRenderObject(0, g_BattleLimitLandscaperResTable);
    RotMatrixXYZ(&g_BattleLimitLandscaperShrinkAngles, &frame.rotMatrix);
    frame.scaleVec.vz = 0x4000 - frame.shrinkState->frameIndex * 0x3E8;
    frame.scaleVec.vy = frame.scaleVec.vz;
    frame.scaleVec.vx = frame.scaleVec.vy;
    ScaleMatrix(&frame.rotMatrix, &frame.scaleVec);
    frame.rotMatrix.t[0] = frame.shrinkState->posX;
    frame.rotMatrix.t[1] = frame.shrinkState->posY;
    frame.rotMatrix.t[2] = frame.shrinkState->posZ;
    MultiplyMatrix(&g_BattleCameraTransform, &frame.rotMatrix, &frame.composedMatrix);
    SetRotMatrix(&frame.composedMatrix);
    SetTransMatrix(&frame.composedMatrix);
    SetDrawColorRGB(0, 0, 0);
    g_BattleLimitLandscaperTransformMatrix.shrinkFadeLevel = frame.shrinkState->frameIndex << 8;
    g_BattleLimitLandscaperDrawListHead = BattleFx_SubmitModelDraw((BattleFxModelDraw *)&g_BattleLimitLandscaperTransformMatrix.shrinkModelGroup, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleLimitLandscaperDrawListHead);
    if (g_BattleIsPaused != 0) {
        return;
    }
    (frame.shrinkState->frameIndex)++;
    if (frame.shrinkState->frameIndex == 15) {
        frame.shrinkState->ownerSlot = BATTLE_TASK_FREE;
    }
}

// Packed 30-byte PSX matrix (three rows of shorts plus a DWORD translation after them); stack
// allocations round it to 32 bytes.

// Builds rotation from
// g_BattleLimitLandscaperRotation, scales by g_BattleLimitLandscaperSpriteRequest, translates from task XYZ
// and composes g_BattleCameraTransform. Below count thirty installs it, refreshes transform state,
// binds offscreen object g_BattleLimitLandscaperOffscreenSlot through opcode nine fields four/one, clears
// opcode eleven fields four/one and calls BattleFx_LimitLandscaperDrawPsxMesh, chaining
// g_BattleLimitLandscaperDrawListHead. Later sets g_BattleLimitLandscaperMesh.drawFlags to forty and
// its shade to (fifty minus count) times sixteen; builds rotation from
// g_BattleLimitLandscaperRotation with additional X/Z angles (count minus thirty) times 400/200, binds
// g_BattleLimitLandscaperScaleFactor1 similarly and calls
// BattleFx_LimitLandscaperDrawPsxMeshPerTriangleTransform with the composed matrix,
// g_BattleLimitLandscaperActorFallData and this extra rotation. Returns after drawing while paused.
// Unpaused below thirty interpolates XYZ shorts of g_BattleLimitLandscaperMeshWorkingBlob.ptr from
// g_BattleLimitLandscaperMeshSourceBlob1.ptr toward g_BattleLimitLandscaperMeshSourceBlob2.ptr by
// count/thirty across signed g_BattleLimitLandscaperMeshWorkingBlob divided by eight points. Emits
// three BattleFx_LimitLandscaperAnimatedSpriteTask records at random selected points plus
// g_BattleLimitLandscaperCenter.posX, .posY and g_BattleLimitLandscaperCenterZ, with Y minus 400, variant one and offsetY -100; the random
// remainder divides by point count without a zero check. Copies selected point Y to each of ten
// actors using g_BattleLimitLandscaperTargetPositions indices without adding global Y. At count thirty
// and later calls BattleFx_LimitLandscaperUpdateFragmentPositions; exactly thirty
// additionally schedules ten BattleFx_LimitLandscaperActorFallTask tasks with offsetY
// -40 and the actor index in fragmentIndex, then dispatches 0x152. Advances count and retires on exactly fifty.
// FUNCTION: FF7 0x00495510
void __cdecl BattleFx_LimitLandscaperFragmentMorphTask(void)
{
    Vec3sPacked *targetVec;
    int toAddress;
    Vec3sPacked *pStartVec;
    int blendAddr;
    Vec3sPacked *blendVecPtr;
    BattleLimitLandscaperFragment *task;
    int stackWords; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    PsxMatrix viewMatrix;
    int srcAddr;
    int stackGap; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    short pointCnt;
    BattleFxLandscaperFragmentSprite *pSprite;
    short index;
    int padField; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    PsxMatrix extraMatrix;
    int padHole; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    PsxMatrix localMatrix;

    task = (BattleLimitLandscaperFragment *)BATTLE_CURRENT_TASK_SLOT;
    RotMatrixXYZ(&g_BattleLimitLandscaperRotation, &localMatrix);
    ScaleMatrix(&localMatrix, (int *)&g_BattleLimitLandscaperSpriteRequest);
    localMatrix.t[0] = task->x;
    localMatrix.t[1] = task->y;
    localMatrix.t[2] = task->z;
    MultiplyMatrix(&g_BattleCameraTransform, &localMatrix, &viewMatrix);
    if (task->frame < 30) {
        SetRotMatrix(&viewMatrix);
        SetTransMatrix(&viewMatrix);
        RefreshGlobalTransformState();
        Gfx_SetPsxPrimQuadState(9, 4, (GfxPsxSpriteQuadState *)Battle3d_GetOffscreenRenderObject(g_BattleLimitLandscaperOffscreenSlot));
        Gfx_SetPsxPrimQuadState(9, 1, (GfxPsxSpriteQuadState *)Battle3d_GetOffscreenRenderObject(g_BattleLimitLandscaperOffscreenSlot));
        Gfx_SetPsxPrimQuadState(0xB, 4, 0);
        Gfx_SetPsxPrimQuadState(0xB, 1, 0);
        g_BattleLimitLandscaperDrawListHead = BattleFx_LimitLandscaperDrawPsxMesh(&g_BattleLimitLandscaperMesh, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleLimitLandscaperDrawListHead);
    } else {
        g_BattleLimitLandscaperMesh.drawFlags = 0x28;
        g_BattleLimitLandscaperMesh.shade = 0x32 - task->frame << 4;
        RotMatrix((SVECTOR *)&g_BattleLimitLandscaperRotation, &extraMatrix);
        RotateMatrixX((task->frame - 0x1E) * 0x190, &extraMatrix);
        RotateMatrixZ((task->frame - 0x1E) * 0xC8, &extraMatrix);
        Gfx_SetPsxPrimQuadState(9, 4, (GfxPsxSpriteQuadState *)Battle3d_GetOffscreenRenderObject(g_BattleLimitLandscaperScaleFactor1[0]));
        Gfx_SetPsxPrimQuadState(9, 1, (GfxPsxSpriteQuadState *)Battle3d_GetOffscreenRenderObject(g_BattleLimitLandscaperScaleFactor1[0]));
        Gfx_SetPsxPrimQuadState(0xB, 4, 0);
        Gfx_SetPsxPrimQuadState(0xB, 1, 0);
        g_BattleLimitLandscaperDrawListHead = BattleFx_LimitLandscaperDrawPsxMeshPerTriangleTransform(&g_BattleLimitLandscaperMesh, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleLimitLandscaperDrawListHead, (struct Vec3sPacked *)&g_BattleLimitLandscaperActorFallData, &viewMatrix, (struct BattleGteViewMatrixScratch *)&extraMatrix);
    }
    if (g_BattleIsPaused != 0) {
        return;
    }
    if (task->frame < 30) {
        srcAddr = (int)&g_BattleLimitLandscaperMeshSourceBlob1.ptr;
        toAddress = (int)&g_BattleLimitLandscaperMeshSourceBlob2.ptr;
        blendAddr = (int)&g_BattleLimitLandscaperMeshWorkingBlob.ptr;
        pointCnt = (g_BattleLimitLandscaperMeshWorkingBlob.progress) / 8;
        for (index = 0; index < pointCnt; index++) {
            pStartVec = (Vec3sPacked *)(srcAddr + (index << 2) * 2);
            targetVec = (Vec3sPacked *)(toAddress + (index << 2) * 2);
            blendVecPtr = (Vec3sPacked *)(blendAddr + (index << 2) * 2);
            blendVecPtr->vx = pStartVec->vx + (targetVec->vx - pStartVec->vx) * task->frame / 30;
            blendVecPtr->vy = pStartVec->vy + (targetVec->vy - pStartVec->vy) * task->frame / 30;
            blendVecPtr->vz = pStartVec->vz + (targetVec->vz - pStartVec->vz) * task->frame / 30;
        }
        for (index = 0; index < 3; index++) {
            pSprite = (BattleFxLandscaperFragmentSprite *)BATTLE_NEW_TASK_SLOT(BattleFx_LimitLandscaperAnimatedSpriteTask);
            blendVecPtr = (Vec3sPacked *)(blendAddr + (rand() % pointCnt << 2) * 2);
            pSprite->posX = blendVecPtr->vx + (g_BattleLimitLandscaperCenter.posX);
            pSprite->posY = blendVecPtr->vy + g_BattleLimitLandscaperCenter.posY + -400;
            pSprite->posZ = blendVecPtr->vz + g_BattleLimitLandscaperCenterZ;
            pSprite->tableIndex = 1;
            pSprite->offsetY = 0xFF9C;
        }
        for (index = 0; index < 10; index++) {
            blendVecPtr = (Vec3sPacked *)(blendAddr + (g_BattleLimitLandscaperTargetPositions[index] << 2) * 2);
            if (REG_ALLOC_HINT) {
            }
            g_BattleActorRecords[index].posY = blendVecPtr->vy;
        }
    } else {
        BattleFx_LimitLandscaperUpdateFragmentPositions();
    }
    if (task->frame == 30) {
        for (index = 0; index < 10; index++) {
            pSprite = (BattleFxLandscaperFragmentSprite *)BATTLE_NEW_TASK_SLOT(BattleFx_LimitLandscaperActorFallTask);
            pSprite->offsetY = 0xFFD8;
            pSprite->fragmentIndex = index;
        }
        Battle_PlaySfxPannedToActor(0x152, -1, 0x40);
    }
    (task->frame)++;
    if (task->frame == 50) {
        task->ownerSlot = BATTLE_TASK_FREE;
    }
}

// Uses data block 0xC0 and a render-state primitive to process signed-count textured then shaded
// triangle streams from mesh mesh. For each computes a narrowed XYZ centroid and three centroid-
// relative vertices; writes translation translation to centroid plus the next eight-byte offsets offset,
// advances offsets, composes matrix/translation, installs and transforms the relative triangle. Loads the
// following topology indices before querying transform flags, including after the final triangle.
// When flags 0x60000 are clear, textured triangles copy UV/page fields, halve six UV bytes outside
// mode two and use either record low-byte grey under descriptor flag 0x80 or descriptor short at
// ten; shaded triangles shade three colours with that short. Descriptor flag eight adds
// semitransparency to commands 0x24/0x30. Submits accepted primitives and returns the shared
// render-state pointer even for empty streams. Args two/three/four are unused.
// FUNCTION: FF7 0x004959fc
int __cdecl BattleFx_LimitLandscaperDrawPsxMeshPerTriangleTransform(BattleFxLandscaperMesh *mesh, int unused2, int unused3, int unused4, Vec3sPacked *offsets, void *matrix, struct BattleGteViewMatrixScratch *translation)
{
    int unusedSpace; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    Vec3sPacked *secondVertexPtr;
    int unused; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    int numPolys;
    int capFlags[2];
    int matDest;
    int unusedEntry; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    BattleFxPsxPrimitive *status;
    int index;
    int numElements;
    Vec3sPacked *vert0;
    Vec3sPacked *vert2;
    int meshOrigin;
    unsigned short flagsWord;
    BattleFxPsxPrimitive *primitive;
    YasuiBoulderThrowTriOffsets *pTriBlock;
    BattleFxPsxTexturedQuad *streamCurrent;
    short shade;

    pTriBlock = (YasuiBoulderThrowTriOffsets *)Gfx_GetPsxScratchpadPtr(0xC0);
    matDest = (int)pTriBlock + 0x28;
    meshOrigin = mesh->meshData + 4;
    streamCurrent = (BattleFxPsxTexturedQuad *)(meshOrigin + *(int *)mesh->meshData);
    status = (BattleFxPsxPrimitive *)Gfx_GetPsxPacketScratchPtr();
    numPolys = streamCurrent->flags;
    streamCurrent = (BattleFxPsxTexturedQuad *)((char *)streamCurrent + 2);
    flagsWord = streamCurrent->flags & 0x19F | mesh->attrBits;
    streamCurrent = (BattleFxPsxTexturedQuad *)((char *)streamCurrent + 2);
    vert0 = (Vec3sPacked *)(meshOrigin + streamCurrent->flags);
    secondVertexPtr = (Vec3sPacked *)(meshOrigin + streamCurrent->vertex1);
    vert2 = (Vec3sPacked *)(meshOrigin + streamCurrent->vertex2);
    for (index = 0; index < numPolys; index++) {
        pTriBlock->centerX = (vert0->vx + secondVertexPtr->vx + vert2->vx) / 3;
        pTriBlock->centerY = (vert0->vy + secondVertexPtr->vy + vert2->vy) / 3;
        pTriBlock->centerZ = (vert0->vz + secondVertexPtr->vz + vert2->vz) / 3;
        pTriBlock->rel0X = vert0->vx - pTriBlock->centerX;
        pTriBlock->rel0Y = vert0->vy - pTriBlock->centerY;
        pTriBlock->rel0Z = vert0->vz - pTriBlock->centerZ;
        pTriBlock->rel1X = secondVertexPtr->vx - pTriBlock->centerX;
        pTriBlock->rel1Y = secondVertexPtr->vy - pTriBlock->centerY;
        pTriBlock->rel1Z = secondVertexPtr->vz - pTriBlock->centerZ;
        pTriBlock->rel2X = vert2->vx - pTriBlock->centerX;
        pTriBlock->rel2Y = vert2->vy - pTriBlock->centerY;
        pTriBlock->rel2Z = vert2->vz - pTriBlock->centerZ;
        translation->translateX = pTriBlock->centerX + offsets->vx;
        translation->translateY = pTriBlock->centerY + offsets->vy;
        translation->translateZ = pTriBlock->centerZ + offsets->vz;
        offsets = (Vec3sPacked *)((char *)offsets + 8);
        MultiplyMatrix(matrix, translation, (void *)matDest);
        SetRotMatrix((void *)matDest);
        SetTransMatrix((void *)matDest);
        RefreshGlobalTransformState();
        StoreDeferredDrawArgs(pTriBlock, (char *)pTriBlock + 8, (char *)pTriBlock + 0x10);
        ApplyDeferredDrawArgs();
        vert0 = (Vec3sPacked *)(meshOrigin + streamCurrent->offsetC);
        secondVertexPtr = (Vec3sPacked *)(meshOrigin + streamCurrent->offsetD);
        vert2 = (Vec3sPacked *)(meshOrigin + streamCurrent[1].flags);
        Gfx_PsxStoreClearFlag(capFlags);
        if ((capFlags[0] & 0x60000) == 0) {
            status->tag = 0x7000000;
            Gfx_ReadTransformOrderingDepth2(&numElements);
            status->colorWord = streamCurrent->colorWord;
            status->uvWord0 = streamCurrent->uvWord0;
            status->uvWord1 = streamCurrent->uvWord1;
            status->renderFlags = flagsWord;
            if (g_BattleUiScalingMode != 2) {
                *(unsigned char *)&status->colorWord >>= 1;
                ((BattleFxPsxShadedStatus *)status)->texV0 >>= 1;
                *(unsigned char *)&status->uvWord0 >>= 1;
                ((BattleFxPsxShadedStatus *)status)->texV1 >>= 1;
                *(unsigned char *)&status->uvWord1 >>= 1;
                ((BattleFxPsxShadedStatus *)status)->texV2 >>= 1;
            }
            if ((mesh->drawFlags & 0x80) != 0) {
                shade = streamCurrent->vertex3 & 0xFF;
                status->colorCommand = shade << 0x10 | 0x24000000 | shade << 8 | shade;
            } else {
                shade = mesh->shade;
                status->colorCommand = shade << 0x10 | 0x24000000 | shade << 8 | shade;
            }
            status->gpuCode |= (char)((mesh->drawFlags & 8) != 0 ? 2 : 0);
            Gfx_DrawPsxPrimitive(status);
        }
        streamCurrent = (BattleFxPsxTexturedQuad *)((char *)streamCurrent + 0x10);
    }
    streamCurrent = (BattleFxPsxTexturedQuad *)((char *)streamCurrent + 4);
    numPolys = streamCurrent->flags;
    streamCurrent = (BattleFxPsxTexturedQuad *)((char *)streamCurrent + 4);
    primitive = (BattleFxPsxPrimitive *)status;
    vert0 = (Vec3sPacked *)(meshOrigin + streamCurrent->flags);
    secondVertexPtr = (Vec3sPacked *)(meshOrigin + streamCurrent->vertex1);
    vert2 = (Vec3sPacked *)(meshOrigin + streamCurrent->vertex2);
    for (index = 0; index < numPolys; index++) {
        pTriBlock->centerX = (vert0->vx + secondVertexPtr->vx + vert2->vx) / 3;
        pTriBlock->centerY = (vert0->vy + secondVertexPtr->vy + vert2->vy) / 3;
        pTriBlock->centerZ = (vert0->vz + secondVertexPtr->vz + vert2->vz) / 3;
        pTriBlock->rel0X = vert0->vx - pTriBlock->centerX;
        pTriBlock->rel0Y = vert0->vy - pTriBlock->centerY;
        pTriBlock->rel0Z = vert0->vz - pTriBlock->centerZ;
        pTriBlock->rel1X = secondVertexPtr->vx - pTriBlock->centerX;
        pTriBlock->rel1Y = secondVertexPtr->vy - pTriBlock->centerY;
        pTriBlock->rel1Z = secondVertexPtr->vz - pTriBlock->centerZ;
        pTriBlock->rel2X = vert2->vx - pTriBlock->centerX;
        pTriBlock->rel2Y = vert2->vy - pTriBlock->centerY;
        pTriBlock->rel2Z = vert2->vz - pTriBlock->centerZ;
        translation->translateX = pTriBlock->centerX + offsets->vx;
        translation->translateY = pTriBlock->centerY + offsets->vy;
        translation->translateZ = pTriBlock->centerZ + offsets->vz;
        offsets = (Vec3sPacked *)((char *)offsets + 8);
        MultiplyMatrix(matrix, translation, (void *)matDest);
        SetRotMatrix((void *)matDest);
        SetTransMatrix((void *)matDest);
        RefreshGlobalTransformState();
        StoreDeferredDrawArgs(pTriBlock, (char *)pTriBlock + 8, (char *)pTriBlock + 0x10);
        ApplyDeferredDrawArgs();
        vert0 = (Vec3sPacked *)(meshOrigin + streamCurrent[1].flags);
        secondVertexPtr = (Vec3sPacked *)(meshOrigin + streamCurrent[1].vertex1);
        vert2 = (Vec3sPacked *)(meshOrigin + streamCurrent[1].vertex2);
        Gfx_PsxStoreClearFlag(capFlags);
        if ((capFlags[0] & 0x60000) == 0) {
            primitive->tag = 0x6000000;
            Gfx_ReadTransformOrderingDepth2(&numElements);
            Gfx_ShadePsxTriVertexColors((CVECTOR *)((char *)streamCurrent + 8), (CVECTOR *)((char *)streamCurrent + 0xC), (CVECTOR *)((char *)streamCurrent + 0x10), mesh->shade, (CVECTOR *)((int)primitive + 4), (CVECTOR *)((int)primitive + 0xC), (CVECTOR *)((int)primitive + 0x14));
            primitive->gpuCode = ((mesh->drawFlags & 8) != 0 ? 2 : 0) + 0x30;
            Gfx_DrawPsxPrimitive(primitive);
        }
        streamCurrent++;
    }
    return (int)primitive;
}

// signature: BattleFx_LimitLandscaperFragmentMorphTask pushes four arguments (descriptor, bucket, shift, chain), the same
// leading contract as BattleFx_LimitLandscaperDrawPsxMeshPerTriangleTransform; the body reads only mesh.
// Traverses four signed-count mesh streams from mesh using shared render-state storage: textured
// triangles with sixteen-byte records, textured quads and coloured triangles with twenty-byte
// records, then coloured quads with twenty-four-byte records. Transforms each first three vertices
// through deferred draw arguments and loads the following topology indices before filtering,
// including after each final primitive. Rejects transform flags 0x60000; textured triangles
// additionally require positive orientation, other streams accept zero. Quads install the record
// fourth vertex. Textured streams copy UV/page fields, halve UV bytes outside mode two and choose
// record low-byte grey under descriptor flag 0x80 or fixed 128 otherwise, with commands 0x24/0x2C.
// Coloured streams copy three/four colour words directly. Submits accepted primitives and returns
// the shared render-state pointer even for empty streams.
// FUNCTION: FF7 0x0049613f
int __cdecl BattleFx_LimitLandscaperDrawPsxMesh(BattleFxLandscaperMesh *mesh, int unused2, int unused3, int unused4)
{
    int unusedSpace; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    int vert1;
    int unused; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    int cnt;
    int bits;
    int supportFlags;
    BattleLimitLandscaperMeshRecord *record;
    BattleFxLandscaperPacket *textureQuadPacket;
    int unusedWord; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    BattleFxLandscaperMeshPrim *mainRenderState;
    int elemCnt;
    int vert0;
    int vert2;
    int meshOrigin;
    unsigned short flagsWord;
    BattleFxLandscaperPacket *colorTriPtr;
    short shadeLevel;
    BattleFxLandscaperPacket *colorQuadPacket;
    int i;

    meshOrigin = mesh->meshData + 4;
    record = (BattleLimitLandscaperMeshRecord *)(meshOrigin + *(int *)mesh->meshData);
    mainRenderState = (BattleFxLandscaperMeshPrim *)Gfx_GetPsxPacketScratchPtr();
    cnt = record->flags;
    record = (BattleLimitLandscaperMeshRecord *)((char *)record + 2);
    flagsWord = record->flags & 0x19F | mesh->attrBits;
    record = (BattleLimitLandscaperMeshRecord *)((char *)record + 2);
    vert0 = meshOrigin + record->flags;
    vert1 = meshOrigin + record->vertex1Offset;
    vert2 = meshOrigin + record->vertex2Offset;
    for (i = 0; i < cnt; i++) {
        StoreDeferredDrawArgs((void *)vert0, (void *)vert1, (void *)vert2);
        ApplyDeferredDrawArgs();
        vert0 = meshOrigin + record->vertex0Offset;
        vert1 = meshOrigin + record->shadeB;
        vert2 = meshOrigin + record->vertex3Offset;
        Gfx_PsxStoreClearFlag(&bits);
        if ((bits & 0x60000) == 0) {
            Gfx_PsxStoreFrontFacing(&supportFlags);
            if (supportFlags > 0) {
                mainRenderState->tag = 0x7000000;
                Gfx_ReadTransformOrderingDepth2(&elemCnt);
                mainRenderState->primWord = record->primWord;
                mainRenderState->lightWordA = record->clut;
                mainRenderState->lightWordB = record->texPage;
                mainRenderState->flags = flagsWord;
                if (g_BattleUiScalingMode != 2) {
                    mainRenderState->u0 >>= 1;
                    mainRenderState->v0 >>= 1;
                    mainRenderState->u1 >>= 1;
                    mainRenderState->v1 >>= 1;
                    mainRenderState->u2 >>= 1;
                    mainRenderState->v2 >>= 1;
                }
                if ((mesh->drawFlags & 0x80) != 0) {
                    shadeLevel = record->shadeA & 0xFF;
                    mainRenderState->colorCmd = shadeLevel << 0x10 | 0x24000000 | shadeLevel << 8 | shadeLevel;
                } else {
                    mainRenderState->colorCmd = 0x24808080;
                }
                Gfx_DrawPsxPrimitive(mainRenderState);
            }
        }
        record = (BattleLimitLandscaperMeshRecord *)((char *)record + 0x10);
    }
    cnt = record->flags;
    record = (BattleLimitLandscaperMeshRecord *)((char *)record + 4);
    textureQuadPacket = (BattleFxLandscaperPacket *)mainRenderState;
    vert0 = meshOrigin + record->flags;
    vert1 = meshOrigin + record->vertex1Offset;
    vert2 = meshOrigin + record->vertex2Offset;
    for (i = 0; i < cnt; i++) {
        StoreDeferredDrawArgs((void *)vert0, (void *)vert1, (void *)vert2);
        ApplyDeferredDrawArgs();
        vert0 = meshOrigin + record->vertex3Offset;
        vert1 = meshOrigin + record->vertex4Offset;
        vert2 = meshOrigin + record->vertex5Offset;
        Gfx_PsxStoreClearFlag(&bits);
        if ((bits & 0x60000) == 0) {
            Gfx_PsxStoreFrontFacing(&supportFlags);
            if (supportFlags >= 0) {
                SetPendingResourceHandle((GfxPsxShortVertexSlot *)(meshOrigin + record->shadeA));
                ApplyPendingResourceHandle();
                Gfx_ReadTransformOrderingDepth2(&elemCnt);
                textureQuadPacket->tag = 0x9000000;
                textureQuadPacket->texCoord0 = record->primWord;
                textureQuadPacket->uvWord1 = record->clut;
                textureQuadPacket->uvWord2 = record->texPage;
                textureQuadPacket->texCoord3 = record->vertex0Offset;
                textureQuadPacket->flags = flagsWord;
                if (g_BattleUiScalingMode != 2) {
                    textureQuadPacket->u0 >>= 1;
                    textureQuadPacket->v0 >>= 1;
                    textureQuadPacket->u1 >>= 1;
                    textureQuadPacket->v1 >>= 1;
                    textureQuadPacket->u2 >>= 1;
                    textureQuadPacket->v2 >>= 1;
                    textureQuadPacket->u3 >>= 1;
                    textureQuadPacket->v3 >>= 1;
                }
                if ((mesh->drawFlags & 0x80) != 0) {
                    shadeLevel = record->shadeB & 0xFF;
                    textureQuadPacket->colorCmd = shadeLevel << 0x10 | 0x2C000000 | shadeLevel << 8 | shadeLevel;
                } else {
                    textureQuadPacket->colorCmd = 0x2C808080;
                }
                Gfx_DrawPsxPrimitive(textureQuadPacket);
            }
        }
        record = (BattleLimitLandscaperMeshRecord *)((char *)record + 0x14);
    }
    cnt = record->flags;
    record = (BattleLimitLandscaperMeshRecord *)((char *)record + 4);
    colorTriPtr = (BattleFxLandscaperPacket *)textureQuadPacket;
    vert0 = meshOrigin + record->flags;
    vert1 = meshOrigin + record->vertex1Offset;
    vert2 = meshOrigin + record->vertex2Offset;
    for (i = 0; i < cnt; i++) {
        StoreDeferredDrawArgs((void *)vert0, (void *)vert1, (void *)vert2);
        ApplyDeferredDrawArgs();
        vert0 = meshOrigin + record->vertex3Offset;
        vert1 = meshOrigin + record->vertex4Offset;
        vert2 = meshOrigin + record->vertex5Offset;
        Gfx_PsxStoreClearFlag(&bits);
        if ((bits & 0x60000) == 0) {
            Gfx_PsxStoreFrontFacing(&supportFlags);
            if (supportFlags >= 0) {
                colorTriPtr->tag = 0x6000000;
                Gfx_ReadTransformOrderingDepth2(&elemCnt);
                colorTriPtr->colorCmd = record->primWord;
                colorTriPtr->texCoord0 = record->primColor;
                colorTriPtr->texCoord1 = record->shadeColor;
                Gfx_DrawPsxPrimitive(colorTriPtr);
            }
        }
        record = (BattleLimitLandscaperMeshRecord *)((char *)record + 0x14);
    }
    cnt = record->flags;
    record = (BattleLimitLandscaperMeshRecord *)((char *)record + 4);
    colorQuadPacket = colorTriPtr;
    vert0 = meshOrigin + record->flags;
    vert1 = meshOrigin + record->vertex1Offset;
    vert2 = meshOrigin + record->vertex2Offset;
    for (i = 0; i < cnt; i++) {
        StoreDeferredDrawArgs((void *)vert0, (void *)vert1, (void *)vert2);
        ApplyDeferredDrawArgs();
        vert0 = meshOrigin + record->vertex5Offset;
        vert1 = meshOrigin + record->vertex6Offset;
        vert2 = meshOrigin + record->vertex7Offset;
        Gfx_PsxStoreClearFlag(&bits);
        if ((bits & 0x60000) == 0) {
            Gfx_PsxStoreFrontFacing(&supportFlags);
            if (supportFlags >= 0) {
                SetPendingResourceHandle((GfxPsxShortVertexSlot *)(meshOrigin + record->shadeA));
                ApplyPendingResourceHandle();
                Gfx_ReadTransformOrderingDepth2(&elemCnt);
                colorQuadPacket->tag = 0x8000000;
                colorQuadPacket->colorCmd = record->primWord;
                colorQuadPacket->texCoord0 = record->primColor;
                colorQuadPacket->texCoord1 = record->shadeColor;
                colorQuadPacket->texCoord2 = record->texCoord2;
                Gfx_DrawPsxPrimitive(colorQuadPacket);
            }
        }
        record = (BattleLimitLandscaperMeshRecord *)((char *)record + 0x18);
    }
    return (int)colorQuadPacket;
}

// Per-frame handler for the current battle-effect slot; returns at once while the pause flag
// g_BattleIsPaused is set. Adds the slot's fallSpeed to g_BattleActorRecords[actor].posY, where the
// actor is the slot's actorIndex, then grows the speed by 0xA each frame. When posY
// reaches the per-actor limit g_BattleLimitLandscaperTargetSavePositions[actor].posY it clamps to the limit, and if bit actor
// of g_BattleLimitLandscaperTargets is set calls Battle_PostActorHitOrHurtMessage(actor) and
// Battle_PlaySfxPannedToActor(0x149, actor, 0x40), then retires the slot.
// FUNCTION: FF7 0x0049680c
void __cdecl BattleFx_LimitLandscaperActorFallTask(void)
{
    BattleFxLandscaperFallSlot *task;

    task = (BattleFxLandscaperFallSlot *)BATTLE_CURRENT_TASK_SLOT;
    if (g_BattleIsPaused != 0) {
        return;
    }
    g_BattleActorRecords[task->actorIndex].posY += task->fallSpeed;
    task->fallSpeed += 10;
    if (g_BattleLimitLandscaperTargetSavePositions[task->actorIndex].posY <= g_BattleActorRecords[task->actorIndex].posY) {
        g_BattleActorRecords[task->actorIndex].posY = g_BattleLimitLandscaperTargetSavePositions[task->actorIndex].posY;
        if ((g_BattleLimitLandscaperTargets & 1 << task->actorIndex) != 0) {
            Battle_PostActorHitOrHurtMessage(task->actorIndex);
            Battle_PlaySfxPannedToActor(0x149, (short)task->actorIndex, 0x40);
        }
        task->ownerSlot = BATTLE_TASK_FREE;
    }
}

// For 112 entries adds velocity triples to g_BattleLimitLandscaperActorFallData position triples, adds 20 to each Y
// velocity, and when Y position becomes positive clamps it to zero and negates Y velocity.
// FUNCTION: FF7 0x0049690c
void __cdecl BattleFx_LimitLandscaperUpdateFragmentPositions(void)
{
    short i;

    for (i = 0; i < 112; i++) {
        g_BattleLimitLandscaperActorFallData[i].fallPosition += g_BattleLimitLandscaperFragmentRecords.velocities[i].fallVelocity;
        g_BattleLimitLandscaperActorFallData[i].posY += g_BattleLimitLandscaperFragmentRecords.velocities[i].velocityY;
        g_BattleLimitLandscaperActorFallData[i].posX += g_BattleLimitLandscaperFragmentRecords.velocities[i].velocityX;
        g_BattleLimitLandscaperFragmentRecords.velocities[i].velocityY += 20;
        if (g_BattleLimitLandscaperActorFallData[i].posY > 0) {
            g_BattleLimitLandscaperActorFallData[i].posY = 0;
            g_BattleLimitLandscaperFragmentRecords.velocities[i].velocityY = -g_BattleLimitLandscaperFragmentRecords.velocities[i].velocityY;
        }
    }
}

// Draws a white flash only while g_BattleLimitLandscaperFlashLevel is positive, before checking pause.
// When unpaused subtracts 0x40 from a positive level without clamping, alternately adds 32 or -32 to
// g_BattleCameraFocalPoint.focalPointY using counter parity, advances the counter and retires exactly at forty.
// FUNCTION: FF7 0x004969fa
void __cdecl BattleFx_LimitLandscaperFlashShakeTask(void)
{
    int p; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    BattleFxLandscaperShakeSlot *q;

    q = (BattleFxLandscaperShakeSlot *)BATTLE_CURRENT_TASK_SLOT;
    if (g_BattleLimitLandscaperFlashLevel > 0) {
        g_BattleOverlayDrawListHead = BattleFx_FlashScreenWhite(*(char *)&g_BattleLimitLandscaperFlashLevel, *(char *)&g_BattleLimitLandscaperFlashLevel, *(char *)&g_BattleLimitLandscaperFlashLevel);
    }
    if (g_BattleIsPaused != 0) {
        return;
    }
    if (g_BattleLimitLandscaperFlashLevel > 0) {
        g_BattleLimitLandscaperFlashLevel -= 0x40;
    }
    g_BattleCameraFocalPoint.focalPointY += (short)(32 - (q->step % 2 << 6));
    (q->step)++;
    if (q->step == 40) {
        q->ownerSlot = BATTLE_TASK_FREE;
    }
}

// When unpaused adds an alternating counter-dependent displacement to the camera word
// g_BattleCameraFocalPoint.focalPointY, advances the current-slot counter, and retires it exactly
// at 6.
// FUNCTION: FF7 0x00496ac1
void __cdecl BattleFx_LimitLandscaperCameraShakeTask(void)
{
    BattleTaskSlot *task;

    task = BATTLE_CURRENT_TASK_SLOT;
    if (g_BattleIsPaused != 0) {
        return;
    }
    g_BattleCameraFocalPoint.focalPointY += (short)((6 - task->frameCounter) * 10 * (1 - (task->frameCounter % 2 << 1)));
    (task->frameCounter)++;
    if (task->frameCounter == 6) {
        task->ownerSlot = BATTLE_TASK_FREE;
    }
}
} /* extern "C" */
