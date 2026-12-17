/* RKO (26/09/26 12:55) — T4.4: cambio de contexto de corrutinas para x86-64 System V (Linux).
 * Guarda los registros callee-saved (rbp, rbx, r12-r15), MXCSR y la palabra de control x87, que es todo lo que
 * una función puede esperar intacto tras una llamada. La variante Win64 (xmm6-15, rsi, rdi) llega en F9.
 *   void coro_switch(void** save_sp, void* load_sp);
 *   coro_trampoline: primer "retorno" de una corrutina nueva; r12 = función, r13 = argumento. */
    .text
    .globl coro_switch
    .type coro_switch, @function
coro_switch:
    pushq %rbp
    pushq %rbx
    pushq %r12
    pushq %r13
    pushq %r14
    pushq %r15
    subq $8, %rsp
    stmxcsr (%rsp)
    fnstcw 4(%rsp)
    movq %rsp, (%rdi)
    movq %rsi, %rsp
    ldmxcsr (%rsp)
    fldcw 4(%rsp)
    addq $8, %rsp
    popq %r15
    popq %r14
    popq %r13
    popq %r12
    popq %rbx
    popq %rbp
    ret
    .size coro_switch, .-coro_switch

    .globl coro_trampoline
    .type coro_trampoline, @function
coro_trampoline:
    movq %r13, %rdi
    callq *%r12
    movq %r13, %rdi
    callq coro_finished     /* no vuelve */
    ud2
    .size coro_trampoline, .-coro_trampoline

    .section .note.GNU-stack,"",@progbits
