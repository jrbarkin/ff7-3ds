#!/usr/bin/env python3
"""Find and capture the Steam Edition FF7 window on an X11 display (ctypes, libX11 only).

    tools/pc_window.py list    [--display :0]
    tools/pc_window.py capture [--display :0] [--window 0x5a00005] OUT.png        # whole window
    tools/pc_window.py client  [--display :0] [--window 0x5a00005] OUT.png        # 640x480 client area

The window is an ordinary X11 window (WM_CLASS `steam_app_3837340`, title `FINAL FANTASY VII Steam
Edition`), on XWayland on the owner's desktop, or on a private Xvfb for the isolated instance
(tools/pc_instance.py). Capture is XGetImage on the window drawable: it never focuses, raises or
otherwise touches the window. Library use:

    from pc_window import Display
    with Display(":2") as d:
        win = d.find_game()           # dict: id, title, wm_class, pid, x, y, w, h, viewable
        img = d.capture_client(win)   # PIL image, 640x480

Python 3 stdlib plus Pillow.
"""
import argparse
import ctypes as C
import ctypes.util
import os
import sys

from PIL import Image

GAME_CLASS = "steam_app_3837340"
GAME_TITLE = "FINAL FANTASY VII"
CLIENT_SIZE = (640, 480)

AnyPropertyType = 0
ZPixmap = 2
AllPlanes = 0xFFFFFFFFFFFFFFFF
IsViewable = 2


class XImage(C.Structure):
    # Leading fields of Xlib's XImage; the function-pointer table behind them is not used
    # (XDestroyImage is called through libX11).
    _fields_ = [("width", C.c_int), ("height", C.c_int), ("xoffset", C.c_int), ("format", C.c_int),
                ("data", C.c_void_p), ("byte_order", C.c_int), ("bitmap_unit", C.c_int),
                ("bitmap_bit_order", C.c_int), ("bitmap_pad", C.c_int), ("depth", C.c_int),
                ("bytes_per_line", C.c_int), ("bits_per_pixel", C.c_int),
                ("red_mask", C.c_ulong), ("green_mask", C.c_ulong), ("blue_mask", C.c_ulong)]


class XWindowAttributes(C.Structure):
    _fields_ = [("x", C.c_int), ("y", C.c_int), ("width", C.c_int), ("height", C.c_int),
                ("border_width", C.c_int), ("depth", C.c_int), ("visual", C.c_void_p),
                ("root", C.c_ulong), ("class_", C.c_int), ("bit_gravity", C.c_int),
                ("win_gravity", C.c_int), ("backing_store", C.c_int),
                ("backing_planes", C.c_ulong), ("backing_pixel", C.c_ulong),
                ("save_under", C.c_int), ("colormap", C.c_ulong), ("map_installed", C.c_int),
                ("map_state", C.c_int), ("all_event_masks", C.c_long),
                ("your_event_mask", C.c_long), ("do_not_propagate_mask", C.c_long),
                ("override_redirect", C.c_int), ("screen", C.c_void_p)]


def client_rect(width, height):
    """Where the 640x480 game client area sits inside a captured window of width x height.

    Bare window (private Xvfb, no window manager): the window is the client. Decorated window
    (observed on the GNOME desktop: 646x512): symmetric side and bottom borders, the rest on top
    (3 px borders, 29 px title bar). Returns (left, top, right, bottom)."""
    cw, ch = CLIENT_SIZE
    if width < cw or height < ch:
        raise ValueError("window %dx%d is smaller than the %dx%d client area" % (width, height, cw, ch))
    border = (width - cw) // 2
    top = height - ch - border
    return (border, top, border + cw, top + ch)


class Display:
    def __init__(self, name=None):
        self.x = C.CDLL(ctypes.util.find_library("X11"))
        x = self.x
        x.XOpenDisplay.argtypes = [C.c_char_p]
        x.XOpenDisplay.restype = C.c_void_p
        x.XCloseDisplay.argtypes = [C.c_void_p]
        x.XDefaultRootWindow.argtypes = [C.c_void_p]
        x.XDefaultRootWindow.restype = C.c_ulong
        x.XInternAtom.argtypes = [C.c_void_p, C.c_char_p, C.c_int]
        x.XInternAtom.restype = C.c_ulong
        x.XQueryTree.argtypes = [C.c_void_p, C.c_ulong, C.POINTER(C.c_ulong), C.POINTER(C.c_ulong),
                                 C.POINTER(C.POINTER(C.c_ulong)), C.POINTER(C.c_uint)]
        x.XQueryTree.restype = C.c_int
        x.XFree.argtypes = [C.c_void_p]
        x.XGetWindowAttributes.argtypes = [C.c_void_p, C.c_ulong, C.POINTER(XWindowAttributes)]
        x.XGetWindowAttributes.restype = C.c_int
        x.XTranslateCoordinates.argtypes = [C.c_void_p, C.c_ulong, C.c_ulong, C.c_int, C.c_int,
                                            C.POINTER(C.c_int), C.POINTER(C.c_int), C.POINTER(C.c_ulong)]
        x.XGetWindowProperty.argtypes = [
            C.c_void_p, C.c_ulong, C.c_ulong, C.c_long, C.c_long, C.c_int, C.c_ulong,
            C.POINTER(C.c_ulong), C.POINTER(C.c_int), C.POINTER(C.c_ulong), C.POINTER(C.c_ulong),
            C.POINTER(C.c_void_p)]
        x.XGetWindowProperty.restype = C.c_int
        x.XGetImage.argtypes = [C.c_void_p, C.c_ulong, C.c_int, C.c_int, C.c_uint, C.c_uint,
                                C.c_ulong, C.c_int]
        x.XGetImage.restype = C.POINTER(XImage)
        x.XDestroyImage.argtypes = [C.POINTER(XImage)]
        x.XSetErrorHandler.argtypes = [C.c_void_p]
        self.name = name or os.environ.get("DISPLAY", ":0")
        self.dpy = x.XOpenDisplay(self.name.encode())
        if not self.dpy:
            raise RuntimeError("cannot open X display " + self.name)
        # A window can vanish between listing and reading it; the default handler would exit().
        self._handler = C.CFUNCTYPE(C.c_int, C.c_void_p, C.c_void_p)(lambda d, e: 0)
        x.XSetErrorHandler(self._handler)
        self.root = x.XDefaultRootWindow(self.dpy)

    def __enter__(self):
        return self

    def __exit__(self, *exc):
        self.x.XCloseDisplay(self.dpy)

    def atom(self, name):
        return self.x.XInternAtom(self.dpy, name.encode(), 0)

    def prop(self, win, name, length=1024):
        """Raw (bytes, format, count) of a window property, or None."""
        x = self.x
        typ, fmt = C.c_ulong(), C.c_int()
        n, after = C.c_ulong(), C.c_ulong()
        data = C.c_void_p()
        rc = x.XGetWindowProperty(self.dpy, win, self.atom(name), 0, length, 0, AnyPropertyType,
                                  C.byref(typ), C.byref(fmt), C.byref(n), C.byref(after), C.byref(data))
        if rc != 0 or not data.value:
            return None
        size = n.value * {8: 1, 16: 2, 32: C.sizeof(C.c_long)}.get(fmt.value, 0)
        raw = C.string_at(data.value, size)
        x.XFree(data)
        return raw, fmt.value, n.value

    def text(self, win, name):
        p = self.prop(win, name)
        return p[0].decode("utf-8", "replace") if p else ""

    def cardinal(self, win, name):
        p = self.prop(win, name)
        return C.c_long.from_buffer_copy(p[0]).value if p and p[2] else None

    def children(self, win):
        root, parent, kids, n = C.c_ulong(), C.c_ulong(), C.POINTER(C.c_ulong)(), C.c_uint()
        if not self.x.XQueryTree(self.dpy, win, C.byref(root), C.byref(parent), C.byref(kids), C.byref(n)):
            return []
        out = [kids[i] for i in range(n.value)]
        if kids:
            self.x.XFree(kids)
        return out

    def geometry(self, win):
        """(x, y, w, h, viewable) with x,y in root coordinates, or None if the window is gone."""
        a = XWindowAttributes()
        if not self.x.XGetWindowAttributes(self.dpy, win, C.byref(a)):
            return None
        rx, ry, child = C.c_int(), C.c_int(), C.c_ulong()
        self.x.XTranslateCoordinates(self.dpy, win, self.root, 0, 0, C.byref(rx), C.byref(ry), C.byref(child))
        return rx.value, ry.value, a.width, a.height, a.map_state == IsViewable

    def info(self, win):
        g = self.geometry(win)
        if g is None:
            return None
        klass = self.text(win, "WM_CLASS").replace("\0", " ").strip()
        title = self.text(win, "_NET_WM_NAME") or self.text(win, "WM_NAME")
        return {"id": win, "title": title, "wm_class": klass, "pid": self.cardinal(win, "_NET_WM_PID"),
                "x": g[0], "y": g[1], "w": g[2], "h": g[3], "viewable": g[4]}

    def toplevels(self):
        """Managed windows (_NET_CLIENT_LIST) when a window manager runs, else the root's
        children and grandchildren (a bare Xvfb: Wine's windows hang directly off the root)."""
        p = self.prop(self.root, "_NET_CLIENT_LIST", 4096)
        if p:
            n = p[2]
            return [C.c_ulong.from_buffer_copy(p[0][i * C.sizeof(C.c_ulong):]).value for i in range(n)]
        wins = []
        for c in self.children(self.root):
            wins.append(c)
            wins.extend(self.children(c))
        return wins

    def game_windows(self):
        out = []
        for w in self.toplevels():
            i = self.info(w)
            if i and (GAME_CLASS in i["wm_class"] or GAME_TITLE in i["title"]) and i["w"] >= 200:
                out.append(i)
        return out

    def find_game(self, window=None):
        """The game window: the one given by id, else the largest viewable match; None if absent."""
        if window is not None:
            return self.info(window)
        wins = sorted(self.game_windows(), key=lambda i: (i["viewable"], i["w"] * i["h"]), reverse=True)
        return wins[0] if wins else None

    def capture(self, win):
        """Whole window as a PIL RGB image (XGetImage on the drawable; no focus, no raise)."""
        w = win["id"] if isinstance(win, dict) else win
        g = self.geometry(w)
        if g is None:
            raise RuntimeError("window 0x%x is gone" % w)
        img = self.x.XGetImage(self.dpy, w, 0, 0, g[2], g[3], AllPlanes, ZPixmap)
        if not img:
            raise RuntimeError("XGetImage failed for window 0x%x" % w)
        try:
            im = img.contents
            if im.bits_per_pixel != 32:
                raise RuntimeError("unsupported depth %d bpp" % im.bits_per_pixel)
            raw = C.string_at(im.data, im.bytes_per_line * im.height)
            # little-endian 0x00RRGGBB pixels: bytes are B, G, R, X
            return Image.frombuffer("RGB", (im.width, im.height), raw, "raw", "BGRX", im.bytes_per_line, 1)
        finally:
            self.x.XDestroyImage(img)

    def capture_client(self, win, client=None):
        """The 640x480 client area. `client` = (left, top) overrides the geometry rule."""
        img = self.capture(win)
        if client:
            box = (client[0], client[1], client[0] + CLIENT_SIZE[0], client[1] + CLIENT_SIZE[1])
        else:
            box = client_rect(*img.size)
        return img.crop(box)


def _cli(argv=None):
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("cmd", choices=["list", "capture", "client"])
    ap.add_argument("out", nargs="?")
    ap.add_argument("--display", default=os.environ.get("DISPLAY", ":0"))
    ap.add_argument("--window", type=lambda s: int(s, 0))
    a = ap.parse_args(argv)
    with Display(a.display) as d:
        if a.cmd == "list":
            for i in d.game_windows():
                print("0x%x  %dx%d at (%d,%d)  viewable=%s  pid=%s  %r  %s" % (
                    i["id"], i["w"], i["h"], i["x"], i["y"], i["viewable"], i["pid"], i["title"], i["wm_class"]))
            return 0
        win = d.find_game(a.window)
        if not win or not a.out:
            print("no game window" if not win else "OUT.png required", file=sys.stderr)
            return 1
        img = d.capture(win) if a.cmd == "capture" else d.capture_client(win)
        img.save(a.out)
        print("%s %dx%d window 0x%x" % (a.out, img.width, img.height, win["id"]))
    return 0


if __name__ == "__main__":
    sys.exit(_cli())
