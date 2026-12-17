/* RKO (03/10/26 18:19) — T5.52: partículas de HSD (sysdolphin/particle): la partícula viva (0x9C B, la que reparte
 * _psListNew), las cabeceras de los bancos de datos (.ptl: programas, grupos de texturas y de formas), las tablas
 * globales de bancos y de JObj de anclaje, y las firmas de particle.c. Offsets verificados contra el asm de G4NJDA
 * (psGenerateParticle0, psGenerateParticleID0, psInitDataBank/Locate, psKill*, _psLinkInit). Lo que el asm de
 * particle.c no toca queda con nombre por offset. Solo para el C del port (decomp propio; KAR solo como referencia). */
#ifndef SYSDOLPHIN_PARTICLE_H
#define SYSDOLPHIN_PARTICLE_H
#include "guest/gmem.h"
#include "guest/gtypes.h"

/* ---- partícula viva (lista enlazada por +0x00; 16 listas en lbl_8024AD70, pslist.c) ---- */

/* bits de kind (+0x04) que usa particle.c */
#define PS_KIND_PALETTE    0x00000010u /* el grupo de texturas tiene paleta (palflag != 0 al crearla) */
#define PS_KIND_PAUSE      0x00000800u /* psPauseFamily / psRestartFamily (también en los generadores) */
#define PS_KIND_PNTJOBJ    0x00008000u /* la partícula tiene un JObj de anclaje en lbl_8024AC70[PS_KIND_PNT_IDX] */
#define PS_KIND_PNT_IDX(k) (((k) >> 12) & 7u)
#define PS_KIND_BLEND(k)   (((k) >> 22) & 3u) /* < 2 → +0x57 = 1 al crearla */

typedef struct DISC_STRUCT HSD_Particle {
    DISC_PTR(struct HSD_Particle) next; /* 0x00 */
    u32 kind;                  /* 0x04 flags (PS_KIND_*) */
    u8 bank;                   /* 0x08 banco de datos (0-63) */
    u8 tex_group;              /* 0x09 grupo de texturas del banco */
    u8 pose;                   /* 0x0A 0 al crearla */
    u8 palette;                /* 0x0B 0xFF al crearla */
    u16 u0C;                   /* 0x0C contadores de interpolación: 0 al crearla */
    u16 u0E;                   /* 0x0E */
    u16 u10;                   /* 0x10 */
    u8 prim_col[4];            /* 0x12 RGBA, 0xFF al crearla */
    u8 env_col[4];             /* 0x16 RGBA, 0 al crearla */
    u16 cmd_wait;              /* 0x1A 1 si hay programa, 0 si no */
    u8 u1C;                    /* 0x1C */
    u8 link;                   /* 0x1D lista (0-15) */
    u16 id;                    /* 0x1E familia: el id del generador o psGetNewIDNum */
    DISC_PTR(u8) cmd_list;     /* 0x20 programa (bytes tras la cabecera HSD_PSCmdList) */
    u16 cmd_ptr;               /* 0x24 0 al crearla */
    u16 cmd_mark;              /* 0x26 0 al crearla */
    u16 u28;                   /* 0x28 */
    u16 life;                  /* 0x2A vida + 1 */
    f32 vel[3];                /* 0x2C */
    f32 grav;                  /* 0x38 */
    f32 fric;                  /* 0x3C */
    f32 pos[3];                /* 0x40 */
    f32 size;                  /* 0x4C */
    f32 rotate;                /* 0x50 0.0 al crearla */
    u16 u54;                   /* 0x54 */
    u8 u56;                    /* 0x56 0x33 al crearla */
    u8 u57;                    /* 0x57 1 si PS_KIND_BLEND < 2; si no, 0 */
    u8 u58;                    /* 0x58 0xFF al crearla */
    u8 u59;                    /* 0x59 0 al crearla */
    u16 u5A;                   /* 0x5A */
    u16 u5C;                   /* 0x5C */
    u16 u5E;                   /* 0x5E */
    f32 u60;                   /* 0x60 (no se inicializa) */
    f32 u64;                   /* 0x64 0.0 al crearla */
    f32 u68;                   /* 0x68 0.0 al crearla */
    u16 u6C;                   /* 0x6C */
    u16 u6E;                   /* 0x6E */
    u8 u70[4];                 /* 0x70 (no se inicializa) */
    u8 u74[4];                 /* 0x74 (no se inicializa) */
    u16 u78;                   /* 0x78 */
    u16 u7A;                   /* 0x7A */
    u16 u7C;                   /* 0x7C */
    u8 u7E[2];                 /* 0x7E (no se inicializa) */
    u8 u80[4];                 /* 0x80 0xFF al crearla */
    u8 u84[4];                 /* 0x84 (no se inicializa) */
    f32 u88;                   /* 0x88 1.0 al crearla */
    DISC_PTR(void) gen;        /* 0x8C generador que la creó (su +0x50 cuenta las hijas) o NULL */
    DISC_PTR(void) appsrt;     /* 0x90 AppSRT (psappsrt.c) o NULL */
    u32 user;                  /* 0x94 0 al crearla */
    u32 callback;              /* 0x98 función de consola; 0 al crearla */
} HSD_Particle;
GMEM_ASSERT_SIZE(HSD_Particle, 0x9C);

/* ---- banco de datos (.ptl): punteros relativos que psInitDataBankLocate pasa a absolutos ---- */

/* Banco de programas, versión 0: u16 versión, u16 número de banco (+2, lo lee el grupo 0x2B/02), u32 n, y n
 * desplazamientos a HSD_PSCmdList. Versiones 0x40-0x43: u32 a en +4, u32 n en +8 y la tabla en +0xC, que se indexa
 * desde a (id de a a a+n-1). */
typedef struct DISC_STRUCT HSD_PSCmdBank {
    u16 version;               /* 0x0 */
    u16 bank;                  /* 0x2 */
    u32 n;                     /* 0x4 (versión 0) o primer id (0x40-0x43) */
} HSD_PSCmdBank;
GMEM_ASSERT_SIZE(HSD_PSCmdBank, 0x8);

/* cabecera de un programa de partícula (le siguen los bytes del programa, en +0x3C) */
typedef struct DISC_STRUCT HSD_PSCmdList {
    u16 u00;                   /* 0x00 */
    u16 tex_group;             /* 0x02 */
    u16 u04;                   /* 0x04 */
    u16 life;                  /* 0x06 */
    u32 kind;                  /* 0x08 */
    f32 grav;                  /* 0x0C */
    f32 fric;                  /* 0x10 */
    f32 vel[3];                /* 0x14 */
    f32 u20[3];                /* 0x20 */
    f32 size;                  /* 0x2C */
    f32 u30[3];                /* 0x30 */
} HSD_PSCmdList;
GMEM_ASSERT_SIZE(HSD_PSCmdList, 0x3C);
#define PS_CMDLIST_CODE 0x3C

/* grupo de texturas: num imágenes y, detrás, las paletas (1 si palflag & 1; si no, n_tlut o num) */
typedef struct DISC_STRUCT HSD_PSTexGroup {
    u32 num;                   /* 0x00 */
    u32 fmt;                   /* 0x04 8, 9 y 10 (CI4/CI8/CI14) llevan paleta */
    u32 u08[3];                /* 0x08 */
    u16 n_tlut;                /* 0x14 */
    u16 palflag;               /* 0x16 */
    /* 0x18: u32 tabla[] (imágenes y paletas) */
} HSD_PSTexGroup;
GMEM_ASSERT_SIZE(HSD_PSTexGroup, 0x18);

/* bancos de texturas y de formas: u32 n y n desplazamientos (0 = vacío). Cada forma es otra tabla igual. */

/* ---- tablas globales (.bss) ---- */
/* lbl_8024A670: seis tablas de 64 palabras indexadas por banco, seguidas de los 8 JObj de anclaje:
 *   +0x000 ref   (4.º argumento de psInitDataBank, tal cual)
 *   +0x100 número de grupos de texturas      +0x200 tabla de grupos de texturas (tex + 4)
 *   +0x300 tabla de formas (form + 4) o 0     +0x400 número de programas (lbl_8024AA70)
 *   +0x500 tabla de programas (lbl_8024AB70)
 *   +0x600 = lbl_8024AC70: JObj de anclaje [8] (psSetPointJObj, índices 1-8 → huecos 0-7) */
#define PS_BANKS      0x40
#define PS_BANK_REF   0x000
#define PS_BANK_NTEX  0x100
#define PS_BANK_TEX   0x200
#define PS_BANK_FORM  0x300
#define PS_BANK_NCMD  0x400
#define PS_BANK_CMD   0x500
#define PS_PNTJOBJS   8
extern gu32 lbl_8024A670[];    /* tablas por banco */
extern gu32 lbl_8024AC70[];    /* JObj de anclaje [8] */
extern gu32 lbl_80277810;      /* se pone a 0 en psInitParticle */
extern gu16 lbl_80277818;      /* máximo de partículas vivas (pslist.c) */
extern gu16 lbl_8027781E;      /* partículas vivas (pslist.c) */
extern gu32 lbl_80277830;      /* lista de generadores (generator.c): +0x00 next, +0x04 kind, +0x1C id u16 */

/* ---- firmas de particle.c (registros PPC entre corchetes; los «unused» el asm no los lee) ---- */
void psInitDataBankLocate(void* cmd, void* tex, void* form);
void psInitDataBank(s32 bank, void* cmd, void* tex, void* ref, void* form);
void psInitParticle(s32 nfree); /* nfree pasa tal cual a _psLinkInit (partículas libres que reserva) */
void psRemoveParticle(void);
/* [r3 after, r4 link, r5 bank, r6/r7 sin uso, r8 kind, r9 tex_group, r10 cmd_list, pila: life, fric, palflag, gen,
 * interpret; f1-f8: x, y, z, vx, vy, vz, size, grav]. after != NULL: se enlaza detrás de esa partícula. */
HSD_Particle* psGenerateParticle0(HSD_Particle* after, s32 link, s32 bank, u32 unused3, u32 unused4, u32 kind,
                                  s32 tex_group, void* cmd_list, s32 life, f32 x, f32 y, f32 z, f32 vx, f32 vy,
                                  f32 vz, f32 size, f32 grav, f32 fric, s32 palflag, void* gen, s32 interpret);
HSD_Particle* psGenerateParticleID0(HSD_Particle* after, s32 link, s32 bank, s32 id, s32 interpret);
/* [r3 link, r4 bank, r5 sin uso (los generadores pasan 0), r6 kind, r7 tex_group, r8 cmd_list, r9 life, r10 palflag,
 * f1-f8, pila: fric, gen] */
HSD_Particle* psGenerateParticle(s32 link, s32 bank, u32 unused, u32 kind, s32 tex_group, void* cmd_list, s32 life,
                                 s32 palflag, f32 x, f32 y, f32 z, f32 vx, f32 vy, f32 vz, f32 size, f32 grav,
                                 f32 fric, void* gen);
HSD_Particle* psGenerateParticleID(s32 link, s32 bank, s32 id);
void psKillParticle(HSD_Particle* p);
void psKillAllParticle(void);
void psSetPointJObj(s32 idx, void* jobj);
void psSetPointJObjNodup(void* jobj, s32 idx);
void psClearPointJObj(void);
void psDeletePntJObjwithParticle(HSD_Particle* p);
void psKillFamily(s32 id, s32 link);
void psKillGeneratorChild(void* gen);
void psPauseFamily(s32 id, s32 link);
void psRestartFamily(s32 id, s32 link);

#endif
