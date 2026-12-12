#!/usr/bin/env python3
"""Prints what a CIA will run as: title, program id, CPU mode, L2 cache and memory modes (from its exheader).

    cia_info.py <file.cia> [--expect release|o3ds]

--expect checks the fields against the release build (program 000400000F7F7300, 804 MHz, L2, 124 MB mode) or the
make O3DS_TEST=1 build (000400000F7F7400, 268 MHz, no L2, Old 3DS layout) and exits 1 on a mismatch. Check a CIA
before sending it to the console: a stale root ff7-3ds.cia once passed as the O3DS test build.
"""
import sys

OLD_MODES = {0: "64MB", 2: "96MB", 3: "80MB", 4: "72MB", 5: "32MB"}
NEW_MODES = {0: "Legacy", 1: "124MB", 2: "178MB", 3: "124MB (dev)"}
EXPECT = {"release": (0x000400000F7F7300, 1, 1, 1), "o3ds": (0x000400000F7F7400, 0, 0, 0)}


def main(argv):
    if len(argv) < 2:
        print(__doc__)
        return 2
    b = open(argv[1], "rb").read()
    p = b.find(b"NCCH")
    if p < 0x100:
        print("cia_info: no NCCH in %s" % argv[1])
        return 2
    exh = p - 0x100 + 0x200  # the NCCH header's magic sits at 0x100; the exheader follows the 0x200-byte header
    aci = exh + 0x200
    pid = int.from_bytes(b[aci:aci + 8], "little")
    f1, f2, f0 = b[aci + 0xC], b[aci + 0xD], b[aci + 0xE]
    l2, fast, new_mode, old_mode = f1 & 1, (f1 >> 1) & 1, f2 & 0xF, (f0 >> 4) & 0xF
    print("title %s  program %016x  cpu %s  L2 %s  memory: Old 3DS %s, New 3DS %s" % (
        b[exh:exh + 8].split(b"\0")[0].decode("ascii", "replace"), pid, "804MHz" if fast else "268MHz",
        "on" if l2 else "off", OLD_MODES.get(old_mode, old_mode), NEW_MODES.get(new_mode, new_mode)))
    if len(argv) >= 4 and argv[2] == "--expect":
        want = EXPECT[argv[3]]
        got = (pid, fast, l2, 1 if new_mode else 0)
        if got != want:
            print("cia_info: MISMATCH for %s: want program %016x fast %d L2 %d new-mode %d" % ((argv[3],) + want))
            return 1
        print("cia_info: matches %s" % argv[3])
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv))
