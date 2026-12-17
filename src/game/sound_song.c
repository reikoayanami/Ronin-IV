/* RKO (29/09/26 20:49) — T5.40: trozo sin nombre (0x800CEE80-0x800CF300, G4NJDA; tras sound_play.c): get_song, la pista de música por id (nombre de fichero .dtk, en bucle o no) y el arranque del streaming. En el DOL, su asm original; en el port, C. */
#include "guest/gmem.h"
#include "game/cxx.h"

EXTERN_C_BEGIN
EXTERN_C_END

#if defined(__MWERKS__)
void fn_800CDBA0();
void fn_800CDBA8();
void fn_800CDD14();
void fn_800CDD1C();
void fn_800CDD8C();
extern u8 jumptable_80210638[];
extern u8 lbl_80201F68[];
extern u8 lbl_80241FC8[];
extern u8 lbl_802769B8[8];
extern u8 lbl_802772D8[4];
extern u8 lbl_802772DC[4];
extern u8 lbl_802772E0[4];
extern u8 lbl_802772E4[4];
extern const u8 lbl_80279970[5];
extern const u8 lbl_80279978[5];
extern const u8 lbl_80279980[5];
extern const u8 lbl_80279988[5];
extern const u8 lbl_80279990[5];
extern const u8 lbl_80279998[5];
extern const u8 lbl_802799A0[5];
extern const u8 lbl_802799A8[5];
extern const u8 lbl_802799B0[5];
extern const u8 lbl_802799B8[5];
extern const u8 lbl_802799C0[5];
extern const u8 lbl_802799C8[5];
extern const u8 lbl_802799D0[5];
extern const u8 lbl_802799D8[5];
extern const u8 lbl_802799E0[5];
extern const u8 lbl_802799E8[5];
extern const u8 lbl_802799F0[5];
extern const u8 lbl_802799F8[5];
extern const u8 lbl_80279A00[5];
extern const u8 lbl_80279A08[5];
extern const u8 lbl_80279A10[5];
extern const u8 lbl_80279A18[5];
extern const u8 lbl_80279A20[5];
extern const u8 lbl_80279A28[5];
extern const u8 lbl_80279A30[5];
extern const u8 lbl_80279A38[5];
extern const u8 lbl_80279A40[5];
extern const u8 lbl_80279A48[5];
extern const u8 lbl_80279A50[5];
extern const u8 lbl_80279A58[5];
extern const u8 lbl_80279A60[5];
extern const u8 lbl_80279A68[5];
extern const u8 lbl_80279A70[5];
extern const u8 lbl_80279A78[5];
extern const u8 lbl_80279A80[5];
extern const u8 lbl_80279A88[5];
extern const u8 lbl_80279A90[5];
extern const u8 lbl_80279A98[5];
extern const u8 lbl_80279AA0[5];
extern const u8 lbl_80279AA8[5];
extern const u8 lbl_80279AB0[5];
extern const u8 lbl_80279AB8[5];
extern const u8 lbl_80279AC0[5];
extern const u8 lbl_80279AC8[5];
extern const u8 lbl_80279AD0[5];
extern const u8 lbl_80279AD8[5];
extern const u8 lbl_80279AE0[5];
extern const u8 lbl_80279AE8[5];
extern const u8 lbl_80279AF0[5];
extern const u8 lbl_80279AF8[5];
extern const u8 lbl_80279B00[5];
extern const u8 lbl_80279B08[5];
extern const u8 lbl_80279B10[5];
extern const u8 lbl_80279B18[5];
extern const u8 lbl_80279B20[5];
extern const u8 lbl_80279B28[5];
extern const u8 lbl_80279B30[5];
extern const u8 lbl_80279B38[6];
void sprintf();
void get_song();

asm void get_song() {
    nofralloc
    stwu r1, -0x120(r1)
    mflr r0
    stw r0, 0x124(r1)
    stw r31, 0x11c(r1)
    mr r31, r3
    bl fn_800CDBA0
    cmplwi r3, 0x3
    bne lbl_800CEEA8
    li r3, 0x0
    b lbl_800CF2EC
lbl_800CEEA8:
    bl fn_800CDBA0
    cmplwi r3, 0x0
    beq lbl_800CEEC4
    li r3, 0x0
    bl fn_800CDD1C
    li r3, 0x0
    b lbl_800CF2EC
lbl_800CEEC4:
    li r4, 0x0
    cmplwi r31, 0x52
    stw r4, lbl_802772D8(r13)
    stw r4, lbl_802772E4(r13)
    stw r4, lbl_802772E0(r13)
    stw r31, lbl_802772DC(r13)
    bgt lbl_800CF25C
    lis r3, jumptable_80210638@ha
    slwi r0, r31, 2
    addi r3, r3, jumptable_80210638@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    li r0, 0x1
    la r5, lbl_80279970(r2)
    stw r0, lbl_802772D8(r13)
    b lbl_800CF27C
    li r0, 0x1
    la r5, lbl_80279978(r2)
    stw r0, lbl_802772D8(r13)
    b lbl_800CF27C
    stw r4, lbl_802772D8(r13)
    la r5, lbl_80279980(r2)
    b lbl_800CF27C
    stw r4, lbl_802772D8(r13)
    la r5, lbl_80279988(r2)
    b lbl_800CF27C
    stw r4, lbl_802772D8(r13)
    la r5, lbl_80279990(r2)
    b lbl_800CF27C
    li r0, 0x1
    la r5, lbl_80279998(r2)
    stw r0, lbl_802772D8(r13)
    b lbl_800CF27C
    stw r4, lbl_802772D8(r13)
    la r5, lbl_802799A0(r2)
    b lbl_800CF27C
    stw r4, lbl_802772D8(r13)
    la r5, lbl_802799A8(r2)
    b lbl_800CF27C
    stw r4, lbl_802772D8(r13)
    la r5, lbl_802799B0(r2)
    b lbl_800CF27C
    li r0, 0x1
    la r5, lbl_802799B8(r2)
    stw r0, lbl_802772D8(r13)
    b lbl_800CF27C
    li r0, 0x1
    la r5, lbl_802799C0(r2)
    stw r0, lbl_802772D8(r13)
    b lbl_800CF27C
    li r0, 0x1
    la r5, lbl_802799C8(r2)
    stw r0, lbl_802772D8(r13)
    b lbl_800CF27C
    li r0, 0x1
    la r5, lbl_802799D0(r2)
    stw r0, lbl_802772D8(r13)
    b lbl_800CF27C
    li r0, 0x1
    la r5, lbl_802799D8(r2)
    stw r0, lbl_802772D8(r13)
    b lbl_800CF27C
    li r0, 0x1
    la r5, lbl_802799E0(r2)
    stw r0, lbl_802772D8(r13)
    b lbl_800CF27C
    li r0, 0x1
    la r5, lbl_802799E8(r2)
    stw r0, lbl_802772D8(r13)
    b lbl_800CF27C
    li r0, 0x1
    la r5, lbl_802799F0(r2)
    stw r0, lbl_802772D8(r13)
    b lbl_800CF27C
    li r0, 0x1
    la r5, lbl_802799F8(r2)
    stw r0, lbl_802772D8(r13)
    b lbl_800CF27C
    li r0, 0x1
    la r5, lbl_80279A00(r2)
    stw r0, lbl_802772D8(r13)
    b lbl_800CF27C
    li r0, 0x1
    la r5, lbl_80279A08(r2)
    stw r0, lbl_802772D8(r13)
    b lbl_800CF27C
    stw r4, lbl_802772D8(r13)
    la r5, lbl_80279A10(r2)
    b lbl_800CF27C
    stw r4, lbl_802772D8(r13)
    la r5, lbl_80279A18(r2)
    b lbl_800CF27C
    li r0, 0x1
    la r5, lbl_80279A20(r2)
    stw r0, lbl_802772D8(r13)
    b lbl_800CF27C
    li r0, 0x1
    la r5, lbl_80279A28(r2)
    stw r0, lbl_802772D8(r13)
    b lbl_800CF27C
    li r0, 0x1
    la r5, lbl_80279A30(r2)
    stw r0, lbl_802772D8(r13)
    b lbl_800CF27C
    li r0, 0x1
    la r5, lbl_80279A38(r2)
    stw r0, lbl_802772D8(r13)
    b lbl_800CF27C
    li r0, 0x1
    la r5, lbl_80279A40(r2)
    stw r0, lbl_802772D8(r13)
    b lbl_800CF27C
    li r0, 0x1
    la r5, lbl_80279A48(r2)
    stw r0, lbl_802772D8(r13)
    b lbl_800CF27C
    li r0, 0x1
    la r5, lbl_80279A50(r2)
    stw r0, lbl_802772D8(r13)
    b lbl_800CF27C
    li r0, 0x1
    la r5, lbl_80279A58(r2)
    stw r0, lbl_802772D8(r13)
    b lbl_800CF27C
    li r0, 0x1
    la r5, lbl_80279A60(r2)
    stw r0, lbl_802772D8(r13)
    b lbl_800CF27C
    li r0, 0x1
    la r5, lbl_80279A68(r2)
    stw r0, lbl_802772D8(r13)
    b lbl_800CF27C
    li r0, 0x1
    la r5, lbl_80279A70(r2)
    stw r0, lbl_802772D8(r13)
    b lbl_800CF27C
    li r0, 0x1
    la r5, lbl_80279A78(r2)
    stw r0, lbl_802772D8(r13)
    b lbl_800CF27C
    li r0, 0x1
    la r5, lbl_80279A80(r2)
    stw r0, lbl_802772D8(r13)
    b lbl_800CF27C
    li r0, 0x1
    la r5, lbl_80279A88(r2)
    stw r0, lbl_802772D8(r13)
    b lbl_800CF27C
    li r0, 0x1
    la r5, lbl_80279A90(r2)
    stw r0, lbl_802772D8(r13)
    b lbl_800CF27C
    li r0, 0x1
    la r5, lbl_80279A98(r2)
    stw r0, lbl_802772D8(r13)
    b lbl_800CF27C
    li r0, 0x1
    la r5, lbl_80279AA0(r2)
    stw r0, lbl_802772D8(r13)
    b lbl_800CF27C
    li r0, 0x1
    la r5, lbl_80279AA8(r2)
    stw r0, lbl_802772D8(r13)
    b lbl_800CF27C
    li r0, 0x1
    la r5, lbl_80279AB0(r2)
    stw r0, lbl_802772D8(r13)
    b lbl_800CF27C
    li r0, 0x1
    la r5, lbl_80279AB8(r2)
    stw r0, lbl_802772D8(r13)
    b lbl_800CF27C
    li r0, 0x1
    la r5, lbl_80279AC0(r2)
    stw r0, lbl_802772D8(r13)
    b lbl_800CF27C
    li r0, 0x1
    la r5, lbl_80279AC8(r2)
    stw r0, lbl_802772D8(r13)
    b lbl_800CF27C
    li r0, 0x1
    la r5, lbl_80279AD0(r2)
    stw r0, lbl_802772D8(r13)
    b lbl_800CF27C
    li r0, 0x1
    la r5, lbl_80279AD8(r2)
    stw r0, lbl_802772D8(r13)
    b lbl_800CF27C
    li r0, 0x1
    la r5, lbl_80279AE0(r2)
    stw r0, lbl_802772D8(r13)
    b lbl_800CF27C
    li r0, 0x1
    la r5, lbl_80279AE8(r2)
    stw r0, lbl_802772D8(r13)
    b lbl_800CF27C
    li r0, 0x1
    la r5, lbl_80279AF0(r2)
    stw r0, lbl_802772D8(r13)
    b lbl_800CF27C
    li r0, 0x1
    la r5, lbl_80279AF8(r2)
    stw r0, lbl_802772D8(r13)
    b lbl_800CF27C
    li r0, 0x1
    la r5, lbl_80279B00(r2)
    stw r0, lbl_802772D8(r13)
    b lbl_800CF27C
    li r0, 0x1
    la r5, lbl_80279B08(r2)
    stw r0, lbl_802772D8(r13)
    b lbl_800CF27C
    li r0, 0x1
    la r5, lbl_80279B10(r2)
    stw r0, lbl_802772D8(r13)
    b lbl_800CF27C
    li r0, 0x1
    la r5, lbl_80279B18(r2)
    stw r0, lbl_802772D8(r13)
    b lbl_800CF27C
    stw r4, lbl_802772D8(r13)
    la r5, lbl_80279B20(r2)
    b lbl_800CF27C
    stw r4, lbl_802772D8(r13)
    la r5, lbl_80279B28(r2)
    b lbl_800CF27C
    stw r4, lbl_802772D8(r13)
    la r5, lbl_80279B30(r2)
    b lbl_800CF27C
lbl_800CF25C:
    mr r5, r31
    addi r3, r1, 0x8
    la r4, lbl_80279B38(r2)
    crclr 6
    bl sprintf
    li r0, 0x0
    addi r5, r1, 0x8
    stw r0, lbl_802772D8(r13)
lbl_800CF27C:
    lwz r0, lbl_802769B8(r13)
    cmpwi r0, -0x1
    beq lbl_800CF28C
    stw r0, lbl_802772D8(r13)
lbl_800CF28C:
    cmplwi r5, 0x0
    beq lbl_800CF2E8
    lis r3, lbl_80201F68@ha
    addi r4, r3, lbl_80201F68@l
    addi r3, r1, 0x14
    crclr 6
    bl sprintf
    lis r4, lbl_80241FC8@ha
    addi r3, r1, 0x14
    addi r4, r4, lbl_80241FC8@l
    li r5, 0x0
    li r6, 0x0
    bl fn_800CDD8C
    lwz r0, lbl_802772D8(r13)
    cmpwi r0, 0x0
    bne lbl_800CF2D8
    li r3, 0x0
    bl fn_800CDD14
    b lbl_800CF2E0
lbl_800CF2D8:
    li r3, 0x2
    bl fn_800CDD14
lbl_800CF2E0:
    li r3, 0x1
    bl fn_800CDBA8
lbl_800CF2E8:
    li r3, 0x1
lbl_800CF2EC:
    lwz r0, 0x124(r1)
    lwz r31, 0x11c(r1)
    mtlr r0
    addi r1, r1, 0x120
    blr
}

#else
/* RKO (29/09/26 21:05) — T5.40: C del port de get_song: la pista de música por id («m%03d»: los ids 0-21, 40-71 y 80-82
 * tienen su nombre en .sdata2 y dicen si van en bucle; el resto sale del sprintf y no se repite), luego
 * DTKQueueTrack de «audio/bgm/<nombre>.trk» en la pista fija y DTKSetState(1). Si el DTK no está parado, lo vacía
 * (DTKFlushTracks) y devuelve 0 sin pedir la pista. */
extern gs32 lbl_802772D8;           /* 1 = la pista va en bucle */
extern gs32 lbl_802772DC;           /* id de la última pista pedida */
extern gs32 lbl_802772E0, lbl_802772E4;
extern gs32 lbl_802769B8;           /* bucle forzado (-1 = el de la tabla) */
extern char lbl_80201F68[];         /* "audio/bgm/%s.trk" */
extern char lbl_80279B38[6];        /* "m%03d" */
extern u8 lbl_80241FC8[0x50];       /* DTKTrack de la música */
extern char  /* nombres "m000"… (.sdata2) */
    lbl_80279970[5], lbl_80279978[5], lbl_80279980[5], lbl_80279988[5], lbl_80279990[5], lbl_80279998[5],
    lbl_802799A0[5], lbl_802799A8[5], lbl_802799B0[5], lbl_802799B8[5], lbl_802799C0[5], lbl_802799C8[5],
    lbl_802799D0[5], lbl_802799D8[5], lbl_802799E0[5], lbl_802799E8[5], lbl_802799F0[5], lbl_802799F8[5],
    lbl_80279A00[5], lbl_80279A08[5], lbl_80279A10[5], lbl_80279A18[5], lbl_80279A20[5], lbl_80279A28[5],
    lbl_80279A30[5], lbl_80279A38[5], lbl_80279A40[5], lbl_80279A48[5], lbl_80279A50[5], lbl_80279A58[5],
    lbl_80279A60[5], lbl_80279A68[5], lbl_80279A70[5], lbl_80279A78[5], lbl_80279A80[5], lbl_80279A88[5],
    lbl_80279A90[5], lbl_80279A98[5], lbl_80279AA0[5], lbl_80279AA8[5], lbl_80279AB0[5], lbl_80279AB8[5],
    lbl_80279AC0[5], lbl_80279AC8[5], lbl_80279AD0[5], lbl_80279AD8[5], lbl_80279AE0[5], lbl_80279AE8[5],
    lbl_80279AF0[5], lbl_80279AF8[5], lbl_80279B00[5], lbl_80279B08[5], lbl_80279B10[5], lbl_80279B18[5],
    lbl_80279B20[5], lbl_80279B28[5], lbl_80279B30[5];
/* RKO (22/10/26 11:00) — T5.73: el sprintf de MSL (port/src/os/osreport.c), no el del host (ADR 005) */
int msl_sprintf(char* s, const char* fmt, ...);
u32 fn_800CDBA0(void);
s32 fn_800CDBA8(u32 st);
void fn_800CDD14(s32 x);
s32 fn_800CDD1C(void* cb);
s32 fn_800CDD8C(char* fileName, void* track, u32 eventMask, void* cb);

s32 get_song(s32 id) {
    char name[16];      /* 12 B en el original (sp+0x8): con ids <= -1000000000 el "m%03d" se salía a path */
    /* RKO (22/10/26 12:26) — T5.73: con la comparación de texto de ppcdiff se ve: con id = -1000000000 el asm escribe
     * «audio/bgm/m-1000000000audio/bgm/.trk» (path y name se solapan) y el port «audio/bgm/m-1000000000.trk». El juego no
     * pide canciones así; se deja la diferencia (documentada) */
    char path[0x108];   /* sp+0x14 */
    char* s;

    if (fn_800CDBA0() == 3) return 0;
    if (fn_800CDBA0() != 0) {
        fn_800CDD1C(NULL);
        return 0;
    }
    lbl_802772D8.v = 0;
    lbl_802772E4.v = 0;
    lbl_802772E0.v = 0;
    lbl_802772DC.v = id;
    switch (id) {   /* tabla de 0x53 entradas (jumptable_80210638): 22-39 y 72-79 van al default */
    case 0: lbl_802772D8.v = 1; s = lbl_80279970; break; /* m000 */
    case 1: lbl_802772D8.v = 1; s = lbl_80279978; break; /* m001 */
    case 2: lbl_802772D8.v = 0; s = lbl_80279980; break; /* m002 */
    case 3: lbl_802772D8.v = 0; s = lbl_80279988; break; /* m003 */
    case 4: lbl_802772D8.v = 0; s = lbl_80279990; break; /* m004 */
    case 5: lbl_802772D8.v = 1; s = lbl_80279998; break; /* m005 */
    case 6: lbl_802772D8.v = 0; s = lbl_802799A0; break; /* m006 */
    case 7: lbl_802772D8.v = 0; s = lbl_802799A8; break; /* m007 */
    case 8: lbl_802772D8.v = 0; s = lbl_802799B0; break; /* m008 */
    case 9: lbl_802772D8.v = 1; s = lbl_802799B8; break; /* m009 */
    case 10: lbl_802772D8.v = 1; s = lbl_802799C0; break; /* m010 */
    case 11: lbl_802772D8.v = 1; s = lbl_802799C8; break; /* m011 */
    case 12: lbl_802772D8.v = 1; s = lbl_802799D0; break; /* m012 */
    case 13: lbl_802772D8.v = 1; s = lbl_802799D8; break; /* m013 */
    case 14: lbl_802772D8.v = 1; s = lbl_802799E0; break; /* m014 */
    case 15: lbl_802772D8.v = 1; s = lbl_802799E8; break; /* m015 */
    case 16: lbl_802772D8.v = 1; s = lbl_802799F0; break; /* m016 */
    case 17: lbl_802772D8.v = 1; s = lbl_802799F8; break; /* m017 */
    case 18: lbl_802772D8.v = 1; s = lbl_80279A00; break; /* m018 */
    case 19: lbl_802772D8.v = 1; s = lbl_80279A08; break; /* m019 */
    case 20: lbl_802772D8.v = 0; s = lbl_80279A10; break; /* m020 */
    case 21: lbl_802772D8.v = 0; s = lbl_80279A18; break; /* m021 */
    case 40: lbl_802772D8.v = 1; s = lbl_80279A20; break; /* m040 */
    case 41: lbl_802772D8.v = 1; s = lbl_80279A28; break; /* m041 */
    case 42: lbl_802772D8.v = 1; s = lbl_80279A30; break; /* m042 */
    case 43: lbl_802772D8.v = 1; s = lbl_80279A38; break; /* m043 */
    case 44: lbl_802772D8.v = 1; s = lbl_80279A40; break; /* m044 */
    case 45: lbl_802772D8.v = 1; s = lbl_80279A48; break; /* m045 */
    case 46: lbl_802772D8.v = 1; s = lbl_80279A50; break; /* m046 */
    case 47: lbl_802772D8.v = 1; s = lbl_80279A58; break; /* m047 */
    case 48: lbl_802772D8.v = 1; s = lbl_80279A60; break; /* m048 */
    case 49: lbl_802772D8.v = 1; s = lbl_80279A68; break; /* m049 */
    case 50: lbl_802772D8.v = 1; s = lbl_80279A70; break; /* m050 */
    case 51: lbl_802772D8.v = 1; s = lbl_80279A78; break; /* m051 */
    case 52: lbl_802772D8.v = 1; s = lbl_80279A80; break; /* m052 */
    case 53: lbl_802772D8.v = 1; s = lbl_80279A88; break; /* m053 */
    case 54: lbl_802772D8.v = 1; s = lbl_80279A90; break; /* m054 */
    case 55: lbl_802772D8.v = 1; s = lbl_80279A98; break; /* m055 */
    case 56: lbl_802772D8.v = 1; s = lbl_80279AA0; break; /* m056 */
    case 57: lbl_802772D8.v = 1; s = lbl_80279AA8; break; /* m057 */
    case 58: lbl_802772D8.v = 1; s = lbl_80279AB0; break; /* m058 */
    case 59: lbl_802772D8.v = 1; s = lbl_80279AB8; break; /* m059 */
    case 60: lbl_802772D8.v = 1; s = lbl_80279AC0; break; /* m060 */
    case 61: lbl_802772D8.v = 1; s = lbl_80279AC8; break; /* m061 */
    case 62: lbl_802772D8.v = 1; s = lbl_80279AD0; break; /* m062 */
    case 63: lbl_802772D8.v = 1; s = lbl_80279AD8; break; /* m063 */
    case 64: lbl_802772D8.v = 1; s = lbl_80279AE0; break; /* m064 */
    case 65: lbl_802772D8.v = 1; s = lbl_80279AE8; break; /* m065 */
    case 66: lbl_802772D8.v = 1; s = lbl_80279AF0; break; /* m066 */
    case 67: lbl_802772D8.v = 1; s = lbl_80279AF8; break; /* m067 */
    case 68: lbl_802772D8.v = 1; s = lbl_80279B00; break; /* m068 */
    case 69: lbl_802772D8.v = 1; s = lbl_80279B08; break; /* m069 */
    case 70: lbl_802772D8.v = 1; s = lbl_80279B10; break; /* m070 */
    case 71: lbl_802772D8.v = 1; s = lbl_80279B18; break; /* m071 */
    case 80: lbl_802772D8.v = 0; s = lbl_80279B20; break; /* m080 */
    case 81: lbl_802772D8.v = 0; s = lbl_80279B28; break; /* m081 */
    case 82: lbl_802772D8.v = 0; s = lbl_80279B30; break; /* m082 */
    default:
        msl_sprintf(name, lbl_80279B38, id);
        s = name;
        lbl_802772D8.v = 0;
        break;
    }
    if (lbl_802769B8.v != -1) lbl_802772D8.v = lbl_802769B8.v;
    if (s != NULL) {
        msl_sprintf(path, lbl_80201F68, s);
        fn_800CDD8C(path, lbl_80241FC8, 0, NULL);
        if (lbl_802772D8.v == 0) {
            fn_800CDD14(0);   /* sin repetición */
        } else {
            fn_800CDD14(2);   /* repetir la pista */
        }
        fn_800CDBA8(1);
    }
    return 1;
}
#endif
