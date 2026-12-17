#!/usr/bin/env bash
# RKO (22/11/26 23:42) — T8.19 (D): oráculo del VÍDEO HVQM4 en Dolphin (G4NJDA sin mando: la escena 1 pasa los tres vídeos de la intro). Monta un
# T-DOL (tools/hookpatch.py con tools/tdol/alinear.hooks —XFB y LOCK, los de siempre— y, salvo --solo-alinear, tools/tdol/video.hooks:
# tiempos «VID …») y, con --hash, la 2.ª pasada tools/tdol/video_patch.py (hash FNV-1a de los planos Y/U/V tras cada HVQM4DecodeIpic/
# Ppic: «HVQ …»); lo mete en una copia reflink de la ISO (tools/tdol/mkiso.py) y lo ejecuta en el nogui 2606 (dolphin_nogui.sh: perfil
# NUEVO dentro de SALIDA, HOME/XDG en build/oracle/, sin ventana, «No Audio Output», sin mando, tarjeta raw nueva). Sin semilla forzada
# ni tabla de mando (sin mando no hacen falta). Después repara el log (las interrupciones parten líneas: tools/oracle/video_log.py).
#   tools/oracle/video_dolphin.sh [--hash [--ending]] [--solo-alinear] SALIDA [opciones de dolphin_nogui.sh run]
#     por defecto --video OGL --frames 6000 --secs 900 --shots 1 (las del usuario van detrás y mandan)
#     --sin-lock  sin la línea LOCK por frame (otro reparto de las líneas de la UART: las que se pierden son deterministas)
#     --ending  (con --hash; pone --solo-alinear) la escena 1 decodifica ending.h4m en vez de la apertura (video_patch.py --ending)
# Ejemplo: tools/aislar.sh -m 6G build/t819/slot.sh tools/oracle/video_dolphin.sh --hash build/t819/d/runs/h1
# Salida: tdol/ (DOL e ISO), run/ (dolphin_nogui.sh), vid.txt (líneas VID y HVQ reparadas, en orden), lock.txt, xfb.txt, log.txt.
# Códigos: los de dolphin_nogui.sh (0 bien, 1 uso/arranque, 2 accesos inválidos, 4 Dolphin muerto por una señal).
set -uo pipefail
ROOT=$(cd "$(dirname "$0")/../.." && pwd)
die() { echo "video_dolphin: $*" >&2; exit 1; }
hash=0 vhooks=1 ending=() lock=1
while [[ $# -gt 0 ]]; do
    case $1 in
        --hash) hash=1; shift ;;
        --solo-alinear) vhooks=0; shift ;;
        --sin-lock) lock=0; shift ;;
        --ending) ending=(--ending); vhooks=0; shift ;;
        -*) die "opción desconocida: $1" ;;
        *) break ;;
    esac
done
[[ $# -ge 1 ]] || die "uso: $0 [--hash] [--solo-alinear] SALIDA [opciones de dolphin_nogui.sh run]"
out=$1; shift
[[ -e $out ]] && die "$out ya existe (este guion no borra nada)"
mkdir -p "$out/tdol" && out=$(realpath "$out")
export TMPDIR=${TMPDIR:-$out/tmp}; mkdir -p "$TMPDIR"
hk=(--hooks "$ROOT/tools/tdol/alinear.hooks")
if [[ $lock -eq 0 ]]; then
    grep -v '^HSD_PadRenewCopyStatus=LOCK' "$ROOT/tools/tdol/alinear.hooks" > "$out/tdol/alinear.hooks"
    hk=(--hooks "$out/tdol/alinear.hooks")
fi
[[ $vhooks -eq 1 ]] && hk+=(--hooks "$ROOT/tools/tdol/video.hooks")
python3 -I "$ROOT/tools/hookpatch.py" --version G4NJDA --out "$out/tdol/h.dol" "${hk[@]}" > "$out/tdol/hookpatch.txt" || die "hookpatch falló"
dol=$out/tdol/h.dol
if [[ $hash -eq 1 ]]; then
    python3 -I "$ROOT/tools/tdol/video_patch.py" --dol "$dol" --out "$out/tdol/main.dol" "${ending[@]}" >> "$out/tdol/hookpatch.txt" || die "video_patch falló"
    dol=$out/tdol/main.dol
fi
base=$ROOT/build/oracle/base/G4NJDA.iso
[[ -f $base ]] || die "falta la copia base $base (la hace tdol_anclado.sh)"
python3 -I "$ROOT/tools/tdol/mkiso.py" --version G4NJDA --fuente "$base" --dol "$dol" --out "$out/tdol/tdol.iso" > "$out/tdol/mkiso.txt" \
    || die "mkiso falló"
"$ROOT/tools/oracle/dolphin_nogui.sh" run --video OGL --frames 6000 --secs 900 --shots 1 "$@" "$out/tdol/tdol.iso" "$out/run" \
    > "$out/dolphin_nogui.out" 2>&1
rc=$?
python3 -I "$ROOT/tools/oracle/video_log.py" "$out/run/osreport.log" "$out" > "$out/log.txt" 2>&1 || echo "!! video_log.py falló"
{ echo "hash = $hash"; echo "ganchos de vídeo = $vhooks"; echo "opciones = $*"; echo "código = $rc"
  grep -a -E '^(estado|parada|segundos|osreport|líneas_xfb|accesos_inválidos) = ' "$out/run/run.txt"; cat "$out/log.txt"; } > "$out/resumen.txt"
cat "$out/resumen.txt"
exit $rc
