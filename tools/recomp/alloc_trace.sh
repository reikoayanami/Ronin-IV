#!/usr/bin/env bash
# RKO (26/09/26 16:00) — Graba la API OSAlloc del juego (mod alloc_trace) mientras juegas en el recomp, para ampliar
# el oráculo de T4.4 (en título/attract solo hay ~300 reservas: el resto llega al cargar menús y combates).
# Uso: tools/recomp/alloc_trace.sh [reservas=2000]   → dumps/SG4JDA_alloc_trace.tsv ; cierra la ventana al terminar.
# Después: build/port/test_alloc orig/SG4JDA/SG4JDA.iso dumps/SG4JDA_alloc_trace.tsv
set -euo pipefail
repo=$(cd "$(dirname "$0")/../.." && pwd)
recomp=${SCON4_RECOMP:-$HOME/Projects/scon4-recomp}
mods=${XDG_DATA_HOME:-$HOME/.local/share}/moderngekko/Mods
built="$repo/build/mods/alloc_trace/alloc_trace.mgm.so"
if [[ ! -f $built ]]; then
    cmake -S "$repo/tools/recomp/mods/alloc_trace" -B "$repo/build/mods/alloc_trace" -G Ninja \
          -DMODERNGEKKO_SOURCE_DIR="$recomp/lib/ModernGekko" >/dev/null
    cmake --build "$repo/build/mods/alloc_trace"
fi
mkdir -p "$mods" "$repo/dumps"
cp "$built" "$mods/"
trap 'rm -f "$mods/alloc_trace.mgm.so"' EXIT
so=$(ls "$recomp"/build/modules/SG4JDA/*/gSG4JDA_recomp.so | head -1)
cd "$recomp"
SCON4_TRACE_OUT="$repo/dumps/SG4JDA_alloc_trace.tsv" SCON4_TRACE_MAX="${1:-2000}" \
    lib/ModernGekko/build/moderngekko-run --game extracted/SG4JDA --module "$so"
