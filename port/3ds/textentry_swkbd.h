/* 3DS system keyboard (swkbd) for the naming screens (area: textentry).
 *
 * The name entry screen calls plat_textentry_request(); the main loop calls plat_textentry_service()
 * once per frame outside any Citro3D frame, which runs the applet; the screen then polls the result. */
#ifndef FF7_3DS_TEXTENTRY_SWKBD_H
#define FF7_3DS_TEXTENTRY_SWKBD_H

#ifdef __cplusplus
extern "C" {
#endif

enum {
    PLAT_TEXTENTRY_IDLE = 0,    /* nothing requested */
    PLAT_TEXTENTRY_PENDING,     /* requested, applet not finished (also while HOME/reset/power is handled) */
    PLAT_TEXTENTRY_OK,          /* right button: text returned */
    PLAT_TEXTENTRY_DEFAULT,     /* left button 'Default' */
    PLAT_TEXTENTRY_ERROR        /* applet failed: the caller falls back to its pad UI */
};

/* Ask for a keyboard session. UTF-8 initial text and hint (either may be NULL), maxLen characters. */
void plat_textentry_request(const char *initialUtf8, const char *hintUtf8, int maxLen);
/* Current state. On OK, copies the UTF-8 text to out and returns to IDLE (the result is consumed);
 * DEFAULT and ERROR are consumed too. PENDING and IDLE are returned as they are. */
int plat_textentry_poll(char *out, int cap);
/* Run a requested session (blocks while the applet is up). Call once per frame before plat_input_poll. */
void plat_textentry_service(void);

#ifdef __cplusplus
}
#endif
#endif
