/* RKO (27/09/26 13:34) — T5.30: trozo de una TU sin nombre (0x800A1248-0x800A188C, G4NJDA): caras de los personajes. Las
 * poses de ojos/boca se cambian sustituyendo la imagen del TObj N-ésimo del modelo (recorrido del árbol de JObj) por
 * una del juego de texturas del personaje; animaciones de cara por frame (dos canales en chr+0x898) y copia de la cara
 * actual por hueco. */
#include "game/model.h"
#include "sysdolphin/jobj.h"
#include "sysdolphin/mobj.h"

EXTERN_C_BEGIN
void HSD_JObjWalkTree(HSD_JObj* jobj, void* cb, void* arg);
void* get_texture_by_id(u16 id);
void fn_800A143C(GameModel* m, s32 pose, s32 frame, s32 tex);
void fn_800A14CC(u8* c, GameModel* m, s32 pose, s32 frame, s32 tex, s32 ch);
void fn_800A1590(GameModel* m, s32 pose, s32 frame, s32 tex, s32 idx);
#if defined(__MWERKS__)
HSD_TObj* fn_800A17B8();            /* sin prototipo: fn_800A16EC la llama sin el índice */
#else
HSD_TObj* fn_800A17B8(HSD_JObj* jobj, s32 idx);
#endif
void fn_800A1808(HSD_JObj* jobj);

extern gu32 lbl_80279698;           /* 4: bit de chr+0x880 del canal 0 */
extern gu32 lbl_8027969C;           /* 0x80: canal 1 */
extern gu32 lbl_802402C0[12];       /* imagen de la cara por hueco */
extern DISC_PTR(HSD_TObj) lbl_802771C8;  /* resultado de la búsqueda */
extern gs32 lbl_802771CC;           /* índice buscado */
extern gs32 lbl_802771D0;           /* contador */

#define CU32(c, o) (((gu32*)((c) + (o)))->v)
#define CS32(c, o) (((gs32*)((c) + (o)))->v)
#define CS16(p, o) (((gs16*)((u8*)(p) + (o)))->v)

/* pose de la cara del modelo con su dueño (no si es un acompañante) */
s32 fn_800A1248(GameModel* m) {
    u8* c = DP(u8, m->unk128);

    if (c != NULL && (CU32(c, 0x0) & 0x01000000)) {
        return 0;
    }
    fn_800A143C(m, m->unk12C, m->unk12E, 0xA0);
    return 1;
}

/* avance por frame de las dos animaciones de cara del personaje */
void fn_800A1298(u8* c) {
    gu32* pm;
    u8* ch;
    GameModel* m;
    s32 i;
    s32 active = 0;
    u32 mask[2];

    mask[0] = lbl_80279698.v;
    m = DP(GameModel, CU32(c, 0x110));
    mask[1] = lbl_8027969C.v;
    if (c != NULL && CS32(c, 0x868) == 0 && !(CU32(c, 0x880) & 0x10)) {
        ch = c;
        pm = (gu32*)mask;
        for (i = 0; i < 2; i++, pm++, ch += 0x10) {
            if (CU32(c, 0x880) & pm->v) {
                u8* e;

                active = 1;
                if (CU32(ch, 0x8A4) == 0) {
                    CU32(c, 0x880) &= ~mask[i];
                    return;
                }
                if (--CS32(ch, 0x898) <= 0) {
                    CS32(ch, 0x8A0)++;
                    if (CS32(ch, 0x8A0) >= 0x20) {
                        CS32(ch, 0x8A0) = 0;
                    }
                    e = DP(u8, CU32(ch, 0x8A4));
                    if (CS16(e, 0xC) == 0x3E7 || CS16(e, 0xC) == 0x3E6) {
                        CU32(c, 0x880) &= ~mask[i];
                        CS32(ch, 0x8A0) = 0;
                        CU32(ch, 0x8A4) = 0;
                        return;
                    }
                    CS32(ch, 0x898) = CS16(e, 0xC);
                    if (CU32(c, 0x114) != 0) {
                        if (DP(gu32, CU32(c, 0x114))->v & 4) {
                            fn_800A14CC(c, m, CS16(e, 0x8), CS16(e, 0xE), 0xA0, i);
                        } else {
                            fn_800A14CC(c, m, CS16(e, 0x8), CS16(e, 0xA), 0xA0, i);
                        }
                    }
                    CU32(ch, 0x8A4) += 8;
                }
            }
        }
        if (active && !(CU32(c, 0x880) & 0x84)) {
            CU32(c, 0x880) &= ~2;
        }
    }
}

void fn_800A143C(GameModel* m, s32 pose, s32 frame, s32 tex) {
    s32 k;
    s32 idx = 0;
    u8* c = DP(u8, m->unk128);

    if (!(CU32(c, 0x880) & 0x10)) {
        k = CS32(c, 0x1C);
        if ((k == 8 || k == 1 || k == 3) && pose < 4 && (CU32(c, 0x854) & 6)) {
            pose += 4;
        }
        if (k == 3) {
            if (CU32(c, 0x854) & 6) {
                idx = 0xE;
            } else {
                idx = 0xC;
            }
        }
        fn_800A1590(m, pose, frame, tex + CS32(c, 0x4), idx);
    }
}

void fn_800A14CC(u8* c, GameModel* m, s32 pose, s32 frame, s32 tex, s32 ch) {
    s32 idx = 0;
    s32 k;

    if (!(CU32(c, 0x880) & 0x10)) {
        if (ch == 0) {
            k = CS32(c, 0x1C);
            if ((k == 8 || k == 1 || k == 3) && pose < 4 && (CU32(c, 0x854) & 6)) {
                pose += 4;
            }
            if (k == 3) {
                if (CU32(c, 0x854) & 6) {
                    idx = 0xE;
                } else {
                    idx = 0xC;
                }
            }
        } else if (CS32(c, 0x1C) == 0x21) {
            idx = 1;
            pose += 4;
        } else {
            return;
        }
        fn_800A1590(m, pose, frame, tex + CS32(c, 0x4), idx);
    }
}

typedef struct DISC_STRUCT FaceImg {
    u8 pad[0x18];
    u32 img[1];                /* 0x18 una imagen por frame */
} FaceImg;

/* imagen frame del juego pose de la textura tex → TObj idx del modelo */
void fn_800A1590(GameModel* m, s32 pose, s32 frame, s32 tex, s32 idx) {
    u8* set = (u8*)get_texture_by_id((u16)tex) + pose * 4;
    FaceImg* tbl = DP(FaceImg, CU32(set, 0x4));

    HSD_TObj* t = fn_800A17B8(DP(HSD_JObj, m->jobj), idx);

    DP(gu32, t->imagedesc)->v = tbl->img[frame];
}

/* restaurar la cara guardada del hueco del personaje */
void fn_800A1610(u8* c) {
    HSD_TObj* t;

    if (!(CU32(c, 0x880) & 0x10)) {
        if (CS32(c, 0x1C) == 3) {
            if (CU32(c, 0x854) & 6) {
                t = fn_800A17B8(DP(HSD_JObj, DP(GameModel, CU32(c, 0x110))->jobj), 0xE);
            } else {
                t = fn_800A17B8(DP(HSD_JObj, DP(GameModel, CU32(c, 0x110))->jobj), 0xC);
            }
        } else {
            t = fn_800A17B8(DP(HSD_JObj, DP(GameModel, CU32(c, 0x110))->jobj), 0);
        }
        DP(gu32, t->imagedesc)->v = lbl_802402C0[CS32(c, 0x4)].v;
    }
}

void fn_800A16B0(GameModel* m, u32 img, s32 idx) {
    DP(gu32, fn_800A17B8(DP(HSD_JObj, m->jobj), idx)->imagedesc)->v = img;
}

/* el original llama sin el índice (r4 queda con lo que traiga): en el DOL, sin segundo argumento */
u32 fn_800A16EC(GameModel* m) {
#if defined(__MWERKS__)
    return DP(gu32, fn_800A17B8(DP(HSD_JObj, m->jobj))->imagedesc)->v;
#else
    return DP(gu32, fn_800A17B8(DP(HSD_JObj, m->jobj), 0)->imagedesc)->v;
#endif
}

/* guardar la cara actual del personaje en su hueco */
void fn_800A1718(u8* c) {
    HSD_TObj* t;

    if (!(CU32(c, 0x880) & 0x10)) {
        if (CS32(c, 0x1C) == 3) {
            if (CU32(c, 0x854) & 6) {
                t = fn_800A17B8(DP(HSD_JObj, DP(GameModel, CU32(c, 0x110))->jobj), 0xE);
            } else {
                t = fn_800A17B8(DP(HSD_JObj, DP(GameModel, CU32(c, 0x110))->jobj), 0xC);
            }
        } else {
            t = fn_800A17B8(DP(HSD_JObj, DP(GameModel, CU32(c, 0x110))->jobj), 0);
        }
        lbl_802402C0[CS32(c, 0x4)].v = DP(gu32, t->imagedesc)->v;
    }
}

/* TObj número idx del árbol (en orden de recorrido) */
HSD_TObj* fn_800A17B8(HSD_JObj* jobj, s32 idx) {
    if (jobj == NULL) {
        return NULL;
    }
    lbl_802771CC.v = idx;
    lbl_802771D0.v = 0;
    lbl_802771C8 = 0;
    HSD_JObjWalkTree(jobj, GFNP(fn_800A1808), NULL);
    return DP(HSD_TObj, lbl_802771C8);
}

static inline s32 jobj_has_dobj(HSD_JObj* jobj) {
    if (jobj->flags & 0x4020) {
        return 0;
    }
    return 1;
}

void fn_800A1808(HSD_JObj* jobj) {
    HSD_DObj* d;
    HSD_MObj* mo;
    HSD_TObj* t;

    if (jobj_has_dobj(jobj) && jobj->u != 0) {
        d = DP(HSD_DObj, jobj->u);
        while (d != NULL) {
            mo = DP(HSD_MObj, d->mobj);
            if (mo != NULL && mo->tobj != 0) {
                t = DP(HSD_TObj, mo->tobj);
                while (t != NULL) {
                    if (lbl_802771D0.v == lbl_802771CC.v) {
                        DP_SET(lbl_802771C8, t);
                    }
                    lbl_802771D0.v++;
                    t = DP(HSD_TObj, t->next);
                }
            }
            d = DP(HSD_DObj, d->next);
        }
    }
}
EXTERN_C_END
