// src/ff7/src/battle/yasui/sting.cpp
/* Enemy Special Attack [150, 151]: Ruby Weapon Tentacles (orig. sting.cpp, weapon/weapon1, enemy012.dat) */
// Original: C:\FF7\src\battle\yasui\sting.cpp
// Contents: Battle weapon effect for Sting: camera-script setup, a timeline that drives an envelope
//   and offscreen render pair, and a morphing model with vertex particles, radial sprite bursts and
//   attached effect records.

/* C++ TU (retail .cpp); extern "C" keeps C symbol linkage. */
#include "lib/enums/sound.h"
#include "lib/api/mem.h"
#include "lib/codegen.h"
#include "ff7/battle_tasks.h"
#include "ff7/types/battle.h"
#include "ff7/enums/battle.h"
#include "ff7/types/battle_boss.h"
#include "lib/types/graphics.h"
#include <stdlib.h>
#include <string.h>
#include "ff7/api/battle.h"
#include "lib/api/graphics.h"
#include "ff7/api/menu.h"
#include "lib/api/file.h"
#include "ff7/camera_script.h"
#include "lib/crt.h"
#include "lib/enums/graphics.h"
extern "C" {

/* declared before the TU's first call, which would otherwise declare it int */
struct GfxRotationAngles2;


// When the battle scene exists and g_RubyTentaclesSpriteResourceHandle is zero, initializes a
// default-duration resource record with type zero, builds weapon/weapon1 into the local path buffer
// and calls Gfx_LoadModelTableIfAbsent with resource ID 1, g_WeaponFxRubyTentaclesSmokeSpriteRecord
// metadata, the global output slot and the scene's model-table bank. Otherwise does nothing.
// FUNCTION: FF7 0x0044a510
void __cdecl BattleFx_WeaponLoadResRubyTentacles(void)
{
    GfxModelTableBank *sceneContext;
    GfxResourceRequest requestBuffer;
    int resultId;
    char pathBuffer[200];
    GfxResourceRequest *request;
    int recordAddr;

    if (g_pBattle3dScene != 0 && g_RubyTentaclesSpriteResourceHandle == 0) {
        resultId = 1;
        recordAddr = (int)g_WeaponFxRubyTentaclesSmokeSpriteRecord;
        sceneContext = (GfxModelTableBank *)(g_pBattle3dScene->modelTableBank);
        request = &requestBuffer;
        Gfx_InitResourceRequest(request);
        request->groupTag = 0;
        // STRING: FF7 0x007e2a68
        request->resourcePath = BattleFx_BuildResourcePath("weapon/weapon1", pathBuffer);
        Gfx_LoadModelTableIfAbsent(resultId, recordAddr, request, &g_RubyTentaclesSpriteResourceHandle, sceneContext);
    }
}

#pragma intrinsic(memcpy, memset)
// Copies 9868 bytes from g_RubyTentaclesInitialModelVertices to g_RubyTentaclesBaseModelVertices, clears the associated scalar and array
// state, calls BattleFx_WeaponBeginRubyTentaclesWithCameraScript with both arguments, and stores the result of BattleFx_RubyTentaclesLoadEnemy012PointerTable in
// g_RubyTentaclesEnemyPointerTable.
// FUNCTION: FF7 0x0044a5a0
void __cdecl BattleFx_WeaponEnterRubyTentaclesWithCameraScript(int targetMask, int actorIdx)
{
    memcpy(&g_RubyTentaclesBaseModelVertices, &g_RubyTentaclesInitialModelVertices, 9868);
    g_RubyTentaclesModelRotationAngles.angleZ = 0;
    g_RubyTentaclesModelRotationAngles.angleY = g_RubyTentaclesModelRotationAngles.angleZ;
    g_RubyTentaclesModelRotationAngles.angleX = g_RubyTentaclesModelRotationAngles.angleY;
    g_RubyTentaclesBurstAccumulator1 = 0;
    g_RubyTentaclesToggleFlag = 0;
    g_RubyTentaclesParticleProgress1 = 0;
    g_RubyTentaclesParticleProgress2 = 0;
    g_RubyTentaclesBurstAccumulator2 = 0;
    g_RubyTentaclesBurstAccumulator3 = 0;
    memset(g_RubyTentaclesRotationMatrix, 0, 30);
    g_RubyTentaclesRotationAngles.vz = 0;
    g_RubyTentaclesRotationAngles.vy = g_RubyTentaclesRotationAngles.vz;
    g_RubyTentaclesRotationAngles.vx = g_RubyTentaclesRotationAngles.vy;
    BattleFx_WeaponBeginRubyTentaclesWithCameraScript(targetMask, actorIdx);
    g_RubyTentaclesEnemyPointerTable = BattleFx_RubyTentaclesLoadEnemy012PointerTable();
}
#pragma function(memcpy, memset)

#pragma intrinsic(memset)
// Clears the g_RubyTentaclesModelRotationAngles and g_RubyTentaclesRotationAngles triples, g_RubyTentaclesBurstAccumulator1..g_RubyTentaclesBurstAccumulator3 globals, and 30
// bytes at g_RubyTentaclesRotationMatrix, calls BattleFx_RubyTentaclesSpawnTimeline(a, b), then stores BattleFx_RubyTentaclesLoadEnemy012PointerTable output in
// g_RubyTentaclesEnemyPointerTable.
// FUNCTION: FF7 0x0044a666
void __cdecl BattleFx_WeaponEnterRubyTentaclesNoCameraScript(int targetMask, int actorIdx)
{
    g_RubyTentaclesModelRotationAngles.angleZ = 0;
    g_RubyTentaclesModelRotationAngles.angleY = g_RubyTentaclesModelRotationAngles.angleZ;
    g_RubyTentaclesModelRotationAngles.angleX = g_RubyTentaclesModelRotationAngles.angleY;
    g_RubyTentaclesBurstAccumulator1 = 0;
    g_RubyTentaclesToggleFlag = 0;
    g_RubyTentaclesParticleProgress1 = 0;
    g_RubyTentaclesParticleProgress2 = 0;
    g_RubyTentaclesBurstAccumulator2 = 0;
    g_RubyTentaclesBurstAccumulator3 = 0;
    memset(g_RubyTentaclesRotationMatrix, 0, 30);
    g_RubyTentaclesRotationAngles.vz = 0;
    g_RubyTentaclesRotationAngles.vy = g_RubyTentaclesRotationAngles.vz;
    g_RubyTentaclesRotationAngles.vx = g_RubyTentaclesRotationAngles.vy;
    BattleFx_RubyTentaclesSpawnTimeline(targetMask, actorIdx);
    g_RubyTentaclesEnemyPointerTable = BattleFx_RubyTentaclesLoadEnemy012PointerTable();
}
#pragma function(memset)

// Stores Gfx_GetPsxPacketScratchPtr output in g_BattleOverlayDrawListHead, loads Weapon1 resources and builds
// g_RubyTentaclesRotationMatrix rotation matrix; consumes rand() but both branches spawn the same BattleFx_RubyTentaclesSpawnCameraScript
// task, then allocates BattleFx_RubyTentaclesMainTimelineTask and sets g_BattleScriptEffectFlag to 1.
// FUNCTION: FF7 0x0044a719
void __cdecl BattleFx_WeaponBeginRubyTentaclesWithCameraScript(int targetMask, int actorIdx)
{
    int unused; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */

    g_BattleOverlayDrawListHead = Gfx_GetPsxPacketScratchPtr();
    BattleFx_WeaponLoadResRubyTentacles();
    RotMatrix(&g_RubyTentaclesRotationAngles, (PsxMatrix *)g_RubyTentaclesRotationMatrix);
    if ((rand() & 0x100) != 0) {
        BattleFx_RubyTentaclesSpawnCameraScript(&g_RubyTentaclesCameraScript, &g_RubyTentaclesRotationMatrix, actorIdx);
    } else {
        BattleFx_RubyTentaclesSpawnCameraScript(&g_RubyTentaclesCameraScript, &g_RubyTentaclesRotationMatrix, actorIdx);
    }
    Battle_AllocateResourceSlot(BattleFx_RubyTentaclesMainTimelineTask);
    g_BattleScriptEffectFlag = 1;
}

// Allocates a 0x20-byte resource slot for BattleFx_RubyTentaclesRunCameraScript and stores scriptPtr and
// matrixPtr there as 32-bit values and value as a 16-bit value.
// FUNCTION: FF7 0x0044a792
void __cdecl BattleFx_RubyTentaclesSpawnCameraScript(void *scriptPtr, void *matrixPtr, int value)
{
    BattleFxRubyTentaclesCameraSlot *slotPtr;

    slotPtr = (BattleFxRubyTentaclesCameraSlot *)BATTLE_NEW_TASK_SLOT(BattleFx_RubyTentaclesRunCameraScript);
    slotPtr->scriptPtr = (int)scriptPtr;
    slotPtr->matrixPtr = (int)matrixPtr;
    slotPtr->value = value;
}

// Interprets a shared short camera script for eye/focus tracks. While unpaused initializes their
// counters/attachment selectors on task count zero, then reads commands while either track counter
// is zero: mask 0x40 chooses eye and masks 0xC0 are removed from the command. Supports waits,
// absolute triples, linear target motion, changing distance from the other track, acceleration
// computed from target/duration squared, shaped interpolation through
// BattleFx_RubyTentaclesApplyCameraEasing, attachment subtraction/restoration through
// BattleFx_RubyTentaclesGetActorLocalPosition, g_BattleCameraScriptValue writes and command nine
// suppressing output; unknown commands retire and return immediately. Updates both tracks in
// eye-then-focus order, retaining case-four fallthrough into linear motion, then decrements both
// counters regardless of command. Publishes each nonsuppressed track directly as eight bytes when
// no task transform exists, otherwise transforms its triple with optional attachment offset into
// the camera globals. Paused calls skip script and track advancement but still publish the retained
// camera positions.
// FUNCTION: FF7 0x0044a7d2
void __cdecl BattleFx_RubyTentaclesRunCameraScript(void)
{
    BattleFxCameraScript *cameraScriptPtr;
    int auxVector;
    short opcode;
    int padField[46]; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    int padHole[6]; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    Vec3sPacked *ofsNode;
    int padWord; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    int unusedPad[14]; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    BattleCameraScriptVec *dirVector;
    Vec3sPacked *offset;
    int easedDistance;
    int trackIndex;
    int bits;

    cameraScriptPtr = (BattleFxCameraScript *)BATTLE_CURRENT_TASK_SLOT;
    offset = (Vec3sPacked *)Gfx_GetPsxScratchpadPtr(0);
    ofsNode = (Vec3sPacked *)((int)offset + 8);
    dirVector = (BattleCameraScriptVec *)((int)ofsNode + 8);
    auxVector = (int)dirVector + 0x10;
    if (g_BattleIsPaused == 0) {
        if (cameraScriptPtr->started == 0) {
            g_BattleRubyTentaclesCameraEye.frames = 0;
            g_RubyTentaclesCameraFocus.frames = 0;
            g_BattleRubyTentaclesCameraEye.actor = 0xFFFF;
            g_RubyTentaclesCameraFocus.actor = 0xFFFF;
            cameraScriptPtr->started = 1;
        }
        while (g_BattleRubyTentaclesCameraEye.frames == 0 || g_RubyTentaclesCameraFocus.frames == 0) {
            opcode = *(short *)cameraScriptPtr->scriptPos;
            cameraScriptPtr->scriptPos += 2;
            if ((opcode & 0x40) != 0) {
                g_RubyTentaclesCameraTrack = &g_BattleRubyTentaclesCameraEye;
                g_RubyTentaclesCameraOther = &g_RubyTentaclesCameraFocus;
            } else {
                g_RubyTentaclesCameraTrack = &g_RubyTentaclesCameraFocus;
                g_RubyTentaclesCameraOther = &g_BattleRubyTentaclesCameraEye;
            }
            g_RubyTentaclesCameraTrack->mode = opcode & ~0xC0;
            switch (g_RubyTentaclesCameraTrack->mode) {
            case SUMMON_CAMERA_WAIT:
                g_RubyTentaclesCameraTrack->frames = BattleFx_RubyTentaclesReadCameraScriptOperand(&cameraScriptPtr->scriptPos);
                break;
            case SUMMON_CAMERA_SET_POSITION:
                g_RubyTentaclesCameraTrack->position.x = *(short *)cameraScriptPtr->scriptPos;
                cameraScriptPtr->scriptPos += 2;
                g_RubyTentaclesCameraTrack->position.y = *(short *)cameraScriptPtr->scriptPos;
                cameraScriptPtr->scriptPos += 2;
                g_RubyTentaclesCameraTrack->position.z = *(short *)cameraScriptPtr->scriptPos;
                cameraScriptPtr->scriptPos += 2;
                break;
            case SUMMON_CAMERA_MOVE_LINEAR:
                g_RubyTentaclesCameraTrack->frames = BattleFx_RubyTentaclesReadCameraScriptOperand(&cameraScriptPtr->scriptPos);
                g_RubyTentaclesCameraTrack->velocity.x = (*(short *)cameraScriptPtr->scriptPos - g_RubyTentaclesCameraTrack->position.x) / g_RubyTentaclesCameraTrack->frames;
                cameraScriptPtr->scriptPos += 2;
                g_RubyTentaclesCameraTrack->velocity.y = (*(short *)cameraScriptPtr->scriptPos - g_RubyTentaclesCameraTrack->position.y) / g_RubyTentaclesCameraTrack->frames;
                cameraScriptPtr->scriptPos += 2;
                g_RubyTentaclesCameraTrack->velocity.z = (*(short *)cameraScriptPtr->scriptPos - g_RubyTentaclesCameraTrack->position.z) / g_RubyTentaclesCameraTrack->frames;
                cameraScriptPtr->scriptPos += 2;
                break;
            case SUMMON_CAMERA_MOVE_ORBIT:
                offset->vx = g_RubyTentaclesCameraOther->position.x - g_RubyTentaclesCameraTrack->position.x;
                offset->vy = g_RubyTentaclesCameraOther->position.y - g_RubyTentaclesCameraTrack->position.y;
                offset->vz = g_RubyTentaclesCameraOther->position.z - g_RubyTentaclesCameraTrack->position.z;
                g_RubyTentaclesCameraTrack->distance = SqrtToInt(offset->vx * offset->vx + offset->vy * offset->vy + offset->vz * offset->vz);
                g_RubyTentaclesCameraTrack->base = g_RubyTentaclesCameraTrack->position;
                g_RubyTentaclesCameraTrack->frames = BattleFx_RubyTentaclesReadCameraScriptOperand(&cameraScriptPtr->scriptPos);
                offset->vx = *(short *)cameraScriptPtr->scriptPos;
                cameraScriptPtr->scriptPos += 2;
                offset->vy = *(short *)cameraScriptPtr->scriptPos;
                cameraScriptPtr->scriptPos += 2;
                offset->vz = *(short *)cameraScriptPtr->scriptPos;
                cameraScriptPtr->scriptPos += 2;
                g_RubyTentaclesCameraTrack->velocity.x = (offset->vx - g_RubyTentaclesCameraTrack->position.x) / g_RubyTentaclesCameraTrack->frames;
                g_RubyTentaclesCameraTrack->velocity.y = (offset->vy - g_RubyTentaclesCameraTrack->position.y) / g_RubyTentaclesCameraTrack->frames;
                g_RubyTentaclesCameraTrack->velocity.z = (offset->vz - g_RubyTentaclesCameraTrack->position.z) / g_RubyTentaclesCameraTrack->frames;
                switch (g_RubyTentaclesCameraOther->mode) {
                case SUMMON_CAMERA_MOVE_LINEAR:
                    ofsNode->vx = g_RubyTentaclesCameraOther->position.x + g_RubyTentaclesCameraOther->velocity.x * g_RubyTentaclesCameraTrack->frames;
                    ofsNode->vy = g_RubyTentaclesCameraOther->position.y + g_RubyTentaclesCameraOther->velocity.y * g_RubyTentaclesCameraTrack->frames;
                    ofsNode->vz = g_RubyTentaclesCameraOther->position.z + g_RubyTentaclesCameraOther->velocity.z * g_RubyTentaclesCameraTrack->frames;
                    break;
                default:
                    ofsNode->vx = g_RubyTentaclesCameraOther->position.x;
                    ofsNode->vy = g_RubyTentaclesCameraOther->position.y;
                    ofsNode->vz = g_RubyTentaclesCameraOther->position.z;
                }
                offset->vx -= ofsNode->vx;
                offset->vy -= ofsNode->vy;
                offset->vz -= ofsNode->vz;
                g_RubyTentaclesCameraTrack->delta = (SqrtToInt(offset->vx * offset->vx + offset->vy * offset->vy + offset->vz * offset->vz) - g_RubyTentaclesCameraTrack->distance) / g_RubyTentaclesCameraTrack->frames;
                break;
            case SUMMON_CAMERA_MOVE_ACCEL:
                g_RubyTentaclesCameraTrack->frames = BattleFx_RubyTentaclesReadCameraScriptOperand(&cameraScriptPtr->scriptPos);
                offset->vx = *(short *)cameraScriptPtr->scriptPos - g_RubyTentaclesCameraTrack->position.x;
                cameraScriptPtr->scriptPos += 2;
                offset->vy = *(short *)cameraScriptPtr->scriptPos - g_RubyTentaclesCameraTrack->position.y;
                cameraScriptPtr->scriptPos += 2;
                offset->vz = *(short *)cameraScriptPtr->scriptPos - g_RubyTentaclesCameraTrack->position.z;
                cameraScriptPtr->scriptPos += 2;
                g_RubyTentaclesCameraTrack->base.x = (offset->vx - g_RubyTentaclesCameraTrack->velocity.x * g_RubyTentaclesCameraTrack->frames << 1) / (g_RubyTentaclesCameraTrack->frames * g_RubyTentaclesCameraTrack->frames);
                g_RubyTentaclesCameraTrack->base.y = (offset->vy - g_RubyTentaclesCameraTrack->velocity.y * g_RubyTentaclesCameraTrack->frames << 1) / (g_RubyTentaclesCameraTrack->frames * g_RubyTentaclesCameraTrack->frames);
                g_RubyTentaclesCameraTrack->base.z = (offset->vz - g_RubyTentaclesCameraTrack->velocity.z * g_RubyTentaclesCameraTrack->frames << 1) / (g_RubyTentaclesCameraTrack->frames * g_RubyTentaclesCameraTrack->frames);
                break;
            case SUMMON_CAMERA_MOVE_EASED:
                g_RubyTentaclesCameraTrack->frames = BattleFx_RubyTentaclesReadCameraScriptOperand(&cameraScriptPtr->scriptPos);
                g_RubyTentaclesCameraTrack->easing = *(short *)cameraScriptPtr->scriptPos;
                cameraScriptPtr->scriptPos += 2;
                g_RubyTentaclesCameraTrack->distance = 0;
                g_RubyTentaclesCameraTrack->delta = 0x1000 / g_RubyTentaclesCameraTrack->frames;
                g_RubyTentaclesCameraTrack->base.x = g_RubyTentaclesCameraTrack->position.x;
                g_RubyTentaclesCameraTrack->base.y = g_RubyTentaclesCameraTrack->position.y;
                g_RubyTentaclesCameraTrack->base.z = g_RubyTentaclesCameraTrack->position.z;
                g_RubyTentaclesCameraTrack->velocity.x = *(short *)cameraScriptPtr->scriptPos - g_RubyTentaclesCameraTrack->position.x;
                cameraScriptPtr->scriptPos += 2;
                g_RubyTentaclesCameraTrack->velocity.y = *(short *)cameraScriptPtr->scriptPos - g_RubyTentaclesCameraTrack->position.y;
                cameraScriptPtr->scriptPos += 2;
                g_RubyTentaclesCameraTrack->velocity.z = *(short *)cameraScriptPtr->scriptPos - g_RubyTentaclesCameraTrack->position.z;
                cameraScriptPtr->scriptPos += 2;
                break;
            case SUMMON_CAMERA_ATTACH_BONE:
                if ((g_RubyTentaclesCameraTrack->actor = *(*(short **)&cameraScriptPtr->scriptPos)++) == 0) {
                    g_RubyTentaclesCameraTrack->actor = cameraScriptPtr->actor;
                }
                g_RubyTentaclesCameraTrack->bone = *(short *)cameraScriptPtr->scriptPos;
                cameraScriptPtr->scriptPos += 2;
                BattleFx_RubyTentaclesGetActorLocalPosition(g_RubyTentaclesCameraTrack->actor, g_RubyTentaclesCameraTrack->bone, (BattleFxActorMatrix *)cameraScriptPtr->rotMatrix, offset);
                g_RubyTentaclesCameraTrack->position.x -= offset->vx;
                g_RubyTentaclesCameraTrack->position.y -= offset->vy;
                g_RubyTentaclesCameraTrack->position.z -= offset->vz;
                break;
            case SUMMON_CAMERA_DETACH:
                BattleFx_RubyTentaclesGetActorLocalPosition(g_RubyTentaclesCameraTrack->actor, g_RubyTentaclesCameraTrack->bone, (BattleFxActorMatrix *)cameraScriptPtr->rotMatrix, offset);
                g_RubyTentaclesCameraTrack->position.x += offset->vx;
                g_RubyTentaclesCameraTrack->position.y += offset->vy;
                g_RubyTentaclesCameraTrack->position.z += offset->vz;
                g_RubyTentaclesCameraTrack->actor = 0xFFFF;
                break;
            case SUMMON_CAMERA_WAIT_NO_WRITEBACK:
                g_RubyTentaclesCameraTrack->frames = BattleFx_RubyTentaclesReadCameraScriptOperand(&cameraScriptPtr->scriptPos);
                break;
            case SUMMON_CAMERA_SET_SCRIPT_VALUE:
                g_BattleCameraScriptValue = *(short *)cameraScriptPtr->scriptPos;
                cameraScriptPtr->scriptPos += 2;
                break;
            default:
                cameraScriptPtr->ownerSlot = BATTLE_TASK_FREE;
                return;
            }
        }
        g_RubyTentaclesCameraTrack = &g_BattleRubyTentaclesCameraEye;
        g_RubyTentaclesCameraOther = &g_RubyTentaclesCameraFocus;
        for (trackIndex = 0; trackIndex < 2; trackIndex++) {
            switch (g_RubyTentaclesCameraTrack->mode) {
            case SUMMON_CAMERA_WAIT:
                break;
            case SUMMON_CAMERA_MOVE_ACCEL:
                g_RubyTentaclesCameraTrack->velocity.x += g_RubyTentaclesCameraTrack->base.x;
                g_RubyTentaclesCameraTrack->velocity.y += g_RubyTentaclesCameraTrack->base.y;
                g_RubyTentaclesCameraTrack->velocity.z += g_RubyTentaclesCameraTrack->base.z;
            case SUMMON_CAMERA_MOVE_LINEAR:
                g_RubyTentaclesCameraTrack->position.x += g_RubyTentaclesCameraTrack->velocity.x;
                g_RubyTentaclesCameraTrack->position.y += g_RubyTentaclesCameraTrack->velocity.y;
                g_RubyTentaclesCameraTrack->position.z += g_RubyTentaclesCameraTrack->velocity.z;
                break;
            case SUMMON_CAMERA_MOVE_ORBIT:
                g_RubyTentaclesCameraTrack->base.x += g_RubyTentaclesCameraTrack->velocity.x;
                g_RubyTentaclesCameraTrack->base.y += g_RubyTentaclesCameraTrack->velocity.y;
                g_RubyTentaclesCameraTrack->base.z += g_RubyTentaclesCameraTrack->velocity.z;
                g_RubyTentaclesCameraTrack->distance += g_RubyTentaclesCameraTrack->delta;
                ((BattleFxCameraVec *)dirVector)->x = g_RubyTentaclesCameraOther->position.x - g_RubyTentaclesCameraTrack->base.x;
                ((BattleFxCameraVec *)dirVector)->y = g_RubyTentaclesCameraOther->position.y - g_RubyTentaclesCameraTrack->base.y;
                ((BattleFxCameraVec *)dirVector)->z = g_RubyTentaclesCameraOther->position.z - g_RubyTentaclesCameraTrack->base.z;
                VectorNormalToSVector((int *)dirVector, (short *)offset);
                g_RubyTentaclesCameraTrack->position.x = g_RubyTentaclesCameraOther->position.x - (offset->vx * g_RubyTentaclesCameraTrack->distance >> 12);
                g_RubyTentaclesCameraTrack->position.y = g_RubyTentaclesCameraOther->position.y - (offset->vy * g_RubyTentaclesCameraTrack->distance >> 12);
                g_RubyTentaclesCameraTrack->position.z = g_RubyTentaclesCameraOther->position.z - (offset->vz * g_RubyTentaclesCameraTrack->distance >> 12);
                break;
            case SUMMON_CAMERA_MOVE_EASED:
                g_RubyTentaclesCameraTrack->distance += g_RubyTentaclesCameraTrack->delta;
                easedDistance = g_RubyTentaclesCameraTrack->distance;
                easedDistance = BattleFx_RubyTentaclesApplyCameraEasing(easedDistance, g_RubyTentaclesCameraTrack->easing);
                g_RubyTentaclesCameraTrack->position.x = g_RubyTentaclesCameraTrack->base.x + (g_RubyTentaclesCameraTrack->velocity.x * easedDistance >> 12);
                g_RubyTentaclesCameraTrack->position.y = g_RubyTentaclesCameraTrack->base.y + (g_RubyTentaclesCameraTrack->velocity.y * easedDistance >> 12);
                g_RubyTentaclesCameraTrack->position.z = g_RubyTentaclesCameraTrack->base.z + (g_RubyTentaclesCameraTrack->velocity.z * easedDistance >> 12);
            }
            (g_RubyTentaclesCameraTrack->frames)--;
            g_RubyTentaclesCameraTrack = &g_RubyTentaclesCameraFocus;
            g_RubyTentaclesCameraOther = &g_BattleRubyTentaclesCameraEye;
        }
    }
    if (cameraScriptPtr->rotMatrix != 0) {
        if (g_BattleRubyTentaclesCameraEye.mode != SUMMON_CAMERA_WAIT_NO_WRITEBACK) {
            SetRotMatrix((void *)cameraScriptPtr->rotMatrix);
            SetTransMatrix((void *)cameraScriptPtr->rotMatrix);
            if (g_BattleRubyTentaclesCameraEye.actor == -1) {
                RotTransPoint((int *)&g_BattleRubyTentaclesCameraEye.position, (int *)dirVector, &bits);
            } else {
                BattleFx_RubyTentaclesGetActorLocalPosition(g_BattleRubyTentaclesCameraEye.actor, g_BattleRubyTentaclesCameraEye.bone, (BattleFxActorMatrix *)cameraScriptPtr->rotMatrix, offset);
                offset->vx += g_BattleRubyTentaclesCameraEye.position.x;
                offset->vy += g_BattleRubyTentaclesCameraEye.position.y;
                offset->vz += g_BattleRubyTentaclesCameraEye.position.z;
                SetRotMatrix((void *)cameraScriptPtr->rotMatrix);
                SetTransMatrix((void *)cameraScriptPtr->rotMatrix);
                RotTransPoint((void *)offset, (int *)dirVector, &bits);
            }
            g_BattleCameraPosition.cameraPosX = dirVector->x;
            g_BattleCameraPosition.cameraPosY = dirVector->y;
            g_BattleCameraPosZ = dirVector->z;
        }
        if (g_RubyTentaclesCameraFocus.mode != SUMMON_CAMERA_WAIT_NO_WRITEBACK) {
            if (g_RubyTentaclesCameraFocus.actor == -1) {
                RotTransPoint((int *)&g_RubyTentaclesCameraFocus.position, (int *)dirVector, &bits);
            } else {
                BattleFx_RubyTentaclesGetActorLocalPosition(g_RubyTentaclesCameraFocus.actor, g_RubyTentaclesCameraFocus.bone, (BattleFxActorMatrix *)cameraScriptPtr->rotMatrix, offset);
                offset->vx += g_RubyTentaclesCameraFocus.position.x;
                offset->vy += g_RubyTentaclesCameraFocus.position.y;
                offset->vz += g_RubyTentaclesCameraFocus.position.z;
                SetRotMatrix((void *)cameraScriptPtr->rotMatrix);
                SetTransMatrix((void *)cameraScriptPtr->rotMatrix);
                RotTransPoint((void *)offset, (int *)dirVector, &bits);
            }
            g_BattleCameraFocalPoint.focalPointX = dirVector->x;
            g_BattleCameraFocalPoint.focalPointY = dirVector->y;
            g_BattleCameraFocusZ = dirVector->z;
        }
    } else {
        if (g_BattleRubyTentaclesCameraEye.mode != SUMMON_CAMERA_WAIT_NO_WRITEBACK) {
            *(int *)&g_BattleCameraPosition = *(int *)&g_BattleRubyTentaclesCameraEye.position;
            *(int *)&g_BattleCameraPosZ = *(int *)&g_BattleRubyTentaclesCameraEye.position.z;
        }
        if (g_RubyTentaclesCameraFocus.mode != SUMMON_CAMERA_WAIT_NO_WRITEBACK) {
            *(int *)&g_BattleCameraFocalPoint = *(int *)&g_RubyTentaclesCameraFocus.position;
            *(int *)&g_BattleCameraFocusZ = *(int *)&g_RubyTentaclesCameraFocus.position.z;
        }
    }
}

// Fetches one operand through the cursor at cursorPtr: reads the short the cursor points at,
// advances the cursor by 2, and if that short is negative uses its negation as an index into the
// short table at g_RubyTentaclesCombinedMatrix.lookupWord and returns that element instead. Returns the
// resulting short, so a negative literal in the stream means an indirect read rather than an
// immediate.
// FUNCTION: FF7 0x0044b784
short __cdecl BattleFx_RubyTentaclesReadCameraScriptOperand(int *cursorPtr)
{
    int value;

    value = *(short *)*cursorPtr;
    *cursorPtr += 2;
    if (value < 0) {
        value = (&g_RubyTentaclesCombinedMatrix.lookupWord)[-value];
    }
    return (short)value;
}

// Returns value directly when easing is zero; otherwise repeatedly applies fixed sine to value divided
// by four using the magnitude high byte, complements the input and output for negative easing, and
// blends the result with the original input using the magnitude low byte plus one.
// FUNCTION: FF7 0x0044b7be
int __cdecl BattleFx_RubyTentaclesApplyCameraEasing(int value, int easing)
{
    int weight;
    int i;
    int orig;

    orig = value;
    if (easing > 0) {
        weight = easing >> 8;
        for (i = 0; i < weight; i++) {
            value = SinFixed((value) / 4);
        }
    } else if (easing < 0) {
        easing = -easing;
        weight = easing >> 8;
        value = 0x1000 - value;
        for (i = 0; i < weight; i++) {
            value = SinFixed((value) / 4);
        }
        value = 0x1000 - value;
    } else {
        return value;
    }
    weight = (easing & 0xFF) + 1;
    value = value * weight + orig * (0x100 - weight) >> 8;
    return value;
}

// Writes into out the position of an actor, or of one of its bones, in the space of the matrix at
// rotMatrix. When boneIndex is not -1 the point comes from Battle_GetBoneWorldPos(actorIndex,
// boneIndex, out); otherwise it is the actor's posX/posY/posZ in g_BattleActorRecords, indexed with
// a record stride of 0x1AEC. It then subtracts the matrix translationX/Y/Z, transposes rotMatrix
// into a stack matrix and rotates the vector through it with TransformVectorToInt16.
// FUNCTION: FF7 0x0044b8aa
void __cdecl BattleFx_RubyTentaclesGetActorLocalPosition(int actorIndex, int boneIndex, BattleFxActorMatrix *rotMatrix, Vec3sPacked *out)
{
    int transposed[8];

    if (boneIndex != -1) {
        Battle_GetBoneWorldPos(actorIndex, boneIndex, (short *)out);
    } else {
        out->vx = g_BattleActorRecords[actorIndex].posX;
        out->vy = g_BattleActorRecords[actorIndex].posY;
        out->vz = g_BattleActorRecords[actorIndex].posZ;
    }
    out->vx -= rotMatrix->translationX;
    out->vy -= rotMatrix->translationY;
    out->vz -= rotMatrix->translationZ;
    TransposeMatrix(rotMatrix, transposed);
    TransformVectorToInt16(transposed, (void *)out, (void *)out);
}
// clang-format off
// GLOBAL: FF7 0x007d86b8
struct RubyTentaclesBaseModelVertices g_RubyTentaclesBaseModelVertices EXE_DATA;
// GLOBAL: FF7 0x007d86bc
unsigned char g_RubyTentaclesAnimationBaseFrameData[2726] EXE_DATA;
// clang-format on
// GLOBAL: FF7 0x007db7f0
unsigned char g_RubyTentaclesAnimationVertexFrame0[2726] EXE_DATA;
// GLOBAL: FF7 0x007dc298
unsigned char g_RubyTentaclesAnimationVertexFrame1[2726] EXE_DATA;
// GLOBAL: FF7 0x007dcd40
unsigned char g_RubyTentaclesAnimationVertexFrame2[2726] EXE_DATA;
// GLOBAL: FF7 0x007dd7e8
unsigned char g_RubyTentaclesAnimationVertexFrame3[2726] EXE_DATA;
// GLOBAL: FF7 0x007de290
unsigned char g_RubyTentaclesAnimationVertexFrame4[2726] EXE_DATA;
// GLOBAL: FF7 0x007ded38
unsigned char g_RubyTentaclesAnimationVertexFrame5[2726] EXE_DATA;
// GLOBAL: FF7 0x007df7e0
unsigned char g_RubyTentaclesAnimationVertexFrame6[2726] EXE_DATA;
// GLOBAL: FF7 0x007e0288
unsigned char g_RubyTentaclesInitialModelVertices[9868] EXE_DATA;
// GLOBAL: FF7 0x007e2918
unsigned int g_WeaponFxRubyTentaclesSmokeSpriteRecord[5] EXE_DATA = {0, (unsigned int)"smoke_1.tim", (unsigned int)"smoke_1.spt", 0x00000000, 0x00000000};
// GLOBAL: FF7 0x007e292c
int g_RubyTentaclesOpcode9OffscreenSlotIndex = (-1);
// GLOBAL: FF7 0x007e2930
int g_RubyTentaclesOpcodeBOffscreenSlotIndex = (-1);
// GLOBAL: FF7 0x007e2938
unsigned char g_RubyTentaclesCameraScript[84] EXE_DATA;
// clang-format off
// GLOBAL: FF7 0x007e2990
struct BattleLimitStardustRayModelReq2 g_RubyTentaclesSpriteDrawRequest EXE_DATA;
// clang-format on
// The current table group pointer and field 4 BattleFx_Sting keeps, then the CVECTOR 0x2E808080 (as
// g_RubyTentaclesSpriteDrawRequest); 16 bytes.
// GLOBAL: FF7 0x007e29a0
BattleFxMatrixBuildDesc g_RubyTentaclesCurrentTableGroup EXE_DATA;
// MultiplyMatrix's operands: two PSX MATRIX {short m[3][3], pad, long t[3]} (32 bytes each).
// clang-format off
// GLOBAL: FF7 0x007e29b0
short g_RubyTentaclesTransformMatrix[16] EXE_DATA;
// GLOBAL: FF7 0x007e29d0
struct RubyTentaclesDirectionMatrix g_RubyTentaclesDirectionMatrix EXE_DATA;
// GLOBAL: FF7 0x007e29f0
BattleFxOffscreenCaptureReq g_RubyTentaclesOffscreenRect EXE_DATA;
// clang-format on
// GLOBAL: FF7 0x007e29f8
unsigned char g_RubyTentaclesParticleModelAngles[6] EXE_DATA;
// GLOBAL: FF7 0x007e2a00
unsigned char g_RubyTentaclesParticleModelScale[16] EXE_DATA;
// The model render descriptor BattleFx_RubyTentaclesDrawPrimitiveList and _DrawPsxModelPrimitives take: the model,
// flags and the blend weight; 16 bytes. Then the eight vertex frames the animation blends.
// clang-format off
// GLOBAL: FF7 0x007e2a10
struct RubyTentaclesModelRenderDescriptor g_RubyTentaclesModelRenderDescriptor EXE_DATA = {(unsigned int)&g_RubyTentaclesBaseModelVertices, 0, 0, 0, 0};
// GLOBAL: FF7 0x007e2a20
SVECTOR *g_RubyTentaclesAnimationFrameTable[8] = {(SVECTOR *)g_RubyTentaclesAnimationBaseFrameData, (SVECTOR *)&g_RubyTentaclesAnimationVertexFrame0, (SVECTOR *)&g_RubyTentaclesAnimationVertexFrame1, (SVECTOR *)&g_RubyTentaclesAnimationVertexFrame2, (SVECTOR *)&g_RubyTentaclesAnimationVertexFrame3, (SVECTOR *)&g_RubyTentaclesAnimationVertexFrame4, (SVECTOR *)&g_RubyTentaclesAnimationVertexFrame5, (SVECTOR *)&g_RubyTentaclesAnimationVertexFrame6};
// clang-format on
// GLOBAL: FF7 0x007e2a40
unsigned char g_RubyTentaclesModelScaleXYZ[16] EXE_DATA;
// GLOBAL: FF7 0x009f2e10
unsigned char g_RubyTentaclesBlendedVertexBuffer[2726] = {0};

// The camera matrix times the Sting rotation. A camera-script operand -k reads the k-th short
// before lookupWord, that is, a word of this matrix.
// GLOBAL: FF7 0x009f38b8
struct RubyTentaclesCombinedMatrix g_RubyTentaclesCombinedMatrix = {0};

unsigned char g_bssPad_009f38d8[20] = {0};

// GLOBAL: FF7 0x009f38ec
void *g_RubyTentaclesEnemyFileData = 0;

// GLOBAL: FF7 0x009f38f0
CameraScriptTrack g_RubyTentaclesCameraFocus = {0};

// GLOBAL: FF7 0x009f391c
int *g_RubyTentaclesEnemyPointerTable = 0;

// GLOBAL: FF7 0x009f3920
CameraScriptTrack *g_RubyTentaclesCameraTrack = 0;

// GLOBAL: FF7 0x009f3924
CameraScriptTrack *g_RubyTentaclesCameraOther = 0;

// GLOBAL: FF7 0x009f3928
CameraScriptTrack g_BattleRubyTentaclesCameraEye = {0};

// GLOBAL: FF7 0x009f3954
struct GfxTableCursor *g_RubyTentaclesSpriteResourceHandle = 0;

// GLOBAL: FF7 0x009f3958
int g_RubyTentaclesRotationMatrix[8] = {0};

// GLOBAL: FF7 0x009f3978
SVECTOR g_RubyTentaclesRotationAngles = {0};

// GLOBAL: FF7 0x009f3980
struct GfxRotationAngles2 g_RubyTentaclesModelRotationAngles = {0};

// GLOBAL: FF7 0x009f3988
int g_RubyTentaclesBurstAccumulator1 = 0;

// GLOBAL: FF7 0x009f398c
int g_RubyTentaclesToggleFlag = 0;

// GLOBAL: FF7 0x009f3990
int g_RubyTentaclesParticleProgress1 = 0;

// GLOBAL: FF7 0x009f3994
int g_RubyTentaclesParticleProgress2 = 0;

// clang-format off
// GLOBAL: FF7 0x009f3998
int g_RubyTentaclesBurstAccumulator2 = 0;

// GLOBAL: FF7 0x009f399c
int g_RubyTentaclesBurstAccumulator3 = 0;
// clang-format on

// GLOBAL: FF7 0x009f39a0
short g_RubyTentaclesPlacementMatrixRow0 = 0;

unsigned char g_bssPad_009f39a4[4] = {0};

// GLOBAL: FF7 0x009f39a8
short g_RubyTentaclesPlacementMatrixRow1 = 0;

unsigned char g_bssPad_009f39ac[4] = {0};

// GLOBAL: FF7 0x009f39b0
struct RubyTentaclesParticleState g_RubyTentaclesParticleState = {0};

// clang-format off
// GLOBAL: FF7 0x009f39c0
int g_RubyTentaclesFrameCounter = 0;
// clang-format on

unsigned char g_bssPad_009f39c8[8] = {0};
// clang-format on

// Per-frame timeline of the Sting effect. The combined matrix is recomputed on every call, even
// while paused. Frame 0 prepares the offscreen pair; frame 1 starts the camera wobble envelope and
// two radial sprite emitters with a sound; frame 0xB starts the model task and a second envelope;
// frame 0x27 schedules the effect records with a second sound; from frame 0x54 it releases the offscreen slots, frees
// the enemy tables and retires.
// FUNCTION: FF7 0x0044b975
void __cdecl BattleFx_RubyTentaclesMainTimelineTask(void)
{
#pragma pack(push, 1)
    /* Locals by stack slot: see FRAME UNION in lib/codegen.h. */
    union {
        unsigned char storage[44];
        int quadHeight;
        struct { unsigned char pad_to_4[0x4]; int quadExtra; };
        struct { unsigned char pad_to_8[0x8]; int quadY; };
        struct { unsigned char pad_to_C[0xC]; int counterPhase; };
        struct { unsigned char pad_to_10[0x10]; int quadParamB; };
        struct { unsigned char pad_to_14[0x14]; int quadParamA; };
        struct { unsigned char pad_to_18[0x18]; int quadColor; };
        struct { unsigned char pad_to_1C[0x1C]; int quadWidth; };
        struct { unsigned char pad_to_20[0x20]; BattleFxRubyTentaclesTimelineSlot *emitSlot; };
        struct { unsigned char pad_to_24[0x24]; BattleTaskSlot *timelineTask; };
        struct { unsigned char pad_to_28[0x28]; int timer; };
    } frame;
#pragma pack(pop)

    frame.timelineTask = BATTLE_CURRENT_TASK_SLOT;
    MultiplyMatrix(g_BattleCameraTransform.matrix, &g_RubyTentaclesRotationMatrix, &g_RubyTentaclesCombinedMatrix.matrix);
    if (g_BattleIsPaused != 0) {
        return;
    }
    if (DEAD_IN_RETAIL != 0) {
        frame.counterPhase = g_RubyTentaclesFrameCounter % 512;
        g_RubyTentaclesFrameCounter++;
        frame.quadY = 100;
        frame.quadWidth = 256;
        frame.quadHeight = 256;
        frame.quadParamA = 0;
        frame.quadParamB = 0;
        frame.quadExtra = 0;
        frame.quadColor = 0xFFFFFFFF;
        if (Battle3d_GetOffscreenRenderObject(g_RubyTentaclesOpcodeBOffscreenSlotIndex) != 0) {
            Gfx_EmitPsxTexturedSpriteQuad(frame.counterPhase, frame.quadY, frame.quadWidth, frame.quadHeight, frame.quadParamA, frame.quadParamB, frame.quadExtra, FLOAT_ONE_BITS, frame.quadColor, 0, (GfxPsxSpriteQuadState *)Battle3d_GetOffscreenRenderObject(g_RubyTentaclesOpcodeBOffscreenSlotIndex));
        }
    }
    frame.timer = frame.timelineTask->frameCounter;
    if (frame.timer < 1) {
        if (frame.timer == 0) {
            BattleFx_RubyTentaclesPrepareOffscreenPair();
        }
    } else {
        frame.timer--;
        if (frame.timer < 10) {
            if (frame.timer == 0) {
                BattleFx_RubyTentaclesBeginEnvelope(0x32, 0, 10, 0);
                frame.emitSlot = (BattleFxRubyTentaclesTimelineSlot *)BATTLE_NEW_TASK_SLOT(BattleFx_RubyTentaclesRadialSpriteEmitterTask);
                frame.emitSlot->centerX = 2500;
                frame.emitSlot->centerZ = 0xF254;
                frame.emitSlot = (BattleFxRubyTentaclesTimelineSlot *)BATTLE_NEW_TASK_SLOT(BattleFx_RubyTentaclesRadialSpriteEmitterTask);
                frame.emitSlot->centerX = 0xF63C;
                frame.emitSlot->centerZ = 0xF254;
                Battle_DispatchSfxOpcodeDirect(SOUND_SFX_PLAY_1, 0x40, 0x14C);
            }
        } else {
            frame.timer -= 10;
            if (frame.timer < 28) {
                if (frame.timer == 0) {
                    frame.emitSlot = (BattleFxRubyTentaclesTimelineSlot *)BATTLE_NEW_TASK_SLOT(BattleFx_RubyTentaclesModelTask);
                    BattleFx_RubyTentaclesBeginEnvelope(0x14, 0, 28, 15);
                }
            } else {
                frame.timer -= 28;
                if (frame.timer < 15) {
                    if (frame.timer == 0) {
                        Battle_CreateBitPatternCallbackTask(0x60, 0, 0, BattleFx_RubyTentaclesSpawnEffectRecord);
                        Battle_DispatchSfxOpcodeDirect(SOUND_SFX_PLAY_1, 0x40, 0x152);
                    }
                } else {
                    frame.timer -= 15;
                    if (frame.timer < 30) { /* empty first arm: lib/codegen.h */
                    } else {
                        frame.timelineTask->ownerSlot = BATTLE_TASK_FREE;
                        g_BattleScriptEffectFlag = 0;
                        g_BattleCurrFormationCameraIdx = 1;
                        if (g_RubyTentaclesOpcode9OffscreenSlotIndex >= 0) {
                            Battle3d_ReleaseOffscreenSlot(g_RubyTentaclesOpcode9OffscreenSlotIndex);
                            g_RubyTentaclesOpcode9OffscreenSlotIndex = 0xFFFFFFFF;
                        }
                        if (g_RubyTentaclesOpcodeBOffscreenSlotIndex >= 0) {
                            Battle3d_ReleaseOffscreenSlot(g_RubyTentaclesOpcodeBOffscreenSlotIndex);
                            g_RubyTentaclesOpcodeBOffscreenSlotIndex = 0xFFFFFFFF;
                        }
                        // STRING: FF7 0x007e2a78
                        GameHeapFree(g_RubyTentaclesEnemyPointerTable, "C:\\FF7\\src\\battle\\yasui\\sting.cpp", 838);
                        // STRING: FF7 0x007e2a9c
                        GameHeapFree(g_RubyTentaclesEnemyFileData, "C:\\FF7\\src\\battle\\yasui\\sting.cpp", 839);
                        g_RubyTentaclesEnemyPointerTable = 0;
                        g_RubyTentaclesEnemyFileData = 0;
                        return;
                    }
                }
            }
        }
    }
    (frame.timelineTask->frameCounter)++;
}

// Allocates a resource slot for BattleFx_RubyTentaclesEnvelopeTask and stores start, end, duration and step
// in it.
// FUNCTION: FF7 0x0044bc6e
void __cdecl BattleFx_RubyTentaclesBeginEnvelope(int start, int end, int duration, int step)
{
    BattleFxRubyTentaclesEnvelopeEntry *entry;

    entry = (BattleFxRubyTentaclesEnvelopeEntry *)BATTLE_NEW_TASK_SLOT(BattleFx_RubyTentaclesEnvelopeTask);
    entry->start = start;
    entry->end = end;
    entry->duration = duration;
    entry->step = step;
}

// Per-frame step of the sting envelope, which does nothing while g_BattleIsPaused is set. The
// envelope amplitude rises over attackFrames, holds over sustainFrames and falls over
// releaseFrames, using 0x1000 as full scale. Each frame it sets g_BattleCameraTransform.posY to the
// envelope value, negated on even frames, and advances frame. When the release is over it sets step
// to 0xFFFF and clears posY.
// FUNCTION: FF7 0x0044bcbd
void __cdecl BattleFx_RubyTentaclesEnvelopeTask(void)
{
    int localFrame;
    int envValue;
    BattleFxRubyTentaclesEnvelope *task;
    int wobble;
    int ratio;

    task = (BattleFxRubyTentaclesEnvelope *)BATTLE_CURRENT_TASK_SLOT;
    if (g_BattleIsPaused != 0) {
        return;
    }
    localFrame = task->frame;
    if (localFrame < task->attackFrames) {
        ratio = (localFrame << 12) / task->attackFrames;
        envValue = task->amplitude * ratio >> 12;
    } else {
        localFrame -= task->attackFrames;
        if (localFrame < task->sustainFrames) {
            envValue = task->amplitude;
        } else {
            localFrame -= task->sustainFrames;
            if (localFrame < task->releaseFrames) {
                ratio = (localFrame << 12) / task->releaseFrames;
                envValue = task->amplitude * (0x1000 - ratio) >> 12;
            } else {
                task->step = 0xFFFF;
                g_BattleCameraTransform.posY = 0;
                return;
            }
        }
    }
    if ((task->frame & 1) != 0) {
        wobble = envValue;
    } else {
        wobble = -envValue;
    }
    g_BattleCameraTransform.posY = wobble;
    (task->frame)++;
}

// Prepares the sting offscreen pair. The four offscreen argument words take the battle viewport
// origin, with 0x40 and 0x80 in the last two words, or 0x80 and 0xFF when g_BattleUiScalingMode is
// 2. The direction matrix is copied from g_RubyTentaclesRotationMatrix, and its dwordB is negated when
// the Y angle of g_RubyTentaclesRotationAngles is zero. That direction matrix is multiplied by
// g_RubyTentaclesTransformMatrix, and the pair is submitted through BattleFx_RubyTentaclesSubmitOffscreenPair.
// FUNCTION: FF7 0x0044bde6
void __cdecl BattleFx_RubyTentaclesPrepareOffscreenPair(void)
{
    int w[8];

    if (g_BattleUiScalingMode != 2) {
        g_RubyTentaclesOffscreenRect.viewportX = *(short *)&g_BattleViewportOriginX;
        g_RubyTentaclesOffscreenRect.viewportY = *(short *)&g_BattleViewportOriginY;
        g_RubyTentaclesOffscreenRect.viewportW = 64;
        g_RubyTentaclesOffscreenRect.viewportH = 128;
    } else {
        g_RubyTentaclesOffscreenRect.viewportX = *(short *)&g_BattleViewportOriginX;
        g_RubyTentaclesOffscreenRect.viewportY = *(short *)&g_BattleViewportOriginY;
        g_RubyTentaclesOffscreenRect.viewportW = 128;
        g_RubyTentaclesOffscreenRect.viewportH = 0xFF;
    }
    g_RubyTentaclesDirectionMatrix.m22 = *(short *)&g_RubyTentaclesRotationMatrix;
    g_RubyTentaclesDirectionMatrix.m00 = g_RubyTentaclesDirectionMatrix.m22;
    if (g_RubyTentaclesRotationAngles.vy != 0) {
        g_RubyTentaclesDirectionMatrix.transZ = *(int *)((char *)&g_RubyTentaclesRotationMatrix + 0x1A);
    } else {
        g_RubyTentaclesDirectionMatrix.transZ = -*(int *)((char *)&g_RubyTentaclesRotationMatrix + 0x1A);
    }
    MultiplyMatrix(&g_RubyTentaclesTransformMatrix, (short *)&g_RubyTentaclesDirectionMatrix, w);
    BattleFx_RubyTentaclesSubmitOffscreenPair(w, (BattleFxRubyTentaclesOffscreenRecord *)&g_RubyTentaclesOffscreenRect);
}

// Submits the sting offscreen pair. Sets the rotation and translation matrices from matrix. When
// g_pBattle3dScene has a non-zero stageId, it acquires two offscreen requests from
// Battle3d_AcquireOffscreenRequest. Each gets the part mesh from BattleStage_GetPartMesh, the
// matrix as the request's transposed float 4x4 model matrix, and the rectangle from record. The first uses
// render flags 4 and stores its slot in g_RubyTentaclesOpcode9OffscreenSlotIndex; the second uses 0xC and
// stores g_RubyTentaclesOpcodeBOffscreenSlotIndex.
// FUNCTION: FF7 0x0044bebd
void __cdecl BattleFx_RubyTentaclesSubmitOffscreenPair(void *matrix, BattleFxRubyTentaclesOffscreenRecord *record)
{
    GfxOffscreenRequest *pRequest;
    int partHandle;

    SetRotMatrix(matrix);
    SetTransMatrix(matrix);
    if (g_pBattle3dScene != 0 && g_pBattle3dScene->stageId != 0) {
        partHandle = g_pBattle3dScene->stageId;
        pRequest = (GfxOffscreenRequest *)Battle3d_AcquireOffscreenRequest();
        if (pRequest != 0) {
            pRequest->kind = 1;
            pRequest->mesh = (int)BattleStage_GetPartMesh(1, (Battle3dStageRecord *)partHandle);
            GtePsxMatrixToFloat4x4Transposed(matrix, pRequest->modelMatrix);
            pRequest->pageFillEnabled = 0;
            pRequest->renderKind = 4;
            pRequest->blendMode = BLEND_ADDITIVE;
            pRequest->blendMode = BLEND_NONE;
            pRequest->viewportX = record->rectX;
            pRequest->viewportY = record->rectY;
            pRequest->viewportW = record->rectW;
            pRequest->viewportH = record->rectH;
            pRequest->pageFillStepX = 1;
            pRequest->pageFillStepY = 1;
            g_RubyTentaclesOpcode9OffscreenSlotIndex = pRequest->slotIndex;
        }
        pRequest = (GfxOffscreenRequest *)Battle3d_AcquireOffscreenRequest();
        if (pRequest != 0) {
            pRequest->kind = 1;
            pRequest->mesh = (int)BattleStage_GetPartMesh(1, (Battle3dStageRecord *)partHandle);
            GtePsxMatrixToFloat4x4Transposed(matrix, pRequest->modelMatrix);
            pRequest->pageFillEnabled = 0;
            pRequest->renderKind = 0xC;
            pRequest->blendMode = BLEND_ADDITIVE;
            pRequest->blendMode = BLEND_NONE;
            pRequest->viewportX = record->rectX;
            pRequest->viewportY = record->rectY;
            pRequest->viewportW = record->rectW;
            pRequest->viewportH = record->rectH;
            pRequest->pageFillStepX = 1;
            pRequest->pageFillStepY = 1;
            g_RubyTentaclesOpcodeBOffscreenSlotIndex = pRequest->slotIndex;
        }
    }
}

// Per-frame model task for the sting. Unless g_BattleIsPaused is set, it advances timer in three
// phases. Below 0x1C it blends the base model vertices toward the animation frame at weight
// timer/0x1C (4096ths), recomputing the deltas every fourth step, and emits vertex particles. The
// next 45 steps hold the blend weight at zero, and after that it kills the slot (ownerSlot =
// 0xFFFF). Every frame it then sets up the rotation, scale and translation matrices, multiplies by
// g_RubyTentaclesCombinedMatrix, and refreshes the global transform state.
// FUNCTION: FF7 0x0044c0c5
void __cdecl BattleFx_RubyTentaclesModelTask(void)
{
#pragma pack(push, 1)
    /* Locals by stack slot: see FRAME UNION in lib/codegen.h. */
    union {
        unsigned char storage[48];
        PsxMatrix rotX;
        struct { unsigned char pad_to_20[0x20]; int blendWeight; };
        struct { unsigned char pad_to_24[0x24]; BattleTaskSlot *modelTask; };
        struct { unsigned char pad_to_28[0x28]; int timer; };
        struct { unsigned char pad_to_2C[0x2C]; int subStep; };
    } frame;
#pragma pack(pop)

    frame.modelTask = BATTLE_CURRENT_TASK_SLOT;
    if (g_BattleIsPaused == 0) {
        frame.timer = frame.modelTask->frameCounter;
        if (frame.timer < 28) {
            frame.blendWeight = (frame.timer << 12) / 28;
            frame.subStep = frame.timer % 4;
            if (frame.subStep == 0) {
                BattleFx_RubyTentaclesComputeVertexDeltas(&g_RubyTentaclesBaseModelVertices, (&g_RubyTentaclesAnimationFrameTable[1])[frame.timer / 4], (struct SVECTOR *)&g_RubyTentaclesBlendedVertexBuffer);
            }
            BattleFx_RubyTentaclesBlendVertexDeltas(&g_RubyTentaclesBaseModelVertices, (&g_RubyTentaclesAnimationFrameTable[1])[frame.timer / 4], (struct SVECTOR *)&g_RubyTentaclesBlendedVertexBuffer, ((frame.subStep + 1) << 12) / 4);
            g_RubyTentaclesModelRenderDescriptor.shade = 0x1000 - frame.blendWeight;
            BattleFx_RubyTentaclesEmitVertexParticles();
        } else {
            frame.timer -= 28;
            if (frame.timer < 45) {
                g_RubyTentaclesModelRenderDescriptor.shade = 0;
            } else {
                frame.modelTask->ownerSlot = BATTLE_TASK_FREE;
                return;
            }
        }
        (frame.modelTask->frameCounter)++;
    }
    SetDrawColorRGB(0x80, 0x80, 0x80);
    g_RubyTentaclesModelRotationAngles.angleY = 0x80;
    RotMatrix((SVECTOR *)&g_RubyTentaclesModelRotationAngles, &frame.rotX);
    ScaleMatrix(&frame.rotX, (int *)&g_RubyTentaclesModelScaleXYZ);
    frame.rotX.t[0] = 0xFFFFFC18;
    frame.rotX.t[1] = 0;
    frame.rotX.t[2] = 0;
    MultiplyMatrix(&g_RubyTentaclesCombinedMatrix.matrix, &frame.rotX, &frame.rotX);
    frame.rotX.m[0][0] = -frame.rotX.m[0][0];
    frame.rotX.m[1][0] = -frame.rotX.m[1][0];
    frame.rotX.m[2][0] = -frame.rotX.m[2][0];
    SetRotMatrix(&frame.rotX);
    SetTransMatrix(&frame.rotX);
    g_RubyTentaclesModelRenderDescriptor.flags |= 1;
    RefreshGlobalTransformState();
    Gfx_SetPsxPrimQuadState(9, 4, (GfxPsxSpriteQuadState *)Battle3d_GetOffscreenRenderObject(g_RubyTentaclesOpcode9OffscreenSlotIndex));
    Gfx_SetPsxPrimQuadState(9, 1, (GfxPsxSpriteQuadState *)Battle3d_GetOffscreenRenderObject(g_RubyTentaclesOpcode9OffscreenSlotIndex));
    Gfx_SetPsxPrimQuadState(0xB, 4, (GfxPsxSpriteQuadState *)Battle3d_GetOffscreenRenderObject(g_RubyTentaclesOpcodeBOffscreenSlotIndex));
    Gfx_SetPsxPrimQuadState(0xB, 1, (GfxPsxSpriteQuadState *)Battle3d_GetOffscreenRenderObject(g_RubyTentaclesOpcodeBOffscreenSlotIndex));
    g_BattleOverlayDrawListHead = BattleFx_RubyTentaclesDrawPrimitiveList(&g_RubyTentaclesModelRenderDescriptor, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleOverlayDrawListHead);
    g_RubyTentaclesModelRotationAngles.angleY = 0xFF80;
    RotMatrix((SVECTOR *)&g_RubyTentaclesModelRotationAngles, &frame.rotX);
    ScaleMatrix(&frame.rotX, (int *)&g_RubyTentaclesModelScaleXYZ);
    frame.rotX.t[0] = 0x3E8;
    frame.rotX.t[1] = 0;
    frame.rotX.t[2] = 0;
    MultiplyMatrix(&g_RubyTentaclesCombinedMatrix.matrix, &frame.rotX, &frame.rotX);
    SetRotMatrix(&frame.rotX);
    SetTransMatrix(&frame.rotX);
    g_RubyTentaclesModelRenderDescriptor.flags &= 0xFFFFFFFE;
    RefreshGlobalTransformState();
    Gfx_SetPsxPrimQuadState(9, 4, (GfxPsxSpriteQuadState *)Battle3d_GetOffscreenRenderObject(g_RubyTentaclesOpcode9OffscreenSlotIndex));
    Gfx_SetPsxPrimQuadState(9, 1, (GfxPsxSpriteQuadState *)Battle3d_GetOffscreenRenderObject(g_RubyTentaclesOpcode9OffscreenSlotIndex));
    Gfx_SetPsxPrimQuadState(0xB, 4, (GfxPsxSpriteQuadState *)Battle3d_GetOffscreenRenderObject(g_RubyTentaclesOpcodeBOffscreenSlotIndex));
    Gfx_SetPsxPrimQuadState(0xB, 1, (GfxPsxSpriteQuadState *)Battle3d_GetOffscreenRenderObject(g_RubyTentaclesOpcodeBOffscreenSlotIndex));
    g_BattleOverlayDrawListHead = BattleFx_RubyTentaclesDrawPsxModelPrimitives(&g_RubyTentaclesModelRenderDescriptor, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleOverlayDrawListHead);
}

// Draws the primitive stream of the Sting model: its flat textured triangles and quads, then its
// gouraud triangles and quads (see RubyTentaclesStreamFt3). The first section's attribute word, masked with
// 0x19F and or-ed with attrMask, is every textured packet's tpage. For each primitive it applies the
// deferred draw arguments, then, when no clip-flag bits in 0x60000 are set and the list flags have
// 0x20 or Gfx_PsxStoreFrontFacing passes, fills the GPU packet. When the list is lit (flags 0x80) a
// textured packet's colour is the record's grey level, shaded by shade when it is set; the UVs are
// halved unless g_BattleUiScalingMode is 2. Returns the packet cursor.
// FUNCTION: FF7 0x0044c439
int __cdecl BattleFx_RubyTentaclesDrawPrimitiveList(RubyTentaclesModelRenderDescriptor *primList, int orderingTable, int depthShift, int packetCursor)
{
    int vertA;
    short styleBits;
    int vertC;
    int supported;
    RubyTentaclesPolyG3 *primTri;
    int colorByte;
    RubyTentaclesPolyG4 *packetPoly;
    int index;
    int numElements;
    RubyTentaclesPolyFt4 *quadRecord;
    int stackHole; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    int vertB;
    int unused; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    int baseOfs;
    int padWord; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    int primCount;
    int capFlags;
    StingStreamCursor streamPtr;
    RubyTentaclesPolyFt3 *renderBlock;

    baseOfs = primList->model + 4;
    streamPtr.addr = baseOfs + *(int *)primList->model;
    renderBlock = (RubyTentaclesPolyFt3 *)Gfx_GetPsxPacketScratchPtr();
    primCount = *streamPtr.word;
    streamPtr.addr += 2;
    styleBits = *streamPtr.word & 0x19F | primList->attrMask;
    streamPtr.addr += 2;
    vertA = baseOfs + streamPtr.ft3->vertex0;
    vertB = baseOfs + streamPtr.ft3->vertex1;
    vertC = baseOfs + streamPtr.ft3->vertex2;
    for (index = 0; index < primCount; index++) {
        StoreDeferredDrawArgs((void *)vertA, (void *)vertB, (void *)vertC);
        ApplyDeferredDrawArgs();
        vertA = baseOfs + streamPtr.ft3[1].vertex0;
        vertB = baseOfs + streamPtr.ft3[1].vertex1;
        vertC = baseOfs + streamPtr.ft3[1].vertex2;
        Gfx_PsxStoreClearFlag(&capFlags);
        if ((capFlags & 0x60000) == 0) {
            if ((primList->flags & 0x20) != 0) {
                supported = 1;
            } else {
                Gfx_PsxStoreFrontFacing(&supported);
            }
            if (supported > 0) {
                renderBlock->tag = 0x7000000;
                Gfx_ReadTransformOrderingDepth2(&numElements);
                renderBlock->uv0Clut = streamPtr.ft3->uv0Clut;
                renderBlock->uv1 = streamPtr.ft3->uv1;
                renderBlock->uv2 = streamPtr.ft3->uv2;
                renderBlock->tpage = styleBits;
                if (g_BattleUiScalingMode != 2) {
                    renderBlock->u0 >>= 1;
                    renderBlock->v0 >>= 1;
                    renderBlock->u1 >>= 1;
                    renderBlock->v1 >>= 1;
                    renderBlock->u2 >>= 1;
                    renderBlock->v2 >>= 1;
                }
                if ((primList->flags & 0x80) != 0) {
                    colorByte = streamPtr.ft3->gray & 0xFF;
                    colorByte = colorByte << 0x10 | 0x24000000 | colorByte << 8 | colorByte;
                    if (primList->shade != 0) {
                        Gfx_ShadePsxVertexColor((CVECTOR *)&colorByte, primList->shade, &renderBlock->rgb);
                        renderBlock->rgb.cd = 0x24;
                    } else {
                        renderBlock->color = colorByte;
                    }
                } else {
                    renderBlock->color = colorByte << 0x10 | 0x24000000 | colorByte << 8 | colorByte;
                }
                if ((primList->flags & 8) != 0) {
                    renderBlock->rgb.cd |= 2;
                }
                Gfx_DrawPsxPrimitive(renderBlock);
            }
        }
        streamPtr.ft3++;
    }
    primCount = *streamPtr.word;
    streamPtr.addr += 4;
    quadRecord = (RubyTentaclesPolyFt4 *)renderBlock;
    vertA = baseOfs + streamPtr.ft4->vertex0;
    vertB = baseOfs + streamPtr.ft4->vertex1;
    vertC = baseOfs + streamPtr.ft4->vertex2;
    for (index = 0; index < primCount; index++) {
        StoreDeferredDrawArgs((void *)vertA, (void *)vertB, (void *)vertC);
        ApplyDeferredDrawArgs();
        vertA = baseOfs + streamPtr.ft4[1].vertex0;
        vertB = baseOfs + streamPtr.ft4[1].vertex1;
        vertC = baseOfs + streamPtr.ft4[1].vertex2;
        Gfx_PsxStoreClearFlag(&capFlags);
        if ((capFlags & 0x60000) == 0) {
            if ((primList->flags & 0x20) != 0) {
                supported = 1;
            } else {
                Gfx_PsxStoreFrontFacing(&supported);
            }
            if (supported >= 0) {
                SetPendingResourceHandle((GfxPsxShortVertexSlot *)(baseOfs + streamPtr.ft4->vertex3));
                ApplyPendingResourceHandle();
                Gfx_ReadTransformOrderingDepth2(&numElements);
                quadRecord->tag = 0x9000000;
                quadRecord->uv0Clut = streamPtr.ft4->uv0Clut;
                quadRecord->uv1 = streamPtr.ft4->uv1;
                quadRecord->uv2 = streamPtr.ft4->uv2;
                quadRecord->uv3 = streamPtr.ft4->uv3;
                quadRecord->tpage = styleBits;
                if (g_BattleUiScalingMode != 2) {
                    quadRecord->u0 >>= 1;
                    quadRecord->v0 >>= 1;
                    quadRecord->u1 >>= 1;
                    quadRecord->v1 >>= 1;
                    quadRecord->u2 >>= 1;
                    quadRecord->v2 >>= 1;
                    quadRecord->u3 >>= 1;
                    quadRecord->v3 >>= 1;
                }
                if ((primList->flags & 0x80) != 0) {
                    colorByte = streamPtr.ft4->gray & 0xFF;
                    colorByte = colorByte << 0x10 | 0x2C000000 | colorByte << 8 | colorByte;
                    if (primList->shade != 0) {
                        Gfx_ShadePsxVertexColor((CVECTOR *)&colorByte, primList->shade, &quadRecord->rgb);
                        quadRecord->rgb.cd = 0x2C;
                    } else {
                        quadRecord->color = colorByte;
                    }
                } else {
                    colorByte = primList->shade & 0xFF;
                    quadRecord->color = colorByte << 0x10 | 0x2C000000 | colorByte << 8 | colorByte;
                }
                if ((primList->flags & 8) != 0) {
                    quadRecord->rgb.cd |= 2;
                }
                Gfx_DrawPsxPrimitive(quadRecord);
            }
        }
        streamPtr.ft4++;
    }
    primCount = *streamPtr.word;
    streamPtr.addr += 4;
    primTri = (RubyTentaclesPolyG3 *)quadRecord;
    vertA = baseOfs + streamPtr.g3->vertex0;
    vertB = baseOfs + streamPtr.g3->vertex1;
    vertC = baseOfs + streamPtr.g3->vertex2;
    for (index = 0; index < primCount; index++) {
        StoreDeferredDrawArgs((void *)vertA, (void *)vertB, (void *)vertC);
        ApplyDeferredDrawArgs();
        vertA = baseOfs + streamPtr.g3[1].vertex0;
        vertB = baseOfs + streamPtr.g3[1].vertex1;
        vertC = baseOfs + streamPtr.g3[1].vertex2;
        Gfx_PsxStoreClearFlag(&capFlags);
        if ((capFlags & 0x60000) == 0) {
            if ((primList->flags & 0x20) != 0) {
                supported = 1;
            } else {
                Gfx_PsxStoreFrontFacing(&supported);
            }
            if (supported >= 0) {
                primTri->tag = 0x6000000;
                Gfx_ReadTransformOrderingDepth2(&numElements);
                if (primList->shade != 0) {
                    Gfx_ShadePsxTriVertexColors(&streamPtr.g3->rgb0, &streamPtr.g3->rgb1, &streamPtr.g3->rgb2, primList->shade, &primTri->rgb0, &primTri->rgb1, &primTri->rgb2);
                } else {
                    primTri->color0 = streamPtr.g3->color0;
                    primTri->color1 = streamPtr.g3->color1;
                    primTri->color2 = streamPtr.g3->color2;
                }
                if ((primList->flags & 8) != 0) {
                    primTri->rgb0.cd |= 2;
                }
                Gfx_DrawPsxPrimitive(primTri);
            }
        }
        streamPtr.g3++;
    }
    primCount = *streamPtr.word;
    streamPtr.addr += 4;
    packetPoly = (RubyTentaclesPolyG4 *)primTri;
    vertA = baseOfs + streamPtr.g4->vertex0;
    vertB = baseOfs + streamPtr.g4->vertex1;
    vertC = baseOfs + streamPtr.g4->vertex2;
    for (index = 0; index < primCount; index++) {
        StoreDeferredDrawArgs((void *)vertA, (void *)vertB, (void *)vertC);
        ApplyDeferredDrawArgs();
        vertA = baseOfs + streamPtr.g4[1].vertex0;
        vertB = baseOfs + streamPtr.g4[1].vertex1;
        vertC = baseOfs + streamPtr.g4[1].vertex2;
        Gfx_PsxStoreClearFlag(&capFlags);
        if ((capFlags & 0x60000) == 0) {
            if ((primList->flags & 0x20) != 0) {
                supported = 1;
            } else {
                Gfx_PsxStoreFrontFacing(&supported);
            }
            if (supported >= 0) {
                SetPendingResourceHandle((GfxPsxShortVertexSlot *)(baseOfs + streamPtr.g4->vertex3));
                ApplyPendingResourceHandle();
                Gfx_ReadTransformOrderingDepth2(&numElements);
                packetPoly->tag = 0x8000000;
                if (primList->shade != 0) {
                    Gfx_ShadePsxTriVertexColors(&streamPtr.g4->rgb0, &streamPtr.g4->rgb1, &streamPtr.g4->rgb2, primList->shade, &packetPoly->rgb0, &packetPoly->rgb1, &packetPoly->rgb2);
                    Gfx_ShadePsxVertexColor(&streamPtr.g4->rgb3, primList->shade, &packetPoly->rgb3);
                } else {
                    packetPoly->color0 = streamPtr.g4->color0;
                    packetPoly->color1 = streamPtr.g4->color1;
                    packetPoly->color2 = streamPtr.g4->color2;
                    packetPoly->color3 = streamPtr.g4->color3;
                }
                if ((primList->flags & 8) != 0) {
                    packetPoly->rgb0.cd |= 2;
                }
                Gfx_DrawPsxPrimitive(packetPoly);
            }
        }
        streamPtr.g4++;
    }
    return (int)packetPoly;
}

// Draws the Sting model's primitive stream mirrored, the counterpart of
// BattleFx_RubyTentaclesDrawPrimitiveList: the same four sections and packets, except that every V is set
// to 0xFE minus itself before the UVs are halved.
// FUNCTION: FF7 0x0044cd1b
int __cdecl BattleFx_RubyTentaclesDrawPsxModelPrimitives(RubyTentaclesModelRenderDescriptor *modelList, int orderingTable, int depthShift, int packetCursor)
{
    int vertA;
    int vertB;
    int vertC;
    int supported;
    RubyTentaclesPolyG3 *primTri;
    int colorByte;
    int i;
    StingStreamCursor bufCursor;
    int numElements;
    RubyTentaclesPolyFt4 *quadCurrent;
    int stackHole; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    int unused; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    int basePosition;
    short attrFlagBits;
    int padWord; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    int primCount;
    int capFlags;
    RubyTentaclesPolyG4 *packetPoly;
    RubyTentaclesPolyFt3 *renderBlock;

    basePosition = modelList->model + 4;
    bufCursor.addr = basePosition + *(int *)modelList->model;
    renderBlock = (RubyTentaclesPolyFt3 *)Gfx_GetPsxPacketScratchPtr();
    primCount = *bufCursor.word;
    bufCursor.addr += 2;
    attrFlagBits = *bufCursor.word & 0x19F | modelList->attrMask;
    bufCursor.addr += 2;
    vertA = basePosition + bufCursor.ft3->vertex0;
    vertB = basePosition + bufCursor.ft3->vertex1;
    vertC = basePosition + bufCursor.ft3->vertex2;
    for (i = 0; i < primCount; i++) {
        StoreDeferredDrawArgs((void *)vertA, (void *)vertB, (void *)vertC);
        ApplyDeferredDrawArgs();
        vertA = basePosition + bufCursor.ft3[1].vertex0;
        vertB = basePosition + bufCursor.ft3[1].vertex1;
        vertC = basePosition + bufCursor.ft3[1].vertex2;
        Gfx_PsxStoreClearFlag(&capFlags);
        if ((capFlags & 0x60000) == 0) {
            if ((modelList->flags & 0x20) != 0) {
                supported = 1;
            } else {
                Gfx_PsxStoreFrontFacing(&supported);
            }
            if (supported > 0) {
                renderBlock->tag = 0x7000000;
                Gfx_ReadTransformOrderingDepth2(&numElements);
                renderBlock->uv0Clut = bufCursor.ft3->uv0Clut;
                renderBlock->uv1 = bufCursor.ft3->uv1;
                renderBlock->uv2 = bufCursor.ft3->uv2;
                renderBlock->tpage = attrFlagBits;
                renderBlock->v0 = 0xFE - renderBlock->v0;
                renderBlock->v1 = 0xFE - renderBlock->v1;
                renderBlock->v2 = 0xFE - renderBlock->v2;
                if (g_BattleUiScalingMode != 2) {
                    renderBlock->u0 >>= 1;
                    renderBlock->v0 >>= 1;
                    renderBlock->u1 >>= 1;
                    renderBlock->v1 >>= 1;
                    renderBlock->u2 >>= 1;
                    renderBlock->v2 >>= 1;
                }
                if ((modelList->flags & 0x80) != 0) {
                    colorByte = bufCursor.ft3->gray & 0xFF;
                    colorByte = colorByte << 0x10 | 0x24000000 | colorByte << 8 | colorByte;
                    if (modelList->shade != 0) {
                        Gfx_ShadePsxVertexColor((CVECTOR *)&colorByte, modelList->shade, &renderBlock->rgb);
                        renderBlock->rgb.cd = 0x24;
                    } else {
                        renderBlock->color = colorByte;
                    }
                } else {
                    renderBlock->color = colorByte << 0x10 | 0x24000000 | colorByte << 8 | colorByte;
                }
                if ((modelList->flags & 8) != 0) {
                    renderBlock->rgb.cd |= 2;
                }
                Gfx_DrawPsxPrimitive(renderBlock);
            }
        }
        bufCursor.ft3++;
    }
    primCount = *bufCursor.word;
    bufCursor.addr += 4;
    quadCurrent = (RubyTentaclesPolyFt4 *)renderBlock;
    vertA = basePosition + bufCursor.ft4->vertex0;
    vertB = basePosition + bufCursor.ft4->vertex1;
    vertC = basePosition + bufCursor.ft4->vertex2;
    for (i = 0; i < primCount; i++) {
        StoreDeferredDrawArgs((void *)vertA, (void *)vertB, (void *)vertC);
        ApplyDeferredDrawArgs();
        vertA = basePosition + bufCursor.ft4[1].vertex0;
        vertB = basePosition + bufCursor.ft4[1].vertex1;
        vertC = basePosition + bufCursor.ft4[1].vertex2;
        Gfx_PsxStoreClearFlag(&capFlags);
        if ((capFlags & 0x60000) == 0) {
            if ((modelList->flags & 0x20) != 0) {
                supported = 1;
            } else {
                Gfx_PsxStoreFrontFacing(&supported);
            }
            if (supported >= 0) {
                SetPendingResourceHandle((GfxPsxShortVertexSlot *)(basePosition + bufCursor.ft4->vertex3));
                ApplyPendingResourceHandle();
                Gfx_ReadTransformOrderingDepth2(&numElements);
                quadCurrent->tag = 0x9000000;
                quadCurrent->uv0Clut = bufCursor.ft4->uv0Clut;
                quadCurrent->uv1 = bufCursor.ft4->uv1;
                quadCurrent->uv2 = bufCursor.ft4->uv2;
                quadCurrent->uv3 = bufCursor.ft4->uv3;
                quadCurrent->tpage = attrFlagBits;
                quadCurrent->v0 = 0xFE - quadCurrent->v0;
                quadCurrent->v1 = 0xFE - quadCurrent->v1;
                quadCurrent->v2 = 0xFE - quadCurrent->v2;
                quadCurrent->v3 = 0xFE - quadCurrent->v3;
                if (g_BattleUiScalingMode != 2) {
                    quadCurrent->u0 >>= 1;
                    quadCurrent->v0 >>= 1;
                    quadCurrent->u1 >>= 1;
                    quadCurrent->v1 >>= 1;
                    quadCurrent->u2 >>= 1;
                    quadCurrent->v2 >>= 1;
                    quadCurrent->u3 >>= 1;
                    quadCurrent->v3 >>= 1;
                }
                if ((modelList->flags & 0x80) != 0) {
                    colorByte = bufCursor.ft4->gray & 0xFF;
                    colorByte = colorByte << 0x10 | 0x2C000000 | colorByte << 8 | colorByte;
                    if (modelList->shade != 0) {
                        Gfx_ShadePsxVertexColor((CVECTOR *)&colorByte, modelList->shade, &quadCurrent->rgb);
                        quadCurrent->rgb.cd = 0x2C;
                    } else {
                        quadCurrent->color = colorByte;
                    }
                } else {
                    colorByte = modelList->shade & 0xFF;
                    quadCurrent->color = colorByte << 0x10 | 0x2C000000 | colorByte << 8 | colorByte;
                }
                if ((modelList->flags & 8) != 0) {
                    quadCurrent->rgb.cd |= 2;
                }
                Gfx_DrawPsxPrimitive(quadCurrent);
            }
        }
        bufCursor.ft4++;
    }
    primCount = *bufCursor.word;
    bufCursor.addr += 4;
    primTri = (RubyTentaclesPolyG3 *)quadCurrent;
    vertA = basePosition + bufCursor.g3->vertex0;
    vertB = basePosition + bufCursor.g3->vertex1;
    vertC = basePosition + bufCursor.g3->vertex2;
    for (i = 0; i < primCount; i++) {
        StoreDeferredDrawArgs((void *)vertA, (void *)vertB, (void *)vertC);
        ApplyDeferredDrawArgs();
        vertA = basePosition + bufCursor.g3[1].vertex0;
        vertB = basePosition + bufCursor.g3[1].vertex1;
        vertC = basePosition + bufCursor.g3[1].vertex2;
        Gfx_PsxStoreClearFlag(&capFlags);
        if ((capFlags & 0x60000) == 0) {
            if ((modelList->flags & 0x20) != 0) {
                supported = 1;
            } else {
                Gfx_PsxStoreFrontFacing(&supported);
            }
            if (supported >= 0) {
                primTri->tag = 0x6000000;
                Gfx_ReadTransformOrderingDepth2(&numElements);
                if (modelList->shade != 0) {
                    Gfx_ShadePsxTriVertexColors(&bufCursor.g3->rgb0, &bufCursor.g3->rgb1, &bufCursor.g3->rgb2, modelList->shade, &primTri->rgb0, &primTri->rgb1, &primTri->rgb2);
                } else {
                    primTri->color0 = bufCursor.g3->color0;
                    primTri->color1 = bufCursor.g3->color1;
                    primTri->color2 = bufCursor.g3->color2;
                }
                if ((modelList->flags & 8) != 0) {
                    primTri->rgb0.cd |= 2;
                }
                Gfx_DrawPsxPrimitive(primTri);
            }
        }
        bufCursor.g3++;
    }
    primCount = *bufCursor.word;
    bufCursor.addr += 4;
    packetPoly = (RubyTentaclesPolyG4 *)primTri;
    vertA = basePosition + bufCursor.g4->vertex0;
    vertB = basePosition + bufCursor.g4->vertex1;
    vertC = basePosition + bufCursor.g4->vertex2;
    for (i = 0; i < primCount; i++) {
        StoreDeferredDrawArgs((void *)vertA, (void *)vertB, (void *)vertC);
        ApplyDeferredDrawArgs();
        vertA = basePosition + bufCursor.g4[1].vertex0;
        vertB = basePosition + bufCursor.g4[1].vertex1;
        vertC = basePosition + bufCursor.g4[1].vertex2;
        Gfx_PsxStoreClearFlag(&capFlags);
        if ((capFlags & 0x60000) == 0) {
            if ((modelList->flags & 0x20) != 0) {
                supported = 1;
            } else {
                Gfx_PsxStoreFrontFacing(&supported);
            }
            if (supported >= 0) {
                SetPendingResourceHandle((GfxPsxShortVertexSlot *)(basePosition + bufCursor.g4->vertex3));
                ApplyPendingResourceHandle();
                Gfx_ReadTransformOrderingDepth2(&numElements);
                packetPoly->tag = 0x8000000;
                if (modelList->shade != 0) {
                    Gfx_ShadePsxTriVertexColors(&bufCursor.g4->rgb0, &bufCursor.g4->rgb1, &bufCursor.g4->rgb2, modelList->shade, &packetPoly->rgb0, &packetPoly->rgb1, &packetPoly->rgb2);
                    Gfx_ShadePsxVertexColor(&bufCursor.g4->rgb3, modelList->shade, &packetPoly->rgb3);
                } else {
                    packetPoly->color0 = bufCursor.g4->color0;
                    packetPoly->color1 = bufCursor.g4->color1;
                    packetPoly->color2 = bufCursor.g4->color2;
                    packetPoly->color3 = bufCursor.g4->color3;
                }
                if ((modelList->flags & 8) != 0) {
                    packetPoly->rgb0.cd |= 2;
                }
                Gfx_DrawPsxPrimitive(packetPoly);
            }
        }
        bufCursor.g4++;
    }
    return (int)packetPoly;
}

// Computes the per-vertex deltas for one animation frame. The vertex count is the first word of
// srcList divided by 8, and the vertices start 4 bytes in. Each delta is the source vertex minus
// the matching reference vertex from baseVerts, written as deltaX, deltaY and deltaZ into deltaOut.
// All three arrays advance 8 bytes per vertex.
// FUNCTION: FF7 0x0044d68e
void __cdecl BattleFx_RubyTentaclesComputeVertexDeltas(struct RubyTentaclesBaseModelVertices *srcList, SVECTOR *baseVerts, SVECTOR *deltaOut)
{
    SVECTOR *sourceVert;
    int vertCnt;
    int i;

    vertCnt = srcList->byteCount / 8;
    sourceVert = (SVECTOR *)&srcList->vertexPtr;
    for (i = 0; i < vertCnt; i++) {
        deltaOut->vx = sourceVert->vx - baseVerts->vx;
        deltaOut->vy = sourceVert->vy - baseVerts->vy;
        deltaOut->vz = sourceVert->vz - baseVerts->vz;
        sourceVert++;
        baseVerts++;
        deltaOut++;
    }
}

// Writes the blended vertices of one frame into dstList. The count and layout are as in
// BattleFx_RubyTentaclesComputeVertexDeltas. The weight argument is replaced by 0x1000 minus itself, and
// each vertex is its base vertex plus its delta scaled by that weight in 4096ths.
// FUNCTION: FF7 0x0044d72b
void __cdecl BattleFx_RubyTentaclesBlendVertexDeltas(struct RubyTentaclesBaseModelVertices *dstList, SVECTOR *baseVerts, SVECTOR *deltas, int blendWeight)
{
    SVECTOR *destCursor;
    int vertCnt;
    int i;

    vertCnt = dstList->byteCount / 8;
    destCursor = (SVECTOR *)&dstList->vertexPtr;
    blendWeight = 0x1000 - blendWeight;
    for (i = 0; i < vertCnt; i++) {
        destCursor->vx = baseVerts->vx + (deltas->vx * blendWeight >> 12);
        destCursor->vy = baseVerts->vy + (deltas->vy * blendWeight >> 12);
        destCursor->vz = baseVerts->vz + (deltas->vz * blendWeight >> 12);
        destCursor++;
        baseVerts++;
        deltas++;
    }
}

// Builds the Sting model matrix from the angles g_RubyTentaclesParticleModelAngles and the scale
// g_RubyTentaclesParticleModelScale, then spends the accumulated emission budget at
// g_RubyTentaclesBurstAccumulator1 in 256 steps. Each step scans the 0x155 model vertices
// from a random start for one whose delta Y at g_RubyTentaclesBlendedVertexBuffer is positive,
// allocates a particle slot running BattleFx_RubyTentaclesParticleSpriteTask, places it at the transformed
// vertex (mirroring X on alternate particles) and gives it a random 0x1800..0x1FFF speed.
// FUNCTION: FF7 0x0044d7eb
void BattleFx_RubyTentaclesEmitVertexParticles(void)
{
#pragma pack(push, 1)
    /* Locals by stack slot: see FRAME UNION in lib/codegen.h. */
    union {
        unsigned char storage[76];
        int speed;
        struct { unsigned char pad_to_4[0x4]; int startIndex; };
        struct { unsigned char pad_to_8[0x8]; PsxMatrix modelMatrix; };
        struct { unsigned char pad_to_28[0x28]; int posX; };
        struct { unsigned char pad_to_2C[0x2C]; short posY; };
        struct { unsigned char pad_to_30[0x30]; short posZ; };
        struct { unsigned char pad_to_38[0x38]; int vertexIndex; };
        struct { unsigned char pad_to_3C[0x3C]; BattleFxRubyTentaclesRadialSprite *particleRecord; };
        struct { unsigned char pad_to_40[0x40]; int scanIndex; };
        struct { unsigned char pad_to_44[0x44]; int pointDepth; };
        struct { unsigned char pad_to_48[0x48]; int vertexBase; };
    } frame;
#pragma pack(pop)

    frame.vertexBase = (int)&g_RubyTentaclesBaseModelVertices.vertexPtr;
    RotMatrixXYZ((int *)&g_RubyTentaclesParticleModelAngles, &frame.modelMatrix);
    ScaleMatrix(&frame.modelMatrix, (int *)&g_RubyTentaclesParticleModelScale);
    frame.modelMatrix.t[0] = 0x3E8;
    frame.modelMatrix.t[1] = 0;
    frame.modelMatrix.t[2] = 0;
    SetRotMatrix(&frame.modelMatrix);
    SetTransMatrix(&frame.modelMatrix);
    g_RubyTentaclesBurstAccumulator1 += 0x300;
    while (g_RubyTentaclesBurstAccumulator1 >= 256) {
        frame.startIndex = rand() % 341;
        for (frame.scanIndex = 0; frame.scanIndex < 341; frame.scanIndex++) {
            frame.vertexIndex = (frame.startIndex + frame.scanIndex) % 341;
            frame.vertexIndex = (frame.startIndex + frame.scanIndex) % 341;
            if (((SVECTOR *)&g_RubyTentaclesBlendedVertexBuffer)[frame.vertexIndex].vy > 0) {
                frame.particleRecord = (BattleFxRubyTentaclesRadialSprite *)BATTLE_NEW_TASK_SLOT(BattleFx_RubyTentaclesParticleSpriteTask);
                RotTransPoint((void *)(frame.vertexBase + frame.vertexIndex * 8), &frame.posX, &frame.pointDepth);
                frame.particleRecord->posX = *(short *)&frame.posX;
                frame.particleRecord->posY = frame.posY;
                frame.particleRecord->posZ = frame.posZ;
                if (g_RubyTentaclesToggleFlag != 0) {
                    frame.particleRecord->posX = -frame.particleRecord->posX;
                }
                g_RubyTentaclesToggleFlag ^= 1;
                if (DEAD_IN_RETAIL != 0) {
                    frame.speed = 8192;
                } else {
                    frame.speed = rand() % 2048 + 6144;
                }
                frame.particleRecord->size = *(short *)&frame.speed;
                break;
            }
        }
        g_RubyTentaclesBurstAccumulator1 -= 0x100;
    }
}

// Per-frame handler for a sprite effect: fetches the table entries for g_RubyTentaclesSpriteResourceHandle into
// g_RubyTentaclesCurrentTableGroup and g_RubyTentaclesCurrentTableGroup.drawObj, draws the sprite through BattleFx_RubyTentaclesDrawSprite at the record's position
// with its frame and size, and while unpaused and the sprite exists advances the
// frame, retiring the record with 0xFFFF when the frame reaches the sprite's frame count (the
// second word of its first entry).
// FUNCTION: FF7 0x0044d9a3
void __cdecl BattleFx_RubyTentaclesParticleSpriteTask(void)
{
    BattleFxRubyTentaclesParticleSprite *task;

    task = (BattleFxRubyTentaclesParticleSprite *)BATTLE_CURRENT_TASK_SLOT;
    g_RubyTentaclesCurrentTableGroup.spriteGroup = (BattleFxSpriteGroup *)Gfx_ModelTableGetLoadedRecord(0, g_RubyTentaclesSpriteResourceHandle);
    g_RubyTentaclesCurrentTableGroup.drawObj = Gfx_ModelTableGetSpriteObject(0, g_RubyTentaclesSpriteResourceHandle);
    BattleFx_RubyTentaclesDrawSprite(&task->position, task->frame, task->size);
    if (g_BattleIsPaused == 0 && g_RubyTentaclesCurrentTableGroup.spriteGroup != 0) {
        (task->frame)++;
        if (task->frame == g_RubyTentaclesCurrentTableGroup.spriteGroup->header->frameCount) {
            task->ownerSlot = BATTLE_TASK_FREE;
        }
    }
}

// Submits one sprite draw: the table entries for g_RubyTentaclesSpriteResourceHandle go into g_RubyTentaclesSpriteDrawRequest and
// g_RubyTentaclesSpriteDrawRequest.drawObj, BattleFx_RubyTentaclesPlaceSpritePosition places it at position with size size and depth -1000, the frame frameIndex goes
// to g_RubyTentaclesSpriteDrawRequest.frameIndex, and BattleFx_SubmitSpriteDraw chains the packet onto g_BattleOverlayDrawListHead with the bank
// at g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED and kind 0xC.
// FUNCTION: FF7 0x0044da4b
void __cdecl BattleFx_RubyTentaclesDrawSprite(void *position, int frameIndex, int size)
{
    g_RubyTentaclesSpriteDrawRequest.spriteGroup = (BattleFxSpriteGroup *)Gfx_ModelTableGetLoadedRecord(0, g_RubyTentaclesSpriteResourceHandle);
    g_RubyTentaclesSpriteDrawRequest.drawObj = Gfx_ModelTableGetSpriteObject(0, g_RubyTentaclesSpriteResourceHandle);
    BattleFx_RubyTentaclesPlaceSpritePosition(position, (short)size, 0xFFFFFC18);
    g_RubyTentaclesSpriteDrawRequest.frameIndex = frameIndex;
    g_BattleOverlayDrawListHead = BattleFx_SubmitSpriteDraw(&g_RubyTentaclesSpriteDrawRequest, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleOverlayDrawListHead);
}

// Places a sprite particle at position, storing stateWord in g_RubyTentaclesParticleState.stateWord. It
// sets the placement matrix rows from stateWord and the rotation and translation matrices from
// g_RubyTentaclesCombinedMatrix, then transforms position into the posXDword, posYDword and posZDword
// fields. When offset is not zero the point is pushed along the normalized vector by offset in
// 4096ths, though the Y and Z terms use ny and dirZ, which the normalize call does not set in this
// code. Returns the address of placement matrix row 0.
// FUNCTION: FF7 0x0044dac0
int __cdecl BattleFx_RubyTentaclesPlaceSpritePosition(void *position, short stateWord, int offset)
{
    int otz;
    VECTOR normal;

    g_RubyTentaclesParticleState.stateWord = stateWord;
    g_RubyTentaclesPlacementMatrixRow1 = (g_RubyTentaclesParticleState.stateWord);
    g_RubyTentaclesPlacementMatrixRow0 = g_RubyTentaclesPlacementMatrixRow1;
    SetRotMatrix(&g_RubyTentaclesCombinedMatrix.matrix);
    SetTransMatrix(&g_RubyTentaclesCombinedMatrix.matrix);
    RotTransPoint(position, (int *)&g_RubyTentaclesParticleState.posXDword, &otz);
    if (offset != 0) {
        NormalizeVectorFixed((int *)&g_RubyTentaclesParticleState.posXDword, &normal);
        g_RubyTentaclesParticleState.posXDword += normal.vx * offset >> 12;
        g_RubyTentaclesParticleState.posYDword += normal.vy * offset >> 12;
        g_RubyTentaclesParticleState.posZDword += normal.vz * offset >> 12;
    }
    SetRotMatrix(&g_RubyTentaclesPlacementMatrixRow0);
    SetTransMatrix(&g_RubyTentaclesPlacementMatrixRow0);
    return (int)&g_RubyTentaclesPlacementMatrixRow0;
}

// Allocates an effect record running BattleFx_RubyTentaclesEffectRecordTask and stores actor as its first word.
// FUNCTION: FF7 0x0044db9b
void BattleFx_RubyTentaclesSpawnEffectRecord(short actor)
{
    BattleFxRubyTentaclesEffectRecord *rec;

    rec = (BattleFxRubyTentaclesEffectRecord *)BATTLE_NEW_TASK_SLOT(BattleFx_RubyTentaclesEffectRecordTask);
    rec->actorIndex = actor;
}

// Per-frame step for a sting effect record, which drives the actor at p->actorIndex. Unless
// g_BattleIsPaused is set, on timer 0 it sets the actor posY to 0x1388. For timer below 0xF it
// lowers posY by 0x14D each frame, clears drawFlags bit 0x04 and zeroes posY at timer 0xE, and
// spawns a radial particle burst at the actor position using g_RubyTentaclesParticleProgress1, which it
// advances by 0x100 per frame. Otherwise it sets actorIndex to 0xFFFF. Unless paused, the timer
// then advances; the actor's attached parts are drawn into the overlay draw list every frame.
// FUNCTION: FF7 0x0044dbc8
void __cdecl BattleFx_RubyTentaclesEffectRecordTask(void)
{
    BattleFxRubyTentaclesEffectRecord *task;

    task = (BattleFxRubyTentaclesEffectRecord *)BATTLE_CURRENT_TASK_SLOT;
    if (g_BattleIsPaused == 0) {
        if (task->timer == 0) {
            g_BattleActorRecords[task->actorIndex].posY = 5000;
            (task->timer)++;
            return;
        }
        if (task->timer < 15) {
            g_BattleActorRecords[task->actorIndex].posY -= 333;
            if (task->timer == 14) {
                g_BattleActorRecords[task->actorIndex].drawFlags &= 0xFB;
                g_BattleActorRecords[task->actorIndex].posY = 0;
            }
            g_RubyTentaclesParticleProgress1 += 0x100;
            g_RubyTentaclesParticleProgress1 = BattleFx_RubyTentaclesSpawnRadialParticleBurst((Vec3sPacked *)&g_BattleActorRecords[task->actorIndex].posX, g_RubyTentaclesParticleProgress1);
        } else {
            task->actorIndex = 0xFFFF;
        }
        (task->timer)++;
    }
    g_BattleOverlayDrawListHead = BattleFx_RubyTentaclesDrawRecordAttachedParts(task->actorIndex, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, (BattleFxRubyTentaclesMeshPacket *)g_BattleOverlayDrawListHead);
}

// Draws the attached parts of the actor at actorIndex. For each part whose entry in
// g_RubyTentaclesEnemyPointerTable is set, it fetches the part's attach matrix for index part + 1, composes
// it relative to the battle camera, and draws the mesh with a fixed 0x80 by 0x20 header at origin
// zero. Returns the advanced primitive buffer pointer.
// FUNCTION: FF7 0x0044dd27
int __cdecl BattleFx_RubyTentaclesDrawRecordAttachedParts(int actorIndex, int drawMode, int shade, BattleFxRubyTentaclesMeshPacket *primBuf)
{
#pragma pack(push, 1)
    /* Locals by stack slot: see FRAME UNION in lib/codegen.h. */
    union {
        unsigned char storage[56];
        BattleFxActorAttachedParts *actorParts;
        struct { unsigned char pad_to_4[0x4]; PsxMatrix composedMatrix; };
        struct { unsigned char pad_to_24[0x24]; int partIndex; };
        struct { unsigned char pad_to_28[0x28]; int meshHeader; };
        struct { unsigned char pad_to_2C[0x2C]; int meshWidth; };
        struct { unsigned char pad_to_30[0x30]; short meshOriginX; };
        struct { unsigned char pad_to_32[0x32]; short meshOriginY; };
        struct { unsigned char pad_to_34[0x34]; short meshHeight; };
        struct { unsigned char pad_to_36[0x36]; short partsField16; };
    } frame;
#pragma pack(pop)

    frame.actorParts = (BattleFxActorAttachedParts *)&g_BattleActorRecords[actorIndex].modelId;
    for (frame.partIndex = 0; frame.partIndex < frame.actorParts->partCount; frame.partIndex++) {
        if (g_RubyTentaclesEnemyPointerTable[frame.partIndex] != 0) {
            Battle3d_GetActorAttachMatrix(actorIndex, frame.partIndex + 1, (PsxMatrix *)((int)frame.actorParts + frame.partIndex * 0x34 + 0x174));
            Battle_ComposeMatrixRelativeToCamera((short *)g_BattleCameraTransform.matrix, (void *)((int)frame.actorParts + frame.partIndex * 0x34 + 0x174), &frame.composedMatrix);
            frame.meshHeader = g_RubyTentaclesEnemyPointerTable[frame.partIndex];
            frame.meshWidth = 128;
            frame.meshOriginX = 0;
            frame.meshOriginY = 0;
            frame.meshHeight = 32;
            frame.partsField16 = frame.actorParts->rootYaw;
            primBuf = (BattleFxRubyTentaclesMeshPacket *)(BattleFx_RubyTentaclesDrawPsxMeshPrimitives((BattleFxPsxMeshHeader *)&frame.meshHeader, drawMode, shade, primBuf, &frame.composedMatrix, (void *)g_BattleCameraTransform.matrix));
        }
    }
    return (int)primBuf;
}

// Draws one attached-part mesh: transforms its vertices with matrix into a stack scratch (Y
// clamped to at most 0), then draws its gouraud triangles and quads with matrix2, filling packets
// from the render state block. Returns the packet cursor. The 4 KB scratch is the original frame's.
// FUNCTION: FF7 0x0044de1c
int __cdecl BattleFx_RubyTentaclesDrawPsxMeshPrimitives(BattleFxPsxMeshHeader *mesh, int mode, int index, BattleFxRubyTentaclesMeshPacket *scale, void *matrix, void *matrix2)
{
#pragma pack(push, 1)
    /* Locals by stack slot: see FRAME UNION in lib/codegen.h. */
    union {
        unsigned char storage[4180];
        int clampedY;
        struct { unsigned char pad_to_4[0x4]; int elementCount; };
        struct { unsigned char pad_to_14[0x14]; unsigned char vertexBuffer[4096]; };
        struct { unsigned char pad_to_1014[0x1014]; int vertexIndex; };
        struct { unsigned char pad_to_1018[0x1018]; StingStreamCursor meshCursor; };
        struct { unsigned char pad_to_101C[0x101C]; RubyTentaclesPolyG4 *packetCursor; };
        struct { unsigned char pad_to_1020[0x1020]; int capabilityFlags; };
        struct { unsigned char pad_to_1024[0x1024]; int supportCount; };
        struct { unsigned char pad_to_1028[0x1028]; RubyTentaclesPolyG3 *packetHead; };
        struct { unsigned char pad_to_1034[0x1034]; BattleFxRubyTentaclesPsxMeshEntry *vertexEntry; };
        struct { unsigned char pad_to_1038[0x1038]; int entryCount; };
        struct { unsigned char pad_to_103C[0x103C]; int vertexPtrC; };
        struct { unsigned char pad_to_1040[0x1040]; int vertexCursor; };
        struct { unsigned char pad_to_1048[0x1048]; int vertexPtr1; };
        struct { unsigned char pad_to_1050[0x1050]; int vertexPtrA; };
    } frame;
#pragma pack(pop)

    frame.vertexEntry = (BattleFxRubyTentaclesPsxMeshEntry *)frame.vertexBuffer;
    frame.vertexCursor = mesh->dataPtr + 4;
    frame.meshCursor.addr = frame.vertexCursor + *(int *)mesh->dataPtr;
    SetRotMatrix(matrix);
    SetTransMatrix(matrix);
    for (frame.vertexIndex = 0; frame.vertexIndex < *(int *)mesh->dataPtr / 8; frame.vertexIndex++) {
        RotTransPoint((void *)frame.vertexCursor, (int *)frame.vertexEntry, &frame.capabilityFlags);
        frame.vertexEntry->projected[frame.vertexIndex].vx = frame.vertexEntry->rotTransX;
        if (frame.vertexEntry->rotTransY < 0) {
            frame.clampedY = frame.vertexEntry->rotTransY;
        } else {
            frame.clampedY = 0;
        }
        frame.vertexEntry->projected[frame.vertexIndex].vy = *(short *)&frame.clampedY;
        frame.vertexEntry->projected[frame.vertexIndex].vz = frame.vertexEntry->rotTransZ;
        frame.vertexCursor += 8;
    }
    frame.vertexCursor = (int)frame.vertexEntry->projected;
    frame.meshCursor.addr += 8;
    SetRotMatrix(matrix2);
    SetTransMatrix(matrix2);
    frame.entryCount = *frame.meshCursor.word;
    frame.meshCursor.addr += 4;
    RefreshGlobalTransformState();
    frame.packetHead = (RubyTentaclesPolyG3 *)Gfx_GetPsxPacketScratchPtr();
    frame.vertexPtrA = frame.vertexCursor + frame.meshCursor.g3->vertex0;
    frame.vertexPtr1 = frame.vertexCursor + frame.meshCursor.g3->vertex1;
    frame.vertexPtrC = frame.vertexCursor + frame.meshCursor.g3->vertex2;
    for (frame.vertexIndex = 0; frame.vertexIndex < frame.entryCount; frame.vertexIndex++) {
        StoreDeferredDrawArgs((void *)frame.vertexPtrA, (void *)frame.vertexPtr1, (void *)frame.vertexPtrC);
        ApplyDeferredDrawArgs();
        frame.vertexPtrA = frame.vertexCursor + frame.meshCursor.g3[1].vertex0;
        frame.vertexPtr1 = frame.vertexCursor + frame.meshCursor.g3[1].vertex1;
        frame.vertexPtrC = frame.vertexCursor + frame.meshCursor.g3[1].vertex2;
        Gfx_PsxStoreClearFlag(&frame.capabilityFlags);
        if ((frame.capabilityFlags & 0x60000) == 0) {
            if ((mesh->flags & 0x20) != 0) {
                frame.supportCount = 1;
            } else {
                Gfx_PsxStoreFrontFacing(&frame.supportCount);
            }
            if (frame.supportCount > 0) {
                frame.packetHead->tag = 0x6000000;
                Gfx_ReadTransformOrderingDepth2(&frame.elementCount);
                if (mesh->shade != 0) {
                    Gfx_ShadePsxTriVertexColors(&frame.meshCursor.g3->rgb0, &frame.meshCursor.g3->rgb1, &frame.meshCursor.g3->rgb2, mesh->shade, &frame.packetHead->rgb0, &frame.packetHead->rgb1, &frame.packetHead->rgb2);
                } else {
                    frame.packetHead->color0 = frame.meshCursor.g3->color0;
                    frame.packetHead->color1 = frame.meshCursor.g3->color1;
                    frame.packetHead->color2 = frame.meshCursor.g3->color2;
                }
                if ((mesh->flags & 8) != 0) {
                    frame.packetHead->rgb0.cd |= 2;
                }
                Gfx_DrawPsxPrimitive(frame.packetHead);
            }
        }
        frame.meshCursor.g3++;
    }
    frame.entryCount = *frame.meshCursor.word;
    frame.meshCursor.addr += 4;
    frame.packetCursor = (RubyTentaclesPolyG4 *)frame.packetHead;
    frame.vertexPtrA = frame.vertexCursor + frame.meshCursor.g4->vertex0;
    frame.vertexPtr1 = frame.vertexCursor + frame.meshCursor.g4->vertex1;
    frame.vertexPtrC = frame.vertexCursor + frame.meshCursor.g4->vertex2;
    for (frame.vertexIndex = 0; frame.vertexIndex < frame.entryCount; frame.vertexIndex++) {
        StoreDeferredDrawArgs((void *)frame.vertexPtrA, (void *)frame.vertexPtr1, (void *)frame.vertexPtrC);
        ApplyDeferredDrawArgs();
        frame.vertexPtrA = frame.vertexCursor + frame.meshCursor.g4[1].vertex0;
        frame.vertexPtr1 = frame.vertexCursor + frame.meshCursor.g4[1].vertex1;
        frame.vertexPtrC = frame.vertexCursor + frame.meshCursor.g4[1].vertex2;
        Gfx_PsxStoreClearFlag(&frame.capabilityFlags);
        if ((frame.capabilityFlags & 0x60000) == 0) {
            if ((mesh->flags & 0x20) != 0) {
                frame.supportCount = 1;
            } else {
                Gfx_PsxStoreFrontFacing(&frame.supportCount);
            }
            if (frame.supportCount > 0) {
                SetPendingResourceHandle((GfxPsxShortVertexSlot *)(frame.vertexCursor + frame.meshCursor.g4->vertex3));
                ApplyPendingResourceHandle();
                Gfx_ReadTransformOrderingDepth2(&frame.elementCount);
                frame.packetCursor->tag = 0x8000000;
                if (mesh->shade != 0) {
                    Gfx_ShadePsxTriVertexColors(&frame.meshCursor.g4->rgb0, &frame.meshCursor.g4->rgb1, &frame.meshCursor.g4->rgb2, mesh->shade, &frame.packetCursor->rgb0, &frame.packetCursor->rgb1, &frame.packetCursor->rgb2);
                    Gfx_ShadePsxVertexColor(&frame.meshCursor.g4->rgb3, mesh->shade, &frame.packetCursor->rgb3);
                } else {
                    frame.packetCursor->color0 = frame.meshCursor.g4->color0;
                    frame.packetCursor->color1 = frame.meshCursor.g4->color1;
                    frame.packetCursor->color2 = frame.meshCursor.g4->color2;
                    frame.packetCursor->color3 = frame.meshCursor.g4->color3;
                }
                if ((mesh->flags & 8) != 0) {
                    frame.packetCursor->rgb0.cd |= 2;
                }
                Gfx_DrawPsxPrimitive(frame.packetCursor);
            }
        }
        frame.meshCursor.g4++;
    }
    return (int)frame.packetCursor;
}

// Spends remaining in 256 steps, each spawning a particle sprite at a random angle and a distance
// of 0x12C..0x41F from origin in the XZ plane, with a random 0x1800..0x1FFF size. Returns what is left.
// FUNCTION: FF7 0x0044e2d0
int __cdecl BattleFx_RubyTentaclesSpawnRadialParticleBurst(Vec3sPacked *origin, int remaining)
{
#pragma pack(push, 1)
    /* Locals by stack slot: see FRAME UNION in lib/codegen.h. */
    union {
        unsigned char storage[20];
        int spriteParam;
        struct { unsigned char pad_to_4[0x4]; int distanceRoll; };
        struct { unsigned char pad_to_8[0x8]; BattleFxRubyTentaclesRadialSprite *particle; };
        struct { unsigned char pad_to_C[0xC]; int distance; };
        struct { unsigned char pad_to_10[0x10]; int angle; };
    } frame;
#pragma pack(pop)

    while (remaining >= 256) {
        frame.angle = rand() & 0xFFF;
        if (DEAD_IN_RETAIL != 0) {
            frame.distanceRoll = 0x320;
        } else {
            frame.distanceRoll = rand() % 0x1F4 + 0x12C;
        }
        frame.distance = frame.distanceRoll;
        frame.particle = (BattleFxRubyTentaclesRadialSprite *)BATTLE_NEW_TASK_SLOT(BattleFx_RubyTentaclesParticleSpriteTask);
        frame.particle->posX = origin->vx + (SinFixed(frame.angle) * frame.distance >> 12);
        frame.particle->posY = 0;
        frame.particle->posZ = origin->vz + (CosFixed(frame.angle) * frame.distance >> 12);
        if (DEAD_IN_RETAIL != 0) {
            frame.spriteParam = 0x2000;
        } else {
            frame.spriteParam = rand() % 2048 + 6144;
        }
        frame.particle->size = *(short *)&frame.spriteParam;
        remaining -= 256;
    }
    return remaining;
}

// Per-frame radial emitter of the Sting timeline: adds 0x200 to g_RubyTentaclesBurstAccumulator2 and spends
// it in 256 steps, each spawning a particle sprite at a random angle and a distance of 0x1F4..0x3E7
// from the emitter centre with a random 0x1800..0x27FF size. Retires after 10 frames.
// FUNCTION: FF7 0x0044e3d3
void __cdecl BattleFx_RubyTentaclesRadialSpriteEmitterTask(void)
{
#pragma pack(push, 1)
    /* Locals by stack slot: see FRAME UNION in lib/codegen.h. */
    union {
        unsigned char storage[24];
        int spriteParam;
        struct { unsigned char pad_to_4[0x4]; int distanceRoll; };
        struct { unsigned char pad_to_8[0x8]; BattleFxRubyTentaclesRadialSprite *sprite; };
        struct { unsigned char pad_to_C[0xC]; BattleFxRubyTentaclesRadialEmitter *emitter; };
        struct { unsigned char pad_to_10[0x10]; int distance; };
        struct { unsigned char pad_to_14[0x14]; int angle; };
    } frame;
#pragma pack(pop)

    frame.emitter = (BattleFxRubyTentaclesRadialEmitter *)BATTLE_CURRENT_TASK_SLOT;
    if (g_BattleIsPaused != 0) {
        return;
    }
    g_RubyTentaclesBurstAccumulator2 += 0x200;
    while (g_RubyTentaclesBurstAccumulator2 >= 256) {
        frame.angle = rand() & 0xFFF;
        if (DEAD_IN_RETAIL != 0) {
            frame.distanceRoll = 0x3E8;
        } else {
            frame.distanceRoll = rand() % 0x1F4 + 0x1F4;
        }
        frame.distance = frame.distanceRoll;
        frame.sprite = (BattleFxRubyTentaclesRadialSprite *)BATTLE_NEW_TASK_SLOT(BattleFx_RubyTentaclesParticleSpriteTask);
        frame.sprite->posX = frame.emitter->posX + (SinFixed(frame.angle) * frame.distance >> 12);
        frame.sprite->posY = 0;
        frame.sprite->posZ = frame.emitter->posZ + (CosFixed(frame.angle) * frame.distance >> 12);
        if (DEAD_IN_RETAIL != 0) {
            frame.spriteParam = 0x2800;
        } else {
            frame.spriteParam = rand() % 4096 + 6144;
        }
        frame.sprite->size = *(short *)&frame.spriteParam;
        g_RubyTentaclesBurstAccumulator2 -= 0x100;
    }
    (frame.emitter->frame)++;
    if (frame.emitter->frame >= 10) {
        frame.emitter->ownerSlot = BATTLE_TASK_FREE;
    }
}

// Sets up a weapon effect: captures the render state block into g_BattleOverlayDrawListHead, loads weapon
// resource 1, builds the rotation matrix g_RubyTentaclesRotationMatrix from the angles at g_RubyTentaclesRotationAngles, and starts
// the task BattleFx_RubyTentaclesTimelineTask.
// FUNCTION: FF7 0x0044e538
void __cdecl BattleFx_RubyTentaclesSpawnTimeline(int targetMask, int actorIdx)
{
    g_BattleOverlayDrawListHead = (int)Gfx_GetPsxPacketScratchPtr();
    BattleFx_WeaponLoadResRubyTentacles();
    RotMatrix(&g_RubyTentaclesRotationAngles, g_RubyTentaclesRotationMatrix);
    Battle_AllocateResourceSlot(BattleFx_RubyTentaclesTimelineTask);
}

// Per-frame timeline for the Weapon1 effect. The combined matrix is recomputed from the camera
// transform on every call, even while paused; nothing else runs while the battle is paused. On
// frame 0 it starts an envelope, allocates two radial sprite emitter tasks, schedules a bit-pattern
// callback and plays sound 0x278. From frame 0x2E on it frees the enemy pointer table and the
// ENEMY012.DAT data and clears both globals; before that it increments the frame counter.
// FUNCTION: FF7 0x0044e56b
void __cdecl BattleFx_RubyTentaclesTimelineTask(void)
{
    int unused; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    BattleTaskSlot *task;
    BattleFxRubyTentaclesTimelineSlot *emitter;

    task = BATTLE_CURRENT_TASK_SLOT;
    MultiplyMatrix(g_BattleCameraTransform.matrix, &g_RubyTentaclesRotationMatrix, &g_RubyTentaclesCombinedMatrix.matrix);
    if (g_BattleIsPaused != 0) {
        return;
    }
    if (task->frameCounter == 0) {
        BattleFx_RubyTentaclesBeginEnvelope(0x14, 0, 30, 10);
        emitter = (BattleFxRubyTentaclesTimelineSlot *)BATTLE_NEW_TASK_SLOT(BattleFx_RubyTentaclesSecondaryRadialEmitterTask);
        emitter->centerX = 2500;
        emitter->centerZ = 0xF254;
        emitter = (BattleFxRubyTentaclesTimelineSlot *)BATTLE_NEW_TASK_SLOT(BattleFx_RubyTentaclesSecondaryRadialEmitterTask);
        emitter->centerX = 0xF63C;
        emitter->centerZ = 0xF254;
        Battle_CreateBitPatternCallbackTask(0x60, 0, 0, BattleFx_RubyTentaclesSpawnRecordCallback);
        Battle_DispatchSfxOpcodeDirect(SOUND_SFX_PLAY_1, 0x40, 0x278);
    }
    if (task->frameCounter >= 46) {
        task->ownerSlot = BATTLE_TASK_FREE;
        // STRING: FF7 0x007e2ac0
        GameHeapFree(g_RubyTentaclesEnemyPointerTable, "C:\\FF7\\src\\battle\\yasui\\sting.cpp", 874);
        // STRING: FF7 0x007e2ae4
        GameHeapFree(g_RubyTentaclesEnemyFileData, "C:\\FF7\\src\\battle\\yasui\\sting.cpp", 875);
        g_RubyTentaclesEnemyPointerTable = 0;
        g_RubyTentaclesEnemyFileData = 0;
    } else {
        (task->frameCounter)++;
    }
}

// Allocates an effect record running BattleFx_RubyTentaclesRecordTask and stores actor as its first word.
// FUNCTION: FF7 0x0044e6bc
void BattleFx_RubyTentaclesSpawnRecordCallback(short actor)
{
    BattleFxRubyTentaclesRecord *rec;

    rec = (BattleFxRubyTentaclesRecord *)BATTLE_NEW_TASK_SLOT(BattleFx_RubyTentaclesRecordTask);
    rec->actorIndex = actor;
}

// Per-frame record task for the Weapon1 effect. Unless paused, it sets bit 4 of the actor's
// drawFlags on frame 0, and while frameCount is below 0x1E it moves the actor's posY by 0xA6 and
// advances g_RubyTentaclesParticleProgress2 by 0x100 for a radial particle burst. From frame 0x1E on it
// clears the record's actorIndex to 0xFFFF. The attached parts are drawn into the overlay draw list
// on every call, paused or not.
// FUNCTION: FF7 0x0044e6e9
void __cdecl BattleFx_RubyTentaclesRecordTask(void)
{
    BattleFxRubyTentaclesRecord *task;

    task = (BattleFxRubyTentaclesRecord *)BATTLE_CURRENT_TASK_SLOT;
    if (g_BattleIsPaused == 0) {
        if (task->frameCount == 0) {
            g_BattleActorRecords[task->actorIndex].drawFlags |= 4;
            (task->frameCount)++;
            return;
        }
        if (task->frameCount < 30) {
            g_BattleActorRecords[task->actorIndex].posY += 166;
            g_RubyTentaclesParticleProgress2 += 0x100;
            g_RubyTentaclesParticleProgress2 = BattleFx_RubyTentaclesSpawnRadialParticleBurst((Vec3sPacked *)&g_BattleActorRecords[task->actorIndex].posX, g_RubyTentaclesParticleProgress2);
        } else {
            task->actorIndex = 0xFFFF;
        }
        (task->frameCount)++;
    }
    g_BattleOverlayDrawListHead = BattleFx_RubyTentaclesDrawRecordAttachedParts(task->actorIndex, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, (BattleFxRubyTentaclesMeshPacket *)g_BattleOverlayDrawListHead);
}

// The Weapon1 counterpart of BattleFx_RubyTentaclesRadialSpriteEmitterTask: one sprite per frame, from
// g_RubyTentaclesBurstAccumulator3, for 40 frames.
// FUNCTION: FF7 0x0044e80d
void __cdecl BattleFx_RubyTentaclesSecondaryRadialEmitterTask(void)
{
#pragma pack(push, 1)
    /* Locals by stack slot: see FRAME UNION in lib/codegen.h. */
    union {
        unsigned char storage[24];
        int spriteParam;
        struct { unsigned char pad_to_4[0x4]; int distanceRoll; };
        struct { unsigned char pad_to_8[0x8]; BattleFxRubyTentaclesRadialSprite *sprite; };
        struct { unsigned char pad_to_C[0xC]; BattleFxRubyTentaclesRadialEmitter *emitter; };
        struct { unsigned char pad_to_10[0x10]; int distance; };
        struct { unsigned char pad_to_14[0x14]; int angle; };
    } frame;
#pragma pack(pop)

    frame.emitter = (BattleFxRubyTentaclesRadialEmitter *)BATTLE_CURRENT_TASK_SLOT;
    if (g_BattleIsPaused != 0) {
        return;
    }
    g_RubyTentaclesBurstAccumulator3 += 0x100;
    while (g_RubyTentaclesBurstAccumulator3 >= 256) {
        frame.angle = rand() & 0xFFF;
        if (DEAD_IN_RETAIL != 0) {
            frame.distanceRoll = 0x3E8;
        } else {
            frame.distanceRoll = rand() % 0x1F4 + 0x1F4;
        }
        frame.distance = frame.distanceRoll;
        frame.sprite = (BattleFxRubyTentaclesRadialSprite *)BATTLE_NEW_TASK_SLOT(BattleFx_RubyTentaclesParticleSpriteTask);
        frame.sprite->posX = frame.emitter->posX + (SinFixed(frame.angle) * frame.distance >> 12);
        frame.sprite->posY = 0;
        frame.sprite->posZ = frame.emitter->posZ + (CosFixed(frame.angle) * frame.distance >> 12);
        if (DEAD_IN_RETAIL != 0) {
            frame.spriteParam = 0x2800;
        } else {
            frame.spriteParam = rand() % 4096 + 6144;
        }
        frame.sprite->size = *(short *)&frame.spriteParam;
        g_RubyTentaclesBurstAccumulator3 -= 0x100;
    }
    (frame.emitter->frame)++;
    if (frame.emitter->frame >= 40) {
        frame.emitter->ownerSlot = BATTLE_TASK_FREE;
    }
}

// Loads ENEMY012.DAT into g_RubyTentaclesEnemyFileData and builds a heap table of pointers into its
// blocks for the Weapon1 effect. The file starts with an entry count and an offset table; the block
// at the first offset gives the number of entries. The table gets one slot per entry, or a single
// slot when the count is not positive, and each entry with a nonzero offset is stored as blockBase
// plus that offset. Unreferenced padding locals preserve the retail VC5 /Od stack frame size.
// FUNCTION: FF7 0x0044e972
int *__cdecl BattleFx_RubyTentaclesLoadEnemy012PointerTable(void)
{
    int idx;
    int padSlot[50]; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    int scale;
    int numTableEntries;
    int offsetTable;
    int padWords[35]; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    int stackWords; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    int cursorCopy;
    int filePosition;
    int offset;
    int entryCnt;
    int blockBase;
    int padReserve[14]; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    int unusedGap[51]; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    int *entries;
    int valid;
    int endAddr;
    int sizeBytes;
    int loadedPtr;
    int scratch[51];

    Battle_PushDataDirectory(scratch);
    valid = 1;
    // STRING: FF7 0x007e2b08
    g_RubyTentaclesEnemyFileData = (void *)LoadDiskFile(&sizeBytes, "ENEMY012.DAT");
    if (g_RubyTentaclesEnemyFileData != 0) {
        loadedPtr = (int)g_RubyTentaclesEnemyFileData;
        endAddr = loadedPtr;
        numTableEntries = *(int *)endAddr;
        endAddr += 4;
        offsetTable = endAddr;
        endAddr += numTableEntries * 4;
        scale = 1;
        blockBase = loadedPtr + *(int *)offsetTable * scale;
        filePosition = blockBase;
        entryCnt = *(int *)filePosition;
        filePosition += 4;
        if (entryCnt > 0) {
            // STRING: FF7 0x007e2b18
            entries = (int *)GameHeapAlloc(entryCnt, 4, "C:\\FF7\\src\\battle\\yasui\\sting.cpp", 976);
        } else {
            // STRING: FF7 0x007e2b3c
            entries = (int *)GameHeapAlloc(entryCnt + 1, 4, "C:\\FF7\\src\\battle\\yasui\\sting.cpp", 980);
        }
        if (entryCnt > 0) {
            filePosition += 2;
            filePosition += 2;
            offset = *(int *)filePosition;
            filePosition += 4;
            cursorCopy = filePosition;
            for (idx = 0; idx < entryCnt; idx++) {
                filePosition += 2;
                filePosition += 2;
                offset = *(int *)filePosition;
                filePosition += 4;
                if (offset != 0) {
                    entries[idx] = blockBase + offset;
                }
            }
        } else {
            filePosition += 2;
            filePosition += 2;
            offset = *(int *)filePosition;
            filePosition += 4;
            if (offset != 0) {
                *entries = blockBase + offset;
            }
        }
    }
    Battle_PopDataDirectory(scratch);
    return entries;
}
} /* extern "C" */
