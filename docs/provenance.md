# Provenance

Where the code in this repository comes from, and under what terms. Full license texts are in
[LICENSES/](../LICENSES) and the attribution inventory is in [THIRD_PARTY_NOTICES.md](../THIRD_PARTY_NOTICES.md).

| Path | Origin | Terms |
| --- | --- | --- |
| `game/src`, `game/include`, `game/config/objects.tsv` | [ff7-pc-decomp](https://github.com/dudhasch/ff7-pc-decomp) at `927dc44f31a401107b0893104bf09b004548fab4`, vendored. Upstream at that commit is the baseline: every difference from it is a port change. This repository's history starts after many of those changes, so compare with upstream's own checkout. | The upstream author's contribution is CC0 ([game/LICENSE](../game/LICENSE)). The game logic it reconstructs belongs to Square Enix, which the dedication cannot change. |
| `port/3ds/ui_state.*`, `port/3ds/ui_draw.c` | Derived from the companion view of [ff7-recomp-android](https://github.com/bhuiyah/ff7-recomp-android) at `69e19514ea512287b6a0f309f795df6ec03cf3f4`; each file carries the copyright and modification header. | GPL-3.0-only. The project as a whole is therefore GPL-3.0. |
| the rest of `port/` (platform layer, drivers, shaders), `Makefile`, `tools/`, `docs/` | Written for this project, with AI coding agents (see the README disclosure). Windows and DirectX header stand-ins in `port/include` define types and constants only. | GPL-3.0 |
| `config/ff7-3ds.rsf`, `tools/docker/Dockerfile`, `tools/make_banner.py`, the CIA rules of the `Makefile` | The release method (a prebuilt `.3dsx` and `.cia`, a build container with makerom and bannertool, a generated banner and chime, a title spec) follows [maurizi/ff9-3ds](https://github.com/maurizi/ff9-3ds) (GPL-3.0). The rsf's permission and system-call lists are adapted from its `config/ff9.rsf`; the Dockerfile pins (Project_CTR makerom-v0.19.0 commit `e8f5f529c54ff9b22a2491a480ffa69206bf7b19`, bannertool 1.2.2 sha256) are taken from its `tools/docker/Dockerfile`, here on top of this project's own pinned devkitARM digest; the CIA make rules and the banner generator (with a different picture: a blue gradient and plain white text) are rewritten for this project. The banner and icon are a four-corner blue gradient (the game's default window colours, bare numbers) with plain white text in a built-in 5x7 pixel font; there are no Square Enix logos or game art in them. | GPL-3.0 |
| `docs/media/*.png` | Captures of this port running in the Azahar emulator (`tools/readme_media.py`), and original composed art. They show *Final Fantasy VII* artwork rendered from the owner's own game data, plus one capture of the PC game for comparison; no game asset file is in the repository. | GPL-3.0 for the composition; the artwork shown belongs to Square Enix. |
| `LICENSES/` | License texts of the linked SDK, C runtime and compiler runtime. | Their own licenses. |

References consulted for behavior and formats, with nothing copied: the ff7-flat-wiki, PyFF7, the LGP
format specification, Q-Gears, Fenrir, Kujata, Makou Reactor, FFNx, mcp-azahar and FF7Recomp (ff9-3ds
is a reference for the harness design, and the source of the release files listed above).
See [CREDITS.md](../CREDITS.md).

No game files are in the repository: no archives, movies, music, executables, saves, screenshots from the retail
game or firmware.

This repository's history starts with 0.1.0-alpha.5. Earlier versions (0.1.0-alpha.1 to alpha.4), in their source and
in their programs, carried the decomp's data arrays: meshes, animations, course data and text of the game, as C
arrays. Since alpha.5 the source does not carry these data tables (one the PC fills at run time,
`g_FieldGatewayArrowQuads`, stays); the program reads them at start from the player's own `ff7_en`, and the generated
`port/3ds/exe_data_table.c` holds only their addresses, sizes and one CRC32 each. Still in the source: single
constants and arrays of 4 bytes or less (about 1,700 non-zero bytes), a few short tables (built by the code of a
function, or in files that are not part of the program), lists of file names and the sound driver's error messages.
`python3 tools/publication_scan.py` checks the tree and fails on private paths, secrets, retail file types and large
binaries.
