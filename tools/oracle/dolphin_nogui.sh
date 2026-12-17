#!/usr/bin/env bash
# RKO (22/10/26 16:05) — T7.1: Dolphin sin ventana como oráculo de imagen. Lanza el dolphin-emu-nogui 2606 (sacado de la
# caché de pacman a build/oracle/, porque el paquete 2609 ya no lo trae) con un perfil nuevo por ejecución dentro de la
# carpeta de salida, un núcleo, RTC fijo, sin audio, mando estándar sin dispositivo en el puerto 1, tarjeta raw nueva en el
# slot A, Vulkan a 1× y volcado de PNG (una por copia XFB). Nunca usa ~/.config/dolphin-emu ni escribe en el home: HOME y
# XDG_* apuntan a build/oracle/ y la presencia de Discord va apagada. No borra nada: SALIDA tiene que ser nueva.
#
#   dolphin_nogui.sh setup                     copia el .pkg 2606 de la caché de pacman a build/oracle/pkg/ y extrae el
#                                              nogui y su Sys a build/oracle/dolphin-2606/ (sin instalar nada)
#   dolphin_nogui.sh version                   versión, sha256 y dependencias (ldd) del nogui
#   dolphin_nogui.sh run [opciones] ISO SALIDA
#       ISO        G4NJDA | SG4JDA (orig/V/V.iso) o la ruta de una .iso (p. ej. build/tdol/G4NJDA/tdol.iso, el T-DOL)
#       SALIDA     carpeta NUEVA (falla si ya existe)
#     --frames N   para al volcar la imagen N (tope de imágenes; las que salgan después de la señal van a /dev/null)
#     --secs S     tope de tiempo real en segundos (por defecto 300)
#     --shots L    guarda solo estas imágenes, p. ej. 60,198,400-1000/100 (n.º de imagen desde 1; rango con paso)
#     --every N    guarda una de cada N (N, 2N, …); necesita --frames
#     --mode M     xfb (por defecto): una imagen por copia XFB (GXCopyDisp, ImmediateXFB, sin saltar duplicadas)
#                  vi: una imagen por campo de VI (sin ImmediateXFB, sin saltar duplicadas)
#     --speed X    velocidad de emulación (0 = sin límite [por defecto]; 1 = 100 %)
#     --video B    Vulkan (por defecto) | Null (sin imágenes: solo el log, como dolphin_run.sh headless)
#     --log CATS   categorías extra del log de Dolphin, separadas por comas (OSREPORT, BOOT y COMMON siempre)
#     --no-sys     no monta el Sys de 2606 (Dolphin se queda sin Sys: ni fuentes del IPL ni GameSettings)
#     --movie F    pasa -m F (el nogui 2606 lo acepta pero NO reproduce la película: ver docs/oracles.md)
#     --raw-png    deja las PNG tal como las escribe Dolphin (nivel 0, ~900 KB) en vez de recomprimirlas a nivel 3
#     -C K=V       ajuste extra de Dolphin (repetible; va después de los de la receta y los sustituye)
#     --ini F      (RKO 05/11/26 21:54, T7.15 B) parche de juego: se copia a user/GameSettings/<ID>.ini (ID = 6 primeros bytes de
#                  la ISO); p. ej. la tabla anclada en 0x81700000 de `hookpatch.py --tabla alta` ([OnFrame])
#   Variables: DOLPHIN_NOGUI (binario; plan B = nogui compilado), DOLPHIN_SYS (carpeta Sys), DOLPHIN_SYS_TARGET (ruta de
#   Sys compilada en el binario, por defecto /usr/share/dolphin-emu/sys/), ORACLE_CPUS (taskset, por defecto 8-15; vacío =
#   sin taskset).
# RKO (24/10/26 19:17) — T7.10 (B): ISO puede ser también un FIFO log (.dff: grabación del FIFO Player de Dolphin o el
# volcado del port, SCON4_GXFIFO_DFF). Dolphin lo arranca con su FIFO Player (log: «Booting DFF»). El del 2606 es de la
# versión 6: acepta cualquier versión cuyo «lector mínimo» sea ≤ 6 (con 7 se niega; el guion lo comprueba antes). Por
# defecto reproduce la grabación UNA vez y Dolphin termina solo (Dolphin.FifoPlayer.LoopReplay=False): si cada frame del
# .dff acaba en su copia de pantalla, la imagen k es el frame k-1 del .dff (comprobado con las grabaciones del usuario).
#     --dff-frames L  frames del .dff que se guardan (desde 0; misma sintaxis que --shots): imagen = frame + 1
#     --dff-bucle     repite la grabación en bucle (lo que hace el FIFO Player por defecto): imagen k = frame (k-1) mod n
#   Variable: DFF_INFO (port/tests/dff_info; por defecto el de build/port-linux-gcc): cuenta las copias a XFB del .dff
#   para comprobar que hay una por frame. Salida extra: frames_map.tsv = imagen → frame del .dff y pasada.
#
# Salida en SALIDA/: run.txt (versión, sha256, receta, tiempos), frames/NNNNNN.png (n.º de imagen volcada, desde 1),
# frames.tsv (sha256 de los píxeles RGB de cada PNG), osreport.log (líneas OSREPORT sin la hora: los ganchos del T-DOL),
# frames_map.tsv (imagen → frame lógico, si el T-DOL lleva el gancho XFB de GXCopyDisp), dolphin.out y user/ (el perfil,
# con Logs/dolphin.log).
# Códigos: 0 bien · 1 uso o arranque · 2 Dolphin informó de accesos inválidos a memoria (ejecución no válida) ·
# 4 (RKO 05/11/26 22:15, T7.15 B) Dolphin murió por una señal antes de los topes (p. ej. SIGSEGV de RADV: las imágenes
# hasta ahí valen, pero la ejecución no llegó al final).
# Para comparar dos ejecuciones: tools/oracle/frames_cmp.py A B.
set -uo pipefail
ROOT=$(cd "$(dirname "$0")/../.." && pwd)
O=$ROOT/build/oracle
PKG_NAME='dolphin-emu-1:2606-3.1-x86_64_v3.pkg.tar.zst'
PKG_SHA=5a8a48d4254f2c80262737a01d6d9a8dd7ec6506812a5f9df0eab8c26e194b85
BIN_SHA=0281303dcaed3a7ba66d76457a874fd2c2bc9d089c7aa7c11eec352d2f202116
BIN=${DOLPHIN_NOGUI:-$O/dolphin-2606/usr/bin/dolphin-emu-nogui}
SYS=${DOLPHIN_SYS:-$O/dolphin-2606/usr/share/dolphin-emu/sys}
SYS_TARGET=${DOLPHIN_SYS_TARGET:-/usr/share/dolphin-emu/sys}
CPUS=${ORACLE_CPUS-8-15}

die() { echo "dolphin_nogui: $*" >&2; exit 1; }

cmd_setup() {
    mkdir -p "$O/pkg" "$O/dolphin-2606"
    local p=$O/pkg/$PKG_NAME
    if [[ ! -f $p ]]; then
        [[ -f /var/cache/pacman/pkg/$PKG_NAME ]] || die "no está /var/cache/pacman/pkg/$PKG_NAME (¿paccache?): plan B, compilar el nogui (docs/oracles.md)"
        cp --preserve=timestamps "/var/cache/pacman/pkg/$PKG_NAME" "/var/cache/pacman/pkg/$PKG_NAME.sig" "$O/pkg/"
    fi
    [[ $(sha256sum < "$p" | cut -d' ' -f1) == "$PKG_SHA" ]] || die "sha256 inesperado de $p"
    (cd "$O/dolphin-2606" && bsdtar -xf "$p" .PKGINFO .BUILDINFO usr/bin/dolphin-emu-nogui 'usr/share/dolphin-emu/sys/*') \
        || die "bsdtar falló"
    cmd_version
}

cmd_version() {
    [[ -x $BIN ]] || die "falta $BIN: ejecuta antes «$0 setup»"
    local sha; sha=$(sha256sum < "$BIN" | cut -d' ' -f1)
    echo "binario: $BIN"
    echo "versión: $("$BIN" --version 2>&1 | head -1)"
    [[ -f $(dirname "$BIN")/../../.PKGINFO ]] && echo "paquete: $(grep -m1 '^pkgver' "$(dirname "$BIN")/../../.PKGINFO")"
    echo "sha256: $sha$([[ $sha == "$BIN_SHA" ]] && echo ' (el 2606-3.1 esperado)' || echo ' (NO es el 2606-3.1 de la caché)')"
    echo "Sys: $SYS → $SYS_TARGET (bwrap: $(command -v bwrap || echo 'NO instalado'))"
    local nf ud; nf=$(ldd "$BIN" 2>&1 | grep -c 'not found'); ud=$(ldd -r "$BIN" 2>&1 | grep -c 'undefined symbol')
    echo "ldd: $nf bibliotecas sin encontrar, $ud símbolos sin definir (ldd -r)"
    ldd "$BIN" 2>&1 | grep 'not found'
    echo "bibliotecas frágiles (sonames que cambian con cada subida):"
    for l in libavcodec.so libavformat.so libavutil.so libswscale.so libglslang.so libSPIRV-Tools-opt.so libQt6Core.so \
             libsfml-network.so libmbedtls.so libSDL3.so; do
        local f; f=$(ldd "$BIN" | awk -v l="$l" 'index($1, l) == 1 {print $1 " → " $3; exit}')
        [[ -n $f ]] && echo "  $f ($(pacman -Qoq "${f##* }" 2>/dev/null | head -1 | xargs -r pacman -Q 2>/dev/null))"
    done
    [[ $nf -eq 0 && $ud -eq 0 ]]
}

# --- run ------------------------------------------------------------------------------------------------------------
cmd_run() {
    local frames=0 secs=300 shots="" every=0 mode=xfb speed=0 video=Vulkan logcats="" usesys=1 movie="" rawpng=0 extra=()
    local dff_frames="" dff_bucle=0 gameini=""
    while [[ $# -gt 0 ]]; do
        case $1 in
            --frames) frames=${2:?}; shift 2 ;;
            --dff-frames) dff_frames=${2:?}; shift 2 ;;
            --dff-bucle) dff_bucle=1; shift ;;
            --secs)   secs=${2:?}; shift 2 ;;
            --shots)  shots=${2:?}; shift 2 ;;
            --every)  every=${2:?}; shift 2 ;;
            --mode)   mode=${2:?}; shift 2 ;;
            --speed)  speed=${2:?}; shift 2 ;;
            --video)  video=${2:?}; shift 2 ;;
            --log)    logcats=${2:?}; shift 2 ;;
            --no-sys) usesys=0; shift ;;
            --raw-png) rawpng=1; shift ;;
            --movie)  movie=$(realpath "${2:?}"); shift 2 ;;
            -C)       extra+=(-C "${2:?}"); shift 2 ;;
            --ini)    gameini=$(realpath "${2:?}"); shift 2 ;;
            --) shift; break ;;
            -*) die "opción desconocida: $1" ;;
            *) break ;;
        esac
    done
    [[ $# -eq 2 ]] || die "uso: $0 run [opciones] ISO SALIDA (ver la cabecera)"
    local iso=$1 out=$2
    case $iso in G4NJDA|SG4JDA) iso=$ROOT/orig/$iso/$iso.iso ;; esac
    iso=$(realpath "$iso") && [[ -f $iso ]] || die "no existe la ISO $1"
    [[ $mode == xfb || $mode == vi ]] || die "--mode xfb | vi"
    [[ $every -eq 0 || $frames -gt 0 ]] || die "--every necesita --frames"
    [[ $video != Null || ($frames -eq 0 && -z $shots) ]] || die "con --video Null no hay imágenes: usa solo --secs"
    [[ -x $BIN ]] || die "falta $BIN: ejecuta antes «$0 setup»"
    [[ -e $out ]] && die "$out ya existe: elige otra carpeta (este guion no borra nada)"

    # RKO (24/10/26 19:17) — T7.10 (B): un .dff va al FIFO Player. Se lee la cabecera (firma, versión, lector mínimo,
    # frames, juego) en el orden de bytes que dice la firma y se cuentan sus copias a XFB con dff_info (si está).
    local es_dff=0 dff_n=0 dff_nota="" dff_xfb=""
    if [[ ${iso,,} == *.dff ]]; then
        es_dff=1
        local cab
        cab=$(python3 -I - "$iso" <<'PY'
import struct, sys
b = open(sys.argv[1], "rb").read(128)
if len(b) < 128:
    print("corto"); sys.exit()
for e in "<>":
    if struct.unpack(e + "I", b[:4])[0] == 0x0D01F1F0:
        ver, mn = struct.unpack(e + "II", b[4:12])
        n = struct.unpack(e + "I", b[0x44:0x48])[0]
        juego = b[0x60:0x68].split(b"\0")[0].decode("ascii", "replace") if ver >= 6 else ""
        print(ver, mn, n, juego or "-"); sys.exit()
print("firma")
PY
) || die "no se pudo leer la cabecera de $iso"
        local cver cmin cjuego
        read -r cver cmin dff_n cjuego <<< "$cab"
        [[ $cver == corto || $cver == firma ]] && die "$iso no es un .dff ($cver)"
        [[ $cmin -le 6 ]] || die "$iso pide un lector de la versión $cmin y el FIFO Player del 2606 es de la 6 (se negaría a abrirlo)"
        [[ $dff_n -gt 0 ]] || die "$iso no tiene frames"
        local di=${DFF_INFO:-$ROOT/build/port-linux-gcc/dff_info}
        [[ -x $di ]] || di=$ROOT/build/port-linux-gcc-ventana/dff_info
        [[ -x $di ]] && dff_xfb=$("$di" "$iso" 2>/dev/null | grep -o '[0-9]* copias a XFB' | head -1 | cut -d' ' -f1)
        dff_nota="versión $cver, lector mínimo $cmin, $dff_n frames, juego $cjuego, copias a XFB ${dff_xfb:-sin contar (falta dff_info)}"
        [[ -n $dff_xfb && $dff_xfb -ne $dff_n ]] &&
            echo "!! $iso: $dff_xfb copias a XFB en $dff_n frames: la imagen k NO es el frame k-1 (frames_map.tsv lo supone)" >&2
        if [[ -n $dff_frames ]]; then
            # frames del .dff (desde 0) → n.º de imagen (desde 1)
            shots=$(python3 -I - "$dff_frames" "$dff_n" "$dff_bucle" <<'PY'
import sys
spec, n, bucle = sys.argv[1], int(sys.argv[2]), sys.argv[3] == "1"
out = []
for item in filter(None, (s.strip() for s in spec.split(","))):
    rng, _, step = item.partition("/")
    a, _, b = rng.partition("-")
    a = int(a); b = int(b) if b else a; step = int(step) if step else 1
    for f in range(a, b + 1, step):
        if f >= n and not bucle:
            sys.exit(f"frame {f} fuera del .dff ({n} frames; con --dff-bucle se cuenta la siguiente pasada)")
        out.append(str(f + 1))
print(",".join(out))
PY
) || die "--dff-frames mal escrito o fuera de rango: $dff_frames"
        fi
    elif [[ -n $dff_frames || $dff_bucle -eq 1 ]]; then
        die "--dff-frames y --dff-bucle solo valen con un .dff"
    fi
    mkdir -p "$out" && out=$(realpath "$out")

    # Perfil nuevo dentro de SALIDA (tarjeta raw sin fichero, SRAM y GameSettings por defecto en cada ejecución).
    local U=$out/user
    mkdir -p "$U/Config" "$U/Logs" "$U/Cache/Shaders" "$U/Dump/Frames" "$out/frames" \
             "$O/home" "$O/xdg/cache" "$O/xdg/config" "$O/xdg/data" "$O/xdg/state"
    {
        printf '[Options]\nVerbosity = 5\nWriteToFile = True\nWriteToConsole = False\nWriteToWindow = False\n[Logs]\n'
        printf 'OSREPORT = True\nBOOT = True\nCOMMON = True\n'
        local c; IFS=, read -ra cats <<< "$logcats"; for c in "${cats[@]}"; do [[ -n $c ]] && printf '%s = True\n' "$c"; done
    } > "$U/Config/Logger.ini"
    { for i in 1 2 3 4; do printf '[GCPad%d]\nDevice = \n' "$i"; done; } > "$U/Config/GCPadNew.ini"
    # RKO — T7.15 (B): parche de juego (--ini) en GameSettings/<ID>.ini del perfil nuevo
    if [[ -n $gameini ]]; then
        local gid; gid=$(head -c 6 "$iso")
        [[ $gid =~ ^[A-Z0-9]{6}$ ]] || die "ID de juego raro en $iso: $gid"
        mkdir -p "$U/GameSettings" && cp "$gameini" "$U/GameSettings/$gid.ini"
    fi

    # Imágenes que no se guardan: enlaces framedump_N.png → /dev/null creados antes de arrancar (Dolphin abre el nombre
    # con fopen "wb" y no comprueba si existe con DumpFramesSilent). Siempre se guarda la última (--frames), que marca
    # el final. Tras el tope, 600 enlaces más recogen lo que vuelque hasta pararse.
    local limit=$frames
    if [[ -n $shots || $every -gt 0 || $frames -gt 0 ]]; then
        limit=$(python3 -I - "$shots" "$every" "$frames" "$U/Dump/Frames" <<'PY'
import os, sys
spec, every, frames, d = sys.argv[1], int(sys.argv[2]), int(sys.argv[3]), sys.argv[4]
keep = set()
for item in filter(None, (s.strip() for s in spec.split(","))):
    rng, _, step = item.partition("/")
    a, _, b = rng.partition("-")
    a = int(a); b = int(b) if b else a; step = int(step) if step else 1
    keep.update(range(a, b + 1, step))
if every:
    keep.update(range(every, frames + 1, every))
last = frames or max(keep)
selective = bool(spec) or every > 0
if frames:
    keep.add(frames)
for n in range(1, last + 601):
    if (selective and n not in keep and n <= last) or n > last:
        os.symlink("/dev/null", os.path.join(d, f"framedump_{n}.png"))
print(last)
PY
) || die "--shots mal escrito: $shots"
        [[ $frames -eq 0 ]] && frames=$limit
    fi

    local version status sha t0 t1 rc=0 pid dpid
    version=$("$BIN" --version 2>&1 | head -1); sha=$(sha256sum < "$BIN" | cut -d' ' -f1)
    local xfb_imm=True
    [[ $mode == vi ]] && xfb_imm=False
    # RKO (24/10/26 19:17) — T7.10 (B): FIFO Player de una pasada (Dolphin termina solo al acabar la grabación) salvo con
    # --dff-bucle; las actualizaciones de memoria en su posición (EarlyMemoryUpdates=False, el valor por defecto, explícito).
    local dffargs=()
    if [[ $es_dff -eq 1 ]]; then
        dffargs=(-C "Dolphin.FifoPlayer.LoopReplay=$([[ $dff_bucle -eq 1 ]] && echo True || echo False)"
                 -C Dolphin.FifoPlayer.EarlyMemoryUpdates=False)
    fi
    local ARGS=(-u "$U" -p headless -v "$video"
        # sistema: un núcleo, JIT64, HLE, sin audio, velocidad fija, sin trucos, sin analíticas ni Discord
        -C Dolphin.Core.CPUThread=False -C Dolphin.Core.CPUCore=1 -C Dolphin.Core.DSPHLE=True
        -C "Dolphin.DSP.Backend=No Audio Output" -C "Dolphin.Core.EmulationSpeed=$speed"
        -C Dolphin.Core.OverclockEnable=False -C Dolphin.Core.FastDiscSpeed=False -C Dolphin.Core.SkipIPL=True
        -C Dolphin.Core.LoadIPLDump=False -C Dolphin.Core.EnableCheats=False
        -C Dolphin.Core.EnableCustomRTC=True -C Dolphin.Core.CustomRTCValue=0x386D4380
        -C Dolphin.Core.SIDevice0=6 -C Dolphin.Core.SIDevice1=0 -C Dolphin.Core.SIDevice2=0 -C Dolphin.Core.SIDevice3=0
        -C Dolphin.Core.SlotA=1 -C "Dolphin.Core.MemcardAPath=$U/card_a.raw" -C Dolphin.Core.SlotB=255
        -C Dolphin.Core.SerialPort1=255
        -C Dolphin.Analytics.Enabled=False -C Dolphin.Analytics.PermissionAsked=True
        -C Dolphin.General.UseDiscordPresence=False -C Dolphin.Interface.ConfirmStop=False
        # imagen: 1×, sin MSAA/SSAA/anisotropía, sombreadores síncronos, volcado PNG a 640×480 sin saltar copias
        -C Graphics.Hardware.Adapter=0 -C Graphics.Settings.InternalResolution=1 -C Graphics.Settings.MSAA=1
        -C Graphics.Settings.SSAA=False -C Graphics.Enhancements.MaxAnisotropy=0 -C Graphics.Enhancements.ForceTrueColor=True
        -C Graphics.Settings.ShaderCompilationMode=0 -C Graphics.Settings.WaitForShadersBeforeStarting=False
        -C Graphics.Hacks.EFBAccessEnable=True -C Graphics.Hacks.EFBToTextureEnable=True
        -C Graphics.Hacks.XFBToTextureEnable=True
        -C "Graphics.Hacks.ImmediateXFBEnable=$xfb_imm" -C Graphics.Hacks.SkipDuplicateXFBs=False
        -C Dolphin.Movie.DumpFrames=True -C Dolphin.Movie.DumpFramesSilent=True
        -C Graphics.Settings.DumpFramesAsImages=True -C Graphics.Settings.FrameDumpsResolutionType=2
        -C Graphics.Settings.PNGCompressionLevel=0
        "${dffargs[@]}" "${extra[@]}")
    [[ $video == Null ]] && ARGS+=(-C Dolphin.Movie.DumpFrames=False)
    [[ -n $movie ]] && ARGS+=(-m "$movie")
    ARGS+=(-e "$iso")

    local PRE=()
    [[ -n $CPUS ]] && PRE+=(taskset -c "$CPUS")
    PRE+=(nice -n 10)
    local sysnote="sin Sys"
    if [[ $usesys -eq 1 ]]; then
        if command -v bwrap > /dev/null && [[ -d $SYS ]]; then
            # El 2606 busca /usr/share/dolphin-emu/sys/ (minúsculas); el 2609 instala Sys/: se monta el Sys de 2606 en
            # un espacio de nombres propio (sin root; solo lo ve este proceso).
            PRE+=(bwrap --dev-bind / / --tmpfs "$(dirname "$SYS_TARGET")" --ro-bind "$SYS" "$SYS_TARGET" --die-with-parent --)
            sysnote="$SYS → $SYS_TARGET (bwrap)"
        else
            echo "!! sin bwrap o sin $SYS: Dolphin arrancará sin Sys" >&2
        fi
    fi
    local ENV=(HOME="$O/home" XDG_CACHE_HOME="$O/xdg/cache" XDG_CONFIG_HOME="$O/xdg/config" XDG_DATA_HOME="$O/xdg/data"
               XDG_STATE_HOME="$O/xdg/state" MESA_SHADER_CACHE_DIR="$O/xdg/cache/mesa" VK_LOADER_LAYERS_DISABLE='~implicit~')

    {
        echo "fecha = $(date '+%F %T')"
        echo "binario = $BIN"; echo "versión = $version"; echo "sha256 = $sha"
        echo "sys = $sysnote"; echo "iso = $iso"; echo "modo = $mode"; echo "vídeo = $video"; echo "velocidad = $speed"
        echo "tope_imágenes = $frames"; echo "tope_segundos = $secs"; echo "shots = ${shots:-}"; echo "every = $every"
        echo "película = ${movie:-}"; echo "cpus = ${CPUS:-todas}"; echo "ini = ${gameini:-}"
        [[ $es_dff -eq 1 ]] && { echo "dff = $dff_nota"; echo "dff_bucle = $dff_bucle"; echo "dff_frames = ${dff_frames:-}"; }
        printf 'orden = env %s %s %s' "${ENV[*]}" "${PRE[*]}" "$BIN"; printf ' %q' "${ARGS[@]}"; echo
    } > "$out/run.txt"

    echo "== $version (sha256 ${sha:0:12}…$([[ $sha == "$BIN_SHA" ]] && echo ', 2606-3.1 de la caché de pacman')) · $mode · $video · $(basename "$iso")"
    t0=$(date +%s.%N)
    env "${ENV[@]}" "${PRE[@]}" "$BIN" "${ARGS[@]}" > "$out/dolphin.out" 2>&1 &
    pid=$!
    # Con bwrap, Dolphin es el hijo de bwrap: las señales van a ese PID y a ningún otro dolphin-emu del usuario.
    dpid=$pid
    if [[ ${PRE[*]} == *bwrap* ]]; then
        for _ in $(seq 100); do dpid=$(pgrep -P "$pid" | head -1); [[ -n $dpid ]] && break; sleep 0.05; done
        [[ -n $dpid ]] || dpid=$pid
    fi
    trap 'kill -KILL "$pid" "$dpid" 2>/dev/null' EXIT
    trap 'kill -INT "$dpid" 2>/dev/null' INT TERM

    local deadline why=fin last_png=""
    deadline=$(( $(date +%s) + secs ))
    [[ $frames -gt 0 ]] && last_png=$U/Dump/Frames/framedump_$frames.png
    while kill -0 "$pid" 2>/dev/null; do
        if [[ -n $last_png && -f $last_png && ! -L $last_png ]] &&
           [[ $(tail -c 8 "$last_png" | od -An -tx1 | tr -d ' \n') == 49454e44ae426082 ]]; then
            why="tope de $frames imágenes"; break
        fi
        if [[ $(date +%s) -ge $deadline ]]; then why="tope de $secs s"; break; fi
        sleep 0.1
    done
    t1=$(date +%s.%N)
    if kill -0 "$pid" 2>/dev/null; then
        kill -INT "$dpid" 2>/dev/null
        for _ in $(seq 200); do kill -0 "$pid" 2>/dev/null || break; sleep 0.1; done
        kill -0 "$pid" 2>/dev/null && { kill -KILL "$dpid" "$pid" 2>/dev/null; why="$why (forzado con KILL)"; }
    fi
    wait "$pid" 2>/dev/null; rc=$?
    trap - EXIT INT TERM

    # Imágenes guardadas → frames/NNNNNN.png (se mueven; los enlaces a /dev/null se quedan en user/Dump/Frames). Dolphin
    # las escribe sin comprimir (nivel 0: el nivel 6 lo hace 6 veces más lento); aquí se recomprimen con Pillow a nivel 3
    # (mismos píxeles; --raw-png las deja como salen). frames.tsv lleva el sha256 de los píxeles RGB de cada una (no del
    # fichero, que depende del compresor) y se cuentan las PNG sin IEND (cortadas por una parada forzada).
    local kept bad last_n
    read -r kept bad last_n < <(python3 -I - "$U/Dump/Frames" "$out/frames" "$out/frames.tsv" "$rawpng" <<'PY'
import hashlib, os, sys
from PIL import Image
src, dst, manifest, raw = sys.argv[1], sys.argv[2], sys.argv[3], sys.argv[4] == "1"
kept = bad = 0
for name in os.listdir(src):
    p = os.path.join(src, name)
    if not (name.startswith("framedump_") and name.endswith(".png")) or os.path.islink(p) or not os.path.isfile(p):
        continue
    os.rename(p, os.path.join(dst, "%06d.png" % int(name[10:-4])))
    kept += 1
names = sorted(n for n in os.listdir(dst) if n.endswith(".png"))
with open(manifest, "w") as m:
    m.write("imagen\tsha256_rgb\tancho\talto\n")
    for name in names:
        p = os.path.join(dst, name)
        with open(p, "rb") as f:
            if not f.read().endswith(b"IEND\xaeB`\x82"):
                bad += 1
                m.write(f"{int(name[:-4])}\tincompleta\t0\t0\n")
                continue
        im = Image.open(p).convert("RGB")
        if not raw:
            im.save(p, "PNG", compress_level=3)
        m.write(f"{int(name[:-4])}\t{hashlib.sha256(im.tobytes()).hexdigest()}\t{im.width}\t{im.height}\n")
print(kept, bad, names[-1][:-4] if names else "-")
PY
)
    grep -a 'OSREPORT' "$U/Logs/dolphin.log" 2>/dev/null | sed -E 's/^[0-9]+:[0-9]+:[0-9]+ //' > "$out/osreport.log"
    # Con un T-DOL que tenga el gancho «GXCopyDisp=XFB %08x %08x %08x\n;m:0x80223460,m:0x802775EC,r3» (T5.74), la k-ésima
    # línea XFB es la imagen k (modo xfb): frames_map.tsv da su frame lógico, el retraceCount de VI y el XFB de destino.
    local nxfb=0
    if [[ $mode == xfb ]] && grep -aq ']: XFB ' "$out/osreport.log"; then
        awk 'BEGIN {print "imagen\tframe_logico\tretrace\txfb"}
             /\]: XFB / {sub(/.*\]: XFB /, ""); n++; printf "%d\t%d\t%d\t%s\n", n, strtonum("0x" $1), strtonum("0x" $2), $3}' \
            "$out/osreport.log" > "$out/frames_map.tsv"
        nxfb=$(( $(wc -l < "$out/frames_map.tsv") - 1 ))
    fi
    # RKO (24/10/26 19:17) — T7.10 (B): con un .dff, imagen k = frame (k-1) mod n del .dff (una copia a XFB por frame: lo
    # comprueba dff_info arriba) y pasada (k-1) div n.
    if [[ $es_dff -eq 1 ]]; then
        awk -v n="$dff_n" 'BEGIN {print "imagen\tframe_dff\tpasada"} NR > 1 && $2 != "incompleta" {printf "%d\t%d\t%d\n", $1, ($1 - 1) % n, int(($1 - 1) / n)}' \
            "$out/frames.tsv" > "$out/frames_map.tsv"
    fi
    status=$(grep -a -m1 -o 'Dolphin [0-9][^|]*|.*' "$out/dolphin.out" | tr -s ' ')
    local secs_run; secs_run=$(python3 -I -c "print(f'{$t1 - $t0:.1f}')")
    local invalid; invalid=$(grep -a -c -i 'invalid read\|invalid write' "$out/dolphin.out" "$U/Logs/dolphin.log" | awk -F: '{s += $NF} END {print s + 0}')
    {
        echo "estado = ${status:-?}"; echo "parada = $why"; echo "código = $rc"; echo "segundos = $secs_run"
        echo "imágenes_guardadas = $kept"; echo "última_guardada = ${last_n:-}"; echo "pngs_incompletas = $bad"
        echo "osreport = $(wc -l < "$out/osreport.log")"; echo "líneas_xfb = $nxfb"; echo "accesos_inválidos = $invalid"
        grep -a -m1 'CreateSysDirectoryPath' "$U/Logs/dolphin.log" | sed 's/.*: /sys_dolphin = /'
    } >> "$out/run.txt"
    echo "$version · $mode · ${status:-sin estado} · $why · ${secs_run} s · $kept PNG (última ${last_n:-—}) → $out"
    [[ $bad -gt 0 ]] && echo "!! $bad PNG incompletas (parada forzada)"
    if [[ $invalid -gt 0 ]]; then
        echo "!! $invalid accesos inválidos a memoria: la ejecución NO es válida ($out/dolphin.out)"; return 2
    fi
    # RKO (24/10/26 19:17) — T7.10 (B): Dolphin que no arranca (p. ej. un .dff que pide un lector más nuevo) salía con 0
    # RKO (05/11/26 22:15) — T7.15 (B): fd_golpe anclado mataba Dolphin con SIGSEGV dentro de libvulkan_radeon (determinista) y
    # el guion salía con 0 («parada = fin», «código = 139»)
    if [[ $why == fin && $rc -ge 128 ]]; then
        echo "!! Dolphin murió con la señal $((rc - 128)) tras $kept PNG (última ${last_n:-—}; coredumpctl lo detalla)"; return 4
    fi
    if grep -aq 'Could not boot' "$out/dolphin.out" || [[ $video != Null && $kept -eq 0 ]]; then
        echo "!! Dolphin no arrancó o no volcó ninguna imagen: $(grep -av '^ *$' "$out/dolphin.out" | head -2 | tr '\n' ' ')"; return 1
    fi
    return 0
}

case ${1:-} in
    setup) shift; cmd_setup "$@" ;;
    version) shift; cmd_version "$@" ;;
    run) shift; cmd_run "$@" ;;
    *) sed -n '2,/^set -uo/p' "$0" | sed '$d' | sed 's/^# \{0,1\}//'; exit 1 ;;
esac
