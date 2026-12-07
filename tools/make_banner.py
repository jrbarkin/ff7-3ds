#!/usr/bin/env python3
"""Generate the CIA's HOME Menu banner, the icon and the banner chime: original art, no game artwork.

    tools/make_banner.py OUTDIR      writes OUTDIR/banner.png (256x128), icon.png (48x48), banner.wav

The picture is the text FF7-3DS in a built-in 5x7 pixel font (so the output does not depend on installed fonts
and is the same on every machine) over a dusk gradient, with a green ring and a wireframe cube. The sound is a
short rising three-note chime. Only Pillow and the standard library are used. tools/readme_media.py imports
draw_banner() for the README banner. The approach (a generated banner image and chime fed to bannertool) follows
maurizi/ff9-3ds (GPL-3.0), see docs/provenance.md.
"""
import math
import os
import struct
import sys
import wave

from PIL import Image, ImageDraw

GLYPHS = {
    "F": ["#####", "#....", "#....", "####.", "#....", "#....", "#...."],
    "7": ["#####", "....#", "...#.", "..#..", ".#...", ".#...", ".#..."],
    "3": ["####.", "....#", "....#", ".###.", "....#", "....#", "####."],
    "D": ["####.", "#...#", "#...#", "#...#", "#...#", "#...#", "####."],
    "S": [".####", "#....", "#....", ".###.", "....#", "....#", "####."],
    "-": [".....", ".....", ".....", "#####", ".....", ".....", "....."],
}
TEXT = "FF7-3DS"
GREEN = (120, 240, 170)
GREEN_DIM = (40, 120, 90)
WHITE = (238, 244, 250)


def gradient(w, h, top=(10, 16, 42), bottom=(34, 60, 96)):
    img = Image.new("RGB", (w, h))
    d = ImageDraw.Draw(img)
    for y in range(h):
        t = y / max(h - 1, 1)
        d.line((0, y, w, y), fill=tuple(int(a + (b - a) * t) for a, b in zip(top, bottom)))
    return img


def draw_text(d, x, y, text, scale, fill, shadow=None):
    """Draw `text` in the pixel font with its top left at (x, y); returns the drawn width."""
    cx = x
    for ch in text:
        for r, row in enumerate(GLYPHS[ch]):
            for c, bit in enumerate(row):
                if bit == "#":
                    if shadow:
                        d.rectangle((cx + c * scale + scale, y + r * scale + scale,
                                     cx + c * scale + 2 * scale - 1, y + r * scale + 2 * scale - 1), fill=shadow)
                    d.rectangle((cx + c * scale, y + r * scale, cx + (c + 1) * scale - 1, y + (r + 1) * scale - 1),
                                fill=fill)
        cx += 6 * scale
    return cx - x - scale


def text_width(text, scale):
    return len(text) * 6 * scale - scale


def draw_cube(d, cx, cy, s, color, width=1):
    """A wireframe cube (isometric-ish), size s."""
    dx, dy = s * 0.45, s * 0.35
    front = [(cx - s / 2, cy - s / 2 + dy / 2), (cx + s / 2, cy - s / 2 + dy / 2),
             (cx + s / 2, cy + s / 2 + dy / 2), (cx - s / 2, cy + s / 2 + dy / 2)]
    back = [(x + dx, y - dy) for x, y in front]
    for pts in (front, back):
        d.line(pts + [pts[0]], fill=color, width=width)
    for a, b in zip(front, back):
        d.line([a, b], fill=color, width=width)


def draw_ring(d, cx, cy, r, color, width):
    d.ellipse((cx - r, cy - r, cx + r, cy + r), outline=color, width=width)


def draw_banner(w=256, h=128):
    """The banner: gradient, stars, a ring and cube on the left, the title text on the right."""
    img = gradient(w, h)
    d = ImageDraw.Draw(img)
    for i in range(40):  # deterministic stars
        x, y = (i * 97 + 31) % w, (i * 53 + 11) % (h - 20)
        d.point((x, y), fill=(120 + (i * 7) % 100,) * 3)
    ring_r = int(h * 0.30)
    cx, cy = int(h * 0.50), h // 2
    draw_ring(d, cx, cy, ring_r + 3, GREEN_DIM, 1)
    draw_ring(d, cx, cy, ring_r, GREEN, 3)
    draw_cube(d, cx, cy, int(ring_r * 0.9), WHITE, 1)
    scale = max(2, (w - h - 12) // text_width(TEXT, 1))
    scale = min(scale, 4)
    tw = text_width(TEXT, scale)
    tx = h + (w - h - tw) // 2
    ty = h // 2 - 7 * scale // 2 - 4
    draw_text(d, tx, ty, TEXT, scale, WHITE, shadow=(8, 12, 30))
    sub = "NATIVE 3DS PORT"
    sub_scale = 1
    d.text((tx + max(0, (tw - len(sub) * 6) // 2), ty + 7 * scale + 8), sub, fill=GREEN)
    return img


def draw_icon(size=48):
    img = gradient(size, size, (10, 16, 42), (30, 70, 90))
    d = ImageDraw.Draw(img)
    c = size // 2
    draw_ring(d, c, c - 4, 15, GREEN, 2)
    draw_cube(d, c, c - 4, 13, WHITE, 1)
    tw = text_width("FF7", 2)
    draw_text(d, (size - tw) // 2, size - 17, "FF7", 2, WHITE, shadow=(8, 12, 30))
    return img


def write_chime(path):
    rate = 32728  # what the HOME Menu's banner sound expects
    frames = bytearray()
    notes = [(523.25, 0.0), (659.25, 0.18), (783.99, 0.36)]
    for i in range(int(rate * 1.4)):
        t = i / rate
        v = 0.0
        for f, start in notes:
            if t >= start:
                v += math.sin(2 * math.pi * f * (t - start)) * math.exp(-3.0 * (t - start))
        v /= 2.2
        s = int(max(-1.0, min(1.0, v)) * 12000)
        frames += struct.pack("<hh", s, s)  # stereo: a one-channel sound plays as a row of beeps
    with wave.open(path, "wb") as w:
        w.setnchannels(2)
        w.setsampwidth(2)
        w.setframerate(rate)
        w.writeframes(bytes(frames))


def main(argv):
    if len(argv) != 1:
        print(__doc__)
        return 2
    out = argv[0]
    os.makedirs(out, exist_ok=True)
    draw_banner().save(os.path.join(out, "banner.png"))
    draw_icon().save(os.path.join(out, "icon.png"))
    write_chime(os.path.join(out, "banner.wav"))
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
