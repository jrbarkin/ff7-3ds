#!/usr/bin/env python3
"""Sites that a SEMCHECK=1 build (or any build's DIV0 hook) logged, grouped across runs and symbolized.

    tools/semcheck_report.py RUNDIR|ff7.log [...] [--elf build/target-semcheck/ff7-3ds.elf] [--json out.json]

Input: the lines port/3ds/sem_check.c writes to ff7.log:
  SEMCHECK <kind> <file>:<line>:<col> <details> pc=<caller>      (SEMCHECK=1 builds; kinds: float-cast-overflow,
                                                                  shift-exponent, divide-by-zero)
  DIV0 pc=<caller>                                                (every build: a division by zero reached libgcc)
These are silent x86-vs-ARM differences: MSVC's _ftol wraps an out-of-range float modulo 2^32 where ARM saturates
(an unsigned conversion of a negative float gives 0), x86 masks a shift count to 5 bits where ARM uses 8, and a
division by zero traps on x86. Each log line is one source site (SEMCHECK) or one caller (DIV0) per run; this tool
merges the runs and prints each site with its count of runs, the first operand values seen, and the function and
file:line of the pc (the return address minus one is looked up in --elf with addr2line in the build container).
Use the ELF of the build that produced the logs; the 3DS loads the code at its linked address.
Exit 1 when any site is found, 0 when none, so it can gate a run. --symbols FILE (lines "0xADDR function file:line")
replaces the addr2line call, for tests (addresses are call sites, the logged pc minus 1).
"""
import argparse
import json
import re
import subprocess
import sys
from pathlib import Path

REPO = Path(__file__).resolve().parent.parent
RX_SEM = re.compile(r"SEMCHECK (?P<kind>[a-z-]+) (?P<loc>\S+?:\d+:\d+) (?P<detail>.*?) pc=(?P<pc>0x[0-9a-fA-F]+|\(nil\))")
RX_DIV0 = re.compile(r"\bDIV0 pc=(?P<pc>0x[0-9a-fA-F]+)")


def norm(path):
    """game/... or port/... part of a source path."""
    path = path.replace("\\", "/")
    for root in ("game/", "port/"):
        i = path.find("/" + root)
        if i >= 0:
            return path[i + 1:]
    return path


def parse(lines, run):
    """(kind, location, detail, pc, run) for each SEMCHECK and DIV0 line."""
    for line in lines:
        m = RX_SEM.search(line)
        if m:
            file, line_no, col = m.group("loc").rsplit(":", 2)
            yield (m.group("kind"), "%s:%s:%s" % (norm(file), line_no, col), m.group("detail"),
                   int(m.group("pc"), 16) if m.group("pc") != "(nil)" else 0, run)
            continue
        m = RX_DIV0.search(line)
        if m:
            yield ("div0", "", "", int(m.group("pc"), 16), run)


def symbolize(pcs, elf=None, symbols=None):
    """{pc: "function file:line"} for the call site of each return address."""
    out = {}
    if symbols:
        table = {}
        for raw in Path(symbols).read_text().splitlines():
            parts = raw.split(None, 1)
            if len(parts) == 2:
                table[int(parts[0], 16)] = parts[1]
        return {pc: table.get(pc - 1, "?") for pc in pcs}  # keyed by the call site, as addr2line is
    pcs = sorted(pcs)
    if not pcs:
        return out
    cmd = "$DEVKITARM/bin/arm-none-eabi-addr2line -f -C -e %s %s" % (
        Path(elf).relative_to(REPO) if Path(elf).is_absolute() and REPO in Path(elf).parents else elf,
        " ".join("0x%x" % (pc - 1) for pc in pcs))  # the return address is the instruction after the call
    res = subprocess.run([str(REPO / "tools/dkp"), "sh", "-c", cmd], cwd=REPO, capture_output=True, text=True)
    rows = res.stdout.splitlines()
    for i, pc in enumerate(pcs):
        fn, loc = (rows[2 * i], rows[2 * i + 1]) if 2 * i + 1 < len(rows) else ("?", "?")
        out[pc] = "%s %s" % (fn, norm(loc))
    return out


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("paths", nargs="+")
    default = REPO / "build/target-semcheck/ff7-3ds.elf"
    ap.add_argument("--elf", default=str(default if default.exists() else REPO / "build/target/ff7-3ds.elf"))
    ap.add_argument("--symbols", help="read 'ADDR function file:line' lines instead of running addr2line")
    ap.add_argument("--json")
    a = ap.parse_args(argv)

    sites = {}
    for arg in a.paths:
        p = Path(arg)
        log = p / "ff7.log" if p.is_dir() else p
        run = log.parent.name if p.is_dir() or log.name == "ff7.log" else log.name
        for kind, loc, detail, pc, r in parse(log.read_text(errors="replace").splitlines(), run):
            key = (kind, loc) if kind != "div0" else (kind, "pc=0x%x" % pc)
            s = sites.setdefault(key, {"kind": kind, "loc": loc, "pcs": set(), "details": [], "runs": []})
            s["pcs"].add(pc)
            if detail and detail not in s["details"]:
                s["details"].append(detail)
            if r not in s["runs"]:
                s["runs"].append(r)

    syms = symbolize({pc for s in sites.values() for pc in s["pcs"] if pc}, a.elf, a.symbols)
    rows = sorted(sites.values(), key=lambda s: (s["kind"], s["loc"], min(s["pcs"])))
    counts = {}
    for s in rows:
        counts[s["kind"]] = counts.get(s["kind"], 0) + 1
    print("%d sites: %s" % (len(rows), ", ".join("%d %s" % (n, k) for k, n in sorted(counts.items())) or "none"))
    for s in rows:
        pcs = sorted(s["pcs"])
        print("%-20s %s %s  [%d run%s: %s]" % (s["kind"], s["loc"] or "(caller)", " ".join("pc=0x%x" % pc for pc in pcs),
                                              len(s["runs"]), "" if len(s["runs"]) == 1 else "s", ", ".join(s["runs"])))
        for pc in pcs:
            if pc:
                print("    at %s" % syms.get(pc, "?"))
        for d in s["details"][:3]:
            print("    %s" % d)
    if a.json:
        Path(a.json).write_text(json.dumps([dict(s, pcs=["0x%x" % pc for pc in sorted(s["pcs"])],
                                                  symbols=[syms.get(pc, "?") for pc in sorted(s["pcs"])]) for s in rows], indent=2))
    return 1 if rows else 0


if __name__ == "__main__":
    sys.exit(main())
