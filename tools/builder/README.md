# FF7-3DS builder (standalone)

This program turns your own copy of FINAL FANTASY VII (Steam Edition, PC) into the data folder FF7-3DS reads from
your 3DS's SD card. Nothing to install: Python and ffmpeg are inside. It contains no game data and no game
program; the program (`ff7-3ds.3dsx` or `ff7-3ds.cia`) is a separate download on the same release page.

**Updating from 0.1.0-alpha.4 or earlier?** Releases after alpha.4 need `data/exe/ff7_en` on the card. Run this
builder once, or copy `ff7/resources/ff7_1.02/ff7_en` from your Steam Edition folder to
`3ds/ff7-3ds/data/exe/ff7_en` on the card.

## Use it

1. Install FINAL FANTASY VII from Steam (the 2013 "Steam Edition") and put your 3DS's SD card in the computer.
2. Run `ff7-3ds-builder` (double click it on Windows, or run it in a terminal on Linux). It finds the game in
   your Steam libraries by itself, then asks for the SD card (for example `E:\` or `/media/you/SDCARD`).
   It writes to `<card>/3ds/ff7-3ds`, copies about 1.2 GB of data, including the game's executable `ff7_en` (to
   `data/exe/ff7_en`; the program reads the game's data tables from it), and converts the 106 movies (several minutes;
   a rerun only does what is missing). Your Steam folder is only read.
3. Put the program on the card: either copy `ff7-3ds.3dsx` to `3ds/ff7-3ds/` on the card and start it from the
   Homebrew Launcher, or install `ff7-3ds.cia` with FBI (the release page has a QR code for it) and start it
   from the HOME Menu.
4. For sound, run the DSP1 homebrew once so `3ds/dspfirm.cdc` exists on the card.

From a terminal you can also pass options: `ff7-3ds-builder --steam "<Steam Edition folder>" --out <folder>`
(use `--steam` when the game is somewhere unusual or you have several copies), `--dry-run` (check, write
nothing), `--no-movies`, `--only opening eidoslogo` (convert just these movies), `--verify`, `--lang xx`.
Output lands in `--out` exactly as `sdmc:/3ds/ff7-3ds/` should look.

## Notes

- Needs a 64-bit Linux or Windows computer, about 1.6 GB free on the card, and a few hundred MB of temporary
  space: the program unpacks itself on every start, so the first seconds are quiet.
- Windows may warn about an unsigned program (SmartScreen: More info, Run anyway), and antivirus tools are
  sometimes wary of single-file Python programs. The release's `SHA256SUMS` lets you check the download.
- Windows is untested by the author at the time of writing; please report problems on the issue tracker.
- Licenses: the builder is GPL-3.0 (`LICENSE`). The bundled ffmpeg is a GPL build (libtheora, libvorbis, x264 and
  more): its license is `FFMPEG-LICENSE.txt`, and `THIRD_PARTY_NOTICES.md` says where its exact source is. You
  can build the same thing yourself from the project's `tools/builder/`.

Project page and full guide: https://github.com/jrbarkin/ff7-3ds
