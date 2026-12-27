#!/usr/bin/env python3
"""Install ff7-3ds.cia into Azahar and run a scenario on the installed title.

    tools/ci_cia_azahar.py ff7-3ds.cia OUTDIR [--scenario tools/scenarios/to_first_field.json]

Azahar refuses to run a CIA directly ("Before using this CIA, you must install it"), so this does what a player
would: starts Azahar on the CIA, clicks Yes on that question (Xvfb and XTest, through tools/azahar_run.py), lets it
install, then starts a second run from the profile that now holds the installed title, with the title's
content (.app) file as the program, and plays the scenario on it. The game data comes from the same Azahar profile
as every other run (docs/testing-azahar.md). Exit 0 when the scenario passed. Not part of CI: it needs the game data.
"""
import argparse
import glob
import json
import os
import shutil
import sys
import time
from pathlib import Path

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from azahar_run import AzaharRun, run_scenario  # noqa: E402

YES_BUTTON = (820, 474)  # the install question's Yes button on the harness's 1280x1024 display
TITLE_DIR = "00040000/0f7f7300/content"  # title id 000400000F7F7300


def install(cia, out):
    """Install the CIA; returns (profile folder holding the installed title, path of its .app)."""
    with AzaharRun(cia, out / "install", keep_profile=True) as run:
        time.sleep(12)
        run.input.move(*YES_BUTTON)
        time.sleep(0.3)
        run.input.mouse(True)
        time.sleep(0.2)
        run.input.mouse(False)
        deadline = time.monotonic() + 90
        apps = []
        while time.monotonic() < deadline and not apps:
            time.sleep(2)
            apps = glob.glob(str(run.profile / "data/azahar-emu/sdmc/Nintendo 3DS/*/*/title" / TITLE_DIR / "*.app"))
        if not apps:
            raise SystemExit("ci_cia_azahar: the title was not installed (no .app under title/%s)" % TITLE_DIR)
        time.sleep(3)
        profile = run.profile
    return profile, sorted(apps)[0].replace(str(profile), "")


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("cia")
    ap.add_argument("outdir")
    ap.add_argument("--scenario", default=os.path.join(os.path.dirname(os.path.abspath(__file__)),
                                                       "scenarios", "to_first_field.json"))
    a = ap.parse_args(argv)
    out = Path(a.outdir)
    out.mkdir(parents=True, exist_ok=True)
    profile, app_rel = install(a.cia, out)
    app = str(profile) + app_rel
    print("installed:", app_rel)
    data = json.loads(Path(a.scenario).read_text())
    steps = data["steps"] if isinstance(data, dict) else data
    report = {"cia": a.cia, "app": app_rel, "scenario": a.scenario, "steps": [], "ok": True}
    try:
        with AzaharRun(app, out / "run", template=profile) as run:
            report["ok"] = run_scenario(run, steps, report)
    finally:
        shutil.rmtree(profile, ignore_errors=True)
    (out / "report.json").write_text(json.dumps(report, indent=2))
    print("ci_cia_azahar:", "PASS" if report["ok"] else "FAIL", "(%d steps)" % len(report["steps"]))
    return 0 if report["ok"] else 1


if __name__ == "__main__":
    sys.exit(main())
