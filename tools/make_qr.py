#!/usr/bin/env python3
"""Write a QR code PNG for an FBI "Remote Install" (URL install of the .cia).

    python3 tools/make_qr.py latest docs/media/qr-latest-cia.png
    python3 tools/make_qr.py VERSION qr-<version>-cia.png        (for example 0.1.0-alpha.1 or v0.1.0-alpha.1)
    python3 tools/make_qr.py --url https://example.org/x.cia out.png

`latest` encodes https://github.com/jrbarkin/ff7-3ds/releases/latest/download/ff7-3ds.cia (GitHub redirects it
to the newest release's file); a version encodes that tag's own download URL. In FBI: Remote Install, Scan QR
Code, then point the 3DS camera at the picture. The QR installs the program only; the game data comes from
the builder. Needs segno (BSD; `pip install segno`, not vendored). The PNG is deterministic: error level M,
4 pixels per module, a 4 module quiet zone, black on white, and well under 300 KB.
"""
import argparse
import os
import sys

REPO_URL = "https://github.com/jrbarkin/ff7-3ds"
ASSET = "ff7-3ds.cia"


def cia_url(version):
    if version == "latest":
        return f"{REPO_URL}/releases/latest/download/{ASSET}"
    tag = version if version.startswith("v") else "v" + version
    return f"{REPO_URL}/releases/download/{tag}/{ASSET}"


def write_png(url, out, scale=8):
    try:
        import segno
    except ImportError:
        raise SystemExit("make_qr: segno is missing (pip install segno)")
    qr = segno.make(url, error="m", micro=False, boost_error=False)
    qr.save(out, kind="png", scale=scale, border=4, dark="#000000", light="#ffffff")
    return qr.version


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__.split("\n\n")[0],
                                 formatter_class=argparse.RawDescriptionHelpFormatter, epilog=__doc__)
    ap.add_argument("args", nargs="+", metavar="[VERSION|latest] OUT", help="what to encode, then the PNG to write")
    ap.add_argument("--url", help="encode this URL instead (then only OUT is given)")
    a = ap.parse_args(argv)
    if len(a.args) != (1 if a.url else 2):
        ap.error("give 'latest' or a version and the PNG to write, or --url URL and the PNG")
    out = a.args[-1]
    url = a.url or cia_url(a.args[0])
    write_png(url, out)
    print(f"{out}: {os.path.getsize(out)} bytes, encodes {url}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
