#!/usr/bin/env python3
"""Map the decomp's retail (1.00) global addresses to the Steam Edition's ff7_en (1.02) addresses.

The decomp marks every global with `// GLOBAL: FF7 0x<retail address>`. The Steam ff7_en build
(`ff7/resources/ff7_1.02/ff7_en`, PE32, image base 0x400000) was linked differently, so the data
moved. This tool finds the move by content: it compiles nothing, it reads the port's own ELF
(build/target/ff7-3ds.elf: ILP32 little endian like the PC build, so initialised globals have the
same bytes), looks up every annotated global that has initial data, and searches the Steam
exe's data sections for those bytes. A unique, non-trivial match is an anchor: retail address ->
Steam address. Anchors form clusters of equal delta (the linker moved whole object files);
zero-initialised globals (the savemap, most state) have no bytes, so they are placed by the
delta of the nearest anchors and then checked in the live process by tools/pc_state.py.

    tools/pc_symbols.py anchors  [--elf build/target/ff7-3ds.elf] [--out FILE]   # anchors + clusters

Output default: tools/pc_symbols.json (committed; small): the clusters of equal delta and counts.
Result on the Steam build 21140793: every anchor has delta 0 (see docs/testing-pc.md).
Python 3 stdlib only. Read-only on the Steam install.
"""
import argparse
import json
import re
import struct
import sys
from pathlib import Path

REPO = Path(__file__).resolve().parent.parent
STEAM_EXE = Path.home() / ".local/share/Steam/steamapps/common/FINAL FANTASY VII Steam Edition/ff7/resources/ff7_1.02/ff7_en"
MAP_FILE = Path(__file__).with_name("pc_symbols.json")
GLOBAL_RE = re.compile(r"//\s*GLOBAL:\s*FF7\s+0x([0-9A-Fa-f]+)")
IDENT_RE = re.compile(r"([A-Za-z_][A-Za-z0-9_]*)\s*(?:\[[^\]]*\]\s*)*(?:=|;|\[)")


class Pe32:
    """The Steam ff7_en image: file bytes mapped at virtual addresses (sections only)."""

    def __init__(self, path=STEAM_EXE):
        self.raw = Path(path).read_bytes()
        d = self.raw
        pe = struct.unpack_from("<I", d, 0x3C)[0]
        nsec = struct.unpack_from("<H", d, pe + 6)[0]
        opt = struct.unpack_from("<H", d, pe + 20)[0]
        self.base = struct.unpack_from("<I", d, pe + 24 + 28)[0]
        self.sections = []
        for i in range(nsec):
            name, vs, va, rs, ro = struct.unpack_from("<8sIIII", d, pe + 24 + opt + 40 * i)
            self.sections.append((name.rstrip(b"\0").decode(), self.base + va, vs, ro, rs))
        self.image_size = max(va + max(vs, rs) for _, va, vs, _, rs in self.sections) - self.base

    def section_bytes(self, name):
        for n, va, vs, ro, rs in self.sections:
            if n == name:
                body = self.raw[ro:ro + min(rs, vs)]
                return va, body + b"\0" * (vs - len(body))
        raise KeyError(name)


def load_elf(path):
    d = Path(path).read_bytes()
    shoff = struct.unpack_from("<I", d, 0x20)[0]
    shentsize, shnum, shstrndx = struct.unpack_from("<HHH", d, 0x2E)
    secs = []
    for i in range(shnum):
        n, t, f, a, o, s, l, _inf, _al, _es = struct.unpack_from("<IIIIIIIIII", d, shoff + i * shentsize)
        secs.append({"n": n, "type": t, "addr": a, "off": o, "size": s, "link": l})
    stro = secs[shstrndx]["off"]
    for s in secs:
        e = d.index(b"\0", stro + s["n"])
        s["name"] = d[stro + s["n"]:e].decode()
    syms = {}
    for s in secs:
        if s["type"] != 2:
            continue
        strs = secs[s["link"]]
        for j in range(s["size"] // 16):
            nm, val, sz, info, _o, shn = struct.unpack_from("<IIIBBH", d, s["off"] + j * 16)
            if (info & 0xF) != 1 or not sz or shn >= len(secs):  # OBJECT symbols with a size
                continue
            e = d.index(b"\0", strs["off"] + nm)
            syms[d[strs["off"] + nm:e].decode()] = (val, sz, secs[shn])
    return d, syms


def annotated_globals(root=REPO / "game"):
    """name -> retail address, from the source comments (the first identifier after the comment)."""
    out = {}
    for path in sorted(root.rglob("*")):
        if path.suffix not in (".cpp", ".h", ".c"):
            continue
        lines = path.read_text(errors="replace").split("\n")
        for i, line in enumerate(lines):
            m = GLOBAL_RE.search(line)
            if not m:
                continue
            decl = ""
            for nxt in lines[i + 1:i + 6]:
                if nxt.lstrip().startswith("//"):
                    continue
                decl += " " + nxt.strip()
                if ";" in nxt or "=" in nxt:
                    break
            head = re.sub(r"\bEXE_DATA\b", "", re.split(r"=|;", decl, maxsplit=1)[0])
            idents = re.findall(r"[A-Za-z_][A-Za-z0-9_]*(?=\s*(?:\[|$))", head.strip())
            if idents:
                out.setdefault(idents[-1], int(m[1], 16))
    return out


def interesting(data):
    """Reject constant or near-constant blobs: they match anywhere."""
    return len(set(data)) >= 6


def find_anchors(elf_path, exe_path=STEAM_EXE):
    pe = Pe32(exe_path)
    d, syms = load_elf(elf_path)
    names = annotated_globals()
    haystacks = [pe.section_bytes(n) for n in (".data", ".rdata")]
    anchors = []
    for name, retail in names.items():
        if name not in syms:
            continue
        val, size, sec = syms[name]
        if sec["name"] not in (".data", ".rodata") or size < 12:
            continue
        data = d[sec["off"] + (val - sec["addr"]):sec["off"] + (val - sec["addr"]) + size]
        if not interesting(data):
            continue
        hits = []
        for va, hay in haystacks:
            i = hay.find(data)
            while i >= 0 and len(hits) < 3:
                hits.append(va + i)
                i = hay.find(data, i + 1)
        if len(hits) == 1:
            anchors.append({"name": name, "retail": retail, "pc": hits[0], "size": size,
                            "delta": hits[0] - retail})
    anchors.sort(key=lambda a: a["retail"])
    return anchors, len(names), pe


def clusters(anchors, min_run=3):
    """Maximal retail-address-ordered runs of anchors with the same delta."""
    runs = []
    for a in anchors:
        if runs and runs[-1]["delta"] == a["delta"]:
            runs[-1]["last"] = a["retail"]
            runs[-1]["n"] += 1
        else:
            runs.append({"delta": a["delta"], "first": a["retail"], "last": a["retail"], "n": 1})
    return [r for r in runs if r["n"] >= min_run]


def cmd_anchors(a):
    anchors, total, pe = find_anchors(a.elf, a.exe)
    runs = clusters(anchors, a.min_run)
    result = {"exe": str(a.exe), "image_base": pe.base, "annotated_globals": total,
              "anchors": len(anchors),
              "clusters": [{"delta": r["delta"], "first": r["first"], "last": r["last"], "anchors": r["n"]}
                           for r in runs]}
    Path(a.out).write_text(json.dumps(result, indent=1) + "\n")
    print(json.dumps({k: v for k, v in result.items() if k != "clusters"}))
    for r in result["clusters"]:
        print("retail 0x%08x..0x%08x  delta %+#x  (%d anchors)" % (r["first"], r["last"], r["delta"], r["anchors"]))
    return 0


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = ap.add_subparsers(dest="cmd", required=True)
    p = sub.add_parser("anchors")
    p.add_argument("--elf", default=str(REPO / "build/target/ff7-3ds.elf"))
    p.add_argument("--exe", default=str(STEAM_EXE))
    p.add_argument("--out", default=str(MAP_FILE))
    p.add_argument("--min-run", type=int, default=3)
    p.set_defaults(fn=cmd_anchors)
    a = ap.parse_args(argv)
    return a.fn(a)


if __name__ == "__main__":
    sys.exit(main())
