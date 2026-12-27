/* Sound area: native sound buffers on NDSP, and the plat_sound_* entry points.
 *
 * The decomp's DirectSound wrapper (game/src/lib/src/sound/dx_snd.cpp) calls the SndBuf* functions
 * below. A buffer owns PCM in linear memory (shared between duplicates, like DuplicateSoundBuffer).
 * It takes one of 23 of the 24 NDSP voices only while it plays; Stop remembers the play position so
 * Play resumes, as DirectSound does. Looping buffers (also the streaming ring buffers the game
 * refills behind the play cursor) are played as a looping wave buffer, preceded by a one-shot
 * wave buffer when playback starts away from the beginning.
 *
 * Volume and pan arrive in DirectSound hundredths of a decibel and become NDSP left/right gains. */
#include <3ds.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>

#include "apt_suspend.h"
#include "platform.h"
#include "win32/sound.h"

#define NVOICES 22 /* NDSP voice 23 is the music channel (sound_music.c), voice 22 the movie channel (movie_player.c) */

typedef struct SndData {
    uint8_t *mem; /* linear memory, 0x80 aligned */
    uint8_t *conv; /* signed copy of unsigned 8-bit data, made when playback starts */
    unsigned int size;
    int refs;
} SndData;

struct IDirectSoundBuffer {
    SndData *data;
    int primary;
    int channels;
    int bits;
    int block; /* bytes per sample frame */
    unsigned int native_rate;
    unsigned int freq;
    int vol_mb;
    int pan_mb;
    unsigned int pos; /* play position in bytes while stopped */
    int playing;
    int looping;
    int voice;
    unsigned int start_off;
    int nbufs;
    uint32_t started_ms;
    ndspWaveBuf wb[2];
};

typedef struct IDirectSoundBuffer SndBuf;

static RecursiveLock g_lock;
static int g_lock_ready;
static int g_ndsp_tried;
static int g_ndsp_ok;
static SndBuf *g_voice[NVOICES];

static void lock_ready(void)
{
    if (!g_lock_ready) {
        RecursiveLock_Init(&g_lock);
        g_lock_ready = 1;
    }
}

static void lock(void)
{
    lock_ready();
    RecursiveLock_Lock(&g_lock);
}

static void unlock(void)
{
    RecursiveLock_Unlock(&g_lock);
}

int SndNdspEnsure(void)
{
    lock();
    if (!g_ndsp_tried) {
        Result rc;
        g_ndsp_tried = 1;
        plat_suspend_install_before_ndsp(); /* its DSP hook runs after NDSP's (apt_suspend.c) */
        rc = ndspInit();
        if (R_FAILED(rc)) {
            plat_log("sound: ndspInit failed (0x%08lX); is sdmc:/3ds/dspfirm.cdc installed? Sound is disabled",
                     (unsigned long)rc);
        } else {
            g_ndsp_ok = 1;
            plat_suspend_install_after_ndsp(); /* its DSP hook runs before NDSP's */
            ndspSetOutputMode(NDSP_OUTPUT_STEREO);
            ndspSetMasterVol(1.0f);
        }
    }
    unlock();
    return g_ndsp_ok;
}

/* ---- gains ------------------------------------------------------------------------------ */

static float mb_to_gain(int mb)
{
    if (mb <= -10000)
        return 0.0f;
    if (mb >= 0)
        return 1.0f;
    return powf(10.0f, (float)mb / 2000.0f);
}

static void apply_mix(SndBuf *b)
{
    float mix[12];
    float amp, left, right;

    if (b->voice < 0)
        return;
    memset(mix, 0, sizeof(mix));
    amp = mb_to_gain(b->vol_mb);
    /* DirectSound pan attenuates the opposite side: positive pan quiets the left. */
    left = b->pan_mb > 0 ? mb_to_gain(-b->pan_mb) : 1.0f;
    right = b->pan_mb < 0 ? mb_to_gain(b->pan_mb) : 1.0f;
    mix[0] = amp * left;
    mix[1] = amp * right;
    ndspChnSetMix(b->voice, mix);
}

/* ---- voices ----------------------------------------------------------------------------- */

static int wb_done(const ndspWaveBuf *w)
{
    return ((volatile const ndspWaveBuf *)w)->status == NDSP_WBUF_DONE;
}

static void release_voice(SndBuf *b)
{
    if (b->voice >= 0) {
        ndspChnWaveBufClear(b->voice);
        g_voice[b->voice] = NULL;
        b->voice = -1;
    }
}

/* Current play position in bytes, from the live voice when there is one. */
static unsigned int current_pos(SndBuf *b)
{
    unsigned int pos, size;

    if (!b->playing || b->voice < 0 || !b->data)
        return b->pos;
    size = b->data->size;
    pos = ndspChnGetSamplePos(b->voice) * (unsigned int)b->block;
    if (b->nbufs == 2 && !wb_done(&b->wb[0]))
        pos += b->start_off; /* still on the one-shot lead-in */
    else if (b->nbufs == 1 && !b->looping)
        pos += b->start_off;
    if (size && pos >= size)
        pos %= size;
    return pos;
}

static void refresh(SndBuf *b)
{
    int i, all_done;

    if (!b->playing || b->voice < 0)
        return;
    all_done = 1;
    for (i = 0; i < b->nbufs; i++)
        if (!wb_done(&b->wb[i]))
            all_done = 0;
    if (all_done) {
        b->playing = 0;
        b->pos = 0; /* a buffer that ran off its end rewinds */
        release_voice(b);
    }
}

static int acquire_voice(SndBuf *want)
{
    int i, victim = -1;
    uint32_t oldest = 0;

    for (i = 0; i < NVOICES; i++)
        if (!g_voice[i])
            return i;
    for (i = 0; i < NVOICES; i++)
        if (g_voice[i])
            refresh(g_voice[i]);
    for (i = 0; i < NVOICES; i++)
        if (!g_voice[i])
            return i;
    /* All busy: take the voice that started longest ago, preferring one-shots over loops. */
    for (i = 0; i < NVOICES; i++) {
        SndBuf *o = g_voice[i];
        uint32_t age = plat_ticks_ms() - o->started_ms;
        if (o == want)
            continue;
        if (victim < 0 || (g_voice[victim]->looping && !o->looping) ||
            (g_voice[victim]->looping == o->looping && age > oldest)) {
            victim = i;
            oldest = age;
        }
    }
    if (victim < 0)
        return -1;
    g_voice[victim]->playing = 0;
    g_voice[victim]->pos = 0;
    release_voice(g_voice[victim]);
    return victim;
}

static void data_free(SndData *d)
{
    if (d && --d->refs <= 0) {
        if (d->mem)
            linearFree(d->mem);
        if (d->conv)
            linearFree(d->conv);
        free(d);
    }
}

/* ---- buffers ---------------------------------------------------------------------------- */

static SndBuf *from_handle(int h)
{
    return (SndBuf *)(uintptr_t)h;
}

int SndBufCreate(unsigned int bytes, const WAVEFORMATEX *format)
{
    SndBuf *b;
    SndData *d;

    if (!format || bytes == 0 || !SndNdspEnsure())
        return 0;
    if ((format->nChannels != 1 && format->nChannels != 2) || (format->wBitsPerSample != 8 && format->wBitsPerSample != 16)) {
        plat_log("sound: unsupported buffer format ch=%u bits=%u", (unsigned)format->nChannels, (unsigned)format->wBitsPerSample);
        return 0;
    }
    b = (SndBuf *)calloc(1, sizeof(*b));
    d = (SndData *)calloc(1, sizeof(*d));
    if (!b || !d) {
        free(b);
        free(d);
        return 0;
    }
    d->size = bytes;
    d->refs = 1;
    d->mem = (uint8_t *)linearMemAlign(bytes, 0x80);
    if (!d->mem) {
        plat_log("sound: out of linear memory for a %u byte buffer", bytes);
        free(b);
        free(d);
        return 0;
    }
    /* Silence is 0 for 16-bit and 0x80 for unsigned 8-bit. */
    memset(d->mem, format->wBitsPerSample == 8 ? 0x80 : 0, bytes);
    b->data = d;
    b->channels = format->nChannels;
    b->bits = format->wBitsPerSample;
    b->block = b->channels * (b->bits / 8);
    b->native_rate = format->nSamplesPerSec;
    b->freq = format->nSamplesPerSec;
    b->voice = -1;
    return (int)(uintptr_t)b;
}

int SndBufCreatePrimary(void)
{
    SndBuf *b;
    if (!SndNdspEnsure())
        return 0;
    b = (SndBuf *)calloc(1, sizeof(*b));
    if (!b)
        return 0;
    b->primary = 1;
    b->voice = -1;
    return (int)(uintptr_t)b;
}

int SndBufDuplicate(int buffer)
{
    SndBuf *src = from_handle(buffer), *b;
    if (!src || src->primary || !src->data)
        return 0;
    b = (SndBuf *)calloc(1, sizeof(*b));
    if (!b)
        return 0;
    lock();
    *b = *src;
    memset(b->wb, 0, sizeof(b->wb));
    b->data->refs++;
    b->playing = 0;
    b->voice = -1;
    b->pos = 0;
    b->nbufs = 0;
    b->freq = src->native_rate;
    unlock();
    return (int)(uintptr_t)b;
}

void SndBufRelease(int buffer)
{
    SndBuf *b = from_handle(buffer);
    if (!b)
        return;
    lock();
    release_voice(b);
    data_free(b->data);
    unlock();
    free(b);
}

int SndBufLock(int buffer, unsigned int offset, unsigned int bytes, void **first, unsigned long *firstBytes, void **second,
               unsigned long *secondBytes)
{
    SndBuf *b = from_handle(buffer);
    unsigned int size, n1;

    if (!b || !b->data)
        return 0;
    size = b->data->size;
    if (offset >= size)
        return 0;
    if (bytes > size)
        bytes = size;
    n1 = bytes;
    if (offset + n1 > size)
        n1 = size - offset;
    if (first)
        *first = b->data->mem + offset;
    if (firstBytes)
        *firstBytes = n1;
    if (n1 < bytes && second) {
        *second = b->data->mem;
        if (secondBytes)
            *secondBytes = bytes - n1;
    } else {
        if (second)
            *second = NULL;
        if (secondBytes)
            *secondBytes = 0;
    }
    return 1;
}

void SndBufUnlock(int buffer)
{
    SndBuf *b = from_handle(buffer);
    if (b && b->data)
        plat_snd_cache_flush(b->data->mem, b->data->size); /* the kernel's flush while the DSP sleeps */
}

static void start_voice(SndBuf *b)
{
    SndData *d = b->data;
    unsigned int size = d->size, pos = b->pos, n;
    ndspWaveBuf *w;
    uint8_t *src = d->mem;
    int ch = b->voice;
    u16 fmt;

    if (b->bits == 8) {
        unsigned int i;
        if (!d->conv)
            d->conv = (uint8_t *)linearMemAlign(size, 0x80);
        if (d->conv) {
            for (i = 0; i < size; i++)
                d->conv[i] = (uint8_t)(d->mem[i] ^ 0x80); /* unsigned 8-bit to NDSP's signed */
            src = d->conv;
        }
    }
    if (pos >= size)
        pos = 0;
    pos -= pos % (unsigned int)b->block;

    ndspChnReset(ch);
    ndspChnSetInterp(ch, NDSP_INTERP_LINEAR);
    if (b->channels == 2)
        fmt = b->bits == 8 ? NDSP_FORMAT_STEREO_PCM8 : NDSP_FORMAT_STEREO_PCM16;
    else
        fmt = b->bits == 8 ? NDSP_FORMAT_MONO_PCM8 : NDSP_FORMAT_MONO_PCM16;
    ndspChnSetFormat(ch, fmt);
    ndspChnSetRate(ch, (float)b->freq);
    apply_mix(b);

    memset(b->wb, 0, sizeof(b->wb));
    b->nbufs = 0;
    b->start_off = 0;
    plat_snd_cache_flush(src, size); /* the kernel's flush while the DSP sleeps */
    if (b->looping && pos > 0) {
        w = &b->wb[b->nbufs++];
        w->data_vaddr = src + pos;
        w->nsamples = (size - pos) / (unsigned int)b->block;
        b->start_off = pos;
    }
    w = &b->wb[b->nbufs++];
    if (b->looping) {
        w->data_vaddr = src;
        w->nsamples = size / (unsigned int)b->block;
        w->looping = true;
    } else {
        w->data_vaddr = src + pos;
        w->nsamples = (size - pos) / (unsigned int)b->block;
        b->start_off = pos;
    }
    for (n = 0; n < (unsigned int)b->nbufs; n++)
        ndspChnWaveBufAdd(ch, &b->wb[n]);
    b->started_ms = plat_ticks_ms();
}

int SndBufPlay(int buffer, int looping)
{
    SndBuf *b = from_handle(buffer);
    int v;

    if (!b)
        return 0;
    if (b->primary)
        return 1;
    if (!b->data || !g_ndsp_ok)
        return 0;
    lock();
    refresh(b);
    if (b->playing) {
        /* Already running: DirectSound only changes the loop flag, which needs a restart here. */
        if ((looping != 0) == (b->looping != 0)) {
            unlock();
            return 1;
        }
        b->pos = current_pos(b);
        b->playing = 0;
        release_voice(b);
    }
    v = acquire_voice(b);
    if (v < 0) {
        unlock();
        return 0;
    }
    b->voice = v;
    g_voice[v] = b;
    b->looping = looping != 0;
    b->playing = 1;
    start_voice(b);
    unlock();
    return 1;
}

void SndBufStop(int buffer)
{
    SndBuf *b = from_handle(buffer);
    if (!b || b->primary)
        return;
    lock();
    refresh(b);
    if (b->playing) {
        b->pos = current_pos(b);
        b->playing = 0;
        release_voice(b);
    }
    unlock();
}

void SndBufSetPosition(int buffer, unsigned int position)
{
    SndBuf *b = from_handle(buffer);
    int was_playing, looping;

    if (!b || b->primary || !b->data)
        return;
    lock();
    refresh(b);
    if (position >= b->data->size)
        position = 0;
    was_playing = b->playing;
    looping = b->looping;
    if (was_playing) {
        b->playing = 0;
        release_voice(b);
    }
    b->pos = position;
    unlock();
    if (was_playing)
        SndBufPlay(buffer, looping);
}

unsigned int SndBufGetPosition(int buffer)
{
    SndBuf *b = from_handle(buffer);
    unsigned int pos;
    if (!b || b->primary)
        return 0;
    lock();
    refresh(b);
    pos = current_pos(b);
    unlock();
    return pos;
}

void SndBufGetPositions(int buffer, unsigned int *play, unsigned int *write)
{
    SndBuf *b = from_handle(buffer);
    unsigned int p = 0, w = 0;

    if (b && !b->primary && b->data) {
        p = SndBufGetPosition(buffer);
        w = p;
        if (b->playing) {
            /* DirectSound's write cursor leads the play cursor by its mixing latency. */
            unsigned int lead = (b->freq / 50) * (unsigned int)b->block;
            w = (p + lead) % b->data->size;
            w -= w % (unsigned int)b->block;
        }
    }
    if (play)
        *play = p;
    if (write)
        *write = w;
}

unsigned int SndBufGetStatus(int buffer)
{
    SndBuf *b = from_handle(buffer);
    unsigned int st = 0;
    if (!b || b->primary)
        return b && b->primary ? 1u | 4u : 0u;
    lock();
    refresh(b);
    if (b->playing) {
        st |= 1;
        if (b->looping)
            st |= 4;
    }
    unlock();
    return st;
}

int SndBufSetPan(int buffer, int millibels)
{
    SndBuf *b = from_handle(buffer);
    if (!b || b->primary)
        return 0;
    lock();
    b->pan_mb = millibels;
    apply_mix(b);
    unlock();
    return 1;
}

int SndBufSetVolume(int buffer, int millibels)
{
    SndBuf *b = from_handle(buffer);
    if (!b || b->primary)
        return 0;
    lock();
    b->vol_mb = millibels;
    apply_mix(b);
    unlock();
    return 1;
}

int SndBufSetFrequency(int buffer, unsigned int hertz)
{
    SndBuf *b = from_handle(buffer);
    if (!b || b->primary)
        return 0;
    lock();
    b->freq = hertz;
    if (b->voice >= 0)
        ndspChnSetRate(b->voice, (float)hertz);
    unlock();
    return 1;
}

/* ---- plat_sound_* ----------------------------------------------------------------------- */

void plat_sound_init(void)
{
    SndNdspEnsure();
}

void plat_sound_shutdown(void)
{
    int i;

    SndMusicShutdown();
    SndTimerShutdown();
    lock();
    for (i = 0; i < NVOICES; i++) {
        if (g_voice[i]) {
            g_voice[i]->playing = 0;
            release_voice(g_voice[i]);
        }
    }
    if (g_ndsp_ok) {
        ndspExit();
        g_ndsp_ok = 0;
    }
    g_ndsp_tried = 0;
    unlock();
}

void plat_sound_update(void)
{
    int i;

    if (g_ndsp_ok) {
        lock();
        for (i = 0; i < NVOICES; i++)
            if (g_voice[i])
                refresh(g_voice[i]);
        unlock();
    }
    SndMidiTick();
}
