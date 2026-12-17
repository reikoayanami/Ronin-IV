# RKO (30/09/26) — T5.41: sustituye en un fuente la definición C del port de una función (con el comentario que la
# precede) por un bloque de otro fichero (que puede traer delante prototipos/helpers). La sección asm (`asm ...`) no se
# toca: solo casa una línea que empiece por el tipo de retorno sin `asm`.
# Uso: tools/splice_port_fn.py <fuente.c> "<cabecera de la función, p. ej. seqw* seq_opcode_group_38(>" <bloque.c>
import sys

src, head, blk = sys.argv[1], sys.argv[2], sys.argv[3]
lines = open(src).read().split('\n')
hits = [i for i, l in enumerate(lines) if l.startswith(head)]
assert len(hits) == 1, f'{head!r}: {len(hits)} apariciones'
start = hits[0]
if start > 0 and lines[start - 1].rstrip().endswith('*/'):
    start -= 1
    while not lines[start].lstrip().startswith('/*'):
        start -= 1
end = next(i for i in range(hits[0], len(lines)) if lines[i] == '}')
new = open(blk).read().rstrip('\n').split('\n')
lines[start:end + 1] = new
open(src, 'w').write('\n'.join(lines))
print(f'{src}: {head} [{start + 1}-{end + 1}] → {len(new)} líneas')
