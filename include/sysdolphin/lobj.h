/* RKO (30/09/26 22:47) — T5.45: luces de HSD (LObj, baselib/lobj.c; en el mapa de GNT4, game/lobj.c): clase hsdLObj
 * (hija de hsdObj), su descriptor en los .dat y su animación. Una LObj lleva dos GXLightObj (difusa y especular), sus
 * WObj de posición y objetivo y los parámetros de atenuación (en crudo o spot + distancia). Las luces «actuales» son
 * una HSD_SList ordenada por prioridad (lbl_80277954); HSD_LObjSetupInit elige las activas del frame (8 por número +
 * la ambiental en el hueco 8). Offsets verificados contra el asm de G4NJDA (LObjLoad, HSD_LObjSetupInit,
 * LObjUpdateFunc). Solo para el C del port. */
#ifndef SYSDOLPHIN_LOBJ_H
#define SYSDOLPHIN_LOBJ_H
#include "sysdolphin/jobj.h"       /* HSD_Obj, HSD_Vec3 */
#include "sysdolphin/initialize.h" /* GXColor, GXLightObj */

/* flags (u16 en +0x08) */
#define LOBJ_TYPE_MASK   0x0003u /* 0 ambiental, 1 infinita (direccional), 2 puntual, 3 foco */
#define LOBJ_AMBIENT     0u
#define LOBJ_INFINITE    1u
#define LOBJ_POINT       2u
#define LOBJ_SPOT        3u
#define LOBJ_DIFFUSE     0x0004u
#define LOBJ_SPECULAR    0x0008u
#define LOBJ_ALPHA       0x0010u
#define LOBJ_HIDDEN      0x0020u
#define LOBJ_RAW_PARAM   0x0040u /* atenuación en crudo (a0..k2) en vez de spot + distancia */
#define LOBJ_DIFF_DIRTY  0x0080u /* hay que volver a cargar la luz difusa en GX */
#define LOBJ_SPEC_DIRTY  0x0100u /* ídem la especular */

/* parámetros en +0x20: foco + distancia o atenuación en crudo (LOBJ_RAW_PARAM) */
typedef struct DISC_STRUCT HSD_LObjSpot {
    f32 cutoff;                /* 0x20 */
    u32 spot_func;             /* 0x24 GXSpotFn */
    f32 ref_br;                /* 0x28 */
    f32 ref_dist;              /* 0x2C */
    u32 dist_func;             /* 0x30 GXDistAttnFn */
    u8 pad34[4];
} HSD_LObjSpot;
typedef struct DISC_STRUCT HSD_LObjAttn {
    f32 a0, a1, a2;            /* 0x20 atenuación angular */
    f32 k0, k1, k2;            /* 0x2C atenuación por distancia */
} HSD_LObjAttn;
typedef union DISC_STRUCT HSD_LObjParam {
    HSD_LObjSpot spot;
    HSD_LObjAttn attn;
} HSD_LObjParam;

typedef struct DISC_STRUCT HSD_LObj {
    HSD_Obj object;            /* 0x00 */
    u16 flags;                 /* 0x08 */
    u16 priority;              /* 0x0A (la lista actual compara su byte bajo) */
    DISC_PTR(struct HSD_LObj) next; /* 0x0C */
    GXColor color;             /* 0x10 */
    GXColor hw_color;          /* 0x14 el que se cargó en GX */
    DISC_PTR(void) position;   /* 0x18 HSD_WObj */
    DISC_PTR(void) interest;   /* 0x1C HSD_WObj */
    HSD_LObjParam u;           /* 0x20 */
    f32 shininess;             /* 0x38 */
    f32 lvec[3];               /* 0x3C dirección (infinita) o posición (puntual/foco) de la especular, en vista */
    DISC_PTR(void) aobj;       /* 0x48 */
    u32 id;                    /* 0x4C GXLightID de la difusa */
    GXLightObj lightobj;       /* 0x50 */
    u32 spec_id;               /* 0x90 GXLightID de la especular (0 = sin) */
    GXLightObj spec_lightobj;  /* 0x94 */
} HSD_LObj;
GMEM_ASSERT_SIZE(HSD_LObj, 0xD4);

typedef struct DISC_STRUCT HSD_LObjInfo {
    HSD_ClassInfo parent;      /* 0x00 */
    gmem_u32 load;             /* 0x3C int (HSD_LObj*, HSD_LightDesc*) */
    gmem_u32 update;           /* 0x40 void (void* obj, u32 type, void* val) */
} HSD_LObjInfo;
GMEM_ASSERT_SIZE(HSD_LObjInfo, 0x44);

/* descriptor en los .dat */
typedef struct DISC_STRUCT HSD_LightPointDesc {
    f32 ref_br;                /* 0x0 */
    f32 ref_dist;              /* 0x4 */
    u32 dist_func;             /* 0x8 */
} HSD_LightPointDesc;
typedef struct DISC_STRUCT HSD_LightSpotDesc {
    f32 cutoff;                /* 0x00 */
    u32 spot_func;             /* 0x04 */
    f32 ref_br;                /* 0x08 */
    f32 ref_dist;              /* 0x0C */
    u32 dist_func;             /* 0x10 */
} HSD_LightSpotDesc;
typedef struct DISC_STRUCT HSD_LightAttnDesc {
    f32 a0, a1, a2, k0, k1, k2; /* 0x00 */
} HSD_LightAttnDesc;

typedef struct DISC_STRUCT HSD_LightDesc {
    DISC_PTR(char) class_name; /* 0x00 */
    DISC_PTR(struct HSD_LightDesc) next; /* 0x04 */
    u16 flags;                 /* 0x08 */
    u16 attnflags;             /* 0x0A bit 0: u es HSD_LightAttnDesc (en crudo) */
    GXColor color;             /* 0x0C */
    DISC_PTR(void) position;   /* 0x10 HSD_WObjDesc */
    DISC_PTR(void) interest;   /* 0x14 HSD_WObjDesc (solo foco) */
    DISC_PTR(void) u;          /* 0x18 HSD_LightPointDesc / HSD_LightSpotDesc / HSD_LightAttnDesc */
} HSD_LightDesc;
GMEM_ASSERT_SIZE(HSD_LightDesc, 0x1C);

typedef struct DISC_STRUCT HSD_LightAnim {
    DISC_PTR(struct HSD_LightAnim) next; /* 0x0 */
    DISC_PTR(void) aobjdesc;   /* 0x4 */
    DISC_PTR(void) position_anim; /* 0x8 animación del WObj de posición */
    DISC_PTR(void) interest_anim; /* 0xC ídem del objetivo */
} HSD_LightAnim;
GMEM_ASSERT_SIZE(HSD_LightAnim, 0x10);

/* Firmas: las que ya declaraban otros ficheros del port (void* en DeleteCurrentAll, SetPosition, SetDistAttn y
 * LoadDesc; int en Index2LightID) se conservan tal cual. El GXColor de SetColor y Setup va por puntero, como lo pasa
 * el DOL (r4 = copia en la pila del llamador; GXInitLightColor, en cambio, lo recibe por valor en el port). */
void HSD_LObjSetFlags(HSD_LObj* lobj, u32 flags);
void HSD_LObjClearFlags(HSD_LObj* lobj, u32 flags);
u32 HSD_LObjGetLightMaskDiffuse(void);
u32 HSD_LObjGetLightMaskAttnFunc(void);
u32 HSD_LObjGetLightMaskAlpha(void);
u32 HSD_LObjGetLightMaskSpecular(void);
s32 HSD_LObjGetNbActive(void);
HSD_LObj* HSD_LObjGetActiveByID(s32 id);
HSD_LObj* HSD_LObjGetActiveByIndex(s32 idx);
void LObjUpdateFunc(void* obj, u32 type, void* val);
void HSD_LObjAnimAll(HSD_LObj* lobj);
void HSD_LObjReqAnimByFlags(HSD_LObj* lobj, f32 frame);
void HSD_LObjGetLightVector(HSD_LObj* lobj, void* dir);
void HSD_LObjSetup(HSD_LObj* lobj, const GXColor* color, f32 shininess);
void HSD_LObjSetupSpecularInit(f32* vmtx);
void HSD_LObjSetupInit(void* cobj);
void HSD_LObjAddCurrent(HSD_LObj* lobj);
void HSD_LObjDeleteCurrent(HSD_LObj* lobj);
void HSD_LObjDeleteCurrentAll(void* lobj);
HSD_LObj* HSD_LObjGetCurrentByType(u32 type);
s32 HSD_LightID2Index(s32 id);
int HSD_Index2LightID(int i);
void HSD_LObjRemoveAll(HSD_LObj* lobj);
void HSD_LObjSetColor(HSD_LObj* lobj, const GXColor* color);
void HSD_LObjSetSpot(HSD_LObj* lobj, f32 cutoff, u32 spot_func);
void HSD_LObjSetDistAttn(void* lobj, f32 ref_dist, f32 ref_br, int func);
void HSD_LObjSetPosition(void* lobj, HSD_Vec3* pos);
s32 HSD_LObjGetPosition(HSD_LObj* lobj, void* pos);
void HSD_LObjSetInterest(HSD_LObj* lobj, HSD_Vec3* at);
s32 HSD_LObjGetInterest(HSD_LObj* lobj, void* at);
HSD_LObj* HSD_LObjAlloc(void);
void* HSD_LObjGetPositionWObj(HSD_LObj* lobj);
void* HSD_LObjGetInterestWObj(HSD_LObj* lobj);
s32 LObjLoad(HSD_LObj* lobj, HSD_LightDesc* desc);
void* HSD_LObjLoadDesc(void* desc);
void HSD_LObjAddAnimAll(HSD_LObj* lobj, HSD_LightAnim* anim);
void LObjRelease(HSD_LObj* lobj);
void LObjAmnesia(HSD_ClassInfo* info);
void LObjInfoInit(void);
#endif
