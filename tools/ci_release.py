#!/usr/bin/env python3
"""Release helpers used by .github/workflows/release.yml (and runnable locally, see docs/releasing.md).

    tools/ci_release.py notes VERSION [--changelog CHANGELOG.md]
        print the CHANGELOG.md section for VERSION (for example 0.1.0-alpha.1 or v0.1.0-alpha.1), one line per
        paragraph and list item
    tools/ci_release.py title VERSION [--changelog CHANGELOG.md]
        print the release title: the tag, plus the text after the date in the section heading
        ("## [0.1.0-alpha.1] - 2026-12-06 - First public preview" gives "v0.1.0-alpha.1 First public preview")
    tools/ci_release.py builder-zip VERSION OUT.zip
        write the builder zip: ff7-3ds-builder-VERSION/{README.md, prepare_sd.py, movie_convert.py, LICENSE},
        byte-reproducible (sorted entries, fixed timestamps and modes)
    tools/ci_release.py sums OUTFILE FILE...
        write a SHA256SUMS file (sha256sum format, names relative to the files' own folder)

The builder zip holds no game data and no program: it turns the user's own Steam Edition into the SD card
data folder. Standard library only.
"""
import argparse
import hashlib
import os
import re
import sys
import zipfile

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
FIXED_TIME = (2020, 1, 1, 0, 0, 0)
BUILDER_FILES = [  # (name in the zip, path in the repository, mode)
    ("README.md", "docs/builder-readme.md", 0o644),
    ("prepare_sd.py", "tools/prepare_sd.py", 0o755),
    ("movie_convert.py", "tools/movie_convert.py", 0o755),
    ("LICENSE", "LICENSE", 0o644),
]


def norm_version(v):
    return v[1:] if v.startswith("v") else v


def changelog_section(text, version):
    """The body of the `## [version]` section (without its heading), or None."""
    version = norm_version(version)
    lines = text.splitlines()
    start = None
    for i, line in enumerate(lines):
        m = re.match(r"##\s+\[([^\]]+)\]", line)
        if m and m.group(1) == version:
            start = i + 1
            break
    if start is None:
        return None
    end = len(lines)
    for j in range(start, len(lines)):
        if re.match(r"##\s+\[", lines[j]) or re.match(r"\[[^\]]+\]:\s", lines[j]):
            end = j
            break
    return "\n".join(lines[start:end]).strip() + "\n"


def unwrap(text):
    """One line per paragraph and list item: GitHub shows every newline of a release body as a line break."""
    out, fence, joinable = [], False, False
    for line in text.splitlines():
        s = line.strip()
        if s.startswith("```"):
            fence = not fence
            out.append(line)
            joinable = False
        elif fence or not s:
            out.append(line)
            joinable = False
        elif joinable and not re.match(r"([-*+]|\d+[.)]|#{1,6}|>)\s|\|", s):
            out[-1] += " " + s
        else:
            out.append(line)
            joinable = not s.startswith(("#", "|"))
    return "\n".join(out) + "\n"


def changelog_title(text, version):
    version = norm_version(version)
    for line in text.splitlines():
        m = re.match(r"##\s+\[([^\]]+)\]\s*-\s*\S+\s*(?:-\s*(.+))?$", line)
        if m and m.group(1) == version:
            return f"v{version}" + (f" {m.group(2).strip()}" if m.group(2) else "")
    return None


def builder_zip(version, out, root=ROOT):
    version = norm_version(version)
    top = f"ff7-3ds-builder-{version}"
    with zipfile.ZipFile(out, "w", zipfile.ZIP_DEFLATED, compresslevel=9) as z:
        for name, rel, mode in sorted(BUILDER_FILES):
            with open(os.path.join(root, rel), "rb") as f:
                data = f.read()
            zi = zipfile.ZipInfo(f"{top}/{name}", FIXED_TIME)
            zi.compress_type = zipfile.ZIP_DEFLATED
            zi.external_attr = (0o100000 | mode) << 16
            zi.create_system = 3
            z.writestr(zi, data)
    return top


def write_sums(out, files):
    lines = []
    for p in files:
        h = hashlib.sha256()
        with open(p, "rb") as f:
            for chunk in iter(lambda: f.read(1 << 20), b""):
                h.update(chunk)
        lines.append(f"{h.hexdigest()}  {os.path.basename(p)}")
    with open(out, "w", encoding="utf-8", newline="\n") as f:
        f.write("\n".join(lines) + "\n")


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = ap.add_subparsers(dest="cmd", required=True)
    n = sub.add_parser("notes")
    n.add_argument("version")
    n.add_argument("--changelog", default=os.path.join(ROOT, "CHANGELOG.md"))
    ti = sub.add_parser("title")
    ti.add_argument("version")
    ti.add_argument("--changelog", default=os.path.join(ROOT, "CHANGELOG.md"))
    b = sub.add_parser("builder-zip")
    b.add_argument("version")
    b.add_argument("out")
    s = sub.add_parser("sums")
    s.add_argument("out")
    s.add_argument("files", nargs="+")
    a = ap.parse_args(argv)
    if a.cmd == "notes":
        with open(a.changelog, encoding="utf-8") as f:
            body = changelog_section(f.read(), a.version)
        if body is None:
            print(f"ci_release: no [{norm_version(a.version)}] section in {a.changelog}", file=sys.stderr)
            return 1
        sys.stdout.write(unwrap(body))
    elif a.cmd == "title":
        with open(a.changelog, encoding="utf-8") as f:
            title = changelog_title(f.read(), a.version)
        if title is None:
            print(f"ci_release: no [{norm_version(a.version)}] heading in {a.changelog}", file=sys.stderr)
            return 1
        print(title)
    elif a.cmd == "builder-zip":
        builder_zip(a.version, a.out)
    else:
        write_sums(a.out, a.files)
    return 0


if __name__ == "__main__":
    sys.exit(main())
