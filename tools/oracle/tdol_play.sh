#!/usr/bin/env bash
# RKO (26/09/26 23:25) — envoltorio (T4.7): ver tools/oracle/dolphin_run.sh. Genera antes el T-DOL de grabación.
# Uso: tdol_play.sh [VERSION=G4NJDA]
v=${1:-G4NJDA}
cd "$(dirname "$0")/../.." && python3 tools/hookpatch.py --version "$v" --hooks tools/tdol/pad_record_raw.hooks >/dev/null || exit 1
exec tools/oracle/dolphin_run.sh play "$v"
