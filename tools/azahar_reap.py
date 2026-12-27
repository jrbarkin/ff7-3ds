#!/usr/bin/env python3
"""List and clean stale emulator state left by killed harness runs.

  tools/azahar_reap.py [--max-age HOURS=2] [--root DIR] [--yes]      dry run unless --yes
  tools/azahar_reap.py --watch PID --profile DIR                    (internal) janitor, see below

Targets, under ~/.local/share/ff7-3ds (or $AZAHAR_RUN_TMP / $AZAHAR_RUNS) run-tmp/ and run-profiles/:
  * Azahar / Xvfb processes whose HOME, XDG_*, or TMPDIR points into one of those folders and that
    are older than --max-age;
  * per-run profile folders there (ff7-azahar.*) older than --max-age.
Anything under live-* (the owner's own visible session) is never touched, nor are azahar-profile
or sd-data (they are not under the two scanned folders).

--watch PID --profile DIR is the detached janitor azahar_run.py starts: it waits until PID is gone
(however it died), kills every process using DIR and removes DIR. Stdlib only.
"""
import argparse
import os
import shutil
import signal
import sys
import time
from pathlib import Path

DEFAULT_ROOT = Path.home() / ".local/share/ff7-3ds"
SUBDIRS = ("run-tmp", "run-profiles")
NAMES = ("azahar", "apprun", "xvfb", "lime3ds", "citra")
ENV_KEYS = (b"HOME=", b"XDG_CONFIG_HOME=", b"XDG_DATA_HOME=", b"TMPDIR=")


def scan_bases(roots=None):
    if roots:
        return [Path(r) for r in roots]
    bases = [DEFAULT_ROOT / d for d in SUBDIRS]
    for var in ("AZAHAR_RUN_TMP", "AZAHAR_RUNS"):
        if os.environ.get(var):
            bases.append(Path(os.environ[var]))
    return bases


def _boot_time_ticks():
    for line in open("/proc/stat"):
        if line.startswith("btime"):
            return int(line.split()[1])
    return 0


def proc_age(pid):
    """Seconds since the process started."""
    with open("/proc/%d/stat" % pid) as f:
        fields = f.read().rsplit(")", 1)[1].split()
    start = int(fields[19]) / os.sysconf("SC_CLK_TCK")
    return time.time() - (_boot_time_ticks() + start)


def profile_of(pid, bases):
    """The (non-live) profile folder a process's environment points into, else None."""
    try:
        env = open("/proc/%d/environ" % pid, "rb").read().split(b"\0")
    except OSError:
        return None
    for item in env:
        if item.startswith(ENV_KEYS):
            path = os.path.realpath(item.split(b"=", 1)[1].decode(errors="replace"))
            for base in bases:
                b = os.path.realpath(base)
                if path.startswith(b + os.sep):
                    top = path[len(b) + 1:].split(os.sep)[0]
                    return Path(b) / top
    return None


def is_live(profile):
    return profile.name.startswith("live-")


def find_procs(bases, max_age):
    found = []
    me = os.getpid()
    for d in os.listdir("/proc"):
        if not d.isdigit() or int(d) == me:
            continue
        pid = int(d)
        try:
            comm = open("/proc/%d/comm" % pid).read().strip().lower()
            cmd = open("/proc/%d/cmdline" % pid, "rb").read().replace(b"\0", b" ").decode(errors="replace").lower()
            if not any(n in comm or n in cmd.split(" ")[0] for n in NAMES):
                continue
            prof = profile_of(pid, bases)
            if prof is None or is_live(prof):
                continue
            age = proc_age(pid)
        except (OSError, IndexError, ValueError):
            continue
        if age >= max_age:
            found.append((pid, age, comm, prof))
    return sorted(found, key=lambda t: -t[1])


def find_dirs(bases, max_age):
    out = []
    now = time.time()
    for base in bases:
        if not base.is_dir():
            continue
        for p in sorted(base.iterdir()):
            if (not p.name.startswith("ff7-azahar.") or not p.is_dir() or p.is_symlink()
                    or is_live(p)):
                continue
            age = now - p.stat().st_mtime
            if age >= max_age:
                out.append((p, age))
    return out


def kill_pid(pid):
    for sig in (signal.SIGTERM, signal.SIGKILL):
        try:
            os.killpg(os.getpgid(pid), sig) if os.getpgid(pid) == pid else os.kill(pid, sig)
        except (ProcessLookupError, PermissionError):
            return
        time.sleep(0.5 if sig == signal.SIGTERM else 0)


def reap_stale(max_age, bases=None, act=True, log=None):
    """Kill stale processes first, then remove stale folders. Returns (procs, dirs) acted on."""
    bases = scan_bases(bases)
    procs = find_procs(bases, max_age)
    dirs = find_dirs(bases, max_age)
    if act:
        for pid, *_ in procs:
            kill_pid(pid)
        for p, _ in dirs:
            shutil.rmtree(p, ignore_errors=True)
    if log and (procs or dirs):
        print("azahar_reap: %s %d process(es), %d folder(s) older than %.1f h"
              % ("reaped" if act else "found", len(procs), len(dirs), max_age / 3600), file=log)
    return procs, dirs


def watch(pid, profile):
    """Janitor: outlive PID, then clean up after it."""
    profile = Path(profile)
    while True:
        try:
            os.kill(pid, 0)
            with open("/proc/%d/stat" % pid) as f:
                if f.read().rsplit(")", 1)[1].split()[0] == "Z":
                    break
        except (ProcessLookupError, OSError):
            break
        if not profile.exists():
            return  # normal stop() already removed it
        time.sleep(0.5)
    if not profile.exists():
        return
    for _ in range(3):
        for p, _age, _c, prof in find_procs([profile.parent], 0):
            if prof == profile:
                kill_pid(p)
        time.sleep(0.5)
    shutil.rmtree(profile, ignore_errors=True)


def fmt(sec):
    return "%.1f h" % (sec / 3600)


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--max-age", type=float, default=2.0, help="hours (default 2)")
    ap.add_argument("--root", action="append", help="folder to scan instead of run-tmp/run-profiles (repeatable)")
    ap.add_argument("--yes", action="store_true", help="act; default is a dry run")
    ap.add_argument("--dry-run", action="store_true", help="list only (the default)")
    ap.add_argument("--watch", type=int, help=argparse.SUPPRESS)
    ap.add_argument("--profile", help=argparse.SUPPRESS)
    a = ap.parse_args(argv)
    if a.watch:
        os.setsid() if os.getpid() != os.getpgrp() else None
        watch(a.watch, a.profile)
        return 0
    act = a.yes and not a.dry_run
    procs, dirs = reap_stale(a.max_age * 3600, a.root, act=act)
    for pid, age, comm, prof in procs:
        print("%s process %d %-10s age %-8s profile %s" % ("KILLED" if act else "would kill", pid, comm, fmt(age), prof))
    for p, age in dirs:
        print("%s folder %s age %s" % ("REMOVED" if act else "would remove", p, fmt(age)))
    print("%d process(es), %d folder(s)%s" % (len(procs), len(dirs), "" if act else " (dry run; --yes to act)"))
    return 0


if __name__ == "__main__":
    sys.exit(main())
