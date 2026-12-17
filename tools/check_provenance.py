#!/usr/bin/env python3
# RKO (25/09/26 20:38) — Valida docs/PROVENANCE.md: rutas existentes, licencias permitidas
# y fila propia para cada subdirectorio de libs/ y extern/.
import argparse
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
PROVENANCE = ROOT / "docs" / "PROVENANCE.md"
ALLOWED = {
    "CC0-1.0", "MIT", "Apache-2.0", "BSD-2-Clause", "BSD-3-Clause", "Zlib",
    "GPL-2.0-or-later", "GPL-3.0-or-later", "LGPL-2.0-or-later",
}
VENDOR_DIRS = ("libs", "extern")


def parse_rows(text):
    rows = []
    for line in text.splitlines():
        if not line.startswith("|") or line.startswith("|---"):
            continue
        cells = [c.strip() for c in line.strip().strip("|").split("|")]
        if len(cells) < 4 or cells[0] == "Ruta":
            continue
        rows.append({"path": cells[0], "origin": cells[1], "commit": cells[2], "license": cells[3]})
    return rows


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("--quiet", action="store_true", help="solo imprimir errores")
    args = ap.parse_args()

    if not PROVENANCE.exists():
        print(f"check_provenance: falta {PROVENANCE.relative_to(ROOT)}", file=sys.stderr)
        return 1

    rows = parse_rows(PROVENANCE.read_text(encoding="utf-8"))
    errors = []
    listed = set()
    for r in rows:
        listed.add(r["path"].rstrip("/"))
        if not (ROOT / r["path"]).exists():
            errors.append(f"ruta inexistente: {r['path']}")
        if r["license"] not in ALLOWED:
            errors.append(f"licencia no permitida '{r['license']}' en {r['path']}")
        if not r["commit"] or r["commit"] == "-":
            errors.append(f"sin commit de origen: {r['path']}")

    for vendor in VENDOR_DIRS:
        base = ROOT / vendor
        if not base.is_dir():
            continue
        for sub in sorted(p for p in base.iterdir() if p.is_dir()):
            rel = f"{vendor}/{sub.name}"
            if rel not in listed:
                errors.append(f"directorio de terceros sin fila en PROVENANCE: {rel}")

    for e in errors:
        print(f"check_provenance: {e}", file=sys.stderr)
    if not errors and not args.quiet:
        print(f"check_provenance: OK ({len(rows)} entradas)")
    return 1 if errors else 0


if __name__ == "__main__":
    sys.exit(main())
