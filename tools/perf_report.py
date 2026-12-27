#!/usr/bin/env python3
"""Read FF7-3DS performance session CSVs (docs/performance-logging.md).

  tools/perf_report.py session-*.csv            report for one or more sessions (merged)
  tools/perf_report.py --compare A.csv B.csv    per-context diff of two sessions (B minus A)
  tools/perf_report.py a.csv --png out.png      also render charts (needs Pillow)

Rows are second (one per context per second), spike (a frame over 100 ms) and marker records.
"""
import argparse
import csv
import sys
from collections import defaultdict

PHASES = ["input", "game", "render", "wait", "sound", "tex", "movie", "other"]
# Columns appended by -DPERF_DETAIL builds (absent from release sessions): sub-phases of "game", then counters.
DETAIL_PHASES = ["d3d", "driver", "gte"]
DETAIL_COUNTERS = ["draws", "verts", "tex_binds", "state_changes", "rt_switches"]
# Logic sub-phases appended after "hooks" (l1_ms..l5_ms) and the logic-step counter; meaning depends on the context.
LOGIC_PHASES = ["l1", "l2", "l3", "l4", "l5"]
LOGIC_NAMES = {
    "battle": ["scripts+AI", "effects+tasks", "scene+camera", "pacing spin", "UI"],
    "field": ["scripts", "model update", "render setup", "pacing spin", "-"],
}


def num(v):
    try:
        return float(v)
    except (TypeError, ValueError):
        return None


def load(path):
    """Returns (meta dict, rows list of dict)."""
    meta, lines = {}, []
    with open(path, newline="", errors="replace") as f:
        for line in f:
            if line.startswith("#"):
                body = line[1:].strip()
                if "=" in body:
                    for part in body.split():
                        if "=" in part:
                            k, v = part.split("=", 1)
                            meta[k] = v
                    if body.startswith("build="):
                        meta["build"] = body[len("build="):]
                continue
            lines.append(line)
    rows = [r for r in csv.DictReader(lines) if r.get("kind") in ("second", "spike", "marker")]
    for r in rows:
        r["_f"] = {k: num(v) for k, v in r.items() if k not in ("kind", "ctx", "note", None)}
    return meta, rows


def pct_weighted(vals, weights, q):
    """Weighted percentile of per-second percentiles (an approximation across seconds)."""
    pairs = sorted((v, w) for v, w in zip(vals, weights) if v is not None and w)
    total = sum(w for _, w in pairs)
    if not total:
        return 0.0
    acc = 0.0
    for v, w in pairs:
        acc += w
        if acc >= total * q:
            return v
    return pairs[-1][0]


def contexts(rows, by_sub=False):
    """Aggregate second rows per context (class, or class:sub with by_sub)."""
    agg = defaultdict(lambda: {"frames": 0, "span": 0.0, "over": 0, "max": 0.0, "p50": [], "p95": [], "w": [],
                               "ph": defaultdict(float), "ovh": 0.0, "sd_kb": 0.0, "sd_ms": 0.0, "tex_n": 0.0,
                               "tex_kb": 0.0, "budget": 0.0, "secs": 0, "det": defaultdict(float), "det_frames": 0,
                               "lg": defaultdict(float), "lg_frames": 0, "steps": 0.0,
                               "sp": defaultdict(float), "sp_frames": 0})
    for r in rows:
        if r["kind"] != "second":
            continue
        f = r["_f"]
        key = r["ctx"] + (":%d" % f["sub"] if by_sub and f.get("sub") else "")
        a = agg[key]
        n = f["frames"] or 0
        a["frames"] += n
        a["span"] += f["span_ms"] or 0
        a["over"] += f["over"] or 0
        a["max"] = max(a["max"], f["max_ms"] or 0)
        a["p50"].append(f["p50_ms"])
        a["p95"].append(f["p95_ms"])
        a["w"].append(n)
        for p in PHASES:
            a["ph"][p] += (f[p + "_ms"] or 0) * n
        a["ovh"] += (f["ovh_us"] or 0) * n
        a["sd_kb"] += f["sd_kb"] or 0
        a["sd_ms"] += f["sd_ms"] or 0
        a["tex_n"] += f["tex_n"] or 0
        a["tex_kb"] += f["tex_kb"] or 0
        a["budget"] = f["budget_ms"] or a["budget"]
        a["secs"] += 1
        if f.get("d3d_ms") is not None:  # a PERF_DETAIL second row
            a["det_frames"] += n
            for p in DETAIL_PHASES:
                a["det"][p] += (f[p + "_ms"] or 0) * n
            for c in DETAIL_COUNTERS:
                a["det"][c] += f.get(c) or 0
        if f.get("vsync_ms") is not None:  # a build with the wait and render splits
            a["sp_frames"] += n
            for c in SPLIT_COLS:
                a["sp"][c] += (f.get(c) or 0) * n
        if f.get("l1_ms") is not None:  # a build with the logic split
            a["lg_frames"] += n
            for p in LOGIC_PHASES:
                a["lg"][p] += (f[p + "_ms"] or 0) * n
            a["steps"] += f.get("steps") or 0
    return agg


def summarize(a):
    n = a["frames"] or 1
    return {
        "frames": a["frames"],
        "fps": a["frames"] / (a["span"] / 1000.0) if a["span"] else 0.0,
        "p50": pct_weighted(a["p50"], a["w"], 0.5),
        "p95": pct_weighted(a["p95"], a["w"], 0.95),
        "max": a["max"],
        "over_pct": 100.0 * a["over"] / n,
        "budget": a["budget"],
        "ph": {p: a["ph"][p] / n for p in PHASES},
        "ovh_us": a["ovh"] / n,
        "det_frames": a["det_frames"],
        "det": {k: v / a["det_frames"] for k, v in a["det"].items()} if a["det_frames"] else {},
    }


def top_phases(ph, k=3):
    items = sorted(ph.items(), key=lambda kv: -kv[1])[:k]
    return " ".join("%s %.1f" % (p, v) for p, v in items if v >= 0.05)


def print_table(rows, by_sub):
    agg = contexts(rows, by_sub)
    print("%-14s %7s %6s %7s %7s %8s %6s %7s  %s" % ("context", "frames", "fps", "p50 ms", "p95 ms", "max ms", "budget",
                                                      "%over", "top phases (mean ms/frame)"))
    for key in sorted(agg, key=lambda k: -agg[k]["frames"]):
        s = summarize(agg[key])
        print("%-14s %7d %6.1f %7.1f %7.1f %8.1f %6.1f %6.1f%%  %s" % (key, s["frames"], s["fps"], s["p50"], s["p95"],
                                                                       s["max"], s["budget"], s["over_pct"],
                                                                       top_phases(s["ph"])))


def check_ovh(rows):
    """Rows whose logger overhead exceeds the frame they were measured in (it can't: ovh is time inside the frame)."""
    bad = []
    for r in rows:
        f = r["_f"]
        if r["kind"] != "second" or not f.get("frames") or not f.get("span_ms"):
            continue
        frame_ms = f["span_ms"] / f["frames"]
        if (f.get("ovh_us") or 0) / 1000.0 > frame_ms:
            bad.append("%s t=%ss: ovh %.2f ms exceeds the %.2f ms frame" % (r["ctx"], f.get("t_s"), f["ovh_us"] / 1000.0, frame_ms))
    return bad


def print_logic(rows, by_sub):
    """Per-context split of the logic (game) time into named sub-phases, for builds that carry l1..l5."""
    agg = contexts(rows, by_sub)
    keys = [k for k in sorted(agg, key=lambda k: -agg[k]["frames"]) if agg[k]["lg_frames"]]
    if not keys:
        return
    print("\nLogic split, PERF_DETAIL (mean ms per frame; logic = the named phases + rest; gte/d3d/driver are charged to themselves)")
    for key in keys:
        a = agg[key]
        n = a["lg_frames"]
        names = LOGIC_NAMES.get(key.split(":")[0], ["l1", "l2", "l3", "l4", "l5"])
        ph = a["ph"]["game"] / (a["frames"] or 1)
        lg = [a["lg"][p] / n for p in LOGIC_PHASES]
        cols = ["%s %.2f" % (nm, v) for nm, v in zip(names, lg) if nm != "-"]
        print("%-14s logic %6.2f = %s, rest %.2f; steps/frame %.2f" % (key, ph + sum(lg), ", ".join(cols), ph,
                                                                      a["steps"] / (a["frames"] or 1)))


def print_detail(rows, by_sub):
    """Per-context split of the frame for PERF_DETAIL sessions: logic vs gte vs d3d vs driver vs tex vs render vs wait."""
    agg = contexts(rows, by_sub)
    keys = [k for k in sorted(agg, key=lambda k: -agg[k]["frames"]) if agg[k]["det_frames"]]
    if not keys:
        return
    print("\nFrame split, PERF_DETAIL (mean ms per frame; the columns sum to the frame; logic = game minus the rest)")
    print("%-14s %7s %7s %6s %6s %6s %7s %6s %6s %6s %6s" % ("context", "frame", "logic", "gte", "d3d", "driver", "tex",
                                                          "render", "wait", "other", "ovh"))
    for key in keys:
        s = summarize(agg[key])
        ph, d = s["ph"], s["det"]
        frame = agg[key]["span"] / (agg[key]["frames"] or 1)
        rest = ph["input"] + ph["sound"] + ph["movie"] + ph["other"]
        lg = sum(agg[key]["lg"][p] for p in LOGIC_PHASES) / (agg[key]["lg_frames"] or 1) if agg[key]["lg_frames"] else 0.0
        # vsync+gpuwait and resolve+ui+frame_end are nested in wait and render: add them back for the totals
        sp = {c: agg[key]["sp"][c] / agg[key]["sp_frames"] for c in SPLIT_COLS} if agg[key]["sp_frames"] else {}
        render = ph["render"] + sum(sp.get(c, 0.0) for c in ("resolve_ms", "ui_ms", "frame_end_ms", "stereo_ms"))
        wait = ph["wait"] + sum(sp.get(c, 0.0) for c in ("vsync_ms", "gpuwait_ms"))
        print("%-14s %7.2f %7.2f %6.2f %6.2f %6.2f %7.2f %6.2f %6.2f %6.2f %6.2f" % (
            key, frame, ph["game"] + lg, d["gte"], d["d3d"], d["driver"], ph["tex"], render, wait, rest,
            s["ovh_us"] / 1000.0))
    print("\nPer frame counters, PERF_DETAIL")
    print("%-14s %8s %8s %9s %8s %7s %9s" % ("context", "draws", "verts", "tex_binds", "state_chg", "rt_sw", "tex_upl"))
    for key in keys:
        a = agg[key]
        n = a["det_frames"]
        d = summarize(a)["det"]
        print("%-14s %8.1f %8.0f %9.1f %8.1f %7.2f %9.2f" % (key, d["draws"], d["verts"], d["tex_binds"],
                                                            d["state_changes"], d["rt_switches"], a["tex_n"] / (a["frames"] or 1)))


# Stage 0 pacing (docs/performance-logging.md "Pacing and the double-pacer detector").
PACING_TOL_MS = 0.5       # |frame - target - render| below this is a "fit"
PACING_MIN_STEADY = 5     # fewer steady seconds than this and a context is never flagged
PACING_SKIP = ("movie",)  # paced by the movie clock, with a nominal budget: the equation does not apply
PACING_SPIKE_MS = 200.0   # a second holding a frame over this is not steady
VB_COLS = ["vb1", "vb2", "vb3", "vb4", "vb5", "vb6"]
SPLIT_COLS = ["vsync_ms", "gpuwait_ms", "resolve_ms", "ui_ms", "frame_end_ms", "stereo_ms"]


def median(v):
    v = sorted(v)
    n = len(v)
    return 0.0 if not n else (v[n // 2] if n % 2 else (v[n // 2 - 1] + v[n // 2]) / 2.0)


def pacing_seconds(rows):
    """Per context class, per second: merge the sub rows of one second, then keep the steady seconds.
    Returns {ctx: {"steady": [dict...], "total": seconds seen}}. A stretch is a run of consecutive seconds of the
    context; the first and last second of each stretch and any second with a frame over 200 ms are dropped."""
    by = defaultdict(dict)
    for r in rows:
        if r["kind"] != "second":
            continue
        f = r["_f"]
        n = f.get("frames") or 0
        t = f.get("t_s")
        if not n or t is None or not f.get("span_ms"):
            continue
        d = by[r["ctx"]].setdefault(int(t), {"t": int(t), "n": 0, "span": 0.0, "max": 0.0, "budget": 0.0, "ph": defaultdict(float),
                                              "ctr": defaultdict(float), "has": set()})
        d["n"] += n
        d["span"] += f["span_ms"]
        d["max"] = max(d["max"], f.get("max_ms") or 0)
        d["budget"] = f.get("budget_ms") or d["budget"]
        for c in ["render_ms", "wait_ms"] + SPLIT_COLS + ["gpu_ms"]:
            if f.get(c) is not None:
                d["has"].add(c)
                d["ph"][c] += f[c] * n
        for c in VB_COLS + ["steps"]:
            if f.get(c) is not None:
                d["has"].add(c)
                d["ctr"][c] += f[c]
    out = {}
    for ctx, secs in by.items():
        ts = sorted(secs)
        steady = []
        start = 0
        while start < len(ts):
            end = start
            while end + 1 < len(ts) and ts[end + 1] == ts[end] + 1:
                end += 1
            for t in ts[start + 1:end]:  # drop the first and last second of the stretch
                if secs[t]["max"] <= PACING_SPIKE_MS:
                    steady.append(secs[t])
            start = end + 1
        out[ctx] = {"steady": steady, "total": len(ts)}
    return out


def pacing_stats(steady):
    """Aggregate numbers for one context's steady seconds."""
    frames = sum(d["n"] for d in steady)
    if not frames:
        return None
    mean = lambda c: sum(d["ph"][c] for d in steady) / frames
    has = set().union(*(d["has"] for d in steady))
    render = mean("render_ms")
    split = {c: mean(c) for c in SPLIT_COLS if c in has}
    # resolve/ui/frame_end are nested in render, so the whole present is render plus them
    render_total = render + sum(split.get(c, 0.0) for c in ("resolve_ms", "ui_ms", "frame_end_ms", "stereo_ms"))
    res = []
    for d in steady:
        rt = (d["ph"]["render_ms"] + sum(d["ph"].get(c, 0.0) for c in ("resolve_ms", "ui_ms", "frame_end_ms", "stereo_ms"))) / d["n"]
        res.append((d["span"] / d["n"]) - d["budget"] - rt)
    fits = sum(1 for x in res if abs(x) < PACING_TOL_MS)
    vb = [sum(d["ctr"][c] for d in steady) for c in VB_COLS] if "vb1" in has else None
    return {
        "secs": len(steady), "frame": median([d["span"] / d["n"] for d in steady]),
        "target": steady[0]["budget"], "render": render_total, "split": split,
        "residual": median(res), "fits": fits, "vb": vb,
        "gpu": mean("gpu_ms") if "gpu_ms" in has else None,
        "steps": sum(d["ctr"]["steps"] for d in steady) / len(steady) if "steps" in has else None,
    }


def double_pacer(rows):
    """Contexts whose frame is the game's target plus the present: at least half of their steady seconds have
    |frame - target - render| < 0.5 ms. Returns (stats per context, flagged context names)."""
    stats, flagged = {}, []
    for ctx, v in sorted(pacing_seconds(rows).items()):
        st = pacing_stats(v["steady"])
        if not st:
            continue
        st["total"] = v["total"]
        stats[ctx] = st
        if ctx not in PACING_SKIP and st["secs"] >= PACING_MIN_STEADY and st["fits"] * 2 >= st["secs"]:
            flagged.append(ctx)
    return stats, flagged


def print_pacing(rows):
    stats, flagged = double_pacer(rows)
    if not stats:
        return flagged
    print("\nPacing (steady seconds: first and last second of each stretch and any second with a frame over %d ms dropped)" %
          PACING_SPIKE_MS)
    print("%-9s %6s %7s %7s %7s %9s %9s  %-28s %6s %6s  %s" % ("context", "secs", "frame", "target", "render", "residual",
                                                              "fit<0.5", "vblanks 1/2/3/4/5/6+ %", "gpu_ms", "steps/s", "flag"))
    for ctx, st in stats.items():
        vb = "-"
        if st["vb"] and sum(st["vb"]):
            tot = float(sum(st["vb"]))
            vb = "/".join("%d" % round(100 * x / tot) for x in st["vb"])
        print("%-9s %6d %7.2f %7.2f %7.2f %9.2f %4d/%-4d  %-28s %6s %6s  %s" % (
            ctx, st["secs"], st["frame"], st["target"], st["render"], st["residual"], st["fits"], st["secs"], vb,
            "-" if st["gpu"] is None else "%.2f" % st["gpu"], "-" if st["steps"] is None else "%.1f" % st["steps"],
            "DOUBLE PACER" if ctx in flagged else ""))
    for ctx, st in stats.items():
        sp = st["split"]
        if sp:
            print("  %s: render split %s; wait split %s" % (
                ctx, " ".join("%s %.2f" % (c[:-3], sp[c]) for c in ("resolve_ms", "ui_ms", "frame_end_ms", "stereo_ms") if c in sp),
                " ".join("%s %.2f" % (c[:-3], sp[c]) for c in ("vsync_ms", "gpuwait_ms") if c in sp)))
    for ctx in flagged:
        st = stats[ctx]
        print("DOUBLE PACER: %s frame %.2f ms = target %.2f + render %.2f (+%.2f) in %d of %d steady seconds: the game's frame "
              "limiter and the port's present both pace, so the present is paid on top of the target" % (
                  ctx, st["frame"], st["target"], st["render"], st["residual"], st["fits"], st["secs"]))
    return flagged


def print_spikes(rows, n=10):
    sp = sorted((r for r in rows if r["kind"] == "spike"), key=lambda r: -(r["_f"]["max_ms"] or 0))[:n]
    total = sum(1 for r in rows if r["kind"] == "spike")
    print("\nTop %d spikes (of %d), frame over 100 ms" % (len(sp), total))
    if not sp:
        print("  none")
    for r in sp:
        f = r["_f"]
        ph = " ".join("%s %.1f" % (p, f[p + "_ms"]) for p in PHASES if (f[p + "_ms"] or 0) >= 0.05)
        print("  t=%5ds %-9s sub=%-5d %8.1f ms  %s" % (f["t_s"], r["ctx"], f["sub"] or 0, f["max_ms"], ph))


def print_markers(rows):
    mk = [r for r in rows if r["kind"] == "marker"]
    sec = [r for r in rows if r["kind"] == "second"]
    print("\nMarkers (%d)" % len(mk))
    for r in mk:
        t = r["_f"]["t_s"]
        near = [s for s in sec if abs(s["_f"]["t_s"] - t) <= 2]
        spikes = [s for s in rows if s["kind"] == "spike" and abs(s["_f"]["t_s"] - t) <= 2]
        worst = max((s["_f"]["p95_ms"] or 0 for s in near), default=0)
        fps = [s["_f"]["frames"] / (s["_f"]["span_ms"] / 1000.0) for s in near if s["_f"]["span_ms"]]
        print("  t=%5ds %-9s sub=%-5d %s  | +-2s: fps %s, worst p95 %.1f ms, %d spike(s)" % (
            t, r["ctx"], r["_f"]["sub"] or 0, r.get("note", ""),
            "%.1f-%.1f" % (min(fps), max(fps)) if fps else "n/a", worst, len(spikes)))


def print_memory(rows, meta):
    sec = [r for r in rows if r["kind"] == "second"]
    if not sec:
        return
    heap = max(r["_f"]["heap_kb"] or 0 for r in sec)
    tex = max(r["_f"]["tex_mem_kb"] or 0 for r in sec)
    lin = min(r["_f"]["linear_free_kb"] if r["_f"]["linear_free_kb"] is not None else 1e12 for r in sec)
    ovh_n = sum(r["_f"]["frames"] for r in sec)
    ovh = sum((r["_f"]["ovh_us"] or 0) * r["_f"]["frames"] for r in sec) / ovh_n if ovh_n else 0
    print("\nMemory high-water marks: heap in use %d KB, texture memory %d KB, linear free low point %d KB" % (heap, tex, lin))
    print("Logging overhead: %.1f us per frame (%.3f ms)" % (ovh, ovh / 1000.0))


def compare(pa, pb, by_sub):
    ma, ra = load(pa)
    mb, rb = load(pb)
    print("A: %s (%s, %s)\nB: %s (%s, %s)" % (pa, ma.get("console", "?"), ma.get("build", "?"), pb,
                                                 mb.get("console", "?"), mb.get("build", "?")))
    aa, ab = contexts(ra, by_sub), contexts(rb, by_sub)
    print("\n%-14s %14s %14s %14s %14s %14s" % ("context", "fps A->B", "p50 ms", "p95 ms", "max ms", "%over"))
    for key in sorted(set(aa) | set(ab)):
        if key not in aa or key not in ab:
            print("%-14s only in %s" % (key, "A" if key in aa else "B"))
            continue
        x, y = summarize(aa[key]), summarize(ab[key])
        print("%-14s %6.1f->%-6.1f %6.1f->%-6.1f %6.1f->%-6.1f %6.1f->%-6.1f %5.1f->%-5.1f" % (
            key, x["fps"], y["fps"], x["p50"], y["p50"], x["p95"], y["p95"], x["max"], y["max"], x["over_pct"],
            y["over_pct"]))
        d = {p: y["ph"][p] - x["ph"][p] for p in PHASES}
        moved = sorted(d.items(), key=lambda kv: -abs(kv[1]))[:3]
        print("%-14s   phase change (ms/frame): %s" % ("", " ".join("%s %+.2f" % (p, v) for p, v in moved if abs(v) >= 0.05)))
    print("\nspikes A %d, B %d; markers A %d, B %d" % (
        sum(r["kind"] == "spike" for r in ra), sum(r["kind"] == "spike" for r in rb),
        sum(r["kind"] == "marker" for r in ra), sum(r["kind"] == "marker" for r in rb)))


def render_png(rows, path):
    try:
        from PIL import Image, ImageDraw
    except ImportError:
        print("--png needs Pillow (pip install pillow)", file=sys.stderr)
        return
    sec = [r for r in rows if r["kind"] == "second"]
    if not sec:
        return
    ts = sorted({r["_f"]["t_s"] for r in sec})
    t0, t1 = ts[0], ts[-1]
    W, H, L, B = 1000, 360, 50, 30
    img = Image.new("RGB", (W, H * 2), "white")
    d = ImageDraw.Draw(img)
    colors = {}
    pal = [(31, 119, 180), (255, 127, 14), (44, 160, 44), (214, 39, 40), (148, 103, 189), (140, 86, 75), (227, 119, 194)]

    def x(t):
        return L + (t - t0) / max(1, t1 - t0) * (W - L - 10)

    # chart 1: p95 frame time per second, coloured by context, with the budget line
    top = max(max(r["_f"]["p95_ms"] or 0 for r in sec), 40)
    y1 = lambda v: H - B - v / top * (H - B - 20)
    d.text((L, 4), "p95 frame time per second (ms); dots = spikes, ticks = markers", fill="black")
    d.line([(L, H - B), (W - 10, H - B)], fill="black")
    d.line([(L, 20), (L, H - B)], fill="black")
    for v in (16.7, 33.3, 66.7):
        d.line([(L, y1(v)), (W - 10, y1(v))], fill=(220, 220, 220))
        d.text((2, y1(v) - 5), "%.1f" % v, fill="gray")
    for r in sec:
        c = colors.setdefault(r["ctx"], pal[len(colors) % len(pal)])
        px, py = x(r["_f"]["t_s"]), y1(r["_f"]["p95_ms"] or 0)
        d.ellipse([px - 2, py - 2, px + 2, py + 2], fill=c)
    for r in rows:
        if r["kind"] == "spike":
            px = x(r["_f"]["t_s"])
            d.ellipse([px - 3, 22, px + 3, 28], outline="red")
        elif r["kind"] == "marker":
            px = x(r["_f"]["t_s"])
            d.line([(px, 20), (px, H - B)], fill="black")
    for i, (k, c) in enumerate(colors.items()):
        d.rectangle([W - 120, 10 + i * 14, W - 110, 20 + i * 14], fill=c)
        d.text((W - 105, 9 + i * 14), k, fill="black")
    # chart 2: stacked phase means per second
    off = H
    top2 = max(sum((r["_f"][p + "_ms"] or 0) for p in PHASES) for r in sec)
    top2 = max(top2, 20)
    y2 = lambda v: off + H - B - v / top2 * (H - B - 20)
    d.text((L, off + 4), "mean ms per frame by phase (stacked), all contexts", fill="black")
    d.line([(L, off + H - B), (W - 10, off + H - B)], fill="black")
    pcol = dict(zip(PHASES, pal + [(127, 127, 127)]))
    for r in sec:
        px, base = x(r["_f"]["t_s"]), 0.0
        for p in PHASES:
            v = r["_f"][p + "_ms"] or 0
            d.line([(px, y2(base)), (px, y2(base + v))], fill=pcol[p], width=3)
            base += v
    for i, p in enumerate(PHASES):
        d.rectangle([W - 120, off + 10 + i * 14, W - 110, off + 20 + i * 14], fill=pcol[p])
        d.text((W - 105, off + 9 + i * 14), p, fill="black")
    img.save(path)
    print("wrote", path)


def pace_segments(rows):
    """[(mode, rows)] split at the marker rows with note pace=vblank|pace=game (gfx_c3d.cpp, on each applied mode
    change); one (None, rows) for a session without them. The segment before the first is the other mode."""
    marks = [r for r in rows if r["kind"] == "marker" and (r.get("note") or "").startswith("pace=")]
    if not marks:
        return [(None, rows)]
    segs, mode, cur = [], "game" if marks[0]["note"] == "pace=vblank" else "vblank", []
    for r in rows:
        if r in marks:
            segs.append((mode, cur))
            mode, cur = r["note"][5:], []
        else:
            cur.append(r)
    segs.append((mode, cur))
    return [(m, c) for m, c in segs if any(r["kind"] == "second" for r in c)]


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("sessions", nargs="*", help="session-*.csv files")
    ap.add_argument("--compare", nargs=2, metavar=("A", "B"), help="diff two sessions")
    ap.add_argument("--by-sub", action="store_true", help="split field/battle contexts by field id / formation")
    ap.add_argument("--check", action="store_true",
                    help="exit 2 if a row's logger overhead exceeds its frame time or a context is double-paced")
    ap.add_argument("--png", metavar="FILE", help="render charts (Pillow)")
    a = ap.parse_args()
    if a.compare:
        compare(a.compare[0], a.compare[1], a.by_sub)
        return
    if not a.sessions:
        ap.error("give session CSV files or --compare A B")
    rows = []
    for p in a.sessions:
        meta, r = load(p)
        print("%s: console=%s clock=%s build=%s  (%d second rows, %d spikes, %d markers)" % (
            p, meta.get("console", "?"), meta.get("clock", "?"), meta.get("build", "?"),
            sum(x["kind"] == "second" for x in r), sum(x["kind"] == "spike" for x in r),
            sum(x["kind"] == "marker" for x in r)))
        rows += r
    flagged = []
    for mode, seg in pace_segments(rows):
        print()
        if mode:
            ts = [r["_f"]["t_s"] for r in seg if r["kind"] == "second"]
            print("=== pace=%s: t=%d..%d s ===" % (mode, min(ts), max(ts)))
        print_table(seg, a.by_sub)
        print_detail(seg, a.by_sub)
        print_logic(seg, a.by_sub)
        f = print_pacing(seg)
        if mode == "game" and f:
            print("(pace=game: the double pacer is that mode's design, not a --check failure)")
        else:
            flagged += f
    print_spikes(rows)
    print_markers(rows)
    print_memory(rows, {})
    bad = check_ovh(rows)
    for b in bad:
        print("WARNING: " + b)
    if a.png:
        render_png(rows, a.png)
    if (bad or flagged) and a.check:
        sys.exit(2)


if __name__ == "__main__":
    main()
