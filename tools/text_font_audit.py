#!/usr/bin/env python3
"""List the font glyphs that are wider than their advance, from the game data.

Usage: tools/text_font_audit.py [DATA_DIR]   (default ~/.local/share/ff7-3ds/sd-data, the Steam Edition
       ff7/workingdir/data tree: lang-en/kernel/window.bin and menu/menu_us.lgp)

The 2x text (Menu_DrawMessageText2x, Menu_DrawFontGlyph2x) draws every glyph of the base page as a
24-pixel quad and moves the pen by the glyph's window.bin metric (section 2 of kernel/window.bin: bits
7..5 lead, bits 4..0 width): x2 outside the menu module, where the atlases are usfont_a_l/usfont_b_l,
and (int)(metric * 1.6666666) with x87 truncation inside it, where they are usfont_a_h/usfont_b_h
(Menu_LoadFontAndWindowTextures(hiRes)). A glyph whose image reaches past its advance draws over the
next glyph. For each atlas the script prints the histogram of overhang (last ink column + 1 - advance;
white ink only for the menu atlases, white and shadow for the field ones) and the glyphs with a positive
overhang. PortMenuGlyphQuadWidth2x (game/src/ff7/src/menu/btlmenu/english/menu_text_primitives.cpp)
narrows the letters among them (M W m w), as the PC Steam Edition does.
"""
import collections
import gzip
import os
import struct
import sys

CHARS = " !\"#$%&'()*+,-./0123456789:;<=>?@ABCDEFGHIJKLMNOPQRSTUVWXYZ[\\]^_`abcdefghijklmnopqrstuvwxyz{|}~"


def window_bin_metrics(path):
    d = open(path, "rb").read()
    off, sections = 0, []
    while off + 6 <= len(d):
        clen = struct.unpack_from("<H", d, off)[0]
        sections.append(gzip.decompress(d[off + 6:off + 6 + clen]))
        off += 6 + clen
    return sections[2]


def lgp_file(path, name):
    d = open(path, "rb").read()
    n = struct.unpack_from("<I", d, 12)[0]
    for i in range(n):
        e = 16 + i * 27
        if d[e:e + 20].split(b"\0")[0].decode() == name:
            off = struct.unpack_from("<I", d, e + 20)[0]
            ln = struct.unpack_from("<I", d, off + 20)[0]
            return d[off + 24:off + 24 + ln]
    raise KeyError(name)


def tex_indices(data):
    """8-bit FF7 .tex: 0xEC header, palette, then one index per pixel. Index 3 is the white of the font,
    1 its shadow, 0 transparent."""
    u = lambda o: struct.unpack_from("<I", data, o)[0]
    w, h, haspal, palsize = u(0x3C), u(0x40), u(0x4C), u(0x58)
    off = 0xEC + (palsize * 4 if haspal else 0)
    return w, data[off:off + w * h]


def audit(metrics, atlas_a, atlas_b, advance, white_only):
    hist, wide = collections.Counter(), []
    for c in range(0xE7):
        ax, ay = (c % 21) * 24, (c // 21) * 24
        px, cw = atlas_a, 24
        if ax > 240:
            px, ax = atlas_b, ax - 256
        elif ax == 240:
            cw = 16
        if ay + 24 > 256:
            continue
        ink = (3,) if white_only else (1, 3)
        cols = [x for x in range(cw) if any(px[(ay + y) * 256 + ax + x] in ink for y in range(24))]
        if not cols:
            continue
        m = metrics[c]
        lead, adv = advance(m >> 5), advance(m >> 5) + advance(m & 31)
        over = lead + max(cols) + 1 - adv
        hist[over] += 1
        if over > 0:
            wide.append((c, over))
    return hist, wide


def main():
    data = sys.argv[1] if len(sys.argv) > 1 else os.path.expanduser("~/.local/share/ff7-3ds/sd-data")
    metrics = window_bin_metrics(os.path.join(data, "lang-en/kernel/window.bin"))
    lgp = os.path.join(data, "menu/menu_us.lgp")
    k = struct.unpack("<f", struct.pack("<f", 1.6666666))[0]
    for variant, adv, white_only, what in (("l", lambda v: v * 2, False, "field/battle, x2 advances, white+shadow"),
                                           ("h", lambda v: int(v * k), True, "menu module, x1.667 advances, white")):
        a = tex_indices(lgp_file(lgp, "usfont_a_%s.tex" % variant))[1]
        b = tex_indices(lgp_file(lgp, "usfont_b_%s.tex" % variant))[1]
        hist, wide = audit(metrics, a, b, adv, white_only)
        print("usfont_*_%s (%s): overhang histogram %s" % (variant, what, sorted(hist.items())))
        print("  wider than their advance: %s" % ", ".join(
            "0x%02X %s +%d" % (c, repr(CHARS[c]) if c < len(CHARS) else "(symbol)", o) for c, o in wide))
    return 0


if __name__ == "__main__":
    sys.exit(main())
