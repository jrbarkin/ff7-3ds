/* State beacon: make EXTRA_DEFS="-DSTATE_BEACON". One plat_log line whenever the game module, the
 * field map id or the menu state changes, so a scenario can wait_log on progress without the GDB
 * stub (tools/azahar_state.py reads the same globals through the stub instead):
 *
 *   BEACON f=<frame> module=<id>:<name> field=<map id> menu=<module id>/<active>/<overlay>/<newgame>
 *
 * plat_state_beacon() must be called once per frame. PORT-STUB(state): the hook is not wired yet;
 * it is, in shell_yield_frame() (port/3ds/shell_platform.c):
 *   #ifdef STATE_BEACON
 *   { extern void plat_state_beacon(void); plat_state_beacon(); }
 *   #endif
 * Without -DSTATE_BEACON this file is empty. */
#ifdef STATE_BEACON
#include <stdint.h>
#include "platform.h"

extern short g_EngineGameMode;
extern unsigned short g_FieldCurrentMapId;
extern int g_MenuModuleId;
extern int g_MenuModuleActive;
extern int g_MenuOverlayActive;
extern int g_MenuTitleNewGameChosen;

static const char *mode_name(int m)
{
    switch (m) {
    case 0x00: return "none";
    case 0x01: return "field";
    case 0x02: return "battle";
    case 0x03: return "world_map";
    case 0x05: return "menu";
    case 0x06: return "highway";
    case 0x07: return "chocobo_race";
    case 0x08: return "snowboard";
    case 0x09: return "fort_condor";
    case 0x0A: return "submarine";
    case 0x0B: return "jet_coaster";
    case 0x0C: return "disc_check";
    case 0x0D: return "field_service";
    case 0x10: return "reenter_field";
    case 0x11: return "menu_after_battle";
    case 0x13: return "quit";
    case 0x14: return "title_menu";
    case 0x15: return "continue_game";
    case 0x16: return "new_game";
    case 0x17: return "battle_swirl";
    case 0x19: return "ending_movie";
    case 0x1A: return "game_over";
    case 0x1B: return "credits";
    case 0x1C: return "ending_credits";
    default: return "other";
    }
}

void plat_state_beacon(void)
{
    static unsigned frame;
    static int init, p_mod, p_field, p_menu_id, p_active, p_overlay, p_new;
    int mod = g_EngineGameMode, field = g_FieldCurrentMapId, mid = g_MenuModuleId;
    int active = g_MenuModuleActive, overlay = g_MenuOverlayActive, nw = g_MenuTitleNewGameChosen;

    frame++;
    if (init && mod == p_mod && field == p_field && mid == p_menu_id && active == p_active &&
        overlay == p_overlay && nw == p_new)
        return;
    init = 1;
    p_mod = mod; p_field = field; p_menu_id = mid; p_active = active; p_overlay = overlay; p_new = nw;
    plat_log("BEACON f=%u module=%d:%s field=%d menu=%d/%d/%d/%d", frame, mod, mode_name(mod), field,
             mid, active, overlay, nw);
}
#endif /* STATE_BEACON */
