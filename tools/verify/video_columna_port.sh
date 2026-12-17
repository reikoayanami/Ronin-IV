#!/usr/bin/env bash
# RKO (23/11/26 21:38) — T8.24 (A): la columna del vídeo del PORT evento a evento, para compararla con Dolphin (tools/verify/video_columna.py).
# G4NJDA sin mando con SCON4_VIDEOS=1 SCON4_SONIDO=1 (sin sonido del host: SDL_AUDIO_DRIVER=dummy, SCON4_AUDIO_SDL=0) y SCON4_PAD_VIDEO=1, dos
# ejecuciones del mismo binario: (1) normal → SALIDA/normal.frames; (2) bajo gdb con tools/verify/video_columna_gdb.py → SALIDA/gdb.frames y
# SALIDA/eventos_gdb.txt (el hash de cada evento con el código de padr_video_hook). Comprueba que las dos columnas son byte a byte iguales (gdb
# no cambia nada) y deja SALIDA/eventos.tsv (video_columna.py port).
#   tools/verify/video_columna_port.sh SALIDA [FRAMES]     (FRAMES = SCON4_MAX_FRAMES, por defecto 5300: la escena 1 acaba en el 5107)
# Variables: BIN (build/port-linux-gcc/scon4-core: RelWithDebInfo, con símbolos), SLOT (el semáforo; por defecto build/t824/slot.sh).
# Cada ejecución con tools/aislar.sh -m 3G. Códigos: 0 bien; 1 algo no casa; 2 uso.
set -uo pipefail
R=$(cd "$(dirname "$0")/../.." && pwd)
BIN=${BIN:-$R/build/port-linux-gcc/scon4-core}; SLOT=${SLOT:-$R/build/t824/slot.sh}
[[ $# -ge 1 ]] || { echo "uso: $0 SALIDA [FRAMES]" >&2; exit 2; }
S=$1; fr=${2:-5300}
[[ -e $S ]] && { echo "$S ya existe (este guion no borra nada)" >&2; exit 2; }
mkdir -p "$S/datos" "$S/tmp" && S=$(realpath "$S")
: > "$S/entreno_vacio.ini"
corre() {   # corre NOMBRE [gdb]
    local n=$1 pre=()
    if [[ ${2:-} == gdb ]]; then
        { echo "set pagination off"; echo "set confirm off"; echo "set print thread-events off"
          echo "python exec(open('$R/tools/verify/video_columna_gdb.py').read())"
          echo "break *padr_video_hook"; echo "commands 1"; echo "silent"; echo "python vc_evento()"; echo "continue"; echo "end"
          echo "run"; echo "python vc_fin()"; echo "info inferiors"; } > "$S/video_columna.gdb"
        pre=(gdb -batch -x "$S/video_columna.gdb" --args)
    fi
    env -u SCON4_VISOR -u SCON4_VISOR_CAPTURAS -u SCON4_FRAMEDATA -u SCON4_VENTANA -u SCON4_GXFIFO_DFF -u SCON4_GXFIFO -u SCON4_GXFIFO_LOG \
        -u SCON4_GXFIFO_GXDEC -u SCON4_GXFIFO_LIMITE -u SCON4_PAD_FIFO -u SCON4_PAD_DUMP -u SCON4_PAD_LIVE -u SCON4_PAD_RECORD -u SCON4_PAD_REPLAY \
        -u SCON4_SEED -u SCON4_AURORA_BACKEND -u SCON4_VENTANA_CAPTURAS -u SCON4_VENTANA_TSV -u SCON4_MUSYX -u SCON4_TARJETA -u SCON4_AUDIO_WAV \
        -u SCON4_AUDIO_SIN_HUECO -u SCON4_AUDIO_BUFER -u SCON4_AUDIO_DIAG -u SCON4_DTK_TRAZA \
        SDL_AUDIO_DRIVER=dummy SCON4_AUDIO_SDL=0 SCON4_SONIDO=1 SCON4_VIDEOS=1 SCON4_PAD_VIDEO=1 TMPDIR="$S/tmp" VC_SALIDA="$S/eventos_gdb.txt" \
        SCON4_PAD_LOG="$S/$n.frames" SCON4_PAD_HEAP=1 SCON4_UNIMPL=tolerant SCON4_UNIMPL_MAX_CALLS=100000000 SCON4_MAX_FRAMES="$fr" \
        SCON4_UNIMPL_REPORT="$S/$n.unimpl.tsv" SCON4_VENTANA_DIR="$S/datos" SCON4_ENTRENO_INI="$S/entreno_vacio.ini" \
        "$SLOT" "$R/tools/aislar.sh" -m 3G bash -c "cd $R && exec setarch $(uname -m) -R timeout -k 5 3600 ${pre[*]} $BIN boot $R/orig/G4NJDA/G4NJDA.iso" \
        > "$S/$n.log" 2>&1
    echo $? > "$S/$n.rc"
}
corre normal & p1=$!
corre gdb gdb & p2=$!
wait $p1; wait $p2
r=0
echo "normal rc=$(cat "$S/normal.rc") gdb rc=$(cat "$S/gdb.rc") (4 = llegó a SCON4_MAX_FRAMES)"
if cmp -s "$S/normal.frames" "$S/gdb.frames"; then echo "columna: normal = bajo gdb, byte a byte"
else echo "columna: normal ≠ bajo gdb"; r=1; fi
echo "escenas: $(grep -a PAD-ESCENA "$S/normal.log" | tr '\n' ' ' | cut -c1-300)"
python3 -I "$R/tools/verify/video_columna.py" port "$S/eventos_gdb.txt" "$S/normal.frames" "$S" || r=1
exit $r
