/* RKO (27/09/26 12:05) — T5.23: sysdolphin/baselib/class.c (0x801CE454-0x801CF07C, G4NJDA; decomp propio, KAR solo de
 * referencia): sistema de clases de HSD (include/sysdolphin/class.h). hsdNew crea un objeto de una clase: la inicializa
 * si hace falta, lo reserva con su método alloc (por defecto, la reserva de piezas de múltiplos de 32 B de
 * hsdAllocMemPiece, con una entrada por tamaño y listas de libres), lo pone a cero, le escribe su clase y llama a su
 * init. En el DOL, la TU entera en su asm original; en el port, C (sin los volcados de estadísticas). C en el DOL. */
#include "sysdolphin/class.h"
#include "sysdolphin/memory.h"

extern HSD_ClassInfo lbl_8021B128;   /* hsdClass (raíz) */
extern char lbl_8021B164[];
extern char lbl_8021B19C[];
extern char lbl_8021B230[];
extern char lbl_8021B278[];
extern char lbl_8021B284[];
extern char lbl_80276F18[8];         /* "class.c" */
extern char lbl_80276F20[2];         /* " " */
extern GPTR(HSD_MemoryEntry) lbl_80277A28;   /* tabla de entradas por tamaño */
extern s32 lbl_80277A2C;             /* entradas */
extern u32 lbl_80277A30;             /* tabla hash de clases (el juego no la crea) */
void __assert(char* file, int line, char* cond);
void* HSD_HashSearch(void* table, void* key, int* found);

#if defined(__MWERKS__)
/* destinos de los `bl` del asm (declarados solo para MWCC) */
asm void hsdInitClassInfo(HSD_ClassInfo* info, HSD_ClassInfo* parent, char* library, char* name, s32 info_size,
                      s32 obj_size) {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    li r0, 0x1
    stw r31, 0xc(r1)
    mr. r31, r4
    stw r30, 0x8(r1)
    mr r30, r3
    stw r0, 0x4(r3)
    li r0, 0x0
    stw r5, 0x8(r3)
    stw r6, 0xc(r3)
    sth r8, 0x10(r3)
    sth r7, 0x12(r3)
    stw r31, 0x14(r3)
    stw r0, 0x1c(r3)
    stw r0, 0x18(r3)
    stw r0, 0x20(r3)
    stw r0, 0x24(r3)
    beq lbl_801CE524
    lwz r0, 0x4(r31)
    clrlwi. r0, r0, 31
    bne lbl_801CE4BC
    lwz r12, 0x0(r31)
    mtctr r12
    bctrl
lbl_801CE4BC:
    lha r3, 0x10(r30)
    lha r0, 0x10(r31)
    cmpw r3, r0
    bge lbl_801CE4E0
    lis r4, lbl_8021B164@ha
    la r3, lbl_80276F18(r13)
    addi r5, r4, lbl_8021B164@l
    li r4, 0x5f
    bl __assert
lbl_801CE4E0:
    lha r3, 0x12(r30)
    lha r0, 0x12(r31)
    cmpw r3, r0
    bge lbl_801CE504
    lis r4, lbl_8021B19C@ha
    la r3, lbl_80276F18(r13)
    addi r5, r4, lbl_8021B19C@l
    li r4, 0x60
    bl __assert
lbl_801CE504:
    lha r5, 0x12(r31)
    addi r3, r30, 0x28
    addi r4, r31, 0x28
    subi r5, r5, 0x28
    bl memcpy
    lwz r0, 0x1c(r31)
    stw r0, 0x18(r30)
    stw r30, 0x1c(r31)
lbl_801CE524:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void TAB(int n) {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    li r31, 0x0
    stw r30, 0x8(r1)
    mr r30, r3
    b lbl_801CE56C
lbl_801CE55C:
    la r3, lbl_80276F20(r13)
    crclr 6
    bl OSReport
    addi r31, r31, 0x1
lbl_801CE56C:
    cmpw r31, r30
    blt lbl_801CE55C
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm HSD_MemoryEntry* GetMemoryEntry(int i) {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    stw r30, 0x18(r1)
    mr. r30, r3
    stw r29, 0x14(r1)
    stw r28, 0x10(r1)
    bge lbl_801CE5C4
    lis r4, lbl_8021B230@ha
    la r3, lbl_80276F18(r13)
    addi r5, r4, lbl_8021B230@l
    li r4, 0xae
    bl __assert
lbl_801CE5C4:
    lwz r0, lbl_80277A2C(r13)
    cmpw r30, r0
    blt lbl_801CE6C4
    cmpwi r0, 0x0
    bne lbl_801CE628
    li r31, 0x20
    b lbl_801CE5E4
lbl_801CE5E0:
    slwi r31, r31, 1
lbl_801CE5E4:
    cmpw r30, r31
    bge lbl_801CE5E0
    slwi r29, r31, 2
    li r4, 0x4
    mr r3, r29
    li r5, 0x1
    bl _HSD_MemAlloc
    cmplwi r3, 0x0
    stw r3, lbl_80277A28(r13)
    bne lbl_801CE614
    li r3, 0x0
    b lbl_801CE7D0
lbl_801CE614:
    mr r5, r29
    li r4, 0x0
    bl memset
    stw r31, lbl_80277A2C(r13)
    b lbl_801CE6C4
lbl_801CE628:
    slwi r31, r0, 1
    b lbl_801CE634
lbl_801CE630:
    slwi r31, r31, 1
lbl_801CE634:
    cmpw r30, r31
    bge lbl_801CE630
    slwi r3, r31, 2
    li r4, 0x4
    li r5, 0x1
    bl _HSD_MemAlloc
    mr. r29, r3
    bne lbl_801CE65C
    li r3, 0x0
    b lbl_801CE7D0
lbl_801CE65C:
    lwz r0, lbl_80277A2C(r13)
    lwz r4, lbl_80277A28(r13)
    slwi r5, r0, 2
    bl memcpy
    lwz r0, lbl_80277A2C(r13)
    li r4, 0x0
    slwi r3, r0, 2
    subf r0, r0, r31
    add r3, r29, r3
    slwi r5, r0, 2
    bl memset
    lwz r0, lbl_80277A2C(r13)
    lwz r3, lbl_80277A28(r13)
    extlwi r28, r0, 27, 2
    stw r31, lbl_80277A2C(r13)
    mr r4, r28
    stw r29, lbl_80277A28(r13)
    bl hsdFreeMemPiece
    addi r0, r28, 0x1f
    lwz r3, lbl_80277A28(r13)
    rlwinm r0, r0, 29, 3, 29
    add r3, r3, r0
    lwz r4, -0x4(r3)
    lwz r3, 0x4(r4)
    addi r0, r3, 0x1
    stw r0, 0x4(r4)
lbl_801CE6C4:
    lwz r3, lbl_80277A28(r13)
    slwi r31, r30, 2
    lwzx r0, r3, r31
    cmplwi r0, 0x0
    bne lbl_801CE7C8
    li r3, 0x14
    li r4, 0x4
    li r5, 0x1
    bl _HSD_MemAlloc
    mr. r29, r3
    bne lbl_801CE6F8
    li r3, 0x0
    b lbl_801CE7D0
lbl_801CE6F8:
    li r4, 0x0
    li r5, 0x14
    bl memset
    addi r0, r30, 0x1
    subic. r5, r30, 0x1
    slwi r0, r0, 5
    li r6, 0x0
    stw r0, 0x0(r29)
    slwi r3, r5, 2
    addi r0, r5, 0x1
    lwz r4, lbl_80277A28(r13)
    stwx r29, r4, r31
    lwz r4, lbl_80277A28(r13)
    add r3, r4, r3
    mtctr r0
    blt lbl_801CE774
lbl_801CE738:
    lwz r0, 0x0(r3)
    cmplwi r0, 0x0
    beq lbl_801CE768
    slwi r5, r5, 2
    li r6, 0x1
    lwzx r3, r4, r5
    lwz r0, 0x10(r3)
    stw r0, 0x10(r29)
    lwz r3, lbl_80277A28(r13)
    lwzx r3, r3, r5
    stw r29, 0x10(r3)
    b lbl_801CE774
lbl_801CE768:
    subi r3, r3, 0x4
    subi r5, r5, 0x1
    bdnz lbl_801CE738
lbl_801CE774:
    cmpwi r6, 0x0
    bne lbl_801CE7C8
    lwz r4, lbl_80277A2C(r13)
    addi r6, r30, 0x1
    lwz r5, lbl_80277A28(r13)
    slwi r3, r6, 2
    subf r0, r6, r4
    add r3, r5, r3
    mtctr r0
    cmpw r6, r4
    bge lbl_801CE7C8
lbl_801CE7A0:
    lwz r0, 0x0(r3)
    cmplwi r0, 0x0
    beq lbl_801CE7BC
    slwi r0, r6, 2
    lwzx r0, r5, r0
    stw r0, 0x10(r29)
    b lbl_801CE7C8
lbl_801CE7BC:
    addi r3, r3, 0x4
    addi r6, r6, 0x1
    bdnz lbl_801CE7A0
lbl_801CE7C8:
    lwz r3, lbl_80277A28(r13)
    lwzx r3, r3, r31
lbl_801CE7D0:
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    lwz r28, 0x10(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void* hsdAllocMemPiece(s32 size) {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    addi r0, r3, 0x1f
    srawi r0, r0, 5
    stw r31, 0x1c(r1)
    addze r3, r0
    stw r30, 0x18(r1)
    stw r29, 0x14(r1)
    subi r29, r3, 0x1
    mr r3, r29
    stw r28, 0x10(r1)
    bl GetMemoryEntry
    mr. r31, r3
    bne lbl_801CE834
    li r3, 0x0
    b lbl_801CE998
lbl_801CE834:
    lwz r3, 0xc(r31)
    cmplwi r3, 0x0
    beq lbl_801CE858
    lwz r0, 0x0(r3)
    stw r0, 0xc(r31)
    lwz r4, 0x8(r31)
    subi r0, r4, 0x1
    stw r0, 0x8(r31)
    b lbl_801CE998
lbl_801CE858:
    lwz r28, 0x10(r31)
    b lbl_801CE904
lbl_801CE860:
    lwz r0, 0xc(r28)
    cmplwi r0, 0x0
    beq lbl_801CE900
    lwz r3, 0x0(r31)
    lwz r0, 0x0(r28)
    subf r3, r3, r0
    addi r0, r3, 0x1f
    srawi r0, r0, 5
    addze r3, r0
    subi r3, r3, 0x1
    bl GetMemoryEntry
    cmplwi r3, 0x0
    bne lbl_801CE89C
    li r3, 0x0
    b lbl_801CE998
lbl_801CE89C:
    lwz r5, 0xc(r28)
    lwz r0, 0x0(r5)
    stw r0, 0xc(r28)
    lwz r4, 0x8(r28)
    subi r0, r4, 0x1
    stw r0, 0x8(r28)
    lwz r4, 0x4(r28)
    subi r0, r4, 0x1
    stw r0, 0x4(r28)
    lwz r4, 0x0(r31)
    lwz r0, 0xc(r3)
    add r4, r5, r4
    stw r0, 0x0(r4)
    stw r4, 0xc(r3)
    lwz r4, 0x4(r3)
    addi r0, r4, 0x1
    stw r0, 0x4(r3)
    lwz r4, 0x8(r3)
    addi r0, r4, 0x1
    stw r0, 0x8(r3)
    mr r3, r5
    lwz r4, 0x4(r31)
    addi r0, r4, 0x1
    stw r0, 0x4(r31)
    b lbl_801CE998
lbl_801CE900:
    lwz r28, 0x10(r28)
lbl_801CE904:
    cmplwi r28, 0x0
    bne lbl_801CE860
    lwz r0, lbl_80277A2C(r13)
    subf r3, r29, r0
    subic. r28, r3, 0x2
    blt lbl_801CE934
    mr r3, r28
    bl GetMemoryEntry
    mr. r30, r3
    bne lbl_801CE934
    li r3, 0x0
    b lbl_801CE998
lbl_801CE934:
    lwz r0, lbl_80277A2C(r13)
    li r4, 0x4
    li r5, 0x1
    slwi r3, r0, 5
    bl _HSD_MemAlloc
    cmplwi r3, 0x0
    bne lbl_801CE958
    li r3, 0x0
    b lbl_801CE998
lbl_801CE958:
    cmpwi r28, 0x0
    blt lbl_801CE98C
    lwz r4, 0x0(r31)
    lwz r0, 0xc(r30)
    add r4, r3, r4
    stw r0, 0x0(r4)
    stw r4, 0xc(r30)
    lwz r4, 0x4(r30)
    addi r0, r4, 0x1
    stw r0, 0x4(r30)
    lwz r4, 0x8(r30)
    addi r0, r4, 0x1
    stw r0, 0x8(r30)
lbl_801CE98C:
    lwz r4, 0x4(r31)
    addi r0, r4, 0x1
    stw r0, 0x4(r31)
lbl_801CE998:
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    lwz r28, 0x10(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void hsdFreeMemPiece(void* p, s32 size) {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr. r31, r3
    beq lbl_801CE9FC
    addi r0, r4, 0x1f
    srawi r0, r0, 5
    addze r3, r0
    subi r3, r3, 0x1
    bl GetMemoryEntry
    lwz r0, 0xc(r3)
    stw r0, 0x0(r31)
    stw r31, 0xc(r3)
    lwz r4, 0x8(r3)
    addi r0, r4, 0x1
    stw r0, 0x8(r3)
lbl_801CE9FC:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void* _hsdClassAlloc(HSD_ClassInfo* info) {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r3
    lha r3, 0x10(r3)
    bl hsdAllocMemPiece
    cmplwi r3, 0x0
    beq lbl_801CEA54
    lwz r4, 0x20(r31)
    addi r0, r4, 0x1
    stw r0, 0x20(r31)
    lwz r4, 0x20(r31)
    lwz r0, 0x24(r31)
    cmplw r4, r0
    ble lbl_801CEA54
    stw r4, 0x24(r31)
lbl_801CEA54:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm int _hsdClassInit(void* obj) {
    nofralloc
    li r3, 0x0
    blr
}

asm void _hsdClassRelease(void* obj) {
    nofralloc
    blr
}

asm void _hsdClassDestroy(void* obj) {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr. r31, r3
    lwz r4, 0x0(r3)
    lwz r3, 0x20(r4)
    subi r0, r3, 0x1
    stw r0, 0x20(r4)
    lha r3, 0x10(r4)
    beq lbl_801CEACC
    addi r0, r3, 0x1f
    srawi r0, r0, 5
    addze r3, r0
    subi r3, r3, 0x1
    bl GetMemoryEntry
    lwz r0, 0xc(r3)
    stw r0, 0x0(r31)
    stw r31, 0xc(r3)
    lwz r4, 0x8(r3)
    addi r0, r4, 0x1
    stw r0, 0x8(r3)
lbl_801CEACC:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void _hsdClassAmnesia(HSD_ClassInfo* info) {
    nofralloc
    li r5, 0x0
    lis r4, lbl_8021B128@ha
    stw r5, 0x20(r3)
    addi r0, r4, lbl_8021B128@l
    cmplw r3, r0
    stw r5, 0x24(r3)
    bnelr
    stw r5, lbl_80277A2C(r13)
    stw r5, lbl_80277A28(r13)
    stw r5, lbl_80277A30(r13)
    blr
}

asm void _hsdClassInfoInit(void) {
    nofralloc
    stwu r1, -0x10(r1)
    lis r3, lbl_8021B128@ha
    addi r9, r3, lbl_8021B128@l
    lis r7, _hsdClassAlloc@ha
    stw r31, 0xc(r1)
    lis r6, _hsdClassInit@ha
    lis r5, _hsdClassRelease@ha
    lis r4, _hsdClassDestroy@ha
    lis r3, _hsdClassAmnesia@ha
    addi r12, r9, 0x0
    li r8, 0x0
    addi r11, r9, 0x114
    addi r10, r9, 0x12c
    addi r0, r3, _hsdClassAmnesia@l
    addi r7, r7, _hsdClassAlloc@l
    addi r6, r6, _hsdClassInit@l
    addi r5, r5, _hsdClassRelease@l
    addi r4, r4, _hsdClassDestroy@l
    li r31, 0x1
    li r9, 0x4
    li r3, 0x3c
    stw r31, 0x4(r12)
    stw r11, 0x8(r12)
    stw r10, 0xc(r12)
    sth r9, 0x10(r12)
    sth r3, 0x12(r12)
    stw r8, 0x14(r12)
    stw r8, 0x1c(r12)
    stw r8, 0x18(r12)
    stw r8, 0x20(r12)
    stw r8, 0x24(r12)
    stw r7, 0x28(r12)
    stw r6, 0x2c(r12)
    stw r5, 0x30(r12)
    stw r4, 0x34(r12)
    stw r0, 0x38(r12)
    lwz r31, 0xc(r1)
    addi r1, r1, 0x10
    blr
}

asm void* hsdNew(HSD_ClassInfo* info) {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    stw r30, 0x8(r1)
    mr r30, r3
    lwz r0, 0x4(r3)
    clrlwi. r0, r0, 31
    bne lbl_801CEBD8
    lwz r12, 0x0(r30)
    mtctr r12
    bctrl
lbl_801CEBD8:
    lwz r12, 0x28(r30)
    mr r3, r30
    mtctr r12
    bctrl
    mr. r31, r3
    bne lbl_801CEBF8
    li r3, 0x0
    b lbl_801CEC58
lbl_801CEBF8:
    lwz r0, 0x4(r30)
    clrlwi. r0, r0, 31
    bne lbl_801CEC10
    lwz r12, 0x0(r30)
    mtctr r12
    bctrl
lbl_801CEC10:
    lha r5, 0x10(r30)
    mr r3, r31
    li r4, 0x0
    bl memset
    stw r30, 0x0(r31)
    mr r3, r31
    lwz r12, 0x2c(r30)
    mtctr r12
    bctrl
    cmpwi r3, 0x0
    bge lbl_801CEC54
    lwz r12, 0x34(r30)
    mr r3, r31
    mtctr r12
    bctrl
    li r3, 0x0
    b lbl_801CEC58
lbl_801CEC54:
    mr r3, r31
lbl_801CEC58:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm HSD_ClassInfo* hsdSearchClassInfo(char* name) {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    mr r4, r3
    stw r0, 0x14(r1)
    lwz r0, lbl_80277A30(r13)
    cmplwi r0, 0x0
    beq lbl_801CEC9C
    mr r3, r0
    li r5, 0x0
    bl HSD_HashSearch
    b lbl_801CECA0
lbl_801CEC9C:
    li r3, 0x0
lbl_801CECA0:
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void DumpClassStat(HSD_ClassInfo* info, int level) {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    li r31, 0x0
    stw r30, 0x18(r1)
    mr r30, r4
    stw r29, 0x14(r1)
    mr r29, r3
    b lbl_801CECE8
lbl_801CECD8:
    la r3, lbl_80276F20(r13)
    crclr 6
    bl OSReport
    addi r31, r31, 0x1
lbl_801CECE8:
    cmpw r31, r30
    blt lbl_801CECD8
    lis r3, lbl_8021B278@ha
    lwz r4, 0xc(r29)
    addi r3, r3, lbl_8021B278@l
    crclr 6
    bl OSReport
    li r31, 0x0
    b lbl_801CED1C
lbl_801CED0C:
    la r3, lbl_80276F20(r13)
    crclr 6
    bl OSReport
    addi r31, r31, 0x1
lbl_801CED1C:
    cmpw r31, r30
    blt lbl_801CED0C
    lis r3, lbl_8021B284@ha
    lha r4, 0x12(r29)
    lha r5, 0x10(r29)
    addi r3, r3, lbl_8021B284@l
    lwz r6, 0x20(r29)
    lwz r7, 0x24(r29)
    crclr 6
    bl OSReport
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void hsdDumpClassStat(int info, int recursive, int level) {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    stw r0, 0x34(r1)
    addi r11, r1, 0x30
    bl _savegpr_25
    mr. r30, r3
    lis r3, lbl_8021B128@ha
    mr r25, r4
    mr r31, r5
    addi r29, r3, lbl_8021B128@l
    bne lbl_801CEEAC
    addic. r0, r29, 0x0
    addi r28, r29, 0x0
    bne lbl_801CEDF0
    addic. r0, r29, 0x0
    bne lbl_801CEDB0
    mr r3, r28
    li r4, 0x1
    bl hsdDumpClassStat
    b lbl_801CF064
lbl_801CEDB0:
    lwz r0, 0x4(r28)
    clrlwi. r0, r0, 31
    beq lbl_801CF064
    mr r3, r28
    mr r4, r31
    bl DumpClassStat
    lwz r25, 0x1c(r28)
    b lbl_801CEDE4
lbl_801CEDD0:
    mr r3, r25
    addi r5, r31, 0x2
    li r4, 0x1
    bl hsdDumpClassStat
    lwz r25, 0x18(r25)
lbl_801CEDE4:
    cmplwi r25, 0x0
    bne lbl_801CEDD0
    b lbl_801CF064
lbl_801CEDF0:
    lwz r0, 0x4(r28)
    clrlwi. r0, r0, 31
    beq lbl_801CF064
    mr r3, r31
    bl TAB
    lwz r4, 0xc(r28)
    addi r3, r29, 0x150
    crclr 6
    bl OSReport
    mr r3, r31
    bl TAB
    lha r4, 0x12(r28)
    addi r3, r29, 0x15c
    lha r5, 0x10(r28)
    lwz r6, 0x20(r28)
    lwz r7, 0x24(r28)
    crclr 6
    bl OSReport
    lwz r25, 0x1c(r28)
    addi r28, r31, 0x2
    b lbl_801CEEA0
lbl_801CEE44:
    cmplwi r25, 0x0
    bne lbl_801CEE60
    mr r5, r28
    addi r3, r29, 0x0
    li r4, 0x1
    bl hsdDumpClassStat
    b lbl_801CEE9C
lbl_801CEE60:
    lwz r0, 0x4(r25)
    clrlwi. r0, r0, 31
    beq lbl_801CEE9C
    mr r3, r25
    mr r4, r28
    bl DumpClassStat
    lwz r27, 0x1c(r25)
    b lbl_801CEE94
lbl_801CEE80:
    mr r3, r27
    addi r5, r28, 0x2
    li r4, 0x1
    bl hsdDumpClassStat
    lwz r27, 0x18(r27)
lbl_801CEE94:
    cmplwi r27, 0x0
    bne lbl_801CEE80
lbl_801CEE9C:
    lwz r25, 0x18(r25)
lbl_801CEEA0:
    cmplwi r25, 0x0
    bne lbl_801CEE44
    b lbl_801CF064
lbl_801CEEAC:
    lwz r0, 0x4(r30)
    clrlwi. r0, r0, 31
    beq lbl_801CF064
    li r28, 0x0
    b lbl_801CEED0
lbl_801CEEC0:
    la r3, lbl_80276F20(r13)
    crclr 6
    bl OSReport
    addi r28, r28, 0x1
lbl_801CEED0:
    cmpw r28, r31
    blt lbl_801CEEC0
    lwz r4, 0xc(r30)
    addi r3, r29, 0x150
    crclr 6
    bl OSReport
    li r28, 0x0
    b lbl_801CEF00
lbl_801CEEF0:
    la r3, lbl_80276F20(r13)
    crclr 6
    bl OSReport
    addi r28, r28, 0x1
lbl_801CEF00:
    cmpw r28, r31
    blt lbl_801CEEF0
    lha r4, 0x12(r30)
    addi r3, r29, 0x15c
    lha r5, 0x10(r30)
    lwz r6, 0x20(r30)
    lwz r7, 0x24(r30)
    crclr 6
    bl OSReport
    cmpwi r25, 0x0
    beq lbl_801CF064
    lwz r30, 0x1c(r30)
    addi r27, r31, 0x2
    b lbl_801CF05C
lbl_801CEF38:
    cmplwi r30, 0x0
    bne lbl_801CEFA0
    addic. r0, r29, 0x0
    addi r28, r29, 0x0
    bne lbl_801CEF60
    mr r3, r28
    mr r5, r27
    li r4, 0x1
    bl hsdDumpClassStat
    b lbl_801CF058
lbl_801CEF60:
    lwz r0, 0x4(r28)
    clrlwi. r0, r0, 31
    beq lbl_801CF058
    mr r3, r28
    mr r4, r27
    bl DumpClassStat
    lwz r25, 0x1c(r28)
    b lbl_801CEF94
lbl_801CEF80:
    mr r3, r25
    addi r5, r27, 0x2
    li r4, 0x1
    bl hsdDumpClassStat
    lwz r25, 0x18(r25)
lbl_801CEF94:
    cmplwi r25, 0x0
    bne lbl_801CEF80
    b lbl_801CF058
lbl_801CEFA0:
    lwz r0, 0x4(r30)
    clrlwi. r0, r0, 31
    beq lbl_801CF058
    mr r3, r27
    bl TAB
    lwz r4, 0xc(r30)
    addi r3, r29, 0x150
    crclr 6
    bl OSReport
    addi r3, r31, 0x2
    bl TAB
    lha r4, 0x12(r30)
    addi r3, r29, 0x15c
    lha r5, 0x10(r30)
    lwz r6, 0x20(r30)
    lwz r7, 0x24(r30)
    crclr 6
    bl OSReport
    lwz r28, 0x1c(r30)
    addi r25, r27, 0x2
    b lbl_801CF050
lbl_801CEFF4:
    cmplwi r28, 0x0
    bne lbl_801CF010
    mr r5, r25
    addi r3, r29, 0x0
    li r4, 0x1
    bl hsdDumpClassStat
    b lbl_801CF04C
lbl_801CF010:
    lwz r0, 0x4(r28)
    clrlwi. r0, r0, 31
    beq lbl_801CF04C
    mr r3, r28
    mr r4, r25
    bl DumpClassStat
    lwz r26, 0x1c(r28)
    b lbl_801CF044
lbl_801CF030:
    mr r3, r26
    addi r5, r25, 0x2
    li r4, 0x1
    bl hsdDumpClassStat
    lwz r26, 0x18(r26)
lbl_801CF044:
    cmplwi r26, 0x0
    bne lbl_801CF030
lbl_801CF04C:
    lwz r28, 0x18(r28)
lbl_801CF050:
    cmplwi r28, 0x0
    bne lbl_801CEFF4
lbl_801CF058:
    lwz r30, 0x18(r30)
lbl_801CF05C:
    cmplwi r30, 0x0
    bne lbl_801CEF38
lbl_801CF064:
    addi r11, r1, 0x30
    bl _restgpr_25
    lwz r0, 0x34(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}
#else
#define ENTRIES ((gu32*)GVP(void, lbl_80277A28))
#define ENTRY(i) DP(HSD_MemoryEntry, ENTRIES[i].v)

HSD_MemoryEntry* GetMemoryEntry(int i) {
    HSD_MemoryEntry* e;
    int n;
    int j;
    int linked;

    if (i < 0) {
        __assert(lbl_80276F18, 0xAE, lbl_8021B230);
    }
    if (i >= lbl_80277A2C) {
        if (lbl_80277A2C == 0) {
            for (n = 32; i >= n; n *= 2) {
            }
            DP_SET(GV(lbl_80277A28), (HSD_MemoryEntry*)_HSD_MemAlloc(n * 4, 4, 1));
            if (GV(lbl_80277A28) == 0) {
                return NULL;
            }
            memset(ENTRIES, 0, n * 4);
            lbl_80277A2C = n;
        } else {
            gu32* old = ENTRIES;
            gu32* tab;
            int oldsz;

            for (n = lbl_80277A2C * 2; i >= n; n *= 2) {
            }
            tab = (gu32*)_HSD_MemAlloc(n * 4, 4, 1);
            if (tab == NULL) {
                return NULL;
            }
            memcpy(tab, old, lbl_80277A2C * 4);
            memset(tab + lbl_80277A2C, 0, (n - lbl_80277A2C) * 4);
            oldsz = (lbl_80277A2C * 4) & ~0x1F;
            lbl_80277A2C = n;
            DP_SET(GV(lbl_80277A28), (HSD_MemoryEntry*)tab);
            hsdFreeMemPiece(old, oldsz);
            /* la vieja tabla pasa a la reserva: cuenta como pieza reservada de su tamaño */
            ENTRY((oldsz + 0x1F) / 32 - 1)->nb_alloc++;
        }
    }
    if (ENTRIES[i].v == 0) {
        e = (HSD_MemoryEntry*)_HSD_MemAlloc(sizeof(HSD_MemoryEntry), 4, 1);
        if (e == NULL) {
            return NULL;
        }
        memset(e, 0, sizeof(HSD_MemoryEntry));
        e->size = (i + 1) << 5;
        DP_SET(ENTRIES[i].v, e);
        linked = 0;
        for (j = i - 1; j >= 0; j--) {
            if (ENTRIES[j].v != 0) {
                linked = 1;
                e->next = ENTRY(j)->next;
                DP_SET(ENTRY(j)->next, e);
                break;
            }
        }
        if (!linked) {
            for (j = i + 1; j < lbl_80277A2C; j++) {
                if (ENTRIES[j].v != 0) {
                    e->next = ENTRIES[j].v;
                    break;
                }
            }
        }
    }
    return ENTRY(i);
}

void* hsdAllocMemPiece(s32 size) {
    int i = (size + 0x1F) / 32 - 1;
    HSD_MemoryEntry* e = GetMemoryEntry(i);
    HSD_MemoryEntry* big;
    HSD_MemoryEntry* rest = NULL;
    gu32* p;
    int k;

    if (e == NULL) {
        return NULL;
    }
    p = DP(gu32, e->free_list);
    if (p != NULL) {
        e->free_list = p->v;
        e->nb_free--;
        return p;
    }
    /* partir una pieza libre de un tamaño mayor */
    for (big = DP(HSD_MemoryEntry, e->next); big != NULL; big = DP(HSD_MemoryEntry, big->next)) {
        if (big->free_list != 0) {
            HSD_MemoryEntry* r = GetMemoryEntry((int)((big->size - e->size) + 0x1F) / 32 - 1);
            gu32* q;
            gu32* tail;

            if (r == NULL) {
                return NULL;
            }
            q = DP(gu32, big->free_list);
            big->free_list = q->v;
            big->nb_free--;
            big->nb_alloc--;
            tail = (gu32*)((u8*)q + e->size);
            tail->v = r->free_list;
            DP_SET(r->free_list, tail);
            r->nb_alloc++;
            r->nb_free++;
            e->nb_alloc++;
            return q;
        }
    }
    /* bloque nuevo del tamaño máximo; lo que sobra va a la entrada del resto */
    k = lbl_80277A2C - i - 2;
    if (k >= 0) {
        rest = GetMemoryEntry(k);
        if (rest == NULL) {
            return NULL;
        }
    }
    p = (gu32*)_HSD_MemAlloc(lbl_80277A2C << 5, 4, 1);
    if (p == NULL) {
        return NULL;
    }
    if (k >= 0) {
        gu32* tail = (gu32*)((u8*)p + e->size);
        tail->v = rest->free_list;
        DP_SET(rest->free_list, tail);
        rest->nb_alloc++;
        rest->nb_free++;
    }
    e->nb_alloc++;
    return p;
}

void hsdFreeMemPiece(void* p, s32 size) {
    HSD_MemoryEntry* e;

    if (p == NULL) {
        return;
    }
    e = GetMemoryEntry((size + 0x1F) / 32 - 1);
    ((gu32*)p)->v = e->free_list;
    DP_SET(e->free_list, p);
    e->nb_free++;
}

void hsdInitClassInfo(HSD_ClassInfo* info, HSD_ClassInfo* parent, char* library, char* name, s32 info_size,
                      s32 obj_size) {
    info->flags = 1;
    DP_SET(info->library, library);
    DP_SET(info->name, name);
    info->obj_size = obj_size;
    info->info_size = info_size;
    DP_SET(info->parent, parent);
    info->child = 0;
    info->next = 0;
    info->nb_exist = 0;
    info->nb_peak = 0;
    if (parent != NULL) {
        if (!(parent->flags & 1)) {
            GFNCALL(void (*)(void), parent->info_init)();
        }
        if (info->obj_size < parent->obj_size) {
            __assert(lbl_80276F18, 0x5F, lbl_8021B164);
        }
        if (info->info_size < parent->info_size) {
            __assert(lbl_80276F18, 0x60, lbl_8021B19C);
        }
        memcpy((u8*)info + 0x28, (u8*)parent + 0x28, parent->info_size - 0x28);
        info->next = parent->child;
        DP_SET(parent->child, info);
    }
}

void TAB(int n) {
    int i;

    for (i = 0; i < n; i++) {
        OSReport(lbl_80276F20);
    }
}

void* _hsdClassAlloc(HSD_ClassInfo* info) {
    void* p = hsdAllocMemPiece(info->obj_size);

    if (p != NULL) {
        info->nb_exist++;
        if (info->nb_exist > info->nb_peak) {
            info->nb_peak = info->nb_exist;
        }
    }
    return p;
}

int _hsdClassInit(void* obj) {
    (void)obj;
    return 0;
}

void _hsdClassRelease(void* obj) {
    (void)obj;
}

void _hsdClassDestroy(void* obj) {
    HSD_ClassInfo* info = DP(HSD_ClassInfo, ((gu32*)obj)->v);

    info->nb_exist--;
    hsdFreeMemPiece(obj, info->obj_size);
}

void _hsdClassAmnesia(HSD_ClassInfo* info) {
    info->nb_exist = 0;
    info->nb_peak = 0;
    if (info == &lbl_8021B128) {
        lbl_80277A2C = 0;
        GV(lbl_80277A28) = 0;
        lbl_80277A30 = 0;
    }
}

void _hsdClassInfoInit(void) {
    HSD_ClassInfo* c = &lbl_8021B128;

    c->flags = 1;
    DP_SET(c->library, (char*)c + 0x114);
    DP_SET(c->name, (char*)c + 0x12C);
    c->obj_size = 4;
    c->info_size = 0x3C;
    c->parent = 0;
    c->child = 0;
    c->next = 0;
    c->nb_exist = 0;
    c->nb_peak = 0;
    c->alloc = GFN(_hsdClassAlloc);
    c->init = GFN(_hsdClassInit);
    c->release = GFN(_hsdClassRelease);
    c->destroy = GFN(_hsdClassDestroy);
    c->amnesia = GFN(_hsdClassAmnesia);
}

void* hsdNew(HSD_ClassInfo* info) {
    void* obj;

    if (!(info->flags & 1)) {
        GFNCALL(void (*)(void), info->info_init)();
    }
    obj = GFNCALL(void* (*)(HSD_ClassInfo*), info->alloc)(info);
    if (obj == NULL) {
        return NULL;
    }
    if (!(info->flags & 1)) {
        GFNCALL(void (*)(void), info->info_init)();
    }
    memset(obj, 0, info->obj_size);
    ((gu32*)obj)->v = GADDR(info);
    if (GFNCALL(int (*)(void*), info->init)(obj) < 0) {
        GFNCALL(void (*)(void*), info->destroy)(obj);
        return NULL;
    }
    return obj;
}

HSD_ClassInfo* hsdSearchClassInfo(char* name) {
    if (lbl_80277A30 != 0) {
        return (HSD_ClassInfo*)HSD_HashSearch(GP_RAW(void, lbl_80277A30), name, NULL);
    }
    return NULL;
}

/* RKO (21/10/26 19:45) — T5.71 s2: los volcados de estadísticas de clases, desde el asm (la pausa de depuración de SCON4
 * llama a hsdDumpClassStat(0, 1, 1) desde su submenú MEMORY; sg4_entreno). DumpClassStat: sangría de level espacios
 * (OSReport(" ") level veces), «<class %s>» con el nombre, otra sangría y la fila «info %d object %d nb_exist %d nb_peak %d»
 * (info_size y obj_size con signo, lha). hsdDumpClassStat(info, recursive, level), info como dirección de consola (el
 * prototipo del asm y del llamador, code_80044b80.c): con 0 vuelca hsdClass y todo su árbol (recursivo aunque recursive sea
 * 0); si no, si la clase está inicializada (flags bit 0), su fila y, con recursive ≠ 0, cada hija con level + 2. El asm lleva
 * la recursión desenrollada dos niveles (TAB, DumpClassStat y llamadas a sí misma en sitios distintos, con ramas de hija
 * NULL que no se pueden tomar); las llamadas a OSReport salen en el mismo orden. En el port OSReport es un stub (SDK). */
void DumpClassStat(HSD_ClassInfo* info, int level);
void hsdDumpClassStat(int info, int recursive, int level);

void DumpClassStat(HSD_ClassInfo* info, int level) {
    int i;

    for (i = 0; i < level; i++) {
        OSReport(lbl_80276F20);
    }
    OSReport(lbl_8021B278, DP(char, info->name));
    for (i = 0; i < level; i++) {
        OSReport(lbl_80276F20);
    }
    OSReport(lbl_8021B284, (int)info->info_size, (int)info->obj_size, info->nb_exist, info->nb_peak);
}

void hsdDumpClassStat(int info, int recursive, int level) {
    HSD_ClassInfo* c;
    HSD_ClassInfo* k;

    if (info == 0) {
        hsdDumpClassStat((int)GADDR(&lbl_8021B128), 1, level);
        return;
    }
    c = DP(HSD_ClassInfo, (u32)info);
    if (!(c->flags & 1)) {
        return;
    }
    DumpClassStat(c, level);
    if (recursive == 0) {
        return;
    }
    for (k = DP(HSD_ClassInfo, c->child); k != NULL; k = DP(HSD_ClassInfo, k->next)) {
        hsdDumpClassStat((int)GADDR(k), 1, level + 2);
    }
}
#endif
