/* RKO (27/09/26 13:54) — T5.31: trozo de una TU sin nombre (0x800851A8-0x800852FC, G4NJDA): registro de texturas por id (tabla
 * lbl_8022B168: máximo, cuenta, datos[] e ids[]). load_texture da de alta o reemplaza, get_texture_by_id busca y
 * set_loaded_texture_bytes cambia los datos de un id. */
#include "guest/gmem.h"
#include "game/cxx.h"
#include "game/slib.h"

typedef struct DISC_STRUCT TexReg {
    u16 max;                   /* 0x0 */
    u16 count;                 /* 0x2 */
    DISC_PTR(gu32) data;       /* 0x4 */
    DISC_PTR(gu16) ids;        /* 0x8 */
    DISC_PTR(void) head[8];    /* 0x0C objetos de textura por capa (init_hsd_texture_obj) */
    DISC_PTR(void) tail[8];    /* 0x2C */
} TexReg;

/* color por defecto de un objeto 2D (0x18 B) */
typedef struct DISC_STRUCT TexColor {
    u32 unk0;                  /* 0x00 */
    u32 unk4;                  /* 0x04 */
    u8 unk8;                   /* 0x08 */
    u8 unk9;                   /* 0x09 */
    u8 padA[2];
    u8 unkC;                   /* 0x0C */
    u8 unkD;                   /* 0x0D */
    u8 padE[2];
    u32 unk10;                 /* 0x10 */
    u32 unk14;                 /* 0x14 */
} TexColor;

EXTERN_C_BEGIN
extern TexReg lbl_8022B168;

void* get_texture_by_id(u16 id) {
    void* tex = NULL;
    gu16* p;
    u32 i;

    if (id != 0) {
        p = DP(gu16, lbl_8022B168.ids);
        for (i = 0; i < lbl_8022B168.count; p++, i++) {
            if (id == p->v) {
                tex = DP(void, DP(gu32, lbl_8022B168.data)[i].v);
                break;
            }
        }
    }
    return tex;
}

void set_loaded_texture_bytes(void* data, u16 id) {
    s32 i;

    for (i = 0; i < lbl_8022B168.count; i++) {
        if (id == DP(gu16, lbl_8022B168.ids)[i].v) {
            DP(gu32, lbl_8022B168.data)[i].v = GADDR(data);
        }
    }
}

s32 load_texture(void* data, u16 id) {
    TexReg* t;
    u32 n;
    gu16* ids;
    gu16* p;
    u32 i;

    if (data != NULL && id != 0) {
        t = &lbl_8022B168;
        i = 0;
        ids = DP(gu16, t->ids);
        n = t->count;
        for (p = ids; i < n; p++, i++) {
            if (id == p->v) {
                break;
            }
        }
        if (i == n) {
            if (n >= lbl_8022B168.max) {
                return 1;
            }
            ids[i].v = id;
            t->count++;
        }
        DP(gu32, lbl_8022B168.data)[i].v = GADDR(data);
        return 0;
    }
    return -1;
}
/* alta sin reemplazo: 2 si el id ya estaba, 1 si no cabe, 0 si se añadió, -1 si faltan datos o id */
s32 fn_800852FC(void* data, u16 id) {
    TexReg* t;
    gu16* p;
    u32 n;
    u32 i;

    if (data != NULL && id != 0) {
        t = &lbl_8022B168;
        n = t->count;
        if (n < t->max) {
            p = DP(gu16, t->ids);
            for (i = 0; i < n; p++, i++) {
                if (id == p->v) {
                    return 2;
                }
            }
            DP(gu32, lbl_8022B168.data)[i].v = GADDR(data);
            DP(gu16, t->ids)[i].v = id;
            t->count++;
            return 0;
        }
        return 1;
    }
    return -1;
}

void fn_8008539C(TexColor* c) {
    c->unk0 = 0;
    c->unk9 = 0x80;
    c->unk8 = 0x80;
    c->unk10 = 0;
    c->unk4 = 0;
    c->unkD = 0x80;
    c->unkC = 0x80;
    c->unk14 = 0;
}

/* vaciar el registro */
#if defined(__MWERKS__)
/* NONMATCHING en C: diferencias de registros/estructura tras el tope de 15 min. El DOL usa el asm original; el port, el C. */
asm void fn_800853C8(TexReg* t) {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r3
    lis r3, lbl_80222BA8@ha
    lwz r4, 0x4(r31)
    addi r3, r3, lbl_80222BA8@l
    bl SLIB_M_Free
    lis r3, lbl_80222BA8@ha
    lwz r4, 0x8(r31)
    addi r3, r3, lbl_80222BA8@l
    bl SLIB_M_Free
    li r0, 0x0
    sth r0, 0x0(r31)
    sth r0, 0x2(r31)
    stw r0, 0x4(r31)
    stw r0, 0x8(r31)
    lwz r31, 0xc(r1)
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}
#else
void fn_800853C8(TexReg* t) {
    SLIB_M_Free(GADDR(lbl_80222BA8), DP(void, t->data));
    SLIB_M_Free(GADDR(lbl_80222BA8), DP(void, t->ids));
    t->max = 0;
    t->count = 0;
    t->data = 0;
    t->ids = 0;
}
#endif

/* reservar el registro para n texturas */
void fn_80085424(TexReg* t, u16 n) {
    s32 i;

    t->max = n;
    t->count = 0;
    DP_SET(t->data, (gu32*)F_LoadMalloc(lbl_80222BA8, n * 4));
    DP_SET(t->ids, (gu16*)F_LoadMalloc(lbl_80222BA8, n * 2));
    for (i = 0; i < 8; i++) {
        t->tail[i] = 0;
        t->head[i] = 0;
    }
}
EXTERN_C_END
