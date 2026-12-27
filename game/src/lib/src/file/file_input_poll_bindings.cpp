// src/lib/src/file/file_input_poll_bindings.cpp
// Original: unknown (no retail __FILE__ path names this TU)
// Contents: Polls the pad into the game's held and pressed input words and handles auto-repeat. The PC
//   build read DirectInput keyboard, mouse and joystick devices through a binding table; on the 3DS the
//   held word comes from the native action map (port/3ds/input_3ds.c, docs/input.md).

/* C++ TU (retail .cpp); extern "C" keeps C symbol linkage. */
#include <stdio.h>
#include "lib/api/file.h"
#include "lib/api/token.h"
#include <string.h>
#include "lib/enums/file.h"
#include "lib/types/file.h"
#include "lib/types/graphics.h"
extern "C" {

#pragma intrinsic(memset, strcpy, strcat)

/* PORT: timeGetTime -> plat_ticks_ms */
#include "platform.h"
/* PORT(input): the held word is the native 3DS action map's (plat_input_held). */
#include "input_native.h"

// clang-format off
// PORT(input): the cursor, keyboard-state, mouse and joystick globals of the PC build are removed.
// GLOBAL: FF7 0x009a85c8
int g_InputRepeatFirstDelay = 0;
// GLOBAL: FF7 0x009a85d0
GfxEngineContext *g_InputContext = 0;
// GLOBAL: FF7 0x009a85d4
int g_InputHeldMask = 0;
// GLOBAL: FF7 0x009a85e0
int g_InputPressedMask = 0;
// GLOBAL: FF7 0x009a85e4
int DAT_009a85e4 = 0;
// TRANSITIONAL(textentry): the PC binding table (3 devices x 25 actions). Nothing reads it; only
// menu_name_entry_screen.cpp still copies it until its system-keyboard rewrite lands.
/* PORT(input): the PC binding table (DAT_009a85e8 / g_InputBindings) is gone; the native 3DS map lives in port/3ds/input_*. */
// GLOBAL: FF7 0x009a8714
int g_InputRepeatNextThreshold = 0;
// GLOBAL: FF7 0x009a8718
int g_InputTimeGetTimeSample = 0;
// GLOBAL: FF7 0x009a8720
int g_InputLastTickSample = 0;
// Input_Update's previous-frame held bits (written before the held word is rebuilt, read for the pressed edges).
// GLOBAL: FF7 0x009a8728
int g_InputPrevHeldBits = 0;
// GLOBAL: FF7 0x009a872c
int g_InputRepeatActiveFlag = 0;
// GLOBAL: FF7 0x009a8730
int g_InputRepeatElapsedTicks = 0;
// GLOBAL: FF7 0x009a8734
int g_InputRepeatStateFlag = 0;
// clang-format on

// Clears pressed/held masks, stores context as the input context, loads the default bindings, initializes
// g_InputTimeGetTimeSample and g_InputLastTickSample from timeGetTime, and clears g_InputRepeatElapsedTicks.
// PORT(input): there are no DirectInput devices to create; the defaults are the native 3DS map.
// FUNCTION: FF7 0x0041a1b0
void __cdecl Input_Init(GfxEngineContext *context)
{
    g_InputPressedMask ^= g_InputPressedMask;
    g_InputHeldMask ^= g_InputHeldMask;
    g_InputContext = context;
    Input_LoadAllDefaults();
    g_InputTimeGetTimeSample = plat_ticks_ms();
    g_InputLastTickSample = g_InputTimeGetTimeSample;
    g_InputRepeatElapsedTicks = 0;
}

// Shut DirectInput down. PORT(input): nothing to release on the 3DS.
// FUNCTION: FF7 0x0041a214
void __cdecl Input_Shutdown(void)
{
}

// Saves the prior held bits, rebuilds the held word and computes the newly pressed bits as current minus
// prior overlap. With a nonzero repeat interval updates the elapsed time and ticks the repeat. Returns
// early when called with no context before any context was saved.
// PORT(input): the held word is plat_input_held(), the native action map applied to this frame's 3DS
// controls (port/3ds/input_3ds.c), instead of the PC's mouse, keyboard and joystick bindings; there is no
// mouse cursor to move. plat_input_held recomputes from the current map on every call, so a rebind
// followed by Input_Update(0) in the same frame sees the new map.
// FUNCTION: FF7 0x0041a21e
void __cdecl Input_Update(GfxEngineContext *ctx)
{
    if (ctx != 0) {
        g_InputContext = ctx;
    } else if (g_InputContext == 0) {
        return;
    }
    g_InputPrevHeldBits = g_InputHeldMask;
    g_InputHeldMask = (int)plat_input_held();
    g_InputPressedMask = ((g_InputHeldMask & g_InputPrevHeldBits) ^ -1) & g_InputHeldMask;
#ifdef INPUT_TRACE
    if (g_InputHeldMask != g_InputPrevHeldBits)
        plat_log("input: game held %08x pressed %08x hid %08x", g_InputHeldMask, g_InputPressedMask, plat_input_hid_held());
#endif
    if (g_InputRepeatInterval != 0) {
        g_InputTimeGetTimeSample = plat_ticks_ms();
        g_InputRepeatElapsedTicks =
            g_InputRepeatElapsedTicks + (g_InputTimeGetTimeSample - g_InputLastTickSample);
        g_InputLastTickSample = g_InputTimeGetTimeSample;
        Input_TickRepeat();
    }
}

// Loads the default bindings. PORT(input): the native 3DS default map (New or Old 3DS) replaces the PC's
// keyboard, joystick and fifteen fixed bindings; the fixed extras are part of each action's mask.
// FUNCTION: FF7 0x0041a828
void __cdecl Input_LoadAllDefaults(void)
{
    unsigned char map[PLAT_ACT_COUNT];

    plat_input_default_map(map);
    plat_input_set_map(map);
}

// TRANSITIONAL(textentry): the PC installed the keyboard default bindings here. A no-op on the 3DS, kept
// only because menu_name_entry_screen.cpp still calls it; Config's Normal sets the native default map.
// FUNCTION: FF7 0x0041a96d
void __cdecl Input_LoadKeyboardDefaults(void)
{
}

// Returns the bits of `mask` (`InputButton` values, INPUT_ANY for all) whose buttons are held
// down this frame: `g_InputHeldMask`, which `Input_Update` rebuilds every frame from the
// 3DS controls and the action map. Nonzero means at least one of them is held.
// FUNCTION: FF7 0x0041ab67
int __cdecl Input_GetHeld(int mask)
{
    return g_InputHeldMask & mask;
}

// Returns the bits of `mask` (`InputButton` values, INPUT_ANY for all) whose buttons went down
// this frame: `g_InputPressedMask`, which `Input_Update` sets to the held bits that were not held
// the frame before. A button kept held reports once, not every frame. Nonzero means at least one
// of them was pressed.
// FUNCTION: FF7 0x0041ab74
int __cdecl Input_GetPressed(int mask)
{
    return g_InputPressedMask & mask;
}

// Auto-repeat read: with no repeat rate configured it is the held mask; otherwise the repeat pulse
// g_InputRepeatActiveFlag while the button is held.
// FUNCTION: FF7 0x0041b099
int __cdecl Input_GetRepeat(int mask)
{
    if (g_InputRepeatInterval == 0) {
        return Input_GetHeld(mask);
    }
    if (Input_GetHeld(mask) != 0) {
        return g_InputRepeatActiveFlag;
    }
    return 0;
}

// Sets the auto-repeat rates: first delay g_InputRepeatFirstDelay and repeat interval
// g_InputRepeatInterval.
// FUNCTION: FF7 0x0041b0d8
void __cdecl Input_SetRepeatRates(int first, int repeat)
{
    g_InputRepeatFirstDelay = first;
    g_InputRepeatInterval = repeat;
}

// Reads the auto-repeat rates into *first and *repeat.
// FUNCTION: FF7 0x0041b0ee
void __cdecl Input_GetRepeatRates(int *first, int *repeat)
{
    *first = g_InputRepeatFirstDelay;
    *repeat = g_InputRepeatInterval;
}

// Advances auto-repeat once per frame: a fresh press restarts the clock with the first delay and
// pulses; a held button pulses again each time the clock reaches the current delay, which becomes
// the repeat interval after the first pulse.
// FUNCTION: FF7 0x0041b108
void __cdecl Input_TickRepeat(void)
{
    g_InputRepeatActiveFlag = 0;
    if (g_InputPressedMask != 0) {
        g_InputRepeatStateFlag = 0;
        g_InputRepeatNextThreshold = g_InputRepeatFirstDelay;
        g_InputRepeatActiveFlag = 1;
        g_InputRepeatElapsedTicks = 0;
    } else if (g_InputHeldMask != 0 && (unsigned int)g_InputRepeatElapsedTicks >= (unsigned int)g_InputRepeatNextThreshold) {
        g_InputRepeatNextThreshold = g_InputRepeatInterval;
        g_InputRepeatStateFlag = 1;
        g_InputRepeatActiveFlag = 1;
        g_InputRepeatElapsedTicks = 0;
    }
}

// Clears the auto-repeat state: clock, both rates and the repeating flag.
// FUNCTION: FF7 0x0041b18b
void __cdecl Input_ResetRepeatState(void)
{
    g_InputRepeatElapsedTicks = 0;
    g_InputRepeatFirstDelay = 0;
    g_InputRepeatInterval = g_InputRepeatFirstDelay;
    g_InputRepeatStateFlag = 0;
}

// Resets the auto-repeat clock and repeating flag.
// FUNCTION: FF7 0x0041b2d8
void __cdecl Input_ResetRepeatClock(void)
{
    g_InputRepeatElapsedTicks = 0;
    g_InputRepeatStateFlag = 0;
}
} /* extern "C" */
