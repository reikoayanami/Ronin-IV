/* RKO (26/09/26 19:46) — T5.5: game/slib_pack.c (0x8000F750-0x8001030C, G4NJDA). FPK: paquetes de ficheros.
 * Hasta lbl_80277000 paquetes abiertos en pila (FPACK_Open/OpenHead … FPACK_Close). Cada fichero va comprimido con
 * LZS (el nombre del DOL, LZS_Encode, es engañoso: descomprime). FPACK_Search recorre los paquetes abiertos y deja en
 * lbl_80277008 el del último acierto (FPACK_Load lo usa para saber si los datos están en RAM o hay que leerlos).
 * Los modos de carga (flags & 0xF) dicen quién da la memoria de la cabecera: 0 y 2 SLIB_OSAlloc, 1, 3 y 4 el pool
 * lbl_80222BA8; 2-4 vía FTSK (en segundo plano: -1 = aún no). C++ en el DOL. */
#include "game/sdk.h"
#include "game/slib.h"

#define PACKS GVP(FpkPack, lbl_8027700C)
#define CUR GVP(FpkPack, lbl_80277008)

static int strcmp_15(char* name, char* path);
static void strcpy_127(char* dst, char* path);

/* Bits de control de 16 en 16, del más alto al más bajo; el 0x80 de relleno marca cuándo recargar.
 *   1           → literal
 *   0 0 b b XX  → copia corta: 2-5 bytes desde -256..-1
 *   0 1 XXXX    → copia larga: 13 bits de distancia (-8192..-1) y 3 de longitud (0: la da un byte más; 0 = fin) */
#define LZS_BIT(bit)                          \
    if (bits == 0x8000) {                     \
        bits = (u16)((*src++ << 8) | 0x80);   \
    }                                         \
    bit = bits & 0x8000;                      \
    bits <<= 1;

#if defined(__MWERKS__)
/* NONMATCHING en C (T5.5): el C de abajo da el mismo código salvo 4 palabras: MWCC pone el desplazamiento de la copia
 * en r0 y el original en r9 (fusionado con `ref`); ni el orden de declaraciones (720 permutaciones) ni ~20 formas de la
 * expresión lo cambian. El DOL usa el asm original; el port, el C. */
asm unsigned int LZS_Encode(unsigned char* dst, unsigned char* src, unsigned int csize, unsigned int size) {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r6
    cmplw r5, r31
    mr r5, r3
    bne lbl_8000F780
    mr r5, r31
    bl memcpy
    mr r3, r31
    b lbl_8000F944
lbl_8000F780:
    lis r6, 0x1
    addi r8, r6, -0x8000
lbl_8000F788:
    clrlwi r0, r8, 16
    cmplwi r0, 0x8000
    bne lbl_8000F7A8
    lbz r0, 0x0(r4)
    addi r4, r4, 0x1
    rlwinm r0, r0, 8, 16, 23
    ori r0, r0, 0x80
    clrlwi r8, r0, 16
lbl_8000F7A8:
    rlwinm. r0, r8, 0, 16, 16
    rlwinm r8, r8, 1, 16, 30
    beq lbl_8000F7C8
    lbz r0, 0x0(r4)
    addi r4, r4, 0x1
    stb r0, 0x0(r5)
    addi r5, r5, 0x1
    b lbl_8000F788
lbl_8000F7C8:
    cmplwi r8, 0x8000
    bne lbl_8000F7E4
    lbz r0, 0x0(r4)
    addi r4, r4, 0x1
    rlwinm r0, r0, 8, 16, 23
    ori r0, r0, 0x80
    clrlwi r8, r0, 16
lbl_8000F7E4:
    rlwinm. r0, r8, 0, 16, 16
    rlwinm r8, r8, 1, 16, 30
    bne lbl_8000F864
    cmplwi r8, 0x8000
    li r7, 0x0
    bne lbl_8000F810
    lbz r0, 0x0(r4)
    addi r4, r4, 0x1
    rlwinm r0, r0, 8, 16, 23
    ori r0, r0, 0x80
    clrlwi r8, r0, 16
lbl_8000F810:
    rlwinm. r0, r8, 0, 16, 16
    rlwinm r8, r8, 1, 16, 30
    beq lbl_8000F820
    li r7, 0x2
lbl_8000F820:
    cmplwi r8, 0x8000
    bne lbl_8000F83C
    lbz r0, 0x0(r4)
    addi r4, r4, 0x1
    rlwinm r0, r0, 8, 16, 23
    ori r0, r0, 0x80
    clrlwi r8, r0, 16
lbl_8000F83C:
    rlwinm. r0, r8, 0, 16, 16
    rlwinm r8, r8, 1, 16, 30
    beq lbl_8000F84C
    addi r7, r7, 0x1
lbl_8000F84C:
    lbz r6, 0x0(r4)
    addi r7, r7, 0x1
    addi r4, r4, 0x1
    subi r9, r6, 0x100
    add r9, r5, r9
    b lbl_8000F8A4
lbl_8000F864:
    lbz r6, 0x1(r4)
    lbz r0, 0x0(r4)
    addi r4, r4, 0x2
    clrlwi. r7, r6, 29
    rlwimi r6, r0, 8, 16, 23
    srawi r6, r6, 3
    subi r9, r6, 0x2000
    add r9, r5, r9
    bne lbl_8000F8A0
    lbz r0, 0x0(r4)
    addi r4, r4, 0x1
    cmpwi r0, 0x0
    mr r7, r0
    beq lbl_8000F92C
    b lbl_8000F8A4
lbl_8000F8A0:
    addi r7, r7, 0x1
lbl_8000F8A4:
    addic. r7, r7, 0x1
    mr r6, r7
    ble lbl_8000F788
    srwi. r0, r7, 3
    mtctr r0
    beq lbl_8000F910
lbl_8000F8BC:
    lbz r0, 0x0(r9)
    stb r0, 0x0(r5)
    lbz r0, 0x1(r9)
    stb r0, 0x1(r5)
    lbz r0, 0x2(r9)
    stb r0, 0x2(r5)
    lbz r0, 0x3(r9)
    stb r0, 0x3(r5)
    lbz r0, 0x4(r9)
    stb r0, 0x4(r5)
    lbz r0, 0x5(r9)
    stb r0, 0x5(r5)
    lbz r0, 0x6(r9)
    stb r0, 0x6(r5)
    lbz r0, 0x7(r9)
    addi r9, r9, 0x8
    stb r0, 0x7(r5)
    addi r5, r5, 0x8
    bdnz lbl_8000F8BC
    andi. r6, r6, 0x7
    beq lbl_8000F788
lbl_8000F910:
    mtctr r6
lbl_8000F914:
    lbz r0, 0x0(r9)
    addi r9, r9, 0x1
    stb r0, 0x0(r5)
    addi r5, r5, 0x1
    bdnz lbl_8000F914
    b lbl_8000F788
lbl_8000F92C:
    add r0, r3, r31
    subf r3, r0, r5
    subf r0, r5, r0
    or r0, r3, r0
    srawi r0, r0, 31
    andc r3, r31, r0
lbl_8000F944:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}
#else
unsigned int LZS_Encode(unsigned char* dst, unsigned char* src, unsigned int csize, unsigned int size) {
    unsigned char* out;
    int len;
    u16 bits;
    unsigned char* ref;
    int bit;
    int ofs;

    out = dst;
    if (csize == size) {
        memcpy(out, src, size);
        return size;
    }
    bits = 0x8000;
    for (;;) {
        LZS_BIT(bit);
        if (bit) {
            *out++ = *src++;
            continue;
        }
        LZS_BIT(bit);
        if (!bit) {
            len = 0;
            LZS_BIT(bit);
            if (bit) {
                len = 2;
            }
            LZS_BIT(bit);
            if (bit) {
                len += 1;
            }
            len++;
            ofs = *src++ - 0x100;
            ref = out + ofs;
        } else {
            len = src[1] & 7;
            ofs = (((src[0] << 8) | src[1]) >> 3) - 0x2000;
            src += 2;
            ref = out + ofs;
            if (len == 0) {
                len = *src++;
                if (len == 0) {
                    break;
                }
            } else {
                len++;
            }
        }
        for (len++; len > 0; len--) {
            *out++ = *ref++;
        }
    }
    return (out != dst + size) ? 0 : size;
}
#endif

unsigned int FPACK_Load(char* path, void* buf) {
    FpkEntry* e;
    void* tmp;
    int pooled;
    unsigned int n;

    e = FPACK_Search(path);
    if (e == NULL) {
        return 0;
    }
    if (CUR->flags & FPACK_HEAD) {
        pooled = 0;
        tmp = SLIB_OSAlloc((e->csize + 0x3F) & ~0x1F);
        if (tmp == NULL) {
            pooled = 1;
            tmp = M_Alloc_Full(lbl_80222BA8, (e->csize + 0x3F) & ~0x1F);
            if (tmp == NULL) {
                GUEST_CRASH();
            }
        }
        F_LoadSize(CUR->path, tmp, e->offset & ~0x1F, (e->csize + 0x3F) & ~0x1F);
        n = LZS_Encode((unsigned char*)buf, (unsigned char*)tmp + (e->offset & 0x1F), e->csize, e->size);
        DCFlushRange(buf, OSRoundUp32B(n));
        if (pooled == 0) {
            SLIB_OSFree(tmp);
        } else {
            SLIB_M_Free(GADDR(lbl_80222BA8), tmp);
        }
        return (n + 0x1F) & ~0x1F;
    }
    n = LZS_Encode((unsigned char*)buf, DP(unsigned char, e->offset), e->csize, e->size);
    DCFlushRange(buf, OSRoundUp32B(n));
    return (n + 0x1F) & ~0x1F;
}

unsigned int FPACK_GetLength(char* path) {
    FpkEntry* e = FPACK_Search(path);

    if (e != NULL) {
        return (e->size + 0x1F) & ~0x1F;
    }
    return 0;
}

int FPACK_IsFile(char* path) {
    return (FPACK_Search(path) == NULL) ? 1 : 0;
}

FpkEntry* FPACK_Search(char* path) {
    int i;
    int j;
    FpkHeader* h;
    FpkEntry* e;

    for (i = 0; i < lbl_80277000.v; i++) {
        DP_SET(GV(lbl_80277008), &PACKS[i]);
        h = DP(FpkHeader, CUR->head);
        if (h != NULL) {
            for (j = 0; j < h->count; j++) {
                e = &DP(FpkEntry, h->entries)[j];
                if (strcmp_15(e->name, path) == 0 && e->offset != 0) {
                    return e;
                }
            }
        }
    }
    return NULL;
}

static int strcmp_15(char* name, char* path) {
    s32 len = strlen(path);

    if (len > 15) {
        path = &path[len - 15];
    }
    return strcmp(name, path);
}

EXTERN_C_BEGIN
void FPACK_Print(int verbose) {
    FpkHeader* h;
    int i;
    int j;

    if (verbose) {
        for (i = 0; i < lbl_80277000.v; i++) {
            h = DP(FpkHeader, PACKS[i].head);
            if (h != NULL) {
                for (j = 0; j < h->count; j++) {
                }
            }
        }
    }
}
EXTERN_C_END

int FPACK_Close(int n) {
    int i;

    if (n == 0) {
        return 0;
    }
    if (n < 0) {
        for (i = 0; i < lbl_80277000.v; i++) {
            _FPACK_Close(i);
        }
        lbl_80277004.v = 0;
        return 0;
    }
    if (lbl_80277004.v <= 0) {
        GUEST_CRASH();
    }
    lbl_80277004.v--;
    _FPACK_Close(n - 1);
    return 0;
}

int _FPACK_Close(int i) {
    if (PACKS[i].head != 0) {
        switch (PACKS[i].flags & 0xF) {
        case 0:
            SLIB_OSFree((void*)DP(FpkHeader, PACKS[i].head));
            break;
        case 1:
            SLIB_M_Free(GADDR(lbl_80222BA8), (void*)DP(FpkHeader, PACKS[i].head));
            break;
        case 2:
            SLIB_OSFree((void*)DP(FpkHeader, PACKS[i].head));
            break;
        case 3:
            SLIB_M_Free(GADDR(lbl_80222BA8), (void*)DP(FpkHeader, PACKS[i].head));
            break;
        case 4:
            SLIB_M_Free(GADDR(lbl_80222BA8), (void*)DP(FpkHeader, PACKS[i].head));
            break;
        }
    }
    PACKS[i].head = 0;
    PACKS[i].flags = 0;
    PACKS[i].path[0] = 0;
    return 0;
}

EXTERN_C_BEGIN
int FPACK_OpenHead(char* path, int mode) {
    char name[256];
    FpkHeader* h;
    FpkHeader* tmp;
    u32 size;

    strmfe(name, path, (char*)lbl_80277CF8);
    if (lbl_80277004.v + 1 > lbl_80277000.v) {
        GUEST_CRASH();
    }
    if (F_GetLength(path) == 0) {
        return 0;
    }
    tmp = (FpkHeader*)F_LoadMalloc(lbl_80222BA8, 0x20);
    F_LoadSize(name, (void*)tmp, 0, 0x20);
    size = ((tmp->count << 5) + 0x2F) & ~0x1F;
    SLIB_M_Free(GADDR(lbl_80222BA8), (void*)tmp);
    switch (mode & 0xF) {
    case 0:
        h = (FpkHeader*)SLIB_OSAlloc(size);
        break;
    case 1:
        h = (FpkHeader*)F_LoadMalloc(lbl_80222BA8, size);
        break;
    case 4:
        h = (FpkHeader*)M_Alloc_Full(lbl_80222BA8, size);
        break;
    default:
        GUEST_CRASH();
        break;
    }
    if (h == NULL) {
        GUEST_CRASH();
    }
    F_LoadSize(name, (void*)h, 0, size);
    h->entries += GADDR(h);
    PACKS[lbl_80277004.v].flags = mode | FPACK_HEAD;
    DP_SET(PACKS[lbl_80277004.v].head, h);
    strcpy_127(PACKS[lbl_80277004.v].path, path);
    return ++lbl_80277004.v;
}

int FPACK_Open(char* path, int mode) {
    char name[256];
    FpkHeader* h;
    int i;
    FpkEntry* e;

    strmfe(name, path, (char*)lbl_80277CF8);
    if (lbl_80277004.v + 1 > lbl_80277000.v) {
        GUEST_CRASH();
    }
    switch (mode & 0xF) {
    case 0:
        h = (FpkHeader*)fn_8000F348(name);
        break;
    case 1:
        h = (FpkHeader*)SLIB_LoadMallocFile(name);
        break;
    case 2:
        h = GP_RAW(FpkHeader, fn_80010FF8(name));
        if ((s32)GA_RAW(h) == -1) {
            return -1;
        }
        break;
    case 3:
        h = GP_RAW(FpkHeader, fn_80011128(name));
        if ((s32)GA_RAW(h) == -1) {
            return -1;
        }
        break;
    case 4:
        h = GP_RAW(FpkHeader, fn_80011090(name));
        if ((s32)GA_RAW(h) == -1) {
            return -1;
        }
        break;
    default:
        GUEST_CRASH();
        break;
    }
    if (h == NULL) {
        return 0;
    }
    h->entries += GADDR(h);
    for (i = 0; i < h->count; i++) {
        e = DP(FpkEntry, h->entries) + i; e->offset = e->offset + GADDR(h);
    }
    PACKS[lbl_80277004.v].flags = mode;
    DP_SET(PACKS[lbl_80277004.v].head, h);
    strcpy_127(PACKS[lbl_80277004.v].path, path);
    return ++lbl_80277004.v;
}
EXTERN_C_END

void strmfe(char* dst, char* src, char* ext) {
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

EXTERN_C_BEGIN
void FPACK_Init(int max) {
    int i;

    if (max == 0) {
        lbl_80277000.v = 0;
        lbl_80277004.v = 0;
        GV(lbl_8027700C) = 0;
        return;
    }
    lbl_80277000.v = max;
    lbl_80277004.v = 0;
    DP_SET(GV(lbl_8027700C), (FpkPack*)F_LoadMalloc(lbl_80222BA8, max * 0x88));
    for (i = 0; i < lbl_80277000.v; i++) {
        PACKS[i].flags = 0;
        PACKS[i].head = 0;
        PACKS[i].path[0] = 0;
    }
}
EXTERN_C_END

static void strcpy_127(char* dst, char* path) {
    s32 len = strlen(path);

    if (len > 127) {
        path = &path[len - 127];
    }
    strcpy(dst, path);
}
