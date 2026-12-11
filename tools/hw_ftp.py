#!/usr/bin/env python3
"""Moves files between this machine and a 3DS running ftpd, for hardware test sessions.

    FF7_3DS_FTP=<console ip>:<port> hw_ftp.py pull <label>     # log, newest perf session, new crash dumps
    FF7_3DS_FTP=<console ip>:<port> hw_ftp.py push <file> [--as NAME] [--remove NAME ...]
    FF7_3DS_FTP=<console ip>:<port> hw_ftp.py ls

pull writes to <out>/<YYYY-MM-DD>-<label>/ (out defaults to ~/.local/share/ff7-3ds/hw-runs): ff7.log, the newest
perf session CSV (--sessions N for more), and every crash dump in /luma/dumps/arm11 that an earlier pull hasn't
taken (Luma keeps old dumps and numbers new ones upward; <out>/.dumps-seen remembers name and size). Each new dump
is decoded with luma_dump.py, with --elf when given. push stores a file in /3ds/ff7-3ds/ and checks its size;
--remove deletes older files there (old test CIAs) afterwards.
"""
import argparse
import datetime
import ftplib
import os
import subprocess
import sys

GAME_DIR = "/3ds/ff7-3ds"
DUMP_DIR = "/luma/dumps/arm11"


def connect():
    spec = os.environ.get("FF7_3DS_FTP", "")
    if not spec:
        sys.exit("hw_ftp: set FF7_3DS_FTP=<console ip>:<port> (the address ftpd shows on the 3DS)")
    host, _, port = spec.partition(":")
    f = ftplib.FTP()
    f.connect(host, int(port or 5000), timeout=15)
    try:
        f.login()
    except ftplib.error_perm:
        pass  # ftpd without a password
    return f


def names(f, path):
    try:
        return sorted(n.rsplit("/", 1)[-1] for n in f.nlst(path))
    except ftplib.error_perm:
        return []


def pull(a):
    f = connect()
    out = os.path.join(os.path.expanduser(a.out), "%s-%s" % (datetime.date.today().isoformat(), a.label))
    os.makedirs(os.path.join(out, "perf"), exist_ok=True)
    with open(os.path.join(out, "ff7.log"), "wb") as fh:
        f.retrbinary("RETR %s/ff7.log" % GAME_DIR, fh.write)
    print("ff7.log")
    for n in [n for n in names(f, GAME_DIR + "/perf") if n.endswith(".csv")][-a.sessions:]:
        with open(os.path.join(out, "perf", n), "wb") as fh:
            f.retrbinary("RETR %s/perf/%s" % (GAME_DIR, n), fh.write)
        print("perf/" + n)
    seen_path = os.path.join(os.path.expanduser(a.out), ".dumps-seen")
    seen = set(open(seen_path).read().split()) if os.path.exists(seen_path) else set()
    new = []
    for n in names(f, DUMP_DIR):
        key = "%s:%s" % (n, f.size("%s/%s" % (DUMP_DIR, n)))
        if key in seen:
            continue
        with open(os.path.join(out, n), "wb") as fh:
            f.retrbinary("RETR %s/%s" % (DUMP_DIR, n), fh.write)
        seen.add(key)
        new.append(n)
    f.quit()
    with open(seen_path, "w") as fh:
        fh.write("\n".join(sorted(seen)) + "\n")
    print("new crash dumps: %s" % (", ".join(new) or "none"))
    for n in new:
        print("== " + n)
        cmd = [sys.executable, os.path.join(os.path.dirname(os.path.abspath(__file__)), "luma_dump.py"), os.path.join(out, n)]
        subprocess.run(cmd + (["--elf", a.elf] if a.elf else []))
    print("pulled to " + out)


def push(a):
    f = connect()
    name = a.as_name or os.path.basename(a.file)
    with open(a.file, "rb") as fh:
        f.storbinary("STOR %s/%s" % (GAME_DIR, name), fh, 65536)
    ok = f.size("%s/%s" % (GAME_DIR, name)) == os.path.getsize(a.file)
    print("%s: %s" % (name, "stored, size matches" if ok else "SIZE MISMATCH"))
    for old in a.remove or []:
        try:
            f.delete("%s/%s" % (GAME_DIR, old))
            print("removed " + old)
        except ftplib.error_perm:
            pass
    f.quit()
    return 0 if ok else 1


def ls(_a):
    f = connect()
    for path in (GAME_DIR, GAME_DIR + "/perf", DUMP_DIR):
        print("%s: %s" % (path, " ".join(names(f, path)[-12:]) or "(empty)"))
    f.quit()


def main(argv):
    ap = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    sub = ap.add_subparsers(dest="cmd", required=True)
    p = sub.add_parser("pull")
    p.add_argument("label")
    p.add_argument("--out", default="~/.local/share/ff7-3ds/hw-runs")
    p.add_argument("--sessions", type=int, default=1)
    p.add_argument("--elf", help="the ELF of the build on the console, to symbolize our own crashes")
    p = sub.add_parser("push")
    p.add_argument("file")
    p.add_argument("--as", dest="as_name")
    p.add_argument("--remove", nargs="*")
    sub.add_parser("ls")
    a = ap.parse_args(argv[1:])
    return {"pull": pull, "push": push, "ls": ls}[a.cmd](a) or 0


if __name__ == "__main__":
    sys.exit(main(sys.argv))
