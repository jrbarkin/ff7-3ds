/* include/lib/api/input.h: the functions and objects lib/input defines that other TUs use.
 * One declaration per name.
 *
 * PORT(input): the 3DS has no PC keyboard, mouse or joystick; the game's input words come from the native
 * action map (port/3ds/input_native.h, docs/input.md). The DirectInput and WinMM device calls are gone. */
#ifndef LIB_API_INPUT_H
#define LIB_API_INPUT_H

#ifdef __cplusplus
extern "C" {
#endif

/* input.cpp. TRANSITIONAL(textentry): inert, referenced only by menu_name_entry_screen.cpp until the
 * text-entry area replaces its keyboard typing with the 3DS system keyboard; then they are deleted. */
unsigned char *__cdecl DI_KeyboardGetState(void);
int __cdecl DI_KeyboardGetNextEvent(void);
int __cdecl DI_KeyboardFlushBuffer(void);

#ifdef __cplusplus
}
#endif

#endif /* LIB_API_INPUT_H */
