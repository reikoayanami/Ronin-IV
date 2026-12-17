/* RKO (08/10/26 13:50) — T5.54: game/code_80014480.c (0x80014480-0x800147FC, G4NJDA; trozo sin nombre en el hueco entre pad.c y slib_pause.c, sin parches de SCON4; decomp propio desde el asm de GNT4): HSD_Do_Nothing, fn_80014484, fn_800146CC, fn_80014740 (preparación del modo de juego) y fn_80014488 (5 funciones). En el DOL, su asm original; en el port, C de lo que se alcanza. */
#include "guest/gmem.h"
#include "game/cxx.h"

EXTERN_C_BEGIN
EXTERN_C_END

#if defined(__MWERKS__)
void GLIB_DPrintf();
void SLIB_M_Free__FUlPv();
void css_init();
void fn_80014284();
void fn_800436D0();
void fn_80043F20();
void fn_80045344();
void fn_8004661C();
void fn_80046DC8();
void fn_8004CFAC();
void fn_800CEDE0();
void fn_800CEE08();
extern u8 jumptable_80206308[];
extern u8 lbl_80222BA8[];
extern u8 lbl_80222FB0[];
extern u8 lbl_802231E8[];
extern u8 lbl_802233A8[];
extern const u8 lbl_80277E20[7];
void sound_queue_add();
void training_mode_css_init();
void watch_mode_css_init();
void HSD_Do_Nothing();
void fn_80014484();
void fn_80014488();
void fn_800146CC();
void fn_80014740();

asm void HSD_Do_Nothing() {
    nofralloc
    blr
}

asm void fn_80014484() {
    nofralloc
    blr
}

asm void fn_80014488() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r4, lbl_80222FB0@ha
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    addi r31, r4, lbl_80222FB0@l
    stw r30, 0x8(r1)
    mr r30, r3
    lha r0, 0x4(r31)
    cmpwi r0, 0x0
    bge lbl_800144C4
    li r0, 0x0
    li r3, 0x0
    sth r0, 0x0(r31)
    b lbl_800146B4
lbl_800144C4:
    lha r3, 0x6(r31)
    cmpwi r3, 0x0
    beq lbl_80014504
    subi r4, r3, 0x1
    lha r3, 0x2(r31)
    extsh. r0, r4
    sth r4, 0x6(r31)
    sth r3, 0x0(r31)
    bne lbl_800144F4
    li r0, 0x0
    sth r0, 0x0(r31)
    sth r0, 0x2(r31)
lbl_800144F4:
    lis r3, lbl_80222FB0@ha
    addi r3, r3, lbl_80222FB0@l
    lha r3, 0x0(r3)
    b lbl_800146B4
lbl_80014504:
    lis r3, lbl_802231E8@ha
    addi r3, r3, lbl_802231E8@l
    lha r0, 0x1a(r3)
    cmpwi r0, 0x0
    bne lbl_80014520
    lha r3, 0x0(r31)
    b lbl_800146B4
lbl_80014520:
    lwz r12, 0x8(r31)
    cmplwi r12, 0x0
    beq lbl_80014540
    mr r4, r30
    lwz r3, 0x10(r31)
    mtctr r12
    bctrl
    b lbl_800146B4
lbl_80014540:
    lha r3, 0x2(r31)
    extsh. r0, r3
    bne lbl_800145B0
    lwz r0, 0x28(r30)
    rlwinm. r0, r0, 0, 19, 19
    beq lbl_80014598
    li r3, 0x300
    li r4, 0x5
    li r5, 0x7f00
    li r6, 0x0
    li r7, 0x0
    bl sound_queue_add
    li r3, 0xf
    li r0, 0x0
    sth r3, 0x2(r31)
    sth r0, 0x4(r31)
    bl fn_800CEE08
    li r3, 0x1
    bl fn_80014284
    lis r4, lbl_80222FB0@ha
    addi r4, r4, lbl_80222FB0@l
    stw r3, 0x14(r4)
lbl_80014598:
    lha r4, 0x2(r31)
    lis r3, lbl_80222FB0@ha
    lha r0, 0x4(r31)
    xor r0, r4, r0
    sth r0, lbl_80222FB0@l(r3)
    b lbl_800146A8
lbl_800145B0:
    extsh. r0, r3
    ble lbl_8001468C
    li r0, 0x0
    sth r0, 0x4(r31)
    lwz r0, 0x24(r30)
    rlwinm. r0, r0, 0, 25, 26
    bne lbl_800145D8
    la r3, lbl_80277E20(r2)
    crclr 6
    bl GLIB_DPrintf
lbl_800145D8:
    lwz r0, 0x28(r30)
    rlwinm. r0, r0, 0, 19, 19
    beq lbl_80014660
    lis r3, lbl_80222FB0@ha
    addi r3, r3, lbl_80222FB0@l
    lwz r3, 0x14(r3)
    bl fn_80014284
    lwz r0, 0x24(r30)
    rlwinm. r0, r0, 0, 27, 27
    beq lbl_80014624
    li r3, 0x300
    li r4, 0x6
    li r5, 0x7f00
    li r6, 0x0
    li r7, 0x0
    bl sound_queue_add
    bl fn_800CEDE0
    li r3, -0x1
    b lbl_800146B4
lbl_80014624:
    li r3, 0x300
    li r4, 0x6
    li r5, 0x7f00
    li r6, 0x0
    li r7, 0x0
    bl sound_queue_add
    li r5, -0x4
    li r4, 0x0
    lis r3, lbl_80222FB0@ha
    li r0, 0xf
    sth r5, 0x2(r31)
    sth r4, 0x4(r31)
    sth r0, lbl_80222FB0@l(r3)
    bl fn_800CEDE0
    b lbl_800146A8
lbl_80014660:
    lwz r0, 0x20(r30)
    rlwinm. r0, r0, 0, 27, 27
    beq lbl_80014674
    li r0, 0xf
    sth r0, 0x4(r31)
lbl_80014674:
    lha r4, 0x2(r31)
    lis r3, lbl_80222FB0@ha
    lha r0, 0x4(r31)
    xor r0, r4, r0
    sth r0, lbl_80222FB0@l(r3)
    b lbl_800146A8
lbl_8001468C:
    extsh. r0, r3
    bge lbl_8001469C
    addi r0, r3, 0x1
    sth r0, 0x2(r31)
lbl_8001469C:
    lis r3, lbl_80222FB0@ha
    li r0, 0xf
    sth r0, lbl_80222FB0@l(r3)
lbl_800146A8:
    lis r3, lbl_80222FB0@ha
    addi r3, r3, lbl_80222FB0@l
    lha r3, 0x0(r3)
lbl_800146B4:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800146CC() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r3, lbl_80222FB0@ha
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    stw r30, 0x8(r1)
    addi r30, r3, lbl_80222FB0@l
    lwz r4, 0x10(r30)
    cmplwi r4, 0x0
    beq lbl_80014700
    lis r3, lbl_80222BA8@ha
    addi r3, r3, lbl_80222BA8@l
    bl SLIB_M_Free__FUlPv
lbl_80014700:
    lis r3, lbl_80222FB0@ha
    addi r31, r3, lbl_80222FB0@l
    lwz r0, 0xc(r31)
    cmpwi r0, 0x3
    beq lbl_80014718
    b lbl_8001471C
lbl_80014718:
    bl fn_80045344
lbl_8001471C:
    li r0, 0x0
    stw r0, 0x10(r30)
    stw r0, 0xc(r31)
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_80014740() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r4, lbl_80222FB0@ha
    cmpwi r3, 0x0
    stw r0, 0x14(r1)
    li r0, 0x0
    sthu r0, lbl_80222FB0@l(r4)
    sth r0, 0x2(r4)
    sth r0, 0x4(r4)
    stw r0, 0x8(r4)
    stw r0, 0x10(r4)
    sth r0, 0x6(r4)
    stw r3, 0xc(r4)
    bge lbl_80014780
    li r0, -0x1
    sth r0, 0x4(r4)
lbl_80014780:
    cmplwi r3, 0x8
    bgt lbl_800147EC
    lis r4, jumptable_80206308@ha
    slwi r0, r3, 2
    addi r3, r4, jumptable_80206308@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    lis r3, lbl_802233A8@ha
    lha r0, lbl_802233A8@l(r3)
    cmpwi r0, 0x0
    beq lbl_800147EC
    bl fn_8004CFAC
    b lbl_800147EC
    bl css_init
    b lbl_800147EC
    bl training_mode_css_init
    b lbl_800147EC
    bl watch_mode_css_init
    b lbl_800147EC
    bl fn_8004661C
    b lbl_800147EC
    bl fn_80046DC8
    b lbl_800147EC
    bl fn_80043F20
    b lbl_800147EC
    bl fn_800436D0
lbl_800147EC:
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

#else
/* RKO (08/10/26 14:13) — T5.54: C del port. lbl_80222FB0 (SlibPause, 0x18 B) es también el estado de la pausa del
 * modo de juego: +0x0 valor del frame, +0x2 paso, +0x4 bloqueo, +0x6 frames de SLIB_SetPause, +0x8 manejador propio
 * del modo (dirección de consola; lo instalan fn_800436D0/fn_80043F20), +0xC modo (fn_80014740), +0x10 su bloque de
 * trabajo (F_LoadMalloc) y +0x14 la configuración de mando guardada al pausar (fn_80014284). */
#include "game/game.h"
#include "game/sdk.h"
#include "game/slib.h"

#define SP_U32(o) (((gu32*)((u8*)&lbl_80222FB0 + (o)))->v)
#define SP_S32(o) (((gs32*)((u8*)&lbl_80222FB0 + (o)))->v)
#define PAD_U32(p, o) (((gu32*)((p) + (o)))->v)

extern const u8 lbl_80277E20[7];    /* "PAUSE\n" */
void GLIB_DPrintf(const char* fmt, ...);
s32 sound_queue_add(s32 id, s32 snd, s32 vol, s32 delay, s32 extra);
s32 fn_80014284(int x);
s32 fn_800CEE08(void);
s32 fn_800CEDE0(void);
void fn_80045344(void);
void fn_8004CFAC(void);
void css_init(void);
void training_mode_css_init(void);
void watch_mode_css_init(void);
void fn_8004661C(void);
void fn_80046DC8(void);
s32 fn_80043F20(void);
s32 fn_800436D0(void);

void HSD_Do_Nothing(void) {
}

void fn_80014484(void) {
}

/* Pausa del modo de juego, una vez por frame con el mando combinado (x = dirección de consola del estado del mando:
 * +0x20/+0x24/+0x28 son palabras de botones; 0x1000 de +0x28 = START). Devuelve el valor de pausa del frame, -1 si se
 * sale de la partida desde la pausa (START con el bit 0x10 de +0x24), o lo que devuelva el manejador propio del modo.
 * Firma con int como la de seq4.c (SEQ_CmdPAUSE/02): solo se leen 32 bits, así que vale también para chr_obj.c, que
 * pasa un puntero. */
s32 fn_80014488(int x) {
    u8* pad;
    SlibPause* p = &lbl_80222FB0;
    s16 step;

    if (p->lock < 0) {
        p->value = 0;
        return 0;
    }
    if (p->count != 0) {
        s16 n = p->count - 1;

        p->count = n;
        p->value = p->step;
        if (n == 0) {
            p->value = 0;
            p->step = 0;
        }
        return lbl_80222FB0.value;
    }
    if (((gs16*)(lbl_802231E8 + 0x1A))->v == 0) return p->value;
    if (SP_U32(0x8) != 0) {
        return GFNCALL(s32 (*)(void*, int), SP_U32(0x8))(DP(void, SP_U32(0x10)), x);
    }
    pad = DP(u8, (u32)x);
    step = p->step;
    if (step == 0) {
        /* sin pausa: START la abre (paso 15) y pone la configuración de mando 1, guardando la anterior */
        if (PAD_U32(pad, 0x28) & 0x1000) {
            sound_queue_add(0x300, 5, 0x7F00, 0, 0);
            p->step = 0xF;
            p->lock = 0;
            fn_800CEE08();
            SP_S32(0x14) = fn_80014284(1);
        }
        lbl_80222FB0.value = p->step ^ p->lock;
    } else if (step > 0) {
        /* en pausa: START la cierra (paso -4, 4 frames de vuelta) o sale de la partida con el bit 0x10 de +0x24 */
        p->lock = 0;
        if ((PAD_U32(pad, 0x24) & 0x60) == 0) GLIB_DPrintf((const char*)lbl_80277E20);
        if (PAD_U32(pad, 0x28) & 0x1000) {
            fn_80014284(SP_S32(0x14));
            if (PAD_U32(pad, 0x24) & 0x10) {
                sound_queue_add(0x300, 6, 0x7F00, 0, 0);
                fn_800CEDE0();
                return -1;
            }
            sound_queue_add(0x300, 6, 0x7F00, 0, 0);
            p->step = -4;
            p->lock = 0;
            lbl_80222FB0.value = 0xF;
            fn_800CEDE0();
        } else {
            if (PAD_U32(pad, 0x20) & 0x10) p->lock = 0xF;
            lbl_80222FB0.value = p->step ^ p->lock;
        }
    } else {
        /* saliendo de la pausa: el paso negativo vuelve a 0 de uno en uno */
        if (step < 0) p->step = step + 1;
        lbl_80222FB0.value = 0xF;
    }
    return lbl_80222FB0.value;
}

/* fin del modo: libera el bloque de trabajo (y en el modo 3, fn_80045344, vacía) */
void fn_800146CC(void) {
    if (SP_U32(0x10) != 0) SLIB_M_Free(GADDR(lbl_80222BA8), DP(void, SP_U32(0x10)));
    if (SP_S32(0xC) == 3) fn_80045344();
    SP_U32(0x10) = 0;
    SP_S32(0xC) = 0;
}

/* preparar la pausa y el menú del modo de juego (mode < 0: pausa bloqueada) */
void fn_80014740(int mode) {
    lbl_80222FB0.value = 0;
    lbl_80222FB0.step = 0;
    lbl_80222FB0.lock = 0;
    SP_U32(0x8) = 0;
    SP_U32(0x10) = 0;
    lbl_80222FB0.count = 0;
    SP_S32(0xC) = mode;
    if (mode < 0) lbl_80222FB0.lock = -1;
    switch (mode) {
    case 0:
        break;
    case 1:
        if (lbl_802233A8.unk0 != 0) fn_8004CFAC();
        break;
    case 2:
        css_init();
        break;
    case 3:
        training_mode_css_init();
        break;
    case 4:
        watch_mode_css_init();
        break;
    case 5:
        fn_8004661C();
        break;
    case 6:
        fn_80046DC8();
        break;
    case 7:
        fn_80043F20();
        break;
    case 8:
        fn_800436D0();
        break;
    }
}
#endif
