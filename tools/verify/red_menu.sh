#!/usr/bin/env bash
# RKO (12/12/26 13:04) — T10.10 (F10, red local; ADR 009): la partida en red arrancada desde el MENÚ (pestaña Red; port/src/core/red_menu.c),
# con dos scon4-core con la ventana OCULTA en el mismo PC (127.0.0.1) y sin manos:
#   SCON4_RED_MENU_PRUEBA=F:crear | F:unirse:127.0.0.1   en el frame lógico F, lo mismo que confirmar «Crear» / «Unirse» (relanza el port);
#   SCON4_RED_PRUEBA_CANCELAR=S / SCON4_RED_PRUEBA_ACEPTAR=S   el botón de la espera / del aviso, solo, a los S segundos.
# El puerto y el retardo salen de la sección [red] de un entreno.ini de la salida (como en el menú). Los dos reproducen la tabla de un escenario
# del lockstep (como red_dos.sh), antes y después de relanzarse. Casos (-c):
#   juegan    los dos se relanzan, conectan y juegan hasta SCON4_MAX_FRAMES: rc 4 y 4, los dos registros iguales, «0 distintas», sin restos
#             en las carpetas de desincronías.
#   cancelar  solo el que crea, nadie se une: «Cancelar» a los 2 s, el port otra vez SIN red y hasta el tope (rc 4).
#   huella    el que se une con otra huella del código (SCON4_RED_PRUEBA_CODIGO): los dos se niegan, el aviso, «Aceptar» y los dos otra vez sin
#             red hasta el tope (rc 4 y 4).
#   se_va     juegan, y el que crea sale antes (su tope, en el frame SE_VA = 400): el que se une ve «el otro jugador ha cerrado la partida», el
#             aviso, «Aceptar» y otra vez sin red hasta su tope (rc 4 y 4).
# RKO (12/12/26 18:17) — T10.11b, la búsqueda de partidas en la LAN (SCON4_RED_MENU_PRUEBA=F:buscar: la primera que case, como elegirla en la lista):
#   buscar       como «juegan», pero el que se une no sabe la IP: la busca. Con «[red] nombre = Prueba Ñ» en el entreno.ini (los dos): la ve en la
#                lista con ese nombre y el que crea dice «conectados con «Prueba Ñ»».
#   buscar_otra  el que crea con otra huella del código: el que busca la ve «casa 1» y no se une; a los 3 s (SCON4_RED_PRUEBA_BUSCAR_S; 3000 frames) lo
#                dice y sigue sin red hasta su tope; el que crea cancela a los 30 s (rc 4 y 4).
# En todos, el hijo no repite la prueba (SCON4_RED_MENU_PRUEBA se quita del entorno) y los argumentos del relanzamiento llevan --red-menu.
# FORZAR=1 en el entorno: SCON4_RED_FORZAR=1 en los dos (con cambios sin commit la huella dice «sucio»). En «huella» no se usa: con
# --red-forzar, un código distinto se juega.
# Uso: tools/verify/red_menu.sh [-c CASO] [-b BIN] [-s SAL] [-d D] ESCENARIO   (por defecto juegan, BIN = build/port-linux-gcc-ventana/scon4-core)
# Códigos: 0 bien; 1 algo distinto; 2 uso; 77 falta el binario, la ISO o la tabla.
set -uo pipefail
R=$(cd "$(dirname "$0")/../.." && pwd)
CASO=juegan BIN=$R/build/port-linux-gcc-ventana/scon4-core SAL= D=2
while getopts "c:b:s:d:" o; do
    case $o in c) CASO=$OPTARG ;; b) BIN=$OPTARG ;; s) SAL=$OPTARG ;; d) D=$OPTARG ;; *) exit 2 ;; esac
done
shift $((OPTIND - 1))
(($# == 1)) || { echo "uso: $0 [-c juegan|cancelar|huella|se_va|buscar|buscar_otra] [-b BIN] [-s SAL] [-d D] ESCENARIO" >&2; exit 2; }
case $CASO in juegan|cancelar|huella|se_va|buscar|buscar_otra) ;; *) echo "red_menu: caso «$CASO» desconocido" >&2; exit 2 ;; esac
[[ -x $BIN ]] || { echo "red_menu: falta $BIN" >&2; exit 77; }
n=$1
REF=${REF:-$R/build/ref_t918a/rev}
iso=G4NJDA; case "$n" in sg4_*|*_sg4) iso=SG4JDA ;; esac
tab=$REF/esc/$n/real.tsv
[[ -s $tab && -e $R/orig/$iso/$iso.iso ]] || { echo "red_menu: $n: falta la tabla o la ISO" >&2; exit 77; }
SAL=${SAL:-$R/build/red_menu/$(date +%Y%m%d-%H%M%S)}
d=$SAL/$n-$CASO-d$D
mkdir -p "$d"
d=$(cd "$d" && pwd)
rm -rf "$d/desinc-crea" "$d/desinc-une"
puerto=$((20000 + RANDOM % 20000))
printf '[red]\npuerto = %d\nretardo = %d\n' "$puerto" "$D" > "$d/entreno.ini"
[[ $CASO == buscar* ]] && printf 'nombre = Prueba Ñ\n' >> "$d/entreno.ini" # T10.11b
TOPE=${TOPE:-900} SE_VA=${SE_VA:-400}
forzar=()
[[ ${FORZAR:-0} == 1 && $CASO != huella && $CASO != buscar_otra ]] && forzar=(SCON4_RED_FORZAR=1)

uno() { # $1 = crea|une; el resto, variables de este proceso
    local quien=$1
    shift
    env -u SCON4_VISOR -u SCON4_FRAMEDATA -u SCON4_VENTANA -u SCON4_GXFIFO -u SCON4_GXFIFO_LOG -u SCON4_GXFIFO_GXDEC -u SCON4_PAD_FIFO \
        -u SCON4_PAD_LIVE -u SCON4_PAD_RECORD -u SCON4_SEED -u SCON4_SONIDO -u SCON4_MUSYX -u SCON4_TARJETA -u SCON4_VIDEOS -u SCON4_PAD_VIDEO \
        -u SCON4_RED_CREAR -u SCON4_RED_UNIRSE -u SCON4_RED_RETARDO -u SCON4_RED_FORZAR -u SCON4_RED_PRUEBA_CODIGO -u SCON4_RED_PRUEBA_DESINCRONIA \
        -u SCON4_RED_PRUEBA_DESINC_FRAME -u SCON4_RED_COMPROBAR -u SCON4_ESTADO_VOLCAR -u SCON4_RED_MENU_PRUEBA -u SCON4_RED_PRUEBA_CANCELAR \
        -u SCON4_RED_PRUEBA_ACEPTAR -u SCON4_AUDIO_SDL -u SCON4_AUDIO_WAV -u SCON4_AUDIO_DIAG -u SCON4_RED_NOMBRE -u SCON4_RED_PRUEBA_BUSCAR_S \
        SDL_AUDIO_DRIVER=dummy SCON4_VENTANA_OCULTA=1 SCON4_AURORA_BACKEND=nulo SCON4_RED_HUELLAS="$d/huellas_iso.tsv" \
        SCON4_RED_DESINC="$d/desinc-$quien" SCON4_PAD_REPLAY="$tab" SCON4_PAD_LOG="$d/$quien.frames" SCON4_PAD_HEAP=1 SCON4_UNIMPL=tolerant \
        SCON4_UNIMPL_MAX_CALLS=100000000 SCON4_ENTRENO_INI="$d/entreno.ini" SCON4_RED_RESUMEN=1 "${forzar[@]}" "$@" \
        setarch "$(uname -m)" -R timeout -k 5 300 "$BIN" boot "$R/orig/$iso/$iso.iso" --ventana > "$d/$quien.log" 2>&1
    echo $? > "$d/$quien.rc"
}

t0=$(date +%s.%N)
case $CASO in
juegan)
    uno crea SCON4_RED_MENU_PRUEBA=60:crear SCON4_RED_ORIGEN=1 SCON4_MAX_FRAMES=$TOPE & sleep 0.3
    uno une SCON4_RED_MENU_PRUEBA=90:unirse:127.0.0.1 SCON4_RED_ORIGEN=2 SCON4_MAX_FRAMES=$TOPE & wait ;;
cancelar)
    uno crea SCON4_RED_MENU_PRUEBA=60:crear SCON4_RED_PRUEBA_CANCELAR=2 SCON4_MAX_FRAMES=$TOPE ;;
huella)
    uno crea SCON4_RED_MENU_PRUEBA=60:crear SCON4_RED_PRUEBA_ACEPTAR=1 SCON4_MAX_FRAMES=$TOPE & sleep 0.3
    uno une SCON4_RED_MENU_PRUEBA=90:unirse:127.0.0.1 SCON4_RED_PRUEBA_ACEPTAR=1 SCON4_RED_PRUEBA_CODIGO=prueba-otro-codigo \
        SCON4_MAX_FRAMES=$TOPE & wait ;;
se_va)
    uno crea SCON4_RED_MENU_PRUEBA=60:crear SCON4_RED_ORIGEN=1 SCON4_MAX_FRAMES=$SE_VA & sleep 0.3
    uno une SCON4_RED_MENU_PRUEBA=90:unirse:127.0.0.1 SCON4_RED_ORIGEN=2 SCON4_RED_PRUEBA_ACEPTAR=1 SCON4_MAX_FRAMES=$TOPE & wait ;;
buscar) # T10.11b
    uno crea SCON4_RED_MENU_PRUEBA=60:crear SCON4_RED_ORIGEN=1 SCON4_MAX_FRAMES=$TOPE & sleep 0.3
    uno une SCON4_RED_MENU_PRUEBA=90:buscar SCON4_RED_ORIGEN=2 SCON4_MAX_FRAMES=$TOPE & wait ;;
buscar_otra)
    uno crea SCON4_RED_MENU_PRUEBA=60:crear SCON4_RED_PRUEBA_CODIGO=prueba-otro-codigo SCON4_RED_PRUEBA_CANCELAR=30 SCON4_MAX_FRAMES=$TOPE & sleep 0.3
    uno une SCON4_RED_MENU_PRUEBA=90:buscar SCON4_RED_PRUEBA_BUSCAR_S=3 SCON4_MAX_FRAMES=3000 & wait ;; # oculta: ~200 frames/s, el plazo cabe
esac
t=$(python3 -I -c "import sys; print(f'{float(sys.argv[2]) - float(sys.argv[1]):.1f}')" "$t0" "$(date +%s.%N)")

res="" bien=1
mira() { # $1 = condición (0 = bien), $2 = texto si bien, $3 = texto si mal
    if (($1 == 0)); then res+="${res:+, }$2"; else res+="${res:+, }$3"; bien=0; fi
}
rc() { cat "$d/$1.rc" 2>/dev/null || echo "?"; }
relanza_red() { grep -q "relanzando el port: .* --red-menu --red-$2 " "$d/$1.log"; }
relanza_sin() { grep -E "relanzando el port: " "$d/$1.log" | tail -1 | grep -qv -- "--red-"; }
quienes=(crea une)
[[ $CASO == cancelar || $CASO == buscar_otra ]] && quienes=(crea)
for q in "${quienes[@]}"; do
    [[ $q == crea ]] && m=crear || m=unirse
    relanza_red "$q" "$m"; mira $? "$q se relanza en red" "$q NO SE RELANZA EN RED"
    [[ $(grep -c "SCON4_RED_MENU_PRUEBA: frame" "$d/$q.log") == 1 ]]; mira $? "una sola vez" "$q REPITE LA PRUEBA"
done
case $CASO in
buscar) # T10.11b: lo de «juegan» (abajo) y, antes, la lista y el nombre
    grep -q "SCON4_RED_MENU_PRUEBA: vista «Prueba Ñ» en [0-9.]*:$puerto (retardo $D, casa 0)" "$d/une.log"
    mira $? "une ve «Prueba Ñ» en la lista" "une NO VE LA PARTIDA EN LA LISTA"
    grep -q "relanzando el port: .* --red-unirse [0-9.]*:$puerto .*--red-nombre Prueba Ñ" "$d/une.log"; mira $? "se une a lo visto, con el nombre" "une NO SE UNE A LO VISTO"
    grep -q "conectados con «Prueba Ñ»" "$d/crea.log"; mira $? "crea: «conectados con «Prueba Ñ»»" "crea SIN EL NOMBRE DEL OTRO" ;;&
juegan|buscar)
    [[ $(rc crea) == 4 && $(rc une) == 4 ]]; mira $? "rc 4 y 4" "rc crea=$(rc crea) une=$(rc une) (se esperaba 4 y 4)"
    cmp -s "$d/crea.frames" "$d/une.frames"; mira $? "los dos registros iguales" "LOS DOS REGISTROS DISTINTOS"
    c=$(grep -ho "estado comparado [0-9]* veces ([0-9]* distintas" "$d/crea.log" | tail -1)
    [[ $c == *"(0 distintas" ]]; mira $? "${c#estado })" "COMPARACIÓN: «${c:-sin resumen}»"
    [[ -z $(find "$d/desinc-crea" "$d/desinc-une" -mindepth 1 2>/dev/null | head -1) ]]; mira $? "sin restos" "RESTOS EN LAS CARPETAS DE DESINCRONÍAS" ;;
cancelar)
    grep -q "cancelado por el usuario" "$d/crea.log"; mira $? "cancelado" "SIN CANCELAR"
    relanza_sin crea; mira $? "otra vez sin red" "NO SE RELANZA SIN RED"
    [[ $(rc crea) == 4 ]]; mira $? "rc 4" "rc $(rc crea) (se esperaba 4)" ;;
huella)
    for q in crea une; do
        grep -q "NO CASA el código" "$d/$q.log"; mira $? "$q: «NO CASA el código»" "$q SIN «NO CASA»"
        grep -q "«Aceptar» en el aviso" "$d/$q.log"; mira $? "$q: aviso aceptado" "$q SIN AVISO"
        relanza_sin "$q"; mira $? "$q otra vez sin red" "$q NO SE RELANZA SIN RED"
    done
    [[ $(rc crea) == 4 && $(rc une) == 4 ]]; mira $? "rc 4 y 4" "rc crea=$(rc crea) une=$(rc une) (se esperaba 4 y 4)" ;;
se_va)
    grep -q "el otro jugador ha cerrado la partida" "$d/une.log"; mira $? "une: «el otro jugador ha cerrado la partida»" "une NO VE QUE SE HA IDO"
    grep -q "«Aceptar» en el aviso" "$d/une.log"; mira $? "aviso aceptado" "SIN AVISO"
    relanza_sin une; mira $? "une otra vez sin red" "une NO SE RELANZA SIN RED"
    [[ $(grep -c "relanzando el port" "$d/crea.log") == 1 ]]; mira $? "crea no se relanza al salir" "CREA SE RELANZA AL SALIR"
    [[ $(rc crea) == 4 && $(rc une) == 4 ]]; mira $? "rc 4 y 4" "rc crea=$(rc crea) une=$(rc une) (se esperaba 4 y 4)" ;;
buscar_otra) # T10.11b
    grep -q "SCON4_RED_MENU_PRUEBA: vista «Prueba Ñ» en [0-9.]*:$puerto (retardo $D, casa 1)" "$d/une.log"; mira $? "une la ve «casa 1»" "une NO LA VE COMO OTRA VERSIÓN"
    grep -q "ninguna partida que case en el plazo" "$d/une.log"; mira $? "no se une" "une SIN «NINGUNA PARTIDA»"
    ! grep -q "relanzando el port" "$d/une.log"; mira $? "une no se relanza" "UNE SE RELANZA"
    grep -q "cancelado por el usuario" "$d/crea.log"; mira $? "crea cancela" "crea SIN CANCELAR"
    [[ $(rc crea) == 4 && $(rc une) == 4 ]]; mira $? "rc 4 y 4" "rc crea=$(rc crea) une=$(rc une) (se esperaba 4 y 4)" ;;
esac
echo "$n $CASO d=$D: $res; ${t}s"
((bien)) && exit 0 || exit 1
