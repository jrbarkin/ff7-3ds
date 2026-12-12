/* Citro3D back end of the graphics port. Owned by the gfx area.
 *
 * The engine's Direct3D 5 batches arrive as 32-byte vertices in the game's 640x480 screen space (TL
 * vertices) or in model space (LVERTEX, transformed on the CPU by gfx_com.cpp). Both reach gfxn_draw as
 * screen-space vertices; this file turns them into (x*w, y*w, z*w, w) clip-space attributes for
 * port/shaders/gfx.v.pica, which only applies the projection that fits 640x480 into the centred 320x240
 * area of the 400x240 top screen (drawn at 640x480 and filtered down at present, see GFX_SUPERSAMPLE). Nothing here has run on hardware or Azahar yet: see PORT-STUB notes. */
#include <3ds.h>
#include <citro3d.h>
#include <malloc.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "gfx_native.h"
#include "tex_tile.h"
#include "platform.h"
#include "gpu_guard.h" /* blocking GPU calls report themselves at shutdown */
#include "gfx_shbin.h"

/* D3D5 enum values (game/include/lib/enums/graphics.h), restated so this file stays free of decomp headers. */
enum { D3DCMP_NEVER = 1, D3DCMP_LESS, D3DCMP_EQUAL, D3DCMP_LESSEQUAL, D3DCMP_GREATER, D3DCMP_NOTEQUAL, D3DCMP_GREATEREQUAL, D3DCMP_ALWAYS };
enum { D3DPT_POINTLIST = 1, D3DPT_LINELIST, D3DPT_LINESTRIP, D3DPT_TRIANGLELIST, D3DPT_TRIANGLESTRIP, D3DPT_TRIANGLEFAN };
enum { D3DTBLEND_DECAL = 1, D3DTBLEND_MODULATE = 2, D3DTBLEND_DECALALPHA = 3, D3DTBLEND_MODULATEALPHA = 4, D3DTBLEND_COPY = 7 };
enum { D3DCULL_NONE = 1, D3DCULL_CW = 2, D3DCULL_CCW = 3 };

#define DISPLAY_FLAGS \
    (GX_TRANSFER_FLIP_VERT(0) | GX_TRANSFER_OUT_TILED(0) | GX_TRANSFER_RAW_COPY(0) | \
     GX_TRANSFER_IN_FORMAT(GX_TRANSFER_FMT_RGBA8) | GX_TRANSFER_OUT_FORMAT(GX_TRANSFER_FMT_RGB8) | \
     GX_TRANSFER_SCALING(GX_TRANSFER_SCALE_NO))

/* Supersampling: the game is drawn at its own 640x480 into a VRAM texture and filtered down to the 320x240 area of
 * the top screen by one bilinear quad at present (an exact 2x2 box filter at half scale). Without it every 2D
 * texel is point-sampled at half scale and thin glyph strokes drop out (docs/text-legibility.md).
 * -DGFX_SUPERSAMPLE=0 draws straight to the top screen as before. */
#ifndef GFX_SUPERSAMPLE
#define GFX_SUPERSAMPLE 1
#endif

#define RING_BYTES (1024u * 1024u)
#define MAX_VERTS 65000

struct GfxnTex {
    C3D_Tex tex;
    int w, h, tw, th, fmt;
    float su, sv;
    int curMag, curWrapU, curWrapV; /* cached sampler state */
    C3D_RenderTarget *rt; /* render-to-texture target, created on first use */
    unsigned drew;        /* frame number of the last draw into it as a render target */
};

typedef struct Vtx {
    float x, y, z, w;
    float u, v;
    uint8_t r, g, b, a;
} Vtx;

static struct {
    int ready, gfxUp, inFrame, drew;
    C3D_RenderTarget *target;
    C3D_RenderTarget *bottom;
    GfxnTex *ss;            /* the 640x480 supersampled screen (null: draw to the top screen directly) */
    C3D_RenderTarget *ssRt; /* ... and its render target with a 24-bit depth buffer */
    int resolving;          /* target_state: the present pass onto the top screen */
    DVLB_s *dvlb;
    shaderProgram_s prog;
    int uProj;
    C3D_Mtx proj;
    uint8_t *ring[2];
    unsigned ringUsed, ringIdx;
    GfxnState last;
    int haveLast, envTextured, envBlend;
    unsigned draws, dropped, frameNo;
    int loggedDrop;
    GfxnTex *curTarget; /* render-to-texture target of the current draws; null: the top screen */
    C3D_Mtx projTex;
    GfxnTex **doomed; /* textures freed mid-frame: the queued draws still read them */
    unsigned doomedCount, doomedCap;
    int scissor[5]; /* the clip in effect: on, then x0, y0, x1, y1 in game pixels of the target (see apply_clip) */
} g;

#ifdef GFX_TRACE
/* The field background trace (gfx_native.h): what the field reported and what its marked draws really sent. */
static struct {
    int marking, have[GFXN_BGT_N];
    int v[GFXN_BGT_N][8];
    float x0, y0, x1, y1;
    unsigned draws;
    int clip[4], clipState; /* 0: no marked draw yet, 1: every marked draw had clip (w 0: none), 2: mixed */
} g_bgt;

void gfxn_trace_bg_mark(int on)
{
    g_bgt.marking = on;
#ifdef STEREO_MEASURE
    gfxn_sm_bg(on);
#endif
}

void gfxn_trace_bg_set(int what, const int v[8])
{
    if (what < 0 || what >= GFXN_BGT_N)
        return;
    memcpy(g_bgt.v[what], v, sizeof g_bgt.v[what]);
    g_bgt.have[what] = 1;
}

/* One marked draw: its vertices in game pixels and the rectangle it was clipped to (null: none). */
static void bgt_note_draw(const GfxnVertex *v, int nv, const int *clip)
{
    const int c[4] = {clip ? clip[0] : 0, clip ? clip[1] : 0, clip ? clip[2] : 0, clip ? clip[3] : 0};
    if (g_bgt.clipState == 0) {
        memcpy(g_bgt.clip, c, sizeof c);
        g_bgt.clipState = 1;
    } else if (memcmp(g_bgt.clip, c, sizeof c) != 0) {
        g_bgt.clipState = 2;
    }
    for (int i = 0; i < nv; i++) {
        if (v[i].w <= 0.0f)
            continue;
        const float x = v[i].x / v[i].w, y = v[i].y / v[i].w;
        if (g_bgt.draws == 0 && i == 0) {
            g_bgt.x0 = g_bgt.x1 = x;
            g_bgt.y0 = g_bgt.y1 = y;
        }
        g_bgt.x0 = x < g_bgt.x0 ? x : g_bgt.x0;
        g_bgt.x1 = x > g_bgt.x1 ? x : g_bgt.x1;
        g_bgt.y0 = y < g_bgt.y0 ? y : g_bgt.y0;
        g_bgt.y1 = y > g_bgt.y1 ? y : g_bgt.y1;
    }
    g_bgt.draws++;
}

/* At present: one BGTRACE line for a frame that drew the field background. LOGIC stays (the latest camera update). */
static void bgt_flush(unsigned frame)
{
    if (g_bgt.have[GFXN_BGT_DRAWN]) {
        const int *l = g_bgt.v[GFXN_BGT_LOGIC], *d = g_bgt.v[GFXN_BGT_DRAWN], *e = g_bgt.v[GFXN_BGT_EXPECT];
        const int *vp = g_bgt.v[GFXN_BGT_VP];
        char clip[48];
        if (g_bgt.clipState == 2)
            snprintf(clip, sizeof clip, "mixed");
        else if (g_bgt.clipState == 0 || g_bgt.clip[2] <= 0)
            snprintf(clip, sizeof clip, "none");
        else
            snprintf(clip, sizeof clip, "%d,%d,%d,%d", g_bgt.clip[0], g_bgt.clip[1], g_bgt.clip[2], g_bgt.clip[3]);
        plat_log("BGTRACE f=%u logic=%d,%d,%d,%d,%d,%d,%d,%d drawn=%d,%d,%d,%d,%d,%d,%d,%d expect=%d,%d,%d,%d,%d "
                 "vp=%d,%d,%d,%d out=%d,%d,%d,%d,%u clip=%s",
                 frame, l[0], l[1], l[2], l[3], l[4], l[5], l[6], l[7], d[0], d[1], d[2], d[3], d[4], d[5], d[6], d[7],
                 e[0], e[1], e[2], e[3], e[4], vp[0], vp[1], vp[2], vp[3], (int)floorf(g_bgt.x0), (int)floorf(g_bgt.y0),
                 (int)ceilf(g_bgt.x1), (int)ceilf(g_bgt.y1), g_bgt.draws, clip);
    }
    g_bgt.have[GFXN_BGT_DRAWN] = g_bgt.have[GFXN_BGT_EXPECT] = g_bgt.have[GFXN_BGT_VP] = 0;
    g_bgt.draws = 0;
    g_bgt.clipState = 0;
    g_bgt.marking = 0;
}
#endif

static void free_doomed(void)
{
    for (unsigned i = 0; i < g.doomedCount; i++) {
        if (g.doomed[i]->rt && !plat_shutting_down())
            C3D_RenderTargetDelete(g.doomed[i]->rt);
        C3D_TexDelete(&g.doomed[i]->tex);
        plat_perf_tex_mem(-(int32_t)(g.doomed[i]->tw * g.doomed[i]->th * (g.doomed[i]->fmt == GFXN_TEX_RGBA8 ? 4 : 2)));
        free(g.doomed[i]);
    }
    g.doomedCount = 0;
}

static uint32_t cmp_to_gpu(int c, int invert)
{
    /* D3D depth is 0 = near but the PICA depth buffer used here is 1 - z (bigger = nearer), so the
     * ordering tests swap sides. */
    switch (c) {
    case D3DCMP_NEVER: return GPU_NEVER;
    case D3DCMP_LESS: return invert ? GPU_GREATER : GPU_LESS;
    case D3DCMP_EQUAL: return GPU_EQUAL;
    case D3DCMP_LESSEQUAL: return invert ? GPU_GEQUAL : GPU_LEQUAL;
    case D3DCMP_GREATER: return invert ? GPU_LESS : GPU_GREATER;
    case D3DCMP_NOTEQUAL: return GPU_NOTEQUAL;
    case D3DCMP_GREATEREQUAL: return invert ? GPU_LEQUAL : GPU_GEQUAL;
    default: return GPU_ALWAYS;
    }
}

static GPU_BLENDFACTOR blend_to_gpu(int b)
{
    switch (b) {
    case 1: return GPU_ZERO;
    case 2: return GPU_ONE;
    case 3: return GPU_SRC_COLOR;
    case 4: return GPU_ONE_MINUS_SRC_COLOR;
    case 5: return GPU_SRC_ALPHA;
    case 6: return GPU_ONE_MINUS_SRC_ALPHA;
    case 7: return GPU_DST_ALPHA;
    case 8: return GPU_ONE_MINUS_DST_ALPHA;
    case 9: return GPU_DST_COLOR;
    case 10: return GPU_ONE_MINUS_DST_COLOR;
    case 11: return GPU_SRC_ALPHA_SATURATE;
    case 12: return GPU_SRC_ALPHA; /* BOTHSRCALPHA: dest handled by the caller */
    case 13: return GPU_ONE_MINUS_SRC_ALPHA;
    default: return GPU_ONE;
    }
}

int gfxn_ready(void) { return g.ready; }

int gfxn_init(void)
{
    if (g.ready)
        return 1;
    if (!g.gfxUp) {
        gfxInitDefault();
        g.gfxUp = 1;
    }
    if (!C3D_Init(0x80000)) {
        plat_log("gfx: C3D_Init failed");
        return 0;
    }
    g.target = C3D_RenderTargetCreate(240, 400, GPU_RB_RGBA8, GPU_RB_DEPTH24_STENCIL8);
    if (!g.target) {
        plat_log("gfx: render target allocation failed");
        return 0;
    }
    C3D_RenderTargetSetOutput(g.target, GFX_TOP, GFX_LEFT, DISPLAY_FLAGS);
#if GFX_SUPERSAMPLE
    /* The pillarbox bars are never drawn on again: clear the whole target once. */
    C3D_RenderTargetClear(g.target, C3D_CLEAR_ALL, 0x000000FFu, 0);
    g.ss = (GfxnTex *)calloc(1, sizeof(GfxnTex));
    if (g.ss) {
        GfxnTex *t = g.ss;
        t->w = GFXN_SCREEN_W;
        t->h = GFXN_SCREEN_H;
        t->tw = 1024;
        t->th = 512;
        t->fmt = GFXN_TEX_RGBA8;
        t->su = (float)t->w / (float)t->tw;
        t->sv = (float)t->h / (float)t->th;
        t->curMag = t->curWrapU = t->curWrapV = -1;
        if (C3D_TexInitVRAM(&t->tex, (u16)t->tw, (u16)t->th, GPU_RGBA8))
            g.ssRt = C3D_RenderTargetCreateFromTex(&t->tex, GPU_TEXFACE_2D, 0, GPU_RB_DEPTH24_STENCIL8);
        if (!g.ssRt) {
            plat_log("gfx: 640x480 supersample target failed, drawing at 320x240");
            if (t->tex.data)
                C3D_TexDelete(&t->tex);
            free(g.ss);
            g.ss = NULL;
        }
    }
#endif
    /* Bottom screen: owned by the dual-screen UI (plat_ui_frame), no depth buffer. */
    g.bottom = C3D_RenderTargetCreate(240, 320, GPU_RB_RGBA8, -1);
    if (g.bottom)
        C3D_RenderTargetSetOutput(g.bottom, GFX_BOTTOM, GFX_LEFT, DISPLAY_FLAGS);

    g.dvlb = DVLB_ParseFile((u32 *)gfx_shbin, gfx_shbin_size);
    if (!g.dvlb || R_FAILED(shaderProgramInit(&g.prog)) || R_FAILED(shaderProgramSetVsh(&g.prog, &g.dvlb->DVLE[0]))) {
        plat_log("gfx: shader program failed");
        return 0;
    }
    g.uProj = shaderInstanceGetUniformLocation(g.prog.vertexShader, "projection");

    /* The game's 640x480 screen space (y down) onto the top screen; the viewport below pillarboxes it.
     * Row 2 maps z (0 near .. 1 far, premultiplied by w) to the PICA's -1..0 depth range. */
    Mtx_OrthoTilt(&g.proj, 0.0f, (float)GFXN_SCREEN_W, (float)GFXN_SCREEN_H, 0.0f, 0.0f, 1.0f, true);
    g.proj.r[2] = FVec4_New(0.0f, 0.0f, 1.0f, -1.0f);

    g.ring[0] = (uint8_t *)linearAlloc(RING_BYTES);
    g.ring[1] = (uint8_t *)linearAlloc(RING_BYTES);
    if (!g.ring[0] || !g.ring[1]) {
        plat_log("gfx: vertex ring allocation failed");
        return 0;
    }
    g.ready = 1;
#ifdef STEREO_MEASURE
    sm_init();
#endif
    plat_log("gfx: Citro3D up, top screen 400x240, game area 320x240 centred%s", g.ss ? ", drawn at 640x480 and filtered down" : "");
    return 1;
}

void gfxn_exit(void)
{
    if (g.ready) {
        if (g.inFrame && !plat_shutting_down())
            C3D_FrameEnd(0);
        if (!plat_shutting_down())
            C3D_FrameSync();
        free_doomed();
        linearFree(g.ring[0]);
        linearFree(g.ring[1]);
        shaderProgramFree(&g.prog);
        DVLB_Free(g.dvlb);
        if (!plat_shutting_down())
            C3D_RenderTargetDelete(g.target);
        if (g.ssRt) {
            if (!plat_shutting_down())
                C3D_RenderTargetDelete(g.ssRt);
            C3D_TexDelete(&g.ss->tex);
            free(g.ss);
            g.ss = NULL;
            g.ssRt = NULL;
        }
        if (g.bottom)
            if (!plat_shutting_down())
                C3D_RenderTargetDelete(g.bottom);
        C3D_Fini();
        g.ready = 0;
    }
    if (g.gfxUp) {
        gfxExit();
        g.gfxUp = 0;
    }
}

/* Where draws go when no render-to-texture target is set. */
static C3D_RenderTarget *base_rt(void) { return g.ssRt ? g.ssRt : g.target; }

static void target_state(void)
{
    GfxnTex *t = g.curTarget;
    if (!t && g.ss && !g.resolving)
        t = g.ss;
    if (!t) {
        /* The render target is rotated: logical (40, 0, 320, 240) is target (0, 40, 240, 320). */
        C3D_SetViewport(0, 40, 240, 320);
        C3D_FVUnifMtx4x4(GPU_VERTEX_SHADER, g.uProj, &g.proj);
    } else {
        /* Texture targets are not rotated; the image's top row sits at v = 1 (see fill_vtx), below it the padding. */
        C3D_SetViewport(0, t->th - t->h, t->w, t->h);
        Mtx_Ortho(&g.projTex, 0.0f, (float)t->w, (float)t->h, 0.0f, 0.0f, 1.0f, true);
        g.projTex.r[2] = FVec4_New(0.0f, 0.0f, 1.0f, -1.0f);
        C3D_FVUnifMtx4x4(GPU_VERTEX_SHADER, g.uProj, &g.projTex);
    }
    C3D_SetScissor(GPU_SCISSOR_DISABLE, 0, 0, 0, 0);
    g.scissor[0] = 0;
    C3D_DepthMap(true, -1.0f, 0.0f);
}

/* Clip the draw to its Direct3D viewport (GfxnState.clip) with the scissor test, in the framebuffer coordinates of
 * the current target. Direct3D never draws outside the viewport; the field leaves its tile rows and models that
 * run past the 640x448 view to that clip, and without it they showed in the band below it as a ragged strip whose
 * black part grew and snapped back with every vertical scroll step. Returns 0 when no pixel of the target is left. */
static int apply_clip(const GfxnState *s)
{
    GfxnTex *t = g.curTarget;
    if (!t && g.ss && !g.resolving)
        t = g.ss;
    const int tw = t ? t->w : GFXN_SCREEN_W, th = t ? t->h : GFXN_SCREEN_H;
    int on = s->clip[2] > 0 && s->clip[3] > 0;
    int x0 = 0, y0 = 0, x1 = tw, y1 = th;
    if (on) {
        x0 = s->clip[0] > 0 ? s->clip[0] : 0;
        y0 = s->clip[1] > 0 ? s->clip[1] : 0;
        x1 = s->clip[0] + s->clip[2] < tw ? s->clip[0] + s->clip[2] : tw;
        y1 = s->clip[1] + s->clip[3] < th ? s->clip[1] + s->clip[3] : th;
        if (x1 <= x0 || y1 <= y0)
            return 0;
        on = x0 > 0 || y0 > 0 || x1 < tw || y1 < th; /* the whole target: no scissor needed */
    }
    if (on == g.scissor[0] && (!on || (x0 == g.scissor[1] && y0 == g.scissor[2] && x1 == g.scissor[3] && y1 == g.scissor[4])))
        return 1;
    g.scissor[0] = on;
    g.scissor[1] = x0;
    g.scissor[2] = y0;
    g.scissor[3] = x1;
    g.scissor[4] = y1;
    if (!on) {
        C3D_SetScissor(GPU_SCISSOR_DISABLE, 0, 0, 0, 0);
    } else if (t) {
        /* Texture targets are not rotated and the image's top row is at the top of the texture (fb y = th - y,
         * see target_state). */
        C3D_SetScissor(GPU_SCISSOR_NORMAL, (u32)x0, (u32)(t->th - y1), (u32)x1, (u32)(t->th - y0));
    } else {
        /* The top screen is rotated: game (x, y) is screen (40 + x/2, y/2) and framebuffer (240 - y/2, 400 - 40 - x/2). */
        const int lx0 = 40 + x0 / 2, lx1 = 40 + (x1 + 1) / 2, ly0 = y0 / 2, ly1 = (y1 + 1) / 2;
        C3D_SetScissor(GPU_SCISSOR_NORMAL, (u32)(240 - ly1), (u32)(400 - lx1), (u32)(240 - ly0), (u32)(400 - lx0));
    }
    return 1;
}

static void pipeline_state(void)
{
    C3D_BindProgram(&g.prog);
    C3D_AttrInfo *attrs = C3D_GetAttrInfo();
    AttrInfo_Init(attrs);
    AttrInfo_AddLoader(attrs, 0, GPU_FLOAT, 4);
    AttrInfo_AddLoader(attrs, 1, GPU_FLOAT, 2);
    AttrInfo_AddLoader(attrs, 2, GPU_UNSIGNED_BYTE, 4);
    for (int i = 0; i < 6; ++i)
        C3D_TexEnvInit(C3D_GetTexEnv(i));
    g.envTextured = -1;
    g.envBlend = -1;
    g.haveLast = 0;
}

/* PORT(pace): one frame pacer, pace=game|vblank (docs/performance-logging.md "Frame pacing").
 *
 * pace=game is the port as it was: each game module's limiter busy-waits until its target has passed since its frame
 * started, then the present runs outside that window and the next frame begin waits for a vblank (SYNCDRAW). Two
 * pacers in series: frame = target + present, 36 ms fields and 71 ms battles on hardware instead of 33.3 and 66.7.
 *
 * pace=vblank: the limiters register their target (plat_frame_target) and skip their busy-wait, and gfxn_present
 * waits before C3D_FrameEnd until the vblank counter reaches this frame's `due`, N = round(target / vblank) after the
 * previous one: 2 for 30 fps fields, 4 for 15 fps battles, 1 for the 60 fps menu. The swap follows at the next
 * vblank once the GPU is done, so each frame shows for N vblanks. The grid is game time: one logic step per N
 * vblanks. A late frame doesn't wait and the grid stays, so the vblanks it lost add up (`lag`, display ahead of the
 * game); the limiters' overrun branch, which runs the decomp's catch-up step next frame, is taken only when
 * plat_frame_late() finds a whole N lost vblanks, and that step's N vblanks join the grid. Their own timestamp test
 * no longer decides in pace=vblank: a frame over 33.30 ms that still made its 2 vblanks lost nothing. Lag beyond 2N
 * (a load or hitch) is dropped, as the decomp's limiters drop an overrun beyond their single catch-up step. A new N
 * (a module switch) re-anchors (due = previous submit + N), and a registration counts only in the game frame that
 * made it (stamped with plat_input_poll_count), so a module that leaves before presenting doesn't pace the next one.
 * A frame with no target (the battle swirl, whose limiter the original never reaches; boot logos; movies; the world
 * map and minigames, not converted) keeps the vblank wait at frame begin, which is what paced it on a 60 Hz PC. The
 * frame begin can only know the previous frame's target, so the first such frame after a paced one waits for one
 * vblank at its present instead.
 *
 * The chord ZL+ZR+SELECT flips the mode between frames (logged; each applied change writes a perf marker row whose
 * note is "pace=vblank" or "pace=game"); the registry value "Pace" (plat_config_pace) sets the starting mode. The
 * first switch to vblank times 30 vblanks (a 0.5 s pause); more than 5% off 16.71 ms logs it, and that and every
 * later request is refused (logged) and stays on pace=game. Every wait checks plat_shutting_down() and is bounded. */
#define PACE_CHORD (KEY_ZL | KEY_ZR | KEY_SELECT)
#define PACE_MAX_N 6
static struct {
    int want, on;           /* requested (config, chord) and applied mode; applied only between frames */
    int checked;            /* vblank self-check: 0 not run, 1 passed, -1 failed (stays on pace=game) */
    uint32_t vbTicks;       /* measured vblank period in svcGetSystemTick ticks */
    int target;             /* this frame's registration (ticks) */
    unsigned stamp;         /* plat_input_poll_count() when it was made */
    int prevPaced, begin0;  /* the previous frame had a target; this frame began without SYNCDRAW */
    int anchored;           /* due is on the grid of the frames before */
    uint32_t n;             /* the grid's N */
    int32_t lag;            /* vblanks the display is ahead of game time, less the catch-up steps already granted */
    uint32_t commit;        /* catch-up steps granted (plat_frame_late) since the last present: they run next frame */
    uint32_t due, lastVb;   /* vblank counter values: this frame's deadline, the previous submit */
    uint32_t prevHeld;
} pace;

static uint32_t pace_n(int ticks)
{
    uint32_t n = ((uint32_t)ticks + pace.vbTicks / 2) / pace.vbTicks;
    return n < 1 ? 1 : n > PACE_MAX_N ? PACE_MAX_N : n;
}

#ifdef PACE_INJECT
/* Test build (EXTRA_DEFS="-DPERF_DETAIL -DPACE_INJECT"): every PACE_INJECT_K-th field or battle frame (N >= 2)
 * in pace=vblank overruns on purpose, inside the limiter's measured window (the registration comes before its
 * timestamp read): busy until 3 ms past the vblank after its deadline (1 vblank lost), every fourth one N vblanks
 * more (N + 1 lost). tools/pacing_check.py --steps then requires steps/s within 0.1% of 59.83/N. */
#define PACE_INJECT_K 7
static void pace_inject(int ticks)
{
    static unsigned frames, injected, poll;
    uint32_t n, until;
    uint64_t t;
    if (!pace.on || !pace.anchored || !pace.vbTicks || ticks <= 0 || plat_input_poll_count() == poll)
        return;
    poll = plat_input_poll_count(); /* once per game frame: a catch-up frame calls the field throttle twice */
    n = pace_n(ticks);
    if (n < 2 || ++frames % PACE_INJECT_K)
        return;
    until = pace.due + 1 + ((frames / PACE_INJECT_K) % 4 == 0 ? n : 0);
    while ((int32_t)(C3D_FrameCounter(0) - until) < 0 && !plat_shutting_down())
        C3D_FrameSync();
    t = svcGetSystemTick();
    while (svcGetSystemTick() - t < SYSCLOCK_ARM11 / 1000 * 3 && !plat_shutting_down())
        ;
    if (++injected % 16 == 1)
        plat_log("gfx: pace inject: %u overruns injected (N=%lu)", injected, (unsigned long)n);
}
#endif

extern "C" void plat_frame_target(int ticks)
{
#ifdef PACE_INJECT
    pace_inject(ticks);
#endif
    if (pace.stamp != plat_input_poll_count()) {
        pace.stamp = plat_input_poll_count();
        pace.target = 0;
    }
    if (ticks > 0)
        pace.target = ticks;
}

/* The limiter's overrun test in pace=vblank (after its plat_frame_target): 1 grants one catch-up step. */
extern "C" int plat_frame_late(void)
{
    if (!pace.on || !pace.anchored || pace.target <= 0 || pace_n(pace.target) != pace.n ||
        pace.lag - (int32_t)(pace.n * pace.commit) < (int32_t)pace.n)
        return 0;
    pace.commit++;
    return 1;
}

extern "C" int plat_frame_paced(void)
{
    return pace.on;
}

/* Times 30 vblanks; 1 when the period is within 5% of 16.71 ms (the 3DS LCD runs at about 59.83 Hz). */
static int pace_self_check(void)
{
    uint64_t t0, dt;
    uint32_t c0, n, us;
    int i;
    if (plat_shutting_down())
        return 0;
    C3D_FrameSync(); /* start on a vblank */
    t0 = svcGetSystemTick();
    c0 = C3D_FrameCounter(0);
    for (i = 0; i < 30 && !plat_shutting_down(); i++)
        C3D_FrameSync();
    dt = svcGetSystemTick() - t0;
    n = C3D_FrameCounter(0) - c0;
    if (plat_shutting_down() || n == 0)
        return 0;
    us = (uint32_t)(dt * 1000000u / SYSCLOCK_ARM11 / n);
    pace.vbTicks = (uint32_t)(dt / n);
    if (us < 15875u || us > 17546u) { /* 16710 us +- 5% */
        plat_log("gfx: pace self-check: %lu vblanks in %lu us, %lu us each, more than 5%% off 16710: staying on pace=game",
                 (unsigned long)n, (unsigned long)(dt * 1000000u / SYSCLOCK_ARM11), (unsigned long)us);
        return -1;
    }
    plat_log("gfx: pace self-check: %lu vblanks, %lu us each: ok", (unsigned long)n, (unsigned long)us);
    return 1;
}

/* After the swap is queued: read the chord, apply a requested change. */
static void pace_between_frames(void)
{
    static int configRead;
    if (!configRead) { /* the first present: the game has read its registry by now */
        configRead = 1;
        pace.want = plat_config_pace();
        if (pace.want)
            plat_log("gfx: pace=vblank (registry value Pace)");
    }
    uint32_t held = hidKeysHeld() & PACE_CHORD;
    if (held == PACE_CHORD && pace.prevHeld != PACE_CHORD) {
        int want = !pace.want;
        if (want && pace.checked == 0)
            pace.checked = pace_self_check();
        if (want && pace.checked < 0)
            plat_log("gfx: pace=vblank refused (ZL+ZR+SELECT): the vblank self-check failed, staying on pace=game");
        else
            plat_log("gfx: pace=%s (ZL+ZR+SELECT)", want ? "vblank" : "game");
        pace.want = want && pace.checked >= 0;
    }
    pace.prevHeld = held;
    if (pace.want && !pace.on && pace.checked == 0)
        pace.checked = pace_self_check(); /* the registry's request */
    if ((pace.want && pace.checked == 1) != pace.on) {
        pace.on = !pace.on;
        pace.anchored = 0;
        pace.prevPaced = 0;
        pace.target = 0;
        plat_perf_pace_marker(pace.on);
    }
}

/* In gfxn_present, before C3D_FrameEnd (pace=vblank only). */
static void pace_wait(void)
{
    int target = pace.stamp == plat_input_poll_count() ? pace.target : 0, syncs = 0;
    uint32_t n = 1, now;
    int32_t late;
    pace.target = 0;
    if (target > 0) {
        n = pace_n(target);
        if (n != pace.n) /* a new module: the old grid and lag belong to the old N */
            pace.anchored = 0;
        pace.n = n;
        if (!pace.anchored) {
            pace.due = pace.lastVb + n;
            pace.lag = 0;
            pace.commit = 0;
        }
    } else if (pace.begin0) {
        n = 1; /* no limiter, and the frame begin didn't wait for a vblank: the old SYNCDRAW pacing */
        pace.due = pace.lastVb + 1;
    } else {
        pace.anchored = pace.prevPaced = 0; /* no limiter: the frame begin already waited (SYNCDRAW) */
        return;
    }
    plat_perf_phase_begin(PLAT_PERF_WAIT);
    {
        PERF_SCOPE(PLAT_PERF_VSYNC);
        while ((int32_t)(C3D_FrameCounter(0) - pace.due) < 0 && syncs < 2 * (int)n + 2 && !plat_shutting_down()) {
            C3D_FrameSync();
            syncs++;
        }
    }
    plat_perf_phase_end(PLAT_PERF_WAIT);
    if (target <= 0) {
        pace.anchored = pace.prevPaced = 0;
        return;
    }
    now = C3D_FrameCounter(0);
    late = (int32_t)(now - pace.due);
    if (late < 0 || late > 2 * (int32_t)n) { /* the bound ended the wait, or a hitch: keep at most 2N of lag */
        late = late < 0 ? 0 : 2 * (int32_t)n;
        pace.due = now - (uint32_t)late;
    }
    pace.lag = late - (int32_t)(n * pace.commit);
    pace.due += n * (1 + pace.commit); /* the next frame's step and the catch-up steps granted in this one */
    pace.commit = 0;
    pace.anchored = pace.prevPaced = 1;
}

void gfxn_frame_begin(void)
{
    if (plat_shutting_down()) return;
    if (!g.ready || g.inFrame)
        return;
    plat_perf_phase_begin(PLAT_PERF_WAIT); /* blocks until the GPU and vblank allow a new frame */
    pace.begin0 = pace.on && pace.prevPaced; /* pace=vblank after a paced frame: the present waits instead */
#ifdef PERF_DETAIL
    /* What C3D_FRAME_SYNCDRAW does (citro3d renderqueue.c C3D_FrameBegin): C3D_FrameSync, then the GPU-queue wait.
     * Timed apart as vsync and gpuwait; release keeps the single call. */
    if (!pace.begin0) {
        PERF_SCOPE(PLAT_PERF_VSYNC);
        C3D_FrameSync();
    }
    {
        PERF_SCOPE(PLAT_PERF_GPUWAIT);
        C3D_FrameBegin(0);
    }
    PERF_COUNT(PLAT_CTR_GPU_US, (uint32_t)(C3D_GetDrawingTime() * 1000.0f)); /* the previous frame's GPU time */
#else
    C3D_FrameBegin(pace.begin0 ? 0 : C3D_FRAME_SYNCDRAW); /* flag 0 still waits for the previous frame's GPU queue */
#endif
    plat_perf_phase_end(PLAT_PERF_WAIT);
    free_doomed(); /* the previous frame's draw has finished */
    g.inFrame = 1;
    g.frameNo++;
    g.drew = 0;
    g.ringIdx ^= 1;
    g.ringUsed = 0;
    g.curTarget = NULL;
    C3D_FrameDrawOn(base_rt());
    target_state();
    pipeline_state();
#ifdef STEREO_MEASURE
    sm_frame_begin();
#endif
}

/* Direct subsequent draws and clears at a texture (render-to-texture) or, with null, the top screen. */
int gfxn_set_target(GfxnTex *t)
{
    PERF_SCOPE(PLAT_PERF_DRIVER);
    if (!g.ready)
        return 0;
    gfxn_frame_begin();
    if (t == g.curTarget)
        return 1;
    PERF_COUNT(PLAT_CTR_RT, 1);
#ifdef STEREO_MEASURE
    sm_set_target(t != NULL);
#endif
    if (t) {
        if (!t->rt) {
            t->rt = C3D_RenderTargetCreateFromTex(&t->tex, GPU_TEXFACE_2D, 0, GPU_RB_DEPTH16);
            if (!t->rt) {
                plat_log("gfx: render-to-texture target %dx%d failed", t->tw, t->th);
                return 0;
            }
        }
        C3D_FrameDrawOn(t->rt);
    } else {
        C3D_FrameDrawOn(base_rt());
    }
    g.curTarget = t;
    target_state();
    g.haveLast = 0;
    return 1;
}

/* Filter the supersampled 640x480 screen down onto the top screen: one textured quad with bilinear sampling. At
 * exactly half scale every output pixel centre lies on a texel corner, so this is a 2x2 box filter. A stereo
 * build would run this pass once per eye (PORT-STUB(text): no stereo yet). */
static void resolve_screen(void)
{
    if (!g.ss)
        return;
    g.curTarget = NULL;
    g.resolving = 1;
    C3D_FrameDrawOn(g.target);
    target_state();
    pipeline_state();
    GfxnState s;
    memset(&s, 0, sizeof(s));
    s.tex = g.ss;
    s.cull = D3DCULL_NONE;
    s.texBlend = D3DTBLEND_DECAL;
    s.linear = 1;
    GfxnVertex q[4];
    for (int i = 0; i < 4; i++) {
        q[i].x = (i & 1) ? (float)GFXN_SCREEN_W : 0.0f;
        q[i].y = (i & 2) ? (float)GFXN_SCREEN_H : 0.0f;
        q[i].z = 1.0f;
        q[i].w = 1.0f;
        q[i].argb = 0xFFFFFFFFu;
        q[i].u = (i & 1) ? 1.0f : 0.0f;
        q[i].v = (i & 2) ? 1.0f : 0.0f;
    }
    static const uint16_t quad[6] = {0, 1, 2, 2, 1, 3};
    gfxn_draw(&s, D3DPT_TRIANGLELIST, q, 4, quad, 6);
    g.resolving = 0;
}

static inline unsigned morton8(unsigned x, unsigned y)
{
    return (x & 1) | ((y & 1) << 1) | ((x & 2) << 1) | ((y & 2) << 2) | ((x & 4) << 2) | ((y & 4) << 3);
}

/* Offset of pixel (x, y) in an RGBA8 texture or colour buffer `width` pixels wide: 8x8 tiles in rows, Morton order
 * inside a tile (the layout gfxn_tex_set_pixels writes). */
static inline unsigned tiled_index(unsigned x, unsigned y, unsigned width)
{
    return ((y >> 3) * (width >> 3) + (x >> 3)) * 64u + morton8(x & 7u, y & 7u);
}

/* Read the last presented frame, what DirectDraw's front buffer held, as 640x480 0xAARRGGBB, top row first.
 *
 * Citro3D only queues GPU work during a frame (C3D_FrameSplit, and C3D_SyncDisplayTransfer too while a frame is open)
 * and runs the queue at C3D_FrameEnd; C3D_FrameBegin waits until the previous frame's queue has finished. So inside a
 * frame the render targets still hold exactly the presented frame, whatever this frame has queued so far. The CPU
 * reads it straight from VRAM: the 640x480 supersampled screen texture (image row y is texture row y, the layout
 * gfxn_tex_set_pixels uploads), or without it the rotated 240x400 top-screen buffer at the old 320x240 detail.
 * The previous version drew the resolve pass, split the command list and called C3D_SyncDisplayTransfer inside the
 * frame: the transfer was only queued, so the CPU read the destination before the GPU wrote it and every capture
 * (the battle swirl's) was black.
 *
 * *stamp names the frame `argb` holds: when it already names this frame nothing is read again. 0: not available.
 * A back-buffer lock also sees the presented frame, not what this frame has drawn so far (PORT-STUB(gfx): reading
 * that would need the queue run and waited for mid-frame). */
int gfxn_readback(uint32_t *argb, unsigned *stamp)
{
    if (!g.ready || !argb)
        return 0;
    gfxn_frame_begin(); /* waits for the previous frame's GPU work */
    if (stamp && *stamp == g.frameNo)
        return 1;
    if (g.ss) {
        const uint32_t *px = (const uint32_t *)g.ss->tex.data;
        GSPGPU_InvalidateDataCache(g.ss->tex.data, g.ss->tex.size);
        for (unsigned y = 0; y < GFXN_SCREEN_H; y++)
            for (unsigned x = 0; x < GFXN_SCREEN_W; x++)
                argb[y * GFXN_SCREEN_W + x] = 0xFF000000u | (px[tiled_index(x, y, (unsigned)g.ss->tw)] >> 8); /* R G B A from the top byte */
    } else {
        /* The top screen is stored rotated: buffer row 40 + x/2 is screen column x, buffer column 239 - y/2 is row y. */
        const uint32_t *px = (const uint32_t *)g.target->frameBuf.colorBuf;
        GSPGPU_InvalidateDataCache(g.target->frameBuf.colorBuf, 240 * 400 * 4);
        for (unsigned y = 0; y < GFXN_SCREEN_H; y++)
            for (unsigned x = 0; x < GFXN_SCREEN_W; x++)
                argb[y * GFXN_SCREEN_W + x] = 0xFF000000u | (px[tiled_index(239u - (y >> 1), 40u + (x >> 1), 240u)] >> 8);
    }
    if (stamp)
        *stamp = g.frameNo;
    return 1;
}

void gfxn_present(void)
{
    if (plat_shutting_down()) return;
    if (!g.ready)
        return;
    plat_note_present();
    plat_perf_phase_begin(PLAT_PERF_RENDER);
    if (!g.inFrame)
        gfxn_frame_begin(); /* an empty frame still swaps, which also paces the caller */
#ifdef GFX_TEST_READBACK
    {
        static unsigned n;
        if (g.drew && ++n % 60 == 1) {
            static uint32_t shot[GFXN_SCREEN_W * GFXN_SCREEN_H];
            int ok = gfxn_readback(shot, NULL);
            plat_log("gfx: readback test ok=%d centre %08x corner %08x", ok, shot[240 * 640 + 320], shot[100 * 640 + 100]);
        }
    }
#endif
    {
        PERF_SCOPE(PLAT_PERF_RESOLVE);
        if (g.ss) {
            resolve_screen(); /* also leaves the top-screen target current for the UI pass */
        } else if (g.curTarget) {
            C3D_FrameDrawOn(g.target);
            g.curTarget = NULL;
            target_state();
        }
#ifdef GFX_TRACE
        bgt_flush(g.frameNo);
#endif
        GSPGPU_FlushDataCache(g.ring[g.ringIdx], g.ringUsed);
    }
    if (g.bottom) {
        PERF_SCOPE(PLAT_PERF_UI);
        plat_ui_frame(g.bottom); /* last draw of the frame; gfxn_frame_begin restores top-screen state */
    }
    if (pace.on)
        pace_wait();
    pace.lastVb = C3D_FrameCounter(0);
#ifdef STEREO_MEASURE
    {
        u32 *cb, cbSize, cbOff; /* citro3d advances the buffer at every split: the frame's fill is what has gone and what is left */
        GPUCMD_GetBuffer(&cb, &cbSize, &cbOff);
        sm_present(cbSize, cbOff, (unsigned)(C3D_GetCmdBufUsage() * 0x80000));
    }
#endif
    {
        PERF_SCOPE(PLAT_PERF_FRAMEEND);
        C3D_FrameEnd(0);
    }
    g.inFrame = 0;
#ifdef PERF_DETAIL
    {
        /* vblanks since the previous present = how long the previous presented frame stayed on screen */
        static uint32_t lastVb;
        uint32_t vb = C3D_FrameCounter(0), d = vb - lastVb;
        if (lastVb) {
            if (d < 1) d = 1;
            if (d > 6) d = 6;
            PERF_COUNT(PLAT_CTR_VB1 + (d - 1), 1);
        }
        lastVb = vb ? vb : 1;
    }
#endif
    pace_between_frames();
    plat_perf_phase_end(PLAT_PERF_RENDER);
}

static void *ring_alloc(unsigned bytes)
{
    unsigned at = (g.ringUsed + 15u) & ~15u;
    if (at + bytes > RING_BYTES) {
        g.dropped++;
        if (!g.loggedDrop) {
            g.loggedDrop = 1;
            plat_log("gfx: per-frame vertex ring full, dropping draws");
        }
        return NULL;
    }
    g.ringUsed = at + bytes;
    return g.ring[g.ringIdx] + at;
}

static void apply_state(const GfxnState *s)
{
    if (g.haveLast && memcmp(&g.last, s, sizeof(*s)) == 0 && s->tex == g.last.tex) {
        /* sampler params of the same texture can still have changed: handled in apply_tex */
    } else {
        PERF_COUNT(PLAT_CTR_STATE, 1);
        int zfn = s->zTest ? (int)cmp_to_gpu(s->zFunc, 1) : GPU_ALWAYS;
        C3D_DepthTest(true, (GPU_TESTFUNC)zfn, s->zWrite ? GPU_WRITE_ALL : GPU_WRITE_COLOR);
        if (s->alphaTest)
            C3D_AlphaTest(true, (GPU_TESTFUNC)cmp_to_gpu(s->alphaFunc, 0), s->alphaRef);
        else if (s->colorKey && s->tex)
            C3D_AlphaTest(true, GPU_GREATER, 0);
        else
            C3D_AlphaTest(false, GPU_ALWAYS, 0);
        if (s->blend) {
            GPU_BLENDFACTOR src = blend_to_gpu(s->srcBlend), dst = blend_to_gpu(s->dstBlend);
            if (s->srcBlend == 12) { /* BOTHSRCALPHA */
                src = GPU_SRC_ALPHA;
                dst = GPU_ONE_MINUS_SRC_ALPHA;
            } else if (s->srcBlend == 13) { /* BOTHINVSRCALPHA */
                src = GPU_ONE_MINUS_SRC_ALPHA;
                dst = GPU_SRC_ALPHA;
            }
            if (s->srcBlend == 4 && s->dstBlend == 2) {
                /* The engine's subtractive mode (src INVSRCCOLOR, dst ONE, the DX5-era stand-in for "dst - src"):
                 * what FFNx renders with a reverse-subtract equation and ONE, ONE. */
                C3D_AlphaBlend(GPU_BLEND_REVERSE_SUBTRACT, GPU_BLEND_ADD, GPU_ONE, GPU_ONE, GPU_ZERO, GPU_ONE);
            } else {
                C3D_AlphaBlend(GPU_BLEND_ADD, GPU_BLEND_ADD, src, dst, GPU_ONE, GPU_ZERO);
            }
        } else {
            C3D_AlphaBlend(GPU_BLEND_ADD, GPU_BLEND_ADD, GPU_ONE, GPU_ZERO, GPU_ONE, GPU_ZERO);
        }
        switch (s->cull) {
        case D3DCULL_CW: C3D_CullFace(GPU_CULL_BACK_CCW); break;
        case D3DCULL_CCW: C3D_CullFace(GPU_CULL_FRONT_CCW); break;
        default: C3D_CullFace(GPU_CULL_NONE); break;
        }
    }
    int textured = s->tex != NULL;
    int decal = textured && (s->texBlend == D3DTBLEND_DECAL || s->texBlend == D3DTBLEND_COPY);
    if (textured != g.envTextured || decal != g.envBlend) {
        C3D_TexEnv *env = C3D_GetTexEnv(0);
        C3D_TexEnvInit(env);
        if (!textured) {
            C3D_TexEnvSrc(env, C3D_Both, GPU_PRIMARY_COLOR, (GPU_TEVSRC)0, (GPU_TEVSRC)0);
            C3D_TexEnvFunc(env, C3D_Both, GPU_REPLACE);
        } else {
            C3D_TexEnvSrc(env, C3D_Both, GPU_TEXTURE0, GPU_PRIMARY_COLOR, (GPU_TEVSRC)0);
            C3D_TexEnvFunc(env, C3D_RGB, decal ? GPU_REPLACE : GPU_MODULATE);
            C3D_TexEnvFunc(env, C3D_Alpha, GPU_MODULATE);
        }
        g.envTextured = textured;
        g.envBlend = decal;
    }
    if (textured) {
        GfxnTex *t = s->tex;
        int mag = s->linear ? 1 : 0;
        int wu = (t->tw != t->w) ? 3 : s->addrU, wv = (t->th != t->h) ? 3 : s->addrV;
        if (mag != t->curMag) {
            C3D_TexSetFilter(&t->tex, mag ? GPU_LINEAR : GPU_NEAREST, mag ? GPU_LINEAR : GPU_NEAREST);
            t->curMag = mag;
        }
        if (wu != t->curWrapU || wv != t->curWrapV) {
            C3D_TexSetWrap(&t->tex, wu == 1 ? GPU_REPEAT : wu == 2 ? GPU_MIRRORED_REPEAT : GPU_CLAMP_TO_EDGE,
                           wv == 1 ? GPU_REPEAT : wv == 2 ? GPU_MIRRORED_REPEAT : GPU_CLAMP_TO_EDGE);
            t->curWrapU = wu;
            t->curWrapV = wv;
        }
        if (!g.haveLast || g.last.tex != s->tex)
            PERF_COUNT(PLAT_CTR_TEXBIND, 1);
        C3D_TexBind(0, &t->tex);
    }
    g.last = *s;
    g.haveLast = 1;
}

static void fill_vtx(Vtx *o, const GfxnVertex *v, const GfxnTex *t)
{
    o->x = v->x;
    o->y = v->y;
    o->z = v->z;
    o->w = v->w;
    o->u = t ? v->u * t->su : v->u;
    o->v = t ? 1.0f - v->v * t->sv : v->v; /* PICA v = 0 is the bottom row of the stored data */
    o->r = (uint8_t)(v->argb >> 16);
    o->g = (uint8_t)(v->argb >> 8);
    o->b = (uint8_t)v->argb;
    o->a = (uint8_t)(v->argb >> 24);
}

void gfxn_draw(const GfxnState *st, int prim, const GfxnVertex *v, int nv, const uint16_t *idx, int ni)
{
    PERF_SCOPE(PLAT_PERF_DRIVER);
    if (plat_shutting_down()) return;
    if (!g.ready || !st || !v || nv <= 0 || nv > MAX_VERTS)
        return;
    gfxn_frame_begin();
    if (!apply_clip(st))
        return;
    PERF_COUNT(PLAT_CTR_DRAW, 1);
    PERF_COUNT(PLAT_CTR_VERT, nv);
    if (prim == D3DPT_TRIANGLELIST) PERF_COUNT(PLAT_CTR_PR_LIST, 1);
    else if (prim == D3DPT_TRIANGLESTRIP) PERF_COUNT(PLAT_CTR_PR_STRIP, 1);
    else if (prim == D3DPT_TRIANGLEFAN) PERF_COUNT(PLAT_CTR_PR_FAN, 1);
    else if (prim == D3DPT_LINELIST || prim == D3DPT_LINESTRIP) PERF_COUNT(PLAT_CTR_PR_LINE, 1);
    const int isLine = prim == D3DPT_LINELIST || prim == D3DPT_LINESTRIP;
    const int isPoint = prim == D3DPT_POINTLIST;
    /* Reduce every primitive type to an index list. */
    unsigned srcCount = idx ? (unsigned)ni : (unsigned)nv;
    unsigned outIdx = 0;
    switch (prim) {
    case D3DPT_TRIANGLELIST: outIdx = srcCount - srcCount % 3; break;
    case D3DPT_TRIANGLESTRIP:
    case D3DPT_TRIANGLEFAN: outIdx = srcCount >= 3 ? (srcCount - 2) * 3 : 0; break;
    case D3DPT_LINELIST: outIdx = (srcCount / 2) * 6; break;
    case D3DPT_LINESTRIP: outIdx = srcCount >= 2 ? (srcCount - 1) * 6 : 0; break;
    case D3DPT_POINTLIST: outIdx = srcCount * 6; break;
    default: return;
    }
    if (outIdx == 0)
        return;
    unsigned outVerts = isPoint ? srcCount * 4 : isLine ? (prim == D3DPT_LINELIST ? srcCount / 2 * 4 : (srcCount - 1) * 4) : (unsigned)nv;
    if (outVerts > MAX_VERTS)
        return;
    Vtx *vb = (Vtx *)ring_alloc(outVerts * sizeof(Vtx));
    uint16_t *ib = (uint16_t *)ring_alloc(outIdx * 2);
    if (!vb || !ib)
        return;
    const GfxnTex *t = st->tex;
    for (unsigned i = 0; i < outIdx; i++) {
        unsigned k;
        switch (prim) {
        case D3DPT_TRIANGLELIST: k = i; break;
        case D3DPT_TRIANGLESTRIP: {
            unsigned tri = i / 3, c = i % 3;
            k = (tri & 1) ? (c == 0 ? tri + 1 : c == 1 ? tri : tri + 2) : tri + c;
            break;
        }
        case D3DPT_TRIANGLEFAN: {
            unsigned tri = i / 3, c = i % 3;
            k = c == 0 ? 0 : tri + c;
            break;
        }
        default: k = 0; break;
        }
        if (!isLine && !isPoint) {
            uint16_t vi = idx ? idx[k] : (uint16_t)k;
            if (vi >= nv) {
                vi = 0;
            }
            ib[i] = vi;
        }
    }
    if (isPoint) {
        /* A point has no PICA primitive either: a 2x2 game pixel quad centred on it (one pixel of the 320x240 render). */
        for (unsigned n = 0; n < srcCount; n++) {
            unsigned ip = idx ? idx[n] : n;
            if (ip >= (unsigned)nv)
                ip = 0;
            const GfxnVertex *vp = &v[ip];
            const float w = vp->w > 0.0001f ? vp->w : 1.0f;
            const float cx = vp->x / w, cy = vp->y / w;
            for (int j = 0; j < 4; j++) {
                GfxnVertex q = *vp;
                q.x = (cx + ((j & 1) ? 1.0f : -1.0f)) * w;
                q.y = (cy + ((j & 2) ? 1.0f : -1.0f)) * w;
                fill_vtx(&vb[n * 4 + j], &q, t);
            }
            uint16_t *pp = &ib[n * 6];
            uint16_t b0 = (uint16_t)(n * 4);
            pp[0] = b0; pp[1] = b0 + 1; pp[2] = b0 + 2;
            pp[3] = b0 + 2; pp[4] = b0 + 1; pp[5] = b0 + 3;
        }
    } else if (!isLine) {
        for (int i = 0; i < nv; i++)
            fill_vtx(&vb[i], &v[i], t);
    } else {
        unsigned nl = prim == D3DPT_LINELIST ? srcCount / 2 : srcCount - 1;
        for (unsigned l = 0; l < nl; l++) {
            unsigned a = prim == D3DPT_LINELIST ? l * 2 : l, b = a + 1;
            unsigned ia = idx ? idx[a] : a, ib2 = idx ? idx[b] : b;
            if (ia >= (unsigned)nv) ia = 0;
            if (ib2 >= (unsigned)nv) ib2 = 0;
            const GfxnVertex *va = &v[ia], *vb2 = &v[ib2];
            /* A line has no PICA primitive: widen it to a quad about one game pixel either side, in screen space. */
            float wa = va->w > 0.0001f ? va->w : 1.0f, wb = vb2->w > 0.0001f ? vb2->w : 1.0f;
            float ax = va->x / wa, ay = va->y / wa, bx = vb2->x / wb, by = vb2->y / wb;
            float dx = bx - ax, dy = by - ay, len = sqrtf(dx * dx + dy * dy);
            float nx = 0.0f, ny = 1.0f;
            if (len > 0.0001f) {
                nx = -dy / len;
                ny = dx / len;
            }
            GfxnVertex q[4] = {*va, *va, *vb2, *vb2};
            q[0].x = (ax + nx) * wa; q[0].y = (ay + ny) * wa;
            q[1].x = (ax - nx) * wa; q[1].y = (ay - ny) * wa;
            q[2].x = (bx + nx) * wb; q[2].y = (by + ny) * wb;
            q[3].x = (bx - nx) * wb; q[3].y = (by - ny) * wb;
            for (int j = 0; j < 4; j++)
                fill_vtx(&vb[l * 4 + j], &q[j], t);
            uint16_t *p = &ib[l * 6];
            uint16_t b0 = (uint16_t)(l * 4);
            p[0] = b0; p[1] = b0 + 1; p[2] = b0 + 2;
            p[3] = b0 + 2; p[4] = b0 + 1; p[5] = b0 + 3;
        }
    }
    apply_state(st);
    C3D_BufInfo *bufs = C3D_GetBufInfo();
    BufInfo_Init(bufs);
    BufInfo_Add(bufs, vb, sizeof(Vtx), 3, 0x210);
    C3D_DrawElements(GPU_TRIANGLES, (int)outIdx, C3D_UNSIGNED_SHORT, ib);
#ifdef STEREO_MEASURE
    if (!g.resolving)
        sm_draw(st, prim, v, nv, idx, ni, g.curTarget != NULL, t ? t->w : 0, t ? t->h : 0, t ? t->fmt : -1);
#endif
#ifdef GFX_TRACE
    if (g_bgt.marking) {
        const int eff[4] = {g.scissor[1], g.scissor[2], g.scissor[3] - g.scissor[1], g.scissor[4] - g.scissor[2]};
        bgt_note_draw(v, nv, g.scissor[0] ? eff : NULL);
    }
#endif
    if (g.curTarget)
        g.curTarget->drew = g.frameNo;
    else
        g.drew = 1;
    g.draws++;
}

void gfxn_clear(int clearColor, int clearDepth, uint32_t argb)
{
    PERF_SCOPE(PLAT_PERF_DRIVER);
    if (plat_shutting_down()) return;
    if (!g.ready || (!clearColor && !clearDepth))
        return;
    gfxn_frame_begin();
#ifdef STEREO_MEASURE
    sm_clear(clearColor, clearDepth, g.curTarget != NULL);
#endif
    const int drewNow = g.curTarget ? g.curTarget->drew == g.frameNo : g.drew;
    if (!drewNow) {
        uint32_t rgba = ((argb & 0x00FF0000u) << 8) | ((argb & 0x0000FF00u) << 8) | ((argb & 0xFFu) << 8) | 0xFFu;
        C3D_RenderTargetClear(g.curTarget ? g.curTarget->rt : base_rt(), (C3D_ClearBits)((clearColor ? C3D_CLEAR_COLOR : 0) | (clearDepth ? C3D_CLEAR_DEPTH : 0)), rgba, 0);
        return;
    }
    /* A clear after drawing started cannot go through the GX queue (it would run before the draws): paint it. */
    GfxnState s;
    memset(&s, 0, sizeof(s));
    s.zTest = 0;
    s.zWrite = clearDepth ? 1 : 0;
    s.cull = D3DCULL_NONE;
    s.texBlend = D3DTBLEND_MODULATE;
    GfxnVertex q[4];
    uint32_t col = clearColor ? (argb | 0xFF000000u) : 0xFF000000u;
    for (int i = 0; i < 4; i++) {
        q[i].x = (i & 1) ? (float)(g.curTarget ? g.curTarget->w : GFXN_SCREEN_W) : 0.0f;
        q[i].y = (i & 2) ? (float)(g.curTarget ? g.curTarget->h : GFXN_SCREEN_H) : 0.0f;
        q[i].z = 1.0f;
        q[i].w = 1.0f;
        q[i].argb = col;
        q[i].u = q[i].v = 0.0f;
    }
    static const uint16_t quad[6] = {0, 1, 2, 2, 1, 3};
    if (!clearColor) {
        /* depth only: keep the colour by blending (ZERO, ONE) while the quad writes the far depth. */
        s.blend = 1;
        s.srcBlend = 1; /* ZERO */
        s.dstBlend = 2; /* ONE */
    }
#ifdef STEREO_MEASURE
    sm_paint(1);
#endif
    gfxn_draw(&s, D3DPT_TRIANGLELIST, q, 4, quad, 6);
#ifdef STEREO_MEASURE
    sm_paint(0);
#endif
}

/* ---- textures ------------------------------------------------------------------------------ */

static int pow2_at_least(int n)
{
    int p = 8;
    while (p < n)
        p <<= 1;
    return p;
}

GfxnTex *gfxn_tex_create(int w, int h, int fmt)
{
    if (!g.ready || w <= 0 || h <= 0 || w > 1024 || h > 1024)
        return NULL;
    GfxnTex *t = (GfxnTex *)calloc(1, sizeof(*t));
    if (!t)
        return NULL;
    t->w = w;
    t->h = h;
    t->tw = pow2_at_least(w);
    t->th = pow2_at_least(h);
    t->fmt = fmt;
    t->su = (float)w / (float)t->tw;
    t->sv = (float)h / (float)t->th;
    t->curMag = -1;
    t->curWrapU = t->curWrapV = -1;
    GPU_TEXCOLOR gf = fmt == GFXN_TEX_RGBA8 ? GPU_RGBA8 : fmt == GFXN_TEX_RGBA4 ? GPU_RGBA4 : fmt == GFXN_TEX_RGB565 ? GPU_RGB565 : GPU_RGBA5551;
    if (!C3D_TexInit(&t->tex, (u16)t->tw, (u16)t->th, gf)) {
        plat_log("gfx: texture %dx%d allocation failed", t->tw, t->th);
        free(t);
        return NULL;
    }
    plat_perf_tex_mem((int32_t)(t->tw * t->th * (fmt == GFXN_TEX_RGBA8 ? 4 : 2)));
    return t;
}

static_assert(GFXN_TEX_RGBA8 == TEX_TILE_RGBA8 && GFXN_TEX_RGBA4 == TEX_TILE_RGBA4 && GFXN_TEX_RGB5A1 == TEX_TILE_RGB5A1 &&
                  GFXN_TEX_RGB565 == TEX_TILE_RGB565,
              "tex_tile.h numbers the texture formats as gfx_native.h does");

void gfxn_tex_set_pixels(GfxnTex *t, const uint32_t *argb)
{
    if (!t || !argb)
        return;
    plat_perf_phase_begin(PLAT_PERF_TEX);
    tex_tile_argb(t->tex.data, t->fmt, t->tw, t->th, t->w, t->h, argb);
    C3D_TexFlush(&t->tex);
    plat_perf_phase_end(PLAT_PERF_TEX);
    plat_perf_note_tex((uint32_t)(t->tw * t->th * (t->fmt == GFXN_TEX_RGBA8 ? 4 : 2)));
}

int gfxn_tex_set_rgb565(GfxnTex *t, const void *src, int pitch)
{
    if (!t || !src || t->fmt != GFXN_TEX_RGB565)
        return 0;
    plat_perf_phase_begin(PLAT_PERF_TEX);
    tex_tile_rgb565((uint16_t *)t->tex.data, t->tw, t->th, (const uint8_t *)src, t->w, t->h, pitch);
    C3D_TexFlush(&t->tex);
    plat_perf_phase_end(PLAT_PERF_TEX);
    plat_perf_note_tex((uint32_t)(t->tw * t->th * 2));
    return 1;
}

#ifdef UPLOAD_VERIFY
unsigned gfxn_tex_verify(const GfxnTex *t, const uint32_t *argb)
{
    if (!t || !argb)
        return 0;
    const unsigned n = (unsigned)(t->tw * t->th), bpp = t->fmt == GFXN_TEX_RGBA8 ? 4u : 2u;
    uint8_t *ref = (uint8_t *)malloc((size_t)n * bpp);
    if (!ref)
        return 0;
    tex_tile_argb(ref, t->fmt, t->tw, t->th, t->w, t->h, argb);
    unsigned bad = 0;
    const uint8_t *cur = (const uint8_t *)t->tex.data;
    for (unsigned i = 0; i < n; i++)
        if (memcmp(ref + (size_t)i * bpp, cur + (size_t)i * bpp, bpp) != 0)
            bad++;
    free(ref);
    return bad;
}
#endif

void gfxn_tex_destroy(GfxnTex *t)
{
    if (!t)
        return;
    if (!g.ready) {
        free(t);
        return;
    }
    /* A queued or running frame may still sample the texture: free it after the next frame begins. */
    if (g.doomedCount == g.doomedCap) {
        unsigned cap = g.doomedCap ? g.doomedCap * 2 : 64;
        GfxnTex **n = (GfxnTex **)realloc(g.doomed, cap * sizeof(*n));
        if (!n) {
            if (!plat_shutting_down())
                C3D_FrameSync();
            C3D_TexDelete(&t->tex);
            free(t);
            return;
        }
        g.doomed = n;
        g.doomedCap = cap;
    }
    g.doomed[g.doomedCount++] = t;
}

void gfxn_stats(unsigned *drawCalls, unsigned *vertexBytesDropped)
{
    if (drawCalls)
        *drawCalls = g.draws;
    if (vertexBytesDropped)
        *vertexBytesDropped = g.dropped;
}

/* ---- the platform contract ----------------------------------------------------------------- */

extern "C" void plat_gfx_init(void)
{
    gfxn_init();
}

extern "C" void plat_gfx_shutdown(void)
{
    gfxn_exit();
}
