/* Native objects behind the decomp's Direct3D 5 / DirectDraw call sites. Owned by the gfx area.
 *
 * The decomp reaches its renderer through pointers it keeps in the engine context (ddObject, d3dDevice2,
 * viewport2, the texture surfaces) and calls them through the COM-shaped interface declarations in
 * game/include/lib/com_abi.h. Nothing here creates a DirectDraw or Direct3D object: these are plain C++ objects
 * implementing the decomp's own abstract classes, so the D3D5 batch compiler, state setup and draw emitters of
 * dx_rend5/dx_spr/dx_3d2d keep running unchanged and the leaf calls (SetRenderState, SetTransform,
 * DrawIndexedPrimitive, Lock/Unlock, Load, SetEntries) land in Citro3D through gfx_c3d.cpp.
 *
 * Nothing here has run on a console or in Azahar. */
#include <stdint.h>
#include <malloc.h>
#include <stdio.h>
#include <sys/stat.h>
#include <stdlib.h>
#include <string.h>

#include "gfx_com_stubs.h"
#include "gfx_native.h"
#include "platform.h"

/* ---- constants restated from the DX5 SDK headers (the port has no SDK) ------------------------ */
enum {
    DDSD_CAPS = 0x1, DDSD_HEIGHT = 0x2, DDSD_WIDTH = 0x4, DDSD_PITCH = 0x8, DDSD_BACKBUFFERCOUNT = 0x20,
    DDSD_ZBUFFERBITDEPTH = 0x40, DDSD_PIXELFORMAT = 0x1000,
    DDPF_ALPHAPIXELS = 0x1, DDPF_PALETTEINDEXED4 = 0x8, DDPF_PALETTEINDEXED8 = 0x20, DDPF_RGB = 0x40,
    DDSCAPS_BACKBUFFER = 0x4, DDSCAPS_COMPLEX = 0x8, DDSCAPS_FLIP = 0x10, DDSCAPS_FRONTBUFFER = 0x20,
    DDSCAPS_OFFSCREENPLAIN = 0x40, DDSCAPS_PRIMARYSURFACE = 0x200, DDSCAPS_SYSTEMMEMORY = 0x800,
    DDSCAPS_TEXTURE = 0x1000, DDSCAPS_3DDEVICE = 0x2000, DDSCAPS_VIDEOMEMORY = 0x4000, DDSCAPS_ZBUFFER = 0x20000,
    DDERR_GENERIC = (int)0x80004005, DDERR_UNSUPPORTED = (int)0x80004001, DDERR_INVALIDPARAMS = (int)0x80070057,
    DDERR_OUTOFMEMORY = (int)0x8007000E
};
enum {
    RS_TEXTUREHANDLE = 1, RS_TEXTUREADDRESS = 3, RS_ZENABLE = 7, RS_ZWRITEENABLE = 14, RS_ALPHATESTENABLE = 15,
    RS_TEXTUREMAG = 17, RS_TEXTUREMIN = 18, RS_SRCBLEND = 19, RS_DESTBLEND = 20, RS_TEXTUREMAPBLEND = 21,
    RS_CULLMODE = 22, RS_ZFUNC = 23, RS_ALPHAREF = 24, RS_ALPHAFUNC = 25, RS_ALPHABLENDENABLE = 27,
    RS_COLORKEYENABLE = 41, RS_TEXTUREADDRESSU = 44, RS_TEXTUREADDRESSV = 45, RS_MAX = 64
};

#pragma pack(push, 4)
struct DDPF {
    int size, flags, fourCC, bits, rMask, gMask, bMask, aMask;
};
/* DDSURFACEDESC, 108 bytes. */
struct DDSD {
    int size, flags, height, width, pitch, backBuffers, zBits, alphaBits, reserved;
    void *surface;
    int ck[8];
    DDPF pf;
    int caps;
};
#pragma pack(pop)
static_assert(sizeof(DDSD) == 108, "DDSURFACEDESC layout");

/* ---- handle table (D3DTEXTUREHANDLE, D3DMATERIALHANDLE, D3DMATRIXHANDLE) -------------------------- */
static void **g_handles;
static unsigned g_handleCount, g_handleCap;

static unsigned handle_alloc(void *p)
{
    for (unsigned i = 1; i < g_handleCount; i++) {
        if (!g_handles[i]) {
            g_handles[i] = p;
            return i;
        }
    }
    if (g_handleCount == 0)
        g_handleCount = 1; /* slot 0 is "no handle" */
    if (g_handleCount >= g_handleCap) { /* also covers the first call, when the table is still null */
        unsigned cap = g_handleCap ? g_handleCap * 2 : 256;
        void **n = (void **)realloc(g_handles, cap * sizeof(void *));
        if (!n)
            return 0;
        g_handles = n;
        g_handleCap = cap;
    }
    g_handles[g_handleCount] = p;
    return g_handleCount++;
}
static void *handle_get(unsigned h) { return (h && h < g_handleCount) ? g_handles[h] : NULL; }
static void handle_free(unsigned h)
{
    if (h && h < g_handleCount)
        g_handles[h] = NULL;
}

#ifdef GFX_TRACE
#define TRACE(...) do { static int n_; if (n_++ < 400) plat_log(__VA_ARGS__); } while (0)
#else
#define TRACE(...) do {} while (0)
#endif

static int popcount32(unsigned v) { return __builtin_popcount(v); }
static int ctz32(unsigned v) { return v ? __builtin_ctz(v) : 0; }

static void once_stub(const char *what)
{
    static unsigned seen;
    static const char *names[16];
    for (unsigned i = 0; i < seen; i++)
        if (names[i] == what)
            return;
    if (seen < 16)
        names[seen++] = what;
    plat_log("gfx: PORT-STUB(gfx) %s is not implemented", what);
}

struct NSurface;
static void dev_forget_surface(const NSurface *s); /* clears the device bound texture */
static void draw_surface_region(NSurface *src, const int *srcRect, const int *dstRect, bool useKey);

/* ---- palette ------------------------------------------------------------------------------------ */
struct NPalette final : StubComDirectDrawPalette {
    int refs = 1;
    uint8_t e[256][4]; /* PALETTEENTRY: r, g, b, flags */
    int count = 256;
    unsigned gen = 1;
    int QueryInterface(const void *, void *ppv) override { *(void **)ppv = this; refs++; return 0; }
    int AddRef() override { return ++refs; }
    int Release() override
    {
        if (--refs > 0)
            return refs;
        delete this;
        return 0;
    }
    int SetEntries(int, int start, int cnt, int entries) override
    {
    PERF_SCOPE(PLAT_PERF_D3D);
        if (!entries || start < 0 || cnt < 0 || start + cnt > 256)
            return DDERR_INVALIDPARAMS;
        memcpy(e[start], (const void *)(intptr_t)entries, (size_t)cnt * 4);
        gen++;
        return 0;
    }
    /* FNV-1a of the 256 entries, recomputed once per change: it names a palette by its colours, since the
     * engine re-sends the same rows over and over (every texture page select copies a row in). */
    uint32_t hash()
    {
        if (hashGen != gen) {
            uint32_t h = 2166136261u;
            const uint8_t *b = &e[0][0];
            for (unsigned i = 0; i < sizeof(e); i++)
                h = (h ^ b[i]) * 16777619u;
            hashValue = h;
            hashGen = gen;
        }
        return hashValue;
    }
    uint32_t hashValue = 0;
    unsigned hashGen = 0;
};

/* ---- surface (DirectDrawSurface + Direct3DTexture2 in one object) ------------------------------- */
struct NSurface final : StubComDirectDrawSurface, StubComDirect3DTexture2 {
    int refs = 1;
    int w = 0, h = 0, bits = 16, caps = 0, pitch = 0;
    unsigned rm = 0xF800, gm = 0x07E0, bm = 0x001F, am = 0;
    bool indexed = false, isTex = false, isScreen = false, isZ = false, display = false;
    uint8_t *mem = nullptr;
    NPalette *pal = nullptr;
    bool hasKey = false;
    uint32_t key = 0;
    GfxnTex *gtex = nullptr;
    int gfmt = -1;
    NSurface *src = nullptr; /* what Load() copied from; kept for palette changes */
    unsigned palGen = 0;
    unsigned handle = 0;
    NSurface *back = nullptr; /* a primary surface's back buffer */
    bool lockedWrite = false;
    int lockFlags = 0;
    unsigned memGen = 1, upGen = 0; /* pixel memory changed / last uploaded (screen-surface and Blt sources) */
    unsigned memStamp = 0; /* the presented frame readback_into_mem last copied into mem (gfxn_readback's stamp) */
    bool lockHashed = false; /* a display lock that may only have read: lockHash is mem as Lock returned it */
    uint32_t lockHash = 0;
    /* An 8-bit texture keeps one GPU texture per palette it is drawn with; gtex is the current one. The engine
     * draws one texture page with several palettes in a frame (a field page holds tiles of many CLUTs) and
     * switches between them with PaletteChanged, flushing its batch first so the draws before keep the old
     * colours (D3DTexturePaletteChanged). Citro3D runs the frame's draws later from the texture memory, so
     * converting the new palette into the one texture in place recoloured every earlier draw of the frame,
     * and reconverting a 256x256 page per switch cost most of the frame. A variant is never rewritten: a
     * stale or evicted one is destroyed (gfxn_tex_destroy frees it after the frame that may sample it). */
    struct PalVariant {
        GfxnTex *tex;
        uint32_t hash;
        int fmt;
        unsigned lastUse;
    };
    enum { MAX_PAL_VARIANTS = 16 };
    PalVariant var[MAX_PAL_VARIANTS] = {};
    int nvar = 0;
    unsigned varClock = 0;
    const NSurface *varSrc = nullptr; /* the source pixels the variants were made from */
    unsigned varSrcGen = 0;
    bool isDisplay() const { return (caps & (DDSCAPS_BACKBUFFER | DDSCAPS_PRIMARYSURFACE)) != 0; }
    bool gtexIsVariant() const
    {
        for (int i = 0; i < nvar; i++)
            if (var[i].tex == gtex)
                return true;
        return false;
    }
    void drop_variants()
    {
        if (gtexIsVariant())
            gtex = nullptr;
        for (int i = 0; i < nvar; i++)
            gfxn_tex_destroy(var[i].tex);
        nvar = 0;
    }

    ~NSurface()
    {
        dev_forget_surface(this);
        if (handle)
            handle_free(handle);
        if (gtex && !gtexIsVariant())
            gfxn_tex_destroy(gtex);
        drop_variants();
        if (pal)
            pal->Release();
        if (src)
            src->Release();
        if (back)
            back->Release();
        free(mem);
    }
    int bytes() const { return (bits + 7) / 8; }

    /* IUnknown for both interfaces */
    int QueryInterface(const void *, void *ppv) override
    {
        /* Every QueryInterface the decomp makes on a surface asks for its Direct3DTexture2 face. */
        *(void **)ppv = static_cast<ComDirect3DTexture2 *>(this);
        refs++;
        return 0;
    }
    int AddRef() override { return ++refs; }
    int Release() override
    {
        if (--refs > 0)
            return refs;
        delete this;
        return 0;
    }

    int IsLost() override { return 0; }
    int Restore() override { return 0; }

    bool alloc()
    {
        if (mem)
            return true;
        if (!w || !h)
            return false;
        pitch = (w * bytes() + 3) & ~3;
        mem = (uint8_t *)calloc(1, (size_t)pitch * h);
        return mem != nullptr;
    }

    void fill_desc(DDSD *d)
    {
        d->flags = DDSD_CAPS | DDSD_HEIGHT | DDSD_WIDTH | DDSD_PIXELFORMAT | DDSD_PITCH;
        d->width = w;
        d->height = h;
        d->pitch = pitch ? pitch : ((w * bytes() + 3) & ~3);
        d->caps = caps;
        d->pf.size = 32;
        d->pf.flags = (indexed ? (DDPF_PALETTEINDEXED8 | DDPF_RGB) : DDPF_RGB) | (am ? DDPF_ALPHAPIXELS : 0);
        d->pf.bits = bits;
        d->pf.rMask = (int)rm;
        d->pf.gMask = (int)gm;
        d->pf.bMask = (int)bm;
        d->pf.aMask = (int)am;
    }

    int GetSurfaceDesc(void *desc) override
    {
        DDSD *d = (DDSD *)desc;
        int size = d->size;
        memset(d, 0, sizeof(*d));
        d->size = size ? size : (int)sizeof(*d);
        fill_desc(d);
        d->surface = mem;
        return 0;
    }
    int GetCaps(void *c) override
    {
        *(int *)c = caps;
        return 0;
    }
    int Lock(void *rect, void *desc, int flags, int) override
    {
    PERF_SCOPE(PLAT_PERF_D3D);
        if (!alloc())
            return DDERR_OUTOFMEMORY;
        lockFlags = flags;
        /* DDLOCK_WRITEONLY 0x20: nothing to read back. Otherwise the caller may read what the 3D path drew. */
        if (isDisplay() && !(flags & 0x20))
            readback_into_mem();
        DDSD *d = (DDSD *)desc;
        int size = d->size;
        memset(d, 0, sizeof(*d));
        d->size = size ? size : (int)sizeof(*d);
        fill_desc(d);
        d->pitch = pitch;
        int off = 0;
        if (rect) {
            const int *r = (const int *)rect;
            off = r[1] * pitch + r[0] * bytes();
        }
        d->surface = mem + off;
        lockedWrite = !(flags & 0x10); /* DDLOCK_READONLY */
        if (lockedWrite)
            memGen++;
        /* A display lock that read the frame back may only read it (GfxLockSurface passes DDLOCK_WAIT alone, e.g. for
         * the battle swirl's captures): remember the contents so Unlock can tell. */
        lockHashed = lockedWrite && isDisplay() && !(flags & 0x20);
        if (lockHashed)
            lockHash = mem_hash();
        return 0;
    }
    int Unlock(int) override
    {
    PERF_SCOPE(PLAT_PERF_D3D);
        /* Pixels written to the back buffer through Lock/Unlock are drawn over the frame as it stands (the
         * Direct3D path draws through Citro3D, so the surface memory is only a staging copy). A lock that changed
         * nothing draws nothing: redrawing the read-back frame cost about 0.2 s per lock in Azahar (a 640x480
         * conversion and upload) and painted the presented frame over this frame's draws. */
        if (lockedWrite && isDisplay() && mem && !(lockHashed && mem_hash() == lockHash)) {
            draw_surface_region(this, nullptr, nullptr, false);
        }
        lockedWrite = false;
        lockHashed = false;
        return 0;
    }
    /* FNV-1a over the pixel memory, a word at a time. */
    uint32_t mem_hash() const
    {
        uint32_t hash = 2166136261u;
        const uint32_t *words = (const uint32_t *)mem;
        for (size_t i = 0, n = (size_t)pitch * (size_t)h / 4; i < n; i++)
            hash = (hash ^ words[i]) * 16777619u;
        return hash;
    }
    void readback_into_mem();
    int SetColorKey(int, void *ck) override
    {
        hasKey = true;
        key = ck ? ((uint32_t *)ck)[0] : 0;
        return 0;
    }
    int SetPalette(int p) override
    {
        NPalette *np = (NPalette *)(intptr_t)p;
        if (np)
            np->AddRef();
        if (pal)
            pal->Release();
        pal = np;
        return 0;
    }
    int GetAttachedSurface(void *capsPtr, void *ppOut) override
    {
        int c = capsPtr ? *(int *)capsPtr : 0;
        NSurface *s = nullptr;
        if ((c & DDSCAPS_BACKBUFFER) && back)
            s = back;
        if (!s)
            return DDERR_GENERIC;
        s->AddRef();
        *(void **)ppOut = static_cast<ComDirectDrawSurface *>(s);
        return 0;
    }
    int AddAttachedSurface(int) override { return 0; }
    int Flip(int, int) override
    {
        gfxn_present();
        return 0;
    }
    int GetDC(void *) override { return DDERR_UNSUPPORTED; /* PORT-STUB(gfx): no GDI device context (debug text) */ }
    int ReleaseDC(void *) override { return 0; }
    int SetClipper(int) override { return 0; }
    int Blt(void *dstRect, int srcSurface, void *srcRect, int flags, void *fx) override;
    int BltFast(int x, int y, int srcSurface, int srcRect, int trans) override;

    /* ---- Direct3DTexture2 ---- */
    int GetHandle(int, void *out) override
    {
        if (!handle)
            handle = handle_alloc(this);
        *(int *)out = (int)handle;
        return handle ? 0 : DDERR_OUTOFMEMORY;
    }
    int PaletteChanged(int, int) override
    {
        convert(true);
        return 0;
    }
    int Load(int other) override;

    void convert(bool force);
    GfxnTex *texture()
    {
        if (display && src) {
            NPalette *p = pal ? pal : src->pal;
            if (p && p->gen != palGen)
                convert(true);
        }
        return gtex;
    }
};

static NSurface *from_tex_face(int p)
{
    return p ? static_cast<NSurface *>((ComDirect3DTexture2 *)(intptr_t)p) : nullptr;
}

static inline uint32_t expand(uint32_t v, int bits)
{
    if (bits >= 8)
        return v >> (bits - 8);
    if (bits == 0)
        return 0;
    uint32_t r = v << (8 - bits);
    r |= r >> bits;
    if (bits <= 2)
        r |= r >> (2 * bits);
    return r > 255 ? 255 : r;
}

/* Read src's pixels into ARGB, applying the palette and the colour key. */
void NSurface::convert(bool force)
{
    NSurface *s = src;
    if (!s || !s->mem || !s->w || !s->h)
        return;
    NPalette *p = pal ? pal : s->pal;
    if (!force && gtex && (!p || p->gen == palGen))
        return;
    const bool useKey = hasKey || s->hasKey;
    const uint32_t kv = hasKey ? key : s->key;
    int fmt;
    if (s->indexed)
        fmt = useKey ? GFXN_TEX_RGB5A1 : GFXN_TEX_RGB565;
    else if (s->am && popcount32(s->am) >= 8)
        fmt = GFXN_TEX_RGBA8;
    else if (s->am && popcount32(s->am) > 1)
        fmt = GFXN_TEX_RGBA4;
    else if (s->am || useKey)
        fmt = GFXN_TEX_RGB5A1;
    else
        fmt = GFXN_TEX_RGB565;
    if (s->indexed && p) {
        /* One GPU texture per (palette colours, colour key) of the current source pixels; see PalVariant. */
        if (varSrc != s || varSrcGen != s->memGen) {
            TRACE("pal variants of %p dropped (%d): source pixels changed", (void *)this, nvar);
            drop_variants();
            varSrc = s;
            varSrcGen = s->memGen;
        }
        const uint32_t vh = p->hash() ^ (useKey ? (kv * 2654435761u) | 1u : 0u);
        for (int i = 0; i < nvar; i++) {
            if (var[i].hash == vh && var[i].fmt == fmt) {
                var[i].lastUse = ++varClock;
                gtex = var[i].tex;
                gfmt = fmt;
                palGen = p->gen;
                return;
            }
        }
        int slot = nvar;
        if (nvar == MAX_PAL_VARIANTS) {
            slot = 0;
            for (int i = 1; i < nvar; i++)
                if (var[i].lastUse < var[slot].lastUse)
                    slot = i;
            TRACE("pal variant %d of %p evicted", slot, (void *)this);
            if (var[slot].tex == gtex)
                gtex = nullptr;
            gfxn_tex_destroy(var[slot].tex);
            var[slot].tex = nullptr;
        }
        GfxnTex *t = gfxn_tex_create(s->w, s->h, fmt);
        if (!t) {
            if (slot < nvar) { /* the evicted slot stays empty: move the last variant into it */
                var[slot] = var[nvar - 1];
                nvar--;
            }
            return;
        }
        if (gtex && !gtexIsVariant())
            gfxn_tex_destroy(gtex);
        var[slot].tex = t;
        var[slot].hash = vh;
        var[slot].fmt = fmt;
        var[slot].lastUse = ++varClock;
        if (slot == nvar)
            nvar++;
        gtex = t;
        gfmt = fmt;
    } else if (gtexIsVariant()) {
        gtex = nullptr; /* the variants stay owned by var[] */
    }
    if (gtex && gfmt != fmt) {
        gfxn_tex_destroy(gtex);
        gtex = nullptr;
    }
    if (!gtex) {
        gtex = gfxn_tex_create(s->w, s->h, fmt);
        gfmt = fmt;
        if (!gtex)
            return;
    }
    /* A 16-bit RGB565 source into an RGB565 texture with no colour key (the movie's two textures every frame):
     * the texels are the source's own values, so tile them straight from its rows instead of expanding every
     * pixel to ARGB and packing it back (tex_tile.h; the same bytes, checked by UPLOAD_VERIFY builds and by
     * tools/tex_tile_test.c). */
#ifndef GFX_DUMP_TEXTURES
    const bool direct565 = fmt == GFXN_TEX_RGB565 && !s->indexed && !useKey && s->bits == 16 && s->rm == 0xF800 &&
                           s->gm == 0x07E0 && s->bm == 0x001F && s->am == 0 && gfxn_tex_set_rgb565(gtex, s->mem, s->pitch);
#ifndef UPLOAD_VERIFY
    if (direct565) {
        palGen = p ? p->gen : 0;
        return;
    }
#endif
#endif
    uint32_t *out = (uint32_t *)malloc((size_t)s->w * s->h * 4);
    if (!out)
        return;
    const int rb = popcount32(s->rm), gb = popcount32(s->gm), bb = popcount32(s->bm), ab = popcount32(s->am);
    const int rs = ctz32(s->rm), gs = ctz32(s->gm), bs = ctz32(s->bm), as = ctz32(s->am);
    for (int y = 0; y < s->h; y++) {
        const uint8_t *row = s->mem + (size_t)y * s->pitch;
        uint32_t *o = out + (size_t)y * s->w;
        for (int x = 0; x < s->w; x++) {
            uint32_t px, a = 255, r, g, b;
            if (s->indexed) {
                px = row[x];
                const uint8_t *e = p ? p->e[px] : nullptr;
                r = e ? e[0] : px;
                g = e ? e[1] : px;
                b = e ? e[2] : px;
            } else {
                if (s->bits == 32)
                    px = ((const uint32_t *)row)[x];
                else if (s->bits == 16)
                    px = ((const uint16_t *)row)[x];
                else
                    px = row[x];
                r = expand((px & s->rm) >> rs, rb);
                g = expand((px & s->gm) >> gs, gb);
                b = expand((px & s->bm) >> bs, bb);
                if (s->am)
                    a = expand((px & s->am) >> as, ab);
            }
            if (useKey && px == kv)
                a = 0;
            o[x] = (a << 24) | (r << 16) | (g << 8) | b;
        }
    }
#ifdef GFX_DUMP_TEXTURES
    {
        /* Debug builds only: the first 64 converted textures as raw ARGB, for inspection on a PC. */
        static int dumped;
        if (dumped < 64 && s->isTex) {
            char path[160];
            mkdir("sdmc:/3ds/ff7-3ds/texdump", 0777);
            snprintf(path, sizeof path, "sdmc:/3ds/ff7-3ds/texdump/%03d_%dx%d_b%d_i%d_p%d_k%d.argb", dumped, s->w, s->h,
                     s->bits, s->indexed ? 1 : 0, s->pitch, useKey ? 1 : 0);
            FILE *f = fopen(path, "wb");
            if (f) {
                fwrite(out, 4, (size_t)s->w * s->h, f);
                fclose(f);
            }
            dumped++;
        }
    }
#endif
#if defined(UPLOAD_VERIFY) && !defined(GFX_DUMP_TEXTURES)
    if (direct565) {
        /* UPLOAD_VERIFY builds: compare the fast path's texture with what the general path makes of the same pixels. */
        static unsigned uploads, bad;
        static unsigned long long texels;
        const unsigned b = gfxn_tex_verify(gtex, out);
        uploads++;
        texels += (unsigned)(s->w * s->h);
        bad += b;
        if (uploads == 1 || uploads % 100 == 0 || (b && bad == b))
            plat_log("upload verify: %u direct RGB565 uploads (last %dx%d), %llu texels, %u differ", uploads, s->w, s->h,
                     texels, bad);
        free(out);
        palGen = p ? p->gen : 0;
        return;
    }
#endif
    gfxn_tex_set_pixels(gtex, out);
    free(out);
    palGen = p ? p->gen : 0;
}

int NSurface::Load(int other)
{
    PERF_SCOPE(PLAT_PERF_D3D);
    NSurface *o = from_tex_face(other);
    TRACE("Load dst %p src %p (%dx%d mem %p)", (void *)this, (void *)o, o ? o->w : 0, o ? o->h : 0, o ? (void *)o->mem : 0);
    if (!o)
        return DDERR_INVALIDPARAMS;
    display = true;
    if (o != src) {
        o->AddRef();
        if (src)
            src->Release();
        src = o;
        drop_variants();
        varSrc = nullptr;
    }
    convert(true);
    return 0;
}

static NSurface *from_dd_face(int p)
{
    return p ? static_cast<NSurface *>((ComDirectDrawSurface *)(intptr_t)p) : nullptr;
}

/* A RECT is left, top, right, bottom (ints); null or empty means the whole surface. */
static void clip_rect(const int *r, int w, int h, int out[4])
{
    out[0] = r ? r[0] : 0;
    out[1] = r ? r[1] : 0;
    out[2] = r ? r[2] : w;
    out[3] = r ? r[3] : h;
    if (out[0] < 0) out[0] = 0;
    if (out[1] < 0) out[1] = 0;
    if (out[2] > w) out[2] = w;
    if (out[3] > h) out[3] = h;
}

/* Upload src's memory (palette, colour key and pixel masks applied) once per change and draw the part [sr] of it
 * onto the current render target at [dr] (surface pixels; null: the same rectangle). The back buffer's pixels
 * live in the Citro3D frame, so a Lock/Unlock write and a Blt onto it become a textured quad drawn now. */
static void draw_surface_region(NSurface *src, const int *srcRect, const int *dstRect, bool useKey)
{
    if (!src || !src->mem || !gfxn_ready())
        return;
    if (!src->gtex || src->upGen != src->memGen || (src->pal && src->pal->gen != src->palGen)) {
        NSurface *saved = src->src;
        src->src = src;
        src->convert(true);
        src->src = saved;
        src->upGen = src->memGen;
    }
    if (!src->gtex)
        return;
    int sr[4], dr[4];
    clip_rect(srcRect, src->w, src->h, sr);
    if (sr[2] <= sr[0] || sr[3] <= sr[1])
        return;
    if (dstRect) {
        dr[0] = dstRect[0]; dr[1] = dstRect[1]; dr[2] = dstRect[2]; dr[3] = dstRect[3];
    } else {
        dr[0] = sr[0]; dr[1] = sr[1]; dr[2] = sr[2]; dr[3] = sr[3];
    }
    GfxnState st;
    memset(&st, 0, sizeof(st));
    st.tex = src->gtex;
    st.cull = 1;
    st.texBlend = 7; /* COPY */
    st.zFunc = 8;
    st.addrU = st.addrV = 3;
    st.colorKey = (useKey && (src->hasKey)) ? 1 : 0;
    GfxnVertex q[4];
    for (int i = 0; i < 4; i++) {
        q[i].x = (float)((i & 1) ? dr[2] : dr[0]);
        q[i].y = (float)((i & 2) ? dr[3] : dr[1]);
        q[i].z = 0.0f;
        q[i].w = 1.0f;
        q[i].argb = 0xFFFFFFFFu;
        q[i].u = (float)((i & 1) ? sr[2] : sr[0]) / (float)src->w;
        q[i].v = (float)((i & 2) ? sr[3] : sr[1]) / (float)src->h;
    }
    static const uint16_t quad[6] = {0, 1, 2, 2, 1, 3};
    gfxn_draw(&st, 4, q, 4, quad, 6);
}

/* Packs 0xAARRGGBB pixels into a surface's pixel format. The shifts are worked out once, not per pixel: ARMv6K has
 * no popcount or count-trailing-zeros instruction, so each is a library call. */
struct PixelPacker {
    unsigned mask[3];
    int drop[3], shift[3];
    uint32_t alpha;
    explicit PixelPacker(const NSurface *s)
    {
        const unsigned masks[3] = {s->rm, s->gm, s->bm};
        for (int c = 0; c < 3; c++) {
            const int bits = popcount32(masks[c]);
            mask[c] = masks[c];
            drop[c] = 8 - (bits > 8 ? 8 : bits);
            shift[c] = ctz32(masks[c]);
        }
        alpha = s->am;
    }
    uint32_t operator()(uint32_t argb) const
    {
        return (((((argb >> 16) & 255) >> drop[0]) << shift[0]) & mask[0]) | (((((argb >> 8) & 255) >> drop[1]) << shift[1]) & mask[1]) |
               ((((argb & 255) >> drop[2]) << shift[2]) & mask[2]) | alpha;
    }
};

/* A lock that may read a display surface gets the presented frame (gfxn_readback). The battle swirl locks the front
 * buffer four times in one frame, once per captured half: the frame is read once and packed once per surface. */
void NSurface::readback_into_mem()
{
    static uint32_t *shot;
    static unsigned shotStamp;
    if (bits != 16 && bits != 32)
        return;
    if (!shot)
        shot = (uint32_t *)malloc((size_t)GFXN_SCREEN_W * GFXN_SCREEN_H * 4);
    if (!shot || !gfxn_readback(shot, &shotStamp))
        return;
    if (memStamp == shotStamp)
        return; /* mem already holds this frame (and whatever the caller wrote into it since, as on the real front buffer) */
    memStamp = shotStamp;
    const PixelPacker pack(this);
    for (int y = 0; y < h && y < GFXN_SCREEN_H; y++) {
        uint8_t *row = mem + (size_t)y * pitch;
        for (int x = 0; x < w && x < GFXN_SCREEN_W; x++) {
            const uint32_t px = pack(shot[y * GFXN_SCREEN_W + x]);
            if (bits == 32)
                ((uint32_t *)row)[x] = px;
            else
                ((uint16_t *)row)[x] = (uint16_t)px;
        }
    }
}

int NSurface::Blt(void *dstRect, int srcSurface, void *srcRect, int flags, void *fx)
{
    PERF_SCOPE(PLAT_PERF_D3D);
    const int *dr = (const int *)dstRect, *sr = (const int *)srcRect;
    NSurface *s = from_dd_face(srcSurface);
    if (!alloc())
        return DDERR_OUTOFMEMORY;
    if (flags & 0x400) { /* DDBLT_COLORFILL: DDBLTFX.dwFillColor at +0x50 */
        const uint32_t color = fx ? *(const uint32_t *)((const char *)fx + 0x50) : 0;
        int r[4];
        clip_rect(dr, w, h, r);
        for (int y = r[1]; y < r[3]; y++) {
            uint8_t *row = mem + (size_t)y * pitch;
            for (int x = r[0]; x < r[2]; x++) {
                if (bits == 32) ((uint32_t *)row)[x] = color;
                else if (bits == 16) ((uint16_t *)row)[x] = (uint16_t)color;
                else row[x] = (uint8_t)color;
            }
        }
        memGen++;
        if (isDisplay() && r[2] > r[0] && r[3] > r[1]) {
            /* a flat quad in the colour (the surface's own format unpacked to RGB) */
            GfxnState st;
            memset(&st, 0, sizeof(st));
            st.cull = 1;
            st.texBlend = 2;
            st.zFunc = 8;
            uint32_t argb = 0xFF000000u;
            if (!indexed) {
                const int rb = popcount32(rm), gb = popcount32(gm), bb = popcount32(bm);
                argb |= (expand((color & rm) >> ctz32(rm), rb) << 16) | (expand((color & gm) >> ctz32(gm), gb) << 8) |
                        expand((color & bm) >> ctz32(bm), bb);
            }
            GfxnVertex q[4];
            for (int i = 0; i < 4; i++) {
                q[i].x = (float)((i & 1) ? r[2] : r[0]);
                q[i].y = (float)((i & 2) ? r[3] : r[1]);
                q[i].z = 0.0f;
                q[i].w = 1.0f;
                q[i].argb = argb;
                q[i].u = q[i].v = 0.0f;
            }
            static const uint16_t quad[6] = {0, 1, 2, 2, 1, 3};
            gfxn_draw(&st, 4, q, 4, quad, 6);
        }
        return 0;
    }
    if (!s || !s->alloc())
        return 0;
    if (isDisplay()) {
        draw_surface_region(s, sr, dr, (flags & 0x8000) != 0); /* DDBLT_KEYSRC */
        return 0;
    }
    /* Memory to memory: same pixel size only (the engine blits between like surfaces). */
    if (s->bytes() != bytes() || s->indexed != indexed) {
        once_stub("Blt between surfaces of different pixel formats");
        return 0;
    }
    int srr[4], drr[4];
    clip_rect(sr, s->w, s->h, srr);
    clip_rect(dr, w, h, drr);
    const int cw = (srr[2] - srr[0]) < (drr[2] - drr[0]) ? (srr[2] - srr[0]) : (drr[2] - drr[0]);
    const int ch = (srr[3] - srr[1]) < (drr[3] - drr[1]) ? (srr[3] - srr[1]) : (drr[3] - drr[1]);
    const bool key = (flags & 0x8000) && s->hasKey;
    for (int y = 0; y < ch; y++) {
        const uint8_t *from = s->mem + (size_t)(srr[1] + y) * s->pitch + (size_t)srr[0] * bytes();
        uint8_t *to = mem + (size_t)(drr[1] + y) * pitch + (size_t)drr[0] * bytes();
        if (!key) {
            memcpy(to, from, (size_t)cw * bytes());
            continue;
        }
        for (int x = 0; x < cw; x++) {
            uint32_t px = bytes() == 4 ? ((const uint32_t *)from)[x] : bytes() == 2 ? ((const uint16_t *)from)[x] : from[x];
            if (px == s->key)
                continue;
            if (bytes() == 4) ((uint32_t *)to)[x] = px;
            else if (bytes() == 2) ((uint16_t *)to)[x] = (uint16_t)px;
            else to[x] = (uint8_t)px;
        }
    }
    memGen++;
    return 0;
}

int NSurface::BltFast(int x, int y, int srcSurface, int srcRect, int trans)
{
    PERF_SCOPE(PLAT_PERF_D3D);
    NSurface *s = from_dd_face(srcSurface);
    if (!s)
        return 0;
    int sr[4];
    clip_rect((const int *)(intptr_t)srcRect, s->w, s->h, sr);
    int dr[4] = {x, y, x + (sr[2] - sr[0]), y + (sr[3] - sr[1])};
    /* DDBLTFAST_SRCCOLORKEY is 1: map onto Blt's DDBLT_KEYSRC */
    return Blt(dr, srcSurface, sr, (trans & 1) ? 0x8000 : 0, nullptr);
}

/* ---- DirectDraw ------------------------------------------------------------------------------- */
struct NDirectDraw final : StubComDirectDraw {
    int refs = 1;
    int QueryInterface(const void *, void *ppv) override { *(void **)ppv = this; refs++; return 0; }
    int AddRef() override { return ++refs; }
    int Release() override
    {
        if (--refs > 0)
            return refs;
        delete this;
        return 0;
    }
    int CreateSurface(void *desc, void *out, int) override
    {
    PERF_SCOPE(PLAT_PERF_D3D);
        const DDSD *d = (const DDSD *)desc;
        NSurface *s = new NSurface();
        if (!s)
            return DDERR_OUTOFMEMORY;
        s->caps = d->caps;
        s->w = (d->flags & DDSD_WIDTH) ? d->width : 640;
        s->h = (d->flags & DDSD_HEIGHT) ? d->height : 480;
        s->isScreen = (d->caps & (DDSCAPS_PRIMARYSURFACE | DDSCAPS_OFFSCREENPLAIN)) && !(d->caps & DDSCAPS_TEXTURE);
        s->isTex = (d->caps & DDSCAPS_TEXTURE) != 0;
        s->isZ = (d->caps & DDSCAPS_ZBUFFER) != 0;
        if ((d->flags & DDSD_PIXELFORMAT) && d->pf.flags != 0) {
            s->bits = d->pf.bits;
            s->indexed = (d->pf.flags & (DDPF_PALETTEINDEXED8 | DDPF_PALETTEINDEXED4)) != 0;
            if (s->indexed)
                s->bits = 8;
            s->rm = (unsigned)d->pf.rMask;
            s->gm = (unsigned)d->pf.gMask;
            s->bm = (unsigned)d->pf.bMask;
            s->am = (d->pf.flags & DDPF_ALPHAPIXELS) ? (unsigned)d->pf.aMask : 0u;
        } /* otherwise the display format: RGB565 */
        if (s->isTex && (d->caps & DDSCAPS_SYSTEMMEMORY))
            s->alloc();
        if (d->caps & DDSCAPS_PRIMARYSURFACE) {
            for (int i = 0; i < ((d->flags & DDSD_BACKBUFFERCOUNT) ? d->backBuffers : 0); i++) {
                NSurface *b = new NSurface();
                b->caps = DDSCAPS_BACKBUFFER | DDSCAPS_3DDEVICE;
                b->w = s->w;
                b->h = s->h;
                b->isScreen = true;
                s->back = b;
                break; /* one back buffer is enough: the driver presents through Citro3D */
            }
        }
        TRACE("CreateSurface %p caps %x flags %x %dx%d bits %d idx %d am %x", (void *)s, d->caps, d->flags, s->w, s->h, s->bits, s->indexed, s->am);
        *(void **)out = static_cast<ComDirectDrawSurface *>(s);
        return 0;
    }
    int CreatePalette(int flags, void *table, void *out, int) override
    {
        NPalette *p = new NPalette();
        memset(p->e, 0, sizeof(p->e));
        /* DDPCAPS_1BIT 0x100, 2BIT 0x200, 4BIT 0x1, 8BIT 0x4: the table holds that many PALETTEENTRYs. */
        int n = (flags & 0x4) ? 256 : (flags & 0x1) ? 16 : (flags & 0x200) ? 4 : (flags & 0x100) ? 2 : 256;
        p->count = n;
        if (table)
            memcpy(p->e, table, (size_t)n * 4);
        *(void **)out = static_cast<ComDirectDrawPalette *>(p);
        return 0;
    }
    int CreateClipper(int, void *out, int) override
    {
        *(void **)out = nullptr;
        return DDERR_UNSUPPORTED;
    }
    int GetCaps(void *hw, void *hel) override
    {
        /* Both caps blocks keep their dwSize; every capability bit stays clear. */
        (void)hw;
        (void)hel;
        return 0;
    }
    int GetDisplayMode(void *desc) override
    {
        DDSD *d = (DDSD *)desc;
        int size = d->size;
        memset(d, 0, sizeof(*d));
        d->size = size ? size : (int)sizeof(*d);
        d->flags = DDSD_HEIGHT | DDSD_WIDTH | DDSD_PIXELFORMAT;
        d->width = 640;
        d->height = 480;
        d->pf.size = 32;
        d->pf.flags = DDPF_RGB;
        d->pf.bits = 16;
        d->pf.rMask = 0xF800;
        d->pf.gMask = 0x07E0;
        d->pf.bMask = 0x001F;
        return 0;
    }
    int EnumDisplayModes(int, int, int, int) override { return 0; }
    int GetAvailableVidMem(void *, void *total, void *freeMem) override
    {
        if (total) *(int *)total = 16 * 1024 * 1024;
        if (freeMem) *(int *)freeMem = 16 * 1024 * 1024;
        return 0;
    }
};

/* ---- Direct3D device state ---------------------------------------------------------------------- */
struct NViewport final : StubComDirect3DViewport {
    int refs = 1;
    int x = 0, y = 0, w = 640, h = 480;
    float clipX = -1.0f, clipY = 1.0f, clipW = 2.0f, clipH = 2.0f;
    uint32_t bg = 0xFF000000u;
    int QueryInterface(const void *, void *ppv) override { *(void **)ppv = this; refs++; return 0; }
    int AddRef() override { return ++refs; }
    int Release() override
    {
        if (--refs > 0)
            return refs;
        delete this;
        return 0;
    }
    int SetViewport2(int data) override
    {
        const int *i = (const int *)(intptr_t)data;
        const float *f = (const float *)(intptr_t)data;
        /* D3DVIEWPORT2: size, x, y, width, height, clipX, clipY, clipWidth, clipHeight, minZ, maxZ */
        x = i[1];
        y = i[2];
        w = i[3];
        h = i[4];
        clipX = f[5];
        clipY = f[6];
        clipW = f[7];
        clipH = f[8];
        return 0;
    }
    int SetViewport(int data) override
    {
        /* D3DVIEWPORT (version 1): size, x, y, width, height, scaleX, scaleY, maxX, maxY, minZ, maxZ */
        const int *i = (const int *)(intptr_t)data;
        x = i[1];
        y = i[2];
        w = i[3];
        h = i[4];
        clipX = -1.0f;
        clipY = 1.0f;
        clipW = 2.0f;
        clipH = 2.0f;
        return 0;
    }
    int SetBackground(int mat) override;
    int Clear(int, int, int flags) override;
};

struct NMaterial final : StubComDirect3DMaterial {
    int refs = 1;
    uint32_t argb = 0xFF000000u;
    unsigned handle = 0;
    ~NMaterial()
    {
        if (handle)
            handle_free(handle);
    }
    int QueryInterface(const void *, void *ppv) override { *(void **)ppv = this; refs++; return 0; }
    int AddRef() override { return ++refs; }
    int Release() override
    {
        if (--refs > 0)
            return refs;
        delete this;
        return 0;
    }
    int SetMaterial(void *mat) override
    {
        /* D3DMATERIAL: dwSize, diffuse (r, g, b, a floats), ... */
        const float *f = (const float *)mat;
        auto c = [](float v) { return (uint32_t)(v <= 0.0f ? 0 : v >= 1.0f ? 255 : (int)(v * 255.0f + 0.5f)); };
        argb = (c(f[4]) << 24) | (c(f[1]) << 16) | (c(f[2]) << 8) | c(f[3]);
        return 0;
    }
    int GetHandle(int, void *out) override
    {
        if (!handle)
            handle = handle_alloc(this);
        *(int *)out = (int)handle;
        return 0;
    }
};

namespace {
struct DevState {
    int rs[RS_MAX];
    float world[16], view[16], proj[16], wvp[16];
    bool wvpDirty = true;
    NSurface *tex = nullptr;
    NViewport *vp = nullptr;
    NViewport *clearVp = nullptr;
    uint32_t bg = 0xFF000000u;
    bool offscreen = false;
    unsigned drawn = 0;
    GfxnVertex *scratch = nullptr;
    unsigned scratchCap = 0;
    bool init = false;
} D;
}

static void dev_forget_surface(const NSurface *s)
{
    if (D.tex == s)
        D.tex = nullptr;
}

static void dev_defaults()
{
    memset(D.rs, 0, sizeof(D.rs));
    D.rs[RS_ZENABLE] = 1;
    D.rs[RS_ZWRITEENABLE] = 1;
    D.rs[RS_ZFUNC] = 4; /* LESSEQUAL */
    D.rs[RS_CULLMODE] = 3; /* CCW */
    D.rs[RS_SRCBLEND] = 2; /* ONE */
    D.rs[RS_DESTBLEND] = 1; /* ZERO */
    D.rs[RS_ALPHAFUNC] = 8; /* ALWAYS */
    D.rs[RS_TEXTUREMAPBLEND] = 2; /* MODULATE */
    D.rs[RS_TEXTUREMAG] = 1;
    D.rs[RS_TEXTUREMIN] = 1;
    D.rs[RS_TEXTUREADDRESS] = 1;
    D.rs[RS_TEXTUREADDRESSU] = 1;
    D.rs[RS_TEXTUREADDRESSV] = 1;
    for (int i = 0; i < 16; i++)
        D.world[i] = D.view[i] = D.proj[i] = (i % 5 == 0) ? 1.0f : 0.0f;
    D.init = true;
}

static void matmul(const float *a, const float *b, float *o)
{
    float t[16];
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++)
            t[i * 4 + j] = a[i * 4] * b[j] + a[i * 4 + 1] * b[4 + j] + a[i * 4 + 2] * b[8 + j] + a[i * 4 + 3] * b[12 + j];
    memcpy(o, t, sizeof(t));
}

int NViewport::SetBackground(int mat)
{
    NMaterial *m = (NMaterial *)handle_get((unsigned)mat);
    if (m)
        bg = m->argb;
    return 0;
}

int NViewport::Clear(int, int, int flags)
{
    gfxn_clear((flags & 1) != 0, (flags & 2) != 0, bg);
    return 0;
}

static GfxnVertex *scratch_verts(unsigned n)
{
    if (n > D.scratchCap) {
        unsigned cap = n < 1024 ? 1024 : n;
        GfxnVertex *p = (GfxnVertex *)realloc(D.scratch, cap * sizeof(GfxnVertex));
        if (!p)
            return nullptr;
        D.scratch = p;
        D.scratchCap = cap;
    }
    return D.scratch;
}

/* The engine's 32-byte vertex: x y z (rhw | reserved | nx) ... */
struct RawVertex {
    float x, y, z, rhw;
    uint32_t color, specular;
    float u, v;
};

static void build_state(GfxnState *s)
{
    memset(s, 0, sizeof(*s));
    NSurface *t = D.tex;
    s->tex = t ? t->texture() : nullptr;
    s->zTest = D.rs[RS_ZENABLE] != 0;
    s->zWrite = D.rs[RS_ZWRITEENABLE] != 0;
    s->zFunc = (uint8_t)D.rs[RS_ZFUNC];
    s->blend = D.rs[RS_ALPHABLENDENABLE] != 0;
    s->srcBlend = (uint8_t)D.rs[RS_SRCBLEND];
    s->dstBlend = (uint8_t)D.rs[RS_DESTBLEND];
    s->alphaTest = D.rs[RS_ALPHATESTENABLE] != 0;
    s->alphaFunc = (uint8_t)D.rs[RS_ALPHAFUNC];
    s->alphaRef = (uint8_t)D.rs[RS_ALPHAREF];
    s->cull = (uint8_t)D.rs[RS_CULLMODE];
    s->texBlend = (uint8_t)D.rs[RS_TEXTUREMAPBLEND];
    s->linear = D.rs[RS_TEXTUREMAG] == 2;
    s->addrU = (uint8_t)(D.rs[RS_TEXTUREADDRESSU] ? D.rs[RS_TEXTUREADDRESSU] : D.rs[RS_TEXTUREADDRESS]);
    s->addrV = (uint8_t)(D.rs[RS_TEXTUREADDRESSV] ? D.rs[RS_TEXTUREADDRESSV] : D.rs[RS_TEXTUREADDRESS]);
    s->colorKey = (t && s->tex && D.rs[RS_COLORKEYENABLE] && (t->hasKey || (t->src && t->src->hasKey))) ? 1 : 0;
}

/* One DrawPrimitive / DrawIndexedPrimitive. vtxType: 1 D3DVERTEX, 2 D3DLVERTEX, 3 D3DTLVERTEX. */
static int draw(int prim, int vtxType, int pv, int nv, int pi, int ni)
{
    PERF_SCOPE(PLAT_PERF_D3D);
    if (!pv || nv <= 0)
        return 0;
    if (D.offscreen || !gfxn_ready())
        return 0;
    GfxnVertex *out = scratch_verts((unsigned)nv);
    if (!out) {
        static int logged;
        if (!logged++) {
            struct mallinfo mi = mallinfo();
            plat_log("gfx: draw: no scratch for %d vertices (prim %d type %d, %d indices); heap in use %d, free %d",
                     nv, prim, vtxType, ni, mi.uordblks, mi.fordblks);
        }
        return DDERR_OUTOFMEMORY;
    }
    const RawVertex *in = (const RawVertex *)(intptr_t)pv;
    if (vtxType == 3) {
        for (int i = 0; i < nv; i++) {
            float w = in[i].rhw != 0.0f ? 1.0f / in[i].rhw : 1.0f;
            out[i].x = in[i].x * w;
            out[i].y = in[i].y * w;
            out[i].z = in[i].z * w;
            out[i].w = w;
            out[i].argb = in[i].color;
            out[i].u = in[i].u;
            out[i].v = in[i].v;
        }
    } else {
        if (D.wvpDirty) {
            matmul(D.world, D.view, D.wvp);
            matmul(D.wvp, D.proj, D.wvp);
            D.wvpDirty = false;
        }
        const NViewport *vp = D.vp;
        const float vx = vp ? (float)vp->x : 0.0f, vy = vp ? (float)vp->y : 0.0f;
        const float vw = vp ? (float)vp->w : 640.0f, vh = vp ? (float)vp->h : 480.0f;
        const float cx0 = vp ? vp->clipX : -1.0f, cy0 = vp ? vp->clipY : 1.0f;
        const float cw0 = vp ? vp->clipW : 2.0f, ch0 = vp ? vp->clipH : 2.0f;
        const float *m = D.wvp;
        for (int i = 0; i < nv; i++) {
            const float x = in[i].x, y = in[i].y, z = in[i].z;
            const float px = x * m[0] + y * m[4] + z * m[8] + m[12];
            const float py = x * m[1] + y * m[5] + z * m[9] + m[13];
            const float pz = x * m[2] + y * m[6] + z * m[10] + m[14];
            const float pw = x * m[3] + y * m[7] + z * m[11] + m[15];
            out[i].x = vx * pw + (px - cx0 * pw) * (vw / cw0);
            out[i].y = vy * pw + (cy0 * pw - py) * (vh / ch0);
            out[i].z = pz;
            out[i].w = pw;
            out[i].argb = vtxType == 2 ? in[i].color : 0xFFFFFFFFu;
            out[i].u = in[i].u;
            out[i].v = in[i].v;
        }
    }
    GfxnState st;
    build_state(&st);
    if (D.vp) {
        /* Direct3D draws only inside the current viewport, transformed (TL) vertices included. The field relies on
         * it: its view is 640x448 and the tile rows and models running past the bottom edge are left to the clip. */
        st.clip[0] = (int16_t)D.vp->x;
        st.clip[1] = (int16_t)D.vp->y;
        st.clip[2] = (int16_t)D.vp->w;
        st.clip[3] = (int16_t)D.vp->h;
    }
    TRACE("draw prim %d vt %d nv %d ni %d tex %p gtex %p v0 %g %g %g %g uv %g %g", prim, vtxType, nv, ni, (void *)D.tex, (void *)st.tex, in[0].x, in[0].y, in[0].z, in[0].rhw, in[0].u, in[0].v);
    PERF_COUNT(vtxType == 3 ? PLAT_CTR_VT_TL : vtxType == 2 ? PLAT_CTR_VT_LV : PLAT_CTR_VT_V, 1);
    gfxn_draw(&st, prim, out, nv, pi ? (const uint16_t *)(intptr_t)pi : nullptr, pi ? ni : 0);
    D.drawn++;
    return 0;
}

struct NDevice2 final : StubComDirect3DDevice2 {
    int refs = 1;
    int QueryInterface(const void *, void *ppv) override { *(void **)ppv = this; refs++; return 0; }
    int AddRef() override { return ++refs; }
    int Release() override
    {
        if (--refs > 0)
            return refs;
        delete this;
        return 0;
    }
    int BeginScene() override
    {
    PERF_SCOPE(PLAT_PERF_D3D);
        gfxn_frame_begin();
        return 0;
    }
    int EndScene() override { return 0; }
    int AddViewport(int) override { return 0; }
    int DeleteViewport(int vp) override
    {
        if ((NViewport *)(intptr_t)vp == D.vp)
            D.vp = nullptr;
        return 0;
    }
    int SetCurrentViewport(int vp) override
    {
        D.vp = (NViewport *)(intptr_t)vp;
        return 0;
    }
    int SetRenderTarget(int target, int) override
    {
    PERF_SCOPE(PLAT_PERF_D3D);
        /* The only render target the port has is the screen. Draws aimed at any other surface (the engine's
         * render-a-model-into-a-texture slots) are dropped instead of painted over the screen. */
        NSurface *s = from_dd_face(target);
        D.offscreen = false;
        if (s && !s->isDisplay() && !s->isScreen && gfxn_ready()) {
            /* Render-to-texture: the surface's own GPU texture becomes the render target; later draws that bind this
             * surface's handle sample what was drawn. */
            if (!s->gtex) {
                const int fmt = s->am && popcount32(s->am) >= 8 ? GFXN_TEX_RGBA8 : s->am ? GFXN_TEX_RGBA4 : GFXN_TEX_RGB565;
                s->gtex = gfxn_tex_create(s->w, s->h, fmt == GFXN_TEX_RGB565 ? GFXN_TEX_RGBA8 : fmt);
                s->gfmt = fmt;
            }
            if (!s->gtex || !gfxn_set_target(s->gtex))
                D.offscreen = true; /* drop the draws rather than paint them over the screen */
        } else if (gfxn_ready()) {
            gfxn_set_target(nullptr);
        }
        return 0;
    }
    int SetRenderState(int type, int value) override
    {
        if (type == RS_TEXTUREHANDLE) {
            D.tex = (NSurface *)handle_get((unsigned)value);
            TRACE("TEXTUREHANDLE %d -> %p", value, (void *)D.tex);
        } else if (type > 0 && type < RS_MAX) {
            D.rs[type] = value;
        }
        return 0;
    }
    int SetLightState(int, int) override { return 0; }
    int SetTransform(int type, int mat) override
    {
        if (!mat)
            return DDERR_INVALIDPARAMS;
        const float *m = (const float *)(intptr_t)mat;
        float *dst = type == 1 ? D.world : type == 2 ? D.view : type == 3 ? D.proj : nullptr;
        if (!dst)
            return 0;
        memcpy(dst, m, 64);
        D.wvpDirty = true;
        return 0;
    }
    int DrawPrimitive(int prim, int vt, int pv, int nv, int) override { return draw(prim, vt, pv, nv, 0, 0); }
    int DrawIndexedPrimitive(int prim, int vt, int pv, int nv, int pi, int ni, int) override
    {
        return draw(prim, vt, pv, nv, pi, ni);
    }
};

struct NDevice final : StubComDirect3DDevice {
    int refs = 1;
    int QueryInterface(const void *, void *ppv) override { *(void **)ppv = this; refs++; return 0; }
    int AddRef() override { return ++refs; }
    int Release() override
    {
        if (--refs > 0)
            return refs;
        delete this;
        return 0;
    }
    int AddViewport(int) override { return 0; }
    int DeleteViewport(int) override { return 0; }
    int BeginScene() override
    {
        gfxn_frame_begin();
        return 0;
    }
    int EndScene() override { return 0; }
    int CreateExecuteBuffer(void *, void *out, int) override
    {
        *(void **)out = nullptr;
        return DDERR_UNSUPPORTED; /* execute buffers: the engine runs the Direct3D 5 path */
    }
    int CreateMatrix(void *out) override
    {
        float *m = (float *)calloc(16, sizeof(float));
        if (!m)
            return DDERR_OUTOFMEMORY;
        m[0] = m[5] = m[10] = m[15] = 1.0f;
        *(int *)out = (int)handle_alloc(m);
        return 0;
    }
    int SetMatrix(int h, int mat) override
    {
        float *m = (float *)handle_get((unsigned)h);
        if (!m || !mat)
            return DDERR_INVALIDPARAMS;
        memcpy(m, (const void *)(intptr_t)mat, 64);
        return 0;
    }
    int GetMatrix(int h, int mat) override
    {
        float *m = (float *)handle_get((unsigned)h);
        if (!m || !mat)
            return DDERR_INVALIDPARAMS;
        memcpy((void *)(intptr_t)mat, m, 64);
        return 0;
    }
    int DeleteMatrix(int h) override
    {
        free(handle_get((unsigned)h));
        handle_free((unsigned)h);
        return 0;
    }
    int GetCaps(void *, void *) override { return 0; }
};

struct NDirect3D final : StubComDirect3D, StubComDirect3D2 {
    int refs = 1;
    int QueryInterface(const void *, void *ppv) override { *(void **)ppv = this; refs++; return 0; }
    int AddRef() override { return ++refs; }
    int Release() override
    {
        if (--refs > 0)
            return refs;
        delete this;
        return 0;
    }
    int CreateMaterial(void *out, int) override
    {
        *(void **)out = static_cast<ComDirect3DMaterial *>(new NMaterial());
        return 0;
    }
    int CreateViewport(void *out, int) override
    {
        *(void **)out = static_cast<ComDirect3DViewport *>(new NViewport());
        return 0;
    }
    int CreateDevice(const void *, int, void *out) override
    {
        if (!D.init)
            dev_defaults();
        *(void **)out = static_cast<ComDirect3DDevice2 *>(new NDevice2());
        return 0;
    }
};

/* ---- entry points for directx.cpp ------------------------------------------------------------- */
extern "C" {

void *Gfx3dsCreateDirectDraw(void) { return static_cast<ComDirectDraw *>(new NDirectDraw()); }
void *Gfx3dsCreateDirect3D(void) { return static_cast<ComDirect3D *>(new NDirect3D()); }
void *Gfx3dsDirect3D2Of(void *d3d) { return static_cast<ComDirect3D2 *>(static_cast<NDirect3D *>((ComDirect3D *)d3d)); }
void *Gfx3dsCreateDevice1(void)
{
    if (!D.init)
        dev_defaults();
    return static_cast<ComDirect3DDevice *>(new NDevice());
}

/* Feed the texture formats the port can convert to the decomp's own enumeration callback (the way
 * IDirect3DDevice::EnumTextureFormats did): 8-bit palettized, ARGB4444, ARGB1555, RGB565 and ARGB8888. */
void Gfx3dsEnumTextureFormats(int (*cb)(void *desc, int arg), int arg)
{
    struct F { int flags, bits; unsigned r, g, b, a; };
    static const F fmts[] = {
        {DDPF_RGB | DDPF_PALETTEINDEXED8, 8, 0, 0, 0, 0},
        {DDPF_RGB, 16, 0xF800, 0x07E0, 0x001F, 0},
        {DDPF_RGB | DDPF_ALPHAPIXELS, 16, 0x7C00, 0x03E0, 0x001F, 0x8000},
        {DDPF_RGB | DDPF_ALPHAPIXELS, 16, 0x0F00, 0x00F0, 0x000F, 0xF000},
        {DDPF_RGB | DDPF_ALPHAPIXELS, 32, 0x00FF0000, 0x0000FF00, 0x000000FF, 0xFF000000},
    };
    for (const F &f : fmts) {
        DDSD d;
        memset(&d, 0, sizeof(d));
        d.size = sizeof(d);
        d.flags = DDSD_PIXELFORMAT | DDSD_CAPS;
        d.pf.size = 32;
        d.pf.flags = f.flags;
        d.pf.bits = f.bits;
        d.pf.rMask = (int)f.r;
        d.pf.gMask = (int)f.g;
        d.pf.bMask = (int)f.b;
        d.pf.aMask = (int)f.a;
        d.caps = DDSCAPS_TEXTURE;
        if (!cb(&d, arg))
            break;
    }
}

/* The decomp's DDSurfaceSetSrcColorKey etc. need nothing more; these are for the frame loop. */
void Gfx3dsPresent(void) { gfxn_present(); }
int Gfx3dsDrawCount(void) { return (int)D.drawn; }

} /* extern "C" */
