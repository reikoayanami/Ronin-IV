#!/usr/bin/env python3
# RKO (26/09/26 18:05) — T4.6: T-DOL de traza. Toma el main.dol del usuario y produce uno nuevo con:
#  - una sección de texto nueva (hueco T2) en memoria baja libre (0x80001900; ver «Colocación»); el mapa de memoria
#    del juego no cambia;
#  - ganchos de ENTRADA: la primera instrucción de la función pasa a `b stub`; el stub guarda r3-r31 y f1-f8, hace su
#    trabajo (normalmente OSReport → log de Dolphin), restaura, ejecuta la instrucción desplazada y vuelve a entrada+4.
# El DOL resultante NO es matching: solo sirve de oráculo. No se versiona (build/). Nunca se toca el rango TRK.
#
# GANCHOS (argumentos sueltos o --hooks FICHERO, uno por línea, # comenta):
#   FUNC                          "TDOL FUNC r3 r4 r5 r6"
#   FUNC=formato;arg,...          OSReport(formato, args); arg = rN (N=3..10, a la entrada) | m:0xDIR (palabra); ≤ 7
#                                 (RKO 22/11/26 20:13, T8.18 A) | tbl / tbu (palabra baja / alta del time base: mftb)
#   !FUNC=formato;arg,...         (RKO 22/11/26 20:19, T8.18 A) igual, pero el stub no guarda f1-f8: para funciones que corren en una interrupción
#   FUNC@pad_record               (T4.6 s2) entrada cruda del pad que HSD_PadRenewMasterStatus va a consumir:
#                                 "PADA frame qcount w0..w4", "PADB frame w5..w10", "PADC frame w11 w12" (13 palabras =
#                                 PADStatus[4] + estado, 0x34 B) o "PADE frame" si la cola está vacía
#   FUNC@pad_replay=TABLA         RETIRADO en T4.6 s3 (sin memoria segura para la tabla): usar películas .dtm de Dolphin
#                                 (RKO 05/11/26 21:49, T7.15: revivido con la tabla ANCLADA en binario, ver abajo)
#   FUNC@state_hash[=LO-HI/K]     "STATE frame hash": rotl5-xor de .data..fin de .bss (detector de divergencias);
#                                 con =LO-HI/K, K trozos → "STATEc frame hash inicio" (búsqueda binaria de divergencias)
# RKO (26/09/26 19:10) — reescrito con un ensamblador con etiquetas para los ganchos especiales de pad y estado.
# RKO (05/11/26 21:49) — T7.15 (B): semilla forzada y mando anclado (contrato: tools/pad/ANCLAS.md).
#   FUNC@seed[=0xHEX]             (seed_random) "SEED 0x%08X" con la semilla que recibe; con =0xHEX, antes la fija en r3
#   HSD_PadRenewMasterStatus@pad_replay=TABLA.bin
#                                 la tabla anclada en binario de `padgen.py --anclada-bin` (ANCLAS.md §3): evalúa las
#                                 anclas una vez por frame lógico (0x80223460) y, si la cola no está vacía, escribe la
#                                 entrada que va a consumir (reposo + palabras P fuera de los segmentos). Registra
#                                 "ANCLA k f=F escena=E modo=M", "ANCLA-SALTADA k" y "ANCLA-FALLO k" (el mismo texto que
#                                 el port). Dónde va la tabla: --tabla hueco (en la sección, 0x80001900-0x80003000,
#                                 junto al código) | alta (0x81700000 con un parche [OnFrame] de Dolphin: --patch-ini) |
#                                 auto (hueco si cabe; por defecto). Semántica exacta: stub_pad_replay_anclado.
# RKO (12/11/26 21:28) — T7.22 (A): lectura de los luchadores (L2 de combate) y ganchos encadenados.
#   FUNC@fd[=cajas,esferas]       (stub_fd) en escena 6/7, por hueco válido de GameCfg.chr[0..11], los campos del TSV de
#                                 SCON4_FRAMEDATA con la MISMA lectura que port/src/os/visor_data.c (todo puntero comprobado
#                                 contra MEM1 antes de seguirlo; geometría con fmuls/fadds en el mismo orden que el port):
#                                 «FD1L …» (48 palabras), con =cajas «FD1C …» por caja ocupada de c+0x168, con =esferas
#                                 «FD1E …» por esfera activa de c+0x16C y, con cualquiera de las dos, «FD1N …» al final del
#                                 luchador. Formato (v1): tools/tdol/fd.hooks; conversor al TSV: tools/tdol/fd_tdol.py.
#   Varios ganchos sobre la MISMA función se ENCADENAN: la entrada salta al primero, cada stub acaba saltando al siguiente y el
#   último ejecuta la instrucción desplazada. Orden: los @pad_replay primero (la fila se inyecta antes de leer, como en el
#   port), el resto en el orden dado. Con un gancho por función el DOL sale byte a byte igual que antes.
import argparse
import re
import struct
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
# RKO (26/09/26 21:30) — Colocación (arrancando desde ISO, tools/tdol/mkiso.py):
#  - código y cadenas en 0x80001900-0x80003000 (memoria baja libre: la de los códigos Gecko). El apploader real rechaza
#    secciones por encima de 0x80700000, y mover __ArenaLo rompe el juego (carga código en el arena y lo espera en su
#    sitio);
#  - la tabla de @pad_replay va en 0x81700000 (el MiB que OSInit reserva al depurador bajo el FST; el juego no lo usa)
#    y la escribe Dolphin con un parche de juego [OnFrame] (--patch-ini), así que no es una sección del DOL.
# RKO (05/11/26 22:15) — T7.15 (B), medido (ANCLAS.md §4): 0x81700000 NO es una reserva aparte: el log de Dolphin da «Arena :
#   0x8028c580 - 0x817fcc00» (G4NJDA; 0x817fc140 en SG4JDA) y HSD_OSInit hace su montón con todo el arena hasta ahí; es la
#   cola de ese montón (OSAlloc reparte desde abajo). Con un hash por frame de 0x81700000-0x817FC000 en 4 trozos, ese MiB
#   sigue a CERO en fd_golpe anclado (G4NJDA, 16 500 frames, entrenamiento con técnicas) y en sg4_4p anclado (SG4JDA, 9 000,
#   tres contra tres): sirve, pero un modo que llene el montón podría pisarla. Por eso el sitio por defecto de la tabla
#   anclada es el HUECO de la sección (fuera del arena: ~4,1 KB libres con los ganchos de tools/tdol/alinear.hooks) y
#   --tabla auto solo pasa a 0x81700000 si no cabe. Las dos dan lo mismo (fd_golpe: 36/36 PNG y LOCK idénticos).
SECTION_ADDR = 0x80001900
SECTION_MAX = 0x80003000 - SECTION_ADDR
TABLE_ADDR = 0x81700000
TABLE_MAX = 0x000FC000             # hasta 0x817FC000 (el FST empieza en 0x817FC140 en SG4JDA, 0x817FCC00 en G4NJDA)
ARENALO_INSNS = (0x801651A0, 0x801651A4)
TRK_RANGE = (0x801872F4, 0x8018E044)
FRAME = 0xC0
PAD_LIB = 0x8024C7C0               # HSD_PadLibData: +0 qnum, +1 qread, +3 qcount, +8 queue (entradas de 0x34 B)
FRAME_VAR = 0x80223460             # contador de frames de handle_controller_inputs
HASH_RANGE = (0x80205C40, 0x8027C578)  # .data (D3) .. fin de .bss
# RKO (05/11/26 21:49) — T7.15 (B): variables de las COND de las anclas (las de la línea PAD-ESCENA del port, ANCLAS.md §2)
SCENE_VAR = 0x80223470             # GameState+0x44: escena del bucle de main (s32)
MODE_VAR = 0x802261EC              # GameCfg+0x14: modo de combate (s32)
MENU_VAR = 0x80243160              # estado de menú: s16[I]
ANC_MAGIC = 0x414E4332             # 'ANC2' (RKO 05/11/26 22:23, T7.15 B: contrato v2; ANC1 retirado)
ANC_SZ = 20                        # bytes por ancla en ANC2 (+ mem_addr u32, mem_val u32)


def ha(x): return ((x >> 16) + (1 if x & 0x8000 else 0)) & 0xFFFF
def lo(x): return x & 0xFFFF


class Asm:
    """Ensamblador PowerPC mínimo con etiquetas (solo lo que usan los stubs)."""

    def __init__(self, pc):
        self.pc0, self.w, self.labels, self.fix = pc, [], {}, []

    @property
    def pc(self): return self.pc0 + 4 * len(self.w)
    def emit(self, x): self.w.append(x & 0xFFFFFFFF)
    def label(self, n): self.labels[n] = self.pc
    def D(self, op, rt, ra, d): self.emit((op << 26) | (rt << 21) | (ra << 16) | (d & 0xFFFF))
    def stwu(self, rs, d, ra): self.D(37, rs, ra, d)
    def stw(self, rs, d, ra): self.D(36, rs, ra, d)
    def lwz(self, rt, d, ra): self.D(32, rt, ra, d)
    def lbz(self, rt, d, ra): self.D(34, rt, ra, d)
    def stmw(self, rs, d, ra): self.D(47, rs, ra, d)
    def lmw(self, rt, d, ra): self.D(46, rt, ra, d)
    def stfd(self, fs, d, ra): self.D(54, fs, ra, d)
    def lfd(self, ft, d, ra): self.D(50, ft, ra, d)
    def addi(self, rt, ra, si):
        assert ra != 0, "addi rX, r0, n es li (r0 vale 0 como base): usar li o otro registro"   # T7.15 (B)
        self.D(14, rt, ra, si)
    def li(self, rt, si): self.D(14, rt, 0, si)
    def addis(self, rt, ra, si): self.D(15, rt, ra, si)
    def mulli(self, rt, ra, si): self.D(7, rt, ra, si)
    def cmpwi(self, ra, si): self.emit((11 << 26) | (ra << 16) | (si & 0xFFFF))
    def X(self, rs, ra, rb, xo): self.emit((31 << 26) | (rs << 21) | (ra << 16) | (rb << 11) | (xo << 1))
    def add(self, rt, ra, rb): self.X(rt, ra, rb, 266)
    def xor(self, ra, rs, rb): self.X(rs, ra, rb, 316)
    def mr(self, ra, rs): self.X(rs, ra, rs, 444)
    def cmplw(self, ra, rb): self.X(0, ra, rb, 32)
    def rotlwi(self, ra, rs, n): self.emit((21 << 26) | (rs << 21) | (ra << 16) | (n << 11) | (0 << 6) | (31 << 1))
    def mflr(self, rt): self.emit((31 << 26) | (rt << 21) | (8 << 16) | (339 << 1))
    def mtlr(self, rs): self.emit((31 << 26) | (rs << 21) | (8 << 16) | (467 << 1))
    def crclr6(self): self.emit((19 << 26) | (6 << 21) | (6 << 16) | (6 << 11) | (193 << 1))
    def la(self, rt, addr): self.addis(rt, 0, ha(addr)); self.addi(rt, rt, lo(addr))
    # RKO (05/11/26 21:49) — T7.15 (B): lo que pide el @pad_replay anclado
    def lha(self, rt, d, ra): self.D(42, rt, ra, d)
    def lhz(self, rt, d, ra): self.D(40, rt, ra, d)
    def ori(self, ra, rs, ui): self.D(24, rs, ra, ui)
    def andi_(self, ra, rs, ui): self.D(28, rs, ra, ui)
    def cmplwi(self, ra, ui): self.emit((10 << 26) | (ra << 16) | (ui & 0xFFFF))
    def cmpw(self, ra, rb): self.X(0, ra, rb, 0)
    def subf(self, rt, ra, rb): self.X(rt, ra, rb, 40)        # rt = rb - ra
    def lwzx(self, rt, ra, rb): self.X(rt, ra, rb, 23)
    def lbzx(self, rt, ra, rb): self.X(rt, ra, rb, 87)
    def extsb(self, ra, rs): self.X(rs, ra, 0, 954)
    def rlwinm(self, ra, rs, sh, mb, me): self.emit((21 << 26) | (rs << 21) | (ra << 16) | (sh << 11) | (mb << 6) | (me << 1))
    def slwi(self, ra, rs, n): self.rlwinm(ra, rs, n, 0, 31 - n)
    def li32(self, rt, v): self.addis(rt, 0, (v >> 16) & 0xFFFF); self.ori(rt, rt, v & 0xFFFF)
    def lw_abs(self, rt, addr):
        assert rt != 0, "lwz rX, d(r0) lee de la dirección d, no de r0"
        self.addis(rt, 0, ha(addr)); self.lwz(rt, lo(addr), rt)
    # RKO (12/11/26 21:28) — T7.22 (A): coma flotante simple para la geometría de @fd (centros por la matriz del hueso)
    def lfs(self, ft, d, ra): self.D(48, ft, ra, d)
    def stfs(self, fs, d, ra): self.D(52, fs, ra, d)
    def fmuls(self, fd, fa, fc): self.emit((59 << 26) | (fd << 21) | (fa << 16) | (fc << 6) | (25 << 1))
    def fadds(self, fd, fa, fb): self.emit((59 << 26) | (fd << 21) | (fa << 16) | (fb << 11) | (21 << 1))
    # RKO (22/11/26 20:13) — T8.18 (A): mftb rD (TBL, TBR 268) o mftbu (TBU, 269): el campo TBR va con sus dos mitades de 5 bits
    # cambiadas (como mfspr), 268 = 8·32 + 12 → 12 en los bits 16-20 y 8 en los 11-15
    def mftb(self, rt, upper=False):
        tbr = 269 if upper else 268
        self.emit((31 << 26) | (rt << 21) | ((tbr & 0x1F) << 16) | ((tbr >> 5) << 11) | (371 << 1))

    def b(self, target, link=False):
        if isinstance(target, str): self.fix.append((len(self.w), target, "b", link)); self.emit(0)
        else: self.emit(self._b(self.pc, target, link))

    def bc(self, cond, label):  # cond: eq, ne, lt, ge, gt, le (cr0)
        self.fix.append((len(self.w), label, cond, False)); self.emit(0)

    @staticmethod
    def _b(src, dst, link):
        off = dst - src
        assert -0x2000000 <= off < 0x2000000 and off % 4 == 0, (hex(src), hex(dst))
        return (18 << 26) | (off & 0x03FFFFFC) | (1 if link else 0)

    def finish(self):
        BO = {"eq": (12, 2), "ne": (4, 2), "lt": (12, 0), "ge": (4, 0), "gt": (12, 1), "le": (4, 1)}
        for i, lab, kind, link in self.fix:
            src, dst = self.pc0 + 4 * i, self.labels[lab]
            if kind == "b": self.w[i] = self._b(src, dst, link)
            else:
                off = dst - src; assert -0x8000 <= off < 0x8000
                bo, bi = BO[kind]; self.w[i] = (16 << 26) | (bo << 21) | (bi << 16) | (off & 0xFFFC)
        return self.w


class Dol:
    def __init__(self, data):
        self.d = bytearray(data)
        self.off = list(struct.unpack_from(">18I", self.d, 0))
        self.addr = list(struct.unpack_from(">18I", self.d, 0x48))
        self.size = list(struct.unpack_from(">18I", self.d, 0x90))

    def loc(self, a):
        for i in range(18):
            if self.size[i] and self.addr[i] <= a < self.addr[i] + self.size[i]:
                return self.off[i] + a - self.addr[i]
        raise KeyError(hex(a))

    def r32(self, a): return struct.unpack_from(">I", self.d, self.loc(a))[0]
    def w32(self, a, v): struct.pack_into(">I", self.d, self.loc(a), v & 0xFFFFFFFF)

    def add_text(self, addr, blob):
        i = next(i for i in range(7) if self.size[i] == 0)
        self.off[i] = (len(self.d) + 0x1F) & ~0x1F
        self.addr[i], self.size[i] = addr, len(blob)
        self.d += b"\0" * (self.off[i] - len(self.d)) + blob
        struct.pack_into(">18I", self.d, 0, *self.off)
        struct.pack_into(">18I", self.d, 0x48, *self.addr)
        struct.pack_into(">18I", self.d, 0x90, *self.size)
        return i


def symbols(version):
    s = {}
    for ln in (ROOT / "config" / version / "symbols.txt").read_text().splitlines():
        m = re.match(r"^(\S+) = \.(?:text|init):0x([0-9A-F]+);.*type:function", ln)
        if m: s[m.group(1)] = int(m.group(2), 16)
    return s


def is_pc_relative(insn):
    op = insn >> 26
    return op in (16, 18) or (op == 19 and ((insn >> 1) & 0x3FF) in (16, 528))


class Data:
    """Datos de la sección (cadenas, variables, tablas) tras el código: direcciones resueltas en la 2ª pasada."""

    def __init__(self): self.items, self.base = [], None
    def add(self, blob, align=4):
        self.items.append((blob, align)); return len(self.items) - 1
    def layout(self, base):
        self.base, self.addrs, a, out = base, [], base, bytearray()
        for blob, al in self.items:
            pad = -a % al; out += b"\0" * pad; a += pad
            self.addrs.append(a); out += blob; a += len(blob)
        self.blob = bytes(out)
    def addr(self, i): return self.addrs[i] if self.base is not None else SECTION_ADDR


# RKO (22/11/26 20:19) — T8.18 (A): fp=False (gancho «!FUNC=…») no guarda ni repone f1-f8. Hace falta en funciones que corren en una
# INTERRUPCIÓN con MSR[FP] = 0 (__DVDInterruptHandler, los callbacks del DVD y de la AI): el stfd del stub salta «Non-recoverable
# Exception 7» (FP no disponible con MSR[RI] = 0; medido en Dolphin con build/t818/a/runs/p1b_titulo). Solo para funciones sin
# argumentos en coma flotante (OSReport no usa los FPR con crclr6: el propio juego lo llama desde un callback del DVD,
# __DTKCallbackForStop). Con fp=True (por defecto) el stub sale byte a byte como antes.
def prologue(s, fp=True):
    s.stwu(1, -FRAME, 1); s.mflr(0); s.stw(0, FRAME + 4, 1); s.stmw(3, 0x0C, 1)
    if fp:
        for f in range(1, 9): s.stfd(f, 0x80 + 8 * (f - 1), 1)


def epilogue(s, first, entry, nxt=None, fp=True):
    if fp:
        for f in range(1, 9): s.lfd(f, 0x80 + 8 * (f - 1), 1)
    s.lmw(3, 0x0C, 1); s.lwz(0, FRAME + 4, 1); s.mtlr(0); s.addi(1, 1, FRAME)
    if nxt is not None: s.b(nxt); return   # RKO (12/11/26 21:28) — T7.22 (A): encadenado: al siguiente stub de la función
    s.emit(first); s.b(entry + 4)


def report(s, osreport, fmt_addr):
    s.la(3, fmt_addr); s.crclr6(); s.b(osreport, link=True)


# RKO (05/11/26 21:49) — T7.15 (B): @pad_replay anclado (contrato tools/pad/ANCLAS.md §2-§3). Semántica (la misma que el
# port; acordada en build/t715/AVISOS.md):
#  - una vez por frame lógico f (0x80223460), a la entrada de HSD_PadRenewMasterStatus, ANTES de inyectar:
#    k = ancla que se espera; armado = F(k-1) + fin(k-1) (fin = máx. desde+largo de sus segmentos; 0 si no tiene; la
#    implícita k = -1 tiene F = 0). Si f ≥ armado y se cumplen sus COND → «ANCLA k f=F escena=E modo=M», F(k) = f, y se
#    vuelve a mirar la siguiente en el mismo frame (bucle). Si no: tope T (≠ 0) agotado = f - armado ≥ T; ancla
#    obligatoria con el tope agotado → «ANCLA-FALLO k» y la reproducción se para (ni ese frame ni los siguientes se
#    inyectan); ancla? con el tope agotado o con las COND de k+1 ya ciertas → «ANCLA-SALTADA k» (sus segmentos no
#    se usan) y se mira k+1 en ese mismo frame con el mismo armado;
#  - inyección (si qcount ≠ 0): la entrada que se va a consumir (cola + qread·0x34) = reposo (w0 = w1 = 0, w2 de la
#    cabecera por puerto, w12 de la cabecera) y, si un segmento del ancla activa cubre f (F + desde ≤ f < F + desde +
#    largo), sus palabras en los puertos de su máscara (bit p = puerto p, en orden). Sin fin: tras la última acción,
#    reposo con las palabras P.
# Memoria: tabla en T (hueco o 0x81700000; ANC2, anclas de 20 B); variables V (en la sección): +0 fallo, +4 activa (k+1; 0 = implícita),
# +8 F de la activa, +12 armado, +16 k esperada, +20 cursor de segmentos (0 = aún no iniciado). FIN: u32[n+1] (fin de la
# implícita y de cada ancla), POPC: u8[16].
def stub_cond(s, A, fail, tag):
    """COND del ancla apuntada por el registro A (ANCLAS.md §3); salta a `fail` si alguna no se cumple. Usa r0, r11, r12."""
    s.lha(0, 0, A); s.cmpwi(0, -1); s.bc("eq", f"{tag}_e")
    s.lw_abs(12, SCENE_VAR); s.cmpw(12, 0); s.bc("ne", fail)
    s.label(f"{tag}_e"); s.lha(0, 2, A); s.cmpwi(0, -1); s.bc("eq", f"{tag}_m")
    s.lw_abs(12, MODE_VAR); s.cmpw(12, 0); s.bc("ne", fail)
    s.label(f"{tag}_m"); s.lbz(0, 4, A); s.extsb(0, 0); s.cmpwi(0, -1); s.bc("eq", f"{tag}_ok")
    s.slwi(0, 0, 1); s.la(12, MENU_VAR); s.add(12, 12, 0); s.lha(12, 0, 12); s.lha(11, 6, A); s.cmpw(12, 11)
    s.bc("ne", fail)
    # RKO (05/11/26 22:23) — T7.15 (B), contrato v2: mem=0xADDR,V (u32 en ADDR igual a V; mem_addr 0 = sin condición)
    s.label(f"{tag}_ok"); s.lwz(12, 12, A); s.cmpwi(12, 0); s.bc("eq", f"{tag}_ok2")
    s.lwz(12, 0, 12); s.lwz(11, 16, A); s.cmplw(12, 11); s.bc("ne", fail)
    s.label(f"{tag}_ok2")


def stub_pad_replay_anclado(s, osreport, data, ids):
    T, V = ids["T"](), data.addr(ids["vars"])
    n, seg0, segend = ids["n_anc"], ids["seg_off"], ids["seg_end"]
    FIN, POPC = data.addr(ids["fin"]), data.addr(ids["popc"])
    s.la(31, PAD_LIB); s.lw_abs(30, FRAME_VAR); s.la(29, T); s.la(28, V)
    s.lwz(0, 0, 29); s.li32(12, ANC_MAGIC); s.cmplw(0, 12); s.bc("ne", "end")      # tabla aún no escrita (alta)
    s.lwz(0, 0, 28); s.cmpwi(0, 0); s.bc("ne", "end")                                 # tras ANCLA-FALLO
    s.lwz(0, 20, 28); s.cmpwi(0, 0); s.bc("ne", "anc")                                # 1.er frame: cursor al 1.er segmento
    s.la(12, T + seg0); s.stw(12, 20, 28)
    # --- anclas ---
    s.label("anc")
    s.lwz(26, 16, 28); s.cmplwi(26, n); s.bc("ge", "iny")                            # no quedan anclas
    s.lwz(0, 12, 28); s.cmplw(30, 0); s.bc("lt", "iny")                               # aún no armada
    s.mulli(27, 26, ANC_SZ); s.addi(27, 27, 32); s.add(27, 29, 27)                    # A = T + 32 + 20k
    stub_cond(s, 27, "nodisp", "c0")
    s.addi(0, 26, 1); s.stw(0, 4, 28); s.stw(30, 8, 28); s.stw(0, 16, 28)            # activa = k; F = f; espera k+1
    s.slwi(11, 0, 2); s.la(12, FIN); s.lwzx(11, 12, 11); s.add(11, 30, 11); s.stw(11, 12, 28)   # armado = f + fin(k)
    s.mr(4, 26); s.mr(5, 30); s.lw_abs(6, SCENE_VAR); s.lw_abs(7, MODE_VAR)
    report(s, osreport, data.addr(ids["f_ancla"]))
    s.b("anc")
    s.label("nodisp")
    s.li(23, 0); s.lwz(24, 8, 27); s.cmpwi(24, 0); s.bc("eq", "t0")
    s.lwz(0, 12, 28); s.subf(0, 0, 30); s.cmplw(0, 24); s.bc("lt", "t0"); s.li(23, 1)   # f - armado ≥ tope
    s.label("t0")
    s.lbz(0, 5, 27); s.andi_(0, 0, 1); s.bc("ne", "opc")
    s.cmpwi(23, 0); s.bc("eq", "iny")
    s.li(0, 1); s.stw(0, 0, 28); s.mr(4, 26); report(s, osreport, data.addr(ids["f_fallo"])); s.b("end")
    s.label("opc")
    s.cmpwi(23, 0); s.bc("ne", "salta")
    s.addi(0, 26, 1); s.cmplwi(0, n); s.bc("ge", "iny")
    s.addi(27, 27, ANC_SZ); stub_cond(s, 27, "iny", "c1")                             # ¿se cumple ya la siguiente?
    s.label("salta")
    s.addi(0, 26, 1); s.stw(0, 16, 28); s.mr(4, 26); report(s, osreport, data.addr(ids["f_salt"])); s.b("anc")
    # --- inyección ---
    s.label("iny")
    s.lbz(0, 3, 31); s.cmpwi(0, 0); s.bc("eq", "end")
    s.lbz(5, 1, 31); s.mulli(5, 5, 0x34); s.lwz(6, 8, 31); s.add(22, 6, 5)          # entrada que se va a consumir
    s.li(0, 0)
    for p in range(4):
        s.stw(0, 12 * p, 22); s.stw(0, 12 * p + 4, 22); s.lwz(12, 12 + 4 * p, 29); s.stw(12, 12 * p + 8, 22)
    s.lwz(12, 28, 29); s.stw(12, 48, 22)
    s.lwz(21, 20, 28); s.la(20, T + segend); s.lwz(19, 4, 28); s.lwz(18, 8, 28)
    s.label("seg")
    s.cmplw(21, 20); s.bc("ge", "fseg")
    s.lbz(11, 6, 21); s.addi(11, 11, 1); s.andi_(11, 11, 0xFF); s.cmplw(11, 19)      # clave = ancla+1 (0xFF → 0)
    s.bc("lt", "sig"); s.bc("gt", "fseg")
    s.lwz(12, 0, 21); s.add(12, 18, 12); s.lhz(11, 4, 21); s.add(11, 12, 11)        # [F+desde, F+desde+largo)
    s.cmplw(30, 11); s.bc("ge", "sig")
    s.cmplw(30, 12); s.bc("lt", "fseg")
    s.lbz(10, 7, 21); s.addi(9, 21, 8)
    for p in range(4):
        s.andi_(0, 10, 1 << p); s.bc("eq", f"np{p}")
        s.lwz(0, 0, 9); s.stw(0, 12 * p, 22); s.lwz(0, 4, 9); s.stw(0, 12 * p + 4, 22); s.addi(9, 9, 8)
        s.label(f"np{p}")
    s.b("fseg")
    s.label("sig")
    s.lbz(11, 7, 21); s.andi_(11, 11, 0xF); s.la(12, POPC); s.lbzx(11, 12, 11); s.slwi(11, 11, 3)
    s.addi(11, 11, 8); s.add(21, 21, 11); s.b("seg")
    s.label("fseg")
    s.stw(21, 20, 28)
    s.label("end")


# RKO (12/11/26 21:28) — T7.22 (A): @fd, la lectura de los luchadores del L2 de combate (formato v1 en tools/tdol/fd.hooks). Es la
# lectura de port/src/os/visor_data.c (visor_leer/vd_luchador/vd_cajas/vd_esferas) pasada a PowerPC: mismas direcciones, misma
# validación de punteros (vd_ok: 0x80000000 ≤ a < 0x81800000 y n ≤ 0x81800000 − a) y la geometría con fmuls/fadds simples en el
# orden del C (((m0·p0 + m1·p1) + m2·p2) + m3: lo mismo que los floats del port con -ffp-contract=off). Los valores salen EN BRUTO
# (palabras, floats como bits): el formateo del TSV lo hace tools/tdol/fd_tdol.py, como framedata.c. SOLO LECTURA (escribe solo
# en su pila y en su zona de trabajo de la sección).
FD_CHR = 0x802283F8                # GameCfg (0x802261D8) + 0x2220: ChrP* por hueco (12)
FD_MEM_TOP = 0x01800000            # tamaño de MEM1
# FD1L: frame (contador − 1), escena, hueco y estas 45 palabras del ChrP (desplazamiento o cálculo especial); el conversor
# (fd_tdol.py, FD1L_CAMPOS) tiene la misma lista y tools/tdol/test_fd.py comprueba que coinciden
FD1L_CAMPOS = [
    ("pj", 0x1C), ("cpu", 0x10), ("vmax", 0x27C), ("dano_acum", 0x260), ("ult_dano", 0x288), ("guardia", 0x294),
    ("gmax", 0x298), ("chakra", 0x28C), ("pedida", 0x23C), ("curso", 0x240), ("defecto", 0x248), ("mov", 0x250),
    ("fa", 0x258), ("vel", 0x238), ("anim", "anim"), ("x", 0x19C), ("y", 0x1A0), ("z", 0x1A4), ("suelo", 0x174),
    ("ang", 0x1B0), ("w3bc", 0x3BC), ("w3c0", 0x3C0), ("f0", 0x0), ("f128", 0x128), ("f12c", 0x12C), ("f130", 0x130),
    ("f138", 0x138), ("f140", 0x140), ("f148", 0x148), ("f87c", 0x87C), ("g_espera", 0x2B0), ("g_dur", 0x2AC),
    ("g_fin", 0x2B4), ("w15c", 0x15C), ("g_num", 0x8CC), ("g_dano", 0x2BC), ("g_aturd", 0x2C8), ("g_guardia", 0x29C),
    ("g_ang", 0x2C0), ("g_dir", 0x2B8), ("w950", 0x950), ("golpe_recib", "recib"), ("hitstun", 0x2E4),
    ("blockstun", 0x2D8), ("suelo_espera", 0x2DC)]


def fd_ok(s, reg, n, fail, tmp=12):
    """vd_ok(reg, n) con n constante: salta a `fail` si no. Usa r0 y tmp (≠ reg)."""
    assert reg not in (0, tmp)
    s.addis(0, reg, 0x8000)                       # r0 = reg − 0x80000000 (mód. 2³²)
    s.li32(tmp, FD_MEM_TOP - n); s.cmplw(0, tmp); s.bc("gt", fail)


def fd_report(s, osreport, fmt, loaders):
    """OSReport(fmt, …) con cualquier número de argumentos: del 8.º en adelante van en la zona de parámetros del marco del
    que llama (sp+8…), donde los busca va_arg (SVR4; OSReport → vprintf). loaders: funciones (s, rd) que dejan el argumento
    en rd (r4..r11); solo pueden usar además r0 y r12."""
    nst = max(0, len(loaders) - 7)
    fs = (8 + 4 * nst + 15) & ~15
    if nst: s.stwu(1, -fs, 1)
    for k, ld in enumerate(loaders[7:]): ld(s, 11); s.stw(11, 8 + 4 * k, 1)
    for k, ld in enumerate(loaders[:7]): ld(s, 4 + k)
    report(s, osreport, fmt)
    if nst: s.addi(1, 1, fs)


def stub_fd(s, osreport, data, ids):
    """Registros: r31 contador de frames, r30 escena, r29 hueco, r28 ChrP, r27 nodo, r26 j, r25 n, r24 tabla, r23 matriz,
    r22 entrada, r17 flags, r16 cápsula, r15/r14 cajas (nodo válido, ocupadas), r19/r20/r21 esferas (nodo, activas,
    desactivadas). Todos se restauran en el epílogo; OSReport respeta r14-r31."""
    SCR = data.addr(ids["scr"])
    uid = [0]

    def u(t): uid[0] += 1; return f"fd_{t}{uid[0]}"
    def w(off): return lambda s, rd: s.lwz(rd, off, 28)
    def wr(reg): return lambda s, rd: s.mr(rd, reg)
    def we(off): return lambda s, rd: s.lwz(rd, off, 22)
    def ws(k): return lambda s, rd: s.lw_abs(rd, SCR + 4 * k)

    def anim(s, rd):    # (+0x114)+0xC si el MotPlayer vale (vd_ok(mp, 0x20)); si no, 0 (= 0.0f)
        no, fin = u("an"), u("af")
        s.lwz(rd, 0x114, 28); fd_ok(s, rd, 0x20, no); s.lwz(rd, 0xC, rd); s.b(fin)
        s.label(no); s.li(rd, 0); s.label(fin)

    def recib(s, rd):   # anillo +0x8D0 en ((+0x950) − 1) & 0x1F
        s.lwz(rd, 0x950, 28); s.addi(rd, rd, -1); s.andi_(rd, rd, 0x1F); s.slwi(rd, rd, 2); s.addi(rd, rd, 0x8D0)
        s.lwzx(rd, 28, rd)

    def mtx(src, k):    # SCR[k..k+2] = M·p, p = (r22)+src, M = r23 (ya comprobada), base de SCR en r12
        s.lfs(1, src, 22); s.lfs(2, src + 4, 22); s.lfs(3, src + 8, 22)
        for i in range(3):
            r = 0x10 * i
            s.lfs(4, r, 23); s.fmuls(4, 4, 1)
            s.lfs(5, r + 4, 23); s.fmuls(5, 5, 2); s.fadds(4, 4, 5)
            s.lfs(5, r + 8, 23); s.fmuls(5, 5, 3); s.fadds(4, 4, 5)
            s.lfs(5, r + 0xC, 23); s.fadds(4, 4, 5)
            s.stfs(4, 4 * (k + i), 12)

    def raw(src, k):
        for i in range(3): s.lwz(0, src + 4 * i, 22); s.stw(0, 4 * (k + i), 12)

    def zero(k):
        s.li(0, 0)
        for i in range(3): s.stw(0, 4 * (k + i), 12)

    def nodo(off, fail):  # vd_nodo: r27 = nodo, r25 = n, r24 = tabla; salta a fail si no vale
        s.lwz(27, off, 28); fd_ok(s, 27, 0x40, fail)
        s.lwz(25, 0x34, 27); s.lwz(24, 0x3C, 27)
        s.cmpwi(25, 0); s.bc("le", fail); s.cmpwi(25, 0x40); s.bc("gt", fail)
        s.slwi(0, 25, 6); s.li32(12, FD_MEM_TOP); s.subf(12, 0, 12)          # r12 = TOP − n·0x40
        s.addis(0, 24, 0x8000); s.cmplw(0, 12); s.bc("gt", fail)

    s.lw_abs(31, FRAME_VAR); s.lw_abs(30, SCENE_VAR)
    s.cmpwi(30, 6); s.bc("eq", "fd_go"); s.cmpwi(30, 7); s.bc("ne", "fd_end")
    s.label("fd_go"); s.li(29, 0)
    s.label("fd_lp")
    s.la(12, FD_CHR); s.slwi(0, 29, 2); s.lwzx(28, 12, 0)
    fd_ok(s, 28, 0xA08, "fd_nx")
    lds = [lambda s, rd: s.addi(rd, 31, -1), wr(30), wr(29)]
    for _, src in FD1L_CAMPOS:
        lds.append(anim if src == "anim" else recib if src == "recib" else w(src))
    fd_report(s, osreport, data.addr(ids["L"]), lds)
    # FD1N: nodo −1 = no extraído (sin la opción), 0 = nodo no válido, 1 = válido (como cajas_nodo/esferas_nodo del visor)
    s.li(15, -1); s.li(14, 0); s.li(19, -1); s.li(20, 0); s.li(21, 0)
    if ids["cajas"]:
        s.li(15, 0)
        nodo(0x168, "fd_cfin")
        s.li(15, 1); s.li(26, 0)
        s.label("fd_cl")
        s.slwi(0, 26, 6); s.add(22, 24, 0)
        s.lwz(0, 0, 22); s.andi_(0, 0, 3); s.bc("ne", "fd_cs")              # ocupada: bits 0-1 a 0
        s.lwz(23, 4, 22); s.la(12, SCR)
        fd_ok(s, 23, 0x30, "fd_craw", tmp=11)
        mtx(0x20, 0); mtx(0x30, 3); s.b("fd_crep")
        s.label("fd_craw"); raw(0x20, 0); raw(0x30, 3)
        s.label("fd_crep")
        fd_report(s, osreport, data.addr(ids["C"]), [wr(29), wr(26), we(0), we(8), we(0x2C)] + [ws(k) for k in range(6)])
        s.addi(14, 14, 1)
        s.label("fd_cs"); s.addi(26, 26, 1); s.cmpw(26, 25); s.bc("lt", "fd_cl")
        s.label("fd_cfin")
    if ids["esferas"]:
        s.li(19, 0)
        nodo(0x16C, "fd_efin")
        s.li(19, 1); s.li(26, 0)
        s.label("fd_el")
        s.slwi(0, 26, 6); s.add(22, 24, 0)
        s.lwz(17, 0, 22); s.lwz(23, 4, 22)
        s.andi_(0, 17, 3); s.bc("eq", "fd_ea"); s.addi(21, 21, 1); s.b("fd_es")     # desactivada: solo se cuenta
        s.label("fd_ea")
        s.li(16, 0); s.la(12, SCR)
        s.andi_(0, 17, 4); s.bc("eq", "fd_eg"); s.andi_(0, 17, 0x800); s.bc("eq", "fd_eg")
        fd_ok(s, 23, 0x30, "fd_eg", tmp=11)
        for i, o in enumerate((0xC, 0x1C, 0x2C)): s.lwz(0, o, 23); s.stw(0, 4 * i, 12)   # traslación de la matriz
        zero(3); s.b("fd_er")
        s.label("fd_eg")
        fd_ok(s, 23, 0x30, "fd_eraw0", tmp=11); mtx(0x20, 0); s.b("fd_ec")
        s.label("fd_eraw0"); raw(0x20, 0)
        s.label("fd_ec"); zero(3)
        s.andi_(0, 17, 8); s.bc("eq", "fd_er"); s.li(16, 1)                       # tipo 8: cápsula
        fd_ok(s, 23, 0x30, "fd_eraw1", tmp=11); mtx(0x30, 3); s.b("fd_er")
        s.label("fd_eraw1"); raw(0x30, 3)
        s.label("fd_er")
        fd_report(s, osreport, data.addr(ids["E"]), [wr(29), wr(26), wr(17), we(8), we(0x2C), wr(16)] + [ws(k) for k in range(6)])
        s.addi(20, 20, 1)
        s.label("fd_es"); s.addi(26, 26, 1); s.cmpw(26, 25); s.bc("lt", "fd_el")
        s.label("fd_efin")
    if ids["cajas"] or ids["esferas"]:
        fd_report(s, osreport, data.addr(ids["N"]), [wr(29), wr(15), wr(14), wr(19), wr(20), wr(21)])
    s.label("fd_nx"); s.addi(29, 29, 1); s.cmpwi(29, 12); s.bc("lt", "fd_lp")
    s.label("fd_end")


def leer_anclada(path):
    """Tabla anclada en binario (ANCLAS.md §3) → (blob en el orden en que va a memoria, info). Valida y reordena los
    segmentos por (ancla+1) & 0xFF (la implícita, 0xFF, primero), desde."""
    b = Path(path).read_bytes()
    if len(b) < 32 or b[:4] != b"ANC2":
        raise SystemExit(f"{path}: no es una tabla anclada v2 (falta 'ANC2'; ANC1 está retirado: regenerarla con "
                         f"padgen.py --anclada-bin; ver tools/pad/ANCLAS.md §3)")
    n, nseg, puertos = struct.unpack_from(">HHB", b, 4)
    anc = [struct.unpack_from(">hhbBhIII", b, 32 + ANC_SZ * k) for k in range(n)]
    for k, a in enumerate(anc):   # mem_addr: 0 o una palabra alineada de MEM1 (el stub la lee sin más comprobaciones)
        if a[6] and (a[6] & 3 or not 0x80000000 <= a[6] < 0x81800000):
            raise SystemExit(f"{path}: ancla {k} con mem_addr {a[6]:#x} (alineada a 4 y en MEM1)")
    o, segs = 32 + ANC_SZ * n, []
    for i in range(nseg):
        if o + 8 > len(b): raise SystemExit(f"{path}: corta en el segmento {i}")
        desde, largo, ak, mask = struct.unpack_from(">IHBB", b, o)
        size = 8 + 8 * bin(mask & 0xF).count("1")
        if mask & 0xF0: raise SystemExit(f"{path}: segmento {i} con máscara {mask:#x} (solo 4 puertos)")
        if ak != 0xFF and ak >= n: raise SystemExit(f"{path}: segmento {i} del ancla {ak} (hay {n})")
        if largo == 0: raise SystemExit(f"{path}: segmento {i} de largo 0")
        segs.append(((ak + 1) & 0xFF, desde, b[o:o + size])); o += size
    if o != len(b): raise SystemExit(f"{path}: {len(b) - o} B de más tras los {nseg} segmentos")
    orden = sorted(segs, key=lambda x: (x[0], x[1]))
    fin = [0] * (n + 1)
    for i, (key, desde, raw) in enumerate(orden):
        largo = struct.unpack_from(">H", raw, 4)[0]
        if i and orden[i - 1][0] == key:
            pd, pl = orden[i - 1][1], struct.unpack_from(">H", orden[i - 1][2], 4)[0]
            if pd + pl > desde: raise SystemExit(f"{path}: segmentos solapados del ancla {key - 1} (desde {pd} y {desde})")
        fin[key] = max(fin[key], desde + largo)
    blob = b[:32 + ANC_SZ * n] + b"".join(r for _, _, r in orden)
    return blob, {"n_anc": n, "n_seg": nseg, "puertos": puertos, "anclas": anc, "fin": fin,
                  "seg_off": 32 + ANC_SZ * n, "seg_end": len(blob), "reordenada": orden != segs}


def build_stub(kind, s, entry, first, osreport, data, ids, nxt=None):
    fp = not ids.get("nofp", False)   # T8.18 (A): «!FUNC=…» (solo ganchos de informe)
    prologue(s, fp)
    if kind == "report":
        for k, arg in enumerate(ids["args"]):
            rd = 4 + k
            if arg in ("tbl", "tbu"):   # T8.18 (A): palabra baja/alta del time base (mftb)
                s.mftb(rd, arg == "tbu")
            elif arg.startswith("r"):
                n = int(arg[1:]); assert 3 <= n <= 10, arg
                s.lwz(rd, 0x0C + 4 * (n - 3), 1)
            else:
                addr = int(arg[2:], 0); s.addis(12, 0, ha(addr)); s.lwz(rd, lo(addr), 12)
        report(s, osreport, data.addr(ids["fmt"]))
    elif kind == "pad_record":
        s.la(31, PAD_LIB); s.addis(12, 0, ha(FRAME_VAR)); s.lwz(29, lo(FRAME_VAR), 12)
        s.lbz(28, 3, 31); s.cmpwi(28, 0); s.bc("eq", "empty")
        s.lbz(5, 1, 31); s.mulli(5, 5, 0x34); s.lwz(6, 8, 31); s.add(30, 6, 5)
        s.mr(4, 29); s.mr(5, 28)
        for k in range(5): s.lwz(6 + k, 4 * k, 30)
        report(s, osreport, data.addr(ids["A"]))
        s.mr(4, 29)
        for k in range(6): s.lwz(5 + k, 20 + 4 * k, 30)
        report(s, osreport, data.addr(ids["B"]))
        s.mr(4, 29); s.lwz(5, 44, 30); s.lwz(6, 48, 30)
        report(s, osreport, data.addr(ids["C"]))
        s.b("end")
        s.label("empty"); s.mr(4, 29); report(s, osreport, data.addr(ids["E"]))
        s.label("end")
    elif kind == "seed":  # RKO (05/11/26 21:49) — T7.15 (B): semilla forzada (r3 del marco guardado) y «SEED 0x…»
        if ids["value"] is not None: s.li32(3, ids["value"]); s.stw(3, 0x0C, 1)
        s.lwz(4, 0x0C, 1); report(s, osreport, data.addr(ids["fmt"]))
    elif kind == "pad_anclado":
        stub_pad_replay_anclado(s, osreport, data, ids)
    elif kind == "fd":   # RKO (12/11/26 21:28) — T7.22 (A)
        stub_fd(s, osreport, data, ids)
    elif kind == "pad_replay":
        cur = data.addr(ids["cursor"])
        s.la(31, PAD_LIB); s.lbz(0, 3, 31); s.cmpwi(0, 0); s.bc("eq", "end")
        s.addis(12, 0, ha(TABLE_ADDR)); s.lwz(0, lo(TABLE_ADDR), 12); s.cmpwi(0, 0); s.bc("eq", "end")  # tabla aún no escrita
        s.addis(12, 0, ha(FRAME_VAR)); s.lwz(29, lo(FRAME_VAR), 12)
        s.addis(12, 0, ha(cur)); s.lwz(28, lo(cur), 12)
        s.label("loop"); s.lwz(27, 0, 28); s.cmplw(27, 29); s.bc("ge", "found")
        s.addi(28, 28, 0x38); s.b("loop")
        s.label("found"); s.bc("ne", "save")
        s.lbz(5, 1, 31); s.mulli(5, 5, 0x34); s.lwz(6, 8, 31); s.add(30, 6, 5)
        for k in range(13): s.lwz(0, 4 + 4 * k, 28); s.stw(0, 4 * k, 30)
        s.addi(28, 28, 0x38)
        s.label("save"); s.addis(12, 0, ha(cur)); s.stw(28, lo(cur), 12)
        s.label("end")
    elif kind == "state_hash":
        lo_a, hi_a, k = ids["range"]
        step = ((hi_a - lo_a) // k + 3) & ~3
        for c in range(k):  # un hash por trozo: "STATE frame hash" (k=1) o "STATEc frame hash lo" (k>1)
            a0, a1 = lo_a + c * step, min(hi_a, lo_a + (c + 1) * step)
            s.la(3, a0); s.la(4, a1); s.li(5, 0)
            s.label(f"loop{c}"); s.lwz(6, 0, 3); s.rotlwi(5, 5, 5); s.xor(5, 5, 6); s.addi(3, 3, 4)
            s.cmplw(3, 4); s.bc("lt", f"loop{c}")
            s.addis(12, 0, ha(FRAME_VAR)); s.lwz(4, lo(FRAME_VAR), 12)
            s.addis(6, 0, ha(a0)); s.addi(6, 6, lo(a0))
            report(s, osreport, data.addr(ids["fmt"][c]))
    epilogue(s, first, entry, nxt, fp)


def parse_hook(spec, data):
    """→ (func, kind, ids) ; reserva en `data` las cadenas/tablas del gancho."""
    s = lambda txt: data.add(txt.encode() + b"\0")
    if "@" in spec:
        name, _, kind = spec.partition("@")
        kind, _, arg = kind.partition("=")
        if kind == "pad_record":
            return name, kind, {"A": s("PADA %08x %02x %08x %08x %08x %08x %08x\n"),
                                "B": s("PADB %08x %08x %08x %08x %08x %08x %08x\n"),
                                "C": s("PADC %08x %08x %08x\n"), "E": s("PADE %08x\n")}
        if kind == "fd":  # RKO (12/11/26 21:28) — T7.22 (A): @fd[=cajas,esferas]
            opc = {x.strip() for x in arg.split(",") if x.strip()}
            if opc - {"cajas", "esferas"}: raise SystemExit(f"@fd: opciones desconocidas {sorted(opc - {'cajas', 'esferas'})}")
            n = len(FD1L_CAMPOS) + 3
            return name, kind, {"L": s("FD1L" + " %x" * n + "\n"), "C": s("FD1C" + " %x" * 11 + "\n"),
                                "E": s("FD1E" + " %x" * 12 + "\n"), "N": s("FD1N" + " %x" * 6 + "\n"),
                                "scr": data.add(bytes(24), 4), "cajas": "cajas" in opc, "esferas": "esferas" in opc}
        if kind == "seed":  # RKO (05/11/26 21:49) — T7.15 (B)
            return name, kind, {"fmt": s("SEED 0x%08X\n"), "value": int(arg, 16) if arg else None}
        if kind == "pad_replay" and Path(arg).suffix == ".bin":  # RKO (05/11/26 21:49) — T7.15 (B): tabla anclada
            blob, info = leer_anclada(arg)
            ids = dict(info, table_bytes=blob, rows=f"{info['n_anc']} anclas, {info['n_seg']} segmentos, {len(blob)} B")
            ids["vars"] = data.add(struct.pack(">6I", 0, 0, 0, info["fin"][0], 0, 0), 4)
            ids["fin"] = data.add(struct.pack(f">{len(info['fin'])}I", *info["fin"]), 4)
            ids["popc"] = data.add(bytes(bin(m).count("1") for m in range(16)), 4)
            ids["f_ancla"] = s("ANCLA %d f=%d escena=%d modo=%d\n")
            ids["f_salt"] = s("ANCLA-SALTADA %d\n")
            ids["f_fallo"] = s("ANCLA-FALLO %d\n")
            if TABLA_SITIO == "hueco":
                ti = data.add(blob, 32)
                ids["T"], ids["sitio"] = (lambda: data.addr(ti)), "hueco"
            else:
                ids["T"], ids["sitio"] = (lambda: TABLE_ADDR), "alta"
                assert len(blob) <= TABLE_MAX, f"tabla de {len(blob):#x} B: máximo {TABLE_MAX:#x}"
            return name, "pad_anclado", ids
        if kind == "pad_replay":
            raise SystemExit("@pad_replay retirado (T4.6 s3): arrancando desde ISO no hay memoria libre segura para la "
                             "tabla (el arena llega al FST y mover __ArenaLo rompe el juego). Reproducir con películas "
                             "de Dolphin: tools/oracle/tdol_run.sh … --movie partida.dtm (docs/oracles.md)")
            # (código anterior conservado como referencia)
            rows = []
            for ln in Path(arg).read_text().splitlines():
                if ln.strip() and not ln.startswith("#"):
                    f = [int(x, 16) for x in ln.split()]
                    assert len(f) == 14, ln
                    rows.append(f)
            rows.sort(key=lambda r: r[0])
            assert rows and rows[0][0] != 0, "la tabla no puede empezar en el frame 0 (0 = tabla sin cargar)"
            table = b"".join(struct.pack(">14I", *r) for r in rows) + struct.pack(">14I", 0xFFFFFFFF, *[0] * 13)
            assert len(table) <= TABLE_MAX, f"tabla de {len(table):#x} B: máximo {TABLE_MAX:#x} (~17 000 frames)"
            c = data.add(struct.pack(">I", TABLE_ADDR), 4)  # cursor → inicio de la tabla
            return name, kind, {"table_bytes": table, "cursor": c, "rows": len(rows)}
        if kind == "state_hash":  # @state_hash  |  @state_hash=0xLO-0xHI/K  (K trozos, para buscar divergencias)
            rng = (HASH_RANGE[0], HASH_RANGE[1], 1)
            if arg:
                m = re.match(r"(0x[0-9A-Fa-f]+)-(0x[0-9A-Fa-f]+)(?:/(\d+))?$", arg)
                rng = (int(m.group(1), 16), int(m.group(2), 16), int(m.group(3) or 1))
            fmts = [s("STATE %08x %08x\n")] if rng[2] == 1 else [s(f"STATE{c} %08x %08x %08x\n") for c in range(rng[2])]
            return name, kind, {"fmt": fmts, "range": rng}
        raise SystemExit(f"gancho especial desconocido: {kind}")
    nofp = spec.startswith("!")   # T8.18 (A): «!FUNC=formato;args»: el stub no toca los FPR (funciones de interrupción)
    if nofp: spec = spec[1:]
    name, _, rest = spec.partition("=")
    if rest:
        fmt, _, args = rest.partition(";")
        fmt = fmt.encode().decode("unicode_escape")
        args = [x.strip() for x in args.split(",") if x.strip()]
    else:
        args = ["r3", "r4", "r5", "r6"]
        fmt = f"TDOL {name} " + " ".join(["%08x"] * len(args)) + "\n"
    assert len(args) <= 7, f"{name}: máximo 7 argumentos"
    return name, "report", {"fmt": s(fmt), "args": args, "nofp": nofp}


TABLA_SITIO = "hueco"   # RKO (05/11/26 21:49) — T7.15 (B): dónde va la tabla anclada (main, --tabla)


def main():
    global TABLA_SITIO
    ap = argparse.ArgumentParser()
    ap.add_argument("--version", default="G4NJDA")
    ap.add_argument("--out", type=Path)
    ap.add_argument("--hooks", dest="hooks_file", action="append", default=[])
    ap.add_argument("--patch-ini", type=Path)
    # RKO (05/11/26 21:49) — T7.15 (B): hueco = dentro de la sección (0x80001900-0x80003000, con el código); alta = en
    # 0x81700000, escrita por Dolphin con el parche [OnFrame] de --patch-ini; auto = hueco si cabe
    ap.add_argument("--tabla", choices=("auto", "hueco", "alta"), default="auto")
    ap.add_argument("hooks", nargs="*")
    a = ap.parse_args()
    a.out = a.out or ROOT / "build/tdol" / a.version / "main.dol"
    syms = symbols(a.version)
    dol = Dol((ROOT / "orig" / a.version / "sys/main.dol").read_bytes())
    specs = list(a.hooks)
    for hf in a.hooks_file:
        specs += [ln.strip() for ln in Path(hf).read_text().splitlines() if ln.strip() and not ln.strip().startswith("#")]
    osreport = syms["OSReport"]

    # RKO (12/11/26 21:28) — T7.22 (A): ganchos ENCADENADOS. Los stubs van en la sección en el orden dado (con un gancho por
    # función, byte a byte como antes); la cadena de cada función pone primero los @pad_replay y luego el resto en el orden
    # dado. Dos pasadas para conocer la dirección del siguiente stub (los tamaños no dependen de ella).
    def cadenas(hooks):
        nxt, cabeza = {}, set()
        for name in dict.fromkeys(h[0] for h in hooks):
            idx = [i for i, h in enumerate(hooks) if h[0] == name]
            idx.sort(key=lambda i: 0 if hooks[i][1] in ("pad_replay", "pad_anclado") else 1)   # sort estable
            cabeza.add(idx[0])
            for a, b in zip(idx, idx[1:]): nxt[a] = b
        return nxt, cabeza

    def assemble(base, hooks, data):
        nxt, cabeza = cadenas(hooks)
        pcs = [base] * len(hooks)
        for _ in range(2):
            code, placed = [], []
            for i, (name, kind, ids) in enumerate(hooks):
                entry = syms[name]
                assert not (TRK_RANGE[0] <= entry < TRK_RANGE[1]), f"{name}: rango TRK prohibido"
                first = dol.r32(entry)
                assert not is_pc_relative(first), f"{name}: primera instrucción relativa al PC ({first:08X})"
                s = Asm(base + 4 * len(code))
                pcs[i] = s.pc0
                build_stub(kind, s, entry, first, osreport, data, ids, pcs[nxt[i]] if i in nxt else None)
                placed.append((name, entry, s.pc0, kind, first, ids, i in cabeza, nxt.get(i)))
                code += s.finish()
        return code, placed

    def construir(sitio):
        global TABLA_SITIO
        TABLA_SITIO = sitio
        data = Data()
        hooks = [parse_hook(sp, data) for sp in specs]
        code, _ = assemble(SECTION_ADDR, hooks, data)        # 1ª pasada: tamaño del código
        data.layout(SECTION_ADDR + 4 * len(code))             # los datos van detrás
        code, placed = assemble(SECTION_ADDR, hooks, data)    # 2ª pasada con direcciones reales
        blob = bytearray(b"".join(struct.pack(">I", w) for w in code) + data.blob)
        size = (len(blob) + 0x1F) & ~0x1F
        blob += b"\0" * (size - len(blob))
        return hooks, placed, blob, size, 4 * len(code)

    hooks, placed, blob, size, ncode = construir("alta" if a.tabla == "alta" else "hueco")
    if a.tabla == "auto" and size > SECTION_MAX:
        print(f"  la sección con la tabla ({size:#x} B) no cabe en el hueco ({SECTION_MAX:#x} B): tabla en 0x{TABLE_ADDR:08X}")
        hooks, placed, blob, size, ncode = construir("alta")
    tables = [ids for _, _, _, kind, _, ids, _, _ in placed if kind in ("pad_replay", "pad_anclado")]
    assert len(tables) <= 1, "un solo @pad_replay por T-DOL"
    assert size <= SECTION_MAX, f"la sección ({size:#x} B) no cabe en {SECTION_MAX:#x}"
    for name, entry, pc, kind, first, ids, cab, nx in placed:
        extra = f", {ids['rows']}" if kind in ("pad_replay", "pad_anclado") else ""
        if nx is not None: extra += f"; sigue en el stub 0x{placed[nx][2]:08X}"   # T7.22 (A): encadenado
        if cab:
            dol.w32(entry, Asm._b(entry, pc, False))
            print(f"  gancho {name}@{kind} @0x{entry:08X} → stub 0x{pc:08X} (desplazada {first:08X}{extra})")
        else:
            print(f"  gancho {name}@{kind} (encadenado) → stub 0x{pc:08X}{extra}")
    slot = dol.add_text(SECTION_ADDR, bytes(blob))
    a.out.parent.mkdir(parents=True, exist_ok=True)
    a.out.write_bytes(dol.d)
    ini = a.patch_ini or a.out.parent / f"{a.version}.ini"   # parche de juego para Dolphin (GameSettings/<ID>.ini)
    alta = [t for t in tables if t.get("sitio", "alta") == "alta"]
    if alta:
        tb = alta[0]["table_bytes"]
        lines = ["# RKO — generado por tools/hookpatch.py: tabla de @pad_replay en 0x81700000 (ANCLAS.md §4)", "[OnFrame]",
                 "$tdol_pad_replay"]
        lines += [f"0x{TABLE_ADDR + k:08X}:dword:0x{struct.unpack_from('>I', tb.ljust((len(tb) + 3) & ~3, b'\0'), k)[0]:08X}"
                  for k in range(0, len(tb), 4)]
        lines += ["[OnFrame_Enabled]", "$tdol_pad_replay", ""]
        ini.write_text("\n".join(lines))
        print(f"  tabla de pad_replay: {len(tb):#x} B en 0x{TABLE_ADDR:08X} → parche {ini} (copiarlo a GameSettings/)")
    elif ini.exists():
        # RKO (05/11/26 21:49) — T7.15 (B): antes se borraba; los agentes no borran nada (avisa y sigue)
        print(f"  !! queda un parche viejo {ini}: este T-DOL no lo necesita (no lo copies a GameSettings/)")
    for t in tables:
        if t.get("sitio") == "hueco":
            print(f"  tabla anclada en el hueco: {len(t['table_bytes']):#x} B; código {ncode:#x} B; sección "
                  f"{size:#x} de {SECTION_MAX:#x} B (libres {SECTION_MAX - size:#x})")
    print(f"T-DOL {a.version}: {len(hooks)} ganchos, sección T{slot} 0x{SECTION_ADDR:08X}+0x{size:X} (reserva del "
          f"depurador; arena intacto) → {a.out}")


if __name__ == "__main__":
    main()
