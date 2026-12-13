#!/usr/bin/env python3
"""Generate the CIA's HOME Menu banner, the icon and the banner chime: original art, no game artwork.

    tools/make_banner.py OUTDIR      writes OUTDIR/banner.png (256x128), icon.png (48x48), banner.wav

The picture is the game's own window gradient (a four-corner blend of the default window colours, from the
decomp's g_FieldWindowColours) with plain white text in a built-in 5x7 pixel font (so the output does not depend
on installed fonts and is the same on every machine): FFVII and 3DS on the banner, FF7 on the icon. There is no
logo, ring, cube or game artwork. The sound is a short rising three-note chime. Only Pillow and the standard library are used. tools/readme_media.py imports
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
    "V": ["#...#", "#...#", "#...#", "#...#", ".#.#.", ".#.#.", "..#.."],
    "I": ["#####", "..#..", "..#..", "..#..", "..#..", "..#..", "#####"],
}
WHITE = (255, 255, 255)
SHADOW = (0, 0, 40)
# The game's default window colours, RGB, top-left, top-right, bottom-left, bottom-right: the bytes of
# g_FieldWindowColours in game/src/ff7/src/menu/btlmenu/english/message_window_draw.cpp (the same default the
# companion UI's winColor starts from, port/3ds/ui_state.h).
CORNERS = ((0x00, 0x58, 0xB0), (0x00, 0x00, 0x80), (0x00, 0x00, 0x50), (0x00, 0x00, 0x20))


def gradient(w, h, corners=CORNERS):
    """The four-corner (bilinear) window gradient."""
    tl, tr, bl, br = corners
    img = Image.new("RGB", (w, h))
    px = img.load()
    for y in range(h):
        v = y / max(h - 1, 1)
        for x in range(w):
            u = x / max(w - 1, 1)
            px[x, y] = tuple(round((tl[i] * (1 - u) + tr[i] * u) * (1 - v) + (bl[i] * (1 - u) + br[i] * u) * v)
                             for i in range(3))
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


def draw_centered(d, w, y, text, scale):
    draw_text(d, (w - text_width(text, scale)) // 2, y, text, scale, WHITE, shadow=SHADOW)


def draw_banner(w=256, h=128):
    """The banner: the window gradient with "FFVII" and a smaller "3DS" below it, in white."""
    img = gradient(w, h)
    d = ImageDraw.Draw(img)
    draw_centered(d, w, 20, "FFVII", 7)
    draw_centered(d, w, 20 + 7 * 7 + 14, "3DS", 4)
    return img


def draw_icon(size=48):
    """The icon: the window gradient with "FF7" in white."""
    img = gradient(size, size)
    d = ImageDraw.Draw(img)
    draw_centered(d, size, (size - 14) // 2 - 2, "FF7", 2)
    draw_centered(d, size, (size - 14) // 2 + 14, "3DS", 1)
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
