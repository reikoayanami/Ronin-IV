/* RKO (26/09/26 20:49) — T5.9: game/m_sys.c (0x80011DC0-0x80012498, G4NJDA; nombre de TU propio: el mapa no la
 * nombra). Arranque de bajo nivel que llama main: heap del juego (init_heap), SO/VI/DVD, semilla del RNG, GX/HSD
 * (HSD_GX_Init), reset en caliente y ayudas de depuración (medidor de memoria por pasada de render, volcados).
 * Frontera con la TU anterior según tools/tu_heuristics.py (entre 0x80011CBC y 0x80011EEC). C++ en el DOL. */
#include "game/sdk.h"
#include "game/game.h"
#include "game/slib.h"

/* medidor de memoria de depuración (lbl_80222A98): 4 barras acumuladas en fracciones de 1 */
typedef struct DISC_STRUCT PerfBar {
    f32 pos;
    u32 color;          /* GXColor */
} PerfBar;
typedef struct DISC_STRUCT PerfMeter {
    DISC_PTR(void) bars;    /* 0x00 → &unk88 */
    s32 enabled;            /* 0x04 */
    u32 mb;                 /* 0x08 MiB (redondeado) */
    u32 color;              /* 0x0C */
    s32 unk10;              /* 0x10 */
    u8 unk14[0x74];
    s32 unk88;              /* 0x88 */
    s32 count;              /* 0x8C */
    PerfBar bar[4];         /* 0x90 */
    f32 end;                /* 0xB0 */
    u8 unkB4[0x5C];
} PerfMeter;
GMEM_ASSERT_SIZE(PerfMeter, 0x110);
typedef struct DISC_STRUCT RenderPass {
    u32 total;          /* 0x0 */
    u32 unk4;
    u32 unk8;
    u32 unkC;
    u32 unk10;
} RenderPass;

EXTERN_C_BEGIN
extern gu32 lbl_80277028;          /* zona del heap del juego en la arena (init_heap) */
extern gu32 lbl_80277030;          /* estado de get_random */
extern GPTR(gu32) lbl_80276F00;    /* → copia de la semilla */
extern PerfMeter lbl_80222A98;
extern gu32 lbl_80276920, lbl_80276924, lbl_80276928, lbl_8027692C; /* colores de las barras */
extern u8 lbl_802231A8[0x40];
#if defined(__MWERKS__) /* constantes que usa el asm de fn_80011EEC */
extern const gf64 lbl_80277D28, lbl_80277D40; /* 2^52 + 2^31, 2^52 (int → float) */
extern const gf32 lbl_80277D30, lbl_80277D34, lbl_80277D38; /* 1 MiB, 1.0, 1.0 */
#endif      /* parámetros de vídeo de HSD: +0x3C = XFB 0 */
extern u8 lbl_8024DB50[0x2C];      /* HSD_ObjAllocData */
void fn_801D94D8(void* p);
void fn_801D94EC(void* p);
void call_HSD_PadRumbleRemoveAll(void);
void Debug_PadPollRawQueueCount(void);
void _terminate(void);
void Debug_CheckHSDHeap(void);

void init_heap(u32 size) {
    lbl_80277028.v = GADDR(OSAllocFromArenaLo(size, 4));
    M_Init((MHeap*)lbl_80222BA8, DP(void, lbl_80277028.v), size);
}

void terminate(void) {
    _terminate();
}

void OS_VI_DVD_Init(void) {
    OSInit();
    VIInit();
    DVDInit();
}

#if !defined(__MWERKS__)
/* RKO (05/11/26 21:52) — T7.15 (A): gancho del port para la semilla forzada (SCON4_SEED, port/src/os/pad.c; tools/pad/ANCLAS.md §1):
 * NULL sin esa variable ni tabla anclada (el port no cambia); con ella, sustituye la semilla a la entrada, como el gancho
 * seed_random@seed del T-DOL fija r3. Llamada por puntero, como gos_pad_replay_hook (controller3.c): ppcdiff no la ve como
 * callee y en su arnés vale NULL. El DOL no la tiene. */
extern u32 (*gos_seed_hook)(u32);
#endif

void seed_random(u32 seed) {
#if !defined(__MWERKS__)
    if (gos_seed_hook) seed = gos_seed_hook(seed);
#endif
    if (seed == 0) {
        seed++;
    }
    lbl_80277030.v = seed;
    srand(seed);
    GVP(gu32, lbl_80276F00)->v = seed;
}

u32 get_random(void) {
    lbl_80277030.v = lbl_80277030.v * 0x41C64E6D + 0x3039;
    return (lbl_80277030.v >> 16) & 0x7FFF;
}

void Debug_CheckHSDHeap(void) {
    if (lbl_802233A8.unk0 > 1) {
        HSD_GetCurrentRenderPass();
        OSCheckHeap(HSD_GetHeap());
    }
}

#if defined(__MWERKS__)
/* NONMATCHING en C (T5.9): medidor de depuración; el original copia el color de la 1.ª barra por la pila y reparte distinto los float (probadas u32 y GXColor). El DOL usa el asm original; el port, el C. */
asm PerfMeter* fn_80011EEC(void) {
    nofralloc
    stwu r1, -0x60(r1)
    mflr r0
    lis r3, lbl_802233A8@ha
    stw r0, 0x64(r1)
    stw r31, 0x5c(r1)
    lha r0, lbl_802233A8@l(r3)
    cmpwi r0, 0x1
    bgt lbl_80011F14
    li r3, 0x0
    b lbl_8001212C
lbl_80011F14:
    bl HSD_GetCurrentRenderPass
    mr r31, r3
    bl HSD_GetHeap
    bl OSCheckHeap
    lwz r4, 0x0(r31)
    addis r4, r4, 0x10
    subi r0, r4, 0x1
    srwi. r0, r0, 20
    bne lbl_80011F40
    li r3, 0x0
    b lbl_8001212C
lbl_80011F40:
    lis r4, lbl_80222A98@ha
    lis r6, 0x4330
    addi r10, r4, lbl_80222A98@l
    lwz r9, lbl_80276920(r13)
    addi r4, r10, 0x88
    li r5, 0x1
    li r8, -0x1
    li r7, 0x2
    stw r5, 0x4(r10)
    xoris r5, r0, 0x8000
    lfd f4, lbl_80277D40(r2)
    stw r0, 0x8(r10)
    lfs f0, lbl_80277D30(r2)
    stw r9, 0xc(r10)
    lfd f2, lbl_80277D28(r2)
    stw r8, 0x10(r10)
    lfs f1, lbl_80277D34(r2)
    stw r4, 0x0(r10)
    stw r7, 0x8c(r10)
    lwz r7, 0x4(r31)
    stw r6, 0x10(r1)
    addis r7, r7, 0x8
    stw r7, 0x14(r1)
    lfd f3, 0x10(r1)
    stw r5, 0x1c(r1)
    fsubs f3, f3, f4
    stw r6, 0x18(r1)
    fdivs f3, f3, f0
    lfd f0, 0x18(r1)
    stw r9, 0x8(r1)
    fsubs f0, f0, f2
    fdivs f0, f3, f0
    fcmpo cr0, f0, f1
    ble lbl_80011FCC
    fmr f0, f1
lbl_80011FCC:
    lis r5, lbl_80222A98@ha
    lwz r7, 0x8(r1)
    addi r8, r5, lbl_80222A98@l
    lis r6, 0x4330
    stfs f0, 0x90(r8)
    xoris r5, r0, 0x8000
    lfd f5, lbl_80277D40(r2)
    stw r7, 0x94(r8)
    lfs f2, lbl_80277D30(r2)
    lwz r7, 0x8(r31)
    stw r6, 0x20(r1)
    lfd f3, lbl_80277D28(r2)
    stw r7, 0x24(r1)
    lfs f1, lbl_80277D34(r2)
    lfd f4, 0x20(r1)
    stw r5, 0x2c(r1)
    fsubs f4, f4, f5
    stw r6, 0x28(r1)
    fdivs f4, f4, f2
    lfd f2, 0x28(r1)
    fsubs f2, f2, f3
    fdivs f2, f4, f2
    fadds f0, f0, f2
    fcmpo cr0, f0, f1
    ble lbl_80012034
    fmr f0, f1
lbl_80012034:
    lis r5, lbl_80222A98@ha
    lwz r7, lbl_80276924(r13)
    addi r8, r5, lbl_80222A98@l
    lis r6, 0x4330
    stfs f0, 0x98(r8)
    xoris r5, r0, 0x8000
    lfd f5, lbl_80277D40(r2)
    stw r7, 0x9c(r8)
    lfs f2, lbl_80277D30(r2)
    lwz r7, 0xc(r31)
    stw r6, 0x30(r1)
    lfd f3, lbl_80277D28(r2)
    stw r7, 0x34(r1)
    lfs f1, lbl_80277D34(r2)
    lfd f4, 0x30(r1)
    stw r5, 0x3c(r1)
    fsubs f4, f4, f5
    stw r6, 0x38(r1)
    fdivs f4, f4, f2
    lfd f2, 0x38(r1)
    fsubs f2, f2, f3
    fdivs f2, f4, f2
    fadds f0, f0, f2
    fcmpo cr0, f0, f1
    ble lbl_8001209C
    fmr f0, f1
lbl_8001209C:
    lis r5, lbl_80222A98@ha
    lwz r6, lbl_80276928(r13)
    addi r7, r5, lbl_80222A98@l
    lis r5, 0x4330
    stfs f0, 0xa0(r7)
    xoris r0, r0, 0x8000
    lfd f5, lbl_80277D40(r2)
    stw r6, 0xa4(r7)
    lfs f2, lbl_80277D30(r2)
    lwz r6, 0x10(r31)
    stw r5, 0x40(r1)
    subf r3, r3, r6
    lfd f3, lbl_80277D28(r2)
    stw r3, 0x44(r1)
    lfs f1, lbl_80277D34(r2)
    lfd f4, 0x40(r1)
    stw r0, 0x4c(r1)
    fsubs f4, f4, f5
    stw r5, 0x48(r1)
    fdivs f4, f4, f2
    lfd f2, 0x48(r1)
    fsubs f2, f2, f3
    fdivs f2, f4, f2
    fadds f0, f0, f2
    fcmpo cr0, f0, f1
    ble lbl_80012108
    fmr f0, f1
lbl_80012108:
    lis r3, lbl_80222A98@ha
    lwz r5, lbl_8027692C(r13)
    addi r3, r3, lbl_80222A98@l
    lfs f1, lbl_80277D38(r2)
    li r0, 0x0
    stfs f0, 0xa8(r3)
    stw r5, 0xac(r3)
    stfs f1, 0xb0(r3)
    stw r0, 0x0(r4)
lbl_8001212C:
    lwz r0, 0x64(r1)
    lwz r31, 0x5c(r1)
    mtlr r0
    addi r1, r1, 0x60
    blr
}
#else
PerfMeter* fn_80011EEC(void) {
    RenderPass* rp;
    long free;
    u32 mb;
    f32 x;

    if (lbl_802233A8.unk0 <= 1) {
        return NULL;
    }
    rp = (RenderPass*)HSD_GetCurrentRenderPass();
    free = OSCheckHeap(HSD_GetHeap());
    mb = (rp->total + 0xFFFFF) >> 20;
    if (mb == 0) {
        return NULL;
    }
    lbl_80222A98.enabled = 1;
    lbl_80222A98.mb = mb;
    lbl_80222A98.color = lbl_80276920.v;
    lbl_80222A98.unk10 = -1;
    DP_SET(lbl_80222A98.bars, (u8*)&lbl_80222A98 + 0x88); /* &unk88 (campo big-endian: sin & directo en GCC) */
    lbl_80222A98.count = 2;
    x = (f32)(rp->unk4 + 0x80000) / 1048576.0f / (f32)(s32)mb;
    if (x > 1.0f) {
        x = 1.0f;
    }
    lbl_80222A98.bar[0].pos = x;
    lbl_80222A98.bar[0].color = lbl_80276920.v;
    x += (f32)rp->unk8 / 1048576.0f / (f32)(s32)mb;
    if (x > 1.0f) {
        x = 1.0f;
    }
    lbl_80222A98.bar[1].pos = x;
    lbl_80222A98.bar[1].color = lbl_80276924.v;
    x += (f32)rp->unkC / 1048576.0f / (f32)(s32)mb;
    if (x > 1.0f) {
        x = 1.0f;
    }
    lbl_80222A98.bar[2].pos = x;
    lbl_80222A98.bar[2].color = lbl_80276928.v;
    x += (f32)(rp->unk10 - free) / 1048576.0f / (f32)(s32)mb;
    if (x > 1.0f) {
        x = 1.0f;
    }
    lbl_80222A98.bar[3].pos = x;
    lbl_80222A98.bar[3].color = lbl_8027692C.v;
    lbl_80222A98.end = 1.0f;
    lbl_80222A98.unk88 = 0;
    return &lbl_80222A98;
}
#endif

#if defined(__MWERKS__)
/* NONMATCHING en C (T5.9): pasa un 0 a fn_800116D0, que en el resto del juego (y en esta TU, en _terminate) se llama sin argumentos: no cabe con un solo prototipo de C++. El DOL usa el asm original; el port, el C. */
asm void fn_80012140(int reset) {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r4, lbl_8022342C@ha
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    addi r31, r4, lbl_8022342C@l
    stw r30, 0x8(r1)
    mr r30, r3
    lwz r0, 0xc74(r31)
    rlwinm. r0, r0, 0, 27, 27
    beq lbl_80012200
    bl SLIB_FtskNum
    cmpwi r3, 0x0
    bne lbl_80012200
    lwz r0, 0xc74(r31)
    andi. r0, r0, 0x204
    bne lbl_80012200
    bl HSD_PadReset
    bl call_HSD_PadRumbleRemoveAll
    li r3, 0x0
    bl HSD_VISetUserPreRetraceCallback
    li r3, 0x0
    bl HSD_VISetUserPostRetraceCallback
    li r3, 0x1
    bl HSD_VISetBlack
    li r3, 0x0
    bl fn_800116D0
    li r3, 0x0
    bl fn_800116D0
    bl GXFlush
    cmpwi r30, 0x0
    beq lbl_800121EC
    ble lbl_800121D8
    li r3, 0x1
    li r4, 0x0
    li r5, 0x1
    bl OSResetSystem
    b lbl_800121FC
lbl_800121D8:
    li r3, 0x1
    li r4, 0x0
    li r5, 0x0
    bl OSResetSystem
    b lbl_800121FC
lbl_800121EC:
    li r3, 0x0
    li r4, 0x0
    li r5, 0x0
    bl OSResetSystem
lbl_800121FC:
    b lbl_800121FC
lbl_80012200:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}
#else
void fn_80012140(int reset) {
    if ((lbl_8022342C.flagsC74 & 0x10) && SLIB_FtskNum() == 0 && !(lbl_8022342C.flagsC74 & 0x204)) {
        HSD_PadReset();
        call_HSD_PadRumbleRemoveAll();
        HSD_VISetUserPreRetraceCallback(NULL);
        HSD_VISetUserPostRetraceCallback(NULL);
        HSD_VISetBlack(1);
        fn_800116D0(); /* el original le pasa un 0 que no usa */
        fn_800116D0();
        GXFlush();
        if (reset != 0) {
            if (reset > 0) {
                OSResetSystem(1, 0, 1);
            } else {
                OSResetSystem(1, 0, 0);
            }
        } else {
            OSResetSystem(0, 0, 0);
        }
        for (;;) {
        }
    }
}
#endif

void _terminate(void) {
    call_HSD_PadRumbleRemoveAll();
    HSD_VISetUserPreRetraceCallback(NULL);
    HSD_VISetUserPostRetraceCallback(NULL);
    HSD_Do_Nothing();
    HSD_VISetBlack(1);
    fn_800116D0();
    Debug_PadPollRawQueueCount();
    fn_800116D0();
    Debug_PadPollRawQueueCount();
    OSResetSystem(0, 1, 0);
    for (;;) {
    }
}

void CheckHotReset(void) {
    if ((s32)(OSGetResetCode() >> 31) == 1 && DVDCheckDisk() == 0) {
        OSResetSystem(1, 0, 0);
    }
}

void fn_800122B0(int level) {
    u32 a;
    u32 b;

    if (level == 0) {
        level = lbl_802233A8.unk0;
    }
    if (level != 0) {
        hsdDumpClassStat(0, 1, 1);
        HSD_ObjGetHeap(&a, &b);
        HSD_ObjDumpStat();
        Debug_CheckHSDHeap();
        if (level > 2) {
            HeapGetLastUnused((MHeap*)lbl_80222BA8);
        }
        DoNothing_IterLoadedFPK(0);
        FPACK_Print(0);
    }
    OSCheckHeap(HSD_GetHeap());
}

void HSD_GX_Init(void) {
    struct {
        u8 a;
        u8 b;
        u8 c;
        u8 d[5];
    } st;
    void* lo;
    void* hi;

    HSD_SetInitParameter(0, 0x80000);
    HSD_SetInitParameter(1, 2);
    HSD_SetInitParameter(4, GXNtsc480IntDf);
    lo = OSGetArenaLo();
    hi = OSGetArenaHi();
    OSSetArenaLo(OSInitAlloc(lo, hi, 1));
    ((gu32*)&lbl_802231A8[0x3C])->v = HSD_AllocateXFB(2, (struct GXRenderModeObj*)GXNtsc480IntDf)[0].v;
    HSD_GXSetFifoObj(GXInit(HSD_AllocateFIFO(0x80000), 0x80000));
    HSD_InitComponent();
    HSD_SetZSortMode(0, 0);
    fn_801D94D8(&st);
    st.a = 0x3F;
    st.c = 3;
    fn_801D94EC(&st);
    HSD_ObjAllocAddFree((struct HSD_ObjAllocData*)lbl_8024DB50, 0x226);
    HSD_ObjAllocAddFree(HSD_AObjGetAllocData(), 0x6A4);
    HSD_ObjAllocAddFree(HSD_FObjGetAllocData(), 0x1388);
    HSD_ObjAllocAddFree(HSD_IDGetAllocData(), 0x6A4);
    HSD_ObjAllocAddFree(HSD_SListGetAllocData(), 0x2710);
    HSD_ObjAllocAddFree(HSD_VecGetAllocData(), 0x7D0);
    HSD_ObjAllocAddFree(HSD_MtxGetAllocData(), 0xBB8);
    HSD_ObjAllocAddFree(HSD_RObjGetAllocData(), 0x12C);
    HSD_ObjAllocAddFree(HSD_RvalueObjGetAllocData(), 0xC8);
    HSD_ObjAllocAddFree(HSD_ShadowGetAllocData(), 0xA);
}
EXTERN_C_END
