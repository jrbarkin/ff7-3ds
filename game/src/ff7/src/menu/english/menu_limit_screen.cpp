// src/ff7/src/menu/english/menu_limit_screen.cpp
// Original: unknown (no retail __FILE__ path names this TU)
// Contents: The Limit menu screen: its setup, per-frame drawing and input in both scales, the
//   header block for the selected party member, and a rebuild of the party's limit records.
/* C++ TU (retail .cpp); extern "C" keeps C symbol linkage. */
#include "ff7/enums/battle.h"
#include "ff7/types/menu.h"
#include "lib/types/graphics.h"
#include "lib/enums/file.h"
#include "lib/enums/sound.h"
#include <string.h>
#include <stdlib.h>
#include "ff7/api/battle.h"
#include "ff7/api/menu.h"
#include "lib/api/graphics.h"
#include "lib/api/file.h"
#include "lib/api/sound.h"
#include "ff7/savemap.h"
#include "ff7/enums/menu.h"
#include "ff7/enums/main.h"
extern "C" {

struct EnglishWindowFrame;

#pragma intrinsic(abs, memcpy, memset)

// clang-format off
// The Limit menu's texts (the 36-byte LEVEL 1..4 records, Set, the confirmation and help lines).
// Text: "LEVEL 1" "LEVEL 2" "LEVEL 3" "LEVEL 4" "Set BREAK LEVEL." "Set" "Check"
//       "To change BREAK LEVEL," "it will begin from Limit Point 0." "Change BREAK LEVEL?" "Yes"
//       "No" "Limit set!" "Sele"
// GLOBAL: FF7 0x0091f4d8
unsigned char g_LimitMenuTexts[472] EXE_DATA;
// GLOBAL: FF7 0x0091f6b0
unsigned char g_LimitMenuDescs[3624] EXE_DATA;
// GLOBAL: FF7 0x009204d8
int g_LimitMenuActivePane = (-1);
// GLOBAL: FF7 0x009204e0
EnglishWindowFrame g_LimitMenuFrames2x[4] EXE_DATA;
// GLOBAL: FF7 0x00920500
EnglishWindowFrame g_LimitMenuFrames1x[4] EXE_DATA;
// GLOBAL: FF7 0x00dca190
struct EnglishWindowFrame *g_LimitMenuFrames = 0;
unsigned char g_bssPad_00dca194[4] = {0};
// GLOBAL: FF7 0x00dca198
MenuCursor g_LimitMenuCursor1 = {0};
// GLOBAL: FF7 0x00dca1d0
MenuCursor g_LimitMenuCursor2 = {0};
// GLOBAL: FF7 0x00dca208
int g_LimitMenuSelect = 0;
// GLOBAL: FF7 0x00dca20c
int g_LimitMenuSelectPrev = 0;
unsigned char g_bssPad_00dca210[48] = {0};
// GLOBAL: FF7 0x00dca240
int g_LimitMenuAttack = 0;
// GLOBAL: FF7 0x00dca244
int g_LimitMenuAttackPrev = 0;
unsigned char g_bssPad_00dca248[48] = {0};
// GLOBAL: FF7 0x00dca278
int g_LimitMenuConfirm = 0;
// GLOBAL: FF7 0x00dca27c
int g_LimitMenuConfirmPrev = 0;
unsigned char g_bssPad_00dca280[328] = {0};
// GLOBAL: FF7 0x00dca3c8
int g_LimitMenuPartySlot = 0;
unsigned char g_bssPad_00dca3cc[4] = {0};
// clang-format on

// clang-format off
#define g_LimitMenuDescBlock (&g_LimitMenuDescs[36])
// clang-format on

/*
 * Initializes the two cursors and the active pane, copies the party slot, and picks the 2x or 1x
 * frame table by g_MenuIsSmallViewport320x240.
 */
// FUNCTION: FF7 0x007020a0
void __cdecl Menu_LimitScreenInit(int arg)
{
    MenuCursor_Init(&g_LimitMenuCursor1, 0, 0, 2, 2, 0, 0, 2, 2, 0, 0, 1, 1, 0,
                    0);
    MenuCursor_Init(&g_LimitMenuCursor2, 0, 0, 2, 1, 0, 0, 2, 1, 0, 0, 1, 0, 0,
                    0);
    g_LimitMenuActivePane = MENU_LIMIT_STATE_COMMAND_BAR;
    g_LimitMenuPartySlot = g_MenuPartyMemberIndex;
    if (g_MenuIsSmallViewport320x240 != 1) {
        g_LimitMenuFrames = g_LimitMenuFrames2x;
    } else {
        g_LimitMenuFrames = g_LimitMenuFrames1x;
    }
}

/*
 * Draws and controls the Limit menu in both UI scales. Derives availability for
 * four levels from three learned-attack mask bits each, displays learned attack
 * names and descriptions, and handles browsing, party-member changes, attack
 * inspection and a two-choice level-change confirmation.
 */
// FUNCTION: FF7 0x0070212a
void __cdecl Menu_LimitScreenFrame(unsigned int frameCounter)
{
    struct {
        unsigned char *attacks;
        int count;
        int row;
        int column;
        int attack;
        unsigned char available[4];
        int colour;
    } v; /* Stack frame layout: see FRAME UNION in lib/codegen.h. */
#define LIMIT_ACTOR (g_CharIdToSaveSlot[gSavemap.party[g_LimitMenuPartySlot]])
#define LIMIT_MASK (gSavemap.chars[LIMIT_ACTOR].limits)
#define LIMIT_SELECT ((int *)&g_LimitMenuSelect)
#define LIMIT_ATTACK ((int *)&g_LimitMenuAttack)
#define LIMIT_CONFIRM ((int *)&g_LimitMenuConfirm)
    for (v.column = 0; v.column < 4; v.column++) {
        v.available[v.column] = 0;
        for (v.row = 0; v.row < 3; v.row++) {
            if (LIMIT_MASK & (1 << (v.column * 3 + v.row)))
                v.available[v.column] = 1;
        }
    }
    v.attacks = g_LimitMenuDescBlock;
    if (g_MenuIsSmallViewport320x240 != 1) {
        Menu_DrawCommandWindow2x(g_MenuModuleId);
        if (Menu_GetPhase() == 0) {
            switch (g_LimitMenuActivePane) {
            case MENU_LIMIT_STATE_SET_SELECT_LEVEL:
                if (frameCounter & 2)
                    Menu_DrawMoreTextArrow2x(g_LimitMenuCursor2.col * 80 + 293, 84, 0.1f);
                Menu_DrawMoreTextArrow2x(g_LimitMenuCursor1.col * 292,
                                    g_LimitMenuFrames[1].y + 81 + g_LimitMenuCursor1.row * 137, 0.1f);
                Menu_DrawEncodedString2x(42, g_LimitMenuFrames[1].y + 13, &g_LimitMenuTexts[0x90], 7, 0.1f);
                break;
            case MENU_LIMIT_STATE_COMMAND_BAR:
                Menu_DrawMoreTextArrow2x(g_LimitMenuCursor2.col * 80 + 293, 84, 0.1f);
                break;
            case MENU_LIMIT_STATE_CHECK_SELECT_LEVEL:
                if (frameCounter & 2)
                    Menu_DrawMoreTextArrow2x(g_LimitMenuCursor2.col * 80 + 293, 84, 0.1f);
                Menu_DrawMoreTextArrow2x(g_LimitMenuSelect * 292,
                                    g_LimitMenuFrames[1].y + 82 + g_LimitMenuSelectPrev * 137, 0.1f);
                Menu_DrawEncodedString2x(42, g_LimitMenuFrames[1].y + 13, &g_LimitMenuTexts[0x1d4], 7, 0.1f);
                break;
            case MENU_LIMIT_STATE_CHECK_ATTACKS:
                if (frameCounter & 2)
                    Menu_DrawMoreTextArrow2x(g_LimitMenuCursor2.col * 80 + 293, 84, 0.0f);
                Menu_DrawMoreTextArrow2x(g_LimitMenuSelect * 292 + 28,
                                    g_LimitMenuFrames[1].y + 9 + g_LimitMenuSelectPrev * 137 + 96 + g_LimitMenuAttackPrev * 34, 0.0f);
                Menu_DrawEncodedString2x(42, g_LimitMenuFrames[1].y + 13,
                                  (unsigned char *)Kernel_LookupUiText(KERNEL_TEXT_LIMIT, Kernel_GetLimitAttackId(LIMIT_ACTOR, g_LimitMenuSelect * 3 + g_LimitMenuSelectPrev * 6 + g_LimitMenuAttackPrev), 0), 7, 0.101f);
                break;
            case MENU_LIMIT_STATE_SET_CONFIRM:
                Menu_DrawMoreTextArrow2x(g_LimitMenuFrames[3].x + 88,
                                    g_LimitMenuFrames[3].y + 120 + g_LimitMenuConfirmPrev * 26, 0.0f);
                Menu_DrawEncodedString2x(g_LimitMenuFrames[3].x + 14, g_LimitMenuFrames[3].y + 13, &g_LimitMenuTexts[0xfc], 7, 0.0f);
                Menu_DrawEncodedString2x(g_LimitMenuFrames[3].x + 14, g_LimitMenuFrames[3].y + 47, &g_LimitMenuTexts[0x120], 7, 0.0f);
                Menu_DrawEncodedString2x(g_LimitMenuFrames[3].x + 14, g_LimitMenuFrames[3].y + 81, &g_LimitMenuTexts[0x144], 7, 0.0f);
                Menu_DrawEncodedString2x(g_LimitMenuFrames[3].x + 134, g_LimitMenuFrames[3].y + 116, &g_LimitMenuTexts[0x168], 7, 0.0f);
                Menu_DrawEncodedString2x(g_LimitMenuFrames[3].x + 134, g_LimitMenuFrames[3].y + 141, &g_LimitMenuTexts[0x18c], 7, 0.0f);
                Menu_DrawWindowFrame2x(&g_LimitMenuFrames[3], 0.0f);
                break;
            }
        }
        Menu_DrawLimitScreenHeader2x(frameCounter);
        for (v.row = 0; v.row < 2; v.row++) {
            for (v.column = 0; v.column < 2; v.column++) {
                if (v.available[v.column + v.row * 2])
                    v.colour = 7;
                else
                    v.colour = 0;
                Menu_DrawEncodedString2x(v.column * 292 + 56,
                                  g_LimitMenuFrames[2].y + 30 + v.row * 137,
                                  (&g_LimitMenuTexts[0x0] + (v.column + v.row * 2) * 36), v.colour, 0.3f);
                for (v.attack = 0; v.attack < 3; v.attack++) {
                    if (LIMIT_MASK & (1 << (v.column * 3 + v.row * 6 + v.attack))) {
                        Menu_DrawEncodedString2x(v.column * 293 + 75,
                                          g_LimitMenuFrames[2].y + 13 + v.row * 137 + 43 + v.attack * 34,
                                          (unsigned char *)Kernel_LookupUiText(KERNEL_TEXT_LIMIT, Kernel_GetLimitAttackId(LIMIT_ACTOR, v.column * 3 + v.row * 6 + v.attack), 8), v.colour, 0.101f);
                    }
                }
            }
        }
        Menu_DrawWindowFrame2x(g_LimitMenuFrames, 0.101f);
        Menu_DrawWindowFrame2x(&g_LimitMenuFrames[1], 0.201f);
        Menu_DrawWindowFrame2x(&g_LimitMenuFrames[2], 0.301f);
    } else {
        Menu_DrawCommandWindow1x(g_MenuModuleId);
        if (Menu_GetPhase() == 0) {
            switch (g_LimitMenuActivePane) {
            case MENU_LIMIT_STATE_SET_SELECT_LEVEL:
                if (frameCounter & 2)
                    Menu_DrawMoreTextArrow1x(g_LimitMenuCursor2.col * 40 + 147, 42, 0.1f);
                Menu_DrawMoreTextArrow1x(g_LimitMenuCursor1.col * 146,
                                    g_LimitMenuFrames[1].y + 41 + g_LimitMenuCursor1.row * 69, 0.1f);
                Menu_DrawEncodedString1x(21, g_LimitMenuFrames[1].y + 7, &g_LimitMenuTexts[0x90], 7, 0.1f);
                break;
            case MENU_LIMIT_STATE_COMMAND_BAR:
                Menu_DrawMoreTextArrow1x(g_LimitMenuCursor2.col * 40 + 147, 42, 0.1f);
                break;
            case MENU_LIMIT_STATE_CHECK_SELECT_LEVEL:
                if (frameCounter & 2)
                    Menu_DrawMoreTextArrow1x(g_LimitMenuCursor2.col * 40 + 147, 42, 0.1f);
                Menu_DrawMoreTextArrow1x(g_LimitMenuSelect * 146,
                                    g_LimitMenuFrames[1].y + 42 + g_LimitMenuSelectPrev * 69, 0.1f);
                Menu_DrawEncodedString1x(21, g_LimitMenuFrames[1].y + 7, &g_LimitMenuTexts[0x1d4], 7, 0.1f);
                break;
            case MENU_LIMIT_STATE_CHECK_ATTACKS:
                if (frameCounter & 2)
                    Menu_DrawMoreTextArrow1x(g_LimitMenuCursor2.col * 40 + 147, 42, 0.0f);
                Menu_DrawMoreTextArrow1x(g_LimitMenuSelect * 146 + 14,
                                    g_LimitMenuFrames[1].y + 5 + g_LimitMenuSelectPrev * 69 + 48 + g_LimitMenuAttackPrev * 17, 0.0f);
                Menu_DrawEncodedString1x(21, g_LimitMenuFrames[1].y + 7,
                                     (unsigned char *)Kernel_LookupUiText(KERNEL_TEXT_LIMIT, Kernel_GetLimitAttackId(LIMIT_ACTOR, g_LimitMenuSelect * 3 + g_LimitMenuSelectPrev * 6 + g_LimitMenuAttackPrev), 0), 7, 0.101f);
                break;
            case MENU_LIMIT_STATE_SET_CONFIRM:
                Menu_DrawMoreTextArrow1x(g_LimitMenuFrames[3].x + 44,
                                    g_LimitMenuFrames[3].y + 61 + g_LimitMenuConfirmPrev * 13, 0.0f);
                Menu_DrawEncodedString1x(g_LimitMenuFrames[3].x + 7, g_LimitMenuFrames[3].y + 7, &g_LimitMenuTexts[0xfc], 7, 0.0f);
                Menu_DrawEncodedString1x(g_LimitMenuFrames[3].x + 7, g_LimitMenuFrames[3].y + 24, &g_LimitMenuTexts[0x120], 7, 0.0f);
                Menu_DrawEncodedString1x(g_LimitMenuFrames[3].x + 7, g_LimitMenuFrames[3].y + 41, &g_LimitMenuTexts[0x144], 7, 0.0f);
                Menu_DrawEncodedString1x(g_LimitMenuFrames[3].x + 67, g_LimitMenuFrames[3].y + 58, &g_LimitMenuTexts[0x168], 7, 0.0f);
                Menu_DrawEncodedString1x(g_LimitMenuFrames[3].x + 67, g_LimitMenuFrames[3].y + 71, &g_LimitMenuTexts[0x18c], 7, 0.0f);
                Menu_DrawWindowFrame1x(&g_LimitMenuFrames[3], 0.0f);
                break;
            }
        }
        Menu_DrawLimitScreenHeader1x(frameCounter);
        for (v.row = 0; v.row < 2; v.row++) {
            for (v.column = 0; v.column < 2; v.column++) {
                if (v.available[v.column + v.row * 2])
                    v.colour = 7;
                else
                    v.colour = 0;
                Menu_DrawEncodedString1x(v.column * 146 + 28,
                                     g_LimitMenuFrames[2].y + 15 + v.row * 69,
                                     (&g_LimitMenuTexts[0x0] + (v.column + v.row * 2) * 36), v.colour, 0.3f);
                for (v.attack = 0; v.attack < 3; v.attack++) {
                    if (LIMIT_MASK & (1 << (v.column * 3 + v.row * 6 + v.attack))) {
                        Menu_DrawEncodedString1x(v.column * 146 + 38,
                                             g_LimitMenuFrames[2].y + 7 + v.row * 69 + 22 + v.attack * 17,
                                             (unsigned char *)Kernel_LookupUiText(KERNEL_TEXT_LIMIT, Kernel_GetLimitAttackId(LIMIT_ACTOR, v.column * 3 + v.row * 6 + v.attack), 8), v.colour, 0.101f);
                    }
                }
            }
        }
        Menu_DrawWindowFrame1x(g_LimitMenuFrames, 0.101f);
        Menu_DrawWindowFrame1x(&g_LimitMenuFrames[1], 0.201f);
        Menu_DrawWindowFrame1x(&g_LimitMenuFrames[2], 0.301f);
    }

    if (Menu_GetPhase() == 0 && Menu_IsPopupActive() == 0) {
        MenuCursor_Update((MenuCursor *)((char *)&g_LimitMenuCursor1 + g_LimitMenuActivePane * 56));
        switch (g_LimitMenuActivePane) {
        case MENU_LIMIT_STATE_SET_SELECT_LEVEL:
            if (Input_GetPressed(INPUT_CROSS))
                g_LimitMenuActivePane = MENU_LIMIT_STATE_COMMAND_BAR;
            else if (Input_GetPressed(INPUT_CIRCLE)) {
                if (v.available[g_LimitMenuCursor1.col + g_LimitMenuCursor1.row * 2]) {
                    MenuCursor_Init((MenuCursor *)LIMIT_CONFIRM, 0, 1, 1, 2, 0, 0, 1, 2, 0, 0, 0, 1, 0, 0);
                    g_LimitMenuActivePane = MENU_LIMIT_STATE_SET_CONFIRM;
                } else
                    SfxPreloadAndPlayOnChannel5(SFX_MENU_INVALID);
            }
            break;
        case MENU_LIMIT_STATE_COMMAND_BAR:
            if (Input_GetPressed(INPUT_CROSS)) {
                SfxPreloadAndPlayOnChannel5(SFX_MENU_CANCEL);
                Menu_SetPhase(5, 0);
                Menu_SetScreen(0);
            } else if (Input_GetPressed(INPUT_CIRCLE)) {
                if (g_LimitMenuCursor2.col == MENU_LIMIT_COMMAND_SET) {
                    MenuCursor_Init(&g_LimitMenuCursor1, 0, 0, 2, 2, 0, 0, 2, 2, 0, 0, 1, 1, 0, 0);
                    g_LimitMenuActivePane = MENU_LIMIT_STATE_SET_SELECT_LEVEL;
                } else {
                    MenuCursor_Init((MenuCursor *)LIMIT_SELECT, 0, 0, 2, 2, 0, 0, 2, 2, 0, 0, 1, 1, 0, 0);
                    g_LimitMenuActivePane = MENU_LIMIT_STATE_CHECK_SELECT_LEVEL;
                }
            } else if (BtlMenu_GetInputRepeat(INPUT_L1)) {
                SfxPreloadAndPlayOnChannel5(SFX_MENU_CURSOR);
                do {
                    g_LimitMenuPartySlot--;
                    if (g_LimitMenuPartySlot < 0)
                        g_LimitMenuPartySlot = 2;
                } while (gSavemap.party[g_LimitMenuPartySlot] == PARTY_CHAR_NONE);
            } else if (BtlMenu_GetInputRepeat(INPUT_R1)) {
                SfxPreloadAndPlayOnChannel5(SFX_MENU_CURSOR);
                do {
                    g_LimitMenuPartySlot++;
                    if (g_LimitMenuPartySlot > 2)
                        g_LimitMenuPartySlot = 0;
                } while (gSavemap.party[g_LimitMenuPartySlot] == PARTY_CHAR_NONE);
            }
            break;
        case MENU_LIMIT_STATE_CHECK_SELECT_LEVEL:
            if (Input_GetPressed(INPUT_CIRCLE)) {
                if (v.available[g_LimitMenuSelect + g_LimitMenuSelectPrev * 2]) {
                    g_LimitMenuActivePane = MENU_LIMIT_STATE_CHECK_ATTACKS;
                    for (v.count = v.row = 0; v.row < 3; v.row++) {
                        if (LIMIT_MASK & (1 << ((g_LimitMenuSelect + g_LimitMenuSelectPrev * 2) * 3 + v.row)))
                            v.count++;
                    }
                    MenuCursor_Init((MenuCursor *)LIMIT_ATTACK, 0, 0, 1, v.count, 0, 0, 1, v.count, 0, 0, 0, 1, 0, 0);
                } else
                    SfxPreloadAndPlayOnChannel5(SFX_MENU_INVALID);
            } else if (Input_GetPressed(INPUT_CROSS)) {
                g_LimitMenuActivePane = MENU_LIMIT_STATE_COMMAND_BAR;
                SfxPreloadAndPlayOnChannel5(SFX_MENU_CANCEL);
            }
            break;
        case MENU_LIMIT_STATE_CHECK_ATTACKS:
            if (Input_GetPressed(INPUT_CROSS)) {
                g_LimitMenuActivePane = MENU_LIMIT_STATE_CHECK_SELECT_LEVEL;
                SfxPreloadAndPlayOnChannel5(SFX_MENU_CANCEL);
            }
            break;
        case MENU_LIMIT_STATE_SET_CONFIRM:
            if (Input_GetPressed(INPUT_CIRCLE)) {
                if (((MenuCursor *)((char *)&g_LimitMenuCursor1 + g_LimitMenuActivePane * 56))->row == MENU_LIMIT_CONFIRM_YES) {
                    SfxPreloadAndPlayOnChannel5(SFX_MENU_CURSOR);
                    gSavemap.chars[LIMIT_ACTOR].limitBar = 0;
                    for (v.attack = 0; v.attack < 3; v.attack++) {
                        g_MenuPartyStats[g_LimitMenuPartySlot].limitAttacks[v.attack] =
                            Kernel_GetLimitAttackId(LIMIT_ACTOR,
                                                    g_LimitMenuCursor1.col * 3 + g_LimitMenuCursor1.row * 6 + v.attack);
                        memcpy(g_MenuPartyStats[g_LimitMenuPartySlot].limitRecords[v.attack],
                               v.attacks + Kernel_GetLimitAttackId(LIMIT_ACTOR,
                                                                   g_LimitMenuCursor1.col * 3 + g_LimitMenuCursor1.row * 6 + v.attack) *
                                               28,
                               28);
                    }
                    gSavemap.chars[LIMIT_ACTOR].limitLevel =
                        g_LimitMenuCursor1.col + 1 + g_LimitMenuCursor1.row * 2;
                    Menu_OpenPopupMessage(&g_LimitMenuTexts[0x1b0], 7);
                    g_LimitMenuActivePane = MENU_LIMIT_STATE_COMMAND_BAR;
                } else {
                    SfxPreloadAndPlayOnChannel5(SFX_MENU_CURSOR);
                    g_LimitMenuActivePane = MENU_LIMIT_STATE_SET_SELECT_LEVEL;
                }
            /* Retail caller reads residual EAX/AX as `int` after `void MenuCursor_ForwardPadPressed` returns. */
            } else if (((int(__cdecl *)(unsigned int))MenuCursor_ForwardPadPressed)(INPUT_CROSS)) {
                SfxPreloadAndPlayOnChannel5(SFX_MENU_CANCEL);
                g_LimitMenuActivePane = MENU_LIMIT_STATE_SET_SELECT_LEVEL;
            }
            break;
        }
    }
#undef LIMIT_CONFIRM
#undef LIMIT_ATTACK
#undef LIMIT_SELECT
#undef LIMIT_MASK
#undef LIMIT_ACTOR
}

/*
 * Draws the party member selected by g_LimitMenuPartySlot's portrait/stat
 * block at 2x scale and its byte gauge/number. Selects gauge color from a phase
 * table for a full gauge (0xFF), Sadness or Fury, or the default packed color, then
 * draws the gauge frame and two fixed labels; preserves the differing save-slot
 * accesses.
 */
// FUNCTION: FF7 0x00703176
void __cdecl Menu_DrawLimitScreenHeader2x(int phase)
{
    unsigned char slot;
    int color;

    Menu_DrawCharStatBlock2x(109, 20, g_LimitMenuPartySlot, 0.1f);
    Menu_DrawCharPortrait2x(18, 9, g_LimitMenuPartySlot, 0.1f);
    Menu_DrawEncodedString2x(327, 19, (&g_MenuMainLabels.headerText), 7, 0.1f);
    slot = ((MenuCharSaveSlot *)&g_CharIdToSaveSlot)[gSavemap.party[g_LimitMenuPartySlot]].saveSlot;
    if (gSavemap.chars[slot].limitBar == 0xFF) {
        color = g_MenuColorFormatBitmasks[phase >> 1 & 7];
    } else if ((gSavemap.chars[slot].status & BATTLE_STATUS_SADNESS) != 0) {
        color = (*(int *)&g_MenuColorFormatBitmasks);
    } else if ((gSavemap.chars[slot].status & BATTLE_STATUS_FURY) != 0) {
        color = g_MenuColorFormatMask;
    } else {
        color = 0x80802050;
    }
    Menu_DrawGaugeBar2x(341, 44, gSavemap.chars[slot].limitBar * 116 / 256, 11, color, 0.1f);
    Menu_DrawAtlasQuad2x(337, 43, 0x88, 8, 64, 8, 7, 0, 0, 0.1f);
    Menu_DrawDecimalNumber2x(420, 23, gSavemap.chars[g_CharIdToSaveSlot[gSavemap.party[g_LimitMenuPartySlot]]].limitLevel, 1, 7, 0.1f);
    Menu_DrawEncodedString2x(337, 81, &g_LimitMenuTexts[0xb4], 7, 0.1f);
    Menu_DrawEncodedString2x(417, 81, &g_LimitMenuTexts[0xd8], 7, 0.1f);
}

/*
 * Draws the party member selected by g_LimitMenuPartySlot's portrait/stat
 * block at 1x scale and its byte gauge/number. Selects gauge color from a phase
 * table for a full gauge (0xFF), Sadness or Fury, or the default packed color, then
 * draws the gauge frame and two fixed labels; preserves the differing save-slot
 * accesses.
 */
// FUNCTION: FF7 0x00703344
void __cdecl Menu_DrawLimitScreenHeader1x(int phase)
{
    unsigned char slot;
    int color;

    Menu_DrawCharStatBlock1x(55, 10, g_LimitMenuPartySlot, 0.1f);
    Menu_DrawCharPortrait1x(9, 5, g_LimitMenuPartySlot, 0.1f);
    Menu_DrawEncodedString1x(164, 10, (&g_MenuMainLabels.headerText), 7, 0.1f);
    slot = ((MenuCharSaveSlot *)&g_CharIdToSaveSlot)[gSavemap.party[g_LimitMenuPartySlot]].saveSlot;
    if (gSavemap.chars[slot].limitBar == 0xFF) {
        color = g_MenuColorFormatBitmasks[phase >> 1 & 7];
    } else if ((gSavemap.chars[slot].status & BATTLE_STATUS_SADNESS) != 0) {
        color = (*(int *)&g_MenuColorFormatBitmasks);
    } else if ((gSavemap.chars[slot].status & BATTLE_STATUS_FURY) != 0) {
        color = g_MenuColorFormatMask;
    } else {
        color = 0x80802050;
    }
    Menu_DrawGaugeBar1x(171, 22, gSavemap.chars[slot].limitBar * 58 / 256, 6, color, 0.1f);
    Menu_DrawAtlasQuad1x(169, 22, 136, 8, 64, 8, 7, 0, 0, 0.1f);
    Menu_DrawDecimalNumber1x(210, 12, gSavemap.chars[g_CharIdToSaveSlot[gSavemap.party[g_LimitMenuPartySlot]]].limitLevel, 1, 7, 0.1f);
    Menu_DrawEncodedString1x(169, 41, &g_LimitMenuTexts[0xb4], 7, 0.1f);
    Menu_DrawEncodedString1x(209, 41, &g_LimitMenuTexts[0xd8], 7, 0.1f);
}

/*
 * Empty. A menu hook the shipped build left with no body.
 */
// FUNCTION: FF7 0x00703512
void __cdecl Menu_UnusedLimitScreenNoOp(void)
{
    /* Intentionally empty. */
}

/*
 * For each of the three party slots, copies the three limit attacks of the character's current
 * level into that slot's stat record. The level comes out of the savemap one-based and is
 * decremented, so `level * 3 + slot` indexes the nine attacks.
 */
// FUNCTION: FF7 0x00703517
void __cdecl Menu_RebuildPartyLimitRecords(void)
{
    int level;
    int slot;
    int i;
    unsigned char *src;
    int actor;

    src = g_LimitMenuDescBlock;
    for (i = 0; i < 3; i++) {
        if (gSavemap.party[i] == PARTY_CHAR_NONE) {
            continue;
        }
        actor = g_CharIdToSaveSlot[gSavemap.party[i]];
        level = gSavemap.chars[actor].limitLevel - 1;
        for (slot = 0; slot < 3; slot++) {
            g_MenuPartyStats[i].limitAttacks[slot] =
                (unsigned char)Kernel_GetLimitAttackId(actor,
                                                       level * 3 + slot);
            memcpy(g_MenuPartyStats[i].limitRecords[slot],
                   src + Kernel_GetLimitAttackId(actor, level * 3 + slot) *
                             28,
                   28);
        }
    }
}
} /* extern "C" */
