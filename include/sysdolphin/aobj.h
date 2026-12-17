/* RKO (30/09/26 22:42) — T5.45: objeto de animación de HSD (AObj, baselib/aobj.c): fotograma actual, de rebobinado y
 * de fin, velocidad, lista de FObj (pistas) y el JObj al que se ata (restricción de posición). Offsets verificados contra
 * el asm de G4NJDA (HSD_AObjAlloc, HSD_AObjLoadDesc, HSD_AObjInterpretAnim). Solo para el C del port. */
#ifndef SYSDOLPHIN_AOBJ_H
#define SYSDOLPHIN_AOBJ_H
#include "game/sdk.h"
#include "guest/gmem.h"

#define AOBJ_REWINDED   0x04000000u /* dio la vuelta (bucle) en el último paso */
#define AOBJ_FIRST_PLAY 0x08000000u /* recién pedida: el primer paso no avanza */
#define AOBJ_NO_UPDATE  0x10000000u /* interpreta las pistas sin llamar al update del objeto */
#define AOBJ_LOOP       0x20000000u
#define AOBJ_NO_ANIM    0x40000000u /* parada (terminada o sin pedir) */

typedef struct DISC_STRUCT HSD_AObj {
    u32 flags;                 /* 0x00 */
    f32 curr_frame;            /* 0x04 */
    f32 rewind_frame;          /* 0x08 */
    f32 end_frame;             /* 0x0C */
    f32 framerate;             /* 0x10 */
    DISC_PTR(void) fobj;       /* 0x14 HSD_FObj (lista) */
    DISC_PTR(void) hsd_obj;    /* 0x18 HSD_JObj */
} HSD_AObj;
GMEM_ASSERT_SIZE(HSD_AObj, 0x1C);

typedef struct DISC_STRUCT HSD_AObjDesc {
    u32 flags;                 /* 0x00 solo cuentan AOBJ_NO_UPDATE | AOBJ_LOOP */
    f32 end_frame;             /* 0x04 */
    DISC_PTR(void) fobjdesc;   /* 0x08 */
    u32 obj_id;                /* 0x0C ID del JObj (o su descriptor si no está en la tabla) */
} HSD_AObjDesc;
GMEM_ASSERT_SIZE(HSD_AObjDesc, 0x10);

/* nodo de la lista de callbacks de fin de animación (lbl_80277940) */
typedef struct DISC_STRUCT HSD_AObjCallBack {
    DISC_PTR(struct HSD_AObjCallBack) next; /* 0x0 */
    gmem_u32 func;             /* 0x4 void (void) */
} HSD_AObjCallBack;

void HSD_AObjInvokeCallBacks(void);
void HSD_AObjReqAnim(HSD_AObj* aobj, f32 frame);
/* void* en Remove e InterpretAnim: firmas ya usadas por jobj.h y dobj.c; update = dirección de consola de la función
 * de actualización del objeto, void (void* obj, u32 type, void* val) */
void HSD_AObjInterpretAnim(void* aobj, void* obj, gmem_u32 update);
HSD_AObj* HSD_AObjLoadDesc(HSD_AObjDesc* desc);
void HSD_AObjRemove(void* aobj);
HSD_AObj* HSD_AObjAlloc(void);
void HSD_AObjFree(HSD_AObj* aobj);
void HSD_AObjSetRewindFrame(HSD_AObj* aobj, f32 frame);
void HSD_AObjSetEndFrame(HSD_AObj* aobj, f32 frame);
#endif
