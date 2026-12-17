/* RKO (27/11/26 16:42) — T9.8 (A): gxestado, el ESTADO DEL DIBUJO DE GX que vale para cualquier backend (ADR 008, fila T9.8 y «Imagen: backend
 * propio sobre vitaGL», punto «Arquitectura»; docs/f7/imagen.md §1.3, §3.4 y §3.6). Sale de gxtrad (T7.5-T7.24a): gxtrad.{h,c} se queda
 * como el EMISOR DE AURORA que lo consume, y el backend de la Vita (T9.9-T9.13) colgará de gxestado + gxdec, no de gxtrad.
 * C99 puro: nada de aurora, de WebGPU ni del host salvo malloc/realloc/free (la tabla de ids y el búfer de las uv). Compila con VitaSDK.
 *
 * QUÉ HAY AQUÍ (lo que es de GX tal como lo ve el hardware y el juego, sin dialecto de nadie):
 *  - el registro de gxdec que persiste entre frames (GxEstado.dec; dec.hash = hash de la FIFO del último frame, como el backend nulo);
 *  - el mapa de TLUT de TMEM: las 20 ranuras de las regiones por defecto del SDK (GXInit.c: 0x200 + 16·i → i, 0x300 + 64·j → 16 + j),
 *    con la física y las entradas de la última carga (BP 0x64 + 0x65) y el formato de la última textura que la usó (gxestado_tex_tlut);
 *  - los mapas de textura vistos (image3 escrito alguna vez) y sucios (BP de textura tocado o frame nuevo: el contenido puede cambiar);
 *  - las ids estables (por clave) y las versiones de contenido (hash, una vez por frame y clave) de texturas y TLUT: la clave la compone
 *    el backend (aurora mete su mode1 corregido; la Vita meterá lo que su caché necesite), la tabla y el hash son de aquí;
 *  - la descripción de las copias del EFB (origen, tamaño, GXTexFmt del destino como GXSetTexCopyDst, mipmap, física) y los destinos
 *    de las «copias de pantalla» del juego (EFB entero 640×480: scr_copy), que el 16:9 necesita;
 *  - la tabla de perspectivas del último frame (para el visor sobre la imagen, visor_sobre.cpp);
 *  - el 16:9 sin tocar el juego (T7.22b) y el marcador estirado (T7.24a): la clase de cada dibujo (ESCENA / HUD / TAL), la clase del
 *    frame (MENÚ), los valores de proyección, viewport y scissor que corresponden a cada clase (EN VALORES DEL JUEGO: con los 342 del
 *    hardware, sin desfases de ningún backend) y las coordenadas de textura corregidas de las lecturas de la copia de pantalla;
 *  - lo que necesita cada array indexado en un dibujo o en un LOAD_INDX ((índice máximo + 1)·paso, o más si el elemento es mayor);
 *  - los vértices efectivos de cada primitivo (el hardware no dibuja un primitivo incompleto);
 *  - el viewport y el scissor del registro en valores de pantalla del juego, y la aproximación de las operaciones lógicas con mezcla
 *    (para un backend sin operaciones lógicas: WebGPU y GLES2 no las tienen);
 *  - el análisis sin dibujar (gxestado_analizar) y lo que entra en el estado serializable de T7.19 (estado_gx.h: registro, mapa de
 *    TLUT y tex_vista; gxestado_poner).
 *
 * QUÉ SE QUEDA EN gxtrad (solo es del dialecto de aurora 8e356df; cada porqué, con su fuente, en gxtrad.c): la salida 0x50 y sus
 * subórdenes (LOAD_ARRAYBASE, LOAD_TEXOBJ, LOAD_TLUT, LOAD_COPY_*) y el BP 0x65 en el dialecto de aurora; el BP 0x59 negado (aurora lo lee
 * con signo y lo suma); el −2,0 del origen del viewport (aurora resta 340, el hardware suma 342); la XF por bloques que aurora admite
 * (xf_admite / xf_trocear) y la cabecera de 4 bits; la máscara 0xFE plegada; 0x44 que no sale; QUADS2 → QUADS y los primitivos
 * recortados reescritos (aurora con menos de 3 vértices reserva sin límite); los formatos de VAT inválidos y NBT3 sin NBT (FATAL en
 * aurora); el mode1 corregido para WebGPU (niveles y min_lod); qué operaciones lógicas tiene aurora (CLEAR, COPY y NOOP; la tabla de
 * mezcla es de aquí); los LOAD_ARRAYBASE emitidos en el frame (GxTrad.arr), con su redondeo a potencias de 2 por el búfer de 8 MiB de
 * aurora (y arrays_exactos para las pruebas); lo que aurora tiene ya de proyección, viewport y scissor por clase (emit_*: cada backend
 * lleva lo suyo); el sumidero con búfer; el censo de las copias (-DGXTRAD_CENSO).
 *
 * EL RECORRIDO. gxestado recorre la FIFO (gxestado_frame): empieza el frame, pasa la FIFO por gxdec y, en cada orden, PRIMERO la aplica a
 * su estado y DESPUÉS llama al visitante del backend con el registro (ya con la orden), la orden de gxdec y un GxEstOrden con lo que el
 * estado sabe de ella (abajo). El visitante solo emite (o anota lo suyo). Las texturas pendientes de un dibujo son la excepción: el
 * visitante las resuelve EN SU SITIO, con gxestado_tex_pendientes y gxestado_tex_tlut por mapa, porque el formato de la paleta se fija
 * mapa a mapa y aurora lo recibe intercalado (con dos mapas sobre la misma ranura, cada uno lleva el suyo); si el visitante no lo hace,
 * gxestado lo hace al volver, igual que en el análisis. Así el estado que deja un frame es el mismo dibuje quien dibuje.
 * gxestado_analizar es el mismo recorrido sin visitante y con el subconjunto de T7.19 (registro, TLUT, mapas vistos y sucios, formato
 * de las paletas, copias de pantalla contadas; NO anota perspectivas, destinos de copias ni el 16:9, exactamente como gxtrad_analizar
 * desde T7.19: el flujo a aurora tras analizar y restaurar sale igual que antes de T9.8, byte a byte).
 *
 * CÓMO LO USARÁ LA VITA (T9.9-T9.13). Un backend `gxvita` con su GxEstado: gxestado_frame con su visitante, que en cada dibujo (o->ne > 0)
 * arma un paquete con el estado vigente (r), los vértices (o->uv_vtx si las uv se corrigieron, si no c->vtx; o->ne de ellos), los
 * arrays (o->array_nec por atributo: cuánto leer de cada base CP 0xA0+i) y las texturas (gxestado_tex_pendientes, gxestado_tex_tlut;
 * gxestado_tam_textura, gxestado_id y gxestado_version para su caché); las copias del EFB las describe o->copia; el 4:3/16:9, la clase
 * (o->clase) y gxestado_ancho_proy/_vp/_sc; el viewport y el scissor del juego, gxestado_viewport/_scissor. En el PC, T9.10 compara
 * ese render GLES2 con aurora (SSIM): los dos parten del mismo estado.
 *
 * Nada se escribe en la RAM de consola. Los punteros a la RAM salen de la vista (GxMemView) del frame. */
#ifndef SCON4_GFX_GXESTADO_H
#define SCON4_GFX_GXESTADO_H

#include "gxdec.h"

#ifdef __cplusplus
extern "C" {
#endif

#define GXESTADO_NTLUT 20u  /* ranuras de TLUT de las regiones por defecto del SDK: GX_TLUT0-15 y GX_BIGTLUT0-3 */
#define GXESTADO_NPERSP 8u  /* parejas de proyección en perspectiva y viewport anotadas por frame */
#define GXESTADO_NCLAVE 8u  /* palabras de la clave de una id */
enum { GXESTADO_CLASE_TAL = 0, GXESTADO_CLASE_ESCENA = 1, GXESTADO_CLASE_HUD = 2 };

/* RKO (07/11/26 08:07) — T7.19 (B): una ranura de TLUT de TMEM: la última carga (BP 0x64 + 0x65: física y entradas) y el formato de la
 * última textura que la usó (el de la paleta va en la textura en el hardware). Es el «mapa de TLUT de TMEM» del estado guardado
 * (imagen.md §3.6; estado_gx.h): HSD no vuelve a cargar una paleta que cree cargada. (T9.8: antes GxTradTlut, que queda como alias.) */
typedef struct GxEstTlut {
    uint32_t dir, entradas, fmt; /* última carga (física, entradas) y formato */
    uint8_t cargada;
} GxEstTlut;

/* una entrada de la tabla de ids (texturas y TLUT): la clave la compone el backend; clave[0] = 1 textura, 2 TLUT (cada clase cuenta
 * sus ids aparte, en orden de primer uso: determinista) */
typedef struct GxEstId {
    uint32_t clave[GXESTADO_NCLAVE];
    uint32_t id, version, frame; /* frame: el de la última versión calculada */
    uint8_t usado;
} GxEstId;

/* RKO (11/11/26 19:44) — T7.21a (A): con qué proyecciones en PERSPECTIVA se dibujó en el último frame (para el visor sobre la imagen,
 * visor_sobre.cpp: la del combate llega antes que la ortográfica del HUD, así que al cerrar el frame el registro ya no la tiene).
 * Una entrada por pareja distinta de proyección (XF 0x1020-0x1025 con 0x1026 = 0) y viewport (XF 0x101A-0x101F), en orden de
 * aparición, con cuántos dibujos y vértices llevó. Los valores son los del registro de gxdec (los del juego). SOLO se anota. */
typedef struct GxEstPersp {
    uint32_t proy[6];           /* XF 0x1020-0x1025 (bits de f32): p0-p5 de GXSetProjection */
    uint32_t vp[6];             /* XF 0x101A-0x101F (bits de f32): escala x, y, z y origen x, y, z (con los 342 del hardware) */
    uint32_t dibujos, vertices; /* dibujos con esta pareja y sus vértices */
    /* RKO (13/11/26 07:34) — T7.22b (A): con el 16:9, dónde acabó lo que dibuja esta pareja: la x lógica de pantalla que daría el juego (0-640,
     * con estos valores) se dibujó en 320 + k·(x − 320) (escena 3D a lo ancho y HUD en el 4:3 central: las dos clases comprimen
     * alrededor del centro). k = 1: sin tocar (4:3, o una pasada a textura). Luego, × W/640 del EFB físico. */
    float k;
} GxEstPersp;

/* contadores del último frame (o análisis) que son del estado; los del emisor van en el suyo (GxTradStats) */
typedef struct GxEstadoStats {
    uint32_t dibujos_quitados; /* dibujos sin vértices efectivos (primitivo incompleto) */
    uint32_t tlut_sin_ranura;  /* BP 0x65 / TLUT de textura con un desplazamiento que no es de una región por defecto */
    uint64_t bytes_hash;       /* bytes de textura y TLUT hasheados (gxestado_version) */
    /* RKO (13/11/26 07:34) — T7.22b (A): el 16:9 (todo 0 en 4:3): dibujos por clase; dibujos que leen una copia de pantalla entera con las
     * coordenadas de textura corregidas (uv) o que no se pudieron corregir (uv_no) y por qué (uv_por: 0 texgen que no sale de TEXn, 1
     * matriz de textura que no es la identidad o índice por vértice, 2 coordenadas indexadas, 3 sin memoria) */
    uint32_t ancho_dib[3], ancho_uv, ancho_uv_no, ancho_uv_por[4];
    uint32_t ancho_imagen;      /* RKO (13/11/26 07:57) — T7.22b (A): 1 si en este frame de escena una ortográfica con textura (no la copia) cubrió el viewport */
    uint32_t ancho_frames_menu; /* RKO (13/11/26 07:49) — T7.22b (A): 1 si el frame fue de MENÚ (todo al 4:3 central) */
    /* RKO (13/11/26 20:50) — T7.24a (A): el marcador estirado: hud_estirado = 1 si el frame se dibujó con el HUD estirado; estirados = dibujos
     * del HUD (regla 4) que fueron tal cual en vez de al 4:3 central */
    uint32_t ancho_hud_estirado, ancho_estirados;
} GxEstadoStats;

typedef struct GxEstado {
    GxDec dec;          /* registro de la GPU (persiste entre frames); dec.hash = hash de gxdec del último frame */
    uint32_t frame;     /* frames recorridos (1 = el primero; también los analizados y las restauraciones de gxtrad_restaurar_todo) */
    uint32_t fin_frame; /* copias de pantalla (BP 0x52 con el bit 14) del último frame */
    int rc;             /* resultado de gxdec del último frame */
    GxEstadoStats st;   /* del último frame */
    uint8_t tex_vista;  /* mapas cuyo image3 se ha escrito alguna vez */
    uint8_t tex_sucia;  /* mapas cuya textura hay que volver a resolver antes del siguiente dibujo */
    GxEstTlut tlut[GXESTADO_NTLUT];
    /* tabla de ids (texturas y TLUT), direccionamiento abierto */
    GxEstId* ids;
    uint32_t n_ids, cap_ids, sig_id_tex, sig_id_tlut;
    /* RKO (11/11/26 19:44) — T7.21a (A): las perspectivas del último frame; persp_ult = la del último dibujo anotado (atajo); persp_fuera =
     * dibujos en perspectiva que no cupieron en la tabla */
    GxEstPersp persp[GXESTADO_NPERSP];
    uint32_t n_persp, persp_ult, persp_fuera;
    /* RKO (13/11/26 07:34) — T7.22b (A): el 16:9 (gxestado_ancho). copia_pantalla = físicas de los destinos de las últimas copias del EFB
     * entero (origen 0,0 y 640×480). vbuf: vértices reescritos (coordenadas de textura de las lecturas de la copia de pantalla). */
    uint8_t ancho;
    uint8_t ancho_imagen_ant; /* RKO (13/11/26 08:01) — T7.22b (A): el frame anterior pintó una imagen a pantalla entera: este, MENÚ */
    uint8_t ancho_menu;       /* RKO (13/11/26 07:49) — T7.22b (A): el frame en curso es de MENÚ (= ancho_imagen_ant, RKO 13/11/26 08:06) */
    uint8_t ancho_estirar;    /* RKO (13/11/26 20:50) — T7.24a (A): el marcador estirado (gxestado_marcador); 0 tras gxestado_iniciar */
    float ancho_k;
    uint32_t copia_pantalla[4];
    uint8_t* vbuf;
    uint32_t vcap;
} GxEstado;

/* una copia del EFB (BP 0x52) descrita en valores del hardware y del SDK */
typedef struct GxEstCopia {
    uint32_t cpv;               /* BP 0x52 */
    uint32_t x, y, ancho, alto; /* origen y tamaño en el EFB (BP 0x49 / 0x4A) */
    uint32_t dst_ancho, dst_alto; /* tamaño del destino (con mipmap, la caja de 2×2 deja la mitad) */
    uint32_t fmt;               /* GXTexFmt del destino, como GXSetTexCopyDst (Z si PE, BP 0x43, está en Z24) */
    uint32_t fis;               /* física del destino (BP 0x4B) */
    uint8_t mip, z, pantalla;   /* pantalla = 1: copia al XFB (bit 14): fin de frame, sin destino */
} GxEstCopia;

/* lo que el estado sabe de la orden que entrega al visitante (solo valen los campos del tipo de la orden) */
typedef struct GxEstOrden {
    /* GXDEC_BP 0x65: ranura (0-19; -1 si no es de una región por defecto: no se cargó nada) y entradas de la carga */
    int tlut_ranura;
    uint32_t tlut_entradas;
    /* GXDEC_BP 0x52 */
    GxEstCopia copia;
    /* GXDEC_XF_INDX: el array (12-15) y los bytes que necesita desde su base */
    unsigned indx_array;
    uint64_t indx_nec;
    /* GXDEC_DIBUJO (solo con ne > 0: los dibujos sin vértices efectivos no llegan al visitante) */
    uint32_t ne;              /* vértices efectivos */
    unsigned clase;           /* GXESTADO_CLASE_* (TAL sin 16:9) */
    float k;                  /* compresión con la que se dibuja (ancho_k si clase ≠ TAL; 1 si no) */
    GxVtxAttr at[GXDEC_NATTR];
    uint64_t array_nec[GXDEC_NATTR]; /* atributos indexados (i ≥ POS): bytes que necesita su array (at[i].array) desde su base; 0 = ninguno */
    const uint8_t* uv_vtx;    /* los ne vértices con las uv de la copia de pantalla corregidas (vbuf); NULL = c->vtx tal cual */
} GxEstOrden;

/* el visitante del backend: ve cada orden DESPUÉS de aplicarla al registro y al estado; 0 para seguir, otro valor para parar */
typedef int (*GxEstVisitante)(void* ud, GxEstado* es, const GxRegFile* r, const GxCmd* c, const GxEstOrden* o);

/* registro a cero (gxdec_iniciar), tablas vacías, 4:3 (k = 1) */
void gxestado_iniciar(GxEstado* es);
/* libera la tabla de ids y el búfer de vértices */
void gxestado_cerrar(GxEstado* es);
/* la vista de la RAM de consola del frame (NULL = vacía) */
void gxestado_mem(GxEstado* es, const GxMemView* mem);

/* un frame: frame++, vista, hash, contadores, clase del frame (16:9), mapas vistos a sucios, gxdec_run con el visitante (puede ser NULL)
 * y la clase del frame siguiente. Devuelve el código de gxdec (o lo que pare el visitante) */
int gxestado_frame(GxEstado* es, const uint8_t* fifo, uint32_t len, const GxMemView* mem, GxEstVisitante v, void* ud);

/* RKO (27/11/26 19:00) — T9.8 (A2): gxestado_frame POR PASOS, para el backend caliente que pasa la FIFO por gxdec con su propio visitante de
 * gxdec en vez de un GxEstVisitante (gxtrad): con gxestado_frame son dos llamadas indirectas por orden (gxdec → gxestado → backend) y
 * el emisor no se integra en el bucle; en gxtrad eso costaba un +3,5 % de gxtrad_frame en combate (build/t98/orq/informe_a2.md). Es
 * EXACTAMENTE gxestado_frame:
 *     gxestado_frame_empezar(es, mem);
 *     rc = gxdec_run(&es->dec, fifo, len, mi_visitante, ud);   y en mi_visitante(ud, r, c):
 *         GxEstOrden o; if (!gxestado_orden(es, r, c, &o)) return 0;  ...emitir con (r, c, &o)...;  gxestado_orden_fin(es, r, c);
 *     gxestado_frame_acabar(es, rc);
 * gxestado_orden aplica la orden al estado y rellena o (0 = la orden no llega al backend: dibujo sin vértices efectivos);
 * gxestado_orden_fin resuelve, tras un dibujo, las texturas que el backend no resolvió en su sitio. */
void gxestado_frame_empezar(GxEstado* es, const GxMemView* mem);
void gxestado_frame_acabar(GxEstado* es, int rc);
int gxestado_orden_aplicar(GxEstado* es, const GxRegFile* r, const GxCmd* c, GxEstOrden* o);
void gxestado_tex_resolver(GxEstado* es, const GxRegFile* r);
/* RKO (04/12/26 10:03) — T9.13a (A): lo que gxestado_orden deja en el estado con n_vacios + n dibujos SEGUIDOS (sin órdenes entre medias: el registro r es el
 * mismo para todos), n de ellos con vértices efectivos (ne en total), SOLO sin el 16:9 (es->ancho = 0: la clase es TAL y k = 1) — dibujos_quitados y
 * las perspectivas, como n llamadas a gxestado_orden (gxpaq, al repetir una DL de su caché como un bloque). gxestado_orden_fin sigue siendo por
 * dibujo (tras el primero con vértices no hace nada si entre medias nadie ensucia texturas). */
void gxestado_dibujos(GxEstado* es, const GxRegFile* r, uint32_t n_vacios, uint32_t n, uint32_t ne);
/* RKO (11/12/26 12:33) — T9.19 (A): lo mismo CON el 16:9 cuando se puede. gxestado_ancho_bloque: 1 si la clase del 16:9 (y la k) de un dibujo
 * con el registro r sale sin mirar sus vértices ni su VAT y gxestado_orden no reescribiría sus uv (*clase, *k = las que le daría; sin 16:9,
 * TAL y 1); 0 = hay que ir dibujo a dibujo. No cambia nada. gxestado_dibujos_ancho: gxestado_dibujos con esa clase y esa k (+ ancho_dib) */
int gxestado_ancho_bloque(const GxEstado* es, const GxRegFile* r, unsigned* clase, float* k);
void gxestado_dibujos_ancho(GxEstado* es, const GxRegFile* r, uint32_t n_vacios, uint32_t n, uint32_t ne, unsigned clase, float k);
/* lo que el estado hace con un BP de textura: los mapas sucios (mode0/1, image0/3, tlut) y vistos (image3) */
static inline void gxestado_bp_textura(GxEstado* es, uint32_t reg) {
    if ((reg >= 0x80 && reg <= 0x9B) || (reg >= 0xA0 && reg <= 0xBB)) {
        uint32_t idx = reg - 0x80u, clase = (idx & 0x1Fu) / 4u, m = (idx & 3u) + (idx >= 0x20u ? 4u : 0u);
        if (clase == 0 || clase == 1 || clase == 2 || clase == 5 || clase == 6) es->tex_sucia |= (uint8_t)(1u << m);
        if (clase == 5) es->tex_vista |= (uint8_t)(1u << m);
    }
}
static inline int gxestado_orden(GxEstado* es, const GxRegFile* r, const GxCmd* c, GxEstOrden* o) {
    /* solo los BP, los LOAD_INDX y los dibujos tocan el estado o llevan algo en o: el resto va directo al backend; de los BP, solo la
     * copia (0x52) y la carga de TLUT (0x65) llevan algo en o (los de textura, aquí mismo: son la mayoría de las órdenes) */
    if (c->tipo == GXDEC_BP) {
        if (c->reg != 0x52 && c->reg != 0x65) {
            gxestado_bp_textura(es, c->reg);
            return 1;
        }
    } else if (c->tipo != GXDEC_XF_INDX && c->tipo != GXDEC_DIBUJO) {
        return 1;
    }
    return gxestado_orden_aplicar(es, r, c, o);
}
static inline void gxestado_orden_fin(GxEstado* es, const GxRegFile* r, const GxCmd* c) {
    if (c->tipo == GXDEC_DIBUJO && (es->tex_sucia & es->tex_vista) != 0) gxestado_tex_resolver(es, r);
}
/* RKO (07/11/26 08:07) — T7.19 (B): el «análisis sin dibujar» (para resimular tras restaurar): deja en el estado serializable (registro, mapa
 * de TLUT con su formato, mapas vistos y pendientes) lo mismo que gxestado_frame con la misma FIFO, sin hashes de contenido ni ids
 * (lo comprueba test_estado_gx). Devuelve el código de gxdec. */
int gxestado_analizar(GxEstado* es, const uint8_t* fifo, uint32_t len, const GxMemView* mem);

/* texturas de un dibujo: los mapas pendientes (sucios y vistos), que dejan de estarlo */
unsigned gxestado_tex_pendientes(GxEstado* es);
/* la ranura de TLUT del mapa m (BP 0x98..: el formato de la paleta va en la textura): -1 si la textura no es C4/C8/C14X2 o el
 * desplazamiento no es de una región por defecto (cuenta tlut_sin_ranura); si la ranura tenía otro formato, lo cambia y pone *reemitir
 * a 1 si estaba cargada (el backend que la tenga con el formato dentro, la vuelve a cargar antes de la textura) */
int gxestado_tex_tlut(GxEstado* es, const GxRegFile* r, unsigned m, int* reemitir);

/* RKO (28/11/26 02:10) — T9.9b (A): la textura del mapa m tal como la lee el HARDWARE (sale de gxtrad.c, emitir_texobj, T7.5 R2: era
 * resolución de texturas, no aurora). Lo que es solo de WebGPU (min_lod ≤ max_lod en el BP corregido que aurora necesita) se queda en
 * gxtrad. Nada cambia en el estado (función pura sobre es->dec.mem y r). */
typedef struct GxEstTex {
    uint32_t bp;                       /* primer BP del mapa (gxestado_bp_mapa) */
    uint32_t mode0, mode1, img0, img3; /* BP del mapa tal cual (mode1 sin recortar) */
    uint32_t ancho, alto, fmt, fis;    /* image0 (+1), formato (GXTexFmt) y física de image3 (<< 5) */
    uint8_t filtro_mip; /* el filtro de reducción de mode0 (bits 5-7) usa mips: GX_NEAR_MIP_NEAR 1, LIN_MIP_NEAR 2, NEAR_MIP_LIN 5, LIN_MIP_LIN 6 */
    uint8_t mip;        /* filtro_mip, salvo si los mips no caben en la vista (entonces 0 y niveles = 1) */
    uint8_t fuera;      /* la primera búsqueda en la vista (con los niveles pedidos) falló */
    uint32_t max_lod;   /* con filtro_mip: max_lod de mode1 (bits 8-15, en 1/16 de nivel) recortado al nivel de 1×1 (el hardware no tiene
                         * niveles más allá: 16·log2(máx(ancho, alto)) como mucho); sin filtro_mip, 0 */
    uint32_t niveles;   /* con mip: max_lod/16 + 1; si no, 1 */
    uint64_t tam;       /* gxestado_tam_textura(fmt, ancho, alto, niveles); 0 = formato que no es de textura */
    const uint8_t* p;   /* los tam bytes en la vista (NULL: no caben o formato inválido) */
} GxEstTex;
void gxestado_tex_desc(const GxEstado* es, const GxRegFile* r, unsigned m, GxEstTex* t);

/* tras un rollback: r como registro; mapas vistos = los de image3 ≠ 0 (aproximación), todos pendientes */
void gxestado_restaurar_registro(GxEstado* es, const GxRegFile* r);
/* pone el estado serializable SIN emitir nada (estado_gx_poner y gxtrad_restaurar_todo): registro, mapa de TLUT y mapas vistos (y
 * pendientes) */
void gxestado_poner(GxEstado* es, const GxRegFile* r, const GxEstTlut tlut[GXESTADO_NTLUT], uint8_t tex_vista);

/* RKO (13/11/26 07:34) — T7.22b (A): el 16:9 (el detalle en gxtrad.h, gxtrad_ancho, y en gxestado.c). k = (640/480)·(H/W). activo = 0 o k
 * fuera de (0, 2] → 4:3, k = 1. Devuelve 1 si k cambió (lo que el backend tenga con otro k ya no vale). */
int gxestado_ancho(GxEstado* es, int activo, float k);
/* RKO (13/11/26 20:50) — T7.24a (A): el marcador estirado (gxtrad.h, gxtrad_marcador) */
void gxestado_marcador(GxEstado* es, int estirado);
/* los valores de la clase (valores del juego: sin desfases de ningún backend): la proyección XF 0x1020-0x1026 (P0 y P1 × k con
 * ESCENA), el viewport XF 0x101A-0x101F (ancho y origen x comprimidos por k alrededor de x = 320 con HUD) y el scissor BP 0x20/0x21
 * (izquierda y derecha comprimidas hacia fuera con HUD) */
void gxestado_ancho_proy(const GxEstado* es, const GxRegFile* r, unsigned clase, uint32_t out[7]);
void gxestado_ancho_vp(const GxEstado* es, const GxRegFile* r, unsigned clase, uint32_t out[6]);
void gxestado_ancho_sc(const GxEstado* es, const GxRegFile* r, unsigned clase, uint32_t* bp20, uint32_t* bp21);

/* id estable de la clave (NULL sin memoria) y versión del contenido (hash de p[0..n), una vez por frame) */
GxEstId* gxestado_id(GxEstado* es, const uint32_t clave[GXESTADO_NCLAVE]);
uint32_t gxestado_version(GxEstado* es, GxEstId* e, const uint8_t* p, uint32_t n);

/* ---- funciones puras ---- */
/* contenido → versión (32 bits; C99, sin depender del orden de bytes del host) */
uint32_t gxestado_hash(const uint8_t* p, uint32_t n);
/* desplazamiento de TMEM de BP 0x65 / 0x98.. (10 bits) → ranura 0-19; -1 si no es una región por defecto del SDK */
int gxestado_ranura_tlut(uint32_t tmem);
/* bytes de una textura en la RAM (teselas del hardware por nivel: 8×8 I4/C4/CMPR, 8×4 I8/IA4/C8, 4×4 IA8/RGB565/RGB5A3/C14X2 de 32
 * bytes y RGBA8 de 64; ancho y alto >> nivel, mínimo 1); 0 = formato que no es de textura */
uint64_t gxestado_tam_textura(uint32_t fmt, uint32_t w, uint32_t h, uint32_t niveles);
/* primer BP del mapa m (0-7): 0x80 + m o 0xA0 + m − 4 (mode0; +4 mode1, +8 image0, +0x14 image3, +0x18 tlut) */
uint32_t gxestado_bp_mapa(unsigned m);
/* vértices que dibuja el hardware de un primitivo (prim = op & 0xF8) con n: los primitivos incompletos no se dibujan */
uint32_t gxestado_vertices(uint32_t prim, uint32_t n);
/* palabra de XF (memoria 0x000-0x67F o registro 0x1000-0x1057; 0 fuera) */
uint32_t gxestado_xf_palabra(const GxRegFile* r, uint32_t a);
/* la copia del EFB con BP 0x52 = cpv y el registro r */
void gxestado_copia(const GxRegFile* r, uint32_t cpv, GxEstCopia* out);
/* RKO (05/11/26 17:52) — T7.14 (B): una operación lógica (0-15) aproximada con mezcla, para un backend sin operaciones lógicas: {mezcla,
 * resta, factor de origen, factor de destino} con los códigos GX_BL_* del hardware; mezcla = 0: queda como COPY. RKO (02/12/26 22:35) —
 * T9.10c (A): la tabla, REESCRITA desde la semántica de GX (decisión del usuario; sin Dolphin): el porqué de cada fila, en gxestado.c */
const uint8_t* gxestado_logicop_aprox(unsigned op);
/* el viewport del registro en pantalla del juego: escala x, y, z y origen x, y (sin los 342 del hardware) y z */
void gxestado_viewport(const GxRegFile* r, float out[6]);
/* el scissor del registro en pantalla del juego (BP 0x20/0x21 menos 2·el desplazamiento de BP 0x59): izquierda, arriba, derecha y
 * abajo, inclusivos */
void gxestado_scissor(const GxRegFile* r, int32_t out[4]);

#ifdef __cplusplus
}
#endif
#endif
