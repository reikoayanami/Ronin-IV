/* RKO (26/09/26 21:49) — T5.14: HSD sysdolphin/baselib/controller.c, SEGUNDO TROZO PARCIAL (HSD_PadInit,
 * 0x801C4550-0x801C47BC). Se une a controller.c cuando se complete la TU (el hueco 0x801C31E0-0x801C4550: clamp, AD,
 * master/copy status, reset). Inicializa la librería de mandos: ajustes por defecto, la cola del juego, la vibración y
 * el estado maestro y de copia de los 4 mandos. C en el DOL. */
#include "game/sdk.h"

typedef struct DISC_STRUCT HSD_PadStatus {  /* estado procesado de un mando (0x44 B) */
    u8 data[0x44];
} HSD_PadStatus;
typedef struct DISC_STRUCT HSD_PadLibDataRaw {
    u8 qnum;
    u8 data1[7];
    DISC_PTR(void) queue;   /* 0x08 */
    u8 data2[0x28];
} HSD_PadLibDataRaw;
GMEM_ASSERT_SIZE(HSD_PadLibDataRaw, 0x34);

extern HSD_PadLibDataRaw lbl_8024C7C0;     /* HSD_PadLibData */
extern HSD_PadStatus lbl_8024C7F4[4];      /* HSD_PadMasterStatus */
extern HSD_PadStatus lbl_8024C904[4];      /* HSD_PadCopyStatus */
extern HSD_PadLibDataRaw lbl_8021A774;     /* ajustes por defecto */
extern HSD_PadStatus lbl_8021A730;         /* estado por defecto */
void HSD_PadRumbleInit(u16 nb_list, void* listdata);
void PADInit(void);

#if defined(__MWERKS__)
/* NONMATCHING en C (T5.14): direcciona HSD_PadLibData y los estados desde una base común (datos definidos en la TU
 * completa). El DOL usa el asm original; el port, el C. */
asm void HSD_PadInit(u8 qnum, void* queue, u16 nb_list, void* listdata) {
    nofralloc
    stwu r1, -0x70(r1)
    mflr r0
    stw r0, 0x74(r1)
    addi r11, r1, 0x70
    bl _savegpr_25
    lis r7, lbl_8021A774@ha
    lis r9, lbl_8024C7C0@ha
    addi r25, r7, lbl_8021A774@l
    lwz r8, 0x0(r25)
    addi r31, r9, lbl_8024C7C0@l
    lwz r0, 0x8(r25)
    addi r7, r31, 0x0
    stw r8, 0x0(r31)
    lwz r26, 0x4(r25)
    stw r0, 0x8(r31)
    lwz r27, 0xc(r25)
    lwz r28, 0x10(r25)
    lwz r29, 0x14(r25)
    lwz r30, 0x18(r25)
    lwz r12, 0x1c(r25)
    lwz r11, 0x20(r25)
    lwz r10, 0x24(r25)
    lwz r9, 0x28(r25)
    lwz r8, 0x2c(r25)
    lwz r0, 0x30(r25)
    stb r3, 0x0(r31)
    mr r3, r5
    stw r4, 0x8(r7)
    mr r4, r6
    stw r26, 0x4(r31)
    stw r27, 0xc(r31)
    stw r28, 0x10(r31)
    stw r29, 0x14(r31)
    stw r30, 0x18(r31)
    stw r12, 0x1c(r31)
    stw r11, 0x20(r31)
    stw r10, 0x24(r31)
    stw r9, 0x28(r31)
    stw r8, 0x2c(r31)
    stw r0, 0x30(r31)
    bl HSD_PadRumbleInit
    lis r3, lbl_8021A730@ha
    li r0, 0x8
    addi r3, r3, lbl_8021A730@l
    addi r6, r1, 0x4
    subi r4, r3, 0x4
    mtctr r0
lbl_801C460C:
    lwz r3, 0x4(r4)
    lwzu r0, 0x8(r4)
    stw r3, 0x4(r6)
    stwu r0, 0x8(r6)
    bdnz lbl_801C460C
    lwz r3, 0x4(r4)
    li r0, 0x8
    addi r5, r31, 0x30
    addi r4, r1, 0x4
    stw r3, 0x4(r6)
    mtctr r0
lbl_801C4638:
    lwz r3, 0x4(r4)
    lwzu r0, 0x8(r4)
    stw r3, 0x4(r5)
    stwu r0, 0x8(r5)
    bdnz lbl_801C4638
    lwz r3, 0x4(r4)
    li r0, 0x8
    addi r6, r31, 0x140
    addi r4, r1, 0x4
    stw r3, 0x4(r5)
    mtctr r0
lbl_801C4664:
    lwz r3, 0x4(r4)
    lwzu r0, 0x8(r4)
    stw r3, 0x4(r6)
    stwu r0, 0x8(r6)
    bdnz lbl_801C4664
    lwz r5, 0x4(r4)
    addi r3, r31, 0x34
    li r0, 0x8
    addi r4, r1, 0x4
    stw r5, 0x4(r6)
    addi r6, r3, 0x40
    mtctr r0
lbl_801C4694:
    lwz r3, 0x4(r4)
    lwzu r0, 0x8(r4)
    stw r3, 0x4(r6)
    stwu r0, 0x8(r6)
    bdnz lbl_801C4694
    lwz r5, 0x4(r4)
    addi r3, r31, 0x144
    li r0, 0x8
    addi r4, r1, 0x4
    stw r5, 0x4(r6)
    addi r6, r3, 0x40
    mtctr r0
lbl_801C46C4:
    lwz r3, 0x4(r4)
    lwzu r0, 0x8(r4)
    stw r3, 0x4(r6)
    stwu r0, 0x8(r6)
    bdnz lbl_801C46C4
    lwz r5, 0x4(r4)
    addi r3, r31, 0x34
    li r0, 0x8
    addi r4, r1, 0x4
    stw r5, 0x4(r6)
    addi r6, r3, 0x84
    mtctr r0
lbl_801C46F4:
    lwz r3, 0x4(r4)
    lwzu r0, 0x8(r4)
    stw r3, 0x4(r6)
    stwu r0, 0x8(r6)
    bdnz lbl_801C46F4
    lwz r5, 0x4(r4)
    addi r3, r31, 0x144
    li r0, 0x8
    addi r4, r1, 0x4
    stw r5, 0x4(r6)
    addi r6, r3, 0x84
    mtctr r0
lbl_801C4724:
    lwz r3, 0x4(r4)
    lwzu r0, 0x8(r4)
    stw r3, 0x4(r6)
    stwu r0, 0x8(r6)
    bdnz lbl_801C4724
    lwz r5, 0x4(r4)
    addi r3, r31, 0x34
    li r0, 0x8
    addi r4, r1, 0x4
    stw r5, 0x4(r6)
    addi r6, r3, 0xc8
    mtctr r0
lbl_801C4754:
    lwz r3, 0x4(r4)
    lwzu r0, 0x8(r4)
    stw r3, 0x4(r6)
    stwu r0, 0x8(r6)
    bdnz lbl_801C4754
    lwz r5, 0x4(r4)
    addi r3, r31, 0x144
    li r0, 0x8
    addi r4, r1, 0x4
    stw r5, 0x4(r6)
    addi r5, r3, 0xc8
    mtctr r0
lbl_801C4784:
    lwz r3, 0x4(r4)
    lwzu r0, 0x8(r4)
    stw r3, 0x4(r5)
    stwu r0, 0x8(r5)
    bdnz lbl_801C4784
    lwz r0, 0x4(r4)
    stw r0, 0x4(r5)
    bl PADInit
    addi r11, r1, 0x70
    bl _restgpr_25
    lwz r0, 0x74(r1)
    mtlr r0
    addi r1, r1, 0x70
    blr
}
#else
void HSD_PadInit(u8 qnum, void* queue, u16 nb_list, void* listdata) {
    HSD_PadStatus def;
    int i;

    lbl_8024C7C0 = lbl_8021A774;
    lbl_8024C7C0.qnum = qnum;
    DP_SET(lbl_8024C7C0.queue, queue);
    HSD_PadRumbleInit(nb_list, listdata);
    def = lbl_8021A730;
    for (i = 0; i < 4; i++) {
        lbl_8024C7F4[i] = def;
        lbl_8024C904[i] = def;
    }
    PADInit();
}
#endif
