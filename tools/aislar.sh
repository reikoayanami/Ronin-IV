#!/usr/bin/env bash
# RKO (24/10/26 20:03) — T7.10: ejecuta una orden pesada en su propio ámbito de systemd (usuario) con tope de memoria, sin swap, nice 10 y
# los hilos 8-15. Motivo: en T7.10 un guion de Python de un agente llegó a 25 GiB y el OOM killer de systemd tumbó el ámbito
# entero de la terminal, Claude Code incluido. Con el tope, el kernel mata solo esta orden (código 137) y la terminal sigue.
#   tools/aislar.sh [-m 12G] ORDEN [ARG…]     (por defecto 12G; SCON4_AISLAR_MEM también lo fija)
# RKO (24/10/26 20:05) — T7.10: además, todas las órdenes aisladas van al slice scon4.slice, con un techo COMÚN de 24G
# (SCON4_AISLAR_TOTAL; el usuario tiene 32 GiB y quiere que se use RAM, pero con límite: quedan ~8 GiB para el escritorio y
# Claude Code). El techo se fija con un drop-in de ejecución (systemctl --user set-property --runtime), que dura hasta reiniciar.
# Ejemplos: tools/aislar.sh -m 4G python3 tools/gx_omitidas.py · tools/aislar.sh -m 12G bash tools/check.sh
# RKO (29/10/26 08:28) — T5.76: el usuario sube el techo de CPU «un poco, sin llegar al 100 %»: hilos 4-15 (12 de 16, el 75 %) por
# defecto; SCON4_AISLAR_CPUS cambia la lista (la de antes era 8-15).
set -euo pipefail
mem=${SCON4_AISLAR_MEM:-12G}
total=${SCON4_AISLAR_TOTAL:-24G}
cpus=${SCON4_AISLAR_CPUS:-4-15}
if [[ ${1:-} == -m ]]; then mem=$2; shift 2; fi
[[ $# -gt 0 ]] || { echo "uso: tools/aislar.sh [-m 12G] ORDEN [ARG…]" >&2; exit 2; }
if ! systemctl --user set-property --runtime scon4.slice MemoryMax="$total" MemorySwapMax=0 2>/dev/null; then
    systemd-run --user --scope --quiet --slice=scon4.slice -- true # crea el slice la primera vez
    systemctl --user set-property --runtime scon4.slice MemoryMax="$total" MemorySwapMax=0
fi
exec systemd-run --user --scope --quiet --slice=scon4.slice -p MemoryMax="$mem" -p MemorySwapMax=0 -- nice -n 10 taskset -c "$cpus" "$@"
