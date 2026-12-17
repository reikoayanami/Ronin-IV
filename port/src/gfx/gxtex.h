/* RKO (28/11/26 02:07) — T9.9b (A): gxtex, las TEXTURAS DE GX EN FORMATOS DE LA VITA y su caché (ADR 008, línea «Texturas» y fila T9.9b;
 * docs/f9/imagen-spike.md §4: subir 96 texturas por frame cuesta 11 ms en la Vita, residentes 0,54 → la caché es obligatoria).
 * C99 puro: solo libc (malloc/free/memcpy/memset); nada de aurora, vitaGL ni GXM (los formatos destino son un enum propio con su
 * SCE_GXM_TEXTURE_FORMAT_* de ~/vitasdk/arm-vita-eabi/include/psp2/gxm.h escrito al lado); compila con arm-vita-eabi-gcc -std=c99
 * -pedantic -Wall -Wextra. Nada de %zu. Nunca escribe en la RAM de consola (M1 de T9.9a: convierte con la RAM quieta, dentro del frame).
 *
 * FORMATOS DESTINO (el porqué de cada uno; la semántica de GX, YAGCD «Texture formats» y el SDK GXTexFmt / GXTlutFmt):
 *   GX I4, I8      → GXTEX_I8    1 B/texel, I (I4: n·17, réplica de bits)        U8_RRRR: GX da I en R, G, B y A (no es L8 con A = 1)
 *   GX IA4, IA8    → GXTEX_IA8   2 B/texel, byte 0 = I, byte 1 = A (IA4: n·17)   U8U8_GRRR (A ← G = byte 1; R, G, B ← R = byte 0)
 *   GX RGB565, RGB5A3 → GXTEX_RGBA8 (RKO (28/11/26 08:32) — T9.9b (A), decisión del usuario: exacto; U5U6U5/U1U5U5U5 se muestrean como v/(2^n − 1)
 *                  y GX replica bits: 14 códigos de 5/6 bits daban otro entero (hallazgo de B). RGB5A3 con alfa: 3 bits replicados, que
 *                  U4U4U4U4 tampoco representa). GXTEX_565 y GXTEX_1555 ya no salen (quedan en el enum por el contrato).
 *   GX RGBA8       → GXTEX_RGBA8 bytes R, G, B, A                                 U8U8U8U8_ABGR (A en el byte alto del u32 LE)
 *   GX CMPR        → GXTEX_BC1   bloques BC1/DXT1 de 8 B TRANSCODIFICADOS, sin descomprimir: color0/color1 de u16 BE a LE y los 16
 *                                índices de 2 bits de «fila = byte, texel 0 en los bits 7-6» a «u32 LE, texel (x, y) en los bits
 *                                2·(4y + x)» (formato BC1 de la especificación: Microsoft «Block Compression (Direct3D 10)» / S3TC);
 *                                bloques en orden de filas (de izquierda a derecha y de arriba abajo), ceil(w/4)·ceil(h/4) por nivel
 *                                                                                UBC1_ABGR
 *                  SALVO (RKO (28/11/26 08:32) — T9.9b (A), decisión del usuario, opción 2b de R) si algún bloque de 3 colores (c0 ≤ c1) de algún nivel
 *                  usa el índice 3 en un texel dentro de ancho×alto: entonces la textura ENTERA → GXTEX_RGBA8 decodificada como GX (el índice 3
 *                  es el color medio con alfa 0 en GX y negro con alfa 0 en BC1: halo con bilineal y mezcla). Se cuenta en st.cmpr_rgba8.
 *   GX C4, C8      → GXTEX_P4 / GXTEX_P8: índices de 4/8 bits + paleta RGBA8 (16 / 256 entradas, bytes R, G, B, A) desde la TLUT
 *                                (IA8, RGB565 o RGB5A3: cada entrada convertida como la textura de ese formato)  P4_ABGR / P8_ABGR
 *   GX C14X2       → GXTEX_RGBA8 por la TLUT (índice & 0x3FFF): GXM no tiene paletas de 14 bits
 * Equivalentes GXM (valores de gxm.h): GXTEX_I8 0x00003000, GXTEX_IA8 0x07002000, GXTEX_565 0x05001000, GXTEX_1555 0x04001000,
 * GXTEX_RGBA8 0x0C000000, GXTEX_BC1 0x85000000, GXTEX_P4 0x94000000, GXTEX_P8 0x95000000 (GxTexVita.gxm). Con vitaGL de por medio el
 * backend fija el formato GXM a mano (vglGetGxmTexture + sceGxmTextureSetFormat/SetPalette): GL no tiene U8_RRRR ni paletas sin expandir.
 *
 * DISPOSICIÓN: LINEAL, una fila tras otra de arriba abajo (no swizzle). Porqué: gxm.h define SCE_GXM_TEXTURE_LINEAR («linear memory
 * layout», ancho y alto arbitrarios) frente a SWIZZLED (potencias de 2) y SWIZZLED_ARBITRARY; el juego tiene texturas que no son potencia
 * de 2 y lineal es lo único que se escribe sin conocer el orden interno de la GPU. Paso de fila = múltiplo de opc.alin_texeles texeles
 * (8 por defecto: el alineamiento que se usa con sceGxmTextureInitLinear, POR CONFIRMAR en la Vita en T9.13; 1 = filas compactas, como
 * glTexImage2D con GL_UNPACK_ALIGNMENT = 1). BC1: filas de bloques compactas (paso = ceil(w/4)·8). Cada nivel empieza en un múltiplo de
 * opc.alin_nivel bytes (16 = SCE_GXM_TEXTURE_ALIGNMENT). Bytes de relleno (fin de fila y entre niveles) = 0. En BC1, los texeles de los
 * bloques del borde que caen fuera de ancho×alto son los del relleno de GX tal cual (no se muestrean).
 * P4: dos texeles por byte; por defecto el texel PAR va en el nibble BAJO (convenio de PowerVR, POR CONFIRMAR en la Vita en T9.13); con
 * opc.p4_alto_primero = 1, en el alto (como GX y GL_PALETTE4_*_OES). La paleta empieza alineada a 64 (SCE_GXM_PALETTE_ALIGNMENT).
 *
 * MIPS: niveles = los de gxestado_tex_desc (gxestado.h): nivel i de max(1, ancho >> i) × max(1, alto >> i); en GX cada nivel ocupa sus
 * teselas enteras (gxestado_tam_textura) y en la Vita el suyo (en BC1, como mínimo un bloque de 4×4).
 *
 * TLUT: tlut = las entradas de la ranura en la RAM (u16 BE), tlut_entradas = las cargadas (BP 0x65); un índice ≥ tlut_entradas (o sin TLUT)
 * lee 0x0000 (se cuenta en GxTexVita.fuera_tlut): IA8 → (0,0,0,0), RGB565 → (0,0,0,255), RGB5A3 → (0,0,0,0).
 *
 * CACHÉ (GxTexCache): por (id y versión de la textura, id y versión de la TLUT) de gxestado (gxestado_id / gxestado_version, la clave la
 * compone gxtex_mapa: clase 3 = textura con física, formato, ancho, alto, niveles y formato de la TLUT; clase 4 = TLUT con física y
 * entradas; NUNCA en el GxEstado de gxtrad: cambiaría la numeración de ids que ve aurora). Tope de memoria (bytes de la Vita, datos +
 * paleta) con expulsión LRU de lo que no se usó en el frame en curso; si todo lo vivo es del frame, se pasa del tope (st.sobre_tope).
 *
 * USO (backend de la Vita, en el visitante de gxestado, por cada mapa pendiente de un dibujo, como emitir_texobj de gxtrad):
 *     GxTexCache c; gxtex_cache_iniciar(&c, NULL);
 *     por frame: gxtex_cache_frame(&c);  ... t = gxtex_mapa(&c, &es, r, m);  (NULL: el mapa no se muestrea, como aurora sin datos)
 *     gxtex_cache_cerrar(&c);
 * Sin caché: gxtex_describir + gxtex_convertir con los búferes del llamador. */
#ifndef SCON4_GFX_GXTEX_H
#define SCON4_GFX_GXTEX_H

#include <stdint.h>

#include "gxestado.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef enum GxTexFmtV {
    GXTEX_NINGUNO = 0,
    GXTEX_I8 = 1,    /* SCE_GXM_TEXTURE_FORMAT_U8_RRRR       0x00003000 */
    GXTEX_IA8 = 2,   /* SCE_GXM_TEXTURE_FORMAT_U8U8_GRRR     0x07002000 */
    GXTEX_565 = 3,   /* SCE_GXM_TEXTURE_FORMAT_U5U6U5_RGB    0x05001000 */
    GXTEX_1555 = 4,  /* SCE_GXM_TEXTURE_FORMAT_U1U5U5U5_ARGB 0x04001000 */
    GXTEX_RGBA8 = 5, /* SCE_GXM_TEXTURE_FORMAT_U8U8U8U8_ABGR 0x0C000000 */
    GXTEX_BC1 = 6,   /* SCE_GXM_TEXTURE_FORMAT_UBC1_ABGR     0x85000000 */
    GXTEX_P4 = 7,    /* SCE_GXM_TEXTURE_FORMAT_P4_ABGR       0x94000000 */
    GXTEX_P8 = 8     /* SCE_GXM_TEXTURE_FORMAT_P8_ABGR       0x95000000 */
} GxTexFmtV;

#define GXTEX_MAX_NIVELES 11u /* 1024 → 1: 11 niveles (GX: ancho y alto de 10 bits + 1) */
enum { GXTEX_OK = 0, GXTEX_ERR_FORMATO = -1, GXTEX_ERR_DATOS = -2, GXTEX_ERR_TAM = -3, GXTEX_ERR_MEMORIA = -4 };

/* la textura de GX (la entrada): fmt = GXTexFmt (0-6, 8-10, 14); datos = los bytes de la RAM de consola (bytes ≥ gxestado_tam_textura);
 * TLUT solo para C4/C8/C14X2: tlut_fmt = GXTlutFmt (0 IA8, 1 RGB565, 2 RGB5A3), tlut = u16 BE en la RAM, tlut_entradas (0 = sin TLUT) */
typedef struct GxTexGx {
    uint32_t fmt, ancho, alto, niveles;
    const uint8_t* datos;
    uint32_t bytes;
    uint32_t tlut_fmt, tlut_entradas;
    const uint8_t* tlut;
} GxTexGx;

typedef struct GxTexOpc {
    uint8_t alin_texeles;    /* paso de fila múltiplo de N texeles (potencia de 2, 1-64); 8 por defecto */
    uint8_t alin_nivel;      /* cada nivel en un múltiplo de N bytes (potencia de 2, 1-64); 16 por defecto */
    uint8_t p4_alto_primero; /* P4: 0 = texel par en el nibble bajo (por defecto), 1 = en el alto */
} GxTexOpc;

typedef struct GxTexNivel {
    uint32_t ancho, alto; /* texeles */
    uint32_t paso;        /* bytes entre filas (BC1: entre filas de bloques) */
    uint32_t desp;        /* desde GxTexVita.datos */
    uint32_t bytes;       /* paso · filas (BC1: · filas de bloques) */
} GxTexNivel;

/* la textura de la Vita (la salida) */
typedef struct GxTexVita {
    GxTexFmtV fmt;
    uint32_t gxm;            /* SceGxmTextureFormat equivalente */
    uint32_t ancho, alto, niveles;
    GxTexNivel nivel[GXTEX_MAX_NIVELES];
    uint32_t bytes;          /* todos los niveles (con el relleno) */
    uint32_t n_paleta;       /* 0, 16 (P4) o 256 (P8) entradas RGBA8 */
    uint32_t bytes_paleta;   /* 4·n_paleta */
    uint32_t bytes_gx;       /* los de la RAM de consola (gxestado_tam_textura) */
    uint32_t fuera_tlut;     /* gxtex_convertir: texeles / entradas de paleta que leyeron más allá de tlut_entradas */
    uint8_t* datos;          /* alineado a 16 (en la caché); gxtex_convertir lo apunta al búfer del llamador */
    uint8_t* paleta;         /* alineada a 64 (en la caché); NULL sin paleta */
    void* gpu;               /* del backend (la caché lo guarda y lo entrega a liberar) */
} GxTexVita;

/* ---- conversión sin caché ---- */
/* el formato destino, los niveles y sus pasos/desplazamientos y los bytes (lee los datos solo en RGB5A3, para ver si hay alfa).
 * opc NULL = por defecto. GXTEX_ERR_FORMATO (formato que no es de textura), _DATOS (datos NULL o bytes < gxestado_tam_textura),
 * _TAM (ancho/alto 0 o > 1024, niveles 0 o > GXTEX_MAX_NIVELES) */
int gxtex_describir(const GxTexGx* g, const GxTexOpc* opc, GxTexVita* v);
/* convierte con v de gxtex_describir (mismas g y opc): datos con v->bytes bytes, paleta con v->bytes_paleta (NULL si 0); v->datos y
 * v->paleta pasan a apuntar a ellos */
int gxtex_convertir(const GxTexGx* g, const GxTexOpc* opc, GxTexVita* v, uint8_t* datos, uint8_t* paleta);
/* nombre corto del formato destino ("I8", "IA8", "565", "1555", "RGBA8", "BC1", "P4", "P8"; "-") */
const char* gxtex_nombre(GxTexFmtV f);

/* ---- caché ---- */
typedef struct GxTexClave {
    uint32_t tex_id, tex_ver, tlut_id, tlut_ver; /* tlut 0, 0 sin paleta */
} GxTexClave;

typedef struct GxTexCacheCfg {
    uint32_t tope_kb;    /* tope de memoria (KiB de la Vita, datos + paleta); 0 = GXTEX_TOPE_KB_DEF */
    GxTexOpc opc;        /* alin_* a 0 = por defecto */
    uint8_t soltar_datos; /* 1: tras subir (cb_subir), libera la copia de la CPU (datos = paleta = NULL; la memoria se sigue contando) */
    /* del backend (pueden ser NULL): subir tras convertir (0 = bien) y liberar al expulsar o vaciar */
    int (*cb_subir)(void* ud, GxTexVita* t);
    void (*cb_liberar)(void* ud, GxTexVita* t);
    void* ud;
    /* RKO (04/12/26 09:35) — T9.13a (B): cómo saca gxtex_mapa las VERSIONES (el hash de gxestado_version era ≈ 80 % de gxtex con la caché
     * caliente y ≈ 8-9 ms por frame en la PSTV: 650-740 KB hasheados con multiplicaciones de 64 bits). La versión que sale es la de
     * gxestado_version (el mismo número, el mismo e->frame y el mismo es->st.bytes_hash) salvo colisión de la suma (modos SUMA) o en la
     * ablación. Por id de gxestado, una MEMO con lo que se vio la última vez que se hasheó (la copia de los bytes o su suma) y su versión: si los
     * bytes de hoy son esos, la versión de entonces; si no, gxestado_version y la memo se rehace.
     * RKO (04/12/26 10:20) — T9.13a (B): DECISIÓN DEL USUARIO (04/12/26 10:16, con las cifras de la PSTV de la entrega 2): en la Vita, la SUMA NEON EN LOTE
     * es la validación POR DEFECTO (0); la comparación exacta con la copia queda como opción de comprobación (lockstep, depuración). Valores:
     *   GXTEX_VER_SUMA_LOTE (0, por defecto EN LA VITA; fuera, el 6: GXTEX_VER_DEF, abajo): la SUMA en lote. gxtex_cache_validar (al empezar el frame, la RAM ya quieta) recalcula de una vez,
     *     en una lectura seguida, la suma de lo que se usó en el frame anterior; en el dibujo, si la entrada quedó validada en este frame con
     *     los mismos p y n, la versión sale sin leer nada (si no: la suma en el dibujo). PSTV, vscom: us_tex 2,37 ms p50 (antes 8,9).
     *   GXTEX_VER_HASH (1): gxestado_version siempre (lo de T9.9b).
     *   GXTEX_VER_MEMO_LIBC (2): la copia comparada con el memcmp de la libc (solo para medir).
     *   GXTEX_VER_ABLACION (3): SOLO PARA MEDIR (la salida puede ser falsa): la versión de la memo sin comprobar (el piso del resto de gxtex).
     *   GXTEX_VER_LOTE (4): EXACTA. La copia de los bytes comparada (gxtex_iguales) en lote; si son iguales la versión es el hash de esos mismos
     *     bytes, más exacta que el propio hash, que puede colisionar. Memoria: una copia por textura y TLUT vivas (st.memo_kb, ≈ los KB de GX
     *     del frame). PSTV, vscom: 3,99 ms (lee bytes + copia: el doble de memoria).
     *   GXTEX_VER_SUMA (5): la suma, en el dibujo (sin lote).
     *   GXTEX_VER_MEMO (6): EXACTA, la copia comparada en el dibujo (la entrega 1: 3,85 ms).
     * Los modos de lote necesitan el contrato de gxtex_cache_validar (la RAM quieta desde esa llamada hasta el último gxtex_mapa del frame: M1
     * de T9.9a); sin la llamada, el 0 es el 5 y el 4 es el 6.
     * LA SUMA (gxtex_suma), su CLASE DE EXACTITUD (para R y el usuario): los n bytes en palabras de 32 bits LE (la cola con ceros); cada palabra
     * w pasa por x = w ^ (w >> 15) (biyectiva) y va al carril (índice % 16): h = h·P + x mod 2^32 con P = 0x9E3779B3 (≡ 3 mod 8: el mayor orden
     * posible, 2^30); valor inicial n ^ (carril·0x85EBCA77); se guardan los 16 carriles (512 bits). Lo que detecta SIEMPRE (demostrable: P es
     * impar e invertible mod 2^32):
     *   - cualquier cambio de UNA sola palabra de un carril (en particular, cualquier cambio dentro de un mismo bloque de 64 bytes alineado con el
     *     principio de la textura o la TLUT: cada carril tiene ahí una palabra);
     *   - un cambio de longitud (n en el valor inicial; además la caché compara n);
     *   - pares de cambios del MISMO bit en dos palabras de un mismo carril a menos de 2^14 palabras (1 MiB) (el xorshift lleva los bits altos
     *     abajo: sin él, el bit 31 de dos palabras del mismo carril se cancelaba siempre; es uno de los mutantes de test_gxtex).
     * Lo demás colisiona solo si los 16 carriles se cancelan a la vez: con cambios «al azar» la probabilidad es ≈ 2^-32 por carril tocado (≈
     * 2^-32 si el cambio cae entero en un carril, mucho menos si toca varios); la versión de HOY (gxestado_hash, 32 bits) colisiona con ≈ 2^-32
     * ante cualquier cambio. Diferencia de clase: gxestado_hash mezcla bien (avalancha); la suma es LINEAL por carril (h = Σ x_j·P^k), así
     * que existen cambios construidos a propósito que se cancelan (varias palabras de un carril con diferencias que sumen 0 mod 2^32); los datos
     * del juego no son adversarios. Una colisión daría la versión vieja: la textura de antes hasta el siguiente cambio que sí se vea. */
    uint8_t ver_modo;
    uint16_t pld; /* RKO (04/12/26 10:20) — T9.13a (B): distancia del pld de la suma (no de gxtex_iguales) en bytes (0 = GXTEX_PLD_DEF; múltiplo de 32) */
} GxTexCacheCfg;
enum { GXTEX_VER_SUMA_LOTE = 0, GXTEX_VER_HASH = 1, GXTEX_VER_MEMO_LIBC = 2, GXTEX_VER_ABLACION = 3, GXTEX_VER_LOTE = 4, GXTEX_VER_SUMA = 5, GXTEX_VER_MEMO = 6 };
/* RKO (04/12/26 11:18) — T9.13a (B): DECISIÓN DEL USUARIO (04/12/26, cierre de T9.13a): el modo POR DEFECTO depende de la plataforma, sin cambiar el
 * significado de los números de ver_modo:
 *   - en la Vita (__vita__): GXTEX_VER_SUMA_LOTE (0), la suma NEON en lote (necesita gxtex_cache_validar; sin ella es la suma en el dibujo);
 *   - fuera de la Vita (gxgl en el PC, las herramientas): GXTEX_VER_MEMO (6), EXACTA, la copia comparada en el dibujo (no necesita
 *     gxtex_cache_validar; en el PC, gxtex_medir vscom: ≈ 30 µs frente a ≈ 103 de la suma, que fuera de la Vita va por la vía escalar).
 * «Por defecto» = gxtex_cache_iniciar con cfg NULL o ver_modo = GXTEX_VER_DEF. OJO: una GxTexCacheCfg puesta a cero tiene ver_modo 0 (la suma),
 * no GXTEX_VER_DEF: quien la rellene a mano y quiera el defecto pone ver_modo = GXTEX_VER_DEF (gxgl, gxtex_red, gxtex_medir y el pase G lo hacen) */
#ifdef __vita__
#define GXTEX_VER_DEF GXTEX_VER_SUMA_LOTE
#else
#define GXTEX_VER_DEF GXTEX_VER_MEMO
#endif
/* RKO (04/12/26 10:37) — T9.13a (B): 256 (PSTV, vscom, entrega 3: lote 1,91 ms con 256, 1,98 con 512, 2,01 con 1024, 2,06 con 2048; la tendencia es
 * monótona aunque el salto 256/512 esté cerca del ruido de ≈ 0,05). Solo la suma: gxtex_iguales sigue a 512 (lo usa A) */
#define GXTEX_PLD_DEF 256u
/* 8 MiB: lo medido (gxtex_medir, T9.9b, con las decisiones del usuario: 565/5A3 y parte de CMPR a RGBA8) es 1,1-2,2 MiB vivos por escena
 * de combate (10 .dff; la Vita ocupa 1,2-2,9× los bytes de GX): caben 3-7 escenas; un modo entero (≈ 6 MiB de GX en sg4_vscom según la
 * ADR) ya no cabe siempre y la LRU expulsa lo de escenas pasadas (nunca lo del frame en curso) */
#define GXTEX_TOPE_KB_DEF 8192u

typedef struct GxTexCacheStats {
    /* del último frame (gxtex_cache_frame las pone a 0) */
    uint32_t pedidas, aciertos, fallos, conversiones, expulsiones;
    uint64_t bytes_gx, bytes_vita; /* convertidos en el frame */
    /* acumuladas */
    uint64_t acum_pedidas, acum_aciertos, acum_fallos, acum_expulsiones, acum_bytes_gx, acum_bytes_vita;
    uint32_t entradas, kb_vivos, kb_pico, sobre_tope, errores;
    uint32_t por_fmt[9]; /* conversiones por GxTexFmtV (acumuladas) */
    uint32_t cmpr_rgba8; /* RKO (28/11/26 08:32) — T9.9b (A): conversiones de CMPR que fueron a RGBA8 (índice 3 en 3 colores; acumuladas) */
    /* RKO (04/12/26 09:35) — T9.13a (B): las versiones por la memo (ver_modo): del último frame, comprobadas iguales a la copia (memo_iguales),
     * distintas o sin copia (memo_hash: se hasheó) y sus bytes; KiB de las copias (memo_kb) */
    uint32_t memo_iguales, memo_hash;
    uint64_t memo_bytes_iguales, memo_bytes_hash;
    uint32_t memo_kb;
    /* RKO (04/12/26 09:53) — T9.13a (B): del último frame: entradas validadas por gxtex_cache_validar (lote_iguales, sus bytes) y versiones que salieron del
     * lote sin leer (lote_usadas); ids sacados del atajo de gxtex (ids_atajo) o de gxestado_id (ids_lentos) */
    uint32_t lote_iguales, lote_usadas, ids_atajo, ids_lentos;
    uint64_t lote_bytes;
} GxTexCacheStats;

typedef struct GxTexEntrada GxTexEntrada; /* interno */
/* RKO (04/12/26 09:35) — T9.13a (B): la memo de versiones (ver_modo), una por id de gxestado (índice = GxEstId.id): copia = los bytes de la última
 * vez que se hasheó (n), version = su hash; p y frame = los de la última comprobación (gxtex_memo_frame) */
typedef struct GxTexMemo {
    uint8_t* copia;
    uint32_t n, cap, version, frame;
    const uint8_t* p;
    uint32_t val_frame; /* RKO (04/12/26 09:53) — T9.13a (B): frame de la caché en que gxtex_cache_validar la vio igual (modos LOTE) */
    uint32_t suma[16];  /* modos SUMA: la suma de los n bytes de la última vez que se hasheó (copia = NULL) */
    uint8_t con_suma;
} GxTexMemo;
/* RKO (04/12/26 09:53) — T9.13a (B): el atajo de ids (gxestado_id cuesta dos FNV de 64 bits por mapa en el A9): clave → GxEstId*, de acceso directo; vale
 * solo si es->ids y es->cap_ids son los de cuando se apuntó y la entrada sigue siendo de esa clave (se comprueba entera) */
typedef struct GxTexIdAtajo {
    uint32_t clave[GXESTADO_NCLAVE];
    GxEstId* e;
} GxTexIdAtajo;
#define GXTEX_ATAJO_N 512u
typedef struct GxTexCache {
    GxTexCacheCfg cfg;
    GxTexCacheStats st;
    GxTexEntrada** e;    /* entradas (cada una en su bloque: no se mueven) */
    uint32_t n_e, cap_e;
    int32_t* tabla;      /* direccionamiento abierto: índice en e, -1 vacío, -2 borrado */
    uint32_t n_tabla, n_borradas;
    int32_t lru_ini, lru_fin, libre; /* lista doble por último uso (ini = el más antiguo) y lista de huecos */
    uint64_t bytes_vivos;
    uint32_t frame;
    GxTexMemo* memo; /* RKO (04/12/26 09:35) — T9.13a (B): por id (n_memo entradas); se vacía con gxtex_cache_vaciar */
    uint32_t n_memo;
    uint64_t memo_bytes;
    GxTexIdAtajo* atajo; /* RKO (04/12/26 09:53) — T9.13a (B): GXTEX_ATAJO_N entradas (NULL hasta el primer uso) y el es->ids/cap_ids de cuando se llenó */
    const GxEstId* atajo_ids;
    uint32_t atajo_cap;
} GxTexCache;

void gxtex_cache_iniciar(GxTexCache* c, const GxTexCacheCfg* cfg); /* cfg NULL = por defecto (RKO (04/12/26 11:19) — T9.13a (B): ver_modo = GXTEX_VER_DEF) */
void gxtex_cache_cerrar(GxTexCache* c);
void gxtex_cache_vaciar(GxTexCache* c);
void gxtex_cache_frame(GxTexCache* c); /* empieza un frame (lo usado en él no se expulsa) */
/* la textura de la clave, convertida si no está; NULL si no se puede (g inválida, sin memoria o cb_subir falla: se cuenta en errores).
 * El puntero vale hasta que la entrada se expulse (nunca dentro del frame en que se pidió: lo usado en el frame no se expulsa), hasta
 * gxtex_cache_vaciar o gxtex_cache_cerrar */
const GxTexVita* gxtex_cache_textura(GxTexCache* c, const GxTexClave* k, const GxTexGx* g);

/* ---- desde gxestado (el camino del backend) ---- */
/* la entrada GX del mapa m con el registro r: gxestado_tex_desc (mips por filtro, recorte, «los mips no caben»), la TLUT de la ranura
 * (gxestado_tex_tlut: puede cambiar el formato de la ranura, como en gxtrad) y la clave de la caché (ids/versiones de gxestado con las
 * clases 3 y 4). 0 = hay textura; -1 = el mapa no se muestrea (fuera de la vista o formato inválido) */
int gxtex_entrada_mapa(GxEstado* es, const GxRegFile* r, unsigned m, GxTexGx* g, GxTexClave* k);
/* los mapas que muestrea el dibujo con el registro r: las etapas del TEV con la textura encendida (BP 0x28.. bit 6 de su TREF, etapas
 * 0 .. BP 0x00 bits 10-13) y las etapas indirectas (BP 0x27, BP 0x00 bits 16-18). Los mapas sucios que el dibujo no usa no se convierten:
 * el backend los recuerda (gxestado_tex_pendientes los deja de dar) hasta el dibujo que los use */
unsigned gxtex_mapas_usados(const GxRegFile* r);
/* gxtex_entrada_mapa + gxtex_cache_textura */
const GxTexVita* gxtex_mapa(GxTexCache* c, GxEstado* es, const GxRegFile* r, unsigned m);
/* RKO (04/12/26 09:35) — T9.13a (B): gxtex_entrada_mapa con las versiones por la memo de c (c->cfg.ver_modo; c NULL = gxestado_version, como
 * gxtex_entrada_mapa). La salida (g y k) es la misma que la de gxtex_entrada_mapa (salvo GXTEX_VER_ABLACION) */
int gxtex_entrada_mapa_c(GxTexCache* c, GxEstado* es, const GxRegFile* r, unsigned m, GxTexGx* g, GxTexClave* k);
/* RKO (04/12/26 09:53) — T9.13a (B): modos LOTE (ver_modo 0 y 4): valida de una vez las entradas de la memo usadas en el frame anterior. Llamarla tras
 * gxtex_cache_frame, cuando la RAM ya tiene lo del frame y NO cambia hasta el último gxtex_mapa de él (si no, no se llame: modo 0). En otros
 * modos no hace nada */
void gxtex_cache_validar(GxTexCache* c);
/* la suma de los modos SUMA (16 palabras) de p[0..n) (arriba, junto a ver_modo); con pld a GXTEX_PLD_DEF bytes o a pld (múltiplo de 32) */
void gxtex_suma(const uint8_t* p, uint32_t n, uint32_t s[16]);
void gxtex_suma_pld(const uint8_t* p, uint32_t n, uint32_t s[16], uint32_t pld); /* RKO (04/12/26 10:20) — T9.13a (B) */
/* comparación propia de la memo: 1 si a[0..n) = b[0..n) */
int gxtex_iguales(const uint8_t* a, const uint8_t* b, uint32_t n);
/* para medir (pase G, tex_bytes): las entradas de la memo comprobadas en el último gxtex_cache_frame, una a una (*i empieza en 0): 1 y su
 * p (la RAM), copia (NULL en los modos SUMA) y n; 0 al acabar */
int gxtex_memo_frame(const GxTexCache* c, uint32_t* i, const uint8_t** p, const uint8_t** copia, uint32_t* n);

#ifdef __cplusplus
}
#endif
#endif
