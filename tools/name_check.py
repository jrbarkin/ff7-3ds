#!/usr/bin/env python3
"""Checks for the 3DS keyboard naming flow (docs/text-entry.md).

    python3 tools/name_check.py --selftest     build port/3ds/textentry_convert.c with the host cc and run
                                               the conversion vectors (skips with a notice if there is no cc)
    python3 tools/name_check.py report RUN     check the `name:` lines of a run folder's ff7.log (and, if
                                               report.json is there, its swkbd steps)
"""
import argparse
import json
import re
import shutil
import subprocess
import sys
import tempfile
from pathlib import Path

REPO = Path(__file__).resolve().parent.parent

HARNESS = r'''
#include <stdio.h>
#include <string.h>
#include "textentry_convert.h"
/* stdin: "<maxLen> <utf8 text>" per line; stdout: "<count> <flags> <glyph hex bytes...> | <utf8 back>" */
int main(void) {
    char line[512];
    while (fgets(line, sizeof line, stdin)) {
        size_t n = strlen(line);
        if (n && line[n - 1] == '\n') line[--n] = 0;
        int maxLen = 0;
        char *sp = strchr(line, ' ');
        if (!sp) continue;
        *sp = 0; maxLen = atoi(line);
        unsigned char g[64]; int flags = 0;
        int c = te_utf8_to_glyphs(sp + 1, maxLen, g, &flags);
        char back[64];
        te_glyphs_to_utf8(g, maxLen, back, sizeof back);
        printf("%d %d %d %d", c, flags, te_glyphs_blank(g, c), te_text_valid(sp + 1));
        for (int i = 0; i <= c; i++) printf(" %02x", g[i]);
        printf(" | %s\n", back);
    }
    return 0;
}
'''


def run_vectors(vectors):
    """vectors: [(maxLen, text)] -> [(count, flags, blank, valid, glyph bytes, text back)]"""
    cc = shutil.which("cc") or shutil.which("gcc") or shutil.which("clang")
    if not cc:
        return None
    with tempfile.TemporaryDirectory(prefix="name_check.") as d:
        d = Path(d)
        (d / "h.c").write_text("#include <stdlib.h>\n" + HARNESS)
        exe = d / "h"
        r = subprocess.run([cc, "-std=c99", "-Wall", "-Werror", "-I", str(REPO / "port/3ds"),
                            str(d / "h.c"), str(REPO / "port/3ds/textentry_convert.c"), "-o", str(exe)],
                           capture_output=True, text=True)
        if r.returncode:
            raise SystemExit("name_check: host build failed:\n" + r.stderr)
        inp = "".join("%d %s\n" % (m, t) for m, t in vectors)
        out = subprocess.run([str(exe)], input=inp, capture_output=True, text=True, check=True).stdout
    res = []
    for line in out.splitlines():
        head, back = line.split(" | ", 1) if " | " in line else (line, "")
        f = head.split()
        res.append((int(f[0]), int(f[1]), int(f[2]), int(f[3]), [int(x, 16) for x in f[4:]], back))
    return res


def selftest():
    # (maxLen, text, expected back text, expected count, stripped, truncated, blank)
    V = [
        (9, "Cloud", "Cloud", 5, 0, 0, 0),
        (9, "Red XIII", "Red XIII", 8, 0, 0, 0),
        (9, "Zack", "Zack", 4, 0, 0, 0),
        (9, " ~!", " ~!", 3, 0, 0, 0),
        (9, "Zäck€", "Zck", 3, 1, 0, 0),
        (9, "abcdefghijkl", "abcdefghi", 9, 0, 1, 0),
        (6, "abcdefghijkl", "abcdef", 6, 0, 1, 0),
        (9, "", "", 0, 0, 0, 1),
        (9, "   ", "   ", 3, 0, 0, 1),
        (9, "a\x7fb", "ab", 2, 1, 0, 0),
        (9, "a\tb", "ab", 2, 1, 0, 0),
        (9, "äö", "", 0, 1, 0, 1),
    ]
    res = run_vectors([(m, t) for m, t, *_ in V])
    if res is None:
        print("name_check: SKIPPED selftest: no host C compiler (cc, gcc or clang) found; "
              "docs/text-entry.md records this limitation")
        return 0
    bad = 0
    for (m, t, back, cnt, strip, trunc, blank), (c, fl, bl, valid, glyphs, got) in zip(V, res):
        errs = []
        if got != back:
            errs.append("text %r != %r" % (got, back))
        if c != cnt:
            errs.append("count %d != %d" % (c, cnt))
        if bool(fl & 1) != bool(strip) or bool(fl & 2) != bool(trunc):
            errs.append("flags %d" % fl)
        if (bl or c == 0) != bool(blank):
            errs.append("blank %d" % bl)
        if glyphs[-1] != 0xFF or any(g >= 0x5F for g in glyphs[:-1]) or 0xFF in glyphs[:-1]:
            errs.append("bad glyph bytes %s" % glyphs)
        if glyphs[:-1] != [ord(ch) - 0x20 for ch in back]:
            errs.append("glyphs do not round-trip: %s" % glyphs)
        if errs:
            bad += 1
            print("FAIL %r max %d: %s" % (t, m, "; ".join(errs)))
    # every printable ASCII character round-trips on its own; nothing else gets through
    allv = [(1, chr(c)) for c in range(1, 256) if c != 10]
    for (m, t), (c, fl, bl, valid, glyphs, got) in zip(allv, run_vectors(allv)):
        ok = 0x20 <= ord(t) <= 0x7E
        if ok and (got != t or c != 1 or glyphs != [ord(t) - 0x20, 0xFF]):
            bad += 1
            print("FAIL printable %r" % t)
        if not ok and (c != 0 or not fl & 1):
            bad += 1
            print("FAIL non-printable %r accepted" % t)
    print("name_check: selftest %s (%d vectors + %d characters)" % ("FAILED" if bad else "passed", len(V), len(allv)))
    return 1 if bad else 0


def report(run):
    run = Path(run)
    log = (run / "ff7.log").read_text(errors="replace")
    lines = re.findall(r"^name: char (\d+) button (-?\d+) text '(.*)'$", log, re.M)
    if not lines:
        print("name_check: no 'name:' lines in %s/ff7.log" % run)
        return 1
    bad = 0
    for ch, btn, text in lines:
        ch, btn = int(ch), int(btn)
        limit = 6 if ch == 9 else 9
        problems = []
        if not (0 <= ch <= 9):
            problems.append("char id out of range")
        if not text.strip() or len(text) > limit or any(not 0x20 <= ord(c) <= 0x7E for c in text):
            problems.append("text not valid (blank, over %d characters or non-printable)" % limit)
        if btn not in (-1, 0, 1):
            problems.append("button %d" % btn)
        print("%s char %d button %d text %r%s" % ("FAIL" if problems else "ok  ", ch, btn, text,
                                                   "  " + "; ".join(problems) if problems else ""))
        bad += bool(problems)
    rp = run / "report.json"
    if rp.exists():
        for st in json.loads(rp.read_text())["steps"]:
            if "swkbd" in st.get("step", {}):
                rec = st.get("swkbd") or {}
                tag = "ok  " if st["ok"] else "FAIL"
                print("%s swkbd step: text %r button %s" % (tag, rec.get("text"), rec.get("button")))
                bad += not st["ok"]
    return 1 if bad else 0


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--selftest", action="store_true")
    ap.add_argument("mode", nargs="?", choices=["report"])
    ap.add_argument("run", nargs="?")
    a = ap.parse_args()
    if a.selftest:
        return selftest()
    if a.mode == "report" and a.run:
        return report(a.run)
    ap.error("use --selftest or: report RUN")


if __name__ == "__main__":
    sys.exit(main())
