#!/usr/bin/env bash
# RKO (25/09/26 22:15) — Lanzador L0: SCON4 2.1.0 recompilado (DolRecomp C + ModernGekko) como ejecutable Linux.
# - Comprueba el andamio y el juego extraído; recompila el módulo si falta.
# - Instala el ajuste por juego (idle skipping) si no está o ha cambiado.
# - Con --spike instala el mod de prueba hsd_rand_spike (y lo retira al salir).
# Uso: tools/recomp/run.sh [--spike] [-- opciones de moderngekko-run]
set -euo pipefail

repo=$(cd "$(dirname "$0")/../.." && pwd)
recomp=${SCON4_RECOMP:-$HOME/Projects/scon4-recomp}
user_dir=${XDG_DATA_HOME:-$HOME/.local/share}/moderngekko
game="$recomp/extracted/SG4JDA"
port="$recomp/lib/ModernGekko/build/moderngekko-port"
runner="$recomp/lib/ModernGekko/build/moderngekko-run"

spike=0
if [[ ${1:-} == --spike ]]; then spike=1; shift; fi
[[ ${1:-} == -- ]] && shift

[[ -x $runner && -x $port ]] || { echo "Falta el andamio: $recomp (ver docs/adr/001-recomp.md)"; exit 1; }
if [[ ! -f $game/sys/main.dol ]]; then
    echo "== extrayendo SG4JDA"
    "$recomp/lib/DolRecomp/build/dolrecomp" extract "$repo/orig/SG4JDA/SG4JDA.iso" "$game"
fi

so=$(ls "$recomp"/build/modules/SG4JDA/*/gSG4JDA_recomp.so 2>/dev/null | head -1 || true)
if [[ -z $so ]]; then
    echo "== recompilando el módulo (backend C, ~4 min)"
    "$port" build "$game" --backend c --toolchain auto --output "$recomp/build/modules"
    so=$(ls "$recomp"/build/modules/SG4JDA/*/gSG4JDA_recomp.so | head -1)
fi

mkdir -p "$user_dir/GameSettings" "$user_dir/Config" "$user_dir/Mods"
if ! cmp -s "$repo/tools/recomp/GameSettings/SG4JDA.ini" "$user_dir/GameSettings/SG4JDA.ini"; then
    cp "$repo/tools/recomp/GameSettings/SG4JDA.ini" "$user_dir/GameSettings/SG4JDA.ini"
    echo "== instalado GameSettings/SG4JDA.ini (idle skipping)"
fi
[[ -f $user_dir/Config/GCPadNew.ini ]] || echo "!! aviso: sin $user_dir/Config/GCPadNew.ini el mando no responde"

mod="$user_dir/Mods/hsd_rand_spike.mgm.so"
if (( spike )); then
    built="$repo/build/mods/hsd_rand_spike/hsd_rand_spike.mgm.so"
    [[ -f $built ]] || cmake --build "$repo/build/mods/hsd_rand_spike"
    cp "$built" "$mod"
    trap 'rm -f "$mod"' EXIT
fi

cd "$recomp"
"$runner" --game "$game" --module "$so" "$@"
