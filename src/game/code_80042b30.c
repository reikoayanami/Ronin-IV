/* RKO (04/10/26 08:54) — T5.53: game/code_80042b30.c (0x80042B30-0x80042C40, G4NJDA; trozo sin nombre en el hueco entre chr_phys.c y code_80042c40.c, sin parches de SCON4; decomp propio desde el asm de GNT4): fn_80042B30, fn_80042B58 y fn_80042BAC (3 funciones). En el DOL, su asm original; en el port, C de lo que se alcanza. */
#include "guest/gmem.h"
#include "game/cxx.h"

EXTERN_C_BEGIN
EXTERN_C_END

#if defined(__MWERKS__)

void fn_80042B30();
void fn_80042B58();
void fn_80042BAC();

asm void fn_80042B30() {
    nofralloc
    li r0, 0x0
    sth r0, 0x3bc(r3)
    sth r0, 0x3be(r3)
    sth r0, 0x3c0(r3)
    sth r0, 0x3c2(r3)
    sth r0, 0x3c4(r3)
    sth r0, 0x3c6(r3)
    sth r0, 0x3c8(r3)
    sth r0, 0x3ca(r3)
    blr
}

asm void fn_80042B58() {
    nofralloc
    li r0, 0x0
    sth r0, 0xa8(r3)
    sth r0, 0xaa(r3)
    sth r0, 0xac(r3)
    sth r0, 0x88(r3)
    sth r0, 0x8a(r3)
    sth r0, 0x8c(r3)
    sth r0, 0x8e(r3)
    sth r0, 0x90(r3)
    sth r0, 0x92(r3)
    sth r0, 0x94(r3)
    sth r0, 0x96(r3)
    sth r0, 0x98(r3)
    sth r0, 0x9a(r3)
    sth r0, 0x9c(r3)
    sth r0, 0x9e(r3)
    sth r0, 0xa0(r3)
    sth r0, 0xa2(r3)
    sth r0, 0xa4(r3)
    sth r0, 0xa6(r3)
    blr
}

asm void fn_80042BAC() {
    nofralloc
    li r4, 0x0
    li r0, 0x64
    stw r4, 0x0(r3)
    stw r0, 0x40(r3)
    stw r4, 0x4(r3)
    stw r0, 0x44(r3)
    stw r4, 0x8(r3)
    stw r0, 0x48(r3)
    stw r4, 0xc(r3)
    stw r0, 0x4c(r3)
    stw r4, 0x10(r3)
    stw r0, 0x50(r3)
    stw r4, 0x14(r3)
    stw r0, 0x54(r3)
    stw r4, 0x18(r3)
    stw r0, 0x58(r3)
    stw r4, 0x1c(r3)
    stw r0, 0x5c(r3)
    stw r4, 0x20(r3)
    stw r0, 0x60(r3)
    stw r4, 0x24(r3)
    stw r0, 0x64(r3)
    stw r4, 0x28(r3)
    stw r0, 0x68(r3)
    stw r4, 0x2c(r3)
    stw r0, 0x6c(r3)
    stw r4, 0x30(r3)
    stw r0, 0x70(r3)
    stw r4, 0x34(r3)
    stw r0, 0x74(r3)
    stw r4, 0x38(r3)
    stw r0, 0x78(r3)
    stw r4, 0x3c(r3)
    stw r0, 0x7c(r3)
    stw r4, 0x80(r3)
    stw r4, 0x84(r3)
    blr
}

#else
/* RKO (04/10/26 09:16) — T5.53: C del port de code_80042b30.c, escrito desde el asm de GNT4: reinicio de los historiales
 * de mando del personaje (fn_80042AC4 de chr_phys.c y get_chr_action). */
#define CU16(c, o) (((gu16*)((u8*)(c) + (o)))->v)
#define CU32(c, o) (((gu32*)((u8*)(c) + (o)))->v)

/* RKO (04/10/26 09:16) — T5.53: las 8 medias palabras de botones del personaje (+0x3BC…+0x3CA) a 0. El asm las toma de
 * r3 (el personaje), aunque chr_phys.c la declara sin argumentos (ver followups de T5.53). */
void fn_80042B30(void* cp) {
    u8* c = (u8*)cp;

    CU16(c, 0x3BC) = 0;
    CU16(c, 0x3BE) = 0;
    CU16(c, 0x3C0) = 0;
    CU16(c, 0x3C2) = 0;
    CU16(c, 0x3C4) = 0;
    CU16(c, 0x3C6) = 0;
    CU16(c, 0x3C8) = 0;
    CU16(c, 0x3CA) = 0;
}

/* RKO (04/10/26 09:16) — T5.53: contadores de la entrada (+0x30C del personaje): +0xA8…+0xAC y +0x88…+0xA6 a 0 (medias
 * palabras), en el orden del asm. */
void fn_80042B58(void* hp) {
    u8* h = (u8*)hp;
    u32 o;

    CU16(h, 0xA8) = 0;
    CU16(h, 0xAA) = 0;
    CU16(h, 0xAC) = 0;
    for (o = 0x88; o <= 0xA6; o += 2) CU16(h, o) = 0;
}

/* RKO (04/10/26 09:16) — T5.53: 16 pares (contador +0x0 = 0, tiempo +0x40 = 100) y +0x80/+0x84 a 0. */
void fn_80042BAC(void* hp) {
    u8* h = (u8*)hp;
    u32 o;

    for (o = 0; o < 0x40; o += 4) {
        CU32(h, o) = 0;
        CU32(h, o + 0x40) = 0x64;
    }
    CU32(h, 0x80) = 0;
    CU32(h, 0x84) = 0;
}
#endif
