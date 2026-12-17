/* RKO (27/09/26 15:18) — T5.37: trozo de fade.c sin nombre (0x80099430-0x80099BA4, G4NJDA; entre seq_req.c y el siguiente trozo de fade.c): fundidos de fondo (tarea fade_background_task: por bit de +0, fundido a blanco/negro, barrido, zoom…; cada uno cuenta frames y se apaga al acabar). En el DOL, su asm original; en el port, C. */
#include "guest/gmem.h"
#include "game/cxx.h"

EXTERN_C_BEGIN
EXTERN_C_END

#if defined(__MWERKS__)
void HSD_JObjWalkTree();
void fn_800849C0();
void fn_80084A7C();
void fn_80084AB0();
void fn_80084BB4();
void fn_80084BE4();
void fn_80084C0C();
void fn_80084C84();
void get_texture_by_id();
void init_tpl2();
extern u8 lbl_80222FB0[];
extern u8 lbl_802771A0[4];
extern u8 lbl_802771A4[4];
extern u8 lbl_802771A8[8];
extern u8 lbl_802771B0[8];
extern const gf32 lbl_802793F8;
extern const gf32 lbl_802793FC;
extern const gf32 lbl_80279400;
extern const gf32 lbl_80279404;
extern const gf32 lbl_80279408;
extern const gf32 lbl_8027940C;
extern const gf32 lbl_80279410;
extern const gf64 lbl_80279418;
void set_DAT_80277148();
void set_alpha();
void set_rgb();
void set_tex_stretch();
void fn_80099430();
void fn_800994B0();
void fn_800994E8();
void fn_80099514();
void fn_80099588();
void fn_800995D8();
void fade_background_task();

asm void fn_80099430() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    stw r30, 0x18(r1)
    mr r30, r5
    stw r29, 0x14(r1)
    mr r29, r4
    srwi r4, r4, 24
    lwz r0, 0x4(r3)
    lwz r31, 0x110(r3)
    add r0, r4, r0
    clrlwi r3, r0, 16
    bl get_texture_by_id
    rlwinm r0, r29, 18, 22, 29
    mr r4, r30
    add r5, r3, r0
    lwz r3, 0x34(r31)
    lwz r31, 0x4(r5)
    bl fn_80099588
    rlwinm r0, r29, 2, 14, 29
    lwz r3, 0x58(r3)
    add r4, r31, r0
    lwz r0, 0x18(r4)
    stw r0, 0x0(r3)
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_800994B0() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r5
    lwz r3, 0x34(r3)
    bl fn_80099588
    lwz r3, 0x58(r3)
    stw r31, 0x0(r3)
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800994E8() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    lwz r3, 0x34(r3)
    bl fn_80099588
    lwz r3, 0x58(r3)
    lwz r0, 0x14(r1)
    lwz r3, 0x0(r3)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_80099514() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    mr r31, r5
    stw r30, 0x18(r1)
    mr r30, r4
    stw r29, 0x14(r1)
    mr r29, r3
    srwi r3, r4, 24
    bl get_texture_by_id
    rlwinm r0, r30, 18, 22, 29
    mr r4, r31
    add r5, r3, r0
    lwz r3, 0x34(r29)
    lwz r31, 0x4(r5)
    bl fn_80099588
    rlwinm r0, r30, 2, 14, 29
    lwz r3, 0x58(r3)
    add r4, r31, r0
    lwz r0, 0x18(r4)
    stw r0, 0x0(r3)
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_80099588() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    cmplwi r3, 0x0
    stw r0, 0x14(r1)
    bne lbl_800995A4
    li r3, 0x0
    b lbl_800995C8
lbl_800995A4:
    li r0, 0x0
    lis r5, fn_800995D8@ha
    stw r4, lbl_802771A4(r13)
    addi r4, r5, fn_800995D8@l
    li r5, 0x0
    stw r0, lbl_802771A8(r13)
    stw r0, lbl_802771A0(r13)
    bl HSD_JObjWalkTree
    lwz r3, lbl_802771A0(r13)
lbl_800995C8:
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800995D8() {
    nofralloc
    lwz r0, 0x14(r3)
    andi. r0, r0, 0x4020
    cntlzw r0, r0
    srwi. r0, r0, 5
    beqlr
    lwz r0, 0x18(r3)
    cmplwi r0, 0x0
    beqlr
    lwz r4, lbl_802771A4(r13)
    mr r5, r0
    b lbl_80099650
lbl_80099604:
    lwz r3, 0x8(r5)
    cmplwi r3, 0x0
    beq lbl_8009964C
    lwz r0, 0x8(r3)
    cmplwi r0, 0x0
    beq lbl_8009964C
    mr r6, r0
    b lbl_80099644
lbl_80099624:
    lwz r0, lbl_802771A8(r13)
    cmpw r0, r4
    bne lbl_80099634
    stw r6, lbl_802771A0(r13)
lbl_80099634:
    lwz r3, lbl_802771A8(r13)
    addi r0, r3, 0x1
    stw r0, lbl_802771A8(r13)
    lwz r6, 0x8(r6)
lbl_80099644:
    cmplwi r6, 0x0
    bne lbl_80099624
lbl_8009964C:
    lwz r5, 0x4(r5)
lbl_80099650:
    cmplwi r5, 0x0
    bne lbl_80099604
    blr
}

asm void fade_background_task() {
    nofralloc
    stwu r1, -0x60(r1)
    mflr r0
    stw r0, 0x64(r1)
    stfd f31, 0x50(r1)
    psq_st f31, 0x58(r1), 0, 0
    stfd f30, 0x40(r1)
    psq_st f30, 0x48(r1), 0, 0
    stw r31, 0x3c(r1)
    stw r30, 0x38(r1)
    cmpwi r4, 0x0
    mr r30, r3
    beq lbl_80099694
    li r3, 0x0
    b lbl_80099B7C
lbl_80099694:
    li r31, 0x0
lbl_80099698:
    lwz r3, 0x0(r30)
    sraw r0, r3, r31
    clrlwi. r0, r0, 31
    beq lbl_80099B6C
    cmpwi r31, 0x4
    beq lbl_80099B64
    bge lbl_800996CC
    cmpwi r31, 0x2
    beq lbl_80099B4C
    bge lbl_80099B58
    cmpwi r31, 0x1
    bge lbl_800996D8
    b lbl_80099B6C
lbl_800996CC:
    cmpwi r31, 0x6
    beq lbl_8009987C
    b lbl_80099B6C
lbl_800996D8:
    lwz r3, lbl_802771B0(r13)
    lwz r0, 0xc(r3)
    cmpwi r0, 0x1
    beq lbl_800997DC
    bge lbl_80099B6C
    cmpwi r0, 0x0
    bge lbl_800996F8
    b lbl_80099B6C
lbl_800996F8:
    lwz r4, 0x20(r30)
    lwz r0, 0x24(r30)
    cmpw r4, r0
    beq lbl_80099724
    lis r3, lbl_80222FB0@ha
    lha r0, lbl_80222FB0@l(r3)
    cmpwi r0, 0x0
    bne lbl_8009973C
    addi r0, r4, 0x1
    stw r0, 0x20(r30)
    b lbl_8009973C
lbl_80099724:
    li r3, 0x0
    bl set_DAT_80277148
    lwz r0, 0x0(r30)
    rlwinm r0, r0, 0, 31, 29
    stw r0, 0x0(r30)
    b lbl_80099B6C
lbl_8009973C:
    lwz r7, 0x10(r30)
    lis r0, 0x4330
    lwz r4, 0x14(r30)
    li r3, 0x0
    lwz r6, 0x20(r30)
    subf r4, r7, r4
    lwz r5, 0x24(r30)
    mullw r6, r6, r4
    stw r0, 0x8(r1)
    lfd f1, lbl_80279418(r2)
    lwz r4, 0x30(r30)
    divw r0, r6, r5
    add r0, r7, r0
    xoris r0, r0, 0x8000
    stw r0, 0xc(r1)
    lfd f0, 0x8(r1)
    fsubs f31, f0, f1
    bl init_tpl2
    li r3, 0x140
    li r4, 0xf0
    bl fn_80084BB4
    li r3, 0x280
    li r4, 0x1e0
    bl set_tex_stretch
    lfs f0, lbl_802793FC(r2)
    lfs f1, lbl_802793F8(r2)
    fmuls f0, f31, f0
    fmuls f0, f1, f0
    fctiwz f0, f0
    stfd f0, 0x10(r1)
    lwz r3, 0x14(r1)
    bl set_alpha
    li r3, 0x20
    bl fn_80084BE4
    li r3, 0xff
    li r4, 0xff
    li r5, 0xff
    bl set_rgb
    bl fn_800849C0
    b lbl_80099B6C
lbl_800997DC:
    lwz r7, 0x10(r30)
    lis r0, 0x4330
    lwz r4, 0x14(r30)
    li r3, 0x0
    lwz r6, 0x20(r30)
    subf r4, r7, r4
    lwz r5, 0x24(r30)
    mullw r6, r6, r4
    stw r0, 0x10(r1)
    lfd f1, lbl_80279418(r2)
    lwz r4, 0x30(r30)
    divw r0, r6, r5
    add r0, r7, r0
    xoris r0, r0, 0x8000
    stw r0, 0x14(r1)
    lfd f0, 0x10(r1)
    fsubs f31, f0, f1
    bl init_tpl2
    li r3, 0x140
    li r4, 0xf0
    bl fn_80084BB4
    li r3, 0x280
    li r4, 0x1e0
    bl set_tex_stretch
    lfs f0, lbl_802793FC(r2)
    lfs f1, lbl_802793F8(r2)
    fmuls f0, f31, f0
    fmuls f0, f1, f0
    fctiwz f0, f0
    stfd f0, 0x8(r1)
    lwz r3, 0xc(r1)
    bl set_alpha
    li r3, 0x20
    bl fn_80084BE4
    li r3, 0xff
    li r4, 0xff
    li r5, 0xff
    bl set_rgb
    bl fn_800849C0
    b lbl_80099B6C
lbl_8009987C:
    lwz r0, 0x4(r30)
    cmpwi r0, 0x1
    beq lbl_80099B6C
    bge lbl_80099898
    cmpwi r0, 0x0
    bge lbl_800998A4
    b lbl_80099B6C
lbl_80099898:
    cmpwi r0, 0x3
    bge lbl_80099B6C
    b lbl_80099A70
lbl_800998A4:
    lwz r8, 0x18(r30)
    lis r5, 0x4330
    lwz r7, 0x1c(r30)
    li r3, 0xc8
    xoris r4, r8, 0x8000
    stw r5, 0x8(r1)
    xoris r0, r7, 0x8000
    lfd f5, lbl_80279418(r2)
    stw r4, 0xc(r1)
    lfs f2, lbl_80279408(r2)
    lfd f0, 0x8(r1)
    stw r0, 0x1c(r1)
    fsubs f1, f0, f5
    lwz r6, 0x10(r30)
    stw r5, 0x18(r1)
    lwz r0, 0x14(r30)
    lfd f0, 0x18(r1)
    fmuls f1, f2, f1
    subf r0, r6, r0
    lfs f2, lbl_80279404(r2)
    fsubs f0, f0, f5
    mullw r0, r8, r0
    lfs f3, lbl_80279400(r2)
    stw r5, 0x10(r1)
    fdivs f0, f1, f0
    lfs f1, lbl_802793FC(r2)
    lfs f4, lbl_802793F8(r2)
    divw r0, r0, r7
    lwz r4, 0x30(r30)
    fadds f0, f2, f0
    fdivs f0, f0, f3
    add r0, r6, r0
    xoris r0, r0, 0x8000
    stw r0, 0x14(r1)
    lfd f2, 0x10(r1)
    fsubs f2, f2, f5
    fmuls f30, f3, f0
    fmuls f0, f2, f1
    fmuls f31, f4, f0
    bl init_tpl2
    li r3, 0x0
    li r4, 0x0
    li r5, 0x0
    bl fn_80084C84
    li r3, 0x26
    bl fn_80084C0C
    li r3, 0x140
    li r4, 0xf0
    bl fn_80084BB4
    lfs f1, lbl_8027940C(r2)
    bl fn_80084A7C
    fmr f1, f30
    bl fn_80084AB0
    li r3, 0xff
    li r4, 0xff
    li r5, 0xff
    bl set_rgb
    fctiwz f0, f31
    stfd f0, 0x20(r1)
    lwz r3, 0x24(r1)
    bl set_alpha
    bl fn_800849C0
    lwz r4, 0x30(r30)
    li r3, 0xc8
    bl init_tpl2
    li r3, 0x0
    li r4, 0x0
    li r5, 0x0
    bl fn_80084C84
    li r3, 0x26
    bl fn_80084C0C
    li r3, 0x140
    li r4, 0xf0
    bl fn_80084BB4
    lfs f1, lbl_80279410(r2)
    bl fn_80084A7C
    fmr f1, f30
    bl fn_80084AB0
    li r3, 0xff
    li r4, 0xff
    li r5, 0xff
    bl set_rgb
    fctiwz f0, f31
    stfd f0, 0x28(r1)
    lwz r3, 0x2c(r1)
    bl set_alpha
    bl fn_800849C0
    lis r3, lbl_80222FB0@ha
    lha r0, lbl_80222FB0@l(r3)
    cmpwi r0, 0x0
    bne lbl_80099A1C
    lwz r3, 0x18(r30)
    addi r0, r3, 0x1
    stw r0, 0x18(r30)
lbl_80099A1C:
    lwz r3, 0x18(r30)
    lwz r0, 0x1c(r30)
    cmpw r3, r0
    blt lbl_80099B6C
    lwz r5, 0x10(r30)
    lis r4, 0x4330
    lwz r3, 0x14(r30)
    li r0, 0x2
    xoris r5, r5, 0x8000
    stw r4, 0x28(r1)
    lfd f1, lbl_80279418(r2)
    stw r5, 0x2c(r1)
    lfd f0, 0x28(r1)
    stw r3, 0x10(r30)
    fsubs f0, f0, f1
    fctiwz f0, f0
    stfd f0, 0x20(r1)
    lwz r3, 0x24(r1)
    stw r3, 0x14(r30)
    stw r0, 0x4(r30)
    b lbl_80099B6C
lbl_80099A70:
    lwz r7, 0x10(r30)
    lis r0, 0x4330
    lwz r4, 0x14(r30)
    lis r3, 0x1
    lwz r6, 0x20(r30)
    subi r3, r3, 0x1
    subf r4, r7, r4
    lwz r5, 0x24(r30)
    mullw r6, r6, r4
    stw r0, 0x28(r1)
    lfd f1, lbl_80279418(r2)
    lwz r4, 0x30(r30)
    divw r0, r6, r5
    add r0, r7, r0
    xoris r0, r0, 0x8000
    stw r0, 0x2c(r1)
    lfd f0, 0x28(r1)
    fsubs f31, f0, f1
    bl init_tpl2
    li r3, 0x26
    bl fn_80084C0C
    li r3, 0x140
    li r4, 0xf0
    bl fn_80084BB4
    li r3, 0x280
    li r4, 0x1e0
    bl set_tex_stretch
    li r3, 0xff
    li r4, 0xff
    li r5, 0xff
    bl set_rgb
    lfs f0, lbl_802793FC(r2)
    lfs f1, lbl_802793F8(r2)
    fmuls f0, f31, f0
    fmuls f0, f1, f0
    fctiwz f0, f0
    stfd f0, 0x20(r1)
    lwz r3, 0x24(r1)
    bl set_alpha
    bl fn_800849C0
    lis r3, lbl_80222FB0@ha
    lha r0, lbl_80222FB0@l(r3)
    cmpwi r0, 0x0
    bne lbl_80099B2C
    lwz r3, 0x20(r30)
    addi r0, r3, 0x1
    stw r0, 0x20(r30)
lbl_80099B2C:
    lwz r3, 0x20(r30)
    lwz r0, 0x24(r30)
    cmpw r3, r0
    blt lbl_80099B6C
    lwz r0, 0x0(r30)
    rlwinm r0, r0, 0, 26, 24
    stw r0, 0x0(r30)
    b lbl_80099B6C
lbl_80099B4C:
    rlwinm r0, r3, 0, 30, 28
    stw r0, 0x0(r30)
    b lbl_80099B6C
lbl_80099B58:
    rlwinm r0, r3, 0, 29, 27
    stw r0, 0x0(r30)
    b lbl_80099B6C
lbl_80099B64:
    rlwinm r0, r3, 0, 27, 25
    stw r0, 0x0(r30)
lbl_80099B6C:
    addi r31, r31, 0x1
    cmpwi r31, 0x7
    blt lbl_80099698
    li r3, 0x0
lbl_80099B7C:
    psq_l f31, 0x58(r1), 0, 0
    lfd f31, 0x50(r1)
    psq_l f30, 0x48(r1), 0, 0
    lfd f30, 0x40(r1)
    lwz r31, 0x3c(r1)
    lwz r0, 0x64(r1)
    lwz r30, 0x38(r1)
    mtlr r0
    addi r1, r1, 0x60
    blr
}

#else
/* RKO (27/09/26 15:19) — T5.37: fade_background_task en C para el port, escrito desde su asm. */
#include "game/fade.h"

extern GPTR(Fade) lbl_802771B0;
extern gs16 lbl_80222FB0;           /* pausa del juego */
extern gf32 lbl_802793F8, lbl_802793FC, lbl_80279400, lbl_80279404, lbl_80279408, lbl_8027940C, lbl_80279410;
void set_DAT_80277148(s32 x);
void init_tpl2(s32 a, u8 mode);
void fn_80084C84(s32 a, s32 b, s32 c);
void fn_80084C0C(s32 x);
void fn_80084BB4(s32 x, s32 y);
void set_tex_stretch(s32 w, s32 h);
void fn_80084BE4(s32 x);
void fn_80084A7C(f32 x);
void fn_80084AB0(f32 x);
void set_alpha(s32 a);
void set_rgb(s32 r, s32 g, s32 b);
void fn_800849C0(void);

/* valor interpolado de la ventana 0x10→0x14 en el paso n de d (entero, luego a float) */
static f32 fade_lerp(Fade* f, s32 n, s32 d) { return (f32)(f->unk10 + n * (f->unk14 - f->unk10) / d); }

static s32 fade_alpha(f32 v) { return (s32)(lbl_802793F8.v * (v * lbl_802793FC.v)); }

/* cortinilla a pantalla completa (bit 1): textura 0, blanca, alfa según la ventana */
static void fade_full(Fade* f) {
    f32 v = fade_lerp(f, f->unk20, f->unk24);

    init_tpl2(0, (u8)f->unk30);
    fn_80084BB4(0x140, 0xF0);
    set_tex_stretch(0x280, 0x1E0);
    set_alpha(fade_alpha(v));
    fn_80084BE4(0x20);
    set_rgb(0xFF, 0xFF, 0xFF);
    fn_800849C0();
}

/* cuadro con zoom (bit 6, fase 0): dos pasadas con giros distintos */
static void fade_zoom(f32 scale, s32 alpha, f32 rot, u8 mode) {
    init_tpl2(0xC8, mode);
    fn_80084C84(0, 0, 0);
    fn_80084C0C(0x26);
    fn_80084BB4(0x140, 0xF0);
    fn_80084A7C(rot);
    fn_80084AB0(scale);
    set_rgb(0xFF, 0xFF, 0xFF);
    set_alpha(alpha);
    fn_800849C0();
}

/* tarea de fundidos: por cada bit de flags (0-6) avanza y dibuja su efecto; siempre devuelve 0 */
int fade_background_task(void* data, unsigned int msg) {
    Fade* f = (Fade*)data;
    s32 i;

    if (msg != 0) return 0;
    for (i = 0; i < 7; i++) {
        if (!(((s32)f->flags >> i) & 1)) continue;
        switch (i) {
        case 1:
            switch (GVP(Fade, lbl_802771B0)->unkC) {
            case 0:
                if (f->unk20 == f->unk24) {
                    set_DAT_80277148(0);
                    f->flags &= ~2u;
                    break;
                }
                if (lbl_80222FB0.v == 0) f->unk20++;
                fade_full(f);
                break;
            case 1:
                fade_full(f);
                break;
            }
            break;
        case 2: f->flags &= ~4u; break;
        case 3: f->flags &= ~8u; break;
        case 4: f->flags &= ~0x10u; break;
        case 6:
            if (f->unk4 == 0) {
                f32 t = lbl_80279408.v * (f32)f->unk18 / (f32)f->unk1C;
                f32 scale = lbl_80279400.v * ((lbl_80279404.v + t) / lbl_80279400.v);
                s32 a = (s32)(lbl_802793F8.v * (fade_lerp(f, f->unk18, f->unk1C) * lbl_802793FC.v));

                fade_zoom(scale, a, lbl_8027940C.v, (u8)f->unk30);
                fade_zoom(scale, a, lbl_80279410.v, (u8)f->unk30);
                if (lbl_80222FB0.v == 0) f->unk18++;
                if (f->unk18 >= f->unk1C) {
                    s32 old = f->unk10;

                    f->unk10 = f->unk14;
                    f->unk14 = (s32)(f32)old;
                    f->unk4 = 2;
                }
            } else if (f->unk4 == 2) {
                f32 v = fade_lerp(f, f->unk20, f->unk24);

                init_tpl2(0xFFFF, (u8)f->unk30);
                fn_80084C0C(0x26);
                fn_80084BB4(0x140, 0xF0);
                set_tex_stretch(0x280, 0x1E0);
                set_rgb(0xFF, 0xFF, 0xFF);
                set_alpha(fade_alpha(v));
                fn_800849C0();
                if (lbl_80222FB0.v == 0) f->unk20++;
                if (f->unk20 >= f->unk24) f->flags &= ~0x40u;
            }
            break;
        }
    }
    return 0;
}

/* RKO (14/10/26 19:27) — T5.64 (diagnostico): imágenes de las TObj de un modelo (grupo de la VM de seq5.c: 0x1C, 0x1E,
 * 0x1F), desde el asm. fn_80099588(raíz, n) recorre el árbol de JObj con fn_800995D8 y devuelve la n-ésima TObj (en el
 * orden JObj → DObj → MObj → TObj del recorrido; 0 si no hay tantas o la raíz es NULL). El +0x58 de la TObj apunta a su
 * descriptor de imagen, cuya palabra 0 es la imagen. fn_800994B0/fn_800994E8 tenían 18 llamadas cada una como stub en
 * la ejecución larga (fn_800994E8 devolvía 0 a la VM). Como el asm, no comprueban que la TObj exista. */
extern gu32 lbl_802771A0;              /* TObj encontrada */
extern gu32 lbl_802771A4;              /* índice buscado */
extern gs32 lbl_802771A8;              /* contador del recorrido */
void HSD_JObjWalkTree(void* jobj, void* cb, void* arg);
void* get_texture_by_id(u16 id);
void fn_800995D8(u8* j);
u32 fn_80099588(void* root, s32 n);
void fn_80099430(void* obj, u32 id, s32 n);
void fn_800994B0(void* obj, s32 n, u32 v);
u32 fn_800994E8(void* obj, s32 n);
void fn_80099514(void* obj, u32 id, s32 n);

#define FD32(p, o) (((gu32*)((u8*)(p) + (o)))->v)

/* paso del recorrido: JObj con DObj ((+0x14 & 0x4020) == 0, +0x18), cada DObj (+0x4 siguiente) con MObj (+0x8) y sus
 * TObj (+0x8 de la MObj, +0x8 siguiente); cuenta las TObj y guarda la que tiene el índice buscado (leído una vez) */
void fn_800995D8(u8* j) {
    u32 d, mo, t, n;

    if (FD32(j, 0x14) & 0x4020) return;
    d = FD32(j, 0x18);
    if (d == 0) return;
    n = lbl_802771A4.v;
    for (; d != 0; d = FD32(DP(u8, d), 0x4)) {
        mo = FD32(DP(u8, d), 0x8);
        if (mo == 0) continue;
        t = FD32(DP(u8, mo), 0x8);
        for (; t != 0; t = FD32(DP(u8, t), 0x8)) {
            if ((u32)lbl_802771A8.v == n) lbl_802771A0.v = t;
            lbl_802771A8.v++;
        }
    }
}

u32 fn_80099588(void* root, s32 n) {
    if (root == NULL) return 0;
    lbl_802771A4.v = (u32)n;
    lbl_802771A8.v = 0;
    lbl_802771A0.v = 0;
    HSD_JObjWalkTree(root, GFNP(fn_800995D8), NULL);
    return lbl_802771A0.v;
}

/* imagen sub (16 bits bajos de id) de la entrada img (bits 16-23) de la textura tex + obj+4 (bits 24-31, en u16) en la
 * n-ésima TObj del modelo de obj+0x110 (su +0x34) */
void fn_80099430(void* obj, u32 id, s32 n) {
    u8* o = (u8*)obj;
    u32 mdl = FD32(o, 0x110);
    u8* tex = (u8*)get_texture_by_id((u16)((id >> 24) + FD32(o, 0x4)));
    u32 img = FD32(DP(u8, GADDR(tex) + ((id >> 14) & 0x3FCu)), 0x4);
    u32 t = fn_80099588(DP(void, FD32(DP(u8, mdl), 0x34)), n);

    FD32(DP(u8, FD32(DP(u8, t), 0x58)), 0x0) = FD32(DP(u8, img + ((id << 2) & 0x3FFFCu)), 0x18);
}

/* escribir v como imagen de la n-ésima TObj del modelo de obj (+0x34) */
void fn_800994B0(void* obj, s32 n, u32 v) {
    u32 t = fn_80099588(DP(void, FD32(obj, 0x34)), n);

    FD32(DP(u8, FD32(DP(u8, t), 0x58)), 0x0) = v;
}

/* leer la imagen de la n-ésima TObj del modelo de obj (+0x34) */
u32 fn_800994E8(void* obj, s32 n) {
    u32 t = fn_80099588(DP(void, FD32(obj, 0x34)), n);

    return FD32(DP(u8, FD32(DP(u8, t), 0x58)), 0x0);
}

/* como fn_80099430 sobre el modelo de obj (+0x34) y la textura id >> 24 sin sumar nada */
void fn_80099514(void* obj, u32 id, s32 n) {
    u8* tex = (u8*)get_texture_by_id((u16)(id >> 24));
    u32 img = FD32(DP(u8, GADDR(tex) + ((id >> 14) & 0x3FCu)), 0x4);
    u32 t = fn_80099588(DP(void, FD32(obj, 0x34)), n);

    FD32(DP(u8, FD32(DP(u8, t), 0x58)), 0x0) = FD32(DP(u8, img + ((id << 2) & 0x3FFFCu)), 0x18);
}
#undef FD32
#endif
