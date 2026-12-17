/* RKO (23/11/26 13:39) — T8.22 (C): game/HVQM4PlayerEx.c del mapa (0x800C9DCC-0x800CC43C, G4NJDA): el reproductor HVQM4 del juego (colas, hilo decodificador, ritmo con VIGetNextField, h4m_play). En el DOL, su asm original; en el port, el C de las 60 y el contrato del reproductor. */
#include "guest/gmem.h"
#include "game/cxx.h"

EXTERN_C_BEGIN
EXTERN_C_END

#if defined(__MWERKS__)
void DCFlushRange();
void DVDGetDriveStatus();
void Debug_PadPollRawQueueCount();
void F_LoadMalloc();
void HVQM4BuffSize();
void HVQM4DecSoundClose();
void HVQM4DecSoundCreate();
void HVQM4DecSoundDecode();
void HVQM4DecSoundMaxDecodeSize();
void HVQM4DecodeBpic();
void HVQM4DecodeIpic();
void HVQM4DecodePpic();
void HVQM4InitDecoder();
void HVQM4InitSeqObj();
void HVQM4SetBuffer();
void OSAllocFromHeap();
void OSCreateThread();
void OSDisableInterrupts();
void OSFreeToHeap();
void OSIsThreadTerminated();
void OSJoinThread();
void OSPanic();
void OSReport();
void OSRestoreInterrupts();
void OSResumeThread();
void SLIB_M_Free__FUlPv();
void TsksExec();
void VIGetNextField();
void VIGetTvFormat();
void VIWaitForRetrace();
extern u8 __OSCurrHeap[4];
void call_DVDGetCommandBlockStatus();
void display_system_message();
void fn_8000EF78();
void fn_800116D0();
void fn_80011804();
void fn_80011884();
void fn_800119E8();
void fn_80011A18();
void fn_80011BAC();
void fn_80011C64();
void fn_80012140();
void fn_80014CC4();
void fn_800869A0();
void fn_80086ABC();
void fn_800CC43C();
void fn_800CCD04();
void fn_800CCD40();
void fn_800CCD50();
void fn_800CCDB0();
void fn_800CD0AC();
void fn_800CD17C();
void fn_800CD398();
void fn_800CD3A0();
void fn_800CD4F0();
void fn_800CD654();
void fn_800CD68C();
void fn_800CD708();
void fn_800CEB1C();
void h4m_load_();
void handle_controller_inputs();
extern u8 lbl_80201DD8[];
extern u8 lbl_80201DF8[];
extern u8 lbl_80201E18[];
extern u8 lbl_80210578[];
extern u8 lbl_8021BBB0[];
extern u8 lbl_80222BA8[];
extern u8 lbl_8022342C[];
extern u8 lbl_8024B1C0[];
extern u8 lbl_802769A0[4];
extern u8 lbl_802769A4[4];
extern u8 lbl_802769A8[4];
extern u8 lbl_802769AC[4];
extern u8 lbl_80277260[4];
extern u8 lbl_80277264[4];
extern const gf32 lbl_80279960;
void memset();
void strlen();
void strncmp();
void wP_RunObjectFrameFunctions();
void fn_800C9DCC();
void fn_800CA11C();
void fn_800CA124();
void fn_800CA12C();
void fn_800CA154();
void fn_800CA17C();
void fn_800CA1A4();
void fn_800CA1CC();
void fn_800CA1D4();
void fn_800CA20C();
void fn_800CA288();
void fn_800CA2FC();
void fn_800CA36C();
void call_zz_800ca12c_1();
void fn_800CA3F8();
void fn_800CA514();
void fn_800CA51C();
void fn_800CA554();
void fn_800CA5D0();
void fn_800CA644();
void fn_800CA718();
void call_zz_800ca12c_2();
void fn_800CA7A8();
void fn_800CA904();
void fn_800CA918();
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
void fn_800CB000();
void fn_800CB120();
void fn_800CB378();
void fn_800CB540();
void fn_800CB5D0();
void fn_800CB644();
void fn_800CB6E0();
void fn_800CB7DC();
void fn_800CB8CC();
void fn_800CBA88();
void devc_open();
void fn_800CBCF8();
void fn_800CBFE8();
void fn_800CC024();
void h4m_play();
void fn_800CC1B8();
void fn_800CC298();
void fn_800CC2E8();
void fn_800CC344();

asm void fn_800C9DCC() {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    mr r11, r3
    clrrwi r8, r5, 2
    stw r0, 0x34(r1)
    add r12, r11, r8
    mr r9, r4
    mr r10, r6
    stmw r24, 0x10(r1)
    add r24, r12, r8
    add r25, r24, r8
    b lbl_800C9F28
lbl_800C9DFC:
    cmpwi r5, 0x0
    addi r7, r5, 0x7
    srwi r7, r7, 3
    ble lbl_800C9F14
    srwi. r0, r7, 1
    mtctr r0
    beq lbl_800C9EB8
lbl_800C9E18:
    lwz r0, 0x0(r11)
    stw r0, 0x0(r9)
    lwz r0, 0x4(r11)
    stw r0, 0x4(r9)
    lwz r0, 0x0(r12)
    stw r0, 0x8(r9)
    lwz r0, 0x4(r12)
    stw r0, 0xc(r9)
    lwz r0, 0x0(r24)
    stw r0, 0x10(r9)
    lwz r0, 0x4(r24)
    stw r0, 0x14(r9)
    lwz r0, 0x0(r25)
    stw r0, 0x18(r9)
    lwz r0, 0x4(r25)
    stw r0, 0x1c(r9)
    lwz r0, 0x8(r11)
    stw r0, 0x20(r9)
    lwz r0, 0xc(r11)
    addi r11, r11, 0x10
    stw r0, 0x24(r9)
    lwz r0, 0x8(r12)
    stw r0, 0x28(r9)
    lwz r0, 0xc(r12)
    addi r12, r12, 0x10
    stw r0, 0x2c(r9)
    lwz r0, 0x8(r24)
    stw r0, 0x30(r9)
    lwz r0, 0xc(r24)
    addi r24, r24, 0x10
    stw r0, 0x34(r9)
    lwz r0, 0x8(r25)
    stw r0, 0x38(r9)
    lwz r0, 0xc(r25)
    addi r25, r25, 0x10
    stw r0, 0x3c(r9)
    addi r9, r9, 0x40
    bdnz lbl_800C9E18
    andi. r7, r7, 0x1
    beq lbl_800C9F14
lbl_800C9EB8:
    mtctr r7
lbl_800C9EBC:
    lwz r0, 0x0(r11)
    stw r0, 0x0(r9)
    lwz r0, 0x4(r11)
    addi r11, r11, 0x8
    stw r0, 0x4(r9)
    lwz r0, 0x0(r12)
    stw r0, 0x8(r9)
    lwz r0, 0x4(r12)
    addi r12, r12, 0x8
    stw r0, 0xc(r9)
    lwz r0, 0x0(r24)
    stw r0, 0x10(r9)
    lwz r0, 0x4(r24)
    addi r24, r24, 0x8
    stw r0, 0x14(r9)
    lwz r0, 0x0(r25)
    stw r0, 0x18(r9)
    lwz r0, 0x4(r25)
    addi r25, r25, 0x8
    stw r0, 0x1c(r9)
    addi r9, r9, 0x20
    bdnz lbl_800C9EBC
lbl_800C9F14:
    add r12, r25, r8
    mr r11, r25
    add r24, r12, r8
    subi r10, r10, 0x4
    add r25, r24, r8
lbl_800C9F28:
    cmpwi r10, 0x0
    bgt lbl_800C9DFC
    mullw r0, r5, r6
    srwi r30, r5, 1
    srwi r29, r6, 1
    add r5, r3, r0
    mullw r28, r30, r29
    add r3, r4, r0
    add r6, r5, r30
    add r7, r6, r30
    add r9, r5, r28
    add r8, r7, r30
    add r10, r9, r30
    add r11, r10, r30
    add r12, r11, r30
    b lbl_800CA0F0
lbl_800C9F68:
    addi r27, r30, 0x3
    mr r31, r30
    srwi r27, r27, 2
    mtctr r27
    cmpwi r30, 0x0
    ble lbl_800CA0CC
lbl_800C9F80:
    lbz r24, 0x0(r9)
    subi r31, r31, 0x4
    lbz r25, 0x0(r5)
    slwi r24, r24, 16
    lbz r26, 0x1(r5)
    rlwimi r24, r25, 24, 0, 7
    lbz r27, 0x1(r9)
    rlwimi r24, r26, 8, 16, 23
    or r24, r27, r24
    stw r24, 0x0(r3)
    lbz r24, 0x2(r9)
    lbz r27, 0x3(r9)
    addi r9, r9, 0x4
    lbz r25, 0x2(r5)
    slwi r24, r24, 16
    lbz r26, 0x3(r5)
    addi r5, r5, 0x4
    rlwimi r24, r25, 24, 0, 7
    rlwimi r24, r26, 8, 16, 23
    or r24, r27, r24
    stw r24, 0x4(r3)
    lbz r24, 0x0(r10)
    lbz r25, 0x0(r6)
    slwi r24, r24, 16
    lbz r26, 0x1(r6)
    rlwimi r24, r25, 24, 0, 7
    lbz r27, 0x1(r10)
    rlwimi r24, r26, 8, 16, 23
    or r24, r27, r24
    stw r24, 0x8(r3)
    lbz r24, 0x2(r10)
    lbz r27, 0x3(r10)
    addi r10, r10, 0x4
    lbz r25, 0x2(r6)
    slwi r24, r24, 16
    lbz r26, 0x3(r6)
    addi r6, r6, 0x4
    rlwimi r24, r25, 24, 0, 7
    rlwimi r24, r26, 8, 16, 23
    or r24, r27, r24
    stw r24, 0xc(r3)
    lbz r24, 0x0(r11)
    lbz r25, 0x0(r7)
    slwi r24, r24, 16
    lbz r26, 0x1(r7)
    rlwimi r24, r25, 24, 0, 7
    lbz r27, 0x1(r11)
    rlwimi r24, r26, 8, 16, 23
    or r24, r27, r24
    stw r24, 0x10(r3)
    lbz r24, 0x2(r11)
    lbz r27, 0x3(r11)
    addi r11, r11, 0x4
    lbz r25, 0x2(r7)
    slwi r24, r24, 16
    lbz r26, 0x3(r7)
    addi r7, r7, 0x4
    rlwimi r24, r25, 24, 0, 7
    rlwimi r24, r26, 8, 16, 23
    or r24, r27, r24
    stw r24, 0x14(r3)
    lbz r24, 0x0(r12)
    lbz r25, 0x0(r8)
    slwi r24, r24, 16
    lbz r26, 0x1(r8)
    rlwimi r24, r25, 24, 0, 7
    lbz r27, 0x1(r12)
    rlwimi r24, r26, 8, 16, 23
    or r24, r27, r24
    stw r24, 0x18(r3)
    lbz r27, 0x2(r12)
    lbz r24, 0x3(r12)
    addi r12, r12, 0x4
    lbz r26, 0x2(r8)
    slwi r27, r27, 16
    lbz r25, 0x3(r8)
    addi r8, r8, 0x4
    rlwimi r27, r26, 24, 0, 7
    rlwimi r27, r25, 8, 16, 23
    or r27, r24, r27
    stw r27, 0x1c(r3)
    addi r3, r3, 0x20
    bdnz lbl_800C9F80
lbl_800CA0CC:
    add r6, r8, r30
    add r10, r12, r30
    add r7, r6, r30
    mr r5, r8
    add r11, r10, r30
    mr r9, r12
    add r8, r7, r30
    subi r29, r29, 0x4
    add r12, r11, r30
lbl_800CA0F0:
    cmpwi r29, 0x0
    bgt lbl_800C9F68
    slwi r5, r28, 1
    mr r3, r4
    add r4, r0, r5
    bl DCFlushRange
    lmw r24, 0x10(r1)
    lwz r0, 0x34(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}

asm void fn_800CA11C() {
    nofralloc
    stw r3, lbl_802769A4(r13)
    blr
}

asm void fn_800CA124() {
    nofralloc
    stw r3, lbl_802769A0(r13)
    blr
}

asm void fn_800CA12C() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    lwz r12, lbl_802769A4(r13)
    mtctr r12
    bctrl
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800CA154() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    lwz r12, lbl_802769A0(r13)
    mtctr r12
    bctrl
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800CA17C() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    mr r4, r3
    stw r0, 0x14(r1)
    lwz r3, __OSCurrHeap(r13)
    bl OSFreeToHeap
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800CA1A4() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    mr r4, r3
    stw r0, 0x14(r1)
    lwz r3, __OSCurrHeap(r13)
    bl OSAllocFromHeap
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800CA1CC() {
    nofralloc
    lwz r3, 0x10(r3)
    blr
}

asm void fn_800CA1D4() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r3
    bl OSDisableInterrupts
    lwz r31, 0x8(r31)
    bl OSRestoreInterrupts
    lwz r0, 0x14(r1)
    mr r3, r31
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800CA20C() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    stw r30, 0x8(r1)
    mr r30, r3
    bl OSDisableInterrupts
    lwz r31, 0x8(r30)
    cmplwi r31, 0x0
    beq lbl_800CA268
    lwz r0, 0x4(r31)
    cmplwi r0, 0x0
    bne lbl_800CA250
    li r0, 0x0
    stw r0, 0x8(r30)
    stw r0, 0xc(r30)
    b lbl_800CA254
lbl_800CA250:
    stw r0, 0x8(r30)
lbl_800CA254:
    li r0, 0x0
    stw r0, 0x4(r31)
    lwz r4, 0x10(r30)
    subi r0, r4, 0x1
    stw r0, 0x10(r30)
lbl_800CA268:
    bl OSRestoreInterrupts
    lwz r0, 0x14(r1)
    mr r3, r31
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800CA288() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r4
    stw r30, 0x8(r1)
    mr r30, r3
    bl OSDisableInterrupts
    lwz r0, 0x8(r30)
    cmplwi r0, 0x0
    bne lbl_800CA2C0
    stw r31, 0x8(r30)
    stw r31, 0xc(r30)
    b lbl_800CA2CC
lbl_800CA2C0:
    lwz r4, 0xc(r30)
    stw r31, 0x4(r4)
    stw r31, 0xc(r30)
lbl_800CA2CC:
    li r0, 0x0
    stw r0, 0x4(r31)
    lwz r4, 0x10(r30)
    addi r0, r4, 0x1
    stw r0, 0x10(r30)
    bl OSRestoreInterrupts
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800CA2FC() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    stw r30, 0x8(r1)
    mr r30, r3
    bl OSDisableInterrupts
    lwz r31, 0x0(r30)
    cmplwi r31, 0x0
    beq lbl_800CA34C
    lwz r0, 0x0(r31)
    cmplwi r0, 0x0
    bne lbl_800CA340
    li r0, 0x0
    stw r0, 0x0(r30)
    stw r0, 0x4(r30)
    b lbl_800CA344
lbl_800CA340:
    stw r0, 0x0(r30)
lbl_800CA344:
    li r0, 0x0
    stw r0, 0x0(r31)
lbl_800CA34C:
    bl OSRestoreInterrupts
    lwz r0, 0x14(r1)
    mr r3, r31
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800CA36C() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r4
    stw r30, 0x8(r1)
    mr r30, r3
    bl OSDisableInterrupts
    lwz r0, 0x0(r30)
    cmplwi r0, 0x0
    bne lbl_800CA3A4
    stw r31, 0x0(r30)
    stw r31, 0x4(r30)
    b lbl_800CA3B0
lbl_800CA3A4:
    lwz r4, 0x4(r30)
    stw r31, 0x0(r4)
    stw r31, 0x4(r30)
lbl_800CA3B0:
    li r0, 0x0
    stw r0, 0x0(r31)
    bl OSRestoreInterrupts
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void call_zz_800ca12c_1() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    bl fn_800CA12C
    lwz r0, 0x14(r1)
    li r3, 0x1
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800CA3F8() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    mr r31, r4
    stw r30, 0x18(r1)
    mr r30, r3
    addi r0, r30, 0x3f
    slwi r3, r4, 4
    clrrwi r0, r0, 6
    stw r29, 0x14(r1)
    mullw r4, r0, r31
    addi r0, r3, 0x1f
    clrrwi r29, r0, 5
    addi r3, r4, 0x40
    add r3, r3, r29
    addi r0, r3, 0x3f
    clrrwi r3, r0, 5
    bl fn_800CA154
    cmplwi r3, 0x0
    bne lbl_800CA464
    lis r3, lbl_80201DD8@ha
    addi r3, r3, lbl_80201DD8@l
    crclr 6
    bl OSReport
    li r3, 0x0
    b lbl_800CA4F8
lbl_800CA464:
    addi r7, r3, 0x20
    addi r0, r29, 0x3f
    add r0, r7, r0
    subi r5, r31, 0x1
    mr r6, r7
    li r9, 0x0
    clrrwi r8, r0, 6
    li r4, 0x0
    mtctr r31
    cmplwi r31, 0x0
    ble lbl_800CA4D4
lbl_800CA490:
    cmplw r9, r5
    bne lbl_800CA4A0
    stw r4, 0x0(r6)
    b lbl_800CA4B0
lbl_800CA4A0:
    addi r0, r9, 0x1
    slwi r0, r0, 4
    add r0, r7, r0
    stw r0, 0x0(r6)
lbl_800CA4B0:
    stw r4, 0x4(r6)
    addi r9, r9, 0x1
    stw r4, 0x8(r6)
    stw r8, 0xc(r6)
    add r8, r8, r30
    addi r0, r8, 0x3f
    addi r6, r6, 0x10
    clrrwi r8, r0, 6
    bdnz lbl_800CA490
lbl_800CA4D4:
    subi r0, r31, 0x1
    stw r7, 0x0(r3)
    slwi r4, r0, 4
    add r4, r7, r4
    li r0, 0x0
    stw r4, 0x4(r3)
    stw r0, 0x8(r3)
    stw r0, 0xc(r3)
    stw r0, 0x10(r3)
lbl_800CA4F8:
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_800CA514() {
    nofralloc
    lwz r3, 0xc(r3)
    blr
}

asm void fn_800CA51C() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r3
    bl OSDisableInterrupts
    lwz r31, 0x4(r31)
    bl OSRestoreInterrupts
    lwz r0, 0x14(r1)
    mr r3, r31
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800CA554() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    stw r30, 0x8(r1)
    mr r30, r3
    bl OSDisableInterrupts
    lwz r31, 0x4(r30)
    cmplwi r31, 0x0
    beq lbl_800CA5B0
    lwz r0, 0x8(r31)
    cmplwi r0, 0x0
    bne lbl_800CA598
    li r0, 0x0
    stw r0, 0x4(r30)
    stw r0, 0x8(r30)
    b lbl_800CA59C
lbl_800CA598:
    stw r0, 0x4(r30)
lbl_800CA59C:
    li r0, 0x0
    stw r0, 0x8(r31)
    lwz r4, 0xc(r30)
    subi r0, r4, 0x1
    stw r0, 0xc(r30)
lbl_800CA5B0:
    bl OSRestoreInterrupts
    lwz r0, 0x14(r1)
    mr r3, r31
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800CA5D0() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r4
    stw r30, 0x8(r1)
    mr r30, r3
    bl OSDisableInterrupts
    lwz r0, 0x4(r30)
    cmplwi r0, 0x0
    bne lbl_800CA608
    stw r31, 0x4(r30)
    stw r31, 0x8(r30)
    b lbl_800CA614
lbl_800CA608:
    lwz r4, 0x8(r30)
    stw r31, 0x8(r4)
    stw r31, 0x8(r30)
lbl_800CA614:
    li r0, 0x0
    stw r0, 0x8(r31)
    lwz r4, 0xc(r30)
    addi r0, r4, 0x1
    stw r0, 0xc(r30)
    bl OSRestoreInterrupts
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800CA644() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    li r31, 0x0
    stw r30, 0x8(r1)
    mr r30, r3
    bl OSDisableInterrupts
    lwz r4, 0x0(r30)
    cmplwi r4, 0x0
    mr r5, r4
    beq lbl_800CA6F8
lbl_800CA674:
    lwz r0, 0x14(r5)
    cmpwi r0, 0x0
    bne lbl_800CA6EC
    cmplw r5, r4
    mr r31, r5
    bne lbl_800CA6C4
    lwz r0, 0x0(r5)
    cmplw r0, r5
    bne lbl_800CA6A4
    li r0, 0x0
    stw r0, 0x0(r30)
    b lbl_800CA6DC
lbl_800CA6A4:
    stw r0, 0x0(r30)
    lwz r0, 0x0(r5)
    lwz r4, 0x4(r5)
    stw r0, 0x0(r4)
    lwz r0, 0x4(r5)
    lwz r4, 0x0(r5)
    stw r0, 0x4(r4)
    b lbl_800CA6DC
lbl_800CA6C4:
    lwz r0, 0x0(r5)
    lwz r4, 0x4(r5)
    stw r0, 0x0(r4)
    lwz r0, 0x4(r5)
    lwz r4, 0x0(r5)
    stw r0, 0x4(r4)
lbl_800CA6DC:
    li r0, 0x0
    stw r0, 0x4(r5)
    stw r0, 0x0(r5)
    b lbl_800CA6F8
lbl_800CA6EC:
    lwz r5, 0x0(r5)
    cmplw r5, r4
    bne lbl_800CA674
lbl_800CA6F8:
    bl OSRestoreInterrupts
    lwz r0, 0x14(r1)
    mr r3, r31
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800CA718() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r4
    stw r30, 0x8(r1)
    mr r30, r3
    bl OSDisableInterrupts
    lwz r4, 0x0(r30)
    cmplwi r4, 0x0
    bne lbl_800CA754
    stw r31, 0x0(r31)
    stw r31, 0x4(r31)
    stw r31, 0x0(r30)
    b lbl_800CA768
lbl_800CA754:
    lwz r5, 0x4(r4)
    stw r31, 0x4(r4)
    stw r4, 0x0(r31)
    stw r5, 0x4(r31)
    stw r31, 0x0(r5)
lbl_800CA768:
    bl OSRestoreInterrupts
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void call_zz_800ca12c_2() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    bl fn_800CA12C
    lwz r0, 0x14(r1)
    li r3, 0x1
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800CA7A8() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    mr r31, r4
    stw r30, 0x18(r1)
    mr r30, r3
    addi r0, r30, 0x3f
    clrrwi r0, r0, 6
    stw r29, 0x14(r1)
    mullw r4, r0, r31
    mulli r3, r31, 0x18
    addi r4, r4, 0x40
    addi r0, r3, 0x1f
    clrrwi r29, r0, 5
    add r4, r4, r29
    addi r0, r4, 0x3f
    clrrwi r3, r0, 5
    bl fn_800CA154
    cmplwi r3, 0x0
    bne lbl_800CA814
    lis r3, lbl_80201DF8@ha
    addi r3, r3, lbl_80201DF8@l
    crclr 6
    bl OSReport
    li r3, 0x0
    b lbl_800CA8E8
lbl_800CA814:
    subi r0, r31, 0x1
    addi r7, r3, 0x20
    mulli r0, r0, 0x18
    addi r4, r29, 0x3f
    mr r5, r7
    add r4, r7, r4
    clrrwi r8, r4, 6
    li r9, 0x0
    add r6, r7, r0
    mtctr r31
    cmplwi r31, 0x0
    ble lbl_800CA8D4
lbl_800CA844:
    cmpwi r9, 0x0
    bne lbl_800CA864
    addi r0, r9, 0x1
    stw r6, 0x4(r5)
    mulli r0, r0, 0x18
    add r0, r7, r0
    stw r0, 0x0(r5)
    b lbl_800CA8A8
lbl_800CA864:
    subi r0, r31, 0x1
    cmplw r9, r0
    bne lbl_800CA888
    subi r0, r9, 0x1
    mulli r0, r0, 0x18
    add r0, r7, r0
    stw r0, 0x4(r5)
    stw r7, 0x0(r5)
    b lbl_800CA8A8
lbl_800CA888:
    subi r4, r9, 0x1
    addi r0, r9, 0x1
    mulli r4, r4, 0x18
    mulli r0, r0, 0x18
    add r4, r7, r4
    stw r4, 0x4(r5)
    add r0, r7, r0
    stw r0, 0x0(r5)
lbl_800CA8A8:
    li r0, 0x0
    addi r9, r9, 0x1
    stw r0, 0x8(r5)
    stw r0, 0x14(r5)
    stw r30, 0xc(r5)
    stw r8, 0x10(r5)
    add r8, r8, r30
    addi r0, r8, 0x3f
    addi r5, r5, 0x18
    clrrwi r8, r0, 6
    bdnz lbl_800CA844
lbl_800CA8D4:
    stw r7, 0x0(r3)
    li r0, 0x0
    stw r0, 0x4(r3)
    stw r0, 0x8(r3)
    stw r0, 0xc(r3)
lbl_800CA8E8:
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_800CA904() {
    nofralloc
    li r0, 0x1
    stw r0, 0x3c0(r3)
    stw r0, 0x3b4(r3)
    li r3, 0x1
    blr
}

asm void fn_800CA918() {
    nofralloc
    lbz r0, 0x43(r3)
    clrlwi r3, r0, 28
    blr
}

asm void fn_800CA924() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    stw r30, 0x18(r1)
    stw r29, 0x14(r1)
    mr r29, r3
    lwz r0, 0x3a4(r3)
    cmpwi r0, 0x0
    bne lbl_800CA958
    lwz r0, 0x39c(r29)
    cmpwi r0, 0x0
    bne lbl_800CA960
lbl_800CA958:
    li r3, 0x0
    b lbl_800CA9E4
lbl_800CA960:
    lwz r3, 0x68(r29)
    cmplwi r3, 0x0
    bne lbl_800CA974
    li r3, 0x0
    b lbl_800CA9E4
lbl_800CA974:
    lwz r0, lbl_80277260(r13)
    cmpwi r0, 0x0
    beq lbl_800CA9A4
    b lbl_800CA990
lbl_800CA984:
    mr r3, r29
    mr r4, r31
    bl fn_800CAA00
lbl_800CA990:
    lwz r3, 0x68(r29)
    bl fn_800CA20C
    mr. r31, r3
    bne lbl_800CA984
    b lbl_800CA9E0
lbl_800CA9A4:
    bl fn_800CA20C
    mr. r31, r3
    beq lbl_800CA9E0
    lwz r0, 0x3bc(r29)
    cmpwi r0, 0x0
    beq lbl_800CA9E0
    b lbl_800CA9D0
lbl_800CA9C0:
    mr r3, r29
    mr r4, r31
    bl fn_800CAA00
    mr r31, r30
lbl_800CA9D0:
    lwz r3, 0x68(r29)
    bl fn_800CA20C
    mr. r30, r3
    bne lbl_800CA9C0
lbl_800CA9E0:
    mr r3, r31
lbl_800CA9E4:
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_800CAA00() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    lwz r3, 0x68(r3)
    bl fn_800CA36C
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800CAA24() {
    nofralloc
    lwz r3, 0x8(r3)
    blr
}

asm void fn_800CAA2C() {
    nofralloc
    lwz r3, 0xc(r3)
    blr
}

asm void fn_800CAA34() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    stw r30, 0x18(r1)
    stw r29, 0x14(r1)
    mr r29, r3
    lwz r0, 0x3a4(r3)
    cmpwi r0, 0x0
    beq lbl_800CAA64
    li r3, 0x0
    b lbl_800CAAF8
lbl_800CAA64:
    lwz r0, lbl_80277260(r13)
    cmpwi r0, 0x0
    bne lbl_800CAA8C
    lwz r0, 0x3c0(r29)
    cmpwi r0, 0x0
    beq lbl_800CAAA0
    b lbl_800CAA8C
lbl_800CAA80:
    mr r3, r31
    li r4, 0x0
    bl fn_800CAB14
lbl_800CAA8C:
    lwz r3, 0x64(r29)
    bl fn_800CA554
    mr. r31, r3
    bne lbl_800CAA80
    b lbl_800CAAF4
lbl_800CAAA0:
    lwz r3, 0x64(r29)
    bl fn_800CA554
    mr. r31, r3
    beq lbl_800CAAE0
    lwz r0, 0x3bc(r29)
    cmpwi r0, 0x0
    beq lbl_800CAAE0
    b lbl_800CAAD0
lbl_800CAAC0:
    mr r3, r31
    li r4, 0x0
    bl fn_800CAB14
    mr r31, r30
lbl_800CAAD0:
    lwz r3, 0x64(r29)
    bl fn_800CA554
    mr. r30, r3
    bne lbl_800CAAC0
lbl_800CAAE0:
    cmplwi r31, 0x0
    bne lbl_800CAAF4
    lwz r3, 0x444(r29)
    addi r0, r3, 0x1
    stw r0, 0x444(r29)
lbl_800CAAF4:
    mr r3, r31
lbl_800CAAF8:
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_800CAB14() {
    nofralloc
    stw r4, 0x14(r3)
    blr
}

asm void fn_800CAB1C() {
    nofralloc
    lwz r3, 0x10(r3)
    blr
}

asm void fn_800CAB24() {
    nofralloc
    lwz r3, 0x44(r3)
    blr
}

asm void fn_800CAB2C() {
    nofralloc
    lwz r3, 0x58(r3)
    blr
}

asm void fn_800CAB34() {
    nofralloc
    lwz r3, 0x54(r3)
    blr
}

asm void fn_800CAB3C() {
    nofralloc
    lwz r3, 0x3a0(r3)
    blr
}

asm void fn_800CAB44() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    addi r3, r3, 0x78
    stw r0, 0x14(r1)
    bl OSResumeThread
    lwz r0, 0x14(r1)
    li r3, 0x1
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800CAB6C() {
    nofralloc
    stw r4, 0x3e8(r3)
    stw r5, 0x3ec(r3)
    blr
}

asm void fn_800CAB78() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    li r31, 0x1
    stw r30, 0x18(r1)
    mr r30, r4
    addi r4, r1, 0x8
    stw r29, 0x14(r1)
    mr r29, r3
    addi r3, r29, 0x78
    bl OSJoinThread
    mr r3, r29
    mr r4, r30
    bl fn_800CB000
    cmpwi r3, 0x0
    bne lbl_800CABC0
    li r31, 0x0
lbl_800CABC0:
    lwz r0, lbl_80277260(r13)
    cmpwi r0, 0x0
    beq lbl_800CABE0
    cmplwi r30, 0x0
    beq lbl_800CABDC
    li r0, 0xd
    stw r0, 0x0(r30)
lbl_800CABDC:
    li r31, 0x0
lbl_800CABE0:
    lwz r0, 0x24(r1)
    mr r3, r31
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_800CAC00() {
    nofralloc
    stw r4, 0x3a8(r3)
    blr
}

asm void fn_800CAC08() {
    nofralloc
    stwu r1, -0x40(r1)
    mflr r0
    stw r0, 0x44(r1)
    stmw r23, 0x1c(r1)
    mr. r30, r10
    mr r23, r3
    mr r24, r4
    mr r27, r5
    mr r28, r6
    mr r29, r7
    mr r25, r8
    mr r26, r9
    bne lbl_800CAC40
    addi r30, r1, 0x8
lbl_800CAC40:
    lwz r0, lbl_80277260(r13)
    cmpwi r0, 0x0
    beq lbl_800CAC5C
    li r0, 0xd
    li r3, 0x0
    stw r0, 0x0(r30)
    b lbl_800CAFEC
lbl_800CAC5C:
    bl fn_800CC024
    bl VIGetTvFormat
    cmpwi r3, 0x1
    beq lbl_800CACA0
    bge lbl_800CAC7C
    cmpwi r3, 0x0
    bge lbl_800CAC88
    b lbl_800CACA8
lbl_800CAC7C:
    cmpwi r3, 0x3
    bge lbl_800CACA8
    b lbl_800CAC94
lbl_800CAC88:
    li r0, 0x412b
    stw r0, lbl_802769A8(r13)
    b lbl_800CACA8
lbl_800CAC94:
    li r0, 0x412b
    stw r0, lbl_802769A8(r13)
    b lbl_800CACA8
lbl_800CACA0:
    li r0, 0x4e20
    stw r0, lbl_802769A8(r13)
lbl_800CACA8:
    li r3, 0x460
    bl fn_800CA154
    mr. r31, r3
    bne lbl_800CACCC
    li r0, 0x1
    stw r0, 0x0(r30)
    bl fn_800CBFE8
    li r3, 0x0
    b lbl_800CAFEC
lbl_800CACCC:
    li r0, 0x0
    mr r3, r23
    stw r0, 0x0(r31)
    mr r4, r25
    mr r5, r31
    mr r6, r26
    stw r0, 0x60(r31)
    stw r0, 0x68(r31)
    stw r0, 0x64(r31)
    stw r0, 0x6c(r31)
    stw r0, 0x70(r31)
    stw r0, 0x390(r31)
    stw r0, 0x398(r31)
    stw r0, 0x394(r31)
    stw r24, 0x5c(r31)
    stw r0, 0x3e8(r31)
    stw r0, 0x3ec(r31)
    stw r0, 0x3e0(r31)
    stw r0, 0x3ac(r31)
    stw r0, 0x3b0(r31)
    stw r0, 0x3b4(r31)
    stw r0, 0x3b8(r31)
    stw r0, 0x3bc(r31)
    stw r0, 0x444(r31)
    bl fn_800CD708
    cmplwi r3, 0x0
    stw r3, 0x0(r31)
    bne lbl_800CAD58
    mr r3, r31
    li r4, 0x0
    bl fn_800CB000
    li r0, 0x2
    li r3, 0x0
    stw r0, 0x0(r30)
    b lbl_800CAFEC
lbl_800CAD58:
    lwz r5, 0x0(r31)
    addi r3, r31, 0x4
    li r4, 0x44
    bl fn_800CD4F0
    cmpwi r3, 0x0
    bgt lbl_800CAD8C
    mr r3, r31
    li r4, 0x0
    bl fn_800CB000
    li r0, 0x3
    li r3, 0x0
    stw r0, 0x0(r30)
    b lbl_800CAFEC
lbl_800CAD8C:
    lis r3, lbl_8021BBB0@ha
    addi r3, r3, lbl_8021BBB0@l
    bl strlen
    lis r4, lbl_8021BBB0@ha
    mr r5, r3
    addi r3, r4, lbl_8021BBB0@l
    addi r4, r31, 0x4
    bl strncmp
    cmpwi r3, 0x0
    beq lbl_800CADD0
    mr r3, r31
    li r4, 0x0
    bl fn_800CB000
    li r0, 0x4
    li r3, 0x0
    stw r0, 0x0(r30)
    b lbl_800CAFEC
lbl_800CADD0:
    li r3, 0x0
    li r0, 0x1
    stw r3, 0x3c4(r31)
    stw r0, 0x3c8(r31)
    lbz r0, 0x3e(r31)
    clrlwi. r0, r0, 30
    beq lbl_800CAE40
    bl VIGetTvFormat
    cmplwi r3, 0x0
    beq lbl_800CAE04
    bl VIGetTvFormat
    cmplwi r3, 0x2
    bne lbl_800CAE20
lbl_800CAE04:
    lwz r0, 0x28(r31)
    cmplwi r0, 0x8256
    beq lbl_800CAE18
    cmplwi r0, 0x8257
    bne lbl_800CAE20
lbl_800CAE18:
    li r0, 0x1
    stw r0, 0x3c4(r31)
lbl_800CAE20:
    bl VIGetTvFormat
    cmplwi r3, 0x1
    bne lbl_800CAE40
    lwz r0, 0x28(r31)
    cmplwi r0, 0x9c40
    bne lbl_800CAE40
    li r0, 0x1
    stw r0, 0x3c4(r31)
lbl_800CAE40:
    lwz r0, 0x3c4(r31)
    cmplwi r0, 0x1
    bne lbl_800CAE68
    cmpwi r29, -0x1
    bne lbl_800CAE64
    lbz r0, 0x3e(r31)
    clrlwi r0, r0, 31
    stw r0, 0x3c8(r31)
    b lbl_800CAE68
lbl_800CAE64:
    stw r29, 0x3c8(r31)
lbl_800CAE68:
    bl HVQM4InitDecoder
    addi r3, r31, 0x48
    addi r4, r31, 0x38
    bl HVQM4InitSeqObj
    lhz r0, 0x4c(r31)
    addi r3, r31, 0x48
    stw r0, 0x54(r31)
    lhz r0, 0x4e(r31)
    stw r0, 0x58(r31)
    bl HVQM4BuffSize
    addi r0, r3, 0x1f
    clrrwi r3, r0, 5
    bl fn_800CA154
    cmplwi r3, 0x0
    stw r3, 0x60(r31)
    bne lbl_800CAEC4
    mr r3, r31
    li r4, 0x0
    bl fn_800CB000
    li r0, 0x5
    li r3, 0x0
    stw r0, 0x0(r30)
    b lbl_800CAFEC
lbl_800CAEC4:
    lwz r4, 0x60(r31)
    addi r3, r31, 0x48
    bl HVQM4SetBuffer
    mr r3, r31
    mr r4, r30
    bl devc_open
    cmpwi r3, 0x0
    bne lbl_800CAEF8
    mr r3, r31
    li r4, 0x0
    bl fn_800CB000
    li r3, 0x0
    b lbl_800CAFEC
lbl_800CAEF8:
    mr r3, r31
    mr r4, r30
    bl fn_800CB6E0
    cmpwi r3, 0x0
    bne lbl_800CAF20
    mr r3, r31
    li r4, 0x0
    bl fn_800CB000
    li r3, 0x0
    b lbl_800CAFEC
lbl_800CAF20:
    addi r0, r28, 0x1f
    clrrwi r28, r0, 5
    mr r3, r28
    bl fn_800CA154
    cmplwi r3, 0x0
    stw r3, 0x390(r31)
    bne lbl_800CAF58
    mr r3, r31
    li r4, 0x0
    bl fn_800CB000
    li r0, 0x6
    li r3, 0x0
    stw r0, 0x0(r30)
    b lbl_800CAFEC
lbl_800CAF58:
    lwz r4, 0x2c(r31)
    mr r3, r31
    bl fn_800CB540
    cmpwi r3, 0x0
    bne lbl_800CAF88
    mr r3, r31
    li r4, 0x0
    bl fn_800CB000
    li r0, 0x7
    li r3, 0x0
    stw r0, 0x0(r30)
    b lbl_800CAFEC
lbl_800CAF88:
    lwz r0, 0x390(r31)
    lis r3, fn_800CB120@ha
    addi r4, r3, fn_800CB120@l
    mr r5, r31
    mr r7, r28
    mr r8, r27
    addi r3, r31, 0x78
    add r6, r0, r28
    li r9, 0x0
    bl OSCreateThread
    cmpwi r3, 0x0
    bne lbl_800CAFD4
    mr r3, r31
    li r4, 0x0
    bl fn_800CB000
    li r0, 0x8
    li r3, 0x0
    stw r0, 0x0(r30)
    b lbl_800CAFEC
lbl_800CAFD4:
    li r3, 0x0
    li r0, 0x1
    stw r3, 0x39c(r31)
    mr r3, r31
    stw r0, 0x3a0(r31)
    stw r0, 0x3a4(r31)
lbl_800CAFEC:
    lmw r23, 0x1c(r1)
    lwz r0, 0x44(r1)
    mtlr r0
    addi r1, r1, 0x40
    blr
}

asm void fn_800CB000() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    li r31, 0x1
    stw r30, 0x18(r1)
    mr r30, r4
    stw r29, 0x14(r1)
    mr r29, r3
    lwz r3, 0x398(r3)
    cmplwi r3, 0x0
    beq lbl_800CB040
    bl fn_800CA12C
    li r0, 0x0
    stw r0, 0x398(r29)
    stw r0, 0x394(r29)
lbl_800CB040:
    lwz r3, 0x0(r29)
    cmplwi r3, 0x0
    beq lbl_800CB07C
    bl call_DVDGetCommandBlockStatus
    cmpwi r3, -0x1
    bne lbl_800CB06C
    cmplwi r30, 0x0
    beq lbl_800CB068
    li r0, 0xc
    stw r0, 0x0(r30)
lbl_800CB068:
    li r31, 0x0
lbl_800CB06C:
    lwz r3, 0x0(r29)
    bl fn_800CD68C
    li r0, 0x0
    stw r0, 0x0(r29)
lbl_800CB07C:
    lwz r3, 0x60(r29)
    cmplwi r3, 0x0
    beq lbl_800CB094
    bl fn_800CA12C
    li r0, 0x0
    stw r0, 0x60(r29)
lbl_800CB094:
    lwz r3, 0x64(r29)
    cmplwi r3, 0x0
    beq lbl_800CB0AC
    bl call_zz_800ca12c_2
    li r0, 0x0
    stw r0, 0x64(r29)
lbl_800CB0AC:
    lwz r3, 0x68(r29)
    cmplwi r3, 0x0
    beq lbl_800CB0C4
    bl call_zz_800ca12c_1
    li r0, 0x0
    stw r0, 0x68(r29)
lbl_800CB0C4:
    lwz r3, 0x6c(r29)
    cmplwi r3, 0x0
    beq lbl_800CB0DC
    bl HVQM4DecSoundClose
    li r0, 0x0
    stw r0, 0x6c(r29)
lbl_800CB0DC:
    lwz r3, 0x390(r29)
    cmplwi r3, 0x0
    beq lbl_800CB0F4
    bl fn_800CA12C
    li r0, 0x0
    stw r0, 0x390(r29)
lbl_800CB0F4:
    mr r3, r29
    bl fn_800CA12C
    bl fn_800CBFE8
    lwz r0, 0x24(r1)
    mr r3, r31
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_800CB120() {
    nofralloc
    stwu r1, -0x40(r1)
    mflr r0
    stw r0, 0x44(r1)
    li r0, 0x0
    stmw r24, 0x20(r1)
    mr r31, r3
    lwz r30, 0x1c(r3)
    lwz r3, 0x28(r3)
    stw r3, 0x3e4(r31)
    stw r0, 0x3d4(r31)
    stw r0, 0x3d0(r31)
    stw r0, 0x3dc(r31)
    stw r0, 0x3d8(r31)
    stw r0, 0x3c0(r31)
    lwz r3, 0x0(r31)
    bl fn_800CD398
    mr r28, r3
lbl_800CB164:
    lwz r3, 0x0(r31)
    mr r4, r28
    bl fn_800CD3A0
    li r29, 0x0
    b lbl_800CB27C
lbl_800CB178:
    lwz r3, 0x0(r31)
    bl fn_800CD398
    lwz r5, 0x0(r31)
    mr r27, r3
    addi r3, r1, 0x8
    li r4, 0x14
    bl fn_800CD4F0
    cmpwi r3, 0x0
    ble lbl_800CB29C
    lwz r5, 0xc(r1)
    mr r3, r31
    lwz r0, 0x8(r1)
    addi r4, r1, 0x8
    addi r26, r5, 0x14
    lwz r24, 0x3ac(r31)
    subf r25, r0, r27
    add r26, r27, r26
    bl fn_800CB378
    cmpwi r3, 0x0
    beq lbl_800CB29C
    cmpwi r24, 0x3
    beq lbl_800CB21C
    bge lbl_800CB1E0
    cmpwi r24, 0x2
    bge lbl_800CB254
    b lbl_800CB26C
lbl_800CB1E0:
    cmpwi r24, 0x5
    bge lbl_800CB26C
    cmplwi r29, 0x0
    bne lbl_800CB208
    li r0, 0x2
    mr r4, r27
    stw r0, 0x3ac(r31)
    lwz r3, 0x0(r31)
    bl fn_800CD3A0
    b lbl_800CB27C
lbl_800CB208:
    lwz r3, 0x0(r31)
    mr r4, r25
    bl fn_800CD3A0
    subi r29, r29, 0x1
    b lbl_800CB27C
lbl_800CB21C:
    addi r0, r29, 0x1
    cmplw r0, r30
    bne lbl_800CB240
    li r0, 0x2
    mr r4, r27
    stw r0, 0x3ac(r31)
    lwz r3, 0x0(r31)
    bl fn_800CD3A0
    b lbl_800CB27C
lbl_800CB240:
    lwz r3, 0x0(r31)
    mr r4, r26
    bl fn_800CD3A0
    addi r29, r29, 0x1
    b lbl_800CB27C
lbl_800CB254:
    lwz r3, 0x0(r31)
    mr r4, r27
    bl fn_800CD3A0
    mr r3, r31
    bl fn_800CB5D0
    b lbl_800CB27C
lbl_800CB26C:
    lwz r3, 0x0(r31)
    mr r4, r26
    bl fn_800CD3A0
    addi r29, r29, 0x1
lbl_800CB27C:
    cmplw r29, r30
    bge lbl_800CB29C
    lwz r0, 0x3c0(r31)
    cmpwi r0, 0x0
    bne lbl_800CB29C
    lwz r0, lbl_80277260(r13)
    cmpwi r0, 0x0
    beq lbl_800CB178
lbl_800CB29C:
    lwz r0, 0x3a8(r31)
    cmpwi r0, 0x0
    beq lbl_800CB2C0
    lwz r0, 0x3c0(r31)
    cmpwi r0, 0x0
    bne lbl_800CB2C0
    lwz r0, lbl_80277260(r13)
    cmpwi r0, 0x0
    beq lbl_800CB164
lbl_800CB2C0:
    mr r3, r31
    bl fn_800CB7DC
    lwz r3, 0x64(r31)
    bl fn_800CA514
    stw r3, 0x43c(r31)
    lwz r3, 0x68(r31)
    cmplwi r3, 0x0
    bne lbl_800CB2EC
    li r0, 0x0
    stw r0, 0x440(r31)
    b lbl_800CB2F4
lbl_800CB2EC:
    bl fn_800CA1CC
    stw r3, 0x440(r31)
lbl_800CB2F4:
    li r0, 0x0
    stw r0, 0x3a4(r31)
    lwz r0, 0x39c(r31)
    cmpwi r0, 0x0
    beq lbl_800CB334
lbl_800CB308:
    lwz r3, 0x64(r31)
    bl fn_800CA51C
    cmplwi r3, 0x0
    bne lbl_800CB308
    lwz r0, 0x68(r31)
    cmplwi r0, 0x0
    beq lbl_800CB334
lbl_800CB324:
    lwz r3, 0x68(r31)
    bl fn_800CA1D4
    cmplwi r3, 0x0
    bne lbl_800CB324
lbl_800CB334:
    li r0, 0x0
    stw r0, 0x39c(r31)
lbl_800CB33C:
    lwz r3, 0x0(r31)
    bl fn_800CD654
    cmpwi r3, 0x0
    beq lbl_800CB358
    lwz r0, lbl_80277260(r13)
    cmpwi r0, 0x0
    beq lbl_800CB33C
lbl_800CB358:
    li r0, 0x0
    li r3, 0x0
    stw r0, 0x3a0(r31)
    lmw r24, 0x20(r1)
    lwz r0, 0x44(r1)
    mtlr r0
    addi r1, r1, 0x40
    blr
}

asm void fn_800CB378() {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    stw r0, 0x34(r1)
    stmw r27, 0x1c(r1)
    mr r31, r3
    lwz r0, 0x3c0(r3)
    cmpwi r0, 0x0
    beq lbl_800CB3A0
    li r0, 0x1
    stw r0, 0x3b4(r31)
lbl_800CB3A0:
    lwz r0, 0x3ac(r31)
    cmplwi r0, 0x4
    bne lbl_800CB3B8
    li r0, 0x1
    stw r0, 0x3b4(r31)
    b lbl_800CB3E8
lbl_800CB3B8:
    cmplwi r0, 0x3
    bne lbl_800CB3CC
    li r0, 0x1
    stw r0, 0x3b4(r31)
    b lbl_800CB3E8
lbl_800CB3CC:
    cmplwi r0, 0x2
    bne lbl_800CB3E0
    li r0, 0x1
    stw r0, 0x3b4(r31)
    b lbl_800CB3E8
lbl_800CB3E0:
    li r0, 0x0
    stw r0, 0x3b4(r31)
lbl_800CB3E8:
    lwz r3, 0x8(r4)
    li r27, 0x0
    lwz r0, 0xc(r4)
    add r28, r3, r0
    b lbl_800CB520
lbl_800CB3FC:
    lwz r0, lbl_80277260(r13)
    addi r27, r27, 0x1
    cmpwi r0, 0x0
    beq lbl_800CB414
    li r3, 0x0
    b lbl_800CB52C
lbl_800CB414:
    lwz r5, 0x0(r31)
    addi r3, r1, 0x8
    li r4, 0x8
    bl fn_800CD4F0
    cmpwi r3, 0x0
    bgt lbl_800CB434
    li r3, 0x0
    b lbl_800CB52C
lbl_800CB434:
    lwz r30, 0xc(r1)
    mr r3, r31
    mr r4, r30
    bl fn_800CB540
    cmpwi r3, 0x0
    bne lbl_800CB454
    li r3, 0x0
    b lbl_800CB52C
lbl_800CB454:
    lwz r29, 0x398(r31)
    mr r4, r30
    lwz r5, 0x0(r31)
    mr r3, r29
    bl fn_800CD4F0
    cmpwi r3, 0x0
    bgt lbl_800CB478
    li r3, 0x0
    b lbl_800CB52C
lbl_800CB478:
    lhz r0, 0x8(r1)
    lhz r30, 0xa(r1)
    cmplwi r0, 0x1
    bne lbl_800CB4BC
    mr r3, r31
    bl fn_800CBA88
    mr r3, r31
    mr r4, r30
    mr r5, r29
    bl fn_800CB8CC
    cmpwi r3, 0x0
    bne lbl_800CB4B0
    li r3, 0x0
    b lbl_800CB52C
lbl_800CB4B0:
    mr r3, r31
    bl fn_800CB7DC
    b lbl_800CB4D4
lbl_800CB4BC:
    cmplwi r0, 0x0
    bne lbl_800CB4D4
    mr r3, r31
    mr r5, r29
    addi r4, r1, 0x8
    bl fn_800CB644
lbl_800CB4D4:
    cmplwi r27, 0x4
    blt lbl_800CB4F0
    clrlwi. r0, r27, 31
    bne lbl_800CB4F0
    lwz r0, 0x3b4(r31)
    cmpwi r0, 0x0
    bne lbl_800CB528
lbl_800CB4F0:
    clrlwi. r0, r27, 31
    bne lbl_800CB520
    lwz r0, 0x3b0(r31)
    cmpwi r0, 0x0
    bne lbl_800CB518
    lwz r0, 0x3ac(r31)
    cmplwi r0, 0x1
    bne lbl_800CB518
    mr r3, r31
    bl fn_800CB5D0
lbl_800CB518:
    li r0, 0x0
    stw r0, 0x3b0(r31)
lbl_800CB520:
    cmplw r27, r28
    blt lbl_800CB3FC
lbl_800CB528:
    li r3, 0x1
lbl_800CB52C:
    lmw r27, 0x1c(r1)
    lwz r0, 0x34(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}

asm void fn_800CB540() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    stw r30, 0x8(r1)
    mr r30, r3
    lwz r0, 0x394(r3)
    cmplw r4, r0
    bgt lbl_800CB56C
    li r3, 0x1
    b lbl_800CB5B8
lbl_800CB56C:
    lwz r3, 0x398(r30)
    addi r0, r4, 0x7fff
    clrrwi r31, r0, 15
    cmplwi r3, 0x0
    beq lbl_800CB590
    bl fn_800CA12C
    li r0, 0x0
    stw r0, 0x398(r30)
    stw r0, 0x394(r30)
lbl_800CB590:
    mr r3, r31
    bl fn_800CA154
    stw r3, 0x398(r30)
    lwz r0, 0x398(r30)
    cmplwi r0, 0x0
    bne lbl_800CB5B0
    li r3, 0x0
    b lbl_800CB5B8
lbl_800CB5B0:
    stw r31, 0x394(r30)
    li r3, 0x1
lbl_800CB5B8:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800CB5D0() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r3
    bl OSDisableInterrupts
    lwz r4, 0x3b8(r31)
    addi r0, r4, 0x1
    stw r0, 0x3b8(r31)
    bl OSRestoreInterrupts
lbl_800CB5F8:
    lwz r0, 0x3b8(r31)
    cmpwi r0, 0x0
    ble lbl_800CB630
    lwz r0, lbl_80277260(r13)
    cmpwi r0, 0x0
    bne lbl_800CB61C
    lwz r0, 0x3c0(r31)
    cmpwi r0, 0x0
    beq lbl_800CB628
lbl_800CB61C:
    li r0, 0x0
    stw r0, 0x3b8(r31)
    b lbl_800CB630
lbl_800CB628:
    bl VIWaitForRetrace
    b lbl_800CB5F8
lbl_800CB630:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800CB644() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    stw r30, 0x18(r1)
    mr r30, r5
    stw r29, 0x14(r1)
    mr r29, r4
    stw r28, 0x10(r1)
    mr r28, r3
lbl_800CB66C:
    lwz r3, 0x68(r28)
    bl fn_800CA2FC
    mr. r31, r3
    bne lbl_800CB690
    lwz r0, lbl_80277260(r13)
    cmpwi r0, 0x0
    bne lbl_800CB6C0
    bl VIWaitForRetrace
    b lbl_800CB66C
lbl_800CB690:
    lwz r5, 0x0(r30)
    mr r4, r29
    lwz r8, 0xc(r31)
    addi r6, r30, 0x4
    slwi r0, r5, 2
    stw r0, 0x8(r31)
    lwz r3, 0x6c(r28)
    lwz r7, 0x70(r28)
    bl HVQM4DecSoundDecode
    lwz r3, 0x68(r28)
    mr r4, r31
    bl fn_800CA288
lbl_800CB6C0:
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    lwz r28, 0x10(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_800CB6E0() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r4
    stw r30, 0x8(r1)
    mr r30, r3
    lwz r0, 0x44(r3)
    cmplwi r0, 0x0
    bne lbl_800CB71C
    lbz r0, 0x40(r30)
    cmplwi r0, 0x0
    bne lbl_800CB71C
    li r3, 0x1
    b lbl_800CB7C4
lbl_800CB71C:
    addi r3, r30, 0x40
    bl HVQM4DecSoundCreate
    cmplwi r3, 0x0
    stw r3, 0x6c(r30)
    bne lbl_800CB740
    li r0, 0xb
    li r3, 0x0
    stw r0, 0x0(r31)
    b lbl_800CB7C4
lbl_800CB740:
    mr r3, r30
    bl fn_800CA918
    mr r5, r3
    lwz r3, 0x6c(r30)
    lwz r4, 0x34(r30)
    addi r5, r5, 0x1
    bl HVQM4DecSoundMaxDecodeSize
    cmplwi r3, 0x0
    bne lbl_800CB78C
    lwz r5, 0x44(r30)
    lis r3, 0x431c
    lwz r4, 0x28(r30)
    subi r0, r3, 0x217d
    mullw r5, r5, r4
    mulhwu r0, r0, r5
    srwi r3, r0, 18
    addi r0, r3, 0x40
    extlwi r3, r0, 25, 2
    b lbl_800CB794
lbl_800CB78C:
    addi r0, r3, 0x40
    clrrwi r3, r0, 5
lbl_800CB794:
    lwz r0, 0x5c(r30)
    slwi r4, r0, 1
    bl fn_800CA3F8
    stw r3, 0x68(r30)
    lwz r0, 0x68(r30)
    cmplwi r0, 0x0
    bne lbl_800CB7C0
    li r0, 0xa
    li r3, 0x0
    stw r0, 0x0(r31)
    b lbl_800CB7C4
lbl_800CB7C0:
    li r3, 0x1
lbl_800CB7C4:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800CB7DC() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    lwz r5, 0x3f8(r3)
    lwz r4, 0x4(r5)
    cmpwi r4, 0x1
    bne lbl_800CB828
    li r4, 0x0
    li r0, 0x1
    stw r4, 0x4(r5)
    lwz r4, 0x3f8(r3)
    lwz r4, 0x10(r4)
    stw r0, 0x14(r4)
    lwz r4, 0x3f8(r3)
    lwz r3, 0x64(r3)
    lwz r4, 0x10(r4)
    bl fn_800CA5D0
    li r3, 0x1
    b lbl_800CB8BC
lbl_800CB828:
    lwz r5, 0x3f4(r3)
    lwz r0, 0x4(r5)
    cmpwi r0, 0x1
    bne lbl_800CB868
    li r4, 0x0
    li r0, 0x1
    stw r4, 0x4(r5)
    lwz r4, 0x3f4(r3)
    lwz r4, 0x10(r4)
    stw r0, 0x14(r4)
    lwz r4, 0x3f4(r3)
    lwz r3, 0x64(r3)
    lwz r4, 0x10(r4)
    bl fn_800CA5D0
    li r3, 0x1
    b lbl_800CB8BC
lbl_800CB868:
    cmpwi r0, 0x0
    bne lbl_800CB8B8
    cmpwi r4, 0x0
    bne lbl_800CB8B8
    lwz r5, 0x3fc(r3)
    lwz r0, 0x4(r5)
    cmpwi r0, 0x1
    bne lbl_800CB8B8
    li r4, 0x0
    li r0, 0x1
    stw r4, 0x4(r5)
    lwz r4, 0x3fc(r3)
    lwz r4, 0x10(r4)
    stw r0, 0x14(r4)
    lwz r4, 0x3fc(r3)
    lwz r3, 0x64(r3)
    lwz r4, 0x10(r4)
    bl fn_800CA5D0
    li r3, 0x1
    b lbl_800CB8BC
lbl_800CB8B8:
    li r3, 0x0
lbl_800CB8BC:
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800CB8CC() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    clrlwi r0, r4, 16
    cmplwi r0, 0x30
    stw r31, 0x1c(r1)
    stw r30, 0x18(r1)
    mr r30, r4
    stw r29, 0x14(r1)
    mr r29, r3
    lwz r31, 0x0(r5)
    beq lbl_800CB918
    lwz r4, 0x3f4(r29)
    li r0, 0x0
    lwz r3, 0x3fc(r29)
    stw r3, 0x3f4(r29)
    stw r4, 0x3fc(r29)
    lwz r3, 0x3fc(r29)
    stw r0, 0x0(r3)
lbl_800CB918:
    clrlwi r0, r30, 16
    cmplwi r0, 0x20
    bne lbl_800CB934
    lwz r3, 0x3f4(r29)
    lwz r0, 0x0(r3)
    cmpwi r0, 0x0
    beq lbl_800CB960
lbl_800CB934:
    clrlwi r0, r30, 16
    cmplwi r0, 0x30
    bne lbl_800CB968
    lwz r3, 0x3f4(r29)
    lwz r0, 0x0(r3)
    cmpwi r0, 0x0
    bne lbl_800CB968
    lwz r3, 0x3fc(r29)
    lwz r0, 0x0(r3)
    cmpwi r0, 0x0
    bne lbl_800CB968
lbl_800CB960:
    li r3, 0x0
    b lbl_800CBA6C
lbl_800CB968:
    clrlwi r0, r30, 16
    cmpwi r0, 0x20
    beq lbl_800CB9C4
    bge lbl_800CB984
    cmpwi r0, 0x10
    beq lbl_800CB990
    b lbl_800CBA44
lbl_800CB984:
    cmpwi r0, 0x30
    beq lbl_800CBA00
    b lbl_800CBA44
lbl_800CB990:
    lwz r6, 0x3f8(r29)
    addi r4, r5, 0x4
    addi r3, r29, 0x48
    lwz r5, 0xc(r6)
    bl HVQM4DecodeIpic
    lwz r3, 0x3f8(r29)
    li r0, 0x1
    stw r0, 0x0(r3)
    lwz r3, 0x3f8(r29)
    stw r0, 0x4(r3)
    lwz r3, 0x3f8(r29)
    stw r31, 0x8(r3)
    b lbl_800CBA4C
lbl_800CB9C4:
    lwz r6, 0x3f4(r29)
    addi r4, r5, 0x4
    lwz r5, 0x3f8(r29)
    addi r3, r29, 0x48
    lwz r6, 0xc(r6)
    lwz r5, 0xc(r5)
    bl HVQM4DecodePpic
    lwz r3, 0x3f8(r29)
    li r0, 0x1
    stw r0, 0x0(r3)
    lwz r3, 0x3f8(r29)
    stw r0, 0x4(r3)
    lwz r3, 0x3f8(r29)
    stw r31, 0x8(r3)
    b lbl_800CBA4C
lbl_800CBA00:
    lwz r6, 0x3f4(r29)
    addi r4, r5, 0x4
    lwz r5, 0x3f8(r29)
    addi r3, r29, 0x48
    lwz r7, 0x3fc(r29)
    lwz r5, 0xc(r5)
    lwz r6, 0xc(r6)
    lwz r7, 0xc(r7)
    bl HVQM4DecodeBpic
    lwz r3, 0x3f8(r29)
    li r0, 0x1
    stw r0, 0x0(r3)
    lwz r3, 0x3f8(r29)
    stw r0, 0x4(r3)
    lwz r3, 0x3f8(r29)
    stw r31, 0x8(r3)
    b lbl_800CBA4C
lbl_800CBA44:
    li r3, 0x0
    b lbl_800CBA6C
lbl_800CBA4C:
    clrlwi r0, r30, 16
    cmplwi r0, 0x30
    beq lbl_800CBA68
    lwz r3, 0x3f8(r29)
    lwz r0, 0x3fc(r29)
    stw r0, 0x3f8(r29)
    stw r3, 0x3fc(r29)
lbl_800CBA68:
    li r3, 0x1
lbl_800CBA6C:
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_800CBA88() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    stw r30, 0x8(r1)
    mr r30, r3
    b lbl_800CBB10
lbl_800CBAA4:
    li r4, 0x0
    stw r4, 0x3a4(r30)
    lwz r0, 0x3a0(r30)
    cmpwi r0, 0x0
    beq lbl_800CBB10
    lwz r0, 0x3d0(r30)
    lwz r3, 0x3d4(r30)
    xor r0, r0, r4
    xor r3, r3, r4
    or. r0, r3, r0
    bne lbl_800CBB10
    lwz r3, 0x0(r30)
    bl fn_800CD654
    cmpwi r3, 0x0
    bne lbl_800CBB10
    li r3, 0x1
    li r0, 0x0
    stw r3, 0x3d4(r30)
    stw r0, 0x3d0(r30)
    stw r3, 0x39c(r30)
    lwz r12, 0x3e8(r30)
    cmplwi r12, 0x0
    beq lbl_800CBB10
    mr r3, r30
    lwz r4, 0x3ec(r30)
    mtctr r12
    bctrl
lbl_800CBB10:
    lwz r3, 0x64(r30)
    bl fn_800CA644
    mr. r31, r3
    beq lbl_800CBAA4
    lwz r4, 0x3f8(r30)
    lwz r3, 0x64(r30)
    lwz r4, 0x10(r4)
    bl fn_800CA718
    lwz r3, 0x3f8(r30)
    stw r31, 0x10(r3)
    lwz r0, 0x10(r31)
    lwz r3, 0x3f8(r30)
    stw r0, 0xc(r3)
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void devc_open() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    mr r31, r3
    lis r3, lbl_80201E18@ha
    stw r30, 0x18(r1)
    addi r30, r3, lbl_80201E18@l
    stw r29, 0x14(r1)
    mr r29, r4
    lbz r5, 0x50(r31)
    lbz r4, 0x51(r31)
    lhz r3, 0x4c(r31)
    lhz r0, 0x4e(r31)
    mullw r4, r5, r4
    mullw r3, r3, r0
    addi r0, r4, 0x2
    mullw r0, r3, r0
    divwu r0, r0, r4
    stw r0, 0x3f0(r31)
    lwz r3, 0x3f0(r31)
    lwz r4, 0x5c(r31)
    bl fn_800CA7A8
    stw r3, 0x64(r31)
    lwz r3, 0x64(r31)
    cmplwi r3, 0x0
    bne lbl_800CBBD8
    li r0, 0x9
    li r3, 0x0
    stw r0, 0x0(r29)
    b lbl_800CBCDC
lbl_800CBBD8:
    bl fn_800CA644
    cmplwi r3, 0x0
    stw r3, 0x410(r31)
    bne lbl_800CBC0C
    addi r3, r30, 0x0
    addi r5, r30, 0x10
    li r4, 0x11d
    crclr 6
    bl OSPanic
    li r0, 0x9
    li r3, 0x0
    stw r0, 0x0(r29)
    b lbl_800CBCDC
lbl_800CBC0C:
    lwz r3, 0x64(r31)
    bl fn_800CA644
    cmplwi r3, 0x0
    stw r3, 0x424(r31)
    bne lbl_800CBC44
    addi r3, r30, 0x0
    addi r5, r30, 0x38
    li r4, 0x122
    crclr 6
    bl OSPanic
    li r0, 0x9
    li r3, 0x0
    stw r0, 0x0(r29)
    b lbl_800CBCDC
lbl_800CBC44:
    lwz r3, 0x64(r31)
    bl fn_800CA644
    cmplwi r3, 0x0
    stw r3, 0x438(r31)
    bne lbl_800CBC7C
    addi r3, r30, 0x0
    addi r5, r30, 0x60
    li r4, 0x127
    crclr 6
    bl OSPanic
    li r0, 0x9
    li r3, 0x0
    stw r0, 0x0(r29)
    b lbl_800CBCDC
lbl_800CBC7C:
    li r7, 0x0
    li r6, -0x1
    stw r7, 0x400(r31)
    addi r5, r31, 0x400
    addi r4, r31, 0x414
    addi r0, r31, 0x428
    stw r6, 0x404(r31)
    li r3, 0x1
    stw r7, 0x414(r31)
    stw r6, 0x418(r31)
    stw r7, 0x428(r31)
    stw r6, 0x42c(r31)
    lwz r6, 0x410(r31)
    lwz r6, 0x10(r6)
    stw r6, 0x40c(r31)
    lwz r6, 0x424(r31)
    lwz r6, 0x10(r6)
    stw r6, 0x420(r31)
    lwz r6, 0x438(r31)
    lwz r6, 0x10(r6)
    stw r6, 0x434(r31)
    stw r5, 0x3f4(r31)
    stw r4, 0x3f8(r31)
    stw r0, 0x3fc(r31)
lbl_800CBCDC:
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_800CBCF8() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    stw r30, 0x18(r1)
    stw r29, 0x14(r1)
    mr r29, r3
    lis r3, lbl_80201E18@ha
    lwz r0, 0x39c(r29)
    addi r31, r3, lbl_80201E18@l
    cmpwi r0, 0x0
    bne lbl_800CBD30
    li r3, 0x0
    b lbl_800CBFCC
lbl_800CBD30:
    lwz r0, 0x3a4(r29)
    cmpwi r0, 0x0
    beq lbl_800CBD44
    li r3, 0x0
    b lbl_800CBFCC
lbl_800CBD44:
    lwz r0, 0x3c4(r29)
    cmplwi r0, 0x1
    bne lbl_800CBD80
    bl VIGetNextField
    lwz r0, 0x3c8(r29)
    cmplw r0, r3
    bne lbl_800CBD9C
    lwz r4, 0x3d4(r29)
    lwz r0, 0x3e4(r29)
    lwz r3, 0x3d0(r29)
    addc r0, r4, r0
    stw r0, 0x3d4(r29)
    addze r0, r3
    stw r0, 0x3d0(r29)
    b lbl_800CBD9C
lbl_800CBD80:
    lwz r4, 0x3d4(r29)
    lwz r0, lbl_802769A8(r13)
    lwz r3, 0x3d0(r29)
    addc r0, r4, r0
    stw r0, 0x3d4(r29)
    addze r0, r3
    stw r0, 0x3d0(r29)
lbl_800CBD9C:
    lwz r5, 0x3d4(r29)
    lwz r0, 0x3dc(r29)
    lwz r4, 0x3d0(r29)
    lwz r3, 0x3d8(r29)
    subfc r0, r0, r5
    subfe r0, r3, r4
    subfe r0, r30, r30
    neg. r0, r0
    bne lbl_800CBFC8
    lwz r0, 0x3c4(r29)
    cmplwi r0, 0x0
    bne lbl_800CBFA4
    lwz r0, 0x3ac(r29)
    cmplwi r0, 0x0
    bne lbl_800CBFA4
    lwz r0, 0x68(r29)
    cmplwi r0, 0x0
    beq lbl_800CBFA4
    lwz r3, 0x64(r29)
    bl fn_800CA514
    mr r0, r3
    lwz r3, 0x68(r29)
    mr r30, r0
    bl fn_800CA1CC
    cmpwi r3, 0x1
    subf r6, r3, r30
    ble lbl_800CBE10
    cmpwi r30, 0x1
    bgt lbl_800CBE1C
lbl_800CBE10:
    li r0, 0x0
    stw r0, 0x3e0(r29)
    b lbl_800CBE7C
lbl_800CBE1C:
    cmpwi r6, 0x2
    ble lbl_800CBE30
    li r0, 0x1
    stw r0, 0x3e0(r29)
    b lbl_800CBE7C
lbl_800CBE30:
    cmpwi r6, -0x2
    bge lbl_800CBE44
    li r0, 0x2
    stw r0, 0x3e0(r29)
    b lbl_800CBE7C
lbl_800CBE44:
    lwz r0, 0x3e0(r29)
    cmplwi r0, 0x1
    bne lbl_800CBE64
    cmpwi r6, 0x0
    bgt lbl_800CBE64
    li r0, 0x0
    stw r0, 0x3e0(r29)
    b lbl_800CBE7C
lbl_800CBE64:
    cmplwi r0, 0x2
    bne lbl_800CBE7C
    cmpwi r6, 0x0
    blt lbl_800CBE7C
    li r0, 0x0
    stw r0, 0x3e0(r29)
lbl_800CBE7C:
    lwz r0, 0x3e0(r29)
    cmplwi r0, 0x0
    bne lbl_800CBEA8
    lwz r5, 0x3dc(r29)
    lwz r0, 0x3e4(r29)
    lwz r4, 0x3d8(r29)
    addc r0, r5, r0
    stw r0, 0x3dc(r29)
    addze r0, r4
    stw r0, 0x3d8(r29)
    b lbl_800CBF14
lbl_800CBEA8:
    cmplwi r0, 0x1
    bne lbl_800CBEE4
    lwz r0, 0x3e4(r29)
    lis r4, 0xcccd
    subi r4, r4, 0x3333
    lwz r7, 0x3dc(r29)
    mulli r0, r0, 0x9
    lwz r5, 0x3d8(r29)
    mulhwu r0, r4, r0
    srwi r0, r0, 3
    addc r0, r7, r0
    stw r0, 0x3dc(r29)
    addze r0, r5
    stw r0, 0x3d8(r29)
    b lbl_800CBF14
lbl_800CBEE4:
    lwz r0, 0x3e4(r29)
    lis r4, 0x38e4
    subi r4, r4, 0x71c7
    lwz r7, 0x3dc(r29)
    mulli r0, r0, 0xa
    lwz r5, 0x3d8(r29)
    mulhwu r0, r4, r0
    srwi r0, r0, 1
    addc r0, r7, r0
    stw r0, 0x3dc(r29)
    addze r0, r5
    stw r0, 0x3d8(r29)
lbl_800CBF14:
    lwz r4, lbl_802769AC(r13)
    lwz r5, 0x3e0(r29)
    cmplw r4, r5
    beq lbl_800CBFC0
    addis r0, r4, 0x1
    cmplwi r0, 0xffff
    beq lbl_800CBF98
    cmpwi r5, 0x1
    beq lbl_800CBF6C
    bge lbl_800CBF48
    cmpwi r5, 0x0
    bge lbl_800CBF54
    b lbl_800CBF98
lbl_800CBF48:
    cmpwi r5, 0x3
    bge lbl_800CBF98
    b lbl_800CBF84
lbl_800CBF54:
    mr r5, r3
    mr r4, r30
    addi r3, r31, 0x88
    crclr 6
    bl OSReport
    b lbl_800CBF98
lbl_800CBF6C:
    mr r5, r3
    mr r4, r30
    addi r3, r31, 0x94
    crclr 6
    bl OSReport
    b lbl_800CBF98
lbl_800CBF84:
    mr r5, r3
    mr r4, r30
    addi r3, r31, 0xa0
    crclr 6
    bl OSReport
lbl_800CBF98:
    lwz r0, 0x3e0(r29)
    stw r0, lbl_802769AC(r13)
    b lbl_800CBFC0
lbl_800CBFA4:
    lwz r4, 0x3dc(r29)
    lwz r0, 0x3e4(r29)
    lwz r3, 0x3d8(r29)
    addc r0, r4, r0
    stw r0, 0x3dc(r29)
    addze r0, r3
    stw r0, 0x3d8(r29)
lbl_800CBFC0:
    li r3, 0x1
    b lbl_800CBFCC
lbl_800CBFC8:
    li r3, 0x0
lbl_800CBFCC:
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_800CBFE8() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    bl OSDisableInterrupts
    lwz r0, lbl_80277264(r13)
    cmpwi r0, 0x0
    ble lbl_800CC010
    lwz r4, lbl_80277264(r13)
    subi r0, r4, 0x1
    stw r0, lbl_80277264(r13)
lbl_800CC010:
    bl OSRestoreInterrupts
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800CC024() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    bl OSDisableInterrupts
    lwz r4, lbl_80277264(r13)
    addi r0, r4, 0x1
    stw r0, lbl_80277264(r13)
    bl OSRestoreInterrupts
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void h4m_play() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stmw r27, 0xc(r1)
    mr r27, r3
    mr r28, r4
    mr r30, r5
    bl fn_800CEB1C
    li r29, 0x0
lbl_800CC078:
    bl fn_800116D0
    addi r29, r29, 0x1
    cmpwi r29, 0xa
    blt lbl_800CC078
    lis r3, lbl_80222BA8@ha
    li r4, 0x2638
    addi r3, r3, lbl_80222BA8@l
    bl F_LoadMalloc
    li r4, 0x0
    mr r29, r3
    li r5, 0x2638
    bl memset
    clrlwi. r30, r30, 31
    bne lbl_800CC0C8
    li r3, 0x100
    li r4, 0x1
    bl fn_80086ABC
    li r3, 0x0
    bl fn_80011C64
    bl fn_80011A18
lbl_800CC0C8:
    lis r4, lbl_8022342C@ha
    li r0, 0x0
    addi r31, r4, lbl_8022342C@l
    lis r3, fn_800CC1B8@ha
    stw r0, 0x4c(r31)
    addi r4, r3, fn_800CC1B8@l
    mr r3, r29
    addi r5, r29, 0x630
    stw r0, 0x50(r31)
    addi r6, r29, 0x1638
    li r7, 0x1000
    li r8, 0xe
    stw r27, 0x630(r29)
    li r9, 0x1
    stw r28, 0x634(r29)
    bl OSCreateThread
    lis r4, fn_800CC2E8@ha
    addi r3, r29, 0x318
    addi r4, r4, fn_800CC2E8@l
    addi r5, r29, 0x630
    addi r6, r29, 0x2638
    li r7, 0x1000
    li r8, 0xf
    li r9, 0x1
    bl OSCreateThread
    addi r3, r29, 0x318
    bl OSResumeThread
    mr r3, r29
    bl OSResumeThread
    b lbl_800CC144
lbl_800CC140:
    bl VIWaitForRetrace
lbl_800CC144:
    mr r3, r29
    bl OSIsThreadTerminated
    cmpwi r3, 0x0
    beq lbl_800CC140
    b lbl_800CC15C
lbl_800CC158:
    bl VIWaitForRetrace
lbl_800CC15C:
    addi r3, r29, 0x318
    bl OSIsThreadTerminated
    cmpwi r3, 0x0
    beq lbl_800CC158
    bl fn_80014CC4
    cmpwi r30, 0x0
    bne lbl_800CC188
    bl fn_800119E8
    bl fn_80011BAC
    bl fn_800869A0
    b lbl_800CC190
lbl_800CC188:
    li r0, 0x0
    stw r0, 0x4c(r31)
lbl_800CC190:
    lis r3, lbl_80222BA8@ha
    mr r4, r29
    addi r3, r3, lbl_80222BA8@l
    bl SLIB_M_Free__FUlPv
    lwz r3, 0x4c(r31)
    lmw r27, 0xc(r1)
    lwz r0, 0x24(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_800CC1B8() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    stw r30, 0x18(r1)
    stw r29, 0x14(r1)
    mr r29, r3
    bl fn_800116D0
    lis r3, lbl_8022342C@ha
    addi r31, r3, lbl_8022342C@l
    addi r30, r31, 0x4c
    b lbl_800CC26C
lbl_800CC1E8:
    bl Debug_PadPollRawQueueCount
    bl fn_80011884
    li r0, 0x0
    li r3, 0x0
    stw r0, 0x3c(r31)
    bl fn_80012140
    bl handle_controller_inputs
    li r3, 0x0
    li r4, 0x5
    bl TsksExec
    bl fn_800CC298
    cmpwi r3, 0x0
    beq lbl_800CC258
    lwz r0, 0x0(r30)
    cmpwi r0, 0x2
    bne lbl_800CC258
    lwz r3, 0x4(r29)
    mr r4, r30
    bl fn_800CC43C
    cmpwi r3, 0x0
    bne lbl_800CC258
    bl fn_800CCD50
    bl fn_800CCD04
    cmpwi r3, 0x0
    bne lbl_800CC258
    lwz r3, 0x0(r30)
    addi r0, r3, 0x1
    stw r0, 0x0(r30)
lbl_800CC258:
    bl wP_RunObjectFrameFunctions
    li r3, 0x5
    li r4, 0x19
    bl TsksExec
    bl fn_80011804
lbl_800CC26C:
    lwz r0, 0x0(r30)
    cmpwi r0, 0x0
    bge lbl_800CC1E8
    lwz r0, 0x24(r1)
    li r3, 0x0
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_800CC298() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    bl DVDGetDriveStatus
    bl fn_8000EF78
    lis r3, lbl_8022342C@ha
    addi r3, r3, lbl_8022342C@l
    lwz r0, 0xc74(r3)
    andi. r0, r0, 0x83
    beq lbl_800CC2D4
    lwz r3, 0xc6c(r3)
    li r4, 0x0
    bl display_system_message
    li r3, 0x0
    b lbl_800CC2D8
lbl_800CC2D4:
    li r3, 0x1
lbl_800CC2D8:
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800CC2E8() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r4, lbl_8022342C@ha
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    addi r31, r4, lbl_8022342C@l
    stw r30, 0x8(r1)
    mr r30, r3
    b lbl_800CC31C
lbl_800CC30C:
    lwz r4, 0x0(r30)
    lwz r5, 0x4(r30)
    bl fn_800CC344
    bl VIWaitForRetrace
lbl_800CC31C:
    lwz r3, 0x4c(r31)
    cmpwi r3, 0x0
    bge lbl_800CC30C
    lwz r0, 0x14(r1)
    li r3, 0x0
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800CC344() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    cmpwi r3, 0x2
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r4
    beq lbl_800CC3CC
    bge lbl_800CC374
    cmpwi r3, 0x0
    beq lbl_800CC384
    bge lbl_800CC3A0
    b lbl_800CC424
lbl_800CC374:
    cmpwi r3, 0x4
    beq lbl_800CC410
    bge lbl_800CC424
    b lbl_800CC3F4
lbl_800CC384:
    bl fn_800CD17C
    lis r3, lbl_8022342C@ha
    addi r4, r3, lbl_8022342C@l
    lwz r3, 0x4c(r4)
    addi r0, r3, 0x1
    stw r0, 0x4c(r4)
    b lbl_800CC424
lbl_800CC3A0:
    lis r3, lbl_80210578@ha
    slwi r0, r31, 2
    addi r3, r3, lbl_80210578@l
    lwzx r3, r3, r0
    bl h4m_load_
    lis r3, lbl_8022342C@ha
    addi r4, r3, lbl_8022342C@l
    lwz r3, 0x4c(r4)
    addi r0, r3, 0x1
    stw r0, 0x4c(r4)
    b lbl_800CC424
lbl_800CC3CC:
    bl fn_800CCD40
    cmpwi r3, 0x9
    bne lbl_800CC424
    cmpwi r31, 0x1
    bne lbl_800CC424
    lis r3, lbl_8024B1C0@ha
    lwz r0, lbl_80279960(r2)
    addi r3, r3, lbl_8024B1C0@l
    stw r0, 0x48(r3)
    b lbl_800CC424
lbl_800CC3F4:
    bl fn_800CCDB0
    lis r3, lbl_8022342C@ha
    addi r4, r3, lbl_8022342C@l
    lwz r3, 0x4c(r4)
    addi r0, r3, 0x1
    stw r0, 0x4c(r4)
    b lbl_800CC424
lbl_800CC410:
    bl fn_800CD0AC
    lis r3, lbl_8022342C@ha
    li r0, -0x1
    addi r3, r3, lbl_8022342C@l
    stw r0, 0x4c(r3)
lbl_800CC424:
    lwz r0, 0x14(r1)
    li r3, 0x0
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

#else
/* RKO (23/11/26 13:44) — T8.22 (C): C del port del reproductor. El contrato (estructuras con los desplazamientos del asm y las firmas de las 60)
 * está en include/game/hvqm4player.h. Tres bloques: A (colas, memoria y accesores), B (el hilo decodificador) y C (teselas, el ritmo,
 * h4m_play y sus hilos). Cada agente toca solo su bloque, con Edit. Las funciones sin C siguen siendo los stubs UNIMPL débiles. */
#include "game/sdk.h"
#include "game/hvqm4player.h"
#include "game/game.h"

/* ==== BLOQUE A (colas, memoria y accesores: fn_800CA11C … fn_800CAC00) — solo A ==== */
/* RKO (23/11/26 13:46) — T8.22 (A): C del port de las 39 de A (0x800CA11C-0x800CAC04), desde el asm del DOL (HVQM4PlayerEx.s 235-1147).
 * - Memoria: el reproductor y el decodificador reservan y liberan por dos punteros a función de consola, lbl_802769A0 (reservar) y
 *   lbl_802769A4 (liberar), que ponen fn_800CA124/fn_800CA11C (movie_sub: fn_800CC6E8/fn_800CC6BC, F_LoadMalloc/SLIB_M_Free); se guardan
 *   como dirección de consola y se llaman con GFNCALL (como los ganchos de audio.c). fn_800CA1A4/fn_800CA17C son el par de OSAlloc sobre
 *   __OSCurrHeap (guest___OSCurrHeap en dolsyms.ld).
 * - Colas (H4PcmCola/H4ImgCola de game/hvqm4player.h): cada operación entre OSDisableInterrupts y OSRestoreInterrupts (con el nivel que
 *   devuelve la primera), y con las lecturas y escrituras en el orden del asm (importa si un nodo y la cola se solapan). Las direcciones
 *   se alinean sobre la dirección de consola (GADDR), no sobre el puntero del host.
 * - lbl_80277260 (.sbss) nadie lo escribe en el DOL: vale 0 siempre (un «abortar» de depuración); se lee igual que el asm.
 * - Los nodos y colas se devuelven como punteros del host (DP de la dirección de consola; 0 = NULL). */
extern gu32 lbl_802769A0;          /* reservar: función de consola (u32 (*)(u32 tam)) */
extern gu32 lbl_802769A4;          /* liberar: función de consola (void (*)(void* p)) */
extern gs32 lbl_80277260;          /* .sbss: 0 siempre (nadie lo escribe) */
extern gs32 guest___OSCurrHeap;    /* __OSCurrHeap del DOL */
extern char lbl_80201DD8[];        /* "HVQM4 bufa alloc error !\n" */
extern char lbl_80201DF8[];        /* "HVQM4 bufv alloc error !\n" */
int OSDisableInterrupts(void);                 /* os/gos.h (port) */
int OSRestoreInterrupts(int level);            /* os/gos.h (port) */
struct OSThread;                               /* os/gos.h (port); como en los bloques B y C */
s32 OSResumeThread(struct OSThread* thread);   /* os/gos.h (port) */
int OSJoinThread(struct OSThread* thread, void* val);  /* os/gos.h (port); val = puntero del host (orden del host) */

#define H4_PCM(a) DP(H4PcmNodo, a)
#define H4_IMG(a) DP(H4ImgNodo, a)

void fn_800CA11C(u32 fn_liberar) { lbl_802769A4.v = fn_liberar; }
void fn_800CA124(u32 fn_reservar) { lbl_802769A0.v = fn_reservar; }
void fn_800CA12C(void* p) { GFNCALL(void (*)(void*), lbl_802769A4.v)(p); }
void* fn_800CA154(u32 tam) { return GFNCALL(void* (*)(u32), lbl_802769A0.v)(tam); }
void fn_800CA17C(void* p) { OSFreeToHeap(guest___OSCurrHeap.v, p); }
void* fn_800CA1A4(u32 tam) { return OSAllocFromHeap(guest___OSCurrHeap.v, tam); }

/* ---- cola de PCM ---- */
u32 fn_800CA1CC(H4PcmCola* q) { return q->n_llena; }

H4PcmNodo* fn_800CA1D4(H4PcmCola* q) {
    int e = OSDisableInterrupts();
    H4PcmNodo* n = H4_PCM(q->llena);
    OSRestoreInterrupts(e);
    return n;
}

H4PcmNodo* fn_800CA20C(H4PcmCola* q) {
    int e = OSDisableInterrupts();
    H4PcmNodo* n = H4_PCM(q->llena);
    if (n != NULL) {
        u32 sig = n->sig_llena;
        if (sig == 0) {
            q->llena = 0;
            q->llena_fin = 0;
        } else {
            q->llena = sig;
        }
        n->sig_llena = 0;
        q->n_llena = q->n_llena - 1;
    }
    OSRestoreInterrupts(e);
    return n;
}

void fn_800CA288(H4PcmCola* q, H4PcmNodo* n) {
    int e = OSDisableInterrupts();
    if (q->llena == 0) {
        DP_SET(q->llena, n);
        DP_SET(q->llena_fin, n);
    } else {
        DP_SET(H4_PCM(q->llena_fin)->sig_llena, n);
        DP_SET(q->llena_fin, n);
    }
    n->sig_llena = 0;
    q->n_llena = q->n_llena + 1;
    OSRestoreInterrupts(e);
}

H4PcmNodo* fn_800CA2FC(H4PcmCola* q) {
    int e = OSDisableInterrupts();
    H4PcmNodo* n = H4_PCM(q->libre);
    if (n != NULL) {
        u32 sig = n->sig_libre;
        if (sig == 0) {
            q->libre = 0;
            q->libre_fin = 0;
        } else {
            q->libre = sig;
        }
        n->sig_libre = 0;
    }
    OSRestoreInterrupts(e);
    return n;
}

void fn_800CA36C(H4PcmCola* q, H4PcmNodo* n) {
    int e = OSDisableInterrupts();
    if (q->libre == 0) {
        DP_SET(q->libre, n);
        DP_SET(q->libre_fin, n);
    } else {
        DP_SET(H4_PCM(q->libre_fin)->sig_libre, n);
        DP_SET(q->libre_fin, n);
    }
    n->sig_libre = 0;
    OSRestoreInterrupts(e);
}

u32 call_zz_800ca12c_1(void* q) {
    fn_800CA12C(q);
    return 1;
}

/* Un bloque: la cola (0x14) en +0, los n nodos desde +0x20 (n·0x10 redondeado a 32) y n búferes de `tam`, cada uno alineado a 64 desde
 * el fin de los nodos. Todos los nodos en la libre (en orden), la llena vacía. Con n = 0 el asm deja libre_fin = +0x10 (primero − 0x10). */
H4PcmCola* fn_800CA3F8(u32 tam, u32 n) {
    u32 nodos_tam = (n * 0x10 + 0x1F) & ~0x1Fu;
    u32 total = ((((tam + 0x3F) & ~0x3Fu) * n + 0x40 + nodos_tam) + 0x3F) & ~0x1Fu;
    H4PcmCola* q = (H4PcmCola*)fn_800CA154(total);
    u32 nodos, buf, i;

    if (q == NULL) {
        OSReport(lbl_80201DD8);
        return NULL;
    }
    nodos = GADDR(q) + 0x20;
    buf = (nodos + (nodos_tam + 0x3F)) & ~0x3Fu;
    for (i = 0; i < n; i++) {
        H4PcmNodo* nd = H4_PCM(nodos + i * 0x10);
        nd->sig_libre = i == n - 1 ? 0 : nodos + (i + 1) * 0x10;
        nd->sig_llena = 0;
        nd->bytes = 0;
        nd->buf = buf;
        buf = (buf + tam + 0x3F) & ~0x3Fu;
    }
    q->libre = nodos;
    q->libre_fin = nodos + (n - 1) * 0x10;
    q->llena = 0;
    q->llena_fin = 0;
    q->n_llena = 0;
    return q;
}

/* ---- cola de fotogramas ---- */
u32 fn_800CA514(H4ImgCola* q) { return q->n_mostrar; }

H4ImgNodo* fn_800CA51C(H4ImgCola* q) {
    int e = OSDisableInterrupts();
    H4ImgNodo* n = H4_IMG(q->mostrar);
    OSRestoreInterrupts(e);
    return n;
}

H4ImgNodo* fn_800CA554(H4ImgCola* q) {
    int e = OSDisableInterrupts();
    H4ImgNodo* n = H4_IMG(q->mostrar);
    if (n != NULL) {
        u32 sig = n->sig_mostrar;
        if (sig == 0) {
            q->mostrar = 0;
            q->mostrar_fin = 0;
        } else {
            q->mostrar = sig;
        }
        n->sig_mostrar = 0;
        q->n_mostrar = q->n_mostrar - 1;
    }
    OSRestoreInterrupts(e);
    return n;
}

void fn_800CA5D0(H4ImgCola* q, H4ImgNodo* n) {
    int e = OSDisableInterrupts();
    if (q->mostrar == 0) {
        DP_SET(q->mostrar, n);
        DP_SET(q->mostrar_fin, n);
    } else {
        DP_SET(H4_IMG(q->mostrar_fin)->sig_mostrar, n);
        DP_SET(q->mostrar_fin, n);
    }
    n->sig_mostrar = 0;
    q->n_mostrar = q->n_mostrar + 1;
    OSRestoreInterrupts(e);
}

/* Recorre el anillo desde la cabeza (comparando con la cabeza leída al entrar) y desengancha el primer nodo con en_uso == 0 (cmpwi: con
 * signo); si es la cabeza, la cabeza pasa al siguiente (o a 0 si era el único). El nodo sale con sig = ant = 0. */
H4ImgNodo* fn_800CA644(H4ImgCola* q) {
    H4ImgNodo* r = NULL;
    int e = OSDisableInterrupts();
    u32 cab = q->anillo;
    u32 a = cab;

    if (cab != 0) {
        do {
            H4ImgNodo* n = H4_IMG(a);
            if ((s32)n->en_uso == 0) {
                r = n;
                if (a == cab) {
                    u32 sig = n->sig;
                    if (sig == a) {
                        q->anillo = 0;
                        goto fuera;
                    }
                    q->anillo = sig;
                }
                H4_IMG(n->ant)->sig = n->sig;
                H4_IMG(n->sig)->ant = n->ant;
            fuera:
                n->ant = 0;
                n->sig = 0;
                break;
            }
            a = n->sig;
        } while (a != cab);
    }
    OSRestoreInterrupts(e);
    return r;
}

void fn_800CA718(H4ImgCola* q, H4ImgNodo* n) {
    int e = OSDisableInterrupts();
    u32 cab = q->anillo;

    if (cab == 0) {
        DP_SET(n->sig, n);
        DP_SET(n->ant, n);
        DP_SET(q->anillo, n);
    } else {
        H4ImgNodo* c = H4_IMG(cab);
        u32 ult = c->ant;
        DP_SET(c->ant, n);
        n->sig = cab;
        n->ant = ult;
        DP_SET(H4_IMG(ult)->sig, n);
    }
    OSRestoreInterrupts(e);
}

u32 call_zz_800ca12c_2(void* q) {
    fn_800CA12C(q);
    return 1;
}

/* Un bloque: la cola (0x10) en +0, los n nodos desde +0x20 (n·0x18 redondeado a 32) y n búferes de `tam` alineados a 64. Todos en el
 * anillo, en orden; el caso del primero va antes que el del último, así que con n = 1 el nodo queda con ant = él mismo y sig = +0x18
 * (como el asm). La cola de mostrar, vacía. */
H4ImgCola* fn_800CA7A8(u32 tam, u32 n) {
    u32 nodos_tam = (n * 0x18 + 0x1F) & ~0x1Fu;
    u32 total = ((((tam + 0x3F) & ~0x3Fu) * n + 0x40 + nodos_tam) + 0x3F) & ~0x1Fu;
    H4ImgCola* q = (H4ImgCola*)fn_800CA154(total);
    u32 nodos, buf, ult, i;

    if (q == NULL) {
        OSReport(lbl_80201DF8);
        return NULL;
    }
    nodos = GADDR(q) + 0x20;
    buf = (nodos + (nodos_tam + 0x3F)) & ~0x3Fu;
    ult = nodos + (n - 1) * 0x18;
    for (i = 0; i < n; i++) {
        H4ImgNodo* nd = H4_IMG(nodos + i * 0x18);
        if (i == 0) {
            nd->ant = ult;
            nd->sig = nodos + (i + 1) * 0x18;
        } else if (i == n - 1) {
            nd->ant = nodos + (i - 1) * 0x18;
            nd->sig = nodos;
        } else {
            nd->ant = nodos + (i - 1) * 0x18;
            nd->sig = nodos + (i + 1) * 0x18;
        }
        nd->sig_mostrar = 0;
        nd->en_uso = 0;
        nd->tam = tam;
        nd->buf = buf;
        buf = (buf + tam + 0x3F) & ~0x3Fu;
    }
    q->anillo = nodos;
    q->mostrar = 0;
    q->mostrar_fin = 0;
    q->n_mostrar = 0;
    return q;
}

/* ---- accesores del reproductor ---- */
u32 fn_800CA904(HVQM4Player* p) {
    p->parar = 1;
    p->fin_gop = 1;
    return 1;
}

u32 fn_800CA918(HVQM4Player* p) { return p->audio_info[3] & 0xF; }

/* El PCM para el AI: nada mientras llena (+0x3A4) o sin el primer fotograma (+0x39C) o sin audio. Con lbl_80277260 (0 siempre) vacía la
 * cola en la libre y devuelve 0; si no, saca uno y, con `saltar`, lo cambia por el último que haya (devolviendo los de en medio). */
H4PcmNodo* fn_800CA924(HVQM4Player* p) {
    H4PcmNodo* n;
    H4PcmNodo* m;

    if (p->llenando != 0 || p->listo == 0) return NULL;
    if (p->pcm == 0) return NULL;
    if (lbl_80277260.v != 0) {
        while ((n = fn_800CA20C(DP(H4PcmCola, p->pcm))) != NULL) fn_800CAA00(p, n);
        return n;
    }
    n = fn_800CA20C(DP(H4PcmCola, p->pcm));
    if (n != NULL && p->saltar != 0) {
        while ((m = fn_800CA20C(DP(H4PcmCola, p->pcm))) != NULL) {
            fn_800CAA00(p, n);
            n = m;
        }
    }
    return n;
}

void fn_800CAA00(HVQM4Player* p, H4PcmNodo* n) { fn_800CA36C(DP(H4PcmCola, p->pcm), n); }
u32 fn_800CAA24(H4PcmNodo* n) { return n->bytes; }
u32 fn_800CAA2C(H4PcmNodo* n) { return n->buf; }

/* El fotograma a mostrar: nada mientras llena. Con lbl_80277260 o `parar`, vacía la cola de mostrar (liberando cada nodo) y devuelve 0;
 * si no, saca uno y, con `saltar`, se queda con el último; si no hay ninguno, cuenta una falta (+0x444). */
H4ImgNodo* fn_800CAA34(HVQM4Player* p) {
    H4ImgNodo* n;
    H4ImgNodo* m;

    if (p->llenando != 0) return NULL;
    if (lbl_80277260.v != 0 || p->parar != 0) {
        while ((n = fn_800CA554(DP(H4ImgCola, p->imgs))) != NULL) fn_800CAB14(n, 0);
        return n;
    }
    n = fn_800CA554(DP(H4ImgCola, p->imgs));
    if (n != NULL && p->saltar != 0) {
        while ((m = fn_800CA554(DP(H4ImgCola, p->imgs))) != NULL) {
            fn_800CAB14(n, 0);
            n = m;
        }
    }
    if (n == NULL) p->faltas = p->faltas + 1;
    return n;
}

void fn_800CAB14(H4ImgNodo* n, u32 en_uso) { n->en_uso = en_uso; }
u32 fn_800CAB1C(H4ImgNodo* n) { return n->buf; }
u32 fn_800CAB24(HVQM4Player* p) { return ((gu32*)(p->audio_info + 4))->v; }
u32 fn_800CAB2C(HVQM4Player* p) { return p->alto; }
u32 fn_800CAB34(HVQM4Player* p) { return p->ancho; }
u32 fn_800CAB3C(HVQM4Player* p) { return (u32)p->vivo; }

u32 fn_800CAB44(HVQM4Player* p) {
    OSResumeThread((struct OSThread*)p->hilo);
    return 1;
}

void fn_800CAB6C(HVQM4Player* p, u32 fn, u32 arg) {
    p->al_listo = fn;
    p->al_listo_arg = arg;
}

/* Espera al hilo decodificador (su valor de salida, a una local que no se usa) y cierra; con lbl_80277260 (0 siempre) da el error 0xD. */
u32 fn_800CAB78(HVQM4Player* p, gs32* err) {
    u32 r = 1;
    s32 val;

    OSJoinThread((struct OSThread*)p->hilo, &val);
    if (fn_800CB000(p, err) == 0) r = 0;
    if (lbl_80277260.v != 0) {
        if (err != NULL) err->v = 0xD;
        r = 0;
    }
    return r;
}

void fn_800CAC00(HVQM4Player* p, u32 bucle) { p->bucle = (s32)bucle; }
/* ==== FIN DEL BLOQUE A ==== */

/* ==== BLOQUE B (el hilo decodificador: fn_800CAC08, fn_800CB000 … fn_800CBA88, devc_open, fn_800CBFE8, fn_800CC024) — solo B ==== */
/* RKO (23/11/26 13:48) — T8.22 (B): el hilo decodificador del reproductor, desde el asm del DOL (build/G4NJDA/asm/game/HVQM4PlayerEx.s,
 * 0x800CAC08-0x800CBCF8 y 0x800CBFE8-0x800CC054); KAR y Tilka no se han usado. Como el asm:
 * - los campos del reproductor y de las imágenes se releen donde el asm los relee (p->presente tras cada escritura en la imagen: un
 *   puntero de imagen que apuntase dentro del propio reproductor daría lo mismo que en la consola);
 * - las cabeceras de GOP (0x14 B) y de registro (8 B) van en locales del C (en la consola, la pila del hilo): se leen byte a byte en
 *   big-endian, igual que el u32 de +0 del registro del fotograma (el búfer de registro está alineado, pero un llamador cualquiera no);
 * - el «err» es un gs32 (big-endian): una local del llamador o un campo de consola valen igual; NULL = la local del asm (0x8(r1));
 * - el hilo se crea con el OSCreateThread del SO emulado (hilos del port: corrutinas sobre el planificador de la consola, decisión 16);
 *   las esperas activas (fn_800CB120 al acabar) avanzan porque cada vuelta pasa por OSDisableInterrupts (A) o por el anillo (D). */
#include "guest/ppcint.h"   /* PPC_DIVWU (devc_open) */
int OSDisableInterrupts(void);                                   /* os/gos.c */
int OSRestoreInterrupts(int level);
u32 VIGetTvFormat(void);                                          /* os/vi.c */
void OSPanic(const char* file, int line, const char* msg, ...);  /* os/osreport.c */
struct OSThread;
int OSCreateThread(struct OSThread* thread, void* (*func)(void*), void* param, void* stack, u32 stackSize, s32 priority, u16 attr);
int strncmp(const char* a, const char* b, GSIZE n);
struct HVQM4SeqObj;
struct HVQM4VideoInfo;
struct HVQM4DecSound;
void HVQM4InitDecoder(void);                                      /* port/include/hvqm4/hvqm4_port.h */
void HVQM4InitSeqObj(struct HVQM4SeqObj* seq, struct HVQM4VideoInfo* info);
u32 HVQM4BuffSize(struct HVQM4SeqObj* seq);
void HVQM4SetBuffer(struct HVQM4SeqObj* seq, void* workbuff);
void HVQM4DecodeIpic(struct HVQM4SeqObj* seq, const u8* fotograma, u8* present);
void HVQM4DecodePpic(struct HVQM4SeqObj* seq, const u8* fotograma, u8* present, u8* pasada);
void HVQM4DecodeBpic(struct HVQM4SeqObj* seq, const u8* fotograma, u8* present, u8* pasada, u8* futura);
struct HVQM4DecSound* HVQM4DecSoundCreate(const u8* info);
u32 HVQM4DecSoundClose(struct HVQM4DecSound* ds);
u32 HVQM4DecSoundDecode(struct HVQM4DecSound* ds, const u8* cab, u32 n, const u8* src, u32 trama, u8* dst);
u32 HVQM4DecSoundMaxDecodeSize(struct HVQM4DecSound* ds, u32 tam, u32 div);
extern gs32 lbl_80277260;   /* .sbss: 1 = abortar todos los reproductores */
extern gs32 lbl_80277264;   /* .sbss: reproductores abiertos (fn_800CC024/fn_800CBFE8) */
extern gu32 lbl_802769A8;   /* .sdata: µs por campo según el formato de TV (fn_800CBCF8) */
extern u8 lbl_8021BBB0[];   /* .data: "HVQM4 1.5" */
extern u8 lbl_80201E18[];   /* .rodata: el fichero y los textos de OSPanic de devc_open */

#define H4B_DVD(p) DP(void, (p)->dvd)
#define H4B_IMG(v) DP(H4Imagen, (v))
static u32 h4b_rd32(const u8* q) { return (u32)q[0] << 24 | (u32)q[1] << 16 | (u32)q[2] << 8 | q[3]; }
static u32 h4b_rd16(const u8* q) { return (u32)q[0] << 8 | q[1]; }

/* fn_800CAC08 (0x3F8): abrir. Reserva el reproductor (0x460), abre el fichero (anillo de D), lee y comprueba la cabecera, decide si el
 * ritmo cuenta campos (fichero de 29,97 en NTSC/MPAL o de 25 en PAL, con el bit 0-1 de +0x3E), prepara el decodificador, las colas y
 * las imágenes (devc_open), el audio (fn_800CB6E0), la pila y el búfer de registro, y crea el hilo (sin arrancarlo: fn_800CAB44). Cada
 * fallo cierra con fn_800CB000 y deja su código en *err (0xD abortado, 1 sin memoria, 2-8; devc_open 9, audio 0xA/0xB). */
HVQM4Player* fn_800CAC08(const char* path, u32 nbuf, u32 prio, u32 pila_tam, u32 campo, u32 dvd_cb, u32 dvd_arg, gs32* err) {
    gs32 local;
    HVQM4Player* p;

    if (err == NULL) err = &local;
    if (lbl_80277260.v != 0) {
        err->v = 0xD;
        return NULL;
    }
    fn_800CC024();
    switch ((s32)VIGetTvFormat()) {
    case 0: lbl_802769A8.v = 0x412B; break;
    case 2: lbl_802769A8.v = 0x412B; break;
    case 1: lbl_802769A8.v = 0x4E20; break;
    }
    p = (HVQM4Player*)fn_800CA154(0x460);
    if (p == NULL) {
        err->v = 1;
        fn_800CBFE8();
        return NULL;
    }
    p->dvd = 0;
    p->workbuff = 0;
    p->pcm = 0;
    p->imgs = 0;
    p->snd = 0;
    p->pista = 0;
    p->pila = 0;
    p->reg_buf = 0;
    p->reg_tam = 0;
    p->nbuf = nbuf;
    p->al_listo = 0;
    p->al_listo_arg = 0;
    p->sync_audio = 0;
    p->modo = 0;
    p->paso = 0;
    p->fin_gop = 0;
    p->esperas = 0;
    p->saltar = 0;
    p->faltas = 0;
    DP_SET(p->dvd, fn_800CD708(path, dvd_cb, p, dvd_arg));
    if (p->dvd == 0) {
        fn_800CB000(p, NULL);
        err->v = 2;
        return NULL;
    }
    if (fn_800CD4F0(p->magia, 0x44, H4B_DVD(p)) <= 0) {
        fn_800CB000(p, NULL);
        err->v = 3;
        return NULL;
    }
    if (strncmp((const char*)lbl_8021BBB0, p->magia, strlen((const char*)lbl_8021BBB0)) != 0) {
        fn_800CB000(p, NULL);
        err->v = 4;
        return NULL;
    }
    p->por_campo = 0;
    p->campo = 1;
    if ((p->video_info[6] & 3) != 0) {
        if (VIGetTvFormat() == 0 || VIGetTvFormat() == 2) {
            if (p->usec_per_frame == 0x8256 || p->usec_per_frame == 0x8257) p->por_campo = 1;
        }
        if (VIGetTvFormat() == 1 && p->usec_per_frame == 0x9C40) p->por_campo = 1;
    }
    if (p->por_campo == 1) {
        if ((s32)campo == -1)
            p->campo = p->video_info[6] & 1;
        else
            p->campo = campo;
    }
    HVQM4InitDecoder();
    HVQM4InitSeqObj((struct HVQM4SeqObj*)p->seq, (struct HVQM4VideoInfo*)p->video_info);
    p->ancho = h4b_rd16(p->seq + 4);
    p->alto = h4b_rd16(p->seq + 6);
    DP_SET(p->workbuff, fn_800CA154((HVQM4BuffSize((struct HVQM4SeqObj*)p->seq) + 0x1F) & ~0x1Fu));
    if (p->workbuff == 0) {
        fn_800CB000(p, NULL);
        err->v = 5;
        return NULL;
    }
    HVQM4SetBuffer((struct HVQM4SeqObj*)p->seq, DP(void, p->workbuff));
    if (devc_open(p, err) == 0) {
        fn_800CB000(p, NULL);
        return NULL;
    }
    if (fn_800CB6E0(p, err) == 0) {
        fn_800CB000(p, NULL);
        return NULL;
    }
    pila_tam = (pila_tam + 0x1F) & ~0x1Fu;
    DP_SET(p->pila, fn_800CA154(pila_tam));
    if (p->pila == 0) {
        fn_800CB000(p, NULL);
        err->v = 6;
        return NULL;
    }
    if (fn_800CB540(p, p->max_frame_size) == 0) {
        fn_800CB000(p, NULL);
        err->v = 7;
        return NULL;
    }
    if (OSCreateThread((struct OSThread*)p->hilo, fn_800CB120, (void*)p, GP_RAW(u8, p->pila + pila_tam), pila_tam, (s32)prio, 0) == 0) {
        fn_800CB000(p, NULL);
        err->v = 8;
        return NULL;
    }
    p->listo = 0;
    p->vivo = 1;
    p->llenando = 1;
    return p;
}

/* fn_800CB000 (0x120): cerrar y liberar en el orden del asm (búfer de registro, fichero —si la orden de DVD estaba en error (−1),
 * *err = 0xC y devuelve 0—, workbuff, colas, audio, pila y el propio reproductor) y fn_800CBFE8. */
u32 fn_800CB000(HVQM4Player* p, gs32* err) {
    u32 r = 1;

    if (p->reg_buf != 0) {
        fn_800CA12C(DP(void, p->reg_buf));
        p->reg_buf = 0;
        p->reg_tam = 0;
    }
    if (p->dvd != 0) {
        if (call_DVDGetCommandBlockStatus(H4B_DVD(p)) == -1) {
            if (err != NULL) err->v = 0xC;
            r = 0;
        }
        fn_800CD68C(H4B_DVD(p));
        p->dvd = 0;
    }
    if (p->workbuff != 0) {
        fn_800CA12C(DP(void, p->workbuff));
        p->workbuff = 0;
    }
    if (p->imgs != 0) {
        call_zz_800ca12c_2(DP(void, p->imgs));
        p->imgs = 0;
    }
    if (p->pcm != 0) {
        call_zz_800ca12c_1(DP(void, p->pcm));
        p->pcm = 0;
    }
    if (p->snd != 0) {
        HVQM4DecSoundClose(DP(struct HVQM4DecSound, p->snd));
        p->snd = 0;
    }
    if (p->pila != 0) {
        fn_800CA12C(DP(void, p->pila));
        p->pila = 0;
    }
    fn_800CA12C((void*)p);
    fn_800CBFE8();
    return r;
}

/* fn_800CB120 (0x258): el hilo decodificador. Recorre los GOP del fichero (cabecera de 0x14: +0 = distancia al anterior, +4 = cuerpo,
 * +8/+0xC = registros) con fn_800CB378 y se mueve según el modo de antes del GOP (2 pausa: vuelve al mismo y espera; 3 avance: al
 * siguiente y, en el último, pausa; 4 retroceso: al anterior y, en el primero, pausa; otro: al siguiente). Con bucle, vuelve al primero.
 * Al acabar manda la imagen pendiente, apunta lo que queda en las colas, y, si ya mostraba (listo), espera a que se vacíen; luego espera
 * a que no haya lectura en vuelo y baja `vivo`. */
void* fn_800CB120(void* arg) {
    HVQM4Player* p = (HVQM4Player*)arg;
    u32 blocks = p->blocks;
    u32 inicio, i;
    u8 gop[0x14] = {0};   /* la pila de la consola; fn_800CD4F0 la llena (a 0 por si no, como el arnés) */

    p->paso_us = p->usec_per_frame;
    p->reloj_lo = 0;
    p->reloj_hi = 0;
    p->proximo_lo = 0;
    p->proximo_hi = 0;
    p->parar = 0;
    inicio = fn_800CD398(H4B_DVD(p));
    do {
        fn_800CD3A0(H4B_DVD(p), inicio);
        i = 0;
        while (i < blocks && p->parar == 0 && lbl_80277260.v == 0) {
            u32 pos = fn_800CD398(H4B_DVD(p)), sig, ant, modo;

            if (fn_800CD4F0(gop, 0x14, H4B_DVD(p)) <= 0) break;
            sig = pos + (h4b_rd32(gop + 4) + 0x14);
            modo = p->modo;
            ant = pos - h4b_rd32(gop);
            if (fn_800CB378(p, gop) == 0) break;
            switch ((s32)modo) {
            case 3:
                if (i + 1 == blocks) {
                    p->modo = 2;
                    fn_800CD3A0(H4B_DVD(p), pos);
                } else {
                    fn_800CD3A0(H4B_DVD(p), sig);
                    i++;
                }
                break;
            case 4:
                if (i == 0) {
                    p->modo = 2;
                    fn_800CD3A0(H4B_DVD(p), pos);
                } else {
                    fn_800CD3A0(H4B_DVD(p), ant);
                    i--;
                }
                break;
            case 2:
                fn_800CD3A0(H4B_DVD(p), pos);
                fn_800CB5D0(p);
                break;
            default:
                fn_800CD3A0(H4B_DVD(p), sig);
                i++;
                break;
            }
        }
    } while (p->bucle != 0 && p->parar == 0 && lbl_80277260.v == 0);
    fn_800CB7DC(p);
    p->n_mostrar_fin = fn_800CA514(DP(H4ImgCola, p->imgs));
    if (p->pcm == 0)
        p->n_pcm_fin = 0;
    else
        p->n_pcm_fin = fn_800CA1CC(DP(H4PcmCola, p->pcm));
    p->llenando = 0;
    if (p->listo != 0) {
        while (fn_800CA51C(DP(H4ImgCola, p->imgs)) != NULL) {
        }
        if (p->pcm != 0)
            while (fn_800CA1D4(DP(H4PcmCola, p->pcm)) != NULL) {
            }
    }
    p->listo = 0;
    while (fn_800CD654(H4B_DVD(p)) != 0 && lbl_80277260.v == 0) {
    }
    p->vivo = 0;
    return NULL;
}

/* fn_800CB378 (0x1C8): los registros de un GOP (8 B de cabecera: u16 tipo —0 audio, 1 vídeo—, u16 subtipo —0x10/0x20/0x30 I/P/B—,
 * u32 tamaño). Vídeo: búfer nuevo para la presente, decodificar y mandar a mostrar; audio: a la cola de PCM. Con modo 2-4 (o parada)
 * el GOP acaba en el 4.º registro par; en modo 1 (paso a paso) espera cada dos registros salvo el paso pedido. */
u32 fn_800CB378(HVQM4Player* p, const u8* gop) {
    u32 n, total;

    if (p->parar != 0) p->fin_gop = 1;
    if (p->modo == 4)
        p->fin_gop = 1;
    else if (p->modo == 3)
        p->fin_gop = 1;
    else if (p->modo == 2)
        p->fin_gop = 1;
    else
        p->fin_gop = 0;
    total = h4b_rd32(gop + 8) + h4b_rd32(gop + 0xC);
    for (n = 0; n < total;) {
        u8 cab[8] = {0};   /* la pila de la consola; fn_800CD4F0 la llena (a 0 por si no, como el arnés) */
        u32 tam, tipo, sub;
        u8* datos;

        n++;
        if (lbl_80277260.v != 0) return 0;
        if (fn_800CD4F0(cab, 8, H4B_DVD(p)) <= 0) return 0;
        tam = h4b_rd32(cab + 4);
        if (fn_800CB540(p, tam) == 0) return 0;
        datos = DP(u8, p->reg_buf);
        if (fn_800CD4F0(datos, tam, H4B_DVD(p)) <= 0) return 0;
        tipo = h4b_rd16(cab);
        sub = h4b_rd16(cab + 2);
        if (tipo == 1) {
            fn_800CBA88(p);
            if (fn_800CB8CC(p, sub, datos) == 0) return 0;
            fn_800CB7DC(p);
        } else if (tipo == 0) {
            fn_800CB644(p, cab, datos);
        }
        if (n >= 4 && (n & 1) == 0 && p->fin_gop != 0) break;
        if ((n & 1) == 0) {
            if (p->paso == 0 && p->modo == 1) fn_800CB5D0(p);
            p->paso = 0;
        }
    }
    return 1;
}

/* fn_800CB540 (0x90): asegura el búfer de registro (+0x398) de al menos tam B, en múltiplos de 0x8000 (libera el viejo antes). */
u32 fn_800CB540(HVQM4Player* p, u32 tam) {
    u32 n;

    if (tam <= p->reg_tam) return 1;
    n = (tam + 0x7FFF) & ~0x7FFFu;
    if (p->reg_buf != 0) {
        fn_800CA12C(DP(void, p->reg_buf));
        p->reg_buf = 0;
        p->reg_tam = 0;
    }
    DP_SET(p->reg_buf, fn_800CA154(n));
    if (p->reg_buf == 0) return 0;
    p->reg_tam = n;
    return 1;
}

/* fn_800CB5D0 (0x74): una espera más (con candado) y, mientras queden, un campo de VI por vuelta; parar o abortar las anula. */
void fn_800CB5D0(HVQM4Player* p) {
    int e = OSDisableInterrupts();

    p->esperas = p->esperas + 1;
    OSRestoreInterrupts(e);
    while (p->esperas > 0) {
        if (lbl_80277260.v != 0 || p->parar != 0) {
            p->esperas = 0;
            break;
        }
        VIWaitForRetrace();
    }
}

/* fn_800CB644 (0x9C): una trama de audio a la cola de PCM: espera un nodo libre (un campo por vuelta; abortar la tira), decodifica
 * (n = el u32 de +0 de la trama, nodo->bytes = n·4) y lo mete en la llena. */
void fn_800CB644(HVQM4Player* p, const u8* cab, const u8* datos) {
    H4PcmNodo* q;
    u32 n;

    for (;;) {
        q = fn_800CA2FC(DP(H4PcmCola, p->pcm));
        if (q != NULL) break;
        if (lbl_80277260.v != 0) return;
        VIWaitForRetrace();
    }
    n = h4b_rd32(datos);
    q->bytes = n << 2;
    HVQM4DecSoundDecode(DP(struct HVQM4DecSound, p->snd), cab, n, datos + 4, p->pista, DP(u8, q->buf));
    fn_800CA288(DP(H4PcmCola, p->pcm), q);
}

/* fn_800CB6E0 (0xFC): crear el audio si el fichero lo tiene (+0x44 o +0x40 ≠ 0): el decodificador de sonido (*err = 0xB) y la cola de
 * PCM de 2·nbuf tramas del tamaño máximo (HVQM4DecSoundMaxDecodeSize con pistas = (+0x43 & 0xF) + 1; si da 0, el de las muestras por
 * fotograma: (samples_per_sec·usec_per_frame/10⁶ + 0x40)·4 redondeado a 0x80; *err = 0xA). */
u32 fn_800CB6E0(HVQM4Player* p, gs32* err) {
    u32 tam;

    if (h4b_rd32(p->audio_info + 4) == 0 && p->audio_info[0] == 0) return 1;
    DP_SET(p->snd, HVQM4DecSoundCreate(p->audio_info));
    if (p->snd == 0) {
        err->v = 0xB;
        return 0;
    }
    tam = HVQM4DecSoundMaxDecodeSize(DP(struct HVQM4DecSound, p->snd), p->max_audio_size, fn_800CA918(p) + 1);
    if (tam == 0) {
        u32 t = h4b_rd32(p->audio_info + 4) * p->usec_per_frame;

        tam = (((u32)(((u64)t * 0x431BDE83u) >> 50) + 0x40) << 2) & ~0x7Fu;
    } else {
        tam = (tam + 0x40) & ~0x1Fu;
    }
    DP_SET(p->pcm, fn_800CA3F8(tam, p->nbuf << 1));
    if (p->pcm == 0) {
        err->v = 0xA;
        return 0;
    }
    return 1;
}

/* fn_800CB7DC (0xF0): manda a mostrar la imagen pendiente: la presente; si no, la pasada; si ninguna de las dos lo está (0, no −1), la
 * futura. pendiente = 0, nodo->en_uso = 1 y el nodo a la cola de mostrar; 1 si mandó alguna. */
u32 fn_800CB7DC(HVQM4Player* p) {
    H4Imagen* e = H4B_IMG(p->presente);
    s32 pend_presente = e->pendiente;

    if (pend_presente == 1) {
        e->pendiente = 0;
        DP(H4ImgNodo, H4B_IMG(p->presente)->nodo)->en_uso = 1;
        fn_800CA5D0(DP(H4ImgCola, p->imgs), DP(H4ImgNodo, H4B_IMG(p->presente)->nodo));
        return 1;
    }
    e = H4B_IMG(p->pasada);
    if (e->pendiente == 1) {
        e->pendiente = 0;
        DP(H4ImgNodo, H4B_IMG(p->pasada)->nodo)->en_uso = 1;
        fn_800CA5D0(DP(H4ImgCola, p->imgs), DP(H4ImgNodo, H4B_IMG(p->pasada)->nodo));
        return 1;
    }
    if (e->pendiente == 0 && pend_presente == 0) {
        e = H4B_IMG(p->futura);
        if (e->pendiente == 1) {
            e->pendiente = 0;
            DP(H4ImgNodo, H4B_IMG(p->futura)->nodo)->en_uso = 1;
            fn_800CA5D0(DP(H4ImgCola, p->imgs), DP(H4ImgNodo, H4B_IMG(p->futura)->nodo));
            return 1;
        }
    }
    return 0;
}

/* RKO (23/11/26 18:37) — T8.23 (C): EL COSTE DE DECODIFICAR (decisión del usuario del 23/11/26): un tiempo virtual fijo por fotograma I y otro por P, que el hilo
 * decodificador gasta tras decodificar con gos_gastar (os/gos.h: las alarmas y el hilo de muestra, prioridad 8, siguen entrando; fuera del SO en
 * marcha —el arnés de ppcdiff— no hace nada: el coste es del SO del port, no del juego). Medido en Dolphin 2606 (build/dolphin_video/vid_t1.txt,
 * ejecución t1 de T8.19, ganchos en la ENTRADA de HVQM4DecodeIpic/Ppic, líneas VID DI/DP; build/t823/c/py/coste_dec.py): el intervalo entre dos
 * entradas seguidas del mismo vídeo SIN NADA entre medias (ni retrace, ni callback del anillo, ni AI, ni el hilo de muestra: el hilo no esperó
 * ni le quitaron la CPU), que es decodificar y lo que el hilo hace hasta el siguiente (mandarlo a mostrar, leer los registros, el audio del GOP).
 * I: 2 intervalos limpios, 543 325 (8ing) y 551 288 (Tomy) → la mediana, 547 306 (13,5 ms); la apertura, con un retrace dentro, 1 000 819.
 * P: 11 limpios, 227 879-479 739 → la mediana, 232 823 (5,7 ms): 8ing 227 879-232 823 (6), apertura 327 909-368 677 (3), Tomy 373 052 y 479 739.
 * El coste real varía con el fotograma (×2 en la apertura y Tomy, que mueven más): con una cifra por tipo solo el arranque de 8ing (el único que
 * espera a la CPU y no al disco: al_listo lo marca el último P) lo nota. B (no hay en la ISO): como P.
 * RKO (23/11/26 18:39) — T8.23 (C): esos intervalos de Dolphin son TODA la CPU del hilo entre dos entradas, y el port ya cobra parte: cada rehabilitación de
 * interrupciones del bucle (colas, anillo) gasta un busy tick (1 024 al jugar y en `video reproductor`). Medido en el port (gdb en
 * HVQM4DecodeIpic/Ppic, `video reproductor --fichero 8ing`, sin coste): 6 busy ticks de una entrada de I a la siguiente y 7 de P a P. Se restan
 * para no contarlos dos veces: I = 547 306 − 6 144, P = 232 823 − 7 168. */
/* (T8.23, sustituidas en T8.24 por h4_coste: se quedan como referencia)
#define H4_COSTE_I (547306 - 6 * 1024)
#define H4_COSTE_P (232823 - 7 * 1024)
*/
/* RKO (23/11/26 22:00) — T8.24 (C): EL COSTE SEGÚN EL FOTOGRAMA (decisión del usuario del 23/11/26: el coste fijo no explicaba el final, que en Dolphin va
 * tarde: escena 1 con el final 7396 frames en Dolphin —build/t824/c/dol/t3, solo alinear.hooks— frente a 7056 en el port con el coste fijo).
 * Medido igual que arriba (intervalo entre dos entradas seguidas de HVQM4DecodeIpic/Ppic del mismo vídeo SIN el hilo de muestra entre medias;
 * interrupciones —VI, AI, callback del anillo— sí: 120 P y 5 I) en build/dolphin_video/vid_t1.txt (Tomy, 8ing, apertura) y build/t824/c/dol/t2
 * (el final con el gancho de C), frente a lo que la cabecera del fotograma ya dice SIN decodificar: los tamaños (u32) de sus flujos, en
 * datos + desplazamiento (P/B: 17 desplazamientos en fotograma+8…+0x48, datos = fotograma+0x4C; I: 16 en +8…+0x44, datos = +0x48;
 * fotograma = lo que recibe HVQM4Decode*: el registro tras su marca). Ajuste por mínimos cuadrados (build/t824/c/coste/: regs.py, interv.py,
 * ajuste4.py, resto.py; coeficientes en punto fijo ×2^8, enteros, sin coma flotante):
 *   P: un término por flujo: R² 0,9985, |err| medio 13 k, máx 65 k ticks; validación cruzada (10 pliegues) 17 k / 91 k; sin sesgo por vídeo.
 *      (Con solo los bytes del registro, R² 0,963 y Tomy −30 %: descartado.) En los tramos en que el final va tarde en Dolphin, medido −
 *      predicho = −3 k sin copia de teselas en el intervalo, +54 k con una: el hilo de muestra (~55 k por copia) no se cobra aquí.
 *   I: a + b·Σ tamaños: 544 491 + 12,217/B (5 puntos, R² 0,9992, máx 25 k).
 * Los intervalos incluyen el OSReport de los ganchos de tiempo (≈ 5,7 k ticks por fotograma, t2 frente a t3) y, como antes, se restan los
 * busy ticks que el port ya cobra en ese tramo (6 × 1024 en I, 7 × 1024 en P). Desplazamientos fuera del búfer de registro (+0x394): el
 * flujo no cuenta (en la ISO no pasa). Nunca negativo. */
static const s32 h4_coste_p256[18] = {52164889, 46427, -13639, 31729, -62273, 17982, 7550, -1007, -8655, 91506, 6668, -11977, -164142,
                                      -2301, 3524, 8102, -22335, 6025};
#define H4_COSTE_I_A256 139389696   /* 544 491 × 256 */
#define H4_COSTE_I_B256 3128        /* 12,217 × 256 */
static s64 h4_coste(const HVQM4Player* p, u32 t, const u8* fotograma) {
    const u8* f = fotograma + 4;
    u32 nflujos = t == 0x10 ? 16u : 17u, base = t == 0x10 ? 0x48u : 0x4Cu, lim = p->reg_tam, i;
    s64 c = t == 0x10 ? (s64)H4_COSTE_I_A256 : (s64)h4_coste_p256[0];

    /* el búfer de registro es de ≤ 0x20000 B con la ISO (el mayor registro, un I del final, 103 789 B → 4 × 0x8000); con más de 1 MiB (un
     * +0x394 que no es de verdad: el arnés de ppcdiff) no se lee nada fuera del fotograma: solo el término fijo */
    if (lim > 0x100000u) lim = 0;

    for (i = 0; i < nflujos; i++) {
        u32 off = h4b_rd32(f + 8 + 4 * i), tam;

        if (off > lim || 4 + base + off + 4 > lim) continue;
        tam = h4b_rd32(f + base + off);
        c += (s64)(t == 0x10 ? H4_COSTE_I_B256 : h4_coste_p256[1 + i]) * (s64)tam;
    }
    if (c < 0) return 0;   /* (no pasa con la ISO; antes del desplazamiento: sin >> de un negativo) */
    c = (c >> 8) - (t == 0x10 ? 6 : 7) * 1024;
    return c < 0 ? 0 : c;
}
void gos_gastar(s64 ticks); /* os/gos.h (libscon4_os): prototipo local, el C de src/ no incluye cabeceras del port */

/* fn_800CB8CC (0x1BC): decodifica un fotograma (tipo & 0xFFFF: 0x10 I, 0x20 P, 0x30 B) en la presente con las otras dos de referencia.
 * Antes de un I/P la futura pasa a pasada (y la vieja pasada a futura, sin fotograma); un P sin pasada o un B sin ninguna referencia
 * devuelve 0, sin decodificar, igual que un tipo desconocido (este, tras el intercambio). Tras un I/P la presente pasa a futura. La
 * imagen decodificada: hecha = pendiente = 1, marca = el u32 de +0 del registro; el flujo empieza en +4. */
u32 fn_800CB8CC(HVQM4Player* p, u32 tipo, const u8* fotograma) {
    u32 t = tipo & 0xFFFF;
    u32 marca = h4b_rd32(fotograma);
    struct HVQM4SeqObj* seq = (struct HVQM4SeqObj*)p->seq;

    if (t != 0x30) {
        u32 a = p->pasada;

        p->pasada = p->futura;
        p->futura = a;
        H4B_IMG(p->futura)->hecha = 0;
    }
    if ((t == 0x20 && H4B_IMG(p->pasada)->hecha == 0) ||
        (t == 0x30 && H4B_IMG(p->pasada)->hecha == 0 && H4B_IMG(p->futura)->hecha == 0))
        return 0;
    switch ((s32)t) {
    case 0x10:
        HVQM4DecodeIpic(seq, fotograma + 4, DP(u8, H4B_IMG(p->presente)->buf));
        break;
    case 0x20:
        HVQM4DecodePpic(seq, fotograma + 4, DP(u8, H4B_IMG(p->presente)->buf), DP(u8, H4B_IMG(p->pasada)->buf));
        break;
    case 0x30:
        HVQM4DecodeBpic(seq, fotograma + 4, DP(u8, H4B_IMG(p->presente)->buf), DP(u8, H4B_IMG(p->pasada)->buf),
                        DP(u8, H4B_IMG(p->futura)->buf));
        break;
    default:
        return 0;
    }
    gos_gastar(h4_coste(p, t, fotograma)); /* RKO (23/11/26 18:37) — T8.23 (C): el coste de decodificar (arriba); RKO (23/11/26 22:00) — T8.24 (C): según el fotograma */
    H4B_IMG(p->presente)->hecha = 1;
    H4B_IMG(p->presente)->pendiente = 1;
    H4B_IMG(p->presente)->marca = marca;
    if (t != 0x30) {
        u32 a = p->presente;

        p->presente = p->futura;
        p->futura = a;
    }
    return 1;
}

/* fn_800CBA88 (0xD4): búfer nuevo para la presente: saca del anillo el primer nodo libre; mientras no hay, baja `llenando` y, la primera
 * vez que se llena la cola sin reloj (reloj = 0) y sin lectura en vuelo, pone reloj = 1, listo = 1 y llama a al_listo(p, arg). El nodo
 * viejo de la presente vuelve al final del anillo. */
void fn_800CBA88(HVQM4Player* p) {
    H4ImgNodo* q;

    while ((q = fn_800CA644(DP(H4ImgCola, p->imgs))) == NULL) {
        p->llenando = 0;
        if (p->vivo != 0 && (p->reloj_hi | p->reloj_lo) == 0 && fn_800CD654(H4B_DVD(p)) == 0) {
            p->reloj_lo = 1;
            p->reloj_hi = 0;
            p->listo = 1;
            if (p->al_listo != 0) GFNCALL(void (*)(HVQM4Player*, u32), p->al_listo)(p, p->al_listo_arg);
        }
    }
    fn_800CA718(DP(H4ImgCola, p->imgs), DP(H4ImgNodo, H4B_IMG(p->presente)->nodo));
    DP_SET(H4B_IMG(p->presente)->nodo, q);
    H4B_IMG(p->presente)->buf = q->buf;
}

/* devc_open (0x19C): la cola de fotogramas (nbuf búferes de img_tam = ancho·alto·(h·v + 2)/(h·v), divwu) y las tres imágenes con un nodo
 * cada una (hecha = 0, pendiente = −1); si falta un nodo, OSPanic (en la consola para) y *err = 9. */
u32 devc_open(HVQM4Player* p, gs32* err) {
    u32 hv = (u32)p->seq[8] * p->seq[9];

    p->img_tam = PPC_DIVWU(h4b_rd16(p->seq + 4) * h4b_rd16(p->seq + 6) * (hv + 2), hv);
    DP_SET(p->imgs, fn_800CA7A8(p->img_tam, p->nbuf));
    if (p->imgs == 0) {
        err->v = 9;
        return 0;
    }
    DP_SET(p->img[0].nodo, fn_800CA644(DP(H4ImgCola, p->imgs)));
    if (p->img[0].nodo == 0) {
        OSPanic((const char*)lbl_80201E18, 0x11D, (const char*)lbl_80201E18 + 0x10);
        err->v = 9;
        return 0;
    }
    DP_SET(p->img[1].nodo, fn_800CA644(DP(H4ImgCola, p->imgs)));
    if (p->img[1].nodo == 0) {
        OSPanic((const char*)lbl_80201E18, 0x122, (const char*)lbl_80201E18 + 0x38);
        err->v = 9;
        return 0;
    }
    DP_SET(p->img[2].nodo, fn_800CA644(DP(H4ImgCola, p->imgs)));
    if (p->img[2].nodo == 0) {
        OSPanic((const char*)lbl_80201E18, 0x127, (const char*)lbl_80201E18 + 0x60);
        err->v = 9;
        return 0;
    }
    p->img[0].hecha = 0;
    p->img[0].pendiente = -1;
    p->img[1].hecha = 0;
    p->img[1].pendiente = -1;
    p->img[2].hecha = 0;
    p->img[2].pendiente = -1;
    p->img[0].buf = DP(H4ImgNodo, p->img[0].nodo)->buf;
    p->img[1].buf = DP(H4ImgNodo, p->img[1].nodo)->buf;
    p->img[2].buf = DP(H4ImgNodo, p->img[2].nodo)->buf;
    DP_SET(p->pasada, &p->img[0]);
    DP_SET(p->presente, &p->img[1]);
    DP_SET(p->futura, &p->img[2]);
    return 1;
}

/* fn_800CBFE8 (0x3C) / fn_800CC024 (0x30): el contador de reproductores abiertos, con candado (no baja de 0). */
void fn_800CBFE8(void) {
    int e = OSDisableInterrupts();

    if (lbl_80277264.v > 0) lbl_80277264.v = lbl_80277264.v - 1;
    OSRestoreInterrupts(e);
}

void fn_800CC024(void) {
    int e = OSDisableInterrupts();

    lbl_80277264.v = lbl_80277264.v + 1;
    OSRestoreInterrupts(e);
}
/* ==== FIN DEL BLOQUE B ==== */

/* ==== BLOQUE C (fn_800C9DCC, fn_800CBCF8, h4m_play, fn_800CC1B8, fn_800CC298, fn_800CC2E8, fn_800CC344) — solo C ==== */
/* RKO (23/11/26 13:49) — T8.22 (C): el C del port de las 7 de C. Del asm de build/G4NJDA/asm/game/HVQM4PlayerEx.s. */
#include <stddef.h>
#include <stdint.h>
#include "game/slib.h"
#include "game/tsk.h"
unsigned long long gunimpl_hit(uint32_t addr, const char* name, void* caller);   /* guestfn.h (port) */
int gos_videos(void);   /* os/videos.h (libscon4_os) */
/* el SDK y el juego que llaman estas 7 (firmas de sus definiciones en el port: os/, game/) */
u32 VIGetNextField(void);
typedef struct OSThread OSThread;
int OSCreateThread(OSThread* thread, void* (*func)(void*), void* param, void* stack, u32 stackSize, s32 priority, u16 attr);
s32 OSResumeThread(OSThread* thread);
int OSIsThreadTerminated(OSThread* thread);
s32 fn_8000EF78(s32 mode);
void display_system_message(int msg, int x);
void Debug_PadPollRawQueueCount(void);
void fn_80011884(void);
void fn_80012140(int reset);
void handle_controller_inputs(void);
void wP_RunObjectFrameFunctions(void);
void fn_80011804(void);
void fn_800CEB1C(void);
void fn_80086ABC(u16 ntex, u32 flags);
void fn_80011C64(int unused);
void fn_80011A18(void);
void fn_80014CC4(void);
void fn_800119E8(void);
void fn_80011BAC(void);
void fn_800869A0(void);
extern gu32 lbl_802769A8;   /* µs por campo de VI: 0x412B NTSC/MPAL/eurgb60, 0x4E20 PAL (fn_800CAC08) */
extern gu32 lbl_802769AC;   /* el último sync_audio avisado (−1 = ninguno; .sdata) */
extern u8 lbl_80201E18[];   /* cadenas de HVQM4PlayerEx (.rodata): +0x88/+0x94/+0xA0 = avisos del sync */
extern u8 lbl_80210578[];   /* {Tomy, opening, ending, 8ing}: punteros de consola a los nombres */
extern u8 lbl_8024B1C0[];   /* HSD_VIData (video.c); +0x48 */
extern u8 lbl_80279960[];   /* .sdata2: la palabra que fn_800CC344 copia en lbl_8024B1C0+0x48 (lwz/stw: copia de bits) */

#define H4_RU32(p) (((u32)((const u8*)(p))[0] << 24) | ((u32)((const u8*)(p))[1] << 16) | ((u32)((const u8*)(p))[2] << 8) | \
                    (u32)((const u8*)(p))[3])

/* fn_800C9DCC (0x350): el fotograma del decodificador (Y de ancho×alto y luego U y V de (ancho/2)×(alto/2)) a las teselas de GX que
 * dibuja fn_80085D44 (modo 0x40): Y en I8 (teselas de 8×4: 4 filas de 8 B) y UV en IA8 (teselas de 4×4 de U,V: palabra = U0 V0 U1 V1)
 * en dst (Y: ancho·alto B; UV: (ancho/2)·(alto/2)·2 B detrás), y DCFlushRange de todo. Como el asm:
 * - la Y avanza de 4 en 4 filas con paso `ancho & ~3` (clrrwi 2) y la fila 0 del siguiente grupo es por donde quedó la fila 3
 *   (mr r11, r25): con un ancho que no sea múltiplo de 8 el asm lee y copia de más, igual aquí;
 * - teselas por fila = (ancho + 7) >> 3 (srwi: sin signo), de dos en dos y la impar suelta; los bucles miran el signo (cmpwi);
 * - las palabras se copian byte a byte (lwz/stw de consola = los mismos 4 bytes: nada de gu32 sobre direcciones sin alinear). */
void fn_800C9DCC(const u8* src, u8* dst, u32 ancho, u32 alto) {
    u32 paso = ancho & ~3u;
    const u8* f0 = src;
    const u8* f1 = f0 + paso;
    const u8* f2 = f1 + paso;
    const u8* f3 = f2 + paso;
    u8* d = dst;
    s32 filas = (s32)alto;
    while (filas > 0) {
        if ((s32)ancho > 0) {
            u32 n = (ancho + 7) >> 3;
            u32 i;
            for (i = 0; i < n; i++) {   /* el asm hace las parejas y luego la suelta: el mismo orden de lectura y escritura */
                memcpy(d + 0x00, f0, 8);
                memcpy(d + 0x08, f1, 8);
                memcpy(d + 0x10, f2, 8);
                memcpy(d + 0x18, f3, 8);
                f0 += 8, f1 += 8, f2 += 8, f3 += 8, d += 0x20;
            }
        }
        f0 = f3;
        f1 = f3 + paso;
        f2 = f1 + paso;
        f3 = f2 + paso;
        filas -= 4;
    }
    {
        u32 tam_y = ancho * alto;
        u32 aw = ancho >> 1, ah = alto >> 1;
        u32 tam_c = aw * ah;
        const u8* u[4];
        const u8* v[4];
        s32 cf = (s32)ah;
        int k;
        u[0] = src + tam_y;
        u[1] = u[0] + aw;
        u[2] = u[1] + aw;
        u[3] = u[2] + aw;
        v[0] = u[0] + tam_c;
        v[1] = v[0] + aw;
        v[2] = v[1] + aw;
        v[3] = v[2] + aw;
        d = dst + tam_y;
        while (cf > 0) {
            if ((s32)aw > 0) {
                u32 n = (aw + 3) >> 2;
                u32 i;
                for (i = 0; i < n; i++) {
                    for (k = 0; k < 4; k++) {
                        d[0] = u[k][0], d[1] = v[k][0], d[2] = u[k][1], d[3] = v[k][1];
                        d[4] = u[k][2], d[5] = v[k][2], d[6] = u[k][3], d[7] = v[k][3];
                        u[k] += 4, v[k] += 4, d += 8;
                    }
                }
            }
            u[0] = u[3], v[0] = v[3];
            for (k = 1; k < 4; k++) u[k] = u[k - 1] + aw, v[k] = v[k - 1] + aw;
            cf -= 4;
        }
        DCFlushRange(dst, tam_y + tam_c * 2);
    }
}

/* fn_800CBCF8 (0x2F0): el ritmo. Lo llama una vez por campo de VI quien muestra (T8.23: el hilo de teselas); 1 = toca sacar fotograma.
 * El reloj (+0x3D0, u64 en µs) avanza por campo: con por_campo (fichero de 29,97/25 en su TV), un fotograma (+0x3E4) solo en los campos
 * cuya paridad (VIGetNextField) es +0x3C8, es decir, uno cada dos campos; si no, lbl_802769A8 µs (un campo) en cada uno. Hay fotograma
 * cuando reloj ≥ próximo (+0x3D8, u64); entonces próximo avanza un fotograma, o ×9/10 / ×10/9 si el audio va desfasado (solo sin
 * por_campo, en modo 0 y con audio: diferencia entre las colas de fotogramas y de PCM > 2 / < −2, con histéresis hasta volver a 0),
 * y avisa del cambio de sync con OSReport(«= / * / +», n_img, n_pcm, dif) (la 1.ª vez, −1, no). Antes del primer fotograma (+0x39C) o llenando (+0x3A4): 0. */
u32 fn_800CBCF8(HVQM4Player* p) {
    u64 reloj, prox;
    if (p->listo == 0) return 0;
    if (p->llenando != 0) return 0;
    reloj = ((u64)p->reloj_hi << 32) | p->reloj_lo;
    if (p->por_campo == 1) {
        if (p->campo == VIGetNextField()) reloj += p->paso_us;
    } else {
        reloj += lbl_802769A8.v;
    }
    p->reloj_lo = (u32)reloj;
    p->reloj_hi = (u32)(reloj >> 32);
    prox = ((u64)p->proximo_hi << 32) | p->proximo_lo;
    if (reloj < prox) return 0;
    if (p->por_campo == 0 && p->modo == 0 && p->pcm != 0) {
        s32 n_img = (s32)fn_800CA514(DP(H4ImgCola, p->imgs));
        s32 n_pcm = (s32)fn_800CA1CC(DP(H4PcmCola, p->pcm));
        s32 dif = n_img - n_pcm;
        u32 s;
        u32 previo;
        if (n_pcm <= 1 || n_img <= 1) {
            p->sync_audio = 0;
        } else if (dif > 2) {
            p->sync_audio = 1;
        } else if (dif < -2) {
            p->sync_audio = 2;
        } else if (p->sync_audio == 1) {
            if (dif <= 0) p->sync_audio = 0;
        } else if (p->sync_audio == 2) {
            if (dif >= 0) p->sync_audio = 0;
        }
        s = p->sync_audio;
        if (s == 0) prox += p->paso_us;
        else if (s == 1) prox += (u32)(p->paso_us * 9u) / 10u;
        else prox += (u32)(p->paso_us * 10u) / 9u;
        p->proximo_lo = (u32)prox;
        p->proximo_hi = (u32)(prox >> 32);
        previo = lbl_802769AC.v;
        if (previo != p->sync_audio) {
            if (previo != 0xFFFFFFFFu) {
                switch ((s32)p->sync_audio) {
                case 0: OSReport((const char*)(lbl_80201E18 + 0x88), n_img, n_pcm, dif); break;
                case 1: OSReport((const char*)(lbl_80201E18 + 0x94), n_img, n_pcm, dif); break;
                case 2: OSReport((const char*)(lbl_80201E18 + 0xA0), n_img, n_pcm, dif); break;
                default: break;
                }
            }
            lbl_802769AC.v = p->sync_audio;
        }
    } else {
        prox += p->paso_us;
        p->proximo_lo = (u32)prox;
        p->proximo_hi = (u32)(prox >> 32);
    }
    return 1;
}

/* RKO (22/11/26 23:43) — T8.19 (B): C del port de h4m_play (0x800CC054, 0x164). Decisión 18 de la ADR 007: empieza con
 * `if (SCON4() || !videos) return;`, que equivale al `blr` que pone SCON4 en su entrada (docs/scon4/inventory.md) y cubre a story_ending
 * (chr_obj.c), que la llama sin mirar SCON4(). Con SCON4_VIDEOS apagada (por defecto en todo; os/videos.h) vuelve sin tocar nada: la
 * simulación es la de hoy, solo que la llamada ya no pasa por el stub UNIMPL (los 34 escenarios de G4NJDA la llaman 3 veces en la
 * escena 1: el informe de UNIMPL deja de contarla; regresión con --unimpl-portadas …,h4m_play). Los llamadores no usan lo que devuelve
 * (GameState+0x4C en el asm; m_main.c y chr_obj.c lo descartan), así que va como void, igual que en game/game.h.
 * Encendida, mientras falte el reproductor (el resto del cuerpo: fn_800CEB1C, 10 × fn_800116D0, la pila de 0x2638 B de F_LoadMalloc, los
 * hilos fn_800CC1B8 y fn_800CC2E8, el fundido y SLIB_M_Free, todo sobre funciones aún en stub), lo más honesto es no simular medio vídeo:
 * se porta como su stub UNIMPL de siempre, con su dirección del DOL (estricto: aborta diciendo qué falta; tolerante: lo apunta en el
 * informe, devuelve y el juego sigue sin vídeo; nunca se cuelga). scon4-core lo avisa al arrancar. */
/* RKO (23/11/26 01:40) — T8.19 (orq): sin incluir guestfn.h (cabecera del port, fuera de -Iinclude: check.sh compila el C del juego solo
 * con include/); el prototipo, el mismo que port/include/guestfn.h. */
/* RKO (23/11/26 13:49) — T8.22 (C): trasladado desde movie_sub_HVQM.c a su TU, y con el cuerpo del asm portado detrás de la puerta: apagada,
 * igual que en T8.19 (vuelve en el acto); encendida, sigue el UNIMPL mientras H4M_PLAY_ENTERO sea 0, porque el cuerpo arranca los dos
 * hilos sobre la máquina de estados de movie_sub (fn_800CD17C, h4m_load_, fn_800CCDB0, fn_800CD0AC: T8.23, hoy stubs) y simularía medio
 * vídeo. T8.23 lo pone a 1 cuando movie_sub tenga su C. H4M_PPCDIFF (solo en la copia que compila ppcdiff, build/t822/c/) quita la puerta
 * para comparar el cuerpo con el asm, que no la tiene. */
/* RKO (23/11/26 18:46) — T8.23 (B): a 1: movie_sub_HVQM.c tiene su C entero (las 17 de T8.23). Con SCON4_VIDEOS=1, h4m_play reproduce de verdad;
 * apagada (por defecto en todo), sigue volviendo en el acto por la puerta de arriba, sin tocar nada. */
#ifndef H4M_PLAY_ENTERO
#define H4M_PLAY_ENTERO 1
#endif
void h4m_play(int movie, int a, int b) {
    H4mPlayBloque* blk;
    int i;
    u32 b1;
#if !defined(H4M_PPCDIFF)
    if (SCON4() || !gos_videos()) return;
    if (!H4M_PLAY_ENTERO) {
        (void)gunimpl_hit(0x800CC054u, "h4m_play", __builtin_return_address(0));
        return;
    }
#endif
    fn_800CEB1C();
    for (i = 0; i < 10; i++) fn_800116D0();
    blk = (H4mPlayBloque*)F_LoadMalloc(lbl_80222BA8, 0x2638);
    memset(blk, 0, 0x2638);
    b1 = (u32)b & 1u;   /* clrlwi. r30, r30, 31: desde aquí el asm solo guarda el bit 0 */
    if (b1 == 0) {
        fn_80086ABC(0x100, 1);
        fn_80011C64(0);
        fn_80011A18();
    }
    lbl_8022342C.result = 0;
    lbl_8022342C.unk50 = 0;
    blk->args.movie = movie;
    blk->args.a = a;
    OSCreateThread((OSThread*)blk->hilo_juego, fn_800CC1B8, (u8*)blk + offsetof(H4mPlayBloque, args), blk->pila_juego + 0x1000, 0x1000, 0xE, 1);
    OSCreateThread((OSThread*)blk->hilo_video, fn_800CC2E8, (u8*)blk + offsetof(H4mPlayBloque, args), blk->pila_video + 0x1000, 0x1000, 0xF, 1);
    OSResumeThread((OSThread*)blk->hilo_video);
    OSResumeThread((OSThread*)blk->hilo_juego);
    while (!OSIsThreadTerminated((OSThread*)blk->hilo_juego)) VIWaitForRetrace();
    while (!OSIsThreadTerminated((OSThread*)blk->hilo_video)) VIWaitForRetrace();
    fn_80014CC4();
    if (b1 == 0) {
        fn_800119E8();
        fn_80011BAC();
        fn_800869A0();
    } else {
        lbl_8022342C.result = 0;
    }
    SLIB_M_Free(GADDR(lbl_80222BA8), (u8*)blk);
}

/* fn_800CC1B8 (0xE0): el hilo del juego durante el vídeo (prioridad 14): el bucle de frame de siempre (mando, tareas 0-5, objetos,
 * tareas 5-0x19) y, si no hay mensaje del disco y la máquina está en reproducción (GameState+0x4C == 2), START (fn_800CC43C con el
 * `a` de h4m_play) o el fin del vídeo (fn_800CCD50 y fn_800CCD04 == 0) la pasan a parar (+1). Hasta que +0x4C < 0. */
void* fn_800CC1B8(void* arg) {
    H4mPlayArgs* args = (H4mPlayArgs*)arg;
    fn_800116D0();
    while (lbl_8022342C.result >= 0) {
        Debug_PadPollRawQueueCount();
        fn_80011884();
        lbl_8022342C.padQueue = 0;
        fn_80012140(0);
        handle_controller_inputs();
        TsksExec(0, 5);
        if (fn_800CC298() != 0 && lbl_8022342C.result == 2 &&
            fn_800CC43C(args->a, (gs32*)((u8*)&lbl_8022342C + offsetof(GameState, result))) == 0) {
            fn_800CCD50();
            if (fn_800CCD04() == 0) lbl_8022342C.result = lbl_8022342C.result + 1;
        }
        wP_RunObjectFrameFunctions();
        TsksExec(5, 0x19);
        fn_80011804();
    }
    return NULL;
}

/* fn_800CC298 (0x50): el estado de la unidad al tipo de mensaje del sistema (fn_8000EF78) y, si hay que enseñarlo (GameState+0xC74 &
 * 0x83), display_system_message(+0xC6C, 0) y 0; si no, 1. */
u32 fn_800CC298(void) {
    fn_8000EF78(DVDGetDriveStatus());
    if (lbl_8022342C.flagsC74 & 0x83) {
        display_system_message(lbl_8022342C.sysMessage, 0);
        return 0;
    }
    return 1;
}

/* fn_800CC2E8 (0x5C): el hilo del vídeo (prioridad 15): un paso de la máquina por VI hasta que +0x4C < 0. */
void* fn_800CC2E8(void* arg) {
    H4mPlayArgs* args = (H4mPlayArgs*)arg;
    while (lbl_8022342C.result >= 0) {
        fn_800CC344(lbl_8022342C.result, args->movie, args->a);
        VIWaitForRetrace();
    }
    return NULL;
}

/* fn_800CC344 (0xF8): un paso de la máquina de GameState+0x4C: 0 montar (fn_800CD17C) → 1 abrir el fichero (h4m_load_ con el nombre
 * de lbl_80210578[movie]) → 2 reproduciendo (con movie == 1, la apertura, y movie_sub en 9, copia lbl_80279960 en lbl_8024B1C0+0x48;
 * de 2 sale el hilo del juego) → 3 parar (fn_800CCDB0) → 4 liberar (fn_800CD0AC) y −1. `a` no se usa (r5 del llamador). */
u32 fn_800CC344(s32 estado, s32 movie, s32 a) {
    (void)a;
    switch (estado) {
    case 0:
        fn_800CD17C();
        lbl_8022342C.result = lbl_8022342C.result + 1;
        break;
    case 1:
        /* RKO (23/11/26 18:31) — T8.23 (B): con el movie (r4 sigue siendo el 2.º argumento al llegar al bl: h4m_load_ lo usa para el volumen) */
        h4m_load_(DP(const char, H4_RU32(DP(u8, GADDR(lbl_80210578) + (u32)movie * 4u))), movie);   /* lwzx: la suma, en 32 bits */
        lbl_8022342C.result = lbl_8022342C.result + 1;
        break;
    case 2:
        if (fn_800CCD40() == 9 && movie == 1) memcpy(lbl_8024B1C0 + 0x48, lbl_80279960, 4);
        break;
    case 3:
        fn_800CCDB0();
        lbl_8022342C.result = lbl_8022342C.result + 1;
        break;
    case 4:
        fn_800CD0AC();
        lbl_8022342C.result = -1;
        break;
    default:
        break;
    }
    return 0;
}
/* ==== FIN DEL BLOQUE C ==== */
#endif
