/* Stage 5.0 of the stereo plan: measurements only, built with -DSTEREO_MEASURE (tools/dkp make EXTRA_DEFS="-DGFX_TRACE
 * -DSTEREO_MEASURE"). Nothing here changes what is drawn. The driver (gfx_c3d.cpp) and the game (the SM_LAYER and
 * field-depth hooks) report into this file; it keeps per-mode counters and logs cumulative SM* lines every 120
 * presents (docs/performance-logging.md, "Stereo measurement"). tools/stereo_measure_report.py reads them. */
#ifdef STEREO_MEASURE
#include <3ds.h>
#include <math.h>
#include <string.h>
#include <stdio.h>

#include "gfx_native.h"
#include "platform.h"

enum { D3DPT_POINTLIST = 1, D3DPT_LINELIST, D3DPT_LINESTRIP, D3DPT_TRIANGLELIST, D3DPT_TRIANGLESTRIP, D3DPT_TRIANGLEFAN };

extern "C" void plat_perf_read_state(int *mode, int *field_id, int *formation_id);

enum { C_FIELD, C_BATTLE, C_WORLD, C_MENU, C_MINIGAME, C_CREDITS, C_OTHER, C_N };
static const char *const k_cls[C_N] = {"field", "battle", "world", "menu", "minigame", "credits", "other"};
/* z/w category of a base draw */
enum { Z_PERSP, Z_BG, Z_FLAT, Z_TAGGED, Z_N };
static const char *const k_cat[Z_N] = {"persp", "bg", "flat_untagged", "tagged_flat"};
/* z bins: 90 of 0.01 over 0..0.9, then 100 of 0.001 over 0.9..1 (Stage 5c.0: the field's depth lives in the last
 * 10%), then z<0, then z>1 */
enum { NB = 192, NB_FINE = 90 };
static int zbin(float z)
{
    if (z < 0.0f)
        return NB - 2;
    if (z > 1.0f)
        return NB - 1;
    if (z < 0.9f)
        return (int)(z * 100.0f);
    const int b = NB_FINE + (int)((z - 0.9f) * 1000.0f);
    return b > NB - 3 ? NB - 3 : b;
}
static float zbin_mid(int i)
{
    return i < NB_FINE ? ((float)i + 0.5f) / 100.0f : 0.9f + ((float)(i - NB_FINE) + 0.5f) / 1000.0f;
}

struct FlatKey {
    int cls, tw, th, tfmt, zTest, blend, bx0, by0, bx1, by1, zq;
    unsigned n;
    double area;
};
enum { NFLAT = 256, NFIELD = 24 };

static struct {
    int layer, bg, frameCls, latched, inPaint, firstOp; /* firstOp: 0 none yet, 1 full clear, 2 draw, 3 partial clear */
    unsigned fDraws, fRtDraws;
    unsigned presents;
    unsigned frames[C_N], changed[C_N];
    unsigned long long dSum[C_N], rSum[C_N];
    unsigned dMax[C_N], rMax[C_N];
    unsigned long long vSum[C_N]; /* vertices */
    unsigned clrC[C_N], clrD[C_N], clrBoth[C_N], clrPaint[C_N], clrRt[C_N], sw[C_N];
    unsigned first[C_N][4];
    unsigned framesRtBeforeBase[C_N];
    unsigned cmdHw[C_N], cmdHwAll, usageHw;
    unsigned vramInit, vramMin;
    unsigned skipped[C_N], skipZero[C_N], skipBehind[C_N], skipCat[C_N][Z_N]; /* triangles with a vertex at w <= 0: all three at 0, all behind, by category */
    double hist[C_N][Z_N][NB];
    double area[C_N][Z_N];
    unsigned nTri[C_N][Z_N];
    FlatKey flat[NFLAT];
    int nFlat;
    unsigned branch[NFIELD][6];
    int branchField[NFIELD], nBranchField;
    unsigned branchAll[6];
    /* Stage 5c.0: emitted background tiles per field and layer (1..4), binned by z like the draws */
    int tileLayer, tileField[NFIELD], nTileField, tileChanged[NFIELD];
    unsigned tileHist[NFIELD][4][NB], tileN[NFIELD][4];
    int tileMin[NFIELD][4], tileMax[NFIELD][4];
} S;

static int classify(int *fieldId)
{
    int mode, field, formation;
    plat_perf_read_state(&mode, &field, &formation);
    if (fieldId)
        *fieldId = field;
    switch (mode) {
    case 0x01: case 0x0D: case 0x10: return C_FIELD;
    case 0x02: case 0x17: return C_BATTLE;
    case 0x03: return C_WORLD;
    case 0x05: case 0x11: case 0x14: case 0x15: case 0x16: case 0x1A: return C_MENU;
    case 0x06: case 0x07: case 0x08: case 0x09: case 0x0A: case 0x0B: return C_MINIGAME;
    case 0x19: case 0x1B: case 0x1C: return C_CREDITS;
    }
    return C_OTHER;
}

extern "C" void gfxn_sm_layer(int flat) { S.layer = flat; }
extern "C" void gfxn_sm_bg(int on) { S.bg = on; }

extern "C" void gfxn_sm_branch(int b)
{
    int f, i;
    classify(&f);
    if (b < 0 || b > 5)
        return;
    S.branchAll[b]++;
    for (i = 0; i < S.nBranchField && S.branchField[i] != f; i++) {}
    if (i == S.nBranchField) {
        if (i == NFIELD)
            return;
        S.branchField[i] = f;
        S.nBranchField++;
    }
    S.branch[i][b]++;
}

extern "C" void gfxn_sm_tile_layer(int layer) { S.tileLayer = layer; }

extern "C" void gfxn_sm_tile(int zMicro)
{
    int f, i;
    const int l = S.tileLayer - 1;
    classify(&f);
    if (l < 0 || l > 3)
        return;
    for (i = 0; i < S.nTileField && S.tileField[i] != f; i++) {}
    if (i == S.nTileField) {
        if (i == NFIELD)
            return;
        S.tileField[i] = f;
        S.nTileField++;
    }
    if (!S.tileN[i][l] || zMicro < S.tileMin[i][l])
        S.tileMin[i][l] = zMicro;
    if (!S.tileN[i][l] || zMicro > S.tileMax[i][l])
        S.tileMax[i][l] = zMicro;
    S.tileN[i][l]++;
    S.tileHist[i][l][zbin((float)zMicro / 1000000.0f)]++;
    S.tileChanged[i] = 1;
}

void sm_init(void)
{
    S.vramInit = S.vramMin = vramSpaceFree();
    plat_log("SMVRAM init_free=%u", S.vramInit);
}

void sm_frame_begin(void)
{
    S.frameCls = classify(NULL);
    S.latched = 1;
    S.fDraws = S.fRtDraws = 0;
    S.firstOp = 0;
    S.layer = 0;
    S.bg = 0;
    S.tileLayer = 0;
}

static void first_op(int kind)
{
    if (!S.firstOp)
        S.firstOp = kind;
}

void sm_set_target(int toTexture)
{
    S.sw[S.frameCls]++;
    (void)toTexture;
}

/* A clear (not the painted draw it can turn into: that is reported through sm_paint). rt: into a render target. */
void sm_clear(int color, int depth, int rt)
{
    const int c = S.frameCls;
    if (rt) {
        S.clrRt[c]++;
        return;
    }
    if (color) S.clrC[c]++;
    if (depth) S.clrD[c]++;
    if (color && depth) S.clrBoth[c]++;
    first_op(color && depth ? 1 : 3);
}

void sm_paint(int on)
{
    S.inPaint = on;
    if (on)
        S.clrPaint[S.frameCls]++;
}

static int cat_of(const GfxnVertex *v, int nv)
{
    if (S.layer)
        return Z_TAGGED;
    if (S.bg)
        return Z_BG; /* Stage 5c.0: inside the background marks a page batch is "bg" even when its tiles mix depths */
    int flat = 1;
    for (int i = 0; i < nv && flat; i++)
        if (fabsf(v[i].w - 1.0f) > 1e-3f || fabsf(v[i].z - v[0].z) > 1e-6f)
            flat = 0;
    if (!flat)
        return Z_PERSP;
    return Z_FLAT;
}

static void note_flat(const GfxnState *st, const GfxnVertex *v, int nv, int tw, int th, int tfmt, double area)
{
    FlatKey k;
    float x0 = 1e9f, y0 = 1e9f, x1 = -1e9f, y1 = -1e9f;
    for (int i = 0; i < nv; i++) {
        x0 = v[i].x < x0 ? v[i].x : x0; x1 = v[i].x > x1 ? v[i].x : x1;
        y0 = v[i].y < y0 ? v[i].y : y0; y1 = v[i].y > y1 ? v[i].y : y1;
    }
    memset(&k, 0, sizeof k);
    k.cls = S.frameCls; k.tw = tw; k.th = th; k.tfmt = tfmt; k.zTest = st->zTest; k.blend = st->blend;
    k.bx0 = (int)x0 / 16; k.by0 = (int)y0 / 16; k.bx1 = (int)x1 / 16; k.by1 = (int)y1 / 16;
    k.zq = (int)(v[0].z * 1000.0f);
    for (int i = 0; i < S.nFlat; i++) {
        FlatKey *f = &S.flat[i];
        if (f->cls == k.cls && f->tw == k.tw && f->th == k.th && f->tfmt == k.tfmt && f->zTest == k.zTest && f->blend == k.blend &&
            f->bx0 == k.bx0 && f->by0 == k.by0 && f->bx1 == k.bx1 && f->by1 == k.by1 && f->zq == k.zq) {
            f->n++;
            f->area += area;
            return;
        }
    }
    if (S.nFlat < NFLAT) {
        k.n = 1;
        k.area = area;
        S.flat[S.nFlat++] = k;
    }
}

/* One accepted draw (after the GPU call was queued). tex: size and format of the bound texture, 0 for none. */
void sm_draw(const GfxnState *st, int prim, const GfxnVertex *v, int nv, const uint16_t *idx, int ni, int rt, int tw, int th,
             int tfmt)
{
    const int c = S.frameCls;
    if (S.inPaint)
        return; /* the painted form of a clear: counted as a clear */
    if (rt) {
        S.fRtDraws++;
        return;
    }
    S.fDraws++;
    S.vSum[c] += (unsigned)nv;
    first_op(2);
    const int cat = cat_of(v, nv);
    if (prim != D3DPT_TRIANGLELIST && prim != D3DPT_TRIANGLESTRIP && prim != D3DPT_TRIANGLEFAN)
        return; /* lines and points are not area */
    const unsigned src = idx ? (unsigned)ni : (unsigned)nv;
    const unsigned ntri = prim == D3DPT_TRIANGLELIST ? src / 3 : src >= 3 ? src - 2 : 0;
    double drawArea = 0;
    for (unsigned t = 0; t < ntri; t++) {
        unsigned k[3];
        for (int j = 0; j < 3; j++) {
            unsigned i = t * 3 + j;
            if (prim == D3DPT_TRIANGLESTRIP)
                k[j] = (t & 1) ? (j == 0 ? t + 1 : j == 1 ? t : t + 2) : t + j;
            else if (prim == D3DPT_TRIANGLEFAN)
                k[j] = j == 0 ? 0 : t + j;
            else
                k[j] = i;
            if (idx)
                k[j] = idx[k[j]];
            if (k[j] >= (unsigned)nv)
                k[j] = 0;
        }
        const GfxnVertex *a = &v[k[0]], *b = &v[k[1]], *d = &v[k[2]];
        if (a->w <= 0 || b->w <= 0 || d->w <= 0) {
            S.skipped[c]++;
            if (a->w == 0 && b->w == 0 && d->w == 0)
                S.skipZero[c]++;
            else if (a->w < 0 && b->w < 0 && d->w < 0)
                S.skipBehind[c]++;
            S.skipCat[c][cat]++;
            continue;
        }
        const float ax = a->x / a->w, ay = a->y / a->w, bx = b->x / b->w, by = b->y / b->w, dx = d->x / d->w, dy = d->y / d->w;
        double ar = fabs((double)(bx - ax) * (dy - ay) - (double)(dx - ax) * (by - ay)) * 0.5;
        /* the share of the bounding box inside the 640x480 screen */
        const float mnx = fminf(ax, fminf(bx, dx)), mxx = fmaxf(ax, fmaxf(bx, dx));
        const float mny = fminf(ay, fminf(by, dy)), mxy = fmaxf(ay, fmaxf(by, dy));
        const float bw = mxx - mnx, bh = mxy - mny;
        if (bw > 0 && bh > 0) {
            const float cw = fminf(mxx, 640.0f) - fmaxf(mnx, 0.0f), ch = fminf(mxy, 480.0f) - fmaxf(mny, 0.0f);
            ar *= (cw > 0 && ch > 0) ? (double)(cw * ch) / ((double)bw * bh) : 0.0;
        }
        if (ar <= 0)
            continue;
        const float z = (a->z / a->w + b->z / b->w + d->z / d->w) * (1.0f / 3.0f);
        S.hist[c][cat][zbin(z)] += ar;
        S.area[c][cat] += ar;
        S.nTri[c][cat]++;
        drawArea += ar;
    }
    if (cat == Z_FLAT && drawArea > 0)
        note_flat(st, v, nv, tw, th, tfmt, drawArea);
}

static float pct(const double *h, double total, double p)
{
    double acc = 0, want = total * p;
    for (int i = 0; i < NB; i++) {
        acc += h[i];
        if (acc >= want) {
            if (i == NB - 2) return -1.0f;
            if (i == NB - 1) return 2.0f;
            return zbin_mid(i);
        }
    }
    return 2.0f;
}

static void report(void)
{
    for (int c = 0; c < C_N; c++) {
        if (!S.changed[c])
            continue;
        S.changed[c] = 0;
        const double n = S.frames[c] ? S.frames[c] : 1;
        plat_log("SM cls=%s frames=%u draws_avg=%.1f draws_max=%u rtdraws_avg=%.2f rtdraws_max=%u verts_avg=%.0f clear_color=%u "
                 "clear_depth=%u clear_both=%u clear_painted=%u clear_rt=%u switches_avg=%.2f first_fullclear=%u first_draw=%u "
                 "first_partial=%u first_none=%u cmd_hw=%u skipped_tri=%u skip_w0=%u skip_behind=%u skip_persp=%u skip_flat=%u skip_bg=%u",
                 k_cls[c], S.frames[c], S.dSum[c] / n, S.dMax[c], S.rSum[c] / n, S.rMax[c], S.vSum[c] / n, S.clrC[c], S.clrD[c],
                 S.clrBoth[c], S.clrPaint[c], S.clrRt[c], S.sw[c] / n, S.first[c][1], S.first[c][2], S.first[c][3], S.first[c][0],
                 S.cmdHw[c], S.skipped[c], S.skipZero[c], S.skipBehind[c], S.skipCat[c][Z_PERSP], S.skipCat[c][Z_FLAT], S.skipCat[c][Z_BG]);
        for (int z = 0; z < Z_N; z++) {
            if (S.area[c][z] <= 0)
                continue;
            const double *h = S.hist[c][z];
            plat_log("SMZ cls=%s cat=%s area=%.0f tri=%u p10=%.4f p25=%.4f p50=%.4f p75=%.4f p90=%.4f", k_cls[c], k_cat[z],
                     S.area[c][z], S.nTri[c][z], pct(h, S.area[c][z], 0.10), pct(h, S.area[c][z], 0.25), pct(h, S.area[c][z], 0.50),
                     pct(h, S.area[c][z], 0.75), pct(h, S.area[c][z], 0.90));
        }
        /* scene = persp + bg (everything the eye shift would act on) */
        {
            double tot = S.area[c][Z_PERSP] + S.area[c][Z_BG], h[NB];
            for (int i = 0; i < NB; i++)
                h[i] = S.hist[c][Z_PERSP][i] + S.hist[c][Z_BG][i];
            if (tot > 0)
                plat_log("SMZ cls=%s cat=scene area=%.0f tri=%u p10=%.4f p25=%.4f p50=%.4f p75=%.4f p90=%.4f", k_cls[c], tot,
                         S.nTri[c][Z_PERSP] + S.nTri[c][Z_BG], pct(h, tot, 0.10), pct(h, tot, 0.25), pct(h, tot, 0.50),
                         pct(h, tot, 0.75), pct(h, tot, 0.90));
        }
        /* top flat_untagged groups by area */
        {
            int used[12], nu = 0;
            for (int r = 0; r < 12; r++) {
                int best = -1;
                for (int i = 0; i < S.nFlat; i++) {
                    if (S.flat[i].cls != c)
                        continue;
                    int dup = 0;
                    for (int u = 0; u < nu; u++)
                        dup |= used[u] == i;
                    if (!dup && (best < 0 || S.flat[i].area > S.flat[best].area))
                        best = i;
                }
                if (best < 0)
                    break;
                used[nu++] = best;
                const FlatKey *f = &S.flat[best];
                plat_log("SMF cls=%s tex=%dx%d/%d ztest=%d blend=%d box16=%d,%d,%d,%d z=%.3f draws=%u area=%.0f", k_cls[c], f->tw, f->th,
                         f->tfmt, f->zTest, f->blend, f->bx0, f->by0, f->bx1, f->by1, f->zq / 1000.0f, f->n, f->area);
            }
        }
    }
    plat_log("SMT calls lt1=%u le_thr4=%u ge4095=%u outrange=%u projected=%u", S.branchAll[0], S.branchAll[1], S.branchAll[2], S.branchAll[3],
             S.branchAll[4]);
    for (int i = 0; i < S.nBranchField; i++)
        plat_log("SMT field=%d lt1=%u le_thr4=%u ge4095=%u outrange=%u projected=%u", S.branchField[i], S.branch[i][0], S.branch[i][1],
                 S.branch[i][2], S.branch[i][3], S.branch[i][4]);
    /* SMTILE: per field and layer, the emitted tiles (one per tile per frame), the z range (exact), the percentiles
     * (bin middles), and how many z bins hold a tile (0.01 wide below 0.9, 0.001 above) */
    for (int i = 0; i < S.nTileField; i++) {
        if (!S.tileChanged[i])
            continue;
        S.tileChanged[i] = 0;
        for (int l = 0; l < 4; l++) {
            unsigned bins = 0;
            double h[NB];
            for (int b = 0; b < NB; b++) {
                h[b] = S.tileHist[i][l][b];
                bins += S.tileHist[i][l][b] != 0;
            }
            if (!S.tileN[i][l])
                continue;
            const double n = S.tileN[i][l];
            plat_log("SMTILE field=%d layer=%d n=%u bins=%u min=%.6f p10=%.4f p25=%.4f p50=%.4f p75=%.4f p90=%.4f max=%.6f",
                     S.tileField[i], l + 1, S.tileN[i][l], bins, S.tileMin[i][l] / 1e6, pct(h, n, 0.10), pct(h, n, 0.25),
                     pct(h, n, 0.50), pct(h, n, 0.75), pct(h, n, 0.90), S.tileMax[i][l] / 1e6);
        }
    }
    plat_log("SMVRAM init_free=%u min_free=%u cmd_hw_all=%u", S.vramInit, S.vramMin, S.cmdHwAll);
}

/* At present, before the frame ends. sizeWords/offWords: GPUCMD_GetBuffer after the last split (citro3d moves the buffer on at
 * each split, so the frame's fill is 0x80000 bytes minus what is left, plus the open chunk); usageBytes: C3D_GetCmdBufUsage(). */
void sm_present(unsigned sizeWords, unsigned offWords, unsigned usageBytes)
{
    const unsigned cmdBytes = (0x20000u - sizeWords + offWords) * 4u;
    if (!S.presents)
        plat_log("SMCMD first present: size_words=%u off_words=%u usage_bytes=%u", sizeWords, offWords, usageBytes);
    if (usageBytes > S.usageHw) S.usageHw = usageBytes;
    const int c = S.frameCls;
    if (!S.latched)
        return;
    S.latched = 0;
    S.frames[c]++;
    S.changed[c] = 1;
    S.dSum[c] += S.fDraws;
    S.rSum[c] += S.fRtDraws;
    if (S.fDraws > S.dMax[c]) S.dMax[c] = S.fDraws;
    if (S.fRtDraws > S.rMax[c]) S.rMax[c] = S.fRtDraws;
    S.first[c][S.firstOp]++;
    if (cmdBytes > S.cmdHw[c]) S.cmdHw[c] = cmdBytes;
    if (cmdBytes > S.cmdHwAll) S.cmdHwAll = cmdBytes;
    const unsigned vr = vramSpaceFree();
    if (vr < S.vramMin) S.vramMin = vr;
    if (++S.presents % 120 == 0)
        report();
}
#endif
