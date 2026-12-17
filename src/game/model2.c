/* RKO (27/09/26 12:25) — T5.26: trozo de game/model.c (0x8006C560-0x8006F16C, G4NJDA; decomp propio): animaciones de los modelos
 * (.mot/.jcv): cabeceras de movimiento, curvas, reproductores de movimiento por modelo (n reproductores de 0x40 B,
 * tabla de animaciones y 0xA0 B de estado por articulación), su avance por frame y el control desde la VM (grupo
 * 0x13). En el DOL, las 29 funciones con su asm original; en el port, C de las que el juego ya alcanza. */
#include "game/model.h"
#include "game/slib.h"

/* .mot: cabecera, tabla de animaciones y pistas (0x20 B) con desplazamientos relativos que se reubican una vez */
typedef struct DISC_STRUCT MotTrack {
    u8 unk0[0x10];
    gmem_u32 keys;             /* 0x10 */
    gmem_u32 values;           /* 0x14 */
    u8 unk18[8];
} MotTrack;

typedef struct DISC_STRUCT MotAnim {
    u16 unk0;
    s16 ntracks;               /* 0x2 */
    gmem_u32 tracks;           /* 0x4 */
} MotAnim;

typedef struct DISC_STRUCT MotHeader {
    u16 unk0;
    u16 relocated;             /* 0x2 */
    u16 unk4;
    s16 nanims;                /* 0x6 */
    gmem_u32 anims;            /* 0x8 */
} MotHeader;

int LoadObj_readMOTHeader(MotHeader* h) {
    gu32* tab;
    int i;
    int k;
    MotAnim* a;
    MotTrack* t;

    if (h->relocated != 0) {
        return 1;
    }
    h->relocated = 1;
    h->anims += GADDR(h);
    tab = DP(gu32, h->anims);
    for (i = 0; i < h->nanims; tab++, i++) {
        if (tab->v != 0) {
            tab->v += GADDR(h);
            a = DP(MotAnim, tab->v);
            a->tracks += GADDR(a);
            t = DP(MotTrack, a->tracks);
            for (k = 0; k < a->ntracks; k++, t++) {
                t->keys += GADDR(a);
                t->values += GADDR(a);
            }
        }
    }
    return 0;
}

#if defined(__MWERKS__)
void GLIB_DPrintf();
void PSMTXConcat();
void PSVECMag();
extern u8 lbl_802013E8[];
extern u8 lbl_80201410[];
extern u8 lbl_8020A3C0[];
extern u8 lbl_8020A3CC[];
extern u8 lbl_8020A40C[];
extern u8 lbl_8020A7E4[];
extern u8 lbl_80222BA8[];
extern const u8 lbl_80279034[5];
extern const gf32 lbl_8027903C;
extern const u8 lbl_80279040[2];
extern const gf32 lbl_80279044;
extern const gf32 lbl_80279048;
extern const gf32 lbl_8027904C;
extern const gf32 lbl_80279050;
extern const gf32 lbl_80279054;
extern const gf32 lbl_80279058;
extern const gf32 lbl_8027905C;   /* 1.0f */
extern const gf32 lbl_80279060;
extern const gf32 lbl_80279064;
extern const gf64 lbl_80279068;
extern const gf32 lbl_80279070;
extern const gf32 lbl_80279074;   /* 1/60 */
void print_mot_flags();
void fn_8006C698();
void getFunctionCurve();
void fn_8006C8FC();
void fn_8006C958();
void fn_8006CA48();
void fn_8006CE88();
void fn_8006CE8C();
void read_coordinate();
void handle_mot_flags();
void fn_8006D568();
void fn_8006D80C();
void animation_parse();
void fn_8006DFE4();
void fn_8006E0B0();
void fn_8006E10C();
void fn_8006E3F8();
void fn_8006E480();
void fn_8006E4E0();
void fn_8006E8D8();
void fn_8006E994();
void fn_8006EA0C();
void fn_8006EA3C();
void fn_8006EB0C();
void fn_8006EB98();

asm void print_mot_flags() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    stw r30, 0x18(r1)
    stw r29, 0x14(r1)
    mr r29, r3
    la r3, lbl_80279034(r2)
    crclr 6
    bl GLIB_DPrintf
    lis r3, lbl_8020A7E4@ha
    lwz r30, 0x0(r29)
    addi r31, r3, lbl_8020A7E4@l
    li r29, 0x0
lbl_8006C644:
    clrlwi. r0, r30, 31
    beq lbl_8006C65C
    lwz r4, 0x0(r31)
    la r3, lbl_8027903C(r2)
    crclr 6
    bl GLIB_DPrintf
lbl_8006C65C:
    addi r29, r29, 0x1
    srwi r30, r30, 1
    cmplwi r29, 0x20
    addi r31, r31, 0x4
    blt lbl_8006C644
    la r3, lbl_80279040(r2)
    crclr 6
    bl GLIB_DPrintf
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_8006C698() {
    nofralloc
    stwu r1, -0x70(r1)
    mflr r0
    stw r0, 0x74(r1)
    stfd f31, 0x60(r1)
    psq_st f31, 0x68(r1), 0, 0
    stfd f30, 0x50(r1)
    psq_st f30, 0x58(r1), 0, 0
    stw r31, 0x4c(r1)
    stw r30, 0x48(r1)
    stw r29, 0x44(r1)
    mr r29, r3
    lwz r0, 0x1c(r3)
    cmplwi r0, 0x0
    beq lbl_8006C898
    bl print_mot_flags
    lis r3, lbl_802013E8@ha
    lwz r4, 0x0(r29)
    lwz r5, 0x20(r29)
    addi r3, r3, lbl_802013E8@l
    lfs f1, 0xc(r29)
    lfs f2, 0x10(r29)
    crset 6
    bl GLIB_DPrintf
    lfs f2, lbl_80279048(r2)
    lfs f1, 0xc(r29)
    lfs f0, lbl_8027904C(r2)
    fmuls f1, f2, f1
    fcmpo cr0, f1, f0
    ble lbl_8006C724
    lfs f0, lbl_80279044(r2)
    fadds f0, f0, f1
    fctiwz f0, f0
    stfd f0, 0x8(r1)
    lwz r3, 0xc(r1)
    b lbl_8006C738
lbl_8006C724:
    lfs f0, lbl_80279044(r2)
    fsubs f0, f1, f0
    fctiwz f0, f0
    stfd f0, 0x10(r1)
    lwz r3, 0x14(r1)
lbl_8006C738:
    subic. r4, r3, 0x1
    bge lbl_8006C744
    li r4, 0x0
lbl_8006C744:
    lwz r6, 0x1c(r29)
    lfs f2, lbl_80279048(r2)
    lfs f1, 0x8(r6)
    lfs f0, lbl_8027904C(r2)
    fmuls f2, f2, f1
    fcmpo cr0, f2, f0
    ble lbl_8006C778
    lfs f0, lbl_80279044(r2)
    fadds f0, f0, f2
    fctiwz f0, f0
    stfd f0, 0x18(r1)
    lwz r3, 0x1c(r1)
    b lbl_8006C78C
lbl_8006C778:
    lfs f0, lbl_80279044(r2)
    fsubs f0, f2, f0
    fctiwz f0, f0
    stfd f0, 0x20(r1)
    lwz r3, 0x24(r1)
lbl_8006C78C:
    subic. r5, r3, 0x1
    bge lbl_8006C798
    li r5, 0x0
lbl_8006C798:
    lfs f2, 0xc(r6)
    lfs f3, lbl_80279048(r2)
    lfs f0, lbl_8027904C(r2)
    fmuls f3, f3, f2
    fcmpo cr0, f3, f0
    ble lbl_8006C7C8
    lfs f0, lbl_80279044(r2)
    fadds f0, f0, f3
    fctiwz f0, f0
    stfd f0, 0x28(r1)
    lwz r3, 0x2c(r1)
    b lbl_8006C7DC
lbl_8006C7C8:
    lfs f0, lbl_80279044(r2)
    fsubs f0, f3, f0
    fctiwz f0, f0
    stfd f0, 0x30(r1)
    lwz r3, 0x34(r1)
lbl_8006C7DC:
    subic. r6, r3, 0x1
    bge lbl_8006C7E8
    li r6, 0x0
lbl_8006C7E8:
    lis r3, lbl_80201410@ha
    addi r3, r3, lbl_80201410@l
    crset 6
    bl GLIB_DPrintf
    lwz r3, 0x1c(r29)
    lwz r29, 0x4(r3)
    lha r0, 0x4(r29)
    lwz r3, 0x10(r29)
    cmpwi r0, 0x0
    bge lbl_8006C898
    lfs f30, lbl_80279048(r2)
    mr r31, r3
    lfs f31, lbl_8027904C(r2)
    li r30, 0x0
    b lbl_8006C880
lbl_8006C824:
    lfs f0, 0x0(r31)
    fmuls f1, f30, f0
    fcmpo cr0, f1, f31
    ble lbl_8006C84C
    lfs f0, lbl_80279044(r2)
    fadds f0, f0, f1
    fctiwz f0, f0
    stfd f0, 0x30(r1)
    lwz r3, 0x34(r1)
    b lbl_8006C860
lbl_8006C84C:
    lfs f0, lbl_80279044(r2)
    fsubs f0, f1, f0
    fctiwz f0, f0
    stfd f0, 0x28(r1)
    lwz r3, 0x2c(r1)
lbl_8006C860:
    subic. r4, r3, 0x1
    bge lbl_8006C86C
    li r4, 0x0
lbl_8006C86C:
    la r3, lbl_80279050(r2)
    crclr 6
    bl GLIB_DPrintf
    addi r31, r31, 0x4
    addi r30, r30, 0x1
lbl_8006C880:
    lha r0, 0x6(r29)
    cmpw r30, r0
    blt lbl_8006C824
    la r3, lbl_80279040(r2)
    crclr 6
    bl GLIB_DPrintf
lbl_8006C898:
    psq_l f31, 0x68(r1), 0, 0
    lfd f31, 0x60(r1)
    psq_l f30, 0x58(r1), 0, 0
    lfd f30, 0x50(r1)
    lwz r31, 0x4c(r1)
    lwz r30, 0x48(r1)
    lwz r0, 0x74(r1)
    lwz r29, 0x44(r1)
    mtlr r0
    addi r1, r1, 0x70
    blr
}

asm void getFunctionCurve() {
    nofralloc
    lwz r3, 0x1c(r3)
    lwz r3, 0x4(r3)
    lha r0, 0x4(r3)
    lwz r5, 0x10(r3)
    cmpwi r0, 0x0
    bge lbl_8006C8F4
    lha r0, 0x6(r3)
    cmpw r4, r0
    bge lbl_8006C8F4
    slwi r0, r4, 2
    lfsx f1, r5, r0
    blr
lbl_8006C8F4:
    lfs f1, lbl_8027904C(r2)
    blr
}

asm void fn_8006C8FC() {
    nofralloc
    lwz r3, 0x1c(r3)
    lwz r5, 0x4(r3)
    lha r0, 0x4(r5)
    lwz r3, 0x10(r5)
    cmpwi r0, 0x0
    bge lbl_8006C950
    lfs f0, lbl_80279054(r2)
    li r4, 0x0
    lha r0, 0x6(r5)
    fadds f1, f0, f1
    mtctr r0
    cmpwi r0, 0x0
    ble lbl_8006C950
lbl_8006C930:
    lfs f0, 0x0(r3)
    fcmpo cr0, f0, f1
    ble lbl_8006C944
    subi r3, r4, 0x1
    blr
lbl_8006C944:
    addi r3, r3, 0x4
    addi r4, r4, 0x1
    bdnz lbl_8006C930
lbl_8006C950:
    subi r3, r4, 0x1
    blr
}

asm void fn_8006C958() {
    nofralloc
    lfs f0, lbl_8027904C(r2)
    fcmpu cr0, f0, f2
    beq lbl_8006C970
    fcmpo cr0, f1, f2
    cror eq, gt, eq
    bne lbl_8006C9D4
lbl_8006C970:
    lis r5, lbl_8020A3CC@ha
    slwi r4, r4, 4
    addi r0, r5, lbl_8020A3CC@l
    lwz r5, 0x28(r3)
    add r4, r0, r4
    lfs f0, 0x0(r4)
    stfs f0, 0x0(r5)
    lfs f0, 0x4(r4)
    stfs f0, 0x4(r5)
    lfs f0, 0x8(r4)
    stfs f0, 0x8(r5)
    lfs f0, 0xc(r4)
    stfs f0, 0xc(r5)
    lfs f0, 0x0(r4)
    stfs f0, 0x10(r3)
    lfs f0, 0x4(r4)
    stfs f0, 0x14(r3)
    lfs f0, 0x8(r4)
    stfs f0, 0x18(r3)
    lfs f0, 0xc(r4)
    stfs f0, 0x1c(r3)
    lwz r0, 0x0(r3)
    rlwinm r0, r0, 0, 31, 29
    stw r0, 0x0(r3)
    blr
lbl_8006C9D4:
    fsubs f1, f1, f3
    lis r5, lbl_8020A3CC@ha
    fsubs f0, f2, f3
    slwi r4, r4, 4
    addi r0, r5, lbl_8020A3CC@l
    lfs f2, 0x10(r3)
    fdivs f1, f1, f0
    add r5, r0, r4
    lfs f0, 0x0(r5)
    lwz r4, 0x28(r3)
    fsubs f0, f0, f2
    fmadds f0, f1, f0, f2
    stfs f0, 0x0(r4)
    lfs f2, 0x14(r3)
    lfs f0, 0x4(r5)
    fsubs f0, f0, f2
    fmadds f0, f1, f0, f2
    stfs f0, 0x4(r4)
    lfs f2, 0x18(r3)
    lfs f0, 0x8(r5)
    fsubs f0, f0, f2
    fmadds f0, f1, f0, f2
    stfs f0, 0x8(r4)
    lfs f2, 0x1c(r3)
    lfs f0, 0xc(r5)
    fsubs f0, f0, f2
    fmadds f0, f1, f0, f2
    stfs f0, 0xc(r4)
    blr
}

asm void fn_8006CA48() {
    nofralloc
    stwu r1, -0x50(r1)
    mflr r0
    stw r0, 0x54(r1)
    stfd f31, 0x40(r1)
    psq_st f31, 0x48(r1), 0, 0
    stfd f30, 0x30(r1)
    psq_st f30, 0x38(r1), 0, 0
    stfd f29, 0x20(r1)
    psq_st f29, 0x28(r1), 0, 0
    stw r31, 0x1c(r1)
    mr r31, r3
    lwz r3, 0x0(r3)
    fmr f31, f1
    lwz r4, 0xc(r31)
    fmr f29, f2
    rlwinm. r0, r3, 0, 30, 30
    fmr f30, f3
    beq lbl_8006CC28
    lfs f0, lbl_8027904C(r2)
    fcmpu cr0, f0, f29
    bne lbl_8006CACC
    rlwinm r0, r3, 0, 31, 29
    stw r0, 0x0(r31)
    lwz r3, 0x28(r31)
    lfs f0, 0x0(r3)
    stfs f0, 0x10(r31)
    lfs f0, 0x4(r3)
    stfs f0, 0x14(r31)
    lfs f0, 0x8(r3)
    stfs f0, 0x18(r31)
    lfs f0, 0xc(r3)
    stfs f0, 0x1c(r31)
    b lbl_8006CC28
lbl_8006CACC:
    lha r5, 0x6(r4)
    lwz r6, 0x10(r4)
    slwi r0, r5, 2
    add r3, r6, r0
    lfs f0, -0x4(r3)
    fcmpo cr0, f0, f29
    cror eq, lt, eq
    bne lbl_8006CB0C
    lwz r0, 0x24(r31)
    subi r5, r5, 0x1
    lwz r4, 0x14(r4)
    addi r3, r1, 0x8
    mullw r0, r5, r0
    add r4, r4, r0
    bl read_coordinate
    b lbl_8006CBC4
lbl_8006CB0C:
    lfs f0, 0x0(r6)
    fcmpo cr0, f0, f29
    cror eq, gt, eq
    bne lbl_8006CB2C
    lwz r4, 0x14(r4)
    addi r3, r1, 0x8
    bl read_coordinate
    b lbl_8006CBC4
lbl_8006CB2C:
    subic. r0, r5, 0x1
    li r5, 0x0
    li r3, 0x0
    mtctr r0
    ble lbl_8006CBC4
lbl_8006CB40:
    add r7, r6, r3
    lfs f0, 0x0(r7)
    fcmpu cr0, f29, f0
    bne lbl_8006CB6C
    lwz r0, 0x24(r31)
    addi r3, r1, 0x8
    lwz r4, 0x14(r4)
    mullw r0, r5, r0
    add r4, r4, r0
    bl read_coordinate
    b lbl_8006CBC4
lbl_8006CB6C:
    lfs f0, 0x4(r7)
    fcmpu cr0, f29, f0
    bne lbl_8006CB98
    lwz r0, 0x24(r31)
    addi r5, r5, 0x1
    lwz r4, 0x14(r4)
    addi r3, r1, 0x8
    mullw r0, r5, r0
    add r4, r4, r0
    bl read_coordinate
    b lbl_8006CBC4
lbl_8006CB98:
    fcmpo cr0, f0, f29
    ble lbl_8006CBB8
    lwz r12, 0x20(r31)
    fmr f1, f29
    addi r3, r1, 0x8
    mtctr r12
    bctrl
    b lbl_8006CBC4
lbl_8006CBB8:
    addi r3, r3, 0x4
    addi r5, r5, 0x1
    bdnz lbl_8006CB40
lbl_8006CBC4:
    fsubs f2, f31, f30
    lfs f3, 0x10(r31)
    fsubs f1, f29, f30
    lfs f0, 0x8(r1)
    lwz r3, 0x28(r31)
    fsubs f0, f0, f3
    fdivs f1, f2, f1
    fmadds f0, f1, f0, f3
    stfs f0, 0x0(r3)
    lfs f2, 0x14(r31)
    lfs f0, 0xc(r1)
    fsubs f0, f0, f2
    fmadds f0, f1, f0, f2
    stfs f0, 0x4(r3)
    lfs f2, 0x18(r31)
    lfs f0, 0x10(r1)
    fsubs f0, f0, f2
    fmadds f0, f1, f0, f2
    stfs f0, 0x8(r3)
    lfs f2, 0x1c(r31)
    lfs f0, 0x14(r1)
    fsubs f0, f0, f2
    fmadds f0, f1, f0, f2
    stfs f0, 0xc(r3)
    b lbl_8006CE5C
lbl_8006CC28:
    lha r6, 0x6(r4)
    lwz r7, 0x10(r4)
    slwi r0, r6, 2
    add r3, r7, r0
    lfs f0, -0x4(r3)
    fcmpo cr0, f0, f31
    cror eq, lt, eq
    bne lbl_8006CC8C
    lwz r0, 0x24(r31)
    subi r3, r6, 0x1
    lwz r4, 0x14(r4)
    mullw r0, r3, r0
    lwz r3, 0x28(r31)
    add r4, r4, r0
    bl read_coordinate
    lwz r3, 0x28(r31)
    lfs f0, 0x0(r3)
    stfs f0, 0x10(r31)
    lfs f0, 0x4(r3)
    stfs f0, 0x14(r31)
    lfs f0, 0x8(r3)
    stfs f0, 0x18(r31)
    lfs f0, 0xc(r3)
    stfs f0, 0x1c(r31)
    b lbl_8006CE5C
lbl_8006CC8C:
    lfs f0, 0x0(r7)
    fcmpo cr0, f0, f31
    cror eq, gt, eq
    bne lbl_8006CCD0
    lwz r3, 0x28(r31)
    lwz r4, 0x14(r4)
    bl read_coordinate
    lwz r3, 0x28(r31)
    lfs f0, 0x0(r3)
    stfs f0, 0x10(r31)
    lfs f0, 0x4(r3)
    stfs f0, 0x14(r31)
    lfs f0, 0x8(r3)
    stfs f0, 0x18(r31)
    lfs f0, 0xc(r3)
    stfs f0, 0x1c(r31)
    b lbl_8006CE5C
lbl_8006CCD0:
    lwz r5, 0x4(r31)
    slwi r3, r5, 2
    lfsx f0, r7, r3
    fcmpo cr0, f0, f31
    cror eq, lt, eq
    bne lbl_8006CD90
    subi r6, r6, 0x1
    subf r0, r5, r6
    mtctr r0
    cmpw r5, r6
    bge lbl_8006CE34
lbl_8006CCFC:
    add r6, r7, r3
    lfs f0, 0x0(r6)
    fcmpu cr0, f31, f0
    bne lbl_8006CD2C
    stw r5, 0x4(r31)
    addi r3, r31, 0x10
    lwz r0, 0x24(r31)
    lwz r4, 0x14(r4)
    mullw r0, r5, r0
    add r4, r4, r0
    bl read_coordinate
    b lbl_8006CE34
lbl_8006CD2C:
    lfs f0, 0x4(r6)
    fcmpu cr0, f31, f0
    bne lbl_8006CD5C
    stw r5, 0x4(r31)
    addi r5, r5, 0x1
    addi r3, r31, 0x10
    lwz r0, 0x24(r31)
    lwz r4, 0x14(r4)
    mullw r0, r5, r0
    add r4, r4, r0
    bl read_coordinate
    b lbl_8006CE34
lbl_8006CD5C:
    fcmpo cr0, f0, f31
    ble lbl_8006CD80
    stw r5, 0x4(r31)
    fmr f1, f31
    addi r3, r31, 0x10
    lwz r12, 0x20(r31)
    mtctr r12
    bctrl
    b lbl_8006CE34
lbl_8006CD80:
    addi r3, r3, 0x4
    addi r5, r5, 0x1
    bdnz lbl_8006CCFC
    b lbl_8006CE34
lbl_8006CD90:
    subic. r5, r5, 0x1
    addi r0, r5, 0x1
    slwi r3, r5, 2
    mtctr r0
    blt lbl_8006CE34
lbl_8006CDA4:
    add r6, r7, r3
    lfs f1, 0x0(r6)
    fcmpu cr0, f31, f1
    bne lbl_8006CDD4
    stw r5, 0x4(r31)
    addi r3, r31, 0x10
    lwz r0, 0x24(r31)
    lwz r4, 0x14(r4)
    mullw r0, r5, r0
    add r4, r4, r0
    bl read_coordinate
    b lbl_8006CE34
lbl_8006CDD4:
    lfs f0, 0x4(r6)
    fcmpu cr0, f31, f0
    bne lbl_8006CE04
    stw r5, 0x4(r31)
    addi r5, r5, 0x1
    addi r3, r31, 0x10
    lwz r0, 0x24(r31)
    lwz r4, 0x14(r4)
    mullw r0, r5, r0
    add r4, r4, r0
    bl read_coordinate
    b lbl_8006CE34
lbl_8006CE04:
    fcmpo cr0, f1, f31
    bge lbl_8006CE28
    stw r5, 0x4(r31)
    fmr f1, f31
    addi r3, r31, 0x10
    lwz r12, 0x20(r31)
    mtctr r12
    bctrl
    b lbl_8006CE34
lbl_8006CE28:
    subi r3, r3, 0x4
    subi r5, r5, 0x1
    bdnz lbl_8006CDA4
lbl_8006CE34:
    stfs f31, 0x8(r31)
    lwz r3, 0x28(r31)
    lfs f0, 0x10(r31)
    stfs f0, 0x0(r3)
    lfs f0, 0x14(r31)
    stfs f0, 0x4(r3)
    lfs f0, 0x18(r31)
    stfs f0, 0x8(r3)
    lfs f0, 0x1c(r31)
    stfs f0, 0xc(r3)
lbl_8006CE5C:
    psq_l f31, 0x48(r1), 0, 0
    lfd f31, 0x40(r1)
    psq_l f30, 0x38(r1), 0, 0
    lfd f30, 0x30(r1)
    psq_l f29, 0x28(r1), 0, 0
    lfd f29, 0x20(r1)
    lwz r0, 0x54(r1)
    lwz r31, 0x1c(r1)
    mtlr r0
    addi r1, r1, 0x50
    blr
}

asm void fn_8006CE88() {
    nofralloc
    blr
}

asm void fn_8006CE8C() {
    nofralloc
    stwu r1, -0x40(r1)
    mflr r0
    stw r0, 0x44(r1)
    stfd f31, 0x30(r1)
    psq_st f31, 0x38(r1), 0, 0
    stw r31, 0x2c(r1)
    stw r30, 0x28(r1)
    lwz r7, 0x10(r4)
    slwi r6, r5, 2
    lfs f0, lbl_80279058(r2)
    slwi r0, r5, 3
    add r5, r7, r6
    lwz r31, 0x14(r4)
    lfs f2, 0x4(r5)
    mr r30, r3
    lfsx f3, r7, r6
    add r31, r31, r0
    fsubs f2, f2, f3
    fcmpo cr0, f2, f0
    cror eq, lt, eq
    bne lbl_8006CEEC
    addi r4, r31, 0x8
    bl read_coordinate
    b lbl_8006CF5C
lbl_8006CEEC:
    fsubs f0, f1, f3
    mr r4, r31
    addi r3, r1, 0x18
    fdivs f31, f0, f2
    bl read_coordinate
    addi r3, r1, 0x8
    addi r4, r31, 0x8
    bl read_coordinate
    lfs f1, 0x18(r1)
    lfs f0, 0x8(r1)
    fsubs f0, f0, f1
    fmadds f0, f31, f0, f1
    stfs f0, 0x0(r30)
    lfs f1, 0x1c(r1)
    lfs f0, 0xc(r1)
    fsubs f0, f0, f1
    fmadds f0, f31, f0, f1
    stfs f0, 0x4(r30)
    lfs f1, 0x20(r1)
    lfs f0, 0x10(r1)
    fsubs f0, f0, f1
    fmadds f0, f31, f0, f1
    stfs f0, 0x8(r30)
    lfs f1, 0x24(r1)
    lfs f0, 0x14(r1)
    fsubs f0, f0, f1
    fmadds f0, f31, f0, f1
    stfs f0, 0xc(r30)
lbl_8006CF5C:
    psq_l f31, 0x38(r1), 0, 0
    lwz r0, 0x44(r1)
    lfd f31, 0x30(r1)
    lwz r31, 0x2c(r1)
    lwz r30, 0x28(r1)
    mtlr r0
    addi r1, r1, 0x40
    blr
}

asm void read_coordinate() {
    nofralloc
    stwu r1, -0x20(r1)
    lhz r5, 0x0(r4)
    lhz r0, 0x2(r4)
    slwi r6, r5, 16
    lhz r5, 0x4(r4)
    stw r6, 0x14(r1)
    slwi r6, r0, 16
    lhz r0, 0x6(r4)
    slwi r4, r5, 16
    stw r6, 0x10(r1)
    lfs f1, 0x14(r1)
    slwi r0, r0, 16
    stw r4, 0xc(r1)
    lfs f0, 0x10(r1)
    stfs f1, 0x0(r3)
    lfs f1, 0xc(r1)
    stfs f0, 0x4(r3)
    stw r0, 0x8(r1)
    lfs f0, 0x8(r1)
    stfs f1, 0x8(r3)
    stfs f0, 0xc(r3)
    addi r1, r1, 0x20
    blr
}

asm void handle_mot_flags() {
    nofralloc
    stwu r1, -0x50(r1)
    mflr r0
    stw r0, 0x54(r1)
    stfd f31, 0x40(r1)
    psq_st f31, 0x48(r1), 0, 0
    stmw r20, 0x10(r1)
    mr r20, r3
    lfs f31, lbl_8027904C(r2)
    lwz r0, 0x1c(r3)
    lwz r4, 0x0(r3)
    cmplwi r0, 0x0
    bne lbl_8006D010
    li r3, 0x0
    b lbl_8006D41C
lbl_8006D010:
    clrlwi. r0, r4, 31
    beq lbl_8006D020
    li r3, 0x0
    b lbl_8006D41C
lbl_8006D020:
    lfs f1, 0xc(r20)
    lfs f0, 0x10(r20)
    fadds f0, f1, f0
    stfs f0, 0xc(r20)
    lwz r3, 0x0(r20)
    rlwinm. r0, r3, 0, 30, 30
    beq lbl_8006D0A8
    rlwinm r3, r3, 0, 31, 29
    rlwinm. r0, r4, 0, 28, 28
    stw r3, 0x0(r20)
    beq lbl_8006D0A8
    lwz r3, 0x1c(r20)
    lfs f1, 0xc(r20)
    lfs f0, 0xc(r3)
    fcmpo cr0, f1, f0
    cror eq, gt, eq
    bne lbl_8006D070
    fsubs f0, f1, f0
    stfs f0, 0xc(r20)
    b lbl_8006D084
lbl_8006D070:
    fcmpo cr0, f1, f31
    cror eq, lt, eq
    bne lbl_8006D084
    fadds f0, f1, f0
    stfs f0, 0xc(r20)
lbl_8006D084:
    lwz r0, 0x0(r20)
    mr r3, r20
    li r4, 0x0
    ori r0, r0, 0x40
    stw r0, 0x0(r20)
    bl fn_8006D568
    mr r3, r20
    bl animation_parse
    lwz r4, 0x0(r20)
lbl_8006D0A8:
    rlwinm. r0, r4, 0, 25, 25
    beq lbl_8006D0D8
    lfs f0, 0xc(r20)
    lfs f1, 0x14(r20)
    fcmpo cr0, f0, f1
    cror eq, gt, eq
    bne lbl_8006D0D4
    lwz r0, 0x0(r20)
    rlwinm r0, r0, 0, 26, 24
    stw r0, 0x0(r20)
    b lbl_8006D0D8
lbl_8006D0D4:
    fmr f31, f1
lbl_8006D0D8:
    lwz r0, 0x0(r20)
    lis r3, lbl_8020A3C0@ha
    rlwinm r28, r4, 0, 23, 23
    clrrwi r27, r4, 24
    rlwinm r0, r0, 0, 25, 23
    rlwinm r26, r4, 0, 29, 29
    stw r0, 0x0(r20)
    addi r31, r3, lbl_8020A3C0@l
    li r24, 0x0
    li r29, 0x0
    b lbl_8006D3C0
lbl_8006D104:
    lwz r0, 0x4(r20)
    add r23, r0, r29
    lwz r22, 0xc(r23)
    cmplwi r22, 0x0
    beq lbl_8006D3B8
    lwz r0, 0x0(r22)
    clrlwi. r0, r0, 31
    bne lbl_8006D3B8
    lwz r3, 0x0(r23)
    rlwinm. r0, r3, 0, 20, 20
    bne lbl_8006D3B8
    cmpwi r28, 0x0
    beq lbl_8006D140
    and. r0, r3, r27
    beq lbl_8006D3B8
lbl_8006D140:
    li r25, 0x0
    mr r30, r23
lbl_8006D148:
    lwz r3, 0x1c(r30)
    cmplwi r3, 0x0
    beq lbl_8006D378
    fmr f2, f31
    lwz r21, 0x0(r3)
    lfs f1, 0xc(r20)
    addi r3, r30, 0x10
    lfs f3, 0x18(r20)
    bl fn_8006CA48
    cmpwi r26, 0x0
    beq lbl_8006D22C
    clrlwi. r0, r21, 31
    beq lbl_8006D1C4
    lwz r3, 0x0(r23)
    rlwinm. r0, r3, 0, 23, 23
    beq lbl_8006D198
    lfs f0, 0x4(r22)
    fneg f0, f0
    stfs f0, 0x4(r22)
    b lbl_8006D1C4
lbl_8006D198:
    rlwinm. r0, r3, 0, 22, 22
    beq lbl_8006D1B0
    lfs f0, 0x8(r22)
    fneg f0, f0
    stfs f0, 0x8(r22)
    b lbl_8006D1C4
lbl_8006D1B0:
    rlwinm. r0, r3, 0, 21, 21
    beq lbl_8006D1C4
    lfs f0, 0xc(r22)
    fneg f0, f0
    stfs f0, 0xc(r22)
lbl_8006D1C4:
    rlwinm. r0, r21, 0, 27, 29
    beq lbl_8006D22C
    lwz r3, 0x0(r23)
    rlwinm. r0, r3, 0, 27, 27
    beq lbl_8006D1E8
    lfs f0, 0x24(r22)
    fneg f0, f0
    stfs f0, 0x24(r22)
    b lbl_8006D214
lbl_8006D1E8:
    rlwinm. r0, r3, 0, 26, 26
    beq lbl_8006D200
    lfs f0, 0x28(r22)
    fneg f0, f0
    stfs f0, 0x28(r22)
    b lbl_8006D214
lbl_8006D200:
    rlwinm. r0, r3, 0, 25, 25
    beq lbl_8006D214
    lfs f0, 0x2c(r22)
    fneg f0, f0
    stfs f0, 0x2c(r22)
lbl_8006D214:
    lwz r0, 0x0(r23)
    rlwinm. r0, r0, 0, 24, 24
    beq lbl_8006D22C
    lfs f0, 0x30(r22)
    fneg f0, f0
    stfs f0, 0x30(r22)
lbl_8006D22C:
    lwz r0, 0x0(r23)
    rlwinm. r0, r0, 0, 19, 19
    beq lbl_8006D294
    rlwinm. r0, r21, 0, 27, 29
    beq lbl_8006D294
    lis r3, lbl_8020A3C0@ha
    lfs f0, 0x24(r22)
    lfs f2, lbl_8020A3C0@l(r3)
    lfs f1, 0x4(r23)
    fsubs f0, f0, f2
    fmadds f0, f1, f0, f2
    stfs f0, 0x24(r22)
    lfs f2, 0x4(r31)
    lfs f0, 0x28(r22)
    fsubs f0, f0, f2
    fmadds f0, f1, f0, f2
    stfs f0, 0x28(r22)
    lfs f2, 0x8(r31)
    lfs f0, 0x2c(r22)
    fsubs f0, f0, f2
    fmadds f0, f1, f0, f2
    stfs f0, 0x2c(r22)
    lfs f1, 0x30(r22)
    lfs f0, 0x4(r23)
    fmuls f0, f1, f0
    stfs f0, 0x30(r22)
lbl_8006D294:
    lis r3, 0x2
    lwz r4, 0x0(r23)
    addi r0, r3, 0x2000
    and. r0, r4, r0
    beq lbl_8006D2CC
    clrlwi. r0, r21, 31
    beq lbl_8006D2CC
    lfs f1, 0xc(r22)
    lfs f0, lbl_8027904C(r2)
    fcmpo cr0, f1, f0
    ble lbl_8006D2CC
    lfs f0, 0x4(r23)
    fmuls f0, f1, f0
    stfs f0, 0xc(r22)
lbl_8006D2CC:
    lwz r0, 0x0(r23)
    rlwinm. r0, r0, 0, 11, 12
    beq lbl_8006D2F0
    clrlwi. r0, r21, 31
    beq lbl_8006D2F0
    lfs f1, 0xc(r22)
    lfs f0, 0x8(r23)
    fsubs f0, f1, f0
    stfs f0, 0xc(r22)
lbl_8006D2F0:
    lis r3, 0x1
    lwz r4, 0x0(r23)
    addi r0, r3, 0x4000
    and. r0, r4, r0
    beq lbl_8006D31C
    clrlwi. r0, r21, 31
    beq lbl_8006D31C
    lfs f1, 0x8(r22)
    lfs f0, 0x8(r23)
    fmuls f0, f1, f0
    stfs f0, 0x8(r22)
lbl_8006D31C:
    lwz r0, 0x0(r23)
    rlwinm. r0, r0, 0, 16, 16
    beq lbl_8006D340
    clrlwi. r0, r21, 31
    beq lbl_8006D340
    lfs f1, 0x4(r22)
    lfs f0, 0x8(r23)
    fmuls f0, f1, f0
    stfs f0, 0x4(r22)
lbl_8006D340:
    lwz r0, 0x0(r23)
    clrlwi. r0, r0, 31
    beq lbl_8006D368
    rlwinm. r0, r21, 0, 27, 29
    beq lbl_8006D368
    lfs f1, lbl_8027905C(r2)
    lfs f0, lbl_8027904C(r2)
    stfs f1, 0x24(r22)
    stfs f0, 0x28(r22)
    stfs f0, 0x2c(r22)
lbl_8006D368:
    lwz r0, 0x0(r22)
    ori r0, r0, 0x1c0
    stw r0, 0x0(r22)
    b lbl_8006D3A8
lbl_8006D378:
    lwz r0, 0x10(r30)
    rlwinm. r0, r0, 0, 30, 30
    beq lbl_8006D3A8
    fmr f2, f31
    lfs f1, 0xc(r20)
    lfs f3, 0x18(r20)
    mr r4, r25
    addi r3, r30, 0x10
    bl fn_8006C958
    lwz r0, 0x0(r22)
    ori r0, r0, 0x1c0
    stw r0, 0x0(r22)
lbl_8006D3A8:
    addi r25, r25, 0x1
    addi r30, r30, 0x30
    cmpwi r25, 0x3
    blt lbl_8006D148
lbl_8006D3B8:
    addi r29, r29, 0xa0
    addi r24, r24, 0x1
lbl_8006D3C0:
    lwz r0, 0x2c(r20)
    cmpw r24, r0
    blt lbl_8006D104
    lfs f1, 0xc(r20)
    lfs f0, 0x10(r20)
    lwz r3, 0x1c(r20)
    fadds f1, f1, f0
    lfs f0, 0xc(r3)
    fcmpo cr0, f1, f0
    cror eq, gt, eq
    bne lbl_8006D3FC
    lwz r0, 0x0(r20)
    ori r0, r0, 0x2
    stw r0, 0x0(r20)
    b lbl_8006D418
lbl_8006D3FC:
    lfs f0, lbl_8027904C(r2)
    fcmpo cr0, f1, f0
    cror eq, lt, eq
    bne lbl_8006D418
    lwz r0, 0x0(r20)
    ori r0, r0, 0x2
    stw r0, 0x0(r20)
lbl_8006D418:
    li r3, 0x1
lbl_8006D41C:
    psq_l f31, 0x48(r1), 0, 0
    lfd f31, 0x40(r1)
    lmw r20, 0x10(r1)
    lwz r0, 0x54(r1)
    mtlr r0
    addi r1, r1, 0x50
    blr
}

asm void fn_8006D438(MotPlayer* p, int x) {
    nofralloc
    li r9, 0x0
    li r12, 0x0
    mr r10, r9
    lis r6, 0x100
    b lbl_8006D558
lbl_8006D44C:
    lwz r4, 0x4(r3)
    li r0, 0x0
    add r11, r4, r9
    stw r6, 0x0(r11)
    stw r0, 0xc(r11)
    lwz r0, 0x2c(r3)
    cmpw r12, r0
    bge lbl_8006D484
    lwz r0, 0x8(r3)
    add r4, r0, r10
    lwz r0, 0xa8(r4)
    cmplwi r0, 0x0
    beq lbl_8006D54C
    stw r4, 0xc(r11)
lbl_8006D484:
    li r0, 0x0
    lis r4, lbl_8020A3CC@ha
    stw r0, 0x10(r11)
    addi r5, r4, lbl_8020A3CC@l
    lis r4, lbl_8020A40C@ha
    lfs f1, lbl_8027904C(r2)
    stw r0, 0x14(r11)
    addi r4, r4, lbl_8020A40C@l
    addi r8, r4, 0x10
    stfs f1, 0x18(r11)
    stw r0, 0x1c(r11)
    stw r0, 0x30(r11)
    lfs f0, 0x0(r5)
    stfs f0, 0x20(r11)
    lfs f0, 0x4(r5)
    stfs f0, 0x24(r11)
    lfs f0, 0x8(r5)
    stfs f0, 0x28(r11)
    lfs f0, 0xc(r5)
    stfs f0, 0x2c(r11)
    stw r4, 0x38(r11)
    stw r0, 0x40(r11)
    stw r0, 0x44(r11)
    stfs f1, 0x48(r11)
    stw r0, 0x4c(r11)
    stw r0, 0x60(r11)
    lfs f0, 0x10(r5)
    stfs f0, 0x50(r11)
    lfs f0, 0x14(r5)
    stfs f0, 0x54(r11)
    lfs f0, 0x18(r5)
    stfs f0, 0x58(r11)
    lfs f0, 0x1c(r5)
    stfs f0, 0x5c(r11)
    stw r8, 0x68(r11)
    addi r8, r8, 0x10
    stw r0, 0x70(r11)
    stw r0, 0x74(r11)
    stfs f1, 0x78(r11)
    stw r0, 0x7c(r11)
    stw r0, 0x90(r11)
    lfs f0, 0x20(r5)
    stfs f0, 0x80(r11)
    lfs f0, 0x24(r5)
    stfs f0, 0x84(r11)
    lfs f0, 0x28(r5)
    stfs f0, 0x88(r11)
    lfs f0, 0x2c(r5)
    stfs f0, 0x8c(r11)
    stw r8, 0x98(r11)
lbl_8006D54C:
    addi r9, r9, 0xa0
    addi r10, r10, 0xb4
    addi r12, r12, 0x1
lbl_8006D558:
    lwz r0, 0x2c(r3)
    cmpw r12, r0
    blt lbl_8006D44C
    blr
}

asm void fn_8006D568() {
    nofralloc
    stwu r1, -0x40(r1)
    mflr r0
    stw r0, 0x44(r1)
    stmw r27, 0x2c(r1)
    mr r27, r3
    lis r3, lbl_8020A3CC@ha
    li r28, 0x0
    addi r31, r3, lbl_8020A3CC@l
    li r30, 0x0
    lwz r0, 0x0(r27)
    ori r0, r0, 0x80
    stw r0, 0x0(r27)
    b lbl_8006D7EC
lbl_8006D59C:
    lwz r0, 0x4(r27)
    add r3, r0, r30
    lwz r29, 0xc(r3)
    cmplwi r29, 0x0
    beq lbl_8006D7E4
    lwz r5, 0x0(r27)
    rlwinm. r0, r5, 0, 23, 23
    beq lbl_8006D5CC
    lwz r4, 0x0(r3)
    clrrwi r0, r5, 24
    and. r0, r4, r0
    beq lbl_8006D7E4
lbl_8006D5CC:
    li r0, 0x3
    mr r5, r3
    lfs f0, lbl_8027904C(r2)
    li r6, 0x0
    mtctr r0
lbl_8006D5E0:
    cmpwi r6, 0x2
    beq lbl_8006D5F0
    bge lbl_8006D664
    b lbl_8006D664
lbl_8006D5F0:
    lwz r0, 0x1c(r5)
    cmplwi r0, 0x0
    beq lbl_8006D618
    lfs f2, lbl_80279060(r2)
    lfs f1, 0x2c(r5)
    fmuls f1, f2, f1
    fctiwz f1, f1
    stfd f1, 0x8(r1)
    lwz r0, 0xc(r1)
    b lbl_8006D634
lbl_8006D618:
    lwz r4, 0x38(r5)
    lfs f2, lbl_80279060(r2)
    lfs f1, 0xc(r4)
    fmuls f1, f2, f1
    fctiwz f1, f1
    stfd f1, 0x10(r1)
    lwz r0, 0x14(r1)
lbl_8006D634:
    slwi r4, r0, 16
    lis r0, 0x4330
    srawi r4, r4, 16
    stw r0, 0x18(r1)
    xoris r0, r4, 0x8000
    lfd f2, lbl_80279068(r2)
    stw r0, 0x1c(r1)
    lfs f3, lbl_80279064(r2)
    lfd f1, 0x18(r1)
    fsubs f1, f1, f2
    fmuls f1, f3, f1
    stfs f1, 0x2c(r5)
lbl_8006D664:
    lwz r0, 0x1c(r5)
    cmplwi r0, 0x0
    beq lbl_8006D680
    lwz r0, 0x10(r5)
    ori r0, r0, 0x3
    stw r0, 0x10(r5)
    b lbl_8006D68C
lbl_8006D680:
    lwz r0, 0x10(r5)
    ori r0, r0, 0x2
    stw r0, 0x10(r5)
lbl_8006D68C:
    li r0, 0x0
    addi r6, r6, 0x1
    stw r0, 0x14(r5)
    stfs f0, 0x18(r5)
    stw r0, 0x1c(r5)
    stw r0, 0x30(r5)
    stw r0, 0x34(r5)
    addi r5, r5, 0x30
    bdnz lbl_8006D5E0
    lwz r0, 0x0(r29)
    clrlwi. r0, r0, 31
    bne lbl_8006D7E4
    lwz r0, 0x0(r27)
    rlwinm. r0, r0, 0, 26, 26
    beq lbl_8006D7E4
    lwz r0, 0x0(r3)
    clrlwi. r0, r0, 31
    beq lbl_8006D7E4
    lwz r0, 0x10(r3)
    lis r4, lbl_8020A3CC@ha
    rlwinm r0, r0, 0, 31, 29
    stw r0, 0x10(r3)
    lwz r0, 0x40(r3)
    rlwinm r0, r0, 0, 31, 29
    stw r0, 0x40(r3)
    lwz r0, 0x70(r3)
    rlwinm r0, r0, 0, 31, 29
    stw r0, 0x70(r3)
    lfsu f0, lbl_8020A3CC@l(r4)
    stfs f0, 0x20(r3)
    lfs f0, 0x4(r31)
    stfs f0, 0x24(r3)
    lfs f0, 0x8(r31)
    stfs f0, 0x28(r3)
    lfs f0, 0xc(r31)
    stfs f0, 0x2c(r3)
    lfs f0, 0x10(r31)
    stfs f0, 0x50(r3)
    lfs f0, 0x14(r31)
    stfs f0, 0x54(r3)
    lfs f0, 0x18(r31)
    stfs f0, 0x58(r3)
    lfs f0, 0x1c(r31)
    stfs f0, 0x5c(r3)
    lfs f0, 0x20(r31)
    stfs f0, 0x80(r3)
    lfs f0, 0x24(r31)
    stfs f0, 0x84(r3)
    lfs f0, 0x28(r31)
    stfs f0, 0x88(r3)
    lfs f0, 0x2c(r31)
    stfs f0, 0x8c(r3)
    lfs f0, 0x0(r4)
    stfs f0, 0x4(r29)
    lfs f0, 0x4(r31)
    stfs f0, 0x8(r29)
    lfs f0, 0x8(r31)
    stfs f0, 0xc(r29)
    lfs f0, 0xc(r31)
    stfs f0, 0x10(r29)
    lfs f0, 0x10(r31)
    stfs f0, 0x14(r29)
    lfs f0, 0x14(r31)
    stfs f0, 0x18(r29)
    lfs f0, 0x18(r31)
    stfs f0, 0x1c(r29)
    lfs f0, 0x1c(r31)
    stfs f0, 0x20(r29)
    lfs f0, 0x20(r31)
    stfs f0, 0x24(r29)
    lfs f0, 0x24(r31)
    stfs f0, 0x28(r29)
    lfs f0, 0x28(r31)
    stfs f0, 0x2c(r29)
    lfs f0, 0x2c(r31)
    stfs f0, 0x30(r29)
    lwz r3, 0x30(r27)
    lwz r4, 0x3c(r27)
    mr r5, r3
    addi r4, r4, 0xd0
    bl PSMTXConcat
    lwz r3, 0x30(r27)
    bl fn_8006D80C
    lwz r0, 0x0(r29)
    rlwinm r0, r0, 0, 28, 26
    stw r0, 0x0(r29)
lbl_8006D7E4:
    addi r30, r30, 0xa0
    addi r28, r28, 0x1
lbl_8006D7EC:
    lwz r0, 0x2c(r27)
    cmpw r28, r0
    blt lbl_8006D59C
    lmw r27, 0x2c(r1)
    lwz r0, 0x44(r1)
    mtlr r0
    addi r1, r1, 0x40
    blr
}

asm void fn_8006D80C() {
    nofralloc
    stwu r1, -0x40(r1)
    mflr r0
    lfs f1, lbl_8027904C(r2)
    stw r0, 0x44(r1)
    lfs f2, lbl_8027905C(r2)
    stw r31, 0x3c(r1)
    mr r31, r3
    lfs f0, 0x4(r3)
    addi r3, r1, 0x14
    stfs f2, 0x20(r1)
    stfs f0, 0x14(r1)
    lfs f0, 0x14(r31)
    stfs f1, 0x24(r1)
    stfs f0, 0x18(r1)
    lfs f0, 0x24(r31)
    stfs f1, 0x28(r1)
    stfs f0, 0x1c(r1)
    lfs f0, 0x8(r31)
    stfs f0, 0x8(r1)
    lfs f0, 0x18(r31)
    stfs f0, 0xc(r1)
    lfs f0, 0x28(r31)
    stfs f0, 0x10(r1)
    bl PSVECMag
    lfs f0, lbl_8027904C(r2)
    fcmpu cr0, f0, f1
    beq lbl_8006D8A8
    lfs f0, lbl_8027905C(r2)
    lfs f2, 0x14(r1)
    fdivs f3, f0, f1
    lfs f1, 0x18(r1)
    lfs f0, 0x1c(r1)
    fmuls f2, f2, f3
    fmuls f1, f1, f3
    fmuls f0, f0, f3
    stfs f2, 0x14(r1)
    stfs f1, 0x18(r1)
    stfs f0, 0x1c(r1)
    b lbl_8006D8EC
lbl_8006D8A8:
    lfs f1, 0x14(r1)
    addi r3, r1, 0x14
    lfs f0, lbl_80279070(r2)
    fadds f0, f1, f0
    stfs f0, 0x14(r1)
    bl PSVECMag
    lfs f0, lbl_8027905C(r2)
    lfs f2, 0x14(r1)
    fdivs f3, f0, f1
    lfs f1, 0x18(r1)
    lfs f0, 0x1c(r1)
    fmuls f2, f2, f3
    fmuls f1, f1, f3
    fmuls f0, f0, f3
    stfs f2, 0x14(r1)
    stfs f1, 0x18(r1)
    stfs f0, 0x1c(r1)
lbl_8006D8EC:
    lfs f6, 0x28(r1)
    addi r3, r1, 0x8
    lfs f5, 0x18(r1)
    lfs f3, 0x14(r1)
    lfs f7, 0x24(r1)
    fmuls f0, f6, f5
    lfs f2, 0x1c(r1)
    lfs f4, 0x20(r1)
    fmuls f1, f7, f3
    fmsubs f0, f7, f2, f0
    fmuls f2, f4, f2
    fmsubs f1, f4, f5, f1
    stfs f0, 0x8(r1)
    fmsubs f0, f6, f3, f2
    stfs f1, 0x10(r1)
    stfs f0, 0xc(r1)
    bl PSVECMag
    lfs f0, lbl_8027904C(r2)
    fcmpu cr0, f0, f1
    beq lbl_8006D96C
    lfs f0, lbl_8027905C(r2)
    lfs f2, 0x8(r1)
    fdivs f3, f0, f1
    lfs f1, 0xc(r1)
    lfs f0, 0x10(r1)
    fmuls f2, f2, f3
    fmuls f1, f1, f3
    fmuls f0, f0, f3
    stfs f2, 0x8(r1)
    stfs f1, 0xc(r1)
    stfs f0, 0x10(r1)
    b lbl_8006D9B0
lbl_8006D96C:
    lfs f1, 0x8(r1)
    addi r3, r1, 0x8
    lfs f0, lbl_80279070(r2)
    fadds f0, f1, f0
    stfs f0, 0x8(r1)
    bl PSVECMag
    lfs f0, lbl_8027905C(r2)
    lfs f2, 0x8(r1)
    fdivs f3, f0, f1
    lfs f1, 0xc(r1)
    lfs f0, 0x10(r1)
    fmuls f2, f2, f3
    fmuls f1, f1, f3
    fmuls f0, f0, f3
    stfs f2, 0x8(r1)
    stfs f1, 0xc(r1)
    stfs f0, 0x10(r1)
lbl_8006D9B0:
    lfs f0, 0x20(r1)
    lfs f1, 0x24(r1)
    stfs f0, 0x0(r31)
    lfs f0, 0x28(r1)
    stfs f1, 0x10(r31)
    stfs f0, 0x20(r31)
    lfs f0, 0x14(r1)
    stfs f0, 0x4(r31)
    lfs f0, 0x18(r1)
    stfs f0, 0x14(r31)
    lfs f0, 0x1c(r1)
    stfs f0, 0x24(r31)
    lfs f0, 0x8(r1)
    stfs f0, 0x8(r31)
    lfs f0, 0xc(r1)
    stfs f0, 0x18(r31)
    lfs f0, 0x10(r1)
    stfs f0, 0x28(r31)
    lwz r31, 0x3c(r1)
    lwz r0, 0x44(r1)
    mtlr r0
    addi r1, r1, 0x40
    blr
}

asm void animation_parse() {
    nofralloc
    stwu r1, -0x20(r1)
    lwz r5, 0x1c(r3)
    cmplwi r5, 0x0
    bne lbl_8006DA24
    li r3, 0x0
    b lbl_8006DFDC
lbl_8006DA24:
    lwz r0, 0x0(r3)
    rlwinm. r0, r0, 0, 29, 29
    beq lbl_8006DA38
    lwz r9, 0x28(r3)
    b lbl_8006DA3C
lbl_8006DA38:
    lwz r9, 0x24(r3)
lbl_8006DA3C:
    lis r4, lbl_8020A3C0@ha
    lwz r7, 0x4(r5)
    addi r4, r4, lbl_8020A3C0@l
    li r8, 0x0
    b lbl_8006DE84
lbl_8006DA50:
    lha r12, 0x4(r7)
    cmpwi r12, 0x0
    blt lbl_8006DE7C
    cmplwi r9, 0x0
    beq lbl_8006DA84
    lha r0, 0x0(r9)
    cmpw r12, r0
    bge lbl_8006DA84
    slwi r5, r12, 1
    addi r0, r5, 0x2
    lhax r12, r9, r0
    cmpwi r12, 0x0
    blt lbl_8006DE7C
lbl_8006DA84:
    lwz r0, 0x2c(r3)
    cmpw r12, r0
    bge lbl_8006DE7C
    lwz r11, 0x0(r3)
    mulli r5, r12, 0xa0
    lwz r6, 0x4(r3)
    rlwinm. r0, r11, 0, 23, 23
    add r5, r6, r5
    beq lbl_8006DAB8
    lwz r6, 0x0(r5)
    clrrwi r0, r11, 24
    and. r0, r6, r0
    beq lbl_8006DE7C
lbl_8006DAB8:
    mulli r0, r12, 0xb4
    lwz r6, 0x8(r3)
    add r6, r6, r0
    lwz r0, 0xa8(r6)
    cmplwi r0, 0x0
    beq lbl_8006DE7C
    stw r6, 0xc(r5)
    lwz r0, 0x0(r7)
    rlwinm. r11, r0, 0, 6, 6
    beq lbl_8006DB44
    clrlwi. r11, r0, 31
    beq lbl_8006DB00
    lis r11, fn_8006CE8C@ha
    addi r10, r5, 0x10
    addi r12, r11, fn_8006CE8C@l
    li r11, 0x8
    stw r12, 0x30(r5)
    stw r11, 0x34(r5)
lbl_8006DB00:
    rlwinm. r11, r0, 0, 30, 30
    beq lbl_8006DB20
    lis r11, fn_8006CE8C@ha
    addi r10, r5, 0x40
    addi r12, r11, fn_8006CE8C@l
    li r11, 0x8
    stw r12, 0x60(r5)
    stw r11, 0x64(r5)
lbl_8006DB20:
    rlwinm. r11, r0, 0, 27, 29
    beq lbl_8006DBAC
    lis r11, fn_8006CE8C@ha
    addi r10, r5, 0x70
    addi r12, r11, fn_8006CE8C@l
    li r11, 0x8
    stw r12, 0x90(r5)
    stw r11, 0x94(r5)
    b lbl_8006DBAC
lbl_8006DB44:
    rlwinm. r11, r0, 0, 5, 5
    beq lbl_8006DBAC
    clrlwi. r11, r0, 31
    beq lbl_8006DB6C
    lis r11, fn_8006CE88@ha
    addi r10, r5, 0x10
    addi r12, r11, fn_8006CE88@l
    li r11, 0x28
    stw r12, 0x30(r5)
    stw r11, 0x34(r5)
lbl_8006DB6C:
    rlwinm. r11, r0, 0, 30, 30
    beq lbl_8006DB8C
    lis r11, fn_8006CE88@ha
    addi r10, r5, 0x40
    addi r12, r11, fn_8006CE88@l
    li r11, 0x28
    stw r12, 0x60(r5)
    stw r11, 0x64(r5)
lbl_8006DB8C:
    rlwinm. r11, r0, 0, 27, 29
    beq lbl_8006DBAC
    lis r11, fn_8006CE88@ha
    addi r10, r5, 0x70
    addi r12, r11, fn_8006CE88@l
    li r11, 0x28
    stw r12, 0x90(r5)
    stw r11, 0x94(r5)
lbl_8006DBAC:
    stw r7, 0xc(r10)
    clrlwi. r11, r0, 31
    lwz r11, 0x0(r10)
    clrrwi r11, r11, 1
    stw r11, 0x0(r10)
    beq lbl_8006DCDC
    addi r11, r6, 0x4
    stw r11, 0x28(r10)
    lwz r11, 0x0(r10)
    rlwinm. r11, r11, 0, 30, 30
    beq lbl_8006DCDC
    lwz r11, 0x28(r10)
    lfs f0, 0x0(r11)
    stfs f0, 0x10(r10)
    lfs f0, 0x4(r11)
    stfs f0, 0x14(r10)
    lfs f0, 0x8(r11)
    stfs f0, 0x18(r10)
    lfs f0, 0xc(r11)
    stfs f0, 0x1c(r10)
    lwz r11, 0x0(r3)
    rlwinm. r11, r11, 0, 29, 29
    beq lbl_8006DC50
    lwz r12, 0x0(r5)
    rlwinm. r11, r12, 0, 23, 23
    beq lbl_8006DC24
    lfs f0, 0x10(r10)
    fneg f0, f0
    stfs f0, 0x10(r10)
    b lbl_8006DC50
lbl_8006DC24:
    rlwinm. r11, r12, 0, 22, 22
    beq lbl_8006DC3C
    lfs f0, 0x14(r10)
    fneg f0, f0
    stfs f0, 0x14(r10)
    b lbl_8006DC50
lbl_8006DC3C:
    rlwinm. r11, r12, 0, 21, 21
    beq lbl_8006DC50
    lfs f0, 0x18(r10)
    fneg f0, f0
    stfs f0, 0x18(r10)
lbl_8006DC50:
    lis r11, 0x2
    lwz r12, 0x0(r5)
    addi r11, r11, 0x2000
    and. r11, r12, r11
    beq lbl_8006DC80
    lfs f1, 0x18(r10)
    lfs f0, lbl_8027904C(r2)
    fcmpo cr0, f1, f0
    ble lbl_8006DC80
    lfs f0, 0x4(r5)
    fdivs f0, f1, f0
    stfs f0, 0x18(r10)
lbl_8006DC80:
    lwz r11, 0x0(r5)
    rlwinm. r11, r11, 0, 11, 12
    beq lbl_8006DC9C
    lfs f1, 0x18(r10)
    lfs f0, 0x8(r5)
    fadds f0, f1, f0
    stfs f0, 0x18(r10)
lbl_8006DC9C:
    lis r11, 0x1
    lwz r12, 0x0(r5)
    addi r11, r11, 0x4000
    and. r11, r12, r11
    beq lbl_8006DCC0
    lfs f1, 0x14(r10)
    lfs f0, 0x8(r5)
    fdivs f0, f1, f0
    stfs f0, 0x14(r10)
lbl_8006DCC0:
    lwz r11, 0x0(r5)
    rlwinm. r11, r11, 0, 16, 16
    beq lbl_8006DCDC
    lfs f1, 0x10(r10)
    lfs f0, 0x8(r5)
    fdivs f0, f1, f0
    stfs f0, 0x10(r10)
lbl_8006DCDC:
    rlwinm. r11, r0, 0, 30, 30
    beq lbl_8006DD1C
    addi r11, r6, 0x14
    stw r11, 0x28(r10)
    lwz r11, 0x0(r10)
    rlwinm. r11, r11, 0, 30, 30
    beq lbl_8006DD1C
    lwz r11, 0x28(r10)
    lfs f0, 0x0(r11)
    stfs f0, 0x10(r10)
    lfs f0, 0x4(r11)
    stfs f0, 0x14(r10)
    lfs f0, 0x8(r11)
    stfs f0, 0x18(r10)
    lfs f0, 0xc(r11)
    stfs f0, 0x1c(r10)
lbl_8006DD1C:
    rlwinm. r0, r0, 0, 27, 29
    beq lbl_8006DE7C
    addi r0, r6, 0x24
    stw r0, 0x28(r10)
    lwz r0, 0x0(r10)
    rlwinm. r0, r0, 0, 30, 30
    beq lbl_8006DE7C
    lwz r6, 0x28(r10)
    lfs f0, 0x0(r6)
    stfs f0, 0x10(r10)
    lfs f0, 0x4(r6)
    stfs f0, 0x14(r10)
    lfs f0, 0x8(r6)
    stfs f0, 0x18(r10)
    lfs f0, 0xc(r6)
    stfs f0, 0x1c(r10)
    lwz r0, 0x0(r3)
    rlwinm. r0, r0, 0, 29, 29
    beq lbl_8006DDC8
    lwz r6, 0x0(r5)
    rlwinm. r0, r6, 0, 27, 27
    beq lbl_8006DD84
    lfs f0, 0x10(r10)
    fneg f0, f0
    stfs f0, 0x10(r10)
    b lbl_8006DDB0
lbl_8006DD84:
    rlwinm. r0, r6, 0, 26, 26
    beq lbl_8006DD9C
    lfs f0, 0x14(r10)
    fneg f0, f0
    stfs f0, 0x14(r10)
    b lbl_8006DDB0
lbl_8006DD9C:
    rlwinm. r0, r6, 0, 25, 25
    beq lbl_8006DDB0
    lfs f0, 0x18(r10)
    fneg f0, f0
    stfs f0, 0x18(r10)
lbl_8006DDB0:
    lwz r0, 0x0(r5)
    rlwinm. r0, r0, 0, 24, 24
    beq lbl_8006DDC8
    lfs f0, 0x1c(r10)
    fneg f0, f0
    stfs f0, 0x1c(r10)
lbl_8006DDC8:
    lwz r0, 0x0(r5)
    rlwinm. r0, r0, 0, 19, 19
    beq lbl_8006DE34
    lfs f2, lbl_8027905C(r2)
    lis r6, lbl_8020A3C0@ha
    lfs f0, 0x4(r5)
    lfs f3, lbl_8020A3C0@l(r6)
    fdivs f1, f2, f0
    lfs f0, 0x10(r10)
    fsubs f0, f0, f3
    fmadds f0, f1, f0, f3
    stfs f0, 0x10(r10)
    lfs f3, 0x4(r4)
    lfs f0, 0x14(r10)
    fsubs f0, f0, f3
    fmadds f0, f1, f0, f3
    stfs f0, 0x14(r10)
    lfs f3, 0x8(r4)
    lfs f0, 0x18(r10)
    fsubs f0, f0, f3
    fmadds f0, f1, f0, f3
    stfs f0, 0x18(r10)
    lfs f0, 0x4(r5)
    lfs f1, 0x1c(r10)
    fdivs f0, f2, f0
    fmuls f0, f1, f0
    stfs f0, 0x1c(r10)
lbl_8006DE34:
    lfs f1, lbl_80279060(r2)
    lis r0, 0x4330
    lfs f0, 0x1c(r10)
    stw r0, 0x10(r1)
    fmuls f0, f1, f0
    lfd f1, lbl_80279068(r2)
    lfs f2, lbl_80279064(r2)
    fctiwz f0, f0
    stfd f0, 0x8(r1)
    lwz r0, 0xc(r1)
    slwi r0, r0, 16
    srawi r0, r0, 16
    xoris r0, r0, 0x8000
    stw r0, 0x14(r1)
    lfd f0, 0x10(r1)
    fsubs f0, f0, f1
    fmuls f0, f2, f0
    stfs f0, 0x1c(r10)
lbl_8006DE7C:
    addi r8, r8, 0x1
    addi r7, r7, 0x20
lbl_8006DE84:
    lwz r5, 0x1c(r3)
    lha r0, 0x2(r5)
    cmpw r8, r0
    blt lbl_8006DA50
    li r6, 0x0
    li r4, 0x0
    mr r7, r6
    b lbl_8006DFCC
lbl_8006DEA4:
    lwz r0, 0x4(r3)
    add r9, r0, r6
    lwz r0, 0xc(r9)
    cmplwi r0, 0x0
    beq lbl_8006DFC0
    lwz r8, 0x0(r3)
    rlwinm. r0, r8, 0, 23, 23
    beq lbl_8006DED4
    lwz r5, 0x0(r9)
    clrrwi r0, r8, 24
    and. r0, r5, r0
    beq lbl_8006DFC0
lbl_8006DED4:
    lwz r5, 0x8(r3)
    li r0, 0x3
    li r10, 0x0
    add r8, r5, r7
    mtctr r0
lbl_8006DEE8:
    lwz r5, 0x10(r9)
    clrlwi. r0, r5, 31
    beq lbl_8006DFB4
    clrrwi r0, r5, 1
    cmpwi r10, 0x1
    stw r0, 0x10(r9)
    beq lbl_8006DF2C
    bge lbl_8006DF14
    cmpwi r10, 0x0
    bge lbl_8006DF20
    b lbl_8006DF40
lbl_8006DF14:
    cmpwi r10, 0x3
    bge lbl_8006DF40
    b lbl_8006DF38
lbl_8006DF20:
    addi r0, r8, 0x4
    stw r0, 0x38(r9)
    b lbl_8006DF40
lbl_8006DF2C:
    addi r0, r8, 0x14
    stw r0, 0x38(r9)
    b lbl_8006DF40
lbl_8006DF38:
    addi r0, r8, 0x24
    stw r0, 0x38(r9)
lbl_8006DF40:
    lwz r5, 0x38(r9)
    cmpwi r10, 0x2
    lfs f0, 0x0(r5)
    stfs f0, 0x20(r9)
    lfs f0, 0x4(r5)
    stfs f0, 0x24(r9)
    lfs f0, 0x8(r5)
    stfs f0, 0x28(r9)
    lfs f0, 0xc(r5)
    stfs f0, 0x2c(r9)
    bne lbl_8006DFB4
    lfs f1, lbl_80279060(r2)
    lis r0, 0x4330
    lfs f0, 0x2c(r9)
    stw r0, 0x8(r1)
    fmuls f0, f1, f0
    lfd f1, lbl_80279068(r2)
    lfs f2, lbl_80279064(r2)
    fctiwz f0, f0
    stfd f0, 0x10(r1)
    lwz r0, 0x14(r1)
    slwi r0, r0, 16
    srawi r0, r0, 16
    xoris r0, r0, 0x8000
    stw r0, 0xc(r1)
    lfd f0, 0x8(r1)
    fsubs f0, f0, f1
    fmuls f0, f2, f0
    stfs f0, 0x2c(r9)
lbl_8006DFB4:
    addi r9, r9, 0x30
    addi r10, r10, 0x1
    bdnz lbl_8006DEE8
lbl_8006DFC0:
    addi r6, r6, 0xa0
    addi r7, r7, 0xb4
    addi r4, r4, 0x1
lbl_8006DFCC:
    lwz r0, 0x2c(r3)
    cmpw r4, r0
    blt lbl_8006DEA4
    li r3, 0x1
lbl_8006DFDC:
    addi r1, r1, 0x20
    blr
}

asm void fn_8006DFE4() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    cmplwi r4, 0x0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r3
    bne lbl_8006E008
    li r3, 0x0
    b lbl_8006E09C
lbl_8006E008:
    li r0, 0x0
    stw r0, 0x1c(r31)
    lha r3, 0x4(r4)
    cmpw r5, r3
    blt lbl_8006E02C
    lha r0, 0x6(r4)
    add r0, r3, r0
    cmpw r5, r0
    blt lbl_8006E034
lbl_8006E02C:
    li r3, 0x0
    b lbl_8006E09C
lbl_8006E034:
    subf r0, r3, r5
    lwz r3, 0x8(r4)
    slwi r0, r0, 2
    lwzx r0, r3, r0
    cmplwi r0, 0x0
    bne lbl_8006E054
    li r3, 0x0
    b lbl_8006E09C
lbl_8006E054:
    lfs f0, lbl_8027904C(r2)
    stw r0, 0x1c(r31)
    fcmpu cr0, f0, f1
    stw r5, 0x20(r31)
    bne lbl_8006E078
    lwz r3, 0x1c(r31)
    lfs f0, 0x8(r3)
    stfs f0, 0x14(r31)
    b lbl_8006E07C
lbl_8006E078:
    stfs f1, 0x14(r31)
lbl_8006E07C:
    mr r3, r31
    li r4, 0x0
    bl fn_8006D568
    lwz r0, 0x0(r31)
    mr r3, r31
    rlwinm r0, r0, 0, 31, 29
    stw r0, 0x0(r31)
    bl animation_parse
lbl_8006E09C:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_8006E0B0() {
    nofralloc
    cmplwi r4, 0x0
    bne lbl_8006E0C0
    li r3, 0x0
    blr
lbl_8006E0C0:
    li r0, 0x0
    stw r0, 0x1c(r3)
    lha r3, 0x4(r4)
    cmpw r5, r3
    blt lbl_8006E0E4
    lha r0, 0x6(r4)
    add r0, r3, r0
    cmpw r5, r0
    blt lbl_8006E0EC
lbl_8006E0E4:
    li r3, 0x0
    blr
lbl_8006E0EC:
    subf r0, r3, r5
    lwz r3, 0x8(r4)
    slwi r0, r0, 2
    lwzx r3, r3, r0
    neg r0, r3
    or r0, r0, r3
    srwi r3, r0, 31
    blr
}

asm void fn_8006E10C() {
    nofralloc
    cmplwi r3, 0x0
    bne lbl_8006E11C
    li r3, 0x0
    blr
lbl_8006E11C:
    lha r5, 0x4(r3)
    cmpw r4, r5
    blt lbl_8006E138
    lha r0, 0x6(r3)
    add r0, r5, r0
    cmpw r4, r0
    blt lbl_8006E140
lbl_8006E138:
    li r3, 0x0
    blr
lbl_8006E140:
    subf r0, r5, r4
    lwz r3, 0x8(r3)
    slwi r0, r0, 2
    lwzx r3, r3, r0
    blr
}

asm void fn_8006E154(MotPlayer* p, int mode) {
    nofralloc
    cmpwi r4, 0x1
    lis r4, lbl_8020A3C0@ha
    addi r5, r4, lbl_8020A3C0@l
    beq lbl_8006E184
    lwz r0, 0x2c(r3)
    cmpwi r0, 0x5a
    bltlr
    addi r4, r5, 0x8c
    addi r0, r5, 0x144
    stw r4, 0x24(r3)
    stw r0, 0x28(r3)
    b lbl_8006E228
lbl_8006E184:
    lwz r0, 0x2c(r3)
    cmpwi r0, 0x87
    bltlr
    addi r0, r5, 0x1fc
    lis r4, 0x100
    stw r0, 0x24(r3)
    addi r5, r5, 0x310
    addi r0, r4, 0x4c0
    stw r5, 0x28(r3)
    lwz r4, 0x4(r3)
    stw r0, 0x4b00(r4)
    lwz r4, 0x4(r3)
    stw r0, 0x4ba0(r4)
    lwz r4, 0x4(r3)
    stw r0, 0x4c40(r4)
    lwz r4, 0x4(r3)
    stw r0, 0x4ce0(r4)
    lwz r4, 0x4(r3)
    stw r0, 0x4d80(r4)
    lwz r4, 0x4(r3)
    stw r0, 0x4e20(r4)
    lwz r4, 0x4(r3)
    stw r0, 0x4ec0(r4)
    lwz r4, 0x4(r3)
    stw r0, 0x4f60(r4)
    lwz r4, 0x4(r3)
    stw r0, 0x5000(r4)
    lwz r4, 0x4(r3)
    stw r0, 0x50a0(r4)
    lwz r4, 0x4(r3)
    stw r0, 0x5140(r4)
    lwz r4, 0x4(r3)
    stw r0, 0x51e0(r4)
    lwz r4, 0x4(r3)
    stw r0, 0x5280(r4)
    lwz r4, 0x4(r3)
    stw r0, 0x5320(r4)
    lwz r4, 0x4(r3)
    stw r0, 0x53c0(r4)
    lwz r4, 0x4(r3)
    stw r0, 0x5460(r4)
lbl_8006E228:
    lis r6, 0x100
    lwz r5, 0x4(r3)
    addi r0, r6, 0x44c1
    lis r4, 0x200
    stw r0, 0x0(r5)
    addi r5, r6, 0x2140
    lfs f0, lbl_8027905C(r2)
    addi r0, r6, 0x4c0
    lwz r7, 0x4(r3)
    addi r6, r4, 0x4c0
    stfs f0, 0x8(r7)
    lwz r4, 0x4(r3)
    stw r5, 0xa0(r4)
    lwz r4, 0x4(r3)
    stfs f0, 0xa4(r4)
    lwz r4, 0x4(r3)
    stw r0, 0x140(r4)
    lwz r4, 0x4(r3)
    stw r0, 0x1e0(r4)
    lwz r4, 0x4(r3)
    stw r0, 0x280(r4)
    lwz r4, 0x4(r3)
    stw r0, 0x320(r4)
    lwz r4, 0x4(r3)
    stw r0, 0x3c0(r4)
    lwz r4, 0x4(r3)
    stw r0, 0x460(r4)
    lwz r4, 0x4(r3)
    stw r0, 0x500(r4)
    lwz r4, 0x4(r3)
    stw r0, 0x5a0(r4)
    lwz r4, 0x4(r3)
    stw r0, 0x640(r4)
    lwz r4, 0x4(r3)
    stw r0, 0x6e0(r4)
    lwz r4, 0x4(r3)
    stw r0, 0x780(r4)
    lwz r4, 0x4(r3)
    stw r0, 0x820(r4)
    lwz r4, 0x4(r3)
    stw r0, 0x8c0(r4)
    lwz r4, 0x4(r3)
    stw r0, 0x960(r4)
    lwz r4, 0x4(r3)
    stw r0, 0xa00(r4)
    lwz r4, 0x4(r3)
    stw r0, 0xaa0(r4)
    lwz r4, 0x4(r3)
    stw r0, 0xb40(r4)
    lwz r4, 0x4(r3)
    stw r0, 0xbe0(r4)
    lwz r4, 0x4(r3)
    stw r0, 0xc80(r4)
    lwz r4, 0x4(r3)
    stw r6, 0x2580(r4)
    lwz r4, 0x4(r3)
    stw r6, 0x2620(r4)
    lwz r4, 0x4(r3)
    stw r6, 0x26c0(r4)
    lwz r5, 0x4(r3)
    lis r4, 0x400
    addi r0, r4, 0x4c0
    stw r6, 0x2760(r5)
    lwz r4, 0x4(r3)
    stw r6, 0x2800(r4)
    lwz r4, 0x4(r3)
    stw r6, 0x28a0(r4)
    lwz r4, 0x4(r3)
    stw r6, 0x2940(r4)
    lwz r4, 0x4(r3)
    stw r6, 0x29e0(r4)
    lwz r4, 0x4(r3)
    stw r6, 0x2a80(r4)
    lwz r4, 0x4(r3)
    stw r6, 0x2b20(r4)
    lwz r4, 0x4(r3)
    stw r6, 0x2bc0(r4)
    lwz r4, 0x4(r3)
    stw r6, 0x2c60(r4)
    lwz r4, 0x4(r3)
    stw r6, 0x2d00(r4)
    lwz r4, 0x4(r3)
    stw r6, 0x2da0(r4)
    lwz r4, 0x4(r3)
    stw r6, 0x2e40(r4)
    lwz r4, 0x4(r3)
    stw r0, 0x2ee0(r4)
    lwz r4, 0x4(r3)
    stw r0, 0x2f80(r4)
    lwz r4, 0x4(r3)
    stw r0, 0x3020(r4)
    lwz r4, 0x4(r3)
    stw r0, 0x30c0(r4)
    lwz r4, 0x4(r3)
    stw r0, 0x3160(r4)
    lwz r4, 0x4(r3)
    stw r0, 0x3200(r4)
    lwz r4, 0x4(r3)
    stw r0, 0x32a0(r4)
    lwz r4, 0x4(r3)
    stw r0, 0x3340(r4)
    lwz r4, 0x4(r3)
    stw r0, 0x33e0(r4)
    lwz r4, 0x4(r3)
    stw r0, 0x3480(r4)
    lwz r4, 0x4(r3)
    stw r0, 0x3520(r4)
    lwz r4, 0x4(r3)
    stw r0, 0x35c0(r4)
    lwz r4, 0x4(r3)
    stw r0, 0x3660(r4)
    lwz r4, 0x4(r3)
    stw r0, 0x3700(r4)
    lwz r3, 0x4(r3)
    stw r0, 0x37a0(r3)
    blr
}

asm void fn_8006E3F8() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    li r31, 0x0
    stw r30, 0x18(r1)
    li r30, 0x0
    stw r29, 0x14(r1)
    mr r29, r4
    stw r28, 0x10(r1)
    mr r28, r3
    b lbl_8006E450
lbl_8006E428:
    lwz r3, 0x34(r28)
    mr r4, r29
    lwzx r3, r3, r31
    bl fn_8006E10C
    cmplwi r3, 0x0
    beq lbl_8006E448
    li r3, 0x1
    b lbl_8006E460
lbl_8006E448:
    addi r31, r31, 0x4
    addi r30, r30, 0x1
lbl_8006E450:
    lwz r0, 0x38(r28)
    cmpw r30, r0
    blt lbl_8006E428
    li r3, 0x0
lbl_8006E460:
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    lwz r28, 0x10(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_8006E480() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stmw r27, 0xc(r1)
    mr r27, r5
    mr r28, r7
    mr r31, r4
    mr r30, r3
    li r29, 0x0
    b lbl_8006E4C4
lbl_8006E4A8:
    mr r3, r30
    mr r4, r31
    mr r5, r28
    bl fn_8006E4E0
    addi r31, r31, 0x40
    addi r30, r30, 0x40
    addi r29, r29, 0x1
lbl_8006E4C4:
    cmpw r29, r27
    blt lbl_8006E4A8
    lmw r27, 0xc(r1)
    lwz r0, 0x24(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_8006E4E0() {
    nofralloc
    stwu r1, -0x10(r1)
    stw r31, 0xc(r1)
    stw r30, 0x8(r1)
    lwz r0, 0x0(r4)
    stw r0, 0x0(r3)
    lfs f0, 0xc(r4)
    stfs f0, 0xc(r3)
    lfs f0, 0x18(r4)
    stfs f0, 0x18(r3)
    lfs f0, 0x10(r4)
    stfs f0, 0x10(r3)
    lfs f0, 0x14(r4)
    stfs f0, 0x14(r3)
    lwz r0, 0x1c(r4)
    stw r0, 0x1c(r3)
    lwz r0, 0x20(r4)
    stw r0, 0x20(r3)
    lwz r0, 0x1c(r3)
    cmplwi r0, 0x0
    bne lbl_8006E538
    li r3, 0x0
    b lbl_8006E8C8
lbl_8006E538:
    li r31, 0x0
    li r9, 0x0
    b lbl_8006E670
lbl_8006E544:
    lwz r8, 0x0(r3)
    lwz r7, 0x4(r3)
    lwz r6, 0x4(r4)
    rlwinm. r0, r8, 0, 23, 23
    add r7, r7, r9
    add r10, r6, r9
    beq lbl_8006E570
    lwz r6, 0x0(r7)
    clrrwi r0, r8, 24
    and. r0, r6, r0
    beq lbl_8006E668
lbl_8006E570:
    lwz r0, 0xc(r7)
    cmplwi r0, 0x0
    beq lbl_8006E668
    cmpw r31, r5
    lfs f0, lbl_8027904C(r2)
    mr r8, r10
    bge lbl_8006E5F0
    li r0, 0x3
    mtctr r0
    li r0, 0x0
lbl_8006E598:
    lwz r6, 0x10(r8)
    addi r12, r8, 0x10
    addi r11, r7, 0x10
    stw r6, 0x10(r7)
    lfs f1, 0x20(r8)
    stfs f1, 0x20(r7)
    lfs f1, 0x24(r8)
    stfs f1, 0x24(r7)
    lfs f1, 0x28(r8)
    stfs f1, 0x28(r7)
    lfs f1, 0x2c(r8)
    addi r8, r8, 0x30
    stfs f1, 0x2c(r7)
    stw r0, 0x10(r7)
    stw r0, 0x14(r7)
    stfs f0, 0x18(r7)
    stw r0, 0x1c(r7)
    stw r0, 0x30(r7)
    stw r0, 0x34(r7)
    addi r7, r7, 0x30
    bdnz lbl_8006E598
    b lbl_8006E668
lbl_8006E5F0:
    lwz r6, 0x10(r7)
    li r0, 0x0
    addi r11, r7, 0x70
    addi r12, r10, 0x70
    ori r6, r6, 0x2
    stw r6, 0x10(r7)
    stw r0, 0x10(r7)
    stw r0, 0x14(r7)
    stfs f0, 0x18(r7)
    stw r0, 0x1c(r7)
    stw r0, 0x30(r7)
    stw r0, 0x34(r7)
    lwz r6, 0x40(r7)
    ori r6, r6, 0x2
    stw r6, 0x40(r7)
    stw r0, 0x40(r7)
    stw r0, 0x44(r7)
    stfs f0, 0x48(r7)
    stw r0, 0x4c(r7)
    stw r0, 0x60(r7)
    stw r0, 0x64(r7)
    lwz r6, 0x70(r7)
    ori r6, r6, 0x2
    stw r6, 0x70(r7)
    stw r0, 0x70(r7)
    stw r0, 0x74(r7)
    stfs f0, 0x78(r7)
    stw r0, 0x7c(r7)
    stw r0, 0x90(r7)
    stw r0, 0x94(r7)
lbl_8006E668:
    addi r9, r9, 0xa0
    addi r31, r31, 0x1
lbl_8006E670:
    lwz r0, 0x2c(r3)
    cmpw r31, r0
    blt lbl_8006E544
    lwz r0, 0x0(r3)
    rlwinm. r0, r0, 0, 29, 29
    beq lbl_8006E690
    lwz r10, 0x28(r3)
    b lbl_8006E694
lbl_8006E690:
    lwz r10, 0x24(r3)
lbl_8006E694:
    lwz r5, 0x1c(r3)
    li r9, 0x0
    lwz r8, 0x4(r5)
    b lbl_8006E8B4
lbl_8006E6A4:
    lha r30, 0x4(r8)
    cmpwi r30, 0x0
    blt lbl_8006E8AC
    cmplwi r10, 0x0
    beq lbl_8006E6D8
    lha r0, 0x0(r10)
    cmpw r30, r0
    bge lbl_8006E6D8
    slwi r5, r30, 1
    addi r0, r5, 0x2
    lhax r30, r10, r0
    cmpwi r30, 0x0
    blt lbl_8006E8AC
lbl_8006E6D8:
    lwz r0, 0x2c(r3)
    cmpw r30, r0
    bge lbl_8006E8AC
    lwz r31, 0x0(r3)
    mulli r7, r30, 0xa0
    lwz r5, 0x4(r3)
    lwz r6, 0x4(r4)
    rlwinm. r0, r31, 0, 23, 23
    add r5, r5, r7
    add r6, r6, r7
    beq lbl_8006E714
    lwz r7, 0x0(r5)
    clrrwi r0, r31, 24
    and. r0, r7, r0
    beq lbl_8006E8AC
lbl_8006E714:
    mulli r0, r30, 0xb4
    lwz r7, 0x8(r3)
    add r7, r7, r0
    lwz r0, 0xa8(r7)
    cmplwi r0, 0x0
    beq lbl_8006E8AC
    stw r7, 0xc(r5)
    lwz r0, 0x0(r8)
    rlwinm. r31, r0, 0, 6, 6
    beq lbl_8006E7AC
    clrlwi. r31, r0, 31
    beq lbl_8006E760
    lis r12, fn_8006CE8C@ha
    addi r11, r5, 0x10
    addi r12, r12, fn_8006CE8C@l
    li r31, 0x8
    stw r12, 0x30(r5)
    addi r12, r6, 0x10
    stw r31, 0x34(r5)
lbl_8006E760:
    rlwinm. r31, r0, 0, 30, 30
    beq lbl_8006E784
    lis r12, fn_8006CE8C@ha
    addi r11, r5, 0x40
    addi r12, r12, fn_8006CE8C@l
    li r31, 0x8
    stw r12, 0x60(r5)
    addi r12, r6, 0x40
    stw r31, 0x64(r5)
lbl_8006E784:
    rlwinm. r31, r0, 0, 27, 29
    beq lbl_8006E820
    lis r12, fn_8006CE8C@ha
    addi r11, r5, 0x70
    addi r12, r12, fn_8006CE8C@l
    li r31, 0x8
    stw r12, 0x90(r5)
    addi r12, r6, 0x70
    stw r31, 0x94(r5)
    b lbl_8006E820
lbl_8006E7AC:
    rlwinm. r31, r0, 0, 5, 5
    beq lbl_8006E820
    clrlwi. r31, r0, 31
    beq lbl_8006E7D8
    lis r12, fn_8006CE88@ha
    addi r11, r5, 0x10
    addi r12, r12, fn_8006CE88@l
    li r31, 0x28
    stw r12, 0x30(r5)
    addi r12, r6, 0x10
    stw r31, 0x34(r5)
lbl_8006E7D8:
    rlwinm. r31, r0, 0, 30, 30
    beq lbl_8006E7FC
    lis r12, fn_8006CE88@ha
    addi r11, r5, 0x40
    addi r12, r12, fn_8006CE88@l
    li r31, 0x28
    stw r12, 0x60(r5)
    addi r12, r6, 0x40
    stw r31, 0x64(r5)
lbl_8006E7FC:
    rlwinm. r31, r0, 0, 27, 29
    beq lbl_8006E820
    lis r12, fn_8006CE88@ha
    addi r11, r5, 0x70
    addi r12, r12, fn_8006CE88@l
    li r31, 0x28
    stw r12, 0x90(r5)
    addi r12, r6, 0x70
    stw r31, 0x94(r5)
lbl_8006E820:
    stw r8, 0xc(r11)
    clrlwi. r31, r0, 31
    lwz r31, 0x0(r12)
    stw r31, 0x0(r11)
    lwz r31, 0x4(r12)
    stw r31, 0x4(r11)
    lfs f0, 0x8(r12)
    stfs f0, 0x8(r11)
    beq lbl_8006E84C
    addi r31, r7, 0x4
    stw r31, 0x28(r11)
lbl_8006E84C:
    rlwinm. r31, r0, 0, 30, 30
    beq lbl_8006E85C
    addi r31, r7, 0x14
    stw r31, 0x28(r11)
lbl_8006E85C:
    rlwinm. r0, r0, 0, 27, 29
    beq lbl_8006E86C
    addi r0, r7, 0x24
    stw r0, 0x28(r11)
lbl_8006E86C:
    lfs f0, 0x10(r12)
    stfs f0, 0x10(r11)
    lfs f0, 0x14(r12)
    stfs f0, 0x14(r11)
    lfs f0, 0x18(r12)
    stfs f0, 0x18(r11)
    lfs f0, 0x1c(r12)
    stfs f0, 0x1c(r11)
    lwz r0, 0x0(r5)
    rlwinm r0, r0, 0, 19, 17
    stw r0, 0x0(r5)
    lwz r0, 0x0(r6)
    lwz r6, 0x0(r5)
    rlwinm r0, r0, 0, 18, 18
    or r0, r6, r0
    stw r0, 0x0(r5)
lbl_8006E8AC:
    addi r9, r9, 0x1
    addi r8, r8, 0x20
lbl_8006E8B4:
    lwz r5, 0x1c(r3)
    lha r0, 0x2(r5)
    cmpw r9, r0
    blt lbl_8006E6A4
    li r3, 0x1
lbl_8006E8C8:
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    addi r1, r1, 0x10
    blr
}

asm void fn_8006E8D8() {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    stw r0, 0x34(r1)
    stfd f31, 0x20(r1)
    psq_st f31, 0x28(r1), 0, 0
    stmw r27, 0xc(r1)
    lfs f0, lbl_80279074(r2)
    mr r27, r3
    fmr f31, f1
    mr r28, r4
    stfs f0, 0xc(r3)
    mr r29, r5
    stfs f0, 0x18(r3)
    lwz r3, 0x0(r3)
    rlwinm. r0, r3, 0, 22, 22
    beq lbl_8006E92C
    rlwinm r0, r3, 0, 23, 21
    stw r0, 0x0(r27)
    lwz r0, 0x0(r27)
    xori r0, r0, 0x4
    stw r0, 0x0(r27)
lbl_8006E92C:
    li r30, 0x0
    li r31, 0x0
    b lbl_8006E968
lbl_8006E938:
    lwz r4, 0x34(r28)
    fmr f1, f31
    mr r3, r27
    mr r5, r29
    lwzx r4, r4, r31
    bl fn_8006DFE4
    cmpwi r3, 0x0
    beq lbl_8006E960
    mr r3, r30
    b lbl_8006E978
lbl_8006E960:
    addi r31, r31, 0x4
    addi r30, r30, 0x1
lbl_8006E968:
    lwz r0, 0x38(r28)
    cmpw r30, r0
    blt lbl_8006E938
    li r3, -0x1
lbl_8006E978:
    psq_l f31, 0x28(r1), 0, 0
    lfd f31, 0x20(r1)
    lmw r27, 0xc(r1)
    lwz r0, 0x34(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}

asm void fn_8006E994() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stmw r27, 0xc(r1)
    mr r27, r3
    mr r28, r4
    mr r29, r5
    li r30, 0x0
    li r31, 0x0
    b lbl_8006E9E8
lbl_8006E9BC:
    lwz r4, 0x34(r28)
    mr r3, r27
    mr r5, r29
    lwzx r4, r4, r31
    bl fn_8006E0B0
    cmpwi r3, 0x0
    beq lbl_8006E9E0
    mr r3, r30
    b lbl_8006E9F8
lbl_8006E9E0:
    addi r31, r31, 0x4
    addi r30, r30, 0x1
lbl_8006E9E8:
    lwz r0, 0x38(r28)
    cmpw r30, r0
    blt lbl_8006E9BC
    li r3, -0x1
lbl_8006E9F8:
    lmw r27, 0xc(r1)
    lwz r0, 0x24(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_8006EA0C() {
    nofralloc
    lwz r4, 0x0(r3)
    rlwinm. r0, r4, 0, 22, 22
    beq lbl_8006EA34
    rlwinm r0, r4, 0, 23, 21
    stw r0, 0x0(r3)
    lwz r0, 0x0(r3)
    xori r0, r0, 0x4
    stw r0, 0x0(r3)
    li r3, 0x1
    blr
lbl_8006EA34:
    li r3, 0x0
    blr
}

asm void fn_8006EA3C() {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    stw r0, 0x34(r1)
    stfd f31, 0x20(r1)
    psq_st f31, 0x28(r1), 0, 0
    stw r31, 0x1c(r1)
    stw r30, 0x18(r1)
    stw r29, 0x14(r1)
    stw r28, 0x10(r1)
    lfs f0, lbl_80279074(r2)
    mr r28, r3
    fmr f31, f1
    mr r29, r4
    stfs f0, 0xc(r3)
    stfs f0, 0x18(r3)
    lwz r3, 0x0(r3)
    rlwinm. r0, r3, 0, 22, 22
    beq lbl_8006EA98
    rlwinm r0, r3, 0, 23, 21
    stw r0, 0x0(r28)
    lwz r0, 0x0(r28)
    xori r0, r0, 0x4
    stw r0, 0x0(r28)
lbl_8006EA98:
    li r30, 0x0
    li r31, 0x0
    b lbl_8006EAD4
lbl_8006EAA4:
    lwz r4, 0x34(r28)
    fmr f1, f31
    mr r3, r28
    mr r5, r29
    lwzx r4, r4, r31
    bl fn_8006DFE4
    cmpwi r3, 0x0
    beq lbl_8006EACC
    mr r3, r30
    b lbl_8006EAE4
lbl_8006EACC:
    addi r31, r31, 0x4
    addi r30, r30, 0x1
lbl_8006EAD4:
    lwz r0, 0x38(r28)
    cmpw r30, r0
    blt lbl_8006EAA4
    li r3, -0x1
lbl_8006EAE4:
    psq_l f31, 0x28(r1), 0, 0
    lwz r0, 0x34(r1)
    lfd f31, 0x20(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    lwz r28, 0x10(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}

asm void fn_8006EB0C() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    li r31, 0x0
    stw r30, 0x18(r1)
    li r30, 0x0
    stw r29, 0x14(r1)
    mr r29, r4
    stw r28, 0x10(r1)
    mr r28, r3
    b lbl_8006EB68
lbl_8006EB3C:
    lwz r4, 0x34(r28)
    mr r3, r28
    mr r5, r29
    lwzx r4, r4, r31
    bl fn_8006E0B0
    cmpwi r3, 0x0
    beq lbl_8006EB60
    mr r3, r30
    b lbl_8006EB78
lbl_8006EB60:
    addi r31, r31, 0x4
    addi r30, r30, 0x1
lbl_8006EB68:
    lwz r0, 0x38(r28)
    cmpw r30, r0
    blt lbl_8006EB3C
    li r3, -0x1
lbl_8006EB78:
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    lwz r28, 0x10(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_8006EB98() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    cmplwi r3, 0x0
    stw r0, 0x14(r1)
    beq lbl_8006EBBC
    lis r5, lbl_80222BA8@ha
    mr r4, r3
    addi r3, r5, lbl_80222BA8@l
    bl SLIB_M_Free
lbl_8006EBBC:
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm MotPlayer* fn_8006EBCC(GameModel* m, int n, int nanims, int mode) {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    stw r0, 0x34(r1)
    stmw r24, 0x10(r1)
    mr r25, r3
    mr r26, r4
    mr r27, r5
    mr r28, r6
    lwz r0, 0x38(r3)
    lwz r3, 0x28(r3)
    cmpwi r0, 0x0
    lha r29, 0x0(r3)
    bgt lbl_8006EC08
    li r3, 0x0
    b lbl_8006F158
lbl_8006EC08:
    lwz r0, 0x124(r25)
    cmplwi r0, 0x0
    beq lbl_8006EC4C
    slwi r3, r27, 3
    slwi r4, r26, 7
    addi r0, r3, 0xf
    lis r5, lbl_80222BA8@ha
    add r4, r4, r0
    slwi r31, r26, 1
    mulli r0, r29, 0x140
    addi r3, r5, lbl_80222BA8@l
    clrrwi r4, r4, 4
    slwi r24, r27, 1
    add r4, r4, r0
    bl F_LoadMalloc
    mr r30, r3
    b lbl_8006EC80
lbl_8006EC4C:
    slwi r3, r27, 2
    slwi r4, r26, 6
    addi r0, r3, 0xf
    lis r6, lbl_80222BA8@ha
    add r0, r4, r0
    mr r31, r26
    mulli r5, r29, 0xa0
    addi r3, r6, lbl_80222BA8@l
    clrrwi r0, r0, 4
    mr r24, r27
    add r4, r5, r0
    bl F_LoadMalloc
    mr r30, r3
lbl_8006EC80:
    slwi r3, r24, 2
    slwi r5, r31, 6
    addi r0, r3, 0xf
    cmpwi r26, 0x0
    add r0, r5, r0
    lfs f1, lbl_8027904C(r2)
    clrrwi r10, r0, 4
    lfs f0, lbl_80279074(r2)
    add r0, r30, r5
    mr r8, r30
    mr r4, r26
    add r9, r30, r10
    addi r5, r25, 0xa0
    li r6, 0x0
    li r7, 0x2
    ble lbl_8006EE14
    srwi. r3, r26, 2
    mtctr r3
    beq lbl_8006EDCC
lbl_8006ECCC:
    stw r7, 0x0(r8)
    stw r9, 0x4(r8)
    lwz r3, 0x3c(r25)
    stw r3, 0x8(r8)
    stfs f1, 0xc(r8)
    stfs f0, 0x10(r8)
    stw r6, 0x1c(r8)
    stw r6, 0x20(r8)
    stw r6, 0x24(r8)
    stw r6, 0x28(r8)
    stw r29, 0x2c(r8)
    stw r5, 0x30(r8)
    stw r0, 0x34(r8)
    stw r27, 0x38(r8)
    stw r25, 0x3c(r8)
    stw r7, 0x40(r8)
    stw r9, 0x44(r8)
    lwz r3, 0x3c(r25)
    stw r3, 0x48(r8)
    stfs f1, 0x4c(r8)
    stfs f0, 0x50(r8)
    stw r6, 0x5c(r8)
    stw r6, 0x60(r8)
    stw r6, 0x64(r8)
    stw r6, 0x68(r8)
    stw r29, 0x6c(r8)
    stw r5, 0x70(r8)
    stw r0, 0x74(r8)
    stw r27, 0x78(r8)
    stw r25, 0x7c(r8)
    stw r7, 0x80(r8)
    stw r9, 0x84(r8)
    lwz r3, 0x3c(r25)
    stw r3, 0x88(r8)
    stfs f1, 0x8c(r8)
    stfs f0, 0x90(r8)
    stw r6, 0x9c(r8)
    stw r6, 0xa0(r8)
    stw r6, 0xa4(r8)
    stw r6, 0xa8(r8)
    stw r29, 0xac(r8)
    stw r5, 0xb0(r8)
    stw r0, 0xb4(r8)
    stw r27, 0xb8(r8)
    stw r25, 0xbc(r8)
    stw r7, 0xc0(r8)
    stw r9, 0xc4(r8)
    lwz r3, 0x3c(r25)
    stw r3, 0xc8(r8)
    stfs f1, 0xcc(r8)
    stfs f0, 0xd0(r8)
    stw r6, 0xdc(r8)
    stw r6, 0xe0(r8)
    stw r6, 0xe4(r8)
    stw r6, 0xe8(r8)
    stw r29, 0xec(r8)
    stw r5, 0xf0(r8)
    stw r0, 0xf4(r8)
    stw r27, 0xf8(r8)
    stw r25, 0xfc(r8)
    addi r8, r8, 0x100
    bdnz lbl_8006ECCC
    andi. r4, r4, 0x3
    beq lbl_8006EE14
lbl_8006EDCC:
    mtctr r4
lbl_8006EDD0:
    stw r7, 0x0(r8)
    stw r9, 0x4(r8)
    lwz r3, 0x3c(r25)
    stw r3, 0x8(r8)
    stfs f1, 0xc(r8)
    stfs f0, 0x10(r8)
    stw r6, 0x1c(r8)
    stw r6, 0x20(r8)
    stw r6, 0x24(r8)
    stw r6, 0x28(r8)
    stw r29, 0x2c(r8)
    stw r5, 0x30(r8)
    stw r0, 0x34(r8)
    stw r27, 0x38(r8)
    stw r25, 0x3c(r8)
    addi r8, r8, 0x40
    bdnz lbl_8006EDD0
lbl_8006EE14:
    lwz r3, 0x124(r25)
    cmplwi r3, 0x0
    beq lbl_8006F060
    slwi r5, r26, 1
    slwi r4, r26, 6
    mulli r3, r29, 0xa0
    add r8, r10, r30
    add r31, r30, r4
    lfs f1, lbl_8027904C(r2)
    cmpw r26, r5
    lfs f0, lbl_80279074(r2)
    mr r7, r31
    add r8, r3, r8
    subf r4, r26, r5
    bge lbl_8006EF6C
    srwi. r3, r4, 1
    mtctr r3
    beq lbl_8006EF0C
lbl_8006EE5C:
    li r6, 0x2
    li r5, 0x0
    stw r6, 0x0(r7)
    stw r8, 0x4(r7)
    stfs f1, 0xc(r7)
    stfs f0, 0x10(r7)
    stw r5, 0x1c(r7)
    stw r5, 0x20(r7)
    stw r5, 0x24(r7)
    stw r5, 0x28(r7)
    stw r29, 0x2c(r7)
    lwz r3, 0x124(r25)
    addi r3, r3, 0xa0
    stw r3, 0x30(r7)
    stw r0, 0x34(r7)
    stw r27, 0x38(r7)
    lwz r3, 0x124(r25)
    stw r3, 0x3c(r7)
    lwz r3, 0x3c(r7)
    addi r3, r3, 0x134
    stw r3, 0x8(r7)
    stw r6, 0x40(r7)
    stw r8, 0x44(r7)
    stfs f1, 0x4c(r7)
    stfs f0, 0x50(r7)
    stw r5, 0x5c(r7)
    stw r5, 0x60(r7)
    stw r5, 0x64(r7)
    stw r5, 0x68(r7)
    stw r29, 0x6c(r7)
    lwz r3, 0x124(r25)
    addi r3, r3, 0xa0
    stw r3, 0x70(r7)
    stw r0, 0x74(r7)
    stw r27, 0x78(r7)
    lwz r3, 0x124(r25)
    stw r3, 0x7c(r7)
    lwz r3, 0x7c(r7)
    addi r3, r3, 0x134
    stw r3, 0x48(r7)
    addi r7, r7, 0x80
    bdnz lbl_8006EE5C
    andi. r4, r4, 0x1
    beq lbl_8006EF6C
lbl_8006EF0C:
    mtctr r4
    li r6, 0x2
    li r5, 0x0
lbl_8006EF18:
    stw r6, 0x0(r7)
    stw r8, 0x4(r7)
    stfs f1, 0xc(r7)
    stfs f0, 0x10(r7)
    stw r5, 0x1c(r7)
    stw r5, 0x20(r7)
    stw r5, 0x24(r7)
    stw r5, 0x28(r7)
    stw r29, 0x2c(r7)
    lwz r3, 0x124(r25)
    addi r3, r3, 0xa0
    stw r3, 0x30(r7)
    stw r0, 0x34(r7)
    stw r27, 0x38(r7)
    lwz r3, 0x124(r25)
    stw r3, 0x3c(r7)
    lwz r3, 0x3c(r7)
    addi r3, r3, 0x134
    stw r3, 0x8(r7)
    addi r7, r7, 0x40
    bdnz lbl_8006EF18
lbl_8006EF6C:
    cmpwi r27, 0x0
    li r12, 0x0
    ble lbl_8006F030
    cmpwi r27, 0x8
    subi r3, r27, 0x8
    ble lbl_8006F008
    addi r0, r3, 0x7
    mr r11, r12
    srwi r0, r0, 3
    mtctr r0
    cmpwi r3, 0x0
    ble lbl_8006F008
lbl_8006EF9C:
    lwz r3, 0x34(r31)
    li r10, 0x0
    addi r8, r11, 0x4
    addi r7, r11, 0x8
    stwx r10, r3, r11
    addi r6, r11, 0xc
    addi r5, r11, 0x10
    addi r4, r11, 0x14
    lwz r9, 0x34(r31)
    addi r3, r11, 0x18
    addi r0, r11, 0x1c
    addi r11, r11, 0x20
    stwx r10, r9, r8
    addi r12, r12, 0x8
    lwz r8, 0x34(r31)
    stwx r10, r8, r7
    lwz r7, 0x34(r31)
    stwx r10, r7, r6
    lwz r6, 0x34(r31)
    stwx r10, r6, r5
    lwz r5, 0x34(r31)
    stwx r10, r5, r4
    lwz r4, 0x34(r31)
    stwx r10, r4, r3
    lwz r3, 0x34(r31)
    stwx r10, r3, r0
    bdnz lbl_8006EF9C
lbl_8006F008:
    subf r0, r12, r27
    slwi r5, r12, 2
    li r4, 0x0
    mtctr r0
    cmpw r12, r27
    bge lbl_8006F030
lbl_8006F020:
    lwz r3, 0x34(r31)
    stwx r4, r3, r5
    addi r5, r5, 0x4
    bdnz lbl_8006F020
lbl_8006F030:
    mr r3, r31
    li r4, 0x0
    bl fn_8006D438
    cmpwi r28, 0x21
    bne lbl_8006F054
    mr r3, r31
    li r4, 0x1
    bl fn_8006E154
    b lbl_8006F060
lbl_8006F054:
    mr r3, r31
    li r4, 0x0
    bl fn_8006E154
lbl_8006F060:
    cmpwi r27, 0x0
    li r12, 0x0
    ble lbl_8006F124
    cmpwi r27, 0x8
    subi r3, r27, 0x8
    ble lbl_8006F0FC
    addi r0, r3, 0x7
    mr r11, r12
    srwi r0, r0, 3
    mtctr r0
    cmpwi r3, 0x0
    ble lbl_8006F0FC
lbl_8006F090:
    lwz r3, 0x34(r30)
    li r10, 0x0
    addi r8, r11, 0x4
    addi r7, r11, 0x8
    stwx r10, r3, r11
    addi r6, r11, 0xc
    addi r5, r11, 0x10
    addi r4, r11, 0x14
    lwz r9, 0x34(r30)
    addi r3, r11, 0x18
    addi r0, r11, 0x1c
    addi r11, r11, 0x20
    stwx r10, r9, r8
    addi r12, r12, 0x8
    lwz r8, 0x34(r30)
    stwx r10, r8, r7
    lwz r7, 0x34(r30)
    stwx r10, r7, r6
    lwz r6, 0x34(r30)
    stwx r10, r6, r5
    lwz r5, 0x34(r30)
    stwx r10, r5, r4
    lwz r4, 0x34(r30)
    stwx r10, r4, r3
    lwz r3, 0x34(r30)
    stwx r10, r3, r0
    bdnz lbl_8006F090
lbl_8006F0FC:
    subf r0, r12, r27
    slwi r5, r12, 2
    li r4, 0x0
    mtctr r0
    cmpw r12, r27
    bge lbl_8006F124
lbl_8006F114:
    lwz r3, 0x34(r30)
    stwx r4, r3, r5
    addi r5, r5, 0x4
    bdnz lbl_8006F114
lbl_8006F124:
    mr r3, r30
    li r4, 0x0
    bl fn_8006D438
    cmpwi r28, 0x21
    bne lbl_8006F148
    mr r3, r30
    li r4, 0x1
    bl fn_8006E154
    b lbl_8006F154
lbl_8006F148:
    mr r3, r30
    li r4, 0x0
    bl fn_8006E154
lbl_8006F154:
    mr r3, r30
lbl_8006F158:
    lmw r24, 0x10(r1)
    lwz r0, 0x34(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}

#else
#include "guest/ppcfp.h"
extern const gf32 lbl_8027904C;   /* 0.0f */
extern const gf32 lbl_8027905C;   /* 1.0f */
extern const gf32 lbl_80279074;   /* 1/60 */
extern u8 lbl_8020A3C0[];        /* tablas de reasignación de articulaciones */
extern gf32 lbl_8020A3CC[16];     /* valores por defecto de los canales */
extern u8 lbl_8020A40C[];        /* tablas de los canales */

static void player_init(MotPlayer* p, gu32* joints, ModelSlot* slots, GameModel* m, s32 nj, gu32* anims, int nanims) {
    p->flags = 2;
    DP_SET(p->joints, (MotJoint*)joints);
    DP_SET(p->slots, slots);
    p->frame = lbl_8027904C.v;
    p->speed = lbl_80279074.v;
    p->unk1C = 0;
    p->unk20 = 0;
    p->remapA = 0;
    p->remapB = 0;
    p->njoints = nj;
    DP_SET(p->mtx, (f32*)((u8*)m + 0xA0));
    DP_SET(p->anims, anims);
    p->nanims = nanims;
    DP_SET(p->model, m);
}

/* RKO (08/10/26 13:41) — T5.54: liberar el reproductor de fn_8006EBCC (un solo bloque de F_LoadMalloc). Con el stub
 * UNIMPL cada ciclo menú → demo dejaba 0x63C0 B en mitad del heap; el hueco libre mayor menguaba y hacia el frame 11000
 * la carga de title/0204.txg (2,4 MB) ya no cabía (GUEST_CRASH en FPACK_Load). */
void fn_8006EB98(MotPlayer* p) {
    if (p != NULL) {
        SLIB_M_Free(GADDR(lbl_80222BA8), (void*)p);
    }
}

MotPlayer* fn_8006EBCC(GameModel* m, int n, int nanims, int mode) {
    s32 nj = ((gs16*)DP(s16, m->animA))->v;
    GameModel* twin = DP(GameModel, m->twin);
    int np = twin != NULL ? n * 2 : n;
    int na = twin != NULL ? nanims * 2 : nanims;
    u32 head = ((np << 6) + (na * 4) + 0xF) & ~0xF;
    u8* base;
    gu32* anims;
    int i;

    if (m->nslots <= 0) {
        return NULL;
    }
    base = (u8*)F_LoadMalloc(lbl_80222BA8, head + nj * (twin != NULL ? 0x140 : 0xA0));
    anims = (gu32*)(base + (np << 6));
    for (i = 0; i < n; i++) {
        player_init((MotPlayer*)(base + i * 0x40), (gu32*)(base + head), DP(ModelSlot, m->slots), m, nj, anims, nanims);
    }
    if (twin != NULL) {
        MotPlayer* first = (MotPlayer*)(base + (n << 6));

        for (i = n; i < n * 2; i++) {
            MotPlayer* p = (MotPlayer*)(base + i * 0x40);

            player_init(p, (gu32*)(base + head + nj * 0xA0), NULL, twin, nj, anims, nanims);
            DP_SET(p->slots, (ModelSlot*)((u8*)twin + 0x134));
        }
        for (i = 0; i < nanims; i++) {
            DP(gu32, first->anims)[i].v = 0;
        }
        fn_8006D438(first, 0);
        fn_8006E154(first, mode == 0x21);
    }
    for (i = 0; i < nanims; i++) {
        anims[i].v = 0;
    }
    fn_8006D438((MotPlayer*)base, 0);
    fn_8006E154((MotPlayer*)base, mode == 0x21);
    return (MotPlayer*)base;
}

void fn_8006D438(MotPlayer* p, int x) {
    int j;
    int k;

    (void)x;
    for (j = 0; j < p->njoints; j++) {
        MotJoint* jt = &DP(MotJoint, p->joints)[j];
        ModelSlot* slot = &DP(ModelSlot, p->slots)[j];

        jt->flags = 0x01000000;
        jt->slot = 0;
        if (slot->jobj == 0) {
            continue;
        }
        DP_SET(jt->slot, slot);
        for (k = 0; k < 3; k++) {
            MotChannel* c = &jt->ch[k];

            c->unk0 = 0;
            c->unk4 = 0;
            c->unk8 = lbl_8027904C.v;
            c->unkC = 0;
            c->unk20 = 0;
            c->value[0] = lbl_8020A3CC[k * 4 + 0].v;
            c->value[1] = lbl_8020A3CC[k * 4 + 1].v;
            c->value[2] = lbl_8020A3CC[k * 4 + 2].v;
            c->value[3] = lbl_8020A3CC[k * 4 + 3].v;
            DP_SET(c->table, lbl_8020A40C + 0x10 * k);
        }
    }
}

/* flags por articulación del esqueleto de personaje (90 huesos; 135 en el modo 1) */
void fn_8006E154(MotPlayer* p, int mode) {
    u8* j = (u8*)DP(MotJoint, p->joints);
    int i;

#define JFLAGS(i) (((gu32*)(j + (i) * 0xA0))->v)
    if (mode == 1) {
        if (p->njoints < 0x87) {
            return;
        }
        DP_SET(p->remapA, (s16*)(lbl_8020A3C0 + 0x1FC));
        DP_SET(p->remapB, (s16*)(lbl_8020A3C0 + 0x310));
        for (i = 120; i <= 135; i++) {
            JFLAGS(i) = 0x010004C0;
        }
    } else {
        if (p->njoints < 0x5A) {
            return;
        }
        DP_SET(p->remapA, (s16*)(lbl_8020A3C0 + 0x8C));
        DP_SET(p->remapB, (s16*)(lbl_8020A3C0 + 0x144));
    }
    JFLAGS(0) = 0x010044C1;
    ((gf32*)(j + 0x8))->v = lbl_8027905C.v;
    JFLAGS(1) = 0x01002140;
    ((gf32*)(j + 0xA4))->v = lbl_8027905C.v;
    for (i = 2; i <= 20; i++) {
        JFLAGS(i) = 0x010004C0;
    }
    for (i = 60; i <= 74; i++) {
        JFLAGS(i) = 0x020004C0;
    }
    for (i = 75; i <= 89; i++) {
        JFLAGS(i) = 0x040004C0;
    }
#undef JFLAGS
}

/* RKO (T5.33) — reproductor de movimiento por frame. Curva de un canal: +4 s16 flags (<0 = con curva de función),
 * +6 s16 claves, +0x10 f32 tiempos[], +0x14 claves de 8 B (4 medios floats: el valor es la mitad alta de un f32).
 * Canal (MotChannel): +0 flags (2 = mezclando desde el valor guardado), +4 clave actual, +8 último frame, +0xC curva,
 * +0x10 valor actual[4], +0x20 interpolador (dst, curva, clave, frame), +0x24 tamaño de clave, +0x28 salida[4]. */
extern const gf32 lbl_80279058;   /* 0.01677: separación mínima entre claves */
#define MC_U32(c, o) (((gu32*)((u8*)(c) + (o)))->v)
#define MC_S32(c, o) (((gs32*)((u8*)(c) + (o)))->v)
#define MC_F32(c, o) (((gf32*)((u8*)(c) + (o)))->v)
typedef void (*MotInterp)(gf32* dst, u8* curve, s32 key, f32 frame);
void fn_8006D568(MotPlayer* p, int x);
s32 animation_parse(MotPlayer* p);

void read_coordinate(gf32* dst, gu16* src) {
    int k;

    for (k = 0; k < 4; k++) {
        gu32 w;

        w.v = (u32)src[k].v << 16;
        dst[k].v = ((gf32*)&w)->v;
    }
}

void fn_8006CE88(void) {}

/* interpolación lineal entre la clave key y la siguiente */
void fn_8006CE8C(gf32* dst, u8* curve, s32 key, f32 frame) {
    gf32* t = DP(gf32, MC_U32(curve, 0x10));
    gu16* k = (gu16*)(DP(u8, MC_U32(curve, 0x14)) + key * 8);
    f32 t0 = t[key].v;
    f32 dt = t[key + 1].v - t0;
    gf32 a[4], b[4];
    f32 u;
    int i;

    if (dt <= lbl_80279058.v) {
        read_coordinate(dst, k + 4);
        return;
    }
    u = (frame - t0) / dt;
    read_coordinate(a, k);
    read_coordinate(b, k + 4);
    for (i = 0; i < 4; i++) dst[i].v = PPC_FMADDS(u, b[i].v - a[i].v, a[i].v);
}

static void mc_save(u8* ch) {
    gf32* o = DP(gf32, MC_U32(ch, 0x28));
    int i;

    for (i = 0; i < 4; i++) MC_F32(ch, 0x10 + i * 4) = o[i].v;
}

static void mc_out(u8* ch) {
    gf32* o = DP(gf32, MC_U32(ch, 0x28));
    int i;

    for (i = 0; i < 4; i++) o[i].v = MC_F32(ch, 0x10 + i * 4);
}

static void mc_key(u8* ch, gf32* dst, u8* curve, s32 key) {
    read_coordinate(dst, (gu16*)(DP(u8, MC_U32(curve, 0x14)) + key * MC_S32(ch, 0x24)));
}

static void mc_interp(u8* ch, gf32* dst, u8* curve, s32 key, f32 frame) {
    GFNCALL(MotInterp, MC_U32(ch, 0x20))(dst, curve, key, frame);
}

/* canal sin curva: mezclar hacia el valor por defecto n (lbl_8020A3CC) */
void fn_8006C958(u8* ch, s32 n, f32 frame, f32 end, f32 start) {
    gf32* d = lbl_8020A3CC + n * 4;
    gf32* o = DP(gf32, MC_U32(ch, 0x28));
    f32 u;
    int i;

    if (lbl_8027904C.v == end || frame >= end) {
        for (i = 0; i < 4; i++) o[i].v = d[i].v;
        for (i = 0; i < 4; i++) MC_F32(ch, 0x10 + i * 4) = d[i].v;
        MC_U32(ch, 0x0) &= ~2;
        return;
    }
    u = (frame - start) / (end - start);
    for (i = 0; i < 4; i++) o[i].v = PPC_FMADDS(u, d[i].v - MC_F32(ch, 0x10 + i * 4), MC_F32(ch, 0x10 + i * 4));
}

/* valor del canal en frame; con el flag 2, mezcla del valor guardado al de la curva en end (desde start) */
void fn_8006CA48(u8* ch, f32 frame, f32 end, f32 start) {
    u8* curve = DP(u8, MC_U32(ch, 0xC));
    gf32* t;
    s32 n, cur, k;

    if (MC_U32(ch, 0x0) & 2) {
        if (lbl_8027904C.v == end) {
            MC_U32(ch, 0x0) &= ~2;
            mc_save(ch);
        } else {
            /* RKO (11/12/26 06:41) — T9.18b (B): iniciado a 0 (ADR 006: sg4_modo_4p_coop, columna 7). Si ninguna rama de abajo escribe v
             * (p. ej. end NaN: todas las comparaciones fallan), la consola mezcla con lo que haya en su pila y el port con un valor que
             * dependía del código generado; ahora con 0. Solo el port (el DOL lleva el asm). */
            gf32 v[4] = {{0.0f}, {0.0f}, {0.0f}, {0.0f}};
            gf32* o;
            f32 u;
            int i;

            n = ((gs16*)(curve + 6))->v;
            t = DP(gf32, MC_U32(curve, 0x10));
            if (t[n - 1].v <= end) {
                mc_key(ch, v, curve, n - 1);
            } else if (t[0].v >= end) {
                mc_key(ch, v, curve, 0);
            } else {
                for (k = 0; k < n - 1; k++) {
                    if (end == t[k].v) {
                        mc_key(ch, v, curve, k);
                        break;
                    }
                    if (end == t[k + 1].v) {
                        mc_key(ch, v, curve, k + 1);
                        break;
                    }
                    if (t[k + 1].v > end) {
                        mc_interp(ch, v, curve, k, end);
                        break;
                    }
                }
            }
            u = (frame - start) / (end - start);
            o = DP(gf32, MC_U32(ch, 0x28));
            for (i = 0; i < 4; i++) o[i].v = PPC_FMADDS(u, v[i].v - MC_F32(ch, 0x10 + i * 4), MC_F32(ch, 0x10 + i * 4));
            return;
        }
    }
    n = ((gs16*)(curve + 6))->v;
    t = DP(gf32, MC_U32(curve, 0x10));
    if (t[n - 1].v <= frame) {
        mc_key(ch, DP(gf32, MC_U32(ch, 0x28)), curve, n - 1);
        mc_save(ch);
        return;
    }
    if (t[0].v >= frame) {
        mc_key(ch, DP(gf32, MC_U32(ch, 0x28)), curve, 0);
        mc_save(ch);
        return;
    }
    cur = MC_S32(ch, 0x4);
    if (t[cur].v <= frame) { /* hacia delante desde la clave actual */
        for (k = cur; k < n - 1; k++) {
            if (frame == t[k].v) {
                MC_S32(ch, 0x4) = k;
                mc_key(ch, (gf32*)(ch + 0x10), curve, k);
                break;
            }
            if (frame == t[k + 1].v) {
                MC_S32(ch, 0x4) = k;
                mc_key(ch, (gf32*)(ch + 0x10), curve, k + 1);
                break;
            }
            if (t[k + 1].v > frame) {
                MC_S32(ch, 0x4) = k;
                mc_interp(ch, (gf32*)(ch + 0x10), curve, k, frame);
                break;
            }
        }
    } else { /* hacia atrás */
        for (k = cur - 1; k >= 0; k--) {
            if (frame == t[k].v) {
                MC_S32(ch, 0x4) = k;
                mc_key(ch, (gf32*)(ch + 0x10), curve, k);
                break;
            }
            if (frame == t[k + 1].v) {
                MC_S32(ch, 0x4) = k;
                mc_key(ch, (gf32*)(ch + 0x10), curve, k + 1);
                break;
            }
            if (t[k].v < frame) {
                MC_S32(ch, 0x4) = k;
                mc_interp(ch, (gf32*)(ch + 0x10), curve, k, frame);
                break;
            }
        }
    }
    MC_F32(ch, 0x8) = frame;
    mc_out(ch);
}

/* avance por frame del reproductor: frame += velocidad (con bucle), y por articulación sus 3 canales (curva o mezcla
 * al valor por defecto) con espejos (flag 4), escalas y desplazamientos de la articulación; marca los huecos sucios */
s32 handle_mot_flags(MotPlayer* p) {
    f32 blend = lbl_8027904C.v;
    u32 f = p->flags;
    u32 mask_on, mask, mirror;
    s32 i, c;

    if (p->unk1C == 0) return 0;
    if (f & 1) return 0;
    p->frame = p->frame + p->speed;
    if (p->flags & 2) {
        p->flags &= ~2;
        if (f & 8) { /* bucle */
            f32 end = MC_F32(DP(u8, p->unk1C), 0xC);

            if (p->frame >= end) {
                p->frame = p->frame - end;
            } else if (p->frame <= lbl_8027904C.v) {
                p->frame = p->frame + end;
            }
            p->flags |= 0x40;
            fn_8006D568(p, 0);
            animation_parse(p);
            f = p->flags;
        }
    }
    if (f & 0x40) {
        if (p->frame >= p->unk14) {
            p->flags &= ~0x40;
        } else {
            blend = p->unk14;
        }
    }
    mask_on = f & 0x100;
    mask = f & 0xFF000000;
    mirror = f & 4;
    p->flags &= ~0x80;
    for (i = 0; i < p->njoints; i++) {
        u8* j = (u8*)DP(MotJoint, p->joints) + i * 0xA0;
        u8* sl = DP(u8, MC_U32(j, 0xC));
        u32 jf;

        if (sl == NULL || (MC_U32(sl, 0x0) & 1)) continue;
        jf = MC_U32(j, 0x0);
        if (jf & 0x800) continue;
        if (mask_on != 0 && !(jf & mask)) continue;
        for (c = 0; c < 3; c++) {
            u8* ch = j + 0x10 + c * 0x30;

            if (MC_U32(ch, 0xC) != 0) {
                u32 cf = MC_U32(DP(u8, MC_U32(ch, 0xC)), 0x0);

                fn_8006CA48(ch, p->frame, blend, MC_F32(p, 0x18));
                if (mirror != 0) {
                    if (cf & 1) {
                        if (MC_U32(j, 0x0) & 0x100) MC_F32(sl, 0x4) = -MC_F32(sl, 0x4);
                        else if (MC_U32(j, 0x0) & 0x200) MC_F32(sl, 0x8) = -MC_F32(sl, 0x8);
                        else if (MC_U32(j, 0x0) & 0x400) MC_F32(sl, 0xC) = -MC_F32(sl, 0xC);
                    }
                    if (cf & 0x1C) {
                        if (MC_U32(j, 0x0) & 0x10) MC_F32(sl, 0x24) = -MC_F32(sl, 0x24);
                        else if (MC_U32(j, 0x0) & 0x20) MC_F32(sl, 0x28) = -MC_F32(sl, 0x28);
                        else if (MC_U32(j, 0x0) & 0x40) MC_F32(sl, 0x2C) = -MC_F32(sl, 0x2C);
                        if (MC_U32(j, 0x0) & 0x80) MC_F32(sl, 0x30) = -MC_F32(sl, 0x30);
                    }
                }
                if ((MC_U32(j, 0x0) & 0x1000) && (cf & 0x1C)) { /* escalar la rotación hacia la identidad */
                    f32 k = MC_F32(j, 0x4);
                    int q;

                    for (q = 0; q < 3; q++) {
                        f32 d = MC_F32(lbl_8020A3C0, q * 4);

                        MC_F32(sl, 0x24 + q * 4) = PPC_FMADDS(k, MC_F32(sl, 0x24 + q * 4) - d, d);
                    }
                    MC_F32(sl, 0x30) = MC_F32(sl, 0x30) * MC_F32(j, 0x4);
                }
                if ((MC_U32(j, 0x0) & 0x22000) && (cf & 1) && MC_F32(sl, 0xC) > lbl_8027904C.v) {
                    MC_F32(sl, 0xC) = MC_F32(sl, 0xC) * MC_F32(j, 0x4);
                }
                if ((MC_U32(j, 0x0) & 0x180000) && (cf & 1)) MC_F32(sl, 0xC) = MC_F32(sl, 0xC) - MC_F32(j, 0x8);
                if ((MC_U32(j, 0x0) & 0x14000) && (cf & 1)) MC_F32(sl, 0x8) = MC_F32(sl, 0x8) * MC_F32(j, 0x8);
                if ((MC_U32(j, 0x0) & 0x8000) && (cf & 1)) MC_F32(sl, 0x4) = MC_F32(sl, 0x4) * MC_F32(j, 0x8);
                if ((MC_U32(j, 0x0) & 1) && (cf & 0x1C)) {
                    MC_F32(sl, 0x24) = lbl_8027905C.v;
                    MC_F32(sl, 0x28) = lbl_8027904C.v;
                    MC_F32(sl, 0x2C) = lbl_8027904C.v;
                }
                MC_U32(sl, 0x0) |= 0x1C0;
            } else if (MC_U32(ch, 0x0) & 2) {
                fn_8006C958(ch, c, p->frame, blend, MC_F32(p, 0x18));
                MC_U32(sl, 0x0) |= 0x1C0;
            }
        }
    }
    {
        f32 nx = p->frame + p->speed;

        if (nx >= MC_F32(DP(u8, p->unk1C), 0xC)) p->flags |= 2;
        else if (nx <= lbl_8027904C.v) p->flags |= 2;
    }
    return 1;
}

extern const gf32 lbl_80279060;   /* 65536/360 */
extern const gf32 lbl_80279064;   /* 360/65536 */
extern const gf32 lbl_80279070;   /* 1e-5 */
f32 PSVECMag(const void* v);
void PSMTXConcat(const f32* a, const f32* b, f32* ab);

/* ángulo en grados ajustado a la rejilla de 0x10000 por vuelta (como s16) */
static f32 snap_angle(f32 a) {
    return lbl_80279064.v * (f32)(s16)(s32)(lbl_80279060.v * a);
}

/* reortonormalizar una matriz dejando X = (1, 0, 0): Y normalizada, Z = X × Y */
void fn_8006D80C(gf32* m) {
    gf32 x[3], y[3], z[3];
    f32 k;
    int i;

    x[0].v = lbl_8027905C.v;
    y[0].v = m[1].v;
    x[1].v = lbl_8027904C.v;
    y[1].v = m[5].v;
    x[2].v = lbl_8027904C.v;
    y[2].v = m[9].v;
    k = PSVECMag((const void*)y);
    if (lbl_8027904C.v == k) {
        y[0].v = y[0].v + lbl_80279070.v;
        k = PSVECMag((const void*)y);
    }
    k = lbl_8027905C.v / k;
    for (i = 0; i < 3; i++) y[i].v = y[i].v * k;
    z[0].v = PPC_FMSUBS(x[1].v, y[2].v, x[2].v * y[1].v);
    z[2].v = PPC_FMSUBS(x[0].v, y[1].v, x[1].v * y[0].v);
    z[1].v = PPC_FMSUBS(x[2].v, y[0].v, x[0].v * y[2].v);
    k = PSVECMag((const void*)z);
    if (lbl_8027904C.v == k) {
        z[0].v = z[0].v + lbl_80279070.v;
        k = PSVECMag((const void*)z);
    }
    k = lbl_8027905C.v / k;
    for (i = 0; i < 3; i++) z[i].v = z[i].v * k;
    m[0].v = x[0].v;
    m[4].v = x[1].v;
    m[8].v = x[2].v;
    m[1].v = y[0].v;
    m[5].v = y[1].v;
    m[9].v = y[2].v;
    m[2].v = z[0].v;
    m[6].v = z[1].v;
    m[10].v = z[2].v;
}

/* preparar el cambio de movimiento: los canales pasan a mezclar desde su valor actual (flag 2, y 1 si tenían curva) */
void fn_8006D568(MotPlayer* p, int x) {
    s32 i, c;

    (void)x;
    p->flags |= 0x80;
    for (i = 0; i < p->njoints; i++) {
        u8* j = (u8*)DP(MotJoint, p->joints) + i * 0xA0;
        u8* sl = DP(u8, MC_U32(j, 0xC));

        if (sl == NULL) continue;
        if ((p->flags & 0x100) && !(MC_U32(j, 0x0) & (p->flags & 0xFF000000))) continue;
        for (c = 0; c < 3; c++) {
            u8* ch = j + 0x10 + c * 0x30;

            if (c == 2) {
                MC_F32(ch, 0x1C) = snap_angle(MC_U32(ch, 0xC) != 0 ? MC_F32(ch, 0x1C)
                                                                   : MC_F32(DP(u8, MC_U32(ch, 0x28)), 0xC));
            }
            MC_U32(ch, 0x0) |= MC_U32(ch, 0xC) != 0 ? 3 : 2;
            MC_S32(ch, 0x4) = 0;
            MC_F32(ch, 0x8) = lbl_8027904C.v;
            MC_U32(ch, 0xC) = 0;
            MC_U32(ch, 0x20) = 0;
            MC_U32(ch, 0x24) = 0;
        }
        if (!(MC_U32(sl, 0x0) & 1) && (p->flags & 0x20) && (MC_U32(j, 0x0) & 1)) { /* raíz: vuelve al reposo */
            for (c = 0; c < 3; c++) {
                u8* ch = j + 0x10 + c * 0x30;
                int q;

                MC_U32(ch, 0x0) &= ~2;
                for (q = 0; q < 4; q++) MC_F32(ch, 0x10 + q * 4) = lbl_8020A3CC[c * 4 + q].v;
            }
            for (c = 0; c < 12; c++) MC_F32(sl, 4 + c * 4) = lbl_8020A3CC[c].v;
            PSMTXConcat(DP(f32, p->mtx), (f32*)((u8*)DP(GameModel, p->model) + 0xD0), DP(f32, p->mtx));
            fn_8006D80C((gf32*)DP(f32, p->mtx));
            MC_U32(sl, 0x0) &= ~0x10;
        }
    }
}

/* enlazar las curvas del movimiento actual (+0x1C) con los canales de cada articulación (tabla de reasignación A o B) */
s32 animation_parse(MotPlayer* p) {
    u8* mot = DP(u8, p->unk1C);
    gs16* remap;
    u8* key;
    s32 n, i, c;

    if (mot == NULL) return 0;
    remap = (p->flags & 4) ? DP(gs16, p->remapB) : DP(gs16, p->remapA);
    key = DP(u8, MC_U32(mot, 0x4));
    n = ((gs16*)(mot + 2))->v;
    for (i = 0; i < n; i++, key += 0x20) {
        s32 idx = ((gs16*)(key + 4))->v;
        u8* j;
        u8* sl;
        u8* ch = NULL;
        u32 kf;

        if (idx < 0) continue;
        if (remap != NULL && idx < remap[0].v) {
            idx = remap[idx + 1].v;
            if (idx < 0) continue;
        }
        if (idx >= p->njoints) continue;
        j = (u8*)DP(MotJoint, p->joints) + idx * 0xA0;
        if ((p->flags & 0x100) && !(MC_U32(j, 0x0) & (p->flags & 0xFF000000))) continue;
        sl = (u8*)DP(ModelSlot, p->slots) + idx * 0xB4;
        if (MC_U32(sl, 0xA8) == 0) continue;
        MC_U32(j, 0xC) = GADDR(sl);
        kf = MC_U32(key, 0x0);
        if (kf & 0x02000000) { /* lineal, claves de 8 B */
            if (kf & 1) { ch = j + 0x10; MC_U32(j, 0x30) = GADDR(GFNP(fn_8006CE8C)); MC_U32(j, 0x34) = 8; }
            if (kf & 2) { ch = j + 0x40; MC_U32(j, 0x60) = GADDR(GFNP(fn_8006CE8C)); MC_U32(j, 0x64) = 8; }
            if (kf & 0x1C) { ch = j + 0x70; MC_U32(j, 0x90) = GADDR(GFNP(fn_8006CE8C)); MC_U32(j, 0x94) = 8; }
        } else if (kf & 0x04000000) { /* sin interpolación, claves de 0x28 B */
            if (kf & 1) { ch = j + 0x10; MC_U32(j, 0x30) = GADDR(GFNP(fn_8006CE88)); MC_U32(j, 0x34) = 0x28; }
            if (kf & 2) { ch = j + 0x40; MC_U32(j, 0x60) = GADDR(GFNP(fn_8006CE88)); MC_U32(j, 0x64) = 0x28; }
            if (kf & 0x1C) { ch = j + 0x70; MC_U32(j, 0x90) = GADDR(GFNP(fn_8006CE88)); MC_U32(j, 0x94) = 0x28; }
        }
        if (ch == NULL) continue;   /* (en el DOL, r10 quedaría con el canal anterior) */
        MC_U32(ch, 0xC) = GADDR(key);
        MC_U32(ch, 0x0) &= ~1;
        if (kf & 1) { /* traslación */
            MC_U32(ch, 0x28) = GADDR(sl + 4);
            if (MC_U32(ch, 0x0) & 2) {
                int q;

                for (q = 0; q < 4; q++) MC_F32(ch, 0x10 + q * 4) = MC_F32(sl, 4 + q * 4);
                if (p->flags & 4) {
                    if (MC_U32(j, 0x0) & 0x100) MC_F32(ch, 0x10) = -MC_F32(ch, 0x10);
                    else if (MC_U32(j, 0x0) & 0x200) MC_F32(ch, 0x14) = -MC_F32(ch, 0x14);
                    else if (MC_U32(j, 0x0) & 0x400) MC_F32(ch, 0x18) = -MC_F32(ch, 0x18);
                }
                if ((MC_U32(j, 0x0) & 0x22000) && MC_F32(ch, 0x18) > lbl_8027904C.v) {
                    MC_F32(ch, 0x18) = MC_F32(ch, 0x18) / MC_F32(j, 0x4);
                }
                if (MC_U32(j, 0x0) & 0x180000) MC_F32(ch, 0x18) = MC_F32(ch, 0x18) + MC_F32(j, 0x8);
                if (MC_U32(j, 0x0) & 0x14000) MC_F32(ch, 0x14) = MC_F32(ch, 0x14) / MC_F32(j, 0x8);
                if (MC_U32(j, 0x0) & 0x8000) MC_F32(ch, 0x10) = MC_F32(ch, 0x10) / MC_F32(j, 0x8);
            }
        }
        if (kf & 2) { /* escala */
            MC_U32(ch, 0x28) = GADDR(sl + 0x14);
            if (MC_U32(ch, 0x0) & 2) {
                int q;

                for (q = 0; q < 4; q++) MC_F32(ch, 0x10 + q * 4) = MC_F32(sl, 0x14 + q * 4);
            }
        }
        if (kf & 0x1C) { /* rotación (eje + ángulo) */
            MC_U32(ch, 0x28) = GADDR(sl + 0x24);
            if (MC_U32(ch, 0x0) & 2) {
                int q;

                for (q = 0; q < 4; q++) MC_F32(ch, 0x10 + q * 4) = MC_F32(sl, 0x24 + q * 4);
                if (p->flags & 4) {
                    if (MC_U32(j, 0x0) & 0x10) MC_F32(ch, 0x10) = -MC_F32(ch, 0x10);
                    else if (MC_U32(j, 0x0) & 0x20) MC_F32(ch, 0x14) = -MC_F32(ch, 0x14);
                    else if (MC_U32(j, 0x0) & 0x40) MC_F32(ch, 0x18) = -MC_F32(ch, 0x18);
                    if (MC_U32(j, 0x0) & 0x80) MC_F32(ch, 0x1C) = -MC_F32(ch, 0x1C);
                }
                if (MC_U32(j, 0x0) & 0x1000) {
                    f32 k = lbl_8027905C.v / MC_F32(j, 0x4);

                    for (q = 0; q < 3; q++) {
                        f32 d = MC_F32(lbl_8020A3C0, q * 4);

                        MC_F32(ch, 0x10 + q * 4) = PPC_FMADDS(k, MC_F32(ch, 0x10 + q * 4) - d, d);
                    }
                    MC_F32(ch, 0x1C) = MC_F32(ch, 0x1C) * (lbl_8027905C.v / MC_F32(j, 0x4));
                }
                MC_F32(ch, 0x1C) = snap_angle(MC_F32(ch, 0x1C));
            }
        }
    }
    for (i = 0; i < p->njoints; i++) { /* canales sin curva en este movimiento: salida = su valor del hueco */
        u8* j = (u8*)DP(MotJoint, p->joints) + i * 0xA0;
        u8* sl = (u8*)DP(ModelSlot, p->slots) + i * 0xB4;

        if (MC_U32(j, 0xC) == 0) continue;
        if ((p->flags & 0x100) && !(MC_U32(j, 0x0) & (p->flags & 0xFF000000))) continue;
        for (c = 0; c < 3; c++) {
            u8* ch = j + 0x10 + c * 0x30;
            gf32* o;
            int q;

            if (!(MC_U32(ch, 0x0) & 1)) continue;
            MC_U32(ch, 0x0) &= ~1;
            MC_U32(ch, 0x28) = GADDR(sl + (c == 0 ? 4 : c == 1 ? 0x14 : 0x24));
            o = DP(gf32, MC_U32(ch, 0x28));
            for (q = 0; q < 4; q++) MC_F32(ch, 0x10 + q * 4) = o[q].v;
            if (c == 2) MC_F32(ch, 0x1C) = snap_angle(MC_F32(ch, 0x1C));
        }
    }
    return 1;
}

/* poner el movimiento n de la tabla .mot (con mezcla de blend frames; 0 = la del movimiento) */
s32 fn_8006DFE4(MotPlayer* p, u8* tbl, s32 n, f32 blend) {
    s32 first;
    u32 m;

    if (tbl == NULL) return 0;
    p->unk1C = 0;
    first = ((gs16*)(tbl + 4))->v;
    if (n < first || n >= first + ((gs16*)(tbl + 6))->v) return 0;
    m = ((gu32*)DP(u8, MC_U32(tbl, 0x8)))[n - first].v;
    if (m == 0) return 0;
    p->unk1C = m;
    p->unk20 = n;
    if (lbl_8027904C.v == blend) {
        p->unk14 = MC_F32(DP(u8, m), 0x8);
    } else {
        p->unk14 = blend;
    }
    fn_8006D568(p, 0);
    p->flags &= ~2;
    return animation_parse(p);
}

/* ¿existe el movimiento n en la tabla? (deja el reproductor sin movimiento) */
s32 fn_8006E0B0(MotPlayer* p, u8* tbl, s32 n) {
    s32 first;

    if (tbl == NULL) return 0;
    p->unk1C = 0;
    first = ((gs16*)(tbl + 4))->v;
    if (n < first || n >= first + ((gs16*)(tbl + 6))->v) return 0;
    return ((gu32*)DP(u8, MC_U32(tbl, 0x8)))[n - first].v != 0;
}

u32 fn_8006E10C(u8* tbl, s32 n) {
    s32 first;

    if (tbl == NULL) return 0;
    first = ((gs16*)(tbl + 4))->v;
    if (n < first || n >= first + ((gs16*)(tbl + 6))->v) return 0;
    return ((gu32*)DP(u8, MC_U32(tbl, 0x8)))[n - first].v;
}

static void player_restart(MotPlayer* p) {
    p->frame = lbl_80279074.v;
    MC_F32(p, 0x18) = lbl_80279074.v;
    if (p->flags & 0x200) {
        p->flags &= ~0x200;
        p->flags ^= 4;
    }
}

/* poner el movimiento n buscándolo en las tablas .mot de otro reproductor q → índice de tabla o -1 */
s32 fn_8006E8D8(MotPlayer* p, MotPlayer* q, s32 n, f32 blend) {
    s32 i;

    player_restart(p);
    for (i = 0; i < q->nanims; i++) {
        if (fn_8006DFE4(p, DP(u8, DP(gu32, q->anims)[i].v), n, blend) != 0) return i;
    }
    return -1;
}

s32 fn_8006E994(MotPlayer* p, MotPlayer* q, s32 n) {
    s32 i;

    for (i = 0; i < q->nanims; i++) {
        if (fn_8006E0B0(p, DP(u8, DP(gu32, q->anims)[i].v), n) != 0) return i;
    }
    return -1;
}

/* RKO (10/10/26 08:16) — T5.58: devuelve 1 si el bit 0x200 estaba puesto y 0 si no (`li r3` en los dos caminos del
 * asm); 0x13/0F lo guarda en r[0x15]. Era void (tools/protoxtu.py). */
s32 fn_8006EA0C(MotPlayer* p) {
    if (p->flags & 0x200) {
        p->flags &= ~0x200;
        p->flags ^= 4;
        return 1;
    }
    return 0;
}

/* poner el movimiento n buscándolo en las tablas .mot del propio reproductor → índice de tabla o -1 */
s32 fn_8006EA3C(MotPlayer* p, s32 n, f32 blend) {
    s32 i;

    player_restart(p);
    for (i = 0; i < p->nanims; i++) {
        if (fn_8006DFE4(p, DP(u8, DP(gu32, p->anims)[i].v), n, blend) != 0) return i;
    }
    return -1;
}

s32 fn_8006EB0C(MotPlayer* p, s32 n) {
    s32 i;

    for (i = 0; i < p->nanims; i++) {
        if (fn_8006E0B0(p, DP(u8, DP(gu32, p->anims)[i].v), n) != 0) return i;
    }
    return -1;
}

/* RKO (02/10/26 18:13) — T5.48: aplica fn_8006E4E0 a n pares de reproductores de movimiento de 0x40 B (destino p, origen prev),
 * con el mismo argumento c. b no se lee. Firma de chr_form.c (seq7.c la declara con u32/s16). Punteros en u32. */
s32 fn_8006E4E0(void* dst, void* src, s32 x);

/* RKO (04/10/26 09:01) — T5.53: C del port de fn_8006E4E0, desde el asm. Copia en el reproductor dst el estado de src
 * (flags, frame, velocidad, +0x14, +0x18, movimiento +0x1C y +0x20); sin movimiento, devuelve 0. Por articulación de dst
 * (con su hueco +0xC y que pase la máscara 0xFF000000 si dst tiene el bit 0x100): las x primeras copian de src las flags y
 * el valor de sus 3 canales y luego los reinician; las demás los reinician sin copiar. Después enlaza las curvas del
 * movimiento como animation_parse (tabla de reasignación B con el bit 4, A sin él), pero copiando de la articulación de
 * src el estado del canal (+0x0-+0x8 y el valor +0x10-+0x1C) y su bit 0x2000. Devuelve 1.
 * Como en el asm, el canal (r11/r12) se arrastra entre vueltas: una curva sin bits de canal (1, 2, 0x1C) o sin los de tipo
 * (0x02000000 lineal, 0x04000000 sin interpolar) escribe en el último canal visto, también el del primer bucle (+0x70 de la
 * última articulación tratada). Si no hubo ninguno, el asm usaría el r11/r12 del llamador: aquí GUEST_CRASH.
 * RKO (04/10/26 10:24) — T5.53 (revisión): en el bucle de fn_8006E480 ese r11/r12 no es basura sino el último canal de la
 * llamada anterior (fn_8006E4E0 es hoja y fn_8006E480 no los toca); el C no lo arrastra entre llamadas. Solo cambia algo
 * con articulaciones sin hueco (+0xC = 0) y una primera curva válida sin bits de canal o de tipo. */
#define E4U32(a, o) (((gu32*)DP(u8, (u32)(a) + (u32)(o)))->v)
#define E4S32(a, o) (((gs32*)DP(u8, (u32)(a) + (u32)(o)))->v)
#define E4S16(a, o) (((gs16*)DP(u8, (u32)(a) + (u32)(o)))->v)
#define E4F32(a, o) (((gf32*)DP(u8, (u32)(a) + (u32)(o)))->v)
s32 fn_8006E4E0(void* dst, void* src, s32 x) {
    u32 d = GADDR(dst);
    u32 s = GADDR(src);
    u32 rd = 0;   /* r11: canal de dst */
    u32 rs = 0;   /* r12: canal de src */
    u32 off;
    u32 remap;
    u32 key;
    s32 i;

    E4U32(d, 0x0) = E4U32(s, 0x0);
    E4F32(d, 0xC) = E4F32(s, 0xC);
    E4F32(d, 0x18) = E4F32(s, 0x18);
    E4F32(d, 0x10) = E4F32(s, 0x10);
    E4F32(d, 0x14) = E4F32(s, 0x14);
    E4U32(d, 0x1C) = E4U32(s, 0x1C);
    E4U32(d, 0x20) = E4U32(s, 0x20);
    if (E4U32(d, 0x1C) == 0) return 0;
    for (i = 0, off = 0; i < E4S32(d, 0x2C); i++, off += 0xA0u) {
        u32 f = E4U32(d, 0x0);
        u32 jd = E4U32(d, 0x4) + off;
        u32 js = E4U32(s, 0x4) + off;
        s32 c;

        if ((f & 0x100) && !(E4U32(jd, 0x0) & (f & 0xFF000000u))) continue;
        if (E4U32(jd, 0xC) == 0) continue;
        if (i < x) {
            u32 cd = jd;
            u32 cs = js;

            for (c = 0; c < 3; c++) {
                E4U32(cd, 0x10) = E4U32(cs, 0x10);
                E4F32(cd, 0x20) = E4F32(cs, 0x20);
                E4F32(cd, 0x24) = E4F32(cs, 0x24);
                E4F32(cd, 0x28) = E4F32(cs, 0x28);
                E4F32(cd, 0x2C) = E4F32(cs, 0x2C);
                cs += 0x30u;
                E4U32(cd, 0x10) = 0;   /* las flags copiadas se pisan enseguida (como el asm) */
                E4U32(cd, 0x14) = 0;
                E4F32(cd, 0x18) = lbl_8027904C.v;
                E4U32(cd, 0x1C) = 0;
                E4U32(cd, 0x30) = 0;
                E4U32(cd, 0x34) = 0;
                cd += 0x30u;
            }
        } else {
            for (c = 0; c < 3; c++) {
                u32 cd = jd + (u32)c * 0x30u;

                E4U32(cd, 0x10) = E4U32(cd, 0x10) | 2;   /* el asm pone el 0x2 y lo borra en la siguiente */
                E4U32(cd, 0x10) = 0;
                E4U32(cd, 0x14) = 0;
                E4F32(cd, 0x18) = lbl_8027904C.v;
                E4U32(cd, 0x1C) = 0;
                E4U32(cd, 0x30) = 0;
                E4U32(cd, 0x34) = 0;
            }
        }
        rd = jd + 0x70u;
        rs = js + 0x70u;
    }
    remap = (E4U32(d, 0x0) & 4) ? E4U32(d, 0x28) : E4U32(d, 0x24);
    key = E4U32(E4U32(d, 0x1C), 0x4);
    for (i = 0; i < E4S16(E4U32(d, 0x1C), 0x2); i++, key += 0x20u) {
        s32 idx = E4S16(key, 0x4);
        u32 f, jd, js, sl, kf, sf;

        if (idx < 0) continue;
        if (remap != 0 && idx < E4S16(remap, 0x0)) {
            idx = E4S16(remap, ((u32)idx << 1) + 2u);
            if (idx < 0) continue;
        }
        if (idx >= E4S32(d, 0x2C)) continue;
        f = E4U32(d, 0x0);
        jd = E4U32(d, 0x4) + (u32)idx * 0xA0u;
        js = E4U32(s, 0x4) + (u32)idx * 0xA0u;
        if ((f & 0x100) && !(E4U32(jd, 0x0) & (f & 0xFF000000u))) continue;
        sl = E4U32(d, 0x8) + (u32)idx * 0xB4u;
        if (E4U32(sl, 0xA8) == 0) continue;
        E4U32(jd, 0xC) = sl;
        kf = E4U32(key, 0x0);
        if (kf & 0x02000000) { /* lineal, claves de 8 B */
            u32 fn = GADDR(GFNP(fn_8006CE8C));

            if (kf & 1) { rd = jd + 0x10u; E4U32(jd, 0x30) = fn; rs = js + 0x10u; E4U32(jd, 0x34) = 8; }
            if (kf & 2) { rd = jd + 0x40u; E4U32(jd, 0x60) = fn; rs = js + 0x40u; E4U32(jd, 0x64) = 8; }
            if (kf & 0x1C) { rd = jd + 0x70u; E4U32(jd, 0x90) = fn; rs = js + 0x70u; E4U32(jd, 0x94) = 8; }
        } else if (kf & 0x04000000) { /* sin interpolación, claves de 0x28 B */
            u32 fn = GADDR(GFNP(fn_8006CE88));

            if (kf & 1) { rd = jd + 0x10u; E4U32(jd, 0x30) = fn; rs = js + 0x10u; E4U32(jd, 0x34) = 0x28; }
            if (kf & 2) { rd = jd + 0x40u; E4U32(jd, 0x60) = fn; rs = js + 0x40u; E4U32(jd, 0x64) = 0x28; }
            if (kf & 0x1C) { rd = jd + 0x70u; E4U32(jd, 0x90) = fn; rs = js + 0x70u; E4U32(jd, 0x94) = 0x28; }
        }
        if (rd == 0) GUEST_CRASH();
        E4U32(rd, 0xC) = key;
        E4U32(rd, 0x0) = E4U32(rs, 0x0);
        E4U32(rd, 0x4) = E4U32(rs, 0x4);
        E4F32(rd, 0x8) = E4F32(rs, 0x8);
        if (kf & 1) E4U32(rd, 0x28) = sl + 4u;
        if (kf & 2) E4U32(rd, 0x28) = sl + 0x14u;
        if (kf & 0x1C) E4U32(rd, 0x28) = sl + 0x24u;
        E4F32(rd, 0x10) = E4F32(rs, 0x10);
        E4F32(rd, 0x14) = E4F32(rs, 0x14);
        E4F32(rd, 0x18) = E4F32(rs, 0x18);
        E4F32(rd, 0x1C) = E4F32(rs, 0x1C);
        E4U32(jd, 0x0) = E4U32(jd, 0x0) & ~0x2000u;
        sf = E4U32(js, 0x0);
        E4U32(jd, 0x0) = E4U32(jd, 0x0) | (sf & 0x2000u);
    }
    return 1;
}
#undef E4U32
#undef E4S32
#undef E4S16
#undef E4F32

void fn_8006E480(void* p, void* prev, s32 a, s32 b, s32 c) {
    u32 d = GADDR(p);
    u32 s = GADDR(prev);
    s32 i;

    (void)b;
    for (i = 0; i < a; i++) {
        fn_8006E4E0(DP(void, d), DP(void, s), c);
        s += 0x40;
        d += 0x40;
    }
}

/* RKO (12/10/26 22:05) — T5.63: getFunctionCurve y fn_8006C8FC, desde el asm. Curva de función del .mot del reproductor
 * (p+0x1C → +0x4): +0x4 s16 flags (< 0 = hay curva), +0x6 s16 número de claves, +0x10 f32 tiempos[]. Las llaman los
 * casos 0x15 del grupo 0x24 (seq12.c) para las curvas de retroceso.
 * getFunctionCurve: tiempos[i] si hay curva e i < claves (cmpw con signo; i negativo lee antes de la tabla, aritmética u32
 * como el asm); si no, 0.0.
 * fn_8006C8FC: índice de la última clave ≤ t + 1e-4: recorre las claves y devuelve i - 1 en la primera con tiempo > t'
 * (fcmpo + ble: con NaN sigue), o claves - 1 si ninguna. Sin curva, el asm devuelve r4 - 1 con el r4 del llamador (registro
 * sin iniciar: la variable del bucle del original); el port devuelve -1, lo mismo que con 0 claves. Sus llamadores pasan
 * el resultado a getFunctionCurve sobre el mismo reproductor, que sin curva da 0.0 con cualquier índice. */
extern const gf32 lbl_80279054;   /* 1e-4 */

f32 getFunctionCurve(MotPlayer* p, s32 i) {
    u8* q = DP(u8, MC_U32(DP(u8, p->unk1C), 0x4));
    u32 t = MC_U32(q, 0x10);

    if (((gs16*)(q + 0x4))->v < 0 && i < ((gs16*)(q + 0x6))->v) {
        return DP(gf32, t + ((u32)i << 2))->v;
    }
    return lbl_8027904C.v;
}

s32 fn_8006C8FC(MotPlayer* p, f32 t) {
    u8* q = DP(u8, MC_U32(DP(u8, p->unk1C), 0x4));
    u32 k = MC_U32(q, 0x10);
    s32 i;
    s32 n;
    f32 x;

    if (((gs16*)(q + 0x4))->v >= 0) return -1;
    x = PPC_FADDS(lbl_80279054.v, t);
    n = ((gs16*)(q + 0x6))->v;
    for (i = 0; i < n; i++, k += 4) {
        if (DP(gf32, k)->v > x) return i - 1;
    }
    return n <= 0 ? -1 : n - 1;
}
/* RKO (30/10/26 08:24) — T5.79 (P3): las tres que quedaban sin C del port en este trozo, desde el asm: los volcados de depuración
 * del reproductor de movimiento (print_mot_flags y fn_8006C698, que llama chr_util.c con el MotPlayer de chr+0x114) y
 * fn_8006E3F8 (0x13 de la VM: ¿alguna tabla del modelo tiene la entrada n?). Ningún guion las alcanza. */
int GLIB_DPrintf(const char* fmt, ...);   /* code_8000e000.c */
extern u8 lbl_80279034[];                 /* "MOTF" */
extern u8 lbl_8027903C[];                 /* " %s" */
extern u8 lbl_80279040[];                 /* "\n" */
extern u8 lbl_80279050[];                 /* "%d " */
extern u8 lbl_802013E8[];                 /* "flag%04x act_no%04x time%4.3f fps%4.3f\n" */
extern u8 lbl_80201410[];                 /* "%3d (%3d:%4.3f)-(%3d:%4.3f)\n" */
extern gu32 lbl_8020A7E4[32];             /* nombres de los 32 bits de flags ("STOP", "END", "REV", "LOOP"…) */
extern const gf32 lbl_80279044;           /* 0.5 */
extern const gf32 lbl_80279048;           /* 60.0 */
void print_mot_flags(void* m);
void fn_8006C698(void* m);
s32 fn_8006E3F8(void* p, u32 a);

/* "MOTF", el nombre de cada bit puesto de +0x0 (del 0 al 31) y un salto de línea; los flags se leen tras el primer
 * printf, como el asm */
void print_mot_flags(void* m) {
    u32 f;
    s32 i;

    GLIB_DPrintf((const char*)lbl_80279034);
    f = MC_U32(m, 0x0);
    for (i = 0; i < 0x20; i++, f >>= 1) {
        if (f & 1) GLIB_DPrintf((const char*)lbl_8027903C, DP(char, lbl_8020A7E4[i].v));
    }
    GLIB_DPrintf((const char*)lbl_80279040);
}

/* segundos → frame - 1 (a 60 por segundo, redondeado al más cercano con fctiwz de k ± 0.5 según el signo de k; con
 * NaN, la resta) y nunca negativo (subic. + bge: con 0x80000000 - 1 sale positivo) */
static s32 m2_frame(f32 x) {
    f32 k = PPC_FMULS(lbl_80279048.v, x);
    s32 r;

    if (k > lbl_8027904C.v) /* fcmpo + ble */
        r = PPC_FCTIWZ(PPC_FADDS(lbl_80279044.v, k));
    else
        r = PPC_FCTIWZ(PPC_FSUBS(k, lbl_80279044.v));
    r = (s32)((u32)r - 1u);
    return r < 0 ? 0 : r;
}

/* volcado del reproductor m (nada sin animación en +0x1C): sus flags, flags/acción (+0x20)/tiempo (+0xC)/velocidad
 * (+0x10), el frame actual y los extremos de la animación (+0x8 y +0xC de +0x1C) y, si el +0x4 (s16) de la pista de
 * +0x1C → +0x4 es negativo, los frames de sus +0x6 claves (+0x10, floats). Los floats van al printf como double
 * (crset 6); los argumentos se convierten en el orden del asm. */
/* -Warray-bounds de GCC con DP() de un puntero que puede ser NULL: falso positivo (T5.32) */
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Warray-bounds"
void fn_8006C698(void* m) {
    u32 a, p, t;
    s32 f0, f1, f2, i;

    if (MC_U32(m, 0x1C) == 0) return;
    print_mot_flags(m);
    GLIB_DPrintf((const char*)lbl_802013E8, MC_U32(m, 0x0), MC_U32(m, 0x20), (f64)MC_F32(m, 0xC), (f64)MC_F32(m, 0x10));
    f0 = m2_frame(MC_F32(m, 0xC));
    a = MC_U32(m, 0x1C);
    f1 = m2_frame(MC_F32(DP(u8, a), 0x8));
    f2 = m2_frame(MC_F32(DP(u8, a), 0xC));
    GLIB_DPrintf((const char*)lbl_80201410, f0, f1, (f64)MC_F32(DP(u8, a), 0x8), f2, (f64)MC_F32(DP(u8, a), 0xC));
    p = MC_U32(DP(u8, MC_U32(m, 0x1C)), 0x4);
    t = MC_U32(DP(u8, p), 0x10);
    if (((gs16*)DP(u8, p + 0x4u))->v >= 0) return;
    for (i = 0; i < ((gs16*)DP(u8, p + 0x6u))->v; i++, t += 4) {
        GLIB_DPrintf((const char*)lbl_80279050, m2_frame(DP(gf32, t)->v));
    }
    GLIB_DPrintf((const char*)lbl_80279040);
}
#pragma GCC diagnostic pop

/* 1 si fn_8006E10C(tabla i, a) encuentra algo en alguna de las +0x38 tablas de +0x34 (cuenta y tabla releídas en cada
 * vuelta; índice en u32 como el lwzx del asm); 0 si no */
s32 fn_8006E3F8(void* p, u32 a) {
    s32 i;

    for (i = 0; i < MC_S32(p, 0x38); i++) {
        if (fn_8006E10C(DP(u8, DP(gu32, MC_U32(p, 0x34) + (u32)i * 4u)->v), (s32)a) != 0) return 1;
    }
    return 0;
}
#endif
