/* The graphics area's native back end: a thin Citro3D layer (gfx_c3d.cpp) under the objects that the
 * decomp's Direct3D 5 code talks to (gfx_com.cpp). Owned by the gfx area.
 *
 * gfxn_draw takes vertices in the game's own 640x480 screen space (see GfxnVertex). The top screen shows
 * that area pillarboxed to 320x240. */
#ifndef FF7_3DS_GFX_NATIVE_H
#define FF7_3DS_GFX_NATIVE_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#define GFXN_SCREEN_W 640
#define GFXN_SCREEN_H 480

typedef struct GfxnTex GfxnTex;

/* One vertex in homogeneous game-screen space: (sx*w, sy*w, sz*w, w) with sx 0..640, sy 0..480 (down) and
 * sz 0..1 (0 near). The GPU clips against w, so triangles crossing the near plane stay correct. */
typedef struct GfxnVertex {
    float x, y, z, w;
    uint32_t argb; /* D3DCOLOR */
    float u, v;
} GfxnVertex;

/* Render state of one draw, already reduced to the D3D5 enum values the decomp sets. */
typedef struct GfxnState {
    GfxnTex *tex; /* null: untextured */
    uint8_t zTest, zWrite, zFunc; /* zFunc: D3DCMP_* */
    uint8_t blend, srcBlend, dstBlend; /* D3DBLEND_* */
    uint8_t alphaTest, alphaFunc, alphaRef; /* alphaRef is 0..255 */
    uint8_t cull; /* D3DCULL_*: 1 none, 2 cw, 3 ccw */
    uint8_t texBlend; /* D3DTBLEND_*: 1 decal, 2 modulate, 7 copy ... */
    uint8_t linear; /* bilinear filtering */
    uint8_t addrU, addrV; /* D3DTADDRESS_*: 1 wrap, 2 mirror, 3 clamp */
    uint8_t colorKey; /* the texture's key pixels are alpha 0: alpha-test them out */
    /* The Direct3D viewport (x, y, w, h in pixels of the render target) the draw is clipped to: Direct3D clips
     * every primitive, transformed vertices included, to the current viewport. w = 0: not clipped (DirectDraw
     * blits, clears and the driver's own passes). */
    int16_t clip[4];
} GfxnState;

int gfxn_init(void);
void gfxn_exit(void);
int gfxn_ready(void);

/* Frame control. begin is idempotent within a frame; present ends it and swaps. */
void gfxn_frame_begin(void);
void gfxn_present(void);
/* Clear the colour (argb) and/or depth of the whole 640x480 area. */
void gfxn_clear(int clearColor, int clearDepth, uint32_t argb);

/* Render-to-texture: draw and clear into t until the next call; null returns to the top screen. 0: unsupported. */
int gfxn_set_target(GfxnTex *t);
/* Read the last presented 640x480 frame (the front buffer) as 0xAARRGGBB, top row first. *stamp (may be null) names
 * the frame argb already holds; it is not read again within the same frame. 0: not available. */
int gfxn_readback(uint32_t *argb, unsigned *stamp);

/* prim: D3DPT_TRIANGLELIST / TRIANGLESTRIP / TRIANGLEFAN / LINELIST / LINESTRIP / POINTLIST.
 * idx may be null (then the vertices are used in order). */
void gfxn_draw(const GfxnState *st, int prim, const GfxnVertex *v, int nv, const uint16_t *idx, int ni);

/* Textures. Pixels are D3DCOLOR ARGB, w*h, top row first. A non-power-of-two size is padded. */
GfxnTex *gfxn_tex_create(int w, int h, int fmt);
#define GFXN_TEX_RGBA8 0 /* full alpha */
#define GFXN_TEX_RGBA4 1 /* 4-bit alpha */
#define GFXN_TEX_RGB5A1 2 /* 1-bit alpha: colour-keyed or opaque */
#define GFXN_TEX_RGB565 3 /* opaque */
void gfxn_tex_set_pixels(GfxnTex *t, const uint32_t *argb);
/* The fast path for a 16-bit RGB565 source into an RGB565 texture: src is w x h RGB565, rows pitch bytes apart,
 * moved into tile order unchanged (tex_tile.h). The same bytes gfxn_tex_set_pixels writes from the source's ARGB.
 * Returns 0 and writes nothing unless t is an RGB565 texture (a render target's texture is RGBA8): use
 * gfxn_tex_set_pixels then. */
int gfxn_tex_set_rgb565(GfxnTex *t, const void *src, int pitch);
#ifdef UPLOAD_VERIFY
/* UPLOAD_VERIFY builds: how many texels of t differ from what gfxn_tex_set_pixels(t, argb) would write. */
unsigned gfxn_tex_verify(const GfxnTex *t, const uint32_t *argb);
#endif
void gfxn_tex_destroy(GfxnTex *t);

/* Memory accounting for the log. */
void gfxn_stats(unsigned *drawCalls, unsigned *vertexBytesDropped);

#ifdef GFX_TRACE
/* GFX_TRACE builds: the field background trace that tools/scroll_check.py reads. The field marks its background
 * page draws (mark 1 ... mark 0) and reports what it computed; at present the driver logs one line per frame:
 *   BGTRACE f=<frame> logic=<8> drawn=<8> expect=<x0,y0,x1,y1,tiles> vp=<x,y,w,h> out=<x0,y0,x1,y1,draws>
 *           clip=<x,y,w,h | none | mixed>
 * logic: the scroll the frame's camera update computed (layer 2 x,y, layer 3 x,y, layer 4 x,y, model projection
 * offset x,y); drawn: the same values as the background and models were drawn with; expect: the bounds of the
 * tiles the field emitted this frame (game pixels); vp: the field's Direct3D viewport; out: the bounds of the
 * vertices the marked draws really sent to the GPU; clip: the rectangle they were clipped to. */
enum { GFXN_BGT_LOGIC, GFXN_BGT_DRAWN, GFXN_BGT_EXPECT, GFXN_BGT_VP, GFXN_BGT_N };
void gfxn_trace_bg_mark(int on);
void gfxn_trace_bg_set(int what, const int v[8]);
/* PORT(stereo): the visible field entities' positions projected to the screen (x, y, z/w per entity, game pixels),
 * once per stereo field frame. StereoDump's field probes log each one's lowest model pixels and the floor at the same
 * rows beside them (STEREOFEET, tools/stereo_check.py's feet probe). */
void gfxn_trace_feet(const float *p, int n);
/* The PC 3D viewer's camera (SceneDump, gfx_c3d.cpp scene_capture): the context's screen projection, projection x
 * viewport (row vectors, clip = (x, y, z, 1) * pv), and the field's walkmesh in field space (n triangles of the game's
 * 8-byte vertices, x, y, z shorts) with the matrix that projects it to the screen (built). */
void gfxn_trace_projection(const float *pv);
void gfxn_trace_walkmesh(const float *built, const short *v, unsigned n);
#endif

#ifdef STEREO_MEASURE
/* Stage 5.0 measurement (port/3ds/stereo_measure.cpp): the game marks flat (UI) draws and reports field tile depth branches. */
void gfxn_sm_layer(int flat);
void gfxn_sm_bg(int on);
void gfxn_sm_branch(int b);
void gfxn_sm_tile_layer(int layer); /* Stage 5c.0: the background layer (1..4) of the next tiles */
void gfxn_sm_tile(int zMicro);      /* one emitted tile, its z times 10^6 */
/* the driver's hooks */
void sm_init(void);
void sm_frame_begin(void);
void sm_set_target(int toTexture);
void sm_clear(int color, int depth, int rt);
void sm_paint(int on);
void sm_draw(const GfxnState *st, int prim, const GfxnVertex *v, int nv, const uint16_t *idx, int ni, int rt, int tw, int th, int tfmt);
void sm_present(unsigned sizeWords, unsigned offWords, unsigned usageBytes);
#endif

#ifdef __cplusplus
}
#endif
#endif
