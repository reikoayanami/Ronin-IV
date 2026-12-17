#!/usr/bin/env python3
# RKO (18/11/26 23:43) — T8.10 (B), SOLO ÁRBOL PRIVADO: el puente asm↔C del híbrido con los argumentos en la pila (hasta 16 enteros). El de T5.66 pasa 8
# (r3-r10 ↔ rdi..r9 y dos de la pila del host): synthStartSound (C, llamado desde el asm) y macStart (asm, llamado desde el C de synth.c) tienen
# 16. HybRegs crece por el final con ext[8] (offset 144; los offsets de antes no cambian):
#  - asm → C (hook → hyb_call_host): ext[k] = la palabra de la pila del llamador interpretado en r1+8+4k (EABI: el 9.º argumento en 8(r1)), y
#    hyb_call_host la pone como 9.º-16.º argumento del host (16(%rsp)… tras los dos de stk[]);
#  - C → asm (hyb_stub_entry → hyb_stub_c): ext[0] = la dirección del 9.º argumento del host (32(%rbp)); SOLO para las funciones de
#    ARGS16 (leer 64 B por encima del marco de cualquier llamador se sale de la pila en lo alto de una corrutina: visto en guest_main),
#    hyb_stub_c copia los 8 y run_asm los escribe en r1+8+4k de la pila del intérprete tras fijar r1 (0x100 de margen sobre la ranura).
# En el sentido asm → C se copian siempre 8 palabras de la pila interpretada (RAM de consola: inocuo si el llamado no las lee). Idempotente sobre una copia recién
# sincronizada y ya parcheada por hib_parches.py/hib_prep.py (lo llama hibconstruir.sh). Uso: hib_pila.py ARBOL
import sys
H = sys.argv[1]
def rd(p): return open(f'{H}/{p}', encoding='utf-8').read()
def wr(p, s): open(f'{H}/{p}', 'w', encoding='utf-8').write(s)
def sub(p, a, b, n=1):
    s = rd(p)
    if b in s: return
    assert s.count(a) == n, (p, a[:60], s.count(a))
    wr(p, s.replace(a, b))

S = 'port/src/hyb_x86_64.S'
sub(S, '    subq $160, %rsp\n', '    subq $224, %rsp               /* T8.10 (B): + ext[8] (144-200) */\n')
sub(S, '    movq 24(%rbp), %rax\n    movq %rax, 56(%rsp)\n',
    '    movq 24(%rbp), %rax\n    movq %rax, 56(%rsp)\n    leaq 32(%rbp), %rax           /* T8.10 (B): dirección del 9.º argumento */\n'
    '    movq %rax, 144(%rsp)\n')
sub(S, '    subq $16, %rsp\n    movq 48(%rbx), %rax\n', '    subq $80, %rsp                /* T8.10 (B): + 8 argumentos más en la pila */\n'
    + ''.join(f'    movq {144 + 8 * k}(%rbx), %rax\n    movq %rax, {16 + 8 * k}(%rsp)\n' for k in range(8)) + '    movq 48(%rbx), %rax\n')
sub(S, '    addq $16, %rsp\n    popq %r12\n', '    addq $80, %rsp\n    popq %r12\n')

C = 'port/src/hyb.c'
sub(C, '    uint64_t gpr[6], stk[2], xmm[8], addr, caller;\n',
    '    uint64_t gpr[6], stk[2], xmm[8], addr, caller, ext[8];  /* T8.10 (B): ext = argumentos 9.º-16.º (hib_pila.py) */\n')
sub(C, 'static PpcResult run_asm(uint32_t addr, PpcCpu* c) {\n    int s = slot_get();\n    PpcResult r;\n    c->r[1] = slot_lo[s] + CORO_STACK_SIZE - 0x100;\n',
    '/* T8.10 (B): los argumentos 9.º-16.º que hyb_stub_c deja para el asm (se escriben en r1+8 en cuanto run_asm fija r1) */\n'
    'static const uint64_t* hyb_ext_pend;\n'
    'static void hyb_st32(uint32_t a, uint32_t v) {\n'
    '    uint8_t* p = gmem_host(a);\n'
    '    p[0] = (uint8_t)(v >> 24), p[1] = (uint8_t)(v >> 16), p[2] = (uint8_t)(v >> 8), p[3] = (uint8_t)v;\n}\n'
    'static uint32_t hyb_ld32(uint32_t a) {\n'
    '    const uint8_t* p = gmem_host(a);\n'
    '    return (uint32_t)p[0] << 24 | (uint32_t)p[1] << 16 | (uint32_t)p[2] << 8 | p[3];\n}\n'
    'static PpcResult run_asm(uint32_t addr, PpcCpu* c) {\n    int s = slot_get();\n    PpcResult r;\n    c->r[1] = slot_lo[s] + CORO_STACK_SIZE - 0x100;\n'
    '    if (hyb_ext_pend) {\n        for (int k = 0; k < 8; k++) hyb_st32(c->r[1] + 8 + 4 * k, (uint32_t)hyb_ext_pend[k]);\n        hyb_ext_pend = NULL;\n    }\n')
sub(C, '        h.stk[0] = c->r[9], h.stk[1] = c->r[10];\n',
    '        h.stk[0] = c->r[9], h.stk[1] = c->r[10];\n'
    '        for (int k = 0; k < 8; k++) h.ext[k] = hyb_ld32(c->r[1] + 8 + 4 * k);  /* T8.10 (B): la pila del llamador interpretado */\n')
# las funciones del asm que el C llama con más de 8 argumentos enteros (synthmacros.c: macStart, desde synth.c)
ARGS16 = ('macStart',)
# RKO (19/11/26 07:25) — T8.12 (B): las entradas de 9 argumentos que el --wrap de hib_prep.py lleva al asm con HYB_MUSYX_ASM (el juego las
# llama con 9: sndFXStartPara con 2 pares desde sound_play y sndSetAuxProcessingCallbacks desde fn_800D01C4, ninguna en lo alto de una pila)
ARGS16 += ('sndFXStartPara', 'sndSetAuxProcessingCallbacks')
sub(C, '    load_args(&c, h);\n    r = run_asm(addr, &c);\n',
    '    load_args(&c, h);\n'
    '    uint64_t ext16[8];  /* T8.10 (B): los argumentos 9.º-16.º de las funciones de hib_pila.py (ARGS16) */\n'
    '    if (' + ' || '.join(f'!strcmp(g->name, "{n}")' for n in ARGS16) + ') {\n'
    '        const uint64_t* q = (const uint64_t*)(uintptr_t)h->ext[0];\n'
    '        for (int k = 0; k < 8; k++) ext16[k] = q[k];\n'
    '        hyb_ext_pend = ext16;\n    }\n'
    '    r = run_asm(addr, &c);\n')
print('hib_pila ok')
