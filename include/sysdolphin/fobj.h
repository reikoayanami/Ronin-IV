/* RKO (30/09/26 22:48) — T5.45: curvas de animación de HSD (FObj, baselib/fobj.c). Una FObj recorre un flujo de claves
 * codificado (ad_head, length bytes): cada paquete empieza por un byte op (bits 0-3) + nº de claves (bits 4-6, y
 * varint si el bit 7) y sus valores van en el formato frac_value / frac_slope (float LE si es 0; si no, tipo en los
 * bits 5-7 —0x20 s16, 0x40 u16, 0x60 s8, 0x80 u8— y escala 1 << bits 0-4). Offsets verificados contra el asm de G4NJDA
 * (HSD_FObjLoadDesc, FObjLoadData, HSD_FObjInterpretAnim, HSD_FObjReqAnimAll). Solo se incluye desde la sección del
 * port (#else) de los .c: en la sección __MWERKS__ las funciones van declaradas sin prototipo. */
#ifndef SYSDOLPHIN_FOBJ_H
#define SYSDOLPHIN_FOBJ_H
#include "guest/gmem.h"

/* op / op_intrp */
#define HSD_A_OP_NONE 0
#define HSD_A_OP_CON  1 /* constante */
#define HSD_A_OP_LIN  2 /* lineal */
#define HSD_A_OP_SPL0 3 /* spline con pendiente 0 */
#define HSD_A_OP_SPL  4 /* spline */
#define HSD_A_OP_SLP  5 /* solo pendiente */
#define HSD_A_OP_KEY  6 /* clave */

/* flags: bits 0-3 = estado del intérprete (0 parado, 1-2 cargar datos, 3 leer duración, 4 avanzar, 5 esperar,
 * 6 fin de flujo) */
#define FOBJ_STATE_MASK 0x0F
#define FOBJ_FTERM_NEW  0x20 /* duración recién leída: recalcular la pendiente lineal */
#define FOBJ_KEY_PEND   0x40 /* clave leída pendiente de aplicar */
#define FOBJ_KEY_VALUE  0x80 /* valor de clave por entregar al objeto */

typedef struct DISC_STRUCT HSD_FObj {
    DISC_PTR(struct HSD_FObj) next; /* 0x00 */
    DISC_PTR(u8) ad;           /* 0x04 cursor en el flujo de claves */
    DISC_PTR(u8) ad_head;      /* 0x08 */
    u32 length;                /* 0x0C */
    u8 flags;                  /* 0x10 */
    u8 op;                     /* 0x11 */
    u8 op_intrp;               /* 0x12 */
    u8 obj_type;               /* 0x13 pista que se pasa al callback */
    u8 frac_value;             /* 0x14 */
    u8 frac_slope;             /* 0x15 */
    u16 nb_pack;               /* 0x16 claves restantes del paquete */
    s16 startframe;            /* 0x18 */
    u16 fterm;                 /* 0x1A duración del tramo */
    f32 time;                  /* 0x1C */
    f32 p0;                    /* 0x20 */
    f32 p1;                    /* 0x24 */
    f32 d0;                    /* 0x28 */
    f32 d1;                    /* 0x2C */
} HSD_FObj;
GMEM_ASSERT_SIZE(HSD_FObj, 0x30);

typedef struct DISC_STRUCT HSD_FObjDesc {
    DISC_PTR(struct HSD_FObjDesc) next; /* 0x00 */
    u32 length;                /* 0x04 */
    f32 startframe;            /* 0x08 */
    u8 type;                   /* 0x0C */
    u8 frac_value;             /* 0x0D */
    u8 frac_slope;             /* 0x0E */
    u8 pad;                    /* 0x0F */
    DISC_PTR(u8) ad;           /* 0x10 */
} HSD_FObjDesc;
GMEM_ASSERT_SIZE(HSD_FObjDesc, 0x14);

/* Callback de actualización: obj y val son los del llamador; val apunta a un gf32 (simple en big-endian, en la pila
 * del intérprete). En el port el parámetro lleva la dirección de consola de la función (GFNP) y se llama con
 * GFNCALL(HSD_ObjUpdateFunc, GA_RAW(cb)). */
typedef void (*HSD_ObjUpdateFunc)(void* obj, u32 type, void* val);

HSD_FObj* HSD_FObjAlloc(void);
void HSD_FObjFree(HSD_FObj* fobj);
void HSD_FObjRemove(HSD_FObj* fobj);
void HSD_FObjRemoveAll(HSD_FObj* fobj);
HSD_FObj* HSD_FObjLoadDesc(HSD_FObjDesc* desc);
void HSD_FObjReqAnimAll(HSD_FObj* fobj, f32 startframe);
void HSD_FObjStopAnimAll(HSD_FObj* fobj, void* obj, HSD_ObjUpdateFunc obj_update, f32 rate);
void HSD_FObjInterpretAnim(HSD_FObj* fobj, void* obj, HSD_ObjUpdateFunc obj_update, f32 rate);
void HSD_FObjInterpretAnimAll(HSD_FObj* fobj, void* obj, HSD_ObjUpdateFunc obj_update, f32 rate);
f32 splGetHelmite(f32 fterm, f32 time, f32 p0, f32 p1, f32 d0, f32 d1);
#endif
