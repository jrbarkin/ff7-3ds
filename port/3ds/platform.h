/* The 3DS platform contract between areas of the port. Owned by the lead.
 *
 * The decomp's own functions keep their names and signatures; game code keeps
 * calling them. Where a decomp function used Windows, DirectX or WinMM, its body
 * is rewritten in place to call these services (or libctru/Citro3D directly
 * inside the area that owns it). Change a declaration here only through the lead.
 *
 * Paths: the game's data tree is the Steam Edition `ff7/workingdir/data` folder,
 * copied to `sdmc:/3ds/ff7-3ds/data/`. Saves go to `sdmc:/3ds/ff7-3ds/save/`. */
#ifndef FF7_3DS_PLATFORM_H
#define FF7_3DS_PLATFORM_H

#include <stdarg.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* ---- shell (port/3ds/shell_*.c, game/src/ff7/src/main, WinMain) ---------- */

/* Append a line to sdmc:/3ds/ff7-3ds/ff7.log and the debug console. Safe before
 * plat_init and from any area; never fails the caller. */
void plat_log(const char *fmt, ...) __attribute__((format(printf, 1, 2)));
void plat_vlog(const char *fmt, va_list ap);
/* Log and stop: shows the message on screen until START, then exits. */
void plat_fatal(const char *fmt, ...) __attribute__((format(printf, 1, 2), noreturn));
/* Milliseconds since boot (replaces timeGetTime/GetTickCount). */
uint32_t plat_ticks_ms(void);
/* Microsecond counter for profiling and high-resolution timers. */
uint64_t plat_ticks_us(void);
/* "sdmc:/3ds/ff7-3ds/" with the trailing slash. */
const char *plat_root_dir(void);
/* Nonzero once the OS or the user (START+SELECT) asked the app to exit. */
int plat_should_quit(void);
/* The game menu's Quit: opens the HOME Menu like the HOME button (the system's Close then quits). Takes and ignores
 * the engine context, so it can stand in for the PC's quit-confirm callback. */
void plat_open_home_menu(int engineContext);

/* PORT(shell): set once the main loop has ended. From then on nothing may wait on the GPU: after HOME then Close
 * the app no longer owns it and a wait never returns. Graphics code checks plat_shutting_down(). */
void plat_set_shutting_down(void);
int plat_shutting_down(void);

/* MEMDEBUG builds: scan every live heap block's canary (port/3ds/shell_memdebug.c). */
void memdebug_check_all(void);

/* ---- file (game/src/lib/src/file and other file users) ------------------ */

/* Map a path as the 1998 game spells it (drive letters, backslashes, any case,
 * registry-derived install or CD roots) to an sdmc: path of the Steam Edition
 * layout. Writes at most `cap` bytes including the terminator; returns `out`. */
char *plat_map_path(const char *game_path, char *out, unsigned cap);

/* ---- input (game/src/lib/src/input) ------------------------------------- */

/* Read the hardware once per frame. The shell calls it before each game frame. The rest of the
 * native input contract (action map, touch, controls.cfg) is port/3ds/input_native.h. */
void plat_input_poll(void);
/* A loop that presents frames without calling plat_input_poll never sees a button and blocks HOME (the quit dialog
 * froze the console). gfxn_present counts presents since the last poll; at 180 it logs one
 * "input: ASSERT FAILED ..." line, which every harness run fails on (report.json game_asserts). */
void plat_note_present(void);
void plat_note_input_poll(void);
/* plat_input_poll calls so far: one per main-loop iteration (a game frame), whether or not it presents. */
unsigned plat_input_poll_count(void);
/* PORT(pace): one frame pacer (gfx_c3d.cpp; docs/performance-logging.md "Frame pacing"). The converted game limiters
 * (battle, both field throttles, menu) call plat_frame_target first, with their frame target in tick units
 * (svcGetSystemTick, the decomp's tscFrequency); it counts for the present of the same game frame only. With
 * pace=vblank plat_frame_paced() returns 1: the limiters skip their busy-wait, take their overrun branch (the
 * decomp's catch-up step next frame) only when plat_frame_late() returns 1 (the pacer has a whole N vblanks lost;
 * each 1 grants one step), and gfxn_present waits for N = round(target / vblank) vblanks on a grid. With pace=game
 * (the default) plat_frame_paced() returns 0, plat_frame_late() is not called, and nothing changes.
 * Integers only: the decomp calls these (hard-float ABI, tools/proto_abi_check.py). */
void plat_frame_target(int ticks);
int plat_frame_paced(void);
int plat_frame_late(void);
/* shell_registry.c: registry value "Pace" (Graphics key, REG_DWORD) 1 starts in pace=vblank; absent or 0: pace=game. */
int plat_config_pace(void);
/* shell_registry.c: a REG_DWORD value of the Graphics key (registry.txt line "1 4 <name> <8 hex digits>, little
 * endian"), or `def` when it is absent or not a DWORD. Port settings only (the stereo keys, docs/stereo.md). */
int plat_config_dword(const char *name, int def);
/* PORT(stereo): the scene module of this frame asks for stereo 3D (gfx_c3d.cpp, docs/stereo.md). mode 1 = battle
 * (Battle_ModuleFrame), 2 = field (Field_ModuleFrame and Field_ModuleCatchUpFrame, after the logic update and before
 * the clear; off unless the registry value StereoField is 1). It must come before the frame's first draw or clear; the frame stays mono otherwise, or when stereo is off or the 3D slider is at 0.
 * Integers only: the decomp calls it (tools/proto_abi_check.py). */
void plat_gfx_stereo_scene(int mode);
/* PORT(stereo): 1 opens a zero-parallax (flat) bracket for the UI, 0 closes it; base draws inside it are the same in
 * both eyes. A bracket lasts until 0 or the frame's present. The driver also keeps fades, flashes and screen
 * overlays flat by its own rules (gfx_c3d.cpp stereo_layer). Integers only (tools/proto_abi_check.py). */
void plat_gfx_layer(int flat);
/* PORT(stereo): 1 opens the halo fill bracket around the field's opaque background pages, 0 closes it: in a stereo
 * frame each draw inside it is drawn a second time first, at the base layer's shift, so the strip that a cut-out
 * tile uncovers shows the tile's own pixels (gfx_c3d.cpp stereo_fill_copy). A bracket lasts until 0 or the
 * frame's present. Integers only (tools/proto_abi_check.py). */
void plat_gfx_stereo_fill(int on);
/* PORT(stereo): the field floor's parallax (gfx_c3d.cpp, docs/stereo.md "Floor depth"). wanted is 1 in a stereo
 * field frame (StereoField=1, StereoFloor not 0). tris gives the driver's buffer (cap triangles of 9 floats; null and
 * 0 when the floor's parallax is not configured, so nothing is allocated). Field_RenderModels writes the walkmesh
 * projected to the screen there (x, y, z/w per corner, game pixels) and hands over n triangles; changed 0 when they
 * are the ones it sent last (the driver keeps them), shift (2 floats, may be null) the screen offset of this frame
 * from where they were projected (a scroll). The base layer's vertices take the walkmesh's z/w at their screen
 * position as their parallax depth, extended below it per screen column; their depth-test z does not change.
 * Pointers and integers only (tools/proto_abi_check.py). */
int plat_gfx_stereo_floor_wanted(void);
float *plat_gfx_stereo_floor_tris(int *cap);
void plat_gfx_stereo_floor(int n, int changed, const float *shift);

/* ---- graphics (game/src/lib/src/graphics, port/3ds/gfx_*) --------------- */

/* Bring up gfx/Citro3D and the render targets before the game creates its
 * engine context; tear them down at exit. Per-frame begin/end and all drawing
 * belong to the graphics driver ops that the graphics area binds. */
void plat_gfx_init(void);
void plat_gfx_shutdown(void);

/* ---- dual-screen UI (port/3ds/ui_*) ------------------------------------- */

/* The UI owns the bottom screen. The shell calls plat_ui_init after
 * plat_gfx_init and plat_ui_shutdown before plat_gfx_shutdown. The graphics
 * driver calls plat_ui_frame once per presented frame, inside the open
 * Citro3D frame and after the top screen's game drawing. `bottom_target` is the
 * bottom screen's C3D_RenderTarget* (320x240). The UI draws it entirely
 * (Citro2D), leaving the GPU state for the top screen to be reset by the
 * driver at the next frame. Default empty implementations are weak symbols in
 * port/3ds/shell_platform.c so the build links without the UI. */
void plat_ui_init(void);
void plat_ui_shutdown(void);
void plat_ui_frame(void *bottom_target);

/* ---- sound (game/src/lib/src/sound, movie) ------------------------------ */

void plat_sound_init(void);
void plat_sound_shutdown(void);
/* Called once per frame by the shell after the game frame. */
void plat_sound_update(void);

/* ---- performance logging (port/3ds/perf_log.c; docs/performance-logging.md) -- */

/* Phases of a frame. Time is charged to the innermost open phase, so the phases do not overlap;
 * PLAT_PERF_OTHER is whatever no phase claimed (mostly the wait for the next frame). */
enum {
    PLAT_PERF_INPUT,  /* plat_input_poll */
    PLAT_PERF_GAME,   /* module switch and the game module's frame: logic and draw submission */
    PLAT_PERF_RENDER, /* the graphics driver's CPU work to present: UI pass, C3D_FrameEnd */
    PLAT_PERF_WAIT,   /* blocked on the GPU or vblank (C3D_FrameBegin/FrameSync), movie clock sleeps */
    PLAT_PERF_SOUND,  /* plat_sound_update */
    PLAT_PERF_TEX,    /* texture uploads */
    PLAT_PERF_MOVIE,  /* movie decode and RGB conversion */
    PLAT_PERF_OTHER,
    PLAT_PERF_NBASE, /* the phases above have a CSV column in every build */
#if defined(PERF_DETAIL) && !defined(PERF_OFF)
    /* -DPERF_DETAIL sub-phases that split "game" (nested inside it, so game is what remains: logic) */
    PLAT_PERF_D3D = PLAT_PERF_NBASE, /* our D3D5/DirectDraw entry points (gfx_com.cpp) */
    PLAT_PERF_DRIVER,                /* gfx_c3d.cpp per-draw CPU work, nested in d3d */
    PLAT_PERF_GTE,                   /* the decomp's CPU geometry work: skeleton/matrix build, lighting, polygon-set submit */
    /* Logic sub-phases, meaning per context (docs/performance-logging.md): battle L1 scripts+AI, L2 effects+tasks,
     * L3 scene/actor/camera, L5 UI; field L1 scripts+entities, L2 model update, L3 render setup;
     * L4 is the game's own frame-pacing busy-wait in every context (battle, field, menu, world) */
    PLAT_PERF_L1,
    PLAT_PERF_L2,
    PLAT_PERF_L3,
    PLAT_PERF_L4,
    PLAT_PERF_L5,
    /* Stage 0 splits (docs/performance-logging.md): vsync+gpuwait are nested in wait, resolve+ui+frame_end in render,
     * so wait and render keep what is left (the call overhead). Appended last in the CSV. */
    PLAT_PERF_VSYNC,    /* C3D_FrameSync: waiting for the vblank */
    PLAT_PERF_GPUWAIT,  /* C3D_FrameBegin(0): waiting for the previous frame's GPU work */
    PLAT_PERF_RESOLVE,  /* gfxn_present: render-target resolve and ring flush */
    PLAT_PERF_UI,       /* plat_ui_frame: the bottom-screen pass */
    PLAT_PERF_FRAMEEND, /* C3D_FrameEnd */
    PLAT_PERF_STEREO,   /* gfxn_present: the stereo replay of the frame's recorded draws (nested in resolve) */
#endif
    PLAT_PERF_NPHASE = PLAT_PERF_NBASE
#if defined(PERF_DETAIL) && !defined(PERF_OFF)
                       + 14
#endif
};

/* Per-frame counters (PERF_DETAIL), summed per second into extra CSV columns. */
enum { PLAT_CTR_DRAW, PLAT_CTR_VERT, PLAT_CTR_TEXBIND, PLAT_CTR_STATE, PLAT_CTR_RT, PLAT_CTR_N,
       PLAT_CTR_STEP = PLAT_CTR_N, /* game logic steps (a lagging frame runs two); its CSV column follows the l-phases */
       /* Stage 0 (appended after the phase splits): gpu_us is C3D_GetDrawingTime in microseconds (emitted as the mean
        * gpu_ms); vb1..vb6 count presented frames by the vblanks they stayed on screen (vb6 = 6 or more); vt_* and pr_*
        * count draws by vertex type and by primitive. */
       PLAT_CTR_GPU_US, PLAT_CTR_VB1, PLAT_CTR_VB2, PLAT_CTR_VB3, PLAT_CTR_VB4, PLAT_CTR_VB5, PLAT_CTR_VB6,
       PLAT_CTR_VT_TL, PLAT_CTR_VT_LV, PLAT_CTR_VT_V, PLAT_CTR_PR_LIST, PLAT_CTR_PR_STRIP, PLAT_CTR_PR_FAN,
       PLAT_CTR_PR_LINE,
       PLAT_CTR_ALL };

#if defined(PERF_DETAIL) && !defined(PERF_OFF)
extern uint32_t plat_perf_ctr[PLAT_CTR_ALL], plat_perf_hooks;
#define PERF_COUNT(i, n) (plat_perf_ctr[i] += (uint32_t)(n))
void plat_perf_dbegin(int phase); /* lean sub-phase hooks: one tick read each, cost calibrated at session start */
void plat_perf_dend(void);
#ifdef __cplusplus
struct PerfScope {
    explicit PerfScope(int p) { plat_perf_dbegin(p); }
    ~PerfScope() { plat_perf_dend(); }
};
#define PERF_CAT2(a, b) a##b
#define PERF_CAT(a, b) PERF_CAT2(a, b)
#define PERF_SCOPE(p) PerfScope PERF_CAT(perf_scope_, __LINE__)(p)
#endif
#else
#define PERF_COUNT(i, n) ((void)0)
#define PERF_SCOPE(p) ((void)0)
#endif

#ifdef PERF_OFF
#define plat_perf_frame_begin() ((void)0)
#define plat_perf_shutdown() ((void)0)
#define plat_perf_phase_begin(p) ((void)0)
#define plat_perf_phase_end(p) ((void)0)
#define plat_perf_credit(p, t) ((void)0)
#define plat_perf_note_tex(b) ((void)0)
#define plat_perf_tex_mem(d) ((void)0)
#define plat_perf_note_sd(b, t) ((void)0)
#define plat_perf_marker() ((void)0)
#define plat_perf_pace_marker(v) ((void)0)
#define plat_perf_movie_active(a) ((void)0)
#else
/* Top of every main-loop iteration: closes the previous frame, aggregates, flushes every 5 s. */
void plat_perf_frame_begin(void);
/* Final flush; the shutdown path calls it once after the main loop. */
void plat_perf_shutdown(void);
void plat_perf_phase_begin(int phase);
void plat_perf_phase_end(int phase);
/* Move `ticks` (svcGetSystemTick units) the caller already measured from the open phase to `phase`. */
void plat_perf_credit(int phase, uint32_t ticks);
void plat_perf_note_tex(uint32_t bytes);     /* one texture upload */
void plat_perf_tex_mem(int32_t delta_bytes); /* texture memory created (+) or freed (-) */
/* One SD read. Any thread. */
void plat_perf_note_sd(uint32_t bytes, uint32_t ticks);
void plat_perf_marker(void);                 /* "this felt slow" (L+R+SELECT and the bottom-screen Mark button) */
void plat_perf_pace_marker(int vblank);      /* a marker row with note "pace=vblank" or "pace=game" (gfx_c3d.cpp) */
void plat_perf_movie_active(int active);     /* tags frames as context "movie" */
#endif

#ifdef __cplusplus
}
#endif

#endif
