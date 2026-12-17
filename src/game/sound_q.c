/* RKO (27/09/26 15:46) — T5.39: trozo sin nombre (0x800CE2DC-0x800CE954, G4NJDA; inicio del sistema de sonido): cola de 64 sonidos con retardo, que se lanzan de uno en uno por frame (sound_play_a/b, MusyX), y máscara de canales. En el DOL, su asm original; en el port, C. */
#include "guest/gmem.h"
#include "game/cxx.h"

EXTERN_C_BEGIN
EXTERN_C_END

#if defined(__MWERKS__)
void fn_800CDB98();
void fn_800CDBA0();
extern u8 jumptable_80210588[];
extern u8 lbl_802261D8[];
extern u8 lbl_80242298[];
extern u8 lbl_802772B0[4];
extern u8 lbl_802772DC[4];
extern u8 lbl_802772E8[8];
void sound_play_a();
void sound_play_b();
void fn_800CE2DC();
void sound_queue_play();
void fn_800CE404();
void sound_queue_add();
void fn_800CE79C();
void fn_800CE7AC();
void fn_800CE7BC();
void fn_800CE7C4();
void fn_800CE7D8();

asm void fn_800CE2DC() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    bl fn_800CDBA0
    cmplwi r3, 0x0
    beq lbl_800CE2F8
    bl fn_800CDB98
lbl_800CE2F8:
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void sound_queue_play() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    lis r4, lbl_80242298@ha
    stw r0, 0x24(r1)
    addi r0, r4, lbl_80242298@l
    stw r31, 0x1c(r1)
    li r31, 0x0
    stw r30, 0x18(r1)
    li r30, 0x0
    stw r29, 0x14(r1)
    mr r29, r0
lbl_800CE334:
    lha r5, 0x0(r29)
    extsh. r0, r5
    beq lbl_800CE3D8
    lha r4, 0x6(r29)
    cmpwi r4, 0x0
    beq lbl_800CE358
    subi r0, r4, 0x1
    sth r0, 0x6(r29)
    b lbl_800CE3D8
lbl_800CE358:
    rlwinm r0, r5, 0, 20, 23
    cmpwi r0, 0x300
    beq lbl_800CE398
    bge lbl_800CE3BC
    cmpwi r0, 0x200
    beq lbl_800CE374
    b lbl_800CE3BC
lbl_800CE374:
    cmpwi r30, 0x0
    bne lbl_800CE3D8
    lha r4, 0x2(r29)
    clrlwi r3, r5, 24
    li r5, 0x0
    li r6, 0x0
    addi r30, r30, 0x1
    bl sound_play_b
    b lbl_800CE3BC
lbl_800CE398:
    cmpwi r30, 0x0
    bne lbl_800CE3D8
    clrlwi r3, r5, 24
    lha r4, 0x2(r29)
    lha r5, 0x8(r29)
    li r6, 0x0
    lwz r7, 0x10(r29)
    addi r30, r30, 0x1
    bl sound_play_a
lbl_800CE3BC:
    cmpwi r3, 0x0
    beq lbl_800CE3D8
    lwz r4, lbl_802772B0(r13)
    li r0, 0x0
    sth r0, 0x0(r29)
    subi r0, r4, 0x1
    stw r0, lbl_802772B0(r13)
lbl_800CE3D8:
    addi r31, r31, 0x1
    addi r29, r29, 0x14
    cmpwi r31, 0x40
    blt lbl_800CE334
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_800CE404() {
    nofralloc
    lis r3, lbl_80242298@ha
    li r4, 0x0
    li r0, 0x2
    stw r4, lbl_802772B0(r13)
    addi r3, r3, lbl_80242298@l
    mtctr r0
lbl_800CE41C:
    sth r4, 0x0(r3)
    sth r4, 0x14(r3)
    sth r4, 0x28(r3)
    sth r4, 0x3c(r3)
    sth r4, 0x50(r3)
    sth r4, 0x64(r3)
    sth r4, 0x78(r3)
    sth r4, 0x8c(r3)
    sth r4, 0xa0(r3)
    sth r4, 0xb4(r3)
    sth r4, 0xc8(r3)
    sth r4, 0xdc(r3)
    sth r4, 0xf0(r3)
    sth r4, 0x104(r3)
    sth r4, 0x118(r3)
    sth r4, 0x12c(r3)
    sth r4, 0x140(r3)
    sth r4, 0x154(r3)
    sth r4, 0x168(r3)
    sth r4, 0x17c(r3)
    sth r4, 0x190(r3)
    sth r4, 0x1a4(r3)
    sth r4, 0x1b8(r3)
    sth r4, 0x1cc(r3)
    sth r4, 0x1e0(r3)
    sth r4, 0x1f4(r3)
    sth r4, 0x208(r3)
    sth r4, 0x21c(r3)
    sth r4, 0x230(r3)
    sth r4, 0x244(r3)
    sth r4, 0x258(r3)
    sth r4, 0x26c(r3)
    addi r3, r3, 0x280
    bdnz lbl_800CE41C
    blr
}

asm void sound_queue_add() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    cmpwi r5, 0x7f00
    stw r0, 0x14(r1)
    bne lbl_800CE5CC
    rlwinm r0, r4, 0, 16, 23
    cmpwi r0, 0x800
    beq lbl_800CE5C0
    bge lbl_800CE514
    cmpwi r0, 0x400
    beq lbl_800CE5C8
    bge lbl_800CE4FC
    cmpwi r0, 0x200
    beq lbl_800CE5C8
    bge lbl_800CE4F0
    cmpwi r0, 0x0
    beq lbl_800CE5C8
    b lbl_800CE5C8
lbl_800CE4F0:
    cmpwi r0, 0x300
    beq lbl_800CE55C
    b lbl_800CE5C8
lbl_800CE4FC:
    cmpwi r0, 0x700
    beq lbl_800CE5C0
    bge lbl_800CE5C8
    cmpwi r0, 0x500
    beq lbl_800CE5C8
    b lbl_800CE5C8
lbl_800CE514:
    cmpwi r0, 0xc00
    beq lbl_800CE5C0
    bge lbl_800CE544
    cmpwi r0, 0xa00
    beq lbl_800CE5C0
    bge lbl_800CE538
    cmpwi r0, 0x900
    beq lbl_800CE5C0
    b lbl_800CE5C8
lbl_800CE538:
    cmpwi r0, 0xb00
    beq lbl_800CE5C0
    b lbl_800CE5C8
lbl_800CE544:
    cmpwi r0, 0xe00
    beq lbl_800CE5C0
    bge lbl_800CE5C8
    cmpwi r0, 0xd00
    beq lbl_800CE5C0
    b lbl_800CE5C8
lbl_800CE55C:
    lis r5, lbl_802261D8@ha
    addi r5, r5, lbl_802261D8@l
    lwz r0, 0x80(r5)
    cmpwi r0, 0xd
    bge lbl_800CE588
    cmpwi r0, 0x9
    beq lbl_800CE5A0
    bge lbl_800CE5B8
    cmpwi r0, 0x1
    beq lbl_800CE5A0
    b lbl_800CE5B8
lbl_800CE588:
    cmpwi r0, 0x20
    beq lbl_800CE5B0
    bge lbl_800CE5B8
    cmpwi r0, 0xf
    bge lbl_800CE5B8
    b lbl_800CE5A8
lbl_800CE5A0:
    li r5, 0x50
    b lbl_800CE5CC
lbl_800CE5A8:
    li r5, 0x40
    b lbl_800CE5CC
lbl_800CE5B0:
    li r5, 0x60
    b lbl_800CE5CC
lbl_800CE5B8:
    li r5, 0x7f
    b lbl_800CE5CC
lbl_800CE5C0:
    li r5, 0x7f
    b lbl_800CE5CC
lbl_800CE5C8:
    li r5, 0x7f
lbl_800CE5CC:
    clrlwi. r0, r3, 24
    bne lbl_800CE5E4
    cmpwi r4, 0x0
    bge lbl_800CE5E4
    li r3, 0x0
    b lbl_800CE78C
lbl_800CE5E4:
    cmpwi r3, 0x0
    bne lbl_800CE5F4
    bl fn_800CE404
    b lbl_800CE788
lbl_800CE5F4:
    rlwinm. r0, r3, 0, 19, 19
    beq lbl_800CE6DC
    lis r5, lbl_80242298@ha
    li r0, 0x10
    addi r5, r5, lbl_80242298@l
    clrlwi r6, r3, 20
    mr r7, r5
    li r8, 0x0
    li r5, 0x0
    mtctr r0
lbl_800CE61C:
    lha r0, 0x0(r7)
    clrlwi r0, r0, 20
    cmpw r0, r6
    bne lbl_800CE648
    lha r0, 0x2(r7)
    cmpw r0, r4
    bne lbl_800CE648
    lwz r3, lbl_802772B0(r13)
    sth r5, 0x0(r7)
    subi r0, r3, 0x1
    stw r0, lbl_802772B0(r13)
lbl_800CE648:
    lhau r0, 0x14(r7)
    clrlwi r0, r0, 20
    cmpw r0, r6
    bne lbl_800CE674
    lha r0, 0x2(r7)
    cmpw r0, r4
    bne lbl_800CE674
    lwz r3, lbl_802772B0(r13)
    sth r5, 0x0(r7)
    subi r0, r3, 0x1
    stw r0, lbl_802772B0(r13)
lbl_800CE674:
    lhau r0, 0x14(r7)
    clrlwi r0, r0, 20
    cmpw r0, r6
    bne lbl_800CE6A0
    lha r0, 0x2(r7)
    cmpw r0, r4
    bne lbl_800CE6A0
    lwz r3, lbl_802772B0(r13)
    sth r5, 0x0(r7)
    subi r0, r3, 0x1
    stw r0, lbl_802772B0(r13)
lbl_800CE6A0:
    lhau r0, 0x14(r7)
    clrlwi r0, r0, 20
    cmpw r0, r6
    bne lbl_800CE6CC
    lha r0, 0x2(r7)
    cmpw r0, r4
    bne lbl_800CE6CC
    lwz r3, lbl_802772B0(r13)
    sth r5, 0x0(r7)
    subi r0, r3, 0x1
    stw r0, lbl_802772B0(r13)
lbl_800CE6CC:
    addi r8, r8, 0x3
    addi r7, r7, 0x14
    bdnz lbl_800CE61C
    b lbl_800CE788
lbl_800CE6DC:
    lwz r0, lbl_802772B0(r13)
    cmpwi r0, 0x40
    bge lbl_800CE788
    lis r8, lbl_80242298@ha
    li r0, 0x8
    addi r8, r8, lbl_80242298@l
    li r9, 0x0
    mtctr r0
lbl_800CE6FC:
    lha r0, 0x0(r8)
    cmpwi r0, 0x0
    beq lbl_800CE768
    lhau r0, 0x14(r8)
    cmpwi r0, 0x0
    beq lbl_800CE768
    lhau r0, 0x14(r8)
    cmpwi r0, 0x0
    beq lbl_800CE768
    lhau r0, 0x14(r8)
    cmpwi r0, 0x0
    beq lbl_800CE768
    lhau r0, 0x14(r8)
    cmpwi r0, 0x0
    beq lbl_800CE768
    lhau r0, 0x14(r8)
    cmpwi r0, 0x0
    beq lbl_800CE768
    lhau r0, 0x14(r8)
    cmpwi r0, 0x0
    beq lbl_800CE768
    lhau r0, 0x14(r8)
    cmpwi r0, 0x0
    beq lbl_800CE768
    addi r9, r9, 0x7
    addi r8, r8, 0x14
    bdnz lbl_800CE6FC
lbl_800CE768:
    sth r3, 0x0(r8)
    lwz r3, lbl_802772B0(r13)
    sth r4, 0x2(r8)
    addi r0, r3, 0x1
    sth r6, 0x6(r8)
    sth r5, 0x8(r8)
    stw r7, 0x10(r8)
    stw r0, lbl_802772B0(r13)
lbl_800CE788:
    li r3, 0x1
lbl_800CE78C:
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800CE79C() {
    nofralloc
    lwz r4, lbl_802772E8(r13)
    andc r3, r4, r3
    stw r3, lbl_802772E8(r13)
    blr
}

asm void fn_800CE7AC() {
    nofralloc
    lwz r0, lbl_802772E8(r13)
    or r3, r0, r3
    stw r3, lbl_802772E8(r13)
    blr
}

asm void fn_800CE7BC() {
    nofralloc
    stw r3, lbl_802772E8(r13)
    blr
}

asm void fn_800CE7C4() {
    nofralloc
    lwz r0, lbl_802772DC(r13)
    subf r0, r3, r0
    cntlzw r0, r0
    srwi r3, r0, 5
    blr
}

asm void fn_800CE7D8() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    cmplwi r3, 0x20
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    bgt lbl_800CE908
    lis r4, jumptable_80210588@ha
    slwi r0, r3, 2
    addi r3, r4, jumptable_80210588@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    li r31, 0x28
    b lbl_800CE90C
    li r31, 0x29
    b lbl_800CE90C
    li r31, 0x2a
    b lbl_800CE90C
    li r31, 0x2b
    b lbl_800CE90C
    li r31, 0x2c
    b lbl_800CE90C
    li r31, 0x2d
    b lbl_800CE90C
    li r31, 0x2e
    b lbl_800CE90C
    li r31, 0x2f
    b lbl_800CE90C
    li r31, 0x30
    b lbl_800CE90C
    li r31, 0x31
    b lbl_800CE90C
    li r31, 0x32
    b lbl_800CE90C
    li r31, 0x33
    b lbl_800CE90C
    li r31, 0x34
    b lbl_800CE90C
    li r31, 0x35
    b lbl_800CE90C
    li r31, 0x36
    b lbl_800CE90C
    li r31, 0x37
    b lbl_800CE90C
    li r31, 0x38
    b lbl_800CE90C
    li r31, 0x39
    b lbl_800CE90C
    li r31, 0x3a
    b lbl_800CE90C
    li r31, 0x3b
    b lbl_800CE90C
    li r31, 0x3c
    b lbl_800CE90C
    li r31, 0x3d
    b lbl_800CE90C
    li r31, 0x3e
    b lbl_800CE90C
    li r31, 0x3f
    b lbl_800CE90C
    li r31, 0x40
    b lbl_800CE90C
    li r31, 0x41
    b lbl_800CE90C
    li r31, 0x42
    b lbl_800CE90C
    li r31, 0x43
    b lbl_800CE90C
    li r31, 0x44
    b lbl_800CE90C
    li r31, 0x45
    b lbl_800CE90C
    li r31, 0x46
    b lbl_800CE90C
    li r31, 0x47
    b lbl_800CE90C
lbl_800CE908:
    li r31, 0x28
lbl_800CE90C:
    mr r4, r31
    li r3, 0x203
    li r5, 0x0
    li r6, 0x0
    li r7, 0x0
    bl sound_queue_add
    mr r4, r31
    li r3, 0x200
    li r5, 0x0
    li r6, 0x0
    li r7, 0x0
    bl sound_queue_add
    lwz r0, 0x14(r1)
    li r3, 0x1
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

#else
/* RKO (27/09/26 15:47) — T5.39: C del port de la cola de sonido. Lanzar el sonido (sound_play_a/b, MusyX) sigue sin portar (F8). */
/* entrada (0x14 B): +0 id (bits 8-11 tipo: 2 = efecto, 3 = voz; 0 = libre), +2 sonido, +6 retardo en frames,
 * +8 volumen, +0x10 extra */
typedef struct DISC_STRUCT SoundQ {
    s16 id;
    s16 snd;
    u8 pad4[2];
    s16 delay;
    s16 vol;
    u8 padA[6];
    s32 extra;
} SoundQ;
GMEM_ASSERT_SIZE(SoundQ, 0x14);

extern SoundQ lbl_80242298[64];
extern gs32 lbl_802772B0;           /* entradas ocupadas */
extern gu32 lbl_802772E8;           /* máscara de canales */
extern gs32 lbl_802772DC;
extern u8 lbl_802261D8[];           /* +0x80: escenario */
u32 fn_800CDBA0(void);
void* fn_800CDB98(void);
s32 sound_play_a(u8 snd, s16 id, s16 vol, s32 x, s32 extra);
s32 sound_play_b(u8 snd, s16 id, s32 a, s32 b);

void fn_800CE2DC(void) {
    if (fn_800CDBA0() != 0) fn_800CDB98();
}

/* lanza como mucho un sonido por frame; los que tienen retardo lo descuentan. `r` imita al registro r3 del original,
 * que conserva el último resultado (o el argumento) para las entradas de otro tipo */
void sound_queue_play(s32 r) {
    s32 i, played = 0;

    for (i = 0; i < 64; i++) {
        SoundQ* e = &lbl_80242298[i];
        s32 kind;

        if (e->id == 0) continue;
        if (e->delay != 0) {
            e->delay--;
            continue;
        }
        kind = e->id & 0xF00;
        if (kind == 0x200) {
            if (played != 0) continue;
            played++;
            r = sound_play_b((u8)e->id, e->snd, 0, 0);
        } else if (kind == 0x300) {
            if (played != 0) continue;
            played++;
            r = sound_play_a((u8)e->id, e->snd, e->vol, 0, e->extra);
        }
        if (r != 0) {
            e->id = 0;
            lbl_802772B0.v--;
        }
    }
}

void fn_800CE404(void) {
    s32 i;

    lbl_802772B0.v = 0;
    for (i = 0; i < 64; i++) lbl_80242298[i].id = 0;
}

/* id 0 vacía la cola; id | 0x1000 quita las entradas (id, snd); si no, encola. vol 0x7F00 = según el tipo (las voces,
 * según el escenario) */
s32 sound_queue_add(s32 id, s32 snd, s32 vol, s32 delay, s32 extra) {
    if (vol == 0x7F00) {
        vol = 0x7F;
        if ((snd & 0xFF00) == 0x300) {
            s32 st = ((gs32*)(lbl_802261D8 + 0x80))->v;

            if (st == 1 || st == 9) {
                vol = 0x50;
            } else if (st == 0xD || st == 0xE) {
                vol = 0x40;
            } else if (st == 0x20) {
                vol = 0x60;
            }
        }
    }
    if ((u8)id == 0 && snd < 0) return 0;
    if (id == 0) {
        fn_800CE404();
    } else if (id & 0x1000) {
        s32 i, k = id & 0xFFF;

        for (i = 0; i < 64; i++) {
            SoundQ* e = &lbl_80242298[i];

            if ((e->id & 0xFFF) == k && e->snd == snd) {
                e->id = 0;
                lbl_802772B0.v--;
            }
        }
    } else if (lbl_802772B0.v < 0x40) {
        s32 i;
        SoundQ* e;

        for (i = 0; i < 64; i++) {
            if (lbl_80242298[i].id == 0) break;
        }
        e = &lbl_80242298[i];   /* sin hueco: justo detrás de la tabla, como el original */
        e->id = (s16)id;
        e->snd = (s16)snd;
        e->delay = (s16)delay;
        e->vol = (s16)vol;
        e->extra = extra;
        lbl_802772B0.v++;
    }
    return 1;
}

void fn_800CE79C(u32 m) { lbl_802772E8.v &= ~m; }
void fn_800CE7AC(u32 m) { lbl_802772E8.v |= m; }
void fn_800CE7BC(u32 m) { lbl_802772E8.v = m; }
s32 fn_800CE7C4(s32 x) { return x == lbl_802772DC.v; }

/* sonido de la pista n (1-32 → 0x28-0x47): quita el anterior y lo encola */
s32 fn_800CE7D8(u32 n) {
    s16 s = (n >= 1 && n <= 32) ? (s16)(0x27 + n) : 0x28;

    sound_queue_add(0x203, s, 0, 0, 0);
    sound_queue_add(0x200, s, 0, 0, 0);
    return 1;
}
#endif
