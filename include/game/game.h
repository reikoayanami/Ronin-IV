/* RKO (26/09/26 20:34) — T5.8: estado global del juego (m_main/m_game) visto desde el C. Solo los campos ya usados;
 * el resto va como relleno con el tamaño real de symbols.txt. */
#ifndef GAME_GAME_H
#define GAME_GAME_H
#include "game/cxx.h"
#include "guest/gmem.h"
/* RKO (11/12/26 20:05) — F10: los nombres del DOL que el port renombra (gnames.h, como en sdk.h): terminate → guest_terminate en todas
 * las plataformas (la UCRT de Windows exporta terminate); m_main.c solo incluye este */
#if !defined(__MWERKS__) && defined(__has_include)
#if __has_include("gnames.h")
#include "gnames.h"
#endif
#endif

/* escenas del bucle de main (GameState.scene) */
#define SCENE_BOOT     1  /* logos y vídeos de intro */
#define SCENE_TITLE0   2
#define SCENE_MENU     3  /* GAME_Main(0) */
#define SCENE_MAIN1    4  /* GAME_Main(1) */
#define SCENE_BATTLE   5
#define SCENE_BATTLE2  6
#define SCENE_MISSION  7
#define SCENE_MAIN2    8  /* GAME_Main(2) */
#define SCENE_EXIT     12

typedef struct DISC_STRUCT GameState {
    u8 unk0[0x30];
    s32 retraceCount;   /* 0x30 retraces de VI (callback fn_800143AC) */
    u8 unk34[4];
    s32 frameCount;     /* 0x38 frames dibujados */
    s32 padQueue;       /* 0x3C estados de mando pendientes de procesar este frame */
    u8 unk40[4];
    s32 scene;          /* 0x44 */
    u8 unk48[4];
    s32 result;         /* 0x4C < 0: salir del bucle de la escena (y valor que devuelve) */
    s32 unk50;          /* 0x50 */
    u8 unk54[8];
    s32 unk5C;          /* 0x5C */
    s32 unk60;          /* 0x60 (GAME_Main(2): seq_init_options_) */
    u8 unk64[0xC08];
    s32 sysMessage;     /* 0xC6C mensaje de sistema en pantalla (error de disco…) */
    u8 unkC70[4];
    u32 flagsC74;       /* 0xC74: 1 = pantalla de error de disco, 2 = sin cargas, 0x10 = reset permitido,
                         *        0x20 = volver al menú tras el combate */
    u8 unkC78[4];
} GameState;
GMEM_ASSERT_SIZE(GameState, 0xC7C);

typedef struct DISC_STRUCT GameCfg {
    u32 flags;          /* 0x00: 0x200 = intro vista (GAME_Battle pone 1) */
    u8 unk4[4];
    u32 flags8;         /* 0x08: 0x20000000 = … (modo de combate 6) */
    u8 unkC[4];
    s32 unk10;          /* 0x10 */
    s32 battleMode;     /* 0x14 */
    s32 unk18;          /* 0x18 */
    u8 unk1C[0x14];
    s32 nchr;           /* 0x30 personajes creados (chr_obj.c) */
    s32 unk34;          /* 0x34 personajes creados por las altas «con peso» */
    s32 weight;         /* 0x38 suma del peso de los personajes (fn_8002A7BC) */
    u32 flags3C;        /* 0x3C 0x20000000: … (el título lo quita) */
    s32 unk40;          /* 0x40 escenario / personaje (0x140-0x142: …) */
    u8 unk44[0x21D8];
    DISC_PTR(void) sceneWork; /* 0x221C 0x170 B de la escena (fn_800D6670) */
    DISC_PTR(struct ChrP) chr[12]; /* 0x2220 personajes por hueco (chr_init_*) */
    u8 unk2250[0x1C];
    s32 stageCached;    /* 0x226C escenario cuyo .fpk está en la FDB (RKO 30/09/26 14:41 — T5.43, fn_80031120) */
    u8 unk2270[0x90];
    s32 chrExtra;       /* 0x2300 ficheros extra por personaje (1: xx4000, 2: xx4100; fn_80031120) */
    s32 cmnSet;         /* 0x2304 juego de .fpk comunes en caché (2: scmn0000, 3: game3005 + cmn0001 + unite,
                         *        4: unite; fn_80031120) */
    u8 unk2308[0x20];
} GameCfg;
GMEM_ASSERT_SIZE(GameCfg, 0x2328);

typedef struct DISC_STRUCT MenuCursor {
    s16 unk0;           /* 0x00 nivel de depuración (0 = sin HUD de depuración) */
    u8 unk2[2];
    u32 flags4;         /* 0x04 0x40 = HUD 2D */
    u8 unk8[4];
    s16 unkC;           /* 0x0C */
    s16 unkE;           /* 0x0E */
    u8 unk10[0x14];
    s16 unk24;          /* 0x24 */
    s16 unk26;          /* 0x26 */
    u8 unk28[0x5C];
} MenuCursor;
GMEM_ASSERT_SIZE(MenuCursor, 0x84);

EXTERN_C_BEGIN
extern GameState lbl_8022342C;
extern GameCfg lbl_802261D8;
extern MenuCursor lbl_802233A8;
extern u8 lbl_802231E8[0x1C0];   /* partida (GAME_InitSave) */
extern u8 lbl_80224B58[0x1670];  /* datos guardados (contadores, desbloqueos…) */
extern u8 lbl_80228F28[0xC0];

void CheckHotReset(void);
void OS_VI_DVD_Init(void);
void Pad_Init(void);
void init_heap(u32 size);
void HSD_GX_Init(void);
u32 OSGetTick(void);
void seed_random(u32 seed);
void SomethingDisplay(void);
void MATH_Init(void);
void fn_80014D2C(void);
void SOUND_Init(int a, int b, int c, int d);
void fn_8006C538(void);
void fn_800680E0(void* p, int n);
void GAME_InitSave(void* save);
void fn_8000B0EC(void* p);
void InitUnused(int x);
void fn_8003FFE0(int a, int b, int c);
void fn_800CE7BC(int x);
int fn_8000CF20(int x);
void menu_values_init(int x);
void fn_8002B9E0(void);
void fn_8009B4C8(void);
void fn_800D686C(void);
void fn_80034768(void);
void fn_80099F94(int x);
void h4m_play(int movie, int a, int b);
void fn_800116D0(void);
void fn_800D6830(int a, int b);
void terminate(void);
void exit(int status);
EXTERN_C_END

#ifndef __cplusplus
#define SEQ_InitWork00 SEQ_InitWork00__Fi
#define GAME_Main GAME_Main__Fi
#define GAME_Battle GAME_Battle__Fi
#define GAME_Mission GAME_Mission__Fi
#endif
void SEQ_InitWork00(int n);
int GAME_Main(int mode);
int GAME_Battle(int mode);
void GAME_Mission(int mode);
#endif
