#!/usr/bin/env python3
# RKO (25/09/26 20:38) — Verifica las ISO del usuario en orig/<GAMEID>/: Game ID, main.dol (offset en 0x420,
# tamaño desde la cabecera DOL) y su sha1. Con --full también el sha1 de la ISO completa.
import argparse
import hashlib
import struct
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
ORIG = ROOT / "orig"

VERSIONS = {
    "G4NJDA": {
        "desc": "Naruto: Gekitou Ninja Taisen! 4 (Japón, retail Redump)",
        "dol_sha1": "0eb4cc3bd4c7363f8cb7baff79de7a964cbdeadb",
        "iso_sha1": "14ddb65699d885e3e7ebd0f728c3d44f0ec0332d",
    },
    "SG4JDA": {
        "desc": "Super Clash of Ninja 4 2.1.0 (parche oficial sobre G4NJDA)",
        "dol_sha1": "40bb952936c31191162d5a9d1c761d68f2f9ba05",
        "iso_sha1": "e4b92897a37ef96002e44854d55f0ac081ee65d7",
    },
}

DISC_DOL_OFFSET = 0x420   # u32 BE: offset de main.dol en el disco
DOL_HEADER_SIZE = 0x100   # 7 text + 11 data: offsets @0x00, direcciones @0x48, tamaños @0x90


def find_iso(game_id):
    d = ORIG / game_id
    isos = sorted(p for p in d.glob("*.iso")) if d.is_dir() else []
    return isos[0] if isos else None


def dol_size(header):
    offsets = struct.unpack_from(">18I", header, 0x00)
    sizes = struct.unpack_from(">18I", header, 0x90)
    return max(o + s for o, s in zip(offsets, sizes) if s)


def sha1_file(path, chunk=1 << 24):
    h = hashlib.sha1()
    with open(path, "rb") as f:
        while b := f.read(chunk):
            h.update(b)
    return h.hexdigest()


def check(game_id, info, full):
    iso = find_iso(game_id)
    if iso is None:
        return f"{game_id}: FALTA la ISO en orig/{game_id}/*.iso", False
    if not iso.exists():
        return f"{game_id}: enlace roto {iso} -> {iso.resolve()} (¿disco sin montar?)", False

    with open(iso, "rb") as f:
        disc_id = f.read(6).decode("ascii", "replace")
        f.seek(DISC_DOL_OFFSET)
        (dol_off,) = struct.unpack(">I", f.read(4))
        f.seek(dol_off)
        header = f.read(DOL_HEADER_SIZE)
        size = dol_size(header)
        f.seek(dol_off)
        dol = f.read(size)

    ok = True
    lines = [f"{game_id}: {info['desc']}", f"  ISO:      {iso.relative_to(ROOT)}"
             + (f" -> {iso.resolve()}" if iso.is_symlink() else "")]
    if disc_id != game_id:
        ok = False
        lines.append(f"  Game ID:  {disc_id}  ✗ (esperado {game_id})")
    else:
        lines.append(f"  Game ID:  {disc_id}  ✓")

    dol_sha1 = hashlib.sha1(dol).hexdigest()
    mark = "✓" if dol_sha1 == info["dol_sha1"] else "✗"
    ok &= mark == "✓"
    lines.append(f"  main.dol: offset 0x{dol_off:X}, 0x{size:X} B, sha1 {dol_sha1}  {mark}")

    if full:
        iso_sha1 = sha1_file(iso)
        mark = "✓" if iso_sha1 == info["iso_sha1"] else "✗"
        ok &= mark == "✓"
        lines.append(f"  ISO sha1: {iso_sha1}  {mark}")
    return "\n".join(lines), ok


def main():
    ap = argparse.ArgumentParser(description="Verifica las ISO de orig/ contra los hashes conocidos.")
    ap.add_argument("versions", nargs="*", default=list(VERSIONS), help="Game IDs a comprobar (por defecto, todos)")
    ap.add_argument("--full", action="store_true", help="calcular también el sha1 de la ISO completa (lento)")
    args = ap.parse_args()

    all_ok = True
    for gid in args.versions:
        if gid not in VERSIONS:
            print(f"{gid}: versión desconocida (conocidas: {', '.join(VERSIONS)})", file=sys.stderr)
            all_ok = False
            continue
        text, ok = check(gid, VERSIONS[gid], args.full)
        print(text)
        all_ok &= ok
    print("OK" if all_ok else "FALLO")
    return 0 if all_ok else 1


if __name__ == "__main__":
    sys.exit(main())
