/* RKO (27/09/26 10:50) — T5.23: game/model.c, TU PARCIAL (0x8006C0E8-0x8006C538, G4NJDA; nombre propio): modelos 3D
 * del juego. fn_8006C0E8 carga un .dat con LoadObj, construye el JObj del modelo `idx` de su escena
 * (HSD_JObjLoadJoint), reserva el modelo (0x134 B + 0xB4 por hueco de animación, según las tablas del .jcv), lo mete en
 * la lista global de modelos (lbl_80228FF8: cuenta + centinela incrustado, como la caché de objetos) y, con el flag
 * 0x20, crea un segundo modelo gemelo. El resto: cuenta de modelos de una escena, recorrer/buscar/quitar de la lista.
 * C en el DOL. */
#include "game/game.h"
#include "game/obj.h"
#include "game/model.h"
#include "game/slib.h"

extern ModelList lbl_80228FF8;
void* HSD_JObjLoadJoint(void* desc);
void PSMTXIdentity(f32* m);
int fn_8006C424(void* scene);
void fn_8006C4FC(GameModel* m);

#define MODEL_END ((ObjEntry*)1)

static inline GameModel* model_new(ObjEntry* obj, gu32* models, int off) {
    JcvEntry** jcv = (JcvEntry**)DP(void, obj->jcv);
    void* jobj = HSD_JObjLoadJoint(DP(void, ((gu32*)DP(void, models[off / 4].v))->v));
    s16* a = NULL;
    s16* b = NULL;
    s16 na = -1;
    s16 nb = -1;
    s16 n = 0;
    GameModel* m;

    if (jcv != NULL) {
        JcvEntry* e = DP(JcvEntry, ((gu32*)jcv)[off / 4].v);
        a = DP(s16, e->a);
        b = DP(s16, e->b);
    }
    if (a != NULL) {
        na = ((gs16*)a)->v;
    }
    if (na > 0) {
        n = na;
    }
    if (b != NULL) {
        nb = ((gs16*)b)->v;
    }
    if (nb > n) {
        n = nb;
    }
    m = (GameModel*)F_LoadMalloc(lbl_80222BA8, n * 0xB4 + sizeof(GameModel));
    if (m == NULL) {
        return NULL;
    }
    fn_8006C4FC(m);
    m->anims.owner = OBJ_END;
    DP_SET(m->anims.prev, &m->anims);
    DP_SET(m->anims.next, &m->anims);
    DP_SET(m->animA, a);
    DP_SET(m->animB, b);
    m->unk0 = 0;
    m->unk4 = 0;
    DP_SET(m->obj, obj);
    DP_SET(m->desc, DP(void, models[off / 4].v));
    m->unk30 = 0;
    DP_SET(m->jobj, jobj);
    m->nslots = n;
    m->unk104 = 0;
    m->unk108 = 0;
    m->unk10C = 0;
    m->twin = 0;
    m->unk128 = 0;
    m->unk12C = 0;
    m->unk12E = 0;
    m->unk130 = 0;
    m->unk114 = 0;
    m->unk11C = -1;
    m->unk118 = 0;
    m->unk120 = -1;
    PSMTXIdentity(m->mtx[0]);
    PSMTXIdentity(m->mtx[1]);
    PSMTXIdentity(m->mtx[2]);
    PSMTXIdentity(m->mtx[3]);
    m->unk100 = 0;
    if (n != 0) {
        DP_SET(m->slots, (u8*)m + sizeof(GameModel));
        fn_800660C8(m);
        fn_80065FD0(m, 0);
    } else {
        m->slots = 0;
    }
    return m;
}

/* modelo `idx` de la escena del .dat `path` (flags de LoadObj; 0x20 = con gemelo) */
#if defined(__MWERKS__)
/* NONMATCHING en C (T5.23): registros/orden (el alta duplicada se escribió como inline). El DOL usa el asm
 * original; el port, el C. */
asm GameModel* fn_8006C0E8(char* path, int idx, u32 flags) {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    stw r0, 0x34(r1)
    stmw r23, 0xc(r1)
    mr r24, r5
    mr r23, r4
    ori r4, r24, 0x1
    bl LoadObj
    mr. r31, r3
    bne lbl_8006C118
    li r3, 0x0
    b lbl_8006C410
lbl_8006C118:
    lwz r3, 0x28(r31)
    lwz r28, 0x0(r3)
    bl fn_8006C424
    cmpw r23, r3
    blt lbl_8006C134
    li r3, 0x0
    b lbl_8006C410
lbl_8006C134:
    slwi r30, r23, 2
    lwzx r3, r28, r30
    lwz r3, 0x0(r3)
    bl HSD_JObjLoadJoint
    lwz r4, 0x2c(r31)
    mr r23, r3
    li r27, 0x0
    li r26, 0x0
    cmplwi r4, 0x0
    li r0, -0x1
    li r5, -0x1
    li r25, 0x0
    beq lbl_8006C174
    lwzx r3, r4, r30
    lwz r27, 0x0(r3)
    lwz r26, 0x4(r3)
lbl_8006C174:
    cmplwi r27, 0x0
    beq lbl_8006C180
    lha r0, 0x0(r27)
lbl_8006C180:
    cmpwi r0, 0x0
    ble lbl_8006C18C
    mr r25, r0
lbl_8006C18C:
    cmplwi r26, 0x0
    beq lbl_8006C198
    lha r5, 0x0(r26)
lbl_8006C198:
    cmpw r5, r25
    ble lbl_8006C1A4
    mr r25, r5
lbl_8006C1A4:
    mulli r4, r25, 0xb4
    lis r3, lbl_80222BA8@ha
    addi r3, r3, lbl_80222BA8@l
    addi r4, r4, 0x134
    bl F_LoadMalloc
    mr. r29, r3
    bne lbl_8006C1C8
    li r3, 0x0
    b lbl_8006C410
lbl_8006C1C8:
    bl fn_8006C4FC
    li r0, 0x1
    addi r4, r29, 0x14
    stw r0, 0x14(r29)
    li r5, 0x0
    li r0, -0x1
    addi r3, r29, 0x40
    stw r4, 0x18(r29)
    stw r4, 0x1c(r29)
    stw r27, 0x28(r29)
    stw r26, 0x2c(r29)
    stw r5, 0x0(r29)
    stw r5, 0x4(r29)
    stw r31, 0x20(r29)
    lwzx r4, r28, r30
    stw r4, 0x24(r29)
    stw r5, 0x30(r29)
    stw r23, 0x34(r29)
    stw r25, 0x38(r29)
    stw r5, 0x104(r29)
    stw r5, 0x108(r29)
    stw r5, 0x10c(r29)
    stw r5, 0x124(r29)
    stw r5, 0x128(r29)
    sth r5, 0x12c(r29)
    sth r5, 0x12e(r29)
    sth r5, 0x130(r29)
    stw r5, 0x114(r29)
    stw r0, 0x11c(r29)
    stw r5, 0x118(r29)
    stw r0, 0x120(r29)
    bl PSMTXIdentity
    addi r3, r29, 0x70
    bl PSMTXIdentity
    addi r3, r29, 0xa0
    bl PSMTXIdentity
    addi r3, r29, 0xd0
    bl PSMTXIdentity
    li r0, 0x0
    cmpwi r25, 0x0
    stw r0, 0x100(r29)
    beq lbl_8006C294
    addi r0, r29, 0x134
    mr r3, r29
    stw r0, 0x3c(r29)
    li r4, 0x0
    bl fn_800660C8
    mr r3, r29
    li r4, 0x0
    bl fn_80065FD0
    b lbl_8006C298
lbl_8006C294:
    stw r0, 0x3c(r29)
lbl_8006C298:
    rlwinm. r0, r24, 0, 26, 26
    bne lbl_8006C2A8
    mr r3, r29
    b lbl_8006C410
lbl_8006C2A8:
    lwzx r3, r28, r30
    lwz r3, 0x0(r3)
    bl HSD_JObjLoadJoint
    lwz r4, 0x2c(r31)
    mr r24, r3
    li r26, 0x0
    li r27, 0x0
    cmplwi r4, 0x0
    li r0, -0x1
    li r5, -0x1
    li r25, 0x0
    beq lbl_8006C2E4
    lwzx r3, r4, r30
    lwz r26, 0x0(r3)
    lwz r27, 0x4(r3)
lbl_8006C2E4:
    cmplwi r26, 0x0
    beq lbl_8006C2F0
    lha r0, 0x0(r26)
lbl_8006C2F0:
    cmpwi r0, 0x0
    ble lbl_8006C2FC
    mr r25, r0
lbl_8006C2FC:
    cmplwi r27, 0x0
    beq lbl_8006C308
    lha r5, 0x0(r27)
lbl_8006C308:
    cmpw r5, r25
    ble lbl_8006C314
    mr r25, r5
lbl_8006C314:
    mulli r4, r25, 0xb4
    lis r3, lbl_80222BA8@ha
    addi r3, r3, lbl_80222BA8@l
    addi r4, r4, 0x134
    bl F_LoadMalloc
    mr. r23, r3
    bne lbl_8006C338
    li r3, 0x0
    b lbl_8006C410
lbl_8006C338:
    bl fn_8006C4FC
    li r0, 0x1
    addi r4, r23, 0x14
    stw r0, 0x14(r23)
    li r5, 0x0
    li r0, -0x1
    addi r3, r23, 0x40
    stw r4, 0x18(r23)
    stw r4, 0x1c(r23)
    stw r26, 0x28(r23)
    stw r27, 0x2c(r23)
    stw r5, 0x0(r23)
    stw r5, 0x4(r23)
    stw r31, 0x20(r23)
    lwzx r4, r28, r30
    stw r4, 0x24(r23)
    stw r5, 0x30(r23)
    stw r24, 0x34(r23)
    stw r25, 0x38(r23)
    stw r5, 0x104(r23)
    stw r5, 0x108(r23)
    stw r5, 0x10c(r23)
    stw r5, 0x124(r23)
    stw r5, 0x128(r23)
    sth r5, 0x12c(r23)
    sth r5, 0x12e(r23)
    sth r5, 0x130(r23)
    stw r5, 0x114(r23)
    stw r0, 0x11c(r23)
    stw r5, 0x118(r23)
    stw r0, 0x120(r23)
    bl PSMTXIdentity
    addi r3, r23, 0x70
    bl PSMTXIdentity
    addi r3, r23, 0xa0
    bl PSMTXIdentity
    addi r3, r23, 0xd0
    bl PSMTXIdentity
    li r0, 0x0
    cmpwi r25, 0x0
    stw r0, 0x100(r23)
    beq lbl_8006C404
    addi r0, r23, 0x134
    mr r3, r23
    stw r0, 0x3c(r23)
    li r4, 0x0
    bl fn_800660C8
    mr r3, r23
    li r4, 0x0
    bl fn_80065FD0
    b lbl_8006C408
lbl_8006C404:
    stw r0, 0x3c(r23)
lbl_8006C408:
    stw r23, 0x124(r29)
    mr r3, r29
lbl_8006C410:
    lmw r23, 0xc(r1)
    lwz r0, 0x34(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}
#else
GameModel* fn_8006C0E8(char* path, int idx, u32 flags) {
    ObjEntry* obj = LoadObj(path, flags | OBJ_DAT);
    gu32* models;
    GameModel* m;
    GameModel* twin;

    if (obj == NULL) {
        return NULL;
    }
    models = DP(gu32, ((gu32*)DP(void, obj->scene))->v);
    if (idx >= fn_8006C424(DP(void, obj->scene))) {
        return NULL;
    }
    m = model_new(obj, models, idx * 4);
    if (m == NULL) {
        return NULL;
    }
    if (!(flags & 0x20)) {
        return m;
    }
    twin = model_new(obj, models, idx * 4);
    if (twin == NULL) {
        return NULL;
    }
    DP_SET(m->twin, twin);
    return m;
}
#endif

/* modelos de una escena (lista terminada en 0) */
int fn_8006C424(void* scene) {
    gu32* p = DP(gu32, ((gu32*)scene)->v);
    int n;

    for (n = 0; p->v != 0; p++, n++) {
    }
    return n;
}

/* sin enlace: el centinela de la lista global */
ObjLink* fn_8006C448(int x) {
    ObjLink* l = GP_RAW(ObjLink, x);

    if (x == 0) {
        for (l = DP(ObjLink, lbl_80228FF8.list.next); GA_RAW(l->owner) != 1; l = DP(ObjLink, l->next)) {
        }
    }
    return l;
}

/* modelo n.º i de la lista global */
#if defined(__MWERKS__)
/* NONMATCHING en C (T5.23): registros/orden (el alta duplicada se escribió como inline). El DOL usa el asm
 * original; el port, el C. */
asm GameModel* fn_8006C474(int i) {
    nofralloc
    cmpwi r3, 0x0
    bge lbl_8006C484
    li r3, 0x0
    blr
lbl_8006C484:
    lis r4, lbl_80228FF8@ha
    lhau r0, lbl_80228FF8@l(r4)
    cmpw r3, r0
    blt lbl_8006C49C
    li r3, 0x0
    blr
lbl_8006C49C:
    lwz r5, 0xc(r4)
    li r4, 0x0
    b lbl_8006C4C0
lbl_8006C4A8:
    cmpw r4, r3
    bne lbl_8006C4B8
    mr r3, r0
    blr
lbl_8006C4B8:
    lwz r5, 0x8(r5)
    addi r4, r4, 0x1
lbl_8006C4C0:
    lwz r0, 0x0(r5)
    cmplwi r0, 0x1
    bne lbl_8006C4A8
    li r3, 0x0
    blr
}
#else
GameModel* fn_8006C474(int i) {
    ObjLink* l;
    int n;

    if (i < 0) {
        return NULL;
    }
    if (i >= lbl_80228FF8.count) {
        return NULL;
    }
    for (l = DP(ObjLink, lbl_80228FF8.list.next), n = 0; GA_RAW(l->owner) != 1; l = DP(ObjLink, l->next), n++) {
        if (n == i) {
            return GP_RAW(GameModel, l->owner);
        }
    }
    return NULL;
}
#endif

/* quitar un modelo de la lista global */
void fn_8006C4D4(GameModel* m) {
    ObjLink* prev;
    ObjLink* next;

    lbl_80228FF8.count--;
    prev = DP(ObjLink, m->link.prev);
    next = DP(ObjLink, m->link.next);
    prev->next = m->link.next;
    DP_SET(next->prev, prev);
}

/* añadir un modelo al final de la lista global */
void fn_8006C4FC(GameModel* m) {
    ObjLink* last;

    lbl_80228FF8.count++;
    last = DP(ObjLink, lbl_80228FF8.list.prev);
    DP_SET(DP(ObjLink, last->next)->prev, &m->link);
    DP_SET(m->link.owner, (ObjEntry*)m);
    DP_SET(m->link.prev, last);
    m->link.next = last->next;
    DP_SET(last->next, &m->link);
}

/* vaciar la lista global de modelos (desde main) */
void fn_8006C538(void) {
    lbl_80228FF8.count = 0;
    lbl_80228FF8.list.owner = OBJ_END;
    DP_SET(lbl_80228FF8.list.prev, &lbl_80228FF8.list);
    DP_SET(lbl_80228FF8.list.next, &lbl_80228FF8.list);
}
