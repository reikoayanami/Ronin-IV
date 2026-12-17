/* RKO (01/10/26 07:51) — T5.46: game/pobj.c (0x801B7A54-0x801B7C00, G4NJDA; decomp propio desde el asm de GNT4 — KAR no se copia): primer trozo de pobj.c: animación de los PObj (quitar todas, pedir por flags, actualizar valores y animar la lista). En el DOL, su asm original; en el port, C. */
#include "guest/gmem.h"
#include "game/cxx.h"

EXTERN_C_BEGIN
EXTERN_C_END

#if defined(__MWERKS__)
void HSD_AObjInterpretAnim();
void HSD_AObjLoadDesc();
void HSD_AObjRemove();
void HSD_AObjReqAnim();
void HSD_PObjRemoveAnimAll();
void HSD_PObjReqAnimAllByFlags();
void PObjUpdateFunc();
void HSD_PObjAnimAll();

asm void HSD_PObjRemoveAnimAll() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    cmplwi r3, 0x0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    stw r30, 0x8(r1)
    beq lbl_801B7ACC
    cmplwi r4, 0x0
    bne lbl_801B7A7C
    b lbl_801B7ACC
lbl_801B7A7C:
    mr r31, r3
    mr r30, r4
    b lbl_801B7AC4
lbl_801B7A88:
    cmplwi r31, 0x0
    beq lbl_801B7AAC
    lwz r3, 0x18(r31)
    cmplwi r3, 0x0
    beq lbl_801B7AA0
    bl HSD_AObjRemove
lbl_801B7AA0:
    lwz r3, 0x4(r30)
    bl HSD_AObjLoadDesc
    stw r3, 0x18(r31)
lbl_801B7AAC:
    cmplwi r30, 0x0
    lwz r31, 0x4(r31)
    beq lbl_801B7AC0
    lwz r30, 0x0(r30)
    b lbl_801B7AC4
lbl_801B7AC0:
    li r30, 0x0
lbl_801B7AC4:
    cmplwi r31, 0x0
    bne lbl_801B7A88
lbl_801B7ACC:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void HSD_PObjReqAnimAllByFlags() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    cmplwi r3, 0x0
    stw r0, 0x24(r1)
    stfd f31, 0x18(r1)
    fmr f31, f1
    stw r31, 0x14(r1)
    stw r30, 0x10(r1)
    beq lbl_801B7B3C
    mr r30, r3
    rlwinm r31, r4, 0, 28, 28
    b lbl_801B7B34
lbl_801B7B14:
    cmplwi r30, 0x0
    beq lbl_801B7B30
    cmplwi r31, 0x0
    beq lbl_801B7B30
    fmr f1, f31
    lwz r3, 0x18(r30)
    bl HSD_AObjReqAnim
lbl_801B7B30:
    lwz r30, 0x4(r30)
lbl_801B7B34:
    cmplwi r30, 0x0
    bne lbl_801B7B14
lbl_801B7B3C:
    lwz r0, 0x24(r1)
    lfd f31, 0x18(r1)
    lwz r31, 0x14(r1)
    lwz r30, 0x10(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void PObjUpdateFunc() {
    nofralloc
    cmplwi r3, 0x0
    beqlr
    lhz r0, 0xc(r3)
    rlwinm r0, r0, 0, 18, 19
    cmpwi r0, 0x1000
    bnelr
    lwz r3, 0x14(r3)
    lhz r0, 0x0(r3)
    rlwinm. r0, r0, 0, 30, 30
    beq lbl_801B7B98
    lwz r3, 0x1c(r3)
    slwi r0, r4, 2
    lfs f0, 0x0(r5)
    add r3, r3, r0
    stfs f0, -0x8(r3)
    blr
lbl_801B7B98:
    lfs f0, 0x0(r5)
    stfs f0, 0x1c(r3)
    blr
}

asm void HSD_PObjAnimAll() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    cmplwi r3, 0x0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    beq lbl_801B7BEC
    mr r31, r3
    b lbl_801B7BE4
lbl_801B7BC4:
    cmplwi r31, 0x0
    beq lbl_801B7BE0
    lwz r5, 0x0(r31)
    mr r4, r31
    lwz r3, 0x18(r31)
    lwz r5, 0x48(r5)
    bl HSD_AObjInterpretAnim
lbl_801B7BE0:
    lwz r31, 0x4(r31)
lbl_801B7BE4:
    cmplwi r31, 0x0
    bne lbl_801B7BC4
lbl_801B7BEC:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

#else
/* RKO (01/10/26 08:05) — T5.46: C del port de la animación de los PObj: cargar las animaciones de forma de la lista
 * (la del .dat va en paralelo: next en +0, AObjDesc en +4; si se acaba antes, el original lee de NULL igual), pedir
 * por flags (bit 0x8), actualizar el peso de mezcla de la forma (PObjUpdateFunc) e interpretar la lista con el
 * método +0x48 de la clase. Firmas con void* como las declara dobj.c. */
#include "sysdolphin/mobj.h"
#include "sysdolphin/aobj.h"

typedef struct DISC_STRUCT HSD_ShapeAnim {
    DISC_PTR(struct HSD_ShapeAnim) next; /* 0x0 */
    DISC_PTR(HSD_AObjDesc) aobjdesc;     /* 0x4 */
} HSD_ShapeAnim;

void HSD_PObjRemoveAnimAll(void* p, void* anim);
void HSD_PObjReqAnimAllByFlags(void* p, u32 flags, f32 frame);
void PObjUpdateFunc(void* obj, u32 type, void* val);
void HSD_PObjAnimAll(void* p);

void HSD_PObjRemoveAnimAll(void* p, void* anim) {
    HSD_PObj* pobj;
    HSD_ShapeAnim* sa;

    if (p == NULL || anim == NULL) return;
    for (pobj = (HSD_PObj*)p, sa = (HSD_ShapeAnim*)anim; pobj != NULL;
         pobj = DP(HSD_PObj, pobj->next), sa = sa != NULL ? DP(HSD_ShapeAnim, sa->next) : NULL) {
        if (pobj->aobj != 0) HSD_AObjRemove(DP(void, pobj->aobj));
        DP_SET(pobj->aobj, HSD_AObjLoadDesc(DP(HSD_AObjDesc, sa->aobjdesc)));
    }
}

void HSD_PObjReqAnimAllByFlags(void* p, u32 flags, f32 frame) {
    HSD_PObj* pobj;

    if (p == NULL) return;
    for (pobj = (HSD_PObj*)p; pobj != NULL; pobj = DP(HSD_PObj, pobj->next)) {
        if (flags & 0x8) HSD_AObjReqAnim(DP(HSD_AObj, pobj->aobj), frame);
    }
}

/* peso de mezcla de la forma: uno solo (blend es el f32) o uno por forma (blend es f32*, índice type - 2) */
void PObjUpdateFunc(void* obj, u32 type, void* val) {
    HSD_PObj* pobj = (HSD_PObj*)obj;
    HSD_ShapeSet* ss;

    if (pobj == NULL || (pobj->flags & POBJ_TYPE_MASK) != POBJ_SHAPEANIM) return;
    ss = DP(HSD_ShapeSet, pobj->u);
    if (ss->flags & 0x2) {
        DP(gf32, ss->blend + (type << 2) - 8)->v = ((gf32*)val)->v;
    } else {
        ((gf32*)((u8*)ss + 0x1C))->v = ((gf32*)val)->v;
    }
}

void HSD_PObjAnimAll(void* p) {
    HSD_PObj* pobj;

    if (p == NULL) return;
    for (pobj = (HSD_PObj*)p; pobj != NULL; pobj = DP(HSD_PObj, pobj->next)) {
        HSD_AObjInterpretAnim(DP(void, pobj->aobj), (void*)pobj, HSD_OBJ_INFO(pobj)->m48);
    }
}
#endif
