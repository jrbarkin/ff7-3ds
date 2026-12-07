#!/usr/bin/env python3
"""Compare a port top-screen PNG (400x240) with a PC reference frame (640x480).

The port draws the 4:3 game area pillarboxed at x=40..360 of the 400x240 top screen, so the PC
frame is scaled to 320x240 and compared with that crop.

    tools/frame_compare.py top-001.png pc_ref.png [--out cmp.png] [--grid 4x3]
                           [--ref-crop L,T,R,B] [--json]

Reports PSNR (dB, RGB), a block-wise SSIM-lite (8x8 luma windows), and the same per region.
Writes a side-by-side PNG: PC reference | port | amplified difference.
Exit status is 0 regardless of the numbers; this is a measurement scaffold, not a gate.
Pillow required.
"""
import argparse
import json
import math
import sys

from PIL import Image, ImageChops

GAME_RECT = (40, 0, 360, 240)  # game area inside the 400x240 top screen
GAME_SIZE = (320, 240)


def load_port(path):
    img = Image.open(path).convert("RGB")
    if img.size == (400, 240):
        return img.crop(GAME_RECT)
    if img.size == GAME_SIZE:
        return img
    raise SystemExit("port frame must be 400x240 (top screen) or 320x240, got %dx%d" % img.size)


def load_ref(path, crop=None):
    img = Image.open(path).convert("RGB")
    if crop:
        img = img.crop(crop)  # e.g. strip a window frame from a screen capture
    return img.resize(GAME_SIZE, Image.LANCZOS)


def mse(a, b):
    diff = ImageChops.difference(a, b)
    hist = diff.histogram()
    total = 0
    for ch in range(3):
        for v, n in enumerate(hist[ch * 256:(ch + 1) * 256]):
            total += v * v * n
    return total / (a.width * a.height * 3)


def psnr_from_mse(m):
    return math.inf if m == 0 else 10 * math.log10(255.0 * 255.0 / m)


def ssim_lite(a, b, win=8):
    """Mean SSIM over non-overlapping win x win luma blocks (no Gaussian weighting)."""
    ga, gb = a.convert("L"), b.convert("L")
    pa, pb = list(ga.getdata()), list(gb.getdata())
    w, h = ga.size
    c1, c2 = (0.01 * 255) ** 2, (0.03 * 255) ** 2
    total, n = 0.0, 0
    for by in range(0, h - win + 1, win):
        for bx in range(0, w - win + 1, win):
            xs, ys = [], []
            for y in range(by, by + win):
                row = y * w + bx
                xs += pa[row:row + win]
                ys += pb[row:row + win]
            k = len(xs)
            mx, my = sum(xs) / k, sum(ys) / k
            vx = sum((v - mx) ** 2 for v in xs) / k
            vy = sum((v - my) ** 2 for v in ys) / k
            cv = sum((x - mx) * (y - my) for x, y in zip(xs, ys)) / k
            total += ((2 * mx * my + c1) * (2 * cv + c2)) / ((mx * mx + my * my + c1) * (vx + vy + c2))
            n += 1
    return total / n


def compare(port, ref, grid=(4, 3)):
    gx, gy = grid
    regions = []
    for j in range(gy):
        for i in range(gx):
            box = (i * port.width // gx, j * port.height // gy,
                   (i + 1) * port.width // gx, (j + 1) * port.height // gy)
            pa, pr = port.crop(box), ref.crop(box)
            m = mse(pa, pr)
            regions.append({"col": i, "row": j, "box": box, "mse": round(m, 2),
                            "psnr_db": None if m == 0 else round(psnr_from_mse(m), 2),
                            "ssim_lite": round(ssim_lite(pa, pr, 8) if min(pa.size) >= 8 else 1.0, 4)})
    m = mse(port, ref)
    return {"psnr_db": None if m == 0 else round(psnr_from_mse(m), 2), "mse": round(m, 2),
            "ssim_lite": round(ssim_lite(port, ref), 4), "regions": regions}


def side_by_side(ref, port, path, gain=4):
    diff = ImageChops.difference(ref, port).point(lambda v: min(255, v * gain))
    sheet = Image.new("RGB", (GAME_SIZE[0] * 3 + 8, GAME_SIZE[1]), (40, 40, 40))
    for k, im in enumerate((ref, port, diff)):
        sheet.paste(im, (k * (GAME_SIZE[0] + 4), 0))
    sheet.save(path)


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("port_png")
    ap.add_argument("pc_png")
    ap.add_argument("--out", help="side-by-side PNG (default: <port_png>.cmp.png)")
    ap.add_argument("--grid", default="4x3", help="region grid COLSxROWS (default 4x3)")
    ap.add_argument("--ref-crop", help="L,T,R,B crop of the PC image before scaling")
    ap.add_argument("--json", action="store_true", help="print JSON instead of text")
    a = ap.parse_args(argv)
    grid = tuple(int(v) for v in a.grid.lower().split("x"))
    crop = tuple(int(v) for v in a.ref_crop.split(",")) if a.ref_crop else None
    port, ref = load_port(a.port_png), load_ref(a.pc_png, crop)
    result = compare(port, ref, grid)
    out = a.out or a.port_png.rsplit(".", 1)[0] + ".cmp.png"
    side_by_side(ref, port, out)
    result["side_by_side"] = out
    if a.json:
        print(json.dumps(result, indent=2))
    else:
        print("PSNR %s dB (None = identical)  MSE %.2f  SSIM-lite %.4f" % (result["psnr_db"], result["mse"], result["ssim_lite"]))
        for r in result["regions"]:
            print("  region (%d,%d) %s: PSNR %s dB  SSIM-lite %.4f" % (
                r["col"], r["row"], r["box"], r["psnr_db"], r["ssim_lite"]))
        print("side-by-side:", out)
    return 0


if __name__ == "__main__":
    sys.exit(main())
