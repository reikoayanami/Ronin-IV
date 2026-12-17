#!/usr/bin/env python3
# RKO (21/10/26 19:24) — T5.71 s2 (framedata): qué entrada del mando da cada acción de un personaje, leído del script
# (chr/<corto>/0000.seq de la ISO) y del C del port, sin ejecutar nada. Tres fuentes:
#   1. Fija en el DOL (fn_800185D4, code_800180e8.c): B/A con la dirección pulsada (+0x3BE & 0xF: 1 adelante, 2 atrás,
#      4 arriba, 8 abajo) dan los movimientos 0-3 y 16-19 (acciones 160-163 y 176-179).
#   2. La tabla de entrada del script (+0x54C del luchador; el script la carga con «0908023F off / 04026600 0000054C»):
#      hasta 48 entradas de 0x14 B {flags, a, b, time, f, off} (ChrThrow, code_8005d4c8.c); la acción es a + 0xA0 y off
#      apunta a una cadena de pasos de 10 B {a, b, op, mask, val} (ThrowStep) que fn_8005FE04 recorre frame a frame: op 1-10
#      comparan una palabra de entrada con mask/val durante a frames (b fallos tolerados), 0x64-0x71 son condiciones
#      (chakra, modo, equipo…) y 0 es el fin. Los flags dicen cómo se dispara (0x80/0x100 agarre en el suelo/en el aire,
#      0x1000/0x2000 con el rival de frente/de espaldas, 0x10000 ataque en el aire, 0x800000 inmediato) y en qué estado
#      vale (+0x550 en fn_8001B09C: 1 de pie, 2 agachado, 4/8 en el aire, 0x10, 0x20).
#   3. Continuaciones: el código de una acción de chr_tbl que escribe +0x800 = n («06026600 00000800 3F000000 nnnn0000»)
#      prepara el agarre con el que sigue al conectar, y el juego pasa a la acción 400 + n (comprobado en los volcados:
#      Ino 289 → 403, Sasuke 289 → 407 y 226 → 406, Kakashi 179 → 405, Chōji 176 → 404, Jirōbō 227 → 406).
#   4. Acciones pedidas: el código de una acción que escribe +0x23C = acc («04026600 0000023C 3F000000 acc», acc ≥ 0xA0)
#      encadena otro movimiento (combos y golpes que siguen solos).
# Botones (máscaras por defecto del puerto, lbl_80208910): B 0x10, A 0x20, Y 0x200, L 0x800, R 0x1000, X 0x2000, Z 0x4000.
# Solo lee la ISO del usuario; la salida va a la terminal o a build/ (son datos del juego: nunca al repo).
# Uso: tabla_entrada.py [--iso orig/G4NJDA/G4NJDA.iso] [PJ …] [--json]   (sin PJ: los 41 personajes)
import argparse
import json
import os
import struct
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.dont_write_bytecode = True
sys.path.insert(0, HERE)
sys.path.insert(0, os.path.dirname(HERE))
from script_check import action_table  # noqa: E402
from seq_dump import extract  # noqa: E402

# nombres cortos de la tabla de 42 de lbl_80208800 (chr_file.c): son los nombres de los ficheros, chr/<corto>/
CORTOS = ["cmn", "sas", "hak", "kak", "loc", "iru", "zab", "sak", "nar", "ino", "sik", "nej", "hin", "gai", "kan", "kar",
          "kib", "dog", "gar", "oro", "obo", "miz", "ank", "jir", "cho", "ten", "tem", "sin", "ita", "tsu", "sar", "kim",
          "bou", "kid", "sko", "tay", "kis", "sa2", "na9", "kab", "hi2", "ta2"]
DIRS = [(8, "2"), (4, "8"), (1, "6"), (2, "4")]          # bits de +0x3BE (ya en espejo) → notación numérica
BOTONES = [(0x10, "B"), (0x20, "A"), (0x200, "Y"), (0x2000, "X"), (0x4000, "Z"), (0x800, "L"), (0x1000, "R")]
LLENO = 0x3C00


def fija():
    """los ataques en el suelo que no están en la tabla del script (fn_800185D4)"""
    out = {}
    for base, bot in ((160, "B"), (176, "A")):
        for k, d in enumerate(("5", "6", "4", "2")):
            out[base + k] = {"entrada": d + bot, "fuente": "fija (fn_800185D4)"}
    return out


def tabla_off(d):
    """desplazamiento de la tabla de entrada en el script (None si no la carga)"""
    for p in range(8, len(d) - 12, 4):
        w0, w1, w2, w3 = struct.unpack_from(">IIII", d, p - 8)
        if w0 == 0x0908023F and w2 >> 16 == 0x0402 and w3 == 0x54C:
            return w1
    return None


def bits(v, tabla):
    return "".join(n for b, n in tabla if v & b)


def chakra(b):
    """umbral de chakra en fracciones del indicador lleno de G4NJDA (0x3C00)"""
    if b == LLENO:
        return "lleno"
    fr = {LLENO // 4: "1/4", LLENO // 2: "1/2", 3 * LLENO // 4: "3/4", 0: "0"}.get(b)
    if fr:
        return f"≥ {fr}"
    return f"≥ {b / LLENO:.2f}".rstrip("0").rstrip(".").replace(".", ",") + " × lleno"


def paso(st):
    """→ (texto, es_entrada)"""
    a, b, op, mask, val = st
    if 1 <= op <= 10:
        quien = {1: "mantenido", 2: "pulsado", 3: "pulsado", 6: "pulsado", 8: "pulsado", 9: "pulsado"}.get(op, f"op{op}")
        d = bits(val & mask, DIRS)
        btn = bits(val & mask, BOTONES)
        txt = (d or "") + (btn or "")
        if not txt:
            txt = f"{mask:#x}/{val:#x}"
        if op == 1 and not btn:
            return f"{txt} {quien}", True
        return txt, True
    cond = {0x64: f"chakra {chakra(b)}", 0x65: "sin coste de chakra (+0x854 & 8)", 0x66: "chakra < " + chakra(b).replace("≥ ", "").replace("lleno", "lleno (0x3C00)"),
            0x67: "sin +0x854 & 4", 0x68: f"compañeros vivos ≥ {b}", 0x69: f"equipo: {a} con chakra {chakra(b)}",
            0x6A: {2: "por equipos", 1: "por equipos (+0x9E4)"}.get(b, f"0x6A b={b}"),
            0x6B: ({0: "modo (+0x854 & 2)", 1: "+0x854 & 4"}.get(a, f"0x6B a={a}") + (" activo" if b else " inactivo")),
            0x6C: "sin otra técnica en curso", 0x6D: f"vida {'≥' if a == 0 else '<'} {b} %",
            0x6E: ({0: "con acompañante", 1: "siendo acompañante"}.get(a, f"0x6E a={a}") if b else
                   {0: "sin acompañante", 1: "no siendo acompañante"}.get(a, f"0x6E a={a}")),
            0x6F: f"fn_8010C4E8({a}) == {b}", 0x70: "modo 0x12", 0x71: "durante un ataque (+0x128 & 0x80000000)"}
    return cond.get(op, f"op {op:#x}"), False


def estado(fl):
    if fl & 0x80:
        e = "agarre en el suelo"
        if fl & 0x1000 and not fl & 0x2000:
            e += ", rival de frente"
        elif fl & 0x2000 and not fl & 0x1000:
            e += ", rival de espaldas"
        return e
    if fl & 0x100:
        return "agarre en el aire"
    if fl & 0x10000:
        return "en el aire" if not fl & 0x20000 else "desde el suelo con 8 (salto y botón)"
    s = [n for b, n in ((1, "de pie"), (2, "agachado"), (4, "en el aire"), (8, "en el aire"), (0x10, "+0x12C & 0x800"),
                        (0x20, "en el aire tras un golpe")) if fl & b]
    s = list(dict.fromkeys(s))
    if fl & 0x800000:
        s.append("inmediato")
    return ", ".join(s)


def entradas(d):
    t = tabla_off(d)
    out = {}
    if t is None:
        return out
    for k in range(48):
        fl, a, b, tm, _pad, f, off = struct.unpack_from(">IhhhHfI", d, t + 0x14 * k)
        if fl == 0:
            break
        ins, conds = [], []
        for s in range(32):
            st = struct.unpack_from(">hhhHH", d, off + 10 * s)
            if st[2] == 0:
                break
            txt, es = paso(st)
            (ins if es else conds).append(txt)
        e = " → ".join(ins)
        # 2 mantenido + X pulsado = 2X (notación)
        if len(ins) == 2 and ins[0].endswith(" mantenido") and ins[1].isalpha():
            e = ins[0].split()[0] + ins[1]
        elif len(ins) == 1 and ins[0].isalpha():
            e = ("j." if fl & 0x10000 and not fl & 0x20000 or fl & 0x100 else "8" if fl & 0x20000 else "5") + ins[0]
        if any(st.startswith("durante un ataque") for st in conds):
            e = e.lstrip("5") + " en un ataque"
        acc = a + 0xA0
        r = {"entrada": e, "estado": estado(fl), "condiciones": conds, "fuente": "tabla de entrada", "flags": f"{fl:#x}"}
        out.setdefault(acc, r) if acc not in out else out[acc].setdefault("otras", []).append(r)
    return out


def continuaciones(d):
    """{400 + n: [acciones cuyo código escribe +0x800 = n]}"""
    tbl = action_table(d)
    offs = sorted((o, a) for a, o in tbl.items())
    out = {}
    for p in range(0, len(d) - 16, 4):
        w, a, b, c = struct.unpack_from(">IIII", d, p)
        if w == 0x06026600 and a == 0x800 and b == 0x3F000000:
            dueño = None
            for o, act in offs:
                if o <= p:
                    dueño = act
                else:
                    break
            out.setdefault(400 + (c >> 16), []).append(dueño)
    return out


def pedidas(d):
    """{acción pedida ≥ 0xA0: [acciones cuyo código la escribe en +0x23C («04026600 0000023C 3F000000 acc»)]}"""
    tbl = action_table(d)
    offs = sorted((o, a) for a, o in tbl.items())
    out = {}
    for p in range(0, len(d) - 16, 4):
        w, a, b, c = struct.unpack_from(">IIII", d, p)
        if w == 0x04026600 and a == 0x23C and b == 0x3F000000 and 0xA0 <= c < 0x1000:
            dueño = None
            for o, act in offs:
                if o <= p:
                    dueño = act
                else:
                    break
            if dueño is not None and dueño != c:
                out.setdefault(c, []).append(dueño)
    return out


def personaje(iso, pj):
    d = extract(iso, "fpack/seq0000.fpk", f"chr/{CORTOS[pj]}/0000.seq")
    res = {a: dict(v) for a, v in fija().items()}
    for a, v in entradas(d).items():
        res[a] = v
    for a, src in continuaciones(d).items():
        r = res.setdefault(a, {"entrada": "", "fuente": "continuación"})
        r.setdefault("continua_de", sorted(set(x for x in src if x is not None)))
    for a, src in pedidas(d).items():
        r = res.setdefault(a, {"entrada": "", "fuente": "pedida por el script"})
        r["pedida_por"] = sorted(set(src))
    return res


def main():
    ap = argparse.ArgumentParser(description="entrada → acción de cada personaje (script + DOL)")
    ap.add_argument("pj", nargs="*", type=int)
    ap.add_argument("--iso", default=os.path.join(os.path.dirname(os.path.dirname(HERE)), "orig/G4NJDA/G4NJDA.iso"))
    ap.add_argument("--json", action="store_true")
    a = ap.parse_args()
    pjs = a.pj or list(range(1, 42))
    todo = {}
    for pj in pjs:
        todo[pj] = personaje(a.iso, pj)
    if a.json:
        json.dump({str(k): {str(x): y for x, y in v.items()} for k, v in todo.items()}, sys.stdout, ensure_ascii=False, indent=1)
        return
    for pj, res in todo.items():
        print(f"== {pj} {CORTOS[pj]}")
        for acc in sorted(res):
            r = res[acc]
            extra = []
            if r.get("estado"):
                extra.append(r["estado"])
            if r.get("condiciones"):
                extra.append("; ".join(r["condiciones"]))
            if r.get("continua_de"):
                extra.append("sigue a " + "/".join(map(str, r["continua_de"])) + " al conectar")
            if r.get("pedida_por"):
                extra.append("la pide el código de " + "/".join(map(str, r["pedida_por"])))
            for o in r.get("otras", []):
                extra.append(f"también {o['entrada']} ({o['estado']}; {'; '.join(o['condiciones'])})")
            print(f"  {acc:4d}  {r['entrada']:8s} {r['fuente']:20s} {' | '.join(extra)}")


if __name__ == "__main__":
    main()
