#!/usr/bin/env bash
# RKO (23/10/26 16:21) — T7.4: ¿ve SDL los mandos que se conectan con el port en marcha? Un mando falso de uinput
# (uifake.c, VID:PID 1209:5c04) aparece, se va y vuelve mientras `scon4-mando ver` mira. Con SDL 3.4.18 hace falta
# SDL_PumpEvents (entrada_sdl_bombear); sin él, 0 altas. Necesita escribir en /dev/uinput (la regla de Steam lo da al
# usuario de la sesión). Todo queda en build/mando-conexion/. Uso: tools/mando/conexion.sh [BIN_DIR]
set -u
raiz=$(cd "$(dirname "$0")/../.." && pwd)
bin=${1:-$raiz/build/port-linux-gcc}
out=$raiz/build/mando-conexion
mkdir -p "$out"
[ -w /dev/uinput ] || { echo "conexion.sh: sin permiso de escritura en /dev/uinput"; exit 2; }
gcc -O1 -Wall -o "$out/uifake" "$raiz/tools/mando/uifake.c" || exit 2
(sleep 0.5; "$out/uifake" 1 4 6 9) 2> "$out/uifake.log" &
"$bin/scon4-mando" ver 11 > "$out/ver.log" 2>&1
wait
altas=$(grep -c '] + «scon4 mando uinput»' "$out/ver.log")
bajas=$(grep -c '] - «scon4 mando uinput»' "$out/ver.log")
pulsa=$(grep -c '«scon4 mando uinput»: b0 ' "$out/ver.log")
echo "conexion.sh: altas $altas, bajas $bajas, pulsaciones de A $pulsa (se esperan 2, 2 y 2)"
[ "$altas" = 2 ] && [ "$bajas" = 2 ] && [ "$pulsa" = 2 ]
