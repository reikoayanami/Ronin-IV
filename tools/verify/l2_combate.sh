#!/usr/bin/env bash
# RKO (12/11/26 22:10) — T7.22 (B): --resembrar con tools/verify/l2_azar_gdb.py (modo ancla), --resembrar-frame (port_rf), --dol DIR y el veredicto de la comparación más alineada.
# RKO (12/11/26 21:34) — T7.22 (B): lanzador del L2 de combate (docs/f7/verificacion.md §4.1, D7): el port y Dolphin con el MISMO guion anclado,
# la MISMA semilla y, en Dolphin, los ganchos de lectura de los luchadores; volcados con las columnas de SCON4_FRAMEDATA, comparación
# por frame relativo al ancla «libres» (tools/verify/l2_combate.py comparar) y las tablas de frame data de los dos lados
# (tools/framedata/framedata.py + l2_combate.py tablas).
# Uso: tools/verify/l2_combate.sh [opciones] VERSION GUION.pad SALIDA
#   VERSION  G4NJDA | SG4JDA      GUION  anclado (tools/pad/l2/*.pad: l2_pad.py)      SALIDA  carpeta NUEVA (no se borra nada)
#   --lados L        port,dol (por defecto) | port,port (dos veces el port: determinismo y prueba del comparador) | port
#   --original P     el guion SIN anclas del que sale GUION (fd_pj.py/fd_sg4.py del mismo personaje) también en el port; su ancla es
#                    «l2_combate.py libres» (la primera fila libre + 1) y se compara con el anclado (¿el mismo combate?)
#   --resembrar      además, el port bajo gdb con el AZAR de Dolphin en el ancla «libres» (port_rs, tools/verify/l2_azar_gdb.py modo
#                    «ancla»): al entrar en gos_framedata_frame del primer frame con la palabra 0x80243A20 a 1 (el mismo punto y frame
#                    en que se dispara el ancla) escribe HSD_Rand (0x80276EF8) y get_random (0x80277030) con los de la línea LOCK de ese
#                    frame en Dolphin. Las cargas de Dolphin consumen azar (docs/oracles.md), y sin esto el combate se separa en el
#                    primer get_random de un script (Ino G4: rel 7943, la técnica final). Con --original, lo mismo con el azar del
#                    original en su frame L (port_ro: prueba de que el azar es la única diferencia entre el original y el anclado).
#   --resembrar-frame  además, port_rf: el azar de Dolphin en TODOS los frames desde el ancla (modo «frame»). Las partículas de un
#                    efecto que arranca durante la carga de los luchadores (antes del ancla) consumen HSD_Rand en frames distintos en
#                    los dos lados y la cámara de los agarres sale de HSD_Rand (T7.22): así solo se compara la lógica del combate.
#                    El veredicto (código de salida) es el de la comparación más alineada: port_rf, si no port_rs, si no port; y con
#                    --original, port_ro si se hizo, si no port. Las demás son informativas (resumen.txt).
#   --dol DIR        no ejecuta Dolphin: usa la ejecución de DIR (la carpeta dol/ de otra salida de l2_combate.sh con el mismo guion)
#   --frames N       tope de frames lógicos del port (por defecto: 6000 + el último frame del guion tras su última ancla + 300)
#   --dol-frames N   tope de imágenes de Dolphin (por defecto: frames del port + 6000 en G4NJDA, + 1500 en SG4JDA: vídeos y cargas)
#   --secs S         tope de tiempo real de Dolphin (1800)
#   --hooks F        ganchos de lectura de los luchadores (por defecto tools/tdol/fd_geo.hooks, de A: con cajas y esferas, +12 %;
#                    tools/tdol/fd.hooks sin ellas, +5 %)
#   --campos C       campos del L2 (l2_combate.py --campos; «l2» por defecto)
# Variables: BIN (build/port-linux-gcc/scon4-core), SEED (0x00C0FFEE), SLOT (build/t722/slot.sh; vacío = sin semáforo), FD_TDOL
#   (conversor del log de Dolphin, de A: «fd_tdol.py --version V LOG -o TSV»; por defecto tools/tdol/fd_tdol.py), CMP_OPTS (más
#   opciones para l2_combate.py comparar, p. ej. «--desfase auto»). Además del veredicto con --campos, cada par se compara con
#   «--campos todos» (l2todos_<a>_<b>.txt: todas las columnas, cajas y esferas incluidas; informativo). DESDE (−1): primer frame
#   relativo que se compara: la fila del frame del ancla «libres» (antes, la carga de los luchadores, que en Dolphin dura más).
# Cada ejecución pesada va con tools/aislar.sh (port -m 3G, Dolphin -m 4G, Python -m 4G) dentro del semáforo. Dolphin sin ventana
# (tdol_anclado.sh → dolphin_nogui.sh, perfil aislado, --video OGL, solo la imagen 1 en disco).
# Salida: SALIDA/{port,port2,port_rs,orig,orig_rs}/ (fd.tsv, err, rc, tabla.tsv), SALIDA/dol/ (tdol_anclado.sh), SALIDA/dol/fd.tsv,
#   SALIDA/l2_<a>_<b>.{txt,json} y SALIDA/tablas_<a>_<b>.txt; SALIDA/resumen.txt junta los RESULTADO.
# Códigos: 0 todo IGUAL; 1 algo DISTINTO; 2 uso; 3 una ejecución falló; 77 falta el binario, la ISO o el conversor.
set -uo pipefail
R=$(cd "$(dirname "$0")/../.." && pwd)
BIN=${BIN:-$R/build/port-linux-gcc/scon4-core}; SEED=${SEED:-0x00C0FFEE}; SLOT=${SLOT-$R/build/t722/slot.sh}
# RKO (12/11/26 22:29) — T7.22 (R): el semáforo por defecto es el del tramo (build/t722/slot.sh); si ya no está (build/ se limpia), sin semáforo
[[ -n $SLOT && ! -x ${SLOT%% *} ]] && { echo "l2_combate.sh: no está el semáforo $SLOT: sigo sin él" >&2; SLOT=""; }
FD_TDOL=${FD_TDOL:-$R/tools/tdol/fd_tdol.py}; DESDE=${DESDE:--1}
lados=port,dol orig="" rs=0 rsf=0 dold="" frames=0 dfr=0 secs=1800 hooks=$R/tools/tdol/fd_geo.hooks campos=l2
while [[ $# -gt 0 ]]; do
    case $1 in
        --lados) lados=${2:?}; shift 2 ;;
        --original) orig=$(realpath "${2:?}"); shift 2 ;;
        --resembrar) rs=1; shift ;;
        --resembrar-frame) rsf=1; shift ;;
        --dol) dold=$(realpath "${2:?}"); shift 2 ;;
        --frames) frames=${2:?}; shift 2 ;;
        --dol-frames) dfr=${2:?}; shift 2 ;;
        --secs) secs=${2:?}; shift 2 ;;
        --hooks) hooks=$(realpath "${2:?}"); shift 2 ;;
        --campos) campos=${2:?}; shift 2 ;;
        -h|--help) sed -n '2,42p' "$0"; exit 0 ;;
        -*) echo "l2_combate.sh: opción desconocida $1" >&2; exit 2 ;;
        *) break ;;
    esac
done
[[ $# -eq 3 ]] || { echo "uso: l2_combate.sh [opciones] VERSION GUION.pad SALIDA (-h)" >&2; exit 2; }
v=$1 guion=$(realpath "$2") S=$3
[[ $v == G4NJDA || $v == SG4JDA ]] || { echo "l2_combate.sh: VERSION = G4NJDA | SG4JDA" >&2; exit 2; }
case $lados in port,dol|port,port|port) ;; *) echo "l2_combate.sh: --lados port,dol | port,port | port" >&2; exit 2 ;; esac
[[ ($rs == 1 || $rsf == 1) && $lados != port,dol && -z $orig ]] && { echo "l2_combate.sh: --resembrar necesita Dolphin o --original" >&2; exit 2; }
[[ -x $BIN ]] || { echo "l2_combate.sh: falta $BIN" >&2; exit 77; }
[[ -f $R/orig/$v/$v.iso ]] || { echo "l2_combate.sh: falta orig/$v/$v.iso" >&2; exit 77; }
[[ $lados == port,dol && ! -f ${FD_TDOL%% *} ]] && { echo "l2_combate.sh: falta el conversor $FD_TDOL" >&2; exit 77; }
[[ $lados == port,dol && ! -f $hooks ]] && { echo "l2_combate.sh: faltan los ganchos $hooks" >&2; exit 77; }
[[ -e $S ]] && { echo "l2_combate.sh: $S ya existe (este guion no borra nada)" >&2; exit 2; }
mkdir -p "$S" && S=$(realpath "$S")
slot() { if [[ -n $SLOT ]]; then "$SLOT" "$@"; else "$@"; fi; }
PY() { slot "$R/tools/aislar.sh" -m 4G python3 -I "$@"; }
L2() { python3 -I "$R/tools/verify/l2_combate.py" "$@"; }
log() { echo "$(date '+%H:%M:%S') $*" | tee -a "$S/resumen.txt"; }
# el contador de frames lógicos (0x80223460) y la palabra «libres» (0x80243A20) son big-endian en la RAM de consola
BE() { echo "((*(unsigned char*)$1)<<24 | (*(unsigned char*)($1+1))<<16 | (*(unsigned char*)($1+2))<<8 | *(unsigned char*)($1+3))"; }

# ---------- tablas del guion
python3 -I "$R/tools/pad/padgen.py" "$guion" --anclada > "$S/guion.anc" || exit 2
python3 -I "$R/tools/pad/padgen.py" "$guion" --anclada-bin "$S/guion.bin" > /dev/null || exit 2
cp "$guion" "$S/guion.pad"
if [[ $frames == 0 ]]; then
    # el último frame con mando tras la última ancla (la tabla anclada en texto va en hexadecimal: «S k desde hasta …»)
    ult=$(python3 -I -c 'import sys
k = m = 0
for ln in open(sys.argv[1]):
    f = ln.split()
    if f and f[0] == "A": k, m = f[1], 0
    elif f and f[0] == "S" and f[1] == k: m = max(m, int(f[3], 16))
print(m)' "$S/guion.anc")
    frames=$((6000 + ult + 300))
fi
if [[ $dfr == 0 ]]; then if [[ $v == G4NJDA ]]; then dfr=$((frames + 6000)); else dfr=$((frames + 1500)); fi; fi
echo "$(date '+%d/%m/%y %H:%M:%S') l2_combate.sh $v $guion lados=$lados original=${orig:--} resembrar=$rs/$rsf dol=${dold:--} frames=$frames dol-frames=$dfr" \
    "seed=$SEED bin=$BIN hooks=$hooks" > "$S/receta.txt"

# ---------- una ejecución del port: port_run NOMBRE TABLA [GDB]  → S/NOMBRE/{fd.tsv,pad.log,err,rc}
port_run() {
    # RKO (12/11/26 22:29) — T7.22 (R): sin DEBUGINFOD_URLS, gdb no descarga nada a ~/.cache
    local n=$1 tab=$2 g=${3:-} D=$S/$1 pre=()
    mkdir -p "$D"
    [[ -n $g ]] && pre=(gdb -q -batch -x "$g" --args)
    slot "$R/tools/aislar.sh" -m 3G env -u SCON4_VISOR -u SCON4_VENTANA -u SCON4_PAD_RECORD -u DEBUGINFOD_URLS "${XENV[@]}" \
        SCON4_SEED="$SEED" SCON4_PAD_REPLAY="$tab" SCON4_PAD_LOG="$D/pad.log" SCON4_FRAMEDATA="$D/fd.tsv" SCON4_UNIMPL=tolerant \
        SCON4_UNIMPL_MAX_CALLS=100000000 SCON4_MAX_FRAMES="$frames" SCON4_UNIMPL_REPORT="$D/unimpl.tsv" \
        bash -c "cd $R && exec setarch $(uname -m) -R timeout -k 5 3000 ${pre[*]} $BIN boot $R/orig/$v/$v.iso" > "$D/out" 2> "$D/err"
    local rc=$?; echo $rc > "$D/rc"
    # 4 = llegó a SCON4_MAX_FRAMES (lo normal); con gdb, gdb sale con 0
    [[ $rc == 0 || $rc == 4 ]] || { log "$n: el port acabó con rc=$rc ($D/err)"; return 1; }
    grep -q 'ANCLA-FALLO' "$D/err" && { log "$n: ANCLA-FALLO ($D/err)"; return 1; }
    # bajo gdb, gdb sale con 0 aunque el port caiga: tiene que acabar con el 4 del tope (o «kill» tras leer)
    [[ -n $g ]] && ! grep -qE 'exited with code 04|^AZAR ' "$D/out" && { log "$n: el port bajo gdb no llegó al tope ($D/out)"; return 1; }
    [[ -n $g ]] && grep -q '^AZAR-FIN' "$D/out" && log "$n: $(grep -E '^AZAR-(ANCLA|FIN)' "$D/out" | tr '\n' ' ')"
    return 0
}

# gdb que escribe el azar H (HSD_Rand) y G (get_random), 8 cifras hex cada uno, al entrar en gos_framedata_frame con COND
gdb_azar() {
    local f=$1 cond=$2 H=$3 G=$4 i
    { echo "set pagination off"; echo "set confirm off"
      echo "break gos_framedata_frame if $cond"; echo "run"
      echo "printf \"AZAR-ANTES frame=%d\\n\", $(BE 0x80223460)"; echo "x/4xb 0x80276EF8"; echo "x/4xb 0x80277030"
      for i in 0 1 2 3; do echo "set *(unsigned char*)(0x80276EF8+$i) = 0x${H:$((2*i)):2}"; done
      for i in 0 1 2 3; do echo "set *(unsigned char*)(0x80277030+$i) = 0x${G:$((2*i)):2}"; done
      echo "x/4xb 0x80276EF8"; echo "x/4xb 0x80277030"; echo "delete"; echo "continue"; echo "quit"; } > "$f"
}
# gdb que solo LEE el azar en el frame F (para el original)
gdb_lee() {
    { echo "set pagination off"; echo "set confirm off"
      echo "break gos_framedata_frame if $(BE 0x80223460) == $2"; echo "run"
      echo "printf \"AZAR %08x %08x\\n\", $(BE 0x80276EF8), $(BE 0x80277030)"; echo "kill"; echo "quit"; } > "$1"
}

tabla_fd() { python3 -I "$R/tools/framedata/framedata.py" "$1/fd.tsv" > "$1/tabla.tsv" 2> "$1/tabla.err" || log "framedata.py falló en $1"; }
compara() {   # compara A B [opciones de alineación…]: escribe l2_A_B.txt/json y tablas_A_B.txt
    local a=$1 b=$2; shift 2
    L2 comparar "$S/$a/fd.tsv" "$S/$b/fd.tsv" --campos "$campos" --desde "$DESDE" --json "$S/l2_${a}_$b.json" "$@" ${CMP_OPTS:-} > "$S/l2_${a}_$b.txt"
    local rc=$?
    log "L2 $a ↔ $b: $(grep -m1 '^RESULTADO' "$S/l2_${a}_$b.txt" || echo "sin resultado (rc=$rc)")"
    L2 comparar "$S/$a/fd.tsv" "$S/$b/fd.tsv" --campos todos --desde "$DESDE" "$@" ${CMP_OPTS:-} > "$S/l2todos_${a}_$b.txt"
    log "   (todas las columnas: $(grep -m1 '^RESULTADO' "$S/l2todos_${a}_$b.txt" | cut -c12-))"
    if [[ -s $S/$a/tabla.tsv && -s $S/$b/tabla.tsv ]]; then
        L2 tablas "$S/$a/tabla.tsv" "$S/$b/tabla.tsv" --json "$S/tablas_${a}_$b.json" > "$S/tablas_${a}_$b.txt"
        log "tablas $a ↔ $b: $(grep -m1 '^RESULTADO' "$S/tablas_${a}_$b.txt")"
    fi
    return $rc
}

fallo=0 peor=0 XENV=()
nota() { [[ $1 -gt $peor && $1 -le 1 ]] && peor=$1; [[ $1 -ge 2 ]] && fallo=1; }
vd=0 vo=""   # veredicto: el de la comparación con Dolphin más alineada y el del original

# ---------- el port (y Dolphin) en paralelo
port_run port "$S/guion.anc" & pp=$!
pd=""
if [[ $lados == port,port ]]; then port_run port2 "$S/guion.anc" & pd=$!; fi
if [[ $lados == port,dol && -n $dold ]]; then
    [[ -s $dold/run/osreport.log && -s $dold/anclas.tsv ]] || { log "--dol $dold: falta run/osreport.log o anclas.tsv"; exit 2; }
    ln -s "$dold" "$S/dol"; log "Dolphin: el de $dold"
elif [[ $lados == port,dol ]]; then
    ( slot "$R/tools/aislar.sh" -m 4G "$R/tools/oracle/tdol_anclado.sh" --seed "$SEED" --hooks "$hooks" "$v" "$S/guion.bin" "$S/dol" \
        --frames "$dfr" --shots 1 --secs "$secs" --video OGL > "$S/dol.out" 2>&1 ) & pd=$!
fi
po=""
if [[ -n $orig ]]; then
    python3 -I "$R/tools/pad/padgen.py" "$orig" > "$S/original.tsv" || exit 2
    cp "$orig" "$S/original.pad"
    ( frames=$(($(wc -l < "$S/original.tsv") + 100)); port_run orig "$S/original.tsv" ) & po=$!
fi
wait $pp || fallo=1
if [[ -n $pd ]]; then
    wait $pd; rc=$?
    if [[ $lados == port,dol && -z $dold ]]; then
        log "Dolphin: rc=$rc ($(tr '\n' ' ' < "$S/dol/anclas.txt" 2>/dev/null))"
        [[ $rc == 0 ]] || fallo=1
    elif [[ $rc != 0 ]]; then fallo=1; fi
fi
[[ -n $po ]] && { wait $po || fallo=1; }
[[ -s $S/port/fd.tsv ]] || { log "el port no dejó volcado"; exit 3; }
log "port: $(grep -E '^ANCLA' "$S/port/err" | tr '\n' ' ')"
tabla_fd "$S/port"

# ---------- Dolphin: conversión y comparación
if [[ $lados == port,dol && -s $S/dol/run/osreport.log ]]; then
    if [[ ! -s $S/dol/fd.tsv ]]; then
        PY "$FD_TDOL" --version "$v" "$S/dol/run/osreport.log" -o "$S/dol/fd.tsv" 2> "$S/dol/fd_tdol.err" ||
            log "fd_tdol falló ($S/dol/fd_tdol.err)"
    fi
    if [[ -s $S/dol/fd.tsv ]]; then
        [[ -s $S/dol/tabla.tsv ]] || tabla_fd "$S/dol"
        compara port dol --err-a "$S/port/err" --err-b "$S/dol/anclas.txt"; vd=$?
        Fd=$(awk -F'\t' 'NR>1 {u=$2} END{print u}' "$S/dol/anclas.tsv")
        for m in ancla frame; do
            [[ $m == ancla && $rs != 1 ]] && continue
            [[ $m == frame && $rsf != 1 ]] && continue
            n=port_rs; [[ $m == frame ]] && n=port_rf
            if [[ $Fd =~ ^[0-9]+$ ]]; then
                XENV=(L2_AZAR_LOG="$S/dol/run/osreport.log" L2_AZAR_FD="$Fd" L2_AZAR_MODO="$m")
                if port_run $n "$S/guion.anc" "$R/tools/verify/l2_azar_gdb.py"; then
                    tabla_fd "$S/$n"
                    # RKO (12/11/26 22:37) — T7.22 (R): con las anclas de ESA ejecución (bajo gdb salen las mismas que en port/, pero no se supone)
                    compara $n dol --err-a "$S/$n/err" --err-b "$S/dol/anclas.txt"; vd=$?
                else fallo=1; fi
                XENV=()
            else log "anclas.tsv sin el ancla «libres»: no se puede resembrar"; fallo=1; fi
        done
        nota $vd
    else fallo=1; fi
fi
if [[ $lados == port,port && -s $S/port2/fd.tsv ]]; then
    tabla_fd "$S/port2"; compara port port2 --err-a "$S/port/err" --err-b "$S/port2/err"; nota $?
fi

# ---------- el original
if [[ -n $orig && -s $S/orig/fd.tsv ]]; then
    tabla_fd "$S/orig"
    Lo=$(L2 libres "$S/orig/fd.tsv") || { log "el original nunca queda libre"; exit 3; }
    log "original: ancla «libres» L = $Lo"
    compara orig port --ancla-a "$Lo" --err-b "$S/port/err"; vo=$?
    if [[ $rs == 1 ]]; then
        gdb_lee "$S/azar_orig_lee.gdb" "$Lo"
        frames_o=$((Lo + 10)); ( frames=$frames_o; port_run orig_lee "$S/original.tsv" "$S/azar_orig_lee.gdb" )
        az=$(grep -m1 '^AZAR ' "$S/orig_lee/out")
        if [[ -n $az ]]; then
            gdb_azar "$S/azar_orig.gdb" "$(BE 0x80243A20) == 1" "$(cut -d' ' -f2 <<< "$az")" "$(cut -d' ' -f3 <<< "$az")"
            log "port_ro: el anclado con el azar del original en L ($az)"
            if port_run port_ro "$S/guion.anc" "$S/azar_orig.gdb"; then
                tabla_fd "$S/port_ro"; compara orig port_ro --ancla-a "$Lo" --err-b "$S/port_ro/err"; vo=$?
            else fallo=1; fi
        else log "no se pudo leer el azar del original"; fallo=1; fi
    fi
fi
[[ -n $vo ]] && nota $vo
log "fin: $([[ $fallo == 1 ]] && echo 'alguna ejecución falló' || ([[ $peor == 1 ]] && echo DISTINTO || echo IGUAL))"
[[ $fallo == 1 ]] && exit 3
exit $peor
