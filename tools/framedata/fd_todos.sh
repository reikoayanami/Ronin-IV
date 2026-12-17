#!/usr/bin/env bash
# RKO (17/10/26 08:12) — T5.69: frame data de varios personajes de una vez. Para cada personaje genera las tres pasadas
# (fd_golpe, fd_bloqueo y fd_aire, con tools/framedata/fd_pj.py), las ejecuta con run_fd.sh (3 a la vez; ~25 s cada una)
# y junta los tres volcados en una tabla por personaje con framedata.py (SALIDA/pjN.tabla.tsv).
# Uso: tools/framedata/fd_todos.sh SALIDA [PJ …]   (sin PJ: los 20 del anillo de selección de G4NJDA)
# Variables: JOBS (3), las de run_fd.sh (BIN, ISO…).
# RKO (17/10/26 08:33) — T5.70: con ISO=SG4JDA usa el anillo de SCON4 (sin PJ: sus 38 personajes que llegan a combate) y
# solo las pasadas golpe y aire: en SCON4 el START del entrenamiento abre la pausa de depuración (start_menu_debug), no las
# opciones, así que fd_bloqueo.pad no pone al muñeco a guardar. ESCENARIOS cambia la lista de pasadas.
# RKO (21/10/26 19:21) — T5.71 s2: con ISO=SG4JDA, las pasadas golpe_sg4, aire_sg4 y bloqueo_sg4 (tools/pad/fd_*_sg4.pad,
# de tools/framedata/fd_sg4.py: entran por el entrenamiento de スリーマンセル, que SCON4 convierte en 1 contra 1 con la pausa
# normal, y ponen 2P Action = Record, Chakra Recovery = ON y, en bloqueo, Guard = ON, como el entrenamiento de G4NJDA; con
# las de G4NJDA, ESCENARIOS="golpe aire", el chakra no se recupera y ninguna X tras la primera sale). Las plantillas
# fd_*.pad llegan ahora a ~15 200 frames (las entradas nuevas detrás de X): FRAMES (15500 por defecto) es el tope de cada
# pasada; antes se usaba el de run_fd.sh (12 000), que las cortaría.
set -uo pipefail
root=$(cd "$(dirname "$0")/../.." && pwd)
out=$1; shift
pjs=("$@")
export FD_FRAMES=${FRAMES:-15500}
if [ "${ISO:-G4NJDA}" = SG4JDA ]; then
    anillo=sg4; escs=${ESCENARIOS:-golpe_sg4 aire_sg4 bloqueo_sg4}
    [ ${#pjs[@]} -eq 0 ] && pjs=(8 38 1 37 7 3 11 4 25 13 10 24 9 27 16 12 17 18 26 14 15 2 6 5 21 22 30 23 29 19 39 32 33 34 35 31 28 36)
else
    anillo=g4; escs=${ESCENARIOS:-golpe bloqueo aire}
    [ ${#pjs[@]} -eq 0 ] && pjs=(8 1 7 3 11 4 25 13 10 24 9 27 16 12 18 14 26 23 32 33)
fi
mkdir -p "$out"
for pj in "${pjs[@]}"; do
    for esc in $escs; do
        python3 "$root/tools/framedata/fd_pj.py" "$root/tools/pad/fd_$esc.pad" "$pj" --anillo "$anillo" > "$out/pj${pj}_$esc.pad" || exit 1
        echo "$out/pj${pj}_$esc"
    done
done | xargs -P "${JOBS:-3}" -I{} sh -c '"$1/tools/framedata/run_fd.sh" "$2.pad" "$2" "$FD_FRAMES" > "$2.run" 2>&1' _ "$root" {}
for pj in "${pjs[@]}"; do
    vol=(); for esc in $escs; do vol+=("$out/pj${pj}_$esc.fd.tsv"); done
    python3 "$root/tools/framedata/framedata.py" "${vol[@]}" > "$out/pj$pj.tabla.tsv"
    printf 'pj %-3s %s acciones; %s\n' "$pj" "$(($(wc -l < "$out/pj$pj.tabla.tsv") - 1))" \
        "$(grep -h -o 'PAD-ESCENA f=[0-9]* escena=6' "$out"/pj${pj}_*.log | sort -u | tr '\n' ' ')"
done
