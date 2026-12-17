/* RKO (26/09/26 21:37) — T5.13: game/m_frame.c (0x80011208-0x80011DC0, G4NJDA; nombre de TU propio, el mapa no la
 * nombra). Lo que se hace una vez por frame fuera de los objetos:
 *   - fn_80011208: un paso de la cola de ficheros FTSK (máquina de estados por tarea: abrir, reservar, leer asíncrono,
 *     esperar, cerrar, pasar a la FDB); fn_800115DC inicializa su contexto;
 *   - fn_80011608: sondeo de fin de frame + pantalla de error de disco (bucle hasta que se resuelve);
 *   - fn_800116D0/fn_80011884/fn_80011804: render del frame (uno o dos pases según el modo de vídeo) y copia al XFB;
 *   - cámara ortográfica 2D (fn_80011C64/fn_80011CBC/fn_80011BAC) y capas de depuración (fn_80011A58).
 * Las constantes float son de la TU (.sdata2 0x80277D00-0x80277D28, en orden de uso). C++ en el DOL. */
#include "game/sdk.h"
#include "game/game.h"
#include "game/slib.h"
#include "sysdolphin/initialize.h"

typedef struct DISC_STRUCT FtskTask { /* contexto del paso de la cola (lbl_80222A70) */
    u32 unk0;
    u32 unk4;
    u32 unk8;
    u32 unkC;
    DISC_PTR(FtskEntry) cur;     /* 0x10 tarea en curso */
} FtskTask;
GMEM_ASSERT_SIZE(FtskTask, 0x14);

typedef struct DISC_STRUCT Vec {
    f32 x, y, z;
} Vec;

EXTERN_C_BEGIN
extern FtskTask lbl_80222A70;
extern HSD_VIData lbl_8024B1C0;
extern gu32 lbl_80276EF8, lbl_80276EFC;
extern GPTR(gu32) lbl_80276F00;
extern gu32 lbl_80277020;                 /* HSD_CObj* de la cámara 2D */
/* RKO (10/10/26 08:16) — T5.58: fn_8000EF78 recibe el modo (slib_msg.c lee r3): el asm le pasa el r3 de
 * DVDGetDriveStatus. Solo lo llama el C del port (en el DOL son `bl` del asm): MWCC genera lo mismo. */
int fn_8000EF78(s32 mode);                /* ¿error de disco? (otra TU) */
void fn_80012140(int reset);
void fn_800CE2DC(void);
void fn_8000EF24(void);
void fn_8000ED40(void);
void display_system_message(int msg, int x);
void handle_controller_inputs(void);
#if defined(GMEM_TARGET_PC)
/* RKO (10/10/26 08:16) — T5.58: sound_queue_play lee r3 (sound_q.c, `r`), que en fn_80011608 es el resultado de
 * fn_80011208; el DOL conserva la forma original (C que casa) */
void sound_queue_play(s32 r);
#else
void sound_queue_play(void);
#endif
void HSD_PerfSetCPUTime(void);
void HSD_PerfSetDrawTime(void);
void HSD_PerfSetTotalTime(void);
void HSD_PerfInitStat(void);
void HSD_PerfSetStartTime(void);
int HSD_VIGetEFBDrawEnable(void);
void HSD_VISetEFBDrawDone(void);
void HSD_VICopyXFBASync(int pass);
void HSD_VISetXFBDrawDone(void);
u8 HSD_PadGetRawQueueCount(void);
void TsksExec(int from, int to);
void fn_80086A60(void);
void PadFlushQueue(int x);
void fn_800143AC(void);
void HSD_CObjSetOrtho(void* cobj, f32 top, f32 bottom, f32 left, f32 right);
int HSD_CObjSetCurrent(void* cobj);
void HSD_CObjEndCurrent(void);
void fn_801D7140(void);
void fn_801D6D54(void);
void fn_80012E20(MHeap* h, u32 x, s32 y);
void fn_8000DEEC(void);
void fn_8000EF48(void);
void fn_801D92A8(void);
void fn_8000E654(void);
void fn_801D6CCC(void* fn);
void fn_801D6C2C(void* fn);
void fn_801D7214(int a, int b, int c);
void fn_8000E6A0(int a, int b);
void* fn_80011EEC(void);
void fn_801D7248(void);
void* HSD_CObjAlloc(void);
void HSD_CObjSetFlags(void* cobj, u32 flags);
void HSD_CObjSetProjectionType(void* cobj, int type);
void HSD_CObjGetViewportf(void* cobj, f32* vp);
void HSD_CObjGetScissor(void* cobj, u16* sc);
void HSD_CObjSetViewportfx4(void* cobj, f32 l, f32 r, f32 t, f32 b);
void HSD_CObjSetScissorx4(void* cobj, u16 l, u16 r, u16 t, u16 b);
void HSD_CObjSetEyePosition(void* cobj, Vec* v);
void HSD_CObjSetInterest(void* cobj, Vec* v);
void HSD_CObjSetRoll(void* cobj, f32 roll);
void HSD_CObjSetNear(void* cobj, f32 n);
void HSD_CObjSetFar(void* cobj, f32 f);

void* fn_80011CBC(void);
void fn_80011B58(int layers);
void fn_80011BA8(int x);
u8 Debug_PadPollRawQueueCount(void);

#define FI(t) ((DVDFileInfo*)(t)->unk28)

#if defined(__MWERKS__)
/* NONMATCHING en C (T5.13): el original comprueba dos veces task->cur y ordena distinto los bucles y el switch de
 * estados (0x3D4 B; política de velocidad). El DOL usa el asm original; el port, el C (test_m_frame). */
asm int fn_80011208(FtskTask* task, u32 msg) {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    cmplwi r4, 0x0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    stw r30, 0x8(r1)
    mr r30, r3
    beq lbl_80011230
    li r3, 0x0
    b lbl_800115C4
lbl_80011230:
    li r3, 0x0
    bl fn_80012140
    lis r3, lbl_80222A84@ha
    addi r3, r3, lbl_80222A84@l
    lwz r0, 0x4(r3)
    cmplwi r0, 0x0
    bne lbl_80011254
    li r3, 0x0
    b lbl_800115C4
lbl_80011254:
    lwz r0, 0x10(r30)
    cmplwi r0, 0x0
    mr r31, r0
    bne lbl_80011294
    lwz r4, 0x10(r3)
    b lbl_80011288
lbl_8001126C:
    lwz r0, 0x0(r3)
    mr r31, r3
    rlwinm. r0, r0, 0, 23, 23
    bne lbl_80011284
    stw r3, 0x10(r30)
    b lbl_80011294
lbl_80011284:
    lwz r4, 0x8(r4)
lbl_80011288:
    lwz r3, 0x0(r4)
    cmplwi r3, 0x1
    bne lbl_8001126C
lbl_80011294:
    lwz r0, 0x10(r30)
    cmplwi r0, 0x0
    bne lbl_800112B0
    bl DVDGetDriveStatus
    bl fn_8000EF78
    li r3, 0x0
    b lbl_800115C4
lbl_800112B0:
    beq lbl_800115C0
    lwz r0, 0x0(r31)
    rlwinm r0, r0, 0, 23, 21
    stw r0, 0x0(r31)
    bl DVDGetDriveStatus
    lwz r0, 0x20(r31)
    cmplwi r0, 0x0
    beq lbl_800112F0
    bl fn_8000EF78
    cmpwi r3, 0x0
    beq lbl_800112F0
    lwz r0, 0x0(r31)
    li r3, 0x0
    ori r0, r0, 0x200
    stw r0, 0x0(r31)
    b lbl_800115C4
lbl_800112F0:
    lwz r3, 0x20(r31)
    cmplwi r3, 0x0
    bne lbl_80011304
    addi r0, r3, 0x1
    stw r0, 0x20(r31)
lbl_80011304:
    lwz r3, 0x14(r31)
    cmpwi r3, 0x0
    beq lbl_80011320
    subi r0, r3, 0x1
    li r3, 0x0
    stw r0, 0x14(r31)
    b lbl_800115C4
lbl_80011320:
    lwz r3, 0x0(r31)
    rlwinm. r0, r3, 0, 25, 25
    beq lbl_8001136C
    addi r3, r31, 0x64
    bl DVDConvertPathToEntrynum
    cmpwi r3, 0x0
    bge lbl_80011348
    li r0, 0x0
    stw r0, 0x1c(r31)
    b lbl_80011350
lbl_80011348:
    li r0, 0x1
    stw r0, 0x1c(r31)
lbl_80011350:
    lwz r4, 0x0(r31)
    li r0, 0x0
    li r3, 0x0
    ori r4, r4, 0x100
    stw r4, 0x0(r31)
    stw r0, 0x10(r30)
    b lbl_800115C4
lbl_8001136C:
    rlwinm. r0, r3, 0, 24, 24
    beq lbl_800113F4
    lwz r0, 0x20(r31)
    cmpwi r0, 0x2
    beq lbl_800113C8
    bge lbl_800113F4
    cmpwi r0, 0x0
    bge lbl_80011390
    b lbl_800113F4
lbl_80011390:
    addi r3, r31, 0x64
    addi r4, r31, 0x28
    bl DVDOpen
    cmpwi r3, 0x1
    bne lbl_800113C0
    lwz r3, 0x5c(r31)
    addi r0, r3, 0x1f
    clrrwi r0, r0, 5
    stw r0, 0x1c(r31)
    lwz r3, 0x20(r31)
    addi r0, r3, 0x1
    stw r0, 0x20(r31)
lbl_800113C0:
    li r3, 0x0
    b lbl_800115C4
lbl_800113C8:
    addi r3, r31, 0x28
    bl DVDClose
    cmpwi r3, 0x1
    bne lbl_800113EC
    lwz r3, 0x0(r31)
    li r0, 0x0
    ori r3, r3, 0x100
    stw r3, 0x0(r31)
    stw r0, 0x10(r30)
lbl_800113EC:
    li r3, 0x0
    b lbl_800115C4
lbl_800113F4:
    clrlwi. r0, r3, 26
    beq lbl_800115C0
    lwz r0, 0x20(r31)
    cmpwi r0, 0x3
    beq lbl_8001152C
    bge lbl_80011420
    cmpwi r0, 0x2
    bge lbl_800114F8
    cmpwi r0, 0x0
    bge lbl_80011430
    b lbl_800115C0
lbl_80011420:
    cmpwi r0, 0x5
    beq lbl_80011568
    bge lbl_800115C0
    b lbl_8001154C
lbl_80011430:
    addi r3, r31, 0x64
    bl DVDConvertPathToEntrynum
    cmpwi r3, 0x0
    bge lbl_80011460
    lwz r3, 0x0(r31)
    li r0, 0x0
    ori r3, r3, 0x100
    stw r3, 0x0(r31)
    stw r0, 0x10(r31)
    stw r0, 0x1c(r31)
    stw r0, 0x10(r30)
    b lbl_800115C0
lbl_80011460:
    addi r3, r31, 0x64
    addi r4, r31, 0x28
    bl DVDOpen
    cmpwi r3, 0x1
    bne lbl_800115C0
    lwz r0, 0x1c(r31)
    cmplwi r0, 0x0
    bne lbl_80011490
    lwz r3, 0x5c(r31)
    addi r0, r3, 0x1f
    clrrwi r0, r0, 5
    stw r0, 0x1c(r31)
lbl_80011490:
    lwz r0, 0x0(r31)
    andi. r0, r0, 0x22
    beq lbl_800114B0
    lis r3, lbl_80222BA8@ha
    lwz r4, 0x1c(r31)
    addi r3, r3, lbl_80222BA8@l
    bl F_LoadMalloc
    stw r3, 0x10(r31)
lbl_800114B0:
    lwz r0, 0x0(r31)
    rlwinm. r0, r0, 0, 29, 29
    beq lbl_800114D0
    lis r3, lbl_80222BA8@ha
    lwz r4, 0x1c(r31)
    addi r3, r3, lbl_80222BA8@l
    bl M_Alloc_Full
    stw r3, 0x10(r31)
lbl_800114D0:
    lwz r0, 0x0(r31)
    rlwinm. r0, r0, 0, 28, 28
    beq lbl_800114E8
    lwz r3, 0x1c(r31)
    bl SLIB_OSAlloc
    stw r3, 0x10(r31)
lbl_800114E8:
    lwz r3, 0x20(r31)
    addi r0, r3, 0x1
    stw r0, 0x20(r31)
    b lbl_800115C0
lbl_800114F8:
    lwz r4, 0x10(r31)
    addi r3, r31, 0x28
    lwz r5, 0x1c(r31)
    li r7, 0x0
    lwz r6, 0x18(r31)
    li r8, 0x2
    bl DVDReadAsyncPrio
    cmpwi r3, 0x0
    beq lbl_800115C0
    lwz r3, 0x20(r31)
    addi r0, r3, 0x1
    stw r0, 0x20(r31)
    b lbl_800115C0
lbl_8001152C:
    addi r3, r31, 0x28
    bl DVDGetCommandBlockStatus
    cmpwi r3, 0x0
    bne lbl_800115C0
    lwz r3, 0x20(r31)
    addi r0, r3, 0x1
    stw r0, 0x20(r31)
    b lbl_800115C0
lbl_8001154C:
    addi r3, r31, 0x28
    bl DVDClose
    cmpwi r3, 0x1
    bne lbl_80011568
    lwz r3, 0x20(r31)
    addi r0, r3, 0x1
    stw r0, 0x20(r31)
lbl_80011568:
    lwz r0, 0x0(r31)
    rlwinm. r0, r0, 0, 26, 26
    beq lbl_80011588
    lwz r4, 0x10(r31)
    addi r3, r31, 0x64
    lwz r5, 0x1c(r31)
    lwz r6, 0x24(r31)
    bl SLIB_FdbSetFile
lbl_80011588:
    lwz r0, 0x0(r31)
    rlwinm. r0, r0, 0, 26, 26
    beq lbl_800115AC
    lis r3, lbl_80222BA8@ha
    lwz r4, 0x10(r31)
    addi r3, r3, lbl_80222BA8@l
    bl SLIB_M_Free
    li r0, 0x0
    stw r0, 0x10(r31)
lbl_800115AC:
    lwz r3, 0x0(r31)
    li r0, 0x0
    ori r3, r3, 0x100
    stw r3, 0x0(r31)
    stw r0, 0x10(r30)
lbl_800115C0:
    li r3, 0x0
lbl_800115C4:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}
#else
int fn_80011208(FtskTask* task, u32 msg) {
    FtskEntry* t;
    FtskLink* link;
    u32 flags;
    s32 drive;

    if (msg != 0) {
        return 0;
    }
    fn_80012140(0);
    if (lbl_80222A84.free == 0) {
        return 0;
    }
    t = DPP(FtskEntry, task->cur);
    if (t == NULL) {
        for (link = DPP(FtskLink, lbl_80222A84.list.next); link->owner != FTSK_END;
             link = DPP(FtskLink, link->next)) {
            t = DPP(FtskEntry, link->owner);
            if (!(t->flags & FTSK_DONE)) {
                DP_SET(task->cur, t);
                break;
            }
        }
    }
    /* RKO (10/10/26 08:16) — T5.58: fn_8000EF78 recibe el estado de la unidad (el r3 de DVDGetDriveStatus en el asm) */
    if (task->cur == 0) {
        fn_8000EF78(DVDGetDriveStatus());
        return 0;
    }
    t->flags &= ~FTSK_ERROR;
    drive = DVDGetDriveStatus();
    if (t->unk20 != 0 && fn_8000EF78(drive) != 0) {
        t->flags |= FTSK_ERROR;
        return 0;
    }
    if (t->unk20 == 0) {
        t->unk20++;
    }
    if (t->state != 0) {
        t->state--;
        return 0;
    }
    flags = t->flags;
    if (flags & 0x40) { /* ¿existe? */
        if (DVDConvertPathToEntrynum(t->name) < 0) {
            t->size = 0;
        } else {
            t->size = 1;
        }
        t->flags |= FTSK_DONE;
        task->cur = 0;
        return 0;
    }
    if (flags & 0x80) { /* tamaño */
        switch (t->unk20) {
        case 0:
        case 1:
            if (DVDOpen(t->name, FI(t)) == 1) {
                t->size = (FI(t)->length + 0x1F) & ~0x1F;
                t->unk20++;
            }
            return 0;
        case 2:
            if (DVDClose(FI(t)) == 1) {
                t->flags |= FTSK_DONE;
                task->cur = 0;
            }
            return 0;
        }
    }
    if (flags & 0x3F) { /* carga */
        /* RKO (10/10/26 09:29) — T5.58 (revisión de protos): el asm despacha con cmpwi (con signo) solo 0-5; con
         * unk20 < 0 o > 5 vuelve sin llamar a nada. Era `default:` (ppcdiff fn_80011208, casos 93 y 154). */
        switch ((s32)t->unk20) {
        case 0:
        case 1:
            if (DVDConvertPathToEntrynum(t->name) < 0) {
                t->flags |= FTSK_DONE;
                t->result = 0;
                t->size = 0;
                task->cur = 0;
            } else if (DVDOpen(t->name, FI(t)) == 1) {
                if (t->size == 0) {
                    t->size = (FI(t)->length + 0x1F) & ~0x1F;
                }
                if (t->flags & 0x22) {
                    t->result = GADDR(F_LoadMalloc(lbl_80222BA8, t->size));
                }
                if (t->flags & 4) {
                    t->result = GADDR(M_Alloc_Full(lbl_80222BA8, t->size));
                }
                if (t->flags & 8) {
                    t->result = GADDR(SLIB_OSAlloc(t->size));
                }
                t->unk20++;
            }
            break;
        case 2:
            if (DVDReadAsyncPrio(FI(t), DP(void, t->result), t->size, t->unk18, NULL, 2) != 0) {
                t->unk20++;
            }
            break;
        case 3:
            if (DVDGetCommandBlockStatus(FI(t)) == 0) {
                t->unk20++;
            }
            break;
        case 4:
            if (DVDClose(FI(t)) == 1) {
                t->unk20++;
            }
            /* fallthrough */
        case 5:
            if (t->flags & 0x20) {
                SLIB_FdbSetFile(t->name, DP(void, t->result), t->size, t->param);
            }
            if (t->flags & 0x20) {
                SLIB_M_Free(GADDR(lbl_80222BA8), DP(void, t->result));
                t->result = 0;
            }
            t->flags |= FTSK_DONE;
            task->cur = 0;
            break;
        }
    }
    return 0;
}
#endif

int fn_800115DC(void) {
    lbl_80222A70.unk0 = 0;
    lbl_80222A70.unk4 = 0;
    lbl_80222A70.unk8 = 0x14;
    lbl_80222A70.unkC = 0;
    lbl_80222A70.cur = 0;
    return 1;
}

u8 fn_80011608(int unused) {
    u8 n = 0;

    (void)unused;
    fn_80011208(&lbl_80222A70, 0);
    fn_800CE2DC();
    if (lbl_8022342C.flagsC74 & 1) {
        fn_8000EF24();
        do {
            lbl_8022342C.padQueue = 0;
            display_system_message(lbl_8022342C.sysMessage, 0);
            fn_800116D0();
            n = Debug_PadPollRawQueueCount();
            handle_controller_inputs();
            if (!(lbl_8022342C.flagsC74 & 2)) {
#if defined(GMEM_TARGET_PC)
                sound_queue_play(fn_80011208(&lbl_80222A70, 0));   /* RKO (10/10/26 08:16) — T5.58: r3 del asm */
#else
                fn_80011208(&lbl_80222A70, 0);
                sound_queue_play();
#endif
                fn_800CE2DC();
            }
        } while (lbl_8022342C.flagsC74 & 0xC3);
        fn_8000ED40();
        lbl_8022342C.flagsC74 &= ~4;
    }
    return n;
}

void fn_800116D0(void) {
    lbl_8022342C.frameCount++;
    if (lbl_802233A8.unk0 != 0) {
        HSD_PerfSetCPUTime();
    }
    fn_80011BA8(0);
    if (HSD_VIGetEFBDrawEnable() != 0) {
        DP_SET(GV(lbl_80276F00), &lbl_80276EFC);
        if (lbl_8024B1C0.current.vis.rmode.xfbHeight <= 0x108 || lbl_8024B1C0.current.vis.rmode.aa == 0) {
            HSD_StartRender(0);
            fn_80011B58(0);
            HSD_EndRender();
            if (lbl_802233A8.unk0 != 0) {
                HSD_PerfSetDrawTime();
            }
            TsksExec(0x19, 0x1E);
            HSD_VISetEFBDrawDone();
            HSD_VICopyXFBASync(0);
            HSD_VISetXFBDrawDone();
        } else {
            HSD_StartRender(1);
            fn_80011B58(0);
            HSD_EndRender();
            HSD_VICopyXFBASync(1);
            HSD_StartRender(2);
            fn_80011B58(0);
            HSD_EndRender();
            if (lbl_802233A8.unk0 != 0) {
                HSD_PerfSetDrawTime();
            }
            TsksExec(0x19, 0x1E);
            HSD_VISetEFBDrawDone();
            HSD_VICopyXFBASync(2);
            HSD_VISetXFBDrawDone();
        }
        DP_SET(GV(lbl_80276F00), &lbl_80276EF8);
    }
    fn_80086A60();
}

void fn_80011804(void) {
    if (lbl_802233A8.unk0 != 0) {
        HSD_PerfSetCPUTime();
    }
    if (HSD_VIGetEFBDrawEnable() != 0) {
        if (lbl_8024B1C0.current.vis.rmode.xfbHeight <= 0x108 || lbl_8024B1C0.current.vis.rmode.aa == 0) {
            HSD_VISetEFBDrawDone();
            HSD_VICopyXFBASync(0);
            HSD_VISetXFBDrawDone();
            return;
        }
        HSD_VISetEFBDrawDone();
        HSD_VICopyXFBASync(2);
        HSD_VISetXFBDrawDone();
    }
}

void fn_80011884(void) {
    lbl_8022342C.frameCount++;
    fn_80011BA8(0);
    if (HSD_VIGetEFBDrawEnable() != 0) {
        DP_SET(GV(lbl_80276F00), &lbl_80276EFC);
        if (lbl_8024B1C0.current.vis.rmode.xfbHeight <= 0x108 || lbl_8024B1C0.current.vis.rmode.aa == 0) {
            HSD_StartRender(0);
            fn_80011B58(0);
            HSD_EndRender();
            if (lbl_802233A8.unk0 != 0) {
                HSD_PerfSetDrawTime();
            }
        } else {
            HSD_StartRender(1);
            fn_80011B58(0);
            HSD_EndRender();
            HSD_VICopyXFBASync(1);
            HSD_StartRender(2);
            fn_80011B58(0);
            HSD_EndRender();
            if (lbl_802233A8.unk0 != 0) {
                HSD_PerfSetDrawTime();
            }
        }
        TsksExec(0x19, 0x1E);
        DP_SET(GV(lbl_80276F00), &lbl_80276EF8);
    }
    fn_80086A60();
}

u8 Debug_PadPollRawQueueCount(void) {
    int n;

    if (lbl_802233A8.unk0 != 0) {
        HSD_PerfSetTotalTime();
    }
    if (lbl_802233A8.unk0 != 0) {
        HSD_PerfInitStat();
    }
    while ((n = HSD_PadGetRawQueueCount()) == 0) {
    }
    if (lbl_802233A8.unk0 != 0) {
        HSD_PerfSetStartTime();
    }
    return n;
}

void fn_800119E8(void) {
    HSD_VISetBlack(1);
    HSD_VISetUserPostRetraceCallback(NULL);
    HSD_Do_Nothing();
}

void fn_80011A18(void) {
    PadFlushQueue(0);
    HSD_VISetBlack(0);
    HSD_VISetUserPostRetraceCallback(GFNP(fn_800143AC));
    DP_SET(GV(lbl_80276F00), &lbl_80276EF8);
}

/* capas: 1 = HUD 2D, 2 = barra del heap, 4 = HUD de depuración (bit a 1 = no se dibuja) */
void fn_80011A58(int layers) {
    if (!(lbl_802233A8.flags4 & 0x40)) {
        layers |= 3;
    }
    if (lbl_802233A8.unk0 == 0) {
        layers |= 3;
    }
    if (lbl_802233A8.unk0 == 1) {
        layers |= 2;
    }
    if (!(layers & 1)) {
        HSD_CObjSetOrtho(DP(void, lbl_80277020.v), -445.0f, 35.0f, -20.0f, 620.0f);
        HSD_CObjSetCurrent(DP(void, lbl_80277020.v));
        fn_801D7140();
        fn_801D6D54();
    }
    if (!(layers & 2)) {
        HSD_CObjSetOrtho(DP(void, lbl_80277020.v), 0.0f, 480.0f, 0.0f, 640.0f);
        HSD_CObjSetCurrent(DP(void, lbl_80277020.v));
        fn_80012E20((MHeap*)lbl_80222BA8, 0x14, 0x1C6);
    }
    if (!(layers & 4)) {
        HSD_CObjSetOrtho(DP(void, lbl_80277020.v), 0.0f, 480.0f, 0.0f, 640.0f);
        HSD_CObjSetCurrent(DP(void, lbl_80277020.v));
        fn_8000DEEC();
        HSD_CObjEndCurrent();
    }
}

void fn_80011B58(int layers) {
    if (lbl_8022342C.flagsC74 & 1) {
        fn_8000EF48();
    } else {
        fn_801D92A8();
    }
    fn_80011A58(layers);
}

void fn_80011BA8(int x) {
    (void)x;
}

typedef struct DISC_STRUCT HSD_ClassInfo {
    u8 unk0[0x30];
    DISC_PTR(void) release;  /* 0x30 */
    DISC_PTR(void) destroy;  /* 0x34 */
} HSD_ClassInfo;
typedef struct DISC_STRUCT HSD_Obj {
    DISC_PTR(HSD_ClassInfo) cls; /* 0x0 */
    u16 ref_count;               /* 0x4 */
} HSD_Obj;

/* inline de las cabeceras de HSD: quitar una referencia (0xFFFF = sin contar); 1 si hay que destruir */
static inline int ref_DEC(HSD_Obj* o) {
    int dead = (o->ref_count == (u16)0xFFFF) ? 1 : 0;
    if (dead) {
        return dead;
    }
    return (o->ref_count-- == 0) ? 1 : 0;
}

static inline void HSD_CObjRemove(HSD_Obj* o) {
    if (o == NULL) {
        return;
    }
    if (ref_DEC(o) && o != NULL) {
        /* RKO (27/09/26 15:40) — T5.38: GFNCALL (en el port, el método es una dirección de consola; con GP_RAW saltaba
         * a ella directamente y daba SIGSEGV en cuanto el CObj existió de verdad) */
        GFNCALL(void (*)(HSD_Obj*), DPP(HSD_ClassInfo, o->cls)->release)(o);
        GFNCALL(void (*)(HSD_Obj*), DPP(HSD_ClassInfo, o->cls)->destroy)(o);
    }
}

void fn_80011BAC(void) {
    fn_8000E654();
    fn_801D6CCC(GFNP(fn_80011EEC));
    fn_801D6CCC(GFNP(fn_801D7248));
    HSD_CObjRemove(DP(HSD_Obj, lbl_80277020.v));
}

void fn_80011C64(int unused) {
    (void)unused;
    lbl_80277020.v = GADDR(fn_80011CBC());
    fn_801D7214(2, 1, 0);
    fn_801D6C2C(GFNP(fn_80011EEC));
    fn_801D6C2C(GFNP(fn_801D7248));
    fn_8000E6A0(0, 0x100);
}

void* fn_80011CBC(void) {
    f32 vp[4];
    Vec eye;
    u16 sc[4];
    void* cobj;

    cobj = HSD_CObjAlloc();
    HSD_CObjSetFlags(cobj, 0);
    HSD_CObjSetProjectionType(cobj, 3);
    HSD_CObjGetViewportf(cobj, vp);
    HSD_CObjGetScissor(cobj, sc);
    HSD_CObjSetViewportfx4(cobj, 0.0f, 640.0f, 0.0f, 480.0f);
    HSD_CObjSetScissorx4(cobj, 0, 640, 0, 480);
    eye.x = 0.0f;
    eye.y = 0.0f;
    eye.z = 5000.0f;
    HSD_CObjSetEyePosition(cobj, &eye);
    eye.x = 0.0f;
    eye.y = 0.0f;
    eye.z = 0.0f;
    HSD_CObjSetInterest(cobj, &eye);
    HSD_CObjSetRoll(cobj, 0.0f);
    HSD_CObjSetNear(cobj, 1.0f);
    HSD_CObjSetFar(cobj, 10000.0f);
    HSD_CObjSetOrtho(cobj, 0.0f, 480.0f, 0.0f, 640.0f);
    return cobj;
}
EXTERN_C_END
