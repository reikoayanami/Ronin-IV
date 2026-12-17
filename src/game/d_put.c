/* RKO (04/10/26 09:07) — T5.53: game/d_put.c (0x80085D44-0x80086478, G4NJDA; la split ya existía pero sin Object en configure.py, dtk enlazaba su asm extraído; sin parches de SCON4): fn_80085D44, carga de la textura del dibujo 2D (tex2d, pantalla de texto) en GX. En el DOL, su asm original; en el port, C. */
#include "guest/gmem.h"
#include "game/cxx.h"

EXTERN_C_BEGIN
void fn_80085D44(u32 tex, s32 a, u8 idx, u8 frame, u8 tlut);
EXTERN_C_END

#if defined(__MWERKS__)
void GXInitTexObj();
void GXInitTexObjCI();
void GXInitTexObjLOD();
void GXInitTlutObj();
void GXLoadTexObj();
void GXLoadTlut();
void GXSetNumTevStages();
void GXSetNumTexGens();
void GXSetTevDirect();
void GXSetTevOrder();
void GXSetTevSwapMode();
void GXSetTevSwapModeTable();
void GXSetTexCoordGen2();
void __assert();
void fn_80085890();
void fn_80085B2C();
void fn_80086478();
void fn_800868B0();
void fn_800CC508();
void fn_800CC518();
void fn_800CC52C();
void fn_800CC540();
extern u8 lbl_8020BD08[];
extern u8 lbl_802770F0[4];
extern const gf32 lbl_802792C0;
extern const gf64 lbl_80279310;
extern const u8 lbl_80279318[2];


asm void fn_80085D44(u32 tex, s32 a, u8 idx, u8 frame, u8 tlut) {
    nofralloc
    stwu r1, -0x80(r1)
    mflr r0
    stw r0, 0x84(r1)
    stmw r26, 0x68(r1)
    mr r30, r3
    mr r26, r4
    mr r29, r5
    mr r27, r6
    mr r28, r7
    lwz r0, lbl_802770F0(r13)
    rlwinm. r0, r0, 0, 26, 26
    beq lbl_80085DA8
    li r3, 0x0
    li r4, 0x0
    li r5, 0x1
    li r6, 0x2
    li r7, 0x3
    bl GXSetTevSwapModeTable
    li r3, 0x0
    li r4, 0x0
    li r5, 0x0
    bl GXSetTevSwapMode
    lwz r0, lbl_802770F0(r13)
    rlwinm r0, r0, 0, 27, 25
    stw r0, lbl_802770F0(r13)
lbl_80085DA8:
    lwz r0, lbl_802770F0(r13)
    rlwinm. r0, r0, 0, 25, 25
    beq lbl_80085DC8
    li r3, 0x0
    bl GXSetTevDirect
    lwz r0, lbl_802770F0(r13)
    rlwinm r0, r0, 0, 26, 24
    stw r0, lbl_802770F0(r13)
lbl_80085DC8:
    cmplwi r30, 0x0
    beq lbl_8008616C
    lwz r0, 0x0(r30)
    cmplw r0, r29
    bgt lbl_80085DE0
    li r29, 0x0
lbl_80085DE0:
    slwi r3, r29, 2
    addi r0, r3, 0x4
    lwzx r31, r30, r0
    lwz r3, 0x0(r31)
    cmplw r3, r27
    bgt lbl_80085E04
    divwu r0, r27, r3
    mullw r0, r0, r3
    subf r27, r0, r27
lbl_80085E04:
    lhz r3, 0x14(r31)
    cmplwi r3, 0x0
    beq lbl_80085E28
    cmplw r3, r28
    bgt lbl_80085E34
    divwu r0, r28, r3
    mullw r0, r0, r3
    subf r28, r0, r28
    b lbl_80085E34
lbl_80085E28:
    rlwinm. r0, r26, 0, 26, 26
    beq lbl_80085E34
    li r28, 0x0
lbl_80085E34:
    li r3, 0x1
    bl GXSetNumTexGens
    li r3, 0x0
    li r4, 0x0
    li r5, 0x4
    li r6, 0x3c
    li r7, 0x0
    li r8, 0x7d
    bl GXSetTexCoordGen2
    rlwinm. r0, r26, 0, 27, 27
    li r29, 0x0
    li r30, 0x0
    bne lbl_80085FB0
    lis r4, lbl_8020BD08@ha
    lwz r3, 0xc(r31)
    lhau r0, lbl_8020BD08@l(r4)
    cmplw r3, r0
    bne lbl_80085E84
    li r30, 0x1
    b lbl_80085F10
lbl_80085E84:
    addi r5, r4, 0x2
    lha r0, 0x2(r4)
    cmplw r3, r0
    bne lbl_80085E9C
    li r30, 0x1
    b lbl_80085F10
lbl_80085E9C:
    lhau r0, 0x2(r5)
    cmplw r3, r0
    bne lbl_80085EB0
    li r30, 0x1
    b lbl_80085F10
lbl_80085EB0:
    lhau r0, 0x2(r5)
    cmplw r3, r0
    bne lbl_80085EC4
    li r30, 0x1
    b lbl_80085F10
lbl_80085EC4:
    lhau r0, 0x2(r5)
    cmplw r3, r0
    bne lbl_80085ED8
    li r30, 0x1
    b lbl_80085F10
lbl_80085ED8:
    lhau r0, 0x2(r5)
    cmplw r3, r0
    bne lbl_80085EEC
    li r30, 0x1
    b lbl_80085F10
lbl_80085EEC:
    lhau r0, 0x2(r5)
    cmplw r3, r0
    bne lbl_80085F00
    li r30, 0x1
    b lbl_80085F10
lbl_80085F00:
    lha r0, 0x2(r5)
    cmplw r3, r0
    bne lbl_80085F10
    li r30, 0x1
lbl_80085F10:
    lwz r3, 0x10(r31)
    lha r0, 0x0(r4)
    cmplw r3, r0
    bne lbl_80085F28
    li r29, 0x1
    b lbl_80085FB0
lbl_80085F28:
    lhau r0, 0x2(r4)
    cmplw r3, r0
    bne lbl_80085F3C
    li r29, 0x1
    b lbl_80085FB0
lbl_80085F3C:
    lhau r0, 0x2(r4)
    cmplw r3, r0
    bne lbl_80085F50
    li r29, 0x1
    b lbl_80085FB0
lbl_80085F50:
    lhau r0, 0x2(r4)
    cmplw r3, r0
    bne lbl_80085F64
    li r29, 0x1
    b lbl_80085FB0
lbl_80085F64:
    lhau r0, 0x2(r4)
    cmplw r3, r0
    bne lbl_80085F78
    li r29, 0x1
    b lbl_80085FB0
lbl_80085F78:
    lhau r0, 0x2(r4)
    cmplw r3, r0
    bne lbl_80085F8C
    li r29, 0x1
    b lbl_80085FB0
lbl_80085F8C:
    lhau r0, 0x2(r4)
    cmplw r3, r0
    bne lbl_80085FA0
    li r29, 0x1
    b lbl_80085FB0
lbl_80085FA0:
    lha r0, 0x2(r4)
    cmplw r3, r0
    bne lbl_80085FB0
    li r29, 0x1
lbl_80085FB0:
    lwz r7, 0x4(r31)
    cmpwi r7, 0xa
    bge lbl_80085FD4
    cmpwi r7, 0x7
    beq lbl_800860CC
    bge lbl_80085FE0
    cmpwi r7, 0x0
    bge lbl_80086098
    b lbl_800860CC
lbl_80085FD4:
    cmpwi r7, 0xe
    beq lbl_80086098
    b lbl_800860CC
lbl_80085FE0:
    lwz r0, 0x0(r31)
    cmplwi r7, 0x8
    li r6, 0x100
    slwi r3, r0, 2
    addi r7, r3, 0x18
    add r7, r31, r7
    bne lbl_80086000
    li r6, 0x10
lbl_80086000:
    rlwinm. r0, r26, 0, 26, 26
    beq lbl_80086034
    lhz r4, 0x14(r31)
    addi r3, r1, 0x10
    lwz r5, 0x8(r31)
    clrlwi r6, r6, 16
    addi r0, r4, 0x1
    mullw r0, r27, r0
    add r0, r28, r0
    slwi r0, r0, 2
    lwzx r4, r7, r0
    bl GXInitTlutObj
    b lbl_8008604C
lbl_80086034:
    slwi r0, r28, 2
    lwz r5, 0x8(r31)
    lwzx r4, r7, r0
    addi r3, r1, 0x10
    clrlwi r6, r6, 16
    bl GXInitTlutObj
lbl_8008604C:
    addi r3, r1, 0x10
    li r4, 0x0
    bl GXLoadTlut
    li r3, 0x0
    slwi r0, r27, 2
    stw r3, 0x8(r1)
    add r4, r31, r0
    mr r8, r30
    mr r9, r29
    lwz r5, 0xc(r31)
    addi r3, r1, 0x3c
    lwz r0, 0x10(r31)
    li r10, 0x0
    lwz r4, 0x18(r4)
    clrlwi r5, r5, 16
    lwz r7, 0x4(r31)
    clrlwi r6, r0, 16
    bl GXInitTexObjCI
    b lbl_800860DC
lbl_80086098:
    slwi r0, r27, 2
    lwz r5, 0xc(r31)
    add r3, r31, r0
    lwz r0, 0x10(r31)
    lwz r4, 0x18(r3)
    mr r8, r30
    mr r9, r29
    addi r3, r1, 0x3c
    clrlwi r5, r5, 16
    clrlwi r6, r0, 16
    li r10, 0x0
    bl GXInitTexObj
    b lbl_800860DC
lbl_800860CC:
    la r3, lbl_80279310(r2)
    li r4, 0x2fa
    la r5, lbl_80279318(r2)
    bl __assert
lbl_800860DC:
    rlwinm. r0, r26, 0, 25, 25
    beq lbl_80086110
    lfs f1, lbl_802792C0(r2)
    addi r3, r1, 0x3c
    li r4, 0x0
    li r5, 0x0
    fmr f2, f1
    li r6, 0x0
    fmr f3, f1
    li r7, 0x0
    li r8, 0x0
    bl GXInitTexObjLOD
    b lbl_80086138
lbl_80086110:
    lfs f1, lbl_802792C0(r2)
    addi r3, r1, 0x3c
    li r4, 0x5
    li r5, 0x1
    fmr f2, f1
    li r6, 0x0
    fmr f3, f1
    li r7, 0x0
    li r8, 0x0
    bl GXInitTexObjLOD
lbl_80086138:
    addi r3, r1, 0x3c
    li r4, 0x0
    bl GXLoadTexObj
    li r3, 0x1
    bl GXSetNumTevStages
    li r3, 0x0
    li r4, 0x0
    li r5, 0x0
    li r6, 0x4
    bl GXSetTevOrder
    mr r3, r26
    bl fn_80085890
    b lbl_80086464
lbl_8008616C:
    rlwinm. r0, r26, 0, 24, 27
    beq lbl_80086438
    cmpwi r0, 0x30
    beq lbl_80086284
    bge lbl_80086198
    cmpwi r0, 0x20
    beq lbl_80086214
    bge lbl_80086464
    cmpwi r0, 0x10
    beq lbl_800861A4
    b lbl_80086464
lbl_80086198:
    cmpwi r0, 0x40
    beq lbl_80086308
    b lbl_80086464
lbl_800861A4:
    bl fn_800868B0
    mr r3, r26
    bl fn_80085890
    li r3, 0xc
    bl fn_80085B2C
    mr r4, r3
    addi r3, r1, 0x3c
    li r5, 0x140
    li r6, 0xf0
    li r7, 0x4
    li r8, 0x0
    li r9, 0x0
    li r10, 0x0
    bl GXInitTexObj
    lfs f1, lbl_802792C0(r2)
    addi r3, r1, 0x3c
    li r4, 0x5
    li r5, 0x1
    fmr f2, f1
    li r6, 0x0
    fmr f3, f1
    li r7, 0x0
    li r8, 0x0
    bl GXInitTexObjLOD
    addi r3, r1, 0x3c
    li r4, 0x0
    bl GXLoadTexObj
    b lbl_80086464
lbl_80086214:
    bl fn_800868B0
    mr r3, r26
    bl fn_80085890
    li r3, 0xc
    bl fn_80085B2C
    mr r4, r3
    addi r3, r1, 0x3c
    li r5, 0x140
    li r6, 0xf0
    li r7, 0x4
    li r8, 0x0
    li r9, 0x0
    li r10, 0x0
    bl GXInitTexObj
    lfs f1, lbl_802792C0(r2)
    addi r3, r1, 0x3c
    li r4, 0x0
    li r5, 0x0
    fmr f2, f1
    li r6, 0x1
    fmr f3, f1
    li r7, 0x0
    li r8, 0x0
    bl GXInitTexObjLOD
    addi r3, r1, 0x3c
    li r4, 0x0
    bl GXLoadTexObj
    b lbl_80086464
lbl_80086284:
    bl fn_800CC508
    mr r28, r3
    bl fn_800868B0
    mr r3, r26
    bl fn_80085890
    bl fn_800CC518
    mr r27, r3
    bl fn_800CC52C
    mr r26, r3
    bl fn_800CC540
    mr r4, r3
    mr r3, r28
    mr r5, r26
    mr r6, r27
    li r7, 0x6
    li r8, 0x0
    li r9, 0x0
    li r10, 0x0
    bl GXInitTexObj
    lfs f1, lbl_802792C0(r2)
    mr r3, r28
    li r4, 0x1
    li r5, 0x1
    fmr f2, f1
    li r6, 0x0
    fmr f3, f1
    li r7, 0x0
    li r8, 0x0
    bl GXInitTexObjLOD
    mr r3, r28
    li r4, 0x0
    bl GXLoadTexObj
    b lbl_80086464
lbl_80086308:
    bl fn_80086478
    bl fn_800CC518
    mr r27, r3
    bl fn_800CC52C
    mr r26, r3
    bl fn_800CC540
    mr r4, r3
    mr r5, r26
    mr r6, r27
    addi r3, r1, 0x3c
    li r7, 0x6
    li r8, 0x0
    li r9, 0x0
    li r10, 0x0
    bl GXInitTexObj
    bl fn_800CC518
    mr r27, r3
    bl fn_800CC52C
    mr r26, r3
    bl fn_800CC540
    mr r4, r3
    mr r5, r26
    mr r6, r27
    addi r3, r1, 0x3c
    li r7, 0x1
    li r8, 0x0
    li r9, 0x0
    li r10, 0x0
    bl GXInitTexObj
    lfs f1, lbl_802792C0(r2)
    addi r3, r1, 0x3c
    li r4, 0x0
    li r5, 0x0
    fmr f2, f1
    li r6, 0x0
    fmr f3, f1
    li r7, 0x0
    li r8, 0x0
    bl GXInitTexObjLOD
    addi r3, r1, 0x3c
    li r4, 0x1
    bl GXLoadTexObj
    bl fn_800CC518
    extrwi r28, r3, 15, 16
    bl fn_800CC52C
    extrwi r27, r3, 15, 16
    bl fn_800CC518
    clrlwi r26, r3, 16
    bl fn_800CC52C
    clrlwi r0, r3, 16
    mullw r26, r0, r26
    bl fn_800CC540
    mr r0, r3
    mr r5, r27
    mr r6, r28
    addi r3, r1, 0x1c
    add r4, r0, r26
    li r7, 0x3
    li r8, 0x0
    li r9, 0x0
    li r10, 0x0
    bl GXInitTexObj
    lfs f1, lbl_802792C0(r2)
    addi r3, r1, 0x1c
    li r4, 0x0
    li r5, 0x0
    fmr f2, f1
    li r6, 0x0
    fmr f3, f1
    li r7, 0x0
    li r8, 0x0
    bl GXInitTexObjLOD
    addi r3, r1, 0x1c
    li r4, 0x0
    bl GXLoadTexObj
    b lbl_80086464
lbl_80086438:
    li r3, 0x0
    bl GXSetNumTexGens
    li r3, 0x1
    bl GXSetNumTevStages
    li r3, 0x0
    li r4, 0xff
    li r5, 0xff
    li r6, 0x4
    bl GXSetTevOrder
    li r3, 0xf
    bl fn_80085890
lbl_80086464:
    lmw r26, 0x68(r1)
    lwz r0, 0x84(r1)
    mtlr r0
    addi r1, r1, 0x80
    blr
}

#else
/* RKO (04/10/26 09:09) — T5.53: C del port de fn_80085D44, desde el asm. Prepara la textura del dibujo 2D en GX:
 *   1. Si lbl_802770F0 lo marca, deshace la tabla de swap (0x20) y el TEV indirecto (0x40) de dibujos anteriores.
 *   2. Con tex (registro de texturas: +0 número de entradas, +4 entradas): entrada idx (0 si no existe), imagen frame
 *      y paleta tlut, los dos módulo su número (con divwu: n = 0 deja el valor). Coordenadas de textura 0 sin matriz;
 *      repetición en s/t si el ancho/alto está en lbl_8020BD08 (potencias de 2; nunca con el bit 0x10 de a). Formatos
 *      0-6 y 0xE directos, 8-9 con paleta (TLUT 0; con el bit 0x20, paleta frame · (n_paletas + 1) + tlut), el resto
 *      __assert (y sigue, como el asm). Filtro lineal salvo el bit 0x40. Etapa 0 del TEV con fn_80085890(a).
 *   3. Sin tex, por a & 0xF0: 0 sin textura (rasterizado, fn_80085890(0xF)); 0x10/0x20 la copia de pantalla
 *      (fn_80085B2C(0xC), 320x240 RGBA8, filtro lineal / bias clamp); 0x30 el fotograma de vídeo (texobj de
 *      fn_800CC508, RGBA8? fmt 6); 0x40 vídeo en dos planos (fmt 1 en la textura 1 y fmt 3 a media resolución en la 0,
 *      tras la primera llamada a GXInitTexObj que el asm pisa); otros, nada.
 * Entrada del registro: +0 número de imágenes, +4 formato, +8 formato de la paleta, +0xC ancho, +0x10 alto, +0x14 u16
 * número de paletas por imagen, +0x18 imágenes[n] y detrás las paletas. Las direcciones de imagen y paleta pasan a
 * GX sin comprobar (GP_RAW), como el asm, que no las lee. */
#include "game/sdk.h"   /* gnames.h: __assert del DOL */
#include "guest/ppcint.h"

#define D_U32(a) (DP(gu32, (u32)(a))->v)
extern gu32 lbl_802770F0;           /* estado GX sucio del dibujo 2D (code_800854d0.c) */
extern gs16 lbl_8020BD08[8];        /* 8, 16, … : tamaños que repiten */
extern const gf32 lbl_802792C0;     /* 0.0 */
extern char lbl_80279310[];         /* "d_put.c" */
extern char lbl_80279318[];         /* "0" */
void __assert(char* file, int line, char* cond);
void GXSetTevSwapModeTable(int id, int r, int g, int b, int a);
void GXSetTevSwapMode(u32 stage, u32 ras_sel, u32 tex_sel);
void GXSetTevDirect(int stage);
void GXSetNumTexGens(u8 n);
void GXSetTexCoordGen2(u32 dst, u32 func, u32 src, u32 mtx, u8 normalize, u32 pt_mtx);
void GXInitTlutObj(void* obj, void* lut, u32 fmt, u16 n_entries);
void GXLoadTlut(void* obj, u32 name);
void GXInitTexObj(void* obj, void* image, u16 w, u16 h, u32 fmt, u32 wrap_s, u32 wrap_t, u8 mipmap);
void GXInitTexObjCI(void* obj, void* image, u16 w, u16 h, u32 fmt, u32 wrap_s, u32 wrap_t, u8 mipmap, u32 tlut_name);
void GXInitTexObjLOD(void* obj, u32 min_filt, u32 mag_filt, f32 min_lod, f32 max_lod, f32 lod_bias, u8 bias_clamp,
                     u8 edge_lod, u32 max_aniso);
void GXLoadTexObj(void* obj, u32 id);
void GXSetNumTevStages(u8 n);
void GXSetTevOrder(u32 stage, u32 coord, u32 map, u32 color);
void fn_80085890(u32 m);
void* fn_80085B2C(s32 cmd);
void fn_80086478(void);
void fn_800868B0(void);
void* fn_800CC508(void);
u16 fn_800CC518(void);
u16 fn_800CC52C(void);
s32 fn_800CC540(void);

/* ¿v está en la tabla de tamaños que repiten? (lha: el valor de la tabla con signo, comparado sin signo) */
static u32 d_put_pow2(u32 v) {
    s32 j;

    for (j = 0; j < 8; j++) {
        if (v == (u32)(s32)lbl_8020BD08[j].v) return 1;
    }
    return 0;
}

void fn_80085D44(u32 tex, s32 a, u8 idx, u8 frame, u8 tlut) {
    u32 i = idx, f = frame, t = tlut;
    u8 obj[0x20] __attribute__((aligned(8)));

    if (lbl_802770F0.v & 0x20) {
        GXSetTevSwapModeTable(0, 0, 1, 2, 3);
        GXSetTevSwapMode(0, 0, 0);
        lbl_802770F0.v &= ~0x20u;
    }
    if (lbl_802770F0.v & 0x40) {
        GXSetTevDirect(0);
        lbl_802770F0.v &= ~0x40u;
    }
    if (tex != 0) {
        u32 e, n, sub, fmt, ws = 0, wt = 0;

        if (!(D_U32(tex) > i)) i = 0;
        e = D_U32(tex + i * 4 + 4);
        n = D_U32(e);
        if (!(n > f)) f = f - PPC_DIVWU(f, n) * n;
        sub = DP(gu16, e + 0x14)->v;
        if (sub != 0) {
            if (!(sub > t)) t = t - PPC_DIVWU(t, sub) * sub;
        } else if (a & 0x20) {
            t = 0;
        }
        GXSetNumTexGens(1);
        GXSetTexCoordGen2(0, 0, 4, 0x3C, 0, 0x7D);
        if (!(a & 0x10)) {
            ws = d_put_pow2(D_U32(e + 0xC));
            wt = d_put_pow2(D_U32(e + 0x10));
        }
        fmt = D_U32(e + 4);
        if ((s32)fmt == 8 || (s32)fmt == 9) {
            u8 tlo[0xC] __attribute__((aligned(4)));
            u32 lut = e + D_U32(e) * 4 + 0x18;
            u16 nent = (fmt == 8) ? 0x10 : 0x100;

            /* RKO (24/10/26 17:44) — T7.9 (P2): solo en el port. GXInitTlutObj conserva los bits 21-23 de +4 y los bytes
             * +0xA-0xB, y GXLoadTlut manda +4 a la FIFO (BP 0x64) y copia +8 en la región de TLUT de __GXData: con tlo sin
             * iniciar, eso era basura de la pila del host. En la consola es basura de su pila; aquí, 0. */
            __builtin_memset(tlo, 0, sizeof tlo);
            if (a & 0x20) {
                u32 k = t + f * ((u32)DP(gu16, e + 0x14)->v + 1);

                GXInitTlutObj(tlo, GP_RAW(void, D_U32(lut + k * 4)), D_U32(e + 8), nent);
            } else {
                GXInitTlutObj(tlo, GP_RAW(void, D_U32(lut + t * 4)), D_U32(e + 8), nent);
            }
            GXLoadTlut(tlo, 0);
            {
                u32 w = D_U32(e + 0xC), h = D_U32(e + 0x10);
                u32 img = D_U32(e + f * 4 + 0x18);

                GXInitTexObjCI(obj, GP_RAW(void, img), (u16)w, (u16)h, D_U32(e + 4), ws, wt, 0, 0);
            }
        } else if (((s32)fmt >= 0 && (s32)fmt < 7) || (s32)fmt == 0xE) {
            u32 w = D_U32(e + 0xC), h = D_U32(e + 0x10);
            u32 img = D_U32(e + f * 4 + 0x18);

            GXInitTexObj(obj, GP_RAW(void, img), (u16)w, (u16)h, fmt, ws, wt, 0);
        } else {
            __assert(lbl_80279310, 0x2FA, lbl_80279318);
        }
        if (a & 0x40) {
            GXInitTexObjLOD(obj, 0, 0, lbl_802792C0.v, lbl_802792C0.v, lbl_802792C0.v, 0, 0, 0);
        } else {
            GXInitTexObjLOD(obj, 5, 1, lbl_802792C0.v, lbl_802792C0.v, lbl_802792C0.v, 0, 0, 0);
        }
        GXLoadTexObj(obj, 0);
        GXSetNumTevStages(1);
        GXSetTevOrder(0, 0, 0, 4);
        fn_80085890((u32)a);
        return;
    }
    switch (a & 0xF0) {
    case 0:
        GXSetNumTexGens(0);
        GXSetNumTevStages(1);
        GXSetTevOrder(0, 0xFF, 0xFF, 4);
        fn_80085890(0xF);
        break;
    case 0x10:
    case 0x20:
        fn_800868B0();
        fn_80085890((u32)a);
        GXInitTexObj(obj, fn_80085B2C(0xC), 0x140, 0xF0, 4, 0, 0, 0);
        if ((a & 0xF0) == 0x10) {
            GXInitTexObjLOD(obj, 5, 1, lbl_802792C0.v, lbl_802792C0.v, lbl_802792C0.v, 0, 0, 0);
        } else {
            GXInitTexObjLOD(obj, 0, 0, lbl_802792C0.v, lbl_802792C0.v, lbl_802792C0.v, 1, 0, 0);
        }
        GXLoadTexObj(obj, 0);
        break;
    case 0x30: {
        void* vo = fn_800CC508();
        u16 h, w;
        s32 img;

        fn_800868B0();
        fn_80085890((u32)a);
        h = fn_800CC518();
        w = fn_800CC52C();
        img = fn_800CC540();
        GXInitTexObj(vo, GP_RAW(void, img), w, h, 6, 0, 0, 0);
        GXInitTexObjLOD(vo, 1, 1, lbl_802792C0.v, lbl_802792C0.v, lbl_802792C0.v, 0, 0, 0);
        GXLoadTexObj(vo, 0);
        break;
    }
    case 0x40: {
        u8 obj2[0x20] __attribute__((aligned(8)));
        u32 h, w, h2, w2, sz;
        s32 img;

        fn_80086478();
        h = fn_800CC518();
        w = fn_800CC52C();
        img = fn_800CC540();
        GXInitTexObj(obj, GP_RAW(void, img), (u16)w, (u16)h, 6, 0, 0, 0);
        h = fn_800CC518();
        w = fn_800CC52C();
        img = fn_800CC540();
        GXInitTexObj(obj, GP_RAW(void, img), (u16)w, (u16)h, 1, 0, 0, 0);
        GXInitTexObjLOD(obj, 0, 0, lbl_802792C0.v, lbl_802792C0.v, lbl_802792C0.v, 0, 0, 0);
        GXLoadTexObj(obj, 1);
        h2 = ((u32)fn_800CC518() >> 1) & 0x7FFF;
        w2 = ((u32)fn_800CC52C() >> 1) & 0x7FFF;
        sz = (u32)fn_800CC518();
        sz = (u32)fn_800CC52C() * sz;
        img = fn_800CC540();
        GXInitTexObj(obj2, GP_RAW(void, (u32)img + sz), (u16)w2, (u16)h2, 3, 0, 0, 0);
        GXInitTexObjLOD(obj2, 0, 0, lbl_802792C0.v, lbl_802792C0.v, lbl_802792C0.v, 0, 0, 0);
        GXLoadTexObj(obj2, 0);
        break;
    }
    default:
        break;
    }
}
#endif
