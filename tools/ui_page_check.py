#!/usr/bin/env python3
"""Checks which bottom-screen page was drawn during a run, from the "ui: page NAME" lines in the game log.

Usage: tools/ui_page_check.py RUN_DIR

RUN_DIR/ff7.log is read. After the first "ui: layout ... started 1" line (gameplay has started), any
"ui: page opening" or "ui: page other" line is a FAIL: those are the title panel shown during a transitional
game mode (the swirl and the battle load). A log without a started line passes with a note.
Exit status 0 on PASS, 1 on FAIL.
"""
import os
import re
import sys

STARTED = re.compile(r"ui: layout \d+ .*started 1\)")
TRANSITIONAL = re.compile(r"ui: page (opening|other)\b")


def check(lines):
    """Returns (ok, the offending line or the reason, whether gameplay started)."""
    started = False
    for line in lines:
        if not started:
            started = bool(STARTED.search(line))
            continue
        if TRANSITIONAL.search(line):
            return False, line.strip(), True
    return True, "", started


def main(run):
    path = os.path.join(run, "ff7.log")
    with open(path, errors="replace") as fh:
        ok, detail, started = check(fh.readlines())
    if not ok:
        print("FAIL: transitional page after gameplay started: %s" % detail)
    elif not started:
        print("PASS (note: no started line in the log, nothing to check)")
    else:
        print("PASS")
    return 0 if ok else 1


if __name__ == "__main__":
    sys.exit(main(sys.argv[1]))
