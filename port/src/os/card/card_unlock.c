/* RKO (15/11/26 14:35) — T8.4 (A): las 5 locales de CARDUnlock.c del SDK (0x8017ADD4-0x8017C034) en C del port, desde zeldaret/tp
 * libs/dolphin/src/card/CARDUnlock.c (CC0) y el asm del DOL: bitrev, ReadArrayUnlock, DummyLen y las callbacks de la tarea del DSP
 * (InitCallback, DoneCallback). Solo las llama __CARDUnlock, que en el port es el desbloqueo virtual de B (card_dispositivo.c): aquí
 * quedan con C (el SDK entero) pero ningún camino del port las alcanza. exnor/exnor_1st, CARDRand y CARDSrand van en línea, como en
 * el DOL; la semilla del LCG (next, .sdata 0x80276B08) es la del DOL. DSPSendMailToDSP/DSPCheckMailToDSP siguen en stub. */
#include "card_interno.h"

#define CARD_NEXT (DP(gu32, 0x80276B08u)->v) /* next del LCG del SDK */

void DSPSendMailToDSP(u32 mail);
u32 DSPCheckMailToDSP(void);

static inline int card_rand(void) {
    CARD_NEXT = (CARD_NEXT * 0x41C64E6Du) + 0x3039u;
    return (int)((CARD_NEXT / 0x10000u) & 0x7FFF);
}

static inline u32 card_exnor(u32 data, u32 lshift) {
    u32 wk, work = data, i;

    for (i = 0; i < lshift; i++) {
        wk = ~(work ^ (work << 7) ^ (work << 15) ^ (work << 23));
        work = (work << 1) | ((wk >> 30) & 0x00000002);
    }
    return work;
}

u32 bitrev_8017ADD4(u32 data) {
    u32 wk;
    u32 i;
    u32 k = 0;
    u32 j = 1;

    wk = 0;
    for (i = 0; i < 32; i++) {
        if (i > 15) {
            if (i == 31) wk |= (((data & (0x01u << 31)) >> 31) & 0x01);
            else {
                wk |= ((data & (0x01u << i)) >> j);
                j += 2;
            }
        } else {
            wk |= ((data & (0x01u << i)) << (31 - i - k));
            k++;
        }
    }
    return wk;
}

#define SEC_AD1(x) ((u8)(((x) >> 29) & 0x03))
#define SEC_AD2(x) ((u8)(((x) >> 21) & 0xff))
#define SEC_AD3(x) ((u8)(((x) >> 19) & 0x03))
#define SEC_BA(x) ((u8)(((x) >> 12) & 0x7f))

/* rbuf: bytes en el orden del cable */
s32 ReadArrayUnlock_8017AF40(s32 chan, u32 data, void* rbuf, s32 rlen, int mode) {
    CARDControl* card = NULL;
    BOOL err;
    u8 cmd[5];

    card = card_block(chan);
    if (!EXISelect(chan, 0, EXI_FREQ_16M)) return CARD_RESULT_NOCARD;
    data &= 0xFFFFF000u;
    memset(cmd, 0, 5);
    cmd[0] = 0x52;
    if (mode == 0) {
        cmd[1] = SEC_AD1(data);
        cmd[2] = SEC_AD2(data);
        cmd[3] = SEC_AD3(data);
        cmd[4] = SEC_BA(data);
    } else {
        cmd[1] = (u8)((data & 0xFF000000u) >> 24);
        cmd[2] = (u8)((data & 0x00FF0000u) >> 16);
    }
    err = 0;
    err |= !EXIImmEx(chan, cmd, 5, 1);
    err |= !EXIImmEx(chan, card_wa(card) + (u32)sizeof(CARDID), card->latency, 1);
    err |= !EXIImmEx(chan, rbuf, rlen, 0);
    err |= !EXIDeselect(chan);
    return err ? CARD_RESULT_NOCARD : CARD_RESULT_READY;
}

/* una longitud de relleno al azar (4-32) con el LCG del SDK sembrado con OSGetTick (el reloj virtual del port) */
s32 DummyLen_8017B084(void) {
    u32 tick;
    u32 wk;
    s32 tmp;
    u32 max;

    wk = 1;
    max = 0;
    tick = OSGetTick();
    CARD_NEXT = tick;
    tmp = card_rand();
    tmp &= 0x0000001F;
    tmp += 1;
    while ((tmp < 4) && (max < 10)) {
        tick = OSGetTick();
        tmp = (s32)PPC_SLW(tick, wk);
        wk++;
        if (wk > 16) wk = 1;
        CARD_NEXT = (u32)tmp;
        tmp = card_rand();
        tmp &= 0x0000001F;
        tmp += 1;
        max++;
    }
    if (tmp < 4) tmp = 4;
    return tmp;
}

/* el canal cuya tarea del DSP es task (card->task, +0x30); 2 si ninguna (como el bucle del SDK, con card = el último) */
static inline s32 card_chan_de_tarea(void* task, CARDControl** pcard) {
    s32 chan;
    for (chan = 0; chan < 2; ++chan) {
        *pcard = card_block(chan);
        if ((u8*)*pcard + 0x30 == (u8*)task) break;
    }
    return chan;
}

void InitCallback_8017BCA0(void* task) {
    CARDControl* card = NULL;
    u32 param;

    (void)card_chan_de_tarea(task, &card);
    param = card->workArea;
    DSPSendMailToDSP(0xFF000000u);
    while (DSPCheckMailToDSP()) {
    }
    DSPSendMailToDSP(param);
    while (DSPCheckMailToDSP()) {
    }
}

void DoneCallback_8017BD10(void* task) {
    u8 rbuf[64];
    u32 data;
    s32 dummy;
    s32 rlen;
    u32 rshift;
    gu32 unk = {0}; /* como en __CARDExiHandler */
    u32 wk, wk1;
    u32 Ans2;
    s32 chan;
    CARDControl* card = NULL;
    s32 result;
    u32 input, output;

    chan = card_chan_de_tarea(task, &card);
    input = (card->workArea + 0x10 + 31) & ~31u; /* OSRoundUp32B(param + sizeof(CARDDecParam)) */
    output = input + 32;
    Ans2 = DP(gu32, output)->v;
    dummy = DummyLen_8017B084();
    rlen = dummy;
    data = ((Ans2 ^ card->scramble) & 0xFFFF0000u);
    if (ReadArrayUnlock_8017AF40(chan, data, rbuf, rlen, 1) < 0) {
        EXIUnlock(chan);
        __CARDMountCallback(chan, CARD_RESULT_NOCARD);
        return;
    }
    rshift = (u32)((dummy + 4 + card->latency) * 8 + 1);
    wk = card_exnor(card->scramble, rshift);
    wk1 = ~(wk ^ (wk << 7) ^ (wk << 15) ^ (wk << 23));
    card->scramble = (wk | ((wk1 >> 31) & 0x00000001));
    dummy = DummyLen_8017B084();
    rlen = dummy;
    data = (((Ans2 << 16) ^ card->scramble) & 0xFFFF0000u);
    if (ReadArrayUnlock_8017AF40(chan, data, rbuf, rlen, 1) < 0) {
        EXIUnlock(chan);
        __CARDMountCallback(chan, CARD_RESULT_NOCARD);
        return;
    }
    result = __CARDReadStatus(chan, (u8*)&unk);
    if (!EXIProbe(chan)) {
        EXIUnlock(chan);
        __CARDMountCallback(chan, CARD_RESULT_NOCARD);
        return;
    }
    if (result == CARD_RESULT_READY && !((unk.v >> 24) & 0x40)) {
        EXIUnlock(chan);
        result = CARD_RESULT_IOERROR;
    }
    __CARDMountCallback(chan, result);
}
