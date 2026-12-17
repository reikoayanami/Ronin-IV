/* RKO (27/09/26 12:35) — T5.26: trozo de seq.c (0x800B02E8-0x800B1590, G4NJDA): tres auxiliares (vector de 3 floats, push a la pila
 * del hilo, dirección dentro del script) y los grupos 0x28 y 0x27 de la VM (trayectorias/cámaras de objetos: estructuras
 * de 0xA4 B, funciones en 0x80072000-0x80076000 y 0x80087000). En el DOL, los grupos con su asm original (tablas de salto
 * en el .data de la TU); en el port, C por frontera del grupo 0x27. C++ en el DOL. */
#include "game/seq.h"

EXTERN_C_BEGIN
#if defined(__MWERKS__)
void HSD_Rand();
void fn_800710E8();
void fn_8007112C();
void fn_800711BC();
void fn_80072258();
void fn_800722A4();
void fn_800722F0();
void fn_80072388();
void fn_80072408();
void fn_80072BD8();
void fn_80072C44();
void fn_80072D00();
void fn_80072DBC();
void fn_80072DF8();
void fn_80072E34();
void fn_80072E94();
void fn_80072F08();
void fn_80072F68();
void fn_80072FC8();
void fn_800730BC();
void fn_80076664();
void fn_800766F4();
void fn_800768F8();
void fn_80076AD8();
void fn_80076AF0();
void fn_80076B08();
void fn_80076B24();
void fn_80076B58();
void fn_80076B68();
void fn_80076B78();
void fn_80076B90();
void fn_80076C4C();
void fn_80076DF0();
void fn_80076E40();
void fn_80076E78();
void fn_80076EEC();
void fn_80087820();
void fn_8008784C();
void fn_80087868();
void fn_8008788C();
void fn_800878A8();
void fn_800878C4();
void fn_800878D8();
void fn_800878EC();
void fn_80087990();
void fn_80087A28();
void fn_80087A3C();
void fn_80087B40();
void fn_80087D1C();
extern u8 jumptable_8020E9E8[];
extern u8 jumptable_8020EA0C[];
extern u8 lbl_802771D8[4];
extern u8 lbl_802771DC[8]; /* mide 0xC, pero con más de 8 B MWCC no la trata como dato pequeño (r13) */
extern const gf32 lbl_80279758;
extern const gf64 lbl_80279760;
extern const gf64 lbl_80279768;
extern const gf64 lbl_80279770;
extern const gf32 lbl_80279778;
extern const gf64 lbl_80279780;
extern const gf32 lbl_80279788;
extern const gf32 lbl_8027978C;
extern const gf32 lbl_80279790;
extern const gf32 lbl_80279794;
extern const gf64 lbl_80279798;
void set_pow_dmg_grd();
void stats_update_longest_combo();
#endif

/* vector de 3 floats */
void fn_800B02E8(f32* v, f32 x, f32 y, f32 z) {
    v[0] = x;
    v[1] = y;
    v[2] = z;
}

/* empujar un valor a la pila del hilo */
void fn_800B02F8(SREG_T* r, s32 x) {
    r->r[ST_SP] -= 4;
    SEQ_W(DP(seqw, r->r[ST_SP])) = x;
}

/* dirección dentro del script en curso */
u32 fn_800B0310(_SEQ_T* seq, s32 off) {
    return DP(SREG_T, seq->reg)->r[SG_SEQ + 8] + off;
}

#if defined(__MWERKS__)
asm seqw* seq_opcode_group_28(_SEQ_T* seq, SREG_T* r, seqw* pc) {
    nofralloc
    stwu r1, -0x50(r1)
    mflr r0
    stw r0, 0x54(r1)
    stfd f31, 0x40(r1)
    psq_st f31, 0x48(r1), 0, 0
    stw r31, 0x3c(r1)
    stw r30, 0x38(r1)
    stw r29, 0x34(r1)
    lwz r7, 0x0(r5)
    mr r31, r5
    lwz r5, 0x14(r3)
    mr r30, r4
    extrwi r0, r7, 8, 8
    lwz r5, 0x38(r5)
    cmpwi r0, 0xa6
    lwz r6, 0x40(r5)
    beq lbl_800B0608
    bge lbl_800B03D8
    cmpwi r0, 0x80
    beq lbl_800B04EC
    bge lbl_800B03A4
    cmpwi r0, 0x20
    beq lbl_800B0458
    bge lbl_800B0398
    cmpwi r0, 0x1
    beq lbl_800B0450
    bge lbl_800B0950
    cmpwi r0, 0x0
    bge lbl_800B0448
    b lbl_800B0950
lbl_800B0398:
    cmpwi r0, 0x40
    beq lbl_800B04B4
    b lbl_800B0950
lbl_800B03A4:
    cmpwi r0, 0xa2
    beq lbl_800B05BC
    bge lbl_800B03C8
    cmpwi r0, 0xa0
    beq lbl_800B058C
    bge lbl_800B05A4
    cmpwi r0, 0x82
    bge lbl_800B0950
    b lbl_800B0530
lbl_800B03C8:
    cmpwi r0, 0xa4
    beq lbl_800B05E8
    bge lbl_800B05F8
    b lbl_800B05D8
lbl_800B03D8:
    cmpwi r0, 0xc1
    beq lbl_800B0724
    bge lbl_800B0414
    cmpwi r0, 0xaa
    beq lbl_800B064C
    bge lbl_800B0400
    cmpwi r0, 0xa8
    beq lbl_800B0624
    bge lbl_800B0634
    b lbl_800B0618
lbl_800B0400:
    cmpwi r0, 0xc0
    bge lbl_800B0678
    cmpwi r0, 0xac
    bge lbl_800B0950
    b lbl_800B0664
lbl_800B0414:
    cmpwi r0, 0xf0
    beq lbl_800B092C
    bge lbl_800B0438
    cmpwi r0, 0xe1
    beq lbl_800B0858
    bge lbl_800B0950
    cmpwi r0, 0xe0
    bge lbl_800B07B8
    b lbl_800B0950
lbl_800B0438:
    cmpwi r0, 0xf2
    beq lbl_800B0940
    bge lbl_800B0950
    b lbl_800B0934
lbl_800B0448:
    addi r31, r31, 0xc
    b lbl_800B0954
lbl_800B0450:
    addi r31, r31, 0x8
    b lbl_800B0954
lbl_800B0458:
    cmplwi r5, 0x0
    beq lbl_800B04AC
    cmplwi r6, 0x0
    beq lbl_800B04AC
    lwz r4, 0x110(r5)
    lwz r3, 0x110(r6)
    lwz r5, 0x104(r4)
    lwz r4, 0x3c(r3)
    cmplwi r5, 0x0
    beq lbl_800B04AC
    cmplwi r4, 0x0
    beq lbl_800B04AC
    lwz r0, 0x4(r31)
    clrlwi r3, r0, 16
    srwi r0, r0, 16
    mulli r3, r3, 0xb4
    mulli r0, r0, 0xa4
    add r3, r4, r3
    lwz r4, 0xa8(r3)
    add r3, r5, r0
    stw r4, 0x10(r3)
lbl_800B04AC:
    addi r31, r31, 0x8
    b lbl_800B0954
lbl_800B04B4:
    lwz r0, 0x0(r5)
    rlwinm. r0, r0, 0, 7, 7
    bne lbl_800B04E4
    lha r3, 0x166(r6)
    clrlwi r0, r7, 16
    mr r4, r6
    add r0, r3, r0
    sth r0, 0x166(r6)
    lha r3, 0x164(r6)
    lha r0, 0x166(r6)
    add r3, r3, r0
    bl stats_update_longest_combo
lbl_800B04E4:
    addi r31, r31, 0x4
    b lbl_800B0954
lbl_800B04EC:
    mr r7, r31
    addi r5, r1, 0x8
    addi r6, r1, 0xc
    bl SEQ_RegCMD2
    lwz r4, 0xc(r1)
    mr r31, r3
    lwz r3, 0x0(r4)
    bl fn_80087D1C
    lwz r3, 0x8(r1)
    stfs f1, 0x0(r3)
    lwz r3, 0x8(r1)
    lfs f0, 0x0(r3)
    fctiwz f0, f0
    stfd f0, 0x10(r1)
    lwz r0, 0x14(r1)
    stw r0, 0x54(r30)
    b lbl_800B0954
lbl_800B0530:
    clrlwi. r0, r7, 24
    beq lbl_800B0560
    lwz r3, 0x114(r6)
    lwz r0, 0x0(r3)
    rlwinm. r0, r0, 0, 29, 29
    beq lbl_800B0554
    li r0, 0x1
    stw r0, 0x54(r30)
    b lbl_800B0584
lbl_800B0554:
    li r0, 0x0
    stw r0, 0x54(r30)
    b lbl_800B0584
lbl_800B0560:
    lwz r3, 0x114(r5)
    lwz r0, 0x0(r3)
    rlwinm. r0, r0, 0, 29, 29
    beq lbl_800B057C
    li r0, 0x1
    stw r0, 0x54(r30)
    b lbl_800B0584
lbl_800B057C:
    li r0, 0x0
    stw r0, 0x54(r30)
lbl_800B0584:
    addi r31, r31, 0x4
    b lbl_800B0954
lbl_800B058C:
    lwz r0, 0x4(r31)
    srwi r3, r0, 16
    clrlwi r4, r0, 16
    bl fn_80087A3C
    addi r31, r31, 0x8
    b lbl_800B0954
lbl_800B05A4:
    lfs f1, 0x4(r31)
    clrlwi r3, r7, 24
    lfs f2, 0x8(r31)
    bl fn_80087990
    addi r31, r31, 0xc
    b lbl_800B0954
lbl_800B05BC:
    lfs f1, 0x4(r31)
    clrlwi r3, r7, 24
    lfs f2, 0x8(r31)
    lfs f3, 0xc(r31)
    bl fn_800878EC
    addi r31, r31, 0x10
    b lbl_800B0954
lbl_800B05D8:
    clrlwi r3, r7, 24
    bl fn_800878D8
    addi r31, r31, 0x4
    b lbl_800B0954
lbl_800B05E8:
    clrlwi r3, r7, 16
    bl fn_800878C4
    addi r31, r31, 0x4
    b lbl_800B0954
lbl_800B05F8:
    clrlwi r3, r7, 16
    bl fn_800878A8
    addi r31, r31, 0x4
    b lbl_800B0954
lbl_800B0608:
    clrlwi r3, r7, 16
    bl fn_8008788C
    addi r31, r31, 0x4
    b lbl_800B0954
lbl_800B0618:
    bl fn_80087820
    addi r31, r31, 0x4
    b lbl_800B0954
lbl_800B0624:
    clrlwi r3, r7, 16
    bl fn_80087A28
    addi r31, r31, 0x4
    b lbl_800B0954
lbl_800B0634:
    bl fn_8008784C
    clrlwi r0, r3, 24
    addi r31, r31, 0x4
    stw r0, 0x4c(r30)
    stw r0, 0x54(r30)
    b lbl_800B0954
lbl_800B064C:
    extsh r0, r7
    nor r0, r0, r0
    clrlwi r3, r0, 16
    bl fn_8008788C
    addi r31, r31, 0x4
    b lbl_800B0954
lbl_800B0664:
    clrlwi r3, r7, 16
    bl fn_80087868
    stw r3, 0x54(r30)
    addi r31, r31, 0x4
    b lbl_800B0954
lbl_800B0678:
    clrlwi. r0, r7, 24
    beq lbl_800B06D0
    lwz r3, 0x1bc(r6)
    lis r0, 0x4330
    stw r0, 0x10(r1)
    xoris r0, r3, 0x8000
    lfd f2, lbl_80279780(r2)
    stw r0, 0x14(r1)
    lfs f3, lbl_80279758(r2)
    lfd f1, 0x10(r1)
    lfd f0, lbl_80279760(r2)
    fsubs f1, f1, f2
    fmuls f1, f3, f1
    fabs f1, f1
    fcmpo cr0, f1, f0
    ble lbl_800B06C4
    li r0, 0x1
    stw r0, 0x54(r30)
    b lbl_800B071C
lbl_800B06C4:
    li r0, 0x0
    stw r0, 0x54(r30)
    b lbl_800B071C
lbl_800B06D0:
    lwz r3, 0x1bc(r5)
    lis r0, 0x4330
    stw r0, 0x10(r1)
    xoris r0, r3, 0x8000
    lfd f2, lbl_80279780(r2)
    stw r0, 0x14(r1)
    lfs f3, lbl_80279758(r2)
    lfd f1, 0x10(r1)
    lfd f0, lbl_80279760(r2)
    fsubs f1, f1, f2
    fmuls f1, f3, f1
    fabs f1, f1
    fcmpo cr0, f1, f0
    ble lbl_800B0714
    li r0, 0x1
    stw r0, 0x54(r30)
    b lbl_800B071C
lbl_800B0714:
    li r0, 0x0
    stw r0, 0x54(r30)
lbl_800B071C:
    addi r31, r31, 0x4
    b lbl_800B0954
lbl_800B0724:
    extrwi. r0, r7, 8, 16
    beq lbl_800B0738
    lwz r29, 0x110(r6)
    lfs f31, 0x174(r6)
    b lbl_800B0740
lbl_800B0738:
    lwz r29, 0x110(r5)
    lfs f31, 0x174(r5)
lbl_800B0740:
    mr r4, r30
    mr r6, r31
    addi r5, r1, 0x8
    bl SEQ_RegCMD1
    lwz r4, 0x3c(r29)
    mr r31, r3
    lwz r3, 0x2c4(r4)
    bl fn_80087B40
    lwz r4, 0x8(r1)
    lfs f1, 0x1c(r3)
    lfd f2, lbl_80279768(r2)
    lfs f0, 0x0(r4)
    fsubs f3, f1, f31
    lfd f1, lbl_80279770(r2)
    fmul f2, f2, f0
    fsub f0, f3, f2
    fcmpo cr0, f0, f1
    ble lbl_800B0794
    li r0, 0x1
    stw r0, 0x54(r30)
    b lbl_800B0954
lbl_800B0794:
    fsub f0, f2, f3
    fcmpo cr0, f0, f1
    ble lbl_800B07AC
    li r0, -0x1
    stw r0, 0x54(r30)
    b lbl_800B0954
lbl_800B07AC:
    li r0, 0x0
    stw r0, 0x54(r30)
    b lbl_800B0954
lbl_800B07B8:
    extrwi. r0, r7, 8, 16
    extsb r3, r7
    mr r7, r3
    beq lbl_800B07CC
    b lbl_800B07D0
lbl_800B07CC:
    mr r6, r5
lbl_800B07D0:
    lwz r3, 0x264(r6)
    lwz r0, 0x260(r6)
    cmpw r3, r0
    bge lbl_800B0850
    cmpwi r7, 0x0
    bne lbl_800B0810
    lwz r0, 0x28c(r6)
    lis r3, 0x1b4f
    subi r4, r3, 0x7e4b
    slwi r3, r0, 2
    addi r0, r3, 0x3c00
    mulli r0, r0, 0x64
    mulhw r0, r4, r0
    srawi r0, r0, 14
    srwi r3, r0, 31
    add r7, r0, r3
lbl_800B0810:
    lwz r4, 0x27c(r6)
    lis r3, 0x51ec
    subi r5, r3, 0x7ae1
    lwz r0, 0x260(r6)
    mullw r3, r4, r7
    mulhw r3, r5, r3
    srawi r3, r3, 5
    srwi r4, r3, 31
    add r3, r3, r4
    subf r0, r3, r0
    stw r0, 0x260(r6)
    lwz r3, 0x264(r6)
    lwz r0, 0x260(r6)
    cmpw r3, r0
    ble lbl_800B0850
    stw r3, 0x260(r6)
lbl_800B0850:
    addi r31, r31, 0x4
    b lbl_800B0954
lbl_800B0858:
    srwi r0, r7, 8
    extsb. r0, r0
    beq lbl_800B0888
    lwz r3, 0x288(r6)
    lis r0, 0x4330
    stw r0, 0x10(r1)
    xoris r0, r3, 0x8000
    lfd f1, lbl_80279780(r2)
    stw r0, 0x14(r1)
    lfd f0, 0x10(r1)
    fsubs f1, f0, f1
    b lbl_800B08A8
lbl_800B0888:
    lwz r3, 0x288(r5)
    lis r0, 0x4330
    stw r0, 0x18(r1)
    xoris r0, r3, 0x8000
    lfd f1, lbl_80279780(r2)
    stw r0, 0x1c(r1)
    lfd f0, 0x18(r1)
    fsubs f1, f0, f1
lbl_800B08A8:
    lfs f0, lbl_80279778(r2)
    lha r3, 0x164(r6)
    fmuls f1, f1, f0
    lha r0, 0x166(r6)
    add r0, r3, r0
    fctiwz f0, f1
    cmpwi r0, 0x2
    stfd f0, 0x20(r1)
    lwz r6, 0x24(r1)
    bge lbl_800B08E4
    lwz r0, 0x4(r5)
    la r3, lbl_802771DC(r13)
    slwi r0, r0, 2
    stwx r6, r3, r0
    b lbl_800B08FC
lbl_800B08E4:
    lwz r0, 0x4(r5)
    la r3, lbl_802771DC(r13)
    slwi r4, r0, 2
    lwzx r0, r3, r4
    add r0, r0, r6
    stwx r0, r3, r4
lbl_800B08FC:
    lwz r6, 0x4(r5)
    mr r3, r5
    la r4, lbl_802771DC(r13)
    lwz r0, 0x0(r31)
    slwi r5, r6, 2
    lwzx r5, r4, r5
    extsb r4, r0
    mr r6, r5
    mr r7, r5
    bl set_pow_dmg_grd
    addi r31, r31, 0x4
    b lbl_800B0954
lbl_800B092C:
    addi r31, r31, 0x4
    b lbl_800B0954
lbl_800B0934:
    addi r31, r31, 0x4
    stw r31, lbl_802771D8(r13)
    b lbl_800B0954
lbl_800B0940:
    li r0, 0x0
    addi r31, r31, 0x4
    stw r0, lbl_802771D8(r13)
    b lbl_800B0954
lbl_800B0950:
    addi r31, r31, 0x4
lbl_800B0954:
    mr r3, r31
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

asm seqw* seq_opcode_group_27(_SEQ_T* seq, SREG_T* r, seqw* pc) {
    nofralloc
    stwu r1, -0x40(r1)
    mflr r0
    stw r0, 0x44(r1)
    stmw r27, 0x2c(r1)
    mr r29, r5
    mr r28, r3
    mr r31, r4
    lwz r30, 0x0(r5)
    extrwi r0, r30, 8, 8
    cmplwi r0, 0x80
    bgt lbl_800B1578
    lis r5, jumptable_8020EA0C@ha
    slwi r0, r0, 2
    addi r5, r5, jumptable_8020EA0C@l
    lwzx r0, r5, r0
    mtctr r0
    bctr
    mr r6, r29
    addi r5, r1, 0x10
    bl SEQ_RegCMD1
    lwz r4, 0x10(r1)
    mr r29, r3
    lwz r3, 0x0(r4)
    bl fn_80072388
    b lbl_800B1578
    mr r6, r29
    addi r5, r1, 0x10
    bl SEQ_RegCMD1
    lwz r4, 0x10(r1)
    mr r29, r3
    lwz r3, 0x0(r4)
    bl fn_800722F0
    b lbl_800B1578
    mr r6, r29
    addi r5, r1, 0x10
    bl SEQ_RegCMD1
    lwz r4, 0x14(r28)
    mr r28, r3
    lwz r3, 0x10(r1)
    li r6, 0x1
    lwz r4, 0x5c(r4)
    lwz r0, 0x4(r28)
    lwz r3, 0x0(r3)
    lwz r5, 0x0(r28)
    add r4, r4, r0
    bl fn_800766F4
    addi r29, r28, 0x8
    b lbl_800B1578
    mr r7, r29
    addi r5, r1, 0x10
    addi r6, r1, 0xc
    bl SEQ_RegCMD2
    lwz r4, 0xc(r1)
    mr r29, r3
    lwz r5, 0x10(r1)
    lwz r4, 0x0(r4)
    lwz r3, 0x0(r5)
    bl fn_800730BC
    b lbl_800B1578
    mr r6, r29
    addi r5, r1, 0x10
    bl SEQ_RegCMD1
    lwz r4, 0x10(r1)
    mr r29, r3
    lwz r3, 0x0(r4)
    cmplwi r3, 0x0
    beq lbl_800B1578
    bl fn_80076664
    b lbl_800B1578
    mr r6, r29
    addi r5, r1, 0x10
    bl SEQ_RegCMD1
    lwz r4, 0x14(r28)
    mr r28, r3
    lwz r5, 0x10(r1)
    li r6, 0x1
    lwz r3, 0xc(r3)
    lwz r0, 0x8(r28)
    lwz r9, 0x5c(r4)
    extsh r7, r3
    lwz r4, 0x4(r28)
    extsh r8, r0
    lwz r3, 0x0(r5)
    lwz r5, 0x0(r28)
    add r4, r9, r4
    bl fn_800768F8
    addi r29, r28, 0x10
    b lbl_800B1578
    mr r6, r29
    addi r5, r1, 0x10
    bl SEQ_RegCMD1
    lwz r5, 0x10(r1)
    mr r28, r3
    lwz r4, 0x0(r3)
    lwz r3, 0x0(r5)
    lwz r5, 0x4(r28)
    bl fn_80072C44
    addi r29, r28, 0x8
    b lbl_800B1578
    mr r6, r29
    addi r5, r1, 0x10
    bl SEQ_RegCMD1
    lwz r5, 0x10(r1)
    mr r28, r3
    lwz r4, 0x0(r3)
    lwz r3, 0x0(r5)
    lwz r5, 0x4(r28)
    bl fn_80072D00
    addi r29, r28, 0x8
    b lbl_800B1578
    mr r6, r29
    extrwi r30, r30, 8, 16
    addi r5, r1, 0x10
    bl SEQ_RegCMD1
    lwz r4, 0x10(r1)
    mr r29, r3
    clrlwi. r0, r30, 31
    li r6, 0x0
    lwz r3, 0x0(r4)
    beq lbl_800B0B60
    oris r6, r6, 0x1
lbl_800B0B60:
    rlwinm. r0, r30, 0, 28, 28
    beq lbl_800B0B6C
    oris r6, r6, 0x8
lbl_800B0B6C:
    lwz r5, 0x14(r28)
    addi r4, r3, 0x108
    lwz r0, 0x0(r29)
    ori r6, r6, 0x4000
    lwz r5, 0x5c(r5)
    li r7, 0x0
    add r5, r5, r0
    bl fn_80072408
    addi r29, r29, 0x4
    b lbl_800B1578
    mr r6, r29
    extrwi r30, r30, 8, 16
    addi r5, r1, 0x10
    bl SEQ_RegCMD1
    lwz r4, 0x10(r1)
    clrlwi. r0, r30, 31
    mr r29, r3
    lis r6, 0x8
    lwz r31, 0x0(r4)
    beq lbl_800B0BC0
    oris r6, r6, 0x1
lbl_800B0BC0:
    rlwinm. r0, r30, 0, 28, 28
    beq lbl_800B0BCC
    oris r6, r6, 0x8
lbl_800B0BCC:
    lwz r5, 0x14(r28)
    mr r3, r31
    lwz r0, 0x0(r29)
    addi r4, r31, 0x10c
    lwz r5, 0x5c(r5)
    ori r6, r6, 0x4000
    li r7, 0x1
    add r5, r5, r0
    bl fn_80072408
    lwz r0, 0x10c(r31)
    addi r29, r29, 0x4
    lwz r3, 0x104(r31)
    stw r0, 0x124(r3)
    b lbl_800B1578
    extrwi r28, r30, 8, 16
    cmpwi r28, 0x2
    ble lbl_800B0C28
    mr r6, r29
    addi r5, r1, 0x10
    bl SEQ_RegCMD1
    lwz r4, 0x10(r1)
    mr r29, r3
    lwz r3, 0x0(r4)
lbl_800B0C28:
    cmplwi r28, 0x8
    bgt lbl_800B0CA8
    lis r4, jumptable_8020E9E8@ha
    slwi r0, r28, 2
    addi r4, r4, jumptable_8020E9E8@l
    lwzx r0, r4, r0
    mtctr r0
    bctr
    lwz r3, 0x4(r29)
    bl fn_80076B78
    b lbl_800B0CA8
    lwz r3, 0x4(r29)
    bl fn_80076B68
    b lbl_800B0CA8
    lwz r3, 0x4(r29)
    bl fn_80076B58
    b lbl_800B0CA8
    lwz r4, 0x0(r29)
    lwz r5, 0x4(r29)
    bl fn_80076B24
    b lbl_800B0CA8
    lwz r4, 0x0(r29)
    lwz r5, 0x4(r29)
    bl fn_80076B08
    b lbl_800B0CA8
    lwz r4, 0x0(r29)
    lwz r5, 0x4(r29)
    bl fn_80076AF0
    b lbl_800B0CA8
    lwz r4, 0x0(r29)
    lwz r5, 0x4(r29)
    bl fn_80076AD8
lbl_800B0CA8:
    addi r29, r29, 0x8
    b lbl_800B1578
    mr r6, r29
    addi r5, r1, 0x10
    bl SEQ_RegCMD1
    lwz r4, 0x10(r1)
    li r0, 0x0
    lwz r5, 0x0(r3)
    addi r29, r3, 0x8
    lwz r6, 0x0(r4)
    lwz r4, 0x14(r28)
    mulli r5, r5, 0xa4
    lwz r6, 0x104(r6)
    lwz r4, 0x5c(r4)
    lwz r3, 0x4(r3)
    add r5, r6, r5
    lfs f2, lbl_80279788(r2)
    add r3, r4, r3
    lfs f1, lbl_8027978C(r2)
    stw r3, 0x10(r5)
    lfs f0, lbl_80279790(r2)
    sth r0, 0x68(r5)
    stfs f2, 0x34(r5)
    stfs f1, 0x38(r5)
    stfs f0, 0x3c(r5)
    b lbl_800B1578
    mr r7, r29
    addi r5, r1, 0x10
    addi r6, r1, 0x8
    bl SEQ_RegCMD2
    lwz r4, 0x10(r1)
    addi r29, r3, 0x4
    lwz r0, 0x0(r3)
    lwz r5, 0x8(r1)
    mulli r3, r0, 0xa4
    lwz r4, 0x0(r4)
    lfs f0, 0x0(r5)
    lwz r4, 0x104(r4)
    addi r0, r3, 0x38
    stfsx f0, r4, r0
    b lbl_800B1578
    mr r7, r29
    addi r5, r1, 0x10
    addi r6, r1, 0x8
    bl SEQ_RegCMD2
    lwz r4, 0x10(r1)
    addi r29, r3, 0x4
    lwz r0, 0x0(r3)
    lwz r5, 0x8(r1)
    mulli r3, r0, 0xa4
    lwz r4, 0x0(r4)
    lfs f0, 0x0(r5)
    lwz r4, 0x104(r4)
    addi r0, r3, 0x3c
    stfsx f0, r4, r0
    b lbl_800B1578
    mr r6, r29
    addi r5, r1, 0x10
    bl SEQ_RegCMD1
    lwz r5, 0x10(r1)
    extrwi r0, r30, 8, 16
    lwz r4, 0x0(r3)
    addi r29, r3, 0x4
    lwz r5, 0x0(r5)
    mulli r4, r4, 0xa4
    lfs f0, lbl_80279794(r2)
    lwz r5, 0x104(r5)
    add r3, r5, r4
    sth r0, 0x66(r3)
    stfs f0, 0x34(r3)
    b lbl_800B1578
    mr r6, r29
    addi r5, r1, 0x10
    bl SEQ_RegCMD1
    lwz r4, 0x10(r1)
    addi r29, r3, 0xc
    lwz r0, 0x0(r3)
    lwz r6, 0x0(r4)
    lwz r4, 0x14(r28)
    mulli r5, r0, 0xa4
    lwz r6, 0x104(r6)
    lwz r4, 0x5c(r4)
    lwz r0, 0x4(r3)
    add r5, r6, r5
    add r0, r4, r0
    stw r0, 0x9c(r5)
    lwz r4, 0x14(r28)
    lwz r0, 0x8(r3)
    lwz r3, 0x5c(r4)
    add r0, r3, r0
    stw r0, 0xa0(r5)
    b lbl_800B1578
    mr r6, r29
    addi r5, r1, 0x10
    bl SEQ_RegCMD1
    lwz r4, 0x10(r1)
    mr r29, r3
    lwz r3, 0x0(r4)
    cmplwi r3, 0x0
    beq lbl_800B1578
    lwz r3, 0x110(r3)
    cmplwi r3, 0x0
    beq lbl_800B1578
    bl fn_80072BD8
    b lbl_800B1578
    mr r7, r29
    addi r5, r1, 0x10
    addi r6, r1, 0xc
    bl SEQ_RegCMD2
    lwz r4, 0xc(r1)
    mr r29, r3
    lwz r5, 0x10(r1)
    lwz r4, 0x0(r4)
    lwz r3, 0x0(r5)
    bl fn_80072FC8
    b lbl_800B1578
    mr r6, r29
    addi r5, r1, 0x10
    bl SEQ_RegCMD1
    lwz r4, 0x0(r3)
    li r5, 0x0
    lwz r6, 0x10(r1)
    extrwi r0, r30, 8, 16
    srwi r4, r4, 16
    addi r29, r3, 0xc
    extsh r4, r4
    lwz r6, 0x0(r6)
    mulli r7, r4, 0xa4
    lwz r6, 0x104(r6)
    add r4, r6, r7
    sth r5, 0x5a(r4)
    sth r0, 0x5c(r4)
    lwz r0, 0x0(r3)
    sth r0, 0x5e(r4)
    lwz r0, 0x4(r3)
    srwi r0, r0, 16
    sth r0, 0x60(r4)
    lwz r0, 0x4(r3)
    sth r0, 0x62(r4)
    lfs f0, 0x8(r3)
    stfs f0, 0x70(r4)
    lwzx r0, r6, r7
    ori r0, r0, 0x400
    stwx r0, r6, r7
    b lbl_800B1578
    mr r6, r29
    addi r5, r1, 0x10
    bl SEQ_RegCMD1
    lwz r4, 0x10(r1)
    extrwi r0, r30, 8, 16
    lwz r5, 0x0(r3)
    extsh r7, r0
    lwz r6, 0x0(r4)
    rlwinm. r0, r7, 0, 27, 27
    lwz r4, 0x14(r28)
    mulli r5, r5, 0xa4
    lwz r6, 0x104(r6)
    lwz r4, 0x5c(r4)
    lwz r0, 0x4(r3)
    add r5, r6, r5
    add r0, r4, r0
    stw r0, 0x7c(r5)
    lwz r0, 0x4(r5)
    rlwinm r0, r0, 0, 5, 3
    stw r0, 0x4(r5)
    beq lbl_800B0F50
    lwz r0, 0x4(r5)
    oris r0, r0, 0x108
    stw r0, 0x4(r5)
    b lbl_800B0F5C
lbl_800B0F50:
    lwz r0, 0x4(r5)
    oris r0, r0, 0x8
    stw r0, 0x4(r5)
lbl_800B0F5C:
    lwz r4, 0x7c(r5)
    li r6, 0x0
    lfs f0, lbl_80279794(r2)
    lfs f1, 0x0(r4)
    stfs f1, 0x24(r5)
    lfs f1, 0x4(r4)
    stfs f1, 0x28(r5)
    lfs f1, 0x8(r4)
    stfs f1, 0x2c(r5)
    lfs f1, 0xc(r4)
    stfs f1, 0x30(r5)
    b lbl_800B0F94
lbl_800B0F8C:
    addi r4, r4, 0x10
    addi r6, r6, 0x1
lbl_800B0F94:
    lfs f1, 0x0(r4)
    fcmpo cr0, f1, f0
    cror eq, gt, eq
    beq lbl_800B0F8C
    li r4, 0x0
    clrlwi r0, r7, 31
    sth r4, 0x5e(r5)
    addi r29, r3, 0x8
    sth r4, 0x60(r5)
    sth r4, 0x62(r5)
    sth r4, 0x64(r5)
    sth r0, 0x68(r5)
    sth r6, 0x6a(r5)
    b lbl_800B1578
    mr r6, r29
    addi r5, r1, 0x10
    bl SEQ_RegCMD1
    lwz r4, 0x14(r28)
    mr r28, r3
    lwz r3, 0x10(r1)
    extrwi r6, r30, 8, 16
    lwz r5, 0x5c(r4)
    lwz r0, 0x4(r28)
    lwz r3, 0x0(r3)
    lwz r4, 0x0(r28)
    add r5, r5, r0
    bl fn_80076B90
    addi r29, r28, 0x8
    b lbl_800B1578
    mr r6, r29
    addi r5, r1, 0x10
    bl SEQ_RegCMD1
    lwz r0, 0x0(r3)
    addi r29, r3, 0x4
    lwz r4, 0x10(r1)
    srwi r0, r0, 16
    lwz r5, 0x0(r4)
    extsh r0, r0
    mulli r4, r0, 0xa4
    lwz r5, 0x104(r5)
    lwzx r0, r5, r4
    ori r0, r0, 0x40
    stwx r0, r5, r4
    lwz r4, 0x0(r3)
    srwi r0, r4, 16
    extsh r0, r0
    mulli r0, r0, 0xa4
    add r3, r5, r0
    sth r4, 0x5a(r3)
    b lbl_800B1578
    mr r6, r29
    addi r5, r1, 0x10
    bl SEQ_RegCMD1
    lwz r0, 0x0(r3)
    mr r29, r3
    lwz r4, 0x10(r1)
    extrwi. r0, r0, 8, 16
    lwz r3, 0x0(r4)
    beq lbl_800B1088
    bl fn_80072258
    b lbl_800B1578
lbl_800B1088:
    bl fn_800722A4
    b lbl_800B1578
    mr r6, r29
    addi r5, r1, 0x10
    bl SEQ_RegCMD1
    lwz r0, 0x0(r3)
    addi r29, r3, 0x4
    lwz r4, 0x10(r1)
    srwi r0, r0, 16
    lwz r5, 0x0(r4)
    extsh r0, r0
    mulli r4, r0, 0xa4
    lwz r5, 0x104(r5)
    lwzx r0, r5, r4
    ori r0, r0, 0x10
    stwx r0, r5, r4
    lwz r4, 0x0(r3)
    srwi r0, r4, 16
    extsh r0, r0
    mulli r0, r0, 0xa4
    add r3, r5, r0
    sth r4, 0x60(r3)
    b lbl_800B1578
    lwz r27, 0x5c(r31)
    mr r6, r29
    addi r5, r1, 0x10
    bl SEQ_RegCMD1
    lwz r4, 0x10(r1)
    extrwi r0, r30, 8, 16
    lwz r5, 0x0(r3)
    extsh r7, r0
    lwz r6, 0x0(r4)
    rlwinm. r0, r7, 0, 27, 27
    lwz r4, 0x14(r28)
    mulli r5, r5, 0xa4
    lwz r6, 0x104(r6)
    lwz r4, 0x5c(r4)
    lwz r0, 0x0(r27)
    add r5, r6, r5
    add r0, r4, r0
    stw r0, 0x7c(r5)
    lwz r0, 0x4(r5)
    rlwinm r0, r0, 0, 5, 3
    stw r0, 0x4(r5)
    beq lbl_800B114C
    lwz r0, 0x4(r5)
    oris r0, r0, 0x108
    stw r0, 0x4(r5)
    b lbl_800B1158
lbl_800B114C:
    lwz r0, 0x4(r5)
    oris r0, r0, 0x8
    stw r0, 0x4(r5)
lbl_800B1158:
    lwz r4, 0x7c(r5)
    li r6, 0x0
    lfs f0, lbl_80279794(r2)
    lfs f1, 0x0(r4)
    stfs f1, 0x24(r5)
    lfs f1, 0x4(r4)
    stfs f1, 0x28(r5)
    lfs f1, 0x8(r4)
    stfs f1, 0x2c(r5)
    lfs f1, 0xc(r4)
    stfs f1, 0x30(r5)
    b lbl_800B1190
lbl_800B1188:
    addi r4, r4, 0x10
    addi r6, r6, 0x1
lbl_800B1190:
    lfs f1, 0x0(r4)
    fcmpo cr0, f1, f0
    cror eq, gt, eq
    beq lbl_800B1188
    li r4, 0x0
    clrlwi r0, r7, 31
    sth r4, 0x5e(r5)
    addi r29, r3, 0x4
    sth r4, 0x60(r5)
    sth r4, 0x62(r5)
    sth r4, 0x64(r5)
    sth r0, 0x68(r5)
    sth r6, 0x6a(r5)
    lwz r3, 0x5c(r31)
    addi r0, r3, 0x4
    stw r0, 0x5c(r31)
    b lbl_800B1578
    mr r6, r29
    addi r5, r1, 0x10
    bl SEQ_RegCMD1
    mr r31, r3
    lwz r3, 0x10(r1)
    lwz r4, 0x0(r31)
    extrwi r0, r30, 8, 16
    lwz r5, 0x0(r3)
    extsh r3, r0
    mulli r4, r4, 0xa4
    lis r0, 0x4330
    lwz r5, 0x104(r5)
    xoris r3, r3, 0x8000
    stw r0, 0x18(r1)
    add r28, r5, r4
    lwz r0, 0x4(r28)
    stw r3, 0x1c(r1)
    rlwinm r0, r0, 0, 5, 3
    lfd f1, lbl_80279780(r2)
    stw r0, 0x4(r28)
    lfd f0, 0x18(r1)
    lwz r0, 0x4(r28)
    fsubs f1, f0, f1
    lfs f2, lbl_80279794(r2)
    oris r0, r0, 0x1008
    lfs f0, lbl_80279790(r2)
    stw r0, 0x4(r28)
    stfs f2, 0x24(r28)
    stfs f1, 0x28(r28)
    stfs f0, 0x2c(r28)
    bl HSD_Rand
    clrlwi r3, r3, 30
    lis r0, 0x4330
    addi r3, r3, 0xc
    stw r0, 0x20(r1)
    xoris r0, r3, 0x8000
    lfd f2, lbl_80279780(r2)
    stw r0, 0x24(r1)
    lfs f0, lbl_80279794(r2)
    lfd f1, 0x20(r1)
    fsubs f1, f1, f2
    stfs f1, 0x30(r28)
    lfs f1, 0x30(r28)
    fcmpu cr0, f0, f1
    beq lbl_800B1294
    lfs f0, lbl_80279798(r2)
    fadds f0, f1, f0
    stfs f0, 0x30(r28)
lbl_800B1294:
    li r3, 0x0
    li r0, 0x1
    sth r3, 0x5e(r28)
    addi r29, r31, 0x8
    sth r3, 0x60(r28)
    sth r3, 0x62(r28)
    sth r3, 0x64(r28)
    sth r0, 0x68(r28)
    lwz r0, 0x4(r31)
    sth r0, 0x6a(r28)
    b lbl_800B1578
    mr r6, r29
    addi r5, r1, 0x10
    bl SEQ_RegCMD1
    lwz r7, 0x10(r1)
    lis r4, 0xeef8
    lwz r6, 0x0(r3)
    li r5, 0x0
    lwz r7, 0x0(r7)
    subi r0, r4, 0x401
    mulli r4, r6, 0xa4
    addi r29, r3, 0x4
    lwz r3, 0x104(r7)
    add r4, r3, r4
    stw r5, 0x7c(r4)
    lwz r3, 0x4(r4)
    and r0, r3, r0
    stw r0, 0x4(r4)
    b lbl_800B1578
    mr r6, r29
    addi r5, r1, 0x10
    bl SEQ_RegCMD1
    lwz r4, 0x10(r1)
    mr r29, r3
    lwz r3, 0x0(r4)
    bl fn_800711BC
    b lbl_800B1578
    mr r6, r29
    addi r5, r1, 0x10
    bl SEQ_RegCMD1
    lwz r4, 0x10(r1)
    mr r29, r3
    lwz r3, 0x0(r4)
    bl fn_8007112C
    b lbl_800B1578
    mr r6, r29
    addi r5, r1, 0x10
    bl SEQ_RegCMD1
    lwz r6, 0x10(r1)
    mr r28, r3
    lwz r4, 0x0(r3)
    extrwi r5, r30, 8, 16
    lwz r3, 0x0(r6)
    lfs f1, 0x4(r28)
    bl fn_80076E40
    addi r29, r28, 0x8
    b lbl_800B1578
    mr r6, r29
    addi r5, r1, 0x10
    bl SEQ_RegCMD1
    lwz r4, 0x14(r28)
    mr r28, r3
    lwz r3, 0x10(r1)
    extrwi r5, r30, 8, 16
    lwz r6, 0x5c(r4)
    lwz r0, 0x4(r28)
    lwz r3, 0x0(r3)
    lwz r4, 0x0(r28)
    add r6, r6, r0
    bl fn_80076EEC
    addi r29, r28, 0x8
    b lbl_800B1578
    mr r6, r29
    addi r5, r1, 0x10
    bl SEQ_RegCMD1
    mr r28, r3
    lwz r3, 0x10(r1)
    lwz r6, 0x0(r28)
    extrwi r5, r30, 8, 16
    lwz r3, 0x0(r3)
    srwi r0, r6, 16
    extsh r6, r6
    extsh r4, r0
    bl fn_80076DF0
    addi r29, r28, 0x4
    b lbl_800B1578
    mr r6, r29
    addi r5, r1, 0x10
    bl SEQ_RegCMD1
    lwz r4, 0x14(r28)
    mr r28, r3
    lwz r3, 0x10(r1)
    extrwi r5, r30, 8, 16
    lwz r6, 0x5c(r4)
    lwz r0, 0x4(r28)
    lwz r3, 0x0(r3)
    lwz r4, 0x0(r28)
    add r6, r6, r0
    bl fn_80076E78
    addi r29, r28, 0x8
    b lbl_800B1578
    mr r6, r29
    addi r5, r1, 0x10
    bl SEQ_RegCMD1
    lwz r5, 0x10(r1)
    mr r28, r3
    lwz r4, 0x0(r3)
    lwz r3, 0x0(r5)
    lwz r5, 0x4(r28)
    bl fn_80072F08
    addi r29, r28, 0x8
    b lbl_800B1578
    mr r6, r29
    addi r5, r1, 0x10
    bl SEQ_RegCMD1
    lwz r5, 0x10(r1)
    mr r28, r3
    lwz r4, 0x0(r3)
    lwz r3, 0x0(r5)
    lwz r5, 0x4(r28)
    bl fn_80072F68
    addi r29, r28, 0x8
    b lbl_800B1578
    mr r7, r29
    addi r5, r1, 0x10
    addi r6, r1, 0xc
    bl SEQ_RegCMD2
    lwz r4, 0xc(r1)
    mr r29, r3
    lwz r6, 0x10(r1)
    li r5, 0x0
    lwz r4, 0x0(r4)
    lwz r3, 0x0(r6)
    bl fn_800710E8
    b lbl_800B1578
    mr r6, r29
    addi r5, r1, 0x10
    bl SEQ_RegCMD1
    lwz r4, 0x10(r1)
    mr r29, r3
    lwz r3, 0x0(r4)
    bl fn_80072DF8
    b lbl_800B1578
    mr r6, r29
    addi r5, r1, 0x10
    bl SEQ_RegCMD1
    lwz r4, 0x10(r1)
    mr r29, r3
    lwz r3, 0x0(r4)
    bl fn_80072DBC
    b lbl_800B1578
    mr r6, r29
    addi r5, r1, 0x10
    bl SEQ_RegCMD1
    lwz r5, 0x10(r1)
    mr r28, r3
    lwz r4, 0x0(r3)
    lwz r3, 0x0(r5)
    lwz r5, 0x4(r28)
    bl fn_80072E34
    addi r29, r28, 0x8
    b lbl_800B1578
    mr r6, r29
    addi r5, r1, 0x10
    bl SEQ_RegCMD1
    lwz r5, 0x10(r1)
    mr r28, r3
    lwz r4, 0x0(r3)
    lwz r3, 0x0(r5)
    lwz r5, 0x4(r28)
    bl fn_80072E94
    addi r29, r28, 0x8
    b lbl_800B1578
    mr r6, r29
    addi r5, r1, 0x10
    bl SEQ_RegCMD1
    mr r28, r3
    lwz r3, 0x10(r1)
    lwz r4, 0x0(r28)
    lwz r3, 0x0(r3)
    srwi r0, r4, 16
    clrlwi r5, r4, 16
    extsh r4, r0
    bl fn_80076C4C
    addi r29, r28, 0x4
lbl_800B1578:
    mr r3, r29
    lmw r27, 0x2c(r1)
    lwz r0, 0x44(r1)
    mtlr r0
    addi r1, r1, 0x40
    blr
}

#else
void fn_80072388(void* p);
void fn_800722F0(void* p);
/* RKO (10/10/26 08:16) — T5.58: el descriptor de fn_800766F4 y fn_80072408 es un puntero (modeldyn.c lo lee): la
 * dirección del script se pasa con DP (tools/protoxtu.py) */
void fn_800766F4(void* p, u8* desc, int idx, int flag);
void fn_800730BC(void* p, u32 x);
void fn_80076664(void* p);
void fn_800768F8(void* p, u32 addr, u32 x, int y, s16 a, s16 b);
void fn_80072C44(void* p, u32 a, u32 b);
void fn_80072D00(void* p, u32 a, u32 b);
void fn_80072BD8(void* p);
void fn_80072FC8(void* p, u32 x);
void fn_80072258(void* p);
void fn_800722A4(void* p);
void fn_80076C4C(void* p, s16 a, u16 b);
void fn_80076AD8(void* m, int idx, u32 bits);
void fn_80076AF0(void* m, int idx, u32 bits);
void fn_80076B08(void* m, int idx, u32 bits);
void fn_80076B24(void* m, int idx, u32 bits);
void fn_80076B58(u32 bits);
void fn_80076B68(u32 bits);
void fn_80076B78(u32 bits);
s32 fn_80072408(void* m, gu32* out, u8* desc, u32 flags, u32 arg4);
void fn_80076B90(void* p, u32 a, u32 addr, u8 b);
void fn_800711BC(void* p);
void fn_8007112C(void* p);
void fn_80076E40(void* p, u32 a, u8 b, f32 c);
void fn_80076EEC(void* p, u32 a, u8 b, u32 addr);
void fn_80076DF0(void* p, s16 a, u8 b, s16 c);
void fn_80076E78(void* p, u32 a, u8 b, u32 addr);
void fn_80072F08(void* p, u32 a, u32 b);
void fn_80072F68(void* p, u32 a, u32 b);
void fn_800710E8(void* p, u32 a, int b);
void fn_80072DF8(void* p);
void fn_80072DBC(void* p);
void fn_80072E34(void* p, u32 a, u32 b);
void fn_80072E94(void* p, u32 a, u32 b);

#define SCRIPT_ADDR(off) (DP(SREG_T, seq->reg)->r[SG_SEQ + 8] + (off))

/* RKO (27/09/26 12:47) — T5.27: estado de 0xA4 B por hueco del modelo a (game/modeldyn.c, en +0x104) */
extern const gf32 lbl_80279788;  /* -1.0f */
extern const gf32 lbl_8027978C;  /* 30.0f */
extern const gf32 lbl_80279790;  /* 1.0f */
extern const gf32 lbl_80279794;  /* 0.0f */
extern const gf32 lbl_80279798;  /* 11.0f */
int HSD_Rand(void);
/* RKO (30/09/26 23:01) — T5.45: ppcdiff. Hueco i en u32 (mulli + add: la consola da la vuelta en 32 bits; con el índice
 * u32 del script el C sumaba hasta 4 GB al puntero del host) */
#define DYN_E(a, i) DP(u8, ((gu32*)DP(u8, SEQ_W(a)))[0x104 / 4].v + (u32)(i) * 0xA4u)
#define DU32(e, o)  (((gu32*)((e) + (o)))->v)
#define DS16(e, o)  (((gs16*)((e) + (o)))->v)
#define DF32(e, o)  (((gf32*)((e) + (o)))->v)

/* trayectoria de claves (4 floats por clave, termina en la primera negativa) */
static void dyn_set_keys(u8* e, u32 keys, u32 op) {
    gf32* v;
    s16 n = 0;

    DU32(e, 0x7C) = keys;
    DU32(e, 0x4) &= ~0x08000000;
    if ((s16)(u8)(op >> 8) & 0x10) {
        DU32(e, 0x4) |= 0x01080000;
    } else {
        DU32(e, 0x4) |= 0x80000;
    }
    v = DP(gf32, keys);
    DF32(e, 0x24) = v[0].v;
    DF32(e, 0x28) = v[1].v;
    DF32(e, 0x2C) = v[2].v;
    DF32(e, 0x30) = v[3].v;
    while (v->v >= lbl_80279794.v) {
        v += 4;
        n++;
    }
    DS16(e, 0x5E) = 0;
    DS16(e, 0x60) = 0;
    DS16(e, 0x62) = 0;
    DS16(e, 0x64) = 0;
    DS16(e, 0x68) = (s16)(u8)(op >> 8) & 1;
    DS16(e, 0x6A) = n;
}

seqw* seq_opcode_group_27(_SEQ_T* seq, SREG_T* r, seqw* pc) {
    u32 op = SEQ_W(pc);
    seqw* a;
    seqw* b;
    void* p;

    switch ((op >> 16) & 0xFF) {
    case 0x00:
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        fn_80072388(DP(void, SEQ_W(a)));
        break;
    case 0x01:
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        fn_800722F0(DP(void, SEQ_W(a)));
        break;
    case 0x02:
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        fn_800766F4(DP(void, SEQ_W(a)), DP(u8, SCRIPT_ADDR(SEQ_W(pc + 1))), SEQ_W(pc), 1);
        pc += 2;
        break;
    case 0x03:
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        fn_800730BC(DP(void, SEQ_W(a)), SEQ_W(b));
        break;
    case 0x04:
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        if (SEQ_W(a) != 0) {
            fn_80076664(DP(void, SEQ_W(a)));
        }
        break;
    case 0x05:
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        fn_800768F8(DP(void, SEQ_W(a)), SCRIPT_ADDR(SEQ_W(pc + 1)), SEQ_W(pc), 1, (s16)SEQ_W(pc + 3), (s16)SEQ_W(pc + 2));
        pc += 4;
        break;
    case 0x06:
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        fn_80072C44(DP(void, SEQ_W(a)), SEQ_W(pc), SEQ_W(pc + 1));
        pc += 2;
        break;
    case 0x07:
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        fn_80072D00(DP(void, SEQ_W(a)), SEQ_W(pc), SEQ_W(pc + 1));
        pc += 2;
        break;
    case 0x08: /* RKO (27/09/26 13:04) — T5.28: huesos dinámicos (descriptor en w0) en +0x108 del modelo */
    case 0x09: /* ídem en +0x10C; además escribe el nodo en el byte 0x124 del estado por hueco */
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        {
            u8* mdl = DP(u8, SEQ_W(a));
            u32 o = (op >> 8) & 0xFF;
            u32 fl = ((op >> 16) & 0xFF) == 0x08 ? 0 : 0x80000;

            if (o & 1) {
                fl |= 0x10000;
            }
            if (o & 8) {
                fl |= 0x80000;
            }
            if (((op >> 16) & 0xFF) == 0x08) {
                fn_80072408(mdl, (gu32*)(mdl + 0x108), DP(u8, SCRIPT_ADDR(SEQ_W(pc))), fl | 0x4000, 0);
            } else {
                fn_80072408(mdl, (gu32*)(mdl + 0x10C), DP(u8, SCRIPT_ADDR(SEQ_W(pc))), fl | 0x4000, 1);
                ((gu32*)(DP(u8, ((gu32*)mdl)[0x104 / 4].v) + 0x124))->v = ((gu32*)mdl)[0x10C / 4].v;
            }
        }
        pc++;
        break;
    case 0x0A: /* RKO (27/09/26 13:13) — T5.29: bits: 0-2 máscara global (w1); 4/5 bits +4 del hueco w0; 7/8 bits +0 */
        {
            u32 sub = (op >> 8) & 0xFF;
            void* mdl = NULL;

            if ((s32)sub > 2) {
                pc = SEQ_RegCMD1(seq, r, &a, pc);
                mdl = DP(void, SEQ_W(a));
            }
            switch (sub) {
            case 0: fn_80076B78(SEQ_W(pc + 1)); break;
            case 1: fn_80076B68(SEQ_W(pc + 1)); break;
            case 2: fn_80076B58(SEQ_W(pc + 1)); break;
            case 4: fn_80076B24(mdl, SEQ_W(pc), SEQ_W(pc + 1)); break;
            case 5: fn_80076B08(mdl, SEQ_W(pc), SEQ_W(pc + 1)); break;
            case 7: fn_80076AF0(mdl, SEQ_W(pc), SEQ_W(pc + 1)); break;
            case 8: fn_80076AD8(mdl, SEQ_W(pc), SEQ_W(pc + 1)); break;
            }
            pc += 2;
        }
        break;
    case 0x0B: /* hueco w0: guion en w1, valores por defecto */
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        {
            u8* e = DYN_E(a, SEQ_W(pc));

            DU32(e, 0x10) = SCRIPT_ADDR(SEQ_W(pc + 1));
            DS16(e, 0x68) = 0;
            DF32(e, 0x34) = lbl_80279788.v;
            DF32(e, 0x38) = lbl_8027978C.v;
            DF32(e, 0x3C) = lbl_80279790.v;
        }
        pc += 2;
        break;
    case 0x0C: /* hueco w0: +0x38 = b */
    case 0x0D: /* hueco w0: +0x3C = b */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        DU32(DYN_E(a, SEQ_W(pc)), ((op >> 16) & 0xFF) == 0x0C ? 0x38 : 0x3C) = SEQ_W(b);
        pc++;
        break;
    case 0x0E:
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        {
            u8* e = DYN_E(a, SEQ_W(pc));

            DS16(e, 0x66) = (s16)(u8)(op >> 8);
            DF32(e, 0x34) = lbl_80279794.v;
        }
        pc++;
        break;
    case 0x0F:
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        {
            u8* e = DYN_E(a, SEQ_W(pc));

            DU32(e, 0x9C) = SCRIPT_ADDR(SEQ_W(pc + 1));
            DU32(e, 0xA0) = SCRIPT_ADDR(SEQ_W(pc + 2));
        }
        pc += 3;
        break;
    case 0x12:
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        {
            u8* e = DYN_E(a, (s16)(SEQ_W(pc) >> 16));

            DS16(e, 0x5A) = 0;
            DS16(e, 0x5C) = (s16)(u8)(op >> 8);
            DS16(e, 0x5E) = (s16)SEQ_W(pc);
            DS16(e, 0x60) = (s16)(SEQ_W(pc + 1) >> 16);
            DS16(e, 0x62) = (s16)SEQ_W(pc + 1);
            DU32(e, 0x70) = SEQ_W(pc + 2);
            DU32(e, 0x0) |= 0x400;
        }
        pc += 3;
        break;
    case 0x13: /* hueco w0: trayectoria de claves en w1 */
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        dyn_set_keys(DYN_E(a, SEQ_W(pc)), SCRIPT_ADDR(SEQ_W(pc + 1)), op);
        pc += 2;
        break;
    case 0x15:
    case 0x17:
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        {
            u8* e = DYN_E(a, (s16)(SEQ_W(pc) >> 16));

            if (((op >> 16) & 0xFF) == 0x15) {
                DU32(e, 0x0) |= 0x40;
                DS16(e, 0x5A) = (s16)SEQ_W(pc);
            } else {
                DU32(e, 0x0) |= 0x10;
                DS16(e, 0x60) = (s16)SEQ_W(pc);
            }
        }
        pc++;
        break;
    case 0x18: /* ídem 0x13 con la trayectoria en la pila */
        {
            u32 top = SEQ_W(DP(seqw, r->r[ST_SP]));

            pc = SEQ_RegCMD1(seq, r, &a, pc);
            dyn_set_keys(DYN_E(a, SEQ_W(pc)), SCRIPT_ADDR(top), op);
            pc++;
            r->r[ST_SP] += 4;
        }
        break;
    case 0x19: /* hueco w0: movimiento aleatorio */
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        {
            u8* e = DYN_E(a, SEQ_W(pc));
            f32 f;

            DU32(e, 0x4) &= ~0x08000000;
            DU32(e, 0x4) |= 0x10080000;
            DF32(e, 0x24) = lbl_80279794.v;
            DF32(e, 0x28) = (f32)(s16)(u8)(op >> 8);
            DF32(e, 0x2C) = lbl_80279790.v;
            DF32(e, 0x30) = (f32)((HSD_Rand() & 3) + 0xC);
            f = DF32(e, 0x30);
            if (lbl_80279794.v != f) {
                DF32(e, 0x30) = f + lbl_80279798.v;
            }
            DS16(e, 0x5E) = 0;
            DS16(e, 0x60) = 0;
            DS16(e, 0x62) = 0;
            DS16(e, 0x64) = 0;
            DS16(e, 0x68) = 1;
            DS16(e, 0x6A) = (s16)SEQ_W(pc + 1);
        }
        pc += 2;
        break;
    case 0x1A:
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        {
            u8* e = DYN_E(a, SEQ_W(pc));

            DU32(e, 0x7C) = 0;
            DU32(e, 0x4) &= 0xEEF7FBFF;
        }
        pc++;
        break;
    case 0x10: /* RKO (30/09/26 23:01) — T5.45: ppcdiff. El asm pasa a fn_80072BD8 el puntero de +0x110 del modelo
                * (`lwz r3, 0x110(r3)` y `bl` con ese r3), no el modelo */
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        p = DP(void, SEQ_W(a));
        if (p != NULL && ((gu32*)p)[0x110 / 4].v != 0) {
            fn_80072BD8(DP(void, ((gu32*)p)[0x110 / 4].v));
        }
        break;
    case 0x11:
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        fn_80072FC8(DP(void, SEQ_W(a)), SEQ_W(b));
        break;
    case 0x14:
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        fn_80076B90(DP(void, SEQ_W(a)), SEQ_W(pc), SCRIPT_ADDR(SEQ_W(pc + 1)), (u8)(op >> 8));
        pc += 2;
        break;
    case 0x16: /* el original no avanza tras leer la palabra siguiente */
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        if ((u8)(SEQ_W(pc) >> 8) != 0) {
            fn_80072258(DP(void, SEQ_W(a)));
        } else {
            fn_800722A4(DP(void, SEQ_W(a)));
        }
        break;
    case 0x1B:
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        fn_800711BC(DP(void, SEQ_W(a)));
        break;
    case 0x1C:
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        fn_8007112C(DP(void, SEQ_W(a)));
        break;
    case 0x28:
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        fn_80076E40(DP(void, SEQ_W(a)), SEQ_W(pc), (u8)(op >> 8), ((gf32*)(pc + 1))->v);
        pc += 2;
        break;
    case 0x29:
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        fn_80076EEC(DP(void, SEQ_W(a)), SEQ_W(pc), (u8)(op >> 8), SCRIPT_ADDR(SEQ_W(pc + 1)));
        pc += 2;
        break;
    case 0x2A:
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        fn_80076DF0(DP(void, SEQ_W(a)), (s16)(SEQ_W(pc) >> 16), (u8)(op >> 8), (s16)SEQ_W(pc));
        pc++;
        break;
    case 0x2B:
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        fn_80076E78(DP(void, SEQ_W(a)), SEQ_W(pc), (u8)(op >> 8), SCRIPT_ADDR(SEQ_W(pc + 1)));
        pc += 2;
        break;
    case 0x2C:
    case 0x2D:
    case 0x31:
    case 0x32:
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        switch ((op >> 16) & 0xFF) {
        case 0x2C:
            fn_80072F08(DP(void, SEQ_W(a)), SEQ_W(pc), SEQ_W(pc + 1));
            break;
        case 0x2D:
            fn_80072F68(DP(void, SEQ_W(a)), SEQ_W(pc), SEQ_W(pc + 1));
            break;
        case 0x31:
            fn_80072E34(DP(void, SEQ_W(a)), SEQ_W(pc), SEQ_W(pc + 1));
            break;
        default:
            fn_80072E94(DP(void, SEQ_W(a)), SEQ_W(pc), SEQ_W(pc + 1));
            break;
        }
        pc += 2;
        break;
    case 0x2E:
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        /* RKO (30/10/26 14:05) — T5.79 (R): el primer operando es el número del guion (1..30: las 30 rutas de lbl_8020A898; fn_800710E8
         * hace cmpwi + slwi), no una dirección: GP_RAW, sin el aserto de DP, que caía con cualquier valor que no fuera 0 */
        fn_800710E8(GP_RAW(void, SEQ_W(a)), SEQ_W(b), 0);
        break;
    case 0x2F:
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        fn_80072DF8(DP(void, SEQ_W(a)));
        break;
    case 0x30:
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        fn_80072DBC(DP(void, SEQ_W(a)));
        break;
    case 0x80:
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        fn_80076C4C(DP(void, SEQ_W(a)), (s16)(SEQ_W(pc) >> 16), (u16)SEQ_W(pc));
        pc++;
        break;
    default:
        SEQ_CASE_UNIMPL(pc);
    }
    return pc;
}

/* RKO (30/09/26 15:37) — T5.44: grupo 0x28 (0x800B0320, 0x65C B; switch por comparaciones, sin tabla), escrito desde el asm:
 * combate del personaje dueño (chr = r[0x0E] del hilo 0) y de su rival (chr+0x40, leído antes del switch), velo de
 * pantalla (fn_80087820-fn_80087A3C, portadas en gfx2d2.c) y pc guardado en lbl_802771D8. Un subopcode sin bloque avanza una palabra
 * (el asm no devuelve el mismo pc). Sin parches de SCON4 en su rango. Direcciones de consola en u32: un NULL que el
 * original desreferencia da gmem_fault en el port (en la consola, excepción DSI) */
#include "guest/ppcfp.h"
extern gu32 lbl_802771D8;          /* pc guardado por 0x28/F1 */
extern gs32 lbl_802771DC[];        /* mide 0xC: valor por jugador (chr+0x4) de 0x28/E1 */
extern const gf32 lbl_80279758;    /* 360/65536 (ángulo de 16 bits → grados) */
extern const gf64 lbl_80279760;    /* 90.0 */
extern const gf64 lbl_80279768;    /* 0.1 */
extern const gf64 lbl_80279770;    /* 1e-4 (redondeado a float) */
extern const gf32 lbl_80279778;    /* 1.3f */
void stats_update_longest_combo(u32 n, void* chr);
void set_pow_dmg_grd(void* chr, s32 kind, s32 pow, s32 dmg, s32 grd);
f32 fn_80087D1C(void* v);
f32* fn_80087B40(void* jobj);
void fn_80087A3C(s16 w, u16 f);
void fn_80087990(u32 k, f32 b, f32 n);
void fn_800878EC(u32 k, f32 a, f32 b, f32 n);
void fn_800878D8(s8 mode);
void fn_800878C4(s16 f);
void fn_800878A8(u32 m);
void fn_8008788C(u32 m);
void fn_80087820(void);
void fn_80087A28(s16 n);
u8 fn_8008784C(void);
u32 fn_80087868(u16 m);
#define AU32(p) (DP(gu32, (p))->v)
#define AS32(p) (DP(gs32, (p))->v)
#define AS16(p) (DP(gs16, (p))->v)
#define AF32(p) (DP(gf32, (p))->v)
#define WF32(p) (((gf32*)(p))->v)   /* palabra del script u operando leída como float */

seqw* seq_opcode_group_28(_SEQ_T* seq, SREG_T* r, seqw* pc) {
    u32 op = SEQ_W(pc);
    u32 chr = (u32)DP(SREG_T, seq->reg)->r[0x0E];
    u32 opp = AU32(chr + 0x40);
    seqw* a;
    seqw* b;

    switch ((op >> 16) & 0xFF) {
    case 0x00: /* 0x800B0448: salta 2 palabras */
        pc += 3;
        break;
    case 0x01: /* 0x800B0450: salta 1 palabra */
        pc += 2;
        break;
    case 0x20: { /* 0x800B0458: hueco w>>16 del modelo del dueño (+0x104, 0xA4 B): +0x10 = JObj (+0xA8) del hueso w & 0xFFFF
                  * del modelo del rival (+0x3C, 0xB4 B) */
        u32 m, om, dyn, bones, w;

        if (chr != 0 && opp != 0) {
            m = AU32(chr + 0x110);
            om = AU32(opp + 0x110);
            dyn = AU32(m + 0x104);
            bones = AU32(om + 0x3C);
            if (dyn != 0 && bones != 0) {
                w = SEQ_W(pc + 1);
                AU32(dyn + (w >> 16) * 0xA4 + 0x10) = AU32(bones + (w & 0xFFFF) * 0xB4 + 0xA8);
            }
        }
        pc += 2;
        break;
    }
    case 0x40: /* 0x800B04B4: sin el bit 0x01000000 del dueño: +0x166 del rival += op & 0xFFFF y récord de combo */
        if (!(AU32(chr) & 0x01000000)) {
            AS16(opp + 0x166) = (s16)(AS16(opp + 0x166) + (op & 0xFFFF));
            stats_update_longest_combo(AS16(opp + 0x164) + AS16(opp + 0x166), DP(void, opp));
        }
        pc += 1;
        break;
    case 0x80: /* 0x800B04EC: a = ángulo (float) del vector b; r[0x15] = (int)a */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        WF32(a) = fn_80087D1C(DP(void, SEQ_W(b)));
        r->r[0x15] = PPC_FCTIWZ(WF32(a));
        break;
    case 0x81: /* 0x800B0530: r[0x15] = bit 4 (espejo) del reproductor (+0x114) del rival (op & 0xFF) o del dueño */
        if (op & 0xFF) {
            r->r[0x15] = (AU32(AU32(opp + 0x114)) & 4) ? 1 : 0;
        } else {
            r->r[0x15] = (AU32(AU32(chr + 0x114)) & 4) ? 1 : 0;
        }
        pc += 1;
        break;
    case 0xA0: { /* 0x800B058C: rearmar el velo (espera w>>16, flags w & 0xFFFF) */
        u32 w = SEQ_W(pc + 1);

        fn_80087A3C(w >> 16, w & 0xFFFF);
        pc += 2;
        break;
    }
    case 0xA1: /* 0x800B05A4: fundir el canal op & 0xFF del velo hasta w1 en w2 frames (floats) */
        fn_80087990(op & 0xFF, WF32(pc + 1), WF32(pc + 2));
        pc += 3;
        break;
    case 0xA2: /* 0x800B05BC: fundir el canal op & 0xFF desde w1 hasta w2 en w3 frames */
        fn_800878EC(op & 0xFF, WF32(pc + 1), WF32(pc + 2), WF32(pc + 3));
        pc += 4;
        break;
    case 0xA3: /* 0x800B05D8: modo del velo (byte 0xB) = op & 0xFF */
        fn_800878D8(op & 0xFF);
        pc += 1;
        break;
    case 0xA4: /* 0x800B05E8: flags del velo = op & 0xFFFF */
        fn_800878C4(op & 0xFFFF);
        pc += 1;
        break;
    case 0xA5: /* 0x800B05F8: flags del velo |= op & 0xFFFF */
        fn_800878A8(op & 0xFFFF);
        pc += 1;
        break;
    case 0xA6: /* 0x800B0608: flags del velo &= op & 0xFFFF */
        fn_8008788C(op & 0xFFFF);
        pc += 1;
        break;
    case 0xA7: /* 0x800B0618: ejecutar la tarea del velo */
        fn_80087820();
        pc += 1;
        break;
    case 0xA8: /* 0x800B0624: +0xE del velo = op & 0xFFFF */
        fn_80087A28(op & 0xFFFF);
        pc += 1;
        break;
    case 0xA9: { /* 0x800B0634: byte 0xA del velo → r[0x13] y r[0x15] */
        u32 v = fn_8008784C();

        pc += 1;
        r->r[0x13] = v;
        r->r[0x15] = v;
        break;
    }
    case 0xAA: /* 0x800B064C: flags del velo &= ~(op & 0xFFFF) */
        fn_8008788C(~op & 0xFFFF);
        pc += 1;
        break;
    case 0xAB: /* 0x800B0664: r[0x15] = flags del velo & (op & 0xFFFF) */
        r->r[0x15] = fn_80087868(op & 0xFFFF);
        pc += 1;
        break;
    case 0xC0: { /* 0x800B0678: r[0x15] = 1 si |ángulo +0x1BC| (en grados) del rival (op & 0xFF) o del dueño pasa de 90; el
                  * asm repite el bloque en las dos ramas */
        u32 p = (op & 0xFF) ? opp : chr;

        r->r[0x15] = (f64)fabsf(lbl_80279758.v * (f32)AS32(p + 0x1BC)) > lbl_80279760.v ? 1 : 0;
        pc += 1;
        break;
    }
    case 0xC1: { /* 0x800B0724: altura del hueso 3 (cadera: JObj en +0x2C4 de +0x3C) del rival (op>>8 & 0xFF) o del dueño
                  * menos su +0x174, frente a 0.1 · a (float): 1 por encima, -1 por debajo, 0 si no pasa de 1e-4 */
        u32 m;
        f32 base;
        f32 dy;
        f64 lim;

        if ((op >> 8) & 0xFF) {
            m = AU32(opp + 0x110);
            base = AF32(opp + 0x174);
        } else {
            m = AU32(chr + 0x110);
            base = AF32(chr + 0x174);
        }
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        dy = ((gf32*)fn_80087B40(DP(void, AU32(AU32(m + 0x3C) + 0x2C4))))[7].v - base;
        lim = lbl_80279768.v * (f64)WF32(a);
        if ((f64)dy - lim > lbl_80279770.v) {
            r->r[0x15] = 1;
        } else if (lim - (f64)dy > lbl_80279770.v) {
            r->r[0x15] = -1;
        } else {
            r->r[0x15] = 0;
        }
        break;
    }
    case 0xE0: { /* 0x800B07B8: si +0x264 < +0x260 del rival (op>>8 & 0xFF) o del dueño: +0x260 −= +0x27C · t / 100, sin bajar
                  * de +0x264; t = (s8)op o, si es 0, (+0x28C · 4 + 0x3C00) · 100 / 153600 (aritmética de 32 bits) */
        s32 t = (s8)op;
        u32 p = ((op >> 8) & 0xFF) ? opp : chr;

        if (AS32(p + 0x264) < AS32(p + 0x260)) {
            if (t == 0) {
                t = (s32)(((u32)AS32(p + 0x28C) * 4 + 0x3C00) * 100) / 153600;
            }
            AS32(p + 0x260) = (s32)((u32)AS32(p + 0x260) - (u32)((s32)((u32)AS32(p + 0x27C) * (u32)t) / 100));
            if (AS32(p + 0x264) > AS32(p + 0x260)) {
                AS32(p + 0x260) = AS32(p + 0x264);
            }
        }
        pc += 1;
        break;
    }
    case 0xE1: { /* 0x800B0858: v = (int)(1.3 · +0x288) del rival ((s8)(op>>8)) o del dueño; lbl_802771DC[jugador del dueño]
                  * = v, o += v si el combo del rival (+0x164 + +0x166) va por 2 o más; set_pow_dmg_grd(dueño, (s8)op, x, x, x) */
        f32 f;
        s32 v;

        if ((s8)(op >> 8) != 0) {
            f = (f32)AS32(opp + 0x288);
        } else {
            f = (f32)AS32(chr + 0x288);
        }
        v = PPC_FCTIWZ(f * lbl_80279778.v);
        if (AS16(opp + 0x164) + AS16(opp + 0x166) < 2) {
            lbl_802771DC[AS32(chr + 0x4)].v = v;
        } else {
            lbl_802771DC[AS32(chr + 0x4)].v = (s32)((u32)lbl_802771DC[AS32(chr + 0x4)].v + (u32)v);
        }
        v = lbl_802771DC[AS32(chr + 0x4)].v;
        set_pow_dmg_grd(DP(void, chr), (s8)SEQ_W(pc), v, v, v);
        pc += 1;
        break;
    }
    case 0xF0: /* 0x800B092C */
        pc += 1;
        break;
    case 0xF1: /* 0x800B0934: guardar el pc siguiente */
        pc += 1;
        lbl_802771D8.v = GADDR(pc);
        break;
    case 0xF2: /* 0x800B0940: borrar el pc guardado */
        lbl_802771D8.v = 0;
        pc += 1;
        break;
    default: /* 0x800B0950 (0x02-0x1F, 0x21-0x3F, 0x41-0x7F, 0x82-0x9F, 0xAC-0xBF, 0xC2-0xDF, 0xE2-0xEF, > 0xF2): el asm avanza
              * una palabra */
        pc += 1;
        break;
    }
    return pc;
}
#endif
EXTERN_C_END
