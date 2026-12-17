#!/usr/bin/env bash
# RKO (18/11/26 23:34) — T8.10 (A): pasado de build/t89/c/ a tools/musyx/oraculo/: semáforo en $SLOT; SALIDA dentro de build/.
# RKO (18/11/26 21:16) — T8.9 (C): con SCON4_SONIDO=1 y SIN SCON4_MUSYX, un binario frente a otro (p. ej. el de HEAD compilado aparte) en unos
# escenarios de T5.80: SCON4_PAD_LOG (hash de .data..bss y del montón por frame) y el log de escenas, iguales.
# Uso: [SLOT=build/t810/slot.sh] sonido_sin_musyx.sh BIN_A BIN_B SALIDA n1 n2 …
# RKO (19/11/26 15:50) — T8.14 (D): sin el interruptor, «SCON4_SONIDO=1 sin SCON4_MUSYX» YA ES el C de MusyX: el guion sigue sirviendo para comparar
# dos binarios con el sonido encendido (p. ej. dos pasadas, o un árbol frente a otro), pero ya no es «encendido con los shims».
set -u
R=$(git -C "$(dirname "$0")" rev-parse --show-toplevel)
[[ $# -ge 4 ]] || { sed -n '3,5p' "$0"; exit 2; }
A=$(cd $R && realpath "$1"); B=$(cd $R && realpath "$2"); O=$(cd $R && realpath -m "$3"); shift 3
case $O in $R/build/t89|$R/build/t89/*) echo "build/t89/ es de solo lectura" >&2; exit 2 ;; $R/build/?*) ;; *) echo "la salida va dentro de build/" >&2; exit 2 ;; esac
slot=()
if [[ -n ${SLOT:-} ]]; then
    case $SLOT in /*) slot=("$SLOT") ;; *) slot=("$R/$SLOT") ;; esac
fi
mkdir -p $O/tmp; : > $O/entreno_vacio.ini
uno() {
    local n=$1 lado=$2 bin=$3 iso=G4NJDA fr
    case $n in sg4_*|*_sg4) iso=SG4JDA ;; esac
    fr=$(awk -v n=$n '$1==n{print $3}' $R/build/t580/rev/lote_real.txt)
    (cd $R && "${slot[@]}" $R/tools/aislar.sh -m 3G env -u SCON4_MUSYX -u SCON4_TARJETA -u SCON4_VENTANA -u SCON4_HYBRID TMPDIR=$O/tmp \
        SDL_AUDIO_DRIVER=dummy SCON4_SONIDO=1 SCON4_PAD_REPLAY=$R/build/t580/rev/esc/$n/real.tsv SCON4_PAD_LOG=$O/$n.$lado.frames SCON4_PAD_HEAP=1 \
        SCON4_UNIMPL=tolerant SCON4_UNIMPL_MAX_CALLS=100000000 SCON4_UNIMPL_REPORT=$O/$n.$lado.unimpl.tsv SCON4_MAX_FRAMES=$fr \
        SCON4_ENTRENO_INI=$O/entreno_vacio.ini setarch "$(uname -m)" -R timeout -k 5 3000 $bin boot orig/$iso/$iso.iso > $O/$n.$lado.log 2>&1)
}
for n in "$@"; do uno $n a $A & pa=$!; uno $n b $B & pb=$!; wait $pa $pb; done
mal=0
for n in "$@"; do
    if cmp -s $O/$n.a.frames $O/$n.b.frames && diff -q <(grep PAD-ESCENA $O/$n.a.log) <(grep PAD-ESCENA $O/$n.b.log) > /dev/null; then
        echo "$n: IGUAL ($(grep -c . $O/$n.a.frames) frames)"
    else
        echo "$n: DISTINTO"; mal=1
    fi
done
exit $mal
