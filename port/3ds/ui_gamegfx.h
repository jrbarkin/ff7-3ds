/* The game's own menu graphics for the bottom-screen UI (area: ui): the 320x240 menu font (usfont_l.tex), its
 * advance widths (g_pTextSpacing, the kernel/window.bin metrics table the game's text code reads), the palette
 * colours of text, and the hand cursor from btl_win_l.tex. Everything is read at run time from the player's
 * menu/menu_us.lgp on the SD card; nothing from the game's data is stored in the repository. Every call is safe
 * when the data is missing: gg_ready() returns 0 and the caller draws with its own fallback. */
#ifndef FF7_3DS_UI_GAMEGFX_H
#define FF7_3DS_UI_GAMEGFX_H

#ifdef __cplusplus
extern "C" {
#endif

/* Text colour indices of the game's font palette (Menu_DrawEncodedString1x colourIndex). */
enum { GG_GREY = 0, GG_BLUE, GG_RED, GG_PURPLE, GG_GREEN, GG_CYAN, GG_YELLOW, GG_WHITE };

enum { GG_AL_L, GG_AL_C, GG_AL_R };

/* Lazy load: 1 once the font is up, 0 while not (data missing, metrics table not loaded yet; retried at intervals). */
int gg_ready(void);
void gg_shutdown(void);

/* Width in pixels of s at 1x: the sum of the game's lead+width advances. */
int gg_text_width(const char *s);
/* Draws s (printable ASCII) with the top-left of the 12 pixel line at x,y. Glyphs are never scaled: a string wider
 * than maxw (when > 0) is shortened from its end. M, W, m and w get a wider advance (see ui_gamegfx.c). Returns the
 * drawn width. */
int gg_text(const char *s, float x, float y, int colour, int align, float maxw);
/* The game's window frame (Menu_DrawWindowFrame1x tiles of btl_win_l.tex): 1 once loaded; gg_frame draws the 4 px
 * frame inside the rectangle x,y,w,h (the window colour is drawn by the caller inside x+3,y+3,w-6,h-6). */
int gg_frame_ready(void);
void gg_frame(float x, float y, float w, float h);
/* The hand cursor (24x13 at scale 1), top-left at x,y. */
void gg_hand(float x, float y, float scale);

/* Pure helpers, shared with the host-side tests. */
unsigned gg_morton8(unsigned x, unsigned y); /* index of texel (x, y) inside its 8x8 tile */
unsigned gg_bgra_to_rgba8(const unsigned char *bgra); /* palette entry B,G,R,A to the texel word 0xRRGGBBAA */

#ifdef __cplusplus
}
#endif
#endif
