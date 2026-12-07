#!/usr/bin/env python3
"""Deterministic checks for the bottom-screen UI polish (area: ui): glyph gaps, padding, no squeezing.

Usage: tools/ui_polish_check.py RUN_DIR [--static-only]

RUN_DIR holds the crops of tools/scenarios/ui_layouts.json (bottom-<name>.png, top-<name>.png) and ff7.log.
  gaps    "MP" and "LMT" (party card 1), "Menu" and "Mark" (button row) and "Materia" (tab button) on the bottom screen:
          tools/text_glyph_check.py --gaps --box semantics (an ink run wider than one glyph, or fewer runs than glyphs,
          means touching glyphs: M, W, m and w are wider than their window.bin advance).
  pad     the ink of every bottom panel (party cards, header, tab/enemy/logo panel) keeps at least the game's inset from
          the frame's outer edge: PAD_X on the left and right, PAD_Y on top, PAD_BOT at the bottom.  The game's inset is measured on the
          top screen (the command window rows below the hand cursor: frame column 0x7B,0xC6,0x31 outside in, then the first white ink column).
  scale   static: every C2D_DrawImageAt of gg_text in port/3ds/ui_gamegfx.c has scale 1.0f, 1.0f and no squeeze variable
          is left; run log: the "shortened ... (not scaled)" lines are listed (a string that did not fit was cut, not squeezed).
Exit status 0 only when everything holds."""
import os
import re
import sys
from PIL import Image

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import text_glyph_check as T  # noqa: E402

HERE = os.path.dirname(os.path.abspath(__file__))
TOP_X0 = 40
PAD_X, PAD_Y, PAD_BOT = 6, 6, 4
INK = 150
# (label, image, text, box L,T,R,B in 320x240).  Card 1 is at y 28 (party_cards: MP cell y+29, LMT y+41, ink from +2)
GAPS = [("MP", "battle-start", "MP", (6, 59, 31, 71)), ("LMT", "battle-start", "LMT", (6, 70, 38, 78)),
        ("Menu", "battle-start", "Menu", (8, 220, 56, 233)), ("Mark", "battle-start", "Mark", (264, 220, 312, 233)),
        ("Materia", "back-on-field", "Materia", (188, 34, 236, 44))]
# panels: (label, image, x, y, w, h)
PANELS = [("card 1", "battle-start", 2, 28, 128, 54), ("card 2", "battle-start", 2, 83, 128, 54), ("header", "battle-start", 2, 2, 316, 24),
          ("enemy panel", "battle-start", 132, 26, 186, 186), ("title header", "title", 2, 2, 316, 24), ("title panel", "title", 2, 28, 316, 182)]


def check_gaps(run):
    ok = True
    for label, name, text, box in GAPS:
        img = Image.open(os.path.join(run, "bottom-%s.png" % name)).convert("RGB")
        win = (box[0] - 3, box[1] - 3, box[2] + 3, box[3] + 3)
        lines = T.text_lines(img, win)
        bad = []
        if not lines:
            bad.append("no ink")
        else:
            rr = T.runs(lines[0][2], lines[0][3])
            for s0, e0 in rr:
                if e0 - s0 + 1 > 11:
                    bad.append("run x %d..%d is %d px wide" % (s0, e0, e0 - s0 + 1))
            if len(rr) != len(text.replace(" ", "")):
                bad.append("%d ink runs for %d glyphs" % (len(rr), len(text)))
        print("gaps %-8s %s %s" % (label, "ok" if not bad else "FAIL-GLYPHS-TOUCH", "; ".join(bad)))
        ok &= not bad
    return ok


def game_inset(top):
    """Left inset of the command window's text on the top screen: first white ink column minus the frame column."""
    t = top.crop((TOP_X0, 0, TOP_X0 + 320, 240))
    row = 200
    fx = [x for x in range(60, 110) if t.getpixel((x, row)) == (0x7B, 0x7B, 0x7B) and t.getpixel((x + 1, row)) == (0xC6, 0xC6, 0xC6)
          and t.getpixel((x + 2, row)) == (0x31, 0x31, 0x31)]
    if not fx:
        return None
    ink = [x for y in range(186, 220) for x in range(fx[0] + 3, fx[0] + 40) if min(t.getpixel((x, y))) > 200]
    return (min(ink) - fx[0]) if ink else None


def ink_box(img, x, y, w, h):
    """Bounding box of the white/light ink inside the panel, 4 px in from the edge (the frame) on every side."""
    xs, ys = [], []
    for yy in range(y + 4, y + h - 4):
        for xx in range(x + 4, x + w - 4):
            if min(img.getpixel((xx, yy))) > INK:
                xs.append(xx)
                ys.append(yy)
    return (min(xs), min(ys), max(xs), max(ys)) if xs else None


def check_pad(run):
    ok = True
    top = Image.open(os.path.join(run, "top-battle-start.png")).convert("RGB")
    gi = game_inset(top)
    need_x = max(PAD_X, gi) if gi is not None else PAD_X
    print("pad: the game's 1x window inset (top screen command window) is %s px; required here %d px left/right, %d top, %d bottom"
          % (gi, need_x, PAD_Y, PAD_BOT))
    for label, name, x, y, w, h in PANELS:
        path = os.path.join(run, "bottom-%s.png" % name)
        if not os.path.exists(path):
            print("pad %-12s (no %s crop)" % (label, name))
            continue
        img = Image.open(path).convert("RGB")
        b = ink_box(img, x, y, w, h)
        if b is None:
            print("pad %-12s no ink (empty panel)" % label)
            continue
        l, t, r, bt = b[0] - x, b[1] - y, x + w - 1 - b[2], y + h - 1 - b[3]
        good = l >= need_x and r >= need_x and t >= PAD_Y and bt >= PAD_BOT
        print("pad %-12s ink inset left %d right %d top %d bottom %d %s" % (label, l, r, t, bt, "ok" if good else "FAIL-PADDING"))
        ok &= good
    return ok


def scale_ok(body):
    """Every C2D_DrawImageAt of the text path has scale 1.0f, 1.0f and no squeeze variable (sx) is in it."""
    calls = re.findall(r"C2D_DrawImageAt\(([^;]*)\);", body)
    return bool(calls) and all(re.search(r"NULL,\s*1\.0f,\s*1\.0f\)?$", c.strip()) for c in calls) and "sx" not in body


def check_scale(run):
    src = open(os.path.join(HERE, "..", "port", "3ds", "ui_gamegfx.c")).read()
    body = src[src.index("int gg_text(const char *s"):src.index("int gg_frame_ready")]
    ok = scale_ok(body)
    print("scale: gg_text draws its glyphs at scale 1.0f x 1.0f with no squeeze variable: %s" % ("ok" if ok else "FAIL-SCALED"))
    log = os.path.join(run, "ff7.log")
    if os.path.exists(log):
        cut = [l.strip() for l in open(log, errors="replace") if "not scaled" in l]
        sq = [l for l in open(log, errors="replace") if "squeez" in l.lower() and "ui:" in l]
        print("scale: %d string(s) shortened in the run log, %d squeezed %s" % (len(cut), len(sq), "ok" if not sq else "FAIL-SQUEEZED"))
        for c in cut[:8]:
            print("   " + c)
        ok &= not sq
    return ok


def main(argv):
    args = [a for a in argv if not a.startswith("--")]
    if not args:
        print(__doc__)
        return 2
    run = args[0]
    ok = check_scale(run)
    if "--static-only" not in argv:
        ok &= check_gaps(run)
        ok &= check_pad(run)
    print("PASS" if ok else "FAIL")
    return 0 if ok else 1


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
