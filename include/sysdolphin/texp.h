/* RKO (02/10/26 14:23) — T5.47: TEV de HSD (tev.c: canales de color, etapas TEV, registros) y expresiones de textura
 * (texp.c: TExp). Estructuras en RAM de consola (big-endian) con los desplazamientos del asm de GNT4; los punteros a
 * TExp pueden valer HSD_TEXP_TEX (-1) o HSD_TEXP_RAS (-2), que no son direcciones: se guardan con GA_RAW y se leen con
 * GP_RAW (HSD_TExpGetType distingue los especiales antes de desreferenciar). */
#ifndef SYSDOLPHIN_TEXP_H
#define SYSDOLPHIN_TEXP_H
#include "game/sdk.h"
#include "guest/gmem.h"

/* canal de color (HSD_Chan, 0x30 B); la caché de estado de tev.c (lbl_80219190) son 4 de estos: COLOR0, COLOR1,
 * ALPHA0, ALPHA1 (índice = GXChannelID & 3) */
typedef struct DISC_STRUCT HSD_Chan {
    DISC_PTR(struct HSD_Chan) next; /* 0x00 */
    s32 chan;                       /* 0x04 GXChannelID (0xFF = nulo) */
    u32 flags;                      /* 0x08 */
    u8 amb_color[4];                /* 0x0C GXColor */
    u8 mat_color[4];                /* 0x10 GXColor */
    u8 enable;                      /* 0x14 */
    u8 pad15[3];
    s32 amb_src;                    /* 0x18 GXColorSrc (0 = registro) */
    s32 mat_src;                    /* 0x1C */
    u32 light_mask;                 /* 0x20 */
    s32 diff_fn;                    /* 0x24 */
    s32 attn_fn;                    /* 0x28 */
    u32 aobj;                       /* 0x2C */
} HSD_Chan;
GMEM_ASSERT_SIZE(HSD_Chan, 0x30);

/* descriptor de una etapa TEV (0x78 B) */
typedef struct DISC_STRUCT HSD_TevDesc {
    DISC_PTR(struct HSD_TevDesc) next; /* 0x00 */
    u32 flags;                         /* 0x04 0 = GXSetTevOp con el modo de +0x18 */
    u32 stage;                         /* 0x08 GXTevStageID */
    u32 coord;                         /* 0x0C GXTexCoordID */
    u32 map;                           /* 0x10 GXTexMapID */
    u32 color;                         /* 0x14 GXChannelID */
    u32 clr_op;                        /* 0x18 (o GXTevMode si flags == 0) */
    u32 clr_a, clr_b, clr_c, clr_d;    /* 0x1C-0x28 */
    u32 clr_scale;                     /* 0x2C */
    u32 clr_bias;                      /* 0x30 */
    u8 clr_clamp;                      /* 0x34 */
    u8 pad35[3];
    u32 clr_out_reg;                   /* 0x38 */
    u32 alpha_op;                      /* 0x3C */
    u32 alpha_a, alpha_b, alpha_c, alpha_d; /* 0x40-0x4C */
    u32 alpha_scale;                   /* 0x50 */
    u32 alpha_bias;                    /* 0x54 */
    u8 alpha_clamp;                    /* 0x58 */
    u8 pad59[3];
    u32 alpha_out_reg;                 /* 0x5C */
    u32 mode;                          /* 0x60 */
    u32 ras_swap;                      /* 0x64 */
    u32 tex_swap;                      /* 0x68 */
    u32 kcsel;                         /* 0x6C */
    u32 kasel;                         /* 0x70 */
    DISC_PTR(void) tobj;               /* 0x74 HSD_TObj de la etapa (HSD_TExpSetupTev pone map/coord) */
} HSD_TevDesc;
GMEM_ASSERT_SIZE(HSD_TevDesc, 0x78);

/* tipos de TExp (HSD_TExpGetType) */
#define HSD_TE_END  0
#define HSD_TE_TEV  1
#define HSD_TE_TEX  2
#define HSD_TE_RAS  3
#define HSD_TE_CNST 4
#define HSD_TE_IMM  5
#define HSD_TE_KONST 6
#define HSD_TE_ALL  7
#define HSD_TEXP_TEX 0xFFFFFFFFu
#define HSD_TEXP_RAS 0xFFFFFFFEu

/* cabecera común de una TExp */
typedef struct DISC_STRUCT HSD_TExp {
    s32 type;                       /* 0x00 */
    DISC_PTR(struct HSD_TExp) next; /* 0x04 */
} HSD_TExp;

/* entrada de una etapa (a, b, c, d) */
typedef struct DISC_STRUCT HSD_TevInput {
    u8 type;            /* +0 tipo de la TExp de entrada (5 = registro, 6 = konst) */
    u8 sel;             /* +1 HSD_TE_RGB (1), HSD_TE_A (5), HSD_TE_X (6), HSD_TE_0 (7)… */
    u8 arg;             /* +2 GXTevColorArg / GXTevAlphaArg (0xFF = sin fijar) */
    u8 pad3;
    gmem_u32 exp;       /* +4 HSD_TExp* (o -1/-2) */
} HSD_TevInput;

/* etapa (0x6C B) */
typedef struct DISC_STRUCT HSD_TETev {
    s32 type;           /* 0x00 HSD_TE_TEV */
    gmem_u32 next;      /* 0x04 */
    s32 c_ref;          /* 0x08 */
    u8 c_dst;           /* 0x0C */
    u8 c_op;            /* 0x0D */
    u8 c_clamp;         /* 0x0E */
    u8 c_bias;          /* 0x0F */
    u8 c_scale;         /* 0x10 */
    u8 pad11[3];
    s32 a_ref;          /* 0x14 */
    u8 a_dst;           /* 0x18 */
    u8 a_op;            /* 0x19 */
    u8 a_clamp;         /* 0x1A */
    u8 a_bias;          /* 0x1B */
    u8 a_scale;         /* 0x1C */
    u8 pad1D;
    u8 tex_swap;        /* 0x1E */
    u8 ras_swap;        /* 0x1F */
    u8 kcsel;           /* 0x20 */
    u8 kasel;           /* 0x21 */
    u8 pad22[2];
    HSD_TevInput c_in[4]; /* 0x24 */
    HSD_TevInput a_in[4]; /* 0x44 */
    gmem_u32 tex;       /* 0x64 HSD_TObj* */
    u8 chan;            /* 0x68 GXChannelID (byte) */
    u8 pad69[3];
} HSD_TETev;
GMEM_ASSERT_SIZE(HSD_TETev, 0x6C);

/* constante (0x14 B) */
typedef struct DISC_STRUCT HSD_TECnst {
    s32 type;           /* 0x00 HSD_TE_CNST */
    gmem_u32 next;      /* 0x04 */
    gmem_u32 val;       /* 0x08 puntero al valor */
    u8 comp;            /* 0x0C HSD_TE_RGB (1) / HSD_TE_X (6)… */
    u8 ctype;           /* 0x0D 0 u8, 1 u16, 2 u32, 3 f32, 4 f64 */
    u8 reg;             /* 0x0E 0-3 konst, 4-7 registro TEV, 0xFF sin asignar */
    u8 idx;             /* 0x0F componente */
    u8 ref;             /* 0x10 */
    u8 pad11[3];
} HSD_TECnst;
GMEM_ASSERT_SIZE(HSD_TECnst, 0x14);

/* recursos de registros al compilar (0x2C B; solo se usan reg[]) */
typedef struct DISC_STRUCT HSD_TExpRes {
    u8 pad00[0xC];
    struct DISC_STRUCT {
        u8 color;       /* componentes de color usadas (konst: 0-3; registro: 3 = ocupado) */
        u8 alpha;
    } reg[8];           /* 0x0C: 0-3 konst, 4-7 registros TEV */
    u8 pad1C[0x10];
} HSD_TExpRes;
GMEM_ASSERT_SIZE(HSD_TExpRes, 0x2C);

/* tev.c */
void HSD_SetupChannel(HSD_Chan* ch);
void HSD_DisableChannelLighting(u32 chan);
void HSD_StateSetNumChans(s32 n);
void HSD_SetupChannelAll(HSD_Chan* ch);
void HSD_StateRegisterTexGen(s32 coord);
void HSD_StateSetNumTexGens(void);
void HSD_StateInitTev(void);
s32 HSD_StateGetNumTevStages(void);
u32 HSD_StateAssignTev(void);
void HSD_StateSetNumTevStages(void);
void HSD_SetupTevStage(HSD_TevDesc* desc);
void HSD_SetupTevStageAll(HSD_TevDesc* desc);
s32 HSD_Channel2Num(s32 chan);
u32 HSD_Index2TevStage(u32 i);
s32 HSD_TevStage2Num(u32 stage);
void HSD_SetTevRegAll(void);
s32 HSD_TexCoordID2Num(s32 coord);
void _HSD_StateInvalidateColorChannel(void);
void _HSD_StateInvalidateTevStage(void);
void _HSD_StateInvalidateTevRegister(void);
void _HSD_StateInvalidateTexCoordGen(void);

/* texp.c */
s32 HSD_TExpGetType(HSD_TExp* texp);
void HSD_TExpRef(HSD_TExp* texp, u8 sel);
void HSD_TExpUnref(HSD_TExp* texp, u8 sel);
HSD_TExp* HSD_TExpFreeList(HSD_TExp* texp_list, s32 type, s32 all);
HSD_TExp* HSD_TExpTev(gu32* list);
HSD_TExp* HSD_TExpCnst(void* val, u32 comp, u32 ctype, gu32* list);
void HSD_TExpColorOp(HSD_TExp* texp, u32 op, u32 bias, u32 scale, u32 clamp);
void HSD_TExpAlphaOp(HSD_TExp* texp, u32 op, u32 bias, u32 scale, u32 clamp);
void HSD_TExpColorInSub(HSD_TETev* tev, u32 sel, HSD_TExp* exp, s32 idx);
void HSD_TExpColorIn(HSD_TExp* texp, u32 sel_a, HSD_TExp* exp_a, u32 sel_b, HSD_TExp* exp_b, u32 sel_c,
                     HSD_TExp* exp_c, u32 sel_d, HSD_TExp* exp_d);
void HSD_TExpAlphaInSub(HSD_TETev* tev, u32 sel, HSD_TExp* exp, s32 idx);
void HSD_TExpAlphaIn(HSD_TExp* texp, u32 sel_a, HSD_TExp* exp_a, u32 sel_b, HSD_TExp* exp_b, u32 sel_c,
                     HSD_TExp* exp_c, u32 sel_d, HSD_TExp* exp_d);
void HSD_TExpOrder(HSD_TExp* texp, void* tobj, u32 chan);
s32 AssignColorReg(HSD_TETev* tev, s32 idx, HSD_TExpRes* res);
s32 AssignColorKonst(HSD_TETev* tev, s32 idx, HSD_TExpRes* res);
s32 AssignAlphaKonst(HSD_TETev* tev, s32 idx, HSD_TExpRes* res);
s32 TExpAssignReg(HSD_TETev* tev, HSD_TExpRes* res);
void TExp2TevDesc(HSD_TETev* tev, HSD_TevDesc* desc, gs32* init_cprev, gs32* init_aprev);
void HSD_TExpSetReg(HSD_TExp* texp);
void HSD_TExpSetupTev(HSD_TevDesc* tevdesc, HSD_TExp* texp);
s32 HSD_TExpCompile(HSD_TExp* texp, gu32* tevdesc, gu32* texp_list);
void HSD_TExpFreeTevDesc(HSD_TevDesc* tdesc);

/* RKO (02/10/26 17:55) — T5.48: nodo del DAG de etapas (0x28 B; texpdag.c). HSD_TExpCompile tiene 32 en su pila; los
 * depend[] son direcciones de consola de otros nodos del mismo vector (en el port, la pila de la corrutina está en la
 * ventana de consola). */
typedef struct DISC_STRUCT HSD_TExpDag {
    gmem_u32 tev;       /* 0x00 HSD_TETev* */
    u8 idx;             /* 0x04 posición en el vector */
    u8 nb_dep;          /* 0x05 */
    u8 nb_ref;          /* 0x06 */
    u8 pad07;
    gmem_u32 depend[8]; /* 0x08 HSD_TExpDag* */
} HSD_TExpDag;
GMEM_ASSERT_SIZE(HSD_TExpDag, 0x28);

/* texpdag.c (HSD_TExpMakeDag/HSD_TExpSchedule con la firma que declara texp.c) */
s32 assign_reg(s32 num, gu32* dep_mtx, HSD_TExpDag* list, gs32* order);
void order_dag(s32 num, gu32* dep_mtx, gu32* full_dep_mtx, HSD_TExpDag* list, s32 depth, s32 idx, u32 done_set,
               u32 sched_set, gs32* order, gs32* min, gs32* min_order);
void CalcDistance(gu32* tevs, gs32* dist, HSD_TETev* tev, s32 num, s32 d);
s32 HSD_TExpMakeDag(HSD_TExp* root, void* dags);
void HSD_TExpSchedule(s32 num, void* dags, gu32* order, HSD_TExpRes* res);

/* RKO (02/10/26 18:17) — T5.48: texpopt.c (HSD_TExpSimplify/HSD_TExpSimplify2 con la firma que declara texp.c; el asm
 * de HSD_TExpSimplify2 devuelve 0, nadie lo lee) */
s32 SimplifySrc(HSD_TETev* tev);
s32 SimplifyThis(HSD_TETev* tev);
s32 SimplifyByMerge(HSD_TETev* tev);
void CalcTevRange(HSD_TETev* tev);
s32 HSD_TExpSimplify(HSD_TExp* texp);
void HSD_TExpSimplify2(HSD_TExp* texp);
#endif
