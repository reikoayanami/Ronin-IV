/* RKO (03/10/26 18:09) — T5.52: sysdolphin/particle/psappsrt.c (G4NJDA; TU del mapa sin fuente hasta ahora, dtk enlazaba su asm extraído; sin parches de SCON4; decomp propio desde el asm de GNT4): AppSRT: transformaciones compartidas por generadores y partículas (9 funciones). En el DOL, su asm original; en el port, C. */
#include "guest/gmem.h"
#include "game/cxx.h"

EXTERN_C_BEGIN
EXTERN_C_END

#if defined(__MWERKS__)
void HSD_Alloc();
void HSD_Free();
extern u8 lbl_80277814[2];
extern u8 lbl_8027781A[2];
extern u8 lbl_80277898[2];
extern u8 lbl_8027789C[4];
extern const gf32 lbl_8027BED0;
extern const gf32 lbl_8027BED4;
void memset();
void psInitAppSRT();
void psRemoveAppSRT();
void psAddGeneratorAppSRT();
void psAttachParticleAppSRT();
void psAttachGeneratorAppSRT();
void psChangeParticleAppSRT();
void psChangeGeneratorAppSRT();
void psRemoveParticleAppSRT();
void psRemoveGeneratorAppSRT();

asm void psInitAppSRT() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    li r0, 0x0
    stw r31, 0x1c(r1)
    stw r30, 0x18(r1)
    mr r30, r4
    stw r29, 0x14(r1)
    li r29, 0x0
    stw r28, 0x10(r1)
    mr r28, r3
    sth r0, lbl_8027781A(r13)
    sth r0, lbl_80277814(r13)
    sth r30, lbl_80277898(r13)
    stw r0, lbl_8027789C(r13)
    b lbl_801A6A28
lbl_801A69F4:
    mr r3, r30
    bl HSD_Alloc
    mr. r31, r3
    bne lbl_801A6A0C
    mr r3, r29
    b lbl_801A6A34
lbl_801A6A0C:
    mr r5, r30
    li r4, 0x0
    bl memset
    lwz r0, lbl_8027789C(r13)
    addi r29, r29, 0x1
    stw r0, 0x0(r31)
    stw r31, lbl_8027789C(r13)
lbl_801A6A28:
    cmpw r29, r28
    blt lbl_801A69F4
    mr r3, r29
lbl_801A6A34:
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    lwz r28, 0x10(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void psRemoveAppSRT() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    lwz r3, lbl_8027789C(r13)
    b lbl_801A6A78
lbl_801A6A6C:
    lwz r31, 0x0(r3)
    bl HSD_Free
    mr r3, r31
lbl_801A6A78:
    cmplwi r3, 0x0
    bne lbl_801A6A6C
    li r0, 0x0
    stw r0, lbl_8027789C(r13)
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void psAddGeneratorAppSRT() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    stw r30, 0x18(r1)
    mr r30, r4
    stw r29, 0x14(r1)
    mr r29, r3
    lwz r0, lbl_8027789C(r13)
    lhz r31, 0x1c(r3)
    cmplwi r0, 0x0
    bne lbl_801A6AEC
    lhz r3, lbl_80277898(r13)
    bl HSD_Alloc
    cmplwi r3, 0x0
    stw r3, lbl_8027789C(r13)
    beq lbl_801A6AEC
    lhz r5, lbl_80277898(r13)
    li r4, 0x0
    bl memset
lbl_801A6AEC:
    lwz r3, lbl_8027789C(r13)
    cmplwi r3, 0x0
    beq lbl_801A6B74
    lwz r5, 0x0(r3)
    li r4, 0x0
    li r0, 0x1
    lfs f1, lbl_8027BED0(r2)
    stw r5, lbl_8027789C(r13)
    lfs f0, lbl_8027BED4(r2)
    stw r4, 0x0(r3)
    sth r0, 0x32(r3)
    stb r4, 0x31(r3)
    stb r30, 0x30(r3)
    stfs f1, 0x10(r3)
    stfs f1, 0xc(r3)
    stfs f1, 0x8(r3)
    stfs f1, 0x1c(r3)
    stfs f1, 0x18(r3)
    stfs f1, 0x14(r3)
    stfs f0, 0x2c(r3)
    stfs f0, 0x28(r3)
    stfs f0, 0x24(r3)
    stw r4, 0x6c(r3)
    stb r4, 0x72(r3)
    stw r4, 0x4(r3)
    sth r31, 0x70(r3)
    lhz r4, lbl_8027781A(r13)
    lhz r0, lbl_80277814(r13)
    addi r4, r4, 0x1
    clrlwi r5, r4, 16
    sth r4, lbl_8027781A(r13)
    cmplw r5, r0
    ble lbl_801A6B74
    sth r5, lbl_80277814(r13)
lbl_801A6B74:
    stw r3, 0x54(r29)
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void psAttachParticleAppSRT() {
    nofralloc
    cmplwi r4, 0x0
    beq lbl_801A6BB0
    cmplwi r3, 0x0
    beq lbl_801A6BB0
    lwz r0, 0x90(r3)
    cmplwi r0, 0x0
    beq lbl_801A6BB8
lbl_801A6BB0:
    li r3, -0x1
    blr
lbl_801A6BB8:
    stw r4, 0x90(r3)
    lhz r3, 0x32(r4)
    addi r0, r3, 0x1
    sth r0, 0x32(r4)
    clrlwi r3, r0, 16
    blr
}

asm void psAttachGeneratorAppSRT() {
    nofralloc
    cmplwi r4, 0x0
    beq lbl_801A6BEC
    cmplwi r3, 0x0
    beq lbl_801A6BEC
    lwz r0, 0x54(r3)
    cmplwi r0, 0x0
    beq lbl_801A6BF4
lbl_801A6BEC:
    li r3, -0x1
    blr
lbl_801A6BF4:
    stw r4, 0x54(r3)
    lhz r3, 0x32(r4)
    addi r0, r3, 0x1
    sth r0, 0x32(r4)
    clrlwi r3, r0, 16
    blr
}

asm void psChangeParticleAppSRT() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr. r31, r4
    stw r30, 0x8(r1)
    mr r30, r3
    beq lbl_801A6C34
    cmplwi r30, 0x0
    bne lbl_801A6C3C
lbl_801A6C34:
    li r3, -0x1
    b lbl_801A6C60
lbl_801A6C3C:
    lwz r0, 0x90(r30)
    cmplwi r0, 0x0
    beq lbl_801A6C4C
    bl psRemoveParticleAppSRT
lbl_801A6C4C:
    stw r31, 0x90(r30)
    lhz r3, 0x32(r31)
    addi r0, r3, 0x1
    sth r0, 0x32(r31)
    clrlwi r3, r0, 16
lbl_801A6C60:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void psChangeGeneratorAppSRT() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr. r31, r4
    stw r30, 0x8(r1)
    mr r30, r3
    beq lbl_801A6CA0
    cmplwi r30, 0x0
    bne lbl_801A6CA8
lbl_801A6CA0:
    li r3, -0x1
    b lbl_801A6CCC
lbl_801A6CA8:
    lwz r0, 0x54(r30)
    cmplwi r0, 0x0
    beq lbl_801A6CB8
    bl psRemoveGeneratorAppSRT
lbl_801A6CB8:
    stw r31, 0x54(r30)
    lhz r3, 0x32(r31)
    addi r0, r3, 0x1
    sth r0, 0x32(r31)
    clrlwi r3, r0, 16
lbl_801A6CCC:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void psRemoveParticleAppSRT() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    stw r30, 0x18(r1)
    stw r29, 0x14(r1)
    mr r29, r3
    lwz r4, 0x90(r3)
    cmplwi r4, 0x0
    bne lbl_801A6D14
    li r3, -0x1
    b lbl_801A6D68
lbl_801A6D14:
    lhz r3, 0x32(r4)
    subi r0, r3, 0x1
    clrlwi. r30, r0, 16
    sth r0, 0x32(r4)
    bne lbl_801A6D5C
    lwz r31, 0x90(r29)
    lwz r12, 0x6c(r31)
    cmplwi r12, 0x0
    beq lbl_801A6D44
    mr r3, r31
    mtctr r12
    bctrl
lbl_801A6D44:
    lwz r0, lbl_8027789C(r13)
    stw r0, 0x0(r31)
    lhz r3, lbl_8027781A(r13)
    stw r31, lbl_8027789C(r13)
    subi r0, r3, 0x1
    sth r0, lbl_8027781A(r13)
lbl_801A6D5C:
    li r0, 0x0
    mr r3, r30
    stw r0, 0x90(r29)
lbl_801A6D68:
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void psRemoveGeneratorAppSRT() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    stw r30, 0x18(r1)
    stw r29, 0x14(r1)
    mr r29, r3
    lwz r3, 0x54(r3)
    cmplwi r3, 0x0
    bne lbl_801A6DB4
    li r3, -0x1
    b lbl_801A6E20
lbl_801A6DB4:
    lwz r0, 0x4(r3)
    cmplw r0, r29
    bne lbl_801A6DC8
    li r0, 0x0
    stw r0, 0x4(r3)
lbl_801A6DC8:
    lwz r4, 0x54(r29)
    lhz r3, 0x32(r4)
    subi r0, r3, 0x1
    clrlwi. r30, r0, 16
    sth r0, 0x32(r4)
    bne lbl_801A6E14
    lwz r31, 0x54(r29)
    lwz r12, 0x6c(r31)
    cmplwi r12, 0x0
    beq lbl_801A6DFC
    mr r3, r31
    mtctr r12
    bctrl
lbl_801A6DFC:
    lwz r0, lbl_8027789C(r13)
    stw r0, 0x0(r31)
    lhz r3, lbl_8027781A(r13)
    stw r31, lbl_8027789C(r13)
    subi r0, r3, 0x1
    sth r0, lbl_8027781A(r13)
lbl_801A6E14:
    li r0, 0x0
    mr r3, r30
    stw r0, 0x54(r29)
lbl_801A6E20:
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

#else
/* RKO (03/10/26 18:16) — T5.52: C del port de psappsrt.c, instrucción a instrucción desde el asm de GNT4.
 * AppSRT = bloque de transformación (rotación, traslación, escala) que comparten un generador y sus partículas, con
 * cuenta de referencias. Los bloques libres forman una lista simple en lbl_8027789C (enlace en +0x0); todos miden
 * lbl_80277898 bytes (lo fija psInitAppSRT). lbl_8027781A = en uso, lbl_80277814 = pico.
 * Structs propios de la TU (la cabecera común de partículas es de otro trabajo): solo los campos que toca el asm. */
#include "game/sdk.h"   /* gnames.h + memset */
#include "sysdolphin/memory.h"

/* RKO (03/10/26 19:10) — T5.52: revisión: +0x08 es la traslación y +0x14 la rotación, no al revés. seq6.c lo
 * confirma: 0x800C7B70 copia el vector tal cual en +0x08..+0x10, y 0x800C7BAC lo multiplica por π/180 (lbl_8027995C)
 * antes de guardarlo en +0x14..+0x1C. Solo cambian los nombres: aquí los dos vectores se ponen a 0. */
typedef struct DISC_STRUCT PsAppSRT {
    gmem_u32 next;     /* +0x00 siguiente en la lista libre */
    gmem_u32 gp;       /* +0x04 generador dueño (se borra si es el que la suelta) */
    f32 trans[3];      /* +0x08 traslación */
    f32 rot[3];        /* +0x14 rotación en radianes */
    u8 pad20[4];       /* +0x20 */
    f32 scale[3];      /* +0x24 */
    u8 billboard;      /* +0x30 */
    u8 unk31;          /* +0x31 */
    u16 ref;           /* +0x32 cuenta de referencias */
    u8 pad34[0x38];    /* +0x34 */
    gmem_u32 callback; /* +0x6C void (*)(PsAppSRT*), al soltar la última referencia */
    u16 kind;          /* +0x70 copia del +0x1C del generador */
    u8 unk72;          /* +0x72 */
    u8 pad73;
} PsAppSRT;
GMEM_ASSERT_SIZE(PsAppSRT, 0x74);

/* generador y partícula: solo el enlace a su AppSRT */
typedef struct DISC_STRUCT PsAppGen {
    u8 pad00[0x1C];
    u16 kind;          /* +0x1C */
    u8 pad1E[0x36];
    gmem_u32 appsrt;   /* +0x54 */
} PsAppGen;
GMEM_ASSERT_SIZE(PsAppGen, 0x58);

typedef struct DISC_STRUCT PsAppPtcl {
    u8 pad00[0x90];
    gmem_u32 appsrt;   /* +0x90 */
} PsAppPtcl;
GMEM_ASSERT_SIZE(PsAppPtcl, 0x94);

extern gu16 lbl_80277814;       /* pico de AppSRT en uso */
extern gu16 lbl_8027781A;       /* AppSRT en uso */
extern gu16 lbl_80277898;       /* tamaño de cada bloque */
extern gu32 lbl_8027789C;       /* lista libre */
extern const gf32 lbl_8027BED0; /* 0.0f */
extern const gf32 lbl_8027BED4; /* 1.0f */

s32 psRemoveParticleAppSRT(PsAppPtcl* pp);
s32 psRemoveGeneratorAppSRT(PsAppGen* gp);

/* reserva num bloques de size bytes, a cero, en la lista libre; devuelve cuántos consiguió */
s32 psInitAppSRT(s32 num, u32 size) {
    s32 i = 0;
    gu32* p;

    lbl_8027781A.v = 0;
    lbl_80277814.v = 0;
    lbl_80277898.v = (u16)size;
    lbl_8027789C.v = 0;
    while (i < num) {
        p = (gu32*)HSD_Alloc(size);
        if (p == NULL) {
            return i;
        }
        memset(p, 0, size);
        i++;
        p->v = lbl_8027789C.v;
        lbl_8027789C.v = GADDR(p);
    }
    return i;
}

/* libera toda la lista libre */
void psRemoveAppSRT(void) {
    u32 p = lbl_8027789C.v;

    while (p != 0) {
        u32 next = DP(gu32, p)->v;
        HSD_Free(DP(void, p));
        p = next;
    }
    lbl_8027789C.v = 0;
}

/* AppSRT nuevo (identidad) para el generador; si la lista libre está vacía, reserva un bloque más.
 * Devuelve el AppSRT o NULL; en los dos casos lo guarda en gp+0x54. */
PsAppSRT* psAddGeneratorAppSRT(PsAppGen* gp, s32 billboard) {
    u16 kind = gp->kind;
    PsAppSRT* a;
    f32 zero, one;
    u16 n;

    if (lbl_8027789C.v == 0) {
        void* p = HSD_Alloc(lbl_80277898.v);
        lbl_8027789C.v = GADDR(p);
        if (p != NULL) {
            memset(p, 0, lbl_80277898.v);
        }
    }
    a = DP(PsAppSRT, lbl_8027789C.v);
    if (a != NULL) {
        zero = lbl_8027BED0.v;
        lbl_8027789C.v = a->next;
        one = lbl_8027BED4.v;
        a->next = 0;
        a->ref = 1;
        a->unk31 = 0;
        a->billboard = (u8)billboard;
        a->trans[2] = zero;
        a->trans[1] = zero;
        a->trans[0] = zero;
        a->rot[2] = zero;
        a->rot[1] = zero;
        a->rot[0] = zero;
        a->scale[2] = one;
        a->scale[1] = one;
        a->scale[0] = one;
        a->callback = 0;
        a->unk72 = 0;
        a->gp = 0;
        a->kind = kind;
        n = (u16)(lbl_8027781A.v + 1);
        lbl_8027781A.v = n;
        if (n > lbl_80277814.v) {
            lbl_80277814.v = n;
        }
    }
    gp->appsrt = GADDR(a);
    return a;
}

/* enlaza a (sin soltar el anterior: falla si ya tiene uno); devuelve la nueva cuenta o -1 */
s32 psAttachParticleAppSRT(PsAppPtcl* pp, PsAppSRT* a) {
    u16 n;

    if (a == NULL || pp == NULL || pp->appsrt != 0) {
        return -1;
    }
    pp->appsrt = GADDR(a);
    n = (u16)(a->ref + 1);
    a->ref = n;
    return n;
}

s32 psAttachGeneratorAppSRT(PsAppGen* gp, PsAppSRT* a) {
    u16 n;

    if (a == NULL || gp == NULL || gp->appsrt != 0) {
        return -1;
    }
    gp->appsrt = GADDR(a);
    n = (u16)(a->ref + 1);
    a->ref = n;
    return n;
}

/* como Attach, pero soltando antes el que tuviera */
s32 psChangeParticleAppSRT(PsAppPtcl* pp, PsAppSRT* a) {
    u16 n;

    if (a == NULL || pp == NULL) {
        return -1;
    }
    if (pp->appsrt != 0) {
        psRemoveParticleAppSRT(pp);
    }
    pp->appsrt = GADDR(a);
    n = (u16)(a->ref + 1);
    a->ref = n;
    return n;
}

s32 psChangeGeneratorAppSRT(PsAppGen* gp, PsAppSRT* a) {
    u16 n;

    if (a == NULL || gp == NULL) {
        return -1;
    }
    if (gp->appsrt != 0) {
        psRemoveGeneratorAppSRT(gp);
    }
    gp->appsrt = GADDR(a);
    n = (u16)(a->ref + 1);
    a->ref = n;
    return n;
}

/* RKO (03/10/26 18:16) — T5.52: suelta una referencia; con la última llama al callback de +0x6C y devuelve el bloque a
 * la lista libre. El asm relee el enlace del dueño tras escribir la cuenta (puede haber alias): se respeta. */
static void psappsrt_release(PsAppSRT* b) {
    u16 cnt;

    if (b->callback != 0) {
        GFNCALL(void (*)(PsAppSRT*), b->callback)(b);
    }
    b->next = lbl_8027789C.v;
    cnt = lbl_8027781A.v;
    lbl_8027789C.v = GADDR(b);
    lbl_8027781A.v = (u16)(cnt - 1);
}

s32 psRemoveParticleAppSRT(PsAppPtcl* pp) {
    PsAppSRT* a = DP(PsAppSRT, pp->appsrt);
    u16 n;

    if (a == NULL) {
        return -1;
    }
    n = (u16)(a->ref - 1);
    a->ref = n;
    if (n == 0) {
        psappsrt_release(DP(PsAppSRT, pp->appsrt));
    }
    pp->appsrt = 0;
    return n;
}

s32 psRemoveGeneratorAppSRT(PsAppGen* gp) {
    PsAppSRT* a = DP(PsAppSRT, gp->appsrt);
    u16 n;

    if (a == NULL) {
        return -1;
    }
    if (a->gp == GADDR(gp)) {
        a->gp = 0;
    }
    a = DP(PsAppSRT, gp->appsrt);
    n = (u16)(a->ref - 1);
    a->ref = n;
    if (n == 0) {
        psappsrt_release(DP(PsAppSRT, gp->appsrt));
    }
    gp->appsrt = 0;
    return n;
}
#endif
