/* Native 3DS input snapshot shared by port/3ds/input_3ds.c and the decomp's
 * game/src/lib/src/input/input.cpp. plat_input_poll() (platform.h) refreshes it
 * once per frame; the DI_* / Joystick_Poll functions only read it. */
#ifndef FF7_3DS_INPUT_STATE_H
#define FF7_3DS_INPUT_STATE_H

#ifdef __cplusplus
extern "C" {
#endif

/* Synthesized DirectInput keyboard state: 256 bytes, 0x80 = key down. */
const unsigned char *plat_input_dik_state(void);
/* Pop the oldest buffered keyboard event (DIDEVICEOBJECTDATA-style): returns 1
 * and fills *dik (DIK_* scan code), *data (0x80 press, 0 release) and *time_ms,
 * else 0. */
int plat_input_dik_pop(unsigned *dik, unsigned *data, unsigned *time_ms);
/* Number of buffered keyboard events; drop them all. */
int plat_input_dik_pending(void);
void plat_input_dik_flush(void);
/* Joystick 0 as WinMM would report it: axes 0..65535 (centre 32768), bit n of
 * *buttons = joystick button n (0..15). Always returns 1. */
int plat_input_joy_state(unsigned *x, unsigned *y, unsigned *buttons);

/* Touch/UI injection: hold the 3DS controls in `hid_mask` (KEY_A, KEY_X, ...) as if physically pressed for
 * `frames` plat_input_poll calls, starting with the next one. Re-injecting a held key extends it. Used by the
 * bottom-screen buttons (port/3ds/ui_draw.c). */
void plat_input_inject(unsigned hid_mask, int frames);

#ifdef __cplusplus
}
#endif
#endif
