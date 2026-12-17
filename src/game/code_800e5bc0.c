/* RKO (01/10/26 08:04) — T5.46: game/code_800e5bc0.c (0x800E5BC0-0x800E6298, G4NJDA; trozo sin nombre en el hueco entre eft_main.c y eft_fam.c): pools de efectos (fn_800E5BC0, fn_800E5BC4, fn_800E5F98, fn_800E6168, fn_800E6198), DoNothingExitLoop/DoNothingEnterLoop y vecinas (12 funciones). En el DOL, su asm original; en el port, C. */
#include "guest/gmem.h"
#include "game/cxx.h"

EXTERN_C_BEGIN
EXTERN_C_END

#if defined(__MWERKS__)
void F_LoadMalloc();
void HSD_CObjEndCurrent();
void HSD_CObjLoadDesc();
void HSD_CObjSetCurrent();
void HSD_StateInvalidate();
void SLIB_M_Free__FUlPv();
void fn_80012CF8();
void fn_80012D60();
void fn_80014FBC();
void fn_80014FE0();
void fn_800E68E4();
void fn_800E69B4();
void fn_80106124();
void fn_80106188();
void fn_801D7D88();
void fn_801D7E68();
void fn_801D86B8();
void fn_801D8E70();
void fn_801D8F38();
void fn_801D91B4();
extern u8 lbl_80212828[];
extern u8 lbl_80222BA8[];
extern u8 lbl_802261D8[];
extern u8 lbl_8024AD70[];
extern u8 lbl_80277328[4];
extern u8 lbl_8027732C[4];
extern u8 lbl_80277330[4];
extern u8 lbl_80277334[4];
extern u8 lbl_80277338[4];
extern u8 lbl_8027733C[4];
extern u8 lbl_80277340[4];
extern u8 lbl_80277344[4];
extern u8 lbl_80277348[4];
extern u8 lbl_8027734C[4];
extern u8 lbl_80277350[4];
extern u8 lbl_80277354[4];
extern u8 lbl_80277358[4];
extern u8 lbl_8027735C[4];
extern u8 lbl_80277360[4];
extern u8 lbl_80277364[4];
extern u8 lbl_80277368[4];
extern u8 lbl_8027736C[4];
extern u8 lbl_80277370[4];
extern u8 lbl_80277374[4];
extern u8 lbl_80277378[4];
extern u8 lbl_8027737C[4];
extern u8 lbl_80277380[4];
extern u8 lbl_80277384[4];
extern u8 lbl_80277388[4];
extern u8 lbl_8027738C[4];
extern u8 lbl_80277830[4];
extern u8 lbl_80277AC3[5];
void memset();
void psPauseFamily();
void fn_800E5BC0();
void fn_800E5BC4();
void fn_800E5D74();
void fn_800E5F98();
void fn_800E6018();
void fn_800E6044();
void fn_800E60A0();
void fn_800E6168();
void fn_800E6198();
void DoNothingExitLoop();
void DoNothingEnterLoop();
void fn_800E61D4();

asm void fn_800E5BC0() {
    nofralloc
    blr
}

asm void fn_800E5BC4() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r3, lbl_80222BA8@ha
    stw r0, 0x14(r1)
    addi r3, r3, lbl_80222BA8@l
    lwz r4, lbl_8027738C(r13)
    bl SLIB_M_Free__FUlPv
    lis r3, lbl_80222BA8@ha
    lwz r4, lbl_80277388(r13)
    addi r3, r3, lbl_80222BA8@l
    bl SLIB_M_Free__FUlPv
    lis r3, lbl_80222BA8@ha
    lwz r4, lbl_80277384(r13)
    addi r3, r3, lbl_80222BA8@l
    bl SLIB_M_Free__FUlPv
    lis r3, lbl_80222BA8@ha
    lwz r4, lbl_80277380(r13)
    addi r3, r3, lbl_80222BA8@l
    bl SLIB_M_Free__FUlPv
    lis r3, lbl_80222BA8@ha
    lwz r4, lbl_8027737C(r13)
    addi r3, r3, lbl_80222BA8@l
    bl SLIB_M_Free__FUlPv
    lis r3, lbl_80222BA8@ha
    lwz r4, lbl_80277378(r13)
    addi r3, r3, lbl_80222BA8@l
    bl SLIB_M_Free__FUlPv
    lis r3, lbl_80222BA8@ha
    lwz r4, lbl_80277374(r13)
    addi r3, r3, lbl_80222BA8@l
    bl SLIB_M_Free__FUlPv
    lis r3, lbl_80222BA8@ha
    lwz r4, lbl_80277370(r13)
    addi r3, r3, lbl_80222BA8@l
    bl SLIB_M_Free__FUlPv
    lis r3, lbl_80222BA8@ha
    lwz r4, lbl_8027736C(r13)
    addi r3, r3, lbl_80222BA8@l
    bl SLIB_M_Free__FUlPv
    lis r3, lbl_80222BA8@ha
    lwz r4, lbl_80277368(r13)
    addi r3, r3, lbl_80222BA8@l
    bl SLIB_M_Free__FUlPv
    lis r3, lbl_80222BA8@ha
    lwz r4, lbl_80277364(r13)
    addi r3, r3, lbl_80222BA8@l
    bl SLIB_M_Free__FUlPv
    lis r3, lbl_80222BA8@ha
    lwz r4, lbl_80277360(r13)
    addi r3, r3, lbl_80222BA8@l
    bl SLIB_M_Free__FUlPv
    lis r3, lbl_80222BA8@ha
    lwz r4, lbl_8027735C(r13)
    addi r3, r3, lbl_80222BA8@l
    bl SLIB_M_Free__FUlPv
    lis r3, lbl_80222BA8@ha
    lwz r4, lbl_80277358(r13)
    addi r3, r3, lbl_80222BA8@l
    bl SLIB_M_Free__FUlPv
    lis r3, lbl_80222BA8@ha
    lwz r4, lbl_80277354(r13)
    addi r3, r3, lbl_80222BA8@l
    bl SLIB_M_Free__FUlPv
    lis r3, lbl_80222BA8@ha
    lwz r4, lbl_8027734C(r13)
    addi r3, r3, lbl_80222BA8@l
    bl SLIB_M_Free__FUlPv
    lis r3, lbl_80222BA8@ha
    lwz r4, lbl_80277350(r13)
    addi r3, r3, lbl_80222BA8@l
    bl SLIB_M_Free__FUlPv
    lis r3, lbl_80222BA8@ha
    lwz r4, lbl_80277348(r13)
    addi r3, r3, lbl_80222BA8@l
    bl SLIB_M_Free__FUlPv
    lis r3, lbl_80222BA8@ha
    lwz r4, lbl_80277344(r13)
    addi r3, r3, lbl_80222BA8@l
    bl SLIB_M_Free__FUlPv
    lis r3, lbl_80222BA8@ha
    lwz r4, lbl_80277340(r13)
    addi r3, r3, lbl_80222BA8@l
    bl SLIB_M_Free__FUlPv
    lis r3, lbl_80222BA8@ha
    lwz r4, lbl_8027733C(r13)
    addi r3, r3, lbl_80222BA8@l
    bl SLIB_M_Free__FUlPv
    lis r3, lbl_80222BA8@ha
    lwz r4, lbl_80277338(r13)
    addi r3, r3, lbl_80222BA8@l
    bl SLIB_M_Free__FUlPv
    lis r3, lbl_80222BA8@ha
    lwz r4, lbl_80277334(r13)
    addi r3, r3, lbl_80222BA8@l
    bl SLIB_M_Free__FUlPv
    lis r3, lbl_80222BA8@ha
    lwz r4, lbl_80277330(r13)
    addi r3, r3, lbl_80222BA8@l
    bl SLIB_M_Free__FUlPv
    lis r3, lbl_80222BA8@ha
    lwz r4, lbl_8027732C(r13)
    addi r3, r3, lbl_80222BA8@l
    bl SLIB_M_Free__FUlPv
    bl fn_80106124
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800E5D74() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r3, lbl_802261D8@ha
    stw r0, 0x14(r1)
    addi r3, r3, lbl_802261D8@l
    stw r31, 0xc(r1)
    li r31, 0x8
    lwz r0, 0x8(r3)
    rlwinm. r0, r0, 0, 1, 1
    beq lbl_800E5E50
    li r0, 0x2
    li r4, 0x0
    mtctr r0
lbl_800E5DA8:
    lwz r0, 0x1e4(r3)
    cmpwi r0, 0xe
    bne lbl_800E5DB8
    addi r31, r31, 0xa
lbl_800E5DB8:
    lwz r0, 0x1e8(r3)
    cmpwi r0, 0xe
    bne lbl_800E5DC8
    addi r31, r31, 0xa
lbl_800E5DC8:
    lwz r0, 0x1ec(r3)
    cmpwi r0, 0xe
    bne lbl_800E5DD8
    addi r31, r31, 0xa
lbl_800E5DD8:
    lwz r0, 0x4a0(r3)
    addi r3, r3, 0x2bc
    cmpwi r0, 0xe
    bne lbl_800E5DEC
    addi r31, r31, 0xa
lbl_800E5DEC:
    lwz r0, 0x1e8(r3)
    cmpwi r0, 0xe
    bne lbl_800E5DFC
    addi r31, r31, 0xa
lbl_800E5DFC:
    lwz r0, 0x1ec(r3)
    cmpwi r0, 0xe
    bne lbl_800E5E0C
    addi r31, r31, 0xa
lbl_800E5E0C:
    lwz r0, 0x4a0(r3)
    addi r3, r3, 0x2bc
    cmpwi r0, 0xe
    bne lbl_800E5E20
    addi r31, r31, 0xa
lbl_800E5E20:
    lwz r0, 0x1e8(r3)
    cmpwi r0, 0xe
    bne lbl_800E5E30
    addi r31, r31, 0xa
lbl_800E5E30:
    lwz r0, 0x1ec(r3)
    cmpwi r0, 0xe
    bne lbl_800E5E40
    addi r31, r31, 0xa
lbl_800E5E40:
    addi r3, r3, 0x2bc
    addi r4, r4, 0x2
    bdnz lbl_800E5DA8
    b lbl_800E5E54
lbl_800E5E50:
    li r31, 0x1c
lbl_800E5E54:
    li r3, 0x10
    li r4, 0xa4
    bl fn_80014FE0
    stw r3, lbl_8027737C(r13)
    li r3, 0x20
    li r4, 0x58
    bl fn_80014FE0
    stw r3, lbl_80277378(r13)
    li r3, 0x18
    li r4, 0x94
    bl fn_80014FE0
    stw r3, lbl_80277374(r13)
    li r3, 0x18
    li r4, 0x98
    bl fn_80014FE0
    stw r3, lbl_80277370(r13)
    li r3, 0xc
    li r4, 0x88
    bl fn_80014FE0
    stw r3, lbl_8027736C(r13)
    li r3, 0xc
    li r4, 0x58
    bl fn_80014FE0
    stw r3, lbl_80277368(r13)
    li r3, 0x8
    li r4, 0x50
    bl fn_80014FE0
    stw r3, lbl_80277364(r13)
    li r3, 0x8
    li r4, 0x58
    bl fn_80014FE0
    stw r3, lbl_80277360(r13)
    li r3, 0x4
    li r4, 0x12c4
    bl fn_80014FE0
    stw r3, lbl_8027735C(r13)
    mr r3, r31
    li r4, 0x35c
    bl fn_80014FE0
    stw r3, lbl_80277358(r13)
    li r3, 0x2
    li r4, 0xec
    bl fn_80014FE0
    stw r3, lbl_80277354(r13)
    li r3, 0x4
    li r4, 0x80
    bl fn_80014FE0
    stw r3, lbl_8027734C(r13)
    li r3, 0x2
    li r4, 0x80
    bl fn_80014FE0
    stw r3, lbl_80277350(r13)
    li r3, 0x50
    li r4, 0x34
    bl fn_80012D60
    stw r3, lbl_80277340(r13)
    li r3, 0x60
    li r4, 0x78
    bl fn_80012D60
    stw r3, lbl_8027733C(r13)
    li r3, 0x50
    li r4, 0x44
    bl fn_80012D60
    stw r3, lbl_80277338(r13)
    li r3, 0x24
    li r4, 0x340
    bl fn_80012D60
    stw r3, lbl_80277334(r13)
    li r3, 0x18
    li r4, 0x58
    bl fn_80012D60
    stw r3, lbl_80277330(r13)
    li r3, 0x18
    li r4, 0x40
    bl fn_80012D60
    stw r3, lbl_8027732C(r13)
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800E5F98() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    li r3, 0x1
    li r4, 0x2c
    stw r0, 0x14(r1)
    bl fn_80014FE0
    stw r3, lbl_80277348(r13)
    li r3, 0x46
    li r4, 0x70
    bl fn_80014FBC
    stw r3, lbl_8027738C(r13)
    li r3, 0xc8
    li r4, 0x80
    bl fn_80012CF8
    stw r3, lbl_80277388(r13)
    li r3, 0xa0
    li r4, 0x10
    bl fn_80012CF8
    stw r3, lbl_80277384(r13)
    li r3, 0x190
    li r4, 0x18
    bl fn_80012D60
    stw r3, lbl_80277344(r13)
    li r3, 0xc8
    li r4, 0x48
    bl fn_80012CF8
    stw r3, lbl_80277380(r13)
    bl fn_80106188
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800E6018() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r5, lbl_80222BA8@ha
    mr r4, r3
    stw r0, 0x14(r1)
    addi r3, r5, lbl_80222BA8@l
    bl SLIB_M_Free__FUlPv
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800E6044() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    stw r30, 0x8(r1)
    mr r30, r3
    li r3, -0x1
    lwz r31, 0x28(r30)
    bl HSD_StateInvalidate
    mr r3, r31
    bl HSD_CObjSetCurrent
    cmpwi r3, 0x0
    beq lbl_800E6088
    mr r3, r30
    li r4, 0x7
    bl fn_801D91B4
    bl HSD_CObjEndCurrent
lbl_800E6088:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800E60A0() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r3, 0x1
    li r4, 0xa
    stw r0, 0x14(r1)
    subi r3, r3, 0x5f92
    li r5, 0x0
    stw r31, 0xc(r1)
    stw r30, 0x8(r1)
    bl fn_801D7D88
    lis r4, lbl_80212828@ha
    mr r31, r3
    addi r0, r4, lbl_80212828@l
    mr r3, r0
    bl HSD_CObjLoadDesc
    lbz r4, lbl_80277AC3(r13)
    mr r5, r3
    mr r3, r31
    bl fn_801D8E70
    lis r4, fn_800E6044@ha
    mr r3, r31
    addi r4, r4, fn_800E6044@l
    li r5, 0x22
    bl fn_801D86B8
    li r0, 0x0
    lis r3, lbl_80222BA8@ha
    stw r0, 0x24(r31)
    lis r0, 0x2
    addi r3, r3, lbl_80222BA8@l
    li r4, 0x8
    stw r0, 0x20(r31)
    bl F_LoadMalloc
    li r4, 0x0
    mr r30, r3
    li r5, 0x8
    bl memset
    lis r3, fn_800E6018@ha
    stw r31, 0x4(r30)
    addi r5, r3, fn_800E6018@l
    mr r6, r30
    mr r3, r31
    li r4, 0x14
    bl fn_801D8F38
    stw r30, lbl_80277328(r13)
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800E6168() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    lwz r3, lbl_80277328(r13)
    lwz r3, 0x4(r3)
    bl fn_801D7E68
    bl fn_800E68E4
    bl fn_800E5BC4
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800E6198() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    bl fn_800E5F98
    li r3, 0x384
    li r4, 0x5a
    li r5, 0x3c
    bl fn_800E69B4
    bl fn_800E60A0
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void DoNothingExitLoop() {
    nofralloc
    blr
}

asm void DoNothingEnterLoop() {
    nofralloc
    blr
}

asm void fn_800E61D4() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    stw r30, 0x8(r1)
    mr r30, r3
    lwz r0, lbl_80277830(r13)
    cmplwi r0, 0x0
    mr r31, r0
    beq lbl_800E6220
lbl_800E61FC:
    lbz r0, 0x19(r31)
    cmpw r0, r30
    bne lbl_800E6214
    lhz r3, 0x1c(r31)
    mr r4, r30
    bl psPauseFamily
lbl_800E6214:
    lwz r31, 0x0(r31)
    cmplwi r31, 0x0
    bne lbl_800E61FC
lbl_800E6220:
    lis r3, lbl_8024AD70@ha
    slwi r0, r30, 2
    addi r3, r3, lbl_8024AD70@l
    lwzx r3, r3, r0
    b lbl_800E6248
lbl_800E6234:
    lwz r0, 0x4(r3)
    lwz r4, 0x0(r3)
    ori r0, r0, 0x800
    stw r0, 0x4(r3)
    mr r3, r4
lbl_800E6248:
    cmplwi r3, 0x0
    bne lbl_800E6234
    lwz r4, lbl_80277830(r13)
    b lbl_800E6278
lbl_800E6258:
    lbz r0, 0x19(r4)
    lwz r3, 0x0(r4)
    cmpw r0, r30
    bne lbl_800E6274
    lwz r0, 0x4(r4)
    ori r0, r0, 0x800
    stw r0, 0x4(r4)
lbl_800E6274:
    mr r4, r3
lbl_800E6278:
    cmplwi r4, 0x0
    bne lbl_800E6258
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

#else
/* RKO (01/10/26 08:21) — T5.46: C del port de los pools de efectos (0x800E5BC0-0x800E6298), escrito desde el asm.
 * fn_800E5D74/fn_800E5F98 reservan los pools de nodos (slib_memory) en las globales lbl_8027732C-lbl_8027738C y
 * fn_800E5BC4 los libera todos; fn_800E60A0 crea la cámara de efectos (GObj 0xA06E con su CObj y datos de 8 B) y
 * fn_800E6198/fn_800E6168 lo arrancan y lo paran todo (los llama el grupo 0x2A de la VM). fn_800E61D4 pausa una
 * familia de partículas (flag 0x800 de generadores y partículas). */
#include "game/game.h"
#include "game/gobj.h"
#include "game/slib.h"
#include <string.h>

/* pools de efectos (direcciones de consola) */
extern gu32 lbl_80277328;           /* datos de 8 B de la cámara de efectos: +4 = su GObj */
extern gu32 lbl_8027732C, lbl_80277330, lbl_80277334, lbl_80277338, lbl_8027733C, lbl_80277340;
extern gu32 lbl_80277344, lbl_80277348, lbl_8027734C, lbl_80277350, lbl_80277354, lbl_80277358;
extern gu32 lbl_8027735C, lbl_80277360, lbl_80277364, lbl_80277368, lbl_8027736C, lbl_80277370;
extern gu32 lbl_80277374, lbl_80277378, lbl_8027737C, lbl_80277380, lbl_80277384, lbl_80277388;
extern gu32 lbl_8027738C;
extern gu32 lbl_80277830;           /* lista de generadores de partículas (+0 siguiente, +4 flags, +0x19 familia, +0x1C id) */
extern gu32 lbl_8024AD70[16];       /* lista de partículas por familia (+0 siguiente, +4 flags) */
extern u8 lbl_80212828[];           /* CObjDesc de la cámara de efectos */
extern u8 lbl_80277AC3;             /* tipo de objeto de GObj para CObj */
void* fn_80014FE0(int count, u32 size);
void* fn_80014FBC(int count, u32 size);
void* fn_80012CF8(int count, u32 size);
void* fn_80012D60(int count, u32 size);
void fn_80106124(void);
void fn_80106188(void);
void fn_800E68E4(void);
void fn_800E69B4(s32 a, s32 b, s32 c);
void* HSD_CObjLoadDesc(void* desc);
s32 HSD_CObjSetCurrent(void* cobj);
void HSD_CObjEndCurrent(void);
void HSD_StateInvalidate(int what);
void fn_801D91B4(HSD_GObj* camera, u32 pass_mask);
void fn_801D8E70(HSD_GObj* gobj, u8 kind, void* obj);
void fn_801D86B8(HSD_GObj* gobj, void* cb, u8 priority);
void fn_801D8F38(HSD_GObj* gobj, u8 kind, void* remove, void* data);
void psPauseFamily(s32 id, s32 family);

void fn_800E5BC0(void* gobj);
void fn_800E5BC4(void);
void fn_800E5D74(void);
void fn_800E5F98(void);
void fn_800E6018(void* data);
void fn_800E6044(void* gobj, int pass);
void fn_800E60A0(void);
void fn_800E6168(void);
void fn_800E6198(void);
void DoNothingExitLoop(void);
void DoNothingEnterLoop(void);
void fn_800E61D4(s32 family);

#define EFT_FREE(g) SLIB_M_Free(GADDR(lbl_80222BA8), DP(void, (g).v))
#define W32(p, o)   (((gu32*)((u8*)(p) + (o)))->v)

/* dibujo de efectos desde la cámara de escena: vacía en este juego */
void fn_800E5BC0(void* gobj) { (void)gobj; }

/* liberar todos los pools de efectos (mismo orden que el asm: 0x8C…0x54, 0x4C, 0x50, 0x48…0x2C) */
void fn_800E5BC4(void) {
    EFT_FREE(lbl_8027738C);
    EFT_FREE(lbl_80277388);
    EFT_FREE(lbl_80277384);
    EFT_FREE(lbl_80277380);
    EFT_FREE(lbl_8027737C);
    EFT_FREE(lbl_80277378);
    EFT_FREE(lbl_80277374);
    EFT_FREE(lbl_80277370);
    EFT_FREE(lbl_8027736C);
    EFT_FREE(lbl_80277368);
    EFT_FREE(lbl_80277364);
    EFT_FREE(lbl_80277360);
    EFT_FREE(lbl_8027735C);
    EFT_FREE(lbl_80277358);
    EFT_FREE(lbl_80277354);
    EFT_FREE(lbl_8027734C);
    EFT_FREE(lbl_80277350);
    EFT_FREE(lbl_80277348);
    EFT_FREE(lbl_80277344);
    EFT_FREE(lbl_80277340);
    EFT_FREE(lbl_8027733C);
    EFT_FREE(lbl_80277338);
    EFT_FREE(lbl_80277334);
    EFT_FREE(lbl_80277330);
    EFT_FREE(lbl_8027732C);
    fn_80106124();
}

/* pools de efectos de la escena: el de 0x35C B lleva 8 nodos, o 0x1C sin el flag 0x40000000 de GameCfg.flags8;
 * con el flag, 10 más por cada hueco (6 personajes x 3 palabras desde +0x1E4, paso 0x2BC) que valga 0xE */
void fn_800E5D74(void) {
    s32 n = 8;

    if (lbl_802261D8.flags8 & 0x40000000) {
        s32 i, j;

        for (i = 0; i < 6; i++) {
            for (j = 0; j < 3; j++) {
                if (W32(&lbl_802261D8, 0x1E4 + i * 0x2BC + j * 4) == 0xE) n += 10;
            }
        }
    } else {
        n = 0x1C;
    }
    lbl_8027737C.v = GADDR(fn_80014FE0(0x10, 0xA4));
    lbl_80277378.v = GADDR(fn_80014FE0(0x20, 0x58));
    lbl_80277374.v = GADDR(fn_80014FE0(0x18, 0x94));
    lbl_80277370.v = GADDR(fn_80014FE0(0x18, 0x98));
    lbl_8027736C.v = GADDR(fn_80014FE0(0xC, 0x88));
    lbl_80277368.v = GADDR(fn_80014FE0(0xC, 0x58));
    lbl_80277364.v = GADDR(fn_80014FE0(8, 0x50));
    lbl_80277360.v = GADDR(fn_80014FE0(8, 0x58));
    lbl_8027735C.v = GADDR(fn_80014FE0(4, 0x12C4));
    lbl_80277358.v = GADDR(fn_80014FE0(n, 0x35C));
    lbl_80277354.v = GADDR(fn_80014FE0(2, 0xEC));
    lbl_8027734C.v = GADDR(fn_80014FE0(4, 0x80));
    lbl_80277350.v = GADDR(fn_80014FE0(2, 0x80));
    lbl_80277340.v = GADDR(fn_80012D60(0x50, 0x34));
    lbl_8027733C.v = GADDR(fn_80012D60(0x60, 0x78));
    lbl_80277338.v = GADDR(fn_80012D60(0x50, 0x44));
    lbl_80277334.v = GADDR(fn_80012D60(0x24, 0x340));
    lbl_80277330.v = GADDR(fn_80012D60(0x18, 0x58));
    lbl_8027732C.v = GADDR(fn_80012D60(0x18, 0x40));
}

/* pools de efectos fijos (de todo el juego) */
void fn_800E5F98(void) {
    lbl_80277348.v = GADDR(fn_80014FE0(1, 0x2C));
    lbl_8027738C.v = GADDR(fn_80014FBC(0x46, 0x70));
    lbl_80277388.v = GADDR(fn_80012CF8(0xC8, 0x80));
    lbl_80277384.v = GADDR(fn_80012CF8(0xA0, 0x10));
    lbl_80277344.v = GADDR(fn_80012D60(0x190, 0x18));
    lbl_80277380.v = GADDR(fn_80012CF8(0xC8, 0x48));
    fn_80106188();
}

/* liberación de los datos de la cámara de efectos (tipo 0x14 de GObj) */
void fn_800E6018(void* data) { SLIB_M_Free(GADDR(lbl_80222BA8), data); }

/* callback GX de la cámara de efectos (el pase no se usa) */
void fn_800E6044(void* gobj, int pass) {
    HSD_GObj* g = (HSD_GObj*)gobj;
    void* cobj = DP(void, g->hsd_obj);

    (void)pass;
    HSD_StateInvalidate(-1);
    if (HSD_CObjSetCurrent(cobj) != 0) {
        fn_801D91B4(g, 7);
        HSD_CObjEndCurrent();
    }
}

/* crear la cámara de efectos: GObj 0xA06E (p_link 0xA), CObj de lbl_80212828, dibuja el gx_link 49
 * (máscara 0x0002000000000000) y lleva 8 B de datos con su GObj en +4 */
void fn_800E60A0(void) {
    HSD_GObj* g = fn_801D7D88(0xA06E, 0xA, 0);
    void* cobj = HSD_CObjLoadDesc(lbl_80212828);
    u8* d;

    fn_801D8E70(g, lbl_80277AC3, cobj);
    fn_801D86B8(g, GFNP(fn_800E6044), 0x22);
    W32(g, 0x24) = 0;
    W32(g, 0x20) = 0x20000;
    d = (u8*)F_LoadMalloc(lbl_80222BA8, 8);
    memset(d, 0, 8);
    W32(d, 4) = GADDR(g);
    fn_801D8F38(g, 0x14, GFNP(fn_800E6018), d);
    lbl_80277328.v = GADDR(d);
}

/* parar los efectos: destruir la cámara de efectos y liberar los pools */
void fn_800E6168(void) {
    fn_801D7E68(DP(HSD_GObj, W32(DP(u8, lbl_80277328.v), 4)));
    fn_800E68E4();
    fn_800E5BC4();
}

/* arrancar los efectos: pools fijos, (900, 90, 60) y la cámara de efectos */
void fn_800E6198(void) {
    fn_800E5F98();
    fn_800E69B4(0x384, 0x5A, 0x3C);
    fn_800E60A0();
}

void DoNothingExitLoop(void) {}

void DoNothingEnterLoop(void) {}

/* pausar la familia de partículas `family`: psPauseFamily de cada generador suyo y flag 0x800 (pausa) en sus
 * partículas (lista lbl_8024AD70[family], índice en u32 como el asm) y en sus generadores */
void fn_800E61D4(s32 family) {
    u8* p;

    for (p = DP(u8, lbl_80277830.v); p != NULL; p = DP(u8, W32(p, 0))) {
        if ((s32)p[0x19] == family) psPauseFamily(((gu16*)(p + 0x1C))->v, family);
    }
    for (p = DP(u8, DP(gu32, GADDR(lbl_8024AD70) + (u32)family * 4)->v); p != NULL; p = DP(u8, W32(p, 0))) {
        W32(p, 4) |= 0x800;
    }
    for (p = DP(u8, lbl_80277830.v); p != NULL;) {
        u8* next = DP(u8, W32(p, 0));

        if ((s32)p[0x19] == family) W32(p, 4) |= 0x800;
        p = next;
    }
}
#endif
