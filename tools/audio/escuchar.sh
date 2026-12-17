#!/usr/bin/env bash
# RKO (20/11/26 06:57) — T8.17 (C): EL KIT DE ESCUCHA. Genera con un binario dado un juego de WAV del port con el sonido encendido (escenarios grabados de
# build/ref_sonido, sin ventana visible ni dispositivo de audio) y un informe de niveles en texto de cada uno (tools/audio/niveles.py), para
# escucharlos con el usuario y compararlos con Dolphin (T8.18). Sale de build/t816/c/esc.sh, sin rutas de tramo.
#
#   tools/audio/escuchar.sh [-o CARPETA] [-j N] [--ventana] [--solo N1,N2…] [--variantes V1,V2…] [--lista FICHERO] BIN
#
#   BIN            scon4-core (con --ventana, el de la build linux-gcc-ventana: arranca con la ventana OCULTA y aurora nulo)
#   -o CARPETA     dónde (por defecto build/escuchar_t817). TODO lo que genera queda dentro: los WAV en la raíz, registros y detalle en
#                  CARPETA/datos/, temporales en CARPETA/.tmp (TMPDIR, la carpeta de la ventana y el semáforo). No borra nada: si un WAV
#                  ya existe, lo reescribe el juego.
#   -j N           ejecuciones a la vez (2 por defecto). Cada una con tools/aislar.sh -m 3G y una ranura del semáforo SLOTS (por defecto
#                  CARPETA/.tmp/slots con N ranuras; SLOTS=carpeta compartida —con su fichero n— para repartir con otras pasadas).
#   --solo         solo esos escenarios del juego (nombres de la primera columna de la lista)
#   --variantes    cuáles, de: completo (música + efectos), solo_efectos (SCON4_AUDIO_MUSICA=0), solo_musica (SCON4_AUDIO_EFECTOS=0),
#                  sin_aux (los auxiliares apagados: $SIN_AUX_ENV, por defecto «SCON4_AUDIO_AUX=0»). Por defecto esas cuatro. A
#                  petición, lineal (el remuestreo 2 → 3 lineal de T8.16 en vez del FIR: SCON4_AUDIO_REMUESTREO=lineal), para comparar.
#   --lista F      otra lista de escenarios (formato de LISTA, abajo: «nombre escenario frames [VAR=VALOR…]» por línea; # comenta)
#
# Cada WAV: CARPETA/<nombre>[_<variante>].wav («completo» sin sufijo); en CARPETA/datos/ su .log, .rc (4 = tope de frames, lo normal),
# .frames (SCON4_PAD_LOG), .traza (arranques y cortes de voz; solo «completo») y .niveles.txt (el detalle). CARPETA/niveles.txt: una línea por
# WAV (pico, RMS, recortes, silencio, percentiles) y CARPETA/LEEME.txt: binario, revisión, hora, escenarios y lo que falló.
# REGLAS: SDL_AUDIO_DRIVER=dummy siempre; sin SCON4_TARJETA (ninguna tarjeta ni partida del usuario); sin ventana visible (con --ventana,
# SCON4_VENTANA_OCULTA=1); nada fuera de CARPETA (ni /tmp ni ~/.config: SCON4_ENTRENO_INI apunta a CARPETA/.tmp y no se escribe). Repetible:
# el mismo binario da los mismos WAV byte a byte (T8.16), con y sin --ventana.
set -u
R=$(cd "$(dirname "${BASH_SOURCE[0]}")/../.." && pwd)

# nombre  escenario (build/ref_sonido/esc/<escenario>/real.tsv)  frames  [VAR=VALOR…]
LISTA_DEFECTO='
menu_vscom        vscom              3000   # menús de GNT4 hasta el combate contra la CPU
combate_kak_nej   chr_vs_kak_nej     3000   # Kakashi contra Neji: golpes, especiales y gritos
combate_gar_jir   chr_vs_gar_jir     3000   # Gaara contra Jiraiya
combate_loc_gai   chr_vs_loc_gai     3000   # Rock Lee contra Gai
historia          modo_historia      9000   # el modo historia de GNT4 (escenas y combate)
sonido_sg4        sg4_modo_extra_sonido 3500 # el sound test de SCON4
aux_entreno_sg4   sg4_entreno        3000   # con auxiliares: la reverb (A) y el eco (B) que el juego manda desde el frame ≈ 1915 (censo de T8.17)
aux_3mc_tiempo    modo_3mc_tiempo    6000   # con auxiliares desde el frame ≈ 3190: el escenario que más manda a la reverb (3 contra 3 de GNT4)
'

sal=$R/build/escuchar_t817 jobs=2 ventana=0 solo= variantes=completo,solo_efectos,solo_musica,sin_aux lista=
while [[ $# -gt 0 ]]; do
    case $1 in
        -o) sal=$2; shift 2 ;;
        -j) jobs=$2; shift 2 ;;
        --ventana) ventana=1; shift ;;
        --solo) solo=$2; shift 2 ;;
        --variantes) variantes=$2; shift 2 ;;
        --lista) lista=$2; shift 2 ;;
        -h|--help) awk 'NR > 1 && /^set -u/ {exit} NR > 1' "${BASH_SOURCE[0]}"; exit 0 ;;
        -*) echo "escuchar: opción desconocida $1 (--help)" >&2; exit 2 ;;
        *) break ;;
    esac
done
[[ $# -eq 1 ]] || { echo "uso: tools/audio/escuchar.sh [-o CARPETA] [-j N] [--ventana] [--solo …] [--variantes …] [--lista F] BIN" >&2; exit 2; }
bin=$(realpath "$1")
[[ -x $bin ]] || { echo "escuchar: $1 no es un ejecutable" >&2; exit 2; }
[[ $jobs =~ ^[1-9][0-9]*$ ]] || { echo "escuchar: -j N con N ≥ 1" >&2; exit 2; }
for v in ${variantes//,/ }; do
    case $v in completo|solo_efectos|solo_musica|sin_aux|lineal) ;; *) echo "escuchar: variante desconocida «$v»" >&2; exit 2 ;; esac
done
if [[ -n $lista ]]; then texto=$(cat "$lista") || exit 2; else texto=$LISTA_DEFECTO; fi
mkdir -p "$sal" || exit 2
sal=$(realpath "$sal")
tmp=$sal/.tmp datos=$sal/datos
mkdir -p "$tmp/vdir" "$datos" || exit 2
SLOTS=${SLOTS:-$tmp/slots}
mkdir -p "$SLOTS"; [[ -f $SLOTS/n ]] || echo "$jobs" > "$SLOTS/n"
SIN_AUX_ENV=${SIN_AUX_ENV:-SCON4_AUDIO_AUX=0}

# una ejecución: nombre escenario frames salida(sin extensión) traza(0/1) [VAR=VALOR…]
una() {
    local nom=$1 esc=$2 fr=$3 o=$4 traza=$5; shift 5
    local iso=G4NJDA; case $esc in sg4_*|*_sg4) iso=SG4JDA ;; esac
    local tab=$R/build/ref_sonido/esc/$esc/real.tsv
    if [[ ! -f $tab ]]; then echo "falta la tabla $tab" > "$o.log"; echo 99 > "$o.rc"; return; fi
    local args=() venv=() tenv=()
    [[ $ventana == 1 ]] && args=(--ventana) venv=(SCON4_VENTANA_OCULTA=1 SCON4_AURORA_BACKEND=nulo)
    [[ $traza == 1 ]] && tenv=(SCON4_AUDIO_EFECTOS_TRAZA="$o.traza")
    while :; do
        local k i fd
        k=$(cat "$SLOTS/n" 2>/dev/null || echo "$jobs")
        if flock -n -x "$SLOTS/prio.lock" true; then
            for i in $(seq 1 "$k"); do
                exec {fd}>"$SLOTS/$i.lock"
                if flock -n "$fd"; then
                    env -u SCON4_TARJETA -u SCON4_VISOR -u SCON4_VENTANA -u SCON4_AUDIO_SDL -u SCON4_AUDIO_SIN_HUECO -u SCON4_AUDIO_EFECTOS \
                        -u SCON4_AUDIO_MUSICA -u SCON4_AUDIO_EFECTOS_TRAZA -u SCON4_AUDIO_AUX -u SCON4_AUDIO_REMUESTREO -u SCON4_PAD_LIVE -u SCON4_PAD_RECORD -u SCON4_GXFIFO -u SCON4_GXFIFO_DFF \
                        SDL_AUDIO_DRIVER=dummy TMPDIR="$tmp" SCON4_SONIDO=1 SCON4_AUDIO_WAV="$o.wav" SCON4_AUDIO_DIAG=1 \
                        SCON4_PAD_REPLAY="$tab" SCON4_PAD_LOG="$o.frames" SCON4_PAD_HEAP=1 SCON4_UNIMPL=tolerant SCON4_UNIMPL_MAX_CALLS=100000000 \
                        SCON4_MAX_FRAMES="$fr" SCON4_VENTANA_DIR="$tmp/vdir/$nom-$i" SCON4_ENTRENO_INI="$tmp/entreno_vacio.ini" \
                        "${venv[@]}" "${tenv[@]}" "$@" \
                        "$R/tools/aislar.sh" -m 3G bash -c "cd $R && exec setarch $(uname -m) -R timeout -k 5 2400 $bin boot $R/orig/$iso/$iso.iso ${args[*]}" \
                        > "$o.log" 2>&1
                    echo $? > "$o.rc"
                    exec {fd}>&-
                    return
                fi
                exec {fd}>&-
            done
        fi
        sleep 2
    done
}

t_ini=$(date '+%d/%m/%y %H:%M:%S')
pids=() hechos=()
while read -r nom esc fr resto; do
    [[ -z ${nom:-} || $nom == \#* ]] && continue
    resto=${resto%%#*}
    read -ra extra <<< "$resto"
    if [[ -n $solo && ",$solo," != *",$nom,"* ]]; then continue; fi
    for v in ${variantes//,/ }; do
        venv=() suf=_$v traza=0
        case $v in
            completo) suf= traza=1 ;;
            solo_efectos) venv=(SCON4_AUDIO_MUSICA=0) ;;
            solo_musica) venv=(SCON4_AUDIO_EFECTOS=0) ;;
            sin_aux) read -ra venv <<< "$SIN_AUX_ENV" ;;
            lineal) venv=(SCON4_AUDIO_REMUESTREO=lineal) ;;
        esac
        base=$nom$suf
        una "$nom" "$esc" "$fr" "$datos/$base" "$traza" "${extra[@]}" "${venv[@]}" &
        pids+=($!) hechos+=("$base $esc $fr ${venv[*]} ${extra[*]}")
        # como mucho -j (más uno en espera de ranura) lanzadas a la vez: las demás esperan aquí, por PID
        while [[ $(jobs -rp | wc -l) -gt $jobs ]]; do wait -n; done
    done
done <<< "$texto"
for p in "${pids[@]}"; do wait "$p"; done

# los WAV a la raíz, los niveles y el índice
mal=()
for h in "${hechos[@]}"; do
    base=${h%% *}
    rc=$(cat "$datos/$base.rc" 2>/dev/null || echo "?")
    if [[ $rc != 4 && $rc != 0 ]] || [[ ! -s $datos/$base.wav ]]; then mal+=("$base rc=$rc"); continue; fi
    mv -f "$datos/$base.wav" "$sal/$base.wav"
    python3 -I "$R/tools/audio/niveles.py" "$sal/$base.wav" > "$datos/$base.niveles.txt"
done
wavs=()
for h in "${hechos[@]}"; do [[ -f $sal/${h%% *}.wav ]] && wavs+=("$sal/${h%% *}.wav"); done
[[ ${#wavs[@]} -gt 0 ]] && python3 -I "$R/tools/audio/niveles.py" --resumen "${wavs[@]}" > "$sal/niveles.txt"
{
    echo "# escuchar.sh: $t_ini → $(date '+%d/%m/%y %H:%M:%S')"
    echo "# binario: $bin ($(stat -c '%y' "$bin" | cut -c1-19))"
    echo "# revisión: $(git -C "$R" rev-parse --short HEAD 2>/dev/null) $(git -C "$R" status --porcelain 2>/dev/null | grep -q . && echo '(con cambios sin versionar)')"
    echo "# ventana: $([[ $ventana == 1 ]] && echo 'oculta (aurora nulo)' || echo 'no')"
    echo "# WAV a 48 043 Hz, 16 bits, estéreo; sin las opciones del menú (volúmenes, silencio). Niveles: niveles.txt y datos/*.niveles.txt"
    echo "# wav  escenario  frames  variables"
    for h in "${hechos[@]}"; do echo "$h"; done
    [[ ${#mal[@]} -gt 0 ]] && { echo "# FALLARON (mirar datos/<nombre>.log):"; printf '%s\n' "${mal[@]}"; }
} > "$sal/LEEME.txt"
echo "escuchar: ${#wavs[@]} WAV en $sal (niveles.txt, LEEME.txt)$([[ ${#mal[@]} -gt 0 ]] && echo "; FALLAN ${#mal[@]}: ${mal[*]}")"
[[ ${#mal[@]} -eq 0 ]]
