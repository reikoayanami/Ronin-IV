/* RKO (30/09/26 22:47) — T5.45: restricciones de referencia de HSD (RObj, baselib/robj.c): lista encadenada de
 * restricciones de un JObj/WObj con su tipo en los flags y su propia animación (AObj). Offsets verificados contra el asm
 * de G4NJDA (HSD_RObjGetByType, HSD_RObjAnimAll, HSD_RObjAddAnimAll). Solo para el C del port: los punteros de RObj van
 * como void* en las firmas, como ya los declaran jobj.h, modeldyn.c, wobj.c y jobj8.c. */
#ifndef SYSDOLPHIN_ROBJ_H
#define SYSDOLPHIN_ROBJ_H
#include "game/sdk.h"
#include "guest/gmem.h"

#define ROBJ_ACTIVE    0x80000000u /* restricción activa (la anima RObjUpdateFunc con el canal 1) */
#define ROBJ_TYPE_MASK 0x70000000u
#define ROBJ_CNST_MASK 0x0FFFFFFFu

typedef struct DISC_STRUCT HSD_RObj {
    DISC_PTR(struct HSD_RObj) next; /* 0x00 */
    u32 flags;                 /* 0x04 */
    u8 u[0x10];                /* 0x08 según el tipo (JObj, límites, expresión…) */
    DISC_PTR(void) aobj;       /* 0x18 */
} HSD_RObj;

/* animación de una restricción en los .dat (lista paralela a la de RObj) */
typedef struct DISC_STRUCT HSD_RObjAnimJoint {
    DISC_PTR(struct HSD_RObjAnimJoint) next; /* 0x0 */
    DISC_PTR(void) aobjdesc;   /* 0x4 */
} HSD_RObjAnimJoint;

u32 HSD_RObjGetFlags(void* robj);
void HSD_RObjSetFlags(void* robj, u32 flags);
void HSD_RObjClearFlags(void* robj, u32 flags);
void* HSD_RObjGetByType(void* robj, u32 type, u32 subtype);
void RObjUpdateFunc(void* obj, u32 type, void* val);
void HSD_RObjAnimAll(void* robj);
void HSD_RObjReqAnimAllByFlags(void* robj, u32 flags, f32 frame);
void HSD_RObjReqAnimAll(void* robj, f32 frame);
void HSD_RObjAddAnimAll(void* robj, void* anim);
void HSD_RObjRemoveAll(void* robj);
void* HSD_RObjLoadDesc(void* desc);
void HSD_RObjResolveRefsAll(void* robj, void* desc);

/* RKO (01/10/26 08:05) — T5.46: tipos de restricción, descriptor de RObj y expresiones (Rvalue). Offsets verificados contra
 * el asm de G4NJDA (HSD_RObjLoadDesc, HSD_RObjResolveRefsAll, expLoadDesc, bcexpLoadDesc, expEvaluate). La unión de
 * +0x08 de HSD_RObj se lee con desplazamientos (ROBJ_U32/ROBJ_F32/ROBJ_EXP). */
#define ROBJ_TYPE_EXP      0x00000000u /* expresión (función C) */
#define ROBJ_TYPE_REFJOBJ  0x10000000u /* JObj de referencia (posición, dirección, arriba, dirección de escala) */
#define ROBJ_TYPE_LIMIT    0x20000000u /* límite de rotación/traslación */
#define ROBJ_TYPE_BYTECODE 0x30000000u /* expresión en bytecode (al cargarla pasa a tipo 0) */
#define ROBJ_TYPE_IKHINT   0x40000000u /* dos floats */

#define ROBJ_U32(r, off) (((gu32*)((u8*)(r) + 8 + (off)))->v)
#define ROBJ_F32(r, off) (((gf32*)((u8*)(r) + 8 + (off)))->v)
#define ROBJ_EXP(r)      ((HSD_Exp*)((u8*)(r) + 8))

typedef struct DISC_STRUCT HSD_RObjDesc {
    DISC_PTR(struct HSD_RObjDesc) next; /* 0x0 */
    u32 flags;                 /* 0x4 */
    gmem_u32 u;                /* 0x8 ID del JObj / límite (f32) / HSD_ExpDesc* / f32[2]* */
} HSD_RObjDesc;
GMEM_ASSERT_SIZE(HSD_RObjDesc, 0xC);

/* argumento de una expresión: los bits de flags eligen qué valores del JObj se pasan */
typedef struct DISC_STRUCT HSD_Rvalue {
    DISC_PTR(struct HSD_Rvalue) next; /* 0x0 */
    u32 flags;                 /* 0x4 */
    DISC_PTR(void) jobj;       /* 0x8 HSD_JObj */
} HSD_Rvalue;
GMEM_ASSERT_SIZE(HSD_Rvalue, 0xC);

/* lista de argumentos en el .dat (termina en id 0) */
typedef struct DISC_STRUCT HSD_RvalueList {
    u32 flags;                 /* 0x0 */
    u32 id;                    /* 0x4 ID del JObj */
} HSD_RvalueList;

typedef struct DISC_STRUCT HSD_Exp {
    gmem_u32 func;             /* 0x0 f32 (*)(f32* args) o bytecode */
    DISC_PTR(HSD_Rvalue) rvalue; /* 0x4 */
    u32 nb_args;               /* 0x8 0xFFFFFFFF = sin contar */
    u8 is_bytecode;            /* 0xC */
    u8 pad[3];
} HSD_Exp;
GMEM_ASSERT_SIZE(HSD_Exp, 0x10);

typedef struct DISC_STRUCT HSD_ExpDesc {
    gmem_u32 func;             /* 0x0 */
    DISC_PTR(HSD_RvalueList) rvalue; /* 0x4 */
} HSD_ExpDesc;

HSD_RObj* HSD_RObjAlloc(void);
void HSD_RObjFree(HSD_RObj* robj);
#endif
