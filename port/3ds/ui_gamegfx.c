/* Game graphics for the bottom-screen UI (area: ui). See ui_gamegfx.h.
 *
 * Source formats (verified against menu_us.lgp of the Steam Edition):
 *   LGP     "\0\0" + 10-byte creator, u32 count at 12, then count x 27-byte entries {char name[20]; u32 offset;
 *           u8 type; u16 conflict}; at offset: char name[20], u32 size, data.
 *   .tex    0xEC-byte header (u32 at 0x3C width, 0x40 height, 0x4C has-palette, 0x58 palette entries), then the
 *           palette as 256 B,G,R,A entries, then one 8-bit index per pixel. usfont_l.tex and btl_win_l.tex are
 *           256x256 with palette entries grouped in 32s: the text colour c (0..7) uses entries 32c+0..3 for the
 *           glyph pixel values 0 (clear), 1 (shadow), 2 (edge), 3 (ink). The window atlas uses 16-entry rows.
 *   glyphs  12x12 cells, 21 per row; the glyph of FF7 code k (ASCII - 0x20) is at (k % 21 * 12, k / 21 * 12)
 *           (Menu_DrawFontGlyph1x, menu_text_primitives.cpp:2174). The pen moves by (m >> 5) before the glyph and
 *           (m & 31) after it, m = g_pTextSpacing[k] (the same function; the field and battle path, scale 1).
 *   hand    btl_win_l.tex palette row 1, 24x13 at (224, 8) (Battle_DrawMenuCursorAndDimOverlay1x,
 *           battle_window_panels.cpp:1040-1050: u 0.875, v 0.03125, 0.09375 x 0.05078125 of 256).
 * Only the first 64 rows of the font (codes 0..125, all of printable ASCII) are kept, one 256x64 RGBA8 texture per
 * text colour used (64 KB each, built on first use), plus a 32x16 texture for the hand. */
#include <3ds.h>
#include <citro2d.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include "platform.h"
#include "ui_state.h"
#include "ui_gamegfx.h"

#define TEX_BYTES 66796
#define TEX_HDR 0xEC
#define FONT_ROWS 64 /* kept rows of the 256x256 atlas */
#define CELL 12
#define NCOL 8
#define RETRY_FRAMES 240 /* between load attempts while the data is not there */
#define MAX_TRIES 6

static struct {
    int state; /* 0 not tried, 1 up, -1 gave up */
    int tries, wait;
    unsigned char *font; /* the raw 256x256 index plane (first FONT_ROWS rows) */
    unsigned char pal[1024];
    C3D_Tex ftex[NCOL];
    int fup[NCOL];
    Tex3DS_SubTexture sub[NCOL][96];
    C2D_Image img[NCOL][96];
    C3D_Tex htex;
    int hup;
    Tex3DS_SubTexture hsub;
    C2D_Image himg;
    int advance[96];
    int loadedBytes;
} g;

unsigned gg_morton8(unsigned x, unsigned y)
{
    return (x & 1) | ((y & 1) << 1) | ((x & 2) << 1) | ((y & 2) << 2) | ((x & 4) << 2) | ((y & 4) << 3);
}

unsigned gg_bgra_to_rgba8(const unsigned char *p)
{
    unsigned a = p[3] ? 255 : 0; /* the palette alpha is 254 for ink, 0 for clear */
    return ((unsigned)p[2] << 24) | ((unsigned)p[1] << 16) | ((unsigned)p[0] << 8) | a;
}

static unsigned rd32(const unsigned char *p) { return p[0] | (p[1] << 8) | (p[2] << 16) | ((unsigned)p[3] << 24); }

/* Reads the .tex named name out of the LGP at path into buf (TEX_BYTES). 0 on success. */
static int lgp_read(const char *path, const char *name, unsigned char *buf)
{
    FILE *f = fopen(path, "rb");
    unsigned char hdr[16];
    unsigned n, i;
    int rc = -1;
    if (!f) return -1;
    if (fread(hdr, 1, 16, f) != 16) goto out;
    n = rd32(hdr + 12);
    if (n == 0 || n > 512) goto out;
    for (i = 0; i < n; i++) {
        unsigned char e[27], h[24];
        if (fseek(f, 16 + (long)i * 27, SEEK_SET) || fread(e, 1, 27, f) != 27) goto out;
        if (strncasecmp((const char *)e, name, 20) != 0) continue;
        if (fseek(f, (long)rd32(e + 20), SEEK_SET) || fread(h, 1, 24, f) != 24) goto out;
        if (rd32(h + 20) != TEX_BYTES) goto out;
        if (fread(buf, 1, TEX_BYTES, f) != TEX_BYTES) goto out;
        if (rd32(buf + 0x3C) != 256 || rd32(buf + 0x40) != 256 || rd32(buf + 0x58) != 256) goto out;
        rc = 0;
        break;
    }
out:
    fclose(f);
    return rc;
}

/* Writes the swizzled RGBA8 texels of a w x h crop (w, h multiples of 8) of the index plane px (256 wide, at column x0
 * row y0) with the palette entries pal[base..]. Rows run top-first, both between the 8x8 tiles and inside them; the
 * sub-textures below use v = 1 at the top row. (Checked on Azahar with all four flip combinations drawn side by side:
 * only this one reads upright.) */
static void swizzle(unsigned *dst, int w, int h, const unsigned char *px, int x0, int y0, const unsigned char *pal, int base)
{
    int x, y;
    memset(dst, 0, (size_t)w * h * 4);
    for (y = 0; y < h; y++) {
        for (x = 0; x < w; x++) {
            unsigned v = px[(y0 + y) * 256 + x0 + x];
            unsigned tile = (unsigned)((y >> 3) * (w >> 3) + (x >> 3));
            dst[tile * 64 + gg_morton8(x & 7, y & 7)] = gg_bgra_to_rgba8(pal + (base + (int)(v & 0xF)) * 4);
        }
    }
}

static int make_tex(C3D_Tex *t, int w, int h)
{
    if (!C3D_TexInit(t, (u16)w, (u16)h, GPU_RGBA8)) return -1;
    C3D_TexSetFilter(t, GPU_NEAREST, GPU_NEAREST);
    C3D_TexSetWrap(t, GPU_CLAMP_TO_EDGE, GPU_CLAMP_TO_EDGE);
    return 0;
}

static void build_colour(int c)
{
    int k;
    if (g.fup[c]) return;
    if (make_tex(&g.ftex[c], 256, FONT_ROWS)) { g.fup[c] = -1; return; }
    swizzle((unsigned *)g.ftex[c].data, 256, FONT_ROWS, g.font, 0, 0, g.pal, 32 * c);
    C3D_TexFlush(&g.ftex[c]);
    for (k = 0; k < 96; k++) {
        int ax = k % 21 * CELL, ay = k / 21 * CELL;
        Tex3DS_SubTexture *s = &g.sub[c][k];
        s->width = CELL; s->height = CELL;
        s->left = ax / 256.0f; s->right = (ax + CELL) / 256.0f;
        s->top = 1.0f - ay / (float)FONT_ROWS; s->bottom = 1.0f - (ay + CELL) / (float)FONT_ROWS;
        g.img[c][k].tex = &g.ftex[c];
        g.img[c][k].subtex = s;
    }
    g.fup[c] = 1;
    g.loadedBytes += 256 * FONT_ROWS * 4;
}

static int try_load(void)
{
    unsigned char *buf;
    char path[256], mapped[256];
    int k, ok = 0;
    const unsigned char *sp = ui_text_spacing();
    if (!sp) return 0; /* kernel/window.bin not parsed yet: retry later, without counting a try */
    buf = (unsigned char *)malloc(TEX_BYTES);
    if (!buf) return -1;
    snprintf(path, sizeof path, "%sdata/menu/menu_us.lgp", plat_root_dir());
    plat_map_path(path, mapped, sizeof mapped);
    memcpy(path, mapped, sizeof path);
    if (lgp_read(path, "usfont_l.tex", buf)) { plat_log("ui: game font not loaded (%s: usfont_l.tex)", path); free(buf); return -1; }
    g.font = (unsigned char *)malloc(256 * FONT_ROWS);
    if (!g.font) { free(buf); return -1; }
    memcpy(g.font, buf + TEX_HDR + 1024, 256 * FONT_ROWS);
    memcpy(g.pal, buf + TEX_HDR, 1024);
    for (k = 0; k < 96; k++) g.advance[k] = (sp[k] >> 5) + (sp[k] & 31);
    /* the hand: btl_win_l.tex, palette row 1 (entries 16..31) */
    if (!lgp_read(path, "btl_win_l.tex", buf) && !make_tex(&g.htex, 32, 16)) {
        swizzle((unsigned *)g.htex.data, 32, 16, buf + TEX_HDR + 1024, 224, 8, buf + TEX_HDR, 16);
        C3D_TexFlush(&g.htex);
        g.hsub.width = 24; g.hsub.height = 13;
        g.hsub.left = 0; g.hsub.right = 24 / 32.0f; g.hsub.top = 1.0f; g.hsub.bottom = 1.0f - 13 / 16.0f;
        g.himg.tex = &g.htex; g.himg.subtex = &g.hsub;
        g.hup = 1; ok = 1;
        g.loadedBytes += 32 * 16 * 4;
    }
    free(buf);
    build_colour(GG_WHITE);
    plat_log("ui: game graphics loaded from %s: usfont_l.tex (metrics from g_pTextSpacing, advance of 'A' %d), hand %s, %d bytes of textures",
             path, g.advance['A' - 0x20], ok ? "yes" : "no", g.loadedBytes);
    return g.fup[GG_WHITE] == 1 ? 1 : -1;
}

int gg_ready(void)
{
    int r;
    if (g.state) return g.state > 0;
    if (g.wait > 0) { g.wait--; return 0; }
    r = try_load();
    if (r > 0) { g.state = 1; return 1; }
    if (r < 0 && ++g.tries >= MAX_TRIES) { g.state = -1; plat_log("ui: game graphics given up after %d tries; system font stays", g.tries); }
    g.wait = RETRY_FRAMES;
    return 0;
}

void gg_shutdown(void)
{
    int c;
    for (c = 0; c < NCOL; c++)
        if (g.fup[c] > 0) C3D_TexDelete(&g.ftex[c]);
    if (g.hup) C3D_TexDelete(&g.htex);
    free(g.font);
    memset(&g, 0, sizeof g);
}

static int code_of(unsigned char ch) { return ch >= 0x20 && ch < 0x7F ? ch - 0x20 : 0; }

int gg_text_width(const char *s)
{
    int w = 0;
    if (g.state <= 0) return 0;
    for (; *s; s++) w += g.advance[code_of((unsigned char)*s)];
    return w;
}

int gg_text(const char *s, float x, float y, int colour, int align, float maxw)
{
    int w, k;
    float sx = 1.0f, pen;
    const unsigned char *sp = ui_text_spacing();
    if (g.state <= 0 || !s[0] || !sp) return 0;
    if (colour < 0 || colour >= NCOL) colour = GG_WHITE;
    build_colour(colour);
    if (g.fup[colour] != 1) colour = GG_WHITE;
    w = gg_text_width(s);
    if (maxw > 0 && w > maxw) sx = maxw / w;
    if (align == GG_AL_C) x -= w * sx / 2; else if (align == GG_AL_R) x -= w * sx;
    pen = (float)(int)(x + 0.5f); /* whole pixels only: a half-pixel offset resamples the glyph */
    y = (float)(int)(y + 0.5f);
    for (; *s; s++) {
        k = code_of((unsigned char)*s);
        if (k) C2D_DrawImageAt(g.img[colour][k], (float)(int)(pen + (sp[k] >> 5) * sx + 0.5f), y, 0, NULL, sx, 1.0f);
        pen += g.advance[k] * sx;
    }
    return (int)(w * sx);
}

void gg_hand(float x, float y, float scale)
{
    if (g.state <= 0 || !g.hup) return;
    C2D_DrawImageAt(g.himg, (float)(int)(x + 0.5f), (float)(int)(y + 0.5f), 0, NULL, scale, scale);
}
