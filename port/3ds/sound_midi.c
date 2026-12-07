/* Sound area: PORT-STUB(sound) null MIDI output device.
 *
 * The 1998 code plays music through WinMM midiStream*, midiOut*, which the 3DS cannot do (no synth).
 * This device accepts the game's stream buffers, works out how long each would sound from its
 * MIDIEVENT delta times, tempo events and the time-division/tempo properties, and hands each
 * buffer back through the stream callback (MOM_DONE) when that time has passed, so the game's
 * sequencer, loop, fade and stop logic keeps running exactly as it does with a real device.
 * It is silent itself; it forwards start/pause/stop/volume/end to sound_music.c, which streams the
 * Steam Edition's the music_ogg folder's Ogg files for the selected song.
 *
 * Everything runs on the game thread: SndMidiTick is called by plat_sound_update. */
#include <string.h>

#include "platform.h"
#include "win32/sound.h"

#define MOM_OPEN 0x3C7
#define MOM_CLOSE 0x3C8
#define MOM_DONE 0x3C9
#define MHDR_PREPARED 0x2
#define MHDR_INQUEUE 0x4
#define MHDR_DONE 0x1
#define MIDIPROP_SET 0x80000000u
#define MIDIPROP_TIMEDIV 1u
#define MIDIPROP_TEMPO 2u
#define MEVT_TEMPO 0x01
#define MEVT_LONGMSG 0x80
#define MEVT_COMMENT 0x82
#define Q_MAX 16

typedef void (*MidiCallback)(int handle, int message, int instance, int param1, int param2);

/* Win32 MIDIHDR layout (32-bit): the bytes the game fills in. */
typedef struct MidiHdr {
    uint32_t data;
    uint32_t length;
    uint32_t recorded;
    uint32_t user;
    uint32_t flags;
} MidiHdr;

typedef struct Queued {
    MidiHdr *header;
    uint64_t duration_us;
} Queued;

static int g_open;
static int g_playing; /* 0 paused/stopped, 1 running */
static MidiCallback g_callback;
static int g_instance;
static uint32_t g_timediv = 48;
static uint32_t g_tempo = 500000;
static uint32_t g_volume = 0xFFFFFFFFu;
static Queued g_queue[Q_MAX];
static int g_count;
static uint64_t g_budget_us;
static uint32_t g_last_ms;
static int g_logged;

static void log_once(void)
{
    if (!g_logged) {
        g_logged = 1;
        plat_log("PORT-STUB(sound): MIDI output is a silent null device; the sequencer runs but nothing is audible");
    }
}

/* Length in microseconds of the events in a buffer; tempo events change the running tempo. */
static uint64_t buffer_duration(const MidiHdr *h)
{
    const uint8_t *p = (const uint8_t *)(uintptr_t)h->data;
    uint32_t left = h->recorded;
    uint64_t total = 0;
    uint32_t div = g_timediv ? g_timediv : 48;

    if (!p)
        return 0;
    while (left >= 12) {
        uint32_t delta, event, type, extra = 0;
        memcpy(&delta, p, 4);
        memcpy(&event, p + 8, 4);
        total += (uint64_t)delta * g_tempo / div;
        type = event >> 24;
        if (type == MEVT_TEMPO)
            g_tempo = event & 0xFFFFFF;
        else if (type == MEVT_LONGMSG || type == MEVT_COMMENT)
            extra = ((event & 0xFFFFFF) + 3u) & ~3u;
        if (12 + extra > left)
            break;
        p += 12 + extra;
        left -= 12 + extra;
    }
    return total;
}

static void deliver(MidiHdr *h)
{
    h->flags = (h->flags & ~(uint32_t)MHDR_INQUEUE) | MHDR_DONE;
    if (g_callback)
        g_callback(1, MOM_DONE, g_instance, (int)(uintptr_t)h, 0);
}

static MidiHdr *pop_head(void)
{
    MidiHdr *h = g_queue[0].header;
    memmove(&g_queue[0], &g_queue[1], sizeof(Queued) * (size_t)(g_count - 1));
    g_count--;
    return h;
}

static void return_all(void)
{
    while (g_count > 0)
        deliver(pop_head());
    g_budget_us = 0;
}

void SndMidiTick(void)
{
    uint32_t now = plat_ticks_ms();
    uint32_t elapsed = now - g_last_ms;
    int delivered = 0;

    g_last_ms = now;
    if (!g_open || !g_playing)
        return;
    if (elapsed > 100)
        elapsed = 100; /* a long frame must not make the song race ahead */
    g_budget_us += (uint64_t)elapsed * 1000;
    while (g_open && g_playing && g_count > 0 && g_budget_us >= g_queue[0].duration_us && delivered < 8) {
        g_budget_us -= g_queue[0].duration_us;
        delivered++;
        deliver(pop_head());
    }
    if (g_count == 0) {
        g_budget_us = 0;
        if (delivered > 0)
            SndMusicMidiEnded();
    }
}

int SndMidiOutGetNumDevs(void)
{
    return 1;
}

int SndMidiOutGetDevCapsA(int device, void *caps, int bytes)
{
    uint8_t *c = (uint8_t *)caps;
    (void)device;
    if (!caps || bytes < 8)
        return MMSYSERR_INVALPARAM;
    memset(c, 0, (size_t)bytes);
    c[0] = 1; /* wMid: not the SoundFont card (2), not 125 */
    if (bytes >= 8 + 32)
        strncpy((char *)c + 8, "3DS null MIDI (stub)", 31);
    return MMSYSERR_NOERROR;
}

int SndMidiOutGetVolume(int handle, void *volume)
{
    (void)handle;
    if (volume)
        memcpy(volume, &g_volume, 4);
    return MMSYSERR_NOERROR;
}

int SndMidiOutSetVolume(int handle, int volume)
{
    (void)handle;
    g_volume = (uint32_t)volume;
    SndMusicSetGain((float)((uint32_t)volume & 0xFFFFu) / 65535.0f);
    return MMSYSERR_NOERROR;
}

int SndMidiOutOpen(int *handle, int device, int callback, int instance, int flags)
{
    (void)device;
    (void)callback;
    (void)instance;
    (void)flags;
    log_once();
    if (handle)
        *handle = 2;
    return MMSYSERR_NOERROR;
}

int SndMidiOutClose(int handle)
{
    (void)handle;
    return MMSYSERR_NOERROR;
}

int SndMidiOutLongMsg(int handle, void *header, int bytes)
{
    (void)handle;
    (void)header;
    (void)bytes;
    return MMSYSERR_NOERROR;
}

int SndMidiOutPrepareHeader(int handle, void *header, int bytes)
{
    (void)handle;
    (void)bytes;
    if (header)
        ((MidiHdr *)header)->flags |= MHDR_PREPARED;
    return MMSYSERR_NOERROR;
}

int SndMidiOutUnprepareHeader(int handle, void *header, int bytes)
{
    (void)handle;
    (void)bytes;
    if (header)
        ((MidiHdr *)header)->flags &= ~(uint32_t)MHDR_PREPARED;
    return MMSYSERR_NOERROR;
}

int SndMidiStreamOpen(int *handle, int *device, int count, void *callback, int instance, int flags)
{
    (void)device;
    (void)count;
    (void)flags;
    log_once();
    if (g_open)
        return MMSYSERR_ALLOCATED;
    g_open = 1;
    g_playing = 0;
    g_count = 0;
    g_budget_us = 0;
    g_tempo = 500000;
    g_timediv = 48;
    g_callback = (MidiCallback)callback;
    g_instance = instance;
    g_last_ms = plat_ticks_ms();
    if (handle)
        *handle = 1;
    if (g_callback)
        g_callback(1, MOM_OPEN, g_instance, 0, 0);
    return MMSYSERR_NOERROR;
}

int SndMidiStreamClose(int handle)
{
    (void)handle;
    if (!g_open)
        return MMSYSERR_INVALHANDLE;
    g_playing = 0;
    return_all();
    SndMusicStop();
    g_open = 0;
    if (g_callback)
        g_callback(1, MOM_CLOSE, g_instance, 0, 0);
    return MMSYSERR_NOERROR;
}

int SndMidiStreamProperty(int handle, void *property, unsigned int flags)
{
    uint32_t *data = (uint32_t *)property;
    (void)handle;
    if (!data)
        return MMSYSERR_INVALPARAM;
    if (flags & MIDIPROP_SET) {
        if (flags & MIDIPROP_TIMEDIV)
            g_timediv = data[1];
        else if (flags & MIDIPROP_TEMPO)
            g_tempo = data[1];
    } else {
        if (flags & MIDIPROP_TIMEDIV)
            data[1] = g_timediv;
        else if (flags & MIDIPROP_TEMPO)
            data[1] = g_tempo;
    }
    return MMSYSERR_NOERROR;
}

int SndMidiStreamOut(int handle, void *header, int bytes)
{
    MidiHdr *h = (MidiHdr *)header;
    (void)handle;
    (void)bytes;
    if (!g_open || !h)
        return MMSYSERR_INVALHANDLE;
    if (g_count >= Q_MAX)
        return MIDIERR_STILLPLAYING;
    h->flags = (h->flags | MHDR_INQUEUE) & ~(uint32_t)MHDR_DONE;
    g_queue[g_count].header = h;
    g_queue[g_count].duration_us = buffer_duration(h);
    g_count++;
    return MMSYSERR_NOERROR;
}

int SndMidiStreamStop(int handle)
{
    (void)handle;
    if (!g_open)
        return MMSYSERR_INVALHANDLE;
    g_playing = 0;
    return_all();
    SndMusicStop(); /* a real device hands every pending buffer back on stop */
    return MMSYSERR_NOERROR;
}

int SndMidiStreamPause(int handle)
{
    (void)handle;
    if (!g_open)
        return MMSYSERR_INVALHANDLE;
    g_playing = 0;
    SndMusicPause();
    return MMSYSERR_NOERROR;
}

int SndMidiStreamRestart(int handle)
{
    (void)handle;
    if (!g_open)
        return MMSYSERR_INVALHANDLE;
    g_playing = 1;
    g_last_ms = plat_ticks_ms();
    SndMusicStart();
    return MMSYSERR_NOERROR;
}
