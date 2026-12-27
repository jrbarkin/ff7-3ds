# Movies (FMV) on the 3DS

The 1998 PC game played its `.avi` movies through DirectShow into DirectDraw surfaces. The 3DS build plays
converted copies of the Steam Edition movies: **Theora video at 320x224 with the source's own Vorbis sound, in
Ogg** (`.ogv`), decoded in software on the game thread by a native player under the decomp's own
`lib/movie` code. This page records the investigation, the decision, the measured costs, the converter, the
player and what is still open.

## What the game needs from a movie player

`game/src/lib/src/movie/movie.cpp` (see its [README](../game/src/lib/src/movie/README.md)) and its callers:

- **Open** (`Movie_Open(path, loop, dd, dd2)`): the credits (`eidoslogo.avi`, `sqlogo.avi`, `explode.avi`,
  `ending3.avi`), the main dispatcher (`ending2.avi`) and field (`Movie_LoadCameraData`, ids from the
  per-disc name tables in `ff7/src/movie/sm_movie.cpp`, with a `.cam` file from `cd/moviecam.lgp`). A failed
  open ends a field movie at once.
- **Run, blit, update**: `Movie_Run` starts the stream and fetches the first frame. Every frame the caller
  calls `MovieBltFrameToBackBuffer`, which draws the frame in the stream sample and then asks for the next
  with a *synchronous* `IStreamSample::Update(0)`: in a running graph that returns when the next frame is
  due, so the game loop runs at the movie's frame rate while a movie plays (the frame-dropping mode,
  `Update(3)`, is used only below 15 fps for 24 named movies).
- **Frame index**: `Movie_GetCurrentFrame` (IMediaSeeking in frames). Field reads the 40-byte camera record
  `frame * 40` of the `.cam` data (`Movie_FetchCameraRecord`) and scripts read the frame number
  (`currentMovieFrame`); the credits fade the logo in as `frame * 8.5`. The field's update fetches the camera
  record and the frame number, then its render blits the movie surface and draws the 3D models over it, so
  the frame number must be the frame in the movie surface (the one the next blit draws), and must count
  source frames exactly. Some code tests one frame exactly: on map 0x74 (the opening's station) the field
  starts the music "OB" when `currentMovieFrame == 1760`.
- **End, loop, stop**: at end of stream a looping movie (`loopFlag`, five field movies) seeks to 0, any other
  sets `g_Movie_isStopRequested`; the callers then `Movie_Stop` or `Movie_ReleaseGraph`.
- **Drawing**: with Direct3D (the 3DS build's driver) the frame is copied from the movie surface into two
  system-memory textures (256x256 and 64x256, RGB565), `Load`ed into their video-memory textures and drawn as
  two pre-transformed quads (`g_Movie_quad_Mode2_224_*`: 640x448 of the 640x480 screen, which the 3DS shows
  as 320x224 at the top of the 320x240 game area). Field draws its 3D models after the blit, over the movie.

## The source movies

Steam Edition, `ff7/workingdir/data/movies/*.avi` (104 files) and `data/lang-en/movies/*.avi` (`ending2`,
`jenova_e`): 106 files, 868,616,877 bytes, 3,525 s. Despite the extension they are Matroska:

| video | files |
| --- | --- |
| VP8 1280x896, 15 fps | 103 |
| VP8 1280x960, 30 fps (`eidoslogo`) | 1 |
| VP8 1280x720, 30 fps (`credits1280`, a Steam extra the game never opens) | 1 |
| VP8 1920x1080, 30 fps (`credits`, likewise) | 1 |

Sound: Vorbis 22,050 Hz stereo (67 files, about 165 kbps), Vorbis 44,100 Hz stereo (`ending2`, `credits*`,
105 kbps), none (36 files). `sqlogo.avi`, which the opening credits ask for second, is not in the Steam
Edition. Decoding VP8 at 1280x896 in real time is out of reach for the 3DS's ARM11.

The PS1 and 1998 PC movies were 320x224; 1280x896 is the same 10:7 shape, and the movie quads above show
exactly 320x224 on the 3DS top screen. So every candidate below was tried at 320x224, at the source's frame
rate.

## Options compared

Reference clip: 40 s of `opening.avi` from 70 s (the Midgar fly-over, the busiest part), scaled to 320x224
with FFmpeg's area filter. Quality against that reference; host decode time with FFmpeg's C decoders only
(`-cpuflags 0 -threads 1`, 20 loops), which is a relative measure, not an ARM11 estimate.

| codec and setting | kbps | SSIM | PSNR (dB) | host C decode, ms/frame |
| --- | ---: | ---: | ---: | ---: |
| Theora q8, one pass (chosen) | 598 | 0.9799 | 41.14 | 0.24 |
| Theora q9 | 728 | 0.9850 | 42.36 | 0.25 |
| Theora 600k, two passes | 602 | 0.9802 | 41.22 | 0.22 |
| Theora q6 | 330 | 0.9643 | 38.37 | 0.17 |
| MPEG-1 600k (encoded at 30 fps with doubled frames; 15 fps is not an MPEG-1 rate) | 594 | 0.9852 | 42.55 | 0.21 |
| MPEG-1 1000k | 854 | 0.9913 | 45.68 | 0.24 |
| H.264 constrained baseline, OpenH264 400k | 386 | 0.9805 | 41.31 | 0.19 |
| MJPEG q5 | 1046 | 0.9848 | 42.36 | 0.21 |

**(a) H.264 on the New 3DS hardware decoder (MVDSTD) with Y2R.** libctru's `mvd.h` drives the New-3DS-only
`mvd:STD` service: `mvdstdInit(MVDMODE_VIDEOPROCESSING, MVD_INPUT_H264, MVD_OUTPUT_RGB565 | BGR565 | YUYV422,
work buffer, …)`, one Annex B NAL unit at a time from linear memory with a 3-byte start code
(`mvdstdProcessVideoFrame`; parameter sets answer `MVD_STATUS_PARAMSET`), then `mvdstdRenderVideoFrame` into
a linear output buffer, so it can write RGB565 without Y2R. Its limits are documented only by 3dbrew and the
browser's use of it (work buffer sized by level and resolution, `mvdstdCalculateBufferSize`); nothing on the
Old 3DS. **Azahar 2127.1 does not emulate it usably**: measured with a probe build (an `FMV_MVD_PROBE` switch, since
removed and not in this repository's history), Azahar answers `srv:GetServiceHandle("mvd:STD")` with `0xD0406401`
(its MVD module registers `mvd:std`), and with libctru's default blocking lookup `mvdstdInit` never returns. A
software decoder would be needed anyway, for Azahar and the Old 3DS, so H.264 would mean two decoders, and
OpenH264's baseline encodes were not better than Theora at this size. Kept as a possible New 3DS fast path, not
taken.

**(b) MPEG-1 with pl_mpeg.** The cheapest decoder (no loop filter, simple prediction) and, with FFmpeg's
encoder, the best quality per bit here. Against it: 15 fps is not an MPEG-1 frame rate (encode 30 fps with
doubled frames, or patch the vendored rate table for Xing's code 9), MP2 at 22,050 Hz needs MPEG-2 LSF
(else resample), the sound would be a second lossy generation, and it adds a vendored decoder. Not measured
on the 3DS.

**(c) Theora with the portlibs (chosen).** `libtheoradec` 1.2.0alpha1, `libvorbisidec` (Tremor) and `libogg`
are already in the pinned devkitPro toolchain (Tremor and libogg are already linked for the music). Any
frame rate (15 and 30), the source's Vorbis packets copied unchanged into the same Ogg file, exact frame
numbers from the granule positions. About 1.4 dB below MPEG-1 at 600 kbps on the busy clip; SSIM 0.98 at
320x224 from a 4x downscale looks clean on the 3DS screen, and q9 closes the gap for 22% more size if
wanted. The portlib is plain C (no ARM assembly).

**(d) MJPEG with libjpeg-turbo.** Intra-only, trivially frame-accurate, but 1.75x the size of the others for
the same quality, and no SIMD on ARMv6K. Not taken.

The ff9-3ds project plays the original PS1 STR/MDEC streams in software at 320x224
on the 3DS (a worker on the game's core, paced by citro3d's VBlank counter), and transcodes them for the
DS (FastVideoDS). It confirms that software decoding of 320x224 MPEG-class video fits the ARM11; its streams
are not FF7's, so nothing is shared.

## Measured in Azahar

Azahar 2127.1 in New 3DS mode, release builds, before the direct RGB565 upload (below). Times are `svcGetSystemTick` differences around each step,
logged by the player at close and every 30 s of movie time (`ff7.log`):

| step, per frame (emulated ms) | `eidoslogo` 30 fps, mostly still | `opening` 15 fps, in the field | `ending2` 15 fps, busy, 44.1 kHz sound (first 90 s) |
| --- | ---: | ---: | ---: |
| Theora decode (`th_decode_packetin`), average / worst | 3.90 / 12.30 | 5.95 / 21.46 | 6.64 / 19.89 |
| YUV 4:2:0 to RGB565 (`movie_player_copy_rgb565`) | 6.10 | 6.12 | 6.10 |
| copy into the two textures and `Load` (the gfx driver's `NSurface::convert` and swizzle) | 43.67 | 43.80 | 43.67 |
| Vorbis decode, per 1,000 samples (per frame's worth of sound) | 3.10 (2.3) | 3.47 (5.1) | 2.20 (6.5) |
| sum per shown frame | 56.0 | 61.0 | 62.9 |
| the movie's frame period | 33.3 | 66.7 | 66.7 |
| game updates, ms apart | 58.85 | 74.27 | 72.35 |
| frames shown of those due | 153 of 334 | 1,607 of 1,792 | 1,227 of 1,349 |

`opening` is the first field's movie after New Game, with the field running and drawing over its last frames
(the field's own drawing included). `ending2` played in the credits' first slot (`-DFMV_FORCE_MOVIE='"ending2"'`).
In all three the sound clock held: the frame shown matched the sound position (`ending2` frame 1,349 at
90.0 s of sound; `opening` all 2,632,946 samples played and its last frame reached at 119.5 s, its full
length) and the sound queue never ran dry.

**The texture upload was the bottleneck**: 43.7 ms of a 66.7 ms frame, fixed per frame whatever the movie,
while everything the player itself does sums to 12 to 19 ms. The game missed about one 15 fps frame in ten on
the busy movies (and half the frames of the 30 fps logo); the clock kept the picture with the sound by showing
the frame that was due.

### The direct RGB565 upload (2026-12-11)

The movie's two textures are loaded every frame from the game's system-memory surfaces (256x256 and 64x256,
16-bit RGB565 masks, no colour key) into RGB565 textures. `NSurface::convert` used to expand every pixel to ARGB
in a 320 KiB scratch buffer and `gfxn_tex_set_pixels` packed it back while moving it into the PICA's 8x8
Morton-tiled order. For exactly that case (16-bit source with masks `F800/07E0/001F`, no alpha, no colour key,
RGB565 texture) the texels are the source's own values, so `convert` now calls `gfxn_tex_set_rgb565`, which
tiles them straight from the source rows (`port/3ds/tex_tile.h`: each 2x2 block is two words, one from each
row). Every other case keeps the ARGB path. Any other 16-bit RGB565 surface the game loads or draws unkeyed
takes the same path.

It writes the same bytes as the old path, checked two ways: `tools/tex_tile_test.c` (in `tools/ci_selftests.py`)
compares the two on random pixels at the movie's sizes, padded sizes and an unaligned source, and fails when
either branch's tile order is broken. An `EXTRA_DEFS=-DUPLOAD_VERIFY` build also runs the old path on every
direct upload and counts differing texels. Over `first_battle` (`eidoslogo` and the whole of `opening`) the log's
last count was 2,900 uploads (118.8 million texels) with 0 differing, and no later upload differed (the first
upload that differs is always logged).

`first_battle` in Azahar, release builds, the build before the change against the direct upload:

| | before | after |
| --- | ---: | ---: |
| `opening` texture upload, ms/frame (average / max) | 43.81 / 58.14 | 2.12 / 13.47 |
| `eidoslogo` texture upload, ms/frame | 43.68 | 2.10 |
| `opening` frames skipped / late | 141 / 18 | 0 / 0 |
| `opening` updates, ms apart (frame period 66.7) | 72.40 | 66.60 |
| `eidoslogo` frames skipped / late, until START at about 5 s | 95 / 92 | 1 / 1 |
| perf CSV, movie context: fps / p95 ms | 13.8 / 102.4 | 15.5 / 78.7 |
| perf CSV, movie context: ms per frame | game 38.9, tex 12.6, movie 12.5 | wait 46.8, movie 11.7, game 3.9, tex 1.7 |
| `PERF_DETAIL` build (`media_capture`), movie context: frame / d3d / tex / wait, ms | 72.7 / 30.8 / 12.6 / 7.7 | 64.6 / 0.5 / 1.7 / 46.3 |

The player's own work plus the upload is now about 19 ms of a 15 fps frame (`opening`: Theora 5.9, RGB565 6.1,
upload 2.1, Vorbis about 5), so both 15 and 30 fps movies fit Azahar's numbers, and the movie frames' wait for
their time went from 0 to 40.8 ms of each `opening` update.

**What the emulated ticks mean.** Azahar advances the 268 MHz tick from the count of emulated instructions
(about one tick each), with no model of the ARM11's pipeline stalls, caches or memory, and it does not apply
the New 3DS clock (it logs `ConfigureNew3DSCPU` as unimplemented). So 1 emulated ms is roughly 268,000
instructions. On hardware the same
code needs those instructions at some cycles per instruction (CPI): for decoder loops on the ARM11 a CPI of
1.3 to 2 is a reasonable range (cache misses on the reference frames, no SIMD). Estimates, not measurements:

| | per emulated ms | player's own work (19 ms) | old texture upload (43.7 ms) | direct upload (2.1 ms) |
| --- | --- | ---: | ---: | ---: |
| New 3DS, 804 MHz, L2 cache | 0.44 to 0.67 ms | 8 to 13 ms | 19 to 29 ms | 0.9 to 1.4 ms |
| Old 3DS, 268 MHz, no L2 | 1.3 to 2.0 ms | 25 to 38 ms | 57 to 87 ms | 2.7 to 4.2 ms |

The New 3DS session of 2026-12-06 (see [backlog](backlog.md)) logged about 5 ms for the old upload, far below
this estimate. The Old 3DS has not been measured, and neither console has run the direct upload.

## The converter: `tools/movie_convert.py`

```sh
tools/movie_convert.py                       # every movie -> ~/.local/share/ff7-3ds/sd-data/movies_3ds/
tools/movie_convert.py --only eidoslogo opening
tools/movie_convert.py --list                # sources and recipes, writes nothing
tools/movie_convert.py --quality 9 --jobs 8 --out /some/folder
tools/movie_convert.py --verify --jobs 8     # decode outputs and sources, check the frames line up
tools/movie_convert.py --check-dumps RUNDIR/texdump   # FMV_DUMP_FRAMES pictures against the sources
```

- Sources: `<steam>/data/movies` then `<steam>/data/lang-<lang>/movies` (`--lang en`; a language folder wins
  on a name clash; `--src` for other folders). Steam files are only read. The output folder may not be
  inside a source folder, nor inside a git work tree: the converted movies derive from the game's own and
  stay out of every repository and release.
- Output: `<base>.ogv` with the source's base name and case (`Explode.ogv`; the player matches names without
  regard to case), plus `movies_3ds.json` (source, size, mtime, recipe, output size and SHA-256, frame
  counts per movie). `sd-data` is the emulator's `sdmc:/3ds/ff7-3ds/data/`, so on a console copy the folder
  to `sdmc:/3ds/ff7-3ds/data/movies_3ds/`.
- Video: 320x224, `yuv420p`, video range, area scaling. 10:7 sources are scaled; sources within 10% of 10:7
  are cropped (`eidoslogo` 4:3 loses 32 of 960 rows top and bottom); others are padded (`credits` 16:9 gets
  22-line bars). One output frame per source frame (`-fps_mode passthrough`), libtheora `-q:v 8`, a key frame
  at least every 150 frames.
- Sound: Vorbis copied; another codec would be encoded to Vorbis q3.
- Frame numbering: libtheora codes an unchanged frame as an empty packet and FFmpeg drops it, so the coded
  frames have gaps (eidoslogo: 282 coded of 334). The muxer writes one packet per Ogg page
  (`-page_duration 1`) so every packet carries its own granule position, and the source frame count goes
  into the Theora comment header as `FF7_FRAMES` (35 movies end on unchanged frames that leave no packet at
  all).
- Checks on every conversion: the source is constant frame rate (packet `i` at `i / fps`); every Theora page
  of the output ends exactly one packet; the coded frame numbers start at 0, rise strictly and stay below the
  source's count. A failed check fails the movie.
- `--verify` decodes each output in packet order, numbers the pictures from the Ogg granules as the player
  does, repeats each over the unchanged frames after it, and compares the sequence with the scaled source,
  frame by frame, at offsets -1, 0 and +1 (luma PSNR). FFmpeg's own Ogg demuxer is not used for the numbering:
  after a run of unchanged frames it guesses wrong timestamps (in `eidoslogo` the packet whose granule says
  frame 30 comes out as 16), which first made a correct file look misaligned. All 106 movies: 105 match best at
  offset 0, by 5.6 dB at least (mean 39.9 dB at offset 0); `junsea` is inconclusive (a near-still 4 s shot:
  consecutive source frames differ by less than the coding error).
- The game's own camera data agrees: of the 81 movies with a `.cam` file in `cd/moviecam.lgp`, 74 have exactly
  as many frames as camera records. Of the other 7, `gold5` and `gold6` have each other's counts (149 and
  152), `bike`'s 751 frames match `bikeget.cam`, and `biglight`, `fship2`, `mtnvl2` and `setogake` differ
  without an evident reason (camera data shorter or longer than the movie).
- Deterministic and idempotent: single-threaded encoders, `+bitexact` muxing (fixed serial numbers, no
  encoder tags), metadata stripped; re-encoding gives byte-identical files (checked again for `eidoslogo` and
  `opening`). A movie whose manifest entry matches its source and recipe is skipped (`--force` re-encodes);
  outputs are written to `.tmp` and renamed.

All 106 movies: 335,741,599 bytes (320 MiB; 239 MiB without the two `credits*` extras), 44 s with 8 jobs on
the development PC, average 762 kbps including sound. `--verify` of all 106 takes about 30 s with 8 jobs.

## The player

Files: `port/3ds/movie_player.c|h` (the native decoder, sound and clock) under
`game/src/lib/src/movie/movie.cpp` (the decomp's functions, signatures and globals kept).

- **Where DirectShow was**: `Movie_Open` opens the player (`movie_player_open` maps `<MoviePath><name>.avi` to
  `sdmc:/3ds/ff7-3ds/data/movies_3ds/<name>.ogv` through `plat_map_path`), fills `g_Movie_textureDesc` as the
  stream's `GetFormat` did (the movie's size, RGB565, system memory) and creates the movie surface and the
  four texture surfaces exactly as before. `g_Movie_pStreamSample` holds the player, so every "is a movie
  open" test of the original keeps working; the DirectShow-only objects stay 0. `CompletionStatus`,
  `Update`, `SetState` and `Seek` became `Movie_NativeCompletionStatus`, `Movie_NativeUpdate`,
  `movie_player_start/pause` and `Movie_NativeSeekStart`. The blit, the texture copies, `Load`, the quads
  and the render states are the decomp's code; the only change there is skipping the copy and `Load` when the
  picture did not change (an unchanged frame), since the textures still hold it.
- **Clock**: movie time is the sound's play position (the DSP's sample position in the queued wave buffers),
  as DirectShow's audio renderer clocked the graph. Frame `n` is due at `n / fps`.
  - If the queue runs dry because the game did not call the player in time (a long load), the sound clock
    simply waits for the next buffer, so picture and sound stay together; this is counted ("sound queue ran
    dry") and is not a stall.
  - If another user resets the channel (a sound effect taking the voice), libctru marks the queued buffers
    finished and the channel falls back to its defaults (mono, another rate), so the movie would race ahead on
    garbled sound. The player notices it on its next call: the channel no longer reports the format and rate
    it had after the player's setup, or the buffers came back finished faster than they could have played.
    If instead the DSP stops taking queued sound for half a second, that is a stall. Either way the system
    tick carries the clock on from the last good sound position, and on the next look the player sets its
    channel up again and re-queues the sound from the clock's position: the samples it had queued are still in
    its own buffers, so it queues them again from that point (it drops decoded samples before it if the clock
    got ahead of them), and the sound clock takes over again. After three such stops the movie goes on silent
    and gives the channel back.
  - Without sound, and after the sound has ended, the system tick runs the clock. If the game did not call
    the player for over half a second (HOME menu, a long load), the tick clock skips that time, so a silent
    movie waits for the game as one with sound does instead of jumping ahead.
- **Pacing and presentation**: the synchronous update (`Update(0)`) decodes the next frame and converts it into
  the movie surface first, then waits (sleeping 2 ms at a time, feeding the sound) until the frame the caller
  has just drawn is due, so the game presents each frame at its own time against the sound and runs at the
  movie's frame rate, as on the PC. The 1998 order (wait for the next frame, then present the one drawn
  before) showed every picture one frame (67 ms at 15 fps) after its sound; that lag is gone. The last frame
  keeps its full period before the end is reported. A late caller gets the frame that is due now: the frames
  between are decoded (Theora needs every packet) but not converted or shown. The frame-dropping mode the game
  picks below 15 fps for 24 named movies (`Update(3)`) never waits.
- **Frame index**: `Movie_GetCurrentFrame` is the index of the frame in the movie surface, the one the next
  blit draws and whose camera record the field reads first, from the Ogg granule positions; unchanged frames
  (missing packets) still count.
- **End and loop**: once the last frame has had its time (`FF7_FRAMES / fps`) the update reports end of
  stream; the next blit then sets `g_Movie_isStopRequested` or, for a looping movie, rewinds (file, Ogg
  streams, Vorbis, wave buffers and clock back to 0; the first packet is a key frame, so the Theora decoder
  carries on).
- **Stop**: `Movie_Stop` pauses the clock and the sound channel; `Movie_Run` resumes them.
- **Sound**: NDSP channel **22** (`MOVIE_NDSP_CHANNEL`; 23 is the music's, and `sound_ndsp.c` keeps both out of the effect voice pool), stereo
  PCM16 at the Vorbis rate, 16 wave buffers of 2,048 frames in linear memory (128 KiB: 1.49 s at 22,050 Hz,
  0.74 s at 44,100 Hz). Two buffers are queued when the movie starts and two more per player call after that,
  so the Vorbis decoding is spread over the frames; the whole queue is filled only when it is about to run
  dry. Tremor's samples are shifted down 9 bits as `ov_read` does. Full volume, as the 1998 graph's default
  audio renderer played it (the game's volume settings are for its own effects and music). No DSP firmware,
  the channel taken, or an unusable Vorbis header: the movie plays silent on the tick clock, and its Vorbis
  pages are dropped as they are read instead of piling up in the heap.
- **Missing movie** (`PORT-STUB(fmv)`; every movie before the converter has run, and always `sqlogo.avi`, which
  the Steam Edition lacks):
  - A movie the field's tables know (`g_MovieNames_*` and their lengths `g_MovieDurations*` in
    `ff7/src/movie/sm_movie.cpp`) opens as a *blank movie*: no picture (black) and no sound, but the clock,
    the frame index, the 15 fps pacing and the end run as for the real one. Field scripts wait for movie
    frames (the first field, md1stin, shows itself once the opening passes frame 20), so a field movie that
    failed to open left New Game on a black screen for good (observed).
  - Any other (the credits' logos, and the main dispatcher's ending movie, which keeps the original's
    missing-file behaviour) fails `Movie_Open` as before; `Movie_Run` then reports it finished at once, and
    `Movie_ReleaseGraph` clears that stop request when the caller releases the movie, so it cannot outlive it
    (the main dispatcher reads `Movie_IsStopRequested` every frame).
- **Colour**: BT.601 video range to RGB565 with lookup tables that clamp, 2x2 pixels per chroma sample.
- **Memory** (measured): the player takes about 930 KiB of heap when it opens a 320x224 movie (Theora's
  reference frames, the Ogg and stream state), plus 128 KiB of linear memory for the sound; while
  `opening` played the game's heap peaked 818 KiB above its level at the open (this includes the graphics
  field's own work; the direct RGB565 upload no longer takes the driver's 320 KiB ARGB conversion buffer). The 140 KiB movie surface and
  the 160 KiB of texture surfaces are the decomp's. The file is read 16 KiB at a time.
- **Not threaded**: everything runs on the game thread. The texture upload inside the graphics driver (2.1
  emulated ms with the direct RGB565 upload) has to stay on the game thread; the player's own 12 to 19 emulated ms could move to a
  worker (the New 3DS's third core, or the Old 3DS's system core with `APT_SetAppCpuTimeLimit`) decoding one
  frame ahead into a small ring of RGB565 frames, with the demultiplexing and the sound feed on the worker.
  Azahar runs every application thread on one emulated core, so it would not show the gain; this waits for
  the hardware measurement.

Debug switches (`make EXTRA_DEFS=...`; touch `port/3ds/movie_player.c` and `game/src/lib/src/movie/movie.cpp`
when changing them):

- `-DFMV_DUMP_FRAMES=<n>`: every n-th shown frame (16 per movie) as raw RGB565 to `sdmc:/3ds/ff7-3ds/texdump/`,
  which `tools/azahar_boot.sh` and `tools/azahar_run.py` collect and `tools/movie_convert.py --check-dumps`
  checks against the sources.
- `-DFMV_FORCE_MOVIE='"ending2"'`: the first movie the game opens plays another one (timing a movie in the
  credits' first slot).
- `-DFMV_FORCE_LOOP`: the first movie the game opens loops.
- `-DFMV_MOVIE_DIR='"movies_none"'`: look for the converted movies in another folder (a missing one plays the
  "nothing converted yet" case).
- `-DUPLOAD_VERIFY` (`port/3ds/gfx_com.cpp`, `gfx_c3d.cpp`): every direct RGB565 texture upload is also made the
  old way and compared; `ff7.log` gets `upload verify: N direct RGB565 uploads ..., D differ` at the first and
  every 100th upload, and at the first upload that differs. It is slower than the release build.
- `-DFMV_TEST_FAULTS`: each movie resets its own sound channel at 3 s and stalls the game thread for 2 s at 6 s,
  to exercise the takeover recovery and the dry-queue wait.

## Verified in Azahar

Builds with `tools/dkp make -j6`; runs with the harness `tools/azahar_run.py` (or `tools/azahar_boot.sh`).

- The credits open `eidoslogo`; it plays its full length (11.12 s, last frame 333, all 245,632 samples played, no
  stall or dry queue).
- The first field's movie: the field opens `opening` with its camera data and plays it for its full 119.5 s with
  sound (2,632,946 samples, 1,627 of 1,792 frames shown in the final run, no dry queue, stall or takeover). The
  field's exact-frame hook fires: the "OB" music starts (`MIDI play: 2`, `OB.mid`) at frame 1,760, before the
  movie closes. With `-DFMV_DUMP_FRAMES=100`, the 16 frames dumped (0 to 1,700) each match their own source frame
  best (`--check-dumps`: frame 1,600 at 36.3 dB against 18.7 and 18.9 dB for its neighbours), so the frame
  numbers the field reads are exact.
- Looping (`-DFMV_FORCE_LOOP`): `eidoslogo` loops; each pass runs its full 11.18 s to frame 333 and starts again
  from 0.
- Heap integrity: a `MEMDEBUG=1` run with the looping movie reports nothing (an earlier false report came from the
  checker's realloc wrapper, which now lets realloc's nested calls through).
- Faults (`-DFMV_TEST_FAULTS`): at 3 s the movie resets its own channel as a sound effect would; the reset is
  noticed at 3.085 s and the sound is queued again from 3.108 s out of the player's own buffers, all 245,632
  samples play. At 6 s the game thread stalls for 2 s: the queue runs dry, the clock waits for the sound, and the
  movie ends on frame 333 with its sound, 0.5 s later than its length. A genuine DSP stall was not produced.
- Nothing converted (`-DFMV_MOVIE_DIR='"movies_none"'`): the credits pass `eidoslogo` and `sqlogo` at once and go
  on with their music; New Game's opening runs as a blank (black) movie at exactly 15 fps, the field's
  frame-1,760 hook starts "OB", and the field shows from 120 s.
- Not observed: the credits' later movies (`explode.avi` and its `frame * 8.5` fade), `ending2` through the
  ending, `Movie_Stop`/`Movie_Run` resume, a genuine DSP stall, HOME-menu suspension, the sound heard by a
  person (only the DSP's consumption was checked), and anything on hardware.

## Old 3DS

Everything here runs on the Old 3DS (no New-3DS-only service). By the estimate above, the player's own work
(Theora, RGB565 conversion, Vorbis) is 25 to 38 ms of a 15 fps movie's 66.7 ms. The old texture upload would
have added 57 to 87 ms more. The direct RGB565 upload (2.1 emulated ms, so about 2.7 to 4.2 ms on the console)
adds 3 to 4 ms, which leaves about 25 to 39 ms of the 66.7 for the game. A 30 fps movie (33.3 ms) still does
not fit by this estimate. What would make more room:

- the Y2R hardware for YUV to RGB565 (both models; Azahar has a Y2R service), which takes the 6 emulated ms
  conversion off the CPU and can write the PICA's tiled layout (`BLOCK_8_BY_8`) straight into a texture;
- decoding on the system core (`APT_SetAppCpuTimeLimit`, up to 80% on an Old 3DS) one frame ahead (see "Not
  threaded" above);
- re-encoding the sound at about 64 kbps (Vorbis decode cost grows with the bitrate) and dropping to Theora
  q6 for the heaviest movies (`tools/movie_convert.py --quality 6`);
- the frame-dropping path the game already has (`g_Movie_allowFrameDrop`, below 15 fps) keeps sync when it
  falls behind.

## Open risks

- **Frame-exact hooks**: when the game falls behind, a skipped frame skips any check for exactly that frame
  number (the field's `== 1760` above fired in the observed run). The 1998 frame-dropping mode has the same
  property. With the direct upload, `opening` skipped no frame in Azahar. The `UPLOAD_VERIFY` build, which
  runs both uploads, skipped 411 of its frames, and the field's music cue (`MIDI play: 2`) never came: a
  slower console would show the same.
- **Timing on hardware is unmeasured**: everything above is emulated ticks or estimates.
- `sqlogo.avi` does not exist in the Steam Edition; the opening goes straight from the Eidos logo to the
  credits roll.
