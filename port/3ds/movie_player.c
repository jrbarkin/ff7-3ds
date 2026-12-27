/* Native movie player: Theora + Vorbis in Ogg, decoded on the game thread. Owned by the fmv area.
 * See movie_player.h for the interface and docs/movies.md for the format and the design.
 *
 * Demultiplexing follows the libtheora examples (player_example.c): pages are read in order and handed
 * to the Theora or the Vorbis stream state, so whichever decoder needs data pulls pages and the other's
 * pages wait in its stream state (the sound runs at most the sound queue's length ahead). When the movie
 * plays without sound its Vorbis pages are dropped as they are read.
 *
 * Frame numbers come from the Ogg granule positions, not from counting packets: libtheora codes an
 * unchanged frame as an empty packet, the converter's FFmpeg drops those, and the next packet then
 * carries a later frame number. The converter writes one packet per page so that every packet has its
 * own granule position, and the frame count as FF7_FRAMES in the comment header (trailing unchanged
 * frames leave no packet at all). */
#include <3ds.h>
#include <malloc.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>

#include <ogg/ogg.h>
#include <theora/theoradec.h>
#include <tremor/ivorbiscodec.h>

#include "apt_suspend.h"
#include "movie_player.h"
#include "platform.h"
#include "win32/sound.h"

#define READ_CHUNK 16384
#define AUDIO_BUFS 16
#define AUDIO_BUF_FRAMES 2048 /* stereo frames per NDSP wave buffer: 93 ms at 22050 Hz, 46 ms at 44100 Hz */
#define AUDIO_START_BUFS 2 /* buffers queued at once when the sound starts; the rest follow call by call */
#define AUDIO_REFILL_PER_CALL 2 /* buffers decoded per player call while the queue holds enough */
#define AUDIO_STALL_SEC 0.5 /* the DSP has not moved through queued sound for this long: it stalled */
#define AUDIO_MAX_RESYNCS 3 /* after this many stalls the movie gives up its sound */
#define GAP_SEC 0.5 /* the game did not call the player for this long (HOME menu, a long load) */
#define TICKS_PER_SEC ((double)SYSCLOCK_ARM11)

#ifndef FMV_MOVIE_DIR
#define FMV_MOVIE_DIR "movies_3ds"
#endif

struct MoviePlayer {
    FILE *f;
    char name[64];
    ogg_sync_state oy;
    int eof; /* the file has no more pages */

    /* video */
    ogg_stream_state to;
    th_info ti;
    th_comment tc;
    th_dec_ctx *td;
    int width, height; /* the picture */
    double fps;
    int nframes; /* frames in the movie; 0 while unknown */
    int frame; /* current frame index, -1 before the first */
    int last_coded; /* frame index of the last packet given to the decoder, -1 before the first */
    int video_done; /* no packet after last_coded */
    int have_picture, picture_changed;
    int end; /* the end is due (movie_player_advance returned 0) */
    int last_held; /* the last frame has been made current and its presentation waited for */
    double sync_at; /* movie_player_sync waits until this movie time; < 0: nothing to wait for */
    double next_report; /* movie time of the next periodic stats line */
    int rewinds;
    int test_faults; /* FMV_TEST_FAULTS: the faults injected so far */

    /* audio */
    int has_audio;
    int audio_discard; /* the movie plays without its sound: Vorbis pages are dropped as they are read */
    ogg_stream_state vo;
    vorbis_info vi;
    vorbis_comment vc;
    vorbis_dsp_state vd;
    vorbis_block vb;
    int audio_on; /* the NDSP channel is ours and set up */
    int audio_rate, audio_channels;
    int audio_eos; /* the Vorbis stream has no more samples */
    int16_t *pcm; /* AUDIO_BUFS * AUDIO_BUF_FRAMES * 2 samples, linear memory */
    ndspWaveBuf wb[AUDIO_BUFS];
    int64_t wb_start[AUDIO_BUFS]; /* movie sample at which each queued buffer starts */
    int wb_next; /* the next buffer to fill, in queue order */
    int64_t queued_end; /* movie sample after the last queued one */
    int64_t done_end; /* movie sample after the last buffer that finished playing */
    int64_t silence_left; /* samples of silence to queue before more sound (after a resync) */

    /* clock */
    int started, paused;
    int audio_clock; /* the clock follows the sound */
    int audio_stalled; /* the clock left the sound because the DSP stopped taking it; resync pending */
    double clock_base; /* movie seconds at tick_base (system-tick clock) */
    uint64_t tick_base;
    double paused_at;
    int64_t last_pos; /* sound position at the last look */
    uint64_t stall_since; /* tick since which the sound position has not moved with sound queued */
    uint64_t last_look; /* tick of the last movie_player_clock */
    uint64_t last_pump; /* tick of the last movie_player_pump */
    u16 chn_format; /* the channel's format and rate as it reported them after our setup */
    float chn_rate;

    MoviePlayerStats st;
};

static int g_channel_owner; /* nonzero while a player holds MOVIE_NDSP_CHANNEL */
static int g_files_open;    /* players with a movie file open */

int movie_player_playing(void)
{
    return g_files_open > 0;
}

static void clock_to_tick(MoviePlayer *mp, double t, uint64_t now);

/* Seconds from tick b to tick a, signed (a may be earlier). */
static inline double secs(uint64_t a, uint64_t b)
{
    return (double)(int64_t)(a - b) / TICKS_PER_SEC;
}

static uint32_t heap_in_use(void)
{
    struct mallinfo mi = mallinfo();
    return (uint32_t)mi.uordblks;
}

/* ---- file and pages ----------------------------------------------------------------------------- */

static int read_page(MoviePlayer *mp, ogg_page *og)
{
    while (ogg_sync_pageout(&mp->oy, og) != 1) {
        if (mp->eof || !mp->f)
            return 0;
        char *buf = ogg_sync_buffer(&mp->oy, READ_CHUNK);
        size_t n = buf ? fread(buf, 1, READ_CHUNK, mp->f) : 0;
        if (n == 0) {
            mp->eof = 1;
            return 0;
        }
        ogg_sync_wrote(&mp->oy, (long)n);
    }
    return 1;
}

static void queue_page(MoviePlayer *mp, ogg_page *og)
{
    int serial = ogg_page_serialno(og);
    if (serial == mp->to.serialno)
        ogg_stream_pagein(&mp->to, og);
    else if (mp->has_audio && !mp->audio_discard && serial == mp->vo.serialno)
        ogg_stream_pagein(&mp->vo, og);
}

/* Reads one more page into the stream states; 0 at the end of the file. */
static int demux(MoviePlayer *mp)
{
    ogg_page og;
    if (!read_page(mp, &og))
        return 0;
    queue_page(mp, &og);
    return 1;
}

/* ---- path ----------------------------------------------------------------------------------------- */

static void converted_path(const char *game_path, char *out, unsigned cap, char *name, unsigned name_cap)
{
    const char *base = game_path;
    for (const char *p = game_path; *p; p++)
        if (*p == '/' || *p == '\\' || *p == ':')
            base = p + 1;
#ifdef FMV_FORCE_MOVIE
    {
        static int forced;
        if (!forced++) {
            plat_log("movie: FMV_FORCE_MOVIE: playing %s for %s", FMV_FORCE_MOVIE, base);
            base = FMV_FORCE_MOVIE;
        }
    }
#endif
    unsigned n = 0;
    while (base[n] && base[n] != '.' && n + 1 < name_cap) {
        name[n] = base[n];
        n++;
    }
    name[n] = 0;
    char want[256];
    snprintf(want, sizeof want, "%sdata/%s/%s.ogv", plat_root_dir(), FMV_MOVIE_DIR, name);
    plat_map_path(want, out, cap); /* the case on the card may differ (Explode.avi) */
}

/* ---- open and close --------------------------------------------------------------------------------- */

static int parse_headers(MoviePlayer *mp)
{
    th_setup_info *ts = NULL;
    ogg_packet op;
    ogg_page og;
    int theora_p = 0, theora_hdr = 0, vorbis_p = 0;
    int ok = 0;

    th_info_init(&mp->ti);
    th_comment_init(&mp->tc);
    vorbis_info_init(&mp->vi);
    vorbis_comment_init(&mp->vc);

    /* The beginning-of-stream pages name the logical streams. */
    for (;;) {
        if (!read_page(mp, &og))
            goto out;
        if (!ogg_page_bos(&og)) {
            queue_page(mp, &og);
            break;
        }
        ogg_stream_state test;
        ogg_stream_init(&test, ogg_page_serialno(&og));
        ogg_stream_pagein(&test, &og);
        if (ogg_stream_packetpeek(&test, &op) != 1) {
            ogg_stream_clear(&test);
            continue;
        }
        if (!theora_p && (theora_hdr = th_decode_headerin(&mp->ti, &mp->tc, &ts, &op)) >= 0) {
            memcpy(&mp->to, &test, sizeof test);
            theora_p = 1;
            if (theora_hdr)
                ogg_stream_packetout(&mp->to, NULL);
        } else if (!vorbis_p && vorbis_synthesis_headerin(&mp->vi, &mp->vc, &op) >= 0) {
            memcpy(&mp->vo, &test, sizeof test);
            vorbis_p = 1;
            mp->has_audio = 1;
            ogg_stream_packetout(&mp->vo, NULL);
        } else {
            ogg_stream_clear(&test);
        }
    }
    if (!theora_p) {
        plat_log("movie: %s has no Theora stream", mp->name);
        goto out;
    }
    /* The remaining header packets: Theora's comment and setup, Vorbis's comment and codebooks. */
    while ((theora_p && theora_hdr) || (vorbis_p && vorbis_p < 3)) {
        int r;
        while (theora_hdr && (r = ogg_stream_packetpeek(&mp->to, &op)) != 0) {
            if (r < 0)
                continue;
            theora_hdr = th_decode_headerin(&mp->ti, &mp->tc, &ts, &op);
            if (theora_hdr < 0) {
                plat_log("movie: %s: bad Theora header (%d)", mp->name, theora_hdr);
                goto out;
            }
            if (theora_hdr > 0)
                ogg_stream_packetout(&mp->to, NULL);
            theora_p++;
        }
        while (vorbis_p && vorbis_p < 3 && (r = ogg_stream_packetout(&mp->vo, &op)) != 0) {
            if (r < 0)
                continue;
            if (vorbis_synthesis_headerin(&mp->vi, &mp->vc, &op) != 0) {
                plat_log("movie: %s: bad Vorbis header; playing without sound", mp->name);
                vorbis_p = 0;
                mp->audio_discard = 1;
                ogg_stream_reset(&mp->vo);
                break;
            }
            vorbis_p++;
        }
        if (!((theora_p && theora_hdr) || (vorbis_p && vorbis_p < 3)))
            break;
        if (!demux(mp)) {
            plat_log("movie: %s: end of file in the headers", mp->name);
            goto out;
        }
    }
    mp->td = th_decode_alloc(&mp->ti, ts);
    if (!mp->td) {
        plat_log("movie: %s: th_decode_alloc failed", mp->name);
        goto out;
    }
    if (mp->ti.pixel_fmt != TH_PF_420) {
        plat_log("movie: %s: pixel format %d is not 4:2:0", mp->name, (int)mp->ti.pixel_fmt);
        goto out;
    }
    mp->width = (int)mp->ti.pic_width;
    mp->height = (int)mp->ti.pic_height;
    mp->fps = mp->ti.fps_denominator ? (double)mp->ti.fps_numerator / mp->ti.fps_denominator : 15.0;
    if (mp->fps <= 0.0)
        mp->fps = 15.0;
    const char *frames = th_comment_query(&mp->tc, (char *)"FF7_FRAMES", 0);
    mp->nframes = frames ? atoi(frames) : 0;
    if (mp->has_audio && !mp->audio_discard) {
        vorbis_synthesis_init(&mp->vd, &mp->vi);
        vorbis_block_init(&mp->vd, &mp->vb);
        mp->audio_rate = (int)mp->vi.rate;
        mp->audio_channels = mp->vi.channels;
        if (mp->audio_rate <= 0) {
            plat_log("movie: %s: Vorbis rate %d; playing without sound", mp->name, mp->audio_rate);
            mp->audio_discard = 1;
            ogg_stream_reset(&mp->vo);
        }
    }
    ok = 1;
out:
    if (ts)
        th_setup_free(ts);
    return ok;
}

MoviePlayer *movie_player_open(const char *game_path)
{
    const uint32_t heap_before = heap_in_use();
    MoviePlayer *mp = (MoviePlayer *)calloc(1, sizeof *mp);
    char path[320];
    if (!mp)
        return NULL;
    mp->st.heap_before = heap_before;
    converted_path(game_path ? game_path : "", path, sizeof path, mp->name, sizeof mp->name);
    mp->frame = -1;
    mp->last_coded = -1;
    mp->sync_at = -1.0;
    mp->to.serialno = -1;
    mp->vo.serialno = -1;
    mp->f = fopen(path, "rb");
    if (!mp->f) {
        plat_log("movie: no converted movie %s for %s (tools/movie_convert.py)", path, game_path ? game_path : "");
        free(mp);
        return NULL;
    }
    setvbuf(mp->f, NULL, _IONBF, 0); /* the Ogg sync layer reads in READ_CHUNK blocks already */
    g_files_open++;
    ogg_sync_init(&mp->oy);
    if (!parse_headers(mp)) {
        movie_player_close(mp);
        return NULL;
    }
    mp->st.heap_open = mp->st.heap_peak = heap_in_use();
    plat_log("movie: %s: %dx%d, %.3g fps, %d frames, %s; the player took %lu KiB of heap (in use %lu KiB), linear "
             "free %lu KiB", mp->name, mp->width, mp->height, mp->fps, mp->nframes,
             !mp->has_audio ? "no sound" : mp->audio_discard ? "sound unusable" : "sound",
             (unsigned long)((mp->st.heap_open - heap_before) >> 10), (unsigned long)(mp->st.heap_open >> 10),
             (unsigned long)(linearSpaceFree() >> 10));
    if (mp->has_audio && !mp->audio_discard)
        plat_log("movie: %s: sound %d Hz, %d channels, NDSP channel %d", mp->name, mp->audio_rate,
                 mp->audio_channels, MOVIE_NDSP_CHANNEL);
    return mp;
}

MoviePlayer *movie_player_open_blank(const char *game_path, int frames, double fps)
{
    MoviePlayer *mp;
    char path[320];
    if (frames <= 0 || fps <= 0.0 || !(mp = (MoviePlayer *)calloc(1, sizeof *mp)))
        return NULL;
    converted_path(game_path ? game_path : "", path, sizeof path, mp->name, sizeof mp->name);
    mp->st.heap_before = heap_in_use();
    mp->frame = -1;
    mp->last_coded = -1;
    mp->sync_at = -1.0;
    mp->to.serialno = -1;
    mp->vo.serialno = -1;
    ogg_sync_init(&mp->oy);
    th_info_init(&mp->ti);
    th_comment_init(&mp->tc);
    vorbis_info_init(&mp->vi);
    vorbis_comment_init(&mp->vc);
    mp->width = 320;
    mp->height = 224;
    mp->fps = fps;
    mp->nframes = frames;
    mp->eof = mp->video_done = 1;
    mp->picture_changed = 1; /* one black picture, so the textures are loaded (a texture never loaded draws white) */
    mp->st.heap_open = mp->st.heap_peak = heap_in_use();
    plat_log("movie: %s: PORT-STUB(fmv) no converted movie; %d frames at %.3g fps without picture or sound, so "
             "the game's frame-synchronised code runs", mp->name, frames, fps);
    return mp;
}

static void audio_off(MoviePlayer *mp)
{
    if (!mp->audio_on)
        return;
    ndspChnWaveBufClear(MOVIE_NDSP_CHANNEL);
    ndspChnReset(MOVIE_NDSP_CHANNEL);
    mp->audio_on = 0;
    g_channel_owner = 0;
}

/* The movie goes on without its sound: the channel is given back and Vorbis pages are dropped from here. */
static void audio_give_up(MoviePlayer *mp)
{
    audio_off(mp);
    mp->audio_clock = 0;
    mp->audio_stalled = 0;
    if (mp->has_audio && !mp->audio_discard) {
        mp->audio_discard = 1;
        ogg_stream_reset(&mp->vo); /* frees the pages waiting in the Vorbis stream state */
    }
}

/* Timing and memory so far (docs/movies.md): at close, and every 30 s of a long movie. */
static void log_stats(MoviePlayer *mp, const char *when)
{
    const MoviePlayerStats *s = &mp->st;
    double ms = 1000.0 / TICKS_PER_SEC;
    double span = (double)(s->last_advance - s->first_advance) * ms;
    plat_log("movie: %s %s: theora %.2f ms/frame (max %.2f, %lu decoded), rgb565 %.2f ms/frame (max %.2f, %lu), "
             "texture upload %.2f ms/frame (max %.2f, %lu), vorbis %.2f ms per 1000 samples (%lu samples); "
             "%lu frames skipped, %lu late",
             mp->name, when, s->video_frames ? s->video_ticks * ms / s->video_frames : 0.0, s->video_ticks_max * ms,
             (unsigned long)s->video_frames,
             s->converted_frames ? s->convert_ticks * ms / s->converted_frames : 0.0, s->convert_ticks_max * ms,
             (unsigned long)s->converted_frames, s->uploads ? s->upload_us / 1000.0 / s->uploads : 0.0,
             s->upload_us_max / 1000.0, (unsigned long)s->uploads,
             s->audio_samples ? s->audio_ticks * ms * 1000.0 / s->audio_samples : 0.0, (unsigned long)s->audio_samples,
             (unsigned long)s->skipped_frames, (unsigned long)s->late_frames);
    if (s->advances > 1)
        plat_log("movie: %s %s: %lu updates over %.0f ms: %.2f ms apart, %.2f ms of it waiting for the frame's time; "
                 "frame %d of %d",
                 mp->name, when, (unsigned long)s->advances, span, span / (s->advances - 1),
                 s->wait_ticks * ms / s->advances, mp->frame, movie_player_frame_count(mp));
    plat_log("movie: %s %s: heap in use %lu KiB at open, peak %lu KiB while playing (+%ld KiB); sound queue ran dry "
             "%lu times, DSP stalls %lu, channel taken %lu, resyncs %lu, game gaps %lu",
             mp->name, when, (unsigned long)(s->heap_open >> 10), (unsigned long)(s->heap_peak >> 10),
             (long)((int64_t)s->heap_peak - (int64_t)s->heap_open) / 1024, (unsigned long)s->underruns,
             (unsigned long)s->stalls, (unsigned long)s->takeovers, (unsigned long)s->resyncs, (unsigned long)s->gaps);
    if (mp->audio_on) {
        movie_player_pump(mp); /* collects the buffers that finished */
        plat_log("movie: %s %s: sound %lld samples queued, %lld played (%.3f s); clock %s at %.3f s", mp->name, when,
                 (long long)mp->queued_end, (long long)mp->done_end, (double)mp->done_end / mp->audio_rate,
                 mp->audio_clock ? "following the sound" : "on the system tick", movie_player_clock(mp));
    }
}

void movie_player_close(MoviePlayer *mp)
{
    if (!mp)
        return;
    plat_perf_movie_active(0);
    const int report = mp->started && mp->st.video_frames;
    const uint32_t heap_before = mp->st.heap_before;
    char name[sizeof mp->name];
    memcpy(name, mp->name, sizeof name);
    if (report)
        log_stats(mp, "at close");
    const uint32_t heap_at_close = heap_in_use();
    const uint32_t took_at_open = mp->st.heap_open - heap_before;
    audio_off(mp);
    if (mp->pcm)
        linearFree(mp->pcm);
    if (mp->has_audio && mp->vd.vi) {
        vorbis_block_clear(&mp->vb);
        vorbis_dsp_clear(&mp->vd);
    }
    vorbis_comment_clear(&mp->vc);
    vorbis_info_clear(&mp->vi);
    if (mp->vo.serialno != -1 || mp->has_audio)
        ogg_stream_clear(&mp->vo);
    if (mp->td)
        th_decode_free(mp->td);
    th_comment_clear(&mp->tc);
    th_info_clear(&mp->ti);
    if (mp->to.serialno != -1)
        ogg_stream_clear(&mp->to);
    ogg_sync_clear(&mp->oy);
    if (mp->f) {
        fclose(mp->f);
        g_files_open--;
    }
    free(mp);
    if (report) {
        uint32_t h = heap_in_use();
        /* The player frees what it took at the open plus what its buffers grew by; the rest of the change since
         * the open is the game's own (the credits and the graphics driver allocate while a movie plays). */
        plat_log("movie: %s closed: the player freed %lu KiB (took %lu KiB at the open); game heap in use %lu KiB, "
                 "%+ld KiB against before the open",
                 name, (unsigned long)((heap_at_close - h) >> 10), (unsigned long)(took_at_open >> 10),
                 (unsigned long)(h >> 10), ((long)h - (long)heap_before) / 1024);
    }
}

int movie_player_width(const MoviePlayer *mp) { return mp ? mp->width : 0; }
int movie_player_height(const MoviePlayer *mp) { return mp ? mp->height : 0; }
double movie_player_fps(const MoviePlayer *mp) { return mp ? mp->fps : 15.0; }
int movie_player_frame(const MoviePlayer *mp) { return mp ? mp->frame : -1; }
int movie_player_picture_changed(const MoviePlayer *mp) { return mp && mp->picture_changed; }

int movie_player_frame_count(const MoviePlayer *mp)
{
    if (!mp)
        return 0;
    if (mp->nframes > 0)
        return mp->nframes;
    return mp->video_done ? mp->last_coded + 1 : 0;
}

void movie_player_stats(const MoviePlayer *mp, MoviePlayerStats *out)
{
    if (mp && out)
        *out = mp->st;
}

void movie_player_note_upload(MoviePlayer *mp, uint32_t us)
{
    if (mp) {
        /* not credited to the perf MOVIE phase: gfxn_tex_set_pixels already charges this time to TEX */
        mp->st.upload_us += us;
        mp->st.uploads++;
        if (us > mp->st.upload_us_max)
            mp->st.upload_us_max = us;
    }
}

/* ---- sound ----------------------------------------------------------------------------------------- */

static void audio_channel_setup(MoviePlayer *mp)
{
    int ch = MOVIE_NDSP_CHANNEL;
    float mix[12];
    ndspChnWaveBufClear(ch);
    ndspChnReset(ch);
    ndspChnSetInterp(ch, NDSP_INTERP_LINEAR);
    ndspChnSetRate(ch, (float)mp->audio_rate);
    ndspChnSetFormat(ch, NDSP_FORMAT_STEREO_PCM16);
    /* Full volume, as the 1998 graph's default audio renderer played it (the game's volume settings are
     * for its own sound effects and music). */
    memset(mix, 0, sizeof mix);
    mix[0] = mix[1] = 1.0f;
    ndspChnSetMix(ch, mix);
    ndspChnSetPaused(ch, false);
    mp->chn_format = ndspChnGetFormat(ch); /* as the channel reports them, to notice someone else's reset */
    mp->chn_rate = ndspChnGetRate(ch);
    for (int i = 0; i < AUDIO_BUFS; i++) {
        memset(&mp->wb[i], 0, sizeof mp->wb[i]);
        mp->wb[i].data_vaddr = mp->pcm + (size_t)i * AUDIO_BUF_FRAMES * 2;
        mp->wb[i].status = NDSP_WBUF_FREE;
    }
    mp->wb_next = 0;
}

static int audio_setup(MoviePlayer *mp)
{
    if (!mp->has_audio || mp->audio_discard || mp->audio_on)
        return mp->audio_on;
    if (!SndNdspEnsure())
        return 0; /* no DSP firmware: the movie plays silent, clocked by the system tick */
    if (g_channel_owner) {
        plat_log("movie: NDSP channel %d is busy; %s plays without sound", MOVIE_NDSP_CHANNEL, mp->name);
        return 0;
    }
    if (!mp->pcm) {
        mp->pcm = (int16_t *)linearAlloc(AUDIO_BUFS * AUDIO_BUF_FRAMES * 2 * sizeof(int16_t));
        if (!mp->pcm) {
            plat_log("movie: no linear memory for the sound of %s", mp->name);
            return 0;
        }
    }
    audio_channel_setup(mp);
    mp->queued_end = mp->done_end = 0;
    mp->silence_left = 0;
    mp->audio_on = 1;
    g_channel_owner = 1;
    return 1;
}

static inline int16_t clip16(ogg_int32_t v)
{
    v >>= 9; /* Tremor's samples carry 9 more bits than 16-bit PCM (as ov_read shifts them) */
    return (int16_t)(v > 32767 ? 32767 : v < -32768 ? -32768 : v);
}

/* Decodes up to `want` stereo frames into out (NULL: decodes and drops them); fewer at the end of the stream. */
static int audio_decode(MoviePlayer *mp, int16_t *out, int want)
{
    int got = 0;
    uint64_t t0 = svcGetSystemTick();
    while (got < want && !mp->audio_eos) {
        ogg_int32_t **pcm;
        int n = vorbis_synthesis_pcmout(&mp->vd, &pcm);
        if (n > 0) {
            int k = n < want - got ? n : want - got;
            if (out) {
                int16_t *o = out + got * 2;
                if (mp->audio_channels >= 2) {
                    for (int i = 0; i < k; i++) {
                        o[2 * i] = clip16(pcm[0][i]);
                        o[2 * i + 1] = clip16(pcm[1][i]);
                    }
                } else {
                    for (int i = 0; i < k; i++)
                        o[2 * i] = o[2 * i + 1] = clip16(pcm[0][i]);
                }
            }
            vorbis_synthesis_read(&mp->vd, k);
            got += k;
            continue;
        }
        ogg_packet op;
        int r = ogg_stream_packetout(&mp->vo, &op);
        if (r > 0) {
            if (vorbis_synthesis(&mp->vb, &op) == 0)
                vorbis_synthesis_blockin(&mp->vd, &mp->vb);
        } else if (r == 0 && !demux(mp)) {
            mp->audio_eos = 1;
        }
    }
    mp->st.audio_ticks += svcGetSystemTick() - t0;
    mp->st.audio_samples += (uint32_t)got;
    return got;
}

/* Queues one more wave buffer (silence first if a resync asked for it). 0 when there is nothing to queue. */
static int audio_queue_one(MoviePlayer *mp)
{
    ndspWaveBuf *w = &mp->wb[mp->wb_next];
    if (w->status != NDSP_WBUF_FREE && w->status != NDSP_WBUF_DONE)
        return 0;
    int16_t *dst = mp->pcm + (size_t)mp->wb_next * AUDIO_BUF_FRAMES * 2;
    w->data_vaddr = dst;
    int n;
    if (mp->silence_left > 0) {
        n = mp->silence_left < AUDIO_BUF_FRAMES ? (int)mp->silence_left : AUDIO_BUF_FRAMES;
        memset(dst, 0, (size_t)n * 4);
        mp->silence_left -= n;
    } else {
        if (mp->audio_eos)
            return 0;
        n = audio_decode(mp, dst, AUDIO_BUF_FRAMES);
        if (n <= 0)
            return 0;
    }
    w->nsamples = (u32)n;
    w->looping = false;
    mp->wb_start[mp->wb_next] = mp->queued_end;
    mp->queued_end += n;
    plat_dsp_flush(dst, (u32)n * 4);
    ndspChnWaveBufAdd(MOVIE_NDSP_CHANNEL, w);
    mp->wb_next = (mp->wb_next + 1) % AUDIO_BUFS;
    return 1;
}

/* Buffers queued that have not finished playing. */
static int audio_pending(const MoviePlayer *mp)
{
    int n = 0;
    for (int i = 0; i < AUDIO_BUFS; i++)
        n += mp->wb[i].status == NDSP_WBUF_QUEUED || mp->wb[i].status == NDSP_WBUF_PLAYING;
    return n;
}

static void audio_refill(MoviePlayer *mp, int max_bufs)
{
    for (int queued = 0; queued < max_bufs && audio_queue_one(mp); queued++) {
    }
}

void movie_player_pump(MoviePlayer *mp)
{
    if (!mp || !mp->audio_on)
        return;
    const uint64_t now = svcGetSystemTick();
    const double dt = secs(now, mp->last_pump);
    mp->last_pump = now;
    const int64_t before = mp->done_end;
    for (int i = 0; i < AUDIO_BUFS; i++) {
        ndspWaveBuf *w = &mp->wb[i];
        if (w->status == NDSP_WBUF_DONE && mp->wb_start[i] + w->nsamples > mp->done_end)
            mp->done_end = mp->wb_start[i] + w->nsamples;
    }
    if (mp->paused || !mp->started || mp->audio_stalled)
        return;
    /* Someone else reset the channel (a sound effect taking the voice): it no longer has our format or rate, or
     * our buffers all came back finished faster than they could have played. The sound before the reset was at
     * the last position seen plus the time since; the clock carries on from there on the tick, and the next look
     * queues the sound again (movie_player_clock, audio_resync). */
    if (ndspChnGetFormat(MOVIE_NDSP_CHANNEL) != mp->chn_format || ndspChnGetRate(MOVIE_NDSP_CHANNEL) != mp->chn_rate ||
        mp->done_end - before > (int64_t)((dt * 1.25 + 0.1) * mp->audio_rate) + AUDIO_BUF_FRAMES) {
        double t = (double)mp->last_pos / mp->audio_rate + secs(now, mp->last_look);
        mp->done_end = before;
        mp->st.takeovers++;
        plat_log("movie: %s: NDSP channel %d was reset by another user at about %.3f s; queueing the sound again",
                 mp->name, MOVIE_NDSP_CHANNEL, t);
        clock_to_tick(mp, t, now);
        mp->audio_stalled = 1;
        return;
    }
    int pending = audio_pending(mp);
    if (pending == 0 && mp->queued_end > 0 && (!mp->audio_eos || mp->silence_left > 0)) {
        if (mp->st.underruns++ < 4) /* the game did not call in time: the sound clock waited */
            plat_log("movie: %s: the sound queue ran dry at %.3f s of sound; the clock waited for it", mp->name,
                     (double)mp->done_end / mp->audio_rate);
    }
    /* Refill in queue order, a couple of buffers per call so the Vorbis decoding is spread over the frames;
     * the whole queue when it is about to run dry. */
    audio_refill(mp, pending < AUDIO_START_BUFS ? AUDIO_BUFS : AUDIO_REFILL_PER_CALL);
}

/* Movie samples the DSP has played. */
static int64_t audio_position(MoviePlayer *mp)
{
    int ch = MOVIE_NDSP_CHANNEL;
    for (int tries = 0; tries < 4; tries++) {
        u16 seq = ndspChnGetWaveBufSeq(ch);
        u32 pos = ndspChnGetSamplePos(ch);
        if (seq != ndspChnGetWaveBufSeq(ch))
            continue;
        for (int i = 0; i < AUDIO_BUFS; i++) {
            ndspWaveBuf *w = &mp->wb[i];
            if (w->status == NDSP_WBUF_PLAYING && w->sequence_id == seq && pos <= w->nsamples)
                return mp->wb_start[i] + pos;
        }
        break;
    }
    return mp->done_end; /* between buffers, or the queue ran dry */
}

/* The DSP stopped taking the queued sound while the clock ran on the system tick: throws the queue away and
 * queues the sound again from movie time t (dropping the samples before it, or padding with silence up to the
 * samples already decoded past it), so the sound clock can take over again in step with the picture. */
static void audio_resync(MoviePlayer *mp, double t)
{
    if (++mp->st.resyncs > AUDIO_MAX_RESYNCS) {
        plat_log("movie: %s: the sound stopped %lu times (DSP stalls %lu, channel taken %lu); going on without it",
                 mp->name, (unsigned long)(mp->st.resyncs - 1), (unsigned long)mp->st.stalls,
                 (unsigned long)mp->st.takeovers);
        audio_give_up(mp);
        return;
    }
    int64_t target = (int64_t)(t * mp->audio_rate);
    /* The queued buffers still hold their samples (whoever stopped them did not touch our memory): the ones that
     * reach past `target` are queued again, in order, the first from `target` on. */
    int idx[AUDIO_BUFS], n = 0;
    int64_t start[AUDIO_BUFS], len[AUDIO_BUFS];
    for (int i = 0; i < AUDIO_BUFS && target < mp->queued_end; i++) {
        int64_t b = mp->wb_start[i], e = b + (int64_t)mp->wb[i].nsamples;
        if (mp->wb[i].nsamples > 0 && e > target && b < mp->queued_end) {
            int k = n++;
            while (k > 0 && start[k - 1] > b) {
                idx[k] = idx[k - 1];
                start[k] = start[k - 1];
                len[k] = len[k - 1];
                k--;
            }
            idx[k] = i;
            start[k] = b;
            len[k] = e - b;
        }
    }
    int64_t old_end = mp->queued_end;
    audio_channel_setup(mp);
    mp->silence_left = 0;
    if (target >= old_end) {
        int64_t drop = target - old_end;
        while (drop > 0 && !mp->audio_eos) {
            int got = audio_decode(mp, NULL, drop < 4096 ? (int)drop : 4096);
            if (got <= 0)
                break;
            drop -= got;
        }
        mp->queued_end = target;
    } else {
        mp->queued_end = target;
        for (int k = 0; k < n; k++) {
            int i = idx[k];
            int64_t skip = target > start[k] ? target - start[k] : 0;
            ndspWaveBuf *w = &mp->wb[i];
            w->data_vaddr = mp->pcm + (size_t)i * AUDIO_BUF_FRAMES * 2 + (size_t)skip * 2;
            w->nsamples = (u32)(len[k] - skip);
            w->looping = false;
            mp->wb_start[i] = start[k] + skip;
            ndspChnWaveBufAdd(MOVIE_NDSP_CHANNEL, w);
            mp->queued_end = mp->wb_start[i] + (int64_t)w->nsamples;
            mp->wb_next = (i + 1) % AUDIO_BUFS;
        }
        if (mp->queued_end < old_end)
            mp->silence_left = old_end - mp->queued_end; /* not expected: keep the timeline with silence */
    }
    mp->done_end = target;
    mp->last_pos = target;
    mp->stall_since = svcGetSystemTick();
    mp->audio_stalled = 0;
    audio_refill(mp, AUDIO_START_BUFS);
    if (audio_pending(mp)) {
        mp->audio_clock = 1;
        plat_log("movie: %s: sound queued again from %.3f s", mp->name, t);
    }
}

/* ---- clock ----------------------------------------------------------------------------------------- */

static double tick_clock(const MoviePlayer *mp, uint64_t now)
{
    return mp->clock_base + secs(now, mp->tick_base);
}

static void clock_to_tick(MoviePlayer *mp, double t, uint64_t now)
{
    mp->audio_clock = 0;
    mp->clock_base = t;
    mp->tick_base = now;
}

double movie_player_clock(MoviePlayer *mp)
{
    if (!mp || !mp->started)
        return 0.0;
    uint64_t now = svcGetSystemTick();
    const uint64_t prev = mp->last_look;
    mp->last_look = now;
    if (mp->paused)
        return mp->paused_at;
    if (secs(now, prev) > GAP_SEC) {
        /* The game was away (HOME menu, a long load): the movie waits for it instead of skipping ahead, as the
         * sound clock does when the sound queue runs dry. The tick clock goes on from where it was then. */
        mp->st.gaps++;
        if (!mp->audio_clock) {
            double then = tick_clock(mp, prev);
            if (then < mp->clock_base)
                then = mp->clock_base;
            mp->clock_base = then + 1.0 / mp->fps;
            mp->tick_base = now;
        }
        mp->stall_since = now;
    }
    if (mp->audio_clock) {
        movie_player_pump(mp);
        if (!mp->audio_clock)
            return tick_clock(mp, now); /* the pump found the channel taken: the tick carries on */
        int64_t pos = audio_position(mp);
        double t = (double)pos / mp->audio_rate;
        if (pos != mp->last_pos || audio_pending(mp) == 0) {
            /* Moving, or nothing queued (between buffers, or the queue ran dry): not a stall. */
            mp->last_pos = pos;
            mp->stall_since = now;
        }
        if (mp->audio_eos && mp->silence_left == 0 && mp->done_end >= mp->queued_end) {
            /* The sound has ended: the system tick carries the clock on from here. */
            clock_to_tick(mp, t, now);
        } else if (secs(now, mp->stall_since) > AUDIO_STALL_SEC) {
            /* The DSP has not moved through the queued sound for half a second: the system tick carries the
             * clock on, and the next look re-queues the sound from there. */
            mp->st.stalls++;
            plat_log("movie: %s: the sound stalled at %.3f s; following the system tick", mp->name, t);
            clock_to_tick(mp, t, now);
            mp->audio_stalled = 1;
        }
        return t;
    }
    double t = tick_clock(mp, now);
    if (mp->audio_stalled && mp->audio_on) {
        audio_resync(mp, t);
        if (mp->audio_clock) {
            mp->tick_base = now; /* the tick clock is the fallback again from the same point */
            mp->clock_base = t;
        }
    }
    return t;
}

static void clock_restart(MoviePlayer *mp)
{
    mp->clock_base = 0.0;
    mp->tick_base = svcGetSystemTick();
    mp->last_look = mp->last_pump = mp->tick_base;
    mp->stall_since = mp->tick_base;
    mp->last_pos = 0;
    mp->audio_stalled = 0;
    mp->audio_clock = mp->audio_on;
}

int movie_player_start(MoviePlayer *mp)
{
    if (!mp)
        return 0;
    if (mp->started && mp->paused) {
        mp->paused = 0;
        mp->clock_base = mp->paused_at;
        mp->tick_base = svcGetSystemTick();
        mp->last_look = mp->last_pump = mp->stall_since = mp->tick_base;
        if (mp->audio_on)
            ndspChnSetPaused(MOVIE_NDSP_CHANNEL, false);
        movie_player_pump(mp);
        return 1;
    }
    if (mp->started)
        return 1;
    if (!audio_setup(mp) && mp->has_audio && !mp->audio_discard) {
        mp->audio_discard = 1; /* no sound: stop collecting Vorbis pages */
        ogg_stream_reset(&mp->vo);
    }
    mp->started = 1;
    mp->paused = 0;
    plat_perf_movie_active(1);
    clock_restart(mp);
    if (mp->audio_on)
        audio_refill(mp, AUDIO_START_BUFS); /* it starts playing at once; the rest of the queue follows */
    clock_restart(mp);
    return 1;
}

void movie_player_pause(MoviePlayer *mp)
{
    if (!mp || !mp->started || mp->paused)
        return;
    mp->paused_at = movie_player_clock(mp);
    mp->paused = 1;
    if (mp->audio_on)
        ndspChnSetPaused(MOVIE_NDSP_CHANNEL, true);
}

int movie_player_rewind(MoviePlayer *mp)
{
    if (!mp)
        return 0;
    if (!mp->f) { /* a blank movie: only the clock and the frame index go back */
        mp->frame = -1;
        mp->end = mp->last_held = 0;
        mp->sync_at = -1.0;
        mp->paused = 0;
        if (mp->started)
            clock_restart(mp);
        return 1;
    }
    if (fseek(mp->f, 0, SEEK_SET) != 0)
        return 0;
    if (mp->rewinds++ < 4)
        plat_log("movie: %s: looping from frame %d back to 0 at %.3f s", mp->name, mp->frame, movie_player_clock(mp));
    ogg_sync_reset(&mp->oy);
    ogg_stream_reset(&mp->to);
    if (mp->has_audio)
        ogg_stream_reset(&mp->vo);
    mp->eof = 0;
    mp->frame = mp->last_coded = -1;
    mp->video_done = mp->end = mp->last_held = 0;
    mp->sync_at = -1.0;
    /* Skip the header packets: the first data packet is a key frame, so the decoder's state carries over. */
    ogg_packet op;
    for (;;) {
        int r = ogg_stream_packetpeek(&mp->to, &op);
        if (r > 0 && th_packet_isheader(&op)) {
            ogg_stream_packetout(&mp->to, NULL);
            continue;
        }
        if (r > 0)
            break;
        if (r < 0) {
            ogg_stream_packetout(&mp->to, NULL);
            continue;
        }
        if (!demux(mp))
            return 0;
    }
    if (mp->has_audio && !mp->audio_discard) {
        for (;;) {
            int r = ogg_stream_packetpeek(&mp->vo, &op);
            if (r > 0 && op.bytes > 0 && (op.packet[0] & 1)) { /* Vorbis header packets have odd types */
                ogg_stream_packetout(&mp->vo, NULL);
                continue;
            }
            if (r > 0)
                break;
            if (r < 0) {
                ogg_stream_packetout(&mp->vo, NULL);
                continue;
            }
            if (!demux(mp))
                break;
        }
        vorbis_synthesis_restart(&mp->vd);
        mp->audio_eos = 0;
    }
    if (mp->audio_on) {
        audio_channel_setup(mp);
        mp->queued_end = mp->done_end = 0;
        mp->silence_left = 0;
    }
    mp->paused = 0;
    if (mp->started) {
        clock_restart(mp);
        if (mp->audio_on)
            audio_refill(mp, AUDIO_START_BUFS);
        clock_restart(mp);
    }
    return 1;
}

/* ---- video ----------------------------------------------------------------------------------------- */

/* The next video packet and its frame index, without taking it; 0 when the stream has no more. */
static int video_peek(MoviePlayer *mp, ogg_packet *op, int *frame)
{
    for (;;) {
        int r = ogg_stream_packetpeek(&mp->to, op);
        if (r > 0) {
            *frame = op->granulepos >= 0 ? (int)th_granule_frame(mp->td, op->granulepos) : mp->last_coded + 1;
            if (*frame <= mp->last_coded)
                *frame = mp->last_coded + 1;
            return 1;
        }
        if (r < 0) {
            ogg_stream_packetout(&mp->to, NULL); /* a hole in the data: skip it */
            continue;
        }
        if (!demux(mp)) {
            mp->video_done = 1;
            return 0;
        }
    }
}

/* Decodes every packet up to frame `target`. */
static void video_decode_to(MoviePlayer *mp, int target)
{
    ogg_packet op;
    int f;
    while (video_peek(mp, &op, &f) && f <= target) {
        ogg_stream_packetout(&mp->to, &op);
        mp->last_coded = f;
        uint64_t t0 = svcGetSystemTick();
        int r = th_decode_packetin(mp->td, &op, NULL);
        uint32_t dt = (uint32_t)(svcGetSystemTick() - t0);
        if (r == 0) {
            mp->have_picture = 1;
            mp->picture_changed = 1;
            mp->st.video_ticks += dt;
            plat_perf_credit(PLAT_PERF_MOVIE, dt);
            mp->st.video_frames++;
            if (dt > mp->st.video_ticks_max)
                mp->st.video_ticks_max = dt;
            if (f < target)
                mp->st.skipped_frames++;
        }
    }
}

/* Waits (sleeping 2 ms at a time and feeding the sound) until movie time `when`; gives up a quarter of a second
 * after it should have come, so a clock that stops cannot hold the game. */
static void sleep_until(MoviePlayer *mp, double when)
{
    uint64_t t0 = svcGetSystemTick();
    double t = movie_player_clock(mp);
    if (mp->paused || t >= when)
        return;
    uint64_t limit = t0 + (uint64_t)((when - t + 0.25) * TICKS_PER_SEC);
    while (t < when && svcGetSystemTick() < limit) {
        double left = when - t;
        s64 ns = left > 0.004 ? 2000000 : (s64)(left * 1e9);
        if (ns > 0)
            svcSleepThread(ns);
        t = movie_player_clock(mp);
    }
    mp->st.wait_ticks += svcGetSystemTick() - t0;
    plat_perf_credit(PLAT_PERF_WAIT, (uint32_t)(svcGetSystemTick() - t0));
}

int movie_player_advance(MoviePlayer *mp, int wait)
{
    if (!mp || !mp->started)
        return 0;
    mp->sync_at = -1.0;
    if (mp->end)
        return 0;
    uint64_t t_enter = svcGetSystemTick();
    if (!mp->st.advances++)
        mp->st.first_advance = t_enter;
    mp->st.last_advance = t_enter;
    if ((mp->st.advances & 15) == 1) {
        uint32_t h = heap_in_use();
        if (h > mp->st.heap_peak)
            mp->st.heap_peak = h;
    }
    movie_player_pump(mp);
#ifdef FMV_TEST_FAULTS
    {
        /* Debug builds: inject the faults the clock must survive. At 3 s another user resets the sound channel
         * (as a sound effect taking voice MOVIE_NDSP_CHANNEL would); at 6 s the game thread stalls for 2 s, longer
         * than the sound queue. */
        double tf = movie_player_clock(mp);
        if (tf >= 3.0 && !(mp->test_faults & 1) && mp->audio_on) {
            mp->test_faults |= 1;
            plat_log("movie: %s: FMV_TEST_FAULTS: resetting NDSP channel %d at %.3f s", mp->name, MOVIE_NDSP_CHANNEL, tf);
            ndspChnWaveBufClear(MOVIE_NDSP_CHANNEL);
            ndspChnReset(MOVIE_NDSP_CHANNEL);
        }
        if (tf >= 6.0 && !(mp->test_faults & 2)) {
            mp->test_faults |= 2;
            plat_log("movie: %s: FMV_TEST_FAULTS: stalling the game thread for 2 s at %.3f s (frame %d)", mp->name, tf,
                     mp->frame);
            svcSleepThread(2000000000LL);
        }
    }
#endif
    const int cur = mp->frame; /* the frame the caller drew before this call */
    const double t = movie_player_clock(mp);
    if (t >= mp->next_report) {
        if (mp->next_report > 0.0) {
            char when[24];
            snprintf(when, sizeof when, "at %.0f s", mp->next_report);
            log_stats(mp, when);
        }
        mp->next_report += 30.0;
    }
    const int due = (int)(t * mp->fps + 1e-6); /* the frame due now */
    int target = wait ? (due > cur + 1 ? due : cur + 1) : due;
    if (!wait && target <= cur)
        return 1; /* nothing new is due yet */
    if (wait && due > cur + 1)
        mp->st.late_frames++;
    const int count = movie_player_frame_count(mp);
    if (count > 0 && target >= count) {
        if (cur >= count - 1) {
            /* The last frame is current. The synchronous update first lets the caller present it on time, then
             * gives it its full period before reporting the end; the asynchronous one reports the end once that
             * period is over. */
            if (wait && !mp->last_held) {
                mp->last_held = 1;
                mp->sync_at = cur / mp->fps;
                return 1;
            }
            if (wait)
                sleep_until(mp, count / mp->fps);
            else if (t < count / mp->fps)
                return 1;
            video_decode_to(mp, count - 1); /* what is left, unseen */
            mp->end = 1;
            return 0;
        }
        target = count - 1;
    }
    video_decode_to(mp, target);
    if (mp->nframes <= 0 && mp->video_done && target > mp->last_coded) {
        /* No frame count in the file: the last coded frame ends the movie. */
        if (cur >= mp->last_coded) {
            mp->end = 1;
            return 0;
        }
        target = mp->last_coded;
    }
    mp->frame = target;
    if (wait && cur >= 0)
        mp->sync_at = cur / mp->fps;
    return 1;
}

void movie_player_sync(MoviePlayer *mp)
{
    if (!mp || mp->sync_at < 0.0)
        return;
    double when = mp->sync_at;
    mp->sync_at = -1.0;
    sleep_until(mp, when);
}

/* ---- colour conversion ------------------------------------------------------------------------------- */

/* BT.601, video range (what FFmpeg writes for Theora): 8.8 fixed point contributions and RGB565 lookup tables
 * that clamp, indexed with an offset so that out-of-range sums land on 0 or the maximum. */
#define CLAMP_OFF 320
static int16_t t_y[256], t_rv[256], t_gu[256], t_gv[256], t_bu[256];
static uint16_t t_r[1024], t_g[1024], t_b[1024];
static int g_tables_ready;

static void init_tables(void)
{
    for (int i = 0; i < 256; i++) {
        t_y[i] = (int16_t)(((i - 16) * 298 + 128) >> 8);  /* 1.164 */
        t_rv[i] = (int16_t)(((i - 128) * 409 + 128) >> 8); /* 1.596 */
        t_gu[i] = (int16_t)(((i - 128) * 100 + 128) >> 8); /* 0.391 */
        t_gv[i] = (int16_t)(((i - 128) * 208 + 128) >> 8); /* 0.813 */
        t_bu[i] = (int16_t)(((i - 128) * 516 + 128) >> 8); /* 2.018 */
    }
    for (int i = 0; i < 1024; i++) {
        int v = i - CLAMP_OFF;
        v = v < 0 ? 0 : v > 255 ? 255 : v;
        t_r[i] = (uint16_t)((v >> 3) << 11);
        t_g[i] = (uint16_t)((v >> 2) << 5);
        t_b[i] = (uint16_t)(v >> 3);
    }
    g_tables_ready = 1;
}

static inline uint16_t px565(int y, int rv, int g, int bu)
{
    return (uint16_t)(t_r[y + rv + CLAMP_OFF] | t_g[y - g + CLAMP_OFF] | t_b[y + bu + CLAMP_OFF]);
}

void movie_player_copy_rgb565(MoviePlayer *mp, void *dst, int pitch_bytes, int w, int h)
{
    if (!mp || !dst)
        return;
    if (!mp->have_picture) {
        if (mp->picture_changed) { /* a blank movie: black */
            for (int y = 0; y < h; y++)
                memset((uint8_t *)dst + (size_t)y * pitch_bytes, 0, (size_t)w * 2);
            mp->picture_changed = 0;
        }
        return;
    }
    th_ycbcr_buffer yuv;
    if (th_decode_ycbcr_out(mp->td, yuv) != 0)
        return;
    if (!g_tables_ready)
        init_tables();
    uint64_t t0 = svcGetSystemTick();
    if (w > mp->width)
        w = mp->width;
    if (h > mp->height)
        h = mp->height;
    const int px = (int)mp->ti.pic_x & ~1, py = (int)mp->ti.pic_y & ~1;
    for (int y = 0; y + 1 < h; y += 2) {
        const uint8_t *y0 = yuv[0].data + (ptrdiff_t)(py + y) * yuv[0].stride + px;
        const uint8_t *y1 = y0 + yuv[0].stride;
        const uint8_t *u = yuv[1].data + (ptrdiff_t)((py + y) >> 1) * yuv[1].stride + (px >> 1);
        const uint8_t *v = yuv[2].data + (ptrdiff_t)((py + y) >> 1) * yuv[2].stride + (px >> 1);
        uint16_t *o0 = (uint16_t *)((uint8_t *)dst + (size_t)y * pitch_bytes);
        uint16_t *o1 = (uint16_t *)((uint8_t *)o0 + pitch_bytes);
        for (int x = 0; x + 1 < w; x += 2) {
            int cu = u[x >> 1], cv = v[x >> 1];
            int rv = t_rv[cv], g = t_gu[cu] + t_gv[cv], bu = t_bu[cu];
            o0[x] = px565(t_y[y0[x]], rv, g, bu);
            o0[x + 1] = px565(t_y[y0[x + 1]], rv, g, bu);
            o1[x] = px565(t_y[y1[x]], rv, g, bu);
            o1[x + 1] = px565(t_y[y1[x + 1]], rv, g, bu);
        }
    }
    mp->picture_changed = 0;
    uint32_t dt = (uint32_t)(svcGetSystemTick() - t0);
    mp->st.convert_ticks += dt;
    plat_perf_credit(PLAT_PERF_MOVIE, dt);
    if (dt > mp->st.convert_ticks_max)
        mp->st.convert_ticks_max = dt;
    mp->st.converted_frames++;
#ifdef FMV_DUMP_FRAMES
    {
        static char dumped_name[64];
        static int dumped;
        if (strcmp(dumped_name, mp->name) != 0) {
            snprintf(dumped_name, sizeof dumped_name, "%s", mp->name);
            dumped = 0;
        }
        if (dumped < 16 && mp->frame % (FMV_DUMP_FRAMES) == 0) {
            char path[200];
            snprintf(path, sizeof path, "%stexdump", plat_root_dir());
            mkdir(path, 0777);
            snprintf(path, sizeof path, "%stexdump/movie_%s_%04d_%dx%d.rgb565", plat_root_dir(), mp->name, mp->frame, w,
                     h);
            FILE *f = fopen(path, "wb");
            if (f) {
                for (int y = 0; y < h; y++)
                    fwrite((const uint8_t *)dst + (size_t)y * pitch_bytes, 2, (size_t)w, f);
                fclose(f);
            }
            dumped++;
        }
    }
#endif
}
