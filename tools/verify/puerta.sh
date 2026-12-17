#!/usr/bin/env bash
# RKO (06/11/26 21:17) — T7.18 (C): la puerta de imagen (ADR 006): captura el port en los estados del manifiesto (tools/verify/estados.tsv)
# y los juzga con tools/verify/puerta.py (B) frente a las referencias de Dolphin (REF/dolphin) y frente a las golden propias del port
# (REF/golden, regresiones en la misma máquina). Las referencias se hacen antes con tools/verify/referencias.sh.
# Uso: tools/verify/puerta.sh [-j N] [--sin-golden] [--sin-dolphin] [ESTADO|GUION …]
#   -j N           N guiones del port a la vez (por defecto 1; cada scon4-core con tools/aislar.sh -m 3G)
#   --sin-golden   solo frente a Dolphin          --sin-dolphin   solo frente a las golden
# Variables: REF (build/ref/imagen), BIN (build/port-linux-gcc-ventana/scon4-core), SAL (carpeta NUEVA de esta pasada; por defecto
#   REF/puerta/AAAAMMDD-HHMMSS), SEED, SCON4_IMAGEN_ENV y MANIFIESTO como referencias.sh.
# Salida: SAL/port/<estado>.png (+ indice.tsv y las ejecuciones en SAL/port/x/), SAL/dolphin.txt y SAL/golden.txt (informes de puerta.py),
#   SAL/resumen.txt. Códigos (los de ctest): 0 pasa; 1 algún estado no pasa o el port no llegó a capturarlo; 77 no se puede juzgar
#   (falta la ISO, el binario o las referencias de Dolphin).
set -uo pipefail
R=$(cd "$(dirname "$0")/../.." && pwd)
REF=${REF:-$R/build/ref/imagen}; BIN=${BIN:-$R/build/port-linux-gcc-ventana/scon4-core}
MAN=${MANIFIESTO:-$R/tools/verify/estados.tsv}
jobs=1 gold=1 dolf=1 sel=()
while [[ $# -gt 0 ]]; do
    case $1 in
        -j) jobs=${2:?}; shift 2 ;;
        --sin-golden) gold=0; shift ;;
        --sin-dolphin) dolf=0; shift ;;
        -h|--help) sed -n '2,13p' "$0"; exit 0 ;;
        -*) echo "puerta.sh: opción desconocida $1" >&2; exit 2 ;;
        *) sel+=("$1"); shift ;;
    esac
done
# los estados pedidos (un GUION = todos los suyos), ya expandidos para puerta.py
est=(); [[ ${#sel[@]} -gt 0 ]] && est=(--estados "$(python3 -I "$R/tools/verify/estados.py" --manifiesto "$MAN" guiones --estados "$(IFS=,; echo "${sel[*]}")" | cut -f5 | paste -sd,)")
# 77: sin binario, sin ISO o sin referencias no hay nada que juzgar
[[ -x $BIN ]] || { echo "puerta.sh: SALTA (77): falta $BIN (build con SCON4_VENTANA)"; exit 77; }
for iso in G4NJDA SG4JDA; do [[ -f $R/orig/$iso/$iso.iso ]] || { echo "puerta.sh: SALTA (77): falta orig/$iso/$iso.iso"; exit 77; }; done
if [[ $dolf == 1 ]] && ! compgen -G "$REF/dolphin/*.png" > /dev/null; then
    echo "puerta.sh: SALTA (77): no hay referencias de Dolphin en $REF/dolphin (tools/verify/referencias.sh --dolphin)"; exit 77
fi
[[ $gold == 1 ]] && ! compgen -G "$REF/golden/*.png" > /dev/null && { echo "puerta.sh: sin golden en $REF/golden: solo frente a Dolphin (tools/verify/referencias.sh --golden)"; gold=0; }
[[ $gold == 0 && $dolf == 0 ]] && { echo "puerta.sh: SALTA (77): nada que comparar"; exit 77; }
SAL=${SAL:-$REF/puerta/$(date +%Y%m%d-%H%M%S)}
[[ -e $SAL ]] && { echo "puerta.sh: $SAL ya existe (carpeta nueva por pasada)" >&2; exit 2; }
mkdir -p "$SAL"; SAL=$(realpath "$SAL")
t0=$SECONDS
echo "$(date '+%d/%m/%y %H:%M:%S') puerta.sh BIN=$BIN REF=$REF estados=${sel[*]:-todos} extra=${SCON4_IMAGEN_ENV:--}" > "$SAL/resumen.txt"

# 1. capturas del port (una pasada por guion; segunda si algún estado cayó en otra copia que la del manifiesto)
REF=$REF BIN=$BIN MANIFIESTO=$MAN "$R/tools/verify/referencias.sh" --capturas "$SAL/port" -j "$jobs" "${sel[@]}" > "$SAL/capturas.log" 2>&1
rcap=$?
tcap=$((SECONDS - t0))
[[ $rcap == 77 ]] && { cat "$SAL/capturas.log"; echo "puerta.sh: SALTA (77)"; exit 77; }
[[ $rcap != 0 ]] && { echo "puerta.sh: el port no llegó a todos los estados (rc=$rcap):"; grep -E 'FALTA|rc=|falló' "$SAL/capturas.log" | sed 's/^/  /'; }

# 2. el juicio (puerta.py de B): frente a Dolphin y frente a las golden
PY=("$R/tools/aislar.sh" -m 4G python3 -I "$R/tools/verify/puerta.py" --manifiesto "$MAN")
rd=0 rg=0
if [[ $dolf == 1 ]]; then
    "${PY[@]}" --ref "$REF/dolphin" --port "$SAL/port" "${est[@]}" > "$SAL/dolphin.txt" 2>&1; rd=$?
fi
if [[ $gold == 1 ]]; then
    "${PY[@]}" --modo golden --ref "$REF/golden" --port "$SAL/port" "${est[@]}" > "$SAL/golden.txt" 2>&1; rg=$?
fi
{
    echo "capturas: ${tcap} s (rc=$rcap); total $((SECONDS - t0)) s"
    [[ $dolf == 1 ]] && { echo "== frente a Dolphin (rc=$rd): $SAL/dolphin.txt"; cat "$SAL/dolphin.txt"; }
    [[ $gold == 1 ]] && { echo "== frente a las golden del port (rc=$rg): $SAL/golden.txt"; cat "$SAL/golden.txt"; }
} | tee -a "$SAL/resumen.txt"
# 77 de puerta.py (sin referencias para lo pedido) solo si no hay nada más que juzgar
r=0
for x in $rd $rg; do [[ $x == 1 || $x == 2 ]] && r=1; done
[[ $rcap != 0 ]] && r=1
if [[ $r == 0 && ( $rd == 77 || $dolf == 0 ) && ( $rg == 77 || $gold == 0 ) ]]; then echo "puerta.sh: SALTA (77)"; exit 77; fi
# RKO (06/11/26 22:50) — T7.18 (R): el AVISO de las PARECIDA de puerta.py (md5 distinto de la golden, dentro de la tolerancia), también aquí
av=""; [[ $gold == 1 ]] && grep -q '^AVISO' "$SAL/golden.txt" && av=" con AVISO: $(grep -cE '^\S+ +PARECIDA ' "$SAL/golden.txt") PARECIDA frente a las golden"
[[ $r == 0 ]] && echo "puerta.sh: PASA$av ($SAL)" || echo "puerta.sh: FALLA$av ($SAL)"
exit $r
