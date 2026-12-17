#!/usr/bin/env python3
# RKO (03/10/26 19:25) — T5.52: pasadas dirigidas de psInterpretParticle0 (programas por familia de comandos) y
# cobertura combinada. Uso: psi_batch.py [--tu COPIA] [--cases N] [--only nombre,...]
import re, sys, argparse
import psi_run as R

F1, F0, FM, F3, F05, FH, FBIG, F2 = '3F800000', '00000000', 'C0200000', '40400000', '3F000000', '42C80000', '7149F2CA', '40000000'

PROGS = {
    'colors': 'C5 05 11 22 DA 00 33 44 C3 00 55 66 D5 85 00 77 88 E0 10 F0 80 7F BA 01 02 FE FF BB 80 7F 00 01 01',
    'e9': 'E9 3F 00 10 20 30 40 E9 3F 03 10 F0 30 C0 E9 1A 02 20 40 E9 25 00 50 60 E9 0F 05 01 02 03 04 '
          'E9 38 00 7F E9 38 04 81 E9 00 00 E9 00 02 01',
    'bits': 'E4 00 E4 01 E4 02 E4 03 E4 07 E5 00 E5 01 E5 02 E5 03 E5 03 E4 03 E6 E7 E2 E3 07 AD AE AF B0 B1 B4 B5 '
            'F7 A1 EE F8 F9 01',
    'ea': 'EA 05 09 11 22 EB 00 09 33 44 EA 00 00 EB 03 01 55 EA 85 00 08 66 EB 00 00 EA 02 01 77 EB 04 08 88 01',
    'e1ec': f'EC 02 {F1} EC 05 {FM} EC 00 {F05} E1 02 E1 00 E1 01 01',
    'rot': f'ED {F1} {F3} 00 ED {FM} {F05} 04 F3 00 {F1} {F05} 05 F3 01 {F3} {F1} 05 F3 00 {F1} {F05} 00 '
           f'B6 05 {F1} B6 00 {FM} F3 02 {FM} {F1} 00 01',
    'arange': f'A0 05 {F3} A0 00 {F05} A2 {F0} A3 {F1} A2 {F05} A3 {F05} AC 05 {F1} {F2} AC 00 {F1} {F2} '
              f'A6 00 10 00 20 A7 FF A8 {F1} {FM} {F05} A9 {F05} AB {F05} 01',
    'speed': f'BD {F1} {F05} BE {F1} {F2} {FM} BF 03 BC 01 03 BC 00 00 BF FE BD {F0} {F0} 01',
    'posvel': f'87 {F1} {F2} {F3} 8F {F1} {F2} {F3} 97 {FM} {F05} {F1} 9F {F1} {F2} {F3} 81 {F1} 8A {F2} 94 {F3} '
              f'9B {F1} {F2} 01',
    'c1': 'A4 00 05 01', 'c2': 'F1 00 03 01', 'c3': 'AA 00 01 00 04 01', 'c4': 'B9 00 02 01', 'c5': 'F2 00 07 01',
    'g1': 'A5 00 01 01', 'g2': 'EF 00 02 05 01', 'g3': 'F0 00 03 07 01',
    'srt': f'F5 F6 B2 F4 {F1} {F05} {FM} {F05} B7 01 B7 00 F5 F6 01',
    'b8': f'B8 02 {F1} {FBIG}',
    'b8b': f'B8 01 {F1} {F05} B8 00 {FM} {FBIG}',
    'a7': 'A7 00 A7 00 A7 00',
    'loop': 'FA 03 A1 FB 01',
    'mark': 'FD 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 FC A1 02',
    'fe': 'A1 FE',
    'ff': 'FF',
    'pose': '45 03 60 10 07 00 20 05',
    'pose2': '00 40 02 41 01',
    'e8': f'E8 {F0} E8 {FM} E8 {F1} E8 80000000 01',
    'b3b': 'B3 05 44 55 66 01', 'f3b': f'F3 01 40400000 {F1} 05 01', 'e1b': 'E1 02 01',
    'b3': 'B3 00 11 22 33 B3 05 44 55 66 B3 85 01 77 88 99 B3 00 AA BB CC 01',
}


def ranges(line):
    out = set()
    for a, b in re.findall(r'([0-9A-F]{8})-([0-9A-F]{8})', line):
        for x in range(int(a, 16), int(b, 16), 4):
            out.add(x)
    return out


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--tu')
    ap.add_argument('--cases', type=int, default=300)
    ap.add_argument('--seed', type=int, default=1)
    ap.add_argument('--only')
    ap.add_argument('--fuzz', type=int, default=0, help='casos de la pasada de fuzz (0 = sin ella)')
    a = ap.parse_args()
    names = a.only.split(',') if a.only else list(PROGS)
    unc = None
    tot_dist = 0
    runs = [(n, bytes.fromhex(PROGS[n])) for n in names]
    if a.fuzz:
        runs.insert(0, ('fuzz', None))
    for n, prog in runs:
        groups = {'fuzz': ('gen', 'srt', 'pnt', 'bank', 'cd'), 'e1ec': ('gen', 'srt', 'bank', 'e1'), 'e1b': ('gen', 'srt', 'bank', 'e1'),
                  'srt': ('gen', 'srt', 'pnt', 'bank'), 'b8': ('gen', 'srt', 'pnt'), 'b8b': ('gen', 'srt', 'pnt'),
                  'rot': ('gen', 'srt'), 'arange': ('gen', 'srt'), 'posvel': ('gen',)}.get(n, ('gen', 'srt', 'bank'))
        cases = a.fuzz if prog is None else a.cases
        out = R.run(R.config(n, None, 0x10, prog, groups), cases, a.seed, a.tu, verbose=True)
        summ = [l for l in out.splitlines() if l.startswith('ppcdiff ')]
        sc = [l for l in out.splitlines() if 'sin cubrir' in l]
        dist = [l for l in out.splitlines() if 'DISTINT' in l and not l.startswith('ppcdiff ')]
        s = summ[0] if summ else out[-400:]
        m = re.search(r'DISTINTOS (\d+)', s)
        tot_dist += int(m.group(1)) if m else 0
        print(f'[{n}] {s[len("ppcdiff psInterpretParticle0: "):] if summ else s}')
        for l in dist[:3]:
            print('    ' + l[:400])
        u = ranges(sc[0]) if sc else set()
        unc = u if unc is None else unc & u
        sys.stdout.flush()
    tot = 3020
    print(f'TOTAL DISTINTOS {tot_dist} · cobertura combinada {tot - len(unc)}/{tot} ({100 * (tot - len(unc)) // tot} %)')
    # rangos sin cubrir combinados
    xs = sorted(unc)
    rs, st, pv = [], None, None
    for x in xs:
        if st is None:
            st = pv = x
        elif x == pv + 4:
            pv = x
        else:
            rs.append((st, pv + 4)); st = pv = x
    if st is not None:
        rs.append((st, pv + 4))
    print('  sin cubrir (combinado): ' + ' '.join(f'{s:08X}-{e:08X}' for s, e in rs))


if __name__ == '__main__':
    main()
