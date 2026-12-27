# Port plan: ff7-pc-decomp on the 3DS

Since 2026-12-05 the project ports the [ff7-pc-decomp](../game/UPSTREAM.md) game source to the 3DS. A
hand-written engine existed earlier and has been removed.

## Shape

- `game/` holds the decomp, taken from upstream commit `927dc44` (see `game/UPSTREAM.md`). Port changes edit those
  files in place; compare with that upstream commit to see them. Keep every function and global name and signature that other files use.
- The decomp is 32-bit little-endian, like the ARM11, so pointers, `long`, struct layout and data files
  carry over. GCC for ARMv6K builds it with the flags in the `Makefile` (`-fsigned-char -fwrapv
  -fno-strict-aliasing -fno-delete-null-pointer-checks`).
- Only the platform layer is replaced: Windows, DirectDraw/Direct3D, DirectSound, DirectInput, WinMM,
  the registry and x86 inline assembly. Each affected function body is rewritten to call libctru,
  Citro3D, NDSP or `port/3ds/platform.h`. No Win32 API emulation layer. `port/include/` provides Windows
  *types and constants* only.
- The graphics back end is a new driver that fills the decomp's existing 0xF0-byte driver ops table
  (beside the Direct3D, software and OpenGL binders) and draws with Citro3D.
- Game data is the Steam Edition `ff7/workingdir/data` tree, copied to `sdmc:/3ds/ff7-3ds/data/`, plus
  `ff7/resources/ff7_1.02/ff7_en`, copied to `data/exe/ff7_en`: the data tables are read from it at start.

## Build

```sh
tools/dkp make -j16                   # ff7-3ds.3dsx
tools/dkp make -k -j16 compile        # every object, no link
tools/dkp make objs FILES="game/src/lib/src/file/file.cpp"
```

`tools/dkp` runs the pinned devkitARM image (see `docs/build.md`) and works in linked worktrees.

## Areas

Each area owns the decomp files below (first match wins), plus `port/3ds/<area>_*.c|cpp`,
`port/include/win32/<area>.h` and `port/exclude/<area>.txt`. Only the lead edits `Makefile`,
`port/include/prelude.h`, `port/include/win32/base.h`, `port/include/win32_compat.h` and
`port/3ds/platform.h`; an area that needs a change there asks the lead.

| Area | Decomp files |
| --- | --- |
| asm | x86 inline-assembly files: `lib/src/graphics/{matrix_lib,graphics_vertex_color_arithmetic,graphics_matrix_transform_asm,graphics_surface_pixel_raster}.cpp`, `lib/src/graphics/graphics_raster_*`, `lib/src/graphics/sw/*`, `lib/src/mem/{mem_fill_copy_routines,mem_timestamp_int64_math}.cpp`, `lib/src/polygon/polygon.cpp`, `ff7/field/src/field_model_vertex_lighting.cpp`, `ff7/highway/highway_render_group_clipping.cpp`, `ff7/snobo/{snobo_clipper,snobo_psx_matrix_math}.cpp` |
| shell | `ff7/src/main/*`, `lib/src/graphics/{graphics_app_entry_point,graphics_app_config_loader,dx_dbg}.cpp`, `lib/src/{mem,thread,list,stack,sort,token,trans}/*`: entry point, main loop, registry/CD checks, config, logging, timers, threads |
| file | `lib/src/file/*`, `ff7/src/credits/*`, `ff7/src/wm/wmfile.cpp`, `ff7/src/menu/*`: file and LGP access, paths, saves |
| gfx | the rest of `lib/src/graphics/*` and `lib/src/polygon/*`, `port/shaders/`: driver, texture cache, render objects, Citro3D |
| sound | `lib/src/sound/*`, `lib/src/movie/*`, `ff7/src/movie/*`: NDSP sound effects, music, movies |
| input | `lib/src/input/*`: buttons, Circle Pad, touch |
| field | `ff7/field/*`, `ff7/src/battle/*`, the rest of `ff7/src/wm/*` |
| minigame | `ff7/{chocobo,condor,coaster,highway,snobo,snowboard,submarine}/*` |

## Stubs

Where a first pass can't yet do something natively (movie playback, MIDI music), keep the function and
its symbol. Make the body a safe no-op or fallback marked `/* PORT-STUB(<area>): what is missing */`
that logs once through `plat_log`. `grep -rn PORT-STUB game port` lists them.

## Rights

The decomp reconstructs Square Enix's code; the rights in the underlying game stay with Square Enix, and the
decomp's CC0 dedication covers only its author's own contribution (see `game/UPSTREAM.md`). The port's own code
is GPL-3.0 (`LICENSE`). No game data is to be committed (the decomp's data tables were removed from the current tree;
`docs/provenance.md` says what remains); `tools/publication_scan.py` checks the tree. Nothing is pushed or published
without the owner's approval.

## Verification principle: deterministic first

When a model (or a person) diagnoses a discrepancy, such as a wrong blend, a missing layer, an offset palette row, a flipped texture or wrong timing, also ask how a tool could have caught it without judgment, and add that check when it's practical:
- a frame_compare detector (brightness-direction tests for blend sign, per-layer structure diff, palette permutation fit, flip and shift correlation);
- a draw-call or state trace assertion (the same decomp issues the same driver calls on PC and 3DS, so call streams can be diffed);
- or a regression scenario with a numeric expectation.
If it can't be done deterministically, write down why. Model judgment screens and explains; deterministic checks decide and prevent regressions.
