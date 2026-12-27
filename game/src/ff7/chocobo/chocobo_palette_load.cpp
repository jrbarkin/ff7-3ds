// src/ff7/chocobo/chocobo_palette_load.cpp
// Original: unknown (no retail __FILE__ path names this TU)
// Contents: Loads the chocobo minigame's palette tables from constant byte data, unpacking them
//   into big-endian integer palette entries.

/* C++ TU (retail .cpp); extern "C" keeps C symbol linkage. */
#include "ff7/api/chocobo.h"
#include "ff7/types/chocobo.h"
#include <stdlib.h>
#include <windows.h>
#include <time.h>
#include <string.h>
#include <stdio.h>
#include <mmsystem.h>
#include "ff7/gte.h"

extern "C" {

#pragma intrinsic(abs)


#pragma intrinsic(strcpy, strcat)

// GLOBAL: FF7 0x0097c768
unsigned char g_ChocoboPaletteSource0[32] EXE_DATA;
// GLOBAL: FF7 0x0097c788
unsigned char g_ChocoboPaletteSource1[32] EXE_DATA;
// GLOBAL: FF7 0x0097c7a8
unsigned char g_ChocoboPaletteSource2[32] EXE_DATA;
// GLOBAL: FF7 0x0097c7c8
unsigned char g_ChocoboPaletteSource3[32] EXE_DATA;
// GLOBAL: FF7 0x0097c7e8
unsigned char g_ChocoboPaletteSource4[32] EXE_DATA;
// GLOBAL: FF7 0x0097c808
unsigned char g_ChocoboPaletteSource5[32] EXE_DATA;
// GLOBAL: FF7 0x0097c828
unsigned char g_ChocoboPaletteSource6[32] EXE_DATA;
// GLOBAL: FF7 0x0097c848
unsigned char g_ChocoboPaletteSource7[32] EXE_DATA;
// GLOBAL: FF7 0x0097c868
unsigned char g_ChocoboPaletteSource8[32] EXE_DATA;
// GLOBAL: FF7 0x0097c888
unsigned char g_ChocoboPaletteSource9[32] EXE_DATA;
// GLOBAL: FF7 0x00e73c30
int g_ChocoboPaletteBuffer5[8] = {0};
// GLOBAL: FF7 0x00e73c50
int g_ChocoboPaletteBuffer0[8] = {0};
// GLOBAL: FF7 0x00e73c70
int g_ChocoboPaletteBuffer9[8] = {0};
// GLOBAL: FF7 0x00e73c90
int g_ChocoboPaletteBuffer2[8] = {0};
// GLOBAL: FF7 0x00e73cb0
int g_ChocoboPaletteBuffer6[8] = {0};
// GLOBAL: FF7 0x00e73cd0
int g_ChocoboPaletteBuffer8[8] = {0};
// GLOBAL: FF7 0x00e73cf0
int g_ChocoboPaletteBuffer4[8] = {0};
// GLOBAL: FF7 0x00e73d10
int g_ChocoboPaletteBuffer3[8] = {0};
// GLOBAL: FF7 0x00e73d30
int g_ChocoboPaletteBuffer7[8] = {0};
// GLOBAL: FF7 0x00e73d50
int g_ChocoboPaletteBuffer1[8] = {0};
unsigned char g_bssPad_00e73d70[64] = {0};
// GLOBAL: FF7 0x00e73db0
unsigned char g_ChocoboGteMatrix[30] = {0};

/* Unpacks ten 8-entry constant byte quad palette tables into big-endian integers. */
// FUNCTION: FF7 0x00779850
void __cdecl Mini_ChocoboLoadPaletteTable(void)
{
    unsigned short i;

    for (i = 0; i < 8; i++) {
        g_ChocoboPaletteBuffer0[i] = g_ChocoboPaletteSource0[i * 4] << 0x18 | g_ChocoboPaletteSource0[i * 4 + 1] << 0x10 | g_ChocoboPaletteSource0[i * 4 + 2] << 8 | g_ChocoboPaletteSource0[i * 4 + 3];
        g_ChocoboPaletteBuffer1[i] = g_ChocoboPaletteSource1[i * 4] << 0x18 | g_ChocoboPaletteSource1[i * 4 + 1] << 0x10 | g_ChocoboPaletteSource1[i * 4 + 2] << 8 | g_ChocoboPaletteSource1[i * 4 + 3];
        g_ChocoboPaletteBuffer2[i] = g_ChocoboPaletteSource2[i * 4] << 0x18 | g_ChocoboPaletteSource2[i * 4 + 1] << 0x10 | g_ChocoboPaletteSource2[i * 4 + 2] << 8 | g_ChocoboPaletteSource2[i * 4 + 3];
        g_ChocoboPaletteBuffer3[i] = g_ChocoboPaletteSource3[i * 4] << 0x18 | g_ChocoboPaletteSource3[i * 4 + 1] << 0x10 | g_ChocoboPaletteSource3[i * 4 + 2] << 8 | g_ChocoboPaletteSource3[i * 4 + 3];
        g_ChocoboPaletteBuffer4[i] = g_ChocoboPaletteSource4[i * 4] << 0x18 | g_ChocoboPaletteSource4[i * 4 + 1] << 0x10 | g_ChocoboPaletteSource4[i * 4 + 2] << 8 | g_ChocoboPaletteSource4[i * 4 + 3];
        g_ChocoboPaletteBuffer5[i] = g_ChocoboPaletteSource5[i * 4] << 0x18 | g_ChocoboPaletteSource5[i * 4 + 1] << 0x10 | g_ChocoboPaletteSource5[i * 4 + 2] << 8 | g_ChocoboPaletteSource5[i * 4 + 3];
        g_ChocoboPaletteBuffer6[i] = g_ChocoboPaletteSource6[i * 4] << 0x18 | g_ChocoboPaletteSource6[i * 4 + 1] << 0x10 | g_ChocoboPaletteSource6[i * 4 + 2] << 8 | g_ChocoboPaletteSource6[i * 4 + 3];
        g_ChocoboPaletteBuffer7[i] = g_ChocoboPaletteSource7[i * 4] << 0x18 | g_ChocoboPaletteSource7[i * 4 + 1] << 0x10 | g_ChocoboPaletteSource7[i * 4 + 2] << 8 | g_ChocoboPaletteSource7[i * 4 + 3];
        g_ChocoboPaletteBuffer8[i] = g_ChocoboPaletteSource8[i * 4] << 0x18 | g_ChocoboPaletteSource8[i * 4 + 1] << 0x10 | g_ChocoboPaletteSource8[i * 4 + 2] << 8 | g_ChocoboPaletteSource8[i * 4 + 3];
        g_ChocoboPaletteBuffer9[i] = g_ChocoboPaletteSource9[i * 4] << 0x18 | g_ChocoboPaletteSource9[i * 4 + 1] << 0x10 | g_ChocoboPaletteSource9[i * 4 + 2] << 8 | g_ChocoboPaletteSource9[i * 4 + 3];
    }
}
} /* extern "C" */
