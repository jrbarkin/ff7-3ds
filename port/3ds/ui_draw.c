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

#define READ_EVERY 6 /* frames between snapshot reads */

#define COL(r, g, b, a) C2D_Color32((r), (g), (b), (a))
#define WHITE COL(255, 255, 255, 255)
#define LIGHT COL(0xDC, 0xDC, 0xF0, 255)
#define LABEL COL(0x8F, 0xB4, 0xE8, 255)
#define DIM COL(0x80, 0x90, 0xB0, 255)
#define GOLD COL(0xF5, 0xC8, 0x4A, 255)

static struct {
    int up;
    C2D_TextBuf buf;
    UiSnapshot snap;
    int frame, read;
    int tab;  /* 0 items, 1 materia, 2 key items */
    int page;
    int touchDown;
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
    { 134, 28, 44, 14, "Items", -1, B_TAB0 },
    { 180, 28, 44, 14, "Materia", -1, B_TAB1 },
    { 226, 28, 44, 14, "Key", -1, B_TAB2 },
    { 274, 28, 20, 14, "<", -1, B_PREV },
    { 296, 28, 20, 14, ">", -1, B_NEXT },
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

static void window(float x, float y, float w, float h)
{
    C2D_DrawRectangle(x, y, 0, w, h, win_c[0], win_c[1], win_c[2], win_c[3]);
    frame_box(x, y, w, h, LIGHT);
    frame_box(x + 1, y + 1, w - 2, h - 2, COL(0x50, 0x60, 0xA0, 255));
}

static void bar(float x, float y, float w, float h, float frac, u32 top, u32 bot)
{
    if (frac < 0) frac = 0;
    if (frac > 1) frac = 1;
    rect(x, y, w, h, COL(0x0A, 0x0E, 0x1E, 255));
    if (frac > 0) C2D_DrawRectangle(x, y, 0, w * frac, h, top, top, bot, bot);
}

enum { AL_L, AL_C, AL_R };
static void text(const char *s, float x, float y, float sc, u32 col, int align, float maxw)
{
    C2D_Text t;
    float w, h;
    if (!s[0]) return;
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
    if (selected || down) { /* PanelButton gold */
        t = COL(0xF0, 0xCF, 0x6A, 255); bt = COL(0xB9, 0x8A, 0x28, 255); fg = COL(0x2A, 0x1A, 0x00, 255); bord = COL(0xFF, 0xE0, 0x8A, 255);
    } else {
        t = COL(0x22, 0x30, 0x6A, 255); bt = COL(0x10, 0x1A, 0x44, 255);
    }
    C2D_DrawRectangle(b->x, b->y, 0, b->w, b->h, t, t, bt, bt);
    frame_box(b->x, b->y, b->w, b->h, bord);
    text(b->label, b->x + b->w / 2.0f, b->y + (b->h > 20 ? 5 : 0), 0.42f, fg, AL_C, b->w - 4);
}

/* ---- screens ---- */

static void header(const UiSnapshot *s)
{
    char b[32];
    window(2, 2, 316, 22);
    text(s->inGame && s->location[0] ? s->location : "Opening", 8, 5, 0.5f, WHITE, AL_L, 150);
    if (s->inGame) {
        unsigned t = s->seconds;
        snprintf(b, sizeof b, "%02u:%02u:%02u", t / 3600 % 100, t / 60 % 60, t % 60);
        text(b, 214, 6, 0.42f, LIGHT, AL_C, 70);
        snprintf(b, sizeof b, "%u G", s->gil);
        text(b, 312, 5, 0.45f, GOLD, AL_R, 80);
    }
}

static void party_cards(const UiSnapshot *s)
{
    int i;
    for (i = 0; i < 3; i++) {
        const UiMember *m = &s->party[i];
        float y = 28 + i * 55;
        char b[24];
        int low;
        window(2, y, 128, 52);
        if (!m->valid) continue;
        text(m->name, 8, y + 1, 0.45f, WHITE, AL_L, 76);
        snprintf(b, sizeof b, "Lv %d", m->level);
        text(b, 124, y + 2, 0.38f, DIM, AL_R, 40);
        low = m->hp * 4 <= m->mhp; /* low HP turns yellow like the companion's bars */
        text("HP", 8, y + 14, 0.36f, LABEL, AL_L, 0);
        bar(26, y + 18, 56, 6, (float)m->hp / m->mhp, low ? COL(0xE0, 0xB0, 0x20, 255) : COL(0x5E, 0xC8, 0xF0, 255),
            low ? COL(0xF0, 0xD0, 0x60, 255) : COL(0x2F, 0x6F, 0xD8, 255));
        snprintf(b, sizeof b, "%d", m->hp);
        text(b, 124, y + 13, 0.38f, low ? GOLD : WHITE, AL_R, 38);
        text("MP", 8, y + 26, 0.36f, LABEL, AL_L, 0);
        bar(26, y + 30, 56, 6, (float)m->mp / m->mmp, COL(0x7C, 0xE0, 0x7C, 255), COL(0x2E, 0x9E, 0x4E, 255));
        snprintf(b, sizeof b, "%d", m->mp);
        text(b, 124, y + 25, 0.38f, WHITE, AL_R, 38);
        text("LMT", 8, y + 38, 0.36f, LABEL, AL_L, 0);
        bar(26, y + 42, 56, 6, m->limit / 255.0f, COL(0xF0, 0x7F, 0xB0, 255), COL(0xC0, 0x30, 0x6E, 255));
        if (m->limit >= 255) {
            text("LIMIT", 124, y + 37, 0.38f, COL(0xFF, 0x90, 0xC8, 255), AL_R, 40);
        } else {
            snprintf(b, sizeof b, "Lv %d", m->limitLevel);
            text(b, 124, y + 37, 0.38f, DIM, AL_R, 40);
        }
    }
}

#define ROW_H 12
#define LIST_Y 46
#define LIST_ROWS 13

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
        text(r->name, 138, y, 0.4f, LIGHT, AL_L, u.tab == 2 ? 170 : 128);
        if (u.tab == 0) { snprintf(b, sizeof b, "%d", r->qty); text(b, 312, y, 0.4f, WHITE, AL_R, 36); }
        else if (u.tab == 1) { snprintf(b, sizeof b, "%d AP", r->qty); text(b, 312, y, 0.36f, DIM, AL_R, 46); }
        rect(136, y + ROW_H - 1, 178, 1, COL(255, 255, 255, 0x30));
    }
    if (n == 0) text("(none)", 225, 110, 0.45f, DIM, AL_C, 0);
    snprintf(b, sizeof b, "%d/%d", u.page + 1, pages);
    text(b, 312, 198, 0.34f, DIM, AL_R, 0);
}

static void enemy_panel(const UiSnapshot *s)
{
    int i, k = 0;
    window(132, 26, 186, 186);
    text("Enemies", 138, 29, 0.42f, LABEL, AL_L, 0);
    for (i = 0; i < 6; i++) {
        const UiEnemy *e = &s->enemy[i];
        float y = 46 + k * 28;
        char b[24];
        if (!e->valid) continue;
        text(e->name, 138, y, 0.45f, e->hp > 0 ? WHITE : DIM, AL_L, 110);
        snprintf(b, sizeof b, "%d/%d", e->hp, e->mhp);
        text(b, 312, y + 1, 0.38f, LIGHT, AL_R, 64);
        bar(138, y + 15, 174, 6, (float)e->hp / e->mhp, COL(0xE0, 0x50, 0x50, 255), COL(0xA0, 0x20, 0x20, 255));
        k++;
    }
    if (!k) text("(no enemy data)", 225, 110, 0.42f, DIM, AL_C, 0);
}

/* WorldMap.java draws the real map bitmap; here a grid of the 9x7 map blocks with the party marker.
 * PORT-STUB(ui): no map artwork. */
static void world_panel(const UiSnapshot *s)
{
    int i;
    float mx = 138, my = 46, mw = 174, mh = 135;
    window(132, 26, 186, 186);
    text("World Map", 138, 29, 0.42f, LABEL, AL_L, 0);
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
        text(b, 225, 190, 0.36f, DIM, AL_C, 0);
    }
}

static void logo_panel(const UiSnapshot *s)
{
    window(2, 28, 316, 182);
    text("FINAL FANTASY VII", 160, 80, 0.9f, WHITE, AL_C, 296);
    text(s->mode == UI_MODE_OTHER ? "Opening" : "Waiting for a game", 160, 130, 0.45f, DIM, AL_C, 0);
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
