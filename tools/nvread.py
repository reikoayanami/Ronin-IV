#!/usr/bin/env python3
# RKO (29/10/26 08:44) — T5.76 (A): lecturas de registros NO volátiles (r14-r31, f14-f31) que pueden llegar sin escribir desde la
# entrada de la función: el valor que deja el llamador (lo que hace fn_8011BB64 con r31 cuando pc[4] = 2). ppcdiff no las ve
# (su arnés arranca con los no volátiles a 0). Copia de build/t575/rev/nvread.py (revisor de T5.75) con el mismo análisis:
# flujo de «escrito seguro» sobre el CFG del asm de dtk (bctr: a los destinos de su jumptable o, si no, a todas las etiquetas);
# no cuenta los guardados en la pila (st* rN, off(r1), stmw, psq_st/stfd fN a r1). Heurístico: lo que salga se mira a mano.
# Uso:
#   tools/nvread.py FN…          nombres de G4NJDA o direcciones (0x8011BB64; vale una dirección de dentro de la función)
#   tools/nvread.py -f LISTA     una función por línea, o un TSV (1.ª columna reconocible; si no, la 2.ª); # = comentario
#   tools/nvread.py -a FN…       (T5.78) todas las lecturas, con dirección y registro;  tools/nvread.py --prueba: casos conocidos
# Salida: «FN: nada» o «FN: instr; instr…» (las 6 primeras lecturas sospechosas). Solo lectura (build/G4NJDA/asm de dtk).
# RKO (29/10/26 18:28) — T5.78 (P5): cada bctr salta solo a los destinos de SU tabla (la última jumptable_X@ha/@l antes de él en el asm);
# antes iba a los de todas las tablas de la función, y en las que tienen varios switch (TCG_UpdateCellData: 3) el bctr de fuera
# «saltaba» a los casos de dentro y salían lecturas falsas (112 → 14). -a/--todas: todas las lecturas, una por línea, con
# dirección y registro («  DIRECCIÓN REG: instr»). Sin -a la salida no cambia de formato. Para subir por los llamadores y ver
# qué valor llega (bl, tablas de la VM, tareas): build/t578/p5/origen.py (prototipo, ver docs/f5_workflow.md).
import argparse, bisect, glob, json, os, re, sys
R = os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..'))


def asm_g4():
    """nombre → cuerpo del asm de dtk. Primero las unidades vigentes (config.json); luego el resto del árbol (setdefault)."""
    base = f'{R}/build/G4NJDA'
    files = []
    try:
        for u in json.load(open(f'{base}/config.json'))['units']:
            p = f"{base}/asm/{re.sub(r'[.](c|cpp|cp|C|o|s)$', '', u['name'])}.s"
            if os.path.exists(p): files.append(p)
    except (OSError, ValueError, KeyError):
        pass
    files += [f for f in sorted(glob.glob(f'{base}/asm/*.s')) if f not in set(files)]
    out = {}
    for f in files:
        t = open(f, errors='replace').read()
        for m in re.finditer(r'^\.fn (\S+),.*?$(.*?)^\.endfn \1', t, re.S | re.M): out.setdefault(m.group(1), m.group(2))
    return out


src = asm_g4()
# funciones de symbols.txt (para direcciones y nombres que dtk aún no tiene en su asm)
FN4 = {}
for l in open(f'{R}/config/G4NJDA/symbols.txt'):
    m = re.match(r'(\S+) = \.text:0x([0-9A-F]+); // type:function size:0x([0-9A-F]+)', l)
    if m: FN4[m.group(1)] = (int(m.group(2), 16), int(m.group(3), 16))
BYADDR = {v[0]: k for k, v in FN4.items()}
STARTS = sorted(BYADDR)


def resolver(q):
    """Nombre o dirección → nombre del asm (el de dtk si existe; si no, el de symbols.txt)."""
    q = q.strip()
    a = None
    if q in FN4: a = FN4[q][0]
    else:
        m = re.fullmatch(r'(?:0x|fn_|func_)?([0-9A-Fa-f]{8})', q)
        if m:
            x = int(m.group(1), 16); i = bisect.bisect_right(STARTS, x) - 1
            if i >= 0 and STARTS[i] <= x < STARTS[i] + FN4[BYADDR[STARTS[i]]][1]: a = STARTS[i]
    if q in src and (a is None or q == BYADDR.get(a)): return q
    if a is None: return q if q in src else None
    n = BYADDR[a]
    return n if n in src else (f'fn_{a:08X}' if f'fn_{a:08X}' in src else n)


NV = {f'r{i}' for i in range(14, 32)} | {f'f{i}' for i in range(14, 32)}
def regs(s): return re.findall(r'\b([rf]\d+)\b', s)
JT = {}
for f in glob.glob(f'{R}/build/G4NJDA/asm/*_data.s') + glob.glob(f'{R}/build/G4NJDA/asm/*rodata.s'):
    for m in re.finditer(r'^\.obj (jumptable_\w+),.*?$(.*?)^\.endobj', open(f, errors='replace').read(), re.S | re.M):
        JT[m.group(1)] = [(a, int(o, 16)) for a, o in re.findall(r'\.4byte (\w+)\+0x([0-9A-F]+)', m.group(2))]
def parse(body):
    """[(op, args, dirección)]; ADDR y LABEL llevan dirección 0 (T5.78: la dirección de cada instrucción para -a)."""
    ins = []; cur = 0
    for l in body.split('\n'):
        am = re.match(r'/\* ([0-9A-F]{8}) ', l.strip())
        if am: cur = int(am.group(1), 16); ins.append(('ADDR', cur, 0))
        l = re.sub(r'/\*.*?\*/', '', l).strip()
        if not l or l.startswith('#'): continue
        if l.endswith(':'): ins.append(('LABEL', l[:-1], 0)); continue
        p = l.split(None, 1); ins.append((p[0], p[1] if len(p) > 1 else '', cur))
    return ins
def rw(op, a):
    rs = regs(a.split('@')[0]) if a else []
    rs = [r for r in rs if not (r.startswith('r') and '(' in a and False)]
    toks = [x.strip() for x in a.split(',')] if a else []
    if op in ('stmw',):
        n = int(rs[0][1:]); return set(), set(), True
    if op == 'lmw':
        n = int(rs[0][1:]); return set(), {f'r{i}' for i in range(n, 32)}, False
    if op.startswith('st') or op.startswith('psq_st') or op.startswith('cmp') or op.startswith('fcmp') or op in ('mtctr', 'mtlr', 'mtspr', 'dcbz', 'dcbf', 'dcbst', 'tw', 'twi'):
        save = (op.startswith('st') or op.startswith('psq_st')) and '(r1)' in a
        return set(rs), set(), save
    if op.startswith('b') or op in ('LABEL',): return set(), set(), False
    if not rs: return set(), set(), False
    d = rs[0]; s = set(rs[1:])
    if op.startswith('rlwimi') or op in ('fmr.',): s.add(d)
    if op.startswith('stwu'): return set(rs), set(), False
    return s, {d}, False
BL_CALL = ('bl', 'bla', 'bctrl', 'blrl')
def analyse(fn):
    ins = parse(src[fn])
    # T5.78: la tabla de salto de cada bctr (la última que se carga antes de él)
    bctr_jt = {}; last_jt = None
    for op, a, ad in ins:
        m = re.search(r'(jumptable_\w+)@(?:ha|l)', a) if op not in ('ADDR', 'LABEL') else None
        if m: last_jt = m.group(1)
        if op == 'bctr': bctr_jt[ad] = last_jt
    # bloques
    blocks = []; cur = []; labels = {}
    addr_block = {}; fstart = None
    for i, (op, a, ad) in enumerate(ins):
        if op == 'ADDR':
            if fstart is None: fstart = a
            if not cur or all(o in ('LABEL',) for o, *_ in cur): addr_block.setdefault(a, len(blocks))
            continue
        if op == 'LABEL':
            if cur: blocks.append(cur)
            cur = []; labels[a] = len(blocks); cur.append((op, a, ad)); continue
        cur.append((op, a, ad))
        # RKO (29/10/26 14:34) — T5.77 (R): blt/ble/bla… empiezan por «bl» y no cortaban el bloque: el destino de un blt quedaba sin
        # predecesor (inalcanzable) y sus lecturas no salían (fn_8005B0DC r27/r28 y fn_8005AF08 r25/r26 daban «nada»). Solo bl,
        # bla, bctrl y blrl (llamadas) siguen en el bloque.
        if op.startswith('b') and op not in BL_CALL:
            blocks.append(cur); cur = []
    if cur: blocks.append(cur)
    # índices de etiquetas -> bloque
    lab = {}
    for bi, b in enumerate(blocks):
        if b[0][0] == 'LABEL': lab[b[0][1]] = bi
    succ = []
    for bi, b in enumerate(blocks):
        op, a, ad = b[-1]; s = []
        if op == 'b': s = [lab[a]] if a in lab else []
        elif op in ('blr', 'bctr') or (op.startswith('b') and op.endswith('lr') and op not in BL_CALL):
            s = [] if op in ('blr', 'bctr') else ([bi + 1] if bi + 1 < len(blocks) else [])  # beqlr…: sigue si no salta
            if op == 'bctr':
                jts = {bctr_jt[ad]} if bctr_jt.get(ad) else set(re.findall(r'(jumptable_\w+)@ha', src[fn]))
                tg = [fstart + o for j in jts for (nm, o) in JT.get(j, []) if nm == fn]
                s = [addr_block[t] for t in tg if t in addr_block] or list(lab.values())
        elif op.startswith('b') and op not in ('bl', 'bctrl'):
            t = a.split(',')[-1].strip(); s = ([lab[t]] if t in lab else []) + ([bi + 1] if bi + 1 < len(blocks) else [])
        else: s = [bi + 1] if bi + 1 < len(blocks) else []
        succ.append(s)
    ALL = set(NV)
    IN = [set(ALL) for _ in blocks]; IN[0] = set()
    changed = True
    while changed:
        changed = False
        for bi, b in enumerate(blocks):
            w = set(IN[bi])
            for op, a, _ in b:
                r, wr, save = rw(op, a); w |= wr
            for s in succ[bi]:
                n = IN[s] & w if s != 0 else set()
                if n != IN[s]: IN[s] = n; changed = True
    out = []
    for bi, b in enumerate(blocks):
        w = set(IN[bi])
        for op, a, ad in b:
            r, wr, save = rw(op, a)
            if not save:
                for x in sorted(r & NV - w): out.append((ad, x, f'{op} {a}'))
            w |= wr
    return out


# RKO (29/10/26 18:30) — T5.78 (P5): casos conocidos (T5.75-T5.78) que tienen que seguir saliendo (--prueba): función → {(dirección,
# registro)} que debe estar entre sus lecturas; y lecturas falsas que ya no deben salir (las del bctr de fuera de TCG_UpdateCellData).
PRUEBA_SI = {
    'fn_8011BB64': {(0x8011BD34, 'r31')},                          # T5.75: el SREG del hilo (2A/00, evento 0x3D)
    'fn_8005B0DC': {(0x8005B1CC, 'r27'), (0x8005B224, 'r28')},     # T5.77: tras un blt
    'fn_8005AF08': {(0x8005AFF8, 'r26'), (0x8005B024, 'r25')},     # T5.77/T5.78: el r26 de la VM
    'fn_800FAC2C': {(0x800FB274, 'r29')},                          # T5.72: el objeto SEQ de 0x4B
    'fn_8002E2E8': {(0, 'r30')},
    'TCG_UpdateCellData__FP12_TCGCELLDATAUiiUl': {(0x80098574, 'f31'), (0x80098580, 'f30')},   # 0x100 y 0x200 a la vez
}
PRUEBA_NO = {'TCG_UpdateCellData__FP12_TCGCELLDATAUiiUl': {(0x8009839C, 'r28'), (0x80098648, 'f31')}}


def prueba():
    mal = 0
    for fn, esp in PRUEBA_SI.items():
        o = {(ad, x) for ad, x, _ in analyse(fn)}
        for ad, x in esp:
            ok = any(r == x and (ad == 0 or a == ad) for a, r in o)
            mal += not ok
            print(f'{"ok " if ok else "MAL"} {fn}: {x}' + (f' en {ad:08X}' if ad else ''))
    for fn, no in PRUEBA_NO.items():
        o = {(ad, x) for ad, x, _ in analyse(fn)}
        for ad, x in no:
            ok = (ad, x) not in o
            mal += not ok
            print(f'{"ok " if ok else "MAL"} {fn}: sin {x} en {ad:08X} (bctr con su tabla)')
    print('prueba: ' + ('bien' if not mal else f'{mal} fallos'))
    return 1 if mal else 0


def main():
    ap = argparse.ArgumentParser(description='Lecturas de no volátiles sin escribir desde la entrada (heurístico).')
    ap.add_argument('funcs', nargs='*')
    ap.add_argument('-f', dest='lista', action='append', default=[])
    ap.add_argument('-a', '--todas', action='store_true', help='todas las lecturas, con dirección y registro (T5.78)')
    ap.add_argument('--prueba', action='store_true', help='casos conocidos de T5.75-T5.78 (T5.78)')
    a = ap.parse_args()
    if a.prueba: sys.exit(prueba())
    qs = []
    for p in a.lista:
        for l in open(p, errors='replace'):
            if not l.strip() or l.lstrip().startswith('#'): continue
            cols = l.rstrip('\n').split('\t') if '\t' in l else l.split()
            qs.append(next((c for c in cols[:2] if resolver(c)), cols[0]))
    qs += a.funcs
    if not qs: ap.error('ninguna función')
    for q in qs:
        fn = resolver(q)
        if fn is None or fn not in src: print(f'{q}: sin asm'); continue
        o = analyse(fn)
        if a.todas:
            print(f'{q}: {"nada" if not o else len(o)}')
            for ad, x, t in o: print(f'  {ad:08X} {x}: {t}')
        else:
            print(f'{q}: {"nada" if not o else "; ".join(t for _, _, t in o[:6])}')


if __name__ == '__main__':
    main()
