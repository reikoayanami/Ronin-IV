#!/usr/bin/env bash
# RKO (24/11/26 19:27) — T8.27 (C): monta la carpeta que se copia a la Steam Deck (/home/deck/scon4/), salvo el dist y las ISO, que se copian aparte.
# Uso: tools/deck/kit.sh [KIT]     (por defecto build/deck/kit; si ya existe, sobrescribe sus ficheros: nunca borra nada)
# Deja en KIT/deck/ (= /home/deck/scon4/ en la Deck):
#   scon4.sh                el lanzador (tools/deck/scon4.sh)
#   scon4.desktop, icono.png  para el menú del modo Escritorio y para Steam (icono generado por tools/deck/icono.py: código propio)
#   sesion/lockstep_deck.sh, sesion/lockstep.py   el lockstep sin el repo (tools/deck/lockstep_deck.sh, tools/verify/lockstep.py)
#   sesion/ref/t580, sesion/ref/sonido   la referencia de ESCENARIOS (T5.80 y build/ref_sonido; enlaces resueltos)
# Y en KIT/copiar.sh las órdenes de copia (rsync por SSH; las ejecuta quien lleva la Deck, nunca este guion).
# Variables: ESCENARIOS (por defecto 5 de SCON4 y 2 de GNT4, que solo corren si su ISO está en la Deck: decisión del usuario del 24/11/26,
#   los ports son para SCON4 primero), DIST (el dist de
#   tools/deck/construir.sh; build/t827/b/dist/scon4), DECK (deck@steamdeck.local), DESTINO (/home/deck/scon4), SSH_OPC (opciones de ssh).
# Los ficheros de la referencia son datos derivados del juego: van en build/, nunca al repo.
set -euo pipefail
R=$(cd "$(dirname "$0")/../.." && pwd)
KIT=$(realpath -m "${1:-$R/build/deck/kit}")
ESCENARIOS=${ESCENARIOS:-"sg4_vscom sg4_entreno fd_golpe_sg4 sg4_4p sg4_modo20 vscom fd_golpe"}
D=$KIT/deck
mkdir -p "$D/sesion/ref"
install -m 755 "$R/tools/deck/ronin-iv.sh" "$D/ronin-iv.sh"  # RKO (17/12/26 18:49) — Rōnin IV
install -m 755 "$R/tools/deck/lockstep_deck.sh" "$D/sesion/lockstep_deck.sh"
install -m 644 "$R/tools/verify/lockstep.py" "$D/sesion/lockstep.py"
install -m 644 "$R/assets/marca/icono-256.png" "$D/icono.png"
cat > "$D/ronin-iv.desktop" <<'FIN'
[Desktop Entry]
Type=Application
Name=Rōnin IV
Comment=El port nativo de SCON4 (no oficial)
Exec=/home/deck/ronin-iv/ronin-iv.sh
Icon=/home/deck/ronin-iv/icono.png
Terminal=false
Categories=Game;
FIN
for par in "t580:$R/build/t580/rev" "sonido:$R/build/ref_sonido"; do
    nom=${par%%:*} src=${par#*:} dst=$D/sesion/ref/${par%%:*}
    mkdir -p "$dst/esc"
    : > "$dst/lote_real.txt"; : > "$dst/lote.out"
    for e in $ESCENARIOS; do
        [[ -d $src/esc/$e ]] || { echo "kit.sh: $e no está en $src" >&2; exit 1; }
        mkdir -p "$dst/esc/$e"
        for f in real.tsv real.frames real.unimpl.tsv real.log; do cp -L "$src/esc/$e/$f" "$dst/esc/$e/$f"; done
        grep "^$e " "$src/lote_real.txt" >> "$dst/lote_real.txt"
        grep "^$e " "$src/lote.out" >> "$dst/lote.out" || true
    done
    echo "# RKO — referencia $nom: subconjunto de $src (tools/deck/kit.sh)" > "$dst/LEEME.txt"
done
DIST=${DIST:-$R/build/t10/deck/dist/ronin-iv}
DECK=${DECK:-deck@steamdeck.local}
DESTINO=${DESTINO:-/home/deck/ronin-iv}
SSH_OPC=${SSH_OPC:-"-o HostKeyAlias=steamdeck.local"}
cat > "$KIT/copiar.sh" <<FIN
#!/usr/bin/env bash
# RKO — órdenes de copia a la Deck (tools/deck/kit.sh). Las ejecuta quien lleva la Deck, desde el PC, con la Deck encendida y en red.
#   copiar.sh [g4]   (con «g4», también la ISO de GNT4: 1,4 GB más; sin ella, los 3 escenarios de GNT4 del lockstep no corren)
set -euo pipefail
SSH="ssh $SSH_OPC"
\$SSH $DECK 'mkdir -p $DESTINO/ronin-iv $DESTINO/iso $DESTINO/sesion'
rsync -a --info=stats1 -e "\$SSH" $DIST/ $DECK:$DESTINO/ronin-iv/
rsync -a --info=stats1 -e "\$SSH" $D/ $DECK:$DESTINO/
rsync -aL --info=progress2 -e "\$SSH" $R/orig/SG4JDA/SG4JDA.iso $DECK:$DESTINO/iso/
[[ \${1:-} == g4 ]] && rsync -aL --info=progress2 -e "\$SSH" $R/orig/G4NJDA/G4NJDA.iso $DECK:$DESTINO/iso/
\$SSH $DECK 'cd $DESTINO && ls -la . ronin-iv iso sesion && sha256sum iso/*.iso'
FIN
chmod +x "$KIT/copiar.sh"
echo "kit.sh: listo en $KIT (deck/: $(du -sh "$D" | cut -f1); copiar.sh; dist: $DIST $([[ -x $DIST/ronin-iv-core ]] && echo presente || echo '¡AÚN NO ESTÁ!'))"
