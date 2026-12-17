#!/usr/bin/env python3
# RKO (22/11/26 23:41) — T8.19 (D): segunda pasada sobre un T-DOL de tools/hookpatch.py para el oráculo del VÍDEO (G4NJDA): ganchos en
# MITAD de función (hookpatch.py solo engancha entradas) justo DESPUÉS de `bl HVQM4DecodeIpic` (0x800CB9A4) y `bl HVQM4DecodePpic`
# (0x800CB9E0) en fn_800CB8CC (HVQM4PlayerEx.c). Allí el búfer present ya tiene los tres planos del fotograma, contiguos y sin stride
# (SDK 1.5): Y 640×480, U 320×240, V 320×240 en *(*(player+0x3F8)+0xC) (player = r29; es el r5 que recibió HVQM4Decode*). El stub
# hace FNV-1a de 32 bits sobre PALABRAS de 32 bits big-endian de cada plano (h = 0x811C9DC5; h = (h ^ w) · 0x01000193; el formato
# pactado con C en build/t819/AVISOS.md: columnas fnvY/fnvU/fnvV de build/hvqm4_ref) y escribe por OSReport
#   «HVQ seq disp_id tipo fnvY fnvU fnvV present»
# seq = n.º de fotograma decodificado desde el arranque (contador propio en la sección), disp_id = r31 (1.ª palabra del fotograma:
# n.º de muestra dentro del GOP), tipo = r30 & 0xFFFF (0x10 I, 0x20 P). La instrucción desplazada es `lwz r3, 0x3F8(r29)` en las dos
# (comprobado: no relativa al PC); r0, ctr y cr0 están muertos ahí (el código siguiente hace li r0 / clrlwi + cmplwi).
# El hash cuesta ciclos emulados (≈ 115 000 vueltas por fotograma): la temporización se mide en otra ejecución SIN estos ganchos.
#   video_patch.py --dol T-DOL_DE_HOOKPATCH --out MAIN.dol [--ending]
# --ending: además, a la entrada de h4m_play, si movie == 1 (la apertura de la escena 1) pasa a 2 (ending.h4m, que solo lanza el final
# de la historia) y escribe «VID H4M tbu tbl movie a b frame» como tools/tdol/video.hooks (con el movie ya cambiado): así la escena 1
# decodifica el final y la comparación con Tilka cubre los 4 ficheros. Solo para el hash (la escena 1 deja de ser la del juego); no se
# puede juntar con el gancho H4M de video.hooks (usar --solo-alinear en video_dolphin.sh).
# La sección nueva va detrás de la de hookpatch.py (0x80001900…) y tiene que acabar antes de 0x80003000 (hookpatch.SECTION_MAX).
import argparse
import struct
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
import hookpatch as hp   # noqa: E402  (Asm, Dol, symbols, prologue/epilogue, report)

SITIOS = {0x800CB9A4: "Ipic", 0x800CB9E0: "Ppic"}
DESPLAZADA = 0x807D03F8          # lwz r3, 0x3F8(r29)
PLANOS = (640 * 480 // 4, 320 * 240 // 4, 320 * 240 // 4)   # palabras de Y, U, V
FNV_BASE, FNV_PRIMO = 0x811C9DC5, 0x01000193
FMT = b"HVQ %d %08x %x %08x %08x %08x %08x\n\0"


def mullw(s, rt, ra, rb): s.emit((31 << 26) | (rt << 21) | (ra << 16) | (rb << 11) | (235 << 1))
def lwzu(s, rt, d, ra): s.D(33, rt, ra, d)
def mtctr(s, rs): s.emit((31 << 26) | (rs << 21) | (9 << 16) | (467 << 1))
def bdnz(s, dst): s.emit((16 << 26) | (16 << 21) | ((dst - s.pc) & 0xFFFC))


def stub(s, sitio, osreport, fmt_addr, seq_addr):
    hp.prologue(s)                                   # guarda r3-r31 y f1-f8 (hilo decodificador: contexto normal)
    s.lwz(5, 0x3F8, 29); s.lwz(5, 0xC, 5)            # r5 = present
    s.mr(10, 5)                                      # 7.º argumento: la dirección del búfer
    s.addi(5, 5, -4)
    s.li32(9, FNV_PRIMO)
    for k, n in enumerate(PLANOS):                   # r7, r8, r11 = fnvY, fnvU, fnvV
        rd = (7, 8, 11)[k]
        s.li32(rd, FNV_BASE); s.li32(0, n); mtctr(s, 0)
        top = s.pc
        lwzu(s, 6, 4, 5); s.xor(rd, rd, 6); mullw(s, rd, rd, 9); bdnz(s, top)
    s.mr(9, 11)                                      # r7 Y, r8 U, r9 V (el primo ya no hace falta)
    s.lw_abs(4, seq_addr); s.addi(0, 4, 1)
    s.addis(12, 0, hp.ha(seq_addr)); s.stw(0, hp.lo(seq_addr), 12)
    s.mr(5, 31)                                      # disp_id
    s.andi_(6, 30, 0xFFFF)                           # tipo
    hp.report(s, osreport, fmt_addr)
    hp.epilogue(s, DESPLAZADA, sitio)


FMT_H4M = b"VID H4M %08x %08x %08x %08x %08x %08x\n\0"
H4M_PRIMERA = 0x9421FFE0          # stwu r1, -0x20(r1)


def stub_h4m(s, entrada, osreport, fmt_addr):
    hp.prologue(s)
    s.lwz(3, 0x0C, 1); s.cmpwi(3, 1); s.bc("ne", "sigue")
    s.li(3, 2); s.stw(3, 0x0C, 1)                    # r3 guardado = 2: el lmw del epílogo lo repone
    s.label("sigue")
    s.mftb(4, True); s.mftb(5); s.lwz(6, 0x0C, 1); s.lwz(7, 0x10, 1); s.lwz(8, 0x14, 1)
    s.lw_abs(9, hp.FRAME_VAR)
    hp.report(s, osreport, fmt_addr)
    hp.epilogue(s, H4M_PRIMERA, entrada)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--dol", type=Path, required=True)
    ap.add_argument("--out", type=Path, required=True)
    ap.add_argument("--ending", action="store_true")
    a = ap.parse_args()
    dol = hp.Dol(a.dol.read_bytes())
    syms = hp.symbols("G4NJDA")
    osreport = syms["OSReport"]
    h4m = syms["h4m_play"]
    sitios = dict(SITIOS)
    if a.ending:
        assert dol.r32(h4m) == H4M_PRIMERA, "h4m_play ya enganchado (¿video.hooks? usar --solo-alinear)"
        sitios[h4m] = "h4m"

    i = next(i for i in range(7) if dol.size[i] and dol.addr[i] == hp.SECTION_ADDR)
    base = (hp.SECTION_ADDR + dol.size[i] + 0x1F) & ~0x1F
    for sitio in SITIOS:   # (el de h4m_play ya se comprobó arriba)
        got = dol.r32(sitio)
        assert got == DESPLAZADA, f"0x{sitio:08X}: {got:08X} (¿ya enganchado o no es G4NJDA?)"
    for _ in range(2):   # 1.ª pasada: tamaños; 2.ª con la dirección real de los datos
        code, pcs = [], {}
        fmt_addr = getattr(main, "fmt", base); seq_addr = getattr(main, "seq", base); fh = getattr(main, "fh", base)
        for sitio in sitios:
            s = hp.Asm(base + 4 * len(code)); pcs[sitio] = s.pc0
            if sitio == h4m and a.ending: stub_h4m(s, sitio, osreport, fh)
            else: stub(s, sitio, osreport, fmt_addr, seq_addr)
            code += s.finish()
        main.seq = base + 4 * len(code)
        main.fmt = main.seq + 4
        main.fh = main.fmt + len(FMT)
    blob = b"".join(struct.pack(">I", w) for w in code) + struct.pack(">I", 0) + FMT + FMT_H4M
    blob += b"\0" * (-len(blob) % 32)
    assert base + len(blob) <= hp.SECTION_ADDR + hp.SECTION_MAX, f"no cabe: 0x{base:08X}+{len(blob):#x}"
    for sitio, pc in pcs.items():
        dol.w32(sitio, hp.Asm._b(sitio, pc, False))
        print(f"  gancho HVQ {sitios[sitio]} @0x{sitio:08X} → stub 0x{pc:08X}")
    slot = dol.add_text(base, blob)
    a.out.write_bytes(dol.d)
    print(f"video_patch: sección T{slot} 0x{base:08X}+0x{len(blob):X} (hasta 0x{base + len(blob):08X}) → {a.out}")


if __name__ == "__main__":
    main()
