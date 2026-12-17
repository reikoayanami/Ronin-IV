/* RKO (27/09/26 15:46) — T5.39: trozo sin nombre (0x800CDB50-0x800CE2DC, G4NJDA; entre movie_sub_HVQM.c y la cola de sonido): audio en streaming del disco (DTK: cola de pistas, volumen, estados). En el DOL, su asm original; en el port, C de los accesores. */
#include "guest/gmem.h"
#include "game/cxx.h"

EXTERN_C_BEGIN
EXTERN_C_END

#if defined(__MWERKS__)
void AIRegisterStreamCallback();
void AIResetStreamSampleCount();
void AISetStreamPlayState();
void AISetStreamTrigger();
void AISetStreamVolLeft();
void AISetStreamVolRight();
void DVDClose();
void DVDOpen();
void DVDPrepareStreamAsync();
void OSDisableInterrupts();
void OSReport();
void OSRestoreInterrupts();
void DVDCancelStreamAsync();
void DVDGetStreamPlayAddrAsync();
void DVDStopStreamAtEndAsync();
void DVDGetStreamErrorStatusAsync();
extern u8 lbl_80201F50[];
extern u8 lbl_80241958[];
extern u8 lbl_80241988[];
extern u8 lbl_802419B8[];
extern u8 lbl_802419E8[];
extern u8 lbl_80241A18[];
extern u8 lbl_80241A48[];
extern u8 lbl_80277280[4];
extern u8 lbl_80277284[4];
extern u8 lbl_80277288[4];
extern u8 lbl_8027728C[1];
extern u8 lbl_8027728D[1];
extern u8 lbl_80277290[4];
extern u8 lbl_80277294[4];
extern u8 lbl_80277298[4];
extern u8 lbl_8027729C[4];
extern u8 lbl_802772A0[4];
extern u8 lbl_802772A4[4];
extern u8 lbl_802772A8[8];
void fn_800CDB50();
void fn_800CDB98();
void fn_800CDBA0();
void fn_800CDBA8();
void fn_800CDD14();
void fn_800CDD1C();
void fn_800CDD8C();
void fn_800CDE74();
void __DTKCallbackForStop();
void fn_800CDF2C();
void fn_800CDFB0();
void fn_800CDFF8();
void fn_800CE110();
void fn_800CE148();
void fn_800CE180();
void fn_800CE1C4();
void fn_800CE208();
void fn_800CE224();
void fn_800CE268();
void fn_800CE29C();

asm void fn_800CDB50() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r4
    stb r3, lbl_8027728D(r13)
    stb r31, lbl_8027728C(r13)
    lwz r0, lbl_8027729C(r13)
    cmplwi r0, 0x1
    bne lbl_800CDB84
    bl AISetStreamVolLeft
    mr r3, r31
    bl AISetStreamVolRight
lbl_800CDB84:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800CDB98() {
    nofralloc
    lwz r3, lbl_802772A8(r13)
    blr
}

asm void fn_800CDBA0() {
    nofralloc
    lwz r3, lbl_8027729C(r13)
    blr
}

asm void fn_800CDBA8() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    lwz r0, lbl_8027729C(r13)
    cmplw r0, r3
    bne lbl_800CDBC8
    li r3, 0x1
    b lbl_800CDD04
lbl_800CDBC8:
    lwz r0, lbl_8027729C(r13)
    cmplwi r0, 0x3
    bne lbl_800CDBDC
    li r3, 0x0
    b lbl_800CDD04
lbl_800CDBDC:
    cmpwi r3, 0x2
    beq lbl_800CDCD8
    bge lbl_800CDBF8
    cmpwi r3, 0x0
    beq lbl_800CDC04
    bge lbl_800CDC48
    b lbl_800CDD00
lbl_800CDBF8:
    cmpwi r3, 0x4
    beq lbl_800CDCA8
    b lbl_800CDD00
lbl_800CDC04:
    lwz r0, lbl_802772A8(r13)
    cmplwi r0, 0x0
    beq lbl_800CDD00
    li r0, 0x3
    li r3, 0x0
    stw r0, lbl_8027729C(r13)
    bl AISetStreamVolLeft
    li r3, 0x0
    bl AISetStreamVolRight
    li r3, 0x0
    bl AISetStreamPlayState
    lis r3, lbl_80241958@ha
    lis r4, __DTKCallbackForStop@ha
    addi r3, r3, lbl_80241958@l
    addi r4, r4, __DTKCallbackForStop@l
    bl DVDCancelStreamAsync
    b lbl_800CDD00
lbl_800CDC48:
    lwz r0, lbl_8027729C(r13)
    cmplwi r0, 0x2
    bne lbl_800CDC78
    bl fn_800CE29C
    lwz r3, lbl_802772A8(r13)
    li r0, 0x1
    stw r0, lbl_8027729C(r13)
    cmplwi r3, 0x0
    beq lbl_800CDC9C
    li r4, 0x1
    bl fn_800CE224
    b lbl_800CDC9C
lbl_800CDC78:
    lwz r0, lbl_802772A8(r13)
    cmplwi r0, 0x0
    beq lbl_800CDC94
    li r0, 0x3
    stw r0, lbl_8027729C(r13)
    bl fn_800CE148
    b lbl_800CDC9C
lbl_800CDC94:
    li r0, 0x1
    stw r0, lbl_8027729C(r13)
lbl_800CDC9C:
    li r0, 0x0
    stw r0, lbl_80277284(r13)
    b lbl_800CDD00
lbl_800CDCA8:
    lwz r0, lbl_8027729C(r13)
    cmplwi r0, 0x0
    bne lbl_800CDD00
    lwz r0, lbl_802772A8(r13)
    cmplwi r0, 0x0
    beq lbl_800CDCCC
    li r0, 0x3
    stw r0, lbl_8027729C(r13)
    bl fn_800CE110
lbl_800CDCCC:
    li r0, 0x0
    stw r0, lbl_80277284(r13)
    b lbl_800CDD00
lbl_800CDCD8:
    li r3, 0x0
    bl AISetStreamPlayState
    lwz r0, lbl_8027729C(r13)
    cmplwi r0, 0x1
    bne lbl_800CDCF4
    li r0, 0x2
    stw r0, lbl_8027729C(r13)
lbl_800CDCF4:
    lwz r3, lbl_802772A8(r13)
    li r4, 0x4
    bl fn_800CE224
lbl_800CDD00:
    li r3, 0x1
lbl_800CDD04:
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800CDD14() {
    nofralloc
    stw r3, lbl_80277298(r13)
    blr
}

asm void fn_800CDD1C() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    lwz r0, lbl_8027729C(r13)
    cmplwi r0, 0x3
    bne lbl_800CDD3C
    li r3, 0x0
    b lbl_800CDD7C
lbl_800CDD3C:
    lwz r4, lbl_8027729C(r13)
    li r0, 0x3
    stw r3, lbl_80277280(r13)
    cmplwi r4, 0x1
    stw r0, lbl_8027729C(r13)
    bne lbl_800CDD6C
    lis r3, lbl_80241988@ha
    lis r4, fn_800CDF2C@ha
    addi r3, r3, lbl_80241988@l
    addi r4, r4, fn_800CDF2C@l
    bl DVDCancelStreamAsync
    b lbl_800CDD78
lbl_800CDD6C:
    li r3, 0x0
    li r4, 0x0
    bl fn_800CDF2C
lbl_800CDD78:
    li r3, 0x1
lbl_800CDD7C:
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800CDD8C() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stmw r27, 0xc(r1)
    mr r28, r4
    mr r27, r3
    mr r29, r5
    mr r30, r6
    addi r4, r28, 0x14
    li r31, 0x0
    bl DVDOpen
    cmpwi r3, 0x0
    bne lbl_800CDDC8
    li r3, 0x1
    b lbl_800CDE60
lbl_800CDDC8:
    bl OSDisableInterrupts
    stw r27, 0x8(r28)
    stw r29, 0xc(r28)
    stw r30, 0x10(r28)
    lwz r0, lbl_802772A4(r13)
    cmplwi r0, 0x0
    bne lbl_800CDE0C
    stw r28, lbl_802772A4(r13)
    li r0, 0x0
    stw r28, lbl_802772A0(r13)
    stw r0, 0x0(r28)
    stw r0, 0x4(r28)
    lwz r0, lbl_8027729C(r13)
    cmplwi r0, 0x1
    bne lbl_800CDE28
    li r31, 0x1
    b lbl_800CDE28
lbl_800CDE0C:
    lwz r4, lbl_802772A0(r13)
    li r0, 0x0
    stw r28, 0x4(r4)
    lwz r4, lbl_802772A0(r13)
    stw r4, 0x0(r28)
    stw r28, lbl_802772A0(r13)
    stw r0, 0x4(r28)
lbl_800CDE28:
    lwz r0, lbl_802772A8(r13)
    cmplwi r0, 0x0
    bne lbl_800CDE38
    stw r28, lbl_802772A8(r13)
lbl_800CDE38:
    bl OSRestoreInterrupts
    mr r3, r28
    li r4, 0x8
    bl fn_800CE224
    cmplwi r31, 0x0
    beq lbl_800CDE5C
    li r0, 0x3
    stw r0, lbl_8027729C(r13)
    bl fn_800CE148
lbl_800CDE5C:
    li r3, 0x0
lbl_800CDE60:
    lmw r27, 0xc(r1)
    lwz r0, 0x24(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_800CDE74() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r3, 0x1
    li r5, 0x0
    stw r0, 0x14(r1)
    subi r4, r3, 0x4480
    li r0, 0xff
    li r3, 0x0
    stw r5, lbl_8027729C(r13)
    stw r5, lbl_80277298(r13)
    stw r5, lbl_80277294(r13)
    stw r4, lbl_80277290(r13)
    stb r0, lbl_8027728D(r13)
    stw r5, lbl_802772A8(r13)
    stw r5, lbl_802772A4(r13)
    stw r5, lbl_802772A0(r13)
    stb r0, lbl_8027728C(r13)
    bl AISetStreamVolLeft
    li r3, 0x0
    bl AISetStreamVolRight
    lis r3, fn_800CDFB0@ha
    addi r3, r3, fn_800CDFB0@l
    bl AIRegisterStreamCallback
    bl AIResetStreamSampleCount
    li r3, 0x0
    bl AISetStreamPlayState
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void __DTKCallbackForStop() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r3, lbl_80201F50@ha
    stw r0, 0x14(r1)
    addi r3, r3, lbl_80201F50@l
    crclr 6
    bl OSReport
    lwz r3, lbl_802772A8(r13)
    li r4, 0x2
    bl fn_800CE224
    li r0, 0x0
    stw r0, lbl_8027729C(r13)
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800CDF2C() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    li r3, 0x0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    bl AISetStreamPlayState
    lwz r31, lbl_802772A4(r13)
    b lbl_800CDF58
lbl_800CDF4C:
    addi r3, r31, 0x14
    bl DVDClose
    lwz r31, 0x4(r31)
lbl_800CDF58:
    cmplwi r31, 0x0
    bne lbl_800CDF4C
    lwz r12, lbl_80277280(r13)
    li r0, 0x0
    stw r0, lbl_802772A4(r13)
    cmplwi r12, 0x0
    stw r0, lbl_802772A0(r13)
    stw r0, lbl_802772A8(r13)
    stw r0, lbl_8027729C(r13)
    beq lbl_800CDF90
    mtctr r12
    bctrl
    li r0, 0x0
    stw r0, lbl_80277280(r13)
lbl_800CDF90:
    li r0, 0x0
    stw r0, lbl_8027729C(r13)
    stw r0, lbl_80277288(r13)
    lwz r31, 0xc(r1)
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800CDFB0() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    lwz r0, lbl_80277290(r13)
    add r3, r3, r0
    bl AISetStreamTrigger
    lwz r0, lbl_802772A8(r13)
    cmplwi r0, 0x0
    beq lbl_800CDFE8
    lis r3, lbl_802419B8@ha
    lis r4, fn_800CDFF8@ha
    addi r3, r3, lbl_802419B8@l
    addi r4, r4, fn_800CDFF8@l
    bl DVDGetStreamPlayAddrAsync
lbl_800CDFE8:
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800CDFF8() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r3, lbl_80277294(r13)
    lwz r0, lbl_80277284(r13)
    cmplwi r0, 0x0
    beq lbl_800CE0EC
    li r0, 0x0
    lwz r3, lbl_802772A8(r13)
    stw r0, lbl_80277284(r13)
    li r4, 0x10
    bl fn_800CE224
    li r0, 0x3
    stw r0, lbl_8027729C(r13)
    lwz r0, lbl_80277298(r13)
    cmpwi r0, 0x1
    beq lbl_800CE098
    bge lbl_800CE04C
    cmpwi r0, 0x0
    bge lbl_800CE058
    b lbl_800CE100
lbl_800CE04C:
    cmpwi r0, 0x3
    bge lbl_800CE100
    b lbl_800CE0D4
lbl_800CE058:
    lwz r3, lbl_802772A8(r13)
    cmplwi r3, 0x0
    beq lbl_800CE100
    lwz r0, 0x4(r3)
    cmplwi r0, 0x0
    beq lbl_800CE080
    stw r0, lbl_802772A8(r13)
    bl fn_800CE268
    bl fn_800CE148
    b lbl_800CE100
lbl_800CE080:
    lwz r0, lbl_802772A4(r13)
    stw r0, lbl_802772A8(r13)
    bl fn_800CE268
    li r0, 0x0
    stw r0, lbl_8027729C(r13)
    b lbl_800CE100
lbl_800CE098:
    lwz r3, lbl_802772A8(r13)
    cmplwi r3, 0x0
    beq lbl_800CE100
    lwz r0, 0x4(r3)
    cmplwi r0, 0x0
    beq lbl_800CE0C0
    stw r0, lbl_802772A8(r13)
    bl fn_800CE268
    bl fn_800CE148
    b lbl_800CE100
lbl_800CE0C0:
    lwz r0, lbl_802772A4(r13)
    stw r0, lbl_802772A8(r13)
    bl fn_800CE268
    bl fn_800CE148
    b lbl_800CE100
lbl_800CE0D4:
    lwz r0, lbl_802772A8(r13)
    cmplwi r0, 0x0
    beq lbl_800CE100
    bl fn_800CE268
    bl fn_800CE148
    b lbl_800CE100
lbl_800CE0EC:
    lis r3, lbl_802419E8@ha
    lis r4, fn_800CE208@ha
    addi r3, r3, lbl_802419E8@l
    addi r4, r4, fn_800CE208@l
    bl DVDGetStreamErrorStatusAsync
lbl_800CE100:
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800CE110() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r3, fn_800CE180@ha
    li r4, 0x0
    stw r0, 0x14(r1)
    addi r6, r3, fn_800CE180@l
    lwz r5, lbl_802772A8(r13)
    addi r3, r5, 0x14
    li r5, 0x0
    bl DVDPrepareStreamAsync
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800CE148() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r3, fn_800CE1C4@ha
    li r4, 0x0
    stw r0, 0x14(r1)
    addi r6, r3, fn_800CE1C4@l
    lwz r5, lbl_802772A8(r13)
    addi r3, r5, 0x14
    li r5, 0x0
    bl DVDPrepareStreamAsync
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800CE180() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    bl fn_800CE268
    lis r3, lbl_80241A18@ha
    li r4, 0x0
    addi r3, r3, lbl_80241A18@l
    bl DVDStopStreamAtEndAsync
    li r0, 0x2
    lwz r3, lbl_802772A8(r13)
    stw r0, lbl_8027729C(r13)
    li r4, 0x20
    bl fn_800CE224
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800CE1C4() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    bl fn_800CE29C
    lis r3, lbl_80241A48@ha
    li r4, 0x0
    addi r3, r3, lbl_80241A48@l
    bl DVDStopStreamAtEndAsync
    li r0, 0x1
    lwz r3, lbl_802772A8(r13)
    stw r0, lbl_8027729C(r13)
    li r4, 0x1
    bl fn_800CE224
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800CE208() {
    nofralloc
    clrlwi. r0, r3, 24
    bnelr
    li r3, 0x1
    li r0, 0x0
    stw r3, lbl_80277284(r13)
    stw r0, lbl_80277294(r13)
    blr
}

asm void fn_800CE224() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    cmplwi r3, 0x0
    stw r0, 0x14(r1)
    beq lbl_800CE258
    lwz r12, 0x10(r3)
    cmplwi r12, 0x0
    beq lbl_800CE258
    lwz r0, 0xc(r3)
    and. r3, r0, r4
    beq lbl_800CE258
    mtctr r12
    bctrl
lbl_800CE258:
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800CE268() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    li r3, 0x0
    stw r0, 0x14(r1)
    bl AISetStreamVolLeft
    li r3, 0x0
    bl AISetStreamVolRight
    li r3, 0x0
    bl AISetStreamPlayState
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800CE29C() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    lbz r3, lbl_8027728D(r13)
    bl AISetStreamVolLeft
    lbz r3, lbl_8027728C(r13)
    bl AISetStreamVolRight
    bl AIResetStreamSampleCount
    lwz r3, lbl_80277290(r13)
    bl AISetStreamTrigger
    li r3, 0x1
    bl AISetStreamPlayState
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

#else
/* RKO (29/09/26 21:05) — T5.40: C del port del DTK entero (streaming de música del disco del SDK; los accesores son de
 * T5.39): cola de pistas, estados, volumen y los callbacks de DVD y de AI. Nombre del SDK en el comentario de cada
 * función. AI y DVD-stream son el backend mudo de port/src/os/ai.c: las órdenes de DVD acaban tras un campo de VI y el
 * callback de AI no llega nunca (sin audio hasta F8), así que una pista «suena» para siempre y la cola solo avanza con
 * DTKSetState/DTKFlushTracks. */
#include "game/sdk.h"

/* DTKTrack (RAM de consola) */
typedef struct DISC_STRUCT DTKTrack {
    DISC_PTR(struct DTKTrack) prev;   /* 0x00 */
    DISC_PTR(struct DTKTrack) next;   /* 0x04 */
    gmem_u32 fileName;                /* 0x08 */
    u32 eventMask;                    /* 0x0C eventos que avisan al callback */
    gmem_u32 callback;                /* 0x10 void (*)(u32 evento), dirección de consola */
    u8 fileInfo[0x3C];                /* 0x14 DVDFileInfo (struct del port, game/sdk.h) */
} DTKTrack;
GMEM_ASSERT_SIZE(DTKTrack, 0x50);

typedef void (*DTKCallback)(u32 event);
typedef void (*DTKFlushCallback)(void);
/* backend de port/src/os/ai.c: mismas firmas y nombres del SDK que allí (punteros a función del host) */
typedef void (*DVDCBCallback)(s32 result, void* block);
typedef void (*DVDCallback)(s32 result, DVDFileInfo* fi);
typedef void (*AISCallback)(u32 count);

extern gu32 lbl_80277280;           /* callback de DTKFlushTracks (dirección de consola) */
extern gu32 lbl_80277284;           /* 1 = la unidad dice que la pista acabó */
extern gu32 lbl_80277288;
extern gu8 lbl_8027728C, lbl_8027728D;   /* volumen derecho / izquierdo */
extern gu32 lbl_80277290;           /* muestras entre interrupciones de AI (48000) */
extern gu32 lbl_80277294;           /* posición de reproducción */
extern gs32 lbl_80277298;           /* repetición: 0 no, 1 toda la cola, 2 la pista */
extern gu32 lbl_8027729C;           /* estado: 0 parado, 1 sonando, 2 en pausa, 3 cambiando */
extern gu32 lbl_802772A0;           /* última pista de la cola */
extern gu32 lbl_802772A4;           /* primera pista de la cola */
extern gu32 lbl_802772A8;           /* pista en curso */
extern char lbl_80201F50[];         /* "__DTKCallbackForStop()\n" */
/* bloques de orden de DVD (0x30 B) */
extern u8 lbl_80241958[0x30], lbl_80241988[0x30], lbl_802419B8[0x30], lbl_802419E8[0x30], lbl_80241A18[0x30],
    lbl_80241A48[0x30];

void AISetStreamVolLeft(u8 v);
void AISetStreamVolRight(u8 v);
void AISetStreamPlayState(u32 state);
AISCallback AIRegisterStreamCallback(AISCallback cb);
void AIResetStreamSampleCount(void);
void AISetStreamTrigger(u32 trigger);
/* 0x80171C78.. (symbols.txt las llamaba cbForGetStream*Sync hasta T5.40; por block->command 7-10 son estas) */
BOOL DVDCancelStreamAsync(void* block, DVDCBCallback cb);
BOOL DVDStopStreamAtEndAsync(void* block, DVDCBCallback cb);
BOOL DVDGetStreamErrorStatusAsync(void* block, DVDCBCallback cb);
BOOL DVDGetStreamPlayAddrAsync(void* block, DVDCBCallback cb);
BOOL DVDPrepareStreamAsync(DVDFileInfo* fi, u32 length, u32 offset, DVDCallback cb);
int OSDisableInterrupts(void);
int OSRestoreInterrupts(int level);

void fn_800CDB50(u8 left, u8 right);
void* fn_800CDB98(void);
u32 fn_800CDBA0(void);
s32 fn_800CDBA8(u32 st);
void fn_800CDD14(s32 x);
s32 fn_800CDD1C(void* cb);
s32 fn_800CDD8C(char* fileName, void* track, u32 eventMask, void* cb);
void fn_800CDE74(void);
void __DTKCallbackForStop(s32 result, void* block);
void fn_800CDF2C(s32 result, void* block);
void fn_800CDFB0(u32 count);
void fn_800CDFF8(s32 result, void* block);
void fn_800CE110(void);
void fn_800CE148(void);
void fn_800CE180(s32 result, DVDFileInfo* fi);
void fn_800CE1C4(s32 result, DVDFileInfo* fi);
void fn_800CE208(s32 result, void* block);
void fn_800CE224(void* track, u32 event);
void fn_800CE268(void);
void fn_800CE29C(void);

#define CUR()   DP(DTKTrack, lbl_802772A8.v)
#define CURV()  DP(void, lbl_802772A8.v)
#define FI(t)   ((DVDFileInfo*)(void*)(t)->fileInfo)

/* DTKSetVolume */
void fn_800CDB50(u8 left, u8 right) {
    lbl_8027728D.v = left;
    lbl_8027728C.v = right;
    if (lbl_8027729C.v == 1) {
        AISetStreamVolLeft(left);
        AISetStreamVolRight(right);
    }
}

void* fn_800CDB98(void) { return DP(void, lbl_802772A8.v); }   /* DTKGetCurrentTrack */
u32 fn_800CDBA0(void) { return lbl_8027729C.v; }                /* DTKGetState */

/* DTKSetState: 0 parar, 1 sonar, 2 pausa, 4 preparar en pausa. 0 si está cambiando; 1 en otro caso */
s32 fn_800CDBA8(u32 st) {
    if (lbl_8027729C.v == st) return 1;
    if (lbl_8027729C.v == 3) return 0;
    switch (st) {
    case 0:
        if (lbl_802772A8.v != 0) {
            lbl_8027729C.v = 3;
            AISetStreamVolLeft(0);
            AISetStreamVolRight(0);
            AISetStreamPlayState(0);
            DVDCancelStreamAsync(lbl_80241958, __DTKCallbackForStop);
        }
        break;
    case 1:
        if (lbl_8027729C.v == 2) {   /* reanudar */
            fn_800CE29C();
            lbl_8027729C.v = 1;
            if (lbl_802772A8.v != 0) fn_800CE224(CURV(), 1);
        } else if (lbl_802772A8.v != 0) {
            lbl_8027729C.v = 3;
            fn_800CE148();
        } else {
            lbl_8027729C.v = 1;
        }
        lbl_80277284.v = 0;
        break;
    case 4:
        if (lbl_8027729C.v == 0) {
            if (lbl_802772A8.v != 0) {
                lbl_8027729C.v = 3;
                fn_800CE110();
            }
            lbl_80277284.v = 0;
        }
        break;
    case 2:
        AISetStreamPlayState(0);
        if (lbl_8027729C.v == 1) lbl_8027729C.v = 2;
        fn_800CE224(CURV(), 4);
        break;
    }
    return 1;
}

void fn_800CDD14(s32 x) { lbl_80277298.v = x; }   /* DTKSetRepeatMode */

/* DTKFlushTracks: si suena, cancela el stream y vacía la cola al acabar; si no, en el acto. cb = dirección de consola
 * (el llamador del port pasa GFNP(fn)); se guarda tal cual */
s32 fn_800CDD1C(void* cb) {
    u32 old;

    if (lbl_8027729C.v == 3) return 0;
    old = lbl_8027729C.v;
    lbl_80277280.v = GA_RAW(cb);
    lbl_8027729C.v = 3;
    if (old == 1) {
        DVDCancelStreamAsync(lbl_80241988, fn_800CDF2C);
    } else {
        fn_800CDF2C(0, NULL);
    }
    return 1;
}

/* DTKQueueTrack: abre la pista y la añade al final de la cola (0 = OK, 1 = no existe). En el port el nombre puede
 * estar en la pila del host: se guarda sin aserto de ventana (nadie lo vuelve a leer). cb, como en DTKFlushTracks:
 * dirección de consola (GFNP(fn)). */
s32 fn_800CDD8C(char* fileName, void* track, u32 eventMask, void* cb) {
    DTKTrack* t = (DTKTrack*)track;
    s32 start = 0;
    int e;

    if (DVDOpen(fileName, FI(t)) == 0) return 1;
    e = OSDisableInterrupts();
    t->fileName = GA_RAW(fileName);
    t->eventMask = eventMask;
    t->callback = GA_RAW(cb);
    if (lbl_802772A4.v == 0) {
        DP_SET(lbl_802772A4.v, t);
        DP_SET(lbl_802772A0.v, t);
        t->prev = 0;
        t->next = 0;
        if (lbl_8027729C.v == 1) start = 1;
    } else {
        DP_SET(DP(DTKTrack, lbl_802772A0.v)->next, t);
        t->prev = lbl_802772A0.v;
        DP_SET(lbl_802772A0.v, t);
        t->next = 0;
    }
    if (lbl_802772A8.v == 0) DP_SET(lbl_802772A8.v, t);
    OSRestoreInterrupts(e);
    fn_800CE224((void*)t, 8);
    if (start != 0) {
        lbl_8027729C.v = 3;
        fn_800CE148();
    }
    return 0;
}

/* DTKInit */
void fn_800CDE74(void) {
    lbl_8027729C.v = 0;
    lbl_80277298.v = 0;
    lbl_80277294.v = 0;
    lbl_80277290.v = 0xBB80;
    lbl_8027728D.v = 0xFF;
    lbl_802772A8.v = 0;
    lbl_802772A4.v = 0;
    lbl_802772A0.v = 0;
    lbl_8027728C.v = 0xFF;
    AISetStreamVolLeft(0);
    AISetStreamVolRight(0);
    AIRegisterStreamCallback(fn_800CDFB0);
    AIResetStreamSampleCount();
    AISetStreamPlayState(0);
}

/* fin de DVDCancelStreamAsync de DTKSetState(0) */
void __DTKCallbackForStop(s32 result, void* block) {
    (void)result, (void)block;
    OSReport(lbl_80201F50);
    fn_800CE224(CURV(), 2);
    lbl_8027729C.v = 0;
}

/* __DTKCallbackForFlush: cierra todas las pistas, vacía la cola y avisa */
void fn_800CDF2C(s32 result, void* block) {
    DTKTrack* t;

    (void)result, (void)block;
    AISetStreamPlayState(0);
    for (t = DP(DTKTrack, lbl_802772A4.v); t != NULL; t = DP(DTKTrack, t->next)) DVDClose(FI(t));
    lbl_802772A4.v = 0;
    lbl_802772A0.v = 0;
    lbl_802772A8.v = 0;
    lbl_8027729C.v = 0;
    if (lbl_80277280.v != 0) {
        GFNCALL(DTKFlushCallback, lbl_80277280.v)();
        lbl_80277280.v = 0;
    }
    lbl_8027729C.v = 0;
    lbl_80277288.v = 0;
}

/* __DTKCallbackForAIInterrupt: rearma el disparo y pregunta la posición (en el port no llega nunca) */
void fn_800CDFB0(u32 count) {
    AISetStreamTrigger(count + lbl_80277290.v);
    if (lbl_802772A8.v != 0) DVDGetStreamPlayAddrAsync(lbl_802419B8, fn_800CDFF8);
}

/* __DTKCallbackForPlaylist: si la pista acabó, siguiente según la repetición; si no, pregunta el estado */
void fn_800CDFF8(s32 result, void* block) {
    DTKTrack* t;

    (void)block;
    lbl_80277294.v = result;
    if (lbl_80277284.v == 0) {
        DVDGetStreamErrorStatusAsync(lbl_802419E8, fn_800CE208);
        return;
    }
    lbl_80277284.v = 0;
    fn_800CE224(CURV(), 0x10);
    lbl_8027729C.v = 3;
    switch (lbl_80277298.v) {
    case 0:   /* sin repetición: al acabar la cola vuelve a la primera y se para */
        t = CUR();
        if (t == NULL) break;
        if (t->next != 0) {
            lbl_802772A8.v = t->next;
            fn_800CE268();
            fn_800CE148();
        } else {
            lbl_802772A8.v = lbl_802772A4.v;
            fn_800CE268();
            lbl_8027729C.v = 0;
        }
        break;
    case 1:   /* toda la cola */
        t = CUR();
        if (t == NULL) break;
        if (t->next != 0) {
            lbl_802772A8.v = t->next;
            fn_800CE268();
            fn_800CE148();
        } else {
            lbl_802772A8.v = lbl_802772A4.v;
            fn_800CE268();
            fn_800CE148();
        }
        break;
    case 2:   /* la misma pista */
        if (lbl_802772A8.v == 0) break;
        fn_800CE268();
        fn_800CE148();
        break;
    }
}

/* prepara la pista en curso en pausa / para sonar */
void fn_800CE110(void) { DVDPrepareStreamAsync(FI(CUR()), 0, 0, fn_800CE180); }
void fn_800CE148(void) { DVDPrepareStreamAsync(FI(CUR()), 0, 0, fn_800CE1C4); }

/* __DTKCallbackForPreparePaused */
void fn_800CE180(s32 result, DVDFileInfo* fi) {
    (void)result, (void)fi;
    fn_800CE268();
    DVDStopStreamAtEndAsync(lbl_80241A18, NULL);
    lbl_8027729C.v = 2;
    fn_800CE224(CURV(), 0x20);
}

/* __DTKCallbackForRun */
void fn_800CE1C4(s32 result, DVDFileInfo* fi) {
    (void)result, (void)fi;
    fn_800CE29C();
    DVDStopStreamAtEndAsync(lbl_80241A48, NULL);
    lbl_8027729C.v = 1;
    fn_800CE224(CURV(), 1);
}

/* __DTKCallbackForStreamStatus: 0 en el byte bajo = el stream ya no suena */
void fn_800CE208(s32 result, void* block) {
    (void)block;
    if ((u8)result != 0) return;
    lbl_80277284.v = 1;
    lbl_80277294.v = 0;
}

/* __DTKCallbackCall: avisa al callback de la pista con los eventos que pidió */
void fn_800CE224(void* track, u32 event) {
    DTKTrack* t = (DTKTrack*)track;
    u32 m;

    if (t == NULL || t->callback == 0) return;
    m = t->eventMask & event;
    if (m != 0) GFNCALL(DTKCallback, t->callback)(m);
}

/* __DTKStopAi */
void fn_800CE268(void) {
    AISetStreamVolLeft(0);
    AISetStreamVolRight(0);
    AISetStreamPlayState(0);
}

/* __DTKStartAi */
void fn_800CE29C(void) {
    AISetStreamVolLeft(lbl_8027728D.v);
    AISetStreamVolRight(lbl_8027728C.v);
    AIResetStreamSampleCount();
    AISetStreamTrigger(lbl_80277290.v);
    AISetStreamPlayState(1);
}
#endif
