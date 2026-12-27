# Changelog

All notable changes to this project are documented here. The format follows
[Keep a Changelog](https://keepachangelog.com/en/1.1.0/), and the project adheres to
[Semantic Versioning](https://semver.org/spec/v2.0.0.html); `0.x` versions with an `-alpha` suffix are unfinished.

Versions 0.1.0-alpha.1 to alpha.4 have no release or tag here any more (this repository's history starts with
0.1.0-alpha.5); their entries stay as the record.

## [Unreleased]

## [0.1.0-alpha.5] - 2026-12-26 - Frozen scenes and the HOME crash fixed

**Updating? The new `.cia` or `.3dsx` alone is not enough: your SD card needs one more file.** Either run this
release's builder once on your card or folder, or copy `ff7/resources/ff7_1.02/ff7_en` from your Steam Edition
folder to `sdmc:/3ds/ff7-3ds/data/exe/ff7_en`. Without it the program stops at start and tells you to run the builder.

### Fixed

- **Story scenes could freeze.** After moving to another screen, a scene could wait forever: only the first
  character's or object's script on the old screen was cancelled, and what the others had been asked to do stayed
  behind. Now all of it is cancelled.
- **HOME could still crash the HOME Menu** (issue #6). Alpha.4 said this was fixed. That was wrong: the cause was a
  different one. The game kept 12 to 15 files on the SD card open, and the HOME Menu then could not open its own
  Play Coins file. The game now closes all its files before the HOME Menu opens (also for sleep and applets), opens
  them again when it needs them, and keeps at most 4 of its data files open while you play.
- More faults with the same cause as the frozen scenes: the 3DS build did not arrange the game's memory quite as the
  PC version does.
  - During most summons, and a few limit breaks and boss attacks, the moving camera overwrote the battle's note of who
    is being hit.
  - Cold Breath, Heart Breath, Hell Bubbles, Pollen and Sandstorm showed 2 of their 200 particles.
  - A battle with 100 effects running at once wrote over other data. A materia won in battle with all 200 slots full
    could do the same to the game in progress.
  - Fort Condor: one of a unit's three coordinates was replaced by another at every move. The submarine game mixed up
    two of its angles when it moved from one position to the next.
  - Vincent's Nightmare and the flicker of Knights of the Round were drawn with the wrong pieces and colours.
- Music tracks stored as WAV files (the wind, among others) now play. A stopped looping sound also frees its audio
  decoder now; after 16 such stops these tracks and some sound effects would have gone silent.

### Changed

- The program now reads the game's data tables (meshes, animations, course data, text) at start from your own
  `ff7_en` and checks each one (issue #4). Alpha.1 to alpha.4 had them built in. Some single constants and short
  tables, file names and error messages are still in the source.
- The builder copies `ff7_en` to `data/exe/ff7_en` for every language, compares it with your Steam copy on every run
  and warns if it is not the known 1.02 file. `--verify` reports a missing or different file.

### Tested on a New 3DS, and not yet

- Tried: the first reactor up to and including its boss; about 110 presses of HOME, with a custom HOME Menu theme,
  in the logos, the title screen, the opening movie, the first station and once in a battle, without a crash; HOME
  then Close. The data tables load in 0.9 seconds.
- Not tried: sleep mode, HOME while saving, any other console model. The summons, Fort Condor, the submarine game and
  the wind music have not been checked by eye or ear.

### For developers

- `tools/bounds_check.py` (run in CI) and `make BOUNDSCHECK=1` find accesses past the end of an array or a global.
- A build with `-DFS_COUNT` and `tools/fs_suspend_check.py` fail when an SD file stays open across a suspend;
  `ff7.log` says how many files each suspend closed.
- `tools/exe_data.py` records where each data table sits in `ff7_en` and checks that the built program no longer
  carries it.

## [0.1.0-alpha.4] - 2026-12-12 - Full speed and 3D battles

Played on a New 3DS from boot through the first reactor, including its boss. The game now runs at its own speed,
movies play smoothly, battles have stereo 3D, and the HOME button and quitting work.

### Changed

- **The game runs at its own speed.** Fields at 30 fps, battles at 15 and menus at 60, the rates the game itself
  asks for, measured on a New 3DS (they were 27.8, 14.1 and 49.9). The game's logic is tied to the frame, so before
  this the whole game, walking, the ATB, animations and scenes, ran 6-17% slow. Every frame is now shown for the
  same time (in battle 72% of frames were before), so movement is also smoother. The game's own frame limiter and
  the port's wait for the screen used to add up; there is now one pacer, locked to the screen refresh.
  ZL+ZR+SELECT switches to the old pacing while playing, for comparison, and the registry line `1 4 Pace 00000000`
  starts in it ([performance logging](docs/performance-logging.md#frame-pacing-stage-1-pacegamevblank)).
- **Movies play smoothly.** Each movie frame's upload to the GPU took about 19 ms on a New 3DS; it now takes 2 ms,
  because the frame's pixels go straight into the texture's tiled layout. The opening movie plays without a single
  late or skipped frame.
- The bottom-screen UI draws with the game's own menu font, text colours, window colours and shading, frames, hand
  cursor and gauges, read at run time from the player's game data (with the system font as a fallback). As in the PC
  game, HP and MP show current/max with a thin underline gauge, and the limit is a boxed gauge that blinks when full.
- A new HOME Menu icon and banner: FF7's own blue window gradient with plain white text. If the icon looks unchanged
  after installing over an older version, delete the title in FBI and install again (the HOME Menu caches icons).
- The builder copies only the archives the game reads, so the SD data is about 0.55 GB smaller.

### Added

- **Stereo 3D in battles.** Raise the 3D slider: the battle scene gets depth, from a little in front of the screen to
  a little behind it, while the menus, HP, damage numbers, the banner and fades stay flat on the screen surface. With
  the slider down (or on a 2DS) the game draws exactly as before, at no extra cost. The registry value
  `StereoStrength` (1 low, 2 normal, 3 high) scales the depth, and `Stereo` 0 turns it off. See
  [stereo 3D](docs/stereo.md).
- Stereo 3D in fields, experimental and off by default (registry `StereoField` 1). Characters, cut-out props and the
  walkable floor get depth from the field's own data, but the painted backgrounds have no depth of their own, so
  seams show where they meet. It stays off until that is solved ([stereo 3D](docs/stereo.md#fields-stage-5c)).

### Fixed

- Pressing HOME during a battle, or as a field's music started, could crash the HOME Menu itself. The game's sound
  threads now pause while the HOME Menu owns the sound hardware and resume after it; on a New 3DS, repeated HOME
  presses during battles no longer crash, and the music resumes cleanly. `ff7.log` records each suspend.
- Quitting with HOME then Close froze the console, leaving the HOME Menu stuck on the game's banner.
- Menu > Quit froze the console on the PC's "return to Windows?" question (no button worked, HOME included). Quit
  now opens the HOME Menu, like the HOME button; close the game there.
- The bottom screen no longer flashes its title panel ("Opening") during the swirl into a battle.
- A crash risk when opening the battle Magic menu, and two more in the snowboard, submarine and highway minigames:
  some files declared a function with a `float` parameter where its definition has an `int`, harmless on x86 but
  on the 3DS every later argument was read from the wrong place.
- Battle animation data decodes with the PC's shift semantics (x86 masks the shift count; ARM does not).
- The "M" in battle messages such as "Machine Gun" no longer touches the next letter.

### For developers

- Tests and detectors for the bug classes the console found: `tools/azahar-strict` (an Azahar build that logs every
  misaligned access the 3DS's CPU would fault on; the harness uses it by default), `tools/proto_abi_check.py`
  (declarations that disagree in the ARM calling convention, in CI), `SEMCHECK=1` with
  `tools/semcheck_report.py` (float-to-int, shift and division sites whose result differs between x86 and ARM),
  and `tools/detector_fixtures.py` (builds that crashed a real 3DS, each detector must still flag its crash).
- Frame-time measurement: `-DPERF_DETAIL` splits each frame into the game's logic, its limiter's wait, the
  Direct3D translation, the driver, the GPU and the end-of-frame work; `tools/perf_report.py` adds a pacing table
  and a double-pacer detector, and `tools/pacing_check.py` checks a run's frame rates and game speed.
- Hardware sessions: `tools/hw_ftp.py` pushes builds to a 3DS running ftpd and pulls the log, the performance
  session and new crash dumps; `tools/luma_dump.py` decodes a Luma3DS crash dump and says whether the crashed
  process is the game or a system process; `tools/cia_info.py` checks a CIA's header.
- `make O3DS_TEST=1 cia` builds a CIA that runs a New 3DS in its Old 3DS mode (268 MHz, no L2 cache, the Old 3DS
  memory layout) under its own title, the only Old 3DS test without an Old 3DS. The Old 3DS stays untested.
- Stereo: `tools/stereo_check.py` (both eyes identical at zero depth, depth probes, the UI band, halos, feet on the
  floor), and a PC 3D viewer: a debug build saves a stereo frame's scene and `tools/scene_viewer.py` turns it into a
  local HTML page (orbit view, anaglyph, side by side, a depth map by source). Its output holds game art and stays
  outside the repository.
- Test scenarios can write game state (`write_state`), save the game (`capture_save`) and start from save files;
  `tools/azahar_run.py` gained `--registry` and `--qt-u32`, and fails any run whose log has an `ASSERT FAILED`
  line.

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

[Unreleased]: https://github.com/jrbarkin/ff7-3ds/compare/v0.1.0-alpha.5...HEAD
[0.1.0-alpha.5]: https://github.com/jrbarkin/ff7-3ds/releases/tag/v0.1.0-alpha.5
