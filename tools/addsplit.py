# RKO (29/09/26) — T5.40: inserta un trozo .text en config/G4NJDA/splits.txt en orden de dirección y falla si solapa
# con otro. Uso: tools/addsplit.py <tu> <inicio hex> <fin hex>   (SG4JDA se sincroniza con tools/tu.py link)
import re
import sys

name, lo, hi = sys.argv[1], int(sys.argv[2], 16), int(sys.argv[3], 16)
p = 'config/G4NJDA/splits.txt'
s = open(p).read()
blocks = re.split(r'\n(?=\S[^\n]*:\n)', s)
out, done = [], False
for b in blocks:
    m = re.search(r'\.text\s+start:0x([0-9A-F]+) end:0x([0-9A-F]+)', b)
    if m:
        a0, a1 = int(m.group(1), 16), int(m.group(2), 16)
        assert not (a0 < hi and lo < a1), f'solapa con {b.splitlines()[0]}'
        if not done and a0 >= hi and b.split('\n')[0].endswith(':'):
            out.append(f'{name}:\n\t.text       start:0x{lo:08X} end:0x{hi:08X}\n')
            done = True
    out.append(b)
assert done, 'sin TU posterior'
open(p, 'w').write('\n'.join(out))
print('ok', name)
