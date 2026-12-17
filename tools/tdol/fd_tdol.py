#!/usr/bin/env python3
# RKO (12/11/26 21:32) — T7.22 (A): conversor del log de Dolphin con el gancho @fd (tools/tdol/fd.hooks, formato FD1 v1) al MISMO TSV que
# SCON4_FRAMEDATA (port/src/os/framedata.c; columnas en tools/framedata/README.md), con dos columnas más al final:
#   ancla  el índice k de la última «ANCLA k f=F» disparada al tomar la fila (−1 = antes de la primera: la implícita, F = 0)
#   rel    frame − F (la fila del propio frame del ancla sale con rel = −1: se toma al empezar el frame F, después de evaluar el
#          ancla; es el mismo convenio en los dos lados: tools/verify/l2_combate.py)
# El formateo es el de framedata.c línea a línea (mismos %d/%x/%u/%.2f, temporizadores en 1/256 de frame, «-» y «/n»): con el
# mismo estado, la fila sale igual byte a byte que la del port. Las columnas que el gancho no saca (cajas y esferas sin
# =cajas/=esferas) salen con «-» y lo dice la línea «# fd_tdol: sin extraer: …» de la cabecera.
# El nombre corto sale de la tabla de 0x80208800 del main.dol de la versión (orig/V/sys/main.dol, solo lectura), como vd_nombre.
#
# Uso:
#   fd_tdol.py [--version G4NJDA|SG4JDA] [--dol main.dol] LOG [-o SALIDA.tsv] [--estricto]
#        LOG = run/osreport.log de tools/oracle/tdol_anclado.sh (o el dolphin.log entero; vale cualquier texto con las líneas FD1*)
#   fd_tdol.py --port PORT.fd.tsv --anclas PORT.err [-o SALIDA.tsv]
#        añade ancla/rel al TSV del port con las líneas «ANCLA k f=F» de su stderr (misma regla: última con F ≤ frame + 1)
# Avisa (stderr) de las líneas FD1 rotas o truncadas (el log de Dolphin corta las líneas largas) y de luchadores sin cerrar;
# con --estricto, sale con 1 si hay alguna. Códigos: 0 bien, 1 líneas rotas (--estricto), 2 uso.
import argparse
import math
import re
import struct
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
VD_NAMES = 0x80208800
# las 45 palabras de FD1L tras frame, escena y hueco: la misma lista que FD1L_CAMPOS de tools/hookpatch.py (test_fd.py lo comprueba)
FD1L_NOMBRES = ["pj", "cpu", "vmax", "dano_acum", "ult_dano", "guardia", "gmax", "chakra", "pedida", "curso", "defecto", "mov",
                "fa", "vel", "anim", "x", "y", "z", "suelo", "ang", "w3bc", "w3c0", "f0", "f128", "f12c", "f130", "f138", "f140",
                "f148", "f87c", "g_espera", "g_dur", "g_fin", "w15c", "g_num", "g_dano", "g_aturd", "g_guardia", "g_ang", "g_dir",
                "w950", "golpe_recib", "hitstun", "blockstun", "suelo_espera"]
N_FD1 = {"FD1L": 3 + len(FD1L_NOMBRES), "FD1C": 11, "FD1E": 12, "FD1N": 6}
CABECERA = ("frame\tescena\thueco\tpj\tnombre\tcpu\tvida\tvmax\tult_dano\tguardia\tgmax\tchakra\tpedida\tcurso\tdefecto"
            "\tmov\tfa\tvel\tanim\tx\ty\tz\tsuelo\tang\tent\tent_nueva\tf0\tf128\tf12c\tf130\tf138\tf140\tf148"
            "\tf87c\tlibre\tg_espera\tg_dur\tg_fin\tg_activo\tg_nuevo\tg_num\tg_dano\tg_aturd\tg_guardia\tg_ang"
            "\tg_dir\tn_recib\tgolpe_recib\thitstun\tblockstun\tsuelo_espera\tguard12c\tguard87c\tcajas\tesferas")
RE_FD = re.compile(r"(FD1[LCEN])((?: [0-9a-f]{1,8})*) *\r?$")
RE_ANCLA = re.compile(r"ANCLA (\d+) f=(\d+) escena=(-?\d+) modo=(-?\d+)\s*$")


def s32(v): v &= 0xFFFFFFFF; return v - (1 << 32) if v >> 31 else v
def f32(bits): return struct.unpack(">f", struct.pack(">I", bits & 0xFFFFFFFF))[0]
def a_f32(x):
    """redondeo a float (lo que hace el C con float · float); lo que no cabe, a ±infinito (struct solo falla si se desborda)"""
    try: return struct.unpack(">f", struct.pack(">f", x))[0]
    except OverflowError: return math.copysign(math.inf, x)


def fmt2(x):
    """printf("%.2f", (double)float) de glibc (correctamente redondeado, como el % de Python), con nan/inf como glibc"""
    if math.isnan(x): return "-nan" if math.copysign(1.0, x) < 0 else "nan"
    if math.isinf(x): return "-inf" if x < 0 else "inf"
    return "%.2f" % x


def ticks(t):
    """fd_ticks: 1/256 de frame → frames; −1 tal cual"""
    t = s32(t)
    if t == -1: return "-1"
    if (t & 0xFF) == 0: return str(int(t / 256))
    return "%.2f" % (t / 256.0)


def vec(v): return ",".join(fmt2(f32(b)) for b in v)


# ---------- nombres (vd_nombre) ----------
def nombres_dol(path):
    """→ función pj → nombre corto como lo escribe el TSV, leyendo el main.dol (las secciones con datos; .bss no)"""
    d = Path(path).read_bytes()
    off = struct.unpack_from(">18I", d, 0); addr = struct.unpack_from(">18I", d, 0x48); size = struct.unpack_from(">18I", d, 0x90)

    def byte(a):
        for i in range(18):
            if size[i] and addr[i] <= a < addr[i] + size[i]: return d[off[i] + a - addr[i]]
        return None

    def u32(a):
        b = [byte(a + k) for k in range(4)]
        return None if None in b else int.from_bytes(bytes(b), "big")

    cache = {}

    def nombre(pj):
        if pj in cache: return cache[pj]
        s = u32(VD_NAMES + 4 * pj) if 0 <= pj < 42 else 0
        if s is None or not 0x80000000 <= s < 0x81800000:
            r = "?"
        else:
            r = ""
            for k in range(8):
                ch = byte(s + k)
                if ch is None:
                    r = "?" if k == 0 else r   # fuera del DOL (no debería pasar): lo que se pudo leer
                    break
                if ch == 0: break
                r += chr(ch) if 0x20 < ch < 0x7F else "?"
        cache[pj] = r
        return r
    return nombre


# ---------- una fila (fd_row) ----------
def fila(L, cajas, esferas, nodos, nombre, sin_cajas, sin_esferas):
    """L: dict con frame, escena, hueco y las 45 palabras; cajas/esferas: listas de FD1C/FD1E; nodos: FD1N o None"""
    g = L.get
    f12c, f87c, f148 = g("f12c"), g("f87c"), g("f148")
    pj = s32(g("pj"))
    o = ["%u" % (g("frame") & 0xFFFFFFFF), "%d" % s32(g("escena")), "%d" % s32(g("hueco")), "%d" % pj, nombre(pj)]
    o += ["%d" % s32(v) for v in (g("cpu"), g("vmax") - g("dano_acum"), g("vmax"), g("ult_dano"), g("guardia"), g("gmax"),
                                    g("chakra"))]
    o += ["%d" % s32(g(k)) for k in ("pedida", "curso", "defecto", "mov")]
    o.append(ticks(g("fa")))
    o += ["%d" % s32(g("vel")), fmt2(a_f32(f32(g("anim")) * 60.0))]
    o += [fmt2(f32(g(k))) for k in ("x", "y", "z", "suelo")] + ["%d" % s32(g("ang"))]
    o += ["%x" % (g("w3bc") & 0xFFFF), "%x" % (g("w3c0") >> 16)]
    o += ["%x" % g(k) for k in ("f0", "f128", "f12c", "f130", "f138", "f140", "f148", "f87c")]
    o.append("%u" % ((f12c >> 28) & 1))
    o += [ticks(g(k)) for k in ("g_espera", "g_dur", "g_fin")]
    o += ["%u" % (1 if g("w15c") != 0xFFFFFFFF else 0), "%u" % ((f148 >> 11) & 1)]
    o += ["%d" % s32(g(k)) for k in ("g_num", "g_dano", "g_aturd", "g_guardia", "g_ang", "g_dir")]
    o += ["%u" % (g("w950") & 0x1F), "%d" % s32(g("golpe_recib"))]
    o += ["%d" % s32(g(k)) for k in ("hitstun", "blockstun", "suelo_espera")]
    o += ["%u" % (f12c & 3), "%u" % ((f87c >> 4) & 1)]
    # cajas (fd_hitboxes)
    cn = nodos[1] if nodos else 0xFFFFFFFF
    if sin_cajas or cn == 0xFFFFFFFF or cn == 0 or not cajas:
        o.append("-")
    else:
        o.append("|".join("%d:%x:%d:%s:%s:%s" % (c[1], c[2], s32(c[3]), fmt2(f32(c[4])), vec(c[5:8]), vec(c[8:11]))
                          for c in cajas))
    # esferas (fd_hurt)
    en = nodos[3] if nodos else 0xFFFFFFFF
    if sin_esferas or en == 0xFFFFFFFF or en == 0:
        o.append("-")
    else:
        t = "|".join("%d:%x:%d:%s%s:%s%s" % (e[1], e[2], s32(e[3]), fmt2(f32(e[4])), "*" if e[2] & 0x10000 else "",
                                            vec(e[6:9]), (":" + vec(e[9:12])) if e[5] else "") for e in esferas)
        o.append((t or "-") + "/%d" % nodos[5])
    return "\t".join(o)


def ancla_de(anclas, frame):
    """(k, F) de la última ancla con F ≤ frame + 1 (las anclas en orden de disparo); (−1, 0) si ninguna"""
    k, F = -1, 0
    for kk, FF in anclas:
        if FF <= frame + 1: k, F = kk, FF
        else: break
    return k, F


# ---------- el log de Dolphin ----------
def convertir(lineas, nombre, out, avisos):
    """lineas: texto del log; escribe el TSV en out (sin cabecera); devuelve (filas, anclas, sin_cajas, sin_esferas)"""
    anclas, rows, cur = [], [], None
    vistos = {"FD1C": 0, "FD1E": 0, "FD1N": 0}
    n_rotas = 0

    def cerrar(motivo=None):
        nonlocal cur
        if cur is None: return
        if motivo: avisos.append(f"frame {cur['L']['frame']} hueco {cur['L']['hueco']}: {motivo}")
        rows.append(cur); cur = None

    for nl, ln in enumerate(lineas, 1):
        ln = ln.rstrip("\n").rstrip("\r")
        txt = ln.split("]: ", 1)[1] if "]: " in ln else ln
        m = RE_ANCLA.search(txt)
        if m:
            anclas.append((int(m.group(1)), int(m.group(2))))
            continue
        if "FD1" not in txt: continue
        m = RE_FD.search(txt)
        w = m.group(2).split() if m else None
        if not m or len(w) != N_FD1[m.group(1)]:
            n_rotas += 1
            if n_rotas <= 5: avisos.append(f"línea {nl}: FD1 rota o truncada ({len(txt)} caracteres): {txt[:80]}…")
            if m and m.group(1) == "FD1L": cerrar()
            continue
        tag, v = m.group(1), [int(x, 16) for x in w]
        if tag == "FD1L":
            cerrar()
            L = dict(zip(["frame", "escena", "hueco"] + FD1L_NOMBRES, v))
            cur = {"L": L, "C": [], "E": [], "N": None, "anc": anclas[-1] if anclas else (-1, 0)}
            continue
        vistos[tag] += 1
        if cur is None or v[0] != cur["L"]["hueco"]:
            n_rotas += 1
            if n_rotas <= 5: avisos.append(f"línea {nl}: {tag} sin su FD1L (hueco {v[0]})")
            continue
        if tag == "FD1C": cur["C"].append(v)
        elif tag == "FD1E": cur["E"].append(v)
        else:
            cur["N"] = v
            if v[1] != 0xFFFFFFFF and v[2] != len(cur["C"]): avisos.append(f"frame {cur['L']['frame']}: FD1N con {v[2]} cajas y llegaron {len(cur['C'])}")
            if v[3] != 0xFFFFFFFF and v[4] != len(cur["E"]): avisos.append(f"frame {cur['L']['frame']}: FD1N con {v[4]} esferas y llegaron {len(cur['E'])}")
            cerrar()
    cerrar()
    if n_rotas > 5: avisos.append(f"… {n_rotas} líneas FD1 rotas en total")
    # lo extraído: si hay FD1N, su nodo −1 dice qué parte no se sacó; sin FD1N, ninguna de las dos
    ns = [r["N"] for r in rows if r["N"]]
    sin_cajas = not ns or all(n[1] == 0xFFFFFFFF for n in ns)
    sin_esferas = not ns or all(n[3] == 0xFFFFFFFF for n in ns)
    if ns and any(r["N"] is None for r in rows):
        # con geometría, un luchador sin FD1N está incompleto (lo normal: el último, si Dolphin para a mitad de frame): fuera
        sin_n = [r for r in rows if r["N"] is None]
        rows = [r for r in rows if r["N"] is not None]
        ult = sin_n[-1]["L"]
        avisos.append(f"{len(sin_n)} luchador(es) sin FD1N descartados (incompletos; el último: frame {ult['frame']} hueco {ult['hueco']})")
    for r in rows:
        L = r["L"]
        k, F = ancla_de(anclas, L["frame"])
        if (k, F) != r["anc"]:   # el orden del log (ANCLA antes de las FD1 del mismo frame) y la regla tienen que coincidir
            avisos.append(f"frame {L['frame']}: el ancla por orden del log ({r['anc']}) no es la de la regla F ≤ frame + 1 ({k}, {F})")
        out.write(fila(L, r["C"], r["E"], r["N"], nombre, sin_cajas, sin_esferas) + f"\t{k}\t{s32(L['frame'] - F)}\n")
    return len(rows), anclas, sin_cajas, sin_esferas, n_rotas


def main():
    ap = argparse.ArgumentParser(description="log de Dolphin con @fd → TSV de SCON4_FRAMEDATA (+ ancla, rel)")
    ap.add_argument("log", nargs="?")
    ap.add_argument("--version", default="G4NJDA", choices=("G4NJDA", "SG4JDA"))
    ap.add_argument("--dol", help="main.dol para los nombres (por defecto orig/VERSION/sys/main.dol)")
    ap.add_argument("-o", "--out")
    ap.add_argument("--estricto", action="store_true")
    ap.add_argument("--port", help="TSV de SCON4_FRAMEDATA del port: le añade ancla/rel")
    ap.add_argument("--anclas", help="con --port: el stderr del port (líneas ANCLA k f=F)")
    a = ap.parse_args()
    out = open(a.out, "w") if a.out else sys.stdout
    avisos = []
    if a.port:
        if not a.anclas: ap.error("--port necesita --anclas (el stderr del port)")
        anclas = []
        for ln in open(a.anclas, errors="replace"):
            m = RE_ANCLA.search(ln.rstrip("\n"))
            if m: anclas.append((int(m.group(1)), int(m.group(2))))
        n = 0
        for ln in open(a.port, errors="replace"):
            if ln.startswith("#"): out.write(ln); continue
            ln = ln.rstrip("\n")
            if ln.startswith("frame\t"): out.write(ln + "\tancla\trel\n"); continue
            fr = int(ln.split("\t", 1)[0])
            k, F = ancla_de(anclas, fr)
            out.write(f"{ln}\t{k}\t{fr - F}\n"); n += 1
        print(f"fd_tdol: {n} filas del port, {len(anclas)} anclas → {a.out or 'stdout'}", file=sys.stderr)
        return 0
    if not a.log: ap.error("falta LOG")
    nombre = nombres_dol(a.dol or ROOT / "orig" / a.version / "sys" / "main.dol")
    import io
    cuerpo = io.StringIO()
    with open(a.log, errors="replace") as f:
        n, anclas, sc, se, rotas = convertir(f, nombre, cuerpo, avisos)
    out.write(f"# RKO — fd_tdol.py (T7.22): el TSV de SCON4_FRAMEDATA sacado del log de Dolphin con @fd (FD1 v1), {a.version}; "
              f"columnas en tools/framedata/README.md + ancla, rel\n")
    sin = [c for c, s in (("cajas", sc), ("esferas", se)) if s]
    out.write(f"# fd_tdol: sin extraer: {' '.join(sin) if sin else '(nada)'}\n")
    out.write(CABECERA + "\tancla\trel\n")
    out.write(cuerpo.getvalue())
    for x in avisos[:20]: print(f"fd_tdol: aviso: {x}", file=sys.stderr)
    if len(avisos) > 20: print(f"fd_tdol: … {len(avisos)} avisos", file=sys.stderr)
    print(f"fd_tdol: {n} filas, {len(anclas)} anclas, {rotas} líneas FD1 rotas, sin extraer: {sin or '-'} → {a.out or 'stdout'}",
          file=sys.stderr)
    return 1 if a.estricto and avisos else 0


if __name__ == "__main__":
    sys.exit(main())
