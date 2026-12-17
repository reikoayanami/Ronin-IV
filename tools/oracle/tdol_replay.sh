#!/usr/bin/env bash
# RKO (26/09/26 23:25) — envoltorio (T4.7): ver tools/oracle/dolphin_run.sh.
# Uso: tdol_replay.sh VERSION PELICULA.dtm SEGUNDOS SALIDA.log
exec "$(dirname "$0")/dolphin_run.sh" replay "${1:?versión}" "${3:?segundos}" "${4:?salida}" "${2:?película}"
