#!/usr/bin/env python3
"""Drive the 3DS port (Azahar) and the PC Steam Edition from ONE scenario, capture aligned frames,
read PC state, and compare the frames.

    tools/paired_run.py ff7-3ds.3dsx OUTDIR --scenario tools/scenarios/pc_title_newgame.json
    tools/paired_run.py --no-3ds OUTDIR --scenario S.json          # PC side only
    tools/paired_run.py ff7-3ds.3dsx OUTDIR --scenario S.json --no-pc
    tools/paired_run.py ... --pc-display :3                        # use an already running instance
    tools/paired_run.py ... --pc-live                              # the owner's window on DISPLAY (focuses it)

Scenario = the azahar_run format ({"steps": [...]}, steps run in order, the first failure stops that
side) plus:
    {"press": "A", "seconds": 0.25}     shared button names (A B X Y L R ZL ZR START SELECT UP DOWN LEFT RIGHT);
                                        the PC side maps them to its keys (tools/pc_input.py)
    {"wait": 2.5}                       both sides
    {"wait_log": "regex", "timeout": 30}                 3DS only: pattern in ff7.log
    {"wait_state": {"mode": "FIELD", "field": "md1stin"}, "timeout": 60}
                                        PC only: poll the game state (tools/pc_state.py matches())
    {"screenshot": "name"}              3DS: top-name.png/bottom-name.png.  PC: pc-name.png (the 640x480
                                        client area) and state-name.json.  Same name = compared pair.
    {"sync": "label", "timeout": 300}   barrier: neither side continues until both reached it
    {"tap": [x, y]}                     3DS only (touch)
    any step may carry "only": "3ds" | "pc" to run on one side.
Outputs under OUTDIR: 3ds/ (the azahar_run outputs), pc/ (frames, state, instance logs),
compare/NAME.png (PC | port | 4x difference) and report.json with PSNR / SSIM-lite per pair and
per grid region (tools/frame_compare.py; it measures, it does not gate).
Python 3 stdlib plus Pillow.
"""
import argparse
import json
import os
import sys
import threading
import time
import traceback
from pathlib import Path

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import azahar_run  # noqa: E402
import frame_compare  # noqa: E402
import pc_state  # noqa: E402
from pc_input import Pc  # noqa: E402
from pc_instance import PcInstance  # noqa: E402
from pc_window import Display  # noqa: E402

REPO = Path(__file__).resolve().parent.parent
OPS = ("wait", "wait_log", "wait_state", "press", "tap", "screenshot", "sync", "state")


SIDE_ONLY = {"wait_log": "3ds", "tap": "3ds", "wait_state": "pc", "state": "pc"}  # skipped on the other side


class SideFailed(Exception):
    pass


def step_op(step):
    ops = [k for k in OPS if k in step]
    if len(ops) != 1:
        raise ValueError("step needs exactly one of %s: %r" % (OPS, step))
    return ops[0]


def load_scenario(path):
    data = json.loads(Path(path).read_text())
    steps = data["steps"] if isinstance(data, dict) else data
    for s in steps:
        step_op(s)
    return steps


class PcSide:
    """Executes the PC half of a step. Owns the capture, input and state handles."""

    def __init__(self, display, out, live=False, pid=None):
        self.display, self.out, self.live, self.pid = display, Path(out), live, pid
        self.out.mkdir(parents=True, exist_ok=True)
        self.view = Display(display)
        self.pc = None
        self.state = None

    def close(self):
        for h in (self.pc, self.state):
            if h:
                h.close()
        self.view.__exit__(None, None, None)

    def input(self):
        if self.pc is None:
            self.pc = Pc(self.display, live=self.live)
            if self.live:
                self.pc.focus()
        return self.pc

    def get_state(self):
        """PcState once the guest game exists (it is loaded by the first key press), else None."""
        if self.state is None:
            try:
                pid = self.pid or pc_state.pick_pid(display=self.display)
                self.state = pc_state.PcState(pid)
            except (RuntimeError, OSError):
                return None
        try:
            return self.state.snapshot()
        except OSError:
            self.state = None
            return None

    def step(self, step, op, t0):
        if op == "wait":
            time.sleep(float(step["wait"]))
        elif op == "press":
            self.input().press(step["press"], float(step.get("seconds", 0.25)))
        elif op == "wait_state":
            cond, end = step["wait_state"], time.monotonic() + float(step.get("timeout", 60))
            while True:
                s = self.get_state()
                if s and pc_state.matches(s, cond):
                    return {"state": s}
                if time.monotonic() > end:
                    raise TimeoutError("PC state never matched %r (last: %s)" % (
                        cond, json.dumps({k: s[k] for k in ("game_mode_name", "field_id", "field_name")}) if s else None))
                time.sleep(0.25)
        elif op == "screenshot":
            name = step["screenshot"]
            win = self.view.find_game()
            if not win:
                raise RuntimeError("no PC game window")
            img = self.view.capture_client(win)
            path = self.out / ("pc-%s.png" % name)
            img.save(path)
            rec = {"files": [path.name]}
            s = self.get_state()
            if s:
                (self.out / ("state-%s.json" % name)).write_text(json.dumps(s, indent=1))
                rec["state"] = {k: s[k] for k in ("game_mode_name", "field_id", "field_name", "gil")}
                rec["files"].append("state-%s.json" % name)
            return rec
        elif op == "state":
            s = self.get_state()
            if not s:
                raise RuntimeError("guest game not loaded yet")
            (self.out / ("state-%s.json" % step["state"])).write_text(json.dumps(s, indent=1))
            return {"state": s}
        else:
            raise ValueError("step %r is not supported on the PC side" % op)
        return {}


def run_side(name, steps, runner, barrier, report, t0):
    """Run `steps` for one side; `runner(step, op)` executes a non-sync step."""
    ok = True
    for i, step in enumerate(steps):
        op = step_op(step)
        if step.get("only") not in (None, name) or op in SIDE_ONLY and SIDE_ONLY[op] != name:
            continue
        rec = {"index": i, "step": step, "t_start": round(time.monotonic() - t0, 2), "ok": True}
        t = time.monotonic()
        try:
            if op == "sync":
                if barrier is not None:
                    barrier.wait(float(step.get("timeout", 300)))
            else:
                extra = runner(step, op)
                if extra:
                    rec.update(extra)
        except threading.BrokenBarrierError:
            rec.update(ok=False, error="the other side failed before this sync")
            ok = False
        except Exception as e:
            rec.update(ok=False, error="%s: %s" % (type(e).__name__, e))
            ok = False
            if barrier is not None:
                barrier.abort()
        rec["duration"] = round(time.monotonic() - t, 2)
        report.append(rec)
        if not rec["ok"]:
            break
    return ok


def compare_frames(out, names):
    """frame_compare for every screenshot name captured on both sides."""
    results = {}
    (out / "compare").mkdir(exist_ok=True)
    for n in names:
        port = out / "3ds" / ("top-%s.png" % n)
        pc = out / "pc" / ("pc-%s.png" % n)
        if not (port.exists() and pc.exists()):
            continue
        r = frame_compare.compare(frame_compare.load_port(port), frame_compare.load_ref(pc))
        frame_compare.side_by_side(frame_compare.load_ref(pc), frame_compare.load_port(port), out / "compare" / (n + ".png"))
        r["side_by_side"] = "compare/%s.png" % n
        results[n] = r
    return results


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("threedsx", nargs="?", help="ff7-3ds.3dsx (omit with --no-3ds)")
    ap.add_argument("outdir")
    ap.add_argument("--scenario", required=True)
    ap.add_argument("--no-3ds", action="store_true")
    ap.add_argument("--no-pc", action="store_true")
    ap.add_argument("--pc-display", help="use the FF7 window already running on this DISPLAY")
    ap.add_argument("--pc-live", action="store_true", help="the owner's desktop window on $DISPLAY (focus it, check before keys)")
    ap.add_argument("--pc-keep", action="store_true", help="keep the isolated instance's prefix copy")
    a = ap.parse_args(argv)
    if not a.no_3ds and not a.threedsx:
        ap.error("give the .3dsx or --no-3ds")
    out = Path(a.outdir)
    out.mkdir(parents=True, exist_ok=True)
    steps = load_scenario(a.scenario)
    report = {"scenario": a.scenario, "3ds": [], "pc": [], "ok": True}
    sides = [s for s, off in (("3ds", a.no_3ds), ("pc", a.no_pc)) if not off]
    barrier = threading.Barrier(len(sides)) if len(sides) > 1 else None
    results = {}
    t0 = time.monotonic()

    def go_3ds():
        try:
            with azahar_run.AzaharRun(a.threedsx, out / "3ds") as run:
                def runner(step, op):
                    rep = {"steps": []}
                    if not azahar_run.run_scenario(run, [step], rep):
                        raise SideFailed(rep["steps"][-1].get("error", "failed"))
                    r = rep["steps"][0]
                    return {k: r[k] for k in ("match", "files") if k in r}
                results["3ds"] = run_side("3ds", steps, runner, barrier, report["3ds"], t0)
        except Exception:
            traceback.print_exc()
            results["3ds"] = False
            if barrier:
                barrier.abort()

    def go_pc():
        inst = None
        side = None
        try:
            if a.pc_live:
                display = os.environ.get("DISPLAY", ":0")
            elif a.pc_display:
                display = a.pc_display
            else:
                inst = PcInstance(out / "pc", keep=a.pc_keep)
                inst.start()
                display = inst.display
                report["pc_instance"] = {"name": inst.name, "display": display, "pid": inst.pid}
            side = PcSide(display, out / "pc", live=a.pc_live, pid=inst.pid if inst else None)
            results["pc"] = run_side("pc", steps, lambda s, op: side.step(s, op, t0), barrier, report["pc"], t0)
        except Exception:
            traceback.print_exc()
            results["pc"] = False
            if barrier:
                barrier.abort()
        finally:
            if side:
                side.close()
            if inst:
                inst.stop()

    threads = [threading.Thread(target=f) for s, f in (("3ds", go_3ds), ("pc", go_pc)) if s in sides]
    for t in threads:
        t.start()
    for t in threads:
        t.join()
    names = [s["screenshot"] for s in steps if "screenshot" in s]
    report["compare"] = compare_frames(out, names) if len(sides) == 2 else {}
    report["ok"] = all(results.get(s) for s in sides)
    report["seconds"] = round(time.monotonic() - t0, 1)
    (out / "report.json").write_text(json.dumps(report, indent=2, default=str))
    summary = {n: {"psnr_db": r["psnr_db"], "ssim_lite": r["ssim_lite"]} for n, r in report["compare"].items()}
    print(json.dumps({"ok": report["ok"], "seconds": report["seconds"], "compare": summary}, indent=2))
    return 0 if report["ok"] else 1


if __name__ == "__main__":
    sys.exit(main())
