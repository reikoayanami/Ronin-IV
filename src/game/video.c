/* RKO (26/09/26 21:49) — T5.14: HSD (sysdolphin) video.c (0x801C1EEC-0x801C2DB8, G4NJDA; en el mapa, "game/video.c").
 * Gestión de los XFB de HSD: 3 búferes con estado que avanzan en los callbacks de retrace de VI (antes: poner el XFB
 * listo en pantalla y reconfigurar VI; después: marcar el mostrado, pasar el siguiente a listo, o copiar el EFB en
 * modo de un solo XFB), copia EFB → XFB al terminar de dibujar (GXDrawDone) y estadística de frames por segundo.
 * C en el DOL. Decomp propio (doldecomp/kar solo como referencia). */
#include "game/sdk.h"
#include "sysdolphin/initialize.h"

extern HSD_VIData lbl_8024B1C0;
extern u8 lbl_8024B3C0[];          /* XFB de 4 líneas para la copia en dos mitades (modo 2) */
extern char lbl_80276DE8[8];       /* "video.c" (.sdata) */
extern char lbl_8021A6A8[];        /* aserto: "xfb != -1" y siguientes */
extern char lbl_8021A6B4[];
extern gs32 lbl_80277A00;          /* retraces en el periodo */
extern gs32 lbl_80277A04;          /* frames mostrados en el periodo */
#if defined(__MWERKS__) /* constantes que usa el asm de HSD_VICopyEFB2XFBPtr */
extern const gf32 lbl_8027C0A8; /* 1.0f */
extern const gf64 lbl_8027C0B0; /* 2^52 (u32 → float) */
#endif

typedef void (*HSD_VIRetraceCB)(u32 count);
typedef void (*HSD_VIDrawDoneCB)(int arg);

int OSDisableInterrupts(void);
int OSRestoreInterrupts(int level);
void VIInit(void);
void VISetNextFrameBuffer(void* fb);
void VIConfigure(GXRenderModeObj* rm);
void VISetBlack(int black);
void VIFlush(void);
u32 VIGetTvFormat(void);
void* VISetPreRetraceCallback(void (*cb)(u32));
void* VISetPostRetraceCallback(void (*cb)(u32));
void GXSetDrawDoneCallback(void (*cb)(void));
void GXDrawDone(void);
void GXWaitDrawDone(void);
void GXSetCopyFilter(u8 aa, u8 sample[12][2], u8 vf, u8 vfilter[7]);
void GXSetDispCopyGamma(int gamma);
void GXSetCopyClear(GXColor clr, u32 z);
void GXSetCopyClamp(int clamp);
void GXSetDispCopySrc(u16 l, u16 t, u16 w, u16 h);
void GXSetDispCopyDst(u16 w, u16 h);
u32 GXSetDispCopyYScale(f32 scale);
void GXCopyDisp(void* dst, int clear);
void GXPixModeSync(void);
void HSD_StateSetColorUpdate(int on);
void HSD_StateSetAlphaUpdate(int on);
void HSD_StateSetZMode(int enable, int func, int update);
void HSD_Panic(char* file, int line, char* msg);
void __assert(char* file, int line, char* expr);

/* índice del XFB con ese estado, o -1 (inline de la cabecera de HSD) */
static inline int HSD_VIGetXFBStatus(int status) {
    int i;

    for (i = 0; i < 3; i++) {
        if (lbl_8024B1C0.xfb[i].status == status) {
            return i;
        }
    }
    return -1;
}

void* HSD_VISetUserPreRetraceCallback(void* cb) {
    void* old = GP_RAW(void, lbl_8024B1C0.pre_cb);
    int e = OSDisableInterrupts();

    DP_SET_RAW(lbl_8024B1C0.pre_cb, cb);
    OSRestoreInterrupts(e);
    return old;
}

void* HSD_VISetUserPostRetraceCallback(void* cb) {
    void* old = GP_RAW(void, lbl_8024B1C0.post_cb);
    int e = OSDisableInterrupts();

    DP_SET_RAW(lbl_8024B1C0.post_cb, cb);
    OSRestoreInterrupts(e);
    return old;
}

#if defined(__MWERKS__)
/* NONMATCHING en C (T5.14): máquina de estados de los XFB con el inline de búsqueda de estado; política de velocidad.
 * El DOL usa el asm original; el port, el C. */
asm void HSD_VIPreRetraceCB(u32 count) {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r4, lbl_8024B1C0@ha
    li r6, 0x0
    stw r0, 0x14(r1)
    addi r4, r4, lbl_8024B1C0@l
    stw r31, 0xc(r1)
    mr r31, r3
    stw r30, 0x8(r1)
    li r30, 0x0
    lwz r0, 0x5c(r4)
    cmpwi r0, 0x6
    bne lbl_801C1FD0
    li r0, 0x0
    b lbl_801C2000
lbl_801C1FD0:
    addi r3, r4, 0x60
    lwz r0, 0xbc(r4)
    cmpwi r0, 0x6
    bne lbl_801C1FE8
    li r0, 0x1
    b lbl_801C2000
lbl_801C1FE8:
    lwz r0, 0xbc(r3)
    cmpwi r0, 0x6
    bne lbl_801C1FFC
    li r0, 0x2
    b lbl_801C2000
lbl_801C1FFC:
    li r0, -0x1
lbl_801C2000:
    cmpwi r0, -0x1
    beq lbl_801C2048
    mulli r4, r0, 0x60
    lis r3, lbl_8024B1C0@ha
    addi r0, r3, lbl_8024B1C0@l
    add r30, r0, r4
    lwz r3, 0x58(r30)
    bl VISetNextFrameBuffer
    lbz r0, 0xb4(r30)
    cmplwi r0, 0x0
    beq lbl_801C203C
    addi r3, r30, 0x60
    bl VIConfigure
    lwz r3, 0x9c(r30)
    bl VISetBlack
lbl_801C203C:
    li r6, 0x1
    li r30, 0x1
    b lbl_801C2178
lbl_801C2048:
    lis r3, lbl_8024B1C0@ha
    addi r3, r3, lbl_8024B1C0@l
    lwz r0, 0x1d4(r3)
    cmpwi r0, 0x1
    bne lbl_801C2178
    lwz r0, 0x178(r3)
    cmpwi r0, 0x1
    bne lbl_801C2178
    lwz r0, 0x5c(r4)
    cmpwi r0, 0x7
    bne lbl_801C207C
    li r0, 0x0
    b lbl_801C20AC
lbl_801C207C:
    addi r3, r4, 0x60
    lwz r0, 0xbc(r4)
    cmpwi r0, 0x7
    bne lbl_801C2094
    li r0, 0x1
    b lbl_801C20AC
lbl_801C2094:
    lwz r0, 0xbc(r3)
    cmpwi r0, 0x7
    bne lbl_801C20A8
    li r0, 0x2
    b lbl_801C20AC
lbl_801C20A8:
    li r0, -0x1
lbl_801C20AC:
    cmpwi r0, -0x1
    mr r30, r0
    bne lbl_801C2134
    lwz r0, 0x5c(r4)
    cmpwi r0, 0x2
    bne lbl_801C20CC
    li r30, 0x0
    b lbl_801C20FC
lbl_801C20CC:
    addi r3, r4, 0x60
    lwz r0, 0xbc(r4)
    cmpwi r0, 0x2
    bne lbl_801C20E4
    li r30, 0x1
    b lbl_801C20FC
lbl_801C20E4:
    lwz r0, 0xbc(r3)
    cmpwi r0, 0x2
    bne lbl_801C20F8
    li r30, 0x2
    b lbl_801C20FC
lbl_801C20F8:
    li r30, -0x1
lbl_801C20FC:
    cmpwi r30, -0x1
    bne lbl_801C2118
    lis r4, lbl_8021A6A8@ha
    la r3, lbl_80276DE8(r13)
    addi r5, r4, lbl_8021A6A8@l
    li r4, 0xfc
    bl __assert
lbl_801C2118:
    mulli r4, r30, 0x60
    lis r3, lbl_8024B1C0@ha
    addi r0, r3, lbl_8024B1C0@l
    add r3, r0, r4
    lwz r3, 0x58(r3)
    bl VISetNextFrameBuffer
    li r6, 0x1
lbl_801C2134:
    mulli r0, r30, 0x60
    lis r3, lbl_8024B1C0@ha
    li r5, 0x8
    addi r4, r3, lbl_8024B1C0@l
    add r3, r4, r0
    stw r5, 0x5c(r3)
    lbz r0, 0x1d0(r4)
    cmplwi r0, 0x0
    beq lbl_801C2174
    addi r3, r4, 0x17c
    bl VIConfigure
    lis r3, lbl_8024B1C0@ha
    addi r3, r3, lbl_8024B1C0@l
    lwz r3, 0x1b8(r3)
    bl VISetBlack
    li r6, 0x1
lbl_801C2174:
    li r30, 0x1
lbl_801C2178:
    cmpwi r6, 0x0
    beq lbl_801C2184
    bl VIFlush
lbl_801C2184:
    cmpwi r30, 0x0
    beq lbl_801C2198
    lwz r3, lbl_80277A04(r13)
    addi r0, r3, 0x1
    stw r0, lbl_80277A04(r13)
lbl_801C2198:
    lis r3, lbl_8024B1C0@ha
    lwz r5, lbl_80277A00(r13)
    addi r4, r3, lbl_8024B1C0@l
    lwz r0, 0x1ec(r4)
    addi r3, r5, 0x1
    stw r3, lbl_80277A00(r13)
    cmpw r3, r0
    blt lbl_801C21CC
    lwz r3, lbl_80277A04(r13)
    li r0, 0x0
    stw r0, lbl_80277A00(r13)
    stw r3, 0x1f0(r4)
    stw r0, lbl_80277A04(r13)
lbl_801C21CC:
    lis r3, lbl_8024B1C0@ha
    addi r3, r3, lbl_8024B1C0@l
    lwz r12, 0x1d8(r3)
    cmplwi r12, 0x0
    beq lbl_801C21EC
    mr r3, r31
    mtctr r12
    bctrl
lbl_801C21EC:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}
#else
void HSD_VIPreRetraceCB(u32 count) {
    int flush = 0;
    int shown = 0;
    int idx;

    idx = HSD_VIGetXFBStatus(6);
    if (idx != -1) {
        VISetNextFrameBuffer(DP(void, lbl_8024B1C0.xfb[idx].addr));
        if (lbl_8024B1C0.xfb[idx].vi.chg) {
            VIConfigure(&lbl_8024B1C0.xfb[idx].vi.vis.rmode);
            VISetBlack(lbl_8024B1C0.xfb[idx].vi.vis.black);
        }
        flush = 1;
        shown = 1;
    } else if (lbl_8024B1C0.nb_xfb == 1 && lbl_8024B1C0.efb.status == 1) {
        idx = HSD_VIGetXFBStatus(7);
        if (idx == -1) {
            idx = HSD_VIGetXFBStatus(2);
            if (idx == -1) {
                __assert(lbl_80276DE8, 0xFC, lbl_8021A6A8);
            }
            VISetNextFrameBuffer(DP(void, lbl_8024B1C0.xfb[idx].addr));
            flush = 1;
        }
        lbl_8024B1C0.xfb[idx].status = 8;
        if (lbl_8024B1C0.efb.vi.chg) {
            VIConfigure(&lbl_8024B1C0.efb.vi.vis.rmode);
            VISetBlack(lbl_8024B1C0.efb.vi.vis.black);
            flush = 1;
        }
        shown = 1;
    }
    if (flush) {
        VIFlush();
    }
    if (shown) {
        lbl_80277A04.v++;
    }
    if (++lbl_80277A00.v >= lbl_8024B1C0.fps_period) {
        lbl_80277A00.v = 0;
        lbl_8024B1C0.fps = lbl_80277A04.v;
        lbl_80277A04.v = 0;
    }
    if (lbl_8024B1C0.pre_cb != 0) {
        GFNCALL(HSD_VIRetraceCB, lbl_8024B1C0.pre_cb)(count);
    }
}
#endif

#if defined(__MWERKS__)
/* NONMATCHING en C (T5.14): máquina de estados de los XFB con el inline de búsqueda de estado; política de velocidad.
 * El DOL usa el asm original; el port, el C. */
asm void HSD_VIPostRetraceCB(u32 count) {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r4, lbl_8024B1C0@ha
    stw r0, 0x14(r1)
    addi r6, r4, lbl_8024B1C0@l
    stw r31, 0xc(r1)
    mr r31, r3
    stw r30, 0x8(r1)
    lwz r0, 0x5c(r6)
    cmpwi r0, 0x6
    bne lbl_801C2238
    li r7, 0x0
    b lbl_801C2268
lbl_801C2238:
    addi r3, r6, 0x60
    lwz r0, 0xbc(r6)
    cmpwi r0, 0x6
    bne lbl_801C2250
    li r7, 0x1
    b lbl_801C2268
lbl_801C2250:
    lwz r0, 0xbc(r3)
    cmpwi r0, 0x6
    bne lbl_801C2264
    li r7, 0x2
    b lbl_801C2268
lbl_801C2264:
    li r7, -0x1
lbl_801C2268:
    cmpwi r7, -0x1
    beq lbl_801C2354
    lwz r0, 0x5c(r6)
    cmpwi r0, 0x7
    bne lbl_801C2284
    li r0, 0x0
    b lbl_801C22B4
lbl_801C2284:
    addi r3, r6, 0x60
    lwz r0, 0xbc(r6)
    cmpwi r0, 0x7
    bne lbl_801C229C
    li r0, 0x1
    b lbl_801C22B4
lbl_801C229C:
    lwz r0, 0xbc(r3)
    cmpwi r0, 0x7
    bne lbl_801C22B0
    li r0, 0x2
    b lbl_801C22B4
lbl_801C22B0:
    li r0, -0x1
lbl_801C22B4:
    cmpwi r0, -0x1
    beq lbl_801C22D4
    mulli r4, r0, 0x60
    lis r3, lbl_8024B1C0@ha
    li r5, 0x2
    addi r0, r3, lbl_8024B1C0@l
    add r3, r0, r4
    stw r5, 0x5c(r3)
lbl_801C22D4:
    mulli r4, r7, 0x60
    lis r3, lbl_8024B1C0@ha
    li r5, 0x7
    addi r0, r3, lbl_8024B1C0@l
    add r3, r0, r4
    stw r5, 0x5c(r3)
    lwz r0, 0x5c(r6)
    cmpwi r0, 0x5
    bne lbl_801C2300
    li r0, 0x0
    b lbl_801C2330
lbl_801C2300:
    addi r3, r6, 0x60
    lwz r0, 0xbc(r6)
    cmpwi r0, 0x5
    bne lbl_801C2318
    li r0, 0x1
    b lbl_801C2330
lbl_801C2318:
    lwz r0, 0xbc(r3)
    cmpwi r0, 0x5
    bne lbl_801C232C
    li r0, 0x2
    b lbl_801C2330
lbl_801C232C:
    li r0, -0x1
lbl_801C2330:
    cmpwi r0, -0x1
    beq lbl_801C23D8
    mulli r4, r0, 0x60
    lis r3, lbl_8024B1C0@ha
    li r5, 0x6
    addi r0, r3, lbl_8024B1C0@l
    add r3, r0, r4
    stw r5, 0x5c(r3)
    b lbl_801C23D8
lbl_801C2354:
    lwz r0, 0x5c(r6)
    cmpwi r0, 0x8
    bne lbl_801C2368
    li r0, 0x0
    b lbl_801C2398
lbl_801C2368:
    addi r3, r6, 0x60
    lwz r0, 0xbc(r6)
    cmpwi r0, 0x8
    bne lbl_801C2380
    li r0, 0x1
    b lbl_801C2398
lbl_801C2380:
    lwz r0, 0xbc(r3)
    cmpwi r0, 0x8
    bne lbl_801C2394
    li r0, 0x2
    b lbl_801C2398
lbl_801C2394:
    li r0, -0x1
lbl_801C2398:
    cmpwi r0, -0x1
    beq lbl_801C23D8
    mulli r0, r0, 0x60
    lis r3, lbl_8024B1C0@ha
    li r5, 0x0
    addi r3, r3, lbl_8024B1C0@l
    add r30, r3, r0
    lwz r4, 0x58(r30)
    addi r3, r3, 0x17c
    bl HSD_VICopyEFB2XFBPtr
    li r0, 0x7
    lis r3, lbl_8024B1C0@ha
    stw r0, 0x5c(r30)
    addi r3, r3, lbl_8024B1C0@l
    li r0, 0x0
    stw r0, 0x178(r3)
lbl_801C23D8:
    lis r3, lbl_8024B1C0@ha
    addi r3, r3, lbl_8024B1C0@l
    lwz r12, 0x1dc(r3)
    cmplwi r12, 0x0
    beq lbl_801C23F8
    mr r3, r31
    mtctr r12
    bctrl
lbl_801C23F8:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}
#else
void HSD_VIPostRetraceCB(u32 count) {
    int idx;
    int i;

    idx = HSD_VIGetXFBStatus(6);
    if (idx != -1) {
        i = HSD_VIGetXFBStatus(7);
        if (i != -1) {
            lbl_8024B1C0.xfb[i].status = 2;
        }
        lbl_8024B1C0.xfb[idx].status = 7;
        i = HSD_VIGetXFBStatus(5);
        if (i != -1) {
            lbl_8024B1C0.xfb[i].status = 6;
        }
    } else {
        i = HSD_VIGetXFBStatus(8);
        if (i != -1) {
            HSD_VICopyEFB2XFBPtr(&lbl_8024B1C0.efb.vi.vis, DP(void, lbl_8024B1C0.xfb[i].addr), 0);
            lbl_8024B1C0.xfb[i].status = 7;
            lbl_8024B1C0.efb.status = 0;
        }
    }
    if (lbl_8024B1C0.post_cb != 0) {
        GFNCALL(HSD_VIRetraceCB, lbl_8024B1C0.post_cb)(count);
    }
}
#endif

void HSD_VIGXDrawDoneCB(void) {
    lbl_8024B1C0.dd_waiting = 0;
    if (lbl_8024B1C0.dd_cb != 0) {
        GFNCALL(HSD_VIDrawDoneCB, lbl_8024B1C0.dd_cb)(lbl_8024B1C0.dd_arg);
    }
}

int HSD_VIGetDrawDoneWaitingFlag(void) {
    return lbl_8024B1C0.dd_waiting;
}

#if defined(__MWERKS__)
/* NONMATCHING en C (T5.14): máquina de estados de los XFB con el inline de búsqueda de estado; política de velocidad.
 * El DOL usa el asm original; el port, el C. */
asm void HSD_VICopyEFB2XFBPtr(HSD_VIStatus* vi, void* xfb, int mode) {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    stw r0, 0x34(r1)
    stw r31, 0x2c(r1)
    mr r31, r4
    stw r30, 0x28(r1)
    mr r30, r3
    addi r4, r30, 0x1a
    stw r29, 0x24(r1)
    mr r29, r5
    addi r6, r30, 0x32
    lbz r3, 0x19(r3)
    lbz r5, 0x40(r30)
    bl GXSetCopyFilter
    lwz r3, 0x44(r30)
    bl GXSetDispCopyGamma
    lbz r3, 0x50(r30)
    bl HSD_StateSetColorUpdate
    lbz r3, 0x51(r30)
    bl HSD_StateSetAlphaUpdate
    lbz r3, 0x52(r30)
    li r4, 0x3
    li r5, 0x1
    bl HSD_StateSetZMode
    lwz r0, 0x48(r30)
    addi r3, r1, 0x8
    stw r0, 0x8(r1)
    lwz r4, 0x4c(r30)
    bl GXSetCopyClear
    cmpwi r29, 0x1
    beq lbl_801C2570
    bge lbl_801C24F0
    cmpwi r29, 0x0
    bge lbl_801C24FC
    b lbl_801C2688
lbl_801C24F0:
    cmpwi r29, 0x3
    bge lbl_801C2688
    b lbl_801C25DC
lbl_801C24FC:
    li r3, 0x3
    bl GXSetCopyClamp
    lhz r5, 0x4(r30)
    li r3, 0x0
    lhz r6, 0x6(r30)
    li r4, 0x0
    bl GXSetDispCopySrc
    lhz r4, 0x8(r30)
    lis r3, 0x4330
    lhz r0, 0x6(r30)
    stw r4, 0x14(r1)
    lfd f2, lbl_8027C0B0(r2)
    stw r3, 0x10(r1)
    lfd f0, 0x10(r1)
    stw r0, 0x1c(r1)
    fsubs f1, f0, f2
    stw r3, 0x18(r1)
    lfd f0, 0x18(r1)
    fsubs f0, f0, f2
    fdivs f1, f1, f0
    bl GXSetDispCopyYScale
    mr r0, r3
    lhz r3, 0x4(r30)
    clrlwi r4, r0, 16
    bl GXSetDispCopyDst
    mr r3, r31
    li r4, 0x1
    bl GXCopyDisp
    b lbl_801C269C
lbl_801C2570:
    lhz r6, 0x6(r30)
    li r3, 0x0
    lhz r5, 0x4(r30)
    li r4, 0x0
    subi r0, r6, 0x4
    clrlwi r6, r0, 16
    bl GXSetDispCopySrc
    lfs f1, lbl_8027C0A8(r2)
    bl GXSetDispCopyYScale
    mr r0, r3
    lhz r3, 0x4(r30)
    clrlwi r4, r0, 16
    bl GXSetDispCopyDst
    li r3, 0x1
    bl GXSetCopyClamp
    lhz r6, 0x6(r30)
    li r3, 0x0
    lhz r5, 0x4(r30)
    li r4, 0x0
    subi r0, r6, 0x4
    clrlwi r6, r0, 16
    bl GXSetDispCopySrc
    mr r3, r31
    li r4, 0x1
    bl GXCopyDisp
    bl GXPixModeSync
    b lbl_801C26A0
lbl_801C25DC:
    lhz r6, 0x6(r30)
    li r3, 0x0
    lhz r5, 0x4(r30)
    li r4, 0x0
    subi r0, r6, 0x4
    clrlwi r6, r0, 16
    bl GXSetDispCopySrc
    lfs f1, lbl_8027C0A8(r2)
    bl GXSetDispCopyYScale
    mr r0, r3
    lhz r3, 0x4(r30)
    clrlwi r4, r0, 16
    bl GXSetDispCopyDst
    li r3, 0x2
    bl GXSetCopyClamp
    lhz r6, 0x6(r30)
    li r3, 0x0
    lhz r5, 0x4(r30)
    li r4, 0x4
    subi r0, r6, 0x4
    clrlwi r29, r0, 16
    mr r6, r29
    bl GXSetDispCopySrc
    lhz r3, 0x4(r30)
    li r4, 0x1
    addi r0, r3, 0xf
    rlwinm r0, r0, 0, 16, 27
    mullw r0, r0, r29
    slwi r0, r0, 1
    add r3, r31, r0
    bl GXCopyDisp
    lhz r5, 0x4(r30)
    li r3, 0x0
    li r4, 0x0
    li r6, 0x4
    bl GXSetDispCopySrc
    li r3, 0x3
    bl GXSetCopyClamp
    lis r3, lbl_8024B3C0@ha
    li r4, 0x1
    addi r3, r3, lbl_8024B3C0@l
    bl GXCopyDisp
    b lbl_801C269C
lbl_801C2688:
    lis r4, lbl_8021A6B4@ha
    la r3, lbl_80276DE8(r13)
    addi r5, r4, lbl_8021A6B4@l
    li r4, 0x207
    bl HSD_Panic
lbl_801C269C:
    bl GXPixModeSync
lbl_801C26A0:
    lwz r0, 0x34(r1)
    lwz r31, 0x2c(r1)
    lwz r30, 0x28(r1)
    lwz r29, 0x24(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}
#else
void HSD_VICopyEFB2XFBPtr(HSD_VIStatus* vi, void* xfb, int mode) {
    u16 h;

    GXSetCopyFilter(vi->rmode.aa, vi->rmode.sample_pattern, vi->vf, vi->rmode.vfilter);
    GXSetDispCopyGamma(vi->gamma);
    HSD_StateSetColorUpdate(vi->update_clr);
    HSD_StateSetAlphaUpdate(vi->update_alpha);
    HSD_StateSetZMode(vi->update_z, 3, 1);
    GXSetCopyClear(vi->clear_clr, vi->clear_z);
    switch (mode) {
    case 0:
        GXSetCopyClamp(3);
        GXSetDispCopySrc(0, 0, vi->rmode.fbWidth, vi->rmode.efbHeight);
        h = vi->rmode.xfbHeight;
        GXSetDispCopyDst(vi->rmode.fbWidth, GXSetDispCopyYScale((f32)h / (f32)vi->rmode.efbHeight));
        GXCopyDisp(xfb, 1);
        break;
    case 1:
        GXSetDispCopySrc(0, 0, vi->rmode.fbWidth, vi->rmode.efbHeight - 4);
        GXSetDispCopyDst(vi->rmode.fbWidth, GXSetDispCopyYScale(1.0f));
        GXSetCopyClamp(1);
        GXSetDispCopySrc(0, 0, vi->rmode.fbWidth, vi->rmode.efbHeight - 4);
        GXCopyDisp(xfb, 1);
        GXPixModeSync();
        return;
    case 2:
        GXSetDispCopySrc(0, 0, vi->rmode.fbWidth, vi->rmode.efbHeight - 4);
        GXSetDispCopyDst(vi->rmode.fbWidth, GXSetDispCopyYScale(1.0f));
        GXSetCopyClamp(2);
        h = vi->rmode.efbHeight - 4;
        GXSetDispCopySrc(0, 4, vi->rmode.fbWidth, h);
        GXCopyDisp((u8*)xfb + ((vi->rmode.fbWidth + 15) & 0xFFF0) * h * 2, 1);
        GXSetDispCopySrc(0, 0, vi->rmode.fbWidth, 4);
        GXSetCopyClamp(3);
        GXCopyDisp(lbl_8024B3C0, 1);
        break;
    default:
        HSD_Panic(lbl_80276DE8, 0x207, lbl_8021A6B4);
        break;
    }
    GXPixModeSync();
}
#endif

#if defined(__MWERKS__)
/* NONMATCHING en C (T5.14): máquina de estados de los XFB con el inline de búsqueda de estado; política de velocidad.
 * El DOL usa el asm original; el port, el C. */
asm void HSD_VICopyXFBASync(int mode) {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    lis r4, lbl_8024B1C0@ha
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    mr r31, r3
    stw r30, 0x18(r1)
    addi r30, r4, lbl_8024B1C0@l
    stw r29, 0x14(r1)
    lwz r0, 0x1d4(r30)
    cmpwi r0, 0x2
    blt lbl_801C281C
    li r29, -0x1
    blt lbl_801C27D4
    b lbl_801C26FC
lbl_801C26F8:
    bl VIWaitForRetrace
lbl_801C26FC:
    lwz r0, 0x1d4(r30)
    li r29, -0x1
    cmpwi r0, 0x2
    blt lbl_801C27CC
    bl OSDisableInterrupts
    lis r4, lbl_8024B1C0@ha
    addi r4, r4, lbl_8024B1C0@l
    lwz r0, 0x5c(r4)
    cmpwi r0, 0x3
    bne lbl_801C272C
    li r29, 0x0
    b lbl_801C275C
lbl_801C272C:
    addi r5, r4, 0x60
    lwz r0, 0xbc(r4)
    cmpwi r0, 0x3
    bne lbl_801C2744
    li r29, 0x1
    b lbl_801C275C
lbl_801C2744:
    lwz r0, 0xbc(r5)
    cmpwi r0, 0x3
    bne lbl_801C2758
    li r29, 0x2
    b lbl_801C275C
lbl_801C2758:
    li r29, -0x1
lbl_801C275C:
    cmpwi r29, -0x1
    bne lbl_801C27C8
    lwz r0, 0x5c(r4)
    cmpwi r0, 0x2
    bne lbl_801C2778
    li r29, 0x0
    b lbl_801C27A8
lbl_801C2778:
    addi r4, r4, 0x60
    lwz r0, 0x5c(r4)
    cmpwi r0, 0x2
    bne lbl_801C2790
    li r29, 0x1
    b lbl_801C27A8
lbl_801C2790:
    lwz r0, 0xbc(r4)
    cmpwi r0, 0x2
    bne lbl_801C27A4
    li r29, 0x2
    b lbl_801C27A8
lbl_801C27A4:
    li r29, -0x1
lbl_801C27A8:
    cmpwi r29, -0x1
    beq lbl_801C27C8
    mulli r5, r29, 0x60
    lis r4, lbl_8024B1C0@ha
    li r6, 0x3
    addi r0, r4, lbl_8024B1C0@l
    add r4, r0, r5
    stw r6, 0x5c(r4)
lbl_801C27C8:
    bl OSRestoreInterrupts
lbl_801C27CC:
    cmpwi r29, -0x1
    beq lbl_801C26F8
lbl_801C27D4:
    mulli r0, r29, 0x60
    lis r3, lbl_8024B1C0@ha
    mr r5, r31
    addi r3, r3, lbl_8024B1C0@l
    add r4, r3, r0
    lwz r4, 0x58(r4)
    bl HSD_VICopyEFB2XFBPtr
    b lbl_801C27F8
lbl_801C27F4:
    bl GXWaitDrawDone
lbl_801C27F8:
    bl HSD_VIGetDrawDoneWaitingFlag
    cmpwi r3, 0x0
    bne lbl_801C27F4
    lis r3, lbl_8024B1C0@ha
    li r0, 0x1
    addi r3, r3, lbl_8024B1C0@l
    stw r0, 0x1e0(r3)
    stw r29, 0x1e4(r3)
    bl GXDrawDone
lbl_801C281C:
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}
#else
void HSD_VICopyXFBASync(int mode) {
    int idx;
    int e;

    if (lbl_8024B1C0.nb_xfb < 2) {
        return;
    }
    for (;;) {
        idx = -1;
        if (lbl_8024B1C0.nb_xfb >= 2) {
            e = OSDisableInterrupts();
            idx = HSD_VIGetXFBStatus(3);
            if (idx == -1) {
                idx = HSD_VIGetXFBStatus(2);
                if (idx != -1) {
                    lbl_8024B1C0.xfb[idx].status = 3;
                }
            }
            OSRestoreInterrupts(e);
        }
        if (idx != -1) {
            break;
        }
        VIWaitForRetrace();
    }
    HSD_VICopyEFB2XFBPtr(&lbl_8024B1C0.current.vis, DP(void, lbl_8024B1C0.xfb[idx].addr), mode);
    while (HSD_VIGetDrawDoneWaitingFlag()) {
        GXWaitDrawDone();
    }
    lbl_8024B1C0.dd_waiting = 1;
    lbl_8024B1C0.dd_arg = idx;
    GXDrawDone();
}
#endif

#if defined(__MWERKS__)
/* NONMATCHING en C (T5.14): máquina de estados de los XFB con el inline de búsqueda de estado; política de velocidad.
 * El DOL usa el asm original; el port, el C. */
asm void HSD_VISetXFBDrawDone(void) {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    addi r11, r1, 0x20
    bl _savegpr_26
    lis r3, lbl_8024B1C0@ha
    lis r4, lbl_8021A6A8@ha
    addi r3, r3, lbl_8024B1C0@l
    lwz r0, 0x1d4(r3)
    addi r30, r4, lbl_8021A6A8@l
    cmpwi r0, 0x2
    blt lbl_801C29E4
    bl OSDisableInterrupts
    lis r4, lbl_8024B1C0@ha
    mr r28, r3
    addi r31, r4, lbl_8024B1C0@l
    lwz r0, 0x5c(r31)
    cmpwi r0, 0x3
    bne lbl_801C288C
    li r29, 0x0
    b lbl_801C28BC
lbl_801C288C:
    addi r3, r31, 0x60
    lwz r0, 0xbc(r31)
    cmpwi r0, 0x3
    bne lbl_801C28A4
    li r29, 0x1
    b lbl_801C28BC
lbl_801C28A4:
    lwz r0, 0xbc(r3)
    cmpwi r0, 0x3
    bne lbl_801C28B8
    li r29, 0x2
    b lbl_801C28BC
lbl_801C28B8:
    li r29, -0x1
lbl_801C28BC:
    cmpwi r29, -0x1
    bne lbl_801C28D4
    addi r5, r30, 0x0
    la r3, lbl_80276DE8(r13)
    li r4, 0x2fb
    bl __assert
lbl_801C28D4:
    bl OSDisableInterrupts
    mulli r5, r29, 0x60
    lis r4, lbl_8024B1C0@ha
    mr r27, r3
    addi r0, r4, lbl_8024B1C0@l
    add r26, r0, r5
    lwz r0, 0x5c(r26)
    addi r29, r26, 0x5c
    cmpwi r0, 0x3
    beq lbl_801C290C
    addi r5, r30, 0x30
    la r3, lbl_80276DE8(r13)
    li r4, 0x24e
    bl __assert
lbl_801C290C:
    lis r3, lbl_8024B1C0@ha
    li r4, 0x4
    addi r3, r3, lbl_8024B1C0@l
    li r0, 0xb
    stw r4, 0x0(r29)
    addi r5, r26, 0x5c
    subi r4, r3, 0x4
    mtctr r0
lbl_801C292C:
    lwz r3, 0x4(r4)
    lwzu r0, 0x8(r4)
    stw r3, 0x4(r5)
    stwu r0, 0x8(r5)
    bdnz lbl_801C292C
    lis r3, lbl_8024B1C0@ha
    li r0, 0x0
    addi r4, r3, lbl_8024B1C0@l
    mr r3, r27
    stb r0, 0x54(r4)
    bl OSRestoreInterrupts
    bl OSDisableInterrupts
    lwz r0, 0x0(r29)
    mr r27, r3
    cmpwi r0, 0x4
    beq lbl_801C297C
    addi r5, r30, 0x5c
    la r3, lbl_80276DE8(r13)
    li r4, 0x2d2
    bl __assert
lbl_801C297C:
    lwz r0, 0x5c(r31)
    cmpwi r0, 0x6
    bne lbl_801C2990
    li r0, 0x0
    b lbl_801C29C0
lbl_801C2990:
    addi r3, r31, 0x60
    lwz r0, 0xbc(r31)
    cmpwi r0, 0x6
    bne lbl_801C29A8
    li r0, 0x1
    b lbl_801C29C0
lbl_801C29A8:
    lwz r0, 0xbc(r3)
    cmpwi r0, 0x6
    bne lbl_801C29BC
    li r0, 0x2
    b lbl_801C29C0
lbl_801C29BC:
    li r0, -0x1
lbl_801C29C0:
    cmpwi r0, -0x1
    li r0, 0x6
    beq lbl_801C29D0
    li r0, 0x5
lbl_801C29D0:
    stw r0, 0x0(r29)
    mr r3, r27
    bl OSRestoreInterrupts
    mr r3, r28
    bl OSRestoreInterrupts
lbl_801C29E4:
    addi r11, r1, 0x20
    bl _restgpr_26
    lwz r0, 0x24(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}
#else
void HSD_VISetXFBDrawDone(void) {
    int e0;
    int e1;
    int e2;
    int idx;

    if (lbl_8024B1C0.nb_xfb < 2) {
        return;
    }
    e0 = OSDisableInterrupts();
    idx = HSD_VIGetXFBStatus(3);
    if (idx == -1) {
        __assert(lbl_80276DE8, 0x2FB, lbl_8021A6A8);
    }
    e1 = OSDisableInterrupts();
    if (lbl_8024B1C0.xfb[idx].status != 3) {
        __assert(lbl_80276DE8, 0x24E, lbl_8021A6A8 + 0x30);
    }
    lbl_8024B1C0.xfb[idx].status = 4;
    lbl_8024B1C0.xfb[idx].vi = lbl_8024B1C0.current;
    lbl_8024B1C0.current.chg = 0;
    OSRestoreInterrupts(e1);
    e2 = OSDisableInterrupts();
    if (lbl_8024B1C0.xfb[idx].status != 4) {
        __assert(lbl_80276DE8, 0x2D2, lbl_8021A6A8 + 0x5C);
    }
    lbl_8024B1C0.xfb[idx].status = (HSD_VIGetXFBStatus(6) != -1) ? 5 : 6;
    OSRestoreInterrupts(e2);
    OSRestoreInterrupts(e0);
}
#endif

int HSD_VIGetEFBDrawEnable(void) {
    int e = OSDisableInterrupts();
    int enable = lbl_8024B1C0.efb.status == 0;

    OSRestoreInterrupts(e);
    return enable;
}

void HSD_VISetEFBDrawDone(void) {
    int e;

    if (lbl_8024B1C0.nb_xfb > 1) {
        return;
    }
    while (HSD_VIGetDrawDoneWaitingFlag()) {
        GXWaitDrawDone();
    }
    lbl_8024B1C0.dd_waiting = 1;
    lbl_8024B1C0.dd_arg = -1;
    GXDrawDone();
    e = OSDisableInterrupts();
    lbl_8024B1C0.efb.vi = lbl_8024B1C0.current;
    lbl_8024B1C0.current.chg = 0;
    lbl_8024B1C0.efb.status = 1;
    OSRestoreInterrupts(e);
}

void HSD_VISetConfigure(GXRenderModeObj* rm) {
    lbl_8024B1C0.current.vis.rmode = *rm;
    lbl_8024B1C0.current.chg = 1;
}

void HSD_VISetBlack(int black) {
    lbl_8024B1C0.current.vis.black = black;
    lbl_8024B1C0.current.chg = 1;
}

#if defined(__MWERKS__)
/* NONMATCHING en C (T5.14): máquina de estados de los XFB con el inline de búsqueda de estado; política de velocidad.
 * El DOL usa el asm original; el port, el C. */
asm void HSD_VIInit(HSD_VIStatus* vi, u32 xfb0, u32 xfb1, u32 xfb2) {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    mr r31, r3
    stw r30, 0x18(r1)
    mr r30, r6
    stw r29, 0x14(r1)
    mr r29, r5
    stw r28, 0x10(r1)
    mr r28, r4
    bl VIInit
    lis r3, lbl_8024B1C0@ha
    li r0, 0xa
    addi r3, r3, lbl_8024B1C0@l
    subi r4, r31, 0x4
    subi r5, r3, 0x4
    mtctr r0
lbl_801C2BD8:
    lwz r3, 0x4(r4)
    lwzu r0, 0x8(r4)
    stw r3, 0x4(r5)
    stwu r0, 0x8(r5)
    bdnz lbl_801C2BD8
    lwz r0, 0x4(r4)
    lis r3, lbl_8024B1C0@ha
    addi r31, r3, lbl_8024B1C0@l
    li r8, 0x0
    stw r0, 0x4(r5)
    mr r9, r31
    li r10, 0x0
    li r11, 0x0
    stb r8, 0x54(r31)
    li r5, 0xb
    li r0, 0x2
    stw r28, 0x58(r31)
    stw r29, 0xb8(r31)
    stw r30, 0x118(r31)
lbl_801C2C24:
    addi r7, r9, 0x5c
    subi r6, r31, 0x4
    mtctr r5
lbl_801C2C30:
    lwz r4, 0x4(r6)
    lwzu r3, 0x8(r6)
    stw r4, 0x4(r7)
    stwu r3, 0x8(r7)
    bdnz lbl_801C2C30
    lwz r3, 0x58(r9)
    cmplwi r3, 0x0
    beq lbl_801C2C5C
    stw r0, 0x5c(r9)
    addi r11, r11, 0x1
    b lbl_801C2C60
lbl_801C2C5C:
    stw r8, 0x5c(r9)
lbl_801C2C60:
    addi r10, r10, 0x1
    addi r9, r9, 0x60
    cmpwi r10, 0x3
    blt lbl_801C2C24
    lis r4, lbl_8024B1C0@ha
    li r3, 0x0
    addi r6, r4, lbl_8024B1C0@l
    li r0, 0xb
    stw r11, 0x1d4(r6)
    addi r5, r6, 0x178
    subi r4, r6, 0x4
    stw r3, 0x178(r6)
    mtctr r0
lbl_801C2C94:
    lwz r3, 0x4(r4)
    lwzu r0, 0x8(r4)
    stw r3, 0x4(r5)
    stwu r0, 0x8(r5)
    bdnz lbl_801C2C94
    lis r3, HSD_VIPreRetraceCB@ha
    addi r3, r3, HSD_VIPreRetraceCB@l
    bl VISetPreRetraceCallback
    lis r3, HSD_VIPostRetraceCB@ha
    addi r3, r3, HSD_VIPostRetraceCB@l
    bl VISetPostRetraceCallback
    lis r4, lbl_8024B1C0@ha
    lis r3, HSD_VIGXDrawDoneCB@ha
    addi r4, r4, lbl_8024B1C0@l
    li r0, 0x0
    stw r0, 0x1d8(r4)
    addi r3, r3, HSD_VIGXDrawDoneCB@l
    stw r0, 0x1dc(r4)
    stw r0, 0x1e0(r4)
    stw r0, 0x1e4(r4)
    bl GXSetDrawDoneCallback
    lis r3, lbl_8024B1C0@ha
    li r0, 0x0
    addi r3, r3, lbl_8024B1C0@l
    stw r0, 0x1e8(r3)
    bl VIGetTvFormat
    cmplwi r3, 0x0
    li r4, 0x32
    bne lbl_801C2D0C
    li r4, 0x3c
lbl_801C2D0C:
    lis r3, lbl_8024B1C0@ha
    li r0, 0x0
    addi r3, r3, lbl_8024B1C0@l
    stw r4, 0x1ec(r3)
    stw r0, 0x1f0(r3)
    bl VIConfigure
    lis r3, lbl_8024B1C0@ha
    addi r3, r3, lbl_8024B1C0@l
    lwz r3, 0x3c(r3)
    bl VISetBlack
    bl VIFlush
    lwz r0, 0x5c(r31)
    cmpwi r0, 0x2
    bne lbl_801C2D4C
    li r0, 0x0
    b lbl_801C2D7C
lbl_801C2D4C:
    addi r3, r31, 0x60
    lwz r0, 0xbc(r31)
    cmpwi r0, 0x2
    bne lbl_801C2D64
    li r0, 0x1
    b lbl_801C2D7C
lbl_801C2D64:
    lwz r0, 0xbc(r3)
    cmpwi r0, 0x2
    bne lbl_801C2D78
    li r0, 0x2
    b lbl_801C2D7C
lbl_801C2D78:
    li r0, -0x1
lbl_801C2D7C:
    mulli r0, r0, 0x60
    lis r3, lbl_8024B1C0@ha
    li r5, 0x0
    addi r3, r3, lbl_8024B1C0@l
    add r4, r3, r0
    lwz r4, 0x58(r4)
    bl HSD_VICopyEFB2XFBPtr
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
void HSD_VIInit(HSD_VIStatus* vi, u32 xfb0, u32 xfb1, u32 xfb2) {
    int i;
    int n;

    VIInit();
    lbl_8024B1C0.current.vis = *vi;
    lbl_8024B1C0.current.chg = 0;
    lbl_8024B1C0.xfb[0].addr = xfb0;
    lbl_8024B1C0.xfb[1].addr = xfb1;
    lbl_8024B1C0.xfb[2].addr = xfb2;
    n = 0;
    for (i = 0; i < 3; i++) {
        lbl_8024B1C0.xfb[i].vi = lbl_8024B1C0.current;
        if (lbl_8024B1C0.xfb[i].addr != 0) {
            lbl_8024B1C0.xfb[i].status = 2;
            n++;
        } else {
            lbl_8024B1C0.xfb[i].status = 0;
        }
    }
    lbl_8024B1C0.nb_xfb = n;
    lbl_8024B1C0.efb.status = 0;
    lbl_8024B1C0.efb.vi = lbl_8024B1C0.current;
    VISetPreRetraceCallback(HSD_VIPreRetraceCB);
    VISetPostRetraceCallback(HSD_VIPostRetraceCB);
    lbl_8024B1C0.pre_cb = 0;
    lbl_8024B1C0.post_cb = 0;
    lbl_8024B1C0.dd_waiting = 0;
    lbl_8024B1C0.dd_arg = 0;
    GXSetDrawDoneCallback(HSD_VIGXDrawDoneCB);
    lbl_8024B1C0.dd_cb = 0;
    lbl_8024B1C0.fps_period = VIGetTvFormat() == 0 ? 60 : 50;
    lbl_8024B1C0.fps = 0;
    VIConfigure(&lbl_8024B1C0.current.vis.rmode);
    VISetBlack(lbl_8024B1C0.current.vis.black);
    VIFlush();
    HSD_VICopyEFB2XFBPtr(&lbl_8024B1C0.current.vis, DP(void, lbl_8024B1C0.xfb[HSD_VIGetXFBStatus(2)].addr), 0);
}
#endif
