/* RKO (27/09/26 10:55) — T5.24: objetos de HSD con referencias (hsdObj) y el árbol de articulaciones (JObj, baselib
 * jobj.c) con su descriptor en los .dat (HSD_Joint), más los objetos de dibujo que cuelgan de él (DObj → MObj/PObj).
 * Offsets verificados contra el asm de G4NJDA (JObjLoad, DObjLoad). */
#ifndef SYSDOLPHIN_JOBJ_H
#define SYSDOLPHIN_JOBJ_H
#include "sysdolphin/class.h"

typedef struct DISC_STRUCT HSD_Vec3 {
    f32 x, y, z;
} HSD_Vec3;

/* cabecera de los objetos derivados de hsdObj */
typedef struct DISC_STRUCT HSD_Obj {
    DISC_PTR(HSD_ClassInfo) class_info; /* 0x0 */
    u16 ref_count;             /* 0x4 0xFFFF = sin contar */
    u16 ref_count_individual;  /* 0x6 */
} HSD_Obj;
GMEM_ASSERT_SIZE(HSD_Obj, 0x8);

/* métodos de las clases de objetos (desde +0x3C, tras los de HSD_ClassInfo) */
typedef struct DISC_STRUCT HSD_ObjInfo {
    HSD_ClassInfo parent;      /* 0x00 */
    gmem_u32 m3C;              /* 0x3C JObj: load(jobj, desc, parent) · DObj: disp · MObj: setup · TObj: make_mtx */
    gmem_u32 m40;              /* 0x40 JObj: make_mtx · DObj/MObj/TObj: load(obj, desc) */
    gmem_u32 m44;              /* 0x44 JObj: make_pmtx · PObj: load */
    gmem_u32 m48;              /* 0x48 JObj: disp */
    gmem_u32 m4C;              /* 0x4C JObj: release_child */
    gmem_u32 m50;              /* 0x50 JObj: update */
} HSD_ObjInfo;
GMEM_ASSERT_SIZE(HSD_ObjInfo, 0x54);

#define HSD_OBJ_INFO(o) DP(HSD_ObjInfo, ((HSD_Obj*)(o))->class_info)
#define HSD_OBJ_NOREF 0xFFFF

typedef struct DISC_STRUCT HSD_DObjDesc {
    DISC_PTR(char) class_name; /* 0x0 */
    DISC_PTR(struct HSD_DObjDesc) next; /* 0x4 */
    DISC_PTR(void) mobjdesc;         /* 0x8 */
    DISC_PTR(void) pobjdesc;         /* 0xC */
} HSD_DObjDesc;

typedef struct DISC_STRUCT HSD_DObj {
    DISC_PTR(HSD_ClassInfo) class_info; /* 0x00 */
    DISC_PTR(struct HSD_DObj) next;     /* 0x04 */
    DISC_PTR(void) mobj;             /* 0x08 */
    DISC_PTR(void) pobj;             /* 0x0C */
    DISC_PTR(void) aobj;             /* 0x10 */
    u32 flags;                 /* 0x14 */
} HSD_DObj;
GMEM_ASSERT_SIZE(HSD_DObj, 0x18);

typedef struct DISC_STRUCT HSD_Joint {
    DISC_PTR(char) class_name; /* 0x00 */
    u32 flags;                 /* 0x04 */
    DISC_PTR(struct HSD_Joint) child; /* 0x08 */
    DISC_PTR(struct HSD_Joint) next;  /* 0x0C */
    DISC_PTR(void) u;          /* 0x10 DObjDesc (o spline/partícula según flags) */
    f32 rotate[3];             /* 0x14 */
    HSD_Vec3 scale;            /* 0x20 */
    HSD_Vec3 translate;        /* 0x2C */
    DISC_PTR(void) envelopemtx;      /* 0x38 Mtx 3×4 */
    DISC_PTR(void) robjdesc;         /* 0x3C */
} HSD_Joint;
GMEM_ASSERT_SIZE(HSD_Joint, 0x40);

#define JOBJ_INSTANCE    0x1000   /* hijo = referencia a otro JObj por ID */
#define JOBJ_PTCL        0x20
#define JOBJ_SPLINE      0x4000

typedef struct DISC_STRUCT HSD_JObj {
    HSD_Obj object;            /* 0x00 */
    DISC_PTR(struct HSD_JObj) next;   /* 0x08 */
    DISC_PTR(struct HSD_JObj) parent; /* 0x0C */
    DISC_PTR(struct HSD_JObj) child;  /* 0x10 */
    u32 flags;                 /* 0x14 */
    DISC_PTR(void) u;          /* 0x18 DObj / spline / partículas */
    f32 rotate[4];             /* 0x1C cuaternio o Euler (x, y, z, w) */
    HSD_Vec3 scale;            /* 0x2C */
    HSD_Vec3 translate;        /* 0x38 */
    f32 mtx[12];               /* 0x44 */
    DISC_PTR(void) scl;              /* 0x74 Vec* */
    DISC_PTR(void) envelopemtx;      /* 0x78 Mtx* */
    DISC_PTR(void) aobj;             /* 0x7C */
    DISC_PTR(void) robj;             /* 0x80 */
    DISC_PTR(HSD_Joint) desc;  /* 0x84 */
} HSD_JObj;
GMEM_ASSERT_SIZE(HSD_JObj, 0x88);

HSD_JObj* HSD_JObjLoadJoint(HSD_Joint* desc);
HSD_JObj* HSD_JObjAlloc(void);
void HSD_JObjAddChild(HSD_JObj* jobj, HSD_JObj* child);
void HSD_JObjResolveRefs(HSD_JObj* jobj, HSD_Joint* joint);
void HSD_JObjResolveRefsAll(HSD_JObj* jobj, HSD_Joint* joint);
void HSD_JObjRef(HSD_JObj* jobj);
void HSD_JObjUnref(HSD_JObj* jobj);
void HSD_JObjUnrefThis(HSD_JObj* jobj);
void HSD_JObjRemoveAll(HSD_JObj* jobj);
HSD_JObj* HSD_JObjGetPrev(HSD_JObj* jobj);
void HSD_JObjSetCurrent(HSD_JObj* jobj);
HSD_JObj* HSD_JObjGetCurrent(void);

HSD_DObj* HSD_DObjLoadDesc(HSD_DObjDesc* desc);
HSD_DObj* HSD_DObjAlloc(void);
void HSD_DObjResolveRefsAll(HSD_DObj* dobj, HSD_DObjDesc* desc);
void HSD_DObjRemoveAll(HSD_DObj* dobj);

struct HSD_MObj;
struct HSD_MObjDesc;
struct HSD_PObj;
struct HSD_PObjDesc;
void* HSD_RObjLoadDesc(void* desc);
void HSD_RObjResolveRefsAll(void* robj, void* desc);
struct HSD_MObj* HSD_MObjLoadDesc(struct HSD_MObjDesc* desc);
struct HSD_PObj* HSD_PObjLoadDesc(struct HSD_PObjDesc* desc);
void HSD_PObjResolveRefsAll(struct HSD_PObj* pobj, struct HSD_PObjDesc* desc);
void HSD_MObjRemove(struct HSD_MObj* mobj);
void HSD_PObjRemoveAll(struct HSD_PObj* pobj);
void HSD_AObjRemove(void* aobj);
#endif
