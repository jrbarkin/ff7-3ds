#!/usr/bin/env python3
"""Self-tests of the deterministic checkers, on synthetic images (no game data needed).

    python3 tools/ci_selftests.py

Each case builds tiny PNGs with Pillow, runs a checker as a subprocess and asserts both directions:
the checker passes input that is right and fails input that is wrong. Exits 0 when all cases hold.
Checkers that need a whole emulator run folder (scroll_check, transition_check, ui_*_check) have no
synthetic mode; they are only byte-compiled in CI.
"""
import contextlib
import hashlib
import io
import json
import math
import os
import re
import shutil
import struct
import subprocess
import sys
import tempfile

from PIL import Image, ImageDraw

HERE = os.path.dirname(os.path.abspath(__file__))
failures = []


def run(tool, *args):
    return subprocess.run([sys.executable, os.path.join(HERE, tool)] + list(args), capture_output=True, text=True)


def check(name, cond, detail=""):
    print(("ok   " if cond else "FAIL ") + name)
    if not cond:
        failures.append(name)
        if detail:
            print("     " + detail.strip().replace("\n", "\n     "))


def dialogue(glyph_starts):
    """A 320x240 frame with a light-framed blue window and one line of 'glyphs' (white 6x12 blocks)."""
    img = Image.new("RGB", (320, 240), (0, 0, 0))
    d = ImageDraw.Draw(img)
    d.rectangle([20, 20, 300, 100], fill=(0, 0, 160))
    d.line([20, 20, 300, 20], fill=(230, 230, 230), width=2)
    d.line([20, 100, 300, 100], fill=(230, 230, 230), width=2)
    for x in glyph_starts:
        d.rectangle([x, 50, x + 5, 62], fill=(255, 255, 255))
    return img


def bounds_cases(tmp):
    """tools/msvc_align.awk and tools/bounds_check.py, without a build."""
    from pathlib import Path
    import bounds_check as B

    assembly = ("\t.bss\n\t.align\t1\n\t.type\tg_Short, %object\n\t.size\tg_Short, 2\ng_Short:\n\t.space\t2\n"
                "\t.type\tg_Text, %object\n\t.size\tg_Text, 5\ng_Text:\n\t.space\t5\n"
                "\t.text\n\t.type\tcode, %function\ncode:\n\tbx\tlr\n")
    got = subprocess.run(["awk", "-f", os.path.join(HERE, "msvc_align.awk")], input=assembly, capture_output=True,
                         text=True).stdout
    check("msvc_align: a short gets four bytes, a larger global eight-byte alignment, a function nothing",
          "\t.balign 4\ng_Short:" in got and "\t.balign 8\ng_Text:" in got and got.count(".balign") == 2, got)
    makefile = (Path(HERE).parent / "Makefile").read_text()
    check("Makefile: the decomp is built with MSVC's alignment and without conclusions from declared array sizes",
          all(w in makefile for w in ("msvc_align.awk $(@:.o=.gcc.s)", "-fno-aggressive-loop-optimizations",
                                      "-fno-optimize-strlen", "-fno-ipa-modref", "-fno-toplevel-reorder $(DECLARED_SIZES)")))

    # g_A (4 bytes) and g_B (4 bytes) are neighbours
    places = {"g_A": (0x100, 4), "g_B": (0x104, 4)}

    def pairs(dump):
        return B.overlaps(B.accesses(dump, places.get, B.Types("")), places.get)
    check("bounds_check: a store past g_A and a read of g_B is an overlap",
          pairs("  MEM[(int *)&g_A + 4B] = 7;\n  _1 = g_B;\n") == {("g_A", "g_B")})
    check("bounds_check: a memset over both and a store to g_B is an overlap",
          pairs("  memset (&g_A, 0, 8);\n  g_B = 1;\n") == {("g_A", "g_B")})
    check("bounds_check: two reads, an access inside g_A, and a temporary named after g_B are not",
          not pairs("  _1 = MEM[(int *)&g_A + 4B];\n  _2 = g_B;\n")
          and not pairs("  MEM[(int *)&g_A] = 7;\n  g_B = 1;\n")
          and not pairs("  _1 = MEM[(int *)&g_A + 4B];\n  g_B.3_4 = _1;\n"))

    class World:            # the exe has g_B eight bytes after g_A, this build four
        exe = {"g_A": 0x900000, "g_B": 0x900008}
        find = staticmethod(lambda _source, name: places.get(name))
        at = staticmethod(lambda a: ("g_B", a - 0x104) if 0x104 <= a < 0x108 else None)
        at_exe = staticmethod(lambda a: ("g_B", a - 0x900008) if 0x900008 <= a < 0x90000C else None)
    check("bounds_check: an access that reaches g_B here and a gap in the exe is reported",
          B.wrong_variable([("g_A", 4, 8, True)], World, "a.cpp") == {("g_A", 4, None, "g_B")}
          and not B.wrong_variable([("g_A", 0, 4, True)], World, "a.cpp"))
    check("bounds_check: the array of a logged index is the one whose bracket closes at the column",
          B.indexed_name("  g_X[a.b[1]] = s.party[i];", 26) == "party" and B.indexed_name("  g_X[a.b[1]] = 0;", 13) == "g_X"
          and B.indexed_name("  g_X[row][i] = 0;", 13) == "g_X")
    allowed = B.read_allow()
    check("bounds_check: every entry of the allow list names a check and a reason",
          len(allowed) > 100 and {k[0] for k in allowed} <= {"distance", "loop", "overlap", "runtime", "variable", "warning"})


def exe_data_cases(tmp):
    """tools/exe_data.py, without the player's exe and without a build."""
    from pathlib import Path
    import exe_data as X

    # The checked-in table and the sources name the same arrays: a new EXE_DATA definition without a `table` run
    # stays zero at run time.
    named = {name for _file, name, _address in X.definitions()}
    listed = set(re.findall(r'__asm__\("(\w+)"\)', X.TABLE_C.read_text()))
    check("exe_data: exe_data_table.c names exactly the EXE_DATA definitions", named == listed,
          "not in the table: %s\nonly in the table: %s" % (sorted(named - listed)[:20], sorted(listed - named)[:20]))

    class Elf:
        """One mixed table (number, pointer, numbers) at 0x1000, not annotated but for the address in its name."""
        name, data = "g_rawData_00900000", struct.pack("<III", 0x8801, 0x1234, 0x99)
        symbols = [(name, 0x1000, 12, 1, 1, ".data", "")]
        path = Path(tmp) / "stub.elf"

        def __init__(self, *_path):
            pass

        reloc_addrs = [0x1004]

        def relocs_in(self, addr, size):
            return iter([0x1004] if addr == 0x1000 else [])

        def read(self, addr, size):
            return self.data[addr - 0x1000:addr - 0x1000 + size]

    class Pe:
        raw = struct.pack("<III", 0x8801, 0x00900000, 0x99)
        sections = [(".data", 0x900000, 12, 0, 12)]

        def __init__(self, *_path):
            pass

    with open(os.path.join(tmp, "stub.map"), "w") as fh:
        fh.write("Linker script and memory map\n .data          0x00001000       0x0c stub.o\n")
    found = [f[0] for f in X.left_behind(Elf(), Pe(), [])]
    check("exe_data left: a table with pointers that still holds the exe's numbers is listed", found == [Elf.name],
          repr(found))
    zeroed = Elf()
    zeroed.data = struct.pack("<III", 0, 0x1234, 0)
    check("exe_data left: the same table with only its pointer is not listed", X.left_behind(zeroed, Pe(), []) == [])

    class Local(Elf):
        """A function's local initialiser: 16 bytes of .rodata under no symbol, which the exe's .data holds."""
        symbols, reloc_addrs = [], []
        data = struct.pack("<4i", -32, -16, -12, -9)

        def relocs_in(self, addr, size):
            return iter([])

    class LocalPe(Pe):
        raw = Local.data
        sections = [(".data", 0x900000, 16, 0, 16)]

    with open(os.path.join(tmp, "stub.map"), "w") as fh:
        fh.write("Linker script and memory map\n .rodata        0x00001000       0x10 build/obj/stub.o\n")
    found = [f[0] for f in X.left_behind(Local(), LocalPe(), [])]
    check("exe_data left: a function's constants that sit in the exe's data are listed",
          found == ["stub.o (constants without a symbol)"], repr(found))

    saved = X.Elf, X.Pe32, X.definitions, X.TABLE_C
    X.Elf, X.Pe32, X.TABLE_C = Elf, Pe, Path(tmp) / "table.c"
    X.definitions = lambda: [("game/a.cpp", "g_Missing", 0x900000)]
    try:
        out = io.StringIO()
        with contextlib.redirect_stdout(out):
            got = X.main(["table"])
        check("exe_data table: a definition that is not in the ELF fails and writes no table",
              got == 1 and "g_Missing" in out.getvalue() and not X.TABLE_C.exists(), out.getvalue())
    finally:
        X.Elf, X.Pe32, X.definitions, X.TABLE_C = saved


def fs_suspend_cases():
    """tools/fs_suspend_check.py, on log lines."""
    import fs_suspend_check as F

    def line(when, files, mode=1, movie=0, music=1, peak=6):
        return ("fs: %s: held files=%d dirs=0 archives=1 peak=%d opened=0 (mode=%d movie=%d music=%d 'ob')\n"
                % (when, files, peak, mode, movie, music))
    good = "".join(line("at suspend", 0, mode, movie) + line("suspend end", 0, mode, movie)
                   for mode, movie in ((1, 1), (1, 0), (2, 0)))
    need = ("movie", "field", "battle")
    check("fs_suspend_check: nothing held in a movie, a field and a battle passes", not F.check(good, need)[0])
    check("fs_suspend_check: one file held at a suspend fails", F.check(good + line("at suspend", 1), need)[0])
    check("fs_suspend_check: a file opened during the suspend and kept fails",
          F.check(good + line("suspend end", 1), need)[0])
    check("fs_suspend_check: a missing context fails", F.check(line("at suspend", 0), need)[0])
    check("fs_suspend_check: a log without a suspend fails", F.check("---- start ----\n")[0])
    check("fs_suspend_check: more files at once than allowed fails", F.check(good, need, max_open=5)[0]
          and not F.check(good, need, max_open=6)[0])


def main():
    fs_suspend_cases()
    with tempfile.TemporaryDirectory() as tmp:
        def save(name, img):
            p = os.path.join(tmp, name)
            img.save(p)
            return p

        # azahar_log_check: a clean emulator log passes; an unmapped access (a kernel panic on hardware) fails.
        clean = os.path.join(tmp, "clean")
        os.makedirs(clean)
        with open(os.path.join(clean, "azahar_log.txt"), "w") as fh:
            fh.write("[   0.100000] Service <Error> core/hle/service/service.cpp:ReportUnimplementedFunction:170: x\n")
        dirty = os.path.join(tmp, "dirty")
        os.makedirs(dirty)
        with open(os.path.join(dirty, "azahar_log.txt"), "w") as fh:
            fh.write("[   1.042004] HW.Memory <Error> core/memory.cpp:ReadBlockImpl:193: unmapped ReadBlock @ 0x00000000 "
                     "(start address = 0x00000000, size = 4) at PC 0x00442148\n")
        afault = os.path.join(tmp, "afault")
        os.makedirs(afault)
        with open(os.path.join(afault, "azahar_log.txt"), "w") as fh:
            fh.write("[ 201.426342] Core.ARM11 <Error> core/arm/dynarmic/arm_dynarmic.cpp:AlignmentFault:111: ALIGNFAULT "
                     "pc=0x003E589C addr=0x004EB1CE size=4 kind=vldr (would fault on ARM11 hardware)\n")
        r = run("azahar_log_check.py", clean)
        check("azahar_log_check: clean log passes", r.returncode == 0, r.stdout + r.stderr)
        r = run("azahar_log_check.py", afault)
        check("azahar_log_check: ALIGNFAULT fails", r.returncode == 1 and "alignfault" in r.stdout and "0x003E589C" in r.stdout,
              r.stdout + r.stderr)
        r = run("azahar_log_check.py", dirty)
        check("azahar_log_check: unmapped ReadBlock fails", r.returncode == 1 and "size=4" in r.stdout, r.stdout + r.stderr)

        # align_report: a logged misaligned site whose release instructions include a VLDR is a hardware fault
        # (the fix1 battle crash, NormalizeVectorFixed); plain LDRs at the same site are fine.
        alog = os.path.join(tmp, "align.log")
        with open(alog, "w") as fh:
            fh.write("ALIGN game/src/lib/src/graphics/psx.cpp:1547:30 type='int' align=4 ptr=0x4eb1ca kind=0 pc=0x1 (site 1)\n")
        fault = os.path.join(tmp, "fault.dl")
        with open(fault, "w") as fh:
            fh.write("003e589c <NormalizeVectorFixed>:\nNormalizeVectorFixed():\n"
                     "/x/game/src/lib/src/graphics/psx.cpp:1547\n  3e589c:\tvldr\ts15, [r0, #4]\n"
                     "  3e58a0:\tvldr\ts9, [pc, #96]\t@ 3e5958\n")
        okdl = os.path.join(tmp, "ok.dl")
        with open(okdl, "w") as fh:
            fh.write("003e589c <NormalizeVectorFixed>:\nNormalizeVectorFixed():\n"
                     "/x/game/src/lib/src/graphics/psx.cpp:1547\n  3e58a4:\tldr\tr1, [r2, #4]\n"
                     "  3e58a8:\tstmia\tsp, {r1, r2}\n")
        r = run("align_report.py", alog, "--objdump", fault)
        check("align_report: misaligned site compiled to VLDR is a FAULT", r.returncode == 1 and "FAULT" in r.stdout, r.stdout + r.stderr)
        r = run("align_report.py", alog, "--objdump", okdl)
        check("align_report: same site with LDR (and sp-based STM) is ok", r.returncode == 0 and "0 FAULT" in r.stdout, r.stdout + r.stderr)

        # semcheck_report: SEMCHECK and DIV0 lines from two runs are merged, symbolized and counted; no lines is exit 0.
        for name, text in (("s1", "[1.0] SEMCHECK float-cast-overflow /x/game/src/ff7/battle/b.cpp:120:14 value=-1.5 from='float' to='unsigned int' pc=0x2000\n"
                                  "[1.1] SEMCHECK shift-exponent /x/game/src/lib/l.cpp:7:9 lhs=1 rhs=40 type='int' pc=0x3000\n"
                                  "[1.2] DIV0 pc=0x4000\n"),
                           ("s2", "SEMCHECK float-cast-overflow /y/game/src/ff7/battle/b.cpp:120:14 value=3e+10 from='float' to='int' pc=0x2000\n"
                                  "unrelated line\n")):
            os.makedirs(os.path.join(tmp, name))
            with open(os.path.join(tmp, name, "ff7.log"), "w") as fh:
                fh.write(text)
        syms = os.path.join(tmp, "syms.txt")
        with open(syms, "w") as fh:
            fh.write("0x1fff DoThing game/src/ff7/battle/b.cpp:120\n0x2fff Other game/src/lib/l.cpp:7\n0x3fff Div caller.cpp:3\n")
        r = run("semcheck_report.py", os.path.join(tmp, "s1"), os.path.join(tmp, "s2"), "--symbols", syms)
        check("semcheck_report: groups two runs, symbolizes, exit 1",
              r.returncode == 1 and "3 sites" in r.stdout and "1 div0" in r.stdout and "2 runs" in r.stdout and "DoThing" in r.stdout
              and "game/src/ff7/battle/b.cpp:120:14" in r.stdout and "value=3e+10" in r.stdout, r.stdout + r.stderr)
        with open(os.path.join(clean, "ff7.log"), "w") as fh:
            fh.write("boot ok\n")
        r = run("semcheck_report.py", clean, "--symbols", syms)
        check("semcheck_report: a log without SEMCHECK or DIV0 lines is clean", r.returncode == 0 and "0 sites" in r.stdout, r.stdout + r.stderr)

        # frame_compare: identical frames have zero error, different frames do not.
        port = save("port.png", Image.new("RGB", (400, 240), (10, 20, 30)))
        same = save("same.png", Image.new("RGB", (640, 480), (10, 20, 30)))
        other = save("other.png", Image.new("RGB", (640, 480), (200, 20, 30)))
        r = run("frame_compare.py", port, same, "--json", "--out", os.path.join(tmp, "o1.png"))
        check("frame_compare: identical frames, mse 0", r.returncode == 0 and json.loads(r.stdout)["mse"] == 0, r.stderr)
        r = run("frame_compare.py", port, other, "--json", "--out", os.path.join(tmp, "o2.png"))
        check("frame_compare: different frames, mse > 0", r.returncode == 0 and json.loads(r.stdout)["mse"] > 100, r.stderr)

        # text_glyph_check: same glyph layout passes; a glyph moved 7 px fails; no window is exit 2.
        starts = [40, 60, 80, 120, 140, 190]
        ref = save("ref.png", dialogue(starts))
        good = save("good.png", dialogue(starts))
        bad = save("bad.png", dialogue([40, 60, 87, 120, 140, 190]))
        r = run("text_glyph_check.py", good, ref)
        check("text_glyph_check: same layout passes", r.returncode == 0, r.stdout + r.stderr)
        r = run("text_glyph_check.py", bad, ref)
        check("text_glyph_check: shifted glyph fails", r.returncode == 1, r.stdout + r.stderr)
        blank = save("blank.png", Image.new("RGB", (320, 240), (0, 0, 0)))
        r = run("text_glyph_check.py", blank, ref)
        check("text_glyph_check: no window is reported", r.returncode == 2, r.stdout + r.stderr)

        # ci_release: the notes and title come from the CHANGELOG section, the builder zip and sums are reproducible.
        cl = os.path.join(tmp, "CHANGELOG.md")
        with open(cl, "w") as f:
            f.write("# Changelog\n\n## [Unreleased]\n\n- later\n\n## [1.2.3-alpha.4] - 2026-01-02 - Fancy name\n\n"
                    "### Added\n\n- the thing\n\n## [1.0.0] - 2025-01-01\n\n- old\n\n[1.0.0]: https://example.org\n")
        r = run("ci_release.py", "notes", "v1.2.3-alpha.4", "--changelog", cl)
        check("ci_release notes: the section, and only it",
              r.returncode == 0 and "the thing" in r.stdout and "old" not in r.stdout and "later" not in r.stdout,
              r.stdout + r.stderr)
        # GitHub shows every newline of a release body as a line break, so the notes join the CHANGELOG's wrapped lines.
        wl = os.path.join(tmp, "WRAPPED.md")
        with open(wl, "w") as f:
            f.write("## [2.0.0] - 2026-01-03\n\n**Bold start\nof it.** More\ntext.\n\n### Fixed\n\n- one item\n  wrapped\n"
                    "  - nested item\n    wrapped too\n- two\n\n```sh\na\n  b\n```\n1. first\n   on\n")
        r = run("ci_release.py", "notes", "2.0.0", "--changelog", wl)
        check("ci_release notes: one line per paragraph and list item, code blocks untouched",
              r.stdout == "**Bold start of it.** More text.\n\n### Fixed\n\n- one item wrapped\n  - nested item wrapped too\n"
                          "- two\n\n```sh\na\n  b\n```\n1. first on\n",
              repr(r.stdout) + r.stderr)
        r = run("ci_release.py", "title", "1.2.3-alpha.4", "--changelog", cl)
        check("ci_release title", r.stdout.strip() == "v1.2.3-alpha.4 Fancy name", r.stdout + r.stderr)
        r = run("ci_release.py", "notes", "9.9.9", "--changelog", cl)
        check("ci_release notes: a missing version fails", r.returncode == 1, r.stdout + r.stderr)
        z1, z2 = os.path.join(tmp, "b1.zip"), os.path.join(tmp, "b2.zip")
        r1 = run("ci_release.py", "builder-zip", "1.2.3", z1)
        r2 = run("ci_release.py", "builder-zip", "1.2.3", z2)
        same_zip = r1.returncode == 0 and r2.returncode == 0 and open(z1, "rb").read() == open(z2, "rb").read()
        names = []
        if same_zip:
            import zipfile
            names = sorted(zipfile.ZipFile(z1).namelist())
        check("ci_release builder-zip: reproducible, four files, no game data",
              same_zip and names == ["ff7-3ds-builder-1.2.3/LICENSE", "ff7-3ds-builder-1.2.3/README.md",
                                     "ff7-3ds-builder-1.2.3/movie_convert.py", "ff7-3ds-builder-1.2.3/prepare_sd.py"],
              r1.stderr + r2.stderr + str(names))

        # prepare_sd: Steam auto-detection finds the default library and the extra ones in libraryfolders.vdf,
        # follows the appmanifest's installdir, and lists each install once.
        sys.path.insert(0, HERE)
        import prepare_sd
        home = os.path.join(tmp, "home")
        steam = os.path.join(home, ".local", "share", "Steam")
        lib2 = os.path.join(tmp, "lib2")

        def fake_install(lib, name, manifest=False):
            os.makedirs(os.path.join(lib, "steamapps", "common", name, prepare_sd.DATA_REL))
            if manifest:
                with open(os.path.join(lib, "steamapps", "appmanifest_39140.acf"), "w") as f:
                    f.write('"AppState"\n{\n\t"appid"\t\t"39140"\n\t"installdir"\t\t"%s"\n}\n' % name)

        fake_install(steam, "FINAL FANTASY VII Steam Edition")
        fake_install(lib2, "FF7 renamed", manifest=True)
        os.makedirs(os.path.join(home, ".steam"))
        os.symlink(steam, os.path.join(home, ".steam", "steam"))
        with open(os.path.join(steam, "steamapps", "libraryfolders.vdf"), "w") as f:
            f.write('"libraryfolders"\n{\n\t"0"\n\t{\n\t\t"path"\t\t"%s"\n\t}\n\t"1"\n\t{\n\t\t"path"\t\t"%s"\n'
                    '\t}\n}\n' % (steam, lib2))
        got = prepare_sd.discover_steam(home=home, env={}, platform="linux")
        check("prepare_sd discover_steam: default library, vdf library and installdir, once each",
              got == [os.path.join(steam, "steamapps", "common", "FINAL FANTASY VII Steam Edition"),
                      os.path.join(lib2, "steamapps", "common", "FF7 renamed")], str(got))
        check("prepare_sd discover_steam: nothing found in an empty home",
              prepare_sd.discover_steam(home=os.path.join(tmp, "nobody"), env={}, platform="linux") == [])
        win = os.path.join(tmp, "pf")
        fake_install(os.path.join(win, "Steam"), "FINAL FANTASY VII Steam Edition")
        got = prepare_sd.discover_steam(home=home, env={"ProgramFiles(x86)": win}, platform="win32")
        check("prepare_sd discover_steam: Windows Program Files (x86)\\Steam",
              [os.path.join(win, "Steam", "steamapps", "common", "FINAL FANTASY VII Steam Edition")] == got, str(got))

        # prepare_sd: the player's ff7_en goes to data/exe/ff7_en (the port reads its data tables from it), --dry-run
        # plans it without writing, and --verify reports it when missing. The install here is synthetic.
        root = os.path.join(tmp, "synthetic", "FINAL FANTASY VII Steam Edition")
        for rel in prepare_sd.REQUIRED:
            p = os.path.join(root, prepare_sd.DATA_REL, *rel.format(lang="en").split("/"))
            if "." in os.path.basename(p):
                os.makedirs(os.path.dirname(p), exist_ok=True)
                with open(p, "wb") as f:
                    f.write(b"synthetic")
            else:
                os.makedirs(p, exist_ok=True)
        exe_src = os.path.join(root, prepare_sd.EXE_REL)
        os.makedirs(os.path.dirname(exe_src))
        exe_bytes = b"MZ" + bytes(range(256)) * 4
        with open(exe_src, "wb") as f:
            f.write(exe_bytes)
        out = os.path.join(tmp, "sd")
        exe_out = os.path.join(out, "data", "exe", "ff7_en")
        known = prepare_sd.__dict__.get("EXE_SHA256")
        prepare_sd.EXE_SHA256 = hashlib.sha256(exe_bytes).hexdigest()  # the synthetic exe is the known one

        def sd(*args):
            said = io.StringIO()
            with contextlib.redirect_stdout(said), contextlib.redirect_stderr(said):
                code = prepare_sd.main(["--steam", root, "--out", out, "--no-movies", *args])
            return code, said.getvalue()

        def read(path):
            with open(path, "rb") as f:
                return f.read()

        def flip(path):
            """Change one byte, keep the size and the time stamp."""
            st, data = os.stat(path), bytearray(read(path))
            data[100] ^= 1
            with open(path, "wb") as f:
                f.write(data)
            os.utime(path, ns=(st.st_atime_ns, st.st_mtime_ns))

        code, said = sd("--dry-run")
        check("prepare_sd --dry-run: plans the exe, writes nothing",
              code == 0 and re.search(r"^\s+exe\s+1 files.*would copy 1$", said, re.M) is not None
              and not os.path.exists(out), said)
        code, said = sd()
        check("prepare_sd: data/exe/ff7_en is a byte-for-byte copy",
              code == 0 and os.path.isfile(exe_out) and read(exe_out) == exe_bytes, said)
        os.makedirs(os.path.join(out, "data", "movies_3ds"), exist_ok=True)
        open(os.path.join(out, "data", "movies_3ds", "synthetic.ogv"), "wb").close()
        code, said = sd("--verify")
        check("prepare_sd --verify: a complete folder passes", code == 0, said)
        flip(exe_out)
        code, said = sd("--verify")
        check("prepare_sd --verify: a changed byte in the card's ff7_en is reported",
              code == 1 and "data/exe/ff7_en is not the known" in said, said)
        code, said = sd()
        check("prepare_sd: a changed byte with the same size and time stamp is copied again",
              code == 0 and read(exe_out) == exe_bytes, said)
        flip(exe_src)
        code, said = sd()
        check("prepare_sd: the player's own differing ff7_en is named, with Steam's repair",
              code == 0 and "your own" in said and "Verify integrity of game files" in said
              and read(exe_out) == read(exe_src), said)
        code, said = sd("--verify")
        check("prepare_sd --verify: the player's own differing ff7_en fails, with Steam's repair",
              code == 1 and "your own" in said and "Verify integrity of game files" in said, said)
        flip(exe_src)
        if os.path.exists(exe_out):
            os.remove(exe_out)
        code, said = sd("--verify")
        check("prepare_sd --verify: a missing data/exe/ff7_en is reported",
              code == 1 and "missing data/exe/ff7_en" in said, said)
        if known:
            prepare_sd.EXE_SHA256 = known

        # make_qr: the URLs; with segno installed (CI does not need it) the PNG is written, small and deterministic.
        import make_qr
        check("make_qr: latest and per-version URLs",
              make_qr.cia_url("latest") == "https://github.com/jrbarkin/ff7-3ds/releases/latest/download/ff7-3ds.cia"
              and make_qr.cia_url("0.1.0-alpha.1") == make_qr.cia_url("v0.1.0-alpha.1") ==
              "https://github.com/jrbarkin/ff7-3ds/releases/download/v0.1.0-alpha.1/ff7-3ds.cia")
        try:
            import segno  # noqa: F401
            q1, q2 = os.path.join(tmp, "q1.png"), os.path.join(tmp, "q2.png")
            r1, r2 = run("make_qr.py", "latest", q1), run("make_qr.py", "latest", q2)
            check("make_qr: PNG written, deterministic, under 300 KB",
                  r1.returncode == 0 and r2.returncode == 0 and open(q1, "rb").read() == open(q2, "rb").read()
                  and os.path.getsize(q1) < 300 * 1024, r1.stdout + r1.stderr + r2.stderr)
        except ImportError:
            print("skip make_qr PNG test (segno not installed)")

        # readme_media: a synthetic run folder composes deterministically, every picture under 300 KB.
        run_dir = os.path.join(tmp, "run")
        os.makedirs(os.path.join(run_dir, "burst"))
        shots = ["title", "movie", "field", "battle", "back-on-field", "dialogue"]
        for i, n in enumerate(shots):
            top = Image.new("RGB", (400, 240), (10 + 20 * i, 30, 60))
            ImageDraw.Draw(top).rectangle([60 + 10 * i, 40, 300, 200], fill=(200, 100 + 10 * i, 50))
            top.save(os.path.join(run_dir, "top-%s.png" % n))
            Image.new("RGB", (320, 240), (20, 20 + 10 * i, 90)).save(os.path.join(run_dir, "bottom-%s.png" % n))
        Image.new("RGB", (400, 240), (90, 30, 120)).save(os.path.join(run_dir, "burst", "0001.png"))
        with open(os.path.join(run_dir, "transition_check.json"), "w") as f:
            json.dump({"rows": [{"file": "0001.png", "verdict": "swirl"}]}, f)
        pc = save("pc.png", Image.new("RGB", (640, 480), (40, 90, 40)))
        outs = []
        for k in (1, 2):
            o = os.path.join(tmp, "media%d" % k)
            r = run("readme_media.py", "compose", run_dir, "--pc", pc, "--out", o)
            outs.append(o)
            check("readme_media compose %d" % k, r.returncode == 0, r.stdout + r.stderr)
        files = sorted(os.listdir(outs[0])) if os.path.isdir(outs[0]) else []
        same = len(files) == 7 and all(open(os.path.join(outs[0], f), "rb").read() ==
                                       open(os.path.join(outs[1], f), "rb").read() for f in files)
        small = all(os.path.getsize(os.path.join(outs[0], f)) < 300 * 1024 for f in files)
        check("readme_media: seven pictures, deterministic, each under 300 KB", same and small, str(files))

        # publication_scan has its own self-test.
        r = run("publication_scan.py", "--self-test")
        check("publication_scan --self-test", r.returncode == 0, r.stdout + r.stderr)
        for tool in ("input_check.py", "name_check.py", "prompt_check.py", "scene_viewer.py"):
            r = run(tool, "--selftest")
            check(tool + " --selftest", r.returncode == 0, r.stdout + r.stderr)
        r = run("doc_check.py", "--self-test")
        check("doc_check --self-test", r.returncode == 0, r.stdout + r.stderr)
        r = run("azahar_state.py", "--selftest")
        check("azahar_state --selftest (save builder, writers)", r.returncode == 0, r.stdout + r.stderr)
        # proto_abi_check: its self-test, then the real gate. Declarations that disagree in the ARM hard-float ABI
        # (a local `float z` copy of an `int depth` prototype) crashed the battle Magic menu; none may come back.
        r = run("proto_abi_check.py", "--self-test")
        check("proto_abi_check --self-test", r.returncode == 0, r.stdout + r.stderr)
        r = run("proto_abi_check.py")
        check("proto_abi_check: no ARM ABI mismatches in game/ and port/", r.returncode == 0, r.stdout[-2000:] + r.stderr)

        # tex_tile_test: the direct RGB565 texture upload (port/3ds/tex_tile.h, the movie's path) writes exactly the
        # bytes of the general ARGB path on random pixels. Built with the host's C compiler.
        cc = shutil.which("cc") or shutil.which("gcc") or shutil.which("clang")
        exe = os.path.join(tmp, "tex_tile_test")
        root = os.path.dirname(HERE)
        b = subprocess.run([cc, "-O2", "-Wall", "-Werror", "-I", os.path.join(root, "port", "3ds"),
                            os.path.join(HERE, "tex_tile_test.c"), "-o", exe], capture_output=True, text=True) if cc else None
        r = subprocess.run([exe], capture_output=True, text=True) if b and b.returncode == 0 else None
        check("tex_tile_test: direct RGB565 tiling matches the ARGB path", r is not None and r.returncode == 0,
              (r.stdout if r else (b.stderr if b else "no C compiler (cc, gcc or clang) on PATH")))

        # file_text_test: the file layer's text mode reads like the PC's (CR LF is LF, so music.idx gives clean track
        # names). Compiles port/3ds/file_fdcache.c with the flags OpenFileEx passes for the two read modes.
        with open(os.path.join(root, "game", "src", "lib", "src", "file", "file.cpp")) as fh:
            src = fh.read()
        flags = [re.search(r"case FILE_OPEN_%s:\s*frame\.flags = ([^;]+);" % m, src) for m in ("READ_TEXT", "READ")]
        exe = os.path.join(tmp, "file_text_test")
        b = subprocess.run([cc, "-O2", "-Wall", "-Werror", "-DPERF_OFF", "-D_GNU_SOURCE",
                            "-DTEXT_OPEN_FLAGS=(%s)" % flags[0].group(1), "-DBINARY_OPEN_FLAGS=(%s)" % flags[1].group(1),
                            "-I", os.path.join(HERE, "host_stubs"), "-I", os.path.join(root, "port", "3ds"),
                            os.path.join(HERE, "file_text_test.c"), os.path.join(root, "port", "3ds", "file_fdcache.c"),
                            "-o", exe], capture_output=True, text=True) if cc and all(flags) else None
        r = subprocess.run([exe, os.path.join(tmp, "file_text.bin")], capture_output=True, text=True) \
            if b and b.returncode == 0 else None
        check("file_text_test: FILE_OPEN_READ_TEXT reads CR LF as LF, like the PC's text mode",
              r is not None and r.returncode == 0,
              r.stdout if r else (b.stderr if b else "no C compiler, or file.cpp's open flags were not found"))

        # fs_handles_test: the stand-in file handles against a mock FS module: nothing open while suspended, a limit
        # while playing, reads and writes carry on after it (port/3ds/fs_handles.c, GitHub issue #6).
        exe = os.path.join(tmp, "fs_handles_test")
        b = subprocess.run([cc, "-O2", "-Wall", "-Werror", "-pthread", "-D_GNU_SOURCE", "-DFS_RO_LIMIT=4",
                            "-I", os.path.join(HERE, "host_stubs", "fs"), "-I", os.path.join(root, "port", "3ds"),
                            "-I", os.path.join(root, "port", "include"),
                            os.path.join(HERE, "fs_handles_test.c"), os.path.join(root, "port", "3ds", "fs_handles.c"),
                            "-o", exe], capture_output=True, text=True) if cc else None
        r = subprocess.run([exe], capture_output=True, text=True, timeout=60) if b and b.returncode == 0 else None
        check("fs_handles_test: nothing open while suspended, a limit while playing, refused opens are tried again",
              r is not None and r.returncode == 0, r.stdout if r else (b.stderr if b else "no C compiler"))

        # acm_pool_test: a conversion stream reopened into the same handle without a close takes its old slot, so
        # stopped wave tracks do not use up the ADPCM decoder's pool (port/3ds/acm_pool.h).
        exe = os.path.join(tmp, "acm_pool_test")
        b = subprocess.run([cc, "-O2", "-Wall", "-Werror", "-I", os.path.join(root, "port", "3ds"),
                            os.path.join(HERE, "acm_pool_test.c"), "-o", exe], capture_output=True, text=True) if cc else None
        r = subprocess.run([exe], capture_output=True, text=True) if b and b.returncode == 0 else None
        check("acm_pool_test: a stream reopened without a close keeps one decoder slot",
              r is not None and r.returncode == 0,
              (r.stdout if r else (b.stderr if b else "no C compiler (cc, gcc or clang) on PATH")))

        # ui_font_check: the same string drawn on both screens passes and a different one fails (--font-only); the
        # underline gauges and the LMT box are sampled against the decomp's colours and the HUD's box (--gauge-only).
        # The frame corners need the player's game data, so they run on the Azahar captures only.
        def shot_pair(top_cols, hp_colours, box_same):
            bot = Image.new("RGB", (320, 240), (0, 0, 150))
            top = Image.new("RGB", (400, 240), (30, 40, 30))
            name = [(0, 0, 2, 7), (4, 0, 6, 2), (4, 3, 5, 4), (4, 6, 6, 8), (9, 0, 10, 8), (12, 0, 14, 3), (12, 5, 14, 8),
                    (17, 0, 19, 8), (21, 3, 23, 8), (26, 0, 28, 8), (30, 1, 33, 2), (30, 6, 33, 7)]
            db, dt = ImageDraw.Draw(bot), ImageDraw.Draw(top)
            for (a, b, c, d) in name:
                db.rectangle([8 + a, 34 + b, 8 + c, 34 + d], fill=(255, 255, 255))
            for (a, b, c, d) in top_cols:
                dt.rectangle([40 + 14 + a, 175 + b, 40 + 14 + c, 175 + d], fill=(230, 230, 230))
            # HP: bottom fill row 56 x 64..124, top row 182 x 144..204; MP: bottom row 68, top 207..237
            for img, x0, y, w, cols in ((bot, 64, 56, 60, hp_colours), (top, 40 + 144, 182, 60, [(0x00, 0x80, 0xFF)]),
                                        (bot, 64, 68, 60, [(0x00, 0xFF, 0x80)]), (top, 40 + 207, 182, 30, [(0x00, 0xFF, 0x80)])):
                for i in range(w):
                    t = i / float(w)
                    img.putpixel((x0 + i, y), tuple(int(cols[0][j] + (0xC8 - cols[0][j]) * t) for j in range(3)))
            # the LMT box: the same frame pixels on both screens (bottom at 40,70; top at game 238,175), or a different one
            for r in range(9):
                for c in range(38):
                    v = 0x7B if (c in (0, 36) or r in (0, 7)) else 0xAD if (c in (1, 35)) else 0x18
                    bot.putpixel((40 + c, 70 + r), (v, v, v))
                    top.putpixel((40 + 238 + c, 175 + r), (v, v, v) if box_same else (0, 0, 0))
            return bot, top

        name_cols = [(0, 0, 2, 7), (4, 0, 6, 2), (4, 3, 5, 4), (4, 6, 6, 8), (9, 0, 10, 8), (12, 0, 14, 3), (12, 5, 14, 8),
                     (17, 0, 19, 8), (21, 3, 23, 8), (26, 0, 28, 8), (30, 1, 33, 2), (30, 6, 33, 7)]
        other = [(0, 0, 6, 1), (0, 3, 6, 4), (0, 7, 6, 8), (8, 0, 9, 8), (11, 2, 20, 3), (11, 5, 20, 6), (22, 0, 24, 8),
                 (26, 4, 33, 5)]
        for label, cols, hp, box, flag, want in (("same string", name_cols, [(0x00, 0x80, 0xFF)], True, "--font-only", 0),
                                                  ("other string", other, [(0x00, 0x80, 0xFF)], True, "--font-only", 1),
                                                  ("right gauges and LMT box", name_cols, [(0x00, 0x80, 0xFF)], True, "--gauge-only", 0),
                                                  ("wrong HP colour", name_cols, [(0xFF, 0x00, 0x00)], True, "--gauge-only", 1),
                                                  ("LMT box unlike the HUD's", name_cols, [(0x00, 0x80, 0xFF)], False, "--gauge-only", 1)):
            b, t = shot_pair(cols, hp, box)
            d = os.path.join(tmp, "uifont-" + label.replace(" ", "_").replace(",", "").replace("'", ""))
            os.makedirs(d)
            b.save(os.path.join(d, "bottom-x.png"))
            t.save(os.path.join(d, "top-x.png"))
            r = run("ui_font_check.py", d, "x", flag)
            check("ui_font_check: " + label, (r.returncode == 0) == (want == 0), r.stdout + r.stderr)

        # ui_polish_check: a text path that scales its glyphs is flagged, the real one is not
        sys.path.insert(0, HERE)
        import ui_polish_check as UP
        good = "C2D_DrawImageAt(g.img[c][k], x, y, 0, NULL, 1.0f, 1.0f);"
        check("ui_polish_check: unscaled glyph call passes", UP.scale_ok(good), good)
        check("ui_polish_check: squeezed glyph call flagged", not UP.scale_ok("C2D_DrawImageAt(g.img[c][k], x, y, 0, NULL, sx, 1.0f);"), "sx")
        r = run("ui_polish_check.py", os.path.join(tmp, "nonexistent"), "--static-only")
        check("ui_polish_check: the real gg_text draws unscaled", r.returncode == 0, r.stdout + r.stderr)

        # exit_check: a clean shutdown passes; a GPU call reached during shutdown fails and is listed.
        for name, text in (("ex_clean", "boot ok\nshutdown: complete\n"),
                           ("ex_dirty", "boot ok\ngfx: ASSERT FAILED GPU call during shutdown: C3D_FrameEnd in gfxn_present\nshutdown: complete\n")):
            os.makedirs(os.path.join(tmp, name))
            with open(os.path.join(tmp, name, "ff7.log"), "w") as fh:
                fh.write(text)
        r = run("exit_check.py", os.path.join(tmp, "ex_clean"))
        check("exit_check: clean shutdown passes", r.returncode == 0, r.stdout + r.stderr)
        r = run("exit_check.py", os.path.join(tmp, "ex_dirty"))
        check("exit_check: GPU call during shutdown fails", r.returncode == 1 and "C3D_FrameEnd in gfxn_present" in r.stdout, r.stdout + r.stderr)
        # exit_check --static: a port file calling a blocking GPU function must include gpu_guard.h (the real tree must pass).
        sd = os.path.join(tmp, "ex_static")
        os.makedirs(sd)
        with open(os.path.join(sd, "bad.c"), "w") as fh:
            fh.write("#include <citro3d.h>\nvoid f(void) { C3D_FrameSync(); }\n")
        with open(os.path.join(sd, "good.cpp"), "w") as fh:
            fh.write("#include <citro3d.h>\n#include \"gpu_guard.h\"\nvoid g(void) { C3D_FrameEnd(0); }\n")
        r = run("exit_check.py", "--static", sd)
        check("exit_check --static: unguarded file fails", r.returncode == 1 and "bad.c" in r.stdout and "good.cpp" not in r.stdout, r.stdout + r.stderr)
        r = run("exit_check.py", "--static")
        check("exit_check --static: port/3ds has no unguarded blocking GPU call", r.returncode == 0, r.stdout + r.stderr)
        # ui_page_check: a title-panel page after gameplay has started fails; a steady field page passes
        for label, page, want in (("steady field", "field", 0), ("transitional other", "other", 1)):
            d = os.path.join(tmp, "page-" + label.replace(" ", "_"))
            os.makedirs(d)
            with open(os.path.join(d, "ff7.log"), "w") as fh:
                fh.write("ui: page opening (game mode 1)\nui: layout 1 (game mode 3, movie 0, started 1)\n"
                         "ui: page %s (game mode 9)\n" % page)
            r = run("ui_page_check.py", d)
            check("ui_page_check: " + label, (r.returncode == 0) == (want == 0), r.stdout + r.stderr)

        # perf_report: a PERF_DETAIL session prints the frame split and counters; an old session (no detail
        # columns) still parses and prints no split.
        base = ("kind,t_s,ctx,sub,frames,span_ms,p50_ms,p95_ms,max_ms,over,budget_ms,input_ms,game_ms,render_ms,wait_ms,"
                "sound_ms,tex_ms,movie_ms,other_ms,tex_n,tex_kb,sd_n,sd_kb,sd_ms,heap_kb,linear_free_kb,tex_mem_kb,ovh_us,note")
        det = ",d3d_ms,driver_ms,gte_ms,draws,verts,tex_binds,state_changes,rt_switches,hooks"
        # 10 frames of 40 ms: game 10 (logic) + d3d 3 + driver 4 + gte 6 + tex 1 + render 3 + wait 12 + other 1 = 40
        row = "second,0,field,5,10,400.000,40,40,40,0,33.300,0,10.000,3.000,12.000,0,1.000,0,1.000,20,64,0,0,0.000,1000,2000,300,50,"
        with open(os.path.join(tmp, "new.csv"), "w") as fh:
            fh.write("# console=New3DS\n" + base + det + "\n" + row + ",3.000,4.000,6.000,1500,45000,300,200,20,900\n")
        with open(os.path.join(tmp, "old.csv"), "w") as fh:
            fh.write("# console=New3DS\n" + base + "\n" + row + "\n")
        r = run("perf_report.py", os.path.join(tmp, "new.csv"))
        check("perf_report: PERF_DETAIL split and counters", r.returncode == 0 and "Frame split" in r.stdout
              and "150.0" in r.stdout and "4500" in r.stdout and "gte" in r.stdout, r.stdout + r.stderr)
        # logic split columns (after hooks) and the ovh-vs-frame check: ovh 111790 us on a 40 ms frame is impossible
        lg = det + ",l1_ms,l2_ms,l3_ms,l4_ms,l5_ms,steps"
        rowb = "second,0,battle,5,10,400.000,40,40,40,0,66.700,0,10.000,3.000,12.000,0,1.000,0,1.000,20,64,0,0,0.000,1000,2000,300,%d,"
        tail = ",3.000,4.000,6.000,1500,45000,300,200,20,900,2.000,3.000,4.000,1.000,5.000,20\n"
        with open(os.path.join(tmp, "lg.csv"), "w") as fh:
            fh.write("# console=New3DS\n" + base + lg + "\n" + rowb % 50 + tail)
        with open(os.path.join(tmp, "badovh.csv"), "w") as fh:
            fh.write("# console=New3DS\n" + base + lg + "\n" + rowb % 111790 + tail)
        r = run("perf_report.py", "--check", os.path.join(tmp, "lg.csv"))
        check("perf_report: logic split", r.returncode == 0 and "Logic split" in r.stdout and "UI 5.00" in r.stdout and "pacing spin 1.00" in r.stdout
              and "steps/frame 2.00" in r.stdout and "WARNING" not in r.stdout, r.stdout + r.stderr)
        r = run("perf_report.py", "--check", os.path.join(tmp, "badovh.csv"))
        check("perf_report: ovh above the frame is flagged", r.returncode == 2 and "exceeds" in r.stdout, r.stdout + r.stderr)
        r = run("perf_report.py", os.path.join(tmp, "old.csv"))
        check("perf_report: old session without detail columns", r.returncode == 0 and "Frame split" not in r.stdout and "field" in r.stdout,
              r.stdout + r.stderr)

        # Double-pacer detector (Stage 0). Synthetic seconds shaped like three situations: an Azahar PERF_DETAIL run
        # (battle 77 = 66.7 + ~8, field ~38 = 33.3 + ~4.5; render split into resolve/ui/frame_end), a hardware
        # release run (field 36.1 = 33.3 + 2.5, battle 70.7 = 66.7 + 4.0), and a vblank-quantised run whose frame
        # is the target rounded up to whole vblanks with the render inside it (field 33.4, battle 66.9).
        def pacing_csv(name, plan, detail):
            hdr = base + (det + ",l1_ms,l2_ms,l3_ms,l4_ms,l5_ms,steps,vsync_ms,gpuwait_ms,resolve_ms,ui_ms,frame_end_ms,"
                          "gpu_ms,vb1,vb2,vb3,vb4,vb5,vb6,vt_tl,vt_lv,vt_v,pr_list,pr_strip,pr_fan,pr_line" if detail else "")
            lines = ["# console=New3DS", hdr]
            for ctx, budget, frame, render in plan:
                for t in range(12):
                    n = 20
                    fr = frame + (0.1 if t % 2 else -0.1)  # jitter well inside the 0.5 ms tolerance
                    # base columns: input game render wait sound tex movie other (all but render are filler that sums)
                    r_base = render if not detail else render - 4.0
                    line = "second,%d,%s,0,%d,%.3f,%.1f,%.1f,%.1f,0,%.3f,0,%.3f,%.3f,%.3f,0,0,0,0,0,0,0,0,0,1000,2000,300,50," % (
                        t, ctx, n, n * fr, fr, fr, fr, budget, 5.0, r_base, 1.0)
                    if detail:
                        line += (",0,0,0,100,3000,50,20,2,900,1,1,1,1,1,20,2.0,3.0,2.0,1.5,0.5,8.0,0,0,0,0,%d,0,50,0,%d,%d,0,0,0" % (
                            n, n, n))
                    lines.append(line)
            path = os.path.join(tmp, name)
            with open(path, "w") as fh:
                fh.write("\n".join(lines) + "\n")
            return path
        r = run("perf_report.py", "--check", pacing_csv("pace_azahar.csv", [("field", 33.3, 38.1, 4.5), ("battle", 66.7, 74.7, 8.0)], True))
        check("perf_report: Azahar-shaped session flags both double pacers", r.returncode == 2 and "DOUBLE PACER: field" in r.stdout
              and "DOUBLE PACER: battle" in r.stdout and "resolve 2.00" in r.stdout, r.stdout + r.stderr)
        r = run("perf_report.py", "--check", pacing_csv("pace_hw.csv", [("field", 33.3, 36.1, 2.5), ("battle", 66.7, 70.7, 4.0)], False))
        check("perf_report: hardware-shaped session flags both double pacers", r.returncode == 2 and "DOUBLE PACER: field" in r.stdout
              and "DOUBLE PACER: battle" in r.stdout, r.stdout + r.stderr)
        r = run("perf_report.py", "--check", pacing_csv("pace_vb.csv", [("field", 33.3, 33.4, 4.0), ("battle", 66.7, 66.9, 4.0)], False))
        check("perf_report: vblank-quantised session is not flagged", r.returncode == 0 and "DOUBLE PACER" not in r.stdout
              and "Pacing" in r.stdout, r.stdout + r.stderr)

        # A session that flips pace=game -> pace=vblank: marker rows with note pace=<mode> split it, and each mode gets
        # its own tables (perf_report) and checks (pacing_check; a pace=game segment is reported, not checked).
        def pace_split_csv(name, first, second, steps_per_20=20):
            def body(path):
                with open(path) as fh:
                    return [l for l in fh.read().splitlines() if l and not l.startswith("#")]
            a_rows, b_rows = body(pacing_csv("ps_a.csv", first, True)), body(pacing_csv("ps_b.csv", second, True))
            hdr = a_rows[0].split(",")
            def shifted(line, dt):
                f = line.split(",")
                f[1] = str(int(f[1]) + dt)
                if steps_per_20 != 20:
                    f[hdr.index("steps")] = str(steps_per_20)
                return ",".join(f)
            def marker(t, note):
                f = [""] * len(hdr)
                f[0], f[1], f[2], f[3], f[hdr.index("note")] = "marker", str(t), first[0][0], "0", note
                return ",".join(f)
            lines = ["# console=New3DS", a_rows[0]] + a_rows[1:] + [marker(12, "pace=vblank")] + [shifted(l, dt) for dt in (12, 24) for l in b_rows[1:]]
            path = os.path.join(tmp, name)
            with open(path, "w") as fh:
                fh.write("\n".join(lines) + "\n")
            return path
        split_ok = pace_split_csv("pace_split.csv", [("field", 33.3, 38.1, 4.5)], [("field", 33.3, 33.4, 4.0)])
        r = run("perf_report.py", "--check", split_ok)
        check("perf_report: pace markers split the session; the pace=game double pacer is expected", r.returncode == 0
              and "=== pace=game: t=0..11 s" in r.stdout and "=== pace=vblank: t=12..35 s" in r.stdout
              and "DOUBLE PACER: field" in r.stdout and "not a --check failure" in r.stdout, r.stdout + r.stderr)
        r = run("pacing_check.py", "--steps", split_ok)
        check("pacing_check: per-mode segments; only pace=vblank is checked, steps/s within 0.1%", r.returncode == 0
              and "pace=game segment (t=0..11 s), not checked" in r.stdout and "pace=vblank segment (t=12..35 s)" in r.stdout
              and "steps 29.940/s" in r.stdout, r.stdout + r.stderr)
        split_bad = pace_split_csv("pace_split_bad.csv", [("field", 33.3, 33.4, 4.0)], [("field", 33.3, 38.1, 4.5)])
        r = run("perf_report.py", "--check", split_bad)
        check("perf_report: a double pacer in the pace=vblank segment fails --check", r.returncode == 2
              and "DOUBLE PACER: field" in r.stdout, r.stdout + r.stderr)
        r = run("pacing_check.py", split_bad)
        check("pacing_check: a slow pace=vblank segment fails", r.returncode == 1 and "FAIL (below 97%)" in r.stdout, r.stdout + r.stderr)
        r = run("pacing_check.py", "--steps", pace_split_csv("pace_split_steps.csv", [("field", 33.3, 38.1, 4.5)],
                                                             [("field", 33.3, 33.4, 4.0)], steps_per_20=21))
        check("pacing_check: --steps fails one catch-up step per 20 frames", r.returncode == 1
              and "more than 0.1% off" in r.stdout, r.stdout + r.stderr)

        # luma_dump: a synthetic HOME Menu svcBreak panic is a system crash (exit 3); our own alignment data abort is
        # ours (exit 0); anything else is not a dump (exit 2). Layout as Luma 1.3 writes it.
        def luma(name, etype, regs, code_words, pname, title):
            body = struct.pack("<23I", *regs) + struct.pack("<%dI" % len(code_words), *code_words) + bytes(16)
            add = pname.encode().ljust(8, b"\0") + struct.pack("<Q", title)
            hdr = struct.pack("<2I8I", 0xDEADC0DE, 0xDEADCAFE, (1 << 16) | 3, 11, etype, 40 + len(body) + 16, 92,
                              4 * len(code_words), 16, 16)
            path = os.path.join(tmp, name)
            with open(path, "wb") as fh:
                fh.write(hdr + body + add)
            return path
        regs = [0] * 23
        regs[15], regs[16], regs[18] = 0x136F28, 0x60000010, 2
        r = run("luma_dump.py", luma("menu.dmp", 2, regs, [0xE12FFF1E, 0xEF00003C], "menu", 0x0004003000008F02))
        check("luma_dump: HOME Menu svcBreak panic is a system crash", r.returncode == 3 and "svcBreak: panic" in r.stdout
              and "HOME Menu (USA)" in r.stdout, r.stdout + r.stderr)
        regs = [0] * 23
        regs[15], regs[16], regs[17], regs[19] = 0x3E3120, 0x10, 0x1, 0x80FFDA2
        r = run("luma_dump.py", luma("ours.dmp", 3, regs, [0xEDD16A00], "FF7-3DS", 0x000400000F7F7300))
        check("luma_dump: our alignment fault is ours", r.returncode == 0 and "OUR GAME" in r.stdout
              and "alignment, read at 080ffda2" in r.stdout, r.stdout + r.stderr)
        with open(os.path.join(tmp, "junk.dmp"), "wb") as fh:
            fh.write(b"not a dump" * 8)
        r = run("luma_dump.py", os.path.join(tmp, "junk.dmp"))
        check("luma_dump: not a dump", r.returncode == 2, r.stdout + r.stderr)

        # pacing_check: fields at 30 and battles at 15 pass; the double-paced rates (26 and 13.4) fail. Each stretch's
        # first and last second are dropped, and a short 60 fps stretch inside battle doesn't lift its median.
        def pacing_csv(name, field_fps, battle_fps):
            rows = []
            for i in range(8):
                rows.append("second,%d,field,0,%d,1000.000,0,0,40,0,33.300,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0," % (i, field_fps))
            for i in range(8):
                rows.append("second,%d,battle,0,%d,1000.000,0,0,80,0,66.700,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0," % (8 + i, battle_fps))
            rows.insert(12, "second,99,battle,0,60,1000.000,0,0,17,0,66.700,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,")
            path = os.path.join(tmp, name)
            with open(path, "w") as fh:
                fh.write("# console=New3DS\n" + base + "\n" + "\n".join(rows) + "\n")
            return path
        r = run("pacing_check.py", pacing_csv("pace_ok.csv", 30, 15))
        check("pacing_check: 30 fps fields and 15 fps battles pass", r.returncode == 0, r.stdout + r.stderr)
        burst = pacing_csv("pace_burst.csv", 30, 15)
        with open(burst, "a") as fh:  # an unpaced 2 s swirl at a stretch edge: 82 frames in 190 ms
            fh.write("second,98,battle,0,82,190.000,0,0,12,0,66.700,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,\n")
        r = run("pacing_check.py", burst)
        check("pacing_check: a short unpaced burst above 65 fps fails", r.returncode == 1 and "no limiter" in r.stdout, r.stdout + r.stderr)
        r = run("pacing_check.py", pacing_csv("pace_bad.csv", 26, 13))
        check("pacing_check: 26 fps fields and 13 fps battles fail", r.returncode == 1 and r.stdout.count("FAIL") >= 3, r.stdout + r.stderr)

        # stereo_check (depth mode): two textured boxes drawn at D = +6 and -4 px over a background at D = 0, saved
        # as the game saves its eyes (240x400 RGBA8, rotated, 8x8 Morton tiles). The probes' block matching must find
        # both disparities within 1 px; a probe that expects the wrong D, and a UI band that differs, must fail.
        import random

        def floor_d(y):  # the feet cases' floor: D grows 0.2 px per row toward the camera, whole px per row
            return int(math.floor(-3 + 0.2 * (y - 150) + 0.5))

        def stereo_run(name, probe_d, diffui, ghost=0, stripes=0, feet=None, inv=None):
            rng = random.Random(7)
            bg = [[rng.randrange(256) for _ in range(400)] for _ in range(240)]
            objs = [((60, 40, 140, 120), 6), ((200, 30, 300, 110), -4)]
            tex = [[[rng.randrange(256) for _ in range(120)] for _ in range(100)] for _ in objs]
            if feet is not None:  # a sloping floor, then a model 8 px wide standing on it, lowest row y 171, D feet
                frng = random.Random(11)
                objs += [((120, 130, 290, 210), floor_d), ((201, 140, 209, 172), feet)]
                tex += [[[frng.randrange(256) for _ in range(170)] for _ in range(80)] for _ in range(2)]
            folder = os.path.join(tmp, name)
            os.makedirs(os.path.join(folder, "stereo"))
            eyes = []
            for e in (-1, 1):  # left, right: each eye moves by e * D / 2
                img = [row[:] for row in bg]
                for (box, d), t in zip(objs, tex):
                    x0, y0, x1, y1 = box
                    for y in range(y0, y1):
                        dy = d(y) if callable(d) else d
                        for x in range(x0, x1):
                            img[y][x + e * dy // 2] = t[y - y0][x - x0]
                if ghost and e == 1:  # a band of the right eye that matches nothing in the left eye (a halo)
                    for y in range(150, 150 + ghost):
                        for x in range(60, 360):
                            img[y][x] = 255 if (x // 3 + y) % 2 else 0
                colour = {}
                if stripes:  # mid-grey rows in both eyes; the right eye has a pure green column every 4 px in them
                    for y in range(150, 150 + stripes):
                        for x in range(60, 360):
                            img[y][x] = 149  # pure green's luma: luma alone sees no difference
                            if e == 1 and x % 4 == 0:
                                colour[(y, x)] = (0, 255, 0)
                buf = bytearray(240 * 400 * 4)
                for y in range(240):
                    for x in range(400):
                        bx, by = 239 - y, x
                        m = (bx & 1) | ((by & 1) << 1) | ((bx & 2) << 1) | ((by & 2) << 2) | ((bx & 4) << 2) | ((by & 4) << 3)
                        o = (((by >> 3) * 30 + (bx >> 3)) * 64 + m) * 4
                        v = img[y][x]
                        c = colour.get((y, x), (v, v, v))
                        buf[o:o + 4] = bytes((255, c[2], c[1], c[0]))  # A B G R
                eyes.append(buf)
            for eye, buf in zip("LR", eyes):
                with open(os.path.join(folder, "stereo", "000100-%s.bin" % eye), "wb") as fh:
                    fh.write(buf)
            diff = sum(1 for i in range(0, len(eyes[0]), 4) if eyes[0][i:i + 4] != eyes[1][i:i + 4])
            with open(os.path.join(folder, "ff7.log"), "w") as fh:
                fh.write("STEREO f=100 stereo=1 slider=100 diffpx=%d hashL=1 hashR=2 frames=50 overflow=0 hazard=0 "
                         "late=0 forced=0 maxentries=90 cmdguard=0 rt=0 debug=0 strength=2 diffui=%d flat=1/2/3 "
                         "untagged=0\n" % (diff, diffui))
                fh.write("STEREOP f=100 s=1.000 k=266.7 zc=0.965 dn=4.0 df=8.0 n=2 60,40,140,120,%.2f "
                         "200,30,300,110,-4.00\n" % probe_d)
                if feet is not None:  # game pixels (top-screen x 201..208, rows 167..171); z from D = k * (z - zc)
                    zfloor = 0.965 + (-3 + 0.2 * 19.5) / 266.7  # the floor boxes' centre row, 169.5
                    fh.write("STEREOFEET f=100 n=1 skip=0 322.0,338.0,334.0,344.0,%.5f,302.0,318.0,%.5f,342.0,358.0,"
                             "%.5f,0,0\n" % (0.965 + feet / 266.7, zfloor, zfloor))
                if inv is not None:
                    fh.write("STEREOINV f=100 verts=900 below=120 inv=%d old=120 worst=0.500\n" % inv)
            return folder
        r = run("stereo_check.py", stereo_run("st_ok", 6.0, 0), "--min-probes", "2")
        check("stereo_check: disparities +6 and -4 px measured within 1 px pass", r.returncode == 0, r.stdout + r.stderr)
        r = run("stereo_check.py", stereo_run("st_bad_d", 2.0, 0), "--min-probes", "2")
        check("stereo_check: a probe 4 px off its expected disparity fails", r.returncode == 1 and "OFF BY" in r.stdout,
              r.stdout + r.stderr)
        r = run("stereo_check.py", stereo_run("st_ghost", 6.0, 0, ghost=4), "--min-probes", "2")
        check("stereo_check: a 4-row band of the right eye that the left eye lacks fails the halo metric",
              r.returncode == 1 and "OVER" in r.stdout and "halo:" in r.stdout, r.stdout + r.stderr)
        r = run("stereo_check.py", stereo_run("st_green", 6.0, 0, stripes=40), "--min-probes", "2")
        check("stereo_check: thin pure green columns in one eye fail the halo metric (RGB, right eye against left)",
              r.returncode == 1 and "OVER" in r.stdout and "R->L" in r.stdout, r.stdout + r.stderr)
        # The feet cases: a model 8 px wide on a floor whose D grows 0.2 px per row. The old probe (a 56x11 box over
        # the feet, a floor box below them, the floor expected at the feet) read the floor behind the legs as the feet
        # and the nearer floor below as the floor beneath, and failed this standing model by about 2.4 px.
        r = run("stereo_check.py", stereo_run("st_feet", 6.0, 0, feet=1), "--min-probes", "2", "--min-feet", "1")
        check("stereo_check: feet probe: a narrow model standing on a sloping floor at its own disparity passes",
              r.returncode == 0 and "feet: 1 measured, 1 within 1 px" in r.stdout, r.stdout + r.stderr)
        r = run("stereo_check.py", stereo_run("st_feet_off", 6.0, 0, feet=5), "--min-probes", "2", "--min-feet", "1")
        check("stereo_check: feet probe: a narrow model 4 px in front of the sloping floor beside it fails",
              r.returncode == 1 and "FEET OFF" in r.stdout, r.stdout + r.stderr)
        r = run("stereo_check.py", stereo_run("st_inv", 6.0, 0, inv=3), "--min-probes", "2")
        check("stereo_check: floor inversions (floor below the walkmesh behind it) fail",
              r.returncode == 1 and "INVERSION" in r.stdout, r.stdout + r.stderr)
        r = run("stereo_check.py", stereo_run("st_inv0", 6.0, 0, inv=0), "--min-probes", "2")
        check("stereo_check: no floor inversions pass", r.returncode == 0 and "0 inverted" in r.stdout,
              r.stdout + r.stderr)
        r = run("stereo_check.py", stereo_run("st_bad_ui", 6.0, 12), "--min-probes", "2")
        check("stereo_check: a UI band that differs between the eyes fails", r.returncode == 1 and "UI band differs" in r.stdout,
              r.stdout + r.stderr)

        # pc_symbols: the EXE_DATA macro after a name is not the name.
        sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
        from pathlib import Path
        from pc_symbols import annotated_globals
        os.makedirs(os.path.join(tmp, "syms"))
        with open(os.path.join(tmp, "syms", "a.cpp"), "w") as fh:
            fh.write("// GLOBAL: FF7 0x00900000\nint g_Table[3] EXE_DATA;\n// GLOBAL: FF7 0x00900010\nFoo g_One EXE_DATA;\n")
        got = annotated_globals(Path(tmp) / "syms")
        check("pc_symbols: a global declared EXE_DATA keeps its own name",
              got == {"g_Table": 0x900000, "g_One": 0x900010}, repr(got))

        exe_data_cases(tmp)
        bounds_cases(tmp)

    print("ci_selftests: %s" % ("all passed" if not failures else "%d failed" % len(failures)))

    return 1 if failures else 0


if __name__ == "__main__":
    sys.exit(main())
