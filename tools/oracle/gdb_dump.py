#!/usr/bin/env python3
# RKO (26/09/26 10:20) — T4.2: volcado de MEM1 de Dolphin en un punto de ruptura (por defecto el entry del DOL),
# vía el stub GDB de Dolphin (protocolo remoto de GDB) con dolphin-emu-nogui headless y usuario AISLADO
# (build/dolphin-user; nunca ~/.config/dolphin-emu).
# Uso: gdb_dump.py ISO SALIDA.raw [--break 0x80003154] [--size 0x1800000] [--port 2345]
import argparse
import socket
import struct
import subprocess
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]


class RSP:
    def __init__(self, port, timeout=60):
        t0 = time.time()
        while True:
            try:
                self.s = socket.create_connection(("127.0.0.1", port), timeout=5); break
            except OSError:
                if time.time() - t0 > timeout: raise
                time.sleep(0.5)
        self.s.setsockopt(socket.IPPROTO_TCP, socket.TCP_NODELAY, 1)  # sin Nagle: cada paquete es pequeño
        self.s.settimeout(120); self.buf = b""

    def _read_packet(self):
        while True:
            while b"#" not in self.buf or len(self.buf) < self.buf.index(b"#") + 3:
                c = self.s.recv(65536)
                if not c: raise EOFError("stub cerrado")
                self.buf += c
            self.buf = self.buf.lstrip(b"+")
            if not self.buf.startswith(b"$"):
                i = self.buf.find(b"$")
                if i < 0: self.buf = b""; continue
                self.buf = self.buf[i:]
            h = self.buf.index(b"#")
            if len(self.buf) < h + 3: continue
            body = self.buf[1:h]; self.buf = self.buf[h + 3:]
            self.s.sendall(b"+")
            return body.decode("latin1")

    def cmd(self, c, wait=True):
        pkt = c.encode("latin1")
        self.s.sendall(b"$" + pkt + b"#" + b"%02x" % (sum(pkt) & 0xFF))
        return self._read_packet() if wait else None


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("iso"); ap.add_argument("out")
    ap.add_argument("--break", dest="brk", type=lambda x: int(x, 0), default=None)
    ap.add_argument("--size", type=lambda x: int(x, 0), default=0x1800000)
    ap.add_argument("--port", type=int, default=2345)
    ap.add_argument("--chunk", type=lambda x: int(x, 0), default=0x1000)  # búfer del stub: ~10000 caracteres
    a = ap.parse_args()
    if a.brk is None:  # entry del DOL de la ISO: offset del DOL en 0x420 del disco
        with open(a.iso, "rb") as f:
            f.seek(0x420); dol_off = struct.unpack(">I", f.read(4))[0]
            f.seek(dol_off + 0xE0); a.brk = struct.unpack(">I", f.read(4))[0]
    user = ROOT / "build/dolphin-user"; user.mkdir(parents=True, exist_ok=True)
    cmd = ["dolphin-emu-nogui", "-u", str(user), "-p", "headless", "-v", "Null",
           "-C", f"Dolphin.General.GDBPort={a.port}", "-C", "Dolphin.Core.CPUThread=False", "-C", "Dolphin.Core.CPUCore=0",  # intérprete: el JIT no para en Z0
           "-C", "Dolphin.DSP.Backend=No Audio Output", "-C", "Dolphin.Interface.ConfirmStop=False",
           "-C", "Dolphin.Core.EnableCheats=False", "-e", a.iso]
    log = open(ROOT / "build/dolphin-gdb.log", "w")
    p = subprocess.Popen(cmd, stdout=log, stderr=subprocess.STDOUT)
    try:
        r = RSP(a.port)
        stop = r.cmd("?")
        # El stub de Dolphin arranca parado en el entry del DOL (registro 0x40 = pc en la respuesta T).
        pc = int(stop.split("40:")[1].split(";")[0], 16) if "40:" in stop else None
        print("parada inicial:", stop, f"pc=0x{pc:08X}" if pc is not None else "")
        if pc != a.brk:
            print("Z0:", r.cmd(f"Z0,{a.brk:x},4"))
            stop = r.cmd("c"); print("parada:", stop[:60])
        base = 0x80000000; data = bytearray()
        t0 = time.time()
        for off in range(0, a.size, a.chunk):
            h = r.cmd(f"m{base + off:x},{a.chunk:x}")
            if len(h) == 3 and h[0] == "E": raise RuntimeError(f"lectura 0x{base + off:08X}: {h}")  # error = "Exx"
            data += bytes.fromhex(h)
            if off and off % 0x100000 == 0:
                el = time.time() - t0
                print(f"  {off >> 20} MiB en {el:.0f} s (quedan ~{el * (a.size - off) / off:.0f} s)", flush=True)
        Path(a.out).write_bytes(data)
        print(f"{a.out}: {len(data):#x} B en {time.time() - t0:.0f} s")
        r.cmd("k", wait=False)
    finally:
        time.sleep(0.5); p.terminate()
        try: p.wait(10)
        except subprocess.TimeoutExpired: p.kill()


if __name__ == "__main__":
    sys.exit(main())
