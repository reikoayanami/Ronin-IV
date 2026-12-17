#!/usr/bin/env python3
# RKO (24/10/26 19:30) — T7.10 (B): compara imágenes de dos fuentes (oráculo de imagen): PSNR y SSIM, globales y por zonas,
# píxeles distintos, mapa de diferencias y un informe por frame. Pensado para dffview (capturas del EFB de aurora) frente al
# FIFO Player de Dolphin (tools/oracle/dolphin_nogui.sh run F.dff), pero vale para dos PNG cualesquiera.
#
# Uso: img_cmp.py A B [--frames L] [--salida DIR] [--zonas CxF] [--recorte x0,y0,x1,y1] [--desp K] [--umbral N]
#                     [--min-ssim S] [--base NOMBRE]
#   A, B   un PNG, o una carpeta:
#            - salida de dolphin_nogui.sh run (frames_map.tsv con la columna frame_dff y frames/NNNNNN.png): el frame F del
#              .dff es la imagen de esa fila (con un .dff de una pasada, imagen = F + 1);
#            - carpeta de capturas de dffview (BASE_fNNN.png; con varias bases, --base elige una).
#   --frames L     frames del .dff que se comparan (0,15,30,45 o 0-59/5); por defecto, todos los que están en las dos
#   --salida DIR   escribe DIR/cmp_<base>_fNNN.png (A | B | diferencias ×4, con la rejilla de zonas) e DIR/informe.tsv
#   --zonas CxF    rejilla de zonas (columnas × filas; 4x4 por defecto): PSNR y SSIM de cada una; se dice la peor
#   --recorte R    compara solo el rectángulo [x0,x1) × [y0,y1) (en píxeles de A, tras igualar tamaños)
#   --desp K       busca el desplazamiento entero (dx, dy) en ±K que da el mejor PSNR (desfases del viewport) y lo dice
#   --alinear DX,DY  compara A(x, y) con B(x + DX, y + DY), sin el borde de max(|DX|, |DY|) píxeles en las dos (para medir lo
#                  que queda tras un desfase conocido: dffview frente a Dolphin, +2,+2 por el origen del viewport de aurora)
#   --umbral N     un píxel es «distinto» si algún canal difiere en más de N (8 por defecto)
#   --min-ssim S   código 1 si algún frame queda por debajo de S en SSIM global (por defecto no falla nunca)
#
# Métricas (en [0,255], tras pasar las dos a RGB de 8 bits):
#   PSNR = 10·log10(255² / ECM) sobre los tres canales (∞ si son idénticas).
#   SSIM de Wang et al. (2004) sobre la luma BT.601 (Y = 0,299 R + 0,587 G + 0,114 B), ventana gaussiana σ = 1,5 (truncada
#   a 11×11), K1 = 0,01, K2 = 0,03; el global es la media del mapa SSIM y el de una zona, la media del mapa en ella.
# Tamaños distintos: dffview captura el EFB (640×480 con la copia de pantalla del juego: BP 0x49/0x4A = 640×480) y Dolphin
#   vuelca el XFB tal cual sale de la copia (FrameDumpsResolutionType=2, «XFB raw»): con escala vertical 1 (BP 0x4E = 0x100,
#   la de GNT4 y SCON4) los dos miden 640×480 y se comparan píxel a píxel. Si una copia escalara en vertical (otro alto de
#   XFB) o la fuente fuera otra, B se reescala al tamaño de A con un filtro bilineal (Pillow) y el informe lo dice: así la
#   misma geometría cae en los mismos píxeles, aunque el reescalado suaviza y baja algo el PSNR.
# Sale con 0 (o 1 con --min-ssim incumplido) y 2 si no hay nada que comparar.
import argparse
import math
import os
import re
import sys

import numpy as np
from PIL import Image, ImageDraw
from scipy.ndimage import gaussian_filter


def lista_frames(spec):
    out = set()
    for item in filter(None, (s.strip() for s in spec.split(","))):
        rng, _, paso = item.partition("/")
        a, _, b = rng.partition("-")
        a = int(a)
        b = int(b) if b else a
        out.update(range(a, b + 1, int(paso) if paso else 1))
    return sorted(out)


def fuente(ruta, base):
    """{frame: ruta del PNG} (o {None: ruta} para un PNG suelto) y una etiqueta."""
    if os.path.isfile(ruta):
        return {None: ruta}, os.path.basename(ruta)
    mapa = os.path.join(ruta, "frames_map.tsv")
    if os.path.isfile(mapa):
        with open(mapa) as f:
            cab = f.readline().rstrip("\n").split("\t")
            if "frame_dff" not in cab:
                sys.exit(f"img_cmp: {mapa} no es de un .dff (sin columna frame_dff)")
            ci, cf = cab.index("imagen"), cab.index("frame_dff")
            frames = {}
            for ln in f:
                c = ln.rstrip("\n").split("\t")
                png = os.path.join(ruta, "frames", "%06d.png" % int(c[ci]))
                if os.path.isfile(png):
                    frames.setdefault(int(c[cf]), png)  # la primera pasada
        return frames, "Dolphin " + os.path.basename(os.path.normpath(ruta))
    caps = {}
    for n in sorted(os.listdir(ruta)):
        m = re.fullmatch(r"(.+)_f(\d+)\.png", n)
        if m and (base is None or m.group(1) == base):
            caps.setdefault(m.group(1), {})[int(m.group(2))] = os.path.join(ruta, n)
    if not caps:
        sys.exit(f"img_cmp: {ruta} no tiene frames_map.tsv ni capturas BASE_fNNN.png")
    if len(caps) > 1:
        sys.exit(f"img_cmp: {ruta} tiene varias bases ({', '.join(caps)}): elige una con --base")
    b = next(iter(caps))
    return caps[b], "dffview " + b


def cargar(p):
    return np.asarray(Image.open(p).convert("RGB"), dtype=np.float64)


def psnr(a, b):
    ecm = np.mean((a - b) ** 2)
    return math.inf if ecm == 0 else 10 * math.log10(255.0 ** 2 / ecm)


def luma(x):
    return 0.299 * x[..., 0] + 0.587 * x[..., 1] + 0.114 * x[..., 2]


def mapa_ssim(a, b):
    ya, yb = luma(a), luma(b)
    c1, c2 = (0.01 * 255) ** 2, (0.03 * 255) ** 2
    g = lambda x: gaussian_filter(x, 1.5, truncate=3.5, mode="reflect")  # 2·⌈3,5·1,5⌉+1 = 11 de lado
    ma, mb = g(ya), g(yb)
    va, vb, cab = g(ya * ya) - ma * ma, g(yb * yb) - mb * mb, g(ya * yb) - ma * mb
    return ((2 * ma * mb + c1) * (2 * cab + c2)) / ((ma * ma + mb * mb + c1) * (va + vb + c2))


def mejor_desp(a, b, k):
    """(dx, dy, psnr) del desplazamiento de B que más se parece a A, sobre la parte común (sin los bordes de ±k)."""
    h, w = a.shape[:2]
    ra = a[k:h - k, k:w - k]
    mejor = (0, 0, -1.0)
    for dy in range(-k, k + 1):
        for dx in range(-k, k + 1):
            rb = b[k + dy:h - k + dy, k + dx:w - k + dx]
            p = psnr(ra, rb)
            p = 999.0 if math.isinf(p) else p
            if p > mejor[2]:
                mejor = (dx, dy, p)
    return mejor


def uniforme(x):
    """el color si toda la imagen es de un solo color (p. ej. negra), si no None"""
    return tuple(int(v) for v in x[0, 0]) if (x == x[0, 0]).all() else None


def comparar(pa, pb, args, salida, etq):
    a, b = cargar(pa), cargar(pb)
    nota = ""
    # RKO (24/10/26 19:45) — T7.10 (B): dos imágenes negras dan PSNR ∞ y SSIM 1: se avisa (la primera imagen del port, T7.10)
    for nombre, x in (("A", a), ("B", b)):
        u = uniforme(x)
        if u is not None:
            nota = (nota + "; " if nota else "") + f"!! {nombre} es de un solo color {u}"
    if a.shape != b.shape:
        nota = f"B reescalado de {b.shape[1]}×{b.shape[0]} a {a.shape[1]}×{a.shape[0]} (bilineal)"
        b = np.asarray(Image.fromarray(b.astype(np.uint8)).resize((a.shape[1], a.shape[0]), Image.BILINEAR),
                       dtype=np.float64)
    if args.alinear:
        dx, dy = args.alinear
        k = max(abs(dx), abs(dy))
        h0, w0 = a.shape[:2]
        a, b = a[k:h0 - k, k:w0 - k], b[k + dy:h0 - k + dy, k + dx:w0 - k + dx]
        nota = (nota + "; " if nota else "") + f"B alineada ({dx:+d},{dy:+d}), sin {k} px de borde"
    if args.recorte:
        x0, y0, x1, y1 = args.recorte
        a, b = a[y0:y1, x0:x1], b[y0:y1, x0:x1]
    d = np.abs(a - b).max(axis=2)
    sm = mapa_ssim(a, b)
    h, w = d.shape
    cols, filas = args.zonas
    zonas = []
    for j in range(filas):
        for i in range(cols):
            ys, ye, xs, xe = h * j // filas, h * (j + 1) // filas, w * i // cols, w * (i + 1) // cols
            zonas.append((i, j, psnr(a[ys:ye, xs:xe], b[ys:ye, xs:xe]), float(sm[ys:ye, xs:xe].mean()),
                          float((d[ys:ye, xs:xe] > args.umbral).mean())))
    distintos = d > args.umbral
    ys, xs = np.nonzero(distintos)
    # RKO (24/10/26 20:39) — T7.10 (R): rect con int de Python: con los np.int64 de NumPy 2, informe.tsv decía
    # «(np.int64(0), np.int64(1), …)» en vez de «(0, 1, …)»
    r = {
        "psnr": psnr(a, b), "ssim": float(sm.mean()), "distintos": float(distintos.mean()), "max": int(d.max()),
        "media": float(np.abs(a - b).mean()),
        "rect": tuple(int(v) for v in (xs.min(), ys.min(), xs.max(), ys.max())) if len(xs) else None,
        "peor": min(zonas, key=lambda z: z[3]), "zonas": zonas, "nota": nota, "tam": (w, h),
    }
    if args.desp:
        r["desp"] = mejor_desp(a, b, args.desp)
    if salida:
        # A | B | diferencias (máximo de los canales ×4, en gris invertido sobre blanco, y en rojo lo que pasa del umbral)
        dif = np.clip(255 - d * 4, 0, 255).astype(np.uint8)
        dif_rgb = np.stack([dif, dif, dif], axis=2)
        dif_rgb[distintos] = [255, 0, 0]
        lienzo = Image.new("RGB", (w * 3, h), "white")
        lienzo.paste(Image.fromarray(a.astype(np.uint8)), (0, 0))
        lienzo.paste(Image.fromarray(b.astype(np.uint8)), (w, 0))
        lienzo.paste(Image.fromarray(dif_rgb), (2 * w, 0))
        dib = ImageDraw.Draw(lienzo)
        for i in range(1, cols):
            dib.line([(2 * w + w * i // cols, 0), (2 * w + w * i // cols, h)], fill=(0, 120, 255))
        for j in range(1, filas):
            dib.line([(2 * w, h * j // filas), (3 * w, h * j // filas)], fill=(0, 120, 255))
        for (i, j, zp, zs, _) in zonas:
            dib.text((2 * w + w * i // cols + 3, h * j // filas + 2), f"{zs:.3f}", fill=(0, 90, 200))
        lienzo.save(os.path.join(salida, f"cmp_{etq}.png"), compress_level=3)
    return r


def fmt_psnr(p):
    return "∞" if math.isinf(p) else f"{p:.2f}"


def main():
    ap = argparse.ArgumentParser(description="PSNR/SSIM entre dos fuentes de imágenes (ver la cabecera)")
    ap.add_argument("a")
    ap.add_argument("b")
    ap.add_argument("--frames")
    ap.add_argument("--salida")
    ap.add_argument("--zonas", default="4x4")
    ap.add_argument("--recorte")
    ap.add_argument("--desp", type=int, default=0)
    ap.add_argument("--alinear")
    ap.add_argument("--umbral", type=int, default=8)
    ap.add_argument("--min-ssim", type=float)
    ap.add_argument("--base")
    args = ap.parse_args()
    args.zonas = tuple(int(x) for x in args.zonas.lower().split("x"))
    if args.recorte:
        args.recorte = tuple(int(x) for x in args.recorte.split(","))
    if args.alinear:
        args.alinear = tuple(int(x) for x in args.alinear.split(","))
    fa, ea = fuente(args.a, args.base)
    fb, eb = fuente(args.b, args.base)
    if None in fa or None in fb:  # PNG sueltos: un único par
        pares = [(None, next(iter(fa.values())), next(iter(fb.values())))]
    else:
        quiero = lista_frames(args.frames) if args.frames else sorted(set(fa) & set(fb))
        falta = [f for f in quiero if f not in fa or f not in fb]
        if falta:
            print(f"img_cmp: sin imagen en las dos fuentes para los frames {falta}", file=sys.stderr)
        pares = [(f, fa[f], fb[f]) for f in quiero if f in fa and f in fb]
    if not pares:
        print("img_cmp: nada que comparar", file=sys.stderr)
        return 2
    if args.salida:
        os.makedirs(args.salida, exist_ok=True)
    # nombre de los cmp_*.png: la base de las capturas de dffview si una fuente lo es; si no, la carpeta de B
    base = eb[8:] if eb.startswith("dffview ") else ea[8:] if ea.startswith("dffview ") else os.path.basename(
        os.path.normpath(args.b))
    base = re.sub(r"[^\w.-]+", "_", base)
    print(f"A = {ea} · B = {eb} · umbral {args.umbral} · zonas {args.zonas[0]}×{args.zonas[1]}"
          + (f" · recorte {args.recorte}" if args.recorte else ""))
    print("frame  PSNR(dB)   SSIM   distintos  máx  media  peor zona (col,fila: SSIM / PSNR)" + ("  desp (dx,dy: PSNR)" if args.desp else ""))
    filas, peor_ssim = [], 1.0
    for f, pa, pb in pares:
        etq = f"{base}_f{f:03d}" if f is not None else base
        r = comparar(pa, pb, args, args.salida, etq)
        z = r["peor"]
        linea = (f"{'-' if f is None else f:>5}  {fmt_psnr(r['psnr']):>8}  {r['ssim']:.4f}  {100 * r['distintos']:7.2f} %  "
                 f"{r['max']:3d}  {r['media']:5.2f}  ({z[0]},{z[1]}): {z[3]:.4f} / {fmt_psnr(z[2])}")
        if args.desp:
            dx, dy, p = r["desp"]
            linea += f"  ({dx:+d},{dy:+d}): {p:.2f}"
        if r["nota"]:
            linea += f"  [{r['nota']}]"
        print(linea)
        peor_ssim = min(peor_ssim, r["ssim"])
        filas.append((f, pa, pb, r))
    if args.salida:
        with open(os.path.join(args.salida, "informe.tsv"), "w") as o:
            o.write("frame\tpsnr\tssim\tdistintos\tmax\tmedia\trect\tpeor_zona\tpeor_ssim\tpeor_psnr\tdesp\tnota\ta\tb\n")
            for f, pa, pb, r in filas:
                z = r["peor"]
                o.write(f"{'' if f is None else f}\t{fmt_psnr(r['psnr'])}\t{r['ssim']:.5f}\t{r['distintos']:.5f}\t{r['max']}\t"
                        f"{r['media']:.3f}\t{r['rect'] or ''}\t{z[0]},{z[1]}\t{z[3]:.5f}\t{fmt_psnr(z[2])}\t"
                        f"{r.get('desp', '')}\t{r['nota']}\t{pa}\t{pb}\n")
            o.write("\n# zonas (col, fila, PSNR, SSIM, distintos) por frame\n")
            for f, _, _, r in filas:
                o.write(f"# {f}: " + " ".join(f"({i},{j}) {fmt_psnr(p)}/{s:.3f}/{100 * q:.1f}%" for i, j, p, s, q in r["zonas"]) + "\n")
        print(f"→ {args.salida}/informe.tsv y cmp_*.png")
    return 1 if args.min_ssim is not None and peor_ssim < args.min_ssim else 0


if __name__ == "__main__":
    sys.exit(main())
