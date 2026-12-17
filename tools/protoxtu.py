#!/usr/bin/env python3
# RKO (10/10/26 08:03) — T5.58: comprobador de prototipos ENTRE TU del port (protoxtu).
# RKO (10/10/26 09:21) — T5.58 (revisión): --check falla si gcc falla en alguna TU (antes sus declaraciones desaparecían
# sin más); el valor de una llamada en la condición de un `for` cuenta como usado; struct por valor de otro tipo y
# declaración K&R `()` llamada desde el código del port suben de gravedad; aviso de líneas de -aux-info que no se entienden.
# `callgraph.py protocheck` compara cada prototipo con los registros que lee el asm, pero no compara tipos entre TU, y en
# el port cada TU declara a mano (en su #else) los prototipos de lo que llama: un desajuste con la definición solo se ve
# en ejecución o por casualidad del compilador (fn_800148DC void usada como int en T5.55; fn_80034808 con el 4.º
# argumento distinto entre TU; stats_update_total_special_jutsu_kos con una dirección de consola donde la definición
# espera un puntero, T5.58).
#
# Qué hace: preprocesa cada .c del port en modo port (los -D/-I de port/CMakeLists.txt por directorio) y saca todas las
# declaraciones y definiciones con `gcc -fsyntax-only -aux-info`; resuelve los typedef del preprocesado y clasifica el
# retorno y cada argumento por clase de ABI x86-64: void, entero de ≤32 bits (con su ancho), entero de 64, f32, f64,
# puntero (también arrays y funciones, que decaen) y struct por valor. Agrupa las funciones externas por nombre (el de
# después del preprocesado: gnames.h y los #define de nombres mangled ya aplicados) y compara cada declaración con la
# definición C; si la función solo existe como stub del DOL (gen/fntable.c), compara las declaraciones entre sí
# («latentes»: fallarán en cuanto se porte la función). Las ramas __MWERKS__ no se ven (el preprocesado es el del port).
# Se ignoran: el signo, los typedef equivalentes, el tipo apuntado, las funciones static y las cabeceras del sistema.
# Filtros (falsos positivos vistos en T5.58): una declaración que el C del port no llama (en el preprocesado del port,
# sin contar sus propias líneas) no puede fallar y no sale; si solo se toma su dirección (GFN/GFNU de métodos de HSD,
# callbacks) queda en INFO; un retorno distinto en llamadas que no usan el valor (sentencia suelta, `(void)`) también.
# Latentes: sin definición, la referencia es la firma más repetida; si el asm (callgraph argregs) dice cuántos registros
# lee y solo algunas firmas cuadran, manda la que cuadra («ref asm»); si no, se da la peor de las dos direcciones.
#
# Gravedad (llamador = la declaración; llamado = la definición):
#   ALTA   el llamado lee basura o cambia la asignación de registros: definición void y el llamador usa el valor;
#          retorno o argumento float frente a entero/puntero; f32 frente a f64; la definición espera un puntero y el
#          llamador pasa un entero de ≤32 bits (los 32 bits altos del registro, regla de T5.28) o devuelve un entero
#          que el llamador lee como puntero; entero de 64 frente a 32 en el lado que lee 64; struct por valor frente a
#          escalar; struct por valor de otro tipo (el reparto en registros depende del layout: GXColor va en un registro
#          entero y un struct de floats en xmm); el llamador pasa menos argumentos de los que lee la definición; K&R
#          `()` en el llamador con argumentos float en la definición (viajan como double); variádica frente a fija.
#   MEDIA  puntero que el otro lado lee como entero de 32 (argumento del llamador o retorno de la definición): se
#          trunca, lo que va bien con direcciones de consola (mapeo en identidad) y no con punteros del host; retorno
#          más estrecho en la definición que en la declaración; puntero frente a entero de 64; declaración K&R `()`
#          llamada desde el código del port (GCC no comprueba ni el número ni el tipo de los argumentos).
#   BAJA   solo ancho de entero (s16 frente a s32…); el llamador pasa argumentos de más; definición con valor que el
#          llamador declara void (se descarta).
#   INFO   declaración K&R `()` de la que el port solo toma la dirección; lo filtrado (ver «Filtros» arriba).
#
# Uso: tools/protoxtu.py [-j N] [--tests] [--func NOMBRE…] [--min ALTA|MEDIA|BAJA|INFO] [--asm] [--json F]
#                        [--work DIR] [--check] [--no-latentes] [--no-asm-ref]
#   -j N        procesos de gcc en paralelo (tope 3; siempre con nice 10). Todo el árbol: unos 4 s.
#   --tests     incluye port/tests/*.c (sus prototipos de funciones del juego; sus definiciones y main no cuentan)
#   --min       gravedad mínima que se lista (BAJA por defecto; INFO enseña también lo filtrado)
#   --asm       añade a cada hallazgo los registros que lee el asm (callgraph.py argregs) para decidir quién tiene razón
#   --check     sale con 1 si hay hallazgos ALTA o MEDIA contra una definición C, o si gcc falla en alguna TU (sus
#               declaraciones no se habrían comparado)
#   --no-asm-ref  no usa el asm para elegir la referencia de los latentes
# Temporales: build/protoxtu/ (o --work). Solo lectura sobre src/ y port/.
import argparse
import json
import os
import re
import subprocess
import sys
from collections import Counter, defaultdict, deque
from concurrent.futures import ThreadPoolExecutor

ROOT = os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), ".."))
GEN = "build/port-linux-gcc/gen"
WORK = "build/protoxtu"
SEVS = ["ALTA", "MEDIA", "BAJA", "INFO"]
DEFINES = ["-std=gnu11", "-DTARGET_PC", "-DNDEBUG"]


def includes_for(rel):
    """Mismo orden de -I que port/CMakeLists.txt para cada librería."""
    # RKO (22/10/26 21:40) — T7.3 (integración): scon4_os exporta port/src/input (PUBLIC), que usan pad.c y scon4_core.c
    if rel.startswith("port/src/os/"):
        return [GEN, "port/include", "include", "port/src/input"]   # scon4_os
    if rel.startswith("port/src/core/"):
        # RKO (23/10/26 21:14) — T7.8: + port/src/gfx (scon4-core enlaza scon4_gx: gxdec.h, para gxdiag.c)
        return [GEN, "include", "port/include", "port/src/input", "port/src/gfx"]   # scon4-core
    # RKO (24/10/26 21:31) — T7.11 (V2): el visor 2D (scon4_visor) usa port/src/input (entrada_sdl.h, pila_host.h; PUBLIC de
    # scon4_entrada_sdl) y os/visor_data.h de port/include
    if rel.startswith("port/src/visor/"):
        return [GEN, "port/include", "include", "port/src/input"]   # scon4_visor
    # RKO (05/11/26 14:58) — T7.13 (A): hsdview, el lado del juego (scon4_hsdv): su carpeta, gen (dolvars.h), port/src/gfx (gxdec.h y
    # dff_escritor.h, PUBLIC de scon4_gx) y lo del juego
    if rel.startswith("port/src/hsdview/"):
        return [GEN, "port/src/hsdview", "port/src/gfx", "port/include", "include", "port/src/input"]   # scon4_hsdv
    # RKO (07/11/26 13:29) — T7.12b (C): la Vita (port/src/vita: plataforma y el banco scon4-banco): su carpeta, gen (dolvars.h) y el port
    if rel.startswith("port/src/vita/"):
        # RKO (26/11/26 08:25) — T9.2 (A): + port/src/gfx (banco_gx.c: el pase G usa dff.h, gxdec.h, gxtrad.h y estado_gx.h de scon4_gx)
        # RKO (10/12/26 15:52) — T9.17 (orq): + port/src (iso_buscar.c de la app usa sha1.h, como en su CMake)
        return [GEN, "port/src/vita", "port/include", "include", "port/src/input", "port/src/gfx", "port/src"]   # scon4-banco, scon4_vita_plat y la app
    if rel.startswith("port/src/"):
        return ["port/include", "include"]               # scon4_guest
    return ["include", GEN, "port/include"]              # scon4_game (src/game, src/sysdolphin) y port/tests


def sources(with_tests):
    out = []
    dirs = ["src/game", "src/sysdolphin", "port/src"] + (["port/tests"] if with_tests else [])
    for d in dirs:
        for dp, _dn, fn in os.walk(os.path.join(ROOT, d)):
            for f in fn:
                if f.endswith(".c"):
                    out.append(os.path.relpath(os.path.join(dp, f), ROOT))
    return sorted(out)


# ----------------------------------------------------------------------------------------------------------------
# Texto C: atributos, divisiones de nivel 0
# ----------------------------------------------------------------------------------------------------------------
def skip_parens(s, i):
    """s[i] == '(' → índice tras su ')' de cierre."""
    depth = 0
    n = len(s)
    while i < n:
        c = s[i]
        if c == "(":
            depth += 1
        elif c == ")":
            depth -= 1
            if depth == 0:
                return i + 1
        elif c == '"':
            i += 1
            while i < n and s[i] != '"':
                i += 2 if s[i] == "\\" else 1
        i += 1
    return n


RE_ATTR = re.compile(r"\b(__attribute__|__asm__|__asm|asm|__declspec|_Alignas|__typeof__\s*\(\s*\)\s*)\s*\(")


def strip_attrs(s):
    """Quita __attribute__((…)), __asm__("…") y similares con paréntesis anidados (y comillas)."""
    if "__" not in s and "asm" not in s and "_Alignas" not in s:
        return s
    out = []
    i = 0
    while True:
        m = RE_ATTR.search(s, i)
        if not m:
            out.append(s[i:])
            break
        out.append(s[i:m.start()])
        i = skip_parens(s, m.end() - 1)
    return "".join(out).replace("__extension__", " ")


def split_top(s, sep=","):
    out, depth, cur = [], 0, []
    for ch in s:
        if ch in "([{":
            depth += 1
        elif ch in ")]}":
            depth -= 1
        if ch == sep and depth == 0:
            out.append("".join(cur).strip())
            cur = []
        else:
            cur.append(ch)
    if "".join(cur).strip():
        out.append("".join(cur).strip())
    return out


RE_TOK = re.compile(r"[A-Za-z_]\w*|\d\w*|\.\.\.|[*()\[\],;{}]")
QUALS = {"const", "volatile", "register", "restrict", "__restrict", "__restrict__", "static", "extern", "inline",
         "__inline", "__inline__", "_Noreturn", "auto", "_Atomic", "__const", "__volatile__", "__volatile",
         "_Thread_local", "__thread", "typedef"}
SIGNS = {"signed", "unsigned", "__signed__", "__signed", "__unsigned__"}


# ----------------------------------------------------------------------------------------------------------------
# Clases de tipo: ("void",) ("int", bytes) ("flt", bytes) ("ptr",) ("fn",) ("arr",) ("struct", etiqueta) ("?", texto)
# ----------------------------------------------------------------------------------------------------------------
class Types:
    def __init__(self, text):
        self.map = {}
        self._parse(text)

    def base(self, toks):
        toks = [t for t in toks if t not in QUALS]
        if not toks:
            return ("int", 4)
        if toks[0] in ("struct", "union"):
            return ("struct", toks[1] if len(toks) > 1 else "?anon")
        if toks[0] == "enum":
            return ("int", 4)
        t2 = [t for t in toks if t not in SIGNS]
        if not t2:
            return ("int", 4)        # `unsigned` a secas
        if "_Complex" in t2:
            return ("struct", "_Complex")
        if "float" in t2 or "_Float32" in t2:
            return ("flt", 4)
        if "double" in t2:
            return ("flt", 16 if "long" in t2 else 8)
        if "_Float64" in t2:
            return ("flt", 8)
        if "char" in t2 or "_Bool" in t2:
            return ("int", 1)
        if "short" in t2:
            return ("int", 2)
        if "__int128" in t2:
            return ("int", 16)
        if "long" in t2:
            return ("int", 8)        # x86-64 (LP64); el código de juego usa s32/u32, check.sh avisa del long desnudo
        if "int" in t2:
            return ("int", 4)
        if t2 == ["void"]:
            return ("void",)
        if t2[0] == "__builtin_va_list":
            return ("arr",)          # struct[1] en x86-64: como argumento decae a puntero
        if len(t2) == 1 and t2[0] in self.map:
            return self.map[t2[0]]
        return ("?", " ".join(toks))

    def _decl(self, toks, base, anon_tag=False):
        """Un declarador de typedef (tokens) sobre `base` → (nombre, clase)."""
        if "(" in toks:
            # (*nombre)(…) → puntero a función; nombre(…) → tipo función; (*nombre[4])(…) → array
            for i in range(len(toks) - 2):
                if toks[i] == "(" and toks[i + 1] == "*":
                    j = i + 1
                    while j < len(toks) and toks[j] in ("*", "const", "volatile", "__restrict", "restrict"):
                        j += 1
                    if j < len(toks) and re.match(r"^[A-Za-z_]\w*$", toks[j]):
                        arr = j + 1 < len(toks) and toks[j + 1] == "["
                        return toks[j], ("arr",) if arr else ("ptr",)
            for i in range(len(toks) - 1):
                if re.match(r"^[A-Za-z_]\w*$", toks[i]) and toks[i + 1] == "(" and toks[i] not in QUALS:
                    return toks[i], ("fn",)
            return None, None
        idents = [i for i, t in enumerate(toks) if re.match(r"^[A-Za-z_]\w*$", t) and t not in QUALS]
        if not idents:
            return None, None
        ni = idents[-1]
        # el nombre es el último identificador fuera de los corchetes
        depth = 0
        for i, t in enumerate(toks):
            if t == "[":
                depth += 1
            elif t == "]":
                depth -= 1
            elif depth == 0 and i in idents:
                ni = i
        name = toks[ni]
        if "[" in toks[ni + 1:]:
            return name, ("arr",)
        if "*" in toks[:ni + 1]:
            return name, ("ptr",)
        if anon_tag and base == ("struct", None):
            return name, ("struct", name)
        return name, base

    def _typedef(self, body):
        body = strip_attrs(body).strip()
        mm = re.match(r"^((?:\w+\s+)*?)(struct|union|enum)\b\s*(\w+)?\s*\{", body)
        if mm:
            e = mm.end() - 1
            depth = 0
            while e < len(body):
                if body[e] == "{":
                    depth += 1
                elif body[e] == "}":
                    depth -= 1
                    if depth == 0:
                        break
                e += 1
            kind, tag = mm.group(2), mm.group(3)
            base = ("int", 4) if kind == "enum" else ("struct", tag)
            for d in split_top(body[e + 1:]):
                name, c = self._decl(RE_TOK.findall(d), base, anon_tag=True)
                if name:
                    self.map[name] = c
            return
        parts = split_top(body)
        if not parts:
            return
        toks = RE_TOK.findall(parts[0])
        # tokens de tipo base: hasta el primer '*' o '(' o el nombre (último identificador sin '(')
        if "(" in toks:
            name, c = self._decl(toks, None)
            if name:
                self.map[name] = c
            cut = toks.index("(")
            base_toks = toks[:cut]
        else:
            idents = [i for i, t in enumerate(toks) if re.match(r"^[A-Za-z_]\w*$", t) and t not in QUALS]
            star = toks.index("*") if "*" in toks else None
            if not idents:
                return
            last = idents[-1]
            if "[" in toks:
                br = toks.index("[")
                last = max(i for i in idents if i < br)
            cut = star if star is not None and star < last else last
            base_toks = toks[:cut]
            base = self.base(base_toks)
            name, c = self._decl(toks[cut:], base)
            if name:
                self.map[name] = c
        base = self.base(base_toks)
        for d in parts[1:]:
            name, c = self._decl(RE_TOK.findall(d), base)
            if name:
                self.map[name] = c

    def _parse(self, text):
        n = len(text)
        for m in re.finditer(r"\btypedef\b", text):
            j = k = m.end()
            depth = 0
            while k < n:
                ch = text[k]
                if ch in "{(":
                    depth += 1
                elif ch in "})":
                    depth -= 1
                elif ch == ";" and depth == 0:
                    break
                k += 1
            try:
                self._typedef(text[j:k])
            except (ValueError, IndexError):
                pass

    def param(self, p):
        p = strip_attrs(p).strip()
        if p == "...":
            return ("var",)
        if "(" in p or "*" in p or "[" in p:
            return ("ptr",)
        c = self.base(RE_TOK.findall(p))
        return ("ptr",) if c[0] in ("fn", "arr") else c

    def ret(self, r):
        r = strip_attrs(r)
        if "*" in r:
            return ("ptr",)
        c = self.base(RE_TOK.findall(r))
        return ("ptr",) if c[0] in ("fn", "arr") else c


def cls_txt(c):
    k = c[0]
    if k == "int":
        return {1: "int8", 2: "int16", 4: "int32", 8: "int64", 16: "int128"}.get(c[1], f"int{c[1] * 8}")
    if k == "flt":
        return {4: "f32", 8: "f64", 16: "f80"}.get(c[1], "flt")
    if k == "struct":
        return f"struct {c[1]}"
    if k == "?":
        return f"¿{c[1]}?"
    return {"void": "void", "ptr": "puntero", "var": "..."}.get(k, k)


# ----------------------------------------------------------------------------------------------------------------
# -aux-info
# ----------------------------------------------------------------------------------------------------------------
RE_AUX = re.compile(r"^/\* (.+?):(\d+):([NO])([ICF]) \*/ (.*)$")


def parse_aux(line):
    m = RE_AUX.match(line)
    if not m:
        return None
    path, ln, style, kind, decl = m.groups()
    m2 = re.match(r"^(.*\))\s*;\s*(?:/\*(.*)\*/)?\s*$", decl)
    if not m2:
        return None
    proto, krc = m2.group(1).strip(), m2.group(2)
    end = len(proto) - 1
    depth = 0
    start = None
    for i in range(end, -1, -1):
        if proto[i] == ")":
            depth += 1
        elif proto[i] == "(":
            depth -= 1
            if depth == 0:
                start = i
                break
    if start is None:
        return None
    params = proto[start + 1:end]
    pre = proto[:start].rstrip()
    mm = re.match(r"^(.*?)\b([A-Za-z_]\w*)$", pre)
    if not mm:
        return None   # devuelve un puntero a función: no se compara
    ret, name = mm.group(1).strip(), mm.group(2)
    static = bool(re.search(r"\bstatic\b", ret))
    ret = re.sub(r"\b(extern|static|inline|__inline__|__inline)\b", "", ret).strip()
    names = None
    if kind == "F" and krc:
        mk = re.match(r"^\s*\(([^)]*)\)", krc)
        if mk:
            names = [x.strip() for x in mk.group(1).split(",") if x.strip()]
    return {"file": os.path.normpath(path), "line": int(ln), "style": style, "kind": kind, "name": name, "ret": ret,
            "params": params, "names": names, "static": static, "text": proto}


def drop_name(p, name):
    """Quita el nombre del parámetro (última aparición) de una definición `u8 *c` → `u8 *`."""
    idx = [m.start() for m in re.finditer(r"\b%s\b" % re.escape(name), p)]
    if not idx:
        return p
    i = idx[-1]
    return (p[:i] + p[i + len(name):]).strip()


def signature(e, ty):
    ps = split_top(e["params"])
    kr = e["style"] == "O" or not ps
    if ps == ["void"]:
        ps, kr = [], False
    var = bool(ps) and ps[-1] == "..."
    if var:
        ps = ps[:-1]
    if e["kind"] == "F" and e["names"] is not None and not kr:
        nm = list(e["names"])
        ps = [drop_name(p, nm[i]) if i < len(nm) else p for i, p in enumerate(ps)]
    return (ty.ret(e["ret"]), tuple(ty.param(p) for p in ps), var, kr)


UNPARSED = []   # (TU, línea de -aux-info del proyecto que parse_aux no entiende): no se comparan, se avisa


def run_tu(rel, work):
    key = rel.replace("/", "__")
    ipath = os.path.join(work, key + ".i")
    apath = os.path.join(work, key + ".aux")
    inc = []
    for d in includes_for(rel):
        inc += ["-I", d]
    # RKO (08/12/26 19:53) — T9.16a (orq): las opciones de la Vita solo existen con EO_IMAGEN (la Vita lo define sola; la prueba del PC lo pasa a mano)
    extra = ["-DEO_IMAGEN"] if rel.startswith("port/src/vita/vita_opciones") else []
    p = subprocess.run(["gcc", "-x", "c"] + DEFINES + extra + inc + ["-E", rel, "-o", ipath], capture_output=True, text=True,
                       cwd=ROOT)
    if p.returncode != 0:
        return rel, None, p.stderr[-2000:]
    if os.path.exists(apath):
        os.remove(apath)
    p = subprocess.run(["gcc", "-std=gnu11", "-fsyntax-only", "-w", "-aux-info", apath, "-x", "cpp-output", ipath],
                       capture_output=True, text=True, cwd=ROOT)
    if p.returncode != 0 or not os.path.exists(apath):
        return rel, None, p.stderr[-2000:]
    ilines = open(ipath, errors="replace").readlines()
    ty = Types("".join(l for l in ilines if not l.startswith("#")))
    ents = []
    for l in open(apath, errors="replace"):
        e = parse_aux(l.rstrip("\n"))
        if not e:
            m = re.match(r"^/\* (.+?):\d+:\w+ \*/", l)
            if l.startswith("/* ") and not l.startswith("/* compiled from") and not (
                    m and (os.path.isabs(m.group(1)) or m.group(1).startswith(".."))):
                UNPARSED.append((rel, l.strip()))   # typedef de tipo función, retorno puntero a función…
            continue
        if e["kind"] == "I":
            continue
        if os.path.isabs(e["file"]) or e["file"].startswith(".."):
            continue      # cabeceras del sistema
        if e["static"]:
            continue      # GCC ya compara dentro de la TU; los static de igual nombre en otras TU son otros
        e["tu"] = rel
        e["sig"] = signature(e, ty)
        ents.append(e)
    calls, vcalls, refs = uses(ilines, ents, ty)
    for e in ents:
        e["calls"], e["vcalls"], e["refs"] = calls[e["name"]], vcalls[e["name"]], refs[e["name"]]
    return rel, ents, None


RE_MARK = re.compile(r'^# (\d+) "(.*)"')
TYPE_WORDS = {"void", "char", "short", "int", "long", "float", "double", "signed", "unsigned", "_Bool", "struct",
              "union", "enum", "const", "volatile"}


def in_for_cond(prefix):
    """`prefix` acaba en ';': ¿la llamada que sigue es la condición de un `for (init; COND; inc)`? (el valor se usa;
    en `inc` o tras una sentencia, no). Busca hacia atrás el '(' sin cerrar contando los ';' de nivel 0."""
    depth = semis = 0
    for i in range(len(prefix) - 1, -1, -1):
        ch = prefix[i]
        if ch == ")":
            depth += 1
        elif ch == "(":
            if depth == 0:
                return semis == 1 and bool(re.search(r"\bfor$", prefix[:i].rstrip()))
            depth -= 1
        elif depth == 0 and ch == ";":
            semis += 1
        elif depth == 0 and ch in "{}":
            return False
    return False


def value_used(prefix, ty):
    """¿Se usa el valor de una llamada precedida por `prefix` (texto anterior, sin espacios al final)? Sentencia
    suelta (tras ; { } : else do, tras la condición de if/while/for o con (void)) → no, salvo la condición de un `for`
    (tras su primer ';'); cualquier otra cosa → sí."""
    if not prefix:
        return False
    c = prefix[-1]
    if c == ";":
        return in_for_cond(prefix)
    if c in "{}":
        return False
    if c == ":":
        return "?" in prefix
    if re.search(r"\b(else|do)$", prefix):
        return False
    if c == ")":
        depth = 0
        for i in range(len(prefix) - 1, -1, -1):
            if prefix[i] == ")":
                depth += 1
            elif prefix[i] == "(":
                depth -= 1
                if depth == 0:
                    inner = prefix[i + 1:-1]
                    before = prefix[:i].rstrip()
                    if re.search(r"\b(if|while|for|switch)$", before):
                        return False
                    toks = [t for t in RE_TOK.findall(inner) if t != "*"]
                    if toks and all(t in TYPE_WORDS or t in ty.map for t in toks):
                        return toks != ["void"]          # conversión: (void) descarta, otra usa el valor
                    return True
        return True    # el paréntesis abre en una línea anterior: lo prudente es «se usa»
    return True


def uses(ilines, ents, ty):
    """Usos de cada función en el código del port de la TU (el preprocesado no tiene las ramas __MWERKS__): llamadas
    (nombre seguido de '('), las que usan el valor devuelto, y referencias (su dirección: GFN, tablas…), sin contar
    las líneas de sus declaraciones."""
    names = {e["name"] for e in ents}
    calls, vcalls, refs = Counter(), Counter(), Counter()
    if not names:
        return calls, vcalls, refs
    declpos = {(e["file"], e["line"], e["name"]) for e in ents}
    rx = re.compile(r"\b(%s)\b" % "|".join(re.escape(n) for n in sorted(names, key=len, reverse=True)))
    cur_f, cur_l, sysh = None, 0, True
    hist = deque([";"], maxlen=12)   # líneas significativas anteriores (condiciones de if partidas en varias líneas)
    for raw in ilines:
        if raw.startswith("#"):
            m = RE_MARK.match(raw)
            if m:
                cur_l, cur_f = int(m.group(1)), os.path.normpath(m.group(2))
                sysh = os.path.isabs(cur_f) or cur_f.startswith("<")
            else:
                cur_l += 1
            continue
        if not sysh:
            for m in rx.finditer(raw):
                nm = m.group(1)
                if (cur_f, cur_l, nm) in declpos:
                    continue
                if raw[m.end():].lstrip().startswith("("):
                    calls[nm] += 1
                    pre = (" ".join(hist) + " " + raw[:m.start()]).rstrip()
                    if value_used(pre, ty):
                        vcalls[nm] += 1
                else:
                    refs[nm] += 1
        st = raw.strip()
        if st:
            hist.append(st)
        cur_l += 1
    return calls, vcalls, refs


# ----------------------------------------------------------------------------------------------------------------
# Comparación
# ----------------------------------------------------------------------------------------------------------------
def cmp_scalar(d, c):
    """d = definición, c = declaración (llamador) → (gravedad, texto) o None si equivalen."""
    if d == c:
        return None
    kd, kc = d[0], c[0]
    if "?" in (kd, kc):
        return ("INFO", f"tipo sin resolver ({cls_txt(d)} / {cls_txt(c)})")
    if kd == "int" and kc == "int":
        if d[1] <= 4 and c[1] <= 4:
            return ("BAJA", f"solo ancho: definición {cls_txt(d)}, llamador {cls_txt(c)}")
        return ("ALTA" if d[1] > c[1] else "MEDIA", f"entero de 64 frente a 32 bits (definición {cls_txt(d)}, "
                                                     f"llamador {cls_txt(c)})")
    if kd == "flt" and kc == "flt":
        return ("ALTA", f"{cls_txt(d)} en la definición, {cls_txt(c)} en el llamador")
    if "flt" in (kd, kc):
        return ("ALTA", f"float frente a entero/puntero (definición {cls_txt(d)}, llamador {cls_txt(c)}): otro banco "
                        f"de registros")
    if "struct" in (kd, kc):
        if kd == kc:
            return ("ALTA", f"struct por valor de otro tipo ({cls_txt(d)} / {cls_txt(c)}): el reparto en registros "
                            f"depende del layout (enteros, xmm o memoria); comprobarlo a mano")
        return ("ALTA", f"struct por valor frente a escalar (definición {cls_txt(d)}, llamador {cls_txt(c)})")
    if {kd, kc} == {"ptr", "int"}:
        w = d[1] if kd == "int" else c[1]
        if w > 4:
            return ("MEDIA", f"puntero frente a entero de 64 bits (definición {cls_txt(d)}, llamador {cls_txt(c)})")
        if kd == "ptr":
            return ("ALTA", f"la definición espera un puntero y el llamador pasa un entero de {w * 8} bits: los 32 "
                            f"bits altos del registro son basura")
        return ("MEDIA", f"el llamador pasa un puntero y la definición lee un entero de {w * 8} bits: lo trunca (va "
                         f"con direcciones de consola, mapeo en identidad; no con punteros del host)")
    return ("ALTA", f"definición {cls_txt(d)}, llamador {cls_txt(c)}")


def compare(dsig, csig):
    """Lista de (gravedad, código, texto) de la declaración csig frente a la definición dsig ([] = equivalentes)."""
    out = []
    dr, cr = dsig[0], csig[0]
    if dr != cr:
        if dr == ("void",):
            out.append(("ALTA", "RET", f"la definición es void y el llamador usa el valor ({cls_txt(cr)})"))
        elif cr == ("void",):
            out.append(("BAJA", "RET", f"el llamador declara void y descarta el valor ({cls_txt(dr)})"))
        else:
            r = cmp_scalar(dr, cr)
            if r:
                sev, txt = r
                if {dr[0], cr[0]} == {"ptr", "int"} and dr[0] == "ptr" and cr[1] <= 4:
                    sev, txt = "MEDIA", (f"la definición devuelve un puntero y el llamador lee un entero de {cr[1] * 8} "
                                         f"bits: lo trunca (va con direcciones de consola, no con punteros del host)")
                elif {dr[0], cr[0]} == {"ptr", "int"} and dr[0] == "int" and dr[1] <= 4:
                    sev, txt = "ALTA", (f"la definición devuelve un entero de {dr[1] * 8} bits y el llamador lee un "
                                        f"puntero: los 32 bits altos de rax no están definidos")
                if dr[0] == cr[0] == "int" and dr[1] < cr[1] <= 4:
                    sev = "MEDIA"   # retorno más estrecho: los bits altos de eax no están definidos
                out.append((sev, "RET", txt))
    dk, ck = dsig[3], csig[3]
    if ck and not dk:
        fl = [i + 1 for i, p in enumerate(dsig[1]) if p == ("flt", 4)]
        if fl:
            out.append(("ALTA", "K&R", f"declaración `()` y la definición recibe f32 en los argumentos {fl}: un float "
                                       f"sin prototipo viaja como double"))
        else:
            # en el código del port toda llamada debe ir con prototipo: sin él GCC no comprueba el número ni el tipo de
            # los argumentos (un u32 donde se espera un puntero, uno de menos…). Si solo se toma la dirección, usage()
            # la deja en INFO.
            out.append(("MEDIA", "K&R", "declaración `()`: GCC no comprueba los argumentos de las llamadas; ponerle el "
                                        "prototipo de la definición"))
        return out
    if dk:
        return out
    dp, cp = dsig[1], csig[1]
    if dsig[2] != csig[2]:
        out.append(("ALTA", "VAR", "variádica en " + ("la definición" if dsig[2] else "el llamador") + " y fija en "
                    + ("el llamador" if dsig[2] else "la definición")))
    if len(cp) < len(dp):
        out.append(("ALTA", "NARGS", f"el llamador pasa {len(cp)} argumentos y la definición lee {len(dp)}"))
    elif len(cp) > len(dp) and not dsig[2]:
        out.append(("BAJA", "NARGS", f"el llamador pasa {len(cp)} argumentos y la definición lee {len(dp)}"))
    for i in range(min(len(dp), len(cp))):
        r = cmp_scalar(dp[i], cp[i])
        if r:
            out.append((r[0], f"ARG{i + 1}", r[1]))
    return out


def worst(issues):
    return min((SEVS.index(s) for s, _c, _t in issues), default=len(SEVS))


def sig_txt(sig):
    r, ps, var, kr = sig
    if kr:
        a = ""
    else:
        a = ", ".join(cls_txt(p) for p in ps) + (", ..." if var else "") if ps or var else "void"
    return f"{cls_txt(r)} ({a})"


def load_dol_names():
    """Nombres C de las funciones del DOL (los stubs UNIMPL de gen/fntable.c)."""
    out = set()
    nt = os.path.join(ROOT, GEN, "names.tsv")
    if os.path.exists(nt):
        for l in open(nt).readlines()[1:]:
            p = l.rstrip("\n").split("\t")
            if len(p) >= 2:
                out.add(p[1])
    fnt = os.path.join(ROOT, GEN, "fntable.c")
    if os.path.exists(fnt):
        for m in re.finditer(r"unsigned long long (\w+)\(\) \{ return gunimpl_hit", open(fnt).read()):
            out.add(m.group(1))
    return out


def abi_regs(sig):
    """Registros de argumento de una firma en la consola (r3-r10 / f1-f8): (enteros, floats)."""
    ni = nf = 0
    if sig[0][0] == "struct":
        ni += 1           # puntero oculto al resultado
    for p in sig[1]:
        if p[0] == "flt":
            nf += 1
        elif p == ("int", 8):
            ni += 2 + (ni % 2)   # par de registros alineado
        else:
            ni += 1
    return (ni, nf)


def asm_oracle():
    """nombre → (enteros, floats) que lee el asm (callgraph argregs), o None si no se puede."""
    try:
        sys.path.insert(0, os.path.join(ROOT, "tools"))
        import callgraph as cg   # noqa: E402
        db = cg.load_db(quiet=True)
    except Exception:
        return None

    def f(name):
        a = None
        for c in [name] + ([name[6:]] if name.startswith("guest_") else []):
            a = cg.find_func(db, c)
            if a is not None:
                break
        if a is None:
            return None
        r = cg.argregs(db, a)
        if r.variadic or r.stack or r.wints or r.wflts:
            return None   # dudoso: que no decida
        return (max(r.ints) - 2 if r.ints else 0, max(r.flts) if r.flts else 0)
    return f


def analyse(ents, dolnames, funcs=None, asm_regs=None):
    by = defaultdict(lambda: {"defs": {}, "decls": {}})
    for e in ents:
        if funcs and e["name"] not in funcs:
            continue
        if e["name"] == "main" or (e["kind"] == "F" and e["tu"].startswith("port/tests/")):
            continue      # cada test es su propio ejecutable: sus definiciones no son las del port
        g = by[e["name"]]["defs" if e["kind"] == "F" else "decls"]
        k = (e["file"], e["line"], e["sig"])
        if k not in g:
            g[k] = {"e": e, "tus": set(), "calls": 0, "vcalls": 0, "refs": 0}
        g[k]["tus"].add(e["tu"])
        g[k]["calls"] += e["calls"]
        g[k]["vcalls"] += e["vcalls"]
        g[k]["refs"] += e["refs"]
    findings = []
    stats = Counter()

    def usage(d, iss):
        """Una declaración que el port no llama no puede fallar: sin uso → fuera; solo su dirección → INFO. Un retorno
        distinto en llamadas que no usan el valor (sentencias sueltas) es inocuo → INFO."""
        if d["calls"]:
            if not d["vcalls"]:
                iss = [("INFO", c, t + " — ninguna llamada usa el valor") if c == "RET" and sv != "INFO" else (sv, c, t)
                       for sv, c, t in iss]
            return iss
        if not d["refs"]:
            stats["declaraciones discrepantes sin uso en el port"] += 1
            return []
        stats["declaraciones discrepantes usadas solo como dirección"] += 1
        return [("INFO", "DIR", "solo se toma su dirección (no hay llamadas con este prototipo): " + "; ".join(
            f"{sv} {c} {t}" for sv, c, t in iss if sv != "INFO"))] if any(sv != "INFO" for sv, _c, _t in iss) else []

    for name in sorted(by):
        g = by[name]
        defs = list(g["defs"].values())
        decls = list(g["decls"].values())
        stats["funciones"] += 1
        if defs:
            stats["con definición"] += 1
            ref = defs[0]
            others = [(d, compare(ref["e"]["sig"], d["e"]["sig"])) for d in defs[1:]]
            items = []
            for d, iss in others:
                if iss:
                    items.append({"loc": d, "issues": [("MEDIA", "DEF", "otra definición con otra firma")] + iss})
            for d in decls:
                if d["e"]["sig"] == ref["e"]["sig"]:
                    continue
                iss = usage(d, compare(ref["e"]["sig"], d["e"]["sig"]))
                if iss:
                    items.append({"loc": d, "issues": iss})
            if items:
                findings.append({"name": name, "kind": "real", "ref": ref, "items": items})
        else:
            proto = [d for d in decls if not d["e"]["sig"][3] and d["calls"]]
            if not proto:
                continue
            if name in dolnames:
                stats["solo stub del DOL"] += 1
            # referencia: la firma más repetida (por nº de TU) entre las declaraciones con prototipo; si el asm dice
            # cuántos registros de argumento lee (callgraph argregs), solo entre las que cuadran con él
            cnt = Counter()
            for d in proto:
                cnt[d["e"]["sig"]] += len(d["tus"])
            want = asm_regs(name) if asm_regs else None
            fit = [sg for sg in cnt if want is not None and abi_regs(sg) == want]
            pool = {sg: n for sg, n in cnt.items() if sg in fit} if fit else cnt
            refsig = max(pool.items(), key=lambda kv: (kv[1], -proto.index(next(d for d in proto
                                                                                if d["e"]["sig"] == kv[0]))))[0]
            ref = next(d for d in proto if d["e"]["sig"] == refsig)
            items = []
            for d in decls:
                if d["e"]["sig"] == refsig:
                    continue
                a1 = compare(refsig, d["e"]["sig"])
                if fit and d["e"]["sig"] not in fit:
                    iss = usage(d, a1)       # la referencia cuadra con el asm y esta no: hace de definición
                else:
                    # sin definición ni asm que decida (el asm no distingue puntero de entero): la peor dirección
                    a2 = compare(d["e"]["sig"], refsig)
                    iss = usage(d, a1 if worst(a1) <= worst(a2) else [(sv, c, t + " (o al revés)") for sv, c, t in a2])
                if iss:
                    items.append({"loc": d, "issues": iss})
            if items:
                findings.append({"name": name, "kind": "latente" if name in dolnames else "sin definición",
                                 "ref": ref, "items": items, "asmref": bool(fit) and len(fit) < len(cnt)})
    return findings, stats


# ----------------------------------------------------------------------------------------------------------------
# Salida
# ----------------------------------------------------------------------------------------------------------------
def asm_note(db, cg, name):
    cands = [name] + ([name[6:]] if name.startswith("guest_") else [])
    a = None
    for c in cands:
        a = cg.find_func(db, c)
        if a is not None:
            break
    if a is None:
        return "asm: no está en el DOL"
    r = cg.argregs(db, a)
    s = f"asm 0x{a:08X}: enteros {cg.fmt_range('r', r.ints)}, floats {cg.fmt_range('f', r.flts)}"
    if r.wints or r.wflts:
        s += f" (dudosos {cg.fmt_regs(r.wints, r.wflts)})"
    if r.stack:
        s += f", pila +0x{min(r.stack):X}..+0x{max(r.stack):X}"
    s += f"; r3→blr {cg.returns(db, a, 'r3')}, f1 {cg.returns(db, a, 'f1')}"
    cu = cg.caller_use(db, a)
    if cu["llamadas"]:
        s += f"; {cu['llamadas']} llamadas, leen r3 {cu['r3']}, f1 {cu['f1']}"
    return s


def loc_txt(d):
    e = d["e"]
    tus = d["tus"]
    s = f"{e['file']}:{e['line']}"
    if e["file"] not in tus:
        s += f" (en {len(tus)} TU)" if len(tus) > 1 else f" (en {next(iter(tus))})"
    if e["kind"] != "F":
        s += (f" [{d['calls']} llamadas, {d['vcalls']} usan el valor" + (f", {d['refs']} dir." if d["refs"] else "")
              + "]")
    return s


def report(findings, stats, nfail, ntus, minsev, asm, show_latent):
    lim = SEVS.index(minsev)
    db = cg = None
    if asm:
        sys.path.insert(0, os.path.join(ROOT, "tools"))
        import callgraph as cg   # noqa: E402
        db = cg.load_db(quiet=True)
    sections = [("real", "CONTRA LA DEFINICIÓN C (fallos reales)"),
                ("latente", "LATENTES: solo stub del DOL; las declaraciones no coinciden entre sí"),
                ("sin definición", "SIN DEFINICIÓN NI STUB: declaraciones que no coinciden entre sí")]
    tot = Counter()
    lines = []
    for kind, title in sections:
        if kind != "real" and not show_latent:
            continue
        fs = [f for f in findings if f["kind"] == kind]
        for f in fs:
            f["items"] = [it for it in f["items"] if worst(it["issues"]) <= lim]
            for it in f["items"]:
                it["issues"] = [x for x in it["issues"] if SEVS.index(x[0]) <= lim]
        fs = [f for f in fs if f["items"]]
        fs.sort(key=lambda f: (min(worst(it["issues"]) for it in f["items"]), f["name"]))
        lines.append(f"\n=== {title}: {len(fs)} funciones ===")
        cur = None
        for f in fs:
            w = SEVS[min(worst(it["issues"]) for it in f["items"])]
            tot[(kind, w)] += 1
            if w != cur:
                lines.append(f"\n--- {w} ---")
                cur = w
            ref = f["ref"]
            lab = "def" if kind == "real" else "ref asm" if f.get("asmref") else "ref"
            lines.append(f"{f['name']}  [{lab} {loc_txt(ref)}]  {sig_txt(ref['e']['sig'])}")
            lines.append(f"    {ref['e']['text']}")
            if db is not None:
                lines.append(f"    {asm_note(db, cg, f['name'])}")
            for it in sorted(f["items"], key=lambda it: (worst(it["issues"]), it["loc"]["e"]["file"],
                                                         it["loc"]["e"]["line"])):
                d = it["loc"]
                lines.append(f"  · {loc_txt(d)}  {sig_txt(d['e']['sig'])}")
                lines.append(f"      {d['e']['text']}")
                for sev, code, txt in it["issues"]:
                    lines.append(f"      - {sev} {code}: {txt}")
    head = (f"protoxtu: {ntus} TU ({nfail} con error de gcc), {stats['funciones']} funciones externas declaradas, "
            f"{stats['con definición']} con definición C")
    summ = ", ".join(f"{k} {w} {n}" for (k, w), n in sorted(tot.items(), key=lambda x: (x[0][0] != "real",
                                                                                           SEVS.index(x[0][1]))))
    extra = ", ".join(f"{k}: {stats[k]}" for k in sorted(stats) if k.startswith("declaraciones"))
    if extra:
        head += "\n" + extra + " (filtradas)"
    print(head)
    print("hallazgos (funciones, por la peor gravedad): " + (summ or "ninguno"))
    print("\n".join(lines))
    return tot


def main():
    ap = argparse.ArgumentParser(description="Prototipos entre TU del port (gcc -aux-info)")
    ap.add_argument("-j", type=int, default=3)
    ap.add_argument("--tests", action="store_true")
    ap.add_argument("--func", nargs="+")
    ap.add_argument("--min", default="BAJA", choices=SEVS)
    ap.add_argument("--asm", action="store_true")
    ap.add_argument("--json")
    ap.add_argument("--work", default=WORK)
    ap.add_argument("--check", action="store_true")
    ap.add_argument("--no-latentes", action="store_true")
    ap.add_argument("--no-asm-ref", action="store_true")
    a = ap.parse_args()
    try:
        if os.nice(0) < 10:
            os.nice(10 - os.nice(0))
    except OSError:
        pass
    if not os.path.isdir(os.path.join(ROOT, GEN)):
        sys.exit(f"falta {GEN}: configura el port (cmake --preset linux-gcc -S port)")
    work = os.path.join(ROOT, a.work)
    os.makedirs(work, exist_ok=True)
    srcs = sources(a.tests)
    ents, fails = [], []
    with ThreadPoolExecutor(max_workers=max(1, min(a.j, 3))) as ex:
        for rel, es, err in ex.map(lambda r: run_tu(r, work), srcs):
            if es is None:
                fails.append((rel, err))
            else:
                ents += es
    for rel, err in fails:
        print(f"gcc falló en {rel}:\n{err}", file=sys.stderr)
    if UNPARSED:
        print(f"aviso: {len(UNPARSED)} declaraciones de -aux-info que protoxtu no entiende (typedef de tipo función, "
              f"funciones que devuelven punteros a función…): no se comparan", file=sys.stderr)
        for rel, l in UNPARSED[:8]:
            print(f"  {rel}: {l[:200]}", file=sys.stderr)
    findings, stats = analyse(ents, load_dol_names(), set(a.func) if a.func else None,
                              None if a.no_asm_ref else asm_oracle())
    tot = report(findings, stats, len(fails), len(srcs), a.min, a.asm, not a.no_latentes)
    if a.json:
        def enc(d):
            e = d["e"]
            return {"file": e["file"], "line": e["line"], "tus": sorted(d["tus"]), "proto": e["text"],
                    "sig": sig_txt(e["sig"])}
        out = [{"name": f["name"], "kind": f["kind"], "ref": enc(f["ref"]),
                "items": [{"loc": enc(it["loc"]), "issues": it["issues"]} for it in f["items"]]} for f in findings]
        with open(a.json, "w") as fh:
            json.dump(out, fh, ensure_ascii=False, indent=1)
    if a.check and any(k == "real" and w in ("ALTA", "MEDIA") for (k, w) in tot):
        return 1
    if a.check and fails:
        print(f"--check: gcc falló en {len(fails)} TU; sus declaraciones no se han comparado", file=sys.stderr)
        return 1
    return 0


if __name__ == "__main__":
    sys.exit(main())
