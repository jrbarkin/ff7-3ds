#!/usr/bin/env python3
"""Launch and stop an ISOLATED Steam Edition FF7 instance: private Xvfb, private Wine prefix copy.

    tools/pc_instance.py start OUTDIR [--size 640x480] [--keep]   # prints the display and the pid
    tools/pc_instance.py stop  NAME

The instance runs next to the owner's game without touching it:
  * a private Xvfb (no window manager, no GLX needed: DXVK presents through Vulkan/NVIDIA), 800x600
    so the 640x480 window (placed 22 px down by Wine) fits; the window is captured, not the screen;
  * a reflinked copy of the owner's Proton prefix (compatdata/3837340, ~600 MB, 0.3 s, never
    modified), so saves, settings and the Wine server are private; the copy is deleted on stop;
  * the same Proton Experimental / Steam Linux Runtime 4 command as docs/ff7-steam-setup.md, with
    DISPLAY set to the Xvfb and WAYLAND_DISPLAY removed, started under a unique marker
    environment variable FF7PC_INSTANCE so stop() can find every process that belongs to it
    (the pressure-vessel container re-parents them, so process groups do not work);
  * the Steam install is only read. The Steam CLIENT must be running (the game uses Steamworks);
    it accepts a second FFVII.exe next to the owner's.
Library use:
    with PcInstance("out/pc") as inst:      # inst.display, inst.pid, inst.window
        ...
Python 3 stdlib plus the sibling tools.
"""
import argparse
import os
import select
import shutil
import signal
import subprocess
import sys
import time
from pathlib import Path

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from azahar_run import find_validation  # noqa: E402
import pc_state  # noqa: E402
from pc_window import Display  # noqa: E402

STEAM = Path(os.environ.get("STEAM_ROOT", Path.home() / ".local/share/Steam"))
GAME_DIR = STEAM / "steamapps/common/FINAL FANTASY VII Steam Edition"
TEMPLATE = STEAM / "steamapps/compatdata/3837340"
APP_ID = "3837340"
BASE = Path(os.environ.get("PC_INSTANCE_DIR", Path.home() / ".local/share/ff7-3ds/pc-instance"))
CONFIG_REL = "pfx/drive_c/users/steamuser/AppData/Local/FINAL FANTASY VII Steam Edition/config.txt"


def find_xvfb():
    cand = Path(find_validation()) / "xvfb/usr/bin/Xvfb"
    if cand.exists():
        return str(cand)
    found = shutil.which("Xvfb")
    if not found:
        raise RuntimeError("no Xvfb (set AZAHAR_VALIDATION or install Xvfb)")
    return found


def steam_running():
    return subprocess.run(["pgrep", "-f", "steamrt64/steam -srt-logger-opened|ubuntu12_32/steam "],
                          capture_output=True).returncode == 0


def kill_marked(marker, sig=signal.SIGTERM):
    """Signal every process whose environment carries FF7PC_INSTANCE=<marker>; returns the count."""
    needle = b"FF7PC_INSTANCE=" + marker.encode() + b"\0"
    n = 0
    for d in Path("/proc").iterdir():
        if not d.name.isdigit() or int(d.name) == os.getpid():
            continue
        try:
            if needle in (d / "environ").read_bytes() + b"\0":
                os.kill(int(d.name), sig)
                n += 1
        except OSError:
            continue
    return n


class PcInstance:
    def __init__(self, outdir, size=(640, 480), name=None, keep=False, boot_timeout=90, screen=(800, 600)):
        self.out = Path(outdir)
        self.size = size
        # Wine places the window 22 px down (a caption it never gets without a window manager); a
        # screen of exactly the client size would clip it and XGetImage then fails.
        self.screen = screen
        self.name = name or "pc-%d-%d" % (os.getpid(), int(time.time()))
        self.keep = keep
        self.boot_timeout = boot_timeout
        self.run_dir = BASE / self.name
        self.compat = self.run_dir / "compat"
        self.display = None
        self.xvfb = None
        self.pid = None
        self.window = None

    def __enter__(self):
        self.start()
        return self

    def __exit__(self, *exc):
        self.stop()

    # --- start ---------------------------------------------------------------------------
    def start(self):
        if not steam_running():
            raise RuntimeError("the Steam client is not running; the game needs it (Steamworks)")
        self.out.mkdir(parents=True, exist_ok=True)
        self.run_dir.mkdir(parents=True, exist_ok=True)
        (self.run_dir / "tmp").mkdir(exist_ok=True)
        subprocess.run(["cp", "-a", "--reflink=auto", str(TEMPLATE), str(self.compat)], check=True)
        (self.compat / "pfx.lock").unlink(missing_ok=True)
        cfg = self.compat / CONFIG_REL
        text = cfg.read_text() if cfg.exists() else ""
        keep = [l for l in text.split("\n") if l.split() and l.split()[0] not in ("width", "height", "screenmode")]
        cfg.parent.mkdir(parents=True, exist_ok=True)
        cfg.write_text("\n".join(keep + ["width\t\t\t%d" % self.size[0], "height\t\t\t%d" % self.size[1],
                                          "screenmode\t\t2", ""]))
        self._start_xvfb()
        self._launch()
        self._wait_window()
        return self

    def _start_xvfb(self):
        for _ in range(5):
            rd, wr = os.pipe()
            self.xvfb = subprocess.Popen(
                [find_xvfb(), "-displayfd", str(wr), "-screen", "0", "%dx%dx24" % self.screen, "-nolisten", "tcp"],
                pass_fds=(wr,), stdout=open(self.out / "xvfb.log", "w"), stderr=subprocess.STDOUT,
                start_new_session=True, env=dict(os.environ, TMPDIR=str(self.run_dir / "tmp"),
                                                 FF7PC_INSTANCE=self.name))
            os.close(wr)
            ready, _, _ = select.select([rd], [], [], 15)
            data = os.read(rd, 16).decode().strip() if ready else ""
            os.close(rd)
            if data:
                self.display = ":" + data
                return
            self.xvfb.kill()
            self.xvfb.wait()
            time.sleep(2)
        raise RuntimeError("private Xvfb did not start (see xvfb.log)")

    def _launch(self):
        env = {k: v for k, v in os.environ.items()
               if k not in ("DRI_PRIME", "VK_LOADER_DRIVERS_SELECT", "WAYLAND_DISPLAY")}
        env.update(DISPLAY=self.display, FF7PC_INSTANCE=self.name,
                   STEAM_COMPAT_DATA_PATH=str(self.compat), STEAM_COMPAT_CLIENT_INSTALL_PATH=str(STEAM),
                   STEAM_COMPAT_INSTALL_PATH=str(GAME_DIR), STEAM_COMPAT_APP_ID=APP_ID, SteamAppId=APP_ID,
                   SteamGameId=APP_ID, TMPDIR=str(self.run_dir / "tmp"),
                   DXVK_LOG_LEVEL="info", DXVK_LOG_PATH=str(self.out))
        cmd = [str(STEAM / "steamapps/common/SteamLinuxRuntime_4/_v2-entry-point"), "--verb=waitforexitandrun", "--",
               str(STEAM / "steamapps/common/Proton - Experimental/proton"), "waitforexitandrun",
               str(GAME_DIR / "FFVII.exe")]
        self.proc = subprocess.Popen(cmd, cwd=GAME_DIR, env=env, start_new_session=True,
                                     stdin=subprocess.DEVNULL, stdout=open(self.out / "proton.log", "w"),
                                     stderr=subprocess.STDOUT)

    def _wait_window(self):
        end = time.monotonic() + self.boot_timeout
        with Display(self.display) as d:
            while time.monotonic() < end:
                if self.proc.poll() is not None:
                    raise RuntimeError("Proton exited early (see proton.log)")
                if not self.pid:
                    pids = pc_state.pick_pids_by_display(self.display)
                    self.pid = pids[0] if pids else None
                win = d.find_game()
                if win and win["viewable"] and self.pid:
                    self.window = win
                    return
                time.sleep(0.5)
        raise RuntimeError("no game window within %ds (see proton.log, FFVII_d3d11.log)" % self.boot_timeout)

    # --- stop ----------------------------------------------------------------------------
    def stop(self):
        kill_marked(self.name, signal.SIGTERM)
        time.sleep(2)
        kill_marked(self.name, signal.SIGKILL)  # includes the Xvfb
        if self.xvfb:
            try:
                self.xvfb.wait(5)
            except subprocess.TimeoutExpired:
                self.xvfb.kill()
        if not self.keep:
            shutil.rmtree(self.run_dir, ignore_errors=True)


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = ap.add_subparsers(dest="cmd", required=True)
    s = sub.add_parser("start")
    s.add_argument("outdir")
    s.add_argument("--size", default="640x480")
    s.add_argument("--name")
    s.add_argument("--keep", action="store_true")
    t = sub.add_parser("stop")
    t.add_argument("name")
    a = ap.parse_args(argv)
    if a.cmd == "stop":
        print("signalled %d processes" % kill_marked(a.name))
        time.sleep(2)
        kill_marked(a.name, signal.SIGKILL)
        shutil.rmtree(BASE / a.name, ignore_errors=True)
        return 0
    inst = PcInstance(a.outdir, tuple(int(v) for v in a.size.split("x")), a.name, keep=True)
    inst.start()
    print("name %s  display %s  pid %s  window 0x%x %dx%d" % (inst.name, inst.display, inst.pid,
                                                              inst.window["id"], inst.window["w"], inst.window["h"]))
    print("stop with: tools/pc_instance.py stop %s" % inst.name)
    return 0


if __name__ == "__main__":
    sys.exit(main())
