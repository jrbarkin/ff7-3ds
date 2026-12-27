/* Native movie player under the decomp's lib/movie (game/src/lib/src/movie/movie.cpp). Owned by the fmv area.
 *
 * Plays the 3DS movie files tools/movie_convert.py makes from the Steam Edition movies: Theora video
 * (320x224, the source's frame rate) with Vorbis audio in Ogg, `sdmc:/3ds/ff7-3ds/data/movies_3ds/<name>.ogv`.
 * See docs/movies.md.
 *
 * The player replaces only what DirectShow did for movie.cpp: it decodes frames into the movie surface's
 * pixels (RGB565), keeps the movie clock and plays the sound. movie.cpp keeps the decomp's surfaces,
 * textures, quads and playback flags.
 *
 * Movie clock: the sound's play position while the movie's sound plays (as DirectShow's audio renderer
 * clocked the 1998 graph). If the sound queue runs dry because the game did not call in time, the clock
 * waits for the sound, so picture and sound stay together. The system tick takes over when the movie has
 * no sound, after its sound has ended, and while the DSP stops taking the queued sound; in the last case
 * the sound is put back in step with the tick clock (re-queued from the clock's position) and the clock
 * follows it again. Frame n is due at n / fps seconds of movie time.
 *
 * Single-threaded: every call comes from the game thread, which also keeps the sound queue filled
 * (movie_player_pump, called by the other functions and while waiting for a frame). */
#ifndef FF7_3DS_MOVIE_PLAYER_H
#define FF7_3DS_MOVIE_PLAYER_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* The NDSP channel movie sound plays on. Voice 23 is the music's (SND_MUSIC_CHANNEL, sound area) and the
 * sound effects take the lowest free of the others, so 22 is the last one they reach. The sound area is
 * asked to withhold it from the effect voices (docs/movies.md, "Requests"). */
#define MOVIE_NDSP_CHANNEL 22

typedef struct MoviePlayer MoviePlayer;

/* Opens the converted movie for a path as the game spells it ("<MoviePath>eidoslogo.avi"): the base
 * name with .ogv in data/movies_3ds/, matched without regard to case. NULL when there is none or it
 * cannot be read (logged). */
MoviePlayer *movie_player_open(const char *game_path);
/* A movie with no converted file whose length the game knows: no picture (the movie surface stays as created)
 * and no sound, but the clock, the frame index, the pacing and the end run as for the real movie, so code that
 * waits for movie frames (field scripts, the field's camera) carries on. PORT-STUB(fmv). */
MoviePlayer *movie_player_open_blank(const char *game_path, int frames, double fps);
void movie_player_close(MoviePlayer *mp);
/* Nonzero while a movie file is open. */
int movie_player_playing(void);

int movie_player_width(const MoviePlayer *mp);
int movie_player_height(const MoviePlayer *mp);
/* Frames in the movie (FF7_FRAMES of the Theora comment header, else the coded frames seen so far). */
int movie_player_frame_count(const MoviePlayer *mp);
double movie_player_fps(const MoviePlayer *mp);

/* Starts the clock and the sound at movie time 0, or resumes them after movie_player_pause. No frame
 * is current until the first movie_player_advance. Returns 0 on failure. */
int movie_player_start(MoviePlayer *mp);
/* Pauses the clock and the sound (Movie_Stop). */
void movie_player_pause(MoviePlayer *mp);
/* Back to the start: no frame current, the clock and the sound at 0 (a looping movie's seek to 0). */
int movie_player_rewind(MoviePlayer *mp);

/* Makes the next frame current: decodes it now, so the caller can convert it while the frame that is on
 * screen still has time left.
 *   wait != 0: the synchronous sample update. The next frame (or, for a late caller, the frame due now;
 *              the ones between are decoded but not shown) becomes current, and movie_player_sync then
 *              waits until the frame the caller drew before this call is due, so the picture the game
 *              presents next is on time against the sound.
 *   wait == 0: makes the due frame current if it is later than the current one, never waits.
 * Returns 1 while the movie lasts, 0 once its end is due (the last frame has had its time; with wait,
 * this call waits for that). */
int movie_player_advance(MoviePlayer *mp, int wait);
/* After movie_player_advance(mp, 1): waits (keeping the sound fed) until the frame that was current
 * before it is due. Does nothing otherwise. */
void movie_player_sync(MoviePlayer *mp);
/* The current frame's index (0-based), -1 before the first. */
int movie_player_frame(const MoviePlayer *mp);
/* Nonzero when the picture changed since the last movie_player_copy_rgb565 (an unchanged frame is coded
 * as an empty packet and leaves the picture as it was). */
int movie_player_picture_changed(const MoviePlayer *mp);
/* Writes the current picture as RGB565 (r 0xF800, g 0x07E0, b 0x001F), at most w x h pixels. */
void movie_player_copy_rgb565(MoviePlayer *mp, void *dst, int pitch_bytes, int w, int h);

/* Keeps the sound queue filled. Cheap when nothing is needed. */
void movie_player_pump(MoviePlayer *mp);
/* The movie clock in seconds. */
double movie_player_clock(MoviePlayer *mp);

/* Timing and memory for docs/movies.md, logged when a movie closes: CPU ticks (SYSCLOCK_ARM11) spent in
 * Theora decoding, in the RGB565 conversion and in Vorbis decoding, and how many frames each covers. */
typedef struct MoviePlayerStats {
    uint64_t video_ticks, convert_ticks, audio_ticks, upload_us, wait_ticks;
    uint64_t first_advance, last_advance; /* system ticks of the first and the last movie_player_advance */
    uint32_t video_frames, converted_frames, audio_samples, skipped_frames, late_frames, uploads, advances;
    uint32_t video_ticks_max, convert_ticks_max, upload_us_max;
    uint32_t underruns, stalls, takeovers, resyncs, gaps; /* sound queue ran dry; DSP stopped; channel reset by
                                                            * another user; sound re-queued; game away */
    uint32_t heap_before, heap_open, heap_peak; /* malloc heap in use (bytes, the whole game) before and after the
                                                 * open, and its peak while playing */
} MoviePlayerStats;
void movie_player_stats(const MoviePlayer *mp, MoviePlayerStats *out);
/* movie.cpp reports the microseconds it spent copying a new picture into the textures and loading them. */
void movie_player_note_upload(MoviePlayer *mp, uint32_t us);

/* Debug builds (make EXTRA_DEFS=...; touch port/3ds/movie_player.c and game/src/lib/src/movie/movie.cpp):
 *   -DFMV_DUMP_FRAMES=<n>       every n-th converted frame (up to 16 per movie) as raw little-endian RGB565 to
 *                               sdmc:/3ds/ff7-3ds/texdump/movie_<name>_<frame>_<w>x<h>.rgb565, which
 *                               tools/azahar_boot.sh collects and `tools/movie_convert.py --check-dumps` checks.
 *   -DFMV_FORCE_MOVIE='"name"'  the first movie the game opens plays <name>.ogv instead (timing a busy clip
 *                               in the credits' first slot).
 *   -DFMV_FORCE_LOOP            the first movie the game opens loops (movie.cpp).
 *   -DFMV_MOVIE_DIR='"dir"'     the converted movies are looked for in data/<dir>/ (a missing folder plays the
 *                               "nothing converted yet" case).
 *   -DFMV_TEST_FAULTS           each movie resets its own sound channel at 3 s (another user taking it) and stalls
 *                               the game thread for 2 s at 6 s (longer than the sound queue), to exercise the clock's
 *                               stall recovery and the dry-queue wait. */

#ifdef __cplusplus
}
#endif

#endif
