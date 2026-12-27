# Releasing

A release ships the **program**, prebuilt, and **no game files**, the way 3DS decomp ports usually do (the model
is [maurizi/ff9-3ds](https://github.com/maurizi/ff9-3ds)): the player downloads the program and a small
builder, makes the data from their own Steam Edition, and copies both to the SD card.

## Assets

| Asset | What it is |
| --- | --- |
| `ff7-3ds.3dsx` | The Homebrew Launcher build. Copy it to `sdmc:/3ds/ff7-3ds/`. |
| `ff7-3ds.cia` | The same program as an installable title (title id `000400000F7F7300`, unique id `0xF7F73`, product code `CTR-H-FF73`). Install with FBI; it starts from the HOME Menu, with an original banner and icon. It requests the New 3DS's 804 MHz mode, L2 cache and extended memory. |
| `ff7-3ds-builder-<version>-linux-x64.zip`, `ff7-3ds-builder-<version>-windows-x64.zip` | The standalone builder: `ff7-3ds-builder[.exe]` (PyInstaller onefile: `prepare_sd.py`, `movie_convert.py`, Python and a pinned static GPL ffmpeg with libtheora and libvorbis), `README.md`, `LICENSE`, `FFMPEG-LICENSE.txt` and `THIRD_PARTY_NOTICES.md`. Turns the user's Steam Edition into the SD card data folder with nothing to install. Built by `tools/builder/` (see [its README](../tools/builder/README.md)). |
| `ff7-3ds-builder-<version>.zip` | For advanced users: `prepare_sd.py` and `movie_convert.py` with a short README ([builder-readme.md](builder-readme.md)). Needs Python 3.10+ and FFmpeg. |
| `ff7-3ds-<version>-cia-qr.png` | The FBI QR code of this release's `ff7-3ds.cia` (made by `tools/make_qr.py`, also embedded in the release notes). |
| `SHA256SUMS` | sha256 of all the files above, in `sha256sum` format (`sha256sum -c SHA256SUMS`). |

Both program files read the game data from `sdmc:/3ds/ff7-3ds/data/`, including the data tables, which they read
from the player's `data/exe/ff7_en`. No asset contains game files: the program is the port plus the reconstructed
game code, and the builder only copies and converts what the user already owns. Versions before 0.1.0-alpha.5 had the
decomp's data arrays compiled in ([provenance.md](provenance.md)).

## Cutting a release

1. Make sure `main` is green (CI: the release and variant builds, `make cia`, `tools/bounds_check.py`,
   byte-identical rebuild, `tools/doc_check.py`, `tools/publication_scan.py`, `tools/ci_selftests.py`). With the
   game's `ff7_en` at hand also run `python3 tools/exe_data.py left --exe <path to ff7_en>` on the build.
2. In [CHANGELOG.md](../CHANGELOG.md), move the `Unreleased` entries under a new heading
   `## [X.Y.Z-pre.N] - YYYY-MM-DD - Title` (the text after the date becomes the release title) and update the
   comparison links at the bottom. The release notes are that section, with its wrapped lines joined
   (`tools/ci_release.py notes`).
3. Check the claims in [README.md](../README.md) (status, features) against what was actually observed, and
   regenerate the screenshots if the look changed (`tools/readme_media.py`).
4. Commit, then tag and push the tag (the owner does this; nothing is pushed automatically):

   ```sh
   git tag -a vX.Y.Z-pre.N -m "vX.Y.Z-pre.N"
   git push origin vX.Y.Z-pre.N
   ```

5. The `release` workflow ([.github/workflows/release.yml](../.github/workflows/release.yml)) runs on the tag:
   builds the container from `tools/docker/Dockerfile`, builds the `.3dsx` twice from clean and fails unless the two
   are byte-identical (`tools/ci_repro.sh`), builds the `.cia` from the same objects and packages the Python
   builder zip (job `build`); builds the standalone builder on an Ubuntu and a Windows runner (job `builder`, a
   matrix: `tools/builder/build.py` downloads the pinned ffmpeg, checks its sha256, runs PyInstaller and zips the
   result, then starts the unpacked program once); makes the per-version QR code with segno and appends an
   install section with it to the release notes, and writes `SHA256SUMS` over everything (job `package`); and
   publishes a GitHub Release, marked latest, with all the assets. Alpha and beta versions are deliberately not marked pre-release: GitHub's `/releases/latest/` URLs, which the README's FBI QR code uses, skip pre-releases. The version and the notes say alpha. It uses
   the `contents: write` permission only in its last job. The QR image is referenced by its release download URL,
   which exists once the release is published.
6. Open the release page and check the assets and notes. To rehearse without publishing, run the workflow by hand
   (Actions, `release`, Run workflow, give a version): it builds and uploads the files as a workflow artifact only.

Versions follow [Semantic Versioning](https://semver.org/); `0.x` with a `-alpha.N` suffix means unfinished.
Tags look like `v0.1.0-alpha.5`.

## The standalone builder

`tools/builder/` holds what a release needs to make `ff7-3ds-builder-<version>-<os>.zip`: `ff7-3ds-builder.spec`
(PyInstaller), `build.py`, `ffmpeg-pins.json` and the player README. PyInstaller builds only for the system it
runs on, so Linux x86_64 and Windows x64 are built on their own runners (macOS is possible with the same spec and a
macOS ffmpeg pin, but is not built or tested). Python is the runner's; PyInstaller 6.22.3 and segno 1.6.6 are
installed from pip in a venv at release time and not vendored.

- **ffmpeg** is a static GPL build with libtheora and libvorbis from [BtbN's FFmpeg-Builds][btbn], pinned to the
  monthly tag `autobuild-2026-10-31-12-59` (FFmpeg `n8.1.3-27-g8dca1586f4`) by URL and sha256 in
  `ffmpeg-pins.json`; `build.py` downloads it at release time and refuses a mismatch. To move to a newer ffmpeg,
  change the pins (url, sha256, archive prefix), build locally, run a few movies through it and compare with
  `tools/movie_convert.py --verify`, and update THIRD_PARTY_NOTICES.md.
- **Licensing.** FFmpeg built in its GPL configuration (x264, x265 and others) is GPL-3.0 (this build is GPL v3); the
  builder is GPL-3.0 as well, so shipping them together as one program is fine. The zip carries the project's
  `LICENSE`, ffmpeg's license text (`FFMPEG-LICENSE.txt`) and `THIRD_PARTY_NOTICES.md`, which points to the exact
  source (the FFmpeg commit and the build scripts of that tag). The builder runs ffmpeg as a separate process and
  never links it.
- **Local build** (Linux): `python3 -m venv ~/.local/share/ff7-3ds/venvs/builder`, `pip install pyinstaller==6.22.3`,
  then `~/.local/share/ff7-3ds/venvs/builder/bin/python tools/builder/build.py --version 0.1.0-alpha.5 --out <dir>`.
- The Windows builder is built and started by the workflow but has not been run against a Steam install by the
  author.

[btbn]: https://github.com/BtbN/FFmpeg-Builds

## Reproducibility

`SOURCE_DATE_EPOCH` is pinned in `tools/ci_repro.sh` because the performance log embeds `__DATE__` and `__TIME__`
as its build id. The `.3dsx` is compared byte for byte (the builders and the QR are not: PyInstaller output is not reproducible); the `.cia` is signed and packaged by `makerom` and is not
required to be identical across builds, but it is built from the same ELF, so it contains the same program.
Anyone can rebuild from the tag with `tools/dkp sh tools/ci_repro.sh` (it pins `SOURCE_DATE_EPOCH`; a plain
`make` embeds the day's date and differs) and compare the sha256 of `ff7-3ds.3dsx` with `SHA256SUMS`.

## Build the same files locally

```sh
tools/dkp make -j6          # ff7-3ds.3dsx
tools/dkp make cia          # ff7-3ds.cia
python3 tools/ci_release.py builder-zip 0.1.0-alpha.5 /tmp/ff7-3ds-builder-0.1.0-alpha.5.zip
python3 tools/make_qr.py 0.1.0-alpha.5 /tmp/qr.png     # needs segno (pip install segno)
```

`tools/dkp` builds `tools/docker/Dockerfile` the first time (it needs the network once), tags the image with the
file's hash and reuses it afterwards. The Dockerfile pins the devkitARM image by digest, builds makerom from a
pinned Project_CTR commit and checks bannertool's sha256, so the CIA tools cannot change underneath a release.

## Checking the CIA

What was verified for the first alpha (2026-12-06), on the file `make cia` produced:

- `makerom` builds it from the ELF with `config/ff7-3ds.rsf`; `ctrtool -v` reads it back with title id
  `000400000F7F7300`, product code `CTR-H-FF73`, name FF7-3DS, 804 MHz and L2 cache for the New 3DS, 124 MB
  extended memory, direct SD access, and the icon and banner in the ExeFS.
- `python3 tools/ci_cia_azahar.py ff7-3ds.cia <output folder>` installs it into Azahar (answering the install
  question as a player would) and plays `tools/scenarios/to_first_field.json` on the installed title: credits, title,
  NEW GAME, the opening movie and the first field, 28 of 28 steps. The game's log shows the New 3DS 804 MHz mode
  being enabled. This needs the game data, so it runs only on the owner's machine.
- On hardware: the CIA has been installed with FBI and played on a New 3DS since 2026-12-06. The first such run found
  crashes that were fixed the same day.

## Installing the CIA

Scan the release's QR code with FBI (Remote Install, Scan QR Code), or copy `ff7-3ds.cia` to the SD card and install
it from FBI's SD file browser (Luma3DS custom firmware). The README's QR code points at
`https://github.com/jrbarkin/ff7-3ds/releases/latest/download/ff7-3ds.cia`; that GitHub redirect has to be followed by
FBI, which is **not yet confirmed on hardware** (the per-version QR in each release's notes uses the plain download
URL, which GitHub also redirects to its CDN, so the same caveat applies). The QR installs the program only. It appears on the HOME Menu
as FF7-3DS. Uninstall it from FBI's titles list. Its save data stays on the SD card under
`sdmc:/3ds/ff7-3ds/save/`, shared with the `.3dsx` build.
