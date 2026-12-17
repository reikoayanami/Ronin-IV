#!/usr/bin/env python3
# RKO (02/10/26 23:06) — T5.50: cobertura del port = funciones del DOL con C propio (símbolo fuerte en scon4-core) frente a
# los stubs UNIMPL débiles de gen/fntable.c, por bloque (juego, huecos sin TU, HSD, SDK, librerías), en funciones y bytes.
# Es un techo: cuenta como portados los grupos de la VM con subopcodes aún en SEQ_CASE_UNIMPL y los shims nulos de GX.
# La cifra de ninja (casado/enlazado) incluye el asm original metido en las TU, así que no mide el decomp en C.
# Uso: tools/portcov.py (tras compilar build/port-linux-gcc). Escrito por un agente de T5.50; solo lectura.
import re, subprocess, bisect, collections, sys
import pathlib
# RKO (29/10/26 08:34) — T5.76 (A): opción --lista FICHERO [--bloques juego,HSD]: escribe en TSV las funciones SIN C propio
# (símbolo débil W en scon4-core) con la misma clasificación por bloques (dirección, nombre, TU, tamaño, bloque). La salida por
# defecto no cambia. Ej.: tools/portcov.py --lista build/t576/a/lista.tsv --bloques juego,HSD
lista=None; bloques=None
_a=sys.argv[1:]
while _a:
    o=_a.pop(0)
    if o=='--lista' and _a: lista=_a.pop(0)
    elif o=='--bloques' and _a: bloques=set(_a.pop(0).split(','))
    else: sys.exit('uso: tools/portcov.py [--lista FICHERO.tsv [--bloques juego,HSD,…]]')
root=str(pathlib.Path(__file__).resolve().parent.parent)+'/'
# RKO (29/10/26 11:17) — T5.77 (P4): PORTCOV_ROOT (raíz del repositorio: config/ y src/) y PORTCOV_PORT (la build del port; por
# defecto ROOT/build/port-linux-gcc), para probar una copia o contar otra build. Sin ellas, lo de siempre.
import os
root=os.environ.get('PORTCOV_ROOT', root).rstrip('/')+'/'
port=os.environ.get('PORTCOV_PORT', root+'build/port-linux-gcc').rstrip('/')+'/'
# stubs: nombre C -> dirección
stub=re.compile(r'unsigned long long (\S+)\(\) \{ return gunimpl_hit\(0x([0-9A-Fa-f]+)u, "([^"]*)"')
cname2addr={}
for l in open(port+'gen/fntable.c'):
    m=stub.search(l)
    if m: cname2addr[m.group(1)]=(int(m.group(2),16),m.group(3))
# tamaños
size={}
sym=re.compile(r'^(\S+) = (\.\w+):0x([0-9A-Fa-f]+); // type:function size:0x([0-9A-Fa-f]+)')
for l in open(root+'config/G4NJDA/symbols.txt'):
    m=sym.match(l)
    if m: size[int(m.group(3),16)]=int(m.group(4),16)
# símbolos del ejecutable: fuertes (T/t) vs débiles (W)
out=subprocess.run(['nm','--defined-only',port+'scon4-core'],capture_output=True,text=True).stdout
kind={}
for l in out.splitlines():
    p=l.split()
    if len(p)==3: kind.setdefault(p[2],p[1])
# TU por dirección (splits)
tus=[]; cur=None
for l in open(root+'config/G4NJDA/splits.txt'):
    if l and not l[0].isspace() and l.rstrip().endswith(':') and l.strip()!='Sections:':
        cur=l.strip()[:-1]
    m=re.search(r'\.(text|init)\s+start:0x([0-9A-Fa-f]+) end:0x([0-9A-Fa-f]+)',l)
    if m and cur: tus.append((int(m.group(2),16),int(m.group(3),16),cur))
tus.sort()
starts=[t[0] for t in tus]
def tu(a):
    i=bisect.bisect_right(starts,a)-1
    if i>=0 and tus[i][0]<=a<tus[i][1]: return tus[i][2]
    return None
def cat(a,t):
    if t is None: return 'juego (hueco sin TU)' if 0x80005000<a<0x80166000 else 'otro (hueco)'
    top=t.split('/')[0]
    return {'game':'juego','dolphin':'SDK','sysdolphin':'HSD','musyx':'MusyX'}.get(top, top)
# RKO (29/10/26 11:17) — T5.77 (P4): funciones del DOL con C `static` en su TU (strcmp_15, strcpy_127, strcmp_63, strmfe…): el C
# existe, pero con enlace interno, así que en scon4-core solo se ve el stub débil de fntable.c (W) y antes salían «sin C». Se
# cuentan como portadas si el fuente de su TU (src/<TU>) define `static … NOMBRE(…) {` fuera de una rama solo de MWCC
# (#if defined(__MWERKS__) …; en la común o en el #else). NOMBRE = el del DOL sin el mangling (strcmp_15__FPcPc → strcmp_15).
_src_cache={}
def static_defs(t):
    if t in _src_cache: return _src_cache[t]
    out=set()
    try: lines=open(root+'src/'+t,encoding='utf-8',errors='replace').read().split('\n')
    except OSError: lines=[]
    pila=[]   # 'mw' (solo MWCC), 'port' (solo el port) u 'otro', por nivel de #if
    for i,l in enumerate(lines):
        d=l.strip()
        if re.match(r'#\s*if(def)?\b',d):
            pila.append('mw' if re.match(r'#\s*(if\s+defined\s*\(?\s*__MWERKS__\s*\)?\s*$|ifdef\s+__MWERKS__\b)',d)
                        else 'port' if re.match(r'#\s*(if\s+!\s*defined\s*\(?\s*__MWERKS__\s*\)?\s*$|ifndef\s+__MWERKS__\b)',d)
                        else 'otro')
        elif re.match(r'#\s*else\b',d) and pila:
            pila[-1]={'mw':'port','port':'mw'}.get(pila[-1],'otro')
        elif re.match(r'#\s*endif\b',d) and pila: pila.pop()
        elif 'mw' not in pila:
            m=re.match(r'static\s+(?:inline\s+)?[^;=(]*?\b([A-Za-z_]\w*)\s*\([^;]*$',l)
            if m and (l.rstrip().endswith('{') or (i+1<len(lines) and lines[i+1].startswith('{'))): out.add(m.group(1))
    _src_cache[t]=out
    return out
nstatic=[0,0]
agg=collections.defaultdict(lambda:[0,0,0,0])
filas=[]
for cn,(a,on) in cname2addr.items():
    k=kind.get(cn)
    ported = k is not None and k in 'Tt'
    s=size.get(a,0); t=tu(a); c=cat(a,t)
    if not ported and k == 'W' and t and on.split('__F')[0] in static_defs(t):   # T5.77 (P4): C static en su TU
        ported = True; nstatic[0]+=1; nstatic[1]+=s
    if t and t.startswith('game/') : c='juego'
    if t and 'sysdolphin' in t: c='HSD'
    g=agg[c]; g[0]+=1; g[1]+=s
    if ported: g[2]+=1; g[3]+=s
    elif bloques is None or c in bloques: filas.append((a,on,t or '-',s,c))
if lista:
    with open(lista,'w') as fh:
        fh.write('# dirección\tnombre\tTU\ttamaño\tbloque\n')
        for a,on,t,s,c in sorted(filas): fh.write(f'{a:08X}\t{on}\t{t}\t{s:#x}\t{c}\n')
T=[0,0,0,0]
for c,g in sorted(agg.items(), key=lambda x:-x[1][1]):
    print(f'{c:24s} funcs {g[2]:5d}/{g[0]:5d} ({100*g[2]/g[0]:5.1f}%)  bytes {g[3]:8d}/{g[1]:8d} ({100*g[3]/max(g[1],1):5.1f}%)')
    for i in range(4): T[i]+=g[i]
print(f'{"TOTAL":24s} funcs {T[2]:5d}/{T[0]:5d} ({100*T[2]/T[0]:5.1f}%)  bytes {T[3]:8d}/{T[1]:8d} ({100*T[3]/T[1]:5.1f}%)')
print('kinds of stubs:',collections.Counter(kind.get(cn,'-') for cn in cname2addr))
print(f'con C static en su TU (contadas como portadas; solo se ve el stub débil): {nstatic[0]} funciones, {nstatic[1]} bytes')   # T5.77 (P4)
