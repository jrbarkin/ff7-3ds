/* Copyright (c) bhuiyah, from ff7-recomp-android 69e1951 (https://github.com/bhuiyah/ff7-recomp-android), GPL-3.0-only.
 * Modified for FF7-3DS on 2026-12-05: CompanionView.java / PanelButton.java / WorldMap.java (the Thor's bottom-screen
 * view: blue gradient windows with light borders, party cards with HP/MP/limit bars, tab lists, enemy HP, world map
 * panel, touch button row) reflowed to the 3DS bottom screen (320x240) and redrawn with Citro2D; touch buttons inject
 * game actions through plat_input_inject_action() (on an Old 3DS also L2 and R2). Portraits, the missables/guide
 * panels, save states, speed and booster buttons are not ported.
 *
 * Bottom-screen UI (area: ui). plat_ui_frame runs inside the open Citro3D frame as its last draw. */
#include <3ds.h>
#include <citro2d.h>
#include <stdio.h>
#include <string.h>
#include "platform.h"
#include "input_native.h"
#include "ui_state.h"
#include "ui_gamegfx.h"

#define READ_EVERY 6 /* frames between snapshot reads */

#define COL(r, g, b, a) C2D_Color32((r), (g), (b), (a))
#define WHITE COL(255, 255, 255, 255)
#define LIGHT COL(0xDC, 0xDC, 0xF0, 255)
#define LABEL COL(0x8F, 0xB4, 0xE8, 255)
#define DIM COL(0x80, 0x90, 0xB0, 255)
#define GOLD COL(0xF5, 0xC8, 0x4A, 255)
#define GAME_TEXT_DY 0 /* the game font cell sits this much lower than the system font line */

static struct {
    int up;
    C2D_TextBuf buf;
    UiSnapshot snap;
    int frame, read;
    int tab;  /* 0 items, 1 materia, 2 key items */
    int page;
    int touchDown;
    int blinkFrame; /* counts drawn frames, for the full limit gauge */
    int tx, ty;
} u;

/* Touch buttons are semantic: each injects a PlatAction (input_native.h), so it follows the action, not
 * whichever 3DS button the player bound to it. act is -1 for buttons that press nothing. */
typedef struct { int x, y, w, h; const char *label; int act; int id; } Btn;
enum { B_MENU, B_OK, B_CANCEL, B_START, B_MARK, B_L2, B_R2, B_TAB0, B_TAB1, B_TAB2, B_PREV, B_NEXT, B_COUNT };
static const Btn k_btn[B_COUNT] = {
    { 2, 214, 60, 24, "Menu", PLAT_ACT_MENU, B_MENU },         /* Triangle opens the main menu */
    { 66, 214, 60, 24, "OK", PLAT_ACT_OK, B_OK },              /* Circle */
    { 130, 214, 60, 24, "Cancel", PLAT_ACT_CANCEL, B_CANCEL }, /* Cross */
    { 194, 214, 60, 24, "Start", PLAT_ACT_START, B_START },
    { 258, 214, 60, 24, "Mark", -1, B_MARK },                  /* performance log marker: "this felt slow" */
    { 2, 194, 62, 17, "L2", PLAT_ACT_CAMERA, B_L2 },           /* Old 3DS only: no ZL, CAMERA is unbound */
    { 68, 194, 62, 17, "R2", PLAT_ACT_TARGET, B_R2 },          /* Old 3DS only: no ZR, TARGET is unbound */
    { 138, 32, 44, 14, "Items", -1, B_TAB0 },
    { 184, 32, 54, 14, "Materia", -1, B_TAB1 },
    { 240, 32, 28, 14, "Key", -1, B_TAB2 },
    { 272, 32, 18, 14, "<", -1, B_PREV },
    { 292, 32, 20, 14, ">", -1, B_NEXT },
};
#define TOUCH_FRAMES 4 /* polls a touch button holds its action */

/* L2 and R2 show on an Old 3DS only, where CAMERA and TARGET have no shoulder button by default, and only in
 * game (they sit under the party cards; before the game starts the logo panel is there). */
static int shown(const Btn *b, const UiSnapshot *s)
{
    return (b->id != B_L2 && b->id != B_R2) || (!plat_input_is_new3ds() && s->inGame);
}

/* ---- primitives ---- */

static void rect(float x, float y, float w, float h, u32 c) { C2D_DrawRectSolid(x, y, 0, w, h, c); }

static void frame_box(float x, float y, float w, float h, u32 c)
{
    rect(x, y, w, 1, c); rect(x, y + h - 1, w, 1, c);
    rect(x, y, 1, h, c); rect(x + w - 1, y, 1, h, c);
}

/* FF7 window: the game's own 4-corner gradient (the player's Config window colours, ui_state.h winColor) with a
 * light border. Panels are drawn by the frame code below, which sets win_tl.. from the snapshot first. */
static u32 win_c[4]; /* tl, tr, bl, br */

/* The frame of the game's windows, measured on the game's own battle HUD windows (a 320x240 top-screen capture, the
 * three-pixel bevel of the btl_win edge tiles; the greys are entries of btl_win_l.tex's palette): from the outside
 * in, the top edge is 148, 222, 74, the bottom edge 74, 222, 148, the left edge 123, 198, 49 and the right edge
 * 49, 198, 123. The corners are cut by one pixel. */
static const unsigned char k_edge_top[3] = { 148, 222, 74 }, k_edge_bot[3] = { 74, 222, 148 },
                           k_edge_left[3] = { 123, 198, 49 }, k_edge_right[3] = { 49, 198, 123 };
#define GREY(v) COL((v), (v), (v), 255)

/* The game draws a window as the colour gradient inside the frame minus 3 px (Menu_DrawWindowFrame1x: innerRemaining =
 * x + 3, width - 6, height - 6) and the frame tiles of btl_win_l.tex over it (gg_frame, read at run time). Until the
 * game graphics are up the line bevel measured on the game's windows stands in. */
#define WIN_PAD 6 /* text ink inset from the frame's outer edge, as the game's 1x windows set it (ui_pad_check.py) */
static void window(float x, float y, float w, float h)
{
    int i;
    C2D_DrawRectangle(x + 3, y + 3, 0, w - 6, h - 6, win_c[0], win_c[1], win_c[2], win_c[3]);
    if (gg_ready() && gg_frame_ready()) { gg_frame(x, y, w, h); return; }
    for (i = 0; i < 3; i++) {
        rect(x + i, y + 1, 1, h - 2, GREY(k_edge_left[i]));
        rect(x + w - 1 - i, y + 1, 1, h - 2, GREY(k_edge_right[i]));
    }
    for (i = 0; i < 3; i++) {
        rect(x + 1, y + i, w - 2, 1, GREY(k_edge_top[i]));
        rect(x + 1, y + h - 1 - i, w - 2, 1, GREY(k_edge_bot[i]));
    }
}

/* Gauge colours as the game draws them. HP and MP: Menu_DrawResourceGauge1x (menu_text_primitives.cpp:2536): a
 * track that fades from 0x500000 at the top to black at the bottom (alpha 0x80, one pixel taller than the fill), and
 * the fill running from the gauge colour at its left end to 0xC8C8C8 at the right end of the fill (so the fade
 * shortens with the fill); HP colour 0x0080FF and MP 0x00FF80 (Battle_DrawPartyMemberHpMpGauges1x,
 * battle_hud_lists.cpp:290-306). The limit bar: Menu_DrawGaugeBar1x (menu_text_primitives.cpp:2965), the upper half
 * fading black to the colour and the lower half 0x808080 to the colour, colour 0x802050 (battle_hud_lists.cpp:519);
 * when the limit is full it blinks through g_BtlGaugeStatusColors (battle_hud_lists.cpp:72). */
#define HPMP_UL 11 /* rows from the top of the number line to its underline gauge */
#define GAUGE_HP 0x0080FF
#define GAUGE_MP 0x00FF80
#define GAUGE_LIMIT 0x802050
#define GAUGE_ENEMY 0xC80000 /* the game's "falling" gauge colour (0x80C80000); it draws no enemy gauge */
#define GAUGE_TRACK_TOP COL(0x50, 0, 0, 0x80)
#define GAUGE_TRACK_BOT COL(0, 0, 0, 0x80)
#define GAUGE_FILL_END 0xC8C8C8
#define RGB(c) COL(((c) >> 16) & 255, ((c) >> 8) & 255, (c) & 255, 255)

static float clamp01(float f) { return f < 0 ? 0 : f > 1 ? 1 : f; }

static void gauge(float x, float y, float w, float h, float frac, unsigned rgb)
{
    float fw = w * clamp01(frac);
    C2D_DrawRectangle(x, y, 0, w, h + 1, GAUGE_TRACK_TOP, GAUGE_TRACK_TOP, GAUGE_TRACK_BOT, GAUGE_TRACK_BOT);
    if (fw >= 1) C2D_DrawRectangle(x, y, 0, fw, h, RGB(rgb), RGB(GAUGE_FILL_END), RGB(rgb), RGB(GAUGE_FILL_END));
}

/* The boxed gauge (LIMIT and TIME in the battle HUD, Menu_DrawGaugeBar1x over the btl_win frame quad at (16,0) 40x10):
 * 38x9 with its shadow, measured on the game's 320x240 HUD: light frame (0xAD, outer 0x7B), dark track of 32x6 whose
 * rows run 0x18, 0x5A, 0x6B, 0x7B, 0x7B, 0x6B, and the fill added on the track: the upper three rows from black to the
 * gauge colour, the lower three from 0x808080 to it, row t = 1/6, 3/6, 5/6 (so the lighter band sits below the middle).
 * (x, y) is the top-left of the box; the track starts at x + 3, y + 1. */
#define LBOX_W 38
#define LBOX_H 9
#define LBOX_TRACK 32
static void limit_box(float x, float y, float frac, unsigned rgb)
{
    static const unsigned char trk[6] = { 0x18, 0x5A, 0x6B, 0x7B, 0x7B, 0x6B };
    const int cr = (rgb >> 16) & 255, cg = (rgb >> 8) & 255, cb = rgb & 255;
    int r, fw = (int)(LBOX_TRACK * clamp01(frac));
    u32 ad = GREY(0xAD), ob = GREY(0x7B), dk = GREY(0x18);
    rect(x, y, 1, 8, ob); rect(x + 1, y, 35, 1, ad); rect(x + 36, y, 1, 8, ob); rect(x, y + 7, 37, 1, ad);
    rect(x, y + 7, 1, 1, ob); rect(x + 36, y + 7, 1, 1, ob);
    rect(x + 37, y, 1, 8, dk); rect(x, y + 8, LBOX_W, 1, dk);
    rect(x + 1, y + 1, 1, 6, ad); rect(x + 35, y + 1, 1, 6, ad); rect(x + 2, y + 1, 1, 6, dk);
    for (r = 0; r < 6; r++) {
        float t = ((r % 3) * 2 + 1) / 6.0f;
        int base = r < 3 ? 0 : 0x80, ar, ag, ab;
        rect(x + 3, y + 1 + r, LBOX_TRACK, 1, GREY(trk[r]));
        if (fw < 1) continue;
        ar = trk[r] + (int)(base + (cr - base) * t); ag = trk[r] + (int)(base + (cg - base) * t); ab = trk[r] + (int)(base + (cb - base) * t);
        rect(x + 3, y + 1 + r, fw, 1, COL(ar > 255 ? 255 : ar, ag > 255 ? 255 : ag, ab > 255 ? 255 : ab, 255));
    }
}

enum { AL_L, AL_C, AL_R };

/* Text in the game's menu font (palette colour ci, GG_*) when its graphics are loaded, else the system font at
 * scale sc in colour col. The game font is one fixed size (12 pixel cells), so sc only matters to the fallback. */
static void text(const char *s, float x, float y, float sc, u32 col, int ci, int align, float maxw)
{
    C2D_Text t;
    float w, h;
    if (!s[0]) return;
    if (gg_ready()) { gg_text(s, x, y + GAME_TEXT_DY, ci, align == AL_C ? GG_AL_C : align == AL_R ? GG_AL_R : GG_AL_L, maxw); return; }
    C2D_TextParse(&t, u.buf, s);
    C2D_TextGetDimensions(&t, sc, sc, &w, &h);
    if (maxw > 0 && w > maxw) { sc *= maxw / w; w = maxw; }
    if (align == AL_C) x -= w / 2; else if (align == AL_R) x -= w;
    C2D_DrawText(&t, C2D_WithColor, x, y, 0, sc, sc, col);
}

static int hit(const Btn *b)
{
    return u.touchDown && u.tx >= b->x && u.tx < b->x + b->w && u.ty >= b->y && u.ty < b->y + b->h;
}

static void button(const Btn *b, int selected)
{
    int down = hit(b);
    u32 t, bt, fg = WHITE, bord = LIGHT;
    if ((selected || down) && gg_ready()) { /* the game's look: the hand and yellow text on the window colours */
        t = COL(0x2C, 0x3C, 0x8A, 255); bt = COL(0x14, 0x20, 0x58, 255); bord = COL(0xFF, 0xE0, 0x8A, 255);
    } else if (selected || down) { /* PanelButton gold */
        t = COL(0xF0, 0xCF, 0x6A, 255); bt = COL(0xB9, 0x8A, 0x28, 255); fg = COL(0x2A, 0x1A, 0x00, 255); bord = COL(0xFF, 0xE0, 0x8A, 255);
    } else {
        t = COL(0x22, 0x30, 0x6A, 255); bt = COL(0x10, 0x1A, 0x44, 255);
    }
    C2D_DrawRectangle(b->x, b->y, 0, b->w, b->h, t, t, bt, bt);
    frame_box(b->x, b->y, b->w, b->h, bord);
    /* the game's hand cursor marks the selected or pressed button when the label fits beside it (glyphs are never
     * squeezed: a label that does not fit with the hand keeps the whole button and loses the hand) */
    if ((selected || down) && gg_ready() && gg_text_width(b->label) + 20 <= b->w - 4) {
        gg_hand(b->x + 3, b->y + b->h / 2.0f - 3.5f, 0.5f);
        text(b->label, b->x + 16 + (b->w - 18) / 2.0f, b->y + (b->h > 20 ? 6 : 1), 0.42f, fg, GG_YELLOW, AL_C, b->w - 20);
        return;
    }
    text(b->label, b->x + b->w / 2.0f, b->y + (b->h > 20 ? 6 : 1), 0.42f, fg, selected || down ? GG_YELLOW : GG_WHITE, AL_C, b->w - 4);
}

/* ---- screens ---- */

static void header(const UiSnapshot *s)
{
    char b[32];
    window(2, 2, 316, 24);
    text(s->inGame && s->location[0] ? s->location : "FINAL FANTASY VII", 2 + WIN_PAD, 7, 0.5f, WHITE, GG_WHITE, AL_L, 150);
    if (s->inGame) {
        unsigned t = s->seconds;
        snprintf(b, sizeof b, "%02u:%02u:%02u", t / 3600 % 100, t / 60 % 60, t % 60);
        text(b, 214, 7, 0.42f, LIGHT, GG_WHITE, AL_C, 70);
        snprintf(b, sizeof b, "%u G", s->gil);
        text(b, 318 - WIN_PAD, 7, 0.45f, GOLD, GG_YELLOW, AL_R, 80);
    }
}

/* Party card layout (offsets from the card's top-left, 128x54): the name and level at +5, HP at +17 and MP at +29
 * with the game's thin underline gauge 11 px below each number line (the value as current/max, "%3d/%4d" as the HUD
 * prints it), the LMT box at +42. */
#define CARD_H 54
#define HPMP_GAUGE_W 60 /* Battle_DrawPartyMemberHpMpGauges1x: the HP gauge is 60 wide */
static void party_cards(const UiSnapshot *s)
{
    int i;
    for (i = 0; i < 3; i++) {
        const UiMember *m = &s->party[i];
        float y = 28 + i * 55, xr = 2 + 128 - WIN_PAD, xl = 2 + WIN_PAD;
        char b[24];
        int low;
        window(2, y, 128, CARD_H);
        if (!m->valid) continue;
        text(m->name, xl, y + 5, 0.45f, WHITE, GG_WHITE, AL_L, 76);
        snprintf(b, sizeof b, "Lv %d", m->level);
        text(b, xr, y + 5, 0.38f, DIM, GG_CYAN, AL_R, 40);
        low = m->hp * 4 <= m->mhp; /* HP at or under a quarter turns yellow, as in the game's battle HUD */
        text("HP", xl, y + 17, 0.36f, LABEL, GG_WHITE, AL_L, 0);
        snprintf(b, sizeof b, "%3d/%4d", m->hp, m->mhp);
        text(b, xr, y + 17, 0.38f, low ? GOLD : WHITE, low ? GG_YELLOW : GG_WHITE, AL_R, 0);
        gauge(xr - HPMP_GAUGE_W, y + 17 + HPMP_UL, HPMP_GAUGE_W, 1, m->mhp > 0 ? (float)m->hp / m->mhp : 0, GAUGE_HP);
        text("MP", xl, y + 29, 0.36f, LABEL, GG_WHITE, AL_L, 0);
        snprintf(b, sizeof b, "%3d/%4d", m->mp, m->mmp);
        text(b, xr, y + 29, 0.38f, WHITE, GG_WHITE, AL_R, 0);
        gauge(xr - HPMP_GAUGE_W, y + 29 + HPMP_UL, HPMP_GAUGE_W, 1, m->mmp > 0 ? (float)m->mp / m->mmp : 0, GAUGE_MP);
        text("LMT", xl, y + 41, 0.36f, LABEL, GG_WHITE, AL_L, 0);
        {
            static const unsigned blink[4] = { 0x000080, 0x800080, 0x800000, 0x804000 }; /* g_BtlGaugeStatusColors */
            limit_box(xl + 32, y + 42, m->limit / 255.0f, m->limit >= 255 ? blink[(u.blinkFrame >> 3) & 3] : GAUGE_LIMIT);
        }
        if (m->limit >= 255) {
            text("LIMIT", xr, y + 41, 0.38f, COL(0xFF, 0x90, 0xC8, 255), GG_RED, AL_R, 40);
        } else {
            snprintf(b, sizeof b, "Lv %d", m->limitLevel);
            text(b, xr, y + 41, 0.38f, DIM, GG_CYAN, AL_R, 40);
        }
    }
}

#define ROW_H 12
#define LIST_Y 50
#define LIST_ROWS 12

static void tab_panel(const UiSnapshot *s)
{
    const UiRow *rows;
    int n, pages, i, from, t;
    char b[32];
    window(132, 26, 186, 186);
    for (t = 0; t < 3; t++) button(&k_btn[B_TAB0 + t], u.tab == t);
    button(&k_btn[B_PREV], 0);
    button(&k_btn[B_NEXT], 0);
    rows = u.tab == 0 ? s->items : u.tab == 1 ? s->materia : s->keys;
    n = u.tab == 0 ? s->nItems : u.tab == 1 ? s->nMateria : s->nKeys;
    pages = (n + LIST_ROWS - 1) / LIST_ROWS;
    if (pages < 1) pages = 1;
    if (u.page >= pages) u.page = pages - 1;
    if (u.page < 0) u.page = 0;
    from = u.page * LIST_ROWS;
    for (i = 0; i < LIST_ROWS && from + i < n; i++) {
        float y = LIST_Y + i * ROW_H;
        const UiRow *r = &rows[from + i];
        text(r->name, 132 + WIN_PAD, y, 0.4f, LIGHT, GG_WHITE, AL_L, u.tab == 2 ? 170 : 128);
        if (u.tab == 0) { snprintf(b, sizeof b, "%d", r->qty); text(b, 318 - WIN_PAD, y, 0.4f, WHITE, GG_WHITE, AL_R, 36); }
        else if (u.tab == 1) { snprintf(b, sizeof b, "%d AP", r->qty); text(b, 318 - WIN_PAD, y, 0.36f, DIM, GG_CYAN, AL_R, 46); }
        rect(132 + WIN_PAD, y + ROW_H - 1, 174, 1, COL(255, 255, 255, 0x30));
    }
    if (n == 0) text("(none)", 225, 110, 0.45f, DIM, GG_CYAN, AL_C, 0);
    snprintf(b, sizeof b, "%d/%d", u.page + 1, pages);
    text(b, 318 - WIN_PAD, 198, 0.34f, DIM, GG_CYAN, AL_R, 0);
}

static void enemy_panel(const UiSnapshot *s)
{
    int i, k = 0;
    window(132, 26, 186, 186);
    text("Enemies", 132 + WIN_PAD, 30, 0.42f, LABEL, GG_CYAN, AL_L, 0);
    for (i = 0; i < 6; i++) {
        const UiEnemy *e = &s->enemy[i];
        float y = 46 + k * 28;
        char b[24];
        if (!e->valid) continue;
        text(e->name, 132 + WIN_PAD, y, 0.45f, e->hp > 0 ? WHITE : DIM, e->hp > 0 ? GG_WHITE : GG_GREY, AL_L, 110);
        snprintf(b, sizeof b, "%d/%d", e->hp, e->mhp);
        text(b, 318 - WIN_PAD, y, 0.38f, LIGHT, GG_WHITE, AL_R, 64);
        gauge(132 + WIN_PAD, y + HPMP_UL, 174, 1, e->mhp > 0 ? (float)e->hp / e->mhp : 0, GAUGE_ENEMY);
        k++;
    }
    if (!k) text("(no enemy data)", 225, 110, 0.42f, DIM, GG_CYAN, AL_C, 0);
}

/* WorldMap.java draws the real map bitmap; here a grid of the 9x7 map blocks with the party marker.
 * PORT-STUB(ui): no map artwork. */
static void world_panel(const UiSnapshot *s)
{
    int i;
    float mx = 138, my = 46, mw = 174, mh = 135;
    window(132, 26, 186, 186);
    text("World Map", 132 + WIN_PAD, 30, 0.42f, LABEL, GG_CYAN, AL_L, 0);
    rect(mx, my, mw, mh, COL(0x14, 0x30, 0x58, 255));
    for (i = 1; i < 9; i++) rect(mx + mw * i / 9.0f, my, 1, mh, COL(255, 255, 255, 0x18));
    for (i = 1; i < 7; i++) rect(mx, my + mh * i / 7.0f, mw, 1, COL(255, 255, 255, 0x18));
    frame_box(mx, my, mw, mh, DIM);
    if (s->hasWorldPos) {
        float fx = s->worldX / (36.0f * 8192.0f), fz = s->worldZ / (28.0f * 8192.0f);
        char b[40];
        if (fx < 0) fx = 0;
        if (fx > 1) fx = 1;
        if (fz < 0) fz = 0;
        if (fz > 1) fz = 1;
        rect(mx + fx * mw - 3, my + fz * mh - 3, 7, 7, COL(0xE0, 0x28, 0x28, 255));
        frame_box(mx + fx * mw - 3, my + fz * mh - 3, 7, 7, WHITE);
        snprintf(b, sizeof b, "x %d  z %d", s->worldX >> 3, s->worldZ >> 3);
        text(b, 225, 190, 0.36f, DIM, GG_CYAN, AL_C, 0);
    }
}

/* The title page says it once: the header carries the game's name, the panel the one status line. */
static void logo_panel(const UiSnapshot *s)
{
    window(2, 28, 316, 182);
    text(s->mode == UI_MODE_OTHER ? "Opening" : "Waiting for a game", 160, 112, 0.45f, DIM, GG_CYAN, AL_C, 296 - 2 * WIN_PAD);
}

/* ---- touch ---- */

/* Reads the frame's single HID scan (plat_input_poll): the held state for the button highlight, and the
 * touch-down edge (plat_input_touch_pressed, which ignores a touch still held from a system applet). */
static void touch(const UiSnapshot *s)
{
    touchPosition tp;
    int i, down, x, y;
    u.touchDown = (plat_input_hid_held() & KEY_TOUCH) != 0;
    if (u.touchDown) { hidTouchRead(&tp); u.tx = tp.px; u.ty = tp.py; }
    down = plat_input_touch_pressed(&x, &y);
    if (!down || s->layout == UI_LAYOUT_CINEMATIC) return;
    u.touchDown = 1;
    u.tx = x;
    u.ty = y;
    for (i = 0; i < B_COUNT; i++) {
        const Btn *b = &k_btn[i];
        if (!shown(b, s) || !hit(b)) continue;
        if (b->act >= 0) plat_input_inject_action(b->act, TOUCH_FRAMES);
        else if (b->id == B_MARK) plat_perf_marker();
        else if (s->inGame && s->mode != UI_MODE_BATTLE && s->mode != UI_MODE_WORLD) {
            if (b->id >= B_TAB0 && b->id <= B_TAB2) { u.tab = b->id - B_TAB0; u.page = 0; }
            else if (b->id == B_PREV) u.page--;
            else if (b->id == B_NEXT) u.page++;
        }
        return;
    }
}

/* ---- entry points ---- */

void plat_ui_init(void)
{
    if (u.up) return;
    if (!C2D_Init(C2D_DEFAULT_MAX_OBJECTS)) { plat_log("ui: C2D_Init failed"); return; }
    u.buf = C2D_TextBufNew(4096);
    if (!u.buf) { plat_log("ui: text buffer allocation failed"); C2D_Fini(); return; }
    u.up = 1;
    u.frame = READ_EVERY; /* read on the first frame */
    plat_log("ui: bottom screen up (Citro2D)");
}

void plat_ui_shutdown(void)
{
    if (!u.up) return;
    gg_shutdown();
    C2D_TextBufDelete(u.buf);
    C2D_Fini();
    u.up = 0;
}

void plat_ui_frame(void *bottom_target)
{
    C3D_RenderTarget *tgt = (C3D_RenderTarget *)bottom_target;
    const UiSnapshot *s = &u.snap;
    int i;
    if (!u.up || !tgt) return;
    if (!u.read || ++u.frame >= READ_EVERY) { u.frame = 0; u.read = 1; ui_state_read(&u.snap); }
    for (i = 0; i < 4; i++) win_c[i] = COL(s->winColor[i][0], s->winColor[i][1], s->winColor[i][2], 255);
    touch(s);
    u.blinkFrame++;

    C2D_TextBufClear(u.buf);
    C2D_Prepare();
    /* C2D_Prepare resets texenv, depth and cull but not blend or alpha test, which the graphics
     * driver leaves as the last game draw set them (a movie frame draws opaque: ONE/ZERO blend).
     * Glyphs are an alpha mask, so with that blend every glyph quad was a solid block. */
    C3D_AlphaBlend(GPU_BLEND_ADD, GPU_BLEND_ADD, GPU_SRC_ALPHA, GPU_ONE_MINUS_SRC_ALPHA, GPU_SRC_ALPHA, GPU_ONE_MINUS_SRC_ALPHA);
    C3D_AlphaTest(false, GPU_ALWAYS, 0);
    C3D_SetScissor(GPU_SCISSOR_DISABLE, 0, 0, 0, 0);
    C2D_TargetClear(tgt, s->layout == UI_LAYOUT_CINEMATIC ? COL(0, 0, 0, 255) : COL(0x06, 0x08, 0x14, 255));
    C2D_SceneBegin(tgt);
    if (s->layout == UI_LAYOUT_CINEMATIC) { /* FMV: dark and quiet, no party, panels or buttons */
        C2D_Flush();
        return;
    }
    header(s);
    if (!s->inGame) {
        logo_panel(s);
    } else {
        party_cards(s);
        if (s->layout == UI_LAYOUT_BATTLE) enemy_panel(s);
        else if (s->mode == UI_MODE_WORLD) world_panel(s);
        else tab_panel(s);
    }
    for (i = B_MENU; i <= B_R2; i++)
        if (shown(&k_btn[i], s)) button(&k_btn[i], 0);
    C2D_Flush();
}
