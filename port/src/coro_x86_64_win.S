/* RKO (11/12/26 18:38) — T10.1 (F10, ADR 009): cambio de contexto de corrutinas para x86-64 Windows (ABI Microsoft x64, MinGW, PE/COFF).
 * Hermano de coro_x86_64.S (System V); el marco inicial a juego está en coro.c (marco_inicial, rama _WIN32).
 *   void coro_switch(void** save_sp /rcx/, void* load_sp /rdx/);
 * Guarda lo que Win64 pide intacto tras una llamada: rbx, rbp, rdi, rsi, r12-r15, xmm6-xmm15, MXCSR y la palabra de control x87.
 * Y además los límites de pila del TEB: StackBase (gs:0x08), StackLimit (gs:0x10) y DeallocationStack (gs:0x1478). Las pilas de
 * corrutina no son la pila del hilo; si el TEB no las describe, el desenrollado de excepciones (SEH, el longjmp de MinGW) da el marco por
 * malo y mata el proceso. Cada corrutina lleva los suyos en su marco y se cambian con la pila.
 * Las xmm van con movups: el marco inicial (coro.c) queda a 8 de un múltiplo de 16 y los de coro_switch, a 0; da igual con movups.
 * Marco, desde el sp guardado hacia arriba (272 bytes + la vuelta):
 *   [0] mxcsr | fcw<<32   [8] relleno   [16..175] xmm6-xmm15   [176] StackBase   [184] StackLimit   [192] DeallocationStack
 *   [200] r15 [208] r14 [216] r13 [224] r12 [232] rsi [240] rdi [248] rbx [256] rbp   [264] dirección de vuelta
 *   coro_trampoline: primer «retorno» de una corrutina nueva; r12 = función, r13 = argumento. Entra con rsp ≡ 8 (mód 16), como una función
 *   recién llamada, y encima tiene una dirección de vuelta 0 (puesta por marco_inicial): con su .seh_stackalloc el desenrollador termina
 *   ahí, en vez de seguir por basura. */
    .text
    .globl coro_switch
    .def coro_switch; .scl 2; .type 32; .endef
    .p2align 4
coro_switch:
    pushq %rbp
    pushq %rbx
    pushq %rdi
    pushq %rsi
    pushq %r12
    pushq %r13
    pushq %r14
    pushq %r15
    pushq %gs:0x1478
    pushq %gs:0x10
    pushq %gs:0x08
    subq $176, %rsp
    stmxcsr (%rsp)
    fnstcw 4(%rsp)
    movups %xmm6, 16(%rsp)
    movups %xmm7, 32(%rsp)
    movups %xmm8, 48(%rsp)
    movups %xmm9, 64(%rsp)
    movups %xmm10, 80(%rsp)
    movups %xmm11, 96(%rsp)
    movups %xmm12, 112(%rsp)
    movups %xmm13, 128(%rsp)
    movups %xmm14, 144(%rsp)
    movups %xmm15, 160(%rsp)
    movq %rsp, (%rcx)
    movq %rdx, %rsp
    ldmxcsr (%rsp)
    fldcw 4(%rsp)
    movups 16(%rsp), %xmm6
    movups 32(%rsp), %xmm7
    movups 48(%rsp), %xmm8
    movups 64(%rsp), %xmm9
    movups 80(%rsp), %xmm10
    movups 96(%rsp), %xmm11
    movups 112(%rsp), %xmm12
    movups 128(%rsp), %xmm13
    movups 144(%rsp), %xmm14
    movups 160(%rsp), %xmm15
    addq $176, %rsp
    popq %gs:0x08
    popq %gs:0x10
    popq %gs:0x1478
    popq %r15
    popq %r14
    popq %r13
    popq %r12
    popq %rsi
    popq %rdi
    popq %rbx
    popq %rbp
    ret

    .globl coro_trampoline
    .def coro_trampoline; .scl 2; .type 32; .endef
    .p2align 4
    .seh_proc coro_trampoline
coro_trampoline:
    subq $40, %rsp          /* 32 de shadow space + 8: rsp ≡ 0 (mód 16) en cada call */
    .seh_stackalloc 40
    .seh_endprologue
    movq %r13, %rcx
    callq *%r12
    movq %r13, %rcx
    callq coro_finished     /* no vuelve */
    ud2
    .seh_endproc
