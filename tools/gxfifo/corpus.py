#!/usr/bin/env python3
# RKO (23/10/26 16:53) — T7.5: corpus de casos de FIFO de GX para comparar gxdec (C) con el oráculo tools/gxfifo.py.
# Uso: corpus.py DIR   escribe en DIR, por caso, CASO.fifo, CASO.ram y CASO.txt (el texto canónico del oráculo).
#   d_*  lo que el contrato no fija (README), con el texto que sigue al hardware; «corpus.py DIR --dudosos» escribe solo estos
#   m_*  8 casos con el texto calculado a mano (se comprueba que el oráculo da lo mismo; si no, rc 1)
#   h_*  casos hechos a mano, uno por cosa que prueban (órdenes, máscara BP, XF, LOAD_INDX, DL, errores, prims, VAT,
#        formatos de atributo, índices, NBT/NBT3, 0 vértices)
#   r_*  casos aleatorios VÁLIDOS con semilla fija (VCD/VAT al azar, dibujos con índices al azar, DL)
# Todo es determinista (random.Random(semilla)); nada de esto se versiona: lo genera el ctest al vuelo.
import os
import random
import struct
import sys

sys.path.insert(0, os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
import gxfifo  # noqa: E402  (tools/gxfifo.py: el módulo gana al directorio sin __init__)

N_ALEATORIOS = 300
PRIMS = (0x80, 0x88, 0x90, 0x98, 0xA0, 0xA8, 0xB0, 0xB8)
PNMTXIDX, POS, NRM, CLR0, CLR1, TEX0 = 0, 9, 10, 11, 12, 13


# ---------------------------------------------------------------- constructores
class Est:
    """lo que el generador sabe del registro: CP (para el tamaño de vértice) y si hay una máscara BP pendiente"""

    def __init__(self):
        self.cp = [0] * 256
        self.fe = False


class Fifo:
    def __init__(self, est):
        self.b = bytearray()
        self.e = est

    def nop(self, n=1):
        self.b += bytes(n)

    def bp(self, reg, v):
        self.b += bytes([0x61]) + struct.pack(">I", (reg << 24) | (v & 0xFFFFFF))
        self.e.fe = reg == 0xFE

    def cp(self, reg, v):
        self.b += bytes([0x08, reg]) + struct.pack(">I", v)
        self.e.cp[reg] = v

    def xf(self, dir_, ws):
        self.b += bytes([0x10]) + struct.pack(">I", ((len(ws) - 1) << 16) | dir_)
        self.b += b"".join(struct.pack(">I", w) for w in ws)

    def indx(self, k, indice, n, dir_):
        self.b += bytes([0x20 + 8 * k]) + struct.pack(">I", (indice << 16) | ((n - 1) << 12) | dir_)

    def calldl(self, dir_, tam):
        self.b += bytes([0x40]) + struct.pack(">II", dir_, tam)

    def inval(self):
        self.b += b"\x48"

    def metrics(self):
        self.b += b"\x44"

    def dibujo(self, prim, vat, n, datos):
        self.b += bytes([prim | vat]) + struct.pack(">H", n) + datos

    def crudo(self, bs):
        self.b += bytes(bs)


class Ram:
    def __init__(self):
        self.trozos = []

    def poner(self, dir_, datos):
        self.trozos.append((dir_, bytes(datos)))

    def bytes(self):
        return b"".join(struct.pack(">II", d, len(x)) + x for d, x in self.trozos)


def vcd(tipos):
    """{atributo: tipo} → (VCD_LO, VCD_HI) (campos de GXSetVtxDesc en libs/dolphin/src/gx/GXAttr.c)"""
    lo = hi = 0
    for i, t in tipos.items():
        if i <= 8:
            lo |= (t & 1) << i
        elif i <= 12:
            lo |= t << (9 + 2 * (i - 9))
        else:
            hi |= t << (2 * (i - 13))
    return lo, hi


# TEX t → (cnt, fmt, frac) como (registro, bit) (GXSetVtxAttrFmt en GXAttr.c)
_TEXB = (((0, 21), (0, 22), (0, 25)), ((1, 0), (1, 1), (1, 4)), ((1, 9), (1, 10), (1, 13)), ((1, 18), (1, 19), (1, 22)),
         ((1, 27), (1, 28), (2, 0)), ((2, 5), (2, 6), (2, 9)), ((2, 14), (2, 15), (2, 18)), ((2, 23), (2, 24), (2, 27)))


def vat(pos=(1, 4, 0), nrm=(0, 4, 0), clr0=(1, 5), clr1=(1, 5), tex=None, bit30=0, bitb31=0):
    """los tres registros del VAT; nrm = (cnt, fmt, nbt3)"""
    r = [pos[0] | pos[1] << 1 | pos[2] << 4 | nrm[0] << 9 | nrm[1] << 10 | clr0[0] << 13 | clr0[1] << 14
         | clr1[0] << 17 | clr1[1] << 18 | bit30 << 30 | nrm[2] << 31, bitb31 << 31, 0]
    for t, (cnt, fmt, frac) in enumerate(tex or [(1, 4, 0)] * 8):
        (rc, bc), (rf, bf), (rr, br) = _TEXB[t]
        r[rc] |= cnt << bc
        r[rf] |= fmt << bf
        r[rr] |= frac << br
    return r


def poner_vcd(f, tipos):
    lo, hi = vcd(tipos)
    f.cp(0x50, lo)
    f.cp(0x60, hi)


def poner_vat(f, v, regs):
    f.cp(0x70 + v, regs[0])
    f.cp(0x80 + v, regs[1])
    f.cp(0x90 + v, regs[2])


def poner_array(f, i, base, paso):
    f.cp(0xA0 + i, base)
    f.cp(0xB0 + i, paso)


def vertices(est, v, n, r, indice=None):
    """los bytes de n vértices del VAT v con el VCD actual; los índices, de indice(atr, vtx, k) o al azar"""
    _vsz, at = gxfifo.formato_vtx(est.cp, v)
    out = bytearray()
    for k in range(n):
        for i, a in enumerate(at):
            if a.tipo == 1:
                out += bytes(r.randrange(256) for _ in range(a.tam))
            elif a.tipo >= 2:
                isz = a.tipo - 1
                for j in range(3 if a.nbt3 else 1):
                    x = indice(i, k, j) if indice else r.randrange(0xFF if isz == 1 else 0xFFFF)
                    out += x.to_bytes(isz, "big")
    return bytes(out)


def dl(est, ram, dir_, llenar):
    """una display list en la RAM (rellena con NOP hasta 32 bytes); devuelve su tamaño"""
    s = Fifo(est)
    llenar(s)
    s.nop((-len(s.b)) % 32)
    ram.poner(dir_, s.b)
    return len(s.b)


def arrays_validos(f, r=None):
    """los 16 arrays dentro de la vista, con margen para cualquier índice de 16 bits"""
    for i in range(16):
        base = 0x00100000 + i * 0x00040000 if r is None else r.randrange(0x00100000, 0x00700000) & ~3
        paso = (4 + 4 * i) if r is None else r.randrange(256)
        poner_array(f, i, base, paso)


# ---------------------------------------------------------------- los 8 casos calculados a mano
def m_bp_mascara(f, ram):
    f.bp(0x41, 0x00100A)
    f.bp(0xFE, 0x00FF00)
    f.cp(0x50, 0x00000200)
    f.bp(0x41, 0x123456)
    f.bp(0x41, 0xABCDEF)


M_BP_MASCARA = """BP 41 00100a
BP fe 00ff00
CP 50 00000200
BP 41 00340a
BP 41 abcdef"""


def m_xf(f, ram):
    f.xf(0x1008, [1, 0])
    f.xf(0x0000, [0x3F800000])


M_XF = """XF 1008 2 : 00000001 00000000
XF 0000 1 : 3f800000"""


def m_dibujo_directo(f, ram):
    f.cp(0x50, 0x2200)            # POS y CLR0 directos
    f.cp(0x70, 0x16009)           # POS XYZ f32, CLR0 RGBA8 → 12 + 4
    f.dibujo(0x90, 0, 3, bytes(range(48)))


M_DIBUJO_DIRECTO = """CP 50 00002200
CP 70 00016009
DIBUJO TRIANGLES vat=0 n=3 vsz=16"""


def m_dibujo_indexado(f, ram):
    f.cp(0x50, 0x1601)            # PNMTXIDX, POS índice 16, NRM índice 8
    f.cp(0x60, 0x6)               # TEX0 índice 8, TEX1 directo
    f.cp(0x71, 0x80200E87)        # POS XYZ s16/8, NRM NBT3 s16, TEX0 ST u8
    f.cp(0x81, 0x8)               # TEX1 S f32
    for a, b_, p in ((0, 0x00100000, 6), (1, 0x00200000, 6), (4, 0x00300000, 2)):
        f.cp(0xA0 + a, b_)
        f.cp(0xB0 + a, p)
    pos = (10, 2, 300, 7)
    nrm = ((1, 2, 3), (4, 0, 5), (9, 9, 9), (6, 7, 8))
    tex = (0, 1, 2, 250)
    d = bytearray()
    for k in range(4):            # 1 + 2 + 3 + 1 + 4 = 11 bytes
        d += bytes([3 * k]) + pos[k].to_bytes(2, "big") + bytes(nrm[k]) + bytes([tex[k]]) + struct.pack(">f", k / 4)
    f.dibujo(0x98, 1, 4, bytes(d))


M_DIBUJO_INDEXADO = """CP 50 00001601
CP 60 00000006
CP 71 80200e87
CP 81 00000008
CP a0 00100000
CP b0 00000006
CP a1 00200000
CP b1 00000006
CP a4 00300000
CP b4 00000002
DIBUJO TRISTRIP vat=1 n=4 vsz=11 idx=POS:2-300,NRM:0-9,TEX0:0-250"""


def m_calldl(f, ram):
    lista = bytes.fromhex("6100000431" "48" "100000103f00000001") + bytes(17)
    ram.poner(0x00123400, lista)
    f.calldl(0x00123400, 32)
    f.metrics()


M_CALLDL = "CALLDL 00123400 32\n  BP 00 000431\n  INVAL\n  XF 103f 1 : 00000001\n" + "  NOP\n" * 17 + "FINDL\nMETRICS"


def m_dl_anidada(f, ram):
    ram.poner(0x00200000, bytes(1) + bytes.fromhex("400020000000000020") + bytes(22))   # NOP, CALL_DL, 22 NOP
    f.calldl(0x00200000, 32)


M_DL_ANIDADA = """CALLDL 00200000 32
  NOP
  ERROR -4 @1"""


def m_cortada(f, ram):
    f.nop()
    f.cp(0x50, 0x200)
    f.crudo(bytes.fromhex("1000030000" "3f800000" "40000000"))   # XF de 4 palabras con solo 2


M_CORTADA = """NOP
CP 50 00000200
ERROR -2 @7"""

_W12 = [0x3F800000, 0, 0, 0x41200000, 0, 0x3F800000, 0, 0x41A00000, 0, 0, 0x3F800000, 0xC1F00000]
_W9 = [0x11111111 * k for k in range(1, 10)]


def m_xfidx(f, ram):
    f.cp(0xAC, 0x00010000)
    f.cp(0xBC, 0x30)
    ram.poner(0x00010000 + 3 * 48, b"".join(struct.pack(">I", w) for w in _W12))
    f.indx(0, 3, 12, 0x000)
    f.cp(0xAD, 0x00020000)
    f.cp(0xBD, 0x24)
    ram.poner(0x00020000 + 0x1234 * 0x24, b"".join(struct.pack(">I", w) for w in _W9))
    f.indx(1, 0x1234, 9, 0x403)
    f.cp(0xAE, 0x01800000)
    f.indx(2, 0, 1, 0)


M_XFIDX = ("CP ac 00010000\nCP bc 00000030\nXFIDX A 0000 12 i=3 : " + " ".join("%08x" % w for w in _W12)
           + "\nCP ad 00020000\nCP bd 00000024\nXFIDX B 0403 9 i=4660 : " + " ".join("%08x" % w for w in _W9)
           + "\nCP ae 01800000\nERROR -3 @28")

A_MANO = {"m_bp_mascara": (m_bp_mascara, M_BP_MASCARA), "m_xf": (m_xf, M_XF),
          "m_dibujo_directo": (m_dibujo_directo, M_DIBUJO_DIRECTO),
          "m_dibujo_indexado": (m_dibujo_indexado, M_DIBUJO_INDEXADO), "m_calldl": (m_calldl, M_CALLDL),
          "m_dl_anidada": (m_dl_anidada, M_DL_ANIDADA), "m_cortada": (m_cortada, M_CORTADA),
          "m_xfidx": (m_xfidx, M_XFIDX)}


# ---------------------------------------------------------------- casos hechos a mano (texto del oráculo)
def h_vacio(f, ram, r):
    pass


def h_nop_solo(f, ram, r):
    f.nop()


def h_nops_32(f, ram, r):
    f.nop(32)


def h_bp_simple(f, ram, r):
    for reg, v in ((0x00, 0x000431), (0x52, 0x004803), (0xFD, 0xFFFFFF), (0x28, 0x3BF3BF), (0xC0, 0x08FEB0)):
        f.bp(reg, v)


def h_bp_mascara_persiste(f, ram, r):
    f.bp(0x43, 0xFFFFFF)
    f.bp(0xFE, 0x0000F0)
    f.cp(0x30, 0x12)
    f.xf(0x1009, [1])
    f.nop()
    f.inval()
    f.bp(0x43, 0x000000)          # → ffff0f
    f.bp(0x43, 0x000001)          # sin máscara


def h_bp_mascara_en_dl(f, ram, r):
    f.bp(0x40, 0x000017)
    f.bp(0xFE, 0xFFFFF0)

    def lista(s):
        s.bp(0x40, 0xABCDEF)      # → abcde7
        s.bp(0x40, 0x000002)
    f.calldl(0x00400000, dl(f.e, ram, 0x00400000, lista))


def h_bp_mascara_final(f, ram, r):
    f.bp(0x41, 0x0000AA)
    f.bp(0xFE, 0x00000F)


def h_cp_registros(f, ram, r):
    regs = [0x30, 0x40, 0x50, 0x60] + list(range(0x70, 0x78)) + list(range(0x80, 0x88)) + list(range(0x90, 0x98))
    for reg in regs:
        f.cp(reg, r.randrange(1 << 32) if reg >= 0x70 else r.randrange(1 << 17))
    for i in range(16):
        poner_array(f, i, 0x80000000 | (0x00100000 + i * 0x1000), 0xFF - i)


def h_xf_1(f, ram, r):
    for a in (0x0000, 0x00FF, 0x0400, 0x045F, 0x0500, 0x05FF, 0x0600, 0x067F, 0x1000, 0x1057):
        f.xf(a, [r.randrange(1 << 32)])


def h_xf_16(f, ram, r):
    f.xf(0x0600, [r.randrange(1 << 32) for _ in range(16)])
    f.xf(0x1040, [r.randrange(1 << 32) for _ in range(16)])


def h_xf_varios(f, ram, r):
    f.xf(0x0000, [0x3F800000, 0, 0, 0, 0, 0x3F800000, 0, 0, 0, 0, 0x3F800000, 0xC2C80000])
    f.xf(0x0400, [0x3F800000, 0, 0, 0, 0x3F800000, 0, 0, 0, 0x3F800000])
    f.xf(0x101A, [0x43A00000, 0xC3700000, 0x4B7FFFFF, 0x43AA8000, 0x437A8000, 0x4B7FFFFF])
    f.xf(0x1020, [0x3FB504F3, 0, 0x3F800000, 0, 0xBF800347, 0xC0000347, 0])


def h_xf_fuera_rango(f, ram, r):
    f.xf(0x0700, [1, 2, 3])           # hueco entre luces y registros
    f.xf(0x1050, list(range(16)))     # pasa de 0x1057
    f.xf(0x0670, list(range(16)))     # pasa de 0x67f
    f.xf(0xFFFF, [7])


def _xfidx(k, ram, f, base, paso, indice, n, dir_, r):
    f.cp(0xAC + k, base)
    f.cp(0xBC + k, paso)
    ram.poner((base & 0x3FFFFFFF) + indice * paso, bytes(r.randrange(256) for _ in range(4 * n)))
    f.indx(k, indice, n, dir_)


def h_xfidx_a(f, ram, r):
    _xfidx(0, ram, f, 0x00050000, 48, 0, 12, 0x000, r)
    _xfidx(0, ram, f, 0x00050000, 48, 9, 12, 0x024, r)


def h_xfidx_b(f, ram, r):
    _xfidx(1, ram, f, 0x00060000, 36, 7, 9, 0x400, r)
    _xfidx(1, ram, f, 0x00060000, 36, 0xFFFF, 9, 0x45C, r)


def h_xfidx_c(f, ram, r):
    _xfidx(2, ram, f, 0x00070000, 32, 3, 8, 0x078, r)
    _xfidx(2, ram, f, 0x80070000, 32, 4, 12, 0x500, r)   # base virtual


def h_xfidx_d(f, ram, r):
    _xfidx(3, ram, f, 0x00080000, 64, 1, 16, 0x600, r)
    _xfidx(3, ram, f, 0x00080000, 0, 1000, 1, 0xFFF, r)   # paso 0 y una dirección fuera de la memoria de XF


def h_xfidx_fuera_indice(f, ram, r):
    f.cp(0xAC, 0x017FFF00)
    f.cp(0xBC, 0x30)
    f.indx(0, 4, 12, 0)                 # 0x017fffc0 + 48 ≤ fin: válido
    f.indx(0, 5, 4, 0)                  # 0x017ffff0 + 16 = fin justo: válido
    f.indx(0, 5, 5, 0)                  # 0x017ffff0 + 20: fuera


def h_calldl_vacia(f, ram, r):
    f.calldl(0x00300000, 0)
    f.nop()


def h_calldl_virtual(f, ram, r):
    f.calldl(0x80300000, dl(f.e, ram, 0x00300000, lambda s: s.bp(0x45, 0x000002)))
    f.calldl(0xC0300020, dl(f.e, ram, 0x00300020, lambda s: s.cp(0x30, 0x3C)))


def h_calldl_borde(f, ram, r):
    f.calldl(0x017FFFE0, dl(f.e, ram, 0x017FFFE0, lambda s: s.xf(0x1009, [2])))


def h_calldl_fuera(f, ram, r):
    f.nop()
    f.calldl(0x01800000, 32)


def h_calldl_fuera_cruza(f, ram, r):
    f.bp(0x00, 1)
    f.calldl(0x017FFFE0, 64)


def h_calldl_dibujos(f, ram, r):
    def lista(s):
        poner_vcd(s, {POS: 1, CLR0: 1, TEX0: 2})
        poner_vat(s, 2, vat(pos=(1, 3, 6), clr0=(1, 3), tex=[(1, 2, 8)] + [(0, 0, 0)] * 7))
        poner_array(s, 4, 0x00200000, 4)
        s.dibujo(0x80, 2, 4, vertices(s.e, 2, 4, r))
        s.xf(0x1008, [0x10])
        s.dibujo(0x98, 2, 5, vertices(s.e, 2, 5, r))
    f.calldl(0x00500000, dl(f.e, ram, 0x00500000, lista))
    f.dibujo(0xA0, 2, 3, vertices(f.e, 2, 3, r))


# RKO (23/10/26 17:17) — T7.5 (R1): el CP no mira los 5 bits bajos de dirección y tamaño de una DL (Dolphin: & ~31)
def h_calldl_desalineada(f, ram, r):
    ram.poner(0x00500000, bytes([0x61, 0x41, 0x00, 0x00, 0x07]) + bytes(27) + bytes([0x48]) + bytes(31))
    f.calldl(0x00500010, 0x3F)                      # recorre 0x00500000-0x0050001F: el BP sí, el INVAL de 0x20 no
    f.calldl(0x80500000, 0x1F)                      # tamaño 0: vacía
    f.calldl(0x017FFFF0, 0x2F)                      # 0x017FFFE0 + 32: justo dentro de la vista
    f.calldl(0x017FFFFF, 0x40)                      # 0x017FFFE0 + 64: fuera


def h_calldl_dos_seguidas(f, ram, r):
    f.calldl(0x00500000, dl(f.e, ram, 0x00500000, lambda s: (s.bp(0x41, 1), s.inval())))
    f.calldl(0x00500040, dl(f.e, ram, 0x00500040, lambda s: (s.bp(0x42, 2), s.metrics(), s.nop(40))))
    f.bp(0x43, 3)


def h_calldl_cortada_dentro(f, ram, r):
    ram.poner(0x00600000, bytes(29) + bytes([0x61, 0x00, 0x00]))   # BP cortado en el desplazamiento 29
    f.calldl(0x00600000, 32)


def h_calldl_anidada_tras_dibujo(f, ram, r):
    def lista(s):
        poner_vcd(s, {POS: 1})
        poner_vat(s, 0, vat(pos=(0, 0, 0)))
        s.dibujo(0xB8, 0, 2, bytes(4))
        s.calldl(0x00600000, 32)
    ram.poner(0x00600000, bytes(32))
    f.calldl(0x00610000, dl(f.e, ram, 0x00610000, lista))


def h_cortada_bp(f, ram, r):
    f.nop(2)
    f.crudo(b"\x61\x41\x00\x00")


def h_cortada_cp(f, ram, r):
    f.cp(0x50, 0x200)
    f.crudo(b"\x08")


def h_cortada_xf_cabecera(f, ram, r):
    f.crudo(b"\x10\x00\x00")


def h_cortada_xf_datos(f, ram, r):
    f.xf(0x1009, [1])
    f.crudo(bytes.fromhex("100001100a") + bytes(7))


def h_cortada_xfidx(f, ram, r):
    f.crudo(b"\x38\x00\x01\xF6")


def h_cortada_calldl(f, ram, r):
    f.crudo(bytes.fromhex("400030000000000020")[:8])


def h_cortada_dibujo_n(f, ram, r):
    f.cp(0x50, 0x200)
    f.crudo(b"\x90\x00")


def h_cortada_dibujo_vtx(f, ram, r):
    poner_vcd(f, {POS: 1, CLR0: 1})
    poner_vat(f, 0, vat(pos=(1, 4, 0), clr0=(1, 5)))
    f.crudo(bytes([0x90, 0, 3]) + bytes(47))     # 3 × 16 = 48


def h_opcode_01(f, ram, r):
    f.crudo(b"\x01")


def h_opcode_c0(f, ram, r):
    f.nop()
    f.crudo(b"\xC0\x00\x01")


def h_opcode_ff(f, ram, r):
    f.bp(0x00, 0x10)
    f.crudo(b"\xFF")


def h_opcode_tras_ordenes(f, ram, r):
    poner_vcd(f, {POS: 1})
    poner_vat(f, 3, vat(pos=(1, 3, 0)))
    f.dibujo(0x90, 3, 3, vertices(f.e, 3, 3, r))
    f.xf(0x1008, [0])
    f.crudo(b"\x18\x00")


def h_prims_8(f, ram, r):
    poner_vcd(f, {POS: 1, CLR0: 1})
    poner_vat(f, 0, vat(pos=(1, 3, 4), clr0=(1, 0)))
    for k, p in enumerate(PRIMS):
        f.dibujo(p, 0, k + 1, vertices(f.e, 0, k + 1, r))


def h_vat_8(f, ram, r):
    poner_vcd(f, {PNMTXIDX: 1, POS: 1, NRM: 1, CLR0: 1, TEX0: 1, TEX0 + 1: 1})
    fmts = [(1, 4, 0), (0, 3, 5), (1, 2, 1), (0, 1, 7), (1, 0, 0), (1, 3, 15), (0, 4, 0), (1, 1, 3)]
    for v in range(8):
        poner_vat(f, v, vat(pos=fmts[v], nrm=(v & 1, [1, 3, 4][v % 3], 0), clr0=(v & 1, v % 6),
                            tex=[fmts[7 - v], fmts[v]] + [(0, 0, 0)] * 6))
    for v in range(8):
        f.dibujo(0x90, v, 3, vertices(f.e, v, 3, r))



def h_pos_formatos(f, ram, r):
    poner_vcd(f, {POS: 1})
    for cnt in (0, 1):
        for fmt in range(5):
            poner_vat(f, 0, vat(pos=(cnt, fmt, 3)))
            f.dibujo(0x90, 0, 3, vertices(f.e, 0, 3, r))


def h_nrm_formatos(f, ram, r):
    poner_vcd(f, {POS: 1, NRM: 1})
    for cnt in (0, 1):
        for fmt in range(5):
            poner_vat(f, 5, vat(pos=(1, 4, 0), nrm=(cnt, fmt, 0)))
            f.dibujo(0x80, 5, 4, vertices(f.e, 5, 4, r))


def h_clr_formatos(f, ram, r):
    poner_vcd(f, {POS: 1, CLR0: 1, CLR1: 1})
    for fmt in range(6):
        poner_vat(f, 1, vat(pos=(1, 2, 0), clr0=(fmt & 1, fmt), clr1=(1 - (fmt & 1), 5 - fmt)))
        f.dibujo(0xA8, 1, 2, vertices(f.e, 1, 2, r))


def h_tex_formatos(f, ram, r):
    poner_vcd(f, {POS: 1} | {TEX0 + t: 1 for t in range(8)})
    for fmt in range(5):
        poner_vat(f, 4, vat(pos=(0, 4, 0), tex=[((t + fmt) & 1, (fmt + t) % 5, t) for t in range(8)]))
        f.dibujo(0x90, 4, 3, vertices(f.e, 4, 3, r))
    poner_vcd(f, {POS: 1, TEX0 + 7: 1})
    f.dibujo(0x90, 4, 3, vertices(f.e, 4, 3, r))


def h_indice8_todos(f, ram, r):
    arrays_validos(f)
    poner_vcd(f, {i: 2 for i in range(POS, 21)})
    poner_vat(f, 6, vat(nrm=(1, 3, 0)))
    f.dibujo(0x90, 6, 6, vertices(f.e, 6, 6, r))


def h_indice16_todos(f, ram, r):
    arrays_validos(f)
    poner_vcd(f, {i: 3 for i in range(POS, 21)})
    poner_vat(f, 7, vat())
    f.dibujo(0xA0, 7, 5, vertices(f.e, 7, 5, r))


def h_indices_extremos(f, ram, r):
    arrays_validos(f)
    poner_vcd(f, {POS: 3, CLR0: 2})
    poner_vat(f, 0, vat())
    f.dibujo(0x90, 0, 3, vertices(f.e, 0, 3, r, lambda i, k, j: [0, 0xFFFE, 1][k] if i == POS else [0, 0xFE, 7][k]))


def h_mtxidx(f, ram, r):
    poner_vcd(f, {i: 1 for i in range(9)} | {POS: 1})
    poner_vat(f, 0, vat(pos=(1, 4, 0)))
    f.dibujo(0x90, 0, 3, vertices(f.e, 0, 3, r))
    poner_vcd(f, {0: 1, 3: 1, 8: 1, POS: 2})
    poner_array(f, 0, 0x00100000, 12)
    f.dibujo(0x98, 0, 4, vertices(f.e, 0, 4, r))


def h_nbt_directo(f, ram, r):
    poner_vcd(f, {POS: 1, NRM: 1})
    for fmt in (1, 3, 4):
        poner_vat(f, 2, vat(nrm=(1, fmt, 0)))
        f.dibujo(0x90, 2, 3, vertices(f.e, 2, 3, r))
    poner_vat(f, 2, vat(nrm=(1, 3, 1)))             # NBT3 en directo: 9 componentes, como NBT
    f.dibujo(0x90, 2, 3, vertices(f.e, 2, 3, r))


def h_nbt_indice(f, ram, r):
    poner_array(f, 1, 0x00200000, 36)
    for t in (2, 3):
        poner_vcd(f, {POS: 1, NRM: t})
        poner_vat(f, 3, vat(nrm=(1, 3, 0)))
        f.dibujo(0x90, 3, 3, vertices(f.e, 3, 3, r, lambda i, k, j: 5 * k + 1))


def h_nbt3_i8(f, ram, r):
    poner_array(f, 1, 0x00200000, 6)
    poner_vcd(f, {POS: 1, NRM: 2, CLR0: 1})
    poner_vat(f, 3, vat(nrm=(1, 3, 1)))
    f.dibujo(0x90, 3, 3, vertices(f.e, 3, 3, r, lambda i, k, j: 3 * k + j + (20 if j == 2 else 0)))


def h_nbt3_i16(f, ram, r):
    poner_array(f, 1, 0x00200000, 18)
    poner_vcd(f, {POS: 2, NRM: 3})
    poner_array(f, 0, 0x00300000, 12)
    poner_vat(f, 4, vat(nrm=(1, 1, 1)))
    f.dibujo(0x98, 4, 5, vertices(f.e, 4, 5, r, lambda i, k, j: (1000 * k + j * 7) if i == NRM else k))


def h_dibujo_0_vertices(f, ram, r):
    arrays_validos(f)
    poner_vcd(f, {POS: 3, NRM: 2, TEX0: 1})
    poner_vat(f, 0, vat())
    f.dibujo(0x90, 0, 0, b"")
    f.dibujo(0x80, 0, 0, b"")
    f.nop()


def h_dibujo_sin_atributos(f, ram, r):
    f.dibujo(0xB8, 0, 5, b"")
    f.dibujo(0x88, 7, 0, b"")


def h_dibujo_indice_fuera(f, ram, r):
    poner_vcd(f, {POS: 2})
    poner_vat(f, 0, vat(pos=(1, 4, 0)))
    poner_array(f, 0, 0x017FFF00, 12)
    f.dibujo(0x90, 0, 3, bytes([0, 1, 2]))         # 0x017fff18 + 12 ≤ fin: válido
    f.dibujo(0x90, 0, 3, bytes([0, 255 - 1, 2]))   # 0x017fff00 + 254·12: fuera


# RKO (23/10/26 17:19) — T7.5 (R1): el elemento acaba justo en el final de la vista y 1 byte después (mutante «fin - 1»)
def h_dibujo_array_borde_1(f, ram, r):
    poner_vcd(f, {POS: 2})
    poner_vat(f, 0, vat(pos=(1, 4, 0)))
    poner_array(f, 0, 0x017FFFF4, 12)
    f.dibujo(0x90, 0, 1, bytes([0]))               # 0x017ffff4 + 12 = fin: válido
    poner_array(f, 0, 0x017FFFF5, 12)
    f.dibujo(0x90, 0, 1, bytes([0]))               # 0x017ffff5 + 12 = fin + 1: fuera


# RKO (23/10/26 17:19) — T7.5 (R1): la máscara física es de 30 bits (gxdec.h): 0x2… y 0x6… no caen en MEM1
def h_bit29_fuera(f, ram, r):
    ram.poner(0x00100000, bytes(32))
    f.calldl(0x40100000, 32)
    f.calldl(0x20100000, 32)


def h_dibujo_array_fuera(f, ram, r):
    poner_vcd(f, {POS: 1, TEX0: 3})
    poner_vat(f, 0, vat())
    poner_array(f, 4, 0x01F00000, 8)
    f.bp(0x00, 0x10)
    f.dibujo(0x90, 0, 3, vertices(f.e, 0, 3, r))


def h_inval_metrics(f, ram, r):
    f.inval()
    f.metrics()
    f.inval()
    f.nop()
    f.metrics()


def h_frame_tipico(f, ram, r):
    # como un frame de HSD: estado, matrices, arrays, una DL de un modelo, una copia y el fin
    f.bp(0x00, 0x000431)
    f.bp(0x40, 0x000017)
    f.bp(0x41, 0x0006A0)
    f.bp(0xFE, 0x00FFFF)
    f.bp(0x42, 0x000000)
    f.xf(0x0000, [0x3F800000, 0, 0, 0, 0, 0x3F800000, 0, 0, 0, 0, 0x3F800000, 0xC3480000])
    f.cp(0x30, 0x00000000)
    f.xf(0x1018, [0])
    poner_vcd(f, {0: 1, POS: 3, NRM: 3, CLR0: 1, TEX0: 3})
    poner_vat(f, 1, vat(pos=(1, 3, 10), nrm=(0, 1, 0), clr0=(1, 5), tex=[(1, 3, 12)] + [(0, 0, 0)] * 7))
    poner_array(f, 0, 0x00180000, 6)
    poner_array(f, 1, 0x00190000, 3)
    poner_array(f, 4, 0x001A0000, 4)
    f.inval()

    def modelo(s):
        s.dibujo(0x98, 1, 10, vertices(s.e, 1, 10, r, lambda i, k, j: 40 + k))
        s.dibujo(0x90, 1, 6, vertices(s.e, 1, 6, r, lambda i, k, j: 3 * k + i))
    f.calldl(0x00400000, dl(f.e, ram, 0x00400000, modelo))
    for reg, v in ((0x49, 0x000000), (0x4A, 0x0EF27F), (0x4D, 0x000028), (0x4B, 0x007F80), (0x4E, 0x000100),
                   (0x52, 0x004803)):
        f.bp(reg, v)
    f.bp(0x45, 0x000002)


HECHOS = [v for k, v in sorted(globals().items()) if k.startswith("h_") and callable(v)]


# RKO (23/10/26 16:59) — T7.5: lo que el contrato no fija. El texto es el del oráculo, que sigue al hardware (Dolphin/SDK)
# en cada punto; gxdec da lo mismo desde su versión de las 16:59, así que entran en el corpus (d_*) para que no se mueva.
def d_xf_bits_altos(f, ram, r):
    f.crudo(bytes.fromhex("1000f01008") + bytes.fromhex("00000001"))   # cuenta de 4 bits (Dolphin): 1 palabra
    f.nop()


def d_bp_fe_doble(f, ram, r):
    f.bp(0x41, 0x00100A)
    f.bp(0xFE, 0x00FF00)
    f.bp(0xFE, 0x0000FF)          # enmascarada por la anterior: 0000ff & 00ff00 → 000000
    f.bp(0x41, 0x123456)


def d_nbt3_sin_nbt(f, ram, r):
    poner_array(f, 1, 0x00200000, 6)
    poner_vcd(f, {POS: 1, NRM: 2})
    poner_vat(f, 0, vat(pos=(1, 4, 0), nrm=(0, 3, 1)))   # bit 31 sin bit 9: un índice (Dolphin)
    f.dibujo(0x90, 0, 3, bytes(13) * 3)


def d_indices_ff(f, ram, r):
    arrays_validos(f)
    poner_vcd(f, {POS: 2, CLR0: 3})
    poner_vat(f, 0, vat())
    f.dibujo(0x90, 0, 3, bytes([1, 0, 2, 0xFF, 0xFF, 0xFF, 3, 0, 4]))


def d_fmt5(f, ram, r):
    poner_vcd(f, {POS: 1})
    poner_vat(f, 0, vat(pos=(1, 5, 0)))           # formato 5: f32 en el hardware
    f.dibujo(0x90, 0, 1, bytes(12))
    f.nop()


def d_color6(f, ram, r):
    poner_vcd(f, {POS: 1, CLR0: 1})
    poner_vat(f, 0, vat(pos=(1, 4, 0), clr0=(1, 6)))
    f.dibujo(0x90, 0, 1, bytes(16))
    f.nop()


def d_paso_256(f, ram, r):
    poner_vcd(f, {POS: 2})
    poner_vat(f, 0, vat())
    poner_array(f, 0, 0x017F0000, 0x110)          # paso de 8 bits: 0x10
    f.dibujo(0x90, 0, 1, bytes([0xF0]))


def d_dibujo0_array_fuera(f, ram, r):
    poner_vcd(f, {POS: 2})
    poner_vat(f, 0, vat())
    poner_array(f, 0, 0x01F00000, 12)
    f.dibujo(0x90, 0, 0, b"")                       # sin vértices no se lee el array
    f.nop()


def d_borde_elemento(f, ram, r):
    poner_vcd(f, {POS: 2})
    poner_vat(f, 0, vat(pos=(1, 4, 0)))            # elemento de 12 bytes, paso 16
    poner_array(f, 0, 0x01800000 - 16 * 10 - 12, 16)
    f.dibujo(0x90, 0, 1, bytes([10]))               # base + 10·16 + 12 = fin: el hardware lee dentro
    f.nop()


def d_paso0_borde(f, ram, r):
    poner_vcd(f, {POS: 2})
    poner_vat(f, 0, vat(pos=(1, 4, 0)))
    poner_array(f, 0, 0x01800000 - 4, 0)
    f.dibujo(0x90, 0, 1, bytes([7]))                # paso 0: el hardware lee 12 bytes desde fin-4 → fuera
    f.nop()


def d_anidada_fuera(f, ram, r):
    ram.poner(0x00200000, bytes.fromhex("400200000000000020") + bytes(23))   # anidada y además fuera: -4
    f.calldl(0x00200000, 32)


def d_dir_4xxx(f, ram, r):
    ram.poner(0x00100000, bytes(32))
    f.calldl(0x40100000, 32)                         # gxdec_host: & 0x3fffffff


DUDOSOS = [v for k, v in sorted(globals().items()) if k.startswith("d_") and callable(v)]
SIN_HARDWARE = ("d_color6",)     # sin comprobar en el hardware: solo con --dudosos


# ---------------------------------------------------------------- aleatorios válidos
def _vat_al(r):
    nrm_cnt = r.randrange(2)
    return vat(pos=(r.randrange(2), r.randrange(5), r.randrange(32)),
               nrm=(nrm_cnt, r.randrange(5), nrm_cnt & r.randrange(2)),
               clr0=(r.randrange(2), r.randrange(6)), clr1=(r.randrange(2), r.randrange(6)),
               tex=[(r.randrange(2), r.randrange(5), r.randrange(32)) for _ in range(8)],
               bit30=r.randrange(2), bitb31=r.randrange(2))


def _vcd_al(r):
    t = {}
    for i in range(9):
        t[i] = 1 if r.random() < 0.25 else 0
    t[POS] = r.randrange(1, 4)
    for i in (NRM, CLR0, CLR1):
        t[i] = r.randrange(4) if r.random() < 0.6 else 0
    for i in range(TEX0, 21):
        t[i] = r.randrange(4) if r.random() < 0.3 else 0
    return t


class Gen:
    def __init__(self, r, ram):
        self.r = r
        self.ram = ram
        self.dl_cursor = 0x00800000

    def orden(self, f, prof):
        r = self.r
        e = f.e
        k = r.choices(("nop", "bp", "fe", "cp", "xf", "indx", "dib", "dl", "inval", "metrics"),
                      (4, 14, 4, 6, 8, 6, 26, 5 if prof == 0 else 0, 2, 1))[0]
        if k == "nop":
            f.nop(r.randrange(1, 4))
        elif k == "bp" or (k == "fe" and e.fe):
            f.bp(r.randrange(0xFE), r.randrange(1 << 24))
        elif k == "fe":
            f.bp(0xFE, r.randrange(1 << 24))
        elif k == "cp":
            c = r.randrange(5)
            if c == 0:
                f.cp(r.choice((0x30, 0x40)), r.randrange(1 << 32))
            elif c == 1:
                poner_vcd(f, _vcd_al(r))
            elif c == 2:
                v = r.randrange(8)
                regs = _vat_al(r)
                j = r.randrange(3)
                f.cp(0x70 + 0x10 * j + v, regs[j])
            else:
                i = r.randrange(16)
                poner_array(f, i, r.randrange(0x00100000, 0x00700000) & ~3, r.randrange(256))
        elif k == "xf":
            dir_ = r.choice((r.randrange(0x100), r.randrange(0x400, 0x460), r.randrange(0x500, 0x600),
                             r.randrange(0x600, 0x680), r.randrange(0x1000, 0x1058)))
            f.xf(dir_, [r.randrange(1 << 32) for _ in range(r.randrange(1, 17))])
        elif k == "indx":
            j = r.randrange(4)
            n = r.randrange(1, 17)
            indice = r.randrange(2000)
            base, paso = e.cp[0xAC + j] & 0x3FFFFFFF, e.cp[0xBC + j] & 0xFF
            self.ram.poner(base + indice * paso, bytes(r.randrange(256) for _ in range(4 * n)))
            f.indx(j, indice, n, r.randrange(0x1000))
        elif k == "dib":
            v = r.randrange(8)
            n = 0 if r.random() < 0.03 else r.randrange(1, 25)
            f.dibujo(r.choice(PRIMS), v, n, vertices(e, v, n, r))
        elif k == "dl":
            dir_ = self.dl_cursor

            def llenar(s):
                for _ in range(r.randrange(1, 10)):
                    self.orden(s, 1)
            tam = dl(e, self.ram, dir_, llenar)
            self.dl_cursor += tam + 32 * r.randrange(3)
            f.calldl(dir_ | r.choice((0, 0, 0, 0x80000000)), tam)
        elif k == "inval":
            f.inval()
        else:
            f.metrics()


def aleatorio(sem, f, ram):
    r = random.Random(sem)
    g = Gen(r, ram)
    arrays_validos(f, r)
    poner_vcd(f, _vcd_al(r))
    for v in range(8):
        poner_vat(f, v, _vat_al(r))
    for _ in range(r.randrange(3, 40)):
        g.orden(f, 0)


# ---------------------------------------------------------------- escritura
ESCRITOS = []


def escribir(dir_, nombre, fifo, ram):
    ESCRITOS.append(nombre)
    mem = gxfifo.Memoria()
    rb = ram.bytes()
    with open(os.path.join(dir_, nombre + ".fifo"), "wb") as h:
        h.write(fifo)
    with open(os.path.join(dir_, nombre + ".ram"), "wb") as h:
        h.write(rb)
    p = os.path.join(dir_, nombre + ".ram")
    mem.cargar(p)
    lineas = gxfifo.volcar(mem, bytes(fifo))
    with open(os.path.join(dir_, nombre + ".txt"), "w", encoding="utf-8") as h:
        h.write("".join(ln + "\n" for ln in lineas))
    return lineas


def escribir_lista(dir_):
    """casos.lst: los casos de esta generación (comparar no mira los que hayan quedado de otra en el mismo DIR)"""
    with open(os.path.join(dir_, "casos.lst"), "w", encoding="utf-8") as h:
        h.write("".join(n + "\n" for n in ESCRITOS))


def main(argv):
    dudosos = "--dudosos" in argv
    argv = [a for a in argv if a != "--dudosos"]
    if len(argv) != 1:
        sys.stderr.write("uso: corpus.py DIR [--dudosos]\n")
        return 2
    dir_ = argv[0]
    os.makedirs(dir_, exist_ok=True)
    if dudosos:
        for fn in DUDOSOS:
            f, ram = Fifo(Est()), Ram()
            fn(f, ram, random.Random(fn.__name__))
            escribir(dir_, fn.__name__, f.b, ram)
        escribir_lista(dir_)
        print("corpus: %d casos dudosos en %s" % (len(DUDOSOS), dir_))
        return 0
    fallos = 0
    for nombre, (fn, esperado) in A_MANO.items():
        f, ram = Fifo(Est()), Ram()
        fn(f, ram)
        lineas = escribir(dir_, nombre, f.b, ram)
        if lineas != esperado.split("\n"):
            fallos += 1
            sys.stderr.write("corpus: %s no da el texto calculado a mano\n  esperado: %r\n  oráculo:  %r\n"
                             % (nombre, esperado.split("\n"), lineas))
    fijados = [fn for fn in DUDOSOS if fn.__name__ not in SIN_HARDWARE]
    for fn in HECHOS + fijados:
        f, ram = Fifo(Est()), Ram()
        fn(f, ram, random.Random(fn.__name__))
        escribir(dir_, fn.__name__, f.b, ram)
    errores = 0
    for sem in range(N_ALEATORIOS):
        f, ram = Fifo(Est()), Ram()
        aleatorio(sem, f, ram)
        lineas = escribir(dir_, "r_%04d" % sem, f.b, ram)
        if lineas and lineas[-1].startswith("ERROR"):
            errores += 1
            sys.stderr.write("corpus: r_%04d no es válido: %s\n" % (sem, lineas[-1]))
    escribir_lista(dir_)
    total = len(A_MANO) + len(HECHOS) + len(fijados) + N_ALEATORIOS
    print("corpus: %d casos en %s (%d a mano con texto comprobado, %d hechos a mano, %d de lo que el contrato no fija, "
          "%d aleatorios)" % (total, dir_, len(A_MANO), len(HECHOS), len(fijados), N_ALEATORIOS))
    return 1 if fallos or errores else 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
