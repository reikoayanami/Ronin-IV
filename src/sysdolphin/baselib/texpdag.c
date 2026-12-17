/* RKO (02/10/26 17:47) — T5.48: sysdolphin/baselib/texpdag.c (0x801D2334-0x801D336C, G4NJDA; decomp propio desde el asm de GNT4 — KAR no se copia): DAG de las expresiones TEV de HSD (assign_reg, order_dag, CalcDistance, HSD_TExpMakeDag y HSD_TExpSchedule: grafo de dependencias, distancias y orden de las etapas). En el DOL, su asm original; en el port, C. */
#include "guest/gmem.h"
#include "game/cxx.h"

EXTERN_C_BEGIN
EXTERN_C_END

#if defined(__MWERKS__)
void HSD_TExpGetType();
void __assert();
void _restgpr_20();
void _restgpr_22();
void _restgpr_24();
void _savegpr_20();
void _savegpr_22();
void _savegpr_24();
extern u8 lbl_8021B638[];
extern u8 lbl_80276F58[8];
extern u8 lbl_8027C570[4];
extern u8 lbl_8027C574[4];
void memset();
void assign_reg();
void order_dag();
void CalcDistance();
void HSD_TExpMakeDag();
void HSD_TExpSchedule();

asm void assign_reg() {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    stw r0, 0x34(r1)
    addi r11, r1, 0x30
    bl _savegpr_24
    lwz r4, lbl_8027C570(r2)
    subi r28, r3, 0x1
    lwz r3, lbl_8027C574(r2)
    slwi r0, r28, 2
    stw r4, 0xc(r1)
    mr r24, r5
    add r29, r6, r0
    li r26, 0x4
    stw r3, 0x8(r1)
    li r25, 0x4
    b lbl_801D24B8
lbl_801D2374:
    lwz r0, 0x0(r29)
    li r27, 0x0
    mulli r31, r0, 0x28
    lwzx r30, r24, r31
lbl_801D2384:
    lwz r3, 0x28(r30)
    bl HSD_TExpGetType
    cmpwi r3, 0x1
    bne lbl_801D23D4
    lbz r0, 0x25(r30)
    cmplwi r0, 0x1
    bne lbl_801D23BC
    lwz r3, 0x28(r30)
    addi r4, r1, 0xc
    lbz r5, 0xc(r3)
    lbzx r3, r4, r5
    subi r0, r3, 0x1
    stbx r0, r4, r5
    b lbl_801D23D4
lbl_801D23BC:
    lwz r3, 0x28(r30)
    addi r4, r1, 0x8
    lbz r5, 0x18(r3)
    lbzx r3, r4, r5
    subi r0, r3, 0x1
    stbx r0, r4, r5
lbl_801D23D4:
    lwz r3, 0x48(r30)
    bl HSD_TExpGetType
    cmpwi r3, 0x1
    bne lbl_801D23FC
    lwz r3, 0x48(r30)
    addi r4, r1, 0x8
    lbz r5, 0x18(r3)
    lbzx r3, r4, r5
    subi r0, r3, 0x1
    stbx r0, r4, r5
lbl_801D23FC:
    addi r27, r27, 0x1
    addi r30, r30, 0x8
    cmpwi r27, 0x4
    blt lbl_801D2384
    lwzx r6, r24, r31
    lwz r4, 0x8(r6)
    cmpwi r4, 0x0
    ble lbl_801D2460
    li r0, 0x4
    addi r3, r1, 0xf
    li r5, 0x3
    mtctr r0
lbl_801D242C:
    lbz r0, 0x0(r3)
    cmplwi r0, 0x0
    bne lbl_801D2454
    addi r3, r1, 0xc
    cmpw r26, r5
    stbx r4, r3, r5
    stb r5, 0xc(r6)
    ble lbl_801D2460
    mr r26, r5
    b lbl_801D2460
lbl_801D2454:
    subi r3, r3, 0x1
    subi r5, r5, 0x1
    bdnz lbl_801D242C
lbl_801D2460:
    lwz r4, 0x14(r6)
    cmpwi r4, 0x0
    ble lbl_801D24B0
    li r0, 0x4
    addi r3, r1, 0xb
    li r5, 0x3
    mtctr r0
lbl_801D247C:
    lbz r0, 0x0(r3)
    cmplwi r0, 0x0
    bne lbl_801D24A4
    addi r3, r1, 0x8
    cmpw r25, r5
    stbx r4, r3, r5
    stb r5, 0x18(r6)
    ble lbl_801D24B0
    mr r25, r5
    b lbl_801D24B0
lbl_801D24A4:
    subi r3, r3, 0x1
    subi r5, r5, 0x1
    bdnz lbl_801D247C
lbl_801D24B0:
    subi r29, r29, 0x4
    subi r28, r28, 0x1
lbl_801D24B8:
    cmpwi r28, 0x0
    bge lbl_801D2374
    subfic r3, r26, 0x4
    subfic r0, r25, 0x4
    add r3, r3, r0
    addi r11, r1, 0x30
    bl _restgpr_24
    lwz r0, 0x34(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}

asm void order_dag() {
    nofralloc
    stwu r1, -0x50(r1)
    mflr r0
    stw r0, 0x54(r1)
    addi r11, r1, 0x50
    bl _savegpr_20
    li r21, 0x1
    mr r22, r3
    slw r27, r21, r8
    addi r26, r7, 0x1
    nor r12, r27, r27
    lwz r29, 0x58(r1)
    cmpw r26, r22
    clrlwi r11, r8, 24
    slwi r0, r7, 2
    lwz r30, 0x5c(r1)
    stwx r11, r29, r0
    mr r23, r4
    lwz r31, 0x60(r1)
    mr r24, r5
    mr r25, r6
    or r27, r9, r27
    and r28, r10, r12
    bne lbl_801D2614
    mr r5, r25
    mr r6, r29
    bl assign_reg
    lwz r0, 0x0(r30)
    cmpw r3, r0
    bge lbl_801D2704
    cmpwi r22, 0x0
    stw r3, 0x0(r30)
    li r6, 0x0
    ble lbl_801D2704
    cmpwi r22, 0x8
    subi r3, r22, 0x8
    ble lbl_801D25E0
    addi r0, r3, 0x7
    mr r4, r29
    srwi r0, r0, 3
    mr r5, r31
    mtctr r0
    cmpwi r3, 0x0
    ble lbl_801D25E0
lbl_801D2590:
    lwz r0, 0x0(r4)
    addi r6, r6, 0x8
    stw r0, 0x0(r5)
    lwz r0, 0x4(r4)
    stw r0, 0x4(r5)
    lwz r0, 0x8(r4)
    stw r0, 0x8(r5)
    lwz r0, 0xc(r4)
    stw r0, 0xc(r5)
    lwz r0, 0x10(r4)
    stw r0, 0x10(r5)
    lwz r0, 0x14(r4)
    stw r0, 0x14(r5)
    lwz r0, 0x18(r4)
    stw r0, 0x18(r5)
    lwz r0, 0x1c(r4)
    addi r4, r4, 0x20
    stw r0, 0x1c(r5)
    addi r5, r5, 0x20
    bdnz lbl_801D2590
lbl_801D25E0:
    slwi r4, r6, 2
    subf r0, r6, r22
    add r3, r29, r4
    add r4, r31, r4
    mtctr r0
    cmpw r6, r22
    bge lbl_801D2704
lbl_801D25FC:
    lwz r0, 0x0(r3)
    addi r3, r3, 0x4
    stw r0, 0x0(r4)
    addi r4, r4, 0x4
    bdnz lbl_801D25FC
    b lbl_801D2704
lbl_801D2614:
    slwi r0, r8, 2
    mr r3, r24
    lwzx r4, r23, r0
    li r7, 0x0
    li r5, 0x0
    or r6, r28, r4
    mtctr r22
    cmpwi r22, 0x0
    ble lbl_801D2658
lbl_801D2638:
    slw r0, r21, r5
    and. r0, r6, r0
    beq lbl_801D264C
    lwz r0, 0x0(r3)
    or r7, r7, r0
lbl_801D264C:
    addi r3, r3, 0x4
    addi r5, r5, 0x1
    bdnz lbl_801D2638
lbl_801D2658:
    mulli r0, r8, 0x28
    andc r28, r6, r7
    add r8, r25, r0
    lbz r0, 0x5(r8)
    cmplwi r0, 0x1
    bne lbl_801D26B0
    and. r0, r28, r4
    beq lbl_801D26B0
    stw r29, 0x8(r1)
    mr r3, r22
    mr r4, r23
    mr r5, r24
    stw r30, 0xc(r1)
    mr r6, r25
    mr r7, r26
    mr r9, r27
    stw r31, 0x10(r1)
    mr r10, r28
    lwz r8, 0x8(r8)
    lbz r8, 0x4(r8)
    bl order_dag
    b lbl_801D2704
lbl_801D26B0:
    li r20, 0x0
    li r21, 0x1
    b lbl_801D26FC
lbl_801D26BC:
    slw r0, r21, r20
    and. r0, r28, r0
    beq lbl_801D26F8
    stw r29, 0x8(r1)
    mr r3, r22
    mr r4, r23
    mr r5, r24
    stw r30, 0xc(r1)
    mr r6, r25
    mr r7, r26
    mr r8, r20
    stw r31, 0x10(r1)
    mr r9, r27
    mr r10, r28
    bl order_dag
lbl_801D26F8:
    addi r20, r20, 0x1
lbl_801D26FC:
    cmpw r20, r22
    blt lbl_801D26BC
lbl_801D2704:
    addi r11, r1, 0x50
    bl _restgpr_20
    lwz r0, 0x54(r1)
    mtlr r0
    addi r1, r1, 0x50
    blr
}

asm void CalcDistance() {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    stw r0, 0x34(r1)
    addi r11, r1, 0x30
    bl _savegpr_22
    mr. r26, r6
    mr r25, r4
    mr r24, r3
    mr r27, r7
    li r4, 0x0
    mtctr r26
    ble lbl_801D2B3C
lbl_801D274C:
    lwz r0, 0x0(r3)
    cmplw r0, r5
    bne lbl_801D2B30
    slwi r3, r4, 2
    lwzx r0, r25, r3
    cmpw r0, r27
    bge lbl_801D2B3C
    stwx r27, r25, r3
    mr r29, r5
    li r28, 0x0
lbl_801D2774:
    lbz r0, 0x24(r29)
    cmplwi r0, 0x1
    bne lbl_801D2948
    mr r3, r24
    lwz r30, 0x28(r29)
    li r4, 0x0
    mtctr r26
    cmpwi r26, 0x0
    ble lbl_801D2948
lbl_801D2798:
    lwz r0, 0x0(r3)
    cmplw r0, r30
    bne lbl_801D293C
    slwi r4, r4, 2
    addi r0, r27, 0x1
    lwzx r3, r25, r4
    cmpw r3, r0
    bge lbl_801D2948
    stwx r0, r25, r4
    li r31, 0x0
lbl_801D27C0:
    lbz r0, 0x24(r30)
    cmplwi r0, 0x1
    bne lbl_801D2874
    mr r3, r24
    lwz r22, 0x28(r30)
    li r4, 0x0
    mtctr r26
    cmpwi r26, 0x0
    ble lbl_801D2874
lbl_801D27E4:
    lwz r0, 0x0(r3)
    cmplw r0, r22
    bne lbl_801D2868
    slwi r4, r4, 2
    addi r0, r27, 0x2
    lwzx r3, r25, r4
    cmpw r3, r0
    bge lbl_801D2874
    stwx r0, r25, r4
    li r23, 0x0
lbl_801D280C:
    lbz r0, 0x24(r22)
    cmplwi r0, 0x1
    bne lbl_801D2830
    lwz r5, 0x28(r22)
    mr r3, r24
    mr r4, r25
    mr r6, r26
    addi r7, r27, 0x3
    bl CalcDistance
lbl_801D2830:
    lbz r0, 0x44(r22)
    cmplwi r0, 0x1
    bne lbl_801D2854
    lwz r5, 0x48(r22)
    mr r3, r24
    mr r4, r25
    mr r6, r26
    addi r7, r27, 0x3
    bl CalcDistance
lbl_801D2854:
    addi r23, r23, 0x1
    addi r22, r22, 0x8
    cmpwi r23, 0x4
    blt lbl_801D280C
    b lbl_801D2874
lbl_801D2868:
    addi r3, r3, 0x4
    addi r4, r4, 0x1
    bdnz lbl_801D27E4
lbl_801D2874:
    lbz r0, 0x44(r30)
    cmplwi r0, 0x1
    bne lbl_801D2928
    mr r3, r24
    lwz r22, 0x48(r30)
    li r4, 0x0
    mtctr r26
    cmpwi r26, 0x0
    ble lbl_801D2928
lbl_801D2898:
    lwz r0, 0x0(r3)
    cmplw r0, r22
    bne lbl_801D291C
    slwi r4, r4, 2
    addi r0, r27, 0x2
    lwzx r3, r25, r4
    cmpw r3, r0
    bge lbl_801D2928
    stwx r0, r25, r4
    li r23, 0x0
lbl_801D28C0:
    lbz r0, 0x24(r22)
    cmplwi r0, 0x1
    bne lbl_801D28E4
    lwz r5, 0x28(r22)
    mr r3, r24
    mr r4, r25
    mr r6, r26
    addi r7, r27, 0x3
    bl CalcDistance
lbl_801D28E4:
    lbz r0, 0x44(r22)
    cmplwi r0, 0x1
    bne lbl_801D2908
    lwz r5, 0x48(r22)
    mr r3, r24
    mr r4, r25
    mr r6, r26
    addi r7, r27, 0x3
    bl CalcDistance
lbl_801D2908:
    addi r23, r23, 0x1
    addi r22, r22, 0x8
    cmpwi r23, 0x4
    blt lbl_801D28C0
    b lbl_801D2928
lbl_801D291C:
    addi r3, r3, 0x4
    addi r4, r4, 0x1
    bdnz lbl_801D2898
lbl_801D2928:
    addi r31, r31, 0x1
    addi r30, r30, 0x8
    cmpwi r31, 0x4
    blt lbl_801D27C0
    b lbl_801D2948
lbl_801D293C:
    addi r3, r3, 0x4
    addi r4, r4, 0x1
    bdnz lbl_801D2798
lbl_801D2948:
    lbz r0, 0x44(r29)
    cmplwi r0, 0x1
    bne lbl_801D2B1C
    mr r3, r24
    lwz r30, 0x48(r29)
    li r4, 0x0
    mtctr r26
    cmpwi r26, 0x0
    ble lbl_801D2B1C
lbl_801D296C:
    lwz r0, 0x0(r3)
    cmplw r0, r30
    bne lbl_801D2B10
    slwi r4, r4, 2
    addi r0, r27, 0x1
    lwzx r3, r25, r4
    cmpw r3, r0
    bge lbl_801D2B1C
    stwx r0, r25, r4
    li r31, 0x0
lbl_801D2994:
    lbz r0, 0x24(r30)
    cmplwi r0, 0x1
    bne lbl_801D2A48
    mr r3, r24
    lwz r22, 0x28(r30)
    li r4, 0x0
    mtctr r26
    cmpwi r26, 0x0
    ble lbl_801D2A48
lbl_801D29B8:
    lwz r0, 0x0(r3)
    cmplw r0, r22
    bne lbl_801D2A3C
    slwi r4, r4, 2
    addi r0, r27, 0x2
    lwzx r3, r25, r4
    cmpw r3, r0
    bge lbl_801D2A48
    stwx r0, r25, r4
    li r23, 0x0
lbl_801D29E0:
    lbz r0, 0x24(r22)
    cmplwi r0, 0x1
    bne lbl_801D2A04
    lwz r5, 0x28(r22)
    mr r3, r24
    mr r4, r25
    mr r6, r26
    addi r7, r27, 0x3
    bl CalcDistance
lbl_801D2A04:
    lbz r0, 0x44(r22)
    cmplwi r0, 0x1
    bne lbl_801D2A28
    lwz r5, 0x48(r22)
    mr r3, r24
    mr r4, r25
    mr r6, r26
    addi r7, r27, 0x3
    bl CalcDistance
lbl_801D2A28:
    addi r23, r23, 0x1
    addi r22, r22, 0x8
    cmpwi r23, 0x4
    blt lbl_801D29E0
    b lbl_801D2A48
lbl_801D2A3C:
    addi r3, r3, 0x4
    addi r4, r4, 0x1
    bdnz lbl_801D29B8
lbl_801D2A48:
    lbz r0, 0x44(r30)
    cmplwi r0, 0x1
    bne lbl_801D2AFC
    mr r3, r24
    lwz r22, 0x48(r30)
    li r4, 0x0
    mtctr r26
    cmpwi r26, 0x0
    ble lbl_801D2AFC
lbl_801D2A6C:
    lwz r0, 0x0(r3)
    cmplw r0, r22
    bne lbl_801D2AF0
    slwi r4, r4, 2
    addi r0, r27, 0x2
    lwzx r3, r25, r4
    cmpw r3, r0
    bge lbl_801D2AFC
    stwx r0, r25, r4
    li r23, 0x0
lbl_801D2A94:
    lbz r0, 0x24(r22)
    cmplwi r0, 0x1
    bne lbl_801D2AB8
    lwz r5, 0x28(r22)
    mr r3, r24
    mr r4, r25
    mr r6, r26
    addi r7, r27, 0x3
    bl CalcDistance
lbl_801D2AB8:
    lbz r0, 0x44(r22)
    cmplwi r0, 0x1
    bne lbl_801D2ADC
    lwz r5, 0x48(r22)
    mr r3, r24
    mr r4, r25
    mr r6, r26
    addi r7, r27, 0x3
    bl CalcDistance
lbl_801D2ADC:
    addi r23, r23, 0x1
    addi r22, r22, 0x8
    cmpwi r23, 0x4
    blt lbl_801D2A94
    b lbl_801D2AFC
lbl_801D2AF0:
    addi r3, r3, 0x4
    addi r4, r4, 0x1
    bdnz lbl_801D2A6C
lbl_801D2AFC:
    addi r31, r31, 0x1
    addi r30, r30, 0x8
    cmpwi r31, 0x4
    blt lbl_801D2994
    b lbl_801D2B1C
lbl_801D2B10:
    addi r3, r3, 0x4
    addi r4, r4, 0x1
    bdnz lbl_801D296C
lbl_801D2B1C:
    addi r28, r28, 0x1
    addi r29, r29, 0x8
    cmpwi r28, 0x4
    blt lbl_801D2774
    b lbl_801D2B3C
lbl_801D2B30:
    addi r3, r3, 0x4
    addi r4, r4, 0x1
    bdnz lbl_801D274C
lbl_801D2B3C:
    addi r11, r1, 0x30
    bl _restgpr_22
    lwz r0, 0x34(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}

asm void HSD_TExpMakeDag() {
    nofralloc
    stwu r1, -0x130(r1)
    mflr r0
    stw r0, 0x134(r1)
    addi r11, r1, 0x130
    bl _savegpr_22
    lis r5, lbl_8021B638@ha
    mr r22, r3
    mr r31, r4
    addi r30, r5, lbl_8021B638@l
    bl HSD_TExpGetType
    cmpwi r3, 0x1
    beq lbl_801D2B94
    addi r3, r30, 0x0
    addi r5, r30, 0xc
    li r4, 0xee
    bl __assert
lbl_801D2B94:
    li r25, 0x0
    addi r27, r1, 0x88
    slwi r0, r25, 2
    li r26, 0x0
    stwx r22, r27, r0
    mr r29, r27
    li r25, 0x1
    b lbl_801D2CC0
lbl_801D2BB4:
    cmpwi r26, 0x20
    blt lbl_801D2BCC
    addi r3, r30, 0x0
    addi r5, r30, 0x30
    li r4, 0xf6
    bl __assert
lbl_801D2BCC:
    lwz r9, 0x0(r29)
    slwi r3, r25, 2
    li r7, 0x0
    mr r6, r9
lbl_801D2BDC:
    lbz r0, 0x24(r6)
    cmplwi r0, 0x1
    bne lbl_801D2C34
    mr r5, r27
    li r8, 0x0
    mtctr r25
    cmpwi r25, 0x0
    ble lbl_801D2C18
lbl_801D2BFC:
    lwz r4, 0x0(r5)
    lwz r0, 0x28(r6)
    cmplw r4, r0
    beq lbl_801D2C18
    addi r5, r5, 0x4
    addi r8, r8, 0x1
    bdnz lbl_801D2BFC
lbl_801D2C18:
    cmpw r8, r25
    blt lbl_801D2C34
    lwz r0, 0x28(r6)
    addi r4, r1, 0x88
    addi r25, r25, 0x1
    stwx r0, r4, r3
    addi r3, r3, 0x4
lbl_801D2C34:
    addi r7, r7, 0x1
    addi r6, r6, 0x8
    cmpwi r7, 0x4
    blt lbl_801D2BDC
    mr r6, r9
    slwi r3, r25, 2
    li r7, 0x0
lbl_801D2C50:
    lbz r0, 0x44(r6)
    cmplwi r0, 0x1
    bne lbl_801D2CA8
    mr r5, r27
    li r8, 0x0
    mtctr r25
    cmpwi r25, 0x0
    ble lbl_801D2C8C
lbl_801D2C70:
    lwz r4, 0x0(r5)
    lwz r0, 0x48(r6)
    cmplw r4, r0
    beq lbl_801D2C8C
    addi r5, r5, 0x4
    addi r8, r8, 0x1
    bdnz lbl_801D2C70
lbl_801D2C8C:
    cmpw r8, r25
    blt lbl_801D2CA8
    lwz r0, 0x48(r6)
    addi r4, r1, 0x88
    addi r25, r25, 0x1
    stwx r0, r4, r3
    addi r3, r3, 0x4
lbl_801D2CA8:
    addi r7, r7, 0x1
    addi r6, r6, 0x8
    cmpwi r7, 0x4
    blt lbl_801D2C50
    addi r29, r29, 0x4
    addi r26, r26, 0x1
lbl_801D2CC0:
    cmpw r26, r25
    blt lbl_801D2BB4
    cmpwi r25, 0x0
    mr r24, r25
    li r6, 0x0
    ble lbl_801D2D58
    cmpwi r25, 0x8
    subi r4, r25, 0x8
    ble lbl_801D2D2C
    addi r0, r4, 0x7
    addi r5, r1, 0x8
    srwi r0, r0, 3
    li r3, -0x1
    mtctr r0
    cmpwi r4, 0x0
    ble lbl_801D2D2C
lbl_801D2D00:
    stw r3, 0x0(r5)
    addi r6, r6, 0x8
    stw r3, 0x4(r5)
    stw r3, 0x8(r5)
    stw r3, 0xc(r5)
    stw r3, 0x10(r5)
    stw r3, 0x14(r5)
    stw r3, 0x18(r5)
    stw r3, 0x1c(r5)
    addi r5, r5, 0x20
    bdnz lbl_801D2D00
lbl_801D2D2C:
    slwi r4, r6, 2
    addi r5, r1, 0x8
    subf r0, r6, r24
    li r3, -0x1
    add r5, r5, r4
    mtctr r0
    cmpw r6, r24
    bge lbl_801D2D58
lbl_801D2D4C:
    stw r3, 0x0(r5)
    addi r5, r5, 0x4
    bdnz lbl_801D2D4C
lbl_801D2D58:
    lwz r5, 0x88(r1)
    mr r6, r24
    addi r3, r1, 0x88
    addi r4, r1, 0x8
    li r7, 0x0
    bl CalcDistance
    li r7, 0x0
    b lbl_801D2DDC
lbl_801D2D78:
    addi r8, r7, 0x1
    addi r5, r1, 0x8
    slwi r3, r8, 2
    addi r6, r1, 0x88
    subf r0, r8, r24
    add r5, r5, r3
    add r6, r6, r3
    mtctr r0
    cmpw r8, r24
    bge lbl_801D2DD8
lbl_801D2DA0:
    lwz r4, -0x4(r5)
    lwz r3, 0x0(r5)
    cmpw r4, r3
    ble lbl_801D2DC8
    lwz r9, -0x4(r6)
    lwz r0, 0x0(r6)
    stw r3, -0x4(r5)
    stw r0, -0x4(r6)
    stw r9, 0x0(r6)
    stw r4, 0x0(r5)
lbl_801D2DC8:
    addi r5, r5, 0x4
    addi r6, r6, 0x4
    addi r8, r8, 0x1
    bdnz lbl_801D2DA0
lbl_801D2DD8:
    addi r7, r7, 0x1
lbl_801D2DDC:
    cmpw r7, r24
    blt lbl_801D2D78
    subi r26, r24, 0x1
    addi r27, r1, 0x88
    mulli r3, r26, 0x28
    slwi r0, r26, 2
    mr r22, r0
    add r27, r27, r0
    add r28, r31, r3
    b lbl_801D2FE0
lbl_801D2E04:
    lwz r23, 0x0(r27)
    li r25, 0x0
    stb r26, 0x4(r28)
    mr r29, r23
    stb r25, 0x6(r28)
    stb r25, 0x5(r28)
    stw r23, 0x0(r28)
lbl_801D2E20:
    lbz r0, 0x24(r29)
    cmplwi r0, 0x1
    bne lbl_801D2EE4
    addi r4, r1, 0x88
    subf r0, r26, r24
    mr r5, r26
    add r4, r4, r22
    mtctr r0
    cmpw r26, r24
    bge lbl_801D2ECC
lbl_801D2E48:
    lwz r3, 0x28(r29)
    lwz r0, 0x0(r4)
    cmplw r3, r0
    bne lbl_801D2EC0
    mulli r0, r5, 0x28
    lbz r4, 0x5(r28)
    mr r3, r28
    li r5, 0x0
    add r6, r31, r0
    mtctr r4
    cmpwi r4, 0x0
    ble lbl_801D2E90
lbl_801D2E78:
    lwz r0, 0x8(r3)
    cmplw r0, r6
    beq lbl_801D2E90
    addi r3, r3, 0x4
    addi r5, r5, 0x1
    bdnz lbl_801D2E78
lbl_801D2E90:
    cmpw r5, r4
    blt lbl_801D2ECC
    lbz r3, 0x5(r28)
    addi r0, r3, 0x1
    rlwinm r3, r3, 2, 22, 29
    stb r0, 0x5(r28)
    addi r0, r3, 0x8
    stwx r6, r28, r0
    lbz r3, 0x6(r6)
    addi r0, r3, 0x1
    stb r0, 0x6(r6)
    b lbl_801D2ECC
lbl_801D2EC0:
    addi r4, r4, 0x4
    addi r5, r5, 0x1
    bdnz lbl_801D2E48
lbl_801D2ECC:
    cmpw r5, r24
    blt lbl_801D2EE4
    addi r3, r30, 0x0
    li r4, 0x145
    la r5, lbl_80276F58(r13)
    bl __assert
lbl_801D2EE4:
    addi r25, r25, 0x1
    addi r29, r29, 0x8
    cmpwi r25, 0x4
    blt lbl_801D2E20
    li r25, 0x0
    mr r29, r23
lbl_801D2EFC:
    lbz r0, 0x44(r29)
    cmplwi r0, 0x1
    bne lbl_801D2FC0
    addi r4, r1, 0x88
    subf r0, r26, r24
    mr r5, r26
    add r4, r4, r22
    mtctr r0
    cmpw r26, r24
    bge lbl_801D2FA8
lbl_801D2F24:
    lwz r3, 0x48(r29)
    lwz r0, 0x0(r4)
    cmplw r3, r0
    bne lbl_801D2F9C
    mulli r0, r5, 0x28
    lbz r4, 0x5(r28)
    mr r3, r28
    li r5, 0x0
    add r6, r31, r0
    mtctr r4
    cmpwi r4, 0x0
    ble lbl_801D2F6C
lbl_801D2F54:
    lwz r0, 0x8(r3)
    cmplw r0, r6
    beq lbl_801D2F6C
    addi r3, r3, 0x4
    addi r5, r5, 0x1
    bdnz lbl_801D2F54
lbl_801D2F6C:
    cmpw r5, r4
    blt lbl_801D2FA8
    lbz r3, 0x5(r28)
    addi r0, r3, 0x1
    rlwinm r3, r3, 2, 22, 29
    stb r0, 0x5(r28)
    addi r0, r3, 0x8
    stwx r6, r28, r0
    lbz r3, 0x6(r6)
    addi r0, r3, 0x1
    stb r0, 0x6(r6)
    b lbl_801D2FA8
lbl_801D2F9C:
    addi r4, r4, 0x4
    addi r5, r5, 0x1
    bdnz lbl_801D2F24
lbl_801D2FA8:
    cmpw r5, r24
    blt lbl_801D2FC0
    addi r3, r30, 0x0
    li r4, 0x15b
    la r5, lbl_80276F58(r13)
    bl __assert
lbl_801D2FC0:
    addi r25, r25, 0x1
    addi r29, r29, 0x8
    cmpwi r25, 0x4
    blt lbl_801D2EFC
    subi r28, r28, 0x28
    subi r27, r27, 0x4
    subi r26, r26, 0x1
    subi r22, r22, 0x4
lbl_801D2FE0:
    cmpwi r26, 0x0
    bge lbl_801D2E04
    mr r3, r24
    addi r11, r1, 0x130
    bl _restgpr_22
    lwz r0, 0x134(r1)
    mtlr r0
    addi r1, r1, 0x130
    blr
}

asm void HSD_TExpSchedule() {
    nofralloc
    stwu r1, -0x250(r1)
    mflr r0
    stw r0, 0x254(r1)
    addi r11, r1, 0x250
    bl _savegpr_22
    li r0, 0x5
    lis r7, lbl_8021B638@ha
    stw r0, 0x18(r1)
    mr r23, r3
    mr r24, r4
    mr r26, r5
    mr r25, r6
    addi r31, r7, lbl_8021B638@l
    addi r3, r1, 0x1c
    li r4, 0x0
    li r5, 0x80
    bl memset
    addi r3, r1, 0x19c
    mr r11, r24
    mr r10, r3
    li r5, 0x1
    li r7, 0x0
    mtctr r23
    cmpwi r23, 0x0
    ble lbl_801D30B0
lbl_801D3068:
    stw r7, 0x0(r10)
    mr r9, r11
    li r8, 0x0
    b lbl_801D3098
lbl_801D3078:
    lwz r4, 0x8(r9)
    addi r9, r9, 0x4
    lwz r6, 0x0(r10)
    addi r8, r8, 0x1
    lbz r0, 0x4(r4)
    slw r0, r5, r0
    or r0, r6, r0
    stw r0, 0x0(r10)
lbl_801D3098:
    lbz r0, 0x5(r11)
    cmpw r8, r0
    blt lbl_801D3078
    addi r10, r10, 0x4
    addi r11, r11, 0x28
    bdnz lbl_801D3068
lbl_801D30B0:
    cmpwi r23, 0x0
    li r5, 0x0
    ble lbl_801D3168
    cmpwi r23, 0x8
    subi r4, r23, 0x8
    ble lbl_801D3130
    addi r0, r4, 0x7
    addi r6, r1, 0x11c
    srwi r0, r0, 3
    mtctr r0
    cmpwi r4, 0x0
    ble lbl_801D3130
lbl_801D30E0:
    lwz r4, 0x0(r3)
    addi r5, r5, 0x8
    lwz r0, 0x4(r3)
    stw r4, 0x0(r6)
    lwz r4, 0x8(r3)
    stw r0, 0x4(r6)
    lwz r0, 0xc(r3)
    stw r4, 0x8(r6)
    lwz r4, 0x10(r3)
    stw r0, 0xc(r6)
    lwz r0, 0x14(r3)
    stw r4, 0x10(r6)
    lwz r4, 0x18(r3)
    stw r0, 0x14(r6)
    lwz r0, 0x1c(r3)
    addi r3, r3, 0x20
    stw r4, 0x18(r6)
    stw r0, 0x1c(r6)
    addi r6, r6, 0x20
    bdnz lbl_801D30E0
lbl_801D3130:
    slwi r6, r5, 2
    addi r3, r1, 0x19c
    addi r4, r1, 0x11c
    subf r0, r5, r23
    add r3, r3, r6
    add r4, r4, r6
    mtctr r0
    cmpw r5, r23
    bge lbl_801D3168
lbl_801D3154:
    lwz r0, 0x0(r3)
    addi r3, r3, 0x4
    stw r0, 0x0(r4)
    addi r4, r4, 0x4
    bdnz lbl_801D3154
lbl_801D3168:
    addi r10, r1, 0x11c
lbl_801D316C:
    li r6, 0x0
    mr r9, r10
    mr r7, r6
    li r3, 0x1
    b lbl_801D31CC
lbl_801D3180:
    mr r8, r10
    slw r5, r3, r7
    lwz r4, 0x0(r9)
    mtctr r23
    cmpwi r23, 0x0
    ble lbl_801D31C4
lbl_801D3198:
    lwz r11, 0x0(r8)
    and. r0, r5, r11
    beq lbl_801D31BC
    or r0, r11, r4
    stw r0, 0x0(r8)
    lwz r0, 0x0(r8)
    cmplw r11, r0
    beq lbl_801D31BC
    li r6, 0x1
lbl_801D31BC:
    addi r8, r8, 0x4
    bdnz lbl_801D3198
lbl_801D31C4:
    addi r9, r9, 0x4
    addi r7, r7, 0x1
lbl_801D31CC:
    cmpw r7, r23
    blt lbl_801D3180
    cmpwi r6, 0x0
    bne lbl_801D316C
    addi r0, r1, 0x9c
    addi r4, r1, 0x18
    stw r0, 0x8(r1)
    addi r0, r1, 0x1c
    mr r3, r23
    mr r6, r24
    stw r4, 0xc(r1)
    addi r4, r1, 0x19c
    addi r5, r1, 0x11c
    li r7, 0x0
    stw r0, 0x10(r1)
    li r8, 0x0
    li r9, 0x0
    li r10, 0x0
    bl order_dag
    mr r28, r26
    addi r29, r1, 0x1c
    li r27, 0x0
    b lbl_801D334C
lbl_801D3228:
    lwz r0, 0x0(r29)
    mulli r0, r0, 0x28
    lwzx r0, r24, r0
    stw r0, 0x0(r28)
    lwz r3, 0x0(r28)
    lbz r0, 0xc(r3)
    cmplwi r0, 0xff
    beq lbl_801D32D0
    rlwinm r3, r0, 1, 23, 30
    li r4, 0x3
    addi r0, r3, 0x14
    li r26, 0x0
    stbx r4, r25, r0
    li r30, 0x0
lbl_801D3260:
    lwz r3, 0x0(r28)
    addi r0, r30, 0x28
    lwzx r3, r3, r0
    bl HSD_TExpGetType
    cmpwi r3, 0x1
    bne lbl_801D32C0
    lwz r0, 0x0(r28)
    add r5, r0, r30
    lbz r0, 0x25(r5)
    cmplwi r0, 0x1
    bne lbl_801D32A8
    lwz r4, 0x28(r5)
    addi r3, r31, 0x44
    lbz r0, 0xc(r4)
    slwi r0, r0, 2
    lwzx r0, r3, r0
    stb r0, 0x26(r5)
    b lbl_801D32C0
lbl_801D32A8:
    lwz r4, 0x28(r5)
    addi r3, r31, 0x54
    lbz r0, 0x18(r4)
    slwi r0, r0, 2
    lwzx r0, r3, r0
    stb r0, 0x26(r5)
lbl_801D32C0:
    addi r26, r26, 0x1
    addi r30, r30, 0x8
    cmpwi r26, 0x4
    blt lbl_801D3260
lbl_801D32D0:
    lwz r3, 0x0(r28)
    lbz r0, 0x18(r3)
    cmplwi r0, 0xff
    beq lbl_801D3340
    rlwinm r3, r0, 1, 23, 30
    li r30, 0x0
    addi r0, r3, 0x15
    li r3, 0x1
    stbx r3, r25, r0
    mr r22, r30
    addi r26, r31, 0x64
lbl_801D32FC:
    lwz r3, 0x0(r28)
    addi r0, r22, 0x48
    lwzx r3, r3, r0
    bl HSD_TExpGetType
    cmpwi r3, 0x1
    bne lbl_801D3330
    lwz r0, 0x0(r28)
    add r4, r0, r22
    lwz r3, 0x48(r4)
    lbz r0, 0x18(r3)
    slwi r0, r0, 2
    lwzx r0, r26, r0
    stb r0, 0x46(r4)
lbl_801D3330:
    addi r30, r30, 0x1
    addi r22, r22, 0x8
    cmpwi r30, 0x4
    blt lbl_801D32FC
lbl_801D3340:
    addi r29, r29, 0x4
    addi r28, r28, 0x4
    addi r27, r27, 0x1
lbl_801D334C:
    cmpw r27, r23
    blt lbl_801D3228
    addi r11, r1, 0x250
    bl _restgpr_22
    lwz r0, 0x254(r1)
    mtlr r0
    addi r1, r1, 0x250
    blr
}

#else
/* RKO (02/10/26 17:55) — T5.48: C del port del DAG de las expresiones TEV de HSD (texpdag.c). HSD_TExpMakeDag recoge
 * las etapas alcanzables desde la raíz, las ordena por distancia (CalcDistance) y monta el DAG de dependencias en el
 * vector de nodos (HSD_TExpDag, 0x28 B, en RAM de consola: en el port, la pila de la corrutina de HSD_TExpCompile);
 * HSD_TExpSchedule calcula el cierre transitivo de las dependencias, busca el orden que menos registros gasta
 * (order_dag + assign_reg) y fija los registros de salida (c_dst/a_dst → recursos y argumentos de las entradas).
 * Los vectores locales del original viven en su marco de pila y, con más de 32 etapas, se pisan unos a otros: el port
 * reproduce esos marcos tal cual (un vector de palabras con los mismos desplazamientos) y, si la escritura alcanza la
 * palabra del LR guardado (el original volvería a basura), aborta con GUEST_CRASH. */
#include "sysdolphin/texp.h"
#include "guest/ppcint.h"

extern char lbl_8021B638[];  /* "texpdag.c"; +0xC "HSD_TExpGetType(root) == HSD_TE_TEV"; +0x30 "j<HSD_TEXP_MAX_NUM";
                              * +0x44 c_dst → GX_CC_C0/C1/C2/CPREV {2, 4, 6, 0}; +0x54 a_dst → GX_CC_A0/A1/A2/APREV
                              * {3, 5, 7, 1}; +0x64 a_dst → GX_CA_A0/A1/A2/APREV {1, 2, 3, 0} */
extern char lbl_80276F58[];  /* "l < num" */
extern u8 lbl_8027C570[4];   /* .sbss2: cuentas iniciales de los registros de color de assign_reg (0) */
extern u8 lbl_8027C574[4];   /* .sbss2: ídem de alfa */

void __assert(char* file, int line, char* cond);

/* nodo k del vector (aritmética de 32 bits como el asm) */
#define DAGN(list, k) DP(HSD_TExpDag, GADDR(list) + (u32)(k) * 0x28)
/* palabra depend[j] de un nodo (j es un u8: puede salirse de los 8 huecos como en el asm) */
#define DEPW(d, j) (DP(gu32, GADDR(d) + 8 + (u32)(j) * 4)->v)
/* entrada idx de una etapa (base 0x24 color, 0x44 alfa) */
#define TEVIN(tev, base, idx) DP(HSD_TevInput, (u32)(tev) + (base) + (u32)(idx) * 8)
/* byte de consola en una dirección calculada en 32 bits */
#define B8(a) (*DP(u8, (u32)(a)))
/* palabra de una tabla del DOL a un desplazamiento en bytes */
#define TBLW(tbl, off) (((gu32*)((u8*)(tbl) + (u32)(off)))->v)

/* registros que gasta el orden `order` (de num nodos): recorre las etapas de la última a la primera, suelta los
 * registros que leen sus entradas de tipo etapa y le da a cada etapa con referencias el registro libre más alto
 * (3 → 0). Devuelve cuántos registros de color y de alfa ha llegado a usar. Las cuentas son bytes del marco del asm
 * (alfa en sp+0x8, color en sp+0xC): un c_dst/a_dst fuera de rango decrementa otro byte del marco (los registros
 * guardados del llamador, que el port no tiene) y, si toca el LR guardado, el original vuelve a basura. */
s32 assign_reg(s32 num, gu32* dep_mtx, HSD_TExpDag* list, gs32* order) {
    u8 fr[0x2C]; /* sp+0x8 .. sp+0x33 */
    u8* a = fr;
    u8* c = fr + 4;
    s32 cmin = 4, amin = 4;
    s32 i, j, r;

    (void)dep_mtx;
    memset(fr, 0, sizeof(fr));
    memcpy(c, lbl_8027C570, 4);
    memcpy(a, lbl_8027C574, 4);
    for (i = num - 1; i >= 0; i--) {
        u32 node = GADDR(list) + (u32)order[i].v * 0x28;
        u32 tev = DP(gu32, node)->v;
        HSD_TETev* t;

        for (j = 0; j < 4; j++) {
            HSD_TevInput* in = TEVIN(tev, 0x24, j);
            u32 k;

            if (HSD_TExpGetType(GP_RAW(HSD_TExp, in->exp)) == HSD_TE_TEV) {
                if (in->sel == 1) {
                    k = 4 + B8(in->exp + 0xC);
                } else {
                    k = B8(in->exp + 0x18);
                }
                if (k >= 0x2C && k < 0x30) GUEST_CRASH(); /* sp+0x34: LR guardado */
                if (k < 0x2C) fr[k]--;
            }
            in = TEVIN(tev, 0x44, j);
            if (HSD_TExpGetType(GP_RAW(HSD_TExp, in->exp)) == HSD_TE_TEV) {
                k = B8(in->exp + 0x18);
                if (k >= 0x2C && k < 0x30) GUEST_CRASH();
                if (k < 0x2C) fr[k]--;
            }
        }
        t = DP(HSD_TETev, DP(gu32, node)->v);
        if (t->c_ref > 0) {
            for (r = 3; r >= 0; r--) {
                if (c[r] == 0) {
                    c[r] = (u8)t->c_ref;
                    t->c_dst = (u8)r;
                    if (cmin > r) cmin = r;
                    break;
                }
            }
        }
        if (t->a_ref > 0) {
            for (r = 3; r >= 0; r--) {
                if (a[r] == 0) {
                    a[r] = (u8)t->a_ref;
                    t->a_dst = (u8)r;
                    if (amin > r) amin = r;
                    break;
                }
            }
        }
    }
    return (4 - cmin) + (4 - amin);
}

/* búsqueda del orden de las etapas: pone idx en order[depth] y, al completar los num nodos, se queda con el orden que
 * menos registros gasta (en *min y min_order). Si no, sigue por los nodos programables: los que dependen de los ya
 * puestos y no dependen (transitivamente) de otro programable; un nodo con una sola dependencia que ya es programable
 * va directo a ella. */
void order_dag(s32 num, gu32* dep_mtx, gu32* full_dep_mtx, HSD_TExpDag* list, s32 depth, s32 idx, u32 done_set,
               u32 sched_set, gs32* order, gs32* min, gs32* min_order) {
    u32 bit = PPC_SLW(1, (u32)idx);
    u32 dep, sched, mask;
    HSD_TExpDag* d;
    s32 i;

    order[depth].v = idx & 0xFF;
    done_set |= bit;
    sched_set &= ~bit;
    if (depth + 1 == num) {
        s32 n = assign_reg(num, dep_mtx, list, order);

        if (n < min->v) {
            min->v = n;
            for (i = 0; i < num; i++) min_order[i].v = order[i].v;
        }
        return;
    }
    if (depth > 0x400) GUEST_CRASH(); /* recursión sin fin (entradas incoherentes): el original agota la pila */
    dep = dep_mtx[idx].v;
    sched = sched_set | dep;
    mask = 0;
    for (i = 0; i < num; i++) {
        if (sched & PPC_SLW(1, (u32)i)) mask |= full_dep_mtx[i].v;
    }
    sched &= ~mask;
    d = DAGN(list, idx);
    if (d->nb_dep == 1 && (sched & dep)) {
        order_dag(num, dep_mtx, full_dep_mtx, list, depth + 1, DP(HSD_TExpDag, d->depend[0])->idx, done_set, sched,
                  order, min, min_order);
    } else {
        for (i = 0; i < num; i++) {
            if (sched & PPC_SLW(1, (u32)i))
                order_dag(num, dep_mtx, full_dep_mtx, list, depth + 1, i, done_set, sched, order, min, min_order);
        }
    }
}

static void calc_distance(gu32* tevs, gs32* dist, u32 tev, s32 num, s32 d, s32 level) {
    s32 i, j;

    for (i = 0; i < num; i++) {
        if (tevs[i].v == tev) {
            if (dist[i].v < d) {
                dist[i].v = d;
                if (level > 0x400) GUEST_CRASH(); /* ciclo en el grafo: el original recursa hasta agotar la pila */
                for (j = 0; j < 4; j++) {
                    HSD_TevInput* in = TEVIN(tev, 0x24, j);

                    if (in->type == HSD_TE_TEV) calc_distance(tevs, dist, in->exp, num, d + 1, level + 1);
                    in = TEVIN(tev, 0x44, j);
                    if (in->type == HSD_TE_TEV) calc_distance(tevs, dist, in->exp, num, d + 1, level + 1);
                }
            }
            return;
        }
    }
}

/* distancia más larga desde la raíz de cada etapa de tevs[] (la primera que coincide); el asm lleva dos niveles de la
 * recursión en línea */
void CalcDistance(gu32* tevs, gs32* dist, HSD_TETev* tev, s32 num, s32 d) {
    calc_distance(tevs, dist, GA_RAW(tev), num, d, 0);
}

/* añade al nodo d la dependencia dep si no la tiene; devuelve el índice en el que la encontró o la puso (el asm lo deja
 * en el mismo registro que el índice de la búsqueda, y el aserto «l < num» mira ese valor) */
static s32 dag_link(HSD_TExpDag* d, u32 dep) {
    s32 nb = d->nb_dep;
    s32 l;

    for (l = 0; l < nb; l++) {
        if (DEPW(d, l) == dep) return l;
    }
    nb = d->nb_dep;
    d->nb_dep = (u8)(nb + 1);
    DEPW(d, nb & 0xFF) = dep;
    DP(HSD_TExpDag, dep)->nb_ref++;
    return l;
}

/* marco de HSD_TExpMakeDag: dist[32] en sp+0x8, tevs[32] en sp+0x88, registros guardados hasta sp+0x130, LR en
 * sp+0x134 (palabra 75) */
#define MD_TEVS 32
#define MD_LR   75

/* recoge las etapas alcanzables desde root (en anchura, sin repetir), las ordena por distancia y monta el DAG en
 * dags[]: nodo k = etapa k, con sus dependencias (las entradas de tipo etapa) y las referencias. Devuelve el número de
 * nodos. */
s32 HSD_TExpMakeDag(HSD_TExp* root, void* dags) {
    gu32 fr[MD_LR];
    gs32* dist = (gs32*)fr;
    gu32* tevs = fr + MD_TEVS;
    HSD_TExpDag* list = (HSD_TExpDag*)dags;
    s32 num, i, j, k, l;

    if (HSD_TExpGetType(root) != HSD_TE_TEV) __assert(lbl_8021B638, 0xEE, lbl_8021B638 + 0xC);
    tevs[0].v = GA_RAW(root);
    num = 1;
    for (i = 0; i < num; i++) {
        u32 tev;

        if (i >= 32) __assert(lbl_8021B638, 0xF6, lbl_8021B638 + 0x30);
        tev = tevs[i].v;
        for (j = 0; j < 4; j++) {
            HSD_TevInput* in = TEVIN(tev, 0x24, j);

            if (in->type != HSD_TE_TEV) continue;
            for (k = 0; k < num; k++) {
                if (tevs[k].v == in->exp) break;
            }
            if (k >= num) {
                if (MD_TEVS + num >= MD_LR) GUEST_CRASH(); /* el original pisa su LR guardado */
                tevs[num++].v = in->exp;
            }
        }
        for (j = 0; j < 4; j++) {
            HSD_TevInput* in = TEVIN(tev, 0x44, j);

            if (in->type != HSD_TE_TEV) continue;
            for (k = 0; k < num; k++) {
                if (tevs[k].v == in->exp) break;
            }
            if (k >= num) {
                if (MD_TEVS + num >= MD_LR) GUEST_CRASH();
                tevs[num++].v = in->exp;
            }
        }
    }
    /* con más de 32 etapas dist[] pisa el principio de tevs[], como en el asm */
    for (k = 0; k < num; k++) dist[k].v = -1;
    CalcDistance(tevs, dist, GP_RAW(HSD_TETev, tevs[0].v), num, 0);
    for (i = 0; i < num; i++) {
        for (j = i + 1; j < num; j++) {
            s32 da = dist[j - 1].v, db = dist[j].v;

            if (da > db) {
                u32 ta = tevs[j - 1].v, tb = tevs[j].v;

                dist[j - 1].v = db;
                tevs[j - 1].v = tb;
                tevs[j].v = ta;
                dist[j].v = da;
            }
        }
    }
    for (k = num - 1; k >= 0; k--) {
        u32 tev = tevs[k].v;
        HSD_TExpDag* d = DAGN(list, k);

        d->idx = (u8)k;
        d->nb_ref = 0;
        d->nb_dep = 0;
        d->tev = tev;
        for (j = 0; j < 4; j++) {
            HSD_TevInput* in = TEVIN(tev, 0x24, j);
            s32 m;

            if (in->type != HSD_TE_TEV) continue;
            l = num;
            for (m = k; m < num; m++) {
                if (in->exp == tevs[m].v) {
                    l = dag_link(d, GADDR(list) + (u32)m * 0x28);
                    break;
                }
            }
            if (l >= num) __assert(lbl_8021B638, 0x145, lbl_80276F58);
        }
        for (j = 0; j < 4; j++) {
            HSD_TevInput* in = TEVIN(tev, 0x44, j);
            s32 m;

            if (in->type != HSD_TE_TEV) continue;
            l = num;
            for (m = k; m < num; m++) {
                if (in->exp == tevs[m].v) {
                    l = dag_link(d, GADDR(list) + (u32)m * 0x28);
                    break;
                }
            }
            if (l >= num) __assert(lbl_8021B638, 0x15B, lbl_80276F58);
        }
    }
    return num;
}

/* marco de HSD_TExpSchedule (palabras desde sp+0x18): min, min_order[32] (sp+0x1C), order[32] (sp+0x9C),
 * full_dep[32] (sp+0x11C), dep[32] (sp+0x19C), relleno y registros guardados hasta sp+0x250, LR en sp+0x254 */
#define SC_MINORD 1
#define SC_ORDER  33
#define SC_FULL   65
#define SC_DEP    97
#define SC_LR     143

/* programa las num etapas del DAG: matriz de dependencias directas y su cierre transitivo, el mejor orden
 * (order_dag) en result[] y, para cada etapa, su registro de salida reservado en res y el argumento TEV de las
 * entradas que leen otra etapa */
void HSD_TExpSchedule(s32 num, void* dags, gu32* order, HSD_TExpRes* res) {
    gs32 fr[SC_LR];
    gs32* min = fr;
    gs32* min_order = fr + SC_MINORD;
    gs32* ord = fr + SC_ORDER;
    gu32* full = (gu32*)(fr + SC_FULL);
    gu32* dep = (gu32*)(fr + SC_DEP);
    HSD_TExpDag* list = (HSD_TExpDag*)dags;
    u8* rb = (u8*)res;
    s32 i, j, changed;

    memset(fr, 0, sizeof(fr)); /* el resto del marco es pila sin inicializar en el asm */
    min->v = 5;
    memset(min_order, 0, 0x80);
    for (i = 0; i < num; i++) {
        HSD_TExpDag* d = DAGN(list, i);

        if (SC_DEP + i >= SC_LR) GUEST_CRASH(); /* el original pisa su LR guardado */
        dep[i].v = 0;
        for (j = 0; j < d->nb_dep; j++) dep[i].v |= PPC_SLW(1, DP(HSD_TExpDag, DEPW(d, j))->idx);
    }
    for (i = 0; i < num; i++) full[i].v = dep[i].v;
    do {
        changed = 0;
        for (i = 0; i < num; i++) {
            u32 bit = PPC_SLW(1, (u32)i);
            u32 fi = full[i].v;

            for (j = 0; j < num; j++) {
                u32 fj = full[j].v;

                if (bit & fj) {
                    full[j].v = fj | fi;
                    if (fj != full[j].v) changed = 1;
                }
            }
        }
    } while (changed);
    order_dag(num, dep, full, list, 0, 0, 0, 0, ord, min, min_order);
    for (i = 0; i < num; i++) {
        HSD_TETev* tev;
        u32 t;

        order[i].v = DAGN(list, min_order[i].v)->tev;
        tev = DP(HSD_TETev, order[i].v);
        if (tev->c_dst != 0xFF) {
            rb[0x14 + (((u32)tev->c_dst << 1) & 0x1FE)] = 3;
            for (j = 0; j < 4; j++) {
                HSD_TevInput* in = TEVIN(order[i].v, 0x24, j);

                if (HSD_TExpGetType(GP_RAW(HSD_TExp, in->exp)) == HSD_TE_TEV) {
                    in = TEVIN(order[i].v, 0x24, j);
                    if (in->sel == 1) in->arg = (u8)TBLW(lbl_8021B638, 0x44 + ((u32)B8(in->exp + 0xC) << 2));
                    else in->arg = (u8)TBLW(lbl_8021B638, 0x54 + ((u32)B8(in->exp + 0x18) << 2));
                }
            }
        }
        t = order[i].v;
        tev = DP(HSD_TETev, t);
        if (tev->a_dst != 0xFF) {
            rb[0x15 + (((u32)tev->a_dst << 1) & 0x1FE)] = 1;
            for (j = 0; j < 4; j++) {
                HSD_TevInput* in = TEVIN(order[i].v, 0x44, j);

                if (HSD_TExpGetType(GP_RAW(HSD_TExp, in->exp)) == HSD_TE_TEV) {
                    in = TEVIN(order[i].v, 0x44, j);
                    in->arg = (u8)TBLW(lbl_8021B638, 0x64 + ((u32)B8(in->exp + 0x18) << 2));
                }
            }
        }
    }
}
#endif
