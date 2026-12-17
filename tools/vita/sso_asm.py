#!/usr/bin/env python3
# RKO (25/11/26 20:15) — T9.1 (B): la prueba de SSO (tests/guest/sso_test.c) para un compilador CRUZADO de ARM (el gcc de VitaSDK), que en el PC no se
# puede ejecutar: mira el asm del objeto que da el compilador (objdump) y comprueba que scalar_storage_order sale bien en los dos patrones de la prueba:
#   patron_800BC8A8 (fn_800BC8A8): cada carga de palabra big-endian (U32AT/F32AT en +0x128, +0x138, +0x1C4) pasa por «rev» ANTES de que se use el
#     registro (el fallo del gcc 14.2 y del 10.3 de sniper, T8.27: una carga de +0x138 sin bswap con las constantes «cruzadas»);
#   guarda_matriz (PSMTXConcat): cada «str» a la matriz guarda un registro cuya última definición es un «rev» (la matriz big-endian; el gcc 10 la
#     guardaba con los bytes al revés). Un str/vstr/vst1 de otra forma = no reconocido.
# Es conservador: un compilador correcto que lo resolviera sin «rev» (constantes ya giradas) saldría «no reconocido» y habría que mirarlo a mano;
# la prueba que EJECUTA es la autoprueba «sso» del banco (port/src/vita/banco_sso.c) en la Vita o en Vita3K. Lo usa tools/check.sh [10].
# Uso: sso_asm.py OBJDUMP OBJETO.o   → 0 bien, 1 MAL (el compilador no sirve), 2 no reconocido (el asm no tiene la forma esperada). Solo ARM (A32/T32).
import re
import subprocess
import sys

ALIAS = {"ip": "r12", "fp": "r11", "sl": "r10", "sb": "r9", "sp": "r13", "lr": "r14", "pc": "r15"}
REG = re.compile(r"\b(r1[0-5]|r[0-9]|ip|fp|sl|sb|sp|lr|pc)\b")
OFS_BE = {0x128, 0x138, 0x1C4}  # U32AT(chr,0x128), U32AT(foe,0x138), F32AT(chr,0x1C4)
# mnemónicos cuyo primer operando NO es un destino
NO_DEFINE = re.compile(r"^(str|stm|push|cmp|cmn|tst|teq|b|bx|blx?|cbn?z|it[te]*|vstr|vstm|vst\d|vpush|nop|pld|dmb|dsb|isb|svc|bkpt|vcmp|vcmpe|vmsr)")


def reg(x):
    return ALIAS.get(x, x)


def funciones(texto):
    """{nombre: [(mnemónico, operandos)]} del objdump -d --no-show-raw-insn"""
    fns, cur = {}, None
    for ln in texto.splitlines():
        m = re.match(r"^[0-9a-f]+ <([^>]+)>:$", ln)
        if m:
            cur = fns.setdefault(m.group(1), [])
            continue
        if cur is None or not re.match(r"^\s+[0-9a-f]+:\t", ln):
            continue
        partes = ln.split("\t")
        if len(partes) < 2:
            continue
        mn = partes[1].strip()
        ops = partes[2] if len(partes) > 2 else ""
        ops = re.split(r"\s[@;]", ops)[0].strip()
        cur.append((mn, ops))
    return fns


def base_mn(mn):
    return mn.split(".")[0]


def regs(ops):
    return [reg(r) for r in REG.findall(ops)]


def define(mn, ops):
    """el registro que define la instrucción (o None)"""
    b = base_mn(mn)
    if NO_DEFINE.match(b) or b.startswith("ldm") or b.startswith("pop"):
        return None
    r = REG.match(ops.strip())
    return reg(r.group(1)) if r else None


def es_rev(mn):
    return base_mn(mn) in ("rev", "reveq", "revne")


def mira_cargas(ins):
    """patron_800BC8A8: (errores, cargas vistas por desplazamiento)"""
    errores, vistos = [], set()
    for i, (mn, ops) in enumerate(ins):
        m = re.match(r"^(\w+),\s*\[(\w+),\s*#(-?\d+)\]$", ops)
        if not (base_mn(mn) == "ldr" and m and int(m.group(3)) in OFS_BE):
            continue
        rd, ofs = reg(m.group(1)), int(m.group(3))
        vistos.add(ofs)
        uso = next(((j, mn2, ops2) for j, (mn2, ops2) in enumerate(ins[i + 1:], i + 1) if rd in regs(ops2)), None)
        if uso is None:
            errores.append(f"carga de +0x{ofs:X} en {rd} sin uso")
        elif not (es_rev(uso[1]) and regs(uso[2])[1:2] == [rd]):
            errores.append(f"carga big-endian de +0x{ofs:X} en {rd} usada sin rev: «{uso[1]} {uso[2]}»")
    return errores, vistos


def mira_guardados(ins, locales):
    """guarda_matriz: (errores, no reconocidos, str vistos); locales = sp y sus copias (la f32 r[12] local, que no es big-endian)"""
    errores, raros, n = [], [], 0
    for i, (mn, ops) in enumerate(ins):
        b = base_mn(mn)
        if b.startswith("vpush"):
            continue
        if b.startswith("vst"):  # vstr s, [rB…] · vstmia rB!, {…} · vst1.32 {…}, [rB]: la base es el primer registro r* tras «[» o al principio
            m = re.search(r"\[(\w+)", ops) or re.match(r"^(\w+)", ops)
            if not m or reg(m.group(1)) not in locales:
                raros.append(f"«{mn} {ops}»")
            continue
        if b != "str":
            continue
        m = re.match(r"^(\w+),\s*\[(\w+)", ops)
        if not m or reg(m.group(2)) in locales:
            continue
        rs = reg(m.group(1))
        n += 1
        defi = next(((mn2, ops2) for mn2, ops2 in reversed(ins[:i]) if define(mn2, ops2) == rs), None)
        if defi is None or not es_rev(defi[0]):
            errores.append(f"str de {rs} a la matriz big-endian sin rev (última definición: «{defi[0] + ' ' + defi[1] if defi else 'ninguna'}»)")
    return errores, raros, n


def copias_de_sp(ins):
    """registros que son sp (mov rX, sp): la copia local f32 r[12] de guarda_matriz"""
    return {"r13"} | {reg(m.group(1)) for mn, ops in ins for m in [re.match(r"^(\w+),\s*(sp|r13)$", ops)] if m and base_mn(mn) == "mov"}


def main():
    if len(sys.argv) != 3:
        print(__doc__ or "uso: sso_asm.py OBJDUMP OBJETO.o", file=sys.stderr)
        return 2
    txt = subprocess.run([sys.argv[1], "-d", "--no-show-raw-insn", sys.argv[2]], capture_output=True, text=True, check=True).stdout
    fns = funciones(txt)
    if "patron_800BC8A8" not in fns or "guarda_matriz" not in fns:
        print("sso_asm: no están patron_800BC8A8 y guarda_matriz en el objeto")
        return 2
    e1, vistos = mira_cargas(fns["patron_800BC8A8"])
    ins_g = fns["guarda_matriz"]
    locales = copias_de_sp(ins_g)
    e2, raros, n = mira_guardados(ins_g, locales)
    malos = e1 + e2
    if malos:
        print("sso_asm: MAL: " + "; ".join(malos))
        return 1
    falta = OFS_BE - vistos
    if falta or n == 0 or raros:
        print("sso_asm: no reconocido: " + "; ".join(([f"sin cargas de +0x{o:X}" for o in sorted(falta)]) + (["ningún str a la matriz"] if n == 0 else []) + raros))
        return 2
    print(f"sso_asm: bien ({len(fns['patron_800BC8A8'])} y {len(ins_g)} instrucciones; cargas +0x128/+0x138/+0x1C4 con rev; {n} str con rev)")
    return 0


if __name__ == "__main__":
    sys.exit(main())
