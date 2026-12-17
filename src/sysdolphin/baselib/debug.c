/* RKO (04/11/26 18:27) — T5.80 (P3): sysdolphin/baselib/debug.c (0x801D5D4C-0x801D5ED8, G4NJDA; TU del mapa, igual en SG4JDA): HSD_SaveContext, __assert y HSD_Panic. En el DOL, su asm original; en el port, C desde el asm. */
#include "guest/gmem.h"
#include "game/cxx.h"

EXTERN_C_BEGIN
EXTERN_C_END

#if defined(__MWERKS__)
void OSFillFPUContext();
void OSPanic();
void OSReport();
extern u8 lbl_8021B6F0[];
extern u8 lbl_8021B708[];
extern u8 lbl_8024D558[];
extern u8 lbl_80276F68[8];
extern u8 lbl_80277A38[8];
void HSD_SaveContext();
void __assert();
void HSD_Panic();

asm void HSD_SaveContext() {
    nofralloc
    mtsprg 0, r3
    lis r3, lbl_8024D558@ha
    addi r3, r3, lbl_8024D558@l
    stmw r0, 0x0(r3)
    mfsprg r4, 0
    stw r4, 0xc(r3)
    mfspr r4, GQR0
    stw r4, 0x1a4(r3)
    mfspr r4, GQR1
    stw r4, 0x1a8(r3)
    mfspr r4, GQR2
    stw r4, 0x1ac(r3)
    mfspr r4, GQR3
    stw r4, 0x1b0(r3)
    mfspr r4, GQR4
    stw r4, 0x1b4(r3)
    mfspr r4, GQR5
    stw r4, 0x1b8(r3)
    mfspr r4, GQR6
    stw r4, 0x1bc(r3)
    mfspr r4, GQR7
    stw r4, 0x1c0(r3)
    mfcr r4
    stw r4, 0x80(r3)
    mflr r4
    stw r4, 0x84(r3)
    mfctr r4
    stw r4, 0x88(r3)
    mfxer r4
    stw r4, 0x8c(r3)
    mfsrr0 r4
    stw r4, 0x198(r3)
    mfsrr1 r4
    stw r4, 0x19c(r3)
    lhz r4, 0x1a2(r3)
    ori r4, r4, 0x1
    sth r4, 0x1a2(r3)
    b OSFillFPUContext
}

asm void __assert() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r6, lbl_8021B6F0@ha
    stw r0, 0x14(r1)
    addi r0, r6, lbl_8021B6F0@l
    stw r31, 0xc(r1)
    mr r31, r4
    mr r4, r5
    stw r30, 0x8(r1)
    mr r30, r3
    mr r3, r0
    crclr 6
    bl OSReport
    mr r3, r30
    mr r4, r31
    la r5, lbl_80276F68(r13)
    bl HSD_Panic
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void HSD_Panic() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    mr r31, r5
    stw r30, 0x18(r1)
    mr r30, r4
    stw r29, 0x14(r1)
    mr r29, r3
    lwz r0, lbl_80277A38(r13)
    cmplwi r0, 0x0
    beq lbl_801D5EA8
    bl HSD_SaveContext
    lis r3, lbl_8021B708@ha
    mr r4, r31
    addi r3, r3, lbl_8021B708@l
    mr r5, r29
    mr r6, r30
    crclr 6
    bl OSReport
    lis r3, lbl_8024D558@ha
    addi r3, r3, lbl_8024D558@l
    crclr 6
    lwz r12, lbl_80277A38(r13)
    mtctr r12
    bctrl
lbl_801D5EA8:
    mr r3, r29
    mr r4, r30
    mr r5, r31
    crclr 6
    bl OSPanic
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

#else
/* RKO (04/11/26 18:29) — T5.80 (P3): C del port de debug.c, desde el asm (el mismo en G4NJDA y SG4JDA). Hasta T5.80 las tres eran
 * stubs UNIMPL: un aserto del juego abortaba con «UNIMPL (estricto): __assert» solo en el modo estricto y en el tolerante
 * seguía. Ahora __assert → HSD_Panic → OSPanic del port (port/src/os/osreport.c), que escribe el fichero y la línea con la pila
 * del host y aborta (SIGABRT) en los dos modos, como la consola, que se para en PPCHalt. */
#include "game/sdk.h"

void OSPanic(const char* file, int line, const char* msg, ...); /* port/src/os/osreport.c */
void HSD_SaveContext(void);
void __assert(char* file, int line, char* cond);
void HSD_Panic(char* file, int line, char* msg);
extern u8 lbl_8021B6F0[];  /* .data: "assertion \"%s\" failed" */
extern u8 lbl_8021B708[];  /* .data: "%s in %s on line %d.\n" */
extern u8 lbl_8024D558[];  /* .bss: el OSContext de HSD_SaveContext (0x2C8 B) */
extern u8 lbl_80276F68[];  /* .sdata: "" */
extern gu32 lbl_80277A38;  /* .sbss: callback de pánico, void (*)(OSContext*); en el DOL nadie lo escribe (siempre 0) */

/* Guarda el contexto de la CPU en lbl_8024D558 (OSContext): r0-r31 con stmw (r3 pasa por SPRG0), los GQR, CR, LR, CTR, XER,
 * SRR0/SRR1, el bit 1 del estado (+0x1A2, OS_CONTEXT_STATE_FPSAVED) y salta a OSFillFPUContext (FPR y FPSCR). En el port no
 * hay registros de Gekko que guardar: solo se marca el estado, como el asm (lhz/ori/sth), y no se llama a OSFillFPUContext
 * (stub UNIMPL: en el modo estricto abortaría antes del mensaje de pánico). Solo la llama HSD_Panic con callback. */
void HSD_SaveContext(void) {
    ((gu16*)(lbl_8024D558 + 0x1A2))->v |= 1;
}

/* assert() de HSD: OSReport("assertion \"cond\" failed") y HSD_Panic(fichero, línea, ""). El asm deja también cond en r5
 * al llamar a OSReport (argumento de más que el formato no lee). */
void __assert(char* file, int line, char* cond) {
    OSReport((const char*)lbl_8021B6F0, cond);
    HSD_Panic(file, line, (char*)lbl_80276F68);
}

/* Pánico de HSD: con callback (lbl_80277A38), guarda el contexto, escribe «msg in fichero on line N.» y llama al callback con
 * el OSContext (relee el puntero, como el asm); después, OSPanic(fichero, línea, msg), que no vuelve. */
void HSD_Panic(char* file, int line, char* msg) {
    if (lbl_80277A38.v != 0) {
        HSD_SaveContext();
        OSReport((const char*)lbl_8021B708, msg, file, line);
        GFNCALL(void (*)(void*), lbl_80277A38.v)((void*)lbl_8024D558);
    }
    OSPanic(file, line, msg);
}
#endif
