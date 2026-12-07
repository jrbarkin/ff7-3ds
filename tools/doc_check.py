#!/usr/bin/env python3
"""Check that what the tracked Markdown files say matches the tree.

Verifies, for every tracked *.md file:
  * relative links resolve (file exists; a #fragment matches a heading in the target);
  * repository paths named in code spans and fenced blocks exist (tools/..., docs/..., port/..., game/...);
  * source files named in backticks exist;
  * tools/*.py and tools/scenarios/*.json that are mentioned exist;
  * every --flag written on the same command line as a python tool (or alone in backticks after one in a paragraph) appears in that tool's argparse (ast; falls back to string constants);
  * make variables (VAR=...) and targets used with `make` exist in the Makefile;
  * AZAHAR_*, DKP_*, FF7PC_* and PC_INSTANCE_DIR variables are read by some tool;
  * -DNAME defines named in the docs appear somewhere under port/, game/ or the Makefile.

Usage: python3 tools/doc_check.py [--self-test]
Exit 0 when everything checks out, 1 otherwise. Standard library only.
"""
import argparse
import ast
import os
import re
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))

# Paths produced by a build or a run, so not in a clean checkout.
GENERATED = ("build/", "ff7-3ds.3dsx", "ff7-3ds.elf", "ff7-3ds.smdh", "ff7-3ds.map")
# Words that follow `make` in prose without being a target.
NOT_TARGETS = {"sure", "it", "a", "the", "sense", "changes", "no", "each", "an", "your"}
# Markdown files whose references point outside this tree, with the reason (checked by hand).
EXEMPT = {
    "game/UPSTREAM-README.md": "upstream's own README, kept verbatim; its build section names files "
                               "(tools/build.py, toolchain/, config/toolchain.sha256) that exist only upstream",
}
# Source file names the docs mention that live in other projects.
EXTERNAL_FILES = {"companion.cpp": "ff7-recomp-android", "mvd.h": "libctru"}
TOOL_RE = r"(?<![\w/.-])((?:tools/(?:scenarios/)?)?[\w-]+\.py)\b"


def tracked():
    out = subprocess.run(["git", "ls-files"], cwd=ROOT, capture_output=True, text=True, check=True).stdout
    return out.splitlines()


def slug(h):
    h = re.sub(r"[`*_]", "", h.strip().lower())
    h = re.sub(r"[^\w\- ]", "", h)
    return h.replace(" ", "-")


def anchors(path):
    res, fence = set(), False
    with open(path, encoding="utf-8") as f:
        for line in f:
            if line.lstrip().startswith("```"):
                fence = not fence
            m = None if fence else re.match(r"#{1,6}\s+(.*)", line)
            if m:
                res.add(slug(m.group(1)))
    return res


def tool_flags(path):
    """(argparse flags, every flag-looking string constant) of a python tool."""
    flags, loose = set(), set()
    try:
        tree = ast.parse(open(path, encoding="utf-8").read())
    except (SyntaxError, OSError):
        return flags, loose
    for node in ast.walk(tree):
        if isinstance(node, ast.Call) and getattr(node.func, "attr", "") == "add_argument":
            for a in node.args:
                if isinstance(a, ast.Constant) and isinstance(a.value, str) and a.value.startswith("-"):
                    flags.add(a.value)
        if isinstance(node, ast.Constant) and isinstance(node.value, str):
            for m in re.finditer(r"(?<![\w-])(--?[A-Za-z][\w-]*)", node.value):
                loose.add(m.group(1))
    return flags, loose


def logical_lines(text):
    """Yield (lineno, text, in_fence), joining backslash continuations inside fences."""
    fence, buf, start = False, "", 0
    for i, line in enumerate(text.splitlines(), 1):
        if line.lstrip().startswith("```"):
            fence = not fence
            continue
        if not buf:
            start = i
        if fence and line.rstrip().endswith("\\"):
            buf += line.rstrip()[:-1] + " "
            continue
        yield start, buf + line, fence
        buf = ""


class Checker:
    def __init__(self):
        self.files = set(tracked())
        self.dirs = set()
        for f in self.files:
            d = os.path.dirname(f)
            while d:
                self.dirs.add(d)
                d = os.path.dirname(d)
        self.errors = []
        self.flagcache = {}
        self.anchor_cache = {}
        mk = open(os.path.join(ROOT, "Makefile"), encoding="utf-8").read()
        self.targets = set()
        for m in re.finditer(r"^\.PHONY:(.*)$", mk, re.M):
            self.targets.update(m.group(1).split())
        for m in re.finditer(r"^([A-Za-z][\w.-]*)\s*:(?!=)", mk, re.M):
            self.targets.add(m.group(1))
        self.make_vars = set(re.findall(r"^([A-Z][A-Z0-9_]*)\s*[:?+]?=", mk, re.M))
        self.make_vars |= set(re.findall(r"\$\(([A-Z][A-Z0-9_]*)\)", mk))
        self.tool_files = sorted(f for f in self.files if re.fullmatch(r"tools/(?:scenarios/)?[\w.-]+\.py", f))
        self._src = None

    def err(self, md, line, msg):
        self.errors.append("%s:%d: %s" % (md, line, msg))

    def exists(self, rel):
        rel = rel.rstrip("/")
        return rel in self.files or rel in self.dirs or any(rel.startswith(g.rstrip("/")) for g in GENERATED)

    def source_has(self, token):
        if self._src is None:
            parts = []
            for f in self.files:
                if f == "Makefile" or (f.startswith(("port/", "game/", "tools/"))
                                       and f.endswith((".c", ".cpp", ".h", ".hpp", ".py", ".sh", ".pica"))):
                    try:
                        parts.append(open(os.path.join(ROOT, f), encoding="utf-8", errors="replace").read())
                    except OSError:
                        pass
            self._src = "\n".join(parts)
        return token in self._src

    def flag_ok(self, tool, flag):
        """argparse flags when the tool has any, else every flag-looking string in its source."""
        flags, loose = self.flags_for(tool)
        return flag in ("--help", "-h") or flag in (flags or loose)

    def tool_by_name(self, name):
        if name in self.files:
            return name
        for t in self.tool_files:
            if t.endswith("/" + name):
                return t
        return None

    def flags_for(self, tool):
        if tool not in self.flagcache:
            self.flagcache[tool] = tool_flags(os.path.join(ROOT, tool))
        return self.flagcache[tool]

    # ---- checks ---------------------------------------------------------------------------------
    def check_links(self, md, text):
        base = os.path.dirname(md)
        fence = False
        for n, line in enumerate(text.splitlines(), 1):
            if line.lstrip().startswith("```"):
                fence = not fence
            if fence:
                continue
            line = re.sub(r"`[^`]*`", "", line)
            for m in re.finditer(r"\]\(([^)\s]+)\)", line):
                tgt = m.group(1)
                if re.match(r"[a-z]+:", tgt):
                    continue
                path, _, frag = tgt.partition("#")
                full = os.path.normpath(os.path.join(base, path)) if path else md
                if path and not self.exists(full):
                    self.err(md, n, "broken link target %s" % tgt)
                    continue
                if frag and full.endswith(".md") and full in self.files:
                    a = self.anchor_cache.setdefault(full, anchors(os.path.join(ROOT, full)))
                    if frag not in a:
                        self.err(md, n, "no heading for anchor #%s in %s" % (frag, full))

    def check_paths(self, md, n, line):
        pat = r"(?<![\w./~$<{-])((?:\.github|\.codex|tools|docs|port|game|LICENSES)/[\w./@+-]*[\w/])"
        for m in re.finditer(pat, line):
            p = m.group(1)
            nxt = line[m.end():m.end() + 1]
            if nxt in ("*", "<", "{") or line[m.end():m.end() + 2] == ".*" or any(c in p for c in "*<>{}"):
                continue
            if self.exists(p) or self.exists(os.path.join(os.path.dirname(md), p)):
                continue
            self.err(md, n, "path does not exist: %s" % p)

    def check_sources(self, md, text):
        """A source file named alone in backticks (`foo.cpp`) exists somewhere in the tree (case-insensitive:
        the game READMEs also name the retail spelling)."""
        names = {os.path.basename(f).lower() for f in self.files}
        for n, line in enumerate(text.splitlines(), 1):
            for m in re.finditer(r"`((?:[\w.-]+/)*[\w.-]+\.(?:cpp|hpp|c|h))`", line):
                tok = m.group(1)
                if tok in EXTERNAL_FILES:
                    continue
                if tok.lower() not in names and os.path.basename(tok).lower() not in names and not self.exists(tok):
                    self.err(md, n, "source file does not exist: %s" % tok)

    def check_tools_and_flags(self, md, text):
        for n, line, fence in logical_lines(text):
            found = set()
            for m in re.finditer(TOOL_RE, line):
                name = m.group(1)
                t = self.tool_by_name(name)
                if t:
                    found.add(t)
                elif name.startswith("tools/"):
                    self.err(md, n, "tool does not exist: %s" % name)
                elif not any(f.endswith("/" + name) or f == name for f in self.files):
                    self.err(md, n, "script does not exist: %s" % name)
            for m in re.finditer(r"tools/scenarios/[\w.-]+\.json", line):
                if m.group(0) not in self.files:
                    self.err(md, n, "scenario does not exist: %s" % m.group(0))
            if len(found) != 1:
                continue
            tool = next(iter(found))
            for m in re.finditer(r"(?<![\w-])(--[A-Za-z][\w-]*)", line):
                if not self.flag_ok(tool, m.group(1)):
                    self.err(md, n, "%s documents %s, which is not in its argparse" % (tool, m.group(1)))
        # a flag alone in backticks belongs to the nearest tool named before it in the same paragraph
        for para in re.split(r"\n\s*\n", re.sub(r"```.*?```", self._fence_tools, text, flags=re.S)):
            mentions = [(m.start(), self.tool_by_name(m.group(1))) for m in re.finditer(TOOL_RE, para)]
            for m in re.finditer(r"`(--[A-Za-z][\w-]*)(?:[ =][^`]*)?`", para):
                before = [t for pos, t in mentions if pos < m.start() and t]
                if not before:
                    continue
                tool = before[-1]
                if self.flags_for(tool)[0] and not self.flag_ok(tool, m.group(1)):
                    line = text.count("\n", 0, text.find(para.split("\n")[0])) + 1
                    self.err(md, line, "%s documents %s, which is not in its argparse" % (tool, m.group(1)))

    @staticmethod
    def _fence_tools(m):
        """A fenced block stands in for the tools it runs, so prose right after it can name their flags."""
        return " ".join(sorted({t.group(1) for t in re.finditer(TOOL_RE, m.group(0))})) + "\n"

    def check_make(self, md, text):
        for n, line, fence in logical_lines(text):
            if not fence:
                line = " ".join(re.findall(r"`([^`]*)`", line))
            ms = list(re.finditer(r"(?<![\w-])make\b", line))
            for i, m in enumerate(ms):
                # each `make` on a line owns the text up to the next one (several commands in one line)
                seg = line[m.end():ms[i + 1].start() if i + 1 < len(ms) else len(line)]
                seg = re.split(r"[#;|]", seg)[0]
                for v in re.finditer(r"(?<![\w-])([A-Z][A-Z0-9_]*)=", seg):
                    if v.group(1) not in self.make_vars:
                        self.err(md, n, "make variable not in Makefile: %s" % v.group(1))
                rest = re.sub(r"""[A-Z_]+=("[^"]*"|'[^']*'|\S+)""", "", seg)
                for w in re.findall(r"(?<![\w=./-])([a-z][\w-]*)(?=\s|$)", rest):
                    if w not in NOT_TARGETS and w not in self.targets:
                        self.err(md, n, "make target not in Makefile: %s" % w)
            for d in re.finditer(r"(?<![\w-])-D([A-Z][A-Z0-9_]+)", line):
                if not self.source_has(d.group(1)):
                    self.err(md, n, "define -D%s is not used in port/, game/ or the Makefile" % d.group(1))

    def check_env(self, md, text):
        """Environment variables the docs tell people to set must be read by a tool."""
        for n, line in enumerate(text.splitlines(), 1):
            for m in re.finditer(r"\b((?:AZAHAR|DKP|FF7PC)_[A-Z_]+|PC_INSTANCE_DIR)\b", line):
                if not self.source_has(m.group(1)):
                    self.err(md, n, "environment variable %s is not used by any tool" % m.group(1))

    def run(self):
        mds = sorted(f for f in self.files if f.endswith(".md"))
        for md in mds:
            if md in EXEMPT:
                continue
            text = open(os.path.join(ROOT, md), encoding="utf-8").read()
            self.check_links(md, text)
            for n, line, fence in logical_lines(text):
                self.check_paths(md, n, line)
            self.check_tools_and_flags(md, text)
            self.check_make(md, text)
            self.check_env(md, text)
            self.check_sources(md, text)
        return len(mds)


def self_test():
    ok = True

    def expect(cond, what):
        nonlocal ok
        if not cond:
            print("self-test FAILED:", what)
            ok = False

    expect(slug("What you need") == "what-you-need", "slug")
    expect(slug("Building `x`") == "building-x", "slug with code")
    c = Checker()
    flags, _ = tool_flags(os.path.join(ROOT, "tools", "prepare_sd.py"))
    expect("--dry-run" in flags and "--bogus-flag" not in flags, "argparse flag extraction")
    c.check_tools_and_flags("x.md", "run `python3 tools/prepare_sd.py --bogus-flag --dry-run`\n")
    expect(len(c.errors) == 1 and "--bogus-flag" in c.errors[0], "bad flag detected: %s" % c.errors)
    c.errors = []
    c.check_tools_and_flags("x.md", "see tools/no_such_tool.py and tools/scenarios/nope.json\n")
    expect(len(c.errors) == 2, "missing tool and scenario detected: %s" % c.errors)
    c.errors = []
    c.check_make("x.md", "```\ntools/dkp make -j6 NOPE=1 nosuchtarget\n```\n")
    expect(len(c.errors) == 2, "bad make variable and target detected: %s" % c.errors)
    c.errors = []
    c.check_make("x.md", "```\ntools/dkp make -j6 MEMDEBUG=1 EXTRA_DEFS=\"-DPERF_OFF\" compile\n```\n")
    expect(not c.errors, "good make line accepted: %s" % c.errors)
    c.errors = []
    c.check_make("x.md", "Build with `tools/dkp make -j6` and `tools/dkp make cia`, or `tools/dkp make nosuchtarget`.\n")
    expect(len(c.errors) == 1 and "nosuchtarget" in c.errors[0], "several make commands on one line: %s" % c.errors)
    c.errors = []
    c.check_paths("x.md", 1, "see `docs/nonexistent.md` and docs/build.md")
    expect(len(c.errors) == 1, "missing path detected: %s" % c.errors)
    print("doc_check self-test", "passed" if ok else "FAILED")
    return 0 if ok else 1


def main():
    ap = argparse.ArgumentParser(description="Check that the Markdown docs match the tree.")
    ap.add_argument("--self-test", action="store_true", help="run the checker on synthetic inputs")
    a = ap.parse_args()
    if a.self_test:
        return self_test()
    c = Checker()
    n = c.run()
    for e in c.errors:
        print(e)
    print("doc_check: %d markdown files, %d problems" % (n, len(c.errors)))
    return 1 if c.errors else 0


if __name__ == "__main__":
    sys.exit(main())
