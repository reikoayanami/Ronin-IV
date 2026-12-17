#!/usr/bin/env python3
# RKO (23/10/26 16:49) — T7.5: oráculo independiente de gxdec (port/src/gfx/gxdec.h) en Python, solo con la biblioteca
# estándar. Se escribió a partir del contrato (gxdec.h y su texto canónico) y del hardware (SDK casado en libs/dolphin/src/gx,
# __gx.h; aurora y Dolphin como referencia de lectura), SIN mirar gxdec.c, para que los dos se comparen línea a línea.
#
# Órdenes:
#   gxfifo.py texto CASO.fifo [CASO.ram]        el texto canónico del frame, igual que gxdec_volcar
#   gxfifo.py desensamblar CASO.fifo [CASO.ram] para personas: nombres de BP/CP/XF y los vértices decodificados
#   gxfifo.py comparar DIR BIN                  ejecuta «BIN caso.fifo caso.ram» por cada caso de DIR/casos.lst (o cada
#                                               DIR/*.fifo si no está) y lo compara con DIR/caso.txt; rc 0 si todos iguales
#   gxfifo.py dff info F.dff                    (RKO 23/10/26 19:01 — T7.6) FIFO log de Dolphin: cabecera, estado grabado
#                                               (BP, CP, XF, regs XF), crc de la TMEM y de cada FIFO, y las actualizaciones
#   gxfifo.py dff texto F.dff N|-               texto canónico del frame N (o de todos, con «FRAME n»): registro grabado,
#                                               frames anteriores recorridos y actualizaciones aplicadas en su posición
#                                               (oráculo de port/src/gfx/dff.c, escrito solo desde Dolphin; ver «.dff» abajo)
# CASO.ram: trozos seguidos de [u32 BE dirección física][u32 BE longitud][bytes] sobre una vista de 0x01800000 bytes a cero.
import os
import struct
import subprocess
import sys

VISTA = 0x01800000                      # MEM1
ERR_OPCODE, ERR_CORTA, ERR_MEMORIA, ERR_DL_ANIDADA = -1, -2, -3, -4

PRIMS = {0x80: "QUADS", 0x88: "QUADS2", 0x90: "TRIANGLES", 0x98: "TRISTRIP", 0xA0: "TRIFAN", 0xA8: "LINES",
         0xB0: "LINESTRIP", 0xB8: "POINTS"}
ATTRS = (["PNMTXIDX"] + ["TEX%dMTXIDX" % i for i in range(8)] + ["POS", "NRM", "CLR0", "CLR1"]
         + ["TEX%d" % i for i in range(8)])
A_POS, A_NRM, A_CLR0, A_CLR1, A_TEX0 = 9, 10, 11, 12, 13
TAM_COMP = (1, 1, 2, 2, 4, 4, 4, 4)     # u8 s8 u16 s16 f32; 5-7 (inválidos) se leen como f32 en el hardware (Dolphin)
TAM_COLOR = (2, 3, 4, 2, 3, 4, 4, 4)    # RGB565 RGB8 RGBX8 RGBA4 RGBA6 RGBA8 (6-7 inválidos)
# TEX t: (registro VAT 0=A 1=B 2=C, bit de cnt, bit de fmt, (registro, bit) de frac)
VAT_TEX = ((0, 21, 22, (0, 25)), (1, 0, 1, (1, 4)), (1, 9, 10, (1, 13)), (1, 18, 19, (1, 22)),
           (1, 27, 28, (2, 0)), (2, 5, 6, (2, 9)), (2, 14, 15, (2, 18)), (2, 23, 24, (2, 27)))


def u16(b, o):
    return (b[o] << 8) | b[o + 1]


def u32(b, o):
    return (b[o] << 24) | (b[o + 1] << 16) | (b[o + 2] << 8) | b[o + 3]


class Memoria:
    """La vista de la RAM de consola: la física 0 en el byte 0."""

    def __init__(self, tam=VISTA):
        self.b = bytearray(tam)

    def cargar(self, ruta):
        d = open(ruta, "rb").read()
        o = 0
        while o + 8 <= len(d):
            dir_, n = struct.unpack_from(">II", d, o)
            o += 8
            if dir_ + n > len(self.b) or o + n > len(d):
                raise SystemExit("%s: trozo fuera de la vista o cortado (%08x, %d)" % (ruta, dir_, n))
            self.b[dir_:dir_ + n] = d[o:o + n]
            o += n
        if o != len(d):
            raise SystemExit("%s: cola de %d bytes sin cabecera" % (ruta, len(d) - o))
        return self

    def host(self, dir_, n):
        """física o virtual (0x8…/0xC…) → desplazamiento en la vista; None si [dir, dir+n) se sale"""
        return self.rango(dir_ & 0x3FFFFFFF, n)

    def rango(self, f, n):
        """física ya traducida → desplazamiento; None si [f, f+n) se sale"""
        return f if f + n <= len(self.b) else None


class Attr:
    __slots__ = ("tipo", "cnt", "fmt", "frac", "nbt3", "tam", "desp", "array")

    def __init__(self):
        self.tipo = self.cnt = self.fmt = self.frac = self.nbt3 = self.tam = self.desp = self.array = 0


def tam_directo(i, cnt, fmt, nbt3=0):
    """bytes del atributo i en directo (también el tamaño de un elemento de su array)"""
    if i <= 8:
        return 1
    if i == A_POS:
        return (3 if cnt else 2) * TAM_COMP[fmt]
    if i == A_NRM:
        return (9 if cnt else 3) * TAM_COMP[fmt]
    if i in (A_CLR0, A_CLR1):
        return TAM_COLOR[fmt]
    return (2 if cnt else 1) * TAM_COMP[fmt]


def formato_vtx(cp, vat):
    """(vsz, [21 Attr]) del VAT vat con el VCD actual (bits de libs/dolphin/src/gx/GXAttr.c)"""
    lo, hi = cp[0x50], cp[0x60]
    va = (cp[0x70 + vat], cp[0x80 + vat], cp[0x90 + vat])
    out = []
    desp = 0
    for i in range(21):
        a = Attr()
        if i <= 8:
            a.tipo = (lo >> i) & 1
        elif i == A_POS:
            a.tipo = (lo >> 9) & 3
            a.cnt, a.fmt, a.frac = va[0] & 1, (va[0] >> 1) & 7, (va[0] >> 4) & 31
        elif i == A_NRM:
            a.tipo = (lo >> 11) & 3
            a.cnt, a.fmt = (va[0] >> 9) & 1, (va[0] >> 10) & 7
            # NBT3 (bit 31 de VAT_A) solo cuenta con NBT (bit 9), como en Dolphin; el SDK pone siempre los dos
            a.nbt3 = 1 if (a.cnt and (va[0] >> 31) & 1 and a.tipo >= 2) else 0
        elif i in (A_CLR0, A_CLR1):
            k = i - A_CLR0
            a.tipo = (lo >> (13 + 2 * k)) & 3
            a.cnt, a.fmt = (va[0] >> (13 + 4 * k)) & 1, (va[0] >> (14 + 4 * k)) & 7
        else:
            t = i - A_TEX0
            r, bc, bf, (rf, bfr) = VAT_TEX[t]
            a.tipo = (hi >> (2 * t)) & 3
            a.cnt, a.fmt, a.frac = (va[r] >> bc) & 1, (va[r] >> bf) & 7, (va[rf] >> bfr) & 31
        if a.tipo == 1:
            a.tam = tam_directo(i, a.cnt, a.fmt)
        elif a.tipo >= 2:
            a.tam = (a.tipo - 1) * (3 if a.nbt3 else 1)
            a.array = i - A_POS
        a.desp = desp
        desp += a.tam
        out.append(a)
    return desp, out


class Cmd:
    """una orden decodificada (los mismos campos que GxCmd)"""

    def __init__(self, tipo, op, prof, pos):
        self.tipo, self.op, self.prof, self.pos = tipo, op, prof, pos
        self.bytes = b""
        self.reg = self.valor = self.escrito = 0
        self.xf_dir = self.xf_n = 0
        self.xf_datos = []
        self.indx = self.indice = 0
        self.dl_dir = self.dl_tam = 0
        self.prim = self.vat = self.nvtx = self.vsz = 0
        self.vtx = b""
        self.attrs = None
        self.idx = {}          # atributo indexado → (mín, máx)


class Dec:
    def __init__(self, mem):
        self.mem = mem
        self.bp = [0] * 256
        self.mascara = 0xFFFFFF
        self.cp = [0] * 256
        self.xf_mem = [0] * 0x680
        self.xf_reg = [0] * 0x58
        self.err_pos = 0
        self.err_prof = 0

    def _xf(self, dir_, palabras):
        for k, w in enumerate(palabras):
            a = dir_ + k
            if a < 0x680:
                self.xf_mem[a] = w
            elif 0x1000 <= a < 0x1058:
                self.xf_reg[a - 0x1000] = w

    def _error(self, rc, pos, prof):
        self.err_pos, self.err_prof = pos, prof
        return rc

    def run(self, fifo, visita, antes=None):
        # RKO (23/10/26 18:37) — T7.6: «antes(pos, fin)» se llama antes de cada orden de la FIFO del frame (no de las DL), con
        # la posición de su primer byte y la de después del último (lo que quede si está cortada): el .dff aplica ahí sus
        # actualizaciones de memoria
        self._antes = antes
        return self._buf(fifo, 0, visita)

    def _largo(self, b, p):
        """fin de la orden que empieza en p con el registro actual (el del búfer si no cabe; p + 1 si es desconocida)"""
        n, op = len(b), b[p]
        if op == 0x08:
            ln = 6
        elif op == 0x61 or op in (0x20, 0x28, 0x30, 0x38):
            ln = 5
        elif op == 0x40:
            ln = 9
        elif op == 0x10:
            ln = 5 + 4 * (((b[p + 2] & 0xF) + 1) if p + 5 <= n else 0)
        elif 0x80 <= op <= 0xBF:
            ln = 3 + (u16(b, p + 1) * formato_vtx(self.cp, op & 7)[0] if p + 3 <= n else 0)
        else:
            ln = 1
        return min(p + ln, n)

    def _buf(self, b, prof, visita):
        n = len(b)
        p = 0
        while p < n:
            if prof == 0 and getattr(self, "_antes", None) is not None:
                self._antes(p, self._largo(b, p))
            op = b[p]
            if op == 0x00:
                c = Cmd("NOP", op, prof, p)
                ln = 1
            elif op in (0x44, 0x48):
                c = Cmd("METRICS" if op == 0x44 else "INVAL", op, prof, p)
                ln = 1
            elif op == 0x08:
                ln = 6
                if p + ln > n:
                    return self._error(ERR_CORTA, p, prof)
                c = Cmd("CP", op, prof, p)
                c.reg, c.valor = b[p + 1], u32(b, p + 2)
                self.cp[c.reg] = c.valor
            elif op == 0x61:
                ln = 5
                if p + ln > n:
                    return self._error(ERR_CORTA, p, prof)
                c = Cmd("BP", op, prof, p)
                w = u32(b, p + 1)
                c.reg, c.escrito = w >> 24, w & 0xFFFFFF
                c.valor = (self.bp[c.reg] & ~self.mascara & 0xFFFFFF) | (c.escrito & self.mascara)
                self.bp[c.reg] = c.valor
                # la máscara vale para la escritura BP siguiente; la propia 0xFE la deja puesta (Dolphin: bpmem[0xFE])
                self.mascara = c.valor if c.reg == 0xFE else 0xFFFFFF
            elif op == 0x10:
                if p + 5 > n:
                    return self._error(ERR_CORTA, p, prof)
                w = u32(b, p + 1)
                cuenta = ((w >> 16) & 0xF) + 1      # 4 bits de cuenta (Dolphin: ((cmd2 >> 16) & 15) + 1)
                ln = 5 + 4 * cuenta
                if p + ln > n:
                    return self._error(ERR_CORTA, p, prof)
                c = Cmd("XF", op, prof, p)
                c.xf_dir, c.xf_n = w & 0xFFFF, cuenta
                c.xf_datos = [u32(b, p + 5 + 4 * k) for k in range(cuenta)]
                self._xf(c.xf_dir, c.xf_datos)
            elif op in (0x20, 0x28, 0x30, 0x38):
                ln = 5
                if p + ln > n:
                    return self._error(ERR_CORTA, p, prof)
                w = u32(b, p + 1)
                k = (op - 0x20) >> 3
                c = Cmd("XF_INDX", op, prof, p)
                c.indx, c.indice = k, w >> 16
                c.xf_n, c.xf_dir = ((w >> 12) & 0xF) + 1, w & 0xFFF
                base, paso = self.cp[0xA0 + 12 + k], self.cp[0xB0 + 12 + k] & 0xFF
                h = self.mem.rango((base & 0x3FFFFFFF) + c.indice * paso, 4 * c.xf_n)
                if h is None:
                    return self._error(ERR_MEMORIA, p, prof)
                c.xf_datos = [u32(self.mem.b, h + 4 * j) for j in range(c.xf_n)]
                self._xf(c.xf_dir, c.xf_datos)
            elif op == 0x40:
                ln = 9
                if p + ln > n:
                    return self._error(ERR_CORTA, p, prof)
                if prof > 0:
                    return self._error(ERR_DL_ANIDADA, p, prof)
                c = Cmd("CALL_DL", op, prof, p)
                # RKO (23/10/26 17:15) — T7.5 (R1): el CP ignora los 5 bits bajos de dirección y tamaño de una DL (Dolphin,
                # OpcodeDecoder: «Force 32-byte alignment», address & ~31 y size & ~31); se guardan los efectivos
                c.dl_dir, c.dl_tam = u32(b, p + 1) & ~31 & 0xFFFFFFFF, u32(b, p + 5) & ~31 & 0xFFFFFFFF
                h = self.mem.host(c.dl_dir, c.dl_tam)
                if h is None:
                    return self._error(ERR_MEMORIA, p, prof)
                c.bytes = bytes(b[p:p + ln])
                if visita(self, c):
                    return 1
                rc = self._buf(bytes(self.mem.b[h:h + c.dl_tam]), prof + 1, visita)
                if rc:
                    return rc
                f = Cmd("FIN_DL", 0, prof, p)
                if visita(self, f):
                    return 1
                p += ln
                continue
            elif 0x80 <= op <= 0xBF:
                if p + 3 > n:
                    return self._error(ERR_CORTA, p, prof)
                c = Cmd("DIBUJO", op, prof, p)
                c.prim, c.vat, c.nvtx = op & 0xF8, op & 7, u16(b, p + 1)
                c.vsz, c.attrs = formato_vtx(self.cp, c.vat)
                ln = 3 + c.nvtx * c.vsz
                if p + ln > n:
                    return self._error(ERR_CORTA, p, prof)
                c.vtx = bytes(b[p + 3:p + ln])
                for i, a in enumerate(c.attrs):
                    if a.tipo < 2 or c.nvtx == 0:
                        continue
                    isz = a.tipo - 1
                    idx = []
                    for v in range(c.nvtx):
                        o = v * c.vsz + a.desp
                        for k in range(3 if a.nbt3 else 1):
                            q = o + k * isz
                            idx.append(c.vtx[q] if isz == 1 else u16(c.vtx, q))
                    lo, hi = min(idx), max(idx)
                    c.idx[i] = (lo, hi)
                    base, paso = self.cp[0xA0 + a.array] & 0x3FFFFFFF, self.cp[0xB0 + a.array] & 0xFF
                    ini = base + lo * paso
                    fin = base + hi * paso + tam_directo(i, a.cnt, a.fmt)
                    if self.mem.rango(ini, fin - ini) is None:
                        return self._error(ERR_MEMORIA, p, prof)
            else:
                return self._error(ERR_OPCODE, p, prof)
            c.bytes = bytes(b[p:p + ln])
            if visita(self, c):
                return 1
            p += ln
        return 0


def texto(c):
    """la línea canónica de una orden (gxdec_texto), sin sangría"""
    t = c.tipo
    if t in ("NOP", "INVAL", "METRICS"):
        return t
    if t == "FIN_DL":
        return "FINDL"
    if t == "BP":
        return "BP %02x %06x" % (c.reg, c.valor)
    if t == "CP":
        return "CP %02x %08x" % (c.reg, c.valor)
    if t == "XF":
        return "XF %04x %d : %s" % (c.xf_dir, c.xf_n, " ".join("%08x" % w for w in c.xf_datos))
    if t == "XF_INDX":
        return "XFIDX %s %04x %d i=%d : %s" % ("ABCD"[c.indx], c.xf_dir, c.xf_n, c.indice,
                                                " ".join("%08x" % w for w in c.xf_datos))
    if t == "CALL_DL":
        return "CALLDL %08x %d" % (c.dl_dir, c.dl_tam)
    s = "DIBUJO %s vat=%d n=%d vsz=%d" % (PRIMS[c.prim], c.vat, c.nvtx, c.vsz)
    if c.idx:
        s += " idx=" + ",".join("%s:%d-%d" % (ATTRS[i], lo, hi) for i, (lo, hi) in sorted(c.idx.items()))
    return s


def sangria(c):
    return "  " * (c.prof if c.tipo != "FIN_DL" else 0)


def volcar(mem, fifo):
    """las líneas de gxdec_volcar (con la sangría de las DL y el ERROR final)"""
    lineas = []

    def v(_d, c):
        lineas.append(sangria(c) + texto(c))
        return 0
    d = Dec(mem)
    rc = d.run(fifo, v)
    if rc:
        # sangrado con la profundidad del error: la posición es del búfer de la DL, no de la FIFO
        lineas.append("  " * d.err_prof + "ERROR %d @%x" % (rc, d.err_pos))
    return lineas


# ---------------------------------------------------------------- desensamblado para personas
def _nombres_bp():
    n = {0x00: "genMode", 0x0F: "IND_IMASK", 0x20: "SU_SCIS0", 0x21: "SU_SCIS1", 0x22: "SU_LPSIZE", 0x23: "SU_PERF",
         0x24: "RAS_PERF", 0x25: "RAS1_SS0", 0x26: "RAS1_SS1", 0x27: "RAS1_IREF", 0x40: "PE_ZMODE", 0x41: "PE_CMODE0",
         0x42: "PE_CMODE1", 0x43: "PE_CONTROL", 0x44: "PE_FIELD_MASK", 0x45: "PE_DONE", 0x46: "PE_CLOCK",
         0x47: "PE_TOKEN", 0x48: "PE_TOKEN_INT", 0x49: "PE_COPY_SRC_ADDR", 0x4A: "PE_COPY_SRC_SIZE",
         0x4B: "PE_COPY_DST_BASE", 0x4D: "PE_COPY_DST_STRIDE", 0x4E: "PE_COPY_SCALE", 0x4F: "PE_COPY_CLEAR_AR",
         0x50: "PE_COPY_CLEAR_GB", 0x51: "PE_COPY_CLEAR_Z", 0x52: "PE_COPY_EXECUTE", 0x53: "PE_COPY_VFILTER0",
         0x54: "PE_COPY_VFILTER1", 0x55: "PE_XBOUND", 0x56: "PE_YBOUND", 0x57: "PE_PERFMODE", 0x58: "PE_CHICKEN",
         0x59: "PE_QUAD_OFFSET", 0x60: "TX_LOADBLOCK0", 0x61: "TX_LOADBLOCK1", 0x62: "TX_LOADBLOCK2",
         0x63: "TX_LOADBLOCK3", 0x64: "TX_LOADTLUT0", 0x65: "TX_LOADTLUT1", 0x66: "TX_INVALTAGS", 0x67: "TX_PERFMODE",
         0x68: "PE_FIELD_MODE", 0x69: "TX_REFRESH", 0xE8: "TEV_FOG_RANGE", 0xEE: "TEV_FOG_PARAM_0",
         0xEF: "TEV_FOG_PARAM_1", 0xF0: "TEV_FOG_PARAM_2", 0xF1: "TEV_FOG_PARAM_3", 0xF2: "TEV_FOG_COLOR",
         0xF3: "TEV_ALPHAFUNC", 0xF4: "TEV_Z_ENV_0", 0xF5: "TEV_Z_ENV_1", 0xFE: "BP_MASK"}
    for k in range(4):
        n[0x01 + k] = "PE_COPY_FILT%d" % k
    for m in range(3):
        for j, l in enumerate("ABC"):
            n[0x06 + 3 * m + j] = "IND_MTX%s%d" % (l, m)
    for k in range(16):
        n[0x10 + k] = "IND_CMD%d" % k
        n[0xC0 + 2 * k] = "TEV_COLOR_ENV_%d" % k
        n[0xC1 + 2 * k] = "TEV_ALPHA_ENV_%d" % k
    for k in range(8):
        n[0x28 + k] = "RAS1_TREF%d" % k
        n[0x30 + 2 * k] = "SU_SSIZE%d" % k
        n[0x31 + 2 * k] = "SU_TSIZE%d" % k
        n[0xF6 + k] = "TEV_KSEL_%d" % k
    for base, nom in ((0x80, "TX_SETMODE0"), (0x84, "TX_SETMODE1"), (0x88, "TX_SETIMAGE0"), (0x8C, "TX_SETIMAGE1"),
                      (0x90, "TX_SETIMAGE2"), (0x94, "TX_SETIMAGE3"), (0x98, "TX_SETTLUT")):
        for k in range(4):
            n[base + k] = "%s_I%d" % (nom, k)
            n[base + 0x20 + k] = "%s_I%d" % (nom, k + 4)
    for k in range(4):
        n[0xE0 + 2 * k] = "TEV_REGISTERL_%d" % k
        n[0xE1 + 2 * k] = "TEV_REGISTERH_%d" % k
    for k in range(5):
        n[0xE9 + k] = "TEV_FOG_RANGE_K%d" % k
    return n


NOMBRES_BP = _nombres_bp()
ARRAYS = ["POS", "NRM", "CLR0", "CLR1"] + ["TEX%d" % i for i in range(8)] + ["XF_A", "XF_B", "XF_C", "XF_D"]


def nombre_cp(r):
    if r == 0x30:
        return "MATINDEX_A"
    if r == 0x40:
        return "MATINDEX_B"
    if r == 0x50:
        return "VCD_LO"
    if r == 0x60:
        return "VCD_HI"
    for base, nom in ((0x70, "VAT_A"), (0x80, "VAT_B"), (0x90, "VAT_C")):
        if base <= r < base + 8:
            return "%s%d" % (nom, r - base)
    if 0xA0 <= r < 0xB0:
        return "ARRAY_BASE_%s" % ARRAYS[r - 0xA0]
    if 0xB0 <= r < 0xC0:
        return "ARRAY_STRIDE_%s" % ARRAYS[r - 0xB0]
    return "CP_%02x?" % r


NOMBRES_XF = {0x1000: "ERROR", 0x1001: "DIAG", 0x1002: "STATE0", 0x1003: "STATE1", 0x1004: "CLOCK",
              0x1005: "CLIPDISABLE", 0x1006: "PERF0", 0x1007: "PERF1", 0x1008: "INVTXSPEC", 0x1009: "NUMCOLORS",
              0x100A: "AMBIENT0", 0x100B: "AMBIENT1", 0x100C: "MATERIAL0", 0x100D: "MATERIAL1",
              0x100E: "COLOR0CNTRL", 0x100F: "COLOR1CNTRL", 0x1010: "ALPHA0CNTRL", 0x1011: "ALPHA1CNTRL",
              0x1012: "DUALTEXTRAN", 0x1018: "MATINDEX_A", 0x1019: "MATINDEX_B", 0x101A: "VP_SCALE_X",
              0x101B: "VP_SCALE_Y", 0x101C: "VP_SCALE_Z", 0x101D: "VP_OFFSET_X", 0x101E: "VP_OFFSET_Y",
              0x101F: "VP_OFFSET_Z", 0x1020: "PROJ_A", 0x1021: "PROJ_B", 0x1022: "PROJ_C", 0x1023: "PROJ_D",
              0x1024: "PROJ_E", 0x1025: "PROJ_F", 0x1026: "PROJ_ORTHO", 0x103F: "NUMTEX"}
for _k in range(8):
    NOMBRES_XF[0x1040 + _k] = "TEX%d_INFO" % _k
    NOMBRES_XF[0x1050 + _k] = "DUALTEX%d_INFO" % _k


def nombre_xf(a):
    if a < 0x100:
        return "MTX_POSTEX[%d].%d" % (a // 4, a % 4)          # filas de 4 palabras
    if 0x400 <= a < 0x460:
        return "MTX_NRM[%d]" % ((a - 0x400) // 3)
    if 0x500 <= a < 0x600:
        return "MTX_POST[%d].%d" % ((a - 0x500) // 4, a % 4)
    if 0x600 <= a < 0x680:
        return "LUZ%d.%d" % ((a - 0x600) // 16, (a - 0x600) % 16)
    return NOMBRES_XF.get(a, "XF_%04x?" % a)


def _f32(w):
    return struct.unpack(">f", struct.pack(">I", w))[0]


def _comp(b, o, fmt):
    if fmt == 0:
        return b[o]
    if fmt == 1:
        return b[o] - 256 if b[o] & 0x80 else b[o]
    if fmt == 2:
        return u16(b, o)
    if fmt == 3:
        v = u16(b, o)
        return v - 0x10000 if v & 0x8000 else v
    return _f32(u32(b, o))


def _color(b, o, fmt):
    if fmt == 0:
        v = u16(b, o)
        r, g, bl = (v >> 11) & 31, (v >> 5) & 63, v & 31
        return "#%02x%02x%02xff" % ((r << 3) | (r >> 2), (g << 2) | (g >> 4), (bl << 3) | (bl >> 2))
    if fmt == 1:
        return "#%02x%02x%02xff" % (b[o], b[o + 1], b[o + 2])
    if fmt == 2:
        return "#%02x%02x%02xff" % (b[o], b[o + 1], b[o + 2])
    if fmt == 3:
        v = u16(b, o)
        return "#" + "".join("%02x" % (((v >> s) & 15) * 17) for s in (12, 8, 4, 0))
    if fmt == 4:
        v = (b[o] << 16) | (b[o + 1] << 8) | b[o + 2]
        return "#" + "".join("%02x" % ((((v >> s) & 63) << 2) | (((v >> s) & 63) >> 4)) for s in (18, 12, 6, 0))
    return "#%02x%02x%02x%02x" % (b[o], b[o + 1], b[o + 2], b[o + 3])


def _valor(i, a, b, o):
    """el valor de un atributo directo (o de un elemento de su array) en texto"""
    if i <= 8:
        return "%d" % b[o]
    if i in (A_CLR0, A_CLR1):
        return _color(b, o, a.fmt)
    cs = TAM_COMP[a.fmt]
    nc = tam_directo(i, a.cnt, a.fmt) // cs
    if i == A_NRM:
        esc = 1 << (6 if cs == 1 else 14)
    else:
        esc = 1 << a.frac
    vals = []
    for k in range(nc):
        x = _comp(b, o + k * cs, a.fmt)
        vals.append("%g" % (x if a.fmt >= 4 else x / esc))
    return "(" + ", ".join(vals) + ")"


def _vcd(lo, hi):
    tipos = ("-", "dir", "i8", "i16")
    p = []
    for i in range(21):
        t = ((lo >> i) & 1) if i <= 8 else ((lo >> (9 + 2 * (i - 9))) & 3 if i <= 12 else (hi >> (2 * (i - 13))) & 3)
        if t:
            p.append("%s=%s" % (ATTRS[i], tipos[t]))
    return " ".join(p) or "(vacío)"


def _vat(cp, vat):
    fc = ("u8", "s8", "u16", "s16", "f32", "f5?", "f6?", "f7?")
    fcl = ("RGB565", "RGB8", "RGBX8", "RGBA4", "RGBA6", "RGBA8", "c6?", "c7?")
    _, at = formato_vtx(dict(enumerate(cp)) | {0x50: 0x1FFFF, 0x60: 0x5555}, vat)   # todo directo: ver cada campo
    va = cp[0x70 + vat]
    p = ["POS=%s,%s,frac%d" % (("XY", "XYZ")[at[A_POS].cnt], fc[at[A_POS].fmt], at[A_POS].frac),
         "NRM=%s,%s" % (("N", "NBT3" if (va >> 31) & 1 else "NBT")[at[A_NRM].cnt], fc[at[A_NRM].fmt]),
         "CLR0=%s,%s" % (("RGB", "RGBA")[at[A_CLR0].cnt], fcl[at[A_CLR0].fmt]),
         "CLR1=%s,%s" % (("RGB", "RGBA")[at[A_CLR1].cnt], fcl[at[A_CLR1].fmt])]
    for t in range(8):
        a = at[A_TEX0 + t]
        p.append("TEX%d=%s,%s,frac%d" % (t, ("S", "ST")[a.cnt], fc[a.fmt], a.frac))
    return " ".join(p)


def desensamblar(mem, fifo, out):
    nops = []                     # NOP seguidos: se escriben juntos

    def soltar_nops():
        if nops:
            s = "  " * nops[0].prof
            out.write("%s@%04x  NOP%s\n" % (s, nops[0].pos, " ×%d" % len(nops) if len(nops) > 1 else ""))
            del nops[:]

    def v(d, c):
        if c.tipo == "NOP" and (not nops or nops[0].prof == c.prof):
            nops.append(c)
            return 0
        soltar_nops()
        if c.tipo == "NOP":
            nops.append(c)
            return 0
        s = "  " * c.prof
        pre = "%s@%04x  " % (s, c.pos)
        t = c.tipo
        if t == "BP":
            m = "" if c.escrito == c.valor else "  (escrito %06x, máscara)" % c.escrito
            out.write("%sBP %02x %-18s = %06x%s\n" % (pre, c.reg, NOMBRES_BP.get(c.reg, "BP_%02x?" % c.reg), c.valor, m))
        elif t == "CP":
            extra = ""
            if c.reg in (0x50, 0x60):
                extra = "  [VCD: " + _vcd(d.cp[0x50], d.cp[0x60]) + "]"
            elif 0x70 <= c.reg < 0xA0 and (c.reg & 0xF) < 8:
                extra = "  [vat %d: %s]" % (c.reg & 7, _vat(d.cp, c.reg & 7))
            out.write("%sCP %02x %-18s = %08x%s\n" % (pre, c.reg, nombre_cp(c.reg), c.valor, extra))
        elif t in ("XF", "XF_INDX"):
            if t == "XF":
                out.write("%sXF %04x, %d palabras\n" % (pre, c.xf_dir, c.xf_n))
            else:
                out.write("%sXFIDX %s (array %d) índice %d → XF %04x, %d palabras\n"
                          % (pre, "ABCD"[c.indx], 12 + c.indx, c.indice, c.xf_dir, c.xf_n))
            for k, w in enumerate(c.xf_datos):
                a = c.xf_dir + k
                f = "  %g" % _f32(w) if a < 0x1000 else ""
                out.write("%s        %04x %-18s %08x%s\n" % (s, a, nombre_xf(a), w, f))
        elif t == "CALL_DL":
            out.write("%sCALL_DL %08x, %d bytes\n" % (pre, c.dl_dir, c.dl_tam))
        elif t == "FIN_DL":
            out.write("%sFIN_DL\n" % s)
        elif t == "DIBUJO":
            out.write("%sDIBUJO %s vat=%d, %d vértices de %d bytes\n" % (pre, PRIMS[c.prim], c.vat, c.nvtx, c.vsz))
            for n in range(c.nvtx):
                o = n * c.vsz
                campos = []
                for i, a in enumerate(c.attrs):
                    if not a.tipo:
                        continue
                    if a.tipo == 1:
                        campos.append("%s=%s" % (ATTRS[i], _valor(i, a, c.vtx, o + a.desp)))
                        continue
                    isz = a.tipo - 1
                    base = d.cp[0xA0 + a.array] & 0x3FFFFFFF
                    paso = d.cp[0xB0 + a.array] & 0xFF
                    partes = []
                    for k in range(3 if a.nbt3 else 1):
                        q = o + a.desp + k * isz
                        ix = c.vtx[q] if isz == 1 else u16(c.vtx, q)
                        sub = Attr()
                        sub.cnt, sub.fmt, sub.frac = (0 if a.nbt3 else a.cnt), a.fmt, a.frac
                        eo = base + ix * paso + k * 3 * TAM_COMP[a.fmt] * a.nbt3
                        h = mem.rango(eo, tam_directo(i, sub.cnt, a.fmt))
                        partes.append("[%d]%s" % (ix, "→" + _valor(i, sub, mem.b, h) if h is not None else "→¿?"))
                    campos.append("%s=%s" % (ATTRS[i], " ".join(partes)))
                out.write("%s        v%d: %s\n" % (s, n, " ".join(campos)))
        else:
            out.write("%s%s\n" % (pre, texto(c)))
        return 0
    d = Dec(mem)
    rc = d.run(fifo, v)
    soltar_nops()
    if rc:
        out.write("ERROR %d @%x (profundidad %d)\n" % (rc, d.err_pos, d.err_prof))
    return rc


# ---------------------------------------------------------------- comparación con gxdec_volcar
def comparar(dir_, binario, maximo_detalle=40):
    lista = os.path.join(dir_, "casos.lst")      # la escribe corpus.py; sin ella, todos los *.fifo
    if os.path.exists(lista):
        casos = [ln.strip() for ln in open(lista, encoding="utf-8") if ln.strip()]
    else:
        casos = sorted(f[:-5] for f in os.listdir(dir_) if f.endswith(".fifo"))
    iguales, distintos = 0, []
    for caso in casos:
        base = os.path.join(dir_, caso)
        args = [binario, base + ".fifo"]
        if os.path.exists(base + ".ram"):
            args.append(base + ".ram")
        esperado = open(base + ".txt", encoding="utf-8").read().splitlines()
        try:
            r = subprocess.run(args, capture_output=True, timeout=30)
            obtenido = r.stdout.decode("utf-8", "replace").splitlines()
            # RKO (23/10/26 17:23) — T7.5 (R1): gxdec_volcar sale con 0 aunque el frame acabe en ERROR; con 2 (entrada
            # ilegible) o cualquier otro código no vale aunque la salida coincida (h_vacio espera un texto vacío)
            fallo = (None if r.returncode == 0 else "muerto por la señal %d" % -r.returncode if r.returncode < 0
                     else "salió con %d" % r.returncode)
        except subprocess.TimeoutExpired:
            obtenido, fallo = [], "más de 30 s"
        if fallo is None and obtenido == esperado:
            iguales += 1
            continue
        k = next((i for i in range(min(len(esperado), len(obtenido))) if esperado[i] != obtenido[i]),
                 min(len(esperado), len(obtenido)))
        e = esperado[k] if k < len(esperado) else "(fin)"
        o = obtenido[k] if k < len(obtenido) else "(fin)"
        distintos.append((caso, k + 1, e, o, fallo))
    print("gxfifo comparar: %d casos, %d iguales, %d distintos (%s)" % (len(casos), iguales, len(distintos), binario))
    for caso, ln, e, o, fallo in distintos[:maximo_detalle]:
        print("  %s: línea %d%s" % (caso, ln, " — " + fallo if fallo else ""))
        print("    oráculo: %s" % e)
        print("    gxdec:   %s" % o)
    if len(distintos) > maximo_detalle:
        print("  … y %d más" % (len(distintos) - maximo_detalle))
    return 0 if not distintos and casos else 1


# ---------------------------------------------------------------- FIFO logs de Dolphin (.dff)
# RKO (23/10/26 18:37) — T7.6 (R): oráculo del lector de .dff (port/src/gfx/dff.c) escrito SOLO desde el formato y el reproductor
# de Dolphin 2609 (Source/Core/Core/FifoPlayer/FifoDataFile.{h,cpp}, FifoPlayer.cpp, FifoRecorder.cpp; GPL-2.0+, leídos, no
# copiados), sin mirar dff.c. Estructuras empaquetadas en el orden de bytes del host que grabó (la firma lo dice):
#   cabecera de 128 bytes: firma, versión, lector mínimo (u32); BP, CP, XF y regs de XF (u64 desp + u32 n cada uno); lista de
#   frames (u64 + u32 n); banderas u32; TMEM (u64 + u32); MEM1 y MEM2 u32; id del juego char[8]; 24 reservados.
#   frame de 64: u64 desp FIFO, u32 tam, u32 fifoStart, u32 fifoEnd, u64 desp actualizaciones, u32 n, 32 reservados.
#   actualización de 24: u32 posición, u32 dirección, u64 desp datos, u32 tam, u8 tipo, 3 reservados.
# Carga (FifoDataFile::Load): se rechaza la firma mala y un lector mínimo > 6; BP/CP/XF/regs XF leen min(n, 256/256/4096/88)
# palabras; la TMEM (desde la versión 4) es SIEMPRE 1 MiB desde su desplazamiento (Dolphin no usa el tamaño de la cabecera para
# leer); MEM1/MEM2 de serie antes de la 5; id del juego desde la 6 (hasta 8 caracteres o el primer '\0').
# Reproducción (FifoPlayer::WriteFramePart/WriteMemory): las actualizaciones van en el orden del fichero; una se aplica cuando la
# FIFO escrita llega a su posición (estrictamente menor que el final de lo escrito): aquí, antes de la orden que contiene su
# posición; las de posición ≥ tamaño de la FIFO no se aplican nunca. Se escriben en la RAM en (dir & 0x01FFFFFF) (bit 28 = MEM2,
# que en GameCube no existe: se saltan); la vista de gxdec son los 24 MiB de MEM1 (lo que cae más allá no se ve).
DFF_FIRMA = 0x0D01F1F0
DFF_TMEM = 0x100000


class DffError(Exception):
    pass


def _crc(b):
    import zlib
    return zlib.crc32(b) & 0xFFFFFFFF


def dff_leer(d):
    """el .dff en un dict: cabecera, estado inicial y frames (con sus actualizaciones en el orden del fichero)"""
    if len(d) < 128:
        raise DffError("corto")
    if struct.unpack_from("<I", d, 0)[0] == DFF_FIRMA:
        e = "<"
    elif struct.unpack_from(">I", d, 0)[0] == DFF_FIRMA:
        e = ">"
    else:
        raise DffError("firma")
    (_firma, ver, vmin, bp_o, bp_n, cp_o, cp_n, xf_o, xf_n, xr_o, xr_n, fr_o, fr_n, banderas, tm_o, _tm_n, mem1, mem2,
     juego) = struct.unpack_from(e + "IIIQIQIQIQIQIIQIII8s", d, 0)
    if vmin > 6:
        raise DffError("version")

    def bloque(o, n):
        if o + n > len(d):
            raise DffError("fuera")
        return d[o:o + n]

    def palabras(o, n, maximo):
        k = min(n, maximo)
        w = list(struct.unpack(e + "%dI" % k, bloque(o, 4 * k))) if k else []
        return w + [0] * (maximo - k)
    r = {"le": int(e == "<"), "version": ver, "vmin": vmin, "banderas": banderas,
         "mem1": mem1 if ver >= 5 else 0x01800000, "mem2": mem2 if ver >= 5 else 0x04000000,
         "juego": juego.split(b"\0")[0].decode("latin-1") if ver >= 6 else ""}
    r["bp"], r["cp"] = palabras(bp_o, bp_n, 256), palabras(cp_o, cp_n, 256)
    r["xf"], r["xfreg"] = palabras(xf_o, xf_n, 4096), palabras(xr_o, xr_n, 88)
    r["tmem"] = bytes(bloque(tm_o, DFF_TMEM)) if ver >= 4 else None
    frames = []
    for i in range(fr_n):
        fo, ft, fini, ffin, ao, an = struct.unpack_from(e + "QIIIQI", bloque(fr_o + 64 * i, 64), 0)
        acts = []
        for j in range(an):
            pos, dir_, do, dt, tipo = struct.unpack_from(e + "IIQIB", bloque(ao + 24 * j, 24), 0)
            acts.append((pos, dir_, tipo, bytes(bloque(do, dt))))
        frames.append({"fifo": bytes(bloque(fo, ft)), "ini": fini, "fin": ffin, "act": acts})
    r["frames"] = frames
    return r


def dff_info(r):
    """las líneas canónicas de la cabecera, el estado y los frames (las mismas que build/t76/rev/dffvolcar info)"""
    ls = ["DFF le=%d version=%d min=%d banderas=%d mem1=%08x mem2=%08x juego=%s frames=%d"
          % (r["le"], r["version"], r["vmin"], r["banderas"], r["mem1"], r["mem2"], r["juego"], len(r["frames"]))]
    for nom, w in (("BP", r["bp"]), ("CP", r["cp"]), ("XF", r["xf"]), ("XFREG", r["xfreg"])):
        for k in range(0, len(w), 16):
            ls.append("%s %03x: %s" % (nom, k, " ".join("%08x" % x for x in w[k:k + 16])))
    ls.append("TMEM ausente" if r["tmem"] is None else "TMEM %d crc=%08x" % (len(r["tmem"]), _crc(r["tmem"])))
    for i, f in enumerate(r["frames"]):
        tarde = sum(1 for a in f["act"] if a[0] >= len(f["fifo"]))
        ls.append("FRAME %d fifo=%d ini=%08x fin=%08x act=%d tarde=%d crc=%08x"
                  % (i, len(f["fifo"]), f["ini"], f["fin"], len(f["act"]), tarde, _crc(f["fifo"])))
        for pos, dir_, tipo, datos in f["act"]:
            ls.append("  ACT pos=%d dir=%08x tam=%d tipo=%d crc=%08x" % (pos, dir_, len(datos), tipo, _crc(datos)))
    return ls


def _dff_escribir(mem, dir_, datos):
    if dir_ & 0x10000000:
        return
    f = dir_ & 0x01FFFFFF
    if f < len(mem.b):
        k = min(len(datos), len(mem.b) - f)
        mem.b[f:f + k] = datos[:k]


def dff_texto(r, cual):
    """texto canónico de gxdec del frame «cual» (o de todos, con «FRAME n» delante de cada uno si cual es None): registro =
    estado grabado tal cual (BP con 24 bits, máscara 0xFFFFFF), los frames anteriores pasados por el decodificador (registro y
    RAM se arrastran) y las actualizaciones aplicadas en su posición"""
    mem = Memoria()
    d = Dec(mem)
    d.bp = [w & 0xFFFFFF for w in r["bp"]]
    d.cp = list(r["cp"])
    d.xf_mem = list(r["xf"][:0x680])
    d.xf_reg = list(r["xfreg"])
    ultimo = len(r["frames"]) - 1 if cual is None else cual
    if not -1 <= ultimo < len(r["frames"]) or cual is not None and cual < 0:
        raise DffError("frame")
    lineas = []
    for i in range(ultimo + 1):
        f = r["frames"][i]
        acts, sig = f["act"], [0]
        ver = cual is None or i == cual
        if cual is None:
            lineas.append("FRAME %d" % i)

        def antes(_p, fin, acts=acts, sig=sig):
            while sig[0] < len(acts) and acts[sig[0]][0] < fin:
                _dff_escribir(mem, acts[sig[0]][1], acts[sig[0]][3])
                sig[0] += 1

        def v(_d, c, ver=ver):
            if ver:
                lineas.append(sangria(c) + texto(c))
            return 0
        rc = d.run(f["fifo"], v, antes)
        if rc and ver:
            lineas.append("  " * d.err_prof + "ERROR %d @%x" % (rc, d.err_pos))
        antes(0, len(f["fifo"]))          # tras un error, lo que quede del frame (las de después del final, nunca)
    return lineas


def main_dff(argv):
    try:
        r = dff_leer(open(argv[1], "rb").read())
        if argv[0] == "info":
            ls = dff_info(r)
        else:
            ls = dff_texto(r, None if argv[2] == "-" else int(argv[2]))
    except DffError as e:
        print("DFF ERROR %s" % e)
        return 1
    sys.stdout.write("".join(ln + "\n" for ln in ls))
    return 0


def _cargar(argv):
    fifo = open(argv[0], "rb").read()
    mem = Memoria()
    if len(argv) > 1:
        mem.cargar(argv[1])
    return mem, fifo


def main(argv):
    if len(argv) >= 2 and argv[0] == "texto":
        mem, fifo = _cargar(argv[1:])
        sys.stdout.write("".join(ln + "\n" for ln in volcar(mem, fifo)))
        return 0
    if len(argv) >= 2 and argv[0] == "desensamblar":
        mem, fifo = _cargar(argv[1:])
        desensamblar(mem, fifo, sys.stdout)
        return 0
    if len(argv) == 3 and argv[0] == "comparar":
        return comparar(argv[1], argv[2])
    if argv[:2] == ["dff", "info"] and len(argv) == 3 or argv[:2] == ["dff", "texto"] and len(argv) == 4:
        return main_dff(argv[1:])
    sys.stderr.write(__doc__ or "uso: gxfifo.py texto|desensamblar CASO.fifo [CASO.ram] · gxfifo.py comparar DIR BIN · "
                     "gxfifo.py dff info F.dff · gxfifo.py dff texto F.dff FRAME|-\n")
    return 2


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
