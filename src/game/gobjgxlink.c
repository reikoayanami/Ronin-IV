/* RKO (27/09/26 12:13) — T5.25: game/gobjgxlink.c (0x801D82F4-0x801D8DF0, G4NJDA; decomp propio): listas de dibujo de los GObj
 * (gx_link, ordenadas por prioridad de render; el gx_link máximo + 1 es una lista aparte). Mismos modos de enlace que
 * los p_link (0 desde el final, 1 desde el principio, 2 detrás de otro, 3 delante de otro). C en el DOL. */
#include "game/gobj.h"

extern char lbl_8021BA80[0xD];   /* "gobjgxlink.c" */
extern char lbl_8021BA90[0x2B];  /* "gx_link <= HSD_GObjLibInitData.gx_link_max" */
extern char lbl_8021BABC[0x26];  /* "gobj->gx_link != HSD_GOBJ_GXLINK_NONE" */
void __assert(char* file, int line, char* cond);

static inline void gx_insert_after(HSD_GObj* gobj, HSD_GObj* prev) {
    DP_SET(gobj->prev_gx, prev);
    if (prev != NULL) {
        gobj->next_gx = prev->next_gx;
        DP_SET(prev->next_gx, gobj);
    } else {
        gobj->next_gx = GARR(lbl_80277A9C, gobj->gx_link);
        DP_SET(GARR(lbl_80277A9C, gobj->gx_link), gobj);
    }
    if (gobj->next_gx != 0) {
        DP_SET(DP(HSD_GObj, gobj->next_gx)->prev_gx, gobj);
    } else {
        DP_SET(GARR(lbl_80277A98, gobj->gx_link), gobj);
    }
}

/* macro: MWCC no inlinea una función con este switch */
#define GX_LINK(type, gobj, other)                                                                                 \
    do {                                                                                                           \
        HSD_GObj* q_;                                                                                              \
        switch (type) {                                                                                            \
        case 0:                                                                                                    \
            for (q_ = DP(HSD_GObj, GARR(lbl_80277A98, (gobj)->gx_link));                                           \
                 q_ != NULL && q_->render_priority > (gobj)->render_priority; q_ = DP(HSD_GObj, q_->prev_gx)) {    \
            }                                                                                                      \
            gx_insert_after((gobj), q_);                                                                           \
            break;                                                                                                 \
        case 1:                                                                                                    \
            for (q_ = DP(HSD_GObj, GARR(lbl_80277A9C, (gobj)->gx_link));                                           \
                 q_ != NULL && q_->render_priority < (gobj)->render_priority; q_ = DP(HSD_GObj, q_->next_gx)) {    \
            }                                                                                                      \
            gx_insert_after((gobj), q_ != NULL ? DP(HSD_GObj, q_->prev_gx)                                         \
                                               : DP(HSD_GObj, GARR(lbl_80277A98, (gobj)->gx_link)));               \
            break;                                                                                                 \
        case 2:                                                                                                    \
            gx_insert_after((gobj), (other));                                                                      \
            break;                                                                                                 \
        case 3:                                                                                                    \
            gx_insert_after((gobj), DP(HSD_GObj, (other)->prev_gx));                                               \
            break;                                                                                                 \
        }                                                                                                          \
    } while (0)

static inline void gx_unlink(HSD_GObj* gobj) {
    if (gobj->gx_link == 0xFF) {
        __assert(lbl_8021BA80, 0x19F, lbl_8021BABC);
    }
    if (gobj->prev_gx != 0) {
        DP(HSD_GObj, gobj->prev_gx)->next_gx = gobj->next_gx;
    } else {
        GARR(lbl_80277A9C, gobj->gx_link) = gobj->next_gx;
    }
    if (gobj->next_gx != 0) {
        DP(HSD_GObj, gobj->next_gx)->prev_gx = gobj->prev_gx;
    } else {
        GARR(lbl_80277A98, gobj->gx_link) = gobj->prev_gx;
    }
    gobj->gx_link = 0xFF;
    gobj->render_priority = 0;
    gobj->prev_gx = 0;
    gobj->next_gx = 0;
}

#if defined(__MWERKS__)
/* NONMATCHING en C: el índice del gx_link cambia de tipo entre ramas (int/u8); 107-110 palabras. El DOL usa el asm original; el port, el C. */
asm HSD_GObj* fn_801D82F4(int type, HSD_GObj* gobj, void* cb, u8 gx_link, u8 priority, HSD_GObj* other) {
    nofralloc
    stw r5, 0x1c(r4)
    cmpwi r3, 0x2
    stb r6, 0x3(r4)
    stb r7, 0x5(r4)
    beq lbl_801D8458
    bge lbl_801D831C
    cmpwi r3, 0x0
    beq lbl_801D8328
    bge lbl_801D83B4
    b lbl_801D8518
lbl_801D831C:
    cmpwi r3, 0x4
    bge lbl_801D8518
    b lbl_801D84B8
lbl_801D8328:
    lbz r6, 0x3(r4)
    lwz r3, lbl_80277A98(r13)
    rlwinm r0, r6, 2, 22, 29
    lwzx r5, r3, r0
    b lbl_801D8340
lbl_801D833C:
    lwz r5, 0x14(r5)
lbl_801D8340:
    cmplwi r5, 0x0
    beq lbl_801D8358
    lbz r3, 0x5(r5)
    lbz r0, 0x5(r4)
    cmplw r3, r0
    bgt lbl_801D833C
lbl_801D8358:
    cmplwi r5, 0x0
    stw r5, 0x14(r4)
    beq lbl_801D8374
    lwz r0, 0x10(r5)
    stw r0, 0x10(r4)
    stw r4, 0x10(r5)
    b lbl_801D838C
lbl_801D8374:
    lwz r3, lbl_80277A9C(r13)
    slwi r5, r6, 2
    lwzx r0, r3, r5
    stw r0, 0x10(r4)
    lwz r3, lbl_80277A9C(r13)
    stwx r4, r3, r5
lbl_801D838C:
    lwz r3, 0x10(r4)
    cmplwi r3, 0x0
    beq lbl_801D83A0
    stw r4, 0x14(r3)
    b lbl_801D8518
lbl_801D83A0:
    lbz r0, 0x3(r4)
    lwz r3, lbl_80277A98(r13)
    slwi r0, r0, 2
    stwx r4, r3, r0
    b lbl_801D8518
lbl_801D83B4:
    lbz r7, 0x3(r4)
    lwz r3, lbl_80277A9C(r13)
    rlwinm r6, r7, 2, 22, 29
    lwzx r5, r3, r6
    b lbl_801D83CC
lbl_801D83C8:
    lwz r5, 0x10(r5)
lbl_801D83CC:
    cmplwi r5, 0x0
    beq lbl_801D83E4
    lbz r3, 0x5(r5)
    lbz r0, 0x5(r4)
    cmplw r3, r0
    blt lbl_801D83C8
lbl_801D83E4:
    cmplwi r5, 0x0
    beq lbl_801D83F4
    lwz r3, 0x14(r5)
    b lbl_801D83FC
lbl_801D83F4:
    lwz r3, lbl_80277A98(r13)
    lwzx r3, r3, r6
lbl_801D83FC:
    cmplwi r3, 0x0
    stw r3, 0x14(r4)
    beq lbl_801D8418
    lwz r0, 0x10(r3)
    stw r0, 0x10(r4)
    stw r4, 0x10(r3)
    b lbl_801D8430
lbl_801D8418:
    lwz r3, lbl_80277A9C(r13)
    slwi r5, r7, 2
    lwzx r0, r3, r5
    stw r0, 0x10(r4)
    lwz r3, lbl_80277A9C(r13)
    stwx r4, r3, r5
lbl_801D8430:
    lwz r3, 0x10(r4)
    cmplwi r3, 0x0
    beq lbl_801D8444
    stw r4, 0x14(r3)
    b lbl_801D8518
lbl_801D8444:
    lbz r0, 0x3(r4)
    lwz r3, lbl_80277A98(r13)
    slwi r0, r0, 2
    stwx r4, r3, r0
    b lbl_801D8518
lbl_801D8458:
    lbz r0, 0x3(r4)
    cmplwi r8, 0x0
    stw r8, 0x14(r4)
    beq lbl_801D8478
    lwz r0, 0x10(r8)
    stw r0, 0x10(r4)
    stw r4, 0x10(r8)
    b lbl_801D8490
lbl_801D8478:
    lwz r3, lbl_80277A9C(r13)
    slwi r5, r0, 2
    lwzx r0, r3, r5
    stw r0, 0x10(r4)
    lwz r3, lbl_80277A9C(r13)
    stwx r4, r3, r5
lbl_801D8490:
    lwz r3, 0x10(r4)
    cmplwi r3, 0x0
    beq lbl_801D84A4
    stw r4, 0x14(r3)
    b lbl_801D8518
lbl_801D84A4:
    lbz r0, 0x3(r4)
    lwz r3, lbl_80277A98(r13)
    slwi r0, r0, 2
    stwx r4, r3, r0
    b lbl_801D8518
lbl_801D84B8:
    lwz r3, 0x14(r8)
    lbz r0, 0x3(r4)
    cmplwi r3, 0x0
    stw r3, 0x14(r4)
    beq lbl_801D84DC
    lwz r0, 0x10(r3)
    stw r0, 0x10(r4)
    stw r4, 0x10(r3)
    b lbl_801D84F4
lbl_801D84DC:
    lwz r3, lbl_80277A9C(r13)
    slwi r5, r0, 2
    lwzx r0, r3, r5
    stw r0, 0x10(r4)
    lwz r3, lbl_80277A9C(r13)
    stwx r4, r3, r5
lbl_801D84F4:
    lwz r3, 0x10(r4)
    cmplwi r3, 0x0
    beq lbl_801D8508
    stw r4, 0x14(r3)
    b lbl_801D8518
lbl_801D8508:
    lbz r0, 0x3(r4)
    lwz r3, lbl_80277A98(r13)
    slwi r0, r0, 2
    stwx r4, r3, r0
lbl_801D8518:
    mr r3, r4
    blr
}
#else
HSD_GObj* fn_801D82F4(int type, HSD_GObj* gobj, void* cb, u8 gx_link, u8 priority, HSD_GObj* other) {
    gobj->render_cb = GA_RAW(cb);
    gobj->gx_link = gx_link;
    gobj->render_priority = priority;
    GX_LINK(type, gobj, other);
    return gobj;
}
#endif

void fn_801D8520(HSD_GObj* gobj, void* cb, u8 gx_link, u8 priority) {
    if (gx_link > lbl_80277A80.gx_link_max) {
        __assert(lbl_8021BA80, 0xA7, lbl_8021BA90);
    }
    fn_801D82F4(0, gobj, cb, gx_link, priority, NULL);
}

void fn_801D85B4(HSD_GObj* gobj, void* cb, u8 gx_link, u8 priority) {
    if (gx_link > lbl_80277A80.gx_link_max) {
        __assert(lbl_8021BA80, 0xCD, lbl_8021BA90);
    }
    fn_801D82F4(1, gobj, cb, gx_link, priority, NULL);
}

void fn_801D8648(HSD_GObj* gobj, void* cb, HSD_GObj* other) {
    fn_801D82F4(2, gobj, cb, other->gx_link, other->render_priority, other);
}

void fn_801D8680(HSD_GObj* gobj, void* cb, HSD_GObj* other) {
    fn_801D82F4(3, gobj, cb, other->gx_link, other->render_priority, other);
}

void fn_801D86B8(HSD_GObj* gobj, void* cb, u8 priority) {
    fn_801D82F4(0, gobj, cb, lbl_80277A80.gx_link_max + 1, priority, NULL);
}

void fn_801D8700(HSD_GObj* gobj, void* cb, u8 priority) {
    fn_801D82F4(1, gobj, cb, lbl_80277A80.gx_link_max + 1, priority, NULL);
}

void fn_801D8748(HSD_GObj* gobj, void* cb, HSD_GObj* other) {
    fn_801D82F4(2, gobj, cb, lbl_80277A80.gx_link_max + 1, other->render_priority, other);
}

void fn_801D878C(HSD_GObj* gobj, void* cb, HSD_GObj* other) {
    fn_801D82F4(3, gobj, cb, lbl_80277A80.gx_link_max + 1, other->render_priority, other);
}

void fn_801D87D0(HSD_GObj* gobj) {
    gx_unlink(gobj);
}

#if defined(__MWERKS__)
/* NONMATCHING en C: el índice del gx_link cambia de tipo entre ramas (int/u8); 107-110 palabras. El DOL usa el asm original; el port, el C. */
asm void fn_801D888C(int type, HSD_GObj* gobj, u8 gx_link, u8 priority, HSD_GObj* other) {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    addi r11, r1, 0x20
    bl _savegpr_27
    mr r28, r4
    mr r27, r3
    lbz r0, 0x3(r4)
    mr r29, r5
    mr r30, r6
    mr r31, r7
    cmplwi r0, 0xff
    bne lbl_801D88D8
    lis r3, lbl_8021BA80@ha
    lis r5, lbl_8021BABC@ha
    addi r3, r3, lbl_8021BA80@l
    li r4, 0x19f
    addi r5, r5, lbl_8021BABC@l
    bl __assert
lbl_801D88D8:
    lwz r3, 0x14(r28)
    cmplwi r3, 0x0
    beq lbl_801D88F0
    lwz r0, 0x10(r28)
    stw r0, 0x10(r3)
    b lbl_801D8904
lbl_801D88F0:
    lbz r0, 0x3(r28)
    lwz r4, 0x10(r28)
    lwz r3, lbl_80277A9C(r13)
    slwi r0, r0, 2
    stwx r4, r3, r0
lbl_801D8904:
    lwz r3, 0x10(r28)
    cmplwi r3, 0x0
    beq lbl_801D891C
    lwz r0, 0x14(r28)
    stw r0, 0x14(r3)
    b lbl_801D8930
lbl_801D891C:
    lbz r0, 0x3(r28)
    lwz r4, 0x14(r28)
    lwz r3, lbl_80277A98(r13)
    slwi r0, r0, 2
    stwx r4, r3, r0
lbl_801D8930:
    li r3, 0xff
    li r0, 0x0
    stb r3, 0x3(r28)
    cmpwi r27, 0x2
    stb r0, 0x5(r28)
    stw r0, 0x14(r28)
    stw r0, 0x10(r28)
    stb r29, 0x3(r28)
    stb r30, 0x5(r28)
    beq lbl_801D8AA8
    bge lbl_801D896C
    cmpwi r27, 0x0
    beq lbl_801D8978
    bge lbl_801D8A04
    b lbl_801D8B68
lbl_801D896C:
    cmpwi r27, 0x4
    bge lbl_801D8B68
    b lbl_801D8B08
lbl_801D8978:
    lbz r5, 0x3(r28)
    lwz r3, lbl_80277A98(r13)
    rlwinm r0, r5, 2, 22, 29
    lwzx r4, r3, r0
    b lbl_801D8990
lbl_801D898C:
    lwz r4, 0x14(r4)
lbl_801D8990:
    cmplwi r4, 0x0
    beq lbl_801D89A8
    lbz r3, 0x5(r4)
    lbz r0, 0x5(r28)
    cmplw r3, r0
    bgt lbl_801D898C
lbl_801D89A8:
    cmplwi r4, 0x0
    stw r4, 0x14(r28)
    beq lbl_801D89C4
    lwz r0, 0x10(r4)
    stw r0, 0x10(r28)
    stw r28, 0x10(r4)
    b lbl_801D89DC
lbl_801D89C4:
    lwz r3, lbl_80277A9C(r13)
    slwi r4, r5, 2
    lwzx r0, r3, r4
    stw r0, 0x10(r28)
    lwz r3, lbl_80277A9C(r13)
    stwx r28, r3, r4
lbl_801D89DC:
    lwz r3, 0x10(r28)
    cmplwi r3, 0x0
    beq lbl_801D89F0
    stw r28, 0x14(r3)
    b lbl_801D8B68
lbl_801D89F0:
    lbz r0, 0x3(r28)
    lwz r3, lbl_80277A98(r13)
    slwi r0, r0, 2
    stwx r28, r3, r0
    b lbl_801D8B68
lbl_801D8A04:
    lbz r6, 0x3(r28)
    lwz r3, lbl_80277A9C(r13)
    rlwinm r5, r6, 2, 22, 29
    lwzx r4, r3, r5
    b lbl_801D8A1C
lbl_801D8A18:
    lwz r4, 0x10(r4)
lbl_801D8A1C:
    cmplwi r4, 0x0
    beq lbl_801D8A34
    lbz r3, 0x5(r4)
    lbz r0, 0x5(r28)
    cmplw r3, r0
    blt lbl_801D8A18
lbl_801D8A34:
    cmplwi r4, 0x0
    beq lbl_801D8A44
    lwz r3, 0x14(r4)
    b lbl_801D8A4C
lbl_801D8A44:
    lwz r3, lbl_80277A98(r13)
    lwzx r3, r3, r5
lbl_801D8A4C:
    cmplwi r3, 0x0
    stw r3, 0x14(r28)
    beq lbl_801D8A68
    lwz r0, 0x10(r3)
    stw r0, 0x10(r28)
    stw r28, 0x10(r3)
    b lbl_801D8A80
lbl_801D8A68:
    lwz r3, lbl_80277A9C(r13)
    slwi r4, r6, 2
    lwzx r0, r3, r4
    stw r0, 0x10(r28)
    lwz r3, lbl_80277A9C(r13)
    stwx r28, r3, r4
lbl_801D8A80:
    lwz r3, 0x10(r28)
    cmplwi r3, 0x0
    beq lbl_801D8A94
    stw r28, 0x14(r3)
    b lbl_801D8B68
lbl_801D8A94:
    lbz r0, 0x3(r28)
    lwz r3, lbl_80277A98(r13)
    slwi r0, r0, 2
    stwx r28, r3, r0
    b lbl_801D8B68
lbl_801D8AA8:
    lbz r0, 0x3(r28)
    cmplwi r31, 0x0
    stw r31, 0x14(r28)
    beq lbl_801D8AC8
    lwz r0, 0x10(r31)
    stw r0, 0x10(r28)
    stw r28, 0x10(r31)
    b lbl_801D8AE0
lbl_801D8AC8:
    lwz r3, lbl_80277A9C(r13)
    slwi r4, r0, 2
    lwzx r0, r3, r4
    stw r0, 0x10(r28)
    lwz r3, lbl_80277A9C(r13)
    stwx r28, r3, r4
lbl_801D8AE0:
    lwz r3, 0x10(r28)
    cmplwi r3, 0x0
    beq lbl_801D8AF4
    stw r28, 0x14(r3)
    b lbl_801D8B68
lbl_801D8AF4:
    lbz r0, 0x3(r28)
    lwz r3, lbl_80277A98(r13)
    slwi r0, r0, 2
    stwx r28, r3, r0
    b lbl_801D8B68
lbl_801D8B08:
    lwz r3, 0x14(r31)
    lbz r0, 0x3(r28)
    cmplwi r3, 0x0
    stw r3, 0x14(r28)
    beq lbl_801D8B2C
    lwz r0, 0x10(r3)
    stw r0, 0x10(r28)
    stw r28, 0x10(r3)
    b lbl_801D8B44
lbl_801D8B2C:
    lwz r3, lbl_80277A9C(r13)
    slwi r4, r0, 2
    lwzx r0, r3, r4
    stw r0, 0x10(r28)
    lwz r3, lbl_80277A9C(r13)
    stwx r28, r3, r4
lbl_801D8B44:
    lwz r3, 0x10(r28)
    cmplwi r3, 0x0
    beq lbl_801D8B58
    stw r28, 0x14(r3)
    b lbl_801D8B68
lbl_801D8B58:
    lbz r0, 0x3(r28)
    lwz r3, lbl_80277A98(r13)
    slwi r0, r0, 2
    stwx r28, r3, r0
lbl_801D8B68:
    addi r11, r1, 0x20
    bl _restgpr_27
    lwz r0, 0x24(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}
#else
void fn_801D888C(int type, HSD_GObj* gobj, u8 gx_link, u8 priority, HSD_GObj* other) {
    gx_unlink(gobj);
    gobj->gx_link = gx_link;
    gobj->render_priority = priority;
    GX_LINK(type, gobj, other);
}
#endif

void fn_801D8B80(HSD_GObj* gobj, u8 gx_link, u8 priority) {
    if (gx_link > lbl_80277A80.gx_link_max) {
        __assert(lbl_8021BA80, 0x1F7, lbl_8021BA90);
    }
    fn_801D888C(0, gobj, gx_link, priority, NULL);
}

void fn_801D8C04(HSD_GObj* gobj, u8 gx_link, u8 priority) {
    if (gx_link > lbl_80277A80.gx_link_max) {
        __assert(lbl_8021BA80, 0x217, lbl_8021BA90);
    }
    fn_801D888C(1, gobj, gx_link, priority, NULL);
}

void fn_801D8C88(HSD_GObj* gobj, HSD_GObj* other) {
    fn_801D888C(2, gobj, other->gx_link, other->render_priority, other);
}

void fn_801D8CBC(HSD_GObj* gobj, HSD_GObj* other) {
    fn_801D888C(3, gobj, other->gx_link, other->render_priority, other);
}

void fn_801D8CF0(HSD_GObj* gobj, u8 priority) {
    fn_801D888C(0, gobj, lbl_80277A80.gx_link_max + 1, priority, NULL);
}

void fn_801D8D30(HSD_GObj* gobj, u8 priority) {
    fn_801D888C(1, gobj, lbl_80277A80.gx_link_max + 1, priority, NULL);
}

void fn_801D8D70(HSD_GObj* gobj, HSD_GObj* other) {
    fn_801D888C(2, gobj, lbl_80277A80.gx_link_max + 1, other->render_priority, other);
}

void fn_801D8DB0(HSD_GObj* gobj, HSD_GObj* other) {
    fn_801D888C(3, gobj, lbl_80277A80.gx_link_max + 1, other->render_priority, other);
}
