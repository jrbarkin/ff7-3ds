#!/usr/bin/env python3
"""Exit check for a quit run (HOME then Close, or START+SELECT).

Usage: exit_check.py RUN_DIR

PASS (exit 0): RUN_DIR/ff7.log has a "shutdown: complete" line and no "GPU call during shutdown" line.
FAIL (exit 1): otherwise. The offending lines are listed; a log without "shutdown: complete" also fails.
"""
import os
import sys

DONE = "shutdown: complete"
ASSERT = "GPU call during shutdown"


def main(argv):
    if len(argv) != 2:
        print("usage: exit_check.py RUN_DIR", file=sys.stderr)
        return 2
    log = os.path.join(argv[1], "ff7.log")
    if not os.path.isfile(log):
        print("FAIL no log at " + log)
        return 1
    with open(log, errors="replace") as fh:
        lines = fh.read().splitlines()
    bad = [line for line in lines if ASSERT in line]
    done = any(DONE in line for line in lines)
    if bad or not done:
        print("FAIL " + argv[1])
        for line in bad:
            print("     " + line)
        if not done:
            print("     no '%s' line" % DONE)
        return 1
    print("PASS " + argv[1])
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv))
