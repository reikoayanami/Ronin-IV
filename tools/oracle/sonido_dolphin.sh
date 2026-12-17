#!/usr/bin/env bash
# RKO (22/11/26 20:15) — T8.18 (A): REFERENCIAS DE SONIDO de Dolphin. Ejecuta el T-DOL anclado (tdol_anclado.sh: alinear.hooks + semilla +
# mando anclado) con los ganchos de sonido (tools/tdol/sonido.hooks, formato SV1) en el nogui 2606 (dolphin_nogui.sh: perfil NUEVO
# dentro de la salida, HOME y XDG_* en build/oracle/, sin ventana, salida de audio «No Audio Output»: no suena nada) con el VOLCADO
# DE AUDIO de Dolphin (Dolphin.DSP.DumpAudio: AudioCommon.cpp StartAudioDump → Mixer::StartLogDSPAudio/StartLogDTKAudio): dos WAV,
# la DSP (lo que la AI DMA lee de la RAM, 32 kHz, sin volumen) y el DTK (el ADP decodificado, 48 kHz, ×(v + (v>>7))/256 del volumen
# del AI-stream), en Dump/Audio/<ID>_<fecha>_{dsp,dtk}dump.wav y, cada vez que cambia la frecuencia, un fichero más (…dump1.wav).
#
#   tools/oracle/sonido_dolphin.sh [--lle] [--seed 0xHEX] [--sin-sonido-hooks] VERSION GUION.pad|TABLA.bin SALIDA [opciones de dolphin_nogui.sh]
#     VERSION  G4NJDA | SG4JDA        SALIDA  carpeta NUEVA (no borra nada)
#     --lle-int  LLE con el intérprete de la DSP (más lento)
#     --lle    DSP en LLE (Dolphin.Core.DSPHLE=False, recompilador de la DSP; ROM libre del Sys de 2606) en vez de HLE
#     --seed   semilla (por defecto 0x00C0FFEE, la de T7.15-T7.22)
#     --sin-sonido-hooks   solo alinear.hooks (para medir lo que cuestan los ganchos de sonido)
#     opciones: las de dolphin_nogui.sh run (--frames N, --secs S…); por defecto --video OGL (las referencias desde T7.15) y
#              --frames 20000 --secs 900. Ejemplo: tools/aislar.sh -m 6G build/t818/slot.sh tools/oracle/sonido_dolphin.sh G4NJDA
#              tools/pad/ssim/combate_g4_efectos.pad build/t818/a/runs/combate_g4 --frames 12000
# Salida (SALIDA/):
#   dsp.wav, dtk.wav     los volcados de Dolphin juntados por frecuencia: SOLO el tramo a la frecuencia final (32 029 / 48 043 Hz
#                        reales; la cabecera de Dolphin dice 32028 / 48042, la parte entera de 108 MHz / divisor), cabecera arreglada;
#   wav.tsv              cada fichero de Dolphin: tipo, nombre, frecuencia de su cabecera, muestras, primera muestra acumulada
#                        (la muestra 0 de cada tipo es el arranque del sonido de Dolphin: los dos corren desde el arranque, con
#                        ceros mientras no hay DMA ni stream: DSP.cpp UpdateAudioDMA y DVDInterface.cpp DTKStreamingCallback);
#   sv1.txt              las líneas SV1 del log, en orden de escritura, REPARADAS (sonido_log.py); lock.txt, xfb.txt, frames_map.tsv;
#   anclas.txt/.tsv      como las de tdol_anclado.sh (desde el log reparado); log_reparado.txt; resumen.txt: receta, microcódigo de la DSP (CRC y cuál eligió el HLE), cuentas
#                        de eventos, códigos; run/ (la ejecución de dolphin_nogui.sh) y tdol/ (el T-DOL y la ISO reflink).
# Códigos: los de tdol_anclado.sh (0 bien, 1 uso/arranque, 2 accesos inválidos, 3 ANCLA-FALLO, 4 Dolphin muerto por una señal).
set -uo pipefail
ROOT=$(cd "$(dirname "$0")/../.." && pwd)
die() { echo "sonido_dolphin: $*" >&2; exit 1; }
lle=0 seed=0x00C0FFEE hooks=("$ROOT/tools/tdol/sonido.hooks")
while [[ $# -gt 0 ]]; do
    case $1 in
        --lle) lle=1; shift ;;
        --lle-int) lle=2; shift ;;   # RKO (22/11/26 20:50) — T8.18 (A): LLE con el intérprete de la DSP (Dolphin.DSP.EnableJIT=False)
        --seed) seed=${2:?}; shift 2 ;;
        --sin-sonido-hooks) hooks=(); shift ;;
        -*) die "opción desconocida: $1" ;;
        *) break ;;
    esac
done
[[ $# -ge 3 ]] || die "uso: $0 [--lle] [--seed 0xHEX] VERSION GUION.pad|TABLA.bin SALIDA [opciones de dolphin_nogui.sh]"
v=$1 g=$2 out=$3; shift 3
[[ -e $out ]] && die "$out ya existe (este guion no borra nada)"
mkdir -p "$out" && out=$(realpath "$out")
export TMPDIR=${TMPDIR:-$out/tmp}; mkdir -p "$TMPDIR"
case $g in
    *.pad) python3 -I "$ROOT/tools/pad/padgen.py" "$g" --anclada-bin "$out/tabla.bin" > "$out/padgen.txt" || die "padgen falló"
           cp "$g" "$out/guion.pad"; tab=$out/tabla.bin ;;
    *.bin) tab=$(realpath "$g") ;;
    *) die "GUION.pad o TABLA.bin" ;;
esac
# opciones por defecto (las del usuario van detrás y mandan: dolphin_nogui.sh se queda con la última)
opts=(--video OGL --frames 20000 --secs 900 --shots 1)   # --shots 1: sin él dolphin_nogui.sh guarda (y recomprime) TODAS las imágenes
dsp=(-C Dolphin.Core.DSPHLE=True)
[[ $lle -eq 1 ]] && dsp=(-C Dolphin.Core.DSPHLE=False -C Dolphin.DSP.EnableJIT=True)
[[ $lle -eq 2 ]] && dsp=(-C Dolphin.Core.DSPHLE=False -C Dolphin.DSP.EnableJIT=False)
hk=(); for h in "${hooks[@]}"; do hk+=(--hooks "$h"); done
"$ROOT/tools/oracle/tdol_anclado.sh" --seed "$seed" "${hk[@]}" "$v" "$tab" "$out/d" "${opts[@]}" \
    -C Dolphin.DSP.DumpAudio=True -C Dolphin.DSP.DumpAudioSilent=True "${dsp[@]}" \
    -C Graphics.Hacks.FastTextureSampling=False --log DSPHLE,DSPLLE,AUDIO,AUDIO_INTERFACE,DSPINTERFACE "$@" > "$out/tdol_anclado.out" 2>&1
rc=$?
tail -5 "$out/tdol_anclado.out"
# RKO (22/11/26 20:36) — T8.18 (A): el log, REPARADO (sonido_log.py: los OSReport de las interrupciones parten las líneas del hilo principal):
# sv1.txt, lock.txt, xfb.txt, anclas.txt/.tsv, frames_map.tsv y log_reparado.txt (lo que no se pudo reconstruir)
python3 -I "$ROOT/tools/oracle/sonido_log.py" "$out/d/run/osreport.log" "$out" > "$out/log.txt" 2>&1 || echo "!! sonido_log.py falló"
python3 -I "$ROOT/tools/oracle/sonido_wav.py" juntar "$out/d/run/user/Dump/Audio" "$out" > "$out/wav.txt" 2>&1 || echo "!! sonido_wav.py falló ($out/wav.txt)"
{
    echo "versión = $v"; echo "guion = $g"; echo "semilla = $seed"; echo "dsp = $(case $lle in 1) echo 'LLE (recompilador)' ;; 2) echo 'LLE (intérprete)' ;; *) echo HLE ;; esac)"
    echo "ganchos de sonido = ${hooks[*]:-ninguno}"; echo "opciones = ${opts[*]} $*"; echo "código = $rc"
    grep -a -h -m2 -E 'ucode chosen|Unknown ucode|forcing' "$out/d/run/user/Logs/dolphin.log" | sed 's/^[0-9:]* //; s/^/dsp_log = /'
    grep -a -E '^(estado|parada|segundos|osreport|líneas_xfb|accesos_inválidos) = ' "$out/d/run/run.txt"
    echo "anclas = $(tr '\n' ' ' < "$out/anclas.txt" 2>/dev/null)"
    echo "eventos SV1 = $(awk '{n[$2]++} END {for (k in n) printf "%s:%d ", k, n[k]}' "$out/sv1.txt")"
    cat "$out/wav.txt"
    echo "log = $(cat "$out/log.txt")"
} > "$out/resumen.txt"
cat "$out/resumen.txt"
exit $rc
