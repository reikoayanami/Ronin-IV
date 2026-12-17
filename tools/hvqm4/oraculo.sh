#!/usr/bin/env bash
# RKO (22/11/26 23:56) — T8.19 (C): genera la tabla de referencia de los vídeos (build/hvqm4_ref/, NUNCA a LIMPIEZA, no se versiona) con el
# oráculo de Tilka: fotogramas.tsv (sha1 Y/U/V de los 5670), audio.tsv (sha1 del PCM por trama, Tilka y FFmpeg), un .wav por fichero
# y resumen.txt. Compila en DIR (por defecto build/t819/c) con tools/hvqm4/construir.sh. Lo pesado, por aislar.sh (≈ 1 GB, < 1 min).
#   tools/hvqm4/oraculo.sh [DIR] [SALIDA]
set -euo pipefail
R=$(git -C "$(dirname "$0")" rev-parse --show-toplevel)
dir=${1:-$R/build/t819/c}; sal=${2:-$R/build/hvqm4_ref}
"$R/tools/hvqm4/construir.sh" "$dir" gcc
"$R/tools/aislar.sh" -m 4G "$dir/oraculo-gcc" "$R/orig/G4NJDA/G4NJDA.iso" "$sal" --wav
( cd "$sal" && sha1sum fotogramas.tsv audio.tsv *.wav > SHA1SUMS )
echo "oraculo.sh: $sal"; cat "$sal/resumen.txt"
