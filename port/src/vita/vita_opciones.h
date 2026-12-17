/* RKO (08/12/26 15:54) — T9.16a (B): LAS OPCIONES DEL MENÚ DE LA VITA (pestañas Imagen y Sonido): el modelo, su fichero y lo que se aplica (build/t916a/REGLAS.md,
 * «Hecho =» punto 3). A dibuja las pestañas contra esto (menu_vita.cpp); B lo implementa (vita_opciones.c: modelo y fichero, C puro, también en el PC
 * para las pruebas; vita_opciones_aplicar.c: el sonido y la imagen, solo donde hay gxgl y la salida de audio).
 *
 * EL FICHERO: el MISMO entreno.ini del PC (port/src/gfx/entreno_opciones.cpp, eo_*: INI legible, se reescribe SOLO lo que cambia conservando los
 * comentarios, «.tmp» + rename). En la Vita: ux0:data/scon4/entreno.ini (producción) o la ruta que se pase a vo_cargar (PRUEBAS: siempre una carpeta de
 * pruebas, p. ej. ux0:data/scon4/pruebas/menu.ini; vo_cargar pone SCON4_ENTRENO_INI). Secciones que usa la Vita:
 *   [pantalla] formato = 16:9 | 4:3   el aspecto (el de siempre del PC: 16:9 = panorámica del port, gxestado_ancho, = «pres=169» de H3; 4:3 = el de la
 *                                     consola con bandas negras a los lados, «pres=43»). Sin la línea: 16:9 en la Vita (eo_formato_defecto(1)).
 * RKO (11/12/26 10:51) — T9.19 (B): en la APP solo 16:9 (decisión del usuario 11/12/26: sin la fila Aspecto; un 4:3 del .ini → 16:9) y resolucion = 544 | 480 | 408 | 362 | 272
 *   (960×544, 847×480, 720×408, 640×362, 480×272: la tabla para elegir la fija, T9.19); lo de abajo sigue valiendo para el banco.
 *   [imagen]   resolucion = 544 | 480 | 272   el ALTO del EFB físico (el ancho sale del aspecto con gxgl_tam: 960×544 / 725×544, 847×480 / 640×480,
 *                                     480×272 / 363×272). SOLO existe con EO_IMAGEN (la Vita la define sola; el PC no: su .ini y su objeto no cambian)
 *              ss = 1 | 2           el supermuestreo de una muestra de H3 (cfg.ss; el defecto definitivo, en T9.19)
 *              msaa = no | 2x | 4x  el MSAA de vitaGL (vglInitExtended: global, sus FBO también lo usan —framebuffers.o lee msaa_mode—; sin medir)
 *   [sonido]   reducido = si | no    «sonido reducido» de T9.14 (sin la reverb ni el eco del host y remuestreos lineales)
 * Un fichero que no existe: valores por defecto, sin error. Un fichero con errores (valor fuera de rango, clave o sección desconocida, basura):
 * en la Vita NO impide arrancar (en el PC sí): se toma lo que vale, el resto por defecto, y vo_aviso() lo dice para enseñarlo en el menú. Al
 * guardar, el fichero roto se aparta como RUTA.roto y se escribe uno nuevo entero (si no, el error volvería en cada arranque).
 *
 * CUÁNDO SE APLICA cada fila (VoFila.cuando; enséñalo en el menú, p. ej. «al cerrar el menú» / «al volver a lanzar»):
 *   VO_AL_MOMENTO    en cuanto cambia: «sonido reducido» (vo_sonido_aplicar; la salida lo pone entre dos tics del mezclador; al volver a encender los
 *                    auxiliares, mx_aux empieza de cero como uno recién creado: mxa_apagar, T9.16a)
 *   VO_AL_CERRAR     al cerrar el menú, entre dos frames, en el hilo de render: resolución, aspecto y ss (vo_imagen_aplicar: rehace el EFB de gxgl con
 *                    gxgl_cambiar_tam; el contenido del EFB se pierde: el frame siguiente lo repinta entero). Si no cabe en la VRAM (vitaGL libera en
 *                    diferido: el EFB viejo aún cuenta), NO se aplica: queda para el siguiente arranque y vo_aviso() lo dice.
 *   VO_AL_REINICIAR  al volver a lanzar el port: MSAA (vitaGL lo fija en vglInitExtended; vo_msaa_arranque() da lo que hay que pasarle).
 * Lo que se guarde, guardado al cerrar el menú (vo_guardar). */
#ifndef SCON4_VITA_OPCIONES_H
#define SCON4_VITA_OPCIONES_H

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* ---------------------------------------------------------------- las filas (para dibujarlas sin saber de cada opción) ---- */
/* RKO (10/12/26 08:00) — T9.16b (B): + las pestañas Visor y Colores (filas sobre eo_*: [visor] y [colores] del entreno.ini, como el PC; se leen cada frame,
 * así que todas son VO_AL_MOMENTO y no hay nada que aplicar) y Mandos (sin filas: la dibuja menu_vita_b.cpp con vita_mandos.h) */
enum { VO_PEST_IMAGEN = 0, VO_PEST_SONIDO = 1, VO_PEST_VISOR = 2, VO_PEST_COLORES = 3, VO_PEST_MANDOS = 4, VO_PESTANAS };
enum { VO_AL_MOMENTO = 0, VO_AL_CERRAR = 1, VO_AL_REINICIAR = 2 };
enum {
    VO_RESOLUCION = 0, VO_ASPECTO, VO_SS, VO_MSAA, VO_REDUCIDO,
    /* T9.16b: Visor ([visor]: capas = bits de eo_opciones()->capas 1 cajas, 2 panel, 4 historial) */
    VO_CAPA_CAJAS, VO_CAPA_PANEL, VO_CAPA_HISTORIAL, VO_PROYECTILES, VO_AGARRES, VO_ESFERAS_APAGADAS, VO_RASTRO, VO_RASTRO_FRAMES,
    /* T9.16b: Colores ([colores]: p1, p2, caja_golpea, caja_ocupada —paleta con nombre; «propio» si el .ini trae otro—, relleno_esferas, grosor, escala_panel) */
    VO_COLOR_P1, VO_COLOR_P2, VO_COLOR_GOLPEA, VO_COLOR_OCUPADA, VO_RELLENO, VO_GROSOR, VO_TAMANO_PANEL,
    VO_FILAS
};
/* RKO (10/12/26 08:00) — T9.16b (B): el nombre de la pestaña k en el idioma id (0 es, 1 en): «Imagen», «Sonido», «Visor», «Colores», «Mandos» ("" fuera de rango) */
const char* vo_pestana_nombre(int k, int id);

typedef struct VoFila {
    int pestana;                 /* VO_PEST_* */
    int cuando;                  /* VO_AL_* */
    int n;                       /* cuántos valores (índices 0 … n−1, en el orden en que se enseñan) */
    const char* nombre[2];       /* [0] español, [1] inglés (eo_opciones()->idioma) */
    const char* ayuda[2];        /* una línea para el pie del menú */
} VoFila;

/* la fila f (0 … VO_FILAS−1; NULL fuera de rango) */
const VoFila* vo_fila(int f);
/* RKO (10/12/26 09:35) — T9.16b (B): decisión del usuario (orq, AVISOS 09:19: los paneles flotantes son ilegibles a 960×544): 1 = la fila f NO se ofrece
 * en el menú de la Vita (VO_CAPA_PANEL y VO_CAPA_HISTORIAL); el .ini la sigue leyendo y escribiendo tal cual. 0 = se ofrece (y fuera de rango) */
int vo_oculta(int f);
/* el texto del valor i de la fila f en el idioma id (0 es, 1 en), en buf (siempre terminado en 0). La resolución depende del aspecto vigente
 * («960×544», «725×544»…) */
void vo_valor_txt(int f, int i, int id, char* buf, size_t n);
/* el índice vigente de la fila f. T9.16b: en las filas de color puede ser n (= fuera de la lista: el .ini trae un color que no está en la paleta;
 * vo_valor_txt(f, n, …) da «propio (#RRGGBB)»; no se puede elegir con vo_poner, que da −1) */
int vo_valor(int f);
/* pone el índice i en la fila f (fuera de rango: no cambia nada y devuelve −1). Solo cambia el modelo: lo VO_AL_MOMENTO lo aplica quien llama con
 * vo_sonido_aplicar (A, en el mismo sitio). Devuelve f->cuando */
int vo_poner(int f, int i);
/* 1 si la fila f tiene un valor que aún no está en uso (VO_AL_CERRAR antes de vo_imagen_aplicar; VO_AL_REINICIAR distinto del de este arranque):
 * para la marca «pendiente» junto a la fila */
int vo_pendiente(int f);
/* los valores por defecto de una pestaña (botón «Restablecer», si lo hay). T9.16b: Visor y Colores también; Mandos no (es vm_restablecer) */
void vo_restablecer(int pestana);

/* ---------------------------------------------------------------- el fichero ---- */
/* carga entreno.ini (ruta NULL = ux0:data/scon4/entreno.ini en la Vita; en el PC, la de eo_ruta). 0 = bien (o no existe); 1 = con errores (se
 * cargó lo que vale; vo_aviso); −1 = no se pudo leer (por defecto). Llamar UNA vez al arrancar, antes de vo_msaa_arranque, de crear el GxGl
 * (vo_imagen_tam) y de abrir el audio (vo_sonido_aplicar después de au_abrir) */
int vo_cargar(const char* ruta);
/* guarda si algo cambió (al cerrar el menú). 0 = bien o nada que guardar; −1 = no se pudo (vo_aviso). */
int vo_guardar(void);
/* 1 si hay cambios sin guardar */
int vo_cambiado(void);
/* el último aviso para el usuario («» si nada): fichero con errores, no cabe en la VRAM, … (texto en español; corto, una línea) */
const char* vo_aviso(void);
/* la ruta en uso (para el pie del menú) */
const char* vo_ruta(void);

/* ---------------------------------------------------------------- aplicar ---- */
/* EL TAMAÑO DEL EFB de unas opciones (lo que va a GxGlCfg y a gxestado): ancho × alto físicos (gxgl_tam), esc_x/esc_y (= ancho/640, alto/480),
 * ancho169 y k169 (16:9: gxestado_ancho(es, 1, k169); 4:3: gxestado_ancho(es, 0, 0)), ss. Puro (también en el PC) */
typedef struct VoImagen {
    uint32_t ancho, alto;
    float esc_x, esc_y;
    int ancho169;
    float k169;
    int ss;
    int marcador; /* [pantalla] marcador (0 centrado, 1 estirado): gxestado_marcador(es, marcador) */
} VoImagen;
void vo_imagen_tam(VoImagen* im);          /* de las opciones vigentes */
/* lo que hay que pasar a vglInitExtended como SceGxmMultisampleMode: 0 NONE, 1 2X, 2 4X (las del arranque: vo_cargar las fija) */
int vo_msaa_arranque(void);

/* vita_opciones_aplicar.c (no en las pruebas del modelo): */
/* «sonido reducido» vigente → au_sonido_reducido (cualquier hilo; la salida lo toma entre dos tics) */
void vo_sonido_aplicar(void);
#if defined(__vita__) || defined(VO_CON_GXGL)
struct GxGl;
struct GxEstado;
/* EN EL HILO DE RENDER (el dueño del contexto de vitaGL), ENTRE DOS FRAMES (tras el swap, antes del gxgl_frame siguiente) y con el dueño de es
 * quieto (con hilos=3, el trabajador de gxcola sin nada pendiente: gxestado_ancho cambia es). Si el tamaño, el aspecto o el ss de las opciones no
 * son los de g, rehace el EFB (gxgl_cambiar_tam) y pone gxestado_ancho/_marcador. 0 = nada que hacer; 1 = aplicado; −1 = no cabe o falló (sigue
 * el de antes; vo_aviso lo dice; queda para el siguiente arranque) */
int vo_imagen_aplicar(struct GxGl* g, struct GxEstado* es);
#endif
/* RKO (08/12/26 16:04) — T9.16a (B): las cuentas de vo_imagen_aplicar para el resumen del pase MN (cuántos cambios del EFB, cuántos no cupieron, y la VRAM
 * libre de vitaGL —vglMemFree(VGL_MEM_VRAM), KiB— justo antes y justo después del ÚLTIMO cambio; la memoria vieja se libera en diferido, así que la
 * de «después» aún no la cuenta: mírala unos frames más tarde para ver si hay fuga) y el tiempo de CPU del último (µs; sin la GPU) */
typedef struct VoDiag {
    uint32_t aplicados, fallidos;
    uint32_t vram_antes_kib, vram_despues_kib;
    uint32_t us_ultimo;
} VoDiag;
const VoDiag* vo_diag(void);

#ifdef __cplusplus
}
#endif
#endif
