/* RKO (27/09/26 11:16) — T5.24: modelos 3D del juego (game/model.c y su trozo anterior model0.c). Un GameModel (0x134 B)
 * lleva el JObj raíz del .dat y, detrás, un hueco de 0xB4 B por articulación animada (tablas A/B del .jcv: la 1.ª
 * palabra es la cuenta y después el índice de JObj/DObj de cada hueco en el orden del recorrido del árbol). */
#ifndef GAME_MODEL_H
#define GAME_MODEL_H
#include "game/obj.h"

typedef struct DISC_STRUCT GameModel {
    s32 unk0;                  /* 0x000 */
    s32 unk4;                  /* 0x004 */
    ObjLink link;              /* 0x008 en la lista global */
    ObjLink anims;             /* 0x014 lista propia (centinela) */
    DISC_PTR(ObjEntry) obj;    /* 0x020 .dat del que sale */
    DISC_PTR(void) desc;       /* 0x024 descriptor del modelo en la escena */
    DISC_PTR(s16) animA;       /* 0x028 tablas del .jcv (la 1.ª palabra es la cuenta) */
    DISC_PTR(s16) animB;       /* 0x02C */
    s32 unk30;                 /* 0x030 */
    DISC_PTR(void) jobj;       /* 0x034 HSD_JObj raíz */
    s32 nslots;                /* 0x038 */
    DISC_PTR(void) slots;      /* 0x03C nslots × 0xB4 detrás del modelo */
    f32 mtx[4][12];            /* 0x040 4 matrices 3×4 */
    s32 unk100;                /* 0x100 */
    s32 unk104;                /* 0x104 */
    s32 unk108;                /* 0x108 */
    s32 unk10C;                /* 0x10C */
    s32 unk110;                /* 0x110 1 con luces del escenario (grupo 0x46, 0x09/0x0A) */
    s32 unk114;                /* 0x114 */
    s32 unk118;                /* 0x118 */
    s32 unk11C;                /* 0x11C -1 */
    s32 unk120;                /* 0x120 -1 */
    DISC_PTR(struct GameModel) twin; /* 0x124 segundo modelo (flag 0x20) */
    s32 unk128;                /* 0x128 */
    s16 unk12C;                /* 0x12C */
    s16 unk12E;                /* 0x12E */
    s32 unk130;                /* 0x130 */
} GameModel;
GMEM_ASSERT_SIZE(GameModel, 0x134);

typedef struct DISC_STRUCT ModelList {
    s16 count;                 /* 0x0 */
    u8 pad2[2];
    ObjLink list;              /* 0x4 centinela (owner = 1) */
} ModelList;
GMEM_ASSERT_SIZE(ModelList, 0x10);

typedef struct DISC_STRUCT JcvEntry {
    DISC_PTR(s16) a;
    DISC_PTR(s16) b;
} JcvEntry;

/* hueco de animación de una articulación */
typedef struct DISC_STRUCT ModelSlot {
    u32 flags;                 /* 0x00 0x1C0 al crearse; 0x20 = matriz SRT de reposo; 8 (hueco 0) = enlazado */
    f32 params[16];            /* 0x04 valores por defecto (lbl_8020A3CC) */
    f32 mtx[12];               /* 0x44 */
    f32 rest[12];              /* 0x74 matriz de reposo (SRT del descriptor) */
    DISC_PTR(GameModel) model; /* 0xA4 */
    DISC_PTR(void) jobj;       /* 0xA8 HSD_JObj de la articulación */
    DISC_PTR(void) saved_desc; /* 0xAC descriptor original del JObj mientras el hueco lo sustituye */
    DISC_PTR(void) dobj;       /* 0xB0 HSD_DObj elegido por la tabla B */
} ModelSlot;
GMEM_ASSERT_SIZE(ModelSlot, 0xB4);

/* RKO (27/09/26 12:27) — T5.26: reproductor de movimiento de un modelo (model2.c) y estado por articulación */
typedef struct DISC_STRUCT MotChannel {
    u32 unk0;                  /* 0x00 */
    u32 unk4;                  /* 0x04 */
    f32 unk8;                  /* 0x08 0.0 */
    u32 unkC;                  /* 0x0C */
    f32 value[4];              /* 0x10 por defecto de lbl_8020A3CC */
    u32 unk20;                 /* 0x20 */
    u32 unk24;                 /* 0x24 */
    DISC_PTR(void) table;      /* 0x28 lbl_8020A40C + 0x10 · canal */
    u32 unk2C;                 /* 0x2C */
} MotChannel;
GMEM_ASSERT_SIZE(MotChannel, 0x30);

typedef struct DISC_STRUCT MotJoint {
    u32 flags;                 /* 0x00 0x01000000 */
    u32 unk4;                  /* 0x04 */
    u32 unk8;                  /* 0x08 */
    DISC_PTR(ModelSlot) slot;  /* 0x0C hueco del modelo (si tiene JObj) */
    MotChannel ch[3];          /* 0x10 */
} MotJoint;
GMEM_ASSERT_SIZE(MotJoint, 0xA0);

typedef struct DISC_STRUCT MotPlayer {
    u32 flags;                 /* 0x00 2 al crearse; 4 = tabla de reasignación B */
    DISC_PTR(MotJoint) joints; /* 0x04 */
    DISC_PTR(ModelSlot) slots; /* 0x08 huecos del modelo */
    f32 frame;                 /* 0x0C 0.0 */
    f32 speed;                 /* 0x10 1/60 */
    f32 unk14;                 /* 0x14 */
    u32 unk18;                 /* 0x18 */
    u32 unk1C;                 /* 0x1C */
    u32 unk20;                 /* 0x20 */
    DISC_PTR(s16) remapA;      /* 0x24 tablas de reasignación de articulaciones (s16: cuenta + índices) */
    DISC_PTR(s16) remapB;      /* 0x28 */
    s32 njoints;               /* 0x2C */
    DISC_PTR(f32) mtx;         /* 0x30 modelo + 0xA0 */
    DISC_PTR(gu32) anims;      /* 0x34 tabla de animaciones */
    s32 nanims;                /* 0x38 */
    DISC_PTR(GameModel) model; /* 0x3C */
} MotPlayer;
GMEM_ASSERT_SIZE(MotPlayer, 0x40);

MotPlayer* fn_8006EBCC(GameModel* m, int n, int nanims, int mode);
void fn_8006D438(MotPlayer* p, int x);
void fn_8006E154(MotPlayer* p, int mode);
void fn_800660C8(GameModel* m);
void fn_80065FD0(GameModel* m, int mode);
void fn_8006F16C(ModelSlot* slot, int x);
#endif
