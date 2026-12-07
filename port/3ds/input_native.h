/* Native 3DS input: the contract between port/3ds/input_3ds.c (owner: input) and its users (the game's
 * Input_Update and input-config screen, the bottom-screen UI, button prompts, the text-entry applet).
 *
 * The game keeps one input model: the semantic 32-bit held/pressed words of file_input_poll_bindings.cpp
 * (enum InputButton). This layer turns the 3DS controls into that word through a remappable action map:
 * each PlatAction has a fixed game mask (plat_input_action_mask), and each action is bound to one
 * PlatControl. Nothing here, or above it, models a PC keyboard, joystick or mouse. See docs/input.md. */
#ifndef FF7_3DS_INPUT_NATIVE_H
#define FF7_3DS_INPUT_NATIVE_H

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
void     plat_input_poll(void);                    /* name unchanged; main loop once per frame */
unsigned plat_input_held(void);                    /* semantic held word from this frame's snapshot and the CURRENT map */
unsigned plat_input_action_mask(int action);       /* primary bit | fixed extras (table in semantic_bits) */
int      plat_input_action_for_bit(unsigned psxBit); /* single bit INPUT_L2..INPUT_LEFT -> PlatAction, else -1 */
int      plat_input_control_for_action(int action);  /* bound PlatControl, PLAT_CTL_NONE if unbound */
void     plat_input_get_map(unsigned char map[PLAT_ACT_COUNT]);
void     plat_input_set_map(const unsigned char map[PLAT_ACT_COUNT]); /* bumps the serial */
void     plat_input_default_map(unsigned char map[PLAT_ACT_COUNT]);   /* depends on New/Old 3DS */
unsigned plat_input_map_serial(void);
int      plat_input_capture(void);                 /* a bindable PlatControl newly pressed this frame, else PLAT_CTL_NONE */
int      plat_input_is_new3ds(void);
int      plat_input_save(int customMode);          /* sdmc:/3ds/ff7-3ds/controls.cfg; 1 on success */
int      plat_input_load(int *customMode);         /* 0 = missing or invalid, defaults applied */
void     plat_input_inject_action(int action, int frames);
int      plat_input_touch_pressed(int *x, int *y); /* touch went down this frame; honours suppression */
unsigned plat_input_hid_held(void);                /* raw hidKeysHeld of this frame, platform chords only */
void     plat_input_suppress_until_release(void);  /* after a system applet: ignore controls and touch held now until released */

#ifdef __cplusplus
}
#endif
#endif
