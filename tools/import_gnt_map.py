#!/usr/bin/env python3
# RKO (25/09/26 22:50) — Importa el mapa comunitario G4NJDA.map (formato Dolphin, NicholasMoser/Naruto-GNT-Modding,
# GPL-3.0) en config/G4NJDA/{symbols,splits}.txt de decomp-toolkit.
#
# Reglas (ver docs/tu_boundaries.md):
#  1. Nombres: un símbolo de dtk `fn_XXXXXXXX` que empieza en la dirección de una entrada del mapa (no `zz_`) toma
#     el nombre del mapa. Si dtk ya tiene un nombre propio (firmas) se conserva y se reporta la diferencia.
#  2. Unidades (TU): tramos contiguos de entradas con la misma anotación `lib obj`. Huecos formados solo por
#     entradas sin anotar se absorben. Si dos unidades se solapan, pierde sus anotaciones en la zona de conflicto
#     la que tiene menos entradas allí (iterativo), y se reporta.
#  3. Límites: desde la primera función de la TU hasta el inicio de la siguiente función de dtk fuera de ella
#     (incluye el relleno), por sección (.init / .text).
#  4. No se crean funciones nuevas: las entradas del mapa sin símbolo en dtk se listan para revisión (T2.5).
import argparse
import bisect
import collections
import re
import struct
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
MIRROR = Path.home() / "Projects/scon4-mirrors/Naruto-GNT-Modding.git"
MAP_IN_MIRROR = "general/symbol_maps/G4NJDA.map"

SECTIONS = {".init": (0x80003100, 0x800056C0), ".text": (0x800056C0, 0x801FD800)}
LIB_DIRS = {
    "hsdbase.a": "sysdolphin/baselib", "hsdparticle.a": "sysdolphin/particle",
    "musyx.a": "musyx", "TRK_MINNOW_DOLPHIN.a": "TRK_MINNOW_DOLPHIN",
    "MSL_C.PPCEABI.bare.H.a": "MSL_C", "Runtime.PPCEABI.H.a": "Runtime.PPCEABI.H",
    "hvqm4dec.a": "hvqm4/dec", "hvqm4decsnd.a": "hvqm4/decsnd",
}
SDK_LIBS = {"os", "gx", "dvd", "card", "mtx", "exi", "si", "base", "vi", "ai", "pad", "ar", "dsp", "db",
            "OdemuExi2", "amcstubs", "odenotstub"}

SYM_RE = re.compile(r"^(?P<name>\S+) = (?P<sec>\.\w+):0x(?P<addr>[0-9A-Fa-f]+);(?P<rest>.*)$")
# "addr size vaddr align nombre [(anotación libre)]<TAB>lib obj" — el nombre puede llevar espacios antes del TAB
MAP_RE = re.compile(r"^([0-9a-f]{8}) ([0-9a-f]{8}) ([0-9a-f]{8}) +\d+ ([^\t]*?)\s*(?:\t(.*))?$")


def unit_path(ann):
    parts = ann.split()
    if len(parts) == 1:                              # objeto del juego: "save_data.o"
        return "game/" + re.sub(r"\.o$", ".c", parts[0])
    lib, obj = parts[0], parts[1]
    base = lib[:-2] if lib.endswith(".a") else lib
    d = LIB_DIRS.get(lib) or (f"dolphin/{base}" if base in SDK_LIBS else base)
    return f"{d}/{obj}"


def load_map(path):
    text = (Path(path).read_text(encoding="utf-8", errors="replace") if path else
            subprocess.run(["git", "-C", str(MIRROR), "show", f"HEAD:{MAP_IN_MIRROR}"],
                           check=True, capture_output=True, text=True, errors="replace").stdout)
    rows = []
    for line in text.splitlines():
        m = MAP_RE.match(line)
        if m:
            addr = int(m.group(3), 16)
            sec = next((s for s, (lo, hi) in SECTIONS.items() if lo <= addr < hi), None)
            name = m.group(4).split()[0] if m.group(4).strip() else f"zz_{addr:08x}_"
            rows.append({"addr": addr, "size": int(m.group(2), 16), "sec": sec,
                         "name": name, "ann": (m.group(5) or "").strip()})
    rows.sort(key=lambda r: r["addr"])
    return rows


def resolve_conflicts(rows, report):
    """Quita anotaciones minoritarias hasta que ninguna unidad se solape con otra (por sección)."""
    key = lambda i: (rows[i]["ann"], rows[i]["sec"])
    while True:
        spans = {}
        for i, r in enumerate(rows):
            if r["ann"]:
                a = spans.setdefault(key(i), [i, i])
                a[1] = i
        conflict = None
        for u, (lo, hi) in spans.items():
            others = collections.Counter(key(i) for i in range(lo, hi + 1)
                                         if rows[i]["ann"] and key(i) != u)
            if others:
                v = others.most_common(1)[0][0]
                conflict = (u, v)
                break
        if not conflict:
            return
        u, v = conflict
        lo = max(spans[u][0], spans[v][0]); hi = min(spans[u][1], spans[v][1])
        zone = [i for i in range(min(spans[u][0], spans[v][0]), max(spans[u][1], spans[v][1]) + 1)]
        cu = sum(1 for i in zone if key(i) == u); cv = sum(1 for i in zone if key(i) == v)
        loser, winner = (u, v) if cu < cv else (v, u)
        # el perdedor pierde las entradas que caen dentro del span del ganador
        wlo, whi = spans[winner]
        lost = [i for i in range(wlo, whi + 1) if key(i) == loser]
        if not lost:                                   # el ganador está dentro del perdedor
            llo, lhi = spans[loser]
            lost = [i for i in range(llo, lhi + 1) if key(i) == loser]
        for i in lost:
            rows[i]["ann"] = ""
        report["conflicts"].append(f"`{loser[0]}` ({loser[1]}) pierde {len(lost)} entrada(s) frente a `{winner[0]}` "
                                   f"(0x{rows[lost[0]]['addr']:08X}–0x{rows[lost[-1]]['addr']:08X})")


def main():
    ap = argparse.ArgumentParser(description="G4NJDA.map → symbols.txt/splits.txt de dtk")
    ap.add_argument("--map", help="ruta al .map (por defecto, el espejo local de Naruto-GNT-Modding)")
    ap.add_argument("--config", default="config/G4NJDA")
    ap.add_argument("--report", default="docs/tu_boundaries.md")
    args = ap.parse_args()
    cfg = ROOT / args.config
    report = {"conflicts": [], "renamed": 0, "kept_dtk": [], "missing": [], "absorbed": [], "local_dups": [], "fixups": [], "split_funcs": []}

    rows = load_map(args.map)
    by_addr = {r["addr"]: r for r in rows}

    # --- símbolos: renombrar
    sym_lines = (cfg / "symbols.txt").read_text().splitlines()
    funcs = []                                  # (addr, sec) de funciones dtk en .init/.text
    fsize = {}                                  # addr -> tamaño según dtk
    out = []
    for line in sym_lines:
        m = SYM_RE.match(line)
        if not m:
            out.append(line); continue
        name, sec, addr = m.group("name"), m.group("sec"), int(m.group("addr"), 16)
        if "type:function" in m.group("rest") and sec in SECTIONS:
            funcs.append((addr, sec))
            sz = re.search(r"size:0x([0-9A-Fa-f]+)", m.group("rest"))
            fsize[addr] = int(sz.group(1), 16) if sz else 4
            r = by_addr.get(addr)
            if r and not r["name"].startswith("zz_") and r["name"] != name:
                if re.fullmatch(r"fn_[0-9A-F]{8}", name):
                    line = f"{r['name']} = {sec}:0x{addr:08X};{m.group('rest')}"
                    report["renamed"] += 1
                else:
                    report["kept_dtk"].append(f"0x{addr:08X}: dtk `{name}` / mapa `{r['name']}`")
        out.append(line)
    funcs.sort()
    fset = {a for a, _ in funcs}
    report["missing"] = [f"0x{r['addr']:08X} `{r['name']}`" for r in rows
                         if r["addr"] not in fset and any(lo <= r["addr"] < hi for lo, hi in SECTIONS.values())]

    # --- candidatas a función que dtk fusionó (T2.5, solo informe): entrada del mapa dentro de una función de dtk, justo tras un blr o
    #     (no tras `b`: casos de switch) Y cuya dirección aparece como puntero en una sección de datos (se llama por puntero).
    dol = ROOT / "orig/G4NJDA/sys/main.dol"
    if dol.exists():
        d = dol.read_bytes()
        offs = struct.unpack_from(">18I", d, 0); vaddr = struct.unpack_from(">18I", d, 0x48)
        sizes = struct.unpack_from(">18I", d, 0x90)
        def word(a):
            for o, s, z in zip(offs, vaddr, sizes):
                if z and s <= a < s + z:
                    return struct.unpack_from(">I", d, o + a - s)[0]
            return 0
        ptrs = {struct.unpack_from(">I", d, o + k)[0] for i, (o, z) in enumerate(zip(offs, sizes))
                if z and i >= 7 for k in range(0, z - 3, 4)}
        starts = [a for a, _ in funcs]
        adds = []
        for r in rows:
            a = r["addr"]
            if a in fset or a not in ptrs or not any(lo <= a < hi for lo, hi in SECTIONS.values()):
                continue
            prev = word(a - 4)
            # solo tras `blr`: tras un `b` suelen ser casos de switch (tablas de salto en .data), no funciones
            if prev != 0x4E800020:
                continue
            i = bisect.bisect_right(starts, a) - 1
            if i >= 0 and a < starts[i] + fsize[starts[i]]:
                adds.append((a, starts[i], r["name"]))
        # NO se aplican: el análisis de flujo de dtk rechaza varias ("Unpaired epilogue", "Overlapping
        # functions"); se listan como candidatas para revisarlas a mano al decompilar (F5).
        for a, cont, name in sorted(adds):
            nm = name if not name.startswith("zz_") else f"fn_{a:08X}"
            report["split_funcs"].append(f"0x{a:08X} `{nm}` (dentro de 0x{cont:08X})")

    # --- unidades
    rows = [r for r in rows if r["addr"] in fset]      # solo entradas alineadas con funciones de dtk
    resolve_conflicts(rows, report)
    sec_of = dict(funcs)
    units = collections.OrderedDict()                  # path -> {sec: [start, last_func_addr]}
    for r in rows:
        if not r["ann"]:
            continue
        p = unit_path(r["ann"]); s = sec_of[r["addr"]]
        rng = units.setdefault(p, {}).setdefault(s, [r["addr"], r["addr"]])
        rng[1] = max(rng[1], r["addr"])
    # absorber: detectar huecos (solo sin anotar) dentro de cada rango
    ann_at = {r["addr"]: r["ann"] for r in rows}
    for p, secs in units.items():
        for s, (lo, hi) in secs.items():
            gap = [a for a, _ in funcs if lo < a < hi and not ann_at.get(a)]
            if gap:
                report["absorbed"].append(f"`{p}` {s}: {len(gap)} función(es) sin anotar absorbidas")
    # fin de rango = siguiente función de dtk tras la última de la unidad (o fin de sección)
    def end_of(last, sec):
        nxt = [a for a, s in funcs if s == sec and a > last]
        # última unidad de la sección: termina con su última función (lo que sigue —tablas del linker,
        # relleno— lo gestiona dtk como auto)
        return min(nxt) if nxt else last + fsize[last]
    order = sorted(units.items(), key=lambda kv: min(v[0] for v in kv[1].values()))

    # --- splits.txt: conservar la cabecera Sections: y reescribir las unidades
    head = []
    for line in (cfg / "splits.txt").read_text().splitlines():
        if line and not line.startswith(("\t", " ", "Sections:", "//")) and line.endswith(":"):
            break
        head.append(line)
    body = []
    for p, secs in order:
        body.append("")
        # unidades de ensamblador: sin sección .comment (si no, mwld aborta; ver docs/splits.md)
        body.append(f"{p}: comment:0" if p.endswith(".s") else f"{p}:")
        for s in (".init", ".text"):
            if s in secs:
                lo, last = secs[s]
                body.append(f"\t{s:<11} start:0x{lo:08X} end:0x{end_of(last, s):08X}")
    # --- correcciones manuales conocidas (ver docs/tu_boundaries.md, "Correcciones manuales")
    # a) global_destructor_chain.c posee __destroy_global_chain_reference en .dtors (sin rename: linker < 2.7)
    i = body.index("Runtime.PPCEABI.H/global_destructor_chain.c:")
    body.insert(i + 2, "\t.dtors      start:0x801FD820 end:0x801FD824")
    report["fixups"].append("`Runtime.PPCEABI.H/global_destructor_chain.c` + `.dtors 0x801FD820-0x801FD824`")
    (cfg / "splits.txt").write_text("\n".join(head).rstrip() + "\n" + "\n".join(body) + "\n")
    # b) etiqueta duplicada al inicio de OSSync.c: con ella mwldeppc < 2.7 entra en bucle infinito (T2.2).
    #    Misma dirección que SystemCallVector, así que las relocs apuntan a la función: bytes idénticos.
    before = len(out)
    out = [l for l in out if not l.startswith("__OSSystemCallVectorStart = ")]
    if len(out) != before:
        report["fixups"].append("eliminada la etiqueta `__OSSystemCallVectorStart` (= `SystemCallVector`, 0x8016BC98): "
                                "un objeto que empieza con etiqueta+función cuelga el linker GC/1.x-2.6")
    # nombres repetidos (funciones static homónimas en distintas TU): scope:local para que no choquen en el enlace
    counts = collections.Counter(m.group("name") for m in map(SYM_RE.match, out) if m)
    dups = {n for n, c in counts.items() if c > 1}
    for i, line in enumerate(out):
        m = SYM_RE.match(line)
        if m and m.group("name") in dups:
            rest = re.sub(r"\s*scope:\w+", "", m.group("rest")) + " scope:local"
            out[i] = f"{m.group('name')} = {m.group('sec')}:0x{m.group('addr')};{rest}"
            report["local_dups"].append(f"`{m.group('name')}` @0x{int(m.group('addr'), 16):08X}")
    (cfg / "symbols.txt").write_text("\n".join(out) + "\n")

    # --- informe
    rep = ROOT / args.report
    txt = [f"<!-- RKO (25/09/26 22:50) — generado por tools/import_gnt_map.py; editar el script, no a mano -->",
           "# Fronteras de unidades de compilación (TU)", "",
           f"Fuente: `G4NJDA.map` (Naruto-GNT-Modding, GPL-3.0). Unidades importadas: **{len(units)}**; "
           f"funciones renombradas: **{report['renamed']}**.", "",
           "## Conflictos resueltos (anotaciones del mapa que se solapan)", ""]
    txt += [f"- {c}" for c in report["conflicts"]] or ["- (ninguno)"]
    txt += ["", "## Huecos absorbidos (funciones sin anotar dentro de una unidad)", ""]
    txt += [f"- {c}" for c in report["absorbed"]] or ["- (ninguno)"]
    txt += ["", "## Candidatas a función propia (tras blr + puntero en datos; NO aplicadas, dtk las rechaza)", ""]
    txt += [f"- {c}" for c in report["split_funcs"]] or ["- (ninguna)"]
    txt += ["", "## Correcciones manuales", ""]
    txt += [f"- {c}" for c in report["fixups"]] or ["- (ninguna)"]
    txt += ["", "## Nombres repetidos marcados `scope:local`", ""]
    txt += [f"- {c}" for c in report["local_dups"]] or ["- (ninguno)"]
    txt += ["", "## Nombres de dtk conservados frente al mapa", ""]
    txt += [f"- {c}" for c in report["kept_dtk"]] or ["- (ninguno)"]
    txt += ["", f"## Entradas del mapa sin función en dtk ({len(report['missing'])}) — revisar en T2.5", ""]
    txt += [f"- {c}" for c in report["missing"][:400]]
    rep.write_text("\n".join(txt) + "\n")
    print(f"unidades={len(units)} renombradas={report['renamed']} conflictos={len(report['conflicts'])} "
          f"absorbidos={len(report['absorbed'])} dtk_conservados={len(report['kept_dtk'])} "
          f"sin_funcion_dtk={len(report['missing'])} candidatas={len(report['split_funcs'])}")


if __name__ == "__main__":
    sys.exit(main())
