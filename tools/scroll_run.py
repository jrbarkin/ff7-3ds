#!/usr/bin/env python3
"""Run an Azahar scenario that captures the top screen at a fixed rate while buttons are held.

    tools/scroll_run.py ff7-3ds.3dsx OUTDIR [--scenario tools/scenarios/scroll_md1stin.json]

Every step of tools/azahar_run.py works here, plus one more:

    {"hold_capture": ["B", "RIGHT"], "seconds": 2.5, "every": 0.08, "tag": "right", "after": 3}

holds the buttons for `seconds` and grabs the top screen (400x240) every `every` seconds while they are
held, then `after` more frames once they are released, into OUTDIR/frames/<tag>-NNN.png. The grab reads
only the top-screen rectangle through Pillow's XCB grabber (a few ms), not the whole-screen ImageMagick
screenshot azahar_run uses, so 100 ms or faster is reachable. OUTDIR/frames/frames.json lists every frame
with its tag, time and `ref`: the last {"screenshot": NAME} taken before it (the stable reference frame
top-NAME.png that tools/scroll_check.py takes the field background's bounds from).
"""
import argparse
import json
import sys
import time
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import azahar_run  # noqa: E402
from azahar_run import AzaharRun, REPO, run_scenario  # noqa: E402
from PIL import ImageGrab  # noqa: E402


def grab_top(run):
    if run.rects is None:
        run.screenshot("layout")  # the first whole-screen shot finds the screen rectangles
    return ImageGrab.grab(bbox=run.rects[0], xdisplay=run.display).convert("RGB")


def hold_capture(run, step, frames_dir, index, ref):
    names = run._names(step["hold_capture"])
    seconds = float(step.get("seconds", 2.0))
    every = float(step.get("every", 0.1))
    tag = step.get("tag", "hold")
    out = []

    def shot(name, t, held):
        grab_top(run).save(frames_dir / name)
        out.append({"file": name, "tag": tag, "step": index, "t": round(t, 3), "held": held, "ref": ref})

    grab_top(run)  # the rectangles are known before the buttons go down
    run.input.keys_down(names)
    t0 = time.monotonic()
    try:
        n = 0
        while time.monotonic() - t0 < seconds:
            shot("%s-%03d.png" % (tag, n), time.monotonic() - t0, True)
            n += 1
            delay = t0 + n * every - time.monotonic()
            if delay > 0:
                time.sleep(delay)
    finally:
        run.input.keys_up(names)
    for k in range(int(step.get("after", 3))):  # the scroll settles after the release
        time.sleep(every)
        shot("%s-after-%d.png" % (tag, k), time.monotonic() - t0, False)
    return out


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("threedsx")
    ap.add_argument("outdir")
    ap.add_argument("--scenario", default=str(REPO / "tools/scenarios/scroll_md1stin.json"))
    ap.add_argument("--elf", default="build/target/ff7-3ds.elf", help="ELF for state steps, relative to the repo")
    a = ap.parse_args(argv)
    out = Path(a.outdir)
    frames_dir = out / "frames"
    frames_dir.mkdir(parents=True, exist_ok=True)
    data = json.loads(Path(a.scenario).read_text())
    steps = data["steps"] if isinstance(data, dict) else data
    uses_state = any(k in st for st in steps for k in ("read_state", "wait_state"))
    port = azahar_run.free_port() if uses_state else None
    report = {"threedsx": str(a.threedsx), "scenario": a.scenario, "steps": [], "ok": True}
    frames = []
    ref = None
    with AzaharRun(a.threedsx, out, gdb_port=port) as run:
        run.elf = REPO / a.elf
        for i, st in enumerate(steps):
            if "hold_capture" in st:
                rec = {"index": i, "step": st, "t_start": round(run.elapsed(), 2), "ok": True}
                t = time.monotonic()
                try:
                    if not run.alive():
                        raise RuntimeError("Azahar is no longer running")
                    got = hold_capture(run, st, frames_dir, i, ref)
                    frames += got
                    rec["frames"] = len(got)
                except Exception as e:  # recorded; the scenario stops at the first failure
                    rec.update(ok=False, error="%s: %s" % (type(e).__name__, e))
                rec["duration"] = round(time.monotonic() - t, 2)
                report["steps"].append(rec)
            else:
                sub = {"steps": []}
                run_scenario(run, [st], sub)
                rec = sub["steps"][-1]
                rec["index"] = i
                report["steps"].append(rec)
                if rec["ok"] and "screenshot" in st:
                    ref = "top-%s.png" % st["screenshot"]
            if not rec["ok"]:
                report["ok"] = False
                break
        report["azahar_alive_at_end"] = run.alive()
        report["seconds"] = round(run.elapsed(), 1)
    (frames_dir / "frames.json").write_text(json.dumps(frames, indent=1))
    (out / "report.json").write_text(json.dumps(report, indent=2))
    print(json.dumps({k: v for k, v in report.items() if k != "steps"}, indent=2))
    print("frames: %d in %s" % (len(frames), frames_dir))
    return 0 if report["ok"] else 1


if __name__ == "__main__":
    sys.exit(main())
