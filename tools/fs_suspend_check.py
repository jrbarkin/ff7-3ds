#!/usr/bin/env python3
"""No SD file or directory of ours may be open while the app is suspended (GitHub issue #6).

    python3 tools/fs_suspend_check.py RUNDIR|ff7.log [--require movie,field,battle] [--max-open N]

Reads the "fs: at suspend" and "fs: suspend end" lines of a build with EXTRA_DEFS="-DFS_COUNT" (with
-DAPT_SUSPEND_SIM in Azahar, which has no HOME Menu; it presses HOME in a movie, in a field with music and in a
battle). Fails when a file or a directory is held at either end of a suspend, when a required context never
suspended, when the log has no suspend at all, or when more than --max-open files were ever open at once."""
import argparse
import os
import re
import sys

LINE = re.compile(r"fs: (at suspend|suspend end): held files=(\d+) dirs=(\d+) archives=(\d+) peak=(\d+) "
                  r"opened=(\d+) \(mode=(\d+) movie=(\d+) music=(\d+)")


def context(mode, movie, music):
    if movie:
        return "movie"
    if mode in (2, 23):
        return "battle"
    if mode in (1, 13, 16) and music:
        return "field"
    return "other"


def check(text, require=(), max_open=None):
    """(problems, summary lines) for the text of an ff7.log."""
    problems, lines, seen, peak = [], [], set(), 0
    for m in LINE.finditer(text):
        when = m.group(1)
        files, dirs, archives, p, opened, mode, movie, music = (int(v) for v in m.groups()[1:])
        ctx = context(mode, movie, music)
        peak = max(peak, p)
        lines.append("%s in %s: %d files, %d directories, %d archives held; peak %d; %d opened since the last line"
                     % (when, ctx, files, dirs, archives, p, opened))
        if when == "at suspend":
            seen.add(ctx)
        if files or dirs:
            problems.append("%s in %s: %d files and %d directories held" % (when, ctx, files, dirs))
    if not lines:
        problems.append("no suspend was logged (build with -DFS_COUNT -DAPT_SUSPEND_SIM)")
    for need in require:
        if need not in seen:
            problems.append("no suspend in the context '%s'" % need)
    if "TABLE OVERFLOWED" in text:
        problems.append("the counting table overflowed: the counts are low")
    if max_open is not None and peak > max_open:
        problems.append("%d files open at once, more than %d" % (peak, max_open))
    return problems, lines


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("run")
    ap.add_argument("--require", default="")
    ap.add_argument("--max-open", type=int)
    a = ap.parse_args(argv)
    path = os.path.join(a.run, "ff7.log") if os.path.isdir(a.run) else a.run
    with open(path, errors="replace") as fh:
        problems, lines = check(fh.read(), [c for c in a.require.split(",") if c], a.max_open)
    for line in lines:
        print(line)
    for p in problems:
        print("FAIL " + p)
    if not problems:
        print("ok: nothing held at any suspend")
    return 1 if problems else 0


if __name__ == "__main__":
    sys.exit(main())
