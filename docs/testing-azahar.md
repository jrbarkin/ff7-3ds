# Testing in Azahar

Tools: `tools/azahar_run.py` (launch, screens, input, scenarios, GDB), `tools/frame_compare.py`
(PC reference comparison), `tools/azahar_boot.sh` (the older shell boot script), `tools/azahar_log_check.py`
and `tools/align_report.py` (failures the emulator forgives but a real 3DS doesn't, see below).
Python 3 stdlib plus Pillow; `import` (ImageMagick) for X screenshots; libX11/libXtst for input.

## Launch and isolation

`AzaharRun` makes a reflinked copy of the profile template
(`~/.local/share/ff7-3ds/azahar-profile`, never modified), starts a private Xvfb (`-displayfd`, free
display, 1280x1024) and Azahar fullscreen. Runs are safe in parallel: each run also gets its own reflinked copy of the SD data folder, because the game writes its primitive mesh bank (`*.P` files) into it at boot.

The profile is about 2 GB. The copy goes next to the template (`~/.local/share/ff7-3ds/run-tmp`,
override with `AZAHAR_RUN_TMP`) because that filesystem supports reflinks; copying into the
quota-limited tmpfs `/tmp` fails. `tools/azahar_boot.sh` now does the same. Xvfb and Azahar get a
per-run `TMPDIR` for the same reason (xkbcomp fails to start Xvfb when `/tmp` is full; Xvfb start is
also retried).

Environment: `AZAHAR_VALIDATION` (folder with `squashfs-root/AppRun` and `xvfb/`; if unset, the harness uses the
strict-alignment build in `~/.local/share/ff7-3ds/azahar-strict/dist/strict` when it exists, else the official
AppImage in `~/.local/share/ff7-3ds/azahar-validation`), `AZAHAR_PROFILE`,
`AZAHAR_LOG_FILTER` (default `*:Info Debug.Emulated:Debug`, so MEMDEBUG reports show up).

Outputs in the run folder: `top-NNN.png`/`bottom-NNN.png` (or `-<name>`), `ff7.log` (the game's
`plat_log`), `azahar_log.txt`, `texdump/` and `save/` if the game wrote them, `xvfb.log`,
`azahar.stdout`, `report.json`, `gdb-backtrace.txt` when requested.

The SD data folder must hold `exe/ff7_en` (in the template, `~/.local/share/ff7-3ds/sd-data/exe/ff7_en`): without
it the program stops at start, in every scenario and in `tools/ci_cia_azahar.py`. `tools/prepare_sd.py` puts it there,
and a console used for tests needs it too.

## Screens

The run profile's `qt-config.ini` gets a custom layout (`layout_option` 6, top 400x240 at 0,0,
bottom 320x240 at 40,240, linear filtering off) and a magenta background (`[Renderer] bg_*`).
Azahar draws the layout into a viewport cleared to magenta; the harness finds the viewport as the
bounding box of the magenta and crops the screens at the configured offsets, native 1:1 scale. It
checks the magenta margins around the screens and raises if the layout is not what it expects.
Observed on this build: the viewport on the 1280x1024 screen was 853x512 at (214,231), so the top
screen was at (214,231) and the bottom at (254,471); the crops are exact 400x240 and 320x240.

## Input

XTest key and mouse events through ctypes. Azahar's default keyboard profile (read from the template
`qt-config.ini`, `profiles\1\button_*`, Qt key code = ASCII upper case):

| 3DS | key | 3DS | key |
| --- | --- | --- | --- |
| A | a | D-pad up/down/left/right | t / g / f / h |
| B | s | Circle Pad | arrow keys (`CPAD_UP` ...) |
| X | z | L / R | q / w |
| Y | x | ZL / ZR | 1 / 2 |
| Start / Select | m / n | | |

Touch is a mouse click inside the bottom-screen rectangle (`tap(x, y)`, 320x240 coordinates).
Observed: pressing START during the credits logged `END OF CREDITS!!!`; the same run without input
did not. Touch was injected but no run observed a game reaction to it, since the credits ignore it.

## Scenarios

```
tools/azahar_run.py run ff7-3ds.3dsx OUTDIR --scenario tools/scenarios/credits_smoke.json
```

JSON: `{"steps": [...]}`, one operation per step, run in order, stopping at the first failure:

| step | meaning |
| --- | --- |
| `{"wait": 2.5}` | sleep |
| `{"wait_log": "regex", "timeout": 30}` | wait for the regex in `ff7.log`; fails on timeout |
| `{"press": "A"}` or `{"press": ["A","UP"], "seconds": 0.25}` | hold buttons then release (`hold` is an alias) |
| `{"tap": [x, y], "seconds": 0.25}` | touch the bottom screen |
| `{"screenshot": "name", "full": true}` | `top-name.png`, `bottom-name.png` (and `full-name.png`) |
| `{"read_state": ["module", "field_id"]}` | read decomp globals through the GDB stub; the values go into the step's `state` in `report.json` (see Game state) |
| `{"wait_state": {"module": "field"}, "timeout": 60}` | poll until every named reader has the value (string case-insensitive, ints/hex numeric, a list means any of); fails on timeout with the last values |
| `{"swkbd": {"text": "Zack", "button": "ok", "timeout": 60}}` | fill the 3DS keyboard dialog (Azahar's HLE software keyboard) and close it: finds the dialog window, raises and focuses it (Xvfb has no window manager), Ctrl+A, types `text` with XTest (omit `text` to leave it), then Return for `"ok"` or Tab+Space for `"default"` (the left button); waits for the window to close and for `SWKBD input dialog finished` in `azahar_log.txt`. The log's text and button go into the step's `swkbd` record. Fails on timeout, on a second window (a validation message) and when the typed and logged text differ. Take screenshots after it, not while the dialog is open. See [text-entry.md](text-entry.md) |

| `{"write_state": {"limit_gauge_0": 255, "hp_0": 600}}` | write decomp globals through the GDB stub (halt, `M` packets, read back, resume). Writers: `gil`, `hp_N`, `max_hp_N`, `limit_gauge_N` (instant), `limit_fill_N` (raises the goal; the battle loop fills the bar and sets limit-ready), `limit_level_N`, `limit_bar_N`, with N = party slot 0..2; raw form `{"raw": {"symbol", "offset", "hex", "deref"}}`. `azahar_state.py --list` shows writers and readers |
| `{"capture_save": {"slot": 0, "file": "save00.ff7", "keep": DIR}}` | write the running game's savemap as a PC-format save file (magic 0x06277371, 15 slots of 0x10F4 bytes, CRC16 as the game computes it). It does not yet record the field position the way the game's own save does, so a capture made right after NEW GAME loads at position 0,0 |

`report.json` has per-step `ok`, `error`, `match`, `files`, `t_start` and `duration`. Exit status is
non-zero if a step failed. Without `--scenario` the CLI runs for `--seconds` and takes a screenshot
every `--shot-every` seconds. Library use: `with AzaharRun(x, out) as run: run.wait_log(...);
run.press("A"); run.tap(160, 120); run.screenshot("name")`.

### Save files as starting points

FF7 save files are plain game data, so a save made with one build starts the current build's code at that point.
Emulator save states can't be used that way: they hold the old build's code too. `azahar_run.py run ...
--save-file PATH[=saveNN.ff7]` (repeatable; a folder installs every `*.ff7` in it), or a scenario
`{"save_files": [...], "steps": [...]}`, installs saves into the run's `sdmc:/3ds/ff7-3ds/save/` before boot.
`tools/scenarios/load_save_slot.json` then goes through the title's Continue to slot 1 and waits for the field.
Saves are kept outside git, in `~/.local/share/ff7-3ds/saves/` (for example `reactor1_md1_2/`, from the reactor1
scenarios).

Coverage scenarios so far:

- `battle_limit_braver.json`: fills Cloud's limit with `write_state`, then uses Braver, a Potion and Ice in the
  first battle (about 270 s).
- `battle_message.json`: the battle message window, for the glyph-gap check.
- `ui_gradient.json`: the main menu, for `ui_gradient_check.py`.
- `reactor1_01_first_battle_save.json`, `reactor1_02_to_md1_2.json` and `reactor1_03_load_md1_2.json`: boot into
  Mako Reactor 1's second screen, with a save.

Walking further by timed presses is the bottleneck. A position and gateway reader (`g_FieldEntityState[i]` +0xC,
`g_pFieldScrollBounds` +0x38) would let scenarios wait on places instead (backlog). Don't press A on a naming
screen before the `swkbd` step.

## Game state (no pixels)

`tools/azahar_state.py` reads decomp globals from the running emulator. A scenario containing a
`read_state` or `wait_state` step makes `azahar_run.py` start Azahar with the GDB stub (as for
backtraces; the two are mutually exclusive since the stub takes one client) and attach from Python
with a small GDB remote-protocol client, no gdb process. Symbols are parsed from
`build/target/ff7-3ds.elf` (override `--elf`), so build first and keep the ELF in step with the 3DSX.
Each read sends Ctrl-C, issues `m addr,len` packets and resumes: a few ms of emulated time. The same
works from the CLI against a stub that is already running: `tools/azahar_state.py --port N module menu`
(`--list` shows the readers).

Readers (groups in brackets expand to several): `module_id`/`module` (g_EngineGameMode and its
GameMode name, e.g. credits, title_menu, field), `module_frame_fn`/`module_frame` (activeModule.frame
callback address and symbol, e.g. `Menu_ModuleFrame`), `prev_module_id`, `field_id`
(g_FieldCurrentMapId), `field_name` (g_FieldCurrentMapName), `location_id`, `party` (gSavemap.party),
`gil`, `play_seconds`, `play_clock`, `story_progress`, `menu_module_id`, `menu_module_active`,
`menu_top_level_active`, `menu_overlay_active`, `menu_cursor` (g_MenuMainCursorIndex, not the title
menu cursor), `menu_new_game_chosen`, `menu_exit_requested`, `input_held`, `input_pressed`
(g_InputHeldMask/g_InputPressedMask), `frame_field`, `frame_menu`, `frame_battle`. Groups: `module`,
`menu`, `input`, `frames`, `save`, `field`, `names`, `all`. Name readers: `char_name_0`..`char_name_8` (12 glyph bytes of `gSavemap.chars[i].name`, decoded glyph+0x20, stopped by 0xFF), `chocobo_name` (6 bytes at +0xda4) and `name_entry_active`. To add one, add a `reader(...)` line (symbol,
offset, size, decoder).

Observed on this build (runs `state-2`): at the credits `module` is `credits`
(`Credits_ModuleFrame`); after START `wait_state {"module": "title_menu"}` succeeded, with
`module_frame` first `GameModeDispatcher_Frame` and then `Menu_ModuleFrame`, `menu_module_id` 16,
`menu_module_active` 1. Scenario `tools/scenarios/state_title.json` does this and then presses
DOWN and A. In that one run the game reached `module` field, `field_name` `md1stin\md1stin`,
`field_id` 116, `party` [0,255,255], `gil` 240. A second run of the same A press without the stub
(beacon scenario, press A only) did not reach the field, so that is not reproducible evidence: the
stub's halts change timing. Input masks read 0 in every sample, all taken after the button was released; I did not sample while holding.

The stub halts Azahar at launch, so state steps only work in runs started by the harness; the CPU
runs freely between reads.

### State beacon (optional, no stub)

`port/3ds/shell_beacon.c`, built only with `EXTRA_DEFS="-DSTATE_BEACON"`, logs one line when the
module, field id or menu state changes, e.g. `BEACON f=73 module=20:title_menu field=0 menu=16/1/1/0`
(menu = module id/active/overlay/new-game-chosen). `{"wait_log": "BEACON .* module=20:title_menu"}`
then waits for progress without the stub. PORT-STUB(state): `plat_state_beacon()` must be called once
per frame and nothing calls it yet; the hook is a `#ifdef STATE_BEACON` block calling it at the top of
`plat_input_poll()` in `port/3ds/input_3ds.c` (called once per game frame; `shell_yield_frame` is not,
it only runs while paused). Observed with that hook applied locally (run `state-5`,
`tools/scenarios/state_beacon.json`): credits at frame 1, `title_menu` at about frame 72, menu state
`16/1/1/0` one frame later.

## GDB backtraces (hangs)

```
tools/azahar_run.py run ff7-3ds.3dsx OUTDIR --gdb-backtrace 8 --seconds 30
```

Azahar is started with `[Debugging] use_gdbstub=true` and a free `gdbstub_port` (the keys are those
of the template profile). Emulation waits for a debugger, so the harness attaches `arm-none-eabi-gdb`
from the devkitARM container (`tools/dkp`, run with `DKP_NETWORK=host DKP_STDIN=1`; the default stays
`--network=none`) against `build/target/ff7-3ds.elf`, issues `continue &`, waits AT_SECONDS, then
`interrupt`, `info threads` and `thread apply all bt full` into `gdb-backtrace.txt`. AT_SECONDS counts
from `continue`, not from the Azahar launch. `--gdb-delay` (default 4 s) is the wait before attaching.
Interactive use: `AZAHAR_GDB=1 tools/azahar_boot.sh ...` then gdb with `target remote :24689`.
The binary's `$DEVKITARM/bin` is not on the container PATH; call gdb through `sh -c`.

## Frame comparison

```
tools/frame_compare.py top-001.png pc_reference.png --out cmp.png [--grid 4x3] [--ref-crop L,T,R,B]
```

The port frame is the top screen; the game area is cropped at x=40..360. The PC frame is scaled to
320x240 (use `--ref-crop` to strip a window frame first). Prints PSNR, a block-wise SSIM-lite and
the same per region of a grid, and writes a PC | port | difference (x4) PNG. It measures, it does not
gate.

For PC reference frames, drive the Steam Edition with the tools in [testing-pc.md](testing-pc.md); `tools/paired_run.py` calls `frame_compare.py` for every pair of screenshots.

## The CIA

Azahar refuses to run a `.cia` directly (it asks to install it first), so `tools/ci_cia_azahar.py ff7-3ds.cia OUTDIR`
installs it through the harness (answering the question with XTest) and then runs a scenario (default
`tools/scenarios/to_first_field.json`) on the installed title's content file. See [releasing.md](releasing.md).

## README media

`tools/readme_media.py` regenerates the README's pictures in `docs/media/` from a real run, and nothing else
produces them.

```
tools/dkp make -j6
python3 tools/readme_media.py capture ~/.local/share/ff7-3ds/runs/media-1     # about 5 minutes in Azahar
python3 tools/readme_media.py compose ~/.local/share/ff7-3ds/runs/media-1 --pc <PC dialogue capture>.png
python3 tools/readme_gifs.py record ~/.local/share/ff7-3ds/runs/gifs-2                # about 6 minutes, nothing else in Azahar
python3 tools/readme_gifs.py build ~/.local/share/ff7-3ds/runs/gifs-2              
```

`tools/readme_gifs.py` records the animated clips (movie, field walk, swirl, battle attack) with
`tools/scenarios/media_clips.json`: it grabs the top screen with XGetImage on the harness's Xvfb display every 1/60 s
(twice the field's rate, so every game frame is caught), stamping each grab with the run clock (`clips.json`). Run it
with no other emulator active, or the capture is not at real speed. `build` keeps one image per game frame (identical
grabs merged; each image gets as many game-frame slots as it was held, at least one, so grab jitter neither drops
nor doubles a frame), takes the window with the most motion, keeps the native 400x240 top screen, encodes with
ffmpeg (`palettegen`/`paletteuse`, frame differencing) and sets every frame delay to the game's exact cadence
(15 fps: 70/60/70 ms; 30 fps: 30/30/40 ms). It tries 3, 2.5 and 2 s and fewer colours until the file is under 300 KB;
the rate is never lowered. The swirl blurs the whole frame every frame, so no acceptable GIF fits the cap and it
stays a still. The README labels the clips "recorded in the Azahar emulator".

`capture` runs `tools/scenarios/media_capture.json` through `tools/transition_check.py run` (the `azahar_run.py`
harness plus its 0.1 s burst, which records the battle swirl): title, the opening movie, the first field, a
dialogue box, the swirl, the battle with the command menu open, and the field again with the companion UI
showing the party and items. `compose` builds each "3DS frame" (the 400x240 top screen above the 320x240 bottom
screen on a dark background, scaled 2x with nearest-neighbour), the banner, the 1280x640 social preview and one
PC-versus-3DS comparison of the same dialogue frame. The PC frame is a capture of the owner's Steam copy taken
with the tools in [testing-pc.md](testing-pc.md) (`tools/scenarios/text_pc_dialogue_menu.json`). The same run
folder always gives the same bytes, and every file is under 300 KB, which `tools/publication_scan.py` enforces
(only `docs/media/*.png` may be binary). Only captures of the port are committed, never game asset files.

## Process and disk hygiene

The harness must never leave Azahar, Xvfb or profile copies behind.

- `tools/azahar_run.py` starts Xvfb and Azahar in their own sessions with `PR_SET_PDEATHSIG`
  (SIGKILL), kills their process groups in `stop()`, at exit, and on SIGTERM, SIGINT and SIGHUP, and
  starts a detached janitor (`azahar_reap.py --watch`) that kills them and removes the run's
  profile copy even if the runner is SIGKILLed. Outputs in the out folder are kept; the profile copy
  is always removed (unless the caller asks to keep it). `transition_check.py`, `scroll_run.py`,
  `readme_media.py` and `ci_cia_azahar.py` inherit this through `AzaharRun`.
- `tools/azahar_boot.sh` has the same guarantees (`trap` on EXIT INT TERM HUP, a pdeath exec
  wrapper, a janitor).
- `tools/azahar_reap.py` lists stale state; it is a dry run unless `--yes` is given:

  ```
  python3 tools/azahar_reap.py --max-age 2          # list (hours; default 2)
  python3 tools/azahar_reap.py --max-age 6 --yes    # act
  ```

  It targets Azahar/Xvfb processes whose HOME or TMPDIR is under `~/.local/share/ff7-3ds/run-tmp`
  or `run-profiles`, and `ff7-azahar.*` folders there, older than the limit. Anything under
  `live-*` (a visible owner session) is never touched, nor `azahar-profile` or `sd-data`.
  `azahar_run.py` runs this quietly for leftovers older than 6 h at the start of each run.

## What the emulator forgives but a real 3DS doesn't

Azahar runs the game's ARM code through a JIT on an x86 host and is more lenient than the console in two ways
that crashed the first hardware runs (2026-12-06):

- **Unmapped memory.** Azahar logs `unmapped Read32 @ ...` or `unmapped ReadBlock @ ...` and carries on reading zeros. On the
  console, an unmapped load or store in the game is a data abort. An unmapped buffer handed to a system service makes the
  kernel panic inside that service: the alpha.2 boot crash was a 4-byte write from NULL that reached the FS module. `tools/azahar_log_check.py RUNDIR`
  fails on any such line and on any `<Critical>` line. `azahar_run.py run` applies it to every run
  (`report.json`: `azahar_log`, and `ok` is false on a finding).
- **Misaligned access.** The ARM11 runs with unaligned support on, so a misaligned LDR, STR, LDRH or STRH works, but
  VLDR/VSTR, VLDM/VSTM, LDRD/STRD, LDM/STM and LDREX/STREX raise an alignment fault (Luma: data abort, DFSR 1). Azahar never
  faults. The decomp keeps the PC's packed layouts (for example `PsxMatrix` with its int translation at +18) and
  passes them through `void *`, and GCC may load the result with VLDR. No compiler option prevents that.
  Detector: build `tools/dkp make ALIGNCHECK=1` (GCC `-fsanitize=alignment`; `port/3ds/align_check.c` logs each
  misaligned typed access once as `ALIGN file:line:col ...`), run scenarios with that `.3dsx`, then run
  `tools/align_report.py RUNDIR... [--elf build/target/ff7-3ds.elf]`. It looks up each logged site's instructions in the
  release build and exits 1 on a site that would fault. The instrumented build runs slower, so timed scenario steps
  late in a run can time out; the sites logged up to that point still count. The detector only sees code that
  runs, so what it covers depends on the scenarios.

### Quitting (the exit path)

The harness normally kills the emulator, so the quit path ran for the first time on hardware, and HOME then Close
froze the console. The game's teardown presents one last frame, and C3D_FrameBegin waits for a GPU the app no
longer owns. Azahar never hangs there, so:

- `port/3ds/gpu_guard.h` redefines C3D_FrameBegin, C3D_FrameEnd, C3D_FrameSync and C3D_RenderTargetDelete. Once the
  main loop has ended (`plat_set_shutting_down`), any such call is skipped and logged as
  `gfx: ASSERT FAILED GPU call during shutdown: ...`. Planned shutdown paths skip their GPU work with
  `plat_shutting_down()`.
- `tools/scenarios/quit_title.json` quits from the title with START+SELECT and waits for `shutdown: complete`.
  `tools/exit_check.py RUN_DIR` passes only with that line and no assert line. A probe build with one deliberately
  unguarded C3D_FrameSync fails it.
- `tools/scenarios/quit_battle.json` walks into the first battle, waits 8 s in it, quits with START+SELECT and waits for
  `shutdown: complete` (with `Stereo=1` and the slider up, the quit lands in a stereo frame).
- `tools/exit_check.py --static` fails if a port file calls one of those functions without including
  `gpu_guard.h`. It runs in `ci_selftests.py`.
- `tools/scenarios/quit_menu.json` chooses Quit in the game's menu, which must log
  `shell: Quit opens the HOME Menu`. Quit opens the HOME Menu like the HOME button (the PC's "return to Windows?"
  box is not used). Azahar has no HOME Menu, so the game stays suspended there and the run ends without
  `shutdown: complete`; HOME then Close is checked on hardware.
  In Azahar, `aptJumpToHomeMenu` stops in the screen hand-over before the DSP sleeps. So the run logs
  `apt: suspend (game mode 5, ...)` from the APT hook but no `apt: dsp sleep begins`, and the music keeps playing.
- No SD file held while suspended (GitHub issue #6): build with `EXTRA_DEFS="-DFS_COUNT -DAPT_SUSPEND_SIM"`, run
  `first_battle.json`, then `python3 tools/fs_suspend_check.py RUN_DIR --require movie,field,battle`. It fails if a
  file or directory is open at either end of a suspend, or a context never suspended. Before the fix
  (2026-12-26) it found 15 files held in the opening movie and 14 in the field with music and in the battle; with
  the fix, 0 in all three. The real APT hook is checked without the simulation: a `-DFS_COUNT` build and
  `quit_menu.json` (the game's Quit calls `aptJumpToHomeMenu`), then the same tool without `--require`. Azahar has
  no HOME Menu and does not run short in FS, so only a console can show that the panic is gone.
- HOME during the music's first decoding burst (`port/3ds/apt_suspend.c`, see
  [architecture.md](architecture.md#suspend-home-sleep-and-the-dsp)). `make EXTRA_DEFS="-DAPT_SUSPEND_SIM"` runs
  the HOME Menu's DSP path (`aptDspSleep`, 2 s, `aptDspWakeup`) from the main loop. It fires when the first music
  track opens; in `first_battle.json` that is the field music `OB` after the opening movie, which the first battle
  keeps. The wakeup line gives the count. On 2026-12-12 (`first_battle.json`, both runs ok), the probe build
  (`-DAPT_SUSPEND_SIM -DAPT_SUSPEND_NOPARK`, the old behaviour) logged
  `8 DSP service calls from our threads while the DSP slept`: the whole first burst of 8 wave buffers. The fix
  logged `our DSP threads parked in 9 ms` and `0 DSP service calls ... (0 flush attempts)`. After the resume, the
  music decoded 73,728 frames in 1 s with 0 underruns, and the movie stats lines matched earlier runs. Azahar cannot
  show the HOME Menu crash itself. Whether these calls caused it can only be confirmed on hardware: press HOME
  while a battle or field track starts and check `ff7.log` for `apt: dsp wakeup: ... 0 DSP service calls`.
- Every harness run fails on any `ASSERT FAILED` line in `ff7.log` (`report.json`: `game_asserts`); the port only
  logs those on bugs. This includes `input: ASSERT FAILED 180 frames presented without reading the 3DS buttons`:
  a loop that presents frames without `plat_input_poll` never sees a button and blocks HOME.

### Companion UI checks

- **`tools/ui_font_check.py RUN_DIR [NAME]`** (default `battle-start`) checks that the bottom-screen companion UI
  uses the game's own menu graphics. They're loaded at run time from the player's `menu/menu_us.lgp` by
  `port/3ds/ui_gamegfx.c`: the font is `usfont_l.tex`, with advances from `g_pTextSpacing` and the palette colours.
  - Font: slides the bottom screen's party name over the top-screen battle HUD's name row at five scales and needs a
    zero-mean correlation of at least 0.80 (game font about 0.92, the system font about 0.40).
  - Gauges: checks the HP/MP underline gauges (Menu_DrawResourceGauge1x) and compares the boxed LMT gauge with the
    battle HUD's LIMIT box pixel for pixel.
  - Frame: compares the four frame corners, drawn from the player's `btl_win` tiles, with the tiles and with the top
    screen's windows. The tiles are read from `--data` or `FF7_3DS_DATA`, default `~/.local/share/ff7-3ds/sd-data`.
  - `--font-only`, `--gauge-only` and `--frame-only` run one part.
- **`tools/ui_polish_check.py RUN_DIR`** checks:
  - glyph gaps in MP, LMT, Menu, Mark and Materia;
  - the text inset inside panels (at least the game's 6 px, measured on the top-screen command window);
  - that no glyph is drawn scaled (a static check of the text path plus the run log's "not scaled" lines).
  `text_glyph_check.py --gaps --box L,T,R,B` checks any bottom-screen text area.
- **`tools/ui_gradient_check.py`** checks the window corner colours.
- **`tools/ui_layouts_check.py`** and **`tools/ui_text_check.py`** check layouts and legibility.
- **`tools/ui_page_check.py RUN_DIR`** fails if the title panel is drawn after gameplay has started. It reads the
  `ui: page NAME` lines; run it on a `first_battle.json` run, whose swirl into battle used to show "Opening".

### Semantic differences and ABI mismatches

- **The SEMCHECK=1 build variant** (`tools/dkp make SEMCHECK=1`).
  It turns on GCC's sanitizer checks for out-of-range float-to-int casts, oversized shift counts and integer division
  by zero, with handlers in `port/3ds/sem_check.c` that log each site once as
  `SEMCHECK <kind> file:line:col <operands> pc=...`. `tools/semcheck_report.py RUNDIR... [--elf ...]` groups and
  symbolizes them and exits 1 on any site. These are places where the PC's x86 result differs from ARM's:
  - x86 masks shift counts to 5 bits;
  - the PC's `_ftol` wraps out-of-range floats where VFP saturates;
  - x86 traps on division by zero where ARM returns a value.
- **Every build, release included,** logs `DIV0 pc=...` once per caller of a division by zero. This comes from
  `__aeabi_idiv0`/`__aeabi_ldiv0` overrides that return exactly what libgcc's do.
- **Spelling out x86 results:** where the PC's result must be reproduced, use `port/include/x86_semantics.h`
  (`X86_Shl32`, `X86_Sar32`, `X86_FloatBits`) with a `PORT(semantics)` comment. `tools/x86_semantics_test.py`
  compiles the real bit readers of `amptoanm.cpp` under the sanitizer and compares 14,858 values with the x86
  results (it needs `tools/dkp`).
- **`tools/proto_abi_check.py`** finds functions whose declarations disagree in the ARM hard-float calling
  convention. On x86 every argument is a 4-byte stack slot, so a local `float z` copy of an `int depth` prototype
  never mattered. On the 3DS the float goes in s0 and every later argument shifts a slot: the battle Magic menu read
  its render object from stale stack (`unmapped Read32 @ 0xBF80002C`). It's part of `ci_selftests.py` and must
  report 0 mismatches.

### Past the end of an array or a global

The decomp is C++ that MSVC compiled to the PC program, and it relies on what MSVC did: a file's globals lie in order,
each in a slot of at least four bytes, and an array's declared size means nothing. Many arrays are declared too short,
some matrices are split over three globals, and some code writes an int into a short. GCC breaks each of these
silently, and did until 2026-12-26: the field's script requests were cleared for one entity only, summons overwrote the
battle's target mask, five enemy skills drew 2 of their 200 particles. The build now handles them in three places:

- **Distances.** `tools/msvc_align.awk` runs on the compiler's assembly and gives each global MSVC's alignment, so
  neighbouring globals are as far apart as in the PC program.
- **Declared sizes.** The Makefile's `DECLARED_SIZES` flags stop GCC from ending loops, folding `strlen` or trusting a
  call on the strength of an array's declared size. Together with the alignment they add 6 KB, and `perf_first_battle.json` runs at the same speed.
- **Overlaps.** GCC assumes that two globals never share memory, and no flag changes that. A buffer the code uses as one
  must be declared as one, with macros for the names of its parts (`g_WorldVehicleActorType` in `wm.h`).

The checks:

- **`tools/bounds_check.py`** (about 90 s, after a build; also in CI) compiles the decomp with GCC's array warnings and
  intermediate dumps. It fails on a global that is not at the PC's distance from its neighbour, on an access that
  reaches another variable than on the PC, and on a function that uses the same bytes under two names. Findings
  that were read and are harmless are in `tools/bounds_allow.txt`, each with its reason; `--list` prints them.
- **`tools/dkp make BOUNDSCHECK=1`** logs every array index outside the declared array once per source line
  (`BOUNDS file:line:col index=...`). `tools/bounds_check.py --log RUNDIR...` names the arrays and fails on one that has
  not been reviewed. This finds what depends on run-time values, in the code the scenario reaches.
- **`tools/bounds_run_check.py OUTDIR`** calls the compiled functions in the emulator: the reset of a field's scripts,
  the particle effects, the battle's task table. It fails on every build before 2026-12-26.

Not covered: a run-time index past an array in code that no scenario reaches (most of the minigames, summons and enemy
skills). With the distances and flags above it reads what the PC reads, unless the same function also uses the
variable it lands on by name.

### Hardware sessions and crash dumps

With ftpd running on the console (it shows its address), set `FF7_3DS_FTP=<ip>:<port>`:
- `tools/hw_ftp.py push <cia> --remove <old cia>` stores a test build in `sdmc:/3ds/ff7-3ds/` and checks its size;
- `tools/hw_ftp.py pull <label> [--elf <elf>]` fetches `ff7.log`, the newest perf session and every crash dump an
  earlier pull hasn't taken, into `~/.local/share/ff7-3ds/hw-runs/<date>-<label>/`, and decodes each new dump.

`tools/luma_dump.py <dump> [--elf <elf>]` decodes a Luma3DS ARM11 crash dump (format after TuxSH's
luma3ds_exception_dump_parser, MIT). It names the crashed process first: our game (`FF7-3DS`, title
`000400000F7F7300`, exit 0) or a system process such as the HOME Menu or `fs` (exit 3). It prints the cause
(svcBreak panic or assertion, kernel panic, fault status with the faulting address) and, for our own process with
the matching ELF, the functions and lines for pc, lr and the code addresses on the stack. It never applies our
symbols to another process. A system process that crashes right after our game ran (the `fs` kernel panic of
alpha.2, a HOME Menu svcBreak panic after pressing HOME) points at what the game left behind, not at a line of ours.

### Old 3DS

Azahar's Old 3DS mode (`is_new_3ds=false`) checks that the game boots and plays with the Old 3DS input model, but
its timing doesn't change with the model, so it says nothing about speed. Throttling the emulated CPU
(`cpu_clock_percentage` 50 in a profile copy) is a rough proxy: a real Old 3DS is about 3-4.5x slower than a real
New 3DS (a third of the clock and no L2 cache), and Azahar at 100% is already about 2x slower than a real New 3DS
on movie work. For a real measurement without an Old 3DS, `make O3DS_TEST=1 cia` builds a CIA that runs a New 3DS
the way it runs Old 3DS games: 268 MHz, no L2 cache, the Old 3DS (80 MB) memory layout, title id 0xF7F74 and the name
"FF7-3DS O3DS test", so it installs beside the normal build. Its perf sessions say `clock=268MHz o3ds_test=1`.
`tools/cia_info.py <cia> --expect release|o3ds` reads a CIA's header (program id, CPU mode, L2, memory modes) and
fails on a mismatch; run it before sending a CIA to the console.

### Strict-alignment emulator

[tools/azahar-strict](../tools/azahar-strict/README.md) builds Azahar 2127.1 from source with a small dynarmic
patch. Every instruction that would raise an ARM11 alignment fault logs
`ALIGNFAULT pc=... addr=... size=... kind=...` once per pc, and the access then runs as before.
`azahar_log_check.py` fails a run on such a line. The harness uses this build by default once it exists, so
every scenario checks the release build's instructions exactly, with no instrumented build and no line mapping.
The regression ran within about 2 s of the unpatched build's 6.5 minutes. Rebuild it with
`tools/azahar-strict/build.sh`; check it with `tools/azahar-strict/selftest/run_selftests.sh`.
The ALIGNCHECK build above still helps: it shows misaligned accesses that compile to plain loads today, which a
compiler change could turn into faulting ones.

### Detector fixtures

`tools/detector_fixtures.py` runs builds that are known to have crashed a real 3DS (`tools/detector_fixtures.json`;
the `.3dsx` files are kept out of git in `~/.local/share/ff7-3ds/fixtures`) and requires each detector to still
fire on them:

- alpha.2 must log the unmapped NULL read behind its boot panic.
- fix1 must log `ALIGNFAULT pc=0x003E589C`, the exact instruction the console faulted on.
- fix2 runs `battle_limit_braver.json` and must log `ALIGNFAULT pc=0x003E3120`, the `vldr` in
  TransformVectorToInt32 that crashed the console when Cloud used Braver.

A fixture may name an `"elf"` (in the fixtures folder) so that scenarios with state steps use that build's
symbols. Run it after changing the harness, the log check or the emulator build. Under CPU load the fixtures can
take longer; the Braver scenario writes the limit twice and waits for the game's limit-ready flag for that reason.
