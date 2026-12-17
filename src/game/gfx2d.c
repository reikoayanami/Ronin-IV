/* RKO (27/09/26 13:59) — RKO (27/09/26 13:59) — T5.31: trozo de una TU sin nombre (0x800868B0-0x80086CE8, G4NJDA): sistema 2D del juego (texturas por id, capas de objetos de textura, pantallas de texto). fn_80086ABC lo arranca (búfer de 0x8000 B, registro de texturas de n entradas, 4 capas, cmn de sistema, tarea de dibujo fn_80087428) y fn_800869A0 lo reinicia. En el DOL, su asm original; en el port, C. */
#include "guest/gmem.h"
#include "game/cxx.h"

EXTERN_C_BEGIN
EXTERN_C_END

#if defined(__MWERKS__)
void F_LoadMalloc();
void GXClearVtxDesc();
void GXInvalidateTexAll();
void GXSetArray();
void GXSetCullMode();
void GXSetNumTevStages();
void GXSetNumTexGens();
void GXSetTevOrder();
void GXSetTexCoordGen2();
void GXSetVtxAttrFmt();
void GXSetVtxDesc();
void SLIB_M_Free__FUlPv();
void TskExecFunc();
void TskSetPrevMalloc();
void fn_800710B0();
void fn_8007B80C();
void fn_8007B890();
void fn_8007C558();
void fn_8007F608();
void fn_8007F6B4();
void fn_8007FE50();
void fn_8007FE60();
void fn_80080484();
void fn_800804E0();
void fn_800804F8();
void fn_80080560();
void fn_800843B0();
void fn_8008440C();
void fn_80084474();
void fn_80084480();
void fn_80084FD4();
void fn_800852FC();
void fn_8008539C();
void fn_800853C8();
void fn_80085424();
void fn_80085B2C();
void fn_80086DBC();
void fn_80087428();
void fn_80087820();
void fn_800878C4();
void fn_80087AE8();
extern u8 lbl_8020179C[];
extern u8 lbl_8020AC74[];
extern u8 lbl_8020ADA4[];
extern u8 lbl_8020ADB4[];
extern u8 lbl_80222BA8[];
extern u8 lbl_80229320[];
extern u8 lbl_8022B140[];
extern u8 lbl_8022B168[];
extern u8 lbl_802770F4[4];
extern u8 lbl_80277100[4];
void set_DAT_80277148();
void fn_800868B0();
void fn_80086910();
void fn_800869A0();
void fn_80086A60();
void fn_80086ABC();

asm void fn_800868B0() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    li r3, 0x0
    li r4, 0x0
    stw r0, 0x14(r1)
    li r5, 0x4
    li r6, 0x3c
    li r7, 0x0
    li r8, 0x7d
    bl GXSetTexCoordGen2
    li r3, 0x1
    bl GXSetNumTexGens
    bl GXInvalidateTexAll
    li r3, 0x1
    bl GXSetNumTevStages
    li r3, 0x0
    li r4, 0x0
    li r5, 0x0
    li r6, 0x4
    bl GXSetTevOrder
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_80086910() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr. r31, r3
    beq lbl_8008698C
    li r3, 0x0
    bl GXSetCullMode
    bl GXClearVtxDesc
    b lbl_80086980
lbl_80086938:
    lwz r3, 0x0(r31)
    lwz r4, 0x4(r31)
    bl GXSetVtxDesc
    lwz r4, 0x0(r31)
    li r3, 0x0
    lwz r5, 0x8(r31)
    lwz r6, 0xc(r31)
    lbz r7, 0x10(r31)
    bl GXSetVtxAttrFmt
    lwz r0, 0x4(r31)
    cmpwi r0, 0x1
    beq lbl_8008697C
    lhz r0, 0x12(r31)
    lwz r3, 0x0(r31)
    lwz r4, 0x14(r31)
    clrlwi r5, r0, 24
    bl GXSetArray
lbl_8008697C:
    addi r31, r31, 0x18
lbl_80086980:
    lwz r0, 0x0(r31)
    cmpwi r0, 0xff
    bne lbl_80086938
lbl_8008698C:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800869A0() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    lwz r0, lbl_802770F4(r13)
    cmpwi r0, 0x0
    bne lbl_80086A50
    lis r3, lbl_8022B140@ha
    lwz r4, lbl_8022B140@l(r3)
    cmplwi r4, 0x0
    beq lbl_800869D4
    lis r3, lbl_80222BA8@ha
    addi r3, r3, lbl_80222BA8@l
    bl SLIB_M_Free__FUlPv
lbl_800869D4:
    lis r4, lbl_8022B140@ha
    lis r3, lbl_8022B168@ha
    addi r4, r4, lbl_8022B140@l
    li r0, 0x0
    stw r0, 0x4(r4)
    addi r3, r3, lbl_8022B168@l
    stw r0, 0x0(r4)
    stw r0, 0x8(r4)
    stw r0, 0xc(r4)
    bl fn_800853C8
    bl fn_8007FE50
    bl fn_8007F6B4
    bl fn_80084474
    lis r3, 0x1
    subi r3, r3, 0x5000
    bl fn_80087AE8
    li r3, 0x4000
    bl fn_80087AE8
    lis r3, lbl_8020ADB4@ha
    li r0, 0x0
    addi r4, r3, lbl_8020ADB4@l
    li r3, 0xf
    stw r0, 0x0(r4)
    stw r0, 0x4(r4)
    stw r0, 0x8(r4)
    stw r0, 0xc(r4)
    bl fn_80085B2C
    li r3, 0x2
    bl fn_800878C4
    bl fn_80087820
    bl fn_8007B80C
lbl_80086A50:
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_80086A60() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r3, lbl_8022B140@ha
    stw r0, 0x14(r1)
    addi r4, r3, lbl_8022B140@l
    li r0, 0x0
    lwz r3, 0x0(r4)
    stw r0, 0x8(r4)
    stw r3, 0x4(r4)
    stw r0, 0xc(r4)
    bl fn_80084FD4
    bl fn_8008440C
    li r0, 0x0
    stw r0, lbl_80277100(r13)
    bl fn_8007F608
    lis r3, lbl_8020ADA4@ha
    li r0, 0x0
    addi r3, r3, lbl_8020ADA4@l
    stw r0, 0xc(r3)
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_80086ABC() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    lis r5, lbl_80229320@ha
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    mr r31, r4
    stw r30, 0x18(r1)
    addi r30, r5, lbl_80229320@l
    stw r29, 0x14(r1)
    mr r29, r3
    lwz r0, lbl_802770F4(r13)
    cmpwi r0, 0x0
    bne lbl_80086C20
    bl fn_80086DBC
    lis r3, lbl_80222BA8@ha
    lis r4, 0x1
    addi r3, r3, lbl_80222BA8@l
    addi r4, r4, -0x8000
    bl F_LoadMalloc
    addi r5, r30, 0x1e20
    li r0, 0x0
    stw r3, 0x4(r5)
    mr r4, r29
    stw r3, 0x1e20(r30)
    addi r3, r30, 0x1e48
    stw r0, 0x8(r5)
    stw r0, 0xc(r5)
    bl fn_80085424
    addi r3, r30, 0x1e30
    bl fn_8008539C
    bl fn_8007FE50
    bl fn_8007F6B4
    bl fn_80084480
    lis r3, lbl_8020ADB4@ha
    li r29, 0x0
    addi r30, r3, lbl_8020ADB4@l
lbl_80086B4C:
    cmpwi r29, 0x1
    beq lbl_80086B58
    b lbl_80086B74
lbl_80086B58:
    addi r3, r29, 0x1
    li r4, 0x0
    li r6, 0x800
    li r5, 0x0
    bl fn_8007FE60
    stw r3, 0x0(r30)
    b lbl_80086B8C
lbl_80086B74:
    addi r3, r29, 0x1
    li r4, 0x26
    li r6, 0x400
    li r5, 0x0
    bl fn_8007FE60
    stw r3, 0x0(r30)
lbl_80086B8C:
    cmpwi r29, 0x3
    beq lbl_80086BCC
    bge lbl_80086BF0
    cmpwi r29, 0x2
    bge lbl_80086BA4
    b lbl_80086BF0
lbl_80086BA4:
    lwz r3, 0x0(r30)
    addi r4, r29, 0x1
    li r5, 0x1
    bl fn_800804E0
    lwz r3, 0x0(r30)
    addi r4, r29, 0x1
    li r5, 0x0
    li r6, 0xf0
    bl fn_80080484
    b lbl_80086BF0
lbl_80086BCC:
    lwz r3, 0x0(r30)
    addi r4, r29, 0x1
    li r5, 0x1
    bl fn_800804E0
    lwz r3, 0x0(r30)
    addi r4, r29, 0x1
    li r5, 0x140
    li r6, 0xf0
    bl fn_80080484
lbl_80086BF0:
    addi r29, r29, 0x1
    addi r30, r30, 0x4
    cmpwi r29, 0x4
    blt lbl_80086B4C
    li r3, 0x3000
    li r4, 0xa
    bl fn_80080560
    li r3, 0x0
    li r4, 0xb
    bl fn_800804F8
    li r3, 0x1
    bl fn_8007C558
lbl_80086C20:
    clrlwi. r0, r31, 28
    bne lbl_80086C64
    lis r3, lbl_8020179C@ha
    li r4, 0x800
    addi r3, r3, lbl_8020179C@l
    bl fn_800710B0
    lis r4, lbl_8020AC74@ha
    mr r29, r3
    lis r5, 0x10
    li r3, 0x0
    addi r6, r4, lbl_8020AC74@l
    mr r4, r29
    addi r5, r5, 0x800
    bl fn_800843B0
    mr r3, r29
    li r4, 0xc
    bl fn_800852FC
lbl_80086C64:
    lwz r0, lbl_802770F4(r13)
    cmpwi r0, 0x0
    bne lbl_80086CC4
    li r3, 0x4
    bl fn_80085B2C
    li r3, 0x0
    bl set_DAT_80277148
    lis r4, fn_80087428@ha
    li r3, 0x13
    addi r4, r4, fn_80087428@l
    li r5, 0x50
    bl TskSetPrevMalloc
    li r0, 0x0
    stw r0, 0x0(r3)
    bl TskExecFunc
    rlwinm. r0, r31, 0, 26, 27
    beq lbl_80086CC4
    rlwinm. r0, r31, 0, 27, 27
    beq lbl_80086CBC
    li r3, 0x0
    bl fn_8007B890
    b lbl_80086CC4
lbl_80086CBC:
    li r3, 0x1
    bl fn_8007B890
lbl_80086CC4:
    li r0, 0x1
    stw r0, lbl_802770F4(r13)
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

#else
#include "game/slib.h"
#include "game/tsk.h"

typedef struct DISC_STRUCT Gfx2dBuf {
    DISC_PTR(u8) base;         /* 0x0 búfer de 0x8000 B */
    DISC_PTR(u8) cur;          /* 0x4 */
    u32 used;                  /* 0x8 */
    u32 count;                 /* 0xC */
} Gfx2dBuf;

extern gs32 lbl_802770F4;           /* sistema 2D arrancado */
extern gs32 lbl_80277100;
extern Gfx2dBuf lbl_8022B140;
extern u8 lbl_8022B168[];           /* registro de texturas (texture.c) */
extern u8 lbl_8022B150[];           /* color por defecto (0x18 B) */
extern gu32 lbl_8020ADB4[4];        /* pantallas de texto */
extern u8 lbl_8020ADA4[];
extern u8 lbl_8020179C[];           /* ruta del cmn de sistema */
extern u8 lbl_8020AC74[];
void fn_800853C8(void* t);
void fn_80085424(void* t, u16 n);
void fn_8008539C(void* c);
s32 fn_800852FC(void* data, u16 id);
void* fn_800710B0(char* path, u32 flags);
void fn_80086DBC(void);
void fn_8007FE50(void);
void fn_8007F6B4(void);
void fn_8007F608(void);
void fn_80084480(void);
void fn_80084474(void);
void fn_8008440C(void);
void fn_80084FD4(void);
u32 fn_8007FE60(s32 i, s32 a, s32 b, s32 size);
void fn_800804E0(u32 h, s32 i, s32 x);
void fn_80080484(u32 h, s32 i, s32 x, s32 y);
void fn_80080560(s32 a, s32 b);
void fn_800804F8(s32 a, s32 b);
void fn_8007C558(s32 x);
void fn_800843B0(s32 a, void* data, u32 flags, void* p);
void* fn_80085B2C(s32 x); /* T5.46: devuelve un puntero (code_800854d0.c) */
void set_DAT_80277148(s32 x);
void fn_80087428(void);
void fn_8007B890(s32 x);
void fn_80087AE8(u32 x);
void fn_800878C4(s32 x);
void fn_80087820(void);
s32 fn_8007B80C(void); /* T5.46: devuelve valor (code_8007a850.c) */

/* reiniciar el sistema 2D (solo si no está arrancado) */
void fn_800869A0(void) {
    if (lbl_802770F4.v == 0) {
        if (lbl_8022B140.base != 0) {
            SLIB_M_Free(GADDR(lbl_80222BA8), DP(void, lbl_8022B140.base));
        }
        lbl_8022B140.cur = 0;
        lbl_8022B140.base = 0;
        lbl_8022B140.used = 0;
        lbl_8022B140.count = 0;
        fn_800853C8(lbl_8022B168);
        fn_8007FE50();
        fn_8007F6B4();
        fn_80084474();
        fn_80087AE8(0xB000);
        fn_80087AE8(0x4000);
        lbl_8020ADB4[0].v = 0;
        lbl_8020ADB4[1].v = 0;
        lbl_8020ADB4[2].v = 0;
        lbl_8020ADB4[3].v = 0;
        fn_80085B2C(0xF);
        fn_800878C4(2);
        fn_80087820();
        fn_8007B80C();
    }
}

/* vaciar el búfer y las capas (cada escena) */
void fn_80086A60(void) {
    lbl_8022B140.used = 0;
    lbl_8022B140.cur = lbl_8022B140.base;
    lbl_8022B140.count = 0;
    fn_80084FD4();
    fn_8008440C();
    lbl_80277100.v = 0;
    fn_8007F608();
    ((gu32*)(lbl_8020ADA4 + 0xC))->v = 0;
}

/* arrancar el sistema 2D con un registro de ntex texturas; flags & 0xF = sin cmn de sistema, 0x30 = modo */
void fn_80086ABC(u16 ntex, u32 flags) {
    s32 i;

    if (lbl_802770F4.v == 0) {
        fn_80086DBC();
        DP_SET(lbl_8022B140.base, (u8*)F_LoadMalloc(lbl_80222BA8, 0x8000));
        lbl_8022B140.cur = lbl_8022B140.base;
        lbl_8022B140.used = 0;
        lbl_8022B140.count = 0;
        fn_80085424(lbl_8022B168, ntex);
        fn_8008539C(lbl_8022B150);
        fn_8007FE50();
        fn_8007F6B4();
        fn_80084480();
        for (i = 0; i < 4; i++) {
            if (i == 1) {
                lbl_8020ADB4[i].v = fn_8007FE60(i + 1, 0, 0, 0x800);
            } else {
                lbl_8020ADB4[i].v = fn_8007FE60(i + 1, 0x26, 0, 0x400);
            }
            if (i == 2) {
                fn_800804E0(lbl_8020ADB4[i].v, i + 1, 1);
                fn_80080484(lbl_8020ADB4[i].v, i + 1, 0, 0xF0);
            } else if (i == 3) {
                fn_800804E0(lbl_8020ADB4[i].v, i + 1, 1);
                fn_80080484(lbl_8020ADB4[i].v, i + 1, 0x140, 0xF0);
            }
        }
        fn_80080560(0x3000, 0xA);
        fn_800804F8(0, 0xB);
        fn_8007C558(1);
    }
    if (!(flags & 0xF)) {
        void* sys = fn_800710B0((char*)lbl_8020179C, 0x800);

        fn_800843B0(0, sys, 0x100800, lbl_8020AC74);
        fn_800852FC(sys, 0xC);
    }
    if (lbl_802770F4.v == 0) {
        gu32* d;

        fn_80085B2C(4);
        set_DAT_80277148(0);
        d = (gu32*)TskSetPrevMalloc(0x13, GFNP(fn_80087428), 0x50);
        d->v = 0;
        TskExecFunc((void*)d);
        if (flags & 0x30) {
            if (flags & 0x10) {
                fn_8007B890(0);
            } else {
                fn_8007B890(1);
            }
        }
    }
    lbl_802770F4.v = 1;
}

/* RKO (02/10/26 21:42) — T5.50: fn_80086910, formato de vértices de las primitivas 2D desde una tabla de descriptores
 * de 0x18 B terminada en attr == 0xFF (lbl_8020ADC4, lbl_8020AE84…): sin culling, vaciar la descripción y, por cada
 * atributo, su modo, su formato en el VAT 0 y, si no es directo (type != 1), su array (stride como u8). Cada campo se
 * lee en su sitio, después de la llamada anterior (como el asm). desc NULL: no hace nada. */
typedef struct DISC_STRUCT Gfx2dVtxDesc {
    u32 attr;   /* 0x00 GXAttr; 0xFF = fin de la tabla */
    u32 type;   /* 0x04 GXAttrType (1 = directo) */
    u32 cnt;    /* 0x08 GXCompCnt */
    u32 comp;   /* 0x0C GXCompType */
    u8 frac;    /* 0x10 */
    u8 pad11;
    u16 stride; /* 0x12 */
    u32 array;  /* 0x14 base del array (no se desreferencia aquí) */
} Gfx2dVtxDesc;
GMEM_ASSERT_SIZE(Gfx2dVtxDesc, 0x18);

void GXSetCullMode(s32 mode);
void GXClearVtxDesc(void);
void GXSetVtxDesc(int attr, int type);
void GXSetVtxAttrFmt(int vtxfmt, int attr, int cnt, int type, u8 frac);
void GXSetArray(s32 attr, void* base, u8 stride);
void fn_80086910(void* desc);

void fn_80086910(void* desc) {
    Gfx2dVtxDesc* d = (Gfx2dVtxDesc*)desc;

    if (d == NULL) return;
    GXSetCullMode(0);
    GXClearVtxDesc();
    for (; (s32)d->attr != 0xFF; d++) {
        GXSetVtxDesc((int)d->attr, (int)d->type);
        GXSetVtxAttrFmt(0, (int)d->attr, (int)d->cnt, (int)d->comp, d->frac);
        if ((s32)d->type != 1) GXSetArray((s32)d->attr, GP_RAW(void, d->array), (u8)d->stride);
    }
}

/* RKO (04/10/26 09:29) — T5.53: fn_800868B0, desde el asm: textura 0 por las coordenadas 0 sin matriz, caché de
 * texturas invalidada y una etapa del TEV (textura 0 × color 0). La usa fn_80085D44 antes de la copia de pantalla. */
void GXSetTexCoordGen2(u32 dst, u32 func, u32 src, u32 mtx, u8 normalize, u32 pt_mtx);
void GXSetNumTexGens(u8 n);
void GXInvalidateTexAll(void);
void GXSetNumTevStages(u8 n);
void GXSetTevOrder(u32 stage, u32 coord, u32 map, u32 color);
void fn_800868B0(void) {
    GXSetTexCoordGen2(0, 0, 4, 0x3C, 0, 0x7D);
    GXSetNumTexGens(1);
    GXInvalidateTexAll();
    GXSetNumTevStages(1);
    GXSetTevOrder(0, 0, 0, 4);
}
#endif
