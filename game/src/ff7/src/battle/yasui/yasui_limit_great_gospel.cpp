// src/ff7/src/battle/yasui/yasui_limit_great_gospel.cpp
// Limit Break [20] (Aeris Lv 4): Great Gospel (Japanese: 大いなる福音, dev tag: "LIMIT/EVA" / Eva)
// Original: unknown (no retail __FILE__ path names this TU)
// Contents: Battle effects for the Great Gospel (Eva) limit break: a camera script that moves the
//   eye and focus, falling light streaks with impact splashes, and spinning, spiraling and growing
//   fading models with falling sparkles around each target.

/* C++ TU (retail .cpp); extern "C" keeps C symbol linkage. */
#include "lib/enums/sound.h"
#include "ff7/types/battle.h"
#include "lib/types/graphics.h"
#include "ff7/types/battle_boss.h"
#include "ff7/battle_tasks.h"
#include "ff7/camera_script.h"
#include "lib/codegen.h"
#include <string.h>
#include <stdlib.h>
#include "ff7/api/battle.h"
#include "lib/api/graphics.h"
#include "ff7/api/menu.h"
#include "ff7/enums/battle.h"
extern "C" {

struct BattleFxModelDraw;

#pragma intrinsic(memcpy)
#pragma intrinsic(memset)
#pragma intrinsic(abs)

// clang-format off
// The seven resource records Gfx_LoadModelTableIfAbsent takes (resource ID seven): {kind, name, spt, 0, 0}; the names
// are their literals.
// GLOBAL: FF7 0x007ee3b0
unsigned char g_YasuiLimitGreatGospelMeshVertexFrames[20720] EXE_DATA;
// GLOBAL: FF7 0x007f34a0
unsigned int g_YasuiLimitGreatGospelResourceDef[35] EXE_DATA = {
    0, (unsigned int)"01.RSD", 0, 0, 0,
    0, (unsigned int)"LINE_1.RSD", 0, 0, 0,
    0, (unsigned int)"PUDDLE_1.RSD", 0, 0, 0,
    0, (unsigned int)"SKY_A.RSD", 0, 0, 0,
    0, (unsigned int)"SUNSHINE.RSD", 0, 0, 0,
    0, (unsigned int)"GOSPEL01.TIM", (unsigned int)"KIRA_1.SPT", 0, 0,
    0, (unsigned int)"GOSPEL01.TIM", (unsigned int)"RIPPLE_1.SPT", 0, 0};
// The frame pointer table BattleFx_GreatGospelCopyPolygonSetVertices indexes: ten 2072-byte frames of the vertex block.
// GLOBAL: FF7 0x007f3530
unsigned int g_YasuiLimitGreatGospelPolygonMeshPointers[10] = {
    (unsigned int)&g_YasuiLimitGreatGospelMeshVertexFrames[0],
    (unsigned int)&g_YasuiLimitGreatGospelMeshVertexFrames[2072],
    (unsigned int)&g_YasuiLimitGreatGospelMeshVertexFrames[4144],
    (unsigned int)&g_YasuiLimitGreatGospelMeshVertexFrames[6216],
    (unsigned int)&g_YasuiLimitGreatGospelMeshVertexFrames[8288],
    (unsigned int)&g_YasuiLimitGreatGospelMeshVertexFrames[10360],
    (unsigned int)&g_YasuiLimitGreatGospelMeshVertexFrames[12432],
    (unsigned int)&g_YasuiLimitGreatGospelMeshVertexFrames[14504],
    (unsigned int)&g_YasuiLimitGreatGospelMeshVertexFrames[16576],
    (unsigned int)&g_YasuiLimitGreatGospelMeshVertexFrames[18648]};
// clang-format on
// GLOBAL: FF7 0x007f3558
unsigned char g_YasuiLimitGreatGospelCameraScript1[4] = {0x81, 0x00, 0x00, 0x00};
// clang-format off
unsigned char g_YasuiLimitGreatGospelCameraScript1Part2[4] = {0x76, 0xfd, 0xfa, 0x00};
// clang-format on

// clang-format off
// GLOBAL: FF7 0x007f3560
unsigned char g_YasuiLimitGreatGospelCameraScript1Part3[168] EXE_DATA;
// GLOBAL: FF7 0x007f3608
unsigned char g_YasuiLimitGreatGospelCameraScript2[4] = {0x81, 0x00, 0x00, 0x00};
unsigned char g_YasuiLimitGreatGospelCameraScript2Part2[4] = {0x76, 0xfd, 0xfa, 0x00};
// GLOBAL: FF7 0x007f3610
unsigned char g_YasuiLimitGreatGospelCameraScript2Part3[168] EXE_DATA;
// clang-format on

// clang-format off
// A sprite draw record BattleFx_SubmitSpriteDraw takes {table group pointer, field 4, CVECTOR, frame (short)}.
// GLOBAL: FF7 0x007f36b8
struct YasuiLimitGreatGospelSpriteRequest g_YasuiLimitGreatGospelSpriteRequest EXE_DATA;
// The MATRIX {short m[3][3], pad, long t[3]} MultiplyMatrix takes; 32 bytes.
// GLOBAL: FF7 0x007f36c8
struct YasuiLimitGreatGospelBillboardTransform g_YasuiLimitGreatGospelBillboardTransform EXE_DATA;
// GLOBAL: FF7 0x007f36e8
unsigned char g_YasuiLimitGreatGospelModelDrawData[128] EXE_DATA;
// Model draw records BattleFx_SubmitModelDraw takes {model, flags, frame (short at +10), 0x20}; 16 bytes each.
// GLOBAL: FF7 0x007f3768
int g_YasuiLimitGreatGospelModelHeader0[4] EXE_DATA;
// GLOBAL: FF7 0x007f3778
struct YasuiLimitGreatGospelModelHeader1 g_YasuiLimitGreatGospelModelHeader1 EXE_DATA;
// GLOBAL: FF7 0x007f3788
struct YasuiLimitGreatGospelModelHeader2 g_YasuiLimitGreatGospelModelHeader2 EXE_DATA;
// GLOBAL: FF7 0x007f3798
struct YasuiLimitGreatGospelModelHeader3 g_YasuiLimitGreatGospelModelHeader3 EXE_DATA;
// A sprite draw record BattleFx_SubmitSpriteDraw takes {table group pointer, field 4, CVECTOR, frame (short)}.
// GLOBAL: FF7 0x007f37a8
struct YasuiLimitGreatGospelSpriteRequestStreak g_YasuiLimitGreatGospelSpriteRequestStreak EXE_DATA;
// GLOBAL: FF7 0x007f37b8
int g_YasuiLimitGreatGospelColorMode = 0x00808080;
// clang-format on
// The three colours SetDrawColorRGB reads, by the falling sprite's colour index.
// GLOBAL: FF7 0x007f37c0
CVECTOR g_YasuiLimitGreatGospelColorPalette[3] EXE_DATA;
// GLOBAL: FF7 0x00a56d20
unsigned char g_YasuiLimitGreatGospelModelAngles[4] = {0};
// GLOBAL: FF7 0x00a56d24
short g_YasuiLimitGreatGospelModelAngleZ = 0;
// The 300 particle callbacks, one per record of g_YasuiLimitGreatGospelParticleRecords; a slot is free while its callback is null.
// GLOBAL: FF7 0x00a56d28
void (__cdecl *g_YasuiLimitEvaParticleCallbacks[300])(int) = {0};
// GLOBAL: FF7 0x00a571d8
YasuiLimitGreatGospelScratchBlock *g_pYasuiLimitGreatGospelSpiralBlock = 0;
// GLOBAL: FF7 0x00a571dc
int g_YasuiLimitGreatGospelTargetMask = 0;
// GLOBAL: FF7 0x00a571e0
PsxMatrix g_YasuiLimitGreatGospelViewMatrix = {0};
// GLOBAL: FF7 0x00a57200
struct YasuiLimitGreatGospelCameraData g_YasuiLimitGreatGospelTaskStatePtrs = {0};
unsigned char g_bssPad_00a57210[20] = {0};
// GLOBAL: FF7 0x00a57224
unsigned char g_YasuiLimitGreatGospelFadeBlockReady = 0;
unsigned char g_bssPad_00a57228[8] = {0};
// GLOBAL: FF7 0x00a57230
CameraScriptTrack g_BattleLimitGreatGospelCameraFocus = {0};
// GLOBAL: FF7 0x00a5725c
int g_YasuiLimitGreatGospelDrawListHead = 0;
// The vertex frame index BattleFx_GreatGospelCopyPolygonSetVertices reads (not a camera coordinate).
// GLOBAL: FF7 0x00a57260
int g_YasuiLimitGreatGospelCameraEyeY = 0;
// GLOBAL: FF7 0x00a57264
int g_YasuiLimitGreatGospelEffectTargetMask = 0;
// GLOBAL: FF7 0x00a57268
PsxMatrix *g_pYasuiLimitGreatGospelImpactMatrix = 0;
// GLOBAL: FF7 0x00a5726c
PsxMatrix *g_pYasuiLimitGreatGospelSteppedMatrix = 0;
// GLOBAL: FF7 0x00a57270
int g_YasuiLimitGreatGospelWideFadeAngle = 0;
// GLOBAL: FF7 0x00a57274
CameraScriptTrack *g_pYasuiLimitGreatGospelCameraTrack = 0;
// GLOBAL: FF7 0x00a57278
CameraScriptTrack *g_pYasuiLimitGreatGospelCameraOther = 0;
// GLOBAL: FF7 0x00a5727c
unsigned char g_YasuiLimitGreatGospelImpactBlockReady = 0;
// GLOBAL: FF7 0x00a57280
YasuiLimitGreatGospelScratchBlock *g_pYasuiLimitGreatGospelWideFadeBlock = 0;
// GLOBAL: FF7 0x00a57284
unsigned char g_YasuiLimitGreatGospelSteppedBlockReady = 0;
// GLOBAL: FF7 0x00a57288
unsigned char g_YasuiLimitGreatGospelStreakBlockReady = 0;
unsigned char g_bssPad_00a5728c[4] = {0};
// GLOBAL: FF7 0x00a57290
struct YasuiLimitGreatGospelParticle g_YasuiLimitGreatGospelParticleRecords[300] = {0};
// GLOBAL: FF7 0x00a58a00
PsxMatrix *g_pYasuiLimitGreatGospelSpinMatrix = 0;
// GLOBAL: FF7 0x00a58a04
unsigned char g_YasuiLimitGreatGospelSpiralBlockReady = 0;
// GLOBAL: FF7 0x00a58a08
CameraScriptTrack g_YasuiLimitGreatGospelCameraEye = {0};
// Set once the wide fade model task has fetched its scratch block.
// GLOBAL: FF7 0x00a58a34
unsigned char g_YasuiLimitGreatGospelWideFadeBlockReady = 0;
// GLOBAL: FF7 0x00a58a38
PsxMatrix g_YasuiLimitGreatGospelModelMatrix = {0};
// GLOBAL: FF7 0x00a58a58
unsigned char g_YasuiLimitGreatGospelSpinBlockReady = 0;
unsigned char g_bssPad_00a58a5c[4] = {0};
// GLOBAL: FF7 0x00a58a60
GfxTableCursor *g_pYasuiLimitGreatGospelModelTable = 0;
unsigned char g_bssPad_00a58a64[4] = {0};
unsigned char g_bssPad_00a58a68[32] = {0};
// GLOBAL: FF7 0x00a58a88
unsigned char g_YasuiLimitGreatGospelStreakPool[4] = {0};
unsigned char g_bssPad_00a58a8c[4] = {0};
// GLOBAL: FF7 0x00a58a90
short g_YasuiLimitGreatGospelTimer = 0;
unsigned char g_bssPad_00a58a94[4] = {0};
// Scratch the expanding fade model task fills with its scale and translation.
// GLOBAL: FF7 0x00a58a98
unsigned char g_YasuiLimitGreatGospelParticlePool[16] = {0};
// clang-format on


/*
 * Loads the "LIMIT/EVA" (Great Gospel) resource package and model definitions.
 */
// FUNCTION: FF7 0x004739e0
void __cdecl BattleFx_LimitLoadResGreatGospel(void)
{
    char pathScratch[200];
    GfxModelTableBank *context;
    GfxResourceRequest requestRecord;
    int kind;
    GfxResourceRequest *pReq;
    int resourceRows;

    if (g_pBattle3dScene != 0 && g_pYasuiLimitGreatGospelModelTable == 0) {
        kind = 7;
        resourceRows = (int)&g_YasuiLimitGreatGospelResourceDef;
        context = (GfxModelTableBank *)(g_pBattle3dScene->modelTableBank);
        pReq = &requestRecord;
        Gfx_InitResourceRequest(pReq);
        pReq->groupTag = 0;
        // STRING: FF7 0x007f3848
        pReq->resourcePath = (char *)BattleFx_BuildResourcePath("LIMIT/EVA", pathScratch);
        Gfx_LoadModelTableIfAbsent(kind, resourceRows, pReq, &g_pYasuiLimitGreatGospelModelTable, context);
    }
}

/*
 * Entry point for Great Gospel limit effect; loads resources, transforms vertices, and begins effect.
 */
// FUNCTION: FF7 0x00473a70
int __cdecl BattleFx_LimitEnterGreatGospel(int targetMask, int actorIdx)
{
    int val;

    BattleFx_LimitLoadResGreatGospel();
    g_YasuiLimitGreatGospelModelMatrix.t[2] = 0;
    g_YasuiLimitGreatGospelModelMatrix.t[1] = g_YasuiLimitGreatGospelModelMatrix.t[2];
    g_YasuiLimitGreatGospelModelMatrix.t[0] = g_YasuiLimitGreatGospelModelMatrix.t[1];
    g_YasuiLimitGreatGospelModelAngleZ = 0;
    ((BattleFxTimelineState *)&g_YasuiLimitGreatGospelModelAngles)->wheelAngle = g_YasuiLimitGreatGospelModelAngleZ;
    *(short *)&g_YasuiLimitGreatGospelModelAngles = ((BattleFxTimelineState *)&g_YasuiLimitGreatGospelModelAngles)->wheelAngle;
    g_YasuiLimitGreatGospelTargetMask = 0;
    g_YasuiLimitGreatGospelWideFadeAngle = 0;
    g_YasuiLimitGreatGospelDrawListHead = Gfx_GetPsxPacketScratchPtr();
    g_YasuiLimitGreatGospelCameraEyeY = 0;
    val = Gfx_ModelTableGetRenderObject(0, g_pYasuiLimitGreatGospelModelTable);
    if (val != 0) {
        Gfx_ForEachPolygonSetPart((DxGroupPartCallback)BattleFx_GreatGospelCopyPolygonSetVertices, *(int *)(val + 4));
    }
    BattleFx_GreatGospelBeginEffect(targetMask, actorIdx);
    return 0;
}

/*
 * Copies polygon set vertices from model data to destination float buffer.
 */
// FUNCTION: FF7 0x00473b28
void __cdecl BattleFx_GreatGospelCopyPolygonSetVertices(int vertexIdx, int unused, BattleFxGreatGospelPolygonVertex2 *outVertices)
{
    int vertexBase;
    Vec3sPacked *vert;
    int vx;
    int vy;
    int vz;

    vertexBase = g_YasuiLimitGreatGospelPolygonMeshPointers[g_YasuiLimitGreatGospelCameraEyeY];
    vert = (Vec3sPacked *)(vertexBase + vertexIdx * 8);
    vx = vert->vx;
    outVertices->r = vx;
    vy = vert->vy;
    outVertices->s = vy;
    vz = vert->vz;
    outVertices->t = vz;
}

/*
 * Initializes effect state, rotation matrix, particle pool, camera script, and timeline tasks.
 */
// FUNCTION: FF7 0x00473b84
void __cdecl BattleFx_GreatGospelBeginEffect(int targetMask, int actorIdx)
{
    int val[2];

    Battle_AllocateResourceSlot(BattleFx_GreatGospelClearEffectFlagTask);
    Battle_GetActorMaskCentroid(g_YasuiLimitGreatGospelEffectTargetMask = targetMask, (short *)val);
    ((BattleFxTimelineState *)&g_YasuiLimitGreatGospelModelAngles)->wheelAngle = g_BattleActorRecords[actorIdx].yaw + 0x800;
    RotMatrix((SVECTOR *)&g_YasuiLimitGreatGospelModelAngles, (int *)&g_YasuiLimitGreatGospelModelMatrix);
    g_YasuiLimitGreatGospelModelMatrix.t[0] = g_BattleActorRecords[actorIdx].posX;
    g_YasuiLimitGreatGospelModelMatrix.t[2] = g_BattleActorRecords[actorIdx].posZ;
    BattleFx_GreatGospelClearParticleTable();
    Battle_AllocateResourceSlot(BattleFx_GreatGospelParticlePoolTask);
    if ((rand() & 0x100) != 0) {
        BattleFx_GreatGospelSpawnCameraScript(&g_YasuiLimitGreatGospelCameraScript1, (int)&g_YasuiLimitGreatGospelModelMatrix, actorIdx);
    } else {
        BattleFx_GreatGospelSpawnCameraScript(&g_YasuiLimitGreatGospelCameraScript2, (int)&g_YasuiLimitGreatGospelModelMatrix, actorIdx);
    }
    Battle_AllocateResourceSlot(BattleFx_GreatGospelTimelineTask);
    g_BattleScriptEffectFlag = 1;
    g_BattleStageHideFlags |= 8;
}

/*
 * Allocates task slot for camera script playback.
 */
// FUNCTION: FF7 0x00473c82
void __cdecl BattleFx_GreatGospelSpawnCameraScript(void *scriptData, int matrixPtr, int actorIdx)
{
    BattleFxGreatGospelCameraSlot *slot;

    slot = (BattleFxGreatGospelCameraSlot *)BATTLE_NEW_TASK_SLOT(BattleFx_GreatGospelRunCameraScript);
    slot->scriptData = (int)scriptData;
    slot->matrixPtr = matrixPtr;
    slot->actorIdx = actorIdx;
}

/*
 * Interprets and executes camera script commands for camera eye and focus interpolation.
 */
// FUNCTION: FF7 0x00473cc2
void __cdecl BattleFx_GreatGospelRunCameraScript(void)
{
    /* VC5 hash order fixes the slots: p=easing, q=wide vector, r=task,
       s=transform flags, t=track index, u/w=scratch vectors. v and x retain
       the original unused frame space (v is the easing-loop index in the
       nine-command dialect). The opcode i follows that space. */
    CameraScriptTask *taskPtr;
    int *wideVec;
    int easedVal;
    CameraScriptVector *scratchVector;
    int trackIdx;
    int bits;
    CameraScriptVector *vecB;
    int easeIdx;
    int x[64];
    short opcode;

    taskPtr = (CameraScriptTask *)BATTLE_CURRENT_TASK_SLOT;
    scratchVector = (CameraScriptVector *)Gfx_GetPsxScratchpadPtr(0);
    vecB = scratchVector + 1;
    wideVec = (int *)(vecB + 1);
    if (g_BattleIsPaused == 0) {
        if (taskPtr->initialized == 0) {
            g_YasuiLimitGreatGospelCameraEye.frames = 0;
            g_BattleLimitGreatGospelCameraFocus.frames = 0;
            g_YasuiLimitGreatGospelCameraEye.actor = -1;
            g_BattleLimitGreatGospelCameraFocus.actor = -1;
            taskPtr->initialized = 1;
        }
        while (g_YasuiLimitGreatGospelCameraEye.frames == 0 || g_BattleLimitGreatGospelCameraFocus.frames == 0) {
            opcode = *taskPtr->cursor++;
            if (opcode & 0x40) {
                g_pYasuiLimitGreatGospelCameraTrack = &g_YasuiLimitGreatGospelCameraEye;
                g_pYasuiLimitGreatGospelCameraOther = &g_BattleLimitGreatGospelCameraFocus;
            } else {
                g_pYasuiLimitGreatGospelCameraTrack = &g_BattleLimitGreatGospelCameraFocus;
                g_pYasuiLimitGreatGospelCameraOther = &g_YasuiLimitGreatGospelCameraEye;
            }
            g_pYasuiLimitGreatGospelCameraTrack->mode = opcode & ~0xc0;
            switch (g_pYasuiLimitGreatGospelCameraTrack->mode) {
            case SUMMON_CAMERA_WAIT:
                g_pYasuiLimitGreatGospelCameraTrack->frames = BattleFx_GreatGospelReadCameraScriptOperand(&taskPtr->cursor);
                break;
            case SUMMON_CAMERA_SET_POSITION:
                g_pYasuiLimitGreatGospelCameraTrack->position.x = *taskPtr->cursor++;
                g_pYasuiLimitGreatGospelCameraTrack->position.y = *taskPtr->cursor++;
                g_pYasuiLimitGreatGospelCameraTrack->position.z = *taskPtr->cursor++;
                break;
            case SUMMON_CAMERA_MOVE_LINEAR:
                g_pYasuiLimitGreatGospelCameraTrack->frames = BattleFx_GreatGospelReadCameraScriptOperand(&taskPtr->cursor);
                g_pYasuiLimitGreatGospelCameraTrack->velocity.x = (*taskPtr->cursor++ - g_pYasuiLimitGreatGospelCameraTrack->position.x) / g_pYasuiLimitGreatGospelCameraTrack->frames;
                g_pYasuiLimitGreatGospelCameraTrack->velocity.y = (*taskPtr->cursor++ - g_pYasuiLimitGreatGospelCameraTrack->position.y) / g_pYasuiLimitGreatGospelCameraTrack->frames;
                g_pYasuiLimitGreatGospelCameraTrack->velocity.z = (*taskPtr->cursor++ - g_pYasuiLimitGreatGospelCameraTrack->position.z) / g_pYasuiLimitGreatGospelCameraTrack->frames;
                break;
            case SUMMON_CAMERA_MOVE_ORBIT:
                scratchVector->x = g_pYasuiLimitGreatGospelCameraOther->position.x - g_pYasuiLimitGreatGospelCameraTrack->position.x;
                scratchVector->y = g_pYasuiLimitGreatGospelCameraOther->position.y - g_pYasuiLimitGreatGospelCameraTrack->position.y;
                scratchVector->z = g_pYasuiLimitGreatGospelCameraOther->position.z - g_pYasuiLimitGreatGospelCameraTrack->position.z;
                g_pYasuiLimitGreatGospelCameraTrack->distance = SqrtToInt(scratchVector->x * scratchVector->x + scratchVector->y * scratchVector->y + scratchVector->z * scratchVector->z);
                g_pYasuiLimitGreatGospelCameraTrack->base = g_pYasuiLimitGreatGospelCameraTrack->position;
                g_pYasuiLimitGreatGospelCameraTrack->frames = BattleFx_GreatGospelReadCameraScriptOperand(&taskPtr->cursor);
                scratchVector->x = *taskPtr->cursor++;
                scratchVector->y = *taskPtr->cursor++;
                scratchVector->z = *taskPtr->cursor++;
                g_pYasuiLimitGreatGospelCameraTrack->velocity.x = (scratchVector->x - g_pYasuiLimitGreatGospelCameraTrack->position.x) / g_pYasuiLimitGreatGospelCameraTrack->frames;
                g_pYasuiLimitGreatGospelCameraTrack->velocity.y = (scratchVector->y - g_pYasuiLimitGreatGospelCameraTrack->position.y) / g_pYasuiLimitGreatGospelCameraTrack->frames;
                g_pYasuiLimitGreatGospelCameraTrack->velocity.z = (scratchVector->z - g_pYasuiLimitGreatGospelCameraTrack->position.z) / g_pYasuiLimitGreatGospelCameraTrack->frames;
                switch (g_pYasuiLimitGreatGospelCameraOther->mode) {
                case SUMMON_CAMERA_MOVE_LINEAR:
                    vecB->x = g_pYasuiLimitGreatGospelCameraOther->position.x + g_pYasuiLimitGreatGospelCameraOther->velocity.x * g_pYasuiLimitGreatGospelCameraOther->frames;
                    vecB->y = g_pYasuiLimitGreatGospelCameraOther->position.y + g_pYasuiLimitGreatGospelCameraOther->velocity.y * g_pYasuiLimitGreatGospelCameraOther->frames;
                    vecB->z = g_pYasuiLimitGreatGospelCameraOther->position.z + g_pYasuiLimitGreatGospelCameraOther->velocity.z * g_pYasuiLimitGreatGospelCameraOther->frames;
                    break;
                default:
                    vecB->x = g_pYasuiLimitGreatGospelCameraOther->position.x;
                    vecB->y = g_pYasuiLimitGreatGospelCameraOther->position.y;
                    vecB->z = g_pYasuiLimitGreatGospelCameraOther->position.z;
                    break;
                }
                scratchVector->x -= vecB->x;
                scratchVector->y -= vecB->y;
                scratchVector->z -= vecB->z;
                g_pYasuiLimitGreatGospelCameraTrack->delta = (SqrtToInt(scratchVector->x * scratchVector->x + scratchVector->y * scratchVector->y + scratchVector->z * scratchVector->z) - g_pYasuiLimitGreatGospelCameraTrack->distance) / g_pYasuiLimitGreatGospelCameraTrack->frames;
                break;
            case SUMMON_CAMERA_MOVE_ACCEL:
                g_pYasuiLimitGreatGospelCameraTrack->frames = BattleFx_GreatGospelReadCameraScriptOperand(&taskPtr->cursor);
                scratchVector->x = *taskPtr->cursor++ - g_pYasuiLimitGreatGospelCameraTrack->position.x;
                scratchVector->y = *taskPtr->cursor++ - g_pYasuiLimitGreatGospelCameraTrack->position.y;
                scratchVector->z = *taskPtr->cursor++ - g_pYasuiLimitGreatGospelCameraTrack->position.z;
                g_pYasuiLimitGreatGospelCameraTrack->base.x = ((scratchVector->x - g_pYasuiLimitGreatGospelCameraTrack->velocity.x * g_pYasuiLimitGreatGospelCameraTrack->frames) * 2) / (g_pYasuiLimitGreatGospelCameraTrack->frames * g_pYasuiLimitGreatGospelCameraTrack->frames);
                g_pYasuiLimitGreatGospelCameraTrack->base.y = ((scratchVector->y - g_pYasuiLimitGreatGospelCameraTrack->velocity.y * g_pYasuiLimitGreatGospelCameraTrack->frames) * 2) / (g_pYasuiLimitGreatGospelCameraTrack->frames * g_pYasuiLimitGreatGospelCameraTrack->frames);
                g_pYasuiLimitGreatGospelCameraTrack->base.z = ((scratchVector->z - g_pYasuiLimitGreatGospelCameraTrack->velocity.z * g_pYasuiLimitGreatGospelCameraTrack->frames) * 2) / (g_pYasuiLimitGreatGospelCameraTrack->frames * g_pYasuiLimitGreatGospelCameraTrack->frames);
                break;
            case SUMMON_CAMERA_MOVE_EASED:
                g_pYasuiLimitGreatGospelCameraTrack->frames = BattleFx_GreatGospelReadCameraScriptOperand(&taskPtr->cursor);
                g_pYasuiLimitGreatGospelCameraTrack->easing = *taskPtr->cursor++;
                g_pYasuiLimitGreatGospelCameraTrack->distance = 0;
                g_pYasuiLimitGreatGospelCameraTrack->delta = 0x1000 / g_pYasuiLimitGreatGospelCameraTrack->frames;
                g_pYasuiLimitGreatGospelCameraTrack->base.x = g_pYasuiLimitGreatGospelCameraTrack->position.x;
                g_pYasuiLimitGreatGospelCameraTrack->base.y = g_pYasuiLimitGreatGospelCameraTrack->position.y;
                g_pYasuiLimitGreatGospelCameraTrack->base.z = g_pYasuiLimitGreatGospelCameraTrack->position.z;
                g_pYasuiLimitGreatGospelCameraTrack->velocity.x = *taskPtr->cursor++ - g_pYasuiLimitGreatGospelCameraTrack->position.x;
                g_pYasuiLimitGreatGospelCameraTrack->velocity.y = *taskPtr->cursor++ - g_pYasuiLimitGreatGospelCameraTrack->position.y;
                g_pYasuiLimitGreatGospelCameraTrack->velocity.z = *taskPtr->cursor++ - g_pYasuiLimitGreatGospelCameraTrack->position.z;
                break;
            case SUMMON_CAMERA_ATTACH_BONE:
                if ((g_pYasuiLimitGreatGospelCameraTrack->actor = *taskPtr->cursor++) == 0)
                    g_pYasuiLimitGreatGospelCameraTrack->actor = taskPtr->actor;
                g_pYasuiLimitGreatGospelCameraTrack->bone = *taskPtr->cursor++;
                break;
            case SUMMON_CAMERA_DETACH:
                g_pYasuiLimitGreatGospelCameraTrack->actor = -1;
                break;
            case SUMMON_CAMERA_HOLD_OUTPUT:
                g_pYasuiLimitGreatGospelCameraTrack->frames = BattleFx_GreatGospelReadCameraScriptOperand(&taskPtr->cursor);
                break;
            default:
                taskPtr->active = -1;
                return;
            }
        }
        g_pYasuiLimitGreatGospelCameraTrack = &g_YasuiLimitGreatGospelCameraEye;
        g_pYasuiLimitGreatGospelCameraOther = &g_BattleLimitGreatGospelCameraFocus;
        for (trackIdx = 0; trackIdx < 2; trackIdx++) {
            switch (g_pYasuiLimitGreatGospelCameraTrack->mode) {
            case SUMMON_CAMERA_WAIT:
                break;
            case SUMMON_CAMERA_MOVE_ACCEL:
                g_pYasuiLimitGreatGospelCameraTrack->velocity.x += g_pYasuiLimitGreatGospelCameraTrack->base.x;
                g_pYasuiLimitGreatGospelCameraTrack->velocity.y += g_pYasuiLimitGreatGospelCameraTrack->base.y;
                g_pYasuiLimitGreatGospelCameraTrack->velocity.z += g_pYasuiLimitGreatGospelCameraTrack->base.z;
            case SUMMON_CAMERA_MOVE_LINEAR:
                g_pYasuiLimitGreatGospelCameraTrack->position.x += g_pYasuiLimitGreatGospelCameraTrack->velocity.x;
                g_pYasuiLimitGreatGospelCameraTrack->position.y += g_pYasuiLimitGreatGospelCameraTrack->velocity.y;
                g_pYasuiLimitGreatGospelCameraTrack->position.z += g_pYasuiLimitGreatGospelCameraTrack->velocity.z;
                break;
            case SUMMON_CAMERA_MOVE_ORBIT:
                g_pYasuiLimitGreatGospelCameraTrack->base.x += g_pYasuiLimitGreatGospelCameraTrack->velocity.x;
                g_pYasuiLimitGreatGospelCameraTrack->base.y += g_pYasuiLimitGreatGospelCameraTrack->velocity.y;
                g_pYasuiLimitGreatGospelCameraTrack->base.z += g_pYasuiLimitGreatGospelCameraTrack->velocity.z;
                g_pYasuiLimitGreatGospelCameraTrack->distance += g_pYasuiLimitGreatGospelCameraTrack->delta;
                wideVec[0] = g_pYasuiLimitGreatGospelCameraOther->position.x - g_pYasuiLimitGreatGospelCameraTrack->base.x;
                wideVec[1] = g_pYasuiLimitGreatGospelCameraOther->position.y - g_pYasuiLimitGreatGospelCameraTrack->base.y;
                wideVec[2] = g_pYasuiLimitGreatGospelCameraOther->position.z - g_pYasuiLimitGreatGospelCameraTrack->base.z;
                VectorNormalToSVector(wideVec, (short *)scratchVector);
                g_pYasuiLimitGreatGospelCameraTrack->position.x = g_pYasuiLimitGreatGospelCameraOther->position.x - ((scratchVector->x * g_pYasuiLimitGreatGospelCameraTrack->distance) >> 12);
                g_pYasuiLimitGreatGospelCameraTrack->position.y = g_pYasuiLimitGreatGospelCameraOther->position.y - ((scratchVector->y * g_pYasuiLimitGreatGospelCameraTrack->distance) >> 12);
                g_pYasuiLimitGreatGospelCameraTrack->position.z = g_pYasuiLimitGreatGospelCameraOther->position.z - ((scratchVector->z * g_pYasuiLimitGreatGospelCameraTrack->distance) >> 12);
                break;
            case SUMMON_CAMERA_MOVE_EASED:
                g_pYasuiLimitGreatGospelCameraTrack->distance += g_pYasuiLimitGreatGospelCameraTrack->delta;
                easedVal = g_pYasuiLimitGreatGospelCameraTrack->distance;
                for (easeIdx = 0; easeIdx < g_pYasuiLimitGreatGospelCameraTrack->easing; easeIdx++)
                    easedVal = SinFixed(easedVal / 4);
                g_pYasuiLimitGreatGospelCameraTrack->position.x = g_pYasuiLimitGreatGospelCameraTrack->base.x + ((g_pYasuiLimitGreatGospelCameraTrack->velocity.x * easedVal) >> 12);
                g_pYasuiLimitGreatGospelCameraTrack->position.y = g_pYasuiLimitGreatGospelCameraTrack->base.y + ((g_pYasuiLimitGreatGospelCameraTrack->velocity.y * easedVal) >> 12);
                g_pYasuiLimitGreatGospelCameraTrack->position.z = g_pYasuiLimitGreatGospelCameraTrack->base.z + ((g_pYasuiLimitGreatGospelCameraTrack->velocity.z * easedVal) >> 12);
                break;
            }
            g_pYasuiLimitGreatGospelCameraTrack->frames--;
            g_pYasuiLimitGreatGospelCameraTrack = &g_BattleLimitGreatGospelCameraFocus;
            g_pYasuiLimitGreatGospelCameraOther = &g_YasuiLimitGreatGospelCameraEye;
        }
    }
    if (taskPtr->matrix) {
        if (g_YasuiLimitGreatGospelCameraEye.mode != SUMMON_CAMERA_HOLD_OUTPUT) {
            SetRotMatrix((void *)taskPtr->matrix);
            SetTransMatrix((void *)taskPtr->matrix);
            if (g_YasuiLimitGreatGospelCameraEye.actor == -1) {
                RotTransPoint(&g_YasuiLimitGreatGospelCameraEye.position, wideVec, &bits);
                g_BattleCameraPosition.cameraPosX = wideVec[0];
                g_BattleCameraPosition.cameraPosY = wideVec[1];
                g_BattleCameraPosZ = wideVec[2];
            } else {
                RotateSVectorByInstalledMatrix(&g_YasuiLimitGreatGospelCameraEye.position, wideVec);
                if (g_YasuiLimitGreatGospelCameraEye.bone != -1) {
                    Battle_GetBoneWorldPos(g_YasuiLimitGreatGospelCameraEye.actor, g_YasuiLimitGreatGospelCameraEye.bone, (short *)scratchVector);
                } else {
                    scratchVector->x = g_BattleActorRecords[g_YasuiLimitGreatGospelCameraEye.actor].posX;
                    scratchVector->y = g_BattleActorRecords[g_YasuiLimitGreatGospelCameraEye.actor].posY;
                    scratchVector->z = g_BattleActorRecords[g_YasuiLimitGreatGospelCameraEye.actor].posZ;
                }
                g_BattleCameraPosition.cameraPosX = wideVec[0] + scratchVector->x;
                g_BattleCameraPosition.cameraPosY = wideVec[1] + scratchVector->y;
                g_BattleCameraPosZ = wideVec[2] + scratchVector->z;
                SetRotMatrix((void *)taskPtr->matrix);
                SetTransMatrix((void *)taskPtr->matrix);
            }
        }
        if (g_BattleLimitGreatGospelCameraFocus.mode != SUMMON_CAMERA_HOLD_OUTPUT) {
            if (g_BattleLimitGreatGospelCameraFocus.actor == -1) {
                RotTransPoint(&g_BattleLimitGreatGospelCameraFocus.position, wideVec, &bits);
                g_BattleCameraFocalPoint.focalPointX = wideVec[0];
                g_BattleCameraFocalPoint.focalPointY = wideVec[1];
                g_BattleCameraFocusZ = wideVec[2];
            } else {
                RotateSVectorByInstalledMatrix(&g_BattleLimitGreatGospelCameraFocus.position, wideVec);
                if (g_BattleLimitGreatGospelCameraFocus.bone != -1) {
                    Battle_GetBoneWorldPos(g_BattleLimitGreatGospelCameraFocus.actor, g_BattleLimitGreatGospelCameraFocus.bone, (short *)scratchVector);
                } else {
                    scratchVector->x = g_BattleActorRecords[g_BattleLimitGreatGospelCameraFocus.actor].posX;
                    scratchVector->y = g_BattleActorRecords[g_BattleLimitGreatGospelCameraFocus.actor].posY;
                    scratchVector->z = g_BattleActorRecords[g_BattleLimitGreatGospelCameraFocus.actor].posZ;
                }
                g_BattleCameraFocalPoint.focalPointX = wideVec[0] + scratchVector->x;
                g_BattleCameraFocalPoint.focalPointY = wideVec[1] + scratchVector->y;
                g_BattleCameraFocusZ = wideVec[2] + scratchVector->z;
            }
        }
    } else {
        if (g_YasuiLimitGreatGospelCameraEye.mode != SUMMON_CAMERA_HOLD_OUTPUT) {
            *(int *)&g_BattleCameraPosition = *(int *)&g_YasuiLimitGreatGospelCameraEye.position;
            *(int *)&g_BattleCameraPosZ = *(int *)&g_YasuiLimitGreatGospelCameraEye.position.z;
        }
        if (g_BattleLimitGreatGospelCameraFocus.mode != SUMMON_CAMERA_HOLD_OUTPUT) {
            *(int *)&g_BattleCameraFocalPoint = *(int *)&g_BattleLimitGreatGospelCameraFocus.position;
            *(int *)&g_BattleCameraFocusZ = *(int *)&g_BattleLimitGreatGospelCameraFocus.position.z;
        }
    }
}

/*
 * Reads a 16-bit operand from the camera script command stream.
 */
// FUNCTION: FF7 0x00474c04
short __cdecl BattleFx_GreatGospelReadCameraScriptOperand(short **scriptPtr)
{
    int val;

    val = **scriptPtr;
    (*scriptPtr)++;
    if (val < 0) {
        val = (&g_YasuiLimitGreatGospelTaskStatePtrs.limitEvaCameraOperandWord)[-val];
    }
    return (short)val;
}

/*
 * Clears the active particle callback table.
 */
// FUNCTION: FF7 0x00474c3e
void __cdecl BattleFx_GreatGospelClearParticleTable(void)
{
    int i;

    for (i = 0; i < 300; i++) {
        g_YasuiLimitEvaParticleCallbacks[i] = 0;
    }
}

/*
 * Iterates active particle pool entries, invoking each callback and clearing retired particles.
 */
// FUNCTION: FF7 0x00474c71
void __cdecl BattleFx_GreatGospelParticlePoolTask(void)
{
    int activeCount;
    BattleTaskSlot *task;
    int particleIdx;

    task = BATTLE_CURRENT_TASK_SLOT;
    activeCount = 0;
    for (particleIdx = 0; particleIdx < 300; particleIdx++) {
        if (g_YasuiLimitEvaParticleCallbacks[particleIdx] != 0) {
            g_YasuiLimitEvaParticleCallbacks[particleIdx](particleIdx * 0x14 + (int)&g_YasuiLimitGreatGospelParticleRecords);
            if (g_YasuiLimitGreatGospelParticleRecords[particleIdx].state == -1) {
                g_YasuiLimitEvaParticleCallbacks[particleIdx] = 0;
            } else {
                activeCount++;
            }
        }
    }
    if (activeCount == 0 && g_BattleSecondaryTaskActiveCount <= 1) {
        task->ownerSlot = BATTLE_TASK_FREE;
    }
}

/*
 * Master timeline task managing effect phases, sound effects, emitters, and models.
 */
// FUNCTION: FF7 0x00474d1c
void __cdecl BattleFx_GreatGospelTimelineTask(void)
{
    int angle;
    int rad;
    int frame;
    int spawnIdx;
    BattleTaskSlot *task;
    BattleFxEvaTimeline *child;
    task = BATTLE_CURRENT_TASK_SLOT;
    MultiplyMatrix(&g_BattleCameraTransform, &g_YasuiLimitGreatGospelModelMatrix, &g_YasuiLimitGreatGospelViewMatrix);
    if (g_BattleIsPaused != 0) {
        return;
    }
    frame = task->frameCounter;
    if (frame < 14) {
        if (frame == 0) {
            g_BattleFxTimelineState.red = 0;
            g_BattleFxTimelineState.channel1 = 0;
            g_BattleFxTimelineState.channel2 = 0;
            Battle_StartFixedPointRamp(0x800, 10);
        }
        if (frame == 0) {
            child = (BattleFxEvaTimeline *)BATTLE_NEW_TASK_SLOT(BattleFx_GreatGospelFallingStreakEmitterTask);
        }
        if (frame == 0) {
            Battle_DispatchSfxOpcodeDirect(SOUND_SFX_PLAY_1, 0x40, 0x242);
        }
    } else {
        frame -= 14;
        if (frame < 8) { /* empty first arm: lib/codegen.h */
        } else {
            frame -= 8;
            if (frame < 8) { /* empty first arm: lib/codegen.h */
            } else {
                frame -= 8;
                if (frame < 10) { /* empty first arm: lib/codegen.h */
                } else {
                    frame -= 10;
                    if (frame < 25) {
                        if (frame == 0) {
                            child = (BattleFxEvaTimeline *)BATTLE_NEW_TASK_SLOT(BattleFx_GreatGospelDiscardedColorScaleRampTask);
                            Battle_StartFixedPointRamp(0, 25);
                        }
                    } else {
                        frame -= 25;
                        if (frame < 10) {
                            if (frame == 0) {
                                child = (BattleFxEvaTimeline *)BATTLE_NEW_TASK_SLOT(BattleFx_GreatGospelSteppedModelTask);
                            }
                        } else {
                            frame -= 10;
                            if (frame < 5) { /* empty first arm: lib/codegen.h */
                            } else {
                                frame -= 5;
                                if (frame < 5) { /* empty first arm: lib/codegen.h */
                                } else {
                                    frame -= 5;
                                    if (frame < 20) { /* empty first arm: lib/codegen.h */
                                    } else {
                                        frame -= 20;
                                        if (frame < 10) {
                                            if (frame == 0) {
                                                child = (BattleFxEvaTimeline *)BATTLE_NEW_TASK_SLOT(BattleFx_GreatGospelSpinningModelTask);
                                                for (spawnIdx = 0; spawnIdx < 3; spawnIdx++) {
                                                    child = (BattleFxEvaTimeline *)BATTLE_NEW_TASK_SLOT(BattleFx_GreatGospelSpiralingModelTask);
                                                    child->spiral.index = rand() % 10;
                                                    angle = (spawnIdx << 12) / 3 + rand() % 0x155;
                                                    rad = (UNFOLDED(0) ? 0x1F4 : rand() % 100 + 400);
                                                    child->spiral.radius = rad;
                                                    child->spiral.offsetY = (UNFOLDED(0) ? 0xFFFFDECC : rand() % 1500 - 10000);
                                                    child->spiral.velocityY = rand() % 40 - 20;
                                                    child->spiral.rotX = 0x200 /* 45 deg */;
                                                    child->spiral.angle = angle;
                                                    child->spiral.rotZ = 0;
                                                    child->spiral.angleVelocity = (rand() % 64) - 0x20;
                                                }
                                                child = (BattleFxEvaTimeline *)BATTLE_NEW_TASK_SLOT(BattleFx_GreatGospelGrowingFadeModelEmitterTask);
                                                for (spawnIdx = 0; spawnIdx < 5; spawnIdx++) {
                                                    child = (BattleFxEvaTimeline *)BATTLE_NEW_TASK_SLOT(BattleFx_GreatGospelExpandingFadeModelTask);
                                                    child->particle.posX = 0;
                                                    child->particle.posY = 0xFDA8;
                                                    child->particle.posZ = 4096;
                                                    child->particle.velocityX = spawnIdx * 1000 / 5;
                                                    child->particle.velocityY = spawnIdx * 1200 / 5;
                                                    child->particle.velocityZ = UNFOLDED(0) / 5;
                                                    child->particle.scale = (UNFOLDED(0) ? 0x400 : rand() % 0x300 + 0x100);
                                                }
                                            }
                                        } else {
                                            frame -= 10;
                                            if (frame < 20) { /* empty first arm: lib/codegen.h */
                                            } else {
                                                frame -= 20;
                                                if (frame < 30) {
                                                    if (frame == 0) {
                                                        child = (BattleFxEvaTimeline *)BATTLE_NEW_TASK_SLOT(BattleFx_GreatGospelWideGrowingFadeModelEmitterTask);
                                                        Battle_CreateBitPatternCallbackTask(g_YasuiLimitGreatGospelEffectTargetMask, 0, 0, BattleFx_GreatGospelSpawnPerTarget);
                                                    }
                                                } else {
                                                    g_BattleStageHideFlags = 0;
                                                    task->ownerSlot = BATTLE_TASK_FREE;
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
 * Emitter task spawning falling streak particles across the battlefield.
 */
// FUNCTION: FF7 0x0047518a
void __cdecl BattleFx_GreatGospelFallingStreakEmitterTask(void)
{
    int frameIndex;
    int padSlot[2]; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    BattleFxLimitStardustRayQuadState *taskPtr;
    int shift;
    int randX8;
    BattleFxGreatGospelStreakParticle *streak;
    int emitAmount;
    int ratio;
    int valueZ;

    taskPtr = (BattleFxLimitStardustRayQuadState *)BATTLE_CURRENT_TASK_SLOT;
    if (g_BattleIsPaused != 0) {
        return;
    }
    frameIndex = taskPtr->index;
    if (frameIndex < 22) {
        ratio = (frameIndex << 12) / 22;
        emitAmount = ratio << 12 >> 12;
        shift = 0;
    } else {
        frameIndex -= 22;
        if (frameIndex < 18) {
            emitAmount = 4096;
            shift = 0;
        } else {
            frameIndex -= 18;
            if (frameIndex < 20) {
                ratio = (frameIndex << 12) / 20;
                emitAmount = 4096 - ratio << 12 >> 12;
                shift = 1;
            } else {
                taskPtr->ownerSlot = BATTLE_TASK_FREE;
                return;
            }
        }
    }
    emitAmount = (emitAmount * taskPtr->index & 0xFF) + emitAmount;
    while (emitAmount >= 256) {
        streak = (BattleFxGreatGospelStreakParticle *)(BattleFx_GreatGospelClaimParticleRecord((int)BattleFx_GreatGospelFallingStreakTask));
        if (DEAD_IN_RETAIL != 0) {
            randX8 = 2000;
        } else {
            randX8 = rand() % 4000 - 2000;
        }
        streak->posX = randX8 >> shift;
        streak->posY = rand() % 500 - 5000;
        if (DEAD_IN_RETAIL != 0) {
            valueZ = 2000;
        } else {
            valueZ = rand() % 4000 - 2000;
        }
        streak->posZ = valueZ >> shift;
        streak->velocityX = 0;
        streak->velocityY = 500;
        streak->velocityZ = 0xFFCE;
        emitAmount -= 256;
    }
    (taskPtr->index)++;
}

/*
 * Claims a free slot in the particle callback table.
 */
// FUNCTION: FF7 0x00475348
int __cdecl BattleFx_GreatGospelClaimParticleRecord(int callback)
{
    int i;

    for (i = 0; i < 300; i++) {
        if (g_YasuiLimitEvaParticleCallbacks[i] == 0) {
            g_YasuiLimitEvaParticleCallbacks[i] = (void (__cdecl *)(int))callback;
            g_YasuiLimitGreatGospelParticleRecords[i].state = 0;
            g_YasuiLimitGreatGospelParticleRecords[i].frameIndex = 0;
            return i * 0x14 + (int)&g_YasuiLimitGreatGospelParticleRecords;
        }
    }
    return 0;
}

/*
 * Updates a falling light streak particle until it impacts the ground.
 */
// FUNCTION: FF7 0x004753b4
void __cdecl BattleFx_GreatGospelFallingStreakTask(BattleFxMeshShardSlot *particleRecord)
{
    BattleFxGreatGospelStreakParticle *impact;
    BattleFxGreatGospelRenderStateBlock *packet;

    if ((g_YasuiLimitGreatGospelStreakBlockReady & 1) == 0) {
        g_YasuiLimitGreatGospelStreakBlockReady |= 1;
        g_YasuiLimitGreatGospelTaskStatePtrs.streakState = (BattleFxGreatGospelStreakState *)Gfx_GetPsxScratchpadPtr(0);
    }
    g_YasuiLimitGreatGospelTaskStatePtrs.streakState->posX = particleRecord->x + particleRecord[1].x;
    g_YasuiLimitGreatGospelTaskStatePtrs.streakState->posY = particleRecord->y + particleRecord[1].y;
    g_YasuiLimitGreatGospelTaskStatePtrs.streakState->posZ = particleRecord[1].z + particleRecord[2].z;
    if (g_YasuiLimitGreatGospelTaskStatePtrs.streakState->posY > 0) {
        impact = (BattleFxGreatGospelStreakParticle *)(BattleFx_GreatGospelClaimParticleRecord((int)BattleFx_GreatGospelStreakImpactSpriteTask));
        impact->posX = g_YasuiLimitGreatGospelTaskStatePtrs.streakState->posX;
        impact->posY = 0;
        impact->posZ = g_YasuiLimitGreatGospelTaskStatePtrs.streakState->posZ;
        particleRecord->z = BATTLE_TASK_FREE;
    } else {
        SetRotMatrix(&g_YasuiLimitGreatGospelViewMatrix);
        SetTransMatrix(&g_YasuiLimitGreatGospelViewMatrix);
        RefreshGlobalTransformState();
        packet = (BattleFxGreatGospelRenderStateBlock *)Gfx_GetPsxPacketScratchPtr();
        g_YasuiLimitGreatGospelTaskStatePtrs.streakState->depth = Gfx_TransformTriangleReturnDepthAlt((char *)particleRecord + 4, (SVECTOR *)g_YasuiLimitGreatGospelTaskStatePtrs.streakState, (SVECTOR *)g_YasuiLimitGreatGospelTaskStatePtrs.streakState, &g_YasuiLimitGreatGospelTaskStatePtrs.streakState->pad_0C, &g_YasuiLimitGreatGospelTaskStatePtrs.streakState->flags);
        if ((g_YasuiLimitGreatGospelTaskStatePtrs.streakState->flags & 0x60000) == 0) {
            packet->tag = 0x4000000;
            packet->color0 = 0x52202020;
            packet->color1 = 0x606060;
            Gfx_DrawPsxPrimitive(packet);
            g_YasuiLimitGreatGospelDrawListHead = (int)packet;
        }
        if (g_BattleIsPaused == 0) {
            particleRecord->x = g_YasuiLimitGreatGospelTaskStatePtrs.streakState->posX;
            particleRecord->y = g_YasuiLimitGreatGospelTaskStatePtrs.streakState->posY;
            particleRecord[1].z = g_YasuiLimitGreatGospelTaskStatePtrs.streakState->posZ;
        }
    }
}

/*
 * Animates an impact splash sprite on the ground after streak landing.
 */
// FUNCTION: FF7 0x00475568
void __cdecl BattleFx_GreatGospelStreakImpactSpriteTask(BattleFxGreatGospelStreakParticle *particleRecord)
{
    if ((g_YasuiLimitGreatGospelImpactBlockReady & 1) == 0) {
        g_YasuiLimitGreatGospelImpactBlockReady |= 1;
        g_pYasuiLimitGreatGospelImpactMatrix = (PsxMatrix *)Gfx_GetPsxScratchpadPtr(0);
    }
    (g_YasuiLimitGreatGospelSpriteRequest.animBlock) = Gfx_ModelTableGetLoadedRecord(6, g_pYasuiLimitGreatGospelModelTable);
    g_YasuiLimitGreatGospelSpriteRequest.limitEvaSpriteResource = Gfx_ModelTableGetSpriteObject(6, g_pYasuiLimitGreatGospelModelTable);
    g_YasuiLimitGreatGospelBillboardTransform.limitEvaBillboardParticleWordA = particleRecord->posX;
    g_YasuiLimitGreatGospelBillboardTransform.limitEvaBillboardParticleWordB = particleRecord->posZ;
    MultiplyMatrix(&g_YasuiLimitGreatGospelViewMatrix, (int *)&g_YasuiLimitGreatGospelBillboardTransform, g_pYasuiLimitGreatGospelImpactMatrix);
    SetRotMatrix(g_pYasuiLimitGreatGospelImpactMatrix);
    SetTransMatrix(g_pYasuiLimitGreatGospelImpactMatrix);
    g_YasuiLimitGreatGospelSpriteRequest.limitEvaSpriteFrameIndex = particleRecord->frameIndex;
    g_YasuiLimitGreatGospelDrawListHead = BattleFx_SubmitSpriteDraw(&g_YasuiLimitGreatGospelSpriteRequest, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_YasuiLimitGreatGospelDrawListHead);
    if (g_BattleIsPaused == 0 && (g_YasuiLimitGreatGospelSpriteRequest.animBlock) != 0) {
        (particleRecord->frameIndex)++;
        if (particleRecord->frameIndex >= *(int *)((char *)*(int *)(g_YasuiLimitGreatGospelSpriteRequest.animBlock) + 4)) {
            particleRecord->state = BATTLE_TASK_FREE;
        }
    }
}

/*
 * Animates color scaling and fading for model mesh.
 */
// FUNCTION: FF7 0x00475687
void __cdecl BattleFx_GreatGospelDiscardedColorScaleRampTask(void)
{
    int frameIndex;
    BattleTaskSlot *rec;
    int unused; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    int scale;
    int stackWords; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    int clr;
    int ratio;

    rec = BATTLE_CURRENT_TASK_SLOT;
    frameIndex = rec->frameCounter;
    if (frameIndex < 25) {
        ratio = (frameIndex << 12) / 25;
        clr = (ratio * 255) >> 12;
        clr = clr | (clr << 8) | (clr << 16);
        scale = 0xA00 /* 0.625 */;
    } else {
        frameIndex -= 25;
        if (frameIndex < 10) {
            clr = 0xFFFFFF;
            scale = 0xA00 /* 0.625 */;
        } else {
            frameIndex -= 10;
            if (frameIndex < 30) {
                ratio = (frameIndex << 12) / 30;
                clr = 0xFFFFFF;
                scale = ((ratio * 0x3E00) >> 12) + 0xA00;
            } else {
                rec->ownerSlot = BATTLE_TASK_FREE;
                return;
            }
        }
    }
    if (g_BattleIsPaused == 0) {
        (rec->frameCounter)++;
    }
}

/*
 * Controls stepped model scaling and visibility transitions.
 */
// FUNCTION: FF7 0x00475777
void __cdecl BattleFx_GreatGospelSteppedModelTask(void)
{
    BattleTaskSlot *rec;
    int frameIndex;
    int ratio;

    rec = BATTLE_CURRENT_TASK_SLOT;
    if ((g_YasuiLimitGreatGospelSteppedBlockReady & 1) == 0) {
        g_YasuiLimitGreatGospelSteppedBlockReady |= 1;
        g_pYasuiLimitGreatGospelSteppedMatrix = (PsxMatrix *)Gfx_GetPsxScratchpadPtr(0);
    }
    ((YasuiLimitGreatGospelModelDrawData *)&g_YasuiLimitGreatGospelModelDrawData)->stepped.modelResource = Gfx_ModelTableGetRenderObject(2, g_pYasuiLimitGreatGospelModelTable);
    frameIndex = rec->frameCounter;
    if (frameIndex < 40) {
        ratio = (frameIndex << 12) / 40;
        ((YasuiLimitGreatGospelModelDrawData *)&g_YasuiLimitGreatGospelModelDrawData)->stepped.scale = ratio << 4 >> 12;
    } else {
        rec->ownerSlot = BATTLE_TASK_FREE;
        return;
    }
    MultiplyMatrix(&g_YasuiLimitGreatGospelViewMatrix, &((YasuiLimitGreatGospelModelDrawData *)&g_YasuiLimitGreatGospelModelDrawData)->steppedMatrix, g_pYasuiLimitGreatGospelSteppedMatrix);
    SetRotMatrix(g_pYasuiLimitGreatGospelSteppedMatrix);
    SetTransMatrix(g_pYasuiLimitGreatGospelSteppedMatrix);
    g_YasuiLimitGreatGospelDrawListHead = BattleFx_SubmitModelDraw((BattleFxModelDraw *)&((YasuiLimitGreatGospelModelDrawData *)&g_YasuiLimitGreatGospelModelDrawData)->stepped, g_BattleCurrentOrderingTable + BATTLE_OT_SORTED_LAST, 0, g_YasuiLimitGreatGospelDrawListHead);
    if (g_BattleIsPaused == 0) {
        (rec->frameCounter)++;
    }
}

/*
 * Updates spinning light model rotation and rendering.
 */
// FUNCTION: FF7 0x0047588d
void __cdecl BattleFx_GreatGospelSpinningModelTask(void)
{
    BattleTaskSlot *task;

    task = BATTLE_CURRENT_TASK_SLOT;
    if ((g_YasuiLimitGreatGospelSpinBlockReady & 1) == 0) {
        g_YasuiLimitGreatGospelSpinBlockReady |= 1;
        g_pYasuiLimitGreatGospelSpinMatrix = (PsxMatrix *)Gfx_GetPsxScratchpadPtr(0);
    }
    ((YasuiLimitGreatGospelModelDrawData *)&g_YasuiLimitGreatGospelModelDrawData)->spinning.modelResource = Gfx_ModelTableGetRenderObject(3, g_pYasuiLimitGreatGospelModelTable);
    MultiplyMatrix(&g_YasuiLimitGreatGospelViewMatrix, &((YasuiLimitGreatGospelModelDrawData *)&g_YasuiLimitGreatGospelModelDrawData)->spinningMatrix, g_pYasuiLimitGreatGospelSpinMatrix);
    SetRotMatrix(g_pYasuiLimitGreatGospelSpinMatrix);
    SetTransMatrix(g_pYasuiLimitGreatGospelSpinMatrix);
    g_YasuiLimitGreatGospelDrawListHead = BattleFx_SubmitModelDraw((BattleFxModelDraw *)&((YasuiLimitGreatGospelModelDrawData *)&g_YasuiLimitGreatGospelModelDrawData)->spinning, g_BattleCurrentOrderingTable + BATTLE_OT_SORTED_LAST, 0, g_YasuiLimitGreatGospelDrawListHead);
    if (g_BattleIsPaused == 0) {
        (task->frameCounter)++;
        if (task->frameCounter >= 30) {
            task->ownerSlot = BATTLE_TASK_FREE;
        } else {
            RotateMatrixY(-4, &((YasuiLimitGreatGospelModelDrawData *)&g_YasuiLimitGreatGospelModelDrawData)->spinningMatrix);
        }
    }
}

/*
 * Updates spiraling model rotation, ascending translation, and scale.
 */
// FUNCTION: FF7 0x00475989
void __cdecl BattleFx_GreatGospelSpiralingModelTask(void)
{
    BattleFxGreatGospelSpiral *p;
    char q[12];

    p = (BattleFxGreatGospelSpiral *)BATTLE_CURRENT_TASK_SLOT;
    {
        SVECTOR r = {0, 0, 0};

        if ((g_YasuiLimitGreatGospelSpiralBlockReady & 1) == 0) {
            g_YasuiLimitGreatGospelSpiralBlockReady |= 1;
            g_pYasuiLimitGreatGospelSpiralBlock = (YasuiLimitGreatGospelScratchBlock *)Gfx_GetPsxScratchpadPtr(0);
        }
        g_YasuiLimitGreatGospelModelHeader0[0] = Gfx_ModelTableGetRenderObject(0, g_pYasuiLimitGreatGospelModelTable);
        g_YasuiLimitGreatGospelCameraEyeY = p->index;
        if (g_YasuiLimitGreatGospelModelHeader0[0] != 0) {
            Gfx_ForEachPolygonSetPart((DxGroupPartCallback)BattleFx_GreatGospelCopyPolygonSetVertices, *(int *)(g_YasuiLimitGreatGospelModelHeader0[0] + 4));
        }
        RotMatrix((SVECTOR *)&p->rotX, (int *)&g_pYasuiLimitGreatGospelSpiralBlock->matrix);
        g_pYasuiLimitGreatGospelSpiralBlock->matrix.t[0] = p->radius * SinFixed(p->angle) >> 12;
        g_pYasuiLimitGreatGospelSpiralBlock->matrix.t[1] = p->offsetY;
        g_pYasuiLimitGreatGospelSpiralBlock->matrix.t[2] = p->radius * CosFixed(p->angle) >> 12;
        g_pYasuiLimitGreatGospelSpiralBlock->scaleZ = 0x100 /* 0.0625 */;
        g_pYasuiLimitGreatGospelSpiralBlock->scaleY = 0x100 /* 0.0625 */;
        g_pYasuiLimitGreatGospelSpiralBlock->scaleX = 0x100 /* 0.0625 */;
        ScaleMatrix(&g_pYasuiLimitGreatGospelSpiralBlock->matrix, g_pYasuiLimitGreatGospelSpiralBlock);
        MultiplyMatrix(&g_YasuiLimitGreatGospelViewMatrix, &g_pYasuiLimitGreatGospelSpiralBlock->matrix, &g_pYasuiLimitGreatGospelSpiralBlock->matrix);
        SetRotMatrix(&g_pYasuiLimitGreatGospelSpiralBlock->matrix);
        SetTransMatrix(&g_pYasuiLimitGreatGospelSpiralBlock->matrix);
        g_YasuiLimitGreatGospelDrawListHead = BattleFx_SubmitModelDraw((BattleFxModelDraw *)&g_YasuiLimitGreatGospelModelHeader0, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_YasuiLimitGreatGospelDrawListHead);
        if (g_BattleIsPaused == 0) {
            (p->timer)++;
            if (p->timer >= 30) {
                p->index = BATTLE_TASK_FREE;
            } else {
                p->index = (p->index + 1) % 10;
                p->offsetY += p->velocityY;
                p->angle += p->angleVelocity;
            }
        }
    }
}

/*
 * Emitter spawning growing fading model instances over time.
 */
// FUNCTION: FF7 0x00475bb7
void __cdecl BattleFx_GreatGospelGrowingFadeModelEmitterTask(void)
{
    BattleTaskSlot *pEmitterTask;
    int padGap; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    int angle;
    BattleFxGreatGospelFadeEmitter *child;
    int i;

    pEmitterTask = BATTLE_CURRENT_TASK_SLOT;
    if (g_BattleIsPaused != 0) {
        return;
    }
    for (i = 0; i < 1; i++) {
        child = (BattleFxGreatGospelFadeEmitter *)BATTLE_NEW_TASK_SLOT(BattleFx_GreatGospelGrowingFadeModelTask);
        angle = rand() & 0xFFF;
        child->offsetSin = SinFixed(angle) * 0x1F4 >> 12;
        child->offsetY = -0x2710;
        child->offsetCos = CosFixed(angle) * 0x1F4 >> 12;
        child->angleX = 0x200 /* 45 deg */;
        child->angle = angle;
        child->angleZ = 0;
    }
    (pEmitterTask->frameCounter)++;
    if (pEmitterTask->frameCounter >= 20) {
        pEmitterTask->ownerSlot = BATTLE_TASK_FREE;
    }
}

/*
 * Animates a growing fading model with scale and alpha transitions.
 */
// FUNCTION: FF7 0x00475cb1
void __cdecl BattleFx_GreatGospelGrowingFadeModelTask(void)
{
    int frame;
    BattleFxGreatGospelFadeSlot *task;
    int ratio;

    task = (BattleFxGreatGospelFadeSlot *)BATTLE_CURRENT_TASK_SLOT;
    if ((g_YasuiLimitGreatGospelFadeBlockReady & 1) == 0) {
        g_YasuiLimitGreatGospelFadeBlockReady |= 1;
        g_YasuiLimitGreatGospelTaskStatePtrs.fadeState = (YasuiLimitGreatGospelScratchBlock *)Gfx_GetPsxScratchpadPtr(0);
    }
    (g_YasuiLimitGreatGospelModelHeader1.growFadeModelResource) = Gfx_ModelTableGetRenderObject(1, g_pYasuiLimitGreatGospelModelTable);
    g_YasuiLimitGreatGospelTaskStatePtrs.fadeState->scaleZ = 0x1000 /* 1.0 */;
    g_YasuiLimitGreatGospelTaskStatePtrs.fadeState->scaleY = 0x1000 /* 1.0 */;
    frame = task->frame;
    if (frame < 5) {
        ratio = (frame << 12) / 5;
        g_YasuiLimitGreatGospelTaskStatePtrs.fadeState->scaleX = ratio << 12 >> 12;
        g_YasuiLimitGreatGospelModelHeader1.limitEvaGrowFadeModelAlpha = 0;
    } else {
        frame -= 5;
        if (frame < 5) {
            ratio = (frame << 12) / 5;
            g_YasuiLimitGreatGospelTaskStatePtrs.fadeState->scaleX = 0x1000 /* 1.0 */;
            g_YasuiLimitGreatGospelModelHeader1.limitEvaGrowFadeModelAlpha = ratio;
        } else {
            task->ownerSlot = BATTLE_TASK_FREE;
            return;
        }
    }
    RotMatrix((SVECTOR *)&task->rotX, (int *)&g_YasuiLimitGreatGospelTaskStatePtrs.fadeState->matrix);
    g_YasuiLimitGreatGospelTaskStatePtrs.fadeState->matrix.t[0] = task->offsetSin;
    g_YasuiLimitGreatGospelTaskStatePtrs.fadeState->matrix.t[1] = task->offsetY;
    g_YasuiLimitGreatGospelTaskStatePtrs.fadeState->matrix.t[2] = task->offsetCos;
    ScaleMatrix(&g_YasuiLimitGreatGospelTaskStatePtrs.fadeState->matrix, g_YasuiLimitGreatGospelTaskStatePtrs.fadeState);
    MultiplyMatrix(&g_YasuiLimitGreatGospelViewMatrix, &g_YasuiLimitGreatGospelTaskStatePtrs.fadeState->matrix, &g_YasuiLimitGreatGospelTaskStatePtrs.fadeState->matrix);
    SetRotMatrix(&g_YasuiLimitGreatGospelTaskStatePtrs.fadeState->matrix);
    SetTransMatrix(&g_YasuiLimitGreatGospelTaskStatePtrs.fadeState->matrix);
    SetDrawColorRGB(0, 0, 0);
    g_YasuiLimitGreatGospelDrawListHead = BattleFx_SubmitModelDraw((BattleFxModelDraw *)&g_YasuiLimitGreatGospelModelHeader1, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_YasuiLimitGreatGospelDrawListHead);
    if (g_BattleIsPaused == 0) {
        (task->frame)++;
    }
}

/*
 * Animates an expanding fading dome model.
 */
// FUNCTION: FF7 0x00475e9c
void __cdecl BattleFx_GreatGospelExpandingFadeModelTask(void)
{
    BattleFxGreatGospelParticle *particle;
    int frame;
    int ratio;

    particle = (BattleFxGreatGospelParticle *)BATTLE_CURRENT_TASK_SLOT;
    (g_YasuiLimitGreatGospelModelHeader2.expandFadeModelResource) = Gfx_ModelTableGetRenderObject(4, g_pYasuiLimitGreatGospelModelTable);
    frame = particle->frameIndex;
    if (frame < 10) {
        ratio = (frame << 12) / 10;
        *(int *)((char *)&g_YasuiLimitGreatGospelParticlePool + 0x2) = particle->posX + (particle->velocityX * ratio >> 12);
        *(int *)((char *)&g_YasuiLimitGreatGospelParticlePool + 0x6) = particle->posY + (particle->velocityY * ratio >> 12);
        *(int *)((char *)&g_YasuiLimitGreatGospelParticlePool + 0xa) = particle->posZ + (particle->velocityZ * ratio >> 12);
        g_YasuiLimitGreatGospelModelHeader2.limitEvaExpandFadeModelAlpha = 0;
    } else {
        frame -= 10;
        if (frame < 5) {
            ratio = (frame << 12) / 5;
            *(int *)((char *)&g_YasuiLimitGreatGospelParticlePool + 0x2) = particle->posX + particle->velocityX;
            *(int *)((char *)&g_YasuiLimitGreatGospelParticlePool + 0x6) = particle->posY + particle->velocityY;
            *(int *)((char *)&g_YasuiLimitGreatGospelParticlePool + 0xa) = particle->posZ + particle->velocityZ;
            g_YasuiLimitGreatGospelModelHeader2.limitEvaExpandFadeModelAlpha = ratio;
        } else {
            particle->ownerSlot = BATTLE_TASK_FREE;
            return;
        }
    }
    *(short *)&g_YasuiLimitGreatGospelParticlePool = particle->scale;
    g_YasuiLimitGreatGospelTimer = *(short *)&g_YasuiLimitGreatGospelParticlePool;
    *(short *)&g_YasuiLimitGreatGospelStreakPool = g_YasuiLimitGreatGospelTimer;
    SetRotMatrix(&g_YasuiLimitGreatGospelStreakPool);
    SetTransMatrix(&g_YasuiLimitGreatGospelStreakPool);
    SetDrawColorRGB(0, 0, 0);
    g_YasuiLimitGreatGospelDrawListHead = BattleFx_SubmitModelDraw((BattleFxModelDraw *)&g_YasuiLimitGreatGospelModelHeader2, g_BattleCurrentOrderingTable + BATTLE_OT_AFTER_SORTED_5, 0, g_YasuiLimitGreatGospelDrawListHead);
    if (g_BattleIsPaused == 0) {
        (particle->frameIndex)++;
    }
}

/*
 * Emitter spawning wide growing fading model instances.
 */
// FUNCTION: FF7 0x0047605f
void __cdecl BattleFx_GreatGospelWideGrowingFadeModelEmitterTask(void)
{
    int unused; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    int stackWords; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    BattleTaskSlot *task;
    BattleFxGreatGospelWideFadeEmitter *fadeModelPtr;
    int emission;

    task = BATTLE_CURRENT_TASK_SLOT;
    if (g_BattleIsPaused != 0) {
        return;
    }
    emission = (task->frameCounter << 8 & 0xFF) + 0x100;
    while (emission >= 256) {
        fadeModelPtr = (BattleFxGreatGospelWideFadeEmitter *)BATTLE_NEW_TASK_SLOT(BattleFx_GreatGospelWideGrowingFadeModelTask);
        g_YasuiLimitGreatGospelWideFadeAngle = g_YasuiLimitGreatGospelWideFadeAngle + (rand() & 0x7FF) + 0x400;
        fadeModelPtr->offsetSin = SinFixed(g_YasuiLimitGreatGospelWideFadeAngle) * 0x1F4 >> 12;
        fadeModelPtr->offsetY = 0xE2B4;
        fadeModelPtr->offsetCos = CosFixed(g_YasuiLimitGreatGospelWideFadeAngle) * 0x1F4 >> 12;
        fadeModelPtr->angleX = 0xC0;
        fadeModelPtr->targetZ = *(short *)&g_YasuiLimitGreatGospelWideFadeAngle;
        fadeModelPtr->angleZ = 0;
        emission -= 0x100;
    }
    (task->frameCounter)++;
    if (task->frameCounter >= 15) {
        task->ownerSlot = BATTLE_TASK_FREE;
    }
}

/*
 * Animates a wide growing fading model instance.
 */
// FUNCTION: FF7 0x00476186
void __cdecl BattleFx_GreatGospelWideGrowingFadeModelTask(void)
{
    int frame;
    BattleFxGreatGospelFadeSlot *task;
    int ratio;

    task = (BattleFxGreatGospelFadeSlot *)BATTLE_CURRENT_TASK_SLOT;
    if ((g_YasuiLimitGreatGospelWideFadeBlockReady & 1) == 0) {
        g_YasuiLimitGreatGospelWideFadeBlockReady |= 1;
        g_pYasuiLimitGreatGospelWideFadeBlock = (YasuiLimitGreatGospelScratchBlock *)Gfx_GetPsxScratchpadPtr(0);
    }
    (g_YasuiLimitGreatGospelModelHeader3.wideGrowFadeModelResource) = Gfx_ModelTableGetRenderObject(1, g_pYasuiLimitGreatGospelModelTable);
    g_pYasuiLimitGreatGospelWideFadeBlock->scaleZ = 0x2000 /* 2.0 */;
    g_pYasuiLimitGreatGospelWideFadeBlock->scaleY = 0x2000 /* 2.0 */;
    frame = task->frame;
    if (frame < 5) {
        ratio = (frame << 12) / 5;
        g_pYasuiLimitGreatGospelWideFadeBlock->scaleX = ratio * 0x3000 /* 3.0 */ >> 12;
        g_YasuiLimitGreatGospelModelHeader3.limitEvaWideGrowFadeModelAlpha = 0;
    } else {
        frame -= 5;
        if (frame < 10) {
            ratio = (frame << 12) / 10;
            g_pYasuiLimitGreatGospelWideFadeBlock->scaleX = 0x3000 /* 3.0 */;
            g_YasuiLimitGreatGospelModelHeader3.limitEvaWideGrowFadeModelAlpha = ratio;
        } else {
            task->ownerSlot = BATTLE_TASK_FREE;
            return;
        }
    }
    RotMatrix((SVECTOR *)&task->rotX, (int *)&g_pYasuiLimitGreatGospelWideFadeBlock->matrix);
    g_pYasuiLimitGreatGospelWideFadeBlock->matrix.t[0] = task->offsetSin;
    g_pYasuiLimitGreatGospelWideFadeBlock->matrix.t[1] = task->offsetY;
    g_pYasuiLimitGreatGospelWideFadeBlock->matrix.t[2] = task->offsetCos;
    ScaleMatrix(&g_pYasuiLimitGreatGospelWideFadeBlock->matrix, g_pYasuiLimitGreatGospelWideFadeBlock);
    MultiplyMatrix(&g_YasuiLimitGreatGospelViewMatrix, &g_pYasuiLimitGreatGospelWideFadeBlock->matrix, &g_pYasuiLimitGreatGospelWideFadeBlock->matrix);
    SetRotMatrix(&g_pYasuiLimitGreatGospelWideFadeBlock->matrix);
    SetTransMatrix(&g_pYasuiLimitGreatGospelWideFadeBlock->matrix);
    SetDrawColorRGB(0, 0, 0);
    g_YasuiLimitGreatGospelDrawListHead = BattleFx_SubmitModelDraw((BattleFxModelDraw *)&g_YasuiLimitGreatGospelModelHeader3, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_YasuiLimitGreatGospelDrawListHead);
    if (g_BattleIsPaused == 0) {
        (task->frame)++;
    }
}

/*
 * Spawns a falling sprite emitter task at the target actor bone position.
 */
// FUNCTION: FF7 0x00476374
void __cdecl BattleFx_GreatGospelSpawnPerTarget(int actor)
{
    BattleFxGreatGospelFallingSpriteEmitter *slot;

    slot = (BattleFxGreatGospelFallingSpriteEmitter *)BATTLE_NEW_TASK_SLOT(BattleFx_GreatGospelFallingSpriteEmitterTask);
    slot->actorIndex = actor;
    Battle_GetBoneWorldPos(actor, g_BattleActorRecords[actor].targetBone, &slot->posX);
}

/*
 * Emitter spawning falling sparkle sprites around the target.
 */
// FUNCTION: FF7 0x004763c5
void __cdecl BattleFx_GreatGospelFallingSpriteEmitterTask(void)
{
    int i;
    BattleFxGreatGospelFallingSpriteEmitter *pEmitter;
    BattleFxGreatGospelFallingSpriteParticle *sparkle;
    int bytes;

    pEmitter = (BattleFxGreatGospelFallingSpriteEmitter *)BATTLE_CURRENT_TASK_SLOT;
    if (g_BattleIsPaused != 0) {
        return;
    }
    for (i = 0; i < 1; i++) {
        sparkle = (BattleFxGreatGospelFallingSpriteParticle *)BATTLE_NEW_TASK_SLOT(BattleFx_GreatGospelFallingSpriteTask);
        sparkle->colorIndex = rand() % 3;
        sparkle->posX = pEmitter->posX + rand() % 1600 + -800;
        sparkle->posY = pEmitter->posY + rand() % 1600 + -800;
        sparkle->posZ = pEmitter->posZ + rand() % 1600 + -800;
        if (DEAD_IN_RETAIL != 0) {
            bytes = 0x2000;
        } else {
            bytes = rand() % 2048 + 6144;
        }
        sparkle->scale = bytes;
    }
    (pEmitter->frame)++;
    if (pEmitter->frame >= 15) {
        Battle_PostActorHitOrHurtMessage(pEmitter->actorIndex);
        pEmitter->actorIndex = BATTLE_TASK_FREE;
    }
}

/*
 * Animates a falling sparkle sprite with downward velocity and fade out.
 */
// FUNCTION: FF7 0x00476513
void __cdecl BattleFx_GreatGospelFallingSpriteTask(void)
{
    BattleFxGreatGospelSpriteParticle *sprite;
    int fade;

    sprite = (BattleFxGreatGospelSpriteParticle *)BATTLE_CURRENT_TASK_SLOT;
    (g_YasuiLimitGreatGospelSpriteRequestStreak.animBlock) = Gfx_ModelTableGetLoadedRecord(5, g_pYasuiLimitGreatGospelModelTable);
    g_YasuiLimitGreatGospelSpriteRequestStreak.limitEvaFallingSpriteResource = Gfx_ModelTableGetSpriteObject(5, g_pYasuiLimitGreatGospelModelTable);
    g_YasuiLimitGreatGospelSpriteRequestStreak.limitEvaFallingSpriteFrameIndex = sprite->frameIndex;
    fade = (*(unsigned short *)&g_YasuiLimitGreatGospelSpriteRequestStreak.limitEvaFallingSpriteFrameIndex << 12) / *(int *)((char *)*(int *)(g_YasuiLimitGreatGospelSpriteRequestStreak.animBlock) + 4);
    SetDrawColorRGB(g_YasuiLimitGreatGospelColorPalette[sprite->colorIndex].r, g_YasuiLimitGreatGospelColorPalette[sprite->colorIndex].g, g_YasuiLimitGreatGospelColorPalette[sprite->colorIndex].b);
    Gfx_ShadePsxVertexColor((CVECTOR *)&g_YasuiLimitGreatGospelColorMode, fade, (CVECTOR *)&g_YasuiLimitGreatGospelSpriteRequestStreak.limitEvaFallingSpriteColor);
    ((CVECTOR *)&g_YasuiLimitGreatGospelSpriteRequestStreak.limitEvaFallingSpriteColor)->cd = 0x2E;
    BattleFx_InstallBillboardMatrix(&sprite->posX, (short)sprite->scale, 0xFFFFFE0C);
    g_YasuiLimitGreatGospelDrawListHead = BattleFx_SubmitSpriteDraw(&g_YasuiLimitGreatGospelSpriteRequestStreak, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_YasuiLimitGreatGospelDrawListHead);
    if (g_BattleIsPaused == 0) {
        if ((g_YasuiLimitGreatGospelSpriteRequestStreak.animBlock) != 0) {
            (sprite->frameIndex)++;
            if (sprite->frameIndex >= *(int *)((char *)*(int *)(g_YasuiLimitGreatGospelSpriteRequestStreak.animBlock) + 4)) {
                sprite->colorIndex = BATTLE_TASK_FREE;
                return;
            }
        }
        sprite->posY += 0xFFEC;
    }
}

/*
 * Cleans up effect flags upon completion.
 */
// FUNCTION: FF7 0x00476672
void __cdecl BattleFx_GreatGospelClearEffectFlagTask(void)
{
    BattleFxIcicleDropRamp *task;

    task = (BattleFxIcicleDropRamp *)BATTLE_CURRENT_TASK_SLOT;
    task->toggle ^= 1;
    if (g_BattleSecondaryTaskActiveCount <= 2) {
        task->ownerSlot = BATTLE_TASK_FREE;
        g_BattleScriptEffectFlag = 0;
    }
}
} /* extern "C" */
