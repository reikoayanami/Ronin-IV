#!/usr/bin/env python3
# RKO (10/12/26 14:00) — T9.17 (A): ISO SINTÉTICAS (pocos KB, nada del juego) para el MODO DE PRUEBA de la app scon4 de la Vita (port/src/vita/iso_buscar.h).
# Escribe en SALIDA:
#   version_equivocada.iso  ID SG4JDA, un DOL sintético legible (su sha1 no es el de la 2.1.0) y un FST que cabe      → pantalla «versión equivocada»
#   danada_truncada.iso     ID SG4JDA, el DOL apunta más allá del final (como una ISO cortada antes del DOL)          → pantalla «dañada»
#   otro_juego.iso          ID G4NJDA (otro juego: se ignora)                                                         → «no encontrada» si va sola
#   modo_prueba.txt         activa el modo de prueba (una línea «idioma=es» o «idioma=en» fuerza el idioma)
# En la Vita: ux0:data/scon4/pruebas/modo_prueba.txt + UNA de las ISO en ux0:data/scon4/pruebas/iso/ (o ninguna: «no encontrada»). Sin modo_prueba.txt la app
# busca la ISO de verdad y no mira pruebas/.
# Uso: python3 -I iso_falsa.py SALIDA
import os
import struct
import sys

DOL_OFF, FST_OFF, FICH_OFF, FICH_LEN = 0x2000, 0x3000, 0x4000, 0x1000


def iso(ident, dol_off=DOL_OFF, tam=FICH_OFF + FICH_LEN):
    b = bytearray(FICH_OFF + FICH_LEN)
    b[0:6] = ident
    b[0x20:0x20 + 24] = b"ISO SINTETICA T9.17 (A)\0"
    struct.pack_into(">IIII", b, 0x420, dol_off, FST_OFF, 26, 26)
    # DOL: texto 0 en 0x100 (0x100 bytes), datos 0 en 0x200 (0x80 bytes)
    d = DOL_OFF
    struct.pack_into(">I", b, d + 0x00, 0x100)
    struct.pack_into(">I", b, d + 0x48, 0x80003100)
    struct.pack_into(">I", b, d + 0x90, 0x100)
    struct.pack_into(">I", b, d + 0x1C, 0x200)
    struct.pack_into(">I", b, d + 0x48 + 0x1C, 0x80004000)
    struct.pack_into(">I", b, d + 0x90 + 0x1C, 0x80)
    for i in range(0x100, 0x280):
        b[d + i] = (i * 7 + 99) & 0xFF
    # FST: raíz con 2 entradas y un fichero «a»
    b[FST_OFF] = 1
    struct.pack_into(">I", b, FST_OFF + 8, 2)
    struct.pack_into(">II", b, FST_OFF + 12 + 4, FICH_OFF, FICH_LEN)
    b[FST_OFF + 24:FST_OFF + 26] = b"a\0"
    return bytes(b[:tam])


def main():
    if len(sys.argv) != 2:
        sys.exit("uso: iso_falsa.py SALIDA")
    sal = sys.argv[1]
    os.makedirs(sal, exist_ok=True)
    fich = {
        "version_equivocada.iso": iso(b"SG4JDA"),
        "danada_truncada.iso": iso(b"SG4JDA", dol_off=0x00100000),
        "otro_juego.iso": iso(b"G4NJDA"),
        "modo_prueba.txt": b"# activa el modo de prueba de la app scon4 (T9.17); idioma=es o idioma=en fuerza el idioma\n",
    }
    for n, c in fich.items():
        with open(os.path.join(sal, n), "wb") as f:
            f.write(c)
        print(f"{n}: {len(c)} bytes")


if __name__ == "__main__":
    main()
