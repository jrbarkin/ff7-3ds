# Third-party notices

This is the attribution inventory for the local 3DS build and its development tools. The project's own code is GPL-3.0 ([LICENSE](LICENSE)). Source-level records are in [docs/provenance.md](docs/provenance.md).

| Component | Origin and applicable text | Use |
| --- | --- | --- |
| libctru 2.7.0-1 | devkitPro and contributors, [release v2.7.0](https://github.com/devkitPro/libctru/tree/36fe1ada5b7ebe53ba4decda36d764a55f8fefb6), [notice](LICENSES/libctru.txt) | Linked SDK library for native 3DS graphics, HID, audio, clock, memory, applet and SD services. |
| Citro2D 1.7.0-1 | fincs and contributors, [release v1.7.0](https://github.com/devkitPro/citro2d/tree/147b02aae021da61b1f620446ad2892ecc45411e), [license](LICENSES/Citro2D.txt) | Linked PICA200 library for text and screen-space draws. |
| Citro3D 1.7.1-2 | fincs and contributors, [release v1.7.1](https://github.com/devkitPro/citro3d/tree/9f21cf7b380ce6f9e01a0420f19f0763e5443ca7), [license](LICENSES/Citro3D.txt) | Linked native renderer and matrix/texture utilities. |
| libtheora (decoder) 1.2.0alpha1-2 | Xiph.Org Foundation and contributors, [devkitPro package 3ds-libtheora](https://github.com/devkitPro/pacman-packages/tree/master/3ds/libtheora), BSD-3-Clause, [text below](#libtheora-license) | Linked `libtheoradec`: decodes the converted movies (docs/movies.md). |
| libogg 1.3.6-1 | Xiph.Org Foundation, [devkitPro package 3ds-libogg](https://github.com/devkitPro/pacman-packages/tree/master/3ds/libogg), BSD-3-Clause, [text below](#libogg-and-tremor-license) | Linked Ogg container layer for the music and the converted movies. |
| Tremor (libvorbisidec) 1.2.1-3 | Xiph.Org Foundation, [devkitPro package 3ds-libvorbisidec](https://github.com/devkitPro/pacman-packages/tree/master/3ds/libvorbisidec), BSD-3-Clause, [text below](#libogg-and-tremor-license) | Linked fixed-point Vorbis decoder for the music and the movies' sound. |
| devkitARM C runtime startup 1.2.6-1 | devkitPro, [release v1.2.6](https://github.com/devkitPro/devkitarm-crtls/tree/9788af74f0f3cfd903cffdc903d514fc073a0f95), [MPL 2.0](LICENSES/MPL-2.0.txt) | Standard 3DSX startup object and official linker specifications. |
| GCC 16.1 libgcc and compiler startup | Free Software Foundation and contributors, [release GCC 16.1](https://github.com/gcc-mirror/gcc/tree/6afcc4f6da931eb93f3ab001a0dd9650ea71d1ea), [GPLv3](LICENSES/GCC-GPL-3.0.txt) and [GCC Runtime Library Exception](LICENSES/GCC-Runtime-Library-Exception.txt) | Unmodified packaged compiler support objects, subject to applicable per-file terms. |
| newlib 4.6.0.20260123-5 | newlib contributors and devkitPro packaging, [package recipe and pinned source/patch hashes](https://github.com/devkitPro/pacman-packages/blob/5c46517a8a1a1f0939a90b8068655ea00fa125b9/devkitarm/newlib/PKGBUILD), [component notices](LICENSES/newlib.txt) | Linked C standard library, math and system-base support. |
| ff7-recomp-android companion view (bottom-screen UI) | bhuiyah and contributors, [commit 69e1951](https://github.com/bhuiyah/ff7-recomp-android/tree/69e19514ea512287b6a0f309f795df6ec03cf3f4), GPL-3.0 ([text](LICENSES/GPL-3.0.txt)); the owner approved copying with attribution | Design and game-state mapping from `companion.cpp`, `CompanionView.java`, `PanelButton.java` and `WorldMap.java`, reimplemented in `port/3ds/ui_state.*` and `port/3ds/ui_draw.c` (each carries the copyright and modification header). Because those files are derived from GPL-3.0 code, any binary containing them is GPL-3.0. |
| FF7 PC reconstruction (ff7-pc-decomp), vendored in `game/` | dudhasch and contributors, [pinned revision](https://github.com/dudhasch/ff7-pc-decomp/tree/927dc44f31a401107b0893104bf09b004548fab4), CC0 1.0 for the contributors' own work ([text](game/LICENSE)). The rights in the underlying game belong to Square Enix; the CC0 dedication cannot and does not grant them ([upstream legal notice](game/UPSTREAM-README.md)). | The game logic that the port compiles, with in-place changes to remove Windows and DirectX dependencies, and with the game's data tables removed from the current tree (read at start from the player's `ff7_en`; single constants, file names and a few short tables remain). Changes are diffs against the pinned import. |
| ff9-3ds release tooling (adapted) | maurizi and contributors, [commit 41c3c74](https://github.com/maurizi/ff9-3ds/tree/41c3c74c1796357582b188c4090d80af34e6caba), GPL-3.0 ([text](LICENSES/GPL-3.0.txt)) | `config/ff7-3ds.rsf` adapts the permission and system-call lists of its `config/ff9.rsf`; `tools/docker/Dockerfile` takes its makerom and bannertool build pins. The CIA make rules and the banner generator are rewritten, with original art. Details in [docs/provenance.md](docs/provenance.md). |
| makerom (Project_CTR) | 3DSGuy and contributors, [makerom-v0.19.0 at e8f5f52](https://github.com/3DSGuy/Project_CTR/tree/e8f5f529c54ff9b22a2491a480ffa69206bf7b19), MIT | Build-time tool in the build image: packages the `.cia`. Not linked; not shipped in releases. |
| bannertool 1.2.2 | Steveice10, Epicpkmn11 and contributors, [release v1.2.2](https://github.com/Epicpkmn11/bannertool/releases/tag/v1.2.2), MIT | Build-time tool in the build image: makes the HOME Menu banner and SMDH. Not linked; not shipped in releases. |
| Picasso, 3dsxtool and devkitARM build rules | devkitPro packages in the pinned image ([build](docs/build.md)) | Build-time tools only; the assembled shader is in the binary. |
| Azahar | [Azahar Emulator](https://github.com/Azahar-Emu/Azahar), GPL-2.0-or-later | Host-only test dependency, not distributed. |
| FFmpeg `n8.1.3-27-g8dca1586f4` static GPL build (libtheora, libvorbis, x264 and others), `ffmpeg` and `ffprobe` | FFmpeg developers and the bundled libraries' authors; build scripts by BtbN, [FFmpeg-Builds tag autobuild-2026-10-31-12-59](https://github.com/FFmpeg-Builds/FFmpeg-Builds/tree/autobuild-2026-10-31-12-59) (also at [BtbN/FFmpeg-Builds](https://github.com/BtbN/FFmpeg-Builds)); FFmpeg source at [commit 8dca1586f4](https://git.ffmpeg.org/gitweb/ffmpeg.git/commit/8dca1586f4). GPL-3.0 as built (the GPL and version 3 configure switches; each archive carries its `LICENSE.txt`, which is `FFMPEG-LICENSE.txt` in the builder zips). Pinned by url and sha256 in `tools/builder/ffmpeg-pins.json`. | Bundled, unmodified and as separate executables (never linked), inside `ff7-3ds-builder-<version>-linux-x64.zip` and `-windows-x64.zip` only: converts the movies to Theora. The corresponding source of this exact build is obtainable from the two links above; the builder zips also carry this notice file. Not in the `.3dsx` or `.cia`. |
| PyInstaller 6.22.3 (and the Python runtime it bundles) | PyInstaller Development Team, GPL-2.0-or-later with a bootloader exception that allows any program to be bundled; Python Software Foundation License | Build tool for the standalone builder; its bootloader and the Python runtime are inside `ff7-3ds-builder[.exe]`. Installed from pip at release time, not vendored. |
| segno 1.6.6 | Lars Heuer, BSD-3-Clause | Build-time only (`tools/make_qr.py`): writes the FBI QR code PNGs. Installed from pip, not vendored, not shipped. |
| Python, Pillow, Xvfb, ImageMagick, libXtst, system FFmpeg (libtheora, libvorbis) | Respective upstream projects and system packages | Host-only tools for conversion and testing. Never linked or distributed (the standalone builders ship the FFmpeg above instead). |

The SDK links use unmodified packaged libraries. [Credits](CREDITS.md) lists references separately.

No other third-party code is vendored: the port has no third-party source directory. Apart from the ff9-3ds release tooling adapted above, FFNx, ff9-3ds (its scenario, profiling and harness design), mcp-azahar, FF7Recomp, PyFF7 and the format wikis were consulted as references only, and nothing was copied from them. The `port/include` headers are original stand-ins that define Windows and DirectX types and constants only.

## License texts

The Xiph.Org libraries are linked into the 3DS executable, so their notices travel with any binary. The texts
below are copied verbatim from the pinned toolchain's packages
(`/opt/devkitpro/portlibs/3ds/licenses/3ds-<package>/COPYING`).

### libtheora license

```text
Copyright (C) 2002-2009 Xiph.org Foundation

Redistribution and use in source and binary forms, with or without
modification, are permitted provided that the following conditions
are met:

- Redistributions of source code must retain the above copyright
notice, this list of conditions and the following disclaimer.

- Redistributions in binary form must reproduce the above copyright
notice, this list of conditions and the following disclaimer in the
documentation and/or other materials provided with the distribution.

- Neither the name of the Xiph.org Foundation nor the names of its
contributors may be used to endorse or promote products derived from
this software without specific prior written permission.

THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS
``AS IS'' AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT
LIMITED TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR
A PARTICULAR PURPOSE ARE DISCLAIMED.  IN NO EVENT SHALL THE FOUNDATION
OR CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL,
SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT
LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE,
DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY
THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT
(INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE
OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
```

### libogg and Tremor license

The `3ds-libogg` and `3ds-libvorbisidec` (Tremor) packages carry the same text with this copyright line.

```text
Copyright (c) 2002, Xiph.org Foundation

Redistribution and use in source and binary forms, with or without
modification, are permitted provided that the following conditions
are met:

- Redistributions of source code must retain the above copyright
notice, this list of conditions and the following disclaimer.

- Redistributions in binary form must reproduce the above copyright
notice, this list of conditions and the following disclaimer in the
documentation and/or other materials provided with the distribution.

- Neither the name of the Xiph.org Foundation nor the names of its
contributors may be used to endorse or promote products derived from
this software without specific prior written permission.

THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS
``AS IS'' AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT
LIMITED TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR
A PARTICULAR PURPOSE ARE DISCLAIMED.  IN NO EVENT SHALL THE FOUNDATION
OR CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL,
SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT
LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE,
DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY
THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT
(INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE
OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
```
