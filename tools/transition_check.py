#!/usr/bin/env python3
"""Field-to-battle transition (the battle swirl) check for the FF7-3DS port.

The swirl module (game/src/ff7/src/battle/yama/yama_swirl_transition_module.cpp) captures the
last field frame from the front buffer into two 160x240 texture halves and, for about 80 frames
(observed 1.3 s in Azahar: it runs at the present rate, its 30 fps wait is never reached), draws
them as a 10x8 grid of quads that rotates and zooms about (185, 145) of the 320x240 game area,
averaged over the previous frame (no clear) and fading to black. This tool records the top screen
every 100 ms across that transition and decides, without judgment, whether the swirl was shown.

  tools/transition_check.py run ff7-3ds.3dsx OUTDIR [--scenario tools/scenarios/transition_first_battle.json]
  tools/transition_check.py analyze OUTDIR [--min-frames 6] [--min-ncc 0.45]

`run` drives Azahar through the scenario (tools/azahar_run.py steps plus `{"burst_start": 0.1}` and
`{"burst_stop": true}`), grabs the top screen with XGetImage every 0.1 s between those steps, stamps
the swirl and battle log lines as they appear in ff7.log, writes burst/NNNN.png for the frames from
3 s before the swirl to 2 s after the battle loop starts plus burst/frames.json, then runs `analyze`.

`analyze` (game area x 40..360 of the 400x240 top screen, grey, 80x60):
  F   the last field frame: the last frame grabbed at least --field-margin s before the swirl's
      "Entering FRAME_INITIALIZE SWIRL" line was seen.
  T   the transition frames: after F, up to the first frame grabbed after "[BATTLE] Entering
      FRAME_INITIALIZE" (the first battle frame).
  For each T: uniform when the grey standard deviation is below --uniform-std; otherwise the best
  normalised cross-correlation (NCC) of T with F rotated by 0..354 degrees (6-degree steps) and
  scaled 1..10x about the swirl centre, over the pixels the transformed F covers. A swirl frame is
  non-uniform, its best match is a real swirl transform (rotation of at least 12 degrees or scale of
  at least 1.2), that match has NCC >= --min-ncc, and it beats both the untransformed F (by 0.05)
  and the best match of the vertically flipped F (by 0.05: a texture upside down fails).
PASS when at least --min-frames transition frames are swirl frames and, in a GFX_TRACE build, ff7.log
has no "ASSERT FAILED capture texture is uniform" line. Exit status 0 on pass, 1 on fail, 2 when the
recording does not contain the transition. Also writes transition_check.json and burst/sequence.png
(the transition frames side by side, labelled).
"""
import argparse
import ctypes as C
import json
import math
import operator
import re
import sys
import threading
import time
from pathlib import Path

from PIL import Image

TOOLS = Path(__file__).resolve().parent
REPO = TOOLS.parent
sys.path.insert(0, str(TOOLS))

GAME_BOX = (40, 0, 360, 240)    # the 320x240 game area of the 400x240 top screen
SMALL = (80, 60)                # analysis resolution (4x down)
SWIRL_CENTRE = (185.0, 145.0)   # g_SwirlGridCenterX/Y in 320x240 game pixels (screen/2 + 25)
MARKERS = {
    "swirl_enter": r"Entering FRAME_INITIALIZE SWIRL",
    "swirl_sfx": r"Swirl sound_effect1",
    "swirl_quit": r"Entering FRAME_QUIT SWIRL",
    "battle_init": r"\[BATTLE\] Entering FRAME_INITIALIZE",
    "battle_loop": r"\[BATTLE\] Begin main battle loop",
}


# --- recording --------------------------------------------------------------------------------
class Burst:
    """Grab the top screen every `period` s on the run's X display and stamp log markers."""

    def __init__(self, run, period):
        from pc_window import Display, AllPlanes, ZPixmap
        self.run, self.period = run, period
        if run.rects is None:
            run.screenshot("layout")  # finds the screen rectangles
        self.box = run.rects[0]
        self.dpy = Display(run.display)
        self.planes, self.zpix = AllPlanes, ZPixmap
        self.frames = []    # (t, raw BGRX bytes, bytes_per_line)
        self.markers = {}   # name -> first time seen in ff7.log
        self.stop_ev = threading.Event()
        self.th = threading.Thread(target=self._loop, daemon=True)

    def grab(self):
        x = self.dpy.x
        l, t, r, b = self.box
        img = x.XGetImage(self.dpy.dpy, self.dpy.root, l, t, r - l, b - t, self.planes, self.zpix)
        if not img:
            return None
        try:
            im = img.contents
            return C.string_at(im.data, im.bytes_per_line * im.height), im.bytes_per_line
        finally:
            x.XDestroyImage(img)

    def _loop(self):
        nxt = time.monotonic()
        while not self.stop_ev.is_set():
            t = self.run.elapsed()
            g = self.grab()
            if g:
                self.frames.append((t, g[0], g[1]))
            log = self.run.log_text()
            for name, rx in MARKERS.items():
                if name not in self.markers and re.search(rx, log):
                    self.markers[name] = t
            nxt += self.period
            delay = nxt - time.monotonic()
            if delay > 0:
                self.stop_ev.wait(delay)
            else:
                nxt = time.monotonic()

    def start(self):
        self.th.start()

    def stop(self):
        self.stop_ev.set()
        self.th.join()

    def save(self, out, before=3.0, after=2.0):
        """Write the frames around the transition and frames.json; returns the record."""
        d = out / "burst"
        d.mkdir(parents=True, exist_ok=True)
        t_lo = self.markers.get("swirl_enter", float("inf")) - before
        t_hi = self.markers.get("battle_loop", self.markers.get("battle_init", float("inf"))) + after
        if t_lo == float("inf"):  # no swirl seen: keep the last 10 s for inspection
            t_lo = (self.frames[-1][0] - 10.0) if self.frames else 0.0
        rec = {"period": self.period, "markers": self.markers, "box": list(self.box), "frames": []}
        n = 0
        for t, raw, bpl in self.frames:
            if not (t_lo <= t <= t_hi):
                continue
            w, h = self.box[2] - self.box[0], self.box[3] - self.box[1]
            img = Image.frombuffer("RGB", (w, h), raw, "raw", "BGRX", bpl, 1)
            name = "%04d.png" % n
            img.save(d / name)
            rec["frames"].append({"t": round(t, 3), "file": name})
            n += 1
        rec["grabbed"] = len(self.frames)
        (d / "frames.json").write_text(json.dumps(rec, indent=1))
        return rec


def cmd_run(a):
    from azahar_run import AzaharRun, run_scenario
    out = Path(a.outdir)
    steps = json.loads(Path(a.scenario).read_text())
    steps = steps["steps"] if isinstance(steps, dict) else steps
    report = {"threedsx": str(a.threedsx), "scenario": a.scenario, "steps": [], "ok": True}
    burst = None
    with AzaharRun(a.threedsx, out, keep_profile=a.keep_profile) as run:
        for step in steps:
            if "burst_start" in step:
                burst = Burst(run, float(step["burst_start"]))
                burst.start()
                report["steps"].append({"step": step, "t_start": round(run.elapsed(), 2), "ok": True})
            elif "burst_stop" in step:
                if burst:
                    burst.stop()
                report["steps"].append({"step": step, "t_start": round(run.elapsed(), 2), "ok": True})
            elif not run_scenario(run, [step], report):
                report["ok"] = False
                break
        if burst:
            burst.stop()
            rec = burst.save(out)
            report["burst"] = {"grabbed": rec["grabbed"], "saved": len(rec["frames"]), "markers": rec["markers"]}
        report["seconds"] = round(run.elapsed(), 1)
    (out / "report.json").write_text(json.dumps(report, indent=2))
    print(json.dumps({k: v for k, v in report.items() if k != "steps"}, indent=2))
    if not burst:
        print("no burst recorded", file=sys.stderr)
        return 2
    return analyze(out, a)


# --- analysis ---------------------------------------------------------------------------------
def grey_small(img):
    return img.crop(GAME_BOX).convert("L").resize(SMALL, Image.BOX)


def stats(vals):
    n = len(vals)
    m = sum(vals) / n
    var = sum(v * v for v in vals) / n - m * m
    return m, math.sqrt(max(var, 0.0))


def affine_about(theta_deg, scale, cx, cy):
    """PIL AFFINE data (output -> input) for: rotate by theta and scale by `scale` about (cx, cy)."""
    th = math.radians(theta_deg)
    c, s = math.cos(th) / scale, math.sin(th) / scale
    # input = R(-theta)/scale * (out - centre) + centre
    a, b = c, s
    d, e = -s, c
    return (a, b, cx - a * cx - b * cy, d, e, cy - d * cx - e * cy)


def ncc(t_vals, r_vals, mask):
    a = [v for v, m in zip(t_vals, mask) if m]
    b = [v for v, m in zip(r_vals, mask) if m]
    n = len(a)
    if n < len(t_vals) // 8:
        return -1.0
    sa, sb = sum(a), sum(b)
    saa = sum(map(operator.mul, a, a))
    sbb = sum(map(operator.mul, b, b))
    sab = sum(map(operator.mul, a, b))
    cov = sab - sa * sb / n
    va, vb = saa - sa * sa / n, sbb - sb * sb / n
    if va <= 1e-6 or vb <= 1e-6:
        return -1.0
    return cov / math.sqrt(va * vb)


class Transforms:
    """F rotated/scaled about the swirl centre, prepared once (values and coverage masks)."""
    ANGLES = list(range(0, 360, 6))
    SCALES = [1.0, 1.1, 1.25, 1.4, 1.6, 1.8, 2.0, 2.3, 2.6, 3.0, 3.5, 4.0, 5.0, 6.0, 7.5, 10.0]

    def __init__(self, ref):
        k = SMALL[0] / 320.0
        cx, cy = SWIRL_CENTRE[0] * k, SWIRL_CENTRE[1] * k
        full = Image.new("L", SMALL, 255)
        self.items = []
        for s in self.SCALES:
            for th in self.ANGLES:
                data = affine_about(th, s, cx, cy)
                r = ref.transform(SMALL, Image.AFFINE, data, resample=Image.BILINEAR, fillcolor=0)
                m = full.transform(SMALL, Image.AFFINE, data, resample=Image.NEAREST, fillcolor=0)
                self.items.append((th, s, list(r.getdata()), [v == 255 for v in m.getdata()]))

    def best(self, t_vals, trivial_ok):
        best = (-2.0, 0, 1.0)
        for th, s, r, m in self.items:
            if not trivial_ok and swirl_trivial(th, s):
                continue
            v = ncc(t_vals, r, m)
            if v > best[0]:
                best = (v, th, s)
        return best


def swirl_trivial(theta, scale):
    ang = min(theta % 360, 360 - theta % 360)
    return ang < 12 and scale < 1.2


def trace_check(out):
    """GFX_TRACE builds log one line per screen capture (dx_sfx.cpp, Gfx_TraceCheckScreenCapture) and an ASSERT FAILED
    line when the captured texels are all one value. Other builds log neither."""
    try:
        log = (Path(out) / "ff7.log").read_text(errors="replace")
    except OSError:
        log = ""
    captures = re.findall(r"gfx: TRACE capture .*", log)
    asserts = re.findall(r"gfx: ASSERT FAILED capture texture is uniform.*", log)
    return {"captures": len(captures), "asserts": len(asserts),
            "note": "GFX_TRACE build" if captures else "no capture trace (not a GFX_TRACE build)",
            "lines": (asserts or captures)[:4]}


def contact_sheet(out, recs, verdicts, path, cols=6):
    """The game area of each frame, `cols` per row, labelled with its time and verdict, for a person to look at."""
    from PIL import ImageDraw
    w, h = GAME_BOX[2] - GAME_BOX[0], GAME_BOX[3] - GAME_BOX[1]
    rows = (len(recs) + cols - 1) // cols
    sheet = Image.new("RGB", (cols * w, rows * (h + 14)), (40, 40, 40))
    draw = ImageDraw.Draw(sheet)
    t0 = recs[0]["t"] if recs else 0.0
    for i, r in enumerate(recs):
        x, y = (i % cols) * w, (i // cols) * (h + 14)
        sheet.paste(Image.open(out / "burst" / r["file"]).crop(GAME_BOX), (x, y + 14))
        label = "field (F)" if i == 0 else verdicts.get(r["file"], "battle")
        draw.text((x + 3, y + 1), "%s +%.1fs %s" % (r["file"][:4], r["t"] - t0, label), fill=(255, 255, 255))
    sheet.save(path)


def analyze(out, a):
    out = Path(out)
    rec = json.loads((out / "burst" / "frames.json").read_text())
    mk = rec["markers"]
    frames = rec["frames"]
    result = {"markers": mk, "ok": False}
    if "swirl_enter" not in mk or "battle_init" not in mk:
        result["error"] = "the recording has no swirl or no battle start (markers %s)" % sorted(mk)
        print(json.dumps(result, indent=1))
        return 2
    field = [f for f in frames if f["t"] <= mk["swirl_enter"] - a.field_margin]
    if not field:
        result["error"] = "no field frame before the swirl"
        print(json.dumps(result, indent=1))
        return 2
    f_rec = field[-1]
    ref = grey_small(Image.open(out / "burst" / f_rec["file"]))
    ref_flip = ref.transpose(Image.FLIP_TOP_BOTTOM)
    battle = [f for f in frames if f["t"] >= mk["battle_init"]]
    t_end = battle[0]["t"] if battle else frames[-1]["t"]
    trans = [f for f in frames if f_rec["t"] < f["t"] < t_end]
    tf, tf_flip = Transforms(ref), Transforms(ref_flip)
    ref_vals = list(ref.getdata())
    all_mask = [True] * len(ref_vals)
    rows = []
    swirl = 0
    for f in trans:
        img = grey_small(Image.open(out / "burst" / f["file"]))
        vals = list(img.getdata())
        mean, std = stats(vals)
        row = {"file": f["file"], "t": f["t"], "mean": round(mean, 1), "std": round(std, 1)}
        if std < a.uniform_std:
            row["verdict"] = "uniform"
        else:
            ident = ncc(vals, ref_vals, all_mask)
            v, th, s = tf.best(vals, trivial_ok=False)
            vflip = tf_flip.best(vals, trivial_ok=True)[0]
            row.update(ncc_identity=round(ident, 3), ncc_swirl=round(v, 3), theta=th, scale=s,
                       ncc_flipped=round(vflip, 3))
            ok = v >= a.min_ncc and v >= ident + 0.05 and v >= vflip + 0.05
            row["verdict"] = "swirl" if ok else ("field" if ident >= v else "other")
            swirl += ok
        rows.append(row)
    result.update(field_frame=f_rec, first_battle_frame=battle[0] if battle else None,
                  transition_frames=len(trans), swirl_frames=swirl,
                  non_uniform=sum(1 for r in rows if r["verdict"] != "uniform"),
                  min_frames=a.min_frames, min_ncc=a.min_ncc, rows=rows)
    result["trace"] = trace_check(out)
    result["ok"] = swirl >= a.min_frames and result["trace"]["asserts"] == 0
    (out / "transition_check.json").write_text(json.dumps(result, indent=1))
    contact_sheet(out, [f_rec] + trans + battle[:2], {r["file"]: r["verdict"] for r in rows}, out / "burst" / "sequence.png")
    for r in rows:
        print("  %s t=%7.2f mean %5.1f std %5.1f  %-8s %s" % (
            r["file"], r["t"], r["mean"], r["std"], r["verdict"],
            "" if r["verdict"] == "uniform" else "swirl %.3f @%d deg x%.2f  identity %.3f  flipped %.3f" % (
                r["ncc_swirl"], r["theta"], r["scale"], r["ncc_identity"], r["ncc_flipped"])))
    tr = result["trace"]
    print("capture trace: %s, %d captures, %d uniform-capture asserts" % (tr["note"], tr["captures"], tr["asserts"]))
    print("field frame %s (t=%.2f), swirl entered %.2f, battle init %.2f: %d transition frames, "
          "%d non-uniform, %d swirl frames (need %d) -> %s" % (
              f_rec["file"], f_rec["t"], mk["swirl_enter"], mk["battle_init"], len(trans),
              result["non_uniform"], swirl, a.min_frames, "PASS" if result["ok"] else "FAIL"))
    return 0 if result["ok"] else 1


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = ap.add_subparsers(dest="cmd", required=True)

    def thresholds(p):
        p.add_argument("--min-frames", type=int, default=6, help="swirl frames needed (default 6)")
        p.add_argument("--min-ncc", type=float, default=0.45, help="NCC a swirl frame needs (default 0.45)")
        p.add_argument("--uniform-std", type=float, default=4.0, help="grey std below which a frame is uniform")
        p.add_argument("--field-margin", type=float, default=0.3,
                       help="s before the swirl log line that the field frame must precede")

    r = sub.add_parser("run", help="record the transition in Azahar, then analyze")
    r.add_argument("threedsx")
    r.add_argument("outdir")
    r.add_argument("--scenario", default=str(TOOLS / "scenarios/transition_first_battle.json"))
    r.add_argument("--keep-profile", action="store_true")
    thresholds(r)
    r.set_defaults(fn=cmd_run)
    z = sub.add_parser("analyze", help="analyze a recorded OUTDIR/burst")
    z.add_argument("outdir")
    thresholds(z)
    z.set_defaults(fn=lambda a: analyze(a.outdir, a))
    a = ap.parse_args(argv)
    return a.fn(a)


if __name__ == "__main__":
    sys.exit(main())
