#!/usr/bin/env python3
# RKO (25/11/26 20:19) — T9.1 (B): resumen en el PC de lo que el banco (scon4-banco) deja en ux0:data/scon4/res/ tras una sesión con la Vita: una tabla
# Markdown por tipo de pase para el informe. Lee los .resumen.txt (tiempos por escena, tic de MusyX, MHz, lockstep, memoria), los .zonas.tsv del
# pase P/PS (calcula aquí p50/p95/p99 por zona y escena: frame, escena y µs por zona, con la cabecera «# …» del propio fichero) y, con --ref,
# vuelve a comparar los .frames de los pases L/LS con las referencias del PC (columnas 1-6 y 7, como el banco). No toca nada: solo lee.
# Uso: tools/vita/resumir.py RES [--ref DIR_REF] [--escena 6]   (RES = la carpeta res/ traída de la Vita; DIR_REF = la ref/ del kit)
import argparse
import glob
import os
import re
import statistics


def pct(v, p):
    v = sorted(v)
    return v[min(len(v) - 1, int(p * (len(v) - 1) + 0.5))] if v else 0


def filas_resumen(txt):
    """las filas «escena n media p50 p95 p99 máx lentos (%)» de la primera tabla (tiempo por frame) y la del tic de MusyX"""
    tablas, actual = [], None
    for ln in txt.splitlines():
        if ln.startswith("escena"):
            actual = {}
            tablas.append(actual)
            continue
        m = re.match(r"^(\S+)\s+(\d+)\s+([\d.]+)\s+([\d.]+)\s+([\d.]+)\s+([\d.]+)\s+([\d.]+)", ln)
        if actual is not None and m:
            actual[m.group(1)] = [float(x) for x in m.groups()[1:]]
        elif actual is not None and ln.strip() and not m:
            actual = None
    return tablas


def zonas(ruta, escena):
    cab, filas = None, []
    for ln in open(ruta, encoding="utf-8", errors="replace"):
        if ln.startswith("#"):
            c = ln.lstrip("# ").rstrip("\n").split("\t")
            if len(c) > 3:
                cab = c
            continue
        p = ln.rstrip("\n").split("\t")
        if len(p) >= 3 and not p[0].isdigit():  # T9.1 (A): la cabecera «frame escena us logica …» sin «#»
            cab = p
        elif len(p) >= 3:
            filas.append(p)
    if not filas:
        return None
    n = len(filas[0])
    cab = cab if cab and len(cab) == n else ["frame", "escena"] + [f"z{i}" for i in range(2, n)]
    sel = [f for f in filas if escena is None or f[1] == str(escena)]
    out = []
    for i in range(2, n):
        try:
            v = [float(f[i]) for f in sel]
        except ValueError:
            continue
        if v:  # µs → ms; las cuentas (llamadas_gx, ticks y eventos de la PMU) por frame, tal cual
            k = 1000 if cab[i] in ("us", "logica", "dibujo", "solo_gx", "musyx", "resto", "suma") else 1
            out.append((cab[i] if k == 1000 else cab[i] + "(n)", statistics.fmean(v) / k, pct(v, .5) / k, pct(v, .95) / k, pct(v, .99) / k))
    return len(sel), out


def comparar(mio, ref):
    def datos(r):
        return [l.split() for l in open(r, encoding="utf-8", errors="replace") if not l.startswith("#") and l.endswith("\n")]
    a, b = datos(mio), datos(ref)
    d16 = d7 = 0
    p16 = p7 = None
    for x, y in zip(a, b):
        if len(x) < 7 or len(y) < 7 or x[:6] != y[:6]:
            d16 += 1
            p16 = p16 or x[0]
        if len(x) >= 7 and len(y) >= 7 and x[6] != y[6] and "-" not in (x[6], y[6]):
            d7 += 1
            p7 = p7 or x[0]
    return f"{min(len(a), len(b))} filas de {len(b)}; columnas 1-6: {d16} distintas{f' (primera en el frame {p16})' if p16 else ''}; columna 7: {d7}{f' (primera {p7})' if p7 else ''}"


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("res")
    ap.add_argument("--ref")
    ap.add_argument("--escena", type=int, default=6, help="escena de las zonas (6 = combate; -1 = todas)")
    a = ap.parse_args()
    esc = None if a.escena < 0 else a.escena
    print("| pase | variante | frames | s total | escena | media | p50 | p95 | p99 | máx | > 16,68 ms | MusyX p50 (ms/frame) |")
    print("|---|---|---|---|---|---|---|---|---|---|---|---|")
    otros = []
    for r in sorted(glob.glob(os.path.join(a.res, "*.resumen.txt"))):
        base = os.path.basename(r)[: -len(".resumen.txt")]
        txt = open(r, encoding="utf-8", errors="replace").read()
        partes = base.split(".")
        nombre, var = ".".join(partes[:-1]), partes[-1]
        tt = re.search(r"tiempo total ([\d.]+) s", txt)
        tablas = filas_resumen(txt)
        for ln in txt.splitlines():
            if re.search(r"MHz|lockstep|memoria|autoprueba|PMU|libperf|→|zona", ln) and not ln.startswith("#"):
                otros.append(f"- `{base}`: {ln.strip()[:300]}")
        if tablas:
            t, tic = tablas[0], tablas[1] if len(tablas) > 1 else {}
            for e in [str(esc) if esc is not None else None, "todas"]:
                if e and e in t:
                    f = t[e]
                    print(f"| {nombre} | {var} | {int(f[0])} | {tt.group(1) if tt else '?'} | {e} | {f[1]:.2f} | {f[2]:.2f} | {f[3]:.2f} | {f[4]:.2f} | {f[5]:.2f} | "
                          f"{'' if len(f) < 7 else ''}{txt_lentos(txt, e)} | {tic[e][2]:.2f} |" if e in tic else
                          f"| {nombre} | {var} | {int(f[0])} | {tt.group(1) if tt else '?'} | {e} | {f[1]:.2f} | {f[2]:.2f} | {f[3]:.2f} | {f[4]:.2f} | {f[5]:.2f} | {txt_lentos(txt, e)} | — |")
        z = os.path.join(a.res, base + ".zonas.tsv")
        if os.path.exists(z):
            r2 = zonas(z, esc)
            if r2:
                n, zz = r2
                otros.append(f"- `{base}` zonas (escena {esc if esc is not None else 'todas'}, {n} frames; ms —(n) = cuenta por frame— media/p50/p95/p99): " +
                             "; ".join(f"{nom} {m:.4g}/{p50:.4g}/{p95:.4g}/{p99:.4g}" for nom, m, p50, p95, p99 in zz))
        mz = os.path.join(a.res, base + ".mhz.txt")  # T9.1 (A): el detalle del pase MHZ
        if os.path.exists(mz):
            otros += [f"- `{base}` MHz: {l.strip()[:300]}" for l in open(mz, encoding="utf-8", errors="replace") if l.strip() and not l.startswith("#")]
        fr = os.path.join(a.res, base + ".frames")
        if a.ref and os.path.exists(fr):
            pase = partes[-2] if len(partes) >= 3 else ""
            cand = [os.path.join(a.ref, f"{partes[0]}.{pase}.frames"), os.path.join(a.ref, f"{partes[0]}.frames")]
            ref = next((c for c in cand if os.path.exists(c) and (pase != "L" or c.endswith(f"{partes[0]}.frames"))), None)
            if ref:
                otros.append(f"- `{base}` lockstep en el PC frente a {os.path.basename(ref)}: {comparar(fr, ref)}")
    print()
    print("\n".join(otros))


def txt_lentos(txt, e):
    for ln in txt.splitlines():
        if ln.startswith(e + " ") or ln.startswith(e + "\t"):
            m = re.search(r"(\d+) \(\s*([\d.]+) %\)", ln)
            if m:
                return f"{m.group(1)} ({m.group(2)} %)"
    return "?"


if __name__ == "__main__":
    main()
