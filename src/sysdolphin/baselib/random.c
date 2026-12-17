/* RKO (27/09/26 15:50) — T5.39: sysdolphin/baselib/random.c (0x801CCDC8-0x801CCE8C, G4NJDA; decomp propio desde el asm de GNT4, sin el C de gnt4): generador congruencial de HSD (semilla · 0x343FD + 0x269EC3; los 16 bits altos). En el DOL, su asm original; en el port, C. */
#include "guest/gmem.h"
#include "game/cxx.h"

EXTERN_C_BEGIN
EXTERN_C_END

#if defined(__MWERKS__)
extern u8 lbl_80276F00[8];
extern const gf32 lbl_8027C270;
extern const gf64 lbl_8027C278;
void HSD_Rand();
void HSD_Randf();
void HSD_Randi();

asm void HSD_Rand() {
    nofralloc
    lwz r4, lbl_80276F00(r13)
    lis r3, 0x3
    addi r0, r3, 0x43fd
    lwz r3, 0x0(r4)
    mullw r3, r3, r0
    addis r3, r3, 0x27
    subi r0, r3, 0x613d
    stw r0, 0x0(r4)
    lwz r3, lbl_80276F00(r13)
    lwz r0, 0x0(r3)
    srwi r3, r0, 16
    blr
}

asm void HSD_Randf() {
    nofralloc
    stwu r1, -0x10(r1)
    lis r3, 0x3
    lis r0, 0x4330
    lfd f2, lbl_8027C278(r2)
    lwz r5, lbl_80276F00(r13)
    addi r3, r3, 0x43fd
    stw r0, 0x8(r1)
    lwz r4, 0x0(r5)
    lfs f0, lbl_8027C270(r2)
    mullw r3, r4, r3
    addis r3, r3, 0x27
    subi r0, r3, 0x613d
    stw r0, 0x0(r5)
    lwz r3, lbl_80276F00(r13)
    lwz r0, 0x0(r3)
    srwi r0, r0, 16
    stw r0, 0xc(r1)
    lfd f1, 0x8(r1)
    fsubs f1, f1, f2
    fdivs f1, f1, f0
    addi r1, r1, 0x10
    blr
}

asm void HSD_Randi() {
    nofralloc
    lwz r5, lbl_80276F00(r13)
    lis r4, 0x3
    addi r0, r4, 0x43fd
    lwz r4, 0x0(r5)
    mullw r4, r4, r0
    addis r4, r4, 0x27
    subi r0, r4, 0x613d
    stw r0, 0x0(r5)
    lwz r4, lbl_80276F00(r13)
    lwz r0, 0x0(r4)
    srwi r0, r0, 16
    mullw r0, r3, r0
    srawi r0, r0, 16
    addze r3, r0
    blr
}

#else
/* RKO (27/09/26 15:51) — T5.39: C del port, escrito desde el asm de GNT4. */
extern gu32 lbl_80276F00;           /* puntero a la semilla */
extern gf32 lbl_8027C270;           /* 65536.0 */

static u32 rand_step(void) {
    gu32* seed = DP(gu32, lbl_80276F00.v);

    seed->v = seed->v * 0x343FDu + 0x269EC3u;
    return DP(gu32, lbl_80276F00.v)->v >> 16;
}

u32 HSD_Rand(void) { return rand_step(); }

/* [0, 1) */
f32 HSD_Randf(void) {
    f32 r = (f32)(f64)rand_step();

    return r / lbl_8027C270.v;
}

/* [0, n) */
s32 HSD_Randi(s32 n) { return (s32)(n * rand_step()) / 65536; }
#endif
