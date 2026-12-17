/* RKO (04/11/26 18:11) — T5.80 (P4): sysdolphin/baselib/hash.c (0x801CF07C-0x801CF17C, G4NJDA; decomp propio desde el asm, KAR solo de referencia): HSD_HashSearch, búsqueda en una tabla hash de HSD con los métodos hash (+0x3C) y comparar (+0x40) de su clase. En el DOL, su asm original; en el port, C. */
#include "guest/gmem.h"
#include "game/cxx.h"

EXTERN_C_BEGIN
void* HSD_HashSearch(void* table, void* key, int* found);
EXTERN_C_END

#if defined(__MWERKS__)
void __assert();
extern u8 lbl_8021B2B8[];
extern u8 lbl_80276F28[7];


asm void* HSD_HashSearch(void* table, void* key, int* found) {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    stw r30, 0x18(r1)
    mr r30, r5
    stw r29, 0x14(r1)
    mr r29, r4
    stw r28, 0x10(r1)
    mr r28, r3
    lwz r6, 0x0(r3)
    lwz r12, 0x3c(r6)
    mtctr r12
    bctrl
    lwz r0, 0x8(r28)
    mr r31, r3
    cmplw r31, r0
    blt lbl_801CF0D8
    lis r4, lbl_8021B2B8@ha
    la r3, lbl_80276F28(r13)
    addi r5, r4, lbl_8021B2B8@l
    li r4, 0x71
    bl __assert
lbl_801CF0D8:
    lwz r3, 0x4(r28)
    slwi r0, r31, 2
    lwzx r31, r3, r0
    cmplwi r31, 0x0
    bne lbl_801CF124
    li r31, 0x0
    b lbl_801CF130
    b lbl_801CF124
lbl_801CF0F8:
    lwz r6, 0x0(r28)
    mr r3, r28
    mr r5, r29
    lwz r4, 0x4(r31)
    lwz r12, 0x40(r6)
    mtctr r12
    bctrl
    cmpwi r3, 0x0
    bne lbl_801CF120
    b lbl_801CF130
lbl_801CF120:
    lwz r31, 0x0(r31)
lbl_801CF124:
    cmplwi r31, 0x0
    bne lbl_801CF0F8
    li r31, 0x0
lbl_801CF130:
    cmplwi r30, 0x0
    beq lbl_801CF148
    neg r0, r31
    or r0, r0, r31
    srwi r0, r0, 31
    stw r0, 0x0(r30)
lbl_801CF148:
    cmplwi r31, 0x0
    beq lbl_801CF158
    lwz r3, 0x8(r31)
    b lbl_801CF15C
lbl_801CF158:
    li r3, 0x0
lbl_801CF15C:
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    lwz r28, 0x10(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

#else
/* RKO (04/11/26 18:12) — T5.80 (P4): C del port de HSD_HashSearch desde el asm. Tabla (0xC B en lo que se lee): +0 clase (métodos
 * +0x3C hash(tabla, clave) → índice y +0x40 comparar(tabla, clave de la entrada, clave) → 0 si casan), +4 cubetas
 * (punteros), +8 número de cubetas. Entrada: +0 siguiente, +4 clave, +8 valor. Aserto «idx < hash->table_size» de hash.c
 * (línea 0x71) si el índice se sale (en la consola __assert no vuelve; el asm sigue y lee la cubeta igual). La clase se
 * relee en cada vuelta, como el asm; las claves y el valor son palabras opacas (GP_RAW). *found = 1 si hay entrada.
 * El juego no la alcanza: la única llamada (hsdSearchClassInfo) mira antes lbl_80277A30, que nadie crea. */
#include "game/sdk.h" /* gnames.h: __assert del DOL */

extern char lbl_80276F28[];   /* "hash.c" */
extern char lbl_8021B2B8[];   /* "idx < hash->table_size" */
void __assert(char* file, int line, char* cond);

#define HASH_U32(p, o) (((gu32*)(DP(u8, (p)) + (o)))->v)

void* HSD_HashSearch(void* table, void* key, int* found) {
    u32 t = GADDR(table);
    u32 idx = GFNCALL(u32 (*)(void*, void*), HASH_U32(HASH_U32(t, 0), 0x3C))(table, key);
    u32 e;

    if (idx >= HASH_U32(t, 8)) {
        __assert(lbl_80276F28, 0x71, lbl_8021B2B8);
    }
    e = HASH_U32(HASH_U32(t, 4) + (idx << 2), 0); /* lwzx: dirección en 32 bits */
    for (; e != 0; e = HASH_U32(e, 0)) {
        s32 r = GFNCALL(s32 (*)(void*, void*, void*), HASH_U32(HASH_U32(t, 0), 0x40))(table, GP_RAW(void, HASH_U32(e, 4)),
                                                                                    key);

        if (r == 0) {
            break;
        }
    }
    if (found != NULL) {
        ((gs32*)found)->v = e != 0;
    }
    return e != 0 ? GP_RAW(void, HASH_U32(e, 8)) : NULL;
}
#endif
