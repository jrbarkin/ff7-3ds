/* Performance logging (docs/performance-logging.md). Compiled out by -DPERF_OFF.
 *
 * Everything on the game thread is arithmetic on RAM: per frame a handful of svcGetSystemTick reads
 * and counter updates, once per second a row per context is formatted into a RAM buffer. File I/O
 * happens only on a low-priority worker thread, which the main loop wakes every 5 s. The cost of
 * all of it is measured (ticks spent inside these functions) and written in the ovh_us column. */
#ifndef PERF_OFF
#include <3ds.h>
#include <malloc.h>
#include <stdio.h>
#include <string.h>
#include <sys/stat.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#include "platform.h"

/* ---- tuning, in one place ------------------------------------------------------------------ */

#define SPIKE_US 100000u      /* a frame longer than this gets its own row */
#define SPIKES_PER_SEC 16     /* cap, so a loading screen cannot flood the file */
#define FLUSH_MS 5000u        /* hand the buffer to the writer this often */
#define BUF_BYTES (48 * 1024) /* per buffer; two of them */
#define HIST_FINE 80          /* 0.5 ms buckets: 0..40 ms */
#define HIST_COARSE 80        /* 2 ms buckets: 40..200 ms */
#define HIST_N (HIST_FINE + HIST_COARSE + 1) /* the last collects everything above 200 ms (reports max) */
#define SLOTS 16              /* contexts seen within one second; the last is the overflow slot */
#define OVERFLOW_KEY ((7u << 16) | 0xffffu) /* "other", sub 65535: more contexts than slots in one second */

/* Frame-time budgets per context class (a frame over its budget counts as "over"). */
enum { C_CREDITS, C_MENU, C_FIELD, C_BATTLE, C_WORLD, C_MOVIE, C_MINIGAME, C_OTHER, C_N };
static const struct { const char *name; uint32_t budget_us; } k_class[C_N] = {
    { "credits", 16700 }, { "menu", 16700 },  { "field", 33300 },    { "battle", 66700 },
    { "world", 33300 },   { "movie", 66700 }, { "minigame", 33300 }, { "other", 33300 },
};

extern void plat_perf_read_state(int *mode, int *field_id, int *formation_id);

/* ---- state ---------------------------------------------------------------------------------- */

typedef struct {
    uint32_t key; /* class << 16 | sub */
    uint32_t frames, over, span_us, max_us;
    uint32_t ph[PLAT_PERF_NPHASE]; /* ticks */
    uint32_t tex_n, tex_bytes, sd_n, sd_bytes, sd_ticks, ovh_ticks;
#ifdef PERF_DETAIL
    uint32_t ctr[PLAT_CTR_ALL], hooks;
#endif
    uint16_t hist[HIST_N];
} Slot;

static struct {
    int up, failed;
    FILE *fp;
    char path[96];
    uint64_t t_start, t_last_frame, t_sec, t_flush;
    uint32_t sec_no;
    /* phases of the frame in progress */
    uint8_t stack[8];
    int depth;
    uint64_t mark;
    int64_t acc[PLAT_PERF_NPHASE];
    /* counters of the frame in progress (the SD ones are bumped from any thread) */
    uint32_t f_tex_n, f_tex_bytes, f_ovh; /* f_ovh is bumped from any thread (SD reads) */
    uint32_t f_sd_n, f_sd_bytes, f_sd_ticks;
    /* aggregation */
    Slot slot[SLOTS];
    int nslots;
    int spikes_this_sec;
    uint32_t spike_total, marker_total, pending_markers;
    int pending_pace; /* 1 + vblank: a pace change to write as a marker row */
    int movie;
    uint32_t prev_held;
    /* memory */
    int32_t tex_mem;
    uint32_t heap_kb, linear_kb, tex_kb;
    uint32_t heap_peak_kb, tex_peak_kb, linear_min_kb;
    /* output buffers */
    char *buf, *spare;
    uint32_t len, spare_len;
    uint32_t dropped, slot_overflow;
    Thread th;
    LightEvent wake;
    int busy, quit;
} P;

#ifdef PERF_DETAIL
uint32_t plat_perf_ctr[PLAT_CTR_ALL], plat_perf_hooks;
static void calibrate_hooks(void);
static uint32_t s_hook_ticks_x16; /* calibrated cost of one dbegin/dend hook, in 1/16 tick */
#endif

static char s_bufA[BUF_BYTES], s_bufB[BUF_BYTES];

#define TICKS_PER_MS 268112u /* 268.111856 MHz */

static inline uint32_t ticks_to_us(uint32_t t) /* saturates at ~8 s */
{
    if (t > 0x7fffffffu)
        t = 0x7fffffffu;
    return (uint32_t)(((uint64_t)t * 16019311u) >> 32); /* 1e6 / 268111856 * 2^32 */
}

/* ---- tiny formatter (no printf on the hot path) ------------------------------------------ */

static char *put_u(char *p, uint32_t v)
{
    char t[10];
    int n = 0;
    do {
        t[n++] = (char)('0' + v % 10);
        v /= 10;
    } while (v);
    while (n)
        *p++ = t[--n];
    return p;
}

/* microseconds as milliseconds with three decimals */
static char *put_ms(char *p, uint32_t us)
{
    uint32_t f = us % 1000;
    p = put_u(p, us / 1000);
    *p++ = '.';
    *p++ = (char)('0' + f / 100);
    *p++ = (char)('0' + f / 10 % 10);
    *p++ = (char)('0' + f % 10);
    return p;
}

static char *put_s(char *p, const char *s)
{
    while (*s)
        *p++ = *s++;
    return p;
}

#define COMMA(p) (*(p)++ = ',')

/* ---- rows ------------------------------------------------------------------------------------ */

static const char k_columns[] =
    "kind,t_s,ctx,sub,frames,span_ms,p50_ms,p95_ms,max_ms,over,budget_ms,"
    "input_ms,game_ms,render_ms,wait_ms,sound_ms,tex_ms,movie_ms,other_ms,"
    "tex_n,tex_kb,sd_n,sd_kb,sd_ms,heap_kb,linear_free_kb,tex_mem_kb,ovh_us,note"
#ifdef PERF_DETAIL
    ",d3d_ms,driver_ms,gte_ms,draws,verts,tex_binds,state_changes,rt_switches,hooks,l1_ms,l2_ms,l3_ms,l4_ms,l5_ms,steps,"
    "vsync_ms,gpuwait_ms,resolve_ms,ui_ms,frame_end_ms,gpu_ms,vb1,vb2,vb3,vb4,vb5,vb6,vt_tl,vt_lv,vt_v,pr_list,pr_strip,pr_fan,pr_line,stereo_ms"
#endif
    "\n";

static char *row_start(void)
{
    if (P.len + 640 > BUF_BYTES) {
        P.dropped++;
        return NULL;
    }
    return P.buf + P.len;
}

static void memory_sample(void)
{
    struct mallinfo mi = mallinfo();
    P.heap_kb = (uint32_t)mi.uordblks >> 10;
    P.linear_kb = linearSpaceFree() >> 10;
    P.tex_kb = (uint32_t)P.tex_mem >> 10;
    if (P.heap_kb > P.heap_peak_kb)
        P.heap_peak_kb = P.heap_kb;
    if (P.tex_kb > P.tex_peak_kb)
        P.tex_peak_kb = P.tex_kb;
    if (P.linear_kb < P.linear_min_kb)
        P.linear_min_kb = P.linear_kb;
}

/* heap_kb,linear_free_kb,tex_mem_kb,ovh_us */
static char *put_mem(char *p, uint32_t ovh_us)
{
    p = put_u(p, P.heap_kb);
    COMMA(p);
    p = put_u(p, P.linear_kb);
    COMMA(p);
    p = put_u(p, P.tex_kb);
    COMMA(p);
    return put_u(p, ovh_us);
}

static const char *class_of(uint32_t key) { return k_class[key >> 16].name; }

static inline uint32_t hist_bucket(uint32_t us)
{
    if (us < 40000u)
        return us / 500u;
    if (us < 200000u)
        return HIST_FINE + (us - 40000u) / 2000u;
    return HIST_N - 1;
}

static uint32_t percentile_us(const Slot *s, uint32_t pct)
{
    uint32_t need = (s->frames * pct + 99) / 100, acc = 0, i, v;
    if (need == 0)
        need = 1;
    for (i = 0; i < HIST_N; i++) {
        acc += s->hist[i];
        if (acc >= need)
            break;
    }
    if (i >= HIST_N - 1)
        return s->max_us; /* in the overflow bucket: report the max */
    v = i < HIST_FINE ? i * 500u + 250u : 40000u + (i - HIST_FINE) * 2000u + 1000u;
    return v > s->max_us ? s->max_us : v;
}

static void emit_second(const Slot *s)
{
    char *p = row_start(), *q;
    uint32_t i, n = s->frames;
    if (!p)
        return;
    q = put_s(p, "second,");
    q = put_u(q, P.sec_no);
    COMMA(q);
    q = put_s(q, class_of(s->key));
    COMMA(q);
    q = put_u(q, s->key & 0xffff);
    COMMA(q);
    q = put_u(q, n);
    COMMA(q);
    q = put_ms(q, s->span_us);
    COMMA(q);
    q = put_ms(q, percentile_us(s, 50));
    COMMA(q);
    q = put_ms(q, percentile_us(s, 95));
    COMMA(q);
    q = put_ms(q, s->max_us);
    COMMA(q);
    q = put_u(q, s->over);
    COMMA(q);
    q = put_ms(q, k_class[s->key >> 16].budget_us);
    for (i = 0; i < PLAT_PERF_NBASE; i++) {
        COMMA(q);
        q = put_ms(q, (uint32_t)((uint64_t)s->ph[i] * 1000u / TICKS_PER_MS / n));
    }
    COMMA(q);
    q = put_u(q, s->tex_n);
    COMMA(q);
    q = put_u(q, s->tex_bytes >> 10);
    COMMA(q);
    q = put_u(q, s->sd_n);
    COMMA(q);
    q = put_u(q, s->sd_bytes >> 10);
    COMMA(q);
    q = put_ms(q, ticks_to_us(s->sd_ticks));
    COMMA(q);
    q = put_mem(q, (uint32_t)((uint64_t)s->ovh_ticks * 1000u / TICKS_PER_MS / n));
    COMMA(q); /* note (empty) */
#ifdef PERF_DETAIL
    for (i = PLAT_PERF_NBASE; i < PLAT_PERF_L1; i++) {
        COMMA(q);
        q = put_ms(q, (uint32_t)((uint64_t)s->ph[i] * 1000u / TICKS_PER_MS / n));
    }
    for (i = 0; i < PLAT_CTR_N; i++) {
        COMMA(q);
        q = put_u(q, s->ctr[i]);
    }
    COMMA(q);
    q = put_u(q, s->hooks);
    for (i = PLAT_PERF_L1; i < PLAT_PERF_VSYNC; i++) { /* logic sub-phases */
        COMMA(q);
        q = put_ms(q, (uint32_t)((uint64_t)s->ph[i] * 1000u / TICKS_PER_MS / n));
    }
    COMMA(q);
    q = put_u(q, s->ctr[PLAT_CTR_STEP]);
    for (i = PLAT_PERF_VSYNC; i <= PLAT_PERF_FRAMEEND; i++) { /* Stage 0 splits, appended last */
        COMMA(q);
        q = put_ms(q, (uint32_t)((uint64_t)s->ph[i] * 1000u / TICKS_PER_MS / n));
    }
    COMMA(q);
    q = put_ms(q, s->ctr[PLAT_CTR_GPU_US] / n);
    for (i = PLAT_CTR_VB1; i < PLAT_CTR_ALL; i++) {
        COMMA(q);
        q = put_u(q, s->ctr[i]);
    }
    COMMA(q); /* Stage 5a: the stereo replay, appended after the counters */
    q = put_ms(q, (uint32_t)((uint64_t)s->ph[PLAT_PERF_STEREO] * 1000u / TICKS_PER_MS / n));
#endif
    *q++ = '\n';
    P.len += (uint32_t)(q - p);
}

static void emit_spike(uint32_t key, uint32_t us, const uint32_t *ph, uint32_t ovh_ticks)
{
    char *p = row_start(), *q;
    uint32_t i;
    if (!p)
        return;
    q = put_s(p, "spike,");
    q = put_u(q, P.sec_no);
    COMMA(q);
    q = put_s(q, class_of(key));
    COMMA(q);
    q = put_u(q, key & 0xffff);
    COMMA(q);
    q = put_s(q, "1,");
    q = put_ms(q, us); /* span */
    q = put_s(q, ",,,");
    q = put_ms(q, us); /* max */
    COMMA(q);
    q = put_s(q, "1,");
    q = put_ms(q, k_class[key >> 16].budget_us);
    for (i = 0; i < PLAT_PERF_NBASE; i++) {
        COMMA(q);
        q = put_ms(q, ticks_to_us(ph[i]));
    }
    q = put_s(q, ",,,,,,");
    q = put_mem(q, ticks_to_us(ovh_ticks));
    COMMA(q);
    *q++ = '\n';
    P.len += (uint32_t)(q - p);
}

static void emit_marker(uint32_t key, uint32_t last_us, const char *pace_note)
{
    char *p = row_start(), *q;
    if (!p)
        return;
    q = put_s(p, "marker,");
    q = put_u(q, P.sec_no);
    COMMA(q);
    q = put_s(q, class_of(key));
    COMMA(q);
    q = put_u(q, key & 0xffff);
    q = put_s(q, ",,,,,"); /* frames, span, p50, p95 empty */
    q = put_ms(q, last_us); /* max_ms: the frame the press landed in */
    q = put_s(q, ",,,,,,,,,,,,,,,,"); /* over .. sd_ms empty */
    q = put_mem(q, 0);
    if (pace_note) { /* pace=vblank|game: perf_report.py and pacing_check.py split the session here */
        *q++ = ',';
        q = put_s(q, pace_note);
    } else {
        q = put_s(q, ",felt slow #");
        q = put_u(q, P.marker_total);
    }
    *q++ = '\n';
    P.len += (uint32_t)(q - p);
}

/* ---- writer ---------------------------------------------------------------------------------- */

static void write_out(const char *b, uint32_t n)
{
    if (P.fp && n) {
        fwrite(b, 1, n, P.fp);
        fflush(P.fp);
        fsync(fileno(P.fp)); /* on the writer thread: push it to the card, not just to the OS */
    }
}

static void writer_main(void *arg)
{
    (void)arg;
    for (;;) {
        LightEvent_Wait(&P.wake);
        if (__atomic_load_n(&P.quit, __ATOMIC_ACQUIRE))
            break;
        write_out(P.spare, P.spare_len);
        P.spare_len = 0;
        __atomic_store_n(&P.busy, 0, __ATOMIC_RELEASE);
    }
}

/* Main thread: give the filled buffer to the writer (no file I/O here). */
static void hand_off(void)
{
    char *t;
    if (!P.len)
        return;
    if (!P.th) { /* no worker thread: write inline */
        write_out(P.buf, P.len);
        P.len = 0;
        return;
    }
    if (__atomic_load_n(&P.busy, __ATOMIC_ACQUIRE))
        return; /* still writing the last batch; this one keeps growing */
    t = P.buf;
    P.buf = P.spare;
    P.spare = t;
    P.spare_len = P.len;
    P.len = 0;
    __atomic_store_n(&P.busy, 1, __ATOMIC_RELEASE);
    LightEvent_Signal(&P.wake);
}

/* ---- setup ----------------------------------------------------------------------------------- */

static void start_session(void)
{
    time_t now = time(NULL);
    struct tm tm;
    bool is_new = false;
    char hdr[768], stamp[24];
    int n;

    atexit(plat_perf_shutdown); /* the fatal-error path calls exit(): still write what we have */
    P.up = 1; /* whatever happens below, do not retry */
    localtime_r(&now, &tm);
    snprintf(stamp, sizeof stamp, "%04d%02d%02d-%02d%02d%02d", tm.tm_year + 1900, tm.tm_mon + 1, tm.tm_mday,
             tm.tm_hour, tm.tm_min, tm.tm_sec);
    snprintf(P.path, sizeof P.path, "%sperf", plat_root_dir());
    mkdir(P.path, 0777);
    snprintf(P.path, sizeof P.path, "%sperf/session-%s.csv", plat_root_dir(), stamp);
    P.fp = fopen(P.path, "w");
    if (!P.fp) {
        plat_log("perf: cannot open %s", P.path);
        P.failed = 1;
        return;
    }
    if (R_FAILED(APT_CheckNew3DS(&is_new)))
        is_new = false;
    n = snprintf(hdr, sizeof hdr,
                 "# ff7-3ds-perf 1\n# build=%s %s\n# console=%s\n# clock=%s\n# session=%s\n# spike_us=%u\n%s", __DATE__,
                 __TIME__, is_new ? "New3DS" : "Old3DS",
#ifdef O3DS_TEST
                 "268MHz o3ds_test=1", /* a New 3DS running in its Old 3DS mode (make O3DS_TEST=1) */
#else
                 is_new ? "804MHz" : "268MHz",
#endif
                 stamp, SPIKE_US, k_columns);
    fwrite(hdr, 1, (size_t)n, P.fp);
    fflush(P.fp);
    P.buf = s_bufA;
    P.spare = s_bufB;
    P.linear_min_kb = 0xffffffffu;
    LightEvent_Init(&P.wake, RESET_ONESHOT);
    {
        s32 prio = 0x30;
        svcGetThreadPriority(&prio, CUR_THREAD_HANDLE);
        /* One level below the main thread, on its core: it runs only while the game thread waits. */
        P.th = threadCreate(writer_main, NULL, 8 * 1024, prio + 1 > 0x3f ? 0x3f : prio + 1, -2, false);
    }
    P.t_start = P.t_last_frame = P.t_sec = P.t_flush = svcGetSystemTick();
    P.mark = P.t_start;
    /* SD reads (and their hook cost) from before the session started belong to no frame: boot loads 150k tiny
     * reads, and counting their hook time against the first two frames gave ovh 111 ms on a 35 ms frame. */
    __atomic_store_n(&P.f_ovh, 0, __ATOMIC_RELAXED);
    __atomic_store_n(&P.f_sd_n, 0, __ATOMIC_RELAXED);
    __atomic_store_n(&P.f_sd_bytes, 0, __ATOMIC_RELAXED);
    __atomic_store_n(&P.f_sd_ticks, 0, __ATOMIC_RELAXED);
    P.f_tex_n = P.f_tex_bytes = 0;
#ifdef PERF_DETAIL
    calibrate_hooks();
#endif
    memory_sample();
    plat_log("perf: logging to %s%s", P.path, P.th ? "" : " (no writer thread; writing inline every 5 s)");
}

/* ---- frame ----------------------------------------------------------------------------------- */

static uint32_t classify(void)
{
    int mode, field, formation, cls, sub = 0;
    plat_perf_read_state(&mode, &field, &formation);
    switch (mode) {
    case 0x01: case 0x0D: case 0x10: cls = C_FIELD; sub = field; break;
    case 0x02: case 0x17: cls = C_BATTLE; sub = formation; break;
    case 0x03: cls = C_WORLD; break;
    case 0x05: case 0x11: case 0x14: case 0x15: case 0x16: case 0x1A: cls = C_MENU; break;
    case 0x06: case 0x07: case 0x08: case 0x09: case 0x0A: case 0x0B: cls = C_MINIGAME; break;
    case 0x19: case 0x1B: case 0x1C: cls = C_CREDITS; break;
    default: cls = C_OTHER; break;
    }
    if (P.movie) {
        cls = C_MOVIE;
        sub = 0;
    }
    return ((uint32_t)cls << 16) | (uint32_t)(sub & 0xffff);
}

static Slot *slot_for(uint32_t key)
{
    int i;
    for (i = 0; i < P.nslots; i++)
        if (P.slot[i].key == key)
            return &P.slot[i];
    if (P.nslots < SLOTS - 1) {
        Slot *s = &P.slot[P.nslots++];
        memset(s, 0, sizeof *s);
        s->key = key;
        return s;
    }
    /* More contexts in one second than slots: merge into a visible overflow slot and count it. */
    P.slot_overflow++;
    for (i = 0; i < P.nslots; i++)
        if (P.slot[i].key == OVERFLOW_KEY)
            return &P.slot[i];
    {
        Slot *s = &P.slot[SLOTS - 1];
        memset(s, 0, sizeof *s);
        s->key = OVERFLOW_KEY;
        for (i = P.nslots; i < SLOTS - 1; i++)
            P.slot[i].frames = 0;
        P.nslots = SLOTS;
        return s;
    }
}

static void charge(uint64_t now)
{
    int top = P.depth ? P.stack[P.depth - 1] : PLAT_PERF_OTHER;
    P.acc[top] += (int64_t)(now - P.mark);
    P.mark = now;
}

void plat_perf_phase_begin(int phase)
{
    uint64_t now;
    if (!P.up || P.failed)
        return;
    now = svcGetSystemTick();
    charge(now);
    if (P.depth < (int)sizeof P.stack)
        P.stack[P.depth++] = (uint8_t)phase;
    __atomic_fetch_add(&P.f_ovh, (uint32_t)(svcGetSystemTick() - now), __ATOMIC_RELAXED);
}

void plat_perf_phase_end(int phase)
{
    uint64_t now;
    (void)phase;
    if (!P.up || P.failed)
        return;
    now = svcGetSystemTick();
    charge(now);
    if (P.depth)
        P.depth--;
    __atomic_fetch_add(&P.f_ovh, (uint32_t)(svcGetSystemTick() - now), __ATOMIC_RELAXED);
}

void plat_perf_credit(int phase, uint32_t ticks)
{
    int top;
    uint64_t now;
    if (!P.up || P.failed)
        return;
    now = svcGetSystemTick();
    charge(now); /* bring the open phase up to date first, so the debit below cannot go negative */
    top = P.depth ? P.stack[P.depth - 1] : PLAT_PERF_OTHER;
    P.acc[phase] += ticks;
    P.acc[top] -= ticks;
    __atomic_fetch_add(&P.f_ovh, (uint32_t)(svcGetSystemTick() - now), __ATOMIC_RELAXED);
}

#ifdef PERF_DETAIL
/* Lean sub-phase hooks: one tick read each and no self-timing; their cost is calibrated once per session
 * (calibrate_hooks) and charged to ovh_us as hooks * cost. Game thread only. */
void plat_perf_dbegin(int phase)
{
    if (!P.up || P.failed || P.depth >= (int)sizeof P.stack)
        return;
    charge(svcGetSystemTick());
    P.stack[P.depth++] = (uint8_t)phase;
    plat_perf_hooks++;
}

void plat_perf_dend(void)
{
    if (!P.up || P.failed || !P.depth)
        return;
    charge(svcGetSystemTick());
    P.depth--;
    plat_perf_hooks++;
}

static void calibrate_hooks(void)
{
    int i;
    uint64_t t0 = svcGetSystemTick();
    for (i = 0; i < 512; i++) {
        plat_perf_dbegin(PLAT_PERF_GTE);
        plat_perf_dend();
    }
    s_hook_ticks_x16 = (uint32_t)(((svcGetSystemTick() - t0) * 16u) / 1024u);
    for (i = 0; i < PLAT_PERF_NPHASE; i++)
        P.acc[i] = 0;
    P.depth = 0;
    plat_perf_hooks = 0;
    P.mark = svcGetSystemTick();
}
#endif

void plat_perf_note_tex(uint32_t bytes)
{
    P.f_tex_n++;
    P.f_tex_bytes += bytes;
}

void plat_perf_tex_mem(int32_t delta) { P.tex_mem += delta; }

void plat_perf_note_sd(uint32_t bytes, uint32_t ticks)
{
    uint64_t t0 = svcGetSystemTick();
    __atomic_fetch_add(&P.f_sd_n, 1, __ATOMIC_RELAXED);
    __atomic_fetch_add(&P.f_sd_bytes, bytes, __ATOMIC_RELAXED);
    __atomic_fetch_add(&P.f_sd_ticks, ticks, __ATOMIC_RELAXED);
    __atomic_fetch_add(&P.f_ovh, (uint32_t)(svcGetSystemTick() - t0), __ATOMIC_RELAXED);
}

void plat_perf_movie_active(int active) { P.movie = active; }

void plat_perf_marker(void) { P.pending_markers++; }
void plat_perf_pace_marker(int vblank) { P.pending_pace = 1 + (vblank != 0); }

#define CHORD (KEY_L | KEY_R | KEY_SELECT)

static void flush_second(uint64_t now)
{
    int i;
    memory_sample();
    for (i = 0; i < P.nslots; i++)
        if (P.slot[i].frames)
            emit_second(&P.slot[i]);
    P.nslots = 0;
    P.sec_no = (uint32_t)((now - P.t_start) / SYSCLOCK_ARM11);
    P.spikes_this_sec = 0;
    P.t_sec = now;
}

void plat_perf_frame_begin(void)
{
    uint64_t now, dt64;
    uint32_t dt, us, held, key, i, fovh;
    uint32_t ph[PLAT_PERF_NPHASE];
    Slot *s;

    if (P.failed)
        return;
    if (!P.up) {
        start_session();
        if (P.failed)
            return;
    }
    now = svcGetSystemTick();
    charge(now);
    dt64 = now - P.t_last_frame;
    P.t_last_frame = now;
    dt = dt64 > 0x7fffffffu ? 0x7fffffffu : (uint32_t)dt64;
    us = ticks_to_us(dt);
    key = classify();

    for (i = 0; i < PLAT_PERF_NPHASE; i++) { /* a credit can leave a phase negative: clamp, saturate */
        int64_t a = P.acc[i];
        ph[i] = a <= 0 ? 0 : a > 0x7fffffff ? 0x7fffffffu : (uint32_t)a;
        P.acc[i] = 0;
    }
    P.depth = 0;

    s = slot_for(key);
    s->frames++;
    s->span_us += us;
    if (us > s->max_us)
        s->max_us = us;
    if (us > k_class[key >> 16].budget_us)
        s->over++;
    s->hist[hist_bucket(us)]++;
    for (i = 0; i < PLAT_PERF_NPHASE; i++)
        s->ph[i] += ph[i];
    s->tex_n += P.f_tex_n;
    s->tex_bytes += P.f_tex_bytes;
    s->sd_n += __atomic_exchange_n(&P.f_sd_n, 0, __ATOMIC_RELAXED);
    s->sd_bytes += __atomic_exchange_n(&P.f_sd_bytes, 0, __ATOMIC_RELAXED);
    s->sd_ticks += __atomic_exchange_n(&P.f_sd_ticks, 0, __ATOMIC_RELAXED);
    fovh = __atomic_exchange_n(&P.f_ovh, 0, __ATOMIC_RELAXED);
    s->ovh_ticks += fovh;
    P.f_tex_n = P.f_tex_bytes = 0;
#ifdef PERF_DETAIL
    for (i = 0; i < PLAT_CTR_ALL; i++) {
        s->ctr[i] += plat_perf_ctr[i];
        plat_perf_ctr[i] = 0;
    }
    s->hooks += plat_perf_hooks;
    s->ovh_ticks += (uint32_t)(((uint64_t)plat_perf_hooks * s_hook_ticks_x16) >> 4);
    fovh += (uint32_t)(((uint64_t)plat_perf_hooks * s_hook_ticks_x16) >> 4);
    plat_perf_hooks = 0;
#endif

    if (us > SPIKE_US && P.spikes_this_sec < SPIKES_PER_SEC) {
        P.spikes_this_sec++;
        P.spike_total++;
        emit_spike(key, us, ph, fovh);
    }

    /* Markers: the chord on its rising edge, or a request from the UI. */
    held = hidKeysHeld();
    if ((held & CHORD) == CHORD && (P.prev_held & CHORD) != CHORD)
        P.pending_markers++;
    P.prev_held = held;
    while (P.pending_markers) {
        P.pending_markers--;
        P.marker_total++;
        emit_marker(key, us, NULL);
    }
    if (P.pending_pace) {
        emit_marker(key, us, P.pending_pace == 2 ? "pace=vblank" : "pace=game");
        P.pending_pace = 0;
    }

    if (now - P.t_sec >= SYSCLOCK_ARM11)
        flush_second(now);
    if (now - P.t_flush >= (uint64_t)FLUSH_MS * TICKS_PER_MS) {
        P.t_flush = now;
        if (P.nslots) /* do not leave the second in progress behind in RAM */
            flush_second(now);
        hand_off();
    }
    P.mark = svcGetSystemTick();
    __atomic_fetch_add(&P.f_ovh, (uint32_t)(P.mark - now), __ATOMIC_RELAXED);
}

void plat_perf_shutdown(void)
{
    char tail[200];
    int n;
    if (!P.up || P.failed)
        return;
    flush_second(svcGetSystemTick());
    if (P.th) {
        /* let a batch in flight finish, then stop the writer */
        __atomic_store_n(&P.quit, 1, __ATOMIC_RELEASE);
        LightEvent_Signal(&P.wake);
        if (R_SUCCEEDED(threadJoin(P.th, 2000000000ull))) {
            threadFree(P.th);
            if (P.spare_len)
                write_out(P.spare, P.spare_len);
        } else {
            /* The writer is still inside fwrite: do not free it or touch the file; leave the rows behind. */
            P.dropped++;
            P.failed = 1;
            return;
        }
        P.th = NULL;
        P.spare_len = 0;
    }
    write_out(P.buf, P.len);
    P.len = 0;
    n = snprintf(tail, sizeof tail,
                 "# end heap_peak_kb=%u tex_peak_kb=%u linear_free_min_kb=%u spikes=%u markers=%u dropped_rows=%u slot_overflow=%u\n",
                 (unsigned)P.heap_peak_kb, (unsigned)P.tex_peak_kb, (unsigned)P.linear_min_kb, (unsigned)P.spike_total,
                 (unsigned)P.marker_total, (unsigned)P.dropped, (unsigned)P.slot_overflow);
    fwrite(tail, 1, (size_t)n, P.fp);
    fsync(fileno(P.fp));
    fclose(P.fp);
    P.fp = NULL;
    P.failed = 1;
}
#endif /* PERF_OFF */
