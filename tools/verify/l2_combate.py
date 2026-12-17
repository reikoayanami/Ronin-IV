#!/usr/bin/env python3
# RKO (12/11/26 21:29) — T7.22 (B): el L2 de combate (docs/f7/verificacion.md §4.1, D7): compara dos volcados de frame data con las columnas de
# SCON4_FRAMEDATA (tools/framedata/README.md; el del port o el de Dolphin que saca tools/tdol/fd_tdol.py) por FRAME RELATIVO AL ANCLA,
# luchador (hueco) y campo, y dice IGUAL/DISTINTO con el primer frame y campo distintos y un resumen por campo.
#
# Uso:
#   l2_combate.py comparar A.tsv B.tsv [--ancla-a F | --err-a FICH] [--ancla-b F | --err-b FICH] [--k K] [--desfase D|auto[:N]]
#                 [--campos l2|todos|c1,c2,…] [--huecos 0,1] [--desde R] [--hasta R] [--tol-pos T] [--contexto N] [--json F]
#   l2_combate.py tablas A.tabla.tsv B.tabla.tsv [--columnas c1,c2,…] [--json F]     (tablas de tools/framedata/framedata.py)
#   l2_combate.py libres A.tsv [--hueco H]     → L: la primera fila con libre = 1 del hueco H, + 1 (el frame del ancla «libres»)
#
# Alineación (en este orden): (1) si el volcado trae la columna «rel» (frame relativo al ancla, la que añade fd_tdol.py), esa;
#   con la columna «ancla» (fd_tdol.py), solo las filas de la ancla --k (por defecto la última); (2) --ancla-X F: rel = frame − F; (3) --err-X FICH: el stderr del port o el anclas.txt del T-DOL (líneas «ANCLA k f=F …»): el
#   ancla K (--k; por defecto la ÚLTIMA que se disparó); (4) nada: rel = frame. Ojo con el convenio: la fila F−1 del volcado se toma
#   al empezar el frame F, en el mismo punto en que se evalúa el ancla, así que con «ANCLA k f=F» la fila del frame del ancla tiene
#   rel = −1. Es igual en los dos lados, así que no importa para comparar.
#   --desfase D: la fila rel r de A se compara con la rel r + D de B (lo que se mide dentro de la escena, si lo hay; con el ancla
#   «libres», T7.16 midió 0 estable en imagen). «auto[:N]» (N = 10) prueba D en [−N, N] y se queda con el que más filas de
#   (curso, fa) iguales da en el rango común (empate: el de menor |D|); lo dice en la salida con la tabla de aciertos.
# Campos: «l2» (por defecto) = los del L2 de combate: pj curso fa x y z vida guardia chakra hitstun blockstun libre g_espera
#   g_dur g_fin g_activo ent (+ n_cajas y n_esferas si alguno de los dos los trae); «todos» = todas las columnas comunes menos frame,
#   rel y nombre. Un «-» en cualquiera de los dos lados = sin dato (no se compara; se cuenta aparte).
# Tolerancias: los enteros y las banderas en hexadecimal, iguales. Los temporizadores (fa, g_*, hitstun…) salen de enteros en
#   1/256 de frame escritos con %d o %.2f: iguales como número. Las coordenadas (x y z suelo anim) son floats escritos con %.2f:
#   iguales tras redondear a 2 decimales, y además |A − B| ≤ --tol-pos (0 por defecto: el port reproduce el FP de Gekko, ADR 004,
#   así que se espera la identidad; con 0.01 se absorbe un redondeo del 2.º decimal que cambie por 1 ulp). Las cajas y esferas se
#   comparan troceadas (los números con la misma regla que las coordenadas).
# Salida: 0 IGUAL, 1 DISTINTO, 2 uso o nada que comparar. Sin datos del juego en el repo: solo lee los volcados que se le pasan.
# RKO (12/11/26 22:30) — T7.22 (R): (1) los errores (volcado sin columnas, ancla que no se disparó, filas repetidas) salen con 2, no con el 1 de
#   DISTINTO; (2) con --tol-pos 0, «-0.00» y «0.00» son distintos (un signo distinto es un float distinto); (3) las columnas que
#   fd_tdol.py no extrajo («# fd_tdol: sin extraer: cajas esferas», Dolphin con tools/tdol/fd.hooks) y su n_cajas/n_esferas son «-»
#   (sin dato) en vez de «ninguna caja», que daba DISTINTO frente al port.
import argparse
import csv
import json
import math
import re
import sys
from collections import OrderedDict

CAMPOS_L2 = ["pj", "curso", "fa", "x", "y", "z", "vida", "guardia", "chakra", "hitstun", "blockstun", "libre", "g_espera",
             "g_dur", "g_fin", "g_activo", "ent"]
EXTRA_L2 = ["n_cajas", "n_esferas"]
FLOATS = {"x", "y", "z", "suelo", "anim"}
HEX = {"ent", "ent_nueva", "f0", "f128", "f12c", "f130", "f138", "f140", "f148", "f87c"}
TROCEADOS = {"cajas", "esferas"}
NO_CAMPOS = {"frame", "rel", "ancla", "nombre"}
CLAVE = ("curso", "fa")
ANCLA_RE = re.compile(r"ANCLA (\d+) f=(\d+)")


def lee(path):
    """→ (columnas, filas como dict)"""
    with open(path, newline="", encoding="utf-8", errors="replace") as f:
        todas = list(f)
    lineas = [ln for ln in todas if not ln.startswith("#") and ln.strip()]
    # T7.22 (R): lo que fd_tdol.py no extrajo es «sin dato», también su número (si no, «-» contaría como cero cajas)
    sin = set()
    for ln in todas:
        if ln.startswith("# fd_tdol: sin extraer:"):
            sin |= {c for c in ln.split(":", 2)[2].split() if c in TROCEADOS}
    if not lineas:
        return [], []
    rd = csv.DictReader(lineas, delimiter="\t")
    filas = [r for r in rd]
    cols = rd.fieldnames or []
    for c in ("frame", "hueco"):
        if c not in cols:
            raise SystemExit(f"l2_combate: {path} no tiene la columna «{c}» (¿es un volcado de SCON4_FRAMEDATA?)")
    for r in filas:
        for c in sin:
            r[c] = r["n_" + c] = "-"
    return cols, filas


def ancla_de_err(path, k=None):
    """→ (k, F) del ancla k (o de la última disparada) en un stderr del port o un anclas.txt"""
    vistas = []
    with open(path, encoding="utf-8", errors="replace") as f:
        for ln in f:
            m = ANCLA_RE.search(ln.replace("\r", ""))
            if m:
                vistas.append((int(m.group(1)), int(m.group(2))))
    if not vistas:
        raise SystemExit(f"l2_combate: {path} no tiene ninguna línea «ANCLA k f=F»")
    if k is None:
        return vistas[-1]
    for kk, ff in vistas:
        if kk == k:
            return kk, ff
    raise SystemExit(f"l2_combate: el ancla {k} no se disparó en {path} (están {[kk for kk, _ in vistas]})")


def n_trozos(v):
    """número de cajas o esferas de la columna («-» o «-/n» = 0)"""
    if v in ("", "-"):
        return 0
    v = v.split("/")[0] if v.count("/") == 1 and ":" in v.split("/")[0] else v
    return 0 if v in ("", "-") else v.count("|") + 1


def indexa(filas, cols, ancla, nombre, k=None):
    """→ {hueco: {rel: fila}} y el origen de la alineación"""
    if "rel" in cols and ancla is None:
        clave, origen = (lambda r: int(r["rel"])), "columna rel"
        if "ancla" in cols:
            # fd_tdol.py: rel cuenta desde la última ancla disparada en cada fila; se toman las filas de la ancla k (por defecto
            # la última que aparece)
            ks = {int(r["ancla"]) for r in filas if r.get("ancla", "-") not in ("-", "")}
            kk = k if k is not None else max(ks, default=-1)
            filas = [r for r in filas if r.get("ancla") == str(kk)]
            origen = f"columnas ancla/rel (ancla {kk})"
    else:
        F = 0 if ancla is None else ancla[1]
        clave = lambda r: int(r["frame"]) - F  # noqa: E731
        origen = "sin ancla (frame absoluto)" if ancla is None else f"ancla {ancla[0]} f={F}"
    out = {}
    for r in filas:
        if r.get("rel") == "-" and ancla is None and "rel" in cols:
            continue
        for c in ("cajas", "esferas"):
            if c in r and "n_" + c not in r:
                r["n_" + c] = str(n_trozos(r[c]))
        h = int(r["hueco"])
        rel = clave(r)
        if rel in out.setdefault(h, {}):
            raise SystemExit(f"l2_combate: {nombre}: dos filas del hueco {h} en el frame relativo {rel}")
        out[h][rel] = r
    return out, origen


def num(v):
    try:
        return float(v)
    except ValueError:
        return None


TROZO = re.compile(r"([|:,/*])")


def mismo2(x, y):
    """iguales con 2 decimales, signo del cero incluido (T7.22 R: «-0.00» ≠ «0.00»)"""
    u, v = round(x, 2), round(y, 2)
    return u == v and math.copysign(1.0, u) == math.copysign(1.0, v)


def igual(campo, a, b, tol):
    """→ (iguales, diferencia numérica o None)"""
    if a == b:
        return True, 0.0
    if campo in HEX:
        try:
            return int(a, 16) == int(b, 16), None
        except ValueError:
            return False, None
    if campo in FLOATS:
        x, y = num(a), num(b)
        if x is None or y is None:
            return False, None
        d = abs(x - y)
        return (mismo2(x, y) or (tol > 0 and d <= tol + 1e-9)), d
    if campo in TROCEADOS:
        ta, tb = TROZO.split(a), TROZO.split(b)
        if len(ta) != len(tb):
            return False, None
        dmax = 0.0
        for p, q in zip(ta, tb):
            if p == q:
                continue
            x, y = num(p), num(q)
            if x is None or y is None:
                return False, None
            d = abs(x - y)
            dmax = max(dmax, d)
            if not (mismo2(x, y) or (tol > 0 and d <= tol + 1e-9)):
                return False, dmax
        return True, dmax
    x, y = num(a), num(b)
    if x is not None and y is not None:
        return x == y, abs(x - y)
    return False, None


def mide_desfase(A, B, huecos, n):
    """→ (mejor D, {D: (aciertos, comparadas)})"""
    tabla = {}
    for D in range(-n, n + 1):
        ok = tot = 0
        for h in huecos:
            a, b = A[h], B[h]
            for r, fa in a.items():
                fb = b.get(r + D)
                if fb is None:
                    continue
                tot += 1
                ok += all(fa.get(c) == fb.get(c) for c in CLAVE)
        tabla[D] = (ok, tot)
    mejor = max(tabla, key=lambda D: (tabla[D][0] / tabla[D][1] if tabla[D][1] else -1, -abs(D)))
    return mejor, tabla


def comparar(args):
    colsA, filasA = lee(args.a)
    colsB, filasB = lee(args.b)
    if not filasA or not filasB:
        print(f"l2_combate: volcado vacío: {args.a if not filasA else args.b}")
        return 2
    anc_a = (None, args.ancla_a) if args.ancla_a is not None else ancla_de_err(args.err_a, args.k) if args.err_a else None
    anc_b = (None, args.ancla_b) if args.ancla_b is not None else ancla_de_err(args.err_b, args.k) if args.err_b else None
    if anc_a and anc_a[0] is None: anc_a = ("-", anc_a[1])
    if anc_b and anc_b[0] is None: anc_b = ("-", anc_b[1])
    A, origA = indexa(filasA, colsA, anc_a, "A", args.k)
    B, origB = indexa(filasB, colsB, anc_b, "B", args.k)
    if not A or not B:
        print("l2_combate: nada que comparar (ninguna fila de la ancla pedida)")
        return 2
    for c in ("cajas", "esferas"):
        if c in colsA: colsA = colsA + ["n_" + c]
        if c in colsB: colsB = colsB + ["n_" + c]
    comunes = [c for c in colsA if c in colsB and c not in NO_CAMPOS]
    if args.campos == "l2":
        campos = [c for c in CAMPOS_L2 + EXTRA_L2 if c in comunes]
    elif args.campos == "todos":
        campos = comunes
    else:
        campos = [c for c in args.campos.split(",") if c]
        falta = [c for c in campos if c not in comunes]
        if falta:
            print(f"l2_combate: campos que no están en los dos volcados: {','.join(falta)}")
            return 2
    huecos = sorted(set(A) & set(B))
    if args.huecos:
        pedidos = [int(x) for x in args.huecos.split(",")]
        huecos = [h for h in pedidos if h in A and h in B]
        if len(huecos) != len(pedidos):
            print(f"l2_combate: huecos pedidos que no están en los dos: {sorted(set(pedidos) - set(huecos))}")
            return 2
    solo = (sorted(set(A) - set(B)), sorted(set(B) - set(A)))
    D, tabla_d = 0, None
    if args.desfase.startswith("auto"):
        n = int(args.desfase.split(":")[1]) if ":" in args.desfase else 10
        D, tabla_d = mide_desfase(A, B, huecos, n)
    else:
        D = int(args.desfase)
    tol = args.tol_pos
    res = {"a": args.a, "b": args.b, "alineacion_a": origA, "alineacion_b": origB, "desfase": D, "campos": campos,
           "huecos": huecos, "solo_a": solo[0], "solo_b": solo[1]}
    por = OrderedDict((c, {"comparados": 0, "distintos": 0, "sin_dato": 0, "primer": None, "max_dif": 0.0}) for c in campos)
    primero = None
    tramos = []          # (rel0, rel1, hueco, {campos})
    faltan = {"solo_a": 0, "solo_b": 0}
    rango = {}
    filas_cmp = 0
    for h in huecos:
        ra = {r for r in A[h]}
        rb = {r - D for r in B[h]}
        lo, hi = max(min(ra), min(rb)), min(max(ra), max(rb))
        if args.desde is not None: lo = max(lo, args.desde)
        if args.hasta is not None: hi = min(hi, args.hasta)
        rango[h] = (lo, hi, (min(ra), max(ra)), (min(rb), max(rb)))
        tramo = None
        for r in range(lo, hi + 1):
            fa, fb = A[h].get(r), B[h].get(r + D)
            if fa is None or fb is None:
                if fa is not None: faltan["solo_a"] += 1
                if fb is not None: faltan["solo_b"] += 1
                continue
            filas_cmp += 1
            malos = []
            for c in campos:
                va, vb = fa.get(c, "-"), fb.get(c, "-")
                p = por[c]
                if va == "-" or vb == "-" or va is None or vb is None:
                    p["sin_dato"] += 1
                    continue
                p["comparados"] += 1
                ok, d = igual(c, va, vb, tol)
                if d is not None and d > p["max_dif"]:
                    p["max_dif"] = d
                if not ok:
                    p["distintos"] += 1
                    malos.append(c)
                    if p["primer"] is None or (r, h) < (p["primer"][0], p["primer"][1]):
                        p["primer"] = (r, h, va, vb)
                    if primero is None or (r, h) < (primero[0], primero[1]):
                        primero = (r, h, c, va, vb, int(fa["frame"]), int(fb["frame"]))
            if malos:
                if tramo and tramo[1] == r - 1:
                    tramo[1] = r; tramo[3].update(malos)
                else:
                    tramo = [r, r, h, set(malos)]; tramos.append(tramo)
            else:
                tramo = None
    if filas_cmp == 0 or not campos:
        print("l2_combate: nada que comparar (sin frames relativos comunes o sin campos comunes)")
        return 2
    distinto = primero is not None
    # ---- salida
    out = []
    out.append(f"L2 de combate — A: {args.a} ({origA})")
    out.append(f"                B: {args.b} ({origB}), desfase {D:+d}")
    if tabla_d:
        out.append("desfase auto (aciertos de curso+fa / filas): " +
                   "  ".join(f"{d:+d}:{ok}/{tot}" for d, (ok, tot) in tabla_d.items() if tot))
    for h in huecos:
        lo, hi, (a0, a1), (b0, b1) = rango[h]
        out.append(f"hueco {h}: rel comparados [{lo}, {hi}] (A [{a0}, {a1}], B [{b0}, {b1}])")
    for h in huecos:
        lo, hi, (a0, a1), (b0, b1) = rango[h]
        if abs(a1 - (b1 - D)) > 60 or abs(a0 - (b0 - D)) > 60:
            out.append(f"AVISO: hueco {h}: los dos volcados no cubren lo mismo (A [{a0}, {a1}], B [{b0 - D}, {b1 - D}] en rel de A):"
                       f" solo se compara el rango común")
    if solo[0] or solo[1]:
        out.append(f"huecos solo en A: {solo[0]}  solo en B: {solo[1]}")
    if faltan["solo_a"] or faltan["solo_b"]:
        out.append(f"frames del rango común que faltan en un lado: {faltan['solo_b']} solo en B, {faltan['solo_a']} solo en A")
    out.append(f"filas comparadas (frame × hueco): {filas_cmp}; campos: {' '.join(campos)}; tol-pos {tol}")
    if distinto:
        r, h, c, va, vb, fa_, fb_ = primero
        out.append(f"RESULTADO: DISTINTO — primer distinto: rel {r} (A frame {fa_}, B frame {fb_}), hueco {h}, campo {c}: "
                   f"A={va} B={vb}")
    else:
        out.append("RESULTADO: IGUAL")
    out.append("")
    out.append("campo\tcomparados\tdistintos\tsin_dato\tprimer_rel\thueco\tA\tB\tmax_dif")
    for c, p in por.items():
        pr = p["primer"]
        out.append(f"{c}\t{p['comparados']}\t{p['distintos']}\t{p['sin_dato']}\t" +
                   (f"{pr[0]}\t{pr[1]}\t{pr[2]}\t{pr[3]}" if pr else "-\t-\t-\t-") + f"\t{p['max_dif']:g}")
    if tramos:
        out.append("")
        out.append(f"tramos distintos ({len(tramos)}; los {min(len(tramos), args.tramos)} primeros): rel0-rel1 hueco campos")
        for r0, r1, h, cs in sorted(tramos, key=lambda t: (t[0], t[2]))[:args.tramos]:
            out.append(f"  {r0}-{r1}\t{h}\t{','.join(c for c in campos if c in cs)}")
    if distinto and args.contexto:
        r, h = primero[0], primero[1]
        cs = [c for c in ("frame", "curso", "fa", "libre", "vida", "x", "y", "g_activo", "hitstun", "blockstun", primero[2])
              if c in colsA and c in colsB]
        cs = list(OrderedDict.fromkeys(cs))
        out.append("")
        out.append(f"contexto (hueco {h}; A | B):")
        out.append("rel\t" + "\t".join(cs))
        for rr in range(r - args.contexto, r + args.contexto + 1):
            fa, fb = A[h].get(rr), B[h].get(rr + D)
            if fa is None and fb is None:
                continue
            out.append(f"{rr}{' *' if rr == r else ''}\t" + "\t".join(
                f"{(fa or {}).get(c, '·')}|{(fb or {}).get(c, '·')}" for c in cs))
    print("\n".join(out))
    if args.json:
        res.update({"resultado": "DISTINTO" if distinto else "IGUAL", "filas": filas_cmp, "faltan": faltan,
                    "primero": None if not distinto else dict(zip(("rel", "hueco", "campo", "a", "b", "frame_a", "frame_b"),
                                                                    primero)),
                    "por_campo": {c: dict(p, primer=list(p["primer"]) if p["primer"] else None) for c, p in por.items()},
                    "tramos": [[t[0], t[1], t[2], sorted(t[3])] for t in tramos],
                    "rango": {str(h): list(v[:2]) for h, v in rango.items()},
                    "desfase_tabla": {str(d): list(v) for d, v in (tabla_d or {}).items()}})
        with open(args.json, "w", encoding="utf-8") as f:
            json.dump(res, f, ensure_ascii=False, indent=1)
    return 1 if distinto else 0


TABLA_COLS = ["n_aire", "n_golpe", "n_bloqueo", "n_cortada", "arranque", "activos", "tramos", "total", "recup", "primer_golpe",
              "ventaja_golpe", "derribo", "ventaja_bloqueo", "dano", "guardia_rival", "inact_golpe", "inact_bloqueo", "g_dano",
              "g_aturd", "g_guardia"]


def tablas(args):
    colsA, fa = lee_tabla(args.a)
    colsB, fb = lee_tabla(args.b)
    cols = [c for c in (args.columnas.split(",") if args.columnas else TABLA_COLS) if c in colsA and c in colsB]
    A = {r["accion"]: r for r in fa}
    B = {r["accion"]: r for r in fb}
    acciones = sorted(set(A) | set(B), key=lambda x: int(x) if x.lstrip("-").isdigit() else 1 << 30)
    out = ["accion\testado\tcolumnas distintas (A → B)"]
    n_dist = 0
    res = []
    for ac in acciones:
        if ac not in A or ac not in B:
            est = "solo A" if ac in A else "solo B"
            out.append(f"{ac}\t{est}\t-"); n_dist += 1
            res.append({"accion": ac, "estado": est}); continue
        dif = [(c, A[ac][c], B[ac][c]) for c in cols if A[ac][c] != B[ac][c]]
        if dif:
            n_dist += 1
            out.append(f"{ac}\tDISTINTA\t" + "  ".join(f"{c}: {x} → {y}" for c, x, y in dif))
        else:
            out.append(f"{ac}\tigual\t")
        res.append({"accion": ac, "estado": "DISTINTA" if dif else "igual", "dif": dif})
    out.append(f"RESULTADO: {'DISTINTO' if n_dist else 'IGUAL'} — {len(acciones) - n_dist}/{len(acciones)} acciones iguales"
               f" en {len(cols)} columnas ({','.join(cols)})")
    print("\n".join(out))
    if args.json:
        with open(args.json, "w", encoding="utf-8") as f:
            json.dump({"a": args.a, "b": args.b, "columnas": cols, "acciones": res}, f, ensure_ascii=False, indent=1)
    return 1 if n_dist else 0


def lee_tabla(path):
    with open(path, newline="", encoding="utf-8") as f:
        lineas = [ln for ln in f if not ln.startswith("#") and ln.strip()]
    rd = csv.DictReader(lineas, delimiter="\t")
    filas = list(rd)
    if "accion" not in (rd.fieldnames or []):
        raise SystemExit(f"l2_combate: {path} no es una tabla de framedata.py (falta «accion»)")
    return rd.fieldnames, filas


def libres(args):
    cols, filas = lee(args.a)
    for r in filas:
        if int(r["hueco"]) == args.hueco and r.get("libre") == "1":
            print(int(r["frame"]) + 1)
            return 0
    print(f"l2_combate: el hueco {args.hueco} nunca está libre en {args.a}", file=sys.stderr)
    return 2


def main(argv=None):
    ap = argparse.ArgumentParser(prog="l2_combate.py", description="L2 de combate (T7.22): comparar volcados de frame data")
    sub = ap.add_subparsers(dest="orden", required=True)
    c = sub.add_parser("comparar")
    c.add_argument("a"); c.add_argument("b")
    c.add_argument("--ancla-a", type=int); c.add_argument("--ancla-b", type=int)
    c.add_argument("--err-a"); c.add_argument("--err-b")
    c.add_argument("--k", type=int, help="índice del ancla en --err-X (por defecto la última disparada)")
    c.add_argument("--desfase", default="0")
    c.add_argument("--campos", default="l2")
    c.add_argument("--huecos")
    c.add_argument("--desde", type=int); c.add_argument("--hasta", type=int)
    c.add_argument("--tol-pos", type=float, default=0.0)
    c.add_argument("--contexto", type=int, default=3)
    c.add_argument("--tramos", type=int, default=20)
    c.add_argument("--json")
    t = sub.add_parser("tablas")
    t.add_argument("a"); t.add_argument("b"); t.add_argument("--columnas"); t.add_argument("--json")
    lb = sub.add_parser("libres")
    lb.add_argument("a"); lb.add_argument("--hueco", type=int, default=0)
    args = ap.parse_args(argv)
    try:
        return orden(ap, args)
    except SystemExit as e:   # T7.22 (R): los errores con mensaje, código 2 (el 1 es DISTINTO para l2_combate.sh)
        if isinstance(e.code, str):
            print(e.code, file=sys.stderr)
            return 2
        raise


def orden(ap, args):
    if args.orden == "comparar":
        if args.desfase != "0" and not re.fullmatch(r"-?\d+|auto(:\d+)?", args.desfase):
            ap.error("--desfase D (entero) o auto[:N]")
        return comparar(args)
    if args.orden == "tablas":
        return tablas(args)
    return libres(args)


if __name__ == "__main__":
    sys.exit(main())
