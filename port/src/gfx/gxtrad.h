/* RKO (23/10/26 17:15) — T7.5: gxtrad, el traductor de la FIFO de hardware al dialecto de aurora (ADR 006 punto 1;
 * docs/f7/imagen.md §1.3 y §3.4). Recorre el frame con gxdec y escribe en un «sumidero» los bytes que entiende el procesador de
 * órdenes de aurora (fijada en 8e356df: lib/gx/command_processor.cpp, regs.cpp; include/dolphin/gx/GXAurora.h). C99 puro, sin
 * nada del host salvo malloc (las tablas de ids): sirve igual en la Vita, aunque allí el backend sea otro.
 *
 * Qué sale (todo BE, como el hardware y como lee aurora con ByteReader::read<T>):
 *  - Igual que el hardware: NOP, CP, XF, LOAD_INDX, INVAL_VTX, los BP y los dibujos, tal cual.
 *  - CALL_DL: su contenido en línea (aurora ignora un CALL_DL anidado), traducido igual; el 0x40 no sale.
 *  - Dibujo con atributos indexados: antes, 0x50 · u16 LOAD_ARRAYBASE|i · u64 puntero del host de la base · u32 tamaño · u8 le=0,
 *    con tamaño = (índice máximo + 1) · paso (más, si el elemento es mayor que el paso), que solo crece dentro del frame
 *    (RKO (05/11/26 19:00) — T7.14 (B): redondeado a la potencia de 2 siguiente, mínimo 64, sin salirse de la vista; ver
 *    asegurar_array en gxtrad.c: aurora vuelve a copiar el array entero a un búfer fijo de 8 MiB cada vez que cambia). CP
 *    0xA0-0xAF no sale (aurora lo rechaza: «CP_REG_ARRAYBASE_ID is not supported»). LOAD_INDX A-D: lo mismo con los arrays 12-15.
 *  - Texturas: antes del primer dibujo tras cambiar un mapa (y una vez por frame), 0x50 · u16 LOAD_TEXOBJ · u8 mapa · u64 puntero ·
 *    u32 ancho · u32 alto · u32 formato · u32 tlut (ranura) · u8 mipmap · u32 id · u32 versión. id: estable por (dirección, formato,
 *    ancho, alto, tlut, niveles de mip, mode0 y mode1); versión: hash del contenido, calculado una vez por frame y textura.
 *    RKO (23/10/26 17:50) — T7.5 (R2): mode0/mode1 (el muestreador) entran en la id porque aurora no reenlaza una id y versión
 *    que ya tiene enlazadas; y con filtro de mip, si mode1 pide más niveles de los que WebGPU admite para ese tamaño o
 *    min_lod > max_lod, sale antes un BP de mode1 corregido (ver emitir_texobj en gxtrad.c).
 *  - TLUT (BP 0x64 + 0x65): BP 0x64 tal cual, BP 0x65 en el dialecto de aurora (ranura | (entradas − 1) << 10) y
 *    0x50 · u16 LOAD_TLUT · u8 ranura · u64 puntero · u32 formato · u16 entradas · u32 id · u32 versión. La ranura sale del
 *    desplazamiento de TMEM con las regiones por defecto del SDK (GXInit.c): 0x200 + 16·i → i (i < 16), 0x300 + 64·j → 16 + j.
 *  - Copia a textura (BP 0x52 sin el bit 14): 0x50 · LOAD_COPY_SRC (4 × u32), LOAD_COPY_DST (u32 ancho, alto, formato GXTexFmt, u8
 *    mipmap) y LOAD_COPY_DEST (u64), sacados de BP 0x49/0x4A/0x4B/0x52 (y 0x43 para las copias de Z), y luego el BP 0x52.
 *  - Copia de pantalla (BP 0x52 con el bit 14): no sale; cuenta como fin de frame (GxTrad.fin_frame).
 * Lo que se reescribe porque aurora no lo hace como el hardware (cada caso, con su porqué, en gxtrad.c): la máscara BP 0xFE se
 * pliega (sale el valor final y nunca la 0xFE), 0x44 (métricas) no sale (aurora lo tomaría por un CALL_DL de 9 bytes), QUADS2 →
 * QUADS, los primitivos incompletos se recortan (el hardware no los dibuja; aurora con TRIFAN/TRISTRIP de menos de 3 vértices
 * reserva memoria sin límite), los formatos de VAT inválidos pasan al de su tamaño (f32/RGBA8) y NBT3 sin NBT se quita, las
 * escrituras de XF que aurora no admite (trozos de matriz, de varias matrices o del viewport/proyección) se reemiten por bloques
 * enteros con los valores del registro de gxdec, y la cabecera de XF lleva solo los 4 bits de cuenta del hardware.
 * RKO (23/10/26 19:07) — T7.6: y el BP 0x59 (desplazamiento del scissor) sale con cada campo negado: aurora lo lee con signo y lo suma,
 * el hardware lo resta (bp_aurora en gxtrad.c; sin esto, el scissor del SDK quedaba fuera de la pantalla y no se veía nada).
 * RKO (24/10/26 19:50) — T7.10 (B): y el origen del viewport (XF 0x101D/0x101E) sale con 2,0 menos en todos los caminos (paso de XF, troceo y
 * estado): el hardware le suma 342 y aurora le resta 340 (xf_aurora en gxtrad.c; sin esto, todo 2 píxeles a la derecha y abajo).
 *
 * El registro de gxdec persiste entre frames (como en el backend nulo) y es el que va en los estados guardados; las cachés del
 * traductor (ids, versiones, tamaños) solo afectan al render (imagen.md §3.6). Nada se escribe en la RAM de consola.
 * RKO (27/11/26 16:50) — T9.8 (A): lo que es del dibujo de GX y no del dialecto de aurora (el registro, el mapa de TLUT, los mapas vistos y
 * sucios, las ids y versiones, las perspectivas, el 16:9 y el marcador, las copias de pantalla, los arrays que necesita cada dibujo, el
 * análisis sin dibujar) vive ahora en gxestado.h (GxTrad.es), que recorre la FIFO y entrega cada orden a gxtrad ya aplicada a su
 * estado; gxtrad es el EMISOR DE AURORA que lo consume (qué se queda aquí y por qué: cabecera de gxestado.h). La salida por el
 * sumidero y el estado serializable (estado_gx.h) no cambian ni un byte. */
#ifndef SCON4_GFX_GXTRAD_H
#define SCON4_GFX_GXTRAD_H

#include "gxestado.h"

#ifdef __cplusplus
extern "C" {
#endif

/* el sumidero recibe los bytes traducidos en orden; datos solo vale durante la llamada */
typedef void (*GxSumidero)(void* ud, const void* datos, uint32_t len);

/* opcode y subórdenes de aurora (include/dolphin/gx/GXCommandList.h y GXAurora.h de aurora 8e356df) */
#define GXTRAD_OP_AURORA 0x50u
#define GXTRAD_LOAD_ARRAYBASE 0x0010u
#define GXTRAD_LOAD_TEXOBJ 0x0030u
#define GXTRAD_LOAD_TLUT 0x0031u
#define GXTRAD_LOAD_COPY_SRC 0x0035u
#define GXTRAD_LOAD_COPY_DST 0x0036u
#define GXTRAD_LOAD_COPY_DEST 0x0037u
#define GXTRAD_NTLUT GXESTADO_NTLUT /* ranuras de TLUT de aurora (MaxTluts): GX_TLUT0-15 y GX_BIGTLUT0-3 (las de gxestado) */

/* desplazamiento de TMEM de BP 0x65 / 0x98.. (10 bits) → ranura 0-19; -1 si no es una región por defecto del SDK (= gxestado_ranura_tlut) */
int gxtrad_ranura_tlut(uint32_t tmem);

/* contenido → versión (32 bits; C99, sin depender del orden de bytes del host) (= gxestado_hash) */
uint32_t gxtrad_hash(const uint8_t* p, uint32_t n);

/* RKO (07/11/26 08:07) — T7.19 (B): una ranura de TLUT de TMEM (el «mapa de TLUT de TMEM» del estado guardado; imagen.md §3.6; estado_gx.h).
 * RKO (27/11/26 16:50) — T9.8 (A): es la de gxestado (GxEstTlut): el formato con el que se emitió a aurora es el de la última textura que la usó */
typedef GxEstTlut GxTradTlut;

/* RKO (27/11/26 16:50) — T9.8 (A): la forma no cambia (la suman e imprimen dffview, hsdview, ventana_aurora, dff_info, marcos e interfaz). Los
 * contadores que son del estado (dibujos_quitados, tlut_sin_ranura, bytes_hash y los ancho_* salvo ancho_reemit) los lleva gxestado
 * (GxTrad.es.st) y gxtrad los copia aquí al acabar cada frame, análisis o restauración: el resto, los de lo emitido a aurora, son de aquí. */
typedef struct GxTradStats {
    uint32_t arrays, texobj, tlut, copias; /* órdenes de aurora emitidas */
    uint32_t xf_reescritas;                /* XF / LOAD_INDX reemitidas por bloques */
    uint32_t dibujos_recortados, dibujos_quitados;
    uint32_t tlut_sin_ranura;              /* BP 0x65 / TLUT de textura con un desplazamiento que no es de una región por defecto */
    uint32_t tex_fuera;                    /* textura (o sus mips) fuera de la vista o de formato inválido: sale sin datos o sin mips */
    uint32_t lod_corregidos;               /* RKO (23/10/26 17:50) — T7.5 (R2): BP de mode1 corregidos (niveles o min_lod) */
    uint64_t bytes_hash;                   /* bytes de textura y TLUT hasheados */
    /* RKO (05/11/26 19:00) — T7.14 (B): suma de los tamaños de los LOAD_ARRAYBASE emitidos: lo que aurora copia a su búfer de
     * «storage» del frame (8 MiB fijos en 8e356df: si no cabe, aborta), porque vuelve a subir el array entero cada vez que cambian
     * su dirección o su tamaño */
    uint64_t bytes_arrays;
    /* RKO (13/11/26 07:34) — T7.22b (A): el 16:9 (gxtrad_ancho; todo 0 en 4:3). Dibujos por clase (GXTRAD_CLASE_*), reemisiones de viewport,
     * proyección o scissor hacia aurora por cambio de clase, y dibujos que leen una copia de pantalla entera con las coordenadas de
     * textura corregidas (uv) o que no se pudieron corregir (uv_no: índices, matriz de textura que no es la identidad, formato) */
    uint32_t ancho_dib[3], ancho_reemit, ancho_uv, ancho_uv_no;
    /* RKO (13/11/26 07:53) — T7.22b (A): por qué no se corrigieron: 0 texgen que no sale de TEXn (posición, normal…), 1 matriz de textura
     * que no es la identidad (o índice por vértice), 2 coordenadas indexadas, 3 sin memoria */
    uint32_t ancho_uv_por[4];
    uint32_t ancho_imagen; /* RKO (13/11/26 07:57) — T7.22b (A): 1 si en este frame de escena alguna ortográfica con textura (no la copia) cubrió el viewport */
    uint32_t ancho_frames_menu; /* RKO (13/11/26 07:49) — T7.22b (A): 1 si el frame fue de MENÚ (todo al 4:3 central; gxtrad.c, ancho_clase) */
    /* RKO (13/11/26 20:50) — T7.24a (A): el marcador estirado (gxtrad_marcador). hud_estirado: 1 si el frame se dibujó con el HUD estirado (16:9,
     * marcador estirado y frame que no es de MENÚ); estirados: dibujos del HUD (regla 4) que fueron tal cual en vez de al 4:3 central */
    uint32_t ancho_hud_estirado, ancho_estirados;
} GxTradStats;

/* RKO (11/11/26 19:44) — T7.21a (A): con qué proyecciones en PERSPECTIVA se dibujó en el último frame (para el visor sobre la imagen,
 * visor_sobre.cpp). RKO (27/11/26 16:50) — T9.8 (A): la tabla es de gxestado (GxEstPersp, GxTrad.es.persp; el detalle en gxestado.h). */
#define GXTRAD_NPERSP GXESTADO_NPERSP
typedef GxEstPersp GxTradPersp;

typedef struct GxTrad {
    /* RKO (27/11/26 16:50) — T9.8 (A): el estado del dibujo de GX (gxestado.h): el registro de gxdec (es.dec; es.dec.hash = hash del último frame),
     * frame, fin_frame (copias de pantalla quitadas en el último frame), rc, el mapa de TLUT, los mapas vistos y sucios, las ids y
     * versiones, las perspectivas (es.persp) y el 16:9 (es.ancho, es.ancho_k…). Antes, campos de GxTrad con los mismos nombres. */
    GxEstado es;
    GxSumidero sumidero;
    void* ud;
    GxTradStats st;       /* del último frame */
    /* arrays 0-15 emitidos a aurora en este frame (LOAD_ARRAYBASE: con el tamaño redondeado que se emitió, para no repetirlos) */
    struct {
        uint32_t frame, base, paso, tam;
    } arr[16];
    /* RKO (05/11/26 19:02) — T7.14 (B): 1 = LOAD_ARRAYBASE con el tamaño exacto (índice máximo + 1), sin redondear a potencias de
     * 2 (asegurar_array en gxtrad.c). 0 tras gxtrad_iniciar; solo lo ponen las pruebas de bytes exactos (test_gxtrad*) */
    uint8_t arrays_exactos;
    /* RKO (13/11/26 07:34) — T7.22b (A): el 16:9 (gxtrad_ancho, abajo). emit_* = la clase con la que está en aurora cada grupo (proyección,
     * viewport, scissor): 0 = los valores del juego tal cual. (La clase de cada dibujo y sus valores son de gxestado.) */
    uint8_t emit_proy, emit_vp, emit_sc;
    /* salida con búfer */
    uint32_t n_buf;
    uint8_t buf[4096];
} GxTrad;

/* registro a cero (gxdec_iniciar), tablas vacías */
void gxtrad_iniciar(GxTrad* t, GxSumidero s, void* ud);
/* traduce la FIFO de un frame. Devuelve el código de gxdec (GXDEC_OK o un GXDEC_ERR_*): lo traducido hasta el error ya ha
 * salido por el sumidero, y lo que no se pudo leer, no. */
int gxtrad_frame(GxTrad* t, const uint8_t* fifo, uint32_t len, const GxMemView* mem);
/* tras un rollback: toma r como registro y reemite a aurora el registro entero (BP salvo los disparadores, CP salvo las bases,
 * XF por bloques); las texturas y los arrays se reemiten en el siguiente dibujo. */
void gxtrad_restaurar(GxTrad* t, const GxRegFile* r);
/* RKO (07/11/26 08:07) — T7.19 (B): el estado de GX serializable y el rollback (imagen.md §3.6; estado_gx.h lo guarda y lo restaura).
 * gxtrad_analizar: el modo «análisis sin dibujar» para resimular frames tras restaurar. Recorre la FIFO del frame con gxdec y lleva
 * lo que gxtrad_frame dejaría en el estado (el registro, el mapa de TLUT con su formato y los mapas de textura vistos y pendientes),
 * sin salida por el sumidero, sin hashes de contenido y sin tocar los ids ni los arrays emitidos (solo son del render). El estado
 * que deja es el mismo que el de gxtrad_frame con la misma FIFO (lo comprueba test_estado_gx). Devuelve el código de gxdec. */
int gxtrad_analizar(GxTrad* t, const uint8_t* fifo, uint32_t len, const GxMemView* mem);
/* gxtrad_restaurar + el mapa de TLUT: toma r, tlut y tex_vista como estado y reemite a aurora el registro entero (como
 * gxtrad_restaurar) y cada ranura de TLUT cargada (BP 0x64 + 0x65 en el dialecto de aurora + LOAD_TLUT con la paleta de la RAM de mem
 * y su versión, y al final el BP 0x64 del registro). Las versiones de contenido se vuelven a calcular (la RAM puede ser otra tras un
 * rollback). Va dentro de un frame de aurora y ANTES del que se presenta (al final del anterior o en uno propio): aurora toma el
 * color y la Z de borrado del EFB de un frame al empezarlo (lib/gfx/recording.cpp, begin_recording), así que reemitido dentro del
 * frame presentado, ese frame se borra con lo que aurora tuviera. Las texturas y los arrays salen en el siguiente dibujo. Nada se
 * escribe en la RAM de consola. */
void gxtrad_restaurar_todo(GxTrad* t, const GxRegFile* r, const GxTradTlut tlut[GXTRAD_NTLUT], uint8_t tex_vista,
                           const GxMemView* mem);
/* RKO (13/11/26 07:34) — T7.22b (A): la imagen panorámica sin tocar el juego (ADR 006, T7.22b; el porqué y las medidas en gxtrad.c, «16:9»).
 * El EFB lógico de aurora sigue siendo 640×480; el físico (el objetivo de render) lo pone el host a W×H ≈ 16:9, y aurora mapea cada
 * píxel lógico a W/640 × H/480 píxeles. Con activo = 1 y k = (640/480)·(H/W), gxtrad clasifica cada dibujo (RKO 13/11/26 07:49: la regla de B;
 * el detalle, en gxtrad.c ancho_clase):
 *  - GXTRAD_CLASE_ESCENA: en un frame de escena (el anterior no pintó una imagen 2D a pantalla entera; 13/11/26 08:06), la perspectiva con el viewport de
 *    pantalla entera → P0 y P1 × k (más mundo a los lados, sin deformar);
 *  - GXTRAD_CLASE_HUD: la ortográfica de pantalla entera que no cubre la pantalla, y en un frame de MENÚ todo → viewport y scissor
 *    comprimidos por k alrededor de x = 320 (el 4:3 central, sin deformar; en los menús, con franjas);
 *  - GXTRAD_CLASE_TAL: las pasadas con otro viewport (sombras), y en un frame de escena la ortográfica que cubre el viewport (borrados
 *    de Z, fundidos, destellos), y en cualquiera la copia de pantalla redibujada a pantalla entera → los valores del juego (a lo ancho).
 * Las lecturas de la copia de pantalla con coordenadas de pantalla calculadas por el juego (refracción, aura) en las clases ESCENA y
 * HUD llevan s' = 0,5 + k·(s − 0,5). Solo cambia lo que va a aurora: el registro de gxdec, la FIFO y la RAM no se tocan. activo = 0
 * vuelve a 4:3 (la proyección, el viewport y el scissor del juego se reemiten en el siguiente dibujo). */
enum { GXTRAD_CLASE_TAL = GXESTADO_CLASE_TAL, GXTRAD_CLASE_ESCENA = GXESTADO_CLASE_ESCENA, GXTRAD_CLASE_HUD = GXESTADO_CLASE_HUD };
void gxtrad_ancho(GxTrad* t, int activo, float k);
/* RKO (13/11/26 20:50) — T7.24a (A): «Marcador: centrado / estirado» (entreno.h, marcador; decisión del usuario del 13/11/26: centrado por defecto).
 * estirado = 1: con el 16:9 activo, en los frames de escena (no MENÚ), el HUD (la regla 4 de ancho_clase: ortográficas de pantalla
 * entera que no cubren el viewport) va TAL CUAL en vez de al 4:3 central: se estira con la imagen hasta los bordes, como el truco
 * panorámico de Dolphin (las barras llegan a los lados; los círculos quedan algo ovalados). No cambian: los frames de MENÚ (todo al
 * 4:3 central), las imágenes a pantalla entera (al 4:3 central y el frame siguiente, MENÚ), lo que en ese frame se dibuja después de
 * una de ellas, y los dibujos que leen la copia de pantalla (la refracción, el aura: van casados con la escena 3D, al 4:3 central con
 * sus coordenadas corregidas). Solo cambia lo que va a aurora; se aplica desde el siguiente dibujo (el host la pone antes de cada
 * frame, como gxtrad_ancho). Sin 16:9, no hace nada. */
void gxtrad_marcador(GxTrad* t, int estirado);
/* libera las tablas */
void gxtrad_cerrar(GxTrad* t);

#ifdef __cplusplus
}
#endif
#endif
