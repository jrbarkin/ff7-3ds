#!/usr/bin/env python3
"""Deterministic check of Azahar's own log for things that crash a real 3DS but not the emulator.

    tools/azahar_log_check.py RUNDIR|azahar_log.txt [...] [--json out.json]

A RUNDIR is a tools/azahar_run.py output folder; its azahar_log.txt is read. Fails (exit 1) on:

  unmapped    "unmapped Read8/16/32/64 @ ...", "unmapped Write... @ ...", "unmapped ReadBlock/WriteBlock @ ...".
              Azahar logs these and goes on, reading zeros. On hardware they are fatal. An unmapped load or
              store in the game is a data abort in ff7-3ds. A ReadBlock/WriteBlock is usually a service (FS,
              GSP, DSP) mapping a buffer the game passed it: the kernel panics inside that service's process.
              Observed: the alpha.2 CIA panicked a New 3DS at boot inside "fs" (Luma ARM11 prefetch abort).
              Pfile_WriteBinaryEx wrote 4 bytes of polygonColors from NULL through pfd_write, and every
              Azahar run had logged 32 "unmapped ReadBlock @ 0x00000000" lines for it. The fix is in
              port/3ds/file_fdcache.c.
  alignfault  "ALIGNFAULT pc=... addr=... size=... kind=...", written only by the strict-alignment build
              (tools/azahar-strict). That build logs an instruction that would raise an ARM11 alignment fault
              (VLDR/VSTR, LDM/STM, LDRD/STRD, LDREX/STREX, SWP on a misaligned address), once per pc. This is what
              crashed the battle start and Braver on hardware.
  critical    any "<Critical>" line (Azahar's fatal class: unhandled exceptions, svcBreak, kernel errors).

Each finding is grouped by kind, address, size and guest PC, with its count and first time. Symbolize a PC with
tools/dkp sh -c '$DEVKITARM/bin/arm-none-eabi-addr2line -fipCe build/target/ff7-3ds.elf 0x<pc>'.
"""
import argparse
import json
import re
import sys
from collections import OrderedDict
from pathlib import Path

RX_TIME = re.compile(r"^\[\s*([0-9.]+)\]")
RX_UNMAPPED = re.compile(r"unmapped (?P<op>(?:Read|Write)\w*) @ (?P<addr>0x[0-9a-fA-F]+)"
                         r"(?: \(start address = (?P<start>0x[0-9a-fA-F]+), size = (?P<size>\d+)\))?"
                         r"(?: at PC (?P<pc>0x[0-9a-fA-F]+))?")
RX_ALIGN = re.compile(r"ALIGNFAULT pc=(?P<pc>0x[0-9a-fA-F]+) addr=(?P<addr>0x[0-9a-fA-F]+) size=(?P<size>\d+) "
                      r"kind=(?P<kind>\w+)")
RX_CRITICAL = re.compile(r"<Critical>\s*(?P<msg>.*)$")


def log_path(arg):
    p = Path(arg)
    return p / "azahar_log.txt" if p.is_dir() else p


def scan(text):
    groups = OrderedDict()
    for line in text.splitlines():
        t = RX_TIME.match(line)
        t = float(t.group(1)) if t else None
        m = RX_UNMAPPED.search(line)
        a = RX_ALIGN.search(line)
        if m:
            key = ("unmapped", m.group("op"), m.group("start") or m.group("addr"), m.group("size"), m.group("pc"))
        elif a:
            key = ("alignfault", a.group("kind"), a.group("addr"), a.group("size"), a.group("pc"))
        else:
            c = RX_CRITICAL.search(line)
            if not c:
                continue
            msg = re.sub(r"0x[0-9a-fA-F]+", "0x?", c.group("msg"))
            key = ("critical", msg, None, None, None)
        g = groups.get(key)
        if g is None:
            g = groups[key] = {"kind": key[0], "what": key[1], "addr": key[2], "size": key[3], "pc": key[4],
                               "count": 0, "first_s": t, "example": line.strip()}
        g["count"] += 1
    return list(groups.values())


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("paths", nargs="+")
    ap.add_argument("--json")
    a = ap.parse_args(argv)
    results = []
    bad = False
    for arg in a.paths:
        p = log_path(arg)
        try:
            text = p.read_text(errors="replace")
        except OSError as e:
            print("FAIL %s: %s" % (p, e))
            results.append({"log": str(p), "ok": False, "error": str(e)})
            bad = True
            continue
        found = scan(text)
        ok = not found
        bad |= not ok
        results.append({"log": str(p), "ok": ok, "findings": found})
        print(("PASS " if ok else "FAIL ") + str(p) + ("" if ok else " (%d kinds, %d lines)" % (
            len(found), sum(f["count"] for f in found))))
        for f in found:
            print("  %5dx %-8s %-10s addr=%s size=%s pc=%s first=%ss" % (
                f["count"], f["kind"], f["what"][:60], f["addr"], f["size"], f["pc"], f["first_s"]))
    if a.json:
        Path(a.json).write_text(json.dumps(results, indent=2))
    return 1 if bad else 0


if __name__ == "__main__":
    sys.exit(main())
