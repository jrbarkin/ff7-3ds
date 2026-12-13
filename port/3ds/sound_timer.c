/* Sound area: locks, atomics and the timer service thread that replace critical sections and
 * multimedia timers (timeSetEvent) in game/src/lib/src/sound. Callbacks run on one libctru thread,
 * as the original ran them on a WinMM timer thread; the game's own locks guard its data. */
#include <3ds.h>
#include <string.h>

#include "apt_suspend.h"
#include "platform.h"
#include "win32/sound.h"

/* ---- locks ------------------------------------------------------------------------------ */

#define SND_LOCK_MAGIC 0x53444C4Bu /* 'SDLK' */

/* Lives inside the 24-byte CRITICAL_SECTION: a RecursiveLock (12 bytes) then a magic word. */
typedef struct SndLockStorage {
    RecursiveLock lock;
    uint32_t magic;
} SndLockStorage;

void SndLockInit(void *storage)
{
    SndLockStorage *s = (SndLockStorage *)storage;
    RecursiveLock_Init(&s->lock);
    s->magic = SND_LOCK_MAGIC;
}

void SndLockEnter(void *storage)
{
    SndLockStorage *s = (SndLockStorage *)storage;
    if (s->magic != SND_LOCK_MAGIC)
        SndLockInit(storage); /* used before SoundInit ran: the storage was only zeroed */
    RecursiveLock_Lock(&s->lock);
}

void SndLockLeave(void *storage)
{
    SndLockStorage *s = (SndLockStorage *)storage;
    if (s->magic == SND_LOCK_MAGIC)
        RecursiveLock_Unlock(&s->lock);
}

void SndLockDestroy(void *storage)
{
    SndLockStorage *s = (SndLockStorage *)storage;
    s->magic = 0;
}

long SndAtomicExchange(long *target, long value)
{
    return (long)__atomic_exchange_n((int32_t *)target, (int32_t)value, __ATOMIC_SEQ_CST);
}

void SndYield(void)
{
    svcSleepThread(1000000LL);
}

/* ---- timers ----------------------------------------------------------------------------- */

#define SND_MAX_TIMERS 8
#define SND_STACK_BYTES (64 * 1024)

typedef struct SndTimer {
    unsigned int id;
    SndTimerProc proc;
    unsigned long user;
    uint32_t delay;
    uint32_t due;
    int periodic;
} SndTimer;

static SndTimer g_timers[SND_MAX_TIMERS];
static LightLock g_timer_lock;
static int g_timer_lock_ready;
static Thread g_timer_thread;
static volatile int g_timer_run;
static unsigned int g_timer_next_id = 1;

static void timer_lock_ready(void)
{
    if (!g_timer_lock_ready) {
        LightLock_Init(&g_timer_lock);
        g_timer_lock_ready = 1;
    }
}

static volatile int g_park_slot = -1; /* the timer thread's suspend slot, for SndTimerShutdown */

static void timer_thread_main(void *arg)
{
    /* The callbacks call the SndBuf functions (NDSP): park while the DSP sleeps (apt_suspend.c). */
    int slot = plat_suspend_register("sound timer");
    g_park_slot = slot;

    (void)arg;
    while (g_timer_run) {
        SndTimer due[SND_MAX_TIMERS];
        int ndue = 0;
        int i;
        uint32_t now;

        svcSleepThread(1000000LL);
        plat_suspend_checkpoint(slot);
        if (!g_timer_run)
            break;
        now = plat_ticks_ms();
        LightLock_Lock(&g_timer_lock);
        for (i = 0; i < SND_MAX_TIMERS; i++) {
            SndTimer *t = &g_timers[i];
            if (t->id == 0 || (int32_t)(now - t->due) < 0)
                continue;
            due[ndue++] = *t;
            if (t->periodic)
                t->due = now + t->delay;
            else
                t->id = 0;
        }
        LightLock_Unlock(&g_timer_lock);
        for (i = 0; i < ndue; i++)
            due[i].proc(due[i].id, 0, due[i].user, 0, 0);
    }
    plat_suspend_unregister(slot);
}

static void timer_thread_start(void)
{
    s32 prio = 0x30;
    if (g_timer_thread || g_timer_run)
        return;
    svcGetThreadPriority(&prio, CUR_THREAD_HANDLE);
    prio -= 1; /* just above the game thread so a due timer preempts it */
    if (prio < 0x18)
        prio = 0x18;
    g_timer_run = 1;
    g_timer_thread = threadCreate(timer_thread_main, NULL, SND_STACK_BYTES, prio, -1, false);
    if (!g_timer_thread) {
        g_timer_run = 0;
        plat_log("sound: could not start the timer thread (streaming and MIDI will not advance)");
    }
}

unsigned int SndTimerStart(unsigned int delayMs, SndTimerProc proc, unsigned long user, int periodic)
{
    unsigned int id = 0;
    int i;

    if (!proc)
        return 0;
    timer_lock_ready();
    if (delayMs == 0)
        delayMs = 1;
    LightLock_Lock(&g_timer_lock);
    for (i = 0; i < SND_MAX_TIMERS; i++) {
        if (g_timers[i].id == 0) {
            id = g_timer_next_id++;
            if (g_timer_next_id == 0)
                g_timer_next_id = 1;
            g_timers[i].id = id;
            g_timers[i].proc = proc;
            g_timers[i].user = user;
            g_timers[i].delay = delayMs;
            g_timers[i].due = plat_ticks_ms() + delayMs;
            g_timers[i].periodic = periodic;
            break;
        }
    }
    LightLock_Unlock(&g_timer_lock);
    if (id)
        timer_thread_start();
    if (id && !g_timer_run) {
        SndTimerKill(id);
        return 0;
    }
    return id;
}

void SndTimerKill(unsigned int timer)
{
    int i;
    if (timer == 0)
        return;
    timer_lock_ready();
    LightLock_Lock(&g_timer_lock);
    for (i = 0; i < SND_MAX_TIMERS; i++)
        if (g_timers[i].id == timer)
            g_timers[i].id = 0;
    LightLock_Unlock(&g_timer_lock);
}

void SndTimerShutdown(void)
{
    int i;
    if (g_timer_thread) {
        g_timer_run = 0;
        plat_suspend_release(g_park_slot); /* only this thread */
        threadJoin(g_timer_thread, U64_MAX);
        threadFree(g_timer_thread);
        g_timer_thread = NULL;
    }
    g_timer_run = 0;
    timer_lock_ready();
    LightLock_Lock(&g_timer_lock);
    for (i = 0; i < SND_MAX_TIMERS; i++)
        g_timers[i].id = 0;
    LightLock_Unlock(&g_timer_lock);
}
