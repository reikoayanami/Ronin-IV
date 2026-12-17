/* RKO (26/09/26 21:16) — T5.11: HSD (sysdolphin) initialize.c (0x801C1394-0x801C1EEC, G4NJDA). Arranque de HSD:
 * reparto de memoria (arena → XFB, FIFO de GX y heap de HSD), callbacks de memoria por defecto, luces por defecto,
 * render pass y parámetros de inicio. C en el DOL (sin mangling). Decomp propio: doldecomp/kar solo como referencia.
 * Las cadenas de los asertos y las constantes se referencian como datos del DOL (externos): la TU no aporta datos. */
#include "game/sdk.h"
#include "sysdolphin/initialize.h"

extern char lbl_8021A490[]; /* "initialize.c" */
extern char lbl_8021A4A0[]; /* "No memory space remains for XFB.\n" */
extern char lbl_8021A4C4[]; /* "no space remains for gx fifo.\n" */
extern char lbl_8021A4E4[]; /* "!iparam_memory_callbacks" */
extern char lbl_80276D78[5]; /* "addr" (.sdata) */

extern gu32 lbl_8024B198[3];                /* XFB */
extern HSD_MemReport lbl_8024B1A4;
extern HSD_VIData lbl_8024B1C0;
extern gs32 lbl_80276D60;                   /* heap de HSD (OSHeapHandle) */
extern GPTR(GXRenderModeObj) lbl_80276D64;  /* modo de vídeo (HSD_SetInitParameter 4) */
extern gs32 lbl_80276D68;                   /* formato Z con AA */
extern gu32 lbl_80276D6C;                   /* tamaño del FIFO */
extern GXColor lbl_80276D74;                /* color de la luz por defecto */
extern gu32 lbl_802779D0, lbl_802779D4;     /* heap de HSD: [inicio, fin) */
extern gu32 lbl_802779D8, lbl_802779DC;     /* zona pedida con HSD_SetInitParameter (si no, la arena) */
extern gu32 lbl_802779E0;                   /* FIFO de GX */
extern gs32 lbl_802779E4;                   /* formato de píxel */
extern gs32 lbl_802779E8;                   /* inicializado */
extern gs32 lbl_802779EC;                   /* tamaño pedido para el heap (0 = todo) */
extern gs32 lbl_802779F0;                   /* callbacks de memoria propios */
extern gs32 lbl_802779F8;                   /* invalidaciones pendientes (1 vtx, 2 tex) */
extern gu32 lbl_802779FC;                   /* render pass actual */
extern GXColor lbl_8027C560;                /* color de borrado */

typedef void* (*HSD_MemAllocCB)(u32 size);
typedef void (*HSD_MemFreeCB)(void* p);
typedef void (*HSD_MemClearCB)(void);
typedef u32 (*HSD_MemRemainCB)(void);
typedef int (*HSD_MemCheckOwnCB)(void* p);
typedef struct DISC_STRUCT HSD_MemCallbacks { /* 5 punteros de función (GFN) */
    DISC_PTR(void) alloc;
    DISC_PTR(void) free;
    DISC_PTR(void) clear;
    DISC_PTR(void) remain;
    DISC_PTR(void) check_own;
} HSD_MemCallbacks;

void HSD_VIInit(HSD_VIStatus* vi, u32 xfb0, u32 xfb1, u32 xfb2);
void HSD_IDSetup(void);
void HSD_ObjSetHeap(u32 size, void* start);
void _savegpr_26(void);
void _restgpr_26(void);
void _HSD_MemSetCallbacks(HSD_MemCallbacks* cb, u32 size);
void HSD_Panic(char* file, int line, char* msg);
void __assert(char* file, int line, char* expr);
void GXInitLightPos(GXLightObj* l, f32 x, f32 y, f32 z);
void GXInitLightDir(GXLightObj* l, f32 x, f32 y, f32 z);
void GXInitLightAttn(GXLightObj* l, f32 a0, f32 a1, f32 a2, f32 k0, f32 k1, f32 k2);
void GXInitLightColor(GXLightObj* l, GXColor c);
void GXLoadLightObjImm(GXLightObj* l, int id);
int HSD_Index2LightID(int i);
void HSD_StateInvalidate(int what);
void GXSetPixelFmt(int pix, int z);
void GXSetFieldMode(u8 field, u8 half);
void GXInvalidateVtxCache(void);
void GXInvalidateTexAll(void);
void HSD_ListInitAllocData(void);
void HSD_AObjInitAllocData(void);
void HSD_FObjInitAllocData(void);
void HSD_IDInitAllocData(void);
void HSD_VecInitAllocData(void);
void HSD_MtxInitAllocData(void);
void HSD_RObjInitAllocData(void);
void HSD_RenderInitAllocData(void);
void HSD_ShadowInitAllocData(void);
void HSD_ZListInitAllocData(void);
void* _HSD_MemAllocDefaultCB(u32 size);
void _HSD_MemFreeDefaultCB(void* p);
u32 _HSD_MemGetRemainDefaultCB(void);
void _HSD_MemClearDefaultCB(void);
int _HSD_MemCheckOwnDefaultCB(void* p);

void HSD_InitComponent(void) {
    HSD_VIStatus vi;

#if !defined(__MWERKS__)
    /* RKO (23/10/26 22:11) — T7.8 (R): solo en el port. vi es una local del host y HSD_VIInit la copia entera (relleno
     * incluido) en lbl_8024B1C0 (current, los 3 XFB y el EFB): el relleno pad41 llevaba basura de la pila del host
     * (0x750D81 en HEAD, 0 tras T7.8) y cambiaba el hash de SCON4_PAD_LOG sin que cambiara el juego. En la consola es
     * basura de su pila; aquí, 0. El DOL no cambia. */
    __builtin_memset(&vi, 0, sizeof vi);
#endif
    HSD_OSInit();
    vi.rmode = *GVP(GXRenderModeObj, lbl_80276D64);
    vi.black = 1;
    vi.vf = 1;
    vi.gamma = 0;
    vi.clear_clr = lbl_8027C560;
    vi.clear_z = 0xFFFFFF;
    vi.update_clr = 1;
    vi.update_alpha = 1;
    vi.update_z = 1;
    HSD_VIInit(&vi, lbl_8024B198[0].v, lbl_8024B198[1].v, lbl_8024B198[2].v);
    HSD_GXInit();
    HSD_DVDInit();
    HSD_IDSetup();
    VIWaitForRetrace();
    HSD_ObjInit();
    lbl_802779E8.v = 1;
}

void HSD_GXSetFifoObj(void* fifo) {
    lbl_802779E0.v = GADDR(fifo);
    lbl_8024B1A4.gxfifo = lbl_80276D6C.v;
}

void HSD_DVDInit(void) {
}

#if defined(__MWERKS__)
/* NONMATCHING en C (T5.11): solo asignación de registros (política: tope de 15 min). El DOL usa el asm original;
 * el port, el C. */
asm gu32* HSD_AllocateXFB(int n, GXRenderModeObj* rmode) {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    addi r11, r1, 0x20
    bl _savegpr_26
    cmplwi r4, 0x0
    mr r31, r3
    bne lbl_801C14E0
    li r3, 0x0
    b lbl_801C15D4
lbl_801C14E0:
    lhz r7, 0x4(r4)
    lis r3, lbl_8024B198@ha
    lis r5, lbl_8021A490@ha
    lhz r0, 0x8(r4)
    addi r7, r7, 0xf
    addi r28, r3, lbl_8024B198@l
    rlwinm r4, r7, 0, 16, 27
    lis r3, lbl_8021A4A0@ha
    mullw r0, r4, r0
    lis r6, lbl_8024B1A4@ha
    addi r29, r5, lbl_8021A490@l
    addi r4, r6, lbl_8024B1A4@l
    addi r30, r3, lbl_8021A4A0@l
    li r27, 0x0
    slwi r26, r0, 1
    mullw r0, r26, r31
    stw r0, 0x8(r4)
    b lbl_801C1558
lbl_801C1528:
    mr r3, r26
    li r4, 0x20
    bl OSAllocFromArenaLo
    cmplwi r3, 0x0
    stw r3, 0x0(r28)
    bne lbl_801C1550
    mr r3, r29
    mr r5, r30
    li r4, 0xf0
    bl HSD_Panic
lbl_801C1550:
    addi r28, r28, 0x4
    addi r27, r27, 0x1
lbl_801C1558:
    cmpw r27, r31
    blt lbl_801C1528
    lis r4, lbl_8024B198@ha
    cmpwi r31, 0x3
    slwi r5, r31, 2
    subfic r3, r31, 0x3
    addi r0, r4, lbl_8024B198@l
    li r4, 0x0
    add r5, r0, r5
    bge lbl_801C15CC
    srwi. r0, r3, 3
    mtctr r0
    beq lbl_801C15BC
lbl_801C158C:
    stw r4, 0x0(r5)
    stw r4, 0x4(r5)
    stw r4, 0x8(r5)
    stw r4, 0xc(r5)
    stw r4, 0x10(r5)
    stw r4, 0x14(r5)
    stw r4, 0x18(r5)
    stw r4, 0x1c(r5)
    addi r5, r5, 0x20
    bdnz lbl_801C158C
    andi. r3, r3, 0x7
    beq lbl_801C15CC
lbl_801C15BC:
    mtctr r3
lbl_801C15C0:
    stw r4, 0x0(r5)
    addi r5, r5, 0x4
    bdnz lbl_801C15C0
lbl_801C15CC:
    lis r3, lbl_8024B198@ha
    addi r3, r3, lbl_8024B198@l
lbl_801C15D4:
    addi r11, r1, 0x20
    bl _restgpr_26
    lwz r0, 0x24(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}
#else
gu32* HSD_AllocateXFB(int n, GXRenderModeObj* rmode) {
    u32 size;
    int i;

    if (rmode == NULL) {
        return NULL;
    }
    size = ((rmode->fbWidth + 15) & 0xFFF0) * rmode->xfbHeight * 2;
    lbl_8024B1A4.xfb = size * n;
    for (i = 0; i < n; i++) {
        if ((lbl_8024B198[i].v = GADDR(OSAllocFromArenaLo(size, 32))) == 0) {
            HSD_Panic(lbl_8021A490, 0xF0, lbl_8021A4A0);
        }
    }
    for (; i < 3; i++) {
        lbl_8024B198[i].v = 0;
    }
    return lbl_8024B198;
}
#endif

void* HSD_AllocateFIFO(u32 size) {
    void* fifo = OSAllocFromArenaLo(size, 32);

    if (fifo == NULL) {
        HSD_Panic(lbl_8021A490, 0x103, lbl_8021A4C4);
    }
    return fifo;
}

void HSD_GXInit(void) {
    GXLightObj light;
    int i;

    GXInitLightPos(&light, 1.0f, 0.0f, 0.0f);
    GXInitLightDir(&light, 1.0f, 0.0f, 0.0f);
    GXInitLightAttn(&light, 1.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f);
    GXInitLightColor(&light, lbl_80276D74);
    i = 0;
    do {
        GXLoadLightObjImm(&light, HSD_Index2LightID(i));
        i++;
    } while (i < 8);
    HSD_StateInvalidate(-1);
}

#if defined(__MWERKS__)
/* NONMATCHING en C (T5.11): solo asignación de registros (política: tope de 15 min). El DOL usa el asm original;
 * el port, el C. */
asm void HSD_OSInit(void) {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    stw r0, 0x34(r1)
    stw r31, 0x2c(r1)
    bl OSGetArenaLo
    bl OSGetArenaHi
    bl OSGetPhysicalMemSize
    lis r4, lbl_8024B1A4@ha
    stw r3, lbl_8024B1A4@l(r4)
    bl OSGetArenaLo
    mr r31, r3
    bl OSGetArenaHi
    lis r4, lbl_8024B1A4@ha
    lwz r0, lbl_802779F0(r13)
    addi r6, r4, lbl_8024B1A4@l
    lwz r5, 0x0(r6)
    cmpwi r0, 0x0
    lwz r4, 0x8(r6)
    subf r3, r3, r5
    lwz r0, 0xc(r6)
    add r3, r3, r31
    subf r3, r4, r3
    subf r0, r0, r3
    stw r0, 0x4(r6)
    bne lbl_801C1878
    lis r7, _HSD_MemAllocDefaultCB@ha
    lis r6, _HSD_MemFreeDefaultCB@ha
    lis r5, _HSD_MemGetRemainDefaultCB@ha
    lis r4, _HSD_MemClearDefaultCB@ha
    lis r3, _HSD_MemCheckOwnDefaultCB@ha
    addi r8, r7, _HSD_MemAllocDefaultCB@l
    addi r7, r6, _HSD_MemFreeDefaultCB@l
    addi r6, r5, _HSD_MemGetRemainDefaultCB@l
    addi r5, r4, _HSD_MemClearDefaultCB@l
    addi r0, r3, _HSD_MemCheckOwnDefaultCB@l
    stw r8, 0x8(r1)
    addi r3, r1, 0x8
    li r4, 0x14
    stw r7, 0xc(r1)
    stw r6, 0x14(r1)
    stw r5, 0x10(r1)
    stw r0, 0x18(r1)
    bl _HSD_MemSetCallbacks
    lwz r3, lbl_802779D8(r13)
    cmplwi r3, 0x0
    beq lbl_801C17F0
    lwz r4, lbl_802779DC(r13)
    cmplwi r4, 0x0
    beq lbl_801C17F0
    li r0, 0x0
    stw r3, lbl_802779D0(r13)
    stw r4, lbl_802779D4(r13)
    stw r0, lbl_802779D8(r13)
    stw r0, lbl_802779DC(r13)
    bl OSCreateHeap
    stw r3, lbl_80276D60(r13)
    bl OSSetCurrentHeap
    lwz r6, lbl_802779D0(r13)
    lis r3, lbl_8024B1A4@ha
    lwz r0, lbl_802779D4(r13)
    addi r5, r3, lbl_8024B1A4@l
    li r4, 0x0
    subf r3, r6, r0
    stw r3, 0x10(r5)
    bl HSD_ObjSetHeap
    b lbl_801C1878
lbl_801C17F0:
    bl OSGetArenaLo
    addi r0, r3, 0x1f
    clrrwi r31, r0, 5
    bl OSGetArenaHi
    lwz r0, lbl_802779EC(r13)
    stw r31, lbl_802779D0(r13)
    cmpwi r0, 0x0
    ble lbl_801C1834
    add r0, r31, r0
    cmplw r0, r3
    stw r0, lbl_802779D4(r13)
    ble lbl_801C1824
    stw r3, lbl_802779D4(r13)
lbl_801C1824:
    lwz r0, lbl_802779D4(r13)
    clrrwi r0, r0, 5
    stw r0, lbl_802779D4(r13)
    b lbl_801C183C
lbl_801C1834:
    clrrwi r0, r3, 5
    stw r0, lbl_802779D4(r13)
lbl_801C183C:
    lwz r3, lbl_802779D0(r13)
    lwz r4, lbl_802779D4(r13)
    bl OSCreateHeap
    stw r3, lbl_80276D60(r13)
    bl OSSetCurrentHeap
    lwz r6, lbl_802779D0(r13)
    lis r3, lbl_8024B1A4@ha
    lwz r0, lbl_802779D4(r13)
    addi r5, r3, lbl_8024B1A4@l
    li r4, 0x0
    subf r3, r6, r0
    stw r3, 0x10(r5)
    bl HSD_ObjSetHeap
    lwz r3, lbl_802779D4(r13)
    bl OSSetArenaLo
lbl_801C1878:
    lwz r0, 0x34(r1)
    lwz r31, 0x2c(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}
#else
void HSD_OSInit(void) {
    HSD_MemCallbacks cb;
    u32 lo;
    u32 hi;

    OSGetArenaLo();
    OSGetArenaHi();
    lbl_8024B1A4.total = OSGetPhysicalMemSize();
    lo = GADDR(OSGetArenaLo());
    hi = GADDR(OSGetArenaHi());
    lbl_8024B1A4.system = lbl_8024B1A4.total - hi + lo - lbl_8024B1A4.xfb - lbl_8024B1A4.gxfifo;
    if (lbl_802779F0.v != 0) {
        return;
    }
    cb.alloc = GFN(_HSD_MemAllocDefaultCB);
    cb.free = GFN(_HSD_MemFreeDefaultCB);
    cb.remain = GFN(_HSD_MemGetRemainDefaultCB);
    cb.clear = GFN(_HSD_MemClearDefaultCB);
    cb.check_own = GFN(_HSD_MemCheckOwnDefaultCB);
    _HSD_MemSetCallbacks(&cb, sizeof(cb));
    if (lbl_802779D8.v != 0 && lbl_802779DC.v != 0) {
        lbl_802779D0.v = lbl_802779D8.v;
        lbl_802779D4.v = lbl_802779DC.v;
        lbl_802779D8.v = 0;
        lbl_802779DC.v = 0;
        OSSetCurrentHeap(lbl_80276D60.v = OSCreateHeap(DP(void, lbl_802779D0.v), DP(void, lbl_802779D4.v)));
        HSD_ObjSetHeap(lbl_8024B1A4.heap = lbl_802779D4.v - lbl_802779D0.v, NULL);
        return;
    }
    lo = (GADDR(OSGetArenaLo()) + 0x1F) & ~0x1F;
    hi = GADDR(OSGetArenaHi());
    lbl_802779D0.v = lo;
    if (lbl_802779EC.v > 0) {
        lbl_802779D4.v = lo + lbl_802779EC.v;
        if (lbl_802779D4.v > hi) {
            lbl_802779D4.v = hi;
        }
        lbl_802779D4.v &= ~0x1F;
    } else {
        lbl_802779D4.v = hi & ~0x1F;
    }
    OSSetCurrentHeap(lbl_80276D60.v = OSCreateHeap(DP(void, lbl_802779D0.v), DP(void, lbl_802779D4.v)));
    HSD_ObjSetHeap(lbl_8024B1A4.heap = lbl_802779D4.v - lbl_802779D0.v, NULL);
    OSSetArenaLo(DP(void, lbl_802779D4.v));
}
#endif

void* _HSD_MemAllocDefaultCB(u32 size) {
    void* p;

    if (size == 0) {
        return NULL;
    }
    p = OSAllocFromHeap(HSD_GetHeap(), size);
    if (p == NULL) {
        __assert(lbl_8021A490, 0x179, lbl_80276D78);
    }
    return p;
}

void _HSD_MemFreeDefaultCB(void* p) {
    OSFreeToHeap(HSD_GetHeap(), p);
}

u32 _HSD_MemGetRemainDefaultCB(void) {
    return OSCheckHeap(HSD_GetHeap());
}

void _HSD_MemClearDefaultCB(void) {
    OSDestroyHeap(lbl_80276D60.v);
    if (lbl_802779D8.v != 0 && lbl_802779DC.v != 0) {
        lbl_802779D0.v = lbl_802779D8.v;
        lbl_802779D4.v = lbl_802779DC.v;
        lbl_802779D8.v = 0;
        lbl_802779DC.v = 0;
    }
    OSSetCurrentHeap(lbl_80276D60.v = OSCreateHeap(DP(void, lbl_802779D0.v), DP(void, lbl_802779D4.v)));
}

int _HSD_MemCheckOwnDefaultCB(void* p) {
    int own = 0;

    if (lbl_802779D0.v <= GADDR(p) && GADDR(p) < lbl_802779D4.v) {
        own = 1;
    }
    return own;
}

int HSD_GetHeap(void) {
    if (lbl_802779F0.v != 0) {
        __assert(lbl_8021A490, 0x1B5, lbl_8021A4E4);
    }
    return lbl_80276D60.v;
}

void* HSD_GetCurrentRenderPass(void) {
    return (void*)&lbl_8024B1A4;
}

u32 HSD_SetCurrentRenderPass(void) {
    return lbl_802779FC.v;
}

void HSD_StartRender(u32 pass) {
    HSD_VIData* vi = &lbl_8024B1C0;

    lbl_802779FC.v = pass;
    if (vi->current.vis.rmode.aa != 0) {
        GXSetPixelFmt(2, lbl_80276D68.v);
    } else {
        GXSetPixelFmt(lbl_802779E4.v, 0);
    }
    GXSetFieldMode(vi->current.vis.rmode.field_rendering,
                   vi->current.vis.rmode.xfbHeight < vi->current.vis.rmode.viHeight);
    if (lbl_802779F8.v != 0) {
        if (lbl_802779F8.v & 1) {
            GXInvalidateVtxCache();
        }
        if (lbl_802779F8.v & 2) {
            GXInvalidateTexAll();
        }
        lbl_802779F8.v = 0;
    }
}

void HSD_EndRender(void) {
}

void _HSD_NeedCacheInvalidate(u32 flags) {
    lbl_802779F8.v |= flags;
}

void HSD_ObjInit(void) {
    HSD_ListInitAllocData();
    HSD_AObjInitAllocData();
    HSD_FObjInitAllocData();
    HSD_IDInitAllocData();
    HSD_VecInitAllocData();
    HSD_MtxInitAllocData();
    HSD_RObjInitAllocData();
    HSD_RenderInitAllocData();
    HSD_ShadowInitAllocData();
    HSD_ZListInitAllocData();
}

extern char lbl_80205900[]; /* tabla de HSD_ObjDumpStat: {GetAllocData, nombre} */
extern char lbl_8021A548[]; /* "objalloc.h" */
extern char lbl_8021A554[]; /* "objalloc: %s\tusing %d\tfreed %d\tpeak %d\n" */
extern char lbl_80276DDC[5]; /* "data" (.sdata) */

#if defined(__MWERKS__)
/* NONMATCHING en C (T5.11): solo depuración (OSReport de los pools de objetos) con una tabla de 0x70 B copiada a la
 * pila y los asertos inline de objalloc.h. El DOL usa el asm original; en el port no hace nada. */
void _savegpr_27(void); /* runtime (guardado de registros) */
void _restgpr_27(void);
asm void HSD_ObjDumpStat(void) {
    nofralloc
    stwu r1, -0x90(r1)
    mflr r0
    stw r0, 0x94(r1)
    addi r11, r1, 0x90
    bl _savegpr_27
    lis r3, lbl_80205900@ha
    li r0, 0xe
    addi r3, r3, lbl_80205900@l
    addi r5, r1, 0x4
    subi r4, r3, 0x4
    mtctr r0
lbl_801C1B4C:
    lwz r3, 0x4(r4)
    lwzu r0, 0x8(r4)
    stw r3, 0x4(r5)
    stwu r0, 0x8(r5)
    bdnz lbl_801C1B4C
    lis r3, lbl_8021A554@ha
    addi r27, r1, 0x8
    addi r31, r3, lbl_8021A554@l
    b lbl_801C1C10
lbl_801C1B70:
    lwz r12, 0x0(r27)
    mtctr r12
    bctrl
    mr. r30, r3
    bne lbl_801C1B98
    lis r3, lbl_8021A548@ha
    li r4, 0xed
    addi r3, r3, lbl_8021A548@l
    la r5, lbl_80276DDC(r13)
    bl __assert
lbl_801C1B98:
    lwz r12, 0x0(r27)
    lwz r29, 0x10(r30)
    mtctr r12
    bctrl
    mr. r30, r3
    bne lbl_801C1BC4
    lis r3, lbl_8021A548@ha
    li r4, 0xdd
    addi r3, r3, lbl_8021A548@l
    la r5, lbl_80276DDC(r13)
    bl __assert
lbl_801C1BC4:
    lwz r12, 0x0(r27)
    lwz r28, 0xc(r30)
    mtctr r12
    bctrl
    mr. r30, r3
    bne lbl_801C1BF0
    lis r3, lbl_8021A548@ha
    li r4, 0xcd
    addi r3, r3, lbl_8021A548@l
    la r5, lbl_80276DDC(r13)
    bl __assert
lbl_801C1BF0:
    lwz r4, 0x4(r27)
    mr r3, r31
    lwz r5, 0x8(r30)
    mr r6, r28
    mr r7, r29
    crclr 6
    bl OSReport
    addi r27, r27, 0x8
lbl_801C1C10:
    lwz r0, 0x4(r27)
    cmplwi r0, 0x0
    bne lbl_801C1B70
    addi r11, r1, 0x90
    bl _restgpr_27
    lwz r0, 0x94(r1)
    mtlr r0
    addi r1, r1, 0x90
    blr
}
#else
/* RKO (04/11/26 20:39) — T5.80 (R): C del port desde el asm (hasta T5.80, vacía: el único C de relleno del juego y HSD fuera de F8).
 * Volcado de depuración de los pools de objetos de HSD: copia a la pila la tabla {GetAllocData, nombre} de lbl_80205900 (14
 * entradas de 8 B en .rodata; la 14.ª es la marca de fin {0, 0}) y, hasta la primera entrada con nombre 0, llama TRES veces a
 * su GetAllocData (por puntero: GFNCALL), cada vez con el aserto de objalloc.h si devuelve NULL (líneas 0xED, 0xDD y 0xCD,
 * como los inline de peak, freed y using), y escribe con OSReport el nombre, using (+0x8), freed (+0xC) y peak (+0x10). Sin
 * marca de fin el asm seguiría leyendo su pila; aquí para en la 14.ª (la tabla del DOL la tiene). */
void HSD_ObjDumpStat(void) {
    u32 tab[0x1C];
    int i;

    for (i = 0; i < 0x1C; i++) tab[i] = ((gu32*)(void*)lbl_80205900)[i].v;
    for (i = 0; i < 14 && tab[i * 2 + 1] != 0; i++) {
        u8* d;
        s32 peak, freed;

        d = (u8*)GFNCALL(void* (*)(void), tab[i * 2])();
        if (d == NULL) __assert(lbl_8021A548, 0xED, lbl_80276DDC);
        peak = ((gs32*)(void*)(d + 0x10))->v;
        d = (u8*)GFNCALL(void* (*)(void), tab[i * 2])();
        if (d == NULL) __assert(lbl_8021A548, 0xDD, lbl_80276DDC);
        freed = ((gs32*)(void*)(d + 0xC))->v;
        d = (u8*)GFNCALL(void* (*)(void), tab[i * 2])();
        if (d == NULL) __assert(lbl_8021A548, 0xCD, lbl_80276DDC);
        OSReport(lbl_8021A554, DP(char, tab[i * 2 + 1]), ((gs32*)(void*)(d + 0x8))->v, freed, peak);
    }
}
#endif

#if defined(__MWERKS__)
/* NONMATCHING en C (T5.11): variádica (va_arg de MWCC → __va_arg) con tabla de salto. El DOL usa el asm original;
 * el port, el C de abajo (misma lógica). */
extern gs32 lbl_802779F4;
extern gu32 lbl_80276D70;
extern u8 jumptable_8021A688[]; /* tabla de salto del switch (datos del DOL) */
void* __va_arg(void* ap, int type);
asm int HSD_SetInitParameter(int param, ...) {
    nofralloc
    stwu r1, -0x90(r1)
    mflr r0
    stw r0, 0x94(r1)
    stw r31, 0x8c(r1)
    stw r30, 0x88(r1)
    bne cr1, lbl_801C1C6C
    stfd f1, 0x28(r1)
    stfd f2, 0x30(r1)
    stfd f3, 0x38(r1)
    stfd f4, 0x40(r1)
    stfd f5, 0x48(r1)
    stfd f6, 0x50(r1)
    stfd f7, 0x58(r1)
    stfd f8, 0x60(r1)
lbl_801C1C6C:
    lwz r0, lbl_802779E8(r13)
    lis r11, lbl_8021A490@ha
    stw r3, 0x8(r1)
    addi r31, r11, lbl_8021A490@l
    cmpwi r0, 0x0
    li r30, 0x0
    stw r4, 0xc(r1)
    stw r5, 0x10(r1)
    stw r6, 0x14(r1)
    stw r7, 0x18(r1)
    stw r8, 0x1c(r1)
    stw r9, 0x20(r1)
    stw r10, 0x24(r1)
    beq lbl_801C1CCC
    lwz r0, lbl_802779F4(r13)
    cmpwi r0, 0x0
    bne lbl_801C1CC4
    addi r3, r31, 0xec
    crclr 6
    bl OSReport
    li r0, 0x1
    stw r0, lbl_802779F4(r13)
lbl_801C1CC4:
    li r3, 0x0
    b lbl_801C1ED4
lbl_801C1CCC:
    addi r4, r1, 0x98
    addi r0, r1, 0x8
    lis r5, 0x100
    cmplwi r3, 0x7
    stw r5, 0x68(r1)
    addi r5, r1, 0x68
    stw r4, 0x6c(r1)
    stw r0, 0x70(r1)
    bgt lbl_801C1ED0
    lis r4, jumptable_8021A688@ha
    slwi r0, r3, 2
    addi r3, r4, jumptable_8021A688@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    mr r3, r5
    li r4, 0x1
    bl __va_arg
    lwz r0, 0x0(r3)
    cmplwi r0, 0x0
    beq lbl_801C1ED0
    stw r0, lbl_80276D6C(r13)
    li r30, 0x1
    b lbl_801C1ED0
    mr r3, r5
    li r4, 0x1
    bl __va_arg
    lwz r0, 0x0(r3)
    cmplwi r0, 0x0
    beq lbl_801C1ED0
    stw r0, lbl_80276D70(r13)
    li r30, 0x1
    b lbl_801C1ED0
    mr r3, r5
    li r4, 0x1
    bl __va_arg
    lwz r31, 0x0(r3)
    bl OSGetPhysicalMemSize
    cmplw r31, r3
    bge lbl_801C1ED0
    stw r31, lbl_802779EC(r13)
    li r30, 0x1
    b lbl_801C1ED0
    mr r3, r5
    li r4, 0x1
    bl __va_arg
    lwz r31, 0x0(r3)
    addi r3, r1, 0x68
    li r4, 0x1
    bl __va_arg
    lwz r0, 0x0(r3)
    li r30, 0x1
    stw r31, lbl_802779D8(r13)
    stw r0, lbl_802779DC(r13)
    b lbl_801C1ED0
    mr r3, r5
    li r4, 0x1
    bl __va_arg
    lwz r0, 0x0(r3)
    addi r3, r1, 0x68
    li r4, 0x1
    stw r0, 0x74(r1)
    bl __va_arg
    lwz r0, 0x0(r3)
    addi r3, r1, 0x68
    li r4, 0x1
    stw r0, 0x78(r1)
    bl __va_arg
    lwz r0, 0x0(r3)
    addi r3, r1, 0x68
    li r4, 0x1
    stw r0, 0x7c(r1)
    bl __va_arg
    lwz r0, 0x0(r3)
    addi r3, r1, 0x68
    li r4, 0x1
    stw r0, 0x80(r1)
    bl __va_arg
    lwz r0, 0x0(r3)
    addi r3, r1, 0x68
    li r4, 0x1
    stw r0, 0x84(r1)
    bl __va_arg
    lwz r0, 0x0(r3)
    cmplwi r0, 0x0
    beq lbl_801C1E40
    addi r3, r31, 0x128
    crclr 6
    bl OSReport
    addi r3, r31, 0x14c
    crclr 6
    bl OSReport
    b lbl_801C1ED0
lbl_801C1E40:
    addi r3, r1, 0x74
    li r4, 0x14
    bl _HSD_MemSetCallbacks
    li r0, 0x1
    li r30, 0x1
    stw r0, lbl_802779F0(r13)
    b lbl_801C1ED0
    mr r3, r5
    li r4, 0x1
    bl __va_arg
    lwz r0, 0x0(r3)
    cmplwi r0, 0x0
    beq lbl_801C1ED0
    stw r0, lbl_80276D64(r13)
    li r30, 0x1
    b lbl_801C1ED0
    addi r3, r31, 0x128
    crclr 6
    bl OSReport
    addi r3, r31, 0x188
    crclr 6
    bl OSReport
    addi r3, r1, 0x68
    li r4, 0x1
    bl __va_arg
    lwz r0, 0x0(r3)
    cmpwi r0, 0x0
    bne lbl_801C1ED0
    li r30, 0x1
    b lbl_801C1ED0
    addi r3, r31, 0x128
    crclr 6
    bl OSReport
    addi r3, r31, 0x1c0
    crclr 6
    bl OSReport
lbl_801C1ED0:
    mr r3, r30
lbl_801C1ED4:
    lwz r0, 0x94(r1)
    lwz r31, 0x8c(r1)
    lwz r30, 0x88(r1)
    mtlr r0
    addi r1, r1, 0x90
    blr
}
#else
#include <stdarg.h>
extern gs32 lbl_802779F4;   /* aviso de «ya inicializado» dado */
extern gu32 lbl_80276D70;   /* parámetro 1 (nº de XFB) */
int HSD_SetInitParameter(int param, ...) {
    va_list ap;
    int ok = 0;
    u32 v;

    if (lbl_802779E8.v != 0) {
        if (lbl_802779F4.v == 0) {
            OSReport(lbl_8021A490 + 0xEC);
            lbl_802779F4.v = 1;
        }
        return 0;
    }
    va_start(ap, param);
    switch (param) {
    case 0: /* tamaño del FIFO de GX */
        if ((v = va_arg(ap, u32)) != 0) lbl_80276D6C.v = v, ok = 1;
        break;
    case 1:
        if ((v = va_arg(ap, u32)) != 0) lbl_80276D70.v = v, ok = 1;
        break;
    case 2: /* obsoleto */
        OSReport(lbl_8021A490 + 0x128);
        OSReport(lbl_8021A490 + 0x188);
        if (va_arg(ap, u32) == 0) ok = 1;
        break;
    case 3: /* no soportado */
        OSReport(lbl_8021A490 + 0x128);
        OSReport(lbl_8021A490 + 0x1C0);
        break;
    case 4: /* modo de vídeo */
        /* RKO (07/11/26 12:34) — T7.12b (A): llega un puntero (m_sys.c: GXNtsc480IntDf), no un u32: en identidad y 64 bits los 32 bits de
         * abajo eran la dirección de consola; con base variable o en 32 bits, no. GADDR, con su aserto. */
        if ((v = GADDR(va_arg(ap, void*))) != 0) lbl_80276D64.v = v, ok = 1;
        break;
    case 5: /* tamaño del heap de HSD */
        v = va_arg(ap, u32);
        if (v < OSGetPhysicalMemSize()) lbl_802779EC.v = (s32)v, ok = 1;
        break;
    case 6: /* zona del heap */
        v = va_arg(ap, u32);
        lbl_802779DC.v = va_arg(ap, u32);
        lbl_802779D8.v = v;
        ok = 1;
        break;
    case 7: { /* callbacks de memoria propios */
        HSD_MemCallbacks cb;
        cb.alloc = va_arg(ap, u32);
        cb.free = va_arg(ap, u32);
        cb.clear = va_arg(ap, u32);
        cb.remain = va_arg(ap, u32);
        cb.check_own = va_arg(ap, u32);
        if (va_arg(ap, u32) != 0) {
            OSReport(lbl_8021A490 + 0x128);
            OSReport(lbl_8021A490 + 0x14C);
        } else {
            _HSD_MemSetCallbacks(&cb, sizeof(cb));
            lbl_802779F0.v = 1;
            ok = 1;
        }
        break;
    }
    }
    va_end(ap);
    return ok;
}
#endif
