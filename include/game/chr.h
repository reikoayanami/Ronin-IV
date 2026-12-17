/* RKO (27/09/26 10:45) — T5.22: personajes/objetos del juego. chr_p (0xA08 B) es la ZONA GLOBAL del script .seq del
 * propio personaje («chr/<nombre>/0000»): chr_init_* lo carga con seq_init y toma el struct de reg->r[0x14] (copia de
 * seq->glob). Cada uno queda en GameCfg.chr[slot] (+0x2220, 12 huecos). PlayerCfg = entrada de jugador en GameCfg
 * (+0x14C + n·0x2BC). Solo los campos ya usados; el resto como relleno. */
#ifndef GAME_CHR_H
#define GAME_CHR_H
#include "game/game.h"

typedef struct DISC_STRUCT PlayerCfg {
    u8 pad0[4];
    s16 slot;                  /* 0x04 */
    u8 pad6[2];
    s16 unk8;                  /* 0x08 */
    s16 chr;                   /* 0x0A personaje (índice de la tabla de nombres) */
    s16 unkC;                  /* 0x0C */
    s16 unkE;                  /* 0x0E */
    u8 pad10[0x18];
    s32 unk28;                 /* 0x28 */
    u8 pad2C[8];
    DISC_PTR(struct ChrP) chrp; /* 0x34 */
    s16 unk38;                 /* 0x38 */
} PlayerCfg;

typedef struct DISC_STRUCT ChrP {
    s32 flags;                 /* 0x0 */
    s32 slot;                  /* 0x4 */
    s32 unk8;                  /* 0x8 */
    s32 unkC;                  /* 0xC */
    s32 unk10;                 /* 0x10 */
    s32 unk14;                 /* 0x14 */
    s32 unk18;                 /* 0x18 */
    s32 chr;                   /* 0x1C */
    s32 unk20;                 /* 0x20 */
    s32 unk24;                 /* 0x24 */
    u8 pad28[0x8];
    s32 hp;                    /* 0x30 */
    DISC_PTR(struct PlayerCfg) player; /* 0x34 */
    DISC_PTR(void) task;       /* 0x38 tarea TCGSEQ de su script */
    s32 unk3C;                 /* 0x3C */
    s32 unk40;                 /* 0x40 */
    s32 unk44;                 /* 0x44 */
    u8 pad48[0x8];
    s32 unk50;                 /* 0x50 */
    s32 unk54;                 /* 0x54 */
    s32 unk58;                 /* 0x58 */
    s32 unk5C;                 /* 0x5C */
    s32 unk60;                 /* 0x60 */
    s32 unk64;                 /* 0x64 */
    u8 pad68[0x18];
    s32 unk80;                 /* 0x80 */
    s32 unk84;                 /* 0x84 */
    s32 unk88;                 /* 0x88 */
    s32 unk8C;                 /* 0x8C */
    s32 unk90;                 /* 0x90 */
    s32 unk94;                 /* 0x94 */
    u8 pad98[0x18];
    s32 unkB0;                 /* 0xB0 */
    s32 unkB4;                 /* 0xB4 */
    s32 unkB8;                 /* 0xB8 */
    s32 unkBC;                 /* 0xBC */
    s32 unkC0;                 /* 0xC0 */
    s32 unkC4;                 /* 0xC4 */
    u8 padC8[0x18];
    s32 unkE0;                 /* 0xE0 */
    s32 unkE4;                 /* 0xE4 */
    s32 unkE8;                 /* 0xE8 */
    s32 unkEC;                 /* 0xEC */
    s32 unkF0;                 /* 0xF0 */
    s32 unkF4;                 /* 0xF4 */
    u8 padF8[0x14];
    s32 unk10C;                /* 0x10C */
    s32 unk110;                /* 0x110 */
    s32 unk114;                /* 0x114 */
    u8 pad118[0xC];
    s32 unk124;                /* 0x124 */
    u8 pad128[0xC];
    u32 flags134;                /* 0x134 */
    u8 pad138[0x1C];
    s32 flags154;              /* 0x154 */
    u8 pad158[0x6F0];
    s32 unk848;                /* 0x848 */
    u8 pad84C[0x4];
    s32 unk850;                /* 0x850 */
    s32 unk854;                /* 0x854 */
    u8 pad858[0x10];
    s32 unk868;                /* 0x868 */
    s32 unk86C;                /* 0x86C */
    s32 unk870;                /* 0x870 */
    u8 pad874[0x14];
    s32 unk888;                /* 0x888 */
    u8 pad88C[0x3C];
    s32 unk8C8;                /* 0x8C8 */
    s32 unk8CC;                /* 0x8CC */
    u8 unk8D0[0x80];           /* 0x8D0 */
    s32 unk950;                /* 0x950 */
    s32 unk954;                /* 0x954 */
    s32 unk958;                /* 0x958 */
    s32 unk95C;                /* 0x95C */
    s32 unk960;                /* 0x960 */
    s32 unk964;                /* 0x964 */
    s32 unk968;                /* 0x968 */
    u8 pad96C[0x4];
    DISC_PTR(struct ChrNode) team; /* 0x970 cabeza de su lista de equipo */
    DISC_PTR(struct ChrNode) node; /* 0x974 su nodo */
    u8 pad978[0x8];
    s32 unk980;                /* 0x980 */
    s32 unk984;                /* 0x984 */
    u8 pad988[0x54];
    s32 unk9DC;                /* 0x9DC */
    u8 pad9E0[0x18];
    s32 unk9F8;                /* 0x9F8 */
    u8 pad9FC[0xC];
} ChrP;
GMEM_ASSERT_SIZE(ChrP, 0xA08);

/* nodo de las 4 listas de equipo (lbl_802261C8[4]: centinelas); 0x14 B en el heap del juego */
typedef struct DISC_STRUCT ChrNode {
    DISC_PTR(ChrP) chr;          /* 0x00 */
    DISC_PTR(struct ChrNode) prevPartner; /* 0x04 objeto «acompañante» anterior (flag 0x01000000) */
    DISC_PTR(struct ChrNode) nextPartner; /* 0x08 */
    DISC_PTR(struct ChrNode) next; /* 0x0C */
    DISC_PTR(struct ChrNode) prev; /* 0x10 */
} ChrNode;
GMEM_ASSERT_SIZE(ChrNode, 0x14);

#define CHR_SLOT(i) (lbl_802261D8.chr[i])   /* GameCfg.chr[i] */

EXTERN_C_BEGIN
ChrP* chr_init_dummy_team(PlayerCfg* pl, s32 unk10, u32 flags, u32 flags154, s32 unk980, s32 x);
ChrP* chr_init_static(s32 slot, s32 unk10, s32 chr, s32 unk20, s32 unk124, s32 hp, u32 flags, u32 flags154, s32 unk980,
                      s32 unkC);
ChrP* chr_init_team(s32 team, s32 slot, s32 unk10, s32 chr, s32 unk20, s32 unk124, s32 hp, u32 flags, u32 flags154,
                    s32 unk980, s32 unkC);
ChrP* chr_init_player(PlayerCfg* pl, u32 flags, u32 flags154, s32 x);
void chr_p_init(ChrP* c, PlayerCfg* pl, void* task, s32 x);
EXTERN_C_END
#endif
