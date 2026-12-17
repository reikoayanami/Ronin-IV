#!/usr/bin/env bash
# RKO (25/09/26 19:25) — Parchea SCON4 sobre GNT4 JP (Redump) sin Six-Patches-Of-Pain.
# Uso: tools/scon4_patch.sh <GNT4_redump.iso> <vanilla.xdelta> <salida.iso>
# El xdelta oficial se genera contra un "bad dump" (padding a ceros, CRC 55ee8b1a);
# aquí se replica patchGoodDump() del parcheador oficial y luego se aplica xdelta3.
set -euo pipefail
src=$1 patch=$2 out=$3
tmp="$(dirname "$out")/.gnt4-baddump.tmp.iso"
trap 'rm -f "$tmp"' EXIT
python3 - "$src" "$tmp" <<'PY'
import sys, zlib
b = bytearray(open(sys.argv[1], 'rb').read())
crc = zlib.crc32(b)
if crc == 0x55ee8b1a:
    pass                                   # ya es el bad dump
elif crc == 0x60aefa3e:                    # good dump Redump (G4NJDA retail)
    b[0x500:0x504] = bytes([0x00, 0x52, 0x02, 0x02])
    b[0x248104:0xC4F8000] = bytes(0xC4F8000 - 0x248104)
    b[0x4553001C:0x4553001C + 11108] = bytes(11108)
    assert zlib.crc32(b) == 0x55ee8b1a, "conversión a bad dump fallida"
else:
    sys.exit("ISO no reconocida (CRC %08x): se necesita GNT4 JP retail de Redump" % crc)
open(sys.argv[2], 'wb').write(b)
PY
xdelta3 -d -s "$tmp" "$patch" "$out"
echo "OK: $out (ID $(head -c6 "$out"))"
