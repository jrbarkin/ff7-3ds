# Testing against the PC game

Tools to drive the Steam Edition of FF7 (app 3837340, build 21140793, English) from the same scenarios
as the 3DS port, read its state, and compare frames. Python 3 stdlib plus Pillow, libX11/libXtst, ImageMagick
`import` (only the older tools use it). How to start the game by hand: see "Running the Steam Edition on Linux" at the end.
The 3DS side is described in [testing-azahar.md](testing-azahar.md).

| tool | job |
| --- | --- |
| `tools/pc_window.py` | find the game window, capture it without focusing it, crop the 640x480 client area |
| `tools/pc_state.py` | read module, field, party, gil, input masks from the running process (read-only) |
| `tools/pc_input.py` | send keys with the 3DS button names |
| `tools/pc_instance.py` | start and stop an isolated instance (private Xvfb and Wine prefix) |
| `tools/paired_run.py` | one scenario drives Azahar and the PC game, then compares the frames |
| `tools/pc_symbols.py` | maps the decomp's retail globals to the Steam exe (result in `tools/pc_symbols.json`) |
| `tools/scenarios/pc_*.json` | paired scenarios |

## What the Steam Edition is (observed)

- `FFVII.exe` is a 64-bit PE (strings mention `BaseEngine`; D3D11 through DXVK under Proton). The original
  game, `ff7/resources/ff7_1.02/ff7_en` (PE32, image base 0x400000, a `.dotemu` section), runs inside it as a
  flat 32-bit address space: guest address `VA` is at host address `ARENA + VA` in the process.
  ARENA differs per run (0x96d0440, 0x8a80440, ...). The guest image is only mapped after the first key press:
  the wrapper's own "Press any button" screen comes first.
- The guest then runs the original opening: credits (mode 0x1B), title menu (0x14), New Game, a field.
  The title menu and the credits are the same modules the port runs.
- The wrapper draws its own UI on top of the game: "ESC Display System Menu" in the title screen corner and
  an overlay ("System Menu", "Game Options", "Boosts", "Exit") that Escape opens and that swallows all game input
  until Escape is pressed again. Frame comparisons therefore see that hint in the PC frame.
- At 640x480 and `screenmode 2` the window is exactly 640x480 on a bare Xvfb (the game puts it 22 px down, so the
  Xvfb is 800x600). On the owner's GNOME desktop the window is 646x512 (3 px borders, 29 px title bar);
  `pc_window.client_rect` handles both.

## State reading (`pc_state.py`)

```
tools/pc_state.py                       # the only FFVII.exe, or pick: --pid N | --display :5 | --instance NAME
tools/pc_state.py --json
tools/pc_state.py --watch 60            # a line per change
tools/pc_state.py --read 0x00dbfd38 --size 64   # raw bytes at a retail address
```

Mapping retail addresses to the Steam build. The decomp marks every global `// GLOBAL: FF7 0x...`.
`tools/pc_symbols.py anchors` takes every annotated global that has initial data (read from the port's own ELF,
which is ILP32 little-endian like the PC build) and looks for the same bytes in the `.data`/`.rdata` of
`ff7_en`. Of 10,879 annotated globals, 1,453 are unique non-trivial matches (retail 0x007b65b8 to 0x0099c810).
All 1,453 have address delta 0: **the Steam build keeps the retail data layout, so the decomp addresses are valid
unchanged**. Zero-initialised globals have no bytes to match; the ones the tool reads were each checked live
(below). Anything not in `GLOBALS` in `pc_state.py` needs the same check before it is trusted.

ARENA is found at attach time by searching the process for 64 bytes of the exe's `.text`.

What it reads, all verified against the screen:

| field | source | verified |
| --- | --- | --- |
| `game_mode` | `g_EngineGameMode` 0x00cbf9dc | CREDITS, TITLE_MENU, FIELD seen to follow the screens in the scenario runs; MENU_AFTER_BATTLE on the owner's live battle-result screen |
| `previous_mode` | `g_EnginePreviousMode` 0x00cc0d84 | CREDITS before TITLE_MENU, BATTLE before MENU_AFTER_BATTLE |
| `field_id`, `field_name` | `g_FieldCurrentMapId` 0x00cff468, `g_FieldCurrentMapName` 0x00cc1ef0 | 116 / `md1stin` after New Game and on the live game, which is in the same field |
| gil, party, HP, MP, level, EXP, play time, story progress | `gSavemap` 0x00dbfd38, layout from `game/include/ff7/savemap.h` | the live game's victory screen showed Level 6 / EXP 610 and a read a few minutes later (game moved on) gave level 7 / EXP 642 / HP 76 of 302; `Ex-SOLDIER` is Cloud's default name |
| `input_held`, `input_pressed` | `g_InputHeldMask` 0x009a85d4, `g_InputPressedMask` 0x009a85e0 | key probe below; the same masks the port logs with `-DINPUT_TRACE` |
| `movie_playing` | `g_Movie_isPlaying` 0x009a1010 | true during the opening FMV, false at the first field |

Reliability, said plainly:

- Read-only; it never writes. A read is not atomic with the game's frame: a snapshot can mix two frames (for example
  a new `game_mode` with the old field id during a transition). Poll for a state to hold, which `wait_state` does
  by matching one snapshot, so add a short `wait` after it when a transition matters.
- The savemap is the game's live party, but the game copies things in and out of it at module changes (battle
  results are written back at the end of a battle). Mid-battle HP is in the battle structures, not read here.
- Before the first key press the guest does not exist and `pc_state` raises; `paired_run` treats that as "not yet".
- `play_seconds` shows 0xFFFFFFFF until a game starts. The party before New Game is the default savemap (Barret,
  Tifa and Cloud), not a save.
- Needs ptrace access to the process (`/proc/PID/mem`): same user and `kernel.yama.ptrace_scope` 0, which is this
  machine's setting. With scope 1 the reader must be an ancestor of the game.
- It reads the 1.02 guest of this exact build. A different Steam build would need `pc_symbols.py anchors` re-run
  (it prints the delta clusters) and the `.text` signature offset checked.

## Windows and capture (`pc_window.py`)

```
tools/pc_window.py list    --display :0
tools/pc_window.py capture --display :0 out.png         # whole window
tools/pc_window.py client  --display :0 out.png         # the 640x480 client area
```

Windows are found by `WM_CLASS steam_app_3837340` or the title (through `_NET_CLIENT_LIST` when a window manager
runs, else by walking the root's children). Capture is `XGetImage` on the window; it does not focus, raise or move
it, and works on the owner's window while they use something else. The session is Wayland (GNOME) with the game on
XWayland (`DISPLAY=:0`); only X11 capture is implemented. A stray non-viewable window with the same class and the
title `Steam` exists in every instance and is ignored (not viewable).

## Input (`pc_input.py`)

Button names are the 3DS ones. Measured with the game on the title menu: every X keycode from 10 to 127 was held
in turn and `g_InputHeldMask` read back. The keypad row that the decomp's default bindings (and the port's
`input_3ds.c`) use does not register in this build; the Steam defaults are:

| 3DS | PC key | game mask |
| --- | --- | --- |
| A | space (Return also confirms) | 0x20 Circle |
| B | c | 0x40 Cross |
| X | x (Tab) | 0x10 Triangle |
| Y | z | 0x80 Square |
| L / R | q / e | 0x04 / 0x08 (L1/R1) |
| ZL / ZR | g / t | 0x01 / 0x02 (L2/R2) |
| SELECT / START | m / p | 0x100 / 0x800 |
| D-pad | cursor keys (w a s d also) | 0x1000 up, 0x2000 right, 0x4000 down, 0x8000 left |

Other keys, in the title menu, all produced 0x20 (any key confirms there). Escape and the F-keys belong to the
wrapper overlay, so there is no B = Escape. Keys are XTest events on the X server the game window is on.

- Isolated instance: a bare Xvfb with no window manager; the pointer is parked over the window before each press so
  the key goes to it. Nothing else can receive it.
- The owner's window (`--live`, `paired_run --pc-live`): XTest goes to the desktop's X server, so the window must
  have focus. `focus()` sends the window manager the `_NET_ACTIVE_WINDOW` request, and every press first checks that
  the active window is the game window and refuses otherwise. **This path was written but not run**: the GNOME
  "allow remote interaction" prompt from the first XTest event would have interrupted the owner. Everything
  below was done on isolated instances.

## Isolated instance (`pc_instance.py`)

```
tools/pc_instance.py start OUTDIR --name NAME     # prints display, pid, window; stop with the next line
tools/pc_instance.py stop NAME
```

Can Steam run a second copy next to the owner's? Yes: observed with the owner's FFVII.exe running, a second
`FFVII.exe` with its own DISPLAY started and reached the title, so Steamworks does not refuse a second process of
the same app. The Steam **client** must be running. What isolates it:

- a private Xvfb (the one bundled with the Azahar validation folder, or `Xvfb` on PATH), 800x600, no window
  manager. DXVK presents to it through the NVIDIA Vulkan driver (swapchain 640x480 in the DXVK log), so no GLX
  and no Wayland are involved. `WAYLAND_DISPLAY` is removed from the environment, as the doc's launch command
  removes `DRI_PRIME` and `VK_LOADER_DRIVERS_SELECT`;
- a reflinked copy of the owner's Proton prefix (`compatdata/3837340`, 587 MB, 0.3 s on this filesystem) under
  `~/.local/share/ff7-3ds/pc-instance/NAME/` (override `PC_INSTANCE_DIR`), with `config.txt` set to 640x480
  `screenmode 2`. Saves, settings and the Wine server are private. It is deleted on stop;
- the Steam install is only read.
- every process gets `FF7PC_INSTANCE=NAME` in its environment. `stop` signals all processes carrying it (the
  pressure-vessel container re-parents them, so process groups do not find them) and never matches the owner's game.

Startup: the window is up after about 2 s, logos and "Press any button" for about 12 s; the first key starts the
guest game, whose first module is the opening credits.

## Paired runs (`paired_run.py`)

```
tools/paired_run.py ff7-3ds.3dsx OUTDIR --scenario tools/scenarios/pc_new_game.json
tools/paired_run.py --no-3ds OUTDIR --scenario ...        # PC only
tools/paired_run.py ff7-3ds.3dsx OUTDIR --scenario ... --no-pc
```

Scenario: the Azahar format plus `wait_state` (PC only: a `pc_state.matches` condition: `mode`, `not_mode`, `field`,
`movie`, `gil_min`), `sync` (barrier: both sides must have reached it) and `only: "3ds"|"pc"`. `wait_log` and `tap`
run on the 3DS side only, `wait_state` and `state` on the PC side only. A `screenshot` with the same name on both
sides becomes a compared pair. The sides run in parallel threads; use `sync` before a `screenshot` so the pair is
taken at the same logical point instead of the same wall-clock time (the PC boots, loads and plays at different
speeds). Outputs: `3ds/` (Azahar outputs), `pc/` (`pc-NAME.png`, `state-NAME.json`, `proton.log`, DXVK logs),
`compare/NAME.png` (PC | port | 4x difference), `report.json` (steps per side, PSNR, SSIM-lite and per-region
numbers from `tools/frame_compare.py`, which measures and does not gate).

Scenarios:

- `pc_title_newgame.json`: credits, skip, title.
- `pc_new_game.json`: credits, title, UP (the cursor starts on the greyed CONTINUE?), A on NEW GAME, the opening
  FMV, the first field.

## Verified end to end

`tools/paired_run.py ff7-3ds.3dsx OUTDIR --scenario tools/scenarios/pc_new_game.json` (about 150 s, `ok: true`). Observed on the PC side:

- credits (state `CREDITS`), A skipped them (`TITLE_MENU`), UP moved the cursor to NEW GAME, A started it:
  `FIELD`, field 116 `md1stin`, `movie_playing` true, play time 0 s (the opening FMV, about 100 s, not skippable:
  A, START, Return and B did nothing), then `movie_playing` false and the first field with the dialogue
  "C'mon newcomer. Follow me." (state: Cloud lv 6, HP 302/302, gil 240, play time 112 s).
- The credits pair (`pc_title_newgame.json`) compares at PSNR 34.5 dB, SSIM-lite 0.94, but credits frames are dark
  and animated, so that number mostly says "both dark".
- Frame pairs are measurements, not gates: the wrapper's "ESC Display System Menu" hint is in every PC title frame
  and the PC window is rendered by a different scaler. Use the targeted checks (`tools/text_glyph_check.py`,
  `tools/scroll_check.py`, `tools/transition_check.py`, `tools/ui_layouts_check.py`) for pass/fail.

## Limits

- Frames are aligned by game state on the PC side and by log lines or fixed waits on the 3DS side (it cannot be
  read). The port exposes no state, so the logical alignment is as good as the log markers. A frame counter on both
  sides would allow frame-exact pairs; the PC side can read any retail global, the port would have to log one.
- The PC window is rendered by the wrapper's own scaler at 640x480; 3DS frames are 320x240 in a 400x240 screen, so
  `frame_compare` downscales PC frames. Wrapper UI pixels are never in the port frame.
- The PC game is deterministic only as far as the original is (random encounters, the FMV timing). Play time in the
  savemap (`play_seconds`) is a usable clock for aligning PC frames.
- `--pc-live` is untested, see above. Running two PC instances in parallel is untested; instance names, displays
  and prefix copies are separate by construction.

## Running the Steam Edition on Linux

- Steam app `3837340`, "FINAL FANTASY VII", build `21140793`, installed under `steamapps/common/FINAL FANTASY VII Steam Edition`.
- `FFVII_LAUNCHER.exe` is a settings launcher (needs Wine Mono under Proton); `FFVII.exe` is the 64-bit game (Direct3D 11, DXVK under Proton). Proton Experimental on Steam Linux Runtime 4 works without launch options.
- Launching from Steam is enough. The Steam client must be running (the game uses Steamworks). `tools/pc_instance.py` starts a separate, isolated instance for scripted runs, and never modifies the Steam files.
- The logos start within seconds, the title menu after about 15 seconds. Quit from the game, or kill the `FFVII.exe` process.
