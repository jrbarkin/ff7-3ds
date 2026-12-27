# Backlog

Observed issues and requests waiting for a work wave. Each entry states the symptom, the likely cause (unverified), and a deterministic check to add with the fix (see "Verification principle" in docs/port-plan.md).

## Game data tables from the player's file (issue #4)

The data arrays of 5 bytes or more were removed from the built sources, including the numbers in tables that mix them
with pointers; the port reads them at start from `data/exe/ff7_en`. After a new decomp import: build, run
`tools/exe_data.py table`, build again, then `tools/exe_data.py left`. This repository's history starts with
0.1.0-alpha.5; earlier versions (alpha.1 to alpha.4) carried the data ([provenance](provenance.md)). Open:

- Still in `game/`: single constants and arrays of 4 bytes or less (about 1,700 non-zero bytes), and short numeric
  tables (under 32 numbers each, about 240 numbers in all) in files that are not built or that nothing uses, which
  `left` does not see because it reads the built program.
- Also still there: local tables that a function builds itself and that `ff7_en` does not hold in its data sections,
  such as two animation tables of 36 numbers in `condor_effects_hits_damage.cpp`. `left` lists a function's constants
  only when the exe's data sections hold them (it found five such tables in the submarine's start-up).
- The strings left are resource file names and short names, and the sound driver's error messages.
- Numbers written as statements in function bodies (screen layouts and the like) are the decompiled code itself and
  stay. `publication_scan.py` allows the files with long runs of them by name (`ALLOW_RUNS`).
- The generated table has one CRC32 per array, which tells 32 bits about it: for a short or sparse array (1,461 of
  3,733 have 4 or fewer non-zero bytes) a search could recover the values. The error screen names no table, so one
  checksum over all of them would lose nothing and close this (not done; a decision for the owner).
- On a New 3DS a start with the file loads the tables in 0.9 s. Not yet seen on a console: a start without the file
  (the error screen must appear).

## Graphics track status (2026-12-13, after alpha.4)

- **Pacing (the real cause of slowness):** Stage 0 measurement and Stage 1's pacer are on main. `pace=vblank`
  (ZL+ZR+SELECT, or registry `Pace`) locks frames to the vblank grid: Azahar fields 29.92 fps, battles 14.96, menus
  59.83, game time exact even with injected overruns (`pacing_check.py --steps`). The default since alpha.4, after a
  hardware A/B on a New 3DS (battles 14.07 -> 14.96 fps, fields 29.92); `pace=game` with ZL+ZR+SELECT or registry
  `Pace` 0. A game-clock variant (an experiment that was not merged) had reached 15.0/30.0/59.8 fps
  on a New 3DS (test9). The battle swirl and the boot logos have no working limiter in the original game and keep
  the vblank wait.
- **Movies:** the direct RGB565 upload is on main (43.8 -> 2.1 ms per frame in Azahar, 0 skipped frames).
- **Full screen (Stage 2):** deferred by the owner: native wide only, and it needs many workarounds (about 13
  battle and summon effect fixes, the world map, the swirl capture, off-edge actors in fields).
- **Bottom-screen redraw (Stage 3):** not needed: hardware present time is under 1 ms.
- **Battle HUD on the bottom screen (Stage 4):** needs the owner's approval.
- **Stereo (Stage 5):** shipped in alpha.4, on by default in battles (registry `Stereo` 0 turns it off; fields
  only with `StereoField` 1): battles have depth with the 3D slider, menus,
  HUD, damage numbers and fades stay flat (docs/stereo.md). Fields are next: the 5.0 trace's "two tile depths" was a
  measurement artifact (0.01 bins and a classification rule). Layer-2 tiles carry their own projected depth on the
  models' z scale and our path already uses it; layer 1 (the painted base) sits at the backdrop. The field hook must
  move before the first draw (it latches late today).
- **Old 3DS:** `make O3DS_TEST=1 cia` runs a New 3DS in its Old 3DS mode (268 MHz, no L2, 80 MB). Projected from
  calibrated emulator runs: battles about 15 fps, fields 20-28 of 30, movies 15 after the upload fix. Needs a
  session with that build; the GPU-side vertex transform is the next lever for fields if it falls short.
- **60 fps:** skipped by the owner (interpolation is a large project).
- **Field stereo, next release:** (owner, 2026-12-12) after the walkmesh floor depth (in progress):
  - link cut-out tiles to the rest of their object (the "floating square of the train"): region growing from each
    layer-2 tile into the base layer by colour and edges, or a monocular depth estimate (e.g. Depth Anything) run by
    the PC builder on the player's own files, calibrated to the walkmesh and layer-2 depths, drawn as a warped
    backdrop mesh. Nothing derived from the game is distributed;
  - a PC 3D viewer the builder writes from the player's files (anaglyph or an interactive view), to tune field depth
    without the console. It shows the depth the data already has (walkmesh, layer-2 tile depths, the models) and our
    extrapolations for the pre-rendered backgrounds as separate, switchable layers, so the two can be compared.
    **Built (2026-12-12):** `tools/scene_viewer.py` and the GFX_TRACE `SceneDump` capture (docs/stereo.md "PC 3D
    viewer"), from a trace build's run for now, not yet from the builder. The background depth estimate and the
    cut-out linking will add their layers to it.
- **Old 3DS (measured 2026-12-12, New 3DS in its Old 3DS mode, old pacing):** fields 16-21 fps, battles 12, movies
  15. Per field frame: CPU geometry + the D3D translation 16 ms, resolve and vertex flush 6.6 ms, double pacer 9.6
  ms. The vblank pacer should bring battles to 15 (32 ms of slack); fields need the GPU path: model transforms in
  the vertex shader, a direct driver path past the D3D objects, and finding why resolve plus flush costs 7-12 ms.
- **Fixed in alpha.5 (GitHub issue #6):** the HOME Menu panic after pressing HOME (the HOME Menu's own svcBreak).
  Measured on the console: its open of `gamecoin.dat` failed with `0xD860466C` (FS module out of resource) while we
  held 12 to 15 SD files open. All are now closed across every suspend, and at most 4 read-only ones are open while
  playing (docs/architecture.md "Suspend"). Alpha.4 called this fixed by parking the DSP threads: that was not the
  cause (its 5 good HOME presses on a New 3DS did not show it gone). On a New 3DS with a custom theme (2026-12-26):
  about 110 HOME presses without a crash (logos, title, opening movie, first station, one in a battle), and HOME then
  Close. Still to try on a console: sleep, HOME while saving, other models. Not measured: what a reopen costs, and
  whether movies and music stay smooth.
- **Sharp top-screen UI (proposed 2026-12-13, not started; needs the owner's go):** the Mode 2 UI draws 24-pixel glyph cells
  1:1 at 640x480, halved on screen, and the menu module spaces letters at 1.67x (fractional positions). The
  registry `Graphics\Mode` (GetUiScalingMode, 47 call sites) selects the game's low-res UI instead: the 12-pixel
  font and window frames the bottom screen uses. Plan: map the call sites (UI versus software-renderer-only), a
  glyph checker on top-screen captures as the baseline and test, then the low-res UI on the top screen at whole
  pixels with no filtering, the scene unchanged.

## From the owner's first live play-through (2026-12-05)

**Status (v0.1.0-alpha.1): all four items below are fixed in Azahar, each with a deterministic check** (the quiet
cinematic UI: `tools/ui_layouts_check.py`; dialogue text: `tools/text_glyph_check.py` and the PC reference
comparison; the swirl: `tools/transition_check.py`; the black bar: `tools/scroll_check.py`). The entries stay as the
record of the symptoms and the checks.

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
     tools/detector_fixtures.py (alpha.2, fix1 and fix2 with Braver).
  2. Keep fixing at choke points, guided by `align_report.py`.
  3. Done (2026-12-07): the SEMCHECK=1 variant and the release DIV0 hook. On the regression and the new scenarios
     the only site was the amptoanm shift, now fixed. Float-to-int casts and division by zero haven't fired yet;
     wider coverage may change that.
  4. An on-console alignment-fault fixup handler as a safety net. Luma dispatches user exception handlers; the main
     thread's handler is the default; save the VFP registers first. Measure the cost per fault.
  5. Coverage: Braver, a Potion and Ice (battle_limit_braver.json) and Mako Reactor 1 as far as md1_2 are done.
     Next: summons and enemy skills, and many more fields (see "From the pre-hardware sweep").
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

- Done: the companion UI's windows use the game's own 4-corner window colours (g_MenuCornerColor), so they shade like
  the game's. Checked by `tools/ui_gradient_check.py`. Open: the top-left green of those globals is 0 after NEW GAME
  while g_FieldWindowColours keeps 0x58; find out which the PC shows.
- Done: "Machine Gun", the M touching the a, in the battle message window. Checked by
  `text_glyph_check.py --gaps`. The 1x viewport branch was not changed.

- Done: the companion UI uses the game's menu font, palette colours, hand cursor and gauge colours (ui_gamegfx.c,
  `tools/ui_font_check.py`).
- Done: the PC's bar styles (HP/MP underlines with current/max; LMT boxed gauge, 0 of 156 pixels different
  from the HUD's LIMIT box), the M/W/m/w advance, frames from the btl_win tiles, the game's 6 px inset, no squeezed
  text, and the title page naming the game once.
  - Open: the hand cursor is dropped on tabs whose label doesn't fit beside it (e.g. "Items").
  - Open: not yet seen in a capture: the blinking full-limit box, the world-map panel, Old 3DS L2/R2 buttons.
  - Idea: an option to move the battle HUD to the bottom screen (the owner, 2026-12-07). ff9-3ds and the Android FF7
    recomp both moved it; Chrono Trigger DS made it an option. Keep the target hand and damage numbers on top;
    touch must never be the only path. A read-only Opus design spike first: route the game's own HUD draws vs
    rebuild natively.

## From the fourth New 3DS run (2026-12-07, a test build)

- Confirmed on hardware: Braver, Ice (the Magic-menu fix), Big Shot, the reactor up to the Guard Scorpion, saving.
- Fixed: the HOME then Close freeze (no GPU waits at shutdown, gpu_guard.h), confirmed on hardware with test5; the
  "Opening" flash during battle transitions.
- Open:
  - **Battle loads take 3 s, and 8 s or more for the reactor battles and the Guard Scorpion,** with music stutter.
    The game thread loads and starves the music. Profile the SD reads and decompression with the perf log.
  - **Saving takes about 6 s.** File writes go straight through pfd_write; buffer them.
  - **The perf-marker chord L+R+SELECT also reaches the game,** where SELECT toggles FF7's field pointer (the hand
    over Cloud). The chord should consume SELECT.
  - **Performance:** fields 26.6 fps, battles 14.0 fps (game 56.9 ms per frame); see the graphics stack track.
  - Fixed after this run: Menu > Quit froze on the "return to Windows?" question (its own loop never read the
    buttons or ran APT). Quit now opens the HOME Menu instead (owner decision); quit_menu.json checks it, and the
    unpolled-input assert catches any other loop like that one. Still to confirm on hardware.

## Graphics rewrite, Phase 0: where the frame goes (2026-12-07, PERF_DETAIL, Azahar)

| context | frame | logic | gte | d3d | driver | tex | render | wait |
|---|---|---|---|---|---|---|---|---|
| field | 39.9 | 19.1 | 2.3 | 1.3 | 2.5 | 0.6 | 4.4 | 9.5 |
| battle | 76.3 | 54.4 | 0.8 | 1.5 | 2.1 | 0.8 | 6.8 | 9.9 |

All values are mean ms per frame.

**Correction (2026-12-07, after the logic split and the Phase 1 design review): the game's own logic does NOT
dominate.** Most of "logic" is the game's frame limiter busy-waiting (Azahar: battle 50 ms, field 16.5 ms per frame);
steady battle logic is about 3 ms and field logic about 1.5 ms. (The earlier "10.5 ms battle rest" was one 4.8 s load
frame averaged in.) The slowness is pacing: frame time = the game's target + the port's present (end scene,
bottom-screen UI, `C3D_FrameEnd`), which runs after the limiter window closes. The release-build hardware logs fit
this to a median 0.06 ms (test4: fields 36.1 = 33.3 + 2.5, battles 70.7 = 66.7 + 4.0), so the game clock runs at
89-94% of PC speed. Time saved inside the window (d3d, driver, gte) only turns into more spin. Fix in progress:
one pacer, `pace=vblank` (Stage 1, [frame pacing](performance-logging.md#frame-pacing-stage-1-pacegamevblank)):
in Azahar fields 29.92 fps, battles 14.95 and menus 59.8, every steady frame on its vblank count. Off by default
(ZL+ZR+SELECT switches it) until a hardware A/B session confirms it. The original reading
follows. The graphics stack (d3d, driver, tex, render
and the hooked GTE work) is about 9 of 40 ms in fields and about 11 of 76 ms in battles, so a rewrite alone can
win at most about 25% in fields and 15% in battles. The battle "logic" (54 ms) probably hides GTE-style math in
battle effects that the coarse hooks don't reach. Next:
- a hardware session with the PERF_DETAIL build (Azahar's split may not match the console);
- a finer split of battle logic before committing to the graphics rewrite for speed.

Full screen, the HUD option and stereo still need graphics work as features.

## From the pre-hardware sweep (2026-12-07)

Fixed:
- A battle Magic-menu data abort, and two minigame call sites, from prototypes that disagree in the ARM hard-float
  ABI. `tools/proto_abi_check.py` is now a CI gate. SetPerspective (snowboard, submarine) and AnimPlacement_SetScale
  (highway) haven't been run: no scenario reaches those minigames.
- The battle animation bit reader (amptoanm.cpp) now uses the PC's x86 shift semantics (`port/include/x86_semantics.h`).
- prepare_sd copies only the archives the game opens: 1.2 GB without movies instead of 1.8 GB.

Open:
- The companion UI's battle LMT bar reads the savemap's limitBar, which isn't updated during a battle; read the live
  gauge (g_MenuPartyStats), as the top-screen HUD does.
- Coverage:
  - a field position and gateway reader for scenarios (`g_FieldEntityState[i]` +0xC, `g_pFieldScrollBounds` +0x38);
  - a save generator (pyff7's save module, GPL-3.0, can repack slots with checksums) to start scenarios further in;
  - scenarios for the snowboard, submarine and highway minigames, to run their ABI fixes.
- `capture_save` should record the field position as Savemap_CaptureFieldEntryPoint does.
- `--lang` other than en isn't supported: the port reads lang-en and the `_us` archives. Make the builder refuse
  other languages, or support them. `png/` is never opened (3.6 MB).
- lmd.cpp's Pfile_LoadRsdTexture hidden-pointer prototype works only because GCC returns the pointer in r0.
- In md1_1, near Barret, Cloud walks off the top of the screen. Compare with the PC.
- Placeholder DA entries in the battle animation banks read past their 4-byte body (on the PC too).

## Performance track (main)

Graphics currently go decomp D3D5 renderer → port/3ds/gfx_com.cpp (native implementations of the decomp's DirectDraw/Direct3D interfaces) → gfx_c3d.cpp (Citro3D) → PICA200. Native, but a translation layer. Phase 0 and 1 (2026-12-07/08) showed this layer is not what limits speed on a New 3DS: its cost sits inside the game's limiter window and turns into waiting, and with the pacer the console idles most of each frame (fields about 20 of 33 ms, battles 55 of 67). The items below buy headroom, which matters for the Old 3DS (fields) and for stereo; take them in that order of need, with hardware numbers:
1. Collapse the layer: implement the engine's driver ops table directly on Citro3D (as FFNx does on PC) and drop the D3D5 object emulation and virtual-call indirection.
2. Move work to the GPU: model/view/projection transforms in a PICA vertex shader; texture tiling with GX display transfer. (The 44 ms movie upload is already fixed on the CPU: the direct RGB565 upload, 2.1 ms.)
3. Converted-texture caching, with hot textures in VRAM.
4. Use the New 3DS extra core for movie and music decode.
5. Compiler: LTO and profile-guided tuning, within the correctness flags (-fno-toplevel-reorder and the others).
Every step gates on a GFX_TRACE/frame_compare pixel-identity check against the current renderer, and on perf_report --compare showing the gain. Azahar ticks serve as a relative signal until hardware sessions exist.

## Stereoscopic 3D (battles shipped in alpha.4): the original design notes

Design it into the performance track's graphics stack from the start rather than retrofit it. When it's time, a dedicated Opus agent researches and designs the best 3DS-specific approach: PICA stereo rendering, slider behaviour, per-model versus per-layer depth, and the comfort limits of the 3DS parallax barrier. The notes below are only starting points:
- One simulation step, one recorded draw list, replayed to the left and right eye targets (the same immutable snapshot for both eyes); osGet3DSliderState() scales the eye separation; slider 0, or a 2DS, renders mono with no cost.
- 3D models (field characters, battle, world map): per-eye off-axis projection. No GPU-side transform rewrite is needed: every vertex reaches the shader as (x*w, y*w, z*w, w) (`gfx_com.cpp` `draw()`), so an eye shift folds into the projection uniform (`gfx_c3d.cpp`); the CPU transform runs once.
- Field backgrounds: pre-rendered tiles carry depth (FF7 sorts models against tile z), so assign per-layer or per-tile parallax for a "pop-up book" depth, tuned against the models' depth.
- Movies, dialogue windows, menus and text at the screen plane (zero parallax) for readability; the battle HUD at the screen plane.
- Compatible with the supersampled 640x480 target (render the target per eye); the 800x240 wide mode is not (wide and stereo are mutually exclusive).
- Check: per-eye frames differ only by the expected disparity (models horizontally offset, text identical); with the slider at 0 the eyes are byte-identical; perf_report shows GPU-only cost growth.

## Not yet confirmed on a console (after alpha.5)

- Sleep mode, and HOME while the game is saving.
- The summons, Fort Condor, the submarine game and the wind music, by eye or ear. The memory layout fixes in alpha.5
  are checked by `tools/bounds_check.py` and in Azahar only for these.
- A start without `data/exe/ff7_en` (the error screen), and any console other than the New 3DS.

## Carried over

- Perf logging overhead rose from 0.026 to 0.092 ms per frame (Azahar) after the review fixes; still under the 0.1 ms budget, but find what grew (SD-timing atomics, per-frame context reads?) and bring it back down. The optional Perf tab in the companion UI wasn't built. The build id is __DATE__/__TIME__ of perf_log.c; move it to a Makefile-generated id. In battle, L+R+SELECT also triggers flee (L+R); prefer the Mark touch button there.

- Movie texture upload: done 2026-12-11. A 16-bit RGB565 source loaded into an RGB565 texture with no colour key is tiled straight from its rows (`gfxn_tex_set_rgb565`, `port/3ds/tex_tile.h`) instead of going through ARGB. In Azahar the upload fell from 43.8 to 2.1 ms per frame and `opening` skipped no frames (141 before); the bytes match the old path (`tools/tex_tile_test.c`, and an `UPLOAD_VERIFY` build over a whole movie). The old upload took about 5 ms on a New 3DS (2026-12-06 session). Left: read the `texture upload` figure from `ff7.log` on a New 3DS and on an Old 3DS (`make O3DS_TEST=1 cia`). See [movies](movies.md).
- ui_text_check.py bands only fit the Opening layout; make them layout-aware.
- Remaining (float,float) Gfx_SetBlendFactorPair casts that afix6 listed (stardust_ray, summon_ramuh, ungarmax, vahamut0).
- The afix1 note: Gfx_BeginSceneCall returning void, needing a g_drv.cpp/graphics.h change.
- PC harness: a draw-call hook on the PC side so call streams can be diffed against GFX_TRACE.
- Hot reload: a dev netload or redeploy listener, log streaming over 3dslink, and a debug boot argument to jump to a field.
