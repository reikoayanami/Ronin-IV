#!/usr/bin/env python3
# RKO (22/11/26 23:43) — T8.19 (D): analiza una ejecución de tools/oracle/video_dolphin.sh (vid.txt, lock.txt).
#   video_analiza.py RUN [--ref build/hvqm4_ref/fotogramas.tsv] [--out DIR]
# Saca: escena 1 (frames lógicos de la 1.ª entrada en escena 1 a la de escena 3, como verificacion.md §2.2/§5.4), vídeos lanzados;
# con HVQ y --ref, la comparación fotograma a fotograma con Tilka (columnas fnvY/fnvU/fnvV; emparejado por orden de decodificación
# dentro de cada h4m_play, comprobando tipo y disp_id = disp − disp del último I); latencia emisión→callback de cada DVDReadAsyncPrio
# del anillo (cb = fn_800CD95C, emparejado por fileInfo); intervalos entre callbacks de AI DMA; fotogramas mostrados por campo de VI.
# Tiempos en ticks del time base (40,5 MHz = bus/4, OSGetTime). Con --out escribe dvd.tsv, ai.tsv, vi.tsv, hvq_cmp.tsv y resumen.txt.
import argparse
import statistics as st
from collections import Counter, defaultdict
from pathlib import Path

CB_ANILLO = 0x800CD95C
NOMBRES = {0: "Tomy", 1: "opening", 2: "ending", 3: "8ing"}
TB = 40_500_000


def pct(xs, p):
    xs = sorted(xs); return xs[min(len(xs) - 1, int(p * (len(xs) - 1) + 0.5))]


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("run", type=Path)
    ap.add_argument("--ref", type=Path)
    ap.add_argument("--out", type=Path)
    a = ap.parse_args()
    R = []
    out = []
    def say(s=""): out.append(s); print(s)
    ev = []
    for ln in open(a.run / "vid.txt"):
        t = ln.split()
        if t[0] == "VID":
            v = [int(x, 16) for x in t[2:]]
            ev.append((t[1], (v[0] << 32) | v[1], v[2:]))
        else:
            ev.append(("HVQ", None, [int(t[1]), int(t[2], 16), int(t[3], 16)] + [x for x in t[4:7]] + [int(t[7], 16)]))
    lock = [[int(x, 16) for x in l.split()[1:]] for l in open(a.run / "lock.txt")]
    # escena 1
    e1 = next((f for f, e, *_ in lock if e == 1), None)
    e3 = next((f for f, e, *_ in lock if e == 3 and e1 is not None and f > e1), None)
    say(f"escena 1: entra en el frame {e1}, escena 3 en {e3} → {e3 - e1 if e1 is not None and e3 else '?'} frames lógicos")
    # vídeos
    h4m = [(i, t, v) for i, (k, t, v) in enumerate(ev) if k == "H4M"]
    for i, t, v in h4m:
        say(f"h4m_play({v[0]},{v[1]},{v[2]}) {NOMBRES.get(v[0], '?')} en el frame {v[3]}, tb {t}")
    # HVQ por vídeo
    tramos = []
    if not h4m and any(e[0] == "HVQ" for e in ev) and a.ref:
        # sin gancho H4M (--solo-alinear): la escena 1 es Tomy, 8ing, opening; se reparte por seq con las cuentas de Tilka
        cuenta = Counter(l.split("\t")[0] for l in open(a.ref).read().splitlines()[1:])
        hv = [e[2] for e in ev if e[0] == "HVQ"]; b0 = 0
        for n in ("Tomy", "8ing", "opening"):
            tramos.append((n, [x for x in hv if b0 <= x[0] < b0 + cuenta[n]])); b0 += cuenta[n]
        say("(sin líneas H4M: reparto por seq en el orden de la escena 1)")
    for j, (i, t, v) in enumerate(h4m):
        fin = h4m[j + 1][0] if j + 1 < len(h4m) else len(ev)
        tramos.append((NOMBRES.get(v[0], "?"), [e[2] for e in ev[i:fin] if e[0] == "HVQ"]))
    if any(h for _, h in tramos):
        say("fotogramas decodificados: " + ", ".join(f"{n} {len(h)} ({sum(1 for x in h if x[2] == 0x10)} I)" for n, h in tramos))
    if a.ref and any(h for _, h in tramos):
        ref = defaultdict(list)
        lines = open(a.ref).read().splitlines()
        cab = lines[0].split("\t")
        for l in lines[1:]:
            ref[l.split("\t")[0]].append(dict(zip(cab, l.split("\t"))))
        cmp_rows, tot, ok = [], 0, 0
        for n, hs in tramos:
            rf = ref[n]; okn = 0; malos = []
            base = min(h[0] for h in hs) if hs else 0   # seq del 1.er fotograma del vídeo (las líneas perdidas por la UART no corren el resto)
            lastI = {}
            for k, r in enumerate(rf):
                lastI[k] = int(r["disp"]) if r["tipo"] == "I" else lastI.get(k - 1, 0)
            for h in hs:
                k = h[0] - base
                if k >= len(rf): malos.append((k, "de más")); continue
                r = rf[k]
                tipo_ok = (h[2] == 0x10) == (r["tipo"] == "I")
                disp_ok = h[1] == int(r["disp"]) - lastI[k]
                fnv = (r.get("fnvY"), r.get("fnvU"), r.get("fnvV"))
                igual = tipo_ok and disp_ok and tuple(h[3:6]) == fnv
                okn += igual
                if not igual: malos.append((k, f"tipo {tipo_ok} disp {disp_ok} juego {h[3:6]} tilka {fnv}"))
                cmp_rows.append((n, k, r["tipo"], r["disp"], h[1], *h[3:6], *fnv, "=" if igual else "DISTINTO"))
            tot += len(hs); ok += okn
            falta = sorted(set(range(len(rf))) - {h[0] - base for h in hs})
            say(f"  {n}: {okn}/{len(hs)} iguales a Tilka (Tilka tiene {len(rf)}; sin línea válida en el log: {falta[:8]})" + (f"; primeros distintos: {malos[:3]}" if malos else ""))
        say(f"Tilka = juego: {ok}/{tot}")
        if a.out:
            with open(a.out / "hvq_cmp.tsv", "w") as f:
                f.write("fichero\tidx\ttipo\tdisp\tdisp_id_juego\tfnvY_juego\tfnvU_juego\tfnvV_juego\tfnvY_tilka\tfnvU_tilka\tfnvV_tilka\tres\n")
                for r in cmp_rows: f.write("\t".join(map(str, r)) + "\n")
    # DVD
    pend, lat = {}, []
    rd_otros = 0
    for k, t, v in ev:
        if k == "RD":
            if v[3] == CB_ANILLO: pend[v[0]] = (t, v)
            else: rd_otros += 1
        elif k == "CB" and v[1] in pend:
            t0, r = pend.pop(v[1]); lat.append((t0, t - t0, r[1], r[2], v[0], r[4]))
    if lat:
        L = [x[1] for x in lat]
        say(f"DVDReadAsyncPrio del anillo: {len(lat)} lecturas con callback (sin emparejar {len(pend)}; otras lecturas sin cb del anillo {rd_otros})")
        say(f"  latencia emisión→callback (ticks TB 40,5 MHz): min {min(L)} p50 {int(st.median(L))} media {int(st.mean(L))} p90 {pct(L, .9)} max {max(L)}"
            f" (= {min(L) / TB * 1e6:.0f}/{st.median(L) / TB * 1e6:.0f}/{max(L) / TB * 1e6:.0f} µs)")
        say(f"  tamaños: {Counter(x[2] for x in lat).most_common(5)}; resultados: {Counter(x[4] for x in lat).most_common(3)}; prio: {Counter(x[5] for x in lat)}")
        for sz in sorted({x[2] for x in lat}):
            Ls = [x[1] for x in lat if x[2] == sz]
            if len(Ls) >= 3: say(f"    len {sz:#x}: n {len(Ls)} min {min(Ls)} p50 {int(st.median(Ls))} max {max(Ls)} → {sz / st.median(Ls) * TB / 1e6:.2f} MB/s")
        if a.out:
            with open(a.out / "dvd.tsv", "w") as f:
                f.write("tb_emision\tlatencia\tlen\toffset\tresultado\tprio\n")
                for x in lat: f.write("\t".join(map(str, x)) + "\n")
    # AI DMA
    ai = [t for k, t, v in ev if k == "AI"]
    if len(ai) > 2:
        d = [b - a_ for a_, b in zip(ai, ai[1:])]
        dd = [x for x in d if x < 3 * 303750]
        say(f"callbacks de AI DMA: {len(ai)}; intervalo (ticks) {Counter(dd).most_common(4)}; media {st.mean(dd):.1f} (303750 = 240 muestras a 32 kHz exactos; "
            f"pausas > 3 búferes: {len(d) - len(dd)})")
        if a.out:
            with open(a.out / "ai.tsv", "w") as f:
                f.write("tb\tdelta\n" + "".join(f"{t}\t{t - p}\n" for p, t in zip([ai[0]] + ai, ai)))
    # VI
    vi = [(t, v) for k, t, v in ev if k == "VI"]
    if vi:
        say(f"campos de VI: {len(vi)}; intervalo {Counter(b[0] - a_[0] for a_, b in zip(vi, vi[1:])).most_common(3)}")
        if a.out:
            with open(a.out / "vi.tsv", "w") as f:
                f.write("tb\tretrace\tmostrados\tframe\tescena\n")
                for t, v in vi: f.write(f"{t}\t{v[0]}\t{v[1]}\t{v[2]}\t{v[3]}\n")
        # fotogramas mostrados por campo durante cada vídeo
        for j, (i, t, v) in enumerate(h4m):
            t1 = h4m[j + 1][1] if j + 1 < len(h4m) else 1 << 62
            sh = [tt for k, tt, vv in ev if k == "SH" and t <= tt < t1]
            if len(sh) > 2:
                d = [b - a_ for a_, b in zip(sh, sh[1:])]
                campos = Counter(round(x / (TB / 59.94)) for x in d)
                say(f"  {NOMBRES.get(v[0])}: {len(sh)} fotogramas mostrados; campos de VI entre dos: {sorted(campos.items())}; "
                    f"de {sh[0]} a {sh[-1]} = {(sh[-1] - sh[0]) / TB:.3f} s")
    if a.out:
        (a.out / "resumen.txt").write_text("\n".join(out) + "\n")


if __name__ == "__main__":
    main()
