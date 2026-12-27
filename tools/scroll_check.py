#!/usr/bin/env python3
"""Deterministic check for the field background while the camera scrolls (the "lagging black bar").

    tools/scroll_check.py RUNDIR [--sheet out.png] [--json out.json]

RUNDIR is a tools/scroll_run.py run of tools/scenarios/scroll_md1stin.json (frames/frames.json, the
reference screenshots top-<name>.png and ff7.log).

Frames. The field background has fixed bounds on the screen: the field's Direct3D viewport (640x448 at 0,0
in game pixels, top-screen x 40..359, y 0..223; read from the BGTRACE lines of a GFX_TRACE build, otherwise
the lit area of the stable reference frame taken before the frames). For every captured frame it counts
  black_rows / black_cols  rows and columns inside the bounds that are entirely black (max channel <= 8):
                           a bar where the background should be;
  spill_rows / spill_cols  rows and columns of the game area outside the bounds that are not black: the
                           background or the models trailing past the field's edge, whose ragged end moves
                           with the scroll (on the PC the field viewport clips them and the band stays black).
A frame whose mean brightness inside the bounds is under half the reference's is a fade (map change, screen
transition): its black rows are not counted, its spill is. Pass: every count is 0 on every frame.

Trace (GFX_TRACE build, port/3ds/gfx_native.h). For every BGTRACE line (one per frame that drew the field):
  T1 drawn == logic   the background and models were drawn with the scroll this frame's camera update computed;
  T2 out == expect    the vertices the GPU got for the background pages are this frame's tiles (bounds within
                      1 px), not a batch built with another frame's scroll;
  T3 expect >= vp     the emitted tiles cover the whole viewport (no missing tiles at the leading edge);
  T4 clip == vp       the background draws are clipped to the viewport, so nothing trails past it.
Pass: no violation and at least one BGTRACE line. Without BGTRACE lines the trace part is reported as absent.

Bounds sanity (tools/field_bg_check.py). Every reference frame must show the field background inside the
field viewport (lit, structured, across a 4x4 grid), and ff7.log must not report the primitive mesh bank
failure that drops it. A reference with only the models on black fails loudly: its lit area would give the
models' box as the bounds and the counts above would measure nothing useful. Frames without a reference
frame fail too.
Exit status 0 when every part that ran passed.
"""
import argparse
import json
import re
import sys
from pathlib import Path

from PIL import Image, ImageChops, ImageDraw, ImageStat

sys.path.insert(0, str(Path(__file__).resolve().parent))
import field_bg_check as FB  # noqa: E402

GAME_X0, GAME_X1, SCREEN_H = 40, 360, 240  # the 320x240 game area inside the 400x240 top screen
BLACK, LIT = 8, 12


def lum(path):
    r, g, b = Image.open(path).convert("RGB").split()
    return ImageChops.lighter(ImageChops.lighter(r, g), b)


def row_max(img, box):
    """max value of each row of img inside box (x0, y0, x1, y1)."""
    x0, y0, x1, y1 = box
    return [img.crop((x0, y, x1, y + 1)).getextrema()[1] for y in range(y0, y1)]


def col_max(img, box):
    x0, y0, x1, y1 = box
    return [img.crop((x, y0, x + 1, y1)).getextrema()[1] for x in range(x0, x1)]


def bounds_from_vp(vp):
    x, y, w, h = vp
    return (GAME_X0 + x // 2, y // 2, GAME_X0 + (x + w) // 2, (y + h) // 2)


def bounds_from_ref(img):
    box = img.crop((GAME_X0, 0, GAME_X1, SCREEN_H)).point(lambda v: 255 if v > LIT else 0).getbbox()
    if box is None:
        return None
    return (GAME_X0 + box[0], box[1], GAME_X0 + box[2], box[3])


def frame_metrics(img, bounds, ref_mean):
    x0, y0, x1, y1 = bounds
    inside = img.crop(bounds)
    mean = ImageStat.Stat(inside).mean[0]
    fade = ref_mean > 0 and mean < 0.5 * ref_mean
    m = {"mean": round(mean, 1), "fade": fade}
    m["black_rows"] = 0 if fade else sum(1 for v in row_max(img, bounds) if v <= BLACK)
    m["black_cols"] = 0 if fade else sum(1 for v in col_max(img, bounds) if v <= BLACK)
    spill_rows = [y for y, v in zip(range(0, y0), row_max(img, (GAME_X0, 0, GAME_X1, y0))) if v > LIT]
    spill_rows += [y for y, v in zip(range(y1, SCREEN_H), row_max(img, (GAME_X0, y1, GAME_X1, SCREEN_H))) if v > LIT]
    spill_cols = [x for x, v in zip(range(GAME_X0, x0), col_max(img, (GAME_X0, 0, x0, SCREEN_H))) if v > LIT]
    spill_cols += [x for x, v in zip(range(x1, GAME_X1), col_max(img, (x1, 0, GAME_X1, SCREEN_H))) if v > LIT]
    m["spill_rows"] = len(spill_rows)
    m["spill_cols"] = len(spill_cols)
    m["spill_y"] = [min(spill_rows), max(spill_rows)] if spill_rows else None
    return m


BG = re.compile(r"BGTRACE f=(\d+) logic=([-\d,]+) drawn=([-\d,]+) expect=([-\d,]+) vp=([-\d,]+) "
                r"out=([-\d,]+) clip=(\S+)")


def ints(s):
    return [int(v) for v in s.split(",")]


def check_trace(log_text):
    lines = []
    for m in BG.finditer(log_text):
        f, logic, drawn, expect, vp, out, clip = m.groups()
        lines.append({"f": int(f), "logic": ints(logic), "drawn": ints(drawn), "expect": ints(expect),
                      "vp": ints(vp), "out": ints(out), "clip": clip})
    res = {"lines": len(lines), "T1_drawn_ne_logic": 0, "T2_out_ne_expect": 0, "T3_tiles_miss_vp": 0,
           "T4_clip_ne_vp": 0, "examples": []}
    if not lines:
        return res, None
    for ln in lines:
        bad = []
        if ln["drawn"] != ln["logic"]:
            res["T1_drawn_ne_logic"] += 1
            bad.append("T1")
        e, o, (vx, vy, vw, vh) = ln["expect"], ln["out"], ln["vp"]
        if o[4] == 0 or any(abs(a - b) > 1 for a, b in zip(o[:4], e[:4])):
            res["T2_out_ne_expect"] += 1
            bad.append("T2")
        if e[4] == 0 or e[0] > vx or e[1] > vy or e[2] < vx + vw or e[3] < vy + vh:
            res["T3_tiles_miss_vp"] += 1
            bad.append("T3")
        if ln["clip"] != "%d,%d,%d,%d" % (vx, vy, vw, vh):
            res["T4_clip_ne_vp"] += 1
            bad.append("T4")
        if bad and len(res["examples"]) < 8:
            res["examples"].append(dict(ln, fails=bad))
    res["vp"] = lines[-1]["vp"]
    res["clips"] = sorted(set(ln["clip"] for ln in lines))
    res["passed"] = not any(res[k] for k in ("T1_drawn_ne_logic", "T2_out_ne_expect", "T3_tiles_miss_vp",
                                             "T4_clip_ne_vp"))
    return res, lines[-1]["vp"]


def sheet(run, frames, results, out, cols=8, scale=0.5):
    w, h = int(400 * scale), int(240 * scale)
    rows = (len(frames) + cols - 1) // cols
    img = Image.new("RGB", (cols * w, rows * (h + 12)), (40, 40, 40))
    d = ImageDraw.Draw(img)
    for i, (f, r) in enumerate(zip(frames, results)):
        x, y = (i % cols) * w, (i // cols) * (h + 12)
        img.paste(Image.open(run / "frames" / f["file"]).resize((w, h)), (x, y))
        bad = r["black_rows"] or r["black_cols"] or r["spill_rows"] or r["spill_cols"]
        d.rectangle((x, y, x + w - 1, y + h - 1), outline=(255, 0, 0) if bad else (0, 160, 0), width=2 if bad else 1)
        d.text((x + 2, y + h), "%s b%d/%d s%d%s" % (f["file"][:-4][-14:], r["black_rows"], r["black_cols"],
                                                     r["spill_rows"], " fade" if r["fade"] else ""),
               fill=(255, 255, 255))
    img.save(out)


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("run")
    ap.add_argument("--sheet", help="write a contact sheet of the frames (failing ones outlined red)")
    ap.add_argument("--json", help="write the full per-frame result")
    a = ap.parse_args(argv)
    run = Path(a.run)
    frames = json.loads((run / "frames" / "frames.json").read_text())
    log = run / "ff7.log"
    log_text = log.read_text(errors="replace") if log.exists() else ""
    trace, vp = check_trace(log_text)
    mesh_failed = FB.mesh_bank_failure(log_text)

    # Bounds sanity: a reference frame must show the field background inside the field viewport
    # (tools/field_bg_check.py). Without it the lit area is only the models, the bounds taken from it are
    # theirs, and every count below measures the wrong thing.
    refs, results, ref_bg = {}, [], {}
    for f in frames:
        ref = f.get("ref")
        if ref not in refs:
            rimg = lum(run / ref) if ref and (run / ref).exists() else None
            bg = FB.frame_background(rimg, bounds_from_vp(vp or FB.FIELD_VP)) if rimg is not None else None
            ref_bg[str(ref)] = bg
            if vp:
                b, src = bounds_from_vp(vp), "field viewport (trace)"
            elif rimg is not None and bg["ok"]:
                b, src = bounds_from_ref(rimg), "reference frame " + ref
            elif rimg is not None:
                b, src = bounds_from_vp(FB.FIELD_VP), "field viewport (reference frame %s has no background)" % ref
            else:
                b, src = (GAME_X0, 0, GAME_X1, SCREEN_H), "whole game area (no reference)"
            rmean = ImageStat.Stat(rimg.crop(b)).mean[0] if rimg is not None and b else 0
            refs[ref] = (b, src, rmean)
        b, src, rmean = refs[ref]
        m = frame_metrics(lum(run / "frames" / f["file"]), b, rmean)
        m["file"] = f["file"]
        results.append(m)

    tot = {k: sum(r[k] for r in results) for k in ("black_rows", "black_cols", "spill_rows", "spill_cols")}
    bad = [r for r in results if r["black_rows"] or r["black_cols"] or r["spill_rows"] or r["spill_cols"]]
    frames_ok = bool(results) and not bad
    refs_ok = bool(ref_bg) and all(bg is not None and bg["ok"] for bg in ref_bg.values()) and not mesh_failed
    summary = {
        "run": str(run),
        "frames": len(results),
        "fade_frames": sum(1 for r in results if r["fade"]),
        "bounds": {str(k): {"box": v[0], "from": v[1]} for k, v in refs.items()},
        "totals": tot,
        "failing_frames": len(bad),
        "max_black_rows": max((r["black_rows"] for r in results), default=0),
        "max_spill_rows": max((r["spill_rows"] for r in results), default=0),
        "frames_passed": frames_ok,
        "references": ref_bg,
        "references_passed": refs_ok,
        "mesh_bank_failures": mesh_failed,
        "trace": trace if trace["lines"] else "absent (not a GFX_TRACE build)",
    }
    summary["passed"] = frames_ok and refs_ok and (trace.get("passed", True) if trace["lines"] else True)
    print(json.dumps(summary, indent=1))
    for r in bad[:15]:
        print("FAIL %-28s black rows %3d cols %3d  spill rows %3d %s cols %3d%s" % (
            r["file"], r["black_rows"], r["black_cols"], r["spill_rows"], r["spill_y"] or "", r["spill_cols"],
            "  (fade)" if r["fade"] else ""))
    if len(bad) > 15:
        print("... %d more failing frames" % (len(bad) - 15))
    for ref, bg in ref_bg.items():
        if bg is None:
            print("FAIL bounds sanity: frames without a reference frame (%s): the field bounds cannot be checked" % ref)
        elif not bg["ok"]:
            print("FAIL bounds sanity: reference frame %s has no field background inside the field viewport (%s); "
                  "the frames were measured against the field viewport instead" % (ref, "; ".join(bg["fails"])))
    if mesh_failed:
        print("FAIL cause: " + FB.CAUSE.format(what="; ".join(mesh_failed)))
    if any(bg is None for bg in ref_bg.values()) or not ref_bg:
        ref_label = "MISSING"
    elif not all(bg["ok"] for bg in ref_bg.values()):
        ref_label = "WITHOUT FIELD BACKGROUND"
    else:
        ref_label = "ok" if not mesh_failed else "MESH BANK FAILED"
    print("RESULT %s: %d/%d frames with a bar or spill; references %s; trace %s" % (
        "PASS" if summary["passed"] else "FAIL", len(bad), len(results),
        ref_label,
        ("%d lines, T1 %d T2 %d T3 %d T4 %d" % (trace["lines"], trace["T1_drawn_ne_logic"], trace["T2_out_ne_expect"],
                                                 trace["T3_tiles_miss_vp"], trace["T4_clip_ne_vp"]))
        if trace["lines"] else "absent"))
    if a.sheet:
        sheet(run, frames, results, a.sheet)
    if a.json:
        Path(a.json).write_text(json.dumps({"summary": summary, "frames": results}, indent=1))
    return 0 if summary["passed"] else 1


if __name__ == "__main__":
    sys.exit(main())
