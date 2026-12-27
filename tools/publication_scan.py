#!/usr/bin/env python3
"""Scan the tracked tree for material that must not be published.

Looks for: absolute home paths, the owner's username and machine names, email addresses,
secrets and tokens, Steam account data, retail game data file types, binaries, and game data tables written
into the sources under game/ and port/ (an initialiser with DATA_LIMIT or more non-zero numbers or escaped bytes,
or with any in the initialiser of EXE_DATA storage; the game's tables are loaded from the player's exe,
tools/exe_data.py). The only binary files allowed are
docs/media/*.png and *.gif pictures under 300 KB (the README's emulator captures and art).
Prints one line per finding and exits 1 if there is any, 0 otherwise.

    python3 tools/publication_scan.py            # scan `git ls-files`
    python3 tools/publication_scan.py --history  # also scan commit authors and messages
    python3 tools/publication_scan.py --self-test

Findings can be silenced only by editing the ALLOW_* values below, which is itself reviewed.
"""
import os
import hashlib
import re
import subprocess
import sys
import tempfile

# Words are split so this file does not match its own rules.
PRIVATE_WORDS = ["jbar" + "kin"]
HOST_PREFIXES = ["DESKTOP" + "-", "LAPTOP" + "-"]

MAX_BINARY_BYTES = 256 * 1024        # a tracked binary file above this is a finding
MAX_ANY_BYTES = 2 * 1024 * 1024      # any tracked file above this is a finding
# The only binary files allowed in the tree: the README's pictures, our own emulator captures and art.
MEDIA_DIR = "docs/media/"
MAX_MEDIA_BYTES = 300 * 1024
PNG_MAGIC = b"\x89PNG\r\n\x1a\n"
GIF_MAGICS = (b"GIF87a", b"GIF89a")

# Retail game data and proprietary build inputs, matched case-insensitively on the extension.
RETAIL_EXT = {".lgp", ".flevel", ".iso", ".bin", ".cue", ".img", ".dat", ".exe", ".dll", ".sys",
              ".ogv", ".avi", ".mp4", ".wmv", ".bik", ".mov", ".mpg", ".vob", ".wav", ".ogg", ".mp3",
              ".adf", ".akao", ".tex", ".hrc", ".rsd", ".kernel", ".3dsx", ".elf", ".cia",
              ".smdh", ".sav", ".ff7", ".vdf", ".acf", ".zip", ".7z", ".rar", ".tar", ".gz", ".xz",
              ".mid", ".sf2", ".firm"}
RETAIL_NAMES = {"flevel.lgp", "battle.lgp", "char.lgp", "magic.lgp", "kernel.bin", "kernel2.bin",
                "ff7.exe", "ff7_en.exe", "loginusers.vdf", "config.vdf", "libraryfolders.vdf",
                "dspfirm.cdc"}

ALLOW_PATHS = set()                  # exact repo-relative paths exempt from every rule
# Third-party license texts legitimately name their authors' addresses.
ALLOW_EMAIL_PREFIXES = ("LICENSES/",)
ALLOW_EMAIL = re.compile(r"(noreply@|no-reply@|@example\.(com|org|net)$|@users\.noreply\.github\.com)", re.I)
# The maintainer's public commit identity, which the owner chose to publish. Stored as the SHA-256 of the
# address so the address itself never appears in a file; applies to --history only (commit authors and
# committers, and the attribution lines of commit messages), not to file contents.
ALLOW_COMMIT_IDENTITY_SHA256 = {"b987d5ca48099629e22ed6bb5df766ccb956e3cc8777efe89a7caf8e72fefe89"}

RULES = [
    ("home path", re.compile(r"(?<![A-Za-z0-9_.-])/home/[A-Za-z_][A-Za-z0-9_.-]*/|/Users/[A-Za-z_][A-Za-z0-9_.-]*/"
                             r"|[A-Za-z]:\\Users\\[A-Za-z_][^\\\s\"']*")),
    ("email address", re.compile(r"[A-Za-z0-9._%+-]+@[A-Za-z0-9-]+(\.[A-Za-z0-9-]+)*\.[A-Za-z]{2,}")),
    ("secret or token", re.compile(
        r"(gh[pousr]_[A-Za-z0-9]{30,}|github_pat_[A-Za-z0-9_]{30,}|AKIA[0-9A-Z]{16}|AIza[0-9A-Za-z_-]{35}"
        r"|xox[baprs]-[A-Za-z0-9-]{10,}|sk-[A-Za-z0-9]{32,}|-----BEGIN [A-Z ]*PRIVATE KEY-----"
        r"|(?i:api[_-]?key|secret|passwd|password|token)\s*[:=]\s*[\"'][^\"'\s]{12,}[\"'])")),
    ("steam account data", re.compile(r"\b7656119\d{10}\b|\"AccountName\"|\"PersonaName\"|\bsteamid\s*[:=]", re.I)),
]
for _w in PRIVATE_WORDS:
    RULES.append(("private name", re.compile(re.escape(_w), re.I)))
for _h in HOST_PREFIXES:
    RULES.append(("machine name", re.compile(re.escape(_h) + r"[A-Za-z0-9]+", re.I)))


# Game data written as source: the game's own tables are loaded from the player's exe (tools/exe_data.py).
DATA_ROOTS = ("game/", "port/")
DATA_EXT = (".c", ".cpp", ".cc", ".h", ".hh", ".hpp", ".hxx", ".inc", ".inl")
# The limits sit just above what is in the tree now; raise one only after reading what it flags.
DATA_LIMIT = 31      # non-zero numbers or escaped bytes in one initialiser (EXE_DATA storage: none at all)
MAP_LIMIT = 64       # digits in one initialiser's digit-only strings (a level map written as text)
# The second rule ignores syntax, so splitting a table up or writing it some other way does not hide it: it counts
# the numbers (and escaped bytes) on neighbouring lines. Subscripts, comments and zeros do not count.
RUN_ROOTS = DATA_ROOTS + ("tools/",)
RUN_EXT = DATA_EXT + (".s", ".asm", ".py")
RUN_LIMIT = 93       # in one run of lines
RUN_GAP = 2          # lines without a number that do not end a run
# Files with a longer run that was read and is not a copy of the game's data, and the longest run allowed there.
ALLOW_RUNS = {
    "game/include/ff7/enums/battle.h": 108,                                   # enumerators
    "game/include/ff7/enums/field.h": 255,                                    # script opcode enumerators
    "game/include/ff7/enums/wm.h": 106,                                       # enumerators
    "game/src/ff7/condor/condor_game_state_hud.cpp": 424,                     # code: HUD cell set-up
    "game/src/ff7/condor/condor_unit_hud_readouts.cpp": 124,                  # code: drawing calls
    "game/src/ff7/condor/condor_unit_model_loading.cpp": 155,                 # single constants
    "game/src/ff7/src/menu/btlmenu/english/text_char_tables.cpp": 131,        # code: table filled by statements
    "game/src/ff7/src/menu/english/menu_config_screen.cpp": 116,              # code: drawing calls
    "game/src/ff7/src/menu/english/menu_item_sort_screen.cpp": 121,           # code: drawing calls
    "game/src/ff7/src/menu/english/menu_materia_screen.cpp": 112,             # code: drawing calls
    "game/src/ff7/src/menu/english/menu_shop_screen.cpp": 130,                # code: drawing calls
    "port/3ds/prompt_glyphs.c": 115,                                          # our own art
    "tools/ci_selftests.py": 180,                                             # our own test pictures
    "tools/scene_viewer.py": 139,                                             # our own test scene
}
# (file, name): why its initialiser may stay.
ALLOW_DATA = {
    ("game/src/ff7/field/src/field_gateway_arrows.cpp", "g_FieldGatewayArrowQuads"):
        "not in the exe's data: the PC fills this table at run time from constants in its code",
    ("port/3ds/exe_data_table.c", "g_exeDataTable"): "generated: addresses and sizes, no game data",
    ("port/3ds/exe_data_table.c", "g_exeDataCheck"): "generated: run counts and one CRC per table, no game data",
    ("port/3ds/prompt_glyphs.c", "k_font_big"): "our own art: button prompt font",
    ("port/3ds/prompt_glyphs.c", "k_font_small"): "our own art: button prompt font",
    ("port/3ds/prompt_glyphs.c", "k_cells"): "our own art: button prompt layout",
    ("port/3ds/ui_draw.c", "k_btn"): "our own layout: touch screen buttons",
}
C_TOKEN = re.compile(r"""
    (?P<skip> //[^\n]* | /\*.*?\*/ | (?<![^\n])[ \t]*\#(?:\\\n|/\*.*?\*/|[^\n])* | \n | [ \t\r\f\v]+ )
  | (?P<str> "(?:\\.|[^"\\\n])*" )
  | (?P<chr> '(?:\\.|[^'\\\n])+' )
  | (?P<num> 0[xX][0-9a-fA-F]+[uUlL]* | (?:\d+\.\d*|\.\d+|\d+)(?:[eE][-+]?\d+)?[fFuUlL]* )
  | (?P<id> [A-Za-z_]\w* )
  | (?P<op> . )""", re.S | re.X)
C_ESCAPE = re.compile(r"\\(?:x([0-9a-fA-F]+)|([0-7]{1,3})|.)", re.S)


def _nonzero(number):
    n = number.rstrip("uUlL")
    if n[:2].lower() == "0x":
        return int(n, 16) != 0
    return re.split("[eE]", n.rstrip("fF"))[0].strip("0.") != ""


def _element_values(element):
    """Data in one element of an initialiser. Numbers in an address expression (g_name + 24) are not data."""
    address = any(v == "&" or (k == "id" and v.startswith("g_")) or (k == "str" and "\\" not in v)
                  for k, v in element)
    count = 0
    for kind, v in element:
        if kind == "str":
            count += sum(1 for m in C_ESCAPE.finditer(v)
                         if (m[1] and int(m[1], 16)) or (m[2] and int(m[2], 8)))
        elif not address and ((kind == "num" and _nonzero(v)) or (kind == "chr" and v != "'\\0'")):
            count += 1
    digits = sum(len(v) - 2 for kind, v in element if kind == "str" and v[1:-1].isdigit())
    if digits >= MAP_LIMIT:
        count += digits
    return count


RUN_TOKEN = re.compile(r"""
    (?P<com> //[^\n]* | /\*.*?\*/ )
  | (?P<str> "(?:\\.|[^"\\\n])*" )
  | (?P<chr> '(?:\\.|[^'\\\n])+' )
  | (?P<num> (?<![\w.])(?:0[xX][0-9a-fA-F]+[uUlL]*|(?:\d+(?:\.\d*)?|\.\d+)(?:[eE][-+]?\d+)?[fFuUlL]*)(?![\w.]) )
  | (?P<op> [\[\]\n] )""", re.S | re.X)


def longest_run(text, python=False):
    """(numbers, first line) of the run of neighbouring lines that holds the most numbers."""
    if python:
        text = re.sub(r"#[^\n]*", "", text)
    best, total, start, last, line, subscript = (0, 0), 0, 0, None, 1, 0
    for m in RUN_TOKEN.finditer(text):
        kind, v = m.lastgroup, m.group()
        count = 0
        if kind == "op":
            line += v == "\n"
            if not python:          # in Python a list literal is written with brackets
                subscript = max(subscript + {"[": 1, "]": -1}.get(v, 0), 0)
        elif kind == "com":
            line += v.count("\n")
        elif kind == "str":
            count = sum(1 for e in C_ESCAPE.finditer(v) if (e[1] and int(e[1], 16)) or (e[2] and int(e[2], 8)))
        elif not subscript:
            count = int(_nonzero(v) if kind == "num" else v != "'\\0'")
        if count:
            if last is None or line - last > RUN_GAP + 1:
                total, start = 0, line
            total, last = total + count, line
            if total > best[0]:
                best = (total, start)
    return best


def data_tables(text):
    """(line, name, values) of each "= {...}" or "= "..."" initialiser that holds too many values: DATA_LIMIT or
    more, and any at all after EXE_DATA, whose numbers come from the player's exe."""
    toks = [(m.lastgroup, m.group(), m.start()) for m in C_TOKEN.finditer(text) if m.lastgroup != "skip"]
    found, i, start = [], 0, 0
    while i < len(toks):
        v = toks[i][1]
        if v == "=" and i + 1 < len(toks) and (toks[i + 1][1] == "{" or toks[i + 1][0] == "str"):
            values, element, braces, parens, j = 0, [], 0, 0, i + 1
            while j < len(toks):
                kind, t, _pos = toks[j]
                if braces == 0 and t == ";":
                    break
                if parens == 0 and t in ("{", "}", ","):
                    values += _element_values(element)
                    element = []
                    braces += {"{": 1, "}": -1, ",": 0}[t]
                    if braces < 0:
                        break
                else:
                    parens += {"(": 1, "[": 1, ")": -1, "]": -1}.get(t, 0)
                    element.append((kind, t))
                j += 1
            values += _element_values(element)
            if values >= (1 if any(t == "EXE_DATA" for _k, t, _pos in toks[start:i]) else DATA_LIMIT):
                head, depth = [], 0
                for kind, t, _pos in toks[start:i]:
                    depth += {"[": 1, "]": -1}.get(t, 0)
                    if kind == "id" and depth == 0 and t != "EXE_DATA":
                        head.append(t)
                found.append((text.count("\n", 0, toks[i][2]) + 1, head[-1] if head else "?", values))
            i = j
            continue
        if v in (";", "{", "}"):
            start = i + 1
        i += 1
    return found


def scan_data(rel, text, findings):
    if rel.startswith(RUN_ROOTS) and rel.lower().endswith(RUN_EXT) and (rel, "g_exeDataTable") not in ALLOW_DATA:
        numbers, line = longest_run(text, rel.endswith(".py"))
        allowed = ALLOW_RUNS.get(rel, RUN_LIMIT)
        if numbers > allowed:
            findings.append(f"{rel}:{line}: {numbers} numbers on neighbouring lines (at most {allowed}): game data "
                            "belongs in the player's exe; if this is code, read it and add the file to ALLOW_RUNS")
    if rel.startswith(DATA_ROOTS) and rel.lower().endswith(DATA_EXT):
        for line, name, values in data_tables(text):
            if (rel, name) not in ALLOW_DATA:
                findings.append(f"{rel}:{line}: data table in the source ({name}: {values} values): "
                                "load it from the player's exe (EXE_DATA, tools/exe_data.py)")


def tracked_files(root):
    out = subprocess.run(["git", "-C", root, "ls-files", "-z"], check=True, capture_output=True).stdout
    return [p for p in out.decode("utf-8", "surrogateescape").split("\0") if p]


def scan_text(label, text, findings):
    for n, line in enumerate(text.splitlines(), 1):
        for name, rx in RULES:
            for m in rx.finditer(line):
                if name == "email address" and (ALLOW_EMAIL.search(m.group(0))
                                                or label.startswith(ALLOW_EMAIL_PREFIXES)):
                    continue
                findings.append(f"{label}:{n}: {name}: {m.group(0)[:60]}")


def scan_tree(root):
    findings = []
    for rel in tracked_files(root):
        if rel in ALLOW_PATHS:
            continue
        path = os.path.join(root, rel)
        if os.path.islink(path) or not os.path.isfile(path):
            continue
        base = os.path.basename(rel).lower()
        ext = os.path.splitext(base)[1]
        if ext in RETAIL_EXT or base in RETAIL_NAMES or base.startswith("ssfn"):
            findings.append(f"{rel}: retail or proprietary file type")
        size = os.path.getsize(path)
        with open(path, "rb") as f:
            data = f.read()
        binary = b"\0" in data[:8192]
        in_media = rel.startswith(MEDIA_DIR)
        pic = rel.lower().endswith((".png", ".gif")) or data.startswith(PNG_MAGIC) or data.startswith(GIF_MAGICS)
        if in_media or pic:
            # docs/media/*.png and *.gif under 300 KB are the one allowed kind of binary; a picture anywhere else is not.
            ext = rel.lower()[-4:]
            if not (in_media and ext in (".png", ".gif") and "/" not in rel[len(MEDIA_DIR):]):
                findings.append(f"{rel}: only docs/media/*.png and *.gif pictures are allowed")
            elif ext == ".png" and not data.startswith(PNG_MAGIC):
                findings.append(f"{rel}: not a PNG file")
            elif ext == ".gif" and not data.startswith(GIF_MAGICS):
                findings.append(f"{rel}: not a GIF file")
            elif size > MAX_MEDIA_BYTES:
                findings.append(f"{rel}: picture over {MAX_MEDIA_BYTES} bytes ({size})")
            continue  # a picture is not scanned as text
        if size > MAX_ANY_BYTES:
            findings.append(f"{rel}: large file ({size} bytes)")
        elif binary and size > MAX_BINARY_BYTES:
            findings.append(f"{rel}: large binary ({size} bytes)")
        elif binary:
            findings.append(f"{rel}: binary file (only docs/media/*.png and *.gif is allowed)")
        if not binary:
            scan_text(rel, data.decode("utf-8", "replace"), findings)
            scan_data(rel, data.decode("utf-8", "replace"), findings)
        else:
            text = data.decode("latin-1")
            for name, rx in RULES:
                if name in ("private name", "machine name", "home path") and rx.search(text):
                    findings.append(f"{rel}: {name} inside a binary file")
    return findings


def _mask_identity(text):
    """Replace the maintainer's allowed address (matched by hash) with a neutral placeholder."""
    def sub(m):
        addr = m.group(0)
        return "maintainer@example.com" if hashlib.sha256(addr.lower().encode()).hexdigest() in ALLOW_COMMIT_IDENTITY_SHA256 else addr
    return re.sub(r"[A-Za-z0-9._%+-]+@[A-Za-z0-9.-]+\.[A-Za-z]{2,}", sub, text)


def scan_history(root):
    findings = []
    out = subprocess.run(["git", "-C", root, "log", "--format=%H%x1f%an <%ae>%x1f%cn <%ce>%x1f%B%x1e"],
                         check=True, capture_output=True).stdout.decode("utf-8", "replace")
    for rec in out.split("\x1e"):
        rec = rec.strip()
        if not rec:
            continue
        sha, author, committer, body = (rec.split("\x1f", 3) + [""] * 4)[:4]
        scan_text(f"commit {sha[:10]} author/committer", _mask_identity(author + "\n" + committer), findings)
        scan_text(f"commit {sha[:10]} message", _mask_identity(body), findings)
    return findings


def self_test():
    with tempfile.TemporaryDirectory(dir=os.environ.get("SCAN_TMP")) as d:
        def git(*a):
            subprocess.run(["git", "-C", d, *a], check=True, capture_output=True)
        git("init", "-q")
        bad = {"a.txt": "see /home/" + "someone/x and " + "me@" + "host.org",
               "b.txt": "token = \"" + "A" * 24 + "\"",
               "c.lgp": "x", "d.txt": "DESKTOP" + "-ABC123"}
        for name, text in bad.items():
            with open(os.path.join(d, name), "w") as f:
                f.write(text)
        with open(os.path.join(d, "big.o"), "wb") as f:
            f.write(b"\0" * (MAX_BINARY_BYTES + 1))
        with open(os.path.join(d, "small.o"), "wb") as f:
            f.write(b"\0\1\2")
        os.makedirs(os.path.join(d, "docs", "media"))
        for rel, size in (("docs/media/ok.png", 1000), ("docs/media/huge.png", MAX_MEDIA_BYTES + 1)):
            with open(os.path.join(d, rel), "wb") as f:
                f.write(PNG_MAGIC + b"\0" * size)
        with open(os.path.join(d, "docs", "media", "x.gif"), "wb") as f:
            f.write(b"GIF89a\0")
        with open(os.path.join(d, "docs", "media", "huge.gif"), "wb") as f:
            f.write(b"GIF89a" + b"\0" * MAX_MEDIA_BYTES)
        with open(os.path.join(d, "stray.gif"), "wb") as f:
            f.write(b"GIF89a\0")
        with open(os.path.join(d, "stray.png"), "wb") as f:
            f.write(PNG_MAGIC + b"\0" * 10)
        numbers = ", ".join(str(n) for n in range(1, DATA_LIMIT + 1))
        sources = {
            # flagged: plain numbers, escaped bytes, a map written as digits, a struct with a pointer in it
            "game/numbers.cpp": "int bad_numbers[] = {" + ", ".join(["0xe0"] * DATA_LIMIT) + "};",
            "port/bytes.c": 'static char bad_bytes[] = "' + "\\x41" * DATA_LIMIT + '";',
            "port/map.c": 'char bad_map[] = "' + "0123" * 16 + '" "' + "4" * MAP_LIMIT + '";',
            "game/mixed.cpp": "S bad_mixed = {{ {\"a.hrc\", " + numbers + "} }};",
            "game/storage.cpp": "S bad_storage[2] EXE_DATA = {{\"a\", 5, &g_x[2]}, {\"b\", 0, &g_x[3]}};",
            # not flagged: storage, zeros, one number too few, address offsets, an allowed table
            "game/fine.cpp": "int fine_a[64] EXE_DATA;\nint fine_b[] = {" + "0, " * 64 + "0x0, 0.0f};\n"
                             "int fine_c[] = {" + ", ".join(["1"] * (DATA_LIMIT - 1)) + "}; // = {" + numbers + "}\n"
                             "int fine_d[] EXE_DATA = {" + ", ".join(["(int)(g_names + 24)"] * 48) + "};",
            "port/3ds/ui_draw.c": "static const Btn k_btn[] = {" + numbers + "};",
        }
        # the same data written so that no single "= {...}" holds it: the run rule finds each
        many = [str(n) for n in range(1, 201)]
        row = ", ".join(many)
        pieces = {
            "game/no_equals.cpp": "int a[] {" + row + "};",
            "game/table.inc": row,
            "game/macro.cpp": "#define VALUES " + row + "\nint a[] = { VALUES };",
            "game/rows.cpp": "".join("ROW(&g_x, %s)\n" % n for n in many),
            "game/split.cpp": "".join("// GLOBAL: FF7 0x%x\nint a%d[31] = {%s};\n" % (i, i, ", ".join(many[:31]))
                                      for i in range(20)),
            "port/bytes.S": ".byte " + row,
            "game/table.hh": "const int a[] = {" + row + "};",
            "game/assign.cpp": "".join("    z[%d] = %s;\n" % (i, n) for i, n in enumerate(many)),
            "game/copy.cpp": 'memcpy(z, "' + "\\x41" * 200 + '", 200);',
            "tools/table.py": "A = [" + row + "]",
        }
        sources.update(pieces)
        # not flagged: a run up to the limit, subscripts, comments, two runs apart
        half = ", ".join(many[:RUN_LIMIT])
        sources["game/fine_run.cpp"] = ("f(" + half + ");\n// " + row + "\n\n\n\ng(z[1] + z[2], " + "z[3], " * 200
                                        + "0);\n\n\n\nf(" + half + ");")
        for rel, text in sources.items():
            os.makedirs(os.path.dirname(os.path.join(d, rel)), exist_ok=True)
            with open(os.path.join(d, rel), "w") as f:
                f.write(text + "\n")
        git("add", "-A")
        found = "\n".join(scan_tree(d))
        want = ["home path", "email address", "secret or token", "machine name",
                "retail or proprietary", "large binary", "small.o: binary file",
                "huge.png: picture over", "huge.gif: picture over", "stray.png: only docs/media", "stray.gif: only docs/media",
                f"bad_numbers: {DATA_LIMIT} values", f"bad_bytes: {DATA_LIMIT} values", "bad_map:",
                f"bad_mixed: {DATA_LIMIT} values",
                "bad_storage: 1 values"]
        want += [rel + ":" for rel in pieces]
        missing = [k for k in want if k not in found]
        if missing:
            print("self-test FAILED, missing:", missing)
            return 1
        if "fine" in found or "k_btn" in found:
            print("self-test FAILED: a source without a data table was flagged:", found)
            return 1
        if "ok.png" in found or "x.gif" in found:
            print("self-test FAILED: a small docs/media PNG or GIF was flagged")
            return 1
    print("self-test ok")
    return 0


def main(argv):
    if "--self-test" in argv:
        return self_test()
    root = subprocess.run(["git", "rev-parse", "--show-toplevel"], check=True, capture_output=True,
                          text=True).stdout.strip()
    findings = scan_tree(root)
    if "--history" in argv:
        findings += scan_history(root)
    for f in findings:
        print(f)
    print(f"publication_scan: {len(findings)} finding(s)")
    return 1 if findings else 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
