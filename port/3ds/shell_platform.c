/* Shell area: logging, clocks, root paths, boot and quit handling for the 3DS port. */
#include <3ds.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>

#include "apt_suspend.h"
#include "platform.h"
#include "win32/shell.h"

#define ROOT_DIR "sdmc:/3ds/ff7-3ds/"
#define LOG_PATH ROOT_DIR "ff7.log"

static LightLock g_log_lock;
static int g_log_lock_ready;
static FILE *g_log_file;
static int g_log_tried;
static volatile int g_quit_requested;
static volatile int g_shutting_down;

static void log_lock_once(void)
{
    if (!g_log_lock_ready) {
        LightLock_Init(&g_log_lock);
        g_log_lock_ready = 1;
    }
}

static void ensure_dirs(void)
{
    mkdir("sdmc:/3ds", 0777);
    mkdir("sdmc:/3ds/ff7-3ds", 0777);
    mkdir("sdmc:/3ds/ff7-3ds/save", 0777);
}

const char *plat_root_dir(void)
{
    return ROOT_DIR;
}

const char *shell_data_dir(void)
{
    return ROOT_DIR "data/";
}

uint64_t plat_ticks_us(void)
{
    /* The system tick runs at the ARM11 clock (268.111856 MHz) on Old and New 3DS alike. */
    return (svcGetSystemTick() * 1000000ull) / SYSCLOCK_ARM11;
}

uint32_t plat_ticks_ms(void)
{
    return (uint32_t)((svcGetSystemTick() * 1000ull) / SYSCLOCK_ARM11);
}

void plat_vlog(const char *fmt, va_list ap)
{
    char line[512];
    int n;
    va_list ap2;

    va_copy(ap2, ap);
    n = vsnprintf(line, sizeof line, fmt, ap2);
    va_end(ap2);
    if (n < 0) {
        return;
    }
    if (n >= (int)sizeof line) {
        n = (int)sizeof line - 1;
    }
    log_lock_once();
    LightLock_Lock(&g_log_lock);
    /* Collapse floods: a line identical to the previous one is counted, not written. The count is
     * written when a different line arrives, and every 1000 repeats so a stuck loop stays visible. */
    {
        static char last[512];
        static unsigned repeats;
        if (strcmp(line, last) == 0) {
            if (++repeats % 1000 != 0) {
                LightLock_Unlock(&g_log_lock);
                return;
            }
            n = snprintf(line, sizeof line, "  (last line repeated %u times so far)", repeats);
        } else {
            if (repeats != 0 && g_log_file) {
                fprintf(g_log_file, "  (last line repeated %u times)\n", repeats);
            }
            repeats = 0;
            memcpy(last, line, sizeof last);
        }
    }
    if (!g_log_file && !g_log_tried) {
        g_log_tried = 1;
        ensure_dirs();
        g_log_file = fopen(LOG_PATH, "a");
    }
    if (g_log_file) {
        if (ferror(g_log_file)) {
            clearerr(g_log_file); /* the card may be back (fs_handles.c reopens the file) */
        }
        fwrite(line, 1, (size_t)n, g_log_file);
        if (n == 0 || line[n - 1] != '\n') {
            fputc('\n', g_log_file);
        }
        fflush(g_log_file);
    }
    if (consoleGetDefault()->consoleInitialised) {
        fwrite(line, 1, (size_t)n, stdout);
        if (n == 0 || line[n - 1] != '\n') {
            fputc('\n', stdout);
        }
    }
    LightLock_Unlock(&g_log_lock);
}

void plat_log(const char *fmt, ...)
{
    va_list ap;
    va_start(ap, fmt);
    plat_vlog(fmt, ap);
    va_end(ap);
}

/* Other areas' decomp files still call OutputDebugStringA by name (declared locally in their files,
 * extern "C"; lmd.cpp, midi1.cpp, plytopd.cpp, battle_actor_anim_effect_tasks.cpp). It stays defined so
 * they link; it only forwards to plat_log. Those callers should move to plat_log when next touched. */
void OutputDebugStringA(const char *text)
{
    if (text) {
        plat_log("%s", text);
    }
}

void plat_fatal(const char *fmt, ...)
{
    va_list ap;
    va_start(ap, fmt);
    plat_vlog(fmt, ap);
    va_end(ap);

    /* Show the message on the bottom screen until START. gfxInit returns at once when the graphics
     * driver already brought gfx up; Citro3D is not rendering at this point, so the console can
     * draw into the framebuffer directly. */
    gfxInitDefault();
    consoleInit(GFX_BOTTOM, NULL);
    printf("\x1b[31mFF7-3DS fatal error\x1b[0m\n\n");
    va_start(ap, fmt);
    vprintf(fmt, ap);
    va_end(ap);
    printf("\n\nPress START to exit.\n");
    while (aptMainLoop()) {
        hidScanInput();
        if (hidKeysDown() & KEY_START) {
            break;
        }
        gfxFlushBuffers();
        gfxSwapBuffers();
        gspWaitForVBlank();
    }
    exit(1);
}

int plat_should_quit(void)
{
    /* Reads the key state the input area latched with hidScanInput this frame. */
    if ((hidKeysHeld() & (KEY_START | KEY_SELECT)) == (KEY_START | KEY_SELECT)) {
        g_quit_requested = 1;
    }
    return g_quit_requested;
}

void plat_open_home_menu(int engineContext)
{
    (void)engineContext;
    plat_log("shell: Quit opens the HOME Menu");
    aptJumpToHomeMenu(); /* returns when the player comes back; if they choose Close, aptMainLoop ends the main loop */
    plat_log("shell: back from the HOME Menu");
    plat_suspend_main_poll(); /* resume the audio threads parked while the DSP slept */
}

void plat_set_shutting_down(void)
{
    g_shutting_down = 1;
}

int plat_shutting_down(void)
{
    return g_shutting_down;
}

static unsigned g_presents_since_poll, g_input_polls;
static int g_poll_assert_logged;

void plat_note_input_poll(void)
{
    g_presents_since_poll = 0;
    g_input_polls++;
}

unsigned plat_input_poll_count(void)
{
    return g_input_polls;
}

void plat_note_present(void)
{
    if (++g_presents_since_poll == 180 && !g_poll_assert_logged) {
        g_poll_assert_logged = 1;
        plat_log("input: ASSERT FAILED 180 frames presented without reading the 3DS buttons: a loop that does not call "
                 "plat_input_poll (it also blocks HOME)");
    }
}

/* gpu_guard.h: a blocking GPU call reached during shutdown is skipped and reported once per call site. */
int plat_gpu_call_at_shutdown(const char *where)
{
    static const char *seen[16];
    static unsigned nseen;
    unsigned i;
    if (!g_shutting_down)
        return 0;
    for (i = 0; i < nseen; i++) {
        if (strcmp(seen[i], where) == 0)
            return 1;
    }
    if (nseen < 16)
        seen[nseen++] = where;
    plat_log("gfx: ASSERT FAILED GPU call during shutdown: %s", where);
    return 1;
}

void shell_boot(void)
{
    bool is_new = false;

    plat_suspend_init();
    ensure_dirs();
    plat_log("---- FF7-3DS start ----");
#ifdef O3DS_TEST
    (void)is_new;
    plat_log("O3DS test build: 268 MHz, no L2 cache, Old 3DS memory layout (the New 3DS's Old 3DS mode)");
#else
    if (R_SUCCEEDED(APT_CheckNew3DS(&is_new)) && is_new) {
        osSetSpeedupEnable(true);
        plat_log("New 3DS: 804 MHz mode and L2 cache enabled");
    }
#endif
}

int shell_apt_running(void)
{
    if (!aptMainLoop())
        return 0;
    plat_suspend_main_poll(); /* all APT and DSP hooks have run: resume parked audio threads (apt_suspend.c) */
    return 1;
}

void shell_yield_frame(void)
{
    gspWaitForVBlank();
}

/* Defaults until the dual-screen UI area provides port/3ds/ui_*: a blank bottom screen. */
__attribute__((weak)) void plat_ui_init(void) {}
__attribute__((weak)) void plat_ui_shutdown(void) {}
__attribute__((weak)) void plat_ui_frame(void *bottom_target) { (void)bottom_target; }

/* The decomp keeps large locals (sprintf buffers, matrix stacks, file records) and deep call chains;
 * libctru's default 32 KB main-thread stack is far smaller than the 1 MB Windows default it was
 * written for. libctru moves main() onto a heap stack of this size at startup. */
unsigned int __stacksize__ = 1024 * 1024;
