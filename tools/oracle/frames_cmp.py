#!/usr/bin/env python3
# RKO (22/10/26 16:08) — T7.1: compara dos ejecuciones de tools/oracle/dolphin_nogui.sh imagen a imagen (por n.º de
# imagen volcada), con el sha256 de los píxeles RGB de frames.tsv. De las que difieren da cuántos píxeles cambian, la
# diferencia máxima y media y el rectángulo afectado; con --ventana K busca la misma imagen a ±K posiciones (desfase).
# Uso: frames_cmp.py A B [--ventana K] [--max N] [--comunes]   (A y B: carpetas de salida de dolphin_nogui.sh run)
# Sale con 0 si todas las imágenes comunes son idénticas y ninguna falta en un lado (con --comunes, solo lo primero).
import argparse
import os
import sys

import numpy as np
from PIL import Image


def load(run):
    rows = {}
    with open(os.path.join(run, "frames.tsv")) as f:
        next(f)
        for ln in f:
            n, h, _, _ = ln.rstrip("\n").split("\t")
            rows[int(n)] = h
    return rows


def pixels(run, n):
    return np.asarray(Image.open(os.path.join(run, "frames", "%06d.png" % n)).convert("RGB"), dtype=np.int16)


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("a")
    ap.add_argument("b")
    ap.add_argument("--ventana", type=int, default=0, help="busca cada imagen distinta a ±K posiciones en B")
    ap.add_argument("--max", type=int, default=20, help="imágenes distintas que se detallan")
    ap.add_argument("--comunes", action="store_true", help="no falla por imágenes que solo están en un lado")
    args = ap.parse_args()
    a, b = load(args.a), load(args.b)
    common = sorted(set(a) & set(b))
    only_a, only_b = sorted(set(a) - set(b)), sorted(set(b) - set(a))
    diff = [n for n in common if a[n] != b[n]]
    print(f"{len(common)} imágenes comunes: {len(common) - len(diff)} idénticas, {len(diff)} distintas"
          f"; solo en A {len(only_a)}, solo en B {len(only_b)}")
    if only_a:
        print(f"  solo en A: {only_a[:10]}{' …' if len(only_a) > 10 else ''}")
    if only_b:
        print(f"  solo en B: {only_b[:10]}{' …' if len(only_b) > 10 else ''}")
    if diff:
        print(f"  primera distinta: {diff[0]}")
    for n in diff[: args.max]:
        pa, pb = pixels(args.a, n), pixels(args.b, n)
        if pa.shape != pb.shape:
            print(f"  {n:6d}: tamaños distintos {pa.shape[1]}×{pa.shape[0]} / {pb.shape[1]}×{pb.shape[0]}")
            continue
        d = np.abs(pa - pb).max(axis=2)
        ys, xs = np.nonzero(d)
        extra = ""
        if args.ventana:
            hits = [k for k in range(-args.ventana, args.ventana + 1) if k and b.get(n + k) == a[n]]
            extra = f" · igual a B{hits[0]:+d}" if hits else f" · ninguna igual a ±{args.ventana}"
        print(f"  {n:6d}: {len(xs)} píxeles ({100 * len(xs) / d.size:.2f} %), máx {d.max()}, media "
              f"{np.abs(pa - pb).mean():.3f}, rect x {xs.min()}-{xs.max()} y {ys.min()}-{ys.max()}{extra}")
    return 0 if not diff and (args.comunes or (not only_a and not only_b)) else 1


if __name__ == "__main__":
    sys.exit(main())
