# SD card setup

FF7-3DS ships no game files. You build the SD card contents from your own copy of
FINAL FANTASY VII Steam Edition. The usual flow: download the builder for your OS from the release
(`ff7-3ds-builder-<version>-linux-x64.zip` or `-windows-x64.zip`: one program with Python and FFmpeg inside), run it
(it finds Steam by itself and asks for the SD card), then install the program: scan the release's QR code with FBI
to install `ff7-3ds.cia`, or copy `ff7-3ds.3dsx` to the card. The advanced Python zip
(`ff7-3ds-builder-<version>.zip`: `prepare_sd.py` and `movie_convert.py`) does the same with your own Python and
FFmpeg. Source builders run `tools/prepare_sd.py --build` from a checkout to build the program as well.

## Updating from 0.1.0-alpha.4 or earlier

Releases after alpha.4 read the game's data tables from your own PC executable, so the card needs one more file:
`sdmc:/3ds/ff7-3ds/data/exe/ff7_en`. Do one of these once:

- run the new release's builder on the card (or on your folder, then copy it over), or
- copy `ff7/resources/ff7_1.02/ff7_en` from the Steam Edition folder to `sdmc:/3ds/ff7-3ds/data/exe/ff7_en`
  (create the `exe` folder).

The file is copied byte for byte and has no extension. Without it, or with a different executable, the new program
stops at start and tells you to run the builder.

## What you need

- The Steam Edition installed (the folder that contains `FFVII.exe`; on Linux
  `~/.local/share/Steam/steamapps/common/FINAL FANTASY VII Steam Edition`).
- With the standalone builder, nothing else. With the Python zip or a checkout: Python 3.10 or newer and
  `ffmpeg`/`ffprobe` with libtheora and libvorbis (for the movies).  The builder uses its own bundled ffmpeg first
  and falls back to the one on `PATH` (or `--ffmpeg`/`--ffprobe` of `movie_convert.py`).
- About 1.6 GB free for the output (the SD card needs the full size; on btrfs/XFS the prepared folder itself
  takes almost no extra space because files are reflinked).

## Prepare

```
ff7-3ds-builder                      # finds Steam, asks for the SD card or a folder
ff7-3ds-builder --steam "<...>/FINAL FANTASY VII Steam Edition" --out ~/ff7-3ds-sd
python3 prepare_sd.py --steam "..." --out ~/ff7-3ds-sd      # the Python zip; from a checkout: tools/prepare_sd.py
```

**Finding Steam.** Without `--steam` the script looks in `~/.local/share/Steam`, `~/.steam/steam` and the Flatpak
`~/.var/app/com.valvesoftware.Steam/.local/share/Steam` (Linux), the default `Program Files (x86)\Steam` and the
Steam `InstallPath` in the registry (Windows; `winreg`), and `~/Library/Application Support/Steam` (macOS, untested);
reads `steamapps/libraryfolders.vdf` for the other libraries; and looks for `steamapps/common/FINAL FANTASY VII
Steam Edition` (or the `installdir` of `appmanifest_39140.acf`) in each. It prints what it found. With more than
one install it lists them and asks, unless you pass `--steam`. When nothing is found it asks for the folder.

**Finding the card.** Without `--out` it asks for the SD card or any folder and writes to
`<that folder>/3ds/ff7-3ds`. With no terminal to ask in (a script), it fails and tells you to pass both options.

`--out` becomes `sdmc:/3ds/ff7-3ds/`. The script:

1. Validates the install: the required data files exist (case-insensitively), the language is installed,
   `ff7/resources/ff7_1.02/ff7_en` is there (every `--lang` needs it), is a Windows executable and has the
   known SHA-256 (version 1.02 as Steam ships it; a different file is a warning that names Steam's "Verify integrity
   of game files", and the program checks the tables it reads from the file itself at start), and records the Steam
   build id when the appmanifest is found.
2. Copies (reflinks where the filesystem can) `battle cd field menu midi minigame sound wm music music_ogg png`
   and `lang-en` (without its raw movies) from `ff7/workingdir/data` into `<out>/data/`, keeping the on-disk
   spelling of every name, which the port's `plat_map_path` matches against (`port/3ds/file_paths.c`).
   It also copies `ff7_en` byte for byte to `<out>/data/exe/ff7_en`, which the program reads at start. That file is
   compared with the Steam copy on every run, and copied again when they differ.
3. Converts the movies with `tools/movie_convert.py` (in the same process) into `<out>/data/movies_3ds/` (106 `.ogv`, about 320 MB,
   several minutes the first time).
4. Writes `<out>/ff7-3ds-sd.json` (source, game version, per-folder file counts and sizes) and prints a size
   summary and the next steps.

Not copied: raw `movies`, `layout_pc`, other languages, the other executables. The Steam folder is only read, and
`--out` may not be inside it. The script is idempotent: files whose size and mtime match are skipped, movies
that are up to date are skipped, and the manifest stays byte-identical on a rerun.

Options: `--dry-run` (validate and report, write nothing), `--no-movies` (skip the conversion; cutscenes and
the intro will not play), `--lang xx` (default `en`), `--jobs N`, `--quality Q`, `--verify` (check an existing
`--out`; it reports a missing `data/exe/ff7_en`, and one, or your own, that is not the known 1.02 file), `--only NAME...` (convert only these movies; a quick test), `--build` (source builders: also build `ff7-3ds.3dsx` with `tools/dkp` and copy it into `--out`).

## Put it on the card

1. Copy the prepared folder to the card as `sdmc:/3ds/ff7-3ds/` (merge with an existing folder; saves live in
   `sdmc:/3ds/ff7-3ds/save/`). If you pointed the builder at the card itself, this is already done.
2. Get the program from the release: copy `ff7-3ds.3dsx` to the card (for example
   `sdmc:/3ds/ff7-3ds/ff7-3ds.3dsx`), or install `ff7-3ds.cia` with FBI: either scan the QR code of the README
   (FBI, Remote Install, Scan QR Code; the QR installs the program only) or copy the file to the card and open it
   from FBI's SD file browser. Both read `sdmc:/3ds/ff7-3ds/data/`.
3. Sound needs the DSP firmware: run DSP1 from the Homebrew Launcher once; it writes `sdmc:/3ds/dspfirm.cdc`.
   Without it the game runs silent. Azahar needs a dumped `dspfirm.cdc` in its emulated `sdmc:/3ds/` too.
4. Start the `.3dsx` from the Homebrew Launcher, or the installed title from the HOME Menu.

## Check (Azahar)

`tools/scenarios/sdprep_check.py --sd <out>` makes a reflinked copy of the Azahar profile template, points its
`sdmc/3ds/ff7-3ds/data` at `<out>/data`, and runs `tools/scenarios/sdprep_first_field.json` (credits, title,
NEW GAME, opening movie, field md1stin, walking). Exit 0 and `sdprep scenario: PASS` mean all 28 steps passed.
On an empty folder the same check fails: without `data/exe/ff7_en` the program stops at start and the first step
times out.

Observed on the owner's Steam copy (build 21140793): a first run of `prepare_sd.py` took the 250 data files by
reflink and converted 106 movies (868.6 MB to 335.7 MB); a second run copied and converted nothing and left the
manifest identical; the prepared `data/` folders are byte-identical (`diff -rq`) to the hand-built emulator
folder; the check passed 28/28 steps, and failed on an empty folder.

Observed with the standalone Linux builder (PyInstaller onefile, pinned ffmpeg n8.1.3, run with an empty `PATH`
so only the bundled ffmpeg could be used): with no `--steam` it found the Steam Edition, and
`--out ~/.local/share/ff7-3ds/builder-test --only eidoslogo opening` copied the 250 data files and converted two
movies; the check above (`sdprep_check.py --sd` on that folder) passed 28/28 steps. The Windows builder has not been
run: no Windows machine was available.
