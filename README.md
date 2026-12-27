<h1 align="center">FF7-3DS</h1>

<h3 align="center">A native Nintendo 3DS port of <i>Final Fantasy VII</i>, built on the reconstructed PC source.<br>Not an emulator. Bring your own Steam copy.</h3>

<p align="center">
  <a href="https://github.com/jrbarkin/ff7-3ds/actions/workflows/ci.yml"><img alt="CI" src="https://github.com/jrbarkin/ff7-3ds/actions/workflows/ci.yml/badge.svg"></a>
  <a href="LICENSE"><img alt="License: GPL-3.0" src="https://img.shields.io/badge/license-GPL--3.0-blue"></a>
  <img alt="Platform: Nintendo 3DS" src="https://img.shields.io/badge/platform-Nintendo%203DS-d12228">
  <img alt="Status: alpha" src="https://img.shields.io/badge/status-alpha-orange">
</p>

<p align="center">
  <img src="docs/media/clip-battle.gif" alt="The first battle, an attack, recorded in the Azahar emulator at the game's own speed" width="400"><br>
  <sub>Recorded in the Azahar emulator, top screen, at the game's own speed (battle: 15 fps).</sub>
</p>

<p align="center">
  <a href="#what-is-this">What is this</a> |
  <a href="#screenshots">Screenshots</a> |
  <a href="#features-and-status">Status</a> |
  <a href="#installation">Install</a> |
  <a href="#building">Build</a> |
  <a href="#controls">Controls</a> |
  <a href="#faq">FAQ</a>
</p>

> **Alpha.** Verified in the Azahar emulator from the title screen through the opening movie, the first field and
> the first battle, and back. On a real New 3DS it has been played from boot through the first reactor, including
> its boss battle, at the game's own speed. Expect crashes and missing features past that point.
> See [Features and status](#features-and-status).

## Contents

- [What is this](#what-is-this)
- [Screenshots](#screenshots)
- [Features and status](#features-and-status)
- [Installation](#installation)
- [Building](#building)
- [Controls](#controls)
- [Testing](#testing)
- [FAQ](#faq)
- [Contributing](#contributing)
- [How this was built (AI disclosure)](#how-this-was-built-ai-disclosure)
- [Credits](#credits)
- [Legal](#legal)

## What is this

FF7-3DS runs the game's own logic on the 3DS. The PC version of *Final Fantasy VII* (1998) has been
reconstructed as readable source code by the [ff7-pc-decomp](https://github.com/dudhasch/ff7-pc-decomp) project.
This project compiles that source for the 3DS's ARM11 CPU and replaces only the layer underneath it, which the
original took from Windows: Direct3D, DirectSound, DirectInput, WinMM, the registry and x86 assembly. In their
place are native 3DS services: Citro3D on the PICA200 GPU, NDSP for sound effects, Ogg music through Tremor,
Theora movies, and input from the Circle Pad, buttons and touch screen.

It is **not an emulator** and not a re-implementation of the game: fields, battles, menus and scripts are the PC
game's code, with its behaviour and its bugs. The architecture is in [docs/architecture.md](docs/architecture.md).

- **Faithful game logic.** Only the platform dependency is edited, in place and with minimal diffs.
- **A bottom-screen companion.** The touch screen shows the party, the current place and touch buttons, so the
  top screen stays for the game. The design is derived from
  [ff7-recomp-android](https://github.com/bhuiyah/ff7-recomp-android) (GPL-3.0).
- **Deterministic checks against the PC game.** Differences are caught by tools, not by eye: the same scripted
  scenario runs on the 3DS build (in the Azahar emulator) and on the Steam PC game, and frames, game state and
  draw-call traces are compared. See [docs/port-plan.md](docs/port-plan.md).
- **New 3DS first.** It targets the New 3DS family (New 3DS, New 3DS XL, New 2DS XL); the original 3DS family is
  secondary and untested. Stereoscopic 3D works in battles (the 3D slider switches it); fields are experimental.

## Screenshots

Recorded in the Azahar emulator, from this port running with the game data prepared from the author's own Steam
copy. The clips show the top screen at full speed (the game's own rates: fields 30 fps, battles and movies 15 fps);
real-hardware footage may follow. The stills are
captures from the same run. Regenerate with [`tools/readme_gifs.py`](tools/readme_gifs.py) and
[`tools/readme_media.py`](tools/readme_media.py).

<table>
  <tr>
    <td align="center"><img src="docs/media/3ds-title.png" alt="The title screen" width="400"><br><sub>Title screen</sub></td>
    <td align="center"><img src="docs/media/clip-movie.gif" alt="The opening movie over Midgar, recorded in Azahar" width="400"><br><sub>The opening movie (Midgar), 15 fps</sub></td>
  </tr>
  <tr>
    <td align="center"><img src="docs/media/clip-field.gif" alt="Walking down the first field, a Midgar reactor corridor, recorded in Azahar" width="400"><br><sub>Walking in the first field (md1stin), 30 fps</sub></td>
    <td align="center"><img src="docs/media/clip-battle.gif" alt="The first battle, an attack, recorded in Azahar" width="400"><br><sub>The first battle, an attack, 15 fps</sub></td>
  </tr>
  <tr>
    <td align="center"><img src="docs/media/3ds-field-ui.png" alt="Back on the field, the bottom screen shows the party and items" width="400"><br><sub>Back on the field: the companion UI shows the party and items</sub></td>
    <td align="center"><img src="docs/media/3ds-swirl.png" alt="The swirl transition into battle" width="400"><br><sub>The swirl transition into battle</sub></td>
  </tr>
</table>

### The PC game and the 3DS port, same frame

The same dialogue box in the same field, on the Steam PC game (left) and on this port in Azahar (right).

<p align="center"><img src="docs/media/pc-vs-3ds.png" alt="Side by side: the PC game and the 3DS port showing the same dialogue box" width="800"></p>

## Features and status

Everything below was **observed in the Azahar emulator** unless it says otherwise. On a real New 3DS (CIA installed
with FBI) the game has been played from boot through the first reactor and its boss battle. Measured there with the
on-device performance log: fields at 30 fps, battles at 15 and menus at 60 (the speeds the game itself asks for),
and movies at their full 15 fps.

| Area | State |
| --- | --- |
| Start-up: credits, title screen, NEW GAME | Works |
| Opening movie (all of it, Theora and Vorbis) | Works, at its full 15 fps on a New 3DS (each frame's texture upload takes about 2 ms there) |
| First field (`md1stin`): walking, scrolling, dialogue | Works. Text spacing was matched to the PC game's; compared by tool against PC captures |
| Battle swirl, first battle, results, return to the field | Works (checked by `tools/transition_check.py`) |
| Bottom-screen companion UI (party, items, enemies, touch buttons) | Works. It goes dark and quiet during movies |
| Sound effects (NDSP) and music (Ogg and WAV) | Work on the path above. The WAV tracks (the wind, among others) have not been checked by ear on a console. Sound needs `dspfirm.cdc` |
| Menus, saving and loading | Partly. Naming screens use the 3DS system keyboard (checked in Azahar) |
| The rest of the story, the world map, the minigames | Not played through. Expect crashes, wrong graphics and missing features |
| On-device performance log (`perf/session-*.csv`) | Works |
| Installable `.cia` (HOME Menu) | Installed with FBI and played on a New 3DS ([docs/releasing.md](docs/releasing.md)) |
| HOME button | Crash fixed in 0.1.0-alpha.5: about 110 presses on a New 3DS without one, and HOME then Close. Sleep mode and HOME while saving are not yet tried |
| Real New 3DS | Played from boot through the first reactor: game speed, movies, sound and quitting checked on the console. No other console model has been tried |
| Stereoscopic 3D | Battles: on with the 3D slider (the slider at 0 is plain 2D at no cost). Fields: experimental, off by default ([docs/stereo.md](docs/stereo.md)) |
| Old 3DS (and Old 2DS) | Untested. A test build that runs a New 3DS in its Old 3DS mode exists; by estimate battles and movies keep their speed and fields fall below 30 fps ([docs/testing-azahar.md](docs/testing-azahar.md#old-3ds)) |

Known issues and the performance plan are in [docs/backlog.md](docs/backlog.md); the direction is in
[ROADMAP.md](ROADMAP.md).

## Installation

A release ships the **program** (prebuilt) and a **builder** for Linux and Windows. The game's files and data come
from your own copy. In short: download the builder for your computer, run it (it finds your Steam copy by itself and asks for the SD card), then
install the program with FBI (scan the QR code below) or copy the `.3dsx`.

### What you need

- **Your own copy of FINAL FANTASY VII, Steam Edition (PC).** The builder takes everything from it: the game's
  archives, music and movies, and its executable `ff7_en`, from which the program reads the game's data tables.
- A 3DS (New 3DS family recommended) running custom firmware: **Luma3DS** with the **Homebrew Launcher**. Setting
  that up is outside this project; follow a current guide such as [3ds.hacks.guide](https://3ds.hacks.guide/).
- **DSP firmware dumped from your own console** (`dspfirm.cdc`) so there is sound. Run the **DSP1** homebrew from
  the Homebrew Launcher once; it writes `sdmc:/3ds/dspfirm.cdc`. Without that file the game runs silent. Azahar
  needs the same file in its emulated `sdmc:/3ds/`.
- An SD card with about 1.6 GB free, and a 64-bit Linux or Windows PC to prepare the data. The standalone builder
  has Python and FFmpeg inside, so there is nothing to install. (The advanced Python zip needs Python 3.10+ and
  FFmpeg with libtheora and libvorbis instead.)
- To install the `.cia`: FBI (or another CIA installer).

### 1. Download a release

From the [Releases page](https://github.com/jrbarkin/ff7-3ds/releases):

| File | What it is |
| --- | --- |
| `ff7-3ds-builder-<version>-linux-x64.zip`, `ff7-3ds-builder-<version>-windows-x64.zip` | The **builder** for your computer: a single program with Python and FFmpeg inside that turns your Steam copy into the SD card data. Nothing to install. (Windows build not yet tested by the author.) |
| `ff7-3ds.3dsx` | The program for the Homebrew Launcher |
| `ff7-3ds.cia` | The same program as an installable title: install it with FBI and start it from the HOME Menu (installed and played on a New 3DS) |
| `ff7-3ds-builder-<version>.zip` | Advanced: `prepare_sd.py` and `movie_convert.py` only (needs Python 3.10+ and FFmpeg) |
| `SHA256SUMS` | Checksums of all the files (`sha256sum -c SHA256SUMS`) |

You need the builder for your OS and **one** of the two program files. Both read the data from
`sdmc:/3ds/ff7-3ds/data/`.

### 2. Make the game data on your PC

> **Updating from 0.1.0-alpha.4 or earlier:** 0.1.0-alpha.5 and later need one more file on the card,
> `sdmc:/3ds/ff7-3ds/data/exe/ff7_en`. Run the new release's builder once on your card or folder, or copy that one
> file yourself: it is `ff7/resources/ff7_1.02/ff7_en` in your Steam Edition folder. Without it the new program
> stops at start and tells you to run the builder.

Put the SD card in the computer, unzip the builder and run `ff7-3ds-builder` (double click it on Windows; on Linux
`./ff7-3ds-builder` in a terminal). It looks for the Steam Edition in the usual places (the default Steam folders,
the Windows registry, and every library listed in Steam's `libraryfolders.vdf`), prints what it found, asks which
one if you have several, and asks for the SD card or any output folder. Then it copies the game's data folders and
`ff7_en`, and converts the movies for the 3DS (106 files, about 320 MB, several minutes the first time). The Steam folder is only
read, and a second run changes nothing. Nothing of this needs Steam to be running.

For scripts, or when the game is somewhere unusual, pass the folders yourself (the same options work on
`python3 prepare_sd.py` from the Python zip):

```sh
ff7-3ds-builder --steam "<...>/FINAL FANTASY VII Steam Edition" --out <SD>/3ds/ff7-3ds/
```

`--steam` is the Steam Edition install (the folder that contains `FFVII.exe`). `--out` becomes `sdmc:/3ds/ff7-3ds/`
and may not be inside the Steam folder; point it straight at the mounted SD card, or at a folder on your PC and copy
it over afterwards.

| flag | meaning |
| --- | --- |
| `--steam DIR` | the Steam Edition folder (default: found automatically) |
| `--out DIR` | where the data goes (default: asked) |
| `--dry-run` | validate the install and report what would happen; write nothing. Run this first. |
| `--no-movies` | skip the movie conversion (the intro and cutscenes will not play) |
| `--only NAME...` | convert only these movies, for a quick test |
| `--verify` | check an existing `--out` folder; write nothing |
| `--lang xx` | language folder to include (default `en`) |
| `--jobs N`, `--quality Q` | parallel movie encodes, and the Theora quality (see [docs/movies.md](docs/movies.md)) |
| `--build` | source builders only: also build `ff7-3ds.3dsx` with `tools/dkp` and copy it into `--out` |

More detail: [docs/sd-setup.md](docs/sd-setup.md). The standalone builder is built from
[tools/builder/](tools/builder/README.md).

### 3. Put it on the SD card

Copy the data folder and, for the `.3dsx`, the program. The finished card looks like this:

```
sdmc:/
  3ds/
    dspfirm.cdc                  from DSP1, for sound
    ff7-3ds/
      ff7-3ds.3dsx               the program (Homebrew Launcher; not needed if you install the .cia)
      ff7-3ds-sd.json            what prepare_sd.py wrote, and from where
      data/
        battle/ cd/ field/ lang-en/ menu/ midi/ minigame/ sound/ wm/ music/ music_ogg/ png/
        movies_3ds/              converted movies (*.ogv)
        exe/ff7_en               your copy of the PC executable; the program reads its data tables from it
      save/                      created by the game
      perf/                      session-<date>-<time>.csv, created by the game
      ff7.log                    created by the game
```

For the `.cia`, install it with FBI (copy it anywhere on the card and open it from FBI's SD file browser), or
without copying anything:

#### Install with FBI (QR)

On the 3DS open FBI, choose **Remote Install**, then **Scan QR Code**, and point the camera at this picture. It
always fetches the newest release:

![QR code of https://github.com/jrbarkin/ff7-3ds/releases/latest/download/ff7-3ds.cia](docs/media/qr-latest-cia.png)

`https://github.com/jrbarkin/ff7-3ds/releases/latest/download/ff7-3ds.cia`

- GitHub answers that address with a redirect to the file. FBI has to follow it; **this has not been confirmed on
  hardware yet**. If FBI refuses it, use the per-version QR code shown in each release's notes, or copy the
  `ff7-3ds.cia` from the release page to the card and install it from FBI's SD file browser.
- The QR code installs the **program only**. The game data still comes from the builder (step 2) and goes on the
  card as shown above.


### 4. Launch

- **`.3dsx`**: start the Homebrew Launcher and open **ff7-3ds**.
- **`.cia`**: open **FF7-3DS** on the HOME Menu.

The credits and the title screen come first. To leave the `.3dsx`, press START and SELECT together (or use
the HOME menu).

To test a build without touching the SD card, netload it: open the Homebrew Launcher's NetLoader (press Y) and
run, from a source checkout on a machine on the same network,

```sh
DKP_NETWORK=host tools/dkp 3dslink -a <3ds ip> ff7-3ds.3dsx
```

(`DKP_NETWORK=host` lets the container reach your network; the game data must already be on the card.)

### Logs

- `sdmc:/3ds/ff7-3ds/ff7.log`: the game's own log (what it opened, what failed, sound and movie status).
  Attach an excerpt to bug reports.
- `sdmc:/3ds/ff7-3ds/perf/session-*.csv`: one frame-timing log per boot, written every few seconds. Read it on
  the PC with `python3 tools/perf_report.py session-*.csv` ([docs/performance-logging.md](docs/performance-logging.md)).

### Troubleshooting

- **No sound:** `sdmc:/3ds/dspfirm.cdc` is missing. Dump it with DSP1. `ff7.log` then says
  `sound: ndspInit failed ... is sdmc:/3ds/dspfirm.cdc installed?`.
- **`Game data:` error on the bottom screen at start** (also after installing only a newer `.cia` or `.3dsx`):
  `data/exe/ff7_en` is missing, damaged or not the Steam Edition 1.02 file. Run the builder from the same release as
  the program again and copy its folder to the card.
- **Black screen, error text on the bottom screen, or a crash at start:** data is missing or in the wrong place.
  Read `ff7.log`: the last lines show what the game was doing and which file it could not open. Check the layout
  above (the folders go in `data/`, not in `ff7-3ds/` itself) and run
  `ff7-3ds-builder --verify --out ...`.
- **The opening and cutscenes are skipped or black:** the movies were not converted (`--no-movies`) or
  `data/movies_3ds/` was not copied.
- **Old 3DS (and Old 2DS):** supported only on paper and untested. The CPU is 268 MHz without the New 3DS's
  extra cache and memory, there are no ZL/ZR buttons, and fields are expected to run below their 30 fps. Expect
  slowness and possible out-of-memory failures. Reports are welcome (use the bug report form and attach the perf
  log).
- **Anything else:** the game is early and unfinished; see [Features and status](#features-and-status) and
  [docs/backlog.md](docs/backlog.md).

## Building

You only need this to change the code. The build uses a container based on a pinned devkitARM image, so only
Podman (or Docker with the same Dockerfile) and git are needed on the host:

```sh
tools/dkp make -j6                       # produces ff7-3ds.3dsx
tools/dkp make cia                       # produces ff7-3ds.cia (installable title)
tools/dkp make clean
tools/dkp make -j6 MEMDEBUG=1            # memory-debugging build
tools/dkp make -j6 EXTRA_DEFS="-DGFX_TRACE"   # a debug switch, see docs/build.md
tools/dkp make -j6 EXTRA_DEFS=-DPERF_OFF      # without the performance log
tools/dkp make -k -j6 compile            # compile every object, no link
```

`tools/dkp` runs [tools/docker/Dockerfile](tools/docker/Dockerfile) (devkitARM pinned by digest, plus makerom and
bannertool): it builds the image the first time (once, with network access) and runs your command in it with the
checkout mounted and no network. Each variant builds in its own folder under `build/`. See
[docs/build.md](docs/build.md). The same image builds the project in CI
([.github/workflows/ci.yml](.github/workflows/ci.yml)) and the releases
([.github/workflows/release.yml](.github/workflows/release.yml), [docs/releasing.md](docs/releasing.md)).

To prepare the SD data and build in one go: `python3 tools/prepare_sd.py --build --steam ... --out ...`.

## Controls

| 3DS | Game |
| --- | --- |
| Circle Pad, D-pad | move, cursor |
| A | Circle (confirm) |
| B | Cross (cancel) |
| X | Triangle (main menu) |
| Y | Square |
| L, R | L1, R1 |
| ZL, ZR (New 3DS) | L2, R2 |
| START | Start |
| SELECT | Select |
| START + SELECT | quit to the Homebrew Launcher |
| Touch screen | companion UI buttons (Menu and the others on the bottom screen) |

The bottom screen's **Mark** button, or the chord L+R+SELECT, writes a marker into the performance log ("this
felt slow"). In battle L+R is the flee command, so use the touch button there.

## Testing

The emulator harness runs the 3DS build headless in Azahar, injects input, reads game state and takes
screenshots. The PC tools drive the Steam Edition the same way, so the two can be compared.

```sh
python3 tools/azahar_run.py run ff7-3ds.3dsx <output folder> --scenario tools/scenarios/to_first_field.json
```

- [docs/testing-azahar.md](docs/testing-azahar.md): the Azahar harness and scenarios.
- [docs/testing-pc.md](docs/testing-pc.md): driving the PC game and paired comparison runs.
- [docs/performance-logging.md](docs/performance-logging.md): the on-device frame-time log and
  `tools/perf_report.py`.
- [docs/text-legibility.md](docs/text-legibility.md), [docs/movies.md](docs/movies.md): text and movie details.

These runs need the game data, so CI cannot run them; it builds the program and runs the checks that need no game
data. Run `python3 tools/publication_scan.py` before publishing anything: it checks the tracked tree for private
paths, secrets, retail data and large binaries.

## FAQ

**Is this an emulator?**
No. The game's code runs directly on the 3DS's ARM11 CPU, compiled from the reconstructed PC source. Only the
platform layer (graphics, sound, input, files) is new. The Azahar emulator appears here only as a test tool,
because that is how the port is checked without a console in the loop.

**Do I need the game?**
Yes. You need your own copy of FINAL FANTASY VII, Steam Edition (PC). The builder turns it into the data folder
for the SD card.

**Is any FF7 data in the repository?**
There are no game files: graphics, movies, music and models come from your own Steam copy. The decomp that the
program is built from reconstructs `ff7.exe`'s *code*, and it also carried some of the game's data as C arrays
(meshes, animations, course data, text). The program reads those data tables at start from your own `ff7_en`; the
source does not carry them. Single constants and arrays of 4 bytes or less, a few short tables (built by the code of
a function, or in files that are not part of the program), lists of file names and error messages are still in the
source. This repository's history starts with 0.1.0-alpha.5; earlier versions (0.1.0-alpha.1 to alpha.4) carried the
decomp's data arrays. The pictures in this README are our own emulator captures, which show the game rendered from the
author's own data.

**Does it run on an Old 3DS?**
Probably not well. The Old 3DS family is untested and supported only on paper: it has a 268 MHz CPU without the New
3DS's extra core, cache and memory. The New 3DS, New 3DS XL and New 2DS XL are the target. So far it has run on a
New 3DS only.

**Why is it called alpha?**
Because it has only been verified through the first battle in the emulator and the first reactor on a New 3DS, and
the port has had no human code review (see below). The rest of the game, the world map and the minigames are
untested, and speed on a real console has only been measured in the first reactor.

**What do the release downloads contain?**
The program (`ff7-3ds.3dsx` and `ff7-3ds.cia`), the builder for Linux and Windows
(`ff7-3ds-builder-<version>-linux-x64.zip`, `-windows-x64.zip`; and `ff7-3ds-builder-<version>.zip` for the Python
scripts alone), the FBI QR code of the `.cia` and `SHA256SUMS`. No game files: the builder makes the data folder
from your own Steam copy (the question above says which small pieces of data are still in the program). See
[docs/releasing.md](docs/releasing.md).

**`.3dsx` or `.cia`?**
Both are the same program. The `.3dsx` starts from the Homebrew Launcher; the `.cia` installs to the HOME Menu with
FBI and requests the New 3DS's 804 MHz mode, L2 cache and extended memory in its title header. Use whichever you
prefer; only the `.3dsx` has been the subject of the byte-identical rebuild check (the `.cia` is signed and packaged
per build).

## Contributing

Issues and pull requests are welcome, especially bug reports with a way to reproduce them. Read
[CONTRIBUTING.md](CONTRIBUTING.md), [docs/README.md](docs/README.md) (the documentation index) and
[docs/backlog.md](docs/backlog.md) first. Please follow the [Code of Conduct](CODE_OF_CONDUCT.md); security
problems go through [SECURITY.md](SECURITY.md). Releases are listed in [CHANGELOG.md](CHANGELOG.md).

## How this was built (AI disclosure)

This port was written with AI coding agents (Claude, by Anthropic), directed by the project owner using
multi-agent workflows. The code has **not** been reviewed line by line by an experienced human engineer.
It is checked by builds, scripted emulator runs and comparisons against the PC game, which catches a lot
but not everything. Expect rough edges, and review anything that matters to you before relying on it. The
decomp itself also says that many of its names and comments were AI-assisted.

## Credits

- [ff7-pc-decomp](https://github.com/dudhasch/ff7-pc-decomp) (dudhasch and contributors): the reconstructed PC source
  this port is built on.
- [ff7-recomp-android](https://github.com/bhuiyah/ff7-recomp-android) (bhuiyah and contributors, GPL-3.0): the
  companion UI the bottom screen is derived from.
- [ff9-3ds](https://github.com/maurizi/ff9-3ds) (maurizi and contributors, GPL-3.0): the release method and CIA
  tooling this project follows; `config/ff7-3ds.rsf` and the Dockerfile pins are adapted from it (see
  [docs/provenance.md](docs/provenance.md)). The container also builds [makerom](https://github.com/3DSGuy/Project_CTR)
  (MIT) and uses bannertool at build time.
- [devkitPro](https://devkitpro.org/), libctru, Citro3D and Citro2D; Xiph.Org's libtheora, libogg and Tremor; the
  [Azahar](https://github.com/azahar-emu/azahar) emulator used for testing.

The full list, with licenses, is in [CREDITS.md](CREDITS.md), [THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md) and
[docs/provenance.md](docs/provenance.md).

## Legal

*Final Fantasy VII* and all its code, names and assets are the property of Square Enix. This project is not
affiliated with or endorsed by Square Enix or Nintendo. It ships no game files and no Nintendo firmware or SDK
files; you need your own copy of the game and your own console or emulator setup. The screenshots show the game as
rendered from the author's own copy and belong to their rights holders.

`game/` is a vendored copy of ff7-pc-decomp, a reconstruction of Square Enix's code. Its author dedicates
their own contribution to the public domain under CC0 ([game/LICENSE](game/LICENSE)), but the underlying
rights in the game logic remain with Square Enix. The released program is compiled from that code; nothing here
grants any rights in the game itself.

The port's own code (`port/`, `tools/`, the build files and documentation) is licensed under the
[GNU General Public License, version 3](LICENSE), because the companion UI is derived from GPL-3.0 code.
Third-party components and their licenses are listed in [THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md)
and [CREDITS.md](CREDITS.md).
