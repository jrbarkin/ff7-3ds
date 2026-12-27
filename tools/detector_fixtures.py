#!/usr/bin/env python3
"""Regression test of the detectors themselves: builds known to crash a real 3DS must still be flagged.

    tools/detector_fixtures.py [--fixtures DIR] [--only NAME]

tools/detector_fixtures.json lists the fixtures: a .3dsx (by sha256), the scenario that reaches the crash, what the
console did, an optional "elf" (that build's symbols, for scenarios with state steps), and the emulator-log findings that must appear (tools/azahar_log_check.py's kinds: unmapped,
alignfault, critical; any given field must match). The .3dsx files are kept out of git, in --fixtures
(default ~/.local/share/ff7-3ds/fixtures).

Each fixture runs through tools/azahar_run.py in ~/.local/share/ff7-3ds/runs/fixture-<name>, 8 s apart. The runs
use whatever emulator azahar_run picks, normally the strict-alignment build (tools/azahar-strict); alignfault
expectations can only pass on that build. azahar_run's own exit status is ignored, because these runs are
meant to have findings. Exit 1 if a fixture is missing, its checksum differs, or an expected finding is absent.
"""
import argparse
import hashlib
import json
import os
import subprocess
import sys
import time
from pathlib import Path

HERE = Path(__file__).resolve().parent
REPO = HERE.parent
sys.path.insert(0, str(HERE))
import azahar_log_check  # noqa: E402
import azahar_run  # noqa: E402


def matches(finding, exp):
    if finding["kind"] != exp["kind"]:
        return False
    fields = {"what": finding["what"], "addr": finding["addr"], "size": finding["size"], "pc": finding["pc"]}
    for k, v in exp.items():
        if k == "kind":
            continue
        have = fields.get(k)
        if have is None or str(have).lower() != str(v).lower():
            return False
    return True


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--fixtures", default=os.path.expanduser("~/.local/share/ff7-3ds/fixtures"))
    ap.add_argument("--only")
    a = ap.parse_args(argv)
    manifest = json.loads((HERE / "detector_fixtures.json").read_text())
    runs = Path(os.path.expanduser("~/.local/share/ff7-3ds/runs"))
    print("emulator: " + azahar_run.find_validation())
    bad = False
    procs = []
    for fx in manifest:
        if a.only and fx["name"] != a.only:
            continue
        f = Path(a.fixtures) / fx["file"]
        if not f.exists() or hashlib.sha256(f.read_bytes()).hexdigest() != fx["sha256"]:
            print("FAIL %s: %s missing or its sha256 differs (source: %s)" % (fx["name"], f, fx["source"]))
            bad = True
            continue
        out = runs / ("fixture-" + fx["name"])
        if procs:
            time.sleep(8)
        cmd = [sys.executable, str(HERE / "azahar_run.py"), "run", str(f), str(out), "--scenario", str(REPO / fx["scenario"])]
        if fx.get("elf"):  # state steps need this build's symbols, not the worktree's
            cmd += ["--elf", str(Path(a.fixtures) / fx["elf"])]
        log = open(str(out) + ".out", "w")
        procs.append((fx, out, subprocess.Popen(cmd, cwd=REPO, stdout=log, stderr=subprocess.STDOUT)))
    for fx, out, p in procs:
        p.wait()
        try:
            found = azahar_log_check.scan((out / "azahar_log.txt").read_text(errors="replace"))
        except OSError as e:
            print("FAIL %s: no emulator log (%s)" % (fx["name"], e))
            bad = True
            continue
        for exp in fx["expect"]:
            hit = any(matches(g, exp) for g in found)
            bad |= not hit
            print("%s %s: %s" % ("PASS" if hit else "FAIL", fx["name"], json.dumps(exp)))
    return 1 if bad else 0


if __name__ == "__main__":
    sys.exit(main())
