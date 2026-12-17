/* RKO (26/09/26 22:11) — T5.17: game/slib_res.c, TU PARCIAL (0x8000E744-0x8000ED24, G4NJDA; nombre propio). Tabla de
 * ficheros residentes de slib (lbl_80222A18): antes de ir a FPK/FDB/DVD, F_GetLength/F_IsFile preguntan aquí
 * (fn_8000E768): -2 = la tabla está desactivada o llena (seguir buscando), -1 = no existe, >= 0 = índice. Cada
 * consulta nueva se apunta (fn_8000E83C) con su tamaño del DVD y un desplazamiento acumulado alineado a 2 KiB.
 * main la deja desactivada (fn_8000EAA4(0, 0)). C++ en el DOL (estas funciones sin mangling). */
#include "game/sdk.h"
#include "game/slib.h"

typedef struct DISC_STRUCT ResEntry {
    DISC_PTR(char) name;    /* 0x0 */
    u32 offset;             /* 0x4 acumulado (alineado a 0x800) */
    u32 size;               /* 0x8 0 = no existe */
} ResEntry;
GMEM_ASSERT_SIZE(ResEntry, 0xC);
typedef struct DISC_STRUCT ResTable {
    s16 enabled;            /* 0x00 */
    s16 count;              /* 0x02 */
    s16 max;                /* 0x04 */
    u8 pad6[2];
    DISC_PTR(ResEntry) entries; /* 0x08 */
    u32 nameSize;           /* 0x0C tamaño de la reserva de nombres (0: se guarda el puntero del llamador) */
    DISC_PTR(char) names;   /* 0x10 */
    DISC_PTR(char) namePtr; /* 0x14 */
} ResTable;
GMEM_ASSERT_SIZE(ResTable, 0x18);

EXTERN_C_BEGIN
extern ResTable lbl_80222A18;
extern gs32 lbl_80276FF0;
void fn_8000EA2C(void);
s32 fn_8000E83C(char* path);

u32 fn_8000E744(s32 i) {
    return (DPP(ResEntry, lbl_80222A18.entries)[i].size + 0x7FF) & ~0x7FF;
}

#if defined(__MWERKS__)
/* NONMATCHING en C (T5.17): política de velocidad. El DOL usa el asm original; el port, el C. */
asm s32 fn_8000E768(char* path) {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    lis r4, lbl_80222A18@ha
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    addi r31, r4, lbl_80222A18@l
    stw r30, 0x18(r1)
    stw r29, 0x14(r1)
    stw r28, 0x10(r1)
    mr r28, r3
    lha r0, 0x0(r31)
    cmpwi r0, 0x0
    bne lbl_8000E7A4
    li r3, -0x2
    b lbl_8000E81C
lbl_8000E7A4:
    li r29, 0x0
    li r30, 0x0
    b lbl_8000E7F4
lbl_8000E7B0:
    lwz r3, 0x8(r31)
    mr r4, r28
    lwzx r3, r3, r30
    bl strcmp
    cmpwi r3, 0x0
    bne lbl_8000E7EC
    mulli r0, r29, 0xc
    lwz r4, 0x8(r31)
    li r3, -0x1
    add r4, r4, r0
    lwz r0, 0x8(r4)
    cmplwi r0, 0x0
    beq lbl_8000E81C
    mr r3, r29
    b lbl_8000E81C
lbl_8000E7EC:
    addi r30, r30, 0xc
    addi r29, r29, 0x1
lbl_8000E7F4:
    lha r0, 0x2(r31)
    cmpw r29, r0
    blt lbl_8000E7B0
    bl F_GetMode
    cmpwi r3, 0x1
    bne lbl_8000E814
    li r3, -0x1
    b lbl_8000E81C
lbl_8000E814:
    mr r3, r28
    bl fn_8000E83C
lbl_8000E81C:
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
s32 fn_8000E768(char* path) {
    s32 i;

    if (lbl_80222A18.enabled == 0) {
        return -2;
    }
    for (i = 0; i < lbl_80222A18.count; i++) {
        if (strcmp(DPP(char, DPP(ResEntry, lbl_80222A18.entries)[i].name), path) == 0) {
            if (DPP(ResEntry, lbl_80222A18.entries)[i].size != 0) {
                return i;
            }
            return -1;
        }
    }
    if (F_GetMode() == 1) {
        return -1;
    }
    return fn_8000E83C(path);
}
#endif

#if defined(__MWERKS__)
/* NONMATCHING en C (T5.17): política de velocidad. El DOL usa el asm original; el port, el C. */
asm s32 fn_8000E83C(char* path) {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    lis r4, lbl_80222A18@ha
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    addi r31, r4, lbl_80222A18@l
    stw r30, 0x18(r1)
    li r30, 0x0
    stw r29, 0x14(r1)
    mr r29, r3
    stw r28, 0x10(r1)
    li r28, 0x0
    b lbl_8000E8B4
lbl_8000E870:
    lwz r3, 0x8(r31)
    mr r4, r29
    lwzx r3, r3, r28
    bl strcmp
    cmpwi r3, 0x0
    bne lbl_8000E8AC
    mulli r0, r30, 0xc
    lwz r4, 0x8(r31)
    li r3, -0x1
    add r4, r4, r0
    lwz r0, 0x8(r4)
    cmplwi r0, 0x0
    beq lbl_8000EA0C
    mr r3, r30
    b lbl_8000EA0C
lbl_8000E8AC:
    addi r28, r28, 0xc
    addi r30, r30, 0x1
lbl_8000E8B4:
    lha r0, 0x2(r31)
    cmpw r30, r0
    blt lbl_8000E870
    lis r3, lbl_80222A18@ha
    addi r3, r3, lbl_80222A18@l
    lha r0, 0x4(r3)
    cmpw r30, r0
    bne lbl_8000E8E0
    bl fn_8000EA2C
    li r3, -0x2
    b lbl_8000EA0C
lbl_8000E8E0:
    bl F_GetMode
    cmpwi r3, 0x1
    beq lbl_8000E95C
    bge lbl_8000E8FC
    cmpwi r3, 0x0
    bge lbl_8000E908
    b lbl_8000E95C
lbl_8000E8FC:
    cmpwi r3, 0x3
    bge lbl_8000E95C
    b lbl_8000E954
lbl_8000E908:
    mr r3, r29
    bl SLIB_GetFileEntryNum
    mulli r5, r30, 0xc
    lwz r0, 0x8(r31)
    add r4, r0, r5
    stw r3, 0x8(r4)
    lwz r0, 0x8(r31)
    add r4, r0, r5
    lwz r3, 0x8(r4)
    cmplwi r3, 0x0
    bne lbl_8000E93C
    li r3, -0x1
    b lbl_8000EA0C
lbl_8000E93C:
    addi r0, r3, 0x7ff
    lwz r3, 0x4(r4)
    clrrwi r0, r0, 11
    add r0, r3, r0
    stw r0, 0x10(r4)
    b lbl_8000E95C
lbl_8000E954:
    li r3, -0x1
    b lbl_8000EA0C
lbl_8000E95C:
    lis r3, lbl_80222A18@ha
    lha r4, 0x2(r31)
    addi r28, r3, lbl_80222A18@l
    lwz r0, 0x10(r28)
    addi r3, r4, 0x1
    sth r3, 0x2(r31)
    cmplwi r0, 0x0
    bne lbl_8000E98C
    mulli r0, r30, 0xc
    lwz r3, 0x8(r31)
    stwx r29, r3, r0
    b lbl_8000E9E8
lbl_8000E98C:
    mulli r0, r30, 0xc
    lwz r5, 0x14(r28)
    lwz r3, 0x8(r31)
    mr r4, r29
    stwx r5, r3, r0
    lwz r3, 0x14(r28)
    bl strcpy
    mr r3, r29
    bl strlen
    lis r4, lbl_80222A18@ha
    lwz r0, 0x14(r28)
    addi r6, r3, 0x1
    lwz r5, 0x10(r28)
    addi r3, r4, lbl_80222A18@l
    add r4, r0, r6
    lwz r0, 0xc(r3)
    subf r3, r5, r4
    cmplw r3, r0
    blt lbl_8000E9E4
    bl fn_8000EA2C
    li r3, -0x2
    b lbl_8000EA0C
lbl_8000E9E4:
    stw r4, 0x14(r28)
lbl_8000E9E8:
    mulli r0, r30, 0xc
    lwz r3, 0x8(r31)
    add r3, r3, r0
    lwz r0, 0x8(r3)
    cmplwi r0, 0x0
    beq lbl_8000EA08
    mr r3, r30
    b lbl_8000EA0C
lbl_8000EA08:
    li r3, -0x1
lbl_8000EA0C:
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
s32 fn_8000E83C(char* path) {
    ResEntry* e;
    char* p;
    s32 i;

    for (i = 0; i < lbl_80222A18.count; i++) {
        if (strcmp(DPP(char, DPP(ResEntry, lbl_80222A18.entries)[i].name), path) == 0) {
            if (DPP(ResEntry, lbl_80222A18.entries)[i].size != 0) {
                return i;
            }
            return -1;
        }
    }
    if (i == lbl_80222A18.max) {
        fn_8000EA2C();
        return -2;
    }
    switch (F_GetMode()) {
    case 0:
        DPP(ResEntry, lbl_80222A18.entries)[i].size = SLIB_GetFileEntryNum(path);
        e = &DPP(ResEntry, lbl_80222A18.entries)[i];
        if (e->size == 0) {
            return -1;
        }
        e[1].offset = e->offset + ((e->size + 0x7FF) & ~0x7FF);
        /* fallthrough */
    default:
    case 1:
        lbl_80222A18.count++;
        if (lbl_80222A18.names == 0) {
            DP_SET(DPP(ResEntry, lbl_80222A18.entries)[i].name, path);
        } else {
            DPP(ResEntry, lbl_80222A18.entries)[i].name = lbl_80222A18.namePtr;
            strcpy(DPP(char, lbl_80222A18.namePtr), path);
            p = DPP(char, lbl_80222A18.namePtr) + strlen(path) + 1;
            if ((u32)(GADDR(p) - GA_RAW(lbl_80222A18.names)) >= lbl_80222A18.nameSize) {
                fn_8000EA2C();
                return -2;
            }
            DP_SET(lbl_80222A18.namePtr, p);
        }
        if (DPP(ResEntry, lbl_80222A18.entries)[i].size != 0) {
            return i;
        }
        return -1;
    case 2:
        return -1;
    }
}
#endif

void fn_8000EA2C(void) {
    s32 i;

    if (lbl_80222A18.enabled != 0) {
        lbl_80222A18.enabled = 1;
        lbl_80222A18.count = 0;
        for (i = 0; i < lbl_80222A18.max; i++) {
            DPP(ResEntry, lbl_80222A18.entries)[i].name = 0;
            DPP(ResEntry, lbl_80222A18.entries)[i].offset = 0;
            DPP(ResEntry, lbl_80222A18.entries)[i].size = 0;
        }
        lbl_80222A18.namePtr = lbl_80222A18.names;
    }
}

#if defined(__MWERKS__)
/* NONMATCHING en C (T5.17): política de velocidad. El DOL usa el asm original; el port, el C. */
asm void fn_8000EAA4(int n, int nameSize) {
    nofralloc
    stwu r1, -0x50(r1)
    mflr r0
    stw r0, 0x54(r1)
    stmw r16, 0x10(r1)
    mr. r30, r3
    mr r31, r4
    bne lbl_8000EAE8
    li r0, 0x0
    lis r3, lbl_80222A18@ha
    sthu r0, lbl_80222A18@l(r3)
    stw r0, lbl_80276FF0(r13)
    sth r0, 0x2(r3)
    stw r0, 0x8(r3)
    stw r0, 0xc(r3)
    stw r0, 0x10(r3)
    stw r0, 0x14(r3)
    b lbl_8000ED10
lbl_8000EAE8:
    lis r3, lbl_80222A18@ha
    li r4, 0x1
    addi r6, r3, lbl_80222A18@l
    subi r0, r30, 0x1
    li r5, 0x0
    sth r4, 0x0(r6)
    lis r3, lbl_80222BA8@ha
    mulli r4, r30, 0xc
    sth r5, 0x2(r6)
    addi r3, r3, lbl_80222BA8@l
    sth r0, 0x4(r6)
    bl F_LoadMalloc
    lis r4, lbl_80222A18@ha
    cmpwi r30, 0x0
    addi r4, r4, lbl_80222A18@l
    li r5, 0x0
    stw r3, 0x8(r4)
    ble lbl_8000ECC0
    cmpwi r30, 0x8
    subi r6, r30, 0x8
    ble lbl_8000EC80
    addi r0, r6, 0x7
    li r3, 0x0
    srwi r0, r0, 3
    mtctr r0
    cmpwi r6, 0x0
    ble lbl_8000EC80
lbl_8000EB54:
    lwz r6, 0x8(r4)
    li r0, 0x0
    addi r8, r3, 0x4
    addi r7, r3, 0x8
    stwx r0, r6, r3
    addi r6, r3, 0xc
    addi r17, r3, 0x10
    addi r18, r3, 0x14
    lwz r9, 0x8(r4)
    addi r19, r3, 0x18
    addi r20, r3, 0x1c
    addi r21, r3, 0x20
    stwx r0, r9, r8
    addi r22, r3, 0x24
    addi r23, r3, 0x28
    addi r24, r3, 0x2c
    lwz r8, 0x8(r4)
    addi r25, r3, 0x30
    addi r26, r3, 0x34
    addi r27, r3, 0x38
    stwx r0, r8, r7
    addi r28, r3, 0x3c
    addi r29, r3, 0x40
    addi r12, r3, 0x44
    lwz r7, 0x8(r4)
    addi r11, r3, 0x48
    addi r10, r3, 0x4c
    addi r9, r3, 0x50
    stwx r0, r7, r6
    addi r8, r3, 0x54
    addi r7, r3, 0x58
    addi r6, r3, 0x5c
    lwz r16, 0x8(r4)
    addi r3, r3, 0x60
    addi r5, r5, 0x8
    stwx r0, r16, r17
    lwz r17, 0x8(r4)
    stwx r0, r17, r18
    lwz r18, 0x8(r4)
    stwx r0, r18, r19
    lwz r19, 0x8(r4)
    stwx r0, r19, r20
    lwz r20, 0x8(r4)
    stwx r0, r20, r21
    lwz r21, 0x8(r4)
    stwx r0, r21, r22
    lwz r22, 0x8(r4)
    stwx r0, r22, r23
    lwz r23, 0x8(r4)
    stwx r0, r23, r24
    lwz r24, 0x8(r4)
    stwx r0, r24, r25
    lwz r25, 0x8(r4)
    stwx r0, r25, r26
    lwz r26, 0x8(r4)
    stwx r0, r26, r27
    lwz r27, 0x8(r4)
    stwx r0, r27, r28
    lwz r28, 0x8(r4)
    stwx r0, r28, r29
    lwz r29, 0x8(r4)
    stwx r0, r29, r12
    lwz r12, 0x8(r4)
    stwx r0, r12, r11
    lwz r11, 0x8(r4)
    stwx r0, r11, r10
    lwz r10, 0x8(r4)
    stwx r0, r10, r9
    lwz r9, 0x8(r4)
    stwx r0, r9, r8
    lwz r8, 0x8(r4)
    stwx r0, r8, r7
    lwz r7, 0x8(r4)
    stwx r0, r7, r6
    bdnz lbl_8000EB54
lbl_8000EC80:
    subf r0, r5, r30
    li r6, 0x0
    mulli r7, r5, 0xc
    mtctr r0
    cmpw r5, r30
    bge lbl_8000ECC0
lbl_8000EC98:
    lwz r5, 0x8(r4)
    addi r3, r7, 0x4
    addi r0, r7, 0x8
    stwx r6, r5, r7
    addi r7, r7, 0xc
    lwz r5, 0x8(r4)
    stwx r6, r5, r3
    lwz r3, 0x8(r4)
    stwx r6, r3, r0
    bdnz lbl_8000EC98
lbl_8000ECC0:
    cmpwi r31, 0x0
    ble lbl_8000ECF8
    lis r4, lbl_80222A18@ha
    lis r3, lbl_80222BA8@ha
    addi r5, r4, lbl_80222A18@l
    stw r31, 0xc(r5)
    mr r4, r31
    addi r3, r3, lbl_80222BA8@l
    bl F_LoadMalloc
    lis r4, lbl_80222A18@ha
    addi r4, r4, lbl_80222A18@l
    stw r3, 0x10(r4)
    stw r3, 0x14(r4)
    b lbl_8000ED10
lbl_8000ECF8:
    lis r3, lbl_80222A18@ha
    li r0, 0x0
    addi r3, r3, lbl_80222A18@l
    stw r0, 0xc(r3)
    stw r0, 0x10(r3)
    stw r0, 0x14(r3)
lbl_8000ED10:
    lmw r16, 0x10(r1)
    lwz r0, 0x54(r1)
    mtlr r0
    addi r1, r1, 0x50
    blr
}
#else
void fn_8000EAA4(int n, int nameSize) {
    s32 i;

    if (n == 0) {
        lbl_80222A18.enabled = 0;
        lbl_80276FF0.v = 0;
        lbl_80222A18.count = 0;
        lbl_80222A18.entries = 0;
        lbl_80222A18.nameSize = 0;
        lbl_80222A18.names = 0;
        lbl_80222A18.namePtr = 0;
        return;
    }
    lbl_80222A18.enabled = 1;
    lbl_80222A18.count = 0;
    lbl_80222A18.max = n - 1;
    DP_SET(lbl_80222A18.entries, (ResEntry*)F_LoadMalloc(lbl_80222BA8, n * sizeof(ResEntry)));
    for (i = 0; i < n; i++) {
        DPP(ResEntry, lbl_80222A18.entries)[i].name = 0;
        DPP(ResEntry, lbl_80222A18.entries)[i].offset = 0;
        DPP(ResEntry, lbl_80222A18.entries)[i].size = 0;
    }
    if (nameSize > 0) {
        lbl_80222A18.nameSize = nameSize;
        DP_SET(lbl_80222A18.names, (char*)F_LoadMalloc(lbl_80222BA8, nameSize));
        lbl_80222A18.namePtr = lbl_80222A18.names;
        return;
    }
    lbl_80222A18.nameSize = 0;
    lbl_80222A18.names = 0;
    lbl_80222A18.namePtr = 0;
}
#endif
EXTERN_C_END
