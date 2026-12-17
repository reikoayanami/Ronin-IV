#!/usr/bin/env bash
# RKO (16/10/26 18:40) — T5.68: ejecución larga del port con mando reproducido y volcado de frame data
# (SCON4_FRAMEDATA, port/src/os/framedata.c), seguida de la tabla de tools/framedata/framedata.py.
# Uso: tools/framedata/run_fd.sh ESCENARIO SALIDA [FRAMES]
#   ESCENARIO  guion .pad (la tabla sale de tools/pad/padgen.py) o tabla .tsv
#   SALIDA     prefijo: SALIDA.tsv (tabla de mando), SALIDA.fd.tsv (volcado), SALIDA.tabla.tsv (frame data del hueco
#              HUECO), SALIDA.detalle.tsv (una fila por ejecución), SALIDA.frames (SCON4_PAD_LOG), SALIDA.log (stderr)
#   FRAMES     tope de frames (12000 por defecto)
# Variables: BIN (por defecto build/port-linux-gcc/scon4-core), ISO (G4NJDA o SG4JDA; G4NJDA por defecto), HUECO (0),
#            EXTRA (más variables de entorno para el port).
set -uo pipefail
root=$(cd "$(dirname "$0")/../.." && pwd)
esc=$1; out=$2; frames=${3:-12000}
bin=${BIN:-$root/build/port-linux-gcc/scon4-core}
iso=${ISO:-G4NJDA}
case "$esc" in
    *.pad) python3 "$root/tools/pad/padgen.py" "$esc" > "$out.tsv"; tab=$out.tsv ;;
    *) tab=$esc ;;
esac
cd "$root"
env ${EXTRA:-} SCON4_PAD_REPLAY="$tab" SCON4_PAD_LOG="$out.frames" SCON4_FRAMEDATA="$out.fd.tsv" SCON4_UNIMPL=tolerant \
    SCON4_UNIMPL_MAX_CALLS=100000000 SCON4_MAX_FRAMES="$frames" SCON4_UNIMPL_REPORT="$out.unimpl.tsv" \
    nice -n 10 setarch "$(uname -m)" -R timeout -k 5 3000 "$bin" boot "orig/$iso/$iso.iso" > "$out.log" 2>&1
rc=$?
grep -E "PAD-ESCENA|SEQ-UNIMPL|SP restaurado" "$out.log" | tail -4
python3 "$root/tools/framedata/framedata.py" "$out.fd.tsv" --hueco "${HUECO:-0}" > "$out.tabla.tsv" &&
    python3 "$root/tools/framedata/framedata.py" "$out.fd.tsv" --hueco "${HUECO:-0}" --detalle > "$out.detalle.tsv"
echo "rc=$rc (4 = tope de frames) → $out.fd.tsv, $out.tabla.tsv, $out.detalle.tsv"
