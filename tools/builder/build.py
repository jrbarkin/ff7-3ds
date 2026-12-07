#!/usr/bin/env python3
"""Build the standalone FF7-3DS builder for one platform (Python and a static ffmpeg inside, nothing to install).

    python3 tools/builder/build.py --version 0.1.0-alpha.1 [--platform linux-x64|windows-x64] [--out dist]

Steps: download the pinned static ffmpeg (tools/builder/ffmpeg-pins.json: url and sha256, refused on a
mismatch), unpack ffmpeg, ffprobe and its GPL license text, run PyInstaller (onefile) on
tools/builder/ff7-3ds-builder.spec, and write <out>/ff7-3ds-builder-<version>-<platform>.zip with the
program, README.md, LICENSE (the project's GPL-3.0), FFMPEG-LICENSE.txt (ffmpeg's GPL text) and
THIRD_PARTY_NOTICES.md. PyInstaller must be installed (pip install pyinstaller) and builds only for the
system it runs on, so each platform is built on its own runner (see .github/workflows/release.yml).

--ffmpeg-cache DIR keeps the downloads between runs (default: ~/.cache/ff7-3ds-builder).
Standard library only apart from PyInstaller.
"""
import argparse
import hashlib
import json
import os
import shutil
import subprocess
import sys
import tarfile
import urllib.request
import zipfile

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(os.path.dirname(HERE))
FIXED_TIME = (2020, 1, 1, 0, 0, 0)


def host_platform():
    if sys.platform == "win32":
        return "windows-x64"
    if sys.platform.startswith("linux"):
        return "linux-x64"
    raise SystemExit(f"no pinned ffmpeg for {sys.platform}; use --platform")


def sha256(path):
    h = hashlib.sha256()
    with open(path, "rb") as f:
        for chunk in iter(lambda: f.read(1 << 20), b""):
            h.update(chunk)
    return h.hexdigest()


def fetch(pin, cache):
    """The pinned archive in `cache`, downloaded when missing, always checked against the pinned sha256."""
    os.makedirs(cache, exist_ok=True)
    path = os.path.join(cache, pin["archive"])
    if not os.path.isfile(path) or sha256(path) != pin["sha256"]:
        print(f"downloading {pin['url']}", flush=True)
        tmp = path + ".part"
        with urllib.request.urlopen(pin["url"]) as r, open(tmp, "wb") as f:
            shutil.copyfileobj(r, f, 1 << 20)
        os.replace(tmp, path)
    got = sha256(path)
    if got != pin["sha256"]:
        raise SystemExit(f"{path}: sha256 {got} does not match the pinned {pin['sha256']}; refusing to use it")
    print(f"ffmpeg archive ok: sha256 {got}")
    return path


def unpack(pin, archive, dest):
    """Put ffmpeg, ffprobe and LICENSE.txt of the archive flat into `dest`."""
    os.makedirs(dest, exist_ok=True)
    exe, pre = pin["exe"], pin["prefix"]
    want = {f"{pre}/bin/ffmpeg{exe}": f"ffmpeg{exe}", f"{pre}/bin/ffprobe{exe}": f"ffprobe{exe}",
            f"{pre}/LICENSE.txt": "LICENSE.txt"}
    if archive.endswith(".zip"):
        with zipfile.ZipFile(archive) as z:
            for src, name in want.items():
                with z.open(src) as fi, open(os.path.join(dest, name), "wb") as fo:
                    shutil.copyfileobj(fi, fo, 1 << 20)
    else:
        with tarfile.open(archive) as t:
            for src, name in want.items():
                fi = t.extractfile(src)
                with open(os.path.join(dest, name), "wb") as fo:
                    shutil.copyfileobj(fi, fo, 1 << 20)
    for name in want.values():
        if name.startswith("ff"):
            os.chmod(os.path.join(dest, name), 0o755)


def write_zip(out, top, files):
    """files: [(name in zip, path, mode)]; sorted entries and fixed times, so the zip layout is stable."""
    with zipfile.ZipFile(out, "w", zipfile.ZIP_DEFLATED, compresslevel=9) as z:
        for name, path, mode in sorted(files):
            zi = zipfile.ZipInfo(f"{top}/{name}", FIXED_TIME)
            zi.compress_type = zipfile.ZIP_DEFLATED
            zi.external_attr = (0o100000 | mode) << 16
            zi.create_system = 3
            with open(path, "rb") as f:
                z.writestr(zi, f.read())


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__.split("\n\n")[0],
                                 formatter_class=argparse.RawDescriptionHelpFormatter, epilog=__doc__)
    ap.add_argument("--version", required=True)
    ap.add_argument("--platform", default=None, choices=["linux-x64", "windows-x64"])
    ap.add_argument("--out", default=os.path.join(ROOT, "dist"))
    ap.add_argument("--work", help="scratch folder (default: <out>/work-<platform>)")
    ap.add_argument("--ffmpeg-cache", default=os.path.expanduser("~/.cache/ff7-3ds-builder"))
    a = ap.parse_args(argv)
    plat = a.platform or host_platform()
    if plat != host_platform():
        raise SystemExit(f"PyInstaller builds for the system it runs on ({host_platform()}), not {plat}")
    version = a.version[1:] if a.version.startswith("v") else a.version
    out = os.path.abspath(a.out)
    work = os.path.abspath(a.work or os.path.join(out, f"work-{plat}"))
    pins = json.load(open(os.path.join(HERE, "ffmpeg-pins.json")))
    pin = pins["platforms"][plat]

    shutil.rmtree(work, ignore_errors=True)
    ffdir = os.path.join(work, "ffmpeg")
    unpack(pin, fetch(pin, a.ffmpeg_cache), ffdir)

    env = dict(os.environ, FF7_FFMPEG_DIR=ffdir)
    cmd = [sys.executable, "-m", "PyInstaller", "--noconfirm", "--clean",
           "--distpath", os.path.join(work, "dist"), "--workpath", os.path.join(work, "build"),
           os.path.join(HERE, "ff7-3ds-builder.spec")]
    print(" ".join(cmd), flush=True)
    if subprocess.run(cmd, env=env, cwd=work).returncode != 0:
        raise SystemExit("PyInstaller failed (is it installed? pip install pyinstaller)")
    exe = "ff7-3ds-builder" + pin["exe"]
    binary = os.path.join(work, "dist", exe)
    if not os.path.isfile(binary):
        raise SystemExit(f"PyInstaller did not produce {binary}")

    os.makedirs(out, exist_ok=True)
    zpath = os.path.join(out, f"ff7-3ds-builder-{version}-{plat}.zip")
    write_zip(zpath, f"ff7-3ds-builder-{version}-{plat}", [
        (exe, binary, 0o755),
        ("README.md", os.path.join(HERE, "README.md"), 0o644),
        ("LICENSE", os.path.join(ROOT, "LICENSE"), 0o644),
        ("FFMPEG-LICENSE.txt", os.path.join(ffdir, "LICENSE.txt"), 0o644),
        ("THIRD_PARTY_NOTICES.md", os.path.join(ROOT, "THIRD_PARTY_NOTICES.md"), 0o644),
    ])
    print(f"wrote {zpath} ({os.path.getsize(zpath) / 1e6:.0f} MB; the program alone is "
          f"{os.path.getsize(binary) / 1e6:.0f} MB)")
    return 0


if __name__ == "__main__":
    sys.exit(main())
