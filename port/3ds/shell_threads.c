/* Shell area: libctru threads, locks and the play-clock timer used by the decomp's thread layer.
 *
 * Threads: created detached on the process's default core (-2: the application core, core 0 on
 * Old 3DS; the main thread is there too). Priority is the main thread's own (0x30 for a normal
 * application), so a worker never starves the game thread and the 3DS scheduler, which does not
 * time-slice equal priorities, switches only when one blocks or sleeps.
 * The clock timer thread runs one level above the main thread (priority 0x2F, lower number wins)
 * so it wakes on time; it sleeps between ticks. */
#include <3ds.h>
#include <stdlib.h>

#include "platform.h"
#include "win32/shell.h"

#define MIN_STACK 0x10000u

static s32 main_priority(void)
{
    s32 prio = 0x30;
    svcGetThreadPriority(&prio, CUR_THREAD_HANDLE);
    return prio;
}

unsigned long shell_thread_create(void (*entry)(void *), unsigned int stack_size, void *arg)
{
    Thread t;
    if (stack_size < MIN_STACK) {
        stack_size = MIN_STACK;
    }
    t = threadCreate(entry, arg, stack_size, main_priority(), -2, true);
    if (!t) {
        plat_log("shell: threadCreate failed (stack %u)", stack_size);
        return (unsigned long)-1;
    }
    return (unsigned long)(uintptr_t)t;
}

void shell_thread_exit(void)
{
    threadExit(0);
}

/* LightLock is one s32, well inside the 24 bytes of the decomp's CRITICAL_SECTION stand-in. */
void shell_lock_init(void *storage)
{
    LightLock_Init((LightLock *)storage);
}

void shell_lock(void *storage)
{
    LightLock_Lock((LightLock *)storage);
}

void shell_unlock(void *storage)
{
    LightLock_Unlock((LightLock *)storage);
}

static struct {
    Thread thread;
    volatile int stop;
    unsigned int interval_ms;
    void (*tick)(void);
} g_timer;

static void timer_main(void *arg)
{
    uint64_t next;
    uint64_t period = (uint64_t)g_timer.interval_ms * 1000u;
    (void)arg;

    next = plat_ticks_us() + period;
    while (!g_timer.stop) {
        uint64_t now = plat_ticks_us();
        if (now < next) {
            svcSleepThread((s64)(next - now) * 1000);
        }
        if (g_timer.stop) {
            break;
        }
        g_timer.tick();
        next += period;
        now = plat_ticks_us();
        if (next + period * 4 < now) {
            next = now + period; /* fell far behind (long load): do not burst-fire */
        }
    }
}

int shell_clock_timer_start(unsigned int interval_ms, void (*tick)(void))
{
    if (g_timer.thread) {
        return 1;
    }
    g_timer.stop = 0;
    g_timer.interval_ms = interval_ms ? interval_ms : 17;
    g_timer.tick = tick;
    g_timer.thread = threadCreate(timer_main, NULL, 0x4000, main_priority() - 1, -2, false);
    if (!g_timer.thread) {
        plat_log("shell: clock timer thread could not be created");
        return 0;
    }
    return 1;
}

void shell_clock_timer_stop(void)
{
    if (g_timer.thread) {
        g_timer.stop = 1;
        threadJoin(g_timer.thread, U64_MAX);
        threadFree(g_timer.thread);
        g_timer.thread = 0;
    }
}
