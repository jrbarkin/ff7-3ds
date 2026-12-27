// src/ff7/src/battle/battle_fx_special_hidden_one_card.cpp
/* Enemy Special Effect [idx 52]: HiddenOneCard (JP: heart2 / ハート2 (Heart 2), asset: "special/heart2") — Hidden One (0x1f7, Death Dealer) */
// Contents: Battle special effect for the second heart attack. It loads the heart resources, starts
//   the effect, and runs the timeline, the gather-to-center and pull-actor tasks, and the sprite,
//   particle, and growing model tasks.

/* C++ TU (retail .cpp); extern "C" keeps C symbol linkage. */
#include "lib/enums/sound.h"
#include "ff7/types/battle.h"
#include "lib/types/graphics.h"
#include "lib/types/polygon.h"
#include "ff7/camera_script.h"
#include <stdlib.h>
#include <string.h>
#include "lib/codegen.h"
#include "ff7/api/battle.h"
#include "ff7/api/menu.h"
#include "lib/api/sound.h"
#include "lib/api/graphics.h"
#include "ff7/battle_tasks.h"
#include "ff7/types/battle_actors.h"
extern "C" {

#pragma function(memcpy)

// clang-format off
// GLOBAL: FF7 0x0083bd10
unsigned char g_rawData_0083bd10[113888] EXE_DATA;
// GLOBAL: FF7 0x008579f0
int g_BattleSpecialHiddenOneCardResourceDefs = 0x001900B6;
int g_BattleSpecialHiddenOneCardResourceDefsHeadPtr[1] = {
    (int)((char *)&g_BattleSpecialHiddenOneCardResourceNames + 0x0)
};
// clang-format on

// clang-format off
// GLOBAL: FF7 0x008579f8
int g_BattleSpecialHiddenOneCardResourceDefsDataTail[24] EXE_DATA = {
    0x0, 0x0, 0x0, 0, (int)((char *)&g_BattleSpecialHiddenOneCardResourceNames + 0xc), (int)((char *)&g_BattleSpecialHiddenOneCardResourceNames + 0x18),
    0x0, 0x0, 0, (int)((char *)&g_BattleSpecialHiddenOneCardResourceNames + 0x24), (int)((char *)&g_BattleSpecialHiddenOneCardResourceNames + 0x30), 0x0,
    0x0, 0, (int)((char *)&g_BattleSpecialHiddenOneCardResourceNames + 0x3c), 0x0, 0x0, 0x0,
    0, (int)((char *)&g_BattleSpecialHiddenOneCardResourceNames + 0x48), 0x0, 0x0, 0x0, 0x0
};
// The forward axis (0, 0, -4096) the facing vectors and the impact direction are built from.
// GLOBAL: FF7 0x00857a58
VECTOR g_BattleSpecialHiddenOneCardForwardAxisFixed12 EXE_DATA;
// The right axis (4096, 0, 0) the spinning model turns about.
// GLOBAL: FF7 0x00857a68
VECTOR g_BattleSpecialHiddenOneCardRightAxisFixed12 EXE_DATA;
// The two layer sprite requests BattleFx_SpecialHiddenOneCardScalingSpritePairTask draws: sprite entry 1
// whole, and the spriteGroup and drawObj of sprite entry 2, whose colour and frame are the 8 bytes
// after this object.
typedef struct {
    BattleFxSpriteRequest layer1;
    int layer2SpriteGroup;
    int layer2DrawObj;
} BattleSpecialHiddenOneCardLayerSprites;
// GLOBAL: FF7 0x00857a78
BattleSpecialHiddenOneCardLayerSprites g_BattleSpecialHiddenOneCardSpriteConfig1 EXE_DATA;
// GLOBAL: FF7 0x00857a90
unsigned char g_rawData_00857a90[8] EXE_DATA;
// clang-format on

// clang-format off
// The layer sprites' model matrix: the scale on the diagonal turned a quarter about X, translated to
// the task's position.
typedef struct {
    PsxMatrix matrix;
    unsigned char pad_1E[0x2];
} BattleSpecialHiddenOneCardLayerMatrix;
// GLOBAL: FF7 0x00857a98
BattleSpecialHiddenOneCardLayerMatrix g_BattleSpecialHiddenOneCardVertexCoords EXE_DATA;
// GLOBAL: FF7 0x00857ab8
unsigned char g_rawData_00857ab8[16] EXE_DATA;
// clang-format on

// clang-format off
// The head of the particles' sprite-quad request (BattleFxSpriteQuadRequest's offsetX and offsetY);
// the request runs on through g_rawData_00857acc and g_BattleSpecialHiddenOneCardSpriteRequest.
typedef struct {
    short offsetX;
    short offsetY;
} BattleSpecialHiddenOneCardQuadHead;
// GLOBAL: FF7 0x00857ac8
BattleSpecialHiddenOneCardQuadHead g_BattleSpecialHiddenOneCardParticleQuad = {-16, -16};
unsigned char g_rawData_00857acc[4] = {0x80, 0x00, 0x1f, 0x1f};
// clang-format on

// clang-format off
// The particle sprite-quad request starts at g_BattleSpecialHiddenOneCardParticleQuad; this object holds its
// BattleFxSpriteQuadRequest fields from colorR on, and four bytes after the request.
typedef struct {
    char colorR;
    char colorG;
    char colorB;
    unsigned char code;
    short flags;
    short cellWord;
    int quadState;
    unsigned char pad_0C[0x4];
} BattleSpecialHiddenOneCardQuadTail;
// GLOBAL: FF7 0x00857ad0
BattleSpecialHiddenOneCardQuadTail g_BattleSpecialHiddenOneCardSpriteRequest EXE_DATA;
// GLOBAL: FF7 0x00857ae0
int g_BattleSpecialHiddenOneCardScaleFixed12 = 4096;
unsigned char g_rawData_00857ae4[4] = {0x00, 0x10, 0x00, 0x00};
// clang-format on

// clang-format off
// The growing model's scale vector is g_BattleSpecialHiddenOneCardScaleFixed12 (X), the 0x1000 after it (Y)
// and scaleZ here; its model draw request starts at modelGroup and runs on past this object.
typedef struct {
    int scaleZ;
    int scalePad;
    int modelGroup;
    int flags;
    short uvScroll;
    short fadeLevel;
} BattleSpecialHiddenOneCardGrowingModel;
// GLOBAL: FF7 0x00857ae8
BattleSpecialHiddenOneCardGrowingModel g_BattleSpecialHiddenOneCardDrawDescriptor EXE_DATA;
unsigned char g_rawData_00857afc[4] = {0x20, 0x00, 0x00, 0x00};
unsigned char g_BattleSpecialHiddenOneCardResourceNames[84] =
    "CARD1.RSD\0\0\0"
    "DEJON_2.TIM\0"
    "DEJON_2.SPT\0"
    "DEJON_1.TIM\0"
    "DEJON_1.SPT\0"
    "DEJON_2.RSD\0"
    "heart22.TIM";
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

// clang-format off
// GLOBAL: FF7 0x00b49908
int g_BattleSpecialHiddenOneCardTargetActorIdx = 0;
unsigned char g_bssPad_00b4990c[4] = {0};
// GLOBAL: FF7 0x00b49910
VECTOR g_BattleSpecialHiddenOneCardTransformedOffsetVector = {0};
// GLOBAL: FF7 0x00b49920
BattleSpecialHeart2BonePos g_BattleSpecialHiddenOneCardActorBoneWorldPos = {0};
// GLOBAL: FF7 0x00b49928
VECTOR g_BattleSpecialHiddenOneCardTransformedForwardVector = {0};
// GLOBAL: FF7 0x00b49938
int g_BattleSpecialHiddenOneCardActorMask = 0;
// GLOBAL: FF7 0x00b4993c
int g_BattleSpecialHiddenOneCardParticleSizeMin = 0;
// GLOBAL: FF7 0x00b49940
int g_BattleSpecialHiddenOneCardParticleSizeMax = 0;
// GLOBAL: FF7 0x00b49944
int g_BattleSpecialHiddenOneCardCasterActor = 0;
// GLOBAL: FF7 0x00b49948
int g_BattleSpecialHiddenOneCardRadiusScaleFixed12 = 0;
unsigned char g_bssPad_00b4994c[4] = {0};
// GLOBAL: FF7 0x00b49950
unsigned char g_BattleSpecialHiddenOneCardPaletteRows[4] = {0};
// GLOBAL: FF7 0x00b49954
unsigned char g_BattleSpecialHiddenOneCardPaletteTint[4] = {0};
// GLOBAL: FF7 0x00b49958
unsigned char g_BattleSpecialHiddenOneCardPaletteCycle[4] = {0};
unsigned char g_bssPad_00b4995c[4] = {0};
unsigned char g_bssPad_00b49960[824] = {0};
unsigned char g_bssPad_00b49c98[120] = {0};
// GLOBAL: FF7 0x00b49d10
int g_BattleSpecialHiddenOneCardSpreadRadius = 0;
unsigned char g_bssPad_00b49d14[4] = {0};
// GLOBAL: FF7 0x00b49d18
short g_BattleSpecialHiddenOneCardPosition[4] = {0};
// GLOBAL: FF7 0x00b49d20
int g_BattleSpecialHiddenOneCardScale = 0;
// GLOBAL: FF7 0x00b49d24
struct GfxTableCursor *g_BattleSpecialHiddenOneCardLoadedRes = 0;
// GLOBAL: FF7 0x00b49d28
struct GfxRotationAngles2 g_BattleSpecialHiddenOneCardAngles = {0};
// clang-format on

// Loads the special/heart2 model table into g_BattleSpecialHiddenOneCardLoadedRes when the battle scene
// exists and the table is not loaded yet.
// FUNCTION: FF7 0x004f52d0
void __cdecl BattleFx_SpecialLoadResHiddenOneCard(void)
{
    GfxModelTableBank *stage;
    GfxResourceRequest requestSlot;
    int kind;
    char pathText[200];
    GfxResourceRequest *pRequest;
    int resourceTable;

    if (g_pBattle3dScene != 0 && g_BattleSpecialHiddenOneCardLoadedRes == 0) {
        kind = 5;
        resourceTable = (int)&g_BattleSpecialHiddenOneCardResourceDefs;
        stage = (GfxModelTableBank *)g_pBattle3dScene->modelTableBank;
        pRequest = &requestSlot;
        Gfx_InitResourceRequest(pRequest);
        (pRequest)->groupTag = 0;
        // STRING: FF7 0x00857b54
        (pRequest)->resourcePath = BattleFx_BuildResourcePath("special/heart2", pathText);
        Gfx_LoadModelTableIfAbsent(kind, resourceTable, pRequest, &g_BattleSpecialHiddenOneCardLoadedRes, stage);
    }
}

// Loads the heart resources, then begins the effect.
// FUNCTION: FF7 0x004f5360
void __cdecl BattleFx_SpecialEnterHiddenOneCard(int targetMask, int actorIdx)
{
    BattleFx_SpecialLoadResHiddenOneCard();
    BattleFx_SpecialBeginHiddenOneCard(targetMask, actorIdx);
}

// Allocates the draw-list-selection task, stores the target mask and the first targeted actor
// (the previous one is kept when the mask selects none), stores the caster and allocates
// BattleFx_SpecialHiddenOneCardSpawnTimeline.
// FUNCTION: FF7 0x004f537a
void __cdecl BattleFx_SpecialBeginHiddenOneCard(int targetMask, int actorIdx)
{
    int bitIdx;
    int selectedCount;

    g_BattleFxDrawListBufferTaskSlotPtr = (unsigned char *)BATTLE_NEW_TASK_SLOT(BattleFx_SelectDrawListBuffer);
    g_BattleSpecialHiddenOneCardActorMask = targetMask;
    bitIdx = 0;
    for (selectedCount = 0; bitIdx < 0xA; bitIdx++) {
        if ((targetMask & 1 << bitIdx) != 0) {
            selectedCount++;
            if (selectedCount == 1) {
                g_BattleSpecialHiddenOneCardTargetActorIdx = bitIdx;
            }
        }
    }
    g_BattleSpecialHiddenOneCardCasterActor = actorIdx;
    Battle_AllocateResourceSlot(BattleFx_SpecialHiddenOneCardSpawnTimeline);
}

// Retires the current slot, gets the selected actor's bone position into a local pair and
// copies it into the position of a new BattleFx_SpecialHiddenOneCardTimelineTask slot. Calls
// BattleFx_SpecialHiddenOneCardBuildFacingVectors, then allocates BattleFx_SpecialHiddenOneCardDelayedImpactTask
// with the same position; no pause guard appears.
// FUNCTION: FF7 0x004f540b
void __cdecl BattleFx_SpecialHiddenOneCardSpawnTimeline(void)
{
    struct {
        BattleTaskSlot *slot;
        BattleBonePosCopy pos;
    } frame; /* Stack frame layout: see FRAME UNION in lib/codegen.h. */

    frame.slot = BATTLE_CURRENT_TASK_SLOT;
    frame.slot->ownerSlot = BATTLE_TASK_FREE;
    Battle_GetBoneWorldPos(g_BattleSpecialHiddenOneCardTargetActorIdx,
                           g_BattleActorRecords[g_BattleSpecialHiddenOneCardTargetActorIdx].targetBone,
                           (short *)&frame.pos);
    frame.slot = BATTLE_NEW_TASK_SLOT(BattleFx_SpecialHiddenOneCardTimelineTask);
    *(BattleBonePosCopy *)frame.slot->data = frame.pos;
    BattleFx_SpecialHiddenOneCardBuildFacingVectors();
    frame.slot = BATTLE_NEW_TASK_SLOT(BattleFx_SpecialHiddenOneCardDelayedImpactTask);
    *(BattleBonePosCopy *)frame.slot->data = frame.pos;
}

// Runs an unpaused sequence that creates a positioned callback and positional sound at age 2, a
// vertically moving callback and centered sound at age 24, then at age 72 samples the target
// attachment and creates an axis-angle-oriented moving callback toward its X/Z position with
// positional sound. Uses the normalized distance square root divided by 12.
// Retires at age 90 before incrementing age.
// FUNCTION: FF7 0x004f54af
void __cdecl BattleFx_SpecialHiddenOneCardTimelineTask(void)
{
    struct {
        BattleFxSunCardSlot *slot;
        short matrix[16];
        BattleFxLimitOmnislashCylinderPair *current;
        int vector[3];
        unsigned char reserved0[8];
        int angle;
        int distance;
        unsigned char reserved1[8];
        int axis[3];
        unsigned char reserved2[4];
    } frame;

    frame.current = (BattleFxLimitOmnislashCylinderPair *)BATTLE_CURRENT_TASK_SLOT;
    if (g_BattleIsPaused != 0) {
        return;
    }
    if (frame.current->step == 2) {
        frame.slot = (BattleFxSunCardSlot *)BATTLE_NEW_TASK_SLOT(BattleFx_SpecialHiddenOneCardSpinningModelTask);
        *(Int64Pair *)&frame.slot->posX = g_BattleSpecialHiddenOneCardActorBoneWorldPos.pos;
        frame.distance = g_BattleActorRecords[g_BattleSpecialHiddenOneCardCasterActor].posY - g_BattleSpecialHiddenOneCardActorBoneWorldPos.posY;
        if (frame.distance < 0) {
            frame.distance *= -1;
        }
        frame.slot->distance = frame.distance;
        frame.slot->velocityY = 0xFED4;
        frame.slot->scale = 0x2000 /* 2.0 */;
        Battle_DispatchSfxOpcodeDirect(SOUND_SFX_PLAY_1, Battle_ComputeScreenPanFromPosition(&g_BattleSpecialHiddenOneCardActorBoneWorldPos), 0x1D5);
    }
    if (frame.current->step == 24) {
        frame.slot = (BattleFxSunCardSlot *)BATTLE_NEW_TASK_SLOT(BattleFx_SpecialHiddenOneCardOscillatingModelTask);
        frame.slot->posY = 0xFEF6;
        frame.slot->velocityY = 33;
        frame.slot->angle = 0;
        Battle_DispatchSfxOpcodeDirect(SOUND_SFX_PLAY_1, 0x40, 0x1D6);
    }
    if (frame.current->step == 72) {
        Battle_GetBoneWorldPos(g_BattleSpecialHiddenOneCardTargetActorIdx, g_BattleActorRecords[g_BattleSpecialHiddenOneCardTargetActorIdx].targetBone, &frame.current->posX);
        frame.vector[0] = frame.current->posX - g_BattleCameraPosition.cameraPosX;
        frame.vector[1] = 0;
        frame.vector[2] = frame.current->posZ - g_BattleCameraPosZ;
        frame.distance = NormalizeVectorFixed(&frame.vector[0], &frame.vector[0]);
        frame.distance = SqrtToInt(frame.distance) / 12;
        frame.angle = ComputeAngleBetweenVectors(&g_BattleSpecialHiddenOneCardForwardAxisFixed12, (VECTOR *)(&frame.vector[0]), (VECTOR *)(&frame.axis[0]));
        Gte_BuildAxisAngleMatrix(frame.angle, (PsxMatrix *)(&frame.matrix[0]), (VECTOR *)(&frame.axis[0]));
        TransformVectorToInt32((PsxMatrix *)(&frame.matrix[0]), &g_BattleSpecialHiddenOneCardForwardAxisFixed12, &frame.vector[0]);
        if (frame.axis[1] < 0) {
            frame.angle *= -1;
        }
        frame.slot = (BattleFxSunCardSlot *)BATTLE_NEW_TASK_SLOT(BattleFx_SpecialHiddenOneCardAcceleratingModelTask);
        frame.slot->posX = g_BattleCameraPosition.cameraPosX;
        frame.slot->posY = frame.current->posY;
        frame.slot->posZ = g_BattleCameraPosZ;
        frame.slot->offsetX = frame.distance * frame.vector[0] >> 12;
        frame.slot->velocityY = 0;
        frame.slot->offsetZ = frame.distance * frame.vector[2] >> 12;
        frame.slot->angle = frame.angle;
        frame.slot->scale = 0x2666;
        Battle_DispatchSfxOpcodeDirect(SOUND_SFX_PLAY_1, Battle_ComputeScreenPanFromPosition(&frame.current->posX), 0x1D7);
    }
    if (frame.current->step >= 90) {
        frame.current->ownerSlot = BATTLE_TASK_FREE;
    }
    (frame.current->step)++;
}

// Draws a uniformly scaled model from g_BattleSpecialHiddenOneCardLoadedRes using the stored actor
// heading, an age-driven axis rotation and a rotated vertical offset; the angle advances through
// age 8 then remains a quarter turn. Ages at least 18 retire before checking pause. From unpaused
// age 8 onward, adds vertical velocity to Y and increases that velocity by its sixth, then
// increments age.
// FUNCTION: FF7 0x004f5780
void __cdecl BattleFx_SpecialHiddenOneCardSpinningModelTask(void)
{
#pragma pack(push, 1)
    /* Locals by stack slot: see FRAME UNION in lib/codegen.h. */
    union {
        unsigned char storage[120];
        BattleFxDiamondCardSpinRecord *spinRecord;
        struct { unsigned char pad_to_4[0x4]; SVECTOR rotX; };
        struct { unsigned char pad_to_C[0xC]; SVECTOR offsetX; };
        struct { unsigned char pad_to_18[0x18]; int axisAngle; };
        struct { unsigned char pad_to_1C[0x1C]; PsxMatrix axisMatrix; };
        struct { unsigned char pad_to_3C[0x3C]; PsxMatrix modelMatrix; };
        struct { unsigned char pad_to_5C[0x5C]; SVECTOR actorRotX; };
        struct { unsigned char pad_to_64[0x64]; BattleFxModelDraw *modelDraw; };
        struct { unsigned char pad_to_68[0x68]; VECTOR scaleX; };
    } frame;
#pragma pack(pop)

    frame.spinRecord = (BattleFxDiamondCardSpinRecord *)BATTLE_CURRENT_TASK_SLOT;
    if (frame.spinRecord->step <= 8) {
        frame.axisAngle = frame.spinRecord->step << 7;
    } else {
        frame.axisAngle = 0x400 /* 90 deg */;
    }
    frame.actorRotX.vx = 0;
    frame.actorRotX.vy = g_BattleSpecialHiddenOneCardActorBoneWorldPos.heading;
    frame.actorRotX.vz = 0;
    RotMatrixXYZ(&frame.actorRotX, &frame.modelMatrix);
    Gte_BuildAxisAngleMatrix(-frame.axisAngle, &frame.axisMatrix, &g_BattleSpecialHiddenOneCardRightAxisFixed12);
    ConcatMatrixInPlace(&frame.modelMatrix, &frame.axisMatrix);
    frame.offsetX.vx = 0;
    frame.offsetX.vy = frame.spinRecord->offsetDistance;
    frame.offsetX.vz = 0;
    TransformVectorToInt16(&frame.axisMatrix, &frame.offsetX, &frame.offsetX.vx);
    frame.rotX.vx = 0;
    frame.rotX.vy = 0;
    frame.rotX.vz = 0x800 /* 180 deg */;
    RotMatrixXYZ(&frame.rotX, &frame.modelMatrix);
    ConcatMatrixInPlace(&frame.axisMatrix, &frame.modelMatrix);
    frame.modelMatrix.t[0] = frame.spinRecord->posX + frame.offsetX.vx;
    frame.modelMatrix.t[1] = frame.spinRecord->posY + frame.offsetX.vy;
    frame.modelMatrix.t[2] = frame.spinRecord->posZ + frame.offsetX.vz;
    frame.scaleX.vz = frame.spinRecord->scale;
    frame.scaleX.vy = frame.scaleX.vz;
    frame.scaleX.vx = frame.scaleX.vy;
    ScaleMatrix(&frame.modelMatrix, &frame.scaleX);
    MultiplyMatrix(&g_BattleCameraTransform, &frame.modelMatrix, &frame.modelMatrix);
    SetRotMatrix(&frame.modelMatrix);
    SetTransMatrix(&frame.modelMatrix);
    frame.modelDraw = (BattleFxModelDraw *)Gfx_GetPsxScratchpadPtr(0);
    frame.modelDraw->modelGroup = Gfx_ModelTableGetRenderObject(0, g_BattleSpecialHiddenOneCardLoadedRes);
    frame.modelDraw->flags = 0;
    frame.modelDraw->uvScroll = 0;
    frame.modelDraw->fadeLevel = 128;
    frame.modelDraw->stateFlags = 0x20;
    frame.modelDraw->texturePageBits = 0;
    g_BattleFxActiveDrawListPtr = BattleFx_SubmitModelDraw(frame.modelDraw, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleFxActiveDrawListPtr);
    if (frame.spinRecord->step >= 18) {
        frame.spinRecord->ownerSlot = BATTLE_TASK_FREE;
    }
    if (g_BattleIsPaused != 0) {
        return;
    }
    if (frame.spinRecord->step >= 8) {
        frame.spinRecord->posY += frame.spinRecord->velocityY;
        frame.spinRecord->velocityY += (short)(frame.spinRecord->velocityY / 6);
    }
    (frame.spinRecord->step)++;
}

// Draws model 0 of g_BattleSpecialHiddenOneCardLoadedRes at fixed X/Z and slot Y minus 40 with a quarter-turn X
// rotation and configurable Y rotation. Retires at age 48 before checking pause. Unpaused ages
// below 8 move Y with damped velocity clamped to at least 1; ages 8 through 39 set Y to a sine
// oscillation and rotate during ages 22 through 33; later ages move Y with velocity increased by a
// quarter.
// FUNCTION: FF7 0x004f59d5
void __cdecl BattleFx_SpecialHiddenOneCardOscillatingModelTask(void)
{
#pragma pack(push, 1)
    /* Locals by stack slot: see FRAME UNION in lib/codegen.h. */
    union {
        unsigned char storage[120];
        BattleFxOscillatingModel *oscRecord;
        struct { unsigned char pad_to_4[0x4]; SVECTOR tiltX; };
        struct { unsigned char pad_to_18[0x18]; int oscAngle; };
        struct { unsigned char pad_to_1C[0x1C]; PsxMatrix spinMatrix; };
        struct { unsigned char pad_to_3C[0x3C]; PsxMatrix modelMatrix; };
        struct { unsigned char pad_to_5C[0x5C]; SVECTOR spinRotX; };
        struct { unsigned char pad_to_64[0x64]; BattleFxModelDraw *modelDraw; };
    } frame;
#pragma pack(pop)

    frame.oscRecord = (BattleFxOscillatingModel *)BATTLE_CURRENT_TASK_SLOT;
    frame.tiltX.vx = 1024;
    frame.tiltX.vy = 0;
    frame.tiltX.vz = 0;
    RotMatrixXYZ(&frame.tiltX, &frame.modelMatrix);
    frame.modelMatrix.t[0] = 0;
    frame.modelMatrix.t[1] = frame.oscRecord->offset - 0x28;
    frame.modelMatrix.t[2] = 0x380;
    frame.spinRotX.vx = 0;
    frame.spinRotX.vy = frame.oscRecord->angle;
    frame.spinRotX.vz = 0;
    RotMatrixXYZ(&frame.spinRotX, &frame.spinMatrix);
    ConcatMatrixInPlace(&frame.spinMatrix, &frame.modelMatrix);
    SetRotMatrix(&frame.modelMatrix);
    SetTransMatrix(&frame.modelMatrix);
    frame.modelDraw = (BattleFxModelDraw *)Gfx_GetPsxScratchpadPtr(0);
    frame.modelDraw->modelGroup = Gfx_ModelTableGetRenderObject(0, g_BattleSpecialHiddenOneCardLoadedRes);
    frame.modelDraw->flags = 0;
    frame.modelDraw->uvScroll = 0;
    frame.modelDraw->fadeLevel = 128;
    frame.modelDraw->stateFlags = 0x20;
    frame.modelDraw->texturePageBits = 0;
    g_BattleFxActiveDrawListPtr = BattleFx_SubmitModelDraw(frame.modelDraw, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleFxActiveDrawListPtr);
    if (frame.oscRecord->phase >= 48) {
        frame.oscRecord->ownerSlot = BATTLE_TASK_FREE;
    }
    if (g_BattleIsPaused != 0) {
        return;
    }
    if (frame.oscRecord->phase < 8) {
        frame.oscRecord->offset += frame.oscRecord->velocity;
        frame.oscRecord->velocity -= (short)(frame.oscRecord->velocity >> 5);
        if (frame.oscRecord->velocity < 2) {
            frame.oscRecord->velocity = 1;
        }
    } else if (frame.oscRecord->phase < 40) {
        frame.oscAngle = frame.oscRecord->phase - 8 << 7;
        frame.oscRecord->offset = SinFixed(frame.oscAngle) * 0x18 >> 12;
        if (frame.oscRecord->phase >= 22 && frame.oscRecord->phase < 34) {
            frame.oscRecord->angle -= 0xAA;
        }
    } else {
        frame.oscRecord->offset += frame.oscRecord->velocity;
        frame.oscRecord->velocity += (short)(frame.oscRecord->velocity >> 2);
    }
    (frame.oscRecord->phase)++;
}

// Draws a uniformly scaled model 0 of g_BattleSpecialHiddenOneCardLoadedRes at the slot position with configured Y
// rotation and half-turn Z rotation, enabling flag 8 and reducing intensity by 16 per age from age
// 12. Retires at age 20 before checking pause. Unpaused age 10 triggers a target operation
// selected by screen pan above 64 and positional sound; unpaused calls advance X/Z and increase
// their velocities by a sixteenth before advancing age.
// FUNCTION: FF7 0x004f5c10
void __cdecl BattleFx_SpecialHiddenOneCardAcceleratingModelTask(void)
{
#pragma pack(push, 1)
    /* Locals by stack slot: see FRAME UNION in lib/codegen.h. */
    union {
        unsigned char storage[120];
        BattleFxSpecialAcceleratingSlot *accelRecord;
        struct { unsigned char pad_to_4[0x4]; SVECTOR rotX; };
        struct { unsigned char pad_to_18[0x18]; int screenPan; };
        struct { unsigned char pad_to_3C[0x3C]; PsxMatrix modelMatrix; };
        struct { unsigned char pad_to_64[0x64]; BattleFxModelDraw *modelDraw; };
        struct { unsigned char pad_to_68[0x68]; VECTOR scaleX; };
    } frame;
#pragma pack(pop)

    frame.accelRecord = (BattleFxSpecialAcceleratingSlot *)BATTLE_CURRENT_TASK_SLOT;
    frame.rotX.vx = 0;
    frame.rotX.vy = frame.accelRecord->angleY;
    frame.rotX.vz = 0x800 /* 180 deg */;
    RotMatrixXYZ(&frame.rotX, &frame.modelMatrix);
    frame.modelMatrix.t[0] = frame.accelRecord->posA;
    frame.modelMatrix.t[1] = frame.accelRecord->posY;
    frame.modelMatrix.t[2] = frame.accelRecord->posB;
    frame.scaleX.vz = frame.accelRecord->scale;
    frame.scaleX.vy = frame.scaleX.vz;
    frame.scaleX.vx = frame.scaleX.vy;
    ScaleMatrix(&frame.modelMatrix, &frame.scaleX);
    MultiplyMatrix(&g_BattleCameraTransform, &frame.modelMatrix, &frame.modelMatrix);
    SetRotMatrix(&frame.modelMatrix);
    SetTransMatrix(&frame.modelMatrix);
    frame.modelDraw = (BattleFxModelDraw *)Gfx_GetPsxScratchpadPtr(0);
    frame.modelDraw->modelGroup = Gfx_ModelTableGetRenderObject(0, g_BattleSpecialHiddenOneCardLoadedRes);
    frame.modelDraw->flags = 0;
    frame.modelDraw->uvScroll = 0;
    frame.modelDraw->fadeLevel = 128;
    frame.modelDraw->stateFlags = 0x20;
    frame.modelDraw->texturePageBits = 0;
    if (frame.accelRecord->timer >= 12) {
        frame.modelDraw->flags = 8;
        frame.modelDraw->fadeLevel = 128 - (frame.accelRecord->timer - 12 << 4);
    }
    g_BattleFxActiveDrawListPtr = BattleFx_SubmitModelDraw(frame.modelDraw, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleFxActiveDrawListPtr);
    if (frame.accelRecord->timer >= 20) {
        frame.accelRecord->ownerSlot = BATTLE_TASK_FREE;
    }
    if (g_BattleIsPaused != 0) {
        return;
    }
    if (frame.accelRecord->timer == 10) {
        frame.screenPan = Battle_ComputeScreenPanFromPosition(&frame.accelRecord->posA);
        if (frame.screenPan > 64) {
            BattleFx_HitMarkSpawnAtActorBone(g_BattleSpecialHiddenOneCardTargetActorIdx, 0x118);
        } else {
            BattleFx_HitMarkSpawnAtActorBone(g_BattleSpecialHiddenOneCardTargetActorIdx, 0x18);
        }
        Battle_DispatchSfxOpcodeDirect(SOUND_SFX_PLAY_1, frame.screenPan, 0x1D8);
    }
    frame.accelRecord->posA += frame.accelRecord->velocityA;
    frame.accelRecord->posB += frame.accelRecord->velocityB;
    frame.accelRecord->velocityA += (short)(frame.accelRecord->velocityA >> 4);
    frame.accelRecord->velocityB += (short)(frame.accelRecord->velocityB >> 4);
    (frame.accelRecord->timer)++;
}

// Gets the caster's alternate bone position into g_BattleSpecialHiddenOneCardActorBoneWorldPos, lowers Y by
// 224 and stores the caster's yaw as the heading. Builds a Y rotation from that heading and
// transforms g_BattleSpecialHiddenOneCardForwardAxisFixed12 and g_BattleSpecialHiddenOneCardRightAxisFixed12 into
// g_BattleSpecialHiddenOneCardTransformedForwardVector and g_BattleSpecialHiddenOneCardTransformedOffsetVector.
// FUNCTION: FF7 0x004f5e5c
void __cdecl BattleFx_SpecialHiddenOneCardBuildFacingVectors(void)
{
    struct {
        int matrix[8];
        short rot[4];
    } frame; /* Stack frame layout: see FRAME UNION in lib/codegen.h. */

    Battle_GetBoneWorldPos(g_BattleSpecialHiddenOneCardCasterActor,
                           g_BattleActorRecords[g_BattleSpecialHiddenOneCardCasterActor].altBone,
                           &g_BattleSpecialHiddenOneCardActorBoneWorldPos.posX);
    g_BattleSpecialHiddenOneCardActorBoneWorldPos.posY -= 224;
    g_BattleSpecialHiddenOneCardActorBoneWorldPos.heading = g_BattleActorRecords[g_BattleSpecialHiddenOneCardCasterActor].yaw;
    frame.rot[0] = 0;
    frame.rot[1] = g_BattleSpecialHiddenOneCardActorBoneWorldPos.heading;
    frame.rot[2] = 0;
    RotMatrixXYZ((void *)frame.rot, (void *)frame.matrix);
    TransformVectorToInt32((PsxMatrix *)frame.matrix, &g_BattleSpecialHiddenOneCardForwardAxisFixed12, &g_BattleSpecialHiddenOneCardTransformedForwardVector);
    TransformVectorToInt32((PsxMatrix *)frame.matrix, &g_BattleSpecialHiddenOneCardRightAxisFixed12, &g_BattleSpecialHiddenOneCardTransformedOffsetVector);
}

// Does nothing while paused. At frame 0x5A it takes the target actor's radius plus 0xE0, clamped to
// 0x76C, and derives the effect's scales from it: g_BattleSpecialHiddenOneCardRadiusScaleFixed12 =
// (radius << 12) / 0x230 in 12-bit fixed point, g_BattleSpecialHiddenOneCardSpreadRadius =
// radius * 0x1388 / 0x50F, and g_BattleSpecialHiddenOneCardScale, g_BattleSpecialHiddenOneCardParticleSizeMin and
// g_BattleSpecialHiddenOneCardParticleSizeMax as the fixed-point scale times 0x3000, 0x500 and 0x1200 over
// 0x2500. It then calls BattleFx_SpecialHiddenOneCardBeginGatherToCenter and retires the slot; the frame
// counter increments after this work.
// FUNCTION: FF7 0x004f5f09
void __cdecl BattleFx_SpecialHiddenOneCardDelayedImpactTask(void)
{
    BattleTaskSlot *task;
    int scaledRadius;

    task = BATTLE_CURRENT_TASK_SLOT;
    if (g_BattleIsPaused != 0) {
        return;
    }
    if (task->frameCounter == 90) {
        scaledRadius = g_BattleActorRecords[g_BattleSpecialHiddenOneCardTargetActorIdx].radius + 224;
        if (scaledRadius > 1900) {
            scaledRadius = 1900;
        }
        g_BattleSpecialHiddenOneCardRadiusScaleFixed12 = (scaledRadius << 12) / 560;
        g_BattleSpecialHiddenOneCardSpreadRadius = scaledRadius * 5000 / 1295;
        g_BattleSpecialHiddenOneCardScale = g_BattleSpecialHiddenOneCardRadiusScaleFixed12 * 0x3000 / 9472;
        g_BattleSpecialHiddenOneCardParticleSizeMin = g_BattleSpecialHiddenOneCardRadiusScaleFixed12 * 1280 / 9472;
        g_BattleSpecialHiddenOneCardParticleSizeMax = g_BattleSpecialHiddenOneCardRadiusScaleFixed12 * 4608 / 9472;
        BattleFx_SpecialHiddenOneCardBeginGatherToCenter(g_BattleSpecialHiddenOneCardTargetActorIdx, g_BattleSpecialHiddenOneCardCasterActor);
        task->ownerSlot = BATTLE_TASK_FREE;
    }
    (task->frameCounter)++;
}

// Computes the centroid of the actors in g_BattleSpecialHiddenOneCardActorMask into
// g_BattleSpecialHiddenOneCardPosition. It then builds 14 rotated palettes, 64 bytes each, from the source
// palette of sprite entry 2's texture: colour r of the 14 after the first two words goes into slot
// (row + r) % 14 of every row's cycle (g_BattleSpecialHiddenOneCardPaletteCycle), the palette's second word
// into every row's tint and zero into its first word (g_BattleSpecialHiddenOneCardPaletteRows). It then
// allocates BattleFx_SpecialHiddenOneCardGatherToCenterTask and plays sfx 0x4F panned to the masked actors.
// FUNCTION: FF7 0x004f6012
void __cdecl BattleFx_SpecialHiddenOneCardBeginGatherToCenter(int targetActorIdx, int actorIdx)
{
    int *list;
    GfxRenderObject *resultEntry;
    int column;
    int rowIdx;
    int current;
    int shared;

    Battle_GetActorMaskCentroid(g_BattleSpecialHiddenOneCardActorMask, &g_BattleSpecialHiddenOneCardPosition[0]);
    resultEntry = (GfxRenderObject *)Gfx_ModelTableGetSpriteObject(2, g_BattleSpecialHiddenOneCardLoadedRes);
    list = (int *)((GfxPaletteRecord *)((GfxTextureSurface *)((GfxTexturedHundredRecord *)resultEntry->hundredIndex)->uploaded)->palette)->srcEntries;
    shared = list[1];
    list += 2;
    for (rowIdx = 0; rowIdx < 14; rowIdx++) {
        current = *list;
        list++;
        *(int *)((rowIdx << 6) + (char *)&g_BattleSpecialHiddenOneCardPaletteRows) = 0;
        *(int *)((rowIdx << 6) + (char *)&g_BattleSpecialHiddenOneCardPaletteTint) = shared;
        for (column = 0; column < 14; column++) {
            ((int *)((column << 6) + (char *)&g_BattleSpecialHiddenOneCardPaletteCycle))[(column + rowIdx) % 14] = current;
        }
    }
    Battle_AllocateResourceSlot(BattleFx_SpecialHiddenOneCardGatherToCenterTask);
    Battle_DispatchSfxOpcodeDirect(SOUND_SFX_PLAY_1, Battle_ComputePanForEntity(g_BattleSpecialHiddenOneCardActorMask), 0x4F);
}

// Runs an unpaused effect sequence: age 0 creates the central callback, ages 0 through 29 emit
// three randomly positioned particles per call with velocities toward the center over 32 steps,
// and age 2 creates a ground callback. At age 20, selected actors with the second mask bit set
// receive moving callbacks directed to the center over 30 steps; selected actors without that bit
// receive typed records immediately. Retires only at exactly age 30, then increments age.
// FUNCTION: FF7 0x004f6117
void __cdecl BattleFx_SpecialHiddenOneCardGatherToCenterTask(void)
{
    int stackWords; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    BattleTaskSlot *task;
    BattleFxHiddenOneCardGatherParticle *pSpawn;
    int particleIdx;

    task = BATTLE_CURRENT_TASK_SLOT;
    if (g_BattleIsPaused != 0) {
        return;
    }
    if (task->frameCounter == 0) {
        pSpawn = (BattleFxHiddenOneCardGatherParticle *)BATTLE_NEW_TASK_SLOT(BattleFx_SpecialHiddenOneCardScalingSpritePairTask);
        pSpawn->pos = *(Int64Pair *)&g_BattleSpecialHiddenOneCardPosition;
    }
    if (task->frameCounter >= 0 && task->frameCounter < 30) {
        for (particleIdx = 0; particleIdx < 3; particleIdx++) {
            pSpawn = (BattleFxHiddenOneCardGatherParticle *)BATTLE_NEW_TASK_SLOT(BattleFx_SpecialHiddenOneCardParticleBillboardTask);
            pSpawn->posX = g_BattleSpecialHiddenOneCardPosition[0] + rand() % (g_BattleSpecialHiddenOneCardSpreadRadius << 1) - g_BattleSpecialHiddenOneCardSpreadRadius;
            pSpawn->posY = -rand() % g_BattleSpecialHiddenOneCardSpreadRadius;
            pSpawn->posZ = g_BattleSpecialHiddenOneCardPosition[2] + rand() % (g_BattleSpecialHiddenOneCardSpreadRadius << 1) - g_BattleSpecialHiddenOneCardSpreadRadius;
            pSpawn->velocityX = (g_BattleSpecialHiddenOneCardPosition[0] - pSpawn->posX) / 32;
            pSpawn->velocityY = -pSpawn->posY / 32;
            pSpawn->velocityZ = (g_BattleSpecialHiddenOneCardPosition[2] - pSpawn->posZ) / 32;
            pSpawn->scale = g_BattleSpecialHiddenOneCardParticleSizeMin + rand() % (g_BattleSpecialHiddenOneCardParticleSizeMax - g_BattleSpecialHiddenOneCardParticleSizeMin);
        }
    }
    if (task->frameCounter == 2) {
        pSpawn = (BattleFxHiddenOneCardGatherParticle *)BATTLE_NEW_TASK_SLOT(BattleFx_SpecialHiddenOneCardGrowingModelTask);
        pSpawn->pos = *(Int64Pair *)&g_BattleSpecialHiddenOneCardPosition;
        pSpawn->posY = 0;
    }
    if (task->frameCounter == 20) {
        for (particleIdx = 0; particleIdx < 10; particleIdx++) {
            if ((g_BattleSpecialHiddenOneCardActorMask & 1 << particleIdx) != 0) {
                if ((g_BattleTimelineTargetMask & 1 << particleIdx) != 0) {
                    pSpawn = (BattleFxHiddenOneCardGatherParticle *)BATTLE_NEW_TASK_SLOT(BattleFx_SpecialHiddenOneCardPullActorToCenterTask);
                    pSpawn->pos = *(Int64Pair *)&g_BattleActorRecords[particleIdx].posX;
                    pSpawn->scale = g_BattleActorRecords[particleIdx].scale;
                    pSpawn->actorIndex = particleIdx;
                    pSpawn->velocityX = (g_BattleSpecialHiddenOneCardPosition[0] - pSpawn->posX) / 30;
                    pSpawn->velocityY = (g_BattleSpecialHiddenOneCardPosition[1] - pSpawn->posY) / 30;
                    pSpawn->velocityZ = (g_BattleSpecialHiddenOneCardPosition[2] - pSpawn->posZ) / 30;
                } else {
                    Battle_PostActorHitOrHurtMessage(particleIdx);
                }
            }
        }
    }
    if (task->frameCounter == 30) {
        task->ownerSlot = BATTLE_TASK_FREE;
    }
    (task->frameCounter)++;
}

// Draws sprite entries 2 and 1 through the layer matrix g_BattleSpecialHiddenOneCardVertexCoords, whose
// scale grows during ages 0 through 19, holds through age 59 and shrinks through age 69; ages at
// least 70 retire and return before drawing. Each call also uploads palette row age % 14 to sprite
// entry 2's texture, even while paused; only the age advance is paused. MultiplyMatrix writes a whole
// matrix through the one-int local matrix, as the original does.
// FUNCTION: FF7 0x004f6450
void __cdecl BattleFx_SpecialHiddenOneCardScalingSpritePairTask(void)
{
    int scale;
    int age;
    BattleFxRemoveLayerSprite *task;
    int matrix[8];

    task = (BattleFxRemoveLayerSprite *)BATTLE_CURRENT_TASK_SLOT;
    age = task->layerIndex;
    if (age < 20) {
        scale = g_BattleSpecialHiddenOneCardRadiusScaleFixed12 * age / 20;
    } else {
        age -= 20;
        if (age < 40) {
            scale = g_BattleSpecialHiddenOneCardRadiusScaleFixed12;
        } else {
            age -= 40;
            if (age < 10) {
                scale = g_BattleSpecialHiddenOneCardRadiusScaleFixed12 + (0 - g_BattleSpecialHiddenOneCardRadiusScaleFixed12) * age / 10;
            } else {
                task->ownerSlot = BATTLE_TASK_FREE;
                return;
            }
        }
    }
    g_BattleSpecialHiddenOneCardVertexCoords.matrix.m[2][1] = scale;
    g_BattleSpecialHiddenOneCardVertexCoords.matrix.m[0][0] = g_BattleSpecialHiddenOneCardVertexCoords.matrix.m[2][1];
    g_BattleSpecialHiddenOneCardVertexCoords.matrix.m[1][2] = -scale;
    g_BattleSpecialHiddenOneCardVertexCoords.matrix.t[0] = task->posX;
    g_BattleSpecialHiddenOneCardVertexCoords.matrix.t[1] = 0;
    g_BattleSpecialHiddenOneCardVertexCoords.matrix.t[2] = task->posZ;
    MultiplyMatrix(&g_BattleCameraTransform, &g_BattleSpecialHiddenOneCardVertexCoords.matrix, matrix);
    SetRotMatrix(matrix);
    SetTransMatrix(matrix);
    g_BattleSpecialHiddenOneCardSpriteConfig1.layer1.spriteGroup = (BattleFxSpriteGroup *)Gfx_ModelTableGetLoadedRecord(1, g_BattleSpecialHiddenOneCardLoadedRes);
    g_BattleSpecialHiddenOneCardSpriteConfig1.layer1.drawObj = Gfx_ModelTableGetSpriteObject(1, g_BattleSpecialHiddenOneCardLoadedRes);
    g_BattleSpecialHiddenOneCardSpriteConfig1.layer2SpriteGroup = Gfx_ModelTableGetLoadedRecord(2, g_BattleSpecialHiddenOneCardLoadedRes);
    g_BattleSpecialHiddenOneCardSpriteConfig1.layer2DrawObj = Gfx_ModelTableGetSpriteObject(2, g_BattleSpecialHiddenOneCardLoadedRes);
    g_BattleFxActiveDrawListPtr = BattleFx_SubmitSpriteDraw(&g_BattleSpecialHiddenOneCardSpriteConfig1.layer2SpriteGroup, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleFxActiveDrawListPtr);
    g_BattleFxActiveDrawListPtr = BattleFx_SubmitSpriteDraw(&g_BattleSpecialHiddenOneCardSpriteConfig1.layer1, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleFxActiveDrawListPtr);
    Gfx_UploadRenderObjectPalette(0, 16, (task->layerIndex % 14 << 6) + (int)&g_BattleSpecialHiddenOneCardPaletteRows, 0, g_BattleSpecialHiddenOneCardSpriteConfig1.layer2DrawObj);
    if (g_BattleIsPaused == 0) {
        (task->layerIndex)++;
    }
}

// Draws a billboard quad with color rising over the first two ages then held at 128 through age
// 31, offsetting Y by an age-dependent sine times 1000. Ages at least 32 retire and return before
// drawing even while paused. Unpaused calls increment age and move XYZ by stored velocities; size
// comes from the slot.
// FUNCTION: FF7 0x004f6649
void __cdecl BattleFx_SpecialHiddenOneCardParticleBillboardTask(void)
{
#pragma pack(push, 1)
    /* Locals by stack slot: see FRAME UNION in lib/codegen.h. */
    union {
        unsigned char storage[16];
        BattleFxRemoveArcRecord *particleRecord;
        struct { unsigned char pad_to_4[0x4]; SVECTOR posX; };
        struct { unsigned char pad_to_C[0xC]; int age; };
    } frame;
#pragma pack(pop)

    frame.particleRecord = (BattleFxRemoveArcRecord *)BATTLE_CURRENT_TASK_SLOT;
    frame.age = frame.particleRecord->step;
    if (frame.age < 2) {
        g_BattleSpecialHiddenOneCardSpriteRequest.colorB = (frame.age << 7) / 2;
        g_BattleSpecialHiddenOneCardSpriteRequest.colorG = g_BattleSpecialHiddenOneCardSpriteRequest.colorB;
        g_BattleSpecialHiddenOneCardSpriteRequest.colorR = g_BattleSpecialHiddenOneCardSpriteRequest.colorG;
    } else {
        frame.age -= 2;
        if (frame.age < 30) {
            g_BattleSpecialHiddenOneCardSpriteRequest.colorB = 0x80;
            g_BattleSpecialHiddenOneCardSpriteRequest.colorG = g_BattleSpecialHiddenOneCardSpriteRequest.colorB;
            g_BattleSpecialHiddenOneCardSpriteRequest.colorR = g_BattleSpecialHiddenOneCardSpriteRequest.colorG;
        } else {
            frame.particleRecord->ownerSlot = BATTLE_TASK_FREE;
            return;
        }
    }
    frame.posX.vx = frame.particleRecord->posX;
    frame.posX.vy = frame.particleRecord->posY - (SinFixed((frame.particleRecord->step << 11) / 32) * 0x3E8 >> 12);
    frame.posX.vz = frame.particleRecord->posZ;
    g_BattleSpecialHiddenOneCardSpriteRequest.quadState = Gfx_ModelTableGetSpriteObject(4, g_BattleSpecialHiddenOneCardLoadedRes);
    BattleFx_InstallBillboardMatrix(&frame.posX, (short)frame.particleRecord->angle, 0);
    g_BattleFxActiveDrawListPtr = BattleFx_SubmitSpriteQuadDraw((BattleFxSpriteQuadRequest *)&g_BattleSpecialHiddenOneCardParticleQuad, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleFxActiveDrawListPtr);
    if (g_BattleIsPaused == 0) {
        (frame.particleRecord->step)++;
        frame.particleRecord->posX += frame.particleRecord->velocityX;
        frame.particleRecord->posY += frame.particleRecord->velocityY;
        frame.particleRecord->posZ += frame.particleRecord->velocityZ;
    }
}

// Draws resource model 3 at ground Y with age-driven rotation and horizontal scale growing through
// age 19, holding through age 59, and intensity fading over ages 50 through 59. Ages at least 60
// retire and return before drawing, even while paused. Only age advancement is paused; shared
// rotation state and matrices still update.
// FUNCTION: FF7 0x004f67ce
void __cdecl BattleFx_SpecialHiddenOneCardGrowingModelTask(void)
{
#pragma pack(push, 1)
    /* Locals by stack slot: see FRAME UNION in lib/codegen.h. */
    union {
        unsigned char storage[72];
        PsxMatrix rotMatrix;
        struct { unsigned char pad_to_20[0x20]; BattleFreezeGrowthRecord *growRecord; };
        struct { unsigned char pad_to_24[0x24]; PsxMatrix drawMatrix; };
        struct { unsigned char pad_to_44[0x44]; int age; };
    } frame;
#pragma pack(pop)

    frame.growRecord = (BattleFreezeGrowthRecord *)BATTLE_CURRENT_TASK_SLOT;
    frame.age = frame.growRecord->frameIndex;
    if (frame.age < 20) {
        g_BattleSpecialHiddenOneCardDrawDescriptor.scaleZ = g_BattleSpecialHiddenOneCardScale * frame.age / 20;
        g_BattleSpecialHiddenOneCardScaleFixed12 = g_BattleSpecialHiddenOneCardDrawDescriptor.scaleZ;
        g_BattleSpecialHiddenOneCardDrawDescriptor.fadeLevel = 128;
    } else {
        frame.age -= 20;
        if (frame.age < 30) {
            g_BattleSpecialHiddenOneCardDrawDescriptor.scaleZ = g_BattleSpecialHiddenOneCardScale;
            g_BattleSpecialHiddenOneCardScaleFixed12 = g_BattleSpecialHiddenOneCardDrawDescriptor.scaleZ;
            g_BattleSpecialHiddenOneCardDrawDescriptor.fadeLevel = 128;
        } else {
            frame.age -= 30;
            if (frame.age < 10) {
                g_BattleSpecialHiddenOneCardDrawDescriptor.scaleZ = g_BattleSpecialHiddenOneCardScale;
                g_BattleSpecialHiddenOneCardScaleFixed12 = g_BattleSpecialHiddenOneCardDrawDescriptor.scaleZ;
                g_BattleSpecialHiddenOneCardDrawDescriptor.fadeLevel = frame.age * -128 / 10 + 128;
            } else {
                frame.growRecord->ownerSlot = BATTLE_TASK_FREE;
                return;
            }
        }
    }
    g_BattleSpecialHiddenOneCardAngles.angleY = frame.growRecord->frameIndex << 5;
    RotMatrix((SVECTOR *)&g_BattleSpecialHiddenOneCardAngles, &frame.rotMatrix);
    ScaleMatrix(&frame.rotMatrix, &g_BattleSpecialHiddenOneCardScaleFixed12);
    frame.rotMatrix.t[0] = frame.growRecord->posX;
    frame.rotMatrix.t[1] = 0;
    frame.rotMatrix.t[2] = frame.growRecord->posZ;
    MultiplyMatrix(&g_BattleCameraTransform, &frame.rotMatrix, &frame.drawMatrix);
    SetRotMatrix(&frame.drawMatrix);
    SetTransMatrix(&frame.drawMatrix);
    g_BattleSpecialHiddenOneCardDrawDescriptor.modelGroup = Gfx_ModelTableGetRenderObject(3, g_BattleSpecialHiddenOneCardLoadedRes);
    g_BattleFxActiveDrawListPtr = BattleFx_SubmitModelDraw((BattleFxModelDraw *)&g_BattleSpecialHiddenOneCardDrawDescriptor.modelGroup, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleFxActiveDrawListPtr);
    if (g_BattleIsPaused == 0) {
        (frame.growRecord->frameIndex)++;
    }
}

// When unpaused below step thirty, linearly moves the actor's scale from the saved start value
// toward zero, integrates the actor's position by the slot velocity and advances the step. At
// thirty or above restores the actor's saved position and scale, calls
// Battle_RestoreActorAfterEffect, retires and returns before motion or step increment.
// FUNCTION: FF7 0x004f697d
void __cdecl BattleFx_SpecialHiddenOneCardPullActorToCenterTask(void)
{
    int stepIdx;
    int stackWords; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    BattleFxRemovePullState *task;

    task = (BattleFxRemovePullState *)BATTLE_CURRENT_TASK_SLOT;
    if (g_BattleIsPaused != 0) {
        return;
    }
    stepIdx = task->step;
    if (stepIdx < 30) {
        g_BattleActorRecords[task->slotIndex].scale = task->startValue + (0 - task->startValue) * stepIdx / 30;
    } else {
        *(Int64Pair *)&g_BattleActorRecords[task->slotIndex].posX = task->position;
        g_BattleActorRecords[task->slotIndex].scale = task->startValue;
        Battle_RestoreActorAfterEffect((char)task->slotIndex);
        task->ownerSlot = BATTLE_TASK_FREE;
        return;
    }
    g_BattleActorRecords[task->slotIndex].posX += task->velocityX;
    g_BattleActorRecords[task->slotIndex].posY += task->velocityY;
    g_BattleActorRecords[task->slotIndex].posZ += task->velocityZ;
    (task->step)++;
}
} /* extern "C" */
