#!/usr/bin/env python3
# RKO (05/11/26 22:08) — T7.15 (C): la métrica triple de docs/f7/verificacion.md §2.5 (ADR 006 punto 19) para comparar una imagen del port con
# su referencia de Dolphin (640×480 RGB): SSIM de Wang 2004 sobre la luma BT.601 (gaussiana 11×11, σ = 1,5, K1 = 0,01, K2 = 0,03;
# mapa completo con bordes reflejados), la PEOR TESELA 8×8 (media del mapa en cada tesela de 8×8 píxeles; la mínima), el % de píxeles
# con SSIM local < 0,5 y la DIFERENCIA MEDIA RGB (|a − b| medio de los tres canales, 0-255). Solo mide: la puerta (SSIM ≥ 0,90, peor
# tesela ≥ 0,60, dif. ≤ 12, umbrales a recalibrar) es de T7.18; aquí solo se dice si pasaría.
# Uso:
#   ssim.py A.png B.png [--mapa M.png]                  las cifras de A frente a B (y el mapa de SSIM local en gris, si se pide)
#   ssim.py --ventana A.png B1.png B2.png …              A frente a cada B: la mejor (máximo SSIM) y la tabla
# RKO (06/11/26 07:59) — T7.16 (C): por ZONAS (las cifras de siempre no cambian; las zonas son una vista más del mismo mapa):
#   ssim.py A.png B.png --zonas [--rejilla FILAS/COLUMNAS] [--mapa-zonas M.png]
#     --zonas         además, la tabla por zona: SSIM medio, peor tesela 8×8, % < 0,5 y dif. RGB de cada zona
#     --rejilla       bandas horizontales y columnas, «nombre=y0:y1,…/nombre=x0:x1,…» (en píxeles de 640×480; por defecto la del
#                     combate: hud=0:96, fondo=96:288, suelo=288:480 / izq=0:213, centro=213:427, der=427:640 → 9 zonas «fondo.centro»…)
#     --mapa-zonas M  imagen de diagnóstico 1280×960: A | B arriba; abajo, el mapa de SSIM local en falso color (blanco = igual, rojo =
#                     SSIM < 0,5; desde T7.18, gris = excluido) y la diferencia RGB ×4, con la rejilla y el SSIM de cada zona escritos encima
#   Como biblioteca: zonas(r, a, b, rejilla) → lista de dict(zona, ssim, peor, bajo, dif).
# Como biblioteca: metrica(a, b) con a, b = arrays uint8 (H, W, 3) → dict(ssim, peor, peor_xy, bajo, dif).
# numpy + scipy + Pillow (los del sistema). Lanzar con tools/aislar.sh -m 4G python3 -I.
# RKO (06/11/26 21:12) — T7.18 (B): la métrica FIJADA para la puerta de imagen (las cifras de antes cambian: ver --bordes reflejo):
#   - Bordes: solo VENTANAS ENTERAS. El mapa se calcula igual (gaussiana con bordes reflejados), pero en las cifras solo cuentan los
#     píxeles a ≥ 5 del borde (radio de la ventana 11×11), donde la ventana no toca el reflejo: es la SSIM «valid» de Wang
#     (ssim_index.m, filter2 'valid'; una escrita aparte con fftconvolve 'valid' da lo mismo hasta 1e-13 en 74 pares reales) y, según
#     su código, la de scikit-image con gaussian_weights=True, sigma=1.5, use_sample_covariance=False (no está instalado). Con los bordes reflejados (lo de T7.15-T7.17) el borde se compara consigo mismo y sube la
#     SSIM hasta +0,004 (estado 8 de T7.15: 0,9032 reflejado → 0,9009 ventanas enteras; ffmpeg, 0,8978: ver --ffmpeg).
#   - Sin submuestreo previo (el ssim.m de 2009 reduce ×2 las imágenes de 480 líneas; el ssim_index.m de 2004 y skimage, no).
#   - Peor tesela: media del mapa en teselas de TESELA×TESELA alineadas a la imagen, contando solo las teselas que caen ENTERAS en la
#     parte que cuenta (dentro de las ventanas enteras y fuera de lo excluido). TESELA = 16 desde T7.18 (con 8, un borde de texto o un
#     brillo de 8×8 desfasado la hacía negativa en casi todos los pares reales; calibración en el informe de T7.18 B).
#     RKO (06/11/26 22:20) — T7.18 (R): las teselas del BORDE también cuentan (fuera de lo excluido, con el mapa de bordes reflejados): con
#     solo las de dentro de las ventanas enteras, el anillo de 16 px del borde no lo veía ninguna cifra que caza (la SSIM no cuenta
#     sus 5 px, la dif. RGB lo diluye) y una franja negra de 2-4 líneas abajo (copia, pinza o escala Y mal), de 8 a la derecha o una
#     esquina negra de 24×24 pasaban en 47-49 de los 49 juzgados; ahora se cazan. Los 49 juzgados siguen pasando (mín. 0,545, e-va,
#     borde izquierdo). La SSIM y el % < 0,5 siguen con ventanas enteras.
#   - % < 0,5: sobre los píxeles que cuentan. Dif. RGB: |a − b| medio de los tres canales sobre TODOS los píxeles no excluidos (aquí el
#     borde sí cuenta: no tiene ventana, y así una franja en el borde no se escapa).
#   - Zonas excluidas (azar o fase de un estado, del manifiesto tools/verify/estados.tsv): rectángulos «x0,y0,x1,y1;…» en píxeles
#     (semiabiertos); se quitan de las cuatro cifras.
#   ssim.py A.png B.png [--excluir R] [--tesela N] [--bordes validas|reflejo] [--ffmpeg]
#     --bordes reflejo  con --tesela 8: las cifras de T7.15-T7.17 (todo el mapa, bordes reflejados) para comparar con tablas viejas
#     --ffmpeg          además, la SSIM del filtro ssim de ffmpeg (format=gray) como contraste (ver CONTRASTE_FFMPEG)
#   «pasaría» usa ya los umbrales de la puerta (PUERTA = UMBRAL de puerta.py), sin las zonas ni los umbrales propios de cada estado.
#   Como biblioteca: metrica(a, b, excluir=None, tesela=TESELA, bordes="validas") → además excluido (%), _uso, _ex;
#   mascara_excluir(forma, excluir); teselas(m, uso, t); ffmpeg_ssim(A, B).
import shutil
import subprocess
import sys

import numpy as np
from PIL import Image
from scipy.ndimage import gaussian_filter

K1, K2, L = 0.01, 0.03, 255.0
C1, C2 = (K1 * L) ** 2, (K2 * L) ** 2
SIGMA, TRUNC = 1.5, 3.5          # radio int(3,5·1,5 + 0,5) = 5 → ventana de 11×11
RADIO = int(TRUNC * SIGMA + 0.5)  # 5: el borde sin ventana entera
TESELA = 16
PUERTA = {"ssim": 0.99, "peor": 0.50, "dif": 2.0}   # solo para la línea «pasaría» (= UMBRAL de puerta.py, sin las zonas ni los
                                                    # umbrales propios de cada estado; la puerta de verdad es puerta.py)
# Contraste con ffmpeg (filtro ssim de libavfilter sobre format=gray): su gris es la luma BT.601 de rango completo redondeada a 8 bits
# (99,3 % de los píxeles iguales a round(luma) en el estado 8), pero su SSIM es la de x264: ventanas UNIFORMES de 8×8 con paso 4 (no
# gaussianas 11×11 en cada píxel). En 74 pares reales, esta − ffmpeg: 0 … +0,0023 con SSIM ≥ 0,98 (44 pares); −0,0044 … +0,024 con
# SSIM ≥ 0,90; hasta +0,063 en los muy distintos (0,39). No se usa en la puerta, solo como contraste.
CONTRASTE_FFMPEG = "[0]format=gray[a];[1]format=gray[b];[a][b]ssim" 
REJILLA = "hud=0:96,fondo=96:288,suelo=288:480/izq=0:213,centro=213:427,der=427:640"


def carga(ruta):
    return np.asarray(Image.open(ruta).convert("RGB"), dtype=np.uint8)


def luma(rgb):
    x = rgb.astype(np.float64)
    return 0.299 * x[..., 0] + 0.587 * x[..., 1] + 0.114 * x[..., 2]


def mapa_ssim(a, b):
    g = lambda x: gaussian_filter(x, SIGMA, truncate=TRUNC, mode="reflect")
    x, y = luma(a), luma(b)
    mx, my = g(x), g(y)
    sxx, syy, sxy = g(x * x) - mx * mx, g(y * y) - my * my, g(x * y) - mx * my
    return ((2 * mx * my + C1) * (2 * sxy + C2)) / ((mx * mx + my * my + C1) * (sxx + syy + C2))


def mascara_excluir(forma, excluir):
    """excluir = «x0,y0,x1,y1;…» o lista de (x0, y0, x1, y1) → máscara booleana (True = excluido) de forma (alto, ancho)"""
    ex = np.zeros(forma[:2], dtype=bool)
    if not excluir or excluir == "-":
        return ex
    if isinstance(excluir, str):
        excluir = [tuple(int(v) for v in r.split(",")) for r in excluir.split(";") if r.strip()]
    for x0, y0, x1, y1 in excluir:
        ex[max(y0, 0):y1, max(x0, 0):x1] = True
    return ex


def teselas(m, uso, t):
    """medias de m en teselas t×t alineadas a la imagen, solo las que caen enteras en «uso» → (medias, ys, xs)"""
    h, w = (m.shape[0] // t) * t, (m.shape[1] // t) * t
    bloque = lambda z: z[:h, :w].reshape(h // t, t, w // t, t)
    medias = bloque(m).mean(axis=(1, 3))
    enteras = bloque(uso).all(axis=(1, 3))
    iy, ix = np.nonzero(enteras)
    return medias[iy, ix], iy * t, ix * t


def metrica(a, b, excluir=None, tesela=TESELA, bordes="validas"):
    if a.shape != b.shape:
        raise ValueError(f"tamaños distintos: {a.shape} y {b.shape}")
    m = mapa_ssim(a, b)
    ex = mascara_excluir(a.shape, excluir)
    uso = ~ex
    if bordes == "validas":
        uso[:RADIO, :] = uso[-RADIO:, :] = uso[:, :RADIO] = uso[:, -RADIO:] = False
    elif bordes != "reflejo":
        raise ValueError(f"bordes: «validas» o «reflejo», no «{bordes}»")
    if not uso.any():
        raise ValueError("todo excluido")
    t, ys, xs = teselas(m, ~ex, tesela)   # T7.18 (R): con el borde (reflejado); ver la cabecera
    i = int(np.argmin(t)) if t.size else None
    d = np.abs(a.astype(np.int16) - b.astype(np.int16)).mean(axis=2)
    plano = lambda z: int(z.reshape(-1, 3).std(axis=0).max() < 1.0)
    return {"ssim": float(m[uso].mean()), "peor": float(t[i]) if i is not None else 1.0,
            "peor_xy": (int(xs[i]), int(ys[i])) if i is not None else (0, 0),
            "bajo": float((m[uso] < 0.5).mean() * 100), "dif": float(d[~ex].mean()),
            "plana_a": plano(a), "plana_b": plano(b), "excluido": float(ex.mean() * 100), "_mapa": m, "_uso": uso, "_ex": ex}


def ffmpeg_ssim(ruta_a, ruta_b):
    """SSIM del filtro ssim de ffmpeg sobre format=gray (contraste; None si no hay ffmpeg)"""
    if not shutil.which("ffmpeg"):
        return None
    p = subprocess.run(["ffmpeg", "-hide_banner", "-nostdin", "-i", ruta_a, "-i", ruta_b, "-lavfi", CONTRASTE_FFMPEG, "-f", "null", "-"],
                       capture_output=True, text=True)
    for ln in p.stderr.splitlines():
        if "SSIM Y:" in ln:
            return float(ln.split("SSIM Y:")[1].split()[0])
    return None


def pasa(r):
    return r["ssim"] >= PUERTA["ssim"] and r["peor"] >= PUERTA["peor"] and r["dif"] <= PUERTA["dif"]


def linea(r):
    av = " ¡IMAGEN PLANA!" if r["plana_a"] or r["plana_b"] else ""
    return (f"SSIM {r['ssim']:.4f}  peor tesela {r['peor']:.3f} en {r['peor_xy']}  <0,5: {r['bajo']:.2f} %  "
            f"dif. RGB {r['dif']:.2f}  {'pasaría' if pasa(r) else 'NO pasaría'}{av}")


def rejilla(texto=REJILLA):
    """«f=y0:y1,…/c=x0:x1,…» → [(nombre, y0, y1, x0, x1)] (filas × columnas)"""
    fil, col = texto.split("/")
    parte = lambda t: [(n, *map(int, r.split(":"))) for n, r in (e.split("=") for e in t.split(","))]
    return [(f"{fn}.{cn}", y0, y1, x0, x1) for fn, y0, y1 in parte(fil) for cn, x0, x1 in parte(col)]


def zonas(r, a, b, rej=None, tesela=TESELA):
    m, uso, ex = r["_mapa"], r.get("_uso"), r.get("_ex")
    if uso is None:
        uso = np.ones(m.shape, dtype=bool)
    if ex is None:
        ex = np.zeros(m.shape, dtype=bool)
    out = []
    d = np.abs(a.astype(np.int16) - b.astype(np.int16)).mean(axis=2)
    for n, y0, y1, x0, x1 in rej or rejilla():
        z, u = m[y0:y1, x0:x1], uso[y0:y1, x0:x1]
        t, _, _ = teselas(z, ~ex[y0:y1, x0:x1], tesela)   # T7.18 (R): con el borde, como metrica
        de = d[y0:y1, x0:x1][~ex[y0:y1, x0:x1]]
        out.append({"zona": n, "ssim": float(z[u].mean()) if u.any() else float("nan"), "peor": float(t.min()) if t.size else float("nan"),
                    "bajo": float((z[u] < 0.5).mean() * 100) if u.any() else float("nan"),
                    "dif": float(de.mean()) if de.size else float("nan"), "caja": (x0, y0, x1, y1)})
    return out


def mapa_zonas(r, a, b, zs, ruta):
    from PIL import ImageDraw
    m = np.clip(r["_mapa"], 0, 1)
    # falso color: 1 → blanco; 0,5 → amarillo; ≤ 0 → rojo
    col = np.stack([np.ones_like(m), np.clip(2 * m, 0, 1), np.clip(2 * m - 1, 0, 1)], -1)
    col = (col * 255).astype(np.uint8)
    if r.get("_ex") is not None:   # T7.18: lo excluido (azar/fase del manifiesto), en gris
        col[r["_ex"]] = (128, 128, 128)
    dif = np.clip(np.abs(a.astype(np.int16) - b.astype(np.int16)) * 4, 0, 255).astype(np.uint8)
    h, w = m.shape
    lienzo = Image.new("RGB", (2 * w, 2 * h))
    for im, xy in ((a, (0, 0)), (b, (w, 0)), (col, (0, h)), (dif, (w, h))):
        lienzo.paste(Image.fromarray(im), xy)
    dr = ImageDraw.Draw(lienzo)
    for z in zs:
        x0, y0, x1, y1 = z["caja"]
        for ox, oy, tinta in ((0, h, (0, 0, 160)), (w, h, (255, 255, 0))):
            dr.rectangle((x0 + ox, y0 + oy, x1 - 1 + ox, y1 - 1 + oy), outline=(0, 128, 255))
            dr.text((x0 + ox + 3, y0 + oy + 2), f"{z['zona']} {z['ssim']:.3f}", fill=tinta)
    dr.text((3, 2), "A (port)", fill=(255, 255, 0)); dr.text((w + 3, 2), "B (Dolphin)", fill=(255, 255, 0))
    lienzo.save(ruta)


def main(argv):
    if not argv or argv[0] in ("-h", "--help"):
        sys.exit(__doc__ if __doc__ else open(__file__).read().split("import sys")[0])
    if argv[0] == "--ventana":
        a = carga(argv[1])
        res = [(f, metrica(a, carga(f))) for f in argv[2:]]
        for f, r in res:
            print(f"{f}\t{r['ssim']:.4f}\t{r['peor']:.3f}\t{r['bajo']:.2f}\t{r['dif']:.2f}")
        f, r = max(res, key=lambda x: x[1]["ssim"])
        print(f"mejor: {f}  {linea(r)}")
        return
    a, b = carga(argv[0]), carga(argv[1])
    opc = lambda n, defecto=None: argv[argv.index(n) + 1] if n in argv else defecto
    r = metrica(a, b, excluir=opc("--excluir"), tesela=int(opc("--tesela", TESELA)), bordes=opc("--bordes", "validas"))
    print(linea(r) + (f"  (excluido {r['excluido']:.2f} %)" if r["excluido"] else ""))
    if "--ffmpeg" in argv:
        f = ffmpeg_ssim(argv[0], argv[1])
        print("ffmpeg: no está" if f is None else f"ffmpeg (format=gray, 8×8 paso 4): SSIM {f:.4f}  (esta − ffmpeg = {r['ssim'] - f:+.4f})")
    if "--mapa" in argv:
        m = np.clip(r["_mapa"], 0, 1) * 255
        Image.fromarray(m.astype(np.uint8), "L").save(argv[argv.index("--mapa") + 1])
    if "--zonas" in argv or "--mapa-zonas" in argv:
        rej = rejilla(argv[argv.index("--rejilla") + 1]) if "--rejilla" in argv else rejilla()
        zs = zonas(r, a, b, rej)
        if "--zonas" in argv:
            print("zona\tssim\tpeor\t<0,5 %\tdif")
            for z in zs:
                print(f"{z['zona']}\t{z['ssim']:.4f}\t{z['peor']:.3f}\t{z['bajo']:.2f}\t{z['dif']:.2f}")
        if "--mapa-zonas" in argv:
            mapa_zonas(r, a, b, zs, argv[argv.index("--mapa-zonas") + 1])


if __name__ == "__main__":
    main(sys.argv[1:])
