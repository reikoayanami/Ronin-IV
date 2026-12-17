/* RKO (27/09/26 10:55) — T5.22: game/chr_init.c (0x800558AC-0x8005633C, G4NJDA; + chr_p_init, que va detrás del final
 * que daba el mapa). Alta de personajes/objetos: cada variante construye «chr/<nombre>/0000», carga ese script SEQ con
 * seq_init (tarea TCGSEQ, prioridad 13), toma como struct chr_p su zona global (0xA08 B), lo pone a cero, lo apunta en
 * GameCfg.chr[slot] y lo inicializa. Las variantes difieren en de dónde salen los datos (PlayerCfg, parámetros, equipo).
 * La caché de objetos se marca por slot (fn_80070158) mientras se carga. C en el DOL. */
#include "game/chr.h"
#include "game/sdk.h"
#include "game/tcgseq.h"

EXTERN_C_BEGIN
extern char lbl_80278CA8[4];          /* "" (extensión) */
extern gf32 lbl_80278C54;              /* multiplicadores de la vida */
extern gf32 lbl_80278CAC;
extern gf32 lbl_80278CB0;
extern gf64 lbl_80278C28;               /* 4503601774854144.0 (conversión int → float) */
void file_sprintf_concat(char* dst, u32 kind, int idx, int a, int b, char* ext);
u32 fn_80070158(u32 flags);
EXTERN_C_END

#define CHRP_OF(t) DP(ChrP, DP(SREG_T, (t)->seq.reg)->r[0x14])

static inline void chr_cache_mode(int slot) {
    switch (slot) {
    case 0:
        fn_80070158(0x04002000);
        break;
    case 1:
        fn_80070158(0x08002000);
        break;
    case 2:
        fn_80070158(0x10002000);
        break;
    case 3:
        fn_80070158(0x20002000);
        break;
    case 4:
        fn_80070158(0x40002000);
        break;
    case 5:
        fn_80070158(0x80002000);
        break;
    default:
        fn_80070158(0x2000);
        break;
    }
}

#define CHR_SCALE_HP(c, flags154)          \
    do {                                   \
        f32 f_ = lbl_80278C54.v;             \
        if ((flags154) & 0x80) {           \
            f_ += lbl_80278CAC.v;            \
        }                                  \
        if ((flags154) & 0x100) {          \
            f_ += lbl_80278CB0.v;            \
        }                                  \
        if ((flags154) & 0x200) {          \
            f_ += lbl_80278C54.v;            \
        }                                  \
        (c)->hp = (f32)(c)->hp * f_;       \
    } while (0)

/* RKO (27/09/26 13:15) — T5.29: chr_init (0x8005564C; la TU empieza aquí, como sospechábamos en T5.22): reinicia el estado de un
 * personaje al empezar (o reanudar, reset != 0) un combate: flags, vida/chakra, físicas, modelo, contadores. En el DOL,
 * su asm original; en el port, C (las funciones de combate a las que llama siguen sin portar). */
EXTERN_C_BEGIN
void chr_init(ChrP* c, s32 reset);
EXTERN_C_END
#if defined(__MWERKS__)
extern gf32 lbl_80278C00;
void fn_8001ADA4();
void fn_80042AC4();
void fn_80017FCC();
void chr_reset_health_block_chakra();
void fn_8003A0D0();
void fn_8002C868();
void set_start_string_offset();
void set_active_throws();
void fn_800E1438();
void reset_chr_physics();
void transform_chr_model();
void fn_8009FD8C();
void fn_800E3418();
asm void chr_init(ChrP* c, s32 reset) {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    mr. r31, r4
    stw r30, 0x18(r1)
    mr r30, r3
    bne lbl_80055678
    li r0, 0x0
    stw r0, 0x24(r30)
    b lbl_80055684
lbl_80055678:
    li r4, 0x0
    li r5, 0x0
    bl fn_8001ADA4
lbl_80055684:
    lis r3, 0x65a0
    lwz r4, 0x0(r30)
    addi r0, r3, 0x6007
    mr r3, r30
    and r0, r4, r0
    mr r4, r31
    stw r0, 0x0(r30)
    bl fn_80042AC4
    mr r3, r30
    mr r4, r31
    bl fn_80017FCC
    mr r3, r30
    mr r4, r31
    bl chr_reset_health_block_chakra
    mr r3, r30
    mr r4, r31
    bl fn_8003A0D0
    mr r3, r30
    mr r4, r31
    bl fn_8002C868
    lwz r0, 0x0(r30)
    rlwinm. r0, r0, 0, 29, 29
    bne lbl_80055754
    mr r3, r30
    li r4, 0x0
    bl set_start_string_offset
    mr r3, r30
    li r4, 0x0
    bl set_active_throws
    li r0, 0x0
    lfs f0, lbl_80278C54(r2)
    stw r0, 0x28(r30)
    stw r0, 0x2c(r30)
    stfs f0, 0x2c4(r30)
    lwz r0, 0xc(r30)
    cmpwi r0, 0x0
    bne lbl_80055754
    lwz r0, 0x0(r30)
    rlwinm. r0, r0, 0, 7, 7
    bne lbl_80055754
    lis r3, lbl_802261D8@ha
    addi r3, r3, lbl_802261D8@l
    lwz r0, 0x14(r3)
    cmpwi r0, 0xc
    beq lbl_8005574C
    cmpwi r0, 0xd
    beq lbl_8005574C
    lwz r0, 0x8(r3)
    rlwinm. r0, r0, 0, 1, 1
    beq lbl_80055754
lbl_8005574C:
    mr r3, r30
    bl fn_800E1438
lbl_80055754:
    mr r3, r30
    mr r4, r31
    bl reset_chr_physics
    mr r3, r30
    li r4, -0x1
    bl transform_chr_model
    lis r3, lbl_802261D8@ha
    lwz r4, 0x2c(r30)
    addi r3, r3, lbl_802261D8@l
    lwz r0, 0xa4(r3)
    addi r3, r4, 0x1
    cmpw r3, r0
    blt lbl_80055794
    lwz r0, 0x0(r30)
    ori r0, r0, 0x4000
    stw r0, 0x0(r30)
lbl_80055794:
    lfs f0, lbl_80278C00(r2)
    li r3, -0x1
    li r0, 0x0
    cmpwi r31, 0x0
    stfs f0, 0x118(r30)
    stfs f0, 0x11c(r30)
    stfs f0, 0x120(r30)
    stw r3, 0x818(r30)
    stw r3, 0x81c(r30)
    stw r3, 0x820(r30)
    stw r3, 0x824(r30)
    stw r3, 0x828(r30)
    stw r3, 0x82c(r30)
    stw r3, 0x830(r30)
    stw r3, 0x834(r30)
    stw r3, 0x838(r30)
    stw r0, 0x83c(r30)
    stw r3, 0x840(r30)
    stw r0, 0x868(r30)
    stw r0, 0x86c(r30)
    stw r0, 0x870(r30)
    stw r0, 0x888(r30)
    bne lbl_800557F4
    stw r0, 0x8c8(r30)
lbl_800557F4:
    li r0, 0x0
    addi r3, r30, 0x988
    stw r0, 0x984(r30)
    li r4, 0x0
    li r5, 0x1c
    stw r0, 0x9dc(r30)
    bl memset
    lwz r0, 0x984(r30)
    addi r4, r1, 0x8
    stw r0, 0x8(r1)
    lwz r3, 0x110(r30)
    bl fn_8009FD8C
    li r0, 0x0
    stw r0, 0x954(r30)
    stw r0, 0x958(r30)
    stw r0, 0x964(r30)
    stw r0, 0x968(r30)
    stw r0, 0x95c(r30)
    stw r0, 0x960(r30)
    stw r0, 0x9e4(r30)
    lwz r3, 0x4(r30)
    bl fn_800E3418
    lwz r3, 0x110(r30)
    cmplwi r3, 0x0
    beq lbl_8005585C
    stw r30, 0x128(r3)
lbl_8005585C:
    lwz r3, 0x110(r30)
    lwz r3, 0x124(r3)
    cmplwi r3, 0x0
    beq lbl_80055870
    stw r30, 0x128(r3)
lbl_80055870:
    lwz r0, 0x134(r30)
    rlwinm r0, r0, 0, 24, 22
    stw r0, 0x134(r30)
    lwz r0, 0x0(r30)
    rlwinm r0, r0, 0, 19, 17
    stw r0, 0x0(r30)
    lwz r0, 0x0(r30)
    ori r0, r0, 0x4
    stw r0, 0x0(r30)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r0, 0x24(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}
#else
extern gf32 lbl_80278C00;
/* RKO (10/10/26 08:16) — T5.58: fn_8001ADA4 (chr_form.c) recibe el chr y solo lee r3; el asm le deja r3 = c (r4 y r5
 * a 0 no los lee nadie). Con (0, 0) el port escribía en 0x148 (tools/protoxtu.py). */
void fn_8001ADA4(u8* c);
void fn_80042AC4(ChrP* c, s32 reset);
void fn_80017FCC(ChrP* c, s32 reset);
void chr_reset_health_block_chakra(ChrP* c, s32 reset);
void fn_8003A0D0(ChrP* c, s32 reset);
void fn_8002C868(ChrP* c, s32 reset);
void set_start_string_offset(ChrP* c, int x);
void set_active_throws(ChrP* c, int x);
void fn_800E1438(ChrP* c);
void reset_chr_physics(ChrP* c, s32 reset);
void transform_chr_model(ChrP* c, int x);
void fn_8009FD8C(void* model, void* v);
void fn_800E3418(u32 x);
#define CU32(o) (((gu32*)((u8*)c + (o)))->v)
#define CS32(o) (((gs32*)((u8*)c + (o)))->v)
#define CF32(o) (((gf32*)((u8*)c + (o)))->v)
#define GCFG(o) (((gu32*)(lbl_802261D8_bytes + (o)))->v)

void chr_init(ChrP* c, s32 reset) {
    u8* lbl_802261D8_bytes = (u8*)&lbl_802261D8;
    u8* model;
    gu32 tmp;
    int i;

    if (reset == 0) {
        CU32(0x24) = 0;
    } else {
        fn_8001ADA4((u8*)c);
    }
    CU32(0x0) &= 0x65A06007;
    fn_80042AC4(c, reset);
    fn_80017FCC(c, reset);
    chr_reset_health_block_chakra(c, reset);
    fn_8003A0D0(c, reset);
    fn_8002C868(c, reset);
    if (!(CU32(0x0) & 4)) {
        set_start_string_offset(c, 0);
        set_active_throws(c, 0);
        CU32(0x28) = 0;
        CU32(0x2C) = 0;
        CF32(0x2C4) = lbl_80278C54.v;
        if (CS32(0xC) == 0 && !(CU32(0x0) & 0x01000000) &&
            ((s32)GCFG(0x14) == 0xC || (s32)GCFG(0x14) == 0xD || (GCFG(0x8) & 0x40000000))) {
            fn_800E1438(c);
        }
    }
    reset_chr_physics(c, reset);
    transform_chr_model(c, -1);
    if (CS32(0x2C) + 1 >= (s32)GCFG(0xA4)) {
        CU32(0x0) |= 0x4000;
    }
    CF32(0x118) = lbl_80278C00.v;
    CF32(0x11C) = lbl_80278C00.v;
    CF32(0x120) = lbl_80278C00.v;
    for (i = 0x818; i <= 0x838; i += 4) {
        CS32(i) = -1;
    }
    CU32(0x83C) = 0;
    CS32(0x840) = -1;
    CU32(0x868) = 0;
    CU32(0x86C) = 0;
    CU32(0x870) = 0;
    CU32(0x888) = 0;
    if (reset == 0) {
        CU32(0x8C8) = 0;
    }
    CU32(0x984) = 0;
    CU32(0x9DC) = 0;
    memset((u8*)c + 0x988, 0, 0x1C);
    tmp.v = CU32(0x984);
    fn_8009FD8C(DP(void, CU32(0x110)), &tmp);
    CU32(0x954) = 0;
    CU32(0x958) = 0;
    CU32(0x964) = 0;
    CU32(0x968) = 0;
    CU32(0x95C) = 0;
    CU32(0x960) = 0;
    CU32(0x9E4) = 0;
    fn_800E3418(CU32(0x4));
    model = DP(u8, CU32(0x110));
    if (model != NULL) {
        ((gu32*)(model + 0x128))->v = GADDR(c);
    }
    model = DP(u8, ((gu32*)(DP(u8, CU32(0x110)) + 0x124))->v);
    if (model != NULL) {
        ((gu32*)(model + 0x128))->v = GADDR(c);
    }
    CU32(0x134) &= ~0x100;
    CU32(0x0) &= ~0x2000;
    CU32(0x0) |= 4;
}
#undef CU32
#undef CS32
#undef CF32
#undef GCFG
#endif

#if defined(__MWERKS__)
/* NONMATCHING en C (T5.22): el escalado de la vida reutiliza la constante 1.0 en vez de recargarla, más
 * registros (¿la TU real empieza antes? la constante está en el .sdata2 del código anterior). El DOL usa el asm
 * original; el port, el C. */
asm ChrP* chr_init_dummy_team(PlayerCfg* pl, s32 unk10, u32 flags, u32 flags154, s32 unk980, s32 x) {
    nofralloc
    stwu r1, -0x140(r1)
    mflr r0
    stw r0, 0x144(r1)
    stmw r24, 0x120(r1)
    mr r27, r5
    mr r26, r4
    mr r28, r6
    mr r29, r7
    mr r30, r8
    mr r25, r3
    li r4, 0x1
    li r6, 0x0
    li r7, 0x0
    la r8, lbl_80278CA8(r2)
    lha r5, 0xa(r3)
    addi r3, r1, 0x8
    bl file_sprintf_concat
    lha r0, 0xa(r25)
    cmpwi r0, 0x0
    bne lbl_80055904
    li r3, 0x0
    b lbl_80055AAC
lbl_80055904:
    lha r0, 0x4(r25)
    cmpwi r0, 0x3
    beq lbl_8005596C
    bge lbl_8005592C
    cmpwi r0, 0x1
    beq lbl_8005594C
    bge lbl_8005595C
    cmpwi r0, 0x0
    bge lbl_8005593C
    b lbl_8005599C
lbl_8005592C:
    cmpwi r0, 0x5
    beq lbl_8005598C
    bge lbl_8005599C
    b lbl_8005597C
lbl_8005593C:
    lis r3, 0x400
    addi r3, r3, 0x2000
    bl fn_80070158
    b lbl_800559A4
lbl_8005594C:
    lis r3, 0x800
    addi r3, r3, 0x2000
    bl fn_80070158
    b lbl_800559A4
lbl_8005595C:
    lis r3, 0x1000
    addi r3, r3, 0x2000
    bl fn_80070158
    b lbl_800559A4
lbl_8005596C:
    lis r3, 0x2000
    addi r3, r3, 0x2000
    bl fn_80070158
    b lbl_800559A4
lbl_8005597C:
    lis r3, 0x4000
    addi r3, r3, 0x2000
    bl fn_80070158
    b lbl_800559A4
lbl_8005598C:
    lis r3, 0x8000
    addi r3, r3, 0x2000
    bl fn_80070158
    b lbl_800559A4
lbl_8005599C:
    li r3, 0x2000
    bl fn_80070158
lbl_800559A4:
    addi r3, r1, 0x8
    li r4, 0xd
    li r5, 0x0
    bl seq_init
    mr r0, r3
    li r3, 0x0
    mr r24, r0
    bl fn_80070158
    cmplwi r24, 0x0
    bne lbl_800559D4
    li r3, 0x0
    b lbl_80055AAC
lbl_800559D4:
    lwz r3, 0x1c(r24)
    li r4, 0x0
    li r5, 0xa08
    lwz r31, 0x50(r3)
    mr r3, r31
    bl memset
    lha r0, 0x4(r25)
    lis r3, lbl_802261D8@ha
    addi r5, r3, lbl_802261D8@l
    mr r3, r31
    slwi r0, r0, 2
    mr r4, r25
    add r6, r5, r0
    mr r5, r24
    stw r31, 0x2220(r6)
    mr r6, r30
    stw r31, 0x34(r25)
    bl chr_p_init
    stw r26, 0x10(r31)
    rlwinm. r0, r28, 0, 24, 24
    lfs f2, lbl_80278C54(r2)
    sth r26, 0xe(r25)
    beq lbl_80055A38
    lfs f0, lbl_80278CAC(r2)
    fadds f2, f2, f0
lbl_80055A38:
    rlwinm. r0, r28, 0, 23, 23
    beq lbl_80055A48
    lfs f0, lbl_80278CB0(r2)
    fadds f2, f2, f0
lbl_80055A48:
    rlwinm. r0, r28, 0, 22, 22
    beq lbl_80055A58
    lfs f0, lbl_80278C54(r2)
    fadds f2, f2, f0
lbl_80055A58:
    lwz r4, 0x30(r31)
    lis r0, 0x4330
    stw r0, 0x108(r1)
    mr r3, r31
    xoris r0, r4, 0x8000
    lfd f1, lbl_80278C28(r2)
    stw r0, 0x10c(r1)
    lfd f0, 0x108(r1)
    fsubs f0, f0, f1
    fmuls f0, f0, f2
    fctiwz f0, f0
    stfd f0, 0x110(r1)
    lwz r0, 0x114(r1)
    stw r0, 0x30(r31)
    stw r29, 0x980(r31)
    lwz r0, 0x0(r31)
    or r0, r0, r27
    stw r0, 0x0(r31)
    lwz r0, 0x154(r31)
    or r0, r0, r28
    stw r0, 0x154(r31)
lbl_80055AAC:
    lmw r24, 0x120(r1)
    lwz r0, 0x144(r1)
    mtlr r0
    addi r1, r1, 0x140
    blr
}
#else
ChrP* chr_init_dummy_team(PlayerCfg* pl, s32 unk10, u32 flags, u32 flags154, s32 unk980, s32 x) {
    char buf[0x100];
    _TCGSEQ_TASK* t;
    ChrP* c;

    file_sprintf_concat(buf, 1, pl->chr, 0, 0, lbl_80278CA8);
    if (pl->chr == 0) {
        return NULL;
    }
    chr_cache_mode(pl->slot);
    t = seq_init(buf, 0xD, 0);
    fn_80070158(0);
    if (t == NULL) {
        return NULL;
    }
    c = CHRP_OF(t);
    memset(c, 0, sizeof(ChrP));
    CHR_SLOT(pl->slot) = GADDR(c);
    DP_SET(pl->chrp, c);
    chr_p_init(c, pl, t, x);
    c->unk10 = unk10;
    pl->unkE = unk10;
    CHR_SCALE_HP(c, flags154);
    c->unk980 = unk980;
    c->flags |= flags;
    c->flags154 |= flags154;
    return c;
}
#endif

#if defined(__MWERKS__)
/* NONMATCHING en C (T5.22): el escalado de la vida reutiliza la constante 1.0 en vez de recargarla, más
 * registros (¿la TU real empieza antes? la constante está en el .sdata2 del código anterior). El DOL usa el asm
 * original; el port, el C. */
asm ChrP* chr_init_static(s32 slot, s32 unk10, s32 chr, s32 unk20, s32 unk124, s32 hp, u32 flags, u32 flags154, s32 unk980,
                      s32 unkC) {
    nofralloc
    stwu r1, -0x150(r1)
    mflr r0
    stw r0, 0x154(r1)
    stmw r19, 0x11c(r1)
    mr r19, r3
    mr r20, r4
    mr r22, r6
    mr r23, r7
    mr r24, r8
    lwz r27, 0x158(r1)
    mr r21, r5
    lwz r28, 0x15c(r1)
    mr r25, r9
    mr r26, r10
    addi r3, r1, 0x8
    li r4, 0x1
    li r6, 0x0
    li r7, 0x0
    la r8, lbl_80278CA8(r2)
    bl file_sprintf_concat
    cmpwi r21, 0x0
    bne lbl_80055B20
    li r3, 0x0
    b lbl_80055D00
lbl_80055B20:
    rlwinm. r31, r25, 0, 7, 7
    beq lbl_80055B34
    li r3, 0x2000
    bl fn_80070158
    b lbl_80055BD0
lbl_80055B34:
    cmpwi r19, 0x3
    beq lbl_80055B98
    bge lbl_80055B58
    cmpwi r19, 0x1
    beq lbl_80055B78
    bge lbl_80055B88
    cmpwi r19, 0x0
    bge lbl_80055B68
    b lbl_80055BC8
lbl_80055B58:
    cmpwi r19, 0x5
    beq lbl_80055BB8
    bge lbl_80055BC8
    b lbl_80055BA8
lbl_80055B68:
    lis r3, 0x400
    addi r3, r3, 0x2000
    bl fn_80070158
    b lbl_80055BD0
lbl_80055B78:
    lis r3, 0x800
    addi r3, r3, 0x2000
    bl fn_80070158
    b lbl_80055BD0
lbl_80055B88:
    lis r3, 0x1000
    addi r3, r3, 0x2000
    bl fn_80070158
    b lbl_80055BD0
lbl_80055B98:
    lis r3, 0x2000
    addi r3, r3, 0x2000
    bl fn_80070158
    b lbl_80055BD0
lbl_80055BA8:
    lis r3, 0x4000
    addi r3, r3, 0x2000
    bl fn_80070158
    b lbl_80055BD0
lbl_80055BB8:
    lis r3, 0x8000
    addi r3, r3, 0x2000
    bl fn_80070158
    b lbl_80055BD0
lbl_80055BC8:
    li r3, 0x2000
    bl fn_80070158
lbl_80055BD0:
    addi r3, r1, 0x8
    li r4, 0xd
    li r5, 0x0
    bl seq_init
    mr r0, r3
    li r3, 0x0
    mr r29, r0
    bl fn_80070158
    cmplwi r29, 0x0
    bne lbl_80055C00
    li r3, 0x0
    b lbl_80055D00
lbl_80055C00:
    lwz r3, 0x1c(r29)
    li r4, 0x0
    li r5, 0xa08
    lwz r30, 0x50(r3)
    mr r3, r30
    bl memset
    lis r3, lbl_802261D8@ha
    slwi r0, r19, 2
    addi r4, r3, lbl_802261D8@l
    mr r3, r30
    add r4, r4, r0
    mr r5, r29
    stw r30, 0x2220(r4)
    li r4, 0x0
    li r6, 0x0
    bl chr_p_init
    stw r19, 0x4(r30)
    cmplwi r31, 0x0
    stw r19, 0x18(r30)
    stw r28, 0xc(r30)
    stw r19, 0x14(r30)
    stw r21, 0x1c(r30)
    stw r22, 0x20(r30)
    stw r23, 0x124(r30)
    beq lbl_80055C70
    li r0, 0x30
    stw r0, 0x10(r30)
    b lbl_80055C74
lbl_80055C70:
    stw r20, 0x10(r30)
lbl_80055C74:
    rlwinm. r0, r26, 0, 24, 24
    stw r24, 0x30(r30)
    lfs f2, lbl_80278C54(r2)
    beq lbl_80055C8C
    lfs f0, lbl_80278CAC(r2)
    fadds f2, f2, f0
lbl_80055C8C:
    rlwinm. r0, r26, 0, 23, 23
    beq lbl_80055C9C
    lfs f0, lbl_80278CB0(r2)
    fadds f2, f2, f0
lbl_80055C9C:
    rlwinm. r0, r26, 0, 22, 22
    beq lbl_80055CAC
    lfs f0, lbl_80278C54(r2)
    fadds f2, f2, f0
lbl_80055CAC:
    lwz r4, 0x30(r30)
    lis r0, 0x4330
    stw r0, 0x108(r1)
    mr r3, r30
    xoris r0, r4, 0x8000
    lfd f1, lbl_80278C28(r2)
    stw r0, 0x10c(r1)
    lfd f0, 0x108(r1)
    fsubs f0, f0, f1
    fmuls f0, f0, f2
    fctiwz f0, f0
    stfd f0, 0x110(r1)
    lwz r0, 0x114(r1)
    stw r0, 0x30(r30)
    stw r27, 0x980(r30)
    lwz r0, 0x0(r30)
    or r0, r0, r25
    stw r0, 0x0(r30)
    lwz r0, 0x154(r30)
    or r0, r0, r26
    stw r0, 0x154(r30)
lbl_80055D00:
    lmw r19, 0x11c(r1)
    lwz r0, 0x154(r1)
    mtlr r0
    addi r1, r1, 0x150
    blr
}
#else
ChrP* chr_init_static(s32 slot, s32 unk10, s32 chr, s32 unk20, s32 unk124, s32 hp, u32 flags, u32 flags154, s32 unk980,
                      s32 unkC) {
    char buf[0x100];
    u32 fixed;
    ChrP* c;
    _TCGSEQ_TASK* t;

    file_sprintf_concat(buf, 1, chr, 0, 0, lbl_80278CA8);
    if (chr == 0) {
        return NULL;
    }
    fixed = flags & 0x01000000;
    if (fixed) {
        fn_80070158(0x2000);
    } else {
        chr_cache_mode(slot);
    }
    t = seq_init(buf, 0xD, 0);
    fn_80070158(0);
    if (t == NULL) {
        return NULL;
    }
    c = CHRP_OF(t);
    memset(c, 0, sizeof(ChrP));
    CHR_SLOT(slot) = GADDR(c);
    chr_p_init(c, NULL, t, 0);
    c->slot = slot;
    c->unk18 = slot;
    c->unkC = unkC;
    c->unk14 = slot;
    c->chr = chr;
    c->unk20 = unk20;
    c->unk124 = unk124;
    if (fixed) {
        c->unk10 = 0x30;
    } else {
        c->unk10 = unk10;
    }
    c->hp = hp;
    CHR_SCALE_HP(c, flags154);
    c->unk980 = unk980;
    c->flags |= flags;
    c->flags154 |= flags154;
    return c;
}
#endif

#if defined(__MWERKS__)
/* NONMATCHING en C (T5.22): el escalado de la vida reutiliza la constante 1.0 en vez de recargarla, más
 * registros (¿la TU real empieza antes? la constante está en el .sdata2 del código anterior). El DOL usa el asm
 * original; el port, el C. */
asm ChrP* chr_init_team(s32 team, s32 slot, s32 unk10, s32 chr, s32 unk20, s32 unk124, s32 hp, u32 flags, u32 flags154,
                    s32 unk980, s32 unkC) {
    nofralloc
    stwu r1, -0x150(r1)
    mflr r0
    stw r0, 0x154(r1)
    stmw r18, 0x118(r1)
    mr r21, r6
    mr r18, r3
    mr r19, r4
    mr r20, r5
    mr r22, r7
    mr r23, r8
    lwz r26, 0x158(r1)
    lwz r27, 0x15c(r1)
    mr r24, r9
    lwz r28, 0x160(r1)
    mr r25, r10
    mr r5, r21
    addi r3, r1, 0x8
    li r4, 0x1
    li r6, 0x0
    li r7, 0x0
    la r8, lbl_80278CA8(r2)
    bl file_sprintf_concat
    cmpwi r21, 0x0
    bne lbl_80055D7C
    li r3, 0x0
    b lbl_80055F8C
lbl_80055D7C:
    rlwinm. r31, r25, 0, 7, 7
    beq lbl_80055D90
    li r3, 0x2000
    bl fn_80070158
    b lbl_80055E2C
lbl_80055D90:
    cmpwi r18, 0x3
    beq lbl_80055DF4
    bge lbl_80055DB4
    cmpwi r18, 0x1
    beq lbl_80055DD4
    bge lbl_80055DE4
    cmpwi r18, 0x0
    bge lbl_80055DC4
    b lbl_80055E24
lbl_80055DB4:
    cmpwi r18, 0x5
    beq lbl_80055E14
    bge lbl_80055E24
    b lbl_80055E04
lbl_80055DC4:
    lis r3, 0x400
    addi r3, r3, 0x2000
    bl fn_80070158
    b lbl_80055E2C
lbl_80055DD4:
    lis r3, 0x800
    addi r3, r3, 0x2000
    bl fn_80070158
    b lbl_80055E2C
lbl_80055DE4:
    lis r3, 0x1000
    addi r3, r3, 0x2000
    bl fn_80070158
    b lbl_80055E2C
lbl_80055DF4:
    lis r3, 0x2000
    addi r3, r3, 0x2000
    bl fn_80070158
    b lbl_80055E2C
lbl_80055E04:
    lis r3, 0x4000
    addi r3, r3, 0x2000
    bl fn_80070158
    b lbl_80055E2C
lbl_80055E14:
    lis r3, 0x8000
    addi r3, r3, 0x2000
    bl fn_80070158
    b lbl_80055E2C
lbl_80055E24:
    li r3, 0x2000
    bl fn_80070158
lbl_80055E2C:
    addi r3, r1, 0x8
    li r4, 0xd
    li r5, 0x0
    bl seq_init
    mr r0, r3
    li r3, 0x0
    mr r29, r0
    bl fn_80070158
    cmplwi r29, 0x0
    bne lbl_80055E5C
    li r3, 0x0
    b lbl_80055F8C
lbl_80055E5C:
    lwz r3, 0x1c(r29)
    li r4, 0x0
    li r5, 0xa08
    lwz r30, 0x50(r3)
    mr r3, r30
    bl memset
    lis r3, lbl_802261D8@ha
    slwi r0, r19, 2
    addi r4, r3, lbl_802261D8@l
    mr r3, r30
    add r4, r4, r0
    mr r5, r29
    stw r30, 0x2220(r4)
    li r4, 0x0
    li r6, 0x0
    bl chr_p_init
    mulli r4, r18, 0x2bc
    lis r3, lbl_802261D8@ha
    stw r18, 0x18(r30)
    cmplwi r31, 0x0
    addi r0, r3, lbl_802261D8@l
    add r3, r0, r4
    addi r0, r3, 0x14c
    stw r0, 0x34(r30)
    stw r19, 0x4(r30)
    stw r28, 0xc(r30)
    lwz r3, 0x4(r30)
    srwi r0, r3, 31
    add r0, r0, r3
    srawi r0, r0, 1
    stw r0, 0x9f8(r30)
    stw r19, 0x14(r30)
    stw r21, 0x1c(r30)
    stw r22, 0x20(r30)
    stw r23, 0x124(r30)
    beq lbl_80055EF8
    li r0, 0x30
    stw r0, 0x10(r30)
    b lbl_80055EFC
lbl_80055EF8:
    stw r20, 0x10(r30)
lbl_80055EFC:
    rlwinm. r0, r26, 0, 24, 24
    stw r24, 0x30(r30)
    lfs f2, lbl_80278C54(r2)
    beq lbl_80055F14
    lfs f0, lbl_80278CAC(r2)
    fadds f2, f2, f0
lbl_80055F14:
    rlwinm. r0, r26, 0, 23, 23
    beq lbl_80055F24
    lfs f0, lbl_80278CB0(r2)
    fadds f2, f2, f0
lbl_80055F24:
    rlwinm. r0, r26, 0, 22, 22
    beq lbl_80055F34
    lfs f0, lbl_80278C54(r2)
    fadds f2, f2, f0
lbl_80055F34:
    lwz r3, 0x30(r30)
    lis r0, 0x4330
    stw r0, 0x108(r1)
    oris r0, r25, 0x2000
    xoris r3, r3, 0x8000
    lfd f1, lbl_80278C28(r2)
    stw r3, 0x10c(r1)
    mr r3, r30
    lfd f0, 0x108(r1)
    fsubs f0, f0, f1
    fmuls f0, f0, f2
    fctiwz f0, f0
    stfd f0, 0x110(r1)
    lwz r4, 0x114(r1)
    stw r4, 0x30(r30)
    stw r27, 0x980(r30)
    lwz r4, 0x0(r30)
    or r0, r4, r0
    stw r0, 0x0(r30)
    lwz r0, 0x154(r30)
    or r0, r0, r26
    stw r0, 0x154(r30)
lbl_80055F8C:
    lmw r18, 0x118(r1)
    lwz r0, 0x154(r1)
    mtlr r0
    addi r1, r1, 0x150
    blr
}
#else
ChrP* chr_init_team(s32 team, s32 slot, s32 unk10, s32 chr, s32 unk20, s32 unk124, s32 hp, u32 flags, u32 flags154,
                    s32 unk980, s32 unkC) {
    char buf[0x100];
    u32 fixed;
    ChrP* c;
    _TCGSEQ_TASK* t;

    file_sprintf_concat(buf, 1, chr, 0, 0, lbl_80278CA8);
    if (chr == 0) {
        return NULL;
    }
    fixed = flags & 0x01000000;
    if (fixed) {
        fn_80070158(0x2000);
    } else {
        chr_cache_mode(team);
    }
    t = seq_init(buf, 0xD, 0);
    fn_80070158(0);
    if (t == NULL) {
        return NULL;
    }
    c = CHRP_OF(t);
    memset(c, 0, sizeof(ChrP));
    CHR_SLOT(slot) = GADDR(c);
    chr_p_init(c, NULL, t, 0);
    c->unk18 = team;
    DP_SET(c->player, (PlayerCfg*)((u8*)&lbl_802261D8 + team * 0x2BC + 0x14C));
    c->slot = slot;
    c->unkC = unkC;
    c->unk9F8 = c->slot / 2;
    c->unk14 = slot;
    c->chr = chr;
    c->unk20 = unk20;
    c->unk124 = unk124;
    if (fixed) {
        c->unk10 = 0x30;
    } else {
        c->unk10 = unk10;
    }
    c->hp = hp;
    CHR_SCALE_HP(c, flags154);
    c->unk980 = unk980;
    c->flags |= flags | 0x20000000;
    c->flags154 |= flags154;
    return c;
}
#endif

#if defined(__MWERKS__)
/* NONMATCHING en C (T5.22): el escalado de la vida reutiliza la constante 1.0 en vez de recargarla, más
 * registros (¿la TU real empieza antes? la constante está en el .sdata2 del código anterior). El DOL usa el asm
 * original; el port, el C. */
asm ChrP* chr_init_player(PlayerCfg* pl, u32 flags, u32 flags154, s32 x) {
    nofralloc
    stwu r1, -0x130(r1)
    mflr r0
    li r7, 0x0
    la r8, lbl_80278CA8(r2)
    stw r0, 0x134(r1)
    stmw r26, 0x118(r1)
    mr r29, r5
    mr r28, r4
    mr r30, r6
    mr r27, r3
    li r4, 0x1
    li r6, 0x0
    lha r5, 0xa(r3)
    addi r3, r1, 0x8
    bl file_sprintf_concat
    lha r0, 0xa(r27)
    cmpwi r0, 0x0
    bne lbl_80055FF0
    li r3, 0x0
    b lbl_8005618C
lbl_80055FF0:
    lha r0, 0x4(r27)
    cmpwi r0, 0x3
    beq lbl_80056058
    bge lbl_80056018
    cmpwi r0, 0x1
    beq lbl_80056038
    bge lbl_80056048
    cmpwi r0, 0x0
    bge lbl_80056028
    b lbl_80056088
lbl_80056018:
    cmpwi r0, 0x5
    beq lbl_80056078
    bge lbl_80056088
    b lbl_80056068
lbl_80056028:
    lis r3, 0x400
    addi r3, r3, 0x2000
    bl fn_80070158
    b lbl_80056090
lbl_80056038:
    lis r3, 0x800
    addi r3, r3, 0x2000
    bl fn_80070158
    b lbl_80056090
lbl_80056048:
    lis r3, 0x1000
    addi r3, r3, 0x2000
    bl fn_80070158
    b lbl_80056090
lbl_80056058:
    lis r3, 0x2000
    addi r3, r3, 0x2000
    bl fn_80070158
    b lbl_80056090
lbl_80056068:
    lis r3, 0x4000
    addi r3, r3, 0x2000
    bl fn_80070158
    b lbl_80056090
lbl_80056078:
    lis r3, 0x8000
    addi r3, r3, 0x2000
    bl fn_80070158
    b lbl_80056090
lbl_80056088:
    li r3, 0x2000
    bl fn_80070158
lbl_80056090:
    addi r3, r1, 0x8
    li r4, 0xd
    li r5, 0x0
    bl seq_init
    mr r0, r3
    li r3, 0x0
    mr r26, r0
    bl fn_80070158
    cmplwi r26, 0x0
    bne lbl_800560C0
    li r3, 0x0
    b lbl_8005618C
lbl_800560C0:
    lwz r3, 0x1c(r26)
    li r4, 0x0
    li r5, 0xa08
    lwz r31, 0x50(r3)
    mr r3, r31
    bl memset
    lha r3, 0x4(r27)
    lis r4, lbl_802261D8@ha
    addi r5, r4, lbl_802261D8@l
    li r0, 0x0
    slwi r4, r3, 2
    mr r3, r31
    add r5, r5, r4
    mr r4, r27
    stw r31, 0x2220(r5)
    mr r5, r26
    mr r6, r30
    stw r31, 0x34(r27)
    sth r0, 0xe(r27)
    bl chr_p_init
    rlwinm. r0, r29, 0, 24, 24
    lfs f2, lbl_80278C54(r2)
    beq lbl_80056124
    lfs f0, lbl_80278CAC(r2)
    fadds f2, f2, f0
lbl_80056124:
    rlwinm. r0, r29, 0, 23, 23
    beq lbl_80056134
    lfs f0, lbl_80278CB0(r2)
    fadds f2, f2, f0
lbl_80056134:
    rlwinm. r0, r29, 0, 22, 22
    beq lbl_80056144
    lfs f0, lbl_80278C54(r2)
    fadds f2, f2, f0
lbl_80056144:
    lwz r4, 0x30(r31)
    lis r0, 0x4330
    stw r0, 0x108(r1)
    mr r3, r31
    xoris r0, r4, 0x8000
    lfd f1, lbl_80278C28(r2)
    stw r0, 0x10c(r1)
    lfd f0, 0x108(r1)
    fsubs f0, f0, f1
    fmuls f0, f0, f2
    fctiwz f0, f0
    stfd f0, 0x110(r1)
    lwz r0, 0x114(r1)
    stw r0, 0x30(r31)
    lwz r0, 0x0(r31)
    or r0, r0, r28
    stw r0, 0x0(r31)
    stw r29, 0x154(r31)
lbl_8005618C:
    lmw r26, 0x118(r1)
    lwz r0, 0x134(r1)
    mtlr r0
    addi r1, r1, 0x130
    blr
}
#else
ChrP* chr_init_player(PlayerCfg* pl, u32 flags, u32 flags154, s32 x) {
    char buf[0x100];
    _TCGSEQ_TASK* t;
    ChrP* c;

    file_sprintf_concat(buf, 1, pl->chr, 0, 0, lbl_80278CA8);
    if (pl->chr == 0) {
        return NULL;
    }
    chr_cache_mode(pl->slot);
    t = seq_init(buf, 0xD, 0);
    fn_80070158(0);
    if (t == NULL) {
        return NULL;
    }
    c = CHRP_OF(t);
    memset(c, 0, sizeof(ChrP));
    CHR_SLOT(pl->slot) = GADDR(c);
    DP_SET(pl->chrp, c);
    pl->unkE = 0;
    chr_p_init(c, pl, t, x);
    CHR_SCALE_HP(c, flags154);
    c->flags |= flags;
    c->flags154 = flags154;
    return c;
}
#endif

void chr_p_init(ChrP* c, PlayerCfg* pl, void* task, s32 x) {
    c->flags = 1;
    c->unk8 = 0;
    c->unkC = 0;
    c->unk24 = 0;
    c->hp = 100;
    c->unk8CC = 0;
    c->unk950 = 0;
    c->unk9F8 = 0;
    memset(c->unk8D0, 0, sizeof(c->unk8D0));
    c->unk954 = 0;
    c->unk958 = 0;
    c->unk964 = 0;
    c->unk968 = 0;
    c->player = 0;
    DP_SET(c->task, task);
    c->unk3C = 0;
    c->unk40 = 0;
    c->unk44 = 0;
    if (pl != NULL) {
        c->slot = pl->slot;
        c->unkC = pl->unk8;
        c->unk10 = pl->unkE;
        c->unk14 = pl->slot;
        c->unk18 = pl->slot;
        c->chr = pl->chr;
        c->unk20 = pl->unkC;
        c->unk124 = pl->unk28;
        c->hp = pl->unk38;
        DP_SET(c->player, pl);
        DP_SET(pl->chrp, c);
    }
    c->unk50 = 0;
    c->unk5C = 0;
    c->unk60 = 0;
    c->unk64 = 0;
    c->unk54 = 0;
    c->unk58 = 0;
    c->unk80 = 0;
    c->unk8C = 0;
    c->unk90 = 0;
    c->unk94 = 0;
    c->unk84 = 0;
    c->unk88 = 0;
    c->unkB0 = 0;
    c->unkBC = 0;
    c->unkC0 = 0;
    c->unkC4 = 0;
    c->unkB4 = 0;
    c->unkB8 = 0;
    c->unkE0 = 0;
    c->unkEC = 0;
    c->unkF0 = 0;
    c->unkF4 = 0;
    c->unkE4 = 0;
    c->unkE8 = 0;
    c->unk854 = 0;
    c->unk10C = 0;
    c->unk110 = 0;
    c->unk114 = 0;
    c->unk868 = 0;
    c->unk86C = 0;
    c->unk870 = 0;
    c->unk888 = 0;
    c->unk8C8 = 0;
    c->unk848 = 0;
    c->unk850 = 0;
    c->unk984 = 0;
    c->unk9DC = 0;
    c->unk95C = 0;
    c->unk960 = 0;
}
