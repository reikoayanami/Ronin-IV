#!/usr/bin/env bash
# RKO (26/09/26 09:15) — T2.6: prueba de desplazamiento. Construye G4NJDA --non-matching con 0x100 B de nops
# antes de game/m_game.c (build-shift/), monta un árbol de disco con ese main.dol y lo arranca en Dolphin con un
# perfil propio (build-shift/dolphin-user; nunca toca ~/.config/dolphin-emu).
# Uso: tools/shift_test.sh [--no-run]
set -euo pipefail
cd "$(dirname "$0")/.."
extract=${DOLRECOMP:-$HOME/Projects/scon4-recomp/lib/DolRecomp/build/dolrecomp}

python3 configure.py --non-matching --shift-test --build-dir build-shift >/dev/null
ninja build-shift/G4NJDA/config.json >/dev/null           # asegura config.json → callback de orden aplicado
python3 configure.py --non-matching --shift-test --build-dir build-shift >/dev/null
rm -f build-shift/G4NJDA/main.elf                          # el .rsp no cambia: forzar reenlace
ninja build-shift/G4NJDA/main.dol
python3 configure.py >/dev/null                            # dejar build.ninja en el build normal

python3 - <<'EOF'
import struct
s = lambda p: struct.unpack_from(">18I", open(p, "rb").read(), 0x90)[1]
a, b = s("orig/G4NJDA/sys/main.dol"), s("build-shift/G4NJDA/main.dol")
print(f".text: original 0x{a:X} → desplazado 0x{b:X} (+0x{b - a:X})")
assert b - a == 0x100, "el relleno no entró en el enlace"
EOF

disc=build-shift/disc
if [[ ! -d $disc/files ]]; then "$extract" extract orig/G4NJDA/G4NJDA.iso "$disc"; fi
rm -f "$disc/sys/main.dol" && cp build-shift/G4NJDA/main.dol "$disc/sys/main.dol"

[[ ${1:-} == --no-run ]] && exit 0
user=build-shift/dolphin-user
if [[ ! -d $user/Config ]]; then
    mkdir -p "$user/Config" && cp ~/.config/dolphin-emu/*.ini "$user/Config/"
    sed -i 's/^Fullscreen = True/Fullscreen = False/' "$user/Config/Dolphin.ini"
fi
exec dolphin-emu -u "$PWD/$user" -b -e "$disc/sys/main.dol"
