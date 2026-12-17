#!/usr/bin/env python3
# RKO (26/09/26 19:25) — T4.6 s2: tablas de pad para el T-DOL (formato de hookpatch.py @pad_replay).
# Una fila por frame lógico: "FRAME w0 .. w12" (hex), las 13 palabras de la entrada de la cola de HSD_PadLibData
# (PADStatus[4] de 12 B + palabra de estado). PADStatus: +0 button (u16), +2 stickX, +3 stickY, +4 substickX,
# +5 substickY, +6 triggerL, +7 triggerR, +8 analogA, +9 analogB, +10 err (s8; -1 = sin mando), +11 relleno.
#   padlog.py extract LOG.log > tabla.tsv                     (de las líneas PADA/PADB/PADC de un T-DOL @pad_record)
#   padlog.py synth tabla.tsv --port 0 --press START:600-605,A:900-905 > partida.tsv
#                                                             (mando del puerto conectado siempre y botones pulsados)
import argparse
import re
import sys

BUTTONS = {"LEFT": 0x0001, "RIGHT": 0x0002, "DOWN": 0x0004, "UP": 0x0008, "Z": 0x0010, "R": 0x0020, "L": 0x0040,
           "A": 0x0100, "B": 0x0200, "X": 0x0400, "Y": 0x0800, "START": 0x1000}


def extract(path):
    rows = {}
    for ln in open(path, errors="replace"):
        m = re.search(r"\]: (PAD[ABC]) ([0-9a-f]{8}) (.*)$", ln)
        if not m: continue
        kind, frame, rest = m.group(1), int(m.group(2), 16), [int(x, 16) for x in m.group(3).split()]
        r = rows.setdefault(frame, [None] * 13)
        if kind == "PADA": r[0:5] = rest[1:6]          # rest[0] = qcount
        elif kind == "PADB": r[5:11] = rest[0:6]
        else: r[11:13] = rest[0:2]
    return {f: r for f, r in rows.items() if None not in r}


def load(path):
    rows = {}
    for ln in open(path):
        if ln.strip() and not ln.startswith("#"):
            v = [int(x, 16) for x in ln.split()]
            rows[v[0]] = v[1:]
    return rows


def dump(rows, out=sys.stdout):
    for f in sorted(rows):
        out.write(" ".join(f"{x:08x}" for x in [f] + rows[f]) + "\n")


def synth(rows, port, presses):
    ranges = []
    for p in presses.split(","):
        name, _, span = p.partition(":")
        lo_f, _, hi_f = span.partition("-")
        ranges.append((BUTTONS[name.upper()], int(lo_f), int(hi_f or lo_f)))
    out = {}
    for f, r in rows.items():
        r = list(r)
        w0, w2 = 3 * port, 3 * port + 2
        btn = 0
        for mask, a, b in ranges:
            if a <= f <= b: btn |= mask
        r[w0] = (btn << 16) | (r[w0] & 0xFFFF) if btn else (r[w0] & 0xFFFF)  # button; sticks a 0 (centro)
        r[w2] = r[w2] & 0xFFFF00FF                                             # err = 0: mando conectado
        out[f] = r
    return out


def main():
    ap = argparse.ArgumentParser()
    sub = ap.add_subparsers(dest="cmd", required=True)
    e = sub.add_parser("extract"); e.add_argument("log")
    s = sub.add_parser("synth"); s.add_argument("table"); s.add_argument("--port", type=int, default=0)
    s.add_argument("--press", required=True)
    a = ap.parse_args()
    if a.cmd == "extract":
        rows = extract(a.log)
        print(f"# RKO — padlog extract {a.log}: {len(rows)} frames")
        dump(rows)
    else:
        rows = synth(load(a.table), a.port, a.press)
        print(f"# RKO — padlog synth {a.table} puerto {a.port}: {a.press}")
        dump(rows)


if __name__ == "__main__":
    main()
