#!/usr/bin/env python3
"""Check an aligntest.3dsx run on the ALIGNFAULT (strict) Azahar build.

Usage: check_selftest.py <run dir>   (the folder tools/azahar_run.py wrote; reads azahar_log.txt)

PASS when every expect=FAULT case has an ALIGNFAULT line with the same pc and addr (and the
expected size/kind), no expect=OK case has one, and no other ALIGNFAULT line appears.
The case table is fixed (from aligntest.elf); ALIGNTEST lines in the log, when present, are
cross-checked against it. Exit status 0 = PASS, 1 = FAIL.
"""
import re
import sys
from pathlib import Path

# name, expect, pc, addr, size, kind  (size/kind as the patch reports them)
CASES = [
    ("ldr", "OK", 0x00100464, 0x0800C142, None, None),
    ("str", "OK", 0x00100470, 0x0800C142, None, None),
    ("ldrh", "OK", 0x0010047C, 0x0800C143, None, None),
    ("strh", "OK", 0x00100488, 0x0800C143, None, None),
    ("ldrsh", "OK", 0x00100494, 0x0800C143, None, None),
    ("ldrd", "FAULT", 0x001004A0, 0x0800C142, 4, "ldrd"),
    ("strd", "FAULT", 0x001004AC, 0x0800C142, 4, "strd"),
    ("ldm", "FAULT", 0x001004B8, 0x0800C142, 4, "ldm"),
    ("stm", "FAULT", 0x001004C4, 0x0800C142, 4, "stm"),
    ("vldr_s", "FAULT", 0x001004D0, 0x0800C142, 4, "vldr"),
    ("vstr_s", "FAULT", 0x001004DC, 0x0800C142, 4, "vstr"),
    ("vldr_d", "FAULT", 0x001004E8, 0x0800C142, 4, "vldr"),
    ("vstr_d", "FAULT", 0x001004F4, 0x0800C142, 4, "vstr"),
    ("vldm", "FAULT", 0x00100500, 0x0800C142, 4, "vldm"),
    ("vstm", "FAULT", 0x0010050C, 0x0800C142, 4, "vstm"),
    ("ldrex", "FAULT", 0x00100518, 0x0800C142, 4, "ldrex"),
    ("strex", "FAULT", 0x00100524, 0x0800C142, 4, "strex"),
    ("ldrexd", "FAULT", 0x00100530, 0x0800C144, 8, "ldrexd"),
    ("strexd", "FAULT", 0x0010053C, 0x0800C144, 8, "strexd"),
    ("ldrexh", "FAULT", 0x00100548, 0x0800C141, 2, "ldrexh"),
]

FAULT_RE = re.compile(r"ALIGNFAULT pc=0x([0-9A-Fa-f]{8}) addr=0x([0-9A-Fa-f]{8}) size=(\d+) kind=(\w+)")
TEST_RE = re.compile(r"ALIGNTEST (\w+) expect=(\w+) pc=0x([0-9a-fA-F]+) addr=0x([0-9a-fA-F]+)")


def main() -> int:
    log = Path(sys.argv[1]) / "azahar_log.txt"
    text = log.read_text(errors="replace")
    faults = {}
    for m in FAULT_RE.finditer(text):
        pc = int(m.group(1), 16)
        if pc in faults:
            print(f"FAIL: pc 0x{pc:08X} logged twice (the patch logs each pc once)")
            return 1
        faults[pc] = (int(m.group(2), 16), int(m.group(3)), m.group(4))
    problems = []
    by_name = {c[0]: c for c in CASES}
    for m in TEST_RE.finditer(text):  # cross-check the table against what the program says
        name, expect, pc, addr = m.group(1), m.group(2), int(m.group(3), 16), int(m.group(4), 16)
        if name in by_name and by_name[name][1:4] != (expect, pc, addr):
            problems.append(f"case table mismatch for {name}: log says {expect} 0x{pc:08X} 0x{addr:08X}")
    for name, expect, pc, addr, size, kind in CASES:
        got = faults.pop(pc, None)
        if expect == "OK":
            status = "ok (no ALIGNFAULT)" if got is None else f"WRONG: ALIGNFAULT {got}"
            if got is not None:
                problems.append(f"{name}: expect=OK but logged {got}")
        else:
            if got is None:
                status = "WRONG: no ALIGNFAULT"
                problems.append(f"{name}: expect=FAULT but no ALIGNFAULT line")
            elif got != (addr, size, kind):
                status = f"WRONG: {got}"
                problems.append(f"{name}: expected addr=0x{addr:08X} size={size} kind={kind}, got {got}")
            else:
                status = f"ok (ALIGNFAULT addr=0x{addr:08X} size={size} kind={kind})"
        print(f"{name:7s} expect={expect:5s} pc=0x{pc:08X}: {status}")
    for pc, got in faults.items():
        problems.append(f"unexpected ALIGNFAULT pc=0x{pc:08X} {got}")
    for p in problems:
        print("PROBLEM:", p)
    print("RESULT:", "PASS" if not problems else "FAIL")
    return 0 if not problems else 1


if __name__ == "__main__":
    sys.exit(main())
