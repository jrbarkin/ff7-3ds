#!/usr/bin/env python3
"""Scan the tracked tree for material that must not be published.

Looks for: absolute home paths, the owner's username and machine names, email addresses,
secrets and tokens, Steam account data, retail game data file types and binaries. The only binary files
allowed are docs/media/*.png and *.gif pictures under 300 KB (the README's emulator captures and art).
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
        git("add", "-A")
        found = "\n".join(scan_tree(d))
        want = ["home path", "email address", "secret or token", "machine name",
                "retail or proprietary", "large binary", "small.o: binary file",
                "huge.png: picture over", "huge.gif: picture over", "stray.png: only docs/media", "stray.gif: only docs/media"]
        missing = [k for k in want if k not in found]
        if missing:
            print("self-test FAILED, missing:", missing)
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
