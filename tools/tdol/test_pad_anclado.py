#!/usr/bin/env python3
# RKO (05/11/26 22:16) — T7.15 (B): prueba del stub @pad_replay anclado de tools/hookpatch.py SIN Dolphin. Un intérprete PowerPC mínimo
# (solo las instrucciones que emiten los stubs) ejecuta la sección del T-DOL sobre una RAM simulada, frame a frame, con
# escena/modo/menú que cambian al azar y la cola a veces vacía, y se compara con un modelo de la semántica de
# tools/pad/ANCLAS.md (la acordada en T7.15: armado = F + fin, tope, ancla? con un nivel de anticipación, segmentos,
# reposo sin fin, FALLO para; v2 (05/11/26 22:24): COND mem=0xADDR,V y binario ANC2). Los guiones al azar se compilan con tools/pad/padgen.py --anclada-bin. OSReport se
# intercepta (formato + r4..r7). Ficheros en build/test_pad_anclado/ (un solo t.dol, que se reescribe en cada caso).
# Uso: tools/aislar.sh -m 4G python3 -I tools/tdol/test_pad_anclado.py [N_CASOS [CARPETA]]   (semilla fija; sale 1 si alguno
# difiere). ctest: «tdol_pad_anclado» (100 casos, ~9 s).
# Medido en T7.15 (v2, ANC2 con mem=): 300 casos, 0 diferencias.
import random
import struct
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "tools"))
import hookpatch as hp  # noqa: E402
# RKO (11/12/26 19:37) — T10.3 (F10): el Python hijo, en modo UTF-8 si este lo está (Windows: -X utf8; port/CMakeLists.txt, SCON4_PY)
UTF8 = ["-X", "utf8"] if sys.flags.utf8_mode else []

MEM = bytearray(0x01800000)   # 0x80000000-0x81800000
ACT = [0]   # frames con entrada no nula inyectada
MEMS = (0x80243A20, 0x80223480, 0x817FFFFC)   # direcciones de las COND mem= al azar (v2)
def A(a): return a - 0x80000000
def r32(a): return struct.unpack_from(">I", MEM, A(a))[0]
def w32(a, v): struct.pack_into(">I", MEM, A(a), v & 0xFFFFFFFF)
def r16(a): return struct.unpack_from(">H", MEM, A(a))[0]
def r8(a): return MEM[A(a)]
def sx16(v): return v - 0x10000 if v & 0x8000 else v
def s32(v): v &= 0xFFFFFFFF; return v - (1 << 32) if v >> 31 else v


def run(pc, stop, osreport, log):
    R = [0] * 32; R[1] = 0x81000000; lr = 0xDEAD0000; cr = 0
    def cmp(a, b, signed):
        nonlocal cr
        if signed: a, b = s32(a), s32(b)
        cr = 8 if a < b else 4 if a > b else 2
    n = 0
    while True:
        n += 1; assert n < 200000, "bucle"
        if pc == stop: return
        i = r32(pc); op = i >> 26; rt = (i >> 21) & 31; ra = (i >> 16) & 31; rb = (i >> 11) & 31
        d = sx16(i & 0xFFFF); ui = i & 0xFFFF; xo = (i >> 1) & 0x3FF; npc = pc + 4
        base = R[ra] if ra else 0
        if op == 37: w32(base + d, R[rt]); R[ra] = (base + d) & 0xFFFFFFFF          # stwu
        elif op == 36: w32(base + d, R[rt])                                          # stw
        elif op == 32: R[rt] = r32(base + d)                                         # lwz
        elif op == 34: R[rt] = r8(base + d)                                          # lbz
        elif op == 40: R[rt] = r16(base + d)                                         # lhz
        elif op == 42: R[rt] = sx16(r16(base + d)) & 0xFFFFFFFF                     # lha
        elif op == 47:
            for k in range(rt, 32): w32(base + d + 4 * (k - rt), R[k])               # stmw
        elif op == 46:
            for k in range(rt, 32): R[k] = r32(base + d + 4 * (k - rt))              # lmw
        elif op in (54, 50): pass                                                     # stfd/lfd
        elif op == 14: R[rt] = (base + d) & 0xFFFFFFFF                               # addi/li
        elif op == 15: R[rt] = (base + (d << 16)) & 0xFFFFFFFF                       # addis/lis
        elif op == 7: R[rt] = (s32(R[ra]) * d) & 0xFFFFFFFF                          # mulli
        elif op == 24: R[ra] = R[rt] | ui                                            # ori
        elif op == 28: R[ra] = R[rt] & ui; cmp(R[ra], 0, True)                       # andi.
        elif op == 11: cmp(R[ra], d & 0xFFFFFFFF, True)                              # cmpwi
        elif op == 10: cmp(R[ra], ui, False)                                         # cmplwi
        elif op == 21:                                                                # rlwinm
            sh, mb, me = rb, (i >> 6) & 31, (i >> 1) & 31
            v = ((R[rt] << sh) | (R[rt] >> (32 - sh))) & 0xFFFFFFFF if sh else R[rt]
            m = 0
            for b in range(mb, me + 1): m |= 1 << (31 - b)
            R[ra] = v & m
        elif op == 31:
            if xo == 266: R[rt] = (R[ra] + R[rb]) & 0xFFFFFFFF
            elif xo == 40: R[rt] = (R[rb] - R[ra]) & 0xFFFFFFFF
            elif xo == 444: R[ra] = R[rt] | R[rb]
            elif xo == 316: R[ra] = R[rt] ^ R[rb]
            elif xo == 0: cmp(R[ra], R[rb], True)
            elif xo == 32: cmp(R[ra], R[rb], False)
            elif xo == 23: R[rt] = r32(base + R[rb])
            elif xo == 87: R[rt] = r8(base + R[rb])
            elif xo == 954: R[ra] = (R[rt] & 0xFF) - (0x100 if R[rt] & 0x80 else 0) & 0xFFFFFFFF
            elif xo == 339: R[rt] = lr
            elif xo == 467: lr = R[rt]
            else: raise SystemExit(f"{pc:08x}: X xo {xo}")
        elif op == 19 and xo == 193: pass                                             # crclr
        elif op == 18:
            off = i & 0x03FFFFFC; off -= 0x04000000 if off & 0x02000000 else 0
            tgt = (pc + off) & 0xFFFFFFFF
            if i & 1:
                if tgt == osreport:
                    fmt = bytes(MEM[A(R[3]):A(R[3]) + 80]).split(b"\0")[0].decode()
                    log.append(fmt.replace("%d", "{}").replace("\n", "").format(*[s32(R[k]) for k in range(4, 4 + fmt.count("%d"))])
                               if "%d" in fmt else fmt % tuple(R[4:4 + fmt.count("%")]))
                    for k in (0, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12): R[k] = 0xBAD0BAD0   # volátiles destrozados
                    npc = pc + 4
                else: raise SystemExit(f"bl a {tgt:08x}")
            else: npc = tgt
        elif op == 16:
            bo, bi = rt, ra; off = i & 0xFFFC; off -= 0x10000 if off & 0x8000 else 0
            bit = (cr >> (3 - bi)) & 1
            if (bo == 12 and bit) or (bo == 4 and not bit): npc = pc + off
        else: raise SystemExit(f"{pc:08x}: op {op} ({i:08x})")
        pc = npc


# ---- modelo de referencia (la semántica escrita en AVISOS.md) -------------------------------------------------------
class Ref:
    def __init__(s, blob):
        s.n, s.nseg = struct.unpack_from(">HH", blob, 4)
        s.w2 = struct.unpack_from(">4I", blob, 12); s.w12 = struct.unpack_from(">I", blob, 28)[0]
        s.anc = [struct.unpack_from(">hhbBhIII", blob, 32 + 20 * k) for k in range(s.n)]   # ANC2
        s.segs, o = [], 32 + 20 * s.n
        for _ in range(s.nseg):
            de, la, ak, mk = struct.unpack_from(">IHBB", blob, o); c = bin(mk).count("1")
            s.segs.append((-1 if ak == 0xFF else ak, de, la, mk, [struct.unpack_from(">II", blob, o + 8 + 8 * j) for j in range(c)]))
            o += 8 + 8 * c
        s.fin = {k: max([de + la for a, de, la, _, _ in s.segs if a == k], default=0) for k in range(-1, s.n)}
        s.act, s.F, s.k, s.arm, s.fallo = -1, 0, 0, s.fin[-1], False
    def cond(s, k, esc, modo, menu):
        e, m, mi, _, mv, _, ma, mval = s.anc[k]
        return ((e == -1 or e == esc) and (m == -1 or m == modo) and (mi == -1 or menu[mi] == mv)
                and (ma == 0 or r32(ma) == mval))
    def frame(s, f, esc, modo, menu, qcount, log):
        if s.fallo: return None
        while s.k < s.n and f >= s.arm:
            k = s.k
            if s.cond(k, esc, modo, menu):
                s.act, s.F, s.k, s.arm = k, f, k + 1, f + s.fin[k]
                log.append(f"ANCLA {k} f={f} escena={esc} modo={modo}"); continue
            tope = s.anc[k][5]; agot = tope != 0 and f - s.arm >= tope
            if not (s.anc[k][3] & 1):
                if agot:
                    s.fallo = True; log.append(f"ANCLA-FALLO {k}"); return None
                break
            if agot or (k + 1 < s.n and s.cond(k + 1, esc, modo, menu)):
                log.append(f"ANCLA-SALTADA {k}"); s.k = k + 1; continue
            break
        if not qcount: return None
        w = []
        for p in range(4): w += [0, 0, s.w2[p]]
        w.append(s.w12)
        for a, de, la, mk, ww in s.segs:
            if a == s.act and s.F + de <= f < s.F + de + la:
                j = 0
                for p in range(4):
                    if mk >> p & 1: w[3 * p], w[3 * p + 1] = ww[j]; j += 1
        return w


def caso(rng, idx, tmp):
    # guion al azar → binario con padgen.py; escena/modo/menú al azar por tramos
    n_anc = rng.randint(0, 5); lines = [f"ports {rng.randint(1, 4)}"]
    def acciones(abs_ok):
        for _ in range(rng.randint(0, 4)):
            t = f"@{rng.randint(1, 30)}" if abs_ok and not _ else f"+{rng.randint(0, 12)}"
            act = rng.choice(["A", "B,SX+", "-", "P2:A", "START,SY-", "P3:X,P4:CY+", "-"])
            lines.append(f"{t} {act} {rng.randint(1, 9)}")
    acciones(True)
    for k in range(n_anc):
        c = [f"escena={rng.randint(0, 3)}"] if rng.random() < .8 else []
        if rng.random() < .3: c.append(f"modo={rng.randint(0, 2)}")
        if rng.random() < .3: c.append(f"menu={rng.randint(0, 3)},{rng.randint(-1, 2)}")
        if rng.random() < .4: c.append(f"mem={rng.choice(MEMS):#x},{rng.choice([0, 1, 0xFFFFFFFF])}")   # v2
        if not c: c = ["escena=1"]
        if rng.random() < .5: c.append(f"tope={rng.randint(1, 60)}")
        lines.append(("ancla? " if rng.random() < .4 else "ancla ") + " ".join(c)); acciones(False)
    pad = tmp / f"c{idx}.pad"; binf = tmp / f"c{idx}.bin"
    pad.write_text("\n".join(lines) + "\n")
    subprocess.run([sys.executable, *UTF8, "-I", str(ROOT / "tools/pad/padgen.py"), str(pad), "--anclada-bin", str(binf)],
                   check=True, stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
    return lines, binf


def probar(binf, rng, frames=400):
    MEM[:] = bytes(len(MEM))
    hooks_spec = [f"HSD_PadRenewMasterStatus@pad_replay={binf}"]
    sys.argv = ["hookpatch", "--version", "G4NJDA", "--out", str(binf.parent / "t.dol"), "--tabla", "hueco", *hooks_spec]
    import contextlib, io
    with contextlib.redirect_stdout(io.StringIO()): hp.main()
    dol = hp.Dol((binf.parent / "t.dol").read_bytes())
    for i in range(18):
        if dol.size[i] and dol.addr[i] < 0x81800000:
            MEM[A(dol.addr[i]):A(dol.addr[i]) + dol.size[i]] = dol.d[dol.off[i]:dol.off[i] + dol.size[i]]
    syms = hp.symbols("G4NJDA"); entry = syms["HSD_PadRenewMasterStatus"]
    stub = hp.SECTION_ADDR + 0  # el único gancho: su stub empieza en la sección
    ref = Ref(binf.read_bytes()); log_s, log_r, bad = [], [], []
    esc = modo = 0; menu = [0] * 8; QUEUE = 0x80300000
    for f in range(1, frames):
        if rng.random() < .06: esc = rng.randint(0, 3)
        if rng.random() < .03: modo = rng.randint(0, 2)
        if rng.random() < .05: menu[rng.randint(0, 3)] = rng.randint(-1, 2)
        if rng.random() < .05: w32(rng.choice(MEMS), rng.choice([0, 1, 0xFFFFFFFF]))
        q = 0 if rng.random() < .1 else 1
        w32(hp.FRAME_VAR, f); w32(hp.SCENE_VAR, esc); w32(hp.MODE_VAR, modo)
        for j in range(8): struct.pack_into(">h", MEM, A(hp.MENU_VAR + 2 * j), menu[j])
        MEM[A(hp.PAD_LIB) + 1] = 0; MEM[A(hp.PAD_LIB) + 3] = q; w32(hp.PAD_LIB + 8, QUEUE)
        for j in range(13): w32(QUEUE + 4 * j, 0xEEEEEEEE)
        run(stub, entry + 4, syms["OSReport"], log_s)
        exp = ref.frame(f, esc, modo, menu, q, log_r)
        got = [r32(QUEUE + 4 * j) for j in range(13)]
        if exp is None: exp = [0xEEEEEEEE] * 13
        if got != exp: bad.append((f, got, exp))
        if any(exp[3 * p] or exp[3 * p + 1] for p in range(4)) and exp[0] != 0xEEEEEEEE: ACT[0] += 1
    return log_s, log_r, bad


if __name__ == "__main__":
    N = int(sys.argv[1]) if len(sys.argv) > 1 else 200
    tmp = Path(sys.argv[2]) if len(sys.argv) > 2 else ROOT / "build/test_pad_anclado"   # ctest: su carpeta
    tmp.mkdir(parents=True, exist_ok=True)
    rng = random.Random(715); fallos = 0; vistos = {"ANCLA": 0, "ANCLA-SALTADA": 0, "ANCLA-FALLO": 0}
    for idx in range(N):
        lines, binf = caso(rng, idx, tmp)
        ls, lr, bad = probar(binf, rng)
        for l in lr: vistos[l.split()[0]] += 1
        if ls != lr or bad:
            fallos += 1
            if fallos <= 3:
                print(f"caso {idx}: registro {'igual' if ls == lr else 'DISTINTO'}; {len(bad)} frames distintos")
                print("  guion:", " | ".join(lines)); print("  stub:", ls[:8]); print("  ref: ", lr[:8])
                for f, g, e in bad[:2]: print(f"  f={f}\n   stub {[hex(x) for x in g]}\n   ref  {[hex(x) for x in e]}")
    print(f"{N} casos, {fallos} con diferencias; registros del modelo: {vistos}; frames con entrada inyectada: {ACT[0]}")
    sys.exit(1 if fallos else 0)
