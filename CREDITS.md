# Credits

FF7-3DS stands on the work of others. Licenses and exact versions are in [THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md).

## Code that is in this repository

- **dudhasch and contributors, [ff7-pc-decomp](https://github.com/dudhasch/ff7-pc-decomp)**: the reconstructed PC source of Final Fantasy VII, vendored in `game/` (pinned revision in [game/UPSTREAM.md](game/UPSTREAM.md)). Their contribution is CC0; the underlying game belongs to Square Enix.
- **bhuiyah and contributors, [ff7-recomp-android](https://github.com/bhuiyah/ff7-recomp-android)** (GPL-3.0): the dual-screen companion view. `port/3ds/ui_state.*` and `port/3ds/ui_draw.c` are derived from it at commit 69e1951 and carry its copyright header. This is why the project as a whole is GPL-3.0.
- **devkitPro, libctru, Citro3D and Citro2D developers** (zlib): the 3DS SDK libraries linked into the build.
- **Xiph.Org Foundation**: libtheora, libogg and Tremor (libvorbisidec), linked for movies and music.
- **newlib and GCC contributors**: the C library and the compiler runtime linked into the build.

## References and tools, no code copied

- The **Azahar Emulator** and Citra contributors, for the emulator the test harness drives.
- **FFNx** (julianxhokaxhiu and contributors): its renderer behavior was consulted as a reference for blending. No FFNx code is in this repository.
- **ff9-3ds** (maurizi and contributors, GPL-3.0): the release method (prebuilt `.3dsx` and `.cia`, a build container with makerom and bannertool) is modelled on it; `config/ff7-3ds.rsf` and the Dockerfile's tool pins are adapted from its files (see [THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md)). Its scenario, profiling and hardware harness design were consulted as a reference.
- **makerom** (3DSGuy, Project_CTR, MIT) and **bannertool** (Steveice10, Epicpkmn11, MIT): build-time tools that package the `.cia`.
- **mcp-azahar** (michvllni and contributors) and **FF7Recomp** (jcoker85 and contributors): automation and input-capture ideas, reference only.
- The **ff7-flat-wiki** contributors, including Kero, Mirex, Aali, Terence Fergusson and myst6re; Niema Moshiri and the PyFF7 contributors; maciej-trebacz (LGP format); Q-Gears, Fenrir, Kujata and Makou Reactor contributors: published format research and test cases.

Final Fantasy VII, its assets, characters and underlying game implementation belong to Square Enix. This project is not affiliated with Square Enix or Nintendo.
