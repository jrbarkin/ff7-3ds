# Changelog

All notable changes to this project are documented here. The format follows
[Keep a Changelog](https://keepachangelog.com/en/1.1.0/), and the project adheres to
[Semantic Versioning](https://semver.org/spec/v2.0.0.html); `0.x` versions with an `-alpha` suffix are unfinished.

## [Unreleased]

### Fixed

- Pressing HOME while the music was starting (entering a battle, or a new field track) could crash the HOME Menu
  itself; this happened twice on a New 3DS. The likely cause, not yet confirmed on a console: the music decoder kept
  making DSP service calls while the HOME Menu took over the sound hardware. The game's sound threads now park while
  the DSP sleeps and resume once the game is back, and while it sleeps every sound-buffer flush goes through the
  kernel instead of a system service. `ff7.log` records each suspend and how many DSP service calls the game made
  during it (0 in the emulator's simulated HOME press, 8 before the fix).
- Movies no longer drop frames in Azahar. Each movie frame's texture upload took 43.8 emulated ms; it now takes
  2.1 ms, because the frame's RGB565 pixels go straight into the texture's tiled layout instead of through a
  32-bit copy. The opening movie skipped 141 of its frames before and skips none now. This also leaves room for
  movies on an Old 3DS.
- Quitting with HOME then Close froze the console, leaving the HOME Menu stuck on the game's banner. After the main
  loop ends, the game no longer waits on the GPU, which it no longer owns.
- The bottom screen no longer flashes its title panel ("Opening") during the swirl into a battle and the battle load.
- Menu > Quit opens the HOME Menu, like the HOME button; close the game there. It used to ask the PC's
  "return to Windows?" question, which froze the console (no button, HOME included, did anything).
- A crash risk on hardware when opening the battle Magic menu, and two more in the snowboard, submarine and
  highway minigames. Some files declared a function with a `float` parameter where its definition has an `int`.
  That is harmless on x86, but on the 3DS it shifts every later argument, so the function read its data from stale
  stack.
- Battle animation data decodes with the PC's shift semantics (x86 masks the shift count; ARM does not).
- The "M" in battle messages such as "Machine Gun" no longer touches the next letter.

### Changed

- The bottom-screen windows use the game's own window colours and shading.
- The bottom-screen UI draws with the game's own menu font, text colours, window frames, hand cursor and gauges, read
  at run time from the player's game data, and it falls back to the system font if they can't be read. As in the PC
  game, HP and MP show current/max with a thin underline gauge, and the limit is a boxed gauge that blinks when full.
  Panels use the game's text inset, text is never squeezed, and M, W, m and w no longer crowd the next letter.
- The builder copies only the archives the game reads, so the SD data is about 0.55 GB smaller.

### Added

- A PC 3D viewer for stereo scenes (docs/stereo.md "PC 3D viewer"). A trace build with `SceneDump` saves a stereo
  frame's scene (every draw with the depth its eye shift used, the walkmesh and the textures) next to the stereo
  dumps, and `tools/scene_viewer.py` turns it into one HTML page with an orbit view, anaglyph, side by side and a
  depth map, where the depth the game data has and our extrapolations are separate layers, plus PNG previews. The
  eyes it renders from a capture match the console's own to within 0.4 levels per channel in fields and 2.3 in a
  battle. The output holds game art and stays outside the repository.
- Stereo 3D groundwork (Stage 5a), off by default: with the registry value `Stereo` set to 1 and the 3D slider up,
  battles draw a second, right-eye image. Both eyes are still identical (no depth yet). This stage checks that the
  second eye is drawn correctly and measures its cost before depth is added. With the slider at 0, or stereo off,
  frames are drawn exactly as before. The settings, the counters and the checks are in [stereo 3D](docs/stereo.md).
  `tools/azahar_run.py` gained `--registry` and `--qt-u32` (the 3D slider is `Layout/factor_3d`) for such runs.
  A stereo frame whose second eye might not fit in the GPU command buffer is drawn in mono instead of crashing
  (the command buffer guard, with its own counter), and `tools/scenarios/quit_battle.json` quits in the middle of a
  battle.
- Stereo 3D is on by default in battles: raise the 3D slider (registry `Stereo` 0 turns it off). Fields stay off
  unless `StereoField` is 1.
- Stereo 3D depth in battles (Stage 5b), still off by default: with `Stereo` set to 1, the battle scene now has
  depth, from 4 px in front of the screen to 8 px behind it at full slider. The 3D slider scales the depth, and the
  new `StereoStrength` setting (low, normal, high) scales it again. The battle UI, the banner, fades, flashes,
  screen-wide effects and damage numbers stay at the screen plane, the same in both eyes. With the slider at 0, or
  stereo off, the port draws exactly as before, with the old shader. `StereoDebug=2` draws only that flat layer, for
  checks. `tools/stereo_check.py` now block-matches each probe's disparity against the one expected from its depth,
  and checks that the UI band is the same in both eyes. `tools/azahar_run.py` copies the stereo dumps into the run
  folder. See [stereo 3D](docs/stereo.md).
- Stereo 3D depth in fields (Stage 5c), off by default: with `Stereo` and `StereoField` set to 1, each background
  tile moves by the depth the field file already gives it. The painted backdrop, with the floor, sits a few pixels
  behind the screen, front props sit at the screen plane, and characters stand in between. The hand cursor, fades
  and message windows stay flat. Where a cut-out prop moves apart from the backdrop behind it, the uncovered strip
  shows the prop's own pixels: the backdrop paints pure green under the train in the first reactor field, which
  showed as thin green lines. `tools/stereo_check.py` gains a halo measure, in colour and in both directions, and
  checks battle and field dumps apart. See [stereo 3D](docs/stereo.md#fields-stage-5c).
- Field stereo: the floor now has depth. Each field's walkmesh (its walkable floor, stored as 3D triangles) gives
  the painted floor its parallax, so characters stand on it instead of floating in front of it. Sorting doesn't
  change, and mono frames are untouched. The painted floor below the walkable part continues the walkmesh's plane
  down each screen column, so it never sits behind the floor beyond it; floor painted on sorted tiles, walls and
  props keep their old depth. A scroll reuses the projected floor, and its memory is taken only when field stereo
  is on. Off with `StereoFloor=0`. `tools/stereo_check.py --min-feet` measures each character's lowest drawn
  pixels against the floor at the same rows beside them, and it fails a floor inversion. See
  [stereo 3D](docs/stereo.md#fields-stage-5c).

- A second frame pacer, `pace=vblank`, now the default (after a hardware A/B on a New 3DS: battles 14.07 -> 14.96 fps,
  every frame shown for the same time). Fields, battles and menus run at the speed the game
  asks for (30, 15 and 60 fps, in whole screen refreshes) instead of slower: the game's own frame limiters used to
  wait out their target and then the port waited for the next screen refresh on top. Press ZL+ZR+SELECT while
  playing to switch between the two (`pace=game` is the old behaviour), or start in `pace=game` with the registry
  line in [performance logging](docs/performance-logging.md#frame-pacing-stage-1-pacegamevblank). Each switch is
  logged and marked in the performance log, so one session compares both. `tools/pacing_check.py` checks a run.

- `tools/azahar-strict`: builds Azahar 2127.1 with a small patch that logs every misaligned access that would
  fault on the 3DS's CPU (`ALIGNFAULT pc=... addr=...`). The test harness uses it by default when it is built,
  and `tools/azahar_log_check.py` fails a run on such a line. It reproduces the alignment fault the alpha.2-era
  build hit on a New 3DS.
- `tools/detector_fixtures.py`: builds that crashed a real 3DS are kept as fixtures (including the Braver crash),
  and each detector must still flag its crash.
- `tools/proto_abi_check.py`, run in CI: declarations that disagree in the ARM calling convention.
- `SEMCHECK=1` build and `tools/semcheck_report.py`: float-to-int, shift and division-by-zero sites whose result
  differs between x86 and ARM. Every build logs divisions by zero.
- Test scenarios can write game state (`write_state`), save the game (`capture_save`) and start from save files.

## [0.1.0-alpha.3] - 2026-12-06 - First hardware fixes

The first release tested on a real console. alpha.2, installed as a CIA on a New 3DS, crashed at boot, at the start
of a battle and on Braver; this release fixes all three. The boot and battle-start fixes were verified on the console;
the Braver fix only in the emulator.

### Fixed

- Boot crash on hardware: the console crashed with a kernel panic in the file-system module while the game wrote
  its mesh files. The game writes 4 bytes from a NULL pointer there; the port now writes zeros, which matches the
  PC game's own files.
- Crashes on hardware at the start of a battle and on Cloud's Braver: misaligned loads in the GTE math helpers
  (alignment faults the emulator doesn't model).

### Added

- `tools/azahar_log_check.py`: every emulator run fails if Azahar logs an unmapped memory access or a critical error.
- `ALIGNCHECK=1` build and `tools/align_report.py`: find misaligned accesses that would fault on hardware.

## [0.1.0-alpha.2] - 2026-12-06 - Native 3DS controls

Still verified in the Azahar emulator only; **not yet run on a real console**.

### Changed

- Input is native to the 3DS: the buttons, Circle Pad and touch screen drive the game's own button actions directly.
  The PC keyboard, joystick and mouse emulation is gone (`tools/input_check.py` verifies that none is linked).
  The default mapping is unchanged: A = OK, B = Cancel, X = Menu, Y = Switch, L/R, ZL/ZR, START, SELECT.
- The game's controller settings screen remaps the 3DS buttons; the mapping is saved on the SD card
  ([docs/input.md](docs/input.md)).
- Releases are published as the latest release even while in alpha, so the README's FBI QR code always resolves.

### Added

- Naming screens use the 3DS system keyboard, pre-filled with the default name
  ([docs/text-entry.md](docs/text-entry.md)).
- Button references in the game's text and menus are drawn as 3DS button glyphs that follow the current mapping
  ([docs/button-prompts.md](docs/button-prompts.md)).

### Fixed

- A plain `make` after a debug build could leave the debug `.3dsx` at the repository root; the root file now always
  matches the build just made.

## [0.1.0-alpha.1] - 2026-12-06 - First public preview

The first public release. Verified in the Azahar emulator through the first battle; **not yet run on a real
console**. Releases ship the program and the builder, never game data.

### Added

- `tools/prepare_sd.py` finds the Steam Edition by itself (Linux, Flatpak, Windows default folders and registry,
  `libraryfolders.vdf`, the appmanifest) and asks for the SD card when `--out` is missing; `--steam` and `--out` are
  now optional. New `--only` converts a few movies for a quick test.
- A standalone builder, `ff7-3ds-builder-<version>-linux-x64.zip` and `-windows-x64.zip`: PyInstaller onefile with
  Python and a pinned static GPL ffmpeg (libtheora, libvorbis) inside, so players install nothing. Built per OS in the
  release workflow from `tools/builder/`. The Python-only zip stays for advanced users.
- FBI QR codes: `tools/make_qr.py` (segno), the README's "Install with FBI (QR)" for the latest release and one per
  release in the release notes (`ff7-3ds-<version>-cia-qr.png`).

- A native 3DS port of the reconstructed PC source of Final Fantasy VII (`game/`, from ff7-pc-decomp), with the
  platform layer in `port/`: a Citro3D graphics driver on the PICA200, NDSP sound effects, Ogg music (Tremor),
  Theora movies, and input from the Circle Pad, buttons and touch screen.
- A bottom-screen companion UI (party, place, tabs, enemies and touch buttons), derived from ff7-recomp-android
  (GPL-3.0). It stays dark and quiet during movies and shows no party before the game has started.
- Release files: `ff7-3ds.3dsx` (Homebrew Launcher), `ff7-3ds.cia` (installable with FBI, starts from the HOME
  Menu; requests the New 3DS's 804 MHz mode, L2 cache and extended memory), `ff7-3ds-builder-<version>.zip`
  (`prepare_sd.py` and `movie_convert.py`) and `SHA256SUMS`. `make cia` builds the CIA; both program files get an
  original icon, and the CIA an original banner and chime, generated by `tools/make_banner.py`.
- `tools/movie_convert.py` (106 movies to Theora) and `tools/prepare_sd.py` (the data folders): turn the user's own
  Steam Edition into the SD card data folder. Source builders can add `--build` to build the program as well.
- A build container (`tools/docker/Dockerfile`): devkitARM pinned by digest, plus makerom at a pinned commit and
  bannertool by sha256. `tools/dkp` builds it once and reuses it.
- On-device performance logging to `sdmc:/3ds/ff7-3ds/perf/` and `tools/perf_report.py`.
- An Azahar test harness (`tools/azahar_run.py`, scenarios, game-state readers, frame comparison) and tools to
  drive the Steam PC game for paired comparisons.
- GitHub Actions: CI (build in the container, `make cia`, byte-identical rebuild of the `.3dsx`, documentation
  audit, publication scan, checker self-tests) and a release workflow for version tags.
- Project files for publication: GPL-3.0 license, README with screenshots, contributing guide, code of conduct,
  security policy, issue and pull request templates, architecture and releasing documents, third-party notices and
  credits.

### Observed working in Azahar

- The credits, the title screen and NEW GAME; the whole opening movie; the first field (`md1stin`) with dialogue
  and walking; the swirl into battle, the first battle with its command menu and results, and the return to the
  field.
- Sound effects and music on that path, and the companion UI.
- The `.cia` installs into Azahar and boots through the credits, title and opening movie to the first field
  (`tools/ci_cia_azahar.py`).

### Known issues

- Not tested on real hardware: speed, memory use and audio on a console are unknown.
- No stereoscopic 3D. The Old 3DS family is untested.
- The game beyond the first battle, the world map and the minigames have not been played through. Name entry needs
  an on-screen keyboard. Movie frame upload is slow (about 44 ms per frame in the emulator).
- The port has not had a human line-by-line code review (see the README's AI disclosure). See
  [docs/backlog.md](docs/backlog.md).

[Unreleased]: https://github.com/jrbarkin/ff7-3ds/compare/v0.1.0-alpha.3...HEAD
[0.1.0-alpha.3]: https://github.com/jrbarkin/ff7-3ds/releases/tag/v0.1.0-alpha.3
[0.1.0-alpha.2]: https://github.com/jrbarkin/ff7-3ds/releases/tag/v0.1.0-alpha.2
[0.1.0-alpha.1]: https://github.com/jrbarkin/ff7-3ds/releases/tag/v0.1.0-alpha.1
