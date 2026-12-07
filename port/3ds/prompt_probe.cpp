/* -DPROMPT_PROBE: a test screen for the button prompts (area: prompts).
 *
 * On the title menu (GAME_MODE_TITLE_MENU, load menu state LOAD_MENU_TITLE) this opens one message
 * window holding every button code (F6 10..F6 1A, F7, F8, F9) and draws it through the real
 * Menu_RenderMessageWindows and Menu_DrawMessageText2x. It then walks the input map through three
 * states and logs a cue once each is on screen, for tools/scenarios/prompt_probe.json to screenshot:
 *
 *   prompt: probe cue default    the default map
 *   prompt: probe cue swapped    OK and CANCEL swapped (Circle draws B, Cross draws A)
 *   prompt: probe cue unbound    the default map with CAMERA and TARGET unbound (the touch L2/R2 caps)
 *
 * tools/prompt_check.py screen RUN checks every traced glyph in each screenshot. */
#include "platform.h"
#include "prompt_glyphs.h"

#ifdef PROMPT_PROBE
#include <string.h>
#include "lib/api/graphics.h"
#include "ff7/window.h"
#include "ff7/api/main.h"
#include "ff7/api/menu.h"
#include "ff7/enums/main.h"
#include "ff7/enums/menu.h"
#include "ff7/enums/field.h"
#include "prompt_input.h"

/* FF7 text: glyph = ASCII - 0x20 (0x00 is a space), 0xE7 newline, 0xFF end. */
static unsigned char k_probe_text[] = {
    0xF6, 0x10, 0x00, 0xF6, 0x11, 0x00, 0xF6, 0x12, 0x00, 0xF6, 0x13, 0x00,
    0xF6, 0x14, 0x00, 0xF6, 0x15, 0x00, 0xF6, 0x16, 0xE7,
    0xF6, 0x17, 0x00, 0xF6, 0x18, 0x00, 0xF6, 0x19, 0x00, 0xF6, 0x1A, 0x00,
    0xF7, 0x00, 0xF8, 0x00, 0xF9, 0xFF,
};

enum { STAGE_SHOW, STAGE_DEFAULT, STAGE_SWAPPED_SET, STAGE_SWAPPED, STAGE_UNBOUND_SET, STAGE_UNBOUND, STAGE_DONE };

static int s_busy, s_stage;
static uint32_t s_t;

static void set_map(int stage)
{
    unsigned char map[PLAT_ACT_COUNT], t;
    plat_input_default_map(map);
    if (stage == STAGE_SWAPPED_SET) {
        t = map[PLAT_ACT_OK];
        map[PLAT_ACT_OK] = map[PLAT_ACT_CANCEL];
        map[PLAT_ACT_CANCEL] = t;
    } else {
        map[PLAT_ACT_CAMERA] = PLAT_CTL_NONE;
        map[PLAT_ACT_TARGET] = PLAT_CTL_NONE;
    }
    plat_input_set_map(map);
}

void PortPrompt_ProbeTitleFrame(void)
{
    WindowData w;
    uint32_t now;
    if (s_busy || g_EngineGameMode != GAME_MODE_TITLE_MENU || g_LoadMenuErrorCode != LOAD_MENU_TITLE)
        return;
    s_busy = 1;
    now = plat_ticks_ms();
    if (s_t == 0) {
        s_t = now;
        plat_log("prompt: probe start");
    }
    memset(&w, 0, sizeof w);
    w.text = k_probe_text;
    w.x = 20;
    w.y = 16;
    w.width = 280;
    w.height = 44;
    w.currentWidth = w.width;
    w.currentHeight = w.height;
    w.stringLength = 1000; /* everything revealed */
    w.state = MSG_WINDOW_TEXT_DONE;
    Menu_RenderMessageWindows(&w, 1, 0);
    Menu_FlushUiBatches();
    GfxSetViewportRect(0, 0, 640, 480, GetEngineContext());
    /* Each state stays at least 8 s after its cue so the harness has time to take its screenshot. */
    switch (s_stage) {
    case STAGE_SHOW:
        if (now - s_t >= 3000) {
            plat_log("prompt: probe cue default");
            s_stage = STAGE_DEFAULT;
            s_t = now;
        }
        break;
    case STAGE_DEFAULT:
    case STAGE_SWAPPED:
        if (now - s_t >= 8000) {
            s_stage++;
            set_map(s_stage);
            plat_log("prompt: probe map %s", s_stage == STAGE_SWAPPED_SET ? "swapped" : "unbound");
            s_t = now;
        }
        break;
    case STAGE_SWAPPED_SET:
    case STAGE_UNBOUND_SET:
        if (now - s_t >= 1500) {
            s_stage++;
            plat_log("prompt: probe cue %s", s_stage == STAGE_SWAPPED ? "swapped" : "unbound");
            s_t = now;
        }
        break;
    default:
        break;
    }
    s_busy = 0;
}
#else
void PortPrompt_ProbeTitleFrame(void) {}
#endif
