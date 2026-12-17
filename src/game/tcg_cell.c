/* RKO (27/09/26 11:15) — T5.19: game/tcg_cell.c, TU PARCIAL (0x800992B4-0x80099350, G4NJDA): celda TCG en curso
 * (s_lpCTD, lbl_80277198) y liberación de una celda. El resto de la TU (TCG_UpdateCellData, 0x2574 B: dibujo de las
 * celdas) sigue sin portar. C++ en el DOL. */
#include "game/tcgseq.h"
#include "game/slib.h"

EXTERN_C_BEGIN
_TCGCELLDATA* get_lpCTD(void) {
    return GVP(_TCGCELLDATA, lbl_80277198);
}

void set_lpCTD(_TCGCELLDATA* c) {
    DP_SET(GV(lbl_80277198), c);
}
EXTERN_C_END

#if defined(__MWERKS__)
/* NONMATCHING en C (T5.19): MWCC guarda la dirección del heap en r30 entre las dos liberaciones seguidas; el
 * original la recalcula (mismo patrón que el caso 3 del grupo 0x36). El DOL usa el asm original; el port, el C. */
asm void TCG_FreeCellData(_TCGCELLDATA* c) {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r3
    lwz r4, 0x0(r3)
    cmplwi r4, 0x0
    beq lbl_800992FC
    lis r3, lbl_80222BA8@ha
    addi r3, r3, lbl_80222BA8@l
    bl SLIB_M_Free
    li r0, 0x0
    stw r0, 0x0(r31)
    stw r0, 0x4(r31)
lbl_800992FC:
    lwz r4, 0x8(r31)
    cmplwi r4, 0x0
    beq lbl_80099334
    lis r3, lbl_80222BA8@ha
    addi r3, r3, lbl_80222BA8@l
    bl SLIB_M_Free
    lis r3, lbl_80222BA8@ha
    lwz r4, 0x14(r31)
    addi r3, r3, lbl_80222BA8@l
    bl SLIB_M_Free
    li r0, 0x0
    stw r0, 0x8(r31)
    stw r0, 0x14(r31)
    stw r0, 0xc(r31)
lbl_80099334:
    li r0, 0x0
    stw r0, 0x10(r31)
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}
#else
void TCG_FreeCellData(_TCGCELLDATA* c) {
    if (c->tex != 0) {
        SLIB_M_Free(GADDR(lbl_80222BA8), DP(void, c->tex));
        c->tex = 0;
        c->ntex = 0;
    }
    if (c->cells != 0) {
        SLIB_M_Free(GADDR(lbl_80222BA8), DP(void, c->cells));
        SLIB_M_Free(GADDR(lbl_80222BA8), DP(void, c->extra));
        c->cells = 0;
        c->extra = 0;
        c->ncell = 0;
    }
    c->unk10 = 0;
}
#endif
