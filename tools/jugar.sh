#!/usr/bin/env bash
# RKO (25/10/26 09:00) — T7.12: jugar con el visor 2D en directo (--visor) y tu mando (--mando, ~/.config/scon4/mandos.ini). Sin imagen del
# juego todavía (llega en T7.14): un guion pasa los menús a ciegas y desde el combate manda el mando.
#   tools/jugar.sh [entreno|vs] [PJ] [g4|sg4] [NOMBRE]
#     entreno (por defecto): hasta el entrenamiento 1 contra 1 (P1 = PJ, por defecto 9; el rival es el muñeco). g4 = Naruto GNT4
#             (G4NJDA, por defecto), sg4 = SCON4 (SG4JDA). Números de personaje: docs/f7/mando-uso.md §5.1.
#     vs:     hasta un VS COM de G4NJDA (el guion de T7.4, build/t74/hasta_combate.tsv).
#     NOMBRE: el de los ficheros (por defecto, la fecha y la hora): build/partidas/NOMBRE.{tsv,frames,fd.tsv,out}.
#   Graba lo jugado (NOMBRE.tsv: se reproduce bit a bit con SCON4_PAD_REPLAY), los hashes por frame, la frame data, las funciones
#   sin portar alcanzadas y la salida. Lo que guardan los atajos (LB/F6 «grabar», F7 «volcado») va también a build/partidas/.
#   Tope: 20 min (FRAMES=… lo cambia). Salir: Ctrl+C en la terminal (Esc solo cierra el visor).
R="$(cd "$(dirname "$0")/.." && pwd)" || exit 1
modo=${1:-entreno} pj=${2:-9} juego=${3:-g4} nombre=${4:-$(date +%Y%m%d-%H%M%S)}
iso=G4NJDA anillo=g4
[[ $juego == sg4 ]] && iso=SG4JDA anillo=sg4
P=$R/build/partidas
mkdir -p "$P"
case "$modo" in
    entreno)
        python3 "$R/tools/framedata/fd_pj.py" "$R/tools/pad/entreno_$juego.pad" "$pj" --anillo $anillo > "$P/$nombre.pad" || exit 1
        python3 "$R/tools/pad/padgen.py" "$P/$nombre.pad" > "$P/$nombre.guion.tsv" || exit 1
        tabla=$P/$nombre.guion.tsv ;;
    vs) tabla=$R/build/t74/hasta_combate.tsv iso=G4NJDA ;;
    *) echo "uso: tools/jugar.sh [entreno|vs] [PJ] [g4|sg4] [NOMBRE]" >&2; exit 2 ;;
esac
echo "jugar.sh: $modo, $iso, P1 = $pj; el guion manda hasta el frame $(wc -l < "$tabla") y después tu mando (pulsa START para unirte)."
echo "jugar.sh: ficheros en $P/$nombre.*"
cd "$P" || exit 1   # los atajos «grabar» y «volcado» escriben en la carpeta actual
SCON4_UNIMPL=tolerant SCON4_UNIMPL_MAX_CALLS=100000000 \
SCON4_PAD_REPLAY="$tabla" SCON4_PAD_LOG="$P/$nombre.frames" SCON4_PAD_HEAP=60 \
SCON4_FRAMEDATA="$P/$nombre.fd.tsv" SCON4_UNIMPL_REPORT="$P/$nombre.unimpl.tsv" SCON4_MAX_FRAMES=${FRAMES:-72000} \
"$R/build/port-linux-gcc/scon4-core" boot "$R/orig/$iso/$iso.iso" --mando --visor --grabar "$P/$nombre.tsv" 2>&1 | tee "$P/$nombre.out"
