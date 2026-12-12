#!/usr/bin/env python3
"""Checks that fields and battles run at the game's own frame-rate targets (30 and 15 fps).

    pacing_check.py [--steps] <run dir or perf CSV>

Reads the per-second rows of a perf session (port/3ds/perf_log.c). For each stretch of seconds in one context it
drops the first and last second (transitions) and any second with a frame over 250 ms (loads), then takes the
median of the per-second frame rates: a context also covers short stretches at other rates (the 60 fps victory
screens count as battle), which would pull a plain average up. A context fails below 97% of its target, and any
context fails above 61 fps. Separately, ANY second with at least 10 frames above 65 fps fails, whatever its context
and even at a stretch edge: faster than the 60 Hz screen means a loop with no limiter of its own. (The battle swirl
was such a loop: about 2 s inside a field stretch, 82 frames in 0.19 s, which the median never saw.) Contexts with fewer than 3 steady seconds are reported, not
checked. Exit 0 pass, 1 fail, 2 no session found.

Why: every FF7 module paces itself with a limiter measured from the start of its frame, and the port's present ran
after that window, so with the port's own vblank wait on top (two pacers) 15 fps battles ran at about 14 and 30 fps
fields at about 27 on hardware. pace=vblank (port/3ds/gfx_c3d.cpp) makes the vblank grid the only pacer; this
check is its gate, on a run with pace=vblank (pace=game, the default, fails it by design). A session that flips the
mode writes marker rows with note "pace=vblank"/"pace=game"; it is split there and only the vblank segments are
checked against the targets (the 65 fps rule applies everywhere).

--steps (PERF_DETAIL sessions, which carry the steps column): in each vblank segment, the logic steps per second over
the steady field and battle seconds must be within 0.1% of 59.83/N (N = round(budget / vblank)): game time tracks
display time, with a catch-up step only for N vblanks actually lost (the PACE_INJECT test build's gate).
"""
import csv, glob, os, sys

TARGETS = {"field": 30.0, "battle": 15.0}
SHARE = 0.97
VB_HZ = 59.83
STEPS_TOL = 0.001
STEPS_MIN_SECS = 20


def load(path):
    if os.path.isdir(path):
        found = sorted(glob.glob(os.path.join(path, "perf", "*.csv")))
        if not found:
            return None
        path = found[-1]
    with open(path, newline="") as fh:
        lines = [l for l in fh if not l.startswith("#")]
    return [r for r in csv.DictReader(lines) if r.get("kind") in ("second", "marker")]


def segments(rows):
    """[(mode, second rows)], split at the pace marker rows; mode is None for a session without them."""
    marks = [r for r in rows if r["kind"] == "marker" and (r.get("note") or "").startswith("pace=")]
    if not marks:
        return [(None, [r for r in rows if r["kind"] == "second"])]
    segs, mode, cur = [], "game" if marks[0]["note"] == "pace=vblank" else "vblank", []
    for r in rows:
        if r["kind"] == "second":
            cur.append(r)
        elif (r.get("note") or "").startswith("pace="):
            segs.append((mode, cur))
            mode, cur = r["note"][5:], []
    segs.append((mode, cur))
    return [(m, c) for m, c in segs if c]


def steady_rows(rows, min_secs=0):
    """Per context: its steady second rows (from stretches with at least min_secs of them)."""
    out, stretch = {}, []

    def flush():
        keep = []
        for r in stretch[1:-1]:
            try:
                frames, span, mx = float(r["frames"]), float(r["span_ms"]), float(r["max_ms"] or 0)
            except (KeyError, ValueError):
                continue
            if frames <= 0 or span <= 0 or mx > 250:
                continue
            keep.append(r)
        if keep and len(keep) >= min_secs:
            out.setdefault(keep[0]["ctx"], []).extend(keep)

    for r in rows:
        if stretch and r["ctx"] != stretch[-1]["ctx"]:
            flush()
            stretch = []
        stretch.append(r)
    flush()
    return out


def steady(rows):
    """Per context: the frame rates of its steady seconds."""
    return {c: [float(r["frames"]) * 1000.0 / float(r["span_ms"]) for r in rs] for c, rs in steady_rows(rows).items()}


def check_steps(rows):
    """Steps/s of the steady field and battle seconds against 59.83/N, over stretches of at least STEPS_MIN_SECS
    steady seconds: a stretch edge can cut between lost vblanks and the catch-up step that repays them, about one
    step per edge, 0.2% of a 15 s stretch. Returns the number of failures."""
    fails = 0
    for ctx, rs in sorted(steady_rows(rows, STEPS_MIN_SECS).items()):
        if ctx not in TARGETS:
            continue
        try:
            rs = [r for r in rs if float(r["steps"]) >= 0.5 * float(r["frames"])]  # battle: drop the 60 fps results screens
            budget = sorted(float(r["budget_ms"]) for r in rs)[len(rs) // 2] if rs else 0
        except (KeyError, ValueError, TypeError):
            print("  %-8s steps: no steps column (not a PERF_DETAIL session)" % ctx)
            return 1
        if len(rs) < STEPS_MIN_SECS:
            print("  %-8s steps: %d steady seconds, too few to check" % (ctx, len(rs)))
            continue
        n = max(1, round(budget * VB_HZ / 1000.0))
        rate = sum(float(r["steps"]) for r in rs) * 1000.0 / sum(float(r["span_ms"]) for r in rs)
        want = VB_HZ / n
        ok = abs(rate / want - 1) <= STEPS_TOL
        fails += not ok
        print("  %-8s steps %.3f/s over %d s, 59.83/%d = %.3f (%+.2f%%): %s" % (
            ctx, rate, len(rs), n, want, 100 * (rate / want - 1), "ok" if ok else "FAIL (more than 0.1% off)"))
    return fails


def main(argv):
    steps = "--steps" in argv
    argv = [a for a in argv if a != "--steps"]
    if len(argv) != 2:
        print(__doc__)
        return 2
    rows = load(argv[1])
    if not rows or not any(r["kind"] == "second" for r in rows):
        print("pacing_check: no perf session in %s" % argv[1])
        return 2
    fails = 0
    for r in rows:
        if r["kind"] != "second":
            continue
        try:
            frames, span = float(r["frames"]), float(r["span_ms"])
        except (KeyError, ValueError):
            continue
        if frames >= 10 and span > 0 and frames * 1000.0 / span > 65.0:
            fails += 1
            print("  t=%s %-8s %d frames in %.0f ms (%.0f fps): FAIL (faster than the screen: a loop with no limiter)"
                  % (r.get("t_s"), r["ctx"], frames, span, frames * 1000.0 / span))
    for mode, seg in segments(rows):
        fails += check_segment(mode, seg, steps)
    print("pacing_check: %s" % ("PASS" if not fails else "FAIL"))
    return 1 if fails else 0


def check_segment(mode, rows, steps):
    fails = 0
    if mode:
        print("pace=%s segment (t=%s..%s s)%s:" % (mode, rows[0].get("t_s"), rows[-1].get("t_s"),
                                                  ", not checked against the targets (fails by design)" if mode == "game" else ""))
    for ctx, rates in sorted(steady(rows).items()):
        rates.sort()
        n = len(rates)
        fps = rates[n // 2] if n % 2 else (rates[n // 2 - 1] + rates[n // 2]) / 2
        target = TARGETS.get(ctx)
        if fps > 61.0 and n >= 3:
            fails += 1
            print("  %-8s %5.2f fps (median of %d s): FAIL (faster than the screen: a loop with no limiter)" % (ctx, fps, n))
        elif target is None:
            print("  %-8s %5.2f fps (median of %d s; no target)" % (ctx, fps, n))
        elif n < 3:
            print("  %-8s %5.2f fps over %d s (target %g; too few steady seconds to check)" % (ctx, fps, n, target))
        else:
            ok = fps >= SHARE * target or mode == "game"
            fails += not ok
            print("  %-8s %5.2f fps (median of %d s), target %g: %s" % (
                ctx, fps, n, target, "-" if mode == "game" else "ok" if ok else "FAIL (below %d%%)" % (SHARE * 100)))
    if steps and mode != "game":
        fails += check_steps(rows)
    return fails


if __name__ == "__main__":
    sys.exit(main(sys.argv))
