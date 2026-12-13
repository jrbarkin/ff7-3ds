#!/usr/bin/env python3
"""Stereo gate for a StereoDump run (docs/stereo.md "Checks").

Usage: stereo_check.py RUN [--mono MONO_RUN] [--min-probes N] [--mode 1|2] [--halo-tol N] [--halo-max PCT]

--mode keeps only the battle (1) or field (2) dumps (the STEREOM line of each dump).

RUN (a run directory or its ff7.log) comes from a GFX_TRACE build with Stereo=1 and StereoDump=N. The STEREO lines
say which StereoDebug mode the run used (debug=..., absent in Stage 5a logs, which were all zero disparity):

- debug=1 (zero) and debug=2 (noscene): every stereo dump must have L == R byte for byte (diffpx=0). In noscene
  only the flat layer is drawn, so this is the "UI identical in both eyes" check for the whole frame.
- debug=0 (depth): the battle UI band (game rows 332..479, diffui) must be the same in both eyes in every battle
  stereo dump (STEREOM mode=1; a field draws its scene in those rows), some dump must differ somewhere (depth is drawn at all), and the disparity probes must match. Each STEREOP
  line lists probes (a box in top-screen pixels and the D the formula expects from the draw's z). For every dump
  whose two eyes were saved (RUN/stereo/<frame>-L.bin and -R.bin, 240x400 RGBA8 in the GPU's tiled layout), each
  probe is block matched: 8x8 blocks of the left eye inside the box, searched along x in the right eye within
  +-24 px, sub-pixel by a parabola through the best three, and the probe's disparity is the median over its
  textured blocks. Every measured probe must be within 1 px of its expected D, and at least --min-probes (default
  5) must be measured. The probes are also counted by band: at the far clamp (D = s*Df, the field's base layer and
  backdrop), at the screen plane (D = 0), and between.
- depth, halo: in every dump whose eyes were saved, a game-area pixel of the left eye is a halo pixel when no pixel
  of the right eye in the frame's disparity band (x + d, d from -s*Dn - 1 to s*Df + 1, from the STEREOP line) is
  within --halo-tol (default 24) levels of it in each of R, G and B; and the same the other way, each right-eye
  pixel against the left eye at x - d. The worse of the two directions counts. A correct pair only shows such
  pixels where one eye sees what the other doesn't, a strip at most s*(Dn + Df) wide along depth edges. Each dump's
  halo pixels must stay at or below --halo-max (default 0.5) percent of the game area. (Luma alone missed the
  field's pure green strips: green's luma, about 150, matches mid-grey.)

- depth, feet (--min-feet N): a field dump's STEREOFEET line gives, per visible entity, its position projected to
  the screen, the floor's parallax z/w there (the walkmesh, gfx_c3d.cpp floor_at; 0.9997 off the walkmesh) and the
  lowest model vertex near it, and how many nearer model triangles overlap the boxes below. For each entity on the
  walkmesh with no such triangle and no layer-2 tile in the box below (those keep their own z; they are reported, not
  gated), whose lowest vertex is within 16 game rows of its position, two boxes are block matched like a probe: the lowest model pixels (56x11 top-screen pixels ending at the
  lowest vertex) and the floor directly beneath (56x11 below it; one row of blocks, since a floor that comes
  toward the camera changes its D quickly with the row). The expected D of the feet (that vertex's z) and of
  the floor must be within 1 px of each other, and so must the two measured disparities, and the floor's measured D
  must be within 1 px of its expected D. At least N such entities must be measured (default 0: no feet gate).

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
PROBE_PARAMS = re.compile(r"STEREOP f=(\d+) s=([\d.]+) .*?dn=([\d.]+) df=([\d.]+)")
GAME_X0, GAME_X1 = 40, 360  # the game area's columns on the top screen
MODE_LINE = re.compile(r"STEREOM f=(\d+) mode=(\d+)")
FEET_LINE = re.compile(r"STEREOFEET f=(\d+) n=(\d+)((?: [-\d.]+(?:,[-\d.]+){6,8})*)")
FULL_PARAMS = re.compile(r"STEREOP f=(\d+) s=([\d.]+) k=([\d.]+) zc=([\d.]+) dn=([\d.]+) df=([\d.]+)")
FLOOR_Z = 0.9997  # the base layer's z: STEREOFEET's floor value off the walkmesh
W, H = 400, 240  # the top screen in pixels; the game area is x 40..359
BLOCK, SEARCH = 8, 24


def load(path):
    if os.path.isdir(path):
        path = os.path.join(path, "ff7.log")
    rows, probes, params, modes = [], {}, {}, {}
    with open(path, errors="replace") as f:
        for line in f:
            m = LINE.search(line)
            if m:
                r = {k: (v if k.startswith("hash") else int(v)) for k, v in zip(KEYS, m.groups())}
                for k, v in EXTRA.findall(line[m.end():]):
                    r[k] = int(v)
                rows.append(r)
                continue
            m = MODE_LINE.search(line)
            if m:
                modes[int(m.group(1))] = int(m.group(2))
                continue
            m = PROBE_LINE.search(line)
            if m:
                ps = []
                for item in m.group(3).split():
                    x0, y0, x1, y1, d = item.split(",")
                    ps.append((int(x0), int(y0), int(x1), int(y1), float(d)))
                probes[int(m.group(1))] = ps
                p = PROBE_PARAMS.search(line)
                if p:
                    params[int(p.group(1))] = (float(p.group(2)), float(p.group(3)), float(p.group(4)))
    for r in rows:
        r["mode"] = modes.get(r["f"], 1)  # 1 battle, 2 field; logs before Stage 5c are all battle
    return rows, probes, os.path.dirname(os.path.abspath(path)), params


def load_feet(path):
    """STEREOFEET entries {f: [(x, y, zroot, zfloor, xfeet, yfeet, zfeet)]} and {f: (s, k, zc, dn, df)}."""
    if os.path.isdir(path):
        path = os.path.join(path, "ff7.log")
    feet, full = {}, {}
    with open(path, errors="replace") as f:
        for line in f:
            m = FEET_LINE.search(line)
            if m:
                feet[int(m.group(1))] = [(tuple(float(v) for v in item.split(",")) + (0.0, 0.0))[:9]
                                         for item in m.group(3).split()]
                continue
            m = FULL_PARAMS.search(line)
            if m:
                full[int(m.group(1))] = tuple(float(v) for v in m.groups()[1:])
    return feet, full


def check_feet(rows, feet, full, folder, min_feet):
    """The feet probe: an entity's lowest model pixels against the floor directly beneath them."""
    ok = True
    measured = good_n = off_mesh = expected_bad = occluded = 0
    l2 = [0, 0]  # feet over layer-2 floor tiles: measured, within 1 px (reported, not gated)
    worst = 0.0
    for r in rows:
        f = r["f"]
        if not r["stereo"] or f not in feet or f not in full:
            continue
        lp = os.path.join(folder, "stereo", "%06u-L.bin" % f)
        rp = os.path.join(folder, "stereo", "%06u-R.bin" % f)
        if not (os.path.exists(lp) and os.path.exists(rp)):
            continue
        s, k, zc, dn, df = full[f]

        def dexp(z):
            return s * max(-dn, min(df, k * (z - zc)))
        L, R = read_eye(lp), read_eye(rp)
        for x, y, zroot, zfloor, xf, yf, zfeet, occl, tiles in feet[f]:
            if abs(zfloor - FLOOR_Z) < 1e-6:
                off_mesh += 1
                continue
            if occl:
                occluded += 1  # another model in front of the boxes: they would measure that model
                continue
            if abs(yf - y) > 16:
                continue  # the lowest vertex near it is not its feet
            cx, cy = int(round(xf / 2 + 40)), int(round(yf / 2))
            if not (GAME_X0 + 20 <= cx <= GAME_X1 - 20 and 18 <= cy <= H - 20):
                continue
            ef, et = dexp(zfeet), dexp(zfloor)
            exp_ok = abs(ef - et) <= 1.0
            mf, nf = probe_disparity(L, R, (cx - 28, cy - 10, cx + 28, cy + 1), ef)
            mt, nt = probe_disparity(L, R, (cx - 28, cy + 1, cx + 28, cy + 12), et)
            line = ("  f=%d feet (%d,%d): expected feet %.2f floor %.2f (the backdrop: %.2f); measured feet %s floor %s"
                    % (f, cx, cy, ef, et, s * df, "%.2f" % mf if mf is not None else "-",
                       "%.2f" % mt if mt is not None else "-"))
            if tiles:  # the floor beneath is (partly) layer-2 tiles, which keep their own z: reported only
                if mf is not None and mt is not None:
                    l2[0] += 1
                    l2[1] += abs(mf - mt) <= 1.0
                print(line + "  (layer-2 tiles beneath: not gated)")
                continue
            expected_bad += not exp_ok
            if mf is None or mt is None:
                print(line + "  (not measured: %d/%d textured blocks)%s" % (nf, nt, "" if exp_ok else "  FEET OFF"))
                continue
            measured += 1
            err = max(abs(mf - mt), abs(mt - et))
            worst = max(worst, err, abs(ef - et))
            good = exp_ok and err <= 1.0
            good_n += good
            print(line + ("" if good else "  FEET OFF by %.2f" % max(err, abs(ef - et))))
    print("feet: %d measured, %d within 1 px, worst %.2f px; %d entities off the walkmesh, %d with a nearer model "
          "over the boxes; %d with the expected feet and floor more than 1 px apart"
          % (measured, good_n, worst, off_mesh, occluded, expected_bad))
    print("feet over layer-2 floor tiles (their own z, not gated): %d measured, %d with feet and floor within 1 px"
          % tuple(l2))
    if measured < min_feet:
        ok = False
        print("FAIL: fewer than %d feet measured" % min_feet)
    if good_n < measured or expected_bad:
        ok = False
        print("FAIL: feet off the floor beneath them by more than 1 px")
    return ok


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


def read_rgb(path):
    """A dumped top buffer as rows of (r, g, b), screen row y and column x (see read_eye)."""
    with open(path, "rb") as f:
        b = f.read()
    if len(b) != W * H * 4:
        raise ValueError("%s: %d bytes, expected %d" % (path, len(b), W * H * 4))
    return [[(b[o + 3], b[o + 2], b[o + 1]) for o in (tiled_index(239 - y, x, 240) * 4 for x in range(W))]
            for y in range(H)]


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


def halo_fraction(L, R, dlo, dhi, tol):
    """Halo pixels of eye L against eye R (no R pixel in the band x+dlo..x+dhi within tol in each of R, G and B) and
    pixels tested, over the game area minus a margin of the band's width at each side. L and R are read_rgb rows;
    call it with the eyes swapped and the band negated for the other direction."""
    m = max(abs(dlo), abs(dhi)) + 1
    bad = n = 0
    for y in range(H):
        lr, rr = L[y], R[y]
        for x in range(GAME_X0 + m, GAME_X1 - m):
            v = lr[x]
            n += 1
            if rr[x] == v:
                continue
            r0, g0, b0 = v
            for d in range(dlo, dhi + 1):
                r1, g1, b1 = rr[x + d]
                if abs(r1 - r0) <= tol and abs(g1 - g0) <= tol and abs(b1 - b0) <= tol:
                    break
            else:
                bad += 1
    return bad, n


def check_halo(rows, params, folder, tol, max_pct):
    ok = True
    worst = 0.0
    dumps = 0
    for r in rows:
        f = r["f"]
        if not r["stereo"] or f not in params:
            continue
        lp = os.path.join(folder, "stereo", "%06u-L.bin" % f)
        rp = os.path.join(folder, "stereo", "%06u-R.bin" % f)
        if not (os.path.exists(lp) and os.path.exists(rp)):
            continue
        s, dn, df = params[f]
        dlo, dhi = -int(s * dn + 0.999) - 1, int(s * df + 0.999) + 1
        L, R = read_rgb(lp), read_rgb(rp)
        bad_lr, n = halo_fraction(L, R, dlo, dhi, tol)
        bad_rl, _ = halo_fraction(R, L, -dhi, -dlo, tol)
        bad, way = (bad_lr, "L->R") if bad_lr >= bad_rl else (bad_rl, "R->L")
        pct = 100.0 * bad / max(n, 1)
        dumps += 1
        worst = max(worst, pct)
        if pct > max_pct:
            ok = False
            print("  f=%d halo %.3f%% %s (L->R %d, R->L %d of %d pixels, band %d..%d)  OVER %.2f%%"
                  % (f, pct, way, bad_lr, bad_rl, n, dlo, dhi, max_pct))
    print("halo: %d dumps with both eyes saved, worst %.3f%% of the game area, RGB both ways (limit %.2f%%, tolerance "
          "%d levels per channel)" % (dumps, worst, max_pct, tol))
    return ok


def check_probes(rows, probes, folder, min_probes, params=None):
    ok = True
    measured = within = dumps = 0
    worst = 0.0
    bands = {"far": [0, 0], "screen": [0, 0], "between": [0, 0]}  # measured, within 1 px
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
            far = params[f][0] * params[f][2] if params and f in params else None
            band = ("screen" if abs(d_exp) <= 0.25 else "far" if far is not None and abs(d_exp - far) <= 0.25
                    else "between")
            bands[band][0] += 1
            bands[band][1] += good
            print("  f=%d probe (%d,%d)-(%d,%d) expected %.2f measured %.2f (%d blocks)%s"
                  % (f, x0, y0, x1, y1, d_exp, d, nb, "" if good else "  OFF BY %.2f" % err))
    print("disparity probes: %d dumps with both eyes saved, %d probes measured, %d within 1 px, worst error %.2f px"
          % (dumps, measured, within, worst))
    print("probe bands (measured/within 1 px): far clamp %d/%d, screen plane %d/%d, between %d/%d"
          % tuple(bands[k][i] for k in ("far", "screen", "between") for i in (0, 1)))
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
    ap.add_argument("--halo-tol", type=int, default=24)
    ap.add_argument("--halo-max", type=float, default=0.5)
    ap.add_argument("--mode", type=int, choices=(1, 2), help="check only battle (1) or field (2) dumps")
    ap.add_argument("--min-feet", type=int, default=0, help="feet probes that must be measured (field, depth)")
    a = ap.parse_args(argv)
    rows, probes, folder, params = load(a.run)
    if a.mode:
        rows = [r for r in rows if r["mode"] == a.mode]
        if not rows:
            print("FAIL: no mode=%d dumps in %s" % (a.mode, a.run))
            return 1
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
        bst = [r for r in st if r["mode"] == 1]  # the band is the battle's UI; a field draws its scene there
        bad = [r for r in bst if r.get("diffui", 1)]
        print("UI band (game rows 332..479, battle dumps): L != R in %d of %d dumps, max %d pixels; field dumps %d"
              % (len(bad), len(bst), max([r.get("diffui", 0) for r in bst] or [0]), len(st) - len(bst)))
        if bad:
            ok = False
            print("FAIL: the UI band differs between the eyes at frames %s" % ", ".join(str(r["f"]) for r in bad[:10]))
        if not any(r["diffpx"] for r in st):
            ok = False
            print("FAIL: no dump differs between the eyes: no depth drawn")
        ok = check_probes(st, probes, folder, a.min_probes, params) and ok
        ok = check_halo(st, params, folder, a.halo_tol, a.halo_max) and ok
        feet, full = load_feet(a.run)
        if feet or a.min_feet:
            ok = check_feet(st, feet, full, folder, a.min_feet) and ok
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
