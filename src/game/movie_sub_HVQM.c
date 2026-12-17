/* RKO (27/09/26 15:46) — T5.39: game/movie_sub_HVQM.c del mapa (0x800CC43C-0x800CDB50, G4NJDA): reproducción de vídeo HVQM (lectura por DVD, esperas con alarma, estado). En el DOL, su asm original; en el port, C de lo que no toca vídeo ni DVD. */
#include "guest/gmem.h"
#include "game/cxx.h"

EXTERN_C_BEGIN
EXTERN_C_END

#if defined(__MWERKS__)
void AIInitDMA();
void AIRegisterDMACallback();
void AIStartDMA();
void DCFlushRange();
void DCFlushRangeNoSync();
void DVDCancel();
void DVDCheckDisk();
void DVDClose();
void DVDGetCommandBlockStatus();
void DVDGetDriveStatus();
void DVDOpen();
void DVDReadAsyncPrio();
void F_LoadMalloc();
extern u8 GXNtsc480IntDf[];
void OSCreateThread();
void OSDisableInterrupts();
void OSGetCurrentThread();
void OSRestoreInterrupts();
void OSResumeThread();
void OSSetAlarm();
void OSSuspendThread();
void SLIB_M_Free__FUlPv();
void TskExecFunc();
void TskFree();
void TskSendMsg();
void TskSetPrevMalloc();
void VIWaitForRetrace();
void __assert();
void fn_800849C0();
void fn_80084BB4();
void fn_80084BE4();
void fn_80084C0C();
void fn_800C9DCC();
void fn_800CA11C();
void fn_800CA124();
void fn_800CA12C();
void fn_800CA154();
void fn_800CA904();
void fn_800CA924();
void fn_800CAA00();
void fn_800CAA24();
void fn_800CAA2C();
void fn_800CAA34();
void fn_800CAB14();
void fn_800CAB1C();
void fn_800CAB24();
void fn_800CAB2C();
void fn_800CAB34();
void fn_800CAB3C();
void fn_800CAB44();
void fn_800CAB6C();
void fn_800CAB78();
void fn_800CAC00();
void fn_800CAC08();
void fn_800CBCF8();
void init_tpl2();
extern u8 lbl_80201F10[];
extern u8 lbl_80201F24[];
extern u8 lbl_80201F3C[];
extern u8 lbl_80222BA8[];
extern u8 lbl_80222E70[];
extern u8 lbl_802231E8[];
extern u8 lbl_8022342C[];
extern u8 lbl_80240358[];
extern u8 lbl_80241908[];
extern u8 lbl_802769B0[4];
extern u8 lbl_802769B4[4];
extern u8 lbl_80277268[8];
extern u8 lbl_80277270[8];
extern u8 lbl_80277278[8];
extern const u8 lbl_80279964[7];
void memset();
void set_rgba();
void set_system_message_type();
void set_tex_stretch();
void fn_800CC43C();
void fn_800CC4F4();
void fn_800CC500();
void fn_800CC508();
void fn_800CC518();
void fn_800CC52C();
void fn_800CC540();
void fn_800CC550();
void fn_800CC5EC();
void fn_800CC614();
void fn_800CC698();
void fn_800CC6BC();
void fn_800CC6E8();
void fn_800CC714();
void fn_800CC884();
void fn_800CC97C();
void fn_800CCBAC();
void fn_800CCC20();
void fn_800CCD04();
void fn_800CCD40();
void fn_800CCD50();
void fn_800CCDB0();
void h4m_load_();
void fn_800CD0AC();
void fn_800CD17C();
void call_DVDGetCommandBlockStatus();
void fn_800CD398();
void fn_800CD3A0();
void fn_800CD4F0();
void fn_800CD654();
void fn_800CD68C();
void fn_800CD708();
void fn_800CD8C8();
void fn_800CD95C();
void fn_800CD9F4();
void call_DVDCancel();

asm void fn_800CC43C() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r4
    stw r30, 0x8(r1)
    mr r30, r3
    bl fn_800CCD40
    cmpwi r3, 0xa
    ble lbl_800CC4D8
    cmpwi r30, 0x1
    beq lbl_800CC4D8
    bge lbl_800CC47C
    cmpwi r30, 0x0
    bge lbl_800CC488
    b lbl_800CC4D8
lbl_800CC47C:
    cmpwi r30, 0x3
    bge lbl_800CC4D8
    b lbl_800CC4B0
lbl_800CC488:
    lis r3, lbl_80222E70@ha
    addi r3, r3, lbl_80222E70@l
    lwz r0, 0x28(r3)
    rlwinm. r0, r0, 0, 19, 19
    beq lbl_800CC4D8
    lwz r4, 0x0(r31)
    li r3, 0x1
    addi r0, r4, 0x1
    stw r0, 0x0(r31)
    b lbl_800CC4DC
lbl_800CC4B0:
    lis r3, lbl_80222E70@ha
    addi r3, r3, lbl_80222E70@l
    lwz r0, 0x28(r3)
    rlwinm. r0, r0, 0, 19, 19
    beq lbl_800CC4D8
    lwz r4, 0x0(r31)
    li r3, 0x1
    addi r0, r4, 0x1
    stw r0, 0x0(r31)
    b lbl_800CC4DC
lbl_800CC4D8:
    li r3, 0x0
lbl_800CC4DC:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800CC4F4() {
    nofralloc
    stw r3, lbl_802769B0(r13)
    stw r4, lbl_802769B4(r13)
    blr
}

asm void fn_800CC500() {
    nofralloc
    li r3, 0x0
    blr
}

asm void fn_800CC508() {
    nofralloc
    lis r3, lbl_80240358@ha
    addi r3, r3, lbl_80240358@l
    addi r3, r3, 0x14
    blr
}

asm void fn_800CC518() {
    nofralloc
    lis r3, lbl_80240358@ha
    addi r3, r3, lbl_80240358@l
    lwz r0, 0x38(r3)
    clrlwi r3, r0, 16
    blr
}

asm void fn_800CC52C() {
    nofralloc
    lis r3, lbl_80240358@ha
    addi r3, r3, lbl_80240358@l
    lwz r0, 0x34(r3)
    clrlwi r3, r0, 16
    blr
}

asm void fn_800CC540() {
    nofralloc
    lis r3, lbl_80240358@ha
    addi r3, r3, lbl_80240358@l
    lwz r3, 0x288(r3)
    blr
}

asm void fn_800CC550() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    lis r4, lbl_80241908@ha
    li r5, 0x28
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    stw r30, 0x18(r1)
    stw r29, 0x14(r1)
    mr r29, r3
    addi r3, r4, lbl_80241908@l
    li r4, 0x0
    addi r31, r3, 0x28
    mr r3, r31
    bl memset
    bl OSGetCurrentThread
    la r30, lbl_80277268(r13)
    lis r4, 0x1062
    stw r3, 0x4(r30)
    lis r5, 0x8000
    lis r3, fn_800CC5EC@ha
    addi r4, r4, 0x4dd3
    lwz r0, 0xf8(r5)
    addi r7, r3, fn_800CC5EC@l
    mr r3, r31
    li r5, 0x0
    srwi r0, r0, 2
    mulhwu r0, r4, r0
    srwi r0, r0, 6
    mullw r6, r29, r0
    bl OSSetAlarm
    lwz r3, 0x4(r30)
    bl OSSuspendThread
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_800CC5EC() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    la r3, lbl_80277268(r13)
    stw r0, 0x14(r1)
    lwz r3, 0x4(r3)
    bl OSResumeThread
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800CC614() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r4, lbl_80241908@ha
    li r5, 0x28
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r3
    addi r3, r4, lbl_80241908@l
    li r4, 0x0
    bl memset
    bl OSGetCurrentThread
    stw r3, lbl_80277268(r13)
    lis r3, 0x8000
    lis r5, 0x1062
    lis r4, fn_800CC698@ha
    lwz r0, 0xf8(r3)
    lis r6, lbl_80241908@ha
    addi r5, r5, 0x4dd3
    addi r7, r4, fn_800CC698@l
    srwi r0, r0, 2
    addi r3, r6, lbl_80241908@l
    mulhwu r0, r5, r0
    li r5, 0x0
    srwi r0, r0, 6
    mullw r6, r31, r0
    bl OSSetAlarm
    lwz r3, lbl_80277268(r13)
    bl OSSuspendThread
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800CC698() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    lwz r3, lbl_80277268(r13)
    bl OSResumeThread
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800CC6BC() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r5, lbl_80222BA8@ha
    mr r4, r3
    stw r0, 0x14(r1)
    addi r3, r5, lbl_80222BA8@l
    bl SLIB_M_Free__FUlPv
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800CC6E8() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r5, lbl_80222BA8@ha
    mr r4, r3
    stw r0, 0x14(r1)
    addi r3, r5, lbl_80222BA8@l
    bl F_LoadMalloc
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800CC714() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    cmplwi r4, 0x0
    mr r5, r3
    stw r0, 0x14(r1)
    beq lbl_800CC764
    rlwinm. r0, r4, 0, 15, 15
    beq lbl_800CC744
    li r0, 0xf0
    li r3, 0x1
    stw r0, 0x8(r5)
    b lbl_800CC874
lbl_800CC744:
    clrlwi. r0, r4, 31
    beq lbl_800CC75C
    li r0, 0xf0
    li r3, 0x1
    stw r0, 0x8(r5)
    b lbl_800CC874
lbl_800CC75C:
    li r3, 0x0
    b lbl_800CC874
lbl_800CC764:
    lwz r3, 0x4(r5)
    lwz r0, 0x0(r3)
    cmpwi r0, -0x1
    bne lbl_800CC798
    li r0, 0x0
    stw r0, 0x0(r3)
    lwz r0, 0x8(r5)
    cmpwi r0, 0xf0
    beq lbl_800CC798
    li r0, 0xf0
    li r3, 0x1
    stw r0, 0x8(r5)
    b lbl_800CC874
lbl_800CC798:
    lis r3, lbl_80240358@ha
    addi r4, r3, lbl_80240358@l
    lwz r0, 0xc(r4)
    cmpwi r0, 0x1
    bne lbl_800CC7B4
    li r3, 0x1
    b lbl_800CC874
lbl_800CC7B4:
    lwz r0, 0x44(r4)
    cmpwi r0, 0x0
    bgt lbl_800CC7C8
    li r3, 0x1
    b lbl_800CC874
lbl_800CC7C8:
    lwz r3, 0x8(r5)
    cmpwi r3, 0xf0
    beq lbl_800CC860
    bge lbl_800CC7F0
    cmpwi r3, 0x1
    beq lbl_800CC814
    bge lbl_800CC870
    cmpwi r3, 0x0
    bge lbl_800CC7FC
    b lbl_800CC870
lbl_800CC7F0:
    cmpwi r3, 0xf2
    bge lbl_800CC870
    b lbl_800CC868
lbl_800CC7FC:
    lwz r0, 0x3c(r4)
    cmpwi r0, 0x1
    bne lbl_800CC870
    addi r0, r3, 0x1
    stw r0, 0x8(r5)
    b lbl_800CC870
lbl_800CC814:
    li r3, 0x0
    li r4, 0x0
    bl init_tpl2
    li r3, 0x6
    bl fn_80084C0C
    lwz r3, lbl_802769B0(r13)
    lwz r0, lbl_802769B4(r13)
    extsh r3, r3
    extsh r4, r0
    bl fn_80084BB4
    li r3, 0x280
    li r4, 0x1e0
    bl set_tex_stretch
    li r3, -0x1
    bl set_rgba
    li r3, 0x40
    bl fn_80084BE4
    bl fn_800849C0
    b lbl_800CC870
lbl_800CC860:
    li r0, 0xf1
    stw r0, 0x8(r5)
lbl_800CC868:
    mr r3, r5
    bl TskFree
lbl_800CC870:
    li r3, 0x1
lbl_800CC874:
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800CC884() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    cmpwi r5, -0x1
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    stw r30, 0x18(r1)
    stw r29, 0x14(r1)
    stw r28, 0x10(r1)
    beq lbl_800CC8BC
    subi r0, r5, 0x4
    cmplwi r0, 0x2
    ble lbl_800CC8BC
    cmpwi r5, 0xb
    bne lbl_800CC95C
lbl_800CC8BC:
    lis r3, lbl_80240358@ha
    li r0, 0x1
    addi r29, r3, lbl_80240358@l
    stw r0, 0xc(r29)
    bl DVDCheckDisk
    bl DVDGetDriveStatus
    lis r4, lbl_8022342C@ha
    addi r30, r4, lbl_8022342C@l
    stw r3, 0xc70(r30)
    bl set_system_message_type
    lis r4, lbl_80240358@ha
    mr r28, r3
    addi r31, r4, lbl_80240358@l
    b lbl_800CC94C
lbl_800CC8F4:
    lwz r0, 0x8(r31)
    cmpwi r0, 0x1
    bne lbl_800CC908
    li r28, 0x0
    b lbl_800CC944
lbl_800CC908:
    lwz r0, 0x10(r31)
    cmpwi r0, 0x1
    bne lbl_800CC91C
    li r28, 0x0
    b lbl_800CC944
lbl_800CC91C:
    cmpwi r28, -0x1
    bne lbl_800CC930
    lwz r3, 0xc70(r30)
    bl set_system_message_type
    b lbl_800CC95C
lbl_800CC930:
    li r3, 0x1e
    bl fn_800CC550
    lwz r3, 0xc70(r30)
    bl set_system_message_type
    mr r28, r3
lbl_800CC944:
    bl DVDGetDriveStatus
    stw r3, 0xc70(r30)
lbl_800CC94C:
    cmpwi r28, 0x0
    bne lbl_800CC8F4
    li r0, 0x0
    stw r0, 0xc(r29)
lbl_800CC95C:
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    lwz r28, 0x10(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_800CC97C() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    lis r3, lbl_80240358@ha
    stw r0, 0x24(r1)
    addi r3, r3, lbl_80240358@l
    stmw r27, 0xc(r1)
    lwz r0, 0x3c(r3)
    cmpwi r0, 0x1
    beq lbl_800CC9C4
    bge lbl_800CC9B0
    cmpwi r0, 0x0
    bge lbl_800CCB98
    b lbl_800CC9C4
lbl_800CC9B0:
    cmpwi r0, 0x3
    bge lbl_800CC9C4
    b lbl_800CCB98
    b lbl_800CCB98
    b lbl_800CCB98
lbl_800CC9C4:
    lis r4, lbl_80240358@ha
    lis r3, 0x1062
    addi r30, r4, lbl_80240358@l
    lwz r0, 0x250(r30)
    addi r29, r30, 0x258
    addi r31, r3, 0x4dd3
    slwi r0, r0, 2
    lwzx r3, r29, r0
    mr r28, r3
    addi r27, r3, 0x3c0
    b lbl_800CCAAC
lbl_800CC9F0:
    lwz r0, 0x254(r30)
    cmpwi r0, 0x0
    bgt lbl_800CCA48
    lwz r4, 0x26c(r30)
    cmplwi r4, 0x0
    beq lbl_800CCA18
    lis r3, lbl_80240358@ha
    addi r3, r3, lbl_80240358@l
    lwz r3, 0x0(r3)
    bl fn_800CAA00
lbl_800CCA18:
    lis r3, lbl_80240358@ha
    addi r3, r3, lbl_80240358@l
    lwz r3, 0x0(r3)
    bl fn_800CA924
    cmplwi r3, 0x0
    beq lbl_800CCAB4
    stw r3, 0x26c(r30)
    bl fn_800CAA2C
    stw r3, 0x268(r30)
    lwz r3, 0x26c(r30)
    bl fn_800CAA24
    stw r3, 0x254(r30)
lbl_800CCA48:
    lwz r3, 0x268(r30)
    lwz r0, lbl_80277270(r13)
    lha r3, 0x0(r3)
    mullw r0, r3, r0
    mulhw r0, r31, r0
    srawi r0, r0, 6
    srwi r3, r0, 31
    add r0, r0, r3
    sth r0, 0x0(r28)
    lwz r3, 0x268(r30)
    lwz r0, lbl_80277270(r13)
    lha r3, 0x2(r3)
    mullw r0, r3, r0
    mulhw r0, r31, r0
    srawi r0, r0, 6
    srwi r3, r0, 31
    add r0, r0, r3
    sth r0, 0x2(r28)
    addi r28, r28, 0x4
    lwz r4, 0x268(r30)
    lwz r3, 0x254(r30)
    addi r4, r4, 0x4
    subi r0, r3, 0x4
    stw r4, 0x268(r30)
    stw r0, 0x254(r30)
lbl_800CCAAC:
    cmplw r28, r27
    blt lbl_800CC9F0
lbl_800CCAB4:
    lis r3, lbl_80240358@ha
    addi r3, r3, lbl_80240358@l
    lwz r0, 0x10(r3)
    cmpwi r0, 0x0
    beq lbl_800CCAE0
    lwz r3, lbl_80277270(r13)
    subic. r0, r3, 0x32
    stw r0, lbl_80277270(r13)
    bge lbl_800CCAE0
    li r0, 0x0
    stw r0, lbl_80277270(r13)
lbl_800CCAE0:
    addi r3, r27, 0x3
    cmplw r28, r27
    subf r3, r28, r3
    li r4, 0x0
    srwi r3, r3, 2
    bge lbl_800CCB44
    srwi. r0, r3, 3
    mtctr r0
    beq lbl_800CCB34
lbl_800CCB04:
    stw r4, 0x0(r28)
    stw r4, 0x4(r28)
    stw r4, 0x8(r28)
    stw r4, 0xc(r28)
    stw r4, 0x10(r28)
    stw r4, 0x14(r28)
    stw r4, 0x18(r28)
    stw r4, 0x1c(r28)
    addi r28, r28, 0x20
    bdnz lbl_800CCB04
    andi. r3, r3, 0x7
    beq lbl_800CCB44
lbl_800CCB34:
    mtctr r3
lbl_800CCB38:
    stw r4, 0x0(r28)
    addi r28, r28, 0x4
    bdnz lbl_800CCB38
lbl_800CCB44:
    lwz r0, 0x250(r30)
    li r4, 0x3c0
    slwi r0, r0, 2
    lwzx r3, r29, r0
    bl DCFlushRange
    lwz r0, 0x250(r30)
    li r4, 0x3c0
    slwi r0, r0, 2
    lwzx r3, r29, r0
    bl AIInitDMA
    lwz r4, 0x250(r30)
    lis r3, 0x5555
    addi r0, r3, 0x5556
    addi r4, r4, 0x1
    mulhw r3, r0, r4
    stw r4, 0x250(r30)
    srwi r0, r3, 31
    add r0, r3, r0
    mulli r0, r0, 0x3
    subf r0, r0, r4
    stw r0, 0x250(r30)
lbl_800CCB98:
    lmw r27, 0xc(r1)
    lwz r0, 0x24(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_800CCBAC() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r3, lbl_80240358@ha
    stw r0, 0x14(r1)
    addi r3, r3, lbl_80240358@l
    lwz r3, 0x0(r3)
    bl fn_800CAB24
    lis r4, lbl_80240358@ha
    lis r3, fn_800CC97C@ha
    addi r4, r4, lbl_80240358@l
    li r0, 0x0
    stw r0, 0x26c(r4)
    addi r3, r3, fn_800CC97C@l
    stw r0, 0x254(r4)
    bl AIRegisterDMACallback
    lis r4, lbl_80240358@ha
    addi r4, r4, lbl_80240358@l
    stw r3, 0x24c(r4)
    bl fn_800CC97C
    bl AIStartDMA
    lis r3, lbl_80240358@ha
    addi r4, r3, lbl_80240358@l
    lwz r3, 0x8(r4)
    addi r0, r3, 0x1
    stw r0, 0x8(r4)
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800CCC20() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    lis r3, lbl_80240358@ha
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    addi r31, r3, lbl_80240358@l
    stw r30, 0x18(r1)
    stw r29, 0x14(r1)
lbl_800CCC40:
    lwz r0, 0x3c(r31)
    cmpwi r0, 0x2
    beq lbl_800CCCE4
    lwz r3, 0x0(r31)
    cmplwi r3, 0x0
    beq lbl_800CCCDC
    bl fn_800CBCF8
    cmpwi r3, 0x0
    beq lbl_800CCCDC
    lis r3, lbl_80240358@ha
    addi r3, r3, lbl_80240358@l
    lwz r3, 0x0(r3)
    bl fn_800CAA34
    mr. r30, r3
    beq lbl_800CCCDC
    bl fn_800CAB1C
    lis r4, lbl_80240358@ha
    mr r0, r3
    addi r3, r4, lbl_80240358@l
    lwz r3, 0x0(r3)
    mr r29, r0
    bl fn_800CAB34
    lis r4, lbl_80240358@ha
    stw r3, 0x34(r31)
    addi r3, r4, lbl_80240358@l
    lwz r3, 0x0(r3)
    bl fn_800CAB2C
    mr r6, r3
    lwz r4, 0x288(r31)
    stw r6, 0x38(r31)
    mr r3, r29
    lwz r5, 0x34(r31)
    bl fn_800C9DCC
    mr r3, r30
    li r4, 0x0
    bl fn_800CAB14
    lwz r3, 0x44(r31)
    addi r0, r3, 0x1
    stw r0, 0x44(r31)
lbl_800CCCDC:
    bl VIWaitForRetrace
    b lbl_800CCC40
lbl_800CCCE4:
    lwz r0, 0x24(r1)
    li r3, 0x0
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_800CCD04() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r3, lbl_80240358@ha
    stw r0, 0x14(r1)
    addi r3, r3, lbl_80240358@l
    lwz r3, 0x0(r3)
    cmplwi r3, 0x0
    bne lbl_800CCD2C
    li r3, 0x2
    b lbl_800CCD30
lbl_800CCD2C:
    bl fn_800CAB3C
lbl_800CCD30:
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800CCD40() {
    nofralloc
    lis r3, lbl_80240358@ha
    addi r3, r3, lbl_80240358@l
    lwz r3, 0x44(r3)
    blr
}

asm void fn_800CCD50() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r3, lbl_80240358@ha
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    addi r31, r3, lbl_80240358@l
    lwz r0, 0x3c(r31)
    cmpwi r0, 0x0
    bne lbl_800CCD98
    lwz r3, 0x0(r31)
    bl fn_800CAB44
    lis r3, lbl_8022342C@ha
    li r0, 0x1
    addi r3, r3, lbl_8022342C@l
    stw r0, 0x3c(r31)
    lwz r0, 0xc74(r3)
    rlwinm r0, r0, 0, 23, 21
    stw r0, 0xc74(r3)
lbl_800CCD98:
    lwz r0, 0x14(r1)
    li r3, 0x1
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800CCDB0() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    lis r3, lbl_80240358@ha
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    addi r31, r3, lbl_80240358@l
    stw r30, 0x18(r1)
    stw r29, 0x14(r1)
    lbz r0, 0x48(r31)
    cmplwi r0, 0x2
    bne lbl_800CCDE4
    li r3, 0x1
    b lbl_800CCF20
lbl_800CCDE4:
    lwz r0, 0x8(r31)
    cmpwi r0, 0x2
    bge lbl_800CCDF8
    li r3, 0x1
    b lbl_800CCF20
lbl_800CCDF8:
    lis r3, lbl_8022342C@ha
    li r0, -0x1
    addi r4, r3, lbl_8022342C@l
    stw r0, 0x40(r31)
    lwz r0, 0xc74(r4)
    lis r3, 0x1
    ori r0, r0, 0x200
    stw r0, 0xc74(r4)
    bl TskSendMsg
    lis r3, lbl_80240358@ha
    addi r3, r3, lbl_80240358@l
    lwz r3, 0x15a8(r3)
    cmplwi r3, 0x0
    beq lbl_800CCE34
    bl TskExecFunc
lbl_800CCE34:
    lis r3, lbl_80240358@ha
    li r5, 0x2
    addi r29, r3, lbl_80240358@l
    li r4, 0x1
    lwz r0, 0x0(r29)
    li r3, 0x0
    stb r5, 0x48(r31)
    cmplwi r0, 0x0
    stw r4, 0x10(r29)
    stw r4, 0x3c(r29)
    stw r3, 0xc(r29)
    beq lbl_800CCEBC
lbl_800CCE64:
    lwz r0, 0x44(r29)
    cmpwi r0, 0x0
    bgt lbl_800CCE7C
    li r3, 0x14
    bl fn_800CC614
    b lbl_800CCE64
lbl_800CCE7C:
    lis r3, lbl_80240358@ha
    addi r3, r3, lbl_80240358@l
    lwz r3, 0x0(r3)
    bl fn_800CA904
    lwz r4, 0x10(r29)
    lis r3, lbl_80240358@ha
    addi r30, r3, lbl_80240358@l
    addi r0, r4, 0x1
    stw r0, 0x10(r29)
lbl_800CCEA0:
    lwz r3, 0x0(r30)
    bl fn_800CAB3C
    cmpwi r3, 0x0
    beq lbl_800CCEBC
    li r3, 0x14
    bl fn_800CC614
    b lbl_800CCEA0
lbl_800CCEBC:
    lis r3, lbl_80240358@ha
    li r0, 0x2
    addi r30, r3, lbl_80240358@l
    stw r0, 0x3c(r29)
    lwz r3, 0x24c(r30)
    cmplwi r3, 0x0
    beq lbl_800CCEE8
    bl AIRegisterDMACallback
    bl AIStartDMA
    li r0, 0x0
    stw r0, 0x24c(r30)
lbl_800CCEE8:
    lis r3, lbl_80240358@ha
    addi r30, r3, lbl_80240358@l
    lwz r4, 0x264(r30)
    cmplwi r4, 0x0
    beq lbl_800CCF14
    beq lbl_800CCF14
    lis r3, lbl_80222BA8@ha
    addi r3, r3, lbl_80222BA8@l
    bl SLIB_M_Free__FUlPv
    li r0, 0x0
    stw r0, 0x264(r30)
lbl_800CCF14:
    li r0, 0x0
    li r3, 0x1
    stb r0, 0x48(r31)
lbl_800CCF20:
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void h4m_load_() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    lis r5, lbl_802231E8@ha
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    mr r31, r3
    addi r3, r5, lbl_802231E8@l
    lha r0, 0xe(r3)
    cmpwi r0, 0x0
    bne lbl_800CCF78
    cmpwi r4, 0x0
    beq lbl_800CCF78
    li r0, 0x0
    stw r0, lbl_80277270(r13)
    b lbl_800CCF80
lbl_800CCF78:
    li r0, 0x3e8
    stw r0, lbl_80277270(r13)
lbl_800CCF80:
    lis r3, lbl_80240358@ha
    li r0, 0x0
    stw r0, lbl_80240358@l(r3)
    bl DVDCheckDisk
    lis r4, fn_800CC884@ha
    mr r3, r31
    addi r8, r4, fn_800CC884@l
    addi r10, r1, 0x8
    li r4, 0xd
    li r5, 0x18
    li r6, 0x2000
    li r7, -0x1
    li r9, 0x0
    bl fn_800CAC08
    lis r4, lbl_80240358@ha
    cmplwi r3, 0x0
    stw r3, lbl_80240358@l(r4)
    bne lbl_800CCFD8
    bl fn_800CCDB0
    bl fn_800CD0AC
    li r3, 0x0
    b lbl_800CD098
lbl_800CCFD8:
    li r4, 0x0
    bl fn_800CAC00
    lis r3, lbl_80222BA8@ha
    li r4, 0xb40
    addi r3, r3, lbl_80222BA8@l
    bl F_LoadMalloc
    lis r4, lbl_80240358@ha
    cmplwi r3, 0x0
    addi r31, r4, lbl_80240358@l
    stw r3, 0x264(r31)
    bne lbl_800CD01C
    lis r3, lbl_80201F10@ha
    lis r5, lbl_80201F24@ha
    addi r3, r3, lbl_80201F10@l
    li r4, 0x116
    addi r5, r5, lbl_80201F24@l
    bl __assert
lbl_800CD01C:
    lwz r3, 0x264(r31)
    li r4, 0x0
    li r5, 0xb40
    bl memset
    lwz r5, 0x264(r31)
    lis r3, lbl_80240358@ha
    addi r7, r3, lbl_80240358@l
    li r4, 0x0
    addi r6, r5, 0x3c0
    addi r0, r5, 0x780
    stw r5, 0x258(r7)
    lis r3, fn_800CCBAC@ha
    li r5, 0x0
    stw r4, 0x250(r7)
    addi r4, r3, fn_800CCBAC@l
    lwz r3, 0x0(r7)
    stw r6, 0x25c(r7)
    stw r0, 0x260(r7)
    bl fn_800CAB6C
    lis r3, lbl_80240358@ha
    li r6, 0x0
    addi r5, r3, lbl_80240358@l
    li r3, 0x1
    lwz r4, 0x8(r5)
    stw r6, 0x3c(r5)
    addi r0, r4, 0x1
    stw r6, 0x4(r5)
    stw r6, 0x44(r5)
    stw r6, 0x40(r5)
    stw r6, 0x10(r5)
    stw r0, 0x8(r5)
lbl_800CD098:
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_800CD0AC() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r3, lbl_80240358@ha
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    addi r31, r3, lbl_80240358@l
    lbz r0, 0x48(r31)
    cmplwi r0, 0x2
    bne lbl_800CD0D8
    li r3, 0x1
    b lbl_800CD168
lbl_800CD0D8:
    lwz r0, 0x8(r31)
    cmpwi r0, 0x2
    bge lbl_800CD0EC
    li r3, 0x1
    b lbl_800CD168
lbl_800CD0EC:
    lwz r4, 0x28c(r31)
    cmplwi r4, 0x0
    beq lbl_800CD10C
    lis r3, lbl_80222BA8@ha
    addi r3, r3, lbl_80222BA8@l
    bl SLIB_M_Free__FUlPv
    li r0, 0x0
    stw r0, 0x28c(r31)
lbl_800CD10C:
    lis r3, lbl_80240358@ha
    addi r4, r3, lbl_80240358@l
    lwz r3, 0x0(r4)
    cmplwi r3, 0x0
    beq lbl_800CD13C
    li r0, 0x1
    stw r0, 0x4(r4)
    li r4, 0x0
    bl fn_800CAB78
    lis r3, lbl_80240358@ha
    li r0, 0x0
    stw r0, lbl_80240358@l(r3)
lbl_800CD13C:
    lis r3, lbl_80240358@ha
    lis r4, lbl_8022342C@ha
    addi r6, r3, lbl_80240358@l
    li r3, 0x1
    addi r4, r4, lbl_8022342C@l
    lwz r5, 0x10(r6)
    lwz r0, 0xc74(r4)
    addi r5, r5, 0x1
    rlwinm r0, r0, 0, 23, 21
    stw r5, 0x10(r6)
    stw r0, 0xc74(r4)
lbl_800CD168:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800CD17C() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r4, lbl_8022342C@ha
    lis r3, lbl_80240358@ha
    stw r0, 0x14(r1)
    addi r6, r4, lbl_8022342C@l
    li r4, 0x0
    addi r3, r3, lbl_80240358@l
    stw r31, 0xc(r1)
    li r5, 0x15b0
    stw r30, 0x8(r1)
    lwz r0, 0xc74(r6)
    ori r0, r0, 0x200
    stw r0, 0xc74(r6)
    bl memset
    lis r4, fn_800CC714@ha
    li r3, 0x13
    addi r4, r4, fn_800CC714@l
    li r5, 0xc
    bl TskSetPrevMalloc
    cmplwi r3, 0x0
    beq lbl_800CD1F8
    lis r4, lbl_80240358@ha
    li r0, 0x0
    addi r5, r4, lbl_80240358@l
    addi r4, r5, 0x14
    stw r4, 0x0(r3)
    addi r4, r5, 0x40
    stw r4, 0x4(r3)
    stw r0, 0x8(r3)
    stw r3, 0x15a8(r5)
lbl_800CD1F8:
    lis r3, fn_800CC6E8@ha
    addi r3, r3, fn_800CC6E8@l
    bl fn_800CA124
    lis r3, fn_800CC6BC@ha
    addi r3, r3, fn_800CC6BC@l
    bl fn_800CA11C
    lis r3, GXNtsc480IntDf@ha
    lis r5, lbl_80240358@ha
    addi r4, r3, GXNtsc480IntDf@l
    li r6, 0x280
    lhz r9, 0x4(r4)
    addi r8, r5, lbl_80240358@l
    li r5, 0x1e0
    lhz r10, 0x8(r4)
    addi r0, r9, 0xf
    li r7, 0x0
    rlwinm r4, r0, 0, 16, 27
    stw r7, 0x24c(r8)
    mullw r0, r6, r5
    lis r3, lbl_80222BA8@ha
    stw r9, 0x274(r8)
    addi r3, r3, lbl_80222BA8@l
    stw r10, 0x278(r8)
    mullw r7, r4, r10
    slwi r4, r0, 2
    stw r6, 0x34(r8)
    addi r0, r4, 0x3f
    stw r5, 0x38(r8)
    clrrwi r30, r0, 6
    slwi r0, r7, 1
    stw r0, 0x270(r8)
    addi r4, r30, 0x40
    bl F_LoadMalloc
    lis r4, lbl_80240358@ha
    cmplwi r3, 0x0
    addi r31, r4, lbl_80240358@l
    stw r3, 0x288(r31)
    stw r3, 0x28c(r31)
    bne lbl_800CD2AC
    lis r3, lbl_80201F10@ha
    lis r5, lbl_80201F3C@ha
    addi r3, r3, lbl_80201F10@l
    li r4, 0x89
    addi r5, r5, lbl_80201F3C@l
    bl __assert
lbl_800CD2AC:
    lwz r3, 0x288(r31)
    mr r5, r30
    li r4, 0x0
    addi r0, r3, 0x3f
    clrrwi r3, r0, 6
    stw r3, 0x288(r31)
    bl memset
    lwz r3, 0x288(r31)
    mr r4, r30
    bl DCFlushRangeNoSync
    lis r3, lbl_80240358@ha
    li r4, 0x0
    addi r3, r3, lbl_80240358@l
    li r5, 0x1000
    addi r3, r3, 0x5a8
    bl memset
    lis r4, lbl_80240358@ha
    lis r3, fn_800CCC20@ha
    addi r6, r4, lbl_80240358@l
    li r5, 0x0
    addi r31, r6, 0x290
    addi r4, r3, fn_800CCC20@l
    mr r3, r31
    addi r6, r6, 0x15a8
    li r7, 0x1000
    li r8, 0x8
    li r9, 0x1
    bl OSCreateThread
    cmpwi r3, 0x0
    bne lbl_800CD33C
    bne lbl_800CD33C
    lis r3, lbl_80201F10@ha
    li r4, 0x95
    addi r3, r3, lbl_80201F10@l
    la r5, lbl_80279964(r2)
    bl __assert
lbl_800CD33C:
    mr r3, r31
    bl OSResumeThread
    lis r3, lbl_80240358@ha
    li r5, 0x1
    addi r4, r3, lbl_80240358@l
    li r0, 0x0
    stw r5, 0x8(r4)
    li r3, 0x1
    stw r0, 0x10(r4)
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void call_DVDGetCommandBlockStatus() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    bl DVDGetCommandBlockStatus
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800CD398() {
    nofralloc
    lwz r3, 0x54(r3)
    blr
}

asm void fn_800CD3A0() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r4
    stw r30, 0x8(r1)
    mr r30, r3
    lwz r0, 0x64(r3)
    cmpwi r0, -0x1
    bne lbl_800CD3D0
    li r3, 0x0
    b lbl_800CD4D8
lbl_800CD3D0:
    lwz r0, 0x54(r30)
    cmplw r31, r0
    bne lbl_800CD3E4
    li r3, 0x1
    b lbl_800CD4D8
lbl_800CD3E4:
    lwz r0, 0x60(r30)
    cmplw r0, r31
    ble lbl_800CD424
    lwz r0, 0x54(r30)
    cmplw r31, r0
    blt lbl_800CD424
    lwz r0, 0x54(r30)
    mr r5, r30
    li r3, 0x0
    subf r30, r0, r31
    mr r4, r30
    bl fn_800CD4F0
    subf r0, r30, r3
    cntlzw r0, r0
    srwi r3, r0, 5
    b lbl_800CD4D8
lbl_800CD424:
    li r0, 0x1
    stw r0, 0x68(r30)
    b lbl_800CD438
lbl_800CD430:
    mr r3, r30
    bl fn_800CD8C8
lbl_800CD438:
    lwz r0, 0x64(r30)
    cmpwi r0, 0x0
    beq lbl_800CD430
    lis r3, 0xaaab
    lis r4, 0x2
    subi r0, r3, 0x5555
    lis r3, 0x3e10
    mulhwu r6, r0, r31
    li r7, 0x0
    stw r7, 0x68(r30)
    addi r5, r4, -0x8000
    subi r3, r3, 0x7c1f
    lis r0, 0x21
    srwi r6, r6, 16
    lwz r4, 0x40(r30)
    mullw r5, r6, r5
    mulhwu r3, r3, r5
    srwi r3, r3, 19
    mullw r0, r3, r0
    subf r0, r0, r5
    add r0, r4, r0
    stw r0, 0x44(r30)
    stw r5, 0x54(r30)
    stw r7, 0x58(r30)
    stw r5, 0x60(r30)
    lwz r0, 0x64(r30)
    cmpwi r0, 0x2
    bne lbl_800CD4B0
    li r0, 0x1
    stw r0, 0x64(r30)
lbl_800CD4B0:
    subf r31, r5, r31
    mr r5, r30
    mr r4, r31
    li r3, 0x0
    bl fn_800CD4F0
    cmpw r31, r3
    beq lbl_800CD4D4
    li r3, 0x0
    b lbl_800CD4D8
lbl_800CD4D4:
    li r3, 0x1
lbl_800CD4D8:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800CD4F0() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stmw r27, 0xc(r1)
    mr r30, r4
    mr r31, r5
    li r28, 0x0
    mr r29, r3
    b lbl_800CD604
lbl_800CD514:
    lwz r3, 0x54(r31)
    subf r4, r28, r30
    lwz r0, 0x60(r31)
    subf r27, r3, r0
    cmpw r27, r4
    ble lbl_800CD530
    mr r27, r4
lbl_800CD530:
    mr r3, r31
    bl fn_800CD8C8
    lwz r0, 0x64(r31)
    cmpwi r0, 0x1
    bne lbl_800CD54C
    mr r3, r31
    bl fn_800CD9F4
lbl_800CD54C:
    lwz r0, 0x64(r31)
    cmpwi r0, -0x1
    bne lbl_800CD560
    li r3, -0x1
    b lbl_800CD640
lbl_800CD560:
    lwz r0, lbl_80277278(r13)
    cmpwi r0, 0x0
    beq lbl_800CD578
    mr r3, r31
    bl call_DVDCancel
    li r27, 0x0
lbl_800CD578:
    cmpwi r27, 0x0
    ble lbl_800CD604
    cmplwi r29, 0x0
    bne lbl_800CD5B0
    lwz r0, 0x44(r31)
    lwz r4, 0x48(r31)
    add r0, r0, r27
    lwz r3, 0x40(r31)
    cmplw r0, r4
    blt lbl_800CD5A8
    subf r0, r4, r0
    add r0, r3, r0
lbl_800CD5A8:
    stw r0, 0x44(r31)
    b lbl_800CD5F4
lbl_800CD5B0:
    add r6, r29, r27
    lwz r3, 0x44(r31)
    subf r0, r29, r6
    lwz r4, 0x40(r31)
    lwz r5, 0x48(r31)
    mtctr r0
    cmplw r29, r6
    bge lbl_800CD5F0
lbl_800CD5D0:
    lbz r0, 0x0(r3)
    addi r3, r3, 0x1
    cmplw r3, r5
    stb r0, 0x0(r29)
    addi r29, r29, 0x1
    bne lbl_800CD5EC
    mr r3, r4
lbl_800CD5EC:
    bdnz lbl_800CD5D0
lbl_800CD5F0:
    stw r3, 0x44(r31)
lbl_800CD5F4:
    lwz r0, 0x54(r31)
    add r28, r28, r27
    add r0, r0, r27
    stw r0, 0x54(r31)
lbl_800CD604:
    cmpw r28, r30
    blt lbl_800CD514
    lwz r0, 0x64(r31)
    cmpwi r0, 0x1
    bne lbl_800CD620
    mr r3, r31
    bl fn_800CD9F4
lbl_800CD620:
    lwz r0, 0x64(r31)
    cmpwi r0, -0x1
    bne lbl_800CD634
    li r3, -0x1
    b lbl_800CD640
lbl_800CD634:
    mr r3, r31
    bl fn_800CD8C8
    mr r3, r28
lbl_800CD640:
    lmw r27, 0xc(r1)
    lwz r0, 0x24(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_800CD654() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r3
    bl fn_800CD8C8
    lwz r0, 0x64(r31)
    lwz r31, 0xc(r1)
    cntlzw r0, r0
    srwi r3, r0, 5
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800CD68C() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r3
    bl fn_800CD8C8
    b lbl_800CD6C4
lbl_800CD6A8:
    lwz r0, lbl_80277278(r13)
    cmpwi r0, 0x0
    beq lbl_800CD6BC
    mr r3, r31
    bl call_DVDCancel
lbl_800CD6BC:
    mr r3, r31
    bl fn_800CD8C8
lbl_800CD6C4:
    lwz r0, 0x64(r31)
    cmpwi r0, 0x0
    beq lbl_800CD6A8
    mr r3, r31
    bl DVDClose
    lwz r3, 0x3c(r31)
    bl fn_800CA12C
    mr r3, r31
    bl fn_800CA12C
    lwz r0, lbl_80277278(r13)
    lwz r31, 0xc(r1)
    cntlzw r0, r0
    srwi r3, r0, 5
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800CD708() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stmw r27, 0xc(r1)
    mr r27, r3
    mr r29, r4
    mr r30, r5
    mr r31, r6
    lwz r0, lbl_80277278(r13)
    cmpwi r0, 0x0
    beq lbl_800CD73C
    li r3, 0x0
    b lbl_800CD8B4
lbl_800CD73C:
    li r3, 0x80
    bl fn_800CA154
    mr. r28, r3
    bne lbl_800CD754
    li r3, 0x0
    b lbl_800CD8B4
lbl_800CD754:
    lis r3, 0x21
    addi r3, r3, 0x80
    bl fn_800CA154
    cmplwi r3, 0x0
    stw r3, 0x3c(r28)
    bne lbl_800CD77C
    mr r3, r28
    bl fn_800CA12C
    li r3, 0x0
    b lbl_800CD8B4
lbl_800CD77C:
    lwz r3, 0x3c(r28)
    li r4, 0x0
    addi r0, r3, 0x40
    clrrwi r0, r0, 6
    stw r0, 0x40(r28)
    lwz r5, 0x40(r28)
    addis r6, r5, 0x21
    addi r3, r6, 0x3
    subf r3, r5, r3
    cmplw r5, r6
    srwi r3, r3, 2
    bge lbl_800CD7F8
    srwi. r0, r3, 3
    mtctr r0
    beq lbl_800CD7E8
lbl_800CD7B8:
    stw r4, 0x0(r5)
    stw r4, 0x4(r5)
    stw r4, 0x8(r5)
    stw r4, 0xc(r5)
    stw r4, 0x10(r5)
    stw r4, 0x14(r5)
    stw r4, 0x18(r5)
    stw r4, 0x1c(r5)
    addi r5, r5, 0x20
    bdnz lbl_800CD7B8
    andi. r3, r3, 0x7
    beq lbl_800CD7F8
lbl_800CD7E8:
    mtctr r3
lbl_800CD7EC:
    stw r4, 0x0(r5)
    addi r5, r5, 0x4
    bdnz lbl_800CD7EC
lbl_800CD7F8:
    lwz r3, 0x40(r28)
    lis r4, 0x21
    bl DCFlushRange
    mr r3, r27
    mr r4, r28
    bl DVDOpen
    cmpwi r3, 0x0
    bne lbl_800CD830
    lwz r3, 0x3c(r28)
    bl fn_800CA12C
    mr r3, r28
    bl fn_800CA12C
    li r3, 0x0
    b lbl_800CD8B4
lbl_800CD830:
    lwz r4, 0x40(r28)
    li r5, 0x0
    li r0, 0x1
    mr r3, r28
    stw r4, 0x44(r28)
    lwz r4, 0x40(r28)
    addis r4, r4, 0x21
    stw r4, 0x48(r28)
    stw r5, 0x4c(r28)
    lwz r4, 0x34(r28)
    stw r4, 0x50(r28)
    stw r5, 0x54(r28)
    stw r5, 0x58(r28)
    stw r5, 0x60(r28)
    stw r0, 0x64(r28)
    stw r5, 0x68(r28)
    lwz r0, 0x34(r28)
    stw r0, 0x50(r28)
    stw r29, 0x6c(r28)
    stw r30, 0x70(r28)
    stw r31, 0x74(r28)
    bl fn_800CD9F4
    cmpwi r3, 0x0
    bne lbl_800CD8A8
    lwz r3, 0x3c(r28)
    bl fn_800CA12C
    mr r3, r28
    bl fn_800CA12C
    li r3, 0x0
    b lbl_800CD8B4
lbl_800CD8A8:
    mr r3, r28
    bl fn_800CD8C8
    mr r3, r28
lbl_800CD8B4:
    lmw r27, 0xc(r1)
    lwz r0, 0x24(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_800CD8C8() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    stw r30, 0x18(r1)
    stw r29, 0x14(r1)
    mr r29, r3
    bl OSDisableInterrupts
    mr r0, r3
    mr r3, r29
    mr r30, r0
    bl DVDGetCommandBlockStatus
    lwz r0, 0x4c(r29)
    mr r31, r3
    cmpw r31, r0
    bne lbl_800CD914
    mr r3, r30
    bl OSRestoreInterrupts
    b lbl_800CD940
lbl_800CD914:
    stw r31, 0x4c(r29)
    mr r3, r30
    bl OSRestoreInterrupts
    lwz r12, 0x6c(r29)
    cmplwi r12, 0x0
    beq lbl_800CD940
    mr r5, r31
    lwz r3, 0x70(r29)
    lwz r4, 0x74(r29)
    mtctr r12
    bctrl
lbl_800CD940:
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_800CD95C() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r4
    stw r30, 0x8(r1)
    mr r30, r3
    mr r3, r31
    bl fn_800CD8C8
    lwz r0, 0x64(r31)
    cmpwi r0, 0x0
    bne lbl_800CD9DC
    cmpwi r30, 0x0
    bge lbl_800CD9A0
    li r0, -0x1
    stw r0, 0x64(r31)
    b lbl_800CD9DC
lbl_800CD9A0:
    lwz r3, 0x60(r31)
    lwz r0, 0x58(r31)
    subf r0, r3, r0
    cmplw r30, r0
    bne lbl_800CD9DC
    lwz r0, lbl_80277278(r13)
    cmpwi r0, 0x0
    beq lbl_800CD9CC
    li r0, -0x1
    stw r0, 0x64(r31)
    b lbl_800CD9DC
lbl_800CD9CC:
    lwz r0, 0x58(r31)
    mr r3, r31
    stw r0, 0x60(r31)
    bl fn_800CD9F4
lbl_800CD9DC:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800CD9F4() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r3
    lwz r0, 0x68(r3)
    cmpwi r0, 0x0
    beq lbl_800CDA24
    li r0, 0x1
    li r3, 0x0
    stw r0, 0x64(r31)
    b lbl_800CDB1C
lbl_800CDA24:
    lwz r0, 0x60(r31)
    lwz r6, 0x50(r31)
    cmplw r0, r6
    blt lbl_800CDA44
    li r0, 0x2
    li r3, 0x0
    stw r0, 0x64(r31)
    b lbl_800CDB1C
lbl_800CDA44:
    lwz r4, 0x54(r31)
    lis r3, 0xaaab
    subi r0, r3, 0x5555
    lis r3, 0x2
    mulhwu r0, r0, r4
    lwz r5, 0x60(r31)
    addi r4, r3, -0x8000
    srwi r0, r0, 16
    mullw r3, r0, r4
    addis r0, r3, 0x21
    cmplw r5, r0
    blt lbl_800CDA84
    li r0, 0x1
    li r3, 0x0
    stw r0, 0x64(r31)
    b lbl_800CDB1C
lbl_800CDA84:
    lwz r0, 0x60(r31)
    subf r5, r0, r6
    cmplw r5, r4
    ble lbl_800CDA9C
    mr r5, r4
    b lbl_800CDAA4
lbl_800CDA9C:
    addi r5, r5, 0x1f
    clrrwi r5, r5, 5
lbl_800CDAA4:
    lis r3, 0x3e10
    lwz r9, 0x60(r31)
    subi r0, r3, 0x7c1f
    lis r6, 0x21
    mulhwu r8, r0, r9
    lis r3, fn_800CD95C@ha
    lwz r4, 0x40(r31)
    li r0, 0x0
    addi r7, r3, fn_800CD95C@l
    mr r3, r31
    srwi r8, r8, 19
    mullw r6, r8, r6
    li r8, 0x2
    subf r9, r6, r9
    add r4, r4, r9
    stw r4, 0x5c(r31)
    lwz r4, 0x60(r31)
    add r4, r4, r5
    stw r4, 0x58(r31)
    stw r0, 0x64(r31)
    lwz r4, 0x5c(r31)
    lwz r6, 0x60(r31)
    bl DVDReadAsyncPrio
    cmpwi r3, 0x0
    bne lbl_800CDB18
    li r0, -0x1
    li r3, 0x0
    stw r0, 0x64(r31)
    b lbl_800CDB1C
lbl_800CDB18:
    li r3, 0x1
lbl_800CDB1C:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void call_DVDCancel() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    bl DVDCancel
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

#else
/* RKO (27/09/26 15:47) — T5.39: C del port de los accesores (el reproductor y las esperas con alarma, sin portar). */
#include "game/slib.h"

extern gs32 lbl_802769B0, lbl_802769B4;
extern u8 lbl_80240358[];           /* estado del reproductor */

void fn_800CC4F4(s32 a, s32 b) {
    lbl_802769B0.v = a;
    lbl_802769B4.v = b;
}

/* ¿hay vídeo en curso? (siempre 0) */
s32 fn_800CC500(void) { return 0; }
void* fn_800CC508(void) { return lbl_80240358 + 0x14; }
/* RKO (23/11/26 18:48) — T8.23 (B): «lwz 0x38/0x34; clrlwi 16»: la mitad BAJA del u32 (fn_800CD17C/fn_800CCC20 guardan 640/480 con stw); antes se
 * leía el u16 de +0x38/+0x34, la mitad alta (0): d_put (fn_80085D44) pintaba el vídeo de 0×0. */
u16 fn_800CC518(void) { return (u16)((gu32*)(lbl_80240358 + 0x38))->v; }
u16 fn_800CC52C(void) { return (u16)((gu32*)(lbl_80240358 + 0x34))->v; }
s32 fn_800CC540(void) { return ((gs32*)(lbl_80240358 + 0x288))->v; }
void fn_800CC6BC(void* p) { SLIB_M_Free(GADDR(lbl_80222BA8), p); }
void* fn_800CC6E8(u32 size) { return F_LoadMalloc(lbl_80222BA8, size); }

/* RKO (23/11/26 13:43) — T8.22 (D): EL ANILLO DE DVD del reproductor (0x800CD384-0x800CDB50, 11 funciones), desde el asm de arriba.
 * El hilo decodificador (fn_800CB120, HVQM4PlayerEx.c) lee el .h4m con fn_800CD4F0/fn_800CD3A0; por debajo, un anillo de 0x210000 B
 * (22 trozos de 0x18000) que se llena con DVDReadAsyncPrio y su callback fn_800CD95C, que encadena la lectura siguiente (port/src/os/dvd.c:
 * el callback llega desde una OSAlarm en tiempo virtual y nunca es recursivo). El objeto del anillo (0x80 B de fn_800CA154) lleva el
 * DVDFileInfo en +0, así que el puntero del anillo es también el del fichero y el del bloque de comando (DVDGetCommandBlockStatus,
 * DVDCancel). Estado entero en RAM de consola (decisión 16); los campos del DVDFileInfo (+0x30 inicio, +0x34 longitud, +0x38 callback)
 * los escribe y lee el SO del port como en el resto del juego (game/sdk.h, nativos). Las esperas (fn_800CD3A0, fn_800CD4F0,
 * fn_800CD68C) sondean fn_800CD8C8 como la consola: en el port, OSRestoreInterrupts gasta busy ticks y deja pasar las alarmas del disco.
 * lbl_80277278 (.sbss, «cancelar») no la escribe nadie en el DOL (grep del asm): las ramas que la miran son las de la consola, sin uso. */
#include "game/sdk.h"
#include "game/hvqm4player.h"           /* el contrato de T8.22: las firmas de las 7 que usa el reproductor y fn_800CA154/12C */

int OSDisableInterrupts(void);          /* os/gos.h */
int OSRestoreInterrupts(int level);
s32 DVDCancel(void* block);             /* os/dvd.c */
void fn_800CD8C8(void* anillo);
s32 fn_800CD9F4(void* anillo);
void fn_800CD95C(s32 res, DVDFileInfo* fi);
s32 call_DVDCancel(void* anillo);
extern gs32 lbl_80277278;

#define HVQ_ANILLO_TAM   0x210000u /* addis 0x21 */
#define HVQ_ANILLO_TROZO 0x18000u  /* lis 2; addi -0x8000 (las divisiones por mulhwu de 0xAAAAAAAB >> 16 y 0x3E0F83E1 >> 19: exactas en
                                    * los 2^32 valores, comprobado) */

typedef struct DISC_STRUCT HvqAnillo {
    u8 fi[0x3C];        /* 0x00 DVDFileInfo (bloque de comando 0x30, inicio, longitud, callback) */
    gmem_u32 mem;       /* 0x3C bloque de fn_800CA154(0x210080) */
    gmem_u32 buf;       /* 0x40 el anillo: mem + 0x40 alineado a 64 */
    gmem_u32 rd;        /* 0x44 puntero de lectura dentro del anillo */
    gmem_u32 fin;       /* 0x48 buf + 0x210000 */
    s32 st_ult;         /* 0x4C último estado del bloque visto por fn_800CD8C8 */
    u32 tam;            /* 0x50 longitud del fichero */
    u32 pos;            /* 0x54 posición del fichero ya entregada (fn_800CD398) */
    u32 pend_fin;       /* 0x58 posición del fichero donde acaba la lectura en vuelo */
    gmem_u32 pend_dst;  /* 0x5C destino de la lectura en vuelo */
    u32 leido;          /* 0x60 posición del fichero hasta la que el anillo está lleno */
    s32 estado;         /* 0x64 1 = hay que pedir, 0 = lectura en vuelo, 2 = fin del fichero, -1 = error */
    s32 buscando;       /* 0x68 fn_800CD3A0 espera a la lectura en vuelo: no pedir otra */
    gmem_u32 cb;        /* 0x6C callback de cambio de estado (cb_a, cb_b, estado), dirección de consola */
    gmem_u32 cb_a;      /* 0x70 */
    u32 cb_b;           /* 0x74 */
    u8 pad[8];          /* 0x78 */
} HvqAnillo;
GMEM_ASSERT_SIZE(HvqAnillo, 0x80);

s32 call_DVDGetCommandBlockStatus(void* anillo) { return DVDGetCommandBlockStatus((DVDFileInfo*)anillo); }

u32 fn_800CD398(void* anillo) { return ((HvqAnillo*)anillo)->pos; }

/* sondeo: si el estado del bloque cambió, lo apunta y avisa al callback (fuera de la sección sin interrupciones, como el asm) */
void fn_800CD8C8(void* anillo) {
    HvqAnillo* a = (HvqAnillo*)anillo;
    int e = OSDisableInterrupts();
    s32 st = DVDGetCommandBlockStatus((DVDFileInfo*)anillo);

    if (st == a->st_ult) {
        OSRestoreInterrupts(e);
        return;
    }
    a->st_ult = st;
    OSRestoreInterrupts(e);
    if (a->cb != 0) GFNCALL(void (*)(void*, u32, s32), a->cb)(GP_RAW(void, a->cb_a), a->cb_b, st);
}

/* pide el trozo siguiente (≤ 0x18000 B, el último redondeado a 32) si cabe en el anillo; 1 si lo pidió */
s32 fn_800CD9F4(void* anillo) {
    HvqAnillo* a = (HvqAnillo*)anillo;
    u32 n;

    if (a->buscando != 0) {
        a->estado = 1;
        return 0;
    }
    if (a->leido >= a->tam) {
        a->estado = 2;
        return 0;
    }
    if (a->leido >= a->pos / HVQ_ANILLO_TROZO * HVQ_ANILLO_TROZO + HVQ_ANILLO_TAM) { /* lleno: el trozo de pos aún no se ha leído entero */
        a->estado = 1;
        return 0;
    }
    n = a->tam - a->leido;
    if (n > HVQ_ANILLO_TROZO) n = HVQ_ANILLO_TROZO;
    else n = (n + 0x1F) & ~0x1Fu;
    a->pend_dst = a->buf + a->leido % HVQ_ANILLO_TAM;
    a->pend_fin = a->leido + n;
    a->estado = 0;
    if (!DVDReadAsyncPrio((DVDFileInfo*)anillo, DP(void, a->pend_dst), (s32)n, (s32)a->leido, (void*)fn_800CD95C, 2)) {
        a->estado = -1;
        return 0;
    }
    return 1;
}

/* callback de DVDReadAsyncPrio: si la lectura en vuelo llegó entera, la da por buena y pide la siguiente */
void fn_800CD95C(s32 res, DVDFileInfo* fi) {
    HvqAnillo* a = (HvqAnillo*)(void*)fi;

    fn_800CD8C8((void*)a);
    if (a->estado != 0) return;
    if (res < 0) {
        a->estado = -1;
        return;
    }
    if ((u32)res != a->pend_fin - a->leido) return;
    if (lbl_80277278.v != 0) {
        a->estado = -1;
        return;
    }
    a->leido = a->pend_fin;
    fn_800CD9F4((void*)a);
}

/* lee n bytes en dst (dst == NULL: los salta); espera sondeando a que lleguen. Devuelve n o -1 si el disco falla */
s32 fn_800CD4F0(void* dst, u32 nu, void* anillo) {
    HvqAnillo* a = (HvqAnillo*)anillo;
    s32 n = (s32)nu; /* cmpw: con signo */
    gmem_u32 d = GA_RAW(dst); /* avanza con la copia, como r29: la comprobación de NULL mira el valor actual */
    s32 hecho = 0, k;

    while (hecho < n) {
        k = (s32)(a->leido - a->pos);
        if (k > n - hecho) k = n - hecho;
        fn_800CD8C8((void*)a);
        if (a->estado == 1) fn_800CD9F4((void*)a);
        if (a->estado == -1) return -1;
        if (lbl_80277278.v != 0) {
            call_DVDCancel((void*)a);
            k = 0;
        }
        if (k <= 0) continue;
        if (d == 0) {
            gmem_u32 r = a->rd + (u32)k;
            if (r >= a->fin) r = r - a->fin + a->buf;
            a->rd = r;
        } else {
            gmem_u32 r = a->rd, fin = a->fin, buf = a->buf;
            if (d < d + (u32)k) { /* cmplw: sin copia si dst + k da la vuelta */
                u32 queda = (u32)k;
                while (queda) { /* por tramos hasta el final del anillo; byte a byte hacia delante, como lbz/stb */
                    u32 c = r < fin && fin - r < queda ? fin - r : queda;
                    const u8* s = DP(u8, r);
                    u8* t = DP(u8, d);
                    (void)DP(u8, r + c - 1), (void)DP(u8, d + c - 1);
                    for (u32 i = 0; i < c; i++) t[i] = s[i];
                    r += c, d += c, queda -= c;
                    if (r == fin) r = buf;
                }
            }
            a->rd = r;
        }
        a->pos += (u32)k;
        hecho += k;
    }
    if (a->estado == 1) fn_800CD9F4((void*)a);
    if (a->estado == -1) return -1;
    fn_800CD8C8((void*)a);
    return hecho;
}

/* buscar: hacia delante dentro de lo ya leído, saltando; si no, vacía el anillo y vuelve a leer desde el trozo de pos. 1 si llegó */
u32 fn_800CD3A0(void* anillo, u32 pos) {
    HvqAnillo* a = (HvqAnillo*)anillo;
    u32 base;
    s32 n;

    if (a->estado == -1) return 0;
    if (pos == a->pos) return 1;
    if (a->leido > pos && pos >= a->pos) {
        n = (s32)(pos - a->pos);
        return fn_800CD4F0(NULL, (u32)n, (void*)a) == n;
    }
    a->buscando = 1;
    while (a->estado == 0) fn_800CD8C8((void*)a);
    base = pos / HVQ_ANILLO_TROZO * HVQ_ANILLO_TROZO;
    a->buscando = 0;
    a->rd = a->buf + base % HVQ_ANILLO_TAM;
    a->pos = base;
    a->pend_fin = 0;
    a->leido = base;
    if (a->estado == 2) a->estado = 1;
    n = (s32)(pos - base);
    return fn_800CD4F0(NULL, (u32)n, (void*)a) == n;
}

/* 1 si hay una lectura en vuelo */
u32 fn_800CD654(void* anillo) {
    fn_800CD8C8(anillo);
    return ((HvqAnillo*)anillo)->estado == 0;
}

/* cerrar: espera a la lectura en vuelo, cierra y libera; 1 si no se canceló */
u32 fn_800CD68C(void* anillo) {
    HvqAnillo* a = (HvqAnillo*)anillo;

    fn_800CD8C8((void*)a);
    while (a->estado == 0) {
        if (lbl_80277278.v != 0) call_DVDCancel((void*)a);
        fn_800CD8C8((void*)a);
    }
    DVDClose((DVDFileInfo*)anillo);
    fn_800CA12C(GP_RAW(void, a->mem));
    fn_800CA12C((void*)a);
    return lbl_80277278.v == 0;
}

/* abrir: reserva el objeto y el anillo (a 0 y DCFlushRange), DVDOpen y la primera lectura. NULL si algo falla */
void* fn_800CD708(const char* nombre, u32 cb, HVQM4Player* arg, u32 arg2) {
    HvqAnillo* a;

    if (lbl_80277278.v != 0) return NULL;
    a = (HvqAnillo*)fn_800CA154(0x80);
    if (a == NULL) return NULL;
    a->mem = GA_RAW(fn_800CA154(HVQ_ANILLO_TAM + 0x80));
    if (a->mem == 0) {
        fn_800CA12C((void*)a);
        return NULL;
    }
    a->buf = (a->mem + 0x40) & ~0x3Fu;
    memset(DP(void, a->buf), 0, HVQ_ANILLO_TAM);
    DCFlushRange(DP(void, a->buf), HVQ_ANILLO_TAM);
    if (!DVDOpen((char*)nombre, (DVDFileInfo*)(void*)a)) {
        fn_800CA12C(GP_RAW(void, a->mem));
        fn_800CA12C((void*)a);
        return NULL;
    }
    a->rd = a->buf;
    a->fin = a->buf + HVQ_ANILLO_TAM;
    a->st_ult = 0;
    a->tam = ((DVDFileInfo*)(void*)a)->length;
    a->pos = 0;
    a->pend_fin = 0;
    a->leido = 0;
    a->estado = 1;
    a->buscando = 0;
    a->cb = cb; /* dirección de consola de la función (fn_800CC884 en T8.23) */
    a->cb_a = GA_RAW(arg);
    a->cb_b = arg2;
    if (!fn_800CD9F4((void*)a)) {
        fn_800CA12C(GP_RAW(void, a->mem));
        fn_800CA12C((void*)a);
        return NULL;
    }
    fn_800CD8C8((void*)a);
    return (void*)a;
}

s32 call_DVDCancel(void* anillo) { return DVDCancel(anillo); }

/* RKO (23/11/26 18:24) — T8.23 (orq): un bloque por agente; cada uno escribe SOLO dentro del suyo (reemplazo atómico de su marcador). */
/* ==== BLOQUE A (T8.23): muestra, audio e imagen: fn_800CC714, fn_800CC97C, fn_800CCBAC, fn_800CCC20, fn_800CCD04, fn_800CCD40, fn_800CCD50 ==== */
/* RKO (23/11/26 18:35) — T8.23 (A): MUESTRA, AUDIO E IMAGEN del reproductor (bloque A), desde el asm de arriba (0x800CC714-0x800CCDB0).
 * - lbl_80240358 (0x15B0 B, `memset` en fn_800CD17C) es el estado de movie_sub: lo ve el C como HvqMovie (DISC_STRUCT, enteros
 *   big-endian y direcciones de consola en gmem_u32; decisión 16). Los campos salen del asm de las 28 de movie_sub (los usa también
 *   el bloque B, que va detrás). Nada del host se guarda en él: el callback de AI de antes (+0x24C) se guarda como dirección de consola
 *   (GFNU) y se vuelve a llamar con GFNCALL.
 * - fn_800CC97C, el callback de AI DMA del vídeo (cada 240 muestras estéreo = 0x3C0 B, 7,5 ms a 32 kHz; en el port, desde la OSAlarm de
 *   la AI DMA virtual de os/ai.c, en contexto de interrupción): con el estado (+0x3C) en 1, ≥ 3 o negativo, llena el búfer del triple
 *   búfer (+0x258[+0x250]) con los pares de la cola de PCM (fn_800CA924 saca un nodo y fn_800CAA00 devuelve el anterior), CADA muestra
 *   × lbl_80277270 / 1000 (mullw y la división con signo de mulhw por 0x10624DD3: truncada hacia 0, exacta en los 2^32 valores), el par
 *   tal cual (+0 = derecha, +2 = izquierda: el AI pone la derecha primero, docs/f8/video.md §10); con el fundido (+0x10) el volumen baja
 *   50 por callback hasta 0; el resto del búfer a ceros (palabras), DCFlushRange, AIInitDMA y el índice + 1 módulo 3 (con signo).
 * - fn_800CCBAC es el `al_listo` del reproductor (fn_800CBA88 lo llama con (p, arg) desde el hilo decodificador cuando la cola ya está
 *   llena): pone el callback de AI del vídeo (guarda el de antes, el de MusyX), lo llama una vez y AIStartDMA; fase (+8) + 1.
 * - fn_800CCC20 es el hilo de MUESTRA (prioridad 8, fn_800CD17C): por campo, si toca fotograma (fn_800CBCF8) y lo hay (fn_800CAA34), lo
 *   copia en teselas I8/IA8 (fn_800C9DCC) al búfer +0x288 que pinta la tarea, devuelve el nodo (fn_800CAB14(n, 0)) y suma los mostrados
 *   (+0x44); hasta el estado 2.
 * - fn_800CC714 es la TAREA que pinta la imagen (TskSetPrevMalloc(0x13), datos de 0xC: +0 = &G+0x14, +4 = &G+0x40, +8 fase): con fase 1 y
 *   algún fotograma mostrado, un sprite 2D de 640×480 en el modo 0x40 de d_put (Y en I8 y UV en IA8 de fn_800CC540, el TEV hace YUV→RGB:
 *   fn_80085D44, ya en C). Las primitivas (init_tpl2, fn_80084C0C, fn_80084BB4, set_tex_stretch, set_rgba, fn_80084BE4, fn_800849C0) tienen
 *   C en tex2d.c: añaden un objeto a la lista 2D, que d_put pasa a la FIFO; sin ventana la FIFO se escribe igual (hash de T7.19) y no se
 *   pinta nada. Con +0x40 = −1 (fn_800CCDB0) la tarea acaba (0xF0 → 0xF1 → TskFree).
 * - fn_800CCD04 (vivo del reproductor, 2 sin él), fn_800CCD40 (mostrados) y fn_800CCD50 (arranca el decodificador: estado 0 → 1 y quita
 *   el 0x200 de GameState+0xC74; el asm devuelve 1 y su único llamador, fn_800CC1B8, no lo lee: void en el contrato).
 * - gos_video_hook (os/pad.c, la columna de SCON4_PAD_VIDEO): un gancho del host que solo lee la RAM de consola, como gos_seed_hook en
 *   m_sys.c; NULL salvo con la columna (también en ppcdiff), así que no cambia nada de lo que hace el juego.
 * Punteros que el asm solo pasa a otras funciones (el reproductor, los nodos, los búferes): GP_RAW, sin comprobar la ventana (el asm
 * tampoco); los que se leen o escriben aquí, DP. */
#include "game/game.h"
#include "game/tsk.h"
#include "guest/ppcint.h"

typedef void (*HvqAiCallback)(void);                     /* AIDCallback (os/ai.h) */
HvqAiCallback AIRegisterDMACallback(HvqAiCallback callback);   /* os/ai.c */
void AIInitDMA(u32 start_addr, u32 length);
void AIStartDMA(void);
void init_tpl2(s32 id, u8 layer);                  /* tex2d.c */
void fn_80084C0C(s32 f);
void fn_80084BB4(s32 x, s32 y);
void set_tex_stretch(s32 w, s32 h);
void set_rgba(u32 c);
void fn_80084BE4(s32 b);
void fn_800849C0(void);
extern gs32 lbl_80277270;                          /* .sbss: volumen del vídeo (h4m_load_: 0 o 1000) */
extern void (*gos_video_hook)(u32 tipo, u32 dir, u32 bytes); /* os/pad.c: SCON4_PAD_VIDEO (NULL sin la columna; solo lee) */

typedef struct DISC_STRUCT HvqMovie {
    gmem_u32 player;      /* 0x000 HVQM4Player* (h4m_load_) */
    s32 descargado;       /* 0x004 fn_800CD0AC = 1, h4m_load_ = 0 */
    s32 fase;             /* 0x008 1 = montado (fn_800CD17C), + 1 h4m_load_, + 1 fn_800CCBAC; fn_800CCDB0/fn_800CD0AC miran ≥ 2 */
    s32 disco_error;      /* 0x00C fn_800CC884: 1 mientras hay mensaje del disco */
    s32 fundido;          /* 0x010 ≠ 0: el callback de AI baja el volumen 50 por llamada */
    u8 p014[0x20];        /* 0x014 (fn_800CC508; +0 de los datos de la tarea) */
    u32 ancho;            /* 0x034 fn_800CCC20 (fn_800CC52C lo lee: lwz + clrlwi 16) */
    u32 alto;             /* 0x038 (fn_800CC518) */
    s32 estado;           /* 0x03C 0 cargado, 1 en marcha (fn_800CCD50), 2 parar (fn_800CCDB0) */
    s32 fin_tarea;        /* 0x040 −1 = la tarea de la imagen acaba (fn_800CCDB0); +4 de los datos de la tarea */
    s32 mostrados;        /* 0x044 fotogramas mostrados (fn_800CCC20) */
    u8 parando;           /* 0x048 2 dentro de fn_800CCDB0 */
    u8 p049[0x24C - 0x49];
    gmem_u32 ai_ant;      /* 0x24C el callback de AI DMA de antes (el de MusyX), dirección de consola */
    s32 ai_idx;           /* 0x250 búfer del triple búfer que toca (0-2) */
    s32 ai_resto;         /* 0x254 bytes que le quedan al nodo de PCM en curso */
    gmem_u32 ai_buf[3];   /* 0x258 los tres búferes de 0x3C0 (h4m_load_: +0x264, +0x3C0, +0x780) */
    gmem_u32 ai_mem;      /* 0x264 el bloque de 0xB40 */
    gmem_u32 ai_pcm;      /* 0x268 la muestra siguiente del nodo en curso */
    gmem_u32 ai_nodo;     /* 0x26C H4PcmNodo* en curso (0 = ninguno) */
    u32 x270, x274, x278; /* 0x270 fn_800CD17C (GXNtsc480IntDf) */
    u8 p27c[0xC];
    gmem_u32 teselas;     /* 0x288 la imagen en teselas (alineada a 64; fn_800CC540) */
    gmem_u32 teselas_mem; /* 0x28C el bloque de F_LoadMalloc */
    u8 hilo[0x318];       /* 0x290 OSThread de fn_800CCC20 */
    u8 pila[0x1000];      /* 0x5A8 su pila (tope = +0x15A8) */
    gmem_u32 tarea;       /* 0x15A8 los datos de la tarea fn_800CC714 */
    u32 p15ac;            /* 0x15AC */
} HvqMovie;
GMEM_ASSERT_SIZE(HvqMovie, 0x15B0);
#define HVQ_MOVIE ((HvqMovie*)(void*)lbl_80240358)

typedef struct DISC_STRUCT HvqTareaImg {
    gmem_u32 p14;         /* 0x0 &lbl_80240358+0x14 */
    gmem_u32 fin;         /* 0x4 &lbl_80240358+0x40 (s32: −1 = acabar) */
    s32 fase;             /* 0x8 0 espera, 1 pinta, 0xF0/0xF1 acaba */
} HvqTareaImg;
GMEM_ASSERT_SIZE(HvqTareaImg, 0xC);

/* la tarea que pinta la imagen del vídeo (datos t, mensaje msg) */
int fn_800CC714(void* task, int msg) {
    HvqTareaImg* t = (HvqTareaImg*)task;
    HvqMovie* g = HVQ_MOVIE;
    gs32* fin;
    s32 f;

    if (msg != 0) {
        if (msg & 0x10000) {
            t->fase = 0xF0;
            return 1;
        }
        if (msg & 1) {
            t->fase = 0xF0;
            return 1;
        }
        return 0;
    }
    fin = DP(gs32, t->fin);
    if (fin->v == -1) {
        fin->v = 0;
        if (t->fase != 0xF0) {
            t->fase = 0xF0;
            return 1;
        }
    }
    if (g->disco_error == 1) return 1;
    if (g->mostrados <= 0) return 1;
    f = t->fase;
    if (f == 0xF0) {
        t->fase = 0xF1;
        TskFree(task);
    } else if (f == 0xF1) {
        TskFree(task);
    } else if (f == 1) {
        init_tpl2(0, 0);
        fn_80084C0C(6);
        fn_80084BB4((s16)lbl_802769B0.v, (s16)lbl_802769B4.v);
        set_tex_stretch(0x280, 0x1E0);
        set_rgba(0xFFFFFFFFu);
        fn_80084BE4(0x40);
        fn_800849C0();
    } else if (f == 0) {
        if (g->estado == 1) t->fase = f + 1;
    }
    return 1;
}

/* el callback de AI DMA del vídeo: un búfer de 0x3C0 B del triple búfer desde la cola de PCM, con volumen y fundido */
void fn_800CC97C(void) {
    HvqMovie* g = HVQ_MOVIE;
    s32 st = g->estado;
    gmem_u32 dst, fin;

    if (st == 0 || st == 2) return;
    dst = DP(gu32, GADDR(lbl_80240358) + 0x258u + ((u32)g->ai_idx << 2))->v; /* lwzx: el índice en 32 bits */
    fin = dst + 0x3C0u;
    while (dst < fin) {
        if (g->ai_resto <= 0) {
            H4PcmNodo* n;
            if (g->ai_nodo != 0) fn_800CAA00(GP_RAW(HVQM4Player, g->player), GP_RAW(H4PcmNodo, g->ai_nodo));
            n = fn_800CA924(GP_RAW(HVQM4Player, g->player));
            if (n == NULL) break;
            g->ai_nodo = GA_RAW(n);
            g->ai_pcm = fn_800CAA2C(n);
            g->ai_resto = (s32)fn_800CAA24(GP_RAW(H4PcmNodo, g->ai_nodo));
        }
        DP(gs16, dst)->v = (s16)((s32)((u32)(s32)DP(gs16, g->ai_pcm)->v * (u32)lbl_80277270.v) / 1000);
        DP(gs16, dst + 2)->v = (s16)((s32)((u32)(s32)DP(gs16, g->ai_pcm + 2)->v * (u32)lbl_80277270.v) / 1000);
        dst += 4;
        g->ai_pcm = g->ai_pcm + 4;
        g->ai_resto = (s32)((u32)g->ai_resto - 4);
    }
    if (g->fundido != 0) {
        s32 v = (s32)((u32)lbl_80277270.v - 0x32);
        lbl_80277270.v = v;
        if (v < 0) lbl_80277270.v = 0;
    }
    for (; dst < fin; dst += 4) DP(gu32, dst)->v = 0;
    if (gos_video_hook) gos_video_hook(1, DP(gu32, GADDR(lbl_80240358) + 0x258u + ((u32)g->ai_idx << 2))->v, 0x3C0); /* SCON4_PAD_VIDEO */
    DCFlushRange(GP_RAW(void, DP(gu32, GADDR(lbl_80240358) + 0x258u + ((u32)g->ai_idx << 2))->v), 0x3C0);
    AIInitDMA(DP(gu32, GADDR(lbl_80240358) + 0x258u + ((u32)g->ai_idx << 2))->v, 0x3C0);
    g->ai_idx = PPC_MODW((s32)((u32)g->ai_idx + 1), 3);
}

/* al_listo del reproductor (p y arg no se usan: el asm lee lbl_80240358) */
void fn_800CCBAC(HVQM4Player* p, u32 arg) {
    HvqMovie* g = HVQ_MOVIE;

    (void)p, (void)arg;
    (void)fn_800CAB24(GP_RAW(HVQM4Player, g->player)); /* samples_per_sec: el asm no usa el valor */
    g->ai_nodo = 0;
    g->ai_resto = 0;
    g->ai_ant = GFNU(AIRegisterDMACallback(fn_800CC97C));
    fn_800CC97C();
    AIStartDMA();
    g->fase = g->fase + 1;
}

/* el hilo de muestra (prioridad 8): un fotograma en teselas cada vez que toca, hasta el estado 2 */
void* fn_800CCC20(void* arg) {
    HvqMovie* g = HVQ_MOVIE;

    (void)arg;
    while (g->estado != 2) {
        if (g->player != 0 && fn_800CBCF8(GP_RAW(HVQM4Player, g->player)) != 0) {
            H4ImgNodo* n = fn_800CAA34(GP_RAW(HVQM4Player, g->player));
            if (n != NULL) {
                u32 buf = fn_800CAB1C(n), alto;
                g->ancho = fn_800CAB34(GP_RAW(HVQM4Player, g->player));
                alto = fn_800CAB2C(GP_RAW(HVQM4Player, g->player));
                g->alto = alto;
                fn_800C9DCC(GP_RAW(const u8, buf), GP_RAW(u8, g->teselas), g->ancho, alto);
                fn_800CAB14(n, 0);
                g->mostrados = g->mostrados + 1;
                if (gos_video_hook) /* SCON4_PAD_VIDEO: las teselas que pinta d_put (Y en I8 y UV en IA8 detrás) */
                    gos_video_hook(0, g->teselas, g->ancho * alto + (g->ancho >> 1) * (alto >> 1) * 2);
            }
        }
        VIWaitForRetrace();
    }
    return NULL;
}

/* el reproductor sigue vivo (fn_800CAB3C); 2 si no hay reproductor */
s32 fn_800CCD04(void) {
    HvqMovie* g = HVQ_MOVIE;

    if (g->player == 0) return 2;
    return (s32)fn_800CAB3C(GP_RAW(HVQM4Player, g->player));
}

/* fotogramas mostrados */
s32 fn_800CCD40(void) { return HVQ_MOVIE->mostrados; }

/* arranca el decodificador (una vez: estado 0 → 1) y quita el 0x200 de GameState+0xC74 (el asm devuelve 1; nadie lo lee) */
void fn_800CCD50(void) {
    HvqMovie* g = HVQ_MOVIE;

    if (g->estado != 0) return;
    fn_800CAB44(GP_RAW(HVQM4Player, g->player));
    g->estado = 1;
    lbl_8022342C.flagsC74 = lbl_8022342C.flagsC74 & ~0x200u;
}
/* ==== FIN DEL BLOQUE A ==== */

/* ==== BLOQUE B (T8.23): la máquina de estados: fn_800CC43C, fn_800CC550, fn_800CC5EC, fn_800CC614, fn_800CC698, fn_800CC884, fn_800CCDB0, h4m_load_, fn_800CD0AC, fn_800CD17C ==== */
/* RKO (23/11/26 18:30) — T8.23 (B): LA MÁQUINA DE ESTADOS del reproductor (10 funciones), desde el asm de arriba. El estado vive en
 * lbl_80240358 («hmw» en los textos de __assert del DOL; 0x15B0 B, a 0 en fn_800CD17C), en la RAM de consola y solo con enteros
 * (decisión 16); los campos, por desplazamiento (HMWB_*: el bloque A usa los mismos):
 *   +0x000 el reproductor (HVQM4Player*, fn_800CAC08)      +0x004 1 = cerrándose (fn_800CD0AC)
 *   +0x008 fase: 1 montado (fn_800CD17C), 2 abierto (h4m_load_); fn_800CCDB0/fn_800CD0AC no hacen nada con < 2
 *   +0x00C 1 = esperando a la unidad (fn_800CC884)          +0x010 contador de pasos (0 al montar/abrir, +1 al parar y al liberar)
 *   +0x014 y +0x040: los dos datos de la tarea de imagen (fn_800CC714); +0x03C estado de A (0 cargado, 1 en marcha, 2 parado)
 *   +0x034/+0x038 ancho/alto de la imagen (0x280/0x1E0)      +0x044 fotogramas mostrados       +0x048 (u8) 2 = parando (reentrada)
 *   +0x24C el callback de AI DMA de antes (dirección de consola; lo guarda fn_800CCBAC)  +0x250 índice del triple búfer de AI
 *   +0x258/+0x25C/+0x260 los 3 búferes de AI (0x3C0 B) en +0x264 (F_LoadMalloc 0xB40, «hmw.ai_buf_org»)
 *   +0x270/+0x274/+0x278 tamaño del XFB, fbWidth y xfbHeight de GXNtsc480IntDf
 *   +0x288 las teselas alineadas a 64 («hmw.pic») de +0x28C (F_LoadMalloc)   +0x290 el OSThread de fn_800CCC20 (pila +0x5A8..+0x15A8)
 *   +0x15A8 la tarea de imagen (TskSetPrevMalloc)
 * Las esperas fn_800CC550/fn_800CC614 suspenden el hilo que llama con una OSAlarm de n ms (dos alarmas en lbl_80241908 y dos hilos en
 * lbl_80277268, una para el callback del anillo y otra para fn_800CCDB0): en el port, OSSetAlarm/OSSuspendThread del SO emulado (tiempo
 * virtual) con el reloj del bus de 0x800000F8 como el asm (mulhwu por 0x10624DD3 >> 6 = / 1000, exacta en 32 bits; producto mullw). */
#include "game/game.h"
#include "game/tsk.h"

struct OSThread;
struct OSAlarm;
struct OSThread* OSGetCurrentThread(void);                         /* os/gos.h (port) */
s32 OSSuspendThread(struct OSThread* thread);
s32 OSResumeThread(struct OSThread* thread);
int OSCreateThread(struct OSThread* thread, void* (*func)(void*), void* param, void* stack, u32 stackSize, s32 priority, u16 attr);
void OSSetAlarm(struct OSAlarm* alarm, s64 tick, void (*handler)(struct OSAlarm* alarm, void* context));
void (*AIRegisterDMACallback(void (*callback)(void)))(void);       /* os/ai.h: AIDCallback (puntero del host) */
void AIStartDMA(void);
void DCFlushRangeNoSync(void* addr, u32 len);
s32 set_system_message_type(s32 estado);                           /* gfx2d2.c */
void __assert(char* file, int line, char* cond);
/* del bloque A (mismo fichero): */
int fn_800CC714(void* data, int msg);                              /* la tarea que pinta la imagen */
void* fn_800CCC20(void* arg);                                      /* el hilo de muestra (prioridad 8) */
void fn_800CCBAC(HVQM4Player* p, u32 arg);                         /* al_listo: el callback de AI DMA del vídeo */
void fn_800CC5EC(struct OSAlarm* alarm, void* context);
void fn_800CC698(struct OSAlarm* alarm, void* context);
void fn_800CC884(void* arg, u32 arg2, s32 estado);

extern gs32 lbl_80277270;          /* volumen del vídeo (0 o 1000; fn_800CC97C lo aplica) */
extern u8 lbl_80277268[];          /* .sbss 8 B: los hilos que esperan (+0 fn_800CC614, +4 fn_800CC550), direcciones de consola */
extern u8 lbl_80241908[];          /* .bss 0x50: dos OSAlarm (+0 fn_800CC614, +0x28 fn_800CC550) */
extern u8 lbl_80222E70[];          /* el mando combinado del frame (+0x28: disparos) */
extern u8 lbl_802231E8[];          /* la partida (GAME_InitSave); +0xE, s16 (lha) */
extern char lbl_80201F10[];        /* "movie_sub_HVQM.c" */
extern char lbl_80201F24[];        /* "hmw.ai_buf_org!=NULL" */
extern char lbl_80201F3C[];        /* "hmw.pic!=NULL" */
extern char lbl_80279964[];        /* "i != 0" */

#define HMWB_U32(off) (((gu32*)(lbl_80240358 + (off)))->v)
#define HMWB_S32(off) (((gs32*)(lbl_80240358 + (off)))->v)
#define HMWB_U8(off)  (lbl_80240358[(off)])
#define GS_C70 (((gs32*)lbl_8022342C.unkC70)->v)  /* el estado de la unidad (DVDGetDriveStatus) */
#define B_TICKS_MS(ms) ((u32)(ms) * ((DP(gu32, 0x800000F8u)->v >> 2) / 1000u))  /* srwi 2; mulhwu/srwi 6; mullw: en 32 bits */

/* fn_800CC43C (0xB8): START salta el vídeo si ya se han mostrado más de 10 fotogramas (fn_800CCD40) y `a` es 0 o 2 (1 = logotipos, que
 * no se saltan; < 0 o ≥ 3, tampoco): entonces ++*estado (GameState+0x4C: a «parar») y 1. START = bit 0x1000 de lbl_80222E70+0x28. */
s32 fn_800CC43C(s32 a, gs32* estado) {
    if (fn_800CCD40() <= 10) return 0;
    if (a == 1) return 0;
    if (a >= 1) {
        if (a >= 3) return 0;
    } else if (a < 0) {
        return 0;
    }
    if ((((gu32*)(lbl_80222E70 + 0x28))->v & 0x1000) == 0) return 0;
    estado->v = estado->v + 1;
    return 1;
}

/* fn_800CC550 (0x9C): duerme el hilo que llama `ms` milisegundos (alarma lbl_80241908+0x28 → fn_800CC5EC lo despierta). La usa el
 * callback del anillo (fn_800CC884) mientras la unidad da error. */
void fn_800CC550(s32 ms) {
    struct OSAlarm* al = (struct OSAlarm*)(void*)(lbl_80241908 + 0x28);
    gu32* hilo = (gu32*)(lbl_80277268 + 4);

    memset(al, 0, 0x28);
    hilo->v = GADDR(OSGetCurrentThread());
    OSSetAlarm(al, (s64)B_TICKS_MS(ms), fn_800CC5EC);   /* r5 = 0: la parte alta del OSTime */
    OSSuspendThread(DP(struct OSThread, hilo->v));
}

void fn_800CC5EC(struct OSAlarm* alarm, void* context) {
    (void)alarm, (void)context;
    OSResumeThread(DP(struct OSThread, ((gu32*)(lbl_80277268 + 4))->v));
}

/* fn_800CC614 (0x84): lo mismo con la alarma lbl_80241908+0 y el hilo de lbl_80277268+0 (fn_800CC698); la usa fn_800CCDB0. */
void fn_800CC614(s32 ms) {
    struct OSAlarm* al = (struct OSAlarm*)(void*)lbl_80241908;
    gu32* hilo = (gu32*)lbl_80277268;

    memset(al, 0, 0x28);
    hilo->v = GADDR(OSGetCurrentThread());
    OSSetAlarm(al, (s64)B_TICKS_MS(ms), fn_800CC698);
    OSSuspendThread(DP(struct OSThread, hilo->v));
}

void fn_800CC698(struct OSAlarm* alarm, void* context) {
    (void)alarm, (void)context;
    OSResumeThread(DP(struct OSThread, ((gu32*)lbl_80277268)->v));
}

/* fn_800CC884 (0xF8): el callback de cambio de estado del anillo de DVD (fn_800CD8C8: GFNCALL(cb)(cb_a, cb_b, estado)). Con un estado de
 * error del bloque (−1, 4-6 o 11): +0xC = 1, DVDCheckDisk, y mientras set_system_message_type(estado de la unidad) no sea 0, cada 30 ms
 * vuelve a mirar la unidad (GameState+0xC70), salvo que el reproductor aún no esté abierto (+8 == 1) o se esté parando (+0x10 == 1);
 * con −1 (mensaje sin espera) sale sin bajar +0xC. En el port la unidad no falla (dvd.c), pero es lo que hace el asm. */
void fn_800CC884(void* arg, u32 arg2, s32 estado) {
    s32 msg;

    (void)arg, (void)arg2;
    /* RKO (23/11/26 19:35) — T8.23 (R): «subi r0, r5, 4; cmplwi r0, 2» en u32 (estado − 4 en s32 desborda con 0x80000000: UB, y UBSan aborta) */
    if (estado != -1 && (u32)estado - 4u > 2 && estado != 11) return;
    HMWB_S32(0xC) = 1;
    DVDCheckDisk();
    GS_C70 = DVDGetDriveStatus();
    msg = set_system_message_type(GS_C70);
    while (msg != 0) {
        if (HMWB_S32(0x8) == 1) {
            msg = 0;
        } else if (HMWB_S32(0x10) == 1) {
            msg = 0;
        } else if (msg == -1) {
            set_system_message_type(GS_C70);
            return;
        } else {
            fn_800CC550(30);
            msg = set_system_message_type(GS_C70);
        }
        GS_C70 = DVDGetDriveStatus();
    }
    HMWB_S32(0xC) = 0;
}

/* fn_800CCDB0 (0x18C): parar. Una sola vez (+0x48 = 2 mientras dura) y solo si se abrió (+8 ≥ 2): +0x40 = −1, GameState+0xC74 |= 0x200,
 * TskSendMsg(0x10000), fin de la tarea de imagen (TskExecFunc), +0x10 = 1, +0x3C = 1 y +0xC = 0; con reproductor, espera (de 20 en 20 ms)
 * al primer fotograma mostrado, lo para (fn_800CA904), +0x10 + 1 y espera a que su hilo acabe (fn_800CAB3C); +0x3C = 2, devuelve el
 * callback de AI DMA de antes (y AIStartDMA) y libera los búferes de AI. Devuelve 1. */
s32 fn_800CCDB0(void) {
    u32 p;

    if (HMWB_U8(0x48) == 2) return 1;
    if (HMWB_S32(0x8) < 2) return 1;
    HMWB_S32(0x40) = -1;
    lbl_8022342C.flagsC74 = lbl_8022342C.flagsC74 | 0x200;
    TskSendMsg(0x10000);
    if (HMWB_U32(0x15A8) != 0) TskExecFunc(DP(void, HMWB_U32(0x15A8)));
    p = HMWB_U32(0x0);
    HMWB_U8(0x48) = 2;
    HMWB_S32(0x10) = 1;
    HMWB_S32(0x3C) = 1;
    HMWB_S32(0xC) = 0;
    if (p != 0) {
        while (HMWB_S32(0x44) <= 0) fn_800CC614(20);
        fn_800CA904(DP(HVQM4Player, HMWB_U32(0x0)));
        HMWB_S32(0x10) = HMWB_S32(0x10) + 1;
        while (fn_800CAB3C(DP(HVQM4Player, HMWB_U32(0x0))) != 0) fn_800CC614(20);
    }
    HMWB_S32(0x3C) = 2;
    if (HMWB_U32(0x24C) != 0) {
        AIRegisterDMACallback(GFNCALL(void (*)(void), HMWB_U32(0x24C)));
        AIStartDMA();
        HMWB_U32(0x24C) = 0;
    }
    if (HMWB_U32(0x264) != 0) {
        SLIB_M_Free(GADDR(lbl_80222BA8), DP(void, HMWB_U32(0x264)));
        HMWB_U32(0x264) = 0;
    }
    HMWB_U8(0x48) = 0;
    return 1;
}

/* h4m_load_ (0x170): abrir el fichero. Volumen 0 si lbl_802231E8+0xE (s16) es 0 y no es el logotipo de Tomy (movie != 0), si no 1000;
 * DVDCheckDisk; el reproductor (fn_800CAC08 con 13 fotogramas, prioridad 0x18, pila 0x2000, campo −1 y fn_800CC884 de callback del
 * anillo; si falla, parar y liberar y 0); sin bucle; los 3 búferes de AI (0xB40 de F_LoadMalloc, a 0); al_listo = fn_800CCBAC; +0x3C, +4,
 * +0x44, +0x40 y +0x10 a 0 y +8 + 1. El `err` de fn_800CAC08 es la local 0x8(r1), que nadie lee: a 0 en el C (el asm la deja sin
 * iniciar). Devuelve 1. */
/* RKO (23/11/26 19:16) — T8.23 (C): LA FASE DE ABRIR EL VÍDEO (decisión del usuario del 23/11/26): un tiempo virtual fijo al entrar aquí, gastado con gos_gastar
 * (os/gos.h; fuera del SO en marcha —el arnés de ppcdiff— no hace nada: es del SO del port, no del juego). En Dolphin 2606 (build/dolphin_video/
 * vid_t1.txt, ejecución t1 de T8.19) la 1.ª DVDReadAsyncPrio del anillo llega 102 469 (Tomy) / 102 493 (8ing) / 107 465 (apertura) ticks después
 * del retrace del campo en que se abre: la CPU del frame del hilo A (prioridad 14, corre antes) y de este paso del hilo B (DVDCheckDisk,
 * fn_800CAC08: reservas, HVQM4InitDecoder…, devc_open; fn_800CD708: DVDOpen busca en el FST) hasta fn_800CD9F4. vid_t1 no tiene ganchos para
 * partir el tramo, así que va entero aquí, el punto donde empieza abrir: la mediana, 102 493, menos lo que el port ya gasta en ese tramo
 * (3 072 = 3 busy ticks de 1 024, medido con gdb en `video reproductor`). Sin ella la rejilla de retraces queda 99 k desplazada y el
 * al_listo de Tomy cae al otro lado de un retrace (49 campos frente a 50; build/t823/orq/informe_c.md). */
#define H4_FASE_ABRIR (102493 - 3 * 1024)
void gos_gastar(s64 ticks); /* os/gos.h (libscon4_os): prototipo local, el C de src/ no incluye cabeceras del port */

s32 h4m_load_(const char* nombre, s32 movie) {
    gs32 err;
    HVQM4Player* p;

    gos_gastar(H4_FASE_ABRIR); /* RKO (23/11/26 19:16) — T8.23 (C): la fase de abrir (arriba) */
    if (((gs16*)(lbl_802231E8 + 0xE))->v == 0 && movie != 0) lbl_80277270.v = 0;
    else lbl_80277270.v = 1000;
    HMWB_U32(0x0) = 0;
    DVDCheckDisk();
    err.v = 0;
    p = fn_800CAC08(nombre, 0xD, 0x18, 0x2000, 0xFFFFFFFFu, GFNU(fn_800CC884), 0, &err);
    HMWB_U32(0x0) = GADDR(p);
    if (p == NULL) {
        fn_800CCDB0();
        fn_800CD0AC();
        return 0;
    }
    fn_800CAC00(p, 0);
    HMWB_U32(0x264) = GADDR(F_LoadMalloc(lbl_80222BA8, 0xB40));
    if (HMWB_U32(0x264) == 0) __assert(lbl_80201F10, 0x116, lbl_80201F24);
    memset(DP(void, HMWB_U32(0x264)), 0, 0xB40);
    HMWB_U32(0x258) = HMWB_U32(0x264);
    HMWB_S32(0x250) = 0;
    HMWB_U32(0x25C) = HMWB_U32(0x258) + 0x3C0;
    HMWB_U32(0x260) = HMWB_U32(0x258) + 0x780;
    fn_800CAB6C(DP(HVQM4Player, HMWB_U32(0x0)), GFNU(fn_800CCBAC), 0);
    HMWB_S32(0x3C) = 0;
    HMWB_S32(0x4) = 0;
    HMWB_S32(0x44) = 0;
    HMWB_S32(0x40) = 0;
    HMWB_S32(0x10) = 0;
    HMWB_S32(0x8) = HMWB_S32(0x8) + 1;
    return 1;
}

/* fn_800CD0AC (0xD0): liberar (si se abrió y no se está parando): las teselas (+0x28C), el reproductor (+4 = 1, fn_800CAB78 espera a su
 * hilo y lo cierra; err = NULL), +0x10 + 1 y GameState+0xC74 &= ~0x200. Devuelve 1. */
s32 fn_800CD0AC(void) {
    if (HMWB_U8(0x48) == 2) return 1;
    if (HMWB_S32(0x8) < 2) return 1;
    if (HMWB_U32(0x28C) != 0) {
        SLIB_M_Free(GADDR(lbl_80222BA8), DP(void, HMWB_U32(0x28C)));
        HMWB_U32(0x28C) = 0;
    }
    if (HMWB_U32(0x0) != 0) {
        HMWB_S32(0x4) = 1;
        fn_800CAB78(DP(HVQM4Player, HMWB_U32(0x0)), NULL);
        HMWB_U32(0x0) = 0;
    }
    HMWB_S32(0x10) = HMWB_S32(0x10) + 1;
    lbl_8022342C.flagsC74 = lbl_8022342C.flagsC74 & ~0x200u;
    return 1;
}

/* fn_800CD17C (0x1FC): montar. GameState+0xC74 |= 0x200; hmw a 0; la tarea de imagen (prioridad 0x13, fn_800CC714, 0xC B de datos: +0x14,
 * +0x40, 0); la memoria del decodificador por fn_800CC6E8/fn_800CC6BC (F_LoadMalloc/SLIB_M_Free); fbWidth/xfbHeight de GXNtsc480IntDf
 * y el XFB (alineado a 16 × alto × 2); la imagen de 640×480; las teselas (640·480·4 alineado a 64, de F_LoadMalloc + 0x40, alineadas a
 * 64, a 0 y DCFlushRangeNoSync); la pila del hilo de muestra a 0 y el hilo (fn_800CCC20, prioridad 8, sin argumento, separado) en marcha;
 * +8 = 1 y +0x10 = 0. Devuelve 1. */
s32 fn_800CD17C(void) {
    u8* t;
    u32 fbw, xfbh, tam;

    lbl_8022342C.flagsC74 = lbl_8022342C.flagsC74 | 0x200;
    memset(lbl_80240358, 0, 0x15B0);
    t = (u8*)TskSetPrevMalloc(0x13, GFNP(fn_800CC714), 0xC);
    if (t != NULL) {
        ((gu32*)t)[0].v = GADDR(lbl_80240358 + 0x14);
        ((gu32*)t)[1].v = GADDR(lbl_80240358 + 0x40);
        ((gu32*)t)[2].v = 0;
        HMWB_U32(0x15A8) = GADDR(t);
    }
    fn_800CA124(GFNU(fn_800CC6E8));
    fn_800CA11C(GFNU(fn_800CC6BC));
    fbw = ((gu16*)(GXNtsc480IntDf + 4))->v;
    xfbh = ((gu16*)(GXNtsc480IntDf + 8))->v;
    HMWB_U32(0x24C) = 0;
    HMWB_U32(0x274) = fbw;
    HMWB_U32(0x278) = xfbh;
    HMWB_U32(0x34) = 0x280;
    HMWB_U32(0x38) = 0x1E0;
    HMWB_U32(0x270) = ((fbw + 0xF) & 0xFFF0u) * xfbh * 2;
    tam = (0x280u * 0x1E0u * 4 + 0x3F) & ~0x3Fu;
    HMWB_U32(0x288) = GADDR(F_LoadMalloc(lbl_80222BA8, tam + 0x40));
    HMWB_U32(0x28C) = HMWB_U32(0x288);
    if (HMWB_U32(0x288) == 0) __assert(lbl_80201F10, 0x89, lbl_80201F3C);
    HMWB_U32(0x288) = (HMWB_U32(0x288) + 0x3F) & ~0x3Fu;
    memset(DP(void, HMWB_U32(0x288)), 0, tam);
    DCFlushRangeNoSync(DP(void, HMWB_U32(0x288)), tam);
    memset(lbl_80240358 + 0x5A8, 0, 0x1000);
    if (OSCreateThread((struct OSThread*)(void*)(lbl_80240358 + 0x290), fn_800CCC20, NULL, lbl_80240358 + 0x15A8, 0x1000, 8, 1) == 0)
        __assert(lbl_80201F10, 0x95, lbl_80279964);
    OSResumeThread((struct OSThread*)(void*)(lbl_80240358 + 0x290));
    HMWB_S32(0x8) = 1;
    HMWB_S32(0x10) = 0;
    return 1;
}
/* ==== FIN DEL BLOQUE B ==== */

/* RKO (23/11/26 13:44) — T8.22 (C): el C de h4m_play (T8.19) se trasladó a su TU, game/HVQM4PlayerEx.c. */
#endif
