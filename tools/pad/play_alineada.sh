#!/usr/bin/env bash
# RKO (15/10/26 20:35) — T5.66: alinea la partida real de Dolphin (build/tdol/G4NJDA/play.tsv, 13 424 frames) con el port.
# En Dolphin, antes del título van los vídeos HVQM4 (h4m_play) y el usuario los salta con START (frames 417-999); el
# port no tiene vídeo y llega al título en el frame 97. Se quitan las filas 1-1100 y se adelanta el resto 889 frames:
# el START del título (1189 en Dolphin) cae en el 300 del port. Con eso, en modo híbrido (build/t566/pad, exploración)
# la partida sigue el mismo camino que la del usuario: menú → historia (tutorial de スリーマンセル, escena 6 con 8,5,1,7)
# → vuelta al menú → entrenamiento de スリーマンセル (8,8,1,1,7,7) hasta el final.
# Uso: tools/pad/play_alineada.sh [ENTRADA] [SALIDA]     (por defecto → build/t566/pad/play/p889.tsv)
set -euo pipefail
cd "$(dirname "$0")/../.."
in=${1:-build/tdol/G4NJDA/play.tsv}
out=${2:-build/t566/pad/play/p889.tsv}
mkdir -p "$(dirname "$out")"
python3 tools/pad/padtab.py cut "$in" --from 1 --to 1100 | python3 tools/pad/padtab.py shift /dev/stdin --by -889 > "$out"
echo "$out: $(grep -vc '^#' "$out") filas"
