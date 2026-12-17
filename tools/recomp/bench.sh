#!/usr/bin/env bash
# RKO (25/09/26 21:20) — Benchmark del andamio recomp: arranca SCON4 en ventana sin input (título/attract),
# muestrea los FPS del título de la ventana (Hyprland) y la CPU; opcionalmente perfila con perf.
# Uso: [RUN_ARGS="--no-mods"] tools/recomp/bench.sh <modulo.so> [segundos=60] [--perf]
set -uo pipefail

so=${1:?uso: bench.sh <modulo.so> [segundos] [--perf]}
secs=${2:-60}
perf_on=0; [[ ${3:-} == --perf ]] && perf_on=1
recomp=${SCON4_RECOMP:-$HOME/Projects/scon4-recomp}
out=${BENCH_OUT:-$recomp/bench}
warm=20                      # segundos de calentamiento que no cuentan
mkdir -p "$out"
tag=$(basename "$(dirname "$so")" | cut -c1-12)-$(date +%H%M%S)

cd "$recomp" || exit 1
lib/ModernGekko/build/moderngekko-run --game extracted/SG4JDA --module "$so" ${RUN_ARGS:-} > "$out/$tag.log" 2>&1 &
pid=$!

fps_samples=(); cpu_samples=()
for ((t = 5; t <= secs; t += 5)); do
    sleep 5
    kill -0 "$pid" 2>/dev/null || { echo "!! el runner murió a los ${t}s (ver $out/$tag.log)"; break; }
    fps=$(hyprctl clients -j | python3 -c "
import json, re, sys
for c in json.load(sys.stdin):
    m = re.search(r'([0-9.]+) FPS', c['title'])
    if 'SG4JDA' in c['title'] and m: print(m.group(1)); break")
    cpu=$(ps -p "$pid" -o %cpu= | tr -d ' ')
    echo "t=${t}s fps=${fps:-?} cpu=${cpu}%"
    if (( t > warm )) && [[ -n $fps ]]; then fps_samples+=("$fps"); cpu_samples+=("$cpu"); fi
    if (( perf_on && t == warm )); then
        perf record -q -e cycles:u -g -p "$pid" -o "$out/$tag.perf.data" -- sleep 15 >/dev/null 2>&1 &
    fi
done

kill -INT "$pid" 2>/dev/null; wait "$pid" 2>/dev/null
grep -a "shutdown:" "$out/$tag.log" | tail -1
python3 - "${fps_samples[@]:-}" <<'EOF'
import statistics, sys
v = [float(x) for x in sys.argv[1:] if x]
if v:
    print(f"FPS tras calentamiento: media {statistics.mean(v):.1f}  min {min(v):.1f}  max {max(v):.1f}  (n={len(v)})")
EOF
if (( perf_on )); then echo "perf: $out/$tag.perf.data"; fi
exit 0
