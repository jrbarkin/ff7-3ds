#!/usr/bin/env python3
"""Find functions whose declarations disagree in a way that changes the ARM calling convention.

    tools/proto_abi_check.py [--json out.json] [--self-test] [PATH ...]      (default: game/ and port/)

The decomp repeats some prototypes locally in a .cpp file instead of including the header, and a few of those
copies differ from the definition: `float z` where the definition has `int depth`, say. On x86 (MSVC __cdecl)
every argument is a 4-byte stack slot, so the PC game never noticed. The 3DS build uses the hard-float EABI: a
float argument or result travels in s0..s15 and an int in r0..r3 or on the stack, so the callee reads the wrong
registers and every later stack argument is off by one slot. Gfx_EmitFlatRect was the first case found: the battle
menu's copy says `float z`, the caller put z in s0 and the render object in the depth slot, and the callee took its
render object from stale stack (0xBF800000, -1.0f): "unmapped Read32 @ 0xBF80002C" in Azahar, a data abort on the
console. The linker does not compare the declarations of an extern "C" function across files.

The tool reads every file-scope declaration and definition (not calls; brace depth, with extern "C" { } not
counted) in .c/.cpp/.h files, gives each parameter and the result an ABI class (f float, d double, l 64-bit
integer, i anything else that fits a core register: integers, enums, pointers, arrays; s:<name> a struct passed
by value; ... variadic), resolving `typedef float X;`-style aliases, and reports every function name whose
declarations have more than one class signature. Names declared static are per file and skipped; `()` in a .c
file (an unprototyped declaration) is skipped too, and so are the files port/exclude/*.txt keeps out of the build
(--all reads them). Each declaration is compared with the definition when the tree has one:
  ABI      a parameter or the result in another class, or fewer parameters than the definition: exit 1;
  extra    the definition's parameters plus trailing core-register ones: listed, harmless on ARM (the callee never
           reads them and the caller pops its own stack);
  known    a name in KNOWN below, with the reason it is safe: listed.
"""
import argparse
import json
import re
import sys
from pathlib import Path

REPO = Path(__file__).resolve().parent.parent
QUALS = {"const", "volatile", "extern", "inline", "__inline", "__forceinline", "register", "struct", "enum",
         "union", "__cdecl", "__stdcall", "__fastcall", "_cdecl", "_stdcall", "signed", "WINAPI", "CALLBACK",
         "APIENTRY", "PASCAL", "FAR", "NEAR", "__declspec"}
NOT_TYPES = {"return", "else", "case", "goto", "sizeof", "new", "delete", "if", "while", "for", "switch", "do",
             "typedef", "using", "namespace", "operator", "define"}
INT64 = {"__int64", "int64_t", "uint64_t", "s64", "u64", "LONGLONG", "ULONGLONG", "DWORDLONG", "LONG64"}
KNOWN = {
    "Blit_MapRgb24ViaRampTables": "graphics_driver_context_fields.cpp declares it () only to put its address in the "
                                  "export table; every call goes through the table's casts",
    "Pfile_LoadRsdTexture": "lmd.cpp passes the 12-byte result's address itself and uses the returned pointer; GCC "
                            "passes a hidden result pointer in r0 and returns it in r0 for every aggregate return, "
                            "so this matches (AAPCS does not promise the returned r0)",
}
DECL = re.compile(r"(?P<pre>[A-Za-z_][\w\s\*&]*?)\b(?P<name>[A-Za-z_]\w*)\s*\((?P<params>[^()]*)\)\s*(?P<end>[;{]|const\b)")


def strip_code(text):
    """Comments, strings and preprocessor lines blanked (newlines kept, so offsets map to lines)."""
    out = []
    i, n = 0, len(text)
    while i < n:
        c = text[i]
        if text.startswith("//", i):
            j = text.find("\n", i)
            j = n if j < 0 else j
            out.append(" " * (j - i))
            i = j
        elif text.startswith("/*", i):
            j = text.find("*/", i + 2)
            j = n if j < 0 else j + 2
            out.append(re.sub(r"[^\n]", " ", text[i:j]))
            i = j
        elif c in "\"'":
            j = i + 1
            while j < n and text[j] != c and text[j] != "\n":
                j += 2 if text[j] == "\\" else 1
            out.append(c + " " * (min(j, n) - i - 1) + (c if j < n else ""))
            i = j + 1
        elif c == "#" and (i == 0 or text[i - 1] == "\n" or text[:i].rsplit("\n", 1)[-1].strip() == ""):
            j = i
            while True:  # the directive and its continuation lines
                k = text.find("\n", j)
                k = n if k < 0 else k
                if k > 0 and text[k - 1] == "\\" and k < n:
                    j = k + 1
                    continue
                break
            out.append(re.sub(r"[^\n]", " ", text[i:k]))
            i = k
        else:
            out.append(c)
            i += 1
    return "".join(out)


def file_scope(text):
    """The text with everything inside function bodies, struct/union/enum bodies and initialisers blanked;
    extern "C" { ... } bodies and namespaces stay (their contents are file scope)."""
    out = list(text)
    stack = []  # True for a block whose contents are file scope
    for m in re.finditer(r"[{}]", text):
        if m.group() == "{":
            head = text[max(0, m.start() - 40):m.start()]
            transparent = bool(re.search(r'extern\s+"\s*"\s*$|namespace\s+\w*\s*$', head))  # strings are blanked
            stack.append((transparent, m.start()))
        elif stack:
            transparent, start = stack.pop()
            if not transparent and all(t for t, _ in stack):
                for k in range(start + 1, m.start()):
                    if out[k] != "\n":
                        out[k] = " "
    return "".join(out)


def typedefs(texts):
    """{alias: class} for typedefs of float, double and 64-bit integers."""
    table = {}
    for text in texts:
        for m in re.finditer(r"\btypedef\s+([\w\s]+?)\s+(\w+)\s*;", text):
            base = m.group(1).split()
            if base and base[-1] in ("float", "double"):
                table[m.group(2)] = "f" if base[-1] == "float" else "d"
            elif "long long" in " ".join(base) or (base and base[-1] in INT64):
                table[m.group(2)] = "l"
    for name in INT64:
        table.setdefault(name, "l")
    return table


def classify(decl, aliases, structs):
    """ABI class of one parameter or result type (with or without a parameter name)."""
    decl = re.sub(r"\[[^\]]*\]", "*", decl)  # an array parameter is a pointer
    if "*" in decl or "&" in decl:
        return "i"
    words = [w for w in re.findall(r"\w+", decl) if w not in QUALS]
    if not words:
        return "i"
    if len(words) > 1 and not (len(words) == 2 and words[0] in ("unsigned", "long", "short")):
        words = words[:-1]  # drop the parameter name
    joined = " ".join(words)
    if "double" in words:
        return "d"
    if "float" in words:
        return "f"
    if "long long" in joined or any(w in INT64 for w in words):
        return "l"
    for w in words:
        if w in aliases:
            return aliases[w]
    for w in words[:2]:
        if w in structs:
            return "s:" + w
    return "i"


def params_sig(params, aliases, structs, is_c):
    p = params.strip()
    if p == "" and is_c:
        return None  # unprototyped
    if p in ("", "void"):
        return ()
    out = []
    for part in p.split(","):
        part = re.sub(r"=.*", "", part).strip()  # C++ default argument
        out.append("..." if part == "..." else classify(part, aliases, structs))
    return tuple(out)


def excluded():
    """Files port/exclude/*.txt removes from the build, as the Makefile reads them."""
    out = set()
    for f in sorted((REPO / "port/exclude").glob("*.txt")):
        for line in f.read_text().splitlines():
            line = line.split("#", 1)[0].strip()
            if line:
                out.add(str((REPO / line).resolve()))
    return out


def scan(paths, include_excluded=False):
    skip = set() if include_excluded else excluded()
    files = []
    for root in paths:
        root = Path(root)
        if root.is_file():
            files.append(root)
        else:
            files += sorted(p for p in root.rglob("*") if p.suffix in (".c", ".cpp", ".h", ".hpp"))
    files = [f for f in files if str(f.resolve()) not in skip]
    texts = {f: strip_code(f.read_text(errors="replace")) for f in files}
    aliases = typedefs(texts.values())
    structs = set()
    for t in texts.values():
        structs.update(re.findall(r"\btypedef\s+struct\s+\w*\s*\{[^{}]*\}\s*(\w+)\s*;", t))
        structs.update(re.findall(r"\bstruct\s+(\w+)\s*\{", t))
    decls = {}
    for f, text in texts.items():
        scoped = file_scope(text)
        is_c = f.suffix == ".c"
        for m in DECL.finditer(scoped):
            pre = m.group("pre").split()
            name = m.group("name")
            if not pre or name in NOT_TYPES or pre[-1] in NOT_TYPES or "static" in pre or "typedef" in pre:
                continue
            if any(w in NOT_TYPES for w in pre):
                continue
            if name in QUALS or re.fullmatch(r"[A-Z0-9_]+", name):
                continue  # a macro-like name (DECLARE_INTERFACE_, STDMETHOD and the like)
            ret = " ".join(w for w in pre if w != "extern")
            if not re.search(r"\w", ret):
                continue
            sig = params_sig(m.group("params"), aliases, structs, is_c)
            if sig is None:
                continue
            line = text.count("\n", 0, m.start("name")) + 1
            rel = f.relative_to(REPO) if REPO in f.resolve().parents else f
            decls.setdefault(name, []).append({"file": str(rel), "line": line, "def": m.group("end") != ";",
                                               "ret": classify(ret, aliases, structs),
                                               "params": list(sig), "text": " ".join(m.group(0).split())[:200]})
    bad = {}
    for name, ds in decls.items():
        sigs = {(d["ret"], tuple(d["params"])) for d in ds}
        if len(sigs) < 2:
            continue
        defs = [d for d in ds if d["def"]]
        kind = "known" if name in KNOWN else "ABI"
        if kind == "ABI" and len(defs) == 1 and len({(d["ret"], tuple(d["params"])) for d in defs}) == 1:
            ref = defs[0]
            n = len(ref["params"])
            if all(d["ret"] == ref["ret"] and d["params"][:n] == ref["params"]
                   and all(p == "i" for p in d["params"][n:]) for d in ds):
                kind = "extra"
        bad[name] = {"kind": kind, "reason": KNOWN.get(name, ""), "decls": ds}
    return bad, decls


def self_test():
    import tempfile
    with tempfile.TemporaryDirectory() as tmp:
        tmp = Path(tmp)
        (tmp / "api.h").write_text("typedef float D3DVALUE;\nint __cdecl Emit(int x, int depth, int obj);\n"
                                   "float Scale(int a);\nvoid Same(char *p, unsigned n);\nvoid Alias(D3DVALUE v);\n")
        (tmp / "a.cpp").write_text('extern "C" {\nint __cdecl Emit(int x, float z, int obj);\n'
                                   "int Emit(int x, int depth, int obj) { return Emit(x, 0, obj); }\n"
                                   "void Same(char *q, unsigned int m) { int Local(float f); }\n"
                                   "void Alias(float v);\n}\nstatic int Emit2(float a) { return 0; }\n")
        (tmp / "b.cpp").write_text("int Scale(int a);\nstatic int Emit2(int a);\n/* int Same(float); */\n"
                                   "void f(void) { Scale(3); }\n")
        bad, decls = scan([tmp])
        checks = [("Emit: float z vs int depth", "Emit" in bad and bad["Emit"]["kind"] == "ABI"),
                  ("Scale: float vs int result", "Scale" in bad),
                  ("Same: same classes, different spelling", "Same" not in bad),
                  ("Alias: typedef float = float", "Alias" not in bad),
                  ("Emit2: static, per file", "Emit2" not in bad),
                  ("Local: block-scope declaration not read", "Local" not in decls),
                  ("calls are not declarations", len(decls["Scale"]) == 2)]
    ok = True
    for what, cond in checks:
        print("%s %s" % ("ok  " if cond else "FAIL", what))
        ok &= cond
    return 0 if ok else 1


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("paths", nargs="*", help="files or folders (default: game and port)")
    ap.add_argument("--json", help="write the mismatches here")
    ap.add_argument("--self-test", action="store_true")
    ap.add_argument("--all", action="store_true", help="also read the files port/exclude keeps out of the build")
    a = ap.parse_args(argv)
    if a.self_test:
        return self_test()
    bad, decls = scan(a.paths or [REPO / "game", REPO / "port"], a.all)
    for name in sorted(bad, key=lambda k: (bad[k]["kind"] != "ABI", k)):
        print("%s %s: %d declarations disagree%s" % (bad[name]["kind"], name, len(bad[name]["decls"]),
                                                    " (%s)" % bad[name]["reason"] if bad[name]["reason"] else ""))
        for d in bad[name]["decls"]:
            print("  %s:%d  ret %s (%s)  %s" % (d["file"], d["line"], d["ret"], ",".join(d["params"]), d["text"]))
    if a.json:
        Path(a.json).write_text(json.dumps(bad, indent=1))
    abi = [k for k in bad if bad[k]["kind"] == "ABI"]
    print("proto_abi_check: %d functions; %d with declarations that disagree in the ARM ABI, %d harmless or known"
          % (len(decls), len(abi), len(bad) - len(abi)))
    return 1 if abi else 0


if __name__ == "__main__":
    sys.exit(main())
