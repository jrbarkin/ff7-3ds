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
| sound | `sound_ndsp.c`, `sound_music.c`, `sound_midi.c`, `sound_timer.c` | sound effects on NDSP, music streamed from Ogg, and a silent MIDI output device that keeps the game's sequencer running on time |
| movie | `movie_player.c` | Theora video and Vorbis audio from `.ogv` files |
| gfx | `gfx_com.cpp`, `gfx_c3d.cpp`, `shaders/gfx.v.pica` | native objects behind the decomp's Direct3D 5 and DirectDraw call sites, and the Citro3D driver that draws them |
| UI | `ui_state.cpp`, `ui_draw.c` | the bottom screen: party, place, tabs, enemies and touch buttons |
| perf | `perf_log.c`, `perf_ctx.cpp` | frame timing written to `perf/session-*.csv` |

`port/include/` holds stand-ins for the Windows and DirectX *headers*: types and constants only. There is no
Win32 emulation layer.

### libctru, Citro3D, NDSP

devkitPro's libraries do the console work: libctru for services, threads and the file system, Citro3D and
Citro2D for GPU draw lists, NDSP for the DSP's audio mixer. Theora (libtheora, libogg) and Tremor decode movies
and music.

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
- **Data comes from the user's own copy.** Nothing from the game is in the repository or the release. The builder
  ([sd-setup.md](sd-setup.md)) copies the Steam Edition's data folders and converts the movies to Theora.
- **Verify deterministically against the PC game.** The same scripted scenario runs in Azahar and on the Steam PC
  game; frames, game state and draw-call traces are compared by tools with numeric thresholds
  ([testing-azahar.md](testing-azahar.md), [testing-pc.md](testing-pc.md)).
- **Reproducible builds in a pinned container.** [`tools/docker/Dockerfile`](../tools/docker/Dockerfile) starts
  from a devkitARM image pinned by digest; two clean builds must produce the same `.3dsx` byte for byte
  (`tools/ci_repro.sh`). See [build.md](build.md) and [releasing.md](releasing.md).
- **Measure on the device.** On-device frame-time logging ([performance-logging.md](performance-logging.md)) makes
  performance work data-driven once real hardware numbers exist.
