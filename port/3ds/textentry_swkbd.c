/* System keyboard session for the naming screens (see textentry_swkbd.h). */
#include <3ds.h>
#include <string.h>
#include "platform.h"
#include "textentry_convert.h"
#include "textentry_swkbd.h"
#if __has_include("input_native.h")
#include "input_native.h"
#else
void plat_input_suppress_until_release(void);
#endif

#define TE_BUF 128

static int s_state = PLAT_TEXTENTRY_IDLE;
static char s_initial[TE_BUF], s_hint[TE_BUF], s_result[TE_BUF];
static int s_maxLen = TE_NAME_MAX;

void plat_textentry_request(const char *initialUtf8, const char *hintUtf8, int maxLen) {
    strncpy(s_initial, initialUtf8 ? initialUtf8 : "", TE_BUF - 1);
    s_initial[TE_BUF - 1] = 0;
    strncpy(s_hint, hintUtf8 ? hintUtf8 : "", TE_BUF - 1);
    s_hint[TE_BUF - 1] = 0;
    s_maxLen = maxLen > 0 && maxLen <= TE_NAME_MAX ? maxLen : TE_NAME_MAX;
    s_state = PLAT_TEXTENTRY_PENDING;
}

int plat_textentry_poll(char *out, int cap) {
    int st = s_state;
    if (st == PLAT_TEXTENTRY_OK && out && cap > 0) {
        strncpy(out, s_result, (size_t)cap - 1);
        out[cap - 1] = 0;
    }
    if (st == PLAT_TEXTENTRY_OK || st == PLAT_TEXTENTRY_DEFAULT || st == PLAT_TEXTENTRY_ERROR)
        s_state = PLAT_TEXTENTRY_IDLE;
    return st;
}

/* Rejects characters the FF7 font cannot show. (Azahar's HLE applet does not run this; the caller
 * validates again.) */
static SwkbdCallbackResult filter_cb(void *user, const char **ppMessage, const char *text, size_t textlen) {
    (void)user; (void)textlen;
    if (!te_text_valid(text)) {
        *ppMessage = "Use letters, digits and common punctuation";
        return SWKBD_CALLBACK_CONTINUE;
    }
    return SWKBD_CALLBACK_OK;
}

void plat_textentry_service(void) {
    static int s_errLogged;
    if (s_state != PLAT_TEXTENTRY_PENDING || plat_should_quit()) return;

    SwkbdState swkbd;
    char buf[TE_BUF];
    memset(buf, 0, sizeof buf);
    swkbdInit(&swkbd, SWKBD_TYPE_NORMAL, 2, s_maxLen);
    swkbdSetInitialText(&swkbd, s_initial);
    swkbdSetHintText(&swkbd, s_hint);
    swkbdSetButton(&swkbd, SWKBD_BUTTON_LEFT, "Default", false);
    swkbdSetButton(&swkbd, SWKBD_BUTTON_RIGHT, "OK", true);
    swkbdSetValidation(&swkbd, SWKBD_NOTEMPTY_NOTBLANK, SWKBD_FILTER_CALLBACK, 0);
    swkbdSetFilterCallback(&swkbd, filter_cb, NULL);
    swkbdSetFeatures(&swkbd, SWKBD_ALLOW_HOME | SWKBD_ALLOW_RESET | SWKBD_ALLOW_POWER);

    SwkbdButton btn = swkbdInputText(&swkbd, buf, sizeof buf);
    SwkbdResult res = swkbdGetResult(&swkbd);
    plat_input_suppress_until_release(); /* the A press or touch that closed the keyboard must not reach FF7 */

    if (res == SWKBD_HOMEPRESSED) return;   /* stays PENDING: asked again next frame */
    if (res == SWKBD_RESETPRESSED || res == SWKBD_POWERPRESSED) return; /* the main loop is exiting */
    if (btn == SWKBD_BUTTON_RIGHT) {
        strncpy(s_result, buf, TE_BUF - 1);
        s_result[TE_BUF - 1] = 0;
        s_state = PLAT_TEXTENTRY_OK;
    } else if (btn == SWKBD_BUTTON_LEFT) {
        s_state = PLAT_TEXTENTRY_DEFAULT;
    } else {
        if (!s_errLogged) { s_errLogged = 1; plat_log("name: swkbd failed, result %d button %d", (int)res, (int)btn); }
        s_state = PLAT_TEXTENTRY_ERROR;
    }
}
