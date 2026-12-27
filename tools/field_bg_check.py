#!/usr/bin/env python3
"""Deterministic check that field frames show the field background, not only the models on black.

    tools/field_bg_check.py RUNDIR|PNG [RUNDIR|PNG ...] [--glob 'top-md*.png'] [--json out.json]

A RUNDIR (a tools/azahar_run.py or tools/scroll_run.py run) contributes its field screenshots: by default
top-md*.png and top-back-on-field.png, without names containing "movie" (the opening movie plays over the
field). A PNG argument is checked as given (a 400x240 top-screen capture).

Bounds. The field draws its background inside its Direct3D viewport, 640x448 at (0,0) in game pixels:
top-screen x 40..359, y 0..223. A GFX_TRACE build's BGTRACE lines in RUNDIR/ff7.log give the viewport
instead (as in tools/scroll_check.py).

Per frame, on the luminance (max of R, G, B) inside the bounds:
  mean   >= --min-mean (20)    the area is lit, not black with a few models;
  lit    >= --min-lit (0.60)   share of pixels brighter than 12;
  cells  >= --min-cells (12)   of a 4x4 grid, cells with mean > 10 and standard deviation > 3 (background
                               across the whole area, not one bright blob);
  edge   >= --min-edge (8)     mean edge strength: structure, not a flat fill.
Observed in Azahar (md1stin, md1_1, back on md1stin after the first battle): frames with the background
are mean 51-63, lit 0.92-0.98, cells 16, edge 26-30; frames with only the models drawn (the merged wave-4
runs whose primitive mesh bank failed) are mean 0.9-7.3, lit 0.01-0.09, cells 0-4, edge 0.6-3.2.

Cause (RUNDIR/ff7.log). The engine's primitive mesh bank (Gfx_CreatePrimitiveMeshBank) writes 16 small
mesh files (TF2D.P .. SGT3D.P) into the SD data folder at every boot and reads each straight back. When a
read comes up short the whole bank is dropped, and every render object made from it, the field background
pages first, silently never draws while the models (other banks) still do. Lines matched:
  "gfx: ASSERT FAILED primitive mesh bank ..."      (port line, dx_sfx.cpp)
  "ERROR: COULD NOT READ FROM FILE <mesh>.P"         (the game's own message for a short read)
Observed cause: Azahar runs started together share one SD data folder (the profile's
sdmc/3ds/ff7-3ds/data is a symlink that every per-run profile copy keeps), so one run rewrote a mesh file
while another was reading it. A run with this line fails even before its frames are looked at.

Exit status: 0 when every frame passes and no run has the mesh-bank failure, 1 otherwise, 2 when there was
nothing to judge (no frame and no failure line).
"""
import argparse
import json
import re
import sys
from pathlib import Path

from PIL import Image, ImageChops, ImageFilter, ImageStat

GAME_X0, GAME_X1, SCREEN_H = 40, 360, 240  # the 320x240 game area inside the 400x240 top screen
FIELD_VP = (0, 0, 640, 448)                # the field's Direct3D viewport in game pixels (x, y, w, h)
LIT = 12
DEFAULT_GLOBS = ("top-md*.png", "top-back-on-field.png")
MESH = r"(?:TF|TG|TGT|T|SF|SG|SGT|S)[23]D\.P"
MESH_FAIL = re.compile(r"gfx: ASSERT FAILED primitive mesh bank[^\n]*|"
                       r"ERROR: COULD NOT (?:READ FROM|OPEN) FILE (?:\S*[/\\])?" + MESH + r"(?![\w.])")
BGTRACE_VP = re.compile(r"BGTRACE f=\d+ .*? vp=(-?\d+),(-?\d+),(-?\d+),(-?\d+) ")

CAUSE = ("the engine's primitive mesh bank failed to load ({what}), so no render object from it draws: "
         "the field background is missing while the models still draw. The game writes its 16 mesh files "
         "(TF2D.P .. SGT3D.P) into the SD data folder at boot and reads each back. Seen in Azahar when runs "
         "that start together share one data folder (the profile's sdmc/3ds/ff7-3ds/data symlink): one reads "
         "a file another is rewriting. Give every run its own data folder.")


def field_bounds(vp=FIELD_VP):
    """Top-screen box (x0, y0, x1, y1) of a field viewport (x, y, w, h in 640x480 game pixels)."""
    x, y, w, h = vp
    return (GAME_X0 + x // 2, y // 2, GAME_X0 + (x + w) // 2, (y + h) // 2)


def lum(img):
    """Luminance as the max of R, G, B (a dark blue or red background still counts as lit)."""
    if not isinstance(img, Image.Image):
        img = Image.open(img)
    if img.mode == "L":
        return img
    r, g, b = img.convert("RGB").split()
    return ImageChops.lighter(ImageChops.lighter(r, g), b)


def frame_background(img, bounds, min_mean=20.0, min_lit=0.60, min_cells=12, min_edge=8.0):
    """Metrics of the field background inside bounds of a top-screen image (path, RGB or luminance image)."""
    area = lum(img).crop(bounds)
    w, h = area.size
    st = ImageStat.Stat(area)
    lit = sum(area.point(lambda v: 1 if v > LIT else 0).getdata()) / float(w * h)
    cells = 0
    cw, ch = w // 4, h // 4
    for j in range(4):
        for i in range(4):
            cs = ImageStat.Stat(area.crop((i * cw, j * ch, (i + 1) * cw, (j + 1) * ch)))
            cells += cs.mean[0] > 10 and cs.stddev[0] > 3
    edge = ImageStat.Stat(area.filter(ImageFilter.FIND_EDGES).crop((1, 1, w - 1, h - 1))).mean[0]
    m = {"mean": round(st.mean[0], 1), "lit": round(lit, 3), "cells": cells, "edge": round(edge, 1)}
    fails = []
    if m["mean"] < min_mean:
        fails.append("mean %.1f < %g" % (m["mean"], min_mean))
    if lit < min_lit:
        fails.append("lit %.2f < %g" % (lit, min_lit))
    if cells < min_cells:
        fails.append("cells %d < %d" % (cells, min_cells))
    if edge < min_edge:
        fails.append("edge %.1f < %g" % (edge, min_edge))
    m["ok"] = not fails
    m["fails"] = fails
    return m


def mesh_bank_failure(log_text):
    """The primitive mesh bank failure lines of an ff7.log (empty: none)."""
    return sorted(set(m.group(0) for m in MESH_FAIL.finditer(log_text)))


def run_log(run):
    log = Path(run) / "ff7.log"
    return log.read_text(errors="replace") if log.exists() else None


def trace_vp(log_text):
    """The field viewport of the last BGTRACE line (GFX_TRACE builds), or None."""
    found = BGTRACE_VP.findall(log_text or "")
    return tuple(int(v) for v in found[-1]) if found else None


def frames_of(run, globs):
    out = []
    for g in globs:
        out += [p for p in sorted(Path(run).glob(g)) if "movie" not in p.name and p not in out]
    return out


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("paths", nargs="+", help="run folders and/or top-screen PNGs")
    ap.add_argument("--glob", action="append", help="frame pattern inside a run folder (repeatable; default %s)"
                    % ", ".join(DEFAULT_GLOBS))
    ap.add_argument("--min-mean", type=float, default=20.0)
    ap.add_argument("--min-lit", type=float, default=0.60)
    ap.add_argument("--min-cells", type=int, default=12)
    ap.add_argument("--min-edge", type=float, default=8.0)
    ap.add_argument("--json", help="write the full result")
    a = ap.parse_args(argv)
    globs = a.glob or list(DEFAULT_GLOBS)
    th = dict(min_mean=a.min_mean, min_lit=a.min_lit, min_cells=a.min_cells, min_edge=a.min_edge)

    results, causes, empty = [], {}, []
    for arg in a.paths:
        p = Path(arg)
        vp, frames = FIELD_VP, [p]
        if p.is_dir():
            log = run_log(p)
            vp = trace_vp(log) or FIELD_VP
            frames = frames_of(p, globs)
            if not frames:
                empty.append(str(p))
            if log is not None and mesh_bank_failure(log):
                causes[str(p)] = mesh_bank_failure(log)
        b = field_bounds(vp)
        for f in frames:
            m = frame_background(f, b, **th)
            m.update(file=str(f), bounds=list(b))
            results.append(m)

    for r in results:
        print("%s %-36s mean %5.1f lit %.2f cells %2d edge %5.1f%s" % (
            "ok  " if r["ok"] else "FAIL", "/".join(Path(r["file"]).parts[-2:]), r["mean"], r["lit"], r["cells"],
            r["edge"], "" if r["ok"] else "  (" + "; ".join(r["fails"]) + ")"))
    bad = [r for r in results if not r["ok"]]
    passed = bool(results) and not bad and not causes and not empty
    summary = {"frames": len(results), "failing_frames": len(bad), "runs_without_field_frames": empty,
               "mesh_bank_failures": causes, "passed": passed, "thresholds": th}
    print(json.dumps(summary, indent=1))
    for run in empty:
        print("FAIL %s: no field frames (patterns: %s)" % (run, ", ".join(globs)))
    for run, lines in causes.items():
        print("FAIL cause in %s: %s" % (run, CAUSE.format(what="; ".join(lines))))
    if bad and not causes:
        print("NOTE: ff7.log has no primitive mesh bank failure: the background is missing for another reason")
    print("RESULT %s: %d/%d field frames without a background%s" % (
        "PASS" if passed else "FAIL", len(bad), len(results),
        "; primitive mesh bank failed in %d run(s)" % len(causes) if causes else ""))
    if a.json:
        Path(a.json).write_text(json.dumps({"summary": summary, "frames": results}, indent=1))
    if not results and not causes:
        return 2
    return 0 if passed else 1

if __name__ == "__main__":
    sys.exit(main())
