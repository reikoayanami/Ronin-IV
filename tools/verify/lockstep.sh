#!/usr/bin/env bash
# RKO (07/11/26 08:09) — T7.19 (A): el lockstep L1 con imagen (docs/f7/verificacion.md §4.1; ADR 006): los escenarios de la regresión de T5.80
# (build/t580/rev/lote_real.txt, 75) en cuatro variantes, comparados frame a frame entre sí y con la referencia de T5.80
# (build/t580/rev/esc/<n>/real.*), con tools/verify/lockstep.py. Sale de las recetas de build/t718/rev/ (esc.sh, lote.sh, slot.sh y
# cmp_lockstep.py, de T7.14 C en adelante).
# Uso: tools/verify/lockstep.sh [-j N] [--sonido] [--variantes L] [--entorno VAR=VALOR]… [--comparar] [ESCENARIO …]
#   -j N            ejecuciones a la vez (por defecto 3), cada una con tools/aislar.sh -m 3G y una ranura del semáforo SLOTS
#   --variantes L   lista separada por comas de (por defecto todas, en este orden):
#                     sin0  BIN_SIN sin --ventana y sin FIFO: las condiciones de T5.80; SCON4_PAD_LOG tiene que salir BYTE A BYTE como
#                           la referencia (sin SCON4_PAD_FIFO el registro no cambia)
#                     sin   BIN_SIN sin --ventana («port sin aurora»), FIFO en búfer con gxdec (SCON4_GXFIFO_GXDEC=1) y SCON4_PAD_FIFO=1
#                     nulo  BIN_VEN --ventana oculta con aurora sobre el backend Null de Dawn (SCON4_AURORA_BACKEND=nulo), como «sin»
#                     ven   BIN_VEN --ventana oculta con aurora sobre Vulkan (SCON4_AURORA_BACKEND=vulkan), como «sin»
#   --entorno VAR=VALOR  (repetible; RKO 14/11/26 09:03 — T8.1 B) esa variable en TODAS las ejecuciones de la pasada, después de las
#                   del guion y de EXTRA_ENV (manda sobre ellas); el valor puede llevar espacios. Ej.: --entorno SCON4_SONIDO=1 (las pasadas
#                   «con sonido»: la comparación con la referencia de T5.80 sale DISTINTA, es lo esperado). Sin ella, nada cambia (salvo que
#                   SCON4_SONIDO del entorno de quien llama ya no se cuela: se quita como las demás SCON4_*).
#                   RKO (15/11/26 15:18) — T8.4 (orq): SCON4_TARJETA también se quita (el lockstep es sin tarjeta, la «bomba nula»).
#   --sonido        (RKO 19/11/26 17:24 — T8.15 A) la pasada «con sonido»: cada ejecución lleva SCON4_SONIDO=1 y SDL_AUDIO_DRIVER=dummy
#                   (antes de las --entorno, que mandan sobre ellas), quita del entorno de quien llama SCON4_AUDIO_SDL, SCON4_AUDIO_WAV,
#                   SCON4_AUDIO_SIN_HUECO, SCON4_AUDIO_BUFER, SCON4_AUDIO_DIAG y SCON4_DTK_TRAZA, y REF pasa a ser por defecto
#                   build/ref_sonido (la referencia «con sonido» de los 75, generada en T8.15 con el binario de T8.14: dos pasadas sin0
#                   byte a byte iguales; sus tablas del mando son las MISMAS de T5.80, enlaces a build/t580/rev/esc/<n>/real.tsv). Mismas
#                   cuatro variantes y misma comparación: sin0 byte a byte igual a la referencia; sin, nulo y ven, columnas 1-7 iguales a
#                   ella (decisión técnica 2 de la ADR 007: encendido igual con y sin ventana y con cualquier backend). --unimpl-portadas
#                   no hace falta (la referencia ya es del port con esos stubs portados). Ej.: SLOTS=build/t815/slots
#                   tools/verify/lockstep.sh --sonido -j 3. Con dispositivo (sin sonar): --sonido --entorno SCON4_AUDIO_SDL=1.
#                   Sin --sonido, nada cambia.
#   --videos        (RKO 23/11/26 21:33 — T8.24 B) los escenarios con los VÍDEOS (build/ref_videos: G4NJDA sin mando hasta pasada la 2.ª
#                   escena 1 y START en los logotipos / en la apertura antes y después de 10 fotogramas; tablas ancladas de
#                   tools/pad/videos_g4_*.pad): --sonido (la AI DMA del vídeo solo existe con el sonido) y además SCON4_VIDEOS=1,
#                   SCON4_PAD_VIDEO=1 (la columna del vídeo, la última de SCON4_PAD_LOG) y SCON4_SEED=0x12345678 (la misma semilla
#                   que el T-DOL de Dolphin), delante de las --entorno; REF por defecto build/ref_videos (su LEEME.txt). lockstep.py
#                   compara también la columna del vídeo (sin0 byte a byte; sin, nulo y ven, columnas 1-7 y la del vídeo iguales a
#                   la referencia). Ej.: SLOTS=build/t824/slots tools/verify/lockstep.sh --videos -j 2. Sin --videos, nada cambia.
#   --unimpl-portadas N1,N2  (RKO 14/11/26 09:28 — T8.1 orq) stubs de la referencia que ya tienen C: no cuentan en la comparación del UNIMPL
#   --comparar      no ejecuta nada: solo compara lo que ya haya en SAL
#   ESCENARIO …     un puñado de la lista (por defecto, todos; los largos primero)
# Variables: SAL (carpeta de la pasada; por defecto build/lockstep/AAAAMMDD-HHMMSS, nueva), BIN_SIN (build/port-linux-gcc/scon4-core),
#   BIN_VEN (build/port-linux-gcc-ventana/scon4-core), LISTA (build/t580/rev/lote_real.txt), REF (build/t580/rev; las tablas del mando
#   son REF/esc/<n>/real.tsv, las mismas de T5.80), SLOTS (carpeta del semáforo, compartible entre pasadas y agentes; por defecto
#   SAL/slots; SLOTS/n = ranuras, por defecto -j; SLOT_PRIO=1 en otra orden la pone delante: ver ranura más abajo), TOPE (segundos por
#   ejecución; 2400), MEM (tope de aislar.sh; 3G), EXTRA_ENV («VAR=valor …» en todas las ejecuciones; T7.21b: SCON4_ENTRENO_INI es por
#   defecto SAL/entreno_vacio.ini, nunca el ~/.config/scon4/entreno.ini del usuario).
# Salida: SAL/esc/<n>/<variante>.{frames,fifo,log,unimpl.tsv,rc,tiempo} (.frames = SCON4_PAD_LOG con SCON4_PAD_HEAP=1; .fifo =
#   SCON4_GXFIFO_LOG con el límite de copia), SAL/<variante>.out (una línea por ejecución), SAL/lockstep.txt y SAL/lockstep.tsv (la
#   comparación: IGUAL/DISTINTO por escenario y el primer frame distinto), SAL/tiempo.txt. aurora escribe solo en SAL/datos/<variante>-sN.
# Códigos: 0 todo IGUAL; 1 algo DISTINTO o una ejecución que falta; 2 uso; 77 falta un binario, la ISO o la referencia.
# RKO (19/11/26 15:50) — T8.14 (D): SCON4_MUSYX ya no existe (el sonido encendido es el C de MusyX); se sigue quitando del entorno para que no salga su aviso.
# RKO (23/11/26 19:26) — T8.23 (orq): también se quitan SCON4_VIDEOS y SCON4_PAD_VIDEO (la columna del vídeo de T8.23): las regresiones son sin vídeos y con el log de siempre.
set -uo pipefail
R=$(cd "$(dirname "$0")/../.." && pwd)
YO=$R/tools/verify/lockstep.sh

# ---- una ejecución (interno: lo llama xargs) -------------------------------------------------------------------------------------
if [[ ${1:-} == --uno ]]; then
    n=$2 var=$3 fr=$4
    d=$SAL/esc/$n; mkdir -p "$d"; o=$d/$var
    iso=G4NJDA; case "$n" in sg4_*|*_sg4) iso=SG4JDA ;; esac
    tab=$REF/esc/$n/real.tsv
    [[ -s $tab ]] || { echo "$n $var FALTA la tabla $tab"; exit 0; }
    args=() venv=()
    case $var in
        sin0) bin=$BIN_SIN ;;
        sin) bin=$BIN_SIN ;;
        nulo|ven) bin=$BIN_VEN; args=(--ventana)
            venv=(SCON4_VENTANA_OCULTA=1 SCON4_AURORA_BACKEND=$([[ $var == nulo ]] && echo nulo || echo vulkan)) ;;
    esac
    gx=(); [[ $var != sin0 ]] && gx=(SCON4_GXFIFO=bufer "SCON4_GXFIFO_LOG=$o.fifo" SCON4_GXFIFO_GXDEC=1 SCON4_PAD_FIFO=1)
    read -ra xenv <<< "${EXTRA_ENV:-}"
    # T8.1 (B): --entorno, separadas por el carácter 0x1F en LOCKSTEP_ENTORNO (lo exporta la pasada; vacío sin --entorno)
    eenv=(); [[ -n ${LOCKSTEP_ENTORNO:-} ]] && IFS=$'\x1f' read -ra eenv <<< "$LOCKSTEP_ENTORNO"
    # T8.15 (A): con --sonido, las variables del audio del host que traiga quien llama no se cuelan (--entorno las puede volver a poner)
    uenv=(); [[ ${LOCKSTEP_SONIDO:-0} == 1 ]] && uenv=(-u SCON4_AUDIO_SDL -u SCON4_AUDIO_WAV -u SCON4_AUDIO_SIN_HUECO -u SCON4_AUDIO_BUFER
        -u SCON4_AUDIO_DIAG -u SCON4_DTK_TRAZA)
    # ranura: como build/t718/rev/slot.sh (T7.14 C): flock sobre SLOTS/i.lock (se suelta sola al acabar); SLOT_PRIO=1 en una orden
    # ajena tiene SLOTS/prio.lock compartido mientras espera y las de aquí no toman ranura hasta que lo suelte
    while :; do
        k=$(cat "$SLOTS/n" 2>/dev/null || echo 3)
        if flock -n -x "$SLOTS/prio.lock" true; then
            for i in $(seq 1 "$k"); do
                exec {fd}>"$SLOTS/$i.lock"
                if flock -n "$fd"; then
                    t0=$(date +%s.%N)
                    env -u SCON4_VISOR -u SCON4_VISOR_CAPTURAS -u SCON4_FRAMEDATA -u SCON4_VENTANA -u SCON4_GXFIFO_DFF -u SCON4_GXFIFO \
                        -u SCON4_GXFIFO_LOG -u SCON4_GXFIFO_GXDEC -u SCON4_GXFIFO_LIMITE -u SCON4_PAD_FIFO -u SCON4_PAD_DUMP -u SCON4_PAD_LIVE \
                        -u SCON4_PAD_RECORD -u SCON4_SEED -u SCON4_AURORA_BACKEND -u SCON4_VENTANA_CAPTURAS -u SCON4_VENTANA_TSV -u SCON4_SONIDO -u SCON4_MUSYX -u SCON4_TARJETA -u SCON4_VIDEOS -u SCON4_PAD_VIDEO "${uenv[@]}" \
                        SCON4_PAD_REPLAY="$tab" SCON4_PAD_LOG="$o.frames" SCON4_PAD_HEAP=1 \
                        SCON4_UNIMPL=tolerant SCON4_UNIMPL_MAX_CALLS=100000000 SCON4_MAX_FRAMES="$fr" SCON4_UNIMPL_REPORT="$o.unimpl.tsv" \
                        SCON4_VENTANA_DIR="$SAL/datos/$var-s$i" SCON4_ENTRENO_INI="$SAL/entreno_vacio.ini" "${gx[@]}" "${venv[@]}" "${xenv[@]}" "${eenv[@]}" \
                        "$R/tools/aislar.sh" -m "${MEM:-3G}" bash -c "cd $R && exec setarch $(uname -m) -R timeout -k 5 ${TOPE:-2400} $bin boot $R/orig/$iso/$iso.iso ${args[*]}" > "$o.log" 2>&1
                    rc=$?
                    exec {fd}>&-
                    echo "$rc" > "$o.rc"
                    python3 -I -c "import sys; print(f'{float(sys.argv[2]) - float(sys.argv[1]):.1f}')" "$t0" "$(date +%s.%N)" > "$o.tiempo"
                    echo "$n $var rc=$rc $(cat "$o.tiempo")s ranura=$i últ=$(grep PAD-ESCENA "$o.log" | tail -1 | cut -c1-100)"
                    exit 0
                fi
                exec {fd}>&-
            done
        fi
        sleep 4
    done
fi

# ---- la pasada --------------------------------------------------------------------------------------------------------------------
jobs=3 vars=sin0,sin,nulo,ven comparar=0 sel=() ent=() portadas=() sonido=0 videos=0
while [[ $# -gt 0 ]]; do
    case $1 in
        -j) jobs=${2:?}; shift 2 ;;
        --sonido) sonido=1; shift ;;
        --videos) videos=1; sonido=1; shift ;;   # T8.24 (B): implica --sonido
        --variantes) vars=${2:?}; shift 2 ;;
        --comparar) comparar=1; shift ;;
        --unimpl-portadas) portadas+=(--unimpl-portadas "${2:?}"); shift 2 ;;
        --entorno) [[ ${2:-} =~ ^[A-Za-z_][A-Za-z0-9_]*= && ${2:-} != *$'\x1f'* ]] || {
                echo "lockstep.sh: --entorno pide VAR=VALOR (no «${2:-}»)" >&2; exit 2; }
            ent+=("$2"); shift 2 ;;
        -h|--help) sed -n '2,/^set -uo/p' "$0" | sed '$d'; exit 0 ;;   # T8.15 (A): la cabecera entera
        -*) echo "lockstep.sh: opción desconocida $1" >&2; exit 2 ;;
        *) sel+=("$1"); shift ;;
    esac
done
for v in ${vars//,/ }; do
    case $v in sin0|sin|nulo|ven) ;; *) echo "lockstep.sh: variante $v no vale (sin0 | sin | nulo | ven)" >&2; exit 2 ;; esac
done
# RKO (10/12/26 18:37) — T9.18a (C): las tres referencias por defecto pasan a build/ref_t918a/{rev,sonido,videos}, regrabadas con el arreglo de
# fn_80017B20 (src/game/chr_act.c: faltaba el «else» que quita el bit 0x40 de ChrP+0x12C; el fallo de Kankurou B>B>B>B). Las de antes (build/t580/rev,
# build/ref_sonido, build/ref_videos) se hicieron con el fallo: 48 de los 75 escenarios cambian desde la primera acción encadenada por cancelación
# (build/t918a/c/expl/lista_48.tsv). Las tablas del mando son las mismas (enlaces a build/t580/rev). Las viejas siguen ahí: REF=… para usarlas.
# T8.15 (A): --sonido = SCON4_SONIDO=1 y SDL_AUDIO_DRIVER=dummy delante de las --entorno (en env manda la última) y la referencia «con sonido»
nref=T9.18a
# T8.24 (B): --videos = las de --sonido y SCON4_VIDEOS, la columna del vídeo y la semilla del T-DOL, delante de las --entorno; REF = build/ref_videos
if [[ $videos == 1 ]]; then
    ent=(SCON4_VIDEOS=1 SCON4_PAD_VIDEO=1 SCON4_SEED=0x12345678 "${ent[@]}"); REF=${REF:-$R/build/ref_t918a/videos}
fi
if [[ $sonido == 1 ]]; then
    ent=(SCON4_SONIDO=1 SDL_AUDIO_DRIVER=dummy "${ent[@]}"); REF=${REF:-$R/build/ref_t918a/sonido}; nref=$(basename "$REF")
fi
export LOCKSTEP_SONIDO=$sonido
nombre=(); [[ $sonido == 1 ]] && nombre=(--nombre-ref "$nref")   # T8.15 (A): cómo llama lockstep.py a la referencia en su resumen
LOCKSTEP_ENTORNO=$(IFS=$'\x1f'; echo "${ent[*]}"); export LOCKSTEP_ENTORNO
export REF=${REF:-$R/build/ref_t918a/rev}
export BIN_SIN=${BIN_SIN:-$R/build/port-linux-gcc/scon4-core} BIN_VEN=${BIN_VEN:-$R/build/port-linux-gcc-ventana/scon4-core}
LISTA=${LISTA:-$REF/lote_real.txt}
export SAL=${SAL:-$R/build/lockstep/$(date +%Y%m%d-%H%M%S)}
[[ -f $LISTA ]] || { echo "lockstep.sh: SALTA (77): falta la lista $LISTA"; exit 77; }
[[ -d $REF/esc ]] || { echo "lockstep.sh: SALTA (77): falta la referencia $REF/esc"; exit 77; }
mkdir -p "$SAL"; SAL=$(realpath "$SAL")
# RKO (12/11/26 19:18) — T7.21b (R): con --ventana el port lee entreno.ini (SCON4_ENTRENO_INI o, si no, ~/.config/scon4/entreno.ini del usuario):
# cada ejecución lleva SCON4_ENTRENO_INI=SAL/entreno_vacio.ini (vacío = valores por defecto; EXTRA_ENV puede poner otro), nunca el del usuario
[[ -e $SAL/entreno_vacio.ini ]] || : > "$SAL/entreno_vacio.ini"
# los escenarios pedidos, con sus frames, los largos primero (como lote.sh)
todos=$(grep -v '^\s*$' "$LISTA" | grep -v '^#' | awk '{print $1, $3}' | sort -k2,2nr)
if [[ ${#sel[@]} -gt 0 ]]; then
    for n in "${sel[@]}"; do grep -q "^$n " <<< "$todos" || { echo "lockstep.sh: $n no está en $LISTA" >&2; exit 2; }; done
    grep -E "^($(IFS='|'; echo "${sel[*]}")) " <<< "$todos" > "$SAL/lista.txt"
else
    echo "$todos" > "$SAL/lista.txt"
fi
if [[ $comparar == 0 ]]; then
    for v in ${vars//,/ }; do
        case $v in sin0|sin) b=$BIN_SIN ;; *) b=$BIN_VEN ;; esac
        [[ -x $b ]] || { echo "lockstep.sh: SALTA (77): falta $b (variante $v)"; exit 77; }
    done
    for iso in G4NJDA SG4JDA; do [[ -f $R/orig/$iso/$iso.iso ]] || { echo "lockstep.sh: SALTA (77): falta orig/$iso/$iso.iso"; exit 77; }; done
    export SLOTS=${SLOTS:-$SAL/slots}; mkdir -p "$SLOTS"; [[ -f $SLOTS/n ]] || echo "$jobs" > "$SLOTS/n"
    t0=$SECONDS
    echo "$(date '+%d/%m/%y %H:%M:%S') lockstep.sh variantes=$vars escenarios=$(wc -l < "$SAL/lista.txt") -j $jobs SLOTS=$SLOTS BIN_SIN=$BIN_SIN BIN_VEN=$BIN_VEN extra=${EXTRA_ENV:--} entorno=$([[ ${#ent[@]} -gt 0 ]] && echo "${ent[*]}" || echo -)$([[ $sonido == 1 ]] && echo " sonido=1 REF=$REF")" >> "$SAL/tiempo.txt"
    # escenario × variante, los largos primero y las variantes de un escenario seguidas
    while read -r n fr; do for v in ${vars//,/ }; do echo "$n $v $fr"; done; done < "$SAL/lista.txt" |
        xargs -P "$jobs" -L 1 bash "$YO" --uno | tee -a "$SAL/ejecuciones.out"
    for v in ${vars//,/ }; do grep " $v rc=" "$SAL/ejecuciones.out" > "$SAL/$v.out"; done
    echo "$(date '+%d/%m/%y %H:%M:%S') ejecuciones: $((SECONDS - t0)) s de reloj; suma por variante: $(for v in ${vars//,/ }; do
        echo -n "$v $(awk '{for (i = 1; i <= NF; i++) if ($i ~ /^[0-9.]+s$/) { sub("s", "", $i); s += $i }} END {printf "%.0f", s}' "$SAL/$v.out") s; "; done)" | tee -a "$SAL/tiempo.txt"
fi
"$R/tools/aislar.sh" -m 4G python3 -I "$R/tools/verify/lockstep.py" --sal "$SAL" --ref "$REF" --lista "$SAL/lista.txt" --variantes "$vars" \
    "${portadas[@]}" "${nombre[@]}" --tsv "$SAL/lockstep.tsv" | tee "$SAL/lockstep.txt"
exit "${PIPESTATUS[0]}"
