@ RKO (03/12/26 07:23) — T9.12 (A): el trampolín POR HILO. Ya no hay una estructura global de un solo hilo: cada hilo registrado (plataforma.c,
@ plat_hilo_registrar / plat_hilo_crear) tiene su registro {lo, hi, tope, cambios} en una tabla de .bss y un PUNTERO a él en el hueco 0xFC de su
@ TLS, que se lee con TPIDRURO (mrc p15, 0, rX, c13, c0, 3: registro de solo lectura en usuario que el kernel de la Vita cambia con el hilo;
@ apunta al TLS del hilo y los huecos de sceKernelGetTLSAddr(k) están en TPIDRURO - 0x800 + 4*k; plataforma.c lo comprueba al registrar).
@   - hueco a 0 (hilo sin registrar: el principal, los del sistema, vitaGL…) o lo <= SP < hi: salto directo a ip;
@   - si no: como antes, a la zona bajo tope del registro DE ESTE HILO (copia 16 palabras de argumentos de pila, r0-r3 y d0-d7 intactos).
@ El puntero solo vale si cae dentro de la tabla (scon4_hilos_reg): un 0, o lo que otro escribiera en el hueco, = directo (nunca se lee basura).
@ El camino directo solo guarda r4/r5 (antes, r4-r11 y lr): push, mrc, ldr, movw, movt, sub, cmp, (ldr, cmp) x2, pop, bx. El apagado global (plat_salir)
@ pone en cada registro lo = 0 y hi = 0xFFFFFFFF: todo SP queda «dentro» sin una comprobación más aquí.
@ Al final, scon4_trampolin_viejo: el trampolín GLOBAL de T7.12b tal cual, sobre su propia estructura (scon4_coste_viejo), SOLO para medir
@ el «antes» en el pase MHZ con tramp=N (banco_zonas.c); ningún __wrap_X salta a él.
/* RKO (07/11/26 16:10) — T7.12b (C): llamadas al sistema de la Vita desde una pila que no es la del hilo (las corrutinas del juego viven en
 * __gmem_ram; las de gos_host_call, en el montón). El kernel de la Vita comprueba en (algunas) llamadas al sistema que el SP está dentro
 * de la pila registrada del hilo y, si no, mata la aplicación (C2-12828-1: así cayó el banco en la Vita real al primer sceIoWrite desde
 * el hilo del juego; Vita3K no lo emula). Por eso TODA función importada (los stubs de .vitalink.fstubs.*) se enlaza con
 * -Wl,--wrap=X y su __wrap_X (envoltorios.S, generado por gen_envoltorios.py desde el ELF sin envolver) hace «ip = __real_X;
 * b scon4_trampolin». Aquí:
 *   - si el SP está dentro de la pila del hilo (o no hay trampolín): salto directo a ip (como si no hubiera envoltorio);
 *   - si no: pasa a la zona reservada de la pila del hilo (tope, 8-alineado; ver plataforma.c), copia 16 palabras
 *     de argumentos de pila (las funciones con más argumentos y las variádicas de la libc del sistema caben de sobra), llama a ip con
 *     r0-r3 y d0-d7 intactos y vuelve con r0/r1 (y s0/d0, que no se tocan) al SP de antes.
 * Sin reentrada problemática: si la función real vuelve a llamar a código nuestro y este a otra importada, ya está dentro de la pila del
 * hilo y va directa. r4-r11 se guardan en la pila de la corrutina; r5 (callee-saved) guarda el SP viejo durante la llamada. cambios
 * cuenta las llamadas que han cambiado de pila (diagnóstico). Modo ARM; interfuncionamiento por bx/blx. */
    .syntax unified
    .arch armv7-a
    .arm
    .text

@ T9.12 (A): con #define (cpp) y no .equ: así no quedan símbolos ABS nuevos en la tabla del ELF
#define HUECO_DESP (0xFC * 4 - 0x800)  /* el hueco 0xFC de sceKernelGetTLSAddr respecto a TPIDRURO (= PLAT_TLS_HUECO, plataforma.h) */
#define TABLA_BYTES (16 * 56)          /* PLAT_HILOS_MAX registros de 56 bytes (scon4_hilos_reg, plataforma.c: _Static_assert) */

    .globl scon4_trampolin
    .type scon4_trampolin, %function
    .align 2
scon4_trampolin:
    push    {r4, r5}                @ 8 bytes: SP sigue alineado a 8
    mrc     p15, 0, r4, c13, c0, 3  @ TPIDRURO: el TLS de ESTE hilo
    ldr     r4, [r4, #HUECO_DESP]   @ su registro (0 = sin registrar)
    movw    r5, #:lower16:scon4_hilos_reg
    movt    r5, #:upper16:scon4_hilos_reg
    sub     r5, r4, r5              @ ¿dentro de la tabla? 0 o un valor ajeno en el hueco (otro que lo usara) = sin registrar
    cmp     r5, #TABLA_BYTES
    bhs     1f
    ldr     r5, [r4]                @ lo
    cmp     sp, r5
    blo     2f                      @ por debajo de la pila del hilo: cambiar
    ldr     r5, [r4, #4]            @ hi
    cmp     sp, r5
    blo     1f                      @ dentro: directo
2:  push    {r6-r11, lr}            @ 8 + 28
    sub     sp, sp, #4              @ 40 bytes en total: SP alineado a 8; los argumentos de pila de quien llamó, en SP + 40
    ldr     r7, [r4, #12]           @ cambios++ (solo lo escribe este hilo)
    add     r7, r7, #1
    str     r7, [r4, #12]
    ldr     r8, [r4, #8]            @ tope de la zona reservada (8-alineado)
    sub     r8, r8, #64             @ 16 palabras de argumentos de pila
    mov     r5, sp                  @ SP viejo (r5 lo conserva la función real)
    add     r6, r5, #40             @ los argumentos de pila de quien llamó
    mov     r9, r8
    ldmia   r6!, {r7, r10, r11, lr}
    stmia   r9!, {r7, r10, r11, lr}
    ldmia   r6!, {r7, r10, r11, lr}
    stmia   r9!, {r7, r10, r11, lr}
    ldmia   r6!, {r7, r10, r11, lr}
    stmia   r9!, {r7, r10, r11, lr}
    ldmia   r6!, {r7, r10, r11, lr}
    stmia   r9!, {r7, r10, r11, lr}
    mov     sp, r8
    blx     ip
    mov     sp, r5
    add     sp, sp, #4
    pop     {r6-r11, lr}
    pop     {r4, r5}
    bx      lr
1:  pop     {r4, r5}
    bx      ip
    .size scon4_trampolin, .-scon4_trampolin

@ ------------------------------------------------------------------------------------------------- solo para medir el «antes» --
@ RKO (03/12/26 07:23) — T9.12 (A): copia literal del trampolín global de T7.12b (HEAD antes de T9.12) sobre scon4_coste_viejo {lo, hi, tope,
@ cambios} y un envoltorio de sceKernelGetTLSAddr que salta a él (scon4_coste_envoltorio_viejo). Lo usa SOLO el pase MHZ con tramp=N.
    .globl scon4_trampolin_viejo
    .type scon4_trampolin_viejo, %function
    .align 2
scon4_trampolin_viejo:
    push    {r4-r11, lr}
    sub     sp, sp, #4
    movw    r4, #:lower16:scon4_coste_viejo
    movt    r4, #:upper16:scon4_coste_viejo
    ldr     r6, [r4]
    cmp     r6, #0
    beq     1f
    cmp     sp, r6
    blo     2f
    ldr     r7, [r4, #4]
    cmp     sp, r7
    blo     1f
2:  ldr     r7, [r4, #12]
    add     r7, r7, #1
    str     r7, [r4, #12]
    ldr     r8, [r4, #8]
    sub     r8, r8, #64
    mov     r5, sp
    add     r6, r5, #40
    mov     r9, r8
    ldmia   r6!, {r7, r10, r11, lr}
    stmia   r9!, {r7, r10, r11, lr}
    ldmia   r6!, {r7, r10, r11, lr}
    stmia   r9!, {r7, r10, r11, lr}
    ldmia   r6!, {r7, r10, r11, lr}
    stmia   r9!, {r7, r10, r11, lr}
    ldmia   r6!, {r7, r10, r11, lr}
    stmia   r9!, {r7, r10, r11, lr}
    mov     sp, r8
    blx     ip
    mov     sp, r5
    add     sp, sp, #4
    pop     {r4-r11, pc}
1:  add     sp, sp, #4
    pop     {r4-r11, lr}
    bx      ip
    .size scon4_trampolin_viejo, .-scon4_trampolin_viejo

    .weak __real_sceKernelGetTLSAddr
    .globl scon4_coste_envoltorio_viejo
    .type scon4_coste_envoltorio_viejo, %function
    .align 2
scon4_coste_envoltorio_viejo:
    movw    ip, #:lower16:__real_sceKernelGetTLSAddr
    movt    ip, #:upper16:__real_sceKernelGetTLSAddr
    b       scon4_trampolin_viejo
    .size scon4_coste_envoltorio_viejo, .-scon4_coste_envoltorio_viejo

    .bss
    .align 3
    .globl scon4_coste_viejo
    .type scon4_coste_viejo, %object
scon4_coste_viejo:
    .space 16
    .size scon4_coste_viejo, 16

    .section .note.GNU-stack,"",%progbits
