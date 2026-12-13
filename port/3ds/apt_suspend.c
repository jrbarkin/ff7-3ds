/* Suspend handling: our audio threads stay off the DSP while it sleeps.
 *
 * When the HOME Menu opens (and for system applets and system sleep), libctru calls aptDspSleep: it runs the
 * DSP hooks with DSPHOOK_ONSLEEP (NDSP's hook stops NDSP and saves its state) and then asks the dsp service to
 * unload our DSP component, so the HOME Menu can load its own. On the way back aptDspWakeup reloads the
 * component and runs the hooks with DSPHOOK_ONWAKEUP (NDSP restarts). HOME runs this on the main thread,
 * inside aptMainLoop; system sleep runs it on libctru's APT thread.
 *
 * Our music worker (sound_music.c) kept decoding and calling DSP_FlushDataCache, a dsp:: service call,
 * while the HOME Menu was setting up the DSP. Twice on a New 3DS, pressing HOME while the battle or field music
 * was starting made the HOME Menu itself panic (svcBreak in "menu"). So:
 *
 *   - front DSP hook (installed after ndspInit, so it runs before NDSP's): on DSPHOOK_ONSLEEP it parks every
 *     registered thread (the music worker, the sound timer thread) at its checkpoint, outside any DSP or NDSP
 *     call, waiting at most PARK_WAIT_MS. Then no flush is in flight (g_gate) and the DSP may sleep.
 *   - back DSP hook (installed before ndspInit, so it runs after NDSP's): on DSPHOOK_ONWAKEUP NDSP is up again;
 *     it logs how many DSP calls our threads made while the DSP slept, and marks the threads resumable.
 *   - plat_suspend_main_poll, from the main loop once aptMainLoop returns (all hooks have run), resumes them.
 *   - plat_dsp_flush: the movie player flushes on the main thread, which is not parked; during system sleep
 *     (hooks on the APT thread) its flush goes through svcFlushProcessDataCache instead (the same cache flush,
 *     done by the kernel, no service) and is counted as an attempt. plat_snd_cache_flush does the same for the
 *     sound buffers that any thread fills (GSPGPU_FlushDataCache normally).
 *   - an APT hook logs suspend, restore, sleep, wakeup and exit with the game mode and the music state.
 *
 * Builds: APT_SUSPEND_SIM simulates a HOME press when the first music track opens (in first_battle.json the field
 * music after the opening movie; aptDspSleep, 2 s, then
 * aptDspWakeup, called from the main loop as aptJumpToHomeMenu does; Azahar has no HOME Menu).
 * APT_SUSPEND_NOPARK is the probe: no parking and no diversion, the old behaviour, with the same counters. */
#include <3ds.h>
#include <stdio.h>
#include <string.h>

#include "apt_suspend.h"
#include "platform.h"

#define MAX_SLOTS 4
#define PARK_WAIT_MS 500

extern short g_EngineGameMode;

typedef struct Slot {
    const char *name;
    volatile int used;
    volatile int parked;
    volatile int release; /* shutdown: this thread leaves its checkpoint even while others stay parked */
} Slot;

static Slot g_slot[MAX_SLOTS];
static LightLock g_slot_lock = 1; /* LightLock's unlocked value */
static LightLock g_gate = 1; /* held around each flush; the front hook takes it once after parking */
static LightEvent g_resume_ev;
static volatile int g_park_req; /* threads must park */
static volatile int g_dsp_asleep; /* between the front hook's ONSLEEP and the back hook's ONWAKEUP */
static volatile int g_wake_ready; /* the back hook saw ONWAKEUP: NDSP is up */
static volatile int g_cycle_open; /* a DSP sleep began and the main loop has not resumed the threads yet */
static volatile uint32_t g_front_wake_ms; /* the front hook saw ONWAKEUP (0 = not) */
static unsigned long g_dsp_calls_asleep, g_attempts_asleep, g_cycles;
static unsigned long g_resume_decoded, g_resume_starved;
static uint32_t g_resume_ms;
static int g_installed_before, g_installed_after;
static dspHookCookie g_front_cookie, g_back_cookie;
static aptHookCookie g_apt_cookie;
#ifdef APT_SUSPEND_SIM
static volatile int g_sim_req, g_sim_started, g_sim_done;
extern bool aptDspSleep(void); /* libctru's dsp.c; called by aptJumpToHomeMenu */
extern void aptDspWakeup(void);
#endif

static void music_state(char *buf, unsigned size)
{
    SndMusicDescribe(buf, size, NULL, NULL);
}

static void log_event(const char *what)
{
    char m[96];
    music_state(m, sizeof(m));
    plat_log("apt: %s (game mode %d, music %s, %lu dsp sleep cycles so far)", what, (int)g_EngineGameMode, m, g_cycles);
}

static void apt_hook(APT_HookType type, void *param)
{
    static const char *const names[] = {"suspend", "restore", "sleep", "wakeup", "exit"};
    (void)param;
    if ((unsigned)type < sizeof(names) / sizeof(names[0]))
        log_event(names[type]);
}

static void park_all(void)
{
#ifndef APT_SUSPEND_NOPARK
    uint32_t t0 = plat_ticks_ms();
    int i, waiting = 1;

    LightEvent_Clear(&g_resume_ev);
    __atomic_store_n(&g_park_req, 1, __ATOMIC_SEQ_CST);
    while (waiting) {
        waiting = 0;
        for (i = 0; i < MAX_SLOTS; i++)
            if (g_slot[i].used && !g_slot[i].parked)
                waiting = 1;
        if (!waiting)
            break;
        if (plat_ticks_ms() - t0 >= PARK_WAIT_MS) {
            for (i = 0; i < MAX_SLOTS; i++)
                if (g_slot[i].used && !g_slot[i].parked)
                    plat_log("apt: dsp sleep: thread '%s' did not park within %d ms; the DSP sleeps anyway",
                             g_slot[i].name, PARK_WAIT_MS);
            break;
        }
        svcSleepThread(1000000LL);
    }
    plat_log("apt: dsp sleep: our DSP threads parked in %lu ms", (unsigned long)(plat_ticks_ms() - t0));
#endif
}

static void front_hook(DSP_HookType type)
{
    if (type == DSPHOOK_ONSLEEP) {
        log_event("dsp sleep begins");
        park_all();
        LightLock_Lock(&g_gate); /* no flush in flight from here on */
        g_dsp_calls_asleep = 0;
        g_attempts_asleep = 0;
        g_wake_ready = 0;
        g_front_wake_ms = 0;
        g_dsp_asleep = 1;
        g_cycle_open = 1;
        g_cycles++;
        LightLock_Unlock(&g_gate);
    } else if (type == DSPHOOK_ONWAKEUP) {
        uint32_t now = plat_ticks_ms();
        g_front_wake_ms = now ? now : 1;
    }
}

static void back_hook(DSP_HookType type)
{
    unsigned long calls, attempts;

    if (type != DSPHOOK_ONWAKEUP && type != DSPHOOK_ONCANCEL)
        return;
    LightLock_Lock(&g_gate);
    if (type == DSPHOOK_ONWAKEUP)
        g_dsp_asleep = 0; /* on ONCANCEL (HOME then Close) the HOME Menu still owns the DSP: stay diverted */
    calls = g_dsp_calls_asleep;
    attempts = g_attempts_asleep;
    LightLock_Unlock(&g_gate);
    plat_log("apt: dsp %s: NDSP is %s; %lu DSP service calls from our threads while the DSP slept (%lu flush attempts)",
             type == DSPHOOK_ONWAKEUP ? "wakeup" : "cancel (the app is closing)",
             type == DSPHOOK_ONWAKEUP ? "up again" : "stopped", calls, attempts);
    if (type == DSPHOOK_ONWAKEUP)
        g_wake_ready = 1;
}

void plat_suspend_install_before_ndsp(void)
{
    if (g_installed_before)
        return;
    g_installed_before = 1;
    LightEvent_Init(&g_resume_ev, RESET_STICKY);
    dspHook(&g_back_cookie, back_hook);
    aptHook(&g_apt_cookie, apt_hook, NULL);
}

void plat_suspend_install_after_ndsp(void)
{
    if (g_installed_after)
        return;
    g_installed_after = 1;
    dspHook(&g_front_cookie, front_hook);
#ifdef APT_SUSPEND_NOPARK
    plat_log("apt: APT_SUSPEND_NOPARK probe build: DSP threads are not parked while the DSP sleeps");
#endif
}

int plat_suspend_register(const char *name)
{
    int i, slot = -1;
    LightLock_Lock(&g_slot_lock);
    for (i = 0; i < MAX_SLOTS; i++) {
        if (!g_slot[i].used) {
            g_slot[i].name = name;
            g_slot[i].parked = 0;
            g_slot[i].release = 0;
            g_slot[i].used = 1;
            slot = i;
            break;
        }
    }
    LightLock_Unlock(&g_slot_lock);
    if (slot < 0)
        plat_log("apt: no suspend slot for thread '%s'; it is not parked while the DSP sleeps", name);
    return slot;
}

void plat_suspend_unregister(int slot)
{
    if (slot >= 0 && slot < MAX_SLOTS)
        g_slot[slot].used = 0;
}

int plat_suspend_park_requested(void)
{
    return __atomic_load_n(&g_park_req, __ATOMIC_SEQ_CST);
}

void plat_suspend_checkpoint(int slot)
{
    if (slot < 0 || slot >= MAX_SLOTS || !plat_suspend_park_requested())
        return;
    __atomic_store_n(&g_slot[slot].parked, 1, __ATOMIC_SEQ_CST);
    while (plat_suspend_park_requested() && !__atomic_load_n(&g_slot[slot].release, __ATOMIC_SEQ_CST))
        LightEvent_WaitTimeout(&g_resume_ev, 100 * 1000000LL);
    __atomic_store_n(&g_slot[slot].parked, 0, __ATOMIC_SEQ_CST);
}

void plat_suspend_release(int slot)
{
    /* Shutdown of one subsystem: only its own thread leaves the checkpoint (within 100 ms); any other parked
     * thread stays parked while the HOME Menu may still own the DSP (HOME then Close). */
    if (slot >= 0 && slot < MAX_SLOTS)
        __atomic_store_n(&g_slot[slot].release, 1, __ATOMIC_SEQ_CST);
}

void plat_suspend_release_all(void)
{
    if (!g_installed_before)
        return;
    __atomic_store_n(&g_park_req, 0, __ATOMIC_SEQ_CST);
    LightEvent_Signal(&g_resume_ev);
}

void plat_dsp_flush(const void *addr, u32 size)
{
    LightLock_Lock(&g_gate);
    if (g_dsp_asleep) {
        g_attempts_asleep++;
#ifdef APT_SUSPEND_NOPARK
        g_dsp_calls_asleep++;
        DSP_FlushDataCache(addr, size);
#else
        svcFlushProcessDataCache(CUR_PROCESS_HANDLE, (u32)addr, size); /* the same cache flush, no service */
#endif
    } else {
        DSP_FlushDataCache(addr, size);
    }
    LightLock_Unlock(&g_gate);
}

void plat_snd_cache_flush(const void *addr, u32 size)
{
    /* Sound buffers filled by any thread (the music worker, the sound timer, the game's SFX preload jobs at battle
     * entry). Normally GSPGPU_FlushDataCache as before; while the DSP sleeps, the kernel's own cache flush, so no
     * thread of ours makes a gsp:: or dsp:: service call while the HOME Menu has the hardware. */
    LightLock_Lock(&g_gate);
    if (g_dsp_asleep) {
        g_attempts_asleep++;
        svcFlushProcessDataCache(CUR_PROCESS_HANDLE, (u32)addr, size);
    } else {
        GSPGPU_FlushDataCache(addr, size);
    }
    LightLock_Unlock(&g_gate);
}

#ifdef APT_SUSPEND_SIM
void plat_suspend_sim_request(void)
{
    g_sim_req = 1;
}

int plat_suspend_sim_started(void)
{
    return g_sim_started;
}

static void run_sim(void)
{
    bool slept;
    log_event("SIM: HOME pressed (APT_SUSPEND_SIM): aptDspSleep, hold 2 s, aptDspWakeup");
    g_sim_started = 1;
    slept = aptDspSleep();
    svcSleepThread(2000 * 1000000LL);
    aptDspWakeup();
    g_sim_done = 1;
    log_event(slept ? "SIM: back from the HOME Menu" : "SIM: back (aptDspSleep did nothing: no DSP component)");
}
#else
void plat_suspend_sim_request(void) {}
int plat_suspend_sim_started(void)
{
    return 1;
}
#endif

void plat_suspend_main_poll(void)
{
#ifdef APT_SUSPEND_SIM
    if (g_sim_req && !g_sim_done)
        run_sim();
#endif
    if (g_cycle_open && !g_dsp_asleep) {
        if (g_wake_ready) {
            char m[96];
            g_wake_ready = 0;
            g_front_wake_ms = 0;
            g_cycle_open = 0;
            plat_suspend_release_all();
            SndMusicDescribe(m, sizeof(m), &g_resume_decoded, &g_resume_starved);
            g_resume_ms = plat_ticks_ms();
            if (!g_resume_ms)
                g_resume_ms = 1;
            plat_log("apt: resumed our DSP threads (music %s)", m);
        }
    }
    if (g_resume_ms && plat_ticks_ms() - g_resume_ms >= 1000) {
        char m[96];
        unsigned long decoded = 0, starved = 0;
        g_resume_ms = 0;
        SndMusicDescribe(m, sizeof(m), &decoded, &starved);
        plat_log("apt: 1 s after resume: music %s; +%lu decoded frames, +%lu underruns since resume", m,
                 decoded - g_resume_decoded, starved - g_resume_starved);
    }
}
