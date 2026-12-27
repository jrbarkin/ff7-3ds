# Architecture

FF7-3DS is the reconstructed PC source of *Final Fantasy VII* ([ff7-pc-decomp](https://github.com/dudhasch/ff7-pc-decomp))
compiled natively for the Nintendo 3DS's ARM11 CPU, with the platform layer under it replaced by 3DS code. This
page shows the layers, where each lives in the tree, and the design decisions that shape the rest. The step-by-step
plan and the rules for contributors are in [port-plan.md](port-plan.md).

## Layers

```
 +--------------------------------------------------------------------------------------+
 | Decomp game code                                game/src/ff7, game/src/lib           |
 |   field, battle, menus, world map, minigames, the engine's own driver tables          |
 |   (the PC game's logic, edited in place only where a Windows dependency has to go)    |
 +--------------------------------------------------------------------------------------+
        | calls the decomp's own function names and COM-shaped interfaces (unchanged)
        v
 +--------------------------------------------------------------------------------------+
 | Port platform layer                             port/3ds, port/include, port/shaders |
 |   shell     entry point, main loop, log, config, registry stand-in, threads, timers   |
 |   file      Steam Edition paths -> sdmc:/3ds/ff7-3ds/data, case-insensitive lookup    |
 |   input     buttons, Circle Pad, touch -> the game's input state                      |
 |   sound     sound effects (NDSP), music (Ogg via Tremor), MIDI timing device          |
 |   movie     Theora video + Vorbis audio decode, frame upload                          |
 |   gfx       Direct3D 5 / DirectDraw call sites -> native objects -> Citro3D driver    |
 |   UI        bottom-screen companion UI (Citro2D), touch buttons                       |
 |   perf      frame-time logging to the SD card                                         |
 +--------------------------------------------------------------------------------------+
        | libctru calls, Citro3D / Citro2D draw lists, NDSP buffers
        v
 +--------------------------------------------------------------------------------------+
 | libctru, Citro3D / Citro2D, NDSP, libtheora, Tremor           (devkitPro portlibs)   |
 +--------------------------------------------------------------------------------------+
        | GPU command lists, DSP audio buffers, HID and file services
        v
 +--------------------------------------------------------------------------------------+
 | Hardware: ARM11 (268 MHz, or 804 MHz on New 3DS), PICA200 GPU, DSP, two screens      |
 +--------------------------------------------------------------------------------------+
```

### Decomp game code

`game/` is a vendored copy of ff7-pc-decomp (see [provenance.md](provenance.md)). The decomp is 32-bit
little-endian like the ARM11, so pointers, `long`, struct layout and the game's data files carry over unchanged.
The Makefile compiles it with the flags that reproduce MSVC's behaviour the code relies on: signed `char`,
wrapping signed arithmetic, type punning, null-tolerant reads, and globals kept in declaration order.

### Port platform layer

Everything the PC game took from Windows is answered by `port/3ds/`:

| Area | Files (in `port/3ds/`) | What it does |
| --- | --- | --- |
| shell | `shell_platform.c`, `shell_threads.c`, `shell_registry.c`, `platform.h` | start-up, the frame loop, logging to `ff7.log`, a registry stand-in for the game's settings, threads and timers; `platform.h` is the contract between areas |
| file | `file_paths.c`, `file_dir.c`, `file_fdcache.c` | maps the PC's path spellings onto the SD card's `data/` tree with a case-insensitive lookup, plus directory listing and a file-handle cache |
| input | `input_3ds.c`, `input_native.h` | native 3DS input: buttons, Circle Pad and touch through a remappable action map straight into the game's held and pressed words (no PC keyboard, joystick or mouse layer), `controls.cfg`; see [input.md](input.md) |
| sound | `sound_ndsp.c`, `sound_music.c`, `sound_midi.c`, `sound_timer.c`, `apt_suspend.c` | sound effects on NDSP, music streamed from Ogg, a silent MIDI output device that keeps the game's sequencer running on time, and the audio threads' suspend handling (below) |
| movie | `movie_player.c` | Theora video and Vorbis audio from `.ogv` files |
| gfx | `gfx_com.cpp`, `gfx_c3d.cpp`, `shaders/gfx.v.pica` | native objects behind the decomp's Direct3D 5 and DirectDraw call sites, and the Citro3D driver that draws them |
| UI | `ui_state.cpp`, `ui_draw.c` | the bottom screen: party, place, tabs, enemies and touch buttons |
| perf | `perf_log.c`, `perf_ctx.cpp` | frame timing written to `perf/session-*.csv` |

`port/include/` holds stand-ins for the Windows and DirectX *headers*: types and constants only. There is no
Win32 emulation layer.

### The game's data tables

The decomp carried some of the game's data (meshes, animations, course data, text) as C arrays. In this tree the
data tables (arrays and structs of 5 bytes or more) are storage with no numbers, marked `EXE_DATA` so that they stay
in `.data` in their declaration order (the game indexes past one global into the next). A table with pointers keeps
them in its initialiser and has zeros for everything else. The first thing `main` does is read their contents from the
player's `data/exe/ff7_en`: the Steam 1.02 executable holds the same bytes at the virtual addresses noted beside each
global. A generated table in the port lists destination, address and size of each run of bytes and one CRC32 per array
over all its runs, and no game data. `tools/exe_data.py left` reads a built program and lists any table that still
carries the exe's bytes.
A missing or different file stops the program with an error; it never runs with empty or partial tables.

### libctru, Citro3D, NDSP

devkitPro's libraries do the console work: libctru for services, threads and the file system, Citro3D and
Citro2D for GPU draw lists, NDSP for the DSP's audio mixer. Theora (libtheora, libogg) and Tremor decode movies
and music.

### Suspend: HOME, sleep and the DSP

When the HOME Menu opens (also for system applets and system sleep), libctru first calls the APT hooks
(`APTHOOK_ONSUSPEND`), then `aptDspSleep`. That runs the DSP hooks with `DSPHOOK_ONSLEEP`: NDSP's hook stops NDSP
and saves its state. Then the dsp service unloads the game's DSP component so the HOME Menu can load its own. On
the way back, `aptDspWakeup` reloads the component and runs the hooks with `DSPHOOK_ONWAKEUP`, and NDSP restarts.
HOME runs all of this on the main thread inside `aptMainLoop`. System sleep runs the APT hooks there too, and the
DSP hooks on libctru's APT thread. libctru calls the newest DSP hook first.

#### SD files (GitHub issue #6)

Pressing HOME could make the HOME Menu itself panic (svcBreak in `menu`). Measured on a New 3DS: the HOME Menu
opens its Play Coins file (shared extdata, `gamecoin.dat`) while our title is suspended, that open returned
`0xD860466C` (FS module, "out of resource", description 620), and the HOME Menu answers it with svcBreak. The FS
system module serves every program, and the game held 12 SD files open in it all the time, 14 or 15 with the perf
CSV, a movie and a music track. A custom HOME Menu theme and a running movie made the panic more likely. Whether
the FS module is short of memory or of handles is not known. On a New 3DS with a custom theme (2026-12-26) about 110
HOME presses did not crash it; sleep mode, HOME while saving and other models are not tried.

`port/3ds/fs_handles.c` wraps libctru's file calls at link time (`--wrap`), so it covers `open`, `fopen` and every
other user without changing them: the archives, the movie, the music tracks, `ff7.log`, the perf CSV and saves.
`FSUSER_OpenFile` returns a stand-in handle and keeps the archive, path and flags; the real file behind it can be
closed between any two calls and is opened again by the next. Positions need no work: every read and write gives its
offset, and the buffers are in our memory. The link fails if libctru pulls in an `FSFILE_` function that is not
wrapped.

- **Suspend.** The APT hook, which HOME, library applets (the keyboard) and system sleep run first, before the
  screens are handed over, closes every file, flushing written ones. It waits for a read or write in flight (the perf
  writer's `fsync`, for example). Until the matching restore or wakeup, a call opens its file, works and closes it
  again, so no thread blocks and nothing stays open. HOME then Close gets no restore: the shutdown's log lines and
  writes work this way too.
- **While playing** at most 4 read-only files are open (`FS_RO_LIMIT`), the least recently used is closed first.
  `ff7.log`, the perf CSV and a save being written are not counted. Why 4: in `first_battle.json` in Azahar, of the
  uses of an already used file, 1,000 and more were of the last one and 12 in the whole run went past the fourth. A
  run of about 6 minutes so reopened 12 times, at about 13 ms each in Azahar (24-28 ms at most; a console's cost is
  not measured): none during the battle load, one on the return to the field and two in its first 10 s. The movie's
  sound queue never ran dry and the music had no underrun.
- **A refused open is tried again.** A read that fails crashes the game: the fd cache reports it as the end of the file
  and `ReadFileDataPartial` ignores a short archive read. Before this layer a read needed no open; now one after a
  suspend or an eviction does, from the FS module that answered "out of resource" on the console. So a failed open
  closes our other idle read-only files and is tried again after pauses of 1, 2, 4 ... 512 ms (about 1 s in all),
  and a suspend in that time waits for it. A reopen does so for every error but "not found", a first open only for
  "out of resource". `ff7.log` gets `opened on a retry` with the first error. No reopen has been seen to fail on a
  console; the failure was reproduced by injecting it in Azahar, and the retry is tested on the host.
- **A reopen never creates a file.** If it still fails (file removed, card pulled, FS short for over 1 s), that read or
  write fails, `ff7.log` gets one line per file, and the next call tries again. The game does not recover from a failed
  read. A read-only file whose size differs after a suspend is logged.
- **The SD archive stays open.** libctru's `sdmc` device keeps the `FS_Archive` value and has no way to take a new
  one; unmounting the device under open descriptors and another thread's `stat` is not safe. No directory is held:
  the port's directory scans close theirs before they return.

`make EXTRA_DEFS="-DFS_COUNT"` logs what is open at both ends of each suspend, and reopen statistics;
`tools/fs_suspend_check.py` fails if anything is held. `tools/fs_handles_test.c` (in `ci_selftests.py`) tests the
layer against a mock FS module.

#### The DSP

Alpha.4 explained the panic by the music worker's `DSP_FlushDataCache` calls while the HOME Menu set up the DSP.
That was wrong. `port/3ds/apt_suspend.c` still keeps our threads off the DSP while it sleeps, which is harmless and
keeps them away from hardware that is not ours then:

- A DSP hook installed after `ndspInit` runs before NDSP's hook. On sleep it parks every registered thread at its
  checkpoint, which lies outside any DSP or NDSP call: the music worker (`sound_music.c`) and the sound timer thread
  that runs the game's streaming callbacks (`sound_timer.c`). It waits at most 500 ms and logs any thread that
  missed the limit. Then it takes the flush lock once, so no flush is still in flight.
- A DSP hook installed before `ndspInit` runs after NDSP's hook. On wakeup NDSP is up again. This hook logs
  `apt: dsp wakeup: NDSP is up again; N DSP service calls from our threads while the DSP slept`.
- The main loop resumes the parked threads each time `aptMainLoop` returns (by then every hook has run):
  `apt: resumed our DSP threads`, then `apt: 1 s after resume: ... +N decoded frames, +N underruns`.
- The movie player decodes on the main thread, which is not parked. While the DSP sleeps (system sleep: DSP hooks on
  the APT thread), its flush goes through `svcFlushProcessDataCache` instead: the same cache flush, by the kernel.
- An APT hook logs suspend, restore, sleep, wakeup and exit with the game mode and the music state.

The sound effect paths make no dsp service calls (their flushes go through the gsp service), and NDSP's channel
calls only take a lock.

`make EXTRA_DEFS="-DAPT_SUSPEND_SIM"` simulates HOME in Azahar, which has no HOME Menu. When the first music track
opens, the music worker asks the main loop for the suspend and waits until it begins, so the suspend falls in the
worker's first decoding burst. It also fires after 3 s of a movie, of a field with music and of a battle. The main
loop runs our APT hook, calls libctru's `aptDspSleep`, holds 2 s, calls `aptDspWakeup` and runs the hook again, in
the order of `aptJumpToHomeMenu`. Adding
`-DAPT_SUSPEND_NOPARK` gives the probe build: no parking and no diversion, which is the old behaviour, with the same
counters. See [testing-azahar.md](testing-azahar.md) for the runs.

### PICA200

The 3DS GPU is a fixed-function pipeline with one programmable vertex shader (`port/shaders/gfx.v.pica`,
assembled with Picasso). The game's 640x480 screen-space vertices go through that shader, which only applies the
projection that fits the 640x480 frame into the centred 320x240 area of the 400x240 top screen.

## Design decisions

- **Port the decomp, do not rewrite the game.** The game's behaviour comes from the reconstructed code, so it
  matches the PC version by construction wherever the platform layer is faithful. The earlier hand-written engine
  was removed for this reason. See [port-plan.md](port-plan.md).
- **Edit in place, keep names and signatures.** Port changes are small diffs against the vendored decomp, so
  upstream updates can be merged and every change is visible.
- **No Win32 emulation layer.** Windows, DirectX, WinMM and x86 assembly are replaced by native 3DS code.
  `PORT-STUB(<area>)` marks every first-pass gap (`grep -rn PORT-STUB game port`).
- **One graphics driver.** The 3DS build binds only the Citro3D driver; the OpenGL and software back ends are
  excluded in `port/exclude/`. The D3D5 batch compiler above it still runs unchanged, so graphics currently go
  through a translation layer. Collapsing it is the first item of the performance track in
  [backlog.md](backlog.md).
- **The top screen is the game, the bottom screen is a companion.** The game's 4:3 frame is drawn at 640x480 and
  filtered down into the centre of the 400x240 top screen. The bottom screen shows the party, place and touch
  buttons ([ff7-recomp-android](https://github.com/bhuiyah/ff7-recomp-android) design, GPL-3.0, see
  [provenance.md](provenance.md)), and goes quiet during movies.
- **Data comes from the user's own copy.** The builder ([sd-setup.md](sd-setup.md)) copies the Steam Edition's data
  folders and its executable `ff7_en`, and converts the movies to Theora. What the source still holds, and what versions
  before 0.1.0-alpha.5 carried, is recorded in [provenance.md](provenance.md).
- **Verify deterministically against the PC game.** The same scripted scenario runs in Azahar and on the Steam PC
  game; frames, game state and draw-call traces are compared by tools with numeric thresholds
  ([testing-azahar.md](testing-azahar.md), [testing-pc.md](testing-pc.md)).
- **Reproducible builds in a pinned container.** [`tools/docker/Dockerfile`](../tools/docker/Dockerfile) starts
  from a devkitARM image pinned by digest; two clean builds must produce the same `.3dsx` byte for byte
  (`tools/ci_repro.sh`). See [build.md](build.md) and [releasing.md](releasing.md).
- **Measure on the device.** On-device frame-time logging ([performance-logging.md](performance-logging.md)) makes
  performance work data-driven once real hardware numbers exist.
