#!/usr/bin/env python3
# RKO (23/11/26 21:48) — T8.24 (C): prueba de tools/tdol/final_patch.py SIN datos del juego: un DOL falso con una sola sección de texto que contiene las
# cuatro instrucciones de la escena 1 (li r3,1 · li r4,0 · li r5,0 · bl h4m_play, con el destino de config/G4NJDA/symbols.txt). Comprueba los
# dos valores de b, que solo cambian esas palabras, y que se niega con un DOL ya parcheado o con otra cosa en lugar del bl. Todo en memoria.
#   python3 -I tools/tdol/test_final_patch.py
import struct
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
import final_patch as fp   # noqa: E402
import hookpatch as hp     # noqa: E402

BASE, TAM = 0x8000CB00, 0x80


def dol_falso(bl=None):
    cab = bytearray(0x100)
    struct.pack_into(">I", cab, 0, 0x100)            # offset de T0
    struct.pack_into(">I", cab, 0x48, BASE)          # dirección de T0
    struct.pack_into(">I", cab, 0x90, TAM)           # tamaño de T0
    cuerpo = bytearray(b"\x60\x00\x00\x00" * (TAM // 4))   # nop
    h4m = hp.symbols("G4NJDA")["h4m_play"]
    if bl is None:
        bl = 0x48000001 | ((h4m - fp.BL_H4M) & 0x03FFFFFC)
    for d, w in ((0x8000CB30, 0x38600001), (0x8000CB34, 0x38800000), (0x8000CB38, 0x38A00000), (fp.BL_H4M, bl)):
        struct.pack_into(">I", cuerpo, d - BASE, w)
    return bytes(cab + cuerpo)


def palabras(d):
    return [struct.unpack_from(">I", d, 0x100 + i)[0] for i in range(0, TAM, 4)]


def main():
    orig = dol_falso()
    for b, li5 in ((0, 0x38A00000), (1, 0x38A00001)):
        nuevo = fp.parchear(orig, b)
        assert len(nuevo) == len(orig)
        po, pn = palabras(orig), palabras(nuevo)
        dif = {BASE + 4 * i: (o, n) for i, (o, n) in enumerate(zip(po, pn)) if o != n}
        esperado = {0x8000CB30: (0x38600001, 0x38600002)}
        if b:
            esperado[0x8000CB38] = (0x38A00000, li5)
        assert dif == esperado, (b, {hex(k): v for k, v in dif.items()})
        try:
            fp.parchear(nuevo, b)
        except AssertionError:
            pass
        else:
            raise SystemExit(f"b={b}: aceptó un DOL ya parcheado")
    try:
        fp.parchear(dol_falso(bl=0x60000000))
    except AssertionError:
        pass
    else:
        raise SystemExit("aceptó un DOL sin el bl h4m_play")
    print("test_final_patch: OK (b = 0 y 1, solo cambian 0x8000CB30 y 0x8000CB38, rechaza parcheado y sin bl)")


if __name__ == "__main__":
    main()
