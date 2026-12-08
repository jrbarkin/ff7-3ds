#!/usr/bin/env python3
"""Exit check for a quit run (HOME then Close, or START+SELECT).

Usage: exit_check.py RUN_DIR
       exit_check.py --static [PORT_DIR]   (default port/3ds)

PASS (exit 0): RUN_DIR/ff7.log has a "shutdown: complete" line and no "GPU call during shutdown" line.
FAIL (exit 1): otherwise. The offending lines are listed; a log without "shutdown: complete" also fails.

--static: every .c/.cpp file in PORT_DIR that calls C3D_FrameBegin, C3D_FrameEnd, C3D_FrameSync or
C3D_RenderTargetDelete must include "gpu_guard.h", whose macros make such a call report itself during shutdown.
The emulator never hangs on these calls, so only the guard makes a new one visible to quit_title.json.
"""
import os
import re
import sys

BLOCKING = re.compile(r"\bC3D_(FrameBegin|FrameEnd|FrameSync|RenderTargetDelete)\s*\(")

DONE = "shutdown: complete"
ASSERT = "GPU call during shutdown"


def static_check(port_dir):
    bad = []
    for name in sorted(os.listdir(port_dir)):
        if not name.endswith((".c", ".cpp")):
            continue
        text = open(os.path.join(port_dir, name), errors="replace").read()
        code = re.sub(r"/\*.*?\*/", "", text, flags=re.S)
        code = re.sub(r"//[^\n]*", "", code)
        if BLOCKING.search(code) and '#include "gpu_guard.h"' not in text:
            bad.append(name)
    for name in bad:
        print("FAIL %s calls a blocking GPU function without #include \"gpu_guard.h\"" % name)
    print("%s: --static, %d file(s) unguarded" % ("FAIL" if bad else "PASS", len(bad)))
    return 1 if bad else 0


def main(argv):
    if len(argv) >= 2 and argv[1] == "--static":
        return static_check(argv[2] if len(argv) > 2 else os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "port", "3ds"))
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
