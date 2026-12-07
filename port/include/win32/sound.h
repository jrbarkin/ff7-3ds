/* Win32/DirectX/CRT types and constants needed only by the "sound" area. Owned by that area.
 *
 * Types and constants only for the Windows part. The Snd* functions below are the area's own
 * native services (port/3ds/sound_*.c): they are called by name from the rewritten decomp files
 * and are not a Win32 emulation layer. */
#pragma once

#include "win32/base.h"

#ifdef __cplusplus
extern "C" {
#endif

/* ---- Wave formats (packed like the 18-byte Win32 structure the game files embed) ---------- */
#define WAVE_FORMAT_PCM 1
#define WAVE_FORMAT_ADPCM 2

typedef struct tWAVEFORMATEX {
    WORD wFormatTag;
    WORD nChannels;
    DWORD nSamplesPerSec;
    DWORD nAvgBytesPerSec;
    WORD nBlockAlign;
    WORD wBitsPerSample;
    WORD cbSize;
} __attribute__((packed)) WAVEFORMATEX, *LPWAVEFORMATEX;

/* ---- Device capabilities block (96 bytes like DSCAPS; only dwSize and dwFlags are used) ---- */
typedef struct _DSCAPS {
    DWORD dwSize;
    DWORD dwFlags;
    DWORD reserved[22];
} DSCAPS, *LPDSCAPS;

/* The game's lock storage (g_SoundLock): 24 bytes like the Win32 structure; the native lock lives inside it. */
struct _RTL_CRITICAL_SECTION {
    unsigned int opaque[6];
};

/* ---- Multimedia error codes the error-text helpers translate --------------------------- */
#define MMSYSERR_NOERROR 0
#define MMSYSERR_ERROR 1
#define MMSYSERR_BADDEVICEID 2
#define MMSYSERR_NOTENABLED 3
#define MMSYSERR_ALLOCATED 4
#define MMSYSERR_INVALHANDLE 5
#define MMSYSERR_NODRIVER 6
#define MMSYSERR_NOMEM 7
#define MMSYSERR_NOTSUPPORTED 8
#define MMSYSERR_BADERRNUM 9
#define MMSYSERR_INVALFLAG 10
#define MMSYSERR_INVALPARAM 11
#define MMSYSERR_HANDLEBUSY 12
#define MMSYSERR_INVALIDALIAS 13
#define MMSYSERR_BADDB 14
#define MMSYSERR_KEYNOTFOUND 15
#define MMSYSERR_READERROR 16
#define MMSYSERR_WRITEERROR 17
#define MMSYSERR_DELETEERROR 18
#define MMSYSERR_VALNOTFOUND 19
#define MMSYSERR_NODRIVERCB 20
#define MIDIERR_STILLPLAYING 65
#define MIDIERR_NODEVICE 68
#define ACMERR_NOTPOSSIBLE 512
#define ACMERR_BUSY 513
#define ACMERR_UNPREPARED 514

/* ---- Native sound buffer (port/3ds/sound_ndsp.c) ------------------------------------------
 * The decomp's "DirectSound buffer" handles are SndBuf pointers kept in int fields (32-bit).
 * Each buffer owns linear-memory PCM; it is bound to an NDSP voice only while it plays. */
struct IDirectSoundBuffer; /* opaque: the native buffer */

/* Native device bring-up shared by plat_sound_init and the game's DsOpenDevice; 1 when NDSP runs. */
int SndNdspEnsure(void);
/* Buffers. bytes/format as for a secondary buffer; returns 0 when out of memory or no device. */
int SndBufCreate(unsigned int bytes, const WAVEFORMATEX *format);
int SndBufCreatePrimary(void);
int SndBufDuplicate(int buffer);
void SndBufRelease(int buffer);
/* Lock a region (wraps at the end into the second block); returns 1 on success. */
int SndBufLock(int buffer, unsigned int offset, unsigned int bytes, void **first, unsigned long *firstBytes, void **second,
               unsigned long *secondBytes);
void SndBufUnlock(int buffer);
void SndBufSetPosition(int buffer, unsigned int position);
unsigned int SndBufGetPosition(int buffer);
/* Play cursor and write cursor (a little ahead of play) in bytes. */
void SndBufGetPositions(int buffer, unsigned int *play, unsigned int *write);
/* Returns bit 0 set while playing and bit 2 set while it loops (DSBSTATUS_*). */
unsigned int SndBufGetStatus(int buffer);
int SndBufPlay(int buffer, int looping);
void SndBufStop(int buffer);
int SndBufSetPan(int buffer, int millibels);
int SndBufSetVolume(int buffer, int millibels);
int SndBufSetFrequency(int buffer, unsigned int hertz);

/* ---- Locks (libctru RecursiveLock inside the existing 24-byte CRITICAL_SECTION storage) --- */
void SndLockInit(void *storage);
void SndLockEnter(void *storage);
void SndLockLeave(void *storage);
void SndLockDestroy(void *storage);
long SndAtomicExchange(long *target, long value);

/* ---- Timers: callbacks run on one native service thread (port/3ds/sound_timer.c) ---------- */
typedef void (*SndTimerProc)(unsigned int timer, unsigned int message, unsigned long user, unsigned long one,
                             unsigned long two);
/* periodic != 0 repeats every `delayMs`; 0 fires once. Returns a nonzero timer id, 0 on failure. */
unsigned int SndTimerStart(unsigned int delayMs, SndTimerProc proc, unsigned long user, int periodic);
void SndTimerKill(unsigned int timer);
/* Sleep the calling thread for about one millisecond (used by spin-waits). */
void SndYield(void);
/* Stop the service thread and drop every timer (plat_sound_shutdown). */
void SndTimerShutdown(void);
/* Advance the null MIDI device; called from the game thread by plat_sound_update so the stream
 * callback never runs concurrently with the game's own MIDI calls. */
void SndMidiTick(void);

/* ---- Ogg Vorbis music (port/3ds/sound_music.c) ------------------------------------------
 * Driven by the null MIDI device; NDSP voice SND_MUSIC_CHANNEL is reserved for it. */
#define SND_MUSIC_CHANNEL 23
void SndMusicSelect(const char *name); /* track chosen (song name, e.g. "PRE"), not started */
void SndMusicStart(void);              /* start the selected track, or resume after a pause */
void SndMusicPause(void);
void SndMusicStop(void);
void SndMusicSetGain(float gain);      /* 0..1 */
void SndMusicMidiEnded(void);          /* the MIDI sequencer ran out of events */
void SndMusicShutdown(void);

/* ---- MIDI output: PORT-STUB(sound) null device that keeps the stream sequencing alive ------ */
int SndMidiOutGetNumDevs(void);
int SndMidiOutGetDevCapsA(int device, void *caps, int bytes);
int SndMidiOutGetVolume(int handle, void *volume);
int SndMidiOutSetVolume(int handle, int volume);
int SndMidiOutOpen(int *handle, int device, int callback, int instance, int flags);
int SndMidiOutClose(int handle);
int SndMidiOutLongMsg(int handle, void *header, int bytes);
int SndMidiOutPrepareHeader(int handle, void *header, int bytes);
int SndMidiOutUnprepareHeader(int handle, void *header, int bytes);
int SndMidiStreamOpen(int *handle, int *device, int count, void *callback, int instance, int flags);
int SndMidiStreamClose(int handle);
int SndMidiStreamProperty(int handle, void *property, unsigned int flags);
int SndMidiStreamOut(int handle, void *header, int bytes);
int SndMidiStreamStop(int handle);
int SndMidiStreamPause(int handle);
int SndMidiStreamRestart(int handle);

#ifdef __cplusplus
}
#endif
