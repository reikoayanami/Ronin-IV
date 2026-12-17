#!/usr/bin/env python3
# RKO (26/11/26 08:14) — T9.2 (B): resumen en el PC de lo que el microbanco de vitaGL (SCON40004/5, port/src/vita/gl/glbanco.c) deja en ux0:data/scon4/res/:
# tablas Markdown por pase (gl.<NN><TIPO>.<variante>.{tsv,txt}) y, para los pases D, el ajuste por mínimos cuadrados de la CPU de enviar
# (sub_p50 y sub_p99, ms) = a + b·n + c·m por camino (n dibujos, m lotes de estado): b = µs por dibujo, c = µs por cambio de estado. Con eso
# proyecta los casos del censo de T9.0 (1v1: 3048 dibujos y 264 lotes; 4 jugadores: 6389 y 191) y, con --g (ms del pase G de A: gxdec + estado
# con caché de DL, p99 del 1v1, y opcionalmente el del 4p), el margen del núcleo del render: 16,68 × 0,85 − G − gen − sub. Solo lee.
# Uso: tools/vita/resumir_gl.py RES [--g G1V1[,G4P]] [--variante vdpm]   (G = p99 en ms, del .gx.txt del pase G de A en la Vita)
import argparse
import glob
import os
import re

# (nombre, dibujos, lotes de estado por frame): censo de T9.0 (docs/f9/imagen.md) y, el de 6 personajes, el pase G de A en Linux (T9.2)
CASOS = [("1v1 (sg4_vscom)", 3048, 264), ("1v1 (ver_1v1)", 2071, 113), ("6 personajes (4p_3mc)", 4116, 215), ("4 jugadores (4p_2cpu)", 6389, 191)]
PRESUPUESTO = 16.68 * 0.85


def leer_tsv(ruta):
    cab, filas = None, []
    for ln in open(ruta, encoding="utf-8", errors="replace"):
        c = ln.rstrip("\n").split("\t")
        if ln.startswith("#"):
            continue
        if cab is None:
            cab = c
            continue
        if len(c) == len(cab):
            filas.append(dict(zip(cab, c)))
    return filas


def ajuste(puntos):
    """mínimos cuadrados de y = a + b·n + c·m (puntos: (n, m, y)); None si no hay 3 combinaciones distintas"""
    if len({(n, m) for n, m, _ in puntos}) < 3:
        return None
    s = [[0.0] * 3 for _ in range(3)]
    t = [0.0] * 3
    for n, m, y in puntos:
        x = (1.0, n, m)
        for i in range(3):
            t[i] += x[i] * y
            for j in range(3):
                s[i][j] += x[i] * x[j]
    # Gauss sin librerías
    a = [r[:] + [t[i]] for i, r in enumerate(s)]
    for i in range(3):
        p = max(range(i, 3), key=lambda k: abs(a[k][i]))
        a[i], a[p] = a[p], a[i]
        if abs(a[i][i]) < 1e-12:
            return None
        for k in range(3):
            if k != i:
                f = a[k][i] / a[i][i]
                a[k] = [x - f * y for x, y in zip(a[k], a[i])]
    return [a[i][3] / a[i][i] for i in range(3)]


def f2(x):
    return f"{float(x):.2f}"


def pase_D(nombre, filas, g):
    print(f"\n### {nombre}\n")
    print("| camino | n | m | vértices | gen p50 | sub p50 | sub p99 | fin p50 | fin p99 | frame p50 | frame p99 | µs/dibujo (sub p50) |")
    print("|---|--:|--:|--:|--:|--:|--:|--:|--:|--:|--:|--:|")
    por = {}
    for r in filas:
        n, m = int(r["n"]), int(r["m"])
        print(f"| {r['modo']} | {n} | {m} | {r['vertices']} | {f2(r['gen_p50'])} | {f2(r['sub_p50'])} | {f2(r['sub_p99'])} | {f2(r['fin_p50'])} | "
              f"{f2(r['fin_p99'])} | {f2(r['frame_p50'])} | {f2(r['frame_p99'])} | {float(r['sub_p50']) * 1000 / n:.2f} |")
        por.setdefault(r["modo"], []).append((n, m, float(r["sub_p50"]), float(r["sub_p99"]), float(r["gen_p99"]), float(r["fin_p99"])))
    print("\nAjuste de la CPU de enviar (ms) = a + b·n + c·m; b en µs por dibujo, c en µs por lote de estado; proyección a los casos del censo:\n")
    cab = "| camino | medida | a (ms) | b (µs/dib) | c (µs/lote) | " + " | ".join(c[0] for c in CASOS) + " |"
    print(cab)
    print("|---|---|--:|--:|--:|" + "--:|" * len(CASOS))
    proy = {}
    for modo, pts in por.items():
        for k, col in ((2, "sub p50"), (3, "sub p99")):
            r = ajuste([(p[0], p[1], p[k]) for p in pts])
            if not r:
                print(f"| {modo} | {col} | (faltan combinaciones) | | |" + " |" * len(CASOS))
                continue
            a, b, c = r
            v = [a + b * n + c * m for _, n, m in CASOS]
            proy[(modo, col)] = v
            print(f"| {modo} | {col} | {a:.2f} | {b * 1000:.2f} | {c * 1000:.2f} | " + " | ".join(f"{x:.2f}" for x in v) + " |")
    if g:
        gen = max((p[4] for pts in por.values() for p in pts), default=0.0)
        print(f"\nMargen del núcleo del render (presupuesto {PRESUPUESTO:.2f} ms = 16,68 × 0,85; G = {", ".join(f"{x:.2f}" for x in g)} ms; gen p99 máx. = {gen:.2f} ms): "
              "positivo = cabe")
        print("\n| camino | " + " | ".join(c[0] for c in CASOS) + " |")
        print("|---|" + "--:|" * len(CASOS))
        for modo in por:
            v = proy.get((modo, "sub p99"))
            if v:
                gs = [g[0], g[0], g[-1], g[-1]]  # G del 1v1 para los 1v1; el 2.º valor de --g para 6 personajes y 4 jugadores
                print(f"| {modo} | " + " | ".join(f"{PRESUPUESTO - gg - gen - x:+.2f}" for gg, x in zip(gs, v)) + " |")
    return proy


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("res")
    ap.add_argument("--g", help="ms del pase G (p99 1v1[,4p]) para el margen")
    ap.add_argument("--variante", default=None)
    a = ap.parse_args()
    g = [float(x) for x in a.g.split(",")] if a.g else None
    pat = f"gl.*.{a.variante}.tsv" if a.variante else "gl.*.tsv"
    for tsv in sorted(glob.glob(os.path.join(a.res, pat))):
        base = tsv[:-4]
        m = re.match(r"gl\.(\d+)([A-Z])\.(\S+)$", os.path.basename(base))
        if not m:
            continue
        num, tipo, var = m.groups()
        txt = open(base + ".txt", encoding="utf-8", errors="replace").read() if os.path.exists(base + ".txt") else ""
        print(f"\n## Pase {num} {tipo} ({var})\n")
        cab = [ln for ln in txt.splitlines()[:3]]
        for ln in cab:
            print(f"    {ln}")
        filas = leer_tsv(tsv)
        if tipo == "D":
            pase_D(f"D {num} ({var})", filas, g)
        elif tipo == "S":
            for ln in txt.splitlines()[3:]:
                if ln.strip():
                    print(f"- {ln}")
        elif tipo in "EAT":
            for ln in txt.splitlines():
                if ln.startswith(("borde", "A:", "T:", "primera")):
                    print(f"- {ln}")
            claves = [k for k in (filas[0].keys() if filas else []) if not re.match(r"(gen|sub|fin|swap|frame)_", k) and k not in ("pase", "frames")]
            print("\n| " + " | ".join(claves) + " | sub p50 | sub p99 | fin p50 | fin p99 | swap p50 | frame p50 | frame p99 |")
            print("|" + "---|" * (len(claves) + 7))
            for r in filas:
                print("| " + " | ".join(r[k] for k in claves) + " | " + " | ".join(f2(r[k]) for k in ("sub_p50", "sub_p99", "fin_p50", "fin_p99",
                      "swap_p50", "frame_p50", "frame_p99")) + " |")
        fin = [ln for ln in txt.splitlines() if ln.startswith("pase ")]
        if fin:
            print(f"\n_{fin[-1]}_")


if __name__ == "__main__":
    main()
