# Text legibility on the top screen

Scope: `port/3ds/gfx_c3d.cpp` (the Citro3D back end: supersampling, first sections) and, in the last section, glyph
widths and advances in the decomp's 2x text primitives, `game/src/ff7/src/menu/btlmenu/english/`.

## Findings (observed in Azahar)

The title menu draws "NEW GAME / Continue?" as 24x24-texel glyph quads from a 256x256 font atlas. Observed from a
temporary draw log at the title (frame 120), for example a glyph quad at screen (267,192)-(291,216) with uv
0.375..0.469 (24 texels):

- The quads are 1:1 (one texel per 640x480 pixel), the texture filter is nearest (`linear 0`, i.e. the game does
  not ask for D3DFILTER_LINEAR on the 2D text), the format is 8-bit palette converted to colour-keyed ARGB
  (RGB5A1, key = alpha 0). The glyph strokes are 1 texel wide.
- The driver maps 640x480 onto 320x240 with a single GPU pass. At half scale each output pixel centre lands on a
  texel corner, so nearest sampling picks one texel of each 2x2 block (which one is decided by rounding at the
  exact corner). One-texel strokes therefore drop out or shift by a pixel from glyph to glyph, and glyphs placed at
  odd x (267, 291, 302 ...) are sampled differently from glyphs at even x. That is the "NEWGA'VE Cohtinue?!"
  look: not a wrong texture format or a UV bug, but point sampling at 2:1 minification.
- Texel and pixel alignment at 640x480 is correct (PICA, like D3D5, samples at pixel centres; a 1:1 quad maps
  texel centres to pixel centres). No half-texel offset is needed; adding one would blur the 640x480 image.

## Options

(a) Linear filtering for 2D. Works only for the text: a bilinear 2x2 average happens to be right at exactly half
scale, but it would also change the game's own filter choice in the 3D scenes, and per-draw heuristics ("is this
2D?") are brittle. Rejected.

(b) Supersample: draw at 640x480 into a VRAM texture (1024x512 RGBA8 plus a 24-bit depth buffer, 4 MB of VRAM) and
resolve it onto the 320x240 area with one bilinear quad at present. At exactly half scale the bilinear taps
cover a 2x2 block per output pixel, which is a box filter. Game state (nearest, colour key, blending) stays exactly
as the decomp asks for at its own resolution. Chosen.

(c) Wide mode (`gfxSetWide(true)`, 800x240). libctru: wide and stereo are mutually exclusive, pixels are not square,
and it does not work on the Old 2DS (it does on the New 2DS XL). It only adds horizontal resolution; the vertical
axis would stay at 240 lines for 480, and 640 -> 800 is a non-integer ratio. Not implemented; revisit if a
horizontal-only gain matters.

(d) Native top-screen coordinates for 2D. Needs the decomp's 2D layout to be rewritten (the menu code positions
glyphs in 640x480 pixels); outside the gfx area and a large change. Not done.

## Decision and implementation

`gfxn_*` now owns a 640x480 screen texture (`g.ss`, `g.ssRt`). Draws go to it (`base_rt()`), render-to-texture
targets are unchanged. `gfxn_present` calls `resolve_screen()`: one quad, bilinear, onto the top screen's
pillarboxed 320x240 area, then the bottom-screen UI. The pillar bars are cleared once at init. A stereo build can run
the resolve once per eye. Build with `-DGFX_SUPERSAMPLE=0` for the old direct 320x240 path (kept as the fallback if
the VRAM target cannot be allocated).

Not covered (PORT-STUB(text)):
- `gfxn_readback` resolves first and so still returns the 320x240 result upsampled, not the real 640x480 image.
- Points and lines are widened by one game pixel, which is now half a screen pixel before filtering.
- Cost on hardware is unmeasured: Azahar is not a speed reference. The 640x480 pass is about 4x the fill of the
  320x240 pass, and full-screen 3D fields will show it. `-DGFX_SUPERSAMPLE=0` is the escape hatch.
- The title read "NEWGAME" without a space. Fixed, see "Glyph widths and advances" below.

## Measurements

Measured with `tools/azahar_run.py` (scenario with START at the credits, same input timing), before (`-DGFX_SUPERSAMPLE=0`) and after the change. Observed: before shows "NEWGA'VE Cohtinue?!" with broken strokes; after shows "NEWGAME" and "Continue?" with every
letter readable. The credits credit lines ("Producer", "Hironobu Sakaguchi") are visibly smoother and no longer
jagged. The log line `gfx: Citro3D up, ... drawn at 640x480 and filtered down` confirms the target was allocated.
No frame rate was measured.

## Glyph widths and advances

Symptom (owner): the first field's dialogue "C'mon newcomer. Follow me." looked off, read "C'rron newcorner.
Followme."; the title read "NEWGAME".

### What was measured

- The 640x480 target itself was wrong, not the filter: a probe build showed the 640x480 region of the target 1:1
  on the top screen, and the decomp's glyph list (code, pen x, atlas cell, logged in `Menu_DrawMessageText2x`) was
  re-rendered offline from the game's own font files. That render matches the port's 640x480 image pixel for pixel,
  and the box-filtered 320x240 result matches the screenshot. Glyph positions, UVs, texel alignment (1:1 quads, no
  half-texel shift: the registry's Graphics `Options` is 0, so `configApplied` is 0), nearest filtering and the
  2x2 box resolve are all correct. Window placement relative to the field is the same as on the PC (below).
- Outside the menu module the game draws 2x text with `usfont_a_l`/`usfont_b_l` (`Menu_ModuleExit` calls
  `Menu_LoadFontAndWindowTextures(0)`); a dump of the field's font texture equals those files byte for byte. In
  that atlas M, W, m and w are 20 texels wide with their shadow, but `kernel/window.bin` (section 2, the
  `g_pTextSpacing` table) advances them 16: at their 24-pixel quads they reach 4 pixels further than any other
  glyph (`tools/text_font_audit.py`: every other letter ends 2 px before the next pen). So "m" covers the start of
  "o" ("C'rron") and "w" or "m" eat the 6-pixel space ("Followme").
- The PC Steam Edition (the reference: `ff7_en` 1.02 under its own renderer) draws the same text with the same pens
  and atlas, pixel-identical at 640x480 for every glyph except m and w, which it draws at 3/4 width (best fit of
  scale and offset against `pc-dialog-c.png`: 0.74-0.76; 732 mismatched pixels unscaled, 45-58 scaled). In the main
  menu (`usfont_*_h`) it does the same to "M" of "Magic" (101 mismatched pixels unscaled, 7 at 0.75). Its
  `Menu_DrawMessageText2x` code is the retail one (no patch at 0x006e706d), so the narrowing is in its renderer.
- Menu-module advances are `(int)(metric * 1.6666666f)`. The PC's battle-result text "Gained EXP and AP." is
  reproduced with 0 mismatched pixels when the product is taken at double precision and truncated (x87), and with
  672 when it is rounded to single precision first, which is what the 3DS build did: `3 * 1.6666666f` is 5.0f on
  the VFP and 4.99999988 -> 4 on the PC. Every metric divisible by 3 (space, i, l, ...) was a pixel wider.
- The title: `usfont_*_h` W is 15 px of white ink against an advance of 13, the space advances 4 (PC) or 5 (3DS
  before), so the white gap between W and G was 2-3 px, the same as between E and W: no word gap at 640x480, none
  after the 2:1 filter. The Steam Edition's own title menu (TBGoPro font, four entries) is not drawn by this code,
  so there is no PC frame of this screen; the fix follows the rule measured in the dialogue and the main menu.

### Fix (game/src/ff7/src/menu/btlmenu/english/menu_text_primitives.cpp, message_window_draw.cpp)

- `PortMenuGlyphQuadWidth2x`: M, W, m and w (width-table indices 0x2D, 0x37, 0x4D, 0x57) get an 18-pixel quad over
  the same 24 texels in `Menu_DrawMessageText2x` (not in fixed-pitch mode, whose 26-pixel cells have room) and
  `Menu_DrawFontGlyph2x`, in both fonts. Observed on the PC for m, w (field) and M (menu); W in both and M in the
  field follow from the identical overhang. The audit lists three more glyphs past their advance (symbols 0x85,
  0xCA/0xCB, 0xCC); no PC frame shows them, so they are drawn as before.
- `MENU_SCALED_METRIC`: the eight `metric * 1.6666666f` / `0.8333333f` advances are formed in double precision and
  truncated, as on the PC.

### Deterministic check

`tools/text_glyph_check.py PORT.png PC.png [--region L,T,R,B]` finds the dialogue window in both frames (light frame
edges around a blue panel), splits its text into lines and each line into runs of ink columns (glyph boundaries,
relative to the window's left frame), aligns the run boundaries of the two frames one to one (a boundary without a
partner, i.e. two glyphs run together or one split, costs 8 px) and reports the mean boundary offset and the reference
word gaps that the port no longer shows. Pass: same line count, mean offset <= 1 px, no missing space.
Scenarios: `tools/scenarios/text_dialogue.json` (3DS: title, dialogue fully typed out at `dialog-c`, main menu) and
`tools/scenarios/text_pc_dialogue_menu.json` (PC, `paired_run.py --no-3ds`: the same three points).

```
tools/azahar_run.py run ff7-3ds.3dsx RUN --scenario tools/scenarios/text_dialogue.json
tools/paired_run.py --no-3ds PCRUN --scenario tools/scenarios/text_pc_dialogue_menu.json
tools/text_glyph_check.py RUN/top-dialog-c.png PCRUN/pc/pc-dialog-c.png --out RUN/glyphcheck-dialog.png
tools/text_glyph_check.py RUN/top-main-menu.png PCRUN/pc/pc-main-menu.png --region 230,0,320,160
tools/text_font_audit.py            # the over-wide glyphs, from window.bin and menu_us.lgp
```

| frame pair | before the fix | after the fix |
| --- | --- | --- |
| `top-dialog-c` vs PC `pc-dialog-c` | FAIL: 1.320 px, 8 unmatched boundaries, 1 missing space ("Follow me": 2 px left of 4) | PASS: 0.000 px, 0 unmatched, 0 missing |
| `top-dialog-c` vs an earlier PC capture of the same dialogue | FAIL: 1.320 px, 1 missing space | PASS: 0.000 px |
| `top-main-menu` vs PC `pc-main-menu`, `--region 230,0,320,160` | passes the gate at 0.845 px, but 4 unmatched boundaries and three lines over 1 px (Magic, Equip, Limit) | 0.000 px, 0 unmatched |


### Not a port difference

- The Steam Edition draws the 640x448 field 16 px lower (16 black rows above, 16 below). The game's own field viewport
  is (0, 0, 640, 448) (`Field_SetDisplayMode`), which the port follows: the whole field picture, background and
  dialogue window together, is 8 px higher on the 3DS than in a box-filtered PC frame (best background alignment:
  dx 0, dy 8). The check measures positions relative to the window, so it does not see this.
