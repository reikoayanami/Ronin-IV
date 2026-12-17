#!/usr/bin/env bash
# RKO (12/12/26 09:47) — T10.9 (F10, red local; ADR 009, port/include/red/red.h): el diagnóstico de una desincronía de la red. Lee las dos
# carpetas que dejan los dos PC (SCON4_RED_DESINC/AAAAMMDD-HHMMSS-crea y …-une: info.txt, F.ram, partida.tsv, tarjeta.raw) y:
#   1. comprueba que las dos son de la misma parada (el mismo frame F) y que las dos grabaciones son la misma partida;
#   2. compara las dos RAM con tools/verify/juego_ram.py --red (lo mismo que mide el hash de la red), agrupado por símbolo;
#   3. repite la partida SIN red con este scon4-core (la grabación, la tarjeta del principio, el sonido, los vídeos y las opciones de info.txt)
#      hasta el principio del frame F (SCON4_ESTADO_VOLCAR) y compara esa RAM con cada una: el que no casa con la repetición es el que se
#      separó. La repetición sale de un solo binario y es determinista, así que un volcado de Windows se estudia aquí igual.
# Uso: tools/verify/red_desinc.sh [-b BIN] [-s SAL] [-i ISO] [-n] CARPETA_A CARPETA_B   (-n: sin repetición; ISO por defecto la ruta de
#      info.txt y, si no existe en este PC, orig/<nombre>/<nombre>.iso)
# Salida: el informe en stdout y la última línea «VEREDICTO: …». Códigos: 0 hecho; 1 las carpetas no casan o la repetición falla; 2 uso.
set -uo pipefail
R=$(cd "$(dirname "$0")/../.." && pwd)
BIN=$R/build/port-linux-gcc/scon4-core SAL= ISO= REPETIR=1
while getopts "b:s:i:n" o; do
    case $o in b) BIN=$OPTARG ;; s) SAL=$OPTARG ;; i) ISO=$OPTARG ;; n) REPETIR=0 ;; *) exit 2 ;; esac
done
shift $((OPTIND - 1))
(($# == 2)) || { echo "uso: $0 [-b BIN] [-s SAL] [-i ISO] [-n] CARPETA_A CARPETA_B" >&2; exit 2; }
A=$(cd "$1" && pwd) B=$(cd "$2" && pwd) || exit 2
for x in "$A" "$B"; do [[ -s $x/info.txt ]] || { echo "red_desinc: falta $x/info.txt" >&2; exit 2; }; done
dato() { tr -d '\r' < "$1/info.txt" | awk -v k="$2" 'index($0, k ": ") == 1 { print substr($0, length(k) + 3); exit }'; }
rol_a=$(dato "$A" rol) rol_b=$(dato "$B" rol)
fa=$(dato "$A" frame) fb=$(dato "$B" frame)
echo "A = $A ($rol_a), B = $B ($rol_b)"
echo "desincronía vista en el frame $(dato "$A" desinc_frame) (A) / $(dato "$B" desinc_frame) (B); parada en el frame $fa (A) / $fb (B)"
echo "código: A «$(dato "$A" codigo)», B «$(dato "$B" codigo)»"
mal=0
if [[ $fa != "$fb" ]]; then
    echo "AVISO: las dos carpetas no son del mismo frame ($fa y $fb): la comparación de la RAM no vale"
    mal=1
fi
ram_a=$A/$(dato "$A" ram) ram_b=$B/$(dato "$B" ram)
# las dos grabaciones (sin comentarios ni \r: Windows escribe CRLF) tienen que ser la misma partida
ga=$(dato "$A" grabacion) gb=$(dato "$B" grabacion)
[[ $ga == partida.tsv ]] && ga=$A/partida.tsv
[[ $gb == partida.tsv ]] && gb=$B/partida.tsv
if [[ -s $ga && -s $gb ]]; then
    if cmp -s <(grep -v '^#' "$ga" | tr -d '\r') <(grep -v '^#' "$gb" | tr -d '\r'); then
        echo "las dos grabaciones son la misma partida ($(grep -vc '^#' "$ga") filas)"
    else
        echo "LAS DOS GRABACIONES DIFIEREN (las filas combinadas no son las mismas: un fallo de la red, no del juego): $(cmp <(grep -v '^#' "$ga" | tr -d '\r') <(grep -v '^#' "$gb" | tr -d '\r') 2>&1 | head -1)"
        mal=1
    fi
else
    echo "falta alguna grabación (A: $ga, B: $gb)"
fi
echo
echo "== A frente a B (juego_ram.py --red, frame $fa)"
python3 -I "$R/tools/verify/juego_ram.py" --red "$ram_a" "$ram_b" --max 40
((REPETIR)) || { echo; echo "VEREDICTO: sin repetición (-n)"; exit $mal; }
[[ -s $ga ]] || { echo "VEREDICTO: no se puede repetir: falta la grabación"; exit 1; }
[[ -x $BIN ]] || { echo "red_desinc: falta $BIN" >&2; exit 2; }
if [[ -z $ISO ]]; then
    ISO=$(dato "$A" iso_ruta)
    if [[ ! -f $ISO ]]; then
        nom=$(basename "${ISO//\\//}" .iso)
        ISO=$R/orig/$nom/$nom.iso
    fi
fi
[[ -f $ISO ]] || { echo "VEREDICTO: no se puede repetir: no está la ISO (-i ISO)"; exit 1; }
SAL=${SAL:-$R/build/red_desinc/$(date +%Y%m%d-%H%M%S)}
mkdir -p "$SAL"
SAL=$(cd "$SAL" && pwd)
: > "$SAL/entreno_vacio.ini"
# el entorno de la partida: la tarjeta del principio (una copia: raw: escribe en el fichero), sonido, vídeos y las opciones de la huella
ent=(SCON4_SONIDO="$(dato "$A" sonido)" SCON4_VIDEOS="$(dato "$A" videos)")
case $(dato "$A" tarjeta_modo) in
    0) ;;
    1) ent+=(SCON4_TARJETA=ninguna) ;;
    2) ent+=(SCON4_TARJETA=ref) ;;
    *) cp "$A/tarjeta.raw" "$SAL/tarjeta.raw" && ent+=(SCON4_TARJETA=raw:"$SAL/tarjeta.raw") ;;
esac
IFS=';' read -r -a opc <<< "$(dato "$A" opciones)"
for kv in "${opc[@]}"; do [[ -n ${kv#*=} ]] && ent+=("$kv"); done
echo
echo "== repetición sin red hasta el frame $fa ($BIN, $(basename "$ISO"); ${ent[*]})"
env -u SCON4_VISOR -u SCON4_FRAMEDATA -u SCON4_VENTANA -u SCON4_GXFIFO -u SCON4_GXFIFO_LOG -u SCON4_GXFIFO_GXDEC -u SCON4_PAD_FIFO \
    -u SCON4_PAD_LIVE -u SCON4_PAD_RECORD -u SCON4_PAD_LOG -u SCON4_SEED -u SCON4_TARJETA -u SCON4_PAD_VIDEO -u SCON4_MUSYX -u SCON4_MUSYX_AUX \
    -u SCON4_O1 -u SCON4_O2 -u SCON4_O4 -u SCON4_O7 -u SCON4_UNIMPL \
    -u SCON4_RED_CREAR -u SCON4_RED_UNIRSE -u SCON4_RED_PRUEBA_DESINC_FRAME -u SCON4_RED_PRUEBA_DESINCRONIA \
    -u SCON4_AUDIO_SDL -u SCON4_AUDIO_WAV -u SCON4_AUDIO_SIN_HUECO -u SCON4_AUDIO_BUFER -u SCON4_AUDIO_DIAG -u SCON4_DTK_TRAZA \
    SDL_AUDIO_DRIVER=dummy SCON4_UNIMPL_MAX_CALLS=100000000 SCON4_ENTRENO_INI="${SCON4_ENTRENO_INI:-$SAL/entreno_vacio.ini}" \
    SCON4_PAD_REPLAY="$ga" SCON4_ESTADO_VOLCAR="$fa:$SAL/repeticion.ram" SCON4_MAX_FRAMES=$((fa + 60)) "${ent[@]}" \
    setarch "$(uname -m)" -R timeout -k 5 1800 "$BIN" boot "$ISO" > "$SAL/repeticion.log" 2>&1
rc=$?
if [[ $rc != 0 || ! -s $SAL/repeticion.ram ]]; then
    echo "la repetición no llega al frame $fa (rc $rc; $SAL/repeticion.log)"
    echo "VEREDICTO: no se sabe (la repetición ha fallado)"
    exit 1
fi
pal() { python3 -I "$R/tools/verify/juego_ram.py" --red "$1" "$2" --max 0 | head -1 | sed -n 's/.*(\([0-9]*\) palabras).*/\1/p'; }
da=$(pal "$SAL/repeticion.ram" "$ram_a") db=$(pal "$SAL/repeticion.ram" "$ram_b")
echo "repetición frente a A ($rol_a): $da palabras distintas; frente a B ($rol_b): $db"
for x in A B; do
    [[ $x == A ]] && r=$ram_a || r=$ram_b
    n=$([[ $x == A ]] && echo "$da" || echo "$db")
    if ((n > 0)); then echo; echo "== repetición frente a $x"; python3 -I "$R/tools/verify/juego_ram.py" --red "$SAL/repeticion.ram" "$r" --max 20; fi
done
echo
if ((da == 0 && db > 0)); then echo "VEREDICTO: se separó B ($rol_b); A ($rol_a) casa con la repetición"
elif ((db == 0 && da > 0)); then echo "VEREDICTO: se separó A ($rol_a); B ($rol_b) casa con la repetición"
elif ((da == 0 && db == 0)); then echo "VEREDICTO: los dos casan con la repetición (la diferencia del hash no está en la RAM del frame $fa)"
else echo "VEREDICTO: los dos se separan de la repetición (¿esta repetición no es la partida? mira el código y el entorno)"; fi
exit $mal
