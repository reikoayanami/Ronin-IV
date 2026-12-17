/* RKO (23/11/26 06:45) — T8.20 (A): C del port de hvqm4/dec/hvqm4dec.c, el lector de bits y los árboles de Huffman: getBit, getByte,
 * _readTree, readTree, Ipic_BasisNumDec e IpicDcvDec (0x801D975C-0x801DA318; asm en build/G4NJDA/asm/hvqm4/dec/hvqm4dec.s).
 * Escrito desde el asm del DOL (Tilka/hvqm4 solo leído para los nombres). Contrato: hvqm4/hvqm4_port.h (decisión 16: todo en la RAM
 * de consola). Las direcciones se calculan en u32 como el asm (pos y los índices de las hojas no tienen tope: un árbol al límite
 * escribe donde escribiría la consola) y los desplazamientos van con la semántica de Gekko (guest/ppcint.h: slw/srw con 6 bits).
 * decodeHuff no existe en el DOL: va en línea en cada llamador (hvqm4_huff, en el contrato). */
#include "hvqm4/hvqm4_port.h"
#include "guest/ppcint.h"

/* palabras y bytes de consola por dirección (big-endian) */
#define H4_R32(a)    (DP(gu32, (u32)(a))->v)
#define H4_W32(a, x) (DP(gu32, (u32)(a))->v = (u32)(x))
#define H4_R16(a)    (DP(gu16, (u32)(a))->v)
#define H4_R8(a)     (DP(gu8, (u32)(a))->v)
#define H4_W8(a, x)  (DP(gu8, (u32)(a))->v = (u8)(x))

/* desplazamientos del contrato (los del asm) */
#define BB_PTR   0x0
#define BB_TAM   0x4
#define BB_PAL   0x8
#define BB_BIT   0xC
#define BT_ARBOL 0x10
#define AR_POS   0x0
#define AR_RAIZ  0x4
#define AR_H0    0x8
#define AR_H1    0x808

/* RKO (23/11/26 07:39) — T8.20 (R): h4_bit y h4_huff pasan al contrato (hvqm4_bit/hvqm4_huff en hvqm4/hvqm4_port.h), una sola copia para todo el
 * decodificador (dec_aot.c y lo P/B de T8.21). */

u32 getBit(HVQM4BitBuf* bb) {
    return hvqm4_bit(GADDR(bb));
}

/* los 8 bits siguientes: si quedan 8 (bit >= 7, con signo) de la palabra; si no, los que quedan (slw) y el resto de la palabra
 * siguiente (srw por bit + 25), bit += 24. El asm guarda ptr + 4 antes de leer la palabra nueva por el ptr viejo. */
u32 getByte(HVQM4BitBuf* bb) {
    u32 a = GADDR(bb);
    s32 bit = (s32)H4_R32(a + BB_BIT);
    u32 r;

    if (bit >= 7) {
        r = PPC_SRW(H4_R32(a + BB_PAL), (u32)bit - 7);
        bit = (s32)((u32)bit - 8);
    } else {
        u32 p = H4_R32(a + BB_PTR);
        u32 pal = H4_R32(a + BB_PAL);
        H4_W32(a + BB_PTR, p + 4);
        r = PPC_SLW(pal, 7 - (u32)bit);
        /* RKO (23/11/26 09:56) — T8.20 (orq): la palabra del flujo byte a byte (puede ir sin alinear: lwz lo admite, un gu32 no; UBSan en check.sh) */
        H4_W32(a + BB_PAL, ((u32)H4_R8(p) << 24) | ((u32)H4_R8(p + 1) << 16) | ((u32)H4_R8(p + 2) << 8) | H4_R8(p + 3));
        r |= PPC_SRW(H4_R32(a + BB_PAL), (u32)bit + 25);
        bit = (s32)((u32)bit + 24);
    }
    H4_W32(a + BB_BIT, bit);
    return r & 0xFF;
}

/* un nodo del árbol en preorden (el asm se incrusta a sí mismo dos niveles; mismo orden de lecturas y escrituras):
 * bit 1 → nodo interno: pos = arbol->pos++ (se toma antes de leer los hijos), hijos[0][pos] = (s16) izquierdo (se guarda antes
 * de leer el derecho), hijos[1][pos] = (s16) derecho; devuelve (s16) pos.
 * bit 0 → hoja: b = getByte; con signo (lbl_8024E5F8 != 0) y (s16) b > 0x7F, v = b − 0x100; hijos[0][b] = (s16) slw((s16) v,
 * escala); devuelve b.
 * RKO (23/11/26 06:54) — T8.20 (A): tope de profundidad H4_PROF_MAX. Un árbol bueno tiene como mucho 256 nodos internos (hijos de 0x200), así
 * que nunca pasa de ~257 niveles; un flujo roto (todo unos) recursa sin fin: la consola desborda la pila del hilo decodificador y
 * pisa memoria, el port aborta con GUEST_CRASH antes de desbordar la pila del host (en ppcdiff el asm sale «pila sombra llena»).
 * RKO (23/11/26 07:39) — T8.20 (R): por qué 0x400 no corta nada que la consola decodifique: el hilo del reproductor (fn_800CB120 →
 * fn_800CB378 → fn_800CB8CC → HVQM4DecodeIpic) tiene 0x2000 B de pila
 * (h4m_load_ → fn_800CAC08 con r6 = 0x2000 → OSCreateThread, r7) y _readTree gasta 0x30 B cada 3 niveles (stwu −0x30; se incrusta
 * dos niveles), así que la consola se sale de su pila hacia los ~500 niveles, antes del tope; desde ahí ya no se puede imitar (pisa
 * con sus marcos lo que haya debajo). En el host, 0x400 niveles de h4_readtree son ~48 KiB (marco de 0x30 en x86-64) de los 256 KiB
 * de la corrutina (CORO_STACK_SIZE). */
#define H4_PROF_MAX 0x400
static s16 h4_readtree(HVQM4Tree* arbol, HVQM4BitBuf* bb, u32 prof) {
    u32 ar = GADDR(arbol);
    u32 a = GADDR(bb);

    if (prof > H4_PROF_MAX) GUEST_CRASH();
    if (hvqm4_bit(a)) {
        u32 pos = H4_R32(ar + AR_POS);
        s16 hijo;
        H4_W32(ar + AR_POS, pos + 1);
        hijo = h4_readtree(arbol, bb, prof + 1);
        H4_W32(ar + AR_H0 + pos * 4, (s32)hijo);
        hijo = h4_readtree(arbol, bb, prof + 1);
        H4_W32(ar + AR_H1 + pos * 4, (s32)hijo);
        return (s16)pos;
    } else {
        u32 b = getByte(bb);
        u32 v = b;
        if (lbl_8024E5F8.v != 0 && (s16)b > 0x7F) v = b - 0x100;
        H4_W32(ar + AR_H0 + (u32)(s32)(s16)b * 4, (s32)(s16)PPC_SLW((u32)(s32)(s16)v, lbl_8024E5FC.v));
        return (s16)b;
    }
}

s16 _readTree(HVQM4Tree* arbol, HVQM4BitBuf* bb) {
    return h4_readtree(arbol, bb, 0);
}

/* fija signo y escala (globales del DOL), pos = 0x100 y lee el árbol si el flujo no está vacío (tam != 0); si no, raíz 0 */
void readTree(HVQM4BitBufTree* bt, u32 con_signo, u32 escala) {
    u32 ar = bt->arbol;

    lbl_8024E5F8.v = con_signo;
    lbl_8024E5FC.v = escala;
    H4_W32(ar + AR_POS, 0x100);
    if (bt->buf.tam != 0)
        H4_W32(ar + AR_RAIZ, (s32)_readTree(DP(HVQM4Tree, ar), &bt->buf));
    else
        H4_W32(ar + AR_RAIZ, 0);
}

/* el tipo (número de bases) de cada bloque, en el byte +1 de su HVQM4BlockData; paso de 2 B y +4 B al final de cada fila (el borde).
 * Racha: un valor 0 lee la racha (32 bits, sin truncar) y los «racha» bloques siguientes van a 0. Luma con bnum[0]/bnumrun[0] sobre
 * el plano 0; croma con bnum[1]/bnumrun[1] y las medidas del plano 1: U ← v & 0xF, V ← (v >> 4) & 0xF a la vez. La racha empieza en
 * 0 en cada mitad. */
void Ipic_BasisNumDec(HVQM4VideoState* st) {
    u32 s = GADDR(st);
    u32 d, du, dv, rle;
    s32 x, y, w;

    rle = 0;
    d = H4_R32(s + 0x04);
    w = H4_R16(s + 0x08);
    for (y = H4_R16(s + 0x0A); y > 0; y--) {
        for (x = w; x > 0; x--) {
            if (rle == 0) {
                s16 v = (s16)hvqm4_huff(s + 0x618C);
                if (v == 0) rle = (u32)hvqm4_huff(s + 0x61B4);
                H4_W8(d + 1, v);
            } else {
                rle--;
                H4_W8(d + 1, 0);
            }
            d += 2;
        }
        d += 4;
    }

    rle = 0;
    du = H4_R32(s + 0x38 + 0x04);
    dv = H4_R32(s + 0x70 + 0x04);
    w = H4_R16(s + 0x38 + 0x08);
    for (y = H4_R16(s + 0x38 + 0x0A); y > 0; y--) {
        for (x = w; x > 0; x--) {
            if (rle == 0) {
                s16 v = (s16)hvqm4_huff(s + 0x61A0);
                if (v == 0) rle = (u32)hvqm4_huff(s + 0x61C8);
                H4_W8(du + 1, v & 0xF);
                H4_W8(dv + 1, (v >> 4) & 0xF);
            } else {
                rle--;
                H4_W8(du + 1, 0);
                H4_W8(dv + 1, 0);
            }
            du += 2;
            dv += 2;
        }
        du += 4;
        dv += 4;
    }
}

/* el DC de cada bloque (byte +0), los tres planos con dcv[i]/dcrun[i] (la racha empieza en 0 en cada plano). Cada valor nuevo suma
 * códigos mientras el código sea <= dc_min o >= dc_max (cmpw; dc_max/dc_min se leen al empezar el valor); suma 0 → se lee la racha.
 * Predicción: prev = el DC de encima (paso = bw2 bloques; en la 1.ª fila, el borde); por bloque d = prev + suma, y luego
 * prev = (arriba_derecha + (u8) d + 1) >> 1 (srawi); arriba_derecha se lee antes de guardar d. */
void IpicDcvDec(HVQM4VideoState* st) {
    u32 s = GADDR(st);
    u32 pl, bt, d, a, paso, rle, suma, n, prev, sig;
    s32 i, x, y, w, mx, mn;

    for (i = 0; i < 3; i++) {
        pl = s + 0x38 * (u32)i;
        bt = s + 0x14 * (u32)i;
        paso = H4_R16(pl + 0x0C);
        w = H4_R16(pl + 0x08);
        d = H4_R32(pl + 0x04);
        rle = 0;
        for (y = H4_R16(pl + 0x0A); y > 0; y--) {
            a = d - paso * 2;
            prev = H4_R8(a);
            for (x = w; x > 0; x--) {
                suma = 0;
                if (rle == 0) {
                    mx = (s32)H4_R32(s + 0x8190);
                    mn = (s32)H4_R32(s + 0x8194);
                    do {
                        n = (u32)hvqm4_huff(bt + 0x60D8);
                        suma += n;
                    } while (mn >= (s32)n || (s32)n >= mx);
                    if (suma == 0) rle = (u32)hvqm4_huff(bt + 0x6114);
                } else {
                    rle--;
                }
                suma += prev;
                a += 2;
                sig = H4_R8(a);
                H4_W8(d, suma);
                d += 2;
                prev = (u32)PPC_SRAW((s32)(sig + (suma & 0xFF) + 1), 1);
            }
            d += 4;
        }
    }
}
