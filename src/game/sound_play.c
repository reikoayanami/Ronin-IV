/* RKO (27/09/26 15:49) — T5.39: trozo sin nombre (0x800CE954-0x800CEE80, G4NJDA; tras la cola de sonido): lanzar un sonido según su tipo y la máscara de canales lbl_802772E8 (efectos por MusyX, streaming, música). En el DOL, su asm original; en el port, C de la decisión (MusyX, en F8). */
#include "guest/gmem.h"
#include "game/cxx.h"

EXTERN_C_BEGIN
EXTERN_C_END

#if defined(__MWERKS__)
void fn_800CDBA0();
void fn_800CDBA8();
void fn_800CDD1C();
void fn_800D059C();
void fn_800D0604();
void fn_801A7898();
void fn_801A7950();
void get_song();
extern u8 jumptable_8021060C[];
extern u8 lbl_80242138[];
extern u8 lbl_802772C4[4];
extern u8 lbl_802772C8[4];
extern u8 lbl_802772E8[8];
void sndFXStartPara();
void sound_play_a();
void fn_800CEB1C();
void fn_800CEB40();
void sound_play();
void sound_play_b();
void fn_800CEDD8();
void fn_800CEDE0();
void fn_800CEE08();
void fn_800CEE30();

asm void sound_play_a() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    cmplwi r3, 0xa
    stw r0, 0x14(r1)
    bgt lbl_800CEB08
    lis r6, jumptable_8021060C@ha
    slwi r0, r3, 2
    addi r3, r6, jumptable_8021060C@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    lwz r3, lbl_802772E8(r13)
    rlwinm. r0, r3, 0, 29, 29
    beq lbl_800CE994
    li r3, 0x1
    b lbl_800CEB0C
lbl_800CE994:
    srawi r0, r4, 8
    addze. r6, r0
    beq lbl_800CE9B0
    rlwinm. r0, r3, 0, 30, 30
    bne lbl_800CE9B0
    li r3, 0x1
    b lbl_800CEB0C
lbl_800CE9B0:
    cmpwi r6, 0x0
    bne lbl_800CE9C8
    clrlwi. r0, r3, 31
    bne lbl_800CE9C8
    li r3, 0x1
    b lbl_800CEB0C
lbl_800CE9C8:
    mr r3, r4
    mr r6, r7
    li r4, 0x0
    bl sound_play
    b lbl_800CEB08
    cmpwi r4, 0x0
    bge lbl_800CE9EC
    bl fn_800CEB1C
    b lbl_800CEB08
lbl_800CE9EC:
    mr r3, r4
    bl fn_800CEB40
    b lbl_800CEB08
    lwz r3, lbl_802772E8(r13)
    rlwinm. r0, r3, 0, 29, 29
    beq lbl_800CEA0C
    li r3, 0x1
    b lbl_800CEB0C
lbl_800CEA0C:
    srawi r0, r4, 8
    addze. r6, r0
    beq lbl_800CEA28
    rlwinm. r0, r3, 0, 30, 30
    bne lbl_800CEA28
    li r3, 0x1
    b lbl_800CEB0C
lbl_800CEA28:
    cmpwi r6, 0x0
    bne lbl_800CEA40
    clrlwi. r0, r3, 31
    bne lbl_800CEA40
    li r3, 0x1
    b lbl_800CEB0C
lbl_800CEA40:
    mr r3, r4
    mr r6, r7
    li r4, 0x1
    bl sound_play
    b lbl_800CEB08
    lwz r3, lbl_802772E8(r13)
    rlwinm. r0, r3, 0, 29, 29
    beq lbl_800CEA68
    li r3, 0x1
    b lbl_800CEB0C
lbl_800CEA68:
    srawi r0, r4, 8
    addze. r6, r0
    beq lbl_800CEA84
    rlwinm. r0, r3, 0, 30, 30
    bne lbl_800CEA84
    li r3, 0x1
    b lbl_800CEB0C
lbl_800CEA84:
    cmpwi r6, 0x0
    bne lbl_800CEA9C
    clrlwi. r0, r3, 31
    bne lbl_800CEA9C
    li r3, 0x1
    b lbl_800CEB0C
lbl_800CEA9C:
    mr r3, r4
    mr r6, r7
    li r4, 0x2
    bl sound_play
    b lbl_800CEB08
    lwz r3, lbl_802772E8(r13)
    rlwinm. r0, r3, 0, 29, 29
    beq lbl_800CEAC4
    li r3, 0x1
    b lbl_800CEB0C
lbl_800CEAC4:
    srawi r0, r4, 8
    addze. r6, r0
    beq lbl_800CEAE0
    rlwinm. r0, r3, 0, 30, 30
    bne lbl_800CEAE0
    li r3, 0x1
    b lbl_800CEB0C
lbl_800CEAE0:
    cmpwi r6, 0x0
    bne lbl_800CEAF8
    clrlwi. r0, r3, 31
    bne lbl_800CEAF8
    li r3, 0x1
    b lbl_800CEB0C
lbl_800CEAF8:
    mr r3, r4
    mr r6, r7
    li r4, 0x3
    bl sound_play
lbl_800CEB08:
    li r3, 0x1
lbl_800CEB0C:
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800CEB1C() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    bl fn_800D059C
    bl fn_801A7950
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800CEB40() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r4, lbl_80242138@ha
    clrlwi r5, r3, 24
    stw r0, 0x14(r1)
    srawi r0, r3, 8
    slwi r0, r0, 2
    addi r3, r4, lbl_80242138@l
    lwzx r0, r3, r0
    add r5, r5, r0
    clrlwi r3, r5, 16
    bl fn_801A7898
    lwz r0, 0x14(r1)
    li r3, 0x1
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void sound_play() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    lis r7, lbl_80242138@ha
    cmpwi r4, 0x2
    stw r0, 0x24(r1)
    srawi r0, r3, 8
    slwi r0, r0, 2
    addi r7, r7, lbl_80242138@l
    stw r31, 0x1c(r1)
    stw r30, 0x18(r1)
    clrlwi r30, r3, 24
    stw r29, 0x14(r1)
    mr r29, r6
    lwzx r0, r7, r0
    add r30, r30, r0
    beq lbl_800CEC7C
    bge lbl_800CEBD8
    cmpwi r4, 0x0
    beq lbl_800CEBE4
    bge lbl_800CEC30
    b lbl_800CED10
lbl_800CEBD8:
    cmpwi r4, 0x4
    bge lbl_800CED10
    b lbl_800CECC8
lbl_800CEBE4:
    li r0, 0x0
    clrlwi r4, r5, 24
    stw r0, 0x8(r1)
    clrlwi r3, r30, 16
    li r5, 0x40
    li r6, 0x0
    lwz r9, lbl_802772C8(r13)
    li r7, 0x2
    li r8, 0x5b
    li r10, 0x5d
    crclr 6
    bl sndFXStartPara
    mr r31, r3
    clrlwi r4, r30, 16
    bl fn_800D0604
    cmplwi r29, 0x0
    beq lbl_800CED10
    stw r31, 0x0(r29)
    b lbl_800CED10
lbl_800CEC30:
    lwz r0, lbl_802772C4(r13)
    clrlwi r3, r30, 16
    li r4, 0xff
    li r5, 0x40
    stw r0, 0x8(r1)
    li r6, 0x0
    li r7, 0x2
    li r8, 0x5b
    lwz r9, lbl_802772C8(r13)
    li r10, 0x5d
    crclr 6
    bl sndFXStartPara
    mr r31, r3
    clrlwi r4, r30, 16
    bl fn_800D0604
    cmplwi r29, 0x0
    beq lbl_800CED10
    stw r31, 0x0(r29)
    b lbl_800CED10
lbl_800CEC7C:
    li r0, 0x0
    clrlwi r3, r30, 16
    stw r0, 0x8(r1)
    li r4, 0xff
    li r5, 0x40
    li r6, 0x0
    lwz r9, lbl_802772C8(r13)
    li r7, 0x2
    li r8, 0x5b
    li r10, 0x5d
    crclr 6
    bl sndFXStartPara
    mr r31, r3
    clrlwi r4, r30, 16
    bl fn_800D0604
    cmplwi r29, 0x0
    beq lbl_800CED10
    stw r31, 0x0(r29)
    b lbl_800CED10
lbl_800CECC8:
    lwz r0, lbl_802772C4(r13)
    clrlwi r3, r30, 16
    li r4, 0xff
    li r5, 0x40
    stw r0, 0x8(r1)
    li r6, 0x0
    li r7, 0x2
    li r8, 0x5b
    li r9, 0x0
    li r10, 0x5d
    crclr 6
    bl sndFXStartPara
    mr r31, r3
    clrlwi r4, r30, 16
    bl fn_800D0604
    cmplwi r29, 0x0
    beq lbl_800CED10
    stw r31, 0x0(r29)
lbl_800CED10:
    lwz r0, 0x24(r1)
    li r3, 0x1
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void sound_play_b() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    cmpwi r3, 0x3
    stw r0, 0x14(r1)
    beq lbl_800CEDB4
    bge lbl_800CED60
    cmpwi r3, 0x1
    beq lbl_800CEDA4
    bge lbl_800CEDAC
    cmpwi r3, 0x0
    bge lbl_800CED74
    b lbl_800CEDC4
lbl_800CED60:
    cmpwi r3, 0x8
    bge lbl_800CEDC4
    cmpwi r3, 0x5
    bge lbl_800CEDC4
    b lbl_800CEDBC
lbl_800CED74:
    lwz r3, lbl_802772E8(r13)
    rlwinm. r0, r3, 0, 26, 26
    beq lbl_800CED88
    li r3, 0x1
    b lbl_800CEDC8
lbl_800CED88:
    rlwinm. r0, r3, 0, 27, 27
    beq lbl_800CED9C
    mr r3, r4
    bl get_song
    b lbl_800CEDC8
lbl_800CED9C:
    li r3, 0x1
    b lbl_800CEDC8
lbl_800CEDA4:
    bl fn_800CEE08
    b lbl_800CEDC8
lbl_800CEDAC:
    bl fn_800CEDE0
    b lbl_800CEDC8
lbl_800CEDB4:
    bl fn_800CEE30
    b lbl_800CEDC8
lbl_800CEDBC:
    bl fn_800CEDD8
    b lbl_800CEDC8
lbl_800CEDC4:
    li r3, 0x1
lbl_800CEDC8:
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800CEDD8() {
    nofralloc
    li r3, 0x1
    blr
}

asm void fn_800CEDE0() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    li r3, 0x1
    stw r0, 0x14(r1)
    bl fn_800CDBA8
    lwz r0, 0x14(r1)
    li r3, 0x1
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800CEE08() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    li r3, 0x0
    stw r0, 0x14(r1)
    bl fn_800CDBA8
    lwz r0, 0x14(r1)
    li r3, 0x1
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800CEE30() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    bl fn_800CDBA0
    cmplwi r3, 0x0
    bne lbl_800CEE50
    li r3, 0x1
    b lbl_800CEE70
lbl_800CEE50:
    bl fn_800CDBA0
    cmplwi r3, 0x3
    bne lbl_800CEE64
    li r3, 0x0
    b lbl_800CEE70
lbl_800CEE64:
    li r3, 0x0
    bl fn_800CDD1C
    li r3, 0x0
lbl_800CEE70:
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

#else
/* RKO (27/09/26 15:49) — T5.39: C del port de la decisión de lanzar un sonido; sound_play (sndFXStartPara de MusyX), el streaming
 * y la música (get_song) siguen sin portar hasta F8. Sin SOUND_Init la máscara vale 0 y todo se descarta. */
extern gu32 lbl_802772E8;           /* 1 efectos del sistema, 2 efectos de personaje, 4 silencio, 0x10 música, 0x20 sin música */
extern gu32 lbl_80242138[];         /* base de cada banco */
s32 sound_play(s32 snd, s32 mode, u8 vol, s32 extra);
s32 get_song(s32 id);
s32 fn_800CDBA8(u32 st);
u32 fn_800CDBA0(void);
s32 fn_800CDD1C(void* cb);
void fn_800D059C(void);
void fn_801A7950(void);
void fn_801A7898(u16 id);

void fn_800CEB1C(void) {
    fn_800D059C();
    fn_801A7950();
}

s32 fn_800CEB40(s32 snd) {
    fn_801A7898((u16)((u8)snd + lbl_80242138[snd >> 8].v));
    return 1;
}

/* tipo 0/8/9/10: efecto (modos 0-3) si su grupo (banco 0 = sistema) está permitido; 3: streaming (<0 parar) */
s32 sound_play_a(u32 kind, s32 snd, u8 vol, s32 x, s32 extra) {
    s32 mode;
    u32 m;

    (void)x;
    switch (kind) {
    case 0: mode = 0; break;
    case 8: mode = 1; break;
    case 9: mode = 2; break;
    case 10: mode = 3; break;
    case 3:
        if (snd < 0) {
            fn_800CEB1C();
        } else {
            fn_800CEB40(snd);
        }
        return 1;
    default:
        return 1;
    }
    m = lbl_802772E8.v;
    if (m & 4) return 1;
    if (snd / 256 != 0 && !(m & 2)) return 1;
    if (snd / 256 == 0 && !(m & 1)) return 1;
    sound_play(snd, mode, vol, extra);
    return 1;
}

s32 fn_800CEDD8(void) { return 1; }

s32 fn_800CEDE0(void) {
    fn_800CDBA8(1);
    return 1;
}

s32 fn_800CEE08(void) {
    fn_800CDBA8(0);
    return 1;
}

s32 fn_800CEE30(void) {
    if (fn_800CDBA0() == 0) return 1;
    if (fn_800CDBA0() == 3) return 0;
    fn_800CDD1C(NULL);
    return 0;
}

/* tipo 0: música (si no está vetada); 1 parar / 2 reanudar / 3 cortar / 4 nada el streaming */
s32 sound_play_b(s32 kind, s32 id, s32 a, s32 b) {
    (void)a;
    (void)b;
    switch (kind) {
    case 0:
        if (lbl_802772E8.v & 0x20) return 1;
        if (lbl_802772E8.v & 0x10) return get_song(id);
        return 1;
    case 1: return fn_800CEE08();
    case 2: return fn_800CEDE0();
    case 3: return fn_800CEE30();
    case 4: return fn_800CEDD8();
    default: return 1;
    }
}

/* RKO (02/10/26 18:20) — T5.48: lanzar un efecto de MusyX (solo la lógica; sndFXStartPara sigue siendo stub hasta F8). El id es
 * el byte bajo de snd más la base del banco snd >> 8 (lbl_80242138, índice en u32 como el asm). Volumen: vol en el
 * modo 0, 0xFF en el resto; pan 0x40, estudio 0 y dos controladores: 0x5B (lbl_802772C8, 0 en el modo 3) y 0x5D
 * (lbl_802772C4 en los modos 1 y 3, 0 en 0 y 2). Otros modos: nada. La voz se pasa a fn_800D0604 y, si extra (una
 * dirección de consola) no es 0, se guarda allí. Devuelve 1. */
extern gu32 lbl_802772C4;           /* valor del controlador 0x5D */
extern gu32 lbl_802772C8;           /* valor del controlador 0x5B */
u32 sndFXStartPara(u16 fid, u8 vol, u8 pan, u8 studio, u8 nparams, ...);
s32 fn_800D0604(u32 vid, u16 fid);
s32 sound_play(s32 snd, s32 mode, u8 vol, s32 extra) {
    u32 fid = (u32)(snd & 0xFF) + DP(gu32, GADDR(lbl_80242138) + ((u32)(snd >> 8) << 2))->v;
    u32 v;

    switch (mode) {
    case 0:
        v = sndFXStartPara((u16)fid, vol, 0x40, 0, 2, 0x5B, lbl_802772C8.v, 0x5D, 0u);
        break;
    case 1:
        v = sndFXStartPara((u16)fid, 0xFF, 0x40, 0, 2, 0x5B, lbl_802772C8.v, 0x5D, lbl_802772C4.v);
        break;
    case 2:
        v = sndFXStartPara((u16)fid, 0xFF, 0x40, 0, 2, 0x5B, lbl_802772C8.v, 0x5D, 0u);
        break;
    case 3:
        v = sndFXStartPara((u16)fid, 0xFF, 0x40, 0, 2, 0x5B, 0u, 0x5D, lbl_802772C4.v);
        break;
    default:
        return 1;
    }
    fn_800D0604(v, (u16)fid);
    if (extra != 0) DP(gu32, (u32)extra)->v = v;
    return 1;
}
#endif
