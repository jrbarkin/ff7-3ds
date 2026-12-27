#!/usr/bin/env python3
"""The game's data tables stay out of the source tree. Each is zeroed storage in .data (the EXE_DATA macro) that
port/3ds/exe_data.c fills at start from the player's own ff7_en, using port/3ds/exe_data_table.c.

    tools/exe_data.py table  [--elf build/target/ff7-3ds.elf] [--exe EXE]   # regenerate port/3ds/exe_data_table.c
    tools/exe_data.py verify --old OLD.elf --new NEW.elf --exe EXE
    tools/exe_data.py left   [--elf build/target/ff7-3ds.elf] [--exe EXE]   # data the build still carries

`left` reads the built program instead of the source, so it does not matter how a table was written: it lists
every global of 5 bytes or more that the table does not fill and that equals the exe's bytes where it belongs (its
"// GLOBAL:" address, or its distance from a neighbour of the same object file that has one). In a table with
pointers, only the other bytes are compared; a table without them that is only text is not listed. It also lists an
object file whose constants without a symbol (a function's local initialisers) sit anywhere in the exe's data. Run it
on every new build of the decomp; exit 1 if anything is listed. ALLOW_LEFT and ALLOW_UNNAMED name the exceptions.

`table` takes each EXE_DATA definition's address from its "// GLOBAL: FF7 0x..." comment and its size and pointer
words from the ELF. Every byte that is not a pointer is loaded, and the table carries one CRC32 per array over all
of them: a CRC32 of 4 bytes would give those bytes away. Build, run it, build again.

`verify` compares a build that carries the data (OLD) with one that loads it (NEW): for every data symbol of OLD,
NEW's bytes with the compiled table's exe ranges laid over them must equal OLD's, pointer words must resolve to the
same symbol and offset, and sizes must be unchanged. The spacing of neighbouring globals must be unchanged or be the
exe's own (tools/msvc_align.awk gives the build MSVC's alignment, which older builds lack). A global that is now
part of a larger object must be on FOLDED, with its bytes there. A loaded symbol that OLD does not have cannot be compared: it must be on NEW_ONLY, at the exe address noted there. It also checks that no
static constructor reads a loaded array. Each ELF needs its link map beside it (NAME.elf, NAME.map). Exit 1 and
the symbol's name on any difference. Python 3 stdlib only; read-only on the exe.
"""
import argparse
import bisect
import re
import struct
import sys
import zlib
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from pc_symbols import GLOBAL_RE, STEAM_EXE, Pe32, annotated_globals  # noqa: E402

REPO = Path(__file__).resolve().parent.parent
TABLE_C = REPO / "port/3ds/exe_data_table.c"
TABLE_SYMBOL = "g_exeDataTable"
CHECK_SYMBOL = "g_exeDataCheck"
PATCH_SYMBOL = "g_exeDataPatch"
SHT_SYMTAB, SHT_NOBITS, SHT_REL = 2, 8, 9
STT_OBJECT, STT_FUNC, STT_FILE = 1, 2, 4
R_POINTER = (2, 38)          # R_ARM_ABS32, R_ARM_TARGET1
R_BRANCH = (28, 29)          # R_ARM_CALL, R_ARM_JUMP24
DATA_SECTIONS = (".data", ".rodata", ".bss")


class Elf:
    def __init__(self, path):
        self.path = Path(path)
        d = self.raw = self.path.read_bytes()
        shoff = struct.unpack_from("<I", d, 0x20)[0]
        shentsize, shnum, shstrndx = struct.unpack_from("<HHH", d, 0x2E)
        self.sections = []
        for i in range(shnum):
            n, t, f, a, o, s, l, inf, _al, _es = struct.unpack_from("<10I", d, shoff + i * shentsize)
            self.sections.append(dict(n=n, type=t, flags=f, addr=a, off=o, size=s, link=l, info=inf))
        names = self.sections[shstrndx]["off"]
        for s in self.sections:
            s["name"] = self._cstr(names + s["n"])
        self.symbols = []    # (name, value, size, type, bind, section name, source file of a local)
        for s in self.sections:
            if s["type"] != SHT_SYMTAB:
                continue
            strs, source = self.sections[s["link"]]["off"], ""
            for j in range(s["size"] // 16):
                nm, val, size, info, _o, shn = struct.unpack_from("<IIIBBH", d, s["off"] + j * 16)
                name, typ, bind = self._cstr(strs + nm), info & 0xF, info >> 4
                if typ == STT_FILE:
                    source = name
                sec = self.sections[shn]["name"] if 0 < shn < len(self.sections) else ""
                self.symbols.append((name, val, size, typ, bind, sec, source if bind == 0 else ""))
        self.relocs = {}     # address of the word -> (type, symbol index)
        for s in self.sections:
            if s["type"] == SHT_REL and self.sections[s["info"]]["name"] in (".data", ".rodata", ".text"):
                for off, info in struct.iter_unpack("<II", d[s["off"]:s["off"] + s["size"]]):
                    self.relocs[off] = (info & 0xFF, info >> 8)
        self.reloc_addrs = sorted(self.relocs)
        self.alloc = sorted((s["addr"], s["size"], s) for s in self.sections
                            if s["flags"] & 2 and s["size"] and s["name"] not in (".tbss", ".tdata"))
        # for resolving pointers: sized objects and functions, then bare labels
        sized, self.labels = {}, {}
        for name, val, size, typ, bind, sec, _src in self.symbols:
            if not sec or not name or name.startswith("$"):
                continue
            if typ in (STT_OBJECT, STT_FUNC) and size:
                rank = (bind == 0, name)
                if val not in sized or rank < sized[val][0]:
                    sized[val] = (rank, size, name)
            elif typ != 3:
                self.labels[val] = min(name, self.labels.get(val, name))
        self.sized_addrs = sorted(sized)
        self.sized = sized

    def _cstr(self, off):
        return self.raw[off:self.raw.index(b"\0", off)].decode("utf-8", "replace")

    def section_at(self, addr):
        i = bisect.bisect_right(self.alloc, (addr, 1 << 40)) - 1
        if i >= 0 and addr < self.alloc[i][0] + self.alloc[i][1]:
            return self.alloc[i][2]
        return None

    def read(self, addr, size):
        s = self.section_at(addr)
        if s is None:
            raise ValueError("%s: no section at %#x" % (self.path.name, addr))
        if s["type"] == SHT_NOBITS:
            return bytes(size)
        o = s["off"] + addr - s["addr"]
        return self.raw[o:o + size]

    def data_symbols(self):
        """key -> (address, size, section). Locals are keyed by source file too."""
        out, seen = {}, {}
        for name, val, size, typ, bind, sec, src in self.symbols:
            if typ == STT_OBJECT and size and sec in DATA_SECTIONS:
                key = (src, name)
                seen[key] = seen.get(key, 0) + 1
                out[(src, name, seen[key])] = (val, size, sec)
        return out

    def relocs_in(self, addr, size):
        i = bisect.bisect_left(self.reloc_addrs, addr)
        while i < len(self.reloc_addrs) and self.reloc_addrs[i] < addr + size:
            yield self.reloc_addrs[i]
            i += 1

    def resolve(self, value):
        """What a pointer word points at, in terms that survive a relink."""
        i = bisect.bisect_right(self.sized_addrs, value) - 1
        if i >= 0:
            base = self.sized_addrs[i]
            _rank, size, name = self.sized[base]
            if value < base + size:
                return ("symbol", name, value - base)
        if value in self.labels:
            return ("label", self.labels[value])
        s = self.section_at(value)
        if s is None:
            return ("value", value)
        if s["name"] == ".rodata":
            end = self.raw.index(b"\0", s["off"] + value - s["addr"])
            return ("string", self.raw[s["off"] + value - s["addr"]:end])
        return ("anonymous", s["name"], self.read(value, 16))


def pe_read(pe, va, size):
    """size bytes at a virtual address of the exe (zeros past a section's file bytes), or None."""
    for _n, v, vs, ro, rs in pe.sections:
        if v <= va and va + size <= v + max(vs, rs):
            o = va - v
            b = pe.raw[ro + o:ro + min(rs, o + size)] if o < rs else b""
            return b + bytes(size - len(b))
    return None


def excluded_files(repo=REPO):
    out = set()
    for f in (repo / "port/exclude").glob("*.txt"):
        out.update(filter(None, (re.sub("#.*", "", line).strip() for line in f.read_text().splitlines())))
    return out


def definitions(repo=REPO):
    """(file, symbol, address or None) of every EXE_DATA definition in the built sources."""
    skip = excluded_files(repo)
    out = []
    for root in ("game", "port"):
        for path in sorted((repo / root).rglob("*")):
            rel = path.relative_to(repo).as_posix()
            if path.suffix not in (".c", ".cpp") or rel in skip:
                continue
            address, decl = None, ""
            for line in path.read_text(errors="replace").split("\n"):
                text = line.strip()
                m = GLOBAL_RE.search(text)
                if m:
                    address, decl = int(m[1], 16), ""
                    continue
                if not text or text.startswith(("//", "#", "/*", "*")):
                    continue
                decl = (decl + " " + text).strip()
                if re.search(r"\bEXE_DATA\b", decl):
                    head = decl.split("EXE_DATA")[0]
                    name = re.findall(r"[A-Za-z_]\w*", re.sub(r"\[[^\]]*\]", " ", head))[-1]
                    out.append((rel, name, address))
                    address, decl = None, ""
                    # an initialiser that keeps pointers runs on to its closing "};"
                elif text.endswith((";", "{", "}")):
                    decl = ""
                    if not text.endswith("{"):
                        address = None
    return out


TEXT = frozenset(range(32, 127)) | {0, 9, 10, 13}
ALLOW_LEFT = {
    "g_BattleFxSpecialJammerEffectResourceNames": "a file name written as bytes",
    "g_BattleTimingScaleFactor": "one constant (a double)",
}
ALLOW_UNNAMED = {"highway_hud_render_setup.cpp.o": "the powers of ten of a number printer"}
# Loaded symbols that the program before the change does not have, so verify cannot compare them: where each one's
# bytes come from in the exe. They were templates local to the submarine's start-up function, now file globals. The
# exe builds them in code and copies them over these addresses, whose .data holds the same bytes but for one word of
# g_SubmarineTableEntriesInit (port/3ds/exe_data.c).
NEW_ONLY = {
    "g_SubmarineLevel0MapInit": 0x986014, "g_SubmarineLevel0RecordInit": 0x98b6f0, "g_SubmarineLevel0RouteTableInit": 0x98bef0,
    "g_SubmarineLevel1MapInit": 0x985010, "g_SubmarineLevel1RecordInit": 0x98def8, "g_SubmarineLevel1RouteTableInit": 0x98e6f8,
    "g_SubmarineLevel2MapInit": 0x98400c, "g_SubmarineLevel2RecordInit": 0x990700, "g_SubmarineLevel2RouteTableInit": 0x990f00,
    "g_SubmarineLevel3MapInit": 0x983008, "g_SubmarineLevel3RecordInit": 0x992f08, "g_SubmarineLevel3RouteTableInit": 0x993708,
    "g_SubmarineLevel4MapInit": 0x982004, "g_SubmarineLevel4RecordInit": 0x995710, "g_SubmarineLevel4RouteTableInit": 0x995f10,
    "g_SubmarineLevel5MapInit": 0x981000, "g_SubmarineLevel5RecordInit": 0x997f18, "g_SubmarineLevel5RouteTableInit": 0x998718,
    "g_SubmarineLookupTableXInit": 0x987148, "g_SubmarineLookupTableYInit": 0x987100,
    "g_SubmarineLookupTableZInit": 0x987190, "g_SubmarineBatchCountTableInit": 0x9871d8,
    "g_SubmarineTableEntriesInit": 0x987220, "g_SubmarineModelVertexDataInit": 0x98a1a8,
    "g_SubmarineSpeedScaleTableInit": 0x9870b0, "g_SubmarineOffsetTableInit": 0x987408,
    "g_SubmarineIndexTableInit": 0x987438, "g_SubmarinePointColorsInit": 0x987458,
    "g_SubmarineConnectorColorsInit": 0x987478,
}


def without(data, holes):
    """data with the pointer words at these offsets blanked."""
    out = bytearray(data)
    for h in holes:
        out[h:h + 4] = bytes(len(out[h:h + 4]))
    return bytes(out)


def unnamed_left(elf, pe, entries):
    """(name, address, size) per object file whose constants without a symbol sit verbatim in the exe's data: the
    local initialisers of a function, which have no symbol for left_behind to walk. String sections are skipped."""
    image = b"".join(pe.raw[ro:ro + rs] for n, _v, _vs, ro, rs in pe.sections if n in (".rdata", ".data"))
    taken = [(val, val + size) for _n, val, size, _t, _b, sec, _s in elf.symbols if size and sec in DATA_SECTIONS]
    taken += [(dst, dst + n) for dst, _va, n, _array in entries]
    taken += [(at, at + 4) for at in elf.reloc_addrs]
    taken.sort()
    starts = [t[0] for t in taken]
    found = {}
    for start, size, section, obj in map_spans(elf):
        name = obj.rsplit("/", 1)[-1]
        if "/obj/" not in obj or ".str" in section or section.startswith(".bss") or name in ALLOW_UNNAMED:
            continue
        at = start
        for lo, hi in taken[max(bisect.bisect_right(starts, start) - 1, 0):] + [(start + size, start + size)]:
            gap = min(lo, start + size) - at
            if gap >= 12:
                data = elf.read(at, gap)
                for i in range(0, gap - 11, 4):
                    w = data[i:i + 12]
                    if 12 - w.count(0) >= 4 and len(set(w)) > 2 and not TEXT.issuperset(w) and w in image:
                        first, seen = found.setdefault(name, (at + i, set()))
                        seen.update(at + i + k for k in range(12) if w[k])
            at = max(at, hi)
            if at >= start + size:
                break
    return [("%s (constants without a symbol)" % n, first, len(seen)) for n, (first, seen) in sorted(found.items())]


def left_behind(elf, pe, entries):
    """(name, address, size) of the game data NEW still carries; entries are the table's (destination, va, ...)."""
    where = input_sections(elf)
    loaded = sorted((dst, dst + n) for dst, _va, n, _array in entries)
    starts = [lo for lo, _hi in loaded]
    noted = annotated_globals(REPO / "game")
    symbols = sorted((val, size, name, sec) for name, val, size, typ, _bind, sec, _src in elf.symbols
                     if typ == STT_OBJECT and size and sec in (".data", ".rodata"))
    anchors = {}     # input section -> [(address, exe address)]
    for dst, va, _n, _array in entries:
        anchors.setdefault(where(dst), []).append((dst, va))
    for val, _size, name, _sec in symbols:
        if name in noted:
            anchors.setdefault(where(val), []).append((val, noted[name]))
    for rows in anchors.values():
        rows.sort()
    found = []
    for val, size, name, _sec in symbols:
        holes = [r - val for r in elf.relocs_in(val, size)]
        data = without(elf.read(val, size), holes)
        if size <= 4 or not any(data) or (not holes and TEXT.issuperset(data)) or name in ALLOW_LEFT:
            continue
        i = bisect.bisect_right(starts, val + size - 1) - 1
        if i >= 0 and loaded[i][1] > val:
            continue
        rows = anchors.get(where(val), []) if where(val) is not None else []
        i = bisect.bisect_right(rows, (val, 1 << 40))
        places = [noted[name]] if name in noted else []
        suffix = re.search(r"_(00[0-9a-fA-F]{6})$", name)
        places += [int(suffix[1], 16)] if suffix else []
        places += [va + val - at for at, va in rows[max(i - 1, 0):i + 1]]
        if any(there is not None and without(there, holes) == data for there in (pe_read(pe, va, size) for va in places)):
            found.append((name, val, size))
    return found + unnamed_left(elf, pe, entries)


def cmd_left(a):
    elf, pe, errors = Elf(a.elf), Pe32(a.exe), []
    found = left_behind(elf, pe, read_table(elf, pe, errors))
    for e in errors:
        print("FAIL", e)
    for name, _val, size in found[:60]:
        print("FAIL %s: %d bytes of the exe's data are still compiled in (EXE_DATA)" % (name, size))
    print("left: %s" % ("%d table(s), %d bytes" % (len(found), sum(f[2] for f in found)) if found or errors else "ok"))
    return 1 if found or errors else 0


def non_pointer_runs(elf, addr, size):
    """(offset, size) of the parts of a symbol that are not pointer words."""
    out, start = [], 0
    for hole in [r - addr for r in elf.relocs_in(addr, size)] + [size]:
        if hole > start:
            out.append((start, hole - start))
        start = hole + 4
    return out


def cmd_table(a):
    elf, pe = Elf(a.elf), Pe32(a.exe)
    objects = {name: (val, size) for name, val, size, typ, bind, sec, _ in elf.symbols
               if typ == STT_OBJECT and bind and size and sec == ".data"}
    # a static or namespaced definition has no global symbol: it would silently stay zero
    hidden = {name for name, _v, size, typ, bind, sec, _ in elf.symbols
              if typ == STT_OBJECT and size and sec in DATA_SECTIONS and (not bind or name.startswith("_Z"))}
    tables, errors = {}, []
    for rel, name, va in definitions():
        if va is None:
            errors.append("%s: %s has no '// GLOBAL: FF7 0x...' comment" % (rel, name))
            continue
        if name not in objects:
            if any(h == name or re.search(r"%d%s(?!\w)" % (len(name), name), h) for h in hidden):
                errors.append("%s: %s: EXE_DATA needs a global symbol (not static, not in a namespace)" % (rel, name))
            else:
                errors.append("%s: %s: not in the ELF (not built or not linked), so it would not be loaded" % (rel, name))
            continue
        addr, size = objects[name]
        if pe_read(pe, va, size) is None:
            errors.append("%s: %s: %#x+%d is outside the exe" % (rel, name, va, size))
            continue
        runs = non_pointer_runs(elf, addr, size)
        data = b"".join(pe_read(pe, va + off, n) for off, n in runs)
        if not any(data):        # the storage is already zero
            continue
        if len(data) <= 4:
            errors.append("%s: %s: %d bytes to load: their CRC32 would give them away" % (rel, name, len(data)))
        tables[name] = (va, runs, zlib.crc32(data))
    for e in errors:
        print(e)
    if errors:
        return 1
    names = sorted(tables)
    ident = {n: "xd_%d" % i for i, n in enumerate(names)}
    lines = ["/* Generated by tools/exe_data.py table: do not edit. Where each data table sits in the player's ff7_en:",
             " * runs of bytes (destination, virtual address, size), then per table the number of its runs and the CRC32 of",
             " * all their bytes. No game data. */",
             '#include "exe_data.h"',
             ""]
    lines += ['extern unsigned char %s[] __asm__("%s");' % (ident[n], n) for n in names]
    order = sorted(names, key=lambda n: (tables[n][0], n))    # by exe address: the loader reads the file once
    lines += ["", "const ExeDataEntry %s[] = {" % TABLE_SYMBOL]
    for n in order:
        va, runs, _crc = tables[n]
        for off, size in runs:
            dst = ident[n] + (" + 0x%x" % off if off else "")
            lines.append("    {%s, 0x%08xu, 0x%xu}," % (dst, va + off, size))
    lines += ["};", "", "const ExeDataCheck %s[] = {" % CHECK_SYMBOL]
    lines += ["    {%du, 0x%08xu}," % (len(tables[n][1]), tables[n][2]) for n in order]
    lines += ["};",
              "const unsigned g_exeDataArrayCount = sizeof %s / sizeof %s[0];" % (CHECK_SYMBOL, CHECK_SYMBOL),
              ""]
    TABLE_C.write_text("\n".join(lines))
    runs = [r for t in tables.values() for r in t[1]]
    print("%d arrays, %d runs, %d bytes" % (len(names), len(runs), sum(r[1] for r in runs)))
    return 0


def map_spans(elf):
    """(address, size, section name, object file) of the data input sections, from the link map beside the ELF."""
    text = elf.path.with_suffix(".map").read_text()
    text = text[text.index("Linker script and memory map"):]
    found = re.finditer(r"^ (\.(?:data|rodata|bss)\S*)\s+0x([0-9a-f]+)\s+0x([0-9a-f]+)\s+(\S+)$", text, re.M)
    return sorted((int(m[2], 16), int(m[3], 16), m[1], m[4]) for m in found if int(m[3], 16))


def input_sections(elf):
    """A function address -> the object file's input section that holds it, from the link map beside the ELF. The
    globals of one input section keep their order and distance; the linker places separate sections freely."""
    spans = map_spans(elf)
    starts = [s[0] for s in spans]

    def lookup(addr):
        i = bisect.bisect_right(starts, addr) - 1
        return i if i >= 0 and addr < spans[i][0] + spans[i][1] else None
    return lookup


def read_table(elf, pe, errors):
    """The compiled table as (destination, exe address, size, array number), sorted by destination."""
    records = {}
    for symbol, fmt in ((TABLE_SYMBOL, "<III"), (CHECK_SYMBOL, "<II")):
        sym = [(v, s) for n, v, s, t, *_ in elf.symbols if n == symbol and t == STT_OBJECT]
        if not sym:
            errors.append("NEW has no %s" % symbol)
            return []
        records[symbol] = list(struct.iter_unpack(fmt, elf.read(*sym[0])))
    runs, entries, at = records[TABLE_SYMBOL], [], 0
    for array, (count, crc) in enumerate(records[CHECK_SYMBOL]):
        part, at = runs[at:at + count], at + count
        parts = [pe_read(pe, va, n) for _dst, va, n in part]
        owners = {elf.resolve(dst)[1] for dst, _va, _n in part}
        name = ", ".join(sorted(map(str, owners)))
        if len(part) != count or len(owners) != 1:
            errors.append("%s: the runs of array %d do not belong to one table" % (name, array))
        elif None in parts or zlib.crc32(b"".join(parts)) != crc:
            errors.append("%s: does not match the exe (CRC)" % name)
        elif sum(map(len, parts)) <= 4:
            errors.append("%s: a CRC32 over %d bytes gives them away" % (name, sum(map(len, parts))))
        entries += [(dst, va, n, array) for dst, va, n in part]
    if at != len(runs):
        errors.append("%s has %d runs, %s counts %d" % (TABLE_SYMBOL, len(runs), CHECK_SYMBOL, at))
    entries.sort()
    end = 0
    for dst, _va, n, _array in entries:
        name = elf.resolve(dst)
        if any(elf.read(dst, n)):
            errors.append("%s: NEW still holds data where the table loads it" % name[1])
        if dst < end or list(elf.relocs_in(dst, n)):
            errors.append("%s: table entry overlaps another or a pointer" % name[1])
        end = dst + n
    return entries


def read_patches(elf):
    """(address, bytes) of the port's own values that the loader writes over the tables (exe_data.c)."""
    out = []
    for name, val, size, typ, *_ in elf.symbols:
        if name == PATCH_SYMBOL and typ == STT_OBJECT:
            for dst, text, value, n in struct.iter_unpack("<IIII", elf.read(val, size)):
                if text:
                    s = elf.section_at(text)
                    chars = elf.raw[s["off"] + text - s["addr"]:elf.raw.index(b"\0", s["off"] + text - s["addr"])]
                    data = (bytes((c - 0x20) & 0xFF for c in chars) + b"\xff").ljust(n, b"\0")
                else:
                    data = struct.pack("<I", value)[:n]
                out.append((dst, data))
    return out


def constructor_reads(elf, loaded):
    """(constructor, symbol) for every loaded array that code reachable from a static constructor refers to."""
    funcs = sorted((v, s, n) for n, v, s, t, *_ in elf.symbols if t == STT_FUNC and s)
    starts = [f[0] for f in funcs]
    spans = sorted(loaded)
    found, checked = [], []
    for val, size, name in funcs:
        if not name.startswith("_GLOBAL__sub_I"):
            continue
        checked.append(name)
        todo, done = [(val, size)], set()
        while todo:
            f, n = todo.pop()
            if f in done:
                continue
            done.add(f)
            for at in elf.relocs_in(f, n):
                typ = elf.relocs[at][0]
                word = struct.unpack("<I", elf.read(at, 4))[0]
                if typ in R_BRANCH:
                    target = at + 8 + (((word & 0xFFFFFF) ^ 0x800000) - 0x800000) * 4
                    i = bisect.bisect_right(starts, target) - 1
                    if i >= 0 and target < funcs[i][0] + funcs[i][1]:
                        todo.append(funcs[i][:2])
                elif typ in R_POINTER:
                    i = bisect.bisect_right(spans, (word, 1 << 40, "")) - 1
                    if i >= 0 and word < spans[i][0] + spans[i][1]:
                        found.append((name, spans[i][2]))
    return found, checked


# Globals that became part of a larger object, where the code always treated them as one: name -> (object, offset).
# The g_bssPad_<address> symbols in between need no entry.
FOLDED = {
    "g_BattleCameraScriptTaskCallback": ("g_BattleMainTaskCallbacks", 396),
    "g_BattleSummonBahamutZeroAimMatrixM11": ("g_BattleSummonBahamutZeroAimMatrix", 8),
    "g_BattleSummonBahamutZeroAimMatrixTail": ("g_BattleSummonBahamutZeroAimMatrix", 16),
    "g_BattleSummonBahamutZeroSlot0CTo10ScaleM11": ("g_BattleSummonBahamutZeroSlot0CTo10ScaleMatrix", 8),
    "g_BattleSummonBahamutZeroSlot0CTo10ScaleTail": ("g_BattleSummonBahamutZeroSlot0CTo10ScaleMatrix", 16),
    "g_BattleSummonKotrBillboard": ("g_BattleSummonKotrBillboardMatrix", 16),
    "g_BattleSummonKotrBillboardMatrixDiagY": ("g_BattleSummonKotrBillboardMatrix", 8),
    "g_BattleSummonNeoBahamutLineLight2Offset": ("g_BattleSummonNeoBahamutLineLight2Rotation", 8),
    "g_BattleSummonNeoBahamutLineLight2Step": ("g_BattleSummonNeoBahamutLineLight2Rotation", 16),
    "g_BattleSummonOdinGParamB198": ("g_BattleSummonOdinGParamB190", 8),
    "g_BattleSummonOdinGParamB1A0": ("g_BattleSummonOdinGParamB190", 16),
    "g_BattleSummonOdinZVectorC0": ("g_BattleSummonOdinZScrollMatrix", 8),
    "g_CreditsFrameDurationDivisorHi": ("g_CreditsFrameDurationDivisor", 4),
    "g_CreditsFrameDurationDivisorLo": ("g_CreditsFrameDurationDivisor", 0),
    "g_FieldModelLightConfig": ("g_FieldModelLightData", 56),
    "g_WorldVehicleActorType": ("g_WorldVehicleActor", 80),
}


def exe_addresses(repo=REPO):
    """name -> exe address of the annotated globals; exe_address() adds the ones whose name holds it."""
    return annotated_globals(repo / "game/src")


def exe_address(known, name):
    m = re.search(r"(?:Pad|rawData)_([0-9a-f]{8})$", name)
    return int(m.group(1), 16) if m else known.get(name)


def folded_into(news, known, name):
    """(object, offset) in NEW of an OLD global that is now part of a larger object, or None."""
    objects = {k[1]: v for k, v in news.items()}
    if name in FOLDED:
        return FOLDED[name] if FOLDED[name][0] in objects else None
    at = exe_address(known, name)
    if at is None or "Pad_" not in name:
        return None
    for other, (_addr, size, _sec) in objects.items():
        start = known.get(other)
        if start is not None and start < at < start + size:
            return other, at - start
    return None


def cmd_verify(a):
    old, new, pe = Elf(a.old), Elf(a.new), Pe32(a.exe)
    errors = []
    entries = read_table(new, pe, errors)
    patches = read_patches(new)
    dsts = [e[0] for e in entries]
    olds, news = old.data_symbols(), new.data_symbols()
    compared = pointers = 0
    moved, loaded = [], []
    known, by_name, folded, grown = exe_addresses(), {k[1]: v for k, v in news.items()}, [], set()
    for key in olds:
        if key not in news:
            into = folded_into(news, known, key[1])
            if into:
                folded.append((key, into))
                grown.add(into[0])
    into_of = dict(folded)
    for key, (addr, size, sec) in sorted(olds.items(), key=lambda kv: kv[1]):
        name = key[1]
        if key not in news and key not in into_of:
            errors.append("%s: missing from NEW" % name)
            continue
        if key in into_of:
            whole, offset = into_of[key]
            naddr, nsize, nsec = by_name[whole]
            naddr, nsize = naddr + offset, (size if offset + size <= nsize else nsize - offset)
        else:
            naddr, nsize, nsec = news[key]
            if name in grown and nsize > size:
                nsize = size        # its new part is what the folded globals are compared with
        if nsize != size:
            errors.append("%s: size %d -> %d" % (name, size, nsize))
            continue
        if nsec != sec:
            moved.append("%s (%s -> %s)" % (name, sec, nsec))
        got = bytearray(new.read(naddr, size))
        i = max(bisect.bisect_right(dsts, naddr) - 1, 0)
        touched = False
        while i < len(entries) and entries[i][0] < naddr + size:
            dst, va, n, _array = entries[i]
            i += 1
            lo, hi = max(dst, naddr), min(dst + n, naddr + size)
            if lo < hi:
                got[lo - naddr:hi - naddr] = pe_read(pe, va + lo - dst, hi - lo)
                touched = True
        if touched:
            loaded.append((naddr, size, name))
        for dst, data in patches:
            if naddr <= dst and dst + len(data) <= naddr + size:
                got[dst - naddr:dst - naddr + len(data)] = data
        want = bytearray(old.read(addr, size))
        holes = [r - addr for r in old.relocs_in(addr, size)]
        if holes != [r - naddr for r in new.relocs_in(naddr, size)]:
            errors.append("%s: pointer words differ in position" % name)
            continue
        for h in holes:
            x = old.resolve(struct.unpack_from("<I", want, h)[0])
            y = new.resolve(struct.unpack_from("<I", got, h)[0])
            if x != y:
                errors.append("%s+%#x: pointer %r -> %r" % (name, h, x[:2], y[:2]))
            want[h:h + 4] = got[h:h + 4] = bytes(4)
            pointers += 1
        if want != got:
            off = next(i for i in range(size) if want[i] != got[i])
            errors.append("%s+%#x: bytes differ (%d of %d)" % (name, off, sum(x != y for x, y in zip(want, got)), size))
        compared += 1
    # spacing: neighbouring globals of one file (one input section) keep their distance
    where = input_sections(old)
    pairs, respaced, padded = 0, 0, []
    rows = sorted((v[0], news[k][0], k[1], v[2], news[k][2]) for k, v in olds.items() if k in news)
    # the symbols that kept their section, then those that moved (const dropped: .rodata -> .data)
    for group in ([r for r in rows if r[3] == r[4]], [r for r in rows if r[3] != r[4]]):
        for (a0, b0, n0, s0, t0), (a1, b1, n1, s1, t1) in zip(group, group[1:]):
            if (s0, t0) == (s1, t1) and where(a0) is not None and where(a0) == where(a1):
                pairs += 1
                x0, x1 = exe_address(known, n0), exe_address(known, n1)
                if a1 - a0 != b1 - b0 and x0 is not None and x1 is not None and x1 - x0 == b1 - b0:
                    respaced += 1
                elif 0 < (b1 - b0) - (a1 - a0) < 8 and (x0 is None or x1 is None or x1 - x0 != a1 - a0
                                                        or b1 % 8 == 0):
                    padded.append("%s -> %s" % (n0, n1))    # alignment only; no exe distance to hold it to
                elif a1 - a0 != b1 - b0:
                    errors.append("%s -> %s: spacing %d -> %d" % (n0, n1, a1 - a0, b1 - b0))
    # a loaded symbol that OLD does not have was not compared above: only the listed ones, where they are listed
    fresh = []
    for key, (addr, size, _sec) in sorted(news.items(), key=lambda kv: kv[1]):
        if key in olds:
            continue
        at = {va - (dst - addr) for dst, va, _n, _array in entries if addr <= dst < addr + size}
        if at:
            name = key[1]
            fresh.append("%s (%s)" % (name, ", ".join("%#x" % v for v in sorted(at))))
            loaded.append((addr, size, name))
            if name not in NEW_ONLY:
                errors.append("%s: loaded, but OLD has no such symbol and NEW_ONLY does not list it" % name)
            elif at != {NEW_ONLY[name]}:
                errors.append("%s: loaded from %s, NEW_ONLY says %#x"
                              % (name, ", ".join("%#x" % v for v in sorted(at)), NEW_ONLY[name]))
    reads, ctors = constructor_reads(new, loaded)
    errors += ["%s: static constructor %s refers to it before the data is loaded" % (s, c) for c, s in reads]
    errors += ["%s: %d bytes of the exe's data are still compiled in (EXE_DATA)" % (n, size)
               for n, _val, size in left_behind(new, pe, entries)]
    for e in errors[:60]:
        print("FAIL", e)
    print("verify: %d of %d data symbols compared, %d symbols loaded from the exe by %d table runs, %d pointer words, "
          "%d neighbour pairs, %d static constructors" % (compared, len(olds), len(loaded), len(entries), pointers,
                                                          pairs, len(ctors)))
    print("verify: %d pairs now at the exe's distance, %d globals folded into %d larger objects"
          % (respaced, len(folded), len(grown)))
    if padded:
        print("verify: %d pairs further apart by alignment alone, not neighbours in the exe or without an address there: %s"
              % (len(padded), ", ".join(padded)))
    if moved:
        print("verify: changed section: %s" % ", ".join(moved))
    if fresh:
        print("verify: %d loaded symbols OLD does not have: %s" % (len(fresh), ", ".join(fresh)))
    print("verify: %s" % ("%d difference(s)" % len(errors) if errors else "ok"))
    return 1 if errors else 0


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = ap.add_subparsers(dest="cmd", required=True)
    p = sub.add_parser("table")
    p.add_argument("--elf", default=str(REPO / "build/target/ff7-3ds.elf"))
    p.add_argument("--exe", default=str(STEAM_EXE))
    p.set_defaults(fn=cmd_table)
    p = sub.add_parser("verify")
    p.add_argument("--old", required=True)
    p.add_argument("--new", required=True)
    p.add_argument("--exe", required=True)
    p.set_defaults(fn=cmd_verify)
    p = sub.add_parser("left")
    p.add_argument("--elf", default=str(REPO / "build/target/ff7-3ds.elf"))
    p.add_argument("--exe", default=str(STEAM_EXE))
    p.set_defaults(fn=cmd_left)
    a = ap.parse_args(argv)
    return a.fn(a)


if __name__ == "__main__":
    sys.exit(main())
