#!/usr/bin/env python3
"""Deterministic check for tools/prepare_sd.py: boot the game in Azahar with <sd> as sdmc:/3ds/ff7-3ds/
and run tools/scenarios/sdprep_first_field.json (credits, title, NEW GAME, opening movie, md1stin).

  tools/scenarios/sdprep_check.py --sd ~/.local/share/ff7-3ds/sdprep-test [--threedsx ff7-3ds.3dsx]

Needs the Azahar harness setup of docs/testing-azahar.md. A copy of the profile template is made (reflink)
and its sdmc/3ds/ff7-3ds is replaced by a copy-free layout: `data` is a symlink to <sd>/data, so the
prepared output is used in place. Exit 0 when the scenario passes, 1 when it fails. Run it against an
unprepared (empty) folder to see it fail: without data/exe/ff7_en the program stops at start and the scenario
times out.
"""
import argparse
import json
import os
import shutil
import subprocess
import sys
from pathlib import Path

REPO = Path(__file__).resolve().parents[2]
HOME = Path.home() / ".local/share/ff7-3ds"


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    ap.add_argument("--sd", required=True, help="folder that becomes sdmc:/3ds/ff7-3ds/ (has data/)")
    ap.add_argument("--threedsx", default=str(REPO / "ff7-3ds.3dsx"))
    ap.add_argument("--out", help="run output folder (default: runs/sdprep-<name>)")
    ap.add_argument("--template", default=os.environ.get("AZAHAR_PROFILE") or str(HOME / "azahar-profile"))
    a = ap.parse_args()
    sd = Path(a.sd).expanduser().resolve()
    out = Path(a.out or HOME / "runs" / f"sdprep-{sd.name}").expanduser()
    prof = HOME / "run-profiles" / f"sdprep-{sd.name}"
    if prof.exists():
        shutil.rmtree(prof)
    prof.parent.mkdir(parents=True, exist_ok=True)
    subprocess.run(["cp", "-a", "--reflink=auto", a.template, str(prof)], check=True)
    app = prof / "data/azahar-emu/sdmc/3ds/ff7-3ds"
    link = app / "data"
    if link.is_symlink() or link.is_file():
        link.unlink()
    elif link.is_dir():
        shutil.rmtree(link)
    (sd / "data").mkdir(parents=True, exist_ok=True)
    link.symlink_to(sd / "data")
    env = dict(os.environ, AZAHAR_PROFILE=str(prof))
    r = subprocess.run([sys.executable, str(REPO / "tools/azahar_run.py"), "run", a.threedsx, str(out),
                        "--scenario", str(REPO / "tools/scenarios/sdprep_first_field.json")], env=env)
    rep = out / "report.json"
    ok = False
    if rep.exists():
        d = json.loads(rep.read_text())
        ok = bool(d.get("ok"))
        steps = d.get("steps", [])
        print(f"sdprep scenario: {'PASS' if ok else 'FAIL'} ({sum(1 for s in steps if s.get('ok', True))}/"
              f"{len(steps)} steps ok), outputs in {out}")
    else:
        print(f"sdprep scenario: FAIL (no report.json, harness exit {r.returncode})")
    shutil.rmtree(prof, ignore_errors=True)
    return 0 if ok and r.returncode == 0 else 1


if __name__ == "__main__":
    sys.exit(main())
