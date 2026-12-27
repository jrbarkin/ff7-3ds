# FF7-3DS builder

This zip is the advanced version of the builder: two Python scripts. Most people want the standalone
`ff7-3ds-builder-<version>-<your OS>.zip` from the same release page instead (no Python or FFmpeg to install).

This zip turns your own copy of FINAL FANTASY VII (Steam Edition, PC) into the data folder FF7-3DS reads from the
SD card. It contains no game data and no program: download `ff7-3ds.3dsx` and/or `ff7-3ds.cia` from the same
release page.

## Updating from 0.1.0-alpha.4 or earlier

Releases after alpha.4 need one more file on the card, `sdmc:/3ds/ff7-3ds/data/exe/ff7_en`. Run this builder once
on your card or folder, or copy `ff7/resources/ff7_1.02/ff7_en` from the Steam Edition folder there yourself.
Without it the new program stops at start.

## You need

- Python 3.10 or newer.
- FFmpeg and FFprobe with libtheora and libvorbis (to convert the movies; skip them with `--no-movies`, but then
  the opening and the cutscenes do not play).
- The Steam Edition installed: the folder that contains `FFVII.exe` (on Linux
  `~/.local/share/Steam/steamapps/common/FINAL FANTASY VII Steam Edition`).
- About 1.6 GB of free space for the output.

## Run it

```sh
python3 prepare_sd.py --dry-run --out ff7-3ds
python3 prepare_sd.py           --out ff7-3ds
```

Without `--steam` it finds the Steam Edition itself (pass `--steam "<...>/FINAL FANTASY VII Steam Edition"` if
it cannot, or to choose between several); without `--out` it asks for the SD card or a folder.
Run the first line to check the install. The second copies the data folders and the game's executable `ff7_en`
(to `data/exe/ff7_en`; the program reads the game's data tables from it) and converts 106 movies (about
320 MB, several minutes). The Steam folder is only read. `--out` becomes `sdmc:/3ds/ff7-3ds/` and may not be inside
the Steam folder. A second run changes nothing. `python3 prepare_sd.py --verify --steam ... --out ...` checks an
existing folder.

## Put it on the SD card

1. Copy the contents of the `ff7-3ds` folder you made to `sdmc:/3ds/ff7-3ds/` on the card.
2. Either copy `ff7-3ds.3dsx` to `sdmc:/3ds/ff7-3ds/` and start it from the Homebrew Launcher, or install
   `ff7-3ds.cia` with FBI and start it from the HOME Menu. Both read `sdmc:/3ds/ff7-3ds/data/`.
3. For sound, run the DSP1 homebrew once so `sdmc:/3ds/dspfirm.cdc` exists.

The full guide, the controls and troubleshooting are in the project README
(https://github.com/jrbarkin/ff7-3ds). License: GPL-3.0 (the `LICENSE` file in this zip).
