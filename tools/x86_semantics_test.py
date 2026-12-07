#!/usr/bin/env python3
"""Host test: port/include/x86_semantics.h and the decomp sites that use it give the PC's x86 results, with no
undefined shift.

    tools/x86_semantics_test.py [--source game/src/ff7/src/battle/battle3d/amptoanm.cpp] [--keep DIR]

The battle animation bit reader (amptoanm.cpp: BattleModel_ReadSignedBits and BattleModel_DecodeAnimFrame) shifts
by 32 - count and by the header's `shift` byte. A one-frame placeholder entry (a 4-byte body; 707 of them in
battle.lgp's *DA banks) has no shift byte, so the reader takes the next entry's bone count (1..49) as the shift
and the shift count reaches 32..255. x86 SHL/SAR use a count modulo 32 (the PC code at 0x005e7cc7 and 0x005e7cd7
is `shl edx, cl` / `sar eax, cl`); in C the shift is undefined, and SEMCHECK=1 builds logged it in every battle.

This tool copies those functions out of the source file (so it tests the real code), compiles them with the host
g++ in the devkitPro container (tools/dkp) under -fsanitize=shift-exponent with no recovery, runs them on:
  1. X86_Shl32 / X86_Sar32 over counts -300..300 and a set of values;
  2. BattleModel_ReadSignedBits for every count from -243 (shift byte 255) to 32, at several bit positions;
  3. BattleModel_DecodeAnimFrame's first frame of a placeholder entry (body 30 1a 00 00, the next entry's header
     after it) for every shift byte 0..255,
and compares every value with a Python model of the x86 code. Exit 0 when all agree, 1 on any difference or a
sanitizer report (the code before the fix stops at its first count <= 0: "shift exponent 275 is too large").
--source runs it on another copy of amptoanm.cpp, e.g. `git show HEAD~1:<path> > /tmp/old.cpp`.
"""
import argparse
import re
import subprocess
import sys
import tempfile
from pathlib import Path

REPO = Path(__file__).resolve().parent.parent
SOURCE = "game/src/ff7/src/battle/battle3d/amptoanm.cpp"
FUNCS = ("BattleModel_ReadSignedBits", "BattleModel_ReadSignedDeltaFromBitstream",
         "BattleModel_ReadAngleDeltaFromBitstream", "BattleModel_DecodeAnimFrame")
STRUCTS = (("game/include/ff7/types/battle_actors.h", "Battle3dAnimAngles"),
           ("game/include/ff7/types/battle.h", "BattleModelAnimBank"))
VALUES = (0, 1, -1, 5, -5, 0x7FF, -0x800, 0x12345678, -0x12345678, 0x7FFFFFFF, -0x80000000)
STREAM = bytes([0xA5, 0x3C, 0xF0, 0x0F, 0x96, 0x69, 0xFF, 0x00, 0x81, 0x7E, 0x55, 0xAA] * 8)


def s32(v):
    v &= 0xFFFFFFFF
    return v - (1 << 32) if v & 0x80000000 else v


def s16(v):
    v &= 0xFFFF
    return v - (1 << 16) if v & 0x8000 else v


def shl(v, n):
    """x86 SHL r32, cl."""
    return s32(v << (n & 31))


def sar(v, n):
    """x86 SAR r32, cl."""
    return s32(v) >> (n & 31)


def read_bits(buf, pos, count):
    """BattleModel_ReadSignedBits as the PC computes it: (value, new bit position)."""
    value = 0
    for _ in range(max(count, 0)):
        value = s32(value << 1)
        if buf[pos // 8] & (1 << (7 - (pos & 7))):
            value += 1
        pos += 1
    return sar(shl(value, 32 - count), 32 - count), pos


def placeholder(shift, bones):
    """A one-frame placeholder entry (the 4-byte body 30 1a 00 00) followed by a next-entry header whose bone
    count's low byte is `shift`, as in battle.lgp, then the STREAM bytes (what lies beyond)."""
    return bytes([0x30, 0x1A, 0x00, 0x00, shift, 0, 0, 0, 1, 0, 0, 0]) + STREAM


def decode_first_frame(entry, bones):
    """BattleModel_DecodeAnimFrame(startBit 0) on the PC: accum A..C, per bone (deltaX..Z, angleX..Z), return."""
    byte_limit = entry[2] | entry[3] << 8
    shift = entry[4]
    stream = entry[5:]
    pos = 0
    acc = []
    for _ in range(3):
        v, pos = read_bits(stream, pos, 16)
        acc.append(s16(v))
    rows = []
    for _ in range(bones):
        d = []
        for _ in range(3):
            v, pos = read_bits(stream, pos, 12 - shift)
            d.append(s16(shl(v, shift)))
        rows.append(d + [x + 0x1000 if x < 0 else x for x in d])
    ret = 0 if (((pos + 7) // 8) & 0xFFFF) >= byte_limit else pos
    return acc, rows, ret


def extract(text, name, kind):
    """The source text of function or typedef struct `name`."""
    if kind == "func":
        m = re.search(r"^[^\n]*\b%s\s*\([^)]*\)\s*\n\{" % re.escape(name), text, re.M)
    else:
        m = re.search(r"^typedef struct %s \{" % re.escape(name), text, re.M)
    if not m:
        raise SystemExit("x86_semantics_test: %s not found" % name)
    depth, i = 0, text.index("{", m.start())
    while True:
        depth += {"{": 1, "}": -1}.get(text[i], 0)
        i += 1
        if depth == 0:
            break
    end = text.index(";", i) + 1 if kind == "struct" else i
    return text[m.start():end]


def harness(source_text):
    parts = ['#include <stdio.h>', '#include <string.h>', '#include "x86_semantics.h"', '#define __cdecl']
    for header, name in STRUCTS:
        parts.append(extract((REPO / header).read_text(), name, "struct"))
    parts.append('extern "C" {')
    parts += ["int BattleModel_ReadSignedBits(BattleModelAnimBank *, int *, int);",
              "short BattleModel_ReadSignedDeltaFromBitstream(BattleModelAnimBank *, int *);",
              "short BattleModel_ReadAngleDeltaFromBitstream(BattleModelAnimBank *, int *, int);"]
    for f in FUNCS:
        parts.append(extract(source_text, f, "func"))
    parts.append("}")
    stream = ",".join("0x%02x" % b for b in STREAM)
    vals = ",".join("(int)0x%08xu" % (v & 0xFFFFFFFF) for v in VALUES)
    parts.append(r"""
static unsigned char g_stream[] = {%s};
static const int g_vals[] = {%s};
int main(void)
{
    unsigned i;
    int n, pos, start, shift, b;
    for (i = 0; i < sizeof g_vals / sizeof g_vals[0]; i++)
        for (n = -300; n <= 300; n++)
            printf("SHL %%d %%d %%d\nSAR %%d %%d %%d\n", g_vals[i], n, X86_Shl32(g_vals[i], n), g_vals[i], n, X86_Sar32(g_vals[i], n));
    for (start = 0; start < 13; start += 3)
        for (n = -243; n <= 32; n++) {
            pos = start;
            int v = BattleModel_ReadSignedBits((BattleModelAnimBank *)g_stream, &pos, n);
            printf("RSB %%d %%d %%d %%d\n", start, n, v, pos);
        }
    for (shift = 0; shift < 256; shift++) {
        static unsigned char entry[12 + sizeof g_stream];
        static Battle3dAnimAngles frame[4];
        unsigned char hdr[12] = {0x30, 0x1a, 0x00, 0x00, (unsigned char)shift, 0, 0, 0, 1, 0, 0, 0};
        memcpy(entry, hdr, 12);
        memcpy(entry + 12, g_stream, sizeof g_stream);
        memset(frame, 0, sizeof frame);
        int ret = BattleModel_DecodeAnimFrame(frame, 4, 0, (BattleModelAnimBank *)entry);
        printf("DAF %%d acc %%d %%d %%d ret %%d", shift, frame[0].accumA, frame[0].accumB, frame[0].accumC, ret);
        for (b = 0; b < 4; b++)
            printf(" | %%d %%d %%d %%d %%d %%d", frame[b].deltaX, frame[b].deltaY, frame[b].deltaZ, frame[b].angleX, frame[b].angleY, frame[b].angleZ);
        printf("\n");
    }
    return 0;
}
""" % (stream, vals))
    return "\n".join(parts) + "\n"


def expected():
    out = []
    for v in VALUES:
        v = s32(v)
        for n in range(-300, 301):
            out.append("SHL %d %d %d" % (v, n, shl(v, n)))
            out.append("SAR %d %d %d" % (v, n, sar(v, n)))
    for start in range(0, 13, 3):
        for n in range(-243, 33):
            v, pos = read_bits(STREAM, start, n)
            out.append("RSB %d %d %d %d" % (start, n, v, pos))
    for shift in range(256):
        acc, rows, ret = decode_first_frame(placeholder(shift, 4), 4)
        out.append("DAF %d acc %d %d %d ret %d" % (shift, acc[0], acc[1], acc[2], ret)
                   + "".join(" | " + " ".join(str(x) for x in r) for r in rows))
    return out


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--source", default=str(REPO / SOURCE), help="amptoanm.cpp to test (default: the repo's)")
    ap.add_argument("--keep", help="also write the generated harness and its output to this directory")
    a = ap.parse_args(argv)
    src = harness(Path(a.source).read_text())
    with tempfile.TemporaryDirectory(dir=REPO / "build" if (REPO / "build").is_dir() else None) as tmp:
        tmp = Path(tmp)
        (tmp / "t.cpp").write_text(src)
        rel = tmp.relative_to(REPO) if REPO in tmp.parents else tmp
        cmd = ("g++ -O2 -std=gnu++98 -fpermissive -w -fwrapv -Iport/include -fsanitize=shift-exponent "
               "-fno-sanitize-recover=all %s/t.cpp -o %s/t && %s/t" % (rel, rel, rel))
        res = subprocess.run([str(REPO / "tools/dkp"), "sh", "-c", cmd], cwd=REPO, capture_output=True, text=True)
        if a.keep:
            Path(a.keep).mkdir(parents=True, exist_ok=True)
            (Path(a.keep) / "t.cpp").write_text(src)
            (Path(a.keep) / "out.txt").write_text(res.stdout + res.stderr)
    got = res.stdout.splitlines()
    want = expected()
    bad = [(w, g) for w, g in zip(want, got if res.returncode == 0 else got[:-1]) if w != g]
    if res.returncode != 0:
        print("FAIL: the harness exited with %d after %d of %d lines" % (res.returncode, len(got), len(want)))
    for line in res.stderr.splitlines():
        if "runtime error" in line or "error:" in line:
            print("FAIL: %s" % line.strip())
    for w, g in bad[:10]:
        print("FAIL: want %s\n      got  %s" % (w, g))
    ok = res.returncode == 0 and not bad and len(got) == len(want)
    if res.returncode == 0 and len(got) != len(want):
        print("FAIL: %d lines, want %d" % (len(got), len(want)))
    print("x86_semantics_test: %s (%d values compared)" % ("ok" if ok else "FAILED", len(want)))
    return 0 if ok else 1


if __name__ == "__main__":
    sys.exit(main())
