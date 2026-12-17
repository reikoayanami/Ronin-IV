/* RKO (09/10/26 22:42) — T5.58: game/code_80148418.c (0x80148418-0x8014849C, G4NJDA; dos ayudantes del hueco entre code_80114b74.c y code_8014cb78.c que comparten los efectos de personaje (29 y 11 llamadores); sin parches de SCON4 en el tramo; decomp propio desde el asm de GNT4): fn_80148418 (¿juego en pausa?) y fn_80148434 (flags de fin del efecto). En el DOL, su asm original; en el port, su C. */
#include "guest/gmem.h"
#include "game/cxx.h"

EXTERN_C_BEGIN
EXTERN_C_END

#if defined(__MWERKS__)
extern u8 lbl_80222FB0[];
void fn_80148418();
void fn_80148434();

asm void fn_80148418() {
    nofralloc
    lis r3, lbl_80222FB0@ha
    addi r3, r3, lbl_80222FB0@l
    lha r3, 0x0(r3)
    neg r0, r3
    or r0, r0, r3
    srwi r3, r0, 31
    blr
}

asm void fn_80148434() {
    nofralloc
    lwz r5, 0x0(r4)
    rlwinm. r0, r5, 0, 24, 24
    beq lbl_8014845C
    lwz r0, 0x128(r3)
    clrrwi. r0, r0, 30
    bne lbl_8014845C
    rlwinm r0, r5, 0, 25, 23
    li r3, 0x1
    stw r0, 0x0(r4)
    blr
lbl_8014845C:
    rlwinm. r0, r5, 0, 18, 18
    beq lbl_80148478
    lwz r0, 0x0(r4)
    li r3, 0x1
    rlwinm r0, r0, 0, 19, 17
    stw r0, 0x0(r4)
    blr
lbl_80148478:
    rlwinm. r0, r5, 0, 17, 17
    beq lbl_80148494
    lwz r0, 0x0(r4)
    li r3, 0x2
    rlwinm r0, r0, 0, 18, 16
    stw r0, 0x0(r4)
    blr
lbl_80148494:
    li r3, 0x0
    blr
}

#else
/* RKO (09/10/26 22:43) — T5.58: C del port de los dos ayudantes, desde el asm. Los llaman las tareas de los efectos de
 * personaje (fn_8014E17C y vecinas) antes de avanzar. */
extern gs16 lbl_80222FB0;   /* pausa del juego (SlibPause, +0) */

s32 fn_80148418(void);
s32 fn_80148434(void* chr, void* t);

#define W32(p, o) (((gu32*)((u8*)(p) + (o)))->v)

/* 1 si el juego está en pausa (neg | or >> 31 sobre el s16: distinto de 0) */
s32 fn_80148418(void) {
    return lbl_80222FB0.v != 0;
}

/* flags de fin del efecto t (+0x0) del personaje chr, por orden: 0x80 con los dos bits altos de chr+0x128 a 0 → lo quita
 * y da 1 (chr solo se lee con 0x80); 0x2000 → lo quita y da 1; 0x4000 → lo quita y da 2; si no, 0. Las dos últimas
 * releen +0x0 antes de escribir, como el asm. */
s32 fn_80148434(void* chr, void* t) {
    u32 f = W32(t, 0x0);

    if ((f & 0x80) && !(W32(chr, 0x128) & 0xC0000000)) {
        W32(t, 0x0) = f & ~0x80u;
        return 1;
    }
    if (f & 0x2000) {
        W32(t, 0x0) = W32(t, 0x0) & ~0x2000u;
        return 1;
    }
    if (f & 0x4000) {
        W32(t, 0x0) = W32(t, 0x0) & ~0x4000u;
        return 2;
    }
    return 0;
}
#endif
