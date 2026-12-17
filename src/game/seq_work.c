/* RKO (26/09/26 22:11) — T5.17: game/seq_work.c, TU PARCIAL (SEQ_InitWork00, 0x8007059C-0x80070624, G4NJDA; nombre
 * propio: es C++ y la TU anterior, game/obj.c, es C). Inicializa la caché de objetos: `n` nodos de 0x40 B y la lista
 * con su centinela vacío (n = 0: todo a cero). */
#include "game/game.h"
#include "game/obj.h"

#if defined(__MWERKS__)
/* NONMATCHING en C (T5.17): solo registros. El DOL usa el asm original; el port, el C. */
asm void SEQ_InitWork00(int n) {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    cmpwi r3, 0x0
    stw r0, 0x14(r1)
    bne lbl_800705CC
    li r0, 0x0
    lis r3, lbl_80229008@ha
    stwu r0, lbl_80229008@l(r3)
    sth r0, 0x4(r3)
    sth r0, 0x6(r3)
    stw r0, 0x8(r3)
    b lbl_80070614
lbl_800705CC:
    lis r4, lbl_80229008@ha
    li r6, 0x0
    addi r5, r4, lbl_80229008@l
    extsh r0, r3
    sth r3, 0x6(r5)
    mr r3, r0
    li r4, 0x40
    stw r6, 0x0(r5)
    sth r6, 0x4(r5)
    bl fn_80012D60
    lis r4, lbl_80229008@ha
    li r0, 0x1
    addi r4, r4, lbl_80229008@l
    addi r5, r4, 0xc
    stw r3, 0x8(r4)
    stw r0, 0xc(r4)
    stw r5, 0x10(r4)
    stw r5, 0x14(r4)
lbl_80070614:
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}
#else
void SEQ_InitWork00(int n) {
    if (n == 0) {
        lbl_80229008.flags = 0;
        lbl_80229008.count = 0;
        lbl_80229008.max = 0;
        lbl_80229008.free = 0;
        return;
    }
    lbl_80229008.max = n;
    lbl_80229008.flags = 0;
    lbl_80229008.count = 0;
    DP_SET(lbl_80229008.free, (FdbFreeNode*)fn_80012D60((s16)n, sizeof(ObjEntry)));
    lbl_80229008.list.owner = OBJ_END;
    DP_SET(lbl_80229008.list.prev, &lbl_80229008.list);
    DP_SET(lbl_80229008.list.next, &lbl_80229008.list);
}
#endif
