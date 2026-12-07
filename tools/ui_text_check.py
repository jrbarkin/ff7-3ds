#!/usr/bin/env python3
"""Layout-aware check of the 3DS bottom-screen companion UI.

Usage: tools/ui_text_check.py [--layout opening|field|battle|cinematic] bottom-shot.png[=layout] [...]
(the 320x240 bottom-screen crops that azahar_run.py writes as bottom-<name>.png)

The UI has four layouts (port/3ds/ui_state.h enum UiLayout):
  opening    title, NEW GAME, before gameplay starts: logo panel, no party
  field      party cards (left) and the items/materia/key tab panel (right)
  battle     party cards (left) and the enemy panel (right)
  cinematic  during an FMV: dark, no party, panels or buttons (at most dim text)
The layout is detected from the pixels (see detect_layout); "file.png=battle" or --layout asserts it, and a
detection that disagrees with the assertion fails the check.

Text check, per layout: for each text band the script finds the bright "ink" pixels and measures the mean
number of ink/no-ink transitions per scanline, the fill (ink pixels over the ink bounding box) and the
fraction of adjacent scanlines that differ.  Real glyphs have many strokes (many transitions, low fill,
varying rows); a lost glyph alpha (stale blend or alpha-test state under Citro2D) draws solid bars: few
transitions, high fill, identical rows.  Cinematic: mean luminance under MAX_CINEMATIC_LUMA, no party-card
structure and almost no bright pixels.  Opening also requires no party-card structure.
Exit status 0 only when every check passes.
"""
import sys
from PIL import Image

LAYOUTS = ("opening", "field", "battle", "cinematic")

# per layout: name: (y0, y1, x0, x1, min_transitions, required)
# Bands are 320x240 bottom-screen regions that hold text in that layout (ui_draw.c).
BANDS = {
    "opening": {"header": (5, 21, 4, 160, 8.0, True), "title": (76, 108, 40, 280, 8.0, True),
                "sub": (126, 142, 100, 220, 8.0, True)},
    "field": {"header": (5, 21, 4, 150, 8.0, True), "name": (29, 43, 8, 84, 8.0, True),
              "tabs": (29, 43, 134, 270, 4.0, True), "list": (46, 58, 138, 240, 6.0, False)},
    "battle": {"header": (5, 21, 4, 150, 8.0, True), "name": (29, 43, 8, 84, 8.0, True),
               "enemy": (45, 59, 138, 200, 3.5, True)},
}
MAX_FILL = 0.62           # glyphs: ~0.2-0.5; solid bars: ~0.8-1.0
MIN_ROW_VARIATION = 0.2   # glyph rows differ from their neighbours; bars repeat the same row
MAX_CINEMATIC_LUMA = 12.0  # mean 0..255 over the whole crop; the idle UI background alone is ~9-14, panels 40+
MAX_CINEMATIC_INK = 0.002  # fraction of bright pixels (dim title text only)


def is_ink(p):
    # white, pale blue or gold, brighter than the panel; and the game font's cyan (0,230,230) and dim grey (106)
    return min(p) > 95 or (p[2] > 150 and p[0] > 100) or (p[1] > 150 and p[2] > 150 and p[0] < 60)


def luma(p):
    return 0.299 * p[0] + 0.587 * p[1] + 0.114 * p[2]


def mean_luma(img):
    px = list(img.getdata())
    return sum(luma(p) for p in px) / float(len(px))


def ink_fraction(img):
    px = list(img.getdata())
    return sum(1 for p in px if is_ink(p)) / float(len(px))


def window_blue(p):
    return p[2] >= 0x30 and p[2] > p[0] + 20


def party_cards_present(img):
    """Three stacked blue windows at x 2..130 (y 28/83/138, 52 high) with dark gaps between them."""
    px = img.load()
    cards = all(window_blue(px[90, y]) for y in (40, 95, 150))  # x 90: right of the names and gauges, left of the numbers
    gaps = all(max(px[66, y]) < 0x30 for y in (81, 136))
    return cards and gaps


def detect_layout(img):
    if party_cards_present(img):
        # the field tab buttons draw a light border on row 28; the battle enemy panel has none there
        return "field" if min(img.getpixel((150, 28))) > 110 else "battle"
    if mean_luma(img) < MAX_CINEMATIC_LUMA:
        return "cinematic"
    return "opening"


def measure(img, band):
    y0, y1, x0, x1 = band[:4]
    px = img.load()
    rows = [[1 if is_ink(px[x, y]) else 0 for x in range(x0, x1)] for y in range(y0, y1)]
    ink = [r for r in rows if any(r)]
    if not ink:
        return None
    trans = [sum(1 for a, b in zip(r, r[1:]) if a != b) for r in ink]
    xs = [x for r in ink for x, v in enumerate(r) if v]
    fill = sum(sum(r) for r in ink) / float((max(xs) - min(xs) + 1) * len(ink))
    diff = sum(1 for a, b in zip(ink, ink[1:]) if a != b) / float(max(1, len(ink) - 1))
    return sum(trans) / float(len(trans)), fill, diff


def check_bands(path, img, layout):
    ok = True
    for name, band in BANDS[layout].items():
        m = measure(img, band)
        if m is None:
            if band[5]:
                print("%s [%s] %s: no text pixels" % (path, layout, name))
                ok = False
            continue
        t, f, d = m
        good = t >= band[4] and f <= MAX_FILL and d >= MIN_ROW_VARIATION
        print("%s [%s] %s: transitions/row=%.1f fill=%.2f rowvar=%.2f %s"
              % (path, layout, name, t, f, d, "ok" if good else "SOLID-BLOCKS"))
        ok &= good
    return ok


def check(path, want=None):
    img = Image.open(path).convert("RGB")
    if img.size != (320, 240):
        print("%s: expected a 320x240 bottom-screen crop, got %dx%d" % (path, img.size[0], img.size[1]))
        return False
    layout = detect_layout(img)
    cards = party_cards_present(img)
    if want and want != layout:
        print("%s: expected layout %s, detected %s (mean luma %.1f, party cards %s)"
              % (path, want, layout, mean_luma(img), cards))
        return False
    if layout == "cinematic":
        lum, ink = mean_luma(img), ink_fraction(img)
        good = lum < MAX_CINEMATIC_LUMA and not cards and ink <= MAX_CINEMATIC_INK
        print("%s [cinematic] mean luma=%.1f (max %.1f) party cards=%s bright pixels=%.4f %s"
              % (path, lum, MAX_CINEMATIC_LUMA, "yes" if cards else "no", ink, "ok" if good else "NOT-QUIET"))
        return good
    if layout == "opening" and cards:
        return False
    return check_bands(path, img, layout)


def main(argv):
    forced = None
    args = []
    it = iter(argv)
    for a in it:
        if a == "--layout":
            forced = next(it)
        else:
            args.append(a)
    if forced and forced not in LAYOUTS:
        print("unknown layout " + forced)
        return 2
    res = []
    for a in args:
        path, _, want = a.partition("=")
        if want and want not in LAYOUTS:
            print("unknown layout " + want)
            return 2
        res.append(check(path, want or forced))
    return 0 if res and all(res) else 1


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
