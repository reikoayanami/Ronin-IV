#!/usr/bin/env python3
# RKO (27/09/26 09:25) — T5.20: volcado de un script SEQ de la ISO del usuario (solo depuración; la salida va a build/,
# nunca al repo). Extrae el fichero de un .fpk (tools/fpk_ref.py) y lo imprime por palabras con su desplazamiento,
# marcando la cabecera (hilos - 1, globales, pila) y las cadenas en línea. El tamaño de cada opcode lo decide su
# manejador, así que esto no desensambla: se lee junto con la traza del port (SCON4_SEQ_TRACE).
# Uso: seq_dump.py ISO FPK NOMBRE [DESDE [HASTA]]   p. ej. seq_dump.py orig/G4NJDA/G4NJDA.iso fpack/seq0000.fpk kuro/loading.seq
import struct
import sys
from fpk_ref import fst_file, lzs

def extract(iso, fpk, name):
    with open(iso, "rb") as f:
        off, length = fst_file(f, fpk)
        f.seek(off); pk = f.read(length)
    count, table = struct.unpack_from(">II", pk, 4)
    for k in range(count):
        nm, o, cs, sz = struct.unpack_from(">16s4xIII", pk, table + k * 32)
        nm = nm.split(b"\0")[0].decode()
        if nm.lower().endswith(name.lower()) or name.lower().endswith(nm.lower()):
            return pk[o:o + cs] if cs == sz else lzs(pk[o:o + cs], sz)
    sys.exit(f"{name} no está en {fpk}")

def main():
    iso, fpk, name = sys.argv[1:4]
    lo = int(sys.argv[4], 0) if len(sys.argv) > 4 else 0
    d = extract(iso, fpk, name)
    hi = int(sys.argv[5], 0) if len(sys.argv) > 5 else len(d)
    n, g, s, x = struct.unpack_from(">4I", d, 0)
    print(f"# {name}: {len(d):#x} B; hilos {n + 1}, globales {g}, pila {s}, {x:#x}")
    for a in range(lo & ~3, min(hi, len(d)), 4):
        w = struct.unpack_from(">I", d, a)[0]
        txt = "".join(chr(c) if 32 <= c < 127 else "." for c in d[a:a + 4])
        print(f"+{a:05X}  {w:08X}  {txt}")

if __name__ == "__main__":
    main()
