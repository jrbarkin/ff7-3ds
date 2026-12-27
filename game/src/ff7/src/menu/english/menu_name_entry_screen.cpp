// src/ff7/src/menu/english/menu_name_entry_screen.cpp
// Original: unknown (no retail __FILE__ path names this TU)
// Contents: Runs the character name entry screen: it sets up the layout and glyph grid, appends and
//   removes glyphs, updates each frame, and commits the name when a character joins. The file also
//   asks the 3DS system keyboard for the name (PORT(textentry)), with the pad glyph grid as fallback.

/* C++ TU (retail .cpp); extern "C" keeps C symbol linkage. */
#include <string.h>
#include "ff7/types/battle.h"
#include "ff7/types/menu.h"
#include "ff7/enums/menu.h"
#include "lib/enums/file.h"
#include "lib/enums/sound.h"
#include <stdlib.h>
#include "ff7/api/menu.h"
#include "lib/api/file.h"
#include "lib/api/graphics.h"
#include "lib/api/sound.h"
#include "ff7/savemap.h"
#include "ff7/api/battle.h"
#include "platform.h"
#include "textentry_convert.h"
#include "textentry_swkbd.h"
extern "C" {

struct EnglishWindowFrame;
#pragma intrinsic(abs, memcpy, memset)

// clang-format off
// Text: "Cloud" "Barret" "Tifa" "Aeris" "Red XIII" "Yuffie" "Cait Sith" "Vincent" "Cid" "Choco"
// GLOBAL: FF7 0x00921cb8
unsigned char g_DefaultCharacterNameGlyphsById[120] EXE_DATA;
// GLOBAL: FF7 0x00921d30
unsigned char g_rawData_00921d30[24] EXE_DATA;
// The name entry's five 8-byte command labels (Space, Delete, Select, Default, Cancel), drawn as
// g_MenuNameEntryControlLabels + row * 8.
// Text: "Space" "Delete" "Select" "Default" "Cancel"
// GLOBAL: FF7 0x00921d48
unsigned char g_MenuNameEntryControlLabels[40] EXE_DATA;
// GLOBAL: FF7 0x00921d70
unsigned char g_KeyGridChars[70] EXE_DATA;
// Unused 16-byte FF7-encoded debug preset strings: "RAGIN,ION", "FRESHMAKE", "SQUARE", "3DFX", "LOCAL", "GOLD".
// clang-format off
// GLOBAL: FF7 0x00921db8
unsigned char g_rawData_00921db8[92] EXE_DATA;
// clang-format on
// GLOBAL: FF7 0x00921e18
unsigned char g_KeyGridA[90] EXE_DATA;
// GLOBAL: FF7 0x00921e78
unsigned char g_KeyGridB[90] EXE_DATA;
// GLOBAL: FF7 0x00921ed4
int g_MenuNameEntrySelectedPane = (-1);
// Unreferenced 8-int character-ID-to-portrait lookup {0, 1, 2, 4, 5, 7, 8, 0}.
// clang-format off
// GLOBAL: FF7 0x00921ed8
unsigned char g_rawData_00921ed8[32] EXE_DATA;
// clang-format on
// 12 SavemapCharacter recruitment templates (132 bytes each: Cloud/"Ex-SOLDIER", Barret, Tifa, Aerith,
// Red, Yuffie, Cait Sith, Vincent, Cid, Young Cloud, Sephiroth, Chocobo) + 8-byte tail;
// split into head + g_rawData_00921efc/00921f00.
// clang-format off
// GLOBAL: FF7 0x00921ef8
int g_CharRecordTemplates = 0x10140600;
unsigned char g_rawData_00921efc[4] = {0x13, 0x11, 0x06, 0x0e};
// GLOBAL: FF7 0x00921f00
unsigned char g_rawData_00921f00[1584] EXE_DATA;
// clang-format on
// The name-entry hotkey table read by scan code: 59 MenuNameEntryLayout records {grid column, grid row,
// shift flags}, followed by one more word.
typedef struct {
    MenuNameEntryLayout entries[59];
    int trailingWord;
} MenuNameEntryLayoutTable;
// clang-format off
// GLOBAL: FF7 0x00922530
MenuNameEntryLayoutTable g_MenuNameEntryLayout EXE_DATA;
// GLOBAL: FF7 0x009227f8
unsigned char g_rawData_009227f8[8] EXE_DATA;
// Unused debug menu strings embedded from +0x9C: "Full Equipent!", "Magic Materia!",
//   "Summon Materia!", "Command", "Zero - AW YEAH!", "Do you really want to remove this?",
//   "I sure do!", "Wait a sec", "Sephiroth“… …”"
// GLOBAL: FF7 0x00922800
unsigned char g_rawData_00922800[432] EXE_DATA;
// clang-format on
// GLOBAL: FF7 0x00dd4400
int g_MenuNameEntryFrameParity = 0;
unsigned char g_bssPad_00dd4404[4] = {0};
// 304-byte MenuInputBindingTable backup buffer (split into head + g_bssPad_00dd440c/00dd4410).
// GLOBAL: FF7 0x00dd4408
int g_MenuNameEntrySavedInputBindings = 0;
unsigned char g_bssPad_00dd440c[4] = {0};
unsigned char g_bssPad_00dd4410[296] = {0};
// The glyph grid cursor and the command list cursor, then two unused words.
typedef struct {
    MenuCursor cursor[2];
    int unused[2];
} MenuNameEntryCursors;
// GLOBAL: FF7 0x00dd4538
MenuNameEntryCursors g_MenuNameEntryCursors = {0};
unsigned char g_bssPad_00dd45b0[56] = {0};
// GLOBAL: FF7 0x00dd45e8
int g_MenuNameEntryFadePhase = 0;
unsigned char g_bssPad_00dd45ec[4] = {0};
// GLOBAL: FF7 0x00dd45f0
unsigned char g_MenuNameEntryBuffer[0x40] = {0};
// GLOBAL: FF7 0x00dd4630
unsigned int g_MenuNameEntryFrameCounter = 0;
unsigned char g_bssPad_00dd4634[4] = {0};
unsigned char g_bssPad_00dd4638[184] = {0};
// GLOBAL: FF7 0x00dd46f0
char g_MenuNameEntryCursorPos = 0;
// GLOBAL: FF7 0x00dd46f4
int g_MenuNameEntryTargetSlot = 0;
// GLOBAL: FF7 0x00dd46f8
int g_MenuNameEntryCharId = 0;
// GLOBAL: FF7 0x00dd46fc
int g_MenuNameEntryActive = 0;
// clang-format on

/* PORT(textentry): the 3DS system keyboard replaces typing on the glyph grid. The grid stays as the
 * fallback when the applet fails. */
enum { NAME_SWKBD_IDLE = 0, NAME_SWKBD_WAITING, NAME_SWKBD_FALLBACK };
static int s_NameEntrySwkbdState = NAME_SWKBD_IDLE;

static int Menu_NameEntryMaxLen(void)
{
    return g_MenuNameEntryCharId != 9 ? TE_NAME_MAX : TE_CHOCOBO_MAX;
}

/*
 * Writes g_MenuNameEntryBuffer to the savemap (the Select command: Cloud's name is also copied to
 * chars[6]; the chocobo's 0xFF terminator lands on the byte after the 6 glyphs, as in retail), starts
 * the fade out and logs the result. `button` is the keyboard button (1 OK, 0 Default) or -1 for the
 * glyph grid.
 */
static void Menu_NameEntryCommitBuffer(int button)
{
    int index;
    char text[32];

    if (g_MenuNameEntryCharId != 9) {
        for (index = 0; index < 9; index++) {
            ((unsigned char *)&gSavemap.chars[g_MenuNameEntryCharId].name)[index] = g_MenuNameEntryBuffer[index];
            if (g_MenuNameEntryCharId == 0)
                ((unsigned char *)&gSavemap.chars[6].name[0])[index] = g_MenuNameEntryBuffer[index];
        }
        ((unsigned char *)&gSavemap.chars[g_MenuNameEntryCharId].name)[index] = 0xff;
    } else {
        for (index = 0; index < 6; index++)
            ((unsigned char *)&gSavemap.chocoboName)[index] = g_MenuNameEntryBuffer[index];
        ((unsigned char *)&gSavemap.chocoboName)[index] = 0xff;
    }
    g_MenuNameEntryFadePhase = MENU_NAME_ENTRY_FADE_OUT;
    Menu_SetRequestedScreen(0);
    te_glyphs_to_utf8(g_MenuNameEntryBuffer, 9, text, sizeof text);
    plat_log("name: char %d button %d text '%s'", g_MenuNameEntryCharId, button, text);
}

static void Menu_NameEntrySwkbdRequest(const char *initial, const char *hint)
{
    plat_textentry_request(initial, hint, Menu_NameEntryMaxLen());
    s_NameEntrySwkbdState = NAME_SWKBD_WAITING;
}

/* Starts the keyboard on the first active frame and applies its result. */
static void Menu_NameEntrySwkbdStep(void)
{
    char initial[32], hint[96], text[160];
    unsigned char glyphs[TE_NAME_MAX + 1];
    int flags, count, status, maxLen;

    if (g_MenuNameEntryFadePhase != MENU_NAME_ENTRY_FADE_ACTIVE)
        return;
    maxLen = Menu_NameEntryMaxLen();
    if (s_NameEntrySwkbdState == NAME_SWKBD_IDLE) {
        te_glyphs_to_utf8(g_MenuNameEntryBuffer, maxLen, initial, sizeof initial);
        te_glyphs_to_utf8((const unsigned char *)Kernel_LookupUiText(KERNEL_TEXT_BATTLE_MESSAGE, 10, 8), 60, hint, sizeof hint);
        Menu_NameEntrySwkbdRequest(initial, hint);
        return;
    }
    if (s_NameEntrySwkbdState != NAME_SWKBD_WAITING)
        return;
    status = plat_textentry_poll(text, sizeof text);
    if (status == PLAT_TEXTENTRY_OK) {
        /* Validate again: Azahar's applet does not run the app's filter callback. */
        flags = 0;
        count = te_utf8_to_glyphs(text, maxLen, glyphs, &flags);
        if (flags != 0 || count == 0 || te_glyphs_blank(glyphs, count)) {
            te_glyphs_to_utf8(glyphs, count, initial, sizeof initial);
            Menu_NameEntrySwkbdRequest(initial, "Use letters, digits and common punctuation");
            return;
        }
        memset(g_MenuNameEntryBuffer, 0, 16);
        memcpy(g_MenuNameEntryBuffer, glyphs, count + 1);
        g_MenuNameEntryCursorPos = (char)(count < maxLen ? count : maxLen - 1);
        s_NameEntrySwkbdState = NAME_SWKBD_FALLBACK;
        Menu_NameEntryCommitBuffer(1);
    } else if (status == PLAT_TEXTENTRY_DEFAULT) {
        Menu_LoadDefaultNameEntryBuffer();
        s_NameEntrySwkbdState = NAME_SWKBD_FALLBACK;
        Menu_NameEntryCommitBuffer(0);
    } else if (status == PLAT_TEXTENTRY_ERROR) {
        s_NameEntrySwkbdState = NAME_SWKBD_FALLBACK;
    }
}

/*
 * Initializes character name entry screen state, cursors, and layout.
 */
// FUNCTION: FF7 0x0071894b
void __cdecl Menu_NameEntryInit(void)
{
    g_MenuNameEntrySelectedPane = MENU_NAME_ENTRY_PANE_GRID;
    g_MenuNameEntryTargetSlot = MENU_NAME_ENTRY_KEY_GRID_LATIN;
    g_MenuNameEntryCursors.cursor[0].col = 0;
    g_MenuNameEntryCursors.cursor[0].row = 0;
    g_MenuNameEntryCursors.cursor[0].unused4 = 0;
    g_MenuNameEntryCursors.cursor[0].scrollTop = 0;
    g_MenuNameEntryCursors.cursor[0].colCount = 10;
    g_MenuNameEntryCursors.cursor[0].rowCount = 9;
    g_MenuNameEntryCursors.cursor[0].rowStep = 10;
    g_MenuNameEntryCursors.cursor[0].totalRows = 9;
    g_MenuNameEntryCursors.cursor[0].colWrapMode = MENU_CURSOR_CLAMP;
    g_MenuNameEntryCursors.cursor[0].rowWrapMode = MENU_CURSOR_CLAMP;
    g_MenuNameEntryCursors.cursor[0].unused8 = 0;
    g_MenuNameEntryCursors.cursor[0].scrollAnim = 0;
    g_MenuNameEntryCursors.cursor[0].scrollState = MENU_SCROLL_NONE;
    g_MenuNameEntryCursors.cursor[0].pageScrollEnable = 0;
    g_MenuNameEntryCursors.cursor[1].col = 0;
    g_MenuNameEntryCursors.cursor[1].row = 0;
    g_MenuNameEntryCursors.cursor[1].unused4 = 0;
    g_MenuNameEntryCursors.cursor[1].scrollTop = 0;
    g_MenuNameEntryCursors.cursor[1].colCount = 1;
    g_MenuNameEntryCursors.cursor[1].rowCount = 4;
    g_MenuNameEntryCursors.cursor[1].rowStep = 1;
    g_MenuNameEntryCursors.cursor[1].totalRows = 4;
    g_MenuNameEntryCursors.cursor[1].colWrapMode = MENU_CURSOR_CLAMP;
    g_MenuNameEntryCursors.cursor[1].rowWrapMode = MENU_CURSOR_WRAP;
    g_MenuNameEntryCursors.cursor[1].unused8 = 0;
    g_MenuNameEntryCursors.cursor[1].scrollAnim = 0;
    g_MenuNameEntryCursors.cursor[1].scrollState = MENU_SCROLL_NONE;
    g_MenuNameEntryCursors.cursor[1].pageScrollEnable = 0;
    if (g_MenuNameEntryCharId == 6) {
        Savemap_ResetCharRecordFromTemplate(6);
    }
    if (g_MenuNameEntryCharId == 7) {
        Savemap_ResetCharRecordFromTemplate(7);
    }
    if (g_MenuNameEntryCharId >= 0x64) {
        g_MenuNameEntryCharId = 9;
        Menu_LoadAllCharPortraits(1);
    } else {
        Menu_LoadAllCharPortraits(0);
    }
    Menu_LoadDefaultNameEntryBuffer();
    s_NameEntrySwkbdState = NAME_SWKBD_IDLE;
}

/*
 * Resets a character record from the base template.
 */
// FUNCTION: FF7 0x00718ada
void __cdecl Savemap_ResetCharRecordFromTemplate(int slot)
{
    SavemapCharacter *templates;

    templates = (SavemapCharacter *)&g_CharRecordTemplates;
    gSavemap.chars[slot] = templates[slot];
}

/*
 * Loads default character name glyphs into the entry buffer.
 */
// FUNCTION: FF7 0x00718b11
void __cdecl Menu_LoadDefaultNameEntryBuffer(void)
{
    int i;

    for (g_MenuNameEntryCursorPos = i = 0; i < 15; i++, g_MenuNameEntryCursorPos += 1) {
        g_MenuNameEntryBuffer[i] = g_DefaultCharacterNameGlyphsById[g_MenuNameEntryCharId * 0xc + i];
        if (g_DefaultCharacterNameGlyphsById[g_MenuNameEntryCharId * 0xc + i] == 0xff) {
            g_MenuNameEntryBuffer[i + 1] = 0xff;
            if (i > 8) {
                g_MenuNameEntryCursorPos = 8;
            }
            break;
        }
    }
}

/*
 * Looks up character glyph from keyboard entry grid by position.
 */
// FUNCTION: FF7 0x00718b9a
int __cdecl Menu_GetKeyGridByte(int which, int col, int row)
{
    int value;

    switch (which) {
    case MENU_NAME_ENTRY_KEY_GRID_A:
        value = g_KeyGridA[col + row * 10];
        break;
    case MENU_NAME_ENTRY_KEY_GRID_B:
        value = g_KeyGridB[col + row * 10];
        break;
    case MENU_NAME_ENTRY_KEY_GRID_LATIN:
        value = g_KeyGridChars[col + row * 10];
        break;
    }
    return value;
}

/*
 * Appends selected glyph to character name entry buffer.
 */
// FUNCTION: FF7 0x00718c04
void __cdecl Menu_NameEntryAppendGlyph(unsigned char glyph)
{
    if (g_MenuNameEntryCharId != 9) {
        if (g_MenuNameEntryCursorPos != 8) {
            g_MenuNameEntryBuffer[g_MenuNameEntryCursorPos] = glyph;
            g_MenuNameEntryCursorPos++;
            g_MenuNameEntryBuffer[g_MenuNameEntryCursorPos] = 0xff;
        } else {
            g_MenuNameEntryBuffer[g_MenuNameEntryCursorPos] = glyph;
            g_MenuNameEntryBuffer[g_MenuNameEntryCursorPos + 1] = 0xff;
        }
    } else {
        if (g_MenuNameEntryCursorPos != 5) {
            g_MenuNameEntryBuffer[g_MenuNameEntryCursorPos] = glyph;
            g_MenuNameEntryCursorPos++;
            g_MenuNameEntryBuffer[g_MenuNameEntryCursorPos] = 0xff;
        } else {
            g_MenuNameEntryBuffer[g_MenuNameEntryCursorPos] = glyph;
            g_MenuNameEntryBuffer[g_MenuNameEntryCursorPos + 1] = 0xff;
        }
    }
}

/*
 * Removes the last glyph from character name entry buffer.
 */
// FUNCTION: FF7 0x00718cc3
void __cdecl Menu_NameEntryRemoveGlyph(void)
{
    if (g_MenuNameEntryCursorPos == 0) {
        return;
    }
    if (g_MenuNameEntryCharId != 9) {
        if (g_MenuNameEntryCursorPos != 8) {
            g_MenuNameEntryCursorPos--;
            g_MenuNameEntryBuffer[g_MenuNameEntryCursorPos] = 0xff;
        } else if (g_MenuNameEntryBuffer[g_MenuNameEntryCursorPos] == 0xff) {
            g_MenuNameEntryCursorPos--;
            g_MenuNameEntryBuffer[g_MenuNameEntryCursorPos] = 0xff;
        } else {
            g_MenuNameEntryBuffer[g_MenuNameEntryCursorPos] = 0xff;
        }
    } else {
        if (g_MenuNameEntryCursorPos != 5) {
            g_MenuNameEntryCursorPos--;
            g_MenuNameEntryBuffer[g_MenuNameEntryCursorPos] = 0xff;
        } else if (g_MenuNameEntryBuffer[g_MenuNameEntryCursorPos] == 0xff) {
            g_MenuNameEntryCursorPos--;
            g_MenuNameEntryBuffer[g_MenuNameEntryCursorPos] = 0xff;
        } else {
            g_MenuNameEntryBuffer[g_MenuNameEntryCursorPos] = 0xff;
        }
    }
}

/*
 * Main per-frame update and input dispatcher for name entry screen.
 */
// FUNCTION: FF7 0x00718dbe
void __cdecl Menu_NameEntryFrame(unsigned int frameCounter)
{
    struct {
        int row, index;
        short rect[4];
    } v; /* Stack frame layout: see FRAME UNION in lib/codegen.h. */
    if (g_MenuNameEntryFadePhase == MENU_NAME_ENTRY_FADE_IN) {
        if (Menu_LoadScreenFadeStep(-10) == 0)
            g_MenuNameEntryFadePhase = MENU_NAME_ENTRY_FADE_ACTIVE;
    } else if (g_MenuNameEntryFadePhase == MENU_NAME_ENTRY_FADE_OUT) {
        if (Menu_LoadScreenFadeStep(10) == 255)
            g_MenuNameEntryFadePhase = MENU_NAME_ENTRY_FADE_DONE;
    }
    Menu_NameEntrySwkbdStep();
    if (g_MenuIsSmallViewport320x240 != 1) {
        if (g_MenuNameEntryFadePhase == MENU_NAME_ENTRY_FADE_ACTIVE && s_NameEntrySwkbdState != NAME_SWKBD_WAITING) {
            v.index = g_MenuNameEntryCursors.cursor[g_MenuNameEntrySelectedPane].col;
            MenuCursor_Update(&g_MenuNameEntryCursors.cursor[g_MenuNameEntrySelectedPane]);
            if (BtlMenu_GetInputRepeat(INPUT_L1))
                SfxPreloadAndPlayOnChannel5(SFX_MENU_CURSOR);
            else if (BtlMenu_GetInputRepeat(INPUT_R1))
                SfxPreloadAndPlayOnChannel5(SFX_MENU_CURSOR);
            if (g_MenuNameEntryTargetSlot == MENU_NAME_ENTRY_KEY_GRID_LATIN && g_MenuNameEntryCursors.cursor[0].row > 6)
                g_MenuNameEntryCursors.cursor[0].row = 6;
            switch (g_MenuNameEntrySelectedPane) {
            case MENU_NAME_ENTRY_PANE_GRID:
                Menu_DrawMoreTextArrow2x(g_MenuNameEntryCursors.cursor[g_MenuNameEntrySelectedPane].col * 33 + 33, g_MenuNameEntryCursors.cursor[g_MenuNameEntrySelectedPane].row * 34 + 214, 0.1f);
                if (MenuCursor_ReadRepeat(INPUT_RIGHT, MOUSE_DIR_RIGHT) && v.index == g_MenuNameEntryCursors.cursor[g_MenuNameEntrySelectedPane].col && !MenuCursor_ReadHeld(0x5000, 3)) {
                    SfxPreloadAndPlayOnChannel5(SFX_MENU_CURSOR);
                    g_MenuNameEntrySelectedPane = MENU_NAME_ENTRY_PANE_COMMANDS;
                } else if (BtlMenu_GetInputRepeat(INPUT_CIRCLE)) {
                    SfxPreloadAndPlayOnChannel5(SFX_MENU_CURSOR);
                    Menu_NameEntryAppendGlyph(Menu_GetKeyGridByte(g_MenuNameEntryTargetSlot, g_MenuNameEntryCursors.cursor[0].col, g_MenuNameEntryCursors.cursor[0].row));
                } else if (BtlMenu_GetInputRepeat(INPUT_CROSS)) {
                    SfxPreloadAndPlayOnChannel5(SFX_MENU_CANCEL);
                    Menu_NameEntryRemoveGlyph();
                }
                break;
            case MENU_NAME_ENTRY_PANE_COMMANDS:
                Menu_DrawMoreTextArrow2x(460, g_MenuNameEntryCursors.cursor[g_MenuNameEntrySelectedPane].row * 34 + 332, 0.101f);
                if (MenuCursor_ReadRepeat(INPUT_LEFT, MOUSE_DIR_LEFT) && v.index == g_MenuNameEntryCursors.cursor[g_MenuNameEntrySelectedPane].col) {
                    SfxPreloadAndPlayOnChannel5(SFX_MENU_CURSOR);
                    g_MenuNameEntrySelectedPane = MENU_NAME_ENTRY_PANE_GRID;
                }
                if (BtlMenu_GetInputRepeat(0x200020)) {
                    SfxPreloadAndPlayOnChannel5(SFX_MENU_CURSOR);
                    switch (g_MenuNameEntryCursors.cursor[g_MenuNameEntrySelectedPane].row) {
                    case MENU_NAME_ENTRY_COMMAND_SPACE:
                        Menu_NameEntryAppendGlyph(0);
                        break;
                    case MENU_NAME_ENTRY_COMMAND_DELETE:
                        Menu_NameEntryRemoveGlyph();
                        break;
                    case MENU_NAME_ENTRY_COMMAND_SELECT:
                        if (g_MenuNameEntryCursorPos) {
                            Menu_NameEntryCommitBuffer(-1);
                        }
                        break;
                    case MENU_NAME_ENTRY_COMMAND_DEFAULT:
                        Menu_LoadDefaultNameEntryBuffer();
                        break;
                    }
                }
                break;
            }
            if (BtlMenu_GetInputRepeat(0x10800)) {
                g_MenuNameEntrySelectedPane = MENU_NAME_ENTRY_PANE_COMMANDS;
                g_MenuNameEntryCursors.cursor[g_MenuNameEntrySelectedPane].row = MENU_NAME_ENTRY_COMMAND_SELECT;
                SfxPreloadAndPlayOnChannel5(SFX_MENU_CURSOR);
            }
        }
        for (v.row = 0; v.row < 9; v.row++) {
            for (v.index = 0; v.index < 10; v.index++) {
                switch (g_MenuNameEntryTargetSlot) {
                case MENU_NAME_ENTRY_KEY_GRID_A:
                    break;
                case MENU_NAME_ENTRY_KEY_GRID_LATIN:
                    if (v.row < 7)
                        Menu_DrawFontGlyph2x(v.index * 33 + 80, v.row * 34 + 210, 7, g_KeyGridChars[v.index + v.row * 10], 0.101f);
                    break;
                }
            }
        }
        for (v.row = 0; v.row < 4; v.row++)
            Menu_DrawEncodedString2x(507, v.row * 34 + 330, g_MenuNameEntryControlLabels + v.row * 8, 7, 0.1f);
        if (g_MenuNameEntryCharId != 9) {
            for (v.index = 0; v.index < 9; v.index++) {
                if (v.index == g_MenuNameEntryCursorPos)
                    Menu_DrawHorizontalRule2x(v.index * 22 + 167, v.index * 22 + 185, 141, frameCounter & 4 ? 0xa0ffff00 : 0xa0808000);
                else
                    Menu_DrawHorizontalRule2x(v.index * 22 + 167, v.index * 22 + 185, 141, 0xa0ffffff);
            }
        } else {
            for (v.index = 0; v.index < 6; v.index++) {
                if (v.index == g_MenuNameEntryCursorPos)
                    Menu_DrawHorizontalRule2x(v.index * 22 + 167, v.index * 22 + 185, 141, frameCounter & 4 ? 0xa0ffff00 : 0xa0808000);
                else
                    Menu_DrawHorizontalRule2x(v.index * 22 + 167, v.index * 22 + 185, 141, 0xa0ffffff);
            }
        }
        for (v.index = 0; v.index < 9; v.index++) {
            if (g_MenuNameEntryBuffer[v.index] == 0xff)
                break;
            Menu_DrawFontGlyph2x(v.index * 22 + 167, 111, 7, g_MenuNameEntryBuffer[v.index], 0.1f);
        }
        Menu_DrawEncodedString2x(53, 30, (unsigned char *)Kernel_LookupUiText(KERNEL_TEXT_BATTLE_MESSAGE, 10, 8), 7, 0.101f);
        Menu_DrawCharPortraitById2x(37, 77, 80, 96, g_MenuNameEntryCharId, 0.101f);
        Menu_SetRectShorts(v.rect, 0, 0, 640, 67);
        Menu_DrawWindowFrame2x((EnglishWindowFrame *)v.rect, 0.101f);
        Menu_SetRectShorts(v.rect, 0, 67, 640, 120);
        Menu_DrawWindowFrame2x((EnglishWindowFrame *)v.rect, 0.2f);
        Menu_SetRectShorts(v.rect, 0, 187, 473, 293);
        Menu_DrawWindowFrame2x((EnglishWindowFrame *)v.rect, 0.2f);
        Menu_SetRectShorts(v.rect, 467, 187, 173, 293);
        Menu_DrawWindowFrame2x((EnglishWindowFrame *)v.rect, 0.3f);
    } else {
        if (g_MenuNameEntryFadePhase == MENU_NAME_ENTRY_FADE_ACTIVE && s_NameEntrySwkbdState != NAME_SWKBD_WAITING) {
            v.index = g_MenuNameEntryCursors.cursor[g_MenuNameEntrySelectedPane].col;
            MenuCursor_Update(&g_MenuNameEntryCursors.cursor[g_MenuNameEntrySelectedPane]);
            if (BtlMenu_GetInputRepeat(INPUT_L1))
                SfxPreloadAndPlayOnChannel5(SFX_MENU_CURSOR);
            else if (BtlMenu_GetInputRepeat(INPUT_R1))
                SfxPreloadAndPlayOnChannel5(SFX_MENU_CURSOR);
            if (g_MenuNameEntryTargetSlot == MENU_NAME_ENTRY_KEY_GRID_LATIN && g_MenuNameEntryCursors.cursor[0].row > 6)
                g_MenuNameEntryCursors.cursor[0].row = 6;
            switch (g_MenuNameEntrySelectedPane) {
            case MENU_NAME_ENTRY_PANE_GRID:
                Menu_DrawMoreTextArrow1x(g_MenuNameEntryCursors.cursor[g_MenuNameEntrySelectedPane].col * 17 + 17, g_MenuNameEntryCursors.cursor[g_MenuNameEntrySelectedPane].row * 17 + 107, 0.1f);
                if (MenuCursor_ReadRepeat(INPUT_RIGHT, MOUSE_DIR_RIGHT) && v.index == g_MenuNameEntryCursors.cursor[g_MenuNameEntrySelectedPane].col && !MenuCursor_ReadHeld(0x5000, 3)) {
                    SfxPreloadAndPlayOnChannel5(SFX_MENU_CURSOR);
                    g_MenuNameEntrySelectedPane = MENU_NAME_ENTRY_PANE_COMMANDS;
                } else if (BtlMenu_GetInputRepeat(INPUT_CIRCLE)) {
                    SfxPreloadAndPlayOnChannel5(SFX_MENU_CURSOR);
                    Menu_NameEntryAppendGlyph(Menu_GetKeyGridByte(g_MenuNameEntryTargetSlot, g_MenuNameEntryCursors.cursor[0].col, g_MenuNameEntryCursors.cursor[0].row));
                } else if (BtlMenu_GetInputRepeat(INPUT_CROSS)) {
                    SfxPreloadAndPlayOnChannel5(SFX_MENU_CANCEL);
                    Menu_NameEntryRemoveGlyph();
                }
                break;
            case MENU_NAME_ENTRY_PANE_COMMANDS:
                Menu_DrawMoreTextArrow1x(230, g_MenuNameEntryCursors.cursor[g_MenuNameEntrySelectedPane].row * 17 + 166, 0.101f);
                if (MenuCursor_ReadRepeat(INPUT_LEFT, MOUSE_DIR_LEFT) && v.index == g_MenuNameEntryCursors.cursor[g_MenuNameEntrySelectedPane].col) {
                    SfxPreloadAndPlayOnChannel5(SFX_MENU_CURSOR);
                    g_MenuNameEntrySelectedPane = MENU_NAME_ENTRY_PANE_GRID;
                }
                if (BtlMenu_GetInputRepeat(0x200020)) {
                    SfxPreloadAndPlayOnChannel5(SFX_MENU_CURSOR);
                    switch (g_MenuNameEntryCursors.cursor[g_MenuNameEntrySelectedPane].row) {
                    case MENU_NAME_ENTRY_COMMAND_SPACE:
                        Menu_NameEntryAppendGlyph(0);
                        break;
                    case MENU_NAME_ENTRY_COMMAND_DELETE:
                        Menu_NameEntryRemoveGlyph();
                        break;
                    case MENU_NAME_ENTRY_COMMAND_SELECT:
                        if (g_MenuNameEntryCursorPos) {
                            Menu_NameEntryCommitBuffer(-1);
                        }
                        break;
                    case MENU_NAME_ENTRY_COMMAND_DEFAULT:
                        Menu_LoadDefaultNameEntryBuffer();
                        break;
                    }
                }
                break;
            }
            if (BtlMenu_GetInputRepeat(0x10800)) {
                g_MenuNameEntrySelectedPane = MENU_NAME_ENTRY_PANE_COMMANDS;
                g_MenuNameEntryCursors.cursor[g_MenuNameEntrySelectedPane].row = MENU_NAME_ENTRY_COMMAND_SELECT;
                SfxPreloadAndPlayOnChannel5(SFX_MENU_CURSOR);
            }
        }
        for (v.row = 0; v.row < 9; v.row++) {
            for (v.index = 0; v.index < 10; v.index++) {
                switch (g_MenuNameEntryTargetSlot) {
                case MENU_NAME_ENTRY_KEY_GRID_A:
                    break;
                case MENU_NAME_ENTRY_KEY_GRID_LATIN:
                    if (v.row < 7)
                        Menu_DrawFontGlyph1x(v.index * 17 + 40, v.row * 17 + 105, 7, g_KeyGridChars[v.index + v.row * 10], 0.101f);
                    break;
                }
            }
        }
        for (v.row = 0; v.row < 4; v.row++)
            Menu_DrawEncodedString1x(254, v.row * 17 + 165, g_MenuNameEntryControlLabels + v.row * 8, 7, 0.1f);
        if (g_MenuNameEntryCharId != 9) {
            for (v.index = 0; v.index < 9; v.index++) {
                if (v.index == g_MenuNameEntryCursorPos)
                    Menu_DrawHorizontalRule1x(v.index * 11 + 84, v.index * 11 + 93, 71, frameCounter & 4 ? 0xa0ffff00 : 0xa0808000);
                else
                    Menu_DrawHorizontalRule1x(v.index * 11 + 84, v.index * 11 + 93, 71, 0xa0ffffff);
            }
        } else {
            for (v.index = 0; v.index < 6; v.index++) {
                if (v.index == g_MenuNameEntryCursorPos)
                    Menu_DrawHorizontalRule1x(v.index * 11 + 84, v.index * 11 + 93, 71, frameCounter & 4 ? 0xa0ffff00 : 0xa0808000);
                else
                    Menu_DrawHorizontalRule1x(v.index * 11 + 84, v.index * 11 + 93, 71, 0xa0ffffff);
            }
        }
        for (v.index = 0; v.index < 9; v.index++) {
            if (g_MenuNameEntryBuffer[v.index] == 0xff)
                break;
            Menu_DrawFontGlyph1x(v.index * 11 + 84, 56, 7, g_MenuNameEntryBuffer[v.index], 0.1f);
        }
        Menu_DrawEncodedString1x(27, 15, (unsigned char *)Kernel_LookupUiText(KERNEL_TEXT_BATTLE_MESSAGE, 10, 8), 7, 0.101f);
        Menu_DrawCharPortraitById1x(19, 39, 40, 48, g_MenuNameEntryCharId, 0.101f);
        Menu_SetRectShorts(v.rect, 0, 0, 320, 34);
        Menu_DrawWindowFrame1x((EnglishWindowFrame *)v.rect, 0.101f);
        Menu_SetRectShorts(v.rect, 0, 34, 320, 60);
        Menu_DrawWindowFrame1x((EnglishWindowFrame *)v.rect, 0.2f);
        Menu_SetRectShorts(v.rect, 0, 92, 236, 147);
        Menu_DrawWindowFrame1x((EnglishWindowFrame *)v.rect, 0.2f);
        Menu_SetRectShorts(v.rect, 233, 92, 87, 147);
        Menu_DrawWindowFrame1x((EnglishWindowFrame *)v.rect, 0.3f);
    }
}

/*
 * Commits entered name and finalizes character recruitment.
 */
// FUNCTION: FF7 0x00719b81
void __cdecl Menu_NameEntryFinishJoiningCharacter(void)
{
    if (g_MenuNameEntryCharId != 9 && g_MenuNameEntryCharId != 0) {
        Kernel_InitJoiningCharacter(
            &gSavemap.chars[g_CharIdToSaveSlot[g_MenuNameEntryCharId]]);
        gSavemap.chars[g_MenuNameEntryCharId].hp =
            gSavemap.chars[g_MenuNameEntryCharId].baseHp;
        gSavemap.chars[g_MenuNameEntryCharId].mp =
            gSavemap.chars[g_MenuNameEntryCharId].baseMp;
    }
}

/*
 * One frame of the name entry screen, which the field opens with FIELD_REQUEST_NAME_ENTRY; the
 * menu dispatcher passes the request's parameter as `arg`, the character to name. On the first
 * frame it stores the character id, resets the state and frame count and sets the screen up
 * (Menu_NameEntryInit: character 6 or 7 is reset from the kernel template, an id of 0x64 or more
 * becomes 9 with the other portrait set, the default name is loaded and the keyboard switches to
 * its default typing bindings), sets the input auto-repeat to a first delay of 200 and an interval
 * of 50 and the overlay flag. Each frame until the state becomes -1 it runs Menu_NameEntryFrame
 * with the frame count (kept in g_MenuNameEntryFrameCounter), flips g_MenuNameEntryFrameParity and counts
 * on. When the name is done it finishes the join (Menu_NameEntryFinishJoiningCharacter: for ids
 * other than 0 and 9 the character's record is initialised and HP and MP set to their base values;
 * the saved key bindings come back) and sets g_MenuExitRequested.
 */
// FUNCTION: FF7 0x00719c08
void __cdecl Menu_NameEntryModuleUpdate(int arg)
{
    if (g_MenuNameEntryActive == 0) {
        g_MenuNameEntryCharId = arg;
        g_MenuNameEntryFadePhase = MENU_NAME_ENTRY_FADE_IN;
        g_MenuNameEntryFrameCounter = g_MenuNameEntryFadePhase;
        Menu_NameEntryInit();
        g_MenuNameEntryFrameParity = 0;
        Input_SetRepeatRates(0xc8, 50);
        g_MenuOverlayActive = 1;
        g_MenuNameEntryActive = g_MenuOverlayActive;
    }
    if (g_MenuNameEntryFadePhase != MENU_NAME_ENTRY_FADE_DONE && g_MenuNameEntryActive == 1) {
        Menu_NameEntryFrame(g_MenuNameEntryFrameCounter);
        if (g_MenuNameEntryFadePhase == MENU_NAME_ENTRY_FADE_DONE) {
            g_MenuOverlayActive = 0;
            g_MenuNameEntryActive = g_MenuOverlayActive;
        }
        g_MenuNameEntryFrameParity ^= 1;
        g_MenuNameEntryFrameCounter += 1;
    }
    if (g_MenuNameEntryActive != 1 && g_MenuNameEntryFadePhase == MENU_NAME_ENTRY_FADE_DONE) {
        Menu_NameEntryFinishJoiningCharacter();
        g_MenuExitRequested = 1;
    }
}

} /* extern "C" */
