#!/usr/bin/env bash
# RKO (06/11/26 21:16) — T7.18 (C): las referencias de imagen de la puerta (ADR 006; docs/f7/verificacion.md §2.4-§2.6) desde el manifiesto
# tools/verify/estados.tsv: Dolphin 2606 sin ventana con el mismo mando anclado y la misma semilla que el port, y las capturas del port.
# Uso: tools/verify/referencias.sh [--dolphin] [--golden] [--capturas DIR] [-j N] [ESTADO|GUION …]
#   --dolphin       REF/dolphin/<estado>.png: tools/oracle/tdol_anclado.sh (semilla SEED, tabla de padgen.py --anclada-bin) con Dolphin
#                   MANUAL: --video OGL -C Graphics.Hacks.FastTextureSampling=False (DisableCopyFilter por defecto, True); imagen del
#                   frame lógico ANCLA k + d + desfase
#   --golden        REF/golden/<estado>.png: las golden propias del port (BIN, escala 1, ventana OCULTA) para la puerta port frente a port
#   --capturas DIR  DIR/<estado>.png: capturas del port (BIN) sin tocar REF (lo usa puerta.sh)
#   (sin ninguna de las tres: --dolphin y --golden). Sin estados: los 64; un GUION = todos sus estados.
#   -j N            N guiones a la vez (por defecto 1; cada uno con tools/aislar.sh: scon4-core -m 3G, Dolphin -m 4G)
# Variables: REF (build/ref/imagen), BIN (build/port-linux-gcc-ventana/scon4-core), SEED (0x00C0FFEE), SCON4_IMAGEN_ENV («VAR=v …»:
#   variables extra para el port, p. ej. SCON4_VENTANA_ESCALA=2.1458), MANIFIESTO (tools/verify/estados.tsv).
# Idempotente y sin borrar nada: un estado con su PNG en REF ya no se repite; las ejecuciones quedan en REF/trabajo/{dol,port}/<guion>
# (y <guion>_2 si el frame lógico cayó en otra copia o imagen que la del manifiesto: segunda pasada con la lista buena) y se reutilizan.
# Para rehacerlas: otro REF (o mover la carpeta a mano). Cada PNG queda anotado en REF/{dolphin,golden}/indice.tsv (estado, guion, lado,
# frame lógico, copia o imagen, md5, ejecución) y la receta en REF/receta.txt. Las imágenes son datos del juego: NUNCA a git.
# Códigos: 0 bien; 1 alguna ejecución o estado falló; 2 uso; 77 falta la ISO, el binario o Dolphin.
set -uo pipefail
R=$(cd "$(dirname "$0")/../.." && pwd)
REF=${REF:-$R/build/ref/imagen}; BIN=${BIN:-$R/build/port-linux-gcc-ventana/scon4-core}; SEED=${SEED:-0x00C0FFEE}
MAN=${MANIFIESTO:-$R/tools/verify/estados.tsv}
EST=(python3 -I "$R/tools/verify/estados.py" --manifiesto "$MAN")
dol=0 gold=0 capdir="" jobs=1 sel=()
while [[ $# -gt 0 ]]; do
    case $1 in
        --dolphin) dol=1; shift ;;
        --golden) gold=1; shift ;;
        --capturas) capdir=${2:?}; shift 2 ;;
        -j) jobs=${2:?}; shift 2 ;;
        -h|--help) sed -n '2,22p' "$0"; exit 0 ;;
        -*) echo "referencias.sh: opción desconocida $1" >&2; exit 2 ;;
        *) sel+=("$1"); shift ;;
    esac
done
[[ $dol == 0 && $gold == 0 && -z $capdir ]] && dol=1 gold=1
filtro=(); [[ ${#sel[@]} -gt 0 ]] && filtro=(--estados "$(IFS=,; echo "${sel[*]}")")
mkdir -p "$REF/trabajo/tab" "$REF/trabajo/dol" "$REF/trabajo/port" "$REF/trabajo/datos"; REF=$(realpath "$REF")
[[ -n $capdir ]] && { mkdir -p "$capdir"; capdir=$(realpath "$capdir"); }

# ---------- una ejecución del port con capturas ----------
# port_run ISO TABLA SALIDA FRAMES LOTE → SALIDA/{pad.log,fifo.log,port.err,cap/,rc}; la carpeta de datos de aurora, nueva por ejecución
port_run() {
    local iso=$1 tab=$2 S=$3 fr=$4 lote=$5 xenv=()
    mkdir -p "$S/cap"
    # RKO (12/11/26 19:22) — T7.21b (R): con --ventana el port lee entreno.ini: uno vacío de esta ejecución (valores por defecto; SCON4_IMAGEN_ENV puede
    # poner otro), nunca el ~/.config/scon4/entreno.ini del usuario
    : > "$S/entreno_vacio.ini"
    read -ra xenv <<< "${SCON4_IMAGEN_ENV:-}"
    # RKO (23/11/26 21:43) — T8.24 (A): el entorno propio del guion, de su línea «# port-entorno: VAR=v …» (p. ej. los vídeos: SCON4_VIDEOS=1 SCON4_SONIDO=1
    # con el audio del host mudo); un guion sin esa línea, como siempre. Va antes de SCON4_IMAGEN_ENV (la de la orden manda).
    local genv=() gpad; gpad=$R/tools/pad/ssim/$(basename "$tab" .anc).pad
    [[ -f $gpad ]] && read -ra genv <<< "$(sed -n 's/^# *port-entorno: *//p' "$gpad" | head -1)"
    echo "$(date '+%d/%m/%y %H:%M:%S') port bin=$BIN iso=$iso tabla=$tab frames=$fr lote=$lote seed=$SEED guion=${genv[*]:--} extra=${SCON4_IMAGEN_ENV:-}" > "$S/run.txt"
    env -u SCON4_VISOR -u SCON4_VISOR_CAPTURAS -u SCON4_FRAMEDATA -u SCON4_VENTANA -u SCON4_GXFIFO_DFF -u SCON4_PAD_DUMP \
        -u SCON4_VENTANA_ESCALA -u SCON4_VENTANA_COPIAS -u SCON4_VENTANA_ANTIPARPADEO -u SCON4_PAD_RECORD \
        SCON4_PAD_LOG="$S/pad.log" SCON4_GXFIFO=bufer SCON4_GXFIFO_LOG="$S/fifo.log" SCON4_VENTANA_OCULTA=1 \
        SCON4_VENTANA_DIR="$S/datos" SCON4_UNIMPL=tolerant SCON4_UNIMPL_MAX_CALLS=100000000 SCON4_MAX_FRAMES="$fr" \
        SCON4_UNIMPL_REPORT="$S/unimpl.tsv" SCON4_PAD_REPLAY="$tab" SCON4_SEED="$SEED" \
        SCON4_VENTANA_CAPTURAS="$S/cap" SCON4_VENTANA_LOTE="$lote" SCON4_ENTRENO_INI="$S/entreno_vacio.ini" "${genv[@]}" "${xenv[@]}" \
        "$R/tools/aislar.sh" -m 3G bash -c "cd $R && exec setarch $(uname -m) -R timeout -k 5 1800 $BIN boot $R/orig/$iso/$iso.iso --ventana" \
        > "$S/port.out" 2> "$S/port.err"
    local rc=$?; echo $rc > "$S/rc"
    # 4 = llegó a SCON4_MAX_FRAMES (lo normal)
    [[ $rc == 0 || $rc == 4 ]] || { echo "referencias.sh: el port acabó con rc=$rc ($S/port.err)" >&2; return 1; }
}

# ---------- una ejecución de Dolphin (manual) ----------
dol_run() {
    local iso=$1 g=$2 S=$3 fd=$4 shots=$5
    "$R/tools/aislar.sh" -m 4G "$R/tools/oracle/tdol_anclado.sh" --seed "$SEED" "$iso" "$REF/trabajo/tab/$g.bin" "$S" \
        --frames "$fd" --shots "$shots" --video OGL -C Graphics.Hacks.FastTextureSampling=False > "$S.out" 2>&1
    local rc=$?
    [[ $rc == 0 ]] || { echo "referencias.sh: Dolphin acabó con rc=$rc ($S.out)" >&2; return 1; }
}

tabla() {   # padgen del guion (la .anc para el port, la .bin para el T-DOL): siempre se regeneran (son baratas y deterministas)
    local g=$1
    python3 -I "$R/tools/pad/padgen.py" "$R/tools/pad/ssim/$g.pad" --anclada > "$REF/trabajo/tab/$g.anc.$$" &&
        mv "$REF/trabajo/tab/$g.anc.$$" "$REF/trabajo/tab/$g.anc" &&
        python3 -I "$R/tools/pad/padgen.py" "$R/tools/pad/ssim/$g.pad" --anclada-bin "$REF/trabajo/tab/$g.bin.$$" > /dev/null &&
        mv "$REF/trabajo/tab/$g.bin.$$" "$REF/trabajo/tab/$g.bin"
}

# faltan GUION DIR ESTADOS → los estados del guion sin DIR/<estado>.png
faltan() {
    local g=$1 dir=$2 e out=()
    for e in ${3//,/ }; do [[ -f $dir/$e.png ]] || out+=("$e"); done
    (IFS=,; echo "${out[*]}")
}

# un guion de punta a punta en un lado: LADO = dol | port; DEST = carpeta de los <estado>.png; RUNS = carpeta de las ejecuciones
uno() {
    local lado=$1 g=$2 iso=$3 fp=$4 fd=$5 ests=$6 dest=$7 runs=$8 ind=$9
    local pend; pend=$(faltan "$g" "$dest" "$ests")
    [[ -z $pend ]] && { echo "$g ($lado): hecho"; return 0; }
    local lista; lista=$("${EST[@]}" lista "$g" "$lado" --estados "$pend")
    local pasada run out rc
    for pasada in 1 2; do
        run=$runs/$g; [[ $pasada == 2 ]] && run=$runs/${g}_2
        if [[ ! -d $run ]]; then
            local t0=$SECONDS
            if [[ $lado == dol ]]; then dol_run "$iso" "$g" "$run" "$fd" "$lista" || return 1
            else port_run "$iso" "$REF/trabajo/tab/$g.anc" "$run" "$fp" "$lista" || return 1; fi
            echo "$g ($lado, pasada $pasada): $((SECONDS - t0)) s"
        fi
        if [[ $lado == dol ]]; then out=$("${EST[@]}" recoge "$g" --dol "$run" --dest "$dest" --estados "$pend" --indice "$ind")
        else out=$("${EST[@]}" recoge "$g" --port "$run" --dest "$dest" --estados "$pend" --indice "$ind"); fi
        rc=$?
        [[ $rc == 0 ]] && { echo "$g ($lado): ${pend//,/ } ✓"; return 0; }
        [[ $rc != 3 ]] && { echo "$out"; return 1; }
        echo "$out" | grep '^FALTA' | sed "s/^/$g ($lado, pasada $pasada): /"
        lista=$(echo "$out" | sed -n 's/^LISTA //p')
        [[ -z $lista ]] && return 1
    done
    return 1
}

# ---------- comprobaciones (77 = no se puede) ----------
for iso in G4NJDA SG4JDA; do
    "${EST[@]}" guiones "${filtro[@]}" | cut -f2 | grep -qx $iso || continue
    [[ -f $R/orig/$iso/$iso.iso ]] || { echo "referencias.sh: falta orig/$iso/$iso.iso" >&2; exit 77; }
done
if [[ $gold == 1 || -n $capdir ]]; then [[ -x $BIN ]] || { echo "referencias.sh: falta $BIN (build con ventana)" >&2; exit 77; }; fi
if [[ $dol == 1 ]]; then "$R/tools/oracle/dolphin_nogui.sh" version > /dev/null 2>&1 || { echo "referencias.sh: falta Dolphin 2606 (tools/oracle/dolphin_nogui.sh setup)" >&2; exit 77; }; fi
"${EST[@]}" comprueba > /dev/null || { "${EST[@]}" comprueba >&2; exit 2; }
{ echo "$(date '+%d/%m/%y %H:%M:%S') referencias.sh dolphin=$dol golden=$gold capturas=${capdir:--} estados=${sel[*]:-todos}"
  echo "  manifiesto $MAN (md5 $(md5sum < "$MAN" | cut -c1-32)); BIN $BIN; SEED $SEED; extra ${SCON4_IMAGEN_ENV:--}"
  [[ $dol == 1 ]] && echo "  $("$R/tools/oracle/dolphin_nogui.sh" version 2>&1 | grep -E '^(versión|sha256)' | tr '\n' ' ')· tdol_anclado.sh --video OGL -C Graphics.Hacks.FastTextureSampling=False"
} >> "$REF/receta.txt"

trabajo() {  # trabajo GUION ISO FP FD ESTADOS: todo lo pedido de un guion (para -j, en paralelo por guion)
    local g=$1 iso=$2 fp=$3 fd=$4 ests=$5 r=0
    tabla "$g" || { echo "$g: padgen falló" >&2; return 1; }
    if [[ $dol == 1 ]]; then mkdir -p "$REF/dolphin"; uno dol "$g" "$iso" "$fp" "$fd" "$ests" "$REF/dolphin" "$REF/trabajo/dol" "$REF/dolphin/indice.tsv" || r=1; fi
    if [[ $gold == 1 ]]; then mkdir -p "$REF/golden"; uno port "$g" "$iso" "$fp" "$fd" "$ests" "$REF/golden" "$REF/trabajo/port" "$REF/golden/indice.tsv" || r=1; fi
    if [[ -n $capdir ]]; then mkdir -p "$capdir/x"; uno port "$g" "$iso" "$fp" "$fd" "$ests" "$capdir" "$capdir/x" "$capdir/indice.tsv" || r=1; fi
    return $r
}

t0=$SECONDS; fallos=0; pids=()
while IFS=$'\t' read -r g iso fp fd ests; do
    trabajo "$g" "$iso" "$fp" "$fd" "$ests" &
    pids+=($!)
    while [[ ${#pids[@]} -ge $jobs ]]; do
        wait "${pids[0]}" || fallos=$((fallos + 1)); pids=("${pids[@]:1}")
    done
done < <("${EST[@]}" guiones "${filtro[@]}")
for p in "${pids[@]}"; do wait "$p" || fallos=$((fallos + 1)); done
echo "referencias.sh: $((SECONDS - t0)) s, $fallos guiones con fallos"
[[ $fallos == 0 ]]
