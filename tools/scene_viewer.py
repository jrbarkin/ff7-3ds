#!/usr/bin/env python3
"""Turn a captured stereo scene into a PC 3D viewer (docs/stereo.md "PC 3D viewer").

A GFX_TRACE build run with `SceneDump=N` (and `StereoDump`) writes `sdmc:/3ds/ff7-3ds/stereo/<frame>-scene.bin`
(the format is documented above scene_capture in port/3ds/gfx_c3d.cpp and in docs/stereo.md), and
tools/azahar_run.py copies it into RUN/stereo/. This reads one and writes:

  DIR/index.html       one self-contained page (raw WebGL2, no libraries, no network; textures as data URIs):
                       orbit and zoom with the mouse (the scene in the camera's own view space, unprojected with
                       the scene's projection: true proportions), a depth-exaggeration slider, a checkbox per layer
                       (the game's own depth against our extrapolations), and four views: 3D orbit, red-cyan
                       anaglyph, side by side L/R as the 3DS shows it, and a depth map coloured by source
  DIR/anaglyph.png, side_by_side.png, depth_map.png, oblique.png
                       the same views rendered in Python (pure Python, no numpy): the eyes at the 3DS's 320x240
                       game area, the depth map, and an oblique perspective of the view-space scene

    python3 tools/scene_viewer.py RUN [--frame N] [--out DIR] [--list]
    python3 tools/scene_viewer.py --selftest

DIR defaults to ~/.local/share/ff7-3ds/viewer/<run>-<frame>/. The output holds game art: it must stay outside the
repository (the tool refuses a DIR inside it) and must never be committed or uploaded anywhere.
"""
import argparse
import base64
import json
import math
import os
import shutil
import struct
import subprocess
import sys
import tempfile
import zlib

MAGIC = b"FF7SCENE"
HEADER = struct.Struct("<8s5I5f4I")  # magic, version, frame, mode, w, h, s, k, zc, dn, df, textures, draws, walk, slider
CAM = struct.Struct("<16f16f2I")  # version 2, after the header: pv, built, field-space walkmesh triangles, 0
DRAW = struct.Struct("<16B4hiII")
VERT = struct.Struct("<7f8B")
# Sources (SCENE_SRC_* in gfx_c3d.cpp): name, colour in the depth map, group.
SOURCES = [
    ("models / projected 3D geometry", (230, 90, 70), "game"),
    ("layer-2 tiles (own depth)", (240, 200, 60), "game"),
    ("base layer at the backdrop plane", (90, 110, 200), "ours"),
    ("base layer on the walkmesh", (70, 200, 110), "game"),
    ("base layer on the floor extension", (60, 200, 220), "ours"),
    ("flat UI / overlays (screen plane)", (200, 200, 200), "flat"),
    ("clears", (60, 60, 60), "flat"),
    ("halo fill copies", (200, 90, 220), "ours"),
]
SRC_MODEL, SRC_TILE, SRC_BACKDROP, SRC_WALK, SRC_EXT, SRC_FLAT, SRC_CLEAR, SRC_FILL = range(8)
WALK_COLOUR = (255, 255, 0)


# --- reading ---------------------------------------------------------------------------------------------------
def parse(path):
    b = open(path, "rb").read()
    h = HEADER.unpack_from(b, 0)
    if h[0] != MAGIC or h[1] not in (1, 2):
        raise ValueError("%s: not a version 1 or 2 scene (magic %r, version %d)" % (path, h[0], h[1]))
    sc = dict(version=h[1], frame=h[2], mode=h[3], w=h[4], h=h[5], s=h[6], k=h[7], zc=h[8], dn=h[9], df=h[10],
              slider=h[14], textures=[], draws=[], walk=[], pv=None, built=None, field_walk=[])
    o, nfield = HEADER.size, 0
    if h[1] >= 2:
        c = CAM.unpack_from(b, o)
        o += CAM.size
        sc["pv"] = list(c[:16]) if any(c[:16]) else None
        sc["built"] = list(c[16:32]) if any(c[16:32]) else None
        nfield = c[32]
    for _ in range(h[11]):
        tw, th = struct.unpack_from("<II", b, o)
        o += 8
        sc["textures"].append((tw, th, b[o:o + tw * th * 4]))
        o += tw * th * 4
    keys = ("kind", "layer", "zTest", "zWrite", "zFunc", "blend", "srcBlend", "dstBlend", "alphaTest", "alphaFunc",
            "alphaRef", "cull", "texBlend", "linear", "colorKey")
    for _ in range(h[12]):
        f = DRAW.unpack_from(b, o)
        o += DRAW.size
        d = dict(zip(keys, f[:15]))
        d["clip"], d["tex"], nv, ni = f[16:20], f[20], f[21], f[22]
        d["verts"] = [VERT.unpack_from(b, o + i * VERT.size) for i in range(nv)]
        o += nv * VERT.size
        d["idx"] = list(struct.unpack_from("<%dH" % ni, b, o))
        o += 2 * ni + (2 if ni & 1 else 0)
        sc["draws"].append(d)
    for _ in range(h[13]):
        sc["walk"].append(struct.unpack_from("<9f", b, o))
        o += 36
    for _ in range(nfield):
        sc["field_walk"].append(struct.unpack_from("<9f", b, o))
        o += 36
    if o != len(b):
        raise ValueError("%s: %d bytes left over" % (path, len(b) - o))
    return sc


def write_scene(path, sc):
    """The format's writer (the selftest's synthetic scenes; the console writes the same bytes)."""
    version = sc.get("version", 2)
    out = [HEADER.pack(MAGIC, version, sc["frame"], sc["mode"], sc["w"], sc["h"], sc["s"], sc["k"], sc["zc"], sc["dn"],
                       sc["df"], len(sc["textures"]), len(sc["draws"]), len(sc["walk"]), sc["slider"])]
    if version >= 2:
        out.append(CAM.pack(*(list(sc.get("pv") or [0.0] * 16) + list(sc.get("built") or [0.0] * 16) +
                              [len(sc.get("field_walk", [])), 0])))
    for tw, th, px in sc["textures"]:
        out.append(struct.pack("<II", tw, th) + bytes(px))
    keys = ("kind", "layer", "zTest", "zWrite", "zFunc", "blend", "srcBlend", "dstBlend", "alphaTest", "alphaFunc",
            "alphaRef", "cull", "texBlend", "linear", "colorKey")
    for d in sc["draws"]:
        out.append(DRAW.pack(*([d.get(k, 0) for k in keys] + [0] + list(d.get("clip", (0, 0, 0, 0))) +
                               [d.get("tex", -1), len(d["verts"]), len(d["idx"])])))
        out += [VERT.pack(*v) for v in d["verts"]]
        out.append(struct.pack("<%dH" % len(d["idx"]), *d["idx"]) + (b"\0\0" if len(d["idx"]) & 1 else b""))
    out += [struct.pack("<9f", *t) for t in sc["walk"]]
    if version >= 2:
        out += [struct.pack("<9f", *t) for t in sc.get("field_walk", [])]
    with open(path, "wb") as f:
        f.write(b"".join(out))


def dc_of(sc, par, layer):
    """D(z) / s, top-screen px: the eye shift's depth before the slider (0 for the flat layer)."""
    if layer or not (par == par):
        return 0.0
    return max(-sc["dn"], min(sc["df"], sc["k"] * (par - sc["zc"])))


def tri_source(srcs):
    """A triangle's source: its vertices' when they agree; a triangle with any extrapolated corner counts as
    extrapolated (the floor extension before the backdrop)."""
    if srcs[0] == srcs[1] == srcs[2]:
        return srcs[0]
    if SRC_EXT in srcs:
        return SRC_EXT
    if SRC_BACKDROP in srcs:
        return SRC_BACKDROP
    return srcs[0]


# The clip volume the GPU applies (w > 0, 0 <= z/w <= 1) and a band around the screen: a battle's floor has
# vertices behind the camera (w < 0) and far off the screen; their x/w and y/w mean nothing until clipped.
GUARD = 16.0


def viewport(sc, d):
    """The draw's Direct3D viewport (x0, y0, x1, y1) in game px: the driver clips every draw to it."""
    cx, cy, cw, ch = d["clip"]
    return (cx, cy, cx + cw, cy + ch) if cw > 0 and ch > 0 else (0, 0, sc["w"], sc["h"])


def _planes(sc, d):
    x0, y0, x1, y1 = [float(v) for v in viewport(sc, d)]
    return (lambda c: c[3] - 1e-4, lambda c: c[2], lambda c: c[3] - c[2], lambda c: c[0] - (x0 - GUARD) * c[3],
            lambda c: (x1 + GUARD) * c[3] - c[0], lambda c: c[1] - (y0 - GUARD) * c[3],
            lambda c: (y1 + GUARD) * c[3] - c[1])


def clip_tri(sc, q, layer, planes):
    """q: 3 file vertices. Returns the visible part as triangles of (x, y, zw, par, w, u, v, r, g, b, a, dc): clipped
    in clip space (x*w, y*w, z, w; the eye shift's D and par as D*w and par*w, as the GPU interpolates them after
    the vertex shader), then divided again."""
    poly = []
    for v in q:
        x, y, zw, par, w, u, vv, r, g, b, a = v[:11]
        par = par if par == par else zw
        dc = dc_of(sc, par, layer)
        poly.append([x * w, y * w, zw * w, w, par * w, dc * w, u, vv, r, g, b, a])
    if all(pl(c) >= 0 for c in poly for pl in planes):
        return [[tuple(v[:3]) + (v[3] if v[3] == v[3] else v[2],) + tuple(v[4:11]) + (dc_of(sc, v[3], layer),)
                 for v in q]]
    for pl in planes:
        out, n = [], len(poly)
        for i in range(n):
            a_, b_ = poly[i], poly[(i + 1) % n]
            da, db = pl(a_), pl(b_)
            if da >= 0:
                out.append(a_)
            if (da >= 0) != (db >= 0):
                t = da / (da - db)
                out.append([p0 + (p1 - p0) * t for p0, p1 in zip(a_, b_)])
        poly = out
        if len(poly) < 3:
            return []
    vs = []
    for X, Y, Z, W, P, Dw, u, vv, r, g, b, a in poly:
        vs.append((X / W, Y / W, Z / W, P / W, W, u, vv, int(r + 0.5), int(g + 0.5), int(b + 0.5), int(a + 0.5),
                   Dw / W))
    return [[vs[0], vs[i], vs[i + 1]] for i in range(1, len(vs) - 1)]


def triangles(sc):
    """Per draw, its visible triangles as (source, [3 vertices]), each vertex (x, y, zw, par, w, u, v, r, g, b, a,
    dc), clipped as the GPU clips."""
    out = []
    for d in sc["draws"]:
        vs, tris, planes = d["verts"], [], _planes(sc, d)
        for i in range(0, len(d["idx"]) - 2, 3):
            q = [vs[j] for j in d["idx"][i:i + 3] if j < len(vs)]
            if len(q) < 3:
                continue
            src = tri_source([v[11] for v in q])
            tris += [(src, t) for t in clip_tri(sc, q, d["layer"], planes)]
        out.append(tris)
    return out


# --- the camera: unprojection into view space ---------------------------------------------------------------------
# Matrices are row-vector 4x4 lists (clip = (x, y, z, 1) * M; entry 4i + j is row i, column j), as the game's.
def mat_inv(m):
    a = [[float(m[4 * i + j]) for j in range(4)] + [1.0 if i == j else 0.0 for j in range(4)] for i in range(4)]
    for c in range(4):
        p = max(range(c, 4), key=lambda r: abs(a[r][c]))
        if abs(a[p][c]) < 1e-30:
            return None
        a[c], a[p] = a[p], a[c]
        f = a[c][c]
        a[c] = [x / f for x in a[c]]
        for r in range(4):
            if r != c and a[r][c]:
                g = a[r][c]
                a[r] = [x - g * y for x, y in zip(a[r], a[c])]
    return [a[i][4 + j] for i in range(4) for j in range(4)]


def vec_mat(v, m):
    return [v[0] * m[j] + v[1] * m[4 + j] + v[2] * m[8 + j] + v[3] * m[12 + j] for j in range(4)]


def mat_mul(a, b):
    return [sum(a[4 * i + k] * b[4 * k + j] for k in range(4)) for i in range(4) for j in range(4)]


def camera(sc):
    """The scene's camera: its screen projection PV (projection x viewport; view space X right, Y up, Z away from the
    eye, the game's units), PV's inverse, and the intrinsics fx, fy, cx, cy (game px; sx = fx X / Z + cx,
    sy = cy - fy Y / Z). A version 2 scene carries PV. For a version 1 scene it is estimated (approx): the z mapping
    z/w = A + B / w fitted to the models' vertices, the screen's centre, and a nominal focal length of the screen's
    width, so its proportions are only roughly right."""
    pv, approx = sc.get("pv"), False
    if not pv:
        approx = True
        pts = [(1.0 / v[4], v[2]) for d in sc["draws"] for v in d["verts"] if v[11] == SRC_MODEL and v[4] > 0]
        A, B = 1.0, -1.0
        if len(pts) >= 2:
            mx, my = sum(q[0] for q in pts) / len(pts), sum(q[1] for q in pts) / len(pts)
            sxx = sum((q[0] - mx) ** 2 for q in pts)
            if sxx > 0:
                B = sum((q[0] - mx) * (q[1] - my) for q in pts) / sxx
                A = my - B * mx
        f = float(sc["w"])
        pv = [f, 0, 0, 0, 0, -f, 0, 0, sc["w"] / 2.0, sc["h"] / 2.0, A, 1, 0, 0, B, 0]
    s = pv[11] if pv[11] else 1.0
    pv = list(pv)
    if pv[5] / s > 0:  # the game's view space has Y down (the PSX's): turn it Y up, (X, -Y, Z), PV's row 1 negated
        pv[4:8] = [-x for x in pv[4:8]]
    return dict(pv=pv, inv=mat_inv(pv), approx=approx, fx=pv[0] / s, fy=-pv[5] / s, cx=pv[8] / s,
                cy=pv[9] / s)


def unproject(cam, sx, sy, z):
    """The view-space point the camera saw at screen (sx, sy) with depth z/w, or None (behind the eye or past the
    projection's far limit)."""
    if cam["inv"] is None:
        return None
    h = vec_mat((sx, sy, z, 1.0), cam["inv"])
    if not h[3]:
        return None
    p = (h[0] / h[3], h[1] / h[3], h[2] / h[3])
    return p if vec_mat(p + (1.0,), cam["pv"])[3] > 0 and p[2] > 0 else None


def reproject(cam, p):
    c = vec_mat((p[0], p[1], p[2], 1.0), cam["pv"])
    return (c[0] / c[3], c[1] / c[3], c[2] / c[3], c[3])


def vertex_z(sc, v, flat, shown=True):
    """The z/w a vertex is placed at: the flat layer and clears on the screen plane (zc, where the eye shift is 0);
    everything else at the z/w its eye shift used (a model's or tile's own z/w; the base layer's floor depth, or the
    backdrop's, which stays a flat card at that depth).
    shown (the default, what the views use): the depth the 3DS SHOWS it at, after the same clamp the eye shift
    applies, D = clamp(K*(z - zc), -Dn, +Df), so z_shown = zc + D/K. The backdrop's 0.9997 only means "as far as
    possible"; unprojected raw it lands near the camera's far plane and stretches every base-layer tile that touches
    it into a streak, while on the console it shows at +Df, just behind the floor. shown=False: the raw z/w, for the
    geometry checks (reprojection, model w, walkmesh)."""
    if flat:
        return sc["zc"]
    z = v[3] if v[3] == v[3] else v[2]
    k = sc["k"]
    if shown and k > 0:
        d = max(-sc["dn"], min(sc["df"], k * (z - sc["zc"])))
        return sc["zc"] + d / k
    return z


def view_space(sc, cam, tris, shown=True):
    """Per draw, per triangle, its corners in view space, (X, Y, Z, clamped): each vertex unprojected with the
    scene's own camera at vertex_z. A z/w the projection can't invert (past its far limit) is clamped to the
    farthest one it can (clamped 1)."""
    zfar = next((z for z in (0.9999, 0.999, 0.99, 0.9, 0.5)
                 if unproject(cam, sc["w"] / 2.0, sc["h"] / 2.0, z)), None)
    out = []
    for d, dt in zip(sc["draws"], tris):
        flat = d["layer"] or d["kind"] in (1, 2)
        vd = []
        for _, vs in dt:
            t = []
            for v in vs:
                p = unproject(cam, v[0], v[1], vertex_z(sc, v, flat, shown))
                if p is not None:
                    t.append(p + (0,))
                    continue
                p = unproject(cam, v[0], v[1], zfar) if zfar is not None else None
                t.append((p or (0.0, 0.0, 1.0)) + (1,))
            vd.append(t)
        out.append(vd)
    return out


def pivot_depth(sc, tris, vt):
    """The orbit's pivot depth: the median view depth of the game's own geometry (models, layer-2 tiles, the base
    layer on the walkmesh), else of everything."""
    zs = [p[2] for dt, vd in zip(tris, vt) for (src, _), ps in zip(dt, vd) for p in ps
          if src in (SRC_MODEL, SRC_TILE, SRC_WALK) and not p[3]]
    zs = zs or [p[2] for vd in vt for ps in vd for p in ps if not p[3]] or [1.0]
    zs.sort()
    return zs[len(zs) // 2]


def orbit_fn(sc, cam, zp, yaw, pitch, exag, w, h, dist=1.0):
    """A perspective camera orbiting the point (0, 0, zp) on the game camera's axis: at yaw = pitch = 0, exag = 1
    and dist = 1 it is the game's camera (the same picture). Returns p -> (sx, sy, depth) in w x h px, or None
    in front of its near limit."""
    cy_, sy_, cp, sp = math.cos(yaw), math.sin(yaw), math.cos(pitch), math.sin(pitch)
    kx, ky, D = w / float(sc["w"]), h / float(sc["h"]), zp * dist

    def f(p):
        dx, dy, dz = p[0], p[1], (p[2] - zp) * exag
        dx, dz = cy_ * dx - sy_ * dz, sy_ * dx + cy_ * dz
        dy, dz = cp * dy + sp * dz, -sp * dy + cp * dz
        qz = dz + D
        if qz < 0.02 * D:
            return None
        return ((cam["fx"] * dx / qz + cam["cx"]) * kx, (cam["cy"] - cam["fy"] * dy / qz) * ky, qz)
    return f


def checks(sc, cam, tris, vt, min_verts=30, max_objects=8):
    """The unprojection's checks: reprojecting the view-space scene from the scene's camera against the screen
    positions; the models' clip w against their view depth; the walkmesh (version 2 fields) against its field-space
    geometry through the camera; the models' proportions (clusters of overlapping model draws in view space)."""
    r = dict(approx=cam["approx"], fx=cam["fx"], fy=cam["fy"], cx=cam["cx"], cy=cam["cy"])
    err, n, cl = 0.0, 0, 0
    for dt, vd in zip(tris, vt):
        for (_, vs), ps in zip(dt, vd):
            for v, p in zip(vs, ps):
                if p[3]:
                    cl += 1
                    continue
                c = reproject(cam, p)
                err, n = max(err, abs(c[0] - v[0]), abs(c[1] - v[1])), n + 1
    r.update(reproj_px=err, reproj_n=n, clamped=cl)
    rel, n, boxes = [], 0, []
    for d in sc["draws"]:
        pts = []
        for v in d["verts"]:
            if v[11] != SRC_MODEL or not (v[4] > 0) or not (0.0 <= v[2] <= 1.0) or d["kind"]:
                continue
            p = unproject(cam, v[0], v[1], v[2])
            if p is None:
                continue
            rel.append(abs(reproject(cam, p)[3] - v[4]) / v[4])
            pts.append((p, v[1]))
        if len(pts) >= 3:
            boxes.append([[min(q[0][i] for q in pts) for i in range(3)], [max(q[0][i] for q in pts) for i in range(3)],
                          min(q[1] for q in pts), max(q[1] for q in pts), len(pts)])
    rel.sort()
    r.update(model_n=len(rel), model_w_rel_max=rel[-1] if rel else None,
             model_w_rel_median=rel[len(rel) // 2] if rel else None)
    # proportions: union the model draws whose view-space boxes overlap, leaving out the big ones (a battle's floor
    # and walls: wider or deeper than a sixth of the scene)
    if boxes:
        span = max(max(b[1][i] for b in boxes) - min(b[0][i] for b in boxes) for i in (0, 2))
        boxes = [b for b in boxes if max(b[1][i] - b[0][i] for i in (0, 2)) < span / 6.0] if len(boxes) > 1 else boxes
        groups = []
        for b in boxes:
            hit = [g for g in groups if all(b[0][i] <= g[1][i] and g[0][i] <= b[1][i] for i in range(3))]
            g = [[min([b[0][i]] + [h[0][i] for h in hit]) for i in range(3)],
                 [max([b[1][i]] + [h[1][i] for h in hit]) for i in range(3)],
                 min([b[2]] + [h[2] for h in hit]), max([b[3]] + [h[3] for h in hit]), b[4] + sum(h[4] for h in hit)]
            groups = [x for x in groups if x not in hit] + [g]
        r["objects"] = sorted([dict(z=0.5 * (g[0][2] + g[1][2]), screen_h=g[3] - g[2], view_h=g[1][1] - g[0][1],
                                    view_w=g[1][0] - g[0][0], verts=g[4]) for g in sorted(
            groups, key=lambda g: -g[4])[:max_objects] if g[4] >= min_verts], key=lambda o: o["z"])
    built, fw = sc.get("built"), sc.get("field_walk") or []
    if built and fw and sc["walk"] and not cam["approx"]:
        mv = mat_mul(built, cam["inv"])  # field -> view: affine when built = (camera x view) x PV
        r["walk_affine"] = max(abs(mv[3]), abs(mv[7]), abs(mv[11]), abs(mv[15] - 1.0))
        truth, scr = [], []
        for t in fw:
            for c in range(3):
                f = (t[3 * c], t[3 * c + 1], t[3 * c + 2], 1.0)
                q, s_ = vec_mat(f, mv), vec_mat(f, built)
                if s_[3] > 0:
                    truth.append((q[0] / q[3], q[1] / q[3], q[2] / q[3]))
                    scr.append((s_[0] / s_[3], s_[1] / s_[3]))
        px, dv, dr, n = 0.0, 0.0, 0.0, 0
        for t in sc["walk"]:
            for c in range(3):
                x, y, zw = t[3 * c:3 * c + 3]
                k = min(range(len(scr)), key=lambda i: (scr[i][0] - x) ** 2 + (scr[i][1] - y) ** 2)
                p = unproject(cam, x, y, zw)
                if p is None:
                    continue
                e = math.sqrt(sum((p[i] - truth[k][i]) ** 2 for i in range(3)))
                px = max(px, math.hypot(scr[k][0] - x, scr[k][1] - y))
                dv, dr, n = max(dv, e), max(dr, e / truth[k][2]), n + 1
        r.update(walk_n=n, walk_px=px, walk_view=dv, walk_rel=dr)
    return r


def check_lines(r):
    out = ["  camera: fx %.1f fy %.1f cx %.1f cy %.1f game px%s" % (
        r["fx"], r["fy"], r["cx"], r["cy"], " (version 1 scene: estimated, proportions approximate)"
        if r["approx"] else " (the scene's projection)"),
        "  reprojection from the camera: max error %.4f px over %d vertices (%d clamped to the far limit)" % (
        r["reproj_px"], r["reproj_n"], r["clamped"])]
    if r["model_n"]:
        out.append("  models: clip w against the unprojected view depth: max %.2e, median %.2e relative (%d vertices)"
                   % (r["model_w_rel_max"], r["model_w_rel_median"], r["model_n"]))
    if "walk_n" in r:
        out.append("  walkmesh: field->view affine to %.1e; captured corners against the field walkmesh projected: "
                   "max %.3f px; unprojected against the field walkmesh through the camera: max %.3f units "
                   "(%.2e of the depth) over %d corners" % (r["walk_affine"], r["walk_px"], r["walk_view"],
                                                            r["walk_rel"], r["walk_n"]))
    for o in r.get("objects", []):
        out.append("  model object at Z %.0f: %.0f px tall on screen, view space %.0f tall x %.0f wide (h/w %.2f), "
                   "%d vertices" % (o["z"], o["screen_h"], o["view_h"], o["view_w"], o["view_h"] / max(1e-9, o["view_w"]),
                                    o["verts"]))
    return out


# --- PNG -------------------------------------------------------------------------------------------------------
def png_bytes(w, h, data, channels):
    raw = b"".join(b"\0" + bytes(data[y * w * channels:(y + 1) * w * channels]) for y in range(h))

    def chunk(t, c):
        return struct.pack(">I", len(c)) + t + c + struct.pack(">I", zlib.crc32(t + c) & 0xFFFFFFFF)
    return (b"\x89PNG\r\n\x1a\n" + chunk(b"IHDR", struct.pack(">IIBBBBB", w, h, 8, 6 if channels == 4 else 2, 0, 0, 0))
            + chunk(b"IDAT", zlib.compress(raw, 6)) + chunk(b"IEND", b""))


def write_png(path, w, h, rgb):
    with open(path, "wb") as f:
        f.write(png_bytes(w, h, rgb, 3))


# --- software rendering ------------------------------------------------------------------------------------------
BLEND_ZERO, BLEND_ONE = 1, 2


def blend_factor(f, s, d, sa, da):
    if f == 1: return (0.0, 0.0, 0.0)
    if f == 2: return (1.0, 1.0, 1.0)
    if f == 3: return s
    if f == 4: return (1 - s[0], 1 - s[1], 1 - s[2])
    if f == 5: return (sa, sa, sa)
    if f == 6: return (1 - sa, 1 - sa, 1 - sa)
    if f == 7: return (da, da, da)
    if f == 8: return (1 - da, 1 - da, 1 - da)
    if f == 9: return d
    if f == 10: return (1 - d[0], 1 - d[1], 1 - d[2])
    return (1.0, 1.0, 1.0)


def cmp_pass(func, a, b):
    return {1: False, 2: a < b, 3: a == b, 4: a <= b, 5: a > b, 6: a != b, 7: a >= b}.get(func, True)


class Raster:
    """A tiny scanline rasterizer: W x H RGB, a depth buffer, nearest texel sampling, the driver's colour
    combine, alpha test and blend."""

    def __init__(self, w, h):
        self.w, self.h = w, h
        self.rgb = [0.0] * (w * h * 3)
        self.z = [1e30] * (w * h)

    def bytes(self):
        return bytes(max(0, min(255, int(v * 255 + 0.5))) for v in self.rgb)

    def tri(self, p, d, tex, zfunc, zwrite, colour=None, mask=None, sc_=None):
        """p: 3 x (sx, sy, z, iw, u*iw, v*iw, r, g, b, a) in render pixels; colour: replaces the combined RGB."""
        (x0, y0), (x1, y1), (x2, y2) = [(q[0], q[1]) for q in p]
        area = (x1 - x0) * (y2 - y0) - (x2 - x0) * (y1 - y0)
        if abs(area) < 1e-9:
            return
        # plane coefficients of each attribute: a(x, y) = ax * x + ay * y + a0
        na = len(p[0]) - 2
        planes = []
        for k in range(2, 2 + na):
            a0, a1, a2 = p[0][k], p[1][k], p[2][k]
            ax = ((a1 - a0) * (y2 - y0) - (a2 - a0) * (y1 - y0)) / area
            ay = ((a2 - a0) * (x1 - x0) - (a1 - a0) * (x2 - x0)) / area
            planes.append((ax, ay, a0 - ax * x0 - ay * y0))
        edges = []
        for (ax_, ay_), (bx_, by_) in (((x1, y1), (x2, y2)), ((x2, y2), (x0, y0)), ((x0, y0), (x1, y1))):
            # inside: sign(area) * ((bx-ax)*(y-ay) - (by-ay)*(x-ax)) >= 0, linear in x: A*x + B(y)
            sg = 1.0 if area > 0 else -1.0
            edges.append((-sg * (by_ - ay_), sg * (bx_ - ax_), sg * ((by_ - ay_) * ax_ - (bx_ - ax_) * ay_)))
        W, H = self.w, self.h
        sx0, sy0, sx1, sy1 = sc_ if sc_ else (0, 0, W, H)
        ylo = max(sy0, int(math.floor(min(y0, y1, y2))))
        yhi = min(sy1 - 1, int(math.ceil(max(y0, y1, y2))))
        rgb, zb = self.rgb, self.z
        tw = th = 0
        if tex:
            tw, th, tpx, rep = tex
        textured = bool(tex)
        decal = d["texBlend"] in (1, 7)
        if d["alphaTest"]:
            afunc, aref = d["alphaFunc"], d["alphaRef"]
        elif d["colorKey"] and textured:
            afunc, aref = 5, 0
        else:
            afunc, aref = 0, 0
        blend = d["blend"]
        sb, db = d["srcBlend"], d["dstBlend"]
        if sb == 12: sb, db = 5, 6
        elif sb == 13: sb, db = 6, 5
        sub = blend and d["srcBlend"] == 4 and d["dstBlend"] == 2
        for py in range(ylo, yhi + 1):
            cy = py + 0.5
            lo, hi = -1e30, 1e30
            for A, By, C in edges:
                B = By * cy + C
                if A > 1e-12:
                    lo = max(lo, -B / A)
                elif A < -1e-12:
                    hi = min(hi, -B / A)
                elif B < 0:
                    lo, hi = 1, 0
            xl = max(sx0, int(math.ceil(lo - 0.5)))
            xr = min(sx1 - 1, int(math.floor(hi - 0.5)))
            if xl > xr:
                continue
            cx = xl + 0.5
            vals = [ax * cx + ay * cy + a0 for ax, ay, a0 in planes]
            steps = [pl[0] for pl in planes]
            row = py * W
            for px in range(xl, xr + 1):
                if px > xl:
                    vals = [v + s for v, s in zip(vals, steps)]
                if mask is not None and not mask(px, py):
                    continue
                z = vals[0]
                i = row + px
                if zfunc and not cmp_pass(zfunc, z, zb[i] if zb[i] < 1e29 else 1.0):
                    continue
                r, g, b, a = vals[4], vals[5], vals[6], vals[7]
                if textured:
                    iw = vals[1] if vals[1] != 0 else 1e-9
                    u, v = vals[2] / iw, vals[3] / iw
                    if rep:
                        tx, ty = int(math.floor(u * tw)) % tw, int(math.floor(v * th)) % th
                    else:
                        tx, ty = min(tw - 1, max(0, int(u * tw))), min(th - 1, max(0, int(v * th)))
                    o = (ty * tw + tx) * 4
                    tr, tg, tb, ta = tpx[o] / 255.0, tpx[o + 1] / 255.0, tpx[o + 2] / 255.0, tpx[o + 3] / 255.0
                    if decal:
                        r, g, b = tr, tg, tb
                    else:
                        r, g, b = tr * r, tg * g, tb * b
                    a = ta * a
                if afunc and not cmp_pass(afunc, int(a * 255 + 0.5), aref):
                    continue
                if colour is not None:
                    r, g, b = colour(vals)
                j = i * 3
                if blend:
                    dst = (rgb[j], rgb[j + 1], rgb[j + 2])
                    if sub:
                        r, g, b = dst[0] - r, dst[1] - g, dst[2] - b
                    else:
                        fs = blend_factor(sb, (r, g, b), dst, a, 1.0)
                        fd = blend_factor(db, (r, g, b), dst, a, 1.0)
                        r, g, b = r * fs[0] + dst[0] * fd[0], g * fs[1] + dst[1] * fd[1], b * fs[2] + dst[2] * fd[2]
                rgb[j], rgb[j + 1], rgb[j + 2] = min(1.0, max(0.0, r)), min(1.0, max(0.0, g)), min(1.0, max(0.0, b))
                if zwrite:
                    zb[i] = z


def tex_table(sc):
    out = []
    for tw, th, px in sc["textures"]:
        pot = tw & (tw - 1) == 0 and th & (th - 1) == 0
        out.append((tw, th, px, pot))
    return out


def shade(sc, src, dc):
    """The depth map's colour: the source's hue, darker with depth (near bright, far dark)."""
    t = (dc + sc["dn"]) / max(1e-6, sc["dn"] + sc["df"])
    f = 1.0 - 0.7 * min(1.0, max(0.0, t))
    c = SOURCES[src][1]
    return (c[0] / 255.0 * f, c[1] / 255.0 * f, c[2] / 255.0 * f)


def render(sc, tris, view, w, h, hidden=(), cam=None, vt=None):
    """view: ("eye", -1 | 0 | +1) the 3DS's eye (screen space, the game's depth test), ("depth",) the depth map,
    ("oblique", yaw, pitch, exag, dist) the view-space scene (vt, view_space with cam) from a camera orbiting the
    pivot (orbit_fn), the depth exaggerated exag times (1: true proportions)."""
    R = Raster(w, h)
    texs = tex_table(sc)
    scale = w / float(sc["w"])
    kind = view[0]
    if kind == "oblique":
        cam = cam or camera(sc)
        vt = vt or view_space(sc, cam, tris)
        orb = orbit_fn(sc, cam, pivot_depth(sc, tris, vt), view[1], view[2], view[3], w, h, view[4])

    def oblique(v, p):
        """A vertex's oblique projection: attributes linear in view space (a model's u, v; a w = 1 tile's u*Z,
        v*Z, as its u, v are linear on the screen) weighted by 1/depth."""
        q = orb(p)
        if q is None:
            return None
        x, y, zw, par, ww, u, vv, r, g, b, a, dc = v
        iw = (1.0 if ww != 1.0 else p[2]) / q[2]
        return (q[0], q[1], -1.0 / q[2], iw, u * iw, vv * iw, r / 255.0, g / 255.0, b / 255.0, a / 255.0, dc)

    def project(v):
        x, y, zw, par, ww, u, vv, r, g, b, a, dc = v
        iw = 1.0 / ww if ww else 1.0
        tail = (iw, u * iw, vv * iw, r / 255.0, g / 255.0, b / 255.0, a / 255.0, dc)
        if kind == "eye":
            return ((x + view[1] * sc["s"] * dc) * scale, y * scale, zw) + tail
        return (x * scale, y * scale, zw) + tail

    for di, (d, dt) in enumerate(zip(sc["draws"], tris)):
        if kind != "eye" and (d["kind"] in (1, 2) or (kind == "depth" and d["blend"])):
            continue
        tex = texs[d["tex"]] if 0 <= d["tex"] < len(texs) else None
        sci = None
        if kind == "oblique":
            zfunc, zwrite = 4, not d["blend"]
        else:
            zfunc, zwrite = (d["zFunc"] if d["zTest"] else 0), d["zWrite"]
            vx0, vy0, vx1, vy1 = viewport(sc, d)  # the eyes and the depth map: the viewport is a screen scissor
            sci = (max(0, int(math.ceil(vx0 * scale - 0.5))), max(0, int(math.ceil(vy0 * scale - 0.5))),
                   min(w, int(math.ceil(vx1 * scale - 0.5))), min(h, int(math.ceil(vy1 * scale - 0.5))))
        for ti, (src, vs) in enumerate(dt):
            if src in hidden:
                continue
            col = None
            if kind == "depth":
                col = (lambda s_: (lambda vals: shade(sc, s_, vals[8])))(src)
            if kind == "oblique":
                pts = [oblique(v, p) for v, p in zip(vs, vt[di][ti])]
                if None not in pts:
                    R.tri(pts, d, tex, zfunc, zwrite, col)
                continue
            R.tri([project(v) for v in vs], d, tex, zfunc, zwrite, col, sc_=sci)
    if kind != "eye" and "walk" not in hidden:
        for t in sc["walk"]:
            pts = []
            for c in range(3):
                x, y, zw = t[3 * c:3 * c + 3]
                if kind == "oblique":
                    p = unproject(cam, x, y, zw)
                    q = orb(p) if p else None
                    pts.append(q[:2] if q else None)
                else:
                    pts.append(project((x, y, zw, zw, 1.0, 0, 0, 255, 255, 0, 255, dc_of(sc, zw, 0)))[:2])
            for c in range(3):
                if pts[c] and pts[(c + 1) % 3]:
                    line(R, pts[c], pts[(c + 1) % 3], WALK_COLOUR)
    return R.bytes()


def line(R, a, b, col):
    n = int(max(abs(b[0] - a[0]), abs(b[1] - a[1]))) + 1
    for i in range(n + 1):
        t = i / float(n)
        x, y = int(a[0] + (b[0] - a[0]) * t), int(a[1] + (b[1] - a[1]) * t)
        if 0 <= x < R.w and 0 <= y < R.h:
            j = (y * R.w + x) * 3
            R.rgb[j:j + 3] = [c / 255.0 for c in col]


def read_eye(path, w=320, h=240):
    """The game area (top-screen columns 40..359) of a StereoDump eye (240x400 RGBA8, tiled, rotated)."""
    b = open(path, "rb").read()

    def ti(x, y, width):
        m = (x & 1) | ((y & 1) << 1) | ((x & 2) << 1) | ((y & 2) << 2) | ((x & 4) << 2) | ((y & 4) << 3)
        return ((y >> 3) * (width >> 3) + (x >> 3)) * 64 + m
    out = bytearray()
    for y in range(h):
        for x in range(40, 40 + w):
            o = ti(239 - y, x, 240) * 4
            out += bytes((b[o + 3], b[o + 2], b[o + 1]))
    return bytes(out)


# --- the page ----------------------------------------------------------------------------------------------------
def page(sc, tris, title, cam=None, vt=None):
    cam = cam or camera(sc)
    vt = vt or view_space(sc, cam, tris)
    fl, bt, meta = [], bytearray(), []
    n = 0
    for di, (d, dt) in enumerate(zip(sc["draws"], tris)):
        first = n
        for (src, vs), ps in zip(dt, vt[di]):
            for v, pt in zip(vs, ps):
                x, y, zw, par, ww, u, vv, r, g, b, a, dc = v
                iw = 1.0 / ww if ww else 1.0
                par = par if par == par else zw
                fl += [x, y, zw, par, iw, u * iw, vv * iw, pt[0], pt[1], pt[2]]
                bt += bytes((r, g, b, a, src, d["layer"], d["kind"], 0))
                n += 1
        if n == first:
            continue
        at = d["alphaTest"]
        af, ar = (d["alphaFunc"], d["alphaRef"]) if at else ((5, 0) if d["colorKey"] and d["tex"] >= 0 else (0, 0))
        meta.append([first, n - first, d["tex"], d["kind"], d["layer"], d["zTest"], d["zWrite"], d["zFunc"],
                     d["blend"], d["srcBlend"], d["dstBlend"], af, ar, 1 if d["texBlend"] in (1, 7) else 0,
                     d["linear"], list(viewport(sc, d))])
    walk = []
    for t in sc["walk"]:
        ps = [unproject(cam, *t[3 * c:3 * c + 3]) for c in range(3)]
        if None in ps:
            continue
        for c, e in ((0, 1), (1, 2), (2, 0)):
            walk += list(t[3 * c:3 * c + 3]) + list(ps[c]) + list(t[3 * e:3 * e + 3]) + list(ps[e])
    zs = [p[2] for vd in vt for ps in vd for p in ps if not p[3]] or [1.0]
    texs = ["data:image/png;base64," + base64.b64encode(png_bytes(tw, th, px, 4)).decode() for tw, th, px in
            sc["textures"]]
    data = {
        "title": title, "frame": sc["frame"], "mode": sc["mode"], "w": sc["w"], "h": sc["h"], "s": sc["s"],
        "k": sc["k"], "zc": sc["zc"], "dn": sc["dn"], "df": sc["df"], "slider": sc["slider"],
        "draws": meta, "textures": texs, "zp": pivot_depth(sc, tris, vt), "zmax": max(zs),
        "cam": {"fx": cam["fx"], "fy": cam["fy"], "cx": cam["cx"], "cy": cam["cy"], "approx": cam["approx"]},
        "sources": [[nm, list(c), g] for nm, c, g in SOURCES], "walkColour": list(WALK_COLOUR),
        "f32": base64.b64encode(struct.pack("<%df" % len(fl), *fl)).decode(),
        "u8": base64.b64encode(bytes(bt)).decode(),
        "walk": base64.b64encode(struct.pack("<%df" % len(walk), *walk)).decode(),
    }
    return PAGE.replace("@TITLE@", title).replace("@DATA@", json.dumps(data, separators=(",", ":")))


PAGE = r"""<!DOCTYPE html>
<html><head><meta charset="utf-8"><title>@TITLE@</title>
<style>
body{background:#111;color:#ddd;font:13px sans-serif;margin:0;display:flex}
#side{width:300px;padding:10px;box-sizing:border-box}
#side h3{margin:12px 0 4px;font-size:13px;color:#fff}
label{display:block;margin:2px 0}
.sw{display:inline-block;width:10px;height:10px;margin-right:4px;vertical-align:middle}
canvas{background:#000;margin:10px;cursor:grab}
small{color:#999}
</style></head><body>
<div id="side">
<b>@TITLE@</b><br><small id="info"></small>
<h3>View</h3>
<label><input type="radio" name="mode" value="orbit" checked> 3D orbit</label>
<label><input type="radio" name="mode" value="anaglyph"> red-cyan anaglyph</label>
<label><input type="radio" name="mode" value="sbs"> side by side L | R (as the 3DS)</label>
<label><input type="radio" name="mode" value="depth"> depth map, coloured by source</label>
<h3>Depth</h3>
<label>depth exaggeration (orbit) <input type="range" id="exag" min="25" max="800" value="100"> <span id="exagv"></span></label>
<label>3D slider s (eyes) <input type="range" id="s" min="0" max="300" value="100"> <span id="sv"></span></label>
<h3>Game data (inherent depth)</h3><div id="game"></div>
<h3>Our extrapolations</h3><div id="ours"></div>
<h3>Screen plane</h3><div id="flat"></div>
<p><small>Drag: orbit. Right drag or shift drag: pan. Wheel: zoom. Double click: reset.
The orbit view is the scene in the game camera's view space: each vertex unprojected with the scene's own
projection at the z/w its eye shift used (the flat layer on the screen plane, z/w = zc), so a double click shows the
game's own picture and the exaggeration (1x: true proportions) stretches depth about the pivot. The eyes move by
s*D game px each, D = clamp(K*(z/w - zc), -Dn, +Df), as gfx_stereo.v.pica does.</small></p>
</div>
<canvas id="c" width="960" height="720"></canvas>
<script>
"use strict";
const S = @DATA@;
function b64(s){const b=atob(s),u=new Uint8Array(b.length);for(let i=0;i<b.length;i++)u[i]=b.charCodeAt(i);return u.buffer;}
const F = new Float32Array(b64(S.f32)), U = new Uint8Array(b64(S.u8)), WK = new Float32Array(b64(S.walk));
const cv = document.getElementById("c");
const gl = cv.getContext("webgl2", {antialias: true});
document.getElementById("info").textContent = "frame " + S.frame + (S.mode == 2 ? ", field" : ", battle") +
  "; s " + S.s.toFixed(2) + ", K " + S.k.toFixed(1) + ", zc " + S.zc.toFixed(3) + ", Dn " + S.dn + ", Df " + S.df +
  "; " + S.draws.length + " draws, " + S.textures.length + " textures, " + (WK.length / 36) + " walkmesh triangles" +
  "; camera fx " + S.cam.fx.toFixed(1) + (S.cam.approx ? " (version 1 scene: estimated)" : "");
const ORB = `uniform mat3 uR; uniform vec4 uI, uO; uniform vec2 uNF; uniform float uExag;
vec4 orbit(vec3 p){ vec3 d = p - uO.xyz; d.z *= uExag; vec3 q = uR * d; q.z += uO.w;
  return vec4(uI.x * q.x + uI.z * q.z, uI.y * q.y + uI.w * q.z, ((uNF.y + uNF.x) * q.z - 2.0 * uNF.x * uNF.y) / (uNF.y - uNF.x), q.z); }`;
const VS = `#version 300 es
in vec4 aP; in vec3 aT; in vec4 aC; in vec4 aS; in vec3 aV;
uniform int uMode, uMask; uniform float uEye, uS; uniform vec4 uK;
${ORB}
out vec3 vT; out vec4 vC; flat out int vSrc; out float vD;
void main(){
  int src = int(aS.x + 0.5);
  float d = aS.y > 0.5 ? 0.0 : clamp(uK.x * (aP.w - uK.y), -uK.z, uK.w);
  vT = aT; vC = aC; vSrc = src; vD = d;
  if (((uMask >> src) & 1) == 0) { gl_Position = vec4(3.0, 3.0, 3.0, 1.0); return; }
  if (uMode == 0) { gl_Position = orbit(aV); vT = abs(aT.x - 1.0) > 1e-6 ? aT / aT.x : aT * aV.z; }
  else { float x = aP.x + uEye * uS * d; gl_Position = vec4(x / 320.0 - 1.0, 1.0 - aP.y / 240.0, aP.z * 2.0 - 1.0, 1.0); }
}`;
const FS = `#version 300 es
precision highp float; precision highp int;
uniform sampler2D uTex; uniform int uTextured, uDecal, uAF, uAR, uMode; uniform vec3 uPal[8]; uniform vec4 uK;
in vec3 vT; in vec4 vC; flat in int vSrc; in float vD; out vec4 o;
bool cmp(int f, int a, int b){ return f==1?false: f==2?a<b: f==3?a==b: f==4?a<=b: f==5?a>b: f==6?a!=b: f==7?a>=b: true; }
void main(){
  vec4 c = vC;
  if (uTextured == 1) { vec4 t = texture(uTex, vT.yz / vT.x); c = vec4(uDecal == 1 ? t.rgb : t.rgb * vC.rgb, t.a * vC.a); }
  if (uAF > 0 && !cmp(uAF, int(c.a * 255.0 + 0.5), uAR)) discard;
  if (uMode == 3) { float t = clamp((vD + uK.z) / max(1e-6, uK.z + uK.w), 0.0, 1.0); c = vec4(uPal[vSrc] * (1.0 - 0.7 * t), 1.0); }
  o = c;
}`;
const LVS = `#version 300 es
in vec3 aP; in vec3 aV; uniform int uMode; uniform float uEye, uS; uniform vec4 uK;
${ORB}
void main(){ float d = clamp(uK.x * (aP.z - uK.y), -uK.z, uK.w);
  if (uMode == 0) gl_Position = orbit(aV);
  else gl_Position = vec4((aP.x + uEye * uS * d) / 320.0 - 1.0, 1.0 - aP.y / 240.0, 0.0, 1.0); }`;
const LFS = `#version 300 es
precision mediump float; uniform vec3 uCol; out vec4 o; void main(){ o = vec4(uCol, 1.0); }`;
function prog(v, f){
  const p = gl.createProgram();
  for (const [t, s] of [[gl.VERTEX_SHADER, v], [gl.FRAGMENT_SHADER, f]]) {
    const sh = gl.createShader(t); gl.shaderSource(sh, s); gl.compileShader(sh);
    if (!gl.getShaderParameter(sh, gl.COMPILE_STATUS)) throw gl.getShaderInfoLog(sh);
    gl.attachShader(p, sh);
  }
  gl.linkProgram(p); if (!gl.getProgramParameter(p, gl.LINK_STATUS)) throw gl.getProgramInfoLog(p);
  const u = {}; const n = gl.getProgramParameter(p, gl.ACTIVE_UNIFORMS);
  for (let i = 0; i < n; i++) { const a = gl.getActiveUniform(p, i); u[a.name.replace("[0]", "")] = gl.getUniformLocation(p, a.name); }
  return {p, u};
}
const P = prog(VS, FS), L = prog(LVS, LFS);
const vao = gl.createVertexArray(); gl.bindVertexArray(vao);
const fb = gl.createBuffer(); gl.bindBuffer(gl.ARRAY_BUFFER, fb); gl.bufferData(gl.ARRAY_BUFFER, F, gl.STATIC_DRAW);
for (const [n, sz, off] of [["aP", 4, 0], ["aT", 3, 16], ["aV", 3, 28]]) { const l = gl.getAttribLocation(P.p, n); gl.enableVertexAttribArray(l); gl.vertexAttribPointer(l, sz, gl.FLOAT, false, 40, off); }
const ub = gl.createBuffer(); gl.bindBuffer(gl.ARRAY_BUFFER, ub); gl.bufferData(gl.ARRAY_BUFFER, U, gl.STATIC_DRAW);
{ let l = gl.getAttribLocation(P.p, "aC"); gl.enableVertexAttribArray(l); gl.vertexAttribPointer(l, 4, gl.UNSIGNED_BYTE, true, 8, 0);
  l = gl.getAttribLocation(P.p, "aS"); gl.enableVertexAttribArray(l); gl.vertexAttribPointer(l, 4, gl.UNSIGNED_BYTE, false, 8, 4); }
const lvao = gl.createVertexArray(); gl.bindVertexArray(lvao);
const lb = gl.createBuffer(); gl.bindBuffer(gl.ARRAY_BUFFER, lb); gl.bufferData(gl.ARRAY_BUFFER, WK, gl.STATIC_DRAW);
for (const [n, off] of [["aP", 0], ["aV", 12]]) { const l = gl.getAttribLocation(L.p, n); gl.enableVertexAttribArray(l); gl.vertexAttribPointer(l, 3, gl.FLOAT, false, 24, off); }
const tex = S.textures.map(() => null);
S.textures.forEach((src, i) => { const im = new Image(); im.onload = () => {
  const t = gl.createTexture(); gl.bindTexture(gl.TEXTURE_2D, t);
  gl.pixelStorei(gl.UNPACK_FLIP_Y_WEBGL, false); gl.pixelStorei(gl.UNPACK_PREMULTIPLY_ALPHA_WEBGL, false);
  gl.texImage2D(gl.TEXTURE_2D, 0, gl.RGBA, gl.RGBA, gl.UNSIGNED_BYTE, im);
  const pot = (im.width & (im.width - 1)) == 0 && (im.height & (im.height - 1)) == 0;
  gl.texParameteri(gl.TEXTURE_2D, gl.TEXTURE_WRAP_S, pot ? gl.REPEAT : gl.CLAMP_TO_EDGE);
  gl.texParameteri(gl.TEXTURE_2D, gl.TEXTURE_WRAP_T, pot ? gl.REPEAT : gl.CLAMP_TO_EDGE);
  tex[i] = t; draw(); }; im.src = src; });
// layers: a bit per source, bit 8 the walkmesh wireframe
let mask = 0x1FF & ~(1 << 6);
const groups = {game: [[0], [1], [3], [8]], ours: [[4], [2], [7]], flat: [[5], [6]]};
for (const g in groups) for (const [b] of groups[g]) {
  const nm = b == 8 ? "walkmesh wireframe (projected triangles)" : S.sources[b][0];
  const c = b == 8 ? S.walkColour : S.sources[b][1];
  const el = document.createElement("label");
  el.innerHTML = `<input type="checkbox" ${mask >> b & 1 ? "checked" : ""}> <span class="sw" style="background:rgb(${c})"></span>${nm}`;
  el.firstChild.onchange = e => { mask = e.target.checked ? mask | 1 << b : mask & ~(1 << b); draw(); };
  document.getElementById(g).appendChild(el);
}
const BF = [0, gl.ZERO, gl.ONE, gl.SRC_COLOR, gl.ONE_MINUS_SRC_COLOR, gl.SRC_ALPHA, gl.ONE_MINUS_SRC_ALPHA, gl.DST_ALPHA,
  gl.ONE_MINUS_DST_ALPHA, gl.DST_COLOR, gl.ONE_MINUS_DST_COLOR, gl.SRC_ALPHA_SATURATE];
const ZF = [gl.ALWAYS, gl.NEVER, gl.LESS, gl.EQUAL, gl.LEQUAL, gl.GREATER, gl.NOTEQUAL, gl.GEQUAL, gl.ALWAYS];
// the orbit camera: it turns about the point (px, py, zp) of the game camera's view space, zp the pivot depth, from
// dist * zp away; at the reset (yaw = pitch = 0, dist = 1) it is the game's camera, the game's own picture
let cam = {yaw: 0, pitch: 0, dist: 1, px: 0, py: 0};
function reset(){ cam = {yaw: 0, pitch: 0, dist: 1, px: 0, py: 0}; }
function orbitU(p){
  const exag = +document.getElementById("exag").value / 100, D = S.zp * cam.dist;
  const c = Math.cos(cam.yaw), s = Math.sin(cam.yaw), cp = Math.cos(cam.pitch), sp = Math.sin(cam.pitch);
  gl.uniformMatrix3fv(p.u.uR, false, new Float32Array([c, sp * s, cp * s, 0, cp, -sp, -s, sp * c, cp * c]));
  gl.uniform4f(p.u.uI, S.cam.fx / (S.w / 2), S.cam.fy / (S.h / 2), (S.cam.cx - S.w / 2) / (S.w / 2), (S.h / 2 - S.cam.cy) / (S.h / 2));
  gl.uniform4f(p.u.uO, cam.px, cam.py, S.zp, D); gl.uniform2f(p.u.uNF, 0.01 * D, 2 * (S.zmax * Math.max(1, exag) + D));
  gl.uniform1f(p.u.uExag, exag);
}
function pass(mode, eye){
  const s = +document.getElementById("s").value / 100;
  const es = mode == 0 ? 0 : s * (mode == 3 ? 0 : 1);
  gl.useProgram(P.p); gl.bindVertexArray(vao);
  gl.uniform1i(P.u.uMode, mode); gl.uniform1i(P.u.uMask, mask); gl.uniform1f(P.u.uEye, eye); gl.uniform1f(P.u.uS, es);
  orbitU(P); gl.uniform4f(P.u.uK, S.k, S.zc, S.dn, S.df);
  gl.uniform3fv(P.u.uPal, S.sources.flatMap(x => x[1].map(v => v / 255)));
  gl.enable(gl.DEPTH_TEST); gl.disable(gl.CULL_FACE);
  const vp = gl.getParameter(gl.VIEWPORT);
  for (const [first, count, ti, kind, layer, zt, zw, zf, bl, sb, db, af, ar, decal, lin, cl] of S.draws) {
    if (mode != 1 && (kind == 1 || kind == 2)) continue;           // clears: the eyes only
    if (mode == 3 && bl) continue;                                   // the depth map: opaque draws only
    if (mode == 0) { gl.depthFunc(gl.LEQUAL); gl.depthMask(!bl); gl.disable(gl.SCISSOR_TEST); }
    else { gl.depthFunc(zt ? ZF[zf] : gl.ALWAYS); gl.depthMask(!!zw);      // the viewport: a screen scissor
      const sx = vp[2] / S.w, sy = vp[3] / S.h; gl.enable(gl.SCISSOR_TEST);
      gl.scissor(vp[0] + Math.round(cl[0] * sx), vp[1] + Math.round((S.h - cl[3]) * sy), Math.round((cl[2] - cl[0]) * sx), Math.round((cl[3] - cl[1]) * sy)); }
    if (bl) {
      gl.enable(gl.BLEND);
      if (sb == 4 && db == 2) { gl.blendEquation(gl.FUNC_REVERSE_SUBTRACT); gl.blendFunc(gl.ONE, gl.ONE); }
      else { gl.blendEquation(gl.FUNC_ADD);
        if (sb == 12) gl.blendFunc(gl.SRC_ALPHA, gl.ONE_MINUS_SRC_ALPHA); else if (sb == 13) gl.blendFunc(gl.ONE_MINUS_SRC_ALPHA, gl.SRC_ALPHA);
        else gl.blendFunc(BF[sb] || gl.ONE, BF[db] || gl.ZERO); }
    } else gl.disable(gl.BLEND);
    const t = ti >= 0 ? tex[ti] : null;
    if (ti >= 0 && !t) continue;                                     // texture still loading
    gl.uniform1i(P.u.uTextured, t ? 1 : 0); gl.uniform1i(P.u.uDecal, decal);
    gl.uniform1i(P.u.uAF, af); gl.uniform1i(P.u.uAR, ar);
    if (t) { gl.bindTexture(gl.TEXTURE_2D, t); const f = lin ? gl.LINEAR : gl.NEAREST;
      gl.texParameteri(gl.TEXTURE_2D, gl.TEXTURE_MIN_FILTER, f); gl.texParameteri(gl.TEXTURE_2D, gl.TEXTURE_MAG_FILTER, f); }
    gl.drawArrays(gl.TRIANGLES, first, count);
  }
  gl.disable(gl.BLEND); gl.disable(gl.SCISSOR_TEST); gl.depthMask(true);
  if (mask >> 8 & 1 && WK.length) {
    gl.useProgram(L.p); gl.bindVertexArray(lvao); gl.disable(gl.DEPTH_TEST);
    gl.uniform1i(L.u.uMode, mode); gl.uniform1f(L.u.uEye, eye); gl.uniform1f(L.u.uS, es); orbitU(L);
    gl.uniform4f(L.u.uK, S.k, S.zc, S.dn, S.df);
    gl.uniform3fv(L.u.uCol, S.walkColour.map(v => v / 255)); gl.drawArrays(gl.LINES, 0, WK.length / 6);
  }
}
function draw(){
  const m = document.querySelector("input[name=mode]:checked").value;
  document.getElementById("exagv").textContent = (document.getElementById("exag").value / 100).toFixed(2) + "x";
  document.getElementById("sv").textContent = (document.getElementById("s").value / 100).toFixed(2);
  const W = m == "sbs" ? 1280 : 960, H = m == "sbs" ? 480 : 720;
  if (cv.width != W || cv.height != H) { cv.width = W; cv.height = H; }
  gl.colorMask(true, true, true, true); gl.clearColor(0, 0, 0, 1); gl.clearDepth(1);
  gl.viewport(0, 0, W, H); gl.clear(gl.COLOR_BUFFER_BIT | gl.DEPTH_BUFFER_BIT);
  if (m == "orbit") pass(0, 0);
  else if (m == "depth") pass(3, 0);
  else if (m == "sbs") { gl.viewport(0, 0, 640, 480); pass(1, -1); gl.clear(gl.DEPTH_BUFFER_BIT); gl.viewport(640, 0, 640, 480); pass(1, 1); }
  else { gl.colorMask(true, false, false, true); pass(1, -1); gl.clear(gl.DEPTH_BUFFER_BIT);
         gl.colorMask(false, true, true, true); pass(1, 1); gl.colorMask(true, true, true, true); }
}
document.getElementById("s").value = Math.round(S.s * 100);
for (const e of document.querySelectorAll("input")) e.addEventListener("input", draw);
let drag = null;
cv.addEventListener("contextmenu", e => e.preventDefault());
cv.addEventListener("mousedown", e => { drag = {x: e.clientX, y: e.clientY, pan: e.button == 2 || e.shiftKey}; });
window.addEventListener("mouseup", () => { drag = null; });
window.addEventListener("mousemove", e => { if (!drag) return; const dx = e.clientX - drag.x, dy = e.clientY - drag.y;
  drag.x = e.clientX; drag.y = e.clientY;
  if (drag.pan) { const k = S.zp * cam.dist / S.cam.fy * S.h / cv.height; cam.px -= dx * k; cam.py += dy * k; }
  else { cam.yaw += dx * 0.005; cam.pitch = Math.max(-1.5, Math.min(1.5, cam.pitch + dy * 0.005)); }
  draw(); });
cv.addEventListener("wheel", e => { e.preventDefault(); cam.dist *= Math.exp(e.deltaY * 0.001); draw(); }, {passive: false});
cv.addEventListener("dblclick", () => { reset(); draw(); });
draw();
</script></body></html>
"""


# --- the tool ----------------------------------------------------------------------------------------------------
def scenes_in(run):
    if os.path.isfile(run):
        return [run]
    d = os.path.join(run, "stereo")
    d = d if os.path.isdir(d) else run
    return sorted(os.path.join(d, f) for f in os.listdir(d) if f.endswith("-scene.bin"))


def repo_root():
    here = os.path.dirname(os.path.abspath(__file__))
    r = subprocess.run(["git", "-C", here, "rev-parse", "--show-toplevel"], capture_output=True, text=True)
    return os.path.realpath(r.stdout.strip()) if r.returncode == 0 else os.path.realpath(os.path.join(here, ".."))


def convert(path, out, run_name, quiet=False, check_eye=True):
    sc = parse(path)
    if os.path.realpath(out).startswith(repo_root() + os.sep):
        raise SystemExit("scene_viewer: %s is inside the repository; the viewer holds game art, write it elsewhere"
                         % out)
    os.makedirs(out, exist_ok=True)
    tris = triangles(sc)
    cam = camera(sc)
    vt = view_space(sc, cam, tris)
    title = "%s frame %d" % (run_name, sc["frame"])
    with open(os.path.join(out, "index.html"), "w") as f:
        f.write(page(sc, tris, title, cam, vt))
    counts = [0] * len(SOURCES)
    for dt in tris:
        for src, _ in dt:
            counts[src] += 1
    w, h = sc["w"] // 2, sc["h"] // 2  # the 3DS's own game area
    L = render(sc, tris, ("eye", -1), w, h)
    R = render(sc, tris, ("eye", 1), w, h)
    write_png(os.path.join(out, "side_by_side.png"), 2 * w, h,
              b"".join(L[y * w * 3:(y + 1) * w * 3] + R[y * w * 3:(y + 1) * w * 3] for y in range(h)))
    ana = bytearray(L)
    ana[1::3], ana[2::3] = R[1::3], R[2::3]
    write_png(os.path.join(out, "anaglyph.png"), w, h, ana)
    write_png(os.path.join(out, "depth_map.png"), sc["w"], sc["h"], render(sc, tris, ("depth",), sc["w"], sc["h"]))
    ow, oh = 640, 480
    write_png(os.path.join(out, "oblique.png"), ow, oh,
              render(sc, tris, ("oblique", math.radians(35), math.radians(20), 1.0, 1.6), ow, oh, cam=cam, vt=vt))
    chk = checks(sc, cam, tris, view_space(sc, cam, tris, shown=False))  # the geometry checks use the raw depth
    msg = ["scene_viewer: %s -> %s" % (path, os.path.join(out, "index.html")),
           "  frame %d, %s; s %.2f K %.1f zc %.3f Dn %.1f Df %.1f; %d draws, %d textures, %d walkmesh triangles"
           % (sc["frame"], "field" if sc["mode"] == 2 else "battle", sc["s"], sc["k"], sc["zc"], sc["dn"], sc["df"],
              len(sc["draws"]), len(sc["textures"]), len(sc["walk"])),
           "  triangles by source: " + ", ".join("%s %d" % (SOURCES[i][0], c) for i, c in enumerate(counts) if c)]
    msg += check_lines(chk)
    for side, img in (("L", L), ("R", R)):
        eye = os.path.join(os.path.dirname(path), "%06d-%s.bin" % (sc["frame"], side))
        if not (check_eye and os.path.isfile(eye)):
            continue
        ref = read_eye(eye, w, h)
        diff = sum(abs(a - b) for a, b in zip(ref, img)) / float(len(ref))
        close = sum(1 for i in range(0, len(ref), 3) if max(abs(ref[i + c] - img[i + c]) for c in range(3)) <= 24)
        msg.append("  %s eye rendered from the scene against the captured eye (%s): mean |diff| %.1f levels, %.1f%% of"
                   " pixels within 24 levels" % ("left" if side == "L" else "right", os.path.basename(eye), diff,
                                                 100.0 * close / (w * h)))
    if not quiet:
        print("\n".join(msg))
    convert.last_checks = chk
    return sc, counts


def camera_selftest(check, tmp):
    """The unprojection on a synthetic version 2 scene with a known camera (a Direct3D perspective, fx = fy = 400,
    cx 330, cy 236, near 10, far 10000): two identical boxes (60 wide, 180 tall) at Z 500 and 1500, a tile at Z 2000,
    and a walkmesh square seen through a rotated, moved field camera."""
    fx, fy, cx, cy, n, f = 400.0, 400.0, 330.0, 236.0, 10.0, 10000.0
    A, B = f / (f - n), -n * f / (f - n)
    pv = [fx, 0, 0, 0, 0, -fy, 0, 0, cx, cy, A, 1, 0, 0, B, 0]
    cam0 = dict(pv=pv, inv=mat_inv(pv))

    def v(p, src, w1=False, u=0.0, vv=0.0):
        c = vec_mat((p[0], p[1], p[2], 1.0), pv)
        return (c[0] / c[3], c[1] / c[3], c[2] / c[3], c[2] / c[3], 1.0 if w1 else c[3], u, vv, 255, 255, 255, 255,
                src, 0, 0, 0)
    draws, boxes = [], []
    for x0, z in ((-100.0, 500.0), (150.0, 1500.0)):
        pts = [(x0 + dx, dy, z + dz) for dz in (0.0, 40.0) for dy in (-90.0, 90.0) for dx in (0.0, 60.0)]
        boxes.append(pts)
        draws.append(dict(kind=0, layer=0, zTest=1, zWrite=1, zFunc=4, verts=[v(q, SRC_MODEL) for q in pts],
                          idx=[0, 1, 2, 2, 1, 3, 4, 5, 6, 6, 5, 7, 0, 1, 4, 4, 1, 5]))
    tile = [(x, y, 2000.0) for y in (-300.0, 300.0) for x in (-400.0, 400.0)]
    draws.append(dict(kind=0, layer=0, zTest=1, zWrite=1, zFunc=4, verts=[v(q, SRC_TILE, True) for q in tile],
                      idx=[0, 1, 2, 2, 1, 3]))
    ang = math.radians(30)  # the field camera: field (x, y, z) -> view, a turn about x and a move
    mv = [1, 0, 0, 0, 0, math.cos(ang), math.sin(ang), 0, 0, -math.sin(ang), math.cos(ang), 0, 20, 150, 1200, 1]
    built = mat_mul(mv, pv)
    field = [(-200.0, 0.0, -200.0, 200.0, 0.0, -200.0, -200.0, 0.0, 200.0),
             (200.0, 0.0, -200.0, 200.0, 0.0, 200.0, -200.0, 0.0, 200.0)]
    walk = []
    for t in field:
        c = []
        for k in range(3):
            q = vec_mat((t[3 * k], t[3 * k + 1], t[3 * k + 2], 1.0), built)
            c += [q[0] / q[3], q[1] / q[3], q[2] / q[3]]
        walk.append(tuple(c))
    sc = dict(version=2, frame=7, mode=2, w=640, h=480, s=1.0, k=60.0, zc=0.99, dn=0.0, df=4.0, slider=100,
              textures=[], walk=walk, draws=draws, pv=pv, built=built, field_walk=field)
    path = os.path.join(tmp, "000007-scene.bin")
    write_scene(path, sc)
    back = parse(path)
    check("camera: version 2 round trip (pv, built, the field-space walkmesh)", back["version"] == 2 and all(
        abs(a - b) <= 1e-4 * (1 + abs(b)) for a, b in zip(back["pv"] + back["built"], pv + built)) and
        len(back["field_walk"]) == 2 and abs(back["field_walk"][1][3] - 200.0) < 1e-6)
    v1 = dict(sc, version=1)
    write_scene(os.path.join(tmp, "v1.bin"), v1)
    old = parse(os.path.join(tmp, "v1.bin"))
    check("camera: a version 1 scene still reads (no camera: estimated)", old["version"] == 1 and old["pv"] is None
          and camera(old)["approx"])
    cam = camera(back)
    check("camera: the intrinsics read from pv", abs(cam["fx"] - fx) < 1e-3 and abs(cam["fy"] - fy) < 1e-3 and
          abs(cam["cx"] - cx) < 1e-3 and abs(cam["cy"] - cy) < 1e-3 and not cam["approx"])
    got = [unproject(cam, q[0], q[1], q[2]) for q in back["draws"][0]["verts"]]
    check("unproject: a model's vertices come back to their view-space points (within 1e-3 of the depth)", all(
        g and max(abs(a - b) for a, b in zip(g, t)) < 1e-3 * t[2] for g, t in zip(got, boxes[0])))
    tz = [unproject(cam, q[0], q[1], q[2])[2] for q in back["draws"][2]["verts"]]
    check("unproject: a w = 1 tile's z/w inverts to its depth (Z 2000)", all(abs(z - 2000.0) < 2.0 for z in tz))
    tris = triangles(back)
    vt = view_space(back, cam, tris, shown=False)
    r = checks(back, cam, tris, vt, min_verts=8)
    check("checks: reprojection from the camera under 0.5 px (%.2e px)" % r["reproj_px"],
          r["reproj_px"] < 0.5 and r["reproj_n"] > 0 and r["clamped"] == 0)
    check("checks: the models' clip w is their view depth (%.1e)" % r["model_w_rel_max"], r["model_w_rel_max"] < 1e-4)
    check("checks: the walkmesh against its field geometry through the camera (%.2e px, %.2e of the depth)" % (
        r["walk_px"], r["walk_rel"]), r["walk_n"] == 6 and r["walk_px"] < 0.01 and r["walk_rel"] < 1e-4 and
        r["walk_affine"] < 1e-5)
    ob = r.get("objects", [])
    check("checks: the two boxes keep their proportions at Z 500 and 1500 (180 x 60, screen heights 3:1)",
          len(ob) == 2 and all(abs(o["view_h"] - 180.0) < 0.5 and abs(o["view_w"] - 60.0) < 0.5 for o in ob) and
          abs(ob[0]["screen_h"] / ob[1]["screen_h"] - 3.0) < 0.2)
    zp = pivot_depth(back, tris, vt)
    orb = orbit_fn(back, cam, zp, 0.0, 0.0, 1.0, 640, 480)
    q = [orb(p) for p in got]
    check("orbit: at yaw = pitch = 0 the orbit camera is the game's (the screen positions again)", all(
        abs(a[0] - b[0]) < 1e-3 and abs(a[1] - b[1]) < 1e-3 for a, b in zip(q, back["draws"][0]["verts"])))


def selftest():
    """A tiny synthetic scene (no game data): parse round trip, the triangle source rule, the eye shift, the page."""
    fails = []

    def check(name, ok):
        print(("ok    " if ok else "FAIL  ") + name)
        if not ok:
            fails.append(name)
    k, zc, df = 4.0 / (0.995 - 0.935), 0.935, 4.0
    tex = (2, 2, bytes([255, 0, 0, 255, 0, 255, 0, 255, 0, 0, 255, 255, 255, 255, 255, 0]))

    def v(x, y, zw, par, src, w=1.0, u=0.0, vv=0.0, col=(255, 255, 255, 255)):
        return (x, y, zw, par, w, u, vv) + tuple(col) + (src, 0, 0, 0)
    quad = [0, 1, 2, 2, 1, 3]
    sc = dict(frame=42, mode=2, w=640, h=480, s=1.0, k=k, zc=zc, dn=0.0, df=df, slider=100, textures=[tex], walk=[
        (100.0, 300.0, 0.95, 500.0, 300.0, 0.95, 300.0, 470.0, 0.96)], draws=[
        dict(kind=1, layer=1, zWrite=1, verts=[v(0, 0, 1, 1, SRC_CLEAR, col=(0, 0, 0, 255)),
                                               v(640, 0, 1, 1, SRC_CLEAR, col=(0, 0, 0, 255)),
                                               v(0, 480, 1, 1, SRC_CLEAR, col=(0, 0, 0, 255)),
                                               v(640, 480, 1, 1, SRC_CLEAR, col=(0, 0, 0, 255))], idx=quad),
        # the base layer: a backdrop quad (top), a quad on the walkmesh, a quad half on the extension
        dict(kind=0, layer=0, zTest=1, zWrite=1, zFunc=4, verts=[
            v(0, 0, 0.9997, 0.9997, SRC_BACKDROP, col=(0, 0, 255, 255)), v(640, 0, 0.9997, 0.9997, SRC_BACKDROP, col=(0, 0, 255, 255)),
            v(0, 200, 0.9997, 0.9997, SRC_BACKDROP, col=(0, 0, 255, 255)), v(640, 200, 0.9997, 0.9997, SRC_BACKDROP, col=(0, 0, 255, 255)),
            v(0, 200, 0.9997, 0.95, SRC_WALK, col=(0, 255, 0, 255)), v(640, 200, 0.9997, 0.95, SRC_WALK, col=(0, 255, 0, 255)),
            v(0, 480, 0.9997, 0.94, SRC_EXT, col=(0, 255, 0, 255)), v(640, 480, 0.9997, 0.94, SRC_EXT, col=(0, 255, 0, 255))],
            idx=quad + [i + 4 for i in quad]),
        # a textured model triangle (w = 2: projected), colour-keyed texel 3 is transparent
        dict(kind=0, layer=0, zTest=1, zWrite=1, zFunc=4, texBlend=2, colorKey=1, tex=0, verts=[
            v(150, 100, 0.94, 0.94, SRC_MODEL, w=2.0, u=0.0, vv=0.0), v(250, 100, 0.94, 0.94, SRC_MODEL, w=2.0, u=0.99, vv=0.0),
            v(150, 180, 0.94, 0.94, SRC_MODEL, w=2.0, u=0.0, vv=0.99)], idx=[0, 1, 2]),
        # a flat UI quad
        dict(kind=0, layer=1, verts=[v(560, 400, 0.0, 0.0, SRC_FLAT), v(620, 400, 0.0, 0.0, SRC_FLAT),
                                     v(560, 460, 0.0, 0.0, SRC_FLAT), v(620, 460, 0.0, 0.0, SRC_FLAT)], idx=quad),
    ])
    tmp = tempfile.mkdtemp(prefix="scene_viewer_selftest_")
    p = os.path.join(tmp, "000042-scene.bin")
    write_scene(p, sc)
    back = parse(p)
    check("parse: the header, textures, draws and walkmesh round trip",
          back["frame"] == 42 and back["textures"][0][2] == tex[2] and len(back["draws"]) == 4 and
          back["draws"][2]["verts"][1][5] > 0.98 and len(back["walk"]) == 1 and abs(back["k"] - k) < 1e-3)
    check("tri_source: a triangle with an extension corner counts as the extension",
          tri_source([SRC_WALK, SRC_WALK, SRC_EXT]) == SRC_EXT and tri_source([SRC_WALK] * 3) == SRC_WALK and
          tri_source([SRC_WALK, SRC_BACKDROP, SRC_WALK]) == SRC_BACKDROP)
    tris = triangles(back)
    check("dc: the backdrop at +Df, the walkmesh at K*(z - zc), the flat layer at 0",
          abs(tris[1][0][1][0][11] - df) < 1e-6 and abs(tris[1][2][1][0][11] - k * (0.95 - zc)) < 1e-4 and
          tris[3][0][1][0][11] == 0.0)
    out = os.path.join(tmp, "view")
    _, counts = convert(p, out, "selftest", quiet=True)
    names = ["index.html", "anaglyph.png", "side_by_side.png", "depth_map.png", "oblique.png"]
    check("convert: the page and four PNG previews", all(os.path.isfile(os.path.join(out, n)) for n in names) and all(
        open(os.path.join(out, n), "rb").read(8) == b"\x89PNG\r\n\x1a\n" for n in names[1:]))
    html = open(os.path.join(out, "index.html")).read()
    check("page: self-contained (no external script, link or fetch), textures as data URIs",
          "data:image/png;base64," in html and "<script src" not in html and "http" not in html.lower()
          and "fetch(" not in html and "webgl2" in html)
    check("counts: triangles per source", counts[SRC_BACKDROP] == 2 and counts[SRC_EXT] == 2 and
          counts[SRC_MODEL] == 1 and counts[SRC_FLAT] == 2 and counts[SRC_CLEAR] == 2)
    # The eye shift: the backdrop (blue, top) moves by s*Df game px per eye, 2 px apart at 320x240 per side.
    w, h = 320, 240
    Lr, Rr = render(back, tris, ("eye", -1), w, h), render(back, tris, ("eye", 1), w, h)

    def first_blue(img, y):
        return next(x for x in range(w) if img[(y * w + x) * 3 + 2] > 128 and img[(y * w + x) * 3 + 1] < 128)

    def last_blue(img, y):
        return max(x for x in range(w) if img[(y * w + x) * 3 + 2] > 128 and img[(y * w + x) * 3 + 1] < 128)
    check("render: the backdrop moves left in the left eye and right in the right eye by s*Df game px",
          first_blue(Lr, 10) == 0 and last_blue(Lr, 10) == w - 1 - 2 and first_blue(Rr, 10) == 2)
    ui = (420 // 2 * w + 580 // 2) * 3
    check("render: the flat UI quad sits at the same pixel in both eyes", Lr[ui:ui + 3] == Rr[ui:ui + 3] == b"\xff\xff\xff")
    D = render(back, tris, ("depth",), 640, 480)
    near, far = D[(300 * 640 + 20) * 3 + 1], D[(5 * 640 + 20) * 3 + 2]
    check("depth map: coloured by source (the floor extension cyan, the backdrop blue)", near > 100 and far > 50 and
          D[(300 * 640 + 20) * 3] < near)
    camera_selftest(check, tmp)
    shutil.rmtree(tmp, ignore_errors=True)
    print("scene_viewer --selftest: %s" % ("all passed" if not fails else "%d failed" % len(fails)))
    return 1 if fails else 0


def main(argv):
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("run", nargs="?", help="a run folder (its stereo/<frame>-scene.bin) or one scene file")
    ap.add_argument("--frame", type=int, help="the scene's frame (default: the last one)")
    ap.add_argument("--out", help="output folder (default ~/.local/share/ff7-3ds/viewer/<run>-<frame>)")
    ap.add_argument("--list", action="store_true", help="list the run's scenes and stop")
    ap.add_argument("--selftest", action="store_true")
    a = ap.parse_args(argv)
    if a.selftest:
        return selftest()
    if not a.run:
        ap.error("RUN is required")
    files = scenes_in(a.run)
    if not files:
        print("scene_viewer: no *-scene.bin in %s (a GFX_TRACE build with SceneDump and StereoDump)" % a.run)
        return 2
    if a.list:
        for f in files:
            h = HEADER.unpack_from(open(f, "rb").read(HEADER.size))
            print("%s  frame %d  %s  %d textures  %d draws  %d walkmesh triangles" % (
                os.path.basename(f), h[2], "field" if h[3] == 2 else "battle", h[11], h[12], h[13]))
        return 0
    pick = [f for f in files if a.frame is None or os.path.basename(f) == "%06d-scene.bin" % a.frame]
    if not pick:
        print("scene_viewer: no scene of frame %s in %s" % (a.frame, a.run))
        return 2
    path = pick[-1]
    run_name = os.path.basename(os.path.normpath(a.run if os.path.isdir(a.run) else os.path.dirname(
        os.path.dirname(os.path.abspath(a.run)))))
    frame = HEADER.unpack_from(open(path, "rb").read(HEADER.size))[2]
    out = a.out or os.path.join(os.path.expanduser("~/.local/share/ff7-3ds/viewer"), "%s-%d" % (run_name, frame))
    convert(path, out, run_name)
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
