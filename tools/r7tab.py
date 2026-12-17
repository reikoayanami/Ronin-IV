#!/usr/bin/env python3
# RKO (21/10/26 19:37) — T5.71 s2 (scon4): ¿qué manejadores de la VM SEQ pueden escribir r7? Análisis estático del DOL
# (SG4JDA por defecto: el C2 «Random Select» de 3C/16 salta a la cueva y vuelve). Para cada grupo de lbl_802103A0 sigue el
# flujo desde la entrada; si el grupo despacha por una tabla de salto con el subopcode ((w >> 16) & 0xFF), cada caso por
# separado. Cuenta como escritura de r7 cualquier instrucción con r7 de destino (rD o rA según la forma, lmw r≤7, las de
# actualización), las llamadas a funciones que la puedan escribir (transitivo) y las llamadas indirectas que no se sepan
# resolver (conservador). Las ramas que dependen de datos se siguen todas: «transparente» = ningún camino escribe r7.
# Uso: r7tab.py [DOL] [--c]   (--c: tabla para seqtrace.c)
import struct
import sys

args = [a for a in sys.argv[1:] if not a.startswith("--")]
import os
DOL = args[0] if args else os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "orig/SG4JDA/sys/main.dol")
D = open(DOL, "rb").read()
OFFS = struct.unpack(">18I", D[0:72])
ADDRS = struct.unpack(">18I", D[72:144])
SIZES = struct.unpack(">18I", D[144:216])


def rd(a):
    for o, b, s in zip(OFFS, ADDRS, SIZES):
        if b <= a < b + s and a + 4 <= b + s:
            return struct.unpack(">I", D[o + a - b:o + a - b + 4])[0]
    return None


def sext16(x):
    return x - 0x10000 if x & 0x8000 else x


def fields(i):
    return i >> 26, (i >> 21) & 31, (i >> 16) & 31, (i >> 11) & 31, (i >> 1) & 0x3FF


# opcodes primarios que escriben rD (bits 6-10) / rA (bits 11-15)
RD_OPS = {7, 8, 12, 13, 14, 15, 32, 33, 34, 35, 40, 41, 42, 43}
RA_OPS = {20, 21, 23, 24, 25, 26, 27, 28, 29}
UPD_OPS = {33, 35, 37, 39, 41, 43, 45, 49, 51, 53, 55}       # forma «u»: escriben rA
# opcode 31: los que escriben rA (lógicos, desplazamientos, ext*, cntlzw), los indexados con actualización (rA) y los que
# no escriben ningún GPR (comparaciones, stores, caché, mt*, carga de FPR); el resto escribe rD
X31_RA = {28, 60, 124, 284, 316, 412, 444, 476, 24, 536, 792, 824, 26, 922, 954}
X31_UPD = {55, 119, 183, 247, 311, 375, 439, 567, 631, 695, 759}
X31_NONE = {0, 32, 4, 86, 470, 54, 278, 246, 982, 598, 854, 144, 146, 210, 242, 467, 306, 566, 1014, 512, 151, 215, 407,
            662, 918, 663, 727, 983, 150, 535, 599, 661, 725}


def writes_r7(i):
    op, d, a, b, xo = fields(i)
    if op in RD_OPS and d == 7:
        return True
    if op in RA_OPS and a == 7:
        return True
    if op in UPD_OPS and a == 7:
        return True
    if op == 46 and d <= 7:          # lmw
        return True
    if op in (57, 61) and a == 7:    # psq_lu / psq_stu
        return True
    if op == 4:                      # psq_lux (38) / psq_stux (39) escriben rA
        return ((i >> 1) & 0x3F) in (38, 39) and a == 7
    if op == 31 and xo in (533, 597) and d <= 7 <= d + 7:   # lswx / lswi (varios registros desde rD; conservador)
        return True
    if op == 31:
        if xo in X31_UPD:
            return a == 7
        if xo in X31_NONE:
            return False
        if xo in X31_RA:
            return a == 7
        return d == 7
    return False


FUNCS = {}  # dirección → nombre (symbols.txt) para saber qué es inicio de función
for line in open(str(__import__('pathlib').Path(__file__).resolve().parents[1] / 'config/G4NJDA/symbols.txt'), encoding="utf-8"):
    if "type:function" in line and " = .text:0x" in line:
        n, rest = line.split(" = .text:0x")
        FUNCS[int(rest[:8], 16)] = n.strip()

memo = {}
why = {}


def jumptable(pc, look=8):
    """bctr de una tabla: lis rT,hi / addi rT,rT,lo / lwzx r0,rT,r0 / mtctr r0 + cmplwi rX,N antes → (tabla, N+1)"""
    hi = lo = n = None
    for k in range(1, 12):
        i = rd(pc - 4 * k)
        if i is None:
            break
        op, d, a, b, xo = fields(i)
        if op == 15 and a == 0 and hi is None:
            hi = (i & 0xFFFF) << 16
        elif op == 14 and lo is None:
            lo = sext16(i & 0xFFFF)
        elif op == 10 and n is None:      # cmplwi
            n = (i & 0xFFFF) + 1
    if hi is None or lo is None or n is None:
        return None, None
    return (hi + lo) & 0xFFFFFFFF, n


def idx_is_subop(pc):
    """el índice de la tabla sale de extrwi rX, rY, 8, 8 ((w >> 16) & 0xFF) poco antes del bctr"""
    for k in range(1, 16):
        i = rd(pc - 4 * k)
        if i is None:
            return False
        op = i >> 26
        if op == 21 and ((i >> 11) & 31) == 16 and ((i >> 6) & 31) == 24 and ((i >> 1) & 31) == 31:
            return True
    return False


def ctr_target(pc):
    """mtctr rX con rX = lis/ori|addi constante justo antes → destino de un bctrl"""
    for k in range(1, 8):
        i = rd(pc - 4 * k)
        op, d, a, b, xo = fields(i)
        if op == 31 and xo == 467:   # mtspr
            reg = d
            val = {}
            for kk in range(k + 1, k + 8):
                j = rd(pc - 4 * kk)
                op2, d2, a2, b2, xo2 = fields(j)
                if op2 == 24 and a2 == reg and d2 == reg:        # ori rX, rX, lo
                    val["lo"] = j & 0xFFFF
                elif op2 == 14 and d2 == reg and a2 == reg:      # addi rX, rX, lo
                    val["lo"] = sext16(j & 0xFFFF)
                elif op2 == 15 and d2 == reg and a2 == 0:        # lis rX, hi
                    val["hi"] = (j & 0xFFFF) << 16
                    break
            if "hi" in val:
                return (val["hi"] + val.get("lo", 0)) & 0xFFFFFFFF
            return None
    return None


def func_writes(addr, stack=()):
    if addr in memo:
        return memo[addr]
    if addr in stack:
        return False          # recursión: lo decide el resto de caminos
    w = flow_writes(addr, stack + (addr,), func_start=addr)
    memo[addr] = w
    return w


def flow_writes(start, stack, func_start, jt_split=False):
    """¿algún camino desde start (hasta los blr) escribe r7? con jt_split devuelve en cambio (prefijo, {s: escribe})"""
    seen = set()
    work = [start]
    pre = False
    while work:
        pc = work.pop()
        while pc not in seen:
            seen.add(pc)
            i = rd(pc)
            if i is None:
                why.setdefault(func_start, f"fuera del DOL en {pc:08X}")
                return True
            op, d, a, b, xo = fields(i)
            if writes_r7(i):
                why.setdefault(func_start, f"escribe r7 en {pc:08X}")
                if jt_split:
                    pre = True
                else:
                    return True
            if op == 18:                     # b / bl
                t = (i & 0x03FFFFFC)
                if t & 0x02000000:
                    t -= 0x04000000
                t = (t + (0 if i & 2 else pc)) & 0xFFFFFFFF
                if i & 1:                    # bl
                    if func_writes(t, stack):
                        why.setdefault(func_start, f"llama a {FUNCS.get(t, hex(t))} en {pc:08X}")
                        if jt_split:
                            pre = True
                        else:
                            return True
                    pc += 4
                    continue
                if t in FUNCS and t != func_start and not (FUNCS.get(t, "").startswith("lbl")):
                    if func_writes(t, stack):  # salto de cola
                        why.setdefault(func_start, f"salta a {FUNCS[t]} en {pc:08X}")
                        return True
                    break
                pc = t
                continue
            if op == 16:                     # bc
                t = sext16(i & 0xFFFC) + (0 if i & 2 else pc)
                if i & 1:
                    if func_writes(t & 0xFFFFFFFF, stack):
                        return True
                else:
                    work.append(t & 0xFFFFFFFF)
                if (d & 0x14) == 0x14:       # siempre
                    break
                pc += 4
                continue
            if op == 19 and xo == 16:        # bclr
                if i & 1:
                    why.setdefault(func_start, f"blrl en {pc:08X}")
                    return True
                if (d & 0x14) == 0x14:
                    break
                pc += 4
                continue
            if op == 19 and xo == 528:       # bcctr
                if i & 1:                    # bctrl
                    t = ctr_target(pc)
                    if t is None:
                        why.setdefault(func_start, f"bctrl sin resolver en {pc:08X}")
                        return True
                    if func_writes(t, stack):
                        why.setdefault(func_start, f"bctrl a {FUNCS.get(t, hex(t))} en {pc:08X}")
                        return True
                    pc += 4
                    continue
                tab, n = jumptable(pc)
                if jt_split and not idx_is_subop(pc):
                    jt_split = False          # la tabla no va por (w >> 16) & 0xFF: el grupo entero
                    if pre:
                        return True
                if tab is None:
                    why.setdefault(func_start, f"bctr sin tabla en {pc:08X}")
                    return True
                targets = [rd(tab + 4 * k) for k in range(n)]
                if jt_split:
                    res = {}
                    for s, t in enumerate(targets):
                        res[s] = flow_writes(t, stack, func_start)
                    # lo que queda en la pila de trabajo (el «default» del bgt) vale para los subopcodes > n-1
                    dflt = any(flow_writes(x, stack, func_start) for x in work) if work else False
                    return pre, res, dflt, n
                work.extend(targets)
                break
            pc += 4
    if jt_split:
        return pre, None, False, 0
    return False


def bc_taken(i, cr):
    """bc con BI en cr0 y el cr conocido (lt, gt, eq)"""
    bo, bi = (i >> 21) & 31, (i >> 16) & 31
    if (bo & 0x14) == 0x14:
        return True
    if bi > 3 or not (bo & 0x04) or cr is None:
        return None                       # decrementa CTR o mira otro campo: no se sabe
    bit = cr[bi] if bi < 3 else False
    return bit if bo & 0x08 else not bit


def dispatch(h):
    """prólogo hasta extrwi rI, rX, 8, 8 y, para cada subopcode s, dónde empieza su caso (simulando el árbol de cmpwi/
    cmplwi y la tabla de salto con rI = s). Devuelve (prólogo escribe r7, {s: (inicio, el despacho escribe r7)}) o None."""
    pre = False
    pc = h
    idx = None
    for _ in range(40):
        i = rd(pc)
        op = i >> 26
        if op == 21 and ((i >> 11) & 31) == 16 and ((i >> 6) & 31) == 24 and ((i >> 1) & 31) == 31:
            idx = (i >> 16) & 31
            pc += 4
            break
        if op in (16, 18, 19):
            if op == 18 and (i & 1):        # bl en el prólogo
                t = (i & 0x03FFFFFC)
                t = (t - 0x04000000 if t & 0x02000000 else t) + (0 if i & 2 else pc)
                pre = pre or func_writes(t & 0xFFFFFFFF)
                pc += 4
                continue
            return None
        if writes_r7(i):
            pre = True
        pc += 4
    if idx is None:
        return None
    start = pc
    cases = {}
    for sub in range(256):
        pc, cr, w = start, None, False
        reg = sub
        for _ in range(200):
            i = rd(pc)
            op, d, a, b, xo = fields(i)
            if op in (10, 11) and a == idx and (d >> 2) == 0:     # cmplwi / cmpwi cr0, rI, imm
                imm = i & 0xFFFF
                if op == 11:
                    x, y = (reg - 0x100000000 if reg & 0x80000000 else reg), sext16(imm)
                else:
                    x, y = reg, imm
                cr = (x < y, x > y, x == y)
                pc += 4
                continue
            if op == 16 and not (i & 1):
                tk = bc_taken(i, cr)
                if tk is None:
                    break
                pc = (pc + sext16(i & 0xFFFC)) & 0xFFFFFFFF if tk else pc + 4
                continue
            if op == 18 and not (i & 1):
                t = (i & 0x03FFFFFC)
                pc = (pc + (t - 0x04000000 if t & 0x02000000 else t)) & 0xFFFFFFFF
                continue
            if op == 21 and a == idx and d == idx and ((i >> 11) & 31) in (2,) and ((i >> 1) & 31) == 29:  # slwi rI, rI, 2
                reg = (reg << 2) & 0xFFFFFFFF
                pc += 4
                continue
            if op == 19 and xo == 528 and not (i & 1):           # bctr de la tabla
                tab, n = jumptable(pc)
                if tab is None:
                    break
                pc = rd(tab + 4 * sub)
                cr = None
                continue
            if op in (14, 15) or (op == 31 and xo in (23, 467)):  # addi/lis/lwzx/mtctr de la tabla
                if writes_r7(i):
                    w = True
                pc += 4
                continue
            break
        cases[sub] = (pc, w)
    return pre, cases


def main():
    tbl = 0x802103A0
    out = []
    for g in range(101):
        h = rd(tbl + 4 * g)
        name = FUNCS.get(h, hex(h))
        dp = dispatch(h) if h else None
        if dp is not None:
            pre_, cases = dp
            mask = []
            for sub in range(256):
                st, w = cases[sub]
                mask.append(pre_ or w or flow_writes(st, (h,), func_start=h))
            kind = "T" if not any(mask) else "W" if all(mask) else "M"
            out.append((g, name, kind, mask, why.get(h, "")))
            continue
        r = flow_writes(h, (h,), func_start=h, jt_split=True) if h else True
        pre, res, dflt, n = r if isinstance(r, tuple) else (r, None, False, 0)
        if res is None:
            w = pre or func_writes(h)
            memo.pop(h, None)
            out.append((g, name, "W" if w else "T", None, why.get(h, "")))
        else:
            mask = [pre or res.get(s, dflt) for s in range(256)]
            if not any(mask):
                kind = "T"
            elif all(mask):
                kind = "W"
            else:
                kind = "M"
            out.append((g, name, kind, mask, why.get(h, "")))
    if "--c" in sys.argv:
        print("/* generada por tools/r7tab.py desde el DOL de SG4JDA: subopcodes que pueden escribir r7 (bit = 1) */")
        print("static const uint32_t seq_r7_w[101][8] = {")
        for g, name, kind, mask, w in out:
            if mask is None:
                mask = [kind == "W"] * 256
            words = []
            for k in range(8):
                v = 0
                for bit in range(32):
                    if mask[k * 32 + bit]:
                        v |= 1 << bit
                words.append(f"0x{v:08X}u")
            print(f"    {{{', '.join(words)}}}, /* {g:02X} {name} {kind} */")
        print("};")
        return
    for g, name, kind, mask, w in out:
        extra = ""
        if kind == "M":
            t = [f"{s:02X}" for s in range(256) if not mask[s]]
            extra = " transparentes: " + " ".join(t[:60]) + (" …" if len(t) > 60 else "")
        print(f"{g:02X} {name:40s} {kind} {w}{extra}")


if __name__ == "__main__":
    main()
