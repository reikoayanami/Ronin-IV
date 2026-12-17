#!/usr/bin/env bash
# RKO (23/11/26 21:41) — T8.24 (B): monta la referencia de los ESCENARIOS CON VÍDEOS (build/ref_videos; la compara tools/verify/lockstep.sh --videos).
# Los escenarios (G4NJDA, tablas ancladas de tools/pad/videos_g4_*.pad con padgen.py --anclada):
#   videos_g4_demo           sin mando hasta pasada la 2.ª escena 1: 0 → 1 → 3 → 4 (demo) → 1 → 3 (anclas solo de marca)
#   videos_g4_start_logos    START 4 frames en el fotograma 20 de Tomy y en el 20 de 8ing (a = 1): no salta
#   videos_g4_start_temprano START 2 frames en el fotograma 5 de la apertura (≤ 10): no salta
#   videos_g4_start_salta    START 2 frames en el fotograma 30 de la apertura (> 10): salta (decisión 17 de la ADR 007)
# Pasos: (1) en DESTINO.montaje (carpeta NUEVA) las tablas y la lista; (2) dos pasadas sin0 con lockstep.sh --videos (BIN_SIN, por defecto
# build/port-linux-gcc/scon4-core); (3) las dos tienen que salir iguales byte a byte (.frames, .unimpl.tsv y .rc; el .log salvo la ruta de
# salida); (4) DESTINO = la 1.ª pasada como referencia (esc/<n>/real.{tsv,frames,log,unimpl.tsv}, lote_real.txt, lote.out y LEEME.txt).
# No pisa nada ni borra nada: DESTINO y DESTINO.montaje tienen que ser nuevos.
# Uso: tools/verify/videos_ref.sh [DESTINO]   (por defecto build/ref_videos; SLOTS y -j: variables SLOTS y J, por defecto 2)
# Códigos: 0 montada; 1 las dos pasadas difieren o falla un paso; 2 uso (el destino ya existe).
set -uo pipefail
R=$(cd "$(dirname "$0")/../.." && pwd)
D=${1:-$R/build/ref_videos}
M=$D.montaje
[[ -e $D || -e $M ]] && { echo "videos_ref.sh: $D o $M ya existe; no lo piso" >&2; exit 2; }
mkdir -p "$M/esc" && M=$(realpath "$M")
# escenario y frames (los que pasan del último cambio de escena con margen: título tras la escena 1, o la 2.ª escena 1 en la demo)
LISTA="videos_g4_demo 13200
videos_g4_start_logos 5300
videos_g4_start_temprano 5300
videos_g4_start_salta 1100"
: > "$M/lote_real.txt"
while read -r n fr; do
    mkdir "$M/esc/$n"
    python3 -I "$R/tools/pad/padgen.py" "$R/tools/pad/$n.pad" --anclada > "$M/esc/$n/real.tsv" || { echo "videos_ref.sh: padgen $n"; exit 1; }
    echo "$n real $fr t824" >> "$M/lote_real.txt"
done <<< "$LISTA"
for k in p1 p2; do
    SAL=$M/$k REF=$M SLOTS=${SLOTS:-} "$R/tools/verify/lockstep.sh" --videos --variantes sin0 -j "${J:-2}" > "$M/$k.out" 2>&1   # compara con nada: «FALTA»
    grep -q ' sin0 rc=' "$M/$k.out" || { echo "videos_ref.sh: la pasada $k no corrió ($M/$k.out)"; exit 1; }
done
mal=0
while read -r n fr; do
    for x in frames unimpl.tsv rc; do cmp -s "$M/p1/esc/$n/sin0.$x" "$M/p2/esc/$n/sin0.$x" || { echo "videos_ref.sh: $n: sin0.$x distinto en las dos pasadas"; mal=1; }; done
    cmp -s <(sed "s#$M/p1#SAL#g" "$M/p1/esc/$n/sin0.log") <(sed "s#$M/p2#SAL#g" "$M/p2/esc/$n/sin0.log") || { echo "videos_ref.sh: $n: sin0.log distinto"; mal=1; }
done <<< "$LISTA"
[[ $mal == 0 ]] || exit 1
mkdir -p "$D/esc"; cp "$M/lote_real.txt" "$D/"; : > "$D/lote.out"
while read -r n fr; do
    mkdir "$D/esc/$n"; cp "$M/esc/$n/real.tsv" "$D/esc/$n/real.tsv"
    for x in frames log unimpl.tsv; do cp "$M/p1/esc/$n/sin0.$x" "$D/esc/$n/real.$x"; done
    echo "$n real rc=$(cat "$M/p1/esc/$n/sin0.rc") últ=$(grep -a PAD-ESCENA "$M/p1/esc/$n/sin0.log" | tail -1)" >> "$D/lote.out"
done <<< "$LISTA"
bin=$(grep -o 'BIN_SIN=[^ ]*' "$M/p1/tiempo.txt" | head -1)
{ echo "# RKO ($(date '+%d/%m/%y %H:%M')) — referencia de los escenarios CON VÍDEOS (tools/verify/videos_ref.sh; T8.24 B). NO va a LIMPIEZA; no se versiona."
  echo "Montada desde $M/p1 (= p2 byte a byte; el .log salvo la ruta). $bin (git $(git -C "$R" rev-parse --short HEAD)). Entorno: lockstep.sh --videos ="
  echo "SCON4_SONIDO=1 SDL_AUDIO_DRIVER=dummy SCON4_VIDEOS=1 SCON4_PAD_VIDEO=1 SCON4_SEED=0x12345678. Tablas: padgen.py --anclada de tools/pad/<escenario>.pad."
  echo "Repetir: tools/verify/lockstep.sh --videos [-j 2] [--variantes sin0,sin,nulo,ven]  (sin0 byte a byte; sin/nulo/ven columnas 1-7 y la del vídeo)."
  echo "Dolphin (T8.24 B): build/t824/b/dol/ (tools/oracle/tdol_anclado.sh --seed 0x12345678 con la tabla --anclada-bin del mismo .pad)."; } > "$D/LEEME.txt"
echo "videos_ref.sh: $(ls "$D/esc" | wc -l) escenarios en $D"
