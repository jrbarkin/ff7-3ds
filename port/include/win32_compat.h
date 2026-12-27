/* Every stand-in for a Windows, DirectX or MSVC CRT header resolves here.
 * TYPES AND CONSTANTS ONLY: no Win32 API functions are emulated. Code that calls
 * a Win32, DirectX or WinMM function is rewritten to use 3DS services instead.
 * Each area owns exactly one file under win32/ and adds only what its own files
 * need; base.h belongs to the lead. */
#ifndef FF7_3DS_WIN32_COMPAT_H
#define FF7_3DS_WIN32_COMPAT_H

#include "win32/base.h"
#include "win32/shell.h"
#include "win32/gfx.h"
#include "win32/asm.h"
#include "win32/file.h"
#include "win32/sound.h"
#include "win32/input.h"
#include "win32/field.h"
#include "win32/minigame.h"

#endif
