#!/usr/bin/env python3
# RKO (30/09/26 21:04) — T5.44b: grafo de llamadas estático sobre el asm del DOL (dtk) para planificar lotes del port
# y detectar prototipos mal deducidos. Sin dependencias externas.
#
# Subcomandos:
#   frontier  [--tsv build/frontier-G4NJDA.tsv] [--roots A,B…] [--max-depth N] [--orden reciente|llamadas]
#             [-n N | --objetivo 0x3000 --tope 0x4000] [--solo-llamadas] [--out FICHERO.md]
#       «frontera estática»: para cada stub UNIMPL alcanzado (o raíz dada), su cierre de callees SIN C del port
#       (bl, saltos de cola, punteros a función por @ha/@l/@sda21 y tablas de datos con punteros a función; las
#       funciones con C cortan el recorrido) + «lote sugerido» agrupado por TU.
#   argregs   FUNC…            registros de argumento leídos antes de escribirse, pila del llamador, retorno.
#   protocheck FICHERO.c [--all] [--cabeceras]
#       compara los prototipos visibles (gcc -aux-info) de funciones del DOL con `argregs` de su asm.
#
# Datos: build/G4NJDA/asm (unidades vigentes según build/G4NJDA/config.json), config/G4NJDA/{symbols,splits}.txt,
# build/port-linux-gcc/lib*.a (nm) y gen/names.tsv. Caché: build/callgraph.cache.pickle (invalidada por mtime).
import argparse
import bisect
import json
import os
import pickle
import re
import subprocess
import sys
from collections import defaultdict, deque

ROOT = os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), ".."))
VER = "G4NJDA"
PORT = os.path.join(ROOT, "build/port-linux-gcc")
CACHE = os.path.join(ROOT, "build/callgraph.cache.pickle")
CACHE_VERSION = 3

# Ayudantes del runtime de MWCC que guardan/restauran registros no volátiles: no son llamadas «de verdad»
# (no tocan r3-r12 ni f0-f13) y no se portan.
SAVEREST = {"__save_gpr", "__restore_gpr", "__save_fpr", "__restore_fpr"}

GPR = lambda n: 1 << n
FPR = lambda n: 1 << (32 + n)
ARG_INT = [3, 4, 5, 6, 7, 8, 9, 10]
ARG_FLT = [1, 2, 3, 4, 5, 6, 7, 8]
M_ARGI = sum(GPR(n) for n in ARG_INT)
M_ARGF = sum(FPR(n) for n in ARG_FLT)
# volátiles que un callee deja «definidos» (resultado o basura): r0, r3-r12, f0-f13
M_CLOBBER = GPR(0) | sum(GPR(n) for n in range(3, 13)) | sum(FPR(n) for n in range(0, 14))
M_ALL = (1 << 64) - 1
ST_U, ST_C, ST_W = 1, 2, 4   # estado de r3/f1 en un punto: sin escribir / lo dejó una llamada / escrito


def rel(p):
    return os.path.relpath(p, ROOT)


# ----------------------------------------------------------------------------------------------------------------
# Carga y caché
# ----------------------------------------------------------------------------------------------------------------
def unit_asm_files():
    """Ficheros .s de las unidades vigentes (config.json de dtk); los .s viejos de splits anteriores se ignoran."""
    base = os.path.join(ROOT, "build", VER)
    cfg = os.path.join(base, "config.json")
    files = []
    if os.path.exists(cfg):
        for u in json.load(open(cfg))["units"]:
            n = u["name"]
            m = re.match(r"(.*)\.(c|cpp|cp|C|o|s)$", n)
            if m:
                n = m.group(1)
            p = os.path.join(base, "asm", n + ".s")
            if os.path.exists(p):
                files.append(p)
    if not files:  # sin config.json: todo el árbol (se deduplica por dirección, gana el más reciente)
        for d, _, fs in os.walk(os.path.join(base, "asm")):
            files += [os.path.join(d, f) for f in fs if f.endswith(".s")]
    return sorted(set(files))


RE_INS = re.compile(r"^/\* ([0-9A-F]{8}) [0-9A-F]+ +([0-9A-F]{2}) ([0-9A-F]{2}) ([0-9A-F]{2}) ([0-9A-F]{2}) \*/\t(\S+)\s*(.*)$")
RE_SYM = re.compile(r"^(\S+) = (\.[\w.]+):0x([0-9A-Fa-f]+); // (.*)$")


def parse_asm(files):
    funcs = {}   # addr -> dict(n, a, s, f, i=[(addr, word, mnem, ops)])
    objs = {}    # nombre -> [(símbolo, offset)] de las entradas .4byte simbólicas
    mt = {}
    for p in sorted(files, key=os.path.getmtime):  # el más reciente pisa
        mt[p] = os.path.getmtime(p)
        cur = None
        obj = None
        with open(p, errors="replace") as fh:
            for line in fh:
                c = line[0] if line else ""
                if c == "/":
                    if cur is not None:
                        m = RE_INS.match(line)
                        if m:
                            w = int(m.group(2) + m.group(3) + m.group(4) + m.group(5), 16)
                            cur["i"].append((int(m.group(1), 16), w, m.group(6), m.group(7).strip()))
                elif c == ".":
                    if line.startswith(".fn "):
                        name = line[4:].split(",")[0].strip()
                        cur = {"n": name, "f": rel(p), "i": []}
                    elif line.startswith(".endfn"):
                        if cur is not None and cur["i"]:
                            cur["a"] = cur["i"][0][0]
                            cur["s"] = cur["i"][-1][0] + 4 - cur["a"]
                            funcs[cur["a"]] = cur
                        cur = None
                    elif line.startswith(".obj "):
                        obj = line[5:].split(",")[0].strip()
                        objs[obj] = []
                    elif line.startswith(".endobj"):
                        obj = None
                elif c == "\t" and obj is not None and line.startswith("\t.4byte "):
                    v = line[8:].strip()
                    if v and not v[0].isdigit() and not v.startswith("-"):
                        s, _, off = v.partition("+")
                        try:
                            objs[obj].append((s, int(off, 0) if off else 0))
                        except ValueError:
                            pass
    return funcs, objs


def parse_symbols():
    sym = {}      # nombre -> (addr, tipo, size)
    byaddr = {}   # addr -> nombre (funciones)
    for l in open(os.path.join(ROOT, f"config/{VER}/symbols.txt")):
        m = RE_SYM.match(l.strip())
        if not m:
            continue
        name, sec, a, rest = m.group(1), m.group(2), int(m.group(3), 16), m.group(4)
        t = re.search(r"type:(\w+)", rest)
        s = re.search(r"size:0x([0-9A-Fa-f]+)", rest)
        typ = t.group(1) if t else "?"
        sym[name] = (a, typ, int(s.group(1), 16) if s else 0)
        if typ == "function":
            byaddr[a] = name
    return sym, byaddr


def parse_splits():
    units = []
    cur = None
    for l in open(os.path.join(ROOT, f"config/{VER}/splits.txt")):
        if l and not l[0].isspace() and l.rstrip().endswith(":"):
            cur = l.strip()[:-1]
        m = re.search(r"\.text\s+start:0x([0-9A-Fa-f]+) end:0x([0-9A-Fa-f]+)", l)
        if m and cur:
            units.append((int(m.group(1), 16), int(m.group(2), 16), cur))
    units.sort()
    return units


def load_db(quiet=False):
    files = unit_asm_files()
    deps = files + [os.path.join(ROOT, f"config/{VER}/symbols.txt"), os.path.join(ROOT, f"config/{VER}/splits.txt"),
                    os.path.join(ROOT, f"build/{VER}/config.json")]
    key = (CACHE_VERSION, tuple((rel(p), os.path.getmtime(p)) for p in deps if os.path.exists(p)))
    db = None
    if os.path.exists(CACHE):
        try:
            with open(CACHE, "rb") as fh:
                db = pickle.load(fh)
            if db.get("key") != key:
                db = None
        except Exception:
            db = None
    if db is None:
        if not quiet:
            print(f"[callgraph] parseando {len(files)} ficheros .s (se cachea en {rel(CACHE)})…", file=sys.stderr)
        funcs, objs = parse_asm(files)
        sym, byaddr = parse_symbols()
        db = {"key": key, "funcs": funcs, "objs": objs, "sym": sym, "symaddr": byaddr, "units": parse_splits()}
        # nombres actuales (symbols.txt) por dirección
        for a, f in funcs.items():
            if a in byaddr:
                f["n"] = byaddr[a]
        build_edges(db)
        tmp = CACHE + ".tmp"
        with open(tmp, "wb") as fh:
            pickle.dump(db, fh, protocol=pickle.HIGHEST_PROTOCOL)
        os.replace(tmp, CACHE)
    db["starts"] = sorted(db["funcs"])
    db["byname"] = {f["n"]: a for a, f in db["funcs"].items()}
    load_port(db)
    return db


def load_port(db):
    """Funciones con C del port: símbolos T/W de las librerías + names.tsv (original → símbolo C)."""
    tset = set()
    libs = [os.path.join(PORT, x) for x in ("libscon4_game.a", "libscon4_os.a", "libscon4_guest.a")]
    libs = [l for l in libs if os.path.exists(l)]
    if libs:
        out = subprocess.run(["nm", "--defined-only"] + libs, capture_output=True, text=True).stdout
        for l in out.splitlines():
            p = l.split()
            if len(p) == 3 and p[1] in ("T", "W"):
                tset.add(p[2])
    o2c, c2addr = {}, {}
    nt = os.path.join(PORT, "gen/names.tsv")
    if os.path.exists(nt):
        for l in open(nt).readlines()[1:]:
            p = l.rstrip("\n").split("\t")
            if len(p) >= 3:
                o2c[p[0]] = p[1]
                try:
                    c2addr[p[1]] = int(p[2], 16)
                except ValueError:
                    pass
    db["tset"], db["o2c"], db["c2addr"] = tset, o2c, c2addr
    db["no_libs"] = not libs


def has_c(db, a):
    f = db["funcs"].get(a)
    n = f["n"] if f else db["symaddr"].get(a)
    if n is None:
        return False
    return n in db["tset"] or db["o2c"].get(n) in db["tset"]


def containing(db, a):
    st = db["starts"]
    i = bisect.bisect_right(st, a) - 1
    if i >= 0:
        f = db["funcs"][st[i]]
        if st[i] <= a < st[i] + f["s"]:
            return st[i]
    return None


def resolve_sym(db, s):
    """Nombre de símbolo (sin +off) → dirección, o None."""
    if s in db["sym"]:
        return db["sym"][s][0]
    if s in db["byname"]:
        return db["byname"][s]
    m = re.match(r"^(?:fn|lbl|jumptable|func)_([0-9A-Fa-f]{8})$", s)
    if m:
        return int(m.group(1), 16)
    return None


def where(db, a):
    units = db["units"]
    for lo, hi, u in units:
        if lo <= a < hi:
            return u
    prev = max((x for x in units if x[1] <= a), default=None)
    nxt = min((x for x in units if x[0] > a), default=None)
    return f"sin TU: entre {prev[2] if prev else '-'} y {nxt[2] if nxt else '-'}"


def fname(db, a):
    f = db["funcs"].get(a)
    return f["n"] if f else db["symaddr"].get(a, f"?{a:08X}")


def find_func(db, q):
    q = q.strip()
    if q in db["byname"]:
        return db["byname"][q]
    if q in db["c2addr"]:
        a = db["c2addr"][q]
        return a if a in db["funcs"] else None
    if q in db["sym"] and db["sym"][q][0] in db["funcs"]:
        return db["sym"][q][0]
    m = re.match(r"^(?:0x)?([0-9A-Fa-f]{8})$", q)
    if m:
        a = int(m.group(1), 16)
        return a if a in db["funcs"] else containing(db, a)
    return None


# ----------------------------------------------------------------------------------------------------------------
# Decodificación de ramas y aristas del grafo
# ----------------------------------------------------------------------------------------------------------------
def sext(v, bits):
    return v - (1 << bits) if v & (1 << (bits - 1)) else v


def branch_info(a, w):
    """→ (tipo, destino) — tipo: None (no rama), 'b', 'bl', 'bc', 'bcl', 'blr', 'blrc', 'blrl', 'bctr', 'bctrc', 'bctrl'"""
    op = w >> 26
    if op == 18:
        li = sext(w & 0x03FFFFFC, 26)
        t = (li if w & 2 else a + li) & 0xFFFFFFFF
        return ("bl" if w & 1 else "b"), t
    if op == 16:
        bd = sext(w & 0xFFFC, 16)
        t = (bd if w & 2 else a + bd) & 0xFFFFFFFF
        bo = (w >> 21) & 31
        always = (bo & 0x14) == 0x14
        if w & 1:
            return "bcl", t
        return ("b" if always else "bc"), t
    if op == 19:
        xo = (w >> 1) & 0x3FF
        bo = (w >> 21) & 31
        always = (bo & 0x14) == 0x14
        if xo == 16:
            if w & 1:
                return "blrl", None
            return ("blr" if always else "blrc"), None
        if xo == 528:
            if w & 1:
                return "bctrl", None
            return ("bctr" if always else "bctrc"), None
        if xo == 50:
            return "rfi", None
    return None, None


RE_RELOC = re.compile(r"([A-Za-z_.$][\w.$]*)(?:\+0x[0-9A-Fa-f]+)?@(ha|h|l|sda21|sda2)")


def build_edges(db):
    """Aristas por función: [(tipo, destino)] con tipo bl / b (salto de cola) / ref (puntero a función) / tabla.
    También las tablas de salto locales (jumptable_*) por bctr y el índice de llamadas."""
    funcs, objs = db["funcs"], db["objs"]
    starts = sorted(funcs)
    db["starts"] = starts
    db["byname"] = {f["n"]: a for a, f in funcs.items()}
    fnset = set(starts)
    # tablas de datos con punteros a función (offset 0); las jumptable_* apuntan dentro de su función
    ftab = {}
    for o, ents in objs.items():
        if o.startswith("jumptable_"):
            continue
        fs = []
        for s, off in ents:
            if off == 0:
                a = resolve_sym(db, s)
                if a in fnset:
                    fs.append(a)
        if fs:
            ftab[o] = sorted(set(fs))
    callers = defaultdict(list)   # callee -> [(caller, índice de la instrucción)]
    for a, f in funcs.items():
        edges = set()
        jts = []   # (índice de la instrucción que la referencia, [destinos])
        end = a + f["s"]
        for k, (ia, w, m, o) in enumerate(f["i"]):
            bt, t = branch_info(ia, w)
            if bt in ("bl", "bcl") and t is not None:
                c = containing(db, t)
                if c is not None and funcs[c]["n"] not in SAVEREST:
                    edges.add(("bl", c))
                    callers[c].append((a, k))
            elif bt in ("b", "bc") and t is not None and not (a <= t < end):
                c = containing(db, t)
                if c is not None and c != a:
                    edges.add(("b", c))
            if "@" in o:
                for mm in RE_RELOC.finditer(o):
                    s = mm.group(1)
                    if s.startswith("jumptable_") and s in objs and mm.group(2) in ("l", "sda21"):
                        tg = []
                        for es, eo in objs[s]:
                            ea = resolve_sym(db, es)
                            if ea is not None:
                                tg.append(ea + eo)
                        jts.append((k, tg))
                        continue
                    ra = resolve_sym(db, s)
                    if ra in fnset and ra != a:
                        edges.add(("ref", ra))
                    elif s in ftab:
                        for fa in ftab[s]:
                            if fa != a:
                                edges.add(("tabla", fa))
        f["e"] = sorted(edges)
        f["jt"] = jts
    db["callers"] = dict(callers)


# ----------------------------------------------------------------------------------------------------------------
# Semántica de instrucciones: registros leídos / escritos
# ----------------------------------------------------------------------------------------------------------------
RE_REG = re.compile(r"^([rf])(\d+)$")
RE_MEM = re.compile(r"^(.*)\(r(\d+)\)$")

STORES = {"stb", "stbx", "stbu", "stbux", "sth", "sthx", "sthu", "sthux", "sthbrx", "stw", "stwx", "stwu", "stwux",
          "stwbrx", "stwcx", "stfs", "stfsx", "stfsu", "stfsux", "stfd", "stfdx", "stfdu", "stfdux", "stfiwx",
          "psq_st", "psq_stx", "psq_stu", "psq_stux", "stmw", "stswi", "stswx",
          "dcbf", "dcbi", "dcbst", "dcbt", "dcbtst", "dcbz", "dcbz_l", "icbi", "dcba", "tlbie", "eciwx", "ecowx"}
READALL = {"cmp", "cmpw", "cmpwi", "cmplw", "cmplwi", "cmpi", "cmpl", "cmpli", "fcmpu", "fcmpo",
           "ps_cmpu0", "ps_cmpo0", "ps_cmpu1", "ps_cmpo1", "tw", "twi", "twui", "tweq", "twgti", "twllei", "trap",
           "mtsrin"}
READDEST = {"rlwimi", "inslwi", "insrwi"}   # leen también rA
NOREGS = {"nop", "sync", "isync", "eieio", "sc", "rfi", "crclr", "crset", "crxor", "cror", "crnor", "creqv",
          "crand", "crandc", "crnand", "crorc", "crnot", "crmove", "mcrf", "mcrfs", "mcrxr", "mtfsb0", "mtfsb1"}
LOADS_R1 = {"lwz", "lfs", "lfd", "lha", "lhz", "lbz", "psq_l", "lwzu", "lfsu", "lfdu", "lhau", "lhzu", "lbzu"}


def reg_of(tok):
    m = RE_REG.match(tok)
    if not m:
        return None
    n = int(m.group(2))
    return n if m.group(1) == "r" else 32 + n


def decode(m, o):
    """→ (lee, escribe, info_r1) como máscaras de bits (0-31 GPR, 32-63 FPR).
    info_r1: ('stwu', N) / ('addsp', N) / ('lwzsp',) / ('ld', D) (carga desde D(r1)) / ('var',) / None"""
    base = m.rstrip(".").rstrip("+-")
    toks = [t.strip() for t in o.split(",")] if o else []
    rd = wr = 0
    sp = None
    if base in NOREGS:
        return 0, 0, None
    if base.startswith("mt"):          # mtctr/mtlr/mtspr/mtcrf/mtfsf/mtmsr…: solo lecturas
        for t in toks:
            r = reg_of(t)
            if r is not None:
                rd |= 1 << r
        return rd, 0, None
    if base.startswith("mf"):          # mflr/mfspr/mfcr/mffs…: escribe el primero
        r = reg_of(toks[0]) if toks else None
        return 0, (1 << r) if r is not None else 0, None
    # operandos
    regs = []   # (reg, es_base_de_memoria, disp)
    for t in toks:
        r = reg_of(t)
        if r is not None:
            regs.append((r, False, None))
            continue
        mm = RE_MEM.match(t)
        if mm:
            regs.append((int(mm.group(2)), True, mm.group(1)))
    if base in STORES or base in READALL:
        for i, (r, ismem, disp) in enumerate(regs):
            if ismem and r == 0:
                continue
            if base in ("dcbf", "dcbi", "dcbst", "dcbt", "dcbtst", "dcbz", "dcbz_l", "icbi", "stbx", "sthx",
                        "stwx", "stfsx", "stfdx", "stfiwx", "psq_stx", "stwbrx", "sthbrx", "stswx") \
                    and i == (1 if base.startswith(("st", "psq")) else 0) and r == 0:
                continue   # rA = r0 en las formas X → literal 0
            rd |= 1 << r
        if base == "stmw" and regs:
            for r in range(regs[0][0], 32):
                rd |= 1 << r
        if base in STORES and base.endswith(("u", "ux")) and base not in ("dcbz",):
            b = next((r for r, ismem, _ in regs if ismem), regs[1][0] if len(regs) > 1 else None)
            if b is not None:
                wr |= 1 << b
                if base == "stwu" and b == 1 and regs and regs[0][0] == 1:
                    try:
                        sp = ("stwu", -int(next(d for r, ismem, d in regs if ismem), 0))
                    except (ValueError, StopIteration):
                        sp = ("var",)
                elif base == "stwux" and b == 1:
                    sp = ("var",)
        return rd, wr, sp
    if not regs:
        return 0, 0, None
    # regla general: el primero se escribe, el resto se lee
    d = regs[0][0]
    wr = 1 << d
    for i, (r, ismem, disp) in enumerate(regs[1:], 1):
        if r == 0 and (ismem or (i == 1 and base in ("addi", "addis", "subi", "subis", "la", "lwzx", "lbzx",
                                                         "lhzx", "lhax", "lfsx", "lfdx", "psq_lx", "lwbrx",
                                                         "lhbrx", "lwarx", "lswx"))):
            continue   # (r0) / rA = r0 → literal 0 (o marcador de @sda21)
        rd |= 1 << r
    if base in READDEST:
        rd |= 1 << d
    if base in ("ps_sum0", "ps_sum1") and len(regs) == 4 and regs[2][0] == d:
        rd &= ~(1 << d) | (1 << regs[1][0]) | (1 << regs[3][0])
    if base == "lmw":
        for r in range(d, 32):
            wr |= 1 << r
    if base.endswith(("u", "ux")) and base.startswith(("l", "psq_l")) and base not in ("lmw",):
        b = next((r for r, ismem, _ in regs if ismem), regs[1][0] if len(regs) > 1 else None)
        if b is not None:
            wr |= 1 << b
    # pila
    if base in ("addi",) and d == 1 and len(regs) > 1 and regs[1][0] == 1:
        try:
            sp = ("addsp", int(toks[2], 0))
        except (ValueError, IndexError):
            sp = ("var",)
    elif base == "lwz" and d == 1:
        sp = ("lwzsp",)
    elif d == 1 and base not in LOADS_R1:
        sp = ("var",)
    elif base in LOADS_R1:
        mb = next(((r, disp) for r, ismem, disp in regs if ismem), None)
        if mb and mb[0] == 1:
            try:
                sp = ("ld", int(mb[1], 0))
            except ValueError:
                pass
    return rd, wr, sp


# ----------------------------------------------------------------------------------------------------------------
# CFG y análisis de argumentos
# ----------------------------------------------------------------------------------------------------------------
def cfg(db, f):
    """→ (bloques [(ini, fin)], sucesores {bloque: [bloques]}, info por instrucción)"""
    ins = f["i"]
    a0, a1 = f["a"], f["a"] + f["s"]
    idx = {ia: k for k, (ia, _, _, _) in enumerate(ins)}
    info = []
    jt_at = {}
    for k, tg in f.get("jt", []):
        jt_at[k] = tg
    cur_jt = None
    leaders = {0}
    for k, (ia, w, m, o) in enumerate(ins):
        bt, t = branch_info(ia, w)
        if k in jt_at:
            cur_jt = jt_at[k]
        rd, wr, sp = decode(m, o) if bt is None else (0, 0, None)
        rec = [bt, t, rd, wr, sp, None]
        if bt == "bctr" and cur_jt:
            rec[5] = [x for x in cur_jt if a0 <= x < a1 and x in idx]
            cur_jt = None
        info.append(rec)
        if bt in ("b", "bc", "blr", "blrc", "bctr", "bctrc", "rfi"):
            if k + 1 < len(ins):
                leaders.add(k + 1)
            if bt in ("b", "bc") and t is not None and a0 <= t < a1 and t in idx:
                leaders.add(idx[t])
            for x in rec[5] or []:
                leaders.add(idx[x])
    ls = sorted(leaders)
    blocks = [(s, (ls[i + 1] if i + 1 < len(ls) else len(ins))) for i, s in enumerate(ls)]
    bstart = {s: bi for bi, (s, e) in enumerate(blocks)}
    succ = {}
    for bi, (s, e) in enumerate(blocks):
        k = e - 1
        bt, t = info[k][0], info[k][1]
        sc = []
        fall = e < len(ins)
        if bt in ("b",):
            if t is not None and a0 <= t < a1 and t in idx:
                sc.append(bstart[idx[t]])
            fall = False
        elif bt == "bc":
            if t is not None and a0 <= t < a1 and t in idx:
                sc.append(bstart[idx[t]])
        elif bt in ("blr", "rfi"):
            fall = False
        elif bt == "bctr":
            for x in info[k][5] or []:
                sc.append(bstart[idx[x]])
            fall = False
        if fall:
            sc.append(bi + 1)
        succ[bi] = sorted(set(sc))
    return blocks, succ, info


def is_variadic(f):
    """Prólogo de función variádica: `bne cr1` + stfd f1..f8 y stw r3..r10 a la pila."""
    txt = [(m, o) for _, _, m, o in f["i"][:40]]
    has_bne = any(m.startswith("bne") and o.startswith("cr1") for m, o in txt)
    nf = sum(1 for m, o in txt if m == "stfd" and re.match(r"f[1-8],", o))
    return has_bne and nf >= 6


class Args:
    __slots__ = ("ints", "flts", "wints", "wflts", "stack", "why", "r3", "f1", "r3c", "f1c", "leaf", "variadic",
                 "indirect", "frame", "notes", "tails", "calls")

    def __init__(self):
        # ints/flts: lecturas «fuertes» (el registro no se escribe en ningún camino previo);
        # wints/wflts: «dudosas» (escrito en algunos caminos: suele ser un camino no realizable)
        self.ints, self.flts, self.wints, self.wflts, self.stack, self.why = set(), set(), set(), set(), set(), {}
        self.r3 = self.f1 = 0
        self.r3c, self.f1c = set(), set()
        self.leaf, self.variadic, self.indirect, self.frame = True, False, False, None
        self.notes, self.tails, self.calls = [], set(), set()


def argregs(db, a, _stack=None):
    memo = db.setdefault("_argmemo", {})
    if a in memo:
        return memo[a]
    _stack = _stack if _stack is not None else set()
    f = db["funcs"][a]
    res = Args()
    if a in _stack:          # recursión: provisional vacío
        res.notes.append("recursivo")
        return res
    _stack.add(a)
    res.variadic = is_variadic(f)
    blocks, succ, info = cfg(db, f)
    ins = f["i"]
    preds = defaultdict(list)
    for b, ss in succ.items():
        for s in ss:
            preds[s].append(b)

    def callee_reads(t, k=None):
        c = containing(db, t)
        if c is None or db["funcs"][c]["n"] in SAVEREST:
            return None, 0, 0
        if c == a:
            return c, 0, 0
        sub = argregs(db, c, _stack)
        if sub.variadic:
            # variádica: r3 seguro; r4-r10 dudosos; f1-f8 dudosos solo si el llamador hace `crset 6` (hay floats)
            fl = False
            if k is not None:
                for j in range(k - 1, max(-1, k - 12), -1):
                    m_, o_ = ins[j][2], ins[j][3]
                    if m_ in ("crset", "creqv") and o_.startswith(("6", "4*cr1+eq")):
                        fl = True
                        break
                    if m_ in ("crclr", "crxor") and o_.startswith(("6", "4*cr1+eq")):
                        break
            return c, GPR(3), (M_ARGI & ~GPR(3)) | (M_ARGF if fl else 0)
        return c, masks(sub.ints, sub.flts), masks(sub.wints, sub.wflts)

    def rec_reads(strong, weak, dm, may, ia, why):
        und = strong & ~dm
        st = und & ~may
        wk = (und & may) | (weak & ~dm)
        for r in range(64):
            if st >> r & 1:
                record(res, r, ia, why, True)
            elif wk >> r & 1:
                record(res, r, ia, why, False)

    # estado: (definidos [AND], r3 [OR], f1 [OR], callees r3, callees f1, desplazamientos de r1 posibles,
    #          definidos en algún camino [OR]). Fase 1: punto fijo sin registrar; fase 2: una pasada que registra.
    IN = {0: (0, ST_U, ST_U, frozenset(), frozenset(), frozenset([0]), 0)}
    exits = []

    def run(b, final):
        dm, s3, s1, c3, c1, sps, may = IN[b]
        s, e = blocks[b]
        for k in range(s, e):
            bt, t, rd, wr, sp, _ = info[k]
            ia, w, m, o = ins[k]
            if bt in ("bl", "bcl"):
                c, mst, mwk = callee_reads(t, k)
                if c is None:     # _savegpr/_restgpr: no toca volátiles
                    continue
                if final:
                    res.leaf = False
                    res.calls.add(c)
                    rec_reads(mst, mwk, dm, may, ia, f"bl {fname(db, c)}")
                dm |= M_CLOBBER
                may |= M_CLOBBER
                s3, s1, c3, c1 = ST_C, ST_C, frozenset([c]), frozenset([c])
                continue
            if bt in ("blrl", "bctrl"):
                if final:
                    res.leaf = False
                    res.indirect = True
                dm |= M_CLOBBER
                may |= M_CLOBBER
                s3, s1, c3, c1 = ST_C, ST_C, frozenset([-1]), frozenset([-1])
                continue
            if bt in ("b", "bc") and t is not None and not (f["a"] <= t < f["a"] + f["s"]):
                c, mst, mwk = callee_reads(t, k)       # salto de cola
                if final:
                    res.leaf = False
                    if c is not None:
                        res.tails.add(c)
                        rec_reads(mst, mwk, dm, may, ia, f"b {fname(db, c)} (cola)")
                        exits.append((ST_C, ST_C, frozenset([c]), frozenset([c])))
                continue
            if bt in ("bctr",) and not info[k][5]:
                if final:
                    res.leaf = False
                    res.indirect = True
                    exits.append((ST_C, ST_C, frozenset([-1]), frozenset([-1])))
                continue
            if bt in ("blr", "blrc"):
                if final:
                    exits.append((s3, s1, c3, c1))
                continue
            if bt is not None:
                continue
            if final and rd & ~dm & (M_ARGI | M_ARGF):
                rec_reads(rd & (M_ARGI | M_ARGF), 0, dm, may, ia, f"{m} {o}")
            if sp:
                if sp[0] == "stwu":
                    sps = frozenset(x + sp[1] for x in sps if x is not None)
                    if final:
                        res.frame = sp[1]
                elif sp[0] == "addsp":
                    sps = frozenset(x - sp[1] for x in sps if x is not None)
                elif sp[0] == "lwzsp":
                    sps = frozenset([0])
                elif sp[0] == "var":
                    sps = frozenset([None])
                elif sp[0] == "ld" and final:
                    for x in sps:
                        if x is not None and sp[1] - x >= 8:
                            res.stack.add(sp[1] - x)
                            res.why.setdefault(("pila", sp[1] - x), (ia, f"{m} {o}", True))
            dm |= wr
            may |= wr
            if wr & GPR(3):
                s3, c3 = ST_W, frozenset()
            if wr & FPR(1):
                s1, c1 = ST_W, frozenset()
        return (dm, s3, s1, c3, c1, sps, may)

    work = deque([0])
    visits = defaultdict(int)
    while work:
        b = work.popleft()
        visits[b] += 1
        if visits[b] > 60:
            continue
        st = run(b, False)
        for sb in succ.get(b, []):
            old = IN.get(sb)
            if old is None:
                new = st
            else:
                new = (old[0] & st[0], old[1] | st[1], old[2] | st[2], old[3] | st[3], old[4] | st[4], old[5] | st[5],
                       old[6] | st[6])
            if new != old:
                IN[sb] = new
                work.append(sb)
    for b in sorted(IN):
        run(b, True)
    for s3, s1, c3, c1 in exits:
        res.r3 |= s3
        res.f1 |= s1
        res.r3c |= c3
        res.f1c |= c1
    if not exits:
        res.notes.append("sin blr alcanzable (no retorna o bucle infinito)")
    res.wints -= res.ints
    res.wflts -= res.flts
    _stack.discard(a)
    memo[a] = res
    return res


def masks(ints, flts):
    m = 0
    for r in ints:
        m |= GPR(r)
    for r in flts:
        m |= FPR(r)
    return m


def record(res, r, ia, why, strong=True):
    if r < 32:
        if 3 <= r <= 10:
            (res.ints if strong else res.wints).add(r)
            if strong or ("r", r) not in res.why:
                if strong and ("r", r) in res.why and res.why[("r", r)][2]:
                    return
                res.why[("r", r)] = (ia, why, strong)
    else:
        n = r - 32
        if 1 <= n <= 8:
            (res.flts if strong else res.wflts).add(n)
            if strong or ("f", n) not in res.why:
                if strong and ("f", n) in res.why and res.why[("f", n)][2]:
                    return
                res.why[("f", n)] = (ia, why, strong)


def returns(db, a, reg="r3", _seen=None):
    """¿Escribe r3 (o f1) en todos los caminos hacia blr? → 'sí' / 'no' / 'a veces' / 'nunca'"""
    _seen = _seen or set()
    r = argregs(db, a)
    st, cs = (r.r3, r.r3c) if reg == "r3" else (r.f1, r.f1c)
    if st == 0:
        return "nunca"   # no retorna
    if st == ST_U:
        return "nunca"
    if st & ST_U:
        return "a veces"
    if st & ST_C:
        _seen.add(a)
        sub = []
        for c in cs:
            if c == -1:
                sub.append("?")
            elif c in _seen:
                continue
            else:
                sub.append(returns(db, c, reg, _seen))
        if all(x == "sí" for x in sub) and (st & ST_W or sub):
            return "sí"
        if st & ST_W:
            return "sí" if not sub or any(x == "sí" for x in sub) else "a veces"
        return "vía callee" if any(x in ("sí", "?") for x in sub) else "nunca"
    return "sí"


def caller_use(db, a, maxsteps=400):
    """Para cada llamada directa (bl) a `a`: ¿lee el llamador r3 / f1 antes de escribirlo? → recuentos.
    r3/f1: lecturas directas (instrucción) o por pasarlo a otro bl cuyo callee lo lee (fuerte); *_via: solo lo segundo."""
    out = {"llamadas": 0, "r3": 0, "f1": 0, "r3_via": 0, "f1_via": 0, "propaga": 0, "ej_r3": [], "ej_f1": []}
    for ca, k in db["callers"].get(a, []):
        f = db["funcs"][ca]
        out["llamadas"] += 1
        (u3, v3), (u1, v1), prop = scan_use(db, f, k + 1, maxsteps)
        for reg, u, v in (("r3", u3, v3), ("f1", u1, v1)):
            if u:
                out[reg] += 1
                if v:
                    out[reg + "_via"] += 1
                ej = f"{f['n']}@{u:08X}" + (f" (a {v})" if v else "")
                if len(out["ej_" + reg]) < 3 and ej not in out["ej_" + reg]:
                    out["ej_" + reg].append(ej)
        if prop:
            out["propaga"] += 1
    return out


def caller_sets(db, a, back=40):
    """Registros de argumento que cada llamador escribe en el tramo recto previo al `bl` → {reg: nº de llamadas}."""
    cnt = defaultdict(int)
    n = 0
    for ca, k in db["callers"].get(a, []):
        f = db["funcs"][ca]
        n += 1
        got = 0
        for j in range(k - 1, max(-1, k - 1 - back), -1):
            ia, w, m, o = f["i"][j]
            bt, _ = branch_info(ia, w)
            if bt is not None:
                break
            rd, wr, _ = decode(m, o)
            got |= wr
        for r in ARG_INT:
            if got & GPR(r):
                cnt[f"r{r}"] += 1
        for r in ARG_FLT:
            if got & FPR(r):
                cnt[f"f{r}"] += 1
    return n, cnt


def scan_use(db, f, k0, maxsteps):
    """Desde la instrucción k0 del llamador, ¿hay un camino que lea r3 / f1 sin escribirlo antes?
    → ((dir_r3, vía_r3), (dir_f1, vía_f1), propaga_a_blr)"""
    cache = db.setdefault("_cfgcache", {})
    if f["a"] not in cache:
        cache[f["a"]] = cfg(db, f)[2]
    info = cache[f["a"]]
    ins = f["i"]
    a0, a1 = f["a"], f["a"] + f["s"]
    res = {}
    prop = False
    for reg in (GPR(3), FPR(1)):
        res[reg] = (0, None)
        seen = set()
        todo = deque([k0])
        steps = 0
        while todo and not res[reg][0] and steps < maxsteps:
            k = todo.popleft()
            if k >= len(ins) or k in seen:
                continue
            seen.add(k)
            while k < len(ins):
                steps += 1
                bt, t, rd, wr, sp, jt = info[k]
                if bt in ("bl", "bcl"):
                    c = containing(db, t)
                    if c is None or db["funcs"][c]["n"] in SAVEREST:
                        k += 1
                        continue
                    sub = argregs(db, c)
                    rr = GPR(3) if sub.variadic else ((GPR(3) if 3 in sub.ints else 0) | (FPR(1) if 1 in sub.flts else 0))
                    if rr & reg:
                        res[reg] = (ins[k][0], f"bl {fname(db, c)}")
                    break
                if bt in ("bctrl", "blrl"):
                    break
                if bt in ("blr", "blrc"):
                    if reg == GPR(3):
                        prop = True
                    if bt == "blr":
                        break
                    k += 1
                    continue
                if bt in ("b", "bc"):
                    if t is not None and a0 <= t < a1:
                        todo.append((t - a0) // 4)
                    if bt == "b":
                        break      # salto (o cola: el valor pasa al callee)
                    k += 1
                    continue
                if bt == "bctr":
                    todo.extend((x - a0) // 4 for x in (jt or []))
                    break
                if rd & reg:
                    res[reg] = (ins[k][0], None)
                    break
                if wr & reg:
                    break
                k += 1
    return res[GPR(3)], res[FPR(1)], prop


def fmt_regs(ints, flts):
    s = []
    if ints:
        s.append(",".join(f"r{r}" for r in sorted(ints)))
    if flts:
        s.append(",".join(f"f{r}" for r in sorted(flts)))
    return " ".join(s) if s else "—"


def fmt_range(prefix, xs):
    xs = sorted(xs)
    if not xs:
        return "—"
    runs = []
    st = pv = xs[0]
    for x in xs[1:] + [None]:
        if x is not None and x == pv + 1:
            pv = x
            continue
        runs.append(f"{prefix}{st}" if st == pv else f"{prefix}{st}-{prefix}{pv}")
        if x is not None:
            st = pv = x
    return ",".join(runs)


# ----------------------------------------------------------------------------------------------------------------
# argregs
# ----------------------------------------------------------------------------------------------------------------
def cmd_argregs(db, args):
    for q in args.funcs:
        a = find_func(db, q)
        if a is None:
            print(f"## {q}: no encontrada en el asm\n")
            continue
        f = db["funcs"][a]
        r = argregs(db, a)
        cu = caller_use(db, a)
        print(f"## {f['n']} — 0x{a:08X}, 0x{f['s']:X} B, {where(db, a)} — C del port: {'sí' if has_c(db, a) else 'no (UNIMPL)'}")
        if f["s"] == 4 and f["i"][0][2] == "blr":
            print("- solo `blr`: sin argumentos, no devuelve nada\n")
            continue
        print(f"- enteros: {fmt_range('r', r.ints)}   floats: {fmt_range('f', r.flts)}"
              + ("   **variádica**" if r.variadic else ""))
        if r.wints or r.wflts:
            print(f"- dudosos (escritos solo en algunos caminos previos; suele ser un camino no realizable): "
                  f"{fmt_regs(r.wints, r.wflts)}")
        if r.stack:
            fr = f"marco 0x{r.frame:X}" if r.frame is not None else "sin marco"
            words = (max(r.stack) - 8) // 4 + 1
            print(f"- pila del llamador: +0x{min(r.stack):X}..+0x{max(r.stack):X} ({len(r.stack)} lecturas, ~{words} palabras; {fr})")
        else:
            print("- pila del llamador: no")
        n_i = max(r.ints) - 2 if r.ints else 0
        n_f = max(r.flts) if r.flts else 0
        n_s = ((max(r.stack) - 8) // 4 + 1) if r.stack else 0
        print(f"- nº de argumentos estimado: {n_i} enteros/punteros + {n_f} float" + (f" + ~{n_s} en pila" if n_s else "")
              + f" = {n_i + n_f + n_s}")
        ret3, ret1 = returns(db, a, "r3"), returns(db, a, "f1")
        print(f"- escribe r3 hacia blr: {ret3}; f1: {ret1}" + ("; hoja" if r.leaf else "")
              + ("; llamadas indirectas (sus argumentos no se cuentan)" if r.indirect else ""))
        if r.leaf and r.r3 == ST_U and 3 in r.ints:
            concl = ("devuelve su argumento" if cu["r3"] else "void (ningún llamador directo lee r3)" if cu["llamadas"]
                     else "devuelve su argumento o es void (sin llamadas directas que lo decidan)")
            print(f"- **hoja que no toca r3** → {concl}")
        if cu["llamadas"]:
            print(f"- llamadores directos: {cu['llamadas']}; leen r3 tras la llamada: {cu['r3']}"
                  + (f" ({cu['r3_via']} solo pasándolo a otra llamada)" if cu["r3_via"] else "")
                  + (f" ({', '.join(cu['ej_r3'])})" if cu["ej_r3"] else "")
                  + f"; leen f1: {cu['f1']}" + (f" ({', '.join(cu['ej_f1'])})" if cu["ej_f1"] else ""))
        else:
            print("- sin llamadas directas (bl) en el DOL: puntero a función, tabla o sin uso")
        for key in sorted(r.why, key=lambda x: (x[0], x[1])):
            ia, why, strong = r.why[key]
            lab = f"{key[0]}{key[1]}" if key[0] != "pila" else f"pila+0x{key[1]:X}"
            if key[0] == "pila" and len(r.stack) > 4 and key[1] not in (min(r.stack), max(r.stack)):
                continue
            print(f"    - {lab}: 0x{ia:08X} `{why}`" + ("" if strong else " (dudoso)"))
        for n in r.notes:
            print(f"- nota: {n}")
        print()


# ----------------------------------------------------------------------------------------------------------------
# frontier
# ----------------------------------------------------------------------------------------------------------------
# Bibliotecas que el port no porta (libc/compilador/depurador del host): cortan el recorrido y se listan aparte.
CUT_TU = ("MSL_C/", "Runtime.PPCEABI.H/", "TRK_MINNOW_DOLPHIN/", "(entry")
CUT_NAMES = {"OSReport", "OSPanic", "OSVReport", "__assert", "HSD_Panic", "printf", "sprintf", "vsprintf", "snprintf", "vprintf"}


def is_cut(db, a):
    if a < 0x800056C0:      # .init: arranque/TRK/memset/memcpy del runtime
        return True
    if fname(db, a) in CUT_NAMES:
        return True
    return where(db, a).startswith(CUT_TU)


def closure(db, root, max_depth=None, kinds=("bl", "b", "ref", "tabla"), cut=True, cutset=None):
    """Cierre de callees sin C del port (la raíz incluida). → {addr: (profundidad, vía)}; `cutset` recibe las
    funciones de biblioteca omitidas."""
    out = {root: (0, "raíz")}
    q = deque([root])
    while q:
        a = q.popleft()
        d = out[a][0]
        if max_depth is not None and d >= max_depth:
            continue
        for k, c in db["funcs"][a].get("e", []):
            if k not in kinds or c in out or c not in db["funcs"]:
                continue
            if has_c(db, c) or db["funcs"][c]["n"] in SAVEREST:
                continue
            if cut and is_cut(db, c):
                if cutset is not None:
                    cutset.add(c)
                continue
            out[c] = (d + 1, f"{k} desde {fname(db, a)}")
            q.append(c)
    return out


def read_tsv(path):
    rows = []
    for l in open(path).readlines()[1:]:
        p = l.rstrip("\n").split("\t")
        if len(p) >= 4:
            rows.append((int(p[3]), int(p[0], 16), p[1], int(p[2])))
    return rows


def cmd_frontier(db, args):
    kinds = ("bl", "b") if args.solo_llamadas else ("bl", "b", "ref", "tabla")
    roots = []   # (addr, nombre, llamadas, orden)
    src = ""
    if args.roots:
        for q in args.roots.split(","):
            a = find_func(db, q)
            if a is None:
                print(f"aviso: raíz {q} no encontrada", file=sys.stderr)
            else:
                roots.append((a, fname(db, a), None, None))
        src = "raíces dadas"
    else:
        rows = read_tsv(args.tsv)
        rows.sort(reverse=(args.orden == "reciente"))
        roots = [(a, n, c, o) for o, a, n, c in rows]
        src = f"{rel(args.tsv)} ({'más recientes primero' if args.orden == 'reciente' else 'por orden de primera llamada'})"
    L = []
    ported = []
    cls = []
    cuts = {}
    for a, n, c, o in roots:
        if a not in db["funcs"]:
            fa = containing(db, a)
            if fa is None:
                print(f"aviso: {n} 0x{a:08X} no está en el asm", file=sys.stderr)
                continue
            a = fa
        if has_c(db, a):
            ported.append((a, n, o))
            continue
        cut = set()
        cl = closure(db, a, args.max_depth, kinds, not args.todo, cut)
        cls.append((a, n, c, o, cl))
        cuts[a] = cut
    bytes_of = lambda s: sum(db["funcs"][x]["s"] for x in s)
    # lote sugerido
    union, taken, skipped = {}, [], []
    for a, n, c, o, cl in cls:
        if args.n is not None:
            if len(taken) >= args.n:
                break
        else:
            if bytes_of(union) >= args.objetivo:
                break
        inc = set(cl) - set(union)
        ib = bytes_of(inc)
        if args.n is None and taken and bytes_of(union) + ib > args.tope:
            skipped.append((a, n, o, ib))
            continue
        for x in cl:
            union.setdefault(x, cl[x])
        taken.append((a, n, o, ib))
        if args.n is None and ib > args.tope:
            skipped.append((a, n, o, -ib))
    L.append(f"<!-- RKO: generado por tools/callgraph.py frontier -->")
    L.append(f"# Frontera estática — {VER}\n")
    L.append(f"Origen: {src}; aristas: {', '.join(kinds)}" + (f"; profundidad ≤ {args.max_depth}" if args.max_depth else "")
             + f". {len(cls)} stubs sin C" + (f"; {len(ported)} ya tienen C (tsv desfasado)" if ported else "") + ".")
    if db.get("no_libs"):
        L.append("\n**Aviso: no hay librerías del port compiladas: todo cuenta como sin C.**")
    L.append("\n## Lote sugerido\n")
    tb = bytes_of(union)
    crit = f"los {args.n} primeros stubs" if args.n is not None else f"objetivo 0x{args.objetivo:X} B, tope 0x{args.tope:X} B"
    L.append(f"{len(taken)} stubs ({crit}) → **{len(union)} funciones, 0x{tb:X} B ({tb} B)**\n")
    L.append("Stubs: " + ", ".join(f"`{n}` (+0x{ib:X})" for a, n, o, ib in taken))
    big = [(n, -ib) for a, n, o, ib in skipped if ib < 0]
    sk = [(n, ib) for a, n, o, ib in skipped if ib >= 0]
    if big:
        L.append("\n**Pasa del tope él solo (trocear por profundidad o TU):** "
                 + ", ".join(f"`{n}` (0x{ib:X})" for n, ib in big))
    if sk:
        L.append("\nSaltados por pasar del tope (para otro tramo): " + ", ".join(f"`{n}` (+0x{ib:X})" for n, ib in sk))
    ucut = set().union(*(cuts[a] for a, n, o, ib in taken)) if taken else set()
    if ucut:
        L.append("\nOmitidas por ser biblioteca/runtime del host (no se portan; `--todo` las recorre): "
                 + ", ".join(sorted(fname(db, x) for x in ucut)))
    groups = defaultdict(list)
    for x in union:
        groups[where(db, x)].append(x)
    L.append("\n| TU / hueco | funciones | bytes | lista |\n|---|---|---|---|")
    for g in sorted(groups, key=lambda g: min(groups[g])):
        xs = sorted(groups[g])
        L.append(f"| {g} | {len(xs)} | 0x{bytes_of(xs):X} | "
                 + ", ".join(f"{fname(db, x)} (0x{db['funcs'][x]['s']:X})" for x in xs) + " |")
    L.append("\n## Resumen por stub\n")
    L.append("| # | orden | stub | llamadas | funciones del cierre | bytes | TU |\n|---|---|---|---|---|---|---|")
    for i, (a, n, c, o, cl) in enumerate(cls, 1):
        L.append(f"| {i} | {o if o is not None else '-'} | {fname(db, a)} | {c if c is not None else '-'} | {len(cl)} | "
                 f"0x{bytes_of(cl):X} | {where(db, a)} |")
    if ported:
        L.append("\nYa con C del port (el tsv es anterior): " + ", ".join(f"`{n}`" for a, n, o in ported))
    L.append("\n## Cierres\n")
    for i, (a, n, c, o, cl) in enumerate(cls, 1):
        L.append(f"### {i}. {fname(db, a)} — 0x{a:08X} (orden {o}, {c} llamadas): {len(cl)} funciones, 0x{bytes_of(cl):X} B\n")
        if cuts[a]:
            L.append("Omitidas (biblioteca/runtime): " + ", ".join(sorted(fname(db, x) for x in cuts[a])) + "\n")
        L.append("| función | dirección | tamaño | TU | prof. | vía |\n|---|---|---|---|---|---|")
        for x in sorted(cl):
            d, via = cl[x]
            L.append(f"| {fname(db, x)} | {x:08X} | 0x{db['funcs'][x]['s']:X} | {where(db, x)} | {d} | {via} |")
        L.append("")
    text = "\n".join(L) + "\n"
    if args.out:
        with open(args.out, "w") as fh:
            fh.write(text)
        print(f"frontera estática: {len(cls)} stubs, lote {len(union)} funciones 0x{tb:X} B → {args.out}")
    else:
        sys.stdout.write(text)


# ----------------------------------------------------------------------------------------------------------------
# protocheck
# ----------------------------------------------------------------------------------------------------------------
KW_TYPES = {"void", "char", "short", "int", "long", "float", "double", "signed", "unsigned", "_Bool", "const",
            "volatile", "register", "restrict", "__restrict", "struct", "union", "enum", "__int128", "_Complex",
            "__attribute__", "inline"}


def typedef_map(src, cflags):
    """typedef → ('float'|'int'|'int64'|'struct'|'ptr'|'void') a partir del preprocesado."""
    pp = subprocess.run(["gcc", "-E", "-P"] + cflags + [src], capture_output=True, text=True, cwd=ROOT).stdout
    tmap = {}
    n = len(pp)
    for m in re.finditer(r"\btypedef\b", pp):
        j = m.end()
        depth = 0
        k = j
        while k < n:
            ch = pp[k]
            if ch in "{(":
                depth += 1
            elif ch in "})":
                depth -= 1
            elif ch == ";" and depth == 0:
                break
            k += 1
        body = pp[j:k].strip()
        body = re.sub(r"__attribute__\s*\(\(.*?\)\)", "", body)
        if "{" in body:
            head = body.split("{", 1)[0].split()
            tail = body.rsplit("}", 1)[1]
            kind = "int" if head and head[0] == "enum" else "struct"
            for nm in re.findall(r"(\*?)\s*(\w+)", tail):
                tmap[nm[1]] = "ptr" if nm[0] else kind
            continue
        if "(" in body:   # typedef de puntero a función u otras formas: nombre dentro de (*nombre)
            mm = re.search(r"\(\s*\*\s*(\w+)\s*\)", body)
            if mm:
                tmap[mm.group(1)] = "ptr"
            continue
        for part in body.split(","):
            mm = re.match(r"^(.*?)(\**)\s*(\w+)\s*(\[.*\])?$", part.strip())
            if not mm:
                continue
            base, star, name = mm.group(1).strip(), mm.group(2), mm.group(3)
            if star or mm.group(4):
                tmap[name] = "ptr"
            else:
                tmap[name] = classify_base(base, tmap)
    return tmap


def classify_base(base, tmap):
    toks = [t for t in re.findall(r"\w+", base) if t not in ("const", "volatile", "register", "restrict",
                                                              "__restrict", "signed", "unsigned", "static", "extern")]
    if not toks:
        return "int"   # `unsigned` a secas
    if toks[0] in ("struct", "union"):
        return "struct"
    if toks[0] == "enum":
        return "int"
    if "float" in toks or "double" in toks:
        return "float"
    if toks.count("long") >= 2:
        return "int64"
    if toks == ["void"]:
        return "void"
    if len(toks) == 1 and toks[0] in tmap:
        t = toks[0]
        if re.search(r"64", t) and tmap[t] == "int":
            return "int64"   # s64/u64/int64_t: en el invitado son 64 bits (en x86-64, long)
        return tmap[t]
    if len(toks) == 1 and re.match(r"^[su]64$|^u?int64_t$", toks[0]):
        return "int64"
    return "int"


def param_class(p, tmap):
    p = re.sub(r"__attribute__\s*\(\(.*?\)\)", "", p).strip()
    if p == "...":
        return "..."
    if "*" in p or "[" in p or "(" in p:
        return "ptr"
    toks = [t for t in re.findall(r"\w+", p) if t not in ("const", "volatile", "register")]
    # quitar el nombre del parámetro (definiciones NF): el último token, si lo precede un tipo completo
    if toks and toks[0] in ("struct", "union", "enum"):
        toks = toks[:2]
    elif len(toks) >= 2 and toks[-1] not in KW_TYPES:
        toks = toks[:-1]
    return classify_base(" ".join(toks), tmap)


def split_params(s):
    out, depth, cur = [], 0, ""
    for ch in s:
        if ch == "(":
            depth += 1
        elif ch == ")":
            depth -= 1
        if ch == "," and depth == 0:
            out.append(cur.strip())
            cur = ""
        else:
            cur += ch
    if cur.strip():
        out.append(cur.strip())
    return out


RE_AUX = re.compile(r"^/\* (.+?):(\d+):(\w\w) \*/ (.*)$")


def parse_aux_line(decl):
    decl = re.sub(r"\s*/\*.*\*/\s*$", "", decl).strip()
    if not decl.endswith(");"):
        return None
    body = decl[:-1]
    # nombre = identificador antes del primer '(' de nivel 0 cuyo cierre es el final
    depth = 0
    end = len(body) - 1
    if body[end] != ")":
        return None
    for i in range(end, -1, -1):
        if body[i] == ")":
            depth += 1
        elif body[i] == "(":
            depth -= 1
            if depth == 0:
                start = i
                break
    else:
        return None
    params = body[start + 1:end]
    pre = body[:start].rstrip()
    m = re.match(r"^(.*?)(\w+)$", pre)
    if not m:
        return None
    ret, name = m.group(1).strip(), m.group(2)
    ret = re.sub(r"^(extern|static)\s+", "", ret).strip()
    ret = re.sub(r"\b(inline|__inline__|__inline)\b", "", ret).strip()
    return name, ret, params


def abi(ret, params, tmap):
    """→ dict: ints [r…], flts [f…], stack (bool), ret ('void'|'int'|'float'|'int64'|'struct'), var, kr"""
    rc = "ptr" if "*" in ret else classify_base(ret, tmap)
    if rc == "ptr":
        rc = "int"
    ps = split_params(params)
    r = {"ints": [], "flts": [], "stack": False, "ret": rc, "var": False, "kr": False, "n": 0}
    if not ps:
        r["kr"] = True
        return r
    if ps == ["void"]:
        return r
    gi, fi = 3, 1
    if rc == "struct":
        r["ints"].append(3)   # puntero oculto al resultado
        gi = 4
    for p in ps:
        c = param_class(p, tmap)
        if c == "...":
            r["var"] = True
            break
        r["n"] += 1
        if c == "float":
            if fi <= 8:
                r["flts"].append(fi)
                fi += 1
            else:
                r["stack"] = True
        elif c == "int64":
            if gi % 2 == 0:
                gi += 1
            if gi + 1 <= 10:
                r["ints"] += [gi, gi + 1]
                gi += 2
            else:
                r["stack"] = True
                gi = 11
        else:
            if gi <= 10:
                r["ints"].append(gi)
                gi += 1
            else:
                r["stack"] = True
    return r


def cmd_protocheck(db, args):
    src = args.file
    cflags = ["-x", "c", "-std=gnu11", "-DTARGET_PC", "-Iinclude", "-Iport/include", "-Ibuild/port-linux-gcc/gen"]
    tmpdir = os.path.join(ROOT, "build")
    aux = os.path.join(tmpdir, "callgraph.aux-info.txt")
    p = subprocess.run(["gcc"] + cflags + ["-fsyntax-only", "-w", "-aux-info", aux, src], capture_output=True, text=True,
                       cwd=ROOT)
    if p.returncode != 0 or not os.path.exists(aux):
        print("gcc falló:\n" + p.stderr[-3000:])
        return 1
    tmap = typedef_map(src, cflags)
    srcrel = os.path.normpath(os.path.relpath(os.path.join(ROOT, src) if not os.path.isabs(src) else src, ROOT))
    decls = defaultdict(list)   # addr -> [(origen, nombre, ret, params, tipo NC/NF)]
    for l in open(aux):
        m = RE_AUX.match(l.rstrip("\n"))
        if not m:
            continue
        path, line, kind, decl = m.group(1), m.group(2), m.group(3), m.group(4)
        pn = os.path.normpath(path)
        if not args.cabeceras and pn != srcrel:
            continue
        pr = parse_aux_line(decl)
        if not pr:
            continue
        name, ret, params = pr
        a = None
        for cand in (name, name[6:] if name.startswith("guest_") else None):
            if not cand:
                continue
            if cand in db["byname"]:
                a = db["byname"][cand]
            elif cand in db["c2addr"] and db["c2addr"][cand] in db["funcs"]:
                a = db["c2addr"][cand]
            elif cand in db["sym"] and db["sym"][cand][1] == "function" and db["sym"][cand][0] in db["funcs"]:
                a = db["sym"][cand][0]
            if a:
                break
        if a is None:
            continue
        decls[a].append((f"{pn}:{line}", name, ret, params, kind))
    srclines = open(os.path.join(ROOT, srcrel), errors="replace").read().split("\n")
    rows = []
    for a in sorted(decls):
        byproto = defaultdict(list)
        for org, name, ret, params, kind in decls[a]:
            byproto[(name, ret, re.sub(r"\s+", " ", params))].append(org + ("(def)" if kind[1] == "F" else ""))
        f = db["funcs"][a]
        r = argregs(db, a)
        cu = None
        for (name, ret, params), orgs in byproto.items():
            ab = abi(ret, params, tmap)
            probs, notes = [], []
            proto = f"{ret} {name}({params})"
            onlyblr = f["s"] == 4 and f["i"][0][2] == "blr"
            if ab["kr"]:
                notes.append("sin prototipo `()`: no se comprueban los argumentos")
            elif ab["var"]:
                notes.append("variádica en el prototipo")
            if not ab["kr"]:
                need_i, need_f = set(ab["ints"]), set(ab["flts"])
                miss_i = sorted(r.ints - need_i) if not ab["var"] else sorted(x for x in r.ints - need_i
                                                                               if x < min(r.ints - need_i, default=99))
                miss_f = sorted(r.flts - need_f) if not ab["var"] else []
                if miss_i or miss_f:
                    ws = []
                    for x in miss_i:
                        ia, why, _ = r.why[("r", x)]
                        ws.append(f"r{x} (0x{ia:08X} `{why}`)")
                    for x in miss_f:
                        ia, why, _ = r.why[("f", x)]
                        ws.append(f"f{x} (0x{ia:08X} `{why}`)")
                    probs.append("FALTA ARG: el asm lee " + "; ".join(ws))
                wmiss_i = sorted(r.wints - need_i) if not ab["var"] else []
                wmiss_f = sorted(r.wflts - need_f) if not ab["var"] else []
                if wmiss_i or wmiss_f:
                    ws = []
                    for k_, x in [("r", x) for x in wmiss_i] + [("f", x) for x in wmiss_f]:
                        ia, why, _ = r.why[(k_, x)]
                        ws.append(f"{k_}{x} (0x{ia:08X} `{why}`)")
                    notes.append("¿falta arg? dudoso (escrito en algunos caminos previos): " + "; ".join(ws))
                if r.stack and not ab["stack"] and not ab["var"]:
                    probs.append(f"FALTA ARG: el asm lee la pila del llamador (+0x{min(r.stack):X}..+0x{max(r.stack):X})")
                if not ab["var"]:
                    top_i = max(r.ints | r.wints) if r.ints | r.wints else 2
                    top_f = max(r.flts | r.wflts) if r.flts | r.wflts else 0
                    extra_i = sorted(x for x in need_i if x > top_i)
                    extra_f = sorted(x for x in need_f if x > top_f)
                    mid_i = sorted(x for x in need_i if x < top_i and x not in r.ints)
                    if (extra_i or extra_f) and not r.indirect:
                        ncall, cs = caller_sets(db, a)
                        ev = ""
                        if ncall:
                            ss = [f"{x} {cs.get(x, 0)}/{ncall}" for x in
                                  [f"r{i}" for i in extra_i] + [f"f{i}" for i in extra_f]]
                            ev = " — los llamadores lo escriben antes del bl: " + ", ".join(ss)
                        probs.append("SOBRA ARG (leve): el callee nunca lee " + fmt_regs(extra_i, extra_f) + ev)
                    elif extra_i or extra_f:
                        notes.append("pasa " + fmt_regs(extra_i, extra_f) + " que no se leen (hay llamadas indirectas)")
                    if mid_i:
                        notes.append("parámetros sin usar: " + fmt_regs(mid_i, []))
            # retorno
            if cu is None:
                cu = caller_use(db, a)
            ret3 = returns(db, a, "r3")
            ret1 = returns(db, a, "f1")
            passes_arg = r.leaf and r.r3 == ST_U and 3 in r.ints
            if ab["ret"] == "void":
                if cu["r3"]:
                    extra = " — hoja que no toca r3: **devuelve su argumento**" if passes_arg else ""
                    if cu["r3"] == cu["r3_via"]:
                        extra += " [solo pasándolo a otra llamada: comprobar]"
                    probs.append(f"RETORNO: void pero {cu['r3']}/{cu['llamadas']} llamadores leen r3 tras la llamada "
                                 f"({', '.join(cu['ej_r3'])}){extra}")
                if cu["f1"]:
                    probs.append(f"RETORNO: void pero {cu['f1']}/{cu['llamadas']} llamadores leen f1 tras la llamada "
                                 f"({', '.join(cu['ej_f1'])})"
                                 + (" [solo pasándolo a otra llamada: comprobar]" if cu["f1"] == cu["f1_via"] else ""))
            elif ab["ret"] == "float":
                if ret1 in ("nunca",) and not onlyblr:
                    probs.append(f"RETORNO: devuelve float pero el callee no escribe f1 (r3: {ret3})")
                elif ret1 == "a veces":
                    notes.append("f1 no se escribe en todos los caminos")
                if cu["r3"] and not cu["f1"]:
                    probs.append(f"RETORNO: devuelve float pero los llamadores leen r3, no f1 ({', '.join(cu['ej_r3'])})")
            elif ab["ret"] in ("int", "int64", "struct"):
                if ab["ret"] == "int":
                    if passes_arg:
                        notes.append("devuelve su argumento (hoja que no toca r3)")
                    elif ret3 == "nunca":
                        probs.append(f"RETORNO: devuelve valor pero el callee no escribe r3 (f1: {ret1})"
                                     + (f"; y {cu['r3']} llamadores lo leen" if cu["r3"] else ""))
                    elif ret3 == "a veces" and 3 not in r.ints:
                        notes.append("r3 no se escribe en todos los caminos")
                    if cu["f1"] and not cu["r3"]:
                        probs.append(f"RETORNO: devuelve entero pero los llamadores leen f1 ({', '.join(cu['ej_f1'])})")
                if cu["llamadas"] and not cu["r3"] and not cu["propaga"] and ab["ret"] == "int":
                    notes.append(f"ningún llamador directo ({cu['llamadas']}) lee r3")
            if probs and srcrel in " ".join(orgs):
                decl_lines = {int(o_.split(":")[1].rstrip("(def)")) for o_ in orgs if o_.startswith(srcrel + ":")}
                rx = re.compile(r"\b" + re.escape(name) + r"\s*\(")
                rdecl = re.compile(r"^\s*(?:extern\s+|static\s+)?(?!return\b)[A-Za-z_][\w\s\*]*[\s\*]" + re.escape(name)
                                   + r"\s*\([^;{]*\)\s*;")
                calls = [i + 1 for i, l_ in enumerate(srclines) if rx.search(l_) and i + 1 not in decl_lines
                         and not rdecl.match(l_) and not l_.lstrip().startswith(("bl ", "b ", "/*", "*", "//"))]
                if not calls:
                    notes.append("no se llama en el fichero (¿solo se toma su dirección?): el prototipo no afecta a llamadas")
            rows.append((a, f["n"], proto, orgs, probs, notes, r))
    nprob = sum(1 for x in rows if x[4])
    print(f"<!-- RKO: generado por tools/callgraph.py protocheck -->")
    print(f"# protocheck {srcrel}: {len(rows)} prototipos de funciones del DOL, {nprob} con problemas\n")
    for a, n, proto, orgs, probs, notes, r in rows:
        if not probs and not args.all:
            continue
        st = "OK" if not probs else probs[0].split(":")[0]
        c = "C" if has_c(db, a) else "UNIMPL"
        print(f"## {n} (0x{a:08X}, {c}) — {st}")
        print(f"- prototipo: `{proto}` — {', '.join(orgs[:4])}" + (f" (+{len(orgs) - 4})" if len(orgs) > 4 else ""))
        print(f"- asm: enteros {fmt_range('r', r.ints)}, floats {fmt_range('f', r.flts)}"
              + (f" (dudosos {fmt_regs(r.wints, r.wflts)})" if r.wints or r.wflts else "")
              + (f" + pila +0x{min(r.stack):X}..+0x{max(r.stack):X}" if r.stack else "")
              + f"; r3 {returns(db, a, 'r3')}, f1 {returns(db, a, 'f1')}" + ("; hoja" if r.leaf else ""))
        for p_ in probs:
            print(f"- **{p_}**")
        for n_ in notes:
            print(f"- {n_}")
        print()
    return 0


# ----------------------------------------------------------------------------------------------------------------
def main():
    ap = argparse.ArgumentParser(description="Grafo de llamadas estático sobre el asm del DOL (dtk).")
    sp = ap.add_subparsers(dest="cmd", required=True)
    p = sp.add_parser("frontier", help="frontera estática: cierres de callees sin C de los stubs alcanzados")
    p.add_argument("--tsv", default=os.path.join(ROOT, f"build/frontier-{VER}.tsv"))
    p.add_argument("--roots", help="raíces separadas por comas (nombres o direcciones) en vez del tsv")
    p.add_argument("--max-depth", type=int)
    p.add_argument("--orden", choices=("reciente", "llamadas"), default="reciente",
                   help="reciente: últimos stubs llamados primero (lo más cercano a la parada); llamadas: orden de 1.ª llamada")
    p.add_argument("-n", type=int, help="lote = los N primeros stubs")
    p.add_argument("--objetivo", type=lambda x: int(x, 0), default=0x3000, help="bytes objetivo del lote (0x3000)")
    p.add_argument("--tope", type=lambda x: int(x, 0), default=0x4000, help="bytes máximos del lote (0x4000)")
    p.add_argument("--solo-llamadas", action="store_true", help="solo bl y saltos de cola (sin punteros ni tablas)")
    p.add_argument("--todo", action="store_true", help="no cortar en MSL_C/Runtime/TRK/.init/OSReport/OSPanic")
    p.add_argument("--out")
    p = sp.add_parser("argregs", help="registros de argumento, pila y retorno de funciones")
    p.add_argument("funcs", nargs="+")
    p = sp.add_parser("protocheck", help="compara prototipos del port con argregs del asm")
    p.add_argument("file")
    p.add_argument("--all", action="store_true", help="mostrar también los OK")
    p.add_argument("--cabeceras", action="store_true", help="incluir declaraciones de cabeceras, no solo del fichero")
    args = ap.parse_args()
    db = load_db()
    if args.cmd == "frontier":
        return cmd_frontier(db, args)
    if args.cmd == "argregs":
        return cmd_argregs(db, args)
    if args.cmd == "protocheck":
        return cmd_protocheck(db, args)


if __name__ == "__main__":
    sys.exit(main() or 0)
