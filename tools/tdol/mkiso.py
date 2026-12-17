#!/usr/bin/env python3
# RKO (26/09/26 20:50) — T4.6 s3: mete un T-DOL (tools/hookpatch.py) en una copia de la ISO del usuario.
# Motivo: arrancando el DOL suelto (-e main.dol + DefaultISO) Dolphin no ejecuta el apploader, el FST no se carga
# (FstStart = 0) y el juego no encuentra ningún fichero: en headless Dolphin ignora el fallo y sigue. Con la ISO, el
# apploader hace su trabajo normal (FST, bi2, región).
# El T-DOL no cabe en su sitio (el FST va justo detrás), así que se escribe en el relleno entre el FST y el primer
# fichero (en G4NJDA ~197 MB libres) y se cambia el puntero del DOL en 0x420. La copia es reflink (btrfs: instantánea,
# casi sin espacio); fuera de btrfs, copia normal. Solo cambian el encabezado y ese hueco.
# Uso: mkiso.py --version G4NJDA [--dol build/tdol/G4NJDA/main.dol] [--out build/tdol/G4NJDA/tdol.iso]
# RKO (05/11/26 21:54) — T7.15 (B): --fuente ISO copia de esa ISO en vez de orig/V/V.iso (la de SG4JDA es un enlace a otro disco,
# ext4: sin reflink, cada copia eran 1,4 GB; tools/oracle/tdol_anclado.sh guarda una copia base en build/ y hace reflink
# de ella). La fuente tiene que ser la ISO limpia (solo se leen su FST, su DOL y su tamaño).
import argparse
import os
import struct
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]


def free_gap(f):
    f.seek(0x420)
    dol, fst, fsz = struct.unpack(">III", f.read(12))
    f.seek(fst)
    F = f.read(fsz)
    n = struct.unpack_from(">I", F, 8)[0]
    starts = [struct.unpack_from(">III", F, i * 12)[1] for i in range(1, n) if not (F[i * 12] & 1)]
    return (fst + fsz + 0x7FFF) & ~0x7FFF, min(starts), dol


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--version", default="G4NJDA")
    ap.add_argument("--dol", type=Path)
    ap.add_argument("--out", type=Path)
    ap.add_argument("--fuente", type=Path)
    a = ap.parse_args()
    src = (a.fuente or ROOT / "orig" / a.version / f"{a.version}.iso").resolve()
    a.dol = a.dol or ROOT / "build/tdol" / a.version / "main.dol"
    a.out = a.out or ROOT / "build/tdol" / a.version / "tdol.iso"
    size = os.path.getsize(src)
    if not a.out.exists() or os.path.getsize(a.out) != size:
        a.out.parent.mkdir(parents=True, exist_ok=True)
        r = subprocess.run(["cp", "--reflink=auto", str(src), str(a.out)])
        if r.returncode: sys.exit("mkiso: no se pudo copiar la ISO")
    dol = a.dol.read_bytes()
    with open(src, "rb") as f:
        gap_lo, gap_hi, orig_dol = free_gap(f)
        f.seek(orig_dol)
        orig_head = f.read(0x100)
    if len(dol) > gap_hi - gap_lo:
        sys.exit(f"mkiso: el T-DOL ({len(dol):#x} B) no cabe en el hueco {gap_lo:#x}-{gap_hi:#x}")
    with open(a.out, "r+b") as f:
        # restaurar el DOL original en su sitio (por si una versión anterior de la copia lo tocó) y escribir el T-DOL
        f.seek(orig_dol)
        f.write(orig_head)
        f.seek(gap_lo)
        f.write(dol)
        f.seek(0x420)
        f.write(struct.pack(">I", gap_lo))
    print(f"mkiso {a.version}: T-DOL {len(dol):#x} B en {gap_lo:#x} (hueco hasta {gap_hi:#x}), 0x420 → {gap_lo:#x} → {a.out}")


if __name__ == "__main__":
    main()
