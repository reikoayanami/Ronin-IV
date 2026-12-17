/* RKO (26/09/26 22:11) — T5.17: game/obj.c, TU PARCIAL (0x8006F3FC-0x8007016C, G4NJDA; nombre propio). Gestor de
 * recursos con caché: LoadObj(ruta, tipos) carga, según los tipos pedidos (o la extensión), un archivo HSD (.dat, con
 * sus referencias externas y la tabla .jcv), un .mot, las 4 piezas de un .ptl, un .txg o un script .seq, y lo registra
 * con su nombre (últimos 15 caracteres) en la lista de lbl_80229008 (misma forma que la FDB: nodos de un pool y
 * centinela incrustado). Si ya estaba cargado, devuelve la entrada. Las copias estáticas strmfe/AreSameFile marcan la
 * TU. C en el DOL (sin mangling). */
#include "game/sdk.h"
#include "game/slib.h"
#include "game/obj.h"
#include "sysdolphin/archive.h"
#undef strmfe /* esta TU tiene su propia copia estática (la de slib_pack es C++) */

typedef struct DISC_STRUCT ObjPtl {
    DISC_PTR(void) ptl;
    DISC_PTR(void) txg;
    DISC_PTR(void) ref;
    DISC_PTR(void) txf;
} ObjPtl;

extern const char lbl_80279078[5]; /* ".dat" */
extern const char lbl_80279080[5]; /* ".mot" */
extern const char lbl_80279088[4]; /* "ptl" */
extern const char lbl_8027908C[5]; /* ".txg" */
extern const char lbl_80279094[5]; /* ".seq" */
extern const char lbl_8027909C[5]; /* ".jcv" */
extern const char lbl_802790A4[5]; /* ".ptl" */
extern const char lbl_802790AC[5]; /* ".ref" */
extern const char lbl_802790B4[5]; /* ".txf" */
extern char lbl_80201430[11];      /* "scene_data" */
#if defined(__MWERKS__)
extern unsigned char __lower_map[256];
#define TOLOWER(c) ((c) == -1 ? -1 : __lower_map[(unsigned char)(c)])
#else
#define TOLOWER(c) ((c) >= 'A' && (c) <= 'Z' ? (c) + 0x20 : (c))
#endif

void* SLIB_LoadMallocBFile(char* path);
void* SLIB_LoadMallocFile(char* path);
char* strcat(char* dst, const char* src);
char* strchr(const char* s, int c);
void* fn_8006F3FC(char* path, u32 full);
void* fn_8006F42C(u32 size, u32 full);
HSD_Archive* fn_8006F24C(char* path, u32 full);
void fn_8006F30C(HSD_Archive* ar);
int LoadObj_readMOTHeader(void* mot);
void fn_80070F64(void* txg, int x);
void GXInvalidateVtxCache(void);
void GXInvalidateTexAll(void);
void HSD_ArchiveLoad(void);

static void strmfe(char* dst, char* src, const char* ext);
static int AreSameFile(char* name, char* path);
static void fn_8006FFB8(char* dst, char* path);
int fn_8006FBD8(char* path);
ObjEntry* fn_80070010(char* path);
ObjEntry* fn_80070088(char* path);
void* fn_8006F57C(char* path, u32 flags);

/* RKO (27/09/26 11:35) — T5.23: la TU empieza en 0x8006F24C (estas dos van antes de fn_8006F3FC). */
/* archivo HSD desde un fichero: se carga entero (o en el heap alto con `full`), se copia la cabecera y se monta */
#if defined(__MWERKS__)
/* NONMATCHING en C (T5.23): registros + el doble SLIB_M_Free (patrón conocido). El DOL usa el asm original;
 * el port, el C. */
asm HSD_Archive* fn_8006F24C(char* path, u32 full) {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    stw r30, 0x8(r1)
    mr r30, r4
    bl fn_8006F3FC
    mr. r31, r3
    bne lbl_8006F278
    li r3, 0x0
    b lbl_8006F2F4
lbl_8006F278:
    mr r4, r30
    li r3, 0x44
    bl fn_8006F42C
    mr. r30, r3
    bne lbl_8006F2A4
    lis r3, lbl_80222BA8@ha
    mr r4, r31
    addi r3, r3, lbl_80222BA8@l
    bl SLIB_M_Free
    li r3, 0x0
    b lbl_8006F2F4
lbl_8006F2A4:
    mr r4, r31
    li r5, 0x20
    bl memcpy
    lwz r5, 0x0(r30)
    mr r3, r30
    mr r4, r31
    bl HSD_ArchiveParse
    cmpwi r3, 0x0
    beq lbl_8006F2F0
    lis r3, lbl_80222BA8@ha
    mr r4, r30
    addi r3, r3, lbl_80222BA8@l
    bl SLIB_M_Free
    lis r3, lbl_80222BA8@ha
    mr r4, r31
    addi r3, r3, lbl_80222BA8@l
    bl SLIB_M_Free
    li r3, 0x0
    b lbl_8006F2F4
lbl_8006F2F0:
    mr r3, r30
lbl_8006F2F4:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}
#else
HSD_Archive* fn_8006F24C(char* path, u32 full) {
    u8* data = (u8*)fn_8006F3FC(path, full);
    HSD_Archive* ar;

    if (data == NULL) {
        return NULL;
    }
    ar = (HSD_Archive*)fn_8006F42C(sizeof(HSD_Archive), full);
    if (ar == NULL) {
        SLIB_M_Free(GADDR(lbl_80222BA8), data);
        return NULL;
    }
    memcpy(ar, data, 0x20);
    if (HSD_ArchiveParse(ar, data, ar->header.file_size) != 0) {
        SLIB_M_Free(GADDR(lbl_80222BA8), ar);
        SLIB_M_Free(GADDR(lbl_80222BA8), data);
        return NULL;
    }
    return ar;
}
#endif

/* liberar un archivo montado con fn_8006F24C (o cargado por partes) */
void fn_8006F30C(HSD_Archive* ar) {
    if (ar == NULL) {
        return;
    }
    if (!(ar->flags & 1)) {
        if (ar->data != 0) {
            SLIB_M_Free(GADDR(lbl_80222BA8), DP(void, ar->data));
        }
        if (ar->reloc != 0) {
            SLIB_M_Free(GADDR(lbl_80222BA8), DP(void, ar->reloc));
        }
        if (ar->pub != 0) {
            SLIB_M_Free(GADDR(lbl_80222BA8), DP(void, ar->pub));
        }
        if (ar->ext != 0) {
            SLIB_M_Free(GADDR(lbl_80222BA8), DP(void, ar->ext));
        }
        if (ar->symbols != 0) {
            SLIB_M_Free(GADDR(lbl_80222BA8), DP(void, ar->symbols));
        }
        if (ar->name != 0) {
            SLIB_M_Free(GADDR(lbl_80222BA8), DP(void, ar->name));
        }
    } else {
        SLIB_M_Free(GADDR(lbl_80222BA8), DP(u8, ar->data) - 0x20);
    }
    SLIB_M_Free(GADDR(lbl_80222BA8), ar);
}

void* fn_8006F3FC(char* path, u32 full) {
    if (full) {
        return SLIB_LoadMallocBFile(path);
    }
    return SLIB_LoadMallocFile(path);
}

void* fn_8006F42C(u32 size, u32 full) {
    if (full) {
        return M_Alloc_Full(lbl_80222BA8, size);
    }
    return F_LoadMalloc(lbl_80222BA8, size);
}

void fn_8006F474(void) {
}

void fn_8006F478(void) {
}

/* recorridos vacíos de las dos tablas de un "scene_data" (quedaron de depuración) */
void fn_8006F47C(gu32* sd) {
    gu32* p;

    p = DP(gu32, sd[0].v);
    if (p != NULL) {
        while (p->v != 0) {
            p++;
        }
    }
    p = DP(gu32, sd[2].v);
    if (p != NULL) {
        while (p->v != 0) {
            p++;
        }
    }
}

void fn_8006F4C0(void) {
}

#if defined(__MWERKS__)
/* NONMATCHING en C (T5.17): política de velocidad. El DOL usa el asm original; el port, el C. */
asm void fn_8006F4C4(int verbose) {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    lis r4, lbl_80229008@ha
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    stw r30, 0x18(r1)
    stw r29, 0x14(r1)
    mr r29, r3
    addi r3, r4, lbl_80229008@l
    lwz r30, 0x14(r3)
    b lbl_8006F554
lbl_8006F4F0:
    cmpwi r29, 0x0
    beq lbl_8006F508
    lwz r3, 0x24(r31)
    cmplwi r3, 0x0
    beq lbl_8006F508
    bl fn_8006F4C0
lbl_8006F508:
    cmpwi r29, 0x0
    beq lbl_8006F520
    lwz r3, 0x28(r31)
    cmplwi r3, 0x0
    beq lbl_8006F520
    bl fn_8006F47C
lbl_8006F520:
    cmpwi r29, 0x0
    beq lbl_8006F538
    lwz r3, 0x30(r31)
    cmplwi r3, 0x0
    beq lbl_8006F538
    bl fn_8006F478
lbl_8006F538:
    cmpwi r29, 0x0
    beq lbl_8006F550
    lwz r3, 0x34(r31)
    cmplwi r3, 0x0
    beq lbl_8006F550
    bl fn_8006F474
lbl_8006F550:
    lwz r30, 0x8(r30)
lbl_8006F554:
    lwz r31, 0x0(r30)
    cmplwi r31, 0x1
    bne lbl_8006F4F0
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}
#else
void fn_8006F4C4(int verbose) {
    ObjEntry* e;
    ObjLink* link;

    for (link = DPP(ObjLink, lbl_80229008.list.next); GA_RAW(e = GP_RAW(ObjEntry, link->owner)) != GA_RAW(OBJ_END);
         link = DPP(ObjLink, link->next)) {
        if (verbose && e->archive != 0) {
            fn_8006F4C0();
        }
        if (verbose && e->scene != 0) {
            fn_8006F47C(DPP(gu32, e->scene));
        }
        if (verbose && e->mot != 0) {
            fn_8006F478();
        }
        if (verbose && e->ptl != 0) {
            fn_8006F474();
        }
    }
}
#endif

/* archivo HSD con sus dependencias y referencias externas resueltas */
#if defined(__MWERKS__)
/* NONMATCHING en C (T5.17): política de velocidad. El DOL usa el asm original; el port, el C. */
asm void* fn_8006F57C(char* path, u32 flags) {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    rlwinm r4, r4, 0, 20, 20
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    stw r30, 0x8(r1)
    bl fn_8006F24C
    mr. r30, r3
    bne lbl_8006F5A8
    li r3, 0x0
    b lbl_8006F5F8
lbl_8006F5A8:
    lis r5, HSD_ArchiveLoad@ha
    li r4, 0x0
    addi r5, r5, HSD_ArchiveLoad@l
    li r6, 0x0
    bl HSD_ArchiveLoadDepends
    mr r3, r30
    li r4, 0x0
    bl HSD_ArchiveResolveReference
    li r31, 0x0
lbl_8006F5CC:
    mr r3, r30
    mr r4, r31
    bl HSD_ArchiveGetExtern
    mr. r4, r3
    beq lbl_8006F5F4
    mr r3, r30
    li r5, 0x0
    bl HSD_ArchiveLocateExtern
    addi r31, r31, 0x1
    b lbl_8006F5CC
lbl_8006F5F4:
    mr r3, r30
lbl_8006F5F8:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}
#else
void* fn_8006F57C(char* path, u32 flags) {
    void* ar = fn_8006F24C(path, flags & OBJ_FULL);
    void* ext;
    int i;

    if (ar == NULL) {
        return NULL;
    }
    HSD_ArchiveLoadDepends(ar, 0, GFNP(HSD_ArchiveLoad), 0);
    HSD_ArchiveResolveReference(ar, 0);
    for (i = 0; (ext = HSD_ArchiveGetExtern(ar, i)) != NULL; i++) {
        HSD_ArchiveLocateExtern(ar, ext, 0);
    }
    return ar;
}
#endif

#if defined(__MWERKS__)
/* NONMATCHING en C (T5.17): política de velocidad. El DOL usa el asm original; el port, el C. */
asm ObjEntry* LoadObj(char* path, u32 types) {
    nofralloc
    stwu r1, -0x120(r1)
    mflr r0
    lis r5, lbl_80229008@ha
    stw r0, 0x124(r1)
    stmw r26, 0x108(r1)
    mr r28, r3
    li r31, 0x0
    lwz r0, lbl_80229008@l(r5)
    or r29, r4, r0
    clrlwi. r0, r29, 31
    beq lbl_8006F64C
    mr r4, r28
    addi r3, r1, 0x8
    la r5, lbl_80279078(r2)
    bl strmfe
lbl_8006F64C:
    rlwinm. r0, r29, 0, 30, 30
    beq lbl_8006F664
    mr r4, r28
    addi r3, r1, 0x8
    la r5, lbl_80279080(r2)
    bl strmfe
lbl_8006F664:
    rlwinm. r0, r29, 0, 29, 29
    beq lbl_8006F67C
    mr r4, r28
    addi r3, r1, 0x8
    la r5, lbl_80279088(r2)
    bl strmfe
lbl_8006F67C:
    rlwinm. r0, r29, 0, 28, 28
    beq lbl_8006F694
    mr r4, r28
    addi r3, r1, 0x8
    la r5, lbl_8027908C(r2)
    bl strmfe
lbl_8006F694:
    rlwinm. r0, r29, 0, 27, 27
    beq lbl_8006F6AC
    mr r4, r28
    addi r3, r1, 0x8
    la r5, lbl_80279094(r2)
    bl strmfe
lbl_8006F6AC:
    clrlwi. r30, r29, 27
    bne lbl_8006F6C0
    mr r4, r28
    addi r3, r1, 0x8
    bl strcpy
lbl_8006F6C0:
    rlwinm. r0, r29, 0, 18, 18
    bne lbl_8006F6DC
    addi r3, r1, 0x8
    bl fn_80070010
    mr. r31, r3
    beq lbl_8006F6DC
    b lbl_8006FBC4
lbl_8006F6DC:
    cmplwi r30, 0x0
    bne lbl_8006F6F0
    mr r3, r28
    bl fn_8006FBD8
    or r29, r29, r3
lbl_8006F6F0:
    clrlwi. r0, r29, 31
    beq lbl_8006F9A0
    rlwinm r27, r29, 0, 20, 20
    addi r3, r1, 0x8
    mr r4, r27
    bl fn_8006F57C
    mr. r26, r3
    bne lbl_8006F718
    li r3, 0x0
    b lbl_8006FBC4
lbl_8006F718:
    lis r4, lbl_80201430@ha
    addi r4, r4, lbl_80201430@l
    bl HSD_ArchiveGetPublicAddress
    mr. r30, r3
    bne lbl_8006F73C
    mr r3, r26
    bl fn_8006F30C
    li r3, 0x0
    b lbl_8006FBC4
lbl_8006F73C:
    addi r3, r1, 0x8
    bl fn_80070088
    stw r26, 0x24(r3)
    mr r31, r3
    li r0, 0x0
    mr r4, r28
    stw r30, 0x28(r31)
    addi r3, r1, 0x8
    la r5, lbl_8027909C(r2)
    stw r29, 0x0(r31)
    stw r0, 0x2c(r31)
    bl strmfe
    addi r3, r1, 0x8
    bl F_IsFile
    cmpwi r3, 0x0
    bne lbl_8006F998
    mr r4, r27
    addi r3, r1, 0x8
    li r30, 0x0
    bl fn_8006F3FC
    stw r3, 0x2c(r31)
    li r3, 0x0
    b lbl_8006F7AC
lbl_8006F798:
    lwzx r0, r4, r3
    addi r30, r30, 0x1
    add r0, r0, r4
    stwx r0, r4, r3
    addi r3, r3, 0x4
lbl_8006F7AC:
    lwz r4, 0x2c(r31)
    lwzx r0, r4, r3
    cmplwi r0, 0x0
    bne lbl_8006F798
    cmpwi r30, 0x0
    li r4, 0x0
    ble lbl_8006F998
    cmpwi r30, 0x8
    subi r5, r30, 0x8
    ble lbl_8006F954
    addi r0, r5, 0x7
    mr r3, r4
    srwi r0, r0, 3
    mtctr r0
    cmpwi r5, 0x0
    ble lbl_8006F954
lbl_8006F7EC:
    lwz r27, 0x2c(r31)
    addi r12, r3, 0x4
    addi r11, r3, 0x8
    addi r10, r3, 0xc
    lwzx r5, r27, r3
    addi r9, r3, 0x10
    addi r8, r3, 0x14
    addi r7, r3, 0x18
    lwz r0, 0x0(r5)
    addi r6, r3, 0x1c
    addi r4, r4, 0x8
    add r0, r0, r27
    stw r0, 0x0(r5)
    lwz r27, 0x2c(r31)
    lwzx r5, r27, r3
    addi r3, r3, 0x20
    lwz r0, 0x4(r5)
    add r0, r0, r27
    stw r0, 0x4(r5)
    lwz r27, 0x2c(r31)
    lwzx r5, r27, r12
    lwz r0, 0x0(r5)
    add r0, r0, r27
    stw r0, 0x0(r5)
    lwz r27, 0x2c(r31)
    lwzx r5, r27, r12
    lwz r0, 0x4(r5)
    add r0, r0, r27
    stw r0, 0x4(r5)
    lwz r12, 0x2c(r31)
    lwzx r5, r12, r11
    lwz r0, 0x0(r5)
    add r0, r0, r12
    stw r0, 0x0(r5)
    lwz r12, 0x2c(r31)
    lwzx r5, r12, r11
    lwz r0, 0x4(r5)
    add r0, r0, r12
    stw r0, 0x4(r5)
    lwz r11, 0x2c(r31)
    lwzx r5, r11, r10
    lwz r0, 0x0(r5)
    add r0, r0, r11
    stw r0, 0x0(r5)
    lwz r11, 0x2c(r31)
    lwzx r5, r11, r10
    lwz r0, 0x4(r5)
    add r0, r0, r11
    stw r0, 0x4(r5)
    lwz r10, 0x2c(r31)
    lwzx r5, r10, r9
    lwz r0, 0x0(r5)
    add r0, r0, r10
    stw r0, 0x0(r5)
    lwz r10, 0x2c(r31)
    lwzx r5, r10, r9
    lwz r0, 0x4(r5)
    add r0, r0, r10
    stw r0, 0x4(r5)
    lwz r9, 0x2c(r31)
    lwzx r5, r9, r8
    lwz r0, 0x0(r5)
    add r0, r0, r9
    stw r0, 0x0(r5)
    lwz r9, 0x2c(r31)
    lwzx r5, r9, r8
    lwz r0, 0x4(r5)
    add r0, r0, r9
    stw r0, 0x4(r5)
    lwz r8, 0x2c(r31)
    lwzx r5, r8, r7
    lwz r0, 0x0(r5)
    add r0, r0, r8
    stw r0, 0x0(r5)
    lwz r8, 0x2c(r31)
    lwzx r5, r8, r7
    lwz r0, 0x4(r5)
    add r0, r0, r8
    stw r0, 0x4(r5)
    lwz r7, 0x2c(r31)
    lwzx r5, r7, r6
    lwz r0, 0x0(r5)
    add r0, r0, r7
    stw r0, 0x0(r5)
    lwz r7, 0x2c(r31)
    lwzx r5, r7, r6
    lwz r0, 0x4(r5)
    add r0, r0, r7
    stw r0, 0x4(r5)
    bdnz lbl_8006F7EC
lbl_8006F954:
    subf r0, r4, r30
    slwi r5, r4, 2
    mtctr r0
    cmpw r4, r30
    bge lbl_8006F998
lbl_8006F968:
    lwz r4, 0x2c(r31)
    lwzx r3, r4, r5
    lwz r0, 0x0(r3)
    add r0, r0, r4
    stw r0, 0x0(r3)
    lwz r4, 0x2c(r31)
    lwzx r3, r4, r5
    addi r5, r5, 0x4
    lwz r0, 0x4(r3)
    add r0, r0, r4
    stw r0, 0x4(r3)
    bdnz lbl_8006F968
lbl_8006F998:
    bl GXInvalidateVtxCache
    bl GXInvalidateTexAll
lbl_8006F9A0:
    rlwinm. r0, r29, 0, 30, 30
    beq lbl_8006F9DC
    addi r3, r1, 0x8
    rlwinm r4, r29, 0, 20, 20
    bl fn_8006F3FC
    mr. r30, r3
    bne lbl_8006F9C4
    li r3, 0x0
    b lbl_8006FBC4
lbl_8006F9C4:
    bl LoadObj_readMOTHeader
    addi r3, r1, 0x8
    bl fn_80070088
    stw r30, 0x30(r3)
    mr r31, r3
    stw r29, 0x0(r3)
lbl_8006F9DC:
    rlwinm. r0, r29, 0, 29, 29
    beq lbl_8006FB44
    rlwinm r27, r29, 0, 20, 20
    li r3, 0x10
    mr r4, r27
    bl fn_8006F42C
    mr. r30, r3
    bne lbl_8006FA04
    li r3, 0x0
    b lbl_8006FBC4
lbl_8006FA04:
    mr r4, r28
    addi r3, r1, 0x8
    la r5, lbl_802790A4(r2)
    bl strmfe
    mr r4, r27
    addi r3, r1, 0x8
    bl fn_8006F3FC
    stw r3, 0x0(r30)
    lwz r0, 0x0(r30)
    cmplwi r0, 0x0
    bne lbl_8006FA48
    lis r3, lbl_80222BA8@ha
    mr r4, r30
    addi r3, r3, lbl_80222BA8@l
    bl SLIB_M_Free
    li r3, 0x0
    b lbl_8006FBC4
lbl_8006FA48:
    mr r4, r28
    addi r3, r1, 0x8
    la r5, lbl_8027908C(r2)
    bl strmfe
    mr r4, r27
    addi r3, r1, 0x8
    bl fn_8006F3FC
    stw r3, 0x4(r30)
    lwz r0, 0x4(r30)
    cmplwi r0, 0x0
    bne lbl_8006FA9C
    lis r3, lbl_80222BA8@ha
    lwz r4, 0x0(r30)
    addi r3, r3, lbl_80222BA8@l
    bl SLIB_M_Free
    lis r3, lbl_80222BA8@ha
    mr r4, r30
    addi r3, r3, lbl_80222BA8@l
    bl SLIB_M_Free
    li r3, 0x0
    b lbl_8006FBC4
lbl_8006FA9C:
    mr r4, r28
    addi r3, r1, 0x8
    la r5, lbl_802790AC(r2)
    bl strmfe
    mr r4, r27
    addi r3, r1, 0x8
    bl fn_8006F3FC
    stw r3, 0x8(r30)
    lwz r0, 0x8(r30)
    cmplwi r0, 0x0
    bne lbl_8006FB00
    lis r3, lbl_80222BA8@ha
    lwz r4, 0x0(r30)
    addi r3, r3, lbl_80222BA8@l
    bl SLIB_M_Free
    lis r3, lbl_80222BA8@ha
    lwz r4, 0x4(r30)
    addi r3, r3, lbl_80222BA8@l
    bl SLIB_M_Free
    lis r3, lbl_80222BA8@ha
    mr r4, r30
    addi r3, r3, lbl_80222BA8@l
    bl SLIB_M_Free
    li r3, 0x0
    b lbl_8006FBC4
lbl_8006FB00:
    mr r4, r28
    addi r3, r1, 0x8
    la r5, lbl_802790B4(r2)
    bl strmfe
    mr r4, r27
    addi r3, r1, 0x8
    bl fn_8006F3FC
    stw r3, 0xc(r30)
    mr r4, r28
    addi r3, r1, 0x8
    la r5, lbl_802790A4(r2)
    bl strmfe
    addi r3, r1, 0x8
    bl fn_80070088
    stw r30, 0x34(r3)
    mr r31, r3
    stw r29, 0x0(r3)
lbl_8006FB44:
    rlwinm. r0, r29, 0, 28, 28
    beq lbl_8006FB88
    addi r3, r1, 0x8
    rlwinm r4, r29, 0, 20, 20
    bl fn_8006F3FC
    mr. r28, r3
    bne lbl_8006FB68
    li r3, 0x0
    b lbl_8006FBC4
lbl_8006FB68:
    addi r3, r1, 0x8
    bl fn_80070088
    stw r28, 0x38(r3)
    mr r31, r3
    li r4, 0x0
    lwz r3, 0x38(r3)
    bl fn_80070F64
    stw r29, 0x0(r31)
lbl_8006FB88:
    rlwinm. r0, r29, 0, 27, 27
    beq lbl_8006FBC0
    addi r3, r1, 0x8
    rlwinm r4, r29, 0, 20, 20
    bl fn_8006F3FC
    mr. r28, r3
    bne lbl_8006FBAC
    li r3, 0x0
    b lbl_8006FBC4
lbl_8006FBAC:
    addi r3, r1, 0x8
    bl fn_80070088
    stw r28, 0x3c(r3)
    mr r31, r3
    stw r29, 0x0(r3)
lbl_8006FBC0:
    mr r3, r31
lbl_8006FBC4:
    lmw r26, 0x108(r1)
    lwz r0, 0x124(r1)
    mtlr r0
    addi r1, r1, 0x120
    blr
}
#else
ObjEntry* LoadObj(char* path, u32 types) {
    char name[256];
    ObjEntry* e = NULL;
    u32 flags = types | lbl_80229008.flags;
    u32 t;

    if (flags & OBJ_DAT) {
        strmfe(name, path, lbl_80279078);
    }
    if (flags & OBJ_MOT) {
        strmfe(name, path, lbl_80279080);
    }
    if (flags & OBJ_PTL) {
        strmfe(name, path, lbl_80279088);
    }
    if (flags & OBJ_TXG) {
        strmfe(name, path, lbl_8027908C);
    }
    if (flags & OBJ_SEQ) {
        strmfe(name, path, lbl_80279094);
    }
    t = flags & OBJ_TYPES;
    if (t == 0) {
        strcpy(name, path);
    }
    if (!(flags & OBJ_NOCACHE)) {
        e = fn_80070010(name);
        if (e != NULL) {
            return e;
        }
    }
    if (t == 0) {
        flags |= fn_8006FBD8(path);
    }
    if (flags & OBJ_DAT) {
        u32 full = flags & OBJ_FULL;
        void* ar = fn_8006F57C(name, full);
        void* scene;

        if (ar == NULL) {
            return NULL;
        }
        scene = HSD_ArchiveGetPublicAddress(ar, lbl_80201430);
        if (scene == NULL) {
            fn_8006F30C(ar);
            return NULL;
        }
        e = fn_80070088(name);
        DP_SET(e->archive, ar);
        DP_SET(e->scene, scene);
        e->flags = flags;
        e->jcv = 0;
        strmfe(name, path, lbl_8027909C);
        if (F_IsFile(name) == 0) {
            int n = 0;
            int i;
            gu32* tbl;

            DP_SET(e->jcv, fn_8006F3FC(name, full));
            for (i = 0; (tbl = DPP(gu32, e->jcv))[i].v != 0; i++) { /* desplazamientos → direcciones */
                n++;
                tbl[i].v += GADDR(tbl);
            }
            for (i = 0; i < n; i++) {
                tbl = DPP(gu32, e->jcv);
                DP(gu32, tbl[i].v)[0].v += GADDR(tbl);
                tbl = DPP(gu32, e->jcv);
                DP(gu32, tbl[i].v)[1].v += GADDR(tbl);
            }
        }
        GXInvalidateVtxCache();
        GXInvalidateTexAll();
    }
    if (flags & OBJ_MOT) {
        void* mot = fn_8006F3FC(name, flags & OBJ_FULL);

        if (mot == NULL) {
            return NULL;
        }
        LoadObj_readMOTHeader(mot);
        e = fn_80070088(name);
        DP_SET(e->mot, mot);
        e->flags = flags;
    }
    if (flags & OBJ_PTL) {
        u32 full = flags & OBJ_FULL;
        ObjPtl* p = (ObjPtl*)fn_8006F42C(0x10, full);

        if (p == NULL) {
            return NULL;
        }
        strmfe(name, path, lbl_802790A4);
        DP_SET(p->ptl, fn_8006F3FC(name, full));
        if (p->ptl == 0) {
            SLIB_M_Free(GADDR(lbl_80222BA8), (void*)p);
            return NULL;
        }
        strmfe(name, path, lbl_8027908C);
        DP_SET(p->txg, fn_8006F3FC(name, full));
        if (p->txg == 0) {
            SLIB_M_Free(GADDR(lbl_80222BA8), DPP(void, p->ptl));
            SLIB_M_Free(GADDR(lbl_80222BA8), (void*)p);
            return NULL;
        }
        strmfe(name, path, lbl_802790AC);
        DP_SET(p->ref, fn_8006F3FC(name, full));
        if (p->ref == 0) {
            SLIB_M_Free(GADDR(lbl_80222BA8), DPP(void, p->ptl));
            SLIB_M_Free(GADDR(lbl_80222BA8), DPP(void, p->txg));
            SLIB_M_Free(GADDR(lbl_80222BA8), (void*)p);
            return NULL;
        }
        strmfe(name, path, lbl_802790B4);
        DP_SET(p->txf, fn_8006F3FC(name, full));
        strmfe(name, path, lbl_802790A4);
        e = fn_80070088(name);
        DP_SET(e->ptl, p);
        e->flags = flags;
    }
    if (flags & OBJ_TXG) {
        void* txg = fn_8006F3FC(name, flags & OBJ_FULL);

        if (txg == NULL) {
            return NULL;
        }
        e = fn_80070088(name);
        DP_SET(e->txg, txg);
        fn_80070F64(DPP(void, e->txg), 0);
        e->flags = flags;
    }
    if (flags & OBJ_SEQ) {
        void* seq = fn_8006F3FC(name, flags & OBJ_FULL);

        if (seq == NULL) {
            return NULL;
        }
        e = fn_80070088(name);
        DP_SET(e->seq, seq);
        e->flags = flags;
    }
    return e;
}
#endif

/* tipo por la extensión (.dat .mot .ptl .txg .seq), sin distinguir mayúsculas */
#if defined(__MWERKS__)
/* NONMATCHING en C (T5.17): política de velocidad. El DOL usa el asm original; el port, el C. */
asm int fn_8006FBD8(char* path) {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    li r4, 0x2e
    stw r0, 0x14(r1)
    bl strchr
    cmplwi r3, 0x0
    beq lbl_8006FED8
    lbz r0, 0x0(r3)
    cmpwi r0, 0x2e
    bne lbl_8006FED8
    lbz r0, 0x1(r3)
    extsb r0, r0
    cmpwi r0, -0x1
    bne lbl_8006FC18
    li r4, -0x1
    b lbl_8006FC28
lbl_8006FC18:
    lis r4, __lower_map@ha
    clrlwi r5, r0, 24
    addi r4, r4, __lower_map@l
    lbzx r4, r4, r5
lbl_8006FC28:
    cmpwi r4, 0x64
    bne lbl_8006FC98
    lbz r5, 0x2(r3)
    extsb r5, r5
    cmpwi r5, -0x1
    bne lbl_8006FC48
    li r4, -0x1
    b lbl_8006FC58
lbl_8006FC48:
    lis r4, __lower_map@ha
    clrlwi r5, r5, 24
    addi r4, r4, __lower_map@l
    lbzx r4, r4, r5
lbl_8006FC58:
    cmpwi r4, 0x61
    bne lbl_8006FC98
    lbz r5, 0x3(r3)
    extsb r5, r5
    cmpwi r5, -0x1
    bne lbl_8006FC78
    li r4, -0x1
    b lbl_8006FC88
lbl_8006FC78:
    lis r4, __lower_map@ha
    clrlwi r5, r5, 24
    addi r4, r4, __lower_map@l
    lbzx r4, r4, r5
lbl_8006FC88:
    cmpwi r4, 0x74
    bne lbl_8006FC98
    li r3, 0x1
    b lbl_8006FEDC
lbl_8006FC98:
    cmpwi r0, -0x1
    bne lbl_8006FCA8
    li r4, -0x1
    b lbl_8006FCB8
lbl_8006FCA8:
    lis r4, __lower_map@ha
    clrlwi r5, r0, 24
    addi r4, r4, __lower_map@l
    lbzx r4, r4, r5
lbl_8006FCB8:
    cmpwi r4, 0x6d
    bne lbl_8006FD28
    lbz r5, 0x2(r3)
    extsb r5, r5
    cmpwi r5, -0x1
    bne lbl_8006FCD8
    li r4, -0x1
    b lbl_8006FCE8
lbl_8006FCD8:
    lis r4, __lower_map@ha
    clrlwi r5, r5, 24
    addi r4, r4, __lower_map@l
    lbzx r4, r4, r5
lbl_8006FCE8:
    cmpwi r4, 0x6f
    bne lbl_8006FD28
    lbz r5, 0x3(r3)
    extsb r5, r5
    cmpwi r5, -0x1
    bne lbl_8006FD08
    li r4, -0x1
    b lbl_8006FD18
lbl_8006FD08:
    lis r4, __lower_map@ha
    clrlwi r5, r5, 24
    addi r4, r4, __lower_map@l
    lbzx r4, r4, r5
lbl_8006FD18:
    cmpwi r4, 0x74
    bne lbl_8006FD28
    li r3, 0x2
    b lbl_8006FEDC
lbl_8006FD28:
    cmpwi r0, -0x1
    bne lbl_8006FD38
    li r4, -0x1
    b lbl_8006FD48
lbl_8006FD38:
    lis r4, __lower_map@ha
    clrlwi r5, r0, 24
    addi r4, r4, __lower_map@l
    lbzx r4, r4, r5
lbl_8006FD48:
    cmpwi r4, 0x70
    bne lbl_8006FDB8
    lbz r5, 0x2(r3)
    extsb r5, r5
    cmpwi r5, -0x1
    bne lbl_8006FD68
    li r4, -0x1
    b lbl_8006FD78
lbl_8006FD68:
    lis r4, __lower_map@ha
    clrlwi r5, r5, 24
    addi r4, r4, __lower_map@l
    lbzx r4, r4, r5
lbl_8006FD78:
    cmpwi r4, 0x74
    bne lbl_8006FDB8
    lbz r5, 0x3(r3)
    extsb r5, r5
    cmpwi r5, -0x1
    bne lbl_8006FD98
    li r4, -0x1
    b lbl_8006FDA8
lbl_8006FD98:
    lis r4, __lower_map@ha
    clrlwi r5, r5, 24
    addi r4, r4, __lower_map@l
    lbzx r4, r4, r5
lbl_8006FDA8:
    cmpwi r4, 0x6c
    bne lbl_8006FDB8
    li r3, 0x4
    b lbl_8006FEDC
lbl_8006FDB8:
    cmpwi r0, -0x1
    bne lbl_8006FDC8
    li r4, -0x1
    b lbl_8006FDD8
lbl_8006FDC8:
    lis r4, __lower_map@ha
    clrlwi r5, r0, 24
    addi r4, r4, __lower_map@l
    lbzx r4, r4, r5
lbl_8006FDD8:
    cmpwi r4, 0x74
    bne lbl_8006FE48
    lbz r5, 0x2(r3)
    extsb r5, r5
    cmpwi r5, -0x1
    bne lbl_8006FDF8
    li r4, -0x1
    b lbl_8006FE08
lbl_8006FDF8:
    lis r4, __lower_map@ha
    clrlwi r5, r5, 24
    addi r4, r4, __lower_map@l
    lbzx r4, r4, r5
lbl_8006FE08:
    cmpwi r4, 0x78
    bne lbl_8006FE48
    lbz r5, 0x3(r3)
    extsb r5, r5
    cmpwi r5, -0x1
    bne lbl_8006FE28
    li r4, -0x1
    b lbl_8006FE38
lbl_8006FE28:
    lis r4, __lower_map@ha
    clrlwi r5, r5, 24
    addi r4, r4, __lower_map@l
    lbzx r4, r4, r5
lbl_8006FE38:
    cmpwi r4, 0x67
    bne lbl_8006FE48
    li r3, 0x8
    b lbl_8006FEDC
lbl_8006FE48:
    cmpwi r0, -0x1
    bne lbl_8006FE58
    li r0, -0x1
    b lbl_8006FE68
lbl_8006FE58:
    lis r4, __lower_map@ha
    clrlwi r0, r0, 24
    addi r4, r4, __lower_map@l
    lbzx r0, r4, r0
lbl_8006FE68:
    cmpwi r0, 0x73
    bne lbl_8006FED8
    lbz r0, 0x2(r3)
    extsb r0, r0
    cmpwi r0, -0x1
    bne lbl_8006FE88
    li r0, -0x1
    b lbl_8006FE98
lbl_8006FE88:
    lis r4, __lower_map@ha
    clrlwi r0, r0, 24
    addi r4, r4, __lower_map@l
    lbzx r0, r4, r0
lbl_8006FE98:
    cmpwi r0, 0x65
    bne lbl_8006FED8
    lbz r0, 0x3(r3)
    extsb r0, r0
    cmpwi r0, -0x1
    bne lbl_8006FEB8
    li r0, -0x1
    b lbl_8006FEC8
lbl_8006FEB8:
    lis r3, __lower_map@ha
    clrlwi r0, r0, 24
    addi r3, r3, __lower_map@l
    lbzx r0, r3, r0
lbl_8006FEC8:
    cmpwi r0, 0x71
    bne lbl_8006FED8
    li r3, 0x10
    b lbl_8006FEDC
lbl_8006FED8:
    li r3, 0x0
lbl_8006FEDC:
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}
#else
int fn_8006FBD8(char* path) {
    char* p = strchr(path, '.');

    if (p != NULL && *p == '.') {
        if (TOLOWER(p[1]) == 'd' && TOLOWER(p[2]) == 'a' && TOLOWER(p[3]) == 't') {
            return OBJ_DAT;
        }
        if (TOLOWER(p[1]) == 'm' && TOLOWER(p[2]) == 'o' && TOLOWER(p[3]) == 't') {
            return OBJ_MOT;
        }
        if (TOLOWER(p[1]) == 'p' && TOLOWER(p[2]) == 't' && TOLOWER(p[3]) == 'l') {
            return OBJ_PTL;
        }
        if (TOLOWER(p[1]) == 't' && TOLOWER(p[2]) == 'x' && TOLOWER(p[3]) == 'g') {
            return OBJ_TXG;
        }
        if (TOLOWER(p[1]) == 's' && TOLOWER(p[2]) == 'e' && TOLOWER(p[3]) == 'q') {
            return OBJ_SEQ;
        }
    }
    return 0;
}
#endif

static void strmfe(char* dst, char* src, const char* ext) {
    char* dot;

    strcpy(dst, src);
    dot = strchr(dst, '.');
    if (dot != NULL && *dot == '.') {
        *dot = 0;
    }
    if (ext != NULL) {
        strcat(dst, ext);
    }
}

static int AreSameFile(char* name, char* path) {
    s32 len = strlen(path);

    if (len > 15) {
        path = &path[len - 15];
    }
    return strcmp(name, path);
}

static void fn_8006FFB8(char* dst, char* path) {
    s32 len = strlen(path);

    if (len > 15) {
        path = &path[len - 15];
    }
    strcpy(dst, path);
}

ObjEntry* fn_80070010(char* path) {
    ObjEntry* e;
    ObjLink* link;

    for (link = DPP(ObjLink, lbl_80229008.list.next); GA_RAW(e = GP_RAW(ObjEntry, link->owner)) != GA_RAW(OBJ_END);
         link = DPP(ObjLink, link->next)) {
        if (AreSameFile(e->name, path) == 0) {
            return e;
        }
    }
    return NULL;
}

ObjEntry* fn_80070088(char* path) {
    FdbFreeNode* holder;
    FdbFreeNode* node;
    ObjEntry* e;
    ObjLink* tail;

    lbl_80229008.count++;
    holder = DPP(FdbFreeNode, lbl_80229008.free);
    node = DPP(FdbFreeNode, holder->next);
    if (node == NULL) {
        e = NULL;
    } else {
        holder->next = node->next;
        e = (ObjEntry*)((u8*)node + 4);
    }
    if (e == NULL) {
        GUEST_CRASH();
    }
    tail = DPP(ObjLink, lbl_80229008.list.prev);
    DP_SET(DPP(ObjLink, tail->next)->prev, &e->link);
    DP_SET(e->link.owner, e);
    DP_SET(e->link.prev, tail);
    e->link.next = tail->next;
    DP_SET(tail->next, &e->link);
    fn_8006FFB8(e->name, path);
    e->flags = 0;
    e->unk4 = 0;
    e->archive = 0;
    e->scene = 0;
    e->jcv = 0;
    e->mot = 0;
    e->ptl = 0;
    e->seq = 0;
    e->txg = 0;
    return e;
}

u32 fn_80070158(u32 flags) {
    u32 old = lbl_80229008.flags;

    lbl_80229008.flags = flags;
    return old;
}

/* RKO (26/09/26 22:11) — T5.17: el borrado es de la misma TU (DeleteNameObj usa la copia estática de AreSameFile:
 * sin ella el enlace falla). Libera los recursos, desengancha la entrada y devuelve su nodo al pool; devuelve la
 * entrada siguiente de la lista. */
#if defined(__MWERKS__)
/* NONMATCHING en C (T5.17): política de velocidad. El DOL usa el asm original; el port, el C. */
asm ObjEntry* DeleteObj(ObjEntry* e) {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr. r31, r3
    stw r30, 0x8(r1)
    bne lbl_8007018C
    b lbl_80070330
lbl_8007018C:
    lwz r0, 0x0(r31)
    cmplwi r0, 0x0
    bne lbl_8007019C
    b lbl_80070330
lbl_8007019C:
    lis r3, lbl_80229008@ha
    li r0, 0x0
    addi r4, r3, lbl_80229008@l
    lha r3, 0x4(r4)
    subi r3, r3, 0x1
    sth r3, 0x4(r4)
    lwz r30, 0x10(r31)
    stw r0, 0x0(r31)
    stw r0, 0x4(r31)
    stb r0, 0x14(r31)
    lwz r3, 0x24(r31)
    cmplwi r3, 0x0
    beq lbl_800701DC
    bl fn_8006F30C
    li r0, 0x0
    stw r0, 0x24(r31)
lbl_800701DC:
    lwz r0, 0x28(r31)
    cmplwi r0, 0x0
    beq lbl_800701F0
    li r0, 0x0
    stw r0, 0x28(r31)
lbl_800701F0:
    lwz r4, 0x2c(r31)
    cmplwi r4, 0x0
    beq lbl_80070210
    lis r3, lbl_80222BA8@ha
    addi r3, r3, lbl_80222BA8@l
    bl SLIB_M_Free
    li r0, 0x0
    stw r0, 0x2c(r31)
lbl_80070210:
    lwz r4, 0x30(r31)
    cmplwi r4, 0x0
    beq lbl_80070230
    lis r3, lbl_80222BA8@ha
    addi r3, r3, lbl_80222BA8@l
    bl SLIB_M_Free
    li r0, 0x0
    stw r0, 0x30(r31)
lbl_80070230:
    lwz r3, 0x34(r31)
    cmplwi r3, 0x0
    beq lbl_800702C0
    lwz r4, 0x0(r3)
    cmplwi r4, 0x0
    beq lbl_80070254
    lis r3, lbl_80222BA8@ha
    addi r3, r3, lbl_80222BA8@l
    bl SLIB_M_Free
lbl_80070254:
    lwz r3, 0x34(r31)
    lwz r4, 0x4(r3)
    cmplwi r4, 0x0
    beq lbl_80070270
    lis r3, lbl_80222BA8@ha
    addi r3, r3, lbl_80222BA8@l
    bl SLIB_M_Free
lbl_80070270:
    lwz r3, 0x34(r31)
    lwz r4, 0x8(r3)
    cmplwi r4, 0x0
    beq lbl_8007028C
    lis r3, lbl_80222BA8@ha
    addi r3, r3, lbl_80222BA8@l
    bl SLIB_M_Free
lbl_8007028C:
    lwz r3, 0x34(r31)
    lwz r4, 0xc(r3)
    cmplwi r4, 0x0
    beq lbl_800702A8
    lis r3, lbl_80222BA8@ha
    addi r3, r3, lbl_80222BA8@l
    bl SLIB_M_Free
lbl_800702A8:
    lis r3, lbl_80222BA8@ha
    lwz r4, 0x34(r31)
    addi r3, r3, lbl_80222BA8@l
    bl SLIB_M_Free
    li r0, 0x0
    stw r0, 0x34(r31)
lbl_800702C0:
    lwz r4, 0x38(r31)
    cmplwi r4, 0x0
    beq lbl_800702E0
    lis r3, lbl_80222BA8@ha
    addi r3, r3, lbl_80222BA8@l
    bl SLIB_M_Free
    li r0, 0x0
    stw r0, 0x3c(r31)
lbl_800702E0:
    lwz r4, 0x3c(r31)
    cmplwi r4, 0x0
    beq lbl_80070300
    lis r3, lbl_80222BA8@ha
    addi r3, r3, lbl_80222BA8@l
    bl SLIB_M_Free
    li r0, 0x0
    stw r0, 0x3c(r31)
lbl_80070300:
    lwz r5, 0xc(r31)
    lis r3, lbl_80229008@ha
    lwz r4, 0x10(r31)
    addi r3, r3, lbl_80229008@l
    subi r6, r31, 0x4
    stw r4, 0x8(r5)
    stw r5, 0x4(r4)
    lwz r3, 0x8(r3)
    lwz r0, 0x0(r3)
    stw r0, -0x4(r31)
    stw r6, 0x0(r3)
    lwz r3, 0x0(r30)
lbl_80070330:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}
#else
ObjEntry* DeleteObj(ObjEntry* e) {
    ObjLink* next;
    ObjPtl* p;
    ObjLink* prev;
    ObjLink* after;
    FdbFreeNode* node;

    if (e == NULL) {
        return e;
    }
    if (e->flags == 0) {
        return e;
    }
    lbl_80229008.count--;
    next = DPP(ObjLink, e->link.next);
    e->flags = 0;
    e->unk4 = 0;
    ((gu32*)e->name)->v = 0;
    if (e->archive != 0) {
        fn_8006F30C(DPP(void, e->archive));
        e->archive = 0;
    }
    if (e->scene != 0) {
        e->scene = 0;
    }
    if (e->jcv != 0) {
        SLIB_M_Free(GADDR(lbl_80222BA8), DPP(void, e->jcv));
        e->jcv = 0;
    }
    if (e->mot != 0) {
        SLIB_M_Free(GADDR(lbl_80222BA8), DPP(void, e->mot));
        e->mot = 0;
    }
    p = DP(ObjPtl, e->ptl);
    if (p != NULL) {
        if (p->ptl != 0) {
            SLIB_M_Free(GADDR(lbl_80222BA8), DPP(void, p->ptl));
        }
        if (DP(ObjPtl, e->ptl)->txg != 0) {
            SLIB_M_Free(GADDR(lbl_80222BA8), DPP(void, DP(ObjPtl, e->ptl)->txg));
        }
        if (DP(ObjPtl, e->ptl)->ref != 0) {
            SLIB_M_Free(GADDR(lbl_80222BA8), DPP(void, DP(ObjPtl, e->ptl)->ref));
        }
        if (DP(ObjPtl, e->ptl)->txf != 0) {
            SLIB_M_Free(GADDR(lbl_80222BA8), DPP(void, DP(ObjPtl, e->ptl)->txf));
        }
        SLIB_M_Free(GADDR(lbl_80222BA8), DPP(void, e->ptl));
        e->ptl = 0;
    }
    if (e->txg != 0) {
        SLIB_M_Free(GADDR(lbl_80222BA8), DPP(void, e->txg));
        e->seq = 0; /* sic: el original borra el campo del .seq, no el del .txg */
    }
    if (e->seq != 0) {
        SLIB_M_Free(GADDR(lbl_80222BA8), DPP(void, e->seq));
        e->seq = 0;
    }
    prev = DPP(ObjLink, e->link.prev);
    after = DPP(ObjLink, e->link.next);
    DP_SET(prev->next, after);
    DP_SET(after->prev, prev);
    node = (FdbFreeNode*)((u8*)e - 4);
    node->next = DPP(FdbFreeNode, lbl_80229008.free)->next;
    DP_SET(DPP(FdbFreeNode, lbl_80229008.free)->next, node);
    return GP_RAW(ObjEntry, next->owner); /* puede ser el centinela (1): sin DP() */
}
#endif

/* borra las entradas con alguno de los tipos `with` (0 = todas) y ninguno de `without`; devuelve cuántas */
int DeleteAllObj(u32 with, u32 without) {
    ObjLink* link;
    ObjLink* next;
    ObjEntry* e;
    int n = 0;

    if (lbl_80229008.free == 0) {
        return 0;
    }
    for (link = DPP(ObjLink, lbl_80229008.list.next); GA_RAW(e = GP_RAW(ObjEntry, link->owner)) != GA_RAW(OBJ_END); link = next) {
        next = DPP(ObjLink, link->next);
        if ((with == 0 || (e->flags & with)) && !(e->flags & without)) {
            DeleteObj(e);
            n++;
        }
    }
    return n;
}

#if defined(__MWERKS__)
/* NONMATCHING en C (T5.17): política de velocidad. El DOL usa el asm original; el port, el C. */
asm int DeleteNameObj(char* path, u32 with, u32 without) {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    lis r6, lbl_80229008@ha
    stw r0, 0x24(r1)
    stmw r26, 0x8(r1)
    mr r26, r3
    addi r3, r6, lbl_80229008@l
    mr r27, r4
    mr r28, r5
    li r29, 0x0
    lwz r0, 0x8(r3)
    cmplwi r0, 0x0
    bne lbl_80070430
    li r3, 0x0
    b lbl_80070490
lbl_80070430:
    lwz r3, 0x14(r3)
    b lbl_80070480
lbl_80070438:
    lwz r30, 0x8(r3)
    mr r4, r26
    addi r3, r31, 0x14
    bl AreSameFile
    cmpwi r3, 0x0
    bne lbl_8007047C
    cmplwi r27, 0x0
    beq lbl_80070464
    lwz r0, 0x0(r31)
    and. r0, r0, r27
    beq lbl_8007047C
lbl_80070464:
    lwz r0, 0x0(r31)
    and. r0, r0, r28
    bne lbl_8007047C
    mr r3, r31
    bl DeleteObj
    addi r29, r29, 0x1
lbl_8007047C:
    mr r3, r30
lbl_80070480:
    lwz r31, 0x0(r3)
    cmplwi r31, 0x1
    bne lbl_80070438
    mr r3, r29
lbl_80070490:
    lmw r26, 0x8(r1)
    lwz r0, 0x24(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}
#else
int DeleteNameObj(char* path, u32 with, u32 without) {
    ObjLink* link;
    ObjLink* next;
    ObjEntry* e;
    int n = 0;

    if (lbl_80229008.free == 0) {
        return 0;
    }
    for (link = DPP(ObjLink, lbl_80229008.list.next); GA_RAW(e = GP_RAW(ObjEntry, link->owner)) != GA_RAW(OBJ_END); link = next) {
        next = DPP(ObjLink, link->next);
        if (AreSameFile(e->name, path) == 0 && (with == 0 || (e->flags & with)) && !(e->flags & without)) {
            DeleteObj(e);
            n++;
        }
    }
    return n;
}
#endif

/* borra las entradas que tengan cargado ese recurso (tipos en `types`: mot/ptl/txg/seq) */
#if defined(__MWERKS__)
/* NONMATCHING en C (T5.17): política de velocidad. El DOL usa el asm original; el port, el C. */
asm int fn_800704A4(void* res, u32 types) {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    lis r5, lbl_80229008@ha
    stw r0, 0x34(r1)
    stmw r24, 0x10(r1)
    mr r24, r3
    addi r3, r5, lbl_80229008@l
    li r25, 0x0
    lwz r0, 0x8(r3)
    cmplwi r0, 0x0
    bne lbl_800704D8
    li r3, 0x0
    b lbl_80070588
lbl_800704D8:
    lwz r5, 0x14(r3)
    rlwinm r31, r4, 0, 30, 30
    rlwinm r30, r4, 0, 29, 29
    rlwinm r29, r4, 0, 28, 28
    rlwinm r28, r4, 0, 27, 27
    b lbl_80070578
lbl_800704F0:
    cmplwi r31, 0x0
    lwz r26, 0x8(r5)
    mr r27, r3
    beq lbl_80070514
    lwz r0, 0x30(r3)
    cmplw r0, r24
    bne lbl_80070514
    bl DeleteObj
    addi r25, r25, 0x1
lbl_80070514:
    cmplwi r30, 0x0
    beq lbl_80070534
    lwz r0, 0x34(r27)
    cmplw r0, r24
    bne lbl_80070534
    mr r3, r27
    bl DeleteObj
    addi r25, r25, 0x1
lbl_80070534:
    cmplwi r29, 0x0
    beq lbl_80070554
    lwz r0, 0x38(r27)
    cmplw r0, r24
    bne lbl_80070554
    mr r3, r27
    bl DeleteObj
    addi r25, r25, 0x1
lbl_80070554:
    cmplwi r28, 0x0
    beq lbl_80070574
    lwz r0, 0x3c(r27)
    cmplw r0, r24
    bne lbl_80070574
    mr r3, r27
    bl DeleteObj
    addi r25, r25, 0x1
lbl_80070574:
    mr r5, r26
lbl_80070578:
    lwz r3, 0x0(r5)
    cmplwi r3, 0x1
    bne lbl_800704F0
    mr r3, r25
lbl_80070588:
    lmw r24, 0x10(r1)
    lwz r0, 0x34(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}
#else
int fn_800704A4(void* res, u32 types) {
    ObjLink* link;
    ObjLink* next;
    ObjEntry* e;
    int n = 0;

    if (lbl_80229008.free == 0) {
        return 0;
    }
    for (link = DPP(ObjLink, lbl_80229008.list.next); GA_RAW(e = GP_RAW(ObjEntry, link->owner)) != GA_RAW(OBJ_END); link = next) {
        next = DPP(ObjLink, link->next);
        if ((types & OBJ_MOT) && GA_RAW(e->mot) == GA_RAW(res)) {
            DeleteObj(e);
            n++;
        }
        if ((types & OBJ_PTL) && GA_RAW(e->ptl) == GA_RAW(res)) {
            DeleteObj(e);
            n++;
        }
        if ((types & OBJ_TXG) && GA_RAW(e->txg) == GA_RAW(res)) {
            DeleteObj(e);
            n++;
        }
        if ((types & OBJ_SEQ) && GA_RAW(e->seq) == GA_RAW(res)) {
            DeleteObj(e);
            n++;
        }
    }
    return n;
}
#endif
