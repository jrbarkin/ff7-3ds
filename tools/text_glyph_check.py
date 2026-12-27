#!/usr/bin/env python3
"""Compare the glyph layout of a dialogue box on the 3DS top screen with the PC game.

Usage:
    tools/text_glyph_check.py PORT.png REF.png [--ref-crop L,T,R,B] [--region L,T,R,B] [--max-offset 1.0]
                              [--out cmp.png] [--json]

PORT.png is the 400x240 top-screen crop that azahar_run.py writes (top-<name>.png; the game area is
x 40..360) or a 320x240 image.  REF.png is a PC frame: the 640x480 client area (pc_window.py client,
paired_run pc-<name>.png) or a window capture with --ref-crop to strip the frame.  Every image that is
not 320x240 is box-filtered to 320x240, which is what the port's supersampled 640x480 target is
filtered to on the top screen (docs/text-legibility.md).

For each image the script finds the dialogue window (the light frame around the blue panel; the first
one from the top, inside --region when given, in 320x240 coordinates of the game area), takes
its interior, finds the text lines (rows with ink: pixels whose darkest channel is above 100, i.e.
white or half-covered white glyph pixels) and, per line, the runs of columns that hold ink.  Run
starts and ends are glyph boundaries (a run is one glyph, or several glyphs that touch).  Positions
are relative to the window's left frame, so a window that sits elsewhere on the screen (the Steam
Edition centres the 640x448 field vertically, the game draws it at the top) does not count.

Reported, per line and overall:
  - mean boundary offset: the boundaries (run starts and ends, in x order) of the reference and the port
    are aligned one to one, in order, starts with starts and ends with ends; a pair costs its distance in
    pixels and a boundary left without a partner (two glyphs that run together, or one that splits) costs
    UNMATCHED (8 px, one glyph cell); the total divided by the number of reference boundaries;
  - missing spaces: word gaps of the reference (ink-free runs of WORD_GAP or more columns between two
    glyph runs) where the port's widest ink-free run (one pixel of slack each side) is narrower than
    min(WORD_GAP, reference gap - 1), i.e. no longer reads as a space.
Pass: the same number of text lines, mean offset <= --max-offset (1.0 px) and no missing space.

Gap mode (no reference needed): tools/text_glyph_check.py PORT.png --gaps [--text "Machine Gun"] [--max-glyph 11]
finds the first window and fails when adjacent glyphs of a text line touch.  Touching glyphs merge into one
ink run, so a run wider than --max-glyph columns (the widest single glyph's ink at 320x240 is 10) is
reported as touching glyphs and, with --text, the number of runs must equal the number of non-space
characters of the line (for text whose letters never touch on the PC).  Used for the battle message
window ("Machine Gun": the M touched the a).  --box L,T,R,B checks a text area of the bottom screen (no window frame there to find;
e.g. the "Menu" button of tools/ui_polish_check.py).
Exit status 0 on pass, 1 on fail, 2 when a window or the text lines cannot be found.
"""
import argparse
import json
import sys

from PIL import Image, ImageDraw

INK = 100          # darkest channel above this: glyph ink (white 231, a white texel averaged with shadow ~130)
FRAME = 150        # darkest channel above this: the light window frame
MIN_FRAME_RUN = 60 # a window frame edge is at least this many pixels long
WORD_GAP = 3       # an ink-free run this wide between glyph runs is a word gap (letter gaps are 0-2 px here)
UNMATCHED = 8      # cost of a glyph boundary without a partner: one glyph cell (16 px at 640x480)


def load(path, crop=None):
    img = Image.open(path).convert("RGB")
    if crop:
        img = img.crop(crop)
    if img.size == (400, 240):
        img = img.crop((40, 0, 360, 240))
    if img.size != (320, 240):
        img = img.resize((320, 240), Image.BOX)
    return img


def is_blue(p):
    return p[2] > 40 and p[2] > p[0] + 30 and p[2] > p[1] + 30


def find_window(img):
    """(left, top, right, bottom) of the first dialogue window from the top: two light horizontal frame
    edges of the same extent with a mostly blue interior between them."""
    w, h = img.size
    px = img.load()
    edges = []
    for y in range(h):
        best = (0, 0, 0)
        x = 0
        while x < w:
            if min(px[x, y]) > FRAME:
                x0 = x
                while x < w and min(px[x, y]) > FRAME:
                    x += 1
                if x - x0 > best[0]:
                    best = (x - x0, x0, x - 1)
            else:
                x += 1
        if best[0] >= MIN_FRAME_RUN:
            edges.append((y, best[1], best[2]))
    for i, (top, l0, r0) in enumerate(edges):
        inner = [px[x, top + 3] for x in range(l0 + 3, r0 - 2)] if top + 3 < h else []
        if not inner or sum(1 for p in inner if is_blue(p)) < 0.8 * len(inner):
            continue
        for bottom, l1, r1 in edges[i + 1:]:
            if bottom - top >= 16 and abs(l1 - l0) <= 2 and abs(r1 - r0) <= 2:
                return (min(l0, l1), top, max(r0, r1), bottom)
    return None


def text_lines(img, win):
    """Per text line: (y0, y1, ink-column flags relative to the window's left edge)."""
    left, top, right, bottom = win
    px = img.load()
    x0, x1, y0, y1 = left + 3, right - 3, top + 3, bottom - 3
    rows = [y for y in range(y0, y1 + 1) if any(min(px[x, y]) > INK for x in range(x0, x1 + 1))]
    bands = []
    for y in rows:
        if bands and y - bands[-1][1] <= 2:
            bands[-1][1] = y
        else:
            bands.append([y, y])
    lines = []
    for b0, b1 in bands:
        if b1 - b0 < 3:
            continue
        cols = [any(min(px[x, y]) > INK for y in range(b0, b1 + 1)) for x in range(x0, x1 + 1)]
        lines.append((b0, b1, cols, x0 - left))
    return lines


def runs(cols, base):
    out = []
    x = 0
    while x < len(cols):
        if cols[x]:
            s = x
            while x < len(cols) and cols[x]:
                x += 1
            out.append((s + base, x - 1 + base))
        else:
            x += 1
    return out


def events(run_list):
    """Glyph boundaries in x order: (x, 0) for a run start, (x, 1) for a run end."""
    return sorted([(s, 0) for s, _ in run_list] + [(e, 1) for _, e in run_list])


def align(ref_ev, port_ev):
    """Order-preserving one-to-one alignment of two boundary sequences.  A pair of boundaries of the
    same kind costs their distance; a boundary left without a partner (two glyphs that run together on
    one side, or a glyph split in two) costs UNMATCHED.  Returns (total cost, unmatched count)."""
    n, m = len(ref_ev), len(port_ev)
    INF = float("inf")
    cost = [[INF] * (m + 1) for _ in range(n + 1)]
    unm = [[0] * (m + 1) for _ in range(n + 1)]
    cost[0][0] = 0.0
    for i in range(n + 1):
        for j in range(m + 1):
            c = cost[i][j]
            if c == INF:
                continue
            if i < n and c + UNMATCHED < cost[i + 1][j]:
                cost[i + 1][j], unm[i + 1][j] = c + UNMATCHED, unm[i][j] + 1
            if j < m and c + UNMATCHED < cost[i][j + 1]:
                cost[i][j + 1], unm[i][j + 1] = c + UNMATCHED, unm[i][j] + 1
            if i < n and j < m and ref_ev[i][1] == port_ev[j][1]:
                d = abs(ref_ev[i][0] - port_ev[j][0])
                if d < UNMATCHED and c + d < cost[i + 1][j + 1]:
                    cost[i + 1][j + 1], unm[i + 1][j + 1] = c + d, unm[i][j]
    return cost[n][m], unm[n][m]


def compare_line(ref_runs, port_runs, port_cols, base):
    ref_ev, port_ev = events(ref_runs), events(port_runs)
    total, unmatched = align(ref_ev, port_ev)
    gaps = [(a[1] + 1, b[0] - 1) for a, b in zip(ref_runs, ref_runs[1:]) if b[0] - a[1] - 1 >= WORD_GAP]
    missing = []
    for g0, g1 in gaps:
        # the widest ink-free run of the port around the reference gap (one pixel of slack on each side)
        best = cur = 0
        for x in range(g0 - 1, g1 + 2):
            free = 0 <= x - base < len(port_cols) and not port_cols[x - base]
            cur = cur + 1 if free else 0
            best = max(best, cur)
        if best < min(WORD_GAP, g1 - g0):
            missing.append((g0, g1, best))
    return total, len(ref_ev), unmatched, gaps, missing


def gap_mode(a):
    port = load(a.port)
    if a.region:
        port = port.crop(tuple(int(v) for v in a.region.split(",")))
    res = {"port": a.port}
    if a.box:  # bottom-screen mode: the box L,T,R,B (320x240) is the text area, no window to find
        bl, bt, br, bb = (int(v) for v in a.box.split(","))
        win = (bl - 3, bt - 3, br + 3, bb + 3)
    else:
        win = find_window(port)
    res["window_port"] = win
    if not win:
        res["error"] = "no window in the port frame"
        print(json.dumps(res) if a.json else res["error"])
        return 2
    lines = text_lines(port, win)
    if not lines:
        res["error"] = "no text line in the window"
        print(json.dumps(res) if a.json else res["error"])
        return 2
    bad = []
    for i, (y0, y1, cols, base) in enumerate(lines):
        rr = runs(cols, base)
        for s0, e0 in rr:
            if e0 - s0 + 1 > a.max_glyph:
                bad.append("line %d: ink run x %d..%d is %d px wide (> %d): touching glyphs" % (i, s0, e0, e0 - s0 + 1, a.max_glyph))
        if a.text is not None and i == 0:
            want = len(a.text.replace(" ", ""))
            if len(rr) != want:
                bad.append("line 0: %d ink runs for %d glyphs of %r: glyphs touch or split" % (len(rr), want, a.text))
        res.setdefault("lines", []).append({"line": i, "runs": rr})
    res["touching"] = bad
    res["pass"] = not bad
    if a.json:
        print(json.dumps(res))
    else:
        for b in bad:
            print(b)
        print("glyph gaps: %s" % ("PASS" if not bad else "FAIL"))
    return 0 if not bad else 1


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("port")
    ap.add_argument("ref", nargs="?")
    ap.add_argument("--gaps", action="store_true", help="gap mode: no reference, fail when glyphs of a line touch")
    ap.add_argument("--text", help="gap mode: the expected text of the (first) line")
    ap.add_argument("--max-glyph", type=int, default=11, help="gap mode: widest ink run of one glyph")
    ap.add_argument("--box", help="gap mode, bottom screen: L,T,R,B (320x240) of the text area, used as is instead of finding a window")
    ap.add_argument("--ref-crop", help="L,T,R,B crop of the reference before scaling (window frame)")
    ap.add_argument("--region", help="L,T,R,B in 320x240 game-area pixels: look for the window only there")
    ap.add_argument("--max-offset", type=float, default=1.0)
    ap.add_argument("--out", help="write a 4x side-by-side of the two window crops with the runs marked")
    ap.add_argument("--json", action="store_true")
    a = ap.parse_args()

    if a.gaps:
        return gap_mode(a)
    if not a.ref:
        ap.error("REF.png is required unless --gaps is given")
    crop = tuple(int(v) for v in a.ref_crop.split(",")) if a.ref_crop else None
    port, ref = load(a.port), load(a.ref, crop)
    if a.region:
        region = tuple(int(v) for v in a.region.split(","))
        port, ref = port.crop(region), ref.crop(region)
    res = {"port": a.port, "ref": a.ref}
    wp, wr = find_window(port), find_window(ref)
    res["window_port"], res["window_ref"] = wp, wr
    if not wp or not wr:
        res["error"] = "no dialogue window in %s" % ("the port frame" if not wp else "the reference")
        print(json.dumps(res) if a.json else res["error"])
        return 2
    lp, lr = text_lines(port, wp), text_lines(ref, wr)
    res["lines_port"], res["lines_ref"] = len(lp), len(lr)
    if not lr or len(lp) != len(lr):
        res["error"] = "text lines: port %d, reference %d" % (len(lp), len(lr))
        res["pass"] = False
        print(json.dumps(res) if a.json else res["error"])
        return 1 if lr else 2
    total, n, missing_all, per_line = 0.0, 0, [], []
    for i, ((p0, p1, pc, pb), (r0, r1, rc, rb)) in enumerate(zip(lp, lr)):
        pr, rr = runs(pc, pb), runs(rc, rb)
        cost, k, unmatched, gaps, missing = compare_line(rr, pr, pc, pb)
        total += cost
        n += k
        missing_all += [(i, g) for g in missing]
        per_line.append({"line": i, "runs_port": len(pr), "runs_ref": len(rr), "mean_offset": round(cost / k, 3) if k else 0.0,
                         "unmatched_boundaries": unmatched, "word_gaps_ref": gaps, "missing_spaces": missing,
                         "port_runs": pr, "ref_runs": rr})
    res["lines"] = per_line
    res["mean_offset"] = round(total / n, 3) if n else 0.0
    res["missing_spaces"] = len(missing_all)
    res["pass"] = res["mean_offset"] <= a.max_offset and not missing_all
    if a.out:
        scale = 4
        crops = []
        for img, win, lines in ((ref, wr, lr), (port, wp, lp)):
            c = img.crop((win[0], win[1], win[2] + 1, win[3] + 1)).resize(((win[2] - win[0] + 1) * scale, (win[3] - win[1] + 1) * scale), Image.NEAREST)
            dr = ImageDraw.Draw(c)
            for y0, y1, cols, base in lines:
                for s, e in runs(cols, base):
                    dr.line([(s * scale, (y1 - win[1] + 2) * scale), ((e + 1) * scale - 1, (y1 - win[1] + 2) * scale)], fill=(255, 64, 64), width=2)
            crops.append(c)
        out = Image.new("RGB", (max(c.width for c in crops), sum(c.height for c in crops) + 8), (255, 0, 255))
        out.paste(crops[0], (0, 0))
        out.paste(crops[1], (0, crops[0].height + 8))
        out.save(a.out)
    if a.json:
        print(json.dumps(res))
    else:
        for l in per_line:
            print("line %d: glyph runs port %d ref %d, mean boundary offset %.2f px, unmatched boundaries %d, word gaps %d, missing %s"
                  % (l["line"], l["runs_port"], l["runs_ref"], l["mean_offset"], l["unmatched_boundaries"], len(l["word_gaps_ref"]),
                     ["x %d..%d: port gap %d px" % m for m in l["missing_spaces"]] or 0))
        print("mean boundary offset %.3f px (limit %.2f), missing spaces %d -> %s"
              % (res["mean_offset"], a.max_offset, res["missing_spaces"], "PASS" if res["pass"] else "FAIL"))
    return 0 if res["pass"] else 1


if __name__ == "__main__":
    sys.exit(main())
