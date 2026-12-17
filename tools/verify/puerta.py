#!/usr/bin/env python3
# RKO (06/11/26 21:18) — T7.18 (B): la PUERTA DE IMAGEN triple (ADR 006 punto 19; docs/f7/verificacion.md §2.5). Lee el manifiesto de estados
# (tools/verify/estados.tsv, de C) y dos carpetas de imágenes de 640×480, juzga cada estado y escribe un informe legible.
#
# Dos modos:
#   --modo dolphin (por defecto)  la captura del port frente a la referencia de Dolphin manual (OGL, FastTextureSampling=False). Un
#                                  estado PASA si cumple los TRES umbrales a la vez (UMBRAL, abajo), sin contar sus zonas excluidas
#                                  (columna «excluir») y con sus umbrales propios si los tiene (columna «umbral»). Los estados con
#                                  «umbral» = solo_port (azar que cambia toda la imagen: otra cámara, otras partículas) no se juzgan
#                                  aquí (OMITE), salvo que la captura salga plana.
#   --modo golden                  la captura frente a una captura propia del port en la misma máquina (regresiones): md5 igual → IGUAL;
#                                  si no, PARECIDA si cumple GOLDEN (más estricto, sin zonas: el port es determinista) y si no, FALLA.
#                                  Aquí entran todos los estados, también los solo_port.
# Las cifras son las de tools/verify/ssim.py (fijadas en T7.18): SSIM de Wang en luma BT.601 con ventanas enteras, peor tesela 16×16,
# % de píxeles con SSIM local < 0,5 (informativo salvo «bajo=» en el umbral) y dif. media RGB (0-255).
#
# Uso:
#   puerta.py --manifiesto tools/verify/estados.tsv --ref DIR --port DIR [--modo dolphin|golden] [--estados E,…]
#             [--informe F] [--tsv F] [--mapas DIR] [--faltas fallar|omitir] [--estricto]
#   --estricto (golden): solo vale el md5 igual; sin él, una captura distinta que cumple GOLDEN sale PARECIDA (pasa, con aviso).
#   Imágenes: DIR/<estado>.png (y, si no está, DIR/<estado>/dolphin.png en --ref o DIR/<estado>/port.png en --port: el formato de
#   las carpetas est/ de T7.15-T7.17).
#   Manifiesto: TSV; la primera línea que no empieza por «#» es la cabecera; las columnas se leen por NOMBRE: «estado» (obligatoria),
#   «excluir» («-» o «x0,y0,x1,y1;…» en píxeles, semiabiertos) y «umbral» («-», «solo_port» o «ssim=0.98,peor=0.4,bajo=1,dif=3»);
#   las demás se ignoran.
# Salida: 0 todos pasan · 1 alguno falla · 77 no hay ninguna referencia (ctest: SKIP_RETURN_CODE 77) · 2 error de uso.
# Lanzar con tools/aislar.sh -m 4G python3 -I tools/verify/puerta.py …  (≈ 0,3 s por estado).
import argparse
import hashlib
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import ssim  # noqa: E402

# Umbrales calibrados en T7.18 (B) con los 64 pares reales de cierre de T7.17 y defectos simulados sobre ellos (informe de T7.18 B):
#   los buenos «de imagen» dan SSIM ≥ 0,995, peor tesela 16 ≥ 0,70 y dif. ≤ 1,0; los defectos que se cazan dan SSIM ≤ 0,985 (filtrado,
#   desplazamientos, cuña), peor tesela ≤ 0,30 (hueco, efecto que falta, objeto movido) o dif. ≥ 8 (canales cambiados).
UMBRAL = {"ssim": 0.990, "peor": 0.50, "dif": 2.0}
GOLDEN = {"ssim": 0.995, "peor": 0.80, "dif": 1.0}
CLAVES = ("ssim", "peor", "bajo", "dif")


def lee_manifiesto(ruta):
    filas, cab = [], None
    for n, ln in enumerate(open(ruta, encoding="utf-8"), 1):
        ln = ln.rstrip("\n")
        if not ln.strip() or ln.startswith("#"):
            continue
        c = ln.split("\t")
        if cab is None:
            cab = [x.strip() for x in c]
            if "estado" not in cab:
                raise ValueError(f"{ruta}: la cabecera no tiene la columna «estado»")
            continue
        f = dict(zip(cab, (x.strip() for x in c)))
        f["_linea"] = n
        filas.append(f)
    return filas


def lee_umbral(texto, base):
    """«-» | «solo_port» | «k=v,…» → (dict de umbrales, solo_port)"""
    u, solo = dict(base), False
    for t in (texto or "-").replace(" ", "").split(","):
        if t in ("", "-"):
            continue
        if t in ("solo_port", "trato=solo_port"):
            solo = True
            continue
        k, _, v = t.partition("=")
        if k not in CLAVES or not v:
            raise ValueError(f"umbral desconocido «{t}» (vale: solo_port, {', '.join(c + '=N' for c in CLAVES)})")
        u[k] = float(v)
    return u, solo


def busca(d, estado, quien):
    for r in (os.path.join(d, estado + ".png"), os.path.join(d, estado, quien + ".png")):
        if os.path.isfile(r):
            return r
    return None


def md5(ruta):
    return hashlib.md5(open(ruta, "rb").read()).hexdigest()


def juzga(r, u):
    """lista de incumplimientos (texto) de las cifras r frente a los umbrales u"""
    mal = []
    if r["plana_a"]:
        mal.append("captura PLANA (un solo color)")
    if r["ssim"] < u["ssim"]:
        mal.append(f"SSIM {r['ssim']:.4f} < {u['ssim']:.3f}")
    if r["peor"] < u["peor"]:
        x, y = r["peor_xy"]
        mal.append(f"peor tesela {r['peor']:.3f} < {u['peor']:.2f} en x {x}-{x + ssim.TESELA}, y {y}-{y + ssim.TESELA}")
    if "bajo" in u and r["bajo"] > u["bajo"]:
        mal.append(f"<0,5 {r['bajo']:.2f} % > {u['bajo']:.2f} %")
    if r["dif"] > u["dif"]:
        mal.append(f"dif. RGB {r['dif']:.2f} > {u['dif']:.2f}")
    return mal


def zona_de(x, y):
    for n, y0, y1, x0, x1 in ssim.rejilla():
        if y0 <= y < y1 and x0 <= x < x1:
            return n
    return "?"


def main(argv=None):
    ap = argparse.ArgumentParser(description="puerta de imagen (T7.18): port frente a Dolphin o frente a sus golden")
    ap.add_argument("--manifiesto", required=True)
    ap.add_argument("--ref", required=True, help="carpeta de referencias (Dolphin, o las golden del port con --modo golden)")
    ap.add_argument("--port", required=True, help="carpeta de capturas del port")
    ap.add_argument("--modo", choices=("dolphin", "golden"), default="dolphin")
    ap.add_argument("--estados", help="solo estos (coma)")
    ap.add_argument("--informe", help="fichero del informe (si no, stdout)")
    ap.add_argument("--tsv", help="fichero con las cifras por estado")
    ap.add_argument("--mapas", help="carpeta para la hoja de diagnóstico de cada estado que falla")
    ap.add_argument("--faltas", choices=("fallar", "omitir"), default="fallar", help="estado sin referencia (habiendo otras)")
    ap.add_argument("--estricto", action="store_true", help="golden: solo vale el md5 igual (sin tolerancia)")
    a = ap.parse_args(argv)
    try:
        filas = lee_manifiesto(a.manifiesto)
    except (OSError, ValueError) as e:
        print(f"puerta: {e}", file=sys.stderr)
        return 2
    if a.estados:
        pedidos = [e for e in a.estados.split(",") if e]
        conocidos = {f["estado"] for f in filas}
        fuera = [e for e in pedidos if e not in conocidos]
        if fuera:
            print(f"puerta: estados que no están en el manifiesto: {', '.join(fuera)}", file=sys.stderr)
            return 2
        filas = [f for f in filas if f["estado"] in set(pedidos)]
    golden = a.modo == "golden"
    quien_ref = "port" if golden else "dolphin"
    refs = {f["estado"]: busca(a.ref, f["estado"], quien_ref) for f in filas}
    if not any(refs.values()):
        print(f"puerta: no hay ninguna referencia en {a.ref} ({len(filas)} estados pedidos): se salta (77)", file=sys.stderr)
        return 77
    if a.mapas:
        os.makedirs(a.mapas, exist_ok=True)

    res = []   # (estado, resultado, r o None, motivos, excluir)
    for f in filas:
        e = f["estado"]
        try:
            u, solo = lee_umbral(f.get("umbral"), GOLDEN if golden else UMBRAL)
        except ValueError as err:
            print(f"puerta: {a.manifiesto}:{f['_linea']} ({e}): {err}", file=sys.stderr)
            return 2
        ex = "-" if golden else (f.get("excluir") or "-")
        if golden:
            u, solo = dict(GOLDEN), False
        rp, rr = busca(a.port, e, "port"), refs[e]
        if rp is None:
            res.append((e, "FALLA", None, [f"sin captura del port ({a.port}/{e}.png)"], ex)); continue
        if rr is None:
            res.append((e, "FALLA" if a.faltas == "fallar" else "OMITE", None, [f"sin referencia ({a.ref}/{e}.png)"], ex)); continue
        if golden and md5(rp) == md5(rr):
            res.append((e, "IGUAL", None, [], ex)); continue
        if golden and a.estricto:
            res.append((e, "FALLA", None, ["md5 distinto (--estricto)"], ex)); continue
        pa, pb = ssim.carga(rp), ssim.carga(rr)
        if pa.shape != pb.shape:
            res.append((e, "FALLA", None, [f"tamaños distintos: port {pa.shape[1]}×{pa.shape[0]}, ref {pb.shape[1]}×{pb.shape[0]}"], ex))
            continue
        try:
            r = ssim.metrica(pa, pb, excluir=ex)
        except ValueError as err:
            res.append((e, "FALLA", None, [f"manifiesto: {err}"], ex)); continue
        if solo:
            mal = ["captura PLANA (un solo color)"] if r["plana_a"] else []
            por = f.get("motivo") or f.get("nota") or "azar o fase en toda la imagen"
            res.append((e, "FALLA" if mal else "OMITE", r, mal or [f"solo_port ({por}; se juzga en golden)"], ex))
        else:
            mal = juzga(r, u)
            if mal:   # la zona de la rejilla (hud/fondo/suelo × izq/centro/der) con la SSIM más baja, para saber dónde mirar
                z = min((z for z in ssim.zonas(r, pa, pb) if z["ssim"] == z["ssim"]), key=lambda z: z["ssim"])
                mal.append(f"zona más baja {z['zona']} (SSIM {z['ssim']:.4f}, dif. {z['dif']:.2f})")
            res.append((e, "FALLA" if mal else ("PARECIDA" if golden else "PASA"), r, mal, ex))
        if a.mapas and res[-1][1] == "FALLA":
            ruta = os.path.join(a.mapas, f"{e}.png")
            ssim.mapa_zonas(r, pa, pb, ssim.zonas(r, pa, pb), ruta)
            res[-1][3].append(f"hoja: {ruta}")

    # informe
    lin = []
    w = lin.append
    um = GOLDEN if golden else UMBRAL
    w(f"Puerta de imagen — modo {a.modo}: port {a.port} frente a {'golden' if golden else 'Dolphin'} {a.ref}")
    w(f"manifiesto {a.manifiesto}; umbrales: SSIM ≥ {um['ssim']}, peor tesela {ssim.TESELA}×{ssim.TESELA} ≥ {um['peor']}, "
      f"dif. RGB ≤ {um['dif']}" + (" (o md5 igual)" if golden else "; zonas excluidas y umbrales propios del manifiesto"))
    w("")
    w(f"{'estado':<8} {'resultado':<9} {'SSIM':>7} {'peor':>7} {'<0,5 %':>7} {'dif':>6} {'excl.%':>6}  zona peor / motivo")
    for e, q, r, mal, ex in res:
        if r is None:
            w(f"{e:<8} {q:<9} {'':>7} {'':>7} {'':>7} {'':>6} {'':>6}  {'; '.join(mal)}")
            continue
        x, y = r["peor_xy"]
        nota = "; ".join(mal) if mal else f"peor tesela en {zona_de(x, y)} ({x},{y})"
        w(f"{e:<8} {q:<9} {r['ssim']:7.4f} {r['peor']:7.3f} {r['bajo']:7.2f} {r['dif']:6.2f} {r['excluido']:6.1f}  {nota}")
    cuenta = {}
    for _, q, *_ in res:
        cuenta[q] = cuenta.get(q, 0) + 1
    w("")
    w("resumen: " + ", ".join(f"{k} {v}" for k, v in sorted(cuenta.items())) + f" (de {len(res)})")
    # RKO (06/11/26 22:48) — T7.18 (R): PARECIDA pasa, pero el port es determinista: un md5 distinto es un cambio de imagen. Quitar el
    # parche 0003 de aurora (filtro mag/min) da 40 PARECIDA + 9 FALLA en golden: que se vea aunque no falle.
    parecidas = [e for e, q, *_ in res if q == "PARECIDA"]
    if parecidas:
        w(f"AVISO: {len(parecidas)} con md5 distinto dentro de la tolerancia (PARECIDA: {', '.join(parecidas)}): la imagen ha cambiado; "
          "si es buscado, rehaz las golden (referencias.sh --golden en otro REF); --estricto las hace fallar")
    malos = [(e, mal) for e, q, _, mal, _ in res if q == "FALLA"]
    if malos:
        w("NO PASA:")
        for e, mal in malos:
            w(f"  {e}: " + "; ".join(mal))
    else:
        w("PASA")
    texto = "\n".join(lin) + "\n"
    if a.informe:
        open(a.informe, "w", encoding="utf-8").write(texto)
    sys.stdout.write(texto)
    if a.tsv:
        with open(a.tsv, "w", encoding="utf-8") as o:
            o.write("estado\tresultado\tssim\tpeor\tpeor_x\tpeor_y\tbajo\tdif\texcluido\tmotivo\n")
            for e, q, r, mal, ex in res:
                c = ("\t".join(["", "", "", "", "", "", ""]) if r is None else
                     f"{r['ssim']:.5f}\t{r['peor']:.4f}\t{r['peor_xy'][0]}\t{r['peor_xy'][1]}\t{r['bajo']:.3f}\t{r['dif']:.3f}\t{r['excluido']:.2f}")
                o.write(f"{e}\t{q}\t{c}\t{'; '.join(mal)}\n")
    return 1 if malos else 0


if __name__ == "__main__":
    sys.exit(main())
