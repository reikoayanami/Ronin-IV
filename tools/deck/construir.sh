#!/usr/bin/env bash
# RKO (24/11/26 19:26) — T8.27 (B): la build portable de scon4-core para SteamOS / Steam Deck (docs: ADR 007, fila T8.27).
# Compila scon4-core CON ventana (el preset linux-gcc-ventana) dentro del contenedor del Steam Runtime 3 «sniper» (glibc 2.31, gcc 14
# del SDK) y lo empaqueta en SAL/dist/ronin-iv/: el binario (RPATH $ORIGIN/lib, DT_RPATH para que valga también para las dependencias de
# las bibliotecas), lib/ con las bibliotecas compartidas que no son de glibc, licencias/ y LEEME.txt. libstdc++ y libgcc van
# en estático (el g++-14 de sniper no trae libstdc++.so) y ni ellas ni zstd/fmt se exportan (--exclude-libs): con -rdynamic,
# Mesa/RADV de la Deck (C++ y zstd) se enlazarían a las nuestras.
# El compilador: GCC 16.2.0 compilado DENTRO de sniper (tools/deck/gcc_sniper.sh; el gcc 14 del SDK compila mal scalar_storage_order,
# que el C del juego usa en todas partes: ver la cabecera de gcc_sniper.sh). Lo que el SDK no trae (abseil, fmt, zstd; sqlite ≥ 3.37: aurora usa sqlite3_changes64 y sniper trae la 3.34) y lo que aurora baja al configurar (Dawn precompilado, imgui, Tracy, xxhash) se baja AQUÍ,
# fuera del contenedor, a SAL/descargas, con su sha256 comprobado SIEMPRE (los de aurora/port/src/gfx; abseil, el del Bazel Central
# Registry; SDL3, el «digest» de su release en GitHub); aurora sale del espejo local (o de GitHub) en el SHA fijado y con patches/aurora aplicados. El contenedor corre sin red.
# Uso: tools/deck/construir.sh [--sin-red] [--ctest] [--rev REV]
#   --rev REV   compila una revisión del repo (git archive REV → SAL/arbol-<sha12>/), no el árbol de trabajo (que otros pueden estar
#               editando); el árbol de CMake va en SAL/build-<sha12> (sin --rev: SAL/build-arbol)
#   --mas RUTA  (repetible, con --rev) además copia encima ese fichero del árbol de trabajo (un arreglo aún sin commit); la etiqueta
#               lleva la huella de esos ficheros: SAL/arbol-<sha12>-mas<huella8>
#   --sin-red   no baja nada (falla si falta una descarga)
#   --ctest     además compila todo y pasa ctest dentro del contenedor (sin GPU: lo que pida ventana visible puede saltar/fallar)
# Variables: SAL (carpeta de trabajo; por defecto build/deck), IMAGEN (registry.gitlab.steamos.cloud/steamrt/sniper/sdk:latest),
#   JOBS (4), MEM (tope de memoria del contenedor; 8g), CPUS (hilos del contenedor; 4-15, como tools/aislar.sh).
# Docker: sin --privileged, --network none, --user del usuario, montando SOLO el repo (en la misma ruta). El contenedor no pasa por
# tools/aislar.sh (corre en el cgroup de dockerd): el tope de memoria y CPU se lo pone docker (--memory, --cpuset-cpus).
# Salida: SAL/dist/ronin-iv/ (lo que se copia a la Deck), SAL/dist/MANIFIESTO.txt, SAL/build/ (el árbol de CMake), SAL/*.log.
set -euo pipefail
R=$(cd "$(dirname "$0")/../.." && pwd)
SAL=${SAL:-$R/build/deck}; [[ $SAL == /* ]] || SAL=$R/$SAL
SAL=$(realpath -m "$SAL"); [[ $SAL == "$R"/* ]] || { echo "construir.sh: SAL tiene que estar dentro del repo (es lo único que se monta)" >&2; exit 2; }
IMAGEN=${IMAGEN:-registry.gitlab.steamos.cloud/steamrt/sniper/sdk:latest}
red=1 ctest=0 rev= mas=()
while [[ $# -gt 0 ]]; do
    case $1 in --sin-red) red=0 ;; --ctest) ctest=1 ;; --rev) rev=${2:?}; shift ;; --mas) mas+=("${2:?}"); shift ;;
        *) echo "uso: tools/deck/construir.sh [--sin-red] [--ctest] [--rev REV [--mas RUTA]…]" >&2; exit 2 ;; esac
    shift
done
DESC=$SAL/descargas FU=$SAL/fuentes
mkdir -p "$DESC" "$FU" "$SAL/tmp/home"
if [[ -n $rev ]]; then
    sha_rev=$(git -C "$R" rev-parse --verify "$rev^{commit}"); etiqueta=${sha_rev:0:12}
    if [[ ${#mas[@]} -gt 0 ]]; then
        for f in "${mas[@]}"; do [[ -f $R/$f ]] || { echo "construir.sh: --mas $f no existe en el árbol de trabajo" >&2; exit 2; }; done
        etiqueta+=-mas$( (cd "$R" && printf '%s\n' "${mas[@]}" | sort | while read -r f; do echo "$f"; cat "$f"; done) | sha256sum | cut -c1-8)
    fi
    FUENTE=$SAL/arbol-$etiqueta
    if [[ ! -d $FUENTE ]]; then
        mkdir "$FUENTE"; git -C "$R" archive "$sha_rev" | tar -x -C "$FUENTE"
        for f in "${mas[@]}"; do mkdir -p "$(dirname "$FUENTE/$f")"; cp "$R/$f" "$FUENTE/$f"; done
    fi
else
    FUENTE=$R etiqueta=arbol
fi
docker image inspect "$IMAGEN" > /dev/null 2>&1 || { echo "construir.sh: falta la imagen $IMAGEN (docker pull)" >&2; exit 77; }

# ---- 1. descargas con sha256: fichero|url|sha256|carpeta en fuentes/ (vacía = no se extrae)
descargas=(
  "abseil-cpp-20240722.0.tar.gz|https://github.com/abseil/abseil-cpp/releases/download/20240722.0/abseil-cpp-20240722.0.tar.gz|f50e5ac311a81382da7fa75b97310e4b9006474f9560ac46f54a9967f07d4ae3|abseil-cpp"
  "fmt-12.1.0.tar.gz|https://github.com/fmtlib/fmt/archive/refs/tags/12.1.0.tar.gz|ea7de4299689e12b6dddd392f9896f08fb0777ac7168897a244a6d6085043fea|fmt"
  "zstd-1.5.7.tar.gz|https://github.com/facebook/zstd/releases/download/v1.5.7/zstd-1.5.7.tar.gz|eb33e51f49a15e023950cd7825ca74a4a2b43db8354825ac24fc1b7ee09e6fa3|zstd"
  "imgui-v1.91.9b-docking.tar.gz|https://github.com/ocornut/imgui/archive/refs/tags/v1.91.9b-docking.tar.gz|466fdef9b18de15f0bb6e288e3d00ffa3d82200ec458ce5e4f724a161d9528a5|imgui"
  "xxhash-v0.8.3.tar.gz|https://github.com/Cyan4973/xxHash/archive/refs/tags/v0.8.3.tar.gz|aae608dfe8213dfd05d909a57718ef82f30722c392344583d3f39050c7f29a80|xxhash"
  "tracy-v0.14.1.zip|https://github.com/wolfpld/tracy/archive/refs/tags/v0.14.1.zip|908f3a2917fa86a247abfcf85dcf04bad1db6986a4d40f94b70512f3e9e98d5b|tracy"
  "SDL3-3.4.20.tar.gz|https://github.com/libsdl-org/SDL/releases/download/release-3.4.20/SDL3-3.4.20.tar.gz|f3bb06f55bed9557227a700af2ea62e49497ebdf58037732a731a5fb3ef8581f|SDL3"
  "sqlite-amalgamation-3510300.zip|https://sqlite.org/2026/sqlite-amalgamation-3510300.zip|acb1e6f5d832484bf6d32b681e858c38add8b2acdfd42ac5df24b8afb46552b4|sqlite3"
  "gcc-16.2.0.tar.xz|https://ftp.gnu.org/gnu/gcc/gcc-16.2.0/gcc-16.2.0.tar.xz|e6738e29597f733270731aa90600f37ffdc045079dfc27ec7e8192cc81085c3e|gcc-16.2.0"
  "gcc-16.2.0.tar.xz.sig|https://ftp.gnu.org/gnu/gcc/gcc-16.2.0/gcc-16.2.0.tar.xz.sig|43d73202dcede15d31001c6ba0d28723014ef57e4dc815631772daadbe23bcd2|"
  "dawn-linux-x86_64-v20260807.225922.tar.gz|https://github.com/encounter/dawn/releases/download/v20260807.225922/dawn-linux-x86_64.tar.gz|2a4523426ab9b3a8970b4e151c3b005304ad37c2c01bcff80c78fffe486fc768|"
  "dawn-LICENSE.txt|https://raw.githubusercontent.com/encounter/dawn/v20260807.225922/LICENSE|0493f897193af1796d5054659f45ec7d4c5af648fa67a99f01d30e55cc805abc|"
)
for d in "${descargas[@]}"; do
    IFS='|' read -r f url sha dir <<< "$d"
    if [[ ! -f $DESC/$f ]]; then
        [[ $red == 1 ]] || { echo "construir.sh: falta $DESC/$f (--sin-red)" >&2; exit 1; }
        echo "baja $f"
        curl -sSL --fail -o "$DESC/$f.parcial" "$url"
        mv "$DESC/$f.parcial" "$DESC/$f"
    fi
    echo "$sha  $DESC/$f" | sha256sum -c --quiet - || { echo "construir.sh: sha256 DISTINTO en $DESC/$f" >&2; exit 1; }
    if [[ -n $dir && ! -d $FU/$dir ]]; then
        mkdir "$FU/$dir"
        case $f in
            *.zip) python3 -I -c 'import sys, zipfile, os
z = zipfile.ZipFile(sys.argv[1]); dst = sys.argv[2]
for i in z.infolist():
    p = i.filename.split("/", 1)
    if len(p) < 2 or not p[1]: continue
    t = os.path.join(dst, p[1])
    if i.is_dir(): os.makedirs(t, exist_ok=True); continue
    os.makedirs(os.path.dirname(t), exist_ok=True)
    with z.open(i) as s, open(t, "wb") as o: o.write(s.read())
    m = i.external_attr >> 16
    if m: os.chmod(t, m & 0o777)' "$DESC/$f" "$FU/$dir" ;;
            *.tar.xz) tar -xJf "$DESC/$f" -C "$FU/$dir" --strip-components=1 ;;
            *) tar -xzf "$DESC/$f" -C "$FU/$dir" --strip-components=1 ;;
        esac
    fi
done

# el sha256 de GCC se fijó tras comprobar su firma (gpgv con https://ftp.gnu.org/gnu/gnu-keyring.gpg, 24/11/26: «Good signature from
# Richard Guenther», clave 7F74F97C103468EE5D750B583AB00996FC26A641); si hay gpgv y el anillo en descargas/, se vuelve a mirar
if command -v gpgv > /dev/null && [[ -f $DESC/gnu-keyring.gpg ]]; then
    gpgv --keyring "$DESC/gnu-keyring.gpg" "$DESC/gcc-16.2.0.tar.xz.sig" "$DESC/gcc-16.2.0.tar.xz" 2> /dev/null || { echo "construir.sh: la firma de GCC NO vale" >&2; exit 1; }
fi

# ---- 2. aurora en el SHA de port/src/gfx/CMakeLists.txt, con patches/aurora aplicados (huella de los parches en fuentes/aurora.huella)
sha_aurora=$(sed -n 's/^set(SCON4_AURORA_SHA \([0-9a-f]\{40\}\)).*/\1/p' "$FUENTE/port/src/gfx/CMakeLists.txt")
[[ -n $sha_aurora ]] || { echo "construir.sh: no encuentro SCON4_AURORA_SHA" >&2; exit 1; }
huella=$(cat "$FUENTE"/patches/aurora/*.patch | sha256sum | cut -c1-64)
if [[ ! -d $FU/aurora ]]; then
    espejo=$(realpath -m "$R/../scon4-mirrors/aurora.git")
    if [[ -f $espejo/HEAD ]]; then origen=$espejo; else [[ $red == 1 ]] || { echo "construir.sh: sin espejo de aurora y --sin-red" >&2; exit 1; }; origen=https://github.com/encounter/aurora.git; fi
    git clone -q --no-checkout "$origen" "$FU/aurora"
    git -C "$FU/aurora" -c advice.detachedHead=false checkout -q "$sha_aurora"
    (cd "$FU/aurora" && cmake -DGIT=git -DPARCHES="$FUENTE/patches/aurora" -P "$FUENTE/patches/aurora/aplicar.cmake")
    echo "$huella" > "$FU/aurora.huella"
fi
[[ $(git -C "$FU/aurora" rev-parse HEAD) == "$sha_aurora" ]] || { echo "construir.sh: $FU/aurora no está en $sha_aurora: usa otra SAL" >&2; exit 1; }
[[ $(cat "$FU/aurora.huella") == "$huella" ]] || { echo "construir.sh: patches/aurora cambió desde que se aplicó en $FU/aurora: usa otra SAL" >&2; exit 1; }

# ---- 3. compilar y empaquetar dentro de sniper (tools/deck/dentro_sniper.sh)
id=$(docker image inspect --format '{{.Id}}' "$IMAGEN")
echo "$(date '+%d/%m/%y %H:%M:%S') construir.sh: imagen $IMAGEN ($id), SAL=$SAL"
docker run --rm --init --network none --user "$(id -u):$(id -g)" --memory "${MEM:-8g}" --memory-swap "${MEM:-8g}" --cpuset-cpus "${CPUS:-4-15}" \
    -v "$R:$R" -w "$R" -e HOME="$SAL/tmp/home" -e TMPDIR="$SAL/tmp" -e SAL="$SAL" -e FUENTE="$FUENTE" -e ETIQUETA="$etiqueta" -e JOBS="${JOBS:-4}" -e CTEST="$ctest" \
    "$IMAGEN" bash "$R/tools/deck/dentro_sniper.sh" 2>&1 | tee "$SAL/dentro_sniper.log"
rc=${PIPESTATUS[0]}
[[ $rc == 0 ]] || { echo "construir.sh: dentro_sniper.sh rc=$rc ($SAL/dentro_sniper.log)" >&2; exit "$rc"; }

# ---- 4. el manifiesto (fuera del contenedor: la imagen y el repo)
{
    echo "# Rōnin IV portable (Linux/SteamOS): $(date '+%d/%m/%y %H:%M') — tools/deck/construir.sh"
    if [[ -n $rev ]]; then echo "fuente: $sha_rev (git archive, $FUENTE)${mas:+ + del árbol de trabajo: ${mas[*]}}"; else
        echo "fuente: árbol de trabajo sobre $(git -C "$R" rev-parse HEAD)$(git -C "$R" diff --quiet HEAD -- port patches || echo ' (con cambios sin commit en port/ o patches/)')"; fi
    echo "guiones: tools/deck/construir.sh $(sha256sum < "$R/tools/deck/construir.sh" | cut -c1-16), dentro_sniper.sh $(sha256sum < "$R/tools/deck/dentro_sniper.sh" | cut -c1-16)"
    echo "imagen: $IMAGEN $id"
    echo "aurora: $sha_aurora + patches/aurora (huella $huella)"
    for d in "${descargas[@]}"; do IFS='|' read -r f url sha dir <<< "$d"; echo "descarga: $f $sha $url"; done
    (cd "$SAL/dist/ronin-iv" && find . -type f ! -path './licencias/*' -print0 | sort -z | xargs -0 sha256sum)
} > "$SAL/dist/MANIFIESTO.txt"
echo "construir.sh: listo: $SAL/dist/ronin-iv ($(du -sh "$SAL/dist/ronin-iv" | cut -f1)); manifiesto en $SAL/dist/MANIFIESTO.txt"
