#!/usr/bin/env bash
# RKO (12/12/26 06:19) — T10.7 (F10, red local por retardo; ADR 009, port/include/red/red.h): la prueba de la red con dos scon4-core sin
# ventana en el mismo PC (127.0.0.1). Los dos reproducen la tabla de un escenario del lockstep (la de build/ref_t918a/rev): el que crea
# aporta su puerto 1 y el que se une, su puerto 2, así que la partida combinada es la de la tabla.
# RKO (12/12/26 07:57) — T10.8: en red el sonido va siempre encendido, así que la referencia es la «con sonido» (build/ref_t918a/sonido, con
# SDL_AUDIO_DRIVER=dummy como lockstep.sh --sonido), y hay casos (-c) del arranque sincronizado:
#   normal    (por defecto) con retardo 0, los dos SCON4_PAD_LOG IGUALES a la referencia con sonido (salvo la columna 3: «N», fila de la red,
#             en vez de «R»); con D > 0, los dos iguales entre sí (la tabla llega D frames tarde: ya no es la referencia).
#   iso       el que crea con G4NJDA y el que se une con SG4JDA: los dos se niegan (código 2, «NO CASA la ISO»).
#   codigo    el que se une con otra huella del código (SCON4_RED_PRUEBA_CODIGO): los dos se niegan (2). Con FORZAR=1 en el entorno del script
#             (--red-forzar en los dos), juegan: los dos iguales y el aviso en los dos.
#   tarjeta   el que crea con una tarjeta (TARJETA_GCI=CARPETA: una COPIA en la salida, que no tiene que cambiar; sin ella, SCON4_TARJETA=ref) y
#             el que se une sin nada: los dos con la misma clave (fnv=…) y los dos registros iguales.
#   desinc    el que se une altera su hash del primer frame (SCON4_RED_PRUEBA_DESINCRONIA=1): «DESINCRONÍA» y código 5 en al menos uno; el
#             otro, 5 o 3 (si le llega antes la despedida).
# RKO (12/12/26 09:47) — T10.9 (el detector de desincronías): cada proceso con su carpeta de desincronías en la salida (SCON4_RED_DESINC=
# $d/desinc-crea y -une; nunca la del usuario); COMPROBAR=N en el entorno del script = SCON4_RED_COMPROBAR (por defecto, el de scon4-core: 60).
# En los casos que juegan, la carpeta de la partida tiene que haberse borrado sola y el resumen, «0 distintas». Casos nuevos:
#   desinc    (cambia) ahora los dos paran en el mismo frame y vuelcan: código 5 en los dos y el volcado en las dos carpetas.
#   desinc-n  el que se une cambia DE VERDAD el estado del generador aleatorio del juego en el frame X (SCON4_RED_PRUEBA_DESINC_FRAME; X =
#             DESINC_FRAME, por defecto 600): los dos lo ven como mucho N frames después (3N con SCON4_RED_PERDIDA), paran en el mismo
#             frame (5 y 5) y tools/verify/red_desinc.sh señala lbl_80277030 y al que se une.
# FORZAR=1 en el entorno del script pone SCON4_RED_FORZAR=1 en los dos (hace falta con un árbol con cambios sin commit: la huella dice «sucio»).
# SCON4_RED_PERDIDA=P en el entorno del script llega a los dos procesos (también a la tarjeta). La caché de la huella de la ISO va a la salida
# (SCON4_RED_HUELLAS), no a la carpeta de datos del usuario.
# Uso: tools/verify/red_dos.sh [-d D] [-c CASO] [-b BIN] [-s SAL] ESCENARIO…   (por defecto D = 0, CASO = normal,
#      BIN = build/port-linux-gcc/scon4-core)
# Códigos: 0 todo bien; 1 algo distinto o un proceso que no acabó como debía; 2 uso; 77 falta el binario, la ISO o la referencia.
set -uo pipefail
R=$(cd "$(dirname "$0")/../.." && pwd)
D=0 BIN=$R/build/port-linux-gcc/scon4-core SAL= CASO=normal
while getopts "d:b:s:c:" o; do
    case $o in d) D=$OPTARG ;; b) BIN=$OPTARG ;; s) SAL=$OPTARG ;; c) CASO=$OPTARG ;; *) exit 2 ;; esac
done
shift $((OPTIND - 1))
(($#)) || { echo "uso: $0 [-d D] [-c normal|iso|codigo|tarjeta|desinc|desinc-n] [-b BIN] [-s SAL] ESCENARIO…" >&2; exit 2; }
case $CASO in normal|iso|codigo|tarjeta|desinc|desinc-n) ;; *) echo "red_dos: caso «$CASO» desconocido" >&2; exit 2 ;; esac
[[ -x $BIN ]] || { echo "red_dos: falta $BIN" >&2; exit 77; }
REF=${REF:-$R/build/ref_t918a/rev}
REF_SONIDO=${REF_SONIDO:-$R/build/ref_t918a/sonido}
LISTA=${LISTA:-$R/build/t580/rev/lote_real.txt}
SAL=${SAL:-$R/build/red_dos/$(date +%Y%m%d-%H%M%S)}
mkdir -p "$SAL"
SAL=$(cd "$SAL" && pwd)
: > "$SAL/entreno_vacio.ini"
mal=0
huella_carpeta() { (cd "$1" && find . -type f -print0 | sort -z | xargs -0 sha256sum) | sha256sum | cut -c1-16; }
for n in "$@"; do
    iso=G4NJDA; case "$n" in sg4_*|*_sg4) iso=SG4JDA ;; esac
    tab=$REF/esc/$n/real.tsv ref=$REF_SONIDO/esc/$n/real.frames
    fr=$(awk -v n="$n" '$1 == n { print $3 }' "$LISTA")
    [[ -s $tab && -s $ref && -n $fr && -e $R/orig/$iso/$iso.iso ]] || { echo "red_dos: $n: falta la tabla, la referencia o la ISO" >&2; exit 77; }
    d=$SAL/$n-$CASO-d$D; mkdir -p "$d"
    puerto=$((20000 + RANDOM % 20000))
    iso_crea=$iso iso_une=$iso
    extra_crea=() extra_une=()
    if [[ $CASO == iso ]]; then iso_crea=G4NJDA iso_une=SG4JDA; fi
    if [[ $CASO == codigo ]]; then extra_une=(SCON4_RED_PRUEBA_CODIGO=prueba-otro-codigo); fi
    if [[ $CASO == desinc ]]; then extra_une=(SCON4_RED_PRUEBA_DESINCRONIA=1); fi
    if [[ $CASO == desinc-n ]]; then extra_une=(SCON4_RED_PRUEBA_DESINC_FRAME=${DESINC_FRAME:-600}); fi
    [[ -n ${COMPROBAR:-} ]] && { extra_crea+=(SCON4_RED_COMPROBAR=$COMPROBAR); extra_une+=(SCON4_RED_COMPROBAR=$COMPROBAR); }
    rm -rf "$d/desinc-crea" "$d/desinc-une" # de una pasada anterior en la misma salida (la carpeta es de esta prueba)
    [[ ${FORZAR:-0} == 1 ]] && { extra_crea+=(SCON4_RED_FORZAR=1); extra_une+=(SCON4_RED_FORZAR=1); }
    tj_antes=
    if [[ $CASO == tarjeta || ( $CASO == desinc-n && -n ${TARJETA_GCI:-} ) ]]; then # T10.9: desinc-n con TARJETA_GCI, la tarjeta del volcado
        if [[ -n ${TARJETA_GCI:-} ]]; then
            [[ -d $d/tarjeta ]] || cp -r "$TARJETA_GCI" "$d/tarjeta"
            tj_antes=$(huella_carpeta "$d/tarjeta")
            extra_crea+=(SCON4_TARJETA=gci:$d/tarjeta)
        else
            extra_crea+=(SCON4_TARJETA=ref)
        fi
    fi
    uno() { # $1 = crea|une
        local quien=$1 red mi_iso
        if [[ $quien == crea ]]; then red=(SCON4_RED_CREAR=$puerto SCON4_RED_ORIGEN=1 "${extra_crea[@]}") mi_iso=$iso_crea
        else red=(SCON4_RED_UNIRSE=127.0.0.1:$puerto SCON4_RED_ORIGEN=2 "${extra_une[@]}") mi_iso=$iso_une; fi
        env -u SCON4_VISOR -u SCON4_FRAMEDATA -u SCON4_VENTANA -u SCON4_GXFIFO -u SCON4_GXFIFO_LOG -u SCON4_GXFIFO_GXDEC -u SCON4_PAD_FIFO \
            -u SCON4_PAD_LIVE -u SCON4_PAD_RECORD -u SCON4_SEED -u SCON4_SONIDO -u SCON4_MUSYX -u SCON4_TARJETA -u SCON4_VIDEOS -u SCON4_PAD_VIDEO \
            -u SCON4_RED_CREAR -u SCON4_RED_UNIRSE -u SCON4_RED_FORZAR -u SCON4_RED_PRUEBA_CODIGO -u SCON4_RED_PRUEBA_DESINCRONIA \
            -u SCON4_RED_PRUEBA_DESINC_FRAME -u SCON4_RED_COMPROBAR -u SCON4_ESTADO_VOLCAR \
            -u SCON4_AUDIO_SDL -u SCON4_AUDIO_WAV -u SCON4_AUDIO_SIN_HUECO -u SCON4_AUDIO_BUFER -u SCON4_AUDIO_DIAG -u SCON4_DTK_TRAZA \
            SDL_AUDIO_DRIVER=dummy SCON4_RED_HUELLAS="$SAL/huellas_iso.tsv" SCON4_RED_DESINC="$d/desinc-$quien" \
            SCON4_PAD_REPLAY="$tab" SCON4_PAD_LOG="$d/$quien.frames" SCON4_PAD_HEAP=1 SCON4_UNIMPL=tolerant SCON4_UNIMPL_MAX_CALLS=100000000 \
            SCON4_MAX_FRAMES="$fr" SCON4_UNIMPL_REPORT="$d/$quien.unimpl.tsv" SCON4_ENTRENO_INI="$SAL/entreno_vacio.ini" \
            SCON4_RED_RETARDO="$D" SCON4_RED_RESUMEN=1 "${red[@]}" \
            setarch "$(uname -m)" -R timeout -k 5 600 "$BIN" boot "$R/orig/$mi_iso/$mi_iso.iso" > "$d/$quien.log" 2>&1
        echo $? > "$d/$quien.rc"
    }
    t0=$(date +%s.%N)
    uno crea & pc=$!
    sleep 0.3
    uno une & pu=$!
    wait $pc $pu
    t=$(python3 -I -c "import sys; print(f'{float(sys.argv[2]) - float(sys.argv[1]):.1f}')" "$t0" "$(date +%s.%N)")
    rc_c=$(cat "$d/crea.rc") rc_u=$(cat "$d/une.rc")
    res="" bien=1
    juegan=1
    [[ $CASO == iso || ( $CASO == codigo && ${FORZAR:-0} != 1 ) ]] && juegan=0
    if [[ $CASO == desinc || $CASO == desinc-n ]]; then
        # T10.9: los dos paran en el mismo frame y vuelcan (antes, 5 y 3)
        if [[ $rc_c == 5 && $rc_u == 5 ]]; then res="rc crea=5 une=5"; else res="rc crea=$rc_c une=$rc_u (se esperaba 5 y 5)"; bien=0; fi
        if grep -q "DESINCRONÍA en el frame" "$d/crea.log" "$d/une.log"; then res+=", «DESINCRONÍA» avisada"; else res+=", SIN el aviso de DESINCRONÍA"; bien=0; fi
        ic=$(ls -d "$d"/desinc-crea/*/ 2>/dev/null | head -1) iu=$(ls -d "$d"/desinc-une/*/ 2>/dev/null | head -1)
        if [[ -s $ic/info.txt && -s $iu/info.txt ]]; then
            dato() { tr -d '\r' < "$1/info.txt" | awk -v k="$2" 'index($0, k ": ") == 1 { print substr($0, length(k) + 3); exit }'; }
            fc=$(dato "$ic" frame) fu=$(dato "$iu" frame) vc=$(dato "$ic" desinc_frame) vu=$(dato "$iu" desinc_frame)
            if [[ $fc == "$fu" ]]; then res+=", los dos vuelcan el frame $fc"; else res+=", VUELCAN FRAMES DISTINTOS ($fc y $fu)"; bien=0; fi
            [[ -s $ic/$fc.ram && -s $iu/$fu.ram && -s $ic/partida.tsv && -s $iu/partida.tsv ]] || { res+=", FALTAN FICHEROS DEL VOLCADO"; bien=0; }
            if [[ $CASO == desinc-n ]]; then
                x=${DESINC_FRAME:-600} nn=${COMPROBAR:-60} m=1
                [[ -n ${SCON4_RED_PERDIDA:-} && ${SCON4_RED_PERDIDA:-0} != 0 ]] && m=3
                v=$((vc < vu ? vc : vu))
                if ((v >= x && v <= x + m * nn)); then res+=", vista en el frame $v (alterada en el $x, N=$nn)"
                else res+=", VISTA EN EL FRAME $v (alterada en el $x; se esperaba de $x a $((x + m * nn)))"; bien=0; fi
                "$R/tools/verify/red_desinc.sh" -b "$BIN" -s "$d/diag" "$ic" "$iu" > "$d/diag.txt" 2>&1
                ver=$(grep "^VEREDICTO" "$d/diag.txt" | tail -1)
                if grep -q "lbl_80277030" "$d/diag.txt" && [[ $ver == *"se separó B (une)"* ]]; then res+=", red_desinc: lbl_80277030 y «se separó B (une)»"
                else res+=", red_desinc NO señala lo esperado («$ver»; $d/diag.txt)"; bien=0; fi
            fi
        else
            res+=", FALTA info.txt en alguna carpeta de desincronía"; bien=0
        fi
    elif ((juegan)); then
        # rc 4 = SCON4_MAX_FRAMES (como en el lockstep)
        [[ $rc_c == 4 && $rc_u == 4 ]] || { res="rc crea=$rc_c une=$rc_u; "; bien=0; }
        if cmp -s "$d/crea.frames" "$d/une.frames"; then res+="los dos iguales"; else res+="LOS DOS DISTINTOS"; bien=0; fi
        if [[ $D == 0 && $CASO == normal ]]; then
            # la referencia, sin la columna 3 (R → N); las líneas de comentario, tal cual
            if cmp -s <(awk '/^#/ { print; next } { $3 = "x"; print }' "$ref") <(awk '/^#/ { print; next } { $3 = "x"; print }' "$d/crea.frames"); then
                res+=", IGUAL a la referencia con sonido"
            else
                res+=", DISTINTO de la referencia con sonido (primera línea: $(cmp <(awk '/^#/ { next } { $3 = "x"; print }' "$ref") <(awk '/^#/ { next } { $3 = "x"; print }' "$d/crea.frames") 2>&1 | head -1))"
                bien=0
            fi
        fi
        if grep -q "mismo estado en el frame" "$d/crea.log" && grep -q "mismo estado en el frame" "$d/une.log"; then res+=", mismo estado al empezar"
        else res+=", SIN el «mismo estado» del primer frame"; bien=0; fi
        # T10.9: comparado durante toda la partida, sin diferencias, y la carpeta de la partida borrada al salir
        cmpc=$(grep -ho "estado comparado [0-9]* veces ([0-9]* distintas" "$d/crea.log" | tail -1)
        if [[ $cmpc == *"(0 distintas" ]]; then res+=", ${cmpc#estado })"; else res+=", COMPARACIÓN DEL ESTADO: «${cmpc:-sin resumen}»"; bien=0; fi
        if [[ -n $(find "$d/desinc-crea" "$d/desinc-une" -mindepth 1 2>/dev/null | head -1) ]]; then res+=", QUEDAN RESTOS EN LA CARPETA DE DESINCRONÍAS"; bien=0; fi
        if [[ ${FORZAR:-0} == 1 ]]; then
            if grep -q "AVISO, se juega con --red-forzar" "$d/crea.log" && grep -q "AVISO, se juega con --red-forzar" "$d/une.log"; then
                res+=", aviso de --red-forzar en los dos"
            elif [[ $CASO == codigo ]]; then res+=", FALTA el aviso de --red-forzar"; bien=0; fi
        fi
        if [[ $CASO == tarjeta ]]; then
            kc=$(grep -ho "tarjeta: .*fnv=[0-9a-f]*" "$d/crea.log" | grep -o "fnv=[0-9a-f]*" | tail -1)
            ku=$(grep -ho "tarjeta: .*fnv=[0-9a-f]*" "$d/une.log" | grep -o "fnv=[0-9a-f]*" | tail -1)
            if [[ -n $kc && $kc == "$ku" ]]; then res+=", la misma tarjeta ($kc)"; else res+=", TARJETAS DISTINTAS (crea «$kc», une «$ku»)"; bien=0; fi
            if [[ -n $tj_antes ]]; then
                if [[ $(huella_carpeta "$d/tarjeta") == "$tj_antes" ]]; then res+=", la carpeta GCI sin cambios"; else res+=", LA CARPETA GCI HA CAMBIADO"; bien=0; fi
            fi
            res+=", $(grep -ho "tarjeta enviada ([^)]*)" "$d/crea.log" | tail -1)"
        fi
    else
        if [[ $rc_c == 2 && $rc_u == 2 ]]; then res="los dos se niegan (rc 2)"; else res="rc crea=$rc_c une=$rc_u (se esperaba 2 y 2)"; bien=0; fi
        motivo=$([[ $CASO == iso ]] && echo "NO CASA la ISO" || echo "NO CASA el código")
        if grep -q "$motivo" "$d/crea.log" && grep -q "$motivo" "$d/une.log"; then res+=", «$motivo» en los dos"; else res+=", FALTA «$motivo» en alguno"; bien=0; fi
    fi
    filas=$(grep -vc '^#' "$d/crea.frames" 2>/dev/null || true)
    red=$(grep -h "scon4: red: [0-9]* frames" "$d/crea.log" | tail -1 | sed 's/^scon4: red: //')
    echo "$n $CASO d=$D: $res; ${filas:-0} filas; ${t}s; crea: ${red:--}"
    ((bien)) || mal=1
done
exit $mal
