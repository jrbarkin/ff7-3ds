/* Force-included before every translation unit of the 3DS build.
 * Erases the MSVC-only keywords the decomp uses so GCC for ARMv6K accepts them.
 * Owned by the lead: change only through the lead. */
#ifndef FF7_3DS_PRELUDE_H
#define FF7_3DS_PRELUDE_H

#define __cdecl
#define __stdcall
#define __fastcall
#define __declspec(x)
#define __int64 long long
#define _cdecl
#define _stdcall

/* PORT(data): a game data table without its data: zeroed storage that stays in .data at its place among the
 * file's globals, filled at start from the player's ff7_en (port/3ds/exe_data.c; tools/exe_data.py). */
#define EXE_DATA __attribute__((section(".data")))

#endif
