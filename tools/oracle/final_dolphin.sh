#!/usr/bin/env bash
# RKO (23/11/26 21:33) — T8.24 (C): el FINAL DE LA HISTORIA (ending.h4m con h4m_play(2,0,1), la llamada de story_ending) en Dolphin nogui 2606, en la escena 1
# de G4NJDA: el T-DOL de tools/hookpatch.py (alinear.hooks —XFB y LOCK— y tools/tdol/video.hooks —tiempos «VID …»—, o solo alinear con
# --solo-alinear), con --hash la 2.ª pasada tools/tdol/video_patch.py (hash de los planos por fotograma decodificado, «HVQ …»), y SIEMPRE al
# final tools/tdol/final_patch.py (h4m_play(1,0,0) → h4m_play(2,0,1): la vía 1 de build/t824/AVISOS.md). Con --tabla, el mando anclado
# (padgen.py --anclada-bin) y la semilla, como tools/oracle/tdol_anclado.sh. Copia de la estructura de video_dolphin.sh (T8.19 D), que no se toca.
#   (--columna, RKO 23/11/26 21:42 — T8.24 (C): la columna del vídeo con la 2.ª pasada de A, tools/tdol/video_hash.py, sin video.hooks;
#    eventos.tsv con tools/verify/video_columna.py dolphin; VC_SOLO=F|A como en video_columna.sh: solo uno de los dos ganchos)
#   (--b 1 = el b de story_ending: en la escena 1 se cuelga, igual que en el port; por defecto 0: ver final_patch.py)
#   tools/oracle/final_dolphin.sh [--b 0|1] [--hash | --columna] [--solo-alinear] [--sin-lock | --sin-alinear] [--hooks F]… [--tabla T.bin [--seed 0xHEX]] SALIDA [opciones de dolphin_nogui.sh run]
#     por defecto --video OGL --frames 7000 --secs 1200 --shots 1 (las del usuario van detrás y mandan)
# Salida: tdol/, run/ (perfil NUEVO dentro de SALIDA; HOME/XDG en build/oracle/ como dolphin_nogui.sh), vid.txt (VID/HVQ reparadas),
# anclas.txt (con --tabla), resumen.txt. Códigos: los de dolphin_nogui.sh (0, 1, 2, 4).
set -uo pipefail
ROOT=$(cd "$(dirname "$0")/../.." && pwd)
die() { echo "final_dolphin: $*" >&2; exit 1; }
hash=0 vhooks=1 lock=1 tab="" seed="" extra=() fb=0 col=0
while [[ $# -gt 0 ]]; do
    case $1 in
        --hash) hash=1; shift ;;
        --solo-alinear) vhooks=0; shift ;;
        --sin-lock) lock=0; shift ;;
        --sin-alinear) lock=-1; shift ;;
        --hooks) extra+=(--hooks "$(realpath "${2:?}")"); shift 2 ;;
        --tabla) tab=$(realpath "${2:?}"); shift 2 ;;
        --seed) seed=${2:?}; shift 2 ;;
        --b) fb=${2:?}; shift 2 ;;
        --columna) col=1; vhooks=0; shift ;;
        -*) die "opción desconocida: $1" ;;
        *) break ;;
    esac
done
[[ $# -ge 1 ]] || die "uso: $0 [--hash] [--solo-alinear] [--hooks F] [--tabla T.bin [--seed 0xHEX]] SALIDA [opciones de dolphin_nogui.sh run]"
out=$1; shift
[[ -e $out ]] && die "$out ya existe (este guion no borra nada)"
[[ -z $tab || -f $tab ]] || die "no existe $tab"
[[ -z $seed || $seed =~ ^0x[0-9A-Fa-f]{1,8}$ ]] || die "--seed 0xHEX"
mkdir -p "$out/tdol" && out=$(realpath "$out")
export TMPDIR=${TMPDIR:-$out/tmp}; mkdir -p "$TMPDIR"
hk=(--hooks "$ROOT/tools/tdol/alinear.hooks")
if [[ $lock -eq 0 ]]; then
    grep -v '^HSD_PadRenewCopyStatus=LOCK' "$ROOT/tools/tdol/alinear.hooks" > "$out/tdol/alinear.hooks"
    hk=(--hooks "$out/tdol/alinear.hooks")
fi
[[ $lock -lt 0 ]] && hk=()   # --sin-alinear: sin XFB ni LOCK (la UART pierde menos líneas VHA: aviso de A)
[[ $vhooks -eq 1 ]] && hk+=(--hooks "$ROOT/tools/tdol/video.hooks")
pad=()
[[ -n $tab ]] && pad=("seed_random@seed${seed:+=$seed}" "HSD_PadRenewMasterStatus@pad_replay=$tab")
python3 -I "$ROOT/tools/hookpatch.py" --version G4NJDA --out "$out/tdol/h.dol" --patch-ini "$out/tdol/G4NJDA.ini" "${hk[@]}" "${extra[@]}" \
    "${pad[@]}" > "$out/tdol/hookpatch.txt" || die "hookpatch falló"
dol=$out/tdol/h.dol
[[ $hash -eq 1 && $col -eq 1 ]] && die "--hash y --columna no van juntos (dos secciones detrás de la de hookpatch)"
if [[ $col -eq 1 ]]; then
    python3 -I "$ROOT/tools/tdol/video_hash.py" --dol "$dol" --out "$out/tdol/hc.dol" ${VC_SOLO:+--solo $VC_SOLO} >> "$out/tdol/hookpatch.txt" || die "video_hash falló"
    dol=$out/tdol/hc.dol
fi
if [[ $hash -eq 1 ]]; then
    python3 -I "$ROOT/tools/tdol/video_patch.py" --dol "$dol" --out "$out/tdol/hv.dol" >> "$out/tdol/hookpatch.txt" || die "video_patch falló"
    dol=$out/tdol/hv.dol
fi
python3 -I "$ROOT/tools/tdol/final_patch.py" --dol "$dol" --out "$out/tdol/main.dol" --b "$fb" >> "$out/tdol/hookpatch.txt" || die "final_patch falló"
base=$ROOT/build/oracle/base/G4NJDA.iso
[[ -f $base ]] || die "falta la copia base $base (la hace tdol_anclado.sh)"
python3 -I "$ROOT/tools/tdol/mkiso.py" --version G4NJDA --fuente "$base" --dol "$out/tdol/main.dol" --out "$out/tdol/tdol.iso" > "$out/tdol/mkiso.txt" \
    || die "mkiso falló"
ini=(); [[ -f $out/tdol/G4NJDA.ini ]] && ini=(--ini "$out/tdol/G4NJDA.ini")
"$ROOT/tools/oracle/dolphin_nogui.sh" run "${ini[@]}" --video OGL --frames 7000 --secs 1200 --shots 1 "$@" "$out/tdol/tdol.iso" "$out/run" \
    > "$out/dolphin_nogui.out" 2>&1
rc=$?
if [[ $col -eq 1 ]]; then
    python3 -I "$ROOT/tools/verify/video_columna.py" dolphin "$out/run/osreport.log" "$out" > "$out/log.txt" 2>&1 || echo "!! video_columna.py falló"
else
    python3 -I "$ROOT/tools/oracle/video_log.py" "$out/run/osreport.log" "$out" > "$out/log.txt" 2>&1 || echo "!! video_log.py falló"
fi
tr -d '\r' < "$out/run/osreport.log" |
    grep -aoE '(SEED 0x[0-9A-Fa-f]+|ANCLA(-SALTADA|-FALLO)? [0-9]+( f=[0-9]+ escena=-?[0-9]+ modo=-?[0-9]+)?)$' > "$out/anclas.txt"
{ echo "b = $fb"; echo "columna = $col"; echo "hash = $hash"; echo "ganchos de vídeo = $vhooks"; echo "tabla = ${tab:-ninguna}"; echo "semilla = ${seed:-la de Dolphin}"
  echo "opciones = $*"; echo "código = $rc"
  grep -a -E '^(estado|parada|segundos|osreport|líneas_xfb|accesos_inválidos) = ' "$out/run/run.txt"; cat "$out/log.txt"; } > "$out/resumen.txt"
cat "$out/resumen.txt"
exit $rc
