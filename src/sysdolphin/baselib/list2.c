/* RKO (30/09/26 22:36) — T5.45: trozo de sysdolphin/baselib/list.c (0x801CAFB8-0x801CB1C8, G4NJDA; decomp propio desde el asm de GNT4 — KAR no se copia): listas simples de HSD (añadir/anteponer un nodo o una lista, quitar). En el DOL, su asm original; en el port, C. */
#include "guest/gmem.h"
#include "game/cxx.h"

EXTERN_C_BEGIN
EXTERN_C_END

#if defined(__MWERKS__)
void HSD_ObjAlloc();
void HSD_ObjFree();
void __assert();
extern u8 lbl_8024CCB8[];
extern u8 lbl_80276EB0[7];
extern u8 lbl_80276EB8[5];
extern u8 lbl_80276EC0[5];
extern u8 lbl_80276EC8[5];
void memset();
void HSD_SListAppend();
void HSD_SListPrepend();
void HSD_SListAppendList();
void HSD_SListPrependList();
void HSD_SListRemove();

asm void HSD_SListAppend() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    lis r5, lbl_8024CCB8@ha
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    stw r30, 0x18(r1)
    mr r30, r4
    stw r29, 0x14(r1)
    mr r29, r3
    addi r3, r5, lbl_8024CCB8@l
    bl HSD_ObjAlloc
    mr. r31, r3
    bne lbl_801CAFFC
    la r3, lbl_80276EB0(r13)
    li r4, 0x4c
    la r5, lbl_80276EB8(r13)
    bl __assert
lbl_801CAFFC:
    mr r3, r31
    li r4, 0x0
    li r5, 0x8
    bl memset
    stw r30, 0x4(r31)
    mr r3, r29
    mr r4, r31
    bl HSD_SListAppendList
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void HSD_SListPrepend() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    lis r5, lbl_8024CCB8@ha
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    stw r30, 0x18(r1)
    mr r30, r4
    stw r29, 0x14(r1)
    mr r29, r3
    addi r3, r5, lbl_8024CCB8@l
    bl HSD_ObjAlloc
    mr. r31, r3
    bne lbl_801CB07C
    la r3, lbl_80276EB0(r13)
    li r4, 0x4c
    la r5, lbl_80276EB8(r13)
    bl __assert
lbl_801CB07C:
    mr r3, r31
    li r4, 0x0
    li r5, 0x8
    bl memset
    stw r30, 0x4(r31)
    mr r3, r29
    mr r4, r31
    bl HSD_SListPrependList
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void HSD_SListAppendList() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr. r31, r4
    stw r30, 0x8(r1)
    mr r30, r3
    bne lbl_801CB0E8
    la r3, lbl_80276EB0(r13)
    li r4, 0xb3
    la r5, lbl_80276EC0(r13)
    bl __assert
lbl_801CB0E8:
    cmplwi r30, 0x0
    beq lbl_801CB104
    lwz r0, 0x0(r30)
    mr r3, r30
    stw r0, 0x0(r31)
    stw r31, 0x0(r30)
    b lbl_801CB110
lbl_801CB104:
    li r0, 0x0
    mr r3, r31
    stw r0, 0x0(r31)
lbl_801CB110:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void HSD_SListPrependList() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr. r31, r4
    stw r30, 0x8(r1)
    mr r30, r3
    bne lbl_801CB158
    la r3, lbl_80276EB0(r13)
    li r4, 0xca
    la r5, lbl_80276EC8(r13)
    bl __assert
lbl_801CB158:
    stw r30, 0x0(r31)
    mr r3, r31
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void HSD_SListRemove() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    cmplwi r3, 0x0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    beq lbl_801CB1B0
    lis r4, lbl_8024CCB8@ha
    lwz r31, 0x0(r3)
    addi r0, r4, lbl_8024CCB8@l
    mr r4, r3
    mr r3, r0
    bl HSD_ObjFree
    mr r3, r31
    b lbl_801CB1B4
lbl_801CB1B0:
    li r3, 0x0
lbl_801CB1B4:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

#else
/* RKO (30/09/26 22:44) — T5.45: C del port de las listas simples de HSD (nodo de 8 B: siguiente + dato, de la reserva
 * lbl_8024CCB8). HSD_SListAppend/Prepend llevan en línea HSD_SListAlloc (ObjAlloc + aserto de list.c:0x4C + memset),
 * como el asm: se llama a HSD_ObjAlloc/__assert/memset, no a HSD_SListAlloc. */
#include "sysdolphin/objalloc.h"
#include "sysdolphin/mobj.h"

extern HSD_ObjAllocData lbl_8024CCB8;  /* SList */
extern char lbl_80276EB0[7];           /* "list.c" */
extern char lbl_80276EB8[5];           /* "list" */
extern char lbl_80276EC0[5];           /* aserto de AppendList (elem != NULL) */
extern char lbl_80276EC8[5];           /* aserto de PrependList (elem != NULL) */
void __assert(char* file, int line, char* cond);
void* memset(void* p, int c, GSIZE n);

HSD_SList* HSD_SListAppendList(HSD_SList* list, HSD_SList* elem);
HSD_SList* HSD_SListPrependList(HSD_SList* list, HSD_SList* elem);

static HSD_SList* SListAllocInline(void) {
    HSD_SList* elem = (HSD_SList*)HSD_ObjAlloc(&lbl_8024CCB8);

    if (elem == NULL) {
        __assert(lbl_80276EB0, 0x4C, lbl_80276EB8);
    }
    memset(elem, 0, 8);
    return elem;
}

HSD_SList* HSD_SListAppend(HSD_SList* list, void* data) {
    HSD_SList* elem = SListAllocInline();

    DP_SET_RAW(elem->data, data);   /* RKO (03/10/26 17:20) — T5.51: data es opaco (HSD_ByteCodeEval guarda floats y enteros); el asm no lo comprueba */
    return HSD_SListAppendList(list, elem);
}

HSD_SList* HSD_SListPrepend(HSD_SList* list, void* data) {
    HSD_SList* elem = SListAllocInline();

    DP_SET_RAW(elem->data, data);   /* RKO (03/10/26 17:20) — T5.51: data es opaco (HSD_ByteCodeEval guarda floats y enteros); el asm no lo comprueba */
    return HSD_SListPrependList(list, elem);
}

/* Ojo: con lista no vacía inserta el nodo tras la cabeza (no al final) y devuelve la cabeza; así lo hace el asm. */
HSD_SList* HSD_SListAppendList(HSD_SList* list, HSD_SList* elem) {
    if (elem == NULL) {
        __assert(lbl_80276EB0, 0xB3, lbl_80276EC0);
    }
    if (list != NULL) {
        elem->next = list->next;
        DP_SET(list->next, elem);
        return list;
    }
    elem->next = 0;
    return elem;
}

HSD_SList* HSD_SListPrependList(HSD_SList* list, HSD_SList* elem) {
    if (elem == NULL) {
        __assert(lbl_80276EB0, 0xCA, lbl_80276EC8);
    }
    DP_SET(elem->next, list);
    return elem;
}

/* quita la cabeza y devuelve la siguiente */
HSD_SList* HSD_SListRemove(HSD_SList* list) {
    HSD_SList* next;

    if (list == NULL) {
        return NULL;
    }
    next = DP(HSD_SList, list->next);
    HSD_ObjFree(&lbl_8024CCB8, (void*)list);
    return next;
}
#endif
