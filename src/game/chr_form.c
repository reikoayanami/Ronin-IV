/* RKO (27/09/26 13:51) — T5.31: trozo de una TU sin nombre (0x8001AD0C-0x8001B09C, G4NJDA): formas del personaje. El chr_p
 * tiene 4 ranuras de forma de 0x30 B en +0x4C (el script del personaje deja en cada una su modelo, +4, su reproductor de
 * movimiento, +0xC, y sus listas de huesos dinámicos, +0x14/+0x18); transform_chr_model elige una y la copia al
 * personaje (+0x10C ranura, +0x110 modelo, +0x114 movimiento, +0x16C/+0x170 huesos), pasando el estado del modelo
 * anterior al nuevo. Con forma -1 (chr_init) se elige la 0. */
#include "guest/gmem.h"
#include "game/cxx.h"

EXTERN_C_BEGIN
s32 is_chakra_negative(u8* c);
void fn_8002C6E0(u8* c);
void fn_80060ABC(u8* c);
void fn_80060AA0(u8* c);
void fn_80060A80(u8* c);
void fn_8009FD8C(void* model, void* v);
void fn_80067C50(u8* node, int mode);
void fn_800652F8(void* model, void* prev, s32 x);
void fn_8006E480(void* p, void* prev, s32 a, s32 b, s32 c);
void fn_801154F4(u8* c, s32 a, s32 b, s32 d, f32 x);
void damage_rumble_if_not_cpu(u8* c, s32 a, s32 b);
void transform_chr_model(u8* c, s32 form);
extern gf32 lbl_802784E8;

typedef struct ChrForms {
    u8 pad[0x4C];
    u8 form[4][0x30];          /* 0x4C */
} ChrForms;

#define CU32(o) (((gu32*)(c + (o)))->v)
#define CS32(o) (((gs32*)(c + (o)))->v)
#define FU32(o) (((gu32*)(f + (o)))->v)

/* ¿puede transformarse ahora? */
s32 fn_8001AD0C(u8* c) {
    s32 ok = 0;

    if (CU32(0x130) & 0x810001) {
        return 0;
    }
    if (is_chakra_negative(c) != 0) {
        return 0;
    }
    if (CU32(0x128) & 0x80000000) {
        return 0;
    }
    if (CU32(0x854) & 8) {
        ok = 1;
        CU32(0x28C) = 0;
        CU32(0x290) = 0;
    }
    return ok;
}

/* volver a la forma 0 */
void fn_8001ADA4(u8* c) {
    CU32(0x148) &= ~0x8000;
    CU32(0x854) = 1;
    CU32(0x290) = 0;
    transform_chr_model(c, 0);
    fn_8002C6E0(c);
    fn_80060ABC(c);
    fn_80060AA0(c);
    fn_80060A80(c);
}

#if defined(__MWERKS__)
/* NONMATCHING en C: diferencias de registros/estructura tras el tope de 15 min. El DOL usa el asm original; el port, el C. */
asm void transform_chr_model(u8* c, s32 form) {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    stw r0, 0x34(r1)
    stw r31, 0x2c(r1)
    mr r31, r4
    stw r30, 0x28(r1)
    stw r29, 0x24(r1)
    stw r28, 0x20(r1)
    mr r28, r3
    lwz r0, 0x24(r3)
    lwz r30, 0x110(r3)
    cmpw r31, r0
    lwz r29, 0x114(r3)
    beq lbl_8001B03C
    li r0, 0x0
    addi r4, r1, 0xc
    stw r0, 0xc(r1)
    stw r0, 0x10(r1)
    lwz r3, 0x110(r28)
    bl fn_8009FD8C
    lwz r3, 0x854(r28)
    li r0, -0x1007
    and r0, r3, r0
    stw r0, 0x854(r28)
    lwz r0, 0x854(r28)
    andi. r0, r0, 0x3dff
    stw r0, 0x854(r28)
    lwz r0, 0x1c(r28)
    cmpwi r0, 0x18
    beq lbl_8001AEB8
    bge lbl_8001AF08
    cmpwi r0, 0x11
    beq lbl_8001AE98
    b lbl_8001AF08
lbl_8001AE98:
    cmpwi r31, -0x1
    beq lbl_8001AEAC
    clrlwi r0, r31, 31
    stw r0, 0x24(r28)
    b lbl_8001AF10
lbl_8001AEAC:
    li r0, 0x0
    stw r0, 0x24(r28)
    b lbl_8001AF10
lbl_8001AEB8:
    cmpwi r31, -0x1
    beq lbl_8001AECC
    clrlwi r0, r31, 31
    stw r0, 0x24(r28)
    b lbl_8001AED4
lbl_8001AECC:
    li r0, 0x0
    stw r0, 0x24(r28)
lbl_8001AED4:
    lwz r0, 0x12c(r28)
    rlwinm. r0, r0, 0, 2, 2
    bne lbl_8001AEEC
    lwz r0, 0x0(r28)
    rlwinm. r0, r0, 0, 27, 27
    beq lbl_8001AF10
lbl_8001AEEC:
    lfs f1, lbl_802784E8(r2)
    mr r3, r28
    li r4, 0x4
    li r5, 0x0
    li r6, 0x400
    bl fn_801154F4
    b lbl_8001AF10
lbl_8001AF08:
    li r0, 0x0
    stw r0, 0x24(r28)
lbl_8001AF10:
    lwz r0, 0x24(r28)
    mulli r3, r0, 0x30
    addi r31, r3, 0x4c
    add r31, r28, r31
    stw r31, 0x10c(r28)
    lwz r3, 0x854(r28)
    lwz r0, 0x0(r31)
    andi. r3, r3, 0x3dff
    or r0, r3, r0
    stw r0, 0x854(r28)
    lwz r0, 0x20(r31)
    stw r0, 0x858(r28)
    lwz r0, 0x24(r31)
    stw r0, 0x85c(r28)
    lwz r0, 0x28(r31)
    stw r0, 0x860(r28)
    lwz r0, 0x2c(r31)
    stw r0, 0x864(r28)
    lwz r3, 0x16c(r28)
    cmplwi r3, 0x0
    beq lbl_8001AF6C
    li r4, 0x0
    bl fn_80067C50
lbl_8001AF6C:
    lwz r3, 0x170(r28)
    cmplwi r3, 0x0
    beq lbl_8001AF80
    li r4, 0x0
    bl fn_80067C50
lbl_8001AF80:
    lwz r0, 0x4(r31)
    addi r4, r1, 0x8
    stw r0, 0x110(r28)
    lwz r0, 0x14(r31)
    stw r0, 0x16c(r28)
    lwz r0, 0x18(r31)
    stw r0, 0x170(r28)
    lwz r0, 0xc(r31)
    stw r0, 0x114(r28)
    lwz r3, 0x38(r28)
    lwz r0, 0x10c(r28)
    lwz r3, 0x1c(r3)
    stw r0, 0x28(r3)
    lwz r3, 0x38(r28)
    lwz r0, 0x4(r31)
    lwz r3, 0x1c(r3)
    stw r0, 0x24(r3)
    lwz r3, 0x38(r28)
    lwz r0, 0xc(r31)
    lwz r3, 0x1c(r3)
    stw r0, 0x20(r3)
    lwz r0, 0x984(r28)
    stw r0, 0x8(r1)
    lwz r3, 0x110(r28)
    bl fn_8009FD8C
    lwz r3, 0x16c(r28)
    cmplwi r3, 0x0
    beq lbl_8001AFF8
    li r4, 0x1
    bl fn_80067C50
lbl_8001AFF8:
    lwz r3, 0x170(r28)
    cmplwi r3, 0x0
    beq lbl_8001B00C
    li r4, 0x1
    bl fn_80067C50
lbl_8001B00C:
    cmplwi r30, 0x0
    beq lbl_8001B03C
    lwz r3, 0x110(r28)
    mr r4, r30
    li r5, 0x4
    bl fn_800652F8
    lwz r3, 0x114(r28)
    mr r4, r29
    li r5, 0x3
    li r6, 0x8
    li r7, 0x15
    bl fn_8006E480
lbl_8001B03C:
    lwz r0, 0x34(r1)
    lwz r31, 0x2c(r1)
    lwz r30, 0x28(r1)
    lwz r29, 0x24(r1)
    lwz r28, 0x20(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}
#else
void transform_chr_model(u8* c, s32 form) {
    u8* f;
    u32 prev_model;
    u32 prev_mot;
    u32 tmp[2];                 /* ceros: el orden de bytes da igual */
    gu32 tmp2;

    prev_model = CU32(0x110);
    prev_mot = CU32(0x114);
    if (form != CS32(0x24)) {
        tmp[0] = 0;
        tmp[1] = 0;
        fn_8009FD8C(DP(void, CU32(0x110)), tmp);
        CU32(0x854) &= ~0x1006;
        CU32(0x854) &= 0x3DFF;
        switch (CS32(0x1C)) {
        case 0x11:
            if (form != -1) {
                CS32(0x24) = form & 1;
            } else {
                CS32(0x24) = 0;
            }
            break;
        case 0x18:
            if (form != -1) {
                CS32(0x24) = form & 1;
            } else {
                CS32(0x24) = 0;
            }
            if ((CU32(0x12C) & 0x20000000) || (CU32(0x0) & 0x10)) {
                fn_801154F4(c, 4, 0, 0x400, lbl_802784E8.v);
            }
            break;
        default:
            CS32(0x24) = 0;
            break;
        }
        f = ((ChrForms*)c)->form[CS32(0x24)];
        CU32(0x10C) = GADDR(f);
        CU32(0x854) = (CU32(0x854) & 0x3DFF) | FU32(0x0);
        CU32(0x858) = FU32(0x20);
        CU32(0x85C) = FU32(0x24);
        CU32(0x860) = FU32(0x28);
        CU32(0x864) = FU32(0x2C);
        if (CU32(0x16C) != 0) {
            fn_80067C50(DP(u8, CU32(0x16C)), 0);
        }
        if (CU32(0x170) != 0) {
            fn_80067C50(DP(u8, CU32(0x170)), 0);
        }
        CU32(0x110) = FU32(0x4);
        CU32(0x16C) = FU32(0x14);
        CU32(0x170) = FU32(0x18);
        CU32(0x114) = FU32(0xC);
        ((gu32*)(DP(u8, ((gu32*)(DP(u8, CU32(0x38)) + 0x1C))->v) + 0x28))->v = CU32(0x10C);
        ((gu32*)(DP(u8, ((gu32*)(DP(u8, CU32(0x38)) + 0x1C))->v) + 0x24))->v = FU32(0x4);
        ((gu32*)(DP(u8, ((gu32*)(DP(u8, CU32(0x38)) + 0x1C))->v) + 0x20))->v = FU32(0xC);
        tmp2.v = CU32(0x984);
        fn_8009FD8C(DP(void, CU32(0x110)), (void*)&tmp2);
        if (CU32(0x16C) != 0) {
            fn_80067C50(DP(u8, CU32(0x16C)), 1);
        }
        if (CU32(0x170) != 0) {
            fn_80067C50(DP(u8, CU32(0x170)), 1);
        }
        if (prev_model != 0) {
            fn_800652F8(DP(void, CU32(0x110)), DP(void, prev_model), 4);
            fn_8006E480(DP(void, CU32(0x114)), DP(void, prev_mot), 3, 8, 0x15);
        }
    }
}
#endif

void fn_8001B05C(u8* c, s32 x) {
    switch (x) {
    case 0:
        CU32(0x854) |= 8;
        damage_rumble_if_not_cpu(c, 0, 0x3C);
        break;
    }
}
EXTERN_C_END
