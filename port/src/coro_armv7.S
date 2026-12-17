/* RKO (07/11/26 12:27) — T7.12b (C): cambio de contexto de corrutinas para ARMv7-A con VFP/NEON y float-abi hard (AAPCS; la PS Vita,
 * Cortex-A9). Hermano de coro_x86_64.S, con la misma interfaz (port/src/coro.c):
 *   void coro_switch(void** save_sp, void* load_sp);
 *   coro_trampoline: primer «retorno» de una corrutina nueva; r4 = función, r5 = su argumento (el Coro*).
 * Guarda lo que una función puede esperar intacto tras una llamada según el AAPCS: r4-r11, sp, lr y d8-d15 (s16-s31). Además,
 * como el MXCSR en x86, el FPSCR: lleva el FZ del modo NI de Gekko (coro_ftz, ADR 004) y el modo de redondeo; cada corrutina
 * conserva el suyo y una nueva hereda el de quien la crea (marco_inicial en coro.c).
 * Marco guardado (de sp hacia arriba, 104 bytes, múltiplo de 8: el sp sigue alineado a 8 como pide el AAPCS):
 *   +0   d8 … d15   (64 bytes)
 *   +64  FPSCR      (en el hueco de r3: así push/pop mueven 10 registros y la alineación a 8 se conserva)
 *   +68  r4 … r11   (32 bytes)
 *   +100 lr         (adonde vuelve coro_switch; en una corrutina nueva, coro_trampoline)
 * En modo ARM (.arm): el código en Thumb llama con bl/blx y el enlazador pone el cambio de modo (los dos símbolos son %function);
 * bx lr vuelve al modo de quien llamó (bit 0 de lr). */
    .syntax unified
    .arch armv7-a
    .fpu vfpv3-d16
    .arm
    .text

    .globl coro_switch
    .type coro_switch, %function
    .align 2
coro_switch:
    vmrs    r3, fpscr
    push    {r3-r11, lr}
    vpush   {d8-d15}
    str     sp, [r0]            /* *save_sp = sp */
    mov     sp, r1              /* sp = load_sp */
    vpop    {d8-d15}
    pop     {r3-r11, lr}
    vmsr    fpscr, r3
    bx      lr
    .size coro_switch, .-coro_switch

    .globl coro_trampoline
    .type coro_trampoline, %function
    .align 2
coro_trampoline:
    /* sp = tope de la pila (alineado a 8: marco_inicial) */
    mov     r0, r5
    blx     r4                  /* run(c): r4 puede ser Thumb (bit 0) */
    mov     r0, r5
    bl      coro_finished       /* no vuelve */
    udf     #0
    .size coro_trampoline, .-coro_trampoline

    .section .note.GNU-stack,"",%progbits
