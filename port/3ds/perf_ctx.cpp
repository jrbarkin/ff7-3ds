/* Performance logging: reads the game's state globals for the context tag (see perf_log.c).
 * Three loads, cheap enough for every frame. C++ only because the battle globals' types live in
 * the decomp's C++ headers. */
#ifndef PERF_OFF
#include "ff7/api/battle.h"
#include "ff7/api/field.h"
#include "ff7/api/main.h"
#include "ff7/types/battle.h"

extern "C" void plat_perf_read_state(int *mode, int *field_id, int *formation_id)
{
    *mode = g_EngineGameMode;
    *field_id = g_FieldCurrentMapId;
    *formation_id = gBattleAiGlobals.formationId;
}
#endif
