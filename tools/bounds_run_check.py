#!/usr/bin/env python3
"""Calls compiled game functions in the emulator and checks what they do to memory.

    tools/bounds_run_check.py OUTDIR [--threedsx ff7-3ds.3dsx] [--elf build/target/ff7-3ds.elf]

The decomp declares arrays shorter than the code uses them and reaches one global through another. GCC may use the
declared size (a loop over 48 entities cleared one; a pool of 200 particles used two), and a layout that is not the
PC's sends such an access to the wrong variable. Each case here failed on the build before the fix (2026-12-26).

The game is stopped on its main thread at plat_input_poll. A case writes the memory the function reads, sets the
argument registers and returns to the same breakpoint, then reads the result. The process is thrown away afterwards.
Exit 1 if a case fails. How the emulator is started: docs/testing-azahar.md.
"""
import argparse
import json
import sys
import time
from pathlib import Path

REPO = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(Path(__file__).resolve().parent))
from azahar_run import AzaharRun, free_port  # noqa: E402
from azahar_state import StateError  # noqa: E402

SCRATCH = "g_BattleSummonBahamutZeroSubTaskRecords"   # 15,998 bytes no case and no title screen uses
STOP_AT = "plat_input_poll"
EMITTERS = {   # effect task -> (pool of 200 records of 8 bytes: in use, radius, angle, age; particles it adds per frame)
    "BattleFx_SpecialColdBreathParticleFieldTask": ("g_BattleSpecialColdBreathParticleState", 8),
    "BattleFx_SpecialHeartBreathParticleEmitterTask": ("g_BattleSpecHeartBreathParticleRecords", 4),
    "BattleFx_SpecialHellBubblesParticleEmitterTask": ("g_BattleSpecHellBubblesParticleRecords", 4),
    "BattleFx_SpecialPollenParticleEmitterTask": ("g_BattleSpecPollenParticleRecords", 8),
    "BattleFx_SpecialSandstormParticleFieldTask": ("g_BattleSpecialSandstormParticleRecords", 8),
}


class Caller:
    def __init__(self, state):
        self.state = state
        self.functions = {name: start for start, _size, name in state.funcs}
        self.stub = state.stub
        self.stub.interrupt()
        state.running = False
        self.stop = self.functions[STOP_AT]
        if self.stub.command("Z0,%x,4" % self.stop) != b"OK":
            raise RuntimeError("the GDB stub refused a breakpoint")
        self.resume()

    def resume(self, timeout=30):
        self.stub.send("c")
        while True:
            packet = self.stub.recv_packet(timeout)
            if packet[:1] in (b"S", b"T"):
                break
        pc = self.register(15)
        if pc & ~1 != self.stop:
            raise RuntimeError("stopped at %#x, not at %s" % (pc, STOP_AT))

    def register(self, n):
        return int.from_bytes(bytes.fromhex(self.stub.command("p%x" % n).decode()[:8]), "little")

    def set_register(self, n, value):
        if self.stub.command("P%x=%s" % (n, (value & 0xFFFFFFFF).to_bytes(4, "little").hex())) != b"OK":
            raise RuntimeError("cannot set r%d" % n)

    def address(self, symbol):
        return self.state._sym(symbol)

    def call(self, function, *args):
        for n, value in enumerate(args):
            self.set_register(n, value)
        self.set_register(14, self.stop)
        self.set_register(15, self.functions[function])
        self.resume()
        return self.register(0)

    def read(self, symbol, size, offset=0):
        return self.stub.read_mem(self.address(symbol) + offset, size)

    def write(self, symbol, data, offset=0):
        self.stub.write_mem(self.address(symbol) + offset, data)


def word(value):
    return (value & 0xFFFFFFFF).to_bytes(4, "little")


def script_reset(c):
    """Script_ResetState clears the script requests of every entity, and only of the field's entities."""
    entities, rows = 40, 48
    scratch = c.address(SCRATCH)
    c.stub.write_mem(scratch, bytes([0, 0, entities, 0]) + bytes(0x1FFC))   # script header: 40 entities, 0 models
    c.write("g_FieldScripts", word(scratch))
    c.write("g_pFieldState", word(scratch + 0x100))
    # name, bytes per entity, offset in the symbol, the value after a reset
    arrays = (("g_FieldEntityScriptTrack", 8, 0, 0), ("g_FieldScriptPriorityPC", 16, 0, 0),
              ("g_FieldScriptPriorityState", 8, 0, 0), ("g_FieldCharEntity", 8, 0x18, 0xFF))
    for name, row, offset, _value in arrays:
        c.write(name, b"\xAA" * row * rows, offset)
    c.call("Script_ResetState")
    bad = []
    for name, row, offset, value in arrays:
        got = c.read(name, row * rows, offset)
        stale = [i for i in range(entities) if got[i * row:(i + 1) * row] != bytes([value]) * row]
        if stale:
            bad.append("%s: %d of %d entities keep the old map's requests (first %d)"
                       % (name, len(stale), entities, stale[0]))
        if got[entities * row:] != b"\xAA" * (rows - entities) * row:
            bad.append("%s: written past the field's last entity" % name)
    return bad


def particle_pools(c):
    """One frame of an effect that emits particles adds 4 or 8 of them to its pool of 200, and ages each."""
    bad = []
    for task, (pool, count) in EMITTERS.items():
        c.write(pool, bytes(1600))      # none in use, so the task's drawing has nothing to draw
        c.write("g_BattleIsPaused", b"\0")
        c.write("g_BattleActiveTaskSlotIdx", b"\0\0")
        c.write("g_BattleTaskSlotBuffer", b"\x05\0" * 16, 32)   # the task's slot: every field 5, its frame among them
        c.call(task)
        records = c.read(pool, 1600)
        live = [i for i in range(200) if records[i * 8] and records[i * 8 + 6] == 1]
        if len(live) != count:
            bad.append("%s: %d new particles in the pool instead of %d" % (task, len(live), count))
    return bad


def task_slots(c):
    """Battle_AllocateResourceSlot returns -1 when all 100 slots are taken, and leaves the memory after them alone."""
    table, size = "g_BattleMainTaskCallbacks", 100 * 4
    c.write("g_BattleActiveTaskSlotIdx", b"\0\0")
    c.write(table, word(c.stop) * 100)
    after = c.read(table, 64, size)
    got = c.call("Battle_AllocateResourceSlot", c.stop)
    bad = [] if got == 0xFFFFFFFF else ["all 100 slots taken: got slot %d instead of -1" % got]
    if c.read(table, 64, size) != after:
        bad.append("wrote past the task table")
    c.write(table, word(0), 99 * 4)
    got = c.call("Battle_AllocateResourceSlot", c.stop)
    return bad + ([] if got == 99 else ["only slot 99 is free: got %d" % got])


def shorts_have_their_slot(c):
    """The PC gives a short four bytes. The code writes an int into it, or keeps a second short in the upper half."""
    bad = []
    for name, after, what in (
            ("g_BattleCameraFocusZ", "g_BattleNewTargetMask", "the summons' cameras overwrite the target mask"),
            ("g_CondorUnitPosition", "g_CondorUnitPositionZ", "Fort Condor units get their z as y"),
            ("g_CondorScratchPair", "g_CondorUnitWorldZ", "Fort Condor units get their world z as world y"),
            ("g_FieldTimPixelWidth1", "g_FieldTimImage1Width", "the background image's y is lost"),
            ("g_SubmarineRecordInterpBaseA", "g_SubmarineRecordInterpBaseB", "the submarine's angles mix"),
            ("g_SubmarineRenderBatchState", "g_SubmarineTriangleBatchCount", "the submarine's yaw is lost")):
        distance = c.address(after) - c.address(name)
        if distance < 4:
            bad.append("%s is %d bytes after %s: %s" % (after, distance, name, what))
    return bad


CASES = (script_reset, particle_pools, task_slots, shorts_have_their_slot)


def main():
    p = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    p.add_argument("outdir")
    p.add_argument("--threedsx", default=str(REPO / "ff7-3ds.3dsx"))
    p.add_argument("--elf", default=str(REPO / "build/target/ff7-3ds.elf"))
    a = p.parse_args()
    result = {}
    with AzaharRun(a.threedsx, a.outdir, gdb_port=free_port()) as run:
        run.elf = a.elf
        for _ in range(3):  # a cold start of the emulator can outlast one round of attach tries
            try:
                state = run.state_reader()
                break
            except StateError as error:
                print("bounds_run_check: %s; trying again" % error)
        else:
            return 2
        run.wait_log("shell: ", timeout=60)
        time.sleep(8)       # past the start-up, which fills the data tables
        caller = Caller(state)
        for case in CASES:
            result[case.__name__] = case(caller)
    for name, bad in result.items():
        print("%s %s" % ("FAIL" if bad else "ok  ", name))
        for line in bad:
            print("     " + line)
    Path(a.outdir, "bounds_run_check.json").write_text(json.dumps(result, indent=1))
    return 1 if any(result.values()) else 0


if __name__ == "__main__":
    sys.exit(main())
