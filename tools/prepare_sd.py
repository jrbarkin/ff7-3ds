#!/usr/bin/env python3
"""Build the SD card contents of FF7-3DS from your own copy of the Steam Edition.

  tools/prepare_sd.py [--steam "<...>/FINAL FANTASY VII Steam Edition"] [--out <dir>]

--steam is optional: the Steam Edition is looked for in the usual places (the Steam folders of Linux, Flatpak,
Windows and macOS, the registry on Windows, every library in steamapps/libraryfolders.vdf). If --out is missing
the script asks for the SD card (or any output folder), so a double clicked standalone builder works.

<dir> becomes sdmc:/3ds/ff7-3ds/ on the card (the port's app root). The script

  1. validates the Steam install (required files, game version where it can be checked),
  2. copies (reflinks on btrfs/XFS/APFS-like filesystems, else plain copies) the data folders the port
     reads (battle cd field lang-<xx> menu midi minigame sound wm music music_ogg png) from
     ff7/workingdir/data into <dir>/data/, keeping the on-disk spelling of every name, because the
     port's plat_map_path matches names against exactly that (port/3ds/file_paths.c), and copies your
     ff7/resources/ff7_1.02/ff7_en byte for byte to <dir>/data/exe/ff7_en: the port reads the game's data
     tables from it at start,
  3. converts the movies with tools/movie_convert.py into <dir>/data/movies_3ds/,
  4. writes <dir>/ff7-3ds-sd.json (what was prepared, from where, sizes) and prints a size summary and
     the remaining steps.

It is idempotent: a file whose size and modification time already match is not copied again (ff7_en is
compared byte for byte with the Steam copy instead, on every run),
converted movies are skipped when up to date, and a second run changes nothing. The Steam folder is
only ever read; --out may not be inside it. Files in <dir> that this script did not put there are left
alone. Not copied: data/movies and lang-<xx>/movies (the raw movies; the 3DS plays the converted ones),
layout_pc, the other languages' archives (field fflevel/gflevel/sflevel/jfleve, cd cr_/disc_ fr gm sp as, menu_ fr gm sp ja,
wm world_ fr gm sp ja, minigame high-/snowboard- fr ge sp and the f/g/s variants), the other Windows executables and
everything else.

Options:  --only NAME... (convert only these movies, for a quick test)   --dry-run (validate and report, write nothing)   --no-movies   --lang xx (default en)
          --jobs N / --quality Q (passed to movie_convert)   --verify (check an existing <dir>, no writes)
          --build (source builders: also build ff7-3ds.3dsx with tools/dkp and copy it into <dir>)

The usual flow does not build anything: download a release (the .3dsx or the .cia) and the builder for your
system (ff7-3ds-builder-<version>-<os>.zip: this script and movie_convert.py with Python and ffmpeg bundled; or
the Python zip, which needs Python 3.10+ and ffmpeg), run it to make the data, and copy both to the SD card.
"""
import argparse
import contextlib
import errno
import filecmp
import hashlib
import io
import json
import os
import re
import shutil
import subprocess
import sys
import time

try:
    import fcntl  # not on Windows: there the copy is a plain copy
except ImportError:
    fcntl = None

HERE = os.path.dirname(os.path.abspath(__file__))
if HERE not in sys.path:
    sys.path.insert(0, HERE)
import movie_convert  # noqa: E402  (runs in this process, so the standalone builder needs no second Python)

STEAM_APPID = "39140"
STEAM_DIRNAME = "FINAL FANTASY VII Steam Edition"
DATA_REL = os.path.join("ff7", "workingdir", "data")
EXE_REL = os.path.join("ff7", "resources", "ff7_1.02", "ff7_en")
# where the copy of it goes below <out>/data: the port opens sdmc:/3ds/ff7-3ds/data/exe/ff7_en
EXE_OUT = "exe/ff7_en"
MANIFEST = "ff7-3ds-sd.json"
FORMAT = 1
FICLONE = 0x40049409

# data folders copied as is (names as on the Steam disk)
PLAIN_DIRS = ["battle", "cd", "field", "menu", "midi", "minigame", "sound", "wm", "music", "music_ogg", "png"]
# The decomp hard-codes the English ("us") archive of every localized file (game/src/ff7/src/main/initpath.cpp
# 478-556: menu/menu_us.lgp, wm/world_us.lgp, minigame/high-us.lgp, snowboard-us.lgp, cd/cr_us.lgp, cd/disc_us.lgp;
# field/flevel.lgp at main.cpp:230), and the port's plat_map_path only maps lang-en/ (port/3ds/file_paths.c
# 267-273), so the other languages' archives are never opened. Files matching these patterns, per data folder, are
# not copied (about 0.55 GB). Everything else in a folder is language neutral or opened by name, so it is kept.
OTHER_LANGUAGE = {
    "field": re.compile(r"[fgsj]fleve?l?\.lgp", re.I),          # fflevel gflevel sflevel jfleve
    "cd": re.compile(r"(cr|disc)_(?!us\.)\w+\.lgp", re.I),       # cr_fr cr_gm cr_sp cr_as disc_fr disc_gm disc_sp
    "menu": re.compile(r"menu_(?!us\.)\w+\.lgp", re.I),          # menu_fr menu_gm menu_sp menu_ja
    "wm": re.compile(r"world_(?!us\.)\w+\.lgp", re.I),           # world_fr world_gm world_sp world_ja
    "minigame": re.compile(r"(high|snowboard)-(?!us\.)\w+\.lgp|[fgs](chocobo|condor|sub)\.lgp|condorj\.lgp", re.I),
}


def is_other_language(folder, name):
    """True for another language's archive in the data folder `folder` (which the build never opens)."""
    rx = OTHER_LANGUAGE.get(folder.lower())
    return bool(rx and rx.fullmatch(name))


# lang-<xx> is copied without its raw movies
LANG_SKIP = {"movies"}

# Files that must exist (lowercase relative path under data/); checked case-insensitively.
REQUIRED = [
    "battle/battle.lgp", "cd/moviecam.lgp", "field/flevel.lgp", "field/char.lgp",
    "menu/menu_us.lgp", "midi/midi.lgp", "minigame/chocobo.lgp", "music/music.idx",
    "music_ogg",
    "lang-{lang}/kernel/kernel.bin", "lang-{lang}/kernel/kernel2.bin", "lang-{lang}/kernel/window.bin",
    "wm", "sound",
    "movies", "lang-{lang}/movies",
]
# Known good: the SHA-256 of the 1.02 ff7_en as the Steam Edition ships it. Another file is a warning when
# preparing (a Steam update could change it, and the port checks the tables it reads from the file itself) and a
# failure for --verify; a missing file or "MZ" header is an error.
EXE_SHA256 = "26998200234f7a49a700bdc1ae5d0a43fd001cc909871a366cf82bdffaa351c9"
STEAM_REPAIR = ("in Steam, open the game's Properties, Installed Files, 'Verify integrity of game files', "
                "then run the builder again")


def sha256_of(path):
    h = hashlib.sha256()
    with open(path, "rb") as f:
        for block in iter(lambda: f.read(1 << 20), b""):
            h.update(block)
    return h.hexdigest()


def source_exe_problem(root):
    """What to tell the player when their own ff7_en is not the known file, else None."""
    exe = os.path.join(root, EXE_REL)
    if os.path.isfile(exe) and sha256_of(exe) == EXE_SHA256:
        return None
    return (f"your own {EXE_REL} differs from the known 1.02 file (SHA-256): {STEAM_REPAIR}. "
            "The program checks its data tables at start and stops if they do not match")


class Fail(Exception):
    pass


def human(n):
    for u in ("B", "KB", "MB", "GB"):
        if n < 1024 or u == "GB":
            return f"{n:.0f} {u}" if u == "B" else f"{n:.1f} {u}"
        n /= 1024


def lookup(base, rel):
    """Resolve the slash separated `rel` below `base` case-insensitively; None if absent."""
    cur = base
    for comp in rel.split("/"):
        try:
            names = os.listdir(cur)
        except OSError:
            return None
        hit = comp if comp in names else next((n for n in names if n.lower() == comp.lower()), None)
        if hit is None:
            return None
        cur = os.path.join(cur, hit)
    return cur


def steam_roots(home=None, env=None, platform=None):
    """Steam client folders worth looking in (existing ones only, in order, no duplicates)."""
    home = home or os.path.expanduser("~")
    env = os.environ if env is None else env
    platform = platform or sys.platform
    cands = []
    if platform == "win32":
        for var in ("ProgramFiles(x86)", "ProgramFiles"):
            if env.get(var):
                cands.append(os.path.join(env[var], "Steam"))
        cands += [r"C:\Program Files (x86)\Steam", r"C:\Program Files\Steam"]
        try:
            import winreg
            for hive, key, val in ((winreg.HKEY_CURRENT_USER, r"Software\Valve\Steam", "SteamPath"),
                                   (winreg.HKEY_CURRENT_USER, r"Software\Valve\Steam", "InstallPath"),
                                   (winreg.HKEY_LOCAL_MACHINE, r"SOFTWARE\WOW6432Node\Valve\Steam", "InstallPath"),
                                   (winreg.HKEY_LOCAL_MACHINE, r"SOFTWARE\Valve\Steam", "InstallPath")):
                try:
                    with winreg.OpenKey(hive, key) as k:
                        cands.append(winreg.QueryValueEx(k, val)[0])
                except OSError:
                    pass
        except ImportError:
            pass
    elif platform == "darwin":
        cands.append(os.path.join(home, "Library", "Application Support", "Steam"))
    else:
        cands += [os.path.join(home, ".local", "share", "Steam"), os.path.join(home, ".steam", "steam"),
                  os.path.join(home, ".steam", "root"),
                  os.path.join(home, ".var", "app", "com.valvesoftware.Steam", ".local", "share", "Steam"),
                  os.path.join(home, "snap", "steam", "common", ".local", "share", "Steam")]
    out, seen = [], set()
    for c in cands:
        c = os.path.normpath(c)
        key = os.path.realpath(c)
        if os.path.isdir(c) and key not in seen:
            seen.add(key)
            out.append(c)
    return out


def library_paths(steam_root):
    """The Steam root itself plus the extra libraries listed in steamapps/libraryfolders.vdf."""
    libs = [steam_root]
    for rel in ("steamapps", "SteamApps", "config"):
        vdf = os.path.join(steam_root, rel, "libraryfolders.vdf")
        try:
            txt = open(vdf, errors="replace").read()
        except OSError:
            continue
        for m in re.finditer(r'"path"\s+"((?:[^"\\]|\\.)*)"', txt):
            libs.append(m.group(1).replace("\\\\", "\\"))
    return libs


def find_in_library(lib):
    """The FF7 Steam Edition install folders in one library (appmanifest first, then the default folder name)."""
    sa = next((os.path.join(lib, d) for d in ("steamapps", "SteamApps") if os.path.isdir(os.path.join(lib, d))), None)
    if sa is None:
        return []
    names = []
    try:
        txt = open(os.path.join(sa, f"appmanifest_{STEAM_APPID}.acf"), errors="replace").read()
        m = re.search(r'"installdir"\s+"([^"]*)"', txt)
        if m:
            names.append(m.group(1))
    except OSError:
        pass
    names.append(STEAM_DIRNAME)
    found = []
    for n in names:
        cand = os.path.join(sa, "common", n)
        if os.path.isdir(os.path.join(cand, DATA_REL)) and cand not in found:
            found.append(cand)
    return found


def discover_steam(home=None, env=None, platform=None):
    """Every FF7 Steam Edition install found, as paths without duplicates."""
    found, seen = [], set()
    for root in steam_roots(home, env, platform):
        for lib in library_paths(root):
            for cand in find_in_library(lib):
                key = os.path.realpath(cand)
                if key not in seen:
                    seen.add(key)
                    found.append(cand)
    return found


def ask(prompt):
    """Read a line, or fail clearly when there is nobody to ask."""
    if not sys.stdin or not sys.stdin.isatty():
        raise Fail("this needs an answer but there is no terminal; pass --steam and --out")
    try:
        return input(prompt).strip().strip('"')
    except EOFError:
        raise Fail("no answer given")


def choose_steam(arg):
    """--steam when given, else auto-detect (and ask when several or none are found)."""
    if arg:
        return find_steam_root(arg)
    found = discover_steam()
    if len(found) == 1:
        print(f"Found the Steam Edition: {found[0]}")
        return find_steam_root(found[0])
    if found:
        print("Found several Steam Edition installs:")
        for i, f in enumerate(found, 1):
            print(f"  {i}. {f}")
        while True:
            a = ask(f"Which one? [1-{len(found)}; or pass --steam <folder>] ")
            if a.isdigit() and 1 <= int(a) <= len(found):
                return find_steam_root(found[int(a) - 1])
    print("The Steam Edition of FINAL FANTASY VII was not found automatically.")
    return find_steam_root(ask(f"Enter the '{STEAM_DIRNAME}' folder (the one with FFVII.exe): "))


def choose_out(arg):
    if arg:
        return arg
    print("Where should the data go? Enter the SD card (for example E:\\ or /media/you/SDCARD) or any folder.\n"
          "The data is written to <that folder>/3ds/ff7-3ds, ready to use as sdmc:/3ds/ff7-3ds/.")
    a = ask("SD card or folder: ")
    if not a:
        raise Fail("no output folder given")
    return os.path.join(os.path.expanduser(a), "3ds", "ff7-3ds")


def find_steam_root(arg):
    """Accept the install folder, or its ff7/workingdir/data subfolder."""
    p = os.path.realpath(os.path.expanduser(arg))
    for cand in (p, os.path.normpath(os.path.join(p, "..", "..", ".."))):
        if os.path.isdir(os.path.join(cand, DATA_REL)):
            return cand
    raise Fail(f"{arg} does not look like the 'FINAL FANTASY VII Steam Edition' folder "
               f"(no {DATA_REL} inside). Pick the folder that contains FFVII.exe.")


def steam_build_id(root):
    """buildid of the installed app from steamapps/appmanifest_*.acf, if findable (informational)."""
    steamapps = os.path.dirname(os.path.dirname(root))
    name = os.path.basename(root)
    try:
        for f in os.listdir(steamapps):
            if re.fullmatch(r"appmanifest_\d+\.acf", f):
                txt = open(os.path.join(steamapps, f), errors="replace").read()
                m = re.search(r'"installdir"\s+"([^"]*)"', txt)
                if m and m.group(1) == name:
                    b = re.search(r'"buildid"\s+"(\d+)"', txt)
                    a = re.search(r'"appid"\s+"(\d+)"', txt)
                    return {"appid": a and a.group(1), "buildid": b and b.group(1)}
    except OSError:
        pass
    return None


def validate(root, lang):
    """Returns (data_dir, info dict, warnings). Raises Fail listing every problem."""
    data = os.path.join(root, DATA_REL)
    problems, warnings = [], []
    for rel in REQUIRED:
        rel = rel.format(lang=lang)
        if lookup(data, rel) is None:
            problems.append(f"missing {DATA_REL}/{rel}")
    langdir = lookup(data, f"lang-{lang}")
    if langdir is None:
        have = sorted(n[5:] for n in os.listdir(data) if n.startswith("lang-"))
        problems.append(f"language '{lang}' not installed (have: {', '.join(have) or 'none'})")
    info = {}
    exe = os.path.join(root, EXE_REL)
    if os.path.isfile(exe):
        with open(exe, "rb") as f:
            head = f.read(2)
        if head != b"MZ":
            problems.append(f"{EXE_REL} is not a Windows executable: {STEAM_REPAIR}")
        elif source_exe_problem(root):
            warnings.append(source_exe_problem(root))
        info["exe_size"] = os.path.getsize(exe)
    else:
        problems.append(f"missing {EXE_REL} (the port reads the game's data tables from it)")
    if not os.path.isfile(os.path.join(root, "FFVII.exe")):
        warnings.append("FFVII.exe not found at the top of the install folder")
    bid = steam_build_id(root)
    if bid:
        info["steam"] = bid
    else:
        warnings.append("no Steam appmanifest found next to the install, build id not recorded")
    if problems:
        raise Fail("the Steam install is incomplete:\n  " + "\n  ".join(problems))
    return data, info, warnings


def plan_dir(src, dst, skip=(), folder=None):
    """Walk `src`; return (files [(src, dst, size, mtime_ns)], dirs [dst dirs]). Names keep their case."""
    files, dirs = [], [dst]
    for cur, dnames, fnames in os.walk(src):
        rel = os.path.relpath(cur, src)
        if rel == ".":
            dnames[:] = [d for d in dnames if d.lower() not in skip]
        out = dst if rel == "." else os.path.join(dst, rel)
        for d in dnames:
            dirs.append(os.path.join(out, d))
        seen = {}
        for n in fnames + dnames:
            if seen.setdefault(n.lower(), n) != n:
                raise Fail(f"{cur}: '{seen[n.lower()]}' and '{n}' differ only by case")
        for n in fnames:
            if folder and rel == "." and is_other_language(folder, n):
                continue
            sp = os.path.join(cur, n)
            st = os.stat(sp)
            files.append((sp, os.path.join(out, n), st.st_size, st.st_mtime_ns))
    return files, dirs


def clone_or_copy(src, dst):
    """Reflink if the filesystem can, else copy. Returns True when it was a reflink."""
    tmp = dst + ".part"
    with open(src, "rb") as fi, open(tmp, "wb") as fo:
        try:
            if fcntl is None:
                raise OSError(errno.ENOSYS, "no reflinks here")
            fcntl.ioctl(fo.fileno(), FICLONE, fi.fileno())
            cloned = True
        except OSError as e:
            if e.errno not in (errno.EOPNOTSUPP, errno.EXDEV, errno.EINVAL, errno.ENOTTY, errno.ENOSYS):
                raise
            shutil.copyfileobj(fi, fo, 1 << 20)
            cloned = False
    os.chmod(tmp, 0o644)
    os.replace(tmp, dst)
    return cloned


def up_to_date(dst, size, mtime_ns):
    try:
        st = os.stat(dst)
    except OSError:
        return False
    return st.st_size == size and st.st_mtime_ns == mtime_ns


def copy_all(plan, dry):
    stats = {"copied": 0, "reflinked": 0, "skipped": 0, "bytes": 0, "bytes_new": 0}
    for name, (files, dirs) in plan.items():
        n_new = 0
        for d in dirs:
            if not dry:
                os.makedirs(d, exist_ok=True)
        for sp, dp, size, mt in files:
            stats["bytes"] += size
            # ff7_en by content: the program refuses a damaged copy, whatever its size and time say
            current = (os.path.isfile(dp) and filecmp.cmp(sp, dp, shallow=False)) if name == "exe" \
                else up_to_date(dp, size, mt)
            if current:
                stats["skipped"] += 1
                continue
            n_new += 1
            stats["bytes_new"] += size
            if dry:
                continue
            if clone_or_copy(sp, dp):
                stats["reflinked"] += 1
            else:
                stats["copied"] += 1
            os.utime(dp, ns=(mt, mt))
        print(f"  {name:14} {len(files):6} files {human(sum(f[2] for f in files)):>9}"
              f"  {'would copy' if dry else 'copied'} {n_new}", flush=True)
    return stats


def tree_stats(path):
    n = b = 0
    for cur, _, fnames in os.walk(path):
        for f in fnames:
            n += 1
            b += os.path.getsize(os.path.join(cur, f))
    return n, b


def verify(out, lang, exe_hash=True):
    """Check an existing <out>: the required files exist (case-insensitively, with the port's lookups),
    ff7_en is the known file (unless exe_hash is False) and the movies are present. Returns a list of problems."""
    data = os.path.join(out, "data")
    bad = []
    for rel in REQUIRED:
        rel = rel.format(lang=lang)
        if rel in ("movies", f"lang-{lang}/movies"):
            continue
        if lookup(data, rel) is None:
            bad.append(f"missing data/{rel}")
    exe = lookup(data, EXE_OUT)
    if exe is None:
        bad.append(f"missing data/{EXE_OUT} (run the builder again without --verify)")
    elif exe_hash and sha256_of(exe) != EXE_SHA256:
        bad.append(f"data/{EXE_OUT} is not the known 1.02 file (SHA-256): run the builder again without --verify")
    mdir = os.path.join(data, "movies_3ds")
    if not os.path.isdir(mdir) or not any(f.endswith(".ogv") for f in os.listdir(mdir)):
        bad.append("data/movies_3ds has no .ogv files")
    return bad


def build_program(out):
    """Source builders: build ff7-3ds.3dsx in the pinned container and copy it into <out>."""
    repo = os.path.dirname(HERE)
    dkp = os.path.join(repo, "tools", "dkp")
    if not os.path.isfile(dkp):
        raise Fail("--build needs a source checkout (tools/dkp); this folder is the builder zip, "
                   "so download the .3dsx or .cia from the release instead")
    print("\nBuilding ff7-3ds.3dsx with tools/dkp ...", flush=True)
    jobs = str(os.cpu_count() or 4)
    if subprocess.run([dkp, "make", "-j" + jobs], cwd=repo).returncode != 0:
        raise Fail("the build failed (see above)")
    os.makedirs(out, exist_ok=True)
    shutil.copy2(os.path.join(repo, "ff7-3ds.3dsx"), os.path.join(out, "ff7-3ds.3dsx"))
    print(f"Copied ff7-3ds.3dsx to {out}")


def next_steps(out, built=False):
    step1 = ("  1. ff7-3ds.3dsx was built and copied into the folder above." if built else
             "  1. Get the program from the project's releases page. Either install ff7-3ds.cia with FBI (Remote Install,\n"
             "     Scan QR Code with the release's QR picture; starts from the HOME Menu), or copy ff7-3ds.3dsx to the\n"
             "     card as sdmc:/3ds/ff7-3ds/ff7-3ds.3dsx (Homebrew Launcher). Both read sdmc:/3ds/ff7-3ds/data/.")
    return f"""
Next steps
{step1}
  2. Copy the prepared folder to the card:   {out}  ->  sdmc:/3ds/ff7-3ds/
     (merge it into the card's 3ds/ff7-3ds folder; save files go to sdmc:/3ds/ff7-3ds/save/).
  3. Sound needs the 3DS DSP firmware: on the console run DSP1 (from the Homebrew Launcher) once, which
     writes sdmc:/3ds/dspfirm.cdc. Without it the game runs silent. Azahar users put a dumped dspfirm.cdc in the emulated sdmc:/3ds/ folder.
  4. Start the game from the Homebrew Launcher (the .3dsx) or the HOME Menu (the .cia). See docs/sd-setup.md."""


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__.split("\n\n")[0],
                                 formatter_class=argparse.RawDescriptionHelpFormatter, epilog=__doc__)
    ap.add_argument("--steam", help="the 'FINAL FANTASY VII Steam Edition' folder (default: find it)")
    ap.add_argument("--out", help="output folder (becomes sdmc:/3ds/ff7-3ds/); asked for when missing")
    ap.add_argument("--only", nargs="+", metavar="NAME", help="convert only these movies (a quick test)")
    ap.add_argument("--lang", default="en", help="language folder to include (default: en)")
    ap.add_argument("--dry-run", action="store_true", help="validate and report, write nothing")
    ap.add_argument("--no-movies", action="store_true", help="skip the movie conversion")
    ap.add_argument("--verify", action="store_true", help="only check an existing --out, write nothing")
    ap.add_argument("--jobs", type=int, help="parallel movie encodes")
    ap.add_argument("--quality", type=int, help="Theora quality for movie_convert")
    ap.add_argument("--build", action="store_true",
                    help="source builders: also build ff7-3ds.3dsx with tools/dkp and copy it into --out")
    args = ap.parse_args(argv)

    try:
        root = choose_steam(args.steam)
        out = os.path.realpath(os.path.expanduser(choose_out(args.out)))
        if out == root or out.startswith(root + os.sep) or root.startswith(out + os.sep):
            raise Fail("--out and the Steam folder may not contain each other (the Steam folder is never written)")
        if args.verify:
            bad = verify(out, args.lang)
            own = source_exe_problem(root)
            if own:
                bad.append(own)
            for b in bad:
                print("FAIL:", b)
            print("verify:", "FAILED" if bad else "ok")
            return 1 if bad else 0

        print(f"Steam install: {root}")
        data, info, warnings = validate(root, args.lang)
        for w in warnings:
            print("warning:", w)
        print("Validated: required files present"
              + (f", Steam build {info['steam']['buildid']}" if info.get("steam") else "")
              + f", ff7_en {info['exe_size']} bytes")

        plan = {}
        for name in PLAIN_DIRS:
            src = lookup(data, name)
            if src is None:
                print(f"note: no {name} folder in the install, skipped")
                continue
            plan[name] = plan_dir(src, os.path.join(out, "data", os.path.basename(src)), folder=name)
        langdir = lookup(data, f"lang-{args.lang}")
        plan[os.path.basename(langdir)] = plan_dir(
            langdir, os.path.join(out, "data", os.path.basename(langdir)), skip=LANG_SKIP)
        exe, exe_dst = os.path.join(root, EXE_REL), os.path.join(out, "data", *EXE_OUT.split("/"))
        st = os.stat(exe)
        plan["exe"] = ([(exe, exe_dst, st.st_size, st.st_mtime_ns)], [os.path.dirname(exe_dst)])

        print(f"\n{'Would copy' if args.dry_run else 'Copying'} the data folders and ff7_en into {out}/data")
        if not args.dry_run:
            os.makedirs(os.path.join(out, "data"), exist_ok=True)
        stats = copy_all(plan, args.dry_run)

        movies = None
        mdir = os.path.join(out, "data", "movies_3ds")
        conv = ["--steam-data", data, "--lang", args.lang, "--out", mdir]
        if args.only:
            conv += ["--only"] + args.only
        if args.jobs:
            conv += ["--jobs", str(args.jobs)]
        if args.quality is not None:
            conv += ["--quality", str(args.quality)]
        if args.no_movies:
            print("\nMovies: skipped (--no-movies). The intro and cutscene movies will not play.")
        elif args.dry_run:
            print("\nMovies: would run movie_convert " + " ".join(conv))
            with contextlib.redirect_stdout(io.StringIO()):
                rc = movie_convert.main(conv + ["--list"])
            if rc:
                raise Fail("no movies found in the Steam install")
        else:
            print("\nConverting movies (this takes a while the first time) ...", flush=True)
            if movie_convert.main(conv) != 0:
                raise Fail("movie conversion failed (see above); the rest of the data was copied, "
                           "rerun to retry only the movies")
            movies = len([f for f in os.listdir(mdir) if f.endswith(".ogv")])
            if args.only:
                print(f"Note: --only converted a subset ({movies} movies); rerun without it for the rest.")

        if args.dry_run:
            print(f"\nDry run: {stats['bytes'] - stats['bytes_new']} bytes already in place, "
                  f"{human(stats['bytes_new'])} would be written (plus movies). Nothing was written.")
            return 0

        folders = {}
        for name in sorted(os.listdir(os.path.join(out, "data")), key=str.lower):
            p = os.path.join(out, "data", name)
            if os.path.isdir(p):
                n, b = tree_stats(p)
                folders[name] = {"files": n, "bytes": b}
        total = sum(v["bytes"] for v in folders.values())
        manifest = {"format": FORMAT, "tool": "tools/prepare_sd.py", "steam_root": root, "lang": args.lang,
                    "game": info, "movies_converted": movies, "no_movies": args.no_movies,
                    "folders": folders, "total_bytes": total,
                    "prepared_utc": time.strftime("%Y-%m-%dT%H:%M:%SZ", time.gmtime())}
        # keep the time stable when nothing changed, so a rerun leaves the manifest byte-identical
        mp = os.path.join(out, MANIFEST)
        if os.path.exists(mp):
            try:
                old = json.load(open(mp))
                if {k: v for k, v in old.items() if k != "prepared_utc"} == \
                        {k: v for k, v in manifest.items() if k != "prepared_utc"}:
                    manifest["prepared_utc"] = old.get("prepared_utc", manifest["prepared_utc"])
            except (OSError, ValueError):
                pass
        with open(mp + ".tmp", "w") as f:
            json.dump(manifest, f, indent=1)
            f.write("\n")
        os.replace(mp + ".tmp", mp)

        print("\nSize summary (data/)")
        for name, v in folders.items():
            print(f"  {name:14} {v['files']:6} files {human(v['bytes']):>10}")
        print(f"  {'total':14} {sum(v['files'] for v in folders.values()):6} files {human(total):>10}"
              f"   (this run: {stats['skipped']} files already current, {stats['reflinked']} reflinked, "
              f"{stats['copied']} copied)")
        print("  Note: reflinked files take no extra space here but a copy to the SD card needs the full size.")
        # the copy was just compared with the source, and validate has said if that is not the known file
        bad = verify(out, args.lang, exe_hash=False) if not args.no_movies else []
        for b in bad:
            print("FAIL:", b)
        if bad:
            return 1
        print(f"\nManifest: {mp}")
        if args.build:
            build_program(out)
        print(next_steps(out, built=args.build))
        return 0
    except Fail as e:
        print(f"error: {e}", file=sys.stderr)
        return 1


def run():
    """Entry point. A double clicked standalone builder (Windows) keeps its window open at the end."""
    code = main()
    if (getattr(sys, "frozen", False) and sys.platform == "win32" and len(sys.argv) == 1
            and sys.stdin and sys.stdin.isatty()):
        input("\nPress Enter to close this window.")
    return code


if __name__ == "__main__":
    sys.exit(run())
