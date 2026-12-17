#!/usr/bin/env python3
# RKO (02/12/26 21:58) — T9.10c (B): el ARNÉS DE SSIM de T9.10c (build/t910c/REGLAS.md punto 3; ADR 008, verificación: «render GLES2 de Mesa sin ventana
# frente a aurora | SSIM personajes ≥ 0,98, escenario ≥ 0,96»). Compara las imágenes de gxgl (port/tests/gxgl_render: <base>_fNNNN.png y, con
# --ids, <base>_fNNNN_ids.png) con las de aurora (dffview --oculta --entero --lote --capturas: <base>_fNNN.png), las dos 640×480 RGB del EFB
# desde 0,0, con la métrica FIJADA de tools/verify/ssim.py (T7.18: SSIM de Wang sobre la luma BT.601, gaussiana 11×11 σ 1,5, solo ventanas
# enteras; peor tesela 16×16), pero por ZONAS DE DIBUJO en vez de rectángulos:
#   - La imagen de IDS de gxgl (mismo Z, cull, scissor y descarte del alpha compare que el render, sin mezcla; RGB = n.º de dibujo + 1, R el
#     byte alto; 0 = nada) dice qué dibujo deja cada píxel; la CLASE de cada dibujo sale de los registros crudos (port/tests/gxgl_red --clases:
#     C lee un destino de copia del EFB · H ortográfico · P perspectiva con PNMTXIDX = modelos con piel · E el resto).
#   - PERSONAJES = píxeles de clase P. ESCENARIO = todo lo demás que cuenta (E, H y el fondo sin dibujo), con el HUD también por separado.
#   - EXCLUIDO = píxeles de clase C (dependen de una copia del EFB: T9.11) DILATADOS 5 px (el radio de la ventana: un píxel cuya ventana toca uno
#     de copia ya no mide solo lo nuestro). Se cuentan (%) y se dicen.
#   - Cada zona: SSIM medio de sus píxeles (ventanas enteras, fuera de lo excluido) y peor tesela 16×16 (media de la zona en cada tesela con
#     ≥ 50 % de píxeles de la zona). Personajes solo se juzga con ≥ MIN_PERS píxeles en el frame.
#   - Veredicto por frame: personajes ≥ 0,98 (si se juzga) y escenario ≥ 0,96.
# Uso:
#   gxgl_ssim.py ESCENA AUR_DIR GL_DIR [--clases F] [--ids DIR] [--mapas DIR] [--peores K]   → TSV por frame (stdout) y resumen (stderr)
#     ESCENA  nombre de la fila; los frames son los PNG de AUR_DIR (…_fN.png) que tienen pareja en GL_DIR (…_fN.png, N con o sin ceros)
#     --mapas DIR  imagen de diagnóstico 1280×960 de los K peores (por la cifra que no llega o, si todo llega, la de escenario): aurora | gxgl
#                  arriba; abajo, el mapa de SSIM local en falso color (blanco 1, rojo < 0,5) con las clases encima (azul personajes, gris
#                  excluido, verde HUD) y la diferencia RGB ×4
# Sin --ids/--clases solo da la cifra entera (para aurora frente a aurora, el suelo de ruido). numpy + scipy + Pillow; con tools/aislar.sh -m 4G.
# RKO (03/12/26 01:33) — T9.11 (B): H2, la imagen CON las copias del EFB (build/t911/REGLAS.md, punto 5):
#   --con-copias       no se excluye nada: los píxeles de clase C (leen una copia: sombras del suelo, copia de pantalla) cuentan en ESCENARIO
#                      (y en el total) y además se dan aparte (columnas nuevas al final: copia = SSIM medio de los píxeles C, px_copia);
#                      sin la opción, lo de 10c (C dilatado y excluido)
#   --sufijo-aur S     las referencias de aurora son <base>_fNNN<S>.png (p. ej. _nativa: dffview --solo-nativa a 960×544, 720×408…); las
#                      dos imágenes tienen que tener el mismo tamaño (cualquiera: la métrica no depende de 640×480)
import os
import re
import sys

import numpy as np
from PIL import Image
from scipy.ndimage import binary_dilation, label

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import ssim as S  # noqa: E402

UMBRAL_PERS, UMBRAL_ESC = 0.98, 0.96
MOTAS_TOPE = 0.2      # % de píxeles de personaje: tope del diagnóstico «sin motas» (decisión del usuario, 02/12/26)
MOTA = 3              # px: tamaño máximo de una «mota» (diagnóstico personajes sin motas)
MIN_PERS = 2000          # píxeles de personaje para juzgarlo en un frame (≈ 45×45)
DILATA = S.RADIO         # 5: radio de la ventana 11×11
CLASES = "CHPE"


def frames_de(d, sufijo=""):
    out = {}
    if not d or not os.path.isdir(d):
        return out
    pat = re.compile(r"^(.*)_f(\d+)" + re.escape(sufijo) + r"\.png$")
    for n in os.listdir(d):
        m = pat.match(n)
        if m and (sufijo or not n.endswith("_ids.png")):
            out[int(m.group(2))] = os.path.join(d, n)
    return out


def leer_clases(ruta):
    """TSV de gxgl_red --clases → {frame: array de clase (0-3 = C H P E) por n.º de dibujo; 255 = sin fila}"""
    por = {}
    with open(ruta) as f:
        for ln in f:
            if ln.startswith("#"):
                continue
            fr, dib, _, cl = ln.rstrip("\n").split("\t")[:4]
            por.setdefault(int(fr), []).append((int(dib), CLASES.index(cl)))
    out = {}
    for fr, l in por.items():
        a = np.full(max(d for d, _ in l) + 2, 255, dtype=np.uint8)
        for d, c in l:
            a[d] = c
        out[fr] = a
    return out


def zona(m, uso, z, t=S.TESELA):
    """SSIM medio y peor tesela (≥ 50 % de la tesela en la zona) de la zona z (bool) dentro de uso"""
    zz = z & uso
    if not zz.any():
        return float("nan"), float("nan"), 0
    h, w = (m.shape[0] // t) * t, (m.shape[1] // t) * t
    bl = lambda x: x[:h, :w].reshape(h // t, t, w // t, t)
    cnt = bl(zz).sum(axis=(1, 3))
    suma = bl(np.where(zz, m, 0.0)).sum(axis=(1, 3))
    ok = cnt >= (t * t) // 2
    peor = float((suma[ok] / cnt[ok]).min()) if ok.any() else float("nan")
    return float(m[zz].mean()), peor, int(zz.sum())


def juzgar(a, b, cl_px=None, con_copias=False):
    """a = gxgl, b = aurora (H, W, 3); cl_px = clase por píxel (0-3, 4 = fondo) o None → dict"""
    m = S.mapa_ssim(a, b)
    uso = np.ones(m.shape, dtype=bool)
    r = S.RADIO
    uso[:r, :] = uso[-r:, :] = uso[:, :r] = uso[:, -r:] = False
    d = np.abs(a.astype(np.int16) - b.astype(np.int16)).mean(axis=2)
    out = {"_m": m, "_d": d}
    tot = zona(m, uso, np.ones(m.shape, dtype=bool))
    out["total"], out["peor_total"] = tot[0], tot[1]
    if cl_px is None:
        return out
    if con_copias:  # RKO (03/12/26 01:33) — T9.11 (B): nada fuera; C es escenario y se da aparte
        ex = np.zeros(m.shape, dtype=bool)
    else:
        ex = binary_dilation(cl_px == 0, structure=np.ones((2 * DILATA + 1, 2 * DILATA + 1), dtype=bool))
    u = uso & ~ex
    out["copia"], _, out["n_copia"] = zona(m, u, cl_px == 0)
    pers = cl_px == 2
    hud = cl_px == 1
    esc = ~pers
    out["_ex"], out["_pers"], out["_hud"] = ex, pers, hud
    out["excl"] = float(ex.mean() * 100)
    out["pers"], out["peor_pers"], out["n_pers"] = zona(m, u, pers)
    out["esc"], out["peor_esc"], out["n_esc"] = zona(m, u, esc)
    out["hud"], _, out["n_hud"] = zona(m, u, hud)
    out["dif"] = float(d[~ex].mean()) if (~ex).any() else float("nan")
    # DIAGNÓSTICO (no es la cifra juzgada): «personajes sin motas» = la misma SSIM tras igualar a aurora las MOTAS (componentes de ≤ MOTA px,
    # 8-conexas, con algún canal a > 32 de diferencia: empates de Z del casco del contorno, escalones de la rampa de toon); y cuántas son
    gd = (np.abs(a.astype(np.int16) - b.astype(np.int16)).max(axis=2) > 32)
    lab, n = label(gd, structure=np.ones((3, 3), dtype=bool))
    tam = np.bincount(lab.ravel())
    motas = (tam[lab] <= MOTA) & gd
    a2 = a.copy()
    a2[motas] = b[motas]
    m2 = S.mapa_ssim(a2, b)
    out["pers_sm"], _, _ = zona(m2, u, pers)
    out["motas_pers"] = float((motas & pers).sum() / max(1, pers.sum()) * 100)
    # RKO (02/12/26 23:16) — T9.10c (B): decisión del usuario (orq 23:14): la cifra juzgada es la de la ADR (personajes ≥ 0,98 SIN filtro);
    # «sin motas» es solo diagnóstico y con TOPE: si las motas pasan del 0,2 % de los píxeles de personaje, el frame se avisa (motas_tope = 0)
    out["motas_tope"] = int(out["motas_pers"] <= MOTAS_TOPE)
    out["juzga_pers"] = out["n_pers"] >= MIN_PERS
    ok_p = (not out["juzga_pers"]) or out["pers"] >= UMBRAL_PERS
    ok_e = not (out["esc"] < UMBRAL_ESC)
    out["ok"] = ok_p and ok_e
    return out


def clases_px(ids_png, tabla):
    v = np.asarray(Image.open(ids_png).convert("RGB"), dtype=np.uint32)
    idn = (v[..., 0] << 16) | (v[..., 1] << 8) | v[..., 2]
    cl = np.full(idn.shape, 4, dtype=np.uint8)        # 4 = fondo (nada dibujado) → escenario
    dib = idn.astype(np.int64) - 1
    hay = dib >= 0
    if tabla is None:
        return cl, int(hay.sum()), 0
    fuera = hay & (dib >= len(tabla))
    dentro = hay & ~fuera
    c = tabla[np.clip(dib, 0, len(tabla) - 1)]
    cl[dentro] = c[dentro]
    sin = dentro & (cl == 255)
    cl[sin | fuera] = 3                               # dibujo sin fila (no debería pasar): escenario, y se cuenta
    return cl, int(hay.sum()), int((sin | fuera).sum())


def mapa(a, b, j, ruta):
    m, d = j["_m"], j["_d"]
    h, w = m.shape
    c = np.clip(m, 0, 1)
    rojo = np.stack([np.ones_like(c), c, c], axis=-1)
    rojo[m < 0.5] = (1.0, 0.0, 0.0)
    if "_pers" in j:
        rojo[j["_pers"]] = rojo[j["_pers"]] * (0.75, 0.75, 1.0)
        rojo[j["_hud"]] = rojo[j["_hud"]] * (0.8, 1.0, 0.8)
        rojo[j["_ex"]] = (0.5, 0.5, 0.5)
    lienzo = np.zeros((2 * h, 2 * w, 3), dtype=np.uint8)
    lienzo[:h, :w], lienzo[:h, w:] = b, a
    lienzo[h:, :w] = (rojo * 255).astype(np.uint8)
    lienzo[h:, w:] = np.clip(d * 4, 0, 255).astype(np.uint8)[..., None]
    Image.fromarray(lienzo).save(ruta)


def main(argv):
    if len(argv) < 4:
        print(__doc__ or "uso: gxgl_ssim.py ESCENA AUR_DIR GL_DIR [--clases F] [--ids DIR] [--mapas DIR] [--peores K]", file=sys.stderr)
        return 2
    esc, aur, gl = argv[1:4]
    op = {"--clases": None, "--ids": None, "--mapas": None, "--peores": "3", "--sufijo-aur": ""}
    con_copias = False
    i = 4
    while i < len(argv):
        if argv[i] == "--con-copias":  # RKO (03/12/26 01:33) — T9.11 (B)
            con_copias = True
            i += 1
            continue
        op[argv[i]] = argv[i + 1]
        i += 2
    fa, fg, fi = frames_de(aur, op["--sufijo-aur"]), frames_de(gl), frames_de(op["--ids"], "_ids")
    tabla = leer_clases(op["--clases"]) if op["--clases"] else {}
    filas = []
    print("#escena\tframe\ttotal\tpeor_total\tpers\tpeor_pers\tpx_pers\tesc\tpeor_esc\thud\texcl%\tdif\tjuzga_pers\tok\tids_sin_clase\tpers_sin_motas\tmotas_pers%\tmotas_bajo_tope\tcopia\tpx_copia")
    for fr in sorted(set(fa) & set(fg)):
        a = np.asarray(Image.open(fg[fr]).convert("RGB"), dtype=np.uint8)
        b = np.asarray(Image.open(fa[fr]).convert("RGB"), dtype=np.uint8)
        if a.shape != b.shape:
            print(f"{esc}\t{fr}\tTAMAÑO {a.shape} {b.shape}")
            continue
        cl, sin = None, 0
        if fr in fi:
            cl, _, sin = clases_px(fi[fr], tabla.get(fr))
        j = juzgar(a, b, cl, con_copias)
        filas.append((fr, j, a, b))
        g = lambda k, f="%.4f": (f % j[k]) if k in j and j[k] == j[k] else "-"
        print(f"{esc}\t{fr}\t{g('total')}\t{g('peor_total', '%.3f')}\t{g('pers')}\t{g('peor_pers', '%.3f')}\t{j.get('n_pers', '-')}\t"
              f"{g('esc')}\t{g('peor_esc', '%.3f')}\t{g('hud')}\t{g('excl', '%.2f')}\t{g('dif', '%.2f')}\t{int(j.get('juzga_pers', 0))}\t"
              f"{int(j.get('ok', 0)) if cl is not None else '-'}\t{sin}\t{g('pers_sm')}\t{g('motas_pers', '%.2f')}\t{j.get('motas_tope', '-')}\t"
              f"{g('copia')}\t{j.get('n_copia', '-')}")
        sys.stdout.flush()
    if not filas:
        print(f"{esc}: ningún frame con pareja", file=sys.stderr)
        return 1
    tp = [j["pers"] for _, j, _, _ in filas if j.get("juzga_pers")]
    te = [j["esc"] for _, j, _, _ in filas if "esc" in j and j["esc"] == j["esc"]]
    tt = [j["total"] for _, j, _, _ in filas]
    malos = sum(1 for _, j, _, _ in filas if "ok" in j and not j["ok"])
    print(f"RESUMEN {esc}: frames {len(filas)}; total mín {min(tt):.4f} media {np.mean(tt):.4f}; personajes {len(tp)} juzgados"
          + (f" mín {min(tp):.4f} media {np.mean(tp):.4f}" if tp else "") + (f"; escenario mín {min(te):.4f} media {np.mean(te):.4f}" if te else "")
          + f"; no llegan {malos}", file=sys.stderr)
    if op["--mapas"]:
        os.makedirs(op["--mapas"], exist_ok=True)

        def clave(t):
            j = t[1]
            if "esc" not in j:
                return j["total"]
            return min(j["pers"] - UMBRAL_PERS if j.get("juzga_pers") else 1.0, j["esc"] - UMBRAL_ESC if j["esc"] == j["esc"] else 1.0)
        for fr, j, a, b in sorted(filas, key=clave)[: int(op["--peores"])]:
            mapa(a, b, j, os.path.join(op["--mapas"], f"{esc}_f{fr:04d}_mapa.png"))
    return 0 if malos == 0 else 1


if __name__ == "__main__":
    sys.exit(main(sys.argv))
