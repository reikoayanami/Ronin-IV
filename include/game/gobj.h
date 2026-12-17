/* RKO (27/09/26 11:35) — T5.25: sistema de GObj de HSD (game/gobj*.c, 0x801D7510-0x801D975C). Un GObj (0x38 B) está en la lista
 * de su p_link (ordenada por prioridad) y, si se dibuja, en la de su gx_link; lleva sus procesos (0x18 B, uno por
 * s_link: listas globales por s_link ordenadas por p_link), un objeto HSD de un «tipo» con su función de liberación y
 * datos de usuario. Mientras corre un proceso, destruir/mover su GObj o quitar el proceso se difiere (lbl_8024DBA8). */
#ifndef GAME_GOBJ_H
#define GAME_GOBJ_H
#include "game/sdk.h"
#include "guest/gmem.h"

/* el juego reserva los GObj alineados a 4 (objalloc): en el port el u64 no puede exigir 8 */
#if GMEM_TARGET_PC
typedef u64 gobj_u64 __attribute__((aligned(4)));
#else
typedef u64 gobj_u64;
#endif

typedef struct DISC_STRUCT HSD_GObj {
    u16 classifier;            /* 0x00 */
    u8 p_link;                 /* 0x02 */
    u8 gx_link;                /* 0x03 0xFF = no se dibuja */
    u8 p_priority;             /* 0x04 */
    u8 render_priority;        /* 0x05 */
    u8 obj_kind;               /* 0x06 0xFF = sin objeto */
    u8 user_data_kind;         /* 0x07 0xFF = sin datos */
    DISC_PTR(struct HSD_GObj) next;    /* 0x08 */
    DISC_PTR(struct HSD_GObj) prev;    /* 0x0C */
    DISC_PTR(struct HSD_GObj) next_gx; /* 0x10 */
    DISC_PTR(struct HSD_GObj) prev_gx; /* 0x14 */
    DISC_PTR(struct HSD_GObjProc) proc; /* 0x18 */
    gmem_u32 render_cb;        /* 0x1C void (HSD_GObj*, int pass) */
    gobj_u64 gxlink_prios;     /* 0x20 cámaras: gx_links que dibuja */
    DISC_PTR(void) hsd_obj;    /* 0x28 */
    DISC_PTR(void) user_data;  /* 0x2C */
    gmem_u32 user_data_remove; /* 0x30 void (void*) */
    u32 unk34;                 /* 0x34 */
} HSD_GObj;
GMEM_ASSERT_SIZE(HSD_GObj, 0x38);

typedef struct DISC_STRUCT HSD_GObjProc {
    DISC_PTR(struct HSD_GObjProc) child; /* 0x00 siguiente proceso del mismo GObj */
    DISC_PTR(struct HSD_GObjProc) next;  /* 0x04 lista global del s_link */
    DISC_PTR(struct HSD_GObjProc) prev;  /* 0x08 */
    u8 s_link;                 /* 0x0C */
    u8 flag_b7 : 1;            /* 0x0D bit 7 */
    u8 flag_b6 : 1;            /*      bit 6 (con cualquiera de los dos no se ejecuta) */
    u8 skip : 2;               /*      bits 5-4: fase del último frame ejecutado (0-2; 3 = recién creado) */
    u8 : 4;
    u8 pad0E[2];
    DISC_PTR(HSD_GObj) gobj;   /* 0x10 */
    gmem_u32 on_invoke;        /* 0x14 void (HSD_GObj*) */
} HSD_GObjProc;
GMEM_ASSERT_SIZE(HSD_GObjProc, 0x18);

/* tipos de objeto: nodos encadenados desde la estructura de inicialización */
typedef struct DISC_STRUCT HSD_ObjKindNode {
    DISC_PTR(struct HSD_ObjKindNode) next; /* 0x0 */
    u8 count;                  /* 0x4 */
    u8 pad[3];
    DISC_PTR(gu32) remove;     /* 0x8 count funciones void (void* obj) */
} HSD_ObjKindNode;

typedef struct DISC_STRUCT HSD_GObjLibInitDataType {
    u8 p_link_max;             /* 0x0 */
    u8 gx_link_max;            /* 0x1 */
    u8 gproc_pri_max;          /* 0x2 */
    u8 pad3;
    DISC_PTR(HSD_ObjKindNode) kinds; /* 0x4 */
} HSD_GObjLibInitDataType;

/* operaciones diferidas mientras corre un proceso */
typedef struct DISC_STRUCT HSD_GObjDeferred {
    u8 running : 1;            /* 0x0 bit 7: aplicando las diferidas */
    u8 destroy : 1;            /*      bit 6: destruir el GObj actual */
    u8 remove_proc : 1;        /*      bit 5: quitar el proceso actual */
    u8 move : 1;               /*      bit 4: mover el GObj actual de p_link */
    u8 : 4;
    u8 pad1[3];
    s32 type;                  /* 0x4 modo de enlace de la mudanza */
    u8 p_link;                 /* 0x8 */
    u8 priority;               /* 0x9 */
    u8 padA[2];
    DISC_PTR(HSD_GObj) other;  /* 0xC */
} HSD_GObjDeferred;
GMEM_ASSERT_SIZE(HSD_GObjDeferred, 0x10);

/* cabecera de 4 B de la inicialización, copiada en lbl_80277A80 */
typedef struct DISC_STRUCT HSD_GObjLinkMax {
    u8 p_link_max;
    u8 gx_link_max;
    u8 gproc_pri_max;
    u8 pad3;
} HSD_GObjLinkMax;

/* tablas del sistema (reservadas con HSD_Alloc): en MWCC son T**, en el port u32 BE */
#if GMEM_TARGET_DOL
#define GOBJ_TABLE(T, name) T** name
#define GOBJ_UTABLE(name) u32* name
#define GARR(name, i) ((name)[i])
#else
#define GOBJ_TABLE(T, name) GPTR(gu32) name
#define GOBJ_UTABLE(name) GPTR(gu32) name
#define GARR(name, i) (GVP(gu32, name)[i].v)
#endif

EXTERN_C_BEGIN
extern HSD_GObjLinkMax lbl_80277A80;          /* máximos de p_link / gx_link / s_link */
extern GPTR(HSD_ObjKindNode) lbl_80277A84;     /* tipos de objeto */
extern GOBJ_UTABLE(lbl_80277A88);                /* funciones de liberación por tipo */
extern GPTR(HSD_GObj) lbl_80277A8C;            /* GObj que se está dibujando (cámaras) */
extern GPTR(HSD_GObj) lbl_80277A90;            /* GObj que se está dibujando (gx_link extra) */
extern GPTR(HSD_GObj) lbl_80277A94;            /* GObj del proceso en curso */
extern GOBJ_TABLE(HSD_GObj, lbl_80277A98);     /* último de cada gx_link */
extern GOBJ_TABLE(HSD_GObj, lbl_80277A9C);     /* primero de cada gx_link */
extern GOBJ_TABLE(HSD_GObj, lbl_80277AA0);     /* último de cada p_link */
extern GOBJ_TABLE(HSD_GObj, lbl_80277AA4);     /* primero de cada p_link */
extern GPTR(HSD_GObjProc) lbl_80277AA8;        /* siguiente proceso a ejecutar */
extern s32 lbl_80277AAC;                       /* s_link en curso */
extern GPTR(HSD_GObjProc) lbl_80277AB0;        /* proceso en curso */
extern s32 lbl_80277AB4;                       /* fase del frame (0-2) */
extern GOBJ_TABLE(HSD_GObjProc, lbl_80277AB8); /* primero de cada s_link */
extern GOBJ_TABLE(HSD_GObjProc, lbl_80277ABC); /* último de cada (s_link, p_link) */
extern HSD_GObjDeferred lbl_8024DBA8;
struct HSD_ObjAllocData;
extern struct HSD_ObjAllocData lbl_8024DB50;   /* GObj (0x38 B) */
extern struct HSD_ObjAllocData lbl_8024DB7C;   /* procesos (0x18 B) */

typedef void (*GObjProcFn)(HSD_GObj* gobj);
typedef void (*GObjRenderFn)(HSD_GObj* gobj, int pass);
typedef void (*GObjRemoveFn)(void* obj);

HSD_GObj* HSD_GObjLibInitData(int type, u16 classifier, u8 p_link, u8 priority, HSD_GObj* other);
HSD_GObj* fn_801D7D88(u16 classifier, u8 p_link, u8 priority);
HSD_GObj* fn_801D7DC4(u16 classifier, u8 p_link, u8 priority);
HSD_GObj* fn_801D7E00(u16 classifier, HSD_GObj* other);
HSD_GObj* fn_801D7E34(u16 classifier, HSD_GObj* other);
void fn_801D7E68(HSD_GObj* gobj);
void fn_801D7F50(int type, HSD_GObj* gobj, u8 p_link, u8 priority, HSD_GObj* other);
void fn_801D7510(HSD_GObjProc* proc);
void fn_801D765C(HSD_GObjProc* proc);
HSD_GObjProc* GObj_CreateProcWithCallback(HSD_GObj* gobj, void* cb, u8 s_link);
void fn_801D7800(HSD_GObjProc* proc);
void fn_801D7944(HSD_GObj* gobj);
void fn_801D87D0(HSD_GObj* gobj);
void fn_801D8EDC(HSD_GObj* gobj);
void fn_801D8FB4(HSD_GObj* gobj);
EXTERN_C_END
#endif
