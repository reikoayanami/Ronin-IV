#!/usr/bin/env bash
# RKO (26/09/26 21:00) — T5.8: frontera de UNIMPL del port (política de velocidad: se decompila lo que se ejecuta).
# Arranca `scon4-core boot` (main real del juego) en modo tolerante con un tope de llamadas y resume:
#   - funciones sin portar alcanzadas, por orden de primera llamada, con su TU (splits.txt) o su tramo sin TU;
#   - si el port revienta, dónde (backtrace de gdb): suele ser la siguiente pieza imprescindible.
# Uso: tools/frontier.sh [VERSION] [MAX_LLAMADAS] [MAX_FRAMES]      → build/frontier-VERSION.md
# RKO (29/09/26 22:01) — T5.40: tope de frames (SCON4_MAX_FRAMES, 36000 = 10 min de juego; código 4) para cuando el bucle
# por frame ya no llama a stubs y el tope de llamadas no llega; el .tsv viejo se borra antes de arrancar.
set -uo pipefail
cd "$(dirname "$0")/.."
v=${1:-G4NJDA}; max=${2:-5000}; frames=${3:-36000}
bin=build/port-linux-gcc/scon4-core
[[ -x $bin ]] || { echo "falta $bin: cmake --build build/port-linux-gcc"; exit 1; }
tsv=build/frontier-$v.tsv; log=build/frontier-$v.log; out=build/frontier-$v.md
rm -f "$tsv"
SCON4_UNIMPL=tolerant SCON4_UNIMPL_MAX_CALLS=$max SCON4_MAX_FRAMES=$frames SCON4_UNIMPL_REPORT=$PWD/$tsv \
    timeout -k 5 300 "$bin" boot "orig/$v/$v.iso" > "$log" 2>&1
rc=$?
bt=""
if (( rc >= 128 || rc == 124 )); then  # señal o cuelgue: backtrace
    bt=$(SCON4_UNIMPL=tolerant timeout -k 5 120 gdb -q -batch -ex run -ex bt --args "$bin" boot "orig/$v/$v.iso" 2>&1 \
         | grep -E "^#|signal" | head -12)
fi
python3 - "$tsv" "$rc" "$v" "$bt" "$log" > "$out" <<'PY'
import re, sys
tsv, rc, v, bt, log = sys.argv[1], int(sys.argv[2]), sys.argv[3], sys.argv[4], sys.argv[5]
units = []
cur = None
for l in open(f"config/{v}/splits.txt"):
    if l and not l[0].isspace() and l.rstrip().endswith(":"):
        cur = l.strip()[:-1]
    m = re.search(r"\.text\s+start:0x([0-9A-F]+) end:0x([0-9A-F]+)", l)
    if m and cur:
        units.append((int(m.group(1), 16), int(m.group(2), 16), cur))
units.sort()
def where(a):
    for lo, hi, u in units:
        if lo <= a < hi: return u
    prev = max((x for x in units if x[1] <= a), default=None)
    nxt = min((x for x in units if x[0] > a), default=None)
    return f"(sin TU: tras {prev[2] if prev else '-'} / antes de {nxt[2] if nxt else '-'})"
rows = []
try:
    for l in open(tsv).readlines()[1:]:
        a, n, c, o = l.rstrip("\n").split("\t")
        rows.append((int(o), int(a, 16), n, int(c)))
except FileNotFoundError:
    pass
rows.sort()
st = {0: "main terminó", 3: "tope de llamadas a stubs", 4: "tope de frames"}.get(rc, f"código {rc}" + (" (señal/cuelgue)" if rc >= 124 else ""))
print(f"<!-- RKO: generado por tools/frontier.sh -->\n# Frontera de UNIMPL — {v}\n\nFin: **{st}**; {len(rows)} funciones sin portar alcanzadas.\n")
if bt:
    print("## Parada\n```\n" + bt + "\n```\n")
print("| # | dirección | función | llamadas | TU |\n|---|---|---|---|---|")
for o, a, n, c in rows:
    print(f"| {o} | {a:08X} | {n} | {c} | {where(a)} |")
# RKO (27/09/26 09:40) — T5.20: subopcodes sin portar de grupos de la VM portados en parte (SEQ-UNIMPL del port)
sub = [l.split(" ", 1)[1].strip() for l in open(log, errors="replace") if l.startswith("SEQ-UNIMPL ")]
if sub:
    print("\n## Subopcodes de la VM sin portar (grupos portados en parte)\n")
    for l in sub:
        print(f"- `{l}`")
PY
echo "frontera $v: $(grep -c '^| [0-9]' "$out") funciones, fin rc=$rc → $out"
