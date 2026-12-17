#!/usr/bin/env bash
# RKO (24/11/26 19:26) — T8.27 (B): la parte de tools/deck/construir.sh que corre DENTRO del contenedor del Steam Runtime 3 «sniper».
# No se llama a mano: construir.sh la lanza con SAL, JOBS, CTEST, HOME y TMPDIR (todo dentro de SAL) y sin red. Configura el preset
# linux-gcc-ventana en SAL/build-<etiqueta>-gcc16 con GCC 16.2.0 compilado aquí (tools/deck/gcc_sniper.sh; el del SDK no vale), las
# fuentes ya comprobadas de SAL/fuentes (FETCHCONTENT_SOURCE_DIR_*) y el Dawn precompilado con su sha256 (SCON4_DAWN_PAQUETE); compila
# scon4-core; lo copia a SAL/dist/scon4 sin la información de depuración (la tabla de símbolos se queda: UNIMPL nombra a quien llama)
# con las bibliotecas que hay que llevar en lib/ y sus licencias; y comprueba: ninguna versión de GLIBC por encima de 2.31 (la del
# runtime; SteamOS 3.9.5 trae 2.43), ninguna biblioteca sin resolver y nada de libstdc++/libgcc/zstd exportado por el ejecutable.
set -euo pipefail
R=$(cd "$(dirname "$0")/../.." && pwd)
: "${SAL:?}"; FUENTE=${FUENTE:-$R}; FU=$SAL/fuentes B=$SAL/build-${ETIQUETA:-arbol}-gcc16 D=$SAL/dist/ronin-iv
mkdir -p "$HOME" "$TMPDIR"
# el compilador: GCC 16.2.0 propio (tools/deck/gcc_sniper.sh), no el gcc 14 del SDK (compila mal scalar_storage_order)
[[ -x $SAL/gcc16/bin/gcc ]] || bash "$R/tools/deck/gcc_sniper.sh"
CC=$SAL/gcc16/bin/gcc CXX=$SAL/gcc16/bin/g++
grep -q '^NAME="Steam Runtime"' /etc/os-release || { echo "dentro_sniper.sh: esto no es el Steam Runtime" >&2; exit 2; }
echo "== $(. /etc/os-release; echo "$PRETTY_NAME ${BUILD_ID:-}") · $(ldd --version | head -1) · $($CC --version | head -1) · $(cmake --version | head -1)"

# sqlite: la 3.34 de sniper no tiene sqlite3_changes64 (aurora, lib/webgpu/gpu_cache.cpp): se usa la amalgama que fija aurora (3.51.3,
# estática); para que aurora no encuentre la del sistema se apaga find_package(SQLite3) y pkg-config pasa por SAL/pkg-config-sin-sqlite
# (dice que no hay sqlite3 y deja pasar lo demás: apagar pkg-config entero rompe la configuración de SDL3, que busca X11/Fontconfig).
printf '%s\n' '#!/bin/sh' '# generado por tools/deck/dentro_sniper.sh: pkg-config sin sqlite3' \
    'for a in "$@"; do case $a in sqlite3) exit 1 ;; esac; done' 'exec /usr/bin/pkg-config "$@"' > "$SAL/pkg-config-sin-sqlite"
chmod +x "$SAL/pkg-config-sin-sqlite"
# El Dawn precompilado pide a glibc __isoc23_strto* (2.38) y __libc_single_threaded (2.32): tools/deck/glibc_compat.c, en
# SAL/deck_glibc/libdeck_glibc.a, al final de la línea de enlace (CMAKE_CXX_STANDARD_LIBRARIES) y sin exportar (--exclude-libs).
mkdir -p "$SAL/deck_glibc"
"$CC" -O2 -std=gnu11 -Wall -Wextra -c "$R/tools/deck/glibc_compat.c" -o "$SAL/deck_glibc/glibc_compat.o"
ar rcs "$SAL/deck_glibc/libdeck_glibc.a.nuevo" "$SAL/deck_glibc/glibc_compat.o" && mv "$SAL/deck_glibc/libdeck_glibc.a.nuevo" "$SAL/deck_glibc/libdeck_glibc.a"
# SDL3 propio (3.4.20, la misma versión que EtrOS): el de sniper (3.4.18) enlaza DIRECTAMENTE X11 y extensiones, Wayland, libdecor,
# PulseAudio, fribidi… (el runtime los garantiza; SteamOS fuera del runtime, no todos, y meter los de sniper en lib/ taparía los del
# sistema que carga Mesa). Compilado con SDL_DEPS_SHARED=ON (lo de serie): todo eso lo abre con dlopen del sistema y su NEEDED es solo
# glibc. Se instala en SAL/sdl3-inst y el port lo encuentra con SDL3_DIR.
if [[ ! -f $SAL/sdl3-inst/lib/cmake/SDL3/SDL3Config.cmake ]]; then
    cmake -S "$FU/SDL3" -B "$SAL/sdl3-build" -G Ninja -DCMAKE_BUILD_TYPE=Release -DCMAKE_C_COMPILER="$CC" -DCMAKE_INSTALL_PREFIX="$SAL/sdl3-inst" \
        -DCMAKE_INSTALL_LIBDIR=lib -DSDL_SHARED=ON -DSDL_STATIC=OFF -DSDL_TEST_LIBRARY=OFF -DSDL_TESTS=OFF -DSDL_EXAMPLES=OFF \
        -DSDL_DEPS_SHARED=ON -DSDL_VENDOR_INFO="scon4 T8.27 (sniper)" > "$SAL/sdl3.log" 2>&1 &&
    cmake --build "$SAL/sdl3-build" -j"${JOBS:-4}" >> "$SAL/sdl3.log" 2>&1 && cmake --install "$SAL/sdl3-build" >> "$SAL/sdl3.log" 2>&1 ||
        { tail -30 "$SAL/sdl3.log"; echo "dentro_sniper.sh: SDL3 falla ($SAL/sdl3.log)" >&2; exit 1; }
fi
echo "== SDL3 3.4.20 con dlopen de: $(grep -E '^-- dynamic ' "$SAL/sdl3.log" | awk '{print $5}' | tr '\n' ' ')"
# ---- configurar (siempre: así cambia la caché si cambia este guion) y compilar
# (Con el gcc 14 del SDK hacía falta -fno-peephole2: error interno en port/src/musyx/seq.c. Con GCC 16, nada: las banderas de EtrOS.)
# <drm/drm.h> (port/src/gfx/vblank.c): en sniper las cabeceras uapi del DRM solo están como /usr/include/libdrm/drm*.h (libdrm-dev);
# SAL/incluir/drm es un enlace a esa carpeta (dentro del contenedor) y va con -isystem. Son del núcleo 5.x: les falta
# DRM_MODE_CONNECTOR_USB (= 20 en include/uapi/drm/drm_mode.h del núcleo actual), que vblank.c solo usa para el nombre del conector.
mkdir -p "$SAL/incluir"; [[ -L $SAL/incluir/drm ]] || ln -s /usr/include/libdrm "$SAL/incluir/drm"
# RKO (17/12/26 15:35) — release v0.1.0: -ffile-prefix-map quita las rutas de esta máquina (/home/<usuario>/…) de los __FILE__ del
# binario: quedan «arbol-<sha>/port/src/…» y «fuentes/aurora/…». No toca port/ (la huella de red es la misma) ni el comportamiento.
MAPA="-ffile-prefix-map=$SAL/= -ffile-prefix-map=$FUENTE/="
if :; then
    (cd "$FUENTE/port" && cmake --preset linux-gcc-ventana -B "$B" \
        -DCMAKE_C_COMPILER="$CC" -DCMAKE_CXX_COMPILER="$CXX" "-DCMAKE_C_FLAGS=-isystem $SAL/incluir -DDRM_MODE_CONNECTOR_USB=20 $MAPA" \
        "-DCMAKE_CXX_FLAGS=$MAPA" \
        -DFETCHCONTENT_SOURCE_DIR_AURORA="$FU/aurora" -DFETCHCONTENT_SOURCE_DIR_IMGUI="$FU/imgui" \
        -DFETCHCONTENT_SOURCE_DIR_TRACY="$FU/tracy" -DFETCHCONTENT_SOURCE_DIR_XXHASH="$FU/xxhash" \
        "-DFETCHCONTENT_SOURCE_DIR_ABSEIL-CPP=$FU/abseil-cpp" -DFETCHCONTENT_SOURCE_DIR_FMT="$FU/fmt" -DFETCHCONTENT_SOURCE_DIR_ZSTD="$FU/zstd" \
        -DFETCHCONTENT_SOURCE_DIR_SQLITE3="$FU/sqlite3" -DCMAKE_DISABLE_FIND_PACKAGE_SQLite3=ON -DCMAKE_DISABLE_FIND_PACKAGE_PkgConfig=OFF -DPKG_CONFIG_EXECUTABLE="$SAL/pkg-config-sin-sqlite" \
        -DSDL3_DIR="$SAL/sdl3-inst/lib/cmake/SDL3" \
        -DSCON4_DAWN_PAQUETE="$SAL/descargas/dawn-linux-x86_64-v20260807.225922.tar.gz" \
        "-DCMAKE_EXE_LINKER_FLAGS=-static-libstdc++ -static-libgcc -Wl,--disable-new-dtags -Wl,--exclude-libs,libstdc++.a:libgcc.a:libgcc_eh.a:libzstd.a:libfmt.a:libsqlite3.a:libdeck_glibc.a" \
        -DCMAKE_CXX_STANDARD_LIBRARIES="$SAL/deck_glibc/libdeck_glibc.a" \
        '-DCMAKE_BUILD_RPATH=$ORIGIN/lib') > "$SAL/configurar.log" 2>&1 || { tail -40 "$SAL/configurar.log"; echo "dentro_sniper.sh: configurar falla ($SAL/configurar.log)" >&2; exit 1; }
    grep -E "aurora: (Using|Fetching)" "$SAL/configurar.log" || true
fi
objetivo=(--target scon4-core); [[ ${CTEST:-0} == 1 ]] && objetivo=()
cmake --build "$B" -j"${JOBS:-4}" "${objetivo[@]}" > "$SAL/compilar.log" 2>&1 || { tail -40 "$SAL/compilar.log"; echo "dentro_sniper.sh: compilar falla ($SAL/compilar.log)" >&2; exit 1; }
echo "== compilado: $B/scon4-core"

# ---- empaquetar (una carpeta nueva; la de antes, si la hay, se aparta a SAL/dist/viejo-<fecha> sin borrarla)
[[ -e $D ]] && mv "$D" "$SAL/dist/viejo-$(date +%Y%m%d-%H%M%S)"
mkdir -p "$D/lib" "$D/licencias"
objcopy --strip-debug "$B/scon4-core" "$D/ronin-iv-core"
# CMake añade al RPATH la carpeta de SAL/sdl3-inst/lib (una ruta de esta máquina): se deja solo $ORIGIN/lib reescribiendo la cadena en su
# sitio (como chrpath, que sniper no trae): la nueva es más corta y el resto se rellena con ceros.
python3 -I - "$D/ronin-iv-core" << 'FIN'
import sys
p = sys.argv[1]; b = bytearray(open(p, 'rb').read())
i = b.find(b'$ORIGIN/lib:'); assert i >= 0, 'sin RPATH $ORIGIN/lib:'
j = b.index(b'\0', i); viejo = bytes(b[i:j]); nuevo = b'$ORIGIN/lib'
assert b.find(viejo, j) < 0, 'la cadena del RPATH sale dos veces'
b[i:j] = nuevo + b'\0' * (len(viejo) - len(nuevo))
open(p, 'wb').write(b); print('RPATH:', viejo.decode(), '->', nuevo.decode())
FIN
cp "$FUENTE/LICENSE" "$D/LICENSE"
# RKO (24/11/26 20:49) — T8.27 (R): lo que propuso C (AVISOS 19:49): el lanzador, el LEEME y el icono en la raíz del dist (scon4.sh encuentra
# scon4-core a su lado); así el dist se usa tal cual, sin el kit.
install -m 755 "$FUENTE/tools/deck/ronin-iv.sh" "$D/ronin-iv.sh"
install -m 644 "$FUENTE/tools/deck/LEEME-dist.txt" "$D/LEEME.txt"
install -m 644 "$FUENTE/assets/marca/icono-256.png" "$D/icono.png"  # RKO (17/12/26 18:49) — Rōnin IV: el icono de Codex (assets/marca)
# Las compartidas que pide: van en lib/ SOLO las de LLEVAR; las de SISTEMA las pone SteamOS (hojas estables que tiene seguro: zlib);
# glibc nunca. Cualquier otra = fallo (para decidir a mano). Vulkan, Wayland/X11, el audio y libdecor llegan por dlopen de SDL/Dawn.
glibc='^(libc|libm|libdl|libpthread|librt|libresolv|libutil|libanl|libmvec|ld-linux-x86-64)\.so'
llevar='^(libSDL3\.so\.0|libfreetype\.so\.6|libpng16\.so\.16|libbrotlidec\.so\.1|libbrotlicommon\.so\.1)$'
sistema='^(libz\.so\.1)$'
fallo=0
declare -A paquetes=()
while read -r so ruta; do
    [[ $so =~ $glibc ]] && continue
    if [[ $so =~ $sistema ]]; then echo "sistema: $so (de SteamOS)"; continue; fi
    [[ $so =~ $llevar ]] || { echo "FALLO: $so ($ruta) no está ni en llevar ni en sistema"; fallo=1; continue; }
    cp -L "$ruta" "$D/lib/$so"
    if [[ $ruta == "$SAL/sdl3-inst/"* ]]; then p=SDL3-3.4.20; cp "$FU/SDL3/LICENSE.txt" "$D/licencias/SDL3-3.4.20.LICENSE"
    else p=$(dpkg -S "$(realpath "$ruta")" 2>/dev/null | head -1 | cut -d: -f1) || p=; [[ -n $p ]] && paquetes[$p]=1; fi
    echo "lib/$so ← $ruta (${p:-?})"
done < <(ldd "$B/scon4-core" | awk '$2 == "=>" && $3 ~ /^\// {print $1, $3}')
for p in "${!paquetes[@]}"; do cp "/usr/share/doc/$p/copyright" "$D/licencias/$p.copyright"; done
# lo enlazado en estático
cp "$FU/gcc-16.2.0/COPYING3" "$D/licencias/libstdc++-libgcc-gcc-16.COPYING3"; cp "$FU/gcc-16.2.0/COPYING.RUNTIME" "$D/licencias/libstdc++-libgcc-gcc-16.COPYING.RUNTIME"   # GPL-3 con la excepción de la biblioteca de GCC
cp "$FU/abseil-cpp/LICENSE" "$D/licencias/abseil-cpp-20240722.0.LICENSE"
cp "$FU/fmt/LICENSE" "$D/licencias/fmt-12.1.0.LICENSE"
grep -m1 -B3 -A6 'The author disclaims copyright' "$FU/sqlite3/sqlite3.c" > "$D/licencias/sqlite-3.51.3.dominio-publico.txt"   # la dedicatoria al dominio público
cp "$FU/zstd/LICENSE" "$D/licencias/zstd-1.5.7.LICENSE"
cp "$FU/imgui/LICENSE.txt" "$D/licencias/imgui-1.91.9b-docking.LICENSE"
cp "$FU/xxhash/LICENSE" "$D/licencias/xxhash-0.8.3.LICENSE"
cp "$FU/tracy/LICENSE" "$D/licencias/tracy-0.14.1.LICENSE"
cp "$FU/aurora/LICENSE" "$D/licencias/aurora.LICENSE"
cp "$SAL/descargas/dawn-LICENSE.txt" "$D/licencias/dawn.LICENSE"   # Dawn/Tint (BSD-3) y lo que trae dentro (abseil, SPIRV-Tools…)
cat > "$D/licencias/LEEME.txt" << 'FIN'
ronin-iv-core es GPL-3.0-or-later (../LICENSE). Lo que va dentro o al lado, con su licencia en esta carpeta:
- lib/: SDL3 3.4.20 (Zlib, compilado de la fuente oficial), FreeType (FTL o GPLv2; se usa bajo FTL), libpng (libpng), brotli (MIT):
  los *.copyright de Debian/Steam Runtime 3 sniper y SDL3-3.4.20.LICENSE.
- en el ejecutable (estático): libstdc++/libgcc de GCC 16.2.0 (GPL-3 con la excepción de la biblioteca de GCC), abseil 20240722.0 (Apache-2.0),
  fmt 12.1.0 (MIT), zstd 1.5.7 (BSD), sqlite 3.51.3 (dominio público), Dear ImGui 1.91.9b-docking (MIT), xxhash 0.8.3 (BSD-2),
  Tracy 0.14.1 (BSD-3), aurora (MIT) y Dawn v20260807.225922 (BSD-3, con sus terceros en dawn.LICENSE).
FIN

# ---- comprobar
max=$(for f in "$D/ronin-iv-core" "$D"/lib/*; do objdump -T "$f"; done | grep -oE 'GLIBC_[0-9]+\.[0-9]+(\.[0-9]+)?' | sort -uV | tail -1 || true)
echo "== GLIBC más alta pedida (binario + lib/): $max"
[[ $(printf '%s\n' "$max" GLIBC_2.31 | sort -V | tail -1) == GLIBC_2.31 ]] || { echo "FALLO: pide $max > GLIBC_2.31"; fallo=1; }
x=$(for f in "$D/ronin-iv-core" "$D"/lib/*; do objdump -T "$f"; done | grep -oE '(GLIBCXX|CXXABI)_[0-9.]+' | sort -uV | tr '\n' ' ' || true)
echo "== GLIBCXX/CXXABI pedidas: ${x:-ninguna}"
[[ -z $x ]] || { echo "FALLO: pide libstdc++ del sistema"; fallo=1; }
if ldd "$D/ronin-iv-core" | grep -q 'not found'; then ldd "$D/ronin-iv-core" | grep 'not found'; fallo=1; fi
fuera=$(ldd "$D/ronin-iv-core" | awk '$2 == "=>" && $3 ~ /^\// {print $1, $3}' | grep -vE "$glibc" | grep -vE "^libz\.so\.1 " | grep -v " $D/lib/" || true)
[[ -z $fuera ]] || { echo "FALLO: se resuelven fuera de lib/:"; echo "$fuera"; fallo=1; }
for f in "$D"/lib/*; do n=$(readelf -d "$f" | awk '/NEEDED/ {gsub(/[][]/, "", $5); print $5}' | grep -vE "$glibc" | grep -vE "$sistema" | while read -r q; do [[ -e $D/lib/$q ]] || echo "$q"; done || true); [[ -z $n ]] || { echo "FALLO: $(basename "$f") pide $n y no está en lib/"; fallo=1; }; done
pat='^(_ZNS|_ZNKS|_ZSt|_ZTVSt|_ZTISt|__cxa_|__gxx_|_Unwind_|ZSTD_|ZDICT_|_ZN3fmt|__isoc23_|__libc_single_threaded|sqlite3_)'
exp=$(nm -D --defined-only "$D/ronin-iv-core" | awk '{print $3}' | grep -cE "$pat" || true)
echo "== símbolos de libstdc++/libgcc/zstd/fmt/sqlite/compat exportados por el ejecutable: $exp"
[[ $exp == 0 ]] || { nm -D --defined-only "$D/ronin-iv-core" | awk '{print $3}' | grep -E "$pat" | head; fallo=1; }
rp=$(readelf -d "$D/ronin-iv-core" | grep -E 'RPATH|RUNPATH' || true); echo "$rp"
[[ $rp == *"rpath: [\$ORIGIN/lib]"* && $rp != *RUNPATH* ]] || { echo "FALLO: el RPATH no es solo \$ORIGIN/lib"; fallo=1; }
grep -c "$R" "$D/ronin-iv-core" > /dev/null && echo "aviso: el binario aún nombra $R ($(grep -c "$R" "$D/ronin-iv-core") veces; __FILE__ de asserts/registros, inocuo)"
echo "== lib/: $(ls "$D/lib" | tr '\n' ' ')· $(du -sh "$D" | cut -f1)"
if [[ ${CTEST:-0} == 1 ]]; then (cd "$B" && ctest -j3 --output-on-failure > "$SAL/ctest.log" 2>&1); echo "== ctest rc=$? ($(tail -3 "$SAL/ctest.log" | head -1))"; fi
[[ $fallo == 0 ]] && echo "== dentro_sniper.sh: OK" || { echo "dentro_sniper.sh: comprobaciones FALLAN" >&2; exit 1; }
