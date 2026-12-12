#!/usr/bin/env python3
"""Checks that fields and battles run at the game's own frame-rate targets (30 and 15 fps).

    pacing_check.py <run dir or perf CSV>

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
check is its gate, on a run with pace=vblank (pace=game, the default, fails it by design).
"""
import csv, glob, os, sys

TARGETS = {"field": 30.0, "battle": 15.0}
SHARE = 0.97


def load(path):
    if os.path.isdir(path):
        found = sorted(glob.glob(os.path.join(path, "perf", "*.csv")))
        if not found:
            return None
        path = found[-1]
    with open(path, newline="") as fh:
        lines = [l for l in fh if not l.startswith("#")]
    return [r for r in csv.DictReader(lines) if r.get("kind") == "second"]


def steady(rows):
    """Per context: the frame rates of its steady seconds."""
    out, stretch = {}, []

    def flush():
        for r in stretch[1:-1]:
            try:
                frames, span, mx = float(r["frames"]), float(r["span_ms"]), float(r["max_ms"] or 0)
            except (KeyError, ValueError):
                continue
            if frames <= 0 or span <= 0 or mx > 250:
                continue
            out.setdefault(r["ctx"], []).append(frames * 1000.0 / span)

    for r in rows:
        if stretch and r["ctx"] != stretch[-1]["ctx"]:
            flush()
            stretch = []
        stretch.append(r)
    flush()
    return out


def main(argv):
    if len(argv) != 2:
        print(__doc__)
        return 2
    rows = load(argv[1])
    if not rows:
        print("pacing_check: no perf session in %s" % argv[1])
        return 2
    fails = 0
    for r in rows:
        try:
            frames, span = float(r["frames"]), float(r["span_ms"])
        except (KeyError, ValueError):
            continue
        if frames >= 10 and span > 0 and frames * 1000.0 / span > 65.0:
            fails += 1
            print("  t=%s %-8s %d frames in %.0f ms (%.0f fps): FAIL (faster than the screen: a loop with no limiter)"
                  % (r.get("t_s"), r["ctx"], frames, span, frames * 1000.0 / span))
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
            ok = fps >= SHARE * target
            fails += not ok
            print("  %-8s %5.2f fps (median of %d s), target %g: %s" % (ctx, fps, n, target, "ok" if ok else "FAIL (below %d%%)" % (SHARE * 100)))
    print("pacing_check: %s" % ("PASS" if not fails else "FAIL"))
    return 1 if fails else 0


if __name__ == "__main__":
    sys.exit(main(sys.argv))
