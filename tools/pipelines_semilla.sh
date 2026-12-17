#!/usr/bin/env bash
# RKO (11/11/26 17:30) — T7.20 (R): la semilla de pipelines de aurora (initial_pipeline_cache.db) junto a un scon4-core con ventana, para que
# una carpeta de datos NUEVA no tenga los tirones de la caché fría (17-470 ms al entrar en cada combate; T7.20 A, build/t720/a/borrador.md).
# Sale de build/t720/a/semilla/{unir.sh,semi.sh} (T7.20 A).
#
# CÓMO VA. aurora guarda las CONFIGURACIONES de pipelines que ha usado (no el código compilado) en <datos>/cache/pipeline_cache.db y, al
# arrancar, las compila todas en segundo plano (lib/gfx/pipeline_cache.cpp: rebuild_pipeline_cache; un dibujo que necesite una antes la
# adelanta). Además, en cada arranque funde en esa base la de <carpeta del ejecutable>/initial_pipeline_cache.db (resourcesPath =
# SDL_GetBasePath(): la carpeta REAL del ejecutable; un enlace simbólico no vale, una copia sí): «Seeded pipeline cache from … (N rows
# merged …)». Esta herramienta une las bases de una o varias carpetas de datos en esa semilla (fila por (type, hash); first_frame_used
# = el mínimo). Es determinista: los dibujos siguen bloqueantes y la imagen no cambia; solo cambia cuándo se compila.
#
# Uso:
#   tools/pipelines_semilla.sh [--bin SCON4_CORE] [--salida F.db] desde DATOS…
#       DATOS = carpetas de datos de aurora (las de SCON4_VENTANA_DIR: DATOS/cache/pipeline_cache.db) o ficheros .db sueltos
#   tools/pipelines_semilla.sh [--bin SCON4_CORE] [--salida F.db] [--datos DIR] [--frames N] ejecutar ESCENARIO… | --todos
#       ejecuta cada escenario de la regresión de T5.80 (REF/lote_real.txt, tablas del mando en REF/esc/<n>/real.tsv; REF por defecto
#       build/t580/rev) UNO TRAS OTRO con la ventana OCULTA, aurora con Vulkan, sin limitador y la carpeta de datos DIR (nueva; por
#       defecto build/pipelines_semilla/AAAAMMDD-HHMMSS), cada uno con tools/aislar.sh -m 3G; y luego hace la semilla con DIR
#   --bin     el scon4-core con ventana (por defecto build/port-linux-gcc-ventana/scon4-core)
#   --salida  por defecto <carpeta de --bin>/initial_pipeline_cache.db (donde la busca aurora); si ya existe, se sustituye
#   --frames  SCON4_MAX_FRAMES de cada escenario (por defecto, los de lote_real.txt)
#
# NUNCA SE VERSIONA: la semilla sale de ejecutar el juego (son datos derivados de él; regla del proyecto). Por eso la salida tiene que
# estar fuera del repositorio o en una ruta que git ignore (build/…); si no, la herramienta no escribe nada. Tampoco es eterna: si
# cambia la versión de las configuraciones de aurora (GXPipelineConfigVersion, o lo que gxtrad guarda en ellas), aurora se salta las filas
# viejas y hay que regenerarla.
#
# Las bases de origen se abren INMUTABLES (file:…?immutable=1: sqlite3 no toca su carpeta; T7.20 A vio que abrir en modo normal una
# base en WAL cambia la fecha de la carpeta). Por eso lo que esté solo en un -wal sin volcar (aurora cortada a mitad) no entra: aviso.
#
# Código de terceros: el esquema SQL de la semilla (tablas aurora_schema y pipeline_cache, su clave e índice; esquema 1) repite el de
# aurora, lib/gfx/pipeline_cache.cpp (licencia MIT, © 2022 Luke Street; commit 8e356df6ea1882bbcd551d0b913ff4993cfab309, el fijado en
# port/src/gfx/CMakeLists.txt): aurora solo acepta la semilla con ese esquema. No hay más código copiado.
set -euo pipefail
R=$(cd "$(dirname "$0")/.." && pwd)
uso() { sed -n '/^# Uso:/,/^# NUNCA/p' "$0" | sed '$d' >&2; exit 2; }

bin=$R/build/port-linux-gcc-ventana/scon4-core
salida= datos= frames=
while [[ $# -gt 0 ]]; do
    case $1 in
        --bin) bin=$2; shift 2 ;;
        --salida) salida=$2; shift 2 ;;
        --datos) datos=$2; shift 2 ;;
        --frames) frames=$2; shift 2 ;;
        -h|--help) uso ;;
        *) break ;;
    esac
done
[[ $# -ge 1 ]] || uso
modo=$1; shift
command -v sqlite3 >/dev/null || { echo "pipelines_semilla: falta sqlite3" >&2; exit 2; }
abs() { realpath -m -- "$1"; }
bin=$(abs "$bin")
[[ -n $salida ]] || salida=$(dirname "$bin")/initial_pipeline_cache.db
salida=$(abs "$salida")

# ---- la salida no se puede versionar
if [[ $salida == "$R"/* ]] && ! git -C "$R" check-ignore -q -- "${salida#"$R"/}"; then
    echo "pipelines_semilla: $salida está en el repositorio y git no la ignora: la semilla NO se versiona (ponla en build/ o fuera)" >&2
    exit 2
fi
# rutas para ATTACH 'file:…': sin comillas ni caracteres especiales de URI
seguro() { [[ $1 != *[\'\?\#%]* ]] || { echo "pipelines_semilla: ruta con ' ? # o %: $1" >&2; exit 2; }; }
seguro "$salida"

# ---- ejecutar: N escenarios ocultos en una carpeta de datos nueva
if [[ $modo == ejecutar ]]; then
    [[ -x $bin ]] || { echo "pipelines_semilla: no está $bin (build linux-gcc-ventana)" >&2; exit 2; }
    REF=${REF:-$R/build/t580/rev}
    lista=$REF/lote_real.txt
    [[ -f $lista ]] || { echo "pipelines_semilla: falta la lista $lista (REF)" >&2; exit 2; }
    if [[ ${1:-} == --todos ]]; then
        mapfile -t esc < <(grep -v '^\s*\(#\|$\)' "$lista" | awk '{print $1}')
    else
        esc=("$@")
    fi
    [[ ${#esc[@]} -gt 0 ]] || uso
    [[ -n $datos ]] || datos=$R/build/pipelines_semilla/$(date +%Y%m%d-%H%M%S)
    datos=$(abs "$datos")
    [[ ! -e $datos ]] || { echo "pipelines_semilla: $datos ya existe (la carpeta de datos tiene que ser nueva)" >&2; exit 2; }
    mkdir -p "$datos/registros"
    for n in "${esc[@]}"; do
        fr=${frames:-$(awk -v n="$n" '$1 == n {print $3}' "$lista")}
        tab=$REF/esc/$n/real.tsv
        [[ -n $fr && -s $tab ]] || { echo "pipelines_semilla: $n no está en $lista o falta $tab" >&2; exit 2; }
        iso=G4NJDA; case "$n" in sg4_*|*_sg4) iso=SG4JDA ;; esac
        echo "pipelines_semilla: $n ($iso, $fr frames)…"
        # la receta de la variante «ven» de tools/verify/lockstep.sh, sin registros: oculta, Vulkan, sin limitador, sin hash del montón
        rc=0
        env -u SCON4_VISOR -u SCON4_VISOR_CAPTURAS -u SCON4_FRAMEDATA -u SCON4_VENTANA -u SCON4_GXFIFO_DFF -u SCON4_GXFIFO \
            -u SCON4_GXFIFO_LOG -u SCON4_GXFIFO_GXDEC -u SCON4_GXFIFO_LIMITE -u SCON4_PAD_FIFO -u SCON4_PAD_DUMP -u SCON4_PAD_LIVE \
            -u SCON4_PAD_RECORD -u SCON4_SEED -u SCON4_VENTANA_CAPTURAS -u SCON4_VENTANA_RITMO -u SCON4_VENTANA_TSV -u SCON4_PAD_LOG \
            -u SCON4_VENTANA_MONITOR -u SCON4_VENTANA_VSYNC -u SCON4_VENTANA_ASINCRONO \
            SCON4_PAD_REPLAY="$tab" SCON4_PAD_HEAP=0 SCON4_UNIMPL=tolerant SCON4_UNIMPL_MAX_CALLS=100000000 SCON4_MAX_FRAMES="$fr" \
            SCON4_VENTANA_OCULTA=1 SCON4_AURORA_BACKEND=vulkan SCON4_VENTANA_DIR="$datos" \
            "$R/tools/aislar.sh" -m 3G bash -c "cd '$R' && exec timeout -k 5 ${TOPE:-2400} '$bin' boot '$R/orig/$iso/$iso.iso' --ventana" \
            > "$datos/registros/$n.log" 2>&1 || rc=$?
        # 4 = SCON4_MAX_FRAMES alcanzado (port/src/os/vi.c): lo normal. El juego puede acabar con error (sg4_modo_3mc cae con 139 desde
        # T5.80): lo que aurora haya guardado vale igual
        [[ $rc == 0 || $rc == 4 ]] || echo "pipelines_semilla: $n acabó con $rc (registro en $datos/registros/$n.log); sigo"
    done
    set -- "$datos"
elif [[ $modo != desde ]]; then
    uso
fi
[[ $# -ge 1 ]] || uso

# ---- unir las bases (fila por (type, hash); first_frame_used = el mínimo) en un fichero nuevo, que luego sustituye a la salida
mkdir -p "$(dirname "$salida")"
tmp=$salida.nueva.$$
[[ ! -e $tmp ]] || { echo "pipelines_semilla: $tmp ya existe" >&2; exit 2; }
sqlite3 "$tmp" "CREATE TABLE aurora_schema(value INTEGER); INSERT INTO aurora_schema VALUES (1);
CREATE TABLE pipeline_cache (type INTEGER NOT NULL, hash INTEGER NOT NULL, config_version INTEGER NOT NULL, config_size INTEGER NOT NULL,
  config BLOB NOT NULL, first_frame_used INTEGER NOT NULL, PRIMARY KEY (type, hash));
CREATE INDEX pipeline_cache_load_order_idx ON pipeline_cache(type, config_version, first_frame_used);"
fuentes=0
for d in "$@"; do
    d=$(abs "$d")
    if [[ -f $d ]]; then db=$d; else db=$d/cache/pipeline_cache.db; fi
    [[ -f $db ]] || { echo "pipelines_semilla: aviso: no hay $db; lo salto" >&2; continue; }
    seguro "$db"
    [[ $(abs "$db") != "$salida" ]] || { echo "pipelines_semilla: aviso: $db es la propia salida; lo salto" >&2; continue; }
    [[ -s $db-wal ]] && echo "pipelines_semilla: aviso: $db-wal no está vacío (aurora cortada a mitad?): lo que solo esté ahí no entra" >&2
    if ! sqlite3 "$tmp" "ATTACH 'file:$db?immutable=1' AS f;
INSERT INTO pipeline_cache SELECT type, hash, config_version, config_size, config, first_frame_used FROM f.pipeline_cache
  WHERE (SELECT count(*) FROM f.aurora_schema WHERE value = 1) > 0
  ON CONFLICT(type, hash) DO UPDATE SET first_frame_used = MIN(pipeline_cache.first_frame_used, excluded.first_frame_used);
DETACH f;"; then
        echo "pipelines_semilla: aviso: no puedo leer $db (¿no es una base de aurora con el esquema 1?); lo salto" >&2
        continue
    fi
    fuentes=$((fuentes + 1))
done
filas=$(sqlite3 "$tmp" "SELECT count(*) FROM pipeline_cache;")
if [[ $fuentes == 0 || $filas == 0 ]]; then
    echo "pipelines_semilla: ninguna configuración que unir ($fuentes bases leídas): no escribo $salida (queda $tmp, vacía)" >&2
    exit 1
fi
mv -f -- "$tmp" "$salida"
echo "pipelines_semilla: $salida: $filas configuraciones de $fuentes bases (por tipo y versión: $(sqlite3 -separator ':' "$salida" \
    "SELECT type, config_version, count(*) FROM pipeline_cache GROUP BY type, config_version;" | tr '\n' ' '))"
[[ $(dirname "$salida") == "$(dirname "$bin")" ]] ||
    echo "pipelines_semilla: ojo: aurora solo la lee junto al ejecutable ($(dirname "$bin")/initial_pipeline_cache.db)"
