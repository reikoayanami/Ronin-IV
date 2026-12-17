/* RKO (27/09/26 15:46) — T5.39: trozo sin nombre (0x801078D8-0x80107C60, G4NJDA): proyectiles de los efectos (5 listas; recorrerlas con un filtro de la tabla lbl_80213478 y borrar los que cumplen). En el DOL, su asm original; en el port, C. */
/* RKO (02/10/26 14:08) — T5.47: la TU llega ahora hasta 0x8010A6AC e incluye create_projectile … fn_80109DA8 (creación de proyectiles, accesores de los grupos 0x46-0x50 de la VM, set_current_projectile y vecinas). En el DOL, su asm original; en el port, C. */
#include "guest/gmem.h"
#include "game/cxx.h"

EXTERN_C_BEGIN
EXTERN_C_END

#if defined(__MWERKS__)
void F_LoadMalloc();
void HSD_Rand();
void M_Alloc_Full();
void PSMTXConcat();
void PSMTXCopy();
void PSMTXIdentity();
void PSMTXMultVec();
void PSMTXRotTrig();
void PSVECMag();
void SLIB_M_Free__FUlPv();
void fn_80012CF8();
void fn_80062090();
void fn_80063EE4();
void fn_80064C0C();
void fn_80065CA4();
void fn_80067A88();
void fn_80067C50();
void fn_80067D14();
void fn_80067D6C();
void fn_8006BE8C();
void fn_800E413C();
void fn_80102A28();
void fn_80103088();
void fn_8010335C();
void fn_8010C448();
void fn_8010D708();
void fn_8010F304();
void fn_8010F548();
void fn_8010F57C();
void fn_80114B0C();
void fn_801D8520();
extern u8 lbl_80202CC8[];
extern u8 lbl_80202D64[];
extern u8 lbl_80213478[];
extern u8 lbl_80222BA8[];
extern u8 lbl_8022342C[];
extern u8 lbl_802261C8[];
extern u8 lbl_802261D8[];
extern u8 lbl_80228F28[];
extern u8 lbl_80243578[];
extern u8 lbl_802435B4[];
extern u8 lbl_802435E8[];
extern u8 lbl_80243650[];
extern u8 lbl_80243A50[];
extern u8 lbl_8027703C[4];
extern u8 lbl_802773B0[4];
extern u8 lbl_802773B4[4];
extern u8 lbl_802773B8[4];
extern u8 lbl_802773BC[4];
extern u8 lbl_802773C0[8];
extern u8 lbl_80277418[4];
extern u8 lbl_8027741C[4];
extern const gf64 lbl_8027A2A8;
extern const gf32 lbl_8027A2B8;
extern const gf64 lbl_8027A2C0;
extern const gf32 lbl_8027A2C8;
extern const gf32 lbl_8027A2CC;
extern const gf32 lbl_8027A2D0;
extern const gf32 lbl_8027A2D4;
extern const gf32 lbl_8027A2D8;
extern const gf32 lbl_8027A2DC;
extern const gf32 lbl_8027A2E4;
extern const gf64 lbl_8027A2E8;
extern const gf32 lbl_8027A2F0;
extern const gf32 lbl_8027A2F4;
extern const gf32 lbl_8027A2F8;
extern const gf64 lbl_8027A300;
extern const gf32 lbl_8027A308;
extern const gf64 lbl_8027A310;
extern const gf64 lbl_8027A318;
extern const gf32 lbl_8027A320;
extern const gf64 lbl_8027A328;
void memset();
void read_projectile();
void fn_801078D8();
void call_zz_8010d708_();
void fn_80107958();
void fn_8010797C();
void fn_80107A04();
void fn_80107A94();
void fn_80107AA0();
void get_projectiles();
void fn_80107BD4();
void create_projectile();
void spawn_projectile();
void fn_801080FC();
void fn_801083B0();
void fn_801083D0();
void fn_80108408();
void fn_80108414();
void fn_8010842C();
void fn_80108438();
void fn_80108444();
void fn_80108450();
void fn_801084AC();
void fn_801084B8();
void fn_801084C4();
void fn_801084D8();
void fn_801084EC();
void fn_80108500();
void fn_80108584();
void fn_8010859C();
void fn_801085B4();
void fn_801085F8();
void fn_80108660();
void fn_80108674();
void fn_80108718();
void fn_801087B0();
void fn_801087BC();
void fn_801087E4();
void fn_80108824();
void fn_8010884C();
void fn_80108BE0();
void fn_80108BF4();
void fn_80108C18();
void fn_80108C7C();
void fn_80108C98();
void fn_80108D1C();
void fn_80108D6C();
void fn_80108DAC();
void fn_80108F38();
void fn_80108F4C();
void fn_80108F60();
void fn_80108F74();
void fn_80108F88();
void fn_80108F9C();
void fn_80108FB0();
void fn_80108FC0();
void fn_80108FD4();
void fn_80108FE8();
void fn_80108FF4();
void fn_80109004();
void fn_80109018();
void fn_8010902C();
void fn_80109038();
void fn_80109048();
void fn_8010905C();
void fn_80109070();
void fn_8010907C();
void fn_8010908C();
void fn_801090A0();
void fn_801090B4();
void fn_801090C0();
void fn_801090D0();
void fn_801090E4();
void fn_801090F8();
void fn_80109104();
void fn_80109114();
void fn_80109128();
void fn_8010913C();
void fn_80109148();
void fn_80109254();
void fn_80109278();
void fn_801092F0();
void fn_80109300();
void fn_80109324();
void fn_80109370();
void set_current_projectile();
void fn_801093B8();
void fn_80109418();
void fn_80109434();
void fn_80109450();
void fn_801094E0();
void fn_801095B0();
void fn_801095D8();
void fn_80109898();
void fn_80109944();
void fn_80109ACC();
void fn_80109DA8();

asm void fn_801078D8() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    lwz r0, lbl_802773B0(r13)
    cmpwi r0, 0x1
    bne lbl_80107928
    lis r3, lbl_802261D8@ha
    addi r3, r3, lbl_802261D8@l
    lwz r0, 0x14(r3)
    cmpwi r0, 0x15
    beq lbl_80107920
    bge lbl_80107914
    cmpwi r0, 0x14
    bge lbl_80107928
    b lbl_80107920
lbl_80107914:
    cmpwi r0, 0x17
    bge lbl_80107920
    b lbl_80107928
lbl_80107920:
    li r3, 0x4
    bl fn_8010797C
lbl_80107928:
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void call_zz_8010d708_() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    bl fn_8010D708
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_80107958() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    li r3, 0x5
    stw r0, 0x14(r1)
    bl fn_8010797C
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_8010797C() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    lis r4, lbl_80213478@ha
    stw r0, 0x24(r1)
    stmw r27, 0xc(r1)
    slwi r30, r3, 2
    addi r31, r4, lbl_80213478@l
    li r27, 0x0
lbl_8010799C:
    mr r3, r27
    bl get_projectiles
    lwz r28, 0x8(r3)
    b lbl_801079D8
lbl_801079AC:
    lwzx r12, r31, r30
    mr r3, r29
    mtctr r12
    bctrl
    cmpwi r3, 0x0
    beq lbl_801079D4
    lwz r12, 0x14(r31)
    mr r3, r29
    mtctr r12
    bctrl
lbl_801079D4:
    lwz r28, 0x8(r28)
lbl_801079D8:
    lwz r29, 0x0(r28)
    cmplwi r29, 0x1
    bne lbl_801079AC
    addi r27, r27, 0x1
    cmpwi r27, 0x5
    blt lbl_8010799C
    lmw r27, 0xc(r1)
    lwz r0, 0x24(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_80107A04() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stmw r27, 0xc(r1)
    mr r27, r3
    mr r29, r4
    bl fn_801093B8
    bl get_projectiles
    lis r4, lbl_80213478@ha
    lwz r28, 0x8(r3)
    slwi r30, r29, 2
    addi r31, r4, lbl_80213478@l
    b lbl_80107A74
lbl_80107A38:
    lbz r3, 0xcc(r29)
    lwz r0, 0x4(r27)
    cmpw r3, r0
    bne lbl_80107A70
    lwzx r12, r31, r30
    mr r3, r29
    mtctr r12
    bctrl
    cmpwi r3, 0x0
    beq lbl_80107A70
    lwz r12, 0x14(r31)
    mr r3, r29
    mtctr r12
    bctrl
lbl_80107A70:
    lwz r28, 0x8(r28)
lbl_80107A74:
    lwz r29, 0x0(r28)
    cmplwi r29, 0x1
    bne lbl_80107A38
    lmw r27, 0xc(r1)
    lwz r0, 0x24(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_80107A94() {
    nofralloc
    lwz r4, lbl_802773B8(r13)
    stw r3, 0xb8(r4)
    blr
}

asm void fn_80107AA0() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    mr r31, r5
    stw r30, 0x18(r1)
    mr r30, r4
    stw r29, 0x14(r1)
    mr. r29, r3
    bne lbl_80107B30
    li r29, 0x0
lbl_80107ACC:
    mr r3, r29
    bl get_projectiles
    lwz r5, 0x8(r3)
    b lbl_80107B14
lbl_80107ADC:
    cmpwi r30, -0x1
    beq lbl_80107AF0
    lha r0, 0xc4(r4)
    cmpw r0, r30
    bne lbl_80107B10
lbl_80107AF0:
    lwz r0, 0xa0(r4)
    lwz r3, 0x88(r4)
    cmplwi r0, 0x0
    beq lbl_80107B10
    stw r31, 0xac(r3)
    stw r31, 0xb4(r3)
    lwz r0, 0xa0(r4)
    stw r0, 0xb8(r3)
lbl_80107B10:
    lwz r5, 0x8(r5)
lbl_80107B14:
    lwz r4, 0x0(r5)
    cmplwi r4, 0x1
    bne lbl_80107ADC
    addi r29, r29, 0x1
    cmpwi r29, 0x5
    blt lbl_80107ACC
    b lbl_80107BA4
lbl_80107B30:
    bl fn_801093B8
    bl get_projectiles
    lwz r5, 0x8(r3)
    b lbl_80107B98
lbl_80107B40:
    cmpwi r30, -0x1
    bne lbl_80107B58
    lbz r3, 0xcc(r4)
    lwz r0, 0x4(r29)
    cmpw r3, r0
    beq lbl_80107B74
lbl_80107B58:
    lha r0, 0xc4(r4)
    cmpw r0, r30
    bne lbl_80107B94
    lbz r3, 0xcc(r4)
    lwz r0, 0x4(r29)
    cmpw r3, r0
    bne lbl_80107B94
lbl_80107B74:
    lwz r0, 0xa0(r4)
    lwz r3, 0x88(r4)
    cmplwi r0, 0x0
    beq lbl_80107B94
    stw r31, 0xac(r3)
    stw r31, 0xb4(r3)
    lwz r0, 0xa0(r4)
    stw r0, 0xb8(r3)
lbl_80107B94:
    lwz r5, 0x8(r5)
lbl_80107B98:
    lwz r4, 0x0(r5)
    cmplwi r4, 0x1
    bne lbl_80107B40
lbl_80107BA4:
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void get_projectiles() {
    nofralloc
    mulli r4, r3, 0xc
    lis r3, lbl_80243578@ha
    addi r0, r3, lbl_80243578@l
    add r3, r0, r4
    blr
}

asm void fn_80107BD4() {
    nofralloc
    cmpwi r4, 0x0
    li r6, 0x1
    bne lbl_80107BF4
    lwz r0, 0x0(r3)
    rlwinm. r0, r0, 0, 14, 14
    bne lbl_80107BF4
    stw r4, lbl_802773B4(r13)
    blr
lbl_80107BF4:
    lwz r5, 0x1c(r3)
    b lbl_80107C4C
lbl_80107BFC:
    cmpwi r4, 0x0
    bge lbl_80107C18
    lwz r0, 0x0(r3)
    rlwinm. r0, r0, 0, 14, 14
    bne lbl_80107C44
    stw r6, lbl_802773B4(r13)
    blr
lbl_80107C18:
    cmpw r6, r4
    bne lbl_80107C44
    lwz r0, 0x0(r3)
    rlwinm. r0, r0, 0, 14, 14
    beq lbl_80107C3C
    li r0, -0x1
    li r3, 0x0
    stw r0, lbl_802773B4(r13)
    blr
lbl_80107C3C:
    stw r4, lbl_802773B4(r13)
    blr
lbl_80107C44:
    lwz r5, 0x8(r5)
    addi r6, r6, 0x1
lbl_80107C4C:
    lwz r3, 0x0(r5)
    cmplwi r3, 0x1
    bne lbl_80107BFC
    li r3, 0x0
    blr
}

asm void create_projectile() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stmw r26, 0x8(r1)
    mr r28, r5
    lis r5, lbl_80243650@ha
    mr r27, r4
    slwi r30, r28, 2
    mr r26, r3
    addi r31, r5, lbl_80243650@l
    lwzx r4, r31, r30
    lwz r3, 0x0(r4)
    cmplwi r3, 0x0
    bne lbl_80107CA0
    li r29, 0x0
    b lbl_80107CAC
lbl_80107CA0:
    lwz r0, 0x0(r3)
    addi r29, r3, 0x4
    stw r0, 0x0(r4)
lbl_80107CAC:
    cmplwi r29, 0x0
    bne lbl_80107CBC
    li r3, 0x0
    b lbl_80107D0C
lbl_80107CBC:
    mr r3, r29
    li r4, 0x0
    li r5, 0x204
    bl memset
    mr r3, r29
    mr r4, r26
    mr r6, r27
    mr r7, r28
    li r5, 0x0
    bl read_projectile
    cmpwi r3, 0x0
    bne lbl_80107D08
    lwzx r5, r31, r30
    subi r4, r29, 0x4
    li r3, 0x0
    lwz r0, 0x0(r5)
    stw r0, -0x4(r29)
    stw r4, 0x0(r5)
    b lbl_80107D0C
lbl_80107D08:
    mr r3, r29
lbl_80107D0C:
    lmw r26, 0x8(r1)
    lwz r0, 0x24(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void spawn_projectile() {
    nofralloc
    stwu r1, -0x40(r1)
    mflr r0
    lis r10, lbl_80243578@ha
    stw r0, 0x44(r1)
    stmw r18, 0x8(r1)
    mr. r28, r3
    mr r18, r4
    mr r29, r5
    mr r30, r6
    mr r24, r7
    mr r31, r8
    mr r19, r9
    addi r27, r10, lbl_80243578@l
    li r25, 0x0
    bne lbl_80107D64
    li r3, 0x0
    b lbl_801080E8
lbl_80107D64:
    cmpwi r31, 0x2
    beq lbl_80107DC4
    bge lbl_80107D80
    cmpwi r31, 0x0
    beq lbl_80107D90
    bge lbl_80107DB0
    b lbl_80107E08
lbl_80107D80:
    cmpwi r31, 0x4
    beq lbl_80107D90
    bge lbl_80107E08
    b lbl_80107DDC
lbl_80107D90:
    lwz r0, 0x4(r28)
    mr r3, r28
    li r20, 0x0
    mr r22, r0
    mr r23, r0
    bl fn_801093B8
    mr r21, r3
    b lbl_80107E10
lbl_80107DB0:
    lwz r22, 0x4(r28)
    li r23, 0xc
    li r20, 0x1
    li r21, 0x4
    b lbl_80107E10
lbl_80107DC4:
    lwz r22, 0x4(r28)
    li r23, 0xc
    li r20, 0x1
    bl fn_801093B8
    mr r21, r3
    b lbl_80107E10
lbl_80107DDC:
    lwz r4, 0x954(r28)
    cmplwi r4, 0x0
    bne lbl_80107DF0
    li r3, 0x0
    b lbl_801080E8
lbl_80107DF0:
    lwz r22, 0x4(r28)
    li r20, 0x0
    lwz r23, 0x4(r4)
    bl fn_801093B8
    mr r21, r3
    b lbl_80107E10
lbl_80107E08:
    li r3, 0x0
    b lbl_801080E8
lbl_80107E10:
    cmpwi r30, -0x1
    beq lbl_80107E48
    slwi r0, r23, 2
    addi r3, r27, 0x70
    lwzx r3, r3, r0
    slwi r0, r30, 2
    li r4, -0x1
    lwzx r26, r3, r0
    mr r3, r26
    bl fn_80107BD4
    mr. r25, r3
    bne lbl_80107E48
    li r3, 0x0
    b lbl_801080E8
lbl_80107E48:
    mr r3, r18
    mr r4, r24
    mr r5, r23
    bl create_projectile
    mr. r24, r3
    bne lbl_80107E68
    li r3, 0x0
    b lbl_801080E8
lbl_80107E68:
    li r0, 0x0
    cmplwi r25, 0x0
    stw r0, 0xb8(r24)
    stw r31, 0xb4(r24)
    stw r20, 0x9c(r24)
    sth r29, 0xc4(r24)
    stw r28, 0xc8(r24)
    stb r22, 0xcc(r24)
    lwz r3, lbl_802773BC(r13)
    addi r0, r3, 0x1
    stw r0, lbl_802773BC(r13)
    stw r0, 0xd0(r24)
    stb r23, 0xd4(r24)
    beq lbl_80107F58
    lis r3, 0x1
    lwz r4, 0x0(r25)
    addi r0, r3, 0x881
    clrlwi r5, r19, 24
    and r0, r4, r0
    lis r3, fn_80064C0C@ha
    stw r0, 0x0(r25)
    addi r4, r3, fn_80064C0C@l
    li r6, 0x80
    lwz r0, 0x0(r25)
    oris r0, r0, 0x2
    stw r0, 0x0(r25)
    lwz r0, 0x0(r25)
    clrrwi r0, r0, 1
    stw r0, 0x0(r25)
    lwz r3, 0x30(r25)
    bl fn_801D8520
    slwi r0, r23, 2
    addi r3, r27, 0x3c
    lwzx r5, r3, r0
    slwi r4, r30, 2
    lwz r0, lbl_802773B4(r13)
    lis r3, lbl_80202CC8@ha
    lwzx r6, r5, r4
    slwi r5, r29, 1
    slwi r0, r0, 2
    addi r4, r3, lbl_80202CC8@l
    add r3, r6, r0
    li r7, 0x0
    lwz r0, -0x4(r3)
    li r6, 0x0
    stw r0, 0x58(r24)
    b lbl_80107F4C
lbl_80107F24:
    lwz r3, 0x58(r24)
    addi r7, r7, 0x1
    lwz r3, 0x3c(r3)
    lwzx r0, r3, r6
    rlwinm r0, r0, 0, 31, 29
    stwx r0, r3, r6
    lwzx r0, r3, r6
    rlwinm r0, r0, 0, 15, 13
    stwx r0, r3, r6
    addi r6, r6, 0x40
lbl_80107F4C:
    lhax r0, r4, r5
    cmpw r7, r0
    blt lbl_80107F24
lbl_80107F58:
    stw r25, 0xd8(r24)
    mr r3, r26
    li r4, 0x0
    bl fn_80107BD4
    stw r3, 0xdc(r24)
    lis r3, lbl_802261D8@ha
    li r5, 0x0
    li r0, -0x1
    stw r28, 0x60(r24)
    addi r3, r3, lbl_802261D8@l
    cmpwi r31, 0x4
    stw r5, 0x64(r24)
    stw r0, 0x18(r24)
    stw r5, 0x28(r24)
    lwz r4, 0x221c(r3)
    lwz r3, 0x34(r4)
    addi r0, r3, 0x1
    stw r0, 0x34(r4)
    stw r0, 0x2c(r24)
    stw r24, 0x6c(r24)
    stw r5, 0x4(r24)
    stw r5, 0x0(r24)
    beq lbl_80107FB8
    b lbl_801080AC
lbl_80107FB8:
    cmpwi r29, 0x25
    beq lbl_801080A4
    bge lbl_801080AC
    cmpwi r29, 0x24
    bge lbl_80107FD0
    b lbl_801080AC
lbl_80107FD0:
    lbz r0, 0xcc(r24)
    lis r3, lbl_80243A50@ha
    addi r4, r3, lbl_80243A50@l
    li r6, 0x0
    mulli r0, r0, 0x48
    lwzx r0, r4, r0
    cmpwi r0, 0x0
    bne lbl_80107FF8
    stb r6, 0x1f4(r24)
    li r5, 0x1
lbl_80107FF8:
    lbz r0, 0xcc(r24)
    li r6, 0x1
    mulli r0, r0, 0x48
    add r3, r4, r0
    lwz r0, 0x4(r3)
    cmpwi r0, 0x0
    bne lbl_8010801C
    stb r6, 0x1f4(r24)
    li r5, 0x1
lbl_8010801C:
    lbz r0, 0xcc(r24)
    li r6, 0x2
    mulli r0, r0, 0x48
    add r3, r4, r0
    lwz r0, 0x8(r3)
    cmpwi r0, 0x0
    bne lbl_80108040
    stb r6, 0x1f4(r24)
    li r5, 0x1
lbl_80108040:
    cmpwi r5, 0x0
    beq lbl_8010808C
    lbz r0, 0x1f4(r24)
    lis r4, lbl_80243A50@ha
    lwz r3, lbl_80277418(r13)
    addi r4, r4, lbl_80243A50@l
    extsb r0, r0
    li r6, 0xff
    stw r0, lbl_8027741C(r13)
    addi r0, r3, 0x1
    lbz r5, 0xcc(r24)
    lbz r3, 0x1f4(r24)
    mulli r5, r5, 0x48
    extsb r3, r3
    stw r0, lbl_80277418(r13)
    add r4, r4, r5
    slwi r0, r3, 2
    stwx r6, r4, r0
    b lbl_801080AC
lbl_8010808C:
    li r0, -0x1
    stb r0, 0x1f4(r24)
    lbz r0, 0x1f4(r24)
    extsb r0, r0
    stw r0, lbl_8027741C(r13)
    b lbl_801080AC
lbl_801080A4:
    lwz r0, lbl_8027741C(r13)
    stb r0, 0x1f4(r24)
lbl_801080AC:
    li r3, 0x0
    addi r0, r27, 0x0
    stw r3, 0x200(r24)
    mulli r4, r21, 0xc
    addi r5, r24, 0xa8
    stw r3, 0x1fc(r24)
    mr r3, r24
    add r6, r0, r4
    lwz r4, 0x8(r6)
    stw r5, 0x4(r4)
    stw r24, 0xa8(r24)
    stw r6, 0xac(r24)
    lwz r0, 0x8(r6)
    stw r0, 0xb0(r24)
    stw r5, 0x8(r6)
lbl_801080E8:
    lmw r18, 0x8(r1)
    lwz r0, 0x44(r1)
    mtlr r0
    addi r1, r1, 0x40
    blr
}

asm void fn_801080FC() {
    nofralloc
    stwu r1, -0x50(r1)
    mflr r0
    stw r0, 0x54(r1)
    stfd f31, 0x40(r1)
    psq_st f31, 0x48(r1), 0, 0
    stw r31, 0x3c(r1)
    stw r30, 0x38(r1)
    stw r29, 0x34(r1)
    mr r29, r4
    fmr f31, f1
    cmpwi r29, 0x3
    lwz r31, lbl_802773B8(r13)
    li r30, 0x0
    bge lbl_8010813C
    cmpwi r29, 0x1
    bge lbl_80108200
lbl_8010813C:
    cmpwi r3, 0x0
    beq lbl_801081C0
    lwz r4, 0xd8(r31)
    mulli r0, r3, 0xb4
    addi r3, r1, 0x14
    lwz r4, 0x3c(r4)
    add r5, r4, r0
    lwz r4, 0xa8(r4)
    lwz r5, 0xa8(r5)
    lfs f5, 0x50(r4)
    lfs f0, 0x50(r5)
    lfs f7, 0x60(r5)
    lfs f4, 0x60(r4)
    fsubs f2, f0, f5
    lfs f6, 0x70(r5)
    lfs f3, 0x70(r4)
    fsubs f1, f7, f4
    stfs f0, 0x8(r1)
    fsubs f0, f6, f3
    stfs f7, 0xc(r1)
    stfs f6, 0x10(r1)
    stfs f5, 0x20(r1)
    stfs f4, 0x24(r1)
    stfs f3, 0x28(r1)
    stfs f2, 0x14(r1)
    stfs f1, 0x18(r1)
    stfs f0, 0x1c(r1)
    bl PSVECMag
    fadds f0, f1, f31
    lfs f1, 0x24(r1)
    fsubs f0, f1, f0
    stfs f0, 0x24(r1)
    b lbl_80108234
lbl_801081C0:
    lwz r4, 0xd8(r31)
    li r3, 0x2
    lwz r4, 0x3c(r4)
    lwz r4, 0xa8(r4)
    lfs f2, 0x50(r4)
    lfs f1, 0x60(r4)
    lfs f0, 0x70(r4)
    stfs f2, 0x20(r1)
    stfs f1, 0x24(r1)
    stfs f0, 0x28(r1)
    bl fn_80108C7C
    fadds f1, f31, f1
    lfs f0, 0x24(r1)
    fsubs f0, f0, f1
    stfs f0, 0x24(r1)
    b lbl_80108234
lbl_80108200:
    lwz r4, 0xd8(r31)
    mulli r0, r3, 0xb4
    lwz r3, 0x3c(r4)
    add r3, r3, r0
    lwz r3, 0xa8(r3)
    lfs f1, 0x60(r3)
    lfs f2, 0x50(r3)
    fsubs f0, f1, f31
    stfs f1, 0x24(r1)
    lfs f1, 0x70(r3)
    stfs f2, 0x20(r1)
    stfs f1, 0x28(r1)
    stfs f0, 0x24(r1)
lbl_80108234:
    li r3, 0x0
    bl fn_80062090
    lfs f0, 0x24(r1)
    fcmpo cr0, f0, f1
    cror eq, lt, eq
    bne lbl_80108388
    cmpwi r29, 0x2
    beq lbl_80108328
    bge lbl_80108260
    cmpwi r29, 0x1
    bge lbl_80108314
lbl_80108260:
    lwz r3, 0xf0(r31)
    lfs f1, 0xfc(r31)
    addi r0, r3, 0x2
    lfs f0, lbl_8027A2D0(r2)
    lwz r5, lbl_8027703C(r13)
    rlwinm r4, r0, 0, 16, 29
    lwz r3, 0xf4(r31)
    fmuls f3, f1, f0
    lfsx f1, r5, r4
    addi r0, r3, 0x2
    lfs f2, 0x100(r31)
    rlwinm r0, r0, 0, 16, 29
    fmuls f1, f3, f1
    lfsx f0, r5, r0
    fmuls f0, f1, f0
    fadds f0, f2, f0
    stfs f0, 0x100(r31)
    lwz r3, 0xf4(r31)
    lwz r4, lbl_8027703C(r13)
    addi r0, r3, 0x2
    lfs f0, 0x104(r31)
    srawi r3, r0, 2
    addi r0, r3, 0x1000
    rlwinm r0, r0, 2, 16, 29
    lfsx f1, r4, r0
    fneg f1, f1
    fmadds f0, f3, f1, f0
    stfs f0, 0x104(r31)
    lwz r4, 0xf0(r31)
    lwz r3, 0xf4(r31)
    addi r0, r4, 0x2
    lwz r5, lbl_8027703C(r13)
    srawi r4, r0, 2
    lfs f2, 0x108(r31)
    addi r0, r3, 0x2
    addi r3, r4, 0x1000
    rlwinm r3, r3, 2, 16, 29
    rlwinm r0, r0, 0, 16, 29
    lfsx f1, r5, r3
    lfsx f0, r5, r0
    fmuls f1, f3, f1
    fmuls f0, f1, f0
    fadds f0, f2, f0
    stfs f0, 0x108(r31)
    b lbl_80108384
lbl_80108314:
    lwz r3, lbl_802773B8(r13)
    lwz r0, 0x9c(r3)
    ori r0, r0, 0x100
    stw r0, 0x9c(r3)
    b lbl_80108384
lbl_80108328:
    lfs f0, 0x148(r31)
    lfs f1, lbl_8027A2B8(r2)
    stfs f0, 0x154(r31)
    lfs f0, lbl_8027A2E4(r2)
    stfs f1, 0x148(r31)
    stfs f1, 0x14c(r31)
    stfs f1, 0x150(r31)
    lfs f1, 0x154(r31)
    fcmpo cr0, f1, f0
    bge lbl_80108364
    lwz r3, lbl_802773B8(r13)
    lwz r0, 0x9c(r3)
    ori r0, r0, 0x80
    stw r0, 0x9c(r3)
    b lbl_80108374
lbl_80108364:
    lwz r3, lbl_802773B8(r13)
    lwz r0, 0x9c(r3)
    ori r0, r0, 0x40
    stw r0, 0x9c(r3)
lbl_80108374:
    li r3, 0x0
    bl fn_80062090
    fadds f0, f31, f1
    stfs f0, 0x104(r31)
lbl_80108384:
    li r30, 0x1
lbl_80108388:
    mr r3, r30
    psq_l f31, 0x48(r1), 0, 0
    lwz r0, 0x54(r1)
    lfd f31, 0x40(r1)
    lwz r31, 0x3c(r1)
    lwz r30, 0x38(r1)
    lwz r29, 0x34(r1)
    mtlr r0
    addi r1, r1, 0x50
    blr
}

asm void fn_801083B0() {
    nofralloc
    lwz r4, lbl_802773B8(r13)
    lwz r4, 0x1f8(r4)
    cmplwi r4, 0x0
    beqlr
    lwz r0, 0x14(r4)
    or r0, r0, r3
    stw r0, 0x14(r4)
    blr
}

asm void fn_801083D0() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    cmpwi r3, 0x0
    stw r0, 0x14(r1)
    beq lbl_801083E8
    b lbl_801083F8
lbl_801083E8:
    lwz r3, lbl_802773B8(r13)
    bl fn_8010F304
    lwz r4, lbl_802773B8(r13)
    stw r3, 0x1f8(r4)
lbl_801083F8:
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_80108408() {
    nofralloc
    lwz r3, lbl_802773B8(r13)
    lwz r3, 0xc8(r3)
    blr
}

asm void fn_80108414() {
    nofralloc
    lwz r4, lbl_802773B8(r13)
    li r0, 0x0
    stw r0, 0x48(r4)
    stw r3, 0x50(r4)
    stw r0, 0x54(r4)
    blr
}

asm void fn_8010842C() {
    nofralloc
    lwz r4, lbl_802773B8(r13)
    stw r3, 0x4c(r4)
    blr
}

asm void fn_80108438() {
    nofralloc
    lwz r4, lbl_802773B8(r13)
    stw r3, 0x40(r4)
    blr
}

asm void fn_80108444() {
    nofralloc
    lwz r4, lbl_802773B8(r13)
    stw r3, 0x3c(r4)
    blr
}

asm void fn_80108450() {
    nofralloc
    lfd f7, lbl_8027A2C0(r2)
    lwz r5, lbl_802773B8(r13)
    fmul f1, f7, f1
    stw r3, 0x1b0(r5)
    fmul f0, f7, f2
    stw r4, 0x1d8(r5)
    frsp f1, f1
    fmul f3, f7, f3
    fmul f2, f7, f4
    stfs f1, 0x1b4(r5)
    frsp f4, f0
    fmul f1, f7, f5
    fmul f0, f7, f6
    stfs f4, 0x1b8(r5)
    frsp f3, f3
    frsp f2, f2
    frsp f1, f1
    stfs f3, 0x1bc(r5)
    frsp f0, f0
    stfs f2, 0x1cc(r5)
    stfs f1, 0x1d0(r5)
    stfs f0, 0x1d4(r5)
    blr
}

asm void fn_801084AC() {
    nofralloc
    lwz r4, lbl_802773B8(r13)
    stw r3, 0xa0(r4)
    blr
}

asm void fn_801084B8() {
    nofralloc
    lwz r3, lbl_802773B8(r13)
    lha r3, 0xc4(r3)
    blr
}

asm void fn_801084C4() {
    nofralloc
    lwz r4, lbl_802773B8(r13)
    slwi r0, r3, 2
    add r3, r4, r0
    lwz r3, 0x180(r3)
    blr
}

asm void fn_801084D8() {
    nofralloc
    lwz r5, lbl_802773B8(r13)
    slwi r0, r3, 2
    add r3, r5, r0
    stw r4, 0x198(r3)
    blr
}

asm void fn_801084EC() {
    nofralloc
    lwz r5, lbl_802773B8(r13)
    slwi r0, r3, 2
    add r3, r5, r0
    stw r4, 0x180(r3)
    blr
}

asm void fn_80108500() {
    nofralloc
    lwz r5, lbl_802773B8(r13)
    lwz r4, 0xc8(r5)
    lwz r4, 0x114(r4)
    lwz r0, 0x0(r4)
    rlwinm. r0, r0, 0, 29, 29
    beq lbl_80108538
    lfd f0, lbl_8027A2C0(r2)
    mulli r0, r3, 0xc
    fmul f0, f0, f1
    add r4, r5, r0
    fneg f0, f0
    frsp f0, f0
    stfs f0, 0x168(r4)
    b lbl_80108550
lbl_80108538:
    lfd f0, lbl_8027A2C0(r2)
    mulli r0, r3, 0xc
    fmul f0, f0, f1
    add r4, r5, r0
    frsp f0, f0
    stfs f0, 0x168(r4)
lbl_80108550:
    lfd f0, lbl_8027A2C0(r2)
    mulli r4, r3, 0xc
    lwz r0, lbl_802773B8(r13)
    fmul f1, f0, f2
    add r3, r0, r4
    fmul f0, f0, f3
    frsp f1, f1
    frsp f0, f0
    stfs f1, 0x16c(r3)
    lwz r0, lbl_802773B8(r13)
    add r3, r0, r4
    stfs f0, 0x170(r3)
    blr
}

asm void fn_80108584() {
    nofralloc
    lfd f0, lbl_8027A2C0(r2)
    lwz r3, lbl_802773B8(r13)
    fmul f0, f0, f1
    frsp f0, f0
    stfs f0, 0x138(r3)
    blr
}

asm void fn_8010859C() {
    nofralloc
    lfd f0, lbl_8027A2C0(r2)
    lwz r3, lbl_802773B8(r13)
    fmul f0, f0, f1
    frsp f0, f0
    stfs f0, 0x134(r3)
    blr
}

asm void fn_801085B4() {
    nofralloc
    lwz r4, lbl_802773B8(r13)
    lwz r3, 0xc8(r4)
    lwz r3, 0x114(r3)
    lwz r0, 0x0(r3)
    rlwinm. r0, r0, 0, 29, 29
    beq lbl_801085E4
    lfd f0, lbl_8027A2C0(r2)
    fmul f0, f0, f1
    fneg f0, f0
    frsp f0, f0
    stfs f0, 0x130(r4)
    blr
lbl_801085E4:
    lfd f0, lbl_8027A2C0(r2)
    fmul f0, f0, f1
    frsp f0, f0
    stfs f0, 0x130(r4)
    blr
}

asm void fn_801085F8() {
    nofralloc
    lwz r4, lbl_802773B8(r13)
    lwz r3, 0xc8(r4)
    lwz r3, 0x114(r3)
    lwz r0, 0x0(r3)
    rlwinm. r0, r0, 0, 29, 29
    beq lbl_80108628
    lfd f0, lbl_8027A2C0(r2)
    fmul f0, f0, f1
    fneg f0, f0
    frsp f0, f0
    stfs f0, 0x130(r4)
    b lbl_80108638
lbl_80108628:
    lfd f0, lbl_8027A2C0(r2)
    fmul f0, f0, f1
    frsp f0, f0
    stfs f0, 0x130(r4)
lbl_80108638:
    lfd f0, lbl_8027A2C0(r2)
    lwz r3, lbl_802773B8(r13)
    fmul f1, f0, f2
    fmul f0, f0, f3
    frsp f1, f1
    frsp f0, f0
    stfs f1, 0x134(r3)
    lwz r3, lbl_802773B8(r13)
    stfs f0, 0x138(r3)
    blr
}

asm void fn_80108660() {
    nofralloc
    lwz r5, lbl_802773B8(r13)
    sth r3, 0xe0(r5)
    lwz r3, lbl_802773B8(r13)
    sth r4, 0xe2(r3)
    blr
}

asm void fn_80108674() {
    nofralloc
    stwu r1, -0x20(r1)
    mulli r5, r3, 0xb4
    lfs f6, lbl_8027A2B8(r2)
    frsp f5, f1
    lwz r4, lbl_802773B8(r13)
    frsp f4, f2
    addi r3, r5, 0x14
    lwz r4, 0xd8(r4)
    frsp f0, f3
    stfs f1, 0x8(r1)
    lwz r0, 0x3c(r4)
    stfs f2, 0xc(r1)
    add r3, r0, r3
    stfs f5, 0x0(r3)
    stfs f4, 0x4(r3)
    stfs f0, 0x8(r3)
    stfs f6, 0xc(r3)
    lwz r3, 0x3c(r4)
    stfs f3, 0x10(r1)
    lwzx r0, r3, r5
    stfs f6, 0x14(r1)
    ori r0, r0, 0x80
    stwx r0, r3, r5
    lwz r3, lbl_802773B8(r13)
    stfs f1, 0xf8(r3)
    lwz r3, lbl_802773B8(r13)
    lfs f0, 0xf8(r3)
    fcmpo cr0, f2, f0
    ble lbl_801086EC
    b lbl_801086F0
lbl_801086EC:
    fmr f2, f0
lbl_801086F0:
    stfs f2, 0xf8(r3)
    lwz r3, lbl_802773B8(r13)
    lfs f0, 0xf8(r3)
    fcmpo cr0, f3, f0
    ble lbl_80108708
    b lbl_8010870C
lbl_80108708:
    fmr f3, f0
lbl_8010870C:
    stfs f3, 0xf8(r3)
    addi r1, r1, 0x20
    blr
}

asm void fn_80108718() {
    nofralloc
    lwz r3, lbl_802773B8(r13)
    mulli r4, r4, 0xb4
    lfs f0, 0x0(r5)
    lwz r6, 0xd8(r3)
    addi r3, r4, 0x14
    lwz r0, 0x3c(r6)
    add r3, r0, r3
    stfs f0, 0x0(r3)
    lfs f0, 0x4(r5)
    stfs f0, 0x4(r3)
    lfs f0, 0x8(r5)
    stfs f0, 0x8(r3)
    lfs f0, 0xc(r5)
    stfs f0, 0xc(r3)
    lwz r3, 0x3c(r6)
    lwzx r0, r3, r4
    ori r0, r0, 0x80
    stwx r0, r3, r4
    lfs f0, 0x0(r5)
    lwz r3, lbl_802773B8(r13)
    stfs f0, 0xf8(r3)
    lwz r3, lbl_802773B8(r13)
    lfs f0, 0x4(r5)
    lfs f1, 0xf8(r3)
    fcmpo cr0, f0, f1
    ble lbl_80108784
    b lbl_80108788
lbl_80108784:
    fmr f0, f1
lbl_80108788:
    stfs f0, 0xf8(r3)
    lwz r3, lbl_802773B8(r13)
    lfs f0, 0x8(r5)
    lfs f1, 0xf8(r3)
    fcmpo cr0, f0, f1
    ble lbl_801087A4
    b lbl_801087A8
lbl_801087A4:
    fmr f0, f1
lbl_801087A8:
    stfs f0, 0xf8(r3)
    blr
}

asm void fn_801087B0() {
    nofralloc
    lwz r3, lbl_802773B8(r13)
    stfs f1, 0xfc(r3)
    blr
}

asm void fn_801087BC() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    lwz r3, lbl_802773B8(r13)
    lwz r3, 0xd8(r3)
    bl fn_80063EE4
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_801087E4() {
    nofralloc
    lwz r6, lbl_802773B8(r13)
    lwz r5, 0xc8(r6)
    lwz r5, 0x114(r5)
    lwz r0, 0x0(r5)
    rlwinm. r0, r0, 0, 29, 29
    beq lbl_8010880C
    neg r0, r3
    slwi r0, r0, 4
    stw r0, 0xe8(r6)
    b lbl_80108814
lbl_8010880C:
    slwi r0, r3, 4
    stw r0, 0xe8(r6)
lbl_80108814:
    lwz r3, lbl_802773B8(r13)
    slwi r0, r4, 4
    stw r0, 0xec(r3)
    blr
}

asm void fn_80108824() {
    nofralloc
    lwz r5, lbl_802773B8(r13)
    li r3, 0x1
    lha r4, 0x144(r5)
    subi r0, r4, 0x1
    sth r0, 0x144(r5)
    lwz r4, lbl_802773B8(r13)
    lha r0, 0x144(r4)
    cntlzw r0, r0
    rlwnm r3, r3, r0, 31, 31
    blr
}

asm void fn_8010884C() {
    nofralloc
    lwz r3, lbl_802773B8(r13)
    lwz r4, 0x5c(r3)
    cmplwi r4, 0x0
    bne lbl_80108864
    li r3, 0x0
    blr
lbl_80108864:
    lwz r4, 0x6c(r4)
    lwz r4, 0x10(r4)
    rlwinm. r0, r4, 0, 14, 14
    beq lbl_8010887C
    li r3, 0x0
    blr
lbl_8010887C:
    lwz r6, 0x10(r3)
    rlwinm. r5, r6, 0, 1, 1
    bne lbl_80108890
    rlwinm. r0, r4, 0, 1, 1
    beq lbl_801088D8
lbl_80108890:
    cmplwi r5, 0x0
    beq lbl_801088BC
    rlwinm. r0, r4, 0, 1, 1
    beq lbl_80108BB0
    rlwinm. r0, r6, 0, 11, 11
    bne lbl_80108BB0
    lha r4, 0x72(r3)
    lha r0, 0x144(r3)
    subf r0, r4, r0
    sth r0, 0x144(r3)
    b lbl_80108BB0
lbl_801088BC:
    rlwinm. r0, r4, 0, 1, 1
    beq lbl_80108BB0
    cmplwi r5, 0x0
    bne lbl_80108BB0
    li r0, 0x0
    sth r0, 0x144(r3)
    b lbl_80108BB0
lbl_801088D8:
    rlwinm. r5, r6, 0, 2, 2
    bne lbl_801088E8
    rlwinm. r0, r4, 0, 2, 2
    beq lbl_80108930
lbl_801088E8:
    cmplwi r5, 0x0
    beq lbl_80108914
    rlwinm. r0, r4, 0, 2, 2
    beq lbl_80108BB0
    rlwinm. r0, r6, 0, 11, 11
    bne lbl_80108BB0
    lha r4, 0x72(r3)
    lha r0, 0x144(r3)
    subf r0, r4, r0
    sth r0, 0x144(r3)
    b lbl_80108BB0
lbl_80108914:
    rlwinm. r0, r4, 0, 2, 2
    beq lbl_80108BB0
    cmplwi r5, 0x0
    bne lbl_80108BB0
    li r0, 0x0
    sth r0, 0x144(r3)
    b lbl_80108BB0
lbl_80108930:
    rlwinm. r5, r6, 0, 3, 3
    bne lbl_80108940
    rlwinm. r0, r4, 0, 3, 3
    beq lbl_80108988
lbl_80108940:
    cmplwi r5, 0x0
    beq lbl_8010896C
    rlwinm. r0, r4, 0, 3, 3
    beq lbl_80108BB0
    rlwinm. r0, r6, 0, 11, 11
    bne lbl_80108BB0
    lha r4, 0x72(r3)
    lha r0, 0x144(r3)
    subf r0, r4, r0
    sth r0, 0x144(r3)
    b lbl_80108BB0
lbl_8010896C:
    rlwinm. r0, r4, 0, 3, 3
    beq lbl_80108BB0
    cmplwi r5, 0x0
    bne lbl_80108BB0
    li r0, 0x0
    sth r0, 0x144(r3)
    b lbl_80108BB0
lbl_80108988:
    rlwinm. r5, r6, 0, 4, 4
    bne lbl_80108998
    rlwinm. r0, r4, 0, 4, 4
    beq lbl_801089E0
lbl_80108998:
    cmplwi r5, 0x0
    beq lbl_801089C4
    rlwinm. r0, r4, 0, 4, 4
    beq lbl_80108BB0
    rlwinm. r0, r6, 0, 11, 11
    bne lbl_80108BB0
    lha r4, 0x72(r3)
    lha r0, 0x144(r3)
    subf r0, r4, r0
    sth r0, 0x144(r3)
    b lbl_80108BB0
lbl_801089C4:
    rlwinm. r0, r4, 0, 4, 4
    beq lbl_80108BB0
    cmplwi r5, 0x0
    bne lbl_80108BB0
    li r0, 0x0
    sth r0, 0x144(r3)
    b lbl_80108BB0
lbl_801089E0:
    rlwinm. r5, r6, 0, 5, 5
    bne lbl_801089F0
    rlwinm. r0, r4, 0, 5, 5
    beq lbl_80108A38
lbl_801089F0:
    cmplwi r5, 0x0
    beq lbl_80108A1C
    rlwinm. r0, r4, 0, 5, 5
    beq lbl_80108BB0
    rlwinm. r0, r6, 0, 11, 11
    bne lbl_80108BB0
    lha r4, 0x72(r3)
    lha r0, 0x144(r3)
    subf r0, r4, r0
    sth r0, 0x144(r3)
    b lbl_80108BB0
lbl_80108A1C:
    rlwinm. r0, r4, 0, 5, 5
    beq lbl_80108BB0
    cmplwi r5, 0x0
    bne lbl_80108BB0
    li r0, 0x0
    sth r0, 0x144(r3)
    b lbl_80108BB0
lbl_80108A38:
    rlwinm. r5, r6, 0, 6, 6
    bne lbl_80108A48
    rlwinm. r0, r4, 0, 6, 6
    beq lbl_80108A90
lbl_80108A48:
    cmplwi r5, 0x0
    beq lbl_80108A74
    rlwinm. r0, r4, 0, 6, 6
    beq lbl_80108BB0
    rlwinm. r0, r6, 0, 11, 11
    bne lbl_80108BB0
    lha r4, 0x72(r3)
    lha r0, 0x144(r3)
    subf r0, r4, r0
    sth r0, 0x144(r3)
    b lbl_80108BB0
lbl_80108A74:
    rlwinm. r0, r4, 0, 6, 6
    beq lbl_80108BB0
    cmplwi r5, 0x0
    bne lbl_80108BB0
    li r0, 0x0
    sth r0, 0x144(r3)
    b lbl_80108BB0
lbl_80108A90:
    rlwinm. r5, r6, 0, 8, 8
    bne lbl_80108AA0
    rlwinm. r0, r4, 0, 8, 8
    beq lbl_80108AE8
lbl_80108AA0:
    cmplwi r5, 0x0
    beq lbl_80108ACC
    rlwinm. r0, r4, 0, 8, 8
    beq lbl_80108BB0
    rlwinm. r0, r6, 0, 11, 11
    bne lbl_80108BB0
    lha r4, 0x72(r3)
    lha r0, 0x144(r3)
    subf r0, r4, r0
    sth r0, 0x144(r3)
    b lbl_80108BB0
lbl_80108ACC:
    rlwinm. r0, r4, 0, 8, 8
    beq lbl_80108BB0
    cmplwi r5, 0x0
    bne lbl_80108BB0
    li r0, 0x0
    sth r0, 0x144(r3)
    b lbl_80108BB0
lbl_80108AE8:
    rlwinm. r5, r6, 0, 9, 9
    bne lbl_80108AF8
    rlwinm. r0, r4, 0, 9, 9
    beq lbl_80108B40
lbl_80108AF8:
    cmplwi r5, 0x0
    beq lbl_80108B24
    rlwinm. r0, r4, 0, 9, 9
    beq lbl_80108BB0
    rlwinm. r0, r6, 0, 11, 11
    bne lbl_80108BB0
    lha r4, 0x72(r3)
    lha r0, 0x144(r3)
    subf r0, r4, r0
    sth r0, 0x144(r3)
    b lbl_80108BB0
lbl_80108B24:
    rlwinm. r0, r4, 0, 9, 9
    beq lbl_80108BB0
    cmplwi r5, 0x0
    bne lbl_80108BB0
    li r0, 0x0
    sth r0, 0x144(r3)
    b lbl_80108BB0
lbl_80108B40:
    rlwinm. r5, r6, 0, 10, 10
    bne lbl_80108B50
    rlwinm. r0, r4, 0, 10, 10
    beq lbl_80108B98
lbl_80108B50:
    cmplwi r5, 0x0
    beq lbl_80108B7C
    rlwinm. r0, r4, 0, 10, 10
    beq lbl_80108BB0
    rlwinm. r0, r6, 0, 11, 11
    bne lbl_80108BB0
    lha r4, 0x72(r3)
    lha r0, 0x144(r3)
    subf r0, r4, r0
    sth r0, 0x144(r3)
    b lbl_80108BB0
lbl_80108B7C:
    rlwinm. r0, r4, 0, 10, 10
    beq lbl_80108BB0
    cmplwi r5, 0x0
    bne lbl_80108BB0
    li r0, 0x0
    sth r0, 0x144(r3)
    b lbl_80108BB0
lbl_80108B98:
    rlwinm. r0, r6, 0, 11, 11
    bne lbl_80108BB0
    lha r4, 0x72(r3)
    lha r0, 0x144(r3)
    subf r0, r4, r0
    sth r0, 0x144(r3)
lbl_80108BB0:
    lha r0, 0x144(r3)
    cmpwi r0, 0x0
    bgt lbl_80108BC4
    li r0, 0x0
    sth r0, 0x144(r3)
lbl_80108BC4:
    lha r0, 0x144(r3)
    cmpwi r0, 0x0
    bgt lbl_80108BD8
    li r3, 0x1
    blr
lbl_80108BD8:
    li r3, 0x0
    blr
}

asm void fn_80108BE0() {
    nofralloc
    lwz r4, lbl_802773B8(r13)
    sth r3, 0x144(r4)
    lwz r4, lbl_802773B8(r13)
    sth r3, 0x70(r4)
    blr
}

asm void fn_80108BF4() {
    nofralloc
    lis r3, lbl_802261D8@ha
    addi r3, r3, lbl_802261D8@l
    lwz r4, 0x221c(r3)
    lwz r3, 0x34(r4)
    addi r0, r3, 0x1
    stw r0, 0x34(r4)
    lwz r3, lbl_802773B8(r13)
    stw r0, 0x2c(r3)
    blr
}

asm void fn_80108C18() {
    nofralloc
    lwz r5, lbl_802773B8(r13)
    cmpwi r4, 0x1
    slwi r4, r3, 6
    lwz r3, 0x58(r5)
    lwz r5, 0x3c(r3)
    bne lbl_80108C40
    lwzx r0, r5, r4
    rlwinm r0, r0, 0, 31, 29
    stwx r0, r5, r4
    b lbl_80108C4C
lbl_80108C40:
    lwzx r0, r5, r4
    ori r0, r0, 0x2
    stwx r0, r5, r4
lbl_80108C4C:
    lwz r3, lbl_802773B8(r13)
    lwz r0, 0x9c(r3)
    rlwinm. r0, r0, 0, 14, 14
    beq lbl_80108C6C
    lwzx r0, r5, r4
    oris r0, r0, 0x2
    stwx r0, r5, r4
    blr
lbl_80108C6C:
    lwzx r0, r5, r4
    rlwinm r0, r0, 0, 15, 13
    stwx r0, r5, r4
    blr
}

asm void fn_80108C7C() {
    nofralloc
    lwz r4, lbl_802773B8(r13)
    slwi r3, r3, 6
    addi r0, r3, 0x2c
    lwz r3, 0x58(r4)
    lwz r3, 0x3c(r3)
    lfsx f1, r3, r0
    blr
}

asm void fn_80108C98() {
    nofralloc
    lwz r4, lbl_802773B8(r13)
    slwi r0, r3, 6
    lwz r3, 0x58(r4)
    lwz r3, 0x3c(r3)
    add r4, r3, r0
    lwz r0, 0x0(r4)
    rlwinm r0, r0, 0, 21, 19
    stw r0, 0x0(r4)
    lwz r3, lbl_802773B8(r13)
    lwz r0, 0x9c(r3)
    rlwinm. r0, r0, 0, 14, 14
    beq lbl_80108CD8
    lwz r0, 0x0(r4)
    oris r0, r0, 0x2
    stw r0, 0x0(r4)
    b lbl_80108CE4
lbl_80108CD8:
    lwz r0, 0x0(r4)
    rlwinm r0, r0, 0, 15, 13
    stw r0, 0x0(r4)
lbl_80108CE4:
    lfd f6, lbl_8027A2C0(r2)
    fmul f0, f6, f1
    fmul f2, f6, f2
    frsp f5, f0
    fmul f1, f6, f3
    fmul f0, f6, f4
    stfs f5, 0x20(r4)
    frsp f2, f2
    frsp f1, f1
    frsp f0, f0
    stfs f2, 0x24(r4)
    stfs f1, 0x28(r4)
    stfs f0, 0x2c(r4)
    blr
}

asm void fn_80108D1C() {
    nofralloc
    lwz r4, lbl_802773B8(r13)
    slwi r3, r3, 6
    lwz r0, 0x9c(r4)
    lwz r4, 0x58(r4)
    rlwinm. r0, r0, 0, 14, 14
    lwz r4, 0x3c(r4)
    add r3, r4, r3
    beq lbl_80108D4C
    lwz r0, 0x0(r3)
    oris r0, r0, 0x2
    stw r0, 0x0(r3)
    b lbl_80108D58
lbl_80108D4C:
    lwz r0, 0x0(r3)
    rlwinm r0, r0, 0, 15, 13
    stw r0, 0x0(r3)
lbl_80108D58:
    lfd f0, lbl_8027A2C0(r2)
    fmul f0, f0, f1
    frsp f0, f0
    stfs f0, 0x2c(r3)
    blr
}

asm void fn_80108D6C() {
    nofralloc
    lwz r6, lbl_802773B8(r13)
    lwz r5, 0xc8(r6)
    lwz r5, 0x114(r5)
    lwz r0, 0x0(r5)
    rlwinm. r0, r0, 0, 29, 29
    beq lbl_80108D94
    neg r0, r3
    slwi r0, r0, 4
    stw r0, 0x1c(r6)
    b lbl_80108D9C
lbl_80108D94:
    slwi r0, r3, 4
    stw r0, 0x1c(r6)
lbl_80108D9C:
    lwz r3, lbl_802773B8(r13)
    slwi r0, r4, 4
    stw r0, 0x24(r3)
    blr
}

asm void fn_80108DAC() {
    nofralloc
    stwu r1, -0x20(r1)
    lis r6, 0x4330
    xoris r3, r3, 0x8000
    xoris r0, r4, 0x8000
    stw r3, 0xc(r1)
    cmpwi r5, 0x1
    lfd f1, lbl_8027A2A8(r2)
    stw r6, 0x8(r1)
    lfd f0, 0x8(r1)
    stw r0, 0x14(r1)
    fsubs f2, f0, f1
    stw r6, 0x10(r1)
    lfd f0, 0x10(r1)
    fsubs f3, f0, f1
    beq lbl_80108DFC
    bge lbl_80108DF0
    b lbl_80108EC0
lbl_80108DF0:
    cmpwi r5, 0x3
    bge lbl_80108EC0
    b lbl_80108EA0
lbl_80108DFC:
    lwz r3, lbl_802773B8(r13)
    lfs f1, lbl_8027A2C8(r2)
    lwz r4, 0xc8(r3)
    lwz r3, 0x154(r4)
    clrlwi. r0, r3, 31
    beq lbl_80108E1C
    lfs f0, lbl_8027A2CC(r2)
    fadds f1, f1, f0
lbl_80108E1C:
    rlwinm. r0, r3, 0, 30, 30
    beq lbl_80108E2C
    lfs f0, lbl_8027A2D0(r2)
    fadds f1, f1, f0
lbl_80108E2C:
    lwz r0, 0x1c(r4)
    cmpwi r0, 0x22
    bne lbl_80108E4C
    lwz r0, 0x854(r4)
    rlwinm. r0, r0, 0, 30, 30
    beq lbl_80108E4C
    lfs f0, lbl_8027A2D4(r2)
    fadds f1, f1, f0
lbl_80108E4C:
    lis r3, lbl_802261D8@ha
    addi r3, r3, lbl_802261D8@l
    lwz r0, 0x8(r3)
    rlwinm. r0, r0, 0, 1, 1
    beq lbl_80108E94
    lwz r3, 0x34(r4)
    cmplwi r3, 0x0
    beq lbl_80108E94
    lwz r0, 0x94(r3)
    cmpwi r0, 0x1
    bne lbl_80108E84
    lfs f0, lbl_8027A2D8(r2)
    fadds f1, f1, f0
    b lbl_80108E94
lbl_80108E84:
    cmpwi r0, 0x2
    bne lbl_80108E94
    lfs f0, lbl_8027A2CC(r2)
    fadds f1, f1, f0
lbl_80108E94:
    fmuls f2, f2, f1
    fmuls f3, f3, f1
    b lbl_80108EC0
lbl_80108EA0:
    lwz r3, lbl_802773B8(r13)
    lwz r3, 0xc8(r3)
    lwz r0, 0x154(r3)
    rlwinm. r0, r0, 0, 27, 27
    beq lbl_80108EC0
    lfs f0, lbl_8027A2DC(r2)
    fmuls f2, f2, f0
    fmuls f3, f3, f0
lbl_80108EC0:
    lwz r4, lbl_802773B8(r13)
    lwz r3, 0xc8(r4)
    lwz r0, 0x154(r3)
    rlwinm. r0, r0, 0, 1, 1
    beq lbl_80108EE0
    lfs f0, lbl_8027A2D0(r2)
    fmuls f2, f2, f0
    fmuls f3, f3, f0
lbl_80108EE0:
    lwz r0, 0x1c(r3)
    cmpwi r0, 0x8
    bne lbl_80108F0C
    lwz r3, 0x0(r3)
    rlwinm. r0, r3, 0, 7, 7
    beq lbl_80108F0C
    clrrwi. r0, r3, 31
    beq lbl_80108F0C
    lfs f0, lbl_8027A2D0(r2)
    fmuls f2, f2, f0
    fmuls f3, f3, f0
lbl_80108F0C:
    fctiwz f1, f2
    fctiwz f0, f3
    stfd f1, 0x10(r1)
    lwz r0, 0x14(r1)
    stfd f0, 0x8(r1)
    stw r0, 0x20(r4)
    lwz r0, 0xc(r1)
    lwz r3, lbl_802773B8(r13)
    stw r0, 0x28(r3)
    addi r1, r1, 0x20
    blr
}

asm void fn_80108F38() {
    nofralloc
    lwz r4, lbl_802773B8(r13)
    lwz r4, 0x68(r4)
    lwz r0, 0x14c(r4)
    and r3, r0, r3
    blr
}

asm void fn_80108F4C() {
    nofralloc
    lwz r4, lbl_802773B8(r13)
    lwz r4, 0x68(r4)
    lwz r0, 0x12c(r4)
    and r3, r0, r3
    blr
}

asm void fn_80108F60() {
    nofralloc
    lwz r4, lbl_802773B8(r13)
    lwz r4, 0x68(r4)
    lwz r0, 0x134(r4)
    and r3, r0, r3
    blr
}

asm void fn_80108F74() {
    nofralloc
    lwz r4, lbl_802773B8(r13)
    lwz r4, 0x68(r4)
    lwz r0, 0x130(r4)
    and r3, r0, r3
    blr
}

asm void fn_80108F88() {
    nofralloc
    lwz r4, lbl_802773B8(r13)
    lwz r4, 0x68(r4)
    lwz r0, 0x13c(r4)
    and r3, r0, r3
    blr
}

asm void fn_80108F9C() {
    nofralloc
    lwz r4, lbl_802773B8(r13)
    lwz r4, 0x68(r4)
    lwz r0, 0x138(r4)
    and r3, r0, r3
    blr
}

asm void fn_80108FB0() {
    nofralloc
    lwz r4, lbl_802773B8(r13)
    lwz r0, 0x14(r4)
    and r3, r0, r3
    blr
}

asm void fn_80108FC0() {
    nofralloc
    lwz r4, lbl_802773B8(r13)
    lwz r0, 0x14(r4)
    or r0, r0, r3
    stw r0, 0x14(r4)
    blr
}

asm void fn_80108FD4() {
    nofralloc
    lwz r4, lbl_802773B8(r13)
    lwz r0, 0x14(r4)
    andc r0, r0, r3
    stw r0, 0x14(r4)
    blr
}

asm void fn_80108FE8() {
    nofralloc
    lwz r4, lbl_802773B8(r13)
    stw r3, 0x14(r4)
    blr
}

asm void fn_80108FF4() {
    nofralloc
    lwz r4, lbl_802773B8(r13)
    lwz r0, 0x10(r4)
    and r3, r0, r3
    blr
}

asm void fn_80109004() {
    nofralloc
    lwz r4, lbl_802773B8(r13)
    lwz r0, 0x10(r4)
    or r0, r0, r3
    stw r0, 0x10(r4)
    blr
}

asm void fn_80109018() {
    nofralloc
    lwz r4, lbl_802773B8(r13)
    lwz r0, 0x10(r4)
    andc r0, r0, r3
    stw r0, 0x10(r4)
    blr
}

asm void fn_8010902C() {
    nofralloc
    lwz r4, lbl_802773B8(r13)
    stw r3, 0x10(r4)
    blr
}

asm void fn_80109038() {
    nofralloc
    lwz r4, lbl_802773B8(r13)
    lwz r0, 0xc(r4)
    and r3, r0, r3
    blr
}

asm void fn_80109048() {
    nofralloc
    lwz r4, lbl_802773B8(r13)
    lwz r0, 0xc(r4)
    or r0, r0, r3
    stw r0, 0xc(r4)
    blr
}

asm void fn_8010905C() {
    nofralloc
    lwz r4, lbl_802773B8(r13)
    lwz r0, 0xc(r4)
    andc r0, r0, r3
    stw r0, 0xc(r4)
    blr
}

asm void fn_80109070() {
    nofralloc
    lwz r4, lbl_802773B8(r13)
    stw r3, 0xc(r4)
    blr
}

asm void fn_8010907C() {
    nofralloc
    lwz r4, lbl_802773B8(r13)
    lwz r0, 0x8(r4)
    and r3, r0, r3
    blr
}

asm void fn_8010908C() {
    nofralloc
    lwz r4, lbl_802773B8(r13)
    lwz r0, 0x8(r4)
    or r0, r0, r3
    stw r0, 0x8(r4)
    blr
}

asm void fn_801090A0() {
    nofralloc
    lwz r4, lbl_802773B8(r13)
    lwz r0, 0x8(r4)
    andc r0, r0, r3
    stw r0, 0x8(r4)
    blr
}

asm void fn_801090B4() {
    nofralloc
    lwz r4, lbl_802773B8(r13)
    stw r3, 0x8(r4)
    blr
}

asm void fn_801090C0() {
    nofralloc
    lwz r4, lbl_802773B8(r13)
    lwz r0, 0x4(r4)
    and r3, r0, r3
    blr
}

asm void fn_801090D0() {
    nofralloc
    lwz r4, lbl_802773B8(r13)
    lwz r0, 0x4(r4)
    or r0, r0, r3
    stw r0, 0x4(r4)
    blr
}

asm void fn_801090E4() {
    nofralloc
    lwz r4, lbl_802773B8(r13)
    lwz r0, 0x4(r4)
    andc r0, r0, r3
    stw r0, 0x4(r4)
    blr
}

asm void fn_801090F8() {
    nofralloc
    lwz r4, lbl_802773B8(r13)
    stw r3, 0x4(r4)
    blr
}

asm void fn_80109104() {
    nofralloc
    lwz r4, lbl_802773B8(r13)
    lwz r0, 0x0(r4)
    and r3, r0, r3
    blr
}

asm void fn_80109114() {
    nofralloc
    lwz r4, lbl_802773B8(r13)
    lwz r0, 0x0(r4)
    or r0, r0, r3
    stw r0, 0x0(r4)
    blr
}

asm void fn_80109128() {
    nofralloc
    lwz r4, lbl_802773B8(r13)
    lwz r0, 0x0(r4)
    andc r0, r0, r3
    stw r0, 0x0(r4)
    blr
}

asm void fn_8010913C() {
    nofralloc
    lwz r4, lbl_802773B8(r13)
    stw r3, 0x0(r4)
    blr
}

asm void fn_80109148() {
    nofralloc
    lwz r3, lbl_802773B8(r13)
    cmpwi r4, 0x0
    lwz r8, 0xd8(r3)
    bge lbl_80109164
    lwz r0, 0x38(r8)
    li r4, 0x0
    b lbl_80109168
lbl_80109164:
    addi r0, r4, 0x1
lbl_80109168:
    cmpw r4, r0
    nor r7, r6, r6
    mulli r6, r4, 0xb4
    subf r3, r4, r0
    bgelr
    srwi. r0, r3, 2
    mtctr r0
    beq lbl_80109224
lbl_80109188:
    lwz r4, 0x3c(r8)
    lwzx r0, r4, r6
    or r0, r0, r5
    stwx r0, r4, r6
    lwz r4, 0x3c(r8)
    lwzx r0, r4, r6
    and r0, r0, r7
    stwx r0, r4, r6
    addi r6, r6, 0xb4
    lwz r4, 0x3c(r8)
    lwzx r0, r4, r6
    or r0, r0, r5
    stwx r0, r4, r6
    lwz r4, 0x3c(r8)
    lwzx r0, r4, r6
    and r0, r0, r7
    stwx r0, r4, r6
    addi r6, r6, 0xb4
    lwz r4, 0x3c(r8)
    lwzx r0, r4, r6
    or r0, r0, r5
    stwx r0, r4, r6
    lwz r4, 0x3c(r8)
    lwzx r0, r4, r6
    and r0, r0, r7
    stwx r0, r4, r6
    addi r6, r6, 0xb4
    lwz r4, 0x3c(r8)
    lwzx r0, r4, r6
    or r0, r0, r5
    stwx r0, r4, r6
    lwz r4, 0x3c(r8)
    lwzx r0, r4, r6
    and r0, r0, r7
    stwx r0, r4, r6
    addi r6, r6, 0xb4
    bdnz lbl_80109188
    andi. r3, r3, 0x3
    beqlr
lbl_80109224:
    mtctr r3
lbl_80109228:
    lwz r4, 0x3c(r8)
    lwzx r0, r4, r6
    or r0, r0, r5
    stwx r0, r4, r6
    lwz r4, 0x3c(r8)
    lwzx r0, r4, r6
    and r0, r0, r7
    stwx r0, r4, r6
    addi r6, r6, 0xb4
    bdnz lbl_80109228
    blr
}

asm void fn_80109254() {
    nofralloc
    lwz r3, lbl_802773B8(r13)
    lwz r3, 0xd8(r3)
    lwz r0, 0x0(r3)
    or r0, r0, r4
    stw r0, 0x0(r3)
    lwz r0, 0x0(r3)
    andc r0, r0, r5
    stw r0, 0x0(r3)
    blr
}

asm void fn_80109278() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r3
    cmpwi r31, 0x1
    bne lbl_801092D4
    lwz r3, lbl_802773B8(r13)
    lwz r3, 0xd8(r3)
    bl fn_80065CA4
    lwz r3, lbl_802773B8(r13)
    lwz r3, 0x58(r3)
    lwz r3, 0x3c(r3)
    lfs f0, 0x20(r3)
    addi r4, r3, 0x30
    mr r5, r4
    stfs f0, 0x30(r3)
    lfs f0, 0x24(r3)
    stfs f0, 0x34(r3)
    lfs f0, 0x28(r3)
    stfs f0, 0x38(r3)
    lwz r3, 0x4(r3)
    bl PSMTXMultVec
lbl_801092D4:
    lwz r3, lbl_802773B8(r13)
    stw r31, 0x18(r3)
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_801092F0() {
    nofralloc
    lwz r4, lbl_802773B8(r13)
    lwz r0, 0x9c(r4)
    and r3, r0, r3
    blr
}

asm void fn_80109300() {
    nofralloc
    lwz r5, lbl_802773B8(r13)
    lwz r0, 0x9c(r5)
    or r0, r0, r3
    stw r0, 0x9c(r5)
    lwz r3, lbl_802773B8(r13)
    lwz r0, 0x9c(r3)
    andc r0, r0, r4
    stw r0, 0x9c(r3)
    blr
}

asm void fn_80109324() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    lwz r3, lbl_802773B8(r13)
    lwz r4, 0x200(r3)
    cmplwi r4, 0x0
    beq lbl_80109360
    lis r3, lbl_80222BA8@ha
    addi r3, r3, lbl_80222BA8@l
    bl SLIB_M_Free__FUlPv
    lwz r3, lbl_802773B8(r13)
    li r0, 0x0
    stw r0, 0x200(r3)
    lwz r3, lbl_802773B8(r13)
    stw r0, 0x1fc(r3)
lbl_80109360:
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_80109370() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    mr r0, r3
    lis r3, lbl_80222BA8@ha
    lwz r4, lbl_802773B8(r13)
    addi r3, r3, lbl_80222BA8@l
    stw r0, 0x1fc(r4)
    slwi r4, r0, 2
    bl F_LoadMalloc
    lwz r4, lbl_802773B8(r13)
    stw r3, 0x200(r4)
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void set_current_projectile() {
    nofralloc
    stw r3, lbl_802773B8(r13)
    blr
}

asm void fn_801093B8() {
    nofralloc
    lis r4, lbl_802261C8@ha
    lwz r3, 0x970(r3)
    lwzu r0, lbl_802261C8@l(r4)
    cmplw r3, r0
    bne lbl_801093D4
    li r3, 0x0
    blr
lbl_801093D4:
    lwzu r0, 0x4(r4)
    cmplw r3, r0
    bne lbl_801093E8
    li r3, 0x1
    blr
lbl_801093E8:
    lwzu r0, 0x4(r4)
    cmplw r3, r0
    bne lbl_801093FC
    li r3, 0x2
    blr
lbl_801093FC:
    lwz r0, 0x4(r4)
    cmplw r3, r0
    bne lbl_80109410
    li r3, 0x3
    blr
lbl_80109410:
    li r3, -0x1
    blr
}

asm void fn_80109418() {
    nofralloc
    lis r5, lbl_802435E8@ha
    slwi r6, r3, 2
    addi r3, r5, lbl_802435E8@l
    slwi r0, r4, 2
    lwzx r3, r3, r6
    lwzx r3, r3, r0
    blr
}

asm void fn_80109434() {
    nofralloc
    lis r6, lbl_802435E8@ha
    slwi r7, r3, 2
    addi r3, r6, lbl_802435E8@l
    slwi r0, r4, 2
    lwzx r3, r3, r7
    stwx r5, r3, r0
    blr
}

asm void fn_80109450() {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    lis r7, lbl_80228F28@ha
    lis r6, lbl_802435B4@ha
    stw r0, 0x34(r1)
    addi r7, r7, lbl_80228F28@l
    stmw r25, 0x14(r1)
    mr r25, r5
    addi r28, r7, 0x60
    slwi r27, r4, 2
    slwi r30, r3, 2
    addi r31, r6, lbl_802435B4@l
    li r26, 0x0
    li r29, 0x0
    b lbl_801094A8
lbl_8010948C:
    lwzx r0, r31, r30
    mr r4, r28
    lwzx r3, r27, r0
    lwzx r3, r3, r29
    bl fn_80067D14
    addi r29, r29, 0x4
    addi r26, r26, 0x1
lbl_801094A8:
    cmpw r26, r25
    blt lbl_8010948C
    lwzx r3, r31, r30
    lwzx r4, r3, r27
    cmplwi r4, 0x0
    beq lbl_801094CC
    lis r3, lbl_80222BA8@ha
    addi r3, r3, lbl_80222BA8@l
    bl SLIB_M_Free__FUlPv
lbl_801094CC:
    lmw r25, 0x14(r1)
    lwz r0, 0x34(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}

asm void fn_801094E0() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    lis r4, lbl_80243578@ha
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    slwi r31, r3, 2
    stw r30, 0x18(r1)
    addi r30, r4, lbl_80243578@l
    stw r29, 0x14(r1)
    addi r29, r30, 0xd8
    lwzx r4, r29, r31
    cmplwi r4, 0x0
    beq lbl_80109528
    lis r3, lbl_80222BA8@ha
    addi r3, r3, lbl_80222BA8@l
    bl SLIB_M_Free__FUlPv
    li r0, 0x0
    stwx r0, r29, r31
lbl_80109528:
    addi r29, r30, 0xa4
    lwzx r4, r29, r31
    cmplwi r4, 0x0
    beq lbl_8010954C
    lis r3, lbl_80222BA8@ha
    addi r3, r3, lbl_80222BA8@l
    bl SLIB_M_Free__FUlPv
    li r0, 0x0
    stwx r0, r29, r31
lbl_8010954C:
    addi r29, r30, 0x70
    lwzx r4, r29, r31
    cmplwi r4, 0x0
    beq lbl_80109570
    lis r3, lbl_80222BA8@ha
    addi r3, r3, lbl_80222BA8@l
    bl SLIB_M_Free__FUlPv
    li r0, 0x0
    stwx r0, r29, r31
lbl_80109570:
    addi r29, r30, 0x3c
    lwzx r4, r29, r31
    cmplwi r4, 0x0
    beq lbl_80109594
    lis r3, lbl_80222BA8@ha
    addi r3, r3, lbl_80222BA8@l
    bl SLIB_M_Free__FUlPv
    li r0, 0x0
    stwx r0, r29, r31
lbl_80109594:
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_801095B0() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    bl fn_8010F548
    li r0, 0x0
    stw r0, lbl_802773B0(r13)
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_801095D8() {
    nofralloc
    stwu r1, -0x40(r1)
    mflr r0
    lis r7, lbl_802435E8@ha
    stw r0, 0x44(r1)
    stmw r20, 0x10(r1)
    slwi r24, r3, 2
    addi r3, r7, lbl_802435E8@l
    mr. r20, r6
    slwi r25, r4, 2
    mr r21, r5
    lwzx r3, r3, r24
    lwzx r23, r3, r25
    ble lbl_80109884
    lis r3, lbl_80222BA8@ha
    slwi r4, r20, 2
    addi r3, r3, lbl_80222BA8@l
    bl M_Alloc_Full
    lis r4, lbl_802435B4@ha
    lis r6, lbl_80228F28@ha
    addi r29, r4, lbl_802435B4@l
    lis r4, lbl_80202D64@ha
    lwzx r7, r29, r24
    mulli r5, r21, 0x16
    addi r6, r6, lbl_80228F28@l
    addi r0, r4, lbl_80202D64@l
    stwx r3, r7, r25
    lis r3, lbl_80202CC8@ha
    addi r27, r6, 0x60
    slwi r30, r21, 1
    add r26, r0, r5
    addi r31, r3, lbl_80202CC8@l
    li r21, 0x0
    li r28, 0x0
    b lbl_8010987C
lbl_80109660:
    lhax r3, r31, r30
    mr r4, r27
    bl fn_80067D6C
    lwzx r5, r29, r24
    li r0, 0x8
    li r4, 0x1
    lwzx r5, r25, r5
    stwx r3, r5, r28
    lwzx r3, r29, r24
    lwzx r3, r25, r3
    lwzx r22, r3, r28
    stw r0, 0x30(r22)
    mr r3, r22
    bl fn_80067C50
    mr r3, r23
    addi r4, r21, 0x1
    bl fn_8006BE8C
    cmplwi r3, 0x0
    beq lbl_80109884
    mr r5, r26
    li r7, 0x0
    li r4, 0x0
    b lbl_8010985C
lbl_801096BC:
    lwz r8, 0x28(r3)
    lwz r6, 0x3c(r22)
    cmplwi r8, 0x0
    lha r0, 0x0(r5)
    add r6, r6, r4
    bne lbl_801096DC
    li r8, -0x1
    b lbl_80109704
lbl_801096DC:
    lha r9, 0x0(r8)
    extsh. r8, r9
    bgt lbl_801096F0
    li r8, -0x1
    b lbl_80109704
lbl_801096F0:
    cmpw r0, r9
    blt lbl_80109700
    li r8, -0x1
    b lbl_80109704
lbl_80109700:
    mr r8, r0
lbl_80109704:
    mulli r8, r8, 0xb4
    lwz r9, 0x3c(r3)
    cmpwi r7, 0x1
    addi r8, r8, 0xa8
    lwzx r8, r9, r8
    addi r9, r8, 0x44
    beq lbl_80109798
    bge lbl_801097F4
    cmpwi r7, 0x0
    bge lbl_80109730
    b lbl_801097F4
lbl_80109730:
    li r8, 0x8
    cmplwi r9, 0x0
    stw r8, 0x0(r6)
    beq lbl_80109748
    stw r9, 0x4(r6)
    stw r9, 0xc(r6)
lbl_80109748:
    lfs f1, lbl_8027A2B8(r2)
    cmplwi r9, 0x0
    lfs f0, lbl_8027A2E8(r2)
    stfs f1, 0x20(r6)
    stfs f1, 0x24(r6)
    stfs f1, 0x28(r6)
    stfs f0, 0x2c(r6)
    stfs f1, 0x30(r6)
    stfs f1, 0x34(r6)
    stfs f1, 0x38(r6)
    stfs f0, 0x2c(r6)
    bne lbl_80109784
    lwz r8, 0x0(r6)
    ori r8, r8, 0x2
    stw r8, 0x0(r6)
lbl_80109784:
    lwz r8, 0x0(r6)
    oris r8, r8, 0x3000
    ori r8, r8, 0x1000
    stw r8, 0x0(r6)
    b lbl_8010984C
lbl_80109798:
    li r8, 0x4
    cmplwi r9, 0x0
    stw r8, 0x0(r6)
    lwz r8, 0x0(r6)
    ori r8, r8, 0x800
    stw r8, 0x0(r6)
    beq lbl_801097B8
    stw r9, 0x4(r6)
lbl_801097B8:
    lfs f1, lbl_8027A2B8(r2)
    cmplwi r9, 0x0
    lfs f0, lbl_8027A2E8(r2)
    stfs f1, 0x20(r6)
    stfs f1, 0x24(r6)
    stfs f1, 0x28(r6)
    stfs f0, 0x2c(r6)
    bne lbl_801097E4
    lwz r8, 0x0(r6)
    ori r8, r8, 0x2
    stw r8, 0x0(r6)
lbl_801097E4:
    lwz r8, 0x0(r6)
    ori r8, r8, 0x1000
    stw r8, 0x0(r6)
    b lbl_8010984C
lbl_801097F4:
    li r8, 0x4
    cmplwi r9, 0x0
    stw r8, 0x0(r6)
    lwz r8, 0x0(r6)
    ori r8, r8, 0x800
    stw r8, 0x0(r6)
    beq lbl_80109814
    stw r9, 0x4(r6)
lbl_80109814:
    lfs f1, lbl_8027A2B8(r2)
    cmplwi r9, 0x0
    lfs f0, lbl_8027A2E8(r2)
    stfs f1, 0x20(r6)
    stfs f1, 0x24(r6)
    stfs f1, 0x28(r6)
    stfs f0, 0x2c(r6)
    bne lbl_80109840
    lwz r8, 0x0(r6)
    ori r8, r8, 0x2
    stw r8, 0x0(r6)
lbl_80109840:
    lwz r8, 0x0(r6)
    ori r8, r8, 0x1000
    stw r8, 0x0(r6)
lbl_8010984C:
    stw r0, 0x8(r6)
    addi r4, r4, 0x40
    addi r5, r5, 0x2
    addi r7, r7, 0x1
lbl_8010985C:
    lhax r0, r31, r30
    cmpw r7, r0
    blt lbl_801096BC
    mr r3, r22
    mr r4, r27
    bl fn_80067A88
    addi r28, r28, 0x4
    addi r21, r21, 0x1
lbl_8010987C:
    cmpw r21, r20
    blt lbl_80109660
lbl_80109884:
    lmw r20, 0x10(r1)
    lwz r0, 0x44(r1)
    mtlr r0
    addi r1, r1, 0x40
    blr
}

asm void fn_80109898() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    cmpwi r4, 0x0
    lis r6, lbl_80243578@ha
    stw r0, 0x24(r1)
    stmw r27, 0xc(r1)
    mr r27, r3
    mr r28, r5
    addi r31, r6, lbl_80243578@l
    ble lbl_801098F0
    mr r30, r4
    li r4, 0x204
    mr r3, r30
    bl fn_80012CF8
    slwi r29, r27, 2
    addi r4, r31, 0xd8
    stwx r3, r4, r29
    mr r3, r30
    li r4, 0x2a8
    bl fn_80012CF8
    addi r4, r31, 0xa4
    stwx r3, r4, r29
lbl_801098F0:
    cmpwi r28, 0x0
    ble lbl_80109930
    lis r3, lbl_80222BA8@ha
    slwi r29, r28, 2
    addi r3, r3, lbl_80222BA8@l
    mr r4, r29
    bl M_Alloc_Full
    slwi r30, r27, 2
    addi r6, r31, 0x70
    lis r5, lbl_80222BA8@ha
    stwx r3, r6, r30
    mr r4, r29
    addi r3, r5, lbl_80222BA8@l
    bl M_Alloc_Full
    addi r4, r31, 0x3c
    stwx r3, r4, r30
lbl_80109930:
    lmw r27, 0xc(r1)
    lwz r0, 0x24(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_80109944() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r3, lbl_80243578@ha
    li r10, 0x0
    addi r4, r3, lbl_80243578@l
    stw r0, 0x14(r1)
    li r0, 0x2
    addi r5, r4, 0xd8
    addi r6, r4, 0xa4
    addi r7, r4, 0x70
    addi r8, r4, 0x3c
    mtctr r0
lbl_80109974:
    li r3, 0x0
    addi r10, r10, 0x6
    stw r3, 0x0(r5)
    stw r3, 0x0(r6)
    stw r3, 0x0(r7)
    stw r3, 0x0(r8)
    stw r3, 0x4(r5)
    stw r3, 0x4(r6)
    stw r3, 0x4(r7)
    stw r3, 0x4(r8)
    stw r3, 0x8(r5)
    stw r3, 0x8(r6)
    stw r3, 0x8(r7)
    stw r3, 0x8(r8)
    stw r3, 0xc(r5)
    stw r3, 0xc(r6)
    stw r3, 0xc(r7)
    stw r3, 0xc(r8)
    stw r3, 0x10(r5)
    stw r3, 0x10(r6)
    stw r3, 0x10(r7)
    stw r3, 0x10(r8)
    stw r3, 0x14(r5)
    addi r5, r5, 0x18
    stw r3, 0x14(r6)
    addi r6, r6, 0x18
    stw r3, 0x14(r7)
    addi r7, r7, 0x18
    stw r3, 0x14(r8)
    addi r8, r8, 0x18
    bdnz lbl_80109974
    slwi r9, r10, 2
    addi r5, r4, 0xd8
    addi r6, r4, 0xa4
    addi r7, r4, 0x70
    addi r8, r4, 0x3c
    subfic r0, r10, 0xd
    add r5, r5, r9
    add r6, r6, r9
    add r7, r7, r9
    add r8, r8, r9
    mtctr r0
    cmpwi r10, 0xd
    bge lbl_80109A48
lbl_80109A24:
    stw r3, 0x0(r5)
    addi r5, r5, 0x4
    stw r3, 0x0(r6)
    addi r6, r6, 0x4
    stw r3, 0x0(r7)
    addi r7, r7, 0x4
    stw r3, 0x0(r8)
    addi r8, r8, 0x4
    bdnz lbl_80109A24
lbl_80109A48:
    addi r3, r4, 0x0
    li r0, 0x1
    addi r4, r3, 0xc
    stw r0, 0x0(r3)
    addi r5, r3, 0x18
    addi r6, r3, 0x24
    addi r7, r3, 0x30
    stw r3, 0x4(r3)
    stw r3, 0x8(r3)
    stw r0, 0xc(r3)
    stw r4, 0x10(r3)
    stw r4, 0x14(r3)
    stw r0, 0x18(r3)
    stw r5, 0x1c(r3)
    stw r5, 0x20(r3)
    stw r0, 0x24(r3)
    stw r6, 0x28(r3)
    stw r6, 0x2c(r3)
    stw r0, 0x30(r3)
    stw r7, 0x34(r3)
    stw r7, 0x38(r3)
    bl fn_8010F57C
    lis r3, 0x1
    li r4, 0x0
    subi r3, r3, 0x1
    li r0, 0x1
    stw r4, lbl_802773BC(r13)
    stw r3, lbl_802773C0(r13)
    stw r0, lbl_802773B0(r13)
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_80109ACC() {
    nofralloc
    stwu r1, -0xa0(r1)
    mflr r0
    stw r0, 0xa4(r1)
    stmw r26, 0x88(r1)
    mr r27, r3
    li r30, 0x0
    lwz r0, 0xb8(r3)
    lwz r29, 0xc8(r3)
    cmpwi r0, 0x32
    lwz r28, 0xd8(r3)
    beq lbl_80109D90
    bge lbl_80109B20
    cmpwi r0, 0xa
    beq lbl_80109CC8
    bge lbl_80109B14
    cmpwi r0, 0x0
    beq lbl_80109B4C
    b lbl_80109D90
lbl_80109B14:
    cmpwi r0, 0x28
    beq lbl_80109D90
    b lbl_80109D90
lbl_80109B20:
    cmpwi r0, 0xef
    beq lbl_80109D60
    bge lbl_80109B3C
    cmpwi r0, 0x3c
    beq lbl_80109D90
    blt lbl_80109D90
    b lbl_80109D90
lbl_80109B3C:
    cmpwi r0, 0xf1
    beq lbl_80109D84
    bge lbl_80109D90
    b lbl_80109D7C
lbl_80109B4C:
    lwz r3, 0x114(r29)
    lha r5, 0xe0(r27)
    lwz r4, 0x3c(r3)
    lha r6, 0xe2(r27)
    bl fn_80114B0C
    mr r31, r3
    addi r3, r1, 0x50
    bl PSMTXIdentity
    lwz r0, 0xec(r27)
    addi r3, r1, 0x20
    lwz r6, 0x1b0(r29)
    li r4, 0x58
    subfic r5, r0, 0x4000
    lwz r8, lbl_8027703C(r13)
    addi r0, r5, 0x2
    lwz r5, 0xe8(r27)
    srawi r7, r0, 2
    addi r0, r7, 0x1000
    subf r26, r6, r5
    rlwinm r5, r7, 2, 16, 29
    rlwinm r0, r0, 2, 16, 29
    lfsx f1, r8, r5
    lfsx f2, r8, r0
    bl PSMTXRotTrig
    addi r4, r1, 0x50
    addi r3, r1, 0x20
    mr r5, r4
    bl PSMTXConcat
    addi r0, r26, 0x2
    lwz r6, lbl_8027703C(r13)
    srawi r5, r0, 2
    addi r3, r1, 0x20
    addi r0, r5, 0x1000
    li r4, 0x59
    rlwinm r5, r5, 2, 16, 29
    rlwinm r0, r0, 2, 16, 29
    lfsx f1, r6, r5
    lfsx f2, r6, r0
    bl PSMTXRotTrig
    addi r4, r1, 0x50
    addi r3, r1, 0x20
    mr r5, r4
    bl PSMTXConcat
    lwz r4, 0x1b0(r29)
    addi r3, r1, 0x50
    lwz r0, 0xe8(r27)
    lfs f9, 0xc(r31)
    subf r29, r4, r0
    lfs f8, 0x1c(r31)
    addi r0, r29, 0x2
    lwz r5, lbl_8027703C(r13)
    srawi r4, r0, 2
    lfs f2, 0x134(r27)
    rlwinm r0, r4, 2, 16, 29
    lfs f4, 0x138(r27)
    lfsx f0, r5, r0
    addi r0, r4, 0x1000
    rlwinm r0, r0, 2, 16, 29
    lfs f7, 0x2c(r31)
    fmuls f3, f4, f0
    lfsx f5, r5, r0
    lfs f6, 0x130(r27)
    fneg f1, f0
    fmuls f0, f4, f5
    stfs f9, 0x14(r1)
    fmadds f3, f6, f5, f3
    stfs f8, 0x18(r1)
    fmadds f0, f6, f1, f0
    fadds f2, f8, f2
    stfs f7, 0x1c(r1)
    fadds f1, f9, f3
    fadds f0, f7, f0
    stfs f2, 0x18(r1)
    stfs f1, 0x100(r27)
    stfs f2, 0x104(r27)
    stfs f0, 0x108(r27)
    lwz r4, 0x3c(r28)
    stfs f1, 0x14(r1)
    addi r4, r4, 0x74
    stfs f0, 0x1c(r1)
    bl PSMTXCopy
    lwz r4, 0x3c(r28)
    li r0, 0x0
    lwz r3, 0x0(r4)
    ori r3, r3, 0x20
    stw r3, 0x0(r4)
    stw r29, 0xf0(r27)
    lwz r3, 0xec(r27)
    stw r3, 0xf4(r27)
    lwz r3, 0xf0(r27)
    neg r3, r3
    stw r3, 0x30(r27)
    stw r0, 0x34(r27)
    stw r0, 0x38(r27)
    b lbl_80109D90
lbl_80109CC8:
    lwz r3, 0x114(r29)
    lwz r26, 0xf0(r27)
    lwz r4, 0x3c(r3)
    lha r5, 0xe0(r27)
    lha r6, 0xe2(r27)
    bl fn_80114B0C
    addi r0, r26, 0x2
    lfs f8, 0xc(r3)
    srawi r4, r0, 2
    lwz r5, lbl_8027703C(r13)
    rlwinm r0, r4, 2, 16, 29
    lfs f7, 0x1c(r3)
    lfsx f0, r5, r0
    addi r0, r4, 0x1000
    lfs f2, 0x138(r27)
    rlwinm r0, r0, 2, 16, 29
    lfs f6, 0x2c(r3)
    fneg f1, f0
    fmuls f3, f2, f0
    lfsx f4, r5, r0
    lfs f5, 0x130(r27)
    fmuls f0, f2, f4
    lfs f2, 0x134(r27)
    fmadds f3, f5, f4, f3
    stfs f8, 0x8(r1)
    fmadds f0, f5, f1, f0
    fadds f1, f7, f2
    stfs f7, 0xc(r1)
    fadds f2, f8, f3
    fadds f0, f6, f0
    stfs f6, 0x10(r1)
    stfs f2, 0x100(r27)
    stfs f1, 0x104(r27)
    stfs f2, 0x8(r1)
    stfs f1, 0xc(r1)
    stfs f0, 0x10(r1)
    stfs f0, 0x108(r27)
    b lbl_80109D90
lbl_80109D60:
    lwz r3, 0xc0(r27)
    subic. r0, r3, 0x1
    stw r0, 0xc0(r27)
    bgt lbl_80109D90
    lwz r0, 0xbc(r27)
    stw r0, 0xb8(r27)
    b lbl_80109D90
lbl_80109D7C:
    li r0, 0xf1
    stw r0, 0xb8(r27)
lbl_80109D84:
    li r0, -0x1
    li r30, 0x1
    stw r0, 0xb8(r27)
lbl_80109D90:
    mr r3, r30
    lmw r26, 0x88(r1)
    lwz r0, 0xa4(r1)
    mtlr r0
    addi r1, r1, 0xa0
    blr
}

asm void fn_80109DA8() {
    nofralloc
    stwu r1, -0xf0(r1)
    mflr r0
    stw r0, 0xf4(r1)
    stmw r24, 0xd0(r1)
    mr r24, r3
    li r27, 0x0
    addi r29, r24, 0xc4
    lwz r0, 0xb8(r3)
    lwz r3, 0xc8(r3)
    cmpwi r0, 0x32
    lwz r30, 0x40(r3)
    mr r28, r3
    beq lbl_8010A694
    bge lbl_80109E1C
    cmpwi r0, 0xb
    beq lbl_8010A278
    bge lbl_80109E04
    cmpwi r0, 0x0
    beq lbl_80109E48
    blt lbl_8010A694
    cmpwi r0, 0xa
    bge lbl_8010A180
    b lbl_8010A694
lbl_80109E04:
    cmpwi r0, 0x28
    beq lbl_8010A694
    bge lbl_8010A694
    cmpwi r0, 0xd
    bge lbl_8010A694
    b lbl_8010A46C
lbl_80109E1C:
    cmpwi r0, 0xef
    beq lbl_8010A660
    bge lbl_80109E38
    cmpwi r0, 0x3c
    beq lbl_8010A694
    blt lbl_8010A694
    b lbl_8010A694
lbl_80109E38:
    cmpwi r0, 0xf1
    beq lbl_8010A688
    bge lbl_8010A694
    b lbl_8010A67C
lbl_80109E48:
    lwz r3, 0x114(r3)
    lwz r26, 0x14(r29)
    lwz r4, 0x3c(r3)
    lha r5, 0x1c(r29)
    lha r6, 0x1e(r29)
    bl fn_80114B0C
    mr r0, r3
    addi r3, r1, 0x70
    mr r25, r0
    bl PSMTXIdentity
    lwz r0, 0x28(r29)
    addi r3, r1, 0x40
    lwz r6, 0x1b0(r28)
    li r4, 0x58
    subfic r5, r0, 0x4000
    lwz r8, lbl_8027703C(r13)
    addi r0, r5, 0x2
    lwz r5, 0x24(r29)
    srawi r7, r0, 2
    addi r0, r7, 0x1000
    subf r30, r6, r5
    rlwinm r5, r7, 2, 16, 29
    rlwinm r0, r0, 2, 16, 29
    lfsx f1, r8, r5
    lfsx f2, r8, r0
    bl PSMTXRotTrig
    addi r4, r1, 0x70
    addi r3, r1, 0x40
    mr r5, r4
    bl PSMTXConcat
    addi r0, r30, 0x2
    lwz r6, lbl_8027703C(r13)
    srawi r5, r0, 2
    addi r3, r1, 0x40
    addi r0, r5, 0x1000
    li r4, 0x59
    rlwinm r5, r5, 2, 16, 29
    rlwinm r0, r0, 2, 16, 29
    lfsx f1, r6, r5
    lfsx f2, r6, r0
    bl PSMTXRotTrig
    addi r4, r1, 0x70
    addi r3, r1, 0x40
    mr r5, r4
    bl PSMTXConcat
    lwz r4, 0x1b0(r28)
    addi r3, r1, 0x70
    lwz r0, 0x24(r29)
    lfs f9, 0xc(r25)
    subf r4, r4, r0
    lfs f8, 0x1c(r25)
    addi r0, r4, 0x2
    lwz r5, lbl_8027703C(r13)
    srawi r4, r0, 2
    lfs f2, 0x70(r29)
    rlwinm r31, r4, 2, 16, 29
    lfs f4, 0x74(r29)
    lfsx f0, r5, r31
    addi r0, r4, 0x1000
    rlwinm r30, r0, 2, 16, 29
    lfs f7, 0x2c(r25)
    fmuls f3, f4, f0
    lfsx f5, r5, r30
    lfs f6, 0x6c(r29)
    fneg f1, f0
    fmuls f0, f4, f5
    stfs f9, 0x28(r1)
    fmadds f3, f6, f5, f3
    stfs f8, 0x2c(r1)
    fmadds f0, f6, f1, f0
    fadds f2, f8, f2
    stfs f7, 0x30(r1)
    fadds f1, f9, f3
    fadds f0, f7, f0
    stfs f2, 0x2c(r1)
    stfs f1, 0x3c(r29)
    stfs f2, 0x40(r29)
    stfs f0, 0x44(r29)
    lwz r4, 0x3c(r26)
    stfs f1, 0x28(r1)
    addi r4, r4, 0x74
    stfs f0, 0x30(r1)
    bl PSMTXCopy
    lwz r5, 0x3c(r26)
    li r0, 0x0
    lfs f0, lbl_8027A2F0(r2)
    mr r3, r25
    lwz r4, 0x0(r5)
    ori r4, r4, 0x20
    stw r4, 0x0(r5)
    lwz r5, lbl_8027703C(r13)
    lwz r4, 0x28(r29)
    lfs f2, 0x38(r29)
    addi r4, r4, 0x2
    lfsx f1, r5, r31
    srawi r4, r4, 2
    rlwinm r6, r4, 2, 16, 29
    fmuls f2, f2, f1
    lfsx f1, r5, r6
    addi r4, r4, 0x1000
    rlwinm r4, r4, 2, 16, 29
    fmuls f1, f2, f1
    stfs f1, 0x54(r29)
    lwz r5, lbl_8027703C(r13)
    lfs f2, 0x38(r29)
    lfsx f1, r5, r4
    fneg f1, f1
    fmuls f1, f2, f1
    stfs f1, 0x58(r29)
    lwz r4, lbl_8027703C(r13)
    lfs f3, 0x38(r29)
    lfsx f2, r4, r30
    lfsx f1, r4, r6
    fmuls f2, f3, f2
    fmuls f1, f2, f1
    stfs f1, 0x5c(r29)
    lwz r5, 0x1b0(r28)
    lwz r4, 0x24(r29)
    subf r4, r5, r4
    stw r4, 0x2c(r29)
    lwz r4, 0x28(r29)
    stw r4, 0x30(r29)
    lwz r4, 0x2c(r29)
    neg r4, r4
    stw r4, 0x30(r24)
    stw r0, 0x34(r24)
    stw r0, 0x38(r24)
    lwz r4, 0x58(r24)
    lwz r6, 0x3c(r4)
    stfs f0, 0x20(r6)
    addi r4, r6, 0x30
    mr r5, r4
    stfs f0, 0x24(r6)
    stfs f0, 0x28(r6)
    lfs f0, 0x20(r6)
    stfs f0, 0x30(r6)
    lfs f0, 0x24(r6)
    stfs f0, 0x34(r6)
    lfs f0, 0x28(r6)
    stfs f0, 0x38(r6)
    bl PSMTXMultVec
    lis r3, lbl_8022342C@ha
    li r4, 0x0
    addi r5, r3, lbl_8022342C@l
    addi r0, r29, 0x3c
    stw r4, 0x60(r5)
    mr r3, r28
    lwz r4, 0xc(r29)
    stw r4, 0x64(r5)
    stw r0, 0x860(r5)
    lwz r4, 0xd4(r29)
    bl fn_80103088
    lis r4, lbl_8022342C@ha
    li r3, 0x1
    addi r4, r4, lbl_8022342C@l
    lwz r0, 0x864(r4)
    stw r0, 0xd4(r29)
    lwz r0, 0x868(r4)
    stw r0, 0xd8(r29)
    bl fn_80108C7C
    stfs f1, 0xc8(r29)
    li r3, 0x2
    bl fn_80108C7C
    stfs f1, 0xcc(r29)
    li r3, 0x1
    lfs f0, lbl_8027A2F4(r2)
    stfs f0, 0xd0(r29)
    lfs f0, 0x3c(r29)
    stfs f0, 0xe0(r29)
    lfs f0, 0x40(r29)
    stfs f0, 0xe4(r29)
    lfs f0, 0x44(r29)
    stfs f0, 0xe8(r29)
    lwz r4, 0xd4(r29)
    lfs f0, 0x0(r4)
    stfs f0, 0x34(r29)
    lfs f1, 0xc8(r29)
    lfs f0, 0x34(r29)
    fmuls f1, f1, f0
    bl fn_80108D1C
    lfs f1, 0xcc(r29)
    li r3, 0x2
    lfs f0, 0x34(r29)
    fmuls f1, f1, f0
    bl fn_80108D1C
    lfs f1, 0xd0(r29)
    lfs f2, lbl_8027A2F0(r2)
    lfs f0, 0x34(r29)
    lwz r3, 0xd8(r29)
    fmuls f3, f1, f0
    stfs f2, 0x28(r1)
    stfs f2, 0x0(r3)
    stfs f3, 0x4(r3)
    stfs f2, 0x8(r3)
    lfs f1, 0xd0(r29)
    lfs f0, 0x34(r29)
    fneg f1, f1
    stfs f3, 0x2c(r1)
    stfs f2, 0x30(r1)
    fmuls f0, f1, f0
    stfs f0, 0x70(r29)
    lfs f1, 0x40(r29)
    lfs f0, 0x70(r29)
    fadds f0, f1, f0
    stfs f0, 0x40(r29)
    b lbl_8010A694
lbl_8010A180:
    lwz r3, 0xd4(r29)
    lfd f0, lbl_8027A300(r2)
    lfs f1, 0x0(r3)
    lfs f2, lbl_8027A2F8(r2)
    stfs f1, 0x34(r29)
    lfs f4, 0xc8(r29)
    lfs f1, 0x34(r29)
    fmul f3, f0, f4
    fmuls f1, f4, f1
    frsp f3, f3
    bl fn_800E413C
    li r3, 0x1
    bl fn_80108D1C
    lfs f4, 0xcc(r29)
    lfd f0, lbl_8027A300(r2)
    lfs f1, 0x34(r29)
    fmul f3, f0, f4
    lfs f2, lbl_8027A2F8(r2)
    fmuls f1, f4, f1
    frsp f3, f3
    bl fn_800E413C
    li r3, 0x2
    bl fn_80108D1C
    lfs f0, 0xe0(r29)
    mr r3, r29
    lfs f1, lbl_8027A308(r2)
    stfs f0, 0x3c(r29)
    lfs f0, 0xe4(r29)
    stfs f0, 0x40(r29)
    lfs f0, 0xe8(r29)
    stfs f0, 0x44(r29)
    lfs f0, 0x54(r29)
    fmuls f0, f0, f1
    stfs f0, 0x54(r29)
    lfs f0, 0x58(r29)
    fmuls f0, f0, f1
    stfs f0, 0x58(r29)
    lfs f0, 0x5c(r29)
    fmuls f0, f0, f1
    stfs f0, 0x5c(r29)
    bl fn_8010C448
    lfs f1, 0x3c(r29)
    lfs f0, lbl_8027A2F0(r2)
    stfs f1, 0xe0(r29)
    lfs f1, 0x40(r29)
    stfs f0, 0x34(r1)
    stfs f1, 0xe4(r29)
    lfs f1, 0x44(r29)
    stfs f0, 0x3c(r1)
    stfs f1, 0xe8(r29)
    lfs f2, 0xd0(r29)
    lfs f1, 0x34(r29)
    lwz r3, 0xd8(r29)
    fmuls f1, f2, f1
    stfs f0, 0x0(r3)
    stfs f1, 0x4(r3)
    stfs f0, 0x8(r3)
    lfs f0, 0x40(r29)
    stfs f1, 0x38(r1)
    fsubs f0, f0, f1
    stfs f0, 0x40(r29)
    b lbl_8010A694
lbl_8010A278:
    lwz r5, 0xc(r29)
    addi r6, r29, 0x3c
    li r4, 0x1
    li r7, 0x0
    bl fn_8010335C
    lwz r0, 0xc4(r29)
    cmpwi r0, 0x0
    beq lbl_8010A694
    bl HSD_Rand
    rlwinm r0, r3, 1, 15, 30
    srawi r0, r0, 16
    addze. r0, r0
    bne lbl_8010A2E8
    bl HSD_Rand
    xoris r3, r3, 0x8000
    lis r0, 0x4330
    stw r3, 0xa4(r1)
    lfd f3, lbl_8027A328(r2)
    stw r0, 0xa0(r1)
    lfd f1, lbl_8027A310(r2)
    lfd f2, 0xa0(r1)
    lfd f0, lbl_8027A318(r2)
    fsub f2, f2, f3
    fmul f1, f1, f2
    fdiv f0, f1, f0
    frsp f0, f0
    fneg f1, f0
    b lbl_8010A31C
lbl_8010A2E8:
    bl HSD_Rand
    xoris r3, r3, 0x8000
    lis r0, 0x4330
    stw r3, 0xac(r1)
    lfd f3, lbl_8027A328(r2)
    stw r0, 0xa8(r1)
    lfd f1, lbl_8027A310(r2)
    lfd f2, 0xa8(r1)
    lfd f0, lbl_8027A318(r2)
    fsub f2, f2, f3
    fmul f1, f1, f2
    fdiv f1, f1, f0
    frsp f1, f1
lbl_8010A31C:
    lfs f0, 0x3c(r29)
    fadds f0, f0, f1
    stfs f0, 0x18(r1)
    bl HSD_Rand
    rlwinm r0, r3, 1, 15, 30
    srawi r0, r0, 16
    addze. r0, r0
    bne lbl_8010A378
    bl HSD_Rand
    xoris r3, r3, 0x8000
    lis r0, 0x4330
    stw r3, 0xb4(r1)
    lfd f3, lbl_8027A328(r2)
    stw r0, 0xb0(r1)
    lfd f1, lbl_8027A310(r2)
    lfd f2, 0xb0(r1)
    lfd f0, lbl_8027A318(r2)
    fsub f2, f2, f3
    fmul f1, f1, f2
    fdiv f0, f1, f0
    frsp f0, f0
    fneg f1, f0
    b lbl_8010A3AC
lbl_8010A378:
    bl HSD_Rand
    xoris r3, r3, 0x8000
    lis r0, 0x4330
    stw r3, 0xbc(r1)
    lfd f3, lbl_8027A328(r2)
    stw r0, 0xb8(r1)
    lfd f1, lbl_8027A310(r2)
    lfd f2, 0xb8(r1)
    lfd f0, lbl_8027A318(r2)
    fsub f2, f2, f3
    fmul f1, f1, f2
    fdiv f1, f1, f0
    frsp f1, f1
lbl_8010A3AC:
    lfs f0, 0x40(r29)
    fadds f0, f0, f1
    stfs f0, 0x1c(r1)
    bl HSD_Rand
    rlwinm r0, r3, 1, 15, 30
    srawi r0, r0, 16
    addze. r0, r0
    bne lbl_8010A408
    bl HSD_Rand
    xoris r3, r3, 0x8000
    lis r0, 0x4330
    stw r3, 0xc4(r1)
    lfd f3, lbl_8027A328(r2)
    stw r0, 0xc0(r1)
    lfd f1, lbl_8027A310(r2)
    lfd f2, 0xc0(r1)
    lfd f0, lbl_8027A318(r2)
    fsub f2, f2, f3
    fmul f1, f1, f2
    fdiv f0, f1, f0
    frsp f0, f0
    fneg f2, f0
    b lbl_8010A43C
lbl_8010A408:
    bl HSD_Rand
    xoris r3, r3, 0x8000
    lis r0, 0x4330
    stw r3, 0xcc(r1)
    lfd f3, lbl_8027A328(r2)
    stw r0, 0xc8(r1)
    lfd f1, lbl_8027A310(r2)
    lfd f2, 0xc8(r1)
    lfd f0, lbl_8027A318(r2)
    fsub f2, f2, f3
    fmul f1, f1, f2
    fdiv f2, f1, f0
    frsp f2, f2
lbl_8010A43C:
    lfs f0, 0x44(r29)
    mr r3, r28
    lfs f1, lbl_8027A320(r2)
    mr r4, r30
    fadds f0, f0, f2
    addi r5, r1, 0x18
    li r6, 0x4
    stfs f0, 0x20(r1)
    bl fn_80102A28
    li r0, 0x0
    stw r0, 0xc4(r29)
    b lbl_8010A694
lbl_8010A46C:
    lwz r5, 0xc(r29)
    addi r6, r29, 0x3c
    li r4, 0x1
    li r7, 0x8
    bl fn_8010335C
    lwz r0, 0xc4(r29)
    cmpwi r0, 0x0
    beq lbl_8010A694
    bl HSD_Rand
    rlwinm r0, r3, 1, 15, 30
    srawi r0, r0, 16
    addze. r0, r0
    bne lbl_8010A4DC
    bl HSD_Rand
    xoris r3, r3, 0x8000
    lis r0, 0x4330
    stw r3, 0xcc(r1)
    lfd f3, lbl_8027A328(r2)
    stw r0, 0xc8(r1)
    lfd f1, lbl_8027A310(r2)
    lfd f2, 0xc8(r1)
    lfd f0, lbl_8027A318(r2)
    fsub f2, f2, f3
    fmul f1, f1, f2
    fdiv f0, f1, f0
    frsp f0, f0
    fneg f1, f0
    b lbl_8010A510
lbl_8010A4DC:
    bl HSD_Rand
    xoris r3, r3, 0x8000
    lis r0, 0x4330
    stw r3, 0xc4(r1)
    lfd f3, lbl_8027A328(r2)
    stw r0, 0xc0(r1)
    lfd f1, lbl_8027A310(r2)
    lfd f2, 0xc0(r1)
    lfd f0, lbl_8027A318(r2)
    fsub f2, f2, f3
    fmul f1, f1, f2
    fdiv f1, f1, f0
    frsp f1, f1
lbl_8010A510:
    lfs f0, 0x3c(r29)
    fadds f0, f0, f1
    stfs f0, 0x8(r1)
    bl HSD_Rand
    rlwinm r0, r3, 1, 15, 30
    srawi r0, r0, 16
    addze. r0, r0
    bne lbl_8010A56C
    bl HSD_Rand
    xoris r3, r3, 0x8000
    lis r0, 0x4330
    stw r3, 0xbc(r1)
    lfd f3, lbl_8027A328(r2)
    stw r0, 0xb8(r1)
    lfd f1, lbl_8027A310(r2)
    lfd f2, 0xb8(r1)
    lfd f0, lbl_8027A318(r2)
    fsub f2, f2, f3
    fmul f1, f1, f2
    fdiv f0, f1, f0
    frsp f0, f0
    fneg f1, f0
    b lbl_8010A5A0
lbl_8010A56C:
    bl HSD_Rand
    xoris r3, r3, 0x8000
    lis r0, 0x4330
    stw r3, 0xb4(r1)
    lfd f3, lbl_8027A328(r2)
    stw r0, 0xb0(r1)
    lfd f1, lbl_8027A310(r2)
    lfd f2, 0xb0(r1)
    lfd f0, lbl_8027A318(r2)
    fsub f2, f2, f3
    fmul f1, f1, f2
    fdiv f1, f1, f0
    frsp f1, f1
lbl_8010A5A0:
    lfs f0, 0x40(r29)
    fadds f0, f0, f1
    stfs f0, 0xc(r1)
    bl HSD_Rand
    rlwinm r0, r3, 1, 15, 30
    srawi r0, r0, 16
    addze. r0, r0
    bne lbl_8010A5FC
    bl HSD_Rand
    xoris r3, r3, 0x8000
    lis r0, 0x4330
    stw r3, 0xac(r1)
    lfd f3, lbl_8027A328(r2)
    stw r0, 0xa8(r1)
    lfd f1, lbl_8027A310(r2)
    lfd f2, 0xa8(r1)
    lfd f0, lbl_8027A318(r2)
    fsub f2, f2, f3
    fmul f1, f1, f2
    fdiv f0, f1, f0
    frsp f0, f0
    fneg f2, f0
    b lbl_8010A630
lbl_8010A5FC:
    bl HSD_Rand
    xoris r3, r3, 0x8000
    lis r0, 0x4330
    stw r3, 0xa4(r1)
    lfd f3, lbl_8027A328(r2)
    stw r0, 0xa0(r1)
    lfd f1, lbl_8027A310(r2)
    lfd f2, 0xa0(r1)
    lfd f0, lbl_8027A318(r2)
    fsub f2, f2, f3
    fmul f1, f1, f2
    fdiv f2, f1, f0
    frsp f2, f2
lbl_8010A630:
    lfs f0, 0x44(r29)
    mr r3, r28
    lfs f1, lbl_8027A320(r2)
    mr r4, r30
    fadds f0, f0, f2
    addi r5, r1, 0x8
    li r6, 0x4
    stfs f0, 0x10(r1)
    bl fn_80102A28
    li r0, 0x0
    stw r0, 0xc4(r29)
    b lbl_8010A694
lbl_8010A660:
    lwz r3, 0xc0(r24)
    subic. r0, r3, 0x1
    stw r0, 0xc0(r24)
    bgt lbl_8010A694
    lwz r0, 0xbc(r24)
    stw r0, 0xb8(r24)
    b lbl_8010A694
lbl_8010A67C:
    li r0, 0xf1
    stw r0, 0xb8(r24)
    b lbl_8010A694
lbl_8010A688:
    li r0, -0x1
    li r27, 0x1
    stw r0, 0xb8(r24)
lbl_8010A694:
    mr r3, r27
    lmw r24, 0xd0(r1)
    lwz r0, 0xf4(r1)
    mtlr r0
    addi r1, r1, 0xf0
    blr
}

#else
/* RKO (27/09/26 15:47) — T5.39: C del port del recorrido de proyectiles (crearlos y los filtros de la tabla, sin portar). */
/* 5 listas de 0xC B en lbl_80243578 (+8 primer nodo); nodo: +0 objeto (1 = centinela), +8 siguiente */
extern u8 lbl_80243578[];
extern gu32 lbl_80213478[];         /* filtros int (*)(obj) por índice; [5] borra */
extern gs32 lbl_802773B0;           /* proyectiles activos */
extern u8 lbl_802261D8[];           /* +0x14: modo de juego */
void fn_8010D708(void);

void* get_projectiles(s32 i) { return lbl_80243578 + i * 0xC; }

/* borrar de las 5 listas los proyectiles que cumplan el filtro k */
void fn_8010797C(s32 k) {
    s32 i;

    for (i = 0; i < 5; i++) {
        u8* n = DP(u8, ((gu32*)((u8*)get_projectiles(i) + 8))->v);
        u32 obj;

        while ((obj = ((gu32*)n)->v) != 1) {
            if (GFNCALL(s32 (*)(void*), lbl_80213478[k].v)(DP(void, obj)) != 0)
                GFNCALL(void (*)(void*), lbl_80213478[5].v)(DP(void, obj));
            n = DP(u8, ((gu32*)(n + 8))->v);
        }
    }
}

/* cada frame: con proyectiles activos, filtro 4, salvo en los modos 0x14 y 0x16 */
void fn_801078D8(void) {
    s32 mode;

    if (lbl_802773B0.v != 1) return;
    mode = ((gs32*)(lbl_802261D8 + 0x14))->v;
    if (mode == 0x14 || mode == 0x16) return;
    fn_8010797C(4);
}

void call_zz_8010d708_(void) { fn_8010D708(); }
void fn_80107958(void) { fn_8010797C(5); }

/* RKO (02/10/26 14:13) — T5.47: tablas por índice de los grupos 0x46 de la VM (C del port, escrito desde el asm).
 * lbl_80243578: +0x00 las 5 listas (0xC B cada una); después cuatro tablas de 13 palabras indexadas por i:
 *   +0x3C (lbl_802435B4): i → tabla por j → n nodos dinámicos (fn_80067D6C) de cada submodelo;
 *   +0x70 (lbl_802435E8): i → tabla por j → modelo (0x46/06 lo guarda, 0x46/07 lo recupera);
 *   +0xA4 / +0xD8 (lbl_80243650): i → pools de nodos de 0x2A8 / 0x204 B (fn_80012CF8).
 * Índices y desplazamientos en u32, como el asm (la consola da la vuelta en 32 bits). */
#include "game/slib.h"
#include "guest/ppcfp.h"

#define EP_U32(a)  (DP(gu32, (a))->v)
#define EP_S32(a)  (DP(gs32, (a))->v)
#define EP_S16(a)  (DP(gs16, (a))->v)
#define EP_F32(a)  (DP(gf32, (a))->v)
#define EP_TBL(off, i) (GADDR(lbl_80243578) + (off) + ((u32)(i) << 2)) /* dirección de la palabra i de la tabla */
#define EP_POOL GADDR(lbl_80222BA8)

extern u8 lbl_80228F28[];          /* +0x60: lista de nodos dinámicos de los proyectiles */
extern gs16 lbl_80202CC8[];        /* por tipo k: nº de huecos de cada nodo */
extern u8 lbl_80202D64[];          /* por tipo k: 11 s16 (0x16 B) con el material de cada hueco */
extern const gf32 lbl_8027A2B8;    /* 0.0 */
extern const gf32 lbl_8027A2E8;    /* leído con lfs */
extern gu32 lbl_802773BC;
extern gu32 lbl_802773C0;          /* 8 B; aquí solo la primera palabra */
void* fn_80012CF8(int count, u32 size);
void fn_80067D14(u8* node, void* list);
void* fn_80067D6C(s32 n, void* list);   /* model1.c, sin C del port: nodo dinámico con n huecos */
void fn_80067C50(u8* node, int mode);
void fn_80067A88(u8* node, void* list);
void* fn_8006BE8C(void* model, s32 i);
void fn_8010F548(void);
u32 fn_8010F57C(void);

/* 0x46/07: modelo j del juego de tablas i */
u32 fn_80109418(s32 i, s32 j) {
    return EP_U32(EP_U32(EP_TBL(0x70, i)) + ((u32)j << 2));
}

/* 0x46/06: guarda el modelo v en (i, j) */
void fn_80109434(s32 i, s32 j, u32 v) {
    EP_U32(EP_U32(EP_TBL(0x70, i)) + ((u32)j << 2)) = v;
}

/* 0x46/02: reserva las tablas de i: n1 nodos de cada pool, n2 entradas por tabla */
void fn_80109898(s32 i, s32 n1, s32 n2) {
    if (n1 > 0) {
        u32 p = GADDR(fn_80012CF8(n1, 0x204));

        EP_U32(EP_TBL(0xD8, i)) = p;
        p = GADDR(fn_80012CF8(n1, 0x2A8));
        EP_U32(EP_TBL(0xA4, i)) = p;
    }
    if (n2 > 0) {
        u32 p = GADDR(M_Alloc_Full(lbl_80222BA8, (u32)n2 << 2));

        EP_U32(EP_TBL(0x70, i)) = p;
        p = GADDR(M_Alloc_Full(lbl_80222BA8, (u32)n2 << 2));
        EP_U32(EP_TBL(0x3C, i)) = p;
    }
}

/* 0x46/03: libera las cuatro tablas de i (en orden +0xD8, +0xA4, +0x70, +0x3C) */
void fn_801094E0(s32 i) {
    static const u32 offs[4] = {0xD8, 0xA4, 0x70, 0x3C};
    int t;

    for (t = 0; t < 4; t++) {
        u32 a = EP_TBL(offs[t], i);
        u32 p = EP_U32(a);

        if (p != 0) {
            SLIB_M_Free(EP_POOL, DP(void, p));
            EP_U32(a) = 0;
        }
    }
}

/* 0x46/05: devuelve a la lista los n nodos de (i, j) y libera su tabla (no la pone a 0) */
void fn_80109450(s32 i, s32 j, s32 n) {
    s32 k;
    u32 row;

    for (k = 0; k < n; k++) {
        row = EP_U32(EP_U32(EP_TBL(0x3C, i)) + ((u32)j << 2));
        fn_80067D14(DP(u8, EP_U32(row + ((u32)k << 2))), lbl_80228F28 + 0x60);
    }
    row = EP_U32(EP_U32(EP_TBL(0x3C, i)) + ((u32)j << 2));
    if (row != 0) SLIB_M_Free(EP_POOL, DP(void, row));
}

/* 0x46/04: para el modelo (i, j), n nodos dinámicos de tipo k, uno por submodelo (desde el 1): cada hueco h
 * (0x40 B) apunta a la textura del material lbl_80202D64[k][h] del submodelo (o -1 si no existe) */
void fn_801095D8(s32 i, s32 j, s32 k, s32 n) {
    u32 model = EP_U32(EP_U32(EP_TBL(0x70, i)) + ((u32)j << 2));
    u32 cnt = GADDR(lbl_80202CC8) + ((u32)k << 1);
    u32 mat0 = GADDR(lbl_80202D64) + (u32)k * 0x16;
    s32 m;

    if (n <= 0) return;
    {
        u32 p = GADDR(M_Alloc_Full(lbl_80222BA8, (u32)n << 2));

        EP_U32(EP_U32(EP_TBL(0x3C, i)) + ((u32)j << 2)) = p;
    }
    for (m = 0; m < n; m++) {
        u32 node, sub, mat, slot;
        s32 h;

        node = GADDR(fn_80067D6C(EP_S16(cnt), lbl_80228F28 + 0x60));
        EP_U32(EP_U32(EP_U32(EP_TBL(0x3C, i)) + ((u32)j << 2)) + ((u32)m << 2)) = node;
        node = EP_U32(EP_U32(EP_U32(EP_TBL(0x3C, i)) + ((u32)j << 2)) + ((u32)m << 2));
        EP_U32(node + 0x30) = 8;
        fn_80067C50(DP(u8, node), 1);
        sub = GADDR(fn_8006BE8C(DP(void, model), m + 1));
        if (sub == 0) return;
        mat = mat0;
        slot = 0;
        for (h = 0; h < EP_S16(cnt); h++) {
            u32 tbl = EP_U32(sub + 0x28);
            u32 s = EP_U32(node + 0x3C) + slot;
            s32 want = EP_S16(mat);
            s32 idx;
            u32 tex;

            if (tbl == 0) {
                idx = -1;
            } else {
                s32 have = EP_S16(tbl);

                idx = (have <= 0 || want >= have) ? -1 : want;
            }
            tex = EP_U32(EP_U32(sub + 0x3C) + (u32)idx * 0xB4 + 0xA8) + 0x44;
            if (h == 0) {
                EP_U32(s) = 8;
                if (tex != 0) {
                    EP_U32(s + 4) = tex;
                    EP_U32(s + 0xC) = tex;
                }
                EP_F32(s + 0x20) = lbl_8027A2B8.v;
                EP_F32(s + 0x24) = lbl_8027A2B8.v;
                EP_F32(s + 0x28) = lbl_8027A2B8.v;
                EP_F32(s + 0x2C) = lbl_8027A2E8.v;
                EP_F32(s + 0x30) = lbl_8027A2B8.v;
                EP_F32(s + 0x34) = lbl_8027A2B8.v;
                EP_F32(s + 0x38) = lbl_8027A2B8.v;
                EP_F32(s + 0x2C) = lbl_8027A2E8.v;
                if (tex == 0) EP_U32(s) |= 2;
                EP_U32(s) |= 0x30001000;
            } else { /* h == 1 y h > 1: el mismo código */
                EP_U32(s) = 4;
                EP_U32(s) |= 0x800;
                if (tex != 0) EP_U32(s + 4) = tex;
                EP_F32(s + 0x20) = lbl_8027A2B8.v;
                EP_F32(s + 0x24) = lbl_8027A2B8.v;
                EP_F32(s + 0x28) = lbl_8027A2B8.v;
                EP_F32(s + 0x2C) = lbl_8027A2E8.v;
                if (tex == 0) EP_U32(s) |= 2;
                EP_U32(s) |= 0x1000;
            }
            EP_S32(s + 8) = want;
            slot += 0x40;
            mat += 2;
        }
        fn_80067A88(DP(u8, node), lbl_80228F28 + 0x60);
    }
}

/* 0x46/00: vacía las cuatro tablas, deja las 5 listas vacías (centinela 1, anterior y siguiente = la cabeza) y
 * activa los proyectiles */
void fn_80109944(void) {
    s32 t, l;

    for (t = 0; t < 13; t++) {
        EP_U32(EP_TBL(0xD8, t)) = 0;
        EP_U32(EP_TBL(0xA4, t)) = 0;
        EP_U32(EP_TBL(0x70, t)) = 0;
        EP_U32(EP_TBL(0x3C, t)) = 0;
    }
    for (l = 0; l < 5; l++) {
        u32 h = GADDR(lbl_80243578) + (u32)l * 0xC;

        EP_U32(h) = 1;
        EP_U32(h + 4) = h;
        EP_U32(h + 8) = h;
    }
    fn_8010F57C();
    lbl_802773BC.v = 0;
    lbl_802773C0.v = 0xFFFF;
    lbl_802773B0.v = 1;
}

/* 0x46/01 */
void fn_801095B0(void) {
    fn_8010F548();
    lbl_802773B0.v = 0;
}

/* RKO (02/10/26 14:19) — T5.47: accesores del proyectil actual (lbl_802773B8, que fija set_current_projectile) para
 * los grupos 0x47-0x4D/0x50 de la VM. C del port escrito desde el asm; el asm relee lbl_802773B8 en cada acceso y
 * aquí también. Las escalas de los floats son fmul en doble por lbl_8027A2C0 y frsp. */
extern gu32 lbl_802773B8;          /* proyectil actual (dirección de consola) */
extern const gf64 lbl_8027A2C0;    /* escala de los floats del script */
extern const gf32 lbl_8027A2C8;
extern const gf32 lbl_8027A2CC;
extern const gf32 lbl_8027A2D0;
extern const gf32 lbl_8027A2D4;
extern const gf32 lbl_8027A2D8;
extern const gf32 lbl_8027A2DC;
extern const gf32 lbl_8027A2E4;
extern const gf64 lbl_8027A2A8;    /* 2^52 + 2^31 (s32 → float) */
extern gu32 lbl_8027703C;          /* tabla de senos (0x4000 entradas) */
extern gu32 lbl_802261C8[4];       /* cabezas de las 4 listas de equipo */
void* fn_8010F304(void* proj, void* data); /* sin TU, sin C del port */
void fn_80063EE4(void* m, f32 frame);
void fn_80065CA4(u8* m);
void PSMTXMultVec(const f32* m, const void* src, void* dst);
void* F_LoadMalloc(void* pool, u32 size);
f32 fn_80062090(void);
f32 PSVECMag(const void* v);

#define EP_CUR (lbl_802773B8.v)
#define EP_SCALE(x) PPC_FRSP(lbl_8027A2C0.v * (f64)(x))
/* bit 29 (0x4) de la palabra 0 de [[cur+0xC8]+0x114]: lado (invierte x) */
#define EP_FLIP() ((EP_U32(EP_U32(EP_U32(EP_CUR + 0xC8) + 0x114)) & 4) != 0)

void fn_801083B0(u32 flags) {
    u32 p = EP_U32(EP_CUR + 0x1F8);

    if (p == 0) return;
    EP_U32(p + 0x14) |= flags;
}

void fn_801083D0(s32 k, void* data) {
    if (k == 0) {
        u32 p = GADDR(fn_8010F304(DP(void, EP_CUR), data));

        EP_U32(EP_CUR + 0x1F8) = p;
    }
}

u32 fn_80108408(void) { return EP_U32(EP_CUR + 0xC8); }

void fn_80108414(u32 v) {
    u32 c = EP_CUR;

    EP_U32(c + 0x48) = 0;
    EP_U32(c + 0x50) = v;
    EP_U32(c + 0x54) = 0;
}

void fn_8010842C(u32 v) { EP_U32(EP_CUR + 0x4C) = v; }
void fn_80108438(u32 v) { EP_U32(EP_CUR + 0x40) = v; }
void fn_80108444(u32 v) { EP_U32(EP_CUR + 0x3C) = v; }

void fn_80108450(u32 x, u32 y, f32 f1, f32 f2, f32 f3, f32 f4, f32 f5, f32 f6) {
    u32 c = EP_CUR;

    EP_U32(c + 0x1B0) = x;
    EP_U32(c + 0x1D8) = y;
    EP_F32(c + 0x1B4) = EP_SCALE(f1);
    EP_F32(c + 0x1B8) = EP_SCALE(f2);
    EP_F32(c + 0x1BC) = EP_SCALE(f3);
    EP_F32(c + 0x1CC) = EP_SCALE(f4);
    EP_F32(c + 0x1D0) = EP_SCALE(f5);
    EP_F32(c + 0x1D4) = EP_SCALE(f6);
}

void fn_801084AC(u32 addr) { EP_U32(EP_CUR + 0xA0) = addr; }
s16 fn_801084B8(void) { return EP_S16(EP_CUR + 0xC4); }
u32 fn_801084C4(s32 i) { return EP_U32(EP_CUR + ((u32)i << 2) + 0x180); }
void fn_801084D8(s32 i, u32 addr) { EP_U32(EP_CUR + ((u32)i << 2) + 0x198) = addr; }
void fn_801084EC(s32 i, u32 v) { EP_U32(EP_CUR + ((u32)i << 2) + 0x180) = v; }

void fn_80108500(s32 i, f32 x, f32 y, f32 z) {
    u32 c = EP_CUR;

    if (EP_FLIP())
        EP_F32(c + (u32)i * 0xC + 0x168) = PPC_FRSP(-(lbl_8027A2C0.v * (f64)x));
    else
        EP_F32(c + (u32)i * 0xC + 0x168) = EP_SCALE(x);
    EP_F32(EP_CUR + (u32)i * 0xC + 0x16C) = EP_SCALE(y);
    EP_F32(EP_CUR + (u32)i * 0xC + 0x170) = EP_SCALE(z);
}

void fn_80108584(f32 v) { EP_F32(EP_CUR + 0x138) = EP_SCALE(v); }
void fn_8010859C(f32 v) { EP_F32(EP_CUR + 0x134) = EP_SCALE(v); }

void fn_801085B4(f32 v) {
    u32 c = EP_CUR;

    EP_F32(c + 0x130) = EP_FLIP() ? PPC_FRSP(-(lbl_8027A2C0.v * (f64)v)) : EP_SCALE(v);
}

void fn_801085F8(f32 x, f32 y, f32 z) {
    u32 c = EP_CUR;

    EP_F32(c + 0x130) = EP_FLIP() ? PPC_FRSP(-(lbl_8027A2C0.v * (f64)x)) : EP_SCALE(x);
    EP_F32(EP_CUR + 0x134) = EP_SCALE(y);
    EP_F32(EP_CUR + 0x138) = EP_SCALE(z);
}

void fn_80108660(s32 x, s32 y) {
    EP_S16(EP_CUR + 0xE0) = (s16)x;
    EP_S16(EP_CUR + 0xE2) = (s16)y;
}

/* hueco i del modelo [cur+0xD8]: posición (x, y, z, 0), flag 0x80; [cur+0xF8] = máx(x, y, z) */
void fn_80108674(s32 i, f32 x, f32 y, f32 z) {
    u32 m = EP_U32(EP_CUR + 0xD8);
    u32 p = EP_U32(m + 0x3C) + (u32)i * 0xB4 + 0x14;
    f32 v;

    EP_F32(p) = x;
    EP_F32(p + 4) = y;
    EP_F32(p + 8) = z;
    EP_F32(p + 0xC) = lbl_8027A2B8.v;
    EP_U32(EP_U32(m + 0x3C) + (u32)i * 0xB4) |= 0x80;
    EP_F32(EP_CUR + 0xF8) = x;
    v = EP_F32(EP_CUR + 0xF8);
    EP_F32(EP_CUR + 0xF8) = (y > v) ? y : v; /* ble (no mayor): con NaN se queda el de memoria */
    v = EP_F32(EP_CUR + 0xF8);
    EP_F32(EP_CUR + 0xF8) = (z > v) ? z : v;
}

/* como fn_80108674 con el vector de 4 floats v (puntero del host) */
void fn_80108718(s32 unused, s32 i, void* v) {
    u32 m = EP_U32(EP_CUR + 0xD8);
    u32 p = EP_U32(m + 0x3C) + (u32)i * 0xB4 + 0x14;
    gf32* src = (gf32*)v;
    f32 a, b;

    (void)unused;
    EP_F32(p) = src[0].v;
    EP_F32(p + 4) = src[1].v;
    EP_F32(p + 8) = src[2].v;
    EP_F32(p + 0xC) = src[3].v;
    EP_U32(EP_U32(m + 0x3C) + (u32)i * 0xB4) |= 0x80;
    EP_F32(EP_CUR + 0xF8) = src[0].v;
    a = src[1].v;
    b = EP_F32(EP_CUR + 0xF8);
    EP_F32(EP_CUR + 0xF8) = (a > b) ? a : b; /* ble (no mayor): con NaN se queda el de memoria */
    a = src[2].v;
    b = EP_F32(EP_CUR + 0xF8);
    EP_F32(EP_CUR + 0xF8) = (a > b) ? a : b;
}

void fn_801087B0(f32 v) { EP_F32(EP_CUR + 0xFC) = v; }

void fn_801087BC(u32 unused, f32 v) {
    (void)unused;
    fn_80063EE4(DP(void, EP_U32(EP_CUR + 0xD8)), v);
}

void fn_801087E4(s32 x, s32 y) {
    u32 c = EP_CUR;

    EP_U32(c + 0xE8) = EP_FLIP() ? (0u - (u32)x) << 4 : (u32)x << 4;
    EP_U32(EP_CUR + 0xEC) = (u32)y << 4;
}

/* cuenta atrás de [cur+0x144]: 1 si llega a <= 0 */
s32 fn_80108824(void) {
    EP_S16(EP_CUR + 0x144) = (s16)(EP_S16(EP_CUR + 0x144) - 1);
    return EP_S16(EP_CUR + 0x144) <= 0;
}

/* cuenta atrás de [cur+0x144] según las condiciones de [cur+0x10] y del objetivo ([[[cur+0x5C]+0x6C]+0x10]): la
 * primera de las máscaras que tenga alguno de los dos decide; sin ninguna, resta [cur+0x72] salvo con 0x100000 */
s32 fn_8010884C(void) {
    static const u32 masks[9] = {0x40000000, 0x20000000, 0x10000000, 0x08000000, 0x04000000,
                                 0x02000000, 0x00800000, 0x00400000, 0x00200000};
    u32 c = EP_CUR;
    u32 t = EP_U32(c + 0x5C);
    u32 tf, cf;
    int n;

    if (t == 0) return 0;
    tf = EP_U32(EP_U32(t + 0x6C) + 0x10);
    if (tf & 0x20000) return 0;
    cf = EP_U32(c + 0x10);
    for (n = 0; n < 9; n++) {
        u32 m = masks[n];

        if ((cf & m) == 0 && (tf & m) == 0) continue;
        if (cf & m) {
            if ((tf & m) != 0 && (cf & 0x100000) == 0)
                EP_S16(c + 0x144) = (s16)(EP_S16(c + 0x144) - EP_S16(c + 0x72));
        } else {
            EP_S16(c + 0x144) = 0;
        }
        goto done;
    }
    if ((cf & 0x100000) == 0) EP_S16(c + 0x144) = (s16)(EP_S16(c + 0x144) - EP_S16(c + 0x72));
done:
    if (EP_S16(c + 0x144) <= 0) EP_S16(c + 0x144) = 0;
    return EP_S16(c + 0x144) <= 0;
}

void fn_80108BE0(s32 v) {
    EP_S16(EP_CUR + 0x144) = (s16)v;
    EP_S16(EP_CUR + 0x70) = (s16)v;
}

void fn_80108BF4(void) {
    u32 p = EP_U32(GADDR(lbl_802261D8) + 0x221C);
    u32 n = EP_U32(p + 0x34) + 1;

    EP_U32(p + 0x34) = n;
    EP_U32(EP_CUR + 0x2C) = n;
}

/* hueco i (0x40 B) del nodo dinámico [cur+0x58]: bit 0x2 (oculto si on != 1) y 0x20000 copiado de [cur+0x9C] */
void fn_80108C18(s32 i, s32 on) {
    u32 s = EP_U32(EP_U32(EP_CUR + 0x58) + 0x3C) + ((u32)i << 6);

    if (on == 1)
        EP_U32(s) &= ~2u;
    else
        EP_U32(s) |= 2;
    if (EP_U32(EP_CUR + 0x9C) & 0x20000)
        EP_U32(s) |= 0x20000;
    else
        EP_U32(s) &= ~0x20000u;
}

f32 fn_80108C7C(s32 i) { return EP_F32(EP_U32(EP_U32(EP_CUR + 0x58) + 0x3C) + ((u32)i << 6) + 0x2C); }

void fn_80108C98(s32 i, f32 x, f32 y, f32 z, f32 w) {
    u32 s = EP_U32(EP_U32(EP_CUR + 0x58) + 0x3C) + ((u32)i << 6);

    EP_U32(s) &= ~0x800u;
    if (EP_U32(EP_CUR + 0x9C) & 0x20000)
        EP_U32(s) |= 0x20000;
    else
        EP_U32(s) &= ~0x20000u;
    EP_F32(s + 0x20) = EP_SCALE(x);
    EP_F32(s + 0x24) = EP_SCALE(y);
    EP_F32(s + 0x28) = EP_SCALE(z);
    EP_F32(s + 0x2C) = EP_SCALE(w);
}

void fn_80108D1C(s32 i, f32 v) {
    u32 c = EP_CUR;
    u32 s = EP_U32(EP_U32(c + 0x58) + 0x3C) + ((u32)i << 6);

    if (EP_U32(c + 0x9C) & 0x20000)
        EP_U32(s) |= 0x20000;
    else
        EP_U32(s) &= ~0x20000u;
    EP_F32(s + 0x2C) = EP_SCALE(v);
}

void fn_80108D6C(s32 x, s32 y) {
    u32 c = EP_CUR;

    EP_U32(c + 0x1C) = EP_FLIP() ? (0u - (u32)x) << 4 : (u32)x << 4;
    EP_U32(EP_CUR + 0x24) = (u32)y << 4;
}

/* velocidad (x, y) del proyectil en [cur+0x20]/[cur+0x28], escalada según el modo k y el estado del dueño */
void fn_80108DAC(s32 x, s32 y, s32 k) {
    f32 fx = PPC_FRSP((f64)x), fy = PPC_FRSP((f64)y);
    u32 o, c;

    if (k == 1) {
        u32 st;
        f32 s = lbl_8027A2C8.v;

        o = EP_U32(EP_CUR + 0xC8);
        st = EP_U32(o + 0x154);
        if (st & 1) s = s + lbl_8027A2CC.v;
        if (st & 2) s = s + lbl_8027A2D0.v;
        if (EP_S32(o + 0x1C) == 0x22 && (EP_U32(o + 0x854) & 2)) s = s + lbl_8027A2D4.v;
        if ((EP_U32(GADDR(lbl_802261D8) + 8) & 0x40000000) && EP_U32(o + 0x34) != 0) {
            s32 t = EP_S32(EP_U32(o + 0x34) + 0x94);

            if (t == 1)
                s = s + lbl_8027A2D8.v;
            else if (t == 2)
                s = s + lbl_8027A2CC.v;
        }
        fx = PPC_FMULS(fx, s);
        fy = PPC_FMULS(fy, s);
    } else if (k == 2) {
        if (EP_U32(EP_U32(EP_CUR + 0xC8) + 0x154) & 0x10) {
            fx = PPC_FMULS(fx, lbl_8027A2DC.v);
            fy = PPC_FMULS(fy, lbl_8027A2DC.v);
        }
    }
    c = EP_CUR;
    o = EP_U32(c + 0xC8);
    if (EP_U32(o + 0x154) & 0x40000000) {
        fx = PPC_FMULS(fx, lbl_8027A2D0.v);
        fy = PPC_FMULS(fy, lbl_8027A2D0.v);
    }
    if (EP_S32(o + 0x1C) == 8 && (EP_U32(o) & 0x01000000) && (EP_U32(o) & 0x80000000)) {
        fx = PPC_FMULS(fx, lbl_8027A2D0.v);
        fy = PPC_FMULS(fy, lbl_8027A2D0.v);
    }
    EP_S32(c + 0x20) = PPC_FCTIWZ(fx);
    EP_S32(EP_CUR + 0x28) = PPC_FCTIWZ(fy);
}

/* [[cur+0x68]+off] & m */
u32 fn_80108F38(u32 m) { return EP_U32(EP_U32(EP_CUR + 0x68) + 0x14C) & m; }
u32 fn_80108F4C(u32 m) { return EP_U32(EP_U32(EP_CUR + 0x68) + 0x12C) & m; }
u32 fn_80108F60(u32 m) { return EP_U32(EP_U32(EP_CUR + 0x68) + 0x134) & m; }
u32 fn_80108F74(u32 m) { return EP_U32(EP_U32(EP_CUR + 0x68) + 0x130) & m; }
u32 fn_80108F88(u32 m) { return EP_U32(EP_U32(EP_CUR + 0x68) + 0x13C) & m; }
u32 fn_80108F9C(u32 m) { return EP_U32(EP_U32(EP_CUR + 0x68) + 0x138) & m; }

/* palabras de flags del proyectil (+0x14, +0x10, +0xC, +0x8, +0x4, +0x0): consultar, poner, quitar, fijar */
u32 fn_80108FB0(u32 m) { return EP_U32(EP_CUR + 0x14) & m; }
void fn_80108FC0(u32 m) { EP_U32(EP_CUR + 0x14) |= m; }
void fn_80108FD4(u32 m) { EP_U32(EP_CUR + 0x14) &= ~m; }
void fn_80108FE8(u32 v) { EP_U32(EP_CUR + 0x14) = v; }
u32 fn_80108FF4(u32 m) { return EP_U32(EP_CUR + 0x10) & m; }
void fn_80109004(u32 m) { EP_U32(EP_CUR + 0x10) |= m; }
void fn_80109018(u32 m) { EP_U32(EP_CUR + 0x10) &= ~m; }
void fn_8010902C(u32 v) { EP_U32(EP_CUR + 0x10) = v; }
u32 fn_80109038(u32 m) { return EP_U32(EP_CUR + 0xC) & m; }
void fn_80109048(u32 m) { EP_U32(EP_CUR + 0xC) |= m; }
void fn_8010905C(u32 m) { EP_U32(EP_CUR + 0xC) &= ~m; }
void fn_80109070(u32 v) { EP_U32(EP_CUR + 0xC) = v; }
u32 fn_8010907C(u32 m) { return EP_U32(EP_CUR + 0x8) & m; }
void fn_8010908C(u32 m) { EP_U32(EP_CUR + 0x8) |= m; }
void fn_801090A0(u32 m) { EP_U32(EP_CUR + 0x8) &= ~m; }
void fn_801090B4(u32 v) { EP_U32(EP_CUR + 0x8) = v; }
u32 fn_801090C0(u32 m) { return EP_U32(EP_CUR + 0x4) & m; }
void fn_801090D0(u32 m) { EP_U32(EP_CUR + 0x4) |= m; }
void fn_801090E4(u32 m) { EP_U32(EP_CUR + 0x4) &= ~m; }
void fn_801090F8(u32 v) { EP_U32(EP_CUR + 0x4) = v; }
u32 fn_80109104(u32 m) { return EP_U32(EP_CUR) & m; }
void fn_80109114(u32 m) { EP_U32(EP_CUR) |= m; }
void fn_80109128(u32 m) { EP_U32(EP_CUR) &= ~m; }
void fn_8010913C(u32 v) { EP_U32(EP_CUR) = v; }

/* flags de los huecos del modelo [cur+0xD8] (0xB4 B cada uno): el i, o todos ([+0x38]) con i < 0 */
void fn_80109148(u32 unused, s32 i, u32 set, u32 clr) {
    u32 m = EP_U32(EP_CUR + 0xD8);
    s32 end;

    (void)unused;
    if (i < 0) {
        end = EP_S32(m + 0x38);
        i = 0;
    } else {
        end = i + 1;
    }
    for (; i < end; i++) {
        u32 a = EP_U32(m + 0x3C) + (u32)i * 0xB4;

        EP_U32(a) |= set;
        a = EP_U32(m + 0x3C) + (u32)i * 0xB4;
        EP_U32(a) &= ~clr;
    }
}

void fn_80109254(u32 unused, u32 set, u32 clr) {
    u32 m = EP_U32(EP_CUR + 0xD8);

    (void)unused;
    EP_U32(m) |= set;
    EP_U32(m) &= ~clr;
}

/* modo de posición: con 1, actualiza el modelo y lleva el hueco 0 del nodo dinámico al espacio de su matriz */
void fn_80109278(s32 x) {
    if (x == 1) {
        u32 s;

        fn_80065CA4(DP(u8, EP_U32(EP_CUR + 0xD8)));
        s = EP_U32(EP_U32(EP_CUR + 0x58) + 0x3C);
        EP_F32(s + 0x30) = EP_F32(s + 0x20);
        EP_F32(s + 0x34) = EP_F32(s + 0x24);
        EP_F32(s + 0x38) = EP_F32(s + 0x28);
        PSMTXMultVec(DP(f32, EP_U32(s + 4)), DP(void, s + 0x30), DP(void, s + 0x30));
    }
    EP_S32(EP_CUR + 0x18) = x;
}

u32 fn_801092F0(u32 m) { return EP_U32(EP_CUR + 0x9C) & m; }

void fn_80109300(u32 set, u32 clr) {
    EP_U32(EP_CUR + 0x9C) |= set;
    EP_U32(EP_CUR + 0x9C) &= ~clr;
}

void fn_80109324(void) {
    u32 p = EP_U32(EP_CUR + 0x200);

    if (p == 0) return;
    SLIB_M_Free(EP_POOL, DP(void, p));
    EP_U32(EP_CUR + 0x200) = 0;
    EP_U32(EP_CUR + 0x1FC) = 0;
}

void fn_80109370(s32 n) {
    u32 p;

    EP_S32(EP_CUR + 0x1FC) = n;
    p = GADDR(F_LoadMalloc(lbl_80222BA8, (u32)n << 2));
    EP_U32(EP_CUR + 0x200) = p;
}

void set_current_projectile(void* p) { lbl_802773B8.v = GADDR(p); }

/* equipo (0-3) del personaje c según su cabeza de lista [c+0x970]; -1 si no es ninguna */
s32 fn_801093B8(void* c) {
    u32 h = ((gu32*)((u8*)c + 0x970))->v;
    s32 t;

    for (t = 0; t < 4; t++)
        if (h == lbl_802261C8[t].v) return t;
    return -1;
}

/* RKO (02/10/26 14:20) — T5.47: fn_801080FC (0x48/xx: ¿ha llegado al suelo?) y create_projectile (nodo del pool
 * [lbl_80243650 + 4·k], 0x204 B a cero y read_projectile). C del port escrito desde el asm. */
#include <string.h>
s32 read_projectile(void* obj, void* script, s32 z, s32 d, s32 k); /* sin TU, sin C del port; 0 = error */

/* altura y del hueco i del modelo [cur+0xD8] (o del 0 con el radio) frente al suelo; si la toca o la pasa, según k:
 * 1 → flag 0x100; 2 → rebote (velocidad +0x148 a +0x154, flags 0x40/0x80, y = suelo + f); otro → avanza por el
 * ángulo (+0xF0, +0xF4) con la velocidad [+0xFC]·lbl_8027A2D0. Devuelve 1 si tocó. */
s32 fn_801080FC(s32 i, f32 f, s32 k) {
    u32 c = EP_CUR;
    f32 px, py, pz;

    (void)px;
    (void)pz;
    if (k >= 3 || k < 1) {
        if (i != 0) {
            u32 tbl = EP_U32(EP_U32(c + 0xD8) + 0x3C);
            u32 a = EP_U32(tbl + 0xA8);
            u32 b = EP_U32(tbl + (u32)i * 0xB4 + 0xA8);
            gf32 d[3]; /* vector a → b (big-endian, como lo lee PSVECMag) */
            f32 mag;

            px = EP_F32(a + 0x50);
            py = EP_F32(a + 0x60);
            pz = EP_F32(a + 0x70);
            d[0].v = EP_F32(b + 0x50) - px;
            d[1].v = EP_F32(b + 0x60) - py;
            d[2].v = EP_F32(b + 0x70) - pz;
            mag = PSVECMag((const void*)d);
            py = py - (mag + f);
        } else {
            u32 a = EP_U32(EP_U32(EP_U32(c + 0xD8) + 0x3C) + 0xA8);
            f32 r;

            px = EP_F32(a + 0x50);
            py = EP_F32(a + 0x60);
            pz = EP_F32(a + 0x70);
            r = fn_80108C7C(2);
            py = py - (f + r);
        }
    } else {
        u32 b = EP_U32(EP_U32(EP_U32(c + 0xD8) + 0x3C) + (u32)i * 0xB4 + 0xA8);

        py = EP_F32(b + 0x60) - f;
        px = EP_F32(b + 0x50);
        pz = EP_F32(b + 0x70);
    }
    {
        f32 g = fn_80062090();

        if (!(py <= g)) return 0;
    }
    if (k == 2) {
        f32 z = lbl_8027A2B8.v;

        EP_F32(c + 0x154) = EP_F32(c + 0x148);
        EP_F32(c + 0x148) = z;
        EP_F32(c + 0x14C) = z;
        EP_F32(c + 0x150) = z;
        if (!(EP_F32(c + 0x154) < lbl_8027A2E4.v)) /* bge (no menor): NaN también */
            EP_U32(EP_CUR + 0x9C) |= 0x40;
        else
            EP_U32(EP_CUR + 0x9C) |= 0x80;
        EP_F32(c + 0x104) = f + fn_80062090();
    } else if (k == 1) {
        EP_U32(EP_CUR + 0x9C) |= 0x100;
    } else {
        u32 sn = lbl_8027703C.v;
        f32 sp = PPC_FMULS(EP_F32(c + 0xFC), lbl_8027A2D0.v);
        f32 t;

        t = PPC_FMULS(sp, EP_F32(sn + ((EP_U32(c + 0xF0) + 2) & 0xFFFC)));
        t = PPC_FMULS(t, EP_F32(sn + ((EP_U32(c + 0xF4) + 2) & 0xFFFC)));
        EP_F32(c + 0x100) = EP_F32(c + 0x100) + t;
        sn = lbl_8027703C.v;
        t = -EP_F32(sn + ((((u32)((s32)(EP_U32(c + 0xF4) + 2) >> 2) + 0x1000) << 2) & 0xFFFC));
        EP_F32(c + 0x104) = PPC_FMADDS(sp, t, EP_F32(c + 0x104));
        sn = lbl_8027703C.v;
        t = PPC_FMULS(sp, EP_F32(sn + ((((u32)((s32)(EP_U32(c + 0xF0) + 2) >> 2) + 0x1000) << 2) & 0xFFFC)));
        t = PPC_FMULS(t, EP_F32(sn + ((EP_U32(c + 0xF4) + 2) & 0xFFFC)));
        EP_F32(c + 0x108) = EP_F32(c + 0x108) + t;
    }
    return 1;
}

/* nodo libre del pool del equipo k (lista simple: palabra 0 = siguiente; el objeto empieza en +4) */
void* create_projectile(void* script, s32 d, s32 k) {
    u32 pool = EP_U32(EP_TBL(0xD8, k));
    u32 n = EP_U32(pool);
    u32 obj;

    if (n == 0) {
        obj = 0;
    } else {
        EP_U32(pool) = EP_U32(n);
        obj = n + 4;
    }
    if (obj == 0) return NULL;
    memset(DP(void, obj), 0, 0x204);
    if (read_projectile(DP(void, obj), script, 0, d, k) == 0) {
        pool = EP_U32(EP_TBL(0xD8, k));
        EP_U32(obj - 4) = EP_U32(pool);
        EP_U32(pool) = obj - 4;
        return NULL;
    }
    return DP(void, obj);
}

/* RKO (02/10/26 14:23) — T5.47: fn_80109ACC, máquina de estados [p+0xB8] del proyectil p pegado a un hueco del
 * dueño ([p+0xC8]): 0 = colocarlo (matriz del modelo [p+0xD8] girada por [p+0xEC] y por el ángulo [p+0xE8] relativo
 * al dueño, posición = hueco + offset (+0x130..+0x138) girado), 0xA = seguir al hueco, 0xEF = espera [p+0xC0] y pasa
 * a [p+0xBC], 0xF0/0xF1 = fin (-1, devuelve 1). C del port escrito desde el asm. */
void* fn_80114B0C(void* a, void* model, s32 x, s32 y); /* sin TU, sin C del port: matriz del hueco del dueño */
void PSMTXIdentity(f32* m);
void PSMTXConcat(const f32* a, const f32* b, f32* ab);
void PSMTXCopy(const f32* src, f32* dst);
void PSMTXRotTrig(f32* m, char axis, f32 sinA, f32 cosA); /* sin shim en port/src/os */

#define EP_SIN(t, a) EP_F32((t) + (((u32)((s32)((a) + 2) >> 2) << 2) & 0xFFFC))
#define EP_COS(t, a) EP_F32((t) + ((((u32)((s32)((a) + 2) >> 2) + 0x1000) << 2) & 0xFFFC))

s32 fn_80109ACC(void* proj) {
    u32 p = GADDR(proj);
    u32 o = EP_U32(p + 0xC8);
    u32 mdl = EP_U32(p + 0xD8);

    switch (EP_S32(p + 0xB8)) {
    case 0: {
        f32 m50[12], m20[12];
        u32 j, tb, a, x;
        f32 sn, cs, ox, oy, oz;

        x = EP_U32(o + 0x114);
        j = GADDR(fn_80114B0C(DP(void, x), DP(void, EP_U32(x + 0x3C)), EP_S16(p + 0xE0), EP_S16(p + 0xE2)));
        PSMTXIdentity(m50);
        a = 0x4000 - EP_U32(p + 0xEC);
        tb = lbl_8027703C.v;
        {
            u32 rel = EP_U32(p + 0xE8) - EP_U32(o + 0x1B0);

            PSMTXRotTrig(m20, 0x58, EP_SIN(tb, a), EP_COS(tb, a));
            PSMTXConcat(m20, m50, m50);
            tb = lbl_8027703C.v;
            PSMTXRotTrig(m20, 0x59, EP_SIN(tb, rel), EP_COS(tb, rel));
            PSMTXConcat(m20, m50, m50);
        }
        a = EP_U32(p + 0xE8) - EP_U32(o + 0x1B0);
        tb = lbl_8027703C.v;
        sn = EP_SIN(tb, a);
        cs = EP_COS(tb, a);
        ox = PPC_FMADDS(EP_F32(p + 0x130), cs, PPC_FMULS(EP_F32(p + 0x138), sn));
        oz = PPC_FMADDS(EP_F32(p + 0x130), -sn, PPC_FMULS(EP_F32(p + 0x138), cs));
        oy = EP_F32(j + 0x1C) + EP_F32(p + 0x134);
        ox = EP_F32(j + 0xC) + ox;
        oz = EP_F32(j + 0x2C) + oz;
        EP_F32(p + 0x100) = ox;
        EP_F32(p + 0x104) = oy;
        EP_F32(p + 0x108) = oz;
        PSMTXCopy(m50, DP(f32, EP_U32(mdl + 0x3C) + 0x74));
        EP_U32(EP_U32(mdl + 0x3C)) |= 0x20;
        EP_U32(p + 0xF0) = a;
        EP_U32(p + 0xF4) = EP_U32(p + 0xEC);
        EP_U32(p + 0x30) = 0u - EP_U32(p + 0xF0);
        EP_U32(p + 0x34) = 0;
        EP_U32(p + 0x38) = 0;
        break;
    }
    case 0xA: {
        u32 x = EP_U32(o + 0x114), j, tb;
        u32 a = EP_U32(p + 0xF0);
        f32 sn, cs, ox, oy, oz;

        j = GADDR(fn_80114B0C(DP(void, x), DP(void, EP_U32(x + 0x3C)), EP_S16(p + 0xE0), EP_S16(p + 0xE2)));
        tb = lbl_8027703C.v;
        sn = EP_SIN(tb, a);
        cs = EP_COS(tb, a);
        ox = PPC_FMADDS(EP_F32(p + 0x130), cs, PPC_FMULS(EP_F32(p + 0x138), sn));
        oz = PPC_FMADDS(EP_F32(p + 0x130), -sn, PPC_FMULS(EP_F32(p + 0x138), cs));
        oy = EP_F32(j + 0x1C) + EP_F32(p + 0x134);
        ox = EP_F32(j + 0xC) + ox;
        oz = EP_F32(j + 0x2C) + oz;
        EP_F32(p + 0x100) = ox;
        EP_F32(p + 0x104) = oy;
        EP_F32(p + 0x108) = oz;
        break;
    }
    case 0xEF: {
        s32 n = EP_S32(p + 0xC0) - 1;

        EP_S32(p + 0xC0) = n;
        if (n <= 0) EP_U32(p + 0xB8) = EP_U32(p + 0xBC);
        break;
    }
    case 0xF0:
        EP_S32(p + 0xB8) = 0xF1;
        /* fallthrough */
    case 0xF1:
        EP_S32(p + 0xB8) = -1;
        return 1;
    default:
        break;
    }
    return 0;
}

/* RKO (02/10/26 14:24) — T5.47: fn_80107BD4 (submodelo i del modelo; i < 0 = el primero visible) y spawn_projectile
 * (0x47: crea el proyectil del dueño c, lo engancha a su modelo (i, b) y lo mete al principio de la lista de su
 * equipo). C del port escrito desde el asm. */
#include "game/gobj.h"
extern gs32 lbl_802773B4;          /* índice del último submodelo encontrado por fn_80107BD4 (-1 = oculto) */
extern gs32 lbl_80277418;          /* contador de huecos de 0x47 tipo 0x24 */
extern gs32 lbl_8027741C;          /* último hueco (0-2, -1 = ninguno) */
extern u8 lbl_80243A50[];          /* por equipo, 0x48 B: palabras de huecos ocupados */
void fn_801D8520(HSD_GObj* gobj, void* cb, u8 gx_link, u8 priority);
void fn_80064C0C(void* gobj, int pass);

/* m: modelo con la lista de submodelos en [m+0x1C] (nodo: +0 objeto, 1 = centinela; +8 siguiente). i = 0: el propio
 * modelo si no está oculto (0x20000); i > 0: el i-ésimo (NULL y -1 si está oculto); i < 0: el primero no oculto. */
void* fn_80107BD4(void* model, s32 i) {
    u32 m = GADDR(model);
    u32 n, o;
    s32 k = 1;

    if (i == 0 && (EP_U32(m) & 0x20000) == 0) {
        lbl_802773B4.v = i;
        return model;
    }
    for (n = EP_U32(m + 0x1C); (o = EP_U32(n)) != 1; n = EP_U32(n + 8), k++) {
        if (i < 0) {
            if ((EP_U32(o) & 0x20000) == 0) {
                lbl_802773B4.v = k;
                return DP(void, o);
            }
        } else if (k == i) {
            if (EP_U32(o) & 0x20000) {
                lbl_802773B4.v = -1;
                return NULL;
            }
            lbl_802773B4.v = i;
            return DP(void, o);
        }
    }
    return NULL;
}

/* e: 0/4 = del equipo del dueño (tabla [c+4]); 1 = lista 4, tabla 0xC; 2 = tabla 0xC; 3 = tabla del objetivo
 * [[c+0x954]+4]. b = modelo de la tabla (-1: ninguno). a = tipo (nº de huecos en lbl_80202CC8[a]). */
void* spawn_projectile(void* c, void* script, s32 a, s32 b, s32 d, s32 e, s32 f) {
    u32 cc = GADDR(c);
    u32 obj, sub = 0, model = 0, list, node;
    s32 vis, tbl, team;
    u32 own;

    if (cc == 0) return NULL;
    switch (e) {
    case 0:
    case 4:
        vis = 0;
        own = EP_U32(cc + 4);
        tbl = (s32)own;
        team = fn_801093B8(c);
        break;
    case 1:
        own = EP_U32(cc + 4);
        tbl = 0xC;
        vis = 1;
        team = 4;
        break;
    case 2:
        own = EP_U32(cc + 4);
        tbl = 0xC;
        vis = 1;
        team = fn_801093B8(c);
        break;
    case 3: {
        u32 t = EP_U32(cc + 0x954);

        if (t == 0) return NULL;
        own = EP_U32(cc + 4);
        vis = 0;
        tbl = (s32)EP_U32(t + 4);
        team = fn_801093B8(c);
        break;
    }
    default:
        return NULL;
    }
    if (b != -1) {
        model = EP_U32(EP_U32(EP_TBL(0x70, tbl)) + ((u32)b << 2));
        sub = GADDR(fn_80107BD4(DP(void, model), -1));
        if (sub == 0) return NULL;
    }
    obj = GADDR(create_projectile(script, d, tbl));
    if (obj == 0) return NULL;
    EP_U32(obj + 0xB8) = 0;
    EP_S32(obj + 0xB4) = e;
    EP_S32(obj + 0x9C) = vis;
    EP_S16(obj + 0xC4) = (s16)a;
    EP_U32(obj + 0xC8) = cc;
    DP(gu8, obj + 0xCC)->v = (u8)own;
    lbl_802773BC.v = lbl_802773BC.v + 1;
    EP_U32(obj + 0xD0) = lbl_802773BC.v;
    DP(gu8, obj + 0xD4)->v = (u8)tbl;
    if (sub != 0) {
        u32 nodes;
        s32 h;

        EP_U32(sub) &= 0x10881;
        EP_U32(sub) |= 0x20000;
        EP_U32(sub) &= ~1u;
        fn_801D8520(DP(HSD_GObj, EP_U32(sub + 0x30)), GFNP(fn_80064C0C), (u8)f, 0x80);
        nodes = EP_U32(EP_U32(EP_TBL(0x3C, tbl)) + ((u32)b << 2));
        EP_U32(obj + 0x58) = EP_U32(nodes + ((u32)lbl_802773B4.v << 2) - 4);
        for (h = 0; h < EP_S16(GADDR(lbl_80202CC8) + ((u32)a << 1)); h++) {
            u32 s = EP_U32(EP_U32(obj + 0x58) + 0x3C) + ((u32)h << 6);

            EP_U32(s) &= ~2u;
            EP_U32(s) &= ~0x20000u;
        }
    }
    EP_U32(obj + 0xD8) = sub;
    /* con b == -1 el asm usa r26 sin inicializar (lo que dejó el llamador): aquí NULL, sin llamar */
    EP_U32(obj + 0xDC) = (b != -1) ? GADDR(fn_80107BD4(DP(void, model), 0)) : 0;
    EP_U32(obj + 0x60) = cc;
    EP_U32(obj + 0x64) = 0;
    EP_S32(obj + 0x18) = -1;
    EP_U32(obj + 0x28) = 0;
    {
        u32 p = EP_U32(GADDR(lbl_802261D8) + 0x221C);
        u32 n = EP_U32(p + 0x34) + 1;

        EP_U32(p + 0x34) = n;
        EP_U32(obj + 0x2C) = n;
    }
    EP_U32(obj + 0x6C) = obj;
    EP_U32(obj + 4) = 0;
    EP_U32(obj) = 0;
    if (e == 4) {
        if (a == 0x25) {
            DP(gu8, obj + 0x1F4)->v = (u8)lbl_8027741C.v;
        } else if (a == 0x24) {
            u32 slots = GADDR(lbl_80243A50);
            int found = 0;

            if (EP_S32(slots + (u32)DP(gu8, obj + 0xCC)->v * 0x48) == 0) {
                DP(gs8, obj + 0x1F4)->v = 0;
                found = 1;
            }
            if (EP_S32(slots + (u32)DP(gu8, obj + 0xCC)->v * 0x48 + 4) == 0) {
                DP(gs8, obj + 0x1F4)->v = 1;
                found = 1;
            }
            if (EP_S32(slots + (u32)DP(gu8, obj + 0xCC)->v * 0x48 + 8) == 0) {
                DP(gs8, obj + 0x1F4)->v = 2;
                found = 1;
            }
            if (found) {
                lbl_8027741C.v = DP(gs8, obj + 0x1F4)->v;
                lbl_80277418.v = lbl_80277418.v + 1;
                EP_U32(slots + (u32)DP(gu8, obj + 0xCC)->v * 0x48 + ((u32)(s32)DP(gs8, obj + 0x1F4)->v << 2)) = 0xFF;
            } else {
                DP(gs8, obj + 0x1F4)->v = -1;
                lbl_8027741C.v = DP(gs8, obj + 0x1F4)->v;
            }
        }
    }
    EP_U32(obj + 0x200) = 0;
    EP_U32(obj + 0x1FC) = 0;
    list = GADDR(lbl_80243578) + (u32)team * 0xC;
    node = obj + 0xA8;
    EP_U32(EP_U32(list + 8) + 4) = node;
    EP_U32(obj + 0xA8) = obj;
    EP_U32(obj + 0xAC) = list;
    EP_U32(obj + 0xB0) = EP_U32(list + 8);
    EP_U32(list + 8) = node;
    return DP(void, obj);
}

/* RKO (02/10/26 14:31) — T5.47: fn_80109DA8, máquina de estados [p+0xB8] de un proyectil con efecto (bloque w =
 * p+0xC4): 0 = colocarlo como fn_80109ACC, velocidad por el ángulo y efecto (fn_80103088, lbl_8022342C); 0xA =
 * escalar huecos 1/2 (fn_800E413C) y avanzar (fn_8010C448); 0xB/0xC = efecto (fn_8010335C) y, con [w+0xC4], chispas
 * al azar alrededor (fn_80102A28); 0xEF = espera; 0xF0 → 0xF1; 0xF1 = fin (-1, devuelve 1). Escrito desde el asm. */
extern const gf32 lbl_8027A2F0;
extern const gf32 lbl_8027A2F4;
extern const gf32 lbl_8027A2F8;
extern const gf64 lbl_8027A300;
extern const gf32 lbl_8027A308;
extern const gf64 lbl_8027A310;
extern const gf64 lbl_8027A318;
extern const gf32 lbl_8027A320;
extern const gf64 lbl_8027A328;    /* 2^52 + 2^31 (s32 → double) */
extern u8 lbl_8022342C[];          /* mensaje del efecto: +0x60, +0x64, +0x860; respuesta en +0x864/+0x868 */
void* fn_80103088(void* c, void* data);
void fn_8010335C(void* c, s32 a, u32 b, void* v, s32 k); /* sin TU, sin C del port */
f32 fn_800E413C(f32 a, f32 b, f32 c);                    /* code_800d9434.c, sin C del port */
void fn_8010C448(void* w);                                /* sin TU, sin C del port */
void fn_80102A28(void* c, u32 x, void* v, s32 n, f32 f);  /* sin TU, sin C del port */
int HSD_Rand(void);

/* ±A310·(s32)HSD_Rand()/A318 en doble y frsp; el signo lo decide el bit 15 de otro HSD_Rand() (0 = negativo) */
static f32 ep_rand_off(void) {
    s32 neg = ((((u32)HSD_Rand() << 1) & 0x1FFFE) >> 16) == 0;
    u64 bits = ((u64)0x43300000 << 32) | ((u32)HSD_Rand() ^ 0x80000000u);
    f64 d;
    f32 r;

    memcpy(&d, &bits, 8);
    d = d - lbl_8027A328.v;
    r = PPC_FRSP(lbl_8027A310.v * d / lbl_8027A318.v);
    return neg ? -r : r;
}

/* chispas al azar (0xB/0xC) */
static void ep_sparks(u32 w, u32 o, u32 x) {
    gf32 v[3];

    v[0].v = EP_F32(w + 0x3C) + ep_rand_off();
    v[1].v = EP_F32(w + 0x40) + ep_rand_off();
    v[2].v = EP_F32(w + 0x44) + ep_rand_off();
    fn_80102A28(DP(void, o), x, (void*)v, 4, lbl_8027A320.v);
    EP_U32(w + 0xC4) = 0;
}

s32 fn_80109DA8(void* proj) {
    u32 p = GADDR(proj);
    u32 w = p + 0xC4;
    u32 o = EP_U32(p + 0xC8);
    u32 x = EP_U32(o + 0x40);

    switch (EP_S32(p + 0xB8)) {
    case 0: {
        f32 m70[12], m40[12];
        u32 j, tb, a, rel, mdl = EP_U32(w + 0x14), q;
        f32 sn, cs, ox, oy, oz, z;

        q = EP_U32(o + 0x114);
        j = GADDR(fn_80114B0C(DP(void, q), DP(void, EP_U32(q + 0x3C)), EP_S16(w + 0x1C), EP_S16(w + 0x1E)));
        PSMTXIdentity(m70);
        a = 0x4000 - EP_U32(w + 0x28);
        rel = EP_U32(w + 0x24) - EP_U32(o + 0x1B0);
        tb = lbl_8027703C.v;
        PSMTXRotTrig(m40, 0x58, EP_SIN(tb, a), EP_COS(tb, a));
        PSMTXConcat(m40, m70, m70);
        tb = lbl_8027703C.v;
        PSMTXRotTrig(m40, 0x59, EP_SIN(tb, rel), EP_COS(tb, rel));
        PSMTXConcat(m40, m70, m70);
        a = EP_U32(w + 0x24) - EP_U32(o + 0x1B0);
        tb = lbl_8027703C.v;
        sn = EP_SIN(tb, a);
        cs = EP_COS(tb, a);
        ox = PPC_FMADDS(EP_F32(w + 0x6C), cs, PPC_FMULS(EP_F32(w + 0x74), sn));
        oz = PPC_FMADDS(EP_F32(w + 0x6C), -sn, PPC_FMULS(EP_F32(w + 0x74), cs));
        oy = EP_F32(j + 0x1C) + EP_F32(w + 0x70);
        ox = EP_F32(j + 0xC) + ox;
        oz = EP_F32(j + 0x2C) + oz;
        EP_F32(w + 0x3C) = ox;
        EP_F32(w + 0x40) = oy;
        EP_F32(w + 0x44) = oz;
        PSMTXCopy(m70, DP(f32, EP_U32(mdl + 0x3C) + 0x74));
        z = lbl_8027A2F0.v;
        EP_U32(EP_U32(mdl + 0x3C)) |= 0x20;
        /* velocidad: [w+0x38] por el ángulo a (sin/cos de antes) y la elevación [w+0x28] */
        {
            u32 e = EP_U32(w + 0x28);

            tb = lbl_8027703C.v;
            EP_F32(w + 0x54) = PPC_FMULS(PPC_FMULS(EP_F32(w + 0x38), EP_SIN(tb, a)), EP_SIN(tb, e));
            tb = lbl_8027703C.v;
            EP_F32(w + 0x58) = PPC_FMULS(EP_F32(w + 0x38), -EP_COS(tb, e));
            tb = lbl_8027703C.v;
            EP_F32(w + 0x5C) = PPC_FMULS(PPC_FMULS(EP_F32(w + 0x38), EP_COS(tb, a)), EP_SIN(tb, e));
        }
        EP_U32(w + 0x2C) = EP_U32(w + 0x24) - EP_U32(o + 0x1B0);
        EP_U32(w + 0x30) = EP_U32(w + 0x28);
        EP_U32(p + 0x30) = 0u - EP_U32(w + 0x2C);
        EP_U32(p + 0x34) = 0;
        EP_U32(p + 0x38) = 0;
        {
            u32 s = EP_U32(EP_U32(p + 0x58) + 0x3C);

            EP_F32(s + 0x20) = z;
            EP_F32(s + 0x24) = z;
            EP_F32(s + 0x28) = z;
            EP_F32(s + 0x30) = EP_F32(s + 0x20);
            EP_F32(s + 0x34) = EP_F32(s + 0x24);
            EP_F32(s + 0x38) = EP_F32(s + 0x28);
            PSMTXMultVec(DP(f32, j), DP(void, s + 0x30), DP(void, s + 0x30));
        }
        {
            u32 msg = GADDR(lbl_8022342C);

            EP_U32(msg + 0x60) = 0;
            EP_U32(msg + 0x64) = EP_U32(w + 0xC);
            EP_U32(msg + 0x860) = w + 0x3C;
            fn_80103088(DP(void, o), DP(void, EP_U32(w + 0xD4)));
            EP_U32(w + 0xD4) = EP_U32(msg + 0x864);
            EP_U32(w + 0xD8) = EP_U32(msg + 0x868);
        }
        EP_F32(w + 0xC8) = fn_80108C7C(1);
        EP_F32(w + 0xCC) = fn_80108C7C(2);
        EP_F32(w + 0xD0) = lbl_8027A2F4.v;
        EP_F32(w + 0xE0) = EP_F32(w + 0x3C);
        EP_F32(w + 0xE4) = EP_F32(w + 0x40);
        EP_F32(w + 0xE8) = EP_F32(w + 0x44);
        EP_F32(w + 0x34) = EP_F32(EP_U32(w + 0xD4));
        fn_80108D1C(1, PPC_FMULS(EP_F32(w + 0xC8), EP_F32(w + 0x34)));
        fn_80108D1C(2, PPC_FMULS(EP_F32(w + 0xCC), EP_F32(w + 0x34)));
        {
            f32 h = PPC_FMULS(EP_F32(w + 0xD0), EP_F32(w + 0x34));
            u32 v = EP_U32(w + 0xD8);

            EP_F32(v) = z;
            EP_F32(v + 4) = h;
            EP_F32(v + 8) = z;
            EP_F32(w + 0x70) = PPC_FMULS(-EP_F32(w + 0xD0), EP_F32(w + 0x34));
            EP_F32(w + 0x40) = EP_F32(w + 0x40) + EP_F32(w + 0x70);
        }
        break;
    }
    case 0xA: {
        f32 r, h;
        u32 v;

        EP_F32(w + 0x34) = EP_F32(EP_U32(w + 0xD4));
        r = fn_800E413C(PPC_FMULS(EP_F32(w + 0xC8), EP_F32(w + 0x34)), lbl_8027A2F8.v,
                        PPC_FRSP(lbl_8027A300.v * (f64)EP_F32(w + 0xC8)));
        fn_80108D1C(1, r);
        r = fn_800E413C(PPC_FMULS(EP_F32(w + 0xCC), EP_F32(w + 0x34)), lbl_8027A2F8.v,
                        PPC_FRSP(lbl_8027A300.v * (f64)EP_F32(w + 0xCC)));
        fn_80108D1C(2, r);
        EP_F32(w + 0x3C) = EP_F32(w + 0xE0);
        EP_F32(w + 0x40) = EP_F32(w + 0xE4);
        EP_F32(w + 0x44) = EP_F32(w + 0xE8);
        EP_F32(w + 0x54) = PPC_FMULS(EP_F32(w + 0x54), lbl_8027A308.v);
        EP_F32(w + 0x58) = PPC_FMULS(EP_F32(w + 0x58), lbl_8027A308.v);
        EP_F32(w + 0x5C) = PPC_FMULS(EP_F32(w + 0x5C), lbl_8027A308.v);
        fn_8010C448(DP(void, w));
        EP_F32(w + 0xE0) = EP_F32(w + 0x3C);
        EP_F32(w + 0xE4) = EP_F32(w + 0x40);
        EP_F32(w + 0xE8) = EP_F32(w + 0x44);
        h = PPC_FMULS(EP_F32(w + 0xD0), EP_F32(w + 0x34));
        v = EP_U32(w + 0xD8);
        EP_F32(v) = lbl_8027A2F0.v;
        EP_F32(v + 4) = h;
        EP_F32(v + 8) = lbl_8027A2F0.v;
        EP_F32(w + 0x40) = EP_F32(w + 0x40) - h;
        break;
    }
    case 0xB:
    case 0xC:
        fn_8010335C(DP(void, o), 1, EP_U32(w + 0xC), DP(void, w + 0x3C), EP_S32(p + 0xB8) == 0xB ? 0 : 8);
        if (EP_S32(w + 0xC4) != 0) ep_sparks(w, o, x);
        break;
    case 0xEF: {
        s32 n = EP_S32(p + 0xC0) - 1;

        EP_S32(p + 0xC0) = n;
        if (n <= 0) EP_U32(p + 0xB8) = EP_U32(p + 0xBC);
        break;
    }
    case 0xF0:
        EP_S32(p + 0xB8) = 0xF1;
        break;
    case 0xF1:
        EP_S32(p + 0xB8) = -1;
        return 1;
    default:
        break;
    }
    return 0;
}

/* RKO (02/10/26 14:34) — T5.47: los tres que quedaban sin C del port del trozo de T5.39 (los llama seq6.c):
 * fn_80107A04 (filtro k sobre los proyectiles del equipo de c), fn_80107A94 ([cur+0xB8]) y fn_80107AA0 (cambia el
 * estado del efecto [o+0x88] de los proyectiles de tipo x, -1 = todos; c = NULL: de todos los equipos). */
static void ep_set_effect(u32 o, s32 y) {
    u32 q = EP_U32(o + 0x88);

    if (EP_U32(o + 0xA0) == 0) return;
    EP_S32(q + 0xAC) = y;
    EP_S32(q + 0xB4) = y;
    EP_U32(q + 0xB8) = EP_U32(o + 0xA0);
}

void fn_80107A04(void* c, s32 k) {
    u32 n = ((gu32*)((u8*)get_projectiles(fn_801093B8(c)) + 8))->v;
    u32 o;

    while ((o = EP_U32(n)) != 1) {
        if ((s32)DP(gu8, o + 0xCC)->v == ((gs32*)((u8*)c + 4))->v) {
            if (GFNCALL(s32 (*)(void*), EP_U32(GADDR(lbl_80213478) + ((u32)k << 2)))(DP(void, o)) != 0)
                GFNCALL(void (*)(void*), lbl_80213478[5].v)(DP(void, o));
        }
        n = EP_U32(n + 8);
    }
}

void fn_80107A94(u32 v) { EP_U32(EP_CUR + 0xB8) = v; }

void fn_80107AA0(void* c, s32 x, s32 y) {
    u32 n, o;

    if (c == NULL) {
        s32 i;

        for (i = 0; i < 5; i++) {
            n = ((gu32*)((u8*)get_projectiles(i) + 8))->v;
            while ((o = EP_U32(n)) != 1) {
                if (x == -1 || EP_S16(o + 0xC4) == x) ep_set_effect(o, y);
                n = EP_U32(n + 8);
            }
        }
        return;
    }
    n = ((gu32*)((u8*)get_projectiles(fn_801093B8(c)) + 8))->v;
    while ((o = EP_U32(n)) != 1) {
        s32 team = ((gs32*)((u8*)c + 4))->v;

        if ((x == -1 && (s32)DP(gu8, o + 0xCC)->v == team) ||
            (EP_S16(o + 0xC4) == x && (s32)DP(gu8, o + 0xCC)->v == team))
            ep_set_effect(o, y);
        n = EP_U32(n + 8);
    }
}
#endif
