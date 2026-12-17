#!/usr/bin/env bash
# RKO (26/09/26 19:50) — T4.6: localiza qué memoria diverge entre dos ejecuciones idénticas del T-DOL.
# Ejecuta dos veces un T-DOL con @state_hash=LO-HI/K sobre handle_controller_inputs (más los ganchos extra que se
# pasen) y muestra, para el primer frame con diferencias, qué trozos difieren.
# Uso: tools/oracle/tdol_bisect.sh VERSION 0xLO 0xHI [K=8] [SEGUNDOS=20] [--hooks FICHERO]...
set -euo pipefail
cd "$(dirname "$0")/../.."
v=$1; lo=$2; hi=$3; k=${4:-8}; secs=${5:-20}; shift 5 || true
T=build/tdol/$v
python3 tools/hookpatch.py --version "$v" "handle_controller_inputs@state_hash=$lo-$hi/$k" "$@" >/dev/null
tools/oracle/tdol_run.sh "$v" "$secs" "$T/bisA.log" >/dev/null
tools/oracle/tdol_run.sh "$v" "$secs" "$T/bisB.log" >/dev/null
python3 - "$T/bisA.log" "$T/bisB.log" "$k" <<'PY'
import re, sys
def load(p):
    d = {}
    for ln in open(p, errors="replace"):
        m = re.search(r"\]: STATE(\d+) ([0-9a-f]{8}) ([0-9a-f]{8}) ([0-9a-f]{8})", ln)
        if m: d[(int(m.group(2), 16), int(m.group(1)))] = (m.group(3), m.group(4))
    return d
A, B = load(sys.argv[1]), load(sys.argv[2]); k = int(sys.argv[3])
frames = sorted({f for f, _ in A} & {f for f, _ in B})
for f in frames:
    bad = [c for c in range(k) if (f, c) in A and (f, c) in B and A[(f, c)][0] != B[(f, c)][0]]
    if bad:
        print(f"primer frame con diferencias: {f}; trozos distintos: " + ", ".join(f"{c} (desde 0x{A[(f, c)][1]})" for c in bad))
        break
else:
    print(f"sin diferencias en {len(frames)} frames")
PY
