#!/usr/bin/env python3
"""Deterministic check that the bottom-screen UI draws with the game's own menu font and gauges.

Usage: tools/ui_font_check.py RUN_DIR [NAME]    (RUN_DIR/bottom-NAME.png and top-NAME.png; NAME defaults to battle-start)

(a) Font. The party name in the battle HUD of the top screen (the game's own Menu_DrawEncodedString1x, usfont_l at
    320x240, centred in the 400x240 top crop) is compared with the party name on the bottom screen (party card 1).
    Both are reduced to an ink mask (white glyph pixels, the shadow excluded); the bottom name's left part (the top
    name is partly covered by the command window and the hand) is slid over the top HUD name row at a few scales,
    and the best zero-mean normalised correlation of the masks must reach MIN_CORR.  The system font scores well
    under it, the game font near 1.
(c) Gauges. The HP and MP gauges of party card 1 are sampled against the colours the decomp draws
    (Menu_DrawResourceGauge1x: the fill runs from the gauge colour at its left end to 0xC8C8C8 at its right end;
    HP 0x0080FF, MP 0x00FF80, battle_hud_lists.cpp:290-306), and the same row of the game's own HUD gauge on the top
    screen is sampled for reference.
(d) Window frame. The three-pixel bevel of a bottom panel (outside in 148, 222, 74 along the top edge) is compared
    with the one on the top screen's battle windows.
Exit status 0 only when every check passes.  --font-only / --gauge-only / --frame-only run one check."""
import os
import sys
from PIL import Image

MIN_CORR = 0.80
SCALES = (0.85, 0.92, 1.0, 1.08, 1.18)
TEMPLATE_W = 34        # px of the name's left part used (the command window covers the rest on the top screen)
TOP_X0 = 40            # the 320x240 game picture sits at x 40..360 of the 400x240 top crop
INK = 170              # white glyph ink is 230 in the game palette, the shadow and the window are darker
GAUGE_TOL = 26


def ink(img, x, y):
    return 1.0 if min(img.getpixel((x, y))) >= INK else 0.0


def mask(img, x0, y0, w, h):
    return [[ink(img, x, y) for x in range(x0, x0 + w)] for y in range(y0, y0 + h)]


def bbox(m):
    ys = [y for y, r in enumerate(m) if any(r)]
    xs = [x for r in m for x, v in enumerate(r) if v]
    if not ys:
        return None
    return min(xs), min(ys), max(xs) + 1, max(ys) + 1


def crop(m, b):
    return [r[b[0]:b[2]] for r in m[b[1]:b[3]]]


def scale(m, s):
    h, w = len(m), len(m[0])
    nw, nh = max(1, round(w * s)), max(1, round(h * s))
    return [[m[min(h - 1, int(y / s))][min(w - 1, int(x / s))] for x in range(nw)] for y in range(nh)]


def zncc(a, b):
    """Zero-mean normalised correlation of two equal-size 0/1 masks."""
    fa = [v for r in a for v in r]
    fb = [v for r in b for v in r]
    n = len(fa)
    ma, mb = sum(fa) / n, sum(fb) / n
    num = sum((x - ma) * (y - mb) for x, y in zip(fa, fb))
    da = sum((x - ma) ** 2 for x in fa) ** 0.5
    db = sum((y - mb) ** 2 for y in fb) ** 0.5
    return num / (da * db) if da > 0 and db > 0 else 0.0


def best_match(tmpl, region, rx0, ry0):
    best = (-1.0, None, None)
    for s in SCALES:
        t = scale(tmpl, s)
        th, tw = len(t), len(t[0])
        for y in range(len(region) - th + 1):
            for x in range(len(region[0]) - tw + 1):
                win = [r[x:x + tw] for r in region[y:y + th]]
                c = zncc(t, win)
                if c > best[0]:
                    best = (c, s, (rx0 + x, ry0 + y))
    return best


def check_font(bottom, top):
    # the bottom name: ink inside the name band of party card 1 (x 8..84, y 31..43, below the 3-pixel frame), tight box
    bm = mask(bottom, 8, 31, 76, 13)
    bb = bbox(bm)
    if bb is None:
        print("font: no ink in the bottom name band")
        return False
    tm = crop(bm, bb)
    tmpl = [r[:TEMPLATE_W] for r in tm]
    # the top HUD name row of slot 1: game x 14, y 174 (battle_hud_lists.cpp:633), searched with slack
    rx0, ry0, rw, rh = TOP_X0 + 8, 168, 44, 26
    # the active actor's name blinks between white (230) and grey (106): the ink threshold follows the commonest
    # bright neutral value of the row (the window behind is blue)
    neutral = [min(top.getpixel((x, y))) for y in range(ry0, ry0 + rh) for x in range(rx0, rx0 + rw)
               if max(top.getpixel((x, y))) - min(top.getpixel((x, y))) <= 24]
    bright = [v for v in neutral if v >= 90]
    cut = 0.75 * max(set(bright), key=bright.count) if bright else INK  # the commonest bright neutral value is the ink
    region = [[1.0 if (min(top.getpixel((x, y))) >= cut and max(top.getpixel((x, y))) - min(top.getpixel((x, y))) <= 24)
               else 0.0 for x in range(rx0, rx0 + rw)] for y in range(ry0, ry0 + rh)]
    corr, s, pos = best_match(tmpl, region, rx0, ry0)
    ok = corr >= MIN_CORR
    print("font: bottom name box %s, top best correlation %.3f at scale %s pos %s (min %.2f) %s"
          % (bb, corr, s, pos, MIN_CORR, "ok" if ok else "FAIL-FONT-MISMATCH"))
    return ok


def lerp(a, b, t):
    return tuple(a[i] + (b[i] - a[i]) * t for i in range(3))


def near(p, q, tol=GAUGE_TOL):
    return all(abs(p[i] - q[i]) <= tol for i in range(3))


def fill_extent(img, y, x0, x1):
    """Columns x0..x1 whose pixel on row y is gauge fill rather than the dark red track."""
    xs = [x for x in range(x0, x1) if max(img.getpixel((x, y))) > 90]
    if not xs:
        return None
    a = b = xs[0]
    while b + 1 < x1 and max(img.getpixel((b + 1, y))) > 90:  # the contiguous run (text beside the gauge is excluded)
        b += 1
    return a, b


def check_gauge(img, label, y, x0, x1, colour, tag):
    ext = fill_extent(img, y, x0, x1)
    if ext is None:
        print("gauge %s [%s]: no fill on row %d" % (label, tag, y))
        return False
    a, b = ext
    b -= 2  # the last pixels blend with the gauge's right-hand neighbour; sample just inside
    left, right = img.getpixel((a, y)), img.getpixel((b, y))
    want_l = lerp(colour, (0xC8, 0xC8, 0xC8), 0.0)
    t = (b - a) / float(max(1, b - a + 3))
    want_r = lerp(colour, (0xC8, 0xC8, 0xC8), t)
    mid = img.getpixel(((a + b) // 2, y))
    want_m = lerp(colour, (0xC8, 0xC8, 0xC8), 0.5 * t)
    ok = near(left, want_l) and near(right, want_r) and near(mid, want_m, GAUGE_TOL + 8)
    print("gauge %s [%s]: fill x %d..%d left %s (want %s) mid %s (want ~%s) right %s (want ~%s) %s"
          % (label, tag, a, b, left, tuple(int(v) for v in want_l), mid, tuple(int(v) for v in want_m), right,
             tuple(int(v) for v in want_r), "ok" if ok else "FAIL-GAUGE-COLOUR"))
    return ok


def check_gauges(bottom, top):
    ok = True
    # bottom: party card 1 at y 28: HP gauge x 32..82, fill rows 46..50; MP rows 57..61 (ui_draw.c party_cards)
    ok &= check_gauge(bottom, "HP", 48, 32, 82, (0x00, 0x80, 0xFF), "bottom")
    ok &= check_gauge(bottom, "MP", 59, 32, 82, (0x00, 0xFF, 0x80), "bottom")
    # top, for reference: slot 1 gauges at game x 144 (HP, 60 wide) and 207 (MP, 30 wide), y 182 (battle_hud_lists.cpp:290)
    ok &= check_gauge(top, "HP", 182, TOP_X0 + 144, TOP_X0 + 204, (0x00, 0x80, 0xFF), "top (game)")
    ok &= check_gauge(top, "MP", 182, TOP_X0 + 207, TOP_X0 + 237, (0x00, 0xFF, 0x80), "top (game)")
    return ok


def check_frame(bottom, top):
    """Bottom: the panel window at (132, 26, 186, 186) or the logo panel; sampled mid-edge, outside in."""
    want_top = (148, 222, 74)
    ok = True
    for label, img, x, y0 in (("bottom top-edge", bottom, 160, None), ("top top-edge", top, TOP_X0 + 150, None)):
        # find the first row (scanning down from y 20 on the bottom, 160 on the top) whose pixel is 148 grey
        rows = range(20, 60) if img is bottom else range(160, 175)
        found = None
        for y in rows:
            p = img.getpixel((x, y))
            if p == (148, 148, 148) and img.getpixel((x, y + 1)) == (222, 222, 222) and img.getpixel((x, y + 2)) == (74, 74, 74):
                found = y
                break
        good = found is not None
        print("frame %s: bevel 148,222,74 %s" % (label, "found at row %d ok" % found if good else "NOT FOUND FAIL-FRAME"))
        ok &= good
    return ok


def main(argv):
    flags = [a for a in argv if a.startswith("--")]
    args = [a for a in argv if not a.startswith("--")]
    if not args:
        print(__doc__)
        return 2
    run = args[0]
    name = args[1] if len(args) > 1 else "battle-start"
    bottom = Image.open(os.path.join(run, "bottom-%s.png" % name)).convert("RGB")
    top = Image.open(os.path.join(run, "top-%s.png" % name)).convert("RGB")
    only = [f for f in flags if f.endswith("-only")]
    ok = True
    if not only or "--font-only" in only:
        ok &= check_font(bottom, top)
    if not only or "--gauge-only" in only:
        ok &= check_gauges(bottom, top)
    if not only or "--frame-only" in only:
        ok &= check_frame(bottom, top)
    print("PASS" if ok else "FAIL")
    return 0 if ok else 1


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
