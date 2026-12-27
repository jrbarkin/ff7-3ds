// src/ff7/src/battle/battle_fx_summon_leviathan.cpp
// Original: unknown (no retail __FILE__ path names this TU)
// Contents: Battle effect for the Leviathan summon: loads resources, runs the camera script and
//   tidal wave timeline, and renders water burst models, spray particles, and foam sprites, with
//   vertex helpers.

/* C++ TU (retail .cpp); extern "C" keeps C symbol linkage. */
#include "lib/enums/sound.h"
#include "ff7/battle_tasks.h"
#include "ff7/types/battle.h"
#include "ff7/types/battle_summon.h"
#include "lib/types/graphics.h"
#include "ff7/enums/battle.h"
#include <stdlib.h>
#include "ff7/camera_script.h"
#include <string.h>
#include "ff7/api/battle.h"
#include "lib/api/graphics.h"
#include "ff7/api/menu.h"
#include "lib/api/sound.h"
#include "lib/codegen.h"
extern "C" {

struct BattleFxModelDraw;
struct BattleSummonLeviathanSpriteParticle;

#pragma intrinsic(abs)

#pragma intrinsic(memset)
#pragma intrinsic(memcpy)
// clang-format off
// The sound groups (0x0E, 0x11, 0x13) the effect registers; g_BattleSummonLeviathan_SoundGroupDefs points to them.
// GLOBAL: FF7 0x008f36d8
int g_BattleSummonLeviathan_SoundGroupIndices[4] EXE_DATA;
// GLOBAL: FF7 0x008f36e8
unsigned int g_BattleSummonLeviathan_SoundGroupDefs[2] = {(unsigned int)&g_BattleSummonLeviathan_SoundGroupIndices, 0x00000000};
// GLOBAL: FF7 0x008f36f0
unsigned char g_BattleSummonLeviathan_FragmentVelocities[4368] EXE_DATA;
// GLOBAL: FF7 0x008f4800
unsigned char g_rawData_008f4800[24] EXE_DATA;
// GLOBAL: FF7 0x008f4818
int g_BattleSummonLeviathan_ResourceDefs = 0x006400B1;
int g_BattleSummonLeviathan_ResourceDefsHeadPtr[1] = {
    (int)((char *)&g_BattleFxSummonLeviathanResourceNames + 0x0)
};
// GLOBAL: FF7 0x008f4820
int g_BattleSummonLeviathan_ModelMeshBlob[7726] EXE_DATA = {
    0x0, 0x0, 0x0, 0, (int)((char *)&g_BattleFxSummonLeviathanResourceNames + 0xc), 0x0,
    0x0, 0x0, 0, (int)((char *)&g_BattleFxSummonLeviathanResourceNames + 0x18), 0x0, 0x0,
    0x0, 0, (int)((char *)&g_BattleFxSummonLeviathanResourceNames + 0x24), 0x0, 0x0, 0x0,
    0, (int)((char *)&g_BattleFxSummonLeviathanResourceNames + 0x30), 0x0, 0x0, 0x0, 0,
    (int)((char *)&g_BattleFxSummonLeviathanResourceNames + 0x38), 0x0, 0x0, 0x0, 0, (int)((char *)&g_BattleFxSummonLeviathanResourceNames + 0x40),
    (int)((char *)&g_BattleFxSummonLeviathanResourceNames + 0x4c), 0x0, 0x0, 0, (int)((char *)&g_BattleFxSummonLeviathanResourceNames + 0x58), 0x0,
    0x0, 0x0, 0, (int)((char *)&g_BattleFxSummonLeviathanResourceNames + 0x64), 0x0, 0x0,
    0x0, 0x0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, (int)((char *)&g_BattleSummonLeviathan_ModelMeshBlob + 0xb0), (int)((char *)&g_BattleSummonLeviathan_ModelMeshBlob + 0xfb0)
};
int g_BattleSummonLeviathan_ModelMeshBlobDataTail[6] = {
    (int)((char *)&g_BattleSummonLeviathan_ModelMeshBlob + 0x1eb0), (int)((char *)&g_BattleSummonLeviathan_ModelMeshBlob + 0x2db0), (int)((char *)&g_BattleSummonLeviathan_ModelMeshBlob + 0x3cb0), (int)((char *)&g_BattleSummonLeviathan_ModelMeshBlob + 0x4bb0), (int)((char *)&g_BattleSummonLeviathan_ModelMeshBlob + 0x5ab0), (int)((char *)&g_BattleSummonLeviathan_ModelMeshBlob + 0x69b0)
};
// GLOBAL: FF7 0x008fc0f0
// PORT(arm): retail literals 0xBDD3A0/0xBDE2B8 pointed into these BSS buffers; point at the port pads (+8 as in retail).
extern unsigned char g_bssPad_00bdd3a0[3840];
extern unsigned char g_bssPad_00bde2b0[6008];
BattleFxVertexOffsetVec *g_BattleSummonLeviathan_VertexOffsets = (struct BattleFxVertexOffsetVec *)&g_bssPad_00bdd3a0;
// GLOBAL: FF7 0x008fc0f4
struct BattleFxLeviathanParticle *g_BattleSummonLeviathan_ParticleStates = (struct BattleFxLeviathanParticle *)(g_bssPad_00bde2b0 + 8);
// GLOBAL: FF7 0x008fc0f8
unsigned char g_BattleSummonLeviathan_CameraScript1[200] EXE_DATA;
// GLOBAL: FF7 0x008fc1c0
unsigned char g_BattleSummonLeviathan_CameraScript2[8] EXE_DATA;
// GLOBAL: FF7 0x008fc1c8
struct BattleSummonLeviathan_TimelineData g_BattleSummonLeviathan_TimelineData EXE_DATA;
unsigned char g_rawData_008fc2a4[4] = {0x20, 0x00, 0x00, 0x00};
// GLOBAL: FF7 0x008fc2a8
int g_BattleSummonLeviathan_PolyBlockReq[3] EXE_DATA;
unsigned char g_rawData_008fc2b4[4] = {0x20, 0x00, 0x00, 0x00};
// GLOBAL: FF7 0x008fc2b8
struct BattleFxLeviathanSpriteColor g_BattleSummonLeviathan_SpriteColorData EXE_DATA;
// GLOBAL: FF7 0x008fc2d8
unsigned char g_BattleSummonLeviathan_QuadReq[8] EXE_DATA;
// GLOBAL: FF7 0x008fc2e0
struct BattleSummonLeviathan_SpriteConfig g_BattleSummonLeviathan_SpriteConfig EXE_DATA;
unsigned char g_rawData_008fc2fc[4] = {0x20, 0x00, 0x00, 0x00};
// GLOBAL: FF7 0x008fc300
short g_BattleSummonLeviathan_ScaleVectorX = 4096;
// GLOBAL: FF7 0x008fc308
short g_BattleSummonLeviathan_ScaleVectorY[4] EXE_DATA;
// GLOBAL: FF7 0x008fc310
short g_BattleSummonLeviathan_ScaleVectorZ = 4096;
unsigned char g_rawData_008fc314[4] = {0x00, 0x00, 0x38, 0xff};
// GLOBAL: FF7 0x008fc318
struct BattleSummonLeviathan_SpriteColorConfig g_BattleSummonLeviathan_SpriteColorConfig EXE_DATA;
// GLOBAL: FF7 0x008fc328
struct BattleSummonLeviathan_ModelReq1 g_BattleSummonLeviathan_ModelReq1 EXE_DATA;
unsigned char g_rawData_008fc334[4] = {0x88, 0x00, 0x00, 0x00};
// GLOBAL: FF7 0x008fc338
struct BattleSummonLeviathan_ModelReq2 g_BattleSummonLeviathan_ModelReq2 EXE_DATA;
unsigned char g_rawData_008fc354[4] = {0xc0, 0x00, 0x00, 0x00};
// GLOBAL: FF7 0x008fc358
unsigned char g_rawData_008fc358[8] EXE_DATA;
// GLOBAL: FF7 0x008fc360
int g_BattleSummonLeviathan_RotAngles = 0x08000000;
// GLOBAL: FF7 0x008fc368
struct BattleSummonLeviathan_ModelReq3 g_BattleSummonLeviathan_ModelReq3 EXE_DATA;
// GLOBAL: FF7 0x008fc380
BattleFxQuadCornerColors g_BattleSummonLeviathan_QuadColor EXE_DATA;
// GLOBAL: FF7 0x008fc388
short g_BattleSummonLeviathan_TransVector[3] EXE_DATA;
unsigned char g_BattleFxSummonLeviathanResourceNames[112] =
    "water_1.rsd\0"
    "wave_1.rsd\0\0"
    "wave_22.rsd\0"
    "test.rsd\0\0\0\0"
    "108.rsd\0"
    "108.rsd\0"
    "wavehit.tim\0"
    "wavehit.spt\0"
    "water.TIM\0\0\0"
    "WATER_1.TIM";
// GLOBAL: FF7 0x00bdc998
PsxMatrix g_BattleSummonLeviathan_TransformMatrix = {0};
// GLOBAL: FF7 0x00bdc9b8
struct BattleFxLeviathanVertexDelta g_BattleSummonLeviathan_VertexDeltaTable[301] = {0};
unsigned char g_bssPad_00bdd320[20] = {0};
// GLOBAL: FF7 0x00bdd334
struct BattleActor *g_BattleSummonLeviathan_TargetCombatant1 = 0;
// GLOBAL: FF7 0x00bdd338
struct BattleFxLeviathanPart *g_BattleSummonLeviathan_ModelPairSlot = 0;
unsigned char g_bssPad_00bdd33c[4] = {0};
// GLOBAL: FF7 0x00bdd340
CameraScriptTrack g_BattleSummonLeviathanCameraFocus = {0};
// GLOBAL: FF7 0x00bdd36c
struct BattleTaskSlot *g_BattleSummonLeviathan_PulsingModelTaskSlot = 0;
// GLOBAL: FF7 0x00bdd370
struct BattleActor *g_BattleSummonLeviathan_TargetCombatant2 = 0;
// GLOBAL: FF7 0x00bdd374
int g_BattleSummonLeviathan_ActiveVertexCount = 0;
// GLOBAL: FF7 0x00bdd378
struct BattleSummonLeviathan_TargetMask g_BattleSummonLeviathan_TargetMask = {0};
unsigned char g_bssPad_00bdd3a0[3840] = {0};
// GLOBAL: FF7 0x00bde2a0
short g_BattleSummonLeviathan_TargetIndex1 = 0;
// GLOBAL: FF7 0x00bde2a4
CameraScriptTrack * g_pBattleSummonLeviathanCameraTrack = 0;
// GLOBAL: FF7 0x00bde2a8
short g_BattleSummonLeviathan_TargetIndex2 = 0;
// GLOBAL: FF7 0x00bde2ac
CameraScriptTrack * g_pBattleSummonLeviathanCameraOther = 0;
unsigned char g_bssPad_00bde2b0[6008] = {0};
// GLOBAL: FF7 0x00bdfa28
CameraScriptTrack g_BattleSummonLeviathanCameraEye = {0};
// GLOBAL: FF7 0x00bdfa58
struct BattleFxThrowTrailPoint g_BattleSummonLeviathan_VertexPosAccum = {0};
#define g_BattleSummonLeviathan_VertexPosAccums (&g_BattleSummonLeviathan_VertexPosAccum)
unsigned char g_bssPad_00bdfa60[2392] = {0};
// GLOBAL: FF7 0x00be03b8
struct GfxTableCursor *g_BattleSummonLeviathan_LoadedRes = 0;
unsigned char g_bssPad_00be03bc[4] = {0};
// GLOBAL: FF7 0x00be03c0
struct BattleSummonLeviathan_RotVector2 g_BattleSummonLeviathan_RotVector1 = {0};
// GLOBAL: FF7 0x00be03c4
short g_BattleSummonLeviathan_AnglePitch1 = 0;
// GLOBAL: FF7 0x00be03c8
int g_BattleSummonLeviathan_MeshPartIndex = 0;
unsigned char g_bssPad_00be03cc[4] = {0};
unsigned char g_bssPad_00be03d0[32] = {0};
// GLOBAL: FF7 0x00be03f0
struct BattleSummonLeviathan_RotVector2 g_BattleSummonLeviathan_RotVector2 = {0};
// GLOBAL: FF7 0x00be03f4
short g_BattleSummonLeviathan_AngleYaw1 = 0;
// GLOBAL: FF7 0x00be03f8
struct BattleSummonLeviathan_RotVector2 g_BattleSummonLeviathan_RotVector3 = {0};
// GLOBAL: FF7 0x00be03fc
short g_BattleSummonLeviathan_AngleRoll1 = 0;
// GLOBAL: FF7 0x00be0400
short g_BattleSummonLeviathan_ScaleVector1 = 0;
unsigned char g_bssPad_00be0404[4] = {0};
// GLOBAL: FF7 0x00be0408
short g_BattleSummonLeviathan_ScaleVector2 = 0;
unsigned char g_bssPad_00be040c[4] = {0};
unsigned char g_bssPad_00be0410[16] = {0};
// GLOBAL: FF7 0x00be0420
short g_BattleSummonLeviathan_ScaleVector3 = 0;
unsigned char g_bssPad_00be0424[4] = {0};
// GLOBAL: FF7 0x00be0428
short g_BattleSummonLeviathan_ScaleVector4 = 0;
unsigned char g_bssPad_00be042c[4] = {0};
unsigned char g_bssPad_00be0430[16] = {0};
// GLOBAL: FF7 0x00be0440
short g_BattleSummonLeviathan_RotAngle1 = 0;
unsigned char g_bssPad_00be0444[4] = {0};
// GLOBAL: FF7 0x00be0448
int g_BattleSummonLeviathan_RotAngle2 = 0;
unsigned char g_bssPad_00be044c[4] = {0};
// GLOBAL: FF7 0x00be0450
int g_BattleSummonLeviathan_RotVector4 = 0;
unsigned char g_bssPad_00be0454[4] = {0};
// GLOBAL: FF7 0x00be0458
short g_BattleSummonLeviathan_RotStepVector[3] = {0};
// clang-format on



/*
 * Loads resources for the Leviathan summon effect when not already loaded.
 */
// FUNCTION: FF7 0x005b02e0
void __cdecl BattleFx_SummonLoadResLeviathan(void)
{
    GfxModelTableBank *handle;
    GfxResourceRequest reqStorage;
    int resourceCount;
    char pathBuffer[200];
    GfxResourceRequest *pResRequest;
    int resTable;

    if (g_pBattle3dScene != 0 && g_BattleSummonLeviathan_LoadedRes == 0) {
        resourceCount = 9;
        resTable = (int)&g_BattleSummonLeviathan_ResourceDefs;
        handle = (GfxModelTableBank *)(g_pBattle3dScene->modelTableBank);
        pResRequest = &reqStorage;
        Gfx_InitResourceRequest(pResRequest);
        pResRequest->groupTag = 0;
        // STRING: FF7 0x008fc400
        pResRequest->resourcePath = BattleFx_BuildResourcePath("SUMMON/riva", pathBuffer);
        Gfx_LoadModelTableIfAbsent(resourceCount, resTable, pResRequest, &g_BattleSummonLeviathan_LoadedRes, handle);
        SfxRegisterSoundGroups((struct SoundGroup **)&g_BattleSummonLeviathan_SoundGroupDefs);
    }
}

/*
 * Computes midpoint delta for Leviathan mesh vertices.
 */
// FUNCTION: FF7 0x005b0381
void __cdecl BattleFx_SummonLeviathanHalfDeltaVertexPart(int vertexIndex, float *center)
{
    struct {
        int vertexZ;
        int vertexY;
        int vertexX;
        int source;
        int base;
        float scale;
    } frame; /* Stack frame layout: see FRAME UNION in lib/codegen.h. */

    frame.scale = 0.5f;
    frame.base = ((int *)((char *)&g_BattleSummonLeviathan_ModelMeshBlob + 0x78b0))[g_BattleSummonLeviathan_MeshPartIndex];
    frame.source = frame.base + vertexIndex * 8;
    frame.vertexX = *(short *)frame.source;
    g_BattleSummonLeviathan_VertexOffsets[vertexIndex].offsetX = (short)(((float)frame.vertexX - center[0]) * frame.scale);
    frame.vertexY = *(short *)(frame.source + 2);
    g_BattleSummonLeviathan_VertexOffsets[vertexIndex].offsetY = (short)(((float)frame.vertexY - center[1]) * frame.scale);
    frame.vertexZ = *(short *)(frame.source + 4);
    g_BattleSummonLeviathan_VertexOffsets[vertexIndex].offsetZ = (short)(((float)frame.vertexZ - center[2]) * frame.scale);
}

/*
 * Offsets vertex coordinates to floating point buffer for Leviathan.
 */
// FUNCTION: FF7 0x005b0425
void __cdecl BattleFx_SummonLeviathanOffsetVertexPartToFloat(int vertexIndex, BattleFxSlowBlendVertex *srcVec, BattleFxSlowBlendVertex *dstVec)
{
    int offsetX;
    int y;
    int offsetZ;

    offsetX = g_BattleSummonLeviathan_VertexOffsets[vertexIndex].offsetX;
    dstVec->x = offsetX + srcVec->x;
    y = g_BattleSummonLeviathan_VertexOffsets[vertexIndex].offsetY;
    dstVec->y = y + srcVec->y;
    offsetZ = g_BattleSummonLeviathan_VertexOffsets[vertexIndex].offsetZ;
    dstVec->z = offsetZ + srcVec->z;
}

/*
 * Main entry point initializing tasks and cameras for Leviathan.
 */
// FUNCTION: FF7 0x005b048b
int __cdecl BattleFx_SummonEnterLeviathan(int targetMask, int actorIdx)
{
    int field;

    g_BattleOverlayDrawListHead = Gfx_GetPsxPacketScratchPtr();
    g_BattleSummonLeviathan_AnglePitch1 = 0;
    g_BattleSummonLeviathan_RotVector1.angleY = g_BattleSummonLeviathan_AnglePitch1;
    g_BattleSummonLeviathan_RotVector1.angleX = g_BattleSummonLeviathan_RotVector1.angleY;
    BattleFx_SummonLoadResLeviathan();
    field = Gfx_ModelTableGetRenderObject(4, g_BattleSummonLeviathan_LoadedRes);
    if (field != 0) {
        g_BattleSummonLeviathan_MeshPartIndex = 0;
        Gfx_ForEachPolygonSetPart((DxGroupPartCallback)BattleFx_SummonLeviathanHalfDeltaVertexPart, *(int *)((char *)field + 4));
        Gfx_ForEachPolygonSetPart((DxGroupPartCallback)BattleFx_SummonLeviathanOffsetVertexPartToFloat, *(int *)((char *)field + 4));
    }
    field = Gfx_ModelTableGetRenderObject(5, g_BattleSummonLeviathan_LoadedRes);
    if (field != 0) {
        g_BattleSummonLeviathan_MeshPartIndex = 0;
        Gfx_ForEachPolygonSetPart((DxGroupPartCallback)BattleFx_SummonLeviathanOffsetVertexPartToFloat, *(int *)((char *)field + 4));
    }
    BattleFx_SummonBeginLeviathan(targetMask, actorIdx);
    return 0;
}

/*
 * Starts the effect: sets up the target mask, its rotation matrix and translation, spawns the
 * timeline task and runs one of the two camera scripts, picked at random.
 */
// FUNCTION: FF7 0x005b055b
void __cdecl BattleFx_SummonBeginLeviathan(int targetMask, int actorIdx)
{
    int unused; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    SVECTOR centroidBuffer;
    BattleFxLeviathanTimelineTask *task;

    g_BattleSummonLeviathan_TargetMask.transX = 0;
    g_BattleSummonLeviathan_TargetMask.transY = 0;
    Battle_GetActorMaskCentroid((g_BattleSummonLeviathan_TargetMask.targetMask) = targetMask, &centroidBuffer.vx);
    if (centroidBuffer.vz > g_BattleActorRecords[actorIdx].posZ) {
        g_BattleSummonLeviathan_TargetMask.transZ = centroidBuffer.vz - 5000;
    } else {
        g_BattleSummonLeviathan_RotVector1.angleY = 0x800 /* 180 deg */;
        g_BattleSummonLeviathan_TargetMask.transZ = centroidBuffer.vz + 5000;
    }
    RotMatrix((SVECTOR *)&g_BattleSummonLeviathan_RotVector1, &g_BattleSummonLeviathan_TargetMask.rotationMatrix);
    (g_BattleSummonLeviathan_TargetMask.targetMask) = targetMask;
    g_BattleSummonLeviathan_TargetIndex1 = actorIdx;
    g_BattleSummonLeviathan_TargetCombatant2 = &g_BattleActorRecords[g_BattleSummonLeviathan_TargetIndex1];
    g_BattleSummonLeviathan_TargetIndex2 = 3;
    g_BattleSummonLeviathan_TargetCombatant1 = &g_BattleActorRecords[g_BattleSummonLeviathan_TargetIndex2];
    task = (BattleFxLeviathanTimelineTask *)BATTLE_NEW_TASK_SLOT(BattleFx_SummonLeviathanTimelineTask);
    task->posX = 0;
    task->posY = 0xF830;
    task->posZ = 0;
    task->actorId = g_BattleSpecialActorId;
    task->targetIndex = actorIdx;
    if ((rand() & 0x100) != 0) {
        BattleFx_LeviathanSpawnCameraScript(&g_BattleSummonLeviathan_CameraScript1, &g_BattleSummonLeviathan_TargetMask.rotationMatrix, actorIdx);
    } else {
        BattleFx_LeviathanSpawnCameraScript(&g_BattleSummonLeviathan_CameraScript2, &g_BattleSummonLeviathan_TargetMask.rotationMatrix, actorIdx);
    }
    g_BattleStageHideFlags |= 8;
}

/*
 * Spawns camera script task for Leviathan.
 */
// FUNCTION: FF7 0x005b06d6
void __cdecl BattleFx_LeviathanSpawnCameraScript(void *cameraScript, void *matrix, int targetIndex)
{
    BattleFxLeviathanCameraTask *task;

    task = (BattleFxLeviathanCameraTask *)BATTLE_NEW_TASK_SLOT(BattleFx_LeviathanRunCameraScript);
    task->cameraScript = (int)cameraScript;
    task->matrix = (int)matrix;
    task->targetIndex = targetIndex;
}

/*
 * Executes scripted camera movements and keyframes for Leviathan.
 */
// FUNCTION: FF7 0x005b0716
void __cdecl BattleFx_LeviathanRunCameraScript(void)
{
    /* The locals are declared in this order and with the unused slots because VC5 orders stack slots by name hash. */
    CameraScriptTask *taskPtr;
    int *wideVec;
    int easedVal;
    CameraScriptVector *scratchVector;
    int trackIndex;
    int bits;
    CameraScriptVector *pOtherVec;
    int v;
    int x[66];
    short opcode;

    taskPtr = (CameraScriptTask *)BATTLE_CURRENT_TASK_SLOT;
    scratchVector = (CameraScriptVector *)Gfx_GetPsxScratchpadPtr(0);
    pOtherVec = scratchVector + 1;
    wideVec = (int *)(pOtherVec + 1);
    if (g_BattleIsPaused == 0) {
        if (taskPtr->initialized == 0) {
            g_BattleSummonLeviathanCameraEye.frames = 0;
            g_BattleSummonLeviathanCameraFocus.frames = 0;
            g_BattleSummonLeviathanCameraEye.actor = -1;
            g_BattleSummonLeviathanCameraFocus.actor = -1;
            taskPtr->initialized = 1;
        }
        while (g_BattleSummonLeviathanCameraEye.frames == 0 || g_BattleSummonLeviathanCameraFocus.frames == 0) {
            opcode = *taskPtr->cursor++;
            if (opcode & 0x40) {
                g_pBattleSummonLeviathanCameraTrack = &g_BattleSummonLeviathanCameraEye;
                g_pBattleSummonLeviathanCameraOther = &g_BattleSummonLeviathanCameraFocus;
            } else {
                g_pBattleSummonLeviathanCameraTrack = &g_BattleSummonLeviathanCameraFocus;
                g_pBattleSummonLeviathanCameraOther = &g_BattleSummonLeviathanCameraEye;
            }
            g_pBattleSummonLeviathanCameraTrack->mode = opcode & ~0xc0;
            switch (g_pBattleSummonLeviathanCameraTrack->mode) {
            case SUMMON_CAMERA_WAIT:
                g_pBattleSummonLeviathanCameraTrack->frames = BattleFx_LeviathanReadCameraScriptOperand(&taskPtr->cursor);
                break;
            case SUMMON_CAMERA_SET_POSITION:
                g_pBattleSummonLeviathanCameraTrack->position.x = *taskPtr->cursor++;
                g_pBattleSummonLeviathanCameraTrack->position.y = *taskPtr->cursor++;
                g_pBattleSummonLeviathanCameraTrack->position.z = *taskPtr->cursor++;
                break;
            case SUMMON_CAMERA_MOVE_LINEAR:
                g_pBattleSummonLeviathanCameraTrack->frames = BattleFx_LeviathanReadCameraScriptOperand(&taskPtr->cursor);
                g_pBattleSummonLeviathanCameraTrack->velocity.x = (*taskPtr->cursor++ - g_pBattleSummonLeviathanCameraTrack->position.x) / g_pBattleSummonLeviathanCameraTrack->frames;
                g_pBattleSummonLeviathanCameraTrack->velocity.y = (*taskPtr->cursor++ - g_pBattleSummonLeviathanCameraTrack->position.y) / g_pBattleSummonLeviathanCameraTrack->frames;
                g_pBattleSummonLeviathanCameraTrack->velocity.z = (*taskPtr->cursor++ - g_pBattleSummonLeviathanCameraTrack->position.z) / g_pBattleSummonLeviathanCameraTrack->frames;
                break;
            case SUMMON_CAMERA_MOVE_ORBIT:
                scratchVector->x = g_pBattleSummonLeviathanCameraOther->position.x - g_pBattleSummonLeviathanCameraTrack->position.x;
                scratchVector->y = g_pBattleSummonLeviathanCameraOther->position.y - g_pBattleSummonLeviathanCameraTrack->position.y;
                scratchVector->z = g_pBattleSummonLeviathanCameraOther->position.z - g_pBattleSummonLeviathanCameraTrack->position.z;
                g_pBattleSummonLeviathanCameraTrack->distance = SqrtToInt(scratchVector->x * scratchVector->x + scratchVector->y * scratchVector->y + scratchVector->z * scratchVector->z);
                g_pBattleSummonLeviathanCameraTrack->base = g_pBattleSummonLeviathanCameraTrack->position;
                g_pBattleSummonLeviathanCameraTrack->frames = BattleFx_LeviathanReadCameraScriptOperand(&taskPtr->cursor);
                scratchVector->x = *taskPtr->cursor++;
                scratchVector->y = *taskPtr->cursor++;
                scratchVector->z = *taskPtr->cursor++;
                g_pBattleSummonLeviathanCameraTrack->velocity.x = (scratchVector->x - g_pBattleSummonLeviathanCameraTrack->position.x) / g_pBattleSummonLeviathanCameraTrack->frames;
                g_pBattleSummonLeviathanCameraTrack->velocity.y = (scratchVector->y - g_pBattleSummonLeviathanCameraTrack->position.y) / g_pBattleSummonLeviathanCameraTrack->frames;
                g_pBattleSummonLeviathanCameraTrack->velocity.z = (scratchVector->z - g_pBattleSummonLeviathanCameraTrack->position.z) / g_pBattleSummonLeviathanCameraTrack->frames;
                switch (g_pBattleSummonLeviathanCameraOther->mode) {
                case SUMMON_CAMERA_MOVE_LINEAR:
                    pOtherVec->x = g_pBattleSummonLeviathanCameraOther->position.x + g_pBattleSummonLeviathanCameraOther->velocity.x * g_pBattleSummonLeviathanCameraOther->frames;
                    pOtherVec->y = g_pBattleSummonLeviathanCameraOther->position.y + g_pBattleSummonLeviathanCameraOther->velocity.y * g_pBattleSummonLeviathanCameraOther->frames;
                    pOtherVec->z = g_pBattleSummonLeviathanCameraOther->position.z + g_pBattleSummonLeviathanCameraOther->velocity.z * g_pBattleSummonLeviathanCameraOther->frames;
                    break;
                default:
                    pOtherVec->x = g_pBattleSummonLeviathanCameraOther->position.x;
                    pOtherVec->y = g_pBattleSummonLeviathanCameraOther->position.y;
                    pOtherVec->z = g_pBattleSummonLeviathanCameraOther->position.z;
                    break;
                }
                scratchVector->x -= pOtherVec->x;
                scratchVector->y -= pOtherVec->y;
                scratchVector->z -= pOtherVec->z;
                g_pBattleSummonLeviathanCameraTrack->delta = (SqrtToInt(scratchVector->x * scratchVector->x + scratchVector->y * scratchVector->y + scratchVector->z * scratchVector->z) - g_pBattleSummonLeviathanCameraTrack->distance) / g_pBattleSummonLeviathanCameraTrack->frames;
                break;
            case SUMMON_CAMERA_MOVE_ACCEL:
                g_pBattleSummonLeviathanCameraTrack->frames = BattleFx_LeviathanReadCameraScriptOperand(&taskPtr->cursor);
                scratchVector->x = *taskPtr->cursor++ - g_pBattleSummonLeviathanCameraTrack->position.x;
                scratchVector->y = *taskPtr->cursor++ - g_pBattleSummonLeviathanCameraTrack->position.y;
                scratchVector->z = *taskPtr->cursor++ - g_pBattleSummonLeviathanCameraTrack->position.z;
                g_pBattleSummonLeviathanCameraTrack->base.x = ((scratchVector->x - g_pBattleSummonLeviathanCameraTrack->velocity.x * g_pBattleSummonLeviathanCameraTrack->frames) * 2) / (g_pBattleSummonLeviathanCameraTrack->frames * g_pBattleSummonLeviathanCameraTrack->frames);
                g_pBattleSummonLeviathanCameraTrack->base.y = ((scratchVector->y - g_pBattleSummonLeviathanCameraTrack->velocity.y * g_pBattleSummonLeviathanCameraTrack->frames) * 2) / (g_pBattleSummonLeviathanCameraTrack->frames * g_pBattleSummonLeviathanCameraTrack->frames);
                g_pBattleSummonLeviathanCameraTrack->base.z = ((scratchVector->z - g_pBattleSummonLeviathanCameraTrack->velocity.z * g_pBattleSummonLeviathanCameraTrack->frames) * 2) / (g_pBattleSummonLeviathanCameraTrack->frames * g_pBattleSummonLeviathanCameraTrack->frames);
                break;
            case SUMMON_CAMERA_MOVE_EASED:
                g_pBattleSummonLeviathanCameraTrack->frames = BattleFx_LeviathanReadCameraScriptOperand(&taskPtr->cursor);
                g_pBattleSummonLeviathanCameraTrack->easing = *taskPtr->cursor++;
                g_pBattleSummonLeviathanCameraTrack->distance = 0;
                g_pBattleSummonLeviathanCameraTrack->delta = 0x1000 / g_pBattleSummonLeviathanCameraTrack->frames;
                g_pBattleSummonLeviathanCameraTrack->base.x = g_pBattleSummonLeviathanCameraTrack->position.x;
                g_pBattleSummonLeviathanCameraTrack->base.y = g_pBattleSummonLeviathanCameraTrack->position.y;
                g_pBattleSummonLeviathanCameraTrack->base.z = g_pBattleSummonLeviathanCameraTrack->position.z;
                g_pBattleSummonLeviathanCameraTrack->velocity.x = *taskPtr->cursor++ - g_pBattleSummonLeviathanCameraTrack->position.x;
                g_pBattleSummonLeviathanCameraTrack->velocity.y = *taskPtr->cursor++ - g_pBattleSummonLeviathanCameraTrack->position.y;
                g_pBattleSummonLeviathanCameraTrack->velocity.z = *taskPtr->cursor++ - g_pBattleSummonLeviathanCameraTrack->position.z;
                break;
            case SUMMON_CAMERA_ATTACH_BONE:
                if ((g_pBattleSummonLeviathanCameraTrack->actor = *taskPtr->cursor++) == 0)
                    g_pBattleSummonLeviathanCameraTrack->actor = taskPtr->actor;
                g_pBattleSummonLeviathanCameraTrack->bone = *taskPtr->cursor++;
                break;
            case SUMMON_CAMERA_DETACH:
                g_pBattleSummonLeviathanCameraTrack->actor = -1;
                break;
            case SUMMON_CAMERA_WAIT_NO_WRITEBACK:
                g_pBattleSummonLeviathanCameraTrack->frames = BattleFx_LeviathanReadCameraScriptOperand(&taskPtr->cursor);
                break;
            case SUMMON_CAMERA_SET_SCRIPT_VALUE:
                g_BattleCameraScriptValue = *taskPtr->cursor++;
                break;
            default:
                taskPtr->active = -1;
                return;
            }
        }
        g_pBattleSummonLeviathanCameraTrack = &g_BattleSummonLeviathanCameraEye;
        g_pBattleSummonLeviathanCameraOther = &g_BattleSummonLeviathanCameraFocus;
        for (trackIndex = 0; trackIndex < 2; trackIndex++) {
            switch (g_pBattleSummonLeviathanCameraTrack->mode) {
            case SUMMON_CAMERA_WAIT:
                break;
            case SUMMON_CAMERA_MOVE_ACCEL:
                g_pBattleSummonLeviathanCameraTrack->velocity.x += g_pBattleSummonLeviathanCameraTrack->base.x;
                g_pBattleSummonLeviathanCameraTrack->velocity.y += g_pBattleSummonLeviathanCameraTrack->base.y;
                g_pBattleSummonLeviathanCameraTrack->velocity.z += g_pBattleSummonLeviathanCameraTrack->base.z;
            case SUMMON_CAMERA_MOVE_LINEAR:
                g_pBattleSummonLeviathanCameraTrack->position.x += g_pBattleSummonLeviathanCameraTrack->velocity.x;
                g_pBattleSummonLeviathanCameraTrack->position.y += g_pBattleSummonLeviathanCameraTrack->velocity.y;
                g_pBattleSummonLeviathanCameraTrack->position.z += g_pBattleSummonLeviathanCameraTrack->velocity.z;
                break;
            case SUMMON_CAMERA_MOVE_ORBIT:
                g_pBattleSummonLeviathanCameraTrack->base.x += g_pBattleSummonLeviathanCameraTrack->velocity.x;
                g_pBattleSummonLeviathanCameraTrack->base.y += g_pBattleSummonLeviathanCameraTrack->velocity.y;
                g_pBattleSummonLeviathanCameraTrack->base.z += g_pBattleSummonLeviathanCameraTrack->velocity.z;
                g_pBattleSummonLeviathanCameraTrack->distance += g_pBattleSummonLeviathanCameraTrack->delta;
                wideVec[0] = g_pBattleSummonLeviathanCameraOther->position.x - g_pBattleSummonLeviathanCameraTrack->base.x;
                wideVec[1] = g_pBattleSummonLeviathanCameraOther->position.y - g_pBattleSummonLeviathanCameraTrack->base.y;
                wideVec[2] = g_pBattleSummonLeviathanCameraOther->position.z - g_pBattleSummonLeviathanCameraTrack->base.z;
                VectorNormalToSVector(wideVec, (short *)scratchVector);
                g_pBattleSummonLeviathanCameraTrack->position.x = g_pBattleSummonLeviathanCameraOther->position.x - ((scratchVector->x * g_pBattleSummonLeviathanCameraTrack->distance) >> 12);
                g_pBattleSummonLeviathanCameraTrack->position.y = g_pBattleSummonLeviathanCameraOther->position.y - ((scratchVector->y * g_pBattleSummonLeviathanCameraTrack->distance) >> 12);
                g_pBattleSummonLeviathanCameraTrack->position.z = g_pBattleSummonLeviathanCameraOther->position.z - ((scratchVector->z * g_pBattleSummonLeviathanCameraTrack->distance) >> 12);
                break;
            case SUMMON_CAMERA_MOVE_EASED:
                g_pBattleSummonLeviathanCameraTrack->distance += g_pBattleSummonLeviathanCameraTrack->delta;
                easedVal = g_pBattleSummonLeviathanCameraTrack->distance;
                easedVal = BattleFx_LeviathanApplyCameraEasing(easedVal, g_pBattleSummonLeviathanCameraTrack->easing);
                g_pBattleSummonLeviathanCameraTrack->position.x = g_pBattleSummonLeviathanCameraTrack->base.x + ((g_pBattleSummonLeviathanCameraTrack->velocity.x * easedVal) >> 12);
                g_pBattleSummonLeviathanCameraTrack->position.y = g_pBattleSummonLeviathanCameraTrack->base.y + ((g_pBattleSummonLeviathanCameraTrack->velocity.y * easedVal) >> 12);
                g_pBattleSummonLeviathanCameraTrack->position.z = g_pBattleSummonLeviathanCameraTrack->base.z + ((g_pBattleSummonLeviathanCameraTrack->velocity.z * easedVal) >> 12);
                break;
            }
            g_pBattleSummonLeviathanCameraTrack->frames--;
            g_pBattleSummonLeviathanCameraTrack = &g_BattleSummonLeviathanCameraFocus;
            g_pBattleSummonLeviathanCameraOther = &g_BattleSummonLeviathanCameraEye;
        }
    }
    if (taskPtr->matrix) {
        if (g_BattleSummonLeviathanCameraEye.mode != SUMMON_CAMERA_WAIT_NO_WRITEBACK) {
            SetRotMatrix((void *)taskPtr->matrix);
            SetTransMatrix((void *)taskPtr->matrix);
            if (g_BattleSummonLeviathanCameraEye.actor == -1) {
                RotTransPoint(&g_BattleSummonLeviathanCameraEye.position, wideVec, &bits);
                g_BattleCameraPosition.cameraPosX = wideVec[0];
                g_BattleCameraPosition.cameraPosY = wideVec[1];
                g_BattleCameraPosZ = wideVec[2];
            } else {
                RotateSVectorByInstalledMatrix(&g_BattleSummonLeviathanCameraEye.position, wideVec);
                if (g_BattleSummonLeviathanCameraEye.bone != -1) {
                    Battle_GetBoneWorldPos(g_BattleSummonLeviathanCameraEye.actor, g_BattleSummonLeviathanCameraEye.bone, (short *)scratchVector);
                } else {
                    scratchVector->x = g_BattleActorRecords[g_BattleSummonLeviathanCameraEye.actor].posX;
                    scratchVector->y = g_BattleActorRecords[g_BattleSummonLeviathanCameraEye.actor].posY;
                    scratchVector->z = g_BattleActorRecords[g_BattleSummonLeviathanCameraEye.actor].posZ;
                }
                g_BattleCameraPosition.cameraPosX = wideVec[0] + scratchVector->x;
                g_BattleCameraPosition.cameraPosY = wideVec[1] + scratchVector->y;
                g_BattleCameraPosZ = wideVec[2] + scratchVector->z;
                SetRotMatrix((void *)taskPtr->matrix);
                SetTransMatrix((void *)taskPtr->matrix);
            }
        }
        if (g_BattleSummonLeviathanCameraFocus.mode != SUMMON_CAMERA_WAIT_NO_WRITEBACK) {
            if (g_BattleSummonLeviathanCameraFocus.actor == -1) {
                RotTransPoint(&g_BattleSummonLeviathanCameraFocus.position, wideVec, &bits);
                g_BattleCameraFocalPoint.focalPointX = wideVec[0];
                g_BattleCameraFocalPoint.focalPointY = wideVec[1];
                g_BattleCameraFocusZ = wideVec[2];
            } else {
                RotateSVectorByInstalledMatrix(&g_BattleSummonLeviathanCameraFocus.position, wideVec);
                if (g_BattleSummonLeviathanCameraFocus.bone != -1) {
                    Battle_GetBoneWorldPos(g_BattleSummonLeviathanCameraFocus.actor, g_BattleSummonLeviathanCameraFocus.bone, (short *)scratchVector);
                } else {
                    scratchVector->x = g_BattleActorRecords[g_BattleSummonLeviathanCameraFocus.actor].posX;
                    scratchVector->y = g_BattleActorRecords[g_BattleSummonLeviathanCameraFocus.actor].posY;
                    scratchVector->z = g_BattleActorRecords[g_BattleSummonLeviathanCameraFocus.actor].posZ;
                }
                g_BattleCameraFocalPoint.focalPointX = wideVec[0] + scratchVector->x;
                g_BattleCameraFocalPoint.focalPointY = wideVec[1] + scratchVector->y;
                g_BattleCameraFocusZ = wideVec[2] + scratchVector->z;
            }
        }
    } else {
        if (g_BattleSummonLeviathanCameraEye.mode != SUMMON_CAMERA_WAIT_NO_WRITEBACK) {
            *(int *)&g_BattleCameraPosition = *(int *)&g_BattleSummonLeviathanCameraEye.position;
            *(int *)&g_BattleCameraPosZ = *(int *)&g_BattleSummonLeviathanCameraEye.position.z;
        }
        if (g_BattleSummonLeviathanCameraFocus.mode != SUMMON_CAMERA_WAIT_NO_WRITEBACK) {
            *(int *)&g_BattleCameraFocalPoint = *(int *)&g_BattleSummonLeviathanCameraFocus.position;
            *(int *)&g_BattleCameraFocusZ = *(int *)&g_BattleSummonLeviathanCameraFocus.position.z;
        }
    }
}

/*
 * Reads camera script bytecode operand for Leviathan.
 */
// FUNCTION: FF7 0x005b165c
short __cdecl BattleFx_LeviathanReadCameraScriptOperand(short **cursorRef)
{
    int operand;

    operand = **cursorRef;
    *cursorRef += 1;
    if (operand < 0) {
        operand = (&g_BattleSummonLeviathan_VertexDeltaTable[300].spare)[-operand];
    }
    return (short)operand;
}

/*
 * Calculates eased interpolation value for Leviathan camera script.
 */
// FUNCTION: FF7 0x005b1696
int __cdecl BattleFx_LeviathanApplyCameraEasing(int value, int easeCount)
{
    int start;
    int weight;
    int i;

    start = value;
    if (easeCount > 0) {
        weight = easeCount >> 8;
        for (i = 0; i < weight; i++) {
            value = SinFixed(value / 4);
        }
    } else {
        easeCount = -easeCount;
        weight = easeCount >> 8;
        value = 0x1000 - value;
        for (i = 0; i < weight; i++) {
            value = SinFixed(value / 4);
        }
        value = 0x1000 - value;
    }
    weight = (easeCount & 0xFF) + 1;
    value = (value * weight + start * (0x100 - weight)) >> 8;
    return value;
}

/*
 * Drives the main timeline and tidal wave sequence for Leviathan.
 */
// FUNCTION: FF7 0x005b1775
void __cdecl BattleFx_SummonLeviathanTimelineTask(void)
{
#pragma pack(push, 1)
    /* Locals by stack slot: see FRAME UNION in lib/codegen.h. */
    union {
        unsigned char storage[68];
        PsxMatrix rotMatrix;
        struct { unsigned char pad_to_20[0x20]; struct BattleActor *actorRec; };
        struct { unsigned char pad_to_24[0x24]; BattleFxLeviathanPart *partRec; };
        struct { unsigned char pad_to_28[0x28]; int particleIndex; };
        struct { unsigned char pad_to_2C[0x2C]; BattleFxRingWaveSlot *ringRec; };
        struct { unsigned char pad_to_30[0x30]; int angle; };
        struct { unsigned char pad_to_34[0x34]; BattleFxLeviathanTimeline *timeline; };
        struct { unsigned char pad_to_38[0x38]; SVECTOR offsetX; };
        struct { unsigned char pad_to_40[0x40]; int timelineFrame; };
    } frame;
#pragma pack(pop)

    frame.timeline = (BattleFxLeviathanTimeline *)BATTLE_CURRENT_TASK_SLOT;
    MultiplyMatrix(&g_BattleCameraTransform, &g_BattleSummonLeviathan_TargetMask.rotationMatrix, &g_BattleSummonLeviathan_TransformMatrix);
    if (g_BattleIsPaused != 0) {
        return;
    }
    frame.timelineFrame = frame.timeline->frame;
    if (frame.timelineFrame < 60) {
        if (frame.timelineFrame == 0) {
            Battle_DispatchSfxOpcodeDirect(SOUND_SFX_PLAY_CH3, 0x40, 0x13);
        }
        if (frame.timeline->frame == 15) {
            frame.partRec = (BattleFxLeviathanPart *)BATTLE_NEW_TASK_SLOT(BattleFx_SummonLeviathanBurstModelTask);
            *(Int64Pair *)((char *)frame.partRec + 4) = *(Int64Pair *)((char *)frame.timeline + 4);
        }
        if (frame.timeline->frame < 45) {
            for (frame.particleIndex = 0; frame.particleIndex < 2; frame.particleIndex++) {
                frame.partRec = (BattleFxLeviathanPart *)BATTLE_NEW_TASK_SLOT(BattleFx_SummonLeviathanInwardSpriteTask);
                g_BattleSummonLeviathan_RotStepVector[0] += 1110;
                g_BattleSummonLeviathan_RotStepVector[1] += 1383;
                g_BattleSummonLeviathan_RotStepVector[2] += 1656;
                RotMatrix((SVECTOR *)(&g_BattleSummonLeviathan_RotStepVector[0]), &frame.rotMatrix);
                g_BattleSummonLeviathan_TransVector[0] = ((frame.timelineFrame * 6144 / 45 + 0x600) * 0x3E8 >> 12) + 0xBB8;
                TransformVectorToInt16(&frame.rotMatrix, &g_BattleSummonLeviathan_TransVector[0], &frame.offsetX.vx);
                frame.partRec->posX = frame.timeline->posX + frame.offsetX.vx;
                frame.partRec->posY = frame.timeline->posY + frame.offsetX.vy;
                frame.partRec->posZ = frame.timeline->posZ + frame.offsetX.vz;
                frame.partRec->velocityX = -frame.offsetX.vx / 15;
                frame.partRec->velocityY = -frame.offsetX.vy / 15;
                frame.partRec->velocityZ = -frame.offsetX.vz / 15;
            }
        }
    } else {
        frame.timelineFrame -= 60;
        if (frame.timelineFrame < 15) {
            if (frame.timelineFrame == 0) {
                for (frame.particleIndex = 0; frame.particleIndex < 300; frame.particleIndex++) {
                    g_BattleSummonLeviathan_ParticleStates[frame.particleIndex].state = 0;
                    g_BattleSummonLeviathan_RotStepVector[0] += 1110;
                    g_BattleSummonLeviathan_RotStepVector[1] += 1383;
                    g_BattleSummonLeviathan_RotStepVector[2] += 1656;
                    RotMatrix((SVECTOR *)(&g_BattleSummonLeviathan_RotStepVector[0]), &frame.rotMatrix);
                    g_BattleSummonLeviathan_TransVector[0] = 0x5DC;
                    TransformVectorToInt16(&frame.rotMatrix, &g_BattleSummonLeviathan_TransVector[0], &frame.offsetX.vx);
                    g_BattleSummonLeviathan_ParticleStates[frame.particleIndex].posX = frame.timeline->posX + frame.offsetX.vx;
                    g_BattleSummonLeviathan_ParticleStates[frame.particleIndex].posY = frame.timeline->posY + frame.offsetX.vy;
                    g_BattleSummonLeviathan_ParticleStates[frame.particleIndex].posZ = frame.timeline->posZ + frame.offsetX.vz;
                    g_BattleSummonLeviathan_ParticleStates[frame.particleIndex].deltaX = frame.offsetX.vx >> 2;
                    g_BattleSummonLeviathan_ParticleStates[frame.particleIndex].deltaY = frame.offsetX.vy >> 2;
                    g_BattleSummonLeviathan_ParticleStates[frame.particleIndex].deltaZ = frame.offsetX.vz >> 2;
                }
                Battle_AllocateResourceSlot(BattleFx_SummonLeviathanSpriteParticlePoolTask);
                g_BattleSummonLeviathan_PulsingModelTaskSlot = BATTLE_NEW_TASK_SLOT(BattleFx_SummonLeviathanPulsingModelTask);
                frame.ringRec = (BattleFxRingWaveSlot *)Battle_AllocSceneMessage(1);
                frame.ringRec->flags = 0;
                frame.ringRec->lifetime = 0;
                frame.ringRec->transZ = (short)g_BattleSummonLeviathan_TargetMask.transZ;
                frame.ringRec->angleY = g_BattleSummonLeviathan_RotVector1.angleY + 0x800;
            }
        } else {
            frame.timelineFrame -= 15;
            if (frame.timelineFrame < 20) { /* empty first arm: lib/codegen.h */
            } else {
                frame.timelineFrame -= 20;
                if (frame.timelineFrame < 10) { /* empty first arm: lib/codegen.h */
                } else {
                    frame.timelineFrame -= 10;
                    if (frame.timelineFrame < 30) {
                        if (frame.timelineFrame == 0) {
                            Battle_DispatchSfxOpcodeDirect(SOUND_SFX_PLAY_CH1, 0x40, 0xE);
                            Battle_DispatchSfxOpcodeDirect(SOUND_SFX_PLAY_CH2, 0x40, 0x11);
                        }
                    } else {
                        frame.timelineFrame -= 30;
                        if (frame.timelineFrame < 15) { /* empty first arm: lib/codegen.h */
                        } else {
                            frame.timelineFrame -= 15;
                            if (frame.timelineFrame < 30) {
                                if (frame.timelineFrame == 0) {
                                    frame.partRec = (BattleFxLeviathanPart *)BATTLE_NEW_TASK_SLOT(BattleFx_SummonLeviathanModelPairTask);
                                    g_BattleSummonLeviathan_ModelPairSlot = frame.partRec;
                                    frame.actorRec = &g_BattleActorRecords[frame.timeline->actorIndex];
                                    frame.partRec->posX = 0;
                                    frame.partRec->posY = 0;
                                    frame.partRec->posZ = 0xEC78;
                                    frame.partRec->velocityX = 0;
                                    frame.partRec->velocityZ = 80;
                                    frame.partRec->specialActorId = frame.timeline->specialActorId;
                                    frame.partRec->targetIndex = frame.timeline->actorIndex;
                                }
                            } else {
                                frame.timelineFrame -= 30;
                                if (frame.timelineFrame < 15) {
                                    if (frame.timelineFrame == 13) {
                                        frame.ringRec = (BattleFxRingWaveSlot *)Battle_AllocSceneMessage(2);
                                    }
                                } else {
                                    frame.timelineFrame -= 15;
                                    if (frame.timelineFrame < 13) {
                                        if (frame.timelineFrame == 0) {
                                            frame.partRec = (BattleFxLeviathanPart *)BATTLE_NEW_TASK_SLOT(BattleFx_SummonLeviathanPartModelTask);
                                            frame.partRec->posX = 0;
                                            frame.partRec->posY = 0xFF38;
                                            frame.partRec->posZ = 0xC568;
                                            frame.partRec->velocityX = 0;
                                            frame.partRec->velocityY = 0;
                                            frame.partRec->velocityZ = 500;
                                        }
                                    } else {
                                        frame.timelineFrame -= 13;
                                        if (frame.timelineFrame < 35) {
                                            if (frame.timelineFrame == 0) {
                                                for (frame.particleIndex = 0; frame.particleIndex < 10; frame.particleIndex++) {
                                                    if (((g_BattleSummonLeviathan_TargetMask.targetMask) & 1 << frame.particleIndex) != 0) {
                                                        Battle_PostActorHitOrHurtMessage(frame.particleIndex);
                                                    }
                                                }
                                            }
                                            if (frame.timelineFrame < 20) {
                                                for (frame.particleIndex = 0; frame.particleIndex < 10; frame.particleIndex++) {
                                                    if (((g_BattleSummonLeviathan_TargetMask.targetMask) & 1 << frame.particleIndex) != 0) {
                                                        frame.partRec = (BattleFxLeviathanPart *)BATTLE_NEW_TASK_SLOT(BattleFx_SummonLeviathanAnimatedSpriteTask);
                                                        Battle_GetBoneWorldPos(frame.particleIndex, g_BattleActorRecords[frame.particleIndex].targetBone, &frame.partRec->posX);
                                                        frame.angle = g_BattleSummonLeviathan_TargetCombatant2->yaw + (rand() & 0x3FF) + 0x600 & 0xFFF;
                                                        frame.partRec->posX += (short)(SinFixed(frame.angle) * g_BattleActorRecords[frame.particleIndex].radius >> 12);
                                                        frame.partRec->posY = 0xFCE0;
                                                        frame.partRec->posZ -= (short)(CosFixed(frame.angle) * g_BattleActorRecords[frame.particleIndex].radius >> 12);
                                                    }
                                                }
                                            }
                                        } else {
                                            g_BattleStageHideFlags = 0;
                                            frame.timeline->ownerSlot = BATTLE_TASK_FREE;
                                            Sfx_ReleaseCachedBuffer(0xE, 0xF);
                                            Sfx_ReleaseCachedBuffer(0x11, 0xF);
                                            Sfx_ReleaseCachedBuffer(0x13, 0xF);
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
    (frame.timeline->frame)++;
}

/*
 * Animates and renders water burst effect models for Leviathan.
 */
// FUNCTION: FF7 0x005b1e95
void __cdecl BattleFx_SummonLeviathanBurstModelTask(void)
{
#pragma pack(push, 1)
    /* Locals by stack slot: see FRAME UNION in lib/codegen.h. */
    union {
        unsigned char storage[60];
        PsxMatrix transform;
        struct { unsigned char pad_to_20[0x20]; int vertexIndex; };
        struct { unsigned char pad_to_24[0x24]; short timelineValue; };
        struct { unsigned char pad_to_28[0x28]; BattleFxCosmoMemoryTriSpin *burstState; };
        struct { unsigned char pad_to_2C[0x2C]; VECTOR scaleX; };
    } frame;
#pragma pack(pop)

    frame.burstState = (BattleFxCosmoMemoryTriSpin *)BATTLE_CURRENT_TASK_SLOT;
    g_BattleSummonLeviathan_TimelineData.model = Gfx_ModelTableGetRenderObject(0, g_BattleSummonLeviathan_LoadedRes);
    if (frame.burstState->step < 45) {
        frame.timelineValue = frame.burstState->step * 240 / 45;
        if (frame.timelineValue < 0) {
            frame.timelineValue = 0;
        } else if (frame.timelineValue > 255) {
            frame.timelineValue = 0xFF;
        }
        g_BattleSummonLeviathan_TimelineData.value = frame.timelineValue;
        RotMatrix((SVECTOR *)&g_BattleSummonLeviathan_RotVector2, &frame.transform);
        frame.scaleX.vz = frame.burstState->step * 0x66 + 0x600;
        frame.scaleX.vy = frame.scaleX.vz;
        frame.scaleX.vx = frame.scaleX.vy;
        ScaleMatrix(&frame.transform, &frame.scaleX);
        frame.transform.t[0] = frame.burstState->posX;
        frame.transform.t[1] = frame.burstState->posY;
        frame.transform.t[2] = frame.burstState->posZ;
        MultiplyMatrix(&g_BattleSummonLeviathan_TransformMatrix, &frame.transform, &frame.transform);
        SetRotMatrix(&frame.transform);
        SetTransMatrix(&frame.transform);
        g_BattleOverlayDrawListHead = (int)BattleFx_SubmitModelDraw((BattleFxModelDraw *)&g_BattleSummonLeviathan_TimelineData.model, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleOverlayDrawListHead);
        RotMatrix((SVECTOR *)&g_BattleSummonLeviathan_RotVector3, &frame.transform);
        frame.scaleX.vz = frame.burstState->step * 0x88 + 0x800;
        frame.scaleX.vy = frame.scaleX.vz;
        frame.scaleX.vx = frame.scaleX.vy;
        ScaleMatrix(&frame.transform, &frame.scaleX);
        MultiplyMatrix(&g_BattleSummonLeviathan_TransformMatrix, &frame.transform, &frame.transform);
        SetRotMatrix(&frame.transform);
        g_BattleOverlayDrawListHead = (int)BattleFx_SubmitModelDraw((BattleFxModelDraw *)&g_BattleSummonLeviathan_TimelineData.model, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleOverlayDrawListHead);
    } else {
        if (g_BattleIsPaused == 0) {
            for (frame.vertexIndex = 0; frame.vertexIndex < g_BattleSummonLeviathan_ActiveVertexCount; frame.vertexIndex++) {
                g_BattleSummonLeviathan_VertexPosAccums[frame.vertexIndex].posX += g_BattleSummonLeviathan_VertexDeltaTable[frame.vertexIndex].deltaX;
                g_BattleSummonLeviathan_VertexPosAccums[frame.vertexIndex].posY += g_BattleSummonLeviathan_VertexDeltaTable[frame.vertexIndex].deltaY;
                g_BattleSummonLeviathan_VertexPosAccums[frame.vertexIndex].posZ += g_BattleSummonLeviathan_VertexDeltaTable[frame.vertexIndex].deltaZ;
            }
        }
        ((BattleFxPsxPolygonBlock *)&g_BattleSummonLeviathan_PolyBlockReq)->shade = 0xFF - (frame.burstState->step - 0x2D) * 0xFF / 0x13;
        RotMatrix((SVECTOR *)&g_BattleSummonLeviathan_RotVector2, &frame.transform);
        frame.scaleX.vz = 0x1800 /* 1.5 */;
        frame.scaleX.vy = frame.scaleX.vz;
        frame.scaleX.vx = frame.scaleX.vy;
        ScaleMatrix(&frame.transform, &frame.scaleX);
        frame.transform.t[0] = frame.burstState->posX;
        frame.transform.t[1] = frame.burstState->posY;
        frame.transform.t[2] = frame.burstState->posZ;
        MultiplyMatrix(&g_BattleSummonLeviathan_TransformMatrix, &frame.transform, &frame.transform);
        SetRotMatrix(&frame.transform);
        SetTransMatrix(&frame.transform);
        g_BattleOverlayDrawListHead = (int)BattleFx_DrawPsxPolygonBlock((BattleFxPsxPolygonBlock *)&g_BattleSummonLeviathan_PolyBlockReq, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, (BattleFxPsxPolygonPrim *)g_BattleOverlayDrawListHead, 0, 0, 0, (GfxPsxSpriteQuadState *)(Gfx_ModelTableGetSpriteObject(8, g_BattleSummonLeviathan_LoadedRes)));
        RotMatrix((SVECTOR *)&g_BattleSummonLeviathan_RotVector3, &frame.transform);
        frame.scaleX.vz = 0x2000 /* 2.0 */;
        frame.scaleX.vy = frame.scaleX.vz;
        frame.scaleX.vx = frame.scaleX.vy;
        ScaleMatrix(&frame.transform, &frame.scaleX);
        MultiplyMatrix(&g_BattleSummonLeviathan_TransformMatrix, &frame.transform, &frame.transform);
        SetRotMatrix(&frame.transform);
        g_BattleOverlayDrawListHead = (int)BattleFx_DrawPsxPolygonBlock((BattleFxPsxPolygonBlock *)&g_BattleSummonLeviathan_PolyBlockReq, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, (BattleFxPsxPolygonPrim *)g_BattleOverlayDrawListHead, 0, 0, 0, (GfxPsxSpriteQuadState *)(Gfx_ModelTableGetSpriteObject(8, g_BattleSummonLeviathan_LoadedRes)));
    }
    if (g_BattleIsPaused == 0) {
        (frame.burstState->step)++;
        if (frame.burstState->step < 65) {
            g_BattleSummonLeviathan_RotVector2.angleX += 0x10;
            g_BattleSummonLeviathan_RotVector2.angleY += 0x20;
            g_BattleSummonLeviathan_AngleYaw1 += 0x40;
            g_BattleSummonLeviathan_RotVector3.angleX -= 0x10;
            g_BattleSummonLeviathan_RotVector3.angleY -= 0x20;
            g_BattleSummonLeviathan_AngleRoll1 -= 0x40;
        }
        if (frame.burstState->step == 45) {
            BattleFx_SummonLeviathanInitPrimitiveFragmentVelocities(&g_BattleSummonLeviathan_FragmentVelocities);
        }
        if (frame.burstState->step >= 65) {
            frame.burstState->ownerSlot = BATTLE_TASK_FREE;
        }
    }
}

/*
 * Initializes primitive velocities for water splash fragments in Leviathan.
 */
// FUNCTION: FF7 0x005b2320
void __cdecl BattleFx_SummonLeviathanInitPrimitiveFragmentVelocities(void *block)
{
    BattleFxLeviathanFragmentSeed *seedPointer;
    int vertex0;
    int i;
    int vertex1;
    SVECTOR *base;
    int fragmentIndex;
    int vertex2;
    int numSeeds;
    int vertex3;

    if (block != 0) {
        base = (SVECTOR *)((char *)block + 4);
        seedPointer = (BattleFxLeviathanFragmentSeed *)((int)base + *(int *)block / 8 * 8);
        fragmentIndex = 0;
        numSeeds = seedPointer->numSeeds;
        seedPointer = (BattleFxLeviathanFragmentSeed *)((char *)seedPointer + 4);
        for (i = 0; i < numSeeds; i++) {
            vertex0 = seedPointer->numSeeds / 8;
            vertex1 = seedPointer->vertex1Offset / 8;
            vertex2 = seedPointer->vertex2Offset / 8;
            seedPointer += 2;
            g_BattleSummonLeviathan_VertexDeltaTable[fragmentIndex].deltaX = (base[vertex0].vx + base[vertex1].vx + base[vertex2].vx) / 6;
            g_BattleSummonLeviathan_VertexDeltaTable[fragmentIndex].deltaY = (base[vertex0].vy + base[vertex1].vy + base[vertex2].vy) / 6;
            g_BattleSummonLeviathan_VertexDeltaTable[fragmentIndex].deltaZ = (base[vertex0].vz + base[vertex1].vz + base[vertex2].vz) / 6;
            g_BattleSummonLeviathan_VertexPosAccums[fragmentIndex].posZ = 0;
            g_BattleSummonLeviathan_VertexPosAccums[fragmentIndex].posY = 0;
            g_BattleSummonLeviathan_VertexPosAccums[fragmentIndex].posX = 0;
            fragmentIndex++;
        }
        numSeeds = seedPointer->numSeeds;
        seedPointer = (BattleFxLeviathanFragmentSeed *)((char *)seedPointer + 4);
        for (i = 0; i < numSeeds; i++) {
            vertex0 = seedPointer->numSeeds / 8;
            vertex1 = seedPointer->vertex1Offset / 8;
            vertex2 = seedPointer->vertex2Offset / 8;
            vertex3 = seedPointer->vertex3Offset / 8;
            seedPointer = (BattleFxLeviathanFragmentSeed *)((char *)seedPointer + 0x14);
            g_BattleSummonLeviathan_VertexDeltaTable[fragmentIndex].deltaX = (base[vertex0].vx + base[vertex1].vx + base[vertex2].vx + base[vertex3].vx) / 8;
            g_BattleSummonLeviathan_VertexDeltaTable[fragmentIndex].deltaY = (base[vertex0].vy + base[vertex1].vy + base[vertex2].vy + base[vertex3].vy) / 8;
            g_BattleSummonLeviathan_VertexDeltaTable[fragmentIndex].deltaZ = (base[vertex0].vz + base[vertex1].vz + base[vertex2].vz + base[vertex3].vz) / 8;
            g_BattleSummonLeviathan_VertexPosAccums[fragmentIndex].posZ = 0;
            g_BattleSummonLeviathan_VertexPosAccums[fragmentIndex].posY = 0;
            g_BattleSummonLeviathan_VertexPosAccums[fragmentIndex].posX = 0;
            fragmentIndex++;
        }
        g_BattleSummonLeviathan_ActiveVertexCount = fragmentIndex;
    }
}

/*
 * Updates and renders inward-moving water spray sprites for Leviathan.
 */
// FUNCTION: FF7 0x005b2636
void __cdecl BattleFx_SummonLeviathanInwardSpriteTask(void)
{
#pragma pack(push, 1)
    /* Locals by stack slot: see FRAME UNION in lib/codegen.h. */
    union {
        unsigned char storage[64];
        int colorValue;
        struct { unsigned char pad_to_4[0x4]; VECTOR velocityX; };
        struct { unsigned char pad_to_14[0x14]; short spriteX; };
        struct { unsigned char pad_to_16[0x16]; short spriteY; };
        struct { unsigned char pad_to_18[0x18]; short spriteZ; };
        struct { unsigned char pad_to_1C[0x1C]; BattleFxMeteorModelSlot *sprite; };
        struct { unsigned char pad_to_20[0x20]; VECTOR crossX; };
        struct { unsigned char pad_to_30[0x30]; VECTOR refX; };
    } frame;
#pragma pack(pop)

    frame.sprite = (BattleFxMeteorModelSlot *)BATTLE_CURRENT_TASK_SLOT;
    if (g_BattleIsPaused == 0) {
        (frame.sprite->frameCount)++;
        if (frame.sprite->frameCount >= 15) {
            frame.sprite->ownerSlot = BATTLE_TASK_FREE;
            return;
        }
        frame.sprite->posX += frame.sprite->velocityX;
        frame.sprite->posY += frame.sprite->velocityY;
        frame.sprite->posZ += frame.sprite->velocityZ;
    }
    frame.velocityX.vx = frame.sprite->velocityX;
    frame.velocityX.vy = frame.sprite->velocityY;
    frame.velocityX.vz = frame.sprite->velocityZ;
    frame.refX.vx = 0;
    frame.refX.vy = 0;
    frame.refX.vz = 4096;
    CrossProductInt(&frame.velocityX, &frame.refX, &frame.crossX);
    while ((abs(frame.crossX.vx) > 0x4000 | abs(frame.crossX.vy) > 0x4000 | abs(frame.crossX.vz) > 16384) != 0) {
        frame.crossX.vx = (frame.crossX.vx) / 2;
        frame.crossX.vy = (frame.crossX.vy) / 2;
        frame.crossX.vz = (frame.crossX.vz) / 2;
    }
    NormalizeVectorFixed(&frame.crossX, &frame.crossX);
    frame.spriteX = frame.sprite->posX + (frame.crossX.vx * SinFixed(frame.sprite->frameCount * 136) >> 14);
    frame.spriteY = frame.sprite->posY + (frame.crossX.vy * SinFixed(frame.sprite->frameCount * 136) >> 14);
    frame.spriteZ = frame.sprite->posZ + (frame.crossX.vz * SinFixed(frame.sprite->frameCount * 136) >> 14);
    if (frame.sprite->frameCount < 7) {
        frame.colorValue = frame.sprite->frameCount * 18;
    } else {
        frame.colorValue = 0x80;
    }
    g_BattleSummonLeviathan_SpriteColorData.colorNewest = *(char *)&frame.colorValue;
    g_BattleSummonLeviathan_SpriteColorData.colorMiddle = g_BattleSummonLeviathan_SpriteColorData.colorNewest;
    g_BattleSummonLeviathan_SpriteColorData.colorOldest = g_BattleSummonLeviathan_SpriteColorData.colorMiddle;
    g_BattleSummonLeviathan_ScaleVector1 = (SinFixed(frame.sprite->frameCount * 0x1F4 & 0xFFF) / 16) + 0x800;
    g_BattleSummonLeviathan_ScaleVector2 = (CosFixed(frame.sprite->frameCount * 0x1F4 & 0xFFF) / 16) + 0x800;
    BattleFx_SummonLeviathanTransformPointWithPush(&frame.spriteX, 0, (struct BattleFxSummonLeviathanModelPairTaskR *)&g_BattleSummonLeviathan_ScaleVector1);
    SetRotMatrix((short *)&g_BattleSummonLeviathan_ScaleVector1);
    SetTransMatrix((short *)&g_BattleSummonLeviathan_ScaleVector1);
    g_BattleSummonLeviathan_SpriteColorData.quadState = Gfx_ModelTableGetSpriteObject(7, g_BattleSummonLeviathan_LoadedRes);
    g_BattleOverlayDrawListHead = (int)BattleFx_SubmitSpriteQuadDraw((BattleFxSpriteQuadRequest *)&g_BattleSummonLeviathan_SpriteColorData.packedOffsets, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleOverlayDrawListHead);
}

/*
 * Transforms 3D vertex position using matrix push for Leviathan.
 */
// FUNCTION: FF7 0x005b290e
int __cdecl BattleFx_SummonLeviathanTransformPointWithPush(void *srcPoint, int push, struct BattleFxSummonLeviathanModelPairTaskR *transform)
{
    int depth;
    VECTOR dir;

    SetRotMatrix(&g_BattleSummonLeviathan_TransformMatrix);
    SetTransMatrix(&g_BattleSummonLeviathan_TransformMatrix);
    RotTransPoint(srcPoint, &transform->transX, &depth);
    if (push != 0) {
        NormalizeVectorFixed(&transform->transX, &dir);
        transform->transX += dir.vx * push >> 12;
        transform->transY += dir.vy * push >> 12;
        transform->transZ += dir.vz * push >> 12;
    }
    return (int)transform;
}

/*
 * Manages and steps spray particle pool for Leviathan.
 */
// FUNCTION: FF7 0x005b29ad
void __cdecl BattleFx_SummonLeviathanSpriteParticlePoolTask(void)
{
    BattleTaskSlot *task;
    int particleIndex;
    int liveCount;

    task = BATTLE_CURRENT_TASK_SLOT;
    liveCount = 0;
    for (particleIndex = 0; particleIndex < 300; particleIndex++) {
        if (g_BattleSummonLeviathan_ParticleStates[particleIndex].state != -1) {
            BattleFx_SummonLeviathanDrawAndStepSpriteParticle((BattleSummonLeviathanSpriteParticle *)&g_BattleSummonLeviathan_ParticleStates[particleIndex]);
            liveCount++;
        }
    }
    if (liveCount == 0) {
        task->ownerSlot = BATTLE_TASK_FREE;
    }
}

/*
 * Updates position and renders an individual spray sprite particle for Leviathan.
 */
// FUNCTION: FF7 0x005b2a2e
void __cdecl BattleFx_SummonLeviathanDrawAndStepSpriteParticle(BattleSummonLeviathanSpriteParticle *particle)
{
    if (g_BattleIsPaused == 0) {
        particle->posX += particle->velocityX;
        particle->posY += particle->velocityY;
        particle->posZ += particle->velocityZ;
        if (particle->posY >= 0) {
            particle->state = 0xFFFF;
            return;
        }
    }
    particle->velocityY += 12;
    particle->velocityX -= (short)(particle->velocityX >> 3);
    particle->velocityZ -= (short)(particle->velocityZ >> 3);
    g_BattleSummonLeviathan_ScaleVector3 = SinFixed(particle->angle * 0x1F4 & 0xFFF) / 16 + 0x600;
    g_BattleSummonLeviathan_ScaleVector4 = CosFixed(particle->angle * 0x1F4 & 0xFFF) / 16 + 0x600;
    BattleFx_SummonLeviathanTransformPointWithPush(&particle->posX, 0, (struct BattleFxSummonLeviathanModelPairTaskR *)&g_BattleSummonLeviathan_ScaleVector3);
    SetRotMatrix(&g_BattleSummonLeviathan_ScaleVector3);
    SetTransMatrix(&g_BattleSummonLeviathan_ScaleVector3);
    g_BattleSummonLeviathan_SpriteConfig.fieldPtr = Gfx_ModelTableGetSpriteObject(7, g_BattleSummonLeviathan_LoadedRes);
    g_BattleOverlayDrawListHead = (int)BattleFx_SubmitSpriteQuadDraw((BattleFxSpriteQuadRequest *)&g_BattleSummonLeviathan_QuadReq, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleOverlayDrawListHead);
}

/*
 * Animates and scales pulsating tidal wave model for Leviathan.
 */
// FUNCTION: FF7 0x005b2ba6
void __cdecl BattleFx_SummonLeviathanPulsingModelTask(void)
{
    int elapsed;
    int mtx[8];
    BattleFxPhaseControllerTask *task;

    task = (BattleFxPhaseControllerTask *)BATTLE_CURRENT_TASK_SLOT;
    g_BattleSummonLeviathan_SpriteConfig.pulsingModelPtr = Gfx_ModelTableGetRenderObject(3, g_BattleSummonLeviathan_LoadedRes);
    g_BattleSummonLeviathan_ScaleVectorZ = (SinFixed(task->frameCount << 6 & 0xFFF) >> 5) + 4096;
    (*(short *)&g_BattleSummonLeviathan_ScaleVectorY) = g_BattleSummonLeviathan_ScaleVectorZ;
    g_BattleSummonLeviathan_ScaleVectorX = (*(short *)&g_BattleSummonLeviathan_ScaleVectorY);
    MultiplyMatrix(&g_BattleSummonLeviathan_TransformMatrix, &g_BattleSummonLeviathan_ScaleVectorX, mtx);
    SetRotMatrix(mtx);
    SetTransMatrix(mtx);
    elapsed = task->frameCount - 135;
    if (elapsed < 0) {
        g_BattleSummonLeviathan_SpriteConfig.pulsingWord1 = 0;
        g_BattleSummonLeviathan_SpriteConfig.pulsingLevelWord = 0x80;
        g_BattleOverlayDrawListHead = (int)BattleFx_SubmitModelDraw((BattleFxModelDraw *)&g_BattleSummonLeviathan_SpriteConfig.pulsingModelPtr, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleOverlayDrawListHead);
    } else {
        elapsed -= 33;
        if (elapsed < 0) {
            g_BattleSummonLeviathan_SpriteConfig.pulsingWord1 = 0;
            g_BattleSummonLeviathan_SpriteConfig.pulsingLevelWord = 0x80;
        } else {
            task->stage = 0xFFFF;
            return;
        }
        g_BattleOverlayDrawListHead = (int)BattleFx_SubmitModelDraw((BattleFxModelDraw *)&g_BattleSummonLeviathan_SpriteConfig.pulsingModelPtr, g_BattleCurrentOrderingTable + BATTLE_OT_SORTED_LAST, 0, g_BattleOverlayDrawListHead);
    }
    if (g_BattleIsPaused == 0) {
        (task->frameCount)++;
    }
}

/*
 * Animates and renders paired wave crest models for Leviathan.
 */
// FUNCTION: FF7 0x005b2d0a
void __cdecl BattleFx_SummonLeviathanModelPairTask(void)
{
    BattleFxLeviathanPairRecord *taskPtr;
    int projected;
    struct BattleFxSummonLeviathanModelPairTaskR *rotation;
    int worldMatrix;
    int depthVal;

    taskPtr = (BattleFxLeviathanPairRecord *)BATTLE_CURRENT_TASK_SLOT;
    g_BattleSummonLeviathan_SpriteColorConfig.modelGroup = Gfx_ModelTableGetRenderObject(1, g_BattleSummonLeviathan_LoadedRes);
    g_BattleSummonLeviathan_ModelReq1.modelGroup = Gfx_ModelTableGetRenderObject(2, g_BattleSummonLeviathan_LoadedRes);
    rotation = (struct BattleFxSummonLeviathanModelPairTaskR *)Gfx_GetPsxScratchpadPtr(0);
    worldMatrix = (int)rotation + 0x1E;
    SetRotMatrix(&g_BattleSummonLeviathan_TransformMatrix);
    SetTransMatrix(&g_BattleSummonLeviathan_TransformMatrix);
    RotMatrix((SVECTOR *)&g_BattleSummonLeviathan_RotAngle1, rotation);
    rotation->transX = taskPtr->posX;
    rotation->transY = 0x1000 - taskPtr->frameCount * 0x5D;
    rotation->transZ = taskPtr->accumulator;
    MultiplyMatrix(&g_BattleSummonLeviathan_TransformMatrix, rotation, (void *)worldMatrix);
    SetRotMatrix((void *)worldMatrix);
    SetTransMatrix((void *)worldMatrix);
    depthVal = RotTransPers((SVECTOR *)&g_BattleSummonLeviathan_RotVector4, (short *)&projected, &projected, &projected);
    g_BattleOverlayDrawListHead = (int)BattleFx_SubmitModelDraw((BattleFxModelDraw *)&g_BattleSummonLeviathan_SpriteColorConfig.modelGroup, g_BattleCurrentOrderingTable + (depthVal >> 2) * 4 + 0x74, 0, g_BattleOverlayDrawListHead);
    RotMatrix((SVECTOR *)&g_BattleSummonLeviathan_RotAngle2, rotation);
    rotation->transY -= taskPtr->frameCount * 0x64 / 45;
    MultiplyMatrix(&g_BattleSummonLeviathan_TransformMatrix, rotation, (void *)worldMatrix);
    SetRotMatrix((void *)worldMatrix);
    SetTransMatrix((void *)worldMatrix);
    g_BattleOverlayDrawListHead = (int)BattleFx_SubmitModelDraw((BattleFxModelDraw *)&g_BattleSummonLeviathan_ModelReq1.modelGroup, g_BattleCurrentOrderingTable + (depthVal >> 2) * 4 + 0x70, 0, g_BattleOverlayDrawListHead);
    if (g_BattleIsPaused == 0) {
        g_BattleSummonLeviathan_RotAngle1 -= 0x40;
        taskPtr->accumulator += taskPtr->step;
        (taskPtr->frameCount)++;
        if (taskPtr->frameCount >= 45) {
            taskPtr->ownerSlot = BATTLE_TASK_FREE;
        }
    }
}

/*
 * Animates and renders Leviathan serpent body part model.
 */
// FUNCTION: FF7 0x005b2f18
void __cdecl BattleFx_SummonLeviathanPartModelTask(void)
{
#pragma pack(push, 1)
    /* Locals by stack slot: see FRAME UNION in lib/codegen.h. */
    union {
        unsigned char storage[92];
        PsxMatrix rotMatrix;
        struct { unsigned char pad_to_30[0x30]; BattleFxLeviathanPartRecord *partRecord; };
        struct { unsigned char pad_to_34[0x34]; PsxMatrix combinedMatrix; };
        struct { unsigned char pad_to_58[0x58]; BattleFxModelDraw *modelDraw; };
    } frame;
#pragma pack(pop)

    frame.partRecord = (BattleFxLeviathanPartRecord *)BATTLE_CURRENT_TASK_SLOT;
    g_BattleSummonLeviathan_ModelReq2.halfModelPtr = Gfx_ModelTableGetRenderObject(4, g_BattleSummonLeviathan_LoadedRes);
    g_BattleSummonLeviathan_ModelReq2.offsetModelPtr = Gfx_ModelTableGetRenderObject(5, g_BattleSummonLeviathan_LoadedRes);
    if (g_BattleIsPaused == 0 && frame.partRecord->step < 13) {
        if ((frame.partRecord->step % 2) == 0) {
            g_BattleSummonLeviathan_MeshPartIndex = ((frame.partRecord->step) / 2) + 1;
            Gfx_ForEachPolygonSetPart((DxGroupPartCallback)BattleFx_SummonLeviathanHalfDeltaVertexPart, *(int *)((char *)g_BattleSummonLeviathan_ModelReq2.halfModelPtr + 4));
        }
        Gfx_ForEachPolygonSetPart((DxGroupPartCallback)BattleFx_SummonLeviathanOffsetVertexPartToFloat, *(int *)((char *)g_BattleSummonLeviathan_ModelReq2.halfModelPtr + 4));
        Gfx_ForEachPolygonSetPart((DxGroupPartCallback)BattleFx_SummonLeviathanOffsetVertexPartToFloat, *(int *)((char *)g_BattleSummonLeviathan_ModelReq2.offsetModelPtr + 4));
    }
    RotMatrix((SVECTOR *)&g_BattleSummonLeviathan_RotAngles, &frame.rotMatrix);
    frame.rotMatrix.t[0] = frame.partRecord->posA;
    frame.rotMatrix.t[1] = frame.partRecord->posB;
    frame.rotMatrix.t[2] = frame.partRecord->angle;
    MultiplyMatrix(&g_BattleSummonLeviathan_TransformMatrix, &frame.rotMatrix, &frame.combinedMatrix);
    if (frame.partRecord->step >= 33) {
        SetDrawColorRGB(0, 0, 0);
        g_BattleSummonLeviathan_ModelReq2.req2Threshold = 0xC8;
        g_BattleSummonLeviathan_ModelReq2.req2Fraction = (frame.partRecord->step - 0x21 << 12) / 15;
        frame.modelDraw = (BattleFxModelDraw *)&g_BattleSummonLeviathan_ModelReq2.offsetModelPtr;
    } else {
        g_BattleSummonLeviathan_ModelReq2.req2Threshold = 0xC0;
        g_BattleSummonLeviathan_ModelReq2.req2Fraction = 0;
        frame.modelDraw = (BattleFxModelDraw *)&g_BattleSummonLeviathan_ModelReq2.halfModelPtr;
    }
    SetRotMatrix(&frame.combinedMatrix);
    SetTransMatrix(&frame.combinedMatrix);
    g_BattleOverlayDrawListHead = (int)BattleFx_SubmitModelDraw(frame.modelDraw, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleOverlayDrawListHead);
    if (g_BattleIsPaused == 0) {
        frame.partRecord->angle += frame.partRecord->angleStep;
        (frame.partRecord->step)++;
        if (frame.partRecord->step >= 48) {
            frame.partRecord->ownerSlot = BATTLE_TASK_FREE;
        }
    }
}

/*
 * Updates and renders animated water foam sprites for Leviathan.
 */
// FUNCTION: FF7 0x005b310f
void __cdecl BattleFx_SummonLeviathanAnimatedSpriteTask(void)
{
    BattleFxPhaseControllerTask *task;

    task = (BattleFxPhaseControllerTask *)BATTLE_CURRENT_TASK_SLOT;
    g_BattleSummonLeviathan_ModelReq3.spriteResource = Gfx_ModelTableGetLoadedRecord(6, g_BattleSummonLeviathan_LoadedRes);
    g_BattleSummonLeviathan_ModelReq3.drawObject = Gfx_ModelTableGetSpriteObject(6, g_BattleSummonLeviathan_LoadedRes);
    g_BattleSummonLeviathan_QuadColor.spriteFrame = task->frameCount;
    BattleFx_InstallBillboardMatrix(&((BattleFxLeviathanPart *)task)->posX, 0x2000 /* 2.0 */, 0xFFFFFE0C);
    g_BattleOverlayDrawListHead = (int)BattleFx_SubmitSpriteDraw(&g_BattleSummonLeviathan_ModelReq3.spriteResource, g_BattleCurrentOrderingTable + BATTLE_OT_DEPTH_SORTED, 0xC, g_BattleOverlayDrawListHead);
    if (g_BattleIsPaused == 0 && g_BattleSummonLeviathan_ModelReq3.spriteResource != 0) {
        (task->frameCount)++;
        if (task->frameCount >= *(int *)((char *)*(int *)g_BattleSummonLeviathan_ModelReq3.spriteResource + 4)) {
            task->stage = 0xFFFF;
        }
    }
}
} /* extern "C" */
