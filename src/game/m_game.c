/* RKO (26/09/26 21:32) — T5.12: game/m_game.c, TU PARCIAL (0x8000B420-0x8000B830 de 0x8000B420-0x8000C978, G4NJDA):
 * GAME_Battle y GAME_Main, el bucle de frame de las escenas. Por cada estado de mando en cola: entrada → tareas 0-4 →
 * funciones de frame de los objetos → tareas 5-24; después sondeo de mandos, vídeo, render y mensajes, hasta que
 * GameState.result < 0. Pendiente de la TU: fn_8000B830 (tarea de 0xF64 B), fn_8000C794, GAME_UpdateTotalMatches.
 * C++ en el DOL. */
#include "game/game.h"

EXTERN_C_BEGIN
extern gs32 lbl_80277078;
void fn_800122B0(int level);
void DoNothingEnterLoop(void);
void fn_80086ABC(int a, int b);
void fn_80014740(int mode);
void fn_80011C64(int x);
void fn_80011A18(void);
void fn_80099FA8(int x);
void seq_init_char_sel(int a, int b);
void seq_init_choice(int x);
void seq_init_options_(int x);
void* TskSetPrevMalloc(int prio, void* fn, u32 size);
void fn_8000B830(void);
int fn_800CC500(void);
u8 HSD_PadGetRawQueueCount(void);
void handle_controller_inputs(void);
void TsksExec(int from, int to);
void wP_RunObjectFrameFunctions(void);
void Debug_PadPollRawQueueCount(void);
void fn_80011608(int x);
void fn_80011884(void);
void fn_80011804(void);
void TskSendMsg(int msg);
void fn_801078D8(void);
void fn_80014CC4(void);
void GAME_UpdateTotalMatches(void);
void fn_8009B7DC(int x);
void fn_800119E8(void);
void fn_80011BAC(void);
void fn_800146CC(void);
void fn_800869A0(void);
void DoNothingExitLoop(void);
void DeleteAllObj(int a, u32 b);
EXTERN_C_END

int GAME_Battle(int mode) {
    fn_800122B0(0);
    lbl_802261D8.flags = 1;
    if (mode >= 0) {
        lbl_802261D8.battleMode = mode;
    }
    lbl_802261D8.unk18 = 4;
    DoNothingEnterLoop();
    fn_80086ABC(0x100, 0);
    switch (lbl_802261D8.battleMode) {
    case 10:
        fn_80014740(4);
        break;
    case 11:
        fn_80014740(4);
        break;
    case 7:
        fn_80014740(3);
        break;
    case 6:
        if (lbl_802261D8.flags8 & 0x20000000) {
            if (lbl_802261D8.unk40 == 0x140 || lbl_802261D8.unk40 == 0x141 || lbl_802261D8.unk40 == 0x142) {
                fn_80014740(8);
            } else {
                fn_80014740(7);
            }
        } else {
            fn_80014740(3);
        }
        break;
    default:
        fn_80014740(2);
        break;
    }
    fn_80011C64(0);
    fn_80011A18();
    fn_80099FA8(0);
    seq_init_char_sel(8, 1);
    lbl_8022342C.result = 0;
    lbl_8022342C.unk50 = 0;
    while (lbl_8022342C.result >= 0) {
        if (fn_800CC500() == 0) {
            for (lbl_8022342C.padQueue = HSD_PadGetRawQueueCount(); lbl_8022342C.padQueue > 0;
                 lbl_8022342C.padQueue--) {
                handle_controller_inputs();
                TsksExec(0, 5);
                wP_RunObjectFrameFunctions();
                TsksExec(5, 0x19);
            }
        }
        Debug_PadPollRawQueueCount();
        fn_80011608(0);
        fn_80011884();
        lbl_8022342C.padQueue = 0;
        handle_controller_inputs();
        TsksExec(0, 5);
        wP_RunObjectFrameFunctions();
        TsksExec(5, 0x19);
        fn_80011804();
        TskSendMsg(8);
        fn_801078D8();
        lbl_80277078.v = 0;
    }
    fn_80014CC4();
    GAME_UpdateTotalMatches();
    if (((gs16*)&lbl_802231E8[0x1E])->v != 0 && ((gs32*)&lbl_80224B58[0x20])->v != 0) {
        fn_8009B7DC(0x10);
    }
    fn_800119E8();
    fn_80011BAC();
    fn_800146CC();
    fn_800869A0();
    DoNothingExitLoop();
    DeleteAllObj(0xFF, 0x10000);
    return lbl_8022342C.result;
}

#if defined(__MWERKS__)
/* NONMATCHING en C (T5.12): 4 palabras (MWCC adelanta el 0 que se guarda tras TskSetPrevMalloc a r31). El DOL usa
 * el asm original; el port, el C. */
asm int GAME_Main(int mode) {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r3
    li r3, 0x0
    bl fn_800122B0
    bl DoNothingEnterLoop
    li r3, 0x100
    li r4, 0x0
    bl fn_80086ABC
    li r3, 0x1
    bl fn_80014740
    li r3, 0x0
    bl fn_80011C64
    bl fn_80011A18
    li r3, 0x0
    bl fn_80099FA8
    cmpwi r31, 0x1
    beq lbl_8000B6F8
    bge lbl_8000B6E0
    cmpwi r31, 0x0
    bge lbl_8000B6EC
    b lbl_8000B728
lbl_8000B6E0:
    cmpwi r31, 0x3
    bge lbl_8000B728
    b lbl_8000B718
lbl_8000B6EC:
    li r3, 0x0
    bl seq_init_choice
    b lbl_8000B728
lbl_8000B6F8:
    lis r4, fn_8000B830@ha
    li r3, 0x5
    addi r4, r4, fn_8000B830@l
    li r5, 0x10
    bl TskSetPrevMalloc
    li r0, 0x0
    stw r0, 0x0(r3)
    b lbl_8000B728
lbl_8000B718:
    lis r3, lbl_8022342C@ha
    addi r3, r3, lbl_8022342C@l
    lwz r3, 0x60(r3)
    bl seq_init_options_
lbl_8000B728:
    lis r3, lbl_8022342C@ha
    li r0, 0x0
    addi r31, r3, lbl_8022342C@l
    stw r0, 0x4c(r31)
    stw r0, 0x50(r31)
    b lbl_8000B7E4
lbl_8000B740:
    bl fn_800CC500
    cmpwi r3, 0x0
    bne lbl_8000B794
    bl HSD_PadGetRawQueueCount
    clrlwi r0, r3, 24
    stw r0, 0x3c(r31)
    b lbl_8000B788
lbl_8000B75C:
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
lbl_8000B788:
    lwz r0, 0x3c(r31)
    cmpwi r0, 0x0
    bgt lbl_8000B75C
lbl_8000B794:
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
lbl_8000B7E4:
    lwz r0, 0x4c(r31)
    cmpwi r0, 0x0
    bge lbl_8000B740
    bl fn_80014CC4
    bl fn_80014CC4
    bl fn_800119E8
    bl fn_80011BAC
    bl fn_800146CC
    bl fn_800869A0
    bl DoNothingExitLoop
    li r3, 0xff
    lis r4, 0x1
    bl DeleteAllObj
    lwz r0, 0x14(r1)
    lwz r3, 0x4c(r31)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}
#else
int GAME_Main(int mode) {
    fn_800122B0(0);
    DoNothingEnterLoop();
    fn_80086ABC(0x100, 0);
    fn_80014740(1);
    fn_80011C64(0);
    fn_80011A18();
    fn_80099FA8(0);
    switch (mode) {
    case 0:
        seq_init_choice(0);
        break;
    case 1:
        *(u32*)TskSetPrevMalloc(5, GFNP(fn_8000B830), 0x10) = 0; /* 0: igual en BE */
        break;
    case 2:
        seq_init_options_(lbl_8022342C.unk60);
        break;
    }
    lbl_8022342C.result = 0;
    lbl_8022342C.unk50 = 0;
    while (lbl_8022342C.result >= 0) {
        if (fn_800CC500() == 0) {
            for (lbl_8022342C.padQueue = HSD_PadGetRawQueueCount(); lbl_8022342C.padQueue > 0;
                 lbl_8022342C.padQueue--) {
                handle_controller_inputs();
                TsksExec(0, 5);
                wP_RunObjectFrameFunctions();
                TsksExec(5, 0x19);
            }
        }
        Debug_PadPollRawQueueCount();
        fn_80011608(0);
        fn_80011884();
        lbl_8022342C.padQueue = 0;
        handle_controller_inputs();
        TsksExec(0, 5);
        wP_RunObjectFrameFunctions();
        TsksExec(5, 0x19);
        fn_80011804();
        TskSendMsg(8);
        fn_801078D8();
        lbl_80277078.v = 0;
    }
    fn_80014CC4();
    fn_80014CC4();
    fn_800119E8();
    fn_80011BAC();
    fn_800146CC();
    fn_800869A0();
    DoNothingExitLoop();
    DeleteAllObj(0xFF, 0x10000);
    return lbl_8022342C.result;
}
#endif
