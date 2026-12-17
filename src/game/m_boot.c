/* RKO (26/09/26 22:23) — T5.18: game/m_boot.c, TU PARCIAL (0x8000CBF4-0x8000D7C8, G4NJDA; nombre propio). El
 * arranque que main hace antes del bucle de escenas (fn_8000CF20): tres miniescenas, cada una con su tarea y su bucle
 * de frame (como GAME_Main):
 *   fn_8000CD0C + tarea fn_8000D630  carga fpack/cmn0000.fpk (logo/avisos "cmn/0000");
 *   fn_8000CE08 + tarea fn_8000CFCC  pregunta de barrido progresivo (si el cable lo permite);
 *   fn_8000CBF4 + tarea fn_8000D2B4  carga principal: cmn0000 + game3000 (FTSK), cachea game1000 y seq0000 en la FDB,
 *                                    abre la cabecera de seq0000 y lanza el script "kuro/loading", que avisa al
 *                                    terminar quitando el bit 0x80 de GameCfg.flags.
 * Las rutas son datos del DOL (lbl_801FD860 + desplazamiento). C++ en el DOL. */
#include "game/game.h"
#include "game/obj.h"
#include "game/slib.h"
#include "game/tsk.h"
#include "sysdolphin/initialize.h"

typedef struct DISC_STRUCT BootTask {
    s32 state;          /* 0x00 0xF0/0xF1 = terminar */
    s32 unk4;           /* 0x04 */
    s32 frames;         /* 0x08 */
    s32 step;           /* 0x0C subpaso (o elección en la pregunta de progresivo) */
} BootTask;

typedef struct DISC_STRUCT PadInput {     /* lbl_80222E70: entrada procesada del jugador 1 */
    u8 unk0[0x24];
    u32 held;           /* 0x24 */
    u32 trigger;        /* 0x28 pulsados este frame */
    u8 unk2C[0x14];
} PadInput;

EXTERN_C_BEGIN
extern char lbl_801FD860[];  /* rutas: +0x24 cmn0000.fpk, +0x38 game3000, +0x4C game1000, +0x60 seq0000,
                              * +0x74 "kuro/loading", +0x84 chr/cmn0000, +0x9C game0000 */
extern char lbl_801FD884[];  /* = lbl_801FD860 + 0x24 ("fpack/cmn0000.fpk") */
extern char lbl_801FD910[];  /* "cmn/0000" */
extern gs32 lbl_80277078;
extern PadInput lbl_80222E70;
extern u8 GXNtsc480Prog[0x3C];
void fn_80086ABC(int a, int b);
void fn_80011C64(int x);
void fn_80011A18(void);
void fn_8009BA2C(int x);
int fn_8000B0A8(int x);
void fn_8009B90C(int x);
void fn_800119E8(void);
void fn_80011BAC(void);
void fn_800869A0(void);
u8 HSD_PadGetRawQueueCount(void);
void handle_controller_inputs(void);
void wP_RunObjectFrameFunctions(void);
u8 Debug_PadPollRawQueueCount(void);
void fn_80011608(int x);
void fn_80011884(void);
void fn_80011804(void);
void fn_801078D8(void);
void fn_80014CC4(void);
u32 VIGetDTVStatus(void);
u32 OSGetProgressiveMode(void);
void OSSetProgressiveMode(u32 on);
void HSD_VISetConfigure(void* rmode);
void display_system_message(int msg, int x);
void sound_queue_add(int a, int b, int c, int d, int e);
void fn_800CFFA4(int x);
void fn_800D02B0(int a, int b);
void fn_800A05C8(void);
void fn_80099FEC(int x);
void fn_8008C7F4(int x);
void fn_80099350(char* path, int a, int b);
void fn_8007BAA4(int x);
s32 fn_8007B80C(void); /* T5.46: devuelve valor (code_8007a850.c) */
void fn_8007BA90(int x);
void fn_800710B0(char* path, u32 x);
int fn_8000CFCC(BootTask* t, u32 msg);
int fn_8000D2B4(BootTask* t, u32 msg);
int fn_8000D630(BootTask* t, u32 msg);
void fn_8000CD0C(int mode);
void fn_8000CE08(int mode);

/* el bucle de frame de una escena (igual que GAME_Main) */
#define SCENE_LOOP()                                                                                           \
    lbl_8022342C.result = 0;                                                                                   \
    lbl_8022342C.unk50 = 0;                                                                                    \
    while (lbl_8022342C.result >= 0) {                                                                         \
        for (lbl_8022342C.padQueue = HSD_PadGetRawQueueCount(); lbl_8022342C.padQueue > 0;                     \
             lbl_8022342C.padQueue--) {                                                                        \
            handle_controller_inputs();                                                                        \
            TsksExec(0, 5);                                                                                    \
            wP_RunObjectFrameFunctions();                                                                      \
            TsksExec(5, 0x19);                                                                                 \
        }                                                                                                      \
        Debug_PadPollRawQueueCount();                                                                          \
        fn_80011608(0);                                                                                        \
        fn_80011884();                                                                                         \
        lbl_8022342C.padQueue = 0;                                                                             \
        handle_controller_inputs();                                                                            \
        TsksExec(0, 5);                                                                                        \
        wP_RunObjectFrameFunctions();                                                                          \
        TsksExec(5, 0x19);                                                                                     \
        fn_80011804();                                                                                         \
        TskSendMsg(8);                                                                                         \
        fn_801078D8();                                                                                         \
        lbl_80277078.v = 0;                                                                                    \
    }                                                                                                          \
    fn_80014CC4();

#if defined(__MWERKS__)
/* NONMATCHING en C (T5.18): política de velocidad (el 0 compartido tras TskSetPrevMalloc, como en GAME_Main). El DOL
 * usa el asm original; el port, el C. */
asm void fn_8000CBF4(int mode) {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    cmpwi r3, 0x1
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    beq lbl_8000CC38
    bge lbl_8000CC38
    cmpwi r3, 0x0
    bge lbl_8000CC1C
    b lbl_8000CC38
lbl_8000CC1C:
    lis r4, fn_8000D2B4@ha
    li r3, 0x5
    addi r4, r4, fn_8000D2B4@l
    li r5, 0x14
    bl TskSetPrevMalloc
    li r0, 0x0
    stw r0, 0x0(r3)
lbl_8000CC38:
    lis r3, lbl_8022342C@ha
    li r0, 0x0
    addi r31, r3, lbl_8022342C@l
    stw r0, 0x4c(r31)
    stw r0, 0x50(r31)
    b lbl_8000CCE8
lbl_8000CC50:
    bl HSD_PadGetRawQueueCount
    clrlwi r0, r3, 24
    stw r0, 0x3c(r31)
    b lbl_8000CC8C
lbl_8000CC60:
    bl handle_controller_inputs
    li r3, 0x0
    li r4, 0x5
    bl TsksExec
    bl wP_RunObjectFrameFunctions
    li r3, 0x5
    li r4, 0x19
    bl TsksExec
    lwz r3, 0x3c(r31)
    subi r0, r3, 0x1
    stw r0, 0x3c(r31)
lbl_8000CC8C:
    lwz r0, 0x3c(r31)
    cmpwi r0, 0x0
    bgt lbl_8000CC60
    bl Debug_PadPollRawQueueCount
    li r3, 0x0
    bl fn_80011608
    bl fn_80011884
    li r0, 0x0
    stw r0, 0x3c(r31)
    bl handle_controller_inputs
    li r3, 0x0
    li r4, 0x5
    bl TsksExec
    bl wP_RunObjectFrameFunctions
    li r3, 0x5
    li r4, 0x19
    bl TsksExec
    bl fn_80011804
    li r3, 0x8
    bl TskSendMsg
    bl fn_801078D8
    li r0, 0x0
    stw r0, lbl_80277078(r13)
lbl_8000CCE8:
    lwz r0, 0x4c(r31)
    cmpwi r0, 0x0
    bge lbl_8000CC50
    bl fn_80014CC4
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}
#else
void fn_8000CBF4(int mode) {
    switch (mode) {
    case 0:
        ((gs32*)TskSetPrevMalloc(5, GFNP(fn_8000D2B4), 0x14))->v = 0;
        break;
    case 1:
        break;
    }
    SCENE_LOOP();
}
#endif

#if defined(__MWERKS__)
/* NONMATCHING en C (T5.18): política de velocidad (el 0 compartido tras TskSetPrevMalloc, como en GAME_Main). El DOL
 * usa el asm original; el port, el C. */
asm void fn_8000CD0C(int mode) {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r4, fn_8000D630@ha
    li r3, 0x5
    stw r0, 0x14(r1)
    addi r4, r4, fn_8000D630@l
    li r5, 0x14
    stw r31, 0xc(r1)
    bl TskSetPrevMalloc
    li r0, 0x0
    lis r4, lbl_8022342C@ha
    stw r0, 0x0(r3)
    addi r31, r4, lbl_8022342C@l
    stw r0, 0x4c(r31)
    stw r0, 0x50(r31)
    b lbl_8000CDE4
lbl_8000CD4C:
    bl HSD_PadGetRawQueueCount
    clrlwi r0, r3, 24
    stw r0, 0x3c(r31)
    b lbl_8000CD88
lbl_8000CD5C:
    bl handle_controller_inputs
    li r3, 0x0
    li r4, 0x5
    bl TsksExec
    bl wP_RunObjectFrameFunctions
    li r3, 0x5
    li r4, 0x19
    bl TsksExec
    lwz r3, 0x3c(r31)
    subi r0, r3, 0x1
    stw r0, 0x3c(r31)
lbl_8000CD88:
    lwz r0, 0x3c(r31)
    cmpwi r0, 0x0
    bgt lbl_8000CD5C
    bl Debug_PadPollRawQueueCount
    li r3, 0x0
    bl fn_80011608
    bl fn_80011884
    li r0, 0x0
    stw r0, 0x3c(r31)
    bl handle_controller_inputs
    li r3, 0x0
    li r4, 0x5
    bl TsksExec
    bl wP_RunObjectFrameFunctions
    li r3, 0x5
    li r4, 0x19
    bl TsksExec
    bl fn_80011804
    li r3, 0x8
    bl TskSendMsg
    bl fn_801078D8
    li r0, 0x0
    stw r0, lbl_80277078(r13)
lbl_8000CDE4:
    lwz r0, 0x4c(r31)
    cmpwi r0, 0x0
    bge lbl_8000CD4C
    bl fn_80014CC4
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}
#else
void fn_8000CD0C(int mode) {
    (void)mode;
    ((gs32*)TskSetPrevMalloc(5, GFNP(fn_8000D630), 0x14))->v = 0;
    SCENE_LOOP();
}
#endif

#if defined(__MWERKS__)
/* NONMATCHING en C (T5.18): política de velocidad (el 0 compartido tras TskSetPrevMalloc, como en GAME_Main). El DOL
 * usa el asm original; el port, el C. */
asm void fn_8000CE08(int mode) {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    cmpwi r3, 0x1
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    beq lbl_8000CE4C
    bge lbl_8000CE4C
    cmpwi r3, 0x0
    bge lbl_8000CE30
    b lbl_8000CE4C
lbl_8000CE30:
    lis r4, fn_8000CFCC@ha
    li r3, 0x5
    addi r4, r4, fn_8000CFCC@l
    li r5, 0x10
    bl TskSetPrevMalloc
    li r0, 0x0
    stw r0, 0x0(r3)
lbl_8000CE4C:
    lis r3, lbl_8022342C@ha
    li r0, 0x0
    addi r31, r3, lbl_8022342C@l
    stw r0, 0x4c(r31)
    stw r0, 0x50(r31)
    b lbl_8000CEFC
lbl_8000CE64:
    bl HSD_PadGetRawQueueCount
    clrlwi r0, r3, 24
    stw r0, 0x3c(r31)
    b lbl_8000CEA0
lbl_8000CE74:
    bl handle_controller_inputs
    li r3, 0x0
    li r4, 0x5
    bl TsksExec
    bl wP_RunObjectFrameFunctions
    li r3, 0x5
    li r4, 0x19
    bl TsksExec
    lwz r3, 0x3c(r31)
    subi r0, r3, 0x1
    stw r0, 0x3c(r31)
lbl_8000CEA0:
    lwz r0, 0x3c(r31)
    cmpwi r0, 0x0
    bgt lbl_8000CE74
    bl Debug_PadPollRawQueueCount
    li r3, 0x0
    bl fn_80011608
    bl fn_80011884
    li r0, 0x0
    stw r0, 0x3c(r31)
    bl handle_controller_inputs
    li r3, 0x0
    li r4, 0x5
    bl TsksExec
    bl wP_RunObjectFrameFunctions
    li r3, 0x5
    li r4, 0x19
    bl TsksExec
    bl fn_80011804
    li r3, 0x8
    bl TskSendMsg
    bl fn_801078D8
    li r0, 0x0
    stw r0, lbl_80277078(r13)
lbl_8000CEFC:
    lwz r0, 0x4c(r31)
    cmpwi r0, 0x0
    bge lbl_8000CE64
    bl fn_80014CC4
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}
#else
void fn_8000CE08(int mode) {
    switch (mode) {
    case 0:
        ((gs32*)TskSetPrevMalloc(5, GFNP(fn_8000CFCC), 0x10))->v = 0;
        break;
    case 1:
        break;
    }
    SCENE_LOOP();
}
#endif

int fn_8000CF20(int mode) {
    fn_80086ABC(0x100, 1);
    fn_80011C64(0);
    fn_80011A18();
    fn_8000CD0C(mode);
    fn_8000CE08(mode);
    fn_8009BA2C(0x10);
    if (fn_8000B0A8(0x40) == 0 || fn_8000B0A8(0x80) == 0) {
        fn_8009B90C(0);
    }
    fn_8000CBF4(mode);
    fn_800119E8();
    fn_80011BAC();
    fn_800869A0();
    DeleteAllObj(0xFF, 0x10000);
    return lbl_8022342C.result;
}

/* pregunta de barrido progresivo */
int fn_8000CFCC(BootTask* t, u32 msg) {
    if (msg != 0) {
        if (msg & 1) {
            t->state = 0xF0;
            return 1;
        }
        return 0;
    }
    switch (t->state) {
    case 0:
        t->unk4 = 0;
        t->frames = 0;
        t->step = 1;
        t->state++;
        break;
    case 1:
        if (VIGetDTVStatus() == 0) {
            t->state = 0xF0;
        } else {
            t->unk4 = OSGetProgressiveMode();
            if (lbl_80222E70.held & 0x200) {
                t->unk4 = 1;
            }
            if (t->unk4 == 0) {
                t->state = 0xF0;
            } else {
                t->state++;
            }
        }
        break;
    case 2:
        t->frames++;
        if (t->step != 0) {
            display_system_message(5, 1);
        } else {
            display_system_message(6, 1);
        }
        if (lbl_80222E70.trigger & 0x40001) {
            t->step = 1;
            t->frames = 0;
        }
        if (lbl_80222E70.trigger & 0x80002) {
            t->step = 0;
            t->frames = 0;
        }
        if ((lbl_80222E70.trigger & 0x100) || t->frames > 600) {
            if (t->step != 0) {
                t->frames = 0;
                OSSetProgressiveMode(1);
                HSD_VISetBlack(1);
                t->state++;
            } else {
                t->frames = 0;
                OSSetProgressiveMode(0);
                t->state = 4;
            }
        }
        break;
    case 3:
        if (t->frames == 0) {
            HSD_VISetConfigure(GXNtsc480Prog);
        }
        t->frames++;
        if (t->frames > 100) {
            HSD_VISetBlack(0);
            t->frames = 0;
            t->state++;
        }
        break;
    case 4:
        t->frames++;
        if (t->step != 0) {
            display_system_message(7, 1);
        } else {
            display_system_message(8, 1);
        }
        if (lbl_80222E70.trigger & 0x1100) {
            t->state = 0xF0;
        }
        if (t->frames > 300) {
            t->state = 0xF0;
        }
        break;
    case 0xF0:
        lbl_8022342C.result = -1;
        t->state = 0xF1;
        /* fallthrough */
    case 0xF1:
        TskFree((void*)t);
        break;
    }
    return 0;
}

/* carga principal del arranque */
#if defined(__MWERKS__)
/* NONMATCHING en C (T5.18): política de velocidad (el 0 compartido tras TskSetPrevMalloc, como en GAME_Main). El DOL
 * usa el asm original; el port, el C. */
asm int fn_8000D2B4(BootTask* t, u32 msg) {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    cmplwi r4, 0x0
    lis r5, lbl_801FD860@ha
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r3
    stw r30, 0x8(r1)
    addi r30, r5, lbl_801FD860@l
    beq lbl_8000D2FC
    clrlwi. r0, r4, 31
    beq lbl_8000D2F4
    li r0, 0xf0
    li r3, 0x1
    stw r0, 0x0(r31)
    b lbl_8000D618
lbl_8000D2F4:
    li r3, 0x0
    b lbl_8000D618
lbl_8000D2FC:
    lwz r0, 0x0(r31)
    cmpwi r0, 0xb
    beq lbl_8000D5AC
    bge lbl_8000D338
    cmpwi r0, 0x2
    beq lbl_8000D428
    bge lbl_8000D328
    cmpwi r0, 0x0
    beq lbl_8000D35C
    bge lbl_8000D378
    b lbl_8000D608
lbl_8000D328:
    cmpwi r0, 0x4
    beq lbl_8000D4E4
    bge lbl_8000D608
    b lbl_8000D480
lbl_8000D338:
    cmpwi r0, 0xf0
    beq lbl_8000D5C8
    bge lbl_8000D350
    cmpwi r0, 0xd
    bge lbl_8000D608
    b lbl_8000D5BC
lbl_8000D350:
    cmpwi r0, 0xf2
    bge lbl_8000D608
    b lbl_8000D5E0
lbl_8000D35C:
    li r0, 0x0
    stw r0, 0x4(r31)
    stw r0, 0x8(r31)
    stw r0, 0xc(r31)
    lwz r3, 0x0(r31)
    addi r0, r3, 0x1
    stw r0, 0x0(r31)
lbl_8000D378:
    lwz r0, 0xc(r31)
    cmpwi r0, 0x1
    beq lbl_8000D3C4
    bge lbl_8000D394
    cmpwi r0, 0x0
    bge lbl_8000D3A0
    b lbl_8000D608
lbl_8000D394:
    cmpwi r0, 0x3
    bge lbl_8000D608
    b lbl_8000D3E8
lbl_8000D3A0:
    addi r3, r30, 0x24
    li r4, 0x2
    bl FPACK_Open
    cmpwi r3, 0x0
    blt lbl_8000D608
    lwz r3, 0xc(r31)
    addi r0, r3, 0x1
    stw r0, 0xc(r31)
    b lbl_8000D608
lbl_8000D3C4:
    addi r3, r30, 0x38
    li r4, 0x2
    bl FPACK_Open
    cmpwi r3, 0x0
    blt lbl_8000D608
    lwz r3, 0xc(r31)
    addi r0, r3, 0x1
    stw r0, 0xc(r31)
    b lbl_8000D608
lbl_8000D3E8:
    li r3, 0x0
    li r4, 0x0
    bl fn_800D02B0
    bl fn_800A05C8
    li r3, 0x0
    bl fn_80099FEC
    li r3, 0x1
    bl fn_8008C7F4
    li r3, -0x1
    bl FPACK_Close
    li r0, 0x0
    stw r0, 0xc(r31)
    lwz r3, 0x0(r31)
    addi r0, r3, 0x1
    stw r0, 0x0(r31)
    b lbl_8000D608
lbl_8000D428:
    lwz r0, 0xc(r31)
    cmpwi r0, 0x1
    beq lbl_8000D468
    bge lbl_8000D608
    cmpwi r0, 0x0
    bge lbl_8000D444
    b lbl_8000D608
lbl_8000D444:
    addi r3, r30, 0x4c
    li r4, 0x1000
    bl SLIB_FtskCacheFile
    cmpwi r3, 0x0
    blt lbl_8000D608
    lwz r3, 0xc(r31)
    addi r0, r3, 0x1
    stw r0, 0xc(r31)
    b lbl_8000D608
lbl_8000D468:
    li r0, 0x0
    stw r0, 0xc(r31)
    lwz r3, 0x0(r31)
    addi r0, r3, 0x1
    stw r0, 0x0(r31)
    b lbl_8000D608
lbl_8000D480:
    lwz r0, 0xc(r31)
    cmpwi r0, 0x1
    beq lbl_8000D4C0
    bge lbl_8000D608
    cmpwi r0, 0x0
    bge lbl_8000D49C
    b lbl_8000D608
lbl_8000D49C:
    addi r3, r30, 0x60
    li r4, 0x1000
    bl SLIB_FtskCacheFile
    cmpwi r3, 0x0
    blt lbl_8000D608
    lwz r3, 0xc(r31)
    addi r0, r3, 0x1
    stw r0, 0xc(r31)
    b lbl_8000D608
lbl_8000D4C0:
    addi r3, r30, 0x60
    li r4, 0x4
    bl FPACK_OpenHead
    li r0, 0x0
    stw r0, 0xc(r31)
    lwz r3, 0x0(r31)
    addi r0, r3, 0x1
    stw r0, 0x0(r31)
    b lbl_8000D608
lbl_8000D4E4:
    lwz r4, 0xc(r31)
    cmpwi r4, 0x2
    beq lbl_8000D578
    bge lbl_8000D504
    cmpwi r4, 0x0
    beq lbl_8000D510
    bge lbl_8000D55C
    b lbl_8000D608
lbl_8000D504:
    cmpwi r4, 0x4
    bge lbl_8000D608
    b lbl_8000D594
lbl_8000D510:
    lis r4, lbl_802261D8@ha
    addi r3, r30, 0x74
    addi r6, r4, lbl_802261D8@l
    li r4, 0x3
    lwz r0, 0x0(r6)
    li r5, 0x0
    ori r0, r0, 0x80
    stw r0, 0x0(r6)
    bl fn_80099350
    addi r3, r30, 0x84
    li r4, 0x200
    bl SLIB_FtskCacheFile
    addi r3, r30, 0x9c
    li r4, 0x1000
    bl SLIB_FtskCacheFile
    lwz r3, 0xc(r31)
    addi r0, r3, 0x1
    stw r0, 0xc(r31)
    b lbl_8000D608
lbl_8000D55C:
    bl SLIB_FtskNum
    cmpwi r3, 0x0
    bne lbl_8000D608
    lwz r3, 0xc(r31)
    addi r0, r3, 0x1
    stw r0, 0xc(r31)
    b lbl_8000D608
lbl_8000D578:
    lis r3, lbl_802261D8@ha
    lwz r0, lbl_802261D8@l(r3)
    rlwinm. r0, r0, 0, 24, 24
    bne lbl_8000D608
    addi r0, r4, 0x1
    stw r0, 0xc(r31)
    b lbl_8000D608
lbl_8000D594:
    bl SLIB_FtskClear
    li r3, 0x0
    li r0, 0xb
    stw r3, 0xc(r31)
    stw r0, 0x0(r31)
    b lbl_8000D608
lbl_8000D5AC:
    li r3, 0xc
    li r0, 0x0
    stw r3, 0x0(r31)
    stw r0, 0x8(r31)
lbl_8000D5BC:
    li r0, 0xf0
    stw r0, 0x0(r31)
    b lbl_8000D608
lbl_8000D5C8:
    lis r3, lbl_8022342C@ha
    li r4, -0x1
    addi r3, r3, lbl_8022342C@l
    li r0, 0xf1
    stw r4, 0x4c(r3)
    stw r0, 0x0(r31)
lbl_8000D5E0:
    li r3, 0x203
    li r4, 0x0
    li r5, 0x0
    li r6, 0x0
    li r7, 0x0
    bl sound_queue_add
    li r3, -0x1
    bl fn_800CFFA4
    mr r3, r31
    bl TskFree
lbl_8000D608:
    lwz r4, 0x8(r31)
    li r3, 0x0
    addi r0, r4, 0x1
    stw r0, 0x8(r31)
lbl_8000D618:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}
#else
int fn_8000D2B4(BootTask* t, u32 msg) {
    if (msg != 0) {
        if (msg & 1) {
            t->state = 0xF0;
            return 1;
        }
        return 0;
    }
    switch (t->state) {
    case 0:
        t->unk4 = 0;
        t->frames = 0;
        t->step = 0;
        t->state++;
        /* fallthrough */
    case 1:
        switch (t->step) {
        case 0:
            if (FPACK_Open(lbl_801FD860 + 0x24, 2) >= 0) {
                t->step++;
            }
            break;
        case 1:
            if (FPACK_Open(lbl_801FD860 + 0x38, 2) >= 0) {
                t->step++;
            }
            break;
        case 2:
            fn_800D02B0(0, 0);
            fn_800A05C8();
            fn_80099FEC(0);
            fn_8008C7F4(1);
            FPACK_Close(-1);
            t->step = 0;
            t->state++;
            break;
        }
        break;
    case 2:
        switch (t->step) {
        case 0:
            if (SLIB_FtskCacheFile(lbl_801FD860 + 0x4C, 0x1000, 0) >= 0) {
                t->step++;
            }
            break;
        case 1:
            t->step = 0;
            t->state++;
            break;
        }
        break;
    case 3:
        switch (t->step) {
        case 0:
            if (SLIB_FtskCacheFile(lbl_801FD860 + 0x60, 0x1000, 0) >= 0) {
                t->step++;
            }
            break;
        case 1:
            FPACK_OpenHead(lbl_801FD860 + 0x60, 4);
            t->step = 0;
            t->state++;
            break;
        }
        break;
    case 4:
        switch (t->step) {
        case 0:
            lbl_802261D8.flags |= 0x80;
            fn_80099350(lbl_801FD860 + 0x74, 3, 0);
            SLIB_FtskCacheFile(lbl_801FD860 + 0x84, 0x200, 0);
            SLIB_FtskCacheFile(lbl_801FD860 + 0x9C, 0x1000, 0);
            t->step++;
            break;
        case 1:
            if (SLIB_FtskNum() == 0) {
                t->step++;
            }
            break;
        case 2:
            if (!(lbl_802261D8.flags & 0x80)) { /* lo quita el script "kuro/loading" */
                t->step++;
            }
            break;
        case 3:
            SLIB_FtskClear();
            t->step = 0;
            t->state = 0xB;
            break;
        }
        break;
    case 0xB:
        t->state = 0xC;
        t->frames = 0;
        /* fallthrough */
    case 0xC:
        t->state = 0xF0;
        break;
    case 0xF0:
        lbl_8022342C.result = -1;
        t->state = 0xF1;
        /* fallthrough */
    case 0xF1:
        sound_queue_add(0x203, 0, 0, 0, 0);
        fn_800CFFA4(-1);
        TskFree((void*)t);
        break;
    }
    t->frames++;
    return 0;
}
#endif

/* carga de fpack/cmn0000.fpk y del recurso "cmn/0000" */
int fn_8000D630(BootTask* t, u32 msg) {
    if (msg != 0) {
        if (msg & 1) {
            t->state = 0xF0;
            return 1;
        }
        return 0;
    }
    switch (t->state) {
    case 0:
        t->unk4 = 0;
        t->frames = 0;
        t->step = 0;
        t->state++;
        /* fallthrough */
    case 1:
        switch (t->step) {
        case 0:
            if (FPACK_Open(lbl_801FD884, 2) >= 0) {
                t->step++;
            }
            break;
        case 1:
            fn_8007BAA4(0);
            fn_8007B80C();
            fn_8007BA90(0x40);
            fn_800710B0(lbl_801FD910, 0x10800);
            fn_80086ABC(0x100, 0);
            FPACK_Close(-1);
            t->step = 0;
            t->state++;
            break;
        }
        break;
    case 2:
        t->state = 0xF0;
        break;
    case 0xF0:
        lbl_8022342C.result = -1;
        t->state = 0xF1;
        /* fallthrough */
    case 0xF1:
        sound_queue_add(0x203, 0, 0, 0, 0);
        fn_800CFFA4(-1);
        TskFree((void*)t);
        break;
    }
    t->frames++;
    return 0;
}
EXTERN_C_END
