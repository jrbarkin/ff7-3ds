/* Sound area: Ogg Vorbis music streaming for the music tracks (the Steam Edition's
 * data/music_ogg/<name>.ogg), decoded with Tremor on a worker thread into NDSP wave buffers on
 * one dedicated channel (SND_MUSIC_CHANNEL, withheld from the SFX voice pool).
 *
 * The 1998 code plays MIDI; the 3DS has no synth. The game's MIDI sequencer keeps running on the
 * null device (sound_midi.c) so its state machine (play, stop, pause, volume ramps, cross-fade,
 * song end) is untouched, and that device forwards the events to here:
 *   MidiLoadSongFromLgp      -> SndMusicSelect(name)    remember which track the song is
 *   midiStreamRestart        -> SndMusicStart()         start it, or resume after a pause
 *   midiStreamPause          -> SndMusicPause()
 *   midiStreamStop / Close   -> SndMusicStop()
 *   midiOutSetVolume         -> SndMusicSetGain()       linear 0..1 from the game's volume word
 *   MIDI queue drained       -> SndMusicMidiEnded()     the song ended by itself
 *
 * Loops: LOOPSTART and LOOPLENGTH (in sample frames) from the Vorbis comments; the track repeats
 * from LOOPSTART when it reaches LOOPSTART+LOOPLENGTH. Files without those comments are one-shot
 * jingles (fanfare, yado, fin ...) and play once.
 *
 * All Tremor work (open, decode, seek) happens on the worker; the game thread only posts a
 * command under a lock and never blocks on the SD card. */
#include <3ds.h>
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <tremor/ivorbiscodec.h>
#include <tremor/ivorbisfile.h>

#include "apt_suspend.h"
#include "platform.h"
#include "win32/sound.h"

static volatile int g_park_slot = -1; /* the worker's suspend slot, for SndMusicShutdown */

#define MUSIC_BUFS 8
#define MUSIC_FRAMES 4096 /* per wave buffer: about 93 ms at 44.1 kHz */
#define MUSIC_STACK (48 * 1024)
#define NAME_MAX_LEN 32

enum { CMD_NONE, CMD_PLAY, CMD_STOP };

static LightLock g_mx;
static int g_inited;
static Thread g_thread;
static volatile int g_run;

/* Command mailbox (game thread writes, worker reads), guarded by g_mx. */
static char g_selected[NAME_MAX_LEN]; /* chosen by SndMusicSelect, not started yet */
static int g_cmd;
static char g_cmd_name[NAME_MAX_LEN];
static int g_paused;
static float g_gain = 1.0f;
static int g_gain_dirty = 1;
static volatile int g_cur_looping; /* the playing track loops (read by the game thread) */

/* Worker-owned playback state. */
static OggVorbis_File g_vf;
static int g_open;
static FILE *g_fp;
static int g_looping;
static ogg_int64_t g_loop_start, g_loop_end, g_total, g_pos;
static int g_channels, g_rate;
static ndspWaveBuf g_wb[MUSIC_BUFS];
static int16_t *g_pcm;
static int g_next;
static int g_eof;
static unsigned long g_decoded, g_loops;
static unsigned long g_starved; /* times the worker found no wave buffer queued mid-track (an audible gap) */
static uint32_t g_last_log_ms;
static char g_name[NAME_MAX_LEN];

static void lock(void)
{
    LightLock_Lock(&g_mx);
}

static void unlock(void)
{
    LightLock_Unlock(&g_mx);
}

/* ---- Vorbis comments -------------------------------------------------------------------- */

static ogg_int64_t comment_number(vorbis_comment *vc, const char *key)
{
    size_t kl = strlen(key);
    int i;

    for (i = 0; i < vc->comments; i++) {
        const char *c = vc->user_comments[i];
        size_t j;

        if ((size_t)vc->comment_lengths[i] <= kl || c[kl] != '=')
            continue;
        for (j = 0; j < kl && toupper((unsigned char)c[j]) == key[j]; j++)
            ;
        if (j == kl)
            return (ogg_int64_t)strtoll(c + kl + 1, NULL, 10);
    }
    return -1;
}

/* ---- channel control -------------------------------------------------------------------- */

static void apply_mix(void)
{
    float mix[12];
    float g;

    lock();
    g = g_gain;
    g_gain_dirty = 0;
    unlock();
    memset(mix, 0, sizeof(mix));
    mix[0] = g;
    mix[1] = g;
    ndspChnSetMix(SND_MUSIC_CHANNEL, mix);
}

static void close_track(void)
{
    if (g_open) {
        ndspChnWaveBufClear(SND_MUSIC_CHANNEL);
        ndspChnReset(SND_MUSIC_CHANNEL);
        svcSleepThread(30 * 1000000LL); /* let the DSP drop the cleared buffers */
        ov_clear(&g_vf); /* closes the FILE */
        g_fp = NULL;
        g_open = 0;
        g_cur_looping = 0;
        plat_log("music: stopped '%s' after %lu decoded frames, %lu loops", g_name, g_decoded, g_loops);
    }
    memset(g_wb, 0, sizeof(g_wb));
    g_next = 0;
    g_eof = 0;
}

static void open_track(const char *name)
{
    char path[160];
    vorbis_info *vi;
    ogg_int64_t len;
    int rc, i;

    snprintf(path, sizeof(path), "%sdata/music_ogg/%s.ogg", plat_root_dir(), name);
    for (i = (int)strlen(path) - 1; i >= 0 && path[i] != '/'; i--)
        path[i] = (char)tolower((unsigned char)path[i]);
    g_fp = fopen(path, "rb");
    if (!g_fp) {
        plat_log("music: cannot open %s", path);
        return;
    }
    setvbuf(g_fp, NULL, _IOFBF, 32 * 1024);
    rc = ov_open(g_fp, &g_vf, NULL, 0);
    if (rc < 0) {
        plat_log("music: ov_open failed (%d) for %s", rc, path);
        fclose(g_fp);
        g_fp = NULL;
        return;
    }
    vi = ov_info(&g_vf, -1);
    g_channels = vi->channels > 1 ? 2 : 1;
    g_rate = (int)vi->rate;
    g_total = ov_pcm_total(&g_vf, -1);
    g_loop_start = comment_number(ov_comment(&g_vf, -1), "LOOPSTART");
    len = comment_number(ov_comment(&g_vf, -1), "LOOPLENGTH");
    g_looping = g_loop_start >= 0 && len > 0;
    g_loop_end = g_looping ? g_loop_start + len : 0;
    if (g_looping && g_loop_end > g_total)
        g_loop_end = g_total;
    if (g_looping && g_loop_start >= g_loop_end)
        g_looping = 0;
    g_pos = 0;
    g_decoded = 0;
    g_loops = 0;
    g_eof = 0;
    g_next = 0;
    memset(g_wb, 0, sizeof(g_wb));
    snprintf(g_name, sizeof(g_name), "%s", name);
    g_open = 1;
    g_cur_looping = g_looping;
    g_starved = 0;
    g_last_log_ms = plat_ticks_ms();
    ndspChnReset(SND_MUSIC_CHANNEL);
    ndspChnSetInterp(SND_MUSIC_CHANNEL, NDSP_INTERP_LINEAR);
    ndspChnSetFormat(SND_MUSIC_CHANNEL, g_channels == 2 ? NDSP_FORMAT_STEREO_PCM16 : NDSP_FORMAT_MONO_PCM16);
    ndspChnSetRate(SND_MUSIC_CHANNEL, (float)g_rate);
    apply_mix();
    plat_log("music: playing %s (%d Hz, %d ch, %lld frames, loop %s %lld..%lld)", path, g_rate, g_channels,
             (long long)g_total, g_looping ? "yes" : "no (one-shot)", (long long)g_loop_start,
             (long long)g_loop_end);
#ifdef APT_SUSPEND_SIM
    {
        /* Simulate HOME during the first track's first decoding burst (in first_battle.json the field music
         * 'OB' after the opening movie; the first battle keeps it): ask the main loop for the suspend and wait
         * until it has begun, so the burst's flushes fall inside it (apt_suspend.c). */
        static int fired;
        uint32_t t0 = plat_ticks_ms();
        if (!fired) {
            fired = 1;
            plat_suspend_sim_request();
            while (!plat_suspend_sim_started() && plat_ticks_ms() - t0 < 5000)
                svcSleepThread(1000000LL);
            plat_log("music: APT_SUSPEND_SIM: suspend %s after %lu ms; decoding the first buffers now",
                     plat_suspend_sim_started() ? "began" : "did not begin", (unsigned long)(plat_ticks_ms() - t0));
        }
    }
#endif
}

/* Decode up to `frames` into out; returns frames produced (fewer at the end of a one-shot). */
static int decode_frames(int16_t *out, int frames)
{
    int done = 0;

    while (done < frames && !g_eof) {
        long want = frames - done;
        long got;
        int bs;

        if (g_looping && g_pos >= g_loop_end) {
            if (ov_pcm_seek(&g_vf, g_loop_start) != 0) {
                plat_log("music: loop seek to %lld failed", (long long)g_loop_start);
                g_eof = 1;
                break;
            }
            g_pos = g_loop_start;
            g_loops++;
            plat_log("music: '%s' loop #%lu after %lu decoded frames: seek back to %lld", g_name, g_loops,
                     g_decoded, (long long)g_loop_start);
        }
        if (g_looping && g_pos + want > g_loop_end)
            want = (long)(g_loop_end - g_pos);
        got = ov_read(&g_vf, (char *)(out + (size_t)done * g_channels), (int)(want * g_channels * 2), &bs);
        if (got == OV_HOLE)
            continue;
        if (got <= 0) {
            if (g_looping && got == 0 && !ferror(g_fp)) {
                g_pos = g_loop_end; /* file shorter than the tag claims: loop now */
                continue;
            }
            g_eof = 1;
            break;
        }
        got /= g_channels * 2;
        done += (int)got;
        g_pos += got;
        g_decoded += (unsigned long)got;
    }
    return done;
}

static void pump(void)
{
    int n, live = 0;

    for (n = 0; n < MUSIC_BUFS; n++)
        live += g_wb[n].status == NDSP_WBUF_QUEUED || g_wb[n].status == NDSP_WBUF_PLAYING;
    if (!live && g_decoded > 0 && !g_eof)
        g_starved++;
    for (n = 0; n < MUSIC_BUFS; n++) {
        ndspWaveBuf *w = &g_wb[g_next];
        int16_t *dst = g_pcm + (size_t)g_next * MUSIC_FRAMES * 2;
        int got;

        if (g_eof || plat_suspend_park_requested())
            break;
        if (w->status == NDSP_WBUF_QUEUED || w->status == NDSP_WBUF_PLAYING)
            break;
        got = decode_frames(dst, MUSIC_FRAMES);
        if (got <= 0)
            break;
        memset(w, 0, sizeof(*w));
        w->data_vaddr = dst;
        w->nsamples = (u32)got;
        plat_dsp_flush(dst, (u32)got * (u32)g_channels * 2u);
        ndspChnWaveBufAdd(SND_MUSIC_CHANNEL, w);
        g_next = (g_next + 1) % MUSIC_BUFS;
    }
}

static void worker(void *arg)
{
    int paused_applied = 0;
    int slot = plat_suspend_register("music worker"); /* parks while the DSP sleeps (apt_suspend.c) */
    g_park_slot = slot;

    (void)arg;
    while (g_run) {
        int cmd, paused, dirty;
        char name[NAME_MAX_LEN];

        plat_suspend_checkpoint(slot);
        if (!g_run)
            break;

        lock();
        cmd = g_cmd;
        memcpy(name, g_cmd_name, sizeof(name));
        g_cmd = CMD_NONE;
        paused = g_paused;
        dirty = g_gain_dirty;
        unlock();

        if (cmd != CMD_NONE) {
            close_track();
            if (cmd == CMD_PLAY)
                open_track(name);
            paused_applied = 0;
        }
        if (g_open) {
            if (dirty)
                apply_mix();
            if (paused != paused_applied) {
                ndspChnSetPaused(SND_MUSIC_CHANNEL, paused != 0);
                paused_applied = paused;
                plat_log("music: '%s' %s", g_name, paused ? "paused" : "resumed");
            }
            if (!paused) {
                uint32_t now;

                pump();
                now = plat_ticks_ms();
                if (now - g_last_log_ms >= 4000) {
                    g_last_log_ms = now;
                    plat_log("music: '%s' decoded %lu frames, decoder pos %lld, ndsp slot pos %u, %lu loops%s",
                             g_name, g_decoded, (long long)g_pos, (unsigned)ndspChnGetSamplePos(SND_MUSIC_CHANNEL),
                             g_loops, g_eof ? ", end of stream" : "");
                }
            }
        }
        svcSleepThread(g_open && !paused ? 8 * 1000000LL : 20 * 1000000LL);
    }
    close_track();
    plat_suspend_unregister(slot);
}

void SndMusicDescribe(char *buf, unsigned size, unsigned long *decoded, unsigned long *starved)
{
    if (decoded)
        *decoded = g_decoded;
    if (starved)
        *starved = g_starved;
    if (!g_thread)
        snprintf(buf, size, "off");
    else if (!g_open)
        snprintf(buf, size, "idle");
    else
        snprintf(buf, size, "'%s' decoded %lu, %lu underruns%s", g_name, g_decoded, g_starved,
                 g_paused ? ", paused" : "");
}

/* ---- game-facing API -------------------------------------------------------------------- */

static void ensure(void)
{
    s32 prio = 0x30;

    if (g_inited)
        return;
    g_inited = 1;
    LightLock_Init(&g_mx);
    if (!SndNdspEnsure()) {
        plat_log("music: NDSP is not available; music is disabled");
        return;
    }
    g_pcm = (int16_t *)linearAlloc((size_t)MUSIC_BUFS * MUSIC_FRAMES * 2 * sizeof(int16_t));
    if (!g_pcm) {
        plat_log("music: out of linear memory for the decode buffers; music is disabled");
        return;
    }
    svcGetThreadPriority(&prio, CUR_THREAD_HANDLE);
    g_run = 1;
    g_thread = threadCreate(worker, NULL, MUSIC_STACK, prio, -2, false);
    if (!g_thread)
        g_thread = threadCreate(worker, NULL, MUSIC_STACK, prio, -1, false);
    if (!g_thread) {
        g_run = 0;
        plat_log("music: could not start the decoder thread; music is disabled");
    }
}

void SndMusicSelect(const char *name)
{
    ensure();
    lock();
    strncpy(g_selected, name ? name : "", sizeof(g_selected) - 1);
    g_selected[sizeof(g_selected) - 1] = 0;
    unlock();
}

void SndMusicStart(void)
{
    ensure();
    if (!g_thread)
        return;
    lock();
    if (g_selected[0]) {
        memcpy(g_cmd_name, g_selected, sizeof(g_cmd_name));
        g_selected[0] = 0;
        g_cmd = CMD_PLAY;
    }
    g_paused = 0; /* with nothing selected this resumes after a pause */
    unlock();
}

void SndMusicPause(void)
{
    if (!g_thread)
        return;
    lock();
    g_paused = 1;
    unlock();
}

void SndMusicStop(void)
{
    if (!g_thread)
        return;
    lock();
    g_selected[0] = 0;
    g_cmd = CMD_STOP;
    g_paused = 0;
    unlock();
}

void SndMusicSetGain(float gain)
{
    if (!g_inited)
        return;
    lock();
    g_gain = gain < 0.0f ? 0.0f : (gain > 1.0f ? 1.0f : gain);
    g_gain_dirty = 1;
    unlock();
}

void SndMusicMidiEnded(void)
{
    if (!g_thread)
        return;
    /* A looping track whose MIDI has ended is over; a one-shot plays out to its own end. */
    if (g_cur_looping) {
        lock();
        g_cmd = CMD_STOP;
        unlock();
    }
}

void SndMusicShutdown(void)
{
    if (g_thread) {
        g_run = 0;
        plat_suspend_release(g_park_slot); /* only this worker: the timer stays parked if the DSP still sleeps */
        threadJoin(g_thread, U64_MAX);
        threadFree(g_thread);
        g_thread = NULL;
    }
    if (g_pcm) {
        linearFree(g_pcm);
        g_pcm = NULL;
    }
    g_inited = 0;
}
