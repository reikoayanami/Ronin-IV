#!/usr/bin/env bash
# RKO (18/11/26 23:33) — T8.10 (A): pasado de build/t89/c/ a tools/musyx/oraculo/: DESTINO obligatorio y libre dentro de build/, semáforo en $SLOT.
# RKO (18/11/26 20:39) — T8.9 (C): el árbol híbrido privado de MusyX: el árbol de TRABAJO (con lo que haya sin commit) + tools/pad/hibrido.patch +
# hibrido_scon4.diff + hib_parches.py/hib_prep.py (de esta carpeta), y su scon4-core (preset linux-gcc). Incremental: se prepara en DESTINO.src y
# se copia a DESTINO solo lo que cambia de contenido (rsync -c), así ninja rehace solo eso. Un cerrojo por destino.
# Uso: [SLOT=build/t810/slot.sh] hibconstruir.sh DESTINO      (DESTINO dentro de build/, p. ej. build/t810/a/hib)
#   SLOT  guion semáforo para la compilación (ruta absoluta o relativa al repo; sin poner, sin semáforo)
# Binario: DESTINO/build/port-linux-gcc/scon4-core (SCON4_HYBRID=1; con HYB_MUSYX_ASM=1, MusyX entero desde el asm).
set -u
R=$(git -C "$(dirname "$0")" rev-parse --show-toplevel); T=$R/tools/musyx/oraculo
[[ $# -eq 1 ]] || { sed -n '3,8p' "$0"; exit 2; }
H=$(cd $R && realpath -m "$1"); S=$H.src; B=$H/build/port-linux-gcc
case $H in $R/build/?*) ;; *) echo "DESTINO dentro de build/" >&2; exit 2 ;; esac
case $H in $R/build/t89|$R/build/t89/*) echo "build/t89/ es de solo lectura (la referencia del oráculo)" >&2; exit 2 ;; esac
slot=()
if [[ -n ${SLOT:-} ]]; then
    case $SLOT in /*) slot=("$SLOT") ;; *) slot=("$R/$SLOT") ;; esac
    [[ -x ${slot[0]} ]] || { echo "SLOT no es ejecutable: ${slot[0]}" >&2; exit 2; }
fi
L=$H.log.d; mkdir -p $S $H $L $H.tmp
export TMPDIR=$H.tmp
exec {cerrojo}>$H.lock; flock $cerrojo
for d in config include libs port src tests tools; do
    rsync -rlc --no-times --exclude 'build/' $R/$d/ $S/$d/ || { echo "rsync falla en $d"; exit 1; }
done
python3 $T/hib_parches.py $S $R/tools/pad/hibrido.patch $R/tools/pad/hibrido_scon4.diff > $L/patch.log 2>&1 || { echo "parches: $L/patch.log"; exit 1; }
python3 $T/hib_prep.py $S >> $L/patch.log 2>&1 || { echo "hib_prep: $L/patch.log"; exit 1; }
# T8.10 (A): pasos más del híbrido, cada uno en su fichero de esta carpeta (hib_pila.py, de B: los argumentos en la pila del puente asm↔C)
for x in $T/hib_pila.py; do
    [[ -f $x ]] || continue
    python3 $x $S >> $L/patch.log 2>&1 || { echo "$(basename $x): $L/patch.log"; exit 1; }
done
for d in config include libs port src tests tools; do
    rsync -rlc --no-times $S/$d/ $H/$d/ || { echo "rsync falla en $d"; exit 1; }
done
[[ -e $H/orig ]] || ln -s $R/orig $H/orig
[[ -e $H/dumps ]] || ln -s $R/dumps $H/dumps
if [[ ! -f $B/build.ninja ]]; then
    (cd $H/port && $R/tools/aislar.sh -m 4G cmake --preset linux-gcc -B $B > $L/cfg.log 2>&1) || { echo "configurar falla: $L/cfg.log"; exit 1; }
fi
"${slot[@]}" $R/tools/aislar.sh -m 8G cmake --build $B -j6 --target scon4-core > $L/build.log 2>&1 || { echo "build falla: $L/build.log"; exit 1; }
echo "build ok: $B/scon4-core"
