// src/ff7/submarine/sub_terrain_data2.cpp
// Data-only object: D_0098A6E8.obj (Condor), .data 0x0098A6E8..0x00999718.
// No code. Six submarine level blocks of 0x2808 bytes each, in retail order. A block is the 64 x 64 map (4,096
// digit characters and a NUL), the 2,048-byte level record (SubmarineLevelBlock: header, the 12 x 12
// actor-definition table, zero tail) and the 128 x 8 route table. Each extent is the one sub_module_lifecycle.cpp copies with
// Mem_CopyBytesFast (4097, 2048 and 4096 bytes).

/* C++ TU (retail .cpp); extern "C" keeps C symbol linkage. */
#include "ff7/types/submarine.h"
extern "C" {

// Level block 0: the map.
// clang-format off
// GLOBAL: FF7 0x0098a6e8
unsigned char g_SubmarineLevel0Map[4097] EXE_DATA;
// clang-format on

// Level block 0: the level record, whose actor-definition table starts at its member offset 0x54.
// GLOBAL: FF7 0x0098b6f0
SubmarineLevelBlock g_SubmarineLevel0Record EXE_DATA;

// Level block 0: the route table.
// GLOBAL: FF7 0x0098bef0
int g_SubmarineLevel0RouteTable[128][8] EXE_DATA;

// Level block 1: the map.
// clang-format off
// GLOBAL: FF7 0x0098cef0
unsigned char g_SubmarineLevel1Map[4097] EXE_DATA;
// clang-format on

// Level block 1: the level record, whose actor-definition table starts at its member offset 0x54.
// GLOBAL: FF7 0x0098def8
SubmarineLevelBlock g_SubmarineLevel1Record EXE_DATA;

// Level block 1: the route table.
// GLOBAL: FF7 0x0098e6f8
int g_SubmarineLevel1RouteTable[128][8] EXE_DATA;

// Level block 2: the map.
// clang-format off
// GLOBAL: FF7 0x0098f6f8
unsigned char g_SubmarineLevel2Map[4097] EXE_DATA;
// clang-format on

// Level block 2: the level record, whose actor-definition table starts at its member offset 0x54.
// GLOBAL: FF7 0x00990700
SubmarineLevelBlock g_SubmarineLevel2Record EXE_DATA;

// Level block 2: the route table.
// GLOBAL: FF7 0x00990f00
int g_SubmarineLevel2RouteTable[128][8] EXE_DATA;

// Level block 3: the map.
// clang-format off
// GLOBAL: FF7 0x00991f00
unsigned char g_SubmarineLevel3Map[4097] EXE_DATA;
// clang-format on

// Level block 3: the level record, whose actor-definition table starts at its member offset 0x54.
// GLOBAL: FF7 0x00992f08
SubmarineLevelBlock g_SubmarineLevel3Record EXE_DATA;

// Level block 3: the route table.
// GLOBAL: FF7 0x00993708
int g_SubmarineLevel3RouteTable[128][8] EXE_DATA;

// Level block 4: the map.
// clang-format off
// GLOBAL: FF7 0x00994708
unsigned char g_SubmarineLevel4Map[4097] EXE_DATA;
// clang-format on

// Level block 4: the level record, whose actor-definition table starts at its member offset 0x54.
// GLOBAL: FF7 0x00995710
SubmarineLevelBlock g_SubmarineLevel4Record EXE_DATA;

// Level block 4: the route table.
// GLOBAL: FF7 0x00995f10
int g_SubmarineLevel4RouteTable[128][8] EXE_DATA;

// Level block 5: the map.
// clang-format off
// GLOBAL: FF7 0x00996f10
unsigned char g_SubmarineLevel5Map[4097] EXE_DATA;
// clang-format on

// Level block 5: the level record, whose actor-definition table starts at its member offset 0x54.
// GLOBAL: FF7 0x00997f18
SubmarineLevelBlock g_SubmarineLevel5Record EXE_DATA;

// Level block 5: the route table.
// GLOBAL: FF7 0x00998718
int g_SubmarineLevel5RouteTable[128][8] EXE_DATA;
} /* extern "C" */
