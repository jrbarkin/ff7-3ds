/* Suspend handling: park our audio threads while the DSP sleeps (HOME Menu, applets, system sleep).
 * See port/3ds/apt_suspend.c and docs/architecture.md ("Suspend: HOME, sleep and the DSP"). */
#ifndef FF7_3DS_APT_SUSPEND_H
#define FF7_3DS_APT_SUSPEND_H

#include <3ds/types.h>

#ifdef __cplusplus
extern "C" {
#endif

/* shell_boot: the APT hook, before any file is opened. */
void plat_suspend_init(void);

/* SndNdspEnsure calls these around ndspInit: the DSP hook installed before ndspInit runs after NDSP's own
 * hook, the one installed after runs before it (libctru calls the newest hook first). */
void plat_suspend_install_before_ndsp(void);
void plat_suspend_install_after_ndsp(void);

/* A thread that touches the DSP or NDSP registers itself (returns a slot, or -1 when the table is full) and
 * calls plat_suspend_checkpoint at a point outside any DSP or NDSP call. While the DSP sleeps the checkpoint
 * blocks; plat_suspend_park_requested tells a long loop to get back to its checkpoint. */
int plat_suspend_register(const char *name);
void plat_suspend_unregister(int slot);
void plat_suspend_checkpoint(int slot);
int plat_suspend_park_requested(void);

/* Wake every parked thread at once (shutdown: the thread must see its quit flag and exit). */
void plat_suspend_release_all(void);
/* Shutdown of one subsystem: wake only its own parked thread (others stay parked; HOME then Close). */
void plat_suspend_release(int slot);
/* Sound-buffer cache flush: GSPGPU normally, the kernel's svcFlushProcessDataCache while the DSP sleeps. */
void plat_snd_cache_flush(const void *addr, u32 size);

/* Main loop, each time aptMainLoop returns true (all APT and DSP hooks have run): resumes parked threads once
 * NDSP is up again. With APT_SUSPEND_SIM it also runs the simulated suspend. */
void plat_suspend_main_poll(void);

/* DSP_FlushDataCache for our threads; counts the calls made while the DSP sleeps. */
void plat_dsp_flush(const void *addr, u32 size);

/* APT_SUSPEND_SIM: the music worker asks for the simulated suspend and waits for it to begin. */
void plat_suspend_sim_request(void);
int plat_suspend_sim_started(void);

/* sound_music.c: one line of music state for the suspend log lines. */
void SndMusicDescribe(char *buf, unsigned size, unsigned long *decoded, unsigned long *starved);

#ifdef __cplusplus
}
#endif

#endif
