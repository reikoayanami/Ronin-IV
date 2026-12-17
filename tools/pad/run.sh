#!/usr/bin/env bash
# RKO (15/10/26 20:47) — T5.66: ejecución larga del port con mando reproducido (SCON4_PAD_REPLAY).
# Uso: tools/pad/run.sh ESCENARIO SALIDA [FRAMES]
#   ESCENARIO  guion .pad (se genera la tabla con padgen.py) o tabla .tsv
#   SALIDA     prefijo de los ficheros: SALIDA.tsv (tabla), SALIDA.log (stderr), SALIDA.unimpl.tsv (stubs alcanzados),
#              SALIDA.frames (SCON4_PAD_LOG: frame, cola, fila, escena, botones, hash del estado)
#   FRAMES     tope de frames (36000 por defecto)
# Variables: BIN (port, por defecto build/port-linux-gcc/scon4-core), EXTRA (más variables de entorno, p. ej.
# "SCON4_HYBRID=1 SCON4_HYBRID_REPORT=x.tsv" en un árbol con tools/pad/hibrido.patch).
set -uo pipefail
root=$(cd "$(dirname "$0")/../.." && pwd)
esc=$1; out=$2; frames=${3:-36000}
bin=${BIN:-$root/build/port-linux-gcc/scon4-core}
case "$esc" in
    *.pad) python3 "$root/tools/pad/padgen.py" "$esc" > "$out.tsv"; tab=$out.tsv ;;
    *) tab=$esc ;;
esac
cd "$root"
env ${EXTRA:-} SCON4_PAD_REPLAY="$tab" SCON4_PAD_LOG="$out.frames" SCON4_UNIMPL=tolerant SCON4_UNIMPL_MAX_CALLS=100000000 \
    SCON4_MAX_FRAMES="$frames" SCON4_UNIMPL_REPORT="$out.unimpl.tsv" \
    nice -n 10 setarch "$(uname -m)" -R timeout -k 5 3000 "$bin" boot orig/G4NJDA/G4NJDA.iso > "$out.log" 2>&1
rc=$?
grep -E "PAD-ESCENA|SEQ-UNIMPL|SP restaurado|mando reproducido:" "$out.log"
echo "rc=$rc (4 = tope de frames) → $out.log, $out.unimpl.tsv"
