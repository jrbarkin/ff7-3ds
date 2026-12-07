// src/ff7/src/menu/english/menu_input_config.cpp
// Original: unknown (no retail __FILE__ path names this TU)
// Contents: The input configuration screen: the button binding editor with its edit buffer, commit and
//   revert, saving and loading the configuration, and the controller flag sync. It also holds a helper
//   that converts ASCII into the game's text encoding.
//
// PORT(input): the PC screen edited a KEYBOARD and a JOYSTICK column of DirectInput scan codes and joystick
// buttons and saved them to ff7input.cfg. On the 3DS it is one "3DS" column: the ten button actions are
// bound to 3DS buttons (captured with plat_input_capture, swapped like the PC editor), the four directions
// are always the D-pad and the Circle Pad, and the map is saved to controls.cfg (port/3ds/input_3ds.c,
// docs/input.md). The function names and signatures are the retail ones.

/* C++ TU (retail .cpp); extern "C" keeps C symbol linkage. */
#include <string.h>
#include "ff7/types/menu.h"
#include "lib/types/graphics.h"
#include "ff7/api/main.h"
#include "ff7/api/menu.h"
#include "lib/api/file.h"
#include "lib/api/graphics.h"
#include "lib/api/sound.h"
#include "lib/crt.h"
#include "lib/enums/file.h"
#include "lib/enums/sound.h"
#include "ff7/enums/menu.h"
#include "lib/types/file.h"
#include "lib/codegen.h"
#include "ff7/savemap.h"
#include "input_native.h"
extern "C" {

struct EnglishWindowFrame;
// clang-format off
// Text: "Press [CANCEL] to end." "Press [OK] to configure a button." "Now press the new button." "[OK]"
//       "[CANCEL]" "[MENU]" "[SWITCH]" "[PAGEUP]" "[PAGEDOWN]" "[CAMERA]" "[TARGET]" "[ASSIST]"
//       "[START]" "[UP]" "[DOWN]" "[LEFT]" "[RIGHT]" "3DS"
// Text rows of 50 bytes: 0 "Press [CANCEL] to end.", 1 "Press [OK] to configure a button.",
// 2 "Now press the new button.", 3..16 the fourteen action labels (PlatAction order), 17 the column title.
// PORT(input): rows 1, 2 and 17 say "button" and "3DS" instead of the PC's "key" and "KEYBOARD"; the
// "JOYSTICK" title is gone.
typedef struct {
    unsigned char rows[18][50];
} MenuKeyConfigText;
// GLOBAL: FF7 0x0091acb0
MenuKeyConfigText g_MenuKeyConfigPromptLabels = {
    {
        {0x30, 0x52, 0x45, 0x53, 0x53, 0x00, 0x3b, 0x23, 0x21, 0x2e, 0x23, 0x25, 0x2c, 0x3d, 0x00, 0x54, 0x4f, 0x00, 0x45, 0x4e, 0x44, 0x0e, 0xff},
        {0x30, 0x52, 0x45, 0x53, 0x53, 0x00, 0x3b, 0x2f, 0x2b, 0x3d, 0x00, 0x54, 0x4f, 0x00, 0x43, 0x4f, 0x4e, 0x46, 0x49, 0x47, 0x55, 0x52, 0x45, 0x00, 0x41, 0x00, 0x42, 0x55, 0x54, 0x54, 0x4f, 0x4e, 0x0e, 0xff},
        {0x2e, 0x4f, 0x57, 0x00, 0x50, 0x52, 0x45, 0x53, 0x53, 0x00, 0x54, 0x48, 0x45, 0x00, 0x4e, 0x45, 0x57, 0x00, 0x42, 0x55, 0x54, 0x54, 0x4f, 0x4e, 0x0e, 0xff},
        {0x3b, 0x2f, 0x2b, 0x3d, 0xff},
        {0x3b, 0x23, 0x21, 0x2e, 0x23, 0x25, 0x2c, 0x3d, 0xff},
        {0x3b, 0x2d, 0x25, 0x2e, 0x35, 0x3d, 0xff},
        {0x3b, 0x33, 0x37, 0x29, 0x34, 0x23, 0x28, 0x3d, 0xff},
        {0x3b, 0x30, 0x21, 0x27, 0x25, 0x35, 0x30, 0x3d, 0xff},
        {0x3b, 0x30, 0x21, 0x27, 0x25, 0x24, 0x2f, 0x37, 0x2e, 0x3d, 0xff},
        {0x3b, 0x23, 0x21, 0x2d, 0x25, 0x32, 0x21, 0x3d, 0xff},
        {0x3b, 0x34, 0x21, 0x32, 0x27, 0x25, 0x34, 0x3d, 0xff},
        {0x3b, 0x21, 0x33, 0x33, 0x29, 0x33, 0x34, 0x3d, 0xff},
        {0x3b, 0x33, 0x34, 0x21, 0x32, 0x34, 0x3d, 0xff},
        {0x3b, 0x35, 0x30, 0x3d, 0xff},
        {0x3b, 0x24, 0x2f, 0x37, 0x2e, 0x3d, 0xff},
        {0x3b, 0x2c, 0x25, 0x26, 0x34, 0x3d, 0xff},
        {0x3b, 0x32, 0x29, 0x27, 0x28, 0x34, 0x3d, 0xff},
        {0x13, 0x24, 0x33, 0xff},
    }
};
// GLOBAL: FF7 0x0091b5b8
struct EnglishWindowFrame g_MenuKeyConfigWindowRects2x[2] = {{0, 0, 640, 51}, {0, 51, 640, 429}};
// GLOBAL: FF7 0x0091b5c8
struct EnglishWindowFrame g_MenuKeyConfigWindowRects1x[2] = {{0, 0, 320, 26}, {0, 26, 320, 214}};
// GLOBAL: FF7 0x00dc1350
MenuCursor g_MenuKeyConfigCursor = {0};
// PORT(input): the 300-byte PC binding tables (live, edit, saved) become two 14-byte action maps (PlatAction
// order, PlatControl values): the edit copy this screen changes and the saved custom map that Config's
// Customize restores and controls.cfg stores.
unsigned char g_MenuKeyConfigEditMap[PLAT_ACT_COUNT] = {0};
unsigned char g_MenuKeyConfigSavedMap[PLAT_ACT_COUNT] = {0};
// GLOBAL: FF7 0x00dc16b4
int g_MenuKeyConfigEditState = 0;
// GLOBAL: FF7 0x00dc16b8
int g_MenuKeyConfigFlashTimer = 0;
// GLOBAL: FF7 0x00dc16bc
int g_MenuKeyConfigAssignTarget = 0;
// GLOBAL: FF7 0x00dc16c0
int g_MenuKeyConfigWaitTimer = 0;
// clang-format on

/* PORT(input): 3DS control names (PlatControl order) for the binding column, in ASCII for
 * InputConfig_AsciiToFF7Text; the PC's key and joystick button name table is gone. */
static char *const k_MenuKeyConfigControlNames[PLAT_CTL_COUNT] = {
    (char *)"NONE", (char *)"A", (char *)"B", (char *)"X", (char *)"Y", (char *)"L", (char *)"R",
    (char *)"ZL", (char *)"ZR", (char *)"START", (char *)"SELECT",
    (char *)"D-PAD UP", (char *)"D-PAD DOWN", (char *)"D-PAD LEFT", (char *)"D-PAD RIGHT",
    (char *)"C-STICK UP", (char *)"C-STICK DOWN", (char *)"C-STICK LEFT", (char *)"C-STICK RIGHT",
};
/* The four direction rows are fixed: the D-pad, and the Circle Pad when no D-pad arm is held. */
static char k_MenuKeyConfigDirectionName[] = "D-PAD / CIRCLE PAD";
#define MENU_KEY_CONFIG_BUTTON_ROWS (PLAT_ACT_START + 1) /* rows 0..9 are remappable */

/*
 * Copies a NUL-terminated byte string to the destination while subtracting 0x20
 * from each unsigned source byte; writes 0xff as the destination terminator.
 * Neither input nor output bounds are checked.
 */
// FUNCTION: FF7 0x006cdc20
void __cdecl InputConfig_AsciiToFF7Text(char *dst, char *src)
{
    int val;

    val = 0;
    while (src[val]) {
        dst[val] = (unsigned char)src[val] - 0x20;
        val++;
    }
    dst[val] = -1;
}

/*
 * Copies the live input configuration into the edit buffer.
 * PORT(input): the live 3DS action map into g_MenuKeyConfigEditMap.
 */
// FUNCTION: FF7 0x006cdc65
void __cdecl InputConfig_BeginEdit(void)
{
    plat_input_get_map(g_MenuKeyConfigEditMap);
}

/*
 * Commits the edit buffer to the live input configuration and to the saved copy.
 * PORT(input): the edit map becomes the live map and the saved custom map.
 */
// FUNCTION: FF7 0x006cdc7f
void __cdecl InputConfig_CommitEdit(void)
{
    plat_input_set_map(g_MenuKeyConfigEditMap);
    memcpy(g_MenuKeyConfigSavedMap, g_MenuKeyConfigEditMap, sizeof(g_MenuKeyConfigSavedMap));
}

/*
 * Captures the source for a binding being edited: returns its code, or 0 while nothing new was pressed.
 * PORT(input): the PC read a keyboard event or a joystick button for the column being edited; the 3DS has
 * one column, and the code is the bindable 3DS control (PlatControl) newly pressed this frame.
 */
// FUNCTION: FF7 0x006cdcaa
int __cdecl InputConfig_CaptureSource(int source)
{
    if (source != MENU_KEY_CONFIG_BROWSE) {
        return plat_input_capture();
    }
    return 0;
}

/*
 * Enters the input configuration screen: a cursor over the binding rows in g_MenuKeyConfigCursor, the edit
 * state and flash timer cleared, and the edit buffer loaded.
 * PORT(input): one column of 14 rows instead of the PC's 2 x 14.
 */
// FUNCTION: FF7 0x006cde2b
void __cdecl InputConfig_ScreenEnter(void)
{
    MenuCursor_Init(&g_MenuKeyConfigCursor, 0, 0, 1, PLAT_ACT_COUNT, 0, 0, 1, PLAT_ACT_COUNT, 0, 0, 0, 1, 0, 0);
    g_MenuKeyConfigEditState = MENU_KEY_CONFIG_BROWSE;
    g_MenuKeyConfigFlashTimer = 0;
    InputConfig_BeginEdit();
}

/* The binding text for one row, in the game's encoding. */
static void InputConfig_RowName(int row, char *encoded)
{
    if (row >= MENU_KEY_CONFIG_BUTTON_ROWS) {
        InputConfig_AsciiToFF7Text(encoded, k_MenuKeyConfigDirectionName);
    } else {
        int ctl = g_MenuKeyConfigEditMap[row];
        InputConfig_AsciiToFF7Text(encoded, k_MenuKeyConfigControlNames[ctl < PLAT_CTL_COUNT ? ctl : 0]);
    }
}

/*
 * Draws the input configuration screen in the selected scale: the "3DS" column, the fourteen action rows
 * with their 3DS controls, the highlight of the row waiting for a button, the cursor and the help text.
 * In the browsing state it moves the cursor, starts a capture on [OK] (the button rows only: the direction
 * rows play the invalid sound), or commits the edits and sets the caller's exit flag on [CANCEL]. In the
 * capture state a newly pressed 3DS button is bound to the row, and swapped with the action that held it,
 * as the PC editor did; the new map is live at once, so Input_Update(0) right after it leaves no pressed
 * edge for the next frame.
 */
// FUNCTION: FF7 0x006cde72
void __cdecl InputConfig_ScreenFrame(int *exitFlag)
{
    char encoded[32];
    short box[4];
    int row;
    int action;
    int captured;
    int color;

    if (g_MenuIsSmallViewport320x240 != 1) {
        for (row = 0; row < 2; row++) {
            Menu_DrawWindowFrame2x(&g_MenuKeyConfigWindowRects2x[row], 0.2f);
        }
        Menu_DrawEncodedString2x(200, 75, g_MenuKeyConfigPromptLabels.rows[17], 4, 0.1f);
        for (row = 0; row < PLAT_ACT_COUNT; row++) {
            Menu_DrawEncodedString2x(50, row * 24 + 0x7C, g_MenuKeyConfigPromptLabels.rows[row + 3], 3, 0.1f);
            InputConfig_RowName(row, encoded);
            if (row == g_MenuKeyConfigCursor.row && g_MenuKeyConfigEditState != MENU_KEY_CONFIG_BROWSE) {
                box[0] = 200 - 4;
                box[1] = row * 24 + 122;
                box[2] = Menu_MeasureEncodedString2x((unsigned char *)encoded) + 6;
                box[3] = 26;
                Menu_DrawRaisedBox2x(box, 0.1f);
            }
            color = row < MENU_KEY_CONFIG_BUTTON_ROWS ? 7 : 0;
            Menu_DrawEncodedString2x(200, row * 0x18 + 0x7C, (unsigned char *)encoded, color, 0.1f);
        }
        Menu_DrawMoreTextArrow2x(0x9B, g_MenuKeyConfigCursor.row * 24 + 0x81, 0);
        switch (g_MenuKeyConfigEditState) {
        case MENU_KEY_CONFIG_BROWSE:
            if ((g_MenuKeyConfigFlashTimer & 0x80) != 0) {
                Menu_DrawEncodedString2x(26, 13, g_MenuKeyConfigPromptLabels.rows[1], 7, 0.1f);
            } else {
                Menu_DrawEncodedString2x(26, 13, g_MenuKeyConfigPromptLabels.rows[0], 7, 0.1f);
            }
            break;
        default:
            Menu_DrawEncodedString2x(26, 13, g_MenuKeyConfigPromptLabels.rows[2], 7, 0.1f);
        }
    } else {
        for (row = 0; row < 2; row++) {
            Menu_DrawWindowFrame1x(&g_MenuKeyConfigWindowRects1x[row], 0.2f);
        }
        Menu_DrawEncodedString1x(100, 38, g_MenuKeyConfigPromptLabels.rows[17], 4, 0.1f);
        for (row = 0; row < PLAT_ACT_COUNT; row++) {
            Menu_DrawEncodedString1x(25, row * 12 + 0x3A, g_MenuKeyConfigPromptLabels.rows[row + 3], 3, 0.1f);
            InputConfig_RowName(row, encoded);
            if (row == g_MenuKeyConfigCursor.row && g_MenuKeyConfigEditState != MENU_KEY_CONFIG_BROWSE) {
                box[0] = 100 - 2;
                box[1] = row * 12 + 57;
                box[2] = Menu_MeasureEncodedString1x((unsigned char *)encoded) + 3;
                box[3] = 13;
                Menu_DrawRaisedBox1x(box, 0.1f);
            }
            color = row < MENU_KEY_CONFIG_BUTTON_ROWS ? 7 : 0;
            Menu_DrawEncodedString1x(100, row * 0xC + 0x3A, (unsigned char *)encoded, color, 0.1f);
        }
        Menu_DrawMoreTextArrow1x(0x4D, g_MenuKeyConfigCursor.row * 12 + 0x3D, 0);
        switch (g_MenuKeyConfigEditState) {
        case MENU_KEY_CONFIG_BROWSE:
            if ((g_MenuKeyConfigFlashTimer & 0x80) != 0) {
                Menu_DrawEncodedString1x(13, 7, g_MenuKeyConfigPromptLabels.rows[1], 7, 0.1f);
            } else {
                Menu_DrawEncodedString1x(13, 7, g_MenuKeyConfigPromptLabels.rows[0], 7, 0.1f);
            }
            break;
        default:
            Menu_DrawEncodedString1x(13, 7, g_MenuKeyConfigPromptLabels.rows[2], 7, 0.1f);
        }
    }
    switch (g_MenuKeyConfigEditState) {
    case MENU_KEY_CONFIG_BROWSE:
        MenuCursor_Update(&g_MenuKeyConfigCursor);
        if (Input_GetPressed(INPUT_CIRCLE) != 0) {
            if (g_MenuKeyConfigCursor.row < MENU_KEY_CONFIG_BUTTON_ROWS) {
                SfxPreloadAndPlayOnChannel5(SFX_MENU_CURSOR);
                /* PORT(input): one capture state; the enum keeps its PC name. Where the PC flushed its keyboard
                 * buffer, drop this frame's presses, so the [OK] press that opened the capture (seen again if
                 * the menu runs a second logical frame on the same scan) is not taken as the new button. */
                g_MenuKeyConfigEditState = MENU_KEY_CONFIG_CAPTURE_KEYBOARD;
                plat_input_capture();
                Input_Update(0);
            } else {
                SfxPreloadAndPlayOnChannel5(SFX_MENU_INVALID);
            }
        } else if (Input_GetPressed(INPUT_CROSS) != 0) {
            *exitFlag = 1;
            SfxPreloadAndPlayOnChannel5(SFX_MENU_CANCEL);
            InputConfig_CommitEdit();
            Input_Update(0);
        }
        break;
    default:
        captured = InputConfig_CaptureSource(g_MenuKeyConfigEditState);
        if (captured != 0) {
            row = g_MenuKeyConfigCursor.row;
            for (action = 0; action < MENU_KEY_CONFIG_BUTTON_ROWS; action++) {
                if (g_MenuKeyConfigEditMap[action] == captured) {
                    g_MenuKeyConfigEditMap[action] = g_MenuKeyConfigEditMap[row];
                }
            }
            g_MenuKeyConfigEditMap[row] = (unsigned char)captured;
            plat_input_set_map(g_MenuKeyConfigEditMap);
            Input_Update(0);
            g_MenuKeyConfigEditState = MENU_KEY_CONFIG_BROWSE;
            g_MenuKeyConfigWaitTimer = 1;
            SfxPreloadAndPlayOnChannel5(SFX_MENU_CONFIRM);
            g_MenuKeyConfigFlashTimer = 0;
        }
    }
    g_MenuKeyConfigFlashTimer++;
}

/*
 * Reverts the live input configuration to the saved copy.
 * PORT(input): the saved custom map becomes the live map (Config's Customize).
 */
// FUNCTION: FF7 0x006ce64b
void __cdecl InputConfig_RevertToSaved(void)
{
    plat_input_set_map(g_MenuKeyConfigSavedMap);
}

/*
 * Saves the input mode (bits 2-3 of gSavemap.options) and the input configuration.
 * PORT(input): sdmc:/3ds/ff7-3ds/controls.cfg through plat_input_save instead of ff7input.cfg. The file
 * always holds the saved custom map, so Normal does not lose it, and the mode says which one is used.
 * g_MenuKeyConfigAssignTarget follows the saved mode, as InputConfig_LoadFromFile would set it from the
 * file, so InputConfig_SyncCustomFlag keeps the savemap's mode in step with the live map.
 */
// FUNCTION: FF7 0x006ce665
void __cdecl InputConfig_SaveToFile(void)
{
    unsigned char live[PLAT_ACT_COUNT];
    int customMode;

    customMode = (gSavemap.options >> 2 & 3) == MENU_CONFIG_CONTROLLER_CUSTOMIZE;
    plat_input_get_map(live);
    plat_input_set_map(g_MenuKeyConfigSavedMap);
    plat_input_save(customMode);
    plat_input_set_map(live);
    g_MenuKeyConfigAssignTarget = customMode;
}

/*
 * Loads the input configuration: in Customize mode the stored bindings and g_MenuKeyConfigAssignTarget 1;
 * otherwise, or without a valid file, the default bindings. The result is also the saved copy.
 * PORT(input): controls.cfg through plat_input_load, which applies the stored custom map; it is kept as
 * the saved custom map, and Normal (or a missing or invalid file) then uses the default map.
 */
// FUNCTION: FF7 0x006ce6ec
void __cdecl InputConfig_LoadFromFile(void)
{
    unsigned char map[PLAT_ACT_COUNT];
    int customMode;

    customMode = 0;
    if (plat_input_load(&customMode) == 0) {
        customMode = 0;
    }
    plat_input_get_map(g_MenuKeyConfigSavedMap);
    if (customMode == 1) {
        g_MenuKeyConfigAssignTarget = 1;
    } else {
        plat_input_default_map(map);
        plat_input_set_map(map);
    }
}

/*
 * Clears bits 2 and 3 of the input configuration word, then ORs in
 * g_MenuKeyConfigAssignTarget shifted left by two. The shifted value is not masked
 * to two bits, so other set bits can also affect the configuration word.
 */
// FUNCTION: FF7 0x006ce79b
void __cdecl InputConfig_SyncCustomFlag(void)
{
    gSavemap.options &= 0xFFF3;
    gSavemap.options |= g_MenuKeyConfigAssignTarget << 2;
}
} /* extern "C" */
