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
#include <sys/stat.h>

#include "gfx_native.h"
#include "tex_tile.h"
#include "platform.h"
#include "gpu_guard.h" /* blocking GPU calls report themselves at shutdown */
#include "gfx_shbin.h"
#include "gfx_stereo_shbin.h"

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
    unsigned sampled;     /* frame number of the last recorded stereo draw that sampled it (the hazard check) */
};

typedef struct Vtx {
    float x, y, z, w;
    float u, v;
    uint8_t r, g, b, a;
} Vtx;

static struct {
    int ready, gfxUp, inFrame, drew;
    C3D_RenderTarget *target;
    C3D_RenderTarget *targetR; /* the right eye's top target (stereo set up at init), else null */
    C3D_RenderTarget *bottom;
    GfxnTex *ss;            /* the 640x480 supersampled screen (null: draw to the top screen directly) */
    C3D_RenderTarget *ssRt; /* ... and its render target with a 24-bit depth buffer */
    int resolving;          /* target_state: the present pass onto the top screen */
    DVLB_s *dvlb;
    shaderProgram_s prog;
    int uProj;
    DVLB_s *dvlbS;          /* PORT(stereo): gfx_stereo.v.pica, bound only in stereo frames */
    shaderProgram_s progS;
    int uStereo, uEye, progSUp;
    int uFloor;             /* PORT(stereo): the stereo shader's floor bool (-1: no floor parallax) */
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

/* PORT(stereo): stereo 3D (docs/stereo.md). Stage 5a drew both eyes; Stage 5b shifts the scene by depth in the
 * stereo shader (stereo_uniforms, stereo_eye) and keeps the UI flat (stereo_layer, plat_gfx_layer).
 *
 * Set up once: with the registry value Stereo = 1 and the supersample target, gfxSet3D(true), the top target drops
 * its depth buffer (it only receives the resolve quad, colour only) and g.targetR outputs to GFX_RIGHT. Decided per
 * frame: the frame's first draw or clear on the base target (the SS) latches stereo when the scene module called
 * plat_gfx_stereo_scene this frame (battle; field only with StereoField = 1) and the 3D slider (or StereoSlider) is
 * above 0. Anything else is today's frame: g.targetR is never drawn on, so citro3d swaps the top screen as mono and
 * libctru shows the left image to both eyes.
 *
 * A stereo frame records its base-target draws (state, clip, the ring pointers the GPU reads, a layer tag for 5b) and
 * its GX clears (as the painted quad, built in the ring at record time). The live draws are the right eye: present
 * resolves them to g.targetR, replays the record into the SS with the left eye's uniform and resolves that to
 * g.target, so the SS ends the frame holding the left image and gfxn_readback reads
 * what a mono frame would show. Render-to-texture draws are not recorded (they run once and both eyes sample the
 * result); a render-to-texture draw into a texture a recorded draw already sampled this frame would replay wrong, so
 * that frame goes mono (hazard counter), as does a frame whose record overflows (overflow counter). A stereo frame
 * that starts with a draw gets a forced colour+depth clear first, recorded too, so both passes start from the same
 * image (5.0: 81 battle frames start with a draw). */
#define STEREO_CAP 2048
/* citro3d's GPU command buffer (linear memory). libctru's GPUCMD_Add calls svcBreak when it is full, and the replay
 * roughly doubles a stereo frame's commands, so the present checks the room first (stereo_cmd_fits). A debug build can
 * shrink it to prove that check: EXTRA_DEFS="-DGFX_CMDBUF_BYTES=0x10000" (64 KiB: every mono frame of first_battle
 * fits, at most 57 KB in Stage 5.0, and its stereo battle frames, 70-79 KB, would not). */
#ifndef GFX_CMDBUF_BYTES
#define GFX_CMDBUF_BYTES 0x80000
#endif
/* Room the stereo frame needs past the replay itself: the second resolve, the replay's own target and state set-up,
 * and per recorded clear the painted quad's state and draw (the live pass sent those as GX fills, no commands). */
#define STEREO_CMD_MARGIN 4096u
#define STEREO_CMD_PER_CLEAR 512u
enum { REC_DRAW, REC_CLEAR, REC_FORCED, REC_FILL }; /* REC_FILL: a halo fill copy (stereo_fill_copy) */
/* The halo fill copy's z: just in front of the field's base layer (0.9997) and behind every layer-2 tile (the back
 * tiles sit at about 0.9985) and model, and past the far clamp (zc + Df/K = 0.995), so it moves as the base layer does. */
#define STEREO_FILL_Z 0.9996f
typedef struct StereoRec {
    GfxnState s;    /* includes the clip */
    Vtx *vb;        /* this frame's ring: the GPU reads it at C3D_FrameEnd, after the replay is queued */
    uint16_t *ib;
    unsigned n;     /* indices */
    uint8_t kind;   /* REC_* */
    uint8_t layer;  /* 0 scene (shifted by the eye), 1 flat (zero parallax; clears are flat); fill copies are 0 */
    uint8_t clearBits, pad; /* clears: 1 colour, 2 depth */
    uint32_t argb;  /* clears */
    const float *par; /* the floor's parallax z/w per vertex (floor_par), or null: the shader shifts by z/w */
} StereoRec;

static struct {
    int cfg, field, debug, dump, sliderSet; /* registry: Stereo, StereoField, StereoDebug, StereoDump, StereoSlider */
    int dumpEvery; /* registry StereoDumpEvery (GFX_TRACE): after the first 16 dumps, every Nth saves its eyes (64) */
    int floorCfg;  /* registry StereoFloor: 1 (the default) gives a stereo field's floor the walkmesh's parallax */
    int strength;  /* registry StereoStrength: 1 low, 2 normal (the default), 3 high */
    int want;      /* this frame's plat_gfx_stereo_scene mode (0: none); present clears it */
    int decided;   /* the frame's first base draw or clear has latched */
    int on, mono;  /* recording and replaying; mono: overflow or hazard, resolve the live image to the left only */
    int replaying, layer; /* layer: plat_gfx_layer's bracket, 1 flat */
    int fill;      /* plat_gfx_stereo_fill's bracket: the field's opaque background pages get halo fill copies */
    int slider;    /* 0..100 at the latch */
    float k, zc, dn, df, s; /* this frame's D(z) = s * clamp(k*(z/w - zc), -dn, +df) top-screen pixels (stereo_uniforms) */
    float eyeCur;  /* the eye uniform's x as last set */
    int eyeFill;   /* and whether it was set for a fill copy */
    StereoRec *rec;
    unsigned n;
    /* counters since boot */
    unsigned frames, entries, maxEntries, overflow, hazard, late, forced, cmdMax;
    unsigned cmdGuard;     /* frames sent mono because the replay might not fit in the command buffer */
    unsigned rtSwitches;   /* render-target switches inside stereo frames (render-to-texture while recording) */
    unsigned uiMax;        /* the largest bottom-screen UI pass, bytes of commands (measured while Stereo=1) */
    unsigned clears;       /* this frame's recorded clears */
    unsigned runFrames;    /* stereo frames since the module started asking */
    /* base draws in stereo frames by layer decision (stereo_layer): bracket, the full-viewport rule, the screen-overlay
     * rule; untagged: w = 1 constant-z quads left in the scene (review aid); skipped: scene draws StereoDebug=2 drops */
    unsigned flatBracket, flatFull, flatOverlay, untagged, skipped;
    unsigned fills, fillTris; /* halo fill copies drawn in stereo frames (live pass), and their triangles */
    unsigned floorDraws, floorVerts, floorSets; /* draws with floor parallax, their base-layer vertices, walkmesh sets */
    unsigned floorShifts; /* field frames whose walkmesh only moved on the screen (a scroll): no new projection */
    int lastStereo, lastWant; /* the previous presented frame */
    unsigned dumpCount;
} s3d;
#ifdef GFX_TRACE
static int s3dSceneEvery; /* registry SceneDump (scene_capture) */
#endif
static int floor_alloc(void); /* PORT(stereo): the floor's memory (below), only when it is configured */
static void floor_free(void);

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
    /* PORT(stereo): the registry overlay is on the SD, mounted before main (libctru __appInit). */
    s3d.cfg = GFX_SUPERSAMPLE && plat_config_dword("Stereo", 1) == 1; /* on by default since 2026-12-12 (owner): the 3D slider is the switch; "Stereo 0" turns it off */
#ifdef GFX_TRACE
    s3d.dump = plat_config_dword("StereoDump", 0); /* with stereo off too: the mono reference */
    s3d.dumpEvery = plat_config_dword("StereoDumpEvery", 64); /* after the first 16, every Nth dump saves its eyes */
    s3d.dumpEvery = s3d.dumpEvery > 0 ? s3d.dumpEvery : 64;
    s3dSceneEvery = plat_config_dword("SceneDump", 0); /* every Nth dump with saved eyes writes its scene */
#endif
    if (!g.gfxUp) {
        gfxInitDefault();
        g.gfxUp = 1;
    }
    if (!C3D_Init(GFX_CMDBUF_BYTES)) {
        plat_log("gfx: C3D_Init failed");
        return 0;
    }
    if (s3d.cfg) {
        /* With the SS the top target only receives the colour-only resolve: no depth buffer, which leaves VRAM for
         * the right eye. (Not a ternary: an int argument makes citro3d's C3D_DEPTHTYPE mean "none".) */
        g.target = C3D_RenderTargetCreate(240, 400, GPU_RB_RGBA8, -1);
        g.targetR = C3D_RenderTargetCreate(240, 400, GPU_RB_RGBA8, -1);
    } else {
        g.target = C3D_RenderTargetCreate(240, 400, GPU_RB_RGBA8, GPU_RB_DEPTH24_STENCIL8);
    }
    if (!g.target) {
        plat_log("gfx: render target allocation failed");
        return 0;
    }
    C3D_RenderTargetSetOutput(g.target, GFX_TOP, GFX_LEFT, DISPLAY_FLAGS);
    if (g.targetR)
        C3D_RenderTargetSetOutput(g.targetR, GFX_TOP, GFX_RIGHT, DISPLAY_FLAGS);
#if GFX_SUPERSAMPLE
    /* The pillarbox bars are never drawn on again: clear the whole target once. */
    if (s3d.cfg) {
        C3D_RenderTargetClear(g.target, C3D_CLEAR_COLOR, 0x000000FFu, 0);
        if (g.targetR)
            C3D_RenderTargetClear(g.targetR, C3D_CLEAR_COLOR, 0x000000FFu, 0);
    } else {
        C3D_RenderTargetClear(g.target, C3D_CLEAR_ALL, 0x000000FFu, 0);
    }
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
    if (s3d.cfg && (!g.ss || !g.targetR)) {
        /* No SS (the 320x240 fallback draws on the top target and needs its depth) or no right eye: no stereo. */
        plat_log("gfx: stereo off: %s", g.ss ? "right-eye target failed" : "no supersample target");
        if (g.targetR)
            C3D_RenderTargetDelete(g.targetR);
        g.targetR = NULL;
        s3d.cfg = 0;
        if (!g.ss) {
            C3D_RenderTargetDelete(g.target);
            g.target = C3D_RenderTargetCreate(240, 400, GPU_RB_RGBA8, GPU_RB_DEPTH24_STENCIL8);
            if (!g.target) {
                plat_log("gfx: render target allocation failed");
                return 0;
            }
            C3D_RenderTargetSetOutput(g.target, GFX_TOP, GFX_LEFT, DISPLAY_FLAGS);
            C3D_RenderTargetClear(g.target, C3D_CLEAR_ALL, 0x000000FFu, 0);
        }
    }
    if (s3d.cfg) {
        s3d.rec = (StereoRec *)malloc(STEREO_CAP * sizeof(StereoRec));
        if (!s3d.rec) {
            plat_log("gfx: stereo off: no memory for the draw record");
            s3d.cfg = 0;
        }
    }
    if (s3d.cfg) {
        gfxSet3D(true); /* mono frames still swap without the right eye: libctru shows the left image to both */
        s3d.field = plat_config_dword("StereoField", 0) == 1;
        s3d.debug = plat_config_dword("StereoDebug", 0);
        s3d.sliderSet = plat_config_dword("StereoSlider", -1);
        if (s3d.sliderSet > 100)
            s3d.sliderSet = 100;
        s3d.strength = plat_config_dword("StereoStrength", 2);
        if (s3d.strength < 1 || s3d.strength > 3)
            s3d.strength = 2;
        plat_log("gfx: stereo on (registry Stereo=1): right-eye target, top target without depth, record %u entries "
                 "(%u bytes), fields %s, debug=%s, strength %s, slider %s%d, dump every %d",
                 (unsigned)STEREO_CAP, (unsigned)(STEREO_CAP * sizeof(StereoRec)), s3d.field ? "on" : "off",
                 s3d.debug == 1 ? "zero" : s3d.debug == 2 ? "noscene" : "none",
                 s3d.strength == 1 ? "low" : s3d.strength == 3 ? "high" : "normal",
                 s3d.sliderSet >= 0 ? "forced " : "hardware, now ",
                 s3d.sliderSet >= 0 ? s3d.sliderSet : (int)(osGet3DSliderState() * 100.0f + 0.5f), s3d.dump);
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
    g.uFloor = -1;
    if (s3d.cfg) {
        /* PORT(stereo): the eye shift's shader. Uniforms live in one table for every vertex shader, so its projection
         * must take the same registers as gfx.v.pica's (target_state sets it once for whichever program is bound). */
        g.dvlbS = DVLB_ParseFile((u32 *)gfx_stereo_shbin, gfx_stereo_shbin_size);
        if (g.dvlbS && R_SUCCEEDED(shaderProgramInit(&g.progS))) {
            g.progSUp = 1;
            if (R_SUCCEEDED(shaderProgramSetVsh(&g.progS, &g.dvlbS->DVLE[0]))) {
                g.uStereo = shaderInstanceGetUniformLocation(g.progS.vertexShader, "stereo");
                g.uEye = shaderInstanceGetUniformLocation(g.progS.vertexShader, "eye");
                g.uFloor = shaderInstanceGetUniformLocation(g.progS.vertexShader, "floor"); /* -1 if absent */
                if (shaderInstanceGetUniformLocation(g.progS.vertexShader, "projection") == g.uProj && g.uStereo >= 0
                    && g.uEye >= 0)
                    g.progSUp = 2;
            }
        }
        if (g.progSUp != 2) {
            plat_log("gfx: stereo off: the stereo shader failed (%d)", g.progSUp);
            s3d.cfg = 0;
        }
        /* PORT(stereo): the floor's parallax (fields), after the shader's floor bool is known; its memory is taken
         * only here (floor_alloc), so mono and Stereo=0 builds reserve none of it */
        s3d.floorCfg = s3d.cfg && s3d.field && plat_config_dword("StereoFloor", 1) == 1 && g.uFloor >= 0
                       && floor_alloc();
    }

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
    plat_log("gfx: Citro3D up, top screen 400x240, game area 320x240 centred%s; VRAM free %lu bytes",
             g.ss ? ", drawn at 640x480 and filtered down" : "", (unsigned long)vramSpaceFree());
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
        if (g.progSUp)
            shaderProgramFree(&g.progS);
        floor_free();
        if (g.dvlbS)
            DVLB_Free(g.dvlbS);
        g.progSUp = 0;
        g.dvlbS = NULL;
        if (!plat_shutting_down())
            C3D_RenderTargetDelete(g.target);
        if (g.targetR && !plat_shutting_down())
            C3D_RenderTargetDelete(g.targetR);
        g.targetR = NULL;
        free(s3d.rec);
        s3d.rec = NULL;
        s3d.cfg = 0;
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
    C3D_BindProgram(s3d.on ? &g.progS : &g.prog); /* PORT(stereo): only a stereo frame runs the eye shift */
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
        plat_log("gfx: pace=%s at start (%s)", pace.want ? "vblank" : "game",
                 pace.want ? "the default" : "registry value Pace=0");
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

static void stereo_replay(void);
static int stereo_cmd_fits(void);
static unsigned cmd_used_bytes(void);
static void stereo_frame_end(void);
#ifdef GFX_TRACE
static void stereo_dump(void);
#endif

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
#ifdef GFX_TRACE
    stereo_dump(); /* the top targets still hold the presented frame */
#endif
    g.inFrame = 1;
    g.frameNo++;
    g.drew = 0;
    g.ringIdx ^= 1;
    g.ringUsed = 0;
    g.curTarget = NULL;
    s3d.decided = s3d.on = s3d.mono = 0;
    s3d.n = 0;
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
    if (s3d.on)
        s3d.rtSwitches++; /* PORT(stereo) */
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

/* Filter the supersampled 640x480 screen down onto a top-screen target (g.target, or g.targetR for a stereo frame's
 * right eye): one textured quad with bilinear sampling. At exactly half scale every output pixel centre lies on a
 * texel corner, so this is a 2x2 box filter. */
static void resolve_screen(C3D_RenderTarget *dst)
{
    if (!g.ss)
        return;
    g.curTarget = NULL;
    g.resolving = 1;
    C3D_FrameDrawOn(dst);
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
        if (g.ss && s3d.on && !s3d.mono && !stereo_cmd_fits())
            s3d.mono = 1; /* PORT(stereo): the replay might overflow the command buffer (svcBreak): mono */
        if (g.ss && s3d.on && !s3d.mono) {
            s3d.frames++;
            resolve_screen(g.targetR); /* the live draws: the right eye */
            stereo_replay();           /* the record again, the left eye, into the SS */
            resolve_screen(g.target);
        } else if (g.ss) {
            resolve_screen(g.target); /* also leaves the top-screen target current for the UI pass */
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
        const unsigned before = s3d.cfg ? cmd_used_bytes() : 0;
        plat_ui_frame(g.bottom); /* last draw of the frame; gfxn_frame_begin restores top-screen state */
        if (s3d.cfg) {
            const unsigned ui = cmd_used_bytes() - before; /* PORT(stereo): stereo_cmd_fits keeps room for it */
            s3d.uiMax = ui > s3d.uiMax ? ui : s3d.uiMax;
        }
    }
    if (s3d.on && !s3d.mono) {
        const unsigned cmd = cmd_used_bytes();
        s3d.cmdMax = cmd > s3d.cmdMax ? cmd : s3d.cmdMax;
    }
    if (pace.on)
        pace_wait();
    pace.lastVb = C3D_FrameCounter(0);
#ifdef STEREO_MEASURE
    {
        u32 *cb, cbSize, cbOff; /* citro3d advances the buffer at every split: the frame's fill is what has gone and what is left */
        GPUCMD_GetBuffer(&cb, &cbSize, &cbOff);
        sm_present(cbSize, cbOff, (unsigned)(C3D_GetCmdBufUsage() * GFX_CMDBUF_BYTES));
    }
#endif
    {
        PERF_SCOPE(PLAT_PERF_FRAMEEND);
        C3D_FrameEnd(0);
    }
    g.inFrame = 0;
    stereo_frame_end();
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
        PERF_COUNT(PLAT_CTR_STATE, !s3d.replaying); /* PORT(stereo): the driver counters count the live pass only */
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
            PERF_COUNT(PLAT_CTR_TEXBIND, !s3d.replaying);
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

/* The painted form of a clear (a full-target quad at the far depth): for a clear after drawing started, which the GX
 * queue would run before the draws, and for a stereo frame's GX clears in the replay. */
static void clear_quad(int clearColor, int clearDepth, uint32_t argb, int w, int h, GfxnState *s, GfxnVertex q[4])
{
    memset(s, 0, sizeof(*s));
    s->zTest = 0;
    s->zWrite = clearDepth ? 1 : 0;
    s->cull = D3DCULL_NONE;
    s->texBlend = D3DTBLEND_MODULATE;
    const uint32_t col = clearColor ? (argb | 0xFF000000u) : 0xFF000000u;
    for (int i = 0; i < 4; i++) {
        q[i].x = (i & 1) ? (float)w : 0.0f;
        q[i].y = (i & 2) ? (float)h : 0.0f;
        q[i].z = 1.0f;
        q[i].w = 1.0f;
        q[i].argb = col;
        q[i].u = q[i].v = 0.0f;
    }
    if (!clearColor) {
        /* depth only: keep the colour by blending (ZERO, ONE) while the quad writes the far depth. */
        s->blend = 1;
        s->srcBlend = 1; /* ZERO */
        s->dstBlend = 2; /* ONE */
    }
}

static const uint16_t k_quad[6] = {0, 1, 2, 2, 1, 3};

/* PORT(stereo): one entry of the frame's record; a full record sends the frame mono. */
static StereoRec *stereo_rec(void)
{
    if (s3d.n >= STEREO_CAP) {
        s3d.mono = 1;
        s3d.overflow++;
        if (s3d.overflow <= 8 || s3d.overflow % 600 == 0)
            plat_log("gfx: stereo record full (%u entries): frame %u is mono (overflow %u)", (unsigned)STEREO_CAP,
                 g.frameNo, s3d.overflow);
        return NULL;
    }
    StereoRec *e = &s3d.rec[s3d.n++];
    e->layer = 1; /* clears never shift; a draw sets its own */
    e->clearBits = 0;
    e->pad = 0;
    e->argb = 0;
    e->par = NULL;
    return e;
}

static void stereo_record_draw(const GfxnState *st, Vtx *vb, uint16_t *ib, unsigned n, int layer,
                               const float *par = NULL)
{
    StereoRec *e = stereo_rec();
    if (!e)
        return;
    e->layer = (uint8_t)layer;
    e->par = par;
    e->s = *st;
    e->vb = vb;
    e->ib = ib;
    e->n = n;
    e->kind = REC_DRAW;
    if (st->tex)
        st->tex->sampled = g.frameNo;
}

/* A GX clear of the base target: the live pass keeps the GX fill (it runs before the frame's draws); the replay
 * paints it, so its quad goes into the ring now. */
static void stereo_record_clear(int clearColor, int clearDepth, uint32_t argb, int kind)
{
    GfxnState s;
    GfxnVertex q[4];
    clear_quad(clearColor, clearDepth, argb, GFXN_SCREEN_W, GFXN_SCREEN_H, &s, q);
    Vtx *vb = (Vtx *)ring_alloc(4 * sizeof(Vtx));
    uint16_t *ib = (uint16_t *)ring_alloc(sizeof k_quad);
    if (!vb || !ib) {
        s3d.mono = 1;
        s3d.overflow++;
        return;
    }
    for (int i = 0; i < 4; i++)
        fill_vtx(&vb[i], &q[i], NULL);
    memcpy(ib, k_quad, sizeof k_quad);
    StereoRec *e = stereo_rec();
    if (!e)
        return;
    e->s = s;
    e->vb = vb;
    e->ib = ib;
    e->n = 6;
    e->kind = (uint8_t)kind;
    s3d.clears++;
    e->clearBits = (uint8_t)((clearColor ? 1 : 0) | (clearDepth ? 2 : 0));
    e->argb = argb;
}

/* PORT(stereo): the eye shift (docs/stereo.md "Depth"). A point at z/w = z sits D(z) = s * clamp(K*(z - zc), -Dn, +Df)
 * top-screen pixels deeper than the screen (D = right eye's x minus left eye's x; D > 0 is behind the screen), with
 * s = slider * strength (0.5, 1, 1.5). Stage 5.0's battle numbers: zc 0.965 (the scene's area-weighted p25, so about
 * three quarters of it sits behind the screen), K = Df / (0.995 - zc) since z/w reaches only 0.995, Df 8, Dn 4.
 * Fields (StereoField=1 only): zc 0.935, Df 4, Dn 0 (nothing in front). A background tile's z is its own projected
 * depth on the models' scale (layer 1 at 0.9997, so the base layer lands at +Df with the backdrop). The shader
 * moves each eye by half of D, one game pixel per top-screen pixel of D. StereoDebug=1 sets s to 0 (zero disparity). */
static void stereo_uniforms(void)
{
    const int field = s3d.want == 2;
    s3d.zc = field ? 0.935f : 0.965f;
    s3d.df = field ? 4.0f : 8.0f;
    s3d.dn = field ? 0.0f : 4.0f;
    s3d.k = s3d.df / (0.995f - s3d.zc);
    s3d.s = s3d.debug == 1 ? 0.0f : (float)s3d.slider / 100.0f * (float)s3d.strength * 0.5f;
    C3D_BindProgram(&g.progS);
    C3D_FVUnifSet(GPU_VERTEX_SHADER, g.uStereo, s3d.k, -s3d.k * s3d.zc, -s3d.dn, s3d.df);
    s3d.eyeCur = 1e30f; /* citro2d's UI pass shares the uniform table: set the eye at the first draw */
}

/* The eye uniform for the next draw: -s left (the replay), +s right (the live pass), 0 flat. Its y and z replace the
 * vertex's z/w with y * z/w + z (gfx_stereo.v.pica): (1, 0) keeps it; a halo fill copy (fill = 1) gets (0,
 * STEREO_FILL_Z), which moves it with the base layer and puts it just in front of the base layer in the depth test. */
static void stereo_eye(float x, int fill = 0)
{
    if (x != s3d.eyeCur || fill != s3d.eyeFill) {
        C3D_FVUnifSet(GPU_VERTEX_SHADER, g.uEye, x, fill ? 0.0f : 1.0f, fill ? STEREO_FILL_Z : 0.0f, 0.0f);
        s3d.eyeCur = x;
        s3d.eyeFill = fill;
    }
}

/* 1 when a base draw of a stereo frame sits at zero parallax: inside a plat_gfx_layer bracket, or untagged and caught
 * by one of the driver's two rules:
 * - screen overlay: w = 1 and one z at or below 0.1 at every vertex. In battles: the screen-sized effect overlays
 *   at z = 0, the damage numbers and target marker (BattleFx_SubmitScreenTexturedQuad, z = 0.1) and the banner strip
 *   at the top (z = 0.01; it is drawn outside the UI pass loop). Scene geometry is projected (w != 1), and Stage 5.0
 *   found no scene draw at w = 1 below z = 0.9 in battles;
 * - full viewport, for a quad (at most 4 vertices, not a line or point): it spans its clip's whole width and at least
 *   60% of its height (fades, flashes, tints, painted clears; shifted, they would leave an unflashed strip).
 * A draw left in the scene with w = 1 and one z at every vertex counts as untagged (a review aid: UI outside the
 * brackets would show up there). Called after apply_clip, so g.scissor holds the draw's clip. */
static int stereo_layer(const GfxnVertex *v, int nv, int quadOk)
{
    if (s3d.layer) {
        s3d.flatBracket++;
        return 1;
    }
    int screen = 1;
    for (int i = 0; i < nv && screen; i++)
        screen = v[i].w == 1.0f && v[i].z == v[0].z;
    if (screen && v[0].z <= 0.1f) {
        s3d.flatOverlay++;
        return 1;
    }
    if (!quadOk || nv > 4) {
        s3d.untagged += screen;
        return 0;
    }
    float x0 = 1e30f, y0 = 1e30f, x1 = -1e30f, y1 = -1e30f;
    for (int i = 0; i < nv; i++) {
        const float w = v[i].w;
        if (!(w > 0.0f))
            return 0;
        const float x = v[i].x / w, y = v[i].y / w;
        x0 = x < x0 ? x : x0;
        x1 = x > x1 ? x : x1;
        y0 = y < y0 ? y : y0;
        y1 = y > y1 ? y : y1;
    }
    const float cx0 = g.scissor[0] ? (float)g.scissor[1] : 0.0f, cy0 = g.scissor[0] ? (float)g.scissor[2] : 0.0f;
    const float cx1 = g.scissor[0] ? (float)g.scissor[3] : (float)GFXN_SCREEN_W;
    const float cy1 = g.scissor[0] ? (float)g.scissor[4] : (float)GFXN_SCREEN_H;
    const float hy = (y1 < cy1 ? y1 : cy1) - (y0 > cy0 ? y0 : cy0);
    if (x0 <= cx0 && x1 >= cx1 && hy >= 0.6f * (cy1 - cy0)) {
        s3d.flatFull++;
        return 1;
    }
    s3d.untagged += screen;
    return 0;
}

/* PORT(stereo): the decomp brackets its UI with plat_gfx_layer(1) ... plat_gfx_layer(0) (platform.h). */
extern "C" void plat_gfx_layer(int flat)
{
    s3d.layer = flat ? 1 : 0;
}

/* PORT(stereo): halo fill (docs/stereo.md, "Fields"). A layer-2 tile is an alpha-tested cut-out over the base layer,
 * and the two move by different amounts, so each eye uncovers a strip of the base layer along the cut-out's edges,
 * where the base layer holds pixels that a mono frame never shows (md1stin: pure green). Field_RenderModels brackets
 * its opaque background pages with plat_gfx_stereo_fill(1) ... (0); in a stereo frame, each draw inside the bracket
 * is drawn a second time first, at the base layer's shift and just in front of it (STEREO_FILL_Z), with only the
 * triangles that sit nearer than the far clamp (the ones that move differently from the base layer). The strip then
 * shows the tile's own pixels. The copy tests depth (less), so it lands only on the base layer or the clear, and
 * every real tile and model covers it. */
extern "C" void plat_gfx_stereo_fill(int on)
{
    s3d.fill = on ? 1 : 0;
}

/* PORT(stereo): the field floor's parallax (docs/stereo.md "Fields"). The base layer (layer 1, which holds the floor)
 * draws at the constant z 0.9997, so its own z would put the floor at the backdrop (+Df). Field_RenderModels hands the
 * driver the field's walkmesh projected to the screen (plat_gfx_stereo_floor, new triangles only when the camera, the
 * projection or the walkmesh changed), and in a stereo field frame each base-layer vertex (w = 1, z = 0.9997) takes
 * the walkmesh's z/w at its screen position as its parallax depth, in a second vertex buffer that only these draws
 * load (gfx_stereo.v.pica's floor bool). The depth test keeps 0.9997. A vertex off the walkmesh keeps 0.9997 (+Df);
 * where the walkmesh overlaps itself on the screen, the nearest triangle counts. The value depends on the screen
 * position alone (memoized per walkmesh set), so neighbouring tiles' shared corners get the same parallax. */
#define FLOOR_Z 0.9997f /* the base layer's z (Field_DrawBackgroundLayer1, ad_tile.cpp) */
#define FLOOR_TRIS 4096
#define FLOOR_CELL 32.0f /* the triangle buckets: 32x32 game-pixel cells over x -128..767, y -128..607 */
#define FLOOR_GX0 (-128.0f)
#define FLOOR_GY0 (-128.0f)
#define FLOOR_GW 28
#define FLOOR_GH 23
#define FLOOR_REFS 32768
#define FLOOR_MEMO 4096 /* 1024 sets of 4 (a table with one slot per hash thrashed: about 65 recomputed per frame) */
typedef struct FloorTri {
    float x2, y2, a, b, c, d; /* barycentric weights of corners 0 and 1: a*(x-x2) + b*(y-y2), c*(x-x2) + d*(y-y2) */
    float z0, z1, z2;
    float gy;     /* dz/dy, z/w per game pixel down the screen: the extension below the walkmesh continues it */
    uint32_t src; /* the triangle in the game's buffer (its corners, for the extension's column test) */
} FloorTri;
typedef struct FloorMemo {
    uint32_t x, y, gen;
    float z;
} FloorMemo;
/* The floor's memory (about 450 KB) is taken by floor_alloc only when the floor's parallax is configured (Stereo=1,
 * StereoField=1, StereoFloor not 0) and freed by gfxn_exit, so mono and Stereo=0 builds reserve none of it. */
static struct {
    int have;      /* this stereo field frame has a walkmesh */
    unsigned n, gen, refFull, memoTick;
    float ox, oy;  /* this frame's screen offset from where the triangles were projected (a scroll; see below) */
    float *src;    /* FLOOR_TRIS * 9 floats: the game writes the projected walkmesh here (plat_gfx_stereo_floor_tris) */
    FloorTri *tri;
    uint8_t (*span)[4];  /* each triangle's cell range: x0, y0, x1, y1 */
    uint16_t *cell;      /* FLOOR_GW * FLOOR_GH + 1: each cell's first entry in ref */
    uint16_t *cnt;       /* FLOOR_GW * FLOOR_GH: scratch */
    uint16_t *ref;       /* FLOOR_REFS */
    FloorMemo *memo;     /* FLOOR_MEMO */
    void *block;
} fl;
#ifdef PERF_DETAIL
/* The floor's cost (PERF_DETAIL): ticks in the game's projection (from plat_gfx_stereo_floor_wanted to
 * plat_gfx_stereo_floor), the buckets, and the per-vertex lookups (floor_par), logged every 300 floor frames. */
static struct {
    uint64_t want, proj, bucket, lookup, projMax, bucketMax;
    unsigned frames, sets, shifts, lookups, misses;
} flc;
#endif

static int floor_alloc(void)
{
    const size_t szSrc = sizeof(float) * FLOOR_TRIS * 9, szTri = sizeof(FloorTri) * FLOOR_TRIS;
    const size_t szSpan = 4u * FLOOR_TRIS, szMemo = sizeof(FloorMemo) * FLOOR_MEMO;
    const size_t szCell = 2u * (FLOOR_GW * FLOOR_GH + 1), szCnt = 2u * FLOOR_GW * FLOOR_GH, szRef = 2u * FLOOR_REFS;
    const size_t total = szSrc + szTri + szMemo + szSpan + szCell + szCnt + szRef;
    uint8_t *m = (uint8_t *)malloc(total);
    if (!m) {
        plat_log("gfx: stereo floor: no memory for %u bytes: the floor stays at the backdrop", (unsigned)total);
        return 0;
    }
    memset(m, 0, total);
    fl.block = m;
    fl.src = (float *)m;
    m += szSrc;
    fl.tri = (FloorTri *)m;
    m += szTri;
    fl.memo = (FloorMemo *)m;
    m += szMemo;
    fl.span = (uint8_t(*)[4])m;
    m += szSpan;
    fl.cell = (uint16_t *)m;
    m += szCell;
    fl.cnt = (uint16_t *)m;
    m += szCnt;
    fl.ref = (uint16_t *)m;
    plat_log("gfx: stereo floor: %u bytes for the walkmesh (room for %u triangles)", (unsigned)total,
             (unsigned)FLOOR_TRIS);
    return 1;
}

static void floor_free(void)
{
    free(fl.block);
    memset(&fl, 0, sizeof fl);
}

extern "C" int plat_gfx_stereo_floor_wanted(void)
{
    const int w = s3d.on && s3d.want == 2 && s3d.floorCfg;
#ifdef PERF_DETAIL
    if (w)
        flc.want = svcGetSystemTick();
#endif
    return w;
}

extern "C" float *plat_gfx_stereo_floor_tris(int *cap)
{
    *cap = fl.block ? FLOOR_TRIS : 0;
    return fl.block ? fl.src : NULL;
}

extern "C" void plat_gfx_stereo_floor(int n, int changed, const float *shift)
{
    if (!(s3d.on && s3d.want == 2 && s3d.floorCfg) || !fl.block)
        return; /* (not plat_gfx_stereo_floor_wanted: that restarts the projection's clock) */
#ifdef PERF_DETAIL
    const uint64_t t0 = svcGetSystemTick();
    if (flc.want) {
        flc.proj += t0 - flc.want;
        flc.projMax = t0 - flc.want > flc.projMax ? t0 - flc.want : flc.projMax;
    }
    flc.frames++;
#endif
    const float ox = shift ? shift[0] : 0.0f, oy = shift ? shift[1] : 0.0f;
    if (!changed && fl.gen && (ox != fl.ox || oy != fl.oy)) {
        s3d.floorShifts++;
#ifdef PERF_DETAIL
        flc.shifts++;
#endif
    }
    fl.ox = ox;
    fl.oy = oy;
    if (changed || !fl.gen) {
        fl.gen++; /* drops every memoized value */
        fl.n = 0;
        s3d.floorSets++;
#ifdef PERF_DETAIL
        flc.sets++;
#endif
        uint16_t *cnt = fl.cnt;
        memset(cnt, 0, 2u * FLOOR_GW * FLOOR_GH);
        unsigned refs = 0;
        const float *t = fl.src;
        n = n < FLOOR_TRIS ? n : FLOOR_TRIS;
        for (int i = 0; i < n && fl.n < FLOOR_TRIS; i++) {
            const float *q = t + i * 9;
            const float x0 = q[0], y0 = q[1], x1 = q[3], y1 = q[4], x2 = q[6], y2 = q[7];
            const float det = (y1 - y2) * (x0 - x2) + (x2 - x1) * (y0 - y2);
            if (!(fabsf(det) > 1e-3f))
                continue; /* edge-on to the camera */
            const float bx0 = fminf(x0, fminf(x1, x2)), bx1 = fmaxf(x0, fmaxf(x1, x2));
            const float by0 = fminf(y0, fminf(y1, y2)), by1 = fmaxf(y0, fmaxf(y1, y2));
            int c0 = (int)floorf((bx0 - FLOOR_GX0) / FLOOR_CELL), c1 = (int)floorf((bx1 - FLOOR_GX0) / FLOOR_CELL);
            int r0 = (int)floorf((by0 - FLOOR_GY0) / FLOOR_CELL), r1 = (int)floorf((by1 - FLOOR_GY0) / FLOOR_CELL);
            if (c1 < 0 || r1 < 0 || c0 >= FLOOR_GW || r0 >= FLOOR_GH)
                continue; /* off the grid */
            c0 = c0 < 0 ? 0 : c0;
            r0 = r0 < 0 ? 0 : r0;
            c1 = c1 >= FLOOR_GW ? FLOOR_GW - 1 : c1;
            r1 = r1 >= FLOOR_GH ? FLOOR_GH - 1 : r1;
            FloorTri *f = &fl.tri[fl.n];
            f->x2 = x2;
            f->y2 = y2;
            f->a = (y1 - y2) / det;
            f->b = (x2 - x1) / det;
            f->c = (y2 - y0) / det;
            f->d = (x0 - x2) / det;
            f->z0 = q[2];
            f->z1 = q[5];
            f->z2 = q[8];
            f->gy = f->b * (q[2] - q[8]) + f->d * (q[5] - q[8]);
            f->src = (uint32_t)i;
            fl.span[fl.n][0] = (uint8_t)c0;
            fl.span[fl.n][1] = (uint8_t)r0;
            fl.span[fl.n][2] = (uint8_t)c1;
            fl.span[fl.n][3] = (uint8_t)r1;
            for (int r = r0; r <= r1; r++)
                for (int c = c0; c <= c1; c++)
                    cnt[r * FLOOR_GW + c]++;
            refs += (unsigned)((c1 - c0 + 1) * (r1 - r0 + 1));
            fl.n++;
        }
        if (refs > FLOOR_REFS) {
            if (fl.refFull++ < 4)
                plat_log("gfx: stereo floor: %u cell entries (room for %u): this floor stays at the backdrop", refs,
                         (unsigned)FLOOR_REFS);
            fl.n = 0;
            refs = 0;
            memset(cnt, 0, 2u * FLOOR_GW * FLOOR_GH);
        }
        unsigned at = 0;
        for (int c = 0; c < FLOOR_GW * FLOOR_GH; c++) {
            fl.cell[c] = (uint16_t)at;
            at += cnt[c];
            cnt[c] = fl.cell[c];
        }
        fl.cell[FLOOR_GW * FLOOR_GH] = (uint16_t)at;
        for (unsigned i = 0; i < fl.n; i++)
            for (int r = fl.span[i][1]; r <= fl.span[i][3]; r++)
                for (int c = fl.span[i][0]; c <= fl.span[i][2]; c++)
                    fl.ref[cnt[r * FLOOR_GW + c]++] = (uint16_t)i;
    }
    fl.have = fl.n > 0;
#ifdef PERF_DETAIL
    const uint64_t t1 = svcGetSystemTick();
    flc.bucket += t1 - t0;
    flc.bucketMax = t1 - t0 > flc.bucketMax ? t1 - t0 : flc.bucketMax;
    flc.want = 0;
    if (flc.frames >= 300 || (flc.frames >= 30 && flc.sets + flc.shifts >= 15)) { /* a scroll: every second */
        const double ms = 1000.0 / (double)SYSCLOCK_ARM11 / (double)flc.frames;
        const uint64_t now = osGetTime() / 1000u;
        plat_log("gfx: stereo floor cost (PERF_DETAIL, wall %02u:%02u:%02u): %u field frames, %u projections, %u scroll "
                 "shifts; per frame: projection %.3f ms (max %.3f), buckets %.3f ms (max %.3f), lookups %.3f ms (%u, "
                 "%u computed)",
                 (unsigned)(now / 3600u % 24u), (unsigned)(now / 60u % 60u), (unsigned)(now % 60u), flc.frames, flc.sets,
                 flc.shifts, (double)flc.proj * ms, (double)flc.projMax * 1000.0 / (double)SYSCLOCK_ARM11,
                 (double)flc.bucket * ms, (double)flc.bucketMax * 1000.0 / (double)SYSCLOCK_ARM11,
                 (double)flc.lookup * ms, flc.lookups, flc.misses);
        memset(&flc, 0, sizeof flc);
    }
#endif
}

/* The walkmesh's z/w at a point in the triangles' screen space: the nearest triangle under it, else 1e30. */
static float floor_mesh(float x, float y)
{
    float best = 1e30f;
    const int cx = (int)floorf((x - FLOOR_GX0) / FLOOR_CELL), cy = (int)floorf((y - FLOOR_GY0) / FLOOR_CELL);
    if (cx >= 0 && cx < FLOOR_GW && cy >= 0 && cy < FLOOR_GH) {
        const unsigned c = (unsigned)(cy * FLOOR_GW + cx);
        for (unsigned r = fl.cell[c]; r < fl.cell[c + 1]; r++) {
            const FloorTri *f = &fl.tri[fl.ref[r]];
            const float dx = x - f->x2, dy = y - f->y2;
            const float l0 = f->a * dx + f->b * dy, l1 = f->c * dx + f->d * dy, l2 = 1.0f - l0 - l1;
            if (l0 >= -1e-4f && l1 >= -1e-4f && l2 >= -1e-4f) {
                const float z = l0 * f->z0 + l1 * f->z1 + l2 * f->z2;
                best = z < best ? z : best;
            }
        }
    }
    return best;
}

/* Off the walkmesh: the floor below it in the same screen column (docs/stereo.md "Floor depth"). The walkmesh's
 * lowest point above (x, y) in the column x (the vertical line through the point, searched in the buckets from the
 * point's cell upward) gives its z/w there, and the floor continues down from it with that triangle's own gradient
 * dz/dy (z/w is affine on the screen over a flat triangle, so this extends its plane), never farther than that point
 * (a gradient that grows farther downward counts as 0), and never nearer than the clamp (-Dn). Nothing above: FLOOR_Z
 * (+Df), the backdrop. So no floor point lies behind the walkmesh above it in its column. */
static float floor_ext(float x, float y)
{
    const int cx = (int)floorf((x - FLOOR_GX0) / FLOOR_CELL);
    int cy = (int)floorf((y - FLOOR_GY0) / FLOOR_CELL);
    if (cx < 0 || cx >= FLOOR_GW || cy < 0)
        return FLOOR_Z;
    cy = cy >= FLOOR_GH ? FLOOR_GH - 1 : cy;
    float bestY = -1e30f, bestZ = FLOOR_Z, bestG = 0.0f;
    for (int r = cy; r >= 0; r--) {
        const unsigned c = (unsigned)(r * FLOOR_GW + cx);
        for (unsigned k = fl.cell[c]; k < fl.cell[c + 1]; k++) {
            const FloorTri *f = &fl.tri[fl.ref[k]];
            const float *q = fl.src + f->src * 9;
            float ya = 1e30f, yb = -1e30f;
            for (int e = 0; e < 3; e++) {
                const float xa = q[e * 3], yA = q[e * 3 + 1], xb = q[(e + 1) % 3 * 3], yB = q[(e + 1) % 3 * 3 + 1];
                if (x < fminf(xa, xb) || x > fmaxf(xa, xb))
                    continue;
                if (xa == xb) {
                    ya = fminf(ya, fminf(yA, yB));
                    yb = fmaxf(yb, fmaxf(yA, yB));
                } else {
                    const float yy = yA + (x - xa) * (yB - yA) / (xb - xa);
                    ya = fminf(ya, yy);
                    yb = fmaxf(yb, yy);
                }
            }
            if (yb < -1e29f || ya > y)
                continue; /* the column misses it, or it lies below the point */
            yb = yb > y ? y : yb;
            if (yb > bestY) {
                const float dx = x - f->x2, dy = yb - f->y2;
                const float l0 = f->a * dx + f->b * dy, l1 = f->c * dx + f->d * dy;
                bestY = yb;
                bestZ = l0 * f->z0 + l1 * f->z1 + (1.0f - l0 - l1) * f->z2;
                bestG = f->gy;
            }
        }
        if (bestY >= FLOOR_GY0 + (float)r * FLOOR_CELL)
            break; /* a lower point would have been in this row or below */
    }
    if (bestY < -1e29f)
        return FLOOR_Z;
    float z = bestZ + (bestG < 0.0f ? bestG : 0.0f) * (y - bestY);
    const float zmin = s3d.zc - s3d.dn / s3d.k;
    z = z < zmin ? zmin : z;
    return z > FLOOR_Z ? FLOOR_Z : z;
}

/* The base layer's parallax z/w at a screen point: the walkmesh under it, else its extension (floor_ext). Memoized
 * per point in the triangles' space, so a scroll that only moves the walkmesh (fl.ox, fl.oy) keeps the values, and
 * neighbouring tiles' shared corners get the same value. */
static float floor_val(float x, float y)
{
    x -= fl.ox;
    y -= fl.oy;
    uint32_t xb, yb;
    memcpy(&xb, &x, 4);
    memcpy(&yb, &y, 4);
    const unsigned h = (((xb * 2654435761u) ^ (yb * 2246822519u)) >> 20) & (FLOOR_MEMO / 4 - 1);
    FloorMemo *set = &fl.memo[h * 4];
    int victim = -1;
    for (int i = 0; i < 4; i++) {
        if (set[i].gen == fl.gen && set[i].x == xb && set[i].y == yb)
            return set[i].z;
        if (victim < 0 && set[i].gen != fl.gen)
            victim = i;
    }
    FloorMemo &m = set[victim >= 0 ? victim : (int)(fl.memoTick++ & 3u)];
#ifdef PERF_DETAIL
    flc.misses++;
#endif
    const float z = floor_mesh(x, y);
    m.x = xb;
    m.y = yb;
    m.gen = fl.gen;
    m.z = z < 1e30f ? z : floor_ext(x, y);
    return m.z;
}

/* A draw's parallax buffer, in the ring: base-layer vertices (or, with base, every vertex: a halo fill copy moves
 * with the base layer under it) get floor_val; the others their own z/w, which the shader would have used. Null when
 * the draw has no base-layer vertex. */
static const float *floor_par(const GfxnVertex *v, int nv, int base)
{
    int any = base;
    for (int i = 0; i < nv && !any; i++)
        any = v[i].w == 1.0f && v[i].z == FLOOR_Z;
    if (!any)
        return NULL;
    float *p = (float *)ring_alloc((unsigned)nv * 4u);
    if (!p)
        return NULL;
#ifdef PERF_DETAIL
    const uint64_t t0 = svcGetSystemTick();
#endif
    unsigned nb = 0;
    for (int i = 0; i < nv; i++) {
        const GfxnVertex *q = &v[i];
        const int bl = q->w == 1.0f && q->z == FLOOR_Z;
        if (bl || base) {
            const float w = q->w > 0.0f ? q->w : 1.0f;
            p[i] = floor_val(q->x / w, q->y / w);
            nb += (unsigned)bl;
        } else {
            p[i] = q->w > 0.0f ? q->z / q->w : q->z;
        }
    }
#ifdef PERF_DETAIL
    flc.lookup += svcGetSystemTick() - t0;
    flc.lookups += (unsigned)nv;
#endif
    if (!base) {
        s3d.floorDraws++;
        s3d.floorVerts += nb;
    }
    return p;
}

/* The attribute layout: the floor's adds v3 (the parallax buffer) and sets the shader's floor bool. */
static void floor_attrs(int on)
{
    C3D_AttrInfo *attrs = C3D_GetAttrInfo();
    AttrInfo_Init(attrs);
    AttrInfo_AddLoader(attrs, 0, GPU_FLOAT, 4);
    AttrInfo_AddLoader(attrs, 1, GPU_FLOAT, 2);
    AttrInfo_AddLoader(attrs, 2, GPU_UNSIGNED_BYTE, 4);
    if (on)
        AttrInfo_AddLoader(attrs, 3, GPU_FLOAT, 1);
    C3D_BoolUnifSet(GPU_VERTEX_SHADER, g.uFloor, on != 0);
}

/* One draw from the ring; par (floor_par) loads the parallax buffer for it and puts the layout back after. */
static void draw_vb(const Vtx *vb, const float *par, unsigned n, const uint16_t *ib)
{
    if (par)
        floor_attrs(1);
    /* C3D_GetBufInfo marks the buffer config dirty: call it per draw, or every draw reuses the first draw's
     * vertex buffer (the first replay drew one smeared gradient this way). */
    C3D_BufInfo *bufs = C3D_GetBufInfo();
    BufInfo_Init(bufs);
    BufInfo_Add(bufs, vb, sizeof(Vtx), 3, 0x210);
    if (par)
        BufInfo_Add(bufs, par, 4, 1, 0x3);
    C3D_DrawElements(GPU_TRIANGLES, (int)n, C3D_UNSIGNED_SHORT, ib);
    if (par)
        floor_attrs(0);
}

/* D(z) / s for the floor's fill test. */
static float floor_d(float z)
{
    const float t = s3d.k * (z - s3d.zc);
    return t < -s3d.dn ? -s3d.dn : t > s3d.df ? s3d.df : t;
}

/* The fill copy of a base draw of a stereo frame (stereo_fill above): its triangles nearer than the far clamp go into
 * a new index list in the ring, drawn with the right eye's shift and recorded (REC_FILL) for the left. Called before
 * the draw itself; st is the draw's state, ib its index list (into v, triangles only). */
static void stereo_fill_copy(const GfxnState *st, const GfxnVertex *v, int nv, Vtx *vb, const uint16_t *ib,
                             unsigned n)
{
    const float zfar = s3d.zc + s3d.df / s3d.k; /* nearer than this, a vertex moves less than the base layer */
    /* With the floor's parallax, the base layer under a tile moves by floor_val there, not by +Df: a copy moves with
     * it (bp) and takes the triangles whose shift differs from the base layer's at some vertex, not base-layer ones. */
    float *bp = fl.have ? (float *)ring_alloc((unsigned)nv * 4u) : NULL;
    uint16_t *fib = (uint16_t *)ring_alloc(n * 2);
    if (!fib)
        return;
#ifdef PERF_DETAIL
    const uint64_t t0 = svcGetSystemTick();
#endif
    /* bp is filled lazily: only the vertices of the triangles tested below get floor_val (a first build computed every
     * vertex of the draw, about 2,000 lookups per frame, most of them base-layer triangles that are never copied);
     * the copy's index list only references tested vertices */
    for (int i = 0; bp && i < nv; i++)
        bp[i] = -1.0f;
    unsigned nf = 0;
    for (unsigned i = 0; i + 3 <= n; i += 3) {
        int near = 0;
        if (bp && v[ib[i]].w == 1.0f && v[ib[i]].z == FLOOR_Z)
            continue;
        /* a triangle at or behind the copy's z (a layer-2 tile with z in [0.9996, 0.9997)) would lose the depth test
         * to its own copy: it moves with the base layer anyway, so it needs none */
        int behind = 0;
        for (int c = 0; c < 3; c++) {
            const GfxnVertex *p = &v[ib[i + c]];
            behind |= !(p->w > 0.0f) || p->z / p->w >= STEREO_FILL_Z;
        }
        if (behind)
            continue;
        for (int c = 0; c < 3; c++) {
            const GfxnVertex *p = &v[ib[i + c]];
            if (bp) {
                float *b = &bp[ib[i + c]];
                if (*b < 0.0f)
                    *b = floor_val(p->x / p->w, p->y / p->w); /* w > 0: behind above */
                near |= fabsf(floor_d(p->z / p->w) - floor_d(*b)) > 1.0f / 64.0f;
            } else
                near |= p->w > 0.0f && p->z / p->w < zfar;
        }
        if (near) {
            fib[nf++] = ib[i];
            fib[nf++] = ib[i + 1];
            fib[nf++] = ib[i + 2];
        }
    }
#ifdef PERF_DETAIL
    if (bp)
        flc.lookup += svcGetSystemTick() - t0;
#endif
    if (!nf)
        return;
    GfxnState fs = *st;
    fs.zTest = 1;
    fs.zWrite = 1;
    fs.zFunc = D3DCMP_LESS;
    apply_state(&fs);
    stereo_eye(s3d.s, 1);
    draw_vb(vb, bp, nf, fib);
    s3d.fills++;
    s3d.fillTris += nf / 3;
    if (!s3d.mono) {
        const unsigned at = s3d.n;
        stereo_record_draw(&fs, vb, fib, nf, 0, bp);
        if (s3d.n > at)
            s3d.rec[at].kind = REC_FILL;
    }
}

#ifdef GFX_TRACE
/* StereoDump's disparity probes: the largest opaque, textured scene draws of the frame whose expected D varies by at
 * most a pixel over their vertices (the probe's D is the middle of that range), with their box in top-screen pixels (x 40..359 is the game area) and D. */
#define STEREO_PROBES 8
static struct {
    unsigned frame, n;
    int box[STEREO_PROBES][4];
    float d[STEREO_PROBES];
    unsigned area[STEREO_PROBES];
} s3dProbe;

/* Fields: a page batch mixes tiles at several depths, and a cut-out tile hides the base layer under it, so a whole
 * draw makes a poor probe. A field probe is a run of consecutive triangles of one draw whose D stays within 0.5 px.
 * It is kept when it is opaque, at least 10x10 top-screen pixels, and nearer runs and flat draws cover at most a
 * fifth of its box. They are picked per band, largest first: 3 at the far clamp (s*Df: the base layer and the
 * backdrop), 2 at the screen plane (the front tiles), 3 between (mid-depth tiles, models). */
#define STEREO_RUNS 1536
static struct {
    int16_t box[4];
    float d, z;
    int cand;
} s3dRun[STEREO_RUNS];

static void stereo_probes_field(void)
{
    unsigned nr = 0;
    s3dProbe.n = 0;
    s3dProbe.frame = g.frameNo;
    for (unsigned i = 0; i < s3d.n && nr < STEREO_RUNS; i++) {
        const StereoRec *e = &s3d.rec[i];
        if (e->kind != REC_DRAW || !e->n)
            continue;
        const int16_t *c = e->s.clip;
        const int on = c[2] > 0 && c[3] > 0;
        const float cx0 = on ? (float)c[0] : 0.0f, cy0 = on ? (float)c[1] : 0.0f;
        const float cx1 = on ? (float)(c[0] + c[2]) : (float)GFXN_SCREEN_W, cy1 = on ? (float)(c[1] + c[3]) : (float)GFXN_SCREEN_H;
        unsigned j = 0;
        while (j + 3 <= e->n && nr < STEREO_RUNS) {
            float x0 = 1e30f, y0 = 1e30f, x1 = -1e30f, y1 = -1e30f, d0 = 1e30f, d1 = -1e30f, z0 = 1e30f;
            unsigned k = j;
            for (; k + 3 <= e->n; k += 3) {
                float tx0 = 1e30f, ty0 = 1e30f, tx1 = -1e30f, ty1 = -1e30f, td0 = 1e30f, td1 = -1e30f, tz = 1e30f;
                unsigned m;
                for (m = k; m < k + 3; m++) {
                    const Vtx *p = &e->vb[e->ib[m]];
                    if (!(p->w > 0.0f))
                        break;
                    const float x = p->x / p->w, y = p->y / p->w, z = p->z / p->w;
                    float t = s3d.k * ((e->par ? e->par[e->ib[m]] : z) - s3d.zc); /* the floor's parallax */
                    t = t < -s3d.dn ? -s3d.dn : t > s3d.df ? s3d.df : t;
                    const float d = s3d.s * t;
                    tx0 = x < tx0 ? x : tx0;
                    tx1 = x > tx1 ? x : tx1;
                    ty0 = y < ty0 ? y : ty0;
                    ty1 = y > ty1 ? y : ty1;
                    td0 = d < td0 ? d : td0;
                    td1 = d > td1 ? d : td1;
                    tz = z < tz ? z : tz;
                }
                if (m < k + 3 || (k > j && (td1 > d1 ? td1 : d1) - (td0 < d0 ? td0 : d0) > 0.5f))
                    break;
                x0 = tx0 < x0 ? tx0 : x0;
                y0 = ty0 < y0 ? ty0 : y0;
                x1 = tx1 > x1 ? tx1 : x1;
                y1 = ty1 > y1 ? ty1 : y1;
                d0 = td0 < d0 ? td0 : d0;
                d1 = td1 > d1 ? td1 : d1;
                z0 = tz < z0 ? tz : z0;
            }
            if (k == j) {
                j += 3; /* a triangle at w <= 0 */
                continue;
            }
            j = k;
            x0 = x0 > cx0 ? x0 : cx0;
            y0 = y0 > cy0 ? y0 : cy0;
            x1 = x1 < cx1 ? x1 : cx1;
            y1 = y1 < cy1 ? y1 : cy1;
            if (x1 <= x0 || y1 <= y0)
                continue;
            s3dRun[nr].box[0] = (int16_t)(40 + (int)(x0 / 2.0f + 0.999f));
            s3dRun[nr].box[1] = (int16_t)(int)(y0 / 2.0f + 0.999f);
            s3dRun[nr].box[2] = (int16_t)(40 + (int)(x1 / 2.0f));
            s3dRun[nr].box[3] = (int16_t)(int)(y1 / 2.0f);
            s3dRun[nr].d = 0.5f * (d0 + d1);
            s3dRun[nr].z = e->layer ? -1.0f : z0; /* a flat draw covers everything under it */
            s3dRun[nr].cand = !e->layer && !e->s.blend && s3dRun[nr].box[2] - s3dRun[nr].box[0] >= 10 &&
                              s3dRun[nr].box[3] - s3dRun[nr].box[1] >= 10;
            nr++;
        }
    }
    /* per band (0 far, 1 screen, 2 between): up to 3, 2, 3 runs, largest first */
    static const unsigned quota[3] = {3, 2, 3};
    unsigned pick[3][3], parea[3][3], np[3] = {0, 0, 0};
    for (unsigned a = 0; a < nr; a++) {
        if (!s3dRun[a].cand)
            continue;
        const int16_t *ba = s3dRun[a].box;
        const unsigned area = (unsigned)((ba[2] - ba[0]) * (ba[3] - ba[1]));
        unsigned cover = 0;
        for (unsigned b = 0; b < nr && cover * 5 <= area; b++) {
            if (b == a || !(s3dRun[b].z < s3dRun[a].z - 1e-5f))
                continue;
            const int16_t *bb = s3dRun[b].box;
            const int w = (ba[2] < bb[2] ? ba[2] : bb[2]) - (ba[0] > bb[0] ? ba[0] : bb[0]);
            const int h = (ba[3] < bb[3] ? ba[3] : bb[3]) - (ba[1] > bb[1] ? ba[1] : bb[1]);
            if (w > 0 && h > 0)
                cover += (unsigned)(w * h);
        }
        if (cover * 5 > area)
            continue;
        const float far = s3d.s * s3d.df, d = s3dRun[a].d;
        const int band = fabsf(d - far) <= 0.25f ? 0 : fabsf(d) <= 0.25f ? 1 : 2;
        unsigned k;
        if (np[band] < quota[band])
            k = np[band]++;
        else if (parea[band][quota[band] - 1] >= area)
            continue;
        else
            k = quota[band] - 1;
        while (k > 0 && parea[band][k - 1] < area) {
            parea[band][k] = parea[band][k - 1];
            pick[band][k] = pick[band][k - 1];
            k--;
        }
        parea[band][k] = area;
        pick[band][k] = a;
    }
    for (unsigned band = 0; band < 3; band++)
        for (unsigned k = 0; k < np[band] && s3dProbe.n < STEREO_PROBES; k++) {
            const unsigned a = pick[band][k], n = s3dProbe.n++;
            s3dProbe.area[n] = parea[band][k];
            s3dProbe.d[n] = s3dRun[a].d;
            for (int q = 0; q < 4; q++)
                s3dProbe.box[n][q] = s3dRun[a].box[q];
        }
}

/* The feet probe (STEREOFEET; tools/stereo_check.py measures it). For each visible field entity (gfxn_trace_feet: its
 * position projected to the screen), the lowest vertex of the scene's projected draws (w != 1: the models) within 12
 * game pixels left or right and 48 above to 10 below it is its feet; an entity whose lowest vertex is more than 16 rows
 * from its position is skipped. The feet box: the model's vertices in the FEET_ROWS game rows above that vertex give
 * its x span and its z/w (their mean). The floor boxes: the same rows, FEET_GAP to FEET_GAP + FEET_FW game pixels left
 * and right of the span, beside the legs, each with the floor's parallax z/w at its centre (floor_val, what the base
 * layer's vertices there get; FLOOR_Z when this frame has no walkmesh). occl: 1 a nearer model (by 0.003 in z/w)
 * covers a point of the feet box, 2 and 4 a model covers a point of the left and right floor box (points every 2 game
 * pixels). tiles: 1 and 2, an opaque layer-2 tile (w = 1, z not 0.9997) overlaps the left and right floor box; there
 * the floor is that tile, which keeps its own z for the shift. */
#define STEREO_FEET 18
#define FEET_ROWS 10.0f
#define FEET_GAP 4.0f
#define FEET_FW 16.0f
static struct {
    unsigned in, frame, n, skipped;
    float p[STEREO_FEET][3];
    float r[STEREO_FEET][13]; /* x0, x1, y0, y1, zfeet, lx0, lx1, zl, rx0, rx1, zr (game pixels), occl, tiles */
} s3dFeet;

extern "C" void gfxn_trace_feet(const float *p, int n)
{
    s3dFeet.in = 0;
    for (int i = 0; i < n && i < STEREO_FEET; i++) {
        memcpy(s3dFeet.p[i], p + i * 3, sizeof s3dFeet.p[i]);
        s3dFeet.in++;
    }
}

/* 1 when the projected triangle (a, b, c) covers the point (x, y). */
static int tri_covers(const Vtx *a, const Vtx *b, const Vtx *c, float x, float y)
{
    const float ax = a->x / a->w, ay = a->y / a->w, bx = b->x / b->w, by = b->y / b->w;
    const float cx = c->x / c->w, cy = c->y / c->w;
    const float d1 = (bx - ax) * (y - ay) - (by - ay) * (x - ax);
    const float d2 = (cx - bx) * (y - by) - (cy - by) * (x - bx);
    const float d3 = (ax - cx) * (y - cy) - (ay - cy) * (x - cx);
    if ((bx - ax) * (cy - ay) - (by - ay) * (cx - ax) == 0.0f)
        return 0;
    return (d1 >= 0.0f && d2 >= 0.0f && d3 >= 0.0f) || (d1 <= 0.0f && d2 <= 0.0f && d3 <= 0.0f);
}

/* kind 0: 1 when a model triangle of the record (w != 1, scene layer) nearer than zmax covers a point of the box
 * (every 2 game pixels); kind 1: 1 when an opaque layer-2 tile triangle (w = 1, z not FLOOR_Z) overlaps the box. */
static int stereo_box_hit(float x0, float y0, float x1, float y1, int kind, float zmax)
{
    for (unsigned i = 0; i < s3d.n; i++) {
        const StereoRec *e = &s3d.rec[i];
        if (e->kind != REC_DRAW || e->layer || (kind && e->s.blend))
            continue;
        for (unsigned m = 0; m + 3 <= e->n; m += 3) {
            const Vtx *q[3] = {&e->vb[e->ib[m]], &e->vb[e->ib[m + 1]], &e->vb[e->ib[m + 2]]};
            float bx0 = 1e30f, bx1 = -1e30f, by0 = 1e30f, by1 = -1e30f, z0 = 1e30f;
            int ok = 1, persp = 0, tile = 1;
            for (int c = 0; c < 3; c++) {
                if (!(q[c]->w > 0.0f)) {
                    ok = 0;
                    break;
                }
                persp |= q[c]->w != 1.0f;
                tile &= q[c]->w == 1.0f && q[c]->z != FLOOR_Z;
                const float x = q[c]->x / q[c]->w, y = q[c]->y / q[c]->w, z = q[c]->z / q[c]->w;
                bx0 = x < bx0 ? x : bx0;
                bx1 = x > bx1 ? x : bx1;
                by0 = y < by0 ? y : by0;
                by1 = y > by1 ? y : by1;
                z0 = z < z0 ? z : z0;
            }
            if (!ok || bx1 < x0 || bx0 > x1 || by1 < y0 || by0 > y1)
                continue;
            if (kind) {
                if (tile)
                    return 1;
                continue;
            }
            if (!persp || !(z0 < zmax))
                continue;
            for (float y = y0; y <= y1; y += 2.0f)
                for (float x = x0; x <= x1; x += 2.0f)
                    if (tri_covers(q[0], q[1], q[2], x, y))
                        return 1;
        }
    }
    return 0;
}

static void stereo_feet(void)
{
    s3dFeet.n = 0;
    s3dFeet.skipped = 0;
    s3dFeet.frame = g.frameNo;
    for (unsigned f = 0; f < s3dFeet.in; f++) {
        const float fx = s3dFeet.p[f][0], fy = s3dFeet.p[f][1];
        float by = -1e30f;
        for (unsigned i = 0; i < s3d.n; i++) {
            const StereoRec *e = &s3d.rec[i];
            if (e->kind != REC_DRAW || e->layer)
                continue;
            for (unsigned m = 0; m < e->n; m++) {
                const Vtx *q = &e->vb[e->ib[m]];
                if (!(q->w > 0.0f) || q->w == 1.0f)
                    continue;
                const float x = q->x / q->w, y = q->y / q->w;
                if (x >= fx - 12.0f && x <= fx + 12.0f && y >= fy - 48.0f && y <= fy + 10.0f && y > by)
                    by = y;
            }
        }
        if (by < -1e29f || fabsf(by - fy) > 16.0f) {
            s3dFeet.skipped++;
            continue;
        }
        float x0 = 1e30f, x1 = -1e30f, zs = 0.0f;
        unsigned nz = 0;
        for (unsigned i = 0; i < s3d.n; i++) {
            const StereoRec *e = &s3d.rec[i];
            if (e->kind != REC_DRAW || e->layer)
                continue;
            for (unsigned m = 0; m < e->n; m++) {
                const Vtx *q = &e->vb[e->ib[m]];
                if (!(q->w > 0.0f) || q->w == 1.0f)
                    continue;
                const float x = q->x / q->w, y = q->y / q->w;
                if (x >= fx - 12.0f && x <= fx + 12.0f && y >= by - FEET_ROWS && y <= by) {
                    x0 = x < x0 ? x : x0;
                    x1 = x > x1 ? x : x1;
                    zs += q->z / q->w;
                    nz++;
                }
            }
        }
        if (x1 - x0 < 4.0f) {
            const float mid = 0.5f * (x0 + x1);
            x0 = mid - 2.0f;
            x1 = mid + 2.0f;
        }
        const float y0 = by - FEET_ROWS, y1 = by, zf = zs / (float)nz;
        const float lx1 = x0 - FEET_GAP, lx0 = lx1 - FEET_FW, rx0 = x1 + FEET_GAP, rx1 = rx0 + FEET_FW;
        const float yc = 0.5f * (y0 + y1);
        float *r = s3dFeet.r[s3dFeet.n++];
        r[0] = x0;
        r[1] = x1;
        r[2] = y0;
        r[3] = y1;
        r[4] = zf;
        r[5] = lx0;
        r[6] = lx1;
        r[7] = fl.have ? floor_val(0.5f * (lx0 + lx1), yc) : FLOOR_Z;
        r[8] = rx0;
        r[9] = rx1;
        r[10] = fl.have ? floor_val(0.5f * (rx0 + rx1), yc) : FLOOR_Z;
        r[11] = (float)(stereo_box_hit(x0, y0, x1, y1, 0, zf - 0.003f) | stereo_box_hit(lx0, y0, lx1, y1, 0, 2.0f) << 1
                        | stereo_box_hit(rx0, y0, rx1, y1, 0, 2.0f) << 2);
        r[12] = (float)(stereo_box_hit(lx0, y0, lx1, y1, 1, 0.0f) | stereo_box_hit(rx0, y0, rx1, y1, 1, 0.0f) << 1);
    }
}

/* The inversion check (STEREOINV): every base-layer vertex of the frame's floor draws that is off the walkmesh, with
 * walkmesh above it in its screen column (found by stepping up one game pixel at a time, independent of floor_ext's
 * bucket search), must not get a larger D than the walkmesh there by more than 1/16 px: the floor nearer the camera
 * must not sit behind the floor beyond it. old counts the same vertices at +Df, the rule before the extension. */
static struct {
    unsigned frame, verts, below, inv, old;
    float worst;
} s3dInv;

static void stereo_inversions(void)
{
    memset(&s3dInv, 0, sizeof s3dInv);
    s3dInv.frame = g.frameNo;
    if (!fl.have)
        return;
    for (unsigned i = 0; i < s3d.n; i++) {
        const StereoRec *e = &s3d.rec[i];
        if (e->kind != REC_DRAW || e->layer || !e->par)
            continue;
        for (unsigned m = 0; m < e->n; m++) {
            const Vtx *q = &e->vb[e->ib[m]];
            if (q->w != 1.0f || q->z != FLOOR_Z)
                continue;
            s3dInv.verts++;
            const float x = q->x - fl.ox, y = q->y - fl.oy;
            if (floor_mesh(x, y) < 1e30f)
                continue;
            float zw = 1e30f;
            for (float yy = y - 1.0f; yy >= FLOOR_GY0 && zw >= 1e30f; yy -= 1.0f)
                zw = floor_mesh(x, yy);
            if (zw >= 1e30f)
                continue;
            s3dInv.below++;
            const float over = s3d.s * (floor_d(e->par[e->ib[m]]) - floor_d(zw));
            s3dInv.worst = over > s3dInv.worst ? over : s3dInv.worst;
            s3dInv.inv += over > 1.0f / 16.0f;
            s3dInv.old += s3d.s * (floor_d(FLOOR_Z) - floor_d(zw)) > 1.0f / 16.0f;
        }
    }
}

static void stereo_probes(void)
{
    s3dProbe.n = 0;
    s3dProbe.frame = g.frameNo;
    for (unsigned i = 0; i < s3d.n; i++) {
        const StereoRec *e = &s3d.rec[i];
        if (e->kind != REC_DRAW || e->layer || e->s.blend || !e->s.tex || !e->n)
            continue;
        float x0 = 1e30f, y0 = 1e30f, x1 = -1e30f, y1 = -1e30f, d0 = 1e30f, d1 = -1e30f;
        unsigned j;
        for (j = 0; j < e->n; j++) {
            const Vtx *p = &e->vb[e->ib[j]];
            if (!(p->w > 0.0f))
                break;
            const float x = p->x / p->w, y = p->y / p->w, z = p->z / p->w;
            float t = s3d.k * (z - s3d.zc);
            t = t < -s3d.dn ? -s3d.dn : t > s3d.df ? s3d.df : t;
            const float d = s3d.s * t;
            x0 = x < x0 ? x : x0;
            x1 = x > x1 ? x : x1;
            y0 = y < y0 ? y : y0;
            y1 = y > y1 ? y : y1;
            d0 = d < d0 ? d : d0;
            d1 = d > d1 ? d : d1;
        }
        if (j < e->n || d1 - d0 > 1.0f)
            continue;
        const int16_t *c = e->s.clip;
        const int on = c[2] > 0 && c[3] > 0;
        const float cx0 = on ? (float)c[0] : 0.0f, cy0 = on ? (float)c[1] : 0.0f;
        const float cx1 = on ? (float)(c[0] + c[2]) : (float)GFXN_SCREEN_W, cy1 = on ? (float)(c[1] + c[3]) : (float)GFXN_SCREEN_H;
        x0 = x0 > cx0 ? x0 : cx0;
        y0 = y0 > cy0 ? y0 : cy0;
        x1 = x1 < cx1 ? x1 : cx1;
        y1 = y1 < cy1 ? y1 : cy1;
        const int bx0 = 40 + (int)(x0 / 2.0f + 0.999f), by0 = (int)(y0 / 2.0f + 0.999f);
        const int bx1 = 40 + (int)(x1 / 2.0f), by1 = (int)(y1 / 2.0f);
        if (bx1 - bx0 < 10 || by1 - by0 < 10)
            continue;
        const unsigned area = (unsigned)((bx1 - bx0) * (by1 - by0));
        unsigned k;
        if (s3dProbe.n < STEREO_PROBES)
            k = s3dProbe.n++;
        else if (s3dProbe.area[STEREO_PROBES - 1] >= area)
            continue; /* smaller than the smallest kept */
        else
            k = STEREO_PROBES - 1;
        while (k > 0 && s3dProbe.area[k - 1] < area) { /* insertion, largest first */
            s3dProbe.area[k] = s3dProbe.area[k - 1];
            s3dProbe.d[k] = s3dProbe.d[k - 1];
            memcpy(s3dProbe.box[k], s3dProbe.box[k - 1], sizeof s3dProbe.box[k]);
            k--;
        }
        s3dProbe.area[k] = area;
        s3dProbe.d[k] = 0.5f * (d0 + d1);
        s3dProbe.box[k][0] = bx0;
        s3dProbe.box[k][1] = by0;
        s3dProbe.box[k][2] = bx1;
        s3dProbe.box[k][3] = by1;
    }
}
#endif

/* The frame's first draw or clear on the base target decides whether it is a stereo frame. */
static void stereo_latch(int isClear)
{
    s3d.decided = 1;
    if (!s3d.cfg || !s3d.want || (s3d.want == 2 && !s3d.field))
        return;
    s3d.slider = s3d.sliderSet >= 0 ? s3d.sliderSet : (int)(osGet3DSliderState() * 100.0f + 0.5f);
    if (s3d.slider <= 0)
        return; /* mono: no record, no replay, g.targetR untouched */
    s3d.on = 1; /* s3d.frames counts at the present, only the frames that stay stereo */
    stereo_uniforms();
    if (s3d.runFrames++ == 0)
        plat_log("gfx: stereo frames start (mode %d, slider %d, hardware slider %d)", s3d.want, s3d.slider,
                 (int)(osGet3DSliderState() * 100.0f + 0.5f));
    if (!isClear) {
        /* Both passes must start from the same image: clear before the first draw (nothing is drawn yet, so the GX
         * fill is in order) and record it. */
        C3D_RenderTargetClear(base_rt(), C3D_CLEAR_ALL, 0x000000FFu, 0);
        stereo_record_clear(1, 1, 0xFF000000u, REC_FORCED);
        s3d.forced++;
    }
}

/* A render-to-texture draw or clear in a stereo frame: its texture must not have been sampled by a recorded draw. */
static void stereo_rt_check(const GfxnTex *t)
{
    if (s3d.on && !s3d.mono && t->sampled == g.frameNo) {
        s3d.mono = 1;
        s3d.hazard++;
        if (s3d.hazard <= 8 || s3d.hazard % 600 == 0)
            plat_log("gfx: stereo hazard: a %dx%d texture rendered to after a recorded draw sampled it, frame %u mono "
                 "(hazard %u)", t->w, t->h, g.frameNo, s3d.hazard);
    }
}

/* Bytes of GPU commands this frame so far. citro3d's frame begin rewinds the buffer, and every split moves its start
 * on: the fill is what has gone plus the current chunk. */
static unsigned cmd_used_bytes(void)
{
    u32 *cb, size, off;
    GPUCMD_GetBuffer(&cb, &size, &off);
    return (GFX_CMDBUF_BYTES / 4u - size + off) * 4u;
}

/* PORT(stereo): before the replay, will the rest of the frame fit in the command buffer? The replay sends the
 * recorded draws again from the same state, so it needs at most the commands the frame has sent so far (the live
 * base pass, plus any render-to-texture and set-up the replay skips), and past those the margin, the painted clears
 * and the largest UI pass seen. A frame that would not fit goes mono rather than reach GPUCMD_Add's svcBreak. */
static int stereo_cmd_fits(void)
{
    u32 *cb, size, off;
    GPUCMD_GetBuffer(&cb, &size, &off);
    const unsigned left = (size - off) * 4u;
    const unsigned need = cmd_used_bytes() + STEREO_CMD_MARGIN + s3d.clears * STEREO_CMD_PER_CLEAR + s3d.uiMax;
    if (left >= need)
        return 1;
    if (s3d.cmdGuard++ == 0)
        plat_log("gfx: stereo command buffer guard: frame %u needs %u bytes, %u left of %u: mono (logged once; the "
                 "counter is in the stereo frames line)", g.frameNo, need, left, (unsigned)GFX_CMDBUF_BYTES);
    return 0;
}

#ifdef GFX_TRACE
/* SceneDump=N (GFX_TRACE builds, with StereoDump): every Nth dump whose eyes are saved also writes the frame's scene,
 * sdmc:/3ds/ff7-3ds/stereo/<frame>-scene.bin, for tools/scene_viewer.py (docs/stereo.md "PC 3D viewer"). Written in
 * the replay, while the record, the ring and the walkmesh still hold the frame. All little endian:
 *   header (64 bytes): "FF7SCENE", u32 version 1, frame, mode (1 battle, 2 field), screen w, h (640, 480),
 *     f32 s, k, zc, dn, df (D(z) = s * clamp(k*(z - zc), -dn, +df) top-screen px), u32 textures, draws, walkmesh
 *     triangles, slider;
 *   per texture: u32 w, h, then w*h RGBA8 (bytes r, g, b, a), top row first; draws name them by their order;
 *   per draw (36 bytes): u8 kind (0 draw, 1 clear, 2 forced clear, 3 halo fill copy), layer (0 scene, 1 flat),
 *     zTest, zWrite, zFunc, blend, srcBlend, dstBlend, alphaTest, alphaFunc, alphaRef, cull, texBlend, linear,
 *     colorKey, 0, i16 clip[4], i32 texture (-1: none), u32 vertices, indices; then per vertex (36 bytes) f32 x, y
 *     (game px, divided by w), zw (the depth test's z/w), par (the z/w the eye shift used), w, u, v (0..1 over the
 *     texture's w x h, v 0 the top row), u8 r, g, b, a, source (SCENE_SRC_*), 0, 0, 0; then the u16 triangle
 *     indices, padded to 4;
 *   per walkmesh triangle: 9 f32, x, y, z/w of each corner (game px, the frame's scroll applied).
 * Version 2 adds the camera, for the viewer's unprojection: after the header, f32 pv[16] (the context's screen
 *   projection, projection x viewport, row vectors: clip = (x, y, z, 1) * pv; zeros when the game gave none), f32
 *   built[16] (the field camera's field-to-screen matrix the walkmesh was projected with; zeros in a battle), u32
 *   field-space walkmesh triangles, 0; at the end, per field-space triangle 9 f32, x, y, z of each corner (the game's
 *   walkmesh, every triangle, before the driver's cut). */
enum { SCENE_SRC_MODEL, SCENE_SRC_TILE, SCENE_SRC_BACKDROP, SCENE_SRC_WALKMESH, SCENE_SRC_EXTENSION, SCENE_SRC_FLAT,
       SCENE_SRC_CLEAR, SCENE_SRC_FILL };
static struct {
    unsigned saved; /* dumps with saved eyes so far (the Nth of them writes its scene) */
    GfxnTex *tex[256];
    float pv[16], built[16];   /* gfxn_trace_projection, gfxn_trace_walkmesh */
    unsigned walkFrame, nwalk; /* the frame the walkmesh came in, its triangles */
    float walk[1024 * 9];
} s3dScene;

extern "C" void gfxn_trace_projection(const float *pv)
{
    memcpy(s3dScene.pv, pv, sizeof s3dScene.pv);
}

extern "C" void gfxn_trace_walkmesh(const float *built, const short *v, unsigned n)
{
    n = n < 1024u ? n : 1024u;
    memcpy(s3dScene.built, built, sizeof s3dScene.built);
    for (unsigned i = 0; i < n * 3u; i++) /* the game's 8-byte vertex: x, y, z, pad */
        for (unsigned c = 0; c < 3; c++)
            s3dScene.walk[i * 3u + c] = (float)v[i * 4u + c];
    s3dScene.nwalk = n;
    s3dScene.walkFrame = g.frameNo;
}

static void scene_texel_row(const GfxnTex *t, unsigned y, uint8_t *o)
{
    const uint8_t *d = (const uint8_t *)t->tex.data;
    for (unsigned x = 0; x < (unsigned)t->w; x++, o += 4) {
        const unsigned at = tiled_index(x, y, (unsigned)t->tw);
        if (t->fmt == GFXN_TEX_RGBA8) {
            const uint32_t p = ((const uint32_t *)d)[at];
            o[0] = (uint8_t)(p >> 24), o[1] = (uint8_t)(p >> 16), o[2] = (uint8_t)(p >> 8), o[3] = (uint8_t)p;
            continue;
        }
        const unsigned p = ((const uint16_t *)d)[at];
        if (t->fmt == GFXN_TEX_RGBA4) {
            o[0] = (uint8_t)((p >> 12) * 17), o[1] = (uint8_t)(((p >> 8) & 15) * 17);
            o[2] = (uint8_t)(((p >> 4) & 15) * 17), o[3] = (uint8_t)((p & 15) * 17);
        } else if (t->fmt == GFXN_TEX_RGB565) {
            o[0] = (uint8_t)(((p >> 11) << 3) | (p >> 13)), o[1] = (uint8_t)((((p >> 5) & 63) << 2) | ((p >> 9) & 3));
            o[2] = (uint8_t)(((p & 31) << 3) | ((p >> 2) & 7)), o[3] = 255;
        } else {
            o[0] = (uint8_t)(((p >> 11) << 3) | (p >> 13)), o[1] = (uint8_t)((((p >> 6) & 31) << 3) | ((p >> 8) & 7));
            o[2] = (uint8_t)((((p >> 1) & 31) << 3) | ((p >> 3) & 7)), o[3] = (p & 1) ? 255 : 0;
        }
    }
}

static int scene_tex_index(GfxnTex *t, unsigned *n)
{
    if (!t || !t->tex.data)
        return -1;
    for (unsigned i = 0; i < *n; i++)
        if (s3dScene.tex[i] == t)
            return (int)i;
    if (*n >= sizeof s3dScene.tex / sizeof s3dScene.tex[0])
        return -1;
    s3dScene.tex[*n] = t;
    return (int)(*n)++;
}

static void scene_capture(void)
{
    if (s3dSceneEvery <= 0 || s3d.dump <= 0 || (s3d.dumpCount + 1u) % (unsigned)s3d.dump)
        return;
    const unsigned k = (s3d.dumpCount + 1u) / (unsigned)s3d.dump; /* stereo_dump's number for this frame */
    if ((k > 16 && k % (unsigned)s3d.dumpEvery) || s3dScene.saved++ % (unsigned)s3dSceneEvery)
        return;
    mkdir("sdmc:/3ds/ff7-3ds/stereo", 0777);
    char path[64];
    snprintf(path, sizeof path, "sdmc:/3ds/ff7-3ds/stereo/%06u-scene.bin", g.frameNo);
    FILE *f = fopen(path, "wb");
    if (!f)
        return;
    setvbuf(f, NULL, _IOFBF, 32 * 1024);
    unsigned nt = 0;
    for (unsigned i = 0; i < s3d.n; i++)
        scene_tex_index(s3d.rec[i].kind == REC_DRAW || s3d.rec[i].kind == REC_FILL ? s3d.rec[i].s.tex : NULL, &nt);
    const int walk = fl.have && fl.block;
    struct {
        char magic[8];
        uint32_t version, frame, mode, w, h;
        float s, k, zc, dn, df;
        uint32_t ntex, ndraw, nwalk, slider;
    } hd = {{'F', 'F', '7', 'S', 'C', 'E', 'N', 'E'}, 2u, g.frameNo, (uint32_t)s3d.want, GFXN_SCREEN_W, GFXN_SCREEN_H,
            s3d.s, s3d.k, s3d.zc, s3d.dn, s3d.df, nt, s3d.n, walk ? fl.n : 0u, (uint32_t)s3d.slider};
    fwrite(&hd, sizeof hd, 1, f);
    const unsigned nfield = walk && s3dScene.walkFrame == g.frameNo ? s3dScene.nwalk : 0u;
    static const float none[16] = {0};
    const uint32_t nf[2] = {nfield, 0u};
    fwrite(s3dScene.pv, sizeof s3dScene.pv, 1, f);
    fwrite(nfield ? s3dScene.built : none, sizeof none, 1, f);
    fwrite(nf, sizeof nf, 1, f);
    static uint8_t row[1024 * 4];
    for (unsigned i = 0; i < nt; i++) {
        const GfxnTex *t = s3dScene.tex[i];
        const uint32_t wh[2] = {(uint32_t)t->w, (uint32_t)t->h};
        fwrite(wh, sizeof wh, 1, f);
        GSPGPU_InvalidateDataCache(t->tex.data, t->tex.size);
        for (unsigned y = 0; y < (unsigned)t->h; y++) {
            scene_texel_row(t, y, row);
            fwrite(row, 4u * (unsigned)t->w, 1, f);
        }
    }
    unsigned verts = 0;
    for (unsigned i = 0; i < s3d.n; i++) {
        const StereoRec *e = &s3d.rec[i];
        unsigned nv = 0;
        for (unsigned m = 0; m < e->n; m++)
            nv = e->ib[m] >= nv ? e->ib[m] + 1u : nv;
        const GfxnState *st = &e->s;
        const int draw = e->kind == REC_DRAW || e->kind == REC_FILL;
        const GfxnTex *t = draw ? st->tex : NULL;
        int32_t ti = draw ? scene_tex_index(st->tex, &nt) : -1;
        t = ti >= 0 ? t : NULL;
        const uint8_t kind = e->kind == REC_DRAW ? 0 : e->kind == REC_CLEAR ? 1 : e->kind == REC_FORCED ? 2 : 3;
        const uint8_t b[16] = {kind, e->layer, st->zTest, st->zWrite, st->zFunc, st->blend, st->srcBlend,
                               st->dstBlend, st->alphaTest, st->alphaFunc, st->alphaRef, st->cull, st->texBlend,
                               st->linear, st->colorKey, 0};
        const uint32_t cnt[2] = {nv, e->n};
        fwrite(b, sizeof b, 1, f);
        fwrite(st->clip, sizeof st->clip, 1, f);
        fwrite(&ti, sizeof ti, 1, f);
        fwrite(cnt, sizeof cnt, 1, f);
        for (unsigned m = 0; m < nv; m++) {
            const Vtx *q = &e->vb[m];
            const float w = q->w != 0.0f ? q->w : 1.0f;
            const float x = q->x / w, y = q->y / w;
            float zw = e->kind == REC_FILL ? STEREO_FILL_Z : q->z / w;
            const float par = e->par ? e->par[m] : zw;
            uint8_t src = SCENE_SRC_FILL;
            if (e->kind == REC_CLEAR || e->kind == REC_FORCED)
                src = SCENE_SRC_CLEAR;
            else if (e->kind == REC_DRAW && e->layer)
                src = SCENE_SRC_FLAT;
            else if (e->kind == REC_DRAW && q->w != 1.0f)
                src = SCENE_SRC_MODEL;
            else if (e->kind == REC_DRAW && (q->z != FLOOR_Z || s3d.want != 2))
                src = SCENE_SRC_TILE;
            else if (e->kind == REC_DRAW)
                src = walk && floor_mesh(x - fl.ox, y - fl.oy) < 1e30f ? SCENE_SRC_WALKMESH
                      : par != FLOOR_Z                                ? SCENE_SRC_EXTENSION
                                                                      : SCENE_SRC_BACKDROP;
            const float fv[7] = {x, y, zw, par, q->w, t ? q->u / t->su : q->u, t ? (1.0f - q->v) / t->sv : q->v};
            const uint8_t c[8] = {q->r, q->g, q->b, q->a, src, 0, 0, 0};
            fwrite(fv, sizeof fv, 1, f);
            fwrite(c, sizeof c, 1, f);
        }
        fwrite(e->ib, 2u, e->n, f);
        if (e->n & 1u)
            fwrite("\0\0", 2u, 1, f);
        verts += nv;
    }
    for (unsigned i = 0; walk && i < fl.n; i++) {
        const float *q = fl.src + fl.tri[i].src * 9u;
        const float c[9] = {q[0] + fl.ox, q[1] + fl.oy, q[2], q[3] + fl.ox, q[4] + fl.oy, q[5],
                            q[6] + fl.ox, q[7] + fl.oy, q[8]};
        fwrite(c, sizeof c, 1, f);
    }
    fwrite(s3dScene.walk, 36u, nfield, f);
    const long bytes = ftell(f);
    fclose(f);
    plat_log("SCENE f=%u mode=%d draws=%u verts=%u textures=%u walkmesh=%u bytes=%ld", g.frameNo, s3d.want, s3d.n,
             verts, nt, walk ? fl.n : 0u, bytes);
}
#endif

/* Present of a stereo frame, between the two resolves: the record again into the SS, with the left eye's uniform for
 * scene entries and 0 for flat entries and clears. */
static void stereo_replay(void)
{
    PERF_SCOPE(PLAT_PERF_STEREO);
    s3d.replaying = 1;
    g.curTarget = NULL;
    g.resolving = 0;
    C3D_FrameDrawOn(g.ssRt);
    target_state();
    pipeline_state();
    for (unsigned i = 0; i < s3d.n; i++) {
        const StereoRec *e = &s3d.rec[i];
        if (!apply_clip(&e->s))
            continue;
        apply_state(&e->s);
        stereo_eye(e->layer ? 0.0f : -s3d.s, e->kind == REC_FILL);
        draw_vb(e->vb, e->par, e->n, e->ib);
    }
    s3d.replaying = 0;
    s3d.entries += s3d.n;
    s3d.maxEntries = s3d.n > s3d.maxEntries ? s3d.n : s3d.maxEntries;
#ifdef GFX_TRACE
    if (s3d.dump > 0 && s3d.want == 2) {
        if ((s3d.dumpCount + 1u) % (unsigned)s3d.dump == 0) {
            stereo_probes_field(); /* only for a frame that the next frame begin dumps */
            stereo_feet();
            stereo_inversions();
        }
    } else if (s3d.dump > 0)
        stereo_probes();
    scene_capture(); /* SceneDump: the frame's scene for tools/scene_viewer.py */
#endif
}

static void stereo_log_counters(const char *why)
{
    plat_log("gfx: stereo %s: frames %u, record entries %u (max %u per frame), overflow %u, hazard %u, late %u, "
             "forced clears %u, command buffer max %u bytes, command buffer guard %u, render-target switches %u, "
             "UI pass max %u bytes; flat draws: bracket %u, full viewport %u, screen overlay %u; untagged w=1 quads %u, "
             "noscene skipped %u; halo fill copies %u (%u triangles); floor parallax draws %u (%u base-layer vertices), "
             "walkmesh sets %u, scroll shifts %u",
             why, s3d.frames, s3d.entries, s3d.maxEntries, s3d.overflow, s3d.hazard, s3d.late, s3d.forced, s3d.cmdMax,
             s3d.cmdGuard, s3d.rtSwitches, s3d.uiMax, s3d.flatBracket, s3d.flatFull, s3d.flatOverlay, s3d.untagged,
             s3d.skipped, s3d.fills, s3d.fillTris, s3d.floorDraws, s3d.floorVerts, s3d.floorSets, s3d.floorShifts);
}

/* After C3D_FrameEnd: the module's request lasts one frame. */
static void stereo_frame_end(void)
{
    s3d.lastStereo = s3d.on && !s3d.mono;
    s3d.lastWant = s3d.want;
    if (!s3d.want && s3d.runFrames) {
        stereo_log_counters("frames end");
        s3d.runFrames = 0;
    }
    s3d.want = 0;
    s3d.decided = s3d.on = s3d.mono = 0;
    s3d.n = 0;
    s3d.clears = 0;
    s3d.layer = 0; /* a bracket lasts one frame at most */
    s3d.fill = 0;
    fl.have = 0;
}

extern "C" void plat_gfx_stereo_scene(int mode)
{
    if (mode <= 0 || (mode == 2 && !s3d.field))
        return;
    if (s3d.decided) {
        if (!s3d.cfg || s3d.want)
            return; /* a repeated request: the latch already saw the first */
        s3d.late++; /* the frame already drew mono */
        if (s3d.late <= 8 || s3d.late % 600 == 0)
            plat_log("gfx: stereo request after the frame's first draw (mode %d, frame %u): mono (late %u)",
                     mode, g.frameNo, s3d.late);
        return;
    }
    s3d.want = mode;
}

#ifdef GFX_TRACE
/* FNV-1a over 32-bit words: a dump costs little enough that a pace=vblank battle keeps its vblanks. */
static uint64_t fnv64w(const uint32_t *p, unsigned n)
{
    uint64_t h = 1469598103934665603ull;
    for (unsigned i = 0; i < n; i++)
        h = (h ^ p[i]) * 1099511628211ull;
    return h;
}

/* StereoDump=N (GFX_TRACE builds): every Nth presented frame of a module that asked for stereo, read the top colour
 * buffers (they still hold that frame: the frame begin has waited for its GPU work), compare the eyes and log one
 * STEREO line; write both to sdmc:/3ds/ff7-3ds/stereo/<frame>-{L,R}.bin (240x400 RGBA8, the GPU's tiled layout) for
 * the first 16 dumps and every 64th after (the writes would cost the frame its vblanks).
 * A mono frame (stereo off, or the slider at 0) logs and writes the left eye only, the reference for "L == mono". */
static void stereo_dump(void)
{
    static int dirMade;
    if (s3d.dump <= 0 || !s3d.lastWant || ++s3d.dumpCount % (unsigned)s3d.dump)
        return;
    const unsigned bytes = 240u * 400u * 4u;
    const unsigned frame = g.frameNo; /* the presented frame's number (frameNo advances after this) */
    const uint8_t *L = (const uint8_t *)g.target->frameBuf.colorBuf;
    const uint8_t *R = s3d.lastStereo && g.targetR ? (const uint8_t *)g.targetR->frameBuf.colorBuf : NULL;
    GSPGPU_InvalidateDataCache(L, bytes);
    if (R)
        GSPGPU_InvalidateDataCache(R, bytes);
    unsigned diff = 0, diffUi = 0;
    if (R) {
        const uint32_t *l = (const uint32_t *)L, *r = (const uint32_t *)R;
        for (unsigned i = 0; i < bytes / 4u; i++)
            diff += l[i] != r[i];
        /* the battle UI band: game rows 332..479 (top-screen rows 166..239), the game area's columns 40..359 */
        for (unsigned y = 166; y < 240; y++)
            for (unsigned x = 40; x < 360; x++)
                diffUi += l[tiled_index(239u - y, x, 240u)] != r[tiled_index(239u - y, x, 240u)];
    }
    plat_log("STEREO f=%u stereo=%d slider=%d diffpx=%u hashL=%016llx hashR=%016llx frames=%u overflow=%u hazard=%u "
             "late=%u forced=%u maxentries=%u cmdguard=%u rt=%u debug=%d strength=%d diffui=%u flat=%u/%u/%u untagged=%u",
             frame, R != NULL, s3d.slider, diff, (unsigned long long)fnv64w((const uint32_t *)L, bytes / 4u),
             (unsigned long long)(R ? fnv64w((const uint32_t *)R, bytes / 4u) : 0), s3d.frames, s3d.overflow, s3d.hazard, s3d.late, s3d.forced,
             s3d.maxEntries, s3d.cmdGuard, s3d.rtSwitches, s3d.debug, s3d.strength, diffUi, s3d.flatBracket, s3d.flatFull,
             s3d.flatOverlay, s3d.untagged);
    plat_log("STEREOM f=%u mode=%d", frame, s3d.lastWant); /* 1 battle, 2 field (tools/stereo_check.py) */
    if (R && s3dProbe.frame == frame) {
        /* STEREOP: the probes of that frame, "x0,y0,x1,y1,D" in top-screen pixels (tools/stereo_check.py) */
        char line[400];
        int len = snprintf(line, sizeof line, "STEREOP f=%u s=%.3f k=%.1f zc=%.3f dn=%.1f df=%.1f n=%u", frame,
                           (double)s3d.s, (double)s3d.k, (double)s3d.zc, (double)s3d.dn, (double)s3d.df, s3dProbe.n);
        for (unsigned i = 0; i < s3dProbe.n && len > 0 && len < (int)sizeof line - 40; i++)
            len += snprintf(line + len, sizeof line - (unsigned)len, " %d,%d,%d,%d,%.2f", s3dProbe.box[i][0],
                            s3dProbe.box[i][1], s3dProbe.box[i][2], s3dProbe.box[i][3], (double)s3dProbe.d[i]);
        plat_log("%s", line);
    }
    if (R && s3dFeet.frame == frame && s3d.lastWant == 2) {
        /* STEREOFEET: per entity "x0,x1,y0,y1,zfeet,lx0,lx1,zl,rx0,rx1,zr,occl,tiles", game pixels
         * (tools/stereo_check.py); skip counts entities without a lowest vertex near their position */
        char line[2400];
        int len = snprintf(line, sizeof line, "STEREOFEET f=%u n=%u skip=%u", frame, s3dFeet.n, s3dFeet.skipped);
        for (unsigned i = 0; i < s3dFeet.n && len > 0 && len < (int)sizeof line - 130; i++) {
            const float *r = s3dFeet.r[i];
            len += snprintf(line + len, sizeof line - (unsigned)len,
                            " %.1f,%.1f,%.1f,%.1f,%.5f,%.1f,%.1f,%.5f,%.1f,%.1f,%.5f,%u,%u", (double)r[0], (double)r[1],
                            (double)r[2], (double)r[3], (double)r[4], (double)r[5], (double)r[6], (double)r[7],
                            (double)r[8], (double)r[9], (double)r[10], (unsigned)r[11], (unsigned)r[12]);
        }
        plat_log("%s", line);
    }
    if (R && s3dInv.frame == frame && s3d.lastWant == 2)
        plat_log("STEREOINV f=%u verts=%u below=%u inv=%u old=%u worst=%.3f", frame, s3dInv.verts, s3dInv.below,
                 s3dInv.inv, s3dInv.old, (double)s3dInv.worst);
    const unsigned k = s3d.dumpCount / (unsigned)s3d.dump;
    if (k > 16 && k % (unsigned)s3d.dumpEvery)
        return;
    if (!dirMade) {
        mkdir("sdmc:/3ds/ff7-3ds/stereo", 0777);
        dirMade = 1;
    }
    for (int eye = 0; eye < (R ? 2 : 1); eye++) {
        char path[64];
        snprintf(path, sizeof path, "sdmc:/3ds/ff7-3ds/stereo/%06u-%c.bin", frame, eye ? 'R' : 'L');
        FILE *f = fopen(path, "wb");
        if (f) {
            fwrite(eye ? R : L, 1, bytes, f);
            fclose(f);
        }
    }
}
#endif

void gfxn_draw(const GfxnState *st, int prim, const GfxnVertex *v, int nv, const uint16_t *idx, int ni)
{
    PERF_SCOPE(PLAT_PERF_DRIVER);
    if (plat_shutting_down()) return;
    if (!g.ready || !st || !v || nv <= 0 || nv > MAX_VERTS)
        return;
    gfxn_frame_begin();
    if (!g.curTarget && !g.resolving && !s3d.replaying) {
        if (!s3d.decided)
            stereo_latch(0);
    } else if (g.curTarget) {
        stereo_rt_check(g.curTarget);
    }
    if (!apply_clip(st))
        return;
    int layer = 1; /* PORT(stereo): render-to-texture draws and the resolve never shift */
    if (s3d.on && !g.curTarget && !g.resolving && !s3d.replaying) {
        layer = stereo_layer(v, nv, prim != D3DPT_POINTLIST && prim != D3DPT_LINELIST && prim != D3DPT_LINESTRIP);
        if (!layer && s3d.debug == 2) {
            s3d.skipped++; /* StereoDebug=2 (noscene): only the flat layer is drawn, in both eyes */
            return;
        }
    }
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
    if (s3d.on && s3d.fill && !s3d.layer && s3d.debug != 2 && !st->blend && !isLine && !isPoint && !g.curTarget
        && !g.resolving && !s3d.replaying)
        stereo_fill_copy(st, v, nv, vb, ib, outIdx); /* PORT(stereo): halo fill, before the draw itself */
    const float *par = NULL; /* PORT(stereo): the floor's parallax for the base layer's vertices */
    if (s3d.on && fl.have && !layer && !isLine && !isPoint && !g.curTarget && !g.resolving && !s3d.replaying)
        par = floor_par(v, nv, 0);
    apply_state(st);
    if (s3d.on)
        stereo_eye(layer ? 0.0f : s3d.s); /* the live pass is the right eye (a frame gone mono keeps it) */
    if (par) {
        draw_vb(vb, par, outIdx, ib);
    } else {
        C3D_BufInfo *bufs = C3D_GetBufInfo();
        BufInfo_Init(bufs);
        BufInfo_Add(bufs, vb, sizeof(Vtx), 3, 0x210);
        C3D_DrawElements(GPU_TRIANGLES, (int)outIdx, C3D_UNSIGNED_SHORT, ib);
    }
    if (s3d.on && !s3d.mono && !g.curTarget && !g.resolving && !s3d.replaying)
        stereo_record_draw(st, vb, ib, outIdx, layer, par);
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
    if (g.curTarget)
        stereo_rt_check(g.curTarget);
    else if (!s3d.decided)
        stereo_latch(1);
    const int drewNow = g.curTarget ? g.curTarget->drew == g.frameNo : g.drew;
    if (!drewNow) {
        uint32_t rgba = ((argb & 0x00FF0000u) << 8) | ((argb & 0x0000FF00u) << 8) | ((argb & 0xFFu) << 8) | 0xFFu;
        C3D_RenderTargetClear(g.curTarget ? g.curTarget->rt : base_rt(), (C3D_ClearBits)((clearColor ? C3D_CLEAR_COLOR : 0) | (clearDepth ? C3D_CLEAR_DEPTH : 0)), rgba, 0);
        if (!g.curTarget && s3d.on && !s3d.mono)
            stereo_record_clear(clearColor, clearDepth, argb, REC_CLEAR); /* PORT(stereo): painted in the replay */
        return;
    }
    /* A clear after drawing started cannot go through the GX queue (it would run before the draws): paint it. */
    GfxnState s;
    GfxnVertex q[4];
    clear_quad(clearColor, clearDepth, argb, g.curTarget ? g.curTarget->w : GFXN_SCREEN_W,
               g.curTarget ? g.curTarget->h : GFXN_SCREEN_H, &s, q);
#ifdef STEREO_MEASURE
    sm_paint(1);
#endif
    gfxn_draw(&s, D3DPT_TRIANGLELIST, q, 4, k_quad, 6);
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
