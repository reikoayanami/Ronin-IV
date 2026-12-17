#!/usr/bin/env bash
# RKO (05/11/26 14:45) — T7.13 (B): oráculo de imagen de hsdview (el spike de ADR 006; docs/f7/imagen.md §4.2): las capturas de
# hsdview sin ventana visible frente al FIFO Player de Dolphin 2606 con el .dff de la MISMA ejecución (el lado del juego lo graba
# con --dff), y la FIFO de cada frame frente a la de hsdv-volcar (sin ventana, sin aurora) con las mismas órdenes.
#
#   tools/oracle/hsdv_oraculo.sh ISO SALIDA [--lote L] [ÓRDENES…]
#     ISO       G4NJDA | SG4JDA (orig/V/V.iso) o una ruta
#     SALIDA    carpeta NUEVA (el guion no borra nada)
#     --lote L  frames del modelo que se comparan (como hsdview --lote: desde el primer frame que dibuja el modelo, tras la
#               inicialización de main; «0,30,60» o «0-120/30»; por defecto 0,30,60,90)
#     ÓRDENES   van tal cual a hsdview y a hsdv-volcar: --modelo N, --anim A, --velocidad V, --giro G, --inclinacion I,
#               --distancia D, --cambio F:K=V…
# Pasos (cada orden pesada con tools/aislar.sh):
#   1. hsdview ISO --oculta --lote L --capturas SALIDA/hsdview --dff SALIDA/hsdview.dff --fifo-log SALIDA/hsdview.fifo ÓRDENES
#      (EFB de aurora a 1×: 640×480, como el XFB que vuelca Dolphin);
#   2. si hay hsdv-volcar (y no hay --cambio, que es solo de hsdview), con las mismas órdenes y tantos frames como hsdview →
#      SALIDA/volcar.dff y SALIDA/volcar.fifo (su --log: «n bytes hash errores»); la FIFO por frame (las 3 primeras columnas, sin
#      las líneas #) y los dos .dff tienen que ser idénticos (ventana oculta frente a sin aurora). ÓRDENES lleva --modelo N;
#   3. dolphin_nogui.sh run --dff-frames L' SALIDA/hsdview.dff SALIDA/dolphin, con L' = los frames del .dff que son los de L: el
#      frame k del .dff es el HsdvFrame n = k + D, y D (0 si el .dff graba también el frame 0 de hsdview, 1 si ese frame es su
#      estado inicial) sale de comparar el número de frames de la cabecera del .dff con los que dibujó hsdview;
#   4. SALIDA/hsdview-dff/: copias de las capturas con el número del .dff (hsdview_f<n−D>.png), y tools/oracle/img_cmp.py
#      SALIDA/dolphin SALIDA/hsdview-dff --salida SALIDA/cmp (SSIM y PSNR por frame y por zonas; SALIDA/cmp/informe.tsv).
# Variables: HSDVIEW (por defecto build/port-linux-gcc-ventana/src/gfx/hsdview), HSDV_VOLCAR (por defecto
#   build/port-linux-gcc/src/hsdview/hsdv-volcar; «-» = sin el paso 2), HSDV_DATOS (carpeta de datos de aurora; por defecto
#   build/oracle/hsdview-datos: la caché de sombreadores se reutiliza entre ejecuciones).
# Códigos: 0 bien; 1 uso o un paso que falla; 3 la FIFO o el .dff de hsdview y de hsdv-volcar difieren.
# Ejemplo: tools/oracle/hsdv_oraculo.sh SG4JDA build/t713/b/orc/ita --modelo 2 --anim 0 --giro 30 --lote 1-91/30
set -uo pipefail
ROOT=$(cd "$(dirname "$0")/../.." && pwd)
AISLAR=$ROOT/tools/aislar.sh
HSDVIEW=${HSDVIEW:-$ROOT/build/port-linux-gcc-ventana/src/gfx/hsdview}
# RKO (05/11/26 16:48) — T7.13 (R): hsdv-volcar sale en src/hsdview de la build (no en su raíz); y si no está, el guion para en
# vez de saltarse el paso 2 en silencio (con «-» se lo salta a propósito)
HSDV_VOLCAR=${HSDV_VOLCAR:-$ROOT/build/port-linux-gcc/src/hsdview/hsdv-volcar}
DATOS=${HSDV_DATOS:-$ROOT/build/oracle/hsdview-datos}

die() { echo "hsdv_oraculo: $*" >&2; exit 1; }
[[ $# -ge 2 ]] || { sed -n '6,13p' "$0" >&2; exit 1; }
ISO=$1 SAL=$2
shift 2
case $ISO in G4NJDA | SG4JDA) ISO=$ROOT/orig/$ISO/$ISO.iso ;; esac
[[ -f $ISO ]] || die "no existe la ISO $ISO"
[[ -e $SAL ]] && die "$SAL ya existe (tiene que ser nueva)"
[[ -x $HSDVIEW ]] || die "no está hsdview ($HSDVIEW): compila el preset linux-gcc-ventana"
[[ $HSDV_VOLCAR == - || -x $HSDV_VOLCAR ]] || die "no está hsdv-volcar ($HSDV_VOLCAR): compila el preset linux-gcc o pon HSDV_VOLCAR=-"
LOTE=0,30,60,90
ORD=()
while [[ $# -gt 0 ]]; do
    case $1 in
        --lote) LOTE=${2:?--lote pide un valor}; shift 2 ;;
        --oculta | --capturas | --dff | --fifo-log | --datos | --frames | --escala | --base)
            die "$1 lo pone el guion" ;;
        *) ORD+=("$1"); shift ;;
    esac
done
# los frames del juego del lote, separados por comas, y el último (Python sin entorno ni carpeta de trabajo: -I)
read -r L_N ULTIMO < <(python3 -I -c '
import sys
s = set()
for it in filter(None, sys.argv[1].split(",")):
    r, _, p = it.partition("/"); a, _, b = r.partition("-")
    a = int(a); b = int(b) if b else a
    s.update(range(a, b + 1, int(p) if p else 1))
if not s or min(s) < 0: sys.exit(1)
print(",".join(map(str, sorted(s))), max(s))' "$LOTE") || die "--lote $LOTE mal escrito"
SAL=$(realpath -m "$SAL")
mkdir -p "$SAL"
echo "hsdv_oraculo: $(date '+%d/%m/%y %H:%M') ISO $ISO, lote $LOTE, órdenes: ${ORD[*]:-(ninguna)}" | tee "$SAL/run.txt"

# 1. hsdview sin ventana visible
"$AISLAR" -m 6G "$HSDVIEW" "$ISO" --oculta --lote "$LOTE" --capturas "$SAL/hsdview" --dff "$SAL/hsdview.dff" \
    --fifo-log "$SAL/hsdview.fifo" --datos "$DATOS" "${ORD[@]}" > "$SAL/hsdview.out" 2> "$SAL/hsdview.err"
rc=$?
echo "1. hsdview rc=$rc: $(grep -m1 -E 'frames en' "$SAL/hsdview.out")" | tee -a "$SAL/run.txt"
grep -E 'errores de gxdec|capturas:|aurora:' "$SAL/hsdview.out" | sed 's/^/   /' | tee -a "$SAL/run.txt"
[[ $rc == 0 && -s $SAL/hsdview.dff ]] || die "hsdview falla (rc=$rc): $SAL/hsdview.err"

# frames de la cabecera del .dff (u32 en +68, en el orden de bytes de la firma) frente a los que dibujó hsdview (--fifo-log)
NDFF=$(python3 -I -c '
import struct, sys
d = open(sys.argv[1], "rb").read(72)
e = "<" if struct.unpack_from("<I", d, 0)[0] == 0x0D01F1F0 else ">"
print(struct.unpack_from(e + "I", d, 68)[0])' "$SAL/hsdview.dff") || die "no leo la cabecera de $SAL/hsdview.dff"
NH=$(( $(grep -v '^#' "$SAL/hsdview.fifo" | tail -1 | cut -d' ' -f1) + 1 ))
if [[ $NDFF == "$NH" ]]; then D=0; elif [[ $NDFF == $((NH - 1)) ]]; then D=1
else die "el .dff tiene $NDFF frames y hsdview dibujó $NH: no sé alinearlos"; fi
# los frames del .dff: los de las capturas (llevan HsdvFrame.n) menos D
L_DFF=$(ls "$SAL/hsdview" | sed -n 's/^hsdview_f0*\([0-9][0-9]*\)\.png$/\1/p' | sort -n |
    awk -v d=$D '$1 >= d { printf "%s%d", s, $1 - d; s = "," }')
[[ -n $L_DFF ]] || die "ningún frame del lote está en el .dff (D = $D)"
echo "   hsdview: $NH frames (el modelo desde n = $(grep -o 'n = [0-9]*' "$SAL/hsdview.out" | head -1 | cut -d' ' -f3)); .dff: $NDFF frames; frame k del .dff = HsdvFrame n = k + $D; frames del .dff comparados: $L_DFF" | tee -a "$SAL/run.txt"

# 2. hsdv-volcar con las mismas órdenes
dif=0
if [[ " ${ORD[*]} " == *" --cambio "* ]]; then
    echo "2. con --cambio (solo de hsdview) no se compara con hsdv-volcar" | tee -a "$SAL/run.txt"
elif [[ $HSDV_VOLCAR != - && -x $HSDV_VOLCAR ]]; then
    "$AISLAR" -m 3G "$HSDV_VOLCAR" "$ISO" --frames $((ULTIMO + 1)) --dff "$SAL/volcar.dff" --log "$SAL/volcar.fifo" \
        "${ORD[@]}" > "$SAL/volcar.out" 2> "$SAL/volcar.err"
    rc=$?
    a=$(grep -v '^#' "$SAL/hsdview.fifo" | wc -l)
    if [[ $rc != 0 ]]; then
        echo "2. hsdv-volcar rc=$rc ($SAL/volcar.err)" | tee -a "$SAL/run.txt"; dif=1
    elif diff -q <(grep -v '^#' "$SAL/hsdview.fifo") <(grep -v '^#' "$SAL/volcar.fifo" | cut -d' ' -f1-3) > /dev/null; then
        echo "2. FIFO por frame: hsdview = hsdv-volcar en los $a frames" | tee -a "$SAL/run.txt"
    else
        echo "2. FIFO por frame: DISTINTA (primeras diferencias):" | tee -a "$SAL/run.txt"
        diff <(grep -v '^#' "$SAL/hsdview.fifo") <(grep -v '^#' "$SAL/volcar.fifo" | cut -d' ' -f1-3) | head -6 | tee -a "$SAL/run.txt"
        dif=1
    fi
    if [[ $rc == 0 ]]; then
        if cmp -s "$SAL/hsdview.dff" "$SAL/volcar.dff"; then echo "   .dff idénticos ($(stat -c %s "$SAL/hsdview.dff") B)" | tee -a "$SAL/run.txt"
        else echo "   .dff DISTINTOS: $(cmp "$SAL/hsdview.dff" "$SAL/volcar.dff" 2>&1 | head -1)" | tee -a "$SAL/run.txt"; dif=1; fi
    fi
else
    echo "2. sin hsdv-volcar ($HSDV_VOLCAR): no se compara la FIFO" | tee -a "$SAL/run.txt"
fi

# 3. Dolphin con el .dff de hsdview
"$AISLAR" -m 4G "$ROOT/tools/oracle/dolphin_nogui.sh" run --dff-frames "$L_DFF" "$SAL/hsdview.dff" "$SAL/dolphin" > "$SAL/dolphin.txt" 2>&1
rc=$?
echo "3. Dolphin rc=$rc: $(ls "$SAL/dolphin/frames" 2>/dev/null | wc -l) imágenes" | tee -a "$SAL/run.txt"
[[ $rc == 0 ]] || die "Dolphin falla: $SAL/dolphin.txt"

# 4. capturas con el número del .dff y comparación
mkdir -p "$SAL/hsdview-dff"
for f in "$SAL"/hsdview/hsdview_f*.png; do
    n=$(basename "$f" .png); n=$((10#${n##*_f}))
    [[ $n -ge $D ]] && cp "$f" "$SAL/hsdview-dff/$(printf 'hsdview_f%03d.png' $((n - D)))"
done
"$AISLAR" -m 4G python3 "$ROOT/tools/oracle/img_cmp.py" "$SAL/dolphin" "$SAL/hsdview-dff" --salida "$SAL/cmp" > "$SAL/img_cmp.txt" 2>&1
rc=$?
echo "4. img_cmp rc=$rc (A = Dolphin, B = hsdview; frames del .dff):" | tee -a "$SAL/run.txt"
sed -n '2,$p' "$SAL/img_cmp.txt" | sed 's/^/   /' | tee -a "$SAL/run.txt"
[[ $rc == 0 ]] || exit 1
[[ $dif == 0 ]] || exit 3
exit 0
