#!/usr/bin/env python3
"""Record the README's animated GIFs (docs/media/*.gif) in Azahar, and build them.

    tools/readme_gifs.py record OUTDIR        run tools/scenarios/media_clips.json in Azahar, writing OUTDIR/clips/NAME/*.png
    tools/readme_gifs.py build RUNDIR         build docs/media/clip-*.gif from a recorded run (no emulator needed)

`record` drives the same harness as tools/readme_media.py capture (tools/azahar_run.py) and grabs the top screen
with XGetImage on the harness's Xvfb display at the rate of each `clip_start` step (30 Hz; the game runs fields at
30 fps, battles and movies at 15). A clip with a "marker" is cut around the first appearance of that ff7.log line.
Every grab is stamped with the run clock, and `clips.json` records the stamps and the measured rate. Nothing
else may run in the emulator meanwhile, or the capture is not at real speed.

`build` resamples each clip on its stamps to the GIF rate, keeps the top screen at its native 400x240, and
encodes with ffmpeg (palettegen/paletteuse, frame differencing), choosing the best frame rate/length that stays
under 300 KB (the tools/publication_scan.py cap). The 30 fps field clip drops to every 2nd frame (15 fps) if
needed; the log says which. Only emulator captures of the port are committed, never game asset files.
"""
import argparse
import ctypes as C
import json
import os
import re
import shutil
import subprocess
import sys
import tempfile
import threading
import time
from pathlib import Path

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(HERE)
sys.path.insert(0, HERE)

MAX_BYTES = 300 * 1024
DEFAULT_RUN = os.path.expanduser("~/.local/share/ff7-3ds/runs/gifs-1")
# The swirl blurs the whole frame every frame: even 1.5 s at 15 fps and 32 colours is over 400 KB, so it stays a
# still (docs/media/3ds-swirl.png) unless a build happens to fit.
NO_GIF = ("swirl",)
# name -> (seconds, native game fps, hint)
CLIPS = {"movie": (3.0, 15), "field": (3.0, 30), "swirl": (3.0, 30), "battle": (3.0, 15)}


class Clip:
    """Grab the top screen at `fps` Hz, stamping each grab with the run clock."""

    def __init__(self, run, name, fps, marker=None):
        from pc_window import Display, AllPlanes, ZPixmap
        self.run, self.name, self.period, self.marker = run, name, 1.0 / fps, marker
        if run.rects is None:
            run.screenshot("layout")
        self.box = run.rects[0]
        self.dpy, self.planes, self.zpix = Display(run.display), AllPlanes, ZPixmap
        self.frames, self.marker_t = [], None
        self.stop_ev = threading.Event()
        self.th = threading.Thread(target=self._loop, daemon=True)

    def grab(self):
        l, t, r, b = self.box
        img = self.dpy.x.XGetImage(self.dpy.dpy, self.dpy.root, l, t, r - l, b - t, self.planes, self.zpix)
        if not img:
            return None
        try:
            im = img.contents
            return C.string_at(im.data, im.bytes_per_line * im.height), im.bytes_per_line
        finally:
            self.dpy.x.XDestroyImage(img)

    def _loop(self):
        nxt, n = time.monotonic(), 0
        while not self.stop_ev.is_set():
            t = self.run.elapsed()
            g = self.grab()
            if g:
                self.frames.append((t, g[0], g[1]))
            n += 1
            if self.marker and self.marker_t is None and n % 6 == 0 and re.search(self.marker, self.run.log_text()):
                self.marker_t = t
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

    def save(self, outdir, before=0.3, length=3.0):
        from PIL import Image
        d = Path(outdir) / "clips" / self.name
        d.mkdir(parents=True, exist_ok=True)
        t0 = self.frames[0][0]
        if self.marker:
            if self.marker_t is None:
                raise SystemExit(f"readme_gifs: marker {self.marker!r} never seen in clip {self.name}")
            t0 = self.marker_t - before
        w, h = self.box[2] - self.box[0], self.box[3] - self.box[1]
        rec, n = [], 0
        for t, raw, bpl in self.frames:
            if t0 <= t <= t0 + length + 0.05:
                Image.frombuffer("RGB", (w, h), raw, "raw", "BGRX", bpl, 1).save(d / ("%04d.png" % n))
                rec.append(round(t, 4))
                n += 1
        dts = [b - a for a, b in zip(rec, rec[1:])]
        return {"stamps": rec, "grab_period": self.period, "grabbed": len(self.frames),
                "median_dt": sorted(dts)[len(dts) // 2] if dts else None,
                "span": rec[-1] - rec[0] if rec else 0}


def record(outdir):
    from azahar_run import AzaharRun, run_scenario
    out = Path(outdir)
    steps = json.loads((Path(HERE) / "scenarios" / "media_clips.json").read_text())["steps"]
    report, info, clip = {"steps": [], "ok": True}, {}, None
    with AzaharRun(os.path.join(ROOT, "ff7-3ds.3dsx"), out) as run:
        for step in steps:
            if "clip_start" in step:
                clip = Clip(run, step["clip_start"], step["fps"], step.get("marker"))
                clip.start()
            elif "clip_stop" in step:
                clip.stop()
                info[clip.name] = clip.save(out)
                clip = None
            elif not run_scenario(run, [step], report):
                report["ok"] = False
                break
        if clip:
            clip.stop()
    (out / "clips.json").write_text(json.dumps(info, indent=1))
    for k, v in info.items():
        print(f"{k:8} {len(v['stamps'])} frames, span {v['span']:.2f}s, median dt {v['median_dt']:.4f}s")
    return 0 if report["ok"] else 1




def build_one(rundir, name, info, out, log):
    from PIL import Image
    secs, native = CLIPS[name]
    src = Path(rundir) / "clips" / name
    files = sorted(src.glob("*.png"))
    stamps = info["stamps"]
    t0 = stamps[0]
    best = None
    # candidates: native rate, then half rate, over decreasing lengths
    rates = [native] + ([native // 2] if native >= 30 else [])
    for fps in rates:
        for length in (3.0, 2.5, 2.0):
            n = int(length * fps)
            tmp = Path(tempfile.mkdtemp(prefix="gif-"))
            try:
                names = []
                for k in range(n):
                    tt = t0 + k / fps
                    i = max(j for j, s in enumerate(stamps) if s <= tt + 1e-6)
                    dst = tmp / ("%04d.png" % k)
                    shutil.copy(files[i], dst)
                    names.append(dst.name)
                if stamps[-1] - t0 < (n - 1) / fps:
                    break
                lst = tmp / "list.txt"
                lst.write_text("".join(f"file '{x}'\nduration {1.0 / fps:.6f}\n" for x in names))
                for colors in (128, 96, 64):
                    vf = ("split[a][b];[a]palettegen=stats_mode=diff:max_colors=%d[p];"
                          "[b][p]paletteuse=dither=none:diff_mode=rectangle" % colors)
                    subprocess.run(["ffmpeg", "-v", "error", "-y", "-f", "concat", "-safe", "0", "-i", str(lst),
                                    "-vf", vf, "-loop", "0", str(out)], check=True)
                    size = os.path.getsize(out)
                    if size < MAX_BYTES:
                        how = "every 2nd frame of the 30 fps game" if fps < native else "the game's own rate"
                        log(f"{name}: {length:g} s at {fps} fps ({how}), {colors} colours, {size} bytes")
                        return {"path": str(out), "bytes": size, "seconds": length, "fps": fps}
            finally:
                shutil.rmtree(tmp, ignore_errors=True)
    log(f"{name}: does not fit under {MAX_BYTES} bytes at any option")
    return None


def build(rundir, outdir):
    info = json.loads((Path(rundir) / "clips.json").read_text())
    os.makedirs(outdir, exist_ok=True)
    res = {}
    for name in CLIPS:
        res[name] = build_one(rundir, name, info[name], os.path.join(outdir, f"clip-{name}.gif"), print)
    for name in NO_GIF:  # a clip that cannot fit is reported, not shipped
        if not res.get(name):
            print(f"readme_gifs: no {name} GIF (the README keeps its still frame)", file=sys.stderr)
            if os.path.exists(os.path.join(outdir, f"clip-{name}.gif")):
                os.remove(os.path.join(outdir, f"clip-{name}.gif"))
    return 0 if all(v for k, v in res.items() if k not in NO_GIF) else 1


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = ap.add_subparsers(dest="cmd", required=True)
    r = sub.add_parser("record")
    r.add_argument("outdir", nargs="?", default=DEFAULT_RUN)
    b = sub.add_parser("build")
    b.add_argument("rundir", nargs="?", default=DEFAULT_RUN)
    b.add_argument("--out", default=os.path.join(ROOT, "docs", "media"))
    a = ap.parse_args(argv)
    return record(a.outdir) if a.cmd == "record" else build(a.rundir, a.out)


if __name__ == "__main__":
    sys.exit(main())
