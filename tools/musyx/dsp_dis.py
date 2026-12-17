#!/usr/bin/env python3
# RKO (20/11/26 01:30) — T8.16 (A): desensamblador mínimo de la DSP de GameCube para leer el microcódigo de MusyX
# (libs/musyx/src/musyx/runtime/dsp_import.c, variante 2.0.3 = la del DOL de G4NJDA en 0x21DB00). El juego de instrucciones NO va
# copiado aquí: se lee en tiempo de ejecución de la tabla de opcodes de Dolphin (Source/Core/Core/DSP/DSPTables.cpp, GPL-2.0-or-later,
# referencia leída y pasada como argumento, nunca versionada en este repo); este guion solo la interpreta como datos.
# RKO (20/11/26 01:57) — T8.16 (R): SÍ se derivan de Dolphin (GPL-2.0-or-later, compatible con la GPL-3.0-or-later del repo; fila en
# docs/PROVENANCE.md): los valores del enum partype_t (TIPOS, de DSPTables.h), los números y nombres de los registros (REGBASE, NOMBRES:
# DSPCore.h / la tabla de nombres de DSPTables.cpp) y la decodificación de los parámetros (params(): la de DSPDisassembler.cpp, reescrita).
# Uso: dsp_dis.py DSPTables.cpp microcodigo.bin [desde [hasta]]   (direcciones en palabras de 16 bits, hex)
import re
import sys

# los tipos de parámetro (el enum de DSPTables.h; los registros de DSPCore.h)
REG = 0x8000
REGBASE = {"IX0": 0x04, "WR0": 0x08, "AXL0": 0x18, "AXL1": 0x19, "AXH0": 0x1A, "ACL0": 0x1C, "ACM0": 0x1E, "ACH0": 0x10,
           "ACC0_FULL": 0x20, "AX0_FULL": 0x22}
TIPOS = {"P_NONE": 0, "P_VAL": 1, "P_IMM": 2, "P_MEM": 3, "P_STR": 4, "P_ADDR_I": 5, "P_ADDR_D": 6, "P_REG": REG,
         "P_REG04": REG | 0x04 << 8, "P_REG08": REG | 0x08 << 8, "P_REG18": REG | 0x18 << 8, "P_REGM18": REG | 0x18 << 8 | 0x10,
         "P_REG19": REG | 0x19 << 8, "P_REGM19": REG | 0x19 << 8 | 0x10, "P_REG1A": REG | 0x1A << 8 | 0x80,
         "P_ACCL": REG | 0x1C << 8, "P_REG1C": REG | 0x1C << 8 | 0x10, "P_ACCM": REG | 0x1E << 8, "P_ACCM_D": REG | 0x1E << 8 | 0x80,
         "P_ACC": REG | 0x20 << 8, "P_ACCH": REG | 0x10 << 8, "P_ACC_D": REG | 0x20 << 8 | 0x80, "P_AX": REG | 0x22 << 8,
         "P_REF": REG | 0x4000, "P_PRG": REG | 0x4000}
REGS_MASK = 0x3F80
NOMBRES = ["AR0", "AR1", "AR2", "AR3", "IX0", "IX1", "IX2", "IX3", "WR0", "WR1", "WR2", "WR3", "ST0", "ST1", "ST2", "ST3",
           "AC0.H", "AC1.H", "CR", "SR", "PROD.L", "PROD.M1", "PROD.H", "PROD.M2", "AX0.L", "AX1.L", "AX0.H", "AX1.H",
           "AC0.L", "AC1.L", "AC0.M", "AC1.M", "ACC0", "ACC1", "AX0", "AX1"]


def tabla(ruta):
    txt = open(ruta, encoding="utf-8").read()
    ops, ext = [], []
    destino = None
    for ln in txt.split("\n"):
        if "s_opcodes_ext" in ln and "=" in ln:
            destino = ext
        elif "s_opcodes" in ln and "=" in ln:
            destino = ops
        m = re.match(r'\s*\{"([^"]+)",\s*(0x[0-9a-fA-F]+),\s*(0x[0-9a-fA-F]+),\s*(\d+),\s*(\d+),\s*\{(.*?)\}\s*,\s*(true|false)', ln)
        if not m or destino is None:
            continue
        params = []
        for p in re.findall(r"\{(P_\w+),\s*(\d+),\s*(\d+),\s*(-?\d+),\s*(0x[0-9a-fA-F]+)\}", m.group(6)):
            params.append((TIPOS[p[0]], int(p[1]), int(p[2]), int(p[3]), int(p[4], 16)))
        destino.append((m.group(1), int(m.group(2), 16), int(m.group(3), 16), int(m.group(4)), params, m.group(7) == "true"))
    return ops, ext


def buscar(t, op):
    for e in t:
        if (op & e[2]) == e[1]:
            return e
    return None


def params(e, op1, op2):
    out = []
    for (tipo, size, loc, lsh, mask) in e[4]:
        v = (op2 if loc >= 1 else op1) & mask
        v = v << -lsh if lsh < 0 else v >> lsh
        if (tipo & 0xFF) == 0x10:
            tipo &= 0xFF00
        if tipo & REG:
            if tipo in (TIPOS["P_ACC_D"], TIPOS["P_ACCM_D"]):
                v = (~v & 1) | ((tipo & REGS_MASK) >> 8)
            else:
                v |= (tipo & REGS_MASK) >> 8
            ref = (tipo & ~REGS_MASK) == TIPOS["P_PRG"]
            out.append(("@" if ref else "") + "$" + (NOMBRES[v] if v < len(NOMBRES) else str(v)))
        elif tipo in (1, 5, 6):
            out.append("0x%04x" % v)
        elif tipo == 2:
            if size != 2 and mask == 0x3F:
                out.append("#%d" % (v - 64 if v & 0x20 else v))
            elif size != 2:
                out.append("#0x%02x" % v)
            else:
                out.append("#0x%04x" % v)
        elif tipo == 3:
            if size != 2:
                v = (v - 256 if v & 0x80 else v) & 0xFFFF
            out.append("@0x%04x" % v)
        else:
            out.append("?%x" % tipo)
    return ", ".join(out)


def main():
    ops, ext = tabla(sys.argv[1])
    b = open(sys.argv[2], "rb").read()
    w = [b[i] << 8 | b[i + 1] for i in range(0, len(b) - 1, 2)]
    pc = int(sys.argv[3], 16) if len(sys.argv) > 3 else 0
    fin = int(sys.argv[4], 16) if len(sys.argv) > 4 else len(w)
    while pc < fin:
        op1 = w[pc]
        e = buscar(ops, op1) or ("CW", 0, 0, 1, [], False)
        op2 = w[pc + 1] if e[3] == 2 and pc + 1 < len(w) else 0
        nombre, extp = e[0], ""
        es7 = (e[1] >> 12) == 3 and (op1 & 0x7F)
        if es7 or ((e[1] >> 12) > 3 and (op1 & 0xFF)):
            x = buscar(ext, op1 & 0x7F if es7 else op1)
            if x:
                nombre += "'" + x[0]
                extp = params(x, op1, op2)
        p = params(e, op1, op2)
        hexs = ("%04x %04x" % (op1, op2)) if e[3] == 2 else ("%04x     " % op1)
        print("%04x  %s  %-12s %s%s" % (pc, hexs, nombre, p, (" : " + extp) if extp else ""))
        pc += e[3]


if __name__ == "__main__":
    main()
