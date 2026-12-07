# Backlog

Observed issues and requests waiting for a work wave. Each entry states the symptom, the likely cause (unverified), and a deterministic check to add with the fix (see "Verification principle" in docs/port-plan.md).

## From the owner's first live play-through (2026-12-05, build 76c0159)

**Status (v0.1.0-alpha.1): all four items below are fixed in Azahar, each with a deterministic check** (the quiet
cinematic UI: `tools/ui_layouts_check.py`; dialogue text: `tools/text_glyph_check.py` and the PC reference
comparison; the swirl: `tools/transition_check.py`; the black bar: `tools/scroll_check.py`). None has been seen on a
real console yet. The entries stay as the record of the symptoms and the checks.

- **Companion UI shows the party ("Ex-SOLDIER") during the opening movie.** FF7 gives Cloud the placeholder name Ex-SOLDIER in the new-game savemap until the naming screen, and the UI shows the party whenever the savemap looks valid. It should also not draw its full panels during FMVs at all: the owner finds it breaks the mood. Desired: a quiet cinematic state (dark or blank, maybe a minimal title) while a movie plays, and no party before the game has really started. Check: with the state reader, assert the UI is in cinematic mode whenever the movie player is active, and that the bottom crop's mean luminance is near black during movies.
- **Dialogue text looks off** ("C'mon newcomer", the first field's dialogue box). Probably glyph advance/kerning or sampling at 320x240 even after supersampling (see also the title's 'NEWGAME' spacing). Check: compare the dialogue-box crop with a PC reference at the same text state. Glyph run positions (column histogram of ink) should match the PC's scaled positions within a pixel.
- **Battle transition (the swirl into battle) doesn't play.** Retail captures the current frame into a texture and swirls it. The capture or readback or render-to-texture path is probably still incomplete for this effect (earlier stub: 'framebuffer readback gives black/opaque'). Check: on transition frames, the top screen should correlate with a rotated or scaled copy of the last field frame, not be blank; plus a trace assertion that the capture texture isn't uniform.

- **A black bar appears and lags while running around a field** (owner, live Azahar session). Seems to trail the scroll, as if rendering can't keep up. Not yet reproduced. Hypotheses, in order:
  (1) the field background (2D tile layers) is positioned with the previous frame's scroll or camera while the 3D models use the current one, so newly exposed tiles appear a frame or more late;
  (2) tile-visibility culling uses a stale scroll and skips tiles at the leading edge;
  (3) the 640x480 supersample target and the field's display offset or scissor don't line up while scrolling, leaving an uncovered strip;
  (4) palette or texture conversion of newly visible pages is deferred (per-palette textures were added earlier), and drawn untextured or black until ready.
  Repro: a scenario that runs (B + direction) across md1stin, capturing top-screen frames every 100 ms. Check: per-frame count of black rows and columns inside the field's background bounds (should be 0 where the PC shows background), plus a GFX_TRACE assertion that every visible tile is drawn in the frame its scroll position becomes valid.

## From the first New 3DS runs (2026-12-06, alpha.2 and fixes, CIA through FBI)

Fixed:
- A kernel panic at boot inside the FS module: a write of 4 bytes from NULL (the .P mesh files). It's in the
  port's file layer, and `azahar_log_check.py` now catches it.
- Alignment faults at the start of a battle and on Braver, in the GTE math helpers (psx.cpp). The helpers now use memcpy on
  their int side.

Open:
- **x86-to-ARM semantics, as a class.** Plan, from the research on 2026-12-06:
  1. Done (2026-12-07): tools/azahar-strict, a dynarmic patch that logs ALIGNFAULT with the exact pc. It
     reproduces the console's fault on fix1, and the harness uses it by default. Detector fixtures:
     tools/detector_fixtures.py.
  2. Keep fixing at choke points, guided by `align_report.py`.
  3. UBSan `shift`, `float-cast-overflow` and `integer-divide-by-zero` with our own handlers, plus a logging
     `__aeabi_idiv0` that can ship in release. The PC's `_ftol` wraps out-of-range floats where VFP saturates.
  4. An on-console alignment-fault fixup handler as a safety net. Luma dispatches user exception handlers; the main
     thread's handler is the default; save the VFP registers first. Measure the cost per fault.
  5. Coverage scenarios for limit breaks, summons and enemy skills, and visits to many fields. First: a Braver
     scenario (fill Cloud's limit gauge over the GDB stub in the 2nd battle). It becomes the fix2 detector fixture
     (the console faulted at pc 0x003E3120 in TransformVectorToInt32; the fix2 .3dsx and ELF are in
     ~/.local/share/ff7-3ds/fixtures).
- The guards in the opening (movie with 3D models over it) vanish and reappear on hardware. The movie itself holds 15 fps
  (5–9 ms decode, about 5 ms upload), with some seconds at 13–14 frames; the models follow the movie's frame number.
  Check: compare the model positions per movie frame between Azahar and hardware.
- The owner saw a black border on the top screen: the 40 px pillarbox each side, and the bottom strip in fields
  (320x224). Waiting for the owner to confirm; a fill or zoom option is possible.
- Fields run at about 28.5 fps on a New 3DS (budget 33.3 ms; game logic about 24 ms per frame). Peak heap 17 MB; linear
  memory free never under 23 MB.
- `prepare_sd.py` copies every language's archives (fflevel/gflevel/sflevel/jfleve and the fr/gm/sp/ja
  menu and disc archives, about 0.55 GB) that an English build never opens. Copy only the chosen language.
- `first_battle.json` is timing-sensitive when several emulators share the CPU: the battle isn't always won before
  the 60 s wait for the field. Wait on battle-end log lines rather than a fixed number of A presses.

## Owner requests (2026-12-07)

- **Companion UI window gradient.** Recreate the game's menu-window gradient in the bottom-screen UI, running
  left to right instead of top to bottom, with the game's colours.
  - Today `port/3ds/ui_draw.c` draws a top-to-bottom gradient in the Android companion's colours (0xFF2B4BA8 to
    0xFF0B1A4E).
  - The game keeps its window colours as four RGB corners in the savemap (`windowColors[0xc]`, savemap.h +0x48),
    which the player can change in the Config menu. Read them live and pass left/right colours to
    `C2D_DrawRectangle` (tl, tr, bl, br = L, R, L, R), so the UI follows the player's setting.
  - Check: sample the panel's left and right edge pixels against the savemap corners.
- **"Machine Gun": the M touches the a** in the battle message window. Visible in the README's
  docs/media/3ds-battle.png (alpha.1) and still in the fix3 build (runs/fix3b-battle/top-battle-start.png).
  The 2026-12-05 text fix narrowed M/W/m/w and matched the PC's menu advance rounding; the battle message path
  probably advances M by less than its drawn width. Compare against a PC capture of the same window.
  - Check: a glyph-gap test that fails when adjacent glyph boxes touch in a rendered line (extend
    text_glyph_check).
  - After the fix, refresh the README picture (tools/readme_media.py).

## Performance track (main)

Graphics currently go decomp D3D5 renderer → port/3ds/gfx_com.cpp (native implementations of the decomp's DirectDraw/Direct3D interfaces) → gfx_c3d.cpp (Citro3D) → PICA200. Native, but a translation layer. In priority order once hardware numbers exist; items 1-3 pay off regardless of measurements:
1. Collapse the layer: implement the engine's driver ops table directly on Citro3D (as FFNx does on PC) and drop the D3D5 object emulation and virtual-call indirection.
2. Move work to the GPU: model/view/projection transforms in a PICA vertex shader; texture tiling with GX display transfer; fixes the 44 ms movie upload.
3. Converted-texture caching, with hot textures in VRAM.
4. Use the New 3DS extra core for movie and music decode.
5. Compiler: LTO and profile-guided tuning, within the correctness flags (-fno-toplevel-reorder and the others).
Every step gates on a GFX_TRACE/frame_compare pixel-identity check against the current renderer, and on perf_report --compare showing the gain. Azahar ticks serve as a relative signal until hardware sessions exist.

## Stereoscopic 3D (ROADMAP: planned): a requirement for the native graphics stack design

Design it into the performance track's graphics stack from the start rather than retrofit it. When it's time, a dedicated Opus agent researches and designs the best 3DS-specific approach: PICA stereo rendering, slider behaviour, per-model versus per-layer depth, and the comfort limits of the 3DS parallax barrier. The notes below are only starting points:
- One simulation step, one recorded draw list, replayed to the left and right eye targets (the same immutable snapshot for both eyes); osGet3DSliderState() scales the eye separation; slider 0, or a 2DS, renders mono with no cost.
- 3D models (field characters, battle, world map): per-eye off-axis projection. Needs the GPU-side transforms (performance item 2); doing CPU transforms twice would double the CPU cost.
- Field backgrounds: pre-rendered tiles carry depth (FF7 sorts models against tile z), so assign per-layer or per-tile parallax for a "pop-up book" depth, tuned against the models' depth.
- Movies, dialogue windows, menus and text at the screen plane (zero parallax) for readability; the battle HUD at the screen plane.
- Compatible with the supersampled 640x480 target (render the target per eye); the 800x240 wide mode is not (wide and stereo are mutually exclusive).
- Check: per-eye frames differ only by the expected disparity (models horizontally offset, text identical); with the slider at 0 the eyes are byte-identical; perf_report shows GPU-only cost growth.

## Carried over

- Perf logging overhead rose from 0.026 to 0.092 ms per frame (Azahar) after the review fixes; still under the 0.1 ms budget, but find what grew (SD-timing atomics, per-frame context reads?) and bring it back down. The optional Perf tab in the companion UI wasn't built. The build id is __DATE__/__TIME__ of perf_log.c; move it to a Makefile-generated id. In battle, L+R+SELECT also triggers flee (L+R); prefer the Mark touch button there.

- Movie upload costs about 44 ms per frame in Azahar, but only about 5 ms on a New 3DS (2026-12-06 session). Still worth an RGB565 tiled fast path in NSurface::convert or GX display transfer.
- ui_text_check.py bands only fit the Opening layout; make them layout-aware.
- Remaining (float,float) Gfx_SetBlendFactorPair casts that afix6 listed (stardust_ray, summon_ramuh, ungarmax, vahamut0).
- The afix1 note: Gfx_BeginSceneCall returning void, needing a g_drv.cpp/graphics.h change.
- PC harness: a draw-call hook on the PC side so call streams can be diffed against GFX_TRACE.
- Hot reload: a dev netload or redeploy listener, log streaming over 3dslink, and a debug boot argument to jump to a field.
