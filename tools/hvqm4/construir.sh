#!/usr/bin/env bash
# RKO (22/11/26 23:52) — T8.19 (C): compila el oráculo de Tilka (tools/hvqm4/oraculo.c + h4m_audio_decode.c de Tilka, nativo, fuera del
# port). Tilka se extrae del espejo ~/Projects/scon4-mirrors/hvqm4.git (HEAD 0970075, solo se lee) a DIR/hvqm4 si no está.
#   tools/hvqm4/construir.sh DIR [gcc|clang] [--sin-ffmpeg]   → DIR/oraculo-<cc>
# Con FFmpeg (por defecto) enlaza libavcodec del sistema para comparar el PCM con adpcm_ima_hvqm4.
set -euo pipefail
R=$(git -C "$(dirname "$0")" rev-parse --show-toplevel)
dir=$1; cc=${2:-gcc}; ff=1
[[ ${3:-} == --sin-ffmpeg ]] && ff=0
espejo=~/Projects/scon4-mirrors/hvqm4.git
mkdir -p "$dir/tmp"
export TMPDIR=$dir/tmp
if [[ ! -f $dir/hvqm4/h4m_audio_decode.c ]]; then
    mkdir -p "$dir/hvqm4"
    git -C "$espejo" archive 0970075 | tar -x -C "$dir/hvqm4"
fi
extra=()
[[ $ff == 1 ]] && extra=(-DCON_FFMPEG $(pkg-config --cflags --libs libavcodec libavutil))
"$cc" -O2 -Wall -Wno-unused-function -Wno-unused-parameter -DTILKA_C="\"$dir/hvqm4/h4m_audio_decode.c\"" \
    "$R/tools/hvqm4/oraculo.c" -o "$dir/oraculo-$cc" "${extra[@]}"
echo "construir.sh: $dir/oraculo-$cc"
