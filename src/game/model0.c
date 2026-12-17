/* RKO (27/09/26 11:17) — T5.24: trozo anterior de game/model.c (0x80065FD0-0x80066378, G4NJDA; decomp propio): enlace de los
 * huecos de animación del modelo con su JObj/DObj. fn_800660C8 recorre el árbol del modelo (callback fn_800662D4)
 * para cada hueco y guarda la articulación y el DObj de las tablas del .jcv, con su matriz SRT de reposo;
 * fn_80065FD0 activa (el JObj pasa a llevar el hueco como descriptor y su clase calcula la matriz con fn_80066378),
 * desactiva o marca los huecos. C en el DOL. */
#include "game/model.h"
#include "sysdolphin/jobj.h"

extern GPTR(HSD_DObj) lbl_802770C0; /* DObj elegido */
extern s32 lbl_802770C4;         /* índice de DObj buscado (tabla B) */
extern s32 lbl_802770C8;         /* contador de DObj */
extern GPTR(HSD_JObj) lbl_802770CC; /* JObj elegido */
extern s32 lbl_802770D0;         /* índice de JObj buscado (tabla A) */
extern s32 lbl_802770D4;         /* contador de JObj */
extern const gf32 lbl_80278EF0;   /* 0.0f */
extern const gf32 lbl_80278EF4;   /* 1.0f */
void PSMTXIdentity(f32* m);
void HSD_JObjSetFlags(HSD_JObj* jobj, u32 flags);
void HSD_JObjClearFlags(HSD_JObj* jobj, u32 flags);
void HSD_JObjWalkTree(HSD_JObj* jobj, void* cb, void* arg);
void HSD_MtxSRT(f32* m, HSD_Vec3* s, f32* r, HSD_Vec3* t, HSD_Vec3* parent_scale);
void fn_80066378(HSD_JObj* jobj);
void fn_800662D4(HSD_JObj* jobj);

#if defined(__MWERKS__)
/* NONMATCHING en C: reparto de registros y marco de pila distintos (39 palabras). El DOL usa el asm original; el port, el C. */
asm void fn_80065FD0(GameModel* m, int mode) {
    nofralloc
    stwu r1, -0x50(r1)
    mflr r0
    stw r0, 0x54(r1)
    stmw r26, 0x38(r1)
    mr r30, r3
    mr r31, r4
    addi r3, r1, 0x8
    bl PSMTXIdentity
    li r28, 0x0
    li r29, 0x0
    b lbl_800660A8
lbl_80065FFC:
    lwz r0, 0x3c(r30)
    add r27, r0, r29
    lwz r26, 0xa8(r27)
    cmplwi r26, 0x0
    beq lbl_800660A0
    cmpwi r31, 0x2
    beq lbl_80066084
    bge lbl_8006602C
    cmpwi r31, 0x0
    beq lbl_80066038
    bge lbl_80066068
    b lbl_800660A0
lbl_8006602C:
    cmpwi r31, 0x4
    bge lbl_800660A0
    b lbl_80066094
lbl_80066038:
    lis r4, 0x1
    mr r3, r26
    addi r4, r4, -0x8000
    bl HSD_JObjSetFlags
    lwz r4, 0x84(r26)
    lis r3, fn_80066378@ha
    addi r0, r3, fn_80066378@l
    stw r4, 0xac(r27)
    stw r27, 0x84(r26)
    lwz r3, 0x0(r26)
    stw r0, 0x40(r3)
    b lbl_800660A0
lbl_80066068:
    lis r4, 0x1
    mr r3, r26
    addi r4, r4, -0x8000
    bl HSD_JObjClearFlags
    lwz r0, 0xac(r27)
    stw r0, 0x84(r26)
    b lbl_800660A0
lbl_80066084:
    lwz r0, 0x0(r27)
    ori r0, r0, 0x6
    stw r0, 0x0(r27)
    b lbl_800660A0
lbl_80066094:
    lwz r0, 0x0(r27)
    rlwinm r0, r0, 0, 31, 28
    stw r0, 0x0(r27)
lbl_800660A0:
    addi r29, r29, 0xb4
    addi r28, r28, 0x1
lbl_800660A8:
    lwz r0, 0x38(r30)
    cmpw r28, r0
    blt lbl_80065FFC
    lmw r26, 0x38(r1)
    lwz r0, 0x54(r1)
    mtlr r0
    addi r1, r1, 0x50
    blr
}
#else
void fn_80065FD0(GameModel* m, int mode) {
    f32 mtx[12];
    ModelSlot* slot;
    HSD_JObj* jobj;
    int i;

    PSMTXIdentity(mtx);
    for (i = 0; i < m->nslots; i++) {
        slot = &DP(ModelSlot, m->slots)[i];
        jobj = DP(HSD_JObj, slot->jobj);
        if (jobj != NULL) {
            switch (mode) {
            case 0:
                HSD_JObjSetFlags(jobj, 0x8000);
                slot->saved_desc = jobj->desc;
                DP_SET(jobj->desc, (HSD_Joint*)slot);
                HSD_OBJ_INFO(jobj)->m40 = GFNU(fn_80066378);
                break;
            case 1:
                HSD_JObjClearFlags(jobj, 0x8000);
                jobj->desc = slot->saved_desc;
                break;
            case 2:
                slot->flags |= 6;
                break;
            case 3:
                slot->flags &= ~6;
                break;
            }
        }
    }
}
#endif

void fn_800660C8(GameModel* m) {
    HSD_Joint* desc;
    int i;

    for (i = 0; i < m->nslots; i++) {
        fn_8006F16C(&DP(ModelSlot, m->slots)[i], 0);
        lbl_802770D0 = ((gs16*)DP(s16, m->animA))[i + 1].v;
        lbl_802770C4 = ((gs16*)DP(s16, m->animB))[i + 1].v;
        if (i >= ((gs16*)DP(s16, m->animA))->v) {
            lbl_802770D0 = -1;
        }
        if (i >= ((gs16*)DP(s16, m->animB))->v) {
            lbl_802770C4 = -1;
        }
        DP_SET(DP(ModelSlot, m->slots)[i].model, m);
        if (lbl_802770D0 >= 0 || lbl_802770C4 >= 0) {
            lbl_802770D4 = 0;
            lbl_802770C8 = 0;
            DP_SET(GV(lbl_802770CC), NULL);
            DP_SET(GV(lbl_802770C0), NULL);
            HSD_JObjWalkTree(DP(HSD_JObj, m->jobj), GFNP(fn_800662D4), NULL);
            DP_SET(DP(ModelSlot, m->slots)[i].jobj, GVP(HSD_JObj, lbl_802770CC));
            DP_SET(DP(ModelSlot, m->slots)[i].dobj, GVP(HSD_DObj, lbl_802770C0));
            if (lbl_802770D0 >= 0) {
                desc = DP(HSD_Joint, GVP(HSD_JObj, lbl_802770CC)->desc);
                if (lbl_80278EF4.v == desc->scale.x && lbl_80278EF4.v == desc->scale.y &&
                    lbl_80278EF4.v == desc->scale.z && lbl_80278EF0.v == desc->translate.x &&
                    lbl_80278EF0.v == desc->translate.y && lbl_80278EF0.v == desc->translate.z &&
                    lbl_80278EF0.v == desc->rotate[0] && lbl_80278EF0.v == desc->rotate[1] &&
                    lbl_80278EF0.v == desc->rotate[2]) {
                    PSMTXIdentity((f32*)((u8*)&DP(ModelSlot, m->slots)[i] + 0x74));
                } else {
                    DP(ModelSlot, m->slots)[i].flags |= 0x20;
                    HSD_MtxSRT((f32*)((u8*)&DP(ModelSlot, m->slots)[i] + 0x74), &desc->scale,
                               (f32*)((u8*)desc + 0x14), &desc->translate, NULL);
                }
            }
        }
    }
    DP(ModelSlot, m->slots)->flags |= 8;
}

/* callback del recorrido: el JObj n.º lbl_802770D0 y el DObj n.º lbl_802770C4 (contando todos los DObj del árbol) */
#if defined(__MWERKS__)
/* NONMATCHING en C: el inline «¿lleva DObj?» sale como booleano cntlzw en el original (5 variantes probadas). El DOL usa el asm original; el port, el C. */
asm void fn_800662D4(HSD_JObj* jobj) {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r4, 0x60
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r3
    bl HSD_JObjClearFlags
    lwz r3, lbl_802770D0(r13)
    lwz r0, lbl_802770D4(r13)
    cmpw r3, r0
    bne lbl_80066304
    stw r31, lbl_802770CC(r13)
lbl_80066304:
    lwz r3, lbl_802770D4(r13)
    addi r0, r3, 0x1
    stw r0, lbl_802770D4(r13)
    lwz r0, 0x14(r31)
    andi. r0, r0, 0x4020
    cntlzw r0, r0
    srwi. r0, r0, 5
    beq lbl_80066364
    lwz r0, 0x18(r31)
    cmplwi r0, 0x0
    beq lbl_80066364
    lwz r4, lbl_802770C4(r13)
    mr r5, r0
    b lbl_8006635C
lbl_8006633C:
    lwz r0, lbl_802770C8(r13)
    cmpw r4, r0
    bne lbl_8006634C
    stw r5, lbl_802770C0(r13)
lbl_8006634C:
    lwz r3, lbl_802770C8(r13)
    addi r0, r3, 0x1
    stw r0, lbl_802770C8(r13)
    lwz r5, 0x4(r5)
lbl_8006635C:
    cmplwi r5, 0x0
    bne lbl_8006633C
lbl_80066364:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}
#else
void fn_800662D4(HSD_JObj* jobj) {
    HSD_DObj* dobj;

    HSD_JObjClearFlags(jobj, 0x600000);
    if (lbl_802770D0 == lbl_802770D4) {
        DP_SET(GV(lbl_802770CC), jobj);
    }
    lbl_802770D4++;
    if (!(jobj->flags & (JOBJ_SPLINE | JOBJ_PTCL)) && jobj->u != 0) {
        for (dobj = DP(HSD_DObj, jobj->u); dobj != NULL; dobj = DP(HSD_DObj, dobj->next)) {
            if (lbl_802770C4 == lbl_802770C8) {
                DP_SET(GV(lbl_802770C0), dobj);
            }
            lbl_802770C8++;
        }
    }
}
#endif

/* RKO (27/09/26 12:59) — T5.28: fn_80066378 = método make_mtx de los JObj de modelos (lo instala fn_80065FD0 en la clase): si el
 * JObj lo gobierna un hueco (flag 0x8000, el descriptor es el hueco), su matriz sale de los parámetros del hueco
 * (fn_8006682C) y de las matrices del modelo; si no, como HSD_JObjMakeMatrix. */
#if defined(__MWERKS__)
extern u8 lbl_80278EF8[8];
extern u8 lbl_80278F00[8];
void __assert();
void fn_8006682C();
void HSD_JObjSetupMatrixSub();
void HSD_MtxSRT();
void HSD_MtxSRTQuat();
void HSD_VecAlloc();
void HSD_VecFree();
void PSMTXConcat();
void PSMTXCopy();
void PSMTXMultVec();
asm void fn_80066378(HSD_JObj* jobj) {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    stw r0, 0x34(r1)
    stw r31, 0x2c(r1)
    stw r30, 0x28(r1)
    mr r30, r3
    lwz r31, 0xc(r3)
    cmplwi r31, 0x0
    beq lbl_800663DC
    bne lbl_800663B0
    la r3, lbl_80278EF8(r2)
    li r4, 0x25d
    la r5, lbl_80278F00(r2)
    bl __assert
lbl_800663B0:
    lwz r4, 0x14(r31)
    li r3, 0x0
    rlwinm. r0, r4, 0, 8, 8
    bne lbl_800663CC
    rlwinm. r0, r4, 0, 25, 25
    beq lbl_800663CC
    li r3, 0x1
lbl_800663CC:
    cmpwi r3, 0x0
    beq lbl_800663DC
    mr r3, r31
    bl HSD_JObjSetupMatrixSub
lbl_800663DC:
    lwz r3, 0x14(r30)
    rlwinm. r0, r3, 0, 16, 16
    beq lbl_800665C4
    rlwinm. r0, r3, 0, 7, 7
    lwz r31, 0x84(r30)
    bne lbl_80066448
    lwz r3, 0xc(r30)
    cmplwi r3, 0x0
    beq lbl_80066448
    lwz r0, 0x74(r3)
    cmplwi r0, 0x0
    beq lbl_80066448
    lwz r0, 0x74(r30)
    cmplwi r0, 0x0
    bne lbl_80066420
    bl HSD_VecAlloc
    stw r3, 0x74(r30)
lbl_80066420:
    lwz r3, 0xc(r30)
    lwz r4, 0x74(r30)
    lwz r5, 0x74(r3)
    lwz r3, 0x0(r5)
    lwz r0, 0x4(r5)
    stw r3, 0x0(r4)
    stw r0, 0x4(r4)
    lwz r0, 0x8(r5)
    stw r0, 0x8(r4)
    b lbl_80066460
lbl_80066448:
    lwz r3, 0x74(r30)
    cmplwi r3, 0x0
    beq lbl_80066460
    bl HSD_VecFree
    li r0, 0x0
    stw r0, 0x74(r30)
lbl_80066460:
    lwz r0, 0x0(r31)
    rlwinm r0, r0, 0, 28, 26
    stw r0, 0x0(r31)
    lwz r3, 0x0(r31)
    rlwinm. r0, r3, 0, 13, 13
    beq lbl_8006648C
    lwz r3, 0xa4(r31)
    addi r4, r30, 0x44
    addi r3, r3, 0xa0
    bl PSMTXCopy
    b lbl_800664D0
lbl_8006648C:
    rlwinm. r0, r3, 0, 28, 28
    beq lbl_800664C0
    lwz r5, 0xa4(r31)
    mr r3, r30
    mr r4, r31
    addi r5, r5, 0xd0
    bl fn_8006682C
    lwz r4, 0xa4(r31)
    addi r5, r30, 0x44
    addi r3, r4, 0xa0
    addi r4, r4, 0xd0
    bl PSMTXConcat
    b lbl_800664D0
lbl_800664C0:
    mr r3, r30
    mr r4, r31
    addi r5, r30, 0x44
    bl fn_8006682C
lbl_800664D0:
    lwz r3, 0x0(r31)
    rlwinm. r0, r3, 0, 30, 30
    bne lbl_800664F4
    rlwinm. r0, r3, 0, 26, 26
    beq lbl_800664F4
    addi r4, r30, 0x44
    addi r3, r31, 0x74
    mr r5, r4
    bl PSMTXConcat
lbl_800664F4:
    lwz r3, 0xc(r30)
    cmplwi r3, 0x0
    beq lbl_80066514
    addi r4, r30, 0x44
    addi r3, r3, 0x44
    mr r5, r4
    bl PSMTXConcat
    b lbl_80066530
lbl_80066514:
    lwz r3, 0xa4(r31)
    lwz r3, 0x100(r3)
    cmplwi r3, 0x0
    beq lbl_80066530
    addi r4, r30, 0x44
    mr r5, r4
    bl PSMTXConcat
lbl_80066530:
    lwz r0, 0x0(r31)
    rlwinm. r0, r0, 0, 30, 30
    beq lbl_80066814
    lwz r3, 0x7c(r30)
    cmplwi r3, 0x0
    beq lbl_80066814
    lwz r31, 0x18(r3)
    cmplwi r31, 0x0
    beq lbl_80066814
    beq lbl_80066598
    bne lbl_8006656C
    la r3, lbl_80278EF8(r2)
    li r4, 0x25d
    la r5, lbl_80278F00(r2)
    bl __assert
lbl_8006656C:
    lwz r4, 0x14(r31)
    li r3, 0x0
    rlwinm. r0, r4, 0, 8, 8
    bne lbl_80066588
    rlwinm. r0, r4, 0, 25, 25
    beq lbl_80066588
    li r3, 0x1
lbl_80066588:
    cmpwi r3, 0x0
    beq lbl_80066598
    mr r3, r31
    bl HSD_JObjSetupMatrixSub
lbl_80066598:
    addi r3, r31, 0x44
    addi r4, r30, 0x38
    addi r5, r1, 0x14
    bl PSMTXMultVec
    lfs f0, 0x14(r1)
    stfs f0, 0x50(r30)
    lfs f0, 0x18(r1)
    stfs f0, 0x60(r30)
    lfs f0, 0x1c(r1)
    stfs f0, 0x70(r30)
    b lbl_80066814
lbl_800665C4:
    rlwinm. r0, r3, 0, 28, 28
    beq lbl_8006663C
    lwz r3, 0xc(r30)
    cmplwi r3, 0x0
    beq lbl_80066620
    lwz r0, 0x74(r3)
    cmplwi r0, 0x0
    beq lbl_80066620
    lwz r0, 0x74(r30)
    cmplwi r0, 0x0
    bne lbl_800665F8
    bl HSD_VecAlloc
    stw r3, 0x74(r30)
lbl_800665F8:
    lwz r3, 0xc(r30)
    lwz r4, 0x74(r30)
    lwz r5, 0x74(r3)
    lwz r3, 0x0(r5)
    lwz r0, 0x4(r5)
    stw r3, 0x0(r4)
    stw r0, 0x4(r4)
    lwz r0, 0x8(r5)
    stw r0, 0x8(r4)
    b lbl_800666D4
lbl_80066620:
    lwz r3, 0x74(r30)
    cmplwi r3, 0x0
    beq lbl_800666D4
    bl HSD_VecFree
    li r0, 0x0
    stw r0, 0x74(r30)
    b lbl_800666D4
lbl_8006663C:
    lwz r0, 0x74(r30)
    cmplwi r0, 0x0
    bne lbl_80066650
    bl HSD_VecAlloc
    stw r3, 0x74(r30)
lbl_80066650:
    lwz r3, 0xc(r30)
    cmplwi r3, 0x0
    beq lbl_800666B8
    lwz r3, 0x74(r3)
    cmplwi r3, 0x0
    beq lbl_800666B8
    lfs f1, 0x2c(r30)
    lfs f0, 0x0(r3)
    lwz r3, 0x74(r30)
    fmuls f0, f1, f0
    stfs f0, 0x0(r3)
    lwz r3, 0xc(r30)
    lfs f1, 0x30(r30)
    lwz r4, 0x74(r3)
    lwz r3, 0x74(r30)
    lfs f0, 0x4(r4)
    fmuls f0, f1, f0
    stfs f0, 0x4(r3)
    lwz r3, 0xc(r30)
    lfs f1, 0x34(r30)
    lwz r4, 0x74(r3)
    lwz r3, 0x74(r30)
    lfs f0, 0x8(r4)
    fmuls f0, f1, f0
    stfs f0, 0x8(r3)
    b lbl_800666D4
lbl_800666B8:
    lwz r4, 0x74(r30)
    lwz r3, 0x2c(r30)
    lwz r0, 0x30(r30)
    stw r3, 0x0(r4)
    stw r0, 0x4(r4)
    lwz r0, 0x34(r30)
    stw r0, 0x8(r4)
lbl_800666D4:
    lwz r0, 0x14(r30)
    rlwinm. r0, r0, 0, 14, 14
    beq lbl_8006672C
    lwz r4, 0xc(r30)
    li r3, 0x0
    cmplwi r4, 0x0
    beq lbl_80066700
    lwz r0, 0x74(r4)
    cmplwi r0, 0x0
    beq lbl_80066700
    li r3, 0x1
lbl_80066700:
    cmpwi r3, 0x0
    beq lbl_80066710
    lwz r7, 0x74(r4)
    b lbl_80066714
lbl_80066710:
    li r7, 0x0
lbl_80066714:
    addi r3, r30, 0x44
    addi r4, r30, 0x2c
    addi r5, r30, 0x1c
    addi r6, r30, 0x38
    bl HSD_MtxSRTQuat
    b lbl_80066774
lbl_8006672C:
    lwz r4, 0xc(r30)
    li r3, 0x0
    cmplwi r4, 0x0
    beq lbl_8006674C
    lwz r0, 0x74(r4)
    cmplwi r0, 0x0
    beq lbl_8006674C
    li r3, 0x1
lbl_8006674C:
    cmpwi r3, 0x0
    beq lbl_8006675C
    lwz r7, 0x74(r4)
    b lbl_80066760
lbl_8006675C:
    li r7, 0x0
lbl_80066760:
    addi r3, r30, 0x44
    addi r4, r30, 0x2c
    addi r5, r30, 0x1c
    addi r6, r30, 0x38
    bl HSD_MtxSRT
lbl_80066774:
    lwz r3, 0xc(r30)
    cmplwi r3, 0x0
    beq lbl_80066790
    addi r4, r30, 0x44
    addi r3, r3, 0x44
    mr r5, r4
    bl PSMTXConcat
lbl_80066790:
    lwz r3, 0x7c(r30)
    cmplwi r3, 0x0
    beq lbl_80066814
    lwz r31, 0x18(r3)
    cmplwi r31, 0x0
    beq lbl_80066814
    beq lbl_800667EC
    bne lbl_800667C0
    la r3, lbl_80278EF8(r2)
    li r4, 0x25d
    la r5, lbl_80278F00(r2)
    bl __assert
lbl_800667C0:
    lwz r4, 0x14(r31)
    li r3, 0x0
    rlwinm. r0, r4, 0, 8, 8
    bne lbl_800667DC
    rlwinm. r0, r4, 0, 25, 25
    beq lbl_800667DC
    li r3, 0x1
lbl_800667DC:
    cmpwi r3, 0x0
    beq lbl_800667EC
    mr r3, r31
    bl HSD_JObjSetupMatrixSub
lbl_800667EC:
    addi r3, r31, 0x44
    addi r4, r30, 0x38
    addi r5, r1, 0x8
    bl PSMTXMultVec
    lfs f0, 0x8(r1)
    stfs f0, 0x50(r30)
    lfs f0, 0xc(r1)
    stfs f0, 0x60(r30)
    lfs f0, 0x10(r1)
    stfs f0, 0x70(r30)
lbl_80066814:
    lwz r0, 0x34(r1)
    lwz r31, 0x2c(r1)
    lwz r30, 0x28(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}
#else
void HSD_JObjSetupMatrixSub(HSD_JObj* jobj);
void HSD_JObjMakeMatrix(HSD_JObj* jobj);
void* HSD_VecAlloc(void);
void HSD_VecFree(void* v);
void PSMTXConcat(f32* a, f32* b, f32* ab);
void PSMTXCopy(const f32* src, f32* dst);
void PSMTXMultVec(const f32* m, const void* src, void* dst);
void fn_8006682C(HSD_JObj* jobj, ModelSlot* slot, f32* mtx);
#define JOBJ_MTX_DIRTY(j) (!((j)->flags & 0x800000) && ((j)->flags & 0x40))
#define JMTX(j) ((f32*)((u8*)(j) + 0x44))

void fn_80066378(HSD_JObj* jobj) {
    HSD_JObj* parent = DP(HSD_JObj, jobj->parent);
    ModelSlot* slot;
    GameModel* model;
    gu32* aobj;

    if (!(jobj->flags & 0x8000)) {
        HSD_JObjMakeMatrix(jobj);   /* mismo cuerpo que el make_mtx estándar */
        return;
    }
    if (parent != NULL && JOBJ_MTX_DIRTY(parent)) {
        HSD_JObjSetupMatrixSub(parent);
    }
    slot = (ModelSlot*)DP(void, jobj->desc);
    if (!(jobj->flags & 0x01000000) && parent != NULL && parent->scl != 0) {
        if (jobj->scl == 0) {
            DP_SET(jobj->scl, HSD_VecAlloc());
        }
        *DP(HSD_Vec3, jobj->scl) = *DP(HSD_Vec3, parent->scl);
    } else if (jobj->scl != 0) {
        HSD_VecFree(DP(void, jobj->scl));
        jobj->scl = 0;
    }
    slot->flags &= ~0x10;
    model = DP(GameModel, slot->model);
    if (slot->flags & 0x40000) {
        PSMTXCopy((f32*)((u8*)model + 0xA0), JMTX(jobj));
    } else if (slot->flags & 8) {
        fn_8006682C(jobj, slot, (f32*)((u8*)model + 0xD0));
        PSMTXConcat((f32*)((u8*)model + 0xA0), (f32*)((u8*)model + 0xD0), JMTX(jobj));
    } else {
        fn_8006682C(jobj, slot, JMTX(jobj));
    }
    if (!(slot->flags & 2) && (slot->flags & 0x20)) {
        PSMTXConcat((f32*)((u8*)slot + 0x74), JMTX(jobj), JMTX(jobj));
    }
    if (parent != NULL) {
        PSMTXConcat(JMTX(parent), JMTX(jobj), JMTX(jobj));
    } else if (model->unk100 != 0) {
        PSMTXConcat(DP(f32, model->unk100), JMTX(jobj), JMTX(jobj));
    }
    if (slot->flags & 2) {
        aobj = DP(gu32, jobj->aobj);
        if (aobj != NULL) {
            HSD_JObj* t = DP(HSD_JObj, aobj[0x18 / 4].v);

            if (t != NULL) {
                HSD_Vec3 v;

                if (JOBJ_MTX_DIRTY(t)) {
                    HSD_JObjSetupMatrixSub(t);
                }
                PSMTXMultVec(JMTX(t), &jobj->translate, &v);
                ((gf32*)JMTX(jobj))[3].v = v.x;
                ((gf32*)JMTX(jobj))[7].v = v.y;
                ((gf32*)JMTX(jobj))[11].v = v.z;
            }
        }
    }
}
#endif
