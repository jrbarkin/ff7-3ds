#!/usr/bin/env python3
"""Deterministic check that the bottom-screen panels use the game's window gradient.

Usage: tools/ui_gradient_check.py RUN_DIR [NAME]      (RUN_DIR/bottom-NAME.png and top-NAME.png; NAME defaults to menu)
       tools/ui_gradient_check.py --expect R,G,B R,G,B R,G,B R,G,B   (tl tr bl br; default: the corners the UI logged in RUN_DIR/ff7.log, else the new-game colours)

The game's window colours are g_FieldWindowColours (savemap windowColors, +0x48), 4 RGB corners; the bottom-screen
panels (port/3ds/ui_draw.c window()) draw the same 4 corners.  Checks, on the bottom crop:
  1. the empty second party card window at 2..130 x 83..137 has, just inside its 4 px frame (the gradient runs inside x+3, w-6),
     corner pixels within TOL of the expected corners (bilinear, so the sample point is inset a few px and the
     expected value is interpolated to it);
  2. the left edge is brighter than the right edge for the default colours (shading runs left to right, not top to
     bottom): |tl-tr| + |bl-br| > |tl-bl| + |tr-br| in the pixels.
On the top crop (the game's own window, found as the largest region whose corner colours match) it reports the
corner colours it sees; with --expect the top window's corners are checked with the same tolerance.
Exit status 0 only when every check passes.
"""
import os
import re
import sys
from PIL import Image

DEFAULT = [(0x00, 0x00, 0xB0), (0x00, 0x00, 0x50), (0x00, 0x00, 0x80), (0x00, 0x00, 0x20)]  # tl tr bl br (new game)
TOL = 14
PANEL = (5, 86, 122, 48)  # x, y, w, h of the gradient inside the second party card (2, 83, 128, 54) minus its 3 px frame (empty in the new-game menu shot: a bare window)
INSET = 1


def lerp(a, b, t):
    return tuple(a[i] + (b[i] - a[i]) * t for i in range(3))


def expected(corners, u, v):
    tl, tr, bl, br = corners
    return lerp(lerp(tl, tr, u), lerp(bl, br, u), v)


def near(p, q, tol=TOL):
    return all(abs(p[i] - q[i]) <= tol for i in range(3))


def check_panel(img, corners, rect=PANEL):
    x, y, w, h = rect
    ok = True
    for name, (px, py) in (("tl", (x + INSET, y + INSET)), ("tr", (x + w - 1 - INSET, y + INSET)),
                           ("bl", (x + INSET, y + h - 1 - INSET)), ("br", (x + w - 1 - INSET, y + h - 1 - INSET))):
        u, v = (px - x) / float(w - 1), (py - y) / float(h - 1)
        want = expected(corners, u, v)
        got = img.getpixel((px, py))[:3]
        good = near(got, want)
        print("  panel %s at (%d,%d): got %s want ~%s %s" % (name, px, py, got, tuple(int(c) for c in want),
                                                              "PASS" if good else "FAIL"))
        ok &= good
    return ok


def main(argv):
    corners = list(DEFAULT)
    explicit = bool(argv) and argv[0] == "--expect"
    if explicit:
        corners = [tuple(int(c) for c in a.split(",")) for a in argv[1:5]]
        argv = argv[5:]
    if not argv:
        print(__doc__)
        return 2
    run, name = argv[0], (argv[1] if len(argv) > 1 else "menu")
    if not explicit:  # the corners the UI itself reported last ("ui: window colours tl r,g,b tr .. bl .. br .."), else the default
        try:
            for line in open(os.path.join(run, "ff7.log"), errors="replace"):
                m = re.search(r"ui: window colours tl (\S+) tr (\S+) bl (\S+) br (\S+)", line)
                if m:
                    corners = [tuple(int(c) for c in g.split(",")) for g in m.groups()]
        except OSError:
            pass
        print("  expected corners (tl tr bl br): %s" % (corners,))
    bottom = Image.open(os.path.join(run, "bottom-%s.png" % name)).convert("RGB")
    ok = check_panel(bottom, corners)
    # shading direction
    px = lambda x, y: bottom.getpixel((x, y))[:3]
    x, y, w, h = PANEL
    horiz = sum(abs(a - b) for a, b in zip(px(x + INSET, y + INSET), px(x + w - 1 - INSET, y + INSET))) + \
        sum(abs(a - b) for a, b in zip(px(x + INSET, y + h - 1 - INSET), px(x + w - 1 - INSET, y + h - 1 - INSET)))
    vert = sum(abs(a - b) for a, b in zip(px(x + INSET, y + INSET), px(x + INSET, y + h - 1 - INSET))) + \
        sum(abs(a - b) for a, b in zip(px(x + w - 1 - INSET, y + INSET), px(x + w - 1 - INSET, y + h - 1 - INSET)))
    dirok = horiz > vert
    print("  shades left to right (horizontal %d > vertical %d): %s" % (horiz, vert, "PASS" if dirok else "FAIL"))
    ok &= dirok
    top = Image.open(os.path.join(run, "top-%s.png" % name)).convert("RGB")
    ok &= check_top(top, corners)
    print("RESULT: %s" % ("PASS" if ok else "FAIL"))
    return 0 if ok else 1


def run_of(vals, at):
    """(start, end) of the run of True containing index at, bridging gaps of up to 3 (text strokes)."""
    lo = hi = at
    gap = 0
    i = at
    while i > 0 and gap <= 3:
        i -= 1
        if vals[i]:
            lo, gap = i, 0
        else:
            gap += 1
    gap, i = 0, at
    while i < len(vals) - 1 and gap <= 3:
        i += 1
        if vals[i]:
            hi, gap = i, 0
        else:
            gap += 1
    return lo, hi


def fit_t(corner_a, corner_b, p):
    """Fraction t in [0,1] with lerp(a, b, t) ~ p (per-channel least squares), or None when none fits."""
    best = None
    for k in range(0, 101):
        t = k / 100.0
        if near(p, lerp(corner_a, corner_b, t), TOL):
            best = t
    return best


def check_top(top, corners):
    """The game's own window (the main menu's big left window in the menu scenario): pure blue-ish interior.
    Its left corners are fully visible, so they must equal the expected tl and bl.  Its right edge is under the
    command menu, so the far pixel of the top and bottom rows must lie on the tl-tr and bl-br segments."""
    W, H = top.size
    cx, cy = 100, 100
    iswin = lambda p: p[0] <= 6 and p[1] <= 6 and p[2] >= 16 and p[2] > 0
    row = [iswin(top.getpixel((x, cy))) for x in range(W)]
    col = [iswin(top.getpixel((cx, y))) for y in range(H)]
    x0, x1 = run_of(row, cx)
    y0, y1 = run_of(col, cy)
    print("  top window interior: x %d..%d, y %d..%d" % (x0, x1, y0, y1))
    ok = x1 - x0 > 100 and y1 - y0 > 100
    tl, tr, bl, br = corners
    for name, pt, want in (("tl", (x0 + 1, y0 + 1), tl), ("bl", (x0 + 1, y1 - 1), bl)):
        got = top.getpixel(pt)[:3]
        good = near(got, want)
        print("  top window %s at %s: got %s want ~%s %s" % (name, pt, got, want, "PASS" if good else "FAIL"))
        ok &= good
    for name, y, a, b in (("top row", y0 + 1, tl, tr), ("bottom row", y1 - 1, bl, br)):
        got = top.getpixel((x1 - 1, y))[:3]
        t = fit_t(a, b, got)
        good = t is not None and t > 0.3
        print("  top window %s far pixel %s: lies on the %s segment at t=%s %s" % (
            name, got, "tl-tr" if a is tl else "bl-br", t, "PASS" if good else "FAIL"))
        ok &= good
    return ok


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
