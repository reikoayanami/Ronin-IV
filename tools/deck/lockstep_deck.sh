#!/usr/bin/env bash
# RKO (24/11/26 19:27) — T8.27 (C): el lockstep L1 en la Steam Deck (o en cualquier máquina sin el repo): lo mismo que tools/verify/lockstep.sh
# (mismo entorno por ejecución, misma comparación con tools/verify/lockstep.py), pero solo con bash, coreutils, util-linux (setarch) y
# python3, todo lo que trae SteamOS: sin systemd-run (aislar.sh), sin flock ni xargs, sin el repo. Lo prepara tools/deck/kit.sh: una carpeta
# con este guion, lockstep.py y la referencia de unos pocos escenarios (ref/t580: la de T5.80; ref/sonido: build/ref_sonido).
# Uso: lockstep_deck.sh [-j N] [--sonido] [--variantes sin0,ven] [ESCENARIO …]
#   -j N          ejecuciones a la vez (por defecto 2: la Deck tiene 4 núcleos y 16 GB)
#   --sonido      la pasada «con sonido» (SCON4_SONIDO=1, SDL_AUDIO_DRIVER=dummy: no suena) frente a ref/sonido
#   --variantes   sin0 (sin ventana: SCON4_PAD_LOG byte a byte igual a la referencia), sin (FIFO y gxdec, sin aurora), nulo (aurora con el
#                 backend Null de Dawn), ven (aurora con Vulkan, ventana OCULTA: necesita una sesión gráfica, ver abajo). Por defecto sin0,ven
#   ESCENARIO …   por defecto, todos los de la referencia cuya ISO esté
# Variables: BIN (por defecto <carpeta>/../scon4/scon4-core o <carpeta>/scon4/scon4-core: el dist de tools/deck/construir.sh) para todas las
#   variantes (BIN_SIN y BIN_VEN, si se quieren distintos); ISOS (carpeta con G4NJDA.iso y/o SG4JDA.iso; por defecto <carpeta>/../iso o
#   <carpeta>/iso; sin SG4JDA.iso ahí, la SCON4*.iso de EmuDeck en /run/media/…/Emulation/roms/{gamecube,gc}/, solo leída); SAL (por defecto <carpeta>/res/AAAAMMDD-HHMMSS[-sonido]); TOPE (s por ejecución, 2400).
# La variante ven necesita dónde abrir la ventana (oculta, no se ve nada): si no hay DISPLAY ni WAYLAND_DISPLAY (p. ej. por SSH), se usa
#   la sesión del usuario si existe (/run/user/UID/wayland-N o el X :0) y lo dice; si no hay ninguna, ven sale con error de aurora.
# Salida: SAL/esc/<n>/<variante>.{frames,fifo,log,unimpl.tsv,rc,tiempo}, SAL/lockstep.txt (el veredicto: IGUAL/DISTINTO) y SAL/resumen.txt
#   (máquina, binario, tiempos). Código: 0 todo IGUAL, 1 algo DISTINTO o que falta, 2 uso, 77 falta el binario, la ISO o la referencia.
# Los stubs ya portados que la referencia de T5.80 aún cuenta (los de la regresión corta de T8.27) van en --unimpl-portadas, como en el PC.
set -uo pipefail
DIR=$(cd "$(dirname "$(readlink -f "$0")")" && pwd)
jobs=2 vars=sin0,ven sonido=0 sel=()
while [[ $# -gt 0 ]]; do
    case $1 in
        -j) jobs=${2:?}; shift 2 ;;
        --sonido) sonido=1; shift ;;
        --variantes) vars=${2:?}; shift 2 ;;
        -h|--help) sed -n '2,/^set -uo/p' "$0" | sed '$d'; exit 0 ;;
        -*) echo "lockstep_deck.sh: opción desconocida $1" >&2; exit 2 ;;
        *) sel+=("$1"); shift ;;
    esac
done
for v in ${vars//,/ }; do
    case $v in sin0|sin|nulo|ven) ;; *) echo "lockstep_deck.sh: variante $v no vale (sin0 | sin | nulo | ven)" >&2; exit 2 ;; esac
done
primero() { for c in "$@"; do [[ -e $c ]] && { echo "$c"; return; }; done; echo "$1"; }
BIN=${BIN:-$(primero "$DIR/../ronin-iv/ronin-iv-core" "$DIR/ronin-iv/ronin-iv-core" "$DIR/../scon4/scon4-core" "$DIR/scon4/scon4-core")}  # RKO (17/12/26 18:49) — Rōnin IV (y el dist viejo)
BIN_SIN=${BIN_SIN:-$BIN} BIN_VEN=${BIN_VEN:-$BIN}
ISOS=${ISOS:-$(primero "$DIR/../iso" "$DIR/iso")}
if [[ $sonido == 1 ]]; then REF=${REF:-$DIR/ref/sonido}; nref=ref_sonido; portadas=h4m_play
else REF=${REF:-$DIR/ref/t580}; nref=T5.80; portadas=AIInit,AISetDSPSampleRate,ARAlloc,ARInit,ARQInit,OSRegisterVersion,fn_80089244,h4m_play; fi
SAL=${SAL:-$DIR/res/$(date +%Y%m%d-%H%M%S)$([[ $sonido == 1 ]] && echo -sonido)}
for v in ${vars//,/ }; do
    case $v in sin0|sin) b=$BIN_SIN ;; *) b=$BIN_VEN ;; esac
    [[ -x $b ]] || { echo "lockstep_deck.sh: SALTA (77): falta el binario $b (BIN)"; exit 77; }
done
[[ -f $REF/lote_real.txt && -d $REF/esc ]] || { echo "lockstep_deck.sh: SALTA (77): falta la referencia $REF"; exit 77; }
[[ -f $DIR/lockstep.py ]] || { echo "lockstep_deck.sh: SALTA (77): falta $DIR/lockstep.py"; exit 77; }
command -v python3 > /dev/null || { echo "lockstep_deck.sh: SALTA (77): sin python3"; exit 77; }
iso_de() { case "$1" in sg4_*|*_sg4) echo SG4JDA ;; *) echo G4NJDA ;; esac; }
# la ruta de la ISO de un escenario: ISOS/<id>.iso o, para SCON4, la de EmuDeck en la microSD (solo se lee; mismo sha1 que la nuestra)
iso_ruta() {
    local id; id=$(iso_de "$1")
    if [[ -f $ISOS/$id.iso ]]; then echo "$ISOS/$id.iso"; return; fi
    if [[ $id == SG4JDA ]]; then
        shopt -s nullglob nocaseglob
        local c; for c in /run/media/*/Emulation/roms/{gamecube,gc}/SCON4*.iso /run/media/*/*/Emulation/roms/{gamecube,gc}/SCON4*.iso; do
            [[ -f $c ]] && { shopt -u nullglob nocaseglob; echo "$c"; return; }; done
        shopt -u nullglob nocaseglob
    fi
    echo "$ISOS/$id.iso"
}
mkdir -p "$SAL" || exit 2
SAL=$(cd "$SAL" && pwd)
: > "$SAL/entreno_vacio.ini"
# los escenarios: los pedidos o los de la referencia (con su ISO): los de SCON4 primero (los ports son para SCON4, decisión del usuario del
# 24/11/26) y dentro de cada ISO los largos primero
todos=$(grep -v '^\s*$' "$REF/lote_real.txt" | grep -v '^#' | awk '{s = ($1 ~ /^sg4_|_sg4$/) ? 1 : 0; print s, $3, $1}' |
    sort -k1,1nr -k2,2nr | awk '{print $3, $2}')
: > "$SAL/lista.txt"
while read -r n fr; do
    [[ -d $REF/esc/$n ]] || continue
    if [[ ${#sel[@]} -gt 0 ]]; then
        printf '%s\n' "${sel[@]}" | grep -qx "$n" || continue
    elif [[ ! -f $(iso_ruta "$n") ]]; then
        continue
    fi
    echo "$n $fr" >> "$SAL/lista.txt"
done <<< "$todos"
for n in "${sel[@]}"; do grep -q "^$n " "$SAL/lista.txt" || { echo "lockstep_deck.sh: $n no está en la referencia $REF" >&2; exit 2; }; done
[[ -s $SAL/lista.txt ]] || { echo "lockstep_deck.sh: SALTA (77): ningún escenario de la referencia tiene su ISO en $ISOS"; exit 77; }
while read -r n fr; do
    f=$(iso_ruta "$n")
    [[ -f $f ]] || { echo "lockstep_deck.sh: SALTA (77): falta $f (escenario $n)"; exit 77; }
done < "$SAL/lista.txt"
# la sesión gráfica para ven/nulo (ventana oculta) si no viene en el entorno (SSH)
grafico=()
if [[ ,$vars, == *,ven,* || ,$vars, == *,nulo,* ]] && [[ -z ${DISPLAY:-} && -z ${WAYLAND_DISPLAY:-} ]]; then
    rd=${XDG_RUNTIME_DIR:-/run/user/$(id -u)}
    wl=; for c in "$rd"/wayland-[0-9]; do [[ -S $c ]] && { wl=${c##*/}; break; }; done
    if [[ -n $wl ]]; then grafico=(XDG_RUNTIME_DIR="$rd" WAYLAND_DISPLAY=$wl)
    elif [[ -S /tmp/.X11-unix/X0 ]]; then grafico=(XDG_RUNTIME_DIR="$rd" DISPLAY=:0)
    fi
    echo "lockstep_deck.sh: sin DISPLAY ni WAYLAND_DISPLAY; para ven/nulo uso: ${grafico[*]:-ninguna (ven/nulo fallarán)}"
fi
# una ejecución: el mismo entorno que tools/verify/lockstep.sh --uno (sin aislar.sh ni ranuras)
uno() {
    local n=$1 var=$2 fr=$3 d o bin args=() venv=() gx=() senv=() rc t0
    d=$SAL/esc/$n; mkdir -p "$d"; o=$d/$var
    case $var in
        sin0|sin) bin=$BIN_SIN ;;
        nulo|ven) bin=$BIN_VEN; args=(--ventana)
            venv=(SCON4_VENTANA_OCULTA=1 SCON4_AURORA_BACKEND=$([[ $var == nulo ]] && echo nulo || echo vulkan) "${grafico[@]}") ;;
    esac
    [[ $var != sin0 ]] && gx=(SCON4_GXFIFO=bufer "SCON4_GXFIFO_LOG=$o.fifo" SCON4_GXFIFO_GXDEC=1 SCON4_PAD_FIFO=1)
    [[ $sonido == 1 ]] && senv=(SCON4_SONIDO=1 SDL_AUDIO_DRIVER=dummy)
    t0=$(date +%s.%N)
    env -u SCON4_VISOR -u SCON4_VISOR_CAPTURAS -u SCON4_FRAMEDATA -u SCON4_VENTANA -u SCON4_GXFIFO_DFF -u SCON4_GXFIFO \
        -u SCON4_GXFIFO_LOG -u SCON4_GXFIFO_GXDEC -u SCON4_GXFIFO_LIMITE -u SCON4_PAD_FIFO -u SCON4_PAD_DUMP -u SCON4_PAD_LIVE \
        -u SCON4_PAD_RECORD -u SCON4_SEED -u SCON4_AURORA_BACKEND -u SCON4_VENTANA_CAPTURAS -u SCON4_VENTANA_TSV -u SCON4_SONIDO \
        -u SCON4_MUSYX -u SCON4_TARJETA -u SCON4_VIDEOS -u SCON4_PAD_VIDEO -u SCON4_AUDIO_SDL -u SCON4_AUDIO_WAV -u SCON4_AUDIO_SIN_HUECO \
        -u SCON4_AUDIO_BUFER -u SCON4_AUDIO_DIAG -u SCON4_DTK_TRAZA -u SCON4_VENTANA_COMPLETA -u SCON4_VENTANA_RATON -u SCON4_MANDOS \
        SCON4_PAD_REPLAY="$REF/esc/$n/real.tsv" SCON4_PAD_LOG="$o.frames" SCON4_PAD_HEAP=1 \
        SCON4_UNIMPL=tolerant SCON4_UNIMPL_MAX_CALLS=100000000 SCON4_MAX_FRAMES="$fr" SCON4_UNIMPL_REPORT="$o.unimpl.tsv" \
        SCON4_VENTANA_DIR="$SAL/datos/$var" SCON4_ENTRENO_INI="$SAL/entreno_vacio.ini" "${gx[@]}" "${venv[@]}" "${senv[@]}" \
        setarch "$(uname -m)" -R timeout -k 5 "${TOPE:-2400}" "$bin" boot "$(iso_ruta "$n")" "${args[@]}" > "$o.log" 2>&1
    rc=$?
    echo "$rc" > "$o.rc"
    python3 -I -c "import sys; print(f'{float(sys.argv[2]) - float(sys.argv[1]):.1f}')" "$t0" "$(date +%s.%N)" > "$o.tiempo"
    echo "$n $var rc=$rc $(cat "$o.tiempo")s últ=$(grep PAD-ESCENA "$o.log" | tail -1 | cut -c1-100)" | tee -a "$SAL/ejecuciones.out"
}
{
    echo "lockstep_deck.sh $(date '+%d/%m/%y %H:%M:%S') variantes=$vars sonido=$sonido -j $jobs escenarios=$(wc -l < "$SAL/lista.txt")"
    echo "máquina: $(uname -nrm); $(. /etc/os-release 2>/dev/null; echo "${PRETTY_NAME:-?} ${VERSION_ID:-}"); $(grep -m1 'model name' /proc/cpuinfo | cut -d: -f2-)"
    echo "glibc: $(getconf GNU_LIBC_VERSION 2>/dev/null); python3: $(python3 -V 2>&1)"
    echo "BIN_SIN=$BIN_SIN ($(sha256sum "$BIN_SIN" | cut -c1-16)) BIN_VEN=$BIN_VEN; ISOS=$ISOS; REF=$REF"
} | tee "$SAL/resumen.txt"
t0=$SECONDS
corriendo=()
while read -r n fr; do
    for v in ${vars//,/ }; do
        while [[ ${#corriendo[@]} -ge $jobs ]]; do # espera a que acabe alguna (por PID)
            wait -n 2> /dev/null || true
            vivos=(); for p in "${corriendo[@]}"; do kill -0 "$p" 2> /dev/null && vivos+=("$p"); done; corriendo=("${vivos[@]}")
        done
        uno "$n" "$v" "$fr" & corriendo+=($!)
    done
done < "$SAL/lista.txt"
for p in "${corriendo[@]}"; do wait "$p"; done
echo "ejecuciones: $((SECONDS - t0)) s de reloj" | tee -a "$SAL/resumen.txt"
python3 -I "$DIR/lockstep.py" --sal "$SAL" --ref "$REF" --lista "$SAL/lista.txt" --variantes "$vars" --unimpl-portadas "$portadas" \
    --nombre-ref "$nref" --tsv "$SAL/lockstep.tsv" | tee "$SAL/lockstep.txt"
rc=${PIPESTATUS[0]}
echo "veredicto: $([[ $rc == 0 ]] && echo 'TODO IGUAL' || echo "ALGO DISTINTO O QUE FALTA (código $rc)"); salida en $SAL" | tee -a "$SAL/resumen.txt"
exit "$rc"
