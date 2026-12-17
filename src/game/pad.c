/* RKO (26/09/26 21:03) — T5.10: game/pad.c, TU PARCIAL (Pad_Init; T5.14: + fn_800143AC → 0x800143AC-0x80014480, G4NJDA).
 * La TU de mandos real abarca el bloque 0x80013680?-0x800147FC (vibración, lectura, sticks, initialize_controllers…):
 * se irá ampliando cuando la frontera de UNIMPL lo pida (política de velocidad). C++ en el DOL (Pad_Init sin mangling). */
#include "game/sdk.h"
#include "game/game.h"

typedef struct DISC_STRUCT PadConfig {
    u32 w[8];                /* 0x20 B de ajustes del lector (fn_80014284 los reparte en HSD_PadLibData) */
} PadConfig;
typedef struct DISC_STRUCT PadWork {
    u8 rumble[0x180];        /* 0x000 HSD_PadRumbleListData ×0xC */
    u8 queue[0x104];         /* 0x180 cola de estados crudos (5) */
    PadConfig cfg;           /* 0x284 = lbl_80222E44 (config «3» de fn_80014284) */
} PadWork;
GMEM_ASSERT_SIZE(PadWork, 0x2A4);

EXTERN_C_BEGIN
extern PadWork lbl_80222BC0;
void HSD_PadRenewRawStatus(void);
extern PadConfig lbl_802062C8;  /* configuración 1 (por defecto) */
void HSD_PadInit(u8 qnum, void* queue, u16 nb_list, void* listdata);
void HSD_PadRumbleSetMaxList(int n);
void fn_80014358(int cfg);      /* elige configuración: 1, 2, 3 o puntero (misma TU) */
void initialize_controllers(void);
void fn_80014484(void);

/* RKO (26/09/26 21:49) — T5.14: callback de post-retrace de VI del juego (lo instala fn_80011A18): cuenta retraces y
 * lee los mandos a la cola de HSD. */
void fn_800143AC(u32 count) {
    (void)count;
    lbl_8022342C.retraceCount++;
    HSD_PadRenewRawStatus();
}

#if defined(__MWERKS__)
/* NONMATCHING en C (T5.10): el original direcciona lbl_80222BC0/lbl_80222E44 desde una base común en r31, señal de
 * que esos .bss se definen en la TU de mandos; se reintentará al completarla. El DOL usa el asm original; el port, el C. */
asm void Pad_Init(void) {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r4, lbl_80222BC0@ha
    li r3, 0x5
    stw r0, 0x14(r1)
    li r5, 0xc
    stw r31, 0xc(r1)
    addi r31, r4, lbl_80222BC0@l
    addi r4, r31, 0x180
    addi r6, r31, 0x0
    bl HSD_PadInit
    li r3, 0x3
    bl HSD_PadRumbleSetMaxList
    lis r4, lbl_802062C8@ha
    li r3, 0x1
    addi r11, r4, lbl_802062C8@l
    lwz r10, 0x0(r11)
    lwz r9, 0x4(r11)
    lwz r8, 0x8(r11)
    lwz r7, 0xc(r11)
    lwz r6, 0x10(r11)
    lwz r5, 0x14(r11)
    lwz r4, 0x18(r11)
    lwz r0, 0x1c(r11)
    stw r10, 0x284(r31)
    stw r9, 0x288(r31)
    stw r8, 0x28c(r31)
    stw r7, 0x290(r31)
    stw r6, 0x294(r31)
    stw r5, 0x298(r31)
    stw r4, 0x29c(r31)
    stw r0, 0x2a0(r31)
    bl fn_80014358
    bl initialize_controllers
    bl fn_80014484
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}
#else
void Pad_Init(void) {
    PadWork* w = &lbl_80222BC0;

    HSD_PadInit(5, w->queue, 0xC, w->rumble);
    HSD_PadRumbleSetMaxList(3);
    w->cfg = lbl_802062C8;
    fn_80014358(1);
    initialize_controllers();
    fn_80014484();
}
#endif
EXTERN_C_END
