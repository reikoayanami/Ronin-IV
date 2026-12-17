#!/usr/bin/env python3
# RKO (03/12/26 07:19) — T9.12 (B): comprobador ESTÁTICO de los envoltorios de las funciones importadas de la Vita (docs/f7/vita.md §4;
# port/src/vita/gen_envoltorios.py y trampolin.S). Sobre el ELF enlazado de scon4-banco (y su -sinenvolver, el mismo enlace sin --wrap):
#   1. toda REFERENCIA a un stub de .vitalink.fstubs.* (bl/blx/b, movw/movt, .word: cualquier reubicación de .rel.*, que el enlace de la
#      Vita conserva con -q, más un barrido del desensamblado de las secciones ejecutables por si alguna no la llevara) sale de su __wrap_X
#      o va a una excluida (sceClibMem*, gen_envoltorios.SIN_ENVOLVER); nada llama a un stub por su cuenta;
#   2. cada stub (salvo las excluidas) tiene su __wrap_X y cada __wrap_X de un stub es EXACTAMENTE «movw ip, #:lower16:X; movt ip,
#      #:upper16:X; b scon4_trampolin» en modo ARM (decodificado de los bytes, no del texto de objdump) con el X correcto, y sus movw/movt
#      llevan su reubicación MOVW_ABS_NC/MOVT_ABS contra X (si no, en la Vita real, que carga el módulo en otra dirección, ip apuntaría
#      a la dirección de enlace);
#   3. los mismos stubs (importadas) en el ELF envuelto y en el -sinenvolver, y su número;
#   4. ningún símbolo ABS (salvo los de fichero, STT_FILE) que no esté ya en el -sinenvolver (o en --base ELF, una build de referencia):
#      un ABS no se reubica (trampa de la Vita real: el módulo se carga en otra dirección);
#   5. los VENEERS del enlazador (__X_from_thumb y compañía: el salto de Thumb a una función ARM cuando la llamada es un b.w de cola, que
#      no se puede convertir en blx): son código sin reubicación que salta con «ldr ip, [pc]; add pc, ip, pc» (relativo al PC), así que ni
#      las reubicaciones ni el texto de objdump los ven. Se decodifican de los bytes: su destino tiene que ser un __wrap_X o una excluida
#      (un veneer a un stub envuelto saltaría el trampolín); una forma de veneer que no se reconozca = FALLO.
# Uso: python3 -I envoltorios_chk.py [--objdump OBJDUMP] [--base ELF_REF] [--sin-desensamblado] [--sin-excepciones] ELF [ELF…]
#      (el -sinenvolver se busca al lado: <ELF>-sinenvolver). Sale 0 si todo está limpio, 1 si hay fallos, 2 si no se puede leer.
# Solo lee: los ELF y el objdump de ~/vitasdk/bin. Python sin dependencias (lee el ELF32 con struct).
import os
import re
import struct
import subprocess
import sys

SIN_ENVOLVER = {"sceClibMemcpy", "sceClibMemmove", "sceClibMemset", "sceClibMemcmp", "sceClibMemchr"}  # = gen_envoltorios.py
# Excepciones A PROPÓSITO (T9.12, A): la medida del coste del envoltorio (pase MHZ tramp=N) llama a la importada SIN envoltorio para la línea base:
# función que referencia → importadas que puede referenciar directamente. Se listan aparte (no son FALLO); --sin-excepciones las vuelve FALLO.
EXCEPCIONES = {"scon4_coste_envoltorio_viejo": {"sceKernelGetTLSAddr"}, "banco_mhz": {"sceKernelGetTLSAddr"}}
SHN_ABS = 0xFFF1
STT_SECTION, STT_FILE = 3, 4
SHT_SYMTAB, SHT_REL, SHT_RELA = 2, 9, 4
SHF_ALLOC, SHF_EXECINSTR = 0x2, 0x4
R_ARM_MOVW_ABS_NC, R_ARM_MOVT_ABS = 43, 44
R_ARM_THM_MOVW_ABS_NC, R_ARM_THM_MOVT_ABS = 47, 48


class Elf:
    def __init__(self, ruta):
        self.ruta = ruta
        with open(ruta, "rb") as f:
            self.b = f.read()
        b = self.b
        if b[:4] != b"\x7fELF" or b[4] != 1 or b[5] != 1:
            raise ValueError(f"{ruta}: no es un ELF32 little-endian")
        (_, _, _, _, _, shoff, _, _, _, _, shentsize, shnum, shstrndx) = struct.unpack_from("<HHIIIIIHHHHHH", b, 16)
        self.sec = []
        for i in range(shnum):
            nm, ty, fl, ad, of, sz, lk, inf, al, es = struct.unpack_from("<IIIIIIIIII", b, shoff + i * shentsize)
            self.sec.append(dict(nm=nm, ty=ty, fl=fl, ad=ad, of=of, sz=sz, lk=lk, inf=inf, es=es))
        sh = self.sec[shstrndx]
        for s in self.sec:
            s["nombre"] = self._cad(sh["of"], s["nm"])
        self.sim = []  # (nombre, valor, tamaño, tipo, ligadura, shndx)
        for s in self.sec:
            if s["ty"] != SHT_SYMTAB:
                continue
            st = self.sec[s["lk"]]
            for k in range(s["sz"] // 16):
                nm, va, sz, inf, oth, shn = struct.unpack_from("<IIIBBH", b, s["of"] + k * 16)
                self.sim.append((self._cad(st["of"], nm), va, sz, inf & 15, inf >> 4, shn))
            self.symtab = s
            break
        else:
            raise ValueError(f"{ruta}: sin tabla de símbolos")

    def _cad(self, base, i):
        e = self.b.index(b"\0", base + i)
        return self.b[base + i:e].decode("utf-8", "replace")

    def palabra(self, addr):
        for s in self.sec:
            if s["fl"] & SHF_ALLOC and s["ty"] != 8 and s["ad"] <= addr < s["ad"] + s["sz"]:
                return struct.unpack_from("<I", self.b, s["of"] + addr - s["ad"])[0]
        return None

    def rels(self):
        """(sección destino, r_offset, tipo, índice de símbolo) de cada .rel.* sobre una sección cargada"""
        for s in self.sec:
            if s["ty"] not in (SHT_REL, SHT_RELA):
                continue
            dest = self.sec[s["inf"]]
            if not dest["fl"] & SHF_ALLOC:
                continue
            paso = 8 if s["ty"] == SHT_REL else 12
            for k in range(s["sz"] // paso):
                off, info = struct.unpack_from("<II", self.b, s["of"] + k * paso)
                yield dest, off, info & 0xFF, info >> 8


def stubs_de(elf):
    """{dirección: nombre} de las funciones de las secciones .vitalink.fstubs.* y los índices de sección de esas secciones"""
    idx = {i for i, s in enumerate(elf.sec) if s["nombre"].startswith(".vitalink.fstubs.")}
    st = {}
    for nm, va, sz, ty, li, shn in elf.sim:
        if shn in idx and ty != STT_SECTION and not nm.startswith(".vitalink") and not nm.startswith("$"):
            st[va & ~1] = nm
    return st, idx


def abs_de(elf):
    return {(nm, va) for nm, va, sz, ty, li, shn in elf.sim if shn == SHN_ABS and ty != STT_FILE and nm}


def dec_movw_movt(w):
    """ARM A1: MOVW/MOVT Rd, #imm16 → (es_movt, rd, imm16) o None"""
    if (w & 0x0FF00000) == 0x03000000 or (w & 0x0FF00000) == 0x03400000:
        return ((w >> 22) & 1, (w >> 12) & 15, ((w >> 4) & 0xF000) | (w & 0xFFF))
    return None


def dec_b(w, pc):
    """ARM A1: B<c> (incondicional, cond = AL) → destino o None"""
    if (w & 0xFF000000) == 0xEA000000:
        im = w & 0xFFFFFF
        if im & 0x800000:
            im -= 1 << 24
        return (pc + 8 + (im << 2)) & 0xFFFFFFFF
    return None


def veneer_destino(elf, va):
    """el destino de un veneer de ld (formas de elf32-arm.c que puede dar el enlace de la Vita), o None si no se reconoce"""
    h = lambda a: (elf.palabra(a & ~3) or 0) >> (16 * ((a >> 1) & 1)) & 0xFFFF
    w = elf.palabra
    a = va
    if h(a) == 0x4778 and h(a + 2) == 0xE7FD:  # Thumb «bx pc; b.n .-2» y sigue en ARM
        a += 4
    if a & 3:
        return None
    if w(a) == 0xE59FC000 and w(a + 4) == 0xE08CF00F:  # ldr ip, [pc]; add pc, ip, pc; .word off   (PIC: destino = off + (a+4) + 8)
        return (w(a + 8) + a + 12) & 0xFFFFFFFF
    if w(a) == 0xE59FC004 and w(a + 4) == 0xE08FC00C and w(a + 8) == 0xE12FFF1C:  # ldr ip, [pc, #4]; add ip, pc, ip; bx ip; .word off
        return (w(a + 12) + a + 12) & 0xFFFFFFFF & ~1
    if w(a) == 0xE51FF004:  # ldr pc, [pc, #-4]; .word destino   (ABSOLUTO: en la Vita no se reubica → main() lo da por FALLO)
        return -1
    if va == a and h(a) == 0xF8DF and h(a + 2) == 0xF000:  # Thumb ldr.w pc, [pc, #0]; .word destino   (ídem)
        return -1
    return None


def funciones(elf):
    """lista ordenada (inicio, fin, nombre) de las funciones (STT_FUNC) con tamaño, para saber en cuál cae una dirección"""
    fs = sorted(((va & ~1, (va & ~1) + max(sz, 1), nm) for nm, va, sz, ty, li, shn in elf.sim if ty == 2 and shn not in (0, SHN_ABS)))
    return fs


def en_que(fs, addr):
    import bisect
    i = bisect.bisect_right(fs, (addr, 0xFFFFFFFF, "")) - 1
    while i >= 0 and fs[i][0] <= addr:
        if addr < fs[i][1]:
            return fs[i][2]
        i -= 1
    return "?"


def comprobar(ruta, objdump, base, desens, excepciones):
    fallos, notas = [], []
    elf = Elf(ruta)
    sin_ruta = ruta + "-sinenvolver"
    sin = Elf(sin_ruta) if os.path.exists(sin_ruta) else None
    st, st_idx = stubs_de(elf)
    simd = {}
    for nm, va, sz, ty, li, shn in elf.sim:
        if ty != STT_SECTION and nm and shn not in (0,):
            simd.setdefault(nm, (va, sz, shn))
    por_nombre = {n: a for a, n in st.items()}
    if "scon4_trampolin" not in simd:
        fallos.append("no hay scon4_trampolin")
        return fallos, notas
    tramp = simd["scon4_trampolin"][0]
    notas.append(f"scon4_trampolin en 0x{tramp & ~1:08X} ({'Thumb' if tramp & 1 else 'ARM'}, {simd['scon4_trampolin'][1]} bytes)")
    importadas = set(st.values())
    excluidas = importadas & SIN_ENVOLVER
    envueltas = importadas - SIN_ENVOLVER
    notas.append(f"{len(importadas)} funciones importadas (stubs): {len(envueltas)} envueltas + {len(excluidas)} excluidas ({', '.join(sorted(excluidas)) or '-'})")
    # 3. los mismos stubs que el -sinenvolver
    if sin:
        st_sin, _ = stubs_de(sin)
        a, b = set(st_sin.values()), importadas
        if a != b:
            fallos.append(f"importadas distintas del -sinenvolver: solo aquí {sorted(b - a)}, solo allí {sorted(a - b)}")
        else:
            notas.append(f"mismas {len(a)} importadas que {os.path.basename(sin_ruta)}")
    else:
        notas.append(f"sin {os.path.basename(sin_ruta)}: no se comparan las importadas ni los ABS con él")
    # 2. cada envuelta, su __wrap_X exacto
    wraps = {}  # dirección de inicio → (X, fin)
    reubs = {}  # (dirección) → (tipo, símbolo) de las reubicaciones de las secciones cargadas
    for dest, off, ty, si in elf.rels():
        reubs.setdefault(off, []).append((ty, si))
    bien = 0
    for x in sorted(envueltas):
        w = simd.get("__wrap_" + x)
        if not w:
            fallos.append(f"{x}: no hay __wrap_{x}")
            continue
        va, sz, _ = w
        if va & 1:
            fallos.append(f"__wrap_{x}: en Thumb (se esperaba ARM)")
            continue
        p = [elf.palabra(va + 4 * k) for k in range(3)]
        m0, m1, bb = dec_movw_movt(p[0] or 0), dec_movw_movt(p[1] or 0), dec_b(p[2] or 0, va + 8)
        malo = []
        if sz != 12:
            malo.append(f"tamaño {sz} (se esperaban 12)")
        if not m0 or m0[0] != 0 or m0[1] != 12:
            malo.append("1.ª instrucción no es movw ip")
        if not m1 or m1[0] != 1 or m1[1] != 12:
            malo.append("2.ª instrucción no es movt ip")
        if bb is None or bb != tramp & ~1:
            malo.append(f"3.ª instrucción no es «b scon4_trampolin» ({'b a 0x%08X' % bb if bb is not None else 'no es b'})")
        if not malo:
            dst = (m1[2] << 16) | m0[2]
            if dst != por_nombre[x]:
                malo.append(f"ip = 0x{dst:08X} = {st.get(dst, en_que(funciones(elf), dst) if False else '?')}, no el stub de {x} (0x{por_nombre[x]:08X})")
            # sus reubicaciones: movw/movt contra el símbolo X (o la sección del stub con el sumando en la instrucción)
            for k, tipos in ((0, (R_ARM_MOVW_ABS_NC,)), (4, (R_ARM_MOVT_ABS,))):
                rr = reubs.get(va + k, [])
                if not any(t in tipos for t, _ in rr):
                    malo.append(f"+{k}: sin reubicación {'MOVW_ABS_NC' if k == 0 else 'MOVT_ABS'} (no se reubicaría en la Vita)")
                for t, si in rr:
                    nm, sva, _, sty, _, sshn = elf.sim[si]
                    if sty == STT_SECTION:
                        if sshn not in st_idx:
                            malo.append(f"+{k}: reubicación contra la sección {elf.sec[sshn]['nombre']}")
                    elif (sva & ~1) != por_nombre[x]:
                        malo.append(f"+{k}: reubicación contra {nm}, no contra {x}")
        if malo:
            fallos.append(f"__wrap_{x}: " + "; ".join(malo))
        else:
            bien += 1
        wraps[va] = (x, va + 12)
    notas.append(f"{bien}/{len(envueltas)} __wrap_X exactos (movw/movt ip = el stub de X con su reubicación; b scon4_trampolin)")
    otros_wrap = sorted(n[7:] for n in simd if n.startswith("__wrap_") and n[7:] not in importadas)
    notas.append(f"otros __wrap_ (de banco_zonas y compañía, no de importadas; no se comprueban): {len(otros_wrap)}")
    fs = funciones(elf)

    def dentro_de_wrap(addr):
        for va, (x, fin) in wraps.items():
            if va <= addr < fin:
                return x
        return None

    # 1a. las reubicaciones que apuntan a un stub
    n_ref, n_excl, vistas_exc = 0, 0, {}
    for dest, off, ty, si in elf.rels():
        nm, sva, _, sty, _, sshn = elf.sim[si]
        if sshn not in st_idx:
            continue
        if sty == STT_SECTION:  # contra la sección: el destino es la sección + sumando implícito; basta con saber que es un stub
            x = "<" + elf.sec[sshn]["nombre"] + ">"
        else:
            x = nm
        n_ref += 1
        w = dentro_de_wrap(off)
        if w is not None:
            if sty != STT_SECTION and x != w:
                fallos.append(f"__wrap_{w} (0x{off:08X}) referencia a {x}")
            continue
        if x in SIN_ENVOLVER:
            n_excl += 1
            continue
        f = en_que(fs, off)
        if x in excepciones.get(f, ()):
            vistas_exc.setdefault(f"{f}→{x}", 0)
            vistas_exc[f"{f}→{x}"] += 1
            continue
        fallos.append(f"referencia directa a {x} desde {f} (0x{off:08X}, {dest['nombre']}, tipo de reubicación {ty})")
    n_exc = sum(vistas_exc.values())
    notas.append(f"reubicaciones contra stubs: {n_ref} ({n_ref - n_excl - n_exc} en los __wrap_X, {n_excl} a excluidas, {n_exc} excepciones a propósito"
                 + (": " + ", ".join(f"{k} ×{v}" for k, v in sorted(vistas_exc.items())) if vistas_exc else "") + ")")
    # 1b. el desensamblado: toda rama (b/bl/blx, cualquier condición y ancho) a un stub, fuera de los __wrap_X
    if desens:
        ejec = [s for s in elf.sec if s["fl"] & SHF_EXECINSTR and not s["nombre"].startswith(".vitalink.fstubs.")]
        orden = [objdump, "-d", "--no-show-raw-insn"] + sum((["-j", s["nombre"]] for s in ejec), []) + [ruta]
        out = subprocess.run(orden, check=True, capture_output=True, text=True).stdout
        rama = re.compile(r"^\s*([0-9a-f]+):\s+(b|bl|blx|b\.w|bl\.w|beq|bne|bcs|bcc|bmi|bpl|bvs|bvc|bhi|bls|bge|blt|bgt|ble|b[a-z]{2}\.w)\s+([0-9a-f]+)\b")
        n_ramas, n_ramas_excl = 0, 0
        for linea in out.splitlines():
            m = rama.match(linea)
            if not m:
                continue
            dst = int(m.group(3), 16)
            if dst not in st:
                continue
            n_ramas += 1
            pc = int(m.group(1), 16)
            if st[dst] in SIN_ENVOLVER or st[dst] in excepciones.get(en_que(fs, int(m.group(1), 16)), ()):
                n_ramas_excl += 1
                continue
            fallos.append(f"rama directa ({m.group(2)}) a {st[dst]} desde {en_que(fs, pc)} (0x{pc:08X})")
        # y los «ip = stub»: cualquier movw/movt cuyo par forme una dirección de stub fuera de un __wrap_X lo cubren ya las reubicaciones (1a)
        notas.append(f"desensamblado ({', '.join(s['nombre'] for s in ejec)}): {n_ramas} ramas directas a stubs ({n_ramas_excl} a excluidas)")
    # 5. los veneers del enlazador
    wrap_dir = {simd["__wrap_" + x][0] & ~1: x for x in envueltas if "__wrap_" + x in simd}
    n_ven, n_ven_wrap, n_ven_excl, n_ven_otros = 0, 0, 0, 0
    exec_idx = {i for i, s in enumerate(elf.sec) if s["fl"] & SHF_EXECINSTR}
    for nm, va, sz, ty, li, shn in elf.sim:
        if shn not in exec_idx or not re.match(r"^__.+_(from_thumb|from_arm|veneer)$", nm):
            continue
        n_ven += 1
        dst = veneer_destino(elf, va & ~1)
        if dst is None or dst == -1:
            fallos.append(f"veneer {nm} (0x{va & ~1:08X}): {'forma no reconocida' if dst is None else 'absoluto (no se reubica)'}")
            continue
        if dst in wrap_dir:
            n_ven_wrap += 1
        elif dst in st:
            if st[dst] in SIN_ENVOLVER:
                n_ven_excl += 1
            else:
                fallos.append(f"veneer {nm} (0x{va & ~1:08X}) salta directo al stub {st[dst]} (sin trampolín)")
        else:
            n_ven_otros += 1
    notas.append(f"veneers del enlazador: {n_ven} ({n_ven_wrap} a __wrap_X, {n_ven_excl} a excluidas, {n_ven_otros} a otras funciones)")
    # 4. símbolos ABS
    ab = abs_de(elf)
    ref = set()
    if sin:
        ref |= abs_de(sin)
    if base:
        ref |= abs_de(Elf(base))
    nuevos = sorted(n for n, v in ab - ref) if (sin or base) else []
    if nuevos:
        fallos.append(f"símbolos ABS nuevos: {nuevos}")
    notas.append(f"símbolos ABS (sin los de fichero): {len(ab)}" + (f": {sorted(n for n, v in ab)}" if 0 < len(ab) <= 12 else "")
                 + (f"; nuevos frente a {'-sinenvolver' if sin else ''}{' y ' if sin and base else ''}{'--base' if base else ''}: {len(nuevos)}" if sin or base else ""))
    return fallos, notas


def main():
    args = sys.argv[1:]
    objdump = os.path.expanduser("~/vitasdk/bin/arm-vita-eabi-objdump")
    base, desens, elfs, exc = None, True, [], EXCEPCIONES
    while args:
        a = args.pop(0)
        if a == "--objdump":
            objdump = args.pop(0)
        elif a == "--base":
            base = args.pop(0)
        elif a == "--sin-desensamblado":
            desens = False
        elif a == "--sin-excepciones":
            exc = {}
        else:
            elfs.append(a)
    if not elfs:
        sys.exit(__doc__ or "uso: envoltorios_chk.py [--objdump OBJDUMP] [--base ELF] [--sin-desensamblado] ELF [ELF…]")
    total = 0
    for ruta in elfs:
        try:
            fallos, notas = comprobar(ruta, objdump, base, desens, exc)
        except (OSError, ValueError, subprocess.CalledProcessError) as e:
            print(f"{ruta}: NO SE PUEDE LEER: {e}")
            return 2
        print(f"== {ruta}: {'LIMPIO' if not fallos else f'{len(fallos)} FALLOS'}")
        for n in notas:
            print(f"   {n}")
        for f in fallos[:200]:
            print(f"   FALLO: {f}")
        if len(fallos) > 200:
            print(f"   … y {len(fallos) - 200} fallos más")
        total += len(fallos)
    return 1 if total else 0


if __name__ == "__main__":
    sys.exit(main())
