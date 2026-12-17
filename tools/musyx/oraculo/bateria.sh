#!/usr/bin/env bash
# RKO (18/11/26 23:33) — T8.10 (A): pasado de build/t89/c/ a tools/musyx/oraculo/: semáforo en $SLOT, mfin.so compilado en SALIDA, --ref por defecto
# build/t89/c/ref (la referencia «asm entero» de T8.9, que no se mueve hasta T8.15) y --lista para el informe de compara.py.
# RKO (19/11/26 16:13) — T8.14 (orq): referencia por defecto build/musyx_ref_t814 (--asm del árbol completo de T8.14, dos pasadas iguales): con el sonido
# encendido el juego arranca en estéreo (SRAM como Dolphin, sndOutputMode(1)) y la de T8.13 (mono) difiere desde el frame 1 (docs/f8/musyx.md §8).
# RKO (19/11/26 11:28) — T8.13 (orq): referencia por defecto build/musyx_ref (--asm del árbol de T8.13, dos pasadas iguales). La de T8.9 llevaba dentro el
# efecto de dos stubs UNIMPL (DCFlushRangeNoSync/DCStoreRangeNoSync) llamados desde la interrupción: la guarda seq_handler_check de os/seqtrace.c
# restauraba el SP de un manejador de SCON4 y el montón cambiaba 8 frames en sg4_vscom y sg4_entreno (docs/f8/musyx.md §7).
# RKO (18/11/26 20:44) — T8.9 (C): la batería de MusyX (escenarios.tsv) con un scon4-core dado y SCON4_SONIDO=1 (hasta T8.14, también SCON4_MUSYX=c), y su comparación
# con la referencia (MusyX ENTERO desde el asm en el árbol híbrido: build/t89/c/ref, dos pasadas iguales).
# Uso: [SLOT=build/t810/slot.sh] bateria.sh [--hib] [--asm] [--solo n1,n2] [--ref DIR] [--lista TSV]… BINARIO SALIDA
#   BINARIO  un scon4-core: el normal (lo sin C se queda en stub: solo sirve cuando todo el camino tenga C) o, con --hib, el híbrido
#            (DESTINO/build/port-linux-gcc/scon4-core de hibconstruir.sh)
#   SALIDA   carpeta nueva o vacía, dentro de build/ (no en build/t89/)
#   --hib    modo híbrido (SCON4_HYBRID=1): lo que tiene C, en C; lo demás de MusyX, su asm interpretado. Informe .hyb.tsv
#   --asm    además HYB_MUSYX_ASM=1: MusyX ENTERO desde el asm aunque tenga C (es como se hizo la referencia)
#   --solo   solo esos escenarios;  --ref DIR compara con DIR (--ref - = no comparar; por defecto build/musyx_ref_t814)
#   --lista  lista de funciones (formato build/t8*/orq/lista_*.tsv) para avisar de las que quedan en stub o interpretadas (por defecto, todas)
#   SLOT     guion semáforo para cada scon4-core (sin poner, sin semáforo; hasta 3 a la vez de todos modos)
# Por escenario: <n>.frames (SCON4_PAD_LOG con el hash de .data..bss y del montón en CADA frame), <n>.log, <n>.res (lo determinista del log:
# PAD-ESCENA, SEED, el tope y MUSYX-FIN: FNV de la ARAM de MusyX, su .bss/.sbss/.sdata y el estado de la DSP virtual, de mfin.so en
# LD_PRELOAD), <n>.unimpl.tsv. Al final, compara.py: IGUAL/DISTINTO por escenario con el primer frame y la columna. Sin ventana ni sonido
# (SDL_AUDIO_DRIVER=dummy, sin SCON4_TARJETA, SCON4_ENTRENO_INI vacío). Sale con 0 si todo es IGUAL, 1 si algo difiere, 2 si hay un error.
# RKO (19/11/26 15:50) — T8.14 (D): SCON4_MUSYX ya no existe (el sonido encendido es el C de MusyX): la batería va solo con SCON4_SONIDO=1 (y
# quita SCON4_MUSYX del entorno). Desde T8.14 el sonido encendido arranca en ESTÉREO (la SRAM de Dolphin): build/musyx_ref es de antes.
# RKO (19/11/26 17:25) — T8.15 (C): --escenarios TSV (otra lista con la forma de escenarios.tsv) y --amplia (= --escenarios escenarios_amplia.tsv, 30
# escenarios: los 11 + 19 de los 75 de T5.80, y --ref por defecto build/musyx_ref_t815). Sin ellas, lo de siempre: los 11 y build/musyx_ref_t814.
#   --escenarios TSV  la lista de escenarios (por defecto escenarios.tsv de esta carpeta; compara.py usa la misma)
#   --amplia          la batería ampliada de T8.15 (escenarios_amplia.tsv) con su referencia build/musyx_ref_t815 (un --ref explícito manda)
set -u
R=$(git -C "$(dirname "$0")" rev-parse --show-toplevel); T=$R/tools/musyx/oraculo
hib=0; asm=0; solo=""; REF=""; listas=(); ESC=$T/escenarios.tsv; amplia=0
while [[ $# -gt 2 ]]; do
    case $1 in
        --hib) hib=1; shift ;;
        --asm) hib=1; asm=1; shift ;;
        --solo) solo=,$2,; shift 2 ;;
        --ref) REF=$2; shift 2 ;;
        --lista) listas+=(--lista "$(cd $R && realpath "$2")"); shift 2 ;;
        --escenarios) ESC=$(cd $R && realpath "$2"); shift 2 ;;
        --amplia) amplia=1; ESC=$T/escenarios_amplia.tsv; shift ;;
        *) echo "opción desconocida: $1" >&2; exit 2 ;;
    esac
done
[[ $# -eq 2 ]] || { sed -n '5,15p' "$0"; exit 2; }
[[ -n $REF ]] || { [[ $amplia == 1 ]] && REF=$R/build/musyx_ref_t815 || REF=$R/build/musyx_ref_t814; }
[[ -f $ESC ]] || { echo "no existe la lista de escenarios: $ESC" >&2; exit 2; }
BIN=$(cd $R && realpath "$1"); O=$(cd $R && realpath -m "$2")
[[ $REF == - ]] || REF=$(cd $R && realpath "$REF")
[[ -x $BIN ]] || { echo "no es ejecutable: $BIN" >&2; exit 2; }
case $O in $R/build/t89|$R/build/t89/*) echo "build/t89/ es de solo lectura" >&2; exit 2 ;; $R/build/?*) ;; *) echo "la salida va dentro de build/" >&2; exit 2 ;; esac
slot=()
if [[ -n ${SLOT:-} ]]; then
    case $SLOT in /*) slot=("$SLOT") ;; *) slot=("$R/$SLOT") ;; esac
    [[ -x ${slot[0]} ]] || { echo "SLOT no es ejecutable: ${slot[0]}" >&2; exit 2; }
fi
mkdir -p "$O/tab" "$O/tmp"
export TMPDIR=$O/tmp
gcc -O2 -shared -fPIC -o "$O/mfin.so" "$T/mfin.c" -ldl || { echo "mfin.so no compila" >&2; exit 2; }
: > "$O/entreno_vacio.ini"
echo "binario $BIN hib=$hib asm=$asm escenarios $ESC" > "$O/BINARIO"
uno() {
    local n=$1 iso=$2 tabla=$3 fr=$4 ex=() tab
    [[ $hib == 1 ]] && ex+=(SCON4_HYBRID=1 SCON4_HYBRID_REPORT=$O/$n.hyb.tsv)
    [[ $asm == 1 ]] && ex+=(HYB_MUSYX_ASM=1)
    if [[ $tabla == t580 ]]; then
        tab=$R/build/t580/rev/esc/$n/real.tsv
    else
        tab=$O/tab/$n.txt
        python3 $R/tools/pad/padgen.py $R/tools/pad/$tabla.pad --anclada > $tab || { echo "$n: padgen falla"; return; }
    fi
    (cd $R && "${slot[@]}" $R/tools/aislar.sh -m 3G env -u SCON4_VISOR -u SCON4_VENTANA -u SCON4_TARJETA -u SCON4_GXFIFO -u SCON4_PAD_RECORD \
        -u SCON4_SEED -u SCON4_AUDIO_WAV -u SCON4_AUDIO_SDL -u HYB_MUSYX_ASM -u SCON4_HYBRID -u SCON4_MUSYX TMPDIR=$O/tmp SDL_AUDIO_DRIVER=dummy SCON4_SONIDO=1 \
        SCON4_PAD_REPLAY=$tab SCON4_PAD_LOG=$O/$n.frames SCON4_PAD_HEAP=1 SCON4_UNIMPL=tolerant SCON4_UNIMPL_MAX_CALLS=100000000 \
        SCON4_UNIMPL_REPORT=$O/$n.unimpl.tsv SCON4_MAX_FRAMES=$fr SCON4_ENTRENO_INI=$O/entreno_vacio.ini LD_PRELOAD=$O/mfin.so "${ex[@]}" \
        nice -n 10 setarch "$(uname -m)" -R timeout -k 5 3000 $BIN boot orig/$iso/$iso.iso > $O/$n.log 2>&1)
    local rc=$?
    { grep -E '^(PAD-ESCENA|SEED|MUSYX-FIN|scon4: tope|HYB-FALLO|HYB-ASSERT|scon4: dsp)' $O/$n.log; echo "rc=$rc"; } > $O/$n.res
    echo "$n rc=$rc $(grep -c . $O/$n.frames 2>/dev/null) frames"
}
pids=()
while IFS=$'\t' read -r n iso tabla fr _; do
    [[ -z $n || $n == \#* ]] && continue
    [[ -n $solo && $solo != *,$n,* ]] && continue
    uno "$n" "$iso" "$tabla" "$fr" &
    pids+=($!)
    while [[ $(jobs -rp | wc -l) -ge 3 ]]; do wait -n; done
done < "$ESC"
for p in "${pids[@]}"; do wait $p; done
[[ $REF == - ]] && exit 0
python3 $T/compara.py "$REF" "$O" --escenarios "$ESC" ${solo:+--solo "$solo"} "${listas[@]}" | tee "$O/compara.txt"
exit ${PIPESTATUS[0]}
