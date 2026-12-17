#!/usr/bin/env bash
# RKO (23/11/26 21:34) — T8.24 (C): el FINAL DE LA HISTORIA en el port (G4NJDA, escena 1, SCON4_VIDEOS=1 + SCON4_SONIDO=1), con el gancho de gdb
# tools/verify/final_port.gdb (h4m_play(1,0,0) → h4m_play(2,0,1), la gemela de tools/tdol/final_patch.py en Dolphin): el juego entero sin mando
# (o con SCON4_PAD_REPLAY=TABLA anclada, para START), sin ventana visible ni sonido del host, con SCON4_PAD_LOG y la columna SCON4_PAD_VIDEO=1.
# Variantes: sin (BIN_SIN, sin ventana) y nulo/ven (BIN_VEN, --ventana OCULTA; con FIFO de GX como lockstep.sh). Copia de build/t823/b/esc1.sh.
#   tools/verify/final_port.sh SALIDA NOMBRE VARIANTE FRAMES [VAR=valor…]   → SALIDA/NOMBRE.{frames,log,unimpl.tsv,rc} (+ .fifo)
#   FIN_B = 0 (por defecto) | 1 (el b de story_ending; se cuelga en la escena 1)
#   BIN_SIN / BIN_VEN (por defecto build/port-linux-gcc{,-ventana}/scon4-core), SLOT (semáforo; por defecto el de build/t824), TOPE (s)
set -u
R=$(cd "$(dirname "$0")/../.." && pwd)
[[ $# -ge 4 ]] || { echo "uso: $0 SALIDA NOMBRE VARIANTE FRAMES [VAR=valor…]" >&2; exit 2; }
S=$1 n=$2 var=$3 fr=$4; shift 4
mkdir -p "$S/datos/$n" "$S/tmp"; S=$(realpath "$S"); o=$S/$n
[[ -e $o.log ]] && { echo "$o.log ya existe (este guion no borra nada)" >&2; exit 2; }
: > "$S/entreno_vacio.ini"
BIN_SIN=${BIN_SIN:-$R/build/port-linux-gcc/scon4-core}; BIN_VEN=${BIN_VEN:-$R/build/port-linux-gcc-ventana/scon4-core}
SLOT=${SLOT:-$R/build/t824/slot.sh}
args=() venv=() bin=$BIN_SIN
case $var in
    sin) ;;
    nulo|ven) bin=$BIN_VEN; args=(--ventana); venv=(SCON4_VENTANA_OCULTA=1 SCON4_AURORA_BACKEND=$([[ $var == nulo ]] && echo nulo || echo vulkan)) ;;
    *) echo "variante $var (sin | nulo | ven)" >&2; exit 2 ;;
esac
h4m=$(nm "$bin" | awk '$2 == "T" && $3 == "h4m_play" {print $1}')   # el FUERTE (el débil de fntable.c lo descarta el enlazador)
[[ -n $h4m ]] || { echo "sin h4m_play en $bin" >&2; exit 2; }
# RKO (23/11/26 21:42) — T8.24 (C): FIN_COLUMNA=1 añade el gdb de A (tools/verify/video_columna_gdb.py: el hash de CADA evento de la columna,
# sin cambiar la columna) → $o.eventos_gdb.txt; luego `video_columna.py port $o.eventos_gdb.txt $o.frames DIR`.
colx=() colenv=()
if [[ ${FIN_COLUMNA:-0} == 1 ]]; then
    { echo "python exec(open('$R/tools/verify/video_columna_gdb.py').read())"
      echo "break *padr_video_hook"; echo "commands"; echo "silent"; echo "python vc_evento()"; echo "continue"; echo "end"; } > "$o.columna.gdb"
    colx=(-x "$o.columna.gdb"); colenv=(VC_SALIDA="$o.eventos_gdb.txt")
fi
gx=(); [[ $var != sin ]] && gx=(SCON4_GXFIFO=bufer "SCON4_GXFIFO_LOG=$o.fifo" SCON4_GXFIFO_GXDEC=1 SCON4_PAD_FIFO=1)
env -u SCON4_VISOR -u SCON4_VISOR_CAPTURAS -u SCON4_FRAMEDATA -u SCON4_VENTANA -u SCON4_GXFIFO_DFF -u SCON4_GXFIFO -u SCON4_GXFIFO_LOG \
    -u SCON4_GXFIFO_GXDEC -u SCON4_GXFIFO_LIMITE -u SCON4_PAD_FIFO -u SCON4_PAD_DUMP -u SCON4_PAD_LIVE -u SCON4_PAD_RECORD -u SCON4_PAD_REPLAY \
    -u SCON4_SEED -u SCON4_AURORA_BACKEND -u SCON4_VENTANA_CAPTURAS -u SCON4_VENTANA_TSV -u SCON4_MUSYX -u SCON4_TARJETA -u SCON4_AUDIO_WAV \
    -u SCON4_AUDIO_SIN_HUECO -u SCON4_AUDIO_BUFER -u SCON4_AUDIO_DIAG -u SCON4_DTK_TRAZA \
    SDL_AUDIO_DRIVER=dummy SCON4_AUDIO_SDL=0 SCON4_SONIDO=1 SCON4_VIDEOS=1 SCON4_PAD_VIDEO=1 TMPDIR="$S/tmp" \
    SCON4_PAD_LOG="$o.frames" SCON4_PAD_HEAP=1 SCON4_UNIMPL=tolerant SCON4_UNIMPL_MAX_CALLS=100000000 SCON4_MAX_FRAMES="$fr" \
    SCON4_UNIMPL_REPORT="$o.unimpl.tsv" SCON4_VENTANA_DIR="$S/datos/$n" SCON4_ENTRENO_INI="$S/entreno_vacio.ini" "${gx[@]}" "${venv[@]}" "${colenv[@]}" "$@" \
    "$SLOT" "$R/tools/aislar.sh" -m 3G bash -c "cd $R && exec setarch $(uname -m) -R timeout -k 5 ${TOPE:-3600} gdb -q -batch -nx \
        -ex \"set \\\$h4m = 0x$h4m\" -ex \"set \\\$fin_b = ${FIN_B:-0}\" -ex \"set \\\$fin_col = ${FIN_COLUMNA:-0}\" ${colx[*]} -x $R/tools/verify/final_port.gdb --args $bin boot $R/orig/G4NJDA/G4NJDA.iso ${args[*]}" > "$o.log" 2>&1
rc=$?; echo $rc > "$o.rc"
echo "$n $var rc=$rc gancho=$(grep -ac GANCHO-FINAL "$o.log") escenas: $(grep -a PAD-ESCENA "$o.log" | tr '\n' ' ' | cut -c1-400)"
exit $rc
