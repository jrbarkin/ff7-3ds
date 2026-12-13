# Stereo 3D

Stereo 3D is being built in stages. **Stage 5b**, which is what this build has, gives battles real depth: each eye's
scene moves by a disparity that follows the depth buffer's z, and the UI stays at the screen plane, the same in both
eyes. **Stage 5c** gives fields the same depth when `StereoField` is 1 (off by default; see "Fields" below).
Stage 5a drew both eyes with zero disparity to prove the second eye; that is still there as a debug setting.
Battle stereo is on by default since 2026-12-12 (the owner's call after a console test): the 3D slider is the switch, and with it at 0 (or on a 2DS) nothing changes and nothing extra runs. Fields stay off unless `StereoField` is 1. The code is in `port/3ds/gfx_c3d.cpp` and `port/shaders/gfx_stereo.v.pica`, marked
`PORT(stereo)`.

## Settings

These are registry values in the Graphics key, set by adding lines to `sdmc:/3ds/ff7-3ds/registry.txt`
(`port/3ds/shell_registry.c`). Each line is `1 4 <name> <value>`: `1` is the Graphics key, `4` is REG_DWORD, and the
value is 8 hex digits, little endian (`01000000` = 1, `64000000` = 100).

| value | meaning |
|---|---|
| `Stereo` | Absent or 1 (the default): stereo is set up at boot and the 3D slider drives it. 0: off, and the port is exactly as it was before stereo. |
| `StereoStrength` | 1 = low, 2 = normal (the default), 3 = high: 0.5, 1 and 1.5 times the depth. The 3D slider scales it. |
| `StereoField` | 1 also gives fields depth (Stage 5c). Absent or 0 (the default): fields stay mono. See "Fields" below. |
| `StereoFloor` | Fields only: 0 keeps the floor at the backdrop (the Stage 5c look). Absent or 1 (the default): the floor takes the walkmesh's parallax (see "Floor depth" under "Fields"). |
| `StereoDebug` | 1 = `zero`: both eyes with zero disparity (Stage 5a's check). 2 = `noscene`: only the flat layer (see "Depth") is drawn, in both eyes, so L == R everywhere unless something flat got shifted. Absent or 0: depth. |
| `StereoSlider` | 0..100 replaces the 3D slider (for scenarios). Absent: the console's slider (`osGet3DSliderState`). |
| `StereoDump` | N > 0, GFX_TRACE builds only: every Nth frame of a scene that asked for stereo, check and save both eyes (see "Checks" below). This works with stereo off too, as the mono reference. |
| `SceneDump` | N > 0, GFX_TRACE builds only, with `StereoDump`: every Nth dump whose eyes are saved also writes the frame's scene for the PC 3D viewer (see "PC 3D viewer" below). |

Boot logs `gfx: stereo on (registry Stereo=1): ...` with the settings, and the init line gives `VRAM free`.

## What happens at boot

Stereo is set up only when `Stereo` is 1 and the 640x480 supersample target exists:
- `gfxSet3D(true)`;
- the top target is created without a depth buffer. With the supersample target, it only ever receives the resolve
  quad, which writes colour only;
- a second top target, the right eye, outputs to `GFX_RIGHT`.

Without the supersample target (the 320x240 fallback), the top target keeps its depth buffer and stereo stays off.

## Which frames

A frame becomes a stereo frame at its first draw or clear on the base target, when all of these hold:
- stereo is set up;
- the scene module called `plat_gfx_stereo_scene` this frame (`platform.h`, integers only);
- the slider, or `StereoSlider`, is above 0.

Any other frame is the same as a mono frame. The right-eye target is never drawn on, so citro3d swaps the top screen
as mono and libctru shows the left image to both eyes. With the slider at 0, there is no record and no replay.

The hooks:
- **battle:** `Battle_ModuleFrame`, so battles are the first mode with stereo;
- **field** (only with `StereoField=1`): `Field_ModuleFrame` and `Field_ModuleCatchUpFrame` (`ad_app.cpp`), after
  `Field_UpdateLogic` returns 0 and before the frame's `GfxClearAllCall`, and in their map reload path before the
  clear that follows `Field_PresentEngineFrame`. That clear starts the frame that the new map's first module frames
  draw into (the map's first frames don't present). Each request is skipped while a movie plays, which a script can
  start during the update. Stage 5b asked in `Field_RenderModels`, after the field's first clear, so no field frame
  ever became stereo (`late` 2939 in a `to_md1_1` run).

Menus, movies, the battle swirl, the minigames and the world map never ask for stereo.

A request that arrives after the frame's first draw leaves that frame mono and adds to the `late` counter.

## How the second eye is drawn

There is no VRAM for a second supersample target, so the two eyes share it one after the other:

1. **Record.** While a stereo frame draws, each draw on the base target is recorded: a copy of its state (including
   the clip), the vertex and index pointers in this frame's vertex ring, its index count, and a layer tag for 5b.
   - A GX clear keeps its fill for the live pass, and its painted quad is built in the ring at once for the replay.
   - Render-to-texture draws are not recorded. They run once, and both eyes sample the result.
   - The record holds 2048 entries. Stage 5.0 measured at most 186 base draws per frame.
2. **Right eye.** The live draws are the right eye. The present resolves the supersample target to the right-eye
   target.
3. **Left eye.** The present replays the record into the supersample target with the left eye's shift (see
   "Depth"), then resolves it to the left target.

So the supersample target ends the frame holding the left image, and `gfxn_readback` (the swirl's capture) reads
what a mono frame would show.

**Frames that go mono.** Three cases make a stereo frame resolve only the live image, to the left target:
- **overflow:** the record is full. The frame goes mono and the counter goes up;
- **hazard:** a render-to-texture draw writes a texture that a recorded draw already sampled in the same frame. The
  replay would see the new pixels, so the frame goes mono;
- **command buffer guard:** libctru's `GPUCMD_Add` calls `svcBreak` when citro3d's command buffer is full, and the
  replay roughly doubles the frame's commands. Before the replay, the present compares what is left in the buffer
  with what the frame has sent so far (the replay sends the recorded draws again from the same state, so it needs no
  more than that) plus a margin: 4 KB for the second resolve and the replay's set-up, 512 bytes per recorded clear
  (the live pass sent clears as GX fills, the replay paints them) and the largest bottom-screen UI pass seen so far.
  A frame that would not fit goes mono. The first one logs `gfx: stereo command buffer guard: ...` once per session.

All three counters must read 0.

**Command buffer size.** `C3D_Init` keeps its 512 KiB buffer (`GFX_CMDBUF_BYTES`, in linear memory, not VRAM). The
largest stereo frame is about 164 KB (a `to_md1_1` run with the field's halo fill, Stage 5c) and the largest mono frame (Stage 5.0) 80 KB, so the
guard has 3.2x headroom today; a mono frame that fits 512 KiB with room for its own UI would fit a stereo frame in 1 MiB. Growing it would
cost 512 KiB of linear memory against at least 22,885 KB free in the Stage 5a perf CSVs (`linear_free_kb`), so it is
cheap if the guard counter ever reads above 0 in play; until then it stays as it was, and stereo off is unchanged.
A debug build proves the guard: `EXTRA_DEFS="... -DGFX_CMDBUF_BYTES=0x10000"` (64 KiB) fits every mono frame of
`first_battle` (57 KB at most) but not its larger stereo frames, which would hit the `svcBreak` without the guard.

A frame that goes mono part-way has drawn its live pass with the right eye's shift, so both eyes show the right
eye's image for that frame.

**Forced clear.** Both passes must start from the same image. A stereo frame whose first base event is a draw
gets a colour and depth clear (black, far) first, recorded like any clear. 5.0 counted 81 such frames in the first
battle; field frames all start with a clear.

The counters are logged when a stretch of stereo frames ends (`gfx: stereo frames end: ...`): stereo frames (only
the frames that stayed stereo and were replayed), record entries (and the largest frame), overflow, hazard, late,
forced clears, the command-buffer high water mark (bytes of commands in the frame's fill, UI pass included), the
command buffer guard, render-target switches inside stereo frames, and the largest UI pass.

The PERF_DETAIL driver counters (`state`, `texbind`) count the live pass only: the replay's state changes and
texture binds are left out, so they read the same with stereo on and off. The replay's time is in `stereo_ms`.

## Depth

**The shift.** A stereo frame binds a second vertex shader, `port/shaders/gfx_stereo.v.pica`. Mono frames keep
`gfx.v.pica`, so with the slider at 0 the port runs the old shader and draws the same bytes. Before the projection,
the stereo shader moves each vertex's screen x by half of its disparity

    D(z) = s * clamp(K * (z/w - zc), -Dn, +Df)   top-screen pixels

to the left in the left eye and to the right in the right eye, so D > 0 puts a point behind the screen. s is the
slider (0 to 1) times the strength (0.5, 1, 1.5). The live pass draws with +D/2 (the right eye) and the replay with
-D/2. z/w is the value the depth test uses, so stereo keeps the order that the depth buffer shows. The uniforms are
`stereo` = (K, -K*zc, -Dn, +Df), set at the latch, and `eye` = +s, -s or 0, set when it changes between draws.

| mode | zc | Df | Dn | K |
|---|---|---|---|---|
| battle | 0.965 | 8 px | 4 px | 266.7 = Df / (0.995 - zc) |
| field (`StereoField=1` only) | 0.935 | 4 px | 0 | 66.7 |

These come from Stage 5.0's measurements (`stage5-stereo.md` in the design notes). zc is the area-weighted 25th
percentile of the battle scene's z, so about three quarters of the scene sits behind the screen. z reaches only
0.995, so K is set to make that +Df, and the sky and the backdrop land there. A clamp is needed because the scene's
z is crowded into 0.93-0.995 (10th to 90th percentile spread 0.06-0.07), where a linear shift would overshoot near
geometry. The values are starting points for the hardware review (5c).

**What stays flat.** Each recorded entry carries a layer tag. A flat entry gets a zero shift in both eyes, so it is
the same in L and R. These are flat:
- **The battle UI.** `Battle_ModuleFrame` brackets its whole UI pass loop with `plat_gfx_layer(1)` and
  `plat_gfx_layer(0)` (`platform.h`): the lower HUD band, the command menu and message windows, and
  `Battle_DrawUiLists`. A bracket ends at the present at the latest.
- **The field's UI.** `Field_RenderModels` (`field_engine_model_anim.cpp`) brackets the hand cursor, the four splash
  batches, the fade overlay and the message windows.
- **Screen overlays** (a driver rule): a draw whose every vertex has w = 1 and the same z, at or below 0.1. In
  battles these are the screen-sized effect overlays at z = 0 (the intro, magic), the fades and flashes (640x320 at
  z = 0), the damage numbers and the red target marker (`BattleFx_SubmitScreenTexturedQuad`, z = 0.1), and the
  banner strip at the top (z = 0.01), which is drawn outside the UI pass loop. Scene geometry is projected, so its
  w is not 1.
- **Full-viewport quads** (a driver rule): a draw of at most 4 vertices that spans its clip's whole width and at
  least 60% of its height. Shifted, a fade or a flash would leave an unflashed strip at one edge.
- Clears, render-to-texture draws and the resolve are never shifted.

`Battle_DrawHudSprites(1)` (`b3ddata.cpp`) is not HUD: it draws battle actor 3's model through the ordinary actor
path, in the semi-transparent pass, so it stays in the scene with its projected z. The damage numbers are screen
quads placed at the projected position of the target's bone. They don't carry the target's depth, so they sit at
the screen plane, in front of the target.

The `frames end` line counts flat draws by bracket, by the screen-overlay rule and by the full-viewport rule. It
also counts `untagged w=1 quads`: draws left in the scene with w = 1 and one z at every vertex, which is what UI
outside the brackets would look like (none in the battle runs).

In fields, the screen-overlay rule also catches the page batches of front tiles, whose every tile sits at z = 0.0001
or 0.001 (see "Fields"). They stay flat, which is where the field's Dn = 0 puts them anyway. The world map never asks
for stereo.

## Fields (Stage 5c)

**Where the depth comes from.** Every background tile is a 16x16 quad with one z at its four vertices and w = 1, and
that z is what the depth test uses against the models. The field file gives each sorted (layer 2) tile its own
projected depth, on the models' z scale, so the eye shift needs nothing new for fields: each tile moves by its own
z. The base layer (layer 1) is drawn at the constant 0.9997. Layers 3 and 4 take one z per layer from
`Field_ComputeTileDepthZ`; no scenario reaches a field that has them. Stage 5.0 read the tiles as "two depths" only
because it binned z in steps of 0.01 and counted a page batch as background only when all its tiles shared one z.

**The look.** With zc 0.935, K 66.7, Dn 0 and Df 4 (the table in "Depth"), a field is a diorama:
- the base layer, the back tiles (about 0.9985) and the backdrop all land at +Df, 4 px behind the screen at full
  slider, except where the walkmesh covers the base layer: **the floor is part of the base layer**, and it takes the
  walkmesh's depth (see "Floor depth" below), so a character stands on it;
- front tiles (z 0.0001 and 0.001, props that are always in front) land at the screen plane, level with the nearest
  characters (both clamp to 0). Nothing comes out of the screen (Dn = 0);
- models and mid-depth tiles land in between, in the same order as the depth test.

**Halo edges.** A layer-2 tile is an alpha-tested cut-out over the base layer. Shifting them by different amounts
uncovers a strip along the cut-out's edge, at most s * Df / 2 px wide in each eye, and the strip shows whatever the
base layer paints under the cut-out. In md1stin's train view the base layer paints pure green (0, 255, 0) there, which
a mono frame never shows: 561 green pixels in the left eye and 314 in the right, as thin lines along the train's
outline. The green is the base layer's own texels: a debug build that draws the base layer without its cut-outs
(`EXTRA_DEFS="-DPERF_DETAIL -DGFX_TRACE -DFIELD_BG_LAYER1_ONLY"`, which skips `Field_DrawBackgroundLayer2`) shows
about 4,240 green pixels in each eye of that view, and every green pixel of the stereo dumps is green at the same
pixel there. It is not the clear colour (fields clear to black or to (0, 12, 24), `ad_app.cpp`) and not a colour key
(key texels are alpha 0 and alpha-tested out). Under the cut-outs the base layer is mostly pure black with patches of
that green (the base-layer-only dump has about 30,000 game-area pixels at 6 or below per channel against about 6,000
in mono), so the old strips were black as well as green: about 330 (L) and 170 (R) extra near-black pixels beside the
green ones, which the luma halo metric missed. The fill below removes both. That the hidden pixels are the field
file's art rather than filler texels that are never written is not proven; the same picture in two frames and two
builds only rules out random memory, and which palette entry holds the green was not decoded.

**Floor depth.** The base layer has no depth of its own, but every field stores its walkable floor as 3D triangles
(the walkmesh). In a stereo field frame, `Field_StereoPublishFloor` (`field_engine_model_anim.cpp`) projects them
to the screen the way `Field_ComputeTileDepthZ` projects a tile's depth: the camera's matrix, then the context's
view, projection and viewport (`BuildModelToScreenMatrix`), the path the models' z takes. It projects again only
when the walkmesh changes or the matrix changes by more than a move on the screen. A scroll changes the matrix by a
screen offset: `Field_FloorScreenShift` checks that the new matrix is the old one followed by x += ox * w and
y += oy * w (z and w unchanged), and that three walkmesh corners land within 0.01 px (and 1e-6 in z/w) of the old
projection moved by (ox, oy); then the driver keeps its triangles and looks them up at that offset. The driver
keeps the triangles in 32x32-pixel buckets. Each base-layer vertex (w = 1, z = 0.9997) of a stereo field frame then
takes the floor's z/w at its screen position as its parallax depth (`floor_val`, memoized per position in the
triangles' space, 4 ways per set, so the shared corners of neighbouring tiles get the same value, a smooth floor
doesn't crack, and a scroll keeps the values). The value goes into a second vertex buffer that only those draws
load; the stereo shader's `floor` bool takes the shift from it (`gfx_stereo.v.pica`), and the depth test still uses
0.9997, so sorting doesn't change. Mono frames never run any of this. Where the walkmesh overlaps itself on the
screen, the nearest triangle counts.

**Below the walkmesh.** The painted floor goes on below the walkable part, toward the camera. With the walkmesh
alone, that floor kept +Df while the walkable floor beyond it came nearer, so floor nearer the camera sat behind the
floor beyond it (an inversion: 18,567 base-layer vertices in the dumps of a `to_md1_1` run, at the old rule). The
rule now, per screen column (`floor_ext`, `gfx_c3d.cpp`): a point off the walkmesh with walkmesh above it on its
vertical line takes the z/w of the walkmesh's lowest point above it, continued down with that triangle's own
gradient dz/dy (z/w is affine on the screen over a flat triangle, so this extends the triangle's plane), never
farther than that point (a gradient that grows farther downward counts as 0) and never nearer than the clamp (-Dn,
the screen plane in fields). A point with no walkmesh above it on its vertical line keeps 0.9997 (+Df), the
backdrop. So no floor point sits behind the walkmesh above it in its column; `STEREOINV` (see "Checks") counts
the vertices that would, in every dumped frame. Limits:
- it is the walkmesh's plane continued, not the art's own surface: a prop painted on the base layer below the
  walkmesh (a railing, a crate) takes the floor's depth there, nearer than the backdrop but flat;
- it assumes what lies below a walkway in its column is floor coming toward the camera. A pit, a drop or water
  below a walkway is pulled to the walkway's depth or nearer, where the backdrop (+Df) was right. `STEREOINV` only
  shows the rule was applied (no point behind the walkmesh above it), not that the result looks right: a field
  with a drop needs a visual check (on the console, or in the PC 3D viewer once it exists);
- beside the walkmesh (nothing above in the column) the floor still steps to +Df, inside the tile that holds the
  edge, and a column that just misses the walkmesh's end can step by up to the floor's D next to one that hits it;
- walls, props and anything above the walkmesh stay at the backdrop;
- only the base layer moves. Floor painted on layer-2 tiles keeps the tile's own z, which is a sorting depth, not
  the surface: in `md1_1`, the floor under the crowd is partly mid-depth tiles that measure 1 to 2 px nearer than
  the walkmesh. The train's square is the same case.

The feet probe (see "Checks") lands the feet within about 0.2 px, but the floor beside them reads 0.1 to 0.7 px
farther than expected (mean about +0.3 px over 10 cases in `to_md1_1`), cause not found; the 1 px gate has that much
less margin. Scrolling: when the camera only moves on the screen, the driver keeps its triangles and offsets the
lookups; past 64 game px of accumulated scroll the walkmesh is projected again, because the bucket grid around the
first projection would lose the edge that scrolls in. A walkmesh larger than the driver's buffer (2,048 triangles)
is cut, with one log line.

The feet check (`STEREOFEET`, see "Checks") compares each visible character's lowest drawn pixels with the floor at
the same rows just beside them, each against its own expected D: the feet as the model's vertices in its 10 lowest game
rows (their x span, their mean z/w), the floor as two boxes at those rows, 2 to 10 top-screen px left and right of
the feet, each with the floor's z/w at its centre, each box matched as one small patch. In a `to_md1_1` run
(`StereoDump=20`, 63 dumps with both eyes saved), 10 characters were measured with a base-layer floor beside them,
all 10 within 1 px (worst 0.81 px, feet 2.12 against the floor 2.93); 25 more had layer-2 tiles beside their feet
(reported, not gated), and all 25 were within 1 px too. The first feet probe (a 56x11 box over the feet, which a
standing character's legs fill about one block of, and a floor box below the feet, about 5.5 rows nearer than the
point its expected D was taken at) measured the floor behind the legs and the floor nearer the camera: on a model
8 px wide standing on a floor whose D grows 0.2 px per row, it read the feet at 0.04 px for a model at 1.00 and
failed it by 2.19 px; the new probe reads 0.98 (`tools/ci_selftests.py`, the feet cases).

**Memory.** The driver's walkmesh state (the projected triangles, the buckets and the memo, 477,714 bytes) is
allocated at boot only when the floor's parallax is configured (`Stereo=1`, `StereoField=1`, `StereoFloor` not 0,
and the stereo shader has its `floor` bool) and freed by `gfxn_exit`; mono and `Stereo=0` builds reserve none of it
(the floor's static state is about 130 bytes).

**Cost** (Azahar, `pace=vblank`, PERF_DETAIL, field stereo on; `gfx: stereo floor cost` lines): in `to_md1_1` the walkmesh is projected 2 times (the build
before: 42) and moved by a scroll 40 times without a new projection. A frame spends 0.015 to 0.022 ms in the
projection test (0.26 ms when it projects), 0.002 ms in the buckets (0.26 ms when it rebuilds them), and 1.1 to
1.3 ms in the base layer's lookups and the halo fill's per-triangle test together (about 890 lookups per frame; none
recomputed in a still frame now that the memo keeps 4 entries per set, where a first build recomputed about 65 per
frame, and the fill copy computes only the vertices it tests, where it used to compute all of a draw's, about
2,000 per frame). Field driver 4.76 ms per frame (median of 99 s; the build before 4.53, Stage 5c 3.48; these
PERF_DETAIL timers run on every floor draw), still 29.92 fps (`pacing_check` passes). On the md1stin opening's scroll (`to_md1_1`), the matrix
changed on 26 frames, each a pure screen move, so none was projected again (the build before projected each one);
in those seconds the field driver took 5.0 to 5.9 ms per frame against 4.76 once the scroll stops (d3d 1.25 to 1.57
against 1.18: the scene draws more there too), and about 180 lookups were recomputed per moved frame (the tiles do
not keep their place relative to the walkmesh's offset). No stretch where the matrix changes every frame was
measured: `scroll_md1stin` stops at its `hold_capture` step, which `tools/azahar_run.py` doesn't know.

`StereoFloor=0` turns it off.

**Halo fill.** `Field_RenderModels` brackets the opaque background pages with `plat_gfx_stereo_fill(1)` and `(0)`
(`platform.h`). In a stereo frame, each draw inside the bracket is drawn a second time just before itself: only its
triangles nearer than the far clamp (z < zc + Df/K = 0.995, the tiles that move differently from the base layer:
mid-depth and front tiles), with z replaced by 0.9996 (`STEREO_FILL_Z`, through the eye uniform's y and z in
`gfx_stereo.v.pica`). At that z the copy moves exactly as the base layer does (both clamp to +Df) and sits just in
front of it, behind every layer-2 tile (the back tiles are at about 0.9985) and every model. It tests depth (less),
so it lands only on the base layer or the clear. The uncovered strip then shows the tile's own pixels, stretched by
at most s * Df / 2 px. With the floor's depth, the base layer under a tile moves by the walkmesh's shift there, not by
+Df, so a copy takes that shift per vertex too (the same `floor_val`, through the floor buffer, computed only for
the vertices of the triangles it tests) and copies the triangles whose shift differs from the base layer's under
them at some vertex (by more than 1/64 px), never the base layer's own, and never a triangle at or behind the copy's
z (0.9996): a layer-2 tile with z in [0.9996, 0.9997) would lose the depth test to its own copy. The copy is recorded too (`REC_FILL`), so the replay draws it for the left eye; the probes skip
it. With `StereoDebug=2` (noscene) there are no copies, and with `StereoDebug=1` they sit under their tiles. The cost
in `to_md1_1`: about 3 copies per field frame (38 triangles each), field render 4.38 ms per frame against 4.23
without, still 29.92 fps in `pace=vblank`. The `frames end` line counts them (`halo fill copies`).

**One zc.** zc is global for fields. md1stin's mid-depth tiles sit near 0.92-0.98, but md1_1's sit at 0.988-0.991,
so its action crowds into 3.5-4 px. A zc per field, computed at runtime from that field's own tile z, would spread
it; it is not built until the hardware review asks.

## Cost

A stereo frame doubles the scene's GPU vertex and fill work and adds one resolve. Render-to-texture passes are not
doubled. On the CPU, the replay loop sets state and draws from the recorded pointers, with no vertex work. In
PERF_DETAIL builds the replay is timed as `stereo_ms`, the last CSV column. It is nested in `resolve_ms`, and
`perf_report.py` adds it back into the render total. Check stereo against the pacer's budgets in
[performance logging](performance-logging.md#frame-pacing-stage-1-pacegamevblank).

## Checks

`StereoDump=N` (build with `EXTRA_DEFS="-DPERF_DETAIL -DGFX_TRACE"`) reads both top colour buffers right after the
next frame begin. They still hold the presented frame at that point. It then logs one line per dump:

```
STEREO f=<frame> stereo=<0|1> slider=<0..100> diffpx=<pixels where L != R> hashL=<fnv64> hashR=<fnv64> frames=... overflow=... hazard=... late=... forced=... maxentries=... cmdguard=... rt=... debug=<StereoDebug> strength=<1..3> diffui=<pixels where L != R in the UI band> flat=<bracket>/<full viewport>/<overlay> untagged=...
STEREOM f=<frame> mode=<1 battle | 2 field>
STEREOP f=<frame> s=... k=... zc=... dn=... df=... n=<probes> x0,y0,x1,y1,D ...
STEREOFEET f=<frame> n=<entities> skip=<n> x0,x1,y0,y1,zfeet,lx0,lx1,zl,rx0,rx1,zr,occl,tiles ...
STEREOINV f=<frame> verts=<n> below=<n> inv=<n> old=<n> worst=<px>
```

`STEREOFEET` (field frames) lists each visible entity (`skip` counts those without a model vertex within 16 rows
of their position), in game pixels: its feet box (the x span of its model's vertices in the 10 rows above its
lowest one, those rows, and the vertices' mean z/w), and two floor boxes at the same rows, 4 to 20 game px left and
right of the feet, beside the legs, each with the floor's parallax z/w at its centre (`floor_val`; 0.9997 off the
walkmesh). occl: 1 a nearer model covers the feet box, 2 and 4 a model covers the left and right floor box; tiles:
1 and 2 a layer-2 tile overlaps the left and right floor box. `STEREOINV` counts the frame's base-layer floor
vertices (verts), those off the walkmesh with walkmesh above them on their vertical line (below; found by stepping
up one game px at a time, apart from `floor_ext`'s search), those whose D exceeds the walkmesh's there by more than
1/16 px (inv, worst), and how many would at +Df, the rule before the extension (old).
`StereoDumpEvery=N` saves the eyes of every Nth dump after the first 16 (64 when absent).

`diffui` covers game rows 332 to 479 (top-screen rows 166 to 239), the battle's UI band below the 332-row scene
viewport. The `STEREOP` line lists up to 8 disparity probes for a stereo frame: the largest opaque, textured scene
draws whose expected D varies by at most 1 px across their vertices. Each gives its box in top-screen pixels (x 40
to 359 is the game area) and the middle of that D range. A field frame's probes are different, because a page batch
mixes tiles at several depths and a cut-out tile hides the base layer under it: a field probe is a run of
consecutive triangles of one draw whose D stays within 0.5 px, kept when it is opaque and nearer runs and flat draws
cover at most a fifth of its box, and picked per band (3 at the far clamp, 2 at the screen plane, 3 between). They
are worked out only for the frames that get dumped.

It also writes `sdmc:/3ds/ff7-3ds/stereo/<frame>-L.bin` and `-R.bin` (240x400 RGBA8 in the GPU's tiled layout) for
the first 16 dumps and every 64th after that, and `tools/azahar_run.py` copies them into `RUN/stereo/`. A mono
frame logs and writes the left eye only.

In Azahar, the run's registry and 3D slider come from `tools/azahar_run.py` options:

```
python3 tools/azahar_run.py run ff7-3ds.3dsx RUN --scenario tools/scenarios/first_battle.json \
  --registry "1 4 Stereo 01000000" --registry "1 4 StereoDebug 01000000" \
  --registry "1 4 StereoDump 04000000" --qt-u32 Layout/factor_3d=100
```

Azahar's window shows the left eye (`mono_render_option=0`). Azahar's `factor_3d` does drive
`osGet3DSliderState`: the boot of such a run logs `hardware slider 100`.

`tools/stereo_check.py RUN --mono MONO_RUN` is the gate. The `debug` field tells it the mode:
- `StereoDebug=1` (zero) and `2` (noscene): L == R in every stereo dump (`diffpx=0`).
- depth (`StereoDebug` absent): the UI band is the same in both eyes in every battle stereo dump (`diffui=0`; a field
  draws its scene in those rows), and some dump differs. Each probe of a dump whose eyes were saved is block matched: 8x8 blocks of the left eye inside the box,
  searched along x in the right eye within 24 px, refined to sub-pixel, and the median over the textured blocks
  must be within 1 px of the probe's D. At least 5 probes (`--min-probes`) must be measured. The probes are also
  counted by band: at the far clamp (s * Df), at the screen plane, and between.
- depth, halo: in each saved dump, a game-area pixel of the left eye is a halo pixel when no right-eye pixel in the
  frame's disparity band (from -s * Dn - 1 to s * Df + 1 px) is within 24 levels of it in each of R, G and B
  (`--halo-tol`), and the same the other way (each right-eye pixel against the left eye); the worse direction
  counts. A correct pair has such pixels only where one eye sees what the other doesn't. They must stay at or below
  0.5% of the game area (`--halo-max`) in every dump. Until Stage 5c's fix the measure compared luma only, left to
  right only: pure green's luma (about 150) matches mid-grey, so it read md1stin's green lines as 0.54% where RGB both
  ways reads 0.629% (left to right) and 0.377% (right to left).
- `--mode 1` or `--mode 2` checks only the battle or the field dumps.
- In every mode, overflow, hazard, late and the command buffer guard must read 0. `MONO_RUN` is the same scenario with stereo off and the same `StereoDump`. The k-th
dump of each run is the same game frame until an input lands on a different frame, so the check counts the leading
dumps where L == mono. It fails if L differs from mono while R (the live pass) still matches it. Use `StereoDump=1`
and `first_battle.json`: in `pace=game` a battle runs catch-up steps whenever its frame rate leaves
[14, 15], and those steps don't fall on the same frames in two runs.

## PC 3D viewer

`tools/scene_viewer.py` shows, on the PC, a scene as the stereo builds it: every recorded draw of one stereo frame
with the depth its eye shift used, in an interactive 3D view, with the depth the game data has and our
extrapolations as separate layers. The 3D view is the scene the game's camera saw: each vertex unprojected into
the camera's view space with the frame's own projection, so it keeps its true proportions when orbited.

**Capture.** A GFX_TRACE build with `StereoDump=N` and `SceneDump=M` writes
`sdmc:/3ds/ff7-3ds/stereo/<frame>-scene.bin` for every Mth dump whose eyes are saved (the first 16 dumps and every
`StereoDumpEvery`th after), next to that frame's `-L.bin` and `-R.bin`, and logs
`SCENE f=<frame> mode=<1 battle, 2 field> draws= verts= textures= walkmesh= bytes=`. `tools/azahar_run.py` copies
it into `RUN/stereo/` with the eyes. It is written during the replay (`scene_capture` in `gfx_c3d.cpp`), while the
record, the ring and the walkmesh still hold the frame; a field scene is 0.3 to 5 MB, most of it textures. Release
builds have none of it. The format, all little endian:

- header, 64 bytes: `FF7SCENE`, u32 version (2; the tool still reads 1), frame, mode, screen w and h (640, 480); f32
  s, K, zc, Dn, Df (the frame's D(z) = s * clamp(K*(z/w - zc), -Dn, +Df)); u32 textures, draws, walkmesh triangles,
  slider.
- version 2, the camera, 136 bytes: f32 PV[16], the context's screen projection (its projection matrix times the
  viewport, row vectors as the game's: clip = (X, Y, Z, 1) * PV; zeros if the game gave none), f32 built[16], the
  field camera's field-to-screen matrix the walkmesh was projected with (zeros in a battle), u32 field-space
  walkmesh triangles, 0. The game hands them over in GFX_TRACE builds: `Gfx_TraceScreenProjection` (`dx_mat.cpp`,
  where the screen transform is rebuilt and once per stereo field frame) and `gfxn_trace_walkmesh`
  (`Field_StereoPublishFloor`).
- per texture: u32 w, h, then w*h RGBA8 (bytes r, g, b, a), top row first. Each texture the frame's draws use is
  written once, decoded from the texture's tiled RGBA8, RGBA4, RGB5A1 or RGB565; draws name it by its order.
- per draw, in record order, 36 bytes: u8 kind (0 draw, 1 clear, 2 forced clear, 3 halo fill copy), layer (0 scene,
  1 flat), zTest, zWrite, zFunc, blend, srcBlend, dstBlend, alphaTest, alphaFunc, alphaRef, cull, texBlend, linear,
  colorKey, 0; i16 viewport x, y, w, h; i32 texture (-1: none); u32 vertices, indices. Then per vertex, 36 bytes:
  f32 x, y (game px, divided by w), zw (the depth test's z/w; 0.9996 for a fill copy), par (the z/w the eye shift
  used: the floor's parallax for the base layer, otherwise zw), w, u, v (0..1 over the texture's w x h, v 0 the top
  row); u8 r, g, b, a, source, 0, 0, 0. Then the u16 triangle indices, padded to 4 bytes.
- per walkmesh triangle: 9 f32, x, y and z/w of each corner (game px, the frame's scroll applied).
- version 2, per field-space walkmesh triangle: 9 f32, x, y and z of each corner (the game's walkmesh, every
  triangle, before the driver leaves out those behind the camera).

The vertex's source: 0 model (projected, w != 1: the field's characters, all of a battle's scene), 1 layer-2 tile
(w = 1 with its own z; in a field also the movie's quad), 2 base layer at the backdrop (z/w 0.9997 and the parallax
left there), 3 base layer on the walkmesh, 4 base layer on the floor extension below it, 5 flat (zero parallax:
`plat_gfx_layer` brackets and the driver's two rules), 6 clear, 7 halo fill copy. A field's front tiles at
z = 0.001 (md1stin's train) meet the screen-overlay rule and come out as 5; with Dn = 0 they would sit at the screen
plane anyway.

**Converter.** `python3 tools/scene_viewer.py RUN [--frame N] [--out DIR]` (`--list` lists a run's scenes; the
default is the last one) writes `DIR/index.html` and four PNG previews. DIR defaults to
`~/.local/share/ff7-3ds/viewer/<run>-<frame>/`; the tool refuses a DIR inside the repository, because the output
holds game art (it must never be committed or uploaded). It needs only Python 3: no numpy, no Pillow. Each draw's
triangles are clipped as the GPU clips them (w > 0, 0 <= z/w <= 1, the draw's viewport plus 16 px), so a battle
floor's vertices behind the camera don't smear across the view. A triangle takes its vertices' source; one with an
extrapolated corner counts as extrapolated (the extension before the backdrop).

When the run also saved that frame's eyes, the tool renders both eyes from the scene in Python and compares them
with the captured `-L.bin` and `-R.bin` (the 320x240 game area). In the three scenes below, the mean difference is
0.4 levels per channel in the fields (99.6 to 99.7% of pixels within 24 levels) and 2.3 in the battle (97.9%; the
rest is the supersample's 2x2 filter against our point sampling on the textured floor). So the capture is the frame
the console drew, in both eyes.

**The page.** One self-contained HTML file: raw WebGL2, no libraries, no network, the textures as data URIs.

- Views: 3D orbit (the view-space scene, see "Unprojection" below; drag to orbit about the pivot, right drag or
  shift drag to pan, the wheel to zoom, a double click resets to the game's own camera and picture), red-cyan
  anaglyph, side by side L | R as the 3DS shows
  them (each eye moved by s * D game px, as `gfx_stereo.v.pica` does, with the frame's zc, K, Dn and Df, the
  game's own depth test and blending, and each draw's viewport as a scissor), and a depth map coloured by source
  (darker is farther).
- Sliders: the depth exaggeration (the orbit view, about the pivot depth; 1x, true proportions, to start) and the 3D
  slider s (the eyes; the frame's s to start).
- Layers, one checkbox per source: the game's data (models, layer-2 tiles, the base layer on the walkmesh, the
  walkmesh's wireframe), our extrapolations (the floor extension, the backdrop plane, the halo fill copies), and the
  screen plane (flat UI, clears; clears are off to start and only the eyes draw them).

**Unprojection.** The orbit view and `oblique.png` place each vertex where the game's camera saw it: the point of
view space (X right, Y up, Z away from the eye, the game's units) that PV takes to the vertex's screen x, y and a
z/w, so X = (x - cx) * Z / fx and Y = (cy - y) * Z / fy with fx, fy, cx, cy read from PV (the game's view space
has Y down, the PSX's; the tool turns it Y up). The z/w is the one the
vertex's eye shift used: a model's own (its clip w is its view depth), a layer-2 tile's (the field camera's
projection made it, `Field_ComputeTileDepthZ`; a battle's tiles the battle projection), the base layer's floor
depth from the walkmesh or its extension, and the backdrop's plane, which stays a flat card at that depth. The flat
layer and the clears sit on the screen plane, z/w = zc. A z/w the projection can't invert is clamped to the
farthest it can (counted). The orbit turns about the point on the camera's axis at the pivot depth (the median view
depth of the models, the tiles and the walkmesh's base layer); at the reset it is the game's camera.
A version 1 scene has no PV: the tool fits the z mapping z/w = A + B / w to its models and assumes a focal length of
the screen's width, and says that its proportions are approximate.

The converter prints its checks: the view-space scene reprojected with PV against the screen positions (max error,
px); the models' clip w against their unprojected view depth; in a field, the field-space walkmesh through built
against the captured corners (px) and, through the camera (built times PV's inverse, which must be affine), against
the unprojected corners (view units); and the models' proportions (overlapping model draws joined into objects in
view space, scene-wide ones left out: depth, screen height, view-space height and width).

The orbit view draws in record order with its own depth test: blended draws don't write depth. A background
depth estimate and the cut-out tiles' links to their objects (docs/backlog.md) will be added as more layers.

PNG previews, written next to the page, from the same triangles: `anaglyph.png` and `side_by_side.png` (the eyes at
320x240, the 3DS's game area), `depth_map.png` (640x480, coloured by source as the page does, the walkmesh in
yellow), `oblique.png` (the view-space scene from 35 degrees left and 20 above the game's camera, turned about the pivot from
1.6 times its distance, true proportions; until 2026-12-12 it was the screen with D as the depth, exaggerated 40
times, which ignored perspective and sheared the scene).

The scenes of 2026-12-12, version 2 captures (Azahar, `StereoDump=20`, `StereoDumpEvery=4`, slider 100; viewers
outside the repository):

```
python3 tools/azahar_run.py run ff7-3ds.3dsx RUN --scenario tools/scenarios/to_md1_1.json \
  --registry "1 4 Stereo 01000000" --registry "1 4 StereoField 01000000" --registry "1 4 StereoDump 14000000" \
  --registry "1 4 StereoDumpEvery 04000000" --registry "1 4 SceneDump 03000000" --qt-u32 Layout/factor_3d=100
python3 tools/scene_viewer.py RUN --frame 2779
```

| scene | run, frame | draws | textures | walkmesh | the eyes against the capture |
|---|---|---|---|---|---|
| md1stin, the train arriving (field) | `to_md1_1`, 2539 | 81 | 24 | 39 triangles | 0.3 levels, 99.8% |
| md1stin, the train at the platform (field) | `to_md1_1`, 2779 | 117 | 30 | 39 triangles | 0.4 levels, 99.7% |
| md1_1 (field) | `to_md1_1`, 5827 | 103 | 31 | 34 triangles | 0.4 levels, 99.6% |
| the first battle | `first_battle` (`SceneDump=4`, no `StereoField`), 3728 | 93 | 17 | none | 2.3 levels, 97.9% |

Their checks: the reprojection from the camera is exact to the print (max error under 0.0001 px, 7116 to 12183
vertices, none clamped); the models' clip w matches their unprojected view depth to 1.6e-5 relative (max); the
field-space walkmesh through built lands on the captured corners (0.000 px), field to view is affine to 2e-5, and
the unprojected corners match the walkmesh through the camera to 0.008 units in md1stin and 0.037 in md1_1
(under 1e-5 of the depth). The cameras: md1stin fx = fy = 772, centre (320, 224); md1_1 1406, (128, 202); the
battle 1024, (320, 314). Proportions: in md1stin (2539) the two party members at view depth 783 and 1741 are 118
and 52 px tall on the screen and 118 units tall in view space, both; in md1_1 the four people between depth 4108
and 4664 are 195 to 224 units tall.

`tools/ci_selftests.py` runs `scene_viewer.py --selftest`: a synthetic scene with no game data (the format's round
trip, the source rule, the eye shift of the backdrop by s * Df, the flat layer the same in both eyes, the page's
lack of external references), and a synthetic version 2 scene with a known camera (the camera's round trip, a
version 1 scene still read, the intrinsics, models and a tile unprojected to their view-space points, the
reprojection, the walkmesh through a turned field camera, two equal boxes at depths 500 and 1500 the same size in
view space, and the orbit at its reset reproducing the screen).

**Reading the orbit view.** It places each point at the depth the 3DS shows it at (the same clamp as the eye shift,
so the backdrop sits at +Df, not at its marker z/w 0.9997), unprojected with the scene's own camera. Battles are real
3D geometry and come out as a true stage. In fields the characters, cut-out tiles and walkmesh floor are real too,
but where one base-layer tile joins the near floor to the far backdrop (our extrapolation), that tile is stretched
across the whole distance and shows as a streak. On the console the same seam is a step of at most Df inside one
tile; the orbit view shows it at its true size, which is where field depth needs work (cut-out linking, a depth
estimate). The side-by-side and anaglyph modes show what the eyes get on the 3DS.

## Not verified

- Hardware: the doubled `gpu_ms`, the texture-cache clear before the second sampling of the supersample target
  (Azahar doesn't model the cache), and citro3d disabling depth access for the top target without a depth buffer
  (the bottom target is the precedent).
- The hazard counter has never fired, and render-to-texture has never run in a stereo frame. `transition_first_battle`
  counts 0 render-target switches in the whole run (`rt_switches` in every mode, and `rt=0` in the STEREO lines):
  the swirl reads the screen back with `gfxn_readback` instead, and its frames don't ask for stereo.
- **Which eye Azahar shows.** With `Layout/mono_render_option=1` Azahar's window and screenshots show a correct
  battle image in stereo frames, but at zero disparity L == R, so that run can't tell the right buffer from the left.
  5b's disparity makes the check meaningful; it has not been run.
- **Depth on hardware.** Comfort and the depth values (zc, K, Df, Dn) wait for the owner's review on a console
  (5c). The stereo shader has only run in Azahar's shader JIT. A vertex at w = 0 gets an infinite 1/w; the PICA
  multiplies 0 by infinity to 0, so a flat draw keeps its x, but that case is unchecked.
- **What the probes cover.** The probes are scene draws whose depth is nearly constant. In `first_battle` all of
  them sit behind the screen (5.3 to 7.7 px at full slider). The only in-front values measured were the banner's
  text in the first depth build, before the banner became flat (-3.99 px measured against -4.00).
- **The full-viewport rule** never fired in `first_battle`: its fades are z = 0 overlays, which the screen-overlay
  rule catches first.
- **Damage numbers and the target marker** are flat by the screen-overlay rule (its counter rises through the
  battle), but no saved dump has been looked at with one on screen.
- **Fields on hardware.** Comfort, the field values and the halo lines wait for the owner's review (5c.4), and so
  does the floor depth.
- **Mono frames against main, frame for frame.** The field dumps of two builds fall on different frames (3,682
  against 3,676 for the first), so a stereo-off run can't be compared hash by hash. Mono frames run none of the floor
  code (it needs a stereo field frame) and keep `gfx.v.pica`; `StereoDebug=1` gives L == R.
- **Field probes on models.** Every measured field probe is a tile run (the base layer, front tiles, mid-depth
  tiles). No model probe was measured: the field models are small, mostly untextured, and their boxes hold the
  background around them. Models share the tiles' z scale and the depth test, so they follow the same formula.
- **Layers 3 and 4** (one z per layer from `Field_ComputeTileDepthZ`): no scenario reaches a field that has them.
- **Front tiles in noscene.** `StereoDebug=2` still draws the front tiles that the screen-overlay rule keeps flat, in
  both eyes; it is still L == R.
- The forced clear has never fired. Every stereo battle frame in the Azahar runs started with a clear (`forced
  clears 0`), although Stage 5.0 counted 81 battle frames that start with a draw. Those frames may come from code
  that runs before the battle module asks for stereo, or from outside `Battle_ModuleFrame`.
- **L == mono across runs covers only the first few frames.** Even in `pace=vblank` with every vblank kept, two
  runs of `first_battle` draw the same battle frames for only 6 to 14 frames. After that, R (the live pass,
  drawn by the mono code) stops matching the mono run too, so the game itself has diverged; stereo is not the cause.
  Within a run, R is drawn exactly as a mono frame is, and the counters show that no stereo-only step (forced clear,
  mono fallback) ran. So L == R stands in for L == mono. A per-frame game-state key in the `STEREO` line would let
  the check match frames across runs.

## Stage 5a results (Azahar, 2026-12-12)

| check | result |
|---|---|
| L == R, `first_battle` (StereoDump=4) and `first_battle` (StereoDump=1) | 117 and 485 dumps, `diffpx` 0 in all; overflow, hazard and late at 0; at most 108 record entries per frame |
| slider at 0 | no stereo frames and no record entries; in the matched frames L is the same as with stereo off (14 of 14); 14.96 fps in `pace=vblank` battles |
| cost, `pace=vblank` battle (PERF_DETAIL) | `stereo_ms` 0.88; render 3.04 ms against 2.24 with stereo off; still 14.96 fps; command buffer at most 70-79 KB per frame |
| exit | `quit_title` passes `exit_check`; `quit_menu` logs `shell: Quit opens the HOME Menu` (Azahar has no HOME Menu to close) |
| quit in a stereo battle | `quit_battle` (slider 100): the quit lands 8 s into the battle, in a stereo frame (41 dumps, all L == R); `shutdown: complete`, `exit_check` passes |
| command buffer guard | a 64 KiB command buffer (`-DGFX_CMDBUF_BYTES=0x10000`), `first_battle` at slider 100: the scenario passes, 325 frames go mono through the guard, 193 stay stereo (L == R in all 48 stereo dumps), at most 60,352 bytes of commands. The same build with the guard taken out panics (`svcBreak`) on its 5th stereo frame |
| L == R, rerun of the failed `first_battle` gate run | 113 of 113 dumps L == R; overflow, hazard, late and the guard at 0; at most 96 record entries; 78,600 bytes of commands at most |
| render-to-texture | `transition_first_battle` (run without its `burst_start`/`burst_stop` steps, which `tools/azahar_run.py` doesn't know): 0 render-target switches in the whole run, hazard 0, 55 dumps L == R |
| field, `StereoField=1` (`to_md1_1`) | no field frame becomes stereo: `late` 2939 (the hook comes after the field's first draw). Battle frames in the same run: 503, all 125 dumps L == R, 87,624 bytes of commands at most |
| slider at 0, `to_md1_1` and `perf_first_battle` | no stereo frames and no record entries. Both scenarios run in `pace=game`, so frames match across runs only briefly: `to_md1_1` matches 3 leading dumps (L the same as with stereo off), `perf_first_battle` none (its dumps fall on other frame numbers). Within a run, a slider-0 frame takes the mono path (no record, no replay) |

The first replay drew every recorded draw from the first draw's vertex buffer. `C3D_GetBufInfo()` marks the buffer
configuration dirty, and the replay called it only once, before its loop. That left one smeared gradient in the
left eye. `tools/stereo_check.py` failed that build (L != R in all 112 dumps) and passes the fixed one.

## Stage 5b results (Azahar, 2026-12-12)

All runs use `first_battle` with a GFX_TRACE build (`EXTRA_DEFS="-DPERF_DETAIL -DGFX_TRACE"`), except the
cost and exit runs, which use a PERF_DETAIL build. Every scenario run passed (report `ok`).

| check | result |
|---|---|
| depth, slider 100, normal strength (`StereoDump=20`) | 24 stereo dumps. The UI band is the same in both eyes in all 24 (`diffui` 0), and every dump differs elsewhere (up to 46,380 pixels). 17 probe measurements in the 16 saved dumps, on four distinct probes expecting 5.33, 6.28, 7.72 and 7.73 px: all within 1 px, the worst 0.19 px off |
| depth, slider 60, strength high (s = 0.9) | 25 stereo dumps, `diffui` 0 in all. The same probes expect 0.9 times as much (4.79 to 6.96 px), and the worst of 17 measurements is 0.17 px off |
| noscene (`StereoDebug=2`) | 126 stereo dumps, L == R in all; 30,332 scene draws skipped, at most 22 record entries per frame |
| zero (`StereoDebug=1`) | 579 stereo dumps, L == R in all. Against a stereo-off run of the same build, L == mono in the first 3 matched dumps, and no dump has R == mono with L != mono |
| slider at 0 | no stereo frames and no record entries; L is the same as with stereo off in the first 3 matched dumps |
| counters | overflow, hazard, late, forced clears and the command buffer guard at 0 in every run; at most 109 record entries per frame and 88,744 bytes of commands |
| flat draws, slider 100 | bracket 5,815, screen overlay 235, full viewport 0; untagged w = 1 draws 0 |
| cost, `pace=vblank` battle, slider 100 | 14.96 fps (`pacing_check` passes); `stereo_ms` 0.93, render 3.26 ms (5a: 0.88 and 3.04) |
| exit, stereo on, slider 100 | `quit_battle`: the quit lands in the battle after stereo frames started (no `frames end` line before it); `shutdown: complete`, `exit_check` passes. `quit_title` passes `exit_check` |

The first depth build kept its screen-overlay rule to quads, so the banner strip at the top of the battle screen
(several quads in one draw, w = 1, z = 0.01, drawn outside the UI pass loop) stayed in the scene, 4 px in front of
the screen. `tools/stereo_check.py` failed that run on the banner's probe (expected -4.00, measured 5.32). The rule
now applies to draws of any size, and the banner is flat.

Stereo off can't be compared pixel for pixel with Stage 5a across builds: runs of `first_battle` reach the
battle on different frames (3595 to 3633), and two builds' dumps have no image in common. With `Stereo` absent the
stereo code doesn't run: no stereo shader is loaded, every frame binds `gfx.v.pica`, and no layer test or uniform
change happens.

## Stage 5c results (Azahar, 2026-12-12)

Field runs use `to_md1_1` with `Stereo=1` and `StereoField=1`, a GFX_TRACE build (`EXTRA_DEFS="-DPERF_DETAIL
-DGFX_TRACE"`), `StereoDump=20` and the slider at 100, unless a row says otherwise. `to_md1_1` also has a battle,
whose frames are stereo too. Every scenario run passed (report `ok`).

| check | result |
|---|---|
| tile depth (`-DGFX_TRACE -DSTEREO_MEASURE`, the 5c.0 measurement) | md1stin's layer-2 tiles: z from 0.001 to 0.9985, median 0.9185, 75th percentile 0.9585, 5 distinct bins; md1_1's: 0.0001 to 0.9985, 75th percentile 0.9885, 7 bins. Layer 1 is 0.9997 in both. No layer 3 or 4 tiles and no `Field_ComputeTileDepthZ` calls. The field scene's 25th percentile reads 0.9295 (5.0: 0.915-0.935), so zc stays 0.935 |
| hook | `late` 0 over the whole run; 2,840 field frames are stereo before the battle. The first build still had `late` 3 at the map change (md1stin to md1_1); the request in the reload path fixed it |
| depth | 225 stereo dumps (200 field, 25 battle), all differ between the eyes; the battle UI band is the same in all 25. 26 probes measured, all within 1 px (worst 0.12 px): 19 at the far clamp (4.00 px), 1 at the screen plane (expected 0.08, measured 0.07), 6 between (mid-depth tiles, expected 2.90, measured 2.99 to 3.02) |
| halo | **failed** before the halo fill: worst 0.540% of the game area by the old luma measure (limit 0.5%), in 2 of 19 saved dumps, both the same md1stin view (the green lines in "Fields"). RGB both ways it reads 0.629% (L to R) and 0.377% (R to L). See "Halo fill" below for the fix |
| zero (`StereoDebug=1`) | 231 stereo dumps, field and battle, L == R in all |
| noscene (`StereoDebug=2`) | 238 dumps of `to_md1_1` and 672 field dumps of `text_dialogue` (`StereoDump=4`), L == R in all. The saved `text_dialogue` dumps hold a message window, drawn the same in both eyes |
| slider at 0 | 235 dumps, no stereo frames and no record entries |
| counters | overflow, hazard, late, forced clears and the command buffer guard at 0 in every run; at most 190 record entries per frame |
| cost, `pace=vblank` (PERF_DETAIL), field stereo on | fields 29.92 fps, battles 14.96 (`pacing_check` passes); field render 4.23 ms per frame; at most 149,704 bytes of commands per frame (3.5x headroom in 512 KiB) |
| battle, unchanged | `first_battle` without `StereoField`: 21 stereo dumps, UI band the same in all, 17 probes within 1 px (worst 0.19 px, as in 5b), halo 0.113% |
| exit, field stereo on (PERF_DETAIL, slider 100) | `quit_battle`: 2,905 stereo field frames, then the quit lands in a stereo battle; `shutdown: complete`, `exit_check` passes. `quit_title` passes `exit_check`. `quit_menu` reaches the menu through a stereo field and logs `shell: Quit opens the HOME Menu`; as in 5a, Azahar has no HOME Menu to close, so it never logs `shutdown: complete` and `exit_check` can't pass there |

**Halo fill** (the fix in "Fields"; runs `s5h-*`, the same settings). The halo measure is now RGB both ways (see
"Checks"):

| check | result |
|---|---|
| where the green comes from | `-DFIELD_BG_LAYER1_ONLY` (base layer only), depth: in md1stin's train view about 4,240 pure green pixels per eye; all 561 (L) and 314 (R) green pixels of the stereo dump are green at the same pixel there. The mono dumps of that view have none |
| halo | worst 0.145% (R to L) of the game area, field and battle; the md1stin view 0.141% L to R and 0.145% R to L (was 0.629% and 0.377%), the other field dumps 0.119% or less |
| colours a mono frame lacks | pure green: 0 in every field dump, in both eyes (was 561 and 314). Pixels whose colour is not within 24 levels per channel of any colour of the matching mono dump: 0 in both eyes of the md1stin view (was 565 and 383), and 0 in every other field dump |
| depth | 225 stereo dumps, 224 differ between the eyes; battle UI band the same in all 26; 26 probes within 1 px (worst 0.13 px): 19 far, 1 screen plane, 6 between |
| zero (`StereoDebug=1`) | 224 dumps, L == R in all. The first 88 dumps' left-eye hashes match those of the run without the fill and of the slider-0 run (two runs without the fill also agree for 89, then the game's timing drifts) |
| noscene (`StereoDebug=2`), `text_dialogue`, `StereoDump=4` | 673 field dumps, L == R in all (message windows drawn the same in both eyes) |
| slider at 0 | 235 dumps, no stereo frames, no record entries |
| battle, unchanged | `first_battle` without `StereoField`: 21 dumps, UI band the same in all, 17 probes within 1 px (worst 0.19 px, as in 5b), halo 0.181% RGB both ways (the run without the fill: 0.264%; the dumps fall on other frames) |
| counters, cost | overflow, hazard, late, forced clears and the command buffer guard at 0 in every run. About 3 fill copies per field frame (8,234 copies, 316,244 triangles over 2,835 frames). `pace=vblank`: fields 29.92 fps, battles 14.96, `pacing_check` passes; field render 4.38 ms per frame (4.23 without); at most 203 record entries (189) and 164,360 bytes of commands (149,704) per frame |
| exit (PERF_DETAIL, slider 100) | `quit_battle`: 2,861 stereo field frames with 8,439 fill copies, then the quit; `exit_check` passes. `quit_title`: `exit_check` passes |
