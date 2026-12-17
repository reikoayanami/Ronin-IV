#!/usr/bin/env python3
# RKO (23/11/26 21:35) — T8.24 (A): segunda pasada sobre un T-DOL de tools/hookpatch.py: la COLUMNA DEL VÍDEO del port (SCON4_PAD_VIDEO,
# port/src/os/pad.c, padr_video_hook) calculada en Dolphin por el propio juego (G4NJDA), evento a evento. El mismo hash por construcción:
# FNV-1a de 64 bits (base 0xCBF29CE484222325, primo 0x100000001B3) byte a byte, en el orden de la RAM de consola (big-endian), sobre
#  - F: las teselas de cada fotograma mostrado: lbl_80240358+0x288, ancho·alto + (ancho/2)·(alto/2)·2 B (ancho +0x34, alto +0x38), lo que
#    hashea el port en fn_800CCC20 tras fn_800C9DCC/fn_800CAB14. Gancho a mitad de fn_800CCC20 en 0x800CCCD4 (`addi r0, r3, 1`: r3 = +0x44
#    antes de sumar; el stub informa r3 + 1 = el contador del port tras subir). La instrucción desplazada escribe r0 (el epílogo de hookpatch
#    deja r0 = LR: por eso no vale 0x800CCCD8, `stw r0`); ctr y cr0 están muertos ahí (sigue `bl VIWaitForRetrace`).
#  - A: cada búfer de 0x3C0 B que el callback de AI DMA del vídeo (fn_800CC97C) entrega: *(lbl_80240358 + 0x258 + 4·(+0x250)), el mismo
#    que hashea el port antes de DCFlushRange. Gancho en 0x800CCB44 (`lwz r0, 0x250(r30)`, destino de rama: da igual, se ejecuta el stub),
#    ya rellenos los ceros; corre en INTERRUPCIÓN: el stub no toca los FPR (prologue fp=False, como «!FUNC» de hookpatch).
# Cada evento escribe por OSReport (las líneas que parta una interrupción las cose tools/oracle/sonido_log.py):
#   «VHF seq n frame hi lo dir bytes»   seq = n.º de fotograma mostrado desde el arranque (contador propio), n = +0x44 tras sumar
#   «VHA seq frame hi lo dir tbl»       seq = n.º de búfer de AI del vídeo desde el arranque; tbl = time base (parte baja)
# frame = frame lógico (0x80223460); hi:lo = el FNV-1a 64 (16 cifras como en la columna del port: hi y lo en %08x).
# Coste: ≈ 8 instrucciones por byte (460 800 B por fotograma ≈ 3,8 M; 960 B por búfer ≈ 8 k): cambia la temporización (ver el informe de
# T8.24 A); el ORDEN y el VALOR de los eventos no deberían cambiar salvo que el reproductor suelte fotogramas (se ve en n y seq).
#   video_hash.py --dol T-DOL_DE_HOOKPATCH --out MAIN.dol
# La sección va detrás de la de hookpatch.py (0x80001900…) y tiene que acabar antes de 0x80003000 (hookpatch.SECTION_MAX).
# Prueba: tools/tdol/test_video_hash.py (un intérprete mínimo de PowerPC ejecuta el bucle del stub y lo compara con el FNV de Python).
import argparse
import struct
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
import hookpatch as hp   # noqa: E402

MOVIE = 0x80240358                  # lbl_80240358 (HvqMovie)
SITIO_F, DESPL_F = 0x800CCCD4, 0x38030001   # addi r0, r3, 1   (fn_800CCC20)
SITIO_A, DESPL_A = 0x800CCB44, 0x801E0250   # lwz r0, 0x250(r30) (fn_800CC97C)
FNV_BASE, FNV_PRIMO = 0xCBF29CE484222325, 0x100000001B3
FMT_F = b"VHF %d %d %08x %08x %08x %08x %08x\n\0"
FMT_A = b"VHA %d %08x %08x %08x %08x %08x\n\0"


def mullw(s, rt, ra, rb): s.emit((31 << 26) | (rt << 21) | (ra << 16) | (rb << 11) | (235 << 1))
def mulhwu(s, rt, ra, rb): s.emit((31 << 26) | (rt << 21) | (ra << 16) | (rb << 11) | (11 << 1))
def lwzu(s, rt, d, ra): s.D(33, rt, ra, d)
def lbzu(s, rt, d, ra): s.D(35, rt, ra, d)
def mtctr(s, rs): s.emit((31 << 26) | (rs << 21) | (9 << 16) | (467 << 1))
def bdnz(s, dst): s.emit((16 << 26) | (16 << 21) | ((dst - s.pc) & 0xFFFC))
def srwi(s, ra, rs, n): s.rlwinm(ra, rs, 32 - n, n, 31)


def paso(s, rb):
    """un byte (en rb, 0-255) en el FNV-1a 64 de r7:r8 (alto:bajo); r9 = 0x1B3; usa r10, r11"""
    s.xor(8, 8, rb)                    # h ^= b (solo el byte bajo)
    mulhwu(s, 10, 8, 9)                # (lo · 0x1B3) >> 32
    s.slwi(11, 8, 8)                   # (h << 40) >> 32 = lo << 8
    s.mulli(7, 7, 0x1B3)               # hi · 0x1B3
    s.add(7, 7, 10); s.add(7, 7, 11)
    s.mulli(8, 8, 0x1B3)               # lo · 0x1B3


def fnv(s, etq):
    """FNV-1a 64 de r4 bytes desde r5 → r7:r8. Palabras con lwzu (4 pasos, de mayor a menor = orden de memoria) y el resto con lbzu."""
    s.li32(7, FNV_BASE >> 32); s.li32(8, FNV_BASE & 0xFFFFFFFF); s.li(9, 0x1B3)
    s.addi(5, 5, -4)
    srwi(s, 3, 4, 2); s.cmpwi(3, 0); s.bc("eq", etq + "_resto")
    mtctr(s, 3)
    top = s.pc
    lwzu(s, 6, 4, 5)
    for sh in (8, 16, 24, 0):
        s.rlwinm(12, 6, sh, 24, 31); paso(s, 12)
    bdnz(s, top)
    s.label(etq + "_resto")
    s.addi(5, 5, 3)                    # r5 apuntaba a la última palabra leída: al byte anterior al siguiente
    s.andi_(3, 4, 3); s.bc("eq", etq + "_fin")
    mtctr(s, 3)
    top = s.pc
    lbzu(s, 12, 1, 5); paso(s, 12)
    bdnz(s, top)
    s.label(etq + "_fin")


def stub_f(s, osreport, fmt, seq):
    hp.prologue(s, fp=False)           # r3-r31 en la pila (r3 = +0x44 antes de sumar, en 0x0C(r1)); sin FPR
    s.lwz(5, 0x288, 31); s.lwz(3, 0x34, 31); s.lwz(4, 0x38, 31)
    mullw(s, 6, 3, 4)                  # ancho · alto (Y en I8)
    srwi(s, 3, 3, 1); srwi(s, 4, 4, 1); mullw(s, 3, 3, 4); s.slwi(3, 3, 1)
    s.add(4, 6, 3)                     # + (ancho/2)·(alto/2)·2 (UV en IA8)
    s.stw(4, 0x08, 1); s.stw(5, 0x80, 1)   # bytes y dir: huecos libres del marco (0x08 y 0x80: sin FPR, 0x80.. no se usa)
    fnv(s, "f")
    s.lw_abs(4, seq); s.addi(4, 4, 1)
    s.addis(12, 0, hp.ha(seq)); s.stw(4, hp.lo(seq), 12)
    s.lwz(5, 0x0C, 1); s.addi(5, 5, 1)     # n = +0x44 tras sumar
    s.lw_abs(6, hp.FRAME_VAR)
    s.lwz(9, 0x80, 1); s.lwz(10, 0x08, 1)     # r4 seq, r5 n, r6 frame, r7:r8 hash, r9 dir, r10 bytes
    hp.report(s, osreport, fmt)
    hp.epilogue(s, DESPL_F, SITIO_F, fp=False)


def stub_a(s, osreport, fmt, seq):
    hp.prologue(s, fp=False)           # interrupción (MSR[FP] = 0): sin FPR
    s.lw_abs(3, MOVIE + 0x250); s.slwi(3, 3, 2)
    s.la(4, MOVIE + 0x258); s.lwzx(5, 4, 3)    # el búfer que va a AIInitDMA
    s.stw(5, 0x80, 1)
    s.li(4, 0x3C0)
    fnv(s, "a")
    s.lw_abs(4, seq); s.addi(4, 4, 1)
    s.addis(12, 0, hp.ha(seq)); s.stw(4, hp.lo(seq), 12)
    s.lw_abs(5, hp.FRAME_VAR)
    s.mr(6, 7); s.mr(7, 8); s.lwz(8, 0x80, 1)   # r4 seq, r5 frame, r6:r7 hash, r8 dir
    s.mftb(9)                                   # r9 = time base (parte baja): el ritmo de la AI
    hp.report(s, osreport, fmt)
    hp.epilogue(s, DESPL_A, SITIO_A, fp=False)


def parchea(dol, solo=None):
    """añade los dos stubs (o solo uno: solo = "F" | "A", para medir lo que cuesta cada uno) a un Dol de hookpatch; devuelve {sitio: pc del stub} y (base, tamaño) de la sección"""
    osreport = hp.symbols("G4NJDA")["OSReport"]
    for sitio, despl in ((SITIO_F, DESPL_F), (SITIO_A, DESPL_A)):
        got = dol.r32(sitio)
        assert got == despl, f"0x{sitio:08X}: {got:08X} (¿ya enganchado o no es G4NJDA?)"
    i = next((i for i in range(7) if dol.size[i] and dol.addr[i] == hp.SECTION_ADDR), None)
    base = (hp.SECTION_ADDR + (dol.size[i] if i is not None else 0) + 0x1F) & ~0x1F   # hookpatch sin ganchos: sección vacía
    datos = {"seq_f": base, "seq_a": base, "fmt_f": base, "fmt_a": base}
    for _ in range(2):   # 1.ª pasada: tamaños; 2.ª con las direcciones reales de los datos
        code, pcs = [], {}
        s = hp.Asm(base); pcs[SITIO_F] = s.pc0
        stub_f(s, osreport, datos["fmt_f"], datos["seq_f"]); code += s.finish()
        s = hp.Asm(base + 4 * len(code)); pcs[SITIO_A] = s.pc0
        stub_a(s, osreport, datos["fmt_a"], datos["seq_a"]); code += s.finish()
        d = base + 4 * len(code)
        datos = {"seq_f": d, "seq_a": d + 4, "fmt_f": d + 8, "fmt_a": d + 8 + len(FMT_F)}
    blob = b"".join(struct.pack(">I", w) for w in code) + struct.pack(">II", 0, 0) + FMT_F + FMT_A
    blob += b"\0" * (-len(blob) % 32)
    assert base + len(blob) <= hp.SECTION_ADDR + hp.SECTION_MAX, f"no cabe: 0x{base:08X}+{len(blob):#x}"
    if solo: pcs = {k: v for k, v in pcs.items() if k == (SITIO_F if solo == "F" else SITIO_A)}
    for sitio, pc in pcs.items():
        dol.w32(sitio, hp.Asm._b(sitio, pc, False))
    slot = dol.add_text(base, blob)
    return pcs, base, len(blob), slot, code


def main():
    ap = argparse.ArgumentParser(description="la columna del vídeo (SCON4_PAD_VIDEO) en el T-DOL")
    ap.add_argument("--dol", type=Path, required=True)
    ap.add_argument("--out", type=Path, required=True)
    ap.add_argument("--solo", choices=("F", "A"), help="solo uno de los dos ganchos (diagnóstico)")
    a = ap.parse_args()
    dol = hp.Dol(a.dol.read_bytes())
    pcs, base, n, slot, _ = parchea(dol, a.solo)
    for sitio, pc in pcs.items():
        print(f"  gancho {'VHF' if sitio == SITIO_F else 'VHA'} @0x{sitio:08X} → stub 0x{pc:08X}")
    a.out.write_bytes(dol.d)
    print(f"video_hash: sección T{slot} 0x{base:08X}+0x{n:X} (hasta 0x{base + n:08X}) → {a.out}")


if __name__ == "__main__":
    main()
