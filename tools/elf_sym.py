#!/usr/bin/env python3
# RKO (26/09/26 10:00) — Imprime en hex los bytes de símbolos de un .o ELF big-endian (MWCC), o compara dos.
# Uso: elf_sym.py OBJ SYM            → hex de SYM
#      elf_sym.py OBJ SYM_A SYM_B    → "igual"/"distinto" (código de dos funciones, sin mirar relocs)
import struct
import sys


def syms(path):
    d = open(path, "rb").read()
    shoff = struct.unpack_from(">I", d, 0x20)[0]
    shnum = struct.unpack_from(">H", d, 0x30)[0]
    sh = [struct.unpack_from(">10I", d, shoff + i * 40) for i in range(shnum)]
    st = next(i for i, s in enumerate(sh) if s[1] == 2)
    name = lambda sec, o: d[sh[sec][4] + o:d.index(b"\0", sh[sec][4] + o)].decode()
    out = {}
    for k in range(sh[st][5] // 16):
        n, v, sz, _info, _oth, ndx = struct.unpack_from(">IIIBBH", d, sh[st][4] + k * 16)
        if ndx and ndx < shnum and sz:
            out[name(sh[st][6], n)] = d[sh[ndx][4] + v:sh[ndx][4] + v + sz]
    return out


if __name__ == "__main__":
    s = syms(sys.argv[1])
    if len(sys.argv) == 3:
        print(s[sys.argv[2]].hex().upper())
    else:
        print("igual" if s[sys.argv[2]] == s[sys.argv[3]] else "distinto")
