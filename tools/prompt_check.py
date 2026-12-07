#!/usr/bin/env python3
"""Deterministic checks of the native 3DS button glyphs (docs/button-prompts.md).

    python3 tools/prompt_check.py atlas RUN
    python3 tools/prompt_check.py screen RUN [--expect-map default|swapped|unbound] [--shot NAME] [--code f9]
    python3 tools/prompt_check.py screen BASE_RUN --positions-from RUN --expect-pc --pc-caps DATA_DIR
    python3 tools/prompt_check.py audit DATA_DIR
    python3 tools/prompt_check.py --selftest

atlas    The build with -DPROMPT_TRACE dumps the generated atlas to texdump/prompt_atlas.rgba and logs
         "prompt: atlas WxH ...". The tables of port/3ds/prompt_glyphs.c (palette, fonts, cells) are parsed
         here and the atlas is regenerated with the same integer rules; the dump must match it byte for
         byte, and every cell must differ from every other one (also after the 2x downsample the top
         screen applies).
screen   Replays the trace in ff7.log ("prompt: code ...", "prompt: gone ...") to know which glyph was
         drawn where when each screenshot was taken ("prompt: probe cue NAME" lines map to
         top-probe-NAME.png; without cues the final state maps to the last screenshot, or --shot). Each
         glyph's action and control must be what the map gives for its PSX bit, and the top-screen crop at
         (x/2 + 40, y/2) must classify as that control's cell against every cell of the atlas (each
         downsampled 2x and composited over the crop's own background), by nearest MSE, with a margin.
         --positions-from takes the trace of another run (for a build without the trace), --pc-caps adds
         the PC's key caps (btl_win_a_h/btl_win_b_h, palette 7, read from the user's data) as candidates,
         and --expect-pc expects them instead (the base build's look).
audit    Lists every button reference in the user's field text (field/flevel.lgp) and world-map text
         (wm/world_us.lgp 'mes'), with counts, and asserts that F6 is always followed by a digit
         0x10..0x1A. The counts must match the ones docs/button-prompts.md gives for the Steam Edition.

Exit 0 when the check holds, 1 otherwise. Pillow is needed for `screen` (and --selftest).
"""
import argparse
import collections
import json
import os
import re
import struct
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
GLYPH_SRC = os.path.join(ROOT, "port", "3ds", "prompt_glyphs.c")
GLYPH_HDR = os.path.join(ROOT, "port", "3ds", "prompt_glyphs.h")

# PSX bits (game/include/lib/enums/file.h) and the F6 digit table (docs/button-prompts.md).
L2, R2, L1, R1, TRIANGLE, CIRCLE, CROSS, SQUARE = 0x1, 0x2, 0x4, 0x8, 0x10, 0x20, 0x40, 0x80
SELECT, START, UP, RIGHT, DOWN, LEFT = 0x100, 0x800, 0x1000, 0x2000, 0x4000, 0x8000
DIGITS = [CIRCLE, L1, L2, R1, R2, START, SELECT, UP, DOWN, LEFT, RIGHT]
BIT_NAME = {L2: "L2", R2: "R2", L1: "L1", R1: "R1", TRIANGLE: "Triangle", CIRCLE: "Circle", CROSS: "Cross",
            SQUARE: "Square", SELECT: "SELECT", START: "START", UP: "UP", RIGHT: "RIGHT", DOWN: "DOWN", LEFT: "LEFT"}

# PlatAction and PlatControl (port/3ds/prompt_input.h).
ACTIONS = ["OK", "CANCEL", "MENU", "SWITCH", "PAGEUP", "PAGEDOWN", "CAMERA", "TARGET", "ASSIST", "START",
           "UP", "DOWN", "LEFT", "RIGHT"]
ACTION_BIT = [CIRCLE, CROSS, TRIANGLE, SQUARE, L1, R1, L2, R2, SELECT, START, UP, DOWN, LEFT, RIGHT]
CONTROLS = ["none", "A", "B", "X", "Y", "L", "R", "ZL", "ZR", "START", "SELECT", "D-pad up", "D-pad down",
            "D-pad left", "D-pad right", "C-stick up", "C-stick down", "C-stick left", "C-stick right"]
CELL_NAMES = ["unbound"] + CONTROLS[1:] + ["touch L2", "touch R2"]
ACT_CAMERA, ACT_TARGET = 6, 7
CELL_TOUCH_L2, CELL_TOUCH_R2 = 19, 20

# What the PC drew (the base build): the key cap of the window atlas, by text code.
PC_CAPS = {"B1": ("btl_win_b_h.tex", 0, 128), "B2": ("btl_win_a_h.tex", 224, 128),
           "B3": ("btl_win_a_h.tex", 192, 128), "B4": ("btl_win_b_h.tex", 32, 128)}
PC_CAP_FOR_CODE = {0xF6: "B3", 0xF7: "B4", 0xF8: "B1", 0xF9: "B2"}

# Button references in the Steam Edition's English data (docs/button-prompts.md).
EXPECTED_COUNTS = {
    "flevel": {"F6": 754, "F7": 228, "F8": 533, "F9": 214},
    "world": {"F6": 4, "F7": 0, "F8": 0, "F9": 4},
}

MARGIN = 2.0      # the expected cell's MSE must be at most half the runner-up's
MAX_MSE = 900.0   # and below this (per channel, 0..255 values)


# ---- the input contract, mirrored ------------------------------------------------------------------
def action_for_bit(bit):
    return ACTION_BIT.index(bit) if bit in ACTION_BIT else -1


def default_map(new3ds=True):
    return [1, 2, 3, 4, 5, 6, 7 if new3ds else 0, 8 if new3ds else 0, 10, 9, 11, 12, 13, 14]


def expected_map(name, new3ds=True):
    m = default_map(new3ds)
    if name == "swapped":
        m[0], m[1] = m[1], m[0]
    elif name == "unbound":
        m[ACT_CAMERA] = m[ACT_TARGET] = 0
    elif name != "default":
        raise SystemExit("unknown map %r (default, swapped, unbound)" % name)
    return m


def cell_for(act, ctl):
    if 0 < ctl < 19:
        return ctl
    if act == ACT_CAMERA:
        return CELL_TOUCH_L2
    if act == ACT_TARGET:
        return CELL_TOUCH_R2
    return 0


def decode(p):
    """Mirror of PortPrompt_Decode: (bytes used, PSX bit) for the reference at p[0], (0, None) otherwise."""
    if not p:
        return 0, None
    if p[0] == 0xF6:
        if len(p) > 1 and 0x10 <= p[1] <= 0x1A:
            return 2, DIGITS[p[1] - 0x10]
        return 1, CIRCLE
    return {0xF7: (1, TRIANGLE), 0xF8: (1, SQUARE), 0xF9: (1, CROSS)}.get(p[0], (0, None))


# ---- the art: tables parsed from prompt_glyphs.c, generator mirrored ---------------------------------
def parse_tables(src=GLYPH_SRC, hdr=GLYPH_HDR):
    text = open(src, encoding="utf-8").read()
    htext = open(hdr, encoding="utf-8").read()

    def block(name):
        m = re.search(re.escape(name) + r"[^=]*=\s*\{(.*?)\n\};", text, re.S)
        if not m:
            raise SystemExit("%s: table %s not found" % (src, name))
        return re.sub(r"/\*.*?\*/", "", m.group(1), flags=re.S)

    t = {}
    t["W"] = int(re.search(r"#define PROMPT_ATLAS_W (\d+)", htext).group(1))
    t["H"] = int(re.search(r"#define PROMPT_ATLAS_H (\d+)", htext).group(1))
    t["palette"] = [int(v, 16) for v in re.findall(r"0x[0-9A-Fa-f]{8}", block("k_palette"))]
    for name in ("k_font_big", "k_font_small"):
        t[name] = {ch: [int(v, 16) for v in rows.split(",")]
                   for ch, rows in re.findall(r"\{'(.)',\s*\{([^}]*)\}\}", block(name))}
    cells = []
    for m in re.finditer(r"\{(\d+),\s*(\d+),\s*(\d+),\s*(\d+),\s*(SHAPE_\w+),\s*(\d+),\s*(\d+),\s*(FONT_\w+),"
                         r"\s*\"([^\"]*)\",\s*(DIR_\w+)\}", block("k_cells")):
        x, y, w, h = (int(v) for v in m.group(1, 2, 3, 4))
        cells.append(dict(x=x, y=y, w=w, h=h, shape=m.group(5), face=int(m.group(6)), ink=int(m.group(7)),
                          font=m.group(8), label=m.group(9), dir=m.group(10)))
    t["cells"] = cells
    t["digits"] = [int(v, 16) for v in re.findall(r"0x[0-9A-Fa-f]{4}", block("k_f6_digit_bit"))]
    t["single"] = {int(c, 16): int(b, 16) for c, b in re.findall(r"case (0xF[789]): bit = (0x[0-9A-Fa-f]{4});", text)}
    return t


def rr_inside(px, py, x0, y0, x1, y1, rt, rb):
    X, Y = 2 * px + 1, 2 * py + 1
    L, R, T, B = 2 * x0, 2 * (x1 + 1), 2 * y0, 2 * (y1 + 1)
    if X < L or X > R or Y < T or Y > B:
        return False
    if Y < T + 2 * rt:
        r, cy = rt, T + 2 * rt
    elif Y > B - 2 * rb:
        r, cy = rb, B - 2 * rb
    else:
        return True
    if X < L + 2 * r:
        cx = L + 2 * r
    elif X > R - 2 * r:
        cx = R - 2 * r
    else:
        return True
    return (X - cx) ** 2 + (Y - cy) ** 2 <= 4 * r * r


def d2_centre(px, py, w, h):
    return (2 * px + 1 - w) ** 2 + (2 * py + 1 - h) ** 2


def dir_frame(d, px, py):
    return {"DIR_DOWN": (px, 31 - py), "DIR_LEFT": (py, px), "DIR_RIGHT": (py, 31 - px)}.get(d, (px, py))


def shape_pixel(c, px, py):
    w, h, s = c["w"], c["h"], c["shape"]
    if s == "SHAPE_ROUND":
        d2 = d2_centre(px, py, w, h)
        return c["face"] if d2 <= 26 * 26 else (1 if d2 <= 30 * 30 else 0)
    if s == "SHAPE_TAB":
        if rr_inside(px, py, 2, 6, 29, 25, 7, 1):
            return c["face"]
        return 1 if rr_inside(px, py, 0, 4, 31, 27, 9, 3) else 0
    if s == "SHAPE_ZTAB":
        if rr_inside(px, py, 2, 6, 29, 25, 1, 7):
            return c["face"]
        return 1 if rr_inside(px, py, 0, 4, 31, 27, 3, 9) else 0
    if s == "SHAPE_PILL":
        if rr_inside(px, py, 2, 8, w - 3, 23, 7, 7):
            return c["face"]
        return 1 if rr_inside(px, py, 0, 6, w - 1, 25, 9, 9) else 0
    if s == "SHAPE_DPAD":
        if rr_inside(px, py, 12, 2, 19, 29, 1, 1) or rr_inside(px, py, 2, 12, 29, 19, 1, 1):
            u, v = dir_frame(c["dir"], px, py)
            return c["ink"] if v <= 9 else c["face"]
        return 1 if (rr_inside(px, py, 10, 0, 21, 31, 2, 2) or rr_inside(px, py, 0, 10, 31, 21, 2, 2)) else 0
    if s == "SHAPE_CSTICK":
        d2 = d2_centre(px, py, w, h)
        if d2 <= 10 * 10:
            return c["face"]
        if d2 <= 14 * 14:
            return 1
        u, v = dir_frame(c["dir"], px, py)
        if 2 <= v <= 9 and 16 - (v - 1) <= u <= 15 + (v - 1):
            return c["ink"]
        return c["face"] if 26 * 26 < d2 <= 30 * 30 else 0
    if s == "SHAPE_TOUCH":
        if rr_inside(px, py, 2, 4, 29, 27, 3, 3):
            return c["face"]
        return 14 if rr_inside(px, py, 0, 2, 31, 29, 5, 5) else 0
    raise SystemExit("unknown shape %s" % s)


def build_atlas(t):
    W, H = t["W"], t["H"]
    px = bytearray(W * H)
    for c in t["cells"]:
        for y in range(c["h"]):
            for x in range(c["w"]):
                px[(c["y"] + y) * W + c["x"] + x] = shape_pixel(c, x, y)
        small = c["font"] == "FONT_SMALL"
        font = t["k_font_small" if small else "k_font_big"]
        gw, gh = (3, 5) if small else (5, 7)
        n = len(c["label"])
        if not n:
            continue
        lw = n * gw * 2 + (n - 1) * 2
        x0 = ((c["w"] - lw) // 2) & ~1
        y0 = ((c["h"] - gh * 2) // 2) & ~1
        for i, ch in enumerate(c["label"]):
            rows = font.get(ch)
            if rows is None:
                continue
            gx = x0 + i * (gw * 2 + 2)
            for r in range(gh):
                for b in range(gw):
                    if rows[r] & (1 << (gw - 1 - b)):
                        for dy in (0, 1):
                            for dx in (0, 1):
                                px[(c["y"] + y0 + 2 * r + dy) * W + c["x"] + gx + 2 * b + dx] = c["ink"]
    return px


def atlas_rgba(t, px):
    out = bytearray(len(px) * 4)
    for i, v in enumerate(px):
        argb = t["palette"][v & 15]
        out[i * 4:i * 4 + 4] = bytes(((argb >> 16) & 255, (argb >> 8) & 255, argb & 255, argb >> 24))
    return bytes(out)


def cell_rgba(t, rgba, c):
    """A cell as rows of (r, g, b, a) tuples."""
    W = t["W"]
    return [[tuple(rgba[((c["y"] + y) * W + c["x"] + x) * 4:((c["y"] + y) * W + c["x"] + x) * 4 + 4])
             for x in range(c["w"])] for y in range(c["h"])]


def downsample(cell, phase_x=0, phase_y=0):
    """The 2x2 box filter of the top screen: cell drawn at 640x480 position parity (phase_x, phase_y).
    Returns rows of (alpha fraction, (r, g, b) mean of the opaque texels)."""
    h, w = len(cell), len(cell[0])
    ow, oh = (w + phase_x + 1) // 2, (h + phase_y + 1) // 2
    out = []
    for oy in range(oh):
        row = []
        for ox in range(ow):
            acc, n = [0, 0, 0], 0
            for sy in (2 * oy - phase_y, 2 * oy + 1 - phase_y):
                for sx in (2 * ox - phase_x, 2 * ox + 1 - phase_x):
                    if 0 <= sy < h and 0 <= sx < w and cell[sy][sx][3]:
                        p = cell[sy][sx]
                        acc[0] += p[0]
                        acc[1] += p[1]
                        acc[2] += p[2]
                        n += 1
            row.append((n / 4.0, tuple(a / n for a in acc) if n else (0, 0, 0)))
        out.append(row)
    return out


def score(img, sx, sy, down):
    """MSE of the screen crop at (sx, sy) against `down` composited over the crop's own background."""
    W, H = img.size
    pix = img.load()
    oh, ow = len(down), len(down[0])
    if sx < 0 or sy < 0 or sx + ow > W or sy + oh > H:
        return float("inf")
    crop = [[pix[sx + x, sy + y][:3] for x in range(ow)] for y in range(oh)]
    bgs = [crop[y][x] for y in range(oh) for x in range(ow) if down[y][x][0] == 0]
    if len(bgs) < 4:
        bgs = [crop[y][x] for y in range(oh) for x in range(ow)]
    bg = tuple(sorted(p[k] for p in bgs)[len(bgs) // 2] for k in range(3))
    err = 0.0
    for y in range(oh):
        for x in range(ow):
            a, col = down[y][x]
            for k in range(3):
                pred = a * col[k] + (1 - a) * bg[k]
                err += (crop[y][x][k] - pred) ** 2
    return err / (ow * oh * 3)


def candidates(t, pc_caps=None):
    rgba = atlas_rgba(t, build_atlas(t))
    out = [(i, CELL_NAMES[i], cell_rgba(t, rgba, c)) for i, c in enumerate(t["cells"])]
    for name, cell in sorted((pc_caps or {}).items()):
        out.append(("pc:" + name, "PC cap " + name, cell))
    return out


def classify(img, x640, y640, cands):
    """Ranked [(mse, id, name, shift)] for the glyph whose 640x480 top left is (x640, y640)."""
    ranked = []
    for cid, name, cell in cands:
        down = downsample(cell, x640 & 1, y640 & 1)
        sx, sy = x640 // 2 + 40, y640 // 2
        best = min((score(img, sx + dx, sy + dy, down), (dx, dy)) for dy in (-1, 0, 1) for dx in (-1, 0, 1))
        ranked.append((best[0], cid, name, best[1]))
    ranked.sort(key=lambda r: r[0])
    return ranked


# ---- trace ---------------------------------------------------------------------------------------------
REF_RE = re.compile(r"prompt: code ([0-9a-f]{2}) psx ([0-9a-f]{4}) act (-?\d+) ctl (\d+) x (-?\d+) y (-?\d+) s (\d+)")
GONE_RE = re.compile(r"prompt: gone ctl (\d+) x (-?\d+) y (-?\d+) s (\d+)")
CUE_RE = re.compile(r"prompt: probe cue (\w+)")
ATLAS_RE = re.compile(r"prompt: atlas (\d+)x(\d+) cells (\d+) new3ds (\d) fallback (\d)")


def replay(log_text):
    """(snapshots {cue: {(x, y, s): ref}}, final state, atlas line match or None)."""
    state, snaps, atlas = {}, collections.OrderedDict(), None
    for line in log_text.splitlines():
        m = REF_RE.search(line)
        if m:
            code, psx, act, ctl, x, y, s = m.groups()
            state[(int(x), int(y), int(s))] = dict(code=int(code, 16), psx=int(psx, 16), act=int(act), ctl=int(ctl),
                                                   x=int(x), y=int(y), s=int(s))
            continue
        m = GONE_RE.search(line)
        if m:
            ctl, x, y, s = (int(v) for v in m.groups())
            ref = state.get((x, y, s))
            if ref and ref["ctl"] == ctl:
                del state[(x, y, s)]
            continue
        m = CUE_RE.search(line)
        if m:
            snaps[m.group(1)] = dict(state)
            continue
        m = ATLAS_RE.search(line)
        if m and atlas is None:
            atlas = m
    return snaps, state, atlas


def read_log(run):
    p = os.path.join(run, "ff7.log")
    if not os.path.exists(p):
        raise SystemExit("%s: no ff7.log" % run)
    return open(p, encoding="utf-8", errors="replace").read()


def last_screenshot(run):
    try:
        rep = json.load(open(os.path.join(run, "report.json")))
        shots = [f for s in rep.get("steps", []) for f in s.get("files", []) if f.startswith("top-")]
        if shots:
            return shots[-1][len("top-"):-len(".png")]
    except (OSError, ValueError):
        pass
    tops = sorted(f for f in os.listdir(run) if f.startswith("top-") and f.endswith(".png"))
    return tops[-1][len("top-"):-len(".png")] if tops else None


# ---- PC key caps from the user's data (not committed) -------------------------------------------------
def lgp_entries(data):
    n = struct.unpack_from("<I", data, 12)[0]
    for i in range(n):
        e = 16 + i * 27
        name = data[e:e + 20].split(b"\0")[0].decode("latin1")
        off = struct.unpack_from("<I", data, e + 20)[0]
        ln = struct.unpack_from("<I", data, off + 20)[0]
        yield name, data[off + 24:off + 24 + ln]


def tex_cell(tex, x0, y0, size=32, pal=7):
    u = lambda o: struct.unpack_from("<I", tex, o)[0]
    w, palsize = u(0x3C), u(0x58)
    per = u(0x34) or palsize
    pal_bytes = tex[0xEC:0xEC + palsize * 4]
    px = tex[0xEC + palsize * 4:]
    rows = []
    for y in range(y0, y0 + size):
        row = []
        for x in range(x0, x0 + size):
            i = (pal * per + px[y * w + x]) * 4
            b, g, r, a = pal_bytes[i:i + 4]
            row.append((r, g, b, 255 if (r | g | b) else 0))
        rows.append(row)
    return rows


def load_pc_caps(data_dir):
    lgp = open(os.path.join(data_dir, "menu", "menu_us.lgp"), "rb").read()
    files = {n: b for n, b in lgp_entries(lgp) if n in ("btl_win_a_h.tex", "btl_win_b_h.tex")}
    return {name: tex_cell(files[f], x, y) for name, (f, x, y) in PC_CAPS.items()}


# ---- modes ---------------------------------------------------------------------------------------------
def cmd_atlas(a):
    t = parse_tables()
    m = ATLAS_RE.search(read_log(a.run))
    if not m:
        print("FAIL: no 'prompt: atlas' line in ff7.log (build with -DPROMPT_TRACE)")
        return 1
    w, h, ncells, new3ds, fallback = (int(v) for v in m.groups())
    path = os.path.join(a.run, "texdump", "prompt_atlas.rgba")
    if not os.path.exists(path):
        print("FAIL: %s missing" % path)
        return 1
    dump = open(path, "rb").read()
    want = atlas_rgba(t, build_atlas(t))
    ok = True
    print("atlas: logged %dx%d, %d cells, new3ds %d, fallback %d; dump %d bytes" % (w, h, ncells, new3ds, fallback,
                                                                                 len(dump)))
    if (w, h, ncells) != (t["W"], t["H"], len(t["cells"])) or len(dump) != len(want):
        print("FAIL: expected %dx%d with %d cells (%d bytes)" % (t["W"], t["H"], len(t["cells"]), len(want)))
        return 1
    diff = [i for i in range(0, len(want), 4) if dump[i:i + 4] != want[i:i + 4]]
    if diff:
        i = diff[0] // 4
        print("FAIL: %d pixels differ from the regenerated atlas, first at (%d, %d): %s vs %s"
              % (len(diff), i % t["W"], i // t["W"], dump[diff[0]:diff[0] + 4].hex(), want[diff[0]:diff[0] + 4].hex()))
        ok = False
    else:
        print("ok: the dump equals the atlas regenerated from %s, byte for byte" % os.path.relpath(GLYPH_SRC, ROOT))
    ok &= check_distinct(t, want, verbose=True)
    return 0 if ok else 1


def check_distinct(t, rgba, verbose=False):
    cells = [cell_rgba(t, rgba, c) for c in t["cells"]]
    ok = True
    worst = None
    for i in range(len(cells)):
        for j in range(i + 1, len(cells)):
            a, b = cells[i], cells[j]
            if len(a) != len(b) or len(a[0]) != len(b[0]):
                continue
            if a == b:
                print("FAIL: cells %s and %s are identical" % (CELL_NAMES[i], CELL_NAMES[j]))
                ok = False
                continue
            da, db = downsample(a), downsample(b)
            err = 0.0
            for y in range(len(da)):
                for x in range(len(da[0])):
                    (aa, ca), (ab, cb) = da[y][x], db[y][x]
                    for k in range(3):
                        err += (aa * ca[k] - ab * cb[k]) ** 2 + (255 * (aa - ab)) ** 2 / 3
            err /= len(da) * len(da[0]) * 3
            if worst is None or err < worst[0]:
                worst = (err, CELL_NAMES[i], CELL_NAMES[j])
    if worst and worst[0] < 300:
        print("FAIL: cells %s and %s are too alike at screen size (MSE %.0f < 300)" % (worst[1], worst[2], worst[0]))
        ok = False
    if ok and verbose:
        print("ok: %d cells pairwise distinct; closest pair at screen size %s / %s (MSE %.0f)"
              % (len(cells), worst[1], worst[2], worst[0]))
    return ok


def cmd_screen(a):
    from PIL import Image
    t = parse_tables()
    trace_run = a.positions_from or a.run
    snaps, final, atlas = replay(read_log(trace_run))
    new3ds = bool(int(atlas.group(4))) if atlas else True
    pc = load_pc_caps(a.pc_caps) if a.pc_caps else None
    if a.expect_pc and not pc:
        print("FAIL: --expect-pc needs --pc-caps DATA_DIR")
        return 1
    cands = candidates(t, pc)
    if snaps and not a.shot:
        checks = [(name, "probe-" + name, refs, name) for name, refs in snaps.items()]
    else:
        shot = a.shot or last_screenshot(a.run)
        checks = [("final", shot, final, a.expect_map)]
    ok, total = True, 0
    for label, shot, refs, mapname in checks:
        path = os.path.join(a.run, "top-%s.png" % shot)
        if not os.path.exists(path):
            print("FAIL: %s missing" % path)
            ok = False
            continue
        img = Image.open(path).convert("RGB")
        emap = expected_map(mapname if mapname in ("default", "swapped", "unbound") else "default", new3ds)
        sel = [r for r in sorted(refs.values(), key=lambda r: (r["y"], r["x"]))
               if a.code is None or r["code"] == int(a.code, 16)]
        print("%s: top-%s.png, map %s (new3ds %d), %d glyph(s)" % (label, shot, mapname, new3ds, len(sel)))
        if not sel:
            print("  FAIL: no traced glyph to check")
            ok = False
        for r in sel:
            total += 1
            if r["s"] != 2:
                print("  FAIL: x %d y %d drawn at scale %d; only the 640x480 (2x) path is checked" % (r["x"], r["y"], r["s"]))
                ok = False
                continue
            act = action_for_bit(r["psx"])
            if a.expect_pc:
                want_id, want = "pc:" + PC_CAP_FOR_CODE[r["code"]], "PC cap " + PC_CAP_FOR_CODE[r["code"]]
            else:
                want_id = cell_for(act, emap[act] if act >= 0 else 0)
                want = CELL_NAMES[want_id]
            ranked = classify(img, r["x"], r["y"], cands)
            best, second = ranked[0], ranked[1]
            margin = second[0] / best[0] if best[0] > 0 else float("inf")
            problems = []
            if not a.expect_pc and not a.positions_from:
                if r["act"] != act:
                    problems.append("traced act %d, the PSX bit gives %d" % (r["act"], act))
                if act >= 0 and r["ctl"] != emap[act]:
                    problems.append("traced ctl %d (%s), the %s map gives %d (%s)"
                                    % (r["ctl"], CONTROLS[r["ctl"]], mapname, emap[act], CONTROLS[emap[act]]))
            if best[1] != want_id:
                problems.append("classified as %s" % best[2])
            elif best[3] != (0, 0):
                problems.append("found %s pixels off the traced position" % (best[3],))
            elif margin < MARGIN or best[0] > MAX_MSE:
                problems.append("margin %.2f (need %.1f), mse %.0f (max %.0f)" % (margin, MARGIN, best[0], MAX_MSE))
            print("  %s code %02x %-8s act %-8s -> %-12s at (%3d,%3d): best %-12s mse %6.1f shift %s, next %-12s"
                  " mse %6.1f (x%.1f)" % ("ok  " if not problems else "FAIL", r["code"], BIT_NAME.get(r["psx"], "?"),
                                          ACTIONS[act] if act >= 0 else "-", want, r["x"], r["y"], best[2], best[0],
                                          best[3], second[2], second[0], margin))
            for p in problems:
                print("       " + p)
            ok &= not problems
    print("%s: %d glyph(s) checked" % ("PASS" if ok and total else "FAIL", total))
    return 0 if ok and total else 1


# ---- audit ---------------------------------------------------------------------------------------------
def lzs(src):
    out = bytearray()
    i, n = 0, len(src)
    while i < n:
        ctrl = src[i]
        i += 1
        for b in range(8):
            if i >= n:
                break
            if ctrl & (1 << b):
                out.append(src[i])
                i += 1
            else:
                if i + 1 >= n:
                    i = n
                    break
                b1, b2 = src[i], src[i + 1]
                i += 2
                off = b1 | ((b2 & 0xF0) << 4)
                ln = (b2 & 0x0F) + 3
                rpos = len(out) - ((len(out) - 18 - off) & 0xFFF)
                for k in range(ln):
                    p = rpos + k
                    out.append(out[p] if p >= 0 else 0)
    return bytes(out)


def walk_text(buf, start):
    """Yield (offset, code) for every byte the text renderer sees as a code, up to the 0xFF end; FA..FD take
    one operand byte, FE takes one sub-code byte (FE DD two more, FE E2 four more), as Field_WindowStepTextReveal
    reads them."""
    i = start
    while i < len(buf):
        c = buf[i]
        if c == 0xFF:
            return
        yield i, c
        if 0xFA <= c <= 0xFD:
            i += 2
        elif c == 0xFE:
            sub = buf[i + 1] if i + 1 < len(buf) else 0
            i += 4 if sub == 0xDD else 6 if sub == 0xE2 else 2
        else:
            i += 1


def field_strings(field):
    nsec = struct.unpack_from("<I", field, 2)[0]
    offs = struct.unpack_from("<%dI" % nsec, field, 6)
    s0 = field[offs[0] + 4:offs[1]]
    stroff = struct.unpack_from("<H", s0, 4)[0]
    cnt = struct.unpack_from("<H", s0, stroff)[0]
    return s0, [stroff + struct.unpack_from("<H", s0, stroff + 2 + 2 * k)[0] for k in range(cnt)]


def mes_strings(mes):
    cnt = struct.unpack_from("<H", mes, 0)[0]
    return mes, [struct.unpack_from("<H", mes, 2 + 2 * k)[0] for k in range(cnt)]


def text_sources(data_dir):
    """Yield (source, file, buffer, string offsets) for every field file and the world-map text; buffer is None
    for an flevel entry without a text section."""
    flevel = open(os.path.join(data_dir, "field", "flevel.lgp"), "rb").read()
    for name, blob in lgp_entries(flevel):
        if "." in name:
            continue
        try:
            buf, starts = field_strings(lzs(blob[4:]))
        except (struct.error, IndexError):
            yield "flevel", name, None, None
            continue
        yield "flevel", name, buf, starts
    world = open(os.path.join(data_dir, "wm", "world_us.lgp"), "rb").read()
    for name, blob in lgp_entries(world):
        if name.lower() == "mes":
            buf, starts = mes_strings(blob)
            yield "world", name, buf, starts


def cmd_audit(a):
    counts = {s: collections.Counter() for s in EXPECTED_COUNTS}
    digits = collections.Counter()
    bad, skipped, files, examples = [], [], set(), []
    for src, name, buf, starts in text_sources(a.data_dir):
        if buf is None:
            skipped.append(name)
            continue
        files.add((src, name))
        for k, s in enumerate(starts):
            for i, c in walk_text(buf, s):
                if 0xF6 <= c <= 0xF9:
                    counts[src]["F%X" % (c - 0xF0)] += 1
                    if c == 0xF6:
                        d = buf[i + 1] if i + 1 < len(buf) else None
                        if d is None or not 0x10 <= d <= 0x1A:
                            bad.append("%s %s string %d: F6 followed by %s"
                                       % (src, name, k, "end" if d is None else "%02X" % d))
                        else:
                            digits[d] += 1
                    if a.list:
                        examples.append("%s %-9s %3d +%04x: %s" % (src, name, k, i - s, buf[i:i + 2].hex(" ")))
    for line in examples:
        print(line)
    ok = True
    print("text files: %d field, %d world-map; %d flevel entries without a text section (%s)"
          % (sum(1 for f in files if f[0] == "flevel"), sum(1 for f in files if f[0] == "world"), len(skipped),
             ", ".join(sorted(skipped))))
    for src, want in EXPECTED_COUNTS.items():
        got = {kk: counts[src][kk] for kk in want}
        same = got == want
        ok &= same
        print("%s %-6s %s%s" % ("ok  " if same else "FAIL", src, " ".join("%s %d" % kv for kv in got.items()),
                                "" if same else "   (docs/button-prompts.md: %s)" % " ".join("%s %d" % kv for kv in want.items())))
    print("F6 digits: " + ", ".join("%02X %s %d" % (d, BIT_NAME[DIGITS[d - 0x10]], n) for d, n in sorted(digits.items())))
    if bad:
        ok = False
        for b in bad:
            print("FAIL " + b)
    else:
        print("ok   F6 is always followed by a digit 0x10..0x1A (%d of %d)"
              % (sum(digits.values()), sum(c["F6"] for c in counts.values())))
    print("PASS" if ok else "FAIL")
    return 0 if ok else 1


# ---- self-test -----------------------------------------------------------------------------------------
def selftest():
    from PIL import Image
    fails = []

    def check(name, cond):
        print(("ok   " if cond else "FAIL ") + name)
        if not cond:
            fails.append(name)

    t = parse_tables()
    # the decoder table, both in this mirror and in the C source
    check("C digit table is Circle L1 L2 R1 R2 START SELECT UP DOWN LEFT RIGHT", t["digits"] == DIGITS)
    check("C single-byte codes F7 Triangle, F8 Square, F9 Cross",
          t["single"] == {0xF7: TRIANGLE, 0xF8: SQUARE, 0xF9: CROSS})
    for d in range(0x10, 0x1B):
        check("decode F6 %02X -> 2 bytes, %s" % (d, BIT_NAME[DIGITS[d - 0x10]]), decode(bytes([0xF6, d])) == (2, DIGITS[d - 0x10]))
    check("decode stray F6 (F6 41) -> 1 byte, Circle", decode(bytes([0xF6, 0x41])) == (1, CIRCLE))
    check("decode F6 at the end (F6 FF) -> 1 byte, Circle", decode(bytes([0xF6, 0xFF])) == (1, CIRCLE))
    check("decode F7/F8/F9 -> 1 byte", [decode(bytes([c, 0x10])) for c in (0xF7, 0xF8, 0xF9)]
          == [(1, TRIANGLE), (1, SQUARE), (1, CROSS)])
    check("decode an ordinary glyph -> 0", decode(bytes([0x41])) == (0, None))
    # every PSX bit of the digit table and F7..F9 has an action, and the default map gives the 3DS button
    want = {CIRCLE: "A", CROSS: "B", TRIANGLE: "X", SQUARE: "Y", L1: "L", R1: "R", L2: "ZL", R2: "ZR",
            SELECT: "SELECT", START: "START", UP: "D-pad up", DOWN: "D-pad down", LEFT: "D-pad left",
            RIGHT: "D-pad right"}
    m = default_map(True)
    check("default map (New 3DS): Circle A, Cross B, Triangle X, Square Y, L1 L, R1 R, L2 ZL, R2 ZR, ...",
          all(CELL_NAMES[cell_for(action_for_bit(b), m[action_for_bit(b)])] == n for b, n in want.items()))
    m = default_map(False)
    check("Old 3DS: L2 and R2 show the touch buttons",
          [CELL_NAMES[cell_for(action_for_bit(b), m[action_for_bit(b)])] for b in (L2, R2)] == ["touch L2", "touch R2"])
    m = expected_map("swapped")
    check("swapped map: Circle B, Cross A", [CELL_NAMES[cell_for(action_for_bit(b), m[action_for_bit(b)])]
                                            for b in (CIRCLE, CROSS)] == ["B", "A"])
    # the text walker skips operands
    buf = bytes([0x41, 0xFE, 0xDD, 0xF6, 0xF9, 0xF9, 0xFE, 0xE2, 0xF6, 0xF7, 0xF8, 0xF9, 0xFA, 0xF6, 0xF6, 0x13, 0xFF])
    codes = [c for _, c in walk_text(buf, 0) if 0xF6 <= c <= 0xF9]
    check("text walker: operands of FE DD, FE E2 and FA are not codes", codes == [0xF9, 0xF6])
    # the atlas: cells inside it, not overlapping, each with ink, pairwise distinct
    W, H = t["W"], t["H"]
    rects = [(c["x"], c["y"], c["x"] + c["w"], c["y"] + c["h"]) for c in t["cells"]]
    check("%d cells, all inside the %dx%d atlas" % (len(rects), W, H),
          len(rects) == 21 and all(0 <= r[0] and r[2] <= W and 0 <= r[1] and r[3] <= H for r in rects))
    check("cells do not overlap", all(a[2] <= b[0] or b[2] <= a[0] or a[3] <= b[1] or b[3] <= a[1]
                                      for i, a in enumerate(rects) for b in rects[i + 1:]))
    px = build_atlas(t)
    check("every cell has opaque pixels", all(any(px[(c["y"] + y) * W + c["x"] + x] for y in range(c["h"])
                                                  for x in range(c["w"])) for c in t["cells"]))
    rgba = atlas_rgba(t, px)
    check("no opaque palette entry is pure black (the colour key)",
          all((v & 0xFFFFFF) != 0 for v in t["palette"][1:]) and t["palette"][0] == 0)
    check("cells pairwise distinct", check_distinct(t, rgba))
    # the classifier, both directions, on a synthetic top screen: every cell over a window gradient
    cands = candidates(t)
    img = Image.new("RGB", (400, 240))
    pix = img.load()
    for y in range(240):
        for x in range(400):
            pix[x, y] = (0, 20 + y // 4, 120 + y // 3)
    placed = []
    for i, c in enumerate(t["cells"]):
        x640, y640 = 60 + (i % 7) * 80, 40 + (i // 7) * 120 + (i % 2)
        down = downsample(cand_cell(cands, i), x640 & 1, y640 & 1)
        sx, sy = x640 // 2 + 40, y640 // 2
        for yy, row in enumerate(down):
            for xx, (a, col) in enumerate(row):
                bg = pix[sx + xx, sy + yy]
                pix[sx + xx, sy + yy] = tuple(int(round(a * col[k] + (1 - a) * bg[k])) for k in range(3))
        placed.append((i, x640, y640))
    good = 0
    for i, x640, y640 in placed:
        r = classify(img, x640, y640, cands)
        good += r[0][1] == i and r[1][0] / max(r[0][0], 1e-9) >= MARGIN
    check("classifier: each of %d synthetic glyphs wins as itself with margin %.1f" % (len(placed), MARGIN),
          good == len(placed))
    r = classify(img, placed[1][1], placed[1][2], cands)
    check("classifier: the A glyph does not classify as B", r[0][1] != 2)
    # the trace replay: appear, change, gone, cues
    log = "\n".join(["prompt: code f6 psx 0020 act 0 ctl 1 x 56 y 40 s 2",
                     "prompt: code f9 psx 0040 act 1 ctl 2 x 90 y 40 s 2",
                     "prompt: probe cue default",
                     "prompt: code f6 psx 0020 act 0 ctl 2 x 56 y 40 s 2",
                     "prompt: gone ctl 1 x 56 y 40 s 2",
                     "prompt: gone ctl 2 x 90 y 40 s 2",
                     "prompt: probe cue swapped"])
    snaps, final, _ = replay(log)
    check("trace replay: cue snapshots and gone lines",
          [sorted((k, v["ctl"]) for k, v in snaps[n].items()) for n in ("default", "swapped")]
          == [[((56, 40, 2), 1), ((90, 40, 2), 2)], [((56, 40, 2), 2)]])
    print("PASS" if not fails else "FAIL: %d case(s)" % len(fails))
    return 0 if not fails else 1


def cand_cell(cands, cid):
    return next(cell for i, _, cell in cands if i == cid)


def main(argv=None):
    if argv is None:
        argv = sys.argv[1:]
    if argv == ["--selftest"]:
        return selftest()
    ap = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    ap.add_argument("--selftest", action="store_true", help="decoder, atlas, classifier and trace self-tests")
    sub = ap.add_subparsers(dest="mode")
    p = sub.add_parser("atlas", help="the dumped atlas equals the one regenerated from prompt_glyphs.c")
    p.add_argument("run")
    p = sub.add_parser("screen", help="classify every traced glyph in the run's screenshots")
    p.add_argument("run")
    p.add_argument("--expect-map", default="default", choices=["default", "swapped", "unbound"],
                   help="the map in force when there are no probe cues (default: default)")
    p.add_argument("--shot", help="screenshot name (top-NAME.png) to check the final trace state against")
    p.add_argument("--code", help="only glyphs of this text code (hex, e.g. f9)")
    p.add_argument("--positions-from", help="take the trace from this run (for a build without -DPROMPT_TRACE)")
    p.add_argument("--pc-caps", help="the game data folder: add the PC key caps of menu_us.lgp as candidates")
    p.add_argument("--expect-pc", action="store_true", help="expect the PC key cap of each code (the base build)")
    p = sub.add_parser("audit", help="button references in the user's field and world-map text")
    p.add_argument("data_dir")
    p.add_argument("--list", action="store_true", help="print every reference")
    a = ap.parse_args(argv)
    if a.selftest:
        return selftest()
    if a.mode == "atlas":
        return cmd_atlas(a)
    if a.mode == "screen":
        return cmd_screen(a)
    if a.mode == "audit":
        a.data_dir = os.path.expanduser(a.data_dir)
        return cmd_audit(a)
    ap.print_help()
    return 2


if __name__ == "__main__":
    sys.exit(main())
