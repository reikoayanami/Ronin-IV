#!/usr/bin/env python3
# RKO (05/11/26 21:55) — T7.15 (A): pruebas de padgen.py (contrato v2 desde las 22:3x: mem=0xADDR,V y ANC2) con la tabla anclada (tools/pad/ANCLAS.md). Las pasa ctest
# («padgen_anclada», port/CMakeLists.txt) con el binario de port/tests/test_anclada.c.
#   1. Los .pad de tools/pad (sin anclas): la tabla anclada (texto y binario) desplegada frame a frame = la tabla por frames
#      de siempre en los frames 1..último, y el binario dice lo mismo que el texto.
#   2. Un guion anclado de muestra: el texto y los bytes exactos del binario; los errores (@F tras un ancla, ancla sin
#      condiciones, condición mal escrita, tabla por frames pedida con anclas).
#   3. Con TEST_ANCLADA: (a) «igual» con unos cuantos .pad (el C da las mismas filas que la tabla por frames); (b) guiones
#      anclados al azar (semilla fija) con estados del juego al azar: el C (que lee el texto) y el simulador de aquí (que lee
#      el binario, como el @pad_replay del T-DOL) dan el mismo registro ANCLA… y las mismas filas en todos los frames.
# Uso: test_padgen.py [TEST_ANCLADA CARPETA]   (sale con 0 si todo va bien)
import importlib.util
import os
import random
import struct
import subprocess
import sys

AQUI = os.path.dirname(os.path.abspath(__file__))
spec = importlib.util.spec_from_file_location("padgen", os.path.join(AQUI, "padgen.py"))
pg = importlib.util.module_from_spec(spec)
spec.loader.exec_module(pg)

fallos = 0


def mal(msg):
    global fallos
    fallos += 1
    print("FALLO", msg)


# ---- la forma binaria (lo que lee el T-DOL) ----
def leer_bin(b):
    mag, na, ns, ports = struct.unpack_from(">4sHHB", b, 0)
    assert mag == b"ANC2", mag   # v2 (ANC1 retirado)
    w2 = list(struct.unpack_from(">4I", b, 12)); w12, = struct.unpack_from(">I", b, 28)
    o, anclas, segs = 32, [], []
    for _ in range(na):
        esc, mod, mi, fl, mv, tope, ma, mval = struct.unpack_from(">hhbBhIII", b, o); o += 20
        anclas.append(dict(escena=esc, modo=mod, menu_i=mi, opcional=fl & 1, menu_v=mv, tope=tope, mem_addr=ma, mem_val=mval))
    for _ in range(ns):
        d, largo, k, m = struct.unpack_from(">IHBB", b, o); o += 8
        w = []
        for p in range(4):
            if m >> p & 1:
                w.append(struct.unpack_from(">II", b, o)); o += 8
        segs.append((-1 if k == 0xFF else k, d, d + largo - 1, m, w))
    assert o == len(b), (o, len(b))
    return dict(ports=ports, w2=w2, w12=w12, anclas=anclas, segs=segs)


def leer_texto(t):
    ln = t.splitlines()
    assert ln[0] == "# anclada v1"
    anclas, segs, p = [], [], None
    for l in ln[1:]:
        if not l or l.startswith("#"): continue
        c = l.split()
        if c[0] == "P":
            p = (int(c[1], 0), [int(x, 16) for x in c[2:6]], int(c[6], 16))
        elif c[0] == "A":
            assert int(c[1]) == len(anclas)
            anclas.append(dict(opcional=int(c[2]), tope=int(c[3], 0), escena=int(c[4], 0), modo=int(c[5], 0),
                               menu_i=int(c[6], 0), menu_v=int(c[7], 0), mem_addr=int(c[8], 0), mem_val=int(c[9], 0)))
        elif c[0] == "S":
            m = int(c[4], 0); ws = [int(x, 16) for x in c[5:]]
            segs.append((int(c[1]), int(c[2], 0), int(c[3], 0), m, [tuple(ws[i:i + 2]) for i in range(0, len(ws), 2)]))
    return dict(ports=p[0], w2=p[1], w12=p[2], anclas=anclas, segs=segs)


def fila(tab, k, F, f):
    """la fila del frame f con el último ancla disparada k (en F)"""
    w = []
    for p in range(4): w += [0, 0, tab["w2"][p]]
    w.append(tab["w12"])
    for sk, d, h, m, ws in tab["segs"]:
        if sk == k and d <= f - F <= h:
            i = 0
            for p in range(4):
                if m >> p & 1:
                    w[3 * p], w[3 * p + 1] = ws[i]; i += 1
    return w


def simular(tab, estados, n):
    """el simulador de referencia (semántica de anclada.h y de build/t715/AVISOS.md); estados[f] = (escena, modo, menu[8], mem),
    mem = la u32 de 0x80243A20 (las demás direcciones valen 0)"""
    an, out = tab["anclas"], []
    fin = {}
    for k, d, h, m, w in tab["segs"]: fin[k] = max(fin.get(k, 0), h + 1)
    ult, F, esp, arm, parada = -1, 0, 0, fin.get(-1, 0), False

    def cumple(a, st):
        esc, mod, menu, mem = st
        return ((a["escena"] == -1 or esc == a["escena"]) and (a["modo"] == -1 or mod == a["modo"]) and
                (a["menu_i"] < 0 or (menu[a["menu_i"]] if a["menu_i"] < 8 else 0) == a["menu_v"]) and
                (not a["mem_addr"] or (mem if a["mem_addr"] == 0x80243A20 else 0) == a["mem_val"]))

    for f in range(1, n + 1):
        st = estados.get(f, (0, 0, [0] * 8, 0))
        while not parada and esp < len(an) and f >= arm:
            a = an[esp]
            if cumple(a, st):
                ult, F, arm = esp, f, f + fin.get(esp, 0)
                out.append(f"ANCLA {esp} f={f} escena={st[0]} modo={st[1]}"); esp += 1
                continue
            if a["opcional"] and esp + 1 < len(an) and cumple(an[esp + 1], st):
                out.append(f"ANCLA-SALTADA {esp}"); esp += 1
                continue
            if a["tope"] and f - arm >= a["tope"]:
                if a["opcional"]:
                    out.append(f"ANCLA-SALTADA {esp}"); esp += 1
                    continue
                out.append(f"ANCLA-FALLO {esp}"); parada = True
            break
        if parada: out.append(f"{f} -")
        else: out.append(f"{f} R " + " ".join(f"{x:08x}" for x in fila(tab, ult, F, f)))
    return out


# ---- 1. los .pad de tools/pad ----
pads = sorted(x for x in os.listdir(AQUI) if x.endswith(".pad"))
for nombre in pads:
    script = open(os.path.join(AQUI, nombre)).read().splitlines()
    if pg.has_anchors(script):
        continue
    events, frames, n, ports = pg.build(script)
    tsv = {r[0]: r[1:] for r in pg.rows(frames, n, ports)}
    anclas, segs, ports2 = pg.tabla_anclada(script)
    txt = pg.texto_anclada(anclas, segs, ports2, nombre)
    tt, tb = leer_texto(txt), leer_bin(pg.binario_anclada(anclas, segs, ports2))
    if tt != tb: mal(f"{nombre}: el texto y el binario no dicen lo mismo")
    if anclas: mal(f"{nombre}: anclas sin haberlas")
    w2, w12 = tt["w2"], tt["w12"]
    reposo = sum(([0, 0, w2[p]] for p in range(4)), []) + [w12]
    exp = {}                                  # la tabla anclada desplegada (aquí no hay anclas: F = 0)
    for k, d, h, m, ws in tt["segs"]:
        for f in range(d, h + 1):
            w, i = list(reposo), 0
            for p in range(4):
                if m >> p & 1: w[3 * p], w[3 * p + 1] = ws[i]; i += 1
            exp[f] = w
    malas = [f for f in range(1, n + 1) if exp.get(f, reposo) != tsv[f]]
    if malas: mal(f"{nombre}: {len(malas)} frames distintos de la tabla por frames (el primero, {malas[0]})")
print(f"1. {len(pads)} guiones: tabla anclada = tabla por frames, texto = binario")

# ---- 2. muestra y errores ----
MUESTRA = """# muestra
ports 2
@100 START 5
+30 -
ancla escena=3 tope=600
+20 A
+10 P2:SX+,P2:B 3
ancla? menu=0,2
+0 DOWN 2
ancla modo=12 escena=6 tope=0x100 mem=0x80243A20,1
+60 -
ancla menu=5,-3
+1 CX-
"""
TXT = """# anclada v1
# RKO — padgen muestra: 4 anclas, 7 segmentos, 2 mando(s) (tools/pad/ANCLAS.md)
P 2 00000000 00000000 0000ff00 0000ff00 c0000000
S -1 0x64 0x68 0x1 10000000 00000000
S -1 0x69 0x8a 0x0
# ancla escena=3 tope=600
A 0 0 0x258 0x3 -1 -1 0x0 0x0 0x0
S 0 0x14 0x17 0x1 01000000 00000000
S 0 0x22 0x24 0x2 02006500 00000000
# ancla? menu=0,2
A 1 1 0x0 -1 -1 0 0x2 0x0 0x0
S 1 0x0 0x1 0x1 00040000 00000000
# ancla modo=12 escena=6 tope=0x100 mem=0x80243A20,1
A 2 0 0x100 0x6 0xc -1 0x0 0x80243a20 0x1
S 2 0x0 0x3f 0x0
# ancla menu=5,-3
A 3 0 0x0 -1 -1 5 -0x3 0x0 0x0
S 3 0x1 0x4 0x1 00000000 9b000000
"""
script = MUESTRA.splitlines()
anclas, segs, ports = pg.tabla_anclada(script)
txt = pg.texto_anclada(anclas, segs, ports, "muestra")
if txt != TXT: mal("texto de la muestra:\n" + txt)
b = pg.binario_anclada(anclas, segs, ports)
esperado = bytes.fromhex(
    "414e4332" "0004" "0007" "02" "000000" "00000000" "00000000" "0000ff00" "0000ff00" "c0000000"
    "0003" "ffff" "ff" "00" "0000" "00000258" "00000000" "00000000"
    "ffff" "ffff" "00" "01" "0002" "00000000" "00000000" "00000000"
    "0006" "000c" "ff" "00" "0000" "00000100" "80243a20" "00000001"
    "ffff" "ffff" "05" "00" "fffd" "00000000" "00000000" "00000000"
    "00000064" "0005" "ff" "01" "10000000" "00000000"
    "00000069" "0022" "ff" "00"
    "00000014" "0004" "00" "01" "01000000" "00000000"
    "00000022" "0003" "00" "02" "02006500" "00000000"
    "00000000" "0002" "01" "01" "00040000" "00000000"
    "00000000" "0040" "02" "00"
    "00000001" "0004" "03" "01" "00000000" "9b000000")
if b != esperado: mal(f"binario de la muestra:\n{b.hex()}\n{esperado.hex()}")
if leer_bin(b) != leer_texto(txt): mal("muestra: el texto y el binario no dicen lo mismo")
if len(b) != 32 + 4 * 20 + 7 * 8 + 5 * 8: mal(f"muestra: {len(b)} B")


def padgen_err(texto, *args):
    ruta = os.path.join(CARPETA, "err.pad")
    open(ruta, "w").write(texto)
    r = subprocess.run([sys.executable, os.path.join(AQUI, "padgen.py"), ruta, *args], capture_output=True, text=True)
    return r.returncode, r.stderr


CARPETA = sys.argv[2] if len(sys.argv) > 2 else os.path.join(AQUI, "..", "..", "build", "prueba_padgen")
os.makedirs(CARPETA, exist_ok=True)
for texto, args, trozo in [
        ("ancla escena=3\n@10 A\n", ["--anclada"], "solo vale antes de la primera ancla"),
        ("ancla tope=5\n", ["--anclada"], "ancla sin condiciones"),
        ("ancla escena=-1\n", ["--anclada"], "condición inválida"),
        ("ancla escena=3 menu=200,1\n", ["--anclada"], "condición inválida"),
        ("ancla escena=3 hola=1\n", ["--anclada"], "condición inválida"),
        ("ancla mem=0x80243A22,1\n", ["--anclada"], "condición inválida"),           # v2: sin alinear
        ("ancla mem=0x81800000,1\n", ["--anclada"], "condición inválida"),           # fuera de MEM1
        ("ancla mem=0x80243A20,1 mem=0x80243A24,0\n", ["--anclada"], "condición inválida"),   # dos por ancla
        ("ancla mem=0x80243A20,0x100000000\n", ["--anclada"], "condición inválida"),
        ("ancla escena=3\n+0 A\n", [], "tiene anclas"),
]:
    rc, err = padgen_err(texto, *args)
    if rc == 0 or trozo not in err: mal(f"error esperado «{trozo}» con {texto!r}: rc={rc} {err!r}")
rc, err = padgen_err("ancla escena=3\n+0 A\n", "--show")
if rc != 0: mal(f"--show de un guion anclado: rc={rc} {err}")
print("2. muestra (texto y binario) y errores")

# ---- 3. el C ----
if len(sys.argv) > 1:
    exe = sys.argv[1]
    for nombre in ["fd_golpe.pad", "sg4_vscom.pad", "sg4_4p.pad", "modo_4p_4p.pad", "entreno_opciones.pad"]:
        script = open(os.path.join(AQUI, nombre)).read().splitlines()
        events, frames, n, ports = pg.build(script)
        b = os.path.join(CARPETA, nombre[:-4])
        with open(b + ".tsv", "w") as f:
            for r in pg.rows(frames, n, ports): f.write(" ".join(f"{x:08x}" for x in r) + "\n")
        anclas, segs, ports = pg.tabla_anclada(script)
        open(b + ".txt", "w").write(pg.texto_anclada(anclas, segs, ports, nombre))
        r = subprocess.run([exe, "igual", b + ".tsv", b + ".txt"], capture_output=True, text=True)
        if r.returncode != 0: mal(f"igual {nombre}: {r.stdout}{r.stderr}")
    rnd = random.Random(715)
    ACC = ["A", "B", "START", "SX+", "SY-", "A,SX-", "P2:A", "P3:B,P3:SY+", "CX+", "-", "-", "DOWN", "P4:X"]
    casos = 0
    for caso in range(40):
        ln = [f"ports {rnd.randint(1, 4)}"]
        for _ in range(rnd.randint(0, 3)):
            ln.append(f"{rnd.choice(['@' + str(rnd.randint(1, 40)), '+' + str(rnd.randint(0, 8))])} {rnd.choice(ACC)} "
                      f"{rnd.randint(1, 6)}")
        for _ in range(rnd.randint(1, 7)):
            cond = []
            if rnd.random() < 0.6: cond.append(f"escena={rnd.randint(0, 4)}")
            if rnd.random() < 0.4: cond.append(f"modo={rnd.randint(0, 2)}")
            if rnd.random() < 0.3: cond.append(f"mem={rnd.choice(['0x80243A20', '0x80243A20', '0x80000000'])},{rnd.randint(0, 2)}")
            if rnd.random() < 0.4 or not cond: cond.append(f"menu={rnd.randint(0, 3)},{rnd.randint(-1, 2)}")
            if rnd.random() < 0.4: cond.append(f"tope={rnd.randint(1, 60)}")
            ln.append(f"{'ancla?' if rnd.random() < 0.35 else 'ancla'} {' '.join(cond)}")
            for _ in range(rnd.randint(0, 3)):
                ln.append(f"+{rnd.randint(0, 6)} {rnd.choice(ACC)} {rnd.randint(1, 5)}")
        script = ln
        anclas, segs, ports = pg.tabla_anclada(script)
        b = os.path.join(CARPETA, f"azar{caso:02d}")
        open(b + ".pad", "w").write("\n".join(script) + "\n")
        open(b + ".txt", "w").write(pg.texto_anclada(anclas, segs, ports, f"azar{caso:02d}"))
        tab = leer_bin(pg.binario_anclada(anclas, segs, ports))
        estados, f, N = {}, 1, 600
        while f <= N:
            st = (rnd.randint(0, 4), rnd.randint(0, 2), [rnd.randint(-1, 2) for _ in range(8)], rnd.randint(0, 2))
            for g in range(f, min(N, f + rnd.randint(1, 25)) + 1): estados[g] = st
            f = g + 1
        with open(b + ".est", "w") as fe:
            for g in range(1, N + 1):
                esc, mod, menu, mem = estados[g]
                fe.write(f"{g} {esc} {mod} " + " ".join(map(str, menu)) + f" {mem:x}\n")
        r = subprocess.run([exe, "simular", b + ".txt", b + ".est"], capture_output=True, text=True)
        c = r.stdout.splitlines()
        py = simular(tab, estados, N)
        if r.returncode != 0 or c != py:
            k = next((i for i, (x, y) in enumerate(zip(c, py)) if x != y), min(len(c), len(py)))
            mal(f"simular azar{caso:02d}: C y Python difieren en la línea {k}: {c[k:k + 1]} / {py[k:k + 1]} {r.stderr}")
        casos += 1
    print(f"3. C: igual con 5 guiones; simular con {casos} guiones anclados al azar")
print("padgen: todo bien" if not fallos else f"padgen: {fallos} fallos")
sys.exit(1 if fallos else 0)
