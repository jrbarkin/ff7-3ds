/* The SD files this program holds open in the FS system module: closed across every suspend, and read-only ones
 * limited in number while playing. See port/3ds/fs_handles.c and docs/architecture.md ("Suspend"). */
#ifndef FF7_3DS_FS_HANDLES_H
#define FF7_3DS_FS_HANDLES_H

#ifdef __cplusplus
extern "C" {
#endif

/* Why the app is suspended; either one keeps files closed. */
#define PLAT_FS_HOME 1  /* APTHOOK_ONSUSPEND to ONRESTORE: the HOME Menu and library applets */
#define PLAT_FS_SLEEP 2 /* APTHOOK_ONSLEEP to ONWAKEUP */

/* Closes every file of ours, after waiting for the calls in flight. Until the matching resume, a read or write
 * opens its file, does its work and closes it again, so no thread blocks and nothing stays open. */
void plat_fs_suspend(int why);
void plat_fs_resume(int why);

/* Main loop: logs what the file layer noted (a failed reopen), and under FS_COUNT the reopen statistics when the
 * game mode changes and every 10 s. */
void plat_fs_poll(int game_mode);

/* FS_COUNT builds: log how many files, directories and archives are open right now (with their names) and the
 * most files open at once since the last report. `when` starts the line, `context` ends it. */
#ifdef FS_COUNT
void plat_fs_report(const char *when, const char *context);
#else
#define plat_fs_report(when, context) ((void)(when), (void)(context))
#endif

#ifdef __cplusplus
}
#endif

#endif
