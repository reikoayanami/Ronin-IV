#!/usr/bin/env bash
# RKO (25/09/26 20:50) — Crea o actualiza los espejos locales de tools/mirrors.txt y registra el HEAD de cada uno.
# Uso: tools/mirrors.sh [destino]   (por defecto ~/Projects/scon4-mirrors)
set -uo pipefail

here=$(cd "$(dirname "$0")" && pwd)
dest=${1:-$HOME/Projects/scon4-mirrors}
list="$here/mirrors.txt"
heads="$dest/HEADS.tsv"
mkdir -p "$dest"
printf 'repo\tdefault_branch\thead\tfecha\n' > "$heads.tmp"

fail=0
while read -r repo _; do
    [[ -z $repo || $repo == \#* ]] && continue
    name=${repo#*/}
    dir="$dest/$name.git"
    if [[ -d $dir ]]; then
        echo "== actualizar $repo"
        git -C "$dir" remote update --prune >/dev/null 2>&1 || { echo "!! fallo al actualizar $repo"; fail=1; continue; }
    else
        echo "== clonar $repo"
        git clone --quiet --mirror "https://github.com/$repo.git" "$dir" || { echo "!! fallo al clonar $repo"; fail=1; continue; }
    fi
    branch=$(git -C "$dir" symbolic-ref --short HEAD 2>/dev/null || echo "?")
    head=$(git -C "$dir" rev-parse HEAD 2>/dev/null || echo "?")
    date=$(git -C "$dir" log -1 --format=%cs HEAD 2>/dev/null || echo "?")
    printf '%s\t%s\t%s\t%s\n' "$repo" "$branch" "$head" "$date" >> "$heads.tmp"
done < "$list"

mv "$heads.tmp" "$heads"
echo "== HEADs en $heads"
column -t -s $'\t' "$heads"
exit $fail
