#!/usr/bin/env python3
# RKO (12/11/26 21:37) — T7.22 (A): prueba del gancho @fd (tools/hookpatch.py, stub_fd) y de su conversor (tools/tdol/fd_tdol.py) SIN Dolphin:
#  1. FD1L_CAMPOS de hookpatch.py y FD1L_NOMBRES de fd_tdol.py son la misma lista;
#  2. log sintético a mano → fd_tdol: filas, «-» y «/n», anclas y rel, líneas rotas;
#  3. contra el port: tools/tdol/test_fd_ref.c (compilado aquí con libscon4_os de build/port-linux-gcc: el visor_data.c y el
#     framedata.c REALES) monta RAMs al azar con los casos límite de vd_ok y escribe el TSV del port; este guion carga cada RAM en
#     un intérprete PowerPC mínimo (el de test_pad_anclado.py de T7.15 B, ampliado con lfs/stfs/fmuls/fadds y OSReport con
#     argumentos en la pila), ejecuta el stub @fd del T-DOL (con =cajas,esferas, con =cajas y sin opciones), pasa el registro por
#     fd_tdol.py y compara byte a byte con el TSV del port (sin opciones, las columnas cajas/esferas tienen que ser «-»).
#     Comprueba además que el stub no escribe en la RAM fuera de su pila y de su zona de trabajo.
# Uso: tools/aislar.sh -m 4G python3 -I tools/tdol/test_fd.py [N_FRAMES [CARPETA]]   (por defecto 300 frames en build/test_fd;
#      la parte 3 se salta, con aviso, si no está build/port-linux-gcc/libscon4_os.a). Sale 1 si algo difiere.
# RKO (12/11/26 22:30) — T7.22 (R): 3.er argumento opcional TEST_FD_REF: el arnés ya compilado (ctest: el objetivo test_fd_ref de port/CMakeLists.txt,
#   con el libscon4_os de ESA build); sin él, se compila aquí como antes.
import io
import math
import struct
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "tdol"))
import hookpatch as hp  # noqa: E402
import fd_tdol as fdt   # noqa: E402
# RKO (11/12/26 19:37) — T10.3 (F10): el Python hijo, en modo UTF-8 si este lo está (Windows: -X utf8; port/CMakeLists.txt, SCON4_PY)
UTF8 = ["-X", "utf8"] if sys.flags.utf8_mode else []

MEM = bytearray(0x01800000)   # 0x80000000-0x81800000
def A(a):
    assert 0x80000000 <= a < 0x81800000, f"acceso fuera de MEM1: {a:#x}"
    return a - 0x80000000
def r32(a): return struct.unpack_from(">I", MEM, A(a))[0]
def w32(a, v): struct.pack_into(">I", MEM, A(a), v & 0xFFFFFFFF)
def r16(a): return struct.unpack_from(">H", MEM, A(a))[0]
def r8(a): return MEM[A(a)]
def sx16(v): return v - 0x10000 if v & 0x8000 else v
def s32(v): v &= 0xFFFFFFFF; return v - (1 << 32) if v >> 31 else v
def rf(a): return struct.unpack_from(">f", MEM, A(a))[0]
def wf(a, x): struct.pack_into(">f", MEM, A(a), x)
ESCRITOS = []   # direcciones escritas fuera de la pila (la prueba de solo lectura)
PILA = (0x80F00000, 0x81000000)   # + el hueco del LR del que llama (sp+4 de la entrada: lo escribe el prólogo, SVR4)


def osreport_fmt(fmt, args):
    out, k, i = "", 0, 0
    while i < len(fmt):
        if fmt[i] == "%":
            sp = fmt[i + 1]
            if sp == "x": out += "%x" % (args[k] & 0xFFFFFFFF)
            elif sp == "d": out += "%d" % s32(args[k])
            elif sp == "0":  # %08x / %08X
                out += ("%08x" if fmt[i + 3] == "x" else "%08X") % (args[k] & 0xFFFFFFFF); i += 2
            else: raise SystemExit(f"formato {fmt!r}")
            k += 1; i += 2
        else: out += fmt[i]; i += 1
    return out


def run(pc, stop, osreport, log):
    """intérprete de tools/tdol/test_pad_anclado.py (T7.15 B) + coma flotante simple y OSReport con más de 7 argumentos"""
    R = [0] * 32; R[1] = PILA[1]; lr = 0xDEAD0000; cr = 0; F = [0.0] * 32
    def cmp(a, b, signed):
        nonlocal cr
        if signed: a, b = s32(a), s32(b)
        cr = 8 if a < b else 4 if a > b else 2
    def st32(a, v):
        if not PILA[0] <= a < PILA[1] + 8: ESCRITOS.append(a)
        w32(a, v)
    n = 0
    while True:
        n += 1; assert n < 2000000, "bucle"
        if pc == stop: return
        i = r32(pc); op = i >> 26; rt = (i >> 21) & 31; ra = (i >> 16) & 31; rb = (i >> 11) & 31
        d = sx16(i & 0xFFFF); ui = i & 0xFFFF; xo = (i >> 1) & 0x3FF; npc = pc + 4
        base = R[ra] if ra else 0
        if op == 37: st32((base + d) & 0xFFFFFFFF, R[rt]); R[ra] = (base + d) & 0xFFFFFFFF   # stwu
        elif op == 36: st32((base + d) & 0xFFFFFFFF, R[rt])                                   # stw
        elif op == 32: R[rt] = r32((base + d) & 0xFFFFFFFF)                                  # lwz
        elif op == 34: R[rt] = r8(base + d)                                                  # lbz
        elif op == 40: R[rt] = r16(base + d)                                                 # lhz
        elif op == 42: R[rt] = sx16(r16(base + d)) & 0xFFFFFFFF                             # lha
        elif op == 47:
            for k in range(rt, 32): st32(base + d + 4 * (k - rt), R[k])                      # stmw
        elif op == 46:
            for k in range(rt, 32): R[k] = r32(base + d + 4 * (k - rt))                      # lmw
        elif op in (54, 50): pass                                                             # stfd/lfd (marco)
        elif op == 48: F[rt] = rf((base + d) & 0xFFFFFFFF)                                   # lfs
        elif op == 52:                                                                        # stfs
            a = (base + d) & 0xFFFFFFFF
            if not PILA[0] <= a < PILA[1]: ESCRITOS.append(a)
            wf(a, F[rt])
        elif op == 59:
            x5 = (i >> 1) & 31
            if x5 == 25: F[rt] = fdt.a_f32(F[ra] * F[(i >> 6) & 31])                          # fmuls
            elif x5 == 21: F[rt] = fdt.a_f32(F[ra] + F[rb])                                   # fadds
            else: raise SystemExit(f"{pc:08x}: op 59/{x5}")
        elif op == 14: R[rt] = (base + d) & 0xFFFFFFFF                                       # addi/li
        elif op == 15: R[rt] = (base + (d << 16)) & 0xFFFFFFFF                               # addis/lis
        elif op == 7: R[rt] = (s32(R[ra]) * d) & 0xFFFFFFFF                                  # mulli
        elif op == 24: R[ra] = R[rt] | ui                                                    # ori
        elif op == 28: R[ra] = R[rt] & ui; cmp(R[ra], 0, True)                               # andi.
        elif op == 11: cmp(R[ra], d & 0xFFFFFFFF, True)                                      # cmpwi
        elif op == 10: cmp(R[ra], ui, False)                                                 # cmplwi
        elif op == 21:                                                                        # rlwinm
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
            elif xo == 23: R[rt] = r32((base + R[rb]) & 0xFFFFFFFF)
            elif xo == 87: R[rt] = r8(base + R[rb])
            elif xo == 954: R[ra] = (R[rt] & 0xFF) - (0x100 if R[rt] & 0x80 else 0) & 0xFFFFFFFF
            elif xo == 339: R[rt] = lr
            elif xo == 467: lr = R[rt]
            else: raise SystemExit(f"{pc:08x}: X xo {xo}")
        elif op == 19 and xo == 193: pass                                                     # crclr
        elif op == 18:
            off = i & 0x03FFFFFC; off -= 0x04000000 if off & 0x02000000 else 0
            tgt = (pc + off) & 0xFFFFFFFF
            if i & 1:
                if tgt == osreport:
                    fmt = bytes(MEM[A(R[3]):A(R[3]) + 400]).split(b"\0")[0].decode()
                    nargs = fmt.count("%")
                    args = R[4:11] + [r32(R[1] + 8 + 4 * k) for k in range(max(0, nargs - 7))]   # va_arg: sp+8…
                    log.append(osreport_fmt(fmt, args).rstrip("\n"))
                    for k in (0, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12): R[k] = 0xBAD0BAD0   # volátiles destrozados
                    for k in list(range(0, 14)): F[k] = -1234.5                       # y los FPR volátiles
                    cr = 0
                    npc = pc + 4
                else: raise SystemExit(f"bl a {tgt:08x}")
            else: npc = tgt
        elif op == 16:
            bo, bi = rt, ra; off = i & 0xFFFC; off -= 0x10000 if off & 0x8000 else 0
            bit = (cr >> (3 - bi)) & 1
            if (bo == 12 and bit) or (bo == 4 and not bit): npc = pc + off
        else: raise SystemExit(f"{pc:08x}: op {op} ({i:08x})")
        pc = npc


def montar(opc, carpeta):
    """T-DOL con @pad_replay (tabla mínima) y @fd encadenados → (dol, entrada del stub de cabeza, fin)"""
    pad = carpeta / "min.pad"; binf = carpeta / "min.bin"
    pad.write_text("@1 - 1\n")
    subprocess.run([sys.executable, *UTF8, "-I", str(ROOT / "tools/pad/padgen.py"), str(pad), "--anclada-bin", str(binf)],
                   check=True, stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
    spec = "HSD_PadRenewMasterStatus@fd" + (f"={opc}" if opc else "")
    out = carpeta / f"fd_{opc or 'base'}.dol"
    sys.argv = ["hookpatch", "--version", "G4NJDA", "--out", str(out), "--tabla", "hueco", spec,
                f"HSD_PadRenewMasterStatus@pad_replay={binf}"]
    import contextlib
    with contextlib.redirect_stdout(io.StringIO()): hp.main()
    return hp.Dol(out.read_bytes())


def cargar_dol(dol):
    for i in range(18):
        if dol.size[i] and 0x80000000 <= dol.addr[i] < 0x81800000:
            MEM[A(dol.addr[i]):A(dol.addr[i]) + dol.size[i]] = dol.d[dol.off[i]:dol.off[i] + dol.size[i]]


def parte1():
    a = [n for n, _ in hp.FD1L_CAMPOS]
    ok = a == fdt.FD1L_NOMBRES
    print(f"1. FD1L_CAMPOS (hookpatch) = FD1L_NOMBRES (fd_tdol): {'sí' if ok else 'NO'} ({len(a)} campos)")
    return ok


def parte2():
    """log sintético a mano: dos luchadores, anclas, una línea rota, un FD1N con esferas"""
    nombre = lambda pj: {9: "ino", 8: "nar"}.get(pj, "?")
    L = lambda fr, h, pj, extra: ("Core/HW/EXI/EXI_DeviceIPL.cpp:306 N[OSREPORT]: FD1L " +
                                  " ".join("%x" % v for v in [fr, 6, h] + [pj] + extra) + "\r\n")
    base = [0] * 44
    def campos(**kw):
        v = dict(zip(fdt.FD1L_NOMBRES[1:], base))
        v.update(kw); return [v[k] for k in fdt.FD1L_NOMBRES[1:]]
    f15 = struct.unpack(">I", struct.pack(">f", 1.5))[0]; fm2 = struct.unpack(">I", struct.pack(">f", -2.25))[0]
    ff = lambda x: struct.unpack(">I", struct.pack(">f", x))[0]
    log = ["...]: SEED 0x00C0FFEE\r\n", "...]: ANCLA 0 f=100 escena=6 modo=6\r\n",
           L(99, 0, 9, campos(vmax=300, dano_acum=50, curso=160, fa=0x180, x=f15, y=fm2, w15c=0xFFFFFFFF, f12c=0x10000003,
                              w3bc=0xABCD1234, w3c0=0x00560000, anim=ff(2.5), g_espera=0xFFFFFFFF, w950=0x23)),
           "...]: FD1N 0 ffffffff 0 1 2 1\r\n",
           "...]: FD1L 63 6 1 8 0 0\r\n",                               # rota (truncada)
           "...]: ANCLA 1 f=101 escena=6 modo=6\r\n",
           L(100, 1, 8, campos(vmax=100, w15c=0, f148=0x800)),
           "...]: FD1E 1 2 804 5 " + "%x" % ff(1.89) + " 0 " + " ".join("%x" % ff(x) for x in (1, 2, 3)) + " 0 0 0\r\n",
           "...]: FD1E 1 7 10008 6 " + "%x" % ff(1.0) + " 1 " + " ".join("%x" % ff(x) for x in (1, 2, 3, 4, 5, 6)) + "\r\n",
           "...]: FD1N 1 ffffffff 0 1 2 3\r\n",
           L(101, 0, 9, campos())]                                     # sin FD1N (Dolphin paró a mitad): se descarta
    out = io.StringIO(); av = []
    n, anc, sc, se, rotas = fdt.convertir(log, nombre, out, av)
    filas = [r.split("\t") for r in out.getvalue().splitlines()]
    col = (fdt.CABECERA + "\tancla\trel").split("\t")
    g = lambda r, c: filas[r][col.index(c)]
    esperado = [
        (g(0, "frame"), "99"), (g(0, "nombre"), "ino"), (g(0, "vida"), "250"), (g(0, "fa"), "1.50"), (g(0, "x"), "1.50"),
        (g(0, "y"), "-2.25"), (g(0, "anim"), "150.00"), (g(0, "ent"), "1234"), (g(0, "ent_nueva"), "56"), (g(0, "libre"), "1"),
        (g(0, "g_espera"), "-1"), (g(0, "g_activo"), "0"), (g(0, "n_recib"), "3"), (g(0, "guard12c"), "3"),
        (g(0, "cajas"), "-"), (g(0, "esferas"), "-/1"), (g(0, "ancla"), "0"), (g(0, "rel"), "-1"),
        (g(1, "frame"), "100"), (g(1, "g_activo"), "1"), (g(1, "g_nuevo"), "1"), (g(1, "ancla"), "1"), (g(1, "rel"), "-1"),
        (g(1, "esferas"), "2:804:5:1.89:1.00,2.00,3.00|7:10008:6:1.00*:1.00,2.00,3.00:4.00,5.00,6.00/3"),
        (n, 2), (rotas, 1), (sc, True), (se, False), (len(filas[0]), len(col)), (any("descartado" in x for x in av), True)]
    malos = [(i, a, b) for i, (a, b) in enumerate(esperado) if a != b]
    print(f"2. log sintético: {n} filas, {rotas} línea rota, {len(av)} avisos; {len(esperado) - len(malos)}/{len(esperado)} comprobaciones"
          + ("" if not malos else f"  DISTINTAS: {malos}"))
    return not malos


def parte3(nfr, carpeta, ref=None):
    lib = ROOT / "build/port-linux-gcc"
    if ref is None and not (lib / "libscon4_os.a").exists():
        print("3. SALTA: falta build/port-linux-gcc/libscon4_os.a (el framedata.c real del port)"); return True
    exe = Path(ref) if ref else carpeta / "test_fd_ref"
    if not ref: subprocess.run(["gcc", "-O2", "-g", "-std=gnu11", "-Wall", "-Wextra", "-ffp-contract=off", "-fwrapv", "-fno-strict-aliasing",
                    "-DTARGET_PC", f"-I{ROOT}/port/src/input", f"-I{ROOT}/port/include", f"-I{ROOT}/include",
                    str(ROOT / "tools/tdol/test_fd_ref.c"), "-no-pie", str(lib / "libscon4_os.a"), str(lib / "libscon4_guest.a"),
                    "-lm", "-o", str(exe)], check=True)
    dolp = ROOT / "orig/G4NJDA/sys/main.dol"
    subprocess.run([str(exe), str(dolp), str(carpeta), str(nfr), "722"], check=True, stdout=subprocess.DEVNULL)
    ref = [ln for ln in (carpeta / "ref.fd.tsv").read_text().splitlines() if not ln.startswith("#")][1:]
    raw = (carpeta / "ram.bin").read_bytes()
    nombre = fdt.nombres_dol(dolp)
    ok = True
    syms = hp.symbols("G4NJDA"); entry = syms["HSD_PadRenewMasterStatus"]
    for opc in ("cajas,esferas", "cajas", ""):
        dol = montar(opc, carpeta)
        MEM[:] = bytes(len(MEM)); cargar_dol(dol)
        off = dol.r32(entry) & 0x03FFFFFC; off -= 0x04000000 if off & 0x02000000 else 0
        cabeza = (entry + off) & 0xFFFFFFFF                            # b stub
        w32(hp.PAD_LIB + 8, 0x80F00000); MEM[A(hp.PAD_LIB) + 3] = 0     # cola vacía: el @pad_replay no inyecta
        log, o, fr = [], 0, 0
        ESCRITOS.clear()
        while o < len(raw):
            assert raw[o:o + 4] == b"FRAM"; nz = struct.unpack_from(">I", raw, o + 4)[0]; o += 8
            for _ in range(nz):
                a, n = struct.unpack_from(">II", raw, o); o += 8
                MEM[A(a):A(a) + n] = raw[o:o + n]; o += n
            run(cabeza, entry + 4, syms["OSReport"], log); fr += 1
        scr = {a for a in ESCRITOS if hp.SECTION_ADDR <= a < hp.SECTION_ADDR + hp.SECTION_MAX}
        fuera = sorted(set(ESCRITOS) - scr)
        out = io.StringIO(); av = []
        n, anc, sc, se, rotas = fdt.convertir([ln + "\n" for ln in log], nombre, out, av)
        got = ["\t".join(r.split("\t")[:-2]) for r in out.getvalue().splitlines()]
        exp = ref
        if "esferas" not in opc: exp = ["\t".join(r.split("\t")[:-1] + ["-"]) for r in exp]
        if "cajas" not in opc: exp = ["\t".join(r.split("\t")[:-2] + ["-"] + r.split("\t")[-1:]) for r in exp]
        dif = [(k, g, e) for k, (g, e) in enumerate(zip(got, exp)) if g != e]
        bien = len(got) == len(exp) and not dif and not fuera and not av and not rotas
        ok &= bien
        nc = sum(1 for ln in log if ln.startswith("FD1C")); ne = sum(1 for ln in log if ln.startswith("FD1E"))
        print(f"3. @fd{'=' + opc if opc else ''}: {fr} frames, {len(exp)} filas del port, {len(got)} del T-DOL ({nc} cajas, {ne} esferas "
              f"en el registro); {len(dif)} distintas; escrituras fuera de la pila: {len(fuera)} (zona de trabajo: {len(scr)}); "
              f"avisos {len(av)} → {'IGUAL' if bien else 'DISTINTO'}")
        for k, g, e in dif[:3]:
            gs, es = g.split("\t"), e.split("\t"); col = fdt.CABECERA.split("\t")
            c = next(j for j in range(min(len(gs), len(es))) if gs[j] != es[j]) if any(a != b for a, b in zip(gs, es)) else -1
            print(f"   fila {k}: columna {col[c] if c >= 0 else '?'}: T-DOL {gs[c] if c >= 0 else g[:60]!r} port {es[c] if c >= 0 else e[:60]!r}")
        for a in fuera[:3]: print(f"   escritura en {a:#x}")
        for x in av[:3]: print(f"   aviso: {x}")
    return ok


if __name__ == "__main__":
    nfr = int(sys.argv[1]) if len(sys.argv) > 1 else 300
    carpeta = Path(sys.argv[2]) if len(sys.argv) > 2 else ROOT / "build/test_fd"
    carpeta.mkdir(parents=True, exist_ok=True)
    r = [parte1(), parte2(), parte3(nfr, carpeta, sys.argv[3] if len(sys.argv) > 3 else None)]
    print("test_fd:", "OK" if all(r) else "FALLOS")
    sys.exit(0 if all(r) else 1)
