#!/usr/bin/env python3
# RKO (26/09/26 14:40) — T4.4: traza de llamadas a funciones del DOL en Dolphin (stub GDB, headless, usuario aislado).
# Pone breakpoints en la entrada de cada función (registra r3-r6 y lr) y en cada `blr` de su cuerpo (registra r3 =
# valor devuelto). Escribe un TSV: n, evento (call/ret), función, r3, r4, r5, r6.
# Uso: gdb_trace.py ISO SALIDA.tsv FUNC [FUNC...] [--version G4NJDA] [--stop-after OSAllocFromHeap:2000]
#      [--timeout 900] [--core 1]   (core: 0 intérprete, 1 JIT64)
import argparse
import re
import struct
import subprocess
import sys
import time
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from gdb_dump import RSP, ROOT  # noqa: E402


def dol_code(version):
    d = (ROOT / "orig" / version / "sys/main.dol").read_bytes()
    offs = struct.unpack_from(">18I", d, 0); va = struct.unpack_from(">18I", d, 0x48); sz = struct.unpack_from(">18I", d, 0x90)

    def read(a, n):
        for o, s, z in zip(offs, va, sz):
            if z and s <= a < s + z:
                return d[o + a - s:o + a - s + n]
        raise KeyError(hex(a))
    return read


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("iso"); ap.add_argument("out"); ap.add_argument("funcs", nargs="+")
    ap.add_argument("--version", default="G4NJDA"); ap.add_argument("--port", type=int, default=2345)
    ap.add_argument("--stop-after", default=None); ap.add_argument("--timeout", type=int, default=900)
    ap.add_argument("--core", type=int, default=0)  # el JIT ignora los breakpoints del stub (comprobado)
    a = ap.parse_args()
    syms = {}
    for ln in (ROOT / "config" / a.version / "symbols.txt").read_text().splitlines():
        m = re.match(r"^(\S+) = \.text:0x([0-9A-F]+);.*type:function size:0x([0-9A-F]+)", ln)
        if m: syms[m.group(1)] = (int(m.group(2), 16), int(m.group(3), 16))
    read = dol_code(a.version)
    entry, rets = {}, {}
    for f in a.funcs:
        addr, size = syms[f]
        entry[addr] = f
        code = read(addr, size)
        for k in range(0, size, 4):
            if code[k:k + 4] == b"\x4E\x80\x00\x20":  # blr
                rets[addr + k] = f
    stop_fn, stop_n = (a.stop_after.split(":")[0], int(a.stop_after.split(":")[1])) if a.stop_after else (None, 0)

    user = ROOT / "build/dolphin-user"; user.mkdir(parents=True, exist_ok=True)
    cmd = ["dolphin-emu-nogui", "-u", str(user), "-p", "headless", "-v", "Null",
           "-C", f"Dolphin.General.GDBPort={a.port}", "-C", "Dolphin.Core.CPUThread=False",
           "-C", f"Dolphin.Core.CPUCore={a.core}", "-C", "Dolphin.Core.EnableDebugging=True",  # sin esto no comprueba breakpoints "-C", "Dolphin.DSP.Backend=No Audio Output",
           "-C", "Dolphin.Interface.ConfirmStop=False", "-C", "Dolphin.Core.EnableCheats=False", "-e", a.iso]
    p = subprocess.Popen(cmd, stdout=open(ROOT / "build/dolphin-gdb.log", "w"), stderr=subprocess.STDOUT)
    rows, n_stop, t0 = [], 0, time.time()
    try:
        r = RSP(a.port)
        r.cmd("?")
        for addr in list(entry) + list(rets):
            assert r.cmd(f"Z0,{addr:x},4") == "OK", hex(addr)
        reg = lambda i: int(r.cmd(f"p{i:x}")[:8], 16)
        while time.time() - t0 < a.timeout:
            stop = r.cmd("c")
            if not stop.startswith("T") and not stop.startswith("S"):
                print("parada inesperada:", stop); break
            pc = int(stop.split("40:")[1].split(";")[0], 16) if "40:" in stop else reg(0x40)
            if pc in entry:
                rows.append((len(rows), "call", entry[pc], reg(3), reg(4), reg(5), reg(6)))
            if pc in rets:
                rows.append((len(rows), "ret", rets[pc], reg(3), 0, 0, 0))
                if rets[pc] == stop_fn:
                    n_stop += 1
                    if n_stop >= stop_n: break
            # Dolphin para ANTES de ejecutar la instrucción del breakpoint: quitarlo, avanzar un paso y reponerlo
            r.cmd(f"z0,{pc:x},4"); r.cmd("s"); r.cmd(f"Z0,{pc:x},4")
        r.cmd("k", wait=False)
    finally:
        time.sleep(0.5); p.terminate()
        try: p.wait(10)
        except subprocess.TimeoutExpired: p.kill()
        with open(a.out, "w") as f:  # también si algo falla: lo capturado sirve
            f.write("n\tevento\tfuncion\tr3\tr4\tr5\tr6\n")
            for row in rows:
                f.write("\t".join([str(row[0]), row[1], row[2]] + [f"0x{x:08X}" for x in row[3:]]) + "\n")
    print(f"{a.out}: {len(rows)} eventos en {time.time() - t0:.0f} s ({stop_fn or '-'}: {n_stop})")


if __name__ == "__main__":
    sys.exit(main())
