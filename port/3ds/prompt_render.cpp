/* Native 3DS button glyphs: the atlas texture, its render object and the quads the message window
 * renderers append (area: prompts). C++ because the render object and texture header types live in
 * the decomp's C++ headers. See prompt_glyphs.h and docs/button-prompts.md.
 *
 * The atlas goes through the game's own texture path: an in-memory FF7 texture header (8-bit
 * paletted, one 16-colour palette, index 0 transparent, shaped like the header the TIM converter
 * builds for a 4-bit TIM with one CLUT) handed to Gfx_CreateRenderObject as a caller-owned texture
 * (PfileLoadOptions.texture), so the render object never frees it. The quads are batched like the
 * PC's window icons and emitted by Menu_FlushUiBatches. */
#include <string.h>
#include "lib/codegen.h"
#include "lib/pfile.h"
#include "lib/types/graphics.h"
#include "lib/enums/graphics.h"
#include "lib/api/graphics.h"
#include "lib/api/file.h"
#include "platform.h"
#include "prompt_glyphs.h"
#include "prompt_input.h"

static GfxTexHeader s_header;       /* the generated atlas (caller-owned texture) */
static GfxTexHeader *s_patched;     /* fallback: a private copy of btl_win_a_h with the atlas in it */
static GfxRenderObject *s_obj;      /* the prompt batch */
static int s_tex_h = PROMPT_ATLAS_H; /* height of the texture the cells are sampled from */
static int s_tex_y;                 /* row of the atlas inside that texture */
static int s_fallback;

/* What Pfile_BuildTextureFromTimRect fills for a 4-bit TIM with one CLUT and a transparent black. */
static GfxTexHeader *atlas_header(void)
{
    static unsigned palette[PROMPT_PALETTE_SIZE];
    if (s_header.version == 1)
        return &s_header;
    memcpy(palette, PortPrompt_Palette(), sizeof palette);
    memset(&s_header, 0, sizeof s_header);
    s_header.version = 1;
    s_header.colorKey = 1;
    s_header.minColorBits = 4;
    s_header.maxColorBits = 8;
    s_header.minAlphaBits = 0;
    s_header.maxAlphaBits = 8;
    s_header.minBitsPerPixel = 8;
    s_header.maxBitsPerPixel = 0x20;
    s_header.paletteCount = 1;
    s_header.entriesPerPalette = PROMPT_PALETTE_SIZE;
    s_header.bitsPerPixel = 4;
    s_header.format.width = PROMPT_ATLAS_W;
    s_header.format.height = PROMPT_ATLAS_H;
    s_header.format.palettized = 1;
    s_header.format.indexBits = 8;
    s_header.format.paletteEntryCount = PROMPT_PALETTE_SIZE;
    s_header.format.entriesPerPalette = PROMPT_PALETTE_SIZE;
    s_header.format.paletteEntries = (int *)palette;
    s_header.format.bitsPerPixel = 8;
    s_header.format.bytesPerPixel = 1;
    s_header.alphaValue = 0xFF;
    s_header.blendMode = BLEND_NONE;
    s_header.row = 0;
    s_header.pixelBuffer = (int)PortPrompt_AtlasPixels();
    return &s_header;
}

/* Fallback when the generated header is refused: load btl_win_a_h.tex (the PC window atlas, whose
 * row 128 holds the B1..B10 and arrow key caps) into a private copy, overwrite its bottom half with
 * the same atlas and its palette 0 with the same colours, and use that. */
static GfxTexHeader *patched_header(PfileLoadOptions *cfg)
{
    char saved[200];
    GfxTexHeader *t;
    const unsigned char *atlas;
    int y;
    if (s_patched)
        return s_patched;
    if (cfg->directory)
        PushFileContextDirectory(&cfg->file, cfg->directory, saved);
    t = (GfxTexHeader *)Gfx_LoadTexFile((int)&cfg->file, "btl_win_a_h.tex");
    if (cfg->directory)
        PushFileContextDirectory(&cfg->file, saved, 0);
    if (!t)
        return 0;
    if (!t->format.palettized || t->format.bytesPerPixel != 1 || t->format.width != PROMPT_ATLAS_W ||
        t->format.height < 2 * PROMPT_ATLAS_H || t->format.paletteEntryCount < PROMPT_PALETTE_SIZE) {
        plat_log("prompt: btl_win_a_h.tex is %dx%d (%d bpp), not patchable", t->format.width, t->format.height,
                 t->format.bitsPerPixel);
        return 0;
    }
    memcpy(t->format.paletteEntries, PortPrompt_Palette(), PROMPT_PALETTE_SIZE * 4);
    atlas = PortPrompt_AtlasPixels();
    for (y = 0; y < PROMPT_ATLAS_H; y++)
        memcpy((unsigned char *)t->pixelBuffer + (t->format.height - PROMPT_ATLAS_H + y) * t->format.width,
               atlas + y * PROMPT_ATLAS_W, PROMPT_ATLAS_W);
    t->colorKey = 1;
    if (t->paletteMode == 1 && t->colorLookupBytes)
        t->colorLookupBytes[0] = 1;
    t->row = 0;
    s_patched = t;
    return t;
}

void PortPrompt_CreateRenderObjects(const struct PfileLoadOptions *windowLoadConfig, void *renderObjectBank)
{
    PfileLoadOptions cfg;
    PortPrompt_DestroyRenderObjects();
    if (!windowLoadConfig || !renderObjectBank)
        return;
    /* The window objects' options (flags 0x10, extraFlags 1, renderFlags 0x20) with blend 4, as
     * g_MenuWinABlend4GraphicsObject; no directory, since nothing is read from the archive. */
    cfg = *windowLoadConfig;
    Pfile_SetLoadOptionsBlendMode(BLEND_NONE, &cfg);
    cfg.directory = 0;
    cfg.texHeader = atlas_header();
#ifndef PROMPT_FORCE_FALLBACK
    s_obj = (GfxRenderObject *)Gfx_CreateRenderObject(1, GFX_DRAW_TEXTURED_QUAD_2D, &cfg, 0, renderObjectBank);
#endif
    if (s_obj) {
        s_fallback = 0;
        s_tex_h = PROMPT_ATLAS_H;
        s_tex_y = 0;
    } else {
        PfileLoadOptions fb = *windowLoadConfig;
        GfxTexHeader *t = patched_header(&fb);
        if (t) {
            cfg.texHeader = t;
            s_obj = (GfxRenderObject *)Gfx_CreateRenderObject(1, GFX_DRAW_TEXTURED_QUAD_2D, &cfg, 0, renderObjectBank);
        }
        if (s_obj) {
            s_fallback = 1;
            s_tex_h = t->format.height;
            s_tex_y = t->format.height - PROMPT_ATLAS_H;
            plat_log("prompt: atlas texture refused, drawing from a patched btl_win_a_h");
        } else {
            /* PORT-STUB(prompts): with neither texture the button references draw as gaps. */
            plat_log("prompt: no prompt atlas: button references in text will be blank");
        }
    }
    PortPrompt_TraceAtlas(s_fallback);
}

void PortPrompt_DestroyRenderObjects(void)
{
    DestroyRenderObjectAndClear(&s_obj);
}

void PortPrompt_ClearRenderObjects(void)
{
    s_obj = 0;
}

void *PortPrompt_Batch(void)
{
    return s_obj;
}

/* One quad of `cell` with its top left at (x, y), w x h pixels, at depth z: the vertex layout and
 * state of the PC's window icons (Menu_DrawMessageText2x), palette 0. */
static void emit_quad(int cell, float x, float y, float w, float h, float z)
{
    const PortPromptRect *c = PortPrompt_CellRect(cell);
    GfxTlVertex *v;
    float u0, v0, u1, v1;
    int i;
    if (!s_obj || !AcquireBatchNode(1, s_obj))
        return;
    u0 = c->x / (float)PROMPT_ATLAS_W;
    u1 = (c->x + c->w) / (float)PROMPT_ATLAS_W;
    v0 = (c->y + s_tex_y) / (float)s_tex_h;
    v1 = (c->y + c->h + s_tex_y) / (float)s_tex_h;
    v = s_obj->vertices;
    for (i = 0; i < 4; i++) {
        v[i].x = (i & 2) ? x + w : x;
        v[i].y = (i & 1) ? y + h : y;
        v[i].z = z;
        v[i].rhwBits = FLOAT_ONE_BITS;
        v[i].color = 0xffffffff;
        v[i].specular = 0xff000000;
        v[i].u = (i & 2) ? u1 : u0;
        v[i].v = (i & 1) ? v1 : v0;
    }
    *(unsigned char *)s_obj->colorIndex = 0;
    s_obj->paletteIndex = 0;
}

int PortPrompt_Draw2x(unsigned code, unsigned psxBit, int penX, int penY, float z)
{
    int act, ctl, cell = PortPrompt_CellForBit(psxBit, &act, &ctl);
    const PortPromptRect *c = PortPrompt_CellRect(cell);
    emit_quad(cell, (float)penX, (float)penY - 4.0f, c->w, c->h, z);
    PortPrompt_TraceRef(code, psxBit, act, ctl, penX, penY - 4, 2);
    return c->w;
}

int PortPrompt_Draw1x(unsigned code, unsigned psxBit, int penX, int penY, float z)
{
    int act, ctl, cell = PortPrompt_CellForBit(psxBit, &act, &ctl);
    const PortPromptRect *c = PortPrompt_CellRect(cell);
    emit_quad(cell, (float)penX, (float)penY - 2.0f, c->w / 2, c->h / 2, z);
    PortPrompt_TraceRef(code, psxBit, act, ctl, penX, penY - 2, 1);
    return c->w / 2;
}
