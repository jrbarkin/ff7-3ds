#!/usr/bin/env python3
"""Finds code that reaches memory past the end of a global, and decides whether the 3DS build gets it right.

    tools/bounds_check.py [--elf build/target/ff7-3ds.elf] [--keep] [--list]     about 90 s, after a normal build
    tools/bounds_check.py --log RUNDIR...        the sites a BOUNDSCHECK=1 build logged (needs --elf of that build)

The decomp is C++ that MSVC compiled to the PC program. MSVC laid a file's globals out in order, each in a slot of at
least four bytes, and never used an array's declared size. So the decomp can declare an array too short, split one
matrix over three globals, or write an int into a short, and still be byte-exact. In a GCC build that goes wrong in
three ways, none of which prints an error:

  loops      GCC ends a loop, or drops its exit, where the declared array ends. The Makefile's DECLARED_SIZES flags stop
             that. This check only lists the loops, because the declaration is still wrong.
  distance   the next variable is not where the PC has it. tools/msvc_align.awk aligns the globals as MSVC did. Checked:
             neighbouring globals have the distance of their "// GLOBAL:" addresses, and an access past a global's end
             reaches the variable it reaches on the PC.
  overlap    GCC assumes that two globals never share memory, whatever the offset, and no flag changes that. A function
             that uses the same bytes through global A (past its end) and by the name of global B can read a stale
             value or lose a store. Fix: declare one object of the real size and name the parts with macros.

The input is GCC's own view: the .ssa and .optimized dumps of every file of game/, and its -Warray-bounds=2,
-Wstringop-overflow=4 and -Waggressive-loop-optimizations warnings. An access that lands in padding, or on the PC's
variable in a function that does not name that variable, is fine and is only counted. Everything else must be on
tools/bounds_allow.txt with a reason. Exit 1 on a finding that is not, and on an entry that no longer matches.

Not visible here: an index that is only known at run time (BOUNDSCHECK=1 builds log those), and memory reached through
a pointer that was passed on. Python 3 stdlib only.
"""
import argparse
import bisect
import os
import re
import shutil
import subprocess
import sys
from collections import defaultdict
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from exe_data import Elf, exe_address, exe_addresses, excluded_files  # noqa: E402

REPO = Path(__file__).resolve().parent.parent
ALLOW = REPO / "tools/bounds_allow.txt"
BUILD = "build/bounds"
WARNINGS = "-Warray-bounds=2 -Wstringop-overflow=4 -Waggressive-loop-optimizations -Wno-attributes"
DUMPS = "-fdump-tree-ssa -fdump-tree-optimized"
SCALARS = {"char": 1, "signed char": 1, "unsigned char": 1, "bool": 1, "_Bool": 1, "void": 1, "short": 2, "short int": 2,
           "unsigned short": 2, "short unsigned int": 2, "int": 4, "unsigned int": 4, "long int": 4, "float": 4,
           "long unsigned int": 4, "double": 8, "long long int": 8, "long long unsigned int": 8, "unsigned long long": 8}
FUNCTION = re.compile(r"^;; Function (.*?) \((\S+?),", re.M)
MEM = re.compile(r"MEM(?: <(?P<access>[^>]*)>)? ?\[\((?P<type>[^()]*)\)&(?P<name>[A-Za-z_]\w*)(?: \+ (?P<offset>\d+)B)?\]"
                 r"(?P<path>[.\[][^ ;,)=]*)?")
NAME = re.compile(r"(?P<amp>&)?\b(?P<name>[A-Za-z_]\w*)(?P<path>[.\[][^ ;,)=]*)?")
BLOCK = re.compile(r"\b(?:__builtin_)?(?:memset|memcpy|memmove) \((.*)\);")
VARIABLE_INDEX = re.compile(r"\[[^\]\d][^\]]*\]")


def in_container(*command):
    """Runs a command with the toolchain: through tools/dkp, or directly when already inside the container (CI)."""
    prefix = [] if os.environ.get("DEVKITARM") else [str(REPO / "tools/dkp")]
    return subprocess.run([*prefix, *command], cwd=REPO, capture_output=True, text=True)


class Globals:
    """The build's data symbols, by file for the static ones, and where the exe has them."""
    def __init__(self, elf):
        self.shared, self.local = {}, defaultdict(dict)
        for name, value, size, kind, bind, section, source in elf.symbols:
            if kind == 1 and size and section in (".data", ".bss", ".rodata"):
                (self.shared if bind else self.local[source])[name] = (value, size)
        self.exe = exe_addresses()
        everything = [(v, s, n) for d in [self.shared, *self.local.values()] for n, (v, s) in d.items()]
        self.by_address = sorted(everything)
        self.sizes = {n: s for _v, s, n in everything}
        self.by_exe = sorted((a, n) for n in self.sizes for a in [exe_address(self.exe, n)] if a)

    def find(self, source, name):
        return self.local.get(source, {}).get(name) or self.shared.get(name)

    def at(self, address):
        """(name, offset) of the variable at an address of the build; None in a gap."""
        i = bisect.bisect_right(self.by_address, (address, 1 << 40)) - 1
        value, size, name = self.by_address[i]
        return (name, address - value) if value <= address < value + size else None

    def at_exe(self, address):
        i = bisect.bisect_right(self.by_exe, (address, "~")) - 1
        value, name = self.by_exe[i]
        return (name, address - value) if value <= address < value + self.sizes[name] else None


class Types:
    """Sizes of types and places of fields, asked from the ELF's debug information in one go."""
    def __init__(self, elf):
        self.elf, self.known, self.wanted = elf, {}, set()

    @staticmethod
    def clean(text):
        return re.sub(r"\s+", " ", re.sub(r"\b(const|volatile|struct|union|class)\b", "", text)).strip()

    def ask(self, question):
        if question not in self.known:
            self.wanted.add(question)
        return self.known.get(question)

    def size(self, text):
        text = self.clean(text)
        vector = re.match(r"vector\((\d+)\) (.*)$", text)
        if vector:
            return int(vector.group(1)) * (self.size(vector.group(2)) or 4)
        array = re.match(r"(.*?) ?((?:\[\d+\])+)$", text)
        if array:
            count = 1
            for n in re.findall(r"\d+", array.group(2)):
                count *= int(n)
            return count * (self.size(array.group(1)) or 4)
        if text.endswith("*"):
            return 4
        return SCALARS.get(text) or (self.ask((text, "")) if re.fullmatch(r"\w+", text) else None)

    def field(self, text, path):
        """(offset, size) of a field path in a type; None when unknown."""
        text, path = self.clean(text), re.sub(r"D\.\d+\.?", "", path).strip(".")
        if not path or path.startswith("[") or not re.fullmatch(r"\w+", text):
            return None
        return self.ask((text, VARIABLE_INDEX.sub("[0]", path)))

    def resolve(self):
        questions = sorted(q for q in self.wanted if re.fullmatch(r"[\w.\[\]$]*", q[1]))
        for first in range(0, len(questions), 150):
            command = ["$DEVKITARM/bin/arm-none-eabi-gdb -batch %s" % self.elf]
            for n, (name, path) in enumerate(questions[first:first + 150]):
                values = (["(int)&((%s*)0)->%s" % (name, path), "(int)sizeof(((%s*)0)->%s)" % (name, path)] if path
                          else ["0", "(int)sizeof(%s)" % name])
                command.append("-ex 'echo @%d=' -ex 'output %s' -ex 'echo ,' -ex 'output %s' -ex 'echo ;\\n'"
                               % (first + n, values[0], values[1]))
            answer = in_container("sh", "-c", " ".join(command) + " 2>/dev/null").stdout
            for m in re.finditer(r"@(\d+)=(\d+),(\d+);", answer):
                name, path = questions[int(m.group(1))]
                self.known[(name, path)] = (int(m.group(2)), int(m.group(3))) if path else int(m.group(3))
        for question in self.wanted:
            self.known.setdefault(question, None)
        self.wanted = set()


def accesses(text, find, types):
    """(name, first byte, end, is it a store) of each access to a global in one function's dump. The bytes count from the
    global's start; an index that is not constant counts as the whole declared object."""
    out = []
    for line in text.split("\n"):
        line = line.strip()
        if not line or line.startswith(("#", ";;", "<bb")):
            continue
        block = BLOCK.search(line)
        if block:
            arguments = [a.strip() for a in re.split(r", (?![^\[(]*[\])])", block.group(1))]
            if len(arguments) == 3 and arguments[2].isdigit():
                for n, argument in enumerate(arguments[:2]):
                    m = re.match(r"&(?:MEM.*?\)&)?(\w+)(?: \+ (\d+)B\])?$", argument)
                    if m and find(m.group(1)):
                        start = int(m.group(2) or 0)
                        out.append((m.group(1), start, start + int(arguments[2]), n == 0))
        store = " = " in line
        spans = []
        for m in MEM.finditer(line):
            spans.append(m.span())
            if not find(m.group("name")) or line[m.start() - 1:m.start()] == "&":
                continue
            start, kind, path = int(m.group("offset") or 0), m.group("access"), m.group("path") or ""
            kind = kind or re.sub(r"\*\s*$", "", Types.clean(m.group("type")))
            size, field = types.size(kind) or 4, types.field(kind, path)
            if field:
                start, size = start + field[0], field[1]
            if not VARIABLE_INDEX.search(path) or field:
                out.append((m.group("name"), start, start + size, store and m.start() == 0))
        for m in NAME.finditer(line):
            if any(a <= m.start() < b for a, b in spans) or m.group("amp") or not find(m.group("name")):
                continue
            if re.match(r"\.\d+_\d+", line[m.end("name"):]):
                continue                    # GCC names a temporary after the global it was read from
            out.append((m.group("name"), 0, find(m.group("name"))[1], store and m.start() == 0))
    return out


def overlaps(uses, find):
    """{(A, B)}: bytes past the end of A that the same function also uses as B, one of the two uses being a store."""
    placed = [(find(n)[0] + a, find(n)[0] + b, n, w, b > find(n)[1]) for n, a, b, w in uses]
    return {(n, m) for a, b, n, w, beyond in placed if beyond
            for c, d, m, v, _ in placed if m != n and c < b and d > a and (w or v)}


def wrong_variable(uses, world, source):
    """{(A, offset, PC's variable, ours)}: accesses past the end of A that reach another variable than on the PC."""
    out = set()
    for name, first, end, _store in uses:
        value, size = world.find(source, name)
        start = exe_address(world.exe, name)
        if start is None or end <= size:
            continue
        for offset in range(max(first, size), min(end, max(first, size) + 512)):
            ours, theirs = world.at(value + offset), world.at_exe(start + offset)
            real = [x and "Pad_" not in x[0] for x in (ours, theirs)]
            if ours != theirs and any(real):
                out.add((name, offset, theirs and theirs[0], ours and ours[0]))
                break
    return out


def distances(world):
    """Neighbouring annotated globals of one file whose distance is not the exe's; and how many were compared."""
    annotation = re.compile(r"//\s*GLOBAL:\s*FF7\s+0x([0-9a-fA-F]+)")
    skipped = {str(REPO / p) for p in excluded_files()}
    bad, compared = [], 0
    for path in sorted((REPO / "game/src").rglob("*.cpp")):
        if str(path) in skipped:
            continue
        lines, row = path.read_text(errors="replace").split("\n"), []
        for i, line in enumerate(lines):
            m = annotation.search(line)
            for following in lines[i + 1:i + 8] if m else ():
                if following.startswith(("//", "/*", " *", "#")) or not following.strip():
                    continue
                names = [w for w in re.findall(r"\b[A-Za-z_]\w*\b", re.split(r"=|EXE_DATA|;", following)[0])
                         if world.find(path.name, w)]
                if names:
                    row.append((int(m.group(1), 16), *world.find(path.name, names[-1]), names[-1]))
                break
        for (e0, v0, s0, n0), (e1, v1, _s1, n1) in zip(row, row[1:]):
            # neighbours: nothing but alignment and declared padding between them, in the build and in the exe
            if n0 == n1 or not 0 < e1 - e0 or abs((v1 - v0) - (e1 - e0)) > 1 << 16:
                continue
            compared += 1
            if v1 - v0 != e1 - e0 and e1 - e0 < s0 + 8:
                bad.append((str(path.relative_to(REPO / "game/src")), n0, n1, e1 - e0, v1 - v0))
    return bad, compared


def warnings(log):
    """(file, function, object, kind) of each warning that does not name a global."""
    out, function = set(), ""
    lines = log.split("\n")
    for i, line in enumerate(lines):
        m = re.search(r"In [a-z ]*(?:function|constructor|destructor) '(.*)'", line)
        if m:
            function = m.group(1).split("(")[0].split()[-1]
        m = re.match(r"(?:.*?/)?game/(?:src|include)/(\S+?):\d+:\d+: warning: (.*) "
                     r"\[-W(array-bounds|stringop-overflow|aggressive-loop-optimizations)=?\]", line)
        if not m:
            continue
        thing = re.search(r"(?:object|of) '([A-Za-z_]\w*)'", m.group(2))
        for note in lines[i + 1:i + 14]:
            if thing or ": warning:" in note or re.search(r"In [a-z ]*(function|structor) '", note):
                break
            thing = re.search(r"note: .*(?:object|referencing|size \S+ of) '([^']+)'", note)
        # without a name: the type the index is checked against
        out.add((m.group(1), function, re.sub(r"^.*(?=::\w+$)", "", thing.group(1)) if thing else
                 (re.findall(r"'([^']+)'", m.group(2)) or ["this loop"])[-1], m.group(3)))
    return out


def read_allow(path=ALLOW):
    """{(check, where, what): reason}. A line is `check | where | what | reason`."""
    out = {}
    for n, line in enumerate(path.read_text().split("\n"), 1):
        if line.strip() and not line.startswith("#"):
            parts = [p.strip() for p in line.split("|")]
            if len(parts) != 4 or not all(parts):
                raise SystemExit("%s:%d: want `check | where | what | reason`" % (path, n))
            out[tuple(parts[:3])] = parts[3]
    return out


def judge(found, checks, listing):
    """Compares findings {(check, where, what)} with the allow list. Returns the number of problems."""
    allowed = read_allow()
    new = sorted(f for f in found if f not in allowed)
    stale = sorted(a for a in allowed if a[0] in checks and a not in found)
    for f in new:
        print("FAIL %s | %s | %s" % f)
    for a in stale:
        print("FAIL on the allow list but not found any more: %s | %s | %s" % a)
    if listing:
        for f in sorted(f for f in found if f in allowed):
            print("ok   %s | %s | %s: %s" % (*f, allowed[f]))
    print("bounds_check: %d findings, %d on the allow list, %d new, %d stale entries"
          % (len(found), len(found) - len(new), len(new), len(stale)))
    return len(new) + len(stale)


def scan(a):
    world = Globals(Elf(a.elf))
    bad, compared = distances(world)
    print("bounds_check: %d neighbouring globals compared with the exe's addresses, %d at another distance" % (compared, len(bad)))
    shutil.rmtree(REPO / BUILD, ignore_errors=True)
    build = in_container("make", "-O", "-k", "-j%d" % a.jobs, "compile", "BUILD=" + BUILD, "GAME_WARN=" + WARNINGS,
                         "GAME_LAST=-faggressive-loop-optimizations " + DUMPS)
    log = build.stdout + build.stderr
    if build.returncode:
        print(log[-2000:])
        raise SystemExit("bounds_check: the scan build failed")
    types, functions = Types(a.elf), {}
    dumps = sorted(p for p in (REPO / BUILD).rglob("*") if p.name.endswith((".ssa", ".optimized")))
    for ask in (True, False):               # the first pass collects the types and fields to look up
        for dump in dumps:
            source = dump.name.split(".cpp")[0] + ".cpp"
            parts = FUNCTION.split(dump.read_text(errors="replace"))
            for i in range(1, len(parts), 3):
                uses = accesses(parts[i + 2], lambda n, s=source: world.find(s, n), types)
                if not ask:
                    functions.setdefault((source, parts[i + 1]), []).extend(uses)
        types.resolve()
    found, past = {("distance", row[0].split("/")[-1], "%s -> %s: %d in the exe, %d here" % row[1:]) for row in bad}, 0
    for (source, function), uses in functions.items():
        def find(name, source=source):
            return world.find(source, name)
        past += sum(end > find(n)[1] for n, _first, end, _w in uses)
        found |= {("overlap", function, "%s ~ %s" % pair) for pair in overlaps(uses, find)}
        found |= {("variable", function, "%s+%d: PC %s, here %s" % hit) for hit in wrong_variable(uses, world, source)}
    for path, function, thing, kind in warnings(log):
        if world.find(Path(path).name, thing.split("::")[0]) and kind != "aggressive-loop-optimizations":
            continue                        # a global: the two checks above decide
        found.add(("loop" if kind == "aggressive-loop-optimizations" else "warning", function, thing))
    print("bounds_check: %d functions, %d accesses past the end of a global" % (len(functions), past))
    if not a.keep:
        shutil.rmtree(REPO / BUILD, ignore_errors=True)
    return judge(found, {"distance", "overlap", "variable", "warning", "loop"}, a.list)


def indexed_name(line, column):
    """The array of the index expression whose closing bracket is at a (1-based) column."""
    depth = 0
    for i in range(min(column, len(line)) - 1, -1, -1):
        depth += (line[i] == "]") - (line[i] == "[")
        if depth == 0 and not line[:i].rstrip().endswith("]"):      # a[x][y]: go on to a
            name = re.search(r"(\w+)\s*$", line[:i])
            return name.group(1) if name else line.strip()[:60]
    return line.strip()[:60]


def runtime(a):
    line = re.compile(r"BOUNDS \S*?game/(src|include)/(\S+?):(\d+):(\d+) index=(-?\d+) type='([^']*)'")
    found = {}
    for run in a.log:
        path = Path(run)
        for m in line.finditer((path / "ff7.log" if path.is_dir() else path).read_text(errors="replace")):
            source = REPO / "game" / m.group(1) / m.group(2)
            text = source.read_text(errors="replace").split("\n")[int(m.group(3)) - 1]
            what = "%s %s" % (indexed_name(text, int(m.group(4))), m.group(6))
            found.setdefault(("runtime", source.name, what), (m.group(3), m.group(5)))
    for (_check, where, what), (number, index) in sorted(found.items()):
        print("     %s:%s %s, first index %s" % (where, number, what, index))
    allowed = read_allow()
    new = [f for f in found if f not in allowed]
    for f in new:
        print("FAIL %s | %s | %s" % f)
    print("bounds_check: %d arrays indexed past their declared size, %d not reviewed" % (len(found), len(new)))
    return len(new)


def main():
    p = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    p.add_argument("--elf", default="build/target/ff7-3ds.elf")
    p.add_argument("--jobs", type=int, default=6)
    p.add_argument("--keep", action="store_true", help="keep the scan build (about 600 MB)")
    p.add_argument("--list", action="store_true", help="print the allowed findings and their reasons too")
    p.add_argument("--log", nargs="+", metavar="RUNDIR", help="run folders of a BOUNDSCHECK=1 build")
    a = p.parse_args()
    return 1 if (runtime(a) if a.log else scan(a)) else 0


if __name__ == "__main__":
    sys.exit(main())
