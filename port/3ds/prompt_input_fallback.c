/* Weak stand-ins for the input contract functions the button prompts call (area: prompts).
 *
 * The prompts branch starts from a tree without port/3ds/input_native.h. These definitions keep it
 * building and running over a mutable copy of the default map, which is identical to the port's
 * effective mapping today (A = OK = Circle, B = CANCEL = Cross, ...). The input area's strong
 * definitions replace every one of them at link; the lead deletes this file at integration. */
#include <3ds.h>
#include <string.h>
#include "prompt_input.h"

/* PSX bit of each PlatAction (game/include/lib/enums/file.h, enum InputButton). */
static const unsigned k_action_bit[PLAT_ACT_COUNT] = {
    0x0020, /* OK: Circle */
    0x0040, /* CANCEL: Cross */
    0x0010, /* MENU: Triangle */
    0x0080, /* SWITCH: Square */
    0x0004, /* PAGEUP: L1 */
    0x0008, /* PAGEDOWN: R1 */
    0x0001, /* CAMERA: L2 */
    0x0002, /* TARGET: R2 */
    0x0100, /* ASSIST: SELECT */
    0x0800, /* START */
    0x1000, /* UP */
    0x4000, /* DOWN */
    0x8000, /* LEFT */
    0x2000, /* RIGHT */
};

static unsigned char s_map[PLAT_ACT_COUNT];
static int s_map_ready;
static unsigned s_serial;

__attribute__((weak)) int plat_input_is_new3ds(void)
{
    bool is_new = false;
    if (R_FAILED(APT_CheckNew3DS(&is_new)))
        return 0;
    return is_new ? 1 : 0;
}

__attribute__((weak)) void plat_input_default_map(unsigned char map[PLAT_ACT_COUNT])
{
    int new3ds = plat_input_is_new3ds();
    map[PLAT_ACT_OK] = PLAT_CTL_A;
    map[PLAT_ACT_CANCEL] = PLAT_CTL_B;
    map[PLAT_ACT_MENU] = PLAT_CTL_X;
    map[PLAT_ACT_SWITCH] = PLAT_CTL_Y;
    map[PLAT_ACT_PAGEUP] = PLAT_CTL_L;
    map[PLAT_ACT_PAGEDOWN] = PLAT_CTL_R;
    map[PLAT_ACT_CAMERA] = new3ds ? PLAT_CTL_ZL : PLAT_CTL_NONE;
    map[PLAT_ACT_TARGET] = new3ds ? PLAT_CTL_ZR : PLAT_CTL_NONE;
    map[PLAT_ACT_ASSIST] = PLAT_CTL_SELECT;
    map[PLAT_ACT_START] = PLAT_CTL_START;
    map[PLAT_ACT_UP] = PLAT_CTL_DPAD_UP;
    map[PLAT_ACT_DOWN] = PLAT_CTL_DPAD_DOWN;
    map[PLAT_ACT_LEFT] = PLAT_CTL_DPAD_LEFT;
    map[PLAT_ACT_RIGHT] = PLAT_CTL_DPAD_RIGHT;
}

static void ensure_map(void)
{
    if (!s_map_ready) {
        plat_input_default_map(s_map);
        s_map_ready = 1;
    }
}

__attribute__((weak)) void plat_input_get_map(unsigned char map[PLAT_ACT_COUNT])
{
    ensure_map();
    memcpy(map, s_map, PLAT_ACT_COUNT);
}

__attribute__((weak)) void plat_input_set_map(const unsigned char map[PLAT_ACT_COUNT])
{
    memcpy(s_map, map, PLAT_ACT_COUNT);
    s_map_ready = 1;
    s_serial++;
}

__attribute__((weak)) unsigned plat_input_map_serial(void)
{
    return s_serial;
}

__attribute__((weak)) int plat_input_action_for_bit(unsigned psxBit)
{
    int a;
    for (a = 0; a < PLAT_ACT_COUNT; a++)
        if (k_action_bit[a] == psxBit)
            return a;
    return -1;
}

__attribute__((weak)) int plat_input_control_for_action(int action)
{
    if (action < 0 || action >= PLAT_ACT_COUNT)
        return PLAT_CTL_NONE;
    ensure_map();
    return s_map[action];
}
