#!/usr/bin/env bash
# RKO (23/11/26 21:37) — T8.24 (A): la COLUMNA DEL VÍDEO (SCON4_PAD_VIDEO) en Dolphin: G4NJDA sin mando, escena 1 (los tres vídeos de la intro).
# Monta un T-DOL (tools/hookpatch.py con tools/tdol/alinear.hooks —XFB y LOCK— y la 2.ª pasada tools/tdol/video_hash.py: FNV-1a 64 de las
# teselas de cada fotograma mostrado y de cada búfer de AI DMA del vídeo, «VHF …»/«VHA …»), lo mete en una copia reflink de la ISO
# (tools/tdol/mkiso.py) y lo ejecuta en el nogui 2606 (tools/oracle/dolphin_nogui.sh: perfil NUEVO dentro de SALIDA, sin ventana, «No Audio
# Output», sin mando, tarjeta raw nueva). Después cose el log (las interrupciones parten líneas) y deja los eventos en orden:
#   tools/oracle/video_columna.sh SALIDA [opciones de dolphin_nogui.sh run]   (por defecto --video OGL --frames 5400 --secs 1500 --shots 1)
# Salida: SALIDA/tdol/ (DOL, ISO), SALIDA/run/ (dolphin_nogui.sh), SALIDA/eventos.tsv (tools/verify/video_columna.py dolphin), resumen.txt.
# VC_SIN_ALINEAR=1: sin alinear.hooks (sin LOCK ni XFB: menos líneas que una interrupción pueda partir; frames_map vacío).
# VC_SOLO=F|A: solo uno de los dos ganchos (diagnóstico: lo que cuesta cada uno). Lanzar con tools/aislar.sh -m 6G y el semáforo del tramo. Códigos: los de dolphin_nogui.sh (0 bien, 1 uso/arranque, 2 accesos inválidos,
# 4 Dolphin muerto por una señal) y 5 si el log no se pudo leer.
set -uo pipefail
ROOT=$(cd "$(dirname "$0")/../.." && pwd)
die() { echo "video_columna: $*" >&2; exit 1; }
[[ $# -ge 1 ]] || die "uso: $0 SALIDA [opciones de dolphin_nogui.sh run]"
out=$1; shift
[[ -e $out ]] && die "$out ya existe (este guion no borra nada)"
mkdir -p "$out/tdol" && out=$(realpath "$out")
export TMPDIR=${TMPDIR:-$out/tmp}; mkdir -p "$TMPDIR"
hk=(--hooks "$ROOT/tools/tdol/alinear.hooks"); [[ ${VC_SIN_ALINEAR:-0} == 1 ]] && hk=()
python3 -I "$ROOT/tools/hookpatch.py" --version G4NJDA --out "$out/tdol/h.dol" "${hk[@]}" \
    > "$out/tdol/hookpatch.txt" || die "hookpatch falló"
python3 -I "$ROOT/tools/tdol/video_hash.py" --dol "$out/tdol/h.dol" --out "$out/tdol/main.dol" ${VC_SOLO:+--solo $VC_SOLO} >> "$out/tdol/hookpatch.txt" \
    || die "video_hash falló"
base=$ROOT/build/oracle/base/G4NJDA.iso
[[ -f $base ]] || die "falta la copia base $base (la hace tdol_anclado.sh)"
python3 -I "$ROOT/tools/tdol/mkiso.py" --version G4NJDA --fuente "$base" --dol "$out/tdol/main.dol" --out "$out/tdol/tdol.iso" \
    > "$out/tdol/mkiso.txt" || die "mkiso falló"
"$ROOT/tools/oracle/dolphin_nogui.sh" run --video OGL --frames 5400 --secs 1500 --shots 1 "$@" "$out/tdol/tdol.iso" "$out/run" \
    > "$out/dolphin_nogui.out" 2>&1
rc=$?
python3 -I "$ROOT/tools/verify/video_columna.py" dolphin "$out/run/osreport.log" "$out" > "$out/log.txt" 2>&1 || { echo "!! video_columna.py falló"; [[ $rc == 0 ]] && rc=5; }
{ echo "opciones = $*"; echo "código = $rc"
  grep -a -E '^(estado|parada|segundos|osreport|líneas_xfb|accesos_inválidos) = ' "$out/run/run.txt"; cat "$out/log.txt"; } > "$out/resumen.txt"
cat "$out/resumen.txt"
exit $rc
