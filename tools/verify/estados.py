#!/usr/bin/env python3
# RKO (06/11/26 21:14) — T7.18 (C): el manifiesto de los estados de imagen (tools/verify/estados.tsv) para referencias.sh y puerta.sh.
# Un estado = «ancla k + d» de un guion anclado de tools/pad/ssim/ (docs/verify/estados.md, combate.md, efectos.md): frame lógico
# Lp = ANCLA k del port + d (la copia del EFB al XFB cuyo frame lógico es Lp, SCON4_GXFIFO_LOG) frente a la imagen de Dolphin del frame
# lógico Ld + desfase (Ld = ANCLA k de Dolphin + d; frames_map.tsv del T-DOL). El manifiesto guarda además la copia y la imagen que salieron
# al hacerlo (copia, imagen): con ellas basta UNA pasada para capturar; «recoge» comprueba después con los mapas de esa ejecución que
# son las del estado y, si no (el juego cambió de ritmo), da la lista buena para una segunda pasada.
# Uso (lo llaman referencias.sh y puerta.sh; también a mano):
#   estados.py guiones [--estados E,…]              guion iso frames_port imagenes_dol estados  (una línea por guion, TSV)
#   estados.py lista GUION port|dol [--estados E,…]  copias del port / imágenes de Dolphin del manifiesto, «a,b,c»
#   estados.py recoge GUION --port RUN|--dol RUN --dest DIR [--estados E,…] [--indice F]
#       copia RUN/cap/scon4_fNNN.png (port) o RUN/run/frames/NNNNNN.png (Dolphin) de cada estado a DIR/<estado>.png con los mapas
#       de esa ejecución; añade una fila por estado a --indice (estado guion lado frame_logico copia|imagen md5 ejecución).
#       Código 0 si están todos; 3 si falta alguno: imprime «FALTA estado …» y «LISTA a,b,c» (las copias o imágenes buenas).
#   estados.py comprueba                            el manifiesto: columnas, ids únicos, guiones que existen, umbral/excluir legibles
# Columnas por nombre (las lee también tools/verify/puerta.py, que usa estado, excluir y umbral). Solo la biblioteca estándar.
import argparse
import hashlib
import os
import re
import shutil
import sys

RAIZ = os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", ".."))
MANIFIESTO = os.path.join(RAIZ, "tools", "verify", "estados.tsv")
COLUMNAS = ["estado", "guion", "iso", "ancla", "d", "desfase", "K", "frames_port", "imagenes_dol", "copia", "imagen",
            "excluir", "umbral", "trato", "origen", "nota"]


def leer(ruta=MANIFIESTO):
    filas, cab = [], None
    for ln in open(ruta, encoding="utf-8"):
        ln = ln.rstrip("\n")
        if not ln.strip() or ln.startswith("#"):
            continue
        campos = ln.split("\t")
        if cab is None:
            cab = campos
            continue
        filas.append(dict(zip(cab, campos)))
    return cab or [], filas


def filtra(filas, estados):
    if not estados:
        return filas
    q = set(estados.split(","))
    return [f for f in filas if f["estado"] in q or f["guion"] in q]


def anclas(ruta):
    out = {}
    for ln in open(ruta, errors="replace"):
        m = re.match(r"ANCLA (\d+) f=(\d+)", ln)
        if m:
            out.setdefault(int(m.group(1)), int(m.group(2)))
    return out


def mapa_port(run):
    """frame lógico → primera copia (SCON4_GXFIFO_LOG: copia bytes hash lógico escena)"""
    m = {}
    for ln in open(os.path.join(run, "fifo.log"), errors="replace"):
        if ln.startswith("#"):
            continue
        f = ln.split()
        if len(f) >= 5 and f[0].isdigit():
            m.setdefault(int(f[3]), int(f[0]))
    return m


def mapa_dol(run):
    """frame lógico → primera imagen (frames_map.tsv del T-DOL: imagen frame_logico retrace xfb)"""
    m = {}
    for ln in open(os.path.join(run, "run", "frames_map.tsv"), errors="replace"):
        f = ln.rstrip("\n").split("\t")
        if f and f[0].isdigit():
            m.setdefault(int(f[1]), int(f[0]))
    return m


def png_port(run, c): return os.path.join(run, "cap", f"scon4_f{c:03d}.png")
def png_dol(run, i): return os.path.join(run, "run", "frames", f"{i:06d}.png")


def md5(ruta):
    return hashlib.md5(open(ruta, "rb").read()).hexdigest()


def cmd_guiones(a):
    _, filas = leer(a.manifiesto)
    orden = []
    por = {}
    for f in filtra(filas, a.estados):
        g = f["guion"]
        if g not in por:
            orden.append(g)
            por[g] = {"iso": f["iso"], "fp": 0, "fd": 0, "e": []}
        por[g]["fp"] = max(por[g]["fp"], int(f["frames_port"]))
        por[g]["fd"] = max(por[g]["fd"], int(f["imagenes_dol"]))
        por[g]["e"].append(f["estado"])
    for g in orden:
        p = por[g]
        print(f"{g}\t{p['iso']}\t{p['fp']}\t{p['fd']}\t{','.join(p['e'])}")


def cmd_lista(a):
    _, filas = leer(a.manifiesto)
    col = "copia" if a.lado == "port" else "imagen"
    v = sorted({int(f[col]) for f in filtra(filas, a.estados) if f["guion"] == a.guion})
    print(",".join(str(x) for x in v))


def cmd_recoge(a):
    _, filas = leer(a.manifiesto)
    filas = [f for f in filtra(filas, a.estados) if f["guion"] == a.guion]
    if not filas:
        print(f"estados.py: ningún estado del guion {a.guion}", file=sys.stderr)
        return 2
    lado = "port" if a.port else "dol"
    run = os.path.abspath(a.port or a.dol)
    try:
        if lado == "port":
            anc, mp = anclas(os.path.join(run, "port.err")), mapa_port(run)
        else:
            anc, mp = anclas(os.path.join(run, "anclas.txt")), mapa_dol(run)
    except OSError as e:
        print(f"estados.py: {e}", file=sys.stderr)
        return 2
    os.makedirs(a.dest, exist_ok=True)
    buenos, faltan = set(), []
    ind = open(a.indice, "a", encoding="utf-8") if a.indice else None
    for f in filas:
        k, d = int(f["ancla"]), int(f["d"])
        if k not in anc:
            faltan.append((f["estado"], f"sin ANCLA {k} en la ejecución"))
            continue
        L = anc[k] + d + (int(f["desfase"]) if lado == "dol" else 0)
        if L not in mp:
            faltan.append((f["estado"], f"el frame lógico {L} no está en el mapa (¿FRAMES/IMAGENES cortos?)"))
            continue
        n = mp[L]
        buenos.add(n)
        src = png_port(run, n) if lado == "port" else png_dol(run, n)
        if not os.path.exists(src):
            esperado = f["copia" if lado == "port" else "imagen"]
            faltan.append((f["estado"], f"lógico {L} = {'copia' if lado == 'port' else 'imagen'} {n}, sin PNG (manifiesto: {esperado})"))
            continue
        dst = os.path.join(a.dest, f["estado"] + ".png")
        shutil.copyfile(src, dst)
        if ind:
            ind.write(f"{f['estado']}\t{a.guion}\t{lado}\t{L}\t{n}\t{md5(dst)}\t{run}\n")
    if ind:
        ind.close()
    if faltan:
        for e, por in faltan:
            print(f"FALTA {e}: {por}")
        print("LISTA " + ",".join(str(x) for x in sorted(buenos)))
        return 3
    return 0


def cmd_comprueba(a):
    cab, filas = leer(a.manifiesto)
    mal = [c for c in COLUMNAS if c not in cab]
    if mal:
        print(f"faltan columnas: {' '.join(mal)}")
        return 1
    err, vistos = 0, set()
    for i, f in enumerate(filas, 1):
        def ko(m):
            nonlocal err
            err += 1
            print(f"fila {i} ({f.get('estado')}): {m}")
        if len(f) != len(cab):
            ko(f"{len(f)} campos, la cabecera tiene {len(cab)}")
            continue
        if f["estado"] in vistos:
            ko("estado repetido")
        vistos.add(f["estado"])
        if not os.path.exists(os.path.join(RAIZ, "tools", "pad", "ssim", f["guion"] + ".pad")):
            ko(f"no existe tools/pad/ssim/{f['guion']}.pad")
        if f["iso"] not in ("G4NJDA", "SG4JDA"):
            ko(f"iso {f['iso']}")
        for c in ("ancla", "d", "desfase", "K", "frames_port", "imagenes_dol", "copia", "imagen"):
            if not re.fullmatch(r"-?\d+", f[c]):
                ko(f"{c} = «{f[c]}» no es un entero")
        if f["excluir"] != "-":
            for r in f["excluir"].split(";"):
                v = r.split(",")
                if len(v) != 4 or not all(re.fullmatch(r"\d+", x) for x in v):
                    ko(f"excluir: «{r}» no es x0,y0,x1,y1")
                elif not (int(v[0]) < int(v[2]) <= 640 and int(v[1]) < int(v[3]) <= 480):
                    ko(f"excluir: «{r}» fuera de 640×480 o vacío")
        if f["umbral"] != "-":
            for p in f["umbral"].split(","):
                if not re.fullmatch(r"(ssim|peor|bajo|dif)=-?[0-9.]+|(trato=)?solo_port", p):
                    ko(f"umbral: «{p}»")
    print(f"{len(filas)} estados, {err} errores")
    return 1 if err else 0


def main():
    ap = argparse.ArgumentParser(description="manifiesto de los estados de imagen")
    ap.add_argument("--manifiesto", default=MANIFIESTO)
    sp = ap.add_subparsers(dest="cmd", required=True)
    p = sp.add_parser("guiones"); p.add_argument("--estados")
    p = sp.add_parser("lista"); p.add_argument("guion"); p.add_argument("lado", choices=["port", "dol"]); p.add_argument("--estados")
    p = sp.add_parser("recoge"); p.add_argument("guion"); p.add_argument("--port"); p.add_argument("--dol")
    p.add_argument("--dest", required=True); p.add_argument("--estados"); p.add_argument("--indice")
    sp.add_parser("comprueba")
    a = ap.parse_args()
    if a.cmd == "recoge" and bool(a.port) == bool(a.dol):
        ap.error("recoge: --port RUN o --dol RUN (uno)")
    return {"guiones": cmd_guiones, "lista": cmd_lista, "recoge": cmd_recoge, "comprueba": cmd_comprueba}[a.cmd](a)


if __name__ == "__main__":
    sys.exit(main())
