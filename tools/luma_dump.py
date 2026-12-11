#!/usr/bin/env python3
"""Decodes a Luma3DS ARM11 crash dump (/luma/dumps/arm11/crash_dump_*.dmp) and says whose crash it is.

    luma_dump.py <dump.dmp> [--elf ff7-3ds.elf]

Prints the crashed process (our game, the HOME Menu or another system process), the exception with its cause
(svcBreak panic or assertion, kernel panic, fault status, faulting address), the registers and the code words before
the PC. For our own process, given the matching ELF, it maps pc, lr and the stack words that point into our code to
functions and source lines (host addr2line reads ARM ELFs). For another process it does NOT: our symbols mean
nothing in its address space.

Exit status: 0 our process, 3 a system process, 2 not a Luma dump.

The format (header, register order, the code dump ending at the PC, the svcBreak and fault-status tables) follows
TuxSH's luma3ds_exception_dump_parser (MIT, https://github.com/LumaTeam/luma3ds_exception_dump_parser).
"""
import argparse
import os
import re
import struct
import subprocess
import sys

OUR_TITLE = 0x000400000F7F7300  # config/ff7-3ds.rsf UniqueId 0xF7F73
OUR_NAME = "FF7-3DS"
HOME_MENU = {0x0004003000008202: "HOME Menu (JPN)", 0x0004003000008F02: "HOME Menu (USA)",
             0x0004003000009802: "HOME Menu (EUR)", 0x000400300000A102: "HOME Menu (CHN)",
             0x000400300000A902: "HOME Menu (KOR)", 0x000400300000B102: "HOME Menu (TWN)"}
EXC = ("FIQ", "undefined instruction", "prefetch abort", "data abort")
REGS = tuple("r%d" % i for i in range(13)) + ("sp", "lr", "pc", "cpsr", "dfsr", "ifsr", "far", "fpexc", "fpinst", "fpinst2")
SVC_BREAK = ("svcBreak: panic", "svcBreak: assertion failed", "svcBreak: user-related")
FAULT = {0b1: "alignment", 0b100: "instruction cache maintenance", 0b1100: "external abort on translation (L1)",
         0b1110: "external abort on translation (L2)", 0b101: "translation (section): unmapped",
         0b111: "translation (page): unmapped", 0b11: "access bit (section)", 0b110: "access bit (page)",
         0b1001: "domain (section)", 0b1011: "domain (page)", 0b1101: "permission (section)",
         0b1111: "permission (page)", 0b1000: "precise external abort", 0b10110: "imprecise external abort",
         0b10: "debug event"}


def parse(data):
    if len(data) < 40 or struct.unpack_from("<2I", data) != (0xDEADC0DE, 0xDEADCAFE):
        return None
    version, proc, etype, _total, nreg, ncode, nstack, nadd = struct.unpack_from("<8I", data, 8)
    nreg //= 4
    regs = struct.unpack_from("<%dI" % nreg, data, 40)
    o = 40 + 4 * nreg
    code, stack, add = data[o:o + ncode], data[o + ncode:o + ncode + nstack], data[o + ncode + nstack:o + ncode + nstack + nadd]
    name, title = "", None
    if (proc & 0xFFFF) == 11 and len(add) >= 16:
        name = add[:8].split(b"\0")[0].decode("ascii", "replace")
        title = struct.unpack_from("<Q", add, 8)[0]
    return {"version": version, "processor": proc & 0xFFFF, "core": proc >> 16, "type": etype, "regs": dict(zip(REGS, regs)),
            "code": code, "stack": stack, "name": name, "title": title}


def cause(d):
    r = d["regs"]
    thumb = bool(r.get("cpsr", 0) & 0x20)
    if d["type"] == 2 and not thumb and len(d["code"]) >= 4:
        last = struct.unpack_from("<I", d["code"], len(d["code"]) - 4)[0]
        if last == 0xE12FFF7E:
            return "kernel panic"
        if last == 0xEF00003C:
            return SVC_BREAK[r["r0"]] if r["r0"] < 3 else "svcBreak"
    if d["type"] == 2 and thumb and len(d["code"]) >= 2 and struct.unpack_from("<H", d["code"], len(d["code"]) - 2)[0] == 0xDF3C:
        return SVC_BREAK[r["r0"]] if r["r0"] < 3 else "svcBreak"
    if d["type"] >= 2 and d["processor"] == 11:
        fsr = r["ifsr"] if d["type"] == 2 else r["dfsr"]
        status = FAULT.get((fsr & 0xF) | ((fsr >> 6) & 0x10), "unknown fault status %x" % fsr)
        if d["type"] == 3:
            return "%s, %s at %08x" % (status, "write" if r["dfsr"] & (1 << 11) else "read", r["far"])
        return status
    if d["type"] < 2 and r.get("fpexc", 0) & 0x80000000:
        return "VFP exception"
    return ""


def symbolize(elf, addrs):
    try:
        out = subprocess.run(["addr2line", "-f", "-C", "-p", "-e", elf] + ["0x%x" % a for a in addrs],
                             capture_output=True, text=True, timeout=60).stdout.splitlines()
    except (OSError, subprocess.SubprocessError):
        return {}
    # build paths are absolute (worktree, container); keep them from game/, port/ or tools/ on
    return {a: re.sub(r"\S*?/((?:game|port|tools)/)", r"\1", line) for a, line in zip(addrs, out)}


def main(argv):
    ap = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    ap.add_argument("dump")
    ap.add_argument("--elf", help="the ELF of the build that crashed (symbols for our own process)")
    a = ap.parse_args(argv[1:])
    d = parse(open(a.dump, "rb").read())
    if d is None:
        print("luma_dump: %s is not a Luma3DS crash dump" % a.dump)
        return 2
    ours = d["title"] == OUR_TITLE or d["name"] == OUR_NAME
    who = "OUR GAME" if ours else HOME_MENU.get(d["title"], "system process")
    print("process:   %s (title %016x): %s" % (d["name"] or "?", d["title"] or 0, who))
    print("exception: %s on core %d%s" % (EXC[d["type"]] if d["type"] < 4 else "type %d" % d["type"], d["core"],
                                          (": " + cause(d)) if cause(d) else ""))
    r = d["regs"]
    names = [n for n in REGS if n in r]
    for i in range(0, len(names), 4):
        print("  " + "  ".join("%-4s %08x" % (n, r[n]) for n in names[i:i + 4]))
    code = d["code"]
    base = r["pc"] - len(code) + (2 if r["cpsr"] & 0x20 else 4)
    print("code before pc (last word is the instruction at the fault):")
    for i in range(max(0, len(code) - 16), len(code), 4):
        print("  %08x  %08x" % (base + i, struct.unpack_from("<I", code, i)[0]))
    if ours and a.elf:
        words = struct.unpack_from("<%dI" % (len(d["stack"]) // 4), d["stack"])
        cand = [r["pc"], r["lr"]] + [w for w in words if 0x00100000 <= w < 0x00800000]
        seen, addrs = set(), []
        for w in cand:
            if w not in seen:
                seen.add(w)
                addrs.append(w)
        sym = symbolize(a.elf, addrs[:40])
        print("symbols (pc, lr, then code addresses found on the stack):")
        for w in addrs[:40]:
            if not sym.get(w, "?").startswith("$d"):  # literal pools and data, not code
                print("  %08x  %s" % (w, sym.get(w, "?")))
    elif not ours:
        print("not our process: our symbols don't apply. A system process crashing right after our game ran points at")
        print("what the game left behind (GPU, DSP, memory, a service call) rather than at a line of our code.")
    return 0 if ours else 3


if __name__ == "__main__":
    sys.exit(main(sys.argv))
