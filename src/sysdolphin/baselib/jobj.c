/* RKO (01/10/26 07:50) — T5.46: sysdolphin/baselib/jobj.c (0x801BA528-0x801BAAA0, G4NJDA; decomp propio desde el asm de GNT4 — KAR no se copia): primer trozo de jobj.c: dependencias de matrices entre JObj (comprobar dependencia, matriz sucia y marcarla). En el DOL, su asm original; en el port, C. */
#include "guest/gmem.h"
#include "game/cxx.h"

EXTERN_C_BEGIN
EXTERN_C_END

#if defined(__MWERKS__)
void HSD_JObjSetMtxDirtySub();
void __assert();
extern u8 lbl_80276D10[7];
extern u8 lbl_80276D18[5];
void HSD_JObjCheckDepend();
void HSD_JObjCheckDependAll();
void HSD_JObjMtxIsDirty();
void HSD_JObjSetMtxDirty();

asm void HSD_JObjCheckDepend() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr. r31, r3
    stw r30, 0x8(r1)
    beq lbl_801BA63C
    bne lbl_801BA558
    la r3, lbl_80276D10(r13)
    li r4, 0x25d
    la r5, lbl_80276D18(r13)
    bl __assert
lbl_801BA558:
    lwz r4, 0x14(r31)
    li r3, 0x0
    rlwinm. r5, r4, 0, 8, 8
    bne lbl_801BA574
    rlwinm. r0, r4, 0, 25, 25
    beq lbl_801BA574
    li r3, 0x1
lbl_801BA574:
    cmpwi r3, 0x0
    beq lbl_801BA580
    b lbl_801BA63C
lbl_801BA580:
    cmplwi r5, 0x0
    beq lbl_801BA5E4
    rlwinm. r0, r4, 0, 7, 7
    bne lbl_801BA63C
    lwz r30, 0xc(r31)
    cmplwi r30, 0x0
    beq lbl_801BA63C
    bne lbl_801BA5B0
    la r3, lbl_80276D10(r13)
    li r4, 0x25d
    la r5, lbl_80276D18(r13)
    bl __assert
lbl_801BA5B0:
    lwz r4, 0x14(r30)
    li r3, 0x0
    rlwinm. r0, r4, 0, 8, 8
    bne lbl_801BA5CC
    rlwinm. r0, r4, 0, 25, 25
    beq lbl_801BA5CC
    li r3, 0x1
lbl_801BA5CC:
    cmpwi r3, 0x0
    beq lbl_801BA63C
    lwz r0, 0x14(r31)
    ori r0, r0, 0x40
    stw r0, 0x14(r31)
    b lbl_801BA63C
lbl_801BA5E4:
    lwz r3, 0xc(r31)
    cmplwi r3, 0x0
    beq lbl_801BA5FC
    lwz r0, 0x14(r3)
    rlwinm. r0, r0, 0, 25, 25
    bne lbl_801BA630
lbl_801BA5FC:
    rlwinm r3, r4, 0, 9, 10
    subis r0, r3, 0x20
    cmplwi r0, 0x0
    beq lbl_801BA630
    subis r0, r3, 0x40
    cmplwi r0, 0x0
    beq lbl_801BA630
    subis r0, r3, 0x60
    cmplwi r0, 0x0
    beq lbl_801BA630
    lwz r0, 0x80(r31)
    cmplwi r0, 0x0
    beq lbl_801BA63C
lbl_801BA630:
    lwz r0, 0x14(r31)
    ori r0, r0, 0x40
    stw r0, 0x14(r31)
lbl_801BA63C:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void HSD_JObjCheckDependAll() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    stw r30, 0x18(r1)
    mr. r30, r3
    stw r29, 0x14(r1)
    stw r28, 0x10(r1)
    beq lbl_801BA9B8
    beq lbl_801BA770
    bne lbl_801BA690
    la r3, lbl_80276D10(r13)
    li r4, 0x25d
    la r5, lbl_80276D18(r13)
    bl __assert
lbl_801BA690:
    lwz r4, 0x14(r30)
    li r3, 0x0
    rlwinm. r5, r4, 0, 8, 8
    bne lbl_801BA6AC
    rlwinm. r0, r4, 0, 25, 25
    beq lbl_801BA6AC
    li r3, 0x1
lbl_801BA6AC:
    cmpwi r3, 0x0
    bne lbl_801BA770
    cmplwi r5, 0x0
    beq lbl_801BA718
    rlwinm. r0, r4, 0, 7, 7
    bne lbl_801BA770
    lwz r28, 0xc(r30)
    cmplwi r28, 0x0
    beq lbl_801BA770
    bne lbl_801BA6E4
    la r3, lbl_80276D10(r13)
    li r4, 0x25d
    la r5, lbl_80276D18(r13)
    bl __assert
lbl_801BA6E4:
    lwz r4, 0x14(r28)
    li r3, 0x0
    rlwinm. r0, r4, 0, 8, 8
    bne lbl_801BA700
    rlwinm. r0, r4, 0, 25, 25
    beq lbl_801BA700
    li r3, 0x1
lbl_801BA700:
    cmpwi r3, 0x0
    beq lbl_801BA770
    lwz r0, 0x14(r30)
    ori r0, r0, 0x40
    stw r0, 0x14(r30)
    b lbl_801BA770
lbl_801BA718:
    lwz r3, 0xc(r30)
    cmplwi r3, 0x0
    beq lbl_801BA730
    lwz r0, 0x14(r3)
    rlwinm. r0, r0, 0, 25, 25
    bne lbl_801BA764
lbl_801BA730:
    rlwinm r3, r4, 0, 9, 10
    subis r0, r3, 0x20
    cmplwi r0, 0x0
    beq lbl_801BA764
    subis r0, r3, 0x40
    cmplwi r0, 0x0
    beq lbl_801BA764
    subis r0, r3, 0x60
    cmplwi r0, 0x0
    beq lbl_801BA764
    lwz r0, 0x80(r30)
    cmplwi r0, 0x0
    beq lbl_801BA770
lbl_801BA764:
    lwz r0, 0x14(r30)
    ori r0, r0, 0x40
    stw r0, 0x14(r30)
lbl_801BA770:
    lwz r0, 0x14(r30)
    rlwinm. r0, r0, 0, 19, 19
    bne lbl_801BA9B8
    lwz r30, 0x10(r30)
    b lbl_801BA9B0
lbl_801BA784:
    cmplwi r30, 0x0
    beq lbl_801BA9AC
    beq lbl_801BA884
    bne lbl_801BA7A4
    la r3, lbl_80276D10(r13)
    li r4, 0x25d
    la r5, lbl_80276D18(r13)
    bl __assert
lbl_801BA7A4:
    lwz r4, 0x14(r30)
    li r3, 0x0
    rlwinm. r5, r4, 0, 8, 8
    bne lbl_801BA7C0
    rlwinm. r0, r4, 0, 25, 25
    beq lbl_801BA7C0
    li r3, 0x1
lbl_801BA7C0:
    cmpwi r3, 0x0
    bne lbl_801BA884
    cmplwi r5, 0x0
    beq lbl_801BA82C
    rlwinm. r0, r4, 0, 7, 7
    bne lbl_801BA884
    lwz r28, 0xc(r30)
    cmplwi r28, 0x0
    beq lbl_801BA884
    bne lbl_801BA7F8
    la r3, lbl_80276D10(r13)
    li r4, 0x25d
    la r5, lbl_80276D18(r13)
    bl __assert
lbl_801BA7F8:
    lwz r4, 0x14(r28)
    li r3, 0x0
    rlwinm. r0, r4, 0, 8, 8
    bne lbl_801BA814
    rlwinm. r0, r4, 0, 25, 25
    beq lbl_801BA814
    li r3, 0x1
lbl_801BA814:
    cmpwi r3, 0x0
    beq lbl_801BA884
    lwz r0, 0x14(r30)
    ori r0, r0, 0x40
    stw r0, 0x14(r30)
    b lbl_801BA884
lbl_801BA82C:
    lwz r3, 0xc(r30)
    cmplwi r3, 0x0
    beq lbl_801BA844
    lwz r0, 0x14(r3)
    rlwinm. r0, r0, 0, 25, 25
    bne lbl_801BA878
lbl_801BA844:
    rlwinm r3, r4, 0, 9, 10
    subis r0, r3, 0x20
    cmplwi r0, 0x0
    beq lbl_801BA878
    subis r0, r3, 0x40
    cmplwi r0, 0x0
    beq lbl_801BA878
    subis r0, r3, 0x60
    cmplwi r0, 0x0
    beq lbl_801BA878
    lwz r0, 0x80(r30)
    cmplwi r0, 0x0
    beq lbl_801BA884
lbl_801BA878:
    lwz r0, 0x14(r30)
    ori r0, r0, 0x40
    stw r0, 0x14(r30)
lbl_801BA884:
    lwz r0, 0x14(r30)
    rlwinm. r0, r0, 0, 19, 19
    bne lbl_801BA9AC
    lwz r31, 0x10(r30)
    b lbl_801BA9A4
lbl_801BA898:
    cmplwi r31, 0x0
    beq lbl_801BA9A0
    beq lbl_801BA948
    mr r3, r31
    bl HSD_JObjMtxIsDirty
    cmpwi r3, 0x0
    bne lbl_801BA948
    lwz r3, 0x14(r31)
    rlwinm. r0, r3, 0, 8, 8
    beq lbl_801BA8F0
    rlwinm. r0, r3, 0, 7, 7
    bne lbl_801BA948
    lwz r3, 0xc(r31)
    cmplwi r3, 0x0
    beq lbl_801BA948
    bl HSD_JObjMtxIsDirty
    cmpwi r3, 0x0
    beq lbl_801BA948
    lwz r0, 0x14(r31)
    ori r0, r0, 0x40
    stw r0, 0x14(r31)
    b lbl_801BA948
lbl_801BA8F0:
    lwz r4, 0xc(r31)
    cmplwi r4, 0x0
    beq lbl_801BA908
    lwz r0, 0x14(r4)
    rlwinm. r0, r0, 0, 25, 25
    bne lbl_801BA93C
lbl_801BA908:
    rlwinm r3, r3, 0, 9, 10
    subis r0, r3, 0x20
    cmplwi r0, 0x0
    beq lbl_801BA93C
    subis r0, r3, 0x40
    cmplwi r0, 0x0
    beq lbl_801BA93C
    subis r0, r3, 0x60
    cmplwi r0, 0x0
    beq lbl_801BA93C
    lwz r0, 0x80(r31)
    cmplwi r0, 0x0
    beq lbl_801BA948
lbl_801BA93C:
    lwz r0, 0x14(r31)
    ori r0, r0, 0x40
    stw r0, 0x14(r31)
lbl_801BA948:
    lwz r0, 0x14(r31)
    rlwinm. r0, r0, 0, 19, 19
    bne lbl_801BA9A0
    lwz r29, 0x10(r31)
    b lbl_801BA998
lbl_801BA95C:
    cmplwi r29, 0x0
    beq lbl_801BA994
    mr r3, r29
    bl HSD_JObjCheckDepend
    lwz r0, 0x14(r29)
    rlwinm. r0, r0, 0, 19, 19
    bne lbl_801BA994
    lwz r28, 0x10(r29)
    b lbl_801BA98C
lbl_801BA980:
    mr r3, r28
    bl HSD_JObjCheckDependAll
    lwz r28, 0x8(r28)
lbl_801BA98C:
    cmplwi r28, 0x0
    bne lbl_801BA980
lbl_801BA994:
    lwz r29, 0x8(r29)
lbl_801BA998:
    cmplwi r29, 0x0
    bne lbl_801BA95C
lbl_801BA9A0:
    lwz r31, 0x8(r31)
lbl_801BA9A4:
    cmplwi r31, 0x0
    bne lbl_801BA898
lbl_801BA9AC:
    lwz r30, 0x8(r30)
lbl_801BA9B0:
    cmplwi r30, 0x0
    bne lbl_801BA784
lbl_801BA9B8:
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    lwz r28, 0x10(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void HSD_JObjMtxIsDirty() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr. r31, r3
    bne lbl_801BAA00
    la r3, lbl_80276D10(r13)
    li r4, 0x25d
    la r5, lbl_80276D18(r13)
    bl __assert
lbl_801BAA00:
    lwz r4, 0x14(r31)
    li r3, 0x0
    rlwinm. r0, r4, 0, 8, 8
    bne lbl_801BAA1C
    rlwinm. r0, r4, 0, 25, 25
    beq lbl_801BAA1C
    li r3, 0x1
lbl_801BAA1C:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void HSD_JObjSetMtxDirty() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr. r31, r3
    beq lbl_801BAA8C
    bne lbl_801BAA5C
    la r3, lbl_80276D10(r13)
    li r4, 0x25d
    la r5, lbl_80276D18(r13)
    bl __assert
lbl_801BAA5C:
    lwz r4, 0x14(r31)
    li r3, 0x0
    rlwinm. r0, r4, 0, 8, 8
    bne lbl_801BAA78
    rlwinm. r0, r4, 0, 25, 25
    beq lbl_801BAA78
    li r3, 0x1
lbl_801BAA78:
    cmpwi r3, 0x0
    beq lbl_801BAA84
    b lbl_801BAA8C
lbl_801BAA84:
    mr r3, r31
    bl HSD_JObjSetMtxDirtySub
lbl_801BAA8C:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

#else
/* RKO (01/10/26 07:58) — T5.46: C del port de las dependencias de matriz entre JObj. Una matriz está «sucia» (flag
 * 0x40) si hay que recalcularla; con matriz propia (USER_DEF_MTX 0x800000) nunca se considera sucia. CheckDepend la
 * marca sucia si depende de algo que cambió: con matriz propia, si el padre la tiene sucia (salvo MTX_INDEPEND_PARENT
 * 0x01000000); si no, si el padre tiene el flag 0x40, si es una articulación de IK (JOINT1/JOINT2/EFFECTOR, bits
 * 0x600000) o si tiene RObj. Los asertos de NULL del inline de jobj.h que el asm no puede alcanzar no se transcriben. */
#include "sysdolphin/jobj.h"

extern char lbl_80276D10[7];        /* "jobj.h" */
extern char lbl_80276D18[5];        /* "jobj" */
void __assert(char* file, int line, char* cond);
void HSD_JObjSetMtxDirtySub(HSD_JObj* jobj);
void HSD_JObjCheckDepend(HSD_JObj* jobj);
void HSD_JObjCheckDependAll(HSD_JObj* jobj);
int HSD_JObjMtxIsDirty(HSD_JObj* jobj);
void HSD_JObjSetMtxDirty(HSD_JObj* jobj);

#define JOBJ_USER_DEF_MTX     0x00800000u
#define JOBJ_MTX_INDEP_PARENT 0x01000000u
#define JOBJ_MTX_DIRTY_F      0x40u

/* el inline HSD_JObjMtxIsDirty de jobj.h sin aserto (jobj ya comprobado por el llamador) */
static inline int jobj_mtx_is_dirty(const HSD_JObj* jobj) {
    return !(jobj->flags & JOBJ_USER_DEF_MTX) && (jobj->flags & JOBJ_MTX_DIRTY_F);
}

void HSD_JObjCheckDepend(HSD_JObj* jobj) {
    HSD_JObj* parent;
    u32 flags;

    if (jobj == NULL) return;
    flags = jobj->flags;
    if (jobj_mtx_is_dirty(jobj)) return;
    if (flags & JOBJ_USER_DEF_MTX) {
        if (flags & JOBJ_MTX_INDEP_PARENT) return;
        parent = DP(HSD_JObj, jobj->parent);
        if (parent != NULL && jobj_mtx_is_dirty(parent)) {
            jobj->flags |= JOBJ_MTX_DIRTY_F;
        }
    } else {
        parent = DP(HSD_JObj, jobj->parent);
        /* tipo de IK (flags & 0x600000) = 0x200000, 0x400000 o 0x600000: cualquiera de los dos bits */
        if ((parent != NULL && (parent->flags & JOBJ_MTX_DIRTY_F)) || (flags & 0x00600000u) != 0 ||
            jobj->robj != 0) {
            jobj->flags |= JOBJ_MTX_DIRTY_F;
        }
    }
}

/* el árbol entero (sin entrar en los hijos de una instancia); el asm despliega cuatro niveles en línea */
void HSD_JObjCheckDependAll(HSD_JObj* jobj) {
    HSD_JObj* child;

    if (jobj == NULL) return;
    HSD_JObjCheckDepend(jobj);
    if (jobj->flags & JOBJ_INSTANCE) return;
    for (child = DP(HSD_JObj, jobj->child); child != NULL; child = DP(HSD_JObj, child->next)) {
        HSD_JObjCheckDependAll(child);
    }
}

int HSD_JObjMtxIsDirty(HSD_JObj* jobj) {
    if (jobj == NULL) __assert(lbl_80276D10, 0x25D, lbl_80276D18);
    return jobj_mtx_is_dirty(jobj);
}

void HSD_JObjSetMtxDirty(HSD_JObj* jobj) {
    if (jobj == NULL) return;
    if (jobj_mtx_is_dirty(jobj)) return;
    HSD_JObjSetMtxDirtySub(jobj);
}
#endif
