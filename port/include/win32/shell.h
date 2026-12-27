/* Win32 constants and the shell area's native helper declarations. Owned by the "shell" area.
 * The helpers are implemented in port/3ds/shell_*.c (libctru) so decomp files never include 3ds.h. */
#pragma once

#include "win32/base.h"

/* Registry value types (values match Windows; the registry itself is emulated by shell_reg_*). */
#ifndef REG_SZ
#define REG_SZ 1
#define REG_BINARY 3
#define REG_DWORD 4
#endif

#ifdef __cplusplus
extern "C" {
#endif

/* ---- shell_registry.c: the settings a default English install would have ---- */
/* There is no Windows registry. These read and write a small in-memory table seeded with install
 * defaults and persisted to sdmc:/3ds/ff7-3ds/registry.txt. `subkey` is the path below HKLM, as the
 * game spells it ("Software\\Square Soft, Inc.\\Final Fantasy VII" ...). Every call returns 0 on
 * success and nonzero on failure, like the Win32 calls the decomp used. */
long shell_reg_open(const char *subkey, HKEY *out);
long shell_reg_query(HKEY key, const char *name, DWORD *type, void *data, DWORD *size);
long shell_reg_set(HKEY key, const char *name, DWORD type, const void *data, DWORD size);
long shell_reg_delete(HKEY key, const char *name);
long shell_reg_close(HKEY key);

/* ---- shell_threads.c: libctru threads, locks, the play-clock timer -------- */
/* Starts entry(arg) on a new detached thread; returns a handle (nonzero) or (unsigned long)-1. */
unsigned long shell_thread_create(void (*entry)(void *), unsigned int stack_size, void *arg);
/* Ends the calling thread (threadExit). */
void shell_thread_exit(void);
/* A non-recursive lock that fits in the 24 bytes the decomp reserves for a CRITICAL_SECTION. */
void shell_lock_init(void *storage);
void shell_lock(void *storage);
void shell_unlock(void *storage);
/* Calls tick() about every interval_ms milliseconds from a helper thread until stopped (replaces
 * the WinMM periodic timer). Returns nonzero when running. */
int shell_clock_timer_start(unsigned int interval_ms, void (*tick)(void));
void shell_clock_timer_stop(void);

/* ---- shell_platform.c ------------------------------------------------------ */
/* Creates the sdmc directories, opens the log, enables the New 3DS speedup. Call once from main. */
void shell_boot(void);
/* aptMainLoop(): nonzero while the OS lets the app run (blocks while suspended, e.g. in HOME). */
int shell_apt_running(void);
/* Blocks until the next vertical blank (used when the game loop has nothing to draw). */
void shell_yield_frame(void);
/* Builds "<root>data/<rest>" style absolute paths for the registry defaults. */
const char *shell_data_dir(void); /* "sdmc:/3ds/ff7-3ds/data/" */

#ifdef __cplusplus
}
#endif
