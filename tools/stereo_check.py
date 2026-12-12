#!/usr/bin/env python3
"""Stereo gate for a StereoDump run (docs/stereo.md "Checks").

Usage: stereo_check.py RUN [--mono MONO_RUN] [--min-probes N]

RUN (a run directory or its ff7.log) comes from a GFX_TRACE build with Stereo=1 and StereoDump=N. The STEREO lines
say which StereoDebug mode the run used (debug=..., absent in Stage 5a logs, which were all zero disparity):

- debug=1 (zero) and debug=2 (noscene): every stereo dump must have L == R byte for byte (diffpx=0). In noscene
  only the flat layer is drawn, so this is the "UI identical in both eyes" check for the whole frame.
- debug=0 (depth): the battle UI band (game rows 332..479, diffui) must be the same in both eyes in every stereo
  dump, some dump must differ somewhere (depth is drawn at all), and the disparity probes must match. Each STEREOP
  line lists probes (a box in top-screen pixels and the D the formula expects from the draw's z). For every dump
  whose two eyes were saved (RUN/stereo/<frame>-L.bin and -R.bin, 240x400 RGBA8 in the GPU's tiled layout), each
  probe is block matched: 8x8 blocks of the left eye inside the box, searched along x in the right eye within
  +-24 px, sub-pixel by a parabola through the best three, and the probe's disparity is the median over its
  textured blocks. Every measured probe must be within 1 px of its expected D, and at least --min-probes (default
  5) must be measured.

In every mode the counters at the last line must read overflow=0 hazard=0 late=0, and cmdguard=0.

--mono MONO_RUN is the same scenario with stereo off and the same StereoDump. A scene's frames are the same in both
runs until an input lands on a different frame, so the k-th dump of one is matched with the k-th dump of the other.
The check reports how many leading dumps have L == mono (the same hashL), and fails if the left eye differs from
mono while the right eye (the live pass) still matches it: that would be a replay fault, not a divergence of the
game. Only meaningful with zero disparity.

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
EXTRA = re.compile(r"\b(cmdguard|debug|strength|diffui|untagged)=(\d+)")
PROBE_LINE = re.compile(r"STEREOP f=(\d+) .*? n=(\d+)((?: -?\d+,-?\d+,-?\d+,-?\d+,-?[\d.]+)*)")
W, H = 400, 240  # the top screen in pixels; the game area is x 40..359
BLOCK, SEARCH = 8, 24


def load(path):
    if os.path.isdir(path):
        path = os.path.join(path, "ff7.log")
    rows, probes = [], {}
    with open(path, errors="replace") as f:
        for line in f:
            m = LINE.search(line)
            if m:
                r = {k: (v if k.startswith("hash") else int(v)) for k, v in zip(KEYS, m.groups())}
                for k, v in EXTRA.findall(line[m.end():]):
                    r[k] = int(v)
                rows.append(r)
                continue
            m = PROBE_LINE.search(line)
            if m:
                ps = []
                for item in m.group(3).split():
                    x0, y0, x1, y1, d = item.split(",")
                    ps.append((int(x0), int(y0), int(x1), int(y1), float(d)))
                probes[int(m.group(1))] = ps
    return rows, probes, os.path.dirname(os.path.abspath(path))


def morton8(x, y):
    return (x & 1) | ((y & 1) << 1) | ((x & 2) << 1) | ((y & 2) << 2) | ((x & 4) << 2) | ((y & 4) << 3)


def tiled_index(x, y, width):
    return ((y >> 3) * (width >> 3) + (x >> 3)) * 64 + morton8(x & 7, y & 7)


def read_eye(path):
    """A dumped top buffer as luma rows, screen row y and column x (the buffer is rotated: column 239 - y, row x)."""
    with open(path, "rb") as f:
        b = f.read()
    if len(b) != W * H * 4:
        raise ValueError("%s: %d bytes, expected %d" % (path, len(b), W * H * 4))
    img = []
    for y in range(H):
        row = []
        for x in range(W):
            o = tiled_index(239 - y, x, 240) * 4  # little-endian RGBA8: bytes A, B, G, R
            row.append((299 * b[o + 3] + 587 * b[o + 2] + 114 * b[o + 1]) // 1000)
        img.append(row)
    return img


def block_disparity(L, R, bx, by):
    """D (right x minus left x) of the 8x8 left block at (bx, by), or None for a flat or ambiguous block."""
    blk = [L[by + j][bx:bx + BLOCK] for j in range(BLOCK)]
    vals = [v for r in blk for v in r]
    mean = sum(vals) / len(vals)
    if sum((v - mean) ** 2 for v in vals) / len(vals) < 16.0:  # std below 4 levels: nothing to match
        return None
    sad = {}
    for d in range(-SEARCH, SEARCH + 1):
        if bx + d < 0 or bx + d + BLOCK > W:
            continue
        s = 0
        for j in range(BLOCK):
            rr = R[by + j]
            lr = blk[j]
            for i in range(BLOCK):
                s += abs(lr[i] - rr[bx + d + i])
        sad[d] = s
    if not sad:
        return None
    best = min(sad, key=sad.get)
    others = [v for d, v in sad.items() if abs(d - best) >= 2]
    if others and min(others) <= sad[best] * 1.05 + 8:  # a repeating texture: no unique match
        return None
    if best - 1 in sad and best + 1 in sad:
        a, c = sad[best - 1], sad[best + 1]
        den = a - 2 * sad[best] + c
        if den > 0:
            return best + 0.5 * (a - c) / den
    return float(best)


def probe_disparity(L, R, box, d_exp):
    x0, y0, x1, y1 = box
    m = int(abs(d_exp) / 2) + 2  # the left eye's copy sits D/2 left of the box: stay inside it
    xs = list(range(x0 + m, x1 - m - BLOCK + 1, BLOCK))
    ys = list(range(y0 + 1, y1 - 1 - BLOCK + 1, BLOCK))
    cells = [(x, y) for y in ys for x in xs]
    if len(cells) > 32:
        step = len(cells) / 32.0
        cells = [cells[int(i * step)] for i in range(32)]
    ds = sorted(d for d in (block_disparity(L, R, x, y) for x, y in cells) if d is not None)
    if len(ds) < 3:
        return None, len(ds)
    n = len(ds)
    return (ds[n // 2] if n % 2 else 0.5 * (ds[n // 2 - 1] + ds[n // 2])), n


def check_probes(rows, probes, folder, min_probes):
    ok = True
    measured = within = dumps = 0
    worst = 0.0
    for r in rows:
        f = r["f"]
        if not r["stereo"] or f not in probes:
            continue
        lp = os.path.join(folder, "stereo", "%06u-L.bin" % f)
        rp = os.path.join(folder, "stereo", "%06u-R.bin" % f)
        if not (os.path.exists(lp) and os.path.exists(rp)):
            continue
        dumps += 1
        L, R = read_eye(lp), read_eye(rp)
        for x0, y0, x1, y1, d_exp in probes[f]:
            d, nb = probe_disparity(L, R, (x0, y0, x1, y1), d_exp)
            if d is None:
                print("  f=%d probe (%d,%d)-(%d,%d) expected %.2f: not measured (%d textured blocks)"
                      % (f, x0, y0, x1, y1, d_exp, nb))
                continue
            measured += 1
            err = abs(d - d_exp)
            worst = max(worst, err)
            good = err <= 1.0
            within += good
            print("  f=%d probe (%d,%d)-(%d,%d) expected %.2f measured %.2f (%d blocks)%s"
                  % (f, x0, y0, x1, y1, d_exp, d, nb, "" if good else "  OFF BY %.2f" % err))
    print("disparity probes: %d dumps with both eyes saved, %d probes measured, %d within 1 px, worst error %.2f px"
          % (dumps, measured, within, worst))
    if measured < min_probes:
        ok = False
        print("FAIL: fewer than %d probes measured" % min_probes)
    if within < measured:
        ok = False
        print("FAIL: %d probes off by more than 1 px" % (measured - within))
    return ok


def main(argv):
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("run")
    ap.add_argument("--mono", help="the same scenario with stereo off (the mono reference)")
    ap.add_argument("--min-probes", type=int, default=5)
    a = ap.parse_args(argv)
    rows, probes, folder = load(a.run)
    ok = True
    st = [r for r in rows if r["stereo"]]
    if not st:
        print("FAIL: no stereo dumps in %s" % a.run)
        return 1
    modes = sorted(set(r.get("debug", 1) for r in st))
    if len(modes) != 1:
        print("FAIL: mixed StereoDebug modes %s" % modes)
        return 1
    mode = modes[0]
    last = rows[-1]
    print("StereoDebug=%d (%s); stereo dumps %d (of %d); L != R in %d; max diffpx %d"
          % (mode, {0: "depth", 1: "zero", 2: "noscene"}.get(mode, "?"), len(st), len(rows),
             sum(1 for r in st if r["diffpx"]), max(r["diffpx"] for r in st)))
    print("counters at the last dump: stereo frames %d, overflow %d, hazard %d, late %d, forced clears %d, "
          "max record entries %d, command buffer guard %s" % (last["frames"], last["overflow"], last["hazard"],
                                                              last["late"], last["forced"], last["maxentries"],
                                                              last.get("cmdguard", "?")))
    if mode in (1, 2):
        bad = [r for r in st if r["diffpx"]]
        if bad:
            ok = False
            print("FAIL: L != R at frames %s" % ", ".join(str(r["f"]) for r in bad[:10]))
    else:
        bad = [r for r in st if r.get("diffui", 1)]
        print("UI band (game rows 332..479): L != R in %d of %d dumps, max %d pixels"
              % (len(bad), len(st), max(r.get("diffui", 0) for r in st)))
        if bad:
            ok = False
            print("FAIL: the UI band differs between the eyes at frames %s" % ", ".join(str(r["f"]) for r in bad[:10]))
        if not any(r["diffpx"] for r in st):
            ok = False
            print("FAIL: no dump differs between the eyes: no depth drawn")
        ok = check_probes(st, probes, folder, a.min_probes) and ok
    if last["overflow"] or last["hazard"] or last["late"] or last.get("cmdguard", 0):
        ok = False
        print("FAIL: overflow, hazard, late and cmdguard must read 0")
    if a.mono:
        mono = load(a.mono)[0]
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
