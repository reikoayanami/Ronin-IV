#!/usr/bin/env bash
# RKO (25/09/26 21:45) — Lanza SCON4 recompilado en ventana y registra FPS/CPU cada 2 s en un CSV hasta que se
# cierre la ventana. Para la matriz de pruebas jugando (T1.3).
# Uso: tools/recomp/playlog.sh [modulo.so]   → CSV en ~/Projects/scon4-recomp/bench/play-<hora>.csv
set -uo pipefail

recomp=${SCON4_RECOMP:-$HOME/Projects/scon4-recomp}
so=${1:-$(ls "$recomp"/build/modules/SG4JDA/*/gSG4JDA_recomp.so | head -1)}
out="$recomp/bench/play-$(date +%H%M%S)"
mkdir -p "$recomp/bench"

cd "$recomp" || exit 1
lib/ModernGekko/build/moderngekko-run --game extracted/SG4JDA --module "$so" ${RUN_ARGS:-} > "$out.log" 2>&1 &
pid=$!
echo "segundo,fps,cpu" > "$out.csv"
start=$(date +%s)
while kill -0 "$pid" 2>/dev/null; do
    sleep 2
    fps=$(hyprctl clients -j 2>/dev/null | python3 -c "
import json, re, sys
for c in json.load(sys.stdin):
    m = re.search(r'([0-9.]+) FPS', c['title'])
    if 'SG4JDA' in c['title'] and m: print(m.group(1)); break")
    cpu=$(ps -p "$pid" -o %cpu= 2>/dev/null | tr -d ' ')
    [[ -n $cpu ]] && echo "$(( $(date +%s) - start )),${fps:-},${cpu}" >> "$out.csv"
done
echo "CSV: $out.csv"
grep -a "shutdown:" "$out.log" | tail -1
