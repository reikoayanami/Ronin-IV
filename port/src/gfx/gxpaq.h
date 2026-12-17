/* RKO (27/11/26 22:57) — T9.9a (A): gxpaq, la GEOMETRÍA EN PAQUETES DE DIBUJO para el backend de la Vita (ADR 008, fila T9.9a y «Imagen: backend
 * propio sobre vitaGL», punto «Arquitectura»; docs/f9/imagen-spike.md §6: fusionar dibujos y la caché de DL son obligatorios en el núcleo del
 * render). Cuelga de gxestado + gxdec (nunca de gxtrad ni de aurora). C99 puro: solo libc (malloc/realloc/free/memcpy/memset/memcmp); compila
 * con VitaSDK (-std=c99 -pedantic -Wall -Wextra) sin avisos; nada de %zu.
 *
 * Un frame de FIFO → una lista de LOTES. Un lote = dibujos CONSECUTIVOS con el mismo estado de dibujo (todo el registro de GX salvo la lista
 * blanca de abajo) y sin sucesos entre ellos; sus vértices van des-indexados y convertidos a un formato canónico del host, sus primitivos
 * como listas de índices u16 y las matrices de cada vértice en una PALETA del lote (cada vértice lleva su ranura). El orden de dibujo del
 * frame no cambia: los lotes van en orden y, dentro de un lote, los dibujos también.
 *
 * VÉRTICE CANÓNICO (la disposición, GxPaqFormato, es la misma en todo el lote; bytes en el orden del host: little-endian en x86 y en el ARM
 * de la Vita, comprobado al compilar). En este orden, cada uno solo si el VCD lo trae:
 *   posición    f32 × npos (3 = XYZ; 2 = XY: el backend pone z = 0)
 *   normal      f32 × nnrm (3; 9 con NBT: N, B, T)
 *   color 0, 1  RGBA8 (4 bytes cada uno)
 *   textura n   f32 × ntex[n] (2 = ST; 1 = S), n = 0..7
 * Conversión EXACTA a la semántica de GX (YAGCD §5.x «vertex attribute formats»; el SDK, GXSetVtxAttrFmt):
 *   - componentes enteros de posición y textura: (float)v · 2^-frac, exacto (v cabe en 24 bits y 2^-frac es una potencia de 2 que no
 *     desborda ni da diminutos: frac ≤ 31); f32 (y los formatos 5-7, como gxdec): los bits tal cual, sin la fracción;
 *   - normal: s8 → v/2^6, s16 → v/2^14 (los bits de fracción fijos de GX); u8 y u16 (no válidos en el SDK: GXSetVtxAttrFmt solo admite
 *     GX_S8/GX_S16/GX_F32 en GX_VA_NRM) con la misma fracción y sin signo (se cuentan en st.nrm_sin_signo); f32 tal cual. NBT3 (tres índices):
 *     N del 1.º, B del 2.º y T del 3.º, cada uno un vector de 3 componentes en base + idx·paso + k·3·tamaño_componente (k = 0, 1, 2);
 *   - colores, como el hardware al expandir: RGB565 → r8 = r5<<3 | r5>>2, g8 = g6<<2 | g6>>4 (se repiten los bits altos), a = 255;
 *     RGB8 y RGBX8 → a = 255 (la X no se lee); RGBA4 → n·17 (= n<<4 | n); RGBA6 → n6<<2 | n6>>4; RGBA8 tal cual; 6-7 como RGBA8 (gxdec
 *     les da 4 bytes). El bit cnt de los colores no cuenta: el formato dice qué hay;
 *   - índices de matriz (PNMTXIDX, TEXnMTXIDX): u8 & 0x3F (6 bits: 64 filas de 4 palabras de la memoria de matrices de XF).
 * Índices de array: elemento = (base CP 0xA0+i & 0x3FFFFFFF) + índice · (paso CP 0xB0+i & 0xFF), como gxdec; gxdec ya comprobó que
 * [elemento(mín), elemento(máx) + tamaño) está en la vista. El índice 0xFF/0xFFFF de POS es un vértice más (como gxdec; el juego no lo usa).
 *
 * PRIMITIVOS (sobre los vértices EFECTIVOS de gxestado_vertices: el hardware no dibuja un primitivo incompleto), sin quitar degenerados,
 * conservando el giro de GX (el culling depende de él; el orden es el de rasterizado del hardware):
 *   QUADS/QUADS2  cada cuatro (0,1,2,3) → (0,1,2) y (0,2,3)          TRIANGLES  (3k, 3k+1, 3k+2)
 *   TRISTRIP      triángulo i: par (i, i+1, i+2), impar (i+1, i, i+2)  TRIFAN     (0, i+1, i+2)
 *   LINES (2k, 2k+1) · LINESTRIP (i, i+1) · POINTS i: clases aparte (GXPAQ_LIN, GXPAQ_PUN), cada una en sus lotes.
 *
 * MATRICES. Cada vértice lleva fmt.nmtx ranuras u8 de la paleta del lote (flujo aparte, `mtx`): [0] posición (PNMTXIDX del vértice, o
 * CP 0x30 bits 0-5); [fmt.m_nrm] normal, solo si hay normal (la misma fila, & 31: XF 0x400 + 3·(i & 31), SDK GXLoadNrmMtxImm); y una por
 * texgen n < fmt.ntexgen (XF 0x103F & 0xF, máx. 8): TEXnMTXIDX del vértice, o CP 0x30 bits 6+6n (n < 4) / CP 0x40 bits 6(n−4). La paleta
 * guarda las matrices POR VALOR (copiadas de XF al dibujar): 12 palabras desde 4·i (posición y textura, 3×4 por filas; una de 2×4 lleva
 * también las 4 palabras siguientes, como las lee el contrato) y 9 desde 0x400 + 3·(i & 31) (normal, w[9..11] = 0). Si en el lote una
 * matriz se reescribe, lo que viene después usa otra ranura con el valor nuevo. Los índices por defecto se toman de CP (como gxestado.c);
 * los dibujos con CP 0x30/0x40 distinto de XF 0x1018/0x1019 se cuentan (st.matidx_cp_xf).
 *
 * LA CLAVE DEL LOTE: un dibujo sigue en el lote abierto si (a) desde el dibujo anterior del lote no ha cambiado ningún registro de GX
 * (BP, CP, XF memoria y registros: todo el GxRegFile) salvo los de la LISTA BLANCA; (b) no ha habido ningún SUCESO; (c) la disposición
 * canónica (npos, nnrm, colores, ntex[]) y la clase de primitivo son las mismas; (d) la clase del 16:9 de gxestado (o->clase) es la misma;
 * (e) caben sus matrices en la paleta (cfg.max_paleta) y sus vértices en u16. Si no, empieza otro. Lo que no se sabe clasificar rompe el lote.
 * LISTA BLANCA (lo que PUEDE diferir entre dos dibujos de un lote; acordada con B en build/t99a/AVISOS.md, 27/11/26 22:54):
 *   W1 XF 0x000-0x10B   matrices de posición y textura: van por valor a la paleta, por vértice (la fila 63 con 3×4 acaba en 0x107 = 63·4 + 11; 0x108-0x10B no los lee el hardware)
 *   W2 XF 0x400-0x467   matrices normales, ídem (la normal 31 acaba en 0x465 = 0x400 + 3·31 + 8; 0x466-0x467 no se leen)
 *   W3 CP 0x30, 0x40    MATINDEX_A/B (índices por defecto): la matriz efectiva de cada vértice ya va en su ranura
 *   W4 XF 0x1018, 0x1019  la copia de MATINDEX en XF (GXSetCurrentMtx escribe las dos): ídem
 *   W5 CP 0x50, 0x60, 0x70-0x77, 0x80-0x87, 0x90-0x97  VCD y VAT: dicen cómo LEER el vértice y lo leído va convertido; con la condición (c)
 *   W6 CP 0xA0-0xBF     bases y pasos de los arrays: los vértices van des-indexados (los de 12-15 solo alimentan LOAD_INDX, cuyo resultado
 *                       está en XF: se compara o es W1/W2)
 *   W7 bp_mascara y BP 0xFE  la máscara solo afecta a la escritura BP siguiente, cuyo resultado sí se compara
 *   W8 BP 0x45, 0x47, 0x48   GXSetDrawDone / GXSetDrawSync: testigos para la CPU, no tocan ni un píxel
 * SUCESOS (cortan el lote aunque el registro quede igual): BP 0x52 (copia del EFB: lee lo dibujado antes), 0x60-0x63 (precarga de TMEM),
 * 0x64/0x65 (carga de TLUT) y 0x66 (invalidar la caché de texturas). Una DL en línea no corta nada por sí misma.
 *
 * CACHÉ DE MALLAS DE LAS DL. Lo que sale de un CALL_DL (de la FIFO del frame; los de dentro de una pseudo-orden del port no) se guarda y en
 * los frames siguientes se reutiliza SIN decodificar la DL con gxdec, solo si: misma dirección y tamaño; mismos bytes de la DL (hash); mismo
 * VCD, mismos VAT de los formatos que usa y mismas bases y pasos de los arrays que usa; y mismo contenido de los rangos de array que lee
 * (de idx_min a idx_max de GxCmd, por array: hash). Si la DL tiene órdenes de estado (BP, CP, XF, LOAD_INDX) o un dibujo con las uv del
 * 16:9 corregidas (dependen del estado), no se guarda. Las matrices NO van en la malla (los índices crudos sí: las ranuras se ponen en cada
 * frame), ni los índices por defecto ni el número de texgens. Con acierto, gxestado ve igualmente cada dibujo de la DL (gxestado_orden con
 * una GxCmd rehecha desde la DL, que está en la RAM y es la misma): su estado y sus cuentas salen IGUAL que sin caché. Lo que no sale igual:
 * el hash FNV de gxdec (es->dec.hash) no recorre la DL salvo con cfg.hash_dec = 1 (apagado en la Vita: imagen-spike.md §2), y en el
 * GxCmd.pos de lo que sigue a la DL (relativo al trozo tras ella; err_pos se corrige al del frame). El hash de validación no es
 * criptográfico (4 carriles de 32 bits con multiplicación y rotación, como xxHash32, 64 bits al final): rápido en el A9.
 * RKO (04/12/26 11:07) — T9.13a (R): lo de «hash» de este párrafo es de T9.9a: desde T9.13a la validación es EXACTA, por bloques de 512 B de la RAM
 * comparados con una COPIA y un sello monótono (gxpaq.c, sello_rango), y un acierto se repite como un bloque (gxpaq.c, dl_rapido:
 * gxestado ve las cuentas de la DL de una vez, gxestado_dibujos; sin 16:9). Exige la RAM quieta mientras corre gxpaq_frame (M1 de
 * docs/f9/geometria.md).
 * RKO (04/12/26 11:18) — T9.13a (A): TOPE Y LIBERACIÓN DE LAS COPIAS (decisión del usuario: la validación se queda exacta). Cada bloque lleva la cuenta de las
 * entradas de la caché que lo usan (blq_ref: la DL entera desde que se graba; los rangos de array desde dl_cerrar). Al soltar una entrada
 * (poda, invalidación que regraba, gxpaq_cache_vaciar) baja la cuenta y un bloque a 0 pierde su copia (el hueco se reutiliza). Las copias
 * CUENTAN en cache_kb (la capacidad de a_copias). La poda (al empezar el frame, si cache_kb se pasa): fuera las entradas que no se usaron en
 * este frame ni en el anterior, las copias sin dueño, y se compactan las copias si sobran huecos (la memoria vuelve). HISTÉRESIS: tras una
 * poda no se vuelve a podar hasta crecer cache_kb/8 más o pasar 64 frames (si lo vivo no cabe en el tope, no se poda cada frame). Lo que
 * está en uso en cada frame no se poda nunca: el tope es de lo SOBRANTE (lo vivo puede pasarlo).
 * «LA SALIDA YA ESTÁ AHÍ» (T9.13a, gxpaq.c, dl_rapido): gxpaq NO reescribe los bytes de a_vtx/a_mtx/a_idx que el frame anterior dejó en la
 * misma posición con el mismo tramo de la caché. CONTRATO para el backend: las arenas son de gxpaq y de nadie más (solo se leen, nunca se
 * escriben ni se cambian por otras entre frames), y el frame N+1 se escribe en las MISMAS arenas que el N. Un backend que suba a la GPU
 * desde memoria propia con doble búfer (la GPU leyendo el N mientras la CPU escribe el N+1) NO puede usar las arenas como ese búfer: o copia
 * de ellas, o el registro del «ya está» tiene que ser por búfer (el de hace dos frames).
 * RKO (04/12/26 14:02) — T9.13b-1 (A): ARENA ESTABLE. Cada lote se escribe en a_vtx/a_mtx/a_idx en la ZONA que tuvo «el mismo» lote el frame
 * anterior (clave: su primer tramo de la caché (gen, n.º, vez) o, si empieza fresco, el último tramo + ordinal); si no la hay, en un hueco
 * entre las zonas del frame anterior o al final; si crece más que su zona, se muda entero al final. Así un cambio de tamaño ya no corre lo de
 * detrás y el «ya está» (ahora registrado en cada tramo y, en los parciales, en cada dibujo) sigue valiendo. CONSECUENCIAS para quien lea:
 * los lotes NO están seguidos en las arenas ni en orden (L->vtx/mtx/idx dicen dónde; puede haber bytes muertos entre ellos) y
 * st.bytes_vtx/mtx/idx son lo que usan los lotes, NO el tamaño de lo escrito (eso llega hasta el final de la arena). La salida (lotes, su
 * contenido y su orden) es la misma. Invariante: en un frame ningún byte de las arenas se escribe dos veces (zonas disjuntas).
 *
 * USO (un GxPaq y un GxEstado vivos entre frames; el registro inicial, con gxestado_poner o gxestado_restaurar_registro):
 *     GxPaq p; gxpaq_iniciar(&p, NULL);
 *     por frame: rc = gxpaq_frame(&p, &es, fifo, len, &mem);   (hace gxestado_frame_empezar/acabar: no llames a gxestado_frame)
 *                for (i = 0; i < p.n_lotes; i++) dibujar(&p.lotes[i]);   (punteros válidos hasta el siguiente gxpaq_frame)
 *     gxpaq_cerrar(&p);
 * gxpaq_canonico recorre el último frame en la forma canónica de comparación (solo pruebas: no es el camino caliente). */
#ifndef SCON4_GFX_GXPAQ_H
#define SCON4_GFX_GXPAQ_H

#include "gxdec.h"
#include "gxestado.h"
#include "gxtev.h" /* RKO (28/11/26 21:55) — T9.10a (R): GxTevBanco, el banco de BP 0xE0-0xE7 (registros TEV y konst comparten dirección) */

#ifdef __cplusplus
extern "C" {
#endif

enum { GXPAQ_TRI = 0, GXPAQ_LIN = 1, GXPAQ_PUN = 2 }; /* clase de primitivo */
#define GXPAQ_PALETA_DEF 64u                          /* matrices por lote antes de partirlo */
#define GXPAQ_CACHE_KB_DEF 32768u                     /* tope de la caché de DL (KiB) */
#define GXPAQ_ERR_MEMORIA (-100)                      /* gxpaq_frame: sin memoria (los códigos de gxdec son de -1 a -4) */

typedef struct GxPaqConfig {
    uint32_t max_paleta; /* 8-255; un dibujo que necesita más va solo en su lote con las que necesite (máx. 96) */
    uint32_t cache_kb;   /* al pasarse, al empezar un frame se tiran las entradas que no se usaron en el frame anterior */
    uint8_t cache_dl;    /* 1: caché de mallas de las DL */
    uint8_t hash_dec;    /* 1: con acierto, es->dec.hash también recorre los bytes de la DL (igual que sin caché) */
    /* RKO (02/12/26 21:56) — T9.10c (A): ganchos del backend (gxgl.c), NULL = nada (lo de antes). cb_lote: al abrir cada lote (n.º de lote del
     * frame), con el registro ENTERO de su primer dibujo y gxestado en ese momento (la TLUT de las ranuras es la de ese momento: el backend
     * resuelve ahí las texturas, como el visitante de gxtrad, y describe el TEV). cb_suceso: en cada BP 0x52 (copia del EFB), con el registro
     * y la orden, y el n.º del lote que vendrá después. */
    void (*cb_lote)(void* ud, GxEstado* es, const GxRegFile* r, uint32_t lote);
    void (*cb_suceso)(void* ud, GxEstado* es, const GxRegFile* r, const GxCmd* c, uint32_t lote_sig);
    void* ud;
    /* RKO (04/12/26 09:35) — T9.13a (A): para MEDIR en el aparato (el pase G de port/src/vita/banco_gx.c), NULL/0 = lo de siempre.
     * dec_run: el gxdec_run que recorre la FIFO (NULL = gxdec_run; el banco pasa su copia sin el hash FNV, como irá en la Vita).
     * reloj: µs (plat_us); si no es NULL, st.us_* acumula el tiempo de cada fase por bloque grande (por CALL_DL y por dibujo fresco, nunca
     * por vértice). ablar: GXPAQ_ABL_*, apaga una pieza para ver cuánto cuesta: con alguno puesto LA SALIDA NO VALE (solo el tiempo). */
    int (*dec_run)(GxDec* d, const uint8_t* fifo, uint32_t len, GxVisitante v, void* ud);
    uint64_t (*reloj)(void);
    uint32_t ablar;
    /* RKO (04/12/26 14:17) — T9.13b-1 (A, propuesta de B): cb_dibujo (NULL = nada): el gancho de las texturas (gxtex) dentro de la pasada de
     * gxpaq, para no decodificar la FIFO otra vez con gxestado_frame. Se llama en cada dibujo NO vacío tras gxestado_orden y antes de abrir
     * lote y de gxestado_orden_fin: el mismo punto y el mismo GxEstado (p->es) que ve el visitante de gxestado_frame. En los aciertos de la
     * caché, UNA vez por DL (en una DL guardada no hay órdenes de estado: registro y estado de texturas iguales en todos sus dibujos) → el
     * gancho TIENE que ser idempotente con el mismo estado (como vis_tex de banco_gx.c: gxestado_tex_pendientes se vacía). Con ablar
     * GXPAQ_ABL_ORDEN no se llama en los aciertos. */
    void (*cb_dibujo)(void* ud, GxEstado* es, const GxRegFile* r);
    /* RKO (11/12/26 12:33) — T9.19 (A): con el 16:9, los aciertos de la caché van como un bloque (dl_rapido) si la clase de la DL no depende de sus
     * vértices (gxestado_ancho_bloque); ancho_lento = 1, dibujo a dibujo como antes de T9.19 (diagnóstico; la salida es la misma) */
    uint8_t ancho_lento;
    uint8_t barrido_viejo; /* RKO (11/12/26 12:45) — T9.19 (A): 1 = gxpaq_frame_barrer con val_barrer de una pieza (pruebas: la misma salida que en tres pasos) */
} GxPaqConfig;
/* RKO (04/12/26 09:35) — T9.13a (A): las ablaciones (GxPaqConfig.ablar; solo medida) */
#define GXPAQ_ABL_VALIDAR 1u   /* acierto: no se hashean los bytes de la DL ni los rangos de array (CP sí se compara) */
#define GXPAQ_ABL_COPIA 2u     /* acierto: no se copian los atributos guardados al lote */
#define GXPAQ_ABL_RANURAS 4u   /* acierto: no se ponen las ranuras de matriz de los vértices */
#define GXPAQ_ABL_INDICES 8u   /* acierto: no se rebasan los índices al lote */
#define GXPAQ_ABL_ORDEN 16u    /* acierto: gxestado no ve los dibujos de la DL (ni gxestado_orden ni _fin) */
#define GXPAQ_ABL_ESTADO 32u   /* lote nuevo: no se copia el GxPaqEstado (bp, xf_reg, luces, post, banco) */
#define GXPAQ_ABL_CLAVE 64u    /* acierto: el dibujo va al lote abierto sin mirar la clave (sí las ranuras de la paleta) */

/* la disposición canónica del vértice de un lote */
typedef struct GxPaqFormato {
    uint8_t npos;          /* 0 (sin POS en el VCD), 2 o 3 */
    uint8_t nnrm;          /* 0, 3 o 9 */
    uint8_t hay_clr;       /* bit 0 CLR0, bit 1 CLR1 */
    uint8_t ntex[8];       /* 0, 1 o 2 */
    uint8_t d_pos, d_nrm, d_clr[2], d_tex[8]; /* desplazamientos (bytes) */
    uint8_t tam;           /* bytes por vértice (múltiplo de 4) */
    uint8_t ntexgen;       /* XF 0x103F & 0xF, como mucho 8 */
    uint8_t nmtx;          /* ranuras por vértice: 1 + (nnrm ? 1 : 0) + ntexgen */
    uint8_t m_nrm, m_tex;  /* ranura de la normal y de la textura 0 dentro de las nmtx */
} GxPaqFormato;

typedef struct GxPaqMatriz {
    uint32_t w[12]; /* bits de f32 (orden del host): 3×4 por filas; la normal, 3×3 en w[0..8] */
} GxPaqMatriz;

typedef struct GxPaqDibujo {
    uint32_t num;            /* número de dibujo en el frame (todas las órdenes de dibujo, con las DL en línea y las vacías) */
    uint32_t vtx_ini, vtx_n; /* sus vértices en el lote */
    uint32_t idx_ini, idx_n; /* sus índices en el lote */
    uint8_t prim;            /* op & 0xF8 */
    uint8_t de_cache;        /* 1: salió de la caché de DL */
} GxPaqDibujo;

/* el estado de dibujo de un lote (lo que no es matriz ni vértice): el backend lo lee de aquí */
typedef struct GxPaqEstado {
    uint32_t bp[256];
    uint32_t xf_reg[GXDEC_XF_REG];
    uint32_t luces[0x80];  /* XF 0x600-0x67F, solo si hay_luces (algún canal con luz: XF 0x100E-0x1011 bit 1) */
    uint32_t post[0x100];  /* XF 0x500-0x5FF, solo si hay_post (XF 0x1012 bit 0: matrices de después de la transformación) */
    uint8_t hay_luces, hay_post;
    /* RKO (28/11/26 21:55) — T9.10a (R): los registros TEV y las konst en su primer dibujo (bp[0xE0-0xE7] solo guarda la última escritura de cada
     * dirección: con él no se sabe el otro de los dos; gxtev.h, «LOS REGISTROS»). Es lo que el backend pasa a gxtev_describir. */
    GxTevBanco banco;
} GxPaqEstado;

typedef struct GxPaqLote {
    uint32_t num;          /* índice en el frame */
    uint8_t clase;         /* GXPAQ_TRI / _LIN / _PUN */
    uint8_t clase_ancho;   /* GXESTADO_CLASE_* (16:9) */
    float k;               /* compresión del 16:9 (GxEstOrden.k) */
    GxPaqFormato fmt;
    const GxPaqEstado* est;
    const GxPaqMatriz* paleta;
    uint32_t n_paleta;
    const uint8_t* vtx;    /* n_vtx × fmt.tam bytes */
    const uint8_t* mtx;    /* n_vtx × fmt.nmtx ranuras */
    uint32_t n_vtx;
    const uint16_t* idx;   /* 3, 2 o 1 por primitivo, relativos al primer vértice del lote */
    uint32_t n_idx;
    const GxPaqDibujo* dib;
    uint32_t n_dib;
    /* RKO (02/12/26 21:56) — T9.10c (A): 1 si desde el lote anterior cambió algún registro de los que lee gxtev_describir (la foto de la memo,
     * gxtev.h GxTevMemo: BP 0x00, 0x10-0x1F, 0x28-0x2F, 0x42, 0xC0-0xFD con el banco de 0xE0-0xE7; XF 0x500-0x67F; XF 0x1009-0x1012, 0x103F,
     * 0x1040-0x1047, 0x1050-0x1057); 1 en el primer lote del frame. Con 0, la descripción del TEV es la del lote anterior (la memo por lote) */
    uint8_t tev_cambia;
    /* interno: desplazamientos en las arenas mientras se arma el frame */
    uint32_t o_est, o_pal, o_vtx, o_mtx, o_idx, o_dib;
} GxPaqLote;

/* las cifras del último frame (las de la caché, también acumuladas en GxPaq) */
typedef struct GxPaqStats {
    uint32_t dibujos;         /* órdenes de dibujo (todas) */
    uint32_t vacios;          /* sin vértices efectivos (no llegan a ningún lote) */
    uint32_t lotes, vertices, indices, primitivos, matrices;
    uint32_t bytes_vtx, bytes_mtx, bytes_idx, bytes_paleta, bytes_estado;
    uint32_t dl, dl_aciertos, dl_fallos, dl_invalidadas, dl_no_guardables, dl_expansion;
    uint32_t dib_cache, vtx_cache;  /* dibujos y vértices que salieron de la caché */
    /* por qué empezó cada lote (el primero del frame no cuenta) */
    uint32_t corte_estado, corte_suceso, corte_formato, corte_clase, corte_ancho, corte_paleta, corte_u16;
    uint32_t max_paleta_lote;
    /* rarezas (para saber qué cubre la red) */
    uint32_t sin_pos, nbt, nbt3, nrm_sin_signo, matidx_cp_xf, uv_ancho;
    uint32_t cache_entradas, cache_kb;
    uint32_t reg_corte[3];    /* diagnóstico: los tres primeros registros (código interno) que cortaron un lote por estado */
    uint32_t corte_banco;     /* RKO (28/11/26 21:55) — T9.10a (R): de los corte_estado, los que solo vio el banco de 0xE0-0xE7 (bp[] igual) */
    /* RKO (04/12/26 09:35) — T9.13a (A): el desglose (con cfg.reloj; µs del frame, anidados: us_lote va también dentro de us_rep/us_fre):
     * us_val validar la caché (CALL_DL: CP + hash de la DL y de los rangos), us_rep repetir los aciertos, us_fre los dibujos frescos
     * (convertir y, si se graba, guardar), us_lote abrir lotes (GxPaqEstado y gancho). Sin reloj, 0. Y los bytes (siempre): hasheados para
     * validar (bloques de 512 B nuevos del frame) y copiados de las mallas guardadas al lote. */
    uint32_t us_val, us_rep, us_fre, us_lote;
    uint32_t us_dec; /* RKO (11/12/26 13:52) — T9.19 (A): con reloj, lo que el recorrido propio pasa en gxdec (órdenes que no hace él: frescos —us_fre va dentro—,
                      * CALL_DL sin acierto, LOAD_INDX, BP 0x52/0x65) */
    uint32_t bytes_hv, bytes_copia;
    uint32_t dl_bloque, dl_lentas, tramos, tramos_parciales;
    uint32_t copias_kb; /* RKO (04/12/26 11:18) — T9.13a (A): de cache_kb, las copias de los bloques (capacidad de a_copias) */
    uint32_t ya_vtx, ya_mtx, ya_idx; /* RKO (04/12/26 10:14) — T9.13a (A): bytes que NO se escribieron porque la arena ya los tenía (del frame anterior) */ /* RKO (04/12/26 10:12) — T9.13a (A): aciertos repetidos como bloque / dibujo a dibujo; tramos y los que
                                                               * fueron dibujo a dibujo (no cabían en el lote abierto) */
} GxPaqStats;

/* ---- interno (en la cabecera para que el llamador lo tenga en su memoria; no se toca desde fuera) ---- */
typedef struct GxPaqDl GxPaqDl;
typedef struct GxPaqArena {
    uint8_t* p;
    uint32_t n, cap;
} GxPaqArena;
#define GXPAQ_NREG 0x960u /* códigos de registro: BP 0x000-0x0FF, CP 0x100-0x1FF, XF memoria 0x200-0x87F, XF registros 0x900-0x957 */

typedef struct GxPaq {
    GxPaqConfig cfg;
    GxPaqStats st;
    GxPaqLote* lotes;
    uint32_t n_lotes, cap_lotes;
    /* arenas del frame */
    GxPaqArena a_vtx, a_mtx, a_idx, a_pal, a_dib, a_est, a_scr;
    /* el frame en curso */
    GxEstado* es;
    const uint8_t* fifo;
    uint32_t fifo_len, base, reanudar, n_dib;
    uint8_t abierto, suceso;
    uint8_t tev_cambia; /* RKO (02/12/26 21:56) — T9.10c (A): algún registro del TEV cambió desde el último lote (GxPaqLote.tev_cambia) */
    GxRegFile sombra; /* los registros en el último dibujo metido en un lote (los que no son de la lista blanca) */
    /* RKO (28/11/26 21:55) — T9.10a (R): el banco de 0xE0-0xE7 al día (cada BP; vive entre frames y se concilia con el registro al empezar cada uno)
     * y el del último dibujo metido en un lote: la clave del lote lo compara (un cambio de konst con la misma última escritura no se veía) */
    GxTevBanco banco, banco_sombra;
    uint16_t tocados[GXPAQ_NREG];
    uint32_t n_tocados;
    uint8_t marca[GXPAQ_NREG / 8u];
    uint8_t blanca[GXPAQ_NREG / 8u];
    uint8_t ranura_pt[64], ranura_n[32]; /* ranura de la paleta del lote abierto de cada fila de matrices (0xFF: ninguna) */
    /* la caché de DL */
    GxPaqDl* dl;
    uint32_t n_dl, cap_dl, n_tabla, dl_bytes;
    int32_t* tabla;
    int32_t grabando; /* entrada que se está grabando (-1: ninguna) */
    uint32_t tlut_frame[GXESTADO_NTLUT], tlut_k[GXESTADO_NTLUT][2]; /* última carga de cada ranura de TLUT en el frame (BP 0x64, 0x65) */
    /* RKO (04/12/26 10:04) — T9.13a (A): la validación de la caché por bloques de 512 bytes de la RAM comparados contra una COPIA (exacta; antes, un hash):
     * blq_frame = frame de la última comparación, blq_sello = sello del último cambio visto, blq_copia = 1 + su copia en a_copias (0: sin copia);
     * sello = el último sello repartido (gxpaq.c, sello_rango) */
    uint32_t *blq_frame, *blq_sello, *blq_copia;
    uint32_t n_blq, sello;
    GxPaqArena a_copias;
    /* RKO (04/12/26 11:18) — T9.13a (A): el tope (arriba, «TOPE Y LIBERACIÓN»): blq_ref = entradas que usan el bloque; libres = huecos de a_copias para reutilizar;
     * vivas = bloques con copia; poda_kb/poda_frame = la última poda (histéresis); acum_podas = podas hechas */
    uint32_t *blq_ref, *libres;
    uint32_t n_libres, cap_libres, vivas, poda_kb, poda_frame, acum_podas;
    uint32_t frame;
    /* RKO (04/12/26 10:14) — T9.13a (A): «la salida ya está ahí» (gxpaq.c, dl_rapido): el registro de lo que cada tramo de la caché escribió en las arenas en el
     * frame anterior (a_log[log_ant]) y en este; gen = generación de las entradas de la caché (cada grabación, una nueva).
     * RKO (04/12/26 13:43) — T9.13b-1 (A): el registro del «ya está» va ahora en cada tramo de la caché (DlTramo.ya); a_log, abajo */
    GxPaqArena a_log[2];
    uint32_t log_ant, log_c, gen;
    uint64_t acum_aciertos, acum_fallos, acum_invalidadas;
    /* RKO (04/12/26 13:43) — T9.13b-1 (A): LA ARENA ESTABLE (gxpaq.c, «ARENA ESTABLE»). a_log[] guarda ahora las ZONAS de los lotes (clave,
     * desplazamiento y reserva en a_vtx/a_mtx/a_idx) del frame anterior (a_log[log_ant]) y de este; lay_tabla las busca por clave. w = cursor de
     * escritura del lote abierto (bytes; 0 vtx, 1 mtx, 2 idx); lim = fin de su zona (modo 0 y 2); t0 = principio de la cola (fin de las zonas
     * del frame anterior); tl = fin de la cola; usado = bytes de los lotes del frame. modo (por arena) del lote abierto: 0 la zona heredada, 1 la
     * cola, 2 un hueco (a_scr: los huecos entre las zonas del frame anterior, n_hue por arena; hue_i = el que ocupa). limpio: este frame no
     * reutiliza (compactación). clave_*: la clave del lote que se va a abrir (RKO (04/12/26 13:52) — T9.13b-1 (A): modo y huecos) */
    uint32_t w[3], lim[3], t0[3], tl[3], usado[3], n_hue[3], hue_i[3];
    uint8_t modo[3], limpio, item_tramo;
    uint64_t clave_item, clave_base;
    uint32_t n_fresco, n_lay_tabla, acum_compactar;
    int32_t* lay_tabla;
    /* RKO (04/12/26 15:21) — T9.13b-1 (A): el BARRIDO de la validación (gxpaq.c, val_barrer): los bloques mirados en cada frame (a_vistos[vis_c], el del frame en
     * curso; el otro, el del anterior) y el frame de la última reordenación de las copias */
    GxPaqArena a_vistos[2];
    uint32_t vis_c, orden_frame;
    uint8_t dec_viejo; /* RKO (04/12/26 14:42) — T9.13b-1 (A): 1 = recorrer la FIFO con gxdec_run + visitante como antes (solo pruebas: gxpaq.c, recorrer_propio) */
    /* RKO (11/12/26 12:45) — T9.19 (A): el barrido EN TRES PASOS (gxpaq_barrer_*): la lista de bloques del barrido (a_bar: bar_n uint32 y detrás bar_n
     * bytes «igual»), el siguiente trozo libre (bar_sig, atómico: lo reparten dos hilos) y bar_lleno = 0 si preparar dejó el barrido de siempre */
    GxPaqArena a_bar;
    uint32_t bar_n, bar_sig;
    uint8_t bar_lleno;
} GxPaq;

void gxpaq_iniciar(GxPaq* p, const GxPaqConfig* cfg); /* cfg NULL: 64 matrices, caché encendida, 32 MiB, sin hash_dec */
void gxpaq_cerrar(GxPaq* p);
void gxpaq_cache_vaciar(GxPaq* p);
/* un frame: gxestado_frame_empezar, gxdec con el visitante de gxpaq (aplica cada orden a gxestado con gxestado_orden/_fin, como
 * gxestado_frame), gxestado_frame_acabar. Devuelve el código de gxdec (los lotes hasta el error quedan). */
int gxpaq_frame(GxPaq* p, GxEstado* es, const uint8_t* fifo, uint32_t len, const GxMemView* mem);
/* RKO (11/12/26 12:20) — T9.19 (A): lo mismo en tres trozos, que se llaman en este orden y sin otra llamada a p entre medias: gxpaq_frame = empezar +
 * barrer + seguir. barrer (el barrido de la validación de la caché de DL: lee la RAM y escribe solo cosas de p) puede ir en OTRO hilo, con una
 * sincronización (semáforo, join) antes y después; mientras, el que llama solo puede hacer cosas que no toquen p ni escriban la RAM (gxgl: la
 * validación en lote de gxtex). La salida es la misma por construcción */
void gxpaq_frame_empezar(GxPaq* p, GxEstado* es, const uint8_t* fifo, uint32_t len, const GxMemView* mem);
void gxpaq_frame_barrer(GxPaq* p);
int gxpaq_frame_seguir(GxPaq* p);
/* RKO (11/12/26 12:45) — T9.19 (A): gxpaq_frame_barrer = preparar + trabajar + aplicar, la MISMA salida que el barrido de siempre. preparar (un hilo):
 * ordena y apunta los bloques; trabajar: compara la RAM con las copias por trozos (solo lee la RAM y las copias y escribe el «igual» de cada trozo
 * que coge: la pueden llamar VARIOS hilos a la vez, se reparten los trozos); aplicar (un hilo, tras sincronizar con todos los que trabajaron):
 * copia lo que cambió, sellos y vistos, en el orden de siempre */
void gxpaq_barrer_preparar(GxPaq* p);
void gxpaq_barrer_trabajar(GxPaq* p);
void gxpaq_barrer_aplicar(GxPaq* p);
/* ¿puede diferir el registro de código c (GXPAQ_NREG) entre dos dibujos de un lote? (la lista blanca, para las pruebas) */
int gxpaq_lista_blanca(unsigned codigo);

/* ---- la forma canónica de comparación (contrato con el oráculo de B, build/t99a/AVISOS.md 22:50 y 22:54) ---- */
typedef struct GxPaqCanVtx {
    uint32_t pos[3];
    uint8_t npos;
    uint32_t nrm[9];
    uint8_t nnrm;
    uint8_t clr[2][4];
    uint8_t hay_clr;
    uint32_t tex[8][2];
    uint8_t ntex[8];
    uint64_t m_pos, m_nrm, m_tex[8]; /* FNV-1a 64 de las palabras de la matriz (12; la normal 9), cada una con su byte alto primero; 0 si no
                                      * hay (m_nrm sin normal; m_tex[n] con n ≥ ntexgen) */
} GxPaqCanVtx;
typedef struct GxPaqCanPrim {
    uint32_t dibujo, lote;
    uint8_t clase, nv;
    GxPaqCanVtx v[3];
} GxPaqCanPrim;
typedef int (*GxPaqCanCb)(void* ud, const GxPaqCanPrim* p);
/* recorre los primitivos del último frame en orden de dibujo (memset a 0 de cada vértice antes de llenarlo); cb ≠ 0 para y lo devuelve */
int gxpaq_canonico(const GxPaq* p, GxPaqCanCb cb, void* ud);

#ifdef __cplusplus
}
#endif
#endif
