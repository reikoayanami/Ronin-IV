#!/usr/bin/env bash
# RKO (17/12/26 10:08) — T10.13a (F10, ADR 009; buzón 20261217-0955 y 1003): el paquete de Windows, como tools/deck/construir.sh para la Deck.
# Desde el shell UCRT64 de MSYS2 (gcc, ldd, strip, pacman, python3) y con la build con ventana de desarrollo ya hecha (DEV, por defecto
# build/port-win-mingw-ventana): de ella toma las fuentes de aurora, ImGui y Tracy y el paquete de Dawn, sin bajar nada. Compila scon4-core y
# el lanzador en una build propia del paquete (B) y deja en SAL (por defecto build/dist-windows, fuera de git):
#   ronin-iv/                      el paquete: ronin-iv.exe (lanzador), ronin-iv-core.exe SIN información de depuración (strip --strip-debug), las
#                                  DLL que pide (las de /ucrt64/bin y webgpu_dawn.dll; ni dxil.dll ni dxcompiler.dll: decisión U3 del
#                                  usuario), ronin-iv-consola.bat, cortafuegos.bat, iso\ (vacía), licencias\, LEEME.txt y VERSIONES.txt
#   ronin-iv-windows-<commit>.zip  el mismo paquete en un zip (con la carpeta ronin-iv\ dentro)
#   ronin-iv-core-<commit>.dbg.exe el ronin-iv-core.exe CON su información de depuración, para leer un fallo de este paquete aunque build/ cambie
#   MANIFIESTO.txt                 de dónde sale y el sha256 de cada fichero del paquete
# Nada del juego entra en el paquete. La licencia de Dawn (y de lo que lleva dentro: abseil, SPIRV-Tools, Tint…) no viene en el Dawn
# precompilado: va de SAL/descargas/dawn-LICENSE.txt, el mismo fichero y sha256 que baja tools/deck/construir.sh. Este guion no baja nada:
# si falta, dice de dónde sacarlo y para.
# RKO (17/12/26 16:24) — release v0.1.0 (petición del usuario): el paquete no lleva rutas de esta máquina. La build del paquete compila con
# -ffile-prefix-map, así que los __FILE__ quedan «port/src/…», «src/game/…» o «fuentes/aurora-src/…», sin C:/CLAUDE/… ni C:/msys64/…; el
# lanzador va sin información de depuración (strip), y al final se comprueba que ni los .exe ni los textos nombran el repo, MSYS2 o
# C:/Users. No toca port/: la huella de red es la misma. Va aparte de la build de desarrollo, que sigue con las rutas completas para gdb.
# RKO (17/12/26 18:53) — Rōnin IV (buzón 1846/1847, decisión del usuario): el paquete es ronin-iv\ con ronin-iv.exe, ronin-iv-core.exe y
# ronin-iv-consola.bat (los objetivos de CMake siguen siendo scon4-core y scon4-lanzador; los datos, en %APPDATA%\scon4).
# Uso: tools/windows/construir.sh [--sin-zip]     Variables: SAL, B (por defecto build/port-win-dist), DEV, GIT.
set -euo pipefail
R=$(cd "$(dirname "$0")/../.." && pwd)
B=${B:-$R/build/port-win-dist}
DEV=${DEV:-$R/build/port-win-mingw-ventana}
SAL=${SAL:-$R/build/dist-windows}
zip=1
[[ ${1:-} == --sin-zip ]] && zip=0
GIT=${GIT:-git}
command -v "$GIT" > /dev/null 2>&1 || GIT="/c/Program Files/Git/cmd/git.exe"
DAWN_LIC=$SAL/descargas/dawn-LICENSE.txt
DAWN_LIC_URL=https://raw.githubusercontent.com/encounter/dawn/v20260807.225922/LICENSE
DAWN_LIC_SHA=0493f897193af1796d5054659f45ec7d4c5af648fa67a99f01d30e55cc805abc   # el de tools/deck/construir.sh
falla() { echo "construir.sh: $*" >&2; exit 1; }

[[ -f $DEV/CMakeCache.txt ]] || falla "no hay build de desarrollo en $DEV (cmake --preset win-mingw-ventana y compilarla)"
for d in aurora imgui tracy dawn_prebuilt; do [[ -d $DEV/_deps/$d-src ]] || falla "falta $DEV/_deps/$d-src (compila antes la build de desarrollo)"; done
[[ -f $DAWN_LIC ]] || falla "falta $DAWN_LIC: la licencia de Dawn ($DAWN_LIC_URL, sha256 $DAWN_LIC_SHA; la misma que baja tools/deck/construir.sh)"
[[ $(sha256sum < "$DAWN_LIC" | cut -c1-64) == "$DAWN_LIC_SHA" ]] || falla "$DAWN_LIC no tiene el sha256 esperado"
commit=$("$GIT" -C "$R" rev-parse --short=12 HEAD)
sucio=""
"$GIT" -C "$R" diff --quiet HEAD -- port patches tools/gen_guest.py || sucio=" (con cambios sin commit en port/, patches/ o gen_guest.py)"

echo "$(date '+%d/%m/%y %H:%M:%S') construir.sh: $commit$sucio, B=$B, SAL=$SAL"
if [[ ! -f $B/CMakeCache.txt ]]; then
    w() { cygpath -m "$1"; }
    # el último -ffile-prefix-map que casa es el que vale: de lo general a lo concreto
    mapa="-ffile-prefix-map=C:/msys64/ucrt64/= -ffile-prefix-map=$(w "$R")/= -ffile-prefix-map=$(w "$B")/=build/ -ffile-prefix-map=$(w "$DEV")/_deps/=fuentes/"
    dawn=$(sed -n 's/^SCON4_DAWN_PAQUETE:FILEPATH=//p' "$DEV/CMakeCache.txt")
    (cd "$R/port" && cmake --preset win-mingw-ventana -B "$B" "-DCMAKE_C_FLAGS=$mapa" "-DCMAKE_CXX_FLAGS=$mapa" -DFETCHCONTENT_FULLY_DISCONNECTED=ON \
        "-DFETCHCONTENT_SOURCE_DIR_AURORA=$(w "$DEV")/_deps/aurora-src" "-DFETCHCONTENT_SOURCE_DIR_IMGUI=$(w "$DEV")/_deps/imgui-src" \
        "-DFETCHCONTENT_SOURCE_DIR_TRACY=$(w "$DEV")/_deps/tracy-src" "-DFETCHCONTENT_SOURCE_DIR_DAWN_PREBUILT=$(w "$DEV")/_deps/dawn_prebuilt-src" \
        ${dawn:+"-DSCON4_DAWN_PAQUETE=$dawn"}) > "$SAL.configurar.log" 2>&1 || falla "no se configura la build del paquete (mira $SAL.configurar.log)"
fi
cmake --build "$B" --target scon4-core scon4-lanzador > "$SAL.compilar.log" 2>&1 || falla "no compila (mira $SAL.compilar.log)"
huella=$(LC_ALL=C grep -a -m1 -o 'port=[0-9a-f]\{12\} patches=[0-9a-f]\{12\} gen=[0-9a-f]\{12\}\( sucio\)\?' "$B/scon4-core.exe" | head -1 || true)
[[ -n $huella ]] || falla "no encuentro la huella del código en $B/scon4-core.exe"

D=$SAL/ronin-iv
rm -rf "$D"
mkdir -p "$D/iso" "$D/licencias"

# ---- los ejecutables
cp "$B/scon4-core.exe" "$SAL/ronin-iv-core-$commit.dbg.exe"
strip --strip-debug -o "$D/ronin-iv-core.exe" "$B/scon4-core.exe"
strip -o "$D/ronin-iv.exe" "$B/ronin-iv.exe"

# ---- las DLL: todo lo que no es de Windows, solo de /ucrt64/bin o de la build (ldd ya sigue las dependencias de las dependencias)
mapfile -t dlls < <(ldd "$B/scon4-core.exe" | awk '{print $3}' | grep -iv -e '^/c/windows/' -e '^$' | sort -u)
paquetes=()
for d in "${dlls[@]}"; do
    case $d in
        /ucrt64/bin/*) cp "$d" "$D/"; paquetes+=("$(pacman -Qqo "$d")") ;;
        "$B"/*) cp "$d" "$D/" ;;
        *) falla "DLL de un sitio que no es MSYS2 UCRT64 ni la build: $d" ;;
    esac
done
for f in dxil.dll dxcompiler.dll; do [[ ! -e $D/$f ]] || falla "$f no va en el paquete (U3)"; done
x=$(ldd "$B/ronin-iv.exe" | awk '{print $3}' | grep -iv -e '^/c/windows/' -e '^$' || true)
[[ -z $x ]] || falla "el lanzador pide DLL que no son de Windows: $x"
mapfile -t paquetes < <(printf '%s\n' "${paquetes[@]}" mingw-w64-ucrt-x86_64-fmt | sort -u)   # fmt: en estático, sin DLL

# ---- las licencias
cp "$R/LICENSE" "$D/licencias/ronin-iv-GPL-3.0-or-later.LICENSE"
for p in "${paquetes[@]}"; do
    n=${p#mingw-w64-ucrt-x86_64-}
    v=$(pacman -Q "$p" | cut -d' ' -f2)
    [[ -d /ucrt64/share/licenses/$n ]] || falla "el paquete $p no trae licencia en /ucrt64/share/licenses/$n"
    cp -r "/ucrt64/share/licenses/$n" "$D/licencias/$n-$v"
done
cp "$DAWN_LIC" "$D/licencias/dawn-v20260807.225922.LICENSE"
cp "$DEV/_deps/aurora-src/LICENSE" "$D/licencias/aurora.LICENSE"
cp "$DEV/_deps/imgui-src/LICENSE.txt" "$D/licencias/imgui.LICENSE"
cp "$DEV/_deps/tracy-src/LICENSE" "$D/licencias/tracy.LICENSE"
{
    echo "ronin-iv-core.exe y ronin-iv.exe son GPL-3.0-or-later (ronin-iv-GPL-3.0-or-later.LICENSE). Lo que va al lado (las DLL) o dentro, con su"
    echo "licencia en esta carpeta (una carpeta por paquete de MSYS2 UCRT64, con su versión, tal como la trae el paquete):"
    for p in "${paquetes[@]}"; do echo "- $(pacman -Q "$p")"; done
    echo "- webgpu_dawn.dll: Dawn v20260807.225922 precompilado (github.com/encounter/dawn; BSD-3-Clause, con los avisos de lo que lleva"
    echo "  dentro en dawn-v20260807.225922.LICENSE). Necesita el runtime de Visual C++ de Microsoft, que NO va en el paquete."
    echo "- dentro de ronin-iv-core.exe, en estático: aurora (MIT), Dear ImGui (MIT), Tracy (BSD-3-Clause), fmt (MIT) y libgcc/libstdc++ de"
    echo "  GCC (GPL-3 con la excepción de la biblioteca de GCC; carpetas libgcc-* y libstdc++-*)."
} > "$D/licencias/LEEME.txt"

# ---- los textos
sed 's/$/\r/' "$R/tools/windows/LEEME-dist.txt" > "$D/LEEME.txt"
cp "$R/tools/windows/ronin-iv-consola.bat" "$D/"
cp "$R/tools/windows/cortafuegos.bat" "$D/"
{
    echo "Rōnin IV para Windows — $(date '+%d/%m/%y %H:%M')"
    echo "commit: $commit$sucio"
    echo "código: $huella"
    echo "compilador: $(gcc --version | head -1)"
    echo "Dawn: v20260807.225922 (encounter/dawn, dawn-windows-amd64.tar.gz)"
    echo "paquetes de MSYS2 UCRT64:"
    for p in "${paquetes[@]}"; do echo "  $(pacman -Q "$p")"; done
} | sed 's/$/\r/' > "$D/VERSIONES.txt"

# ---- ninguna ruta de esta máquina en lo nuestro (las DLL de terceros son como las da MSYS2: libglib lleva «/ucrt64/share/locale»)
rutas=$(cd "$D" && LC_ALL=C grep -a -l -i -E "$(cygpath -m "$R" | sed 's/[.]/[.]/g')|$(cygpath -w "$R" | sed 's/[\\.]/[&]/g')|[a-z]:[/\\]msys64|[a-z]:[/\\]users[/\\]" \
        ronin-iv.exe ronin-iv-core.exe ./*.txt ./*.bat || true)
[[ -z $rutas ]] || falla "llevan rutas de esta máquina: $rutas"

# ---- el manifiesto y el zip
{
    echo "# Rōnin IV para Windows: $(date '+%d/%m/%y %H:%M') — tools/windows/construir.sh $(sha256sum < "$R/tools/windows/construir.sh" | cut -c1-16)"
    echo "fuente: $commit$sucio; $huella"
    echo "con símbolos: ronin-iv-core-$commit.dbg.exe $(sha256sum < "$SAL/ronin-iv-core-$commit.dbg.exe" | cut -c1-64)"
    (cd "$D" && find . -type f ! -path './licencias/*' -print0 | sort -z | xargs -0 sha256sum)
} > "$SAL/MANIFIESTO.txt"
if [[ $zip == 1 ]]; then
    rm -f "$SAL"/scon4-windows-*.zip "$SAL"/ronin-iv-windows-*.zip
    python3 -I - "$SAL" "ronin-iv-windows-$commit.zip" << 'FIN'
import os, sys, zipfile
sal, nombre = sys.argv[1], sys.argv[2]
with zipfile.ZipFile(os.path.join(sal, nombre), 'w', zipfile.ZIP_DEFLATED, compresslevel=9) as z:
    for raiz, dirs, ficheros in os.walk(os.path.join(sal, 'ronin-iv')):
        dirs.sort()
        rel = os.path.relpath(raiz, sal)
        if not ficheros and not dirs:
            z.write(raiz, rel + '/')   # iso\ vacía
        for f in sorted(ficheros):
            z.write(os.path.join(raiz, f), os.path.join(rel, f))
FIN
fi
echo "construir.sh: listo: $D ($(du -sh "$D" | cut -f1), ${#dlls[@]} DLL)$([[ $zip == 1 ]] && echo "; $SAL/ronin-iv-windows-$commit.zip ($(du -h "$SAL/ronin-iv-windows-$commit.zip" | cut -f1))")"
