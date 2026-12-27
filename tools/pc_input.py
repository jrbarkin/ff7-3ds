#!/usr/bin/env python3
"""Send keyboard input to the Steam Edition FF7 window with XTest (shared button names with the 3DS).

    tools/pc_input.py --display :2 press A            # hold A (Circle/confirm) for 0.25 s
    tools/pc_input.py --display :2 press UP A --seconds 0.3
    tools/pc_input.py --display :0 --live press START # the owner's desktop window (focused first)

Scenario button names are the 3DS ones (tools/azahar_run.py BUTTON_KEYS): A B X Y L R ZL ZR START
SELECT UP DOWN LEFT RIGHT. They map to the keys the Steam Edition binds to the same PSX buttons.
MEASURED, not assumed: with the game on the title menu every X keycode 10..127 was pressed in turn
and the game's held-button mask (g_InputHeldMask, 0x009a85d4) read through tools/pc_state.py:
space = 0x20 Circle (A, confirm), c / Shift = 0x40 Cross (B), z = 0x80 Square (Y), x / Tab = 0x10
Triangle (X), q / Ctrl_L = 0x04 L1, e / Ctrl_R = 0x08 R1, g = 0x01 L2, t = 0x02 R2, m = 0x100
Select, p = 0x800 Start, w a s d and the cursor keys = up/left/down/right (0x1000, 0x8000, 0x4000,
0x2000). The keypad row the decomp's default bindings use does NOT register on this build. Return
also confirms. DANGER: Escape (and F-keys) open the Steam wrapper's own overlay ("System Menu",
Boosts, Game Options) which swallows all game input until Escape is pressed again, so B is not Escape.

Two targets:
  * isolated instance (tools/pc_instance.py): a private Xvfb with no window manager. XTest goes to
    the window under the pointer, which is parked over the window. Nothing else can receive it.
  * the owner's live window (--live): XTest is injected into the desktop's X server, so the game
    window must hold the focus. `Pc.focus()` asks the window manager to activate it (the same
    request a taskbar click sends) and every key event is preceded by a check that the active window
    is the game window; if it is not, nothing is sent and an error is raised.
Python 3 stdlib plus the sibling tools.
"""
import argparse
import ctypes as C
import os
import re
import subprocess
import sys
import time

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from azahar_run import XInput  # noqa: E402  (XTest through ctypes)
from pc_window import Display  # noqa: E402

PC_KEYS = {
    "A": "space", "B": "c", "X": "x", "Y": "z",
    "L": "q", "R": "e", "ZL": "g", "ZR": "t",
    "START": "p", "SELECT": "m",
    "UP": "Up", "DOWN": "Down", "LEFT": "Left", "RIGHT": "Right",
    # raw alternatives the game also accepts (Return confirms too)
    "CONFIRM": "Return",
}


class _Data(C.Union):
    _fields_ = [("l", C.c_long * 5)]


class _ClientMessage(C.Structure):
    _fields_ = [("type", C.c_int), ("serial", C.c_ulong), ("send_event", C.c_int), ("display", C.c_void_p),
                ("window", C.c_ulong), ("message_type", C.c_ulong), ("format", C.c_int), ("data", _Data)]


class _Event(C.Union):
    _fields_ = [("client", _ClientMessage), ("pad", C.c_long * 24)]


class Pc:
    """Keyboard input to one game window on one X display."""

    def __init__(self, display, window=None, live=False):
        self.name = display
        self.live = live
        self.view = Display(display)
        self.win = self.view.find_game(window)
        if not self.win:
            raise RuntimeError("no FF7 window on display %s" % display)
        self.xi = XInput(display)
        self.held = []

    def close(self):
        if self.held:
            self.xi.keys_up(self.held)
        self.xi.close()
        self.view.__exit__(None, None, None)

    def __enter__(self):
        return self

    def __exit__(self, *exc):
        self.close()

    @staticmethod
    def names(buttons):
        if isinstance(buttons, str):
            buttons = [buttons]
        return [PC_KEYS.get(b.upper(), b) for b in buttons]

    def active_window(self):
        out = subprocess.run(["xprop", "-display", self.name, "-root", "_NET_ACTIVE_WINDOW"],
                             capture_output=True, text=True, timeout=5).stdout
        m = re.search(r"0x[0-9a-fA-F]+\s*$", out)
        return int(m[0], 16) if m else None

    def focus(self):
        """Live desktop: ask the window manager to activate the game window (a no-op for Xvfb)."""
        v = self.view
        ev = _Event()
        ev.client = _ClientMessage(33, 0, 1, v.dpy, self.win["id"], v.atom("_NET_ACTIVE_WINDOW"), 32,
                                   _Data((C.c_long * 5)(2, 0, 0, 0, 0)))
        v.x.XSendEvent.argtypes = [C.c_void_p, C.c_ulong, C.c_int, C.c_long, C.POINTER(_Event)]
        v.x.XSendEvent(v.dpy, v.root, 0, (1 << 19) | (1 << 20), C.byref(ev))
        v.x.XFlush.argtypes = [C.c_void_p]
        v.x.XFlush(v.dpy)
        time.sleep(0.4)

    def _guard(self):
        if self.live and self.active_window() != self.win["id"]:
            raise RuntimeError("the FF7 window is not the active window; refusing to send keys "
                               "(call focus() first)")
        if not self.live:
            # park the pointer over the window: with no window manager, keys follow the pointer
            g = self.view.geometry(self.win["id"])
            self.xi.move(g[0] + g[2] // 2, g[1] + g[3] // 2)

    def press(self, buttons, seconds=0.25):
        """Hold button(s) for `seconds`, then release."""
        names = self.names(buttons)
        self._guard()
        self.xi.keys_down(names)
        self.held = names
        time.sleep(seconds)
        self.xi.keys_up(names)
        self.held = []

    def down(self, buttons):
        names = self.names(buttons)
        self._guard()
        self.xi.keys_down(names)
        self.held = list(names)

    def up(self):
        self.xi.keys_up(self.held)
        self.held = []


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--display", default=os.environ.get("DISPLAY", ":0"))
    ap.add_argument("--window", type=lambda s: int(s, 0))
    ap.add_argument("--live", action="store_true", help="the owner's desktop: focus the window, check it before each key")
    ap.add_argument("cmd", choices=["press", "focus"])
    ap.add_argument("buttons", nargs="*")
    ap.add_argument("--seconds", type=float, default=0.25)
    a = ap.parse_args(argv)
    with Pc(a.display, a.window, a.live) as pc:
        if a.live or a.cmd == "focus":
            pc.focus()
        if a.cmd == "press":
            pc.press(a.buttons, a.seconds)
    return 0


if __name__ == "__main__":
    sys.exit(main())
