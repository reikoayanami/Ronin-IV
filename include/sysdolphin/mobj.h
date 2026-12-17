/* RKO (27/09/26 11:07) — T5.24: material (MObj), texturas (TObj) y polígonos (PObj) de HSD con sus descriptores en los
 * .dat. Offsets verificados contra el asm de G4NJDA (MObjLoad, TObjLoad, PObjLoad). En esta versión la TObj deriva de
 * hsdObj (contadores en +4/+6) y su siguiente va en +8. */
#ifndef SYSDOLPHIN_MOBJ_H
#define SYSDOLPHIN_MOBJ_H
#include "sysdolphin/jobj.h"

typedef struct DISC_STRUCT HSD_MObjDesc {
    DISC_PTR(char) class_name; /* 0x00 */
    u32 rendermode;            /* 0x04 */
    DISC_PTR(void) texdesc;    /* 0x08 HSD_TObjDesc */
    DISC_PTR(void) mat;        /* 0x0C HSD_Material (0x14 B) */
    DISC_PTR(void) renderdesc; /* 0x10 */
    DISC_PTR(void) pedesc;     /* 0x14 (0xC B) */
} HSD_MObjDesc;

typedef struct DISC_STRUCT HSD_MObj {
    DISC_PTR(HSD_ClassInfo) class_info; /* 0x00 */
    u32 rendermode;            /* 0x04 */
    DISC_PTR(void) tobj;       /* 0x08 */
    DISC_PTR(void) mat;        /* 0x0C */
    DISC_PTR(void) pe;         /* 0x10 */
    DISC_PTR(void) aobj;       /* 0x14 */
    DISC_PTR(void) tevdesc;    /* 0x18 */
    DISC_PTR(void) texp;       /* 0x1C */
} HSD_MObj;
GMEM_ASSERT_SIZE(HSD_MObj, 0x20);

typedef struct DISC_STRUCT HSD_Material {
    u32 ambient;               /* 0x00 */
    u32 diffuse;               /* 0x04 */
    u32 specular;              /* 0x08 */
    f32 alpha;                 /* 0x0C */
    f32 shininess;             /* 0x10 */
} HSD_Material;

typedef struct DISC_STRUCT HSD_TObjDesc {
    DISC_PTR(char) class_name; /* 0x00 */
    DISC_PTR(struct HSD_TObjDesc) next; /* 0x04 */
    u32 id;                    /* 0x08 */
    u32 src;                   /* 0x0C */
    f32 rotate[3];             /* 0x10 */
    HSD_Vec3 scale;            /* 0x1C */
    HSD_Vec3 translate;        /* 0x28 */
    u32 wrap_s;                /* 0x34 */
    u32 wrap_t;                /* 0x38 */
    u8 repeat_s;               /* 0x3C */
    u8 repeat_t;               /* 0x3D */
    u32 flags;                 /* 0x40 */
    f32 blending;              /* 0x44 */
    u32 mag_filt;              /* 0x48 */
    DISC_PTR(void) imagedesc;  /* 0x4C */
    DISC_PTR(void) tlutdesc;   /* 0x50 */
    DISC_PTR(void) lod;        /* 0x54 */
    DISC_PTR(void) tevdesc;    /* 0x58 */
} HSD_TObjDesc;
GMEM_ASSERT_SIZE(HSD_TObjDesc, 0x5C);

typedef struct DISC_STRUCT HSD_TObj {
    HSD_Obj object;            /* 0x00 */
    DISC_PTR(struct HSD_TObj) next; /* 0x08 */
    u32 unk0C;
    u32 src;                   /* 0x10 */
    u32 mtx_dirty;             /* 0x14 */
    f32 rotate[4];             /* 0x18 */
    HSD_Vec3 scale;            /* 0x28 */
    HSD_Vec3 translate;        /* 0x34 */
    u32 wrap_s;                /* 0x40 */
    u32 wrap_t;                /* 0x44 */
    u8 repeat_s;               /* 0x48 */
    u8 repeat_t;               /* 0x49 */
    u16 id;                    /* 0x4A */
    u32 flags;                 /* 0x4C */
    f32 blending;              /* 0x50 */
    u32 mag_filt;              /* 0x54 */
    DISC_PTR(void) imagedesc;  /* 0x58 */
    DISC_PTR(void) tlut;       /* 0x5C */
    DISC_PTR(void) lod;        /* 0x60 */
    DISC_PTR(void) aobj;       /* 0x64 */
    DISC_PTR(void) imagetbl;   /* 0x68 */
    DISC_PTR(void) tluttbl;    /* 0x6C */
    u8 tlut_no;                /* 0x70 */
    u8 pad71[0xA8 - 0x71];
    DISC_PTR(void) tev;        /* 0xA8 */
} HSD_TObj;
GMEM_ASSERT_SIZE(HSD_TObj, 0xAC);

typedef struct DISC_STRUCT HSD_PObjDesc {
    DISC_PTR(char) class_name; /* 0x00 */
    DISC_PTR(struct HSD_PObjDesc) next; /* 0x04 */
    DISC_PTR(void) verts;      /* 0x08 */
    u16 flags;                 /* 0x0C */
    u16 n_display;             /* 0x0E */
    DISC_PTR(void) display;    /* 0x10 */
    DISC_PTR(void) u;          /* 0x14 JointDesc / ShapeSetDesc / envelope[] */
} HSD_PObjDesc;

typedef struct DISC_STRUCT HSD_PObj {
    DISC_PTR(HSD_ClassInfo) class_info; /* 0x00 */
    DISC_PTR(struct HSD_PObj) next; /* 0x04 */
    DISC_PTR(void) verts;      /* 0x08 */
    u16 flags;                 /* 0x0C */
    u16 n_display;             /* 0x0E */
    DISC_PTR(void) display;    /* 0x10 */
    DISC_PTR(void) u;          /* 0x14 JObj / ShapeSet / SList de envolventes */
    DISC_PTR(void) aobj;       /* 0x18 */
} HSD_PObj;
GMEM_ASSERT_SIZE(HSD_PObj, 0x1C);

#define POBJ_TYPE_MASK     0x3000
#define POBJ_SKIN          0x0000
#define POBJ_SHAPEANIM     0x1000
#define POBJ_ENVELOPE      0x2000

typedef struct DISC_STRUCT HSD_ShapeSet {
    u16 flags;                 /* 0x00 bit 1 = una mezcla por forma */
    u16 nb_shape;              /* 0x02 */
    u32 nb_vertex_index;       /* 0x04 */
    DISC_PTR(void) vertex_desc; /* 0x08 */
    DISC_PTR(void) vertex_idx_list; /* 0x0C */
    u32 nb_normal_index;       /* 0x10 */
    DISC_PTR(void) normal_desc; /* 0x14 */
    DISC_PTR(void) normal_idx_list; /* 0x18 */
    gmem_u32 blend;            /* 0x1C f32 o f32* según flags */
} HSD_ShapeSet;
GMEM_ASSERT_SIZE(HSD_ShapeSet, 0x20);

typedef struct DISC_STRUCT HSD_Envelope {
    DISC_PTR(struct HSD_Envelope) next; /* 0x0 */
    DISC_PTR(HSD_JObj) jobj;   /* 0x4 */
    f32 weight;                /* 0x8 */
} HSD_Envelope;
GMEM_ASSERT_SIZE(HSD_Envelope, 0xC);

typedef struct DISC_STRUCT HSD_EnvelopeDesc {
    DISC_PTR(HSD_Joint) joint; /* 0x0 */
    f32 weight;                /* 0x4 */
} HSD_EnvelopeDesc;

typedef struct DISC_STRUCT HSD_SList {
    DISC_PTR(struct HSD_SList) next; /* 0x0 */
    DISC_PTR(void) data;       /* 0x4 */
} HSD_SList;

HSD_MObj* HSD_MObjAlloc(void);
HSD_Material* HSD_MaterialAlloc(void);
void HSD_MObjCompileTev(HSD_MObj* mobj);
HSD_TObj* HSD_TObjLoadDesc(HSD_TObjDesc* desc);
HSD_TObj* HSD_TObjAlloc(void);
void HSD_TObjRemoveAll(HSD_TObj* tobj);
void* HSD_TlutAlloc(void);
void* HSD_TObjTevAlloc(void);
HSD_PObj* HSD_PObjAlloc(void);
void* HSD_SListAlloc(void);
HSD_SList* HSD_SListRemove(HSD_SList* list);
void _HSD_NeedCacheInvalidate(u32 flags);
#endif
