/* RKO (23/11/26 10:25) — T8.21 (E): C del port del audio del vídeo HVQM4 (hvqm4/decsnd/: HVQM4DecSnd.c, HVQM4Adpcm.c, HVQM4Pcm16.c y HVQM4Adp8x.c del DOL,
 * 0x801DEF1C-0x801DF8D4; asm en build/G4NJDA/asm/hvqm4/decsnd/, un .s por fichero): HVQM4DecSoundCreate, HVQM4DecSoundClose, HVQM4DecSoundDecode,
 * HVQM4DecSoundMaxDecodeSize, HVQM4DecodeAdpcmCh1, HVQM4DecodeAdpcmCh2, HVQM4DecodePcm16Ch1, HVQM4DecodePcm16Ch2 y HVQM4DecodeAdp8xCh2.
 * Escrito desde el asm del DOL (ni Tilka/hcs ni KAR copiados: solo el asm). Contrato: hvqm4/hvqm4_port.h (decisión 16: el estado vive en
 * la RAM de consola, solo enteros). Como el asm:
 * - todo se lee y se escribe byte a byte por direcciones de consola de 32 bits: la trama de audio no tiene por qué ir alineada (lbz en el
 *   asm) y el estado y la salida se tocan con el mismo orden de lecturas y escrituras que el asm (stw del estado y luego lwz otra vez);
 * - las sumas del predictor van en 32 bits (add) con comparaciones con signo (cmpwi) y SOLO el recorte que hace el asm en cada rama (al
 *   sumar, por arriba; al restar, por abajo), las cuentas de muestras son u32 (cmplwi/bdnz: n = 0 tras la cabecera da la vuelta, como la
 *   consola) y las tablas son las del DOL (.data) indexadas en u32 (un índice fuera de la tabla lee lo que leería la consola);
 * - las tres globales lbl_8024E600/604/608 (.bss del TU) guardan el «número de trama» de la última trama con cabecera (tipo 1 o 3; en
 *   Adp8x, bit 0x80) y desplazan la fuente en (bytes por trama) · ese número; el reproductor pasa siempre 0 (player+0x70, fn_800CAC08).
 * Canales (Ch2): el primer estado (+0x0/+0x4, el nibble alto o el primer byte) va a la SEGUNDA muestra de cada par (+2) y el segundo
 * estado (+0x8/+0xC, nibble bajo) a la primera (+0); el reproductor (fn_800CC97C) copia el par tal cual al búfer de AI, cuya primera
 * muestra es la derecha (informe de E, T8.21). */
#include "hvqm4/hvqm4_port.h"

/* el reservador y el liberador del reproductor (HVQM4PlayerEx.c, T8.22: llaman por lbl_802769A0/A4 a OSAllocFromHeap/OSFreeToHeap) */
void* fn_800CA154(u32 tam);
void fn_800CA12C(void* p);

/* .bss del TU y tablas del DOL (config/G4NJDA/symbols.txt) */
extern gu32 lbl_8024E600;      /* AdpcmCh1: número de trama */
extern gu32 lbl_8024E604;      /* AdpcmCh2 */
extern gu32 lbl_8024E608[2];   /* Adp8xCh2 (solo la primera palabra) */
extern gs32 lbl_8021BBC0[89 * 8]; /* IMA: paso[índice][código 0-7] (ya multiplicado), s32 */
extern u8 lbl_8021C6E0[89 * 8];   /* IMA: índice siguiente[índice][código 0-7] */
extern gu32 lbl_8021D5A8[4];      /* Adp8x: 4 punteros a tablas de 256 s32 (tipo & 3) */

/* bytes, medias palabras y palabras de consola por dirección (big-endian, byte a byte) */
static inline u32 ds_r8(u32 a) { return DP(gu8, a)->v; }
static inline void ds_w8(u32 a, u32 v) { DP(gu8, a)->v = (u8)v; }
static inline u32 ds_r32(u32 a) { return ds_r8(a) << 24 | ds_r8(a + 1) << 16 | ds_r8(a + 2) << 8 | ds_r8(a + 3); }
static inline void ds_w32(u32 a, u32 v) { ds_w8(a, v >> 24), ds_w8(a + 1, v >> 16), ds_w8(a + 2, v >> 8), ds_w8(a + 3, v); }
static inline void ds_w16(u32 a, u32 v) { ds_w8(a, v >> 8), ds_w8(a + 1, v); } /* sth: los 16 bits bajos */
static inline u32 ds_extsh(u32 v) { return (u32)(s32)(s16)(u16)v; }

/* un nibble IMA (código de 3 bits con signo aparte): el paso de la tabla por el índice VIEJO, el recorte solo del lado de la operación
 * (add + cmpwi 0x7FFF / subf + cmpwi −0x8000) y el índice nuevo de la tabla. pred e idx son los registros (u32). */
static inline u32 ds_nibble(u32 pred, u32* idx, u32 signo, u32 cod) {
    u32 paso = ds_r32(GADDR(lbl_8021BBC0) + (*idx << 5) + (cod << 2));

    if (!signo) {
        pred += paso;
        if ((s32)pred > 0x7FFF) pred = 0x7FFF;
    } else {
        pred -= paso;
        if ((s32)pred < -0x8000) pred = (u32)-0x8000;
    }
    *idx = ds_r8(GADDR(lbl_8021C6E0) + (*idx << 3) + cod);
    return pred;
}

/* ------------------------------------------------------------------------------------------------------------------------------ */
/* HVQM4DecodeAdpcmCh1 (0x801DEF1C, 0x224): IMA mono, nibble alto primero; cada muestra se escribe dos veces (+0 y +2: estéreo con los
 * dos canales iguales). st = estado + 8 (+0 predictor, +4 índice). Tipo 1: cabecera de 2 B (predictor = b0 << 8 | b1 & 0x80, índice =
 * b1 & 0x7F) que da la primera muestra; tipo 3: 3 B (predictor de 16 bits y el índice en un byte entero). La fuente salta
 * (bytes de la trama, redondeados a par) · lbl_8024E600. Si n se acaba a mitad de byte, se sale sin avanzar. */
void HVQM4DecodeAdpcmCh1(u8* st, const u8* src, u8* dst, u32 tipo, u32 n, u32 trama) {
    u32 s, d, pred, idx, tam;

    if (src == NULL) return;
    tam = (n & 1) ? (n >> 1) + 1 : n >> 1;
    if (tipo == 1) {
        tam += 2;
        lbl_8024E600.v = trama;
    } else if (tipo == 3) {
        tam += 3;
        lbl_8024E600.v = trama;
    }
    if (tam & 1) tam++;
    s = GADDR(src) + tam * lbl_8024E600.v;
    d = GADDR(dst);
    if (tipo == 1) {
        u32 b1 = ds_r8(s + 1), b0 = ds_r8(s);
        s += 2;
        d = GADDR(dst) + 4;
        n--;
        ds_w32(GADDR(st), ds_extsh(b0 << 8 | (b1 & 0x80)));
        ds_w32(GADDR(st) + 4, b1 & 0x7F);
        pred = ds_r32(GADDR(st));
        ds_w16(GADDR(dst) + 2, pred);
        ds_w16(GADDR(dst), pred);
    } else if (tipo == 3) {
        u32 b0 = ds_r8(s), b1;
        d = GADDR(dst) + 4;
        b1 = ds_r8(s + 1);
        n--;
        ds_w32(GADDR(st), ds_extsh(b0 << 8 | b1));
        b0 = ds_r8(s + 2);
        s += 3;
        ds_w32(GADDR(st) + 4, b0);
        pred = ds_r32(GADDR(st));
        ds_w16(GADDR(dst) + 2, pred);
        ds_w16(GADDR(dst), pred);
    }
    pred = ds_r32(GADDR(st));
    idx = ds_r32(GADDR(st) + 4);
    while (n != 0) {
        u32 c = ds_r8(s);

        pred = ds_nibble(pred, &idx, c & 0x80, (c >> 4) & 7);
        ds_w16(d, pred);
        ds_w16(d + 2, pred);
        if (n == 1) break;
        pred = ds_nibble(pred, &idx, c & 0x8, c & 7);
        s++;
        n -= 2;
        ds_w16(d + 4, pred);
        ds_w16(d + 6, pred);
        d += 8;
    }
    ds_w32(GADDR(st), pred);
    ds_w32(GADDR(st) + 4, idx);
}

/* HVQM4DecodeAdpcmCh2 (0x801DF140, 0x260): IMA estéreo, un byte por par de muestras: el nibble alto con el primer estado (+0/+4) va a
 * +2 y el bajo con el segundo (+8/+C) a +0. Tipo 1: dos cabeceras de 2 B; tipo 3: dos de 3 B. La fuente salta (n + cabeceras,
 * redondeado a par) · lbl_8024E604. */
void HVQM4DecodeAdpcmCh2(u8* st, const u8* src, u8* dst, u32 tipo, u32 n, u32 trama) {
    u32 s, d, a, ia, b, ib, tam = n, e = GADDR(st);

    if (src == NULL) return;
    if (tipo == 1) {
        tam += 4;
        lbl_8024E604.v = trama;
    } else if (tipo == 3) {
        tam += 6;
        lbl_8024E604.v = trama;
    }
    if (tam & 1) tam++;
    s = GADDR(src) + tam * lbl_8024E604.v;
    d = GADDR(dst);
    if (tipo == 1) {
        u32 b1 = ds_r8(s + 1), b0 = ds_r8(s);
        d = GADDR(dst) + 4;
        n--;
        ds_w32(e, ds_extsh(b0 << 8 | (b1 & 0x80)));
        ds_w32(e + 4, b1 & 0x7F);
        b1 = ds_r8(s + 3), b0 = ds_r8(s + 2);
        s += 4;
        ds_w32(e + 8, ds_extsh(b0 << 8 | (b1 & 0x80)));
        ds_w32(e + 0xC, b1 & 0x7F);
        ds_w16(GADDR(dst) + 2, ds_r32(e));
        ds_w16(GADDR(dst), ds_r32(e + 8));
    } else if (tipo == 3) {
        u32 b0 = ds_r8(s), b1;
        d = GADDR(dst) + 4;
        b1 = ds_r8(s + 1);
        n--;
        ds_w32(e, ds_extsh(b0 << 8 | b1));
        ds_w32(e + 4, ds_r8(s + 2));
        b0 = ds_r8(s + 3), b1 = ds_r8(s + 4);
        ds_w32(e + 8, ds_extsh(b0 << 8 | b1));
        b0 = ds_r8(s + 5);
        s += 6;
        ds_w32(e + 0xC, b0);
        ds_w16(GADDR(dst) + 2, ds_r32(e));
        ds_w16(GADDR(dst), ds_r32(e + 8));
    }
    a = ds_r32(e), ia = ds_r32(e + 4), b = ds_r32(e + 8), ib = ds_r32(e + 0xC);
    for (; n != 0; n--) { /* mtctr n; bdnz (u32) */
        u32 c = ds_r8(s);

        a = ds_nibble(a, &ia, c & 0x80, (c >> 4) & 7);
        ds_w16(d + 2, a);
        b = ds_nibble(b, &ib, c & 0x8, c & 7);
        s++;
        ds_w16(d, b);
        d += 4;
    }
    ds_w32(e, a), ds_w32(e + 4, ia), ds_w32(e + 8, b), ds_w32(e + 0xC, ib);
}

/* HVQM4DecodePcm16Ch1 (0x801DF3A0, 0xC0): PCM de 16 bits mono, cada muestra a +0 y +2 (en el orden del asm: byte alto a +2 y +0, byte
 * bajo a +3 y +1). La fuente salta 2n · trama; n <= 0 (cmpwi) no hace nada. El tipo (r5) no se usa. */
void HVQM4DecodePcm16Ch1(const u8* src, u8* dst, u32 tipo, u32 n, u32 trama) {
    u32 s = GADDR(src) + (n << 1) * trama, d = GADDR(dst), k;

    (void)tipo;
    if ((s32)n <= 0) return;
    for (k = 0; k < n; k++, s += 2, d += 4) {
        u32 v = ds_r8(s);
        ds_w8(d + 2, v), ds_w8(d, v);
        v = ds_r8(s + 1);
        ds_w8(d + 3, v), ds_w8(d + 1, v);
    }
}

/* HVQM4DecodePcm16Ch2 (0x801DF460, 0xE8): PCM de 16 bits estéreo, copia de 4n bytes en orden (el par tal cual). Salta 4n · trama. */
void HVQM4DecodePcm16Ch2(const u8* src, u8* dst, u32 tipo, u32 n, u32 trama) {
    u32 s = GADDR(src) + (n << 2) * trama, d = GADDR(dst), k;

    (void)tipo;
    if ((s32)n <= 0) return;
    for (k = 0; k < n; k++, s += 4, d += 4) /* por muestras: 4n no da la vuelta en 32 bits */
        ds_w8(d, ds_r8(s)), ds_w8(d + 1, ds_r8(s + 1)), ds_w8(d + 2, ds_r8(s + 2)), ds_w8(d + 3, ds_r8(s + 3));
}

/* HVQM4DecodeAdp8xCh2 (0x801DF548, 0xF8): estéreo con un byte por muestra y canal, delta de la tabla lbl_8021D5A8[tipo & 3] (s32) y
 * recorte por los dos lados; el primer byte (estado +0) va a +2 y el segundo (+8) a +0. Con el bit 0x80 del tipo, cabecera de dos s16
 * (los predictores) y lbl_8024E608 = trama; la fuente salta (2n [+ 4]) · lbl_8024E608. */
void HVQM4DecodeAdp8xCh2(u8* st, const u8* src, u8* dst, u32 tipo, u32 n, u32 trama) {
    u32 cab, tab, tam, s, d = GADDR(dst), a, b, e = GADDR(st);

    if (src == NULL) return;
    cab = (tipo >> 7) & 1;
    tab = lbl_8021D5A8[tipo & 3].v;
    tam = n << 1;
    if (cab) {
        tam += 4;
        lbl_8024E608[0].v = trama;
    }
    s = GADDR(src) + tam * lbl_8024E608[0].v;
    if (cab) {
        ds_w32(e, ds_extsh(ds_r8(s) << 8 | ds_r8(s + 1)));
        ds_w32(e + 8, ds_extsh(ds_r8(s + 2) << 8 | ds_r8(s + 3)));
        s += 4;
    }
    a = ds_r32(e), b = ds_r32(e + 8);
    for (; n != 0; n--) {
        a += ds_r32(tab + (ds_r8(s) << 2));
        if ((s32)a < -0x8000) a = (u32)-0x8000;
        if ((s32)a > 0x7FFF) a = 0x7FFF;
        ds_w16(d + 2, a);
        b += ds_r32(tab + (ds_r8(s + 1) << 2));
        if ((s32)b < -0x8000) b = (u32)-0x8000;
        if ((s32)b > 0x7FFF) b = 0x7FFF;
        ds_w16(d, b);
        s += 2;
        d += 4;
    }
    ds_w32(e, a), ds_w32(e + 8, b);
}

/* ------------------------------------------------------------------------------------------------------------------------------ */
/* HVQM4DecSoundCreate (0x801DF640, 0x58): reserva 0x24 B con el reservador del reproductor, copia las 8 B de la información de audio
 * (cabecera del .h4m + 0x3C: canales, bits, formato, ?, frecuencia) y pone en +0x20 el byte de formato (+2) releído. NULL si no hay
 * memoria. */
HVQM4DecSound* HVQM4DecSoundCreate(const u8* info) {
    u8* p = (u8*)fn_800CA154(0x24);
    u32 a, i;

    if (p == NULL) return NULL;
    a = GADDR(p), i = GADDR(info);
    {
        u32 w0 = ds_r32(i), w1 = ds_r32(i + 4);
        ds_w32(a, w0);
        ds_w32(a + 4, w1);
    }
    ds_w32(a + 0x20, ds_r8(a + 2));
    return (HVQM4DecSound*)p;
}

/* HVQM4DecSoundClose (0x801DF698, 0x34): 0 con NULL; si no, lo libera y 1. */
u32 HVQM4DecSoundClose(HVQM4DecSound* ds) {
    if (ds == NULL) return 0;
    fn_800CA12C((void*)ds);
    return 1;
}

/* HVQM4DecSoundDecode (0x801DF6CC, 0x154): decodifica una trama de audio (r4 = su cabecera de 8 B del .h4m: el tipo en +2; r5 = las
 * muestras, el u32 que encabeza la carga; r6 = la carga + 4; r7 = número de trama; r8 = salida s16 estéreo big-endian). Con el bit
 * 0x80 del formato, la mitad de muestras. Por canales (+0 == 1 → mono) y formato (+2 & 0x7F: 0 IMA, 1 PCM16, 4 Adp8x solo estéreo);
 * devuelve 4n bytes (con las muestras sin dividir) o 0 con un formato desconocido, sin estado o sin salida. */
u32 HVQM4DecSoundDecode(HVQM4DecSound* ds, const u8* cab, u32 n, const u8* src, u32 trama, u8* dst) {
    u32 e = GADDR(ds), fmt, tipo, m, ret;

    if (ds == NULL) return 0;
    if (dst == NULL) return 0;
    fmt = ds_r8(e + 2);
    tipo = ds_r8(GADDR(cab) + 2) << 8 | ds_r8(GADDR(cab) + 3); /* lhz */
    m = (fmt & 0x80) ? n >> 1 : n;
    ret = n << 2;
    if (ds_r8(e) == 1) {
        switch (fmt & 0x7F) {
        case 0: HVQM4DecodeAdpcmCh1(DP(u8, e + 8), src, dst, tipo, m, trama); break;
        case 1: HVQM4DecodePcm16Ch1(src, dst, tipo, m, trama); break;
        default: ret = 0; break;
        }
    } else {
        switch (fmt & 0x7F) {
        case 0: HVQM4DecodeAdpcmCh2(DP(u8, e + 8), src, dst, tipo, m, trama); break;
        case 1: HVQM4DecodePcm16Ch2(src, dst, tipo, m, trama); break;
        case 4: HVQM4DecodeAdp8xCh2(DP(u8, e + 8), src, dst, tipo, m, trama); break;
        default: ret = 0; break;
        }
    }
    return ret;
}

/* HVQM4DecSoundMaxDecodeSize (0x801DF820, 0xB4): el tamaño de salida para una trama de «tam» bytes repartida en «div»: bits por
 * muestra según +0x20 & 0x7F (0 → 4, 1 → 16, 4 → 8, otro → 4), ((tam · 8) / bits + 2) / div (divwu), ×2 si mono, ×2 (s16), redondeado
 * a 32 y ×2 con el bit 0x80. 0 sin estado, sin tam o sin div. */
u32 HVQM4DecSoundMaxDecodeSize(HVQM4DecSound* ds, u32 tam, u32 div) {
    u32 e = GADDR(ds), w, bits, r;

    if (ds == NULL) return 0;
    if (tam == 0) return 0;
    if (div == 0) return 0;
    w = ds_r32(e + 0x20);
    switch (w & 0x7F) {
    case 1: bits = 0x10; break;
    case 4: bits = 8; break;
    default: bits = 4; break; /* 0 y los desconocidos */
    }
    r = (tam << 3) / bits + 2;
    r /= div;
    if (ds_r8(e) == 1) r <<= 1;
    r <<= 1;
    r = (r + 0x1F) & ~0x1Fu;
    if (w & 0x80) r <<= 1;
    return r;
}
