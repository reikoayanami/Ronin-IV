#!/usr/bin/env python3
# RKO (23/11/26 21:35) — T8.24 (A): prueba de tools/tdol/video_hash.py SIN Dolphin ni datos del juego: un intérprete mínimo de PowerPC
# (solo las instrucciones que emiten los stubs) ejecuta los dos stubs enteros —prólogo, hash, contador, OSReport (simulado) y epílogo con la
# instrucción desplazada— sobre una RAM falsa con la estructura del vídeo, y compara lo que «escribe» con el FNV-1a de 64 bits de Python
# (el de port/src/os/pad.c, padr_video_hook). Tamaños con resto (no múltiplos de 4) y vacíos incluidos. Uso: python3 -I test_video_hash.py
import random
import struct
import sys
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
import hookpatch as hp     # noqa: E402
import video_hash as vh    # noqa: E402

M32 = 0xFFFFFFFF


def fnv64(b, h=vh.FNV_BASE):
    for x in b:
        h = ((h ^ x) * vh.FNV_PRIMO) & 0xFFFFFFFFFFFFFFFF
    return h


def s16(x): return x - 0x10000 if x & 0x8000 else x


def rotl(x, n): return ((x << n) | (x >> (32 - n))) & M32 if n else x


def mascara(mb, me):
    m = 0
    for i in range(32):
        if (mb <= me and mb <= i <= me) or (mb > me and (i >= mb or i <= me)):
            m |= 1 << (31 - i)
    return m


class PPC:
    """lo justo para los stubs: enteros, cargas/almacenes BE, cr0, ctr, lr; bl a OSREPORT se simula"""
    def __init__(self, mem, osreport):
        self.mem, self.osr, self.r, self.cr0, self.ctr, self.lr = mem, osreport, [0] * 32, 0, 0, 0
        self.informes = []

    def rd(self, a, n=4): return int.from_bytes(self.mem.get(a, n), "big")
    def wr(self, a, v, n=4): self.mem.put(a, (v & ((1 << (8 * n)) - 1)).to_bytes(n, "big"))

    def cmp(self, a, b):
        self.cr0 = 8 if a < b else 4 if a > b else 2

    def run(self, codigo, pc, fin, tope=10_000_000):
        while pc != fin:
            tope -= 1
            assert tope > 0, "bucle"
            w = codigo[pc]
            op, rt, ra, rb = w >> 26, (w >> 21) & 31, (w >> 16) & 31, (w >> 11) & 31
            d, r = s16(w & 0xFFFF), self.r
            nxt = pc + 4
            ea = lambda: ((r[ra] if ra else 0) + d) & M32   # noqa: E731
            if op == 37: a = (r[ra] + d) & M32; self.wr(a, r[rt]); r[ra] = a          # stwu
            elif op == 36: self.wr(ea(), r[rt])                                           # stw
            elif op == 32: r[rt] = self.rd(ea())                                         # lwz
            elif op == 33: a = (r[ra] + d) & M32; r[rt] = self.rd(a); r[ra] = a          # lwzu
            elif op == 35: a = (r[ra] + d) & M32; r[rt] = self.rd(a, 1); r[ra] = a       # lbzu
            elif op == 47:                                                               # stmw
                for i, k in enumerate(range(rt, 32)): self.wr(ea() + 4 * i, r[k])
            elif op == 46:                                                               # lmw
                a = ea()
                for i, k in enumerate(range(rt, 32)): r[k] = self.rd(a + 4 * i)
            elif op == 14: r[rt] = ((r[ra] if ra else 0) + d) & M32                      # addi / li
            elif op == 15: r[rt] = ((r[ra] if ra else 0) + (d << 16)) & M32              # addis
            elif op == 24: r[ra] = r[rt] | (w & 0xFFFF)                                  # ori
            elif op == 28: r[ra] = r[rt] & (w & 0xFFFF); self.cmp(r[ra], 0)              # andi.
            elif op == 7: r[rt] = (r[ra] * d) & M32                                       # mulli
            elif op == 11:                                                               # cmpwi
                a = r[ra] - (1 << 32) if r[ra] & 0x80000000 else r[ra]; self.cmp(a, d)
            elif op == 21:                                                               # rlwinm
                sh, mb, me = rb, (w >> 6) & 31, (w >> 1) & 31; r[ra] = rotl(r[rt], sh) & mascara(mb, me)
            elif op == 16:                                                               # bc
                bo, bi = rt, ra
                off = s16(w & 0xFFFC)
                if bo == 16:
                    self.ctr = (self.ctr - 1) & M32; t = self.ctr != 0
                else:
                    bit = (self.cr0 >> (3 - bi)) & 1; t = bit == (1 if bo == 12 else 0)
                if t: nxt = pc + off
            elif op == 18:                                                               # b / bl
                off = w & 0x03FFFFFC
                off = off - 0x4000000 if off & 0x2000000 else off
                dst = (pc + off) & M32
                if w & 1:
                    assert dst == self.osr, hex(dst)
                    fmt = self.mem.cadena(r[3])
                    self.informes.append((fmt, [r[k] for k in range(4, 11)]))
                    nxt = pc + 4
                else:
                    nxt = dst
            elif op == 19: pass                                                          # crclr
            elif op == 31:
                xo = (w >> 1) & 0x3FF
                if xo == 339: r[rt] = self.lr                                            # mflr
                elif xo == 467 and ra == 8: self.lr = r[rt]                              # mtlr
                elif xo == 467 and ra == 9: self.ctr = r[rt]                             # mtctr
                elif xo == 316: r[ra] = r[rt] ^ r[rb]                                    # xor
                elif xo == 444: r[ra] = r[rt] | r[rb]                                    # or (mr)
                elif xo == 266: r[rt] = (r[ra] + r[rb]) & M32                            # add
                elif xo == 235: r[rt] = (r[ra] * r[rb]) & M32                            # mullw
                elif xo == 11: r[rt] = (r[ra] * r[rb]) >> 32                             # mulhwu
                elif xo == 23: r[rt] = self.rd((r[ra] + r[rb]) & M32)                    # lwzx
                elif xo == 371: r[rt] = 0x12345678                                       # mftb (fijo)
                else: raise AssertionError(f"xo {xo}")
            else:
                raise AssertionError(f"instrucción {w:08X} en {pc:08X}")
            pc = nxt


class Mem:
    def __init__(self): self.b = {}
    def get(self, a, n): return bytes(self.b.get(a + i, 0) for i in range(n))
    def put(self, a, bs):
        for i, x in enumerate(bs): self.b[a + i] = x
    def cadena(self, a):
        out = bytearray()
        while self.b.get(a, 0): out.append(self.b[a]); a += 1
        return out.decode()


class Prueba(unittest.TestCase):
    def montar(self, base):
        """los dos stubs ensamblados en base (como parchea(), sin Dol) y la RAM con sus datos"""
        osr = 0x80300000
        datos = {"seq_f": 0x80002F00, "seq_a": 0x80002F04, "fmt_f": 0x80002F10, "fmt_a": 0x80002F40}
        s = hp.Asm(base); vh.stub_f(s, osr, datos["fmt_f"], datos["seq_f"]); cf = s.finish()
        pa = base + 4 * len(cf)
        s = hp.Asm(pa); vh.stub_a(s, osr, datos["fmt_a"], datos["seq_a"]); ca = s.finish()
        codigo = {}
        for i, x in enumerate(cf + ca): codigo[base + 4 * i] = x
        codigo[vh.SITIO_F + 4] = 0; codigo[vh.SITIO_A + 4] = 0
        mem = Mem(); mem.put(datos["fmt_f"], vh.FMT_F); mem.put(datos["fmt_a"], vh.FMT_A)
        return codigo, base, pa, osr, mem

    def test_fotograma(self):
        rnd = random.Random(824)
        for w, h in ((6, 4), (10, 2), (2, 2), (0, 0), (14, 6), (640, 480)):
            codigo, pf, _, osr, mem = self.montar(0x80001A00)
            n = w * h + (w // 2) * (h // 2) * 2
            datos = bytes(rnd.getrandbits(8) for _ in range(n))
            tes = 0x80500001 if w == 10 else 0x80500000           # también sin alinear (lbzu del resto)
            mem.put(tes, datos)
            mem.put(vh.MOVIE + 0x288, struct.pack(">I", tes)); mem.put(vh.MOVIE + 0x34, struct.pack(">II", w, h))
            mem.put(hp.FRAME_VAR, struct.pack(">I", 1234))
            cpu = PPC(mem, osr)
            cpu.r[31] = vh.MOVIE; cpu.r[3] = 41; cpu.r[1] = 0x80FF0000; cpu.r[30] = 0xDEADBEEF
            cpu.run(codigo, pf, vh.SITIO_F + 4, tope=50_000_000)
            fmt, a = cpu.informes[0]
            self.assertTrue(fmt.startswith("VHF "))
            hh = fnv64(datos)
            self.assertEqual(a[:7], [1, 42, 1234, hh >> 32, hh & M32, tes, n], (w, h))
            self.assertEqual(cpu.r[0], 42)                         # la desplazada: addi r0, r3, 1 con r3 repuesto
            self.assertEqual((cpu.r[30], cpu.r[31], cpu.r[1]), (0xDEADBEEF, vh.MOVIE, 0x80FF0000))

    def test_audio(self):
        rnd = random.Random(19)
        codigo, _, pa, osr, mem = self.montar(0x80001A00)
        bufs = [0x80600000, 0x80601000, 0x80602000]
        mem.put(vh.MOVIE + 0x258, struct.pack(">III", *bufs))
        mem.put(hp.FRAME_VAR, struct.pack(">I", 77))
        for k in range(4):
            idx = k % 3
            datos = bytes(rnd.getrandbits(8) for _ in range(0x3C0)) if k != 2 else bytes(0x3C0)
            mem.put(bufs[idx], datos); mem.put(vh.MOVIE + 0x250, struct.pack(">I", idx))
            cpu = PPC(mem, osr); cpu.r[1] = 0x80FE0000; cpu.r[30] = vh.MOVIE
            cpu.run(codigo, pa, vh.SITIO_A + 4)
            fmt, a = cpu.informes[0]
            hh = fnv64(datos)
            self.assertTrue(fmt.startswith("VHA "))
            self.assertEqual(a[:6], [k + 1, 77, hh >> 32, hh & M32, bufs[idx], 0x12345678])
            self.assertEqual(cpu.r[0], idx)                        # la desplazada: lwz r0, 0x250(r30)

    def test_base_vacia(self):
        self.assertEqual(fnv64(b""), 0xCBF29CE484222325)          # la «0/cbf29ce484222325» de la columna sin nada
        self.assertEqual(fnv64(b"a"), 0xAF63DC4C8601EC8C)          # vector conocido de FNV-1a 64


if __name__ == "__main__":
    unittest.main()
