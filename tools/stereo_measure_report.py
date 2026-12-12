#!/usr/bin/env python3
"""Print the last cumulative SM* lines (Stage 5.0 stereo measurement, port/3ds/stereo_measure.cpp) of one or more run dirs.

usage: stereo_measure_report.py RUNDIR...   (runs of a build made with EXTRA_DEFS="-DGFX_TRACE -DSTEREO_MEASURE")
Each SM line is cumulative, so the last line per key (class, class+category, class+texture group, field) is the result."""
import re
import sys


def last_lines(path):
    keep = {}
    for line in open(path, errors="replace"):
        m = re.search(r"\b(SM|SMZ|SMF|SMT|SMTILE|SMVRAM)\b (.*)", line)
        if not m:
            continue
        tag, rest = m.groups()
        f = dict(p.split("=", 1) for p in rest.split() if "=" in p)
        if tag == "SMF":
            key = (tag, f.get("cls"), f.get("tex"), f.get("ztest"), f.get("blend"), f.get("box16"), f.get("z"))
        elif tag == "SMT":
            key = (tag, f.get("field"), rest.split()[0] if "field" not in f else "")
        elif tag == "SMTILE":
            key = (tag, f.get("field"), f.get("layer"))
        elif tag == "SMVRAM":
            key = (tag,)
        else:
            key = (tag, f.get("cls"), f.get("cat"))
        keep[key] = (tag, rest)
    return keep


def main(argv):
    if not argv:
        print(__doc__)
        return 2
    for d in argv:
        print("== " + d)
        for key, (tag, rest) in sorted(last_lines(d.rstrip("/") + "/ff7.log").items(), key=lambda kv: tuple(str(x) for x in kv[0])):
            print(tag, rest)
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
