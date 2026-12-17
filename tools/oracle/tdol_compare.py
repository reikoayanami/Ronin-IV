#!/usr/bin/env python3
# RKO (26/09/26 18:55) — T4.6: compara dos logs de T-DOL (tools/oracle/tdol_run.sh) línea a línea por frame lógico.
# Las líneas de gancho empiezan por una etiqueta y un contador de frame (p.ej. "PAD 00000190 | ..."): se emparejan por
# (etiqueta, contador) y se informa de la primera divergencia. Uso: tdol_compare.py A.log B.log [--label PAD]
import argparse
import re
import sys


def load(path, label):
    rows = {}
    for ln in open(path, errors="replace"):
        m = re.search(rf"\]: ({re.escape(label)} ([0-9a-f]{{8}}) .*)$", ln)
        if m:
            rows.setdefault(int(m.group(2), 16), m.group(1).strip())
    return rows


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("a"); ap.add_argument("b"); ap.add_argument("--label", default="PAD")
    x = ap.parse_args()
    A, B = load(x.a, x.label), load(x.b, x.label)
    common = sorted(set(A) & set(B))
    first_bad = next((f for f in common if A[f] != B[f]), None)
    same = sum(1 for f in common if A[f] == B[f])
    print(f"{x.label}: A {len(A)} frames, B {len(B)}, en común {len(common)}, idénticos {same}")
    if first_bad is not None:
        print(f"primera divergencia en el frame {first_bad}:\n  A: {A[first_bad]}\n  B: {B[first_bad]}")
        return 1
    print(f"sin divergencias en {len(common)} frames" + (" (≥ 10 000: objetivo del plan)" if len(common) >= 10000 else ""))
    return 0


if __name__ == "__main__":
    sys.exit(main())
