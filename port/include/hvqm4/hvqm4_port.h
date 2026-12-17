/* RKO (23/11/26 06:44) — T8.20 (C): contrato del decodificador HVQM4 de Hudson en el C del port (port/src/hvqm4/: dec_bits.c A, dec_aot.c B,
 * dec_ipic.c C; T8.21 añade lo P/B y decsnd). El DOL tiene un solo TU (hvqm4/dec/hvqm4dec.c, asm en
 * build/G4NJDA/asm/hvqm4/dec/hvqm4dec.s); el port lo parte en piezas, todas con este contrato.
 *
 * - DECISIÓN 16 (ADR 007): todo el estado vive en la RAM de consola (rollback gratis), solo enteros. Las estructuras son DISC_STRUCT
 *   (big-endian, como en la consola) con los desplazamientos del asm del DOL; los punteros dentro de ellas son gmem_u32 (DP()/DP_SET()/
 *   GADDR()), nunca punteros del host. Nada de `long` ni de estáticos del host: las tablas y los parámetros de readTree son las
 *   globales del DOL (lbl_8024DBB8…lbl_8024E5FC, en su .bss).
 * - Las funciones reciben punteros del host a la RAM de consola (como el C de MusyX): el SeqObj/VideoState/workbuff del reproductor y la
 *   StackState de IpicPlaneDec (una local: la pila del juego es de consola, así que su dirección vale también como dirección de consola).
 * - Los argumentos enteros son u32/s32 (el registro entero, como lo ve el asm): las truncaciones (clrlwi, extsh…) las hace cada
 *   función donde las hace el asm. Así el arnés de ppcdiff puede pasar los registros tal cual.
 * - La versión del formato es la 1.5 de GNT4 (no la 1.3): VideoState de 0x81A0 B (HVQM4BuffSize: 0x10000 − 0x7E60), con TRES mapas del
 *   nido de 70 × 38 (nido, mínimo y máximo: MakeNestMinMax), no uno como en otras versiones.
 * - Nombres de tipos de wowjinxy/KAR (include/kar/hvqm/HVQM4PlayerDx.h, CC0): HVQM4SeqObj, HVQM4VideoInfo. El resto, nombres propios;
 *   los desplazamientos salen del asm (HVQM4InitDecoder, HVQM4SetBuffer, HVQM4DecodeIpic/Bpic, MakeNestMinMax, IntraAotBlock).
 * - Cambios a este contrato: solo avisando en build/t820/AVISOS.md (A, B y D compilan contra él).
 * - RKO (23/11/26 10:21) — T8.21 (C): ampliado con lo P/B (HVQM4MCPlane y las 15); cambios, avisando en build/t821/AVISOS.md. */
#ifndef SCON4_HVQM4_PORT_H
#define SCON4_HVQM4_PORT_H

#include <stddef.h>

#include "guest/gmem.h"
#include "guest/gtypes.h"
#include "guest/ppcint.h" /* RKO (23/11/26 07:39) — T8.20 (R): PPC_SRW de hvqm4_bit */
/* RKO (23/11/26 10:24) — T8.21 (C): _MotionComp_xx ('_' + mayúscula) es guest__MotionComp_xx en el port (tools/gen_guest.py).
 * RKO (23/11/26 12:55) — T8.21 (cierre): con __has_include, como os/card.h: el chequeo de prototipos de check.sh compila sin gen/. */
#if __has_include("gnames.h")
#include "gnames.h"
#endif

/* ---- Árbol de Huffman (0x1008). _readTree lo llena: pos = siguiente nodo interno libre (readTree lo pone a 0x100), raiz = el
 * nodo raíz (readTree: el valor de _readTree con extsh, o 0 si el flujo está vacío), hijos[0/1][nodo] = nodo hijo o, en las hojas
 * (< 0x100), el valor de la hoja ya escalado (readTree con signo y escala: lbl_8024E5F8/lbl_8024E5FC). */
typedef struct DISC_STRUCT HVQM4Tree {
    u32 pos;               /* 0x0 */
    s32 raiz;              /* 0x4 */
    u32 hijos[2][0x200];   /* 0x8: [0] en 0x8, [1] en 0x808 */
} HVQM4Tree;
GMEM_ASSERT_SIZE(HVQM4Tree, 0x1008);

/* ---- Lector de bits (0x10). setCode (en línea en HVQM4DecodeIpic): tam = u32 del flujo, ptr = flujo + 4 (0 si tam == 0), bit = −1.
 * getBit/getByte leen palabras de 32 bits big-endian por ptr (ptr += 4 al recargar `palabra`) y bajan `bit` (31…0, −1 = vacía). */
typedef struct DISC_STRUCT HVQM4BitBuf {
    gmem_u32 ptr;          /* 0x0: u8* de consola (siguiente palabra) */
    u32 tam;               /* 0x4 */
    u32 palabra;           /* 0x8: la palabra cargada */
    s32 bit;               /* 0xC: el siguiente bit de `palabra` (−1 = cargar otra) */
} HVQM4BitBuf;
GMEM_ASSERT_SIZE(HVQM4BitBuf, 0x10);

/* lector + su árbol (0x14); varios comparten árbol (HVQM4SetBuffer) y el árbol viaja en el primer flujo de cada grupo */
typedef struct DISC_STRUCT HVQM4BitBufTree {
    HVQM4BitBuf buf;       /* 0x0 */
    gmem_u32 arbol;        /* 0x10: HVQM4Tree* de consola */
} HVQM4BitBufTree;
GMEM_ASSERT_SIZE(HVQM4BitBufTree, 0x14);

/* ---- Bloque 4×4 del mapa de un plano (2 B): valor DC y tipo (0 = WeightImBlock, 8 = DC plano, 6 = sin comprimir, 1 = GetAot1,
 * otro = GetAotSum con ese número de bases). Los bordes llevan {0x7F, 0xFF} (HVQM4SetBuffer). */
typedef struct DISC_STRUCT HVQM4BlockData {
    u8 valor;              /* 0x0 */
    u8 tipo;               /* 0x1 */
} HVQM4BlockData;
GMEM_ASSERT_SIZE(HVQM4BlockData, 2);

/* ---- Descriptor de plano (0x38), HVQM4SetBuffer (plano 0 con muestreo 1×1; 1 y 2 con h_samp/v_samp del SeqObj) */
typedef struct DISC_STRUCT HVQM4PlaneDesc {
    gmem_u32 borde;        /* 0x00: HVQM4BlockData* de consola, el mapa con su borde (el primero tras el VideoState) */
    gmem_u32 datos;        /* 0x04: borde + bw2 + 1 (el primer bloque de verdad) */
    u16 bw;                /* 0x08: bloques 4×4 a lo ancho (plano 0: ancho >> 2; 1-2: divw(ancho, h_samp·4)) */
    u16 bh;                /* 0x0A: bloques a lo alto */
    u16 bw2;               /* 0x0C: bw + 2 (con borde) = paso del mapa en bloques */
    u16 bh2;               /* 0x0E: bh + 2 */
    u16 mcb_off[4];        /* 0x10: {0, bw2, bw2 + 1, 1} */
    u32 pb_off[4];         /* 0x18: {0, ancho·4, ancho·4 + 4, 4} (en muestras) */
    u16 ancho;             /* 0x28: ancho del plano en muestras (= paso en bytes de la imagen) */
    u16 alto;              /* 0x2A */
    u32 tam;               /* 0x2C: ancho·alto (HVQM4DecodeIpic avanza `present` en esto por plano) */
    u8 dx;                 /* 0x30: desplazamiento horizontal del muestreo (h_samp == 2) */
    u8 dy;                 /* 0x31 */
    u8 pbx;                /* 0x32: 2 >> dx */
    u8 pby;                /* 0x33: 2 >> dy */
    u8 pbn;                /* 0x34: pbx·pby */
    u8 pad35[3];           /* 0x35 */
} HVQM4PlaneDesc;
GMEM_ASSERT_SIZE(HVQM4PlaneDesc, 0x38);

#define HVQM4_NIDO_W   70
#define HVQM4_NIDO_H   38
#define HVQM4_NIDO_TAM (HVQM4_NIDO_W * HVQM4_NIDO_H) /* 0xA64 */

/* ---- El estado del decodificador (0x81A0) = el principio del workbuff; los mapas de bloques de los 3 planos van detrás
 * (HVQM4SetBuffer). Los árboles que comparte cada grupo de lectores (HVQM4SetBuffer):
 *   arboles[0] dcv[0..2]; arboles[1] dcrun[0..2] y bnumrun[0..1]; arboles[2] aot[0..2]; arboles[3] bnum[0..1];
 *   arboles[4] mvh, mvv; arboles[5] mcproc, mctype. */
typedef struct DISC_STRUCT HVQM4VideoState {
    HVQM4PlaneDesc planos[3];        /* 0x0000 */
    HVQM4Tree arboles[6];            /* 0x00A8 */
    HVQM4BitBufTree dcv[3];          /* 0x60D8: valores DC (árbol con signo, escala dc_shift) */
    HVQM4BitBufTree dcrun[3];        /* 0x6114: rachas de DC nulos */
    HVQM4BitBufTree aot[3];          /* 0x6150: índices/coeficientes de las bases AOT (escala 2) */
    HVQM4BitBufTree bnum[2];         /* 0x618C: número de bases (tipo de bloque); [0] luma, [1] croma */
    HVQM4BitBufTree bnumrun[2];      /* 0x61B4: rachas del número de bases */
    HVQM4BitBuf fijo[3];             /* 0x61DC: bytes sin comprimir (bloques tipo 6, posiciones de bases), se leen por ptr++ */
    HVQM4BitBufTree mvh;             /* 0x620C: P/B (T8.21) */
    HVQM4BitBufTree mvv;             /* 0x6220 */
    HVQM4BitBufTree mcproc;          /* 0x6234 */
    HVQM4BitBufTree mctype;          /* 0x6248 */
    u16 nido_w;                      /* 0x625C: 70 si apaisado, si no 38 */
    u16 nido_h;                      /* 0x625E: 38 / 70 */
    u8 apaisado;                     /* 0x6260: ancho >= alto (la fórmula sin saltos del asm) */
    u8 nido[HVQM4_NIDO_TAM];         /* 0x6261: MakeNest (lo leen las P de después) */
    u8 nido_min[HVQM4_NIDO_TAM];     /* 0x6CC5: MakeNestMinMax */
    u8 nido_max[HVQM4_NIDO_TAM];     /* 0x7729: MakeNestMinMax */
    u8 pad818d[3];                   /* 0x818D */
    s32 dc_max;                      /* 0x8190: 0x7F << dc_shift (slw) */
    s32 dc_min;                      /* 0x8194: −0x80 << dc_shift (slw) */
    u8 aot_shift;                    /* 0x8198: byte 1 del fotograma (IntraAotBlock: desplazamiento del DC) */
    u8 dc_shift_pb;                  /* 0x8199: lo escribe DecodeBpic/Ppic (T8.21); la I no lo toca */
    /* RKO (23/11/26 10:21) — T8.21 (C): HVQM4DecodeBpic: 0x8198 = fotograma[1], 0x8199 = [0], 0x819A = [2], 0x819C = [3], 0x819B = [4], 0x819D = [5].
     * BpicPlaneDec lee los bits de resolución del vector en 0x819A + (proc − 1) (h) y 0x819C + (proc − 1) (v), proc = 1 pasada, 2 futura
     * (con proc = 3 el asm lee 0x819C/0x819E: se calcula por dirección, como el asm). */
    u8 mc_res_h[2];                  /* 0x819A: [0] pasada (fotograma[2]), [1] futura (fotograma[4]) */
    u8 mc_res_v[2];                  /* 0x819C: [0] pasada (fotograma[3]), [1] futura (fotograma[5]) */
    u8 pad819e[2];                   /* 0x819E */
} HVQM4VideoState;
GMEM_ASSERT_SIZE(HVQM4VideoState, 0x81A0);
_Static_assert(offsetof(HVQM4VideoState, arboles) == 0x00A8, "arboles");
_Static_assert(offsetof(HVQM4VideoState, dcv) == 0x60D8, "dcv");
_Static_assert(offsetof(HVQM4VideoState, dcrun) == 0x6114, "dcrun");
_Static_assert(offsetof(HVQM4VideoState, aot) == 0x6150, "aot");
_Static_assert(offsetof(HVQM4VideoState, bnum) == 0x618C, "bnum");
_Static_assert(offsetof(HVQM4VideoState, bnumrun) == 0x61B4, "bnumrun");
_Static_assert(offsetof(HVQM4VideoState, fijo) == 0x61DC, "fijo");
_Static_assert(offsetof(HVQM4VideoState, mvh) == 0x620C, "mvh");
_Static_assert(offsetof(HVQM4VideoState, mctype) == 0x6248, "mctype");
_Static_assert(offsetof(HVQM4VideoState, nido_w) == 0x625C, "nido_w");
_Static_assert(offsetof(HVQM4VideoState, apaisado) == 0x6260, "apaisado");
_Static_assert(offsetof(HVQM4VideoState, nido) == 0x6261, "nido");
_Static_assert(offsetof(HVQM4VideoState, nido_min) == 0x6CC5, "nido_min");
_Static_assert(offsetof(HVQM4VideoState, nido_max) == 0x7729, "nido_max");
_Static_assert(offsetof(HVQM4VideoState, dc_max) == 0x8190, "dc_max");
_Static_assert(offsetof(HVQM4VideoState, aot_shift) == 0x8198, "aot_shift");

/* ---- SeqObj (lo reserva el reproductor) y VideoInfo (de la cabecera del .h4m), nombres de KAR (CC0) */
typedef struct DISC_STRUCT HVQM4SeqObj {
    gmem_u32 estado;       /* 0x0: HVQM4VideoState* de consola (= workbuff, HVQM4SetBuffer) */
    u16 ancho;             /* 0x4 */
    u16 alto;              /* 0x6 */
    u8 h_samp;             /* 0x8 */
    u8 v_samp;             /* 0x9 */
    u8 pada[2];            /* 0xA: nadie lo lee ni lo escribe */
} HVQM4SeqObj;
GMEM_ASSERT_SIZE(HVQM4SeqObj, 0xC);

typedef struct DISC_STRUCT HVQM4VideoInfo {
    u16 ancho;             /* 0x0 */
    u16 alto;              /* 0x2 */
    u8 h_samp;             /* 0x4 */
    u8 v_samp;             /* 0x5 */
    u8 modo;               /* 0x6: nadie lo lee en la I */
    u8 pad7;
} HVQM4VideoInfo;
GMEM_ASSERT_SIZE(HVQM4VideoInfo, 0x8);

/* ---- La StackState de IpicPlaneDec (0x18, local en sp+8 del asm) que recorren IpicLineDec/IpicBlockDec */
typedef struct DISC_STRUCT HVQM4IpicState {
    u32 plano;             /* 0x00: índice del plano (IntraAotBlock lo recibe) */
    gmem_u32 fila_ant;     /* 0x04: HVQM4BlockData* de consola, encima del bloque actual (en la 1.ª fila, la misma) */
    gmem_u32 fila_act;     /* 0x08: el siguiente bloque de la fila actual */
    gmem_u32 fila_sig;     /* 0x0C: debajo (en la última fila, la misma) */
    HVQM4BlockData sig;    /* 0x10: el bloque de la derecha */
    HVQM4BlockData act;    /* 0x12: el bloque actual */
    u8 val_izq;            /* 0x14: el DC de la izquierda que se usa para predecir */
    u8 pad15[3];
} HVQM4IpicState;
GMEM_ASSERT_SIZE(HVQM4IpicState, 0x18);

/* ---- RKO (23/11/26 10:21) — T8.21 (C): el estado de cada plano de BpicPlaneDec (0x34, local: tres seguidas en sp+0xC del asm, tras el SeqObj* en
 * sp+0x8) que recorren spread_PB_descMap, decode_PB_cc, MCBlockDecDCNest y MCBlockDecMCNest (reciben el puntero a la primera, mc[0]; las
 * otras dos van a +0x34 y +0x68). BpicPlaneDec lo llena por plano (bucle de 3) antes de spread_PB_descMap, que usa los mismos cursores
 * para recorrer el mapa; al volver, BpicPlaneDec rehace bloque/fila (= planos[k].datos) y present (k = 0: present; 1-2: + tam de los
 * anteriores). En cada fila de macrobloques: dst = present; por macrobloque (8 muestras de luma): bloque += pbx·2, dst += paso_x; por
 * fila: present += paso_y, fila += bw2pby·2, bloque = fila. ref la elige BpicPlaneDec cuando cambia el proc del bloque (1: pasada,
 * 2-3: futura); antes del primer cambio el asm no la escribe (basura de pila: aquí 0). */
typedef struct DISC_STRUCT HVQM4MCPlane {
    u32 racha;             /* 0x00: racha de bnumrun (decode_PB_cc; mc[0] luma, mc[1] croma U+V); BpicPlaneDec la pone a 0 */
    /* RKO (23/11/26 11:18) — T8.21 (R): «racha» (antes «cero»: el asm la lee y escribe en decode_PB_cc, 801DBBEC-801DBE88) */
    s32 dc;                /* 0x04: 0x7F al empezar; spread_PB_descMap acumula aquí el DC (predicción) */
    gmem_u32 bloque;       /* 0x08: HVQM4BlockData* de consola, el bloque actual del mapa */
    gmem_u32 fila;         /* 0x0C: HVQM4BlockData* de consola, el principio de la fila de bloques */
    gmem_u32 present;      /* 0x10: u8* de consola, el principio de la fila de macrobloques en la imagen presente */
    gmem_u32 dst;          /* 0x14: u8* de consola, el macrobloque actual en la presente */
    gmem_u32 ref;          /* 0x18: u8* de consola, pasada o futura (el plano entero) */
    gmem_u32 pasada;       /* 0x1C: u8* de consola, el plano en la imagen pasada */
    gmem_u32 futura;       /* 0x20: u8* de consola, el plano en la imagen futura */
    u16 paso_x;            /* 0x24: 8 >> dx (sraw; sth) */
    u16 pad26;             /* 0x26: el asm no lo escribe */
    u32 paso_y;            /* 0x28: (8 >> dy)·ancho (mullw) */
    u32 pbx;               /* 0x2C: planos[k].pbx (bloques 4×4 por macrobloque a lo ancho) */
    u32 bw2pby;            /* 0x30: bw2·pby (bloques del mapa por fila de macrobloques) */
} HVQM4MCPlane;
GMEM_ASSERT_SIZE(HVQM4MCPlane, 0x34);

/* ---- Globales del DOL (.bss del TU; nombres de symbols.txt) */
extern u8 lbl_8024DBB8[0x200];   /* tabla de recorte: [i + 0x80] = clamp(i, 0, 255), i = −0x80…0x17F (HVQM4InitDecoder) */
extern gs32 lbl_8024DDB8[0x10];  /* [0] = 0, [i] = (0x1000 / (i·16))·16 (HVQM4InitDecoder) */
extern gs32 lbl_8024DDF8[0x200]; /* [0] = 0, [i] = 0x1000 / i (HVQM4InitDecoder; lo usan las P) */
extern gu32 lbl_8024E5F8;        /* readTree: con signo (lo lee _readTree) */
extern gu32 lbl_8024E5FC;        /* readTree: escala (desplazamiento de las hojas) */
#define HVQM4_RECORTE (lbl_8024DBB8 + 0x80) /* HVQM4_RECORTE[v] con v en −0x80…0x17F */

/* acceso cómodo */
#define HVQM4_VS(seq) DP(HVQM4VideoState, (seq)->estado)

/* ---- getBit y decodeHuff en línea (el asm los repite en línea en cada llamador; T8.21 los necesita también en lo P/B).
 * RKO (23/11/26 07:39) — T8.20 (R): una sola copia en el contrato (antes, h4_bit/h4_huff en dec_bits.c, de A, y aot_hoja en dec_aot.c, de B:
 * equivalentes). Direcciones de consola en u32 (bb/bt = HVQM4BitBuf/HVQM4BitBufTree de consola) y el orden de lecturas y escrituras del
 * asm: con bit < 0 guarda ptr + 4 y luego lee la palabra por el ptr viejo, bit = 31; devuelve el bit «bit» (srw de 6 bits) y baja bit.
 * hvqm4_huff baja desde la raíz mientras el nodo sea >= 0x100 (cmpwi: con signo) por hijos[bit][nodo] y devuelve hijos[0][hoja] entero
 * (32 bits; cada llamador trunca donde trunca el asm). */
static inline u32 hvqm4_bit(u32 bb) {
    s32 bit = (s32)DP(gu32, bb + 0xC)->v;
    u32 pal;

    if (bit < 0) {
        u32 p = DP(gu32, bb)->v;
        DP(gu32, bb)->v = p + 4;
        /* RKO (23/11/26 09:50) — T8.20 (orq): la palabra del flujo, byte a byte: el fotograma puede ir sin alinear (lwz de Gekko lo admite; en C
         * un gu32 sin alinear es indefinido, lo cazó UBSan en check.sh, y la Vita no lo garantiza). Como el rd32 de dec_aot.c. */
        pal = ((u32)DP(gu8, p)->v << 24) | ((u32)DP(gu8, p + 1)->v << 16) | ((u32)DP(gu8, p + 2)->v << 8) | DP(gu8, p + 3)->v;
        DP(gu32, bb + 0x8)->v = pal;
        bit = 0x1F;
    } else {
        pal = DP(gu32, bb + 0x8)->v;
    }
    DP(gu32, bb + 0xC)->v = (u32)bit - 1;
    return PPC_SRW(pal, (u32)bit) & 1;
}
static inline s32 hvqm4_huff(u32 bt) {
    u32 ar = DP(gu32, bt + 0x10)->v;
    s32 nodo = (s32)DP(gu32, ar + 0x4)->v;

    while (nodo >= 0x100) {
        u32 b = hvqm4_bit(bt);
        nodo = (s32)DP(gu32, ar + (b << 11) + (u32)nodo * 4 + 0x8)->v;
    }
    return (s32)DP(gu32, ar + (u32)nodo * 4 + 0x8)->v;
}

/* ---- Las 21 de T8.20 (firmas desde el asm: r3, r4…; retorno en r3) ---- */
/* A: bits y árboles (dec_bits.c) */
s16 _readTree(HVQM4Tree* arbol, HVQM4BitBuf* bb);                 /* el llamador hace extsh */
u32 getByte(HVQM4BitBuf* bb);                                     /* clrlwi 24 */
u32 getBit(HVQM4BitBuf* bb);                                      /* clrlwi 31 */
void readTree(HVQM4BitBufTree* bt, u32 con_signo, u32 escala);
void Ipic_BasisNumDec(HVQM4VideoState* st);
void IpicDcvDec(HVQM4VideoState* st);
/* B: nidos y AOT (dec_aot.c) */
void MakeNest(HVQM4VideoState* st, u32 nido_x, u32 nido_y);       /* lhz del fotograma +4/+6 */
void MakeNestMinMax(HVQM4VideoState* st);
void WeightImBlock(u8* dst, u32 paso, u32 valor, u32 arriba, u32 abajo, u32 izq, u32 der); /* clrlwi 24 de cada valor */
void IntraAotBlock(HVQM4VideoState* st, u8* dst, u32 paso, u32 valor, u32 tipo, u32 plano);
s32 GetAotSum(HVQM4VideoState* st, gs32 res[16], u32 nbases, u32 plano); /* res y suma en big-endian (stw): B, 06:44 */
s32 GetAotBasis(HVQM4VideoState* st, u8 base[16], gs32* suma, u32 plano);
s32 GetAot1(HVQM4VideoState* st, gs32 res[16], u32 plano);
/* C: fotogramas I y API (dec_ipic.c) */
void IpicBlockDec(HVQM4VideoState* st, u8* dst, u32 paso, HVQM4IpicState* ss);
void IpicLineDec(HVQM4VideoState* st, u8* dst, u32 paso, HVQM4IpicState* ss, u32 bw);
void IpicPlaneDec(HVQM4VideoState* st, u32 plano, u8* dst);
void HVQM4InitDecoder(void);
void HVQM4InitSeqObj(HVQM4SeqObj* seq, HVQM4VideoInfo* info);
u32 HVQM4BuffSize(HVQM4SeqObj* seq);
void HVQM4SetBuffer(HVQM4SeqObj* seq, void* workbuff);
void HVQM4DecodeIpic(HVQM4SeqObj* seq, const u8* fotograma, u8* present);

/* ---- RKO (23/11/26 10:21) — T8.21 (C): las 15 de P/B (firmas desde el asm y sus llamadores: r3, r4…, luego la pila; retorno en r3). Los punteros
 * que el asm calcula (con vectores, nidos de −16 filas…) se pasan como punteros del host (DP del llamador) y cada función vuelve a
 * GADDR para sumar en 32 bits de consola, como en T8.20. Las escrituras de palabras a la imagen (stw/stwx de las _MotionComp y del tipo 6
 * de MCBlockDecMCNest) y las lecturas de palabras del flujo (fijo[] de GetMCAotBasis y del tipo 6, lwz sin alinear) van byte a byte. */
/* A: compensación de movimiento y descriptores (dec_mc.c) */
void _MotionComp_00(u8* dst, u32 paso_dst, const u8* src, u32 paso_src); /* copia 4×4 */
void _MotionComp_10(u8* dst, u32 paso_dst, const u8* src, u32 paso_src); /* media horizontal (x + ½) */
void _MotionComp_01(u8* dst, u32 paso_dst, const u8* src, u32 paso_src); /* media vertical (y + ½) */
void _MotionComp_11(u8* dst, u32 paso_dst, const u8* src, u32 paso_src); /* media de 4 */
void decode_PB_cc(HVQM4VideoState* st, HVQM4MCPlane* mc, u32 solo_mc, u32 proc); /* (proc << 5 | solo_mc << 4) & 0xFF → tipo de los bloques */
void spread_PB_descMap(HVQM4SeqObj* seq, HVQM4MCPlane* mc);      /* r3 = SeqObj (lwz 0 = estado; lhz 4/6 = ancho/alto) */
/* B: AOT y bloques con movimiento (dec_pbaot.c) */
void PrediAotBlock(HVQM4VideoState* st, u8* dst, const u8* ref, u32 paso, u32 tipo, const u8* nido, u32 paso_nido, u32 plano,
                   u32 medio_x, u32 medio_y);                     /* tipo = bajo nibble; medio_x/y en la pila (sp+8, sp+0xC) */
s32 GetMCAotSum(HVQM4VideoState* st, gs32 res[16], u32 nbases, const u8* nido, u32 paso_nido, u32 plano); /* nbases = tipo − 1 */
s32 GetMCAotBasis(HVQM4VideoState* st, u8 base[16], gs32* suma, const u8* nido, u32 paso_nido, u32 plano);
s32 GetMCAot1(HVQM4VideoState* st, gs32 res[16], const u8* nido, u32 paso_nido, u32 plano);
void MCBlockDecMCNest(HVQM4VideoState* st, HVQM4MCPlane* mc, u32 x, u32 y); /* x, y en medias muestras de luma (con el vector) */
void MCBlockDecDCNest(HVQM4VideoState* st, HVQM4MCPlane* mc);
/* C: planos P/B y API (dec_pb.c) */
void BpicPlaneDec(HVQM4SeqObj* seq, u8* present, u8* pasada, u8* futura);
void HVQM4DecodePpic(HVQM4SeqObj* seq, const u8* fotograma, u8* present, u8* pasada); /* = Bpic con futura = present (mr r7, r5) */
void HVQM4DecodeBpic(HVQM4SeqObj* seq, const u8* fotograma, u8* present, u8* pasada, u8* futura);

/* ---- RKO (23/11/26 10:25) — T8.21 (E): audio del vídeo (decsnd.c; hvqm4/decsnd/ del DOL). El estado de HVQM4DecSoundCreate (0x24 B, lo reserva el
 * reproductor): las 8 B de la información de audio de la cabecera del .h4m (+0x3C), el estado del decodificador en +8 (las Adpcm/Adp8x
 * reciben estado + 8) y en +0x20 el byte de formato como u32. Todo se toca byte a byte (decsnd.c). */
typedef struct DISC_STRUCT HVQM4DecSound {
    u8 canales;            /* 0x00: 1 = mono (Decode: Ch1), otro = estéreo */
    u8 bits;               /* 0x01: 0x10 en GNT4; nadie lo lee */
    u8 formato;            /* 0x02: & 0x7F: 0 IMA, 1 PCM16, 4 Adp8x (solo estéreo); bit 0x80: la mitad de muestras */
    u8 pad03;              /* 0x03 */
    u32 frecuencia;        /* 0x04: 32028 en GNT4; nadie lo lee */
    s32 pred[2][2];        /* 0x08: {predictor, índice} del canal 0 (+0x08/+0x0C) y del 1 (+0x10/+0x14); Adp8x: predictores en +0x08/+0x10 */
    u8 pad18[8];           /* 0x18 */
    u32 formato_w;         /* 0x20: el byte de formato releído (MaxDecodeSize) */
} HVQM4DecSound;
GMEM_ASSERT_SIZE(HVQM4DecSound, 0x24);
HVQM4DecSound* HVQM4DecSoundCreate(const u8* info);          /* info = cabecera + 0x3C (player + 0x40) */
u32 HVQM4DecSoundClose(HVQM4DecSound* ds);
u32 HVQM4DecSoundDecode(HVQM4DecSound* ds, const u8* cab, u32 n, const u8* src, u32 trama, u8* dst); /* cab = cabecera de trama (8 B) */
u32 HVQM4DecSoundMaxDecodeSize(HVQM4DecSound* ds, u32 tam, u32 div);
void HVQM4DecodeAdpcmCh1(u8* st, const u8* src, u8* dst, u32 tipo, u32 n, u32 trama); /* st = estado + 8 */
void HVQM4DecodeAdpcmCh2(u8* st, const u8* src, u8* dst, u32 tipo, u32 n, u32 trama);
void HVQM4DecodePcm16Ch1(const u8* src, u8* dst, u32 tipo, u32 n, u32 trama);
void HVQM4DecodePcm16Ch2(const u8* src, u8* dst, u32 tipo, u32 n, u32 trama);
void HVQM4DecodeAdp8xCh2(u8* st, const u8* src, u8* dst, u32 tipo, u32 n, u32 trama);

#endif /* SCON4_HVQM4_PORT_H */
