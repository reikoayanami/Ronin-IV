/* RKO (09/10/26 20:03) — T5.57: game/eft_main.c (0x800E592C-0x800E5BC0, G4NJDA; TU del mapa sin fuente hasta ahora, dtk enlazaba su asm extraído; sin parches de SCON4 en el rango según inventory.csv; decomp propio desde el asm de GNT4): texturas de los efectos (GXTexObj, y su TLUT en los formatos CI, desde un descriptor de imagen de efecto; 2 funciones). En el DOL, su asm original; en el port, C */
#include "guest/gmem.h"
#include "game/cxx.h"

EXTERN_C_BEGIN
EXTERN_C_END

#if defined(__MWERKS__)
void GXInitTexObj();
void GXInitTexObjCI();
void GXInitTlutObj();
void GXLoadTexObj();
void GXLoadTlut();
void __assert();
extern u8 lbl_802029A0[];
extern const u8 lbl_8027A018[2];
void fn_800E592C();
void fn_800E5A84();

asm void fn_800E592C() {
    nofralloc
    stwu r1, -0x50(r1)
    mflr r0
    stw r0, 0x54(r1)
    stw r31, 0x4c(r1)
    mr r31, r6
    stw r30, 0x48(r1)
    mr r30, r3
    stw r29, 0x44(r1)
    mr r29, r7
    stw r28, 0x40(r1)
    mr r28, r4
    lwz r8, 0x4(r3)
    cmpwi r8, 0xa
    bge lbl_800E597C
    cmpwi r8, 0x7
    beq lbl_800E5A44
    bge lbl_800E5988
    cmpwi r8, 0x0
    bge lbl_800E5A0C
    b lbl_800E5A44
lbl_800E597C:
    cmpwi r8, 0xe
    beq lbl_800E5A0C
    b lbl_800E5A44
lbl_800E5988:
    lwz r0, 0x0(r30)
    slwi r4, r5, 2
    cmplwi r8, 0x8
    lwz r5, 0x8(r30)
    slwi r6, r0, 2
    addi r3, r1, 0x10
    addi r6, r6, 0x18
    li r0, 0x100
    add r6, r30, r6
    lwzx r4, r6, r4
    bne lbl_800E59B8
    li r0, 0x10
lbl_800E59B8:
    clrlwi r6, r0, 16
    bl GXInitTlutObj
    addi r3, r1, 0x10
    li r4, 0x0
    bl GXLoadTlut
    li r3, 0x0
    slwi r0, r28, 2
    stw r3, 0x8(r1)
    add r4, r30, r0
    mr r8, r29
    mr r9, r29
    lwz r5, 0xc(r30)
    addi r3, r1, 0x1c
    lwz r0, 0x10(r30)
    li r10, 0x0
    lwz r4, 0x18(r4)
    clrlwi r5, r5, 16
    lwz r7, 0x4(r30)
    clrlwi r6, r0, 16
    bl GXInitTexObjCI
    b lbl_800E5A58
lbl_800E5A0C:
    slwi r0, r28, 2
    lwz r5, 0xc(r30)
    add r3, r30, r0
    lwz r0, 0x10(r30)
    lwz r4, 0x18(r3)
    mr r7, r8
    mr r8, r29
    mr r9, r29
    addi r3, r1, 0x1c
    clrlwi r5, r5, 16
    clrlwi r6, r0, 16
    li r10, 0x0
    bl GXInitTexObj
    b lbl_800E5A58
lbl_800E5A44:
    lis r3, lbl_802029A0@ha
    li r4, 0x1b4
    addi r3, r3, lbl_802029A0@l
    la r5, lbl_8027A018(r2)
    bl __assert
lbl_800E5A58:
    mr r4, r31
    addi r3, r1, 0x1c
    bl GXLoadTexObj
    lwz r0, 0x54(r1)
    lwz r31, 0x4c(r1)
    lwz r30, 0x48(r1)
    lwz r29, 0x44(r1)
    lwz r28, 0x40(r1)
    mtlr r0
    addi r1, r1, 0x50
    blr
}

asm void fn_800E5A84() {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    stw r0, 0x34(r1)
    stw r31, 0x2c(r1)
    mr r31, r5
    stw r30, 0x28(r1)
    mr r30, r4
    stw r29, 0x24(r1)
    mr r29, r3
    lwz r7, 0x4(r4)
    cmpwi r7, 0xa
    bge lbl_800E5ACC
    cmpwi r7, 0x7
    beq lbl_800E5B90
    bge lbl_800E5AD8
    cmpwi r7, 0x0
    bge lbl_800E5B5C
    b lbl_800E5B90
lbl_800E5ACC:
    cmpwi r7, 0xe
    beq lbl_800E5B5C
    b lbl_800E5B90
lbl_800E5AD8:
    lwz r0, 0x0(r30)
    cmplwi r7, 0x8
    slwi r4, r6, 2
    lwz r5, 0x8(r30)
    slwi r6, r0, 2
    addi r3, r1, 0x10
    addi r6, r6, 0x18
    li r0, 0x100
    add r6, r30, r6
    lwzx r4, r6, r4
    bne lbl_800E5B08
    li r0, 0x10
lbl_800E5B08:
    clrlwi r6, r0, 16
    bl GXInitTlutObj
    addi r3, r1, 0x10
    li r4, 0x0
    bl GXLoadTlut
    li r3, 0x0
    slwi r0, r31, 2
    stw r3, 0x8(r1)
    add r4, r30, r0
    mr r3, r29
    li r8, 0x0
    lwz r5, 0xc(r30)
    li r9, 0x0
    lwz r0, 0x10(r30)
    li r10, 0x0
    lwz r4, 0x18(r4)
    clrlwi r5, r5, 16
    lwz r7, 0x4(r30)
    clrlwi r6, r0, 16
    bl GXInitTexObjCI
    b lbl_800E5BA4
lbl_800E5B5C:
    slwi r0, r31, 2
    lwz r5, 0xc(r30)
    add r3, r30, r0
    lwz r0, 0x10(r30)
    lwz r4, 0x18(r3)
    mr r3, r29
    clrlwi r5, r5, 16
    clrlwi r6, r0, 16
    li r8, 0x0
    li r9, 0x0
    li r10, 0x0
    bl GXInitTexObj
    b lbl_800E5BA4
lbl_800E5B90:
    lis r3, lbl_802029A0@ha
    li r4, 0x188
    addi r3, r3, lbl_802029A0@l
    la r5, lbl_8027A018(r2)
    bl __assert
lbl_800E5BA4:
    lwz r0, 0x34(r1)
    lwz r31, 0x2c(r1)
    lwz r30, 0x28(r1)
    lwz r29, 0x24(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}

#else
/* RKO (09/10/26 20:04) — T5.57: C del port de eft_main.c, desde el asm. Descriptor de imagen de un efecto (RAM de
 * consola): +0x0 nº de imágenes n, +0x4 formato de GX, +0x8 formato de la TLUT, +0xC ancho y +0x10 alto (se pasan como
 * u16), +0x18 las n direcciones de imagen y, detrás (+0x18 + n·4), las de las TLUT. Formatos (comparación con signo):
 * 0-6 y 0xE, textura directa; 8 (C4, 16 entradas) y 9 (C8, 256), textura CI con su TLUT cargada en la ranura 0; el resto
 * (7, 0xA-0xD, > 0xE o negativo), el aserto de eft_main.c. Los índices de imagen y de TLUT se escalan en 32 bits, como
 * los slwi del asm. */
#include "game/sdk.h"   /* gnames.h: __assert del DOL */

#define EFT_U32(a) (DP(gu32, (u32)(a))->v)
extern char lbl_802029A0[];   /* "eft_main.c" */
extern char lbl_8027A018[];   /* "0" */
void __assert(char* file, int line, char* cond);
void GXInitTlutObj(void* obj, void* lut, u32 fmt, u16 n_entries);
void GXLoadTlut(void* obj, u32 name);
void GXInitTexObj(void* obj, void* image, u16 w, u16 h, u32 fmt, u32 wrap_s, u32 wrap_t, u8 mipmap);
void GXInitTexObjCI(void* obj, void* image, u16 w, u16 h, u32 fmt, u32 wrap_s, u32 wrap_t, u8 mipmap, u32 tlut_name);
void GXLoadTexObj(void* obj, u32 id);
void fn_800E592C(void* tex, s32 img, s32 tlut, s32 map, s32 wrap);
void fn_800E5A84(void* obj, void* tex, s32 img, s32 tlut);

/* común a las dos: rellena obj con la imagen img del descriptor d (wrap en s y t, sin mipmap) y, en los formatos CI,
 * antes, el GXTlutObj de la pila con la TLUT tlut (formato +0x8; 16 entradas si el formato es 8, 256 si no) y lo carga
 * con GXLoadTlut(…, 0). En la rama CI, ancho, alto, imagen y formato se leen (este, otra vez) tras las dos llamadas,
 * como el asm; en la directa, el formato es el del switch. Devuelve 0 con un formato no válido (el aserto, con su línea,
 * lo hace el llamador). */
static int eft_init_texobj(void* obj, u32 d, s32 img, s32 tlut, u32 wrap) {
    s32 fmt = (s32)EFT_U32(d + 0x4);
    u8 tlo[0xC] __attribute__((aligned(4)));

    if (fmt == 8 || fmt == 9) {
        u32 lut = EFT_U32(d + (EFT_U32(d) << 2) + 0x18 + ((u32)tlut << 2));

        /* RKO (24/10/26 17:44) — T7.9 (P2): solo en el port (esta rama no la compila MWCC). GXInitTlutObj conserva los bits
         * 21-23 de +4 y los bytes +0xA-0xB, y GXLoadTlut manda +4 a la FIFO (BP 0x64) y copia +8 en la región de TLUT de
         * __GXData: con tlo sin iniciar, eso era basura de la pila del host. En la consola es basura de su pila; aquí, 0. */
        __builtin_memset(tlo, 0, sizeof tlo);
        GXInitTlutObj(tlo, GP_RAW(void, lut), EFT_U32(d + 0x8), (u32)fmt == 8 ? 0x10 : 0x100);
        GXLoadTlut(tlo, 0);
        GXInitTexObjCI(obj, GP_RAW(void, EFT_U32(d + ((u32)img << 2) + 0x18)), (u16)EFT_U32(d + 0xC),
                       (u16)EFT_U32(d + 0x10), EFT_U32(d + 0x4), wrap, wrap, 0, 0);
    } else if ((fmt >= 0 && fmt < 7) || fmt == 0xE) {
        GXInitTexObj(obj, GP_RAW(void, EFT_U32(d + ((u32)img << 2) + 0x18)), (u16)EFT_U32(d + 0xC),
                     (u16)EFT_U32(d + 0x10), (u32)fmt, wrap, wrap, 0);
    } else {
        return 0;
    }
    return 1;
}

/* textura del efecto tex (imagen img, TLUT tlut, wrap en s y t) a la ranura map de GX con un GXTexObj de la pila. Con
 * formato no válido, aserto (línea 0x1B4) y, como el asm, GXLoadTexObj de lo que haya en la pila (en la consola
 * __assert no vuelve; en el port tolerante, sí). */
void fn_800E592C(void* tex, s32 img, s32 tlut, s32 map, s32 wrap) {
    u8 obj[0x20] __attribute__((aligned(8)));

    if (!eft_init_texobj(obj, GADDR(tex), img, tlut, (u32)wrap)) __assert(lbl_802029A0, 0x1B4, lbl_8027A018);
    GXLoadTexObj(obj, (u32)map);
}

/* igual, pero sobre el GXTexObj obj del llamador (RAM de consola), sin wrap y sin cargarlo; aserto en la línea 0x188 */
void fn_800E5A84(void* obj, void* tex, s32 img, s32 tlut) {
    if (!eft_init_texobj(obj, GADDR(tex), img, tlut, 0)) __assert(lbl_802029A0, 0x188, lbl_8027A018);
}
#endif
