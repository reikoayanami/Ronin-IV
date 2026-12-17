/* RKO (27/09/26 12:11) — T5.25: game/gobjplink.c (0x801D7AB4-0x801D82F4, G4NJDA; decomp propio): crear, destruir y mover GObj en
 * las listas de p_link. Modos de enlace: 0 = tras el último de prioridad <= la suya (desde el final), 1 = antes del
 * primero de prioridad mayor (desde el principio), 2 = detrás de otro GObj, 3 = delante de otro GObj. C en el DOL. */
#include "game/gobj.h"
#include "sysdolphin/objalloc.h"

extern char lbl_8021BA48[0xC];   /* "gobjplink.c" */
extern char lbl_8021BA54[0x29];  /* "p_link <= HSD_GObjLibInitData.p_link_max" */
void __assert(char* file, int line, char* cond);

static inline void plink_insert_after(HSD_GObj* gobj, HSD_GObj* prev) {
    int p = gobj->p_link;

    DP_SET(gobj->prev, prev);
    if (prev != NULL) {
        gobj->next = prev->next;
        DP_SET(prev->next, gobj);
    } else {
        gobj->next = GARR(lbl_80277AA4, p);
        DP_SET(GARR(lbl_80277AA4, p), gobj);
    }
    if (gobj->next != 0) {
        DP_SET(DP(HSD_GObj, gobj->next)->prev, gobj);
    } else {
        DP_SET(GARR(lbl_80277AA0, p), gobj);
    }
}

/* enlace según el modo (macro: MWCC no inlinea una función con este switch) */
#define PLINK_LINK(type, gobj, other)                                                                              \
    do {                                                                                                           \
        HSD_GObj* q_;                                                                                              \
        switch (type) {                                                                                            \
        case 0:                                                                                                    \
            for (q_ = DP(HSD_GObj, GARR(lbl_80277AA0, (gobj)->p_link));                                            \
                 q_ != NULL && q_->p_priority > (gobj)->p_priority; q_ = DP(HSD_GObj, q_->prev)) {                 \
            }                                                                                                      \
            plink_insert_after((gobj), q_);                                                                        \
            break;                                                                                                 \
        case 1:                                                                                                    \
            for (q_ = DP(HSD_GObj, GARR(lbl_80277AA4, (gobj)->p_link));                                            \
                 q_ != NULL && q_->p_priority < (gobj)->p_priority; q_ = DP(HSD_GObj, q_->next)) {                 \
            }                                                                                                      \
            plink_insert_after((gobj), q_ != NULL ? DP(HSD_GObj, q_->prev)                                         \
                                                  : DP(HSD_GObj, GARR(lbl_80277AA0, (gobj)->p_link)));             \
            break;                                                                                                 \
        case 2:                                                                                                    \
            plink_insert_after((gobj), (other));                                                                   \
            break;                                                                                                 \
        case 3:                                                                                                    \
            plink_insert_after((gobj), DP(HSD_GObj, (other)->prev));                                               \
            break;                                                                                                 \
        }                                                                                                          \
    } while (0)

static inline void plink_unlink(HSD_GObj* gobj) {
    if (gobj->prev != 0) {
        DP(HSD_GObj, gobj->prev)->next = gobj->next;
    } else {
        GARR(lbl_80277AA4, gobj->p_link) = gobj->next;
    }
    if (gobj->next != 0) {
        DP(HSD_GObj, gobj->next)->prev = gobj->prev;
    } else {
        GARR(lbl_80277AA0, gobj->p_link) = gobj->prev;
    }
}

#if defined(__MWERKS__)
/* NONMATCHING en C: solo reparto de registros tras el tope de 15 min. El DOL usa el asm original; el port, el C. */
asm HSD_GObj* HSD_GObjLibInitData(int type, u16 classifier, u8 p_link, u8 priority, HSD_GObj* other) {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    addi r11, r1, 0x20
    bl _savegpr_27
    mr r29, r5
    lbz r0, lbl_80277A80(r13)
    clrlwi r5, r5, 24
    mr r27, r3
    cmplw r5, r0
    mr r28, r4
    mr r30, r6
    mr r31, r7
    ble lbl_801D7B04
    lis r3, lbl_8021BA48@ha
    lis r5, lbl_8021BA54@ha
    addi r3, r3, lbl_8021BA48@l
    li r4, 0xa8
    addi r5, r5, lbl_8021BA54@l
    bl __assert
lbl_801D7B04:
    lis r3, lbl_8024DB50@ha
    addi r3, r3, lbl_8024DB50@l
    bl HSD_ObjAlloc
    cmplwi r3, 0x0
    bne lbl_801D7B20
    li r3, 0x0
    b lbl_801D7D70
lbl_801D7B20:
    sth r28, 0x0(r3)
    li r4, 0xff
    li r0, 0x0
    cmpwi r27, 0x2
    stb r29, 0x2(r3)
    stb r4, 0x3(r3)
    stb r30, 0x4(r3)
    stb r0, 0x5(r3)
    stb r4, 0x6(r3)
    stb r4, 0x7(r3)
    stw r0, 0x14(r3)
    stw r0, 0x10(r3)
    stw r0, 0x18(r3)
    stw r0, 0x1c(r3)
    stw r0, 0x24(r3)
    stw r0, 0x20(r3)
    stw r0, 0x28(r3)
    stw r0, 0x2c(r3)
    stw r0, 0x30(r3)
    beq lbl_801D7CB8
    bge lbl_801D7B84
    cmpwi r27, 0x0
    beq lbl_801D7B90
    bge lbl_801D7C18
    b lbl_801D7D70
lbl_801D7B84:
    cmpwi r27, 0x4
    bge lbl_801D7D70
    b lbl_801D7D14
lbl_801D7B90:
    lbz r6, 0x2(r3)
    lwz r4, lbl_80277AA0(r13)
    rlwinm r0, r6, 2, 22, 29
    lwzx r5, r4, r0
    b lbl_801D7BA8
lbl_801D7BA4:
    lwz r5, 0xc(r5)
lbl_801D7BA8:
    cmplwi r5, 0x0
    beq lbl_801D7BC0
    lbz r4, 0x4(r5)
    lbz r0, 0x4(r3)
    cmplw r4, r0
    bgt lbl_801D7BA4
lbl_801D7BC0:
    cmplwi r5, 0x0
    stw r5, 0xc(r3)
    beq lbl_801D7BDC
    lwz r0, 0x8(r5)
    stw r0, 0x8(r3)
    stw r3, 0x8(r5)
    b lbl_801D7BF4
lbl_801D7BDC:
    lwz r4, lbl_80277AA4(r13)
    slwi r5, r6, 2
    lwzx r0, r4, r5
    stw r0, 0x8(r3)
    lwz r4, lbl_80277AA4(r13)
    stwx r3, r4, r5
lbl_801D7BF4:
    lwz r4, 0x8(r3)
    cmplwi r4, 0x0
    beq lbl_801D7C08
    stw r3, 0xc(r4)
    b lbl_801D7D70
lbl_801D7C08:
    lwz r4, lbl_80277AA0(r13)
    slwi r0, r6, 2
    stwx r3, r4, r0
    b lbl_801D7D70
lbl_801D7C18:
    lbz r7, 0x2(r3)
    lwz r4, lbl_80277AA4(r13)
    rlwinm r6, r7, 2, 22, 29
    lwzx r5, r4, r6
    b lbl_801D7C30
lbl_801D7C2C:
    lwz r5, 0x8(r5)
lbl_801D7C30:
    cmplwi r5, 0x0
    beq lbl_801D7C48
    lbz r4, 0x4(r5)
    lbz r0, 0x4(r3)
    cmplw r4, r0
    blt lbl_801D7C2C
lbl_801D7C48:
    cmplwi r5, 0x0
    beq lbl_801D7C58
    lwz r4, 0xc(r5)
    b lbl_801D7C60
lbl_801D7C58:
    lwz r4, lbl_80277AA0(r13)
    lwzx r4, r4, r6
lbl_801D7C60:
    cmplwi r4, 0x0
    stw r4, 0xc(r3)
    beq lbl_801D7C7C
    lwz r0, 0x8(r4)
    stw r0, 0x8(r3)
    stw r3, 0x8(r4)
    b lbl_801D7C94
lbl_801D7C7C:
    lwz r4, lbl_80277AA4(r13)
    slwi r5, r7, 2
    lwzx r0, r4, r5
    stw r0, 0x8(r3)
    lwz r4, lbl_80277AA4(r13)
    stwx r3, r4, r5
lbl_801D7C94:
    lwz r4, 0x8(r3)
    cmplwi r4, 0x0
    beq lbl_801D7CA8
    stw r3, 0xc(r4)
    b lbl_801D7D70
lbl_801D7CA8:
    lwz r4, lbl_80277AA0(r13)
    slwi r0, r7, 2
    stwx r3, r4, r0
    b lbl_801D7D70
lbl_801D7CB8:
    lbz r5, 0x2(r3)
    cmplwi r31, 0x0
    stw r31, 0xc(r3)
    beq lbl_801D7CD8
    lwz r0, 0x8(r31)
    stw r0, 0x8(r3)
    stw r3, 0x8(r31)
    b lbl_801D7CF0
lbl_801D7CD8:
    lwz r4, lbl_80277AA4(r13)
    slwi r6, r5, 2
    lwzx r0, r4, r6
    stw r0, 0x8(r3)
    lwz r4, lbl_80277AA4(r13)
    stwx r3, r4, r6
lbl_801D7CF0:
    lwz r4, 0x8(r3)
    cmplwi r4, 0x0
    beq lbl_801D7D04
    stw r3, 0xc(r4)
    b lbl_801D7D70
lbl_801D7D04:
    lwz r4, lbl_80277AA0(r13)
    slwi r0, r5, 2
    stwx r3, r4, r0
    b lbl_801D7D70
lbl_801D7D14:
    lwz r4, 0xc(r31)
    lbz r5, 0x2(r3)
    cmplwi r4, 0x0
    stw r4, 0xc(r3)
    beq lbl_801D7D38
    lwz r0, 0x8(r4)
    stw r0, 0x8(r3)
    stw r3, 0x8(r4)
    b lbl_801D7D50
lbl_801D7D38:
    lwz r4, lbl_80277AA4(r13)
    slwi r6, r5, 2
    lwzx r0, r4, r6
    stw r0, 0x8(r3)
    lwz r4, lbl_80277AA4(r13)
    stwx r3, r4, r6
lbl_801D7D50:
    lwz r4, 0x8(r3)
    cmplwi r4, 0x0
    beq lbl_801D7D64
    stw r3, 0xc(r4)
    b lbl_801D7D70
lbl_801D7D64:
    lwz r4, lbl_80277AA0(r13)
    slwi r0, r5, 2
    stwx r3, r4, r0
lbl_801D7D70:
    addi r11, r1, 0x20
    bl _restgpr_27
    lwz r0, 0x24(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}
#else
HSD_GObj* HSD_GObjLibInitData(int type, u16 classifier, u8 p_link, u8 priority, HSD_GObj* other) {
    HSD_GObj* gobj;

    if (p_link > lbl_80277A80.p_link_max) {
        __assert(lbl_8021BA48, 0xA8, lbl_8021BA54);
    }
    gobj = (HSD_GObj*)HSD_ObjAlloc(&lbl_8024DB50);
    if (gobj == NULL) {
        return NULL;
    }
    gobj->classifier = classifier;
    gobj->p_link = p_link;
    gobj->gx_link = 0xFF;
    gobj->p_priority = priority;
    gobj->render_priority = 0;
    gobj->obj_kind = 0xFF;
    gobj->user_data_kind = 0xFF;
    gobj->prev_gx = 0;
    gobj->next_gx = 0;
    gobj->proc = 0;
    gobj->render_cb = 0;
    gobj->gxlink_prios = 0;
    gobj->hsd_obj = 0;
    gobj->user_data = 0;
    gobj->user_data_remove = 0;
    PLINK_LINK(type, gobj, other);
    return gobj;
}
#endif

HSD_GObj* fn_801D7D88(u16 classifier, u8 p_link, u8 priority) {
    return HSD_GObjLibInitData(0, classifier, p_link, priority, NULL);
}

HSD_GObj* fn_801D7DC4(u16 classifier, u8 p_link, u8 priority) {
    return HSD_GObjLibInitData(1, classifier, p_link, priority, NULL);
}

HSD_GObj* fn_801D7E00(u16 classifier, HSD_GObj* other) {
    return HSD_GObjLibInitData(2, classifier, other->p_link, other->p_priority, other);
}

HSD_GObj* fn_801D7E34(u16 classifier, HSD_GObj* other) {
    return HSD_GObjLibInitData(3, classifier, other->p_link, other->p_priority, other);
}

void fn_801D7E68(HSD_GObj* gobj) {
    if (!lbl_8024DBA8.running && gobj == GVP(HSD_GObj, lbl_80277A94)) {
        lbl_8024DBA8.destroy = 1;
        return;
    }
    fn_801D8FB4(gobj);
    fn_801D8EDC(gobj);
    fn_801D7944(gobj);
    if (gobj->gx_link != 0xFF) {
        fn_801D87D0(gobj);
    }
    plink_unlink(gobj);
    HSD_ObjFree(&lbl_8024DB50, gobj);
}

#if defined(__MWERKS__)
/* NONMATCHING en C: solo reparto de registros tras el tope de 15 min. El DOL usa el asm original; el port, el C. */
asm void fn_801D7F50(int type, HSD_GObj* gobj, u8 p_link, u8 priority, HSD_GObj* other) {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    stw r0, 0x34(r1)
    addi r11, r1, 0x30
    bl _savegpr_25
    mr r28, r5
    lbz r0, lbl_80277A80(r13)
    clrlwi r5, r5, 24
    mr r26, r3
    cmplw r5, r0
    mr r27, r4
    mr r29, r6
    mr r30, r7
    ble lbl_801D7FA0
    lis r3, lbl_8021BA48@ha
    lis r5, lbl_8021BA54@ha
    addi r3, r3, lbl_8021BA48@l
    li r4, 0x19f
    addi r5, r5, lbl_8021BA54@l
    bl __assert
lbl_801D7FA0:
    lis r3, lbl_8024DBA8@ha
    addi r4, r3, lbl_8024DBA8@l
    lbz r3, 0x0(r4)
    extrwi. r0, r3, 1, 24
    bne lbl_801D7FE0
    lwz r0, lbl_80277A94(r13)
    cmplw r27, r0
    bne lbl_801D7FE0
    li r0, 0x1
    stw r26, 0x4(r4)
    rlwimi r3, r0, 4, 27, 27
    stb r3, 0x0(r4)
    stb r28, 0x8(r4)
    stb r29, 0x9(r4)
    stw r30, 0xc(r4)
    b lbl_801D82DC
lbl_801D7FE0:
    lwz r25, 0x18(r27)
    li r31, 0x0
    b lbl_801D8004
lbl_801D7FEC:
    mr r3, r25
    bl fn_801D765C
    lwz r0, 0x0(r25)
    stw r31, 0x0(r25)
    mr r31, r25
    mr r25, r0
lbl_801D8004:
    cmplwi r25, 0x0
    bne lbl_801D7FEC
    li r0, 0x0
    stw r0, 0x18(r27)
    lwz r3, 0xc(r27)
    cmplwi r3, 0x0
    beq lbl_801D802C
    lwz r0, 0x8(r27)
    stw r0, 0x8(r3)
    b lbl_801D8040
lbl_801D802C:
    lbz r0, 0x2(r27)
    lwz r4, 0x8(r27)
    lwz r3, lbl_80277AA4(r13)
    slwi r0, r0, 2
    stwx r4, r3, r0
lbl_801D8040:
    lwz r3, 0x8(r27)
    cmplwi r3, 0x0
    beq lbl_801D8058
    lwz r0, 0xc(r27)
    stw r0, 0xc(r3)
    b lbl_801D806C
lbl_801D8058:
    lbz r0, 0x2(r27)
    lwz r4, 0xc(r27)
    lwz r3, lbl_80277AA0(r13)
    slwi r0, r0, 2
    stwx r4, r3, r0
lbl_801D806C:
    stb r28, 0x2(r27)
    cmpwi r26, 0x2
    stb r29, 0x4(r27)
    beq lbl_801D81C4
    bge lbl_801D8090
    cmpwi r26, 0x0
    beq lbl_801D809C
    bge lbl_801D8124
    b lbl_801D827C
lbl_801D8090:
    cmpwi r26, 0x4
    bge lbl_801D827C
    b lbl_801D8220
lbl_801D809C:
    lbz r5, 0x2(r27)
    lwz r3, lbl_80277AA0(r13)
    rlwinm r0, r5, 2, 22, 29
    lwzx r4, r3, r0
    b lbl_801D80B4
lbl_801D80B0:
    lwz r4, 0xc(r4)
lbl_801D80B4:
    cmplwi r4, 0x0
    beq lbl_801D80CC
    lbz r3, 0x4(r4)
    lbz r0, 0x4(r27)
    cmplw r3, r0
    bgt lbl_801D80B0
lbl_801D80CC:
    cmplwi r4, 0x0
    stw r4, 0xc(r27)
    beq lbl_801D80E8
    lwz r0, 0x8(r4)
    stw r0, 0x8(r27)
    stw r27, 0x8(r4)
    b lbl_801D8100
lbl_801D80E8:
    lwz r3, lbl_80277AA4(r13)
    slwi r4, r5, 2
    lwzx r0, r3, r4
    stw r0, 0x8(r27)
    lwz r3, lbl_80277AA4(r13)
    stwx r27, r3, r4
lbl_801D8100:
    lwz r3, 0x8(r27)
    cmplwi r3, 0x0
    beq lbl_801D8114
    stw r27, 0xc(r3)
    b lbl_801D827C
lbl_801D8114:
    lwz r3, lbl_80277AA0(r13)
    slwi r0, r5, 2
    stwx r27, r3, r0
    b lbl_801D827C
lbl_801D8124:
    lbz r6, 0x2(r27)
    lwz r3, lbl_80277AA4(r13)
    rlwinm r5, r6, 2, 22, 29
    lwzx r4, r3, r5
    b lbl_801D813C
lbl_801D8138:
    lwz r4, 0x8(r4)
lbl_801D813C:
    cmplwi r4, 0x0
    beq lbl_801D8154
    lbz r3, 0x4(r4)
    lbz r0, 0x4(r27)
    cmplw r3, r0
    blt lbl_801D8138
lbl_801D8154:
    cmplwi r4, 0x0
    beq lbl_801D8164
    lwz r3, 0xc(r4)
    b lbl_801D816C
lbl_801D8164:
    lwz r3, lbl_80277AA0(r13)
    lwzx r3, r3, r5
lbl_801D816C:
    cmplwi r3, 0x0
    stw r3, 0xc(r27)
    beq lbl_801D8188
    lwz r0, 0x8(r3)
    stw r0, 0x8(r27)
    stw r27, 0x8(r3)
    b lbl_801D81A0
lbl_801D8188:
    lwz r3, lbl_80277AA4(r13)
    slwi r4, r6, 2
    lwzx r0, r3, r4
    stw r0, 0x8(r27)
    lwz r3, lbl_80277AA4(r13)
    stwx r27, r3, r4
lbl_801D81A0:
    lwz r3, 0x8(r27)
    cmplwi r3, 0x0
    beq lbl_801D81B4
    stw r27, 0xc(r3)
    b lbl_801D827C
lbl_801D81B4:
    lwz r3, lbl_80277AA0(r13)
    slwi r0, r6, 2
    stwx r27, r3, r0
    b lbl_801D827C
lbl_801D81C4:
    lbz r4, 0x2(r27)
    cmplwi r30, 0x0
    stw r30, 0xc(r27)
    beq lbl_801D81E4
    lwz r0, 0x8(r30)
    stw r0, 0x8(r27)
    stw r27, 0x8(r30)
    b lbl_801D81FC
lbl_801D81E4:
    lwz r3, lbl_80277AA4(r13)
    slwi r5, r4, 2
    lwzx r0, r3, r5
    stw r0, 0x8(r27)
    lwz r3, lbl_80277AA4(r13)
    stwx r27, r3, r5
lbl_801D81FC:
    lwz r3, 0x8(r27)
    cmplwi r3, 0x0
    beq lbl_801D8210
    stw r27, 0xc(r3)
    b lbl_801D827C
lbl_801D8210:
    lwz r3, lbl_80277AA0(r13)
    slwi r0, r4, 2
    stwx r27, r3, r0
    b lbl_801D827C
lbl_801D8220:
    lwz r3, 0xc(r30)
    lbz r4, 0x2(r27)
    cmplwi r3, 0x0
    stw r3, 0xc(r27)
    beq lbl_801D8244
    lwz r0, 0x8(r3)
    stw r0, 0x8(r27)
    stw r27, 0x8(r3)
    b lbl_801D825C
lbl_801D8244:
    lwz r3, lbl_80277AA4(r13)
    slwi r5, r4, 2
    lwzx r0, r3, r5
    stw r0, 0x8(r27)
    lwz r3, lbl_80277AA4(r13)
    stwx r27, r3, r5
lbl_801D825C:
    lwz r3, 0x8(r27)
    cmplwi r3, 0x0
    beq lbl_801D8270
    stw r27, 0xc(r3)
    b lbl_801D827C
lbl_801D8270:
    lwz r3, lbl_80277AA0(r13)
    slwi r0, r4, 2
    stwx r27, r3, r0
lbl_801D827C:
    lwz r4, lbl_80277AB4(r13)
    li r3, 0x2
    cmpwi r4, 0x0
    beq lbl_801D8290
    subi r3, r4, 0x1
lbl_801D8290:
    cmpwi r3, 0x0
    li r27, 0x2
    beq lbl_801D82A0
    subi r27, r3, 0x1
lbl_801D82A0:
    mr r28, r31
    clrlwi r26, r3, 24
    b lbl_801D82D4
lbl_801D82AC:
    lwz r29, 0x0(r28)
    mr r3, r28
    bl fn_801D7510
    lbz r3, 0xd(r28)
    extrwi r0, r3, 2, 26
    cmpw r0, r27
    bne lbl_801D82D0
    rlwimi r3, r26, 4, 26, 27
    stb r3, 0xd(r28)
lbl_801D82D0:
    mr r28, r29
lbl_801D82D4:
    cmplwi r28, 0x0
    bne lbl_801D82AC
lbl_801D82DC:
    addi r11, r1, 0x30
    bl _restgpr_25
    lwz r0, 0x34(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}
#else
void fn_801D7F50(int type, HSD_GObj* gobj, u8 p_link, u8 priority, HSD_GObj* other) {
    HSD_GObjProc* proc;
    HSD_GObjProc* next;
    HSD_GObjProc* list;
    s32 cur;
    s32 prev;

    if (p_link > lbl_80277A80.p_link_max) {
        __assert(lbl_8021BA48, 0x19F, lbl_8021BA54);
    }
    if (!lbl_8024DBA8.running && gobj == GVP(HSD_GObj, lbl_80277A94)) {
        lbl_8024DBA8.type = type;
        lbl_8024DBA8.move = 1;
        lbl_8024DBA8.p_link = p_link;
        lbl_8024DBA8.priority = priority;
        DP_SET(lbl_8024DBA8.other, other);
        return;
    }
    /* sacar los procesos (quedan en orden inverso) */
    list = NULL;
    for (proc = DP(HSD_GObjProc, gobj->proc); proc != NULL; proc = next) {
        fn_801D765C(proc);
        next = DP(HSD_GObjProc, proc->child);
        DP_SET(proc->child, list);
        list = proc;
    }
    gobj->proc = 0;
    plink_unlink(gobj);
    gobj->p_link = p_link;
    gobj->p_priority = priority;
    PLINK_LINK(type, gobj, other);
    /* volver a enlazarlos; si ya habían corrido este frame, siguen marcados como corridos */
    cur = 2;
    if (lbl_80277AB4 != 0) {
        cur = lbl_80277AB4 - 1;
    }
    prev = 2;
    if (cur != 0) {
        prev = cur - 1;
    }
    for (proc = list; proc != NULL; proc = next) {
        next = DP(HSD_GObjProc, proc->child);
        fn_801D7510(proc);
        if (proc->skip == prev) {
            proc->skip = cur;
        }
    }
}
#endif
