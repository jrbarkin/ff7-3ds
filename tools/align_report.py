#!/usr/bin/env python3
"""Which misaligned accesses an ALIGNCHECK=1 run logged would fault on a real 3DS.

    tools/align_report.py RUNDIR|ff7.log [...] [--elf build/target/ff7-3ds.elf] [--json out.json] [--all]

Input: the "ALIGN <file>:<line>:<col> type=... align=... ptr=... kind=..." lines that port/3ds/align_check.c writes
to ff7.log in an ALIGNCHECK=1 build (GCC -fsanitize=alignment). Sites seen in several runs are merged.

The 3DS's ARM11 runs with unaligned support on: a misaligned LDR, STR, LDRH, LDRSH or STRH works. These
instructions raise an alignment fault (Luma: data abort, DFSR 1) on an address not aligned to 4:
VLDR/VSTR, VLDM/VSTM, LDRD/STRD, LDM/STM, LDREX/STREX and SWP. x86 and Azahar fault on none of them.
So each site is looked up in the RELEASE build (--elf, default build/target/ff7-3ds.elf). objdump's line table
gives the instructions GCC emitted for that file:line. A site is
  FAULT  if one of them is in the list above with a base register other than sp or pc (it would crash);
  ok     if they are only plain loads and stores (misaligned, so slow, but they work on hardware);
  absent if the release build has no instructions for that line (folded, or not linked).
A line can hold several accesses, so a FAULT is a strong suspect, not proof: check the disassembly it prints.
Exit 1 when any site is FAULT. The disassembly is cached next to the ELF (<elf>.objdump-dl.txt).
"""
import argparse
import json
import os
import re
import subprocess
import sys
from pathlib import Path

REPO = Path(__file__).resolve().parent.parent
RX_ALIGN = re.compile(r"ALIGN (?P<file>\S+?):(?P<line>\d+):(?P<col>\d+) type=(?P<type>.*?) align=(?P<align>\d+) "
                      r"ptr=(?P<ptr>\S+) kind=(?P<kind>\d+)")
RX_LOC = re.compile(r"^(?P<file>/\S+|[A-Za-z]\S*\.(?:c|cc|cpp|h|hpp)):(?P<line>\d+)(?: \(discriminator \d+\))?$")
RX_INSN = re.compile(r"^\s*(?P<addr>[0-9a-f]+):\s+(?P<mn>[a-z][a-z0-9.]*)\s*(?P<ops>.*)$")
FAULTING = re.compile(r"^(vldr|vstr|vldm\w*|vstm\w*|vpush|vpop|ldrd|strd|ldm\w*|stm\w*|ldrex\w*|strex\w*|swp\w*|pop|push)"
                      r"(eq|ne|cs|cc|hs|lo|mi|pl|vs|vc|hi|ls|ge|lt|gt|le|al)?(\.\w+)?$")
KINDS = {0: "load", 1: "store", 2: "reference", 3: "member access", 4: "member call", 5: "constructor call",
         6: "downcast", 7: "downcast", 8: "upcast", 9: "virtual base", 10: "nonnull binding", 11: "dynamic op"}


def norm(path):
    """game/... or port/... part of a source path."""
    path = path.replace("\\", "/")
    for root in ("game/", "port/"):
        i = path.find("/" + root)
        if i >= 0:
            return path[i + 1:]
        if path.startswith(root):
            return path
    return path


def base_reg(mn, ops):
    if mn.startswith(("push", "pop", "vpush", "vpop")):
        return "sp"
    m = re.search(r"\[\s*(\w+)", ops)  # vldr s0, [r3, #4]  ldrd r0, [r2]
    if m:
        return m.group(1)
    m = re.match(r"\s*(\w+)!?\s*,", ops)  # ldm r3!, {..}  vldmia r0, {..}
    return m.group(1) if m else "?"


def line_table(elf, objdump=None):
    cache = Path(objdump) if objdump else Path(str(elf) + ".objdump-dl.txt")
    if not objdump and (not cache.exists() or cache.stat().st_mtime < elf.stat().st_mtime):
        cmd = "$DEVKITARM/bin/arm-none-eabi-objdump -dl --no-show-raw-insn " + os.path.relpath(elf, REPO)
        with open(cache, "w") as fh:
            subprocess.run([str(REPO / "tools/dkp"), "sh", "-c", cmd], cwd=REPO, stdout=fh, check=True)
    table = {}
    cur = None
    with open(cache, errors="replace") as fh:
        for raw in fh:
            raw = raw.rstrip("\n")
            m = RX_LOC.match(raw)
            if m:
                cur = (norm(m.group("file")), int(m.group("line")))
                continue
            if raw.endswith(">:"):
                cur = None
                continue
            m = RX_INSN.match(raw)
            if m and cur:
                table.setdefault(cur, []).append((m.group("addr"), m.group("mn"), m.group("ops").split(";")[0].split("@")[0].strip()))
    return table


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("paths", nargs="+")
    ap.add_argument("--elf", default=str(REPO / "build/target/ff7-3ds.elf"))
    ap.add_argument("--objdump", help="read this 'objdump -dl' listing instead of disassembling --elf")
    ap.add_argument("--json")
    ap.add_argument("--all", action="store_true", help="also list ok and absent sites")
    a = ap.parse_args(argv)

    sites = {}
    for arg in a.paths:
        p = Path(arg)
        log = p / "ff7.log" if p.is_dir() else p
        for line in log.read_text(errors="replace").splitlines():
            m = RX_ALIGN.search(line)
            if not m:
                continue
            key = (norm(m.group("file")), int(m.group("line")), int(m.group("col")))
            s = sites.setdefault(key, {"file": key[0], "line": key[1], "col": key[2], "type": m.group("type"),
                                       "align": int(m.group("align")), "ptr": m.group("ptr"),
                                       "kind": KINDS.get(int(m.group("kind")), m.group("kind")), "runs": []})
            s["runs"].append(str(log.parent.name))

    table = line_table(Path(a.elf), a.objdump)
    for s in sites.values():
        insns = table.get((s["file"], s["line"]), [])
        bad = [i for i in insns if FAULTING.match(i[1]) and base_reg(i[1], i[2]) not in ("sp", "pc")]
        s["verdict"] = "FAULT" if bad else ("ok" if insns else "absent")
        s["faulting"] = ["%s %s %s" % i for i in bad]
        s["instructions"] = len(insns)

    order = {"FAULT": 0, "absent": 1, "ok": 2}
    rows = sorted(sites.values(), key=lambda s: (order[s["verdict"]], s["file"], s["line"]))
    n = {k: sum(1 for s in rows if s["verdict"] == k) for k in order}
    print("%d misaligned sites: %d FAULT on hardware, %d ok (plain loads/stores), %d absent from the release build" % (
        len(rows), n["FAULT"], n["ok"], n["absent"]))
    for s in rows:
        if s["verdict"] != "FAULT" and not a.all:
            continue
        print("%-6s %s:%d:%d %s %s align=%d ptr=%s" % (s["verdict"], s["file"], s["line"], s["col"], s["kind"],
                                                       s["type"], s["align"], s["ptr"]))
        for f in s["faulting"]:
            print("         " + f)
    if a.json:
        Path(a.json).write_text(json.dumps(rows, indent=2))
    return 1 if n["FAULT"] else 0


if __name__ == "__main__":
    sys.exit(main())
