// src/lib/src/input/input.cpp
// Original: C:\lib\src\input\input.cpp
// Contents: Input layer: keyboard, mouse and joystick state and buffered events. The 1998 DirectInput /
//   WinMM back end does not exist on the 3DS: the game's input words come from the native 3DS action map
//   (port/3ds/input_3ds.c, docs/input.md) through Input_Update.
//
// PORT(input): the keyboard, mouse and joystick devices, their globals and Joystick_* are removed. Only the
// three keyboard calls below are left, inert, because menu_name_entry_screen.cpp (the text-entry area) still
// calls them until its system-keyboard rewrite lands; then this file is excluded (port/exclude/input.txt).

/* C++ TU (retail .cpp); extern "C" keeps C symbol linkage. */
#include "lib/api/input.h"

extern "C" {

/*
 * TRANSITIONAL(textentry): there is no PC keyboard. Returns no key state.
 */
// FUNCTION: FF7 0x0041f55e
unsigned char *__cdecl DI_KeyboardGetState(void)
{
    return 0;
}

/*
 * TRANSITIONAL(textentry): there is no PC keyboard. Returns no buffered key event.
 */
// FUNCTION: FF7 0x0041f5f5
int __cdecl DI_KeyboardGetNextEvent(void)
{
    return 0;
}

/*
 * TRANSITIONAL(textentry): there is no PC keyboard. Nothing to flush; returns 0.
 */
// FUNCTION: FF7 0x0041f678
int __cdecl DI_KeyboardFlushBuffer(void)
{
    return 0;
}
} /* extern "C" */
