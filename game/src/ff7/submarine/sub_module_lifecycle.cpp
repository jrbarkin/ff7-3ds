// src/ff7/submarine/sub_module_lifecycle.cpp
// Original: unknown (no retail __FILE__ path names this TU)
// Contents: Runs the submarine minigame's lifecycle: entering the module, setting up state, tables
//   and sound, the per-frame loop and frame-rate limiting, and exit cleanup.

/* C++ TU (retail .cpp); extern "C" keeps C symbol linkage. */
#include "lib/types/mem.h"
#include "ff7/api/main.h"
#include "platform.h"
#include "ff7/api/submarine.h"
#include "lib/api/file.h"
#include "lib/api/sound.h"
#include "lib/api/graphics.h"
#include "lib/api/mem.h"
#include "lib/api/polygon.h"
#include "ff7/types/submarine.h"
#include "lib/enums/file.h"
#include "lib/enums/sound.h"
#include "lib/types/graphics.h"
#include "ff7/enums/main.h"
#include "lib/codegen.h"
#include <stdlib.h>
#include <windows.h>
#include "lib/pfile.h"
#include <time.h>
#include <string.h>
#include <stdio.h>
#include <mmsystem.h>
#include "ff7/gte.h"
#include "ff7/savemap.h"
#include "ff7/enums/submarine.h"
#include "lib/com_abi.h"
#include "lib/enums/graphics.h"

struct GfxEngineContext;
extern "C" {
#pragma intrinsic(abs)

#pragma intrinsic(strcpy, strcat)
// clang-format off
// GLOBAL: FF7 0x00e73f00
int g_SubmarineViewportTop = 0;
// GLOBAL: FF7 0x00e73f04
int g_SubmarineViewportLeft = 0;
// GLOBAL: FF7 0x00e73f08
int g_SubmarineViewportWidth = 0;
// GLOBAL: FF7 0x00e73f0c
int g_SubmarineViewportHeight = 0;
// GLOBAL: FF7 0x00e73f10
struct SubmarineTargetDims g_SubmarineTargetDims = {0};
// Submarine_FrameRateLimit's verdict on the last frame: 1 when it finished inside the frame interval (it
// waited out the rest), 0 when it ran late, which makes the frame loop run another update at once.
// GLOBAL: FF7 0x00e73f18
int g_SubmarineFrameOnTime = 0;
unsigned char g_bssPad_00e73f1c[4] = {0};
// The leading-zero count table that Bit_InitLeadingZeroCountTable fills.
// GLOBAL: FF7 0x00e73f20
struct BitCountTableEntry g_SubmarineGridBuffer[256] = {0};

// GLOBAL: FF7 0x00e74320
int g_SubmarineScreenHeight = 0;
// GLOBAL: FF7 0x00e74324
int g_SubmarineRenderMode = 0;
// How far the last late frame ran past the frame interval, in timestamp ticks.
typedef union {
    double ticks;
    int words[2]; /* cleared word by word */
} SubmarineFrameExcess;
// GLOBAL: FF7 0x00e74328
SubmarineFrameExcess g_SubmarineAccumFrameTime = {0.0};
// GLOBAL: FF7 0x00e74330
int g_SubmarineViewportCenterY = 0;
// GLOBAL: FF7 0x00e74334
int g_SubmarineViewportCenterX = 0;
// GLOBAL: FF7 0x00e74338
Timestamp64 g_SubmarinePrevTimestamp = {0};
// GLOBAL: FF7 0x00e74340
int g_SubmarineActiveFlag = 0;
unsigned char g_bssPad_00e74344[4] = {0};
// GLOBAL: FF7 0x00e74348
Timestamp64 g_SubmarineFrameTimestamp = {0};
// GLOBAL: FF7 0x00e74350
double g_SubFrameInterval = 0;
// The leading-one count table that Bit_InitLeadingOneCountTable fills; its last four entries are
// the four words that follow.
// GLOBAL: FF7 0x00e74358
struct BitCountTableEntry g_SubmarineSceneBuffer[252] = {0};
// GLOBAL: FF7 0x00e74748
int g_SubmarineLeadingOnesEntry252 = 0;
// GLOBAL: FF7 0x00e7474c
int g_SubmarineLeadingOnesEntry253 = 0;
// GLOBAL: FF7 0x00e74750
int g_SubmarineLeadingOnesEntry254 = 0;
// GLOBAL: FF7 0x00e74754
int g_SubmarineLeadingOnesEntry255 = 0;
// GLOBAL: FF7 0x00e74758
int g_SubmarineGameState = 0;
// GLOBAL: FF7 0x00e7475c
int g_SubmarineFlags = 0;
// Which submarine game runs, copied from gSavemap.submarineMissionId on entry: 0 starts
// g_SubmarineCountdown at 900 and music 0x46 and ends when the resource reaches 0, nonzero 1200 and 0x58 (and
// Select pauses); it also picks the sound setup sequence and the data blocks.
// GLOBAL: FF7 0x00e74760
unsigned char g_SubmarineMissionId = 0;
// 16-bit result word that Submarine_ModuleExit splits into the savemap's low and high bytes.
typedef struct SubmarineAudioState {
    unsigned short word;
    unsigned char pad_02[2];
} SubmarineAudioState;
// GLOBAL: FF7 0x00e74764
SubmarineAudioState g_SubmarineAudioState = {0};
// GLOBAL: FF7 0x00e74768
int g_SubmarineResultCode = 0;
// GLOBAL: FF7 0x00e7476c
int g_SubmarineControlFlags = 0;
// GLOBAL: FF7 0x00e74770
int g_SubmarineRemainingTime = 0;
// GLOBAL: FF7 0x00e74774
short g_SubmarineSubState = 0;
unsigned char g_bssPad_00e74778[24] = {0};
// GLOBAL: FF7 0x00e74790
int g_SubmarineDebugKeyHeld = 0;
unsigned char g_bssPad_00e74794[4] = {0};
unsigned char g_bssPad_00e74798[4] = {0};
// GLOBAL: FF7 0x00e7479c
int g_SubmarineViewportShrink = 0;
// GLOBAL: FF7 0x00e747a0
int g_SubmarineExcessFlag = 0;
// Empty directory strings for the load options of Submarine_ModuleEnter that read from sub.lgp.
// GLOBAL: FF7 0x00e747a4
char g_SubmarineEmptyDirectory[4] = {0};
// GLOBAL: FF7 0x00e747a8
char g_SubmarineEmptyDirectories[4][4] = {0};
// GLOBAL: FF7 0x00e747b8
struct GfxRenderObject *g_SubmarineLineBatchList = 0;
unsigned char g_bssPad_00e747bc[4] = {0};
// GLOBAL: FF7 0x00e747c0
unsigned char g_SubmarineTerrainMeshBuffer[145920] = {0};
// GLOBAL: FF7 0x00e981c0
int g_SubmarineEffectCount0 = 0;
// GLOBAL: FF7 0x00e981c4
int g_SubmarineEffectCount1 = 0;
// GLOBAL: FF7 0x00e981c8
int g_SubmarineActiveSlotCount = 0;
// GLOBAL: FF7 0x00e981cc
int g_SubmarineSlotTotalWeight = 0;
// GLOBAL: FF7 0x00e981d0
unsigned char g_SubmarineEffectSlotPad[8] = {0};
// clang-format on

#define g_SubmarineInterpStartAngleAHigh (*(short *)((char *)&g_SubmarineRecordInterpBaseA + 2))
#define g_SubmarineInterpTargetAngleAHigh (*(short *)((char *)&g_SubmarineRecordInterpTargetA + 2))
#define g_SubmarineInterpDeltaAngleAHigh (*(short *)((char *)&g_SubmarineRecordInterpDeltaA + 2))

#define g_SubmarineRenderBatchYawAngle (*(short *)((char *)&g_SubmarineRenderBatchState + 2))

/* PORT(abi): this file declared SetPerspective with int offsetX/offsetY (VC5's 2-byte push 0). On ARM hard-float the
 * ints went in r0/r1, so the callee read viewWidth/viewHeight as the offsets, two stale VFP registers as the size and
 * r0 (0) as the context. It now uses lib/api/graphics.h's float declaration; 0 becomes 0.0f, the same bits. */
void __cdecl Submarine_BuildProjectedStripBatches(void);
void __cdecl Submarine_DrawVerticalSliceQuads(void);

// clang-format off
// The TU's initialized .data (0x980DA8..0x980DD8) and function $SG literals share one #pragma data_seg(".data")
// section so the eight zero-initialized ints stay in .data ahead of the literal stream (vc5-data-rules 1).
#pragma data_seg(".data")
// GLOBAL: FF7 0x00980da8
int g_SubmarineFrameLimiterEnabled = 1;
// GLOBAL: FF7 0x00980dac
int g_SubmarineGameRunning = 1;
// GLOBAL: FF7 0x00980db0
int g_SubmarineTimerActive = 0;
// GLOBAL: FF7 0x00980db4
int g_SubmarineBaseTime = 0;
// GLOBAL: FF7 0x00980db8
struct SubmarineTimeOffsets g_SubmarineTimeOffsets = {0};
// GLOBAL: FF7 0x00980dc0
int g_SubmarineAlertState = 0;
// GLOBAL: FF7 0x00980dc4
int g_SubmarineMinutesElapsed = 0;
// GLOBAL: FF7 0x00980dc8
int g_SubmarineElapsedFrames = 0;
// GLOBAL: FF7 0x00980dcc
int g_SubmarineTimeRemaining = 0;
// GLOBAL: FF7 0x00980dd0
int g_SubmarineTimeLimit = 36000;
// GLOBAL: FF7 0x00980dd4
int g_SubmarineCountdown = 900;
unsigned char g_rawData_00980dd8[4] = {0xff, 0x05, 0x00, 0x00};
// clang-format on

// Enters the submarine minigame: logs the begin banner, initializes state, captures the mode byte,
// sets perspective/matrix layout and asset source zero, opens sub.lgp in archive slot 17 and
// prepares sixteen load-option blocks. Creates HUD/text TIM batches in multiple blend/type variants
// and eleven unnamed primitive render objects in the context's render-object bank, then closes the archive and builds
// the HUD element table. Preloads eight SFX, sets projection reference 240, resets module state and
// selects mode-dependent sound/music commands. Runs initialization helpers for player, level and
// display state, upper-clamps g_SubmarineWorkingLevelLimit to 500, and performs the initial
// movement/render calculations. Resets counters and stores timeGetTime divided by 1000 then
// multiplied by 60, captures the result global and sets the duration to 900 or 1200 according to
// mode. Does not check archive/object creation success or restore asset-source mode.
/* The level data and tables the module start-up copies into place; defined at the end of the file. */
extern SubInitData13 g_SubmarineModelVertexDataInit;
extern char g_SubmarineLevel5MapInit[4097];
extern SubInitData17 g_SubmarineLevel5RecordInit;
extern SubInitData18 g_SubmarineLevel5RouteTableInit;
extern char g_SubmarineLevel4MapInit[4097];
extern SubInitData17 g_SubmarineLevel4RecordInit;
extern SubInitData18 g_SubmarineLevel4RouteTableInit;
extern char g_SubmarineLevel3MapInit[4097];
extern SubInitData17 g_SubmarineLevel3RecordInit;
extern SubInitData19 g_SubmarineLevel3RouteTableInit;
extern char g_SubmarineLevel2MapInit[4097];
extern SubInitData17 g_SubmarineLevel2RecordInit;
extern SubInitData20 g_SubmarineLevel2RouteTableInit;
extern char g_SubmarineLevel1MapInit[4097];
extern SubInitData17 g_SubmarineLevel1RecordInit;
extern SubInitData21 g_SubmarineLevel1RouteTableInit;
extern char g_SubmarineLevel0MapInit[4097];
extern SubInitData17 g_SubmarineLevel0RecordInit;
extern SubInitData21 g_SubmarineLevel0RouteTableInit;
extern SubInitData23 g_SubmarineLookupTableYInit;
extern SubInitData23 g_SubmarineLookupTableXInit;
extern SubInitData23 g_SubmarineLookupTableZInit;
extern SubInitData23 g_SubmarineBatchCountTableInit;
extern SubInitData25 g_SubmarineTableEntriesInit;
extern SubInitData22 g_SubmarineSpeedScaleTableInit;
extern SubInitData7 g_SubmarineOffsetTableInit;
extern SubInitData8 g_SubmarineIndexTableInit;
extern SubInitData9 g_SubmarinePointColorsInit;
extern SubInitData27 g_SubmarineConnectorColorsInit;

// FUNCTION: FF7 0x0077d030
void __cdecl Submarine_ModuleEnter(GfxEngineContext *ctx)
{
    // Sixteen load-option blocks, the archive path and the countdown, in the original's stack order.
    struct {
        int countdown;
        PfileLoadOptions options[15];
        char archivePath[256];
        PfileLoadOptions textOptions;
    } v;
    Gfx_DebugPrint(
        // STRING: FF7 0x00980ddc
        "----- Submarine Mini Game BEGIN -----\n");
    Submarine_InitStateAndTables();
    g_SubmarineMissionId = (gSavemap.submarineMissionId);
    SetPerspective(45.0f, 3.0f, 65536.0f, 0, 0, 640.0f, 480.0f, ctx);
    SetMatrixLayoutMode(1);
    Pfile_SetAssetSourceMode(0);
    strcpy(v.archivePath, GetMinigameDirForSubmarine());
    strcat(v.archivePath,
           // STRING: FF7 0x00980e04
           "sub.lgp");
    OpenLgpArchive(v.archivePath, LGP_ARCHIVE_SUBMARINE);
    Pfile_InitLoadOptionsWithBlend(BLEND_ADDITIVE, &v.options[5]);
    v.options[5].file.fromArchive = 1;
    v.options[5].file.archiveId = 17;
    v.options[5].file.callback = 0;
    v.options[5].directory = g_SubmarineEmptyDirectory;
    v.options[5].flags |= 0x10;
    v.options[5].renderFlags |= 0x20;
    Pfile_InitLoadOptionsWithBlend(BLEND_ADDITIVE, &v.options[1]);
    v.options[1].file.fromArchive = 1;
    v.options[1].file.archiveId = 17;
    v.options[1].file.callback = 0;
    v.options[1].directory = g_SubmarineEmptyDirectories[0];
    v.options[1].flags |= 0x10;
    v.options[1].renderFlags |= 0x20;
    Pfile_InitLoadOptionsWithBlend(BLEND_NONE, &v.textOptions);
    v.textOptions.file.fromArchive = 1;
    v.textOptions.file.archiveId = 17;
    v.textOptions.file.callback = 0;
    v.textOptions.directory = g_SubmarineEmptyDirectories[1];
    v.textOptions.flags |= 0x10;
    v.textOptions.renderFlags |= 0x20;
    Pfile_InitLoadOptionsWithBlend(BLEND_NONE, &v.options[12]);
    v.options[12].file.fromArchive = 1;
    v.options[12].file.archiveId = 17;
    v.options[12].file.callback = 0;
    v.options[12].directory = g_SubmarineEmptyDirectories[2];
    v.options[12].flags |= 0x10;
    v.options[12].renderFlags |= 0x20;
    Pfile_InitLoadOptionsWithBlend(BLEND_ADDITIVE, &v.options[7]);
    Pfile_InitLoadOptionsWithBlend(BLEND_ADDITIVE, &v.options[13]);
    v.options[13].file.fromArchive = 1;
    v.options[13].file.archiveId = 17;
    v.options[13].file.callback = 0;
    v.options[13].directory = g_SubmarineEmptyDirectories[3];
    v.options[13].renderFlags |= 0x20;
    Pfile_InitLoadOptionsWithBlend(BLEND_AVERAGE, &v.options[14]);
    Pfile_InitLoadOptionsWithBlend(BLEND_NONE, &v.options[2]);
    v.options[2].emitterFlags |= 2;
    Pfile_InitLoadOptionsWithBlend(BLEND_NONE, &v.options[6]);
    v.options[6].emitterFlags |= 2;
    Pfile_InitLoadOptionsWithBlend(BLEND_NONE, &v.options[3]);
    v.options[3].emitterFlags |= 2;
    Pfile_InitLoadOptionsWithBlend(BLEND_NONE, &v.options[4]);
    v.options[4].emitterFlags |= 2;
    Pfile_InitLoadOptionsWithBlend(BLEND_NONE, &v.options[10]);
    v.options[10].emitterFlags |= 2;
    Pfile_InitLoadOptionsWithBlend(BLEND_AVERAGE, &v.options[8]);
    v.options[8].emitterFlags |= 2;
    Pfile_InitLoadOptionsWithBlend(BLEND_AVERAGE, &v.options[0]);
    v.options[0].emitterFlags |= 2;
    Pfile_InitLoadOptions(&v.options[11]);
    v.options[11].emitterFlags |= 2;
    Pfile_InitLoadOptionsWithBlend(BLEND_AVERAGE, &v.options[9]);
    g_SubmarineHudMainAtlas = (int)(Gfx_CreateRenderObject(1, GFX_DRAW_TEXTURED_QUAD_2D, &v.options[5],
                                                // STRING: FF7 0x00980e0c
                                                "hud.tim", (void *)(ctx->renderObjectBank)));
    g_SubmarineHudMainAtlasA = (int)(Gfx_CreateRenderObject(1, GFX_DRAW_TEXTURED_QUAD_2D, &v.options[5],
                                                // STRING: FF7 0x00980e14
                                                "huda.tim", (void *)(ctx->renderObjectBank)));
    g_SubmarineHudBatchTexB = (int)(Gfx_CreateRenderObject(1, GFX_DRAW_TEXTURED_QUAD_2D, &v.options[5],
                                                // STRING: FF7 0x00980e20
                                                "hudb.tim", (void *)(ctx->renderObjectBank)));
    g_SubmarineHudBatchTexC = (int)(Gfx_CreateRenderObject(1, GFX_DRAW_TEXTURED_QUAD_2D, &v.options[5],
                                                // STRING: FF7 0x00980e2c
                                                "hudc.tim", (void *)(ctx->renderObjectBank)));
    g_SubmarineHudBatchTexD = (int)(Gfx_CreateRenderObject(1, GFX_DRAW_TEXTURED_QUAD_2D, &v.options[5],
                                                // STRING: FF7 0x00980e38
                                                "hudd.tim", (void *)(ctx->renderObjectBank)));
    g_SubmarineHudReadoutAtlas = (int)(Gfx_CreateRenderObject(1, GFX_DRAW_TEXTURED_QUAD_2D, &v.options[12],
                                                // STRING: FF7 0x00980e44
                                                "hud.tim", (void *)(ctx->renderObjectBank)));
    g_SubmarineHudReadoutAtlasA = (int)(Gfx_CreateRenderObject(1, GFX_DRAW_TEXTURED_QUAD_2D, &v.options[12],
                                                // STRING: FF7 0x00980e4c
                                                "huda.tim", (void *)(ctx->renderObjectBank)));
    g_SubmarineHudReadoutAtlasB = (int)(Gfx_CreateRenderObject(1, GFX_DRAW_TEXTURED_QUAD_2D, &v.options[12],
                                                // STRING: FF7 0x00980e58
                                                "hudb.tim", (void *)(ctx->renderObjectBank)));
    g_SubmarineHudRenderObjectA = (int)(Gfx_CreateRenderObject(1, GFX_DRAW_TEXTURED_QUAD_2D, &v.options[12],
                                                // STRING: FF7 0x00980e64
                                                "hudc.tim", (void *)(ctx->renderObjectBank)));
    g_SubmarineHudReadoutAtlasD = (int)(Gfx_CreateRenderObject(1, GFX_DRAW_TEXTURED_QUAD_2D, &v.options[12],
                                                // STRING: FF7 0x00980e70
                                                "hudd.tim", (void *)(ctx->renderObjectBank)));
    g_SubmarineHudBarAtlas = (int)(Gfx_CreateRenderObject(1, GFX_DRAW_TEXTURED_GOURAUD_QUAD_2D, &v.options[13],
                                                // STRING: FF7 0x00980e7c
                                                "hud.tim", (void *)(ctx->renderObjectBank)));
    g_SubmarineHudBarAtlasA = (int)(Gfx_CreateRenderObject(1, GFX_DRAW_TEXTURED_GOURAUD_QUAD_2D, &v.options[13],
                                                // STRING: FF7 0x00980e84
                                                "huda.tim", (void *)(ctx->renderObjectBank)));
    g_SubmarineHudRenderObjectB = (int)(Gfx_CreateRenderObject(1, GFX_DRAW_TEXTURED_GOURAUD_QUAD_2D, &v.options[13],
                                                // STRING: FF7 0x00980e90
                                                "hudb.tim", (void *)(ctx->renderObjectBank)));
    g_SubmarineHudBarAtlasC = (int)(Gfx_CreateRenderObject(1, GFX_DRAW_TEXTURED_GOURAUD_QUAD_2D, &v.options[13],
                                                // STRING: FF7 0x00980e9c
                                                "hudc.tim", (void *)(ctx->renderObjectBank)));
    g_SubmarineHudBarAtlasD = (int)(Gfx_CreateRenderObject(1, GFX_DRAW_TEXTURED_GOURAUD_QUAD_2D, &v.options[13],
                                                // STRING: FF7 0x00980ea8
                                                "hudd.tim", (void *)(ctx->renderObjectBank)));
    g_SubmarineHudRenderState.renderObject = (int)(Gfx_CreateRenderObject(1, GFX_DRAW_TEXTURED_QUAD_2D, &v.options[1],
                                                // STRING: FF7 0x00980eb4
                                                "text.tim", (void *)(ctx->renderObjectBank)));
    g_SubmarineHudRenderState.renderObjectAlt = (int)(Gfx_CreateRenderObject(1, GFX_DRAW_TEXTURED_QUAD_2D, &v.options[1],
                                                // STRING: FF7 0x00980ec0
                                                "texta.tim", (void *)(ctx->renderObjectBank)));
    g_SubmarineHudSingleTextAtlasB = (int)(Gfx_CreateRenderObject(1, GFX_DRAW_TEXTURED_QUAD_2D, &v.options[1],
                                                // STRING: FF7 0x00980ecc
                                                "textb.tim", (void *)(ctx->renderObjectBank)));
    g_SubmarineHudSingleTextAtlasC = (int)(Gfx_CreateRenderObject(1, GFX_DRAW_TEXTURED_QUAD_2D, &v.options[1],
                                                // STRING: FF7 0x00980ed8
                                                "textc.tim", (void *)(ctx->renderObjectBank)));
    g_SubmarineHudRenderObjectD = (int)(Gfx_CreateRenderObject(1, GFX_DRAW_TEXTURED_QUAD_2D, &v.options[1],
                                                // STRING: FF7 0x00980ee4
                                                "textd.tim", (void *)(ctx->renderObjectBank)));
    g_SubmarineHudTextAtlas = (int)(Gfx_CreateRenderObject(1, GFX_DRAW_TEXTURED_QUAD_2D, &v.textOptions,
                                                // STRING: FF7 0x00980ef0
                                                "text.tim", (void *)(ctx->renderObjectBank)));
    g_SubmarineHudTextAtlasA = (int)(Gfx_CreateRenderObject(1, GFX_DRAW_TEXTURED_QUAD_2D, &v.textOptions,
                                                // STRING: FF7 0x00980efc
                                                "texta.tim", (void *)(ctx->renderObjectBank)));
    g_SubmarineHudTextAtlasB = (int)(Gfx_CreateRenderObject(1, GFX_DRAW_TEXTURED_QUAD_2D, &v.textOptions,
                                                // STRING: FF7 0x00980f08
                                                "textb.tim", (void *)(ctx->renderObjectBank)));
    g_SubmarineHudTextAtlasC = (int)(Gfx_CreateRenderObject(1, GFX_DRAW_TEXTURED_QUAD_2D, &v.textOptions,
                                                // STRING: FF7 0x00980f14
                                                "textc.tim", (void *)(ctx->renderObjectBank)));
    g_SubmarineHudTextAtlasD = (int)(Gfx_CreateRenderObject(1, GFX_DRAW_TEXTURED_QUAD_2D, &v.textOptions,
                                                // STRING: FF7 0x00980f20
                                                "textd.tim", (void *)(ctx->renderObjectBank)));
    g_SubmarineGridBatchListA = (struct GfxRenderObject *)((int)(Gfx_CreateRenderObject(1, GFX_DRAW_GOURAUD_TRI_2D, &v.options[2], 0, (void *)(ctx->renderObjectBank))));
    g_SubmarineModeBatchList0 = (struct GfxRenderObject *)((int)(Gfx_CreateRenderObject(1, GFX_DRAW_GOURAUD_TRI_3D, &v.options[6], 0, (void *)(ctx->renderObjectBank))));
    g_SubmarineModeBatchList1 = (struct GfxRenderObject *)((int)(Gfx_CreateRenderObject(1, GFX_DRAW_FLAT_TRI_2D, &v.options[3], 0, (void *)(ctx->renderObjectBank))));
    g_SubmarineModeBatchList2 = (struct GfxRenderObject *)((int)(Gfx_CreateRenderObject(1, GFX_DRAW_FLAT_TRI_3D, &v.options[4], 0, (void *)(ctx->renderObjectBank))));
    g_SubmarineHudRenderObjectE = (int)(Gfx_CreateRenderObject(1, GFX_DRAW_GOURAUD_QUAD_2D, &v.options[7], 0, (void *)(ctx->renderObjectBank)));
    g_SubmarineHudScreenTint = (int)(Gfx_CreateRenderObject(1, GFX_DRAW_FLAT_QUAD_2D, &v.options[14], 0, (void *)(ctx->renderObjectBank)));
    g_SubmarineFixedBatchList = (struct GfxRenderObject *)((int)(Gfx_CreateRenderObject(1, GFX_DRAW_GOURAUD_TRI_2D, &v.options[10], 0, (void *)(ctx->renderObjectBank))));
    g_SubmarineRadialTerrainScaledBatchNode = (struct GfxRenderObject *)((int)(Gfx_CreateRenderObject(1, GFX_DRAW_GOURAUD_TRI_2D, &v.options[8], 0, (void *)(ctx->renderObjectBank))));
    g_SubmarineRadialTerrainBatchNode = (struct GfxRenderObject *)((int)(Gfx_CreateRenderObject(1, GFX_DRAW_GOURAUD_TRI_2D, &v.options[0], 0, (void *)(ctx->renderObjectBank))));
    g_SubmarineLineBatchList = (struct GfxRenderObject *)((int)(Gfx_CreateRenderObject(1, GFX_DRAW_FLAT_LINE_2D, &v.options[11], 0, (void *)(ctx->renderObjectBank))));
    g_SubmarineConnectorBatchContext = (struct GfxRenderObject *)((int)(Gfx_CreateRenderObject(1, GFX_DRAW_GOURAUD_QUAD_2D, &v.options[9], 0, (void *)(ctx->renderObjectBank))));
    CloseLgpArchive(LGP_ARCHIVE_SUBMARINE);
    Submarine_BuildHudElementTable();
    SfxLoadIntoBuffer(SFX_ID_CURSOR, 0);
    SfxLoadIntoBuffer(SFX_ID_SUB_SONAR, 0);
    SfxLoadIntoBuffer(SFX_ID_SUB_TORPEDO, 0);
    SfxLoadIntoBuffer(SFX_ID_SUB_MINE_HIT, 0);
    SfxLoadIntoBuffer(SFX_ID_SUB_COLLISION, 0);
    SfxLoadIntoBuffer(SFX_ID_SUB_DIVE, 0);
    SfxLoadIntoBuffer(SFX_ID_SUB_ALERT, 0);
    SfxLoadIntoBuffer(SFX_ID_SUB_EXPLOSION, 0);
    SetGeomScreenReference(240.0);
    g_SubmarineAudioState.word = 0;
    (g_SubmarineControlFlags) = 0;
    (g_SubmarineGameRunning) = 1;
    Submarine_SendSoundSetupSequence(g_SubmarineMissionId);
    if (g_SubmarineMissionId == 0) {
        SoundDispatchCommand(SOUND_MUSIC_VOLUME_FADE, 0x3fc, 0x40, 1, 0, 0, 0, 0, 0);
        SoundDispatchCommand(SOUND_MUSIC_PLAY, 0x46, 0, 0, 0, 0, 0, 0, 0);
    } else
        SoundDispatchCommand(SOUND_MUSIC_PLAY, 0x58, 0, 0, 0, 0, 0, 0, 0);
    Submarine_ReseedAndInstallViewMatrix();
    Submarine_SelectSubmarineDataBlocks(g_SubmarineMissionId);
    Submarine_LoadStateFromRecord((struct SubmarineStateRecord *)(&g_SubmarineWorkingLevelVector[4]));
    Submarine_InitTargetCountDigits();
    (g_SubmarineSubState) = 0;
    if ((g_SubmarineWorkingLevelLimit) > 500)
        (g_SubmarineWorkingLevelLimit) = 500;
    Submarine_AllocateGridRecordSlots((*(short *)&g_SubmarineWorkingLevelLimit));
    Submarine_ResetRecordTable();
    Submarine_CollectFlaggedGridCells((g_SubmarineWorkingLevelLimit));
    Submarine_UpdateMotionAndCollision();
    Submarine_RebuildViewTransform();
    Submarine_ComputeRecordPitchYaw();
    Submarine_UpdateObjectRecords();
    Submarine_UpdateHudGauges();
    (g_SubmarineEffectActive[0]) = 0;
    (g_SubmarineBaseTime) = ((int)plat_ticks_ms() / 1000) * 60;
    (g_SubmarineTimeLimit) = (g_SubmarineWorkingLevelParams[0]);
    v.countdown = 900;
    if (g_SubmarineMissionId != 0)
        v.countdown = 1200;
    (g_SubmarineCountdown) = v.countdown;
}

// Destroys and clears thirty-six submarine render-object globals and releases eight cached sound
// buffers with mode 15. Sets the saved result word to one only when g_SubmarineResultCode is SUBMARINE_RESULT_CLEARED; both
// branches of the g_SubmarineMissionId test do the same, and the word goes to the savemap low/high bytes.
// FUNCTION: FF7 0x0077daed
void __cdecl Submarine_ModuleExit(struct GfxEngineContext *ctx)
{
    DestroyRenderObject((void *)g_SubmarineHudMainAtlas);
    g_SubmarineHudMainAtlas = 0;
    DestroyRenderObject((void *)g_SubmarineHudMainAtlasA);
    g_SubmarineHudMainAtlasA = 0;
    DestroyRenderObject((void *)g_SubmarineHudBatchTexB);
    g_SubmarineHudBatchTexB = 0;
    DestroyRenderObject((void *)g_SubmarineHudBatchTexC);
    g_SubmarineHudBatchTexC = 0;
    DestroyRenderObject((void *)g_SubmarineHudBatchTexD);
    g_SubmarineHudBatchTexD = 0;
    DestroyRenderObject((void *)g_SubmarineHudReadoutAtlas);
    g_SubmarineHudReadoutAtlas = 0;
    DestroyRenderObject((void *)g_SubmarineHudReadoutAtlasA);
    g_SubmarineHudReadoutAtlasA = 0;
    DestroyRenderObject((void *)g_SubmarineHudReadoutAtlasB);
    g_SubmarineHudReadoutAtlasB = 0;
    DestroyRenderObject((void *)g_SubmarineHudRenderObjectA);
    g_SubmarineHudRenderObjectA = 0;
    DestroyRenderObject((void *)g_SubmarineHudReadoutAtlasD);
    g_SubmarineHudReadoutAtlasD = 0;
    DestroyRenderObject((void *)g_SubmarineHudBarAtlas);
    g_SubmarineHudBarAtlas = 0;
    DestroyRenderObject((void *)g_SubmarineHudBarAtlasA);
    g_SubmarineHudBarAtlasA = 0;
    DestroyRenderObject((void *)g_SubmarineHudRenderObjectB);
    g_SubmarineHudRenderObjectB = 0;
    DestroyRenderObject((void *)g_SubmarineHudBarAtlasC);
    g_SubmarineHudBarAtlasC = 0;
    DestroyRenderObject((void *)g_SubmarineHudBarAtlasD);
    g_SubmarineHudBarAtlasD = 0;
    DestroyRenderObject((void *)g_SubmarineHudRenderState.renderObject);
    g_SubmarineHudRenderState.renderObject = 0;
    DestroyRenderObject((void *)g_SubmarineHudRenderState.renderObjectAlt);
    g_SubmarineHudRenderState.renderObjectAlt = 0;
    DestroyRenderObject((void *)g_SubmarineHudSingleTextAtlasB);
    g_SubmarineHudSingleTextAtlasB = 0;
    DestroyRenderObject((void *)g_SubmarineHudSingleTextAtlasC);
    g_SubmarineHudSingleTextAtlasC = 0;
    DestroyRenderObject((void *)g_SubmarineHudRenderObjectD);
    g_SubmarineHudRenderObjectD = 0;
    DestroyRenderObject((void *)g_SubmarineHudTextAtlas);
    g_SubmarineHudTextAtlas = 0;
    DestroyRenderObject((void *)g_SubmarineHudTextAtlasA);
    g_SubmarineHudTextAtlasA = 0;
    DestroyRenderObject((void *)g_SubmarineHudTextAtlasB);
    g_SubmarineHudTextAtlasB = 0;
    DestroyRenderObject((void *)g_SubmarineHudTextAtlasC);
    g_SubmarineHudTextAtlasC = 0;
    DestroyRenderObject((void *)g_SubmarineHudTextAtlasD);
    g_SubmarineHudTextAtlasD = 0;
    DestroyRenderObject(g_SubmarineGridBatchListA);
    g_SubmarineGridBatchListA = 0;
    DestroyRenderObject(g_SubmarineModeBatchList0);
    g_SubmarineModeBatchList0 = 0;
    DestroyRenderObject(g_SubmarineModeBatchList1);
    g_SubmarineModeBatchList1 = 0;
    DestroyRenderObject(g_SubmarineModeBatchList2);
    g_SubmarineModeBatchList2 = 0;
    DestroyRenderObject((void *)g_SubmarineHudRenderObjectE);
    g_SubmarineHudRenderObjectE = 0;
    DestroyRenderObject((void *)g_SubmarineHudScreenTint);
    g_SubmarineHudScreenTint = 0;
    DestroyRenderObject(g_SubmarineFixedBatchList);
    g_SubmarineFixedBatchList = 0;
    DestroyRenderObject(g_SubmarineRadialTerrainScaledBatchNode);
    g_SubmarineRadialTerrainScaledBatchNode = 0;
    DestroyRenderObject(g_SubmarineRadialTerrainBatchNode);
    g_SubmarineRadialTerrainBatchNode = 0;
    DestroyRenderObject(g_SubmarineLineBatchList);
    g_SubmarineLineBatchList = 0;
    DestroyRenderObject(g_SubmarineConnectorBatchContext);
    g_SubmarineConnectorBatchContext = 0;
    Sfx_ReleaseCachedBuffer(1, 15);
    Sfx_ReleaseCachedBuffer(405, 15);
    Sfx_ReleaseCachedBuffer(466, 15);
    Sfx_ReleaseCachedBuffer(553, 15);
    Sfx_ReleaseCachedBuffer(554, 15);
    Sfx_ReleaseCachedBuffer(560, 15);
    Sfx_ReleaseCachedBuffer(568, 15);
    Sfx_ReleaseCachedBuffer(579, 15);
    if (g_SubmarineMissionId == 0) {
        if (g_SubmarineResultCode == SUBMARINE_RESULT_CLEARED)
            g_SubmarineAudioState.word = 1;
        else
            g_SubmarineAudioState.word = 0;
    } else {
        if (g_SubmarineResultCode == SUBMARINE_RESULT_CLEARED)
            g_SubmarineAudioState.word = 1;
        else
            g_SubmarineAudioState.word = 0;
    }
    (gSavemap.submarineAudioStateLowByte) = g_SubmarineAudioState.word & 0xff;
    (gSavemap.submarineAudioStateHighByte) = (g_SubmarineAudioState.word >> 8) & 0xff;
    g_EnginePreviousMode = GAME_MODE_SUBMARINE;
    g_EngineGameMode = GAME_MODE_FIELD;
    Gfx_DebugPrint(
        // STRING: FF7 0x00980f2c
        "----- Submarine Mini Game END -----\n");
}

// Runs the submarine module simulation/render frame. Clears the background and draw pools, then
// updates input, projection and simulation until the frame limiter releases the loop, with an
// immediate single iteration when limiting is disabled. Handles viewport zoom/debug toggling,
// pause audio, the paused quit-selection dialog and confirmed module return. Gates control,
// object, environment and HUD updates with pause/end-state and render-frame flags; advances the
// quantized millisecond timer except while paused or debug-frozen. Checks health, elapsed limit
// and objective counts in sequence, so later success checks override earlier failure codes, then
// starts the corresponding interpolation/audio fade and end countdown. Submits scene geometry and
// HUD when BeginScene succeeds, restores the full viewport for the HUD when needed, optionally
// obtains/releases the debug surface DC for formatted diagnostics, and requests the dispatcher
// callbacks when exit is selected or activity ends.
// FUNCTION: FF7 0x0077df72
void __cdecl Submarine_ModuleFrame(struct GfxEngineContext *ctx)
{
    // The frame's locals in the original's stack order. Three switch temporaries extend this source
    // frame to the original 0x140 bytes.
    struct {
        GameModule module;      /* the field module the quit dialog returns to */
        int textY;
        int textX;
        HDC dc;
        char text[200];         /* one debug line */
        int countdownGauge;     /* the elapsed part of the end countdown, 0..80; not read */
        int result;             /* enum SubmarineResult */
        int frameTicks;         /* the time step in 1/60 s */
        int alertBlink;         /* not read */
        int quitSelected;       /* not read */
        int quitDialogState;
        unsigned short soundCommand;
        unsigned char pad_10a[2];
        int pauseVolume;        /* not read */
        int paused;
        int alarmStart;
        int scene;
        int exitRequested;
        int debugTextEnabled;
        GfxClearColorBgra backgroundColor;
    } v;
    v.exitRequested = 0;
    v.debugTextEnabled = 1;
    v.backgroundColor.r = 0;
    v.backgroundColor.g = 0;
    v.backgroundColor.b = 0;
    v.backgroundColor.a = FLOAT_ONE_BITS;
    GfxSetBackgroundColorCall(&v.backgroundColor, ctx);
    GfxClearCall(1, 1, 1, ctx);
    v.scene = 0;
    ResetFrameDrawPool(ctx);
    ResetRenderPools(ctx);
    if ((g_SubmarineFrameLimiterEnabled) == 0) {
        (g_SubmarineFrameOnTime) = 0;
        (g_SubmarineActiveFlag) = 1;
    } else
        Submarine_FrameRateLimit(ctx);
    while ((g_SubmarineFrameOnTime) == 0) {
        ReadTimestampCounter(&g_SubmarineFrameTimestamp);
        Input_Update(0);
        SetProjectionOffsetAndRebuild(g_SubmarineScreenShake.projectionOffsetX, g_SubmarineScreenShake.projectionOffsetY);
        if ((g_SubmarineGameRunning) != 0) {
            /* PORT(input): the PC's debug keys are gone (no keyboard on the 3DS): '-' and '=' shrank and
             * grew the 640x480 viewport, F2 toggled SUBMARINE_FLAG_DEBUG_WIREFRAME. */
            GfxSetViewportRect((g_SubmarineViewportLeft), (g_SubmarineViewportTop), (g_SubmarineViewportWidth), (g_SubmarineViewportHeight), ctx);
            if (!((g_SubmarineControlFlags) & SUBMARINE_CTRL_ENDED)) {
                v.alarmStart = 0;
                if (!((g_SubmarineControlFlags) & SUBMARINE_CTRL_PAUSED) && (g_SubmarineAlarmActive) == 0)
                    v.alarmStart = 1;
                if (v.alarmStart) {
                    (g_SubmarineAlarmActive) = 1;
                    SoundDispatchCommand(SOUND_SFX_PLAY_CH1, 0x40, 0x195, 0, 0, 0, 0, 0, 0);
                    (g_SubmarineFadeStep) = 0;
                    g_SubmarineHudScrollPos = 16;
                }
            }
            if (!((g_SubmarineControlFlags) & SUBMARINE_CTRL_ENDED) && Input_GetPressed(INPUT_START)) {
                v.pauseVolume = 4;
                v.soundCommand = SOUND_PAUSE_ALL;
                v.paused = 0;
                (g_SubmarineControlFlags) ^= SUBMARINE_CTRL_PAUSED;
                v.paused = (g_SubmarineControlFlags) & SUBMARINE_CTRL_PAUSED;
                if (!v.paused) {
                    v.soundCommand = SOUND_RESUME_ALL;
                    v.pauseVolume = 0;
                }
                (g_SubmarineGameState) = SUBMARINE_HUD_PAUSE_BANNER | SUBMARINE_HUD_PAUSE_HELP;
                SoundDispatchCommand(v.soundCommand, 0, 0, 0, 0, 0, 0, 0, 0);
                switch (v.soundCommand) {
                case SOUND_PAUSE_ALL:
                    MusicWavePause();
                    SfxStopCachedBuffer(0x243);
                    break;
                case SOUND_RESUME_ALL:
                    MusicWaveResume();
                    SfxResumeCachedBuffer(0x243);
                    break;
                }
                (g_SubmarineControlFlags) &= ~12;
            }
            if (g_SubmarineMissionId != 0 && ((g_SubmarineControlFlags) & SUBMARINE_CTRL_PAUSED) && Input_GetPressed(INPUT_SELECT)) {
                v.quitSelected = 0;
                v.quitDialogState = 5;
                (g_SubmarineControlFlags) ^= SUBMARINE_CTRL_QUIT_DIALOG;
                (g_SubmarineControlFlags) &= ~8;
                Submarine_SetSwapQuadSelection(0);
                if (!((g_SubmarineControlFlags) & SUBMARINE_CTRL_QUIT_DIALOG)) {
                    v.quitSelected = 1;
                    v.quitDialogState = 4;
                }
                switch (v.quitDialogState) {
                case SUBMARINE_QUIT_DIALOG_CANCEL:
                    (g_SubmarineGameState) = SUBMARINE_HUD_QUIT_PROMPT;
                    break;
                case SUBMARINE_QUIT_DIALOG_CONFIRM:
                    (g_SubmarineGameState) = SUBMARINE_HUD_PAUSE_BANNER | SUBMARINE_HUD_PAUSE_HELP;
                    break;
                }
            }
            if (((g_SubmarineControlFlags) & (SUBMARINE_CTRL_PAUSED | SUBMARINE_CTRL_QUIT_DIALOG)) == (SUBMARINE_CTRL_PAUSED | SUBMARINE_CTRL_QUIT_DIALOG)) {
                if (Input_GetPressed(INPUT_LEFT) | Input_GetPressed(INPUT_RIGHT) | Input_GetPressed(INPUT_CIRCLE)) {
                    SfxPlayCachedBuffer(1, 0x40, 0x7f, 0);
                    if (Input_GetPressed(INPUT_LEFT))
                        (g_SubmarineControlFlags) |= SUBMARINE_CTRL_QUIT_CONFIRM;
                    else if (Input_GetPressed(INPUT_RIGHT))
                        (g_SubmarineControlFlags) &= ~8;
                    else if (Input_GetPressed(INPUT_CIRCLE)) {
                        if ((g_SubmarineControlFlags) & SUBMARINE_CTRL_QUIT_CONFIRM) {
                            g_SubmarineResultCode = SUBMARINE_RESULT_QUIT;
                            v.exitRequested = 1;
                        } else {
                            (g_SubmarineControlFlags) &= ~12;
                            (g_SubmarineGameState) = SUBMARINE_HUD_PAUSE_BANNER | SUBMARINE_HUD_PAUSE_HELP;
                        }
                    }
                    Submarine_SetSwapQuadSelection((g_SubmarineControlFlags) & SUBMARINE_CTRL_QUIT_CONFIRM);
                }
            }
            if (!((g_SubmarineControlFlags) & SUBMARINE_CTRL_PAUSED)) {
                (g_SubmarineGameState) &= ~2;
                (g_SubmarineGameState) &= ~4;
                (g_SubmarineGameState) &= ~1;
                Submarine_UpdatePlayerControls();
            }
            Submarine_RebuildViewTransform();
            SetGeomScreen(g_SubmarineState.geomScreen);
            if ((g_SubmarineActiveFlag))
                Submarine_DrawVerticalSliceQuads();
            g_SubmarineTriangleColorBuffer.posX = g_SubmarineState.player.posX >> 12;
            (g_SubmarineTriangleColorBuffer.posY) = g_SubmarineState.player.posY >> 12;
            (g_SubmarineTriangleColorBuffer.posZ) = g_SubmarineState.player.posZ >> 12;
            g_SubmarineRenderBatchState = g_SubmarineState.player.angle;
            g_SubmarineRenderBatchYawAngle = g_SubmarineState.player.yaw;
            g_SubmarineTriangleBatchCount = g_SubmarineState.player.roll;
            if ((g_SubmarineActiveFlag))
                Submarine_EmitObjectTriangleBatch((struct SubmarineAngleSet *)g_SubmarineState.modelDescriptor);
            if (!((g_SubmarineControlFlags) & (SUBMARINE_CTRL_PAUSED | SUBMARINE_CTRL_ENDED)))
                Submarine_UpdateMotionAndCollision();
            SetRotMatrix(&g_SubmarineViewMatrix);
            SetTransMatrix(&g_SubmarineViewMatrix);
            if (!((g_SubmarineControlFlags) & SUBMARINE_CTRL_PAUSED))
                Submarine_StepGridCellHeights();
            if ((g_SubmarineActiveFlag)) {
                Submarine_BuildCameraGridBatches();
                Submarine_EmitRadialBandTerrainBatches();
            }
            Submarine_ComputeRecordPitchYaw();
            SetRotMatrix(&g_SubmarineViewMatrix);
            SetTransMatrix(&g_SubmarineViewMatrix);
            if (!((g_SubmarineControlFlags) & (SUBMARINE_CTRL_PAUSED | SUBMARINE_CTRL_ENDED)))
                Submarine_UpdateObjectRecords();
            Submarine_UpdateActiveFlagRecord();
            if ((g_SubmarineActiveFlag)) {
                Submarine_BuildProjectedStripBatches();
                Submarine_DrawObjectRecords();
            }
            if ((g_SubmarineActiveFlag)) {
                if (!((g_SubmarineControlFlags) & SUBMARINE_CTRL_ENDED))
                    Submarine_DrawFlaggedRecordOutlines();
                if (!((g_SubmarineControlFlags) & (SUBMARINE_CTRL_PAUSED | SUBMARINE_CTRL_ENDED)))
                    Submarine_UpdateRecordFlightStates();
                Submarine_EmitRecordConnectorQuads();
            }
            if (!((g_SubmarineControlFlags) & SUBMARINE_CTRL_PAUSED))
                Submarine_UpdateScreenShake();
            if (!((g_SubmarineControlFlags) & SUBMARINE_CTRL_PAUSED)) {
                if (!((g_SubmarineControlFlags) & SUBMARINE_CTRL_ENDED)) {
                    Submarine_UpdateTorpedoAudio();
                    Submarine_UpdateEnemyAudio();
                }
                Submarine_UpdateHudGauges();
            }
            if ((g_SubmarineActiveFlag) && !((g_SubmarineControlFlags) & SUBMARINE_CTRL_ENDED))
                Submarine_UpdateAlertHudAndAlarm();
            if (g_SubmarineMissionId == 0) {
                if ((g_SubmarineAlertState) == 16)
                    SoundDispatchCommand(SOUND_MUSIC_VOLUME_TRANS, 30, 1, 0, 0, 0, 0, 0, 0);
                if ((g_SubmarineAlertState) == 17)
                    SoundDispatchCommand(SOUND_MUSIC_PLAY, 0x58, 0, 0, 0, 0, 0, 0, 0);
            }
            if (!((g_SubmarineControlFlags) & SUBMARINE_CTRL_ENDED) && (g_SubmarineAlertState) > 17)
                SoundDispatchCommand(SOUND_MUSIC_VOLUME_TRANS, 8, (g_SubmarineHudParams.musicVolume), 0, 0, 0, 0, 0, 0);
            if ((g_SubmarineAlertState) == 17)
                (g_SubmarineEffectActive[0]) = 1;
            if ((g_SubmarineElapsedFrames) >= 0 && (g_SubmarineElapsedFrames) < 240)
                v.alertBlink = (g_SubmarineElapsedFrames) / 16;
            v.frameTicks = ((int)plat_ticks_ms() / 1000) * 60;
            ((g_SubmarineTimeOffsets.baseTime)) = v.frameTicks;
            v.frameTicks -= (g_SubmarineBaseTime);
            if ((g_SubmarineControlFlags) & SUBMARINE_CTRL_PAUSED)
                v.frameTicks = 0;
            if (g_SubmarineFlags & SUBMARINE_FLAG_FREEZE_TIMER)
                v.frameTicks = 0;
            (g_SubmarineTimeOffsets.countdownStep) = v.frameTicks;
            (g_SubmarineElapsedFrames) += v.frameTicks;
            g_SubmarineTimeRemaining = (g_SubmarineTimeLimit) - (g_SubmarineElapsedFrames);
            (g_SubmarineAlertState) = (g_SubmarineElapsedFrames) / 60;
            (g_SubmarineMinutesElapsed) = (g_SubmarineElapsedFrames) / 3600;
            (g_SubmarineBaseTime) = ((g_SubmarineTimeOffsets.baseTime));
            if (!((g_SubmarineControlFlags) & SUBMARINE_CTRL_ENDED)) {
                v.result = SUBMARINE_RESULT_NONE;
                if (g_SubmarineMissionId == 0) {
                    if (g_SubmarineState.player.playerResource <= 0)
                        v.result = SUBMARINE_RESULT_DESTROYED;
                    if ((g_SubmarineElapsedFrames) > (g_SubmarineTimeLimit))
                        v.result = SUBMARINE_RESULT_TIME_UP;
                    if (!((((SubmarineObjectState *)g_SubmarineModelVertexData)->flags) & 3))
                        v.result = SUBMARINE_RESULT_CLEARED;
                    if (g_SubmarineEffectCount1 + g_SubmarineActiveSlotCount >= g_SubmarineEffectCount0)
                        v.result = SUBMARINE_RESULT_CLEARED;
                    if (g_SubmarineEffectCount1 >= g_SubmarineEffectCount0)
                        v.result = SUBMARINE_RESULT_CLEARED;
                } else {
                    if (g_SubmarineState.player.playerResource <= 0)
                        v.result = SUBMARINE_RESULT_DESTROYED;
                    if ((g_SubmarineElapsedFrames) > (g_SubmarineTimeLimit))
                        v.result = SUBMARINE_RESULT_TIME_UP;
                    if (g_SubmarineEffectCount1 + g_SubmarineActiveSlotCount >= g_SubmarineEffectCount0)
                        v.result = SUBMARINE_RESULT_CLEARED;
                }
                g_SubmarineResultCode = v.result;
                if (v.result == SUBMARINE_RESULT_CLEARED)
                    g_SubmarineRemainingTime = g_SubmarineTimeRemaining;
                else
                    g_SubmarineRemainingTime = 0;
                switch (v.result) {
                case SUBMARINE_RESULT_DESTROYED:
                    (g_SubmarineScreenShake.accumulator) += (g_SubmarineHudOffset) * 2;
                    g_SubmarineHudOrigin = -16;
                    (g_SubmarineGameState) = SUBMARINE_HUD_SCREEN_TINT | SUBMARINE_HUD_MISSION_FAILED;
                    (g_SubmarineGameState) &= ~0x20;
                    (g_SubmarineGameState) &= ~8;
                    Submarine_StartStateLerp16();
                    (g_SubmarineEffectActive[0]) = 0;
                    SoundDispatchCommand(SOUND_SFX_ALL_VOLUME_TRANS, 300, 0, 0, 0, 0, 0, 0, 0);
                    SoundDispatchCommand(SOUND_MUSIC_VOLUME_TRANS, 300, 0, 0, 0, 0, 0, 0, 0);
                    (g_SubmarineControlFlags) |= SUBMARINE_CTRL_ENDED;
                    break;
                case SUBMARINE_RESULT_TIME_UP:
                    (g_SubmarineGameState) = SUBMARINE_HUD_SCREEN_TINT | SUBMARINE_HUD_TIME_UP;
                    (g_SubmarineGameState) &= ~8;
                    (g_SubmarineGameState) &= ~0x10;
                    Submarine_StartStateLerp16();
                    (g_SubmarineEffectActive[0]) = 0;
                    SoundDispatchCommand(SOUND_SFX_ALL_VOLUME_TRANS, 300, 0, 0, 0, 0, 0, 0, 0);
                    SoundDispatchCommand(SOUND_MUSIC_VOLUME_TRANS, 300, 0, 0, 0, 0, 0, 0, 0);
                    (g_SubmarineControlFlags) |= SUBMARINE_CTRL_ENDED;
                    break;
                case SUBMARINE_RESULT_CLEARED:
                    (g_SubmarineGameState) = SUBMARINE_HUD_MISSION_COMPLETE;
                    (g_SubmarineGameState) &= ~0x100;
                    (g_SubmarineGameState) &= ~0x20;
                    (g_SubmarineGameState) &= ~0x10;
                    Submarine_StartStateLerp16();
                    (g_SubmarineEffectActive[0]) = 0;
                    SoundDispatchCommand(SOUND_SFX_ALL_VOLUME_TRANS, 300, 0, 0, 0, 0, 0, 0, 0);
                    SoundDispatchCommand(SOUND_MUSIC_VOLUME_TRANS, 300, 0, 0, 0, 0, 0, 0, 0);
                    (g_SubmarineControlFlags) |= SUBMARINE_CTRL_ENDED;
                    break;
                }
            } else {
                (g_SubmarineCountdown) -= (g_SubmarineTimeOffsets.countdownStep);
                if ((g_SubmarineCountdown) <= 0)
                    (g_SubmarineGameRunning) = 0;
                if (g_SubmarineMissionId == 0) {
                    if (g_SubmarineResultCode == SUBMARINE_RESULT_TIME_UP && (g_SubmarineCountdown) <= 450) {
                        (g_SubmarineGameState) = SUBMARINE_HUD_MISSION_FAILED;
                        (g_SubmarineGameState) &= ~8;
                        (g_SubmarineGameState) &= ~0x20;
                    }
                } else {
                    if ((g_SubmarineCountdown) <= 600) {
                        Submarine_UpdateTwoDigitHudCounter();
                        (g_SubmarineGameState) |= SUBMARINE_HUD_TARGET_TALLY;
                        (g_SubmarineGameState) &= ~0x10;
                        (g_SubmarineGameState) &= ~8;
                        (g_SubmarineGameState) &= ~0x20;
                    }
                    if ((g_SubmarineCountdown) <= 450) {
                        Submarine_UpdateFiveDigitHudCounter();
                        (g_SubmarineGameState) |= SUBMARINE_HUD_SCORE_PANEL;
                        (g_SubmarineGameState) &= ~0x10;
                        (g_SubmarineGameState) &= ~8;
                        (g_SubmarineGameState) &= ~0x20;
                    }
                }
                if (g_SubmarineMissionId != 0) {
                    v.countdownGauge = 1200 - (g_SubmarineCountdown);
                    v.countdownGauge = v.countdownGauge * 80 / 1200;
                } else {
                    v.countdownGauge = 900 - (g_SubmarineCountdown);
                    v.countdownGauge = v.countdownGauge * 80 / 900;
                }
            }
        } else
            v.exitRequested = 1;
        if ((g_SubmarineFrameLimiterEnabled) == 0) {
            (g_SubmarineFrameOnTime) = 1;
            (g_SubmarineActiveFlag) = 1;
        } else
            Submarine_FrameRateLimit(ctx);
        if ((g_SubmarineActiveFlag) != 0 && (g_SubmarineFrameLimiterEnabled) != 0)
            (g_SubmarineActiveFlag) = 0;
    }
    if (((int (__cdecl *)(int scene, int context))Gfx_BeginSceneCall)(v.scene, (int)ctx)) { /* reads eax after a void call, as the original does */
        Gfx_BeginSortedDrawFrame(ctx);
        Gfx_ResetNodeList(ctx);
        Submarine_EmitGridBatchesByMode(ctx);
        Submarine_EmitStripBatchList(ctx);
        Submarine_DrawFixedBatchPass(ctx);
        Submarine_DrawScenePassBatches(ctx);
        Submarine_DrawRecordQuadPass(ctx);
        if ((g_SubmarineRenderMode) == MAIN_GRAPHICS_MODE_640X480 && (g_SubmarineViewportHeight) < 480)
            GfxSetViewportRect(0, 0, 640, 480, ctx);
        Submarine_DrawHud();
        Submarine_EmitHudRenderObjects(ctx);
        Gfx_EndSceneCall(ctx);
        (g_SubmarineActiveFlag) = 1;
    }
    if (ctx->minimized == 0 && ctx->backSurface != 0 && 1) {
        v.dc = 0; /* PORT-STUB(minigame): no GDI device context on the 3DS; App_DrawDebugTextGdi gets a null DC. */
        if (v.debugTextEnabled && v.dc != 0) { /* dc is never set on the 3DS, so the debug overlay is skipped */
            v.textX = 0;
            v.textY = 0;
            if (g_SubmarineFlags & SUBMARINE_FLAG_DEBUG_ROT_INC) {
                sprintf(v.text,
                        // STRING: FF7 0x00980f54
                        "fps: %.2f", ctx->fps);
                App_DrawDebugTextGdi(v.textX, 464, v.text, v.dc);
            }
            if (g_SubmarineFlags & SUBMARINE_FLAG_DEBUG_ROT_DEC) {
                sprintf(v.text,
                        // STRING: FF7 0x00980f60
                        "pos: (%i, %i, %i)  rot: (%i, %i, %i)  dir: (%i, %i, %i)", g_SubmarineState.player.posX, g_SubmarineState.player.posY, g_SubmarineState.player.posZ, g_SubmarineState.player.angle, g_SubmarineState.player.yaw, g_SubmarineState.player.roll, g_SubmarineState.directionX, g_SubmarineState.directionY, g_SubmarineState.directionZ);
                App_DrawDebugTextGdi(v.textX, v.textY, v.text, v.dc);
                v.textY += 16;
                sprintf(v.text,
                        // STRING: FF7 0x00980f98
                        "up: (%i, %i, %i)  right: (%i, %i, %i)  grid pos: (x: %i, z: %i)", (g_SubmarineState.probeOffsetX), (g_SubmarineState.probeOffsetY), (g_SubmarineState.probeOffsetZ), g_SubmarineState.rightBasisX, g_SubmarineState.rightBasisY, g_SubmarineState.rightBasisZ, ((g_SubmarineState.player.posX >> 12) + 2048) >> 6, ((g_SubmarineState.player.posZ >> 12) + 2048) >> 6);
                App_DrawDebugTextGdi(v.textX, v.textY, v.text, v.dc);
                v.textY += 16;
                sprintf(v.text,
                        // STRING: FF7 0x00980fd8
                        "cam offset: %i", g_SubmarineState.camOffset);
                App_DrawDebugTextGdi(450, 464, v.text, v.dc);
            }
            if (g_SubmarineFlags & SUBMARINE_FLAG_DEBUG_STEP) {
                sprintf(v.text,
                        // STRING: FF7 0x00980fe8
                        "cam rot: (%i, %i, %i)", g_SubmarineState.camRotX, g_SubmarineState.camRotY, g_SubmarineState.camRotZ);
                App_DrawDebugTextGdi(v.textX, v.textY, v.text, v.dc);
            }
        }
        Gfx_StatsClearRecord(ctx->statsRecord);
    }
    if (v.exitRequested) {
        GetActiveModule(&v.module, ctx);
        v.module.frame = GameModeDispatcher_Frame;
        v.module.enter = GameModeDispatcher_Enter;
        v.module.exit = GameModeDispatcher_Exit;
        v.module.onMouse = App_OnMouseMessage;
        v.module.onKey = App_OnKeyMessage;
        RequestModuleSwitch(&v.module, ctx);
    }
}
/* Reseeds random state and installs submarine view transformation matrix. */
// FUNCTION: FF7 0x0077f0e2
void __cdecl Submarine_ReseedAndInstallViewMatrix(void)
{
    srand(rand());
    g_SubmarineUpVectorX = g_SubmarineState.hudVector;
    g_SubmarineUpVectorY = g_SubmarineState.hudScalarA;
    g_SubmarineUpVectorZ = g_SubmarineState.hudScalarB;
    SetRotMatrix(&g_SubmarineViewPad);
    SetTransMatrix(&g_SubmarineViewPad);
}
// Loads one submarine level into the working tables; called by Submarine_ModuleEnter with the
// level selector it read from the savemap (g_SubmarineMissionId). Selector 0 uses level
// block 5, 1 block 4, and so on to 5, which uses block 0. For that block it builds the terrain
// grid records and grid heights from the 64 x 64 map, fills the working route table from the
// block's route table (Submarine_FillRouteRecordTable) and copies the block's twelve actor
// definitions into the object records (Submarine_CopyObjectRecordTable). Any other selector
// loads nothing and leaves the tables as they were. Then normalises two level parameters:
// g_SubmarineWorkingLevelParams[2] is clamped to 0..15 (else 0) and shifted left by 18 (one grid
// unit of 64 in 20.12 fixed point), and [1] is clamped to 0..15 (else 0).
// FUNCTION: FF7 0x0077f131
void __cdecl Submarine_SelectSubmarineDataBlocks(char levelId)
{
    int paramOne;
    int paramTwo;

    switch (*(int *)&levelId & 0xFF) {
    case SUBMARINE_LEVEL_STORY:
        Submarine_BuildGridRecordsFromCharGrid(&g_SubmarineLevel5Map);
        Submarine_InitGridHeightsFromBytes((int)&g_SubmarineLevel5Map);
        Submarine_FillRouteRecordTable((struct SubmarineRouteRecord *)&g_SubmarineWorkingLevelRouteTable, 0);
        Submarine_CopyObjectRecordTable((struct SubmarineObjectRecord *)&g_SubmarineLevel5Record.actors);
        break;
    case SUBMARINE_LEVEL_1:
        Submarine_BuildGridRecordsFromCharGrid(&g_SubmarineLevel4Map);
        Submarine_InitGridHeightsFromBytes((int)&g_SubmarineLevel4Map);
        Submarine_FillRouteRecordTable((struct SubmarineRouteRecord *)&g_SubmarineWorkingLevelRouteTable, 1);
        Submarine_CopyObjectRecordTable((struct SubmarineObjectRecord *)&g_SubmarineLevel4Record.actors);
        break;
    case SUBMARINE_LEVEL_2:
        Submarine_BuildGridRecordsFromCharGrid(&g_SubmarineLevel3Map);
        Submarine_InitGridHeightsFromBytes((int)&g_SubmarineLevel3Map);
        Submarine_FillRouteRecordTable((struct SubmarineRouteRecord *)&g_SubmarineWorkingLevelRouteTable, 2);
        Submarine_CopyObjectRecordTable((struct SubmarineObjectRecord *)&g_SubmarineLevel3Record.actors);
        break;
    case SUBMARINE_LEVEL_3:
        Submarine_BuildGridRecordsFromCharGrid(&g_SubmarineLevel2Map);
        Submarine_InitGridHeightsFromBytes((int)&g_SubmarineLevel2Map);
        Submarine_FillRouteRecordTable((struct SubmarineRouteRecord *)&g_SubmarineWorkingLevelRouteTable, 3);
        Submarine_CopyObjectRecordTable((struct SubmarineObjectRecord *)&g_SubmarineLevel2Record.actors);
        break;
    case SUBMARINE_LEVEL_4:
        Submarine_BuildGridRecordsFromCharGrid(&g_SubmarineLevel1Map);
        Submarine_InitGridHeightsFromBytes((int)&g_SubmarineLevel1Map);
        Submarine_FillRouteRecordTable((struct SubmarineRouteRecord *)&g_SubmarineWorkingLevelRouteTable, 4);
        Submarine_CopyObjectRecordTable((struct SubmarineObjectRecord *)&g_SubmarineLevel1Record.actors);
        break;
    case SUBMARINE_LEVEL_5:
        Submarine_BuildGridRecordsFromCharGrid(&g_SubmarineLevel0Map);
        Submarine_InitGridHeightsFromBytes((int)&g_SubmarineLevel0Map);
        Submarine_FillRouteRecordTable((struct SubmarineRouteRecord *)&g_SubmarineWorkingLevelRouteTable, 5);
        Submarine_CopyObjectRecordTable((struct SubmarineObjectRecord *)&g_SubmarineLevel0Record.actors);
    }
    paramTwo = g_SubmarineWorkingLevelParams[2];
    if (paramTwo < 0 || paramTwo > 15) {
        paramTwo = 0;
    }
    paramTwo <<= 6;
    paramTwo <<= 12;
    g_SubmarineWorkingLevelParams[2] = paramTwo;
    paramOne = g_SubmarineWorkingLevelParams[1];
    if (paramOne < 0 || paramOne > 15) {
        paramOne = 0;
    }
    g_SubmarineWorkingLevelParams[1] = paramOne;
}
// Switches the engine to the submarine minigame with a level selector; no code calls it by name.
// Stores the selector (anything above 5 becomes 5) in g_SubmarineMissionId, reads the
// active module record, puts Submarine_ModuleFrame, Submarine_ModuleEnter and
// Submarine_ModuleExit in it, clears two more words (the submarine has no mouse or keyboard
// handler) and requests the module switch. The selector does not survive the switch:
// Submarine_ModuleEnter overwrites g_SubmarineMissionId with the savemap byte
// (gSavemap.submarineMissionId) before it uses it.
// FUNCTION: FF7 0x0077f324
void __cdecl Submarine_RequestModuleSwitchWithSelector(int selector)
{
    int flags;
    GfxEngineContext *ctx;
    int reserved;
    int exit;
    int frame;
    int moduleInfo[2];
    int enterCallback;

    ctx = GetEngineContext();
    if ((selector & 0xFF) > 5) {
        g_SubmarineMissionId = 5;
    } else {
        g_SubmarineMissionId = selector;
    }
    GetActiveModule((GameModule *)(moduleInfo), ctx);
    frame = (int)Submarine_ModuleFrame;
    enterCallback = (int)Submarine_ModuleEnter;
    exit = (int)Submarine_ModuleExit;
    reserved = 0;
    flags = 0;
    RequestModuleSwitch((GameModule *)(moduleInfo), ctx);
}
/* Sends sound driver initialization and playback sequence for submarine minigame. */
// FUNCTION: FF7 0x0077f398
void __cdecl Submarine_SendSoundSetupSequence(unsigned char mode)
{
    SoundDispatchCommand(SOUND_MUSIC_VOLUME, 1, 0, 0, 0, 0, 0, 0, 0);
    SoundDispatchCommand(SOUND_SFX_CH1_VOLUME, 0x7E, 0, 0, 0, 0, 0, 0, 0);
    SoundDispatchCommand(SOUND_SFX_CH2_VOLUME, 1, 0, 0, 0, 0, 0, 0, 0);
    SoundDispatchCommand(SOUND_SFX_CH3_VOLUME, 1, 0, 0, 0, 0, 0, 0, 0);
    SoundDispatchCommand(SOUND_SFX_CH4_VOLUME, 0x7E, 0, 0, 0, 0, 0, 0, 0);
    SoundDispatchCommand(SOUND_SFX_PLAY_CH2, 0x40, 0x238, 0, 0, 0, 0, 0, 0);
    SoundDispatchCommand(SOUND_SFX_PLAY_CH3, 0x40, 0x230, 0, 0, 0, 0, 0, 0);
}

// Arms the five-channel interpolation that Submarine_StepRecordInterpolation steps, storing a
// start, an end and an end-minus-start delta for each. It snapshots
// g_SubmarineState.rotationStatePointer, g_SubmarineState.currentAngleA, g_SubmarineState.currentAngleB,
// g_SubmarineState.camOffset and g_SubmarineState.currentAngleC into g_SubmarineRecordInterpBaseA onward and sets
// the targets to -0x200, the current value, the current value, 0x2800 and 0x200 respectively; the
// second channel's delta is written as the literal 0x1000 rather than a difference. It then zeroes
// the progress g_SubmarineRecordInterpFraction, sets the per-step increment
// g_SubmarineRecordInterpStep to 0x10 and raises the interpolation-active flag.
// FUNCTION: FF7 0x0077f468
void __cdecl Submarine_StartStateLerp16(void)
{
    int current;
    int target;

    current = g_SubmarineState.rotationStatePointer;
    g_SubmarineRecordInterpBaseA = current;
    target = 0xFFFFFE00;
    g_SubmarineRecordInterpTargetA = target;
    g_SubmarineRecordInterpDeltaA = target - current;
    current = g_SubmarineState.currentAngleA;
    g_SubmarineInterpStartAngleAHigh = current;
    g_SubmarineInterpTargetAngleAHigh = current;
    g_SubmarineInterpDeltaAngleAHigh = 0x1000;
    current = g_SubmarineState.currentAngleB;
    g_SubmarineRecordInterpBaseB = current;
    g_SubmarineRecordInterpTargetB = current;
    g_SubmarineRecordInterpDeltaB = 0;
    current = g_SubmarineState.camOffset;
    g_SubmarineRecordInterpBaseC = current;
    target = 0x2800;
    g_SubmarineRecordInterpTargetC = target;
    g_SubmarineRecordInterpDeltaC = target - current;
    current = g_SubmarineState.geomScreen;
    g_SubmarineRecordInterpBaseD = current;
    target = 0x200;
    g_SubmarineRecordInterpTargetD = target;
    g_SubmarineRecordInterpDeltaD = target - current;
    g_SubmarineRecordInterpFraction = 0;
    g_SubmarineRecordInterpStep = 16;
    g_SubmarineRecordInterpActive = 1;
}

// Resets the submarine minigame for a new run; the first thing Submarine_ModuleEnter does.
// - Frame pacing: the frame interval is the timestamp frequency / 30 minus 10000 ticks (a
//   30 fps frame); clears the frame limiter's on-time flag g_SubmarineFrameOnTime and sets the
//   active flag.
// - Screen layout by UI scaling mode: mode 2 a 640x480 viewport at (0, 0) with the view centre at
//   (320, 270); mode 1 a 320x240 viewport at (160, 120) with the centre at (320, 255); mode 0 a
//   320x240 viewport at (0, 0) with the centre at (160, 135).
// - Clears the game state, flags, audio state, result code and timers; sets the time limit to
//   0x8CA0 (36000) and the countdown to 900 (Submarine_ModuleEnter later replaces both).
// - Copies its local initializers into the working tables: grid buffer words, the model colour
//   mask, an identity and a zero matrix, three axis vectors, the six points and eight triangles
//   of a double pyramid with its point colours, the twelve 0x70-byte object records, the HUD
//   gauge and pitch settings (pitch thresholds 0xA00 and 0xB50), the leading zero/one count
//   tables, and for level blocks 5 down to 0 each block's 64 x 64 map (4,097 bytes), level
//   record (2,048 bytes) and route table (4,096 bytes). This overwrites whatever the data
//   objects held, so their .data contents matter only until the first run.
// - Copies the speed scale table, the four 33-entry lookup tables, the table entries and the
//   player record; sets no torpedoes active, launch offsets 16 and 4 and torpedo speed 16; and
//   copies an 80-byte colour table into g_SubmarineConnectorColor0 and its first 24 bytes into
//   g_SubmarineConnectorColor1.
// FUNCTION: FF7 0x0077f56d
void __cdecl Submarine_InitStateAndTables(void)
{
    GfxEngineContext *p;
    p = GetEngineContext();
    g_SubFrameInterval = p->tscFrequency / 30.0 - 10000.0;
    g_SubmarineFrameOnTime = 0;
    g_SubmarineActiveFlag = 1;
    g_SubmarineRenderMode = GetUiScalingMode();
    switch (g_SubmarineRenderMode) {
    case MAIN_GRAPHICS_MODE_640X480:
        g_SubmarineTargetDims.targetWidth = 640;
        g_SubmarineScreenHeight = 480;
        g_SubmarineTargetDims.targetHeight = 30;
        g_SubmarineViewportCenterX = g_SubmarineTargetDims.targetWidth / 2;
        g_SubmarineViewportCenterY = g_SubmarineScreenHeight / 2 + g_SubmarineTargetDims.targetHeight;
        g_SubmarineViewportLeft = 0;
        g_SubmarineViewportTop = 0;
        g_SubmarineViewportWidth = 640;
        g_SubmarineViewportHeight = 480;
        break;
    case MAIN_GRAPHICS_MODE_320X240_CENTERED:
        g_SubmarineTargetDims.targetWidth = 320;
        g_SubmarineScreenHeight = 240;
        g_SubmarineTargetDims.targetHeight = 15;
        g_SubmarineViewportCenterX = g_SubmarineTargetDims.targetWidth;
        g_SubmarineViewportCenterY = g_SubmarineScreenHeight + g_SubmarineTargetDims.targetHeight;
        g_SubmarineViewportLeft = 160;
        g_SubmarineViewportTop = 120;
        g_SubmarineViewportWidth = 320;
        g_SubmarineViewportHeight = 240;
        break;
    case MAIN_GRAPHICS_MODE_320X240:
        g_SubmarineTargetDims.targetWidth = 320;
        g_SubmarineScreenHeight = 240;
        g_SubmarineTargetDims.targetHeight = 15;
        g_SubmarineViewportCenterX = g_SubmarineTargetDims.targetWidth / 2;
        g_SubmarineViewportCenterY = g_SubmarineScreenHeight / 2 + g_SubmarineTargetDims.targetHeight;
        g_SubmarineViewportLeft = 0;
        g_SubmarineViewportTop = 0;
        g_SubmarineViewportWidth = 320;
        g_SubmarineViewportHeight = 240;
    }
    g_SubmarineGameState = 0;
    g_SubmarineFlags = 0;
    g_SubmarineAudioState.word = 0;
    g_SubmarineResultCode = SUBMARINE_RESULT_NONE;
    g_SubmarineGameRunning = 1;
    g_SubmarineControlFlags = 0;
    g_SubmarineTimerActive = 0;
    g_SubmarineBaseTime = 0;
    (g_SubmarineTimeOffsets.baseTime) = 0;
    g_SubmarineTimeOffsets.countdownStep = 0;
    g_SubmarineAlertState = 0;
    g_SubmarineMinutesElapsed = 0;
    g_SubmarineElapsedFrames = 0;
    g_SubmarineTimeRemaining = 0;
    g_SubmarineTimeLimit = 0x8ca0;
    g_SubmarineCountdown = 900;
    g_SubmarineRemainingTime = 0;
    g_SubmarineModelBoundMinX = -8;
    g_SubmarineModelBoundMaxX = 8;
    g_SubmarineModelBoundMinY = -8;
    g_SubmarineModelBoundMaxY = 8;
    g_SubmarineModelParamA = 896;
    g_SubmarineModelParamB = 0x484;
    {
        SubInitData1 a036 = {{0, 0, 0}};
        SubInitData1 a029 = {{0, 0, 0}};
        SubInitData3 a037 = {{255, 255, 255}};
        Mem_CopyBytesFast(8, &g_SubmarineLargeGridBuffer.initZero_60000, &a036);
        Mem_CopyBytesFast(8, &g_SubmarineLargeGridBuffer.initZero_60008, &a029);
        Mem_CopyBytesFast(4, &g_SubmarineModelColorMask, &a037);
        {
            SubInitData4 a136 = {0x1000, 0, 0, 0, 0x1000, 0, 0, 0, 0x1000, 0, 0, 0};
            SubInitData4 a19 = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
            g_SubmarineState.geomScreen = 128;
            {
                SubInitData6 a27 = {{-0x1000, 0, 0}};
                SubInitData6 a25 = {{0, -0x1000, 0}};
                SubInitData6 a26 = {{0, 0, -0x1000}};
                Mem_CopyBytesFast(30, &g_SubmarineHudAtlasCoords, &a136);
                Mem_CopyBytesFast(30, &g_SubmarineViewPad, &a19);
                Mem_CopyBytesFast(16, &g_SubmarineState.seedVector, &a27);
                Mem_CopyBytesFast(16, &g_SubmarineState.hudVector, &a25);
                Mem_CopyBytesFast(16, &g_SubmarineState.copyVector, &a26);
                g_SubmarineAlarmActive = 0;
                g_SubmarineState.currentBandBase = 512;
                g_SubmarineState.currentBandStep = 512;
                g_SubmarineState.currentBandOffset = 16;
                g_SubmarineAccumulatedOffset = 0;
                {
                    Mem_CopyBytesFast(48, &g_SubmarineOffsetTable, &g_SubmarineOffsetTableInit);
                    Mem_CopyBytesFast(32, &g_SubmarineIndexTable, &g_SubmarineIndexTableInit);
                    Mem_CopyBytesFast(32, &g_SubmarinePointColors, &g_SubmarinePointColorsInit);
                    g_SubmarinePitchThresholdLow = 0xa00;
                    g_SubmarinePitchThresholdHigh = 0xb50;
                    g_SubmarineEffectCount0 = 0;
                    g_SubmarineEffectCount1 = 0;
                    g_SubmarineActiveSlotCount = 0;
                    g_SubmarineSlotTotalWeight = 0;
                    *(int *)&g_SubmarineEffectSlotPad = 0;
                    g_SubmarineEffectActive[0] = 1;
                    {
                        Mem_CopyBytesFast(1344, &g_SubmarineModelVertexData, &g_SubmarineModelVertexDataInit);
                        g_SubmarineHudScale = 96;
                        g_SubmarineHudFlag = 1;
                        g_SubmarineHudParams.musicVolume = 1;
                        g_SubmarineHudClearedWord = 0;
                        g_SubmarineHudScrollPos = 0;
                        g_SubmarineHudBarAnimFrame = 0;
                        g_SubmarineHudBarAnimIndex = 0;
                        g_SubmarineHudValueQuad5Timer = 0;
                        g_SubmarineHudValueQuad1Timer = 0;
                        g_SubmarineHudValueQuad3Timer = 0;
                        g_SubmarineHudParams.screenShakeTimer = 0;
                        g_SubmarineHudRange.pitch = 0x400 /* 90 deg */;
                        g_SubmarineHudRange.max = 0x3e8;
                        g_SubmarineHudOffset = 512;
                        g_SubmarineHudOrigin = -128;
                        g_SubmarineScreenShake.pitchStep = 0x673;
                        g_SubmarineScreenShake.pitchAngle = 0;
                        g_SubmarineScreenShake.yawAngle = 0x623;
                        g_SubmarineScreenShake.rollAngle = 0;
                        g_SubmarineScreenShake.accumulator = 0;
                        g_SubmarineScreenShake.projectionOffsetX = 0;
                        g_SubmarineScreenShake.projectionOffsetY = 0;
                        Bit_InitLeadingZeroCountTable();
                        Bit_InitLeadingOneCountTable();
                        {
                            // clang-format on
                            Mem_CopyBytesFast(4097, &g_SubmarineLevel5Map, &g_SubmarineLevel5MapInit);
                            Mem_CopyBytesFast(2048, &g_SubmarineLevel5Record, &g_SubmarineLevel5RecordInit);
                            Mem_CopyBytesFast(4096, &g_SubmarineLevel5RouteTable, &g_SubmarineLevel5RouteTableInit);
                            {
                                // clang-format on
                                Mem_CopyBytesFast(4097, &g_SubmarineLevel4Map, &g_SubmarineLevel4MapInit);
                                Mem_CopyBytesFast(2048, &g_SubmarineLevel4Record, &g_SubmarineLevel4RecordInit);
                                Mem_CopyBytesFast(4096, &g_SubmarineLevel4RouteTable, &g_SubmarineLevel4RouteTableInit);
                                {
                                    // clang-format on
                                    Mem_CopyBytesFast(4097, &g_SubmarineLevel3Map, &g_SubmarineLevel3MapInit);
                                    Mem_CopyBytesFast(2048, &g_SubmarineLevel3Record, &g_SubmarineLevel3RecordInit);
                                    Mem_CopyBytesFast(4096, &g_SubmarineLevel3RouteTable, &g_SubmarineLevel3RouteTableInit);
                                    {
                                        // clang-format on
                                        Mem_CopyBytesFast(4097, &g_SubmarineLevel2Map, &g_SubmarineLevel2MapInit);
                                        Mem_CopyBytesFast(2048, &g_SubmarineLevel2Record, &g_SubmarineLevel2RecordInit);
                                        Mem_CopyBytesFast(4096, &g_SubmarineLevel2RouteTable, &g_SubmarineLevel2RouteTableInit);
                                        {
                                            // clang-format on
                                            Mem_CopyBytesFast(4097, &g_SubmarineLevel1Map, &g_SubmarineLevel1MapInit);
                                            Mem_CopyBytesFast(2048, &g_SubmarineLevel1Record, &g_SubmarineLevel1RecordInit);
                                            Mem_CopyBytesFast(4096, &g_SubmarineLevel1RouteTable, &g_SubmarineLevel1RouteTableInit);
                                            {
                                                // clang-format on
                                                Mem_CopyBytesFast(4097, &g_SubmarineLevel0Map, &g_SubmarineLevel0MapInit);
                                                Mem_CopyBytesFast(2048, &g_SubmarineLevel0Record, &g_SubmarineLevel0RecordInit);
                                                Mem_CopyBytesFast(4096, &g_SubmarineLevel0RouteTable, &g_SubmarineLevel0RouteTableInit);
                                                {
                                                    SubInitData26 a110 = {{0, 11, -28}, {0x4000, 0, 0, 0}, {0x1000, 0, 0}, {0, 0x1000, 0}, {0, 0, 0x1000}, {0, 0, 0}, {0, 0, 0}, {-341, 0, 0}, {0, 0, 0}, {0, 0, 0}, {-682, 0, 0}, {0, 0, 0}, {0, 0, 256, 0, 0, 0}, {0, 0, 0}, 0, 1, 0, 0, 9, 0, 1, 0, 0, 0, 0};
                                                    Mem_CopyBytesFast(76, &(*(unsigned char *)g_SubmarineState.speedScaleTable), &g_SubmarineSpeedScaleTableInit);
                                                    Mem_CopyBytesFast(66, g_SubmarineState.lookupTableY, &g_SubmarineLookupTableYInit);
                                                    Mem_CopyBytesFast(66, g_SubmarineState.lookupTableX, &g_SubmarineLookupTableXInit);
                                                    Mem_CopyBytesFast(66, g_SubmarineState.lookupTableZ, &g_SubmarineLookupTableZInit);
                                                    Mem_CopyBytesFast(66, g_SubmarineState.batchCountTable, &g_SubmarineBatchCountTableInit);
                                                    Mem_CopyBytesFast(280, &g_SubmarineState.tableEntries[0], &g_SubmarineTableEntriesInit);
                                                    Mem_CopyBytesFast(188, &g_SubmarineState.player, &a110);
                                                    {
                                                        g_SubmarineActiveTorpedoCount = 0;
                                                        g_SubmarineTorpedoLaunchOffsetFactor = 16;
                                                        g_SubmarineTorpedoForwardOffsetFactor = 4;
                                                        g_SubmarineTorpedoInitialSpeed = 16;
                                                        Mem_CopyBytesFast(80, &g_SubmarineConnectorColor0, &g_SubmarineConnectorColorsInit);
                                                        Mem_CopyBytesFast(24, &g_SubmarineConnectorColor1, &g_SubmarineConnectorColorsInit);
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

// Samples elapsed timestamp ticks against g_SubmarineFrameTimestamp and busy-waits until g_SubFrameInterval when
// the elapsed value is at most that interval, then sets the normal-state flag and clears timing
// excess. For an overlong frame records elapsed minus the interval, clears the normal-state flag,
// and adds one to ctx->framesThisSecond. When already outside normal state, permits that
// excess path once via g_SubmarineExcessFlag; a second consecutive excess resets both flags and clears
// the accumulated excess (g_SubmarineAccumFrameTime).
// FUNCTION: FF7 0x0078c9e1
void __cdecl Submarine_FrameRateLimit(struct GfxEngineContext *ctx)
{
    double elapsed;
    Timestamp64 diff64;

    elapsed = 0.0;
    ReadTimestampCounter(&g_SubmarinePrevTimestamp);
    Sub64(&g_SubmarinePrevTimestamp, &g_SubmarineFrameTimestamp, &diff64);
    elapsed = CombineSplitValueToFloat(&diff64);
    if (g_SubmarineFrameOnTime != 0) {
        if (elapsed <= g_SubFrameInterval) {
            while (elapsed < g_SubFrameInterval) {
                ReadTimestampCounter(&g_SubmarinePrevTimestamp);
                Sub64(&g_SubmarinePrevTimestamp, &g_SubmarineFrameTimestamp, &diff64);
                elapsed = CombineSplitValueToFloat(&diff64);
            }
            g_SubmarineFrameOnTime = 1;
            g_SubmarineAccumFrameTime.words[0] = 0;
            g_SubmarineAccumFrameTime.words[1] = 0;
        } else {
            g_SubmarineAccumFrameTime.ticks = elapsed - g_SubFrameInterval;
            g_SubmarineFrameOnTime = 0;
            ctx->framesThisSecond += 1.0;
        }
        g_SubmarineExcessFlag = 0;
    } else {
        if (elapsed <= g_SubFrameInterval) {
            while (elapsed < g_SubFrameInterval) {
                ReadTimestampCounter(&g_SubmarinePrevTimestamp);
                Sub64(&g_SubmarinePrevTimestamp, &g_SubmarineFrameTimestamp, &diff64);
                elapsed = CombineSplitValueToFloat(&diff64);
            }
            g_SubmarineFrameOnTime = 1;
            g_SubmarineAccumFrameTime.words[0] = 0;
            g_SubmarineAccumFrameTime.words[1] = 0;
        } else {
            if (g_SubmarineExcessFlag == 0) {
                g_SubmarineAccumFrameTime.ticks = elapsed - g_SubFrameInterval;
                g_SubmarineFrameOnTime = 0;
                g_SubmarineExcessFlag = 1;
                ctx->framesThisSecond += 1.0;
            } else {
                g_SubmarineFrameOnTime = 1;
                g_SubmarineExcessFlag = 0;
                g_SubmarineAccumFrameTime.words[0] = 0;
                g_SubmarineAccumFrameTime.words[1] = 0;
            }
        }
    }
}
} /* extern "C" */

// clang-format off
// GLOBAL: FF7 0x0098a1a8
SubInitData13 g_SubmarineModelVertexDataInit EXE_DATA;
// GLOBAL: FF7 0x00981000
char g_SubmarineLevel5MapInit[4097] EXE_DATA;
// GLOBAL: FF7 0x00997f18
SubInitData17 g_SubmarineLevel5RecordInit EXE_DATA;
// GLOBAL: FF7 0x00998718
SubInitData18 g_SubmarineLevel5RouteTableInit EXE_DATA;
// GLOBAL: FF7 0x00982004
char g_SubmarineLevel4MapInit[4097] EXE_DATA;
// GLOBAL: FF7 0x00995710
SubInitData17 g_SubmarineLevel4RecordInit EXE_DATA;
// GLOBAL: FF7 0x00995f10
SubInitData18 g_SubmarineLevel4RouteTableInit EXE_DATA;
// GLOBAL: FF7 0x00983008
char g_SubmarineLevel3MapInit[4097] EXE_DATA;
// GLOBAL: FF7 0x00992f08
SubInitData17 g_SubmarineLevel3RecordInit EXE_DATA;
// GLOBAL: FF7 0x00993708
SubInitData19 g_SubmarineLevel3RouteTableInit EXE_DATA;
// GLOBAL: FF7 0x0098400c
char g_SubmarineLevel2MapInit[4097] EXE_DATA;
// GLOBAL: FF7 0x00990700
SubInitData17 g_SubmarineLevel2RecordInit EXE_DATA;
// GLOBAL: FF7 0x00990f00
SubInitData20 g_SubmarineLevel2RouteTableInit EXE_DATA;
// GLOBAL: FF7 0x00985010
char g_SubmarineLevel1MapInit[4097] EXE_DATA;
// GLOBAL: FF7 0x0098def8
SubInitData17 g_SubmarineLevel1RecordInit EXE_DATA;
// GLOBAL: FF7 0x0098e6f8
SubInitData21 g_SubmarineLevel1RouteTableInit EXE_DATA;
// GLOBAL: FF7 0x00986014
char g_SubmarineLevel0MapInit[4097] EXE_DATA;
// GLOBAL: FF7 0x0098b6f0
SubInitData17 g_SubmarineLevel0RecordInit EXE_DATA;
// GLOBAL: FF7 0x0098bef0
SubInitData21 g_SubmarineLevel0RouteTableInit EXE_DATA;
// GLOBAL: FF7 0x00987100
SubInitData23 g_SubmarineLookupTableYInit EXE_DATA;
// GLOBAL: FF7 0x00987148
SubInitData23 g_SubmarineLookupTableXInit EXE_DATA;
// GLOBAL: FF7 0x00987190
SubInitData23 g_SubmarineLookupTableZInit EXE_DATA;
// GLOBAL: FF7 0x009871d8
SubInitData23 g_SubmarineBatchCountTableInit EXE_DATA;
// GLOBAL: FF7 0x00987220
SubInitData25 g_SubmarineTableEntriesInit EXE_DATA;
// GLOBAL: FF7 0x009870b0
SubInitData22 g_SubmarineSpeedScaleTableInit EXE_DATA;
// GLOBAL: FF7 0x00987408
SubInitData7 g_SubmarineOffsetTableInit EXE_DATA;
// GLOBAL: FF7 0x00987438
SubInitData8 g_SubmarineIndexTableInit EXE_DATA;
// GLOBAL: FF7 0x00987458
SubInitData9 g_SubmarinePointColorsInit EXE_DATA;
// GLOBAL: FF7 0x00987478
SubInitData27 g_SubmarineConnectorColorsInit EXE_DATA;
// clang-format on
