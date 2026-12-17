/* RKO (27/09/26 15:29) — T5.38: trozo sin nombre (0x8000ED24-0x8000F068, G4NJDA; entre slib_res.c y slib_file.c): modos de fichero no soportados, mensaje de sistema y modo de SLIB (fn_8000EF78). En el DOL, su asm original; en el port, C. */
#include "guest/gmem.h"
#include "game/cxx.h"

EXTERN_C_BEGIN
EXTERN_C_END

#if defined(__MWERKS__)
void HSD_VISetBlack();
void fn_80080740();
void fn_80082674();
void fn_80082EDC();
void fn_800878C4();
void fn_801D8E20();
extern u8 jumptable_80206290[];
extern u8 lbl_802060F8[];
extern u8 lbl_802061B8[];
extern u8 lbl_8022342C[];
void set_text();
void set_text_color();
void set_text_position();
void set_text_properties();
void set_text_size();
void SLIB_UnsupportedFileMode();
void SLIB_UnsupportedFileMode_2();
void SLIB_UnsupportedFileMode_3();
void fn_8000ED3C();
void fn_8000ED40();
void display_system_message();
void fn_8000EF24();
void fn_8000EF48();
void fn_8000EF78();

asm void SLIB_UnsupportedFileMode() {
    nofralloc
    li r3, 0x0
    blr
}

asm void SLIB_UnsupportedFileMode_2() {
    nofralloc
    li r3, 0x0
    blr
}

asm void SLIB_UnsupportedFileMode_3() {
    nofralloc
    li r3, 0x0
    blr
}

asm void fn_8000ED3C() {
    nofralloc
    blr
}

asm void fn_8000ED40() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    li r3, 0x80
    stw r0, 0x14(r1)
    bl set_text_properties
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void display_system_message() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r4
    stw r30, 0x8(r1)
    mr r30, r3
    li r3, 0x1
    bl fn_800878C4
    cmpwi r31, 0x1
    beq lbl_8000EDC0
    bge lbl_8000EDC0
    cmpwi r31, 0x0
    bge lbl_8000EDA0
    b lbl_8000EDC0
lbl_8000EDA0:
    li r3, 0x0
    li r4, 0x0
    li r5, 0x0
    li r6, 0xff
    li r7, 0x280
    li r8, 0x1e0
    li r9, 0x0
    bl fn_80082674
lbl_8000EDC0:
    li r3, 0x10
    li r4, 0x96
    bl set_text_position
    li r3, -0x1
    bl set_text_color
    li r3, 0x13
    bl set_text_properties
    lis r3, lbl_8022342C@ha
    addi r3, r3, lbl_8022342C@l
    lwz r0, 0xc64(r3)
    cmpwi r0, 0x0
    bne lbl_8000EE78
    li r3, 0x18
    li r4, 0x18
    bl set_text_size
    mulli r31, r30, 0x18
    lis r3, lbl_802061B8@ha
    addi r3, r3, lbl_802061B8@l
    lwzx r3, r3, r31
    bl set_text
    lis r3, lbl_802061B8@ha
    addi r0, r3, lbl_802061B8@l
    add r3, r0, r31
    lwz r3, 0x4(r3)
    bl set_text
    lis r3, lbl_802061B8@ha
    addi r0, r3, lbl_802061B8@l
    add r3, r0, r31
    lwz r3, 0x8(r3)
    bl set_text
    lis r3, lbl_802061B8@ha
    addi r0, r3, lbl_802061B8@l
    add r3, r0, r31
    lwz r3, 0xc(r3)
    bl set_text
    lis r3, lbl_802061B8@ha
    addi r0, r3, lbl_802061B8@l
    add r3, r0, r31
    lwz r3, 0x10(r3)
    bl set_text
    lis r3, lbl_802061B8@ha
    addi r0, r3, lbl_802061B8@l
    add r3, r0, r31
    lwz r3, 0x14(r3)
    bl set_text
    b lbl_8000EEFC
lbl_8000EE78:
    li r3, 0x18
    li r4, 0x18
    bl set_text_size
    mulli r31, r30, 0x18
    lis r3, lbl_802060F8@ha
    addi r3, r3, lbl_802060F8@l
    lwzx r3, r3, r31
    bl set_text
    lis r3, lbl_802060F8@ha
    addi r0, r3, lbl_802060F8@l
    add r3, r0, r31
    lwz r3, 0x4(r3)
    bl set_text
    lis r3, lbl_802060F8@ha
    addi r0, r3, lbl_802060F8@l
    add r3, r0, r31
    lwz r3, 0x8(r3)
    bl set_text
    lis r3, lbl_802060F8@ha
    addi r0, r3, lbl_802060F8@l
    add r3, r0, r31
    lwz r3, 0xc(r3)
    bl set_text
    lis r3, lbl_802060F8@ha
    addi r0, r3, lbl_802060F8@l
    add r3, r0, r31
    lwz r3, 0x10(r3)
    bl set_text
    lis r3, lbl_802060F8@ha
    addi r0, r3, lbl_802060F8@l
    add r3, r0, r31
    lwz r3, 0x14(r3)
    bl set_text
lbl_8000EEFC:
    li r3, -0x4
    bl fn_80082EDC
    li r3, -0x31
    bl fn_80082EDC
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_8000EF24() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    li r3, 0x0
    stw r0, 0x14(r1)
    bl HSD_VISetBlack
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_8000EF48() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r3, 0x1
    stw r0, 0x14(r1)
    subi r3, r3, 0x5000
    bl fn_801D8E20
    li r4, 0x2
    bl fn_80080740
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_8000EF78() {
    nofralloc
    lis r4, lbl_8022342C@ha
    addi r0, r3, 0x1
    addi r5, r4, lbl_8022342C@l
    li r3, -0xc2
    lwz r4, 0xc74(r5)
    cmplwi r0, 0xc
    and r4, r4, r3
    stw r4, 0xc74(r5)
    bgt lbl_8000F05C
    lis r3, jumptable_80206290@ha
    slwi r0, r0, 2
    addi r3, r3, jumptable_80206290@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    ori r0, r4, 0x40
    stw r0, 0xc74(r5)
    b lbl_8000F05C
    ori r0, r4, 0x80
    stw r0, 0xc74(r5)
    rlwinm r0, r0, 0, 30, 28
    stw r0, 0xc74(r5)
    b lbl_8000F05C
    ori r0, r4, 0x1
    li r3, 0x0
    stw r0, 0xc74(r5)
    rlwinm r0, r0, 0, 30, 28
    stw r3, 0xc6c(r5)
    stw r0, 0xc74(r5)
    b lbl_8000F05C
    ori r0, r4, 0x1
    li r3, 0x1
    stw r0, 0xc74(r5)
    rlwinm r0, r0, 0, 30, 28
    stw r3, 0xc6c(r5)
    stw r0, 0xc74(r5)
    b lbl_8000F05C
    ori r0, r4, 0x1
    li r3, 0x2
    stw r0, 0xc74(r5)
    rlwinm r0, r0, 0, 30, 28
    stw r3, 0xc6c(r5)
    stw r0, 0xc74(r5)
    b lbl_8000F05C
    ori r0, r4, 0x1
    li r3, 0x3
    stw r0, 0xc74(r5)
    rlwinm r0, r0, 0, 30, 28
    stw r3, 0xc6c(r5)
    stw r0, 0xc74(r5)
    b lbl_8000F05C
    ori r0, r4, 0x3
    li r3, 0x4
    stw r0, 0xc74(r5)
    ori r0, r0, 0x4
    stw r3, 0xc6c(r5)
    stw r0, 0xc74(r5)
lbl_8000F05C:
    lwz r0, 0xc74(r5)
    clrlwi r3, r0, 31
    blr
}

#else
/* RKO (27/09/26 15:31) — T5.38: C del port (display_system_message dibuja con GX: sin portar). */
#include "game/game.h"
#include "game/sdk.h"
#include "game/slib.h"

void set_text_properties(s32 x);
/* RKO (10/10/26 08:16) — T5.58: fn_80080740 es el dibujo del GObj de texto (gobj, pase); el asm de fn_8000EF48 le pasa
 * en r3 el GObj que devuelve fn_801D8E20 y 2 en r4. El port pasaba (2) como GObj (tools/protoxtu.py). */
void* fn_801D8E20(u16 classifier);
void fn_80080740(void* gobj, int pass);
#define GS_U32(o) (((gu32*)((u8*)&lbl_8022342C + (o)))->v)

u32 SLIB_UnsupportedFileMode(char* path) { (void)path; return 0; }
s32 SLIB_UnsupportedFileMode_2(char* path) { (void)path; return 0; }
u32 SLIB_UnsupportedFileMode_3(char* path, void* buf) { (void)path; (void)buf; return 0; }
void fn_8000ED3C(void) {}
void fn_8000ED40(void) { set_text_properties(0x80); }
void fn_8000EF24(void) { HSD_VISetBlack(0); }

void fn_8000EF48(void) {
    fn_80080740(fn_801D8E20(0xB000), 2);
}

/* modo de SLIB (+0xC74: 1 mensaje, 2 grave, 4 error, 0x40/0x80 avisos; +0xC6C: tipo de mensaje); devuelve si hay mensaje */
s32 fn_8000EF78(s32 mode) {
    u32 f = GS_U32(0xC74) & ~0xC1u;

    GS_U32(0xC74) = f;
    switch (mode) {
    case 1:
        GS_U32(0xC74) = f | 0x40;
        break;
    case 2:
        GS_U32(0xC74) = f | 0x80;
        GS_U32(0xC74) = (f | 0x80) & ~4u;
        break;
    case 5: case 4: case 6: case 11:
        GS_U32(0xC74) = f | 1;
        GS_U32(0xC6C) = mode == 5 ? 0 : mode == 4 ? 1 : mode == 6 ? 2 : 3;
        GS_U32(0xC74) = (f | 1) & ~4u;
        break;
    case -1:
        GS_U32(0xC74) = f | 3;
        GS_U32(0xC6C) = 4;
        GS_U32(0xC74) = f | 3 | 4;
        break;
    }
    return GS_U32(0xC74) & 1;
}

/* RKO (30/10/26 08:23) — T5.79 (P4): display_system_message(msg, x), desde el asm: el velo a 1 (fn_800878C4), con x = 0 un cuadro negro a
 * pantalla completa, y las 6 líneas del mensaje msg (punteros a cadenas de 0x18 B por mensaje: lbl_802061B8 con GameState+0xC64 a
 * 0, si no lbl_802060F8) en (0x10, 0x96), blanco, tamaño 0x18 y propiedades 0x13; al final fn_80082EDC(-4) y (-0x31). Los índices
 * en u32 como el asm (mulli + lwzx). La llaman m_boot.c (5-8, x = 1) y m_frame.c (el mensaje de GameState, x = 0). */
extern u8 lbl_802060F8[];
extern u8 lbl_802061B8[];
void fn_800878C4(s16 f);
void fn_80082674(s32 tex, s32 x, s32 y, u32 rgba, s32 w, s32 h, u32 uv);
void set_text_position(s32 x, s32 y);
void set_text_color(u32 rgba);
void set_text_size(s32 w, s32 h);
void set_text(char* s);
void fn_80082EDC(s32 x);
void display_system_message(int msg, int x);

void display_system_message(int msg, int x) {
    u32 tab;
    u32 o;
    s32 k;

    fn_800878C4(1);
    if (x == 0) fn_80082674(0, 0, 0, 0xFF, 0x280, 0x1E0, 0);
    set_text_position(0x10, 0x96);
    set_text_color(0xFFFFFFFFu);
    set_text_properties(0x13);
    set_text_size(0x18, 0x18);
    tab = GS_U32(0xC64) == 0 ? GADDR(lbl_802061B8) : GADDR(lbl_802060F8);
    o = (u32)msg * 0x18u;
    for (k = 0; k < 6; k++) set_text(DP(char, DP(gu32, tab + o + (u32)k * 4u)->v));
    fn_80082EDC(-4);
    fn_80082EDC(-0x31);
}
#endif
