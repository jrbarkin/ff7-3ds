/* The input contract the button prompts use (area: prompts).
 *
 * The contract header port/3ds/input_native.h is owned by the input area. Until it is merged this
 * header carries a verbatim copy of the enums and prototypes the prompts call; the weak fallbacks
 * in port/3ds/prompt_input_fallback.c define them over a mutable default map. Once input_native.h
 * exists, it is included instead and the input area's strong definitions win at link. */
#ifndef FF7_3DS_PROMPT_INPUT_H
#define FF7_3DS_PROMPT_INPUT_H

#if __has_include("input_native.h")
#include "input_native.h"
#else

#ifdef __cplusplus
extern "C" {
#endif

enum PlatControl {             /* stored in controls.cfg and used as atlas index: never renumber */
  PLAT_CTL_NONE = 0, PLAT_CTL_A = 1, PLAT_CTL_B = 2, PLAT_CTL_X = 3, PLAT_CTL_Y = 4,
  PLAT_CTL_L = 5, PLAT_CTL_R = 6, PLAT_CTL_ZL = 7, PLAT_CTL_ZR = 8,
  PLAT_CTL_START = 9, PLAT_CTL_SELECT = 10,
  PLAT_CTL_DPAD_UP = 11, PLAT_CTL_DPAD_DOWN = 12, PLAT_CTL_DPAD_LEFT = 13, PLAT_CTL_DPAD_RIGHT = 14,
  PLAT_CTL_CSTICK_UP = 15, PLAT_CTL_CSTICK_DOWN = 16, PLAT_CTL_CSTICK_LEFT = 17, PLAT_CTL_CSTICK_RIGHT = 18,
  PLAT_CTL_COUNT = 19 };
enum PlatAction {              /* FF7 Config row order, menu_input_config.cpp labels 3..16 */
  PLAT_ACT_OK = 0, PLAT_ACT_CANCEL, PLAT_ACT_MENU, PLAT_ACT_SWITCH, PLAT_ACT_PAGEUP, PLAT_ACT_PAGEDOWN,
  PLAT_ACT_CAMERA, PLAT_ACT_TARGET, PLAT_ACT_ASSIST, PLAT_ACT_START,
  PLAT_ACT_UP, PLAT_ACT_DOWN, PLAT_ACT_LEFT, PLAT_ACT_RIGHT, PLAT_ACT_COUNT = 14 };
int      plat_input_action_for_bit(unsigned psxBit); /* single bit INPUT_L2..INPUT_LEFT -> PlatAction, else -1 */
int      plat_input_control_for_action(int action);  /* bound PlatControl, PLAT_CTL_NONE if unbound */
void     plat_input_get_map(unsigned char map[PLAT_ACT_COUNT]);
void     plat_input_set_map(const unsigned char map[PLAT_ACT_COUNT]); /* bumps the serial */
void     plat_input_default_map(unsigned char map[PLAT_ACT_COUNT]);   /* depends on New/Old 3DS */
unsigned plat_input_map_serial(void);
int      plat_input_is_new3ds(void);

#ifdef __cplusplus
}
#endif

#endif /* __has_include("input_native.h") */
#endif
