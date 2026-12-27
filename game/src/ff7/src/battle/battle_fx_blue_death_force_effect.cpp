// src/ff7/src/battle/battle_fx_blue_death_force_effect.cpp
// Enemy Skill [7]: Death Force (Japanese: デスフォース, dev tag: "blue/dethfo" / Dethfo)
// Original: unknown (no retail __FILE__ path names this TU)
// Contents: The Death Force blue magic effect: a spinning spark model and sprite around the target,
//   and wave strips drawn from a sine lookup table.

/* C++ TU (retail .cpp); extern "C" keeps C symbol linkage. */
#include "lib/enums/sound.h"
#include "ff7/api/battle.h"
#include "ff7/battle_tasks.h"
#include "lib/api/graphics.h"
#include "ff7/api/menu.h"
#include "ff7/types/battle.h"
#include "ff7/types/battle_fx.h"
#include "lib/types/graphics.h"
#include "lib/codegen.h"
#include "ff7/camera_script.h"
#include <string.h>
#include <stdlib.h>
#include "ff7/enums/main.h"

struct GfxPsxSpriteQuadState;
struct BattleFxModelDraw;
extern "C" {

// The second half-wave table of the sine lookup lies inside g_BattleMagicFire3MultiPsxMeshBlob, at +0x508.
#define g_BattleSineQuarterTable ((short *)((char *)&g_BattleMagicFire3MultiPsxMeshBlob + 0x508))
// clang-format off
extern short g_BattleBlueDethfoSineTable[];
// clang-format on
#pragma intrinsic(memset)
#pragma intrinsic(memcpy)


// clang-format off

// GLOBAL: FF7 0x008aa550
unsigned int g_BattleBlueDeathForceResourceDefs[10] EXE_DATA = {0, (unsigned int)"DETHFO_1.TIM", 0x00000000, 0x00000000, 0x00000000, 0, (unsigned int)"LIGHT1.RSD", 0x00000000, 0x00000000, 0x00000000};
// 1024 entries: BattleFx_LookupSineFromQuarterTable bounds its index below 1024.
// GLOBAL: FF7 0x008aa578
extern "C" {
short g_BattleBlueDethfoSineTable[1024] EXE_DATA;
}
// GLOBAL: FF7 0x008aad78
extern "C" { unsigned char g_rawData_008aad78[8] EXE_DATA; }
// GLOBAL: FF7 0x008aad80
struct BattleSpriteQuadRequest g_BattleBlueDeathForceSpriteQuad EXE_DATA;
// clang-format on




// clang-format off
// GLOBAL: FF7 0x00ba4a50
int g_BattleBlueDeathForceTargetIndex = 0;
// GLOBAL: FF7 0x00ba4a54
struct GfxTableCursor *g_BattleBlueDeathForceModelTable = 0;
// clang-format on

/* Loads Death Force blue magic resources. */
// FUNCTION: FF7 0x0056f2b0
void __cdecl BattleFx_BlueLoadResDeathForce(void)
{
    GfxModelTableBank *stage;
    GfxResourceRequest reqBuffer;
    int kind;
    char pathCopyBuf[200];
    GfxResourceRequest *pRequest;
    int resultDefArr;

    if (g_pBattle3dScene != 0 && g_BattleBlueDeathForceModelTable == 0) {
        kind = 2;
        resultDefArr = (int)&g_BattleBlueDeathForceResourceDefs;
        stage = (GfxModelTableBank *)(g_pBattle3dScene->modelTableBank);
        pRequest = &reqBuffer;
        Gfx_InitResourceRequest(pRequest);
        pRequest->groupTag = 0;
        // STRING: FF7 0x008aadb0
        pRequest->resourcePath = BattleFx_BuildResourcePath("blue/dethfo", pathCopyBuf);
        Gfx_LoadModelTableIfAbsent(kind, resultDefArr, pRequest, &g_BattleBlueDeathForceModelTable, stage);
    }
}

/* Entry point for Death Force blue magic effect. */
// FUNCTION: FF7 0x0056f340
void __cdecl BattleFx_BlueEnterDeathForce(int targetMask, int userData)
{
    BattleFx_BlueLoadResDeathForce();
    /* Retail caller passes 2 arg(s) to 1-parameter `BattleFx_BlueBeginDeathForce` (__cdecl stack cleanup matches retail). */
    ((void(__cdecl *)(int, int))BattleFx_BlueBeginDeathForce)(targetMask, userData);
}

/* Initializes timeline and setup tasks for Death Force. */
// FUNCTION: FF7 0x0056f35a
void __cdecl BattleFx_BlueBeginDeathForce(int targetMask)
{
    int idx, count;

    g_BattleFxDrawListBufferTaskSlotPtr = (unsigned char *)BATTLE_NEW_TASK_SLOT(BattleFx_SelectDrawListBuffer);
    idx = 0;
    for (count = 0; idx < 10; idx++) {
        if ((targetMask & 1 << idx) != 0) {
            count++;
            if (count == 1) {
                g_BattleBlueDeathForceTargetIndex = idx;
            }
        }
    }
    Battle_AllocateResourceSlot(BattleFx_BlueDeathForceSetupTask);
    Battle_DispatchSfxOpcodeDirect(SOUND_SFX_PLAY_1, Battle_ComputePanForEntity(targetMask), 0x169);
}

/* Sets up target position and spawns rotating spark and timeline tasks. */
// FUNCTION: FF7 0x0056f3f6
void __cdecl BattleFx_BlueDeathForceSetupTask(void)
{
    int rad;
    BattleFxDeathForceTask *task;

    task = (BattleFxDeathForceTask *)BATTLE_CURRENT_TASK_SLOT;
    task->ownerSlot = BATTLE_TASK_FREE;
    task = (BattleFxDeathForceTask *)BATTLE_NEW_TASK_SLOT(BattleFx_BlueDeathForceTimelineTask);
    Battle_GetBoneWorldPos(g_BattleBlueDeathForceTargetIndex, g_BattleActorRecords[g_BattleBlueDeathForceTargetIndex].targetBone, &task->posX);
    rad = g_BattleActorRecords[g_BattleBlueDeathForceTargetIndex].radius + 0x180;
    if (rad > 1900) {
        rad = 0x76C;
    }
    task->radius = rad;
}

/* Updates timeline and spawns wave strip tasks for Death Force. */
// FUNCTION: FF7 0x0056f496
void __cdecl BattleFx_BlueDeathForceTimelineTask(void)
{
    unsigned short frameFadeLevel;
    int sineValue, width, angle, opacity;
    BattleFxDeathForceTask *task;
    BattleFxDeathForceTask *pNewTask;

    task = (BattleFxDeathForceTask *)BATTLE_CURRENT_TASK_SLOT;
    width = 32;
    angle = task->frame << 7;
    if (task->frame <= 20) {
        sineValue = CosFixed(task->frame * 51);
        sineValue = sineValue << 7 >> 12;
    } else if (task->frame >= 50) {
        sineValue = SinFixed((task->frame - 0x32) * 51);
        sineValue = sineValue << 8 >> 12;
    } else {
        sineValue = 0;
    }
    if (task->frame < 16) {
        opacity = task->frame << 3;
    } else if (task->frame >= 58) {
        opacity = 0x80 - (task->frame - 0x3A) * 10;
    } else {
        opacity = 0x80;
    }
    if (task->frame == 21) {
        pNewTask = (BattleFxDeathForceTask *)BATTLE_NEW_TASK_SLOT(BattleFx_BlueDeathForceSpinModelSparksTask);
        *(Int64Pair *)&pNewTask->posX = *(Int64Pair *)&task->posX;
        pNewTask->angle = 0;
        pNewTask->angleSpeed = 0x84;
        pNewTask->tilt = 0;
        pNewTask->tiltSpeed = 48;
        pNewTask->turn = 0;
        pNewTask->turnSpeed = -82;
        pNewTask->modelScale = (task->radius << 12) / 800;
        pNewTask->sparkRadius = task->radius;
    }
    BattleFx_BlueDeathForceDrawWaveStrips(sineValue, width, angle, opacity);
    if (task->frame < 12) {
        g_BattleFxTimelineState.channel2 = 0;
        g_BattleFxTimelineState.channel1 = g_BattleFxTimelineState.channel2;
        g_BattleFxTimelineState.red = g_BattleFxTimelineState.channel1;
        frameFadeLevel = task->frame << 8;
    } else if (task->frame >= 62) {
        frameFadeLevel = 3072 - (task->frame - 62) * 384;
    } else {
        frameFadeLevel = 3072;
    }
    if (task->frame >= 70) {
        frameFadeLevel = 0;
        task->ownerSlot = BATTLE_TASK_FREE;
    }
    g_BattleFxTimelineState.startValue = frameFadeLevel;
    if (g_BattleIsPaused != 0) {
        return;
    }
    if (task->frame == 55) {
        Battle_PostActorHitOrHurtMessage(g_BattleBlueDeathForceTargetIndex);
    }
    (task->frame)++;
}

/* Animates spinning sparks model around target for Death Force. */
// FUNCTION: FF7 0x0056f6f0
void __cdecl BattleFx_BlueDeathForceSpinModelSparksTask(void)
{
#pragma pack(push, 1)
    /* Locals by stack slot: see FRAME UNION in lib/codegen.h. */
    union {
        unsigned char storage[84];
        SVECTOR angle;
        struct { unsigned char pad_to_8[0x8]; BattleFxDeathForceTask *slot; };
        struct { unsigned char pad_to_C[0xC]; BattleFxDeathForceTask *spriteSlot; };
        struct { unsigned char pad_to_10[0x10]; int scaleRange; };
        struct { unsigned char pad_to_14[0x14]; int scale; };
        struct { unsigned char pad_to_18[0x18]; int magnitudeScale; };
        struct { unsigned char pad_to_1C[0x1C]; int spriteIndex; };
        struct { unsigned char pad_to_20[0x20]; PsxMatrix rotMatrix; };
        struct { unsigned char pad_to_40[0x40]; BattleFxModelDraw *modelDraw; };
        struct { unsigned char pad_to_44[0x44]; VECTOR scaleX; };
    } frame;
#pragma pack(pop)

    frame.slot = (BattleFxDeathForceTask *)BATTLE_CURRENT_TASK_SLOT;
    frame.angle.vx = frame.slot->angle;
    frame.angle.vy = frame.slot->tilt;
    frame.angle.vz = frame.slot->turn;
    RotMatrixXYZ(&frame.angle, &frame.rotMatrix);
    frame.rotMatrix.t[0] = frame.slot->posX;
    frame.rotMatrix.t[1] = frame.slot->posY;
    frame.rotMatrix.t[2] = frame.slot->posZ;
    frame.scaleX.vz = frame.slot->modelScale;
    frame.scaleX.vy = frame.scaleX.vz;
    frame.scaleX.vx = frame.scaleX.vy;
    ScaleMatrix(&frame.rotMatrix, &frame.scaleX);
    MultiplyMatrix(&g_BattleCameraTransform, &frame.rotMatrix, &frame.rotMatrix);
    SetRotMatrix(&frame.rotMatrix);
    SetTransMatrix(&frame.rotMatrix);
    frame.modelDraw = (BattleFxModelDraw *)Gfx_GetPsxScratchpadPtr(0);
    frame.modelDraw->modelGroup = Gfx_ModelTableGetRenderObject(1, g_BattleBlueDeathForceModelTable);
    frame.modelDraw->flags = 0x88;
    frame.modelDraw->uvScroll = 0;
    frame.modelDraw->fadeLevel = 0;
    frame.modelDraw->stateFlags = 0;
    frame.modelDraw->texturePageBits = 0;
    if (frame.slot->frame < 8) {
        frame.modelDraw->fadeLevel = 4096 - (frame.slot->frame << 9);
    } else if (frame.slot->frame >= 16) {
        frame.modelDraw->fadeLevel = frame.slot->frame - 16 << 9;
    }
    SetDrawColorRGB(0, 0, 0);
    g_BattleFxActiveDrawListPtr = (int)BattleFx_SubmitModelDraw(frame.modelDraw, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleFxActiveDrawListPtr);
    if (frame.slot->frame >= 24) {
        frame.slot->ownerSlot = BATTLE_TASK_FREE;
    }
    if (g_BattleIsPaused != 0) {
        return;
    }
    if (frame.slot->frame < 20) {
        frame.magnitudeScale = (frame.slot->sparkRadius << 12) / 350;
        frame.scale = frame.slot->sparkRadius;
        frame.scaleRange = frame.scale << 1;
        for (frame.spriteIndex = 0; frame.spriteIndex < 4; frame.spriteIndex++) {
            frame.spriteSlot = (BattleFxDeathForceTask *)BATTLE_NEW_TASK_SLOT(BattleFx_BlueDeathForceAnimatedSpriteTask);
            *(Int64Pair *)&frame.spriteSlot->posX = *(Int64Pair *)&frame.slot->posX;
            frame.spriteSlot->posX += (short)(rand() % frame.scaleRange - frame.scale);
            frame.spriteSlot->posY += (short)(rand() % frame.scaleRange - frame.scale);
            frame.spriteSlot->posZ += (short)(rand() % frame.scaleRange - frame.scale);
            frame.spriteSlot->magnitude = (rand() % 4096) + 2048;
            frame.spriteSlot->magnitude = frame.spriteSlot->magnitude * frame.magnitudeScale >> 12;
        }
    }
    frame.slot->angle += frame.slot->angleSpeed;
    frame.slot->tilt += frame.slot->tiltSpeed;
    frame.slot->turn += frame.slot->turnSpeed;
    (frame.slot->frame)++;
}

/* Submits animated sprite quad for Death Force effect. */
// FUNCTION: FF7 0x0056f9fd
void __cdecl BattleFx_BlueDeathForceAnimatedSpriteTask(void)
{
    BattleFxDeathForceTask *task;

    g_BattleBlueDeathForceSpriteQuad.resource = Battle3d_GetSceneRenderObject(1, g_pBattle3dScene);
    task = (BattleFxDeathForceTask *)BATTLE_CURRENT_TASK_SLOT;
    g_BattleBlueDeathForceSpriteQuad.fadeLevel = task->frame << 5;
    BattleFx_InstallBillboardMatrix(&task->posX, (short)task->magnitude, -(task->magnitude >> 4));
    g_BattleFxActiveDrawListPtr = (int)BattleFx_SubmitSpriteQuadDraw((BattleFxSpriteQuadRequest *)&g_BattleBlueDeathForceSpriteQuad, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleFxActiveDrawListPtr);
    if (task->frame >= 7) {
        task->ownerSlot = BATTLE_TASK_FREE;
    }
    if (g_BattleIsPaused != 0) {
        return;
    }
    (task->frame)++;
}
/* Renders wave strips around target using lookup sine table. */
// FUNCTION: FF7 0x0056fab8
void __cdecl BattleFx_BlueDeathForceDrawWaveStrips(int amplitude, int angleStep, int startAngle, int gray)
{
    struct {
        unsigned char quad[40];
        unsigned char tile[20];
        int offset, tex;
        BattleFxWaveStripQuad *quadptr;
        int sine, dims;
        short row, rowpad;
        int angle, i, unused;
        short x, xpad;
        int color;
        BattleFxWaveTile *tileptr;
    } frame; /* Stack frame layout: see FRAME UNION in lib/codegen.h. */

    frame.tileptr = (BattleFxWaveTile *)&frame.tile;
    frame.quadptr = (BattleFxWaveStripQuad *)&frame.quad;
    Gfx_SetPsxPrimQuadState(0xB, 1, (GfxPsxSpriteQuadState *)(Gfx_ModelTableGetSpriteObject(0, g_BattleBlueDeathForceModelTable)));
    frame.angle = startAngle;
    frame.color = (gray << 16) + (gray + (gray << 8));
    frame.x = 77;
    frame.row = 0;
    frame.tex = FLOAT_1_875_BITS;
    frame.dims = 0x200A6;
    for (frame.i = 0; frame.i < 166; frame.i++) {
        if (amplitude != 0) {
            frame.sine = BattleFx_LookupSineFromQuarterTable(frame.angle);
            frame.angle += angleStep;
            frame.offset = amplitude * frame.sine >> 12;
        } else {
            frame.offset = 0;
        }
        frame.tileptr->color = frame.color;
        frame.tileptr->x = frame.x + frame.offset;
        frame.tileptr->row = frame.row;
        frame.row++;
        frame.tileptr->texture = frame.tex;
        frame.tileptr->dims = frame.dims;
        frame.tex += 0x100;
        frame.tileptr->command = frame.tileptr->command & 0xFFFFFF | 0x4000000;
        frame.tileptr->primCode = 0x66;
        switch (g_BattleUiScalingMode) {
        case MAIN_GRAPHICS_MODE_320X240:
            frame.quadptr->x0 = frame.tileptr->x;
            frame.quadptr->y0 = frame.tileptr->row;
            frame.quadptr->x2 = frame.tileptr->x;
            frame.quadptr->y2 = frame.tileptr->row + frame.tileptr->height;
            frame.quadptr->x1 = frame.tileptr->x + frame.tileptr->width;
            frame.quadptr->y1 = frame.tileptr->row;
            frame.quadptr->x3 = frame.tileptr->x + frame.tileptr->width;
            frame.quadptr->y3 = frame.tileptr->row + frame.tileptr->height;
            break;
        case MAIN_GRAPHICS_MODE_320X240_CENTERED:
            frame.tileptr->x += 160;
            frame.tileptr->row += 120;
            frame.quadptr->x0 = frame.tileptr->x;
            frame.quadptr->y0 = frame.tileptr->row;
            frame.quadptr->x2 = frame.tileptr->x;
            frame.quadptr->y2 = frame.tileptr->row + frame.tileptr->height;
            frame.quadptr->x1 = frame.tileptr->x + frame.tileptr->width;
            frame.quadptr->y1 = frame.tileptr->row;
            frame.quadptr->x3 = frame.tileptr->x + frame.tileptr->width;
            frame.quadptr->y3 = frame.tileptr->row + frame.tileptr->height;
            break;
        case MAIN_GRAPHICS_MODE_640X480:
            frame.tileptr->x <<= 1;
            frame.tileptr->row <<= 1;
            frame.quadptr->x0 = frame.tileptr->x;
            frame.quadptr->y0 = frame.tileptr->row;
            frame.quadptr->x2 = frame.tileptr->x;
            frame.quadptr->y2 = frame.tileptr->row + frame.tileptr->height * 2;
            frame.quadptr->x1 = frame.tileptr->x + frame.tileptr->width * 2;
            frame.quadptr->y1 = frame.tileptr->row;
            frame.quadptr->x3 = frame.tileptr->x + frame.tileptr->width * 2;
            frame.quadptr->y3 = frame.tileptr->row + frame.tileptr->height * 2;
        }
        frame.quadptr->command = frame.quadptr->command & 0xFFFFFF | 0x9000000;
        frame.quadptr->flags = 0x2C;
        frame.quadptr->colorR = frame.tileptr->colorR;
        frame.quadptr->colorG = frame.tileptr->colorG;
        frame.quadptr->colorB = frame.tileptr->colorB;
        frame.quadptr->u0 = frame.tileptr->u;
        frame.quadptr->v0 = frame.tileptr->v;
        frame.quadptr->u2 = frame.tileptr->u;
        frame.quadptr->v2 = frame.tileptr->v + frame.tileptr->height;
        frame.quadptr->u1 = frame.tileptr->u + frame.tileptr->width;
        frame.quadptr->v1 = frame.tileptr->v;
        frame.quadptr->u3 = frame.tileptr->u + frame.tileptr->width;
        frame.quadptr->v3 = frame.tileptr->v + frame.tileptr->height;
        Gfx_SetBlendFactorPair(FLOAT_HALF_BITS, FLOAT_ONE_BITS);
        UNFOLDED(1) ? (frame.quadptr->flags = frame.quadptr->flags | 2) : (frame.quadptr->flags = frame.quadptr->flags & ~2);
        Gfx_DrawPsxPrimitive(frame.quadptr);
    }
}

/* Computes full-period sine value from a 1024-entry quarter-wave table. */
// FUNCTION: FF7 0x0056ff42
int __cdecl BattleFx_LookupSineFromQuarterTable(int angle)
{
    struct {
        int neg;
        int result;
        short pad;
        short value;
    } local; /* Stack frame layout: see FRAME UNION in lib/codegen.h. */

    angle &= 0xFFF;
    if (angle < 0x800) {
        if (angle < 0x400) {
            local.value = g_BattleBlueDethfoSineTable[angle];
        } else {
            local.value = g_BattleBlueDethfoSineTable[0x800 - angle];
        }
        local.result = local.value;
    } else {
        if (angle < 0xC00) {
            local.neg = -g_BattleSineQuarterTable[angle];
        } else {
            local.neg = -g_BattleBlueDethfoSineTable[0x1000 - angle];
        }
        local.result = local.neg;
    }
    return local.result;
}
} /* extern "C" */
