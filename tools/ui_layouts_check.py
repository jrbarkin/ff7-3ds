#!/usr/bin/env python3
"""Deterministic check for the bottom-screen layouts, run on the crops of tools/scenarios/ui_layouts.json.

Usage: tools/ui_layouts_check.py RUN_DIR

Expectations (crops are RUN_DIR/bottom-<name>.png):
  title, newgame-fieldstart       opening layout, text bands have glyph structure, no party cards
  movie-1..3 (opening movie)      cinematic: mean luma < 12, no party-card structure
  back-on-field                   field layout
  battle-start, battle-mid        battle layout
Also proves ui_text_check still flags solid blocks: the field crop with its text bands painted solid
must report SOLID-BLOCKS.  Exit status 0 only when everything holds.
"""
import os
import sys
from PIL import Image, ImageDraw

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import ui_text_check as C  # noqa: E402

EXPECT = [("title", "opening"), ("newgame-fieldstart", "opening"), ("movie-1", "cinematic"),
          ("movie-2", "cinematic"), ("movie-3", "cinematic"), ("back-on-field", "field"),
          ("battle-start", "battle"), ("battle-mid", "battle")]


def main(run):
    ok = True
    for name, layout in EXPECT:
        path = os.path.join(run, "bottom-%s.png" % name)
        good = C.check(path, layout)
        print("%s: %s" % (name, "PASS" if good else "FAIL"))
        ok &= good
    # the checker must still catch glyph-less blocks
    src = Image.open(os.path.join(run, "bottom-back-on-field.png")).convert("RGB")
    bad = src.copy()
    d = ImageDraw.Draw(bad)
    for band in C.BANDS["field"].values():
        y0, y1, x0, x1 = band[:4]
        d.rectangle([x0, y0 + 2, x1 - 1, y1 - 3], fill=(255, 255, 255))
    badpath = os.path.join(run, "synthetic-solid-field.png")
    bad.save(badpath)
    caught = not C.check_bands(badpath, bad, "field")  # bypass detection: the paint also covers the party cards
    print("synthetic solid blocks flagged: %s" % ("PASS" if caught else "FAIL"))
    ok &= caught
    print("RESULT: %s" % ("PASS" if ok else "FAIL"))
    return 0 if ok else 1


if __name__ == "__main__":
    sys.exit(main(sys.argv[1]))
