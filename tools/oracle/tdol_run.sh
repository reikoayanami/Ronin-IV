#!/usr/bin/env bash
# RKO (26/09/26 23:25) — envoltorio (T4.7): ver tools/oracle/dolphin_run.sh.
# Uso: tdol_run.sh VERSION SEGUNDOS [SALIDA] [PELICULA.dtm]  (con película → modo replay: ventana + Vulkan)
v=${1:?versión}; secs=${2:-30}; out=${3:-build/tdol/$v/osreport.log}
if [[ -n ${4:-} ]]; then exec "$(dirname "$0")/dolphin_run.sh" replay "$v" "$secs" "$out" "$4"; fi
exec "$(dirname "$0")/dolphin_run.sh" headless "$v" "$secs" "$out"
