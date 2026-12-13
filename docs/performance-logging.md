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

## PERF_DETAIL: splitting "game"

Build with `EXTRA_DEFS=-DPERF_DETAIL` (output in `build/target-PERF_DETAIL`) adds sub-phases nested inside `game`, so `game_ms` becomes what is left: the decomp's logic. Without the define the hooks are empty macros (`PERF_SCOPE`, `PERF_COUNT` in `platform.h`) and the release binary and CSV are unchanged.

| phase | what |
| --- | --- |
| `d3d` | our D3D5/DirectDraw entry points in `gfx_com.cpp`: `DrawPrimitive`/`DrawIndexedPrimitive` (including the CPU vertex transform in `draw()`), `BeginScene`, `SetRenderTarget`, surface `Lock`/`Unlock`/`Blt`/`BltFast`/`Load`, palette `SetEntries`, `CreateSurface`. `SetRenderState`/`SetTransform`/viewport calls are not timed (a tick read costs more than the call); they stay in `game` |
| `driver` | `gfx_c3d.cpp` `gfxn_draw` (index and vertex conversion, state setup, command emission), `gfxn_clear`, `gfxn_set_target`; nested in `d3d` when called from there, so `d3d_ms` excludes it |
| `gte` | the decomp's CPU geometry work at coarse level: `Anim_DrawSkeletonFrame`, `Anim_BakeFrameMatrices`/`Anim_BakeAllFrameMatrices`, `D3D5SubmitPolygonSet`, `D3D5CompileGroupBatch`, `Gfx_LightBuildModelVertexRecords`, `Field_ApplyPolygonSetLightingGated`/`Ungated`, `Field_ApplyCachedVertexLighting`. Never per vertex or per GTE primitive. GTE-style math reached from anywhere else (battle effects, world map, minigames, scripts) is NOT in `gte`; it stays in `game` |

`tex` (uploads) and `wait` (GPU blocked in `BeginScene`) still nest inside these and are charged to themselves. All phases sum to the frame time.

Extra columns at the END of the row (after `note`): `d3d_ms,driver_ms,gte_ms` (means per frame), then per-second totals `draws,verts,tex_binds,state_changes,rt_switches,hooks`. `draws`/`verts` are `gfxn_draw` calls and source vertices that passed validation; `tex_binds` is a change of bound texture; `state_changes` is a change of the GPU state record (depth, blend, alpha, cull) between two draws; `rt_switches` is a real change of render target. Texture uploads are the existing `tex_n`/`tex_kb`. Spike and marker rows do not carry the extra columns.

Logic split, columns after `hooks`: `l1_ms..l5_ms,steps`. `l1..l5` are generic slots whose meaning depends on the context (`perf_report.py` names them in its "Logic split" block); `steps` is the number of logic steps run (`Battle_RunPhaseMachine` and `Field_UpdateLogic` calls, so 2 per frame on a catch-up frame). Hooks are per call of top-level groups, about 25 a battle frame:

| slot | battle | field |
| --- | --- | --- |
| l1 | scripts+AI: party/enemy actor scripts, action queue, turn queue | scripts: `Script_UpdateFrame`, `Field_UpdateEntities` |
| l2 | effects+tasks: overlay/effect/main task slots, actor effects | model update: `Field_UpdateModelInstances` |
| l3 | scene+camera: stage, actor draw queue/sweep, `Battle_DrawLayer`, camera | render setup: `Field_RenderModels` |
| l4 | pacing spin: `Battle_FrameLimiterWait` | pacing spin: `Field_ThrottleFrameRate*` (also menu `Menu_ThrottleFrameRate`, world `World_WaitForFrameInterval`) |
| l5 | UI: command menu passes, message windows, HUD sprites | unused |

l4 is the game's own busy-wait on the timestamp counter, waiting out its frame target. It is not logic and not a real cost when the frame is already slower than the target (typical on hardware), but under Azahar it was 42 ms of the 54 ms battle "logic" and 16 ms of the 19 ms field "logic". In the "Frame split" table `logic` is game plus l1..l5, so it still sums to the frame.

### Pacing columns and the double-pacer detector (Stage 0)

More PERF_DETAIL columns, appended after `steps` (release rows are unchanged; spike and marker rows do not carry them):

| column | meaning |
| --- | --- |
| `vsync_ms`, `gpuwait_ms` | the two parts of `wait` in `gfxn_frame_begin`: `C3D_FrameSync()` (vblank), then `C3D_FrameBegin(0)` (the previous frame's GPU queue). Together they are what `C3D_FRAME_SYNCDRAW` does (citro3d `C3D_FrameBegin`), which release keeps. Nested in `wait`, so `wait_ms` keeps only what is left |
| `resolve_ms`, `ui_ms`, `frame_end_ms` | the parts of `render` in `gfxn_present`: render-target resolve and ring flush, `plat_ui_frame` (bottom screen), `C3D_FrameEnd`. Nested in `render`, so `render_ms` keeps what is left; the whole present is `render_ms + resolve_ms + ui_ms + frame_end_ms` |
| `gpu_ms` | mean per frame of `C3D_GetDrawingTime()` sampled after `C3D_FrameBegin`, i.e. the GPU time of the previous frame |
| `vb1..vb6` | per-second counts of presented frames by the vblanks since the previous present (`C3D_FrameCounter(0)` sampled at the end of `gfxn_present`); `vb6` is six or more |
| `vt_tl`, `vt_lv`, `vt_v` | per-second draws by vertex type: transformed (`D3DTLVERTEX`), lit (`D3DLVERTEX`), untransformed (`D3DVERTEX`) |
| `pr_list`, `pr_strip`, `pr_fan`, `pr_line` | per-second draws by primitive: triangle list, strip, fan, lines (list and strip; points are not counted) |
| `stereo_ms` | the last column: the stereo replay of a stereo frame's recorded draws ([stereo 3D](stereo.md#cost)), 0 in mono frames. Nested in `resolve_ms`; `perf_report.py` adds it back into the render total |

`perf_report.py` prints a "Pacing" table per context from the steady seconds (the first and last second of each stretch of consecutive seconds, and any second holding a frame over 200 ms, are dropped): median frame, target (`budget_ms`), render (the whole present), the residual `frame - target - render`, how many steady seconds have |residual| under 0.5 ms, the vblank histogram, `gpu_ms` and `steps/s`, plus the render and wait splits. The vblank, gpu and split columns show `-` for sessions that lack them; release sessions still get the median, residual and detector.

**Double-pacer detector.** The game's frame limiter measures its window from the frame-start timestamp to its busy-wait, and the port's present runs after that window, so a double-paced frame is the target plus the render time. A context is flagged "DOUBLE PACER" when at least half of its steady seconds (and at least 5 of them) have |frame - target - render| under 0.5 ms. `--check` exits 2 with the message when any context is flagged. `movie` is skipped (the movie clock paces it). A pacer that quantises to vblanks (frame = the target rounded up to whole vblanks, render inside it) leaves a residual of minus the render time and is not flagged. `tools/ci_selftests.py` has synthetic fixtures for an Azahar-shaped, a hardware-shaped and a vblank-quantised session.

## Frame pacing (Stage 1): pace=game|vblank

Every FF7 module paces itself: a limiter busy-waits until its frame target has passed since its frame started (battle 15 fps, field 30, menu 60, world map 30, each minigame its own). The port's present (resolve, the bottom-screen UI, `C3D_FrameEnd`) runs after that window, and the frame begin waited for a vblank on top, so two pacers ran in series: frame = target + render, the double pacer the detector above flags. Fields ran at about 27 fps and battles at 14 on hardware, and since the game's logic is frame-locked, the game ran slower, not just choppier.

`pace=vblank` (`port/3ds/gfx_c3d.cpp`) makes the vblank grid the only pacer:
- the battle limiter (`Battle_FrameLimiterWait`), both field throttles (`Field_ThrottleFrameRate`, `Field_ThrottleFrameRateCapped`, after their movie early return) and `Menu_ThrottleFrameRate` call `plat_frame_target(ticks)` (`platform.h`, integers only) before their timestamp read and skip their busy-wait when `plat_frame_paced()`. A registration counts only for the present of the game frame that made it (stamped with `plat_input_poll_count()`, one per main-loop iteration), so a module that leaves before presenting doesn't pace the next module's first frame (a swirl or logo frame at N=2 or 4);
- `gfxn_present` waits before `C3D_FrameEnd` until the vblank counter (`C3D_FrameCounter(0)`) reaches this frame's deadline, N = round(target / vblank) after the previous one: 2 for fields, 4 for battles, 1 for the menu. The swap follows at the next vblank once the GPU is done, so each frame shows for N vblanks. The wait blocks (`C3D_FrameSync`), which also frees core 0 for the music decoder; it is charged to `wait` (`vsync_ms` in PERF_DETAIL). Each sync checks `plat_shutting_down()` and the loop stops after 2N+2 syncs. A new N (a module switch: field to menu, field to battle) re-anchors the grid at the previous submit + N, so the old module's deadline doesn't hold or cut the new module's first frame;
- the grid is game time: one logic step per N vblanks shown. A late frame doesn't wait and the grid stays, so the vblanks it lost add up as lag. In `vblank` mode the limiters' overrun branch, which makes the decomp run a catch-up logic step on the next frame, is gated on the pacer (`plat_frame_paced() ? !plat_frame_late() : elapsed <= target`): `plat_frame_late()` returns 1 only when the lag holds a whole N vblanks, and the granted step's N vblanks join the grid. Their own tick test (33.30 or 66.67 ms) no longer decides: a frame over 33.30 ms that still made its 2 vblanks lost nothing, and a catch-up for it moved game time ahead (31 steps in 30 frames in Azahar fields, +0.13% steps/s before this gate). Lag beyond 2N (a load or a hitch) is dropped, as the decomp's limiters drop an overrun beyond their single catch-up step, so the game slows there rather than fast-forwarding. The battle runs its catch-up path only when its measured fps is outside [14, 15] (`fpsOutOfRange`, so at a steady 14.96 never); in `vblank` mode a granted step takes that path too (`|| (plat_frame_paced() && g_BattleFrameLimiterFlag)`), or the lost vblanks would never be repaid. The menu's overrun runs a catch-up only when a screen is requested; otherwise the granted step is dropped the same way. `pace=game` never calls `plat_frame_late()`;
- the frame begin skips the vblank wait (`C3D_FrameBegin(0)`, which still waits for the previous frame's GPU queue) after a frame that registered a target. A frame without one keeps today's path, `C3D_FRAME_SYNCDRAW`: the battle swirl (its `Swirl_WaitFrameDuration` is only reached on the overrun path, which only the limiter sets, so on a 60 Hz PC the display paced it), boot logos, movies, the world map and the minigames (not converted until a scenario covers them). The first such frame after a paced one waits for one vblank at its present instead;
- the first switch to `vblank` times 30 vblanks (`gfx: pace self-check: ...`), a 0.5 s pause once per boot, which stays: the period it measures sets N. A period more than 5% off 16.71 ms is logged, and that request and every later one logs `gfx: pace=vblank refused (ZL+ZR+SELECT): the vblank self-check failed, staying on pace=game`.

`pace=vblank` is the default since the 2026-12-12 hardware A/B on a New 3DS: battles went from 14.07 to 14.96 fps with game steps at 14.965/s (target 14.957), and every battle frame showed for exactly 4 vblanks (72% before, 24% for 5). `pace=game` is the port as it was (the limiters spin, SYNCDRAW at every frame begin), kept for comparison. Boot logs `gfx: pace=vblank at start (the default)`. Switch on the console with ZL+ZR+SELECT ([input](input.md#platform-chords)): each flip logs `gfx: pace=vblank (ZL+ZR+SELECT)` or `pace=game`, and each applied change writes a marker row whose `note` is `pace=vblank` or `pace=game` (not the "felt slow #n" of the marker chord, and not counted in the end line's `markers=`). `perf_report.py` and `pacing_check.py` split a session at those rows and print one set of tables per mode; the segment before the first one is the other mode. In a `pace=game` segment the double-pacer flag is reported as expected and doesn't fail `--check`; a session without pace markers is read as before. To start in `game`, add the line `1 4 Pace 00000000` to `sdmc:/3ds/ff7-3ds/registry.txt` (Graphics key, REG_DWORD 0); boot then logs `gfx: pace=game at start (registry value Pace=0)`. `tools/scenarios/first_battle_pacegame.json` presses the chord after the title, so its run is in `pace=game`.

`tools/pacing_check.py <run dir or CSV>` is the gate for a `vblank` run: the median of the steady seconds must reach 97% of the target in fields and battles, no context may run above 61 fps, and any second with 10 or more frames above 65 fps fails (a loop with no limiter, like the unpaced swirl of the lead/pacing experiment). A `game` run fails it by design; in a session split by pace markers only the `vblank` segments are checked (the 65 fps rule applies to all). `--steps` (PERF_DETAIL sessions) also requires steps/s over the steady seconds of each `vblank` field and battle segment within 0.1% of 59.83/N: game time tracks display time.

The deterministic test of that rule is the `-DPACE_INJECT` build (`EXTRA_DEFS="-DPERF_DETAIL -DPACE_INJECT"`): every 7th field or battle frame in `vblank` mode overruns on purpose inside the limiter's measured window, 3 ms past the vblank after its deadline (1 vblank lost), every fourth of them N vblanks more (N+1 lost), and logs `gfx: pace inject: <n> overruns injected`. Run `tools/scenarios/first_battle.json` and `pacing_check.py --steps` on it: before the gate the limiters' own tick test granted a catch-up for each overrun: field 30.873 steps/s over 39 s (+3.20%), battle 15.977 (+6.82%), 273 overruns injected. With it: field 29.916 (+0.00%), battle 14.958 (+0.00%), 289 injected. (The fps targets fail in this build by design: the injected frames are lost on purpose.) The steps check uses stretches of at least 20 steady seconds: a stretch edge can fall between lost vblanks and the catch-up step that repays them, about one step per edge, 0.2% of a 15 s stretch. In Azahar, `tools/scenarios/first_battle.json` is `first_battle.json` with the chord pressed one second after the title appears (the other `_vblank` variants in a Stage 1 report are made the same way).

Not covered by a deterministic test yet: the refusal after a failed self-check (Azahar's vblank always measures 16.71 ms; a define that forces the check to fail would test it), the re-anchor on a new N and the stamp that drops a registration from a game frame that never presented (both exercised by the field, menu and battle switches of `first_battle` and `ui_layouts`, which pass `pacing_check`; a per-present trace of N, due and the stamp would test them directly). A wrong grid shows as a held first frame after a switch (a 3+ vblank frame in the PERF_DETAIL vblank histogram), a stale registration as a swirl or logo frame held 2 or 4 vblanks.

`ovh_us` can never exceed the frame (`perf_report.py --check` exits 2 if it does). An old bug counted the hook time of about 160000 boot-time SD reads (before the session started) against the first two frames, giving 111 ms on a 35 ms frame in the `credits` row; the session start now discards counters from before it. `perf_report.py` prints a "Frame split" table (logic, gte, d3d, driver, tex, render, wait, other) and a counters table per context when they are present, and reads old sessions unchanged.

Overhead of the detail hooks: each `PERF_SCOPE` costs two single tick reads (`plat_perf_dbegin`/`dend`, no self-timing). The per-hook cost is calibrated once at session start (512 begin/end pairs) and charged to `ovh_us` as `hooks * cost`, so the column stays honest in a PERF_DETAIL build. Under Azahar a hook calibrates to about 1.6 us (emulated svc cost), about 550 hooks per field frame and 400 per battle frame, so `ovh_us` reads 0.9 ms (field) and 0.65 ms (battle); the frame-time difference against a release build on the same scenario is within run noise (field 25.1 vs 25.0 fps, battle 13.1 vs 13.0). Real hardware has not been measured.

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

## Stereo measurement (Stage 5.0)

A build with `EXTRA_DEFS="-DGFX_TRACE -DSTEREO_MEASURE"` (the same variant switch as the other debug builds) counts what the top-screen driver draws, so the stereo design can be sized from facts. It changes no drawing; every hook is empty without the define, and a release build's `.text` and `.rodata` are byte-identical to the build before the hooks. Code: `port/3ds/stereo_measure.cpp`, the hooks in `gfxn_draw`, `gfxn_clear`, `gfxn_set_target`, `gfxn_frame_begin` and `gfxn_present`, the `SM_LAYER` marks in the field, battle and world render code (the design's flat brackets), and the branch counters in `Field_ComputeTileDepthZ`. `GFX_TRACE` supplies the field background marks.

Every 120 presents it logs cumulative lines, so the last line of each key is the result (`tools/stereo_measure_report.py RUNDIR...` prints them):
- `SM cls=<mode>`: frames, base-target draws per frame (mean, max), render-to-texture draws, clears (colour, depth, both, painted after drawing, into textures), render-target switches per frame, how each frame's first base operation looked (`first_fullclear`, `first_draw`, `first_partial`, `first_none`), the command-buffer high-water mark in bytes (the whole frame, bottom UI included), and triangles skipped because a vertex had w <= 0.
- `SMZ cls=<mode> cat=<category>`: the area-weighted percentiles of z/w (10, 25, 50, 75, 90) of the triangles drawn, area in game pixels clipped to the 640x480 screen by bounding box. Categories: `persp` (w != 1 or z varies), `bg` (the field background page draws that `gfxn_trace_bg_mark` marks), `flat_untagged` (w = 1, one z, outside every bracket), `tagged_flat` (inside an `SM_LAYER(1)` bracket), `scene` (`persp` + `bg`). A draw inside the background marks is `bg` even when its tiles sit at several depths (Stage 5c.0; before that a page batch that mixed depths counted as `persp`). The draw that resolves the supersampled screen is not counted. Resolution is 0.01 in z below 0.9 and 0.001 above (Stage 5c.0; 5.0 used 0.01 everywhere, which put the field's mid-depth tiles in the same bin as the backdrop).
- `SMF cls=<mode> tex=<w>x<h>/<fmt> ...`: the largest `flat_untagged` groups: texture size and format, z test, blend, the box in 16 px units, z, draws and area.
- `SMT`: how many tiles took each branch of `Field_ComputeTileDepthZ` (all fields, then per field id).
- `SMTILE field=<id> layer=<1..4>`: the background tiles the field emitted (one per tile per frame), their exact z range, the percentiles (bin middles, binned as above) and how many bins hold a tile.
- `SMVRAM`: `vramSpaceFree()` after init and its minimum, and the highest command-buffer fill.

The command-buffer fill is read as `0x80000` bytes minus the words left plus the open chunk, because citro3d moves the buffer on at every `C3D_FrameDrawOn`; `C3D_GetCmdBufUsage()` only reflects the last chunk. The mode is the same class as the perf log's (`g_EngineGameMode`).
