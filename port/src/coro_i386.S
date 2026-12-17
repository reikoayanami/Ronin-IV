/* RKO (07/11/26 12:29) — T7.12b (A): cambio de contexto de corrutinas para i386 (Linux -m32, cdecl; preset linux-gcc-i686), hermano de
 * coro_x86_64.S. Guarda lo que una función puede esperar intacto tras una llamada: ebp, ebx, esi, edi, MXCSR y la palabra de
 * control x87 (el port en 32 bits compila con -msse2 -mfpmath=sse: la coma flotante va por SSE, como en x86-64).
 *   void coro_switch(void** save_sp, void* load_sp);
 *   coro_trampoline: primer "retorno" de una corrutina nueva; esi = función, edi = argumento (marco_inicial de coro.c). */
    .text
    .globl coro_switch
    .type coro_switch, @function
coro_switch:
    movl 4(%esp), %eax      /* save_sp */
    movl 8(%esp), %edx      /* load_sp */
    pushl %ebp
    pushl %ebx
    pushl %esi
    pushl %edi
    subl $8, %esp
    stmxcsr (%esp)
    fnstcw 4(%esp)
    movl %esp, (%eax)
    movl %edx, %esp
    ldmxcsr (%esp)
    fldcw 4(%esp)
    addl $8, %esp
    popl %edi
    popl %esi
    popl %ebx
    popl %ebp
    ret
    .size coro_switch, .-coro_switch

    .globl coro_trampoline
    .type coro_trampoline, @function
coro_trampoline:
    /* esp = tope de la pila (múltiplo de 16): 12 de relleno + el argumento → múltiplo de 16 en el call */
    subl $12, %esp
    pushl %edi
    call *%esi
    movl %edi, (%esp)
    call coro_finished      /* no vuelve */
    ud2
    .size coro_trampoline, .-coro_trampoline

    .section .note.GNU-stack,"",@progbits
