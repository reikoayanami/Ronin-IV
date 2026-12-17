/* RKO (27/09/26 10:35) — T5.21: game/seq5.c = trozo de seq.c (0x800C5124-0x800C5EDC, G4NJDA): grupos de opcodes 0x42, 0x41 y 0x40;
 * el 0x40:
 * órdenes de sistema del script (purga/compactación de la FDB, color de fondo, opciones, menús…; 37 subopcodes con
 * muchas llamadas a otras TU). En el DOL, su asm original; en el port, C solo de los subopcodes que pidió la frontera
 * (el resto avisa con SEQ_CASE_UNIMPL). C++ en el DOL (nombre C en el mapa). */
/* RKO (30/09/26 16:17) — T5.44: en el port, el 0x40 ya tiene C de sus 37 subopcodes y el 0x41 (niebla) entero. */
#include "game/tcgseq.h"
#include "game/slib.h"

EXTERN_C_BEGIN
extern u8 lbl_8024B1C0[];   /* estado de render del juego: +0x48 color de fondo (RGBA) */

#if defined(__MWERKS__)
extern u8 jumptable_8020FEC4[];
extern u8 jumptable_8020FEE8[];
extern u8 jumptable_8020FF24[];
extern s32 lbl_80277A9C;
extern u8 lbl_80277AC0;
extern gf32 lbl_80279928;
extern gf64 lbl_80279930;
/* destinos de los `bl` del asm (declarados solo para MWCC) */
void fn_80066E94();
void fn_80066EA0();
void fn_80066C60();
void HSD_FogGetColor();
void fn_8002B948();
void fn_8002B8BC();
void fn_8002A280();
void fn_80029F34();
void fn_8002A6D0();
void fn_8002A574();
void fn_80029D68();
void fn_80029C2C();
void fn_80029CF0();
void seq_init_options_();
void fn_80031120();
void fn_8002AB2C();
void fn_8009B048();
void fn_8009B004();
void fn_8009B020();
void fn_8009AFF8();
void fn_8009AFEC();
void fn_8009AFE0();
void fn_8009AFD4();
void fn_8009AFC8();
void fn_8009B58C();
void fn_8009B514();
void fn_800343F0();
void fn_8009FBD4();
void fn_800A0700();
void fn_800A068C();
void fn_800A0688();
void fn_800A0684();
void fn_800DB7A4();
void fn_800DB778();
void fn_800DB754();
void fn_800DA1A0();
void fn_800DCFCC();
void fn_80099514();
void fn_800DB640();
void fn_800994E8();
void fn_800994B0();
void fn_80099430();
void fn_800DA6C4();
void fn_800A0694();
void fn_80030E48();
asm seqw* seq_opcode_group_42(_SEQ_T* seq, SREG_T* r, seqw* pc) {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    mr r31, r5
    stw r30, 0x18(r1)
    mr r30, r4
    stw r29, 0x14(r1)
    stw r28, 0x10(r1)
    lwz r0, 0x0(r5)
    extrwi r0, r0, 8, 8
    cmplwi r0, 0x8
    bgt lbl_800C52F8
    lis r3, jumptable_8020FEC4@ha
    slwi r0, r0, 2
    addi r3, r3, jumptable_8020FEC4@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    bl fn_8002B948
    addi r31, r31, 0x4
    b lbl_800C52F8
    bl fn_8002B8BC
    addi r31, r31, 0x4
    b lbl_800C52F8
    addi r3, r31, 0x4
    bl TCGRead
    mr r0, r3
    addi r3, r31, 0x8
    mr r28, r0
    bl TCGRead
    mr r0, r3
    addi r3, r31, 0xc
    mr r29, r0
    bl TCGRead
    mr r0, r3
    mr r3, r28
    mr r5, r0
    mr r4, r29
    bl fn_8002A280
    stw r3, 0x4c(r30)
    addi r31, r31, 0x10
    stw r3, 0x54(r30)
    b lbl_800C52F8
    addi r3, r31, 0x4
    bl TCGRead
    mr r29, r3
    addi r3, r31, 0x8
    bl TCGRead
    mr r28, r3
    addi r3, r31, 0xc
    bl TCGRead
    mr r5, r3
    mr r3, r29
    mr r4, r28
    bl fn_80029F34
    stw r3, 0x4c(r30)
    addi r31, r31, 0x10
    stw r3, 0x54(r30)
    b lbl_800C52F8
    addi r3, r31, 0x4
    bl TCGRead
    mr r29, r3
    addi r3, r31, 0x8
    bl TCGRead
    mr r28, r3
    addi r3, r31, 0xc
    bl TCGRead
    mr r5, r3
    mr r3, r29
    mr r4, r28
    bl fn_8002A6D0
    addi r31, r31, 0x10
    b lbl_800C52F8
    addi r3, r31, 0x4
    bl TCGRead
    mr r29, r3
    addi r3, r31, 0x8
    bl TCGRead
    mr r28, r3
    addi r3, r31, 0xc
    bl TCGRead
    mr r5, r3
    mr r3, r29
    mr r4, r28
    bl fn_8002A574
    addi r31, r31, 0x10
    b lbl_800C52F8
    addi r3, r31, 0x4
    bl TCGRead
    mr r29, r3
    addi r3, r31, 0x8
    bl TCGRead
    mr r28, r3
    addi r3, r31, 0xc
    bl TCGRead
    mr r5, r3
    mr r3, r29
    mr r4, r28
    bl fn_80029D68
    stw r3, 0x4c(r30)
    addi r31, r31, 0x10
    stw r3, 0x54(r30)
    b lbl_800C52F8
    addi r3, r31, 0x4
    bl TCGRead
    bl fn_80029C2C
    stw r3, 0x4c(r30)
    addi r31, r31, 0x8
    stw r3, 0x54(r30)
    b lbl_800C52F8
    lwz r3, 0x4(r31)
    lwz r4, 0x8(r31)
    bl fn_80029CF0
    stw r3, 0x4c(r30)
    addi r31, r31, 0xc
    stw r3, 0x54(r30)
lbl_800C52F8:
    lwz r0, 0x24(r1)
    mr r3, r31
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    lwz r28, 0x10(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm seqw* seq_opcode_group_41(_SEQ_T* seq, SREG_T* r, seqw* pc) {
    nofralloc
    stwu r1, -0x50(r1)
    mflr r0
    stw r0, 0x54(r1)
    stmw r25, 0x34(r1)
    mr r26, r3
    mr r25, r4
    mr r29, r5
    bl fn_80066E94
    mr r30, r3
    bl fn_80066EA0
    lwz r0, 0x0(r29)
    mr r31, r3
    extrwi r0, r0, 8, 8
    cmplwi r0, 0xe
    bgt lbl_800C57A4
    lis r3, jumptable_8020FEE8@ha
    slwi r0, r0, 2
    addi r3, r3, jumptable_8020FEE8@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    bl fn_80066C60
    addi r29, r29, 0x4
    b lbl_800C57A4
    addi r3, r29, 0x4
    bl TCGRead
    xoris r3, r3, 0x8000
    lis r0, 0x4330
    stw r3, 0x24(r1)
    cmplwi r31, 0x0
    lfd f1, lbl_80279930(r2)
    addi r29, r29, 0x8
    stw r0, 0x20(r1)
    lfd f0, 0x20(r1)
    fsubs f0, f0, f1
    stfs f0, 0x1c(r30)
    lfs f0, 0x1c(r30)
    beq lbl_800C57A4
    stfs f0, 0x10(r31)
    b lbl_800C57A4
    addi r3, r29, 0x4
    bl TCGRead
    xoris r3, r3, 0x8000
    lis r0, 0x4330
    stw r3, 0x24(r1)
    cmplwi r31, 0x0
    lfd f1, lbl_80279930(r2)
    addi r29, r29, 0x8
    stw r0, 0x20(r1)
    lfd f0, 0x20(r1)
    fsubs f0, f0, f1
    stfs f0, 0x20(r30)
    lfs f0, 0x20(r30)
    beq lbl_800C57A4
    stfs f0, 0x14(r31)
    b lbl_800C57A4
    addi r3, r29, 0x4
    bl TCGRead
    mr r25, r3
    addi r3, r29, 0x8
    bl TCGRead
    xoris r0, r25, 0x8000
    lis r4, 0x4330
    stw r0, 0x24(r1)
    li r0, 0x0
    lfs f2, 0x1c(r30)
    addi r29, r29, 0xc
    stw r4, 0x20(r1)
    lfd f1, lbl_80279930(r2)
    lfd f0, 0x20(r1)
    stfs f2, 0x24(r30)
    fsubs f0, f0, f1
    stfs f0, 0x2c(r30)
    stw r0, 0x44(r30)
    stw r3, 0x48(r30)
    lwz r0, 0x0(r30)
    ori r0, r0, 0x2
    stw r0, 0x0(r30)
    b lbl_800C57A4
    addi r3, r29, 0x4
    bl TCGRead
    mr r25, r3
    addi r3, r29, 0x8
    bl TCGRead
    xoris r0, r25, 0x8000
    lis r4, 0x4330
    stw r0, 0x24(r1)
    li r0, 0x0
    lfs f2, 0x20(r30)
    addi r29, r29, 0xc
    stw r4, 0x20(r1)
    lfd f1, lbl_80279930(r2)
    lfd f0, 0x20(r1)
    stfs f2, 0x28(r30)
    fsubs f0, f0, f1
    stfs f0, 0x30(r30)
    stw r0, 0x4c(r30)
    stw r3, 0x50(r30)
    lwz r0, 0x0(r30)
    ori r0, r0, 0x4
    stw r0, 0x0(r30)
    b lbl_800C57A4
    addi r3, r29, 0x4
    bl TCGRead
    mr r26, r3
    addi r3, r29, 0x8
    bl TCGRead
    mr r25, r3
    addi r3, r29, 0xc
    bl TCGRead
    stb r26, 0x10(r30)
    cmplwi r31, 0x0
    addi r29, r29, 0x10
    stb r25, 0x11(r30)
    stb r3, 0x12(r30)
    lwz r0, 0x10(r30)
    stw r0, 0x14(r1)
    beq lbl_800C57A4
    stw r0, 0x18(r31)
    b lbl_800C57A4
    addi r3, r29, 0x4
    bl TCGRead
    mr r25, r3
    addi r3, r29, 0x8
    bl TCGRead
    mr r26, r3
    addi r3, r29, 0xc
    bl TCGRead
    mr r28, r3
    addi r3, r29, 0x10
    bl TCGRead
    mr r27, r3
    addi r3, r29, 0x14
    bl TCGRead
    stw r25, 0x3c(r30)
    li r0, 0x0
    stw r26, 0x40(r30)
    stw r0, 0x34(r30)
    stw r28, 0x38(r30)
    lbz r0, 0x10(r30)
    stb r0, 0x14(r30)
    lbz r0, 0x11(r30)
    stb r0, 0x15(r30)
    lbz r0, 0x12(r30)
    stb r0, 0x16(r30)
    stb r27, 0x18(r30)
    stb r3, 0x19(r30)
    addi r3, r29, 0x18
    bl TCGRead
    stb r3, 0x1a(r30)
    cmplwi r31, 0x0
    addi r29, r29, 0x1c
    lwz r0, 0x0(r30)
    ori r0, r0, 0x8
    stw r0, 0x0(r30)
    lwz r0, 0x10(r30)
    stw r0, 0x10(r1)
    beq lbl_800C57A4
    stw r0, 0x18(r31)
    b lbl_800C57A4
    mr r3, r26
    mr r4, r25
    mr r6, r29
    addi r5, r1, 0x18
    bl SEQ_RegCMD1
    lwz r4, 0x18(r1)
    mr r29, r3
    lwz r5, lbl_80277A9C(r13)
    lwz r0, 0x0(r4)
    rlwinm r0, r0, 2, 22, 29
    lwzx r4, r5, r0
    cmplwi r4, 0x0
    beq lbl_800C57A4
    lbz r3, 0x6(r4)
    lbz r0, lbl_80277AC0(r13)
    cmpw r3, r0
    bne lbl_800C57A4
    lwz r25, 0x28(r4)
    mr r3, r25
    bl HSD_FogGetColor
    cmplwi r25, 0x0
    stw r3, 0x4(r30)
    beq lbl_800C5600
    lfs f0, 0x10(r25)
    b lbl_800C5604
lbl_800C5600:
    lfs f0, lbl_80279928(r2)
lbl_800C5604:
    cmplwi r25, 0x0
    stfs f0, 0x8(r30)
    beq lbl_800C5618
    lfs f0, 0x14(r25)
    b lbl_800C561C
lbl_800C5618:
    lfs f0, lbl_80279928(r2)
lbl_800C561C:
    stfs f0, 0xc(r30)
    b lbl_800C57A4
    lfs f0, 0x8(r30)
    cmplwi r31, 0x0
    addi r29, r29, 0x4
    stfs f0, 0x1c(r30)
    lfs f0, 0x1c(r30)
    beq lbl_800C57A4
    stfs f0, 0x10(r31)
    b lbl_800C57A4
    lfs f0, 0xc(r30)
    cmplwi r31, 0x0
    addi r29, r29, 0x4
    stfs f0, 0x20(r30)
    lfs f0, 0x20(r30)
    beq lbl_800C57A4
    stfs f0, 0x14(r31)
    b lbl_800C57A4
    addi r3, r29, 0x4
    bl TCGRead
    lfs f0, 0x1c(r30)
    li r0, 0x0
    addi r29, r29, 0x8
    stfs f0, 0x24(r30)
    lfs f0, 0x8(r30)
    stfs f0, 0x2c(r30)
    stw r0, 0x44(r30)
    stw r3, 0x48(r30)
    lwz r0, 0x0(r30)
    ori r0, r0, 0x2
    stw r0, 0x0(r30)
    b lbl_800C57A4
    addi r3, r29, 0x4
    bl TCGRead
    lfs f0, 0x20(r30)
    li r0, 0x0
    addi r29, r29, 0x8
    stfs f0, 0x28(r30)
    lfs f0, 0xc(r30)
    stfs f0, 0x30(r30)
    stw r0, 0x4c(r30)
    stw r3, 0x50(r30)
    lwz r0, 0x0(r30)
    ori r0, r0, 0x4
    stw r0, 0x0(r30)
    b lbl_800C57A4
    lbz r0, 0x4(r30)
    cmplwi r31, 0x0
    addi r29, r29, 0x4
    stb r0, 0x10(r30)
    lbz r0, 0x5(r30)
    stb r0, 0x11(r30)
    lbz r0, 0x6(r30)
    stb r0, 0x12(r30)
    lwz r0, 0x10(r30)
    stw r0, 0xc(r1)
    beq lbl_800C57A4
    stw r0, 0x18(r31)
    b lbl_800C57A4
    addi r3, r29, 0x4
    bl TCGRead
    mr r27, r3
    addi r3, r29, 0x8
    bl TCGRead
    mr r28, r3
    addi r3, r29, 0xc
    bl TCGRead
    stw r27, 0x3c(r30)
    li r0, 0x0
    cmplwi r31, 0x0
    addi r29, r29, 0x10
    stw r28, 0x40(r30)
    stw r3, 0x38(r30)
    stw r0, 0x34(r30)
    lbz r0, 0x4(r30)
    stb r0, 0x18(r30)
    lbz r0, 0x5(r30)
    stb r0, 0x19(r30)
    lbz r0, 0x6(r30)
    stb r0, 0x1a(r30)
    lbz r0, 0x10(r30)
    stb r0, 0x14(r30)
    lbz r0, 0x11(r30)
    stb r0, 0x15(r30)
    lbz r0, 0x12(r30)
    stb r0, 0x16(r30)
    lwz r0, 0x0(r30)
    ori r0, r0, 0x8
    stw r0, 0x0(r30)
    lwz r0, 0x10(r30)
    stw r0, 0x8(r1)
    beq lbl_800C57A4
    stw r0, 0x18(r31)
    b lbl_800C57A4
    addi r3, r29, 0x4
    bl TCGRead
    stw r3, 0x0(r30)
    addi r29, r29, 0x8
lbl_800C57A4:
    mr r3, r29
    lmw r25, 0x34(r1)
    lwz r0, 0x54(r1)
    mtlr r0
    addi r1, r1, 0x50
    blr
}

asm seqw* seq_opcode_group_40(_SEQ_T* seq, SREG_T* r, seqw* pc) {
    nofralloc
    stwu r1, -0x80(r1)
    mflr r0
    stw r0, 0x84(r1)
    stmw r24, 0x60(r1)
    mr r31, r5
    mr r30, r4
    lwz r0, 0x0(r5)
    extrwi r0, r0, 8, 8
    cmplwi r0, 0x24
    bgt lbl_800C5EC4
    lis r5, jumptable_8020FF24@ha
    slwi r0, r0, 2
    addi r5, r5, jumptable_8020FF24@l
    lwzx r0, r5, r0
    mtctr r0
    bctr
    mr r6, r31
    addi r5, r1, 0x54
    bl SEQ_RegCMD1
    lwz r4, 0x54(r1)
    mr r31, r3
    lwz r3, 0x0(r4)
    bl seq_init_options_
    mr r3, r31
    b lbl_800C5EC8
    addi r3, r31, 0x4
    bl TCGRead
    mr r0, r3
    addi r3, r31, 0x8
    mr r24, r0
    bl TCGRead
    mr r0, r3
    addi r3, r31, 0xc
    mr r25, r0
    bl TCGRead
    mr r0, r3
    addi r3, r31, 0x10
    mr r26, r0
    bl TCGRead
    mr r0, r3
    addi r3, r31, 0x14
    mr r27, r0
    bl TCGRead
    mr r0, r3
    addi r3, r31, 0x18
    mr r28, r0
    bl TCGRead
    cmpwi r25, 0xe
    beq lbl_800C5890
    cmpwi r25, 0x10
    beq lbl_800C5890
    cmpwi r25, 0x23
    bne lbl_800C5898
lbl_800C5890:
    lis r6, 0x80
    b lbl_800C589C
lbl_800C5898:
    li r6, 0x0
lbl_800C589C:
    li r0, -0x1
    mr r4, r25
    stw r0, 0x8(r1)
    mr r5, r26
    mr r7, r27
    mr r8, r28
    stw r0, 0xc(r1)
    li r9, -0x1
    li r10, -0x1
    stw r0, 0x10(r1)
    stw r0, 0x14(r1)
    stw r0, 0x18(r1)
    stw r0, 0x1c(r1)
    stw r0, 0x20(r1)
    stw r0, 0x24(r1)
    stw r0, 0x28(r1)
    stw r0, 0x2c(r1)
    stw r0, 0x30(r1)
    stw r0, 0x34(r1)
    stw r0, 0x38(r1)
    stw r3, 0x3c(r1)
    mr r3, r24
    bl fn_80031120
    addi r3, r31, 0x1c
    b lbl_800C5EC8
    addi r3, r31, 0x4
    bl TCGRead
    mr r24, r3
    addi r3, r31, 0x8
    bl TCGRead
    mr r25, r3
    addi r3, r31, 0xc
    bl TCGRead
    mr r26, r3
    addi r3, r31, 0x10
    bl TCGRead
    mr r27, r3
    addi r3, r31, 0x14
    bl TCGRead
    mr r28, r3
    addi r3, r31, 0x18
    bl TCGRead
    mr r0, r3
    addi r3, r31, 0x1c
    mr r29, r0
    bl TCGRead
    li r0, 0x0
    cmpwi r26, 0xe
    stw r0, 0x4c(r1)
    beq lbl_800C5974
    cmpwi r26, 0x10
    beq lbl_800C5974
    cmpwi r26, 0x23
    bne lbl_800C597C
lbl_800C5974:
    lis r10, 0x80
    b lbl_800C5980
lbl_800C597C:
    li r10, 0x0
lbl_800C5980:
    li r0, 0x0
    li r6, 0x80
    stw r0, 0x8(r1)
    addi r0, r1, 0x4c
    mr r4, r24
    mr r5, r25
    stw r6, 0xc(r1)
    mr r6, r26
    mr r7, r27
    mr r8, r28
    stw r0, 0x10(r1)
    mr r9, r29
    stw r3, 0x14(r1)
    li r3, 0x0
    bl fn_8002AB2C
    addi r3, r31, 0x20
    b lbl_800C5EC8
    mr r6, r31
    addi r5, r1, 0x48
    bl SEQ_RegCMD1
    mr r24, r3
    addi r3, r24, 0x1c
    bl TCGRead
    mr r25, r3
    addi r3, r24, 0x18
    bl TCGRead
    mr r26, r3
    addi r3, r24, 0x14
    bl TCGRead
    mr r27, r3
    addi r3, r24, 0x10
    bl TCGRead
    mr r28, r3
    addi r3, r24, 0xc
    bl TCGRead
    mr r31, r3
    addi r3, r24, 0x8
    bl TCGRead
    mr r30, r3
    addi r3, r24, 0x4
    bl TCGRead
    mr r29, r3
    mr r3, r24
    bl TCGRead
    stw r25, 0x8(r1)
    mr r4, r3
    mr r5, r29
    mr r6, r30
    lwz r3, 0x48(r1)
    mr r7, r31
    mr r8, r28
    mr r9, r27
    lwz r3, 0x0(r3)
    mr r10, r26
    bl fn_8009B048
    addi r3, r24, 0x20
    b lbl_800C5EC8
    addi r3, r31, 0x4
    bl TCGRead2
    mr r24, r3
    addi r3, r31, 0x8
    bl TCGRead2
    mr r4, r3
    mr r3, r24
    bl fn_8009B004
    addi r3, r31, 0xc
    b lbl_800C5EC8
    addi r3, r31, 0x4
    bl TCGRead
    mr r24, r3
    addi r3, r31, 0x8
    bl TCGRead
    mr r25, r3
    addi r3, r31, 0xc
    bl TCGRead
    mr r5, r3
    mr r3, r24
    mr r4, r25
    bl fn_8009B020
    addi r3, r31, 0x10
    b lbl_800C5EC8
    addi r3, r31, 0x4
    bl TCGRead
    bl fn_8009AFF8
    addi r3, r31, 0x8
    b lbl_800C5EC8
    addi r3, r31, 0x4
    bl TCGRead
    bl fn_8009AFEC
    addi r3, r31, 0x8
    b lbl_800C5EC8
    addi r3, r31, 0x4
    bl TCGRead
    bl fn_8009AFE0
    addi r3, r31, 0x8
    b lbl_800C5EC8
    addi r3, r31, 0x4
    bl TCGRead
    bl fn_8009AFD4
    addi r3, r31, 0x8
    b lbl_800C5EC8
    addi r3, r31, 0x4
    bl TCGRead
    bl fn_8009AFC8
    addi r3, r31, 0x8
    b lbl_800C5EC8
    addi r3, r31, 0x4
    bl TCGRead
    lis r4, 0x8000
    lwz r25, 0x8(r31)
    subi r0, r4, 0x100
    mr r24, r3
    cmplw r25, r0
    blt lbl_800C5B50
    addis r25, r25, 0x8000
    addi r25, r25, 0x100
lbl_800C5B50:
    bl get_lpCTD
    lwz r4, 0x0(r3)
    slwi r0, r25, 2
    mr r3, r24
    add r4, r4, r0
    bl fn_8009B58C
    addi r3, r31, 0xc
    b lbl_800C5EC8
    addi r3, r31, 0x4
    bl TCGRead
    lis r4, 0x8000
    lwz r25, 0x8(r31)
    subi r0, r4, 0x100
    mr r24, r3
    cmplw r25, r0
    blt lbl_800C5B98
    addis r25, r25, 0x8000
    addi r25, r25, 0x100
lbl_800C5B98:
    bl get_lpCTD
    lwz r4, 0x0(r3)
    slwi r0, r25, 2
    mr r3, r24
    add r4, r4, r0
    bl fn_8009B514
    addi r3, r31, 0xc
    b lbl_800C5EC8
    mr r6, r31
    addi r5, r1, 0x44
    bl SEQ_RegCMD1
    lwz r5, 0x44(r1)
    mr r25, r3
    li r4, 0x0
    lwz r3, 0x0(r5)
    bl fn_80010970
    mr r3, r25
    b lbl_800C5EC8
    li r3, 0x0
    bl fn_80010338
    addi r3, r31, 0x4
    b lbl_800C5EC8
    bl fn_800343F0
    addi r3, r31, 0x4
    b lbl_800C5EC8
    li r3, 0x1
    bl DoNothing_IterLoadedFPK
    addi r3, r31, 0x4
    b lbl_800C5EC8
    bl fn_8009FBD4
    addi r3, r31, 0x4
    b lbl_800C5EC8
    addi r3, r31, 0x4
    bl TCGRead
    mr r29, r3
    addi r3, r31, 0x8
    bl TCGRead
    mr r30, r3
    addi r3, r31, 0xc
    bl TCGRead
    li r0, 0x0
    stb r3, 0x42(r1)
    lis r4, lbl_8024B1C0@ha
    addi r3, r31, 0x10
    stb r29, 0x40(r1)
    addi r4, r4, lbl_8024B1C0@l
    stb r30, 0x41(r1)
    stb r0, 0x43(r1)
    lwz r0, 0x40(r1)
    stw r0, 0x48(r4)
    b lbl_800C5EC8
    addi r3, r31, 0x4
    bl TCGRead
    bl fn_800A0700
    stw r3, 0x54(r30)
    addi r3, r31, 0x8
    b lbl_800C5EC8
    addi r3, r31, 0x4
    bl TCGRead
    bl fn_800A068C
    stw r3, 0x54(r30)
    addi r3, r31, 0x8
    b lbl_800C5EC8
    addi r3, r31, 0x4
    bl TCGRead
    bl fn_800A0688
    addi r3, r31, 0x8
    b lbl_800C5EC8
    addi r3, r31, 0x4
    bl TCGRead
    mr r24, r3
    addi r3, r31, 0x8
    bl TCGRead
    mr r4, r3
    mr r3, r24
    bl fn_800A0684
    addi r3, r31, 0xc
    b lbl_800C5EC8
    bl fn_800DB7A4
    stw r3, 0x4c(r30)
    stw r3, 0x54(r30)
    addi r3, r31, 0x4
    b lbl_800C5EC8
    mr r6, r31
    addi r5, r1, 0x54
    bl SEQ_RegCMD1
    lwz r4, 0x54(r1)
    mr r31, r3
    lwz r3, 0x0(r4)
    bl fn_800DB778
    b lbl_800C5EC4
    mr r6, r31
    addi r5, r1, 0x54
    bl SEQ_RegCMD1
    lwz r4, 0x54(r1)
    mr r31, r3
    lwz r3, 0x0(r4)
    bl fn_800DB754
    stw r3, 0x4c(r30)
    stw r3, 0x54(r30)
    b lbl_800C5EC4
    mr r6, r31
    addi r5, r1, 0x54
    bl SEQ_RegCMD1
    lwz r4, 0x54(r1)
    mr r31, r3
    lwz r3, 0x0(r4)
    bl fn_800DA1A0
    stw r3, 0x4c(r30)
    stw r3, 0x54(r30)
    b lbl_800C5EC4
    bl fn_800DCFCC
    addi r3, r31, 0x4
    b lbl_800C5EC8
    mr r7, r31
    addi r5, r1, 0x54
    addi r6, r1, 0x50
    bl SEQ_RegCMD2
    lwz r4, 0x5c(r30)
    mr r31, r3
    lwz r5, 0x0(r4)
    addi r0, r4, 0x4
    stw r0, 0x5c(r30)
    lwz r3, 0x54(r1)
    lwz r4, 0x50(r1)
    lwz r3, 0x0(r3)
    lwz r4, 0x0(r4)
    bl fn_80099514
    b lbl_800C5EC4
    bl fn_800DB640
    stw r3, 0x4c(r30)
    stw r3, 0x54(r30)
    addi r3, r31, 0x4
    b lbl_800C5EC8
    mr r7, r31
    addi r5, r1, 0x54
    addi r6, r1, 0x50
    bl SEQ_RegCMD2
    lwz r4, 0x50(r1)
    mr r31, r3
    lwz r5, 0x54(r1)
    lwz r4, 0x0(r4)
    lwz r3, 0x0(r5)
    bl fn_800994E8
    stw r3, 0x4c(r30)
    stw r3, 0x54(r30)
    b lbl_800C5EC4
    mr r7, r31
    addi r5, r1, 0x54
    addi r6, r1, 0x50
    bl SEQ_RegCMD2
    lwz r4, 0x5c(r30)
    mr r31, r3
    lwz r5, 0x0(r4)
    addi r0, r4, 0x4
    stw r0, 0x5c(r30)
    lwz r3, 0x54(r1)
    lwz r4, 0x50(r1)
    lwz r3, 0x0(r3)
    lwz r4, 0x0(r4)
    bl fn_800994B0
    b lbl_800C5EC4
    mr r7, r31
    addi r5, r1, 0x54
    addi r6, r1, 0x50
    bl SEQ_RegCMD2
    lwz r4, 0x5c(r30)
    mr r31, r3
    lwz r5, 0x0(r4)
    addi r0, r4, 0x4
    stw r0, 0x5c(r30)
    lwz r3, 0x54(r1)
    lwz r4, 0x50(r1)
    lwz r3, 0x0(r3)
    lwz r4, 0x0(r4)
    bl fn_80099430
    b lbl_800C5EC4
    addi r31, r31, 0x4
    b lbl_800C5EC4
    bl fn_800DA6C4
    stw r3, 0x4c(r30)
    addi r31, r31, 0x4
    stw r3, 0x54(r30)
    b lbl_800C5EC4
    addi r3, r31, 0x4
    bl TCGRead
    bl fn_800A0694
    stw r3, 0x4c(r30)
    stw r3, 0x54(r30)
    addi r3, r31, 0x8
    b lbl_800C5EC8
    lwz r7, 0x5c(r30)
    lwz r3, 0x0(r7)
    lwz r4, 0x4(r7)
    lwz r5, 0x8(r7)
    lwz r6, 0xc(r7)
    lwz r7, 0x10(r7)
    bl fn_80030E48
    lwz r4, 0x5c(r30)
    addi r3, r31, 0x4
    addi r0, r4, 0x14
    stw r0, 0x5c(r30)
    b lbl_800C5EC8
lbl_800C5EC4:
    mr r3, r31
lbl_800C5EC8:
    lmw r24, 0x60(r1)
    lwz r0, 0x84(r1)
    mtlr r0
    addi r1, r1, 0x80
    blr
}
#else
#define RD(n) TCGRead((s32*)(pc + (n)))
s32 TCGRead(s32* p);

void fn_8002B948(void);
void fn_8002B8BC(void);
/* RKO (03/10/26 15:11) — T5.51: callees de 0x42/0x02-0x08 (camera.c, consultas y órdenes sobre las 4 listas de equipo
 * lbl_802261C8; equipo < 0 = todos). Tres enteros (dos o uno en las dos últimas); devuelven entero. */
s32 fn_8002A280(s32 a, s32 b, s32 c);
s32 fn_80029F34(s32 a, s32 b, s32 c);
void fn_8002A6D0(s32 a, s32 b, s32 c);   /* T5.52: camera.c (void) */
void fn_8002A574(s32 a, s32 b, s32 c);   /* T5.52: camera.c (void) */
s32 fn_80029D68(s32 a, s32 b, s32 c);
s32 fn_80029C2C(s32 team);           /* 0/1 según el estado de los personajes del equipo */
s32 fn_80029CF0(s32 team, s32 id);   /* 1 si algún nodo del equipo tiene +0x1C == id */

/* RKO (03/10/26 15:11) — T5.51: grupo 0x42 completo (0x800C5124, 0x1F8 B, jumptable_8020FEC4 de 0x00-0x08), escrito desde
 * el asm: listas de equipo (alta/baja de las 4 listas y consultas). Los operandos van en línea con TCGRead (leídos en
 * orden, p[1]…p[3]), salvo 0x08, que lee p[1]/p[2] crudos; el resultado va a r[0x13] y r[0x15] (en ese orden). */
#define G42_RES(v) do { s32 v_ = (s32)(v); r->r[0x13] = v_; r->r[0x15] = v_; } while (0)

seqw* seq_opcode_group_42(_SEQ_T* seq, SREG_T* r, seqw* pc) {
    s32 a;
    s32 b;
    s32 c;

    (void)seq;
    switch ((SEQ_W(pc) >> 16) & 0xFF) {
    case 0x00: /* 0x800C5170: crear las 4 listas */
        fn_8002B948();
        pc++;
        break;
    case 0x01: /* 0x800C517C: liberarlas */
        fn_8002B8BC();
        pc++;
        break;
    case 0x02: /* 0x800C5188 */
        a = RD(1);
        b = RD(2);
        c = RD(3);
        G42_RES(fn_8002A280(a, b, c));
        pc += 4;
        break;
    case 0x03: /* 0x800C51D4 */
        a = RD(1);
        b = RD(2);
        c = RD(3);
        G42_RES(fn_80029F34(a, b, c));
        pc += 4;
        break;
    case 0x04: /* 0x800C5214: sin resultado */
        a = RD(1);
        b = RD(2);
        c = RD(3);
        fn_8002A6D0(a, b, c);
        pc += 4;
        break;
    case 0x05: /* 0x800C524C: sin resultado */
        a = RD(1);
        b = RD(2);
        c = RD(3);
        fn_8002A574(a, b, c);
        pc += 4;
        break;
    case 0x06: /* 0x800C5284 */
        a = RD(1);
        b = RD(2);
        c = RD(3);
        G42_RES(fn_80029D68(a, b, c));
        pc += 4;
        break;
    case 0x07: /* 0x800C52C4 */
        G42_RES(fn_80029C2C(RD(1)));
        pc += 2;
        break;
    case 0x08: /* 0x800C52E0: palabras crudas, sin TCGRead */
        G42_RES(fn_80029CF0((s32)SEQ_W(pc + 1), (s32)SEQ_W(pc + 2)));
        pc += 3;
        break;
    default: /* > 0x08 (0x800C52F8): el asm devuelve el mismo pc */
        SEQ_CASE_UNIMPL(pc);
    }
    return pc;
}
#undef G42_RES

/* RKO (30/09/26 15:37) — T5.44: grupo 0x41 (0x800C531C, 0x4A0 B, tabla jumptable_8020FEE8 de 0x00-0x0E), escrito desde el
 * asm: niebla del escenario. st = fn_80066E94() (transición de niebla en lbl_80228ED0, 0x58 B: +0 flags 2/4/8 = fundidos
 * de inicio/fin/color que avanza fn_80066C60; +4 color, +8 inicio, +0xC fin guardados; +0x10 color actual; +0x1C inicio,
 * +0x20 fin actuales) y fog = fn_80066EA0() (HSD_Fog actual: +0x10 inicio, +0x14 fin, +0x18 color); las dos llamadas van
 * antes del switch. Sin parches de SCON4 en su rango */
#include "game/gobj.h"
void* fn_80066E94(void);
void* fn_80066EA0(void);
void fn_80066C60(void);
u32 HSD_FogGetColor(void* fog);    /* GXColor por valor en r3 (0xRRGGBBAA); con NULL, el color por defecto */
extern u8 lbl_80277AC0;            /* tipo de objeto HSD de la niebla */
extern const gf32 lbl_80279928;    /* -1.0f */
#define FU32(p, o) (((gu32*)((p) + (o)))->v)
#define FS32(p, o) (((gs32*)((p) + (o)))->v)
#define FF32(p, o) (((gf32*)((p) + (o)))->v)

seqw* seq_opcode_group_41(_SEQ_T* seq, SREG_T* r, seqw* pc) {
    u8* st = (u8*)fn_80066E94();
    u8* fog = (u8*)fn_80066EA0();
    seqw* a;
    s32 v0, v1, v2, v3, v4;
    u32 c;

    switch ((SEQ_W(pc) >> 16) & 0xFF) {
    case 0x00: /* 0x800C5370: avanzar la transición */
        fn_80066C60();
        pc += 1;
        break;
    case 0x01: /* 0x800C537C: inicio = w1 */
        FF32(st, 0x1C) = (f32)RD(1);
        pc += 2;
        if (fog != NULL) FF32(fog, 0x10) = FF32(st, 0x1C);
        break;
    case 0x02: /* 0x800C53BC: fin = w1 */
        FF32(st, 0x20) = (f32)RD(1);
        pc += 2;
        if (fog != NULL) FF32(fog, 0x14) = FF32(st, 0x20);
        break;
    case 0x03: /* 0x800C53FC: fundido del inicio desde el actual hasta w1 en w2 frames */
        v0 = RD(1);
        v1 = RD(2);
        pc += 3;
        FF32(st, 0x24) = FF32(st, 0x1C);
        FF32(st, 0x2C) = (f32)v0;
        FS32(st, 0x44) = 0;
        FS32(st, 0x48) = v1;
        FU32(st, 0x0) |= 2;
        break;
    case 0x04: /* 0x800C5458: ídem con el fin */
        v0 = RD(1);
        v1 = RD(2);
        pc += 3;
        FF32(st, 0x28) = FF32(st, 0x20);
        FF32(st, 0x30) = (f32)v0;
        FS32(st, 0x4C) = 0;
        FS32(st, 0x50) = v1;
        FU32(st, 0x0) |= 4;
        break;
    case 0x05: /* 0x800C54B4: color = (w1, w2, w3) */
        v0 = RD(1);
        v1 = RD(2);
        v2 = RD(3);
        st[0x10] = (u8)v0;
        pc += 4;
        st[0x11] = (u8)v1;
        st[0x12] = (u8)v2;
        c = FU32(st, 0x10);
        if (fog != NULL) FU32(fog, 0x18) = c;
        break;
    case 0x06: /* 0x800C54FC: fundido del color desde el actual hasta (w4, w5, w6); w1 → +0x3C, w2 → +0x40, w3 → +0x38 */
        v0 = RD(1);
        v1 = RD(2);
        v2 = RD(3);
        v3 = RD(4);
        v4 = RD(5);
        FS32(st, 0x3C) = v0;
        FS32(st, 0x40) = v1;
        FS32(st, 0x34) = 0;
        FS32(st, 0x38) = v2;
        st[0x14] = st[0x10];
        st[0x15] = st[0x11];
        st[0x16] = st[0x12];
        st[0x18] = (u8)v3;
        st[0x19] = (u8)v4;
        st[0x1A] = (u8)RD(6);
        pc += 7;
        FU32(st, 0x0) |= 8;
        c = FU32(st, 0x10);
        if (fog != NULL) FU32(fog, 0x18) = c;
        break;
    case 0x07: { /* 0x800C559C: guardar color, inicio y fin de la niebla del primer GObj del gx_link a (si es de niebla) */
        HSD_GObj* g;
        u8* f;

        pc = SEQ_RegCMD1(seq, r, &a, pc);
        g = DP(HSD_GObj, GARR(lbl_80277A9C, SEQ_W(a) & 0xFF));
        if (g != NULL && g->obj_kind == lbl_80277AC0) {
            f = DP(u8, g->hsd_obj);
            FU32(st, 0x4) = HSD_FogGetColor(f);
            FF32(st, 0x8) = f != NULL ? FF32(f, 0x10) : lbl_80279928.v;
            FF32(st, 0xC) = f != NULL ? FF32(f, 0x14) : lbl_80279928.v;
        }
        break;
    }
    case 0x08: /* 0x800C5624: inicio = el guardado */
        FF32(st, 0x1C) = FF32(st, 0x8);
        pc += 1;
        if (fog != NULL) FF32(fog, 0x10) = FF32(st, 0x1C);
        break;
    case 0x09: /* 0x800C5644: fin = el guardado */
        FF32(st, 0x20) = FF32(st, 0xC);
        pc += 1;
        if (fog != NULL) FF32(fog, 0x14) = FF32(st, 0x20);
        break;
    case 0x0A: /* 0x800C5664: fundido del inicio hasta el guardado en w1 frames */
        v0 = RD(1);
        pc += 2;
        FF32(st, 0x24) = FF32(st, 0x1C);
        FF32(st, 0x2C) = FF32(st, 0x8);
        FS32(st, 0x44) = 0;
        FS32(st, 0x48) = v0;
        FU32(st, 0x0) |= 2;
        break;
    case 0x0B: /* 0x800C569C: fundido del fin hasta el guardado en w1 frames */
        v0 = RD(1);
        pc += 2;
        FF32(st, 0x28) = FF32(st, 0x20);
        FF32(st, 0x30) = FF32(st, 0xC);
        FS32(st, 0x4C) = 0;
        FS32(st, 0x50) = v0;
        FU32(st, 0x0) |= 4;
        break;
    case 0x0C: /* 0x800C56D4: color = el guardado */
        st[0x10] = st[0x4];
        pc += 1;
        st[0x11] = st[0x5];
        st[0x12] = st[0x6];
        c = FU32(st, 0x10);
        if (fog != NULL) FU32(fog, 0x18) = c;
        break;
    case 0x0D: /* 0x800C5708: fundido del color desde el actual hasta el guardado (w1-w3 como en 0x06) */
        v0 = RD(1);
        v1 = RD(2);
        v2 = RD(3);
        FS32(st, 0x3C) = v0;
        pc += 4;
        FS32(st, 0x40) = v1;
        FS32(st, 0x38) = v2;
        FS32(st, 0x34) = 0;
        st[0x18] = st[0x4];
        st[0x19] = st[0x5];
        st[0x1A] = st[0x6];
        st[0x14] = st[0x10];
        st[0x15] = st[0x11];
        st[0x16] = st[0x12];
        FU32(st, 0x0) |= 8;
        c = FU32(st, 0x10);
        if (fog != NULL) FU32(fog, 0x18) = c;
        break;
    case 0x0E: /* 0x800C5794: flags de la transición = w1 */
        FS32(st, 0x0) = RD(1);
        pc += 2;
        break;
    default: /* > 0x0E (0x800C57A4): el asm devuelve el mismo pc */
        SEQ_CASE_UNIMPL(pc);
    }
    return pc;
}

void fn_80031120(s32 a, s32 b, s32 c, s32 flags, s32 d, s32 e, s32 m1, s32 m2, s32 s0, s32 s1, s32 s2, s32 s3,
                 s32 s4, s32 s5, s32 s6, s32 s7, s32 s8, s32 s9, s32 s10, s32 s11, s32 s12, s32 f);

struct ChrNode* fn_8002AB2C(s32 team, s32 slot, s32 unk10, s32 chr, s32 unk20, s32 unk124, s32 hp, u32 flags,
                            u32 flags154, s32 unk980, s32* cnt, s32 unkC); /* = chr_obj.c */
void fn_8009B048(s32 x, s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 h);
void fn_8009B004(s32 a, s32 b);
void fn_8009B020(s32 a, s32 b, s32 c);
void fn_8009AFF8(s32 a);
void fn_8009AFEC(s32 a);
void fn_8009AFE0(s32 a);
void fn_8009AFD4(s32 a);
void fn_8009AFC8(s32 a);
void fn_8009B58C(s32 a, void* var);
void fn_8009B514(s32 a, void* var);
/* RKO (30/09/26 16:00) — T5.44: firmas del resto del grupo 0x40, deducidas del asm de cada función (solo
 * seq_init_options_ tenía prototipo, en m_game.c). Las listas y objetos que vienen de registros del script son
 * direcciones de consola: se pasan con DP() y se devuelven con GADDR(). */
void seq_init_options_(int x);                          /* seq_init del script de opciones x (0-4) */
void fn_800343F0(void);                                 /* recuento por equipo de los 4 jugadores de GameCfg */
void fn_8009FBD4(void);                                 /* GameCfg.sceneWork (0x170 B) + tarea fn_8009FB00 */
s32 fn_800A0700(s32 a);                                 /* devuelve 0 */
s32 fn_800A068C(s32 a);                                 /* devuelve 0 */
void fn_800A0688(s32 a);                                /* vacía */
void fn_800A0684(s32 a, s32 b);                         /* vacía */
s32 fn_800A0694(s32 i);                                 /* mín(u16 de lbl_80224B58+0x1398+0xE·i / 3 + 1, [tex 0x3B]) */
void* fn_800DB7A4(void);                                /* lista (0x1E8 B, F_LoadMalloc) de desbloqueos, fin -1 */
void* fn_800DA6C4(void);                                /* ídem con otra selección de desbloqueos */
void fn_800DB778(void* list);                           /* libera la lista (SLIB_M_Free) */
s32 fn_800DB754(void* list);                            /* nº de entradas de la lista hasta el -1 */
s32 fn_800DA1A0(u8 i);                                  /* palabra 0 de la entrada i (8 B) de lbl_8021166C */
void fn_800DCFCC(void);                                 /* fn_8009FBD4 + seq_init(lbl_80202694, 3, 0) */
s32 fn_800DB640(void);                                  /* 1 si las 7 comprobaciones de desbloqueo están completas */
void fn_80099514(void* obj, u32 id, s32 n);             /* fade2.c: textura id (tex:8|img:8|sub:16) → nodo n de +0x34 */
u32 fn_800994E8(void* obj, s32 n);                      /* fade2.c: lee [[nodo n de obj+0x34]+0x58] */
void fn_800994B0(void* obj, s32 n, u32 v);              /* fade2.c: escribe v en [[nodo n]+0x58] */
void fn_80099430(void* obj, u32 id, s32 n);             /* fade2.c: como fn_80099514 sobre obj+0x110 (tex + obj+4) */
void fn_80030E48(s32 a, s32 b, s32 c, s32 d, s32 e);    /* precarga de los ficheros de un personaje (FDB/FTSK) */

#define TYPE_FLAG(t) (((t) == 0xE || (t) == 0x10 || (t) == 0x23) ? 0x800000 : 0)
/* dirección de la variable del script de la palabra n (id 0x7FFFFF00+i → &var[i]) */
static void* var_addr(seqw* pc, int n) {
    u32 w = SEQ_W(pc + n);
    if (w >= 0x7FFFFF00u) {
        w -= 0x7FFFFF00u;
    }
    return (u8*)DP(u32, get_lpCTD()->tex) + w * 4u;
}

/* RKO (30/09/26 16:00) — T5.44: grupo 0x40 completo (0x800C57BC, 0x720 B, tabla jumptable_8020FF24 de 0x00-0x24),
 * escrito desde el asm; los casos 0x01-0x0E, 0x10 y 0x12 ya estaban y se han revisado contra él. Resultado de las
 * funciones: r[0x13] y r[0x15] (RES), salvo 0x13/0x14, que solo escriben r[0x15]. La pila del hilo es r[ST_SP]. */
#define RES(v) do { s32 v_ = (s32)(v); r->r[0x13] = v_; r->r[0x15] = v_; } while (0)

seqw* seq_opcode_group_40(_SEQ_T* seq, SREG_T* r, seqw* pc) {
    seqw* a;
    seqw* b;
    s32 v[8];
    s32 out;
    s32 cr;
    s32 cg;
    s32 cb;

    switch ((SEQ_W(pc) >> 16) & 0xFF) {
    case 0x00: /* 0x800C57FC: script de opciones a (seq_init_options_) */
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        seq_init_options_(SEQ_W(a));
        break;
    case 0x01: /* 0x800C5820: precargar los .fpk de la partida (fn_80031120; tipos 0xE, 0x10, 0x23: flag 0x800000) */
        v[0] = RD(1);
        v[1] = RD(2);
        v[2] = RD(3);
        v[3] = RD(4);
        v[4] = RD(5);
        v[5] = RD(6);
        fn_80031120(v[0], v[1], v[2], (v[1] == 0xE || v[1] == 0x10 || v[1] == 0x23) ? 0x800000 : 0, v[3], v[4], -1, -1,
                    -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, v[5]);
        pc += 7;
        break;
    case 0x02: /* 0x800C5900: crear objeto (fn_8002AB2C, 7 valores) */
        v[0] = RD(1);
        v[1] = RD(2);
        v[2] = RD(3);
        v[3] = RD(4);
        v[4] = RD(5);
        v[5] = RD(6);
        v[6] = RD(7);
        out = 0;
        fn_8002AB2C(0, v[0], v[1], v[2], v[3], v[4], v[5], TYPE_FLAG(v[2]), 0, 0x80, &out, v[6]);
        pc += 8;
        break;
    case 0x03: /* 0x800C59C4: fn_8009B048(a, 8 valores; se leen de w7 a w0 del pc que deja RegCMD1) */
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        v[7] = RD(7);
        v[6] = RD(6);
        v[5] = RD(5);
        v[4] = RD(4);
        v[3] = RD(3);
        v[2] = RD(2);
        v[1] = RD(1);
        v[0] = RD(0);
        fn_8009B048(SEQ_W(a), v[0], v[1], v[2], v[3], v[4], v[5], v[6], v[7]);
        pc += 8;
        break;
    case 0x04: /* 0x800C5A64: fn_8009B004 (operandos con TCGRead2) */
        v[0] = TCGRead2((s32*)(pc + 1));
        fn_8009B004(v[0], TCGRead2((s32*)(pc + 2)));
        pc += 3;
        break;
    case 0x05: /* 0x800C5A8C */
        v[0] = RD(1);
        v[1] = RD(2);
        fn_8009B020(v[0], v[1], RD(3));
        pc += 4;
        break;
    case 0x06: fn_8009AFF8(RD(1)); pc += 2; break; /* 0x800C5AC4 */
    case 0x07: fn_8009AFEC(RD(1)); pc += 2; break; /* 0x800C5AD8 */
    case 0x08: fn_8009AFE0(RD(1)); pc += 2; break; /* 0x800C5AEC */
    case 0x09: fn_8009AFD4(RD(1)); pc += 2; break; /* 0x800C5B00 */
    case 0x0A: fn_8009AFC8(RD(1)); pc += 2; break; /* 0x800C5B14 */
    case 0x0B: /* 0x800C5B28: w1 y la variable del script de w2 (palabra sin TCGRead) */
        v[0] = RD(1);
        fn_8009B58C(v[0], var_addr(pc, 2));
        pc += 3;
        break;
    case 0x0C: /* 0x800C5B70: ídem con fn_8009B514 */
        v[0] = RD(1);
        fn_8009B514(v[0], var_addr(pc, 2));
        pc += 3;
        break;
    case 0x0D: /* 0x800C5BB8: purgar la FDB */
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        fn_80010970(SEQ_W(a), 0);
        break;
    case 0x0E: /* 0x800C5BE0: compactar la FDB */
        fn_80010338(); /* el original le pasa un 0 que no usa */
        pc++;
        break;
    case 0x0F: /* 0x800C5BF0: recuento de equipos (fn_800343F0) */
        fn_800343F0();
        pc++;
        break;
    case 0x10: /* 0x800C5BFC */
        DoNothing_IterLoadedFPK(1);
        pc++;
        break;
    case 0x11: /* 0x800C5C0C: trabajo y tarea de la escena (fn_8009FBD4) */
        fn_8009FBD4();
        pc++;
        break;
    case 0x12: /* 0x800C5C18: color de fondo (r, g, b); el asm lo monta en pila y escribe la palabra RGBA entera */
        cr = RD(1);
        cg = RD(2);
        cb = RD(3);
        lbl_8024B1C0[0x48] = cr;
        lbl_8024B1C0[0x49] = cg;
        lbl_8024B1C0[0x4A] = cb;
        lbl_8024B1C0[0x4B] = 0;
        pc += 4;
        break;
    case 0x13: /* 0x800C5C64: r[0x15] = fn_800A0700(w1) (solo r[0x15]) */
        r->r[0x15] = fn_800A0700(RD(1));
        pc += 2;
        break;
    case 0x14: /* 0x800C5C7C: r[0x15] = fn_800A068C(w1) (solo r[0x15]) */
        r->r[0x15] = fn_800A068C(RD(1));
        pc += 2;
        break;
    case 0x15: /* 0x800C5C94 */
        fn_800A0688(RD(1));
        pc += 2;
        break;
    case 0x16: /* 0x800C5CA8 */
        v[0] = RD(1);
        fn_800A0684(v[0], RD(2));
        pc += 3;
        break;
    case 0x17: /* 0x800C5CD0: crear la lista de desbloqueos (fn_800DB7A4) → resultado */
        RES(GADDR(fn_800DB7A4()));
        pc++;
        break;
    case 0x18: /* 0x800C5CE4: liberar la lista a */
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        fn_800DB778(DP(void, SEQ_W(a)));
        break;
    case 0x19: /* 0x800C5D04: entradas de la lista a → resultado */
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        RES(fn_800DB754(DP(void, SEQ_W(a))));
        break;
    case 0x1A: /* 0x800C5D2C: lbl_8021166C[a] → resultado */
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        RES(fn_800DA1A0(SEQ_W(a)));
        break;
    case 0x1B: /* 0x800C5D54 */
        fn_800DCFCC();
        pc++;
        break;
    case 0x1C: /* 0x800C5D60: fn_80099514(a, b, pop); el pop va antes de leer a y b, como en el asm */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        v[0] = SEQ_W(DP(seqw, r->r[ST_SP]));
        r->r[ST_SP] += 4;
        fn_80099514(DP(void, SEQ_W(a)), SEQ_W(b), v[0]);
        break;
    case 0x1D: /* 0x800C5D9C: ¿todo desbloqueado? (fn_800DB640) → resultado */
        RES(fn_800DB640());
        pc++;
        break;
    case 0x1E: /* 0x800C5DB0: fn_800994E8(a, b) → resultado */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        RES(fn_800994E8(DP(void, SEQ_W(a)), SEQ_W(b)));
        break;
    case 0x1F: /* 0x800C5DE4: fn_800994B0(a, b, pop) */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        v[0] = SEQ_W(DP(seqw, r->r[ST_SP]));
        r->r[ST_SP] += 4;
        fn_800994B0(DP(void, SEQ_W(a)), SEQ_W(b), v[0]);
        break;
    case 0x20: /* 0x800C5E20: fn_80099430(a, b, pop) */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        v[0] = SEQ_W(DP(seqw, r->r[ST_SP]));
        r->r[ST_SP] += 4;
        fn_80099430(DP(void, SEQ_W(a)), SEQ_W(b), v[0]);
        break;
    case 0x21: /* 0x800C5E5C: nada */
        pc++;
        break;
    case 0x22: /* 0x800C5E64: crear la otra lista de desbloqueos (fn_800DA6C4) → resultado */
        RES(GADDR(fn_800DA6C4()));
        pc++;
        break;
    case 0x23: /* 0x800C5E78: fn_800A0694(w1) → resultado */
        RES(fn_800A0694(RD(1)));
        pc += 2;
        break;
    case 0x24: { /* 0x800C5E94: fn_80030E48 con 5 palabras de la pila (sp[0] primero); después sp += 0x14 */
        gu32* top = DP(gu32, r->r[ST_SP]);

        fn_80030E48(top[0].v, top[1].v, top[2].v, top[3].v, top[4].v);
        r->r[ST_SP] += 0x14;
        pc++;
        break;
    }
    default: /* > 0x24 (0x800C5EC4): el asm devuelve el mismo pc */
        SEQ_CASE_UNIMPL(pc);
    }
    return pc;
}
#endif
EXTERN_C_END
