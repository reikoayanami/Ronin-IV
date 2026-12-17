/* RKO (08/10/26 13:49) — T5.54: game/audio.c (0x801A754C-0x801A7A9C, G4NJDA; TU del mapa sin fuente, decomp propio desde el asm de GNT4): capa de audio del juego sobre MusyX (AudioMalloc/AudioFree con los ganchos de memoria, AudioInitMalloc, AudioInit, lista de voces de efectos y volumen maestro; 9 funciones). Sin parches de SCON4 en el rango (inventory.csv). En el DOL, su asm original; en el port, C */
#include "guest/gmem.h"
#include "game/cxx.h"

EXTERN_C_BEGIN
EXTERN_C_END

#if defined(__MWERKS__)
void AISetDSPSampleRate();
void ARAlloc();
void OSReport();
void __assert();
extern u8 lbl_802189F8[];
extern u8 lbl_8024AE30[];
extern u8 lbl_80276BD8[8];
extern u8 lbl_80276BE0[2];
extern u8 lbl_80276BE4[4];
extern u8 lbl_80276BE8[8];
extern u8 lbl_802778A8[4];
extern u8 lbl_802778AC[4];
extern u8 lbl_802778B0[4];
extern u8 lbl_802778B4[4];
extern const gf64 lbl_8027BED8;
void sndFXCheck();
void sndFXCtrl();
void sndFXKeyOff();
void sndInit();
void sndMasterVolume();
void sndSetHooks();
void sndVolume();
void AudioMalloc();
void AudioFree();
void AudioInitMalloc();
void AudioInit();
void fn_801A7898();
void fn_801A7950();
void fn_801A79F0();
void fn_801A7A18();
void AudioSetVolume();

asm void AudioMalloc() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    lwz r12, lbl_802778A8(r13)
    mtctr r12
    bctrl
    mr. r31, r3
    bne lbl_801A7590
    lis r3, lbl_802189F8@ha
    addi r3, r3, lbl_802189F8@l
    crclr 6
    bl OSReport
    la r3, lbl_80276BD8(r13)
    li r4, 0x33
    la r5, lbl_80276BE0(r13)
    bl __assert
lbl_801A7590:
    lwz r0, 0x14(r1)
    mr r3, r31
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void AudioFree() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    lwz r12, lbl_802778AC(r13)
    mtctr r12
    bctrl
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void AudioInitMalloc() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r3, lbl_802778A8(r13)
    stw r3, 0x8(r1)
    addi r3, r1, 0x8
    stw r4, lbl_802778AC(r13)
    stw r4, 0xc(r1)
    bl sndSetHooks
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void AudioInit() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    mr r31, r5
    stw r30, 0x18(r1)
    mr r30, r6
    stw r29, 0x14(r1)
    mr r29, r4
    stw r28, 0x10(r1)
    mr r28, r3
    mr r3, r30
    bl ARAlloc
    mr r3, r28
    mr r4, r29
    mr r5, r31
    mr r8, r30
    li r6, 0x8
    li r7, 0x0
    bl sndInit
    li r3, 0x7f
    li r4, 0x0
    li r5, 0xff
    bl sndVolume
    clrlwi r31, r31, 24
    lwz r12, lbl_802778A8(r13)
    addi r0, r31, 0x2
    mulli r3, r0, 0xc
    mtctr r12
    bctrl
    mr. r30, r3
    bne lbl_801A76A4
    lis r3, lbl_802189F8@ha
    addi r3, r3, lbl_802189F8@l
    crclr 6
    bl OSReport
    la r3, lbl_80276BD8(r13)
    li r4, 0x33
    la r5, lbl_80276BE0(r13)
    bl __assert
lbl_801A76A4:
    stw r30, lbl_802778B4(r13)
    li r0, 0x0
    cmpwi r31, 0x1
    li r3, 0x1
    stw r0, 0x0(r30)
    lwz r4, lbl_802778B4(r13)
    addi r0, r4, 0xc
    stw r0, lbl_802778B0(r13)
    blt lbl_801A77C8
    cmpwi r31, 0x8
    subi r4, r31, 0x8
    ble lbl_801A7794
    addi r0, r4, 0x7
    li r5, 0xc
    srwi r0, r0, 3
    mtctr r0
    cmpwi r4, 0x1
    blt lbl_801A7794
lbl_801A76EC:
    lwz r0, lbl_802778B4(r13)
    addi r6, r5, 0xc
    addi r7, r5, 0x18
    addi r8, r5, 0x24
    add r4, r0, r5
    addi r9, r5, 0x30
    addi r0, r4, 0xc
    addi r10, r5, 0x3c
    stw r0, 0x0(r4)
    addi r4, r5, 0x48
    addi r11, r5, 0x54
    addi r5, r5, 0x60
    lwz r0, lbl_802778B4(r13)
    addi r3, r3, 0x8
    add r6, r0, r6
    addi r0, r6, 0xc
    stw r0, 0x0(r6)
    lwz r0, lbl_802778B4(r13)
    add r7, r0, r7
    addi r0, r7, 0xc
    stw r0, 0x0(r7)
    lwz r0, lbl_802778B4(r13)
    add r8, r0, r8
    addi r0, r8, 0xc
    stw r0, 0x0(r8)
    lwz r0, lbl_802778B4(r13)
    add r9, r0, r9
    addi r0, r9, 0xc
    stw r0, 0x0(r9)
    lwz r0, lbl_802778B4(r13)
    add r10, r0, r10
    addi r0, r10, 0xc
    stw r0, 0x0(r10)
    lwz r0, lbl_802778B4(r13)
    add r4, r0, r4
    addi r0, r4, 0xc
    stw r0, 0x0(r4)
    lwz r0, lbl_802778B4(r13)
    add r11, r0, r11
    addi r0, r11, 0xc
    stw r0, 0x0(r11)
    bdnz lbl_801A76EC
lbl_801A7794:
    addi r0, r31, 0x1
    subf r0, r3, r0
    mulli r4, r3, 0xc
    mtctr r0
    cmpw r3, r31
    bgt lbl_801A77C8
lbl_801A77AC:
    lwz r0, lbl_802778B4(r13)
    addi r3, r3, 0x1
    add r5, r0, r4
    addi r4, r4, 0xc
    addi r0, r5, 0xc
    stw r0, 0x0(r5)
    bdnz lbl_801A77AC
lbl_801A77C8:
    mulli r4, r3, 0xc
    lis r3, lbl_8024AE30@ha
    lwz r5, lbl_802778B4(r13)
    li r6, 0x0
    li r0, 0x4
    addi r3, r3, lbl_8024AE30@l
    stwx r6, r5, r4
    mtctr r0
lbl_801A77E8:
    stw r6, 0x0(r3)
    stw r6, 0x4(r3)
    stw r6, 0x8(r3)
    stw r6, 0xc(r3)
    stw r6, 0x10(r3)
    stw r6, 0x14(r3)
    stw r6, 0x18(r3)
    stw r6, 0x1c(r3)
    stw r6, 0x20(r3)
    stw r6, 0x24(r3)
    stw r6, 0x28(r3)
    stw r6, 0x2c(r3)
    stw r6, 0x30(r3)
    stw r6, 0x34(r3)
    stw r6, 0x38(r3)
    stw r6, 0x3c(r3)
    stw r6, 0x40(r3)
    stw r6, 0x44(r3)
    stw r6, 0x48(r3)
    stw r6, 0x4c(r3)
    stw r6, 0x50(r3)
    stw r6, 0x54(r3)
    stw r6, 0x58(r3)
    stw r6, 0x5c(r3)
    stw r6, 0x60(r3)
    stw r6, 0x64(r3)
    stw r6, 0x68(r3)
    stw r6, 0x6c(r3)
    stw r6, 0x70(r3)
    stw r6, 0x74(r3)
    stw r6, 0x78(r3)
    stw r6, 0x7c(r3)
    addi r3, r3, 0x80
    bdnz lbl_801A77E8
    li r3, 0x0
    bl AISetDSPSampleRate
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    lwz r28, 0x10(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_801A7898() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    clrlwi r31, r3, 16
    stw r30, 0x18(r1)
    stw r29, 0x14(r1)
    lwz r4, lbl_802778B4(r13)
    lwz r30, 0x0(r4)
    b lbl_801A792C
lbl_801A78C0:
    lhz r0, 0x8(r30)
    lwz r29, 0x0(r30)
    cmplw r0, r31
    bne lbl_801A7928
    lwz r3, 0x4(r30)
    bl sndFXCheck
    addis r0, r3, 0x1
    cmplwi r0, 0xffff
    bne lbl_801A7920
    lwz r3, lbl_802778B4(r13)
    b lbl_801A7910
lbl_801A78EC:
    cmplw r0, r30
    bne lbl_801A790C
    lwz r0, 0x0(r30)
    stw r0, 0x0(r3)
    lwz r0, lbl_802778B0(r13)
    stw r0, 0x0(r30)
    stw r30, lbl_802778B0(r13)
    b lbl_801A7928
lbl_801A790C:
    mr r3, r0
lbl_801A7910:
    lwz r0, 0x0(r3)
    cmplwi r0, 0x0
    bne lbl_801A78EC
    b lbl_801A7928
lbl_801A7920:
    lwz r3, 0x4(r30)
    bl sndFXKeyOff
lbl_801A7928:
    mr r30, r29
lbl_801A792C:
    cmplwi r30, 0x0
    bne lbl_801A78C0
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_801A7950() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    stw r30, 0x8(r1)
    lwz r3, lbl_802778B4(r13)
    lwz r31, 0x0(r3)
    b lbl_801A79D0
lbl_801A7970:
    lwz r30, 0x0(r31)
    lwz r3, 0x4(r31)
    bl sndFXCheck
    addis r0, r3, 0x1
    cmplwi r0, 0xffff
    bne lbl_801A79C4
    lwz r3, lbl_802778B4(r13)
    b lbl_801A79B4
lbl_801A7990:
    cmplw r0, r31
    bne lbl_801A79B0
    lwz r0, 0x0(r31)
    stw r0, 0x0(r3)
    lwz r0, lbl_802778B0(r13)
    stw r0, 0x0(r31)
    stw r31, lbl_802778B0(r13)
    b lbl_801A79CC
lbl_801A79B0:
    mr r3, r0
lbl_801A79B4:
    lwz r0, 0x0(r3)
    cmplwi r0, 0x0
    bne lbl_801A7990
    b lbl_801A79CC
lbl_801A79C4:
    lwz r3, 0x4(r31)
    bl sndFXKeyOff
lbl_801A79CC:
    mr r31, r30
lbl_801A79D0:
    cmplwi r31, 0x0
    bne lbl_801A7970
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_801A79F0() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    mr r5, r4
    li r4, 0x7
    stw r0, 0x14(r1)
    bl sndFXCtrl
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_801A7A18() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stb r3, lbl_80276BE8(r13)
    mr r3, r4
    bl AudioSetVolume
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void AudioSetVolume() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    lfd f2, lbl_8027BED8(r2)
    mr r4, r3
    stw r0, 0x24(r1)
    lis r0, 0x4330
    li r6, 0x1
    lbz r5, lbl_80276BE8(r13)
    stw r0, 0x8(r1)
    lfs f0, lbl_80276BE4(r13)
    stw r5, 0xc(r1)
    li r5, 0x0
    lfd f1, 0x8(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    fctiwz f0, f0
    stfd f0, 0x10(r1)
    lwz r3, 0x14(r1)
    bl sndMasterVolume
    lwz r0, 0x24(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

#else
/* RKO (08/10/26 13:53) — T5.54: C del port de la capa de audio, desde el asm de GNT4. El sonido del port es mudo hasta
 * F8: MusyX (sndSetHooks, sndInit, sndVolume, sndFXCheck, sndFXKeyOff, sndFXCtrl, sndMasterVolume), ARAlloc y
 * AISetDSPSampleRate siguen como stubs del port. Aquí va el estado que relee el juego:
 * - ganchos de memoria: lbl_802778A8 (reserva) y lbl_802778AC (liberación), direcciones de consola que pone
 *   AudioInitMalloc (SOUND_Init pasa HSD_Alloc/HSD_Free) y que se llaman con GFNCALL;
 * - lista de voces de efectos (la usan fn_800D0604/fn_800D0680/fn_800D06E4/fn_800D059C de code_800cf300.c): nodos de
 *   0xC B (+0 siguiente, +4 voz de MusyX, +8 id del efecto, u16); lbl_802778B4 → nodo 0, centinela de las activas;
 *   lbl_802778B0 → primer libre (nodos 1 a n+1);
 * - volumen maestro: lbl_80276BE8 (u8, 0x7F) por la escala lbl_80276BE4 (1.0). */
#include "game/sdk.h"
#include "guest/ppcfp.h"

#define AU_U32(b, o) (((gu32*)((u8*)(b) + (o)))->v)
#define AU_U16(b, o) (((gu16*)((u8*)(b) + (o)))->v)

extern char lbl_802189F8[];         /* "audio heap overflow.\n" */
extern char lbl_80276BD8[8];        /* "audio.c" */
extern char lbl_80276BE0[2];        /* "p" */
extern gu32 lbl_8024AE30[0x80];     /* 0x200 B que AudioInit pone a 0 */
extern gf32 lbl_80276BE4;           /* escala del volumen maestro (1.0) */
extern gu8 lbl_80276BE8;            /* volumen maestro (0x7F) */
extern gu32 lbl_802778A8;           /* gancho de reserva */
extern gu32 lbl_802778AC;           /* gancho de liberación */
extern gu32 lbl_802778B0;           /* primer nodo libre */
extern gu32 lbl_802778B4;           /* nodo 0: centinela de las voces activas */

void __assert(char* file, int line, char* cond);
u32 ARAlloc(u32 length);
void AISetDSPSampleRate(u32 rate);
void sndSetHooks(void* hooks);
s32 sndInit(s32 voices, s32 music, s32 sfx, s32 studios, u32 flags, u32 aram);
void sndVolume(s32 vol, s32 time, s32 group);
s32 sndFXCheck(u32 vid);
s32 sndFXKeyOff(u32 vid);
s32 sndFXCtrl(u32 vid, s32 ctrl, u32 val);
s32 sndMasterVolume(s32 vol, s32 time, s32 music, s32 fx);
void* AudioMalloc(u32 size);
void AudioFree(void* p);
void AudioInitMalloc(void* alloc, void* fr);
void AudioInit(s32 voices, s32 music, s32 sfx, u32 aram);
void fn_801A7898(u16 fid);
void fn_801A7950(void);
void fn_801A79F0(u32 vid, u32 val);
void fn_801A7A18(u8 vol, s32 time);
void AudioSetVolume(s32 time);

/* reserva con el gancho; si falla, aviso y aserto (línea 0x33 de audio.c) */
void* AudioMalloc(u32 size) {
    void* p = GFNCALL(void* (*)(u32), lbl_802778A8.v)(size);

    if (p == NULL) {
        OSReport(lbl_802189F8);
        __assert(lbl_80276BD8, 0x33, lbl_80276BE0);
    }
    return p;
}

void AudioFree(void* p) {
    GFNCALL(void (*)(void*), lbl_802778AC.v)(p);
}

/* guarda los ganchos y se los pasa a MusyX en un bloque {reserva, liberación} de la pila */
void AudioInitMalloc(void* alloc, void* fr) {
    gu32 hooks[2];

    DP_SET_RAW(lbl_802778A8.v, alloc);
    DP_SET_RAW(hooks[0].v, alloc);
    DP_SET_RAW(lbl_802778AC.v, fr);
    DP_SET_RAW(hooks[1].v, fr);
    sndSetHooks((void*)hooks);
}

/* ARAM y MusyX (8 estudios), volumen 0x7F, lista de voces de efectos para (u8)sfx voces (nodo 0 + sfx + 1 libres,
 * encadenados en orden), 0x200 B de lbl_8024AE30 a 0 y frecuencia de la DSP 0 (32 kHz). El asm relee lbl_802778B4 en
 * cada nodo; el primer nodo se anota con el puntero devuelto. */
void AudioInit(s32 voices, s32 music, s32 sfx, u32 aram) {
    u32 n, i;
    u8* p;

    ARAlloc(aram);
    sndInit(voices, music, sfx, 8, 0, aram);
    sndVolume(0x7F, 0, 0xFF);
    n = (u8)sfx;
    p = AudioMalloc((n + 2) * 0xC);
    lbl_802778B4.v = GADDR(p);
    AU_U32(p, 0x0) = 0;
    lbl_802778B0.v = lbl_802778B4.v + 0xC;
    for (i = 1; i <= n; i++) {
        AU_U32(DP(u8, lbl_802778B4.v + i * 0xC), 0x0) = lbl_802778B4.v + i * 0xC + 0xC;
    }
    AU_U32(DP(u8, lbl_802778B4.v + i * 0xC), 0x0) = 0;
    for (i = 0; i < 0x80; i++) lbl_8024AE30[i].v = 0;
    AISetDSPSampleRate(0);
}

/* sacar el nodo n de la lista de activas y ponerlo el primero de la libre (en línea en las dos funciones de abajo) */
static void au_free_node(u32 n) {
    u32 q = lbl_802778B4.v;

    while (AU_U32(DP(u8, q), 0x0) != 0) {
        u32 r = AU_U32(DP(u8, q), 0x0);

        if (r == n) {
            AU_U32(DP(u8, q), 0x0) = AU_U32(DP(u8, n), 0x0);
            AU_U32(DP(u8, n), 0x0) = lbl_802778B0.v;
            lbl_802778B0.v = n;
            return;
        }
        q = r;
    }
}

/* parar las voces del efecto fid: las que MusyX ya no tiene (sndFXCheck == -1) vuelven a la lista libre; las demás,
 * sndFXKeyOff (el nodo se queda) */
void fn_801A7898(u16 fid) {
    u32 n = AU_U32(DP(u8, lbl_802778B4.v), 0x0);

    while (n != 0) {
        u8* p = DP(u8, n);
        u32 next = AU_U32(p, 0x0);

        if (AU_U16(p, 0x8) == fid) {
            if (sndFXCheck(AU_U32(p, 0x4)) == -1) {
                au_free_node(n);
            } else {
                sndFXKeyOff(AU_U32(p, 0x4));
            }
        }
        n = next;
    }
}

/* lo mismo con todas las voces activas */
void fn_801A7950(void) {
    u32 n = AU_U32(DP(u8, lbl_802778B4.v), 0x0);

    while (n != 0) {
        u8* p = DP(u8, n);
        u32 next = AU_U32(p, 0x0);

        if (sndFXCheck(AU_U32(p, 0x4)) == -1) {
            au_free_node(n);
        } else {
            sndFXKeyOff(AU_U32(p, 0x4));
        }
        n = next;
    }
}

/* controlador 7 (volumen) de la voz vid; val pasa tal cual (r4 → r5) */
void fn_801A79F0(u32 vid, u32 val) {
    sndFXCtrl(vid, 7, val);
}

/* volumen maestro vol (u8) en time */
void fn_801A7A18(u8 vol, s32 time) {
    lbl_80276BE8.v = vol;
    AudioSetVolume(time);
}

/* sndMasterVolume(fctiwz((f32)vol · escala), time, 0, 1): el entero entero va en r3 */
void AudioSetVolume(s32 time) {
    f32 v = PPC_FMULS((f32)lbl_80276BE8.v, lbl_80276BE4.v);

    sndMasterVolume(PPC_FCTIWZ(v), time, 0, 1);
}
#endif
