#!/usr/bin/env python3
# RKO (24/10/26 19:58) — T7.10 (A1): auditoría de las llamadas a GX que el C del port se deja. Para cada función del juego y de HSD con
# C propio en el port (símbolos definidos en libscon4_game.a, es decir, src/game y src/sysdolphin compilados para el PC),
# compara las llamadas a GX*/__GX* de su asm del DOL (bl y saltos de cola, build/G4NJDA/asm vía tools/callgraph.py) con las
# del C del port (objdump -dr del .a: reubicaciones PLT32/PC32 y llamadas resueltas dentro del objeto). Cuentan como del C
# de una función las GX de los ayudantes que solo existen en el port (estáticos, clones .part/.isra/.cold de GCC) y, un
# nivel, las de las funciones del DOL que el C llama y el asm no, porque el asm las lleva en línea (HSD_SetupTevStage dentro
# de HSD_SetupTevStageAll). Lista:
#   omitidas         funciones de GX que el asm llama y el C no (las llamadas omitidas «hasta F7»: en T7.10,
#                    HSD_CObjSetCurrent no programaba viewport, scissor ni proyección y los .dff del port salían negros);
#   otras_omitidas   funciones del DOL que no son de GX pero llegan a GX (su cierre de callees en el asm llama a GX*, como
#                    HSD_StateSetZMode) y que el asm llama y el C no; con «~», las que el C reescribe como ayudante propio
#                    (las GX directas de su asm están en el C);
#   de_más           funciones de GX que el C llama y el asm no (informativo: el asm puede escribir la FIFO en línea).
# Las escrituras en línea en la FIFO (GXWGFifo) no son llamadas: esas las valida ppcdiff --fifo.
# RKO (24/10/26 20:04) — T7.10 (A1): reescrito tras tumbar la sesión (25 GiB): las versiones recursivas seguían caminos con una tupla
# de pila y una caché por llamador, y recorrían el grafo entero por cada función. Ahora: cierres iterativos memorizados por
# función (conjunto de visitados) y la alcanzabilidad de GX con un solo recorrido inverso del grafo del asm. Medido con
# /usr/bin/time -v dentro de tools/aislar.sh -m 2G.
#
# Uso: tools/aislar.sh -m 2G python3 tools/gx_omitidas.py [--port build/port-linux-gcc] [--cache FICHERO] [--tsv SALIDA] [--todas]
#   salida: una fila por función con diferencias (omitidas u otras_omitidas; con --todas, todas): «función  fichero_asm
#   omitidas  otras_omitidas  de_más  gx_asm  gx_c» (N× cuando se llama más de una vez). Sale con 0 (es un informe); el
#   resumen, a stderr.
import argparse
import os
import re
import subprocess
import sys
from collections import Counter, defaultdict, deque

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import callgraph as cg  # noqa: E402

RE_GX = re.compile(r"^_*GX")
RE_FN = re.compile(r"^[0-9a-f]+ <([^>]+)>:$")
RE_REL = re.compile(r"^\s+[0-9a-f]+: R_X86_64_(?:PLT32|PC32)\s+([^\s+-]+)")
RE_CALL = re.compile(r"\s(?:call|jmp)\w*\s+[0-9a-f]+ <([^>+]+)>")
RUIDO = {"__assert", "HSD_Panic", "OSReport", "OSPanic"}


def norm(n):
    """símbolo del port → nombre del DOL: sin el prefijo guest_ de los nombres reservados"""
    return n[6:] if n.startswith("guest_") else n


def base(n):
    """clones de GCC (f.part.0, f.isra.0, f.cold, f.constprop.0) → f"""
    return re.split(r"\.(?:part|isra|cold|constprop|lto_priv)\b", n)[0]


def es_gx(n):
    return bool(RE_GX.match(norm(n)))


def port_funcs(lib):
    """símbolo → (Counter de GX directas, set de callees) de cada función definida en el .a"""
    out = subprocess.run(["objdump", "-dr", "--no-show-raw-insn", lib], capture_output=True, text=True).stdout
    gx = defaultdict(Counter)
    calls = defaultdict(set)
    cur = None
    for l in out.splitlines():
        m = RE_FN.match(l)
        if m:
            cur = base(m.group(1))
            gx[cur]
            continue
        if cur is None:
            continue
        m = RE_REL.match(l)
        if m:
            t = base(m.group(1))
            if t.startswith("."):
                continue
            if es_gx(t):
                gx[cur][norm(t)] += 1
            else:
                calls[cur].add(t)
            continue
        m = RE_CALL.search(l)
        if m:
            t = base(m.group(1))
            if t != cur:
                calls[cur].add(t)
    return gx, calls


def main():
    ap = argparse.ArgumentParser(description="llamadas a GX que el C del port se deja frente al asm del DOL")
    ap.add_argument("--port", default=os.path.join(cg.ROOT, "build/port-linux-gcc"))
    ap.add_argument("--cache", default=None, help="caché de tools/callgraph.py (por defecto, la suya)")
    ap.add_argument("--tsv", default=None)
    ap.add_argument("--todas", action="store_true")
    a = ap.parse_args()
    cg.PORT = a.port
    if a.cache:
        cg.CACHE = a.cache
    db = cg.load_db(quiet=True)
    gx, calls = port_funcs(os.path.join(a.port, "libscon4_game.a"))
    dol = set(db["byname"])
    c2o = {c: o for o, c in db["o2c"].items()}

    def dol_name(sym):
        return c2o.get(sym, norm(sym))

    def port_sym(n):
        s = db["o2c"].get(n, n)
        if s in gx:
            return s
        return ("guest_" + n) if ("guest_" + n) in gx else None

    # cierre de cada función del C por sus ayudantes del port (los que no son funciones del DOL): GX y funciones del DOL a
    # las que llama; iterativo, con conjunto de visitados y memorizado por función
    memo = {}

    def cierre(f):
        if f in memo:
            return memo[f]
        tot_gx, tot_dol, vistos, cola = Counter(), set(), {f}, [f]
        while cola:
            h = cola.pop()
            tot_gx.update(gx.get(h, {}))
            for g in calls.get(h, ()):
                d = dol_name(g)
                if d in dol:
                    tot_dol.add(d)
                elif g in gx and g not in vistos:
                    vistos.add(g)
                    cola.append(g)
        memo[f] = (tot_gx, frozenset(tot_dol))
        return memo[f]

    # el asm: llamadas directas de cada función y las que llegan a GX (recorrido inverso desde las que llaman a GX)
    llama_asm, llamado_por = {}, defaultdict(set)
    for fn in db["funcs"].values():
        ts = {norm(ops.split(",")[-1].strip()) for _, _, mn, ops in fn["i"] if mn in ("bl", "b")}
        llama_asm[fn["n"]] = ts
        for t in ts:
            llamado_por[t].add(fn["n"])
    llega = {n for n, ts in llama_asm.items() if any(es_gx(t) for t in ts)}
    cola = deque(llega)
    while cola:
        n = cola.popleft()
        for p in llamado_por.get(n, ()):
            if p not in llega:
                llega.add(p)
                cola.append(p)

    def fmt(c):
        return ",".join(k if v == 1 else f"{v}×{k}" for k, v in sorted(c.items())) or "-"

    filas, n_c, n_dif, n_otras = [], 0, 0, 0
    for addr, fn in sorted(db["funcs"].items()):
        n = fn["n"]
        sym = port_sym(n)
        if sym is None:
            continue
        n_c += 1
        ga = Counter()
        for _, _, mn, ops in fn["i"]:
            t = norm(ops.split(",")[-1].strip()) if mn in ("bl", "b") else ""
            if t and es_gx(t):
                ga[t] += 1
        llama = llama_asm.get(n, set())
        gc, dc = cierre(sym)
        gc, dc = Counter(gc), set(dc)
        for d in list(dc):  # funciones del DOL que el asm de n lleva en línea: sus GX y sus llamadas, un nivel
            if d in llama:
                continue
            s2 = port_sym(d)
            if s2 is not None:
                g2, d2 = cierre(s2)
                gc.update(g2)
                dc |= d2
        omit = sorted(set(ga) - set(gc))
        otras = sorted(t for t in llama - dc if t in dol and t not in RUIDO and not es_gx(t) and t in llega)
        # una que el C reescribe como ayudante propio (fn_8014FDF0 → bolt_draw en code_8014fdf0.c) deja sus GX en el C: se
        # marca con «~» (las GX directas de su asm están todas en el C) para separarla de las omitidas de verdad
        otras = [t if not {g for g in llama_asm.get(t, ()) if es_gx(g)} <= set(gc) else t + "~" for t in otras]
        mas = sorted(set(gc) - set(ga))
        n_dif += bool(omit)
        n_otras += any(not t.endswith("~") for t in otras)
        if omit or otras or a.todas:
            filas.append((n, fn["f"], ",".join(omit) or "-", ",".join(otras) or "-", ",".join(mas) or "-", fmt(ga), fmt(gc),
                          addr))
    filas.sort(key=lambda r: (r[2] == "-", r[3] == "-", r[1], r[7]))
    salida = open(a.tsv, "w") if a.tsv else sys.stdout
    print("función\tfichero_asm\tomitidas\totras_omitidas\tde_más\tgx_asm\tgx_c", file=salida)
    for r in filas:
        print("\t".join(r[:7]), file=salida)
    if a.tsv:
        salida.close()
    print(f"gx_omitidas: {n_c} funciones con C del port; {n_dif} con llamadas a GX del asm que el C no hace; {n_otras} con "
          f"llamadas a funciones que llegan a GX que el C no hace", file=sys.stderr)


if __name__ == "__main__":
    main()
