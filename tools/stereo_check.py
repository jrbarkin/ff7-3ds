#!/usr/bin/env python3
"""Stereo gate for a StereoDump run (docs/stereo.md "Checks").

Usage: stereo_check.py RUN [--mono MONO_RUN]

RUN (a run directory or its ff7.log) comes from a GFX_TRACE build with Stereo=1, StereoDebug=1 and StereoDump=N.
Its STEREO lines must show, for every stereo frame, L == R byte for byte (diffpx=0), and the counters at the last
line must read overflow=0 hazard=0 late=0.

--mono MONO_RUN is the same scenario with stereo off and the same StereoDump. A scene's frames are the same in both
runs until an input lands on a different frame, so the k-th dump of one is matched with the k-th dump of the other.
The check reports how many leading dumps have L == mono (the same hashL), and fails if the left eye differs from
mono while the right eye (the live pass, which mono code draws) still matches it: that would be a replay fault,
not a divergence of the game.

Exit 0 when the gate passes, 1 otherwise.
"""
import argparse
import os
import re
import sys

LINE = re.compile(r"STEREO f=(\d+) stereo=(\d) slider=(\d+) diffpx=(\d+) hashL=(\w+) hashR=(\w+) frames=(\d+) "
                  r"overflow=(\d+) hazard=(\d+) late=(\d+) forced=(\d+) maxentries=(\d+)")
KEYS = ("f", "stereo", "slider", "diffpx", "hashL", "hashR", "frames", "overflow", "hazard", "late", "forced",
        "maxentries")


def load(path):
    if os.path.isdir(path):
        path = os.path.join(path, "ff7.log")
    rows = []
    with open(path, errors="replace") as f:
        for line in f:
            m = LINE.search(line)
            if m:
                rows.append({k: (v if k.startswith("hash") else int(v)) for k, v in zip(KEYS, m.groups())})
    return rows


def main(argv):
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("run")
    ap.add_argument("--mono", help="the same scenario with stereo off (the mono reference)")
    a = ap.parse_args(argv)
    rows = load(a.run)
    ok = True
    st = [r for r in rows if r["stereo"]]
    if not st:
        print("FAIL: no stereo dumps in %s" % a.run)
        return 1
    bad = [r for r in st if r["diffpx"]]
    last = rows[-1]
    print("stereo dumps %d (of %d), L != R in %d; max diffpx %d" % (len(st), len(rows), len(bad),
                                                                   max(r["diffpx"] for r in st)))
    print("counters at the last dump: stereo frames %d, overflow %d, hazard %d, late %d, forced clears %d, "
          "max record entries %d" % (last["frames"], last["overflow"], last["hazard"], last["late"],
                                     last["forced"], last["maxentries"]))
    if bad:
        ok = False
        print("FAIL: L != R at frames %s" % ", ".join(str(r["f"]) for r in bad[:10]))
    if last["overflow"] or last["hazard"] or last["late"]:
        ok = False
        print("FAIL: overflow, hazard and late must read 0")
    if a.mono:
        mono = load(a.mono)
        n = min(len(rows), len(mono))
        lead = 0
        while lead < n and rows[lead]["hashL"] == mono[lead]["hashL"]:
            lead += 1
        same_l = sum(1 for i in range(n) if rows[i]["hashL"] == mono[i]["hashL"])
        same_r = sum(1 for i in range(n) if rows[i]["stereo"] and rows[i]["hashR"] == mono[i]["hashL"])
        fault = [i for i in range(n) if rows[i]["stereo"] and rows[i]["hashR"] == mono[i]["hashL"]
                 and rows[i]["hashL"] != mono[i]["hashL"]]
        print("mono reference: %d matched dumps; L == mono in the first %d (frames %d..%d here, %d..%d there), "
              "%d in all; R == mono in %d" % (n, lead, rows[0]["f"], rows[max(lead - 1, 0)]["f"], mono[0]["f"],
                                              mono[max(lead - 1, 0)]["f"], same_l, same_r))
        if fault:
            ok = False
            print("FAIL: L differs from mono where R matches it, dumps %s" % ", ".join(str(i) for i in fault[:10]))
    print("stereo_check: %s" % ("PASS" if ok else "FAIL"))
    return 0 if ok else 1


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
