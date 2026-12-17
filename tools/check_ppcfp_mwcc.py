#!/usr/bin/env python3
# RKO (26/09/26 17:20) — T4.5: comprueba que en el .o de MWCC de tests/guest/ppcfp_mwcc.c cada función contiene
# la instrucción de Gekko de su macro (y que PPC_FP2U llama a __cvt_fp2unsigned, el runtime de MWCC).
# Uso: check_ppcfp_mwcc.py OBJ
import struct
import sys

sys.path.insert(0, __import__("os").path.dirname(__file__))
from elf_sym import syms  # noqa: E402

# (opcode primario, campo XO, ancho del XO: 5 = forma A bits 26-30, 10 = forma X bits 21-30)
WANT = {
    "t_fmadds": (59, 29, 5), "t_fmsubs": (59, 28, 5), "t_fnmadds": (59, 31, 5), "t_fnmsubs": (59, 30, 5),
    "t_fmadd": (63, 29, 5), "t_fmsub": (63, 28, 5), "t_fmuls": (59, 25, 5), "t_fres": (59, 24, 5),
    "t_frsqrte": (63, 26, 5), "t_fsel": (63, 23, 5), "t_fctiwz": (63, 15, 10),
}
obj = sys.argv[1]
s = syms(obj)
bad = 0
for fn, (op, xo, w) in WANT.items():
    code = s[fn]
    words = struct.unpack(f">{len(code) // 4}I", code)
    hit = any(x >> 26 == op and ((x >> 1) & ((1 << w) - 1)) == xo for x in words)
    if not hit:
        print(f"  {fn}: falta la instrucción (op {op}, xo {xo})"); bad += 1
if b"__cvt_fp2unsigned" not in open(obj, "rb").read():
    print("  t_fp2u: no llama a __cvt_fp2unsigned"); bad += 1
print(f"check_ppcfp_mwcc: {'OK' if not bad else f'{bad} fallo(s)'} ({len(WANT) + 1} macros)")
sys.exit(1 if bad else 0)
