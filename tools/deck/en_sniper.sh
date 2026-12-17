#!/usr/bin/env bash
# RKO (24/11/26 19:36) — T8.27 (B): ejecuta un binario (por defecto el scon4-core portable de tools/deck/construir.sh) DENTRO del contenedor del
# Steam Runtime 3 «sniper», con las mismas variables SCON4_* y SDL_* del entorno de quien llama y en la misma carpeta: así
# tools/verify/lockstep.sh lo usa como BIN_SIN/BIN_VEN tal cual (lo llama con «boot ISO …»), y la prueba ve el binario con el glibc 2.31
# y las bibliotecas del runtime, no las de EtrOS.
#   EN_SNIPER_BIN=build/deck/dist/scon4/scon4-core BIN_SIN=tools/deck/en_sniper.sh tools/verify/lockstep.sh --variantes sin0,sin …
# Variables: EN_SNIPER_BIN (el binario; ruta dentro del repo), EN_SNIPER_IMAGEN (registry.gitlab.steamos.cloud/steamrt/sniper/sdk:latest),
#   EN_SNIPER_MEM (tope de memoria del contenedor; 3g, como MEM de lockstep.sh), EN_SNIPER_CPUS (4-15).
# Docker: sin --privileged, --network none, --user del usuario, solo el repo montado (en la misma ruta; la ISO tiene que estar dentro:
# orig/SG4JDA/SG4JDA.iso es un enlace fuera del repo y NO se ve), HOME y TMPDIR en build/ (EN_SNIPER_TMP; build/deck/tmp). Sin GPU (no
# se pasa /dev/dri): la variante «ven» (Vulkan) no tiene dispositivo; «nulo» (Dawn Null) sí funciona. El contenedor no hereda setarch -R
# (el seccomp de docker no deja cambiar la personalidad): el port no depende de la disposición de memoria del host (lo dice el lockstep).
set -uo pipefail
R=$(cd "$(dirname "$0")/../.." && pwd)
bin=${EN_SNIPER_BIN:-$R/build/deck/dist/scon4/scon4-core}; [[ $bin == /* ]] || bin=$R/$bin
tmp=${EN_SNIPER_TMP:-$R/build/deck/tmp}; [[ $tmp == /* ]] || tmp=$R/$tmp
[[ -x $bin ]] || { echo "en_sniper.sh: falta $bin" >&2; exit 77; }
mkdir -p "$tmp/home"
env_args=()
while IFS= read -r -d '' kv; do
    k=${kv%%=*}
    case $k in SCON4_*|SDL_*) env_args+=(-e "$k") ;; esac
done < <(env -0)
exec docker run --rm --init --network none --user "$(id -u):$(id -g)" --memory "${EN_SNIPER_MEM:-3g}" --memory-swap "${EN_SNIPER_MEM:-3g}" \
    --cpuset-cpus "${EN_SNIPER_CPUS:-4-15}" -v "$R:$R" -w "$PWD" -e HOME="$tmp/home" -e TMPDIR="$tmp" "${env_args[@]}" \
    "${EN_SNIPER_IMAGEN:-registry.gitlab.steamos.cloud/steamrt/sniper/sdk:latest}" "$bin" "$@"
