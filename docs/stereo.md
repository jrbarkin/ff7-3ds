# Stereo 3D

Stereo 3D is being built in stages. **Stage 5a**, which is what this build has, draws both eyes but with zero
disparity, so nothing looks deeper yet. It exists to prove the second eye is drawn correctly, and to measure what it
costs, before any depth goes in. The code is in `port/3ds/gfx_c3d.cpp`, marked `PORT(stereo)`.

## Settings

These are registry values in the Graphics key, set by adding lines to `sdmc:/3ds/ff7-3ds/registry.txt`
(`port/3ds/shell_registry.c`). Each line is `1 4 <name> <value>`: `1` is the Graphics key, `4` is REG_DWORD, and the
value is 8 hex digits, little endian (`01000000` = 1, `64000000` = 100).

| value | meaning |
|---|---|
| `Stereo` | 1 sets stereo up at boot. Absent or 0 (the default in 5a): off, and the port is exactly as it was. |
| `StereoField` | 1 also lets fields ask for stereo. Off by default (see "Which frames" below). |
| `StereoDebug` | 1 = `zero`: both eyes with zero disparity. 5a always draws zero disparity; the value is logged now and Stage 5b will honour it. |
| `StereoSlider` | 0..100 replaces the 3D slider (for scenarios). Absent: the console's slider (`osGet3DSliderState`). |
| `StereoDump` | N > 0, GFX_TRACE builds only: every Nth frame of a scene that asked for stereo, check and save both eyes (see "Checks" below). This works with stereo off too, as the mono reference. |

Boot logs `gfx: stereo on (registry Stereo=1): ...` with the settings, and the init line gives `VRAM free`.

## What happens at boot

Stereo is set up only when `Stereo` is 1 and the 640x480 supersample target exists:
- `gfxSet3D(true)`;
- the top target is created without a depth buffer. With the supersample target, it only ever receives the resolve
  quad, which writes colour only;
- a second top target, the right eye, outputs to `GFX_RIGHT`.

Without the supersample target (the 320x240 fallback), the top target keeps its depth buffer and stereo stays off.

## Which frames

A frame becomes a stereo frame at its first draw or clear on the base target, when all of these hold:
- stereo is set up;
- the scene module called `plat_gfx_stereo_scene` this frame (`platform.h`, integers only);
- the slider, or `StereoSlider`, is above 0.

Any other frame is the same as a mono frame. The right-eye target is never drawn on, so citro3d swaps the top screen
as mono and libctru shows the left image to both eyes. With the slider at 0, there is no record and no replay.

The hooks:
- **battle:** `Battle_ModuleFrame`, so battles are the first mode with stereo;
- **field:** `Field_RenderModels`, skipped while a movie plays, and ignored unless `StereoField` is 1. Field stereo
  is off by default because Stage 5.0 measured the field's background tiles only at z < 0.01 or at 0.9999, while
  models sit at 0.89-0.99. 5b has to sort out that depth conflict first. **The hook comes too late:** every field
  frame has cleared and drawn its background before `Field_RenderModels` asks, so with `StereoField=1` no field
  frame becomes stereo and the `late` counter climbs once per field frame (2939 in a `to_md1_1` run). 5b has to
  move the request ahead of the field's first clear.

Menus, movies, the battle swirl, the minigames and the world map never ask for stereo.

A request that arrives after the frame's first draw leaves that frame mono and adds to the `late` counter.

## How the second eye is drawn

There is no VRAM for a second supersample target, so the two eyes share it one after the other:

1. **Record.** While a stereo frame draws, each draw on the base target is recorded: a copy of its state (including
   the clip), the vertex and index pointers in this frame's vertex ring, its index count, and a layer tag for 5b.
   - A GX clear keeps its fill for the live pass, and its painted quad is built in the ring at once for the replay.
   - Render-to-texture draws are not recorded. They run once, and both eyes sample the result.
   - The record holds 2048 entries. Stage 5.0 measured at most 186 base draws per frame.
2. **Right eye.** The live draws are the right eye. The present resolves the supersample target to the right-eye
   target.
3. **Left eye.** The present replays the record into the supersample target with the left eye's projection (the
   same projection in 5a), then resolves it to the left target.

So the supersample target ends the frame holding the left image, and `gfxn_readback` (the swirl's capture) reads
what a mono frame would show.

**Frames that go mono.** Three cases make a stereo frame resolve only the live image, to the left target:
- **overflow:** the record is full. The frame goes mono and the counter goes up;
- **hazard:** a render-to-texture draw writes a texture that a recorded draw already sampled in the same frame. The
  replay would see the new pixels, so the frame goes mono;
- **command buffer guard:** libctru's `GPUCMD_Add` calls `svcBreak` when citro3d's command buffer is full, and the
  replay roughly doubles the frame's commands. Before the replay, the present compares what is left in the buffer
  with what the frame has sent so far (the replay sends the recorded draws again from the same state, so it needs no
  more than that) plus a margin: 4 KB for the second resolve and the replay's set-up, 512 bytes per recorded clear
  (the live pass sent clears as GX fills, the replay paints them) and the largest bottom-screen UI pass seen so far.
  A frame that would not fit goes mono. The first one logs `gfx: stereo command buffer guard: ...` once per session.

All three counters must read 0.

**Command buffer size.** `C3D_Init` keeps its 512 KiB buffer (`GFX_CMDBUF_BYTES`, in linear memory, not VRAM). The
largest stereo frame is about 80 KB and the largest mono frame (Stage 5.0) 80 KB, so the guard has 6x headroom
today; a mono frame that fits 512 KiB with room for its own UI would fit a stereo frame in 1 MiB. Growing it would
cost 512 KiB of linear memory against at least 22,885 KB free in the Stage 5a perf CSVs (`linear_free_kb`), so it is
cheap if the guard counter ever reads above 0 in play; until then it stays as it was, and stereo off is unchanged.
A debug build proves the guard: `EXTRA_DEFS="... -DGFX_CMDBUF_BYTES=0x10000"` (64 KiB) fits every mono frame of
`first_battle` (57 KB at most) but not its larger stereo frames, which would hit the `svcBreak` without the guard.

**Forced clear.** Both passes must start from the same image. A stereo frame whose first base event is a draw
gets a colour and depth clear (black, far) first, recorded like any clear. 5.0 counted 81 such frames in the first
battle; field frames all start with a clear.

The counters are logged when a stretch of stereo frames ends (`gfx: stereo frames end: ...`): stereo frames (only
the frames that stayed stereo and were replayed), record entries (and the largest frame), overflow, hazard, late,
forced clears, the command-buffer high water mark (bytes of commands in the frame's fill, UI pass included), the
command buffer guard, render-target switches inside stereo frames, and the largest UI pass.

The PERF_DETAIL driver counters (`state`, `texbind`) count the live pass only: the replay's state changes and
texture binds are left out, so they read the same with stereo on and off. The replay's time is in `stereo_ms`.

## Cost

A stereo frame doubles the scene's GPU vertex and fill work and adds one resolve. Render-to-texture passes are not
doubled. On the CPU, the replay loop sets state and draws from the recorded pointers, with no vertex work. In
PERF_DETAIL builds the replay is timed as `stereo_ms`, the last CSV column. It is nested in `resolve_ms`, and
`perf_report.py` adds it back into the render total. Check stereo against the pacer's budgets in
[performance logging](performance-logging.md#frame-pacing-stage-1-pacegamevblank).

## Checks

`StereoDump=N` (build with `EXTRA_DEFS="-DPERF_DETAIL -DGFX_TRACE"`) reads both top colour buffers right after the
next frame begin. They still hold the presented frame at that point. It then logs one line per dump:

```
STEREO f=<frame> stereo=<0|1> slider=<0..100> diffpx=<pixels where L != R> hashL=<fnv64> hashR=<fnv64> frames=... overflow=... hazard=... late=... forced=... maxentries=... cmdguard=... rt=...
```

It also writes `sdmc:/3ds/ff7-3ds/stereo/<frame>-L.bin` and `-R.bin` (240x400 RGBA8 in the GPU's tiled layout) for
the first 8 dumps and every 64th after that. A mono frame logs and writes the left eye only.

In Azahar, the run's registry and 3D slider come from `tools/azahar_run.py` options:

```
python3 tools/azahar_run.py run ff7-3ds.3dsx RUN --scenario tools/scenarios/first_battle.json \
  --registry "1 4 Stereo 01000000" --registry "1 4 StereoDebug 01000000" \
  --registry "1 4 StereoDump 04000000" --qt-u32 Layout/factor_3d=100
```

Azahar's window shows the left eye (`mono_render_option=0`). Azahar's `factor_3d` does drive
`osGet3DSliderState`: the boot of such a run logs `hardware slider 100`.

`tools/stereo_check.py RUN --mono MONO_RUN` is the gate. It requires L == R in every stereo dump (`diffpx=0`), and
overflow, hazard and late at 0. `MONO_RUN` is the same scenario with stereo off and the same `StereoDump`. The k-th
dump of each run is the same game frame until an input lands on a different frame, so the check counts the leading
dumps where L == mono. It fails if L differs from mono while R (the live pass) still matches it. Use `StereoDump=1`
and `first_battle_vblank.json`: in `pace=game` a battle runs catch-up steps whenever its frame rate leaves
[14, 15], and those steps don't fall on the same frames in two runs.

## Not verified

- Hardware: the doubled `gpu_ms`, the texture-cache clear before the second sampling of the supersample target
  (Azahar doesn't model the cache), and citro3d disabling depth access for the top target without a depth buffer
  (the bottom target is the precedent).
- The hazard counter has never fired, and render-to-texture has never run in a stereo frame. `transition_first_battle`
  counts 0 render-target switches in the whole run (`rt_switches` in every mode, and `rt=0` in the STEREO lines):
  the swirl reads the screen back with `gfxn_readback` instead, and its frames don't ask for stereo.
- **Which eye Azahar shows.** With `Layout/mono_render_option=1` Azahar's window and screenshots show a correct
  battle image in stereo frames, but at zero disparity L == R, so that run can't tell the right buffer from the left.
  5b's disparity makes the check meaningful.
- **Field stereo** has never drawn a frame (the late hook above), so L == R in fields is unchecked.
- The forced clear has never fired. Every stereo battle frame in the Azahar runs started with a clear (`forced
  clears 0`), although Stage 5.0 counted 81 battle frames that start with a draw. Those frames may come from code
  that runs before the battle module asks for stereo, or from outside `Battle_ModuleFrame`.
- **L == mono across runs covers only the first few frames.** Even in `pace=vblank` with every vblank kept, two
  runs of `first_battle_vblank` draw the same battle frames for only 6 to 14 frames. After that, R (the live pass,
  drawn by the mono code) stops matching the mono run too, so the game itself has diverged; stereo is not the cause.
  Within a run, R is drawn exactly as a mono frame is, and the counters show that no stereo-only step (forced clear,
  mono fallback) ran. So L == R stands in for L == mono. A per-frame game-state key in the `STEREO` line would let
  the check match frames across runs.

## Stage 5a results (Azahar, 2026-12-12)

| check | result |
|---|---|
| L == R, `first_battle` (StereoDump=4) and `first_battle_vblank` (StereoDump=1) | 117 and 485 dumps, `diffpx` 0 in all; overflow, hazard and late at 0; at most 108 record entries per frame |
| slider at 0 | no stereo frames and no record entries; in the matched frames L is the same as with stereo off (14 of 14); 14.96 fps in `pace=vblank` battles |
| cost, `pace=vblank` battle (PERF_DETAIL) | `stereo_ms` 0.88; render 3.04 ms against 2.24 with stereo off; still 14.96 fps; command buffer at most 70-79 KB per frame |
| exit | `quit_title` passes `exit_check`; `quit_menu` logs `shell: Quit opens the HOME Menu` (Azahar has no HOME Menu to close) |
| quit in a stereo battle | `quit_battle` (slider 100): the quit lands 8 s into the battle, in a stereo frame (41 dumps, all L == R); `shutdown: complete`, `exit_check` passes |
| command buffer guard | a 64 KiB command buffer (`-DGFX_CMDBUF_BYTES=0x10000`), `first_battle` at slider 100: the scenario passes, 325 frames go mono through the guard, 193 stay stereo (L == R in all 48 stereo dumps), at most 60,352 bytes of commands. The same build with the guard taken out panics (`svcBreak`) on its 5th stereo frame |
| L == R, rerun of the failed `first_battle` gate run | 113 of 113 dumps L == R; overflow, hazard, late and the guard at 0; at most 96 record entries; 78,600 bytes of commands at most |
| render-to-texture | `transition_first_battle` (run without its `burst_start`/`burst_stop` steps, which `tools/azahar_run.py` doesn't know): 0 render-target switches in the whole run, hazard 0, 55 dumps L == R |
| field, `StereoField=1` (`to_md1_1`) | no field frame becomes stereo: `late` 2939 (the hook comes after the field's first draw). Battle frames in the same run: 503, all 125 dumps L == R, 87,624 bytes of commands at most |
| slider at 0, `to_md1_1` and `perf_first_battle` | no stereo frames and no record entries. Both scenarios run in `pace=game`, so frames match across runs only briefly: `to_md1_1` matches 3 leading dumps (L the same as with stereo off), `perf_first_battle` none (its dumps fall on other frame numbers). Within a run, a slider-0 frame takes the mono path (no record, no replay) |

The first replay drew every recorded draw from the first draw's vertex buffer. `C3D_GetBufInfo()` marks the buffer
configuration dirty, and the replay called it only once, before its loop. That left one smeared gradient in the
left eye. `tools/stereo_check.py` failed that build (L != R in all 112 dumps) and passes the fixed one.
