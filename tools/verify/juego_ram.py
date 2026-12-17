#!/usr/bin/env python3
# RKO (19/11/26 18:33) — T8.15 (B): qué palabras de la PARTE DE JUEGO difieren entre dos volcados de SCON4_PAD_DUMP (os/pad.c: la RAM
# de 0x80205C40 al fin de MEM1, big-endian) — p. ej. el sonido encendido frente al apagado en el mismo frame. Salta lo que salta la columna
# «juego» de SCON4_PAD_LOG (padr_skip y padr_audio de os/pad.c, leídos del propio pad.c; y los bloques de salMalloc de A.ram.sal y B.ram.sal)
# y agrupa las palabras
# distintas en tramos con el símbolo de config/G4NJDA/symbols.txt que los contiene (en el montón, sin símbolo: «montón»).
# Uso: juego_ram.py A.ram B.ram [--max N] [--hueco BYTES] [--dtk] [--todo]   (tramos separados por menos de --hueco bytes iguales se juntan;
#   16 por defecto)
# RKO (19/11/26 20:50) — T8.15 (B2): también padr_arranque (con su máscara) como la columna; --dtk salta además padr_dtk
#   (SCON4_PAD_JUEGO=2); --todo no salta nada de pad.c (solo los bloques de .sal), para ver también lo que la columna excluye.
# RKO (12/12/26 09:47) — T10.9: --red compara lo mismo que el hash de la red (gos_estado_hash, os/pad.c): solo salta padr_skip (lo que depende del
#   host: distinto entre Linux y Windows), con el audio dentro (en red, el sonido va siempre encendido) y, en el montón, los punteros a las pilas
#   del port (0x81800000-0x82000000) como uno solo, igual que padr_hstep; sin .sal. Para los volcados de una desincronía (red_desinc.sh).
import argparse
import bisect
import re
import sys

R = str(__import__('pathlib').Path(__file__).resolve().parents[2])
LO, HI_DATOS = 0x80205C40, 0x8027C578


def rangos(dtk, red=False):
    t = open(f"{R}/port/src/os/pad.c", encoding="utf-8").read()
    out = []
    for nombre in ("padr_skip",) if red else ("padr_skip", "padr_audio") + (("padr_dtk",) if dtk else ()):
        m = re.search(nombre + r"\[\]\[2\] = \{(.*?)\n\};", t, re.S)
        out += [(int(a, 16), int(b, 16)) for a, b in re.findall(r"\{0x([0-9A-Fa-f]+)u, 0x([0-9A-Fa-f]+)u\}", m.group(1))]
    return sorted(out)


def mascaras():   # padr_arranque: {dirección, máscara de lo que SÍ entra}
    t = open(f"{R}/port/src/os/pad.c", encoding="utf-8").read()
    m = re.search(r"padr_arranque\[\]\[2\] = \{(.*?)\n\};", t, re.S)
    return {int(a, 16): int(b, 16) for a, b in re.findall(r"\{0x([0-9A-Fa-f]+)u, (0x[0-9A-Fa-f]+|0)u?\}", m.group(1))}


def simbolos():
    s = []
    for l in open(f"{R}/config/G4NJDA/symbols.txt", encoding="utf-8"):
        m = re.match(r"(\S+) = \.(\w+):0x([0-9A-Fa-f]+);.*?size:0x([0-9A-Fa-f]+)", l)
        if m and m[2] not in ("text", "init"):
            s.append((int(m[3], 16), int(m[4], 16), m[1]))
    s.sort()
    return s


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("a")
    ap.add_argument("b")
    ap.add_argument("--max", type=int, default=60)
    ap.add_argument("--hueco", type=int, default=16)
    ap.add_argument("--dtk", action="store_true")
    ap.add_argument("--todo", action="store_true")
    ap.add_argument("--red", action="store_true")
    o = ap.parse_args()
    A = open(o.a, "rb").read()
    B = open(o.b, "rb").read()
    fuera = [] if o.todo else rangos(o.dtk, o.red)
    masc = {} if o.todo or o.red else mascaras()
    for x in () if o.red else (o.a, o.b):   # los bloques de salMalloc (A.ram.sal, si está: SCON4_PAD_JUEGO=1 los escribe con el volcado)
        try:
            for l in open(x + ".sal", encoding="utf-8"):
                if not l.startswith("#") and l.split():
                    a, n = (int(v, 16) for v in l.split())
                    fuera.append((a, a + n))
        except FileNotFoundError:
            pass
    sym = simbolos()
    claves = [x[0] for x in sym]
    tramos = []
    n = min(len(A), len(B))
    for off in range(0, n, 4):
        if A[off:off + 4] == B[off:off + 4]:
            continue
        a = LO + off
        if any(x <= a < y for x, y in fuera):
            continue
        if a in masc and (int.from_bytes(A[off:off + 4], "big") ^ int.from_bytes(B[off:off + 4], "big")) & masc[a] == 0:
            continue
        if o.red and a >= HI_DATOS and all(0x81800000 <= int.from_bytes(X[off:off + 4], "big") < 0x82000000 for X in (A, B)):
            continue   # dos punteros a pilas del port: en el hash del montón son el mismo valor
        if tramos and a - tramos[-1][1] <= o.hueco:
            tramos[-1][1] = a + 4
            tramos[-1][2] += 1
        else:
            tramos.append([a, a + 4, 1])
    print(f"{len(tramos)} tramos distintos ({sum(t[2] for t in tramos)} palabras) " + ("en lo que mide el hash de la red" if o.red else "fuera de MusyX y del audio"))
    for a, b, k in tramos[: o.max]:
        i = bisect.bisect_right(claves, a) - 1
        nm = "montón" if a >= HI_DATOS else "?"
        if i >= 0 and sym[i][0] <= a < sym[i][0] + max(sym[i][1], 4):
            nm = f"{sym[i][2]}+0x{a - sym[i][0]:X}"
        oa, ob = a - LO, b - LO
        va = A[oa:min(ob, oa + 16)].hex()
        vb = B[oa:min(ob, oa + 16)].hex()
        print(f"  {a:08X}-{b:08X} {k:5d} pal  {nm:32s} A={va} B={vb}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
