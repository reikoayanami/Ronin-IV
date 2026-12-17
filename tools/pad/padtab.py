#!/usr/bin/env python3
# RKO (15/10/26 20:27) — T5.66: utilidades para tablas de mando (formato de tools/tdol/padlog.py; SCON4_PAD_REPLAY).
#   padtab.py show TABLA [--port N]              (mando 1-4) segmentos con botones o stick (frame inicial-final y qué)
#   padtab.py shift TABLA --by N [--from F] [--to G]
#                                                 mueve N frames las filas con F <= frame <= G (por defecto todas);
#                                                 las que caen en frame <= 0 o pisan otra fila se descartan. Sirve para
#                                                 alinear una partida de Dolphin con los tiempos de carga del port.
#   padtab.py cut TABLA --from F --to G           quita las filas F..G (p. ej. pulsaciones que saltaban vídeos)
import argparse
import sys

NAMES = [(0x1000, "START"), (0x0100, "A"), (0x0200, "B"), (0x0400, "X"), (0x0800, "Y"), (0x0010, "Z"), (0x0020, "R"),
         (0x0040, "L"), (0x0008, "UP"), (0x0004, "DOWN"), (0x0001, "LEFT"), (0x0002, "RIGHT")]


def load(path):
    head, rows = [], {}
    for ln in open(path):
        if not ln.strip():
            continue
        if ln.startswith("#"):
            head.append(ln.rstrip("\n"))
            continue
        v = [int(x, 16) for x in ln.split()]
        assert len(v) == 14, f"fila con {len(v)} campos: {ln}"
        rows[v[0]] = v[1:]
    return head, rows


def dump(head, rows, extra):
    out = sys.stdout
    for h in head:
        out.write(h + "\n")
    out.write(f"# RKO — padtab {extra}\n")
    for f in sorted(rows):
        out.write(" ".join(f"{x:08x}" for x in [f] + rows[f]) + "\n")


def state(r, port):
    w = r[3 * port]
    btn, sx, sy = w >> 16, (w >> 8) & 0xFF, w & 0xFF
    sx, sy = sx - 256 if sx > 127 else sx, sy - 256 if sy > 127 else sy
    parts = [n for m, n in NAMES if btn & m]
    if abs(sx) > 40: parts.append("SX+" if sx > 0 else "SX-")
    if abs(sy) > 40: parts.append("SY+" if sy > 0 else "SY-")
    return ",".join(parts)


def show(rows, port):
    prev, start = "", None
    for f in sorted(rows) + [None]:
        s = state(rows[f], port) if f is not None else ""
        if s != prev:
            if prev:
                print(f"{start:6d}-{last:<6d} {prev}")
            prev, start = s, f
        last = f


def main():
    ap = argparse.ArgumentParser()
    sub = ap.add_subparsers(dest="cmd", required=True)
    a = sub.add_parser("show"); a.add_argument("table"); a.add_argument("--port", type=int, default=1, help="mando 1-4")
    b = sub.add_parser("shift"); b.add_argument("table"); b.add_argument("--by", type=int, required=True)
    b.add_argument("--from", dest="lo", type=int, default=0); b.add_argument("--to", dest="hi", type=int, default=1 << 32)
    c = sub.add_parser("cut"); c.add_argument("table"); c.add_argument("--from", dest="lo", type=int, required=True)
    c.add_argument("--to", dest="hi", type=int, required=True)
    o = ap.parse_args()
    head, rows = load(o.table)
    if o.cmd == "show":
        show(rows, o.port - 1)
        return
    if o.cmd == "cut":
        rows = {f: r for f, r in rows.items() if not (o.lo <= f <= o.hi)}
        dump(head, rows, f"cut {o.table} {o.lo}-{o.hi}")
        return
    moved = {f + o.by: r for f, r in rows.items() if o.lo <= f <= o.hi and f + o.by > 0}
    keep = {f: r for f, r in rows.items() if not (o.lo <= f <= o.hi)}
    for f, r in moved.items():
        keep.setdefault(f, r)
    dump(head, keep, f"shift {o.table} {o.lo}-{o.hi} {o.by:+d}")


if __name__ == "__main__":
    main()
