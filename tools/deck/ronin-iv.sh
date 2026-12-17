#!/usr/bin/env bash
# RKO (24/11/26 19:26) — T8.27 (C): el lanzador del port en la Steam Deck (o en cualquier Linux con la build portable de tools/deck/construir.sh).
# RKO (17/12/26 18:49) — el proyecto pasa a llamarse Rōnin IV (decisión del usuario): antes tools/deck/scon4.sh; el binario es ronin-iv-core.
# Arranca scon4-core a PANTALLA COMPLETA, con el mando y con la ISO del usuario. Pensado para añadirlo a Steam como «juego que no es de
# Steam» y jugar en el modo Juego (gamescope); también vale desde el modo Escritorio.
#   scon4.sh [ISO]
# RKO (24/11/26 19:47) — T8.27 (C): LA ISO (pensado ya para publicar el port; decisión del usuario del 24/11/26: SCON4 por defecto). Se busca,
# en este orden, y se reconoce por el ID del disco (los 6 primeros bytes: SG4JDA = SCON4 2.1.0; G4NJDA = Naruto GNT4), no por el nombre:
#   1. el argumento o SCON4_ISO (la que sea: ahí también vale G4NJDA)
#   2. <carpeta de este guion>/iso/            (la versión portable: «scon4/iso/» junto a scon4.sh)
#   3. ${XDG_DATA_HOME:-~/.local/share}/scon4/iso/   (la misma base que la tarjeta: la carpeta «de instalación» del usuario)
#   4. EmuDeck en una microSD o disco montado: /run/media/[deck/]*/Emulation/roms/{gamecube,gc}/ (solo se LEE)
# En 2-4 vale cualquier *.iso o *.gcm cuyo ID sea SG4JDA; si no hay ninguna de SCON4, la primera G4NJDA de 2-3 (y lo dice el .log).
# Si no encuentra nada, un aviso en español e inglés con esas carpetas (ventana con zenity/kdialog si los hay, y el .log).
# Para GNT4 en Steam: Propiedades → Opciones de lanzamiento «SCON4_ISO=/ruta/a/G4NJDA.iso %command%».
# El binario: SCON4_BIN, <carpeta>/scon4-core (este guion dentro del dist) o <carpeta>/scon4/scon4-core (el dist copiado en <carpeta>/scon4/).
# Variables que fija (si no vienen ya puestas, salvo las dos primeras, que siempre van):
#   SCON4_VENTANA_COMPLETA=1   pantalla completa desde el arranque (con gamescope, 1280×800 nativos; sin esto, 1280×960 reducida a 1067×800)
#   SCON4_VENTANA_RATON=0      ni ratón ni tacto: Steam Input hace del panel derecho un ratón y movía el puntero sobre el menú
#   SCON4_VENTANA_DIR          <carpeta>/datos (cachés de aurora y de Mesa: la primera partida compila los sombreadores)
#   SCON4_UNIMPL=tolerant      como en las sesiones del PC
# Con GRABAR=1 (por defecto) deja en <carpeta>/registros/AAAAMMDD-HHMMSS.{log,grabacion,frames}: lo que dice el port, lo pulsado
# (se reproduce con SCON4_PAD_REPLAY) y el registro por frame (SCON4_PAD_LOG), para poder repetir un fallo. GRABAR=0, solo el .log.
# Lo demás, como siempre: mandos.ini y entreno.ini en ~/.config/scon4/ (sin mandos.ini, el perfil de serie del mando de la Deck), la
# tarjeta en ~/.local/share/scon4/tarjeta/. Sonido, tarjeta y vídeos encendidos (ventana visible). Salir: toque de Back → «Salir del port»
# (o Back + Start mantenidos), o cerrar el juego desde Steam.
set -u
DIR=$(cd "$(dirname "$(readlink -f "$0")")" && pwd)
BIN=${SCON4_BIN:-}
if [[ -z $BIN ]]; then BIN=$DIR/ronin-iv-core; [[ -x $BIN ]] || BIN=$DIR/ronin-iv/ronin-iv-core; fi
DATOS_USR=${XDG_DATA_HOME:-${HOME:-~}/.local/share}/scon4/iso
id_disco() { head -c 6 -- "$1" 2> /dev/null | tr -d '\0'; } # el ID de la cabecera del disco de GameCube (0x000: código de juego + editor)
buscar_iso() { # $1 = ID; las carpetas 2-4 de la cabecera; la primera ruta legible con ese ID
    local c
    shopt -s nullglob nocaseglob
    for c in "$DIR"/iso/*.{iso,gcm} "$DATOS_USR"/*.{iso,gcm} \
             /run/media/*/Emulation/roms/{gamecube,gc}/*.{iso,gcm} /run/media/*/*/Emulation/roms/{gamecube,gc}/*.{iso,gcm}; do
        [[ $1 == G4NJDA && $c == /run/media/* ]] && continue # GNT4 solo de las carpetas propias del port
        [[ -f $c && -r $c && $(id_disco "$c") == "$1" ]] && { shopt -u nullglob nocaseglob; echo "$c"; return 0; }
    done
    shopt -u nullglob nocaseglob
    return 1
}
ISO=${1:-${SCON4_ISO:-}}
ORIGEN=argumento
if [[ -z $ISO ]]; then
    ORIGEN=busqueda
    ISO=$(buscar_iso SG4JDA) || { ISO=$(buscar_iso G4NJDA) && ORIGEN="búsqueda (no hay SCON4: GNT4)"; } || ISO=
fi
REG=$DIR/registros
mkdir -p "$REG" "$DIR/datos" "$DIR/iso" 2> /dev/null # iso/: que se vea dónde dejar la ISO
n=$(date +%Y%m%d-%H%M%S)
LOG=$REG/$n.log
aviso() { # al .log y, si hay escritorio, una ventana de aviso (sin terminal en el modo Juego no se vería nada)
    echo "ronin-iv.sh: $*" | tee -a "$LOG" >&2
    command -v zenity > /dev/null 2>&1 && zenity --error --no-wrap --text="Rōnin IV: $*" > /dev/null 2>&1
    command -v kdialog > /dev/null 2>&1 && ! command -v zenity > /dev/null 2>&1 && kdialog --error "Rōnin IV: $*" > /dev/null 2>&1
    exit 1
}
[[ -x $BIN ]] || aviso "no encuentro el port en $BIN (SCON4_BIN)"
if [[ -z $ISO ]]; then
    aviso "no encuentro la ISO de SCON4 (SG4JDA). Copia tu ISO (cualquier nombre, .iso) a una de estas carpetas:
  $DIR/iso/
  $DATOS_USR/
o dila con SCON4_ISO=/ruta/al.iso (en Steam: Opciones de lanzamiento «SCON4_ISO=/ruta/al.iso %command%»).
--
SCON4 disc image (SG4JDA) not found. Copy your ISO (any name, .iso) to one of these folders:
  $DIR/iso/
  $DATOS_USR/
or set SCON4_ISO=/path/to.iso (in Steam: Launch Options «SCON4_ISO=/path/to.iso %command%»)."
fi
[[ -f $ISO && -r $ISO ]] || aviso "no puedo leer la ISO «$ISO» / cannot read the disc image «$ISO»"
case $(id_disco "$ISO") in
    SG4JDA|G4NJDA) ;;
    *) aviso "«$ISO» no es SCON4 (SG4JDA) ni GNT4 (G4NJDA): ID «$(id_disco "$ISO" | tr -cd '[:print:]')» / not a SCON4 or GNT4 disc image" ;;
esac
export SCON4_VENTANA_COMPLETA=1 SCON4_VENTANA_RATON=0
export SCON4_VENTANA_DIR=${SCON4_VENTANA_DIR:-$DIR/datos}
export SCON4_UNIMPL=${SCON4_UNIMPL:-tolerant} SCON4_UNIMPL_MAX_CALLS=${SCON4_UNIMPL_MAX_CALLS:-100000000}
if [[ ${GRABAR:-1} == 1 ]]; then
    export SCON4_PAD_RECORD=${SCON4_PAD_RECORD:-$REG/$n.grabacion} SCON4_PAD_LOG=${SCON4_PAD_LOG:-$REG/$n.frames}
fi
{
    echo "# ronin-iv.sh $n: $BIN boot $ISO --ventana --mando (ISO $(id_disco "$ISO"), por $ORIGEN)"
    echo "# $(uname -sr); $(. /etc/os-release 2>/dev/null; echo "${PRETTY_NAME:-?} ${VERSION_ID:-}"); gamescope: ${GAMESCOPE_WAYLAND_DISPLAY:-no}; SteamDeck=${SteamDeck:-}; SDL_VIDEO_DRIVER=${SDL_VIDEO_DRIVER:-}"
} >> "$LOG"
cd "$DIR" || exit 1
exec "$BIN" boot "$ISO" --ventana --mando >> "$LOG" 2>&1
