#!/usr/bin/env bash
# RKO (05/11/26 21:54) — T7.15 (B): Dolphin sin ventana con el MISMO mando y la MISMA semilla que el port (ADR 006 punto 18;
# docs/f7/verificacion.md §2.2-§2.3; contrato tools/pad/ANCLAS.md). Monta el T-DOL anclado y lo ejecuta:
#   1. tools/hookpatch.py: ganchos de alineación (tools/tdol/alinear.hooks: XFB → frames_map.tsv y LOCK por frame),
#      seed_random@seed[=0xHEX] y HSD_PadRenewMasterStatus@pad_replay=TABLA.bin (la tabla anclada en binario de
#      `padgen.py GUION.pad --anclada-bin TABLA.bin`), en SALIDA/tdol/main.dol;
#   2. tools/tdol/mkiso.py: el T-DOL dentro de una copia reflink de la ISO (SALIDA/tdol/tdol.iso; base en
#      build/oracle/base/V.iso, copiada una vez: la de SG4JDA vive en otro disco y no admite reflink);
#   3. tools/oracle/dolphin_nogui.sh run (perfil aislado, sin ventana) → SALIDA/run/;
#   4. SALIDA/anclas.txt: las líneas SEED y ANCLA* en orden, con el MISMO texto que el port (stderr) para compararlas, y
#      SALIDA/anclas.tsv (ancla, frame, escena, modo, n.º de imagen de la 1.ª copia XFB de ese frame o posterior, semilla de
#      HSD_Rand y estado de get_random al empezar ese frame: líneas LOCK).
# Uso: tdol_anclado.sh [--seed 0xHEX] [--tabla auto|hueco|alta] [--hooks F]… [--sin-lock] VERSION TABLA.bin SALIDA [OPCIONES]
#   VERSION  G4NJDA | SG4JDA      SALIDA  carpeta NUEVA      OPCIONES  las de dolphin_nogui.sh run (--frames, --shots, --secs…)
#   --seed   semilla de seed_random (sin ella, solo se registra la de Dolphin: OSGetTick, distinta de la del port)
#   --tabla  dónde va la tabla (hookpatch.py): hueco 0x80001900-0x80003000 o alta 0x81700000 con parche [OnFrame]
#   --hooks  ganchos extra (fichero de hookpatch, repetible); --sin-lock quita la línea LOCK por frame (cuesta ciclos: las
#            referencias de imagen y sus anclas tienen que salir SIEMPRE con el mismo juego de ganchos)
# Ejemplo: tools/aislar.sh -m 4G tools/oracle/tdol_anclado.sh --seed 0x1234 SG4JDA t.bin build/t715/b/r1 --secs 120
# Códigos: los de dolphin_nogui.sh (0 bien, 1 uso/arranque, 2 accesos inválidos, 4 Dolphin muerto por una señal) y 3 si
# un ancla falló (ANCLA-FALLO).
set -uo pipefail
ROOT=$(cd "$(dirname "$0")/../.." && pwd)
die() { echo "tdol_anclado: $*" >&2; exit 1; }
seed="" tabla=auto lock=1 extra=()
while [[ $# -gt 0 ]]; do
    case $1 in
        --seed) seed=${2:?}; shift 2 ;;
        --tabla) tabla=${2:?}; shift 2 ;;
        --hooks) extra+=(--hooks "$(realpath "${2:?}")"); shift 2 ;;
        --sin-lock) lock=0; shift ;;
        -*) die "opción desconocida: $1" ;;
        *) break ;;
    esac
done
[[ $# -ge 3 ]] || die "uso: $0 [--seed 0xHEX] [--tabla …] VERSION TABLA.bin SALIDA [opciones de dolphin_nogui.sh run]"
v=$1 tab=$(realpath "$2") out=$3; shift 3
[[ $v == G4NJDA || $v == SG4JDA ]] || die "VERSION = G4NJDA | SG4JDA"
[[ -f $tab ]] || die "no existe $tab"
[[ -z $seed || $seed =~ ^0x[0-9A-Fa-f]{1,8}$ ]] || die "--seed 0xHEX"
[[ -e $out ]] && die "$out ya existe (este guion no borra nada)"
mkdir -p "$out/tdol" && out=$(realpath "$out")

hooks=(--hooks "$ROOT/tools/tdol/alinear.hooks")
if [[ $lock -eq 0 ]]; then
    grep -v '^HSD_PadRenewCopyStatus=LOCK' "$ROOT/tools/tdol/alinear.hooks" > "$out/tdol/alinear.hooks"
    hooks=(--hooks "$out/tdol/alinear.hooks")
fi
python3 -I "$ROOT/tools/hookpatch.py" --version "$v" --out "$out/tdol/main.dol" --patch-ini "$out/tdol/$v.ini" \
    --tabla "$tabla" "${hooks[@]}" "${extra[@]}" "seed_random@seed${seed:+=$seed}" \
    "HSD_PadRenewMasterStatus@pad_replay=$tab" | tee "$out/tdol/hookpatch.txt" || die "hookpatch falló"
base=$ROOT/build/oracle/base/$v.iso
if [[ ! -f $base ]]; then
    mkdir -p "$(dirname "$base")"
    echo "copia base de la ISO (una vez): $base"
    cp --reflink=auto "$(realpath "$ROOT/orig/$v/$v.iso")" "$base.parcial" && mv "$base.parcial" "$base" || die "no se pudo copiar la ISO"
fi
python3 -I "$ROOT/tools/tdol/mkiso.py" --version "$v" --fuente "$base" --dol "$out/tdol/main.dol" --out "$out/tdol/tdol.iso" \
    || die "mkiso falló"
ini=()
[[ -f $out/tdol/$v.ini ]] && ini=(--ini "$out/tdol/$v.ini")
"$ROOT/tools/oracle/dolphin_nogui.sh" run "${ini[@]}" "$@" "$out/tdol/tdol.iso" "$out/run"
rc=$?

# Anclas: mismo texto que el port (SEED/ANCLA/ANCLA-SALTADA/ANCLA-FALLO) y una tabla con imagen y semillas
# (las líneas del log de Dolphin acaban en \r\n)
tr -d '\r' < "$out/run/osreport.log" |
    grep -aoE '(SEED 0x[0-9A-Fa-f]+|ANCLA(-SALTADA|-FALLO)? [0-9]+( f=[0-9]+ escena=-?[0-9]+ modo=-?[0-9]+)?)$' > "$out/anclas.txt"
python3 -I - "$out/run/osreport.log" "$out/anclas.tsv" <<'PY'
import re, sys
xfb = []; lock = {}; anc = []
for ln in open(sys.argv[1], errors="replace"):
    if "]: XFB " in ln: xfb.append(int(ln.split("]: XFB ")[1].split()[0], 16))
    elif "]: LOCK " in ln:
        f = [int(x, 16) for x in ln.split("]: LOCK ")[1].split()]
        lock[f[0]] = f
    else:
        m = re.search(r"ANCLA (\d+) f=(\d+) escena=(-?\d+) modo=(-?\d+)", ln)
        if m: anc.append([int(x) for x in m.groups()])
with open(sys.argv[2], "w") as o:
    o.write("ancla\tframe\tescena\tmodo\timagen\thsd_rand\tget_random\n")
    for k, f, e, m in anc:
        img = next((i + 1 for i, x in enumerate(xfb) if x >= f), 0)
        L = lock.get(f)
        o.write(f"{k}\t{f}\t{e}\t{m}\t{img}\t" + (f"{L[5]:08x}\t{L[6]:08x}" if L else "-\t-") + "\n")
PY
echo "== anclas ($out/anclas.txt):"; cat "$out/anclas.txt"
grep -q 'ANCLA-FALLO' "$out/anclas.txt" && [[ $rc -eq 0 ]] && rc=3
exit $rc
