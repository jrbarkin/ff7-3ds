/* Native 3DS button glyphs: the atlas art, the text-code decoder and the trace (area: prompts).
 *
 * The art is original and generated at run time: every cell is a shape drawn with integer math
 * (rounded rectangles and circles in doubled pixel coordinates) plus a label from the two pixel
 * fonts below. No Nintendo, system-font or game asset is used. tools/prompt_check.py parses the
 * tables in this file (palette, fonts, cells) and regenerates the atlas with the same rules; the
 * `atlas` check requires the dump of this generator to match it exactly. Keep the two in step.
 *
 * Atlas: PROMPT_ATLAS_W x PROMPT_ATLAS_H palette indices, one 16-colour palette, index 0 transparent.
 * Cells are 32x32 (START and SELECT 60x32); the 2x renderer draws them 1:1 in the game's 640x480
 * space, so on the top screen they appear at half size (16x16), filtered 2x2. Shapes and labels sit
 * on even atlas coordinates so the 2x2 filter keeps their edges sharp. See docs/button-prompts.md. */
#include <stdio.h>
#include <string.h>
#include <sys/stat.h>
#include "platform.h"
#include "prompt_glyphs.h"
#include "prompt_input.h"

/* ---- tables (parsed by tools/prompt_check.py: keep the layout) ------------------------------- */

/* PALETTE (0xAARRGGBB). No opaque entry is pure black, which the colour key would drop. */
static const unsigned k_palette[PROMPT_PALETTE_SIZE] = {
    0x00000000, /*  0 transparent */
    0xFF181820, /*  1 outline */
    0xFFF8F8F8, /*  2 light label */
    0xFF202028, /*  3 dark label */
    0xFFD83838, /*  4 A face (red) */
    0xFFE8C020, /*  5 B face (yellow) */
    0xFF3070E0, /*  6 X face (blue) */
    0xFF30A848, /*  7 Y face (green) */
    0xFF8890A0, /*  8 L/R shoulder face */
    0xFF4C5468, /*  9 ZL/ZR face */
    0xFF686C78, /* 10 START/SELECT pill face */
    0xFF505460, /* 11 D-pad body, touch face */
    0xFFF8A020, /* 12 lit direction (amber) */
    0xFF9098B0, /* 13 C-stick */
    0xFF20B0E0, /* 14 touch frame (cyan) */
    0xFFA0A0A0, /* 15 unbound cap */
};

typedef struct PromptFontGlyph {
    char ch;
    unsigned char rows[7];
} PromptFontGlyph;

/* FONT_BIG: 5x7, rows top to bottom, bit 4 is the left column. Drawn at 2x (10x14). */
static const PromptFontGlyph k_font_big[] = {
    {'A', {0x0E, 0x11, 0x11, 0x1F, 0x11, 0x11, 0x11}},
    {'B', {0x1E, 0x11, 0x11, 0x1E, 0x11, 0x11, 0x1E}},
    {'X', {0x11, 0x11, 0x0A, 0x04, 0x0A, 0x11, 0x11}},
    {'Y', {0x11, 0x11, 0x0A, 0x04, 0x04, 0x04, 0x04}},
    {'L', {0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x1F}},
    {'R', {0x1E, 0x11, 0x11, 0x1E, 0x14, 0x12, 0x11}},
    {'Z', {0x1F, 0x01, 0x02, 0x04, 0x08, 0x10, 0x1F}},
    {'2', {0x0E, 0x11, 0x01, 0x06, 0x08, 0x10, 0x1F}},
    {'?', {0x0E, 0x11, 0x01, 0x06, 0x04, 0x00, 0x04}},
};

/* FONT_SMALL: 3x5, rows top to bottom, bit 2 is the left column. Drawn at 2x (6x10). */
static const PromptFontGlyph k_font_small[] = {
    {'S', {0x7, 0x4, 0x7, 0x1, 0x7}},
    {'T', {0x7, 0x2, 0x2, 0x2, 0x2}},
    {'A', {0x2, 0x5, 0x7, 0x5, 0x5}},
    {'R', {0x6, 0x5, 0x6, 0x5, 0x5}},
    {'E', {0x7, 0x4, 0x6, 0x4, 0x7}},
    {'L', {0x4, 0x4, 0x4, 0x4, 0x7}},
    {'C', {0x7, 0x4, 0x4, 0x4, 0x7}},
};

enum { SHAPE_ROUND, SHAPE_TAB, SHAPE_ZTAB, SHAPE_PILL, SHAPE_DPAD, SHAPE_CSTICK, SHAPE_TOUCH };
enum { FONT_BIG, FONT_SMALL };
enum { DIR_NONE, DIR_UP, DIR_DOWN, DIR_LEFT, DIR_RIGHT };

typedef struct PromptCellSpec {
    unsigned char x, y, w, h; /* atlas rectangle */
    unsigned char shape, face, ink, font;
    const char *label;
    unsigned char dir;
} PromptCellSpec;

/* CELLS: index = PlatControl for 1..18 (never renumber), 0 unbound, 19/20 touch L2/R2. */
static const PromptCellSpec k_cells[PROMPT_CELL_COUNT] = {
    /*  0 unbound   */ {128, 64, 32, 32, SHAPE_ROUND, 15, 3, FONT_BIG, "?", DIR_NONE},
    /*  1 A         */ {0, 0, 32, 32, SHAPE_ROUND, 4, 2, FONT_BIG, "A", DIR_NONE},
    /*  2 B         */ {32, 0, 32, 32, SHAPE_ROUND, 5, 3, FONT_BIG, "B", DIR_NONE},
    /*  3 X         */ {64, 0, 32, 32, SHAPE_ROUND, 6, 2, FONT_BIG, "X", DIR_NONE},
    /*  4 Y         */ {96, 0, 32, 32, SHAPE_ROUND, 7, 2, FONT_BIG, "Y", DIR_NONE},
    /*  5 L         */ {128, 0, 32, 32, SHAPE_TAB, 8, 3, FONT_BIG, "L", DIR_NONE},
    /*  6 R         */ {160, 0, 32, 32, SHAPE_TAB, 8, 3, FONT_BIG, "R", DIR_NONE},
    /*  7 ZL        */ {192, 0, 32, 32, SHAPE_ZTAB, 9, 2, FONT_BIG, "ZL", DIR_NONE},
    /*  8 ZR        */ {224, 0, 32, 32, SHAPE_ZTAB, 9, 2, FONT_BIG, "ZR", DIR_NONE},
    /*  9 START     */ {0, 32, 60, 32, SHAPE_PILL, 10, 2, FONT_SMALL, "START", DIR_NONE},
    /* 10 SELECT    */ {60, 32, 60, 32, SHAPE_PILL, 10, 2, FONT_SMALL, "SELECT", DIR_NONE},
    /* 11 D-pad up  */ {120, 32, 32, 32, SHAPE_DPAD, 11, 12, FONT_BIG, "", DIR_UP},
    /* 12 D-pad dn  */ {152, 32, 32, 32, SHAPE_DPAD, 11, 12, FONT_BIG, "", DIR_DOWN},
    /* 13 D-pad lt  */ {184, 32, 32, 32, SHAPE_DPAD, 11, 12, FONT_BIG, "", DIR_LEFT},
    /* 14 D-pad rt  */ {216, 32, 32, 32, SHAPE_DPAD, 11, 12, FONT_BIG, "", DIR_RIGHT},
    /* 15 C-stk up  */ {0, 64, 32, 32, SHAPE_CSTICK, 13, 12, FONT_BIG, "", DIR_UP},
    /* 16 C-stk dn  */ {32, 64, 32, 32, SHAPE_CSTICK, 13, 12, FONT_BIG, "", DIR_DOWN},
    /* 17 C-stk lt  */ {64, 64, 32, 32, SHAPE_CSTICK, 13, 12, FONT_BIG, "", DIR_LEFT},
    /* 18 C-stk rt  */ {96, 64, 32, 32, SHAPE_CSTICK, 13, 12, FONT_BIG, "", DIR_RIGHT},
    /* 19 touch L2  */ {160, 64, 32, 32, SHAPE_TOUCH, 11, 2, FONT_BIG, "L2", DIR_NONE},
    /* 20 touch R2  */ {192, 64, 32, 32, SHAPE_TOUCH, 11, 2, FONT_BIG, "R2", DIR_NONE},
};

/* ---- the generator ----------------------------------------------------------------------------- */

#define C_OUTLINE 1

static unsigned char s_atlas[PROMPT_ATLAS_W * PROMPT_ATLAS_H];
static int s_atlas_ready;
static PortPromptRect s_rects[PROMPT_CELL_COUNT];

/* Inside the rectangle x0..x1, y0..y1 (inclusive) whose top corners have radius rt and bottom
 * corners rb. Pixel centres and edges in doubled coordinates, so the test is exact integer math. */
static int rr_inside(int px, int py, int x0, int y0, int x1, int y1, int rt, int rb)
{
    int X = 2 * px + 1, Y = 2 * py + 1;
    int L = 2 * x0, R = 2 * (x1 + 1), T = 2 * y0, B = 2 * (y1 + 1);
    int r, cx, cy, dx, dy;
    if (X < L || X > R || Y < T || Y > B)
        return 0;
    if (Y < T + 2 * rt) {
        r = rt;
        cy = T + 2 * rt;
    } else if (Y > B - 2 * rb) {
        r = rb;
        cy = B - 2 * rb;
    } else {
        return 1;
    }
    if (X < L + 2 * r)
        cx = L + 2 * r;
    else if (X > R - 2 * r)
        cx = R - 2 * r;
    else
        return 1;
    dx = X - cx;
    dy = Y - cy;
    return dx * dx + dy * dy <= 4 * r * r;
}

/* Squared distance, in doubled coordinates, from the pixel centre to the centre of a w x h cell. */
static int d2_centre(int px, int py, int w, int h)
{
    int dx = 2 * px + 1 - w, dy = 2 * py + 1 - h;
    return dx * dx + dy * dy;
}

/* The pixel in the frame of an arrow pointing up: u across, v from the tip side (32x32 cells). */
static void dir_frame(int dir, int px, int py, int *u, int *v)
{
    switch (dir) {
    case DIR_DOWN: *u = px; *v = 31 - py; break;
    case DIR_LEFT: *u = py; *v = px; break;
    case DIR_RIGHT: *u = py; *v = 31 - px; break;
    default: *u = px; *v = py; break;
    }
}

/* The shape's colour at (px, py) of a cell, 0 where it is transparent. */
static int shape_pixel(const PromptCellSpec *c, int px, int py)
{
    int w = c->w, h = c->h, u, v, d2;
    switch (c->shape) {
    case SHAPE_ROUND:
        d2 = d2_centre(px, py, w, h);
        if (d2 <= 26 * 26)
            return c->face;
        return d2 <= 30 * 30 ? C_OUTLINE : 0;
    case SHAPE_TAB:
        if (rr_inside(px, py, 2, 6, 29, 25, 7, 1))
            return c->face;
        return rr_inside(px, py, 0, 4, 31, 27, 9, 3) ? C_OUTLINE : 0;
    case SHAPE_ZTAB:
        if (rr_inside(px, py, 2, 6, 29, 25, 1, 7))
            return c->face;
        return rr_inside(px, py, 0, 4, 31, 27, 3, 9) ? C_OUTLINE : 0;
    case SHAPE_PILL:
        if (rr_inside(px, py, 2, 8, w - 3, 23, 7, 7))
            return c->face;
        return rr_inside(px, py, 0, 6, w - 1, 25, 9, 9) ? C_OUTLINE : 0;
    case SHAPE_DPAD:
        if (rr_inside(px, py, 12, 2, 19, 29, 1, 1) || rr_inside(px, py, 2, 12, 29, 19, 1, 1)) {
            dir_frame(c->dir, px, py, &u, &v);
            return v <= 9 ? c->ink : c->face;
        }
        return (rr_inside(px, py, 10, 0, 21, 31, 2, 2) || rr_inside(px, py, 0, 10, 31, 21, 2, 2)) ? C_OUTLINE : 0;
    case SHAPE_CSTICK:
        d2 = d2_centre(px, py, w, h);
        if (d2 <= 10 * 10)
            return c->face;
        if (d2 <= 14 * 14)
            return C_OUTLINE;
        dir_frame(c->dir, px, py, &u, &v);
        if (v >= 2 && v <= 9 && u >= 16 - (v - 1) && u <= 15 + (v - 1))
            return c->ink;
        return (d2 > 26 * 26 && d2 <= 30 * 30) ? c->face : 0;
    case SHAPE_TOUCH:
        if (rr_inside(px, py, 2, 4, 29, 27, 3, 3))
            return c->face;
        return rr_inside(px, py, 0, 2, 31, 29, 5, 5) ? 14 : 0;
    }
    return 0;
}

static const PromptFontGlyph *font_glyph(int font, char ch)
{
    const PromptFontGlyph *t = font == FONT_SMALL ? k_font_small : k_font_big;
    int i, n = font == FONT_SMALL ? (int)(sizeof k_font_small / sizeof k_font_small[0])
                                  : (int)(sizeof k_font_big / sizeof k_font_big[0]);
    for (i = 0; i < n; i++)
        if (t[i].ch == ch)
            return &t[i];
    return NULL;
}

/* The label, each font pixel drawn 2x2, characters 2 pixels apart, centred on even coordinates. */
static void draw_label(const PromptCellSpec *c, unsigned char *cell_origin)
{
    int gw = c->font == FONT_SMALL ? 3 : 5, gh = c->font == FONT_SMALL ? 5 : 7;
    int n = (int)strlen(c->label), lw, x0, y0, i, r, b;
    if (n == 0)
        return;
    lw = n * gw * 2 + (n - 1) * 2;
    x0 = ((c->w - lw) / 2) & ~1;
    y0 = ((c->h - gh * 2) / 2) & ~1;
    for (i = 0; i < n; i++) {
        const PromptFontGlyph *g = font_glyph(c->font, c->label[i]);
        int gx = x0 + i * (gw * 2 + 2);
        if (!g)
            continue;
        for (r = 0; r < gh; r++)
            for (b = 0; b < gw; b++)
                if (g->rows[r] & (1 << (gw - 1 - b))) {
                    unsigned char *p = cell_origin + (y0 + 2 * r) * PROMPT_ATLAS_W + gx + 2 * b;
                    p[0] = p[1] = p[PROMPT_ATLAS_W] = p[PROMPT_ATLAS_W + 1] = c->ink;
                }
    }
}

static void build_atlas(void)
{
    int i, px, py;
    memset(s_atlas, 0, sizeof s_atlas);
    for (i = 0; i < PROMPT_CELL_COUNT; i++) {
        const PromptCellSpec *c = &k_cells[i];
        unsigned char *origin = s_atlas + c->y * PROMPT_ATLAS_W + c->x;
        for (py = 0; py < c->h; py++)
            for (px = 0; px < c->w; px++)
                origin[py * PROMPT_ATLAS_W + px] = (unsigned char)shape_pixel(c, px, py);
        draw_label(c, origin);
        s_rects[i].x = c->x;
        s_rects[i].y = c->y;
        s_rects[i].w = c->w;
        s_rects[i].h = c->h;
    }
    s_atlas_ready = 1;
}

const unsigned char *PortPrompt_AtlasPixels(void)
{
    if (!s_atlas_ready)
        build_atlas();
    return s_atlas;
}

const unsigned *PortPrompt_Palette(void)
{
    return k_palette;
}

const PortPromptRect *PortPrompt_CellRect(int cell)
{
    if (!s_atlas_ready)
        build_atlas();
    if (cell < 0 || cell >= PROMPT_CELL_COUNT)
        cell = PROMPT_CELL_NONE;
    return &s_rects[cell];
}

/* ---- decoding and selection ------------------------------------------------------------------- */

/* F6 d, d = 0x10..0x1A ('0'..':'): the PSX bit of each digit (docs/button-prompts.md). */
static const unsigned k_f6_digit_bit[11] = {
    0x0020, /* 0 Circle */
    0x0004, /* 1 L1 */
    0x0001, /* 2 L2 */
    0x0008, /* 3 R1 */
    0x0002, /* 4 R2 */
    0x0800, /* 5 START */
    0x0100, /* 6 SELECT */
    0x1000, /* 7 UP */
    0x4000, /* 8 DOWN */
    0x8000, /* 9 LEFT */
    0x2000, /* : RIGHT */
};

int PortPrompt_Decode(const unsigned char *p, unsigned *psxBit)
{
    unsigned bit;
    int used = 1;
    switch (p[0]) {
    case 0xF6:
        if (p[1] >= 0x10 && p[1] <= 0x1A) {
            bit = k_f6_digit_bit[p[1] - 0x10];
            used = 2;
        } else {
            bit = 0x0020; /* a stray F6: Circle, as the PC drew it */
        }
        break;
    case 0xF7: bit = 0x0010; break; /* Triangle */
    case 0xF8: bit = 0x0080; break; /* Square */
    case 0xF9: bit = 0x0040; break; /* Cross */
    default: return 0;
    }
    if (psxBit)
        *psxBit = bit;
    return used;
}

int PortPrompt_CellForBit(unsigned psxBit, int *action, int *control)
{
    int act = plat_input_action_for_bit(psxBit);
    int ctl = act >= 0 ? plat_input_control_for_action(act) : PLAT_CTL_NONE;
    int cell;
    if (action)
        *action = act;
    if (control)
        *control = ctl;
    if (ctl > PLAT_CTL_NONE && ctl < PLAT_CTL_COUNT)
        cell = ctl;
    else if (act == PLAT_ACT_CAMERA)
        cell = PROMPT_CELL_TOUCH_L2;
    else if (act == PLAT_ACT_TARGET)
        cell = PROMPT_CELL_TOUCH_R2;
    else
        cell = PROMPT_CELL_NONE;
    return cell;
}

/* ---- -DPROMPT_TRACE ---------------------------------------------------------------------------- */

#ifdef PROMPT_TRACE
typedef struct TraceRef {
    unsigned code, psx;
    int act, ctl, x, y, scale;
} TraceRef;
#define TRACE_MAX 64
static TraceRef s_cur[TRACE_MAX], s_prev[TRACE_MAX];
static int s_ncur, s_nprev;

static int trace_find(const TraceRef *set, int n, const TraceRef *r)
{
    int i;
    for (i = 0; i < n; i++)
        if (set[i].code == r->code && set[i].psx == r->psx && set[i].act == r->act && set[i].ctl == r->ctl &&
            set[i].x == r->x && set[i].y == r->y && set[i].scale == r->scale)
            return 1;
    return 0;
}

void PortPrompt_TraceTick(void)
{
    int i;
    for (i = 0; i < s_nprev; i++)
        if (!trace_find(s_cur, s_ncur, &s_prev[i]))
            plat_log("prompt: gone ctl %d x %d y %d s %d", s_prev[i].ctl, s_prev[i].x, s_prev[i].y, s_prev[i].scale);
    memcpy(s_prev, s_cur, sizeof(TraceRef) * (unsigned)s_ncur);
    s_nprev = s_ncur;
    s_ncur = 0;
}

void PortPrompt_TraceRef(unsigned code, unsigned psxBit, int action, int control, int x, int y, int scale)
{
    TraceRef r;
    r.code = code;
    r.psx = psxBit;
    r.act = action;
    r.ctl = control;
    r.x = x;
    r.y = y;
    r.scale = scale;
    if (trace_find(s_cur, s_ncur, &r))
        return;
    if (!trace_find(s_prev, s_nprev, &r))
        plat_log("prompt: code %02x psx %04x act %d ctl %d x %d y %d s %d", code, psxBit, action, control, x, y, scale);
    if (s_ncur < TRACE_MAX)
        s_cur[s_ncur++] = r;
}

void PortPrompt_TraceAtlas(int fallback)
{
    static int dumped;
    static unsigned char row[PROMPT_ATLAS_W * 4];
    const unsigned char *px = PortPrompt_AtlasPixels();
    char path[160];
    FILE *f;
    int x, y;
    if (dumped)
        return;
    dumped = 1;
    snprintf(path, sizeof path, "%stexdump", plat_root_dir());
    mkdir(path, 0777);
    snprintf(path, sizeof path, "%stexdump/prompt_atlas.rgba", plat_root_dir());
    f = fopen(path, "wb");
    if (f) {
        for (y = 0; y < PROMPT_ATLAS_H; y++) {
            for (x = 0; x < PROMPT_ATLAS_W; x++) {
                unsigned argb = k_palette[px[y * PROMPT_ATLAS_W + x] & 15];
                row[x * 4 + 0] = (unsigned char)(argb >> 16);
                row[x * 4 + 1] = (unsigned char)(argb >> 8);
                row[x * 4 + 2] = (unsigned char)argb;
                row[x * 4 + 3] = (unsigned char)(argb >> 24);
            }
            fwrite(row, 1, sizeof row, f);
        }
        fclose(f);
    }
    plat_log("prompt: atlas %dx%d cells %d new3ds %d fallback %d dump %s", PROMPT_ATLAS_W, PROMPT_ATLAS_H,
             PROMPT_CELL_COUNT, plat_input_is_new3ds(), fallback, f ? "texdump/prompt_atlas.rgba" : "failed");
}
#else
void PortPrompt_TraceTick(void) {}
void PortPrompt_TraceRef(unsigned code, unsigned psxBit, int action, int control, int x, int y, int scale)
{
    (void)code; (void)psxBit; (void)action; (void)control; (void)x; (void)y; (void)scale;
}
void PortPrompt_TraceAtlas(int fallback) { (void)fallback; }
#endif
