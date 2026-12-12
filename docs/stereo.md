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
  models sit at 0.89-0.99. 5b has to sort out that depth conflict first.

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

**Frames that go mono.** Two cases make a stereo frame resolve only the live image, to the left target:
- **overflow:** the record is full. The frame goes mono and the counter goes up;
- **hazard:** a render-to-texture draw writes a texture that a recorded draw already sampled in the same frame. The
  replay would see the new pixels, so the frame goes mono.

Both counters must read 0.

**Forced clear.** Both passes must start from the same image. A stereo frame whose first base event is a draw
gets a colour and depth clear (black, far) first, recorded like any clear. 5.0 counted 81 such frames in the first
battle; field frames all start with a clear.

The counters are logged when a stretch of stereo frames ends (`gfx: stereo frames end: ...`): stereo frames, record
entries (and the largest frame), overflow, hazard, late, forced clears, and the command-buffer high water mark.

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
STEREO f=<frame> stereo=<0|1> slider=<0..100> diffpx=<pixels where L != R> hashL=<fnv64> hashR=<fnv64> frames=... overflow=... hazard=... late=... forced=... maxentries=...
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
- The hazard counter has never fired, because no scenario renders to a texture during a battle frame.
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

The first replay drew every recorded draw from the first draw's vertex buffer. `C3D_GetBufInfo()` marks the buffer
configuration dirty, and the replay called it only once, before its loop. That left one smeared gradient in the
left eye. `tools/stereo_check.py` failed that build (L != R in all 112 dumps) and passes the fixed one.
