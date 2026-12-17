#!/usr/bin/env python3
# RKO (19/11/26 17:31) — T8.15 (B): compara dos registros SCON4_PAD_LOG con las columnas «juego» (SCON4_PAD_JUEGO=1, os/pad.c): el sonido
# encendido frente al apagado en la PARTE DE JUEGO (sin MusyX ni el audio). Las columnas «juego» son las dos últimas de la fila (tras la de
# la FIFO si la hay): juego (.data..bss sin MusyX ni audio) y juego_monton (el montón sin los bloques de salMalloc; «-» = no calculado).
# RKO (19/11/26 21:00) — T8.15 (B2): --dtk = registros con SCON4_PAD_JUEGO=2 (tres columnas «juego»: juego, juego_monton y juego_sin_dtk);
#   añade el primer frame distinto de juego_sin_dtk y, con --dtk, IGUAL/DISTINTO mira juego_sin_dtk y juego_monton (no juego).
#   También: el primer frame distinto de juego_monton que NO se recupera (desde ahí distinto hasta el final), «monton_final».
# Uso: juego_cmp.py A.frames B.frames [--ref REF.frames] [--tsv F] [--nombre N] [--dtk]
#   Imprime una línea: N  IGUAL|DISTINTO  filas  primer frame distinto de juego, de juego_monton, de la 6.ª (.data..bss entera) y de la
#   escena; y, si las dos acaban en frames distintos, el último de cada una. --ref: además comprueba que las 7 primeras columnas de A
#   son las de REF (la referencia de T5.80: con las columnas nuevas el registro de siempre no cambia). Código 0 si la parte de juego es igual.
import argparse
import sys


def leer(p):
    filas = {}
    orden = []
    with open(p, encoding="utf-8", errors="replace") as f:
        for l in f:
            if l.startswith("#"):
                continue
            c = l.split()
            if len(c) < 7:
                continue
            fr = int(c[0])
            filas[fr] = c
            orden.append(fr)
    return filas, orden


NJ = 2  # columnas «juego» al final de la fila (3 con --dtk)


def primero(a, b, oa, col):
    for fr in oa:
        if fr not in b:
            return None
        x, y = a[fr], b[fr]
        if col == "escena":
            if x[3] != y[3]:
                return fr
            continue
        i = {"datos": 5, "monton": 6}.get(col)
        if i is not None:
            if x[i] != y[i] and x[i] != "-" and y[i] != "-":
                return fr
            continue
        k = {"juego": -NJ, "monton_j": -NJ + 1, "sin_dtk": -1}[col]
        if len(x) < 7 + NJ or len(y) < 7 + NJ:
            raise SystemExit(f"juego_cmp: sin columnas «juego» en el frame {fr} (¿SCON4_PAD_JUEGO=1?)")
        if x[k] != y[k] and x[k] != "-" and y[k] != "-":
            return fr
    return None


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("a")
    ap.add_argument("b")
    ap.add_argument("--ref")
    ap.add_argument("--tsv")
    ap.add_argument("--nombre", default="-")
    ap.add_argument("--dtk", action="store_true")
    o = ap.parse_args()
    global NJ
    NJ = 3 if o.dtk else 2
    a, oa = leer(o.a)
    b, ob = leer(o.b)
    pj = primero(a, b, oa, "juego")
    pm = primero(a, b, oa, "monton_j")
    pd = primero(a, b, oa, "datos")
    pe = primero(a, b, oa, "escena")
    ps = primero(a, b, oa, "sin_dtk") if o.dtk else None
    # monton_final: desde qué frame juego_monton ya no vuelve a coincidir (solo filas con hash calculado en las dos)
    k = -NJ + 1
    ult_igual, mf, hay = None, None, False
    for fr in oa:
        if fr in b and a[fr][k] != "-" and b[fr][k] != "-":
            hay = True
            if a[fr][k] == b[fr][k]:
                ult_igual, mf = fr, None
            elif mf is None:
                mf = fr
    igual = (ps if o.dtk else pj) is None and pm is None and oa == ob
    extra = "" if oa == ob else f" filas {len(oa)}/{len(ob)} último {oa[-1] if oa else '-'}/{ob[-1] if ob else '-'}"
    ref = ""
    if o.ref:
        r, orr = leer(o.ref)
        mal = next((fr for fr in oa if fr not in r or a[fr][:7] != r[fr][:7]), None)
        ref = " ref=IGUAL" if mal is None and oa == orr else f" ref=DISTINTA(frame {mal})"
    txt = (f"{o.nombre}\t{'IGUAL' if igual else 'DISTINTO'}\tfilas={len(oa)}\tjuego={pj if pj is not None else '-'}"
           f"\tjuego_monton={pm if pm is not None else '-'}\tmonton_final={mf if mf is not None else '-'}"
           + (f"\tsin_dtk={ps if ps is not None else '-'}" if o.dtk else "") + f"\tdatos={pd if pd is not None else '-'}\tescena={pe if pe is not None else '-'}{extra}{ref}")
    print(txt)
    if o.tsv:
        with open(o.tsv, "a", encoding="utf-8") as f:
            f.write(txt + "\n")
    return 0 if igual else 1


if __name__ == "__main__":
    sys.exit(main())
