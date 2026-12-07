# Performance logging

The port records frame timing to a CSV on the SD card while you play, so a session on a real New 3DS can be read on a PC afterwards. It is on by default. Build with `-DPERF_OFF` (`make EXTRA_DEFS=-DPERF_OFF`) to compile it out; every hook then becomes an empty macro.

Code: `port/3ds/perf_log.c` (collector and writer), `port/3ds/perf_ctx.cpp` (reads the game's state globals), API in `port/3ds/platform.h` (`plat_perf_*`). Reader: `tools/perf_report.py`.

## What is measured

Frame time is the interval between two consecutive main-loop iterations, so it includes the wait for vblank. Within it, time is charged to the innermost open phase (phases never overlap; they sum to the frame time):

| phase | what |
| --- | --- |
| `input` | `plat_input_poll` |
| `game` | module switch plus the game module's frame (logic and draw submission), minus the phases below |
| `render` | the driver's CPU work to present: bottom-screen UI pass, `C3D_FrameEnd` |
| `wait` | blocked in `C3D_FrameBegin` (GPU or vblank), and movie-clock sleeps |
| `sound` | `plat_sound_update` |
| `tex` | texture uploads (`gfxn_tex_set_pixels`) and movie texture uploads |
| `movie` | Theora decode and YUV to RGB565 conversion |
| `other` | the rest of the interval (idle after present, memdebug, anything unhooked) |

Also per second and context: texture uploads (count, KB), SD reads (count, KB, ms; reads from any thread, so `sd_ms` overlaps the phases rather than being one of them), heap in use (`mallinfo`), linear memory free, texture memory (bytes allocated by the driver's texture create/destroy; render targets are not counted).

Context tag per frame: class `credits`, `menu`, `field`, `battle`, `world`, `movie`, `minigame`, `other` from `g_EngineGameMode`, with `sub` = field map id (field) or battle formation id (battle), else 0. While a movie is playing the class is `movie`. The context is three global loads, read every frame. Budgets (frames over budget are counted as `over`) live in one table, `k_class` in `perf_log.c`: 16.7 ms credits and menu, 33.3 ms field, world and minigame, 66.7 ms battle and movie.

## File format

`sdmc:/3ds/ff7-3ds/perf/session-<YYYYMMDD-HHMMSS>.csv`, one per boot. Header lines start with `#` (`build`, `console` New3DS/Old3DS, `clock` 804MHz/268MHz, `session`, `spike_us`), then the column line, then rows. A clean shutdown appends `# end ...` with memory high-water marks.

Columns: `kind,t_s,ctx,sub,frames,span_ms,p50_ms,p95_ms,max_ms,over,budget_ms,input_ms,game_ms,render_ms,wait_ms,sound_ms,tex_ms,movie_ms,other_ms,tex_n,tex_kb,sd_n,sd_kb,sd_ms,heap_kb,linear_free_kb,tex_mem_kb,ovh_us,note`

- `second`: one per context seen in that second. `frames`, `span_ms` (their summed frame time; fps = frames / span), p50/p95/max frame time (histogram of 0.5 ms buckets to 40 ms and 2 ms buckets to 200 ms, no per-frame storage; a percentile above 200 ms reports the max), `over` frames over budget, phase means in ms per frame, texture and SD totals for the second, memory sampled that second, `ovh_us` the logger's own mean cost per frame.
- `spike`: a frame over 100 ms, one row (at most 16 a second) with that frame's phase times in ms.
- `marker`: "this felt slow". Drop one with the chord **L+R+SELECT** (rising edge) or the **Mark** button on the bottom screen. `max_ms` is the frame the press landed in. The chord does not clash with the START+SELECT quit; in battle, holding L+R is the game's flee command, so the marker press also starts a flee attempt. Use the touch button there.

## Writing, and data loss

Rows are formatted into a RAM buffer on the game thread (integer formatting only). Every 5 s the main loop hands the buffer to a low-priority writer thread, which does the `fwrite` and `fflush`; the game thread does no file I/O. A clean exit (including HOME close, which ends the main loop) flushes at once. Each hand-off first closes the second in progress, so nothing waits in RAM except the rows since the last hand-off; the writer also `fsync`s. A kill, power-off or crash loses at most about 5 s. `exit()` (the fatal-error path) runs the final flush through `atexit`. A crash or power-off writes no `# end` line, so the `dropped_rows`, spike and overflow counts are then missing. If the writer thread cannot be joined within 2 s at shutdown, its rows are abandoned rather than risking a write after close.

## Interpreting the columns (caveats)

- Phases are exclusive and sum to the frame (within clamping). `wait_ms` is `C3D_FrameBegin` plus movie clock sleeps: it blocks on both the previous frame's GPU completion and vblank pacing, so a large `wait` is vblank slack as often as it is GPU load. It is not a GPU-time measure.
- A frame is tagged with the context read at the top of the *next* iteration, so a transition frame (a battle load, the opening frame) carries its destination's tag. The class comes from the game mode, hard-coded in `classify()`; unmapped modes show as `other`, and `credits` currently catches only a few frames. `movie` is cleared when the player closes, so a movie's last frame is tagged with the mode behind it.
- `sub` is the field id (field) or battle formation (battle), and 0 for every other context, so 0 is not distinguishable from a real id 0. Formation id can be stale on the first battle frame.
- `t_s` on a `second` row is the start of that second; on a `spike` row it is the second the frame ended in. A spike frame is also counted inside the `second` row of its context, so do not add the two. `second` rows written at a 5 s hand-off may cover a partial second (see `span_ms`).
- `marker` rows reuse the columns: `max_ms` is the previous frame's time, `ovh_us` is 0 and the memory columns repeat the last sample.
- More than 15 distinct contexts in one second go to a `other`/sub 65535 row and are counted as `slot_overflow` in the `# end` line.
- `p50`/`p95` in the report are frame-weighted percentiles of per-second percentiles, not true percentiles.

## Overhead

The logger times its own hooks (ticks spent inside `plat_perf_*`, including the once-a-second formatting) and writes the per-frame mean as `ovh_us`. The figure includes the SD-read and credit hooks, the once-a-second row formatting, the marker poll and the context read. It does not include the two tick reads inside `pfd_read`, the writer thread (file I/O, on the main core while the game waits) or SD contention it adds. Azahar numbers are emulated; measure on Old 3DS hardware before trusting the budget. Budget: under 100 us per frame. `perf_report.py` prints the session mean.

## Reading a session

```
python3 tools/perf_report.py session-*.csv            # per-context table, top 10 spikes, markers, memory
python3 tools/perf_report.py --by-sub session.csv     # split field and battle by map id / formation
python3 tools/perf_report.py --compare A.csv B.csv    # per-context diff, B against A
python3 tools/perf_report.py session.csv --png out.png  # charts, needs Pillow
```

p50 and p95 across seconds are frame-weighted percentiles of the per-second values, an approximation.

## Azahar timings are emulated

Under Azahar the clock, GPU, SD and CPU speed are all emulated. Numbers from the harness (`tools/azahar_run.py` copies the run's `perf/` folder into the output) are good for comparing one build against another on the same machine, not for real speed. Judge real performance only from a session recorded on hardware.

## Harness

`tools/scenarios/perf_first_battle.json` is the first-battle scenario plus one marker chord in the field.
