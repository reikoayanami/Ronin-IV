/* RKO (08/12/26 15:57) — T9.16a (B): las opciones del menú de la Vita (vita_opciones.h): el modelo de las filas sobre EntrenoOpciones (entreno_opciones.cpp con
 * EO_IMAGEN) y su fichero. C99 puro (sin GL ni audio): también en el PC, en la prueba test_vita_opciones. Lo que aplica, en vita_opciones_aplicar.c. */
#include "vita_opciones.h"

#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "entreno.h"
#include "gxgl.h" /* gxgl_tam (gxgl_estado.c, sin GL) */

#ifndef EO_IMAGEN
#error "vita_opciones.c necesita EO_IMAGEN (la Vita lo define sola; en el PC, la prueba con -DEO_IMAGEN)"
#endif

/* ---------------------------------------------------------------- las filas ---- */
/* RKO (11/12/26 10:51) — T9.19 (B): en la APP (MV_APP) la tabla de resoluciones para que el usuario elija la fija (build/t919/REGLAS.md, decisión 3): solo 16:9 (decisión 2), así
 * que el ancho va en la tabla (640×362 y no el 639 que daría gxgl_tam con 960:544). El banco (y la prueba del PC) siguen con las 3 de T9.16a y el 4:3.
 * VO_RES_FIJA (alto; 0 = la fila en el menú): la resolución fija que elija el usuario al cierre del tramo (se quita la fila y manda esa) */
#ifdef MV_APP
#define N_RES 5
static const int RES[N_RES] = {544, 480, 408, 362, 272};
static const int RES_W[N_RES] = {960, 847, 720, 640, 480};
#else
#define N_RES 3
static const int RES[N_RES] = {544, 480, 272};
#endif
#ifndef VO_RES_FIJA
#define VO_RES_FIJA 0
#endif
static const VoFila FILAS[VO_FILAS] = {
    [VO_RESOLUCION] = {VO_PEST_IMAGEN, VO_AL_CERRAR, N_RES, {"Resolución interna", "Internal resolution"},
                       {"Tamaño del EFB: menos = más rápido y más borroso (se aplica al cerrar el menú)",
                        "EFB size: lower = faster and blurrier (applied when the menu closes)"}},
    [VO_ASPECTO] = {VO_PEST_IMAGEN, VO_AL_CERRAR, 2, {"Aspecto", "Aspect ratio"},
                    {"16:9 = panorámica del port (más escenario); 4:3 = la de la consola con bandas negras (al cerrar el menú)",
                     "16:9 = the port's widescreen (more stage); 4:3 = the console's, with black bars (when the menu closes)"}},
    [VO_SS] = {VO_PEST_IMAGEN, VO_AL_CERRAR, 2, {"Supermuestreo", "Supersampling"},
               {"×2: bordes más fieles a la consola, unas 3 veces más GPU (al cerrar el menú)",
                "×2: edges closer to the console, about 3 times the GPU (when the menu closes)"}},
    [VO_MSAA] = {VO_PEST_IMAGEN, VO_AL_REINICIAR, 3, {"MSAA", "MSAA"},
                 {"Antialiasing de vitaGL: se aplica al volver a lanzar el port", "vitaGL antialiasing: applied the next time the port starts"}},
    [VO_REDUCIDO] = {VO_PEST_SONIDO, VO_AL_MOMENTO, 2, {"Sonido reducido", "Reduced sound"},
                     {"Sin la reverb ni el eco y con remuestreos lineales: menos CPU (al momento)",
                      "No reverb or echo and linear resampling: less CPU (immediately)"}},
    /* RKO (10/12/26 08:00) — T9.16b (B): la pestaña Visor ([visor] del entreno.ini; lo leen visor_sobre/visor_paneles cada frame: al momento) */
    [VO_CAPA_CAJAS] = {VO_PEST_VISOR, VO_AL_MOMENTO, 2, {"Cajas y esferas", "Boxes and spheres"},
                       {"Cajas de golpe y esferas de recepción de P1 y P2, encima de la imagen", "P1 and P2 hitboxes and hurt spheres, over the picture"}},
    [VO_CAPA_PANEL] = {VO_PEST_VISOR, VO_AL_MOMENTO, 2, {"Panel (frame data)", "Panel (frame data)"},
                       {"Vida, guardia, chakra, acción y la frame data del último movimiento", "Health, guard, chakra, action and the last move's frame data"}},
    [VO_CAPA_HISTORIAL] = {VO_PEST_VISOR, VO_AL_MOMENTO, 2, {"Historial de entrada", "Input history"},
                           {"Los últimos botones de cada jugador", "Each player's last inputs"}},
    [VO_PROYECTILES] = {VO_PEST_VISOR, VO_AL_MOMENTO, 2, {"Proyectiles", "Projectiles"},
                        {"Cajas de kunais, shuriken y técnicas a distancia (con las cajas)", "Kunai, shuriken and ranged technique boxes (with the boxes)"}},
    [VO_AGARRES] = {VO_PEST_VISOR, VO_AL_MOMENTO, 2, {"Rango de agarre", "Grab range"},
                    {"El sector de agarre y si conectaría ahora (con las cajas)", "The grab sector and whether it would connect now (with the boxes)"}},
    [VO_ESFERAS_APAGADAS] = {VO_PEST_VISOR, VO_AL_MOMENTO, 2, {"Esferas desactivadas", "Disabled spheres"},
                             {"Las esferas de recepción desactivadas: en gris o sin pintar", "Disabled hurt spheres: in grey or not drawn"}},
    [VO_RASTRO] = {VO_PEST_VISOR, VO_AL_MOMENTO, 2, {"Rastro de activos", "Active frames trail"},
                   {"Las cajas de los frames activos del último golpe, superpuestas", "The last hit's active-frame boxes, overlaid"}},
    [VO_RASTRO_FRAMES] = {VO_PEST_VISOR, VO_AL_MOMENTO, 5, {"Frames del rastro", "Trail frames"},
                          {"Cuántos frames activos dibuja el rastro como mucho", "How many active frames the trail draws at most"}},
    /* RKO (10/12/26 08:00) — T9.16b (B): la pestaña Colores ([colores] del entreno.ini; al momento) */
    [VO_COLOR_P1] = {VO_PEST_COLORES, VO_AL_MOMENTO, 10, {"Color de P1", "P1 colour"},
                     {"Esferas, tarjeta y cabecera del panel de P1", "P1's spheres, card and panel header"}},
    [VO_COLOR_P2] = {VO_PEST_COLORES, VO_AL_MOMENTO, 10, {"Color de P2", "P2 colour"},
                     {"Esferas, tarjeta y cabecera del panel de P2", "P2's spheres, card and panel header"}},
    [VO_COLOR_GOLPEA] = {VO_PEST_COLORES, VO_AL_MOMENTO, 10, {"Caja que golpea", "Hitting box"},
                         {"La caja de golpe en sus frames activos", "The hitbox on its active frames"}},
    [VO_COLOR_OCUPADA] = {VO_PEST_COLORES, VO_AL_MOMENTO, 10, {"Caja ocupada", "Spent box"},
                          {"La caja que ya golpeó (no vuelve a golpear en este movimiento)", "The box that already hit (won't hit again this move)"}},
    [VO_RELLENO] = {VO_PEST_COLORES, VO_AL_MOMENTO, 5, {"Relleno de las esferas", "Sphere fill"},
                    {"Opacidad del relleno de las esferas (no = solo el trazo)", "Opacity of the sphere fill (off = outline only)"}},
    [VO_GROSOR] = {VO_PEST_COLORES, VO_AL_MOMENTO, 5, {"Grosor del trazo", "Line width"},
                   {"Grosor del trazo de cajas y esferas", "Line width of boxes and spheres"}},
    /* RKO (10/12/26 10:04) — T9.16b (B): decisión del usuario (AVISOS 09:54): en la Vita es el tamaño de la ventaja (+N/−N) que dibuja A; mismo valor
     * (escala_panel) y misma clave del .ini que el panel del PC */
    [VO_TAMANO_PANEL] = {VO_PEST_COLORES, VO_AL_MOMENTO, 5, {"Tamaño de la ventaja", "Advantage size"},
                         {"Tamaño de la ventaja (+N / −N) sobre cada luchador", "Size of the frame advantage (+N / −N) over each fighter"}},
};
static const int MSAA[3] = {0, 2, 4};
/* RKO (10/12/26 08:00) — T9.16b (B): los valores de Visor y Colores (los de serie de eo_por_defecto, dentro: rastro 10, relleno 28/255, grosor 1, panel 1) */
static const int RASTRO_N[5] = {5, 10, 15, 20, 30};
static const float RELLENO_V[5] = {0.0f, 28.0f / 255.0f, 0.25f, 0.4f, 0.6f};
static const float GROSOR_V[5] = {0.5f, 1.0f, 1.5f, 2.0f, 3.0f};
static const float PANEL_V[5] = {0.6f, 0.8f, 1.0f, 1.2f, 1.5f};
#define N_PALETA 10
static const struct {
    uint8_t r, g, b;
    const char* nombre[2];
} PALETA[N_PALETA] = {
    /* los 4 primeros = P1-P4 de serie (visor2d.c), luego el rojo y el naranja de las cajas de serie */
    {64, 191, 255, {"Azul cielo", "Sky blue"}}, {140, 255, 90, {"Verde lima", "Lime green"}}, {255, 220, 60, {"Amarillo", "Yellow"}},
    {230, 110, 255, {"Violeta", "Violet"}},     {255, 40, 40, {"Rojo", "Red"}},               {255, 150, 25, {"Naranja", "Orange"}},
    {255, 255, 255, {"Blanco", "White"}},       {0, 255, 255, {"Cian", "Cyan"}},             {255, 105, 180, {"Rosa", "Pink"}},
    {40, 90, 255, {"Azul", "Blue"}},
};
static const unsigned BIT_CAPA[3] = {1u, 2u, 4u}; /* VISOR_CAPA_CAJAS, _PANEL, _HISTORIAL (entreno_opciones.cpp: CAPA_*) */

/* el color de una fila de Colores */
static EoColor* color_de(EntrenoOpciones* o, int f) {
    switch (f) {
    case VO_COLOR_P1: return &o->jugador[0];
    case VO_COLOR_P2: return &o->jugador[1];
    case VO_COLOR_GOLPEA: return &o->caja_golpea;
    case VO_COLOR_OCUPADA: return &o->caja_ocupada;
    }
    return NULL;
}
static int paleta_de(const EoColor* c) {
    int i;
    for (i = 0; i < N_PALETA; i++)
        if (c->r == PALETA[i].r && c->g == PALETA[i].g && c->b == PALETA[i].b) return i;
    return N_PALETA; /* propio */
}
/* el índice de v en una lista de floats (el más cercano: el .ini puede traer 0,11 por 28/255) */
static int cercano(const float* l, int n, float v) {
    int i, m = 0;
    for (i = 1; i < n; i++) {
        const float d = l[i] > v ? l[i] - v : v - l[i], dm = l[m] > v ? l[m] - v : v - l[m];
        if (d < dm) m = i;
    }
    return m;
}

const char* vo_pestana_nombre(int k, int id) {
    static const char* const N[VO_PESTANAS][2] = {{"Imagen", "Picture"}, {"Sonido", "Sound"}, {"Visor", "Viewer"}, {"Colores", "Colours"}, {"Mandos", "Controls"}};
    return k >= 0 && k < VO_PESTANAS ? N[k][id == 1 ? 1 : 0] : "";
}
/* RKO (10/12/26 09:35) — T9.16b (B): en la Vita el visor = cajas + la ventaja en grande (decisión del usuario, AVISOS 09:19): sin panel ni historial */
int vo_oculta(int f) {
#ifdef MV_APP
    /* RKO (11/12/26 10:51) — T9.19 (B): en la app de la Vita no hay 4:3 (decisión del usuario 11/12/26) y, con VO_RES_FIJA, tampoco la fila de la resolución */
    if (f == VO_ASPECTO || (VO_RES_FIJA != 0 && f == VO_RESOLUCION)) return 1;
#endif
    return f == VO_CAPA_PANEL || f == VO_CAPA_HISTORIAL;
}

/* lo que está en uso: la imagen desde vo_cargar o el último vo_imagen_aplicar bueno; el MSAA del arranque */
static int en_uso_res = 544, en_uso_formato = 1, en_uso_ss = 1, msaa_arranque;
static int roto;            /* el fichero se cargó con errores: al guardar se aparta como .roto */
static char aviso[200];
static char ruta_actual[512];

const VoFila* vo_fila(int f) { return f >= 0 && f < VO_FILAS ? &FILAS[f] : NULL; }

static void avisar(const char* txt) {
    snprintf(aviso, sizeof aviso, "%s", txt);
}
const char* vo_aviso(void) { return aviso; }

int vo_valor(int f) {
    const EntrenoOpciones* o = eo_opciones();
    int i;
    switch (f) {
    case VO_RESOLUCION:
        for (i = 0; i < N_RES; i++)
            if (o->res_alto == RES[i]) return i;
        return 0;
    case VO_ASPECTO: return o->formato == 1 ? 0 : 1;
    case VO_SS: return o->ss == 2 ? 1 : 0;
    case VO_MSAA:
        for (i = 0; i < 3; i++)
            if (o->msaa == MSAA[i]) return i;
        return 0;
    case VO_REDUCIDO: return o->reducido ? 1 : 0;
    /* RKO (10/12/26 08:00) — T9.16b (B): Visor y Colores */
    case VO_CAPA_CAJAS: return (o->capas & BIT_CAPA[0]) != 0;
    case VO_CAPA_PANEL: return (o->capas & BIT_CAPA[1]) != 0;
    case VO_CAPA_HISTORIAL: return (o->capas & BIT_CAPA[2]) != 0;
    case VO_PROYECTILES: return o->proyectiles ? 1 : 0;
    case VO_AGARRES: return o->agarres ? 1 : 0;
    case VO_ESFERAS_APAGADAS: return o->esferas_apagadas ? 1 : 0;
    case VO_RASTRO: return o->rastro ? 1 : 0;
    case VO_RASTRO_FRAMES: {
        int m = 0;
        for (i = 1; i < 5; i++)
            if ((o->rastro_frames > RASTRO_N[i] ? o->rastro_frames - RASTRO_N[i] : RASTRO_N[i] - o->rastro_frames) <
                (o->rastro_frames > RASTRO_N[m] ? o->rastro_frames - RASTRO_N[m] : RASTRO_N[m] - o->rastro_frames))
                m = i;
        return m;
    }
    case VO_COLOR_P1: case VO_COLOR_P2: case VO_COLOR_GOLPEA: case VO_COLOR_OCUPADA:
        return paleta_de(color_de(eo_mutables(), f));
    case VO_RELLENO: return cercano(RELLENO_V, 5, o->relleno_esferas);
    case VO_GROSOR: return cercano(GROSOR_V, 5, o->grosor);
    case VO_TAMANO_PANEL: return cercano(PANEL_V, 5, o->escala_panel);
    }
    return -1;
}

int vo_poner(int f, int i) {
    EntrenoOpciones* o = eo_mutables();
    if (f < 0 || f >= VO_FILAS || i < 0 || i >= FILAS[f].n) return -1;
    switch (f) {
    case VO_RESOLUCION: o->res_alto = RES[i]; break;
    case VO_ASPECTO:
#ifdef MV_APP
        if (i != 0) return -1; /* RKO (11/12/26 10:51) — T9.19 (B): el 4:3 no existe en la app */
#endif
        o->formato = i == 0 ? 1 : 0;
        break;
    case VO_SS: o->ss = i + 1; break;
    case VO_MSAA: o->msaa = MSAA[i]; break;
    case VO_REDUCIDO: o->reducido = i; break;
    /* RKO (10/12/26 08:00) — T9.16b (B): Visor y Colores (el color: r, g, b de la paleta; la opacidad, la que tenía) */
    case VO_CAPA_CAJAS: case VO_CAPA_PANEL: case VO_CAPA_HISTORIAL: {
        const unsigned b = BIT_CAPA[f - VO_CAPA_CAJAS];
        o->capas = i ? (o->capas | b) : (o->capas & ~b);
        break;
    }
    case VO_PROYECTILES: o->proyectiles = i; break;
    case VO_AGARRES: o->agarres = i; break;
    case VO_ESFERAS_APAGADAS: o->esferas_apagadas = i; break;
    case VO_RASTRO: o->rastro = i; break;
    case VO_RASTRO_FRAMES: o->rastro_frames = RASTRO_N[i]; break;
    case VO_COLOR_P1: case VO_COLOR_P2: case VO_COLOR_GOLPEA: case VO_COLOR_OCUPADA: {
        EoColor* c = color_de(o, f);
        c->r = PALETA[i].r, c->g = PALETA[i].g, c->b = PALETA[i].b;
        break;
    }
    case VO_RELLENO: o->relleno_esferas = RELLENO_V[i]; break;
    case VO_GROSOR: o->grosor = GROSOR_V[i]; break;
    case VO_TAMANO_PANEL: o->escala_panel = PANEL_V[i]; break;
    }
    return FILAS[f].cuando;
}

int vo_pendiente(int f) {
    const EntrenoOpciones* o = eo_opciones();
    switch (f) {
    case VO_RESOLUCION: return o->res_alto != en_uso_res;
    case VO_ASPECTO: return o->formato != en_uso_formato;
    case VO_SS: return o->ss != en_uso_ss;
    case VO_MSAA: return o->msaa != msaa_arranque;
    }
    return 0;
}

void vo_restablecer(int pestana) {
    EntrenoOpciones d;
    EntrenoOpciones* o = eo_mutables();
    eo_por_defecto(&d);
    if (pestana == VO_PEST_IMAGEN) o->res_alto = d.res_alto, o->formato = 1, o->ss = d.ss, o->msaa = d.msaa;
    if (pestana == VO_PEST_SONIDO) o->reducido = d.reducido;
    /* RKO (10/12/26 08:00) — T9.16b (B): Visor y Colores: lo de sus filas (y P3/P4, proyectil y agarre, que en la Vita no se enseñan: «restablecer» los deja
     * también como de serie) */
    if (pestana == VO_PEST_VISOR)
        o->capas = d.capas, o->proyectiles = d.proyectiles, o->agarres = d.agarres, o->esferas_apagadas = d.esferas_apagadas, o->rastro = d.rastro,
        o->rastro_frames = d.rastro_frames;
    if (pestana == VO_PEST_COLORES) {
        int k;
        for (k = 0; k < 4; k++) o->jugador[k] = d.jugador[k];
        o->caja_golpea = d.caja_golpea, o->caja_ocupada = d.caja_ocupada, o->proyectil_golpea = d.proyectil_golpea, o->agarre_rango = d.agarre_rango,
        o->agarre_conecta = d.agarre_conecta, o->relleno_esferas = d.relleno_esferas, o->grosor = d.grosor, o->escala_panel = d.escala_panel;
    }
}

void vo_valor_txt(int f, int i, int id, char* buf, size_t n) {
    static const char* const ASP[2][2] = {{"16:9 (panorámica)", "4:3 (bandas)"}, {"16:9 (widescreen)", "4:3 (bars)"}};
    static const char* const SS[2][2] = {{"no", "×2"}, {"off", "×2"}};
    static const char* const MS[2][3] = {{"no", "2×", "4×"}, {"off", "2×", "4×"}};
    static const char* const RED[2][2] = {{"no (completo)", "sí"}, {"off (full)", "on"}};
    id = id == 1 ? 1 : 0;
    if (!buf || !n) return;
    buf[0] = 0;
    /* RKO (10/12/26 08:00) — T9.16b (B): en las filas de color, i = n es el color «propio» del .ini (vo_valor) */
    if (f >= VO_COLOR_P1 && f <= VO_COLOR_OCUPADA && i == FILAS[f].n) {
        const EoColor* c = color_de(eo_mutables(), f);
        snprintf(buf, n, "%s (#%02X%02X%02X)", id ? "custom" : "propio", (unsigned)c->r, (unsigned)c->g, (unsigned)c->b);
        return;
    }
    if (f < 0 || f >= VO_FILAS || i < 0 || i >= FILAS[f].n) return;
    switch (f) {
    case VO_CAPA_CAJAS: case VO_CAPA_PANEL: case VO_CAPA_HISTORIAL: case VO_PROYECTILES: case VO_AGARRES: case VO_RASTRO:
        snprintf(buf, n, "%s", i ? (id ? "on" : "sí") : (id ? "off" : "no"));
        break;
    case VO_ESFERAS_APAGADAS: snprintf(buf, n, "%s", i ? (id ? "in grey" : "en gris") : (id ? "hidden" : "sin pintar")); break;
    case VO_RASTRO_FRAMES: snprintf(buf, n, "%d", RASTRO_N[i]); break;
    case VO_COLOR_P1: case VO_COLOR_P2: case VO_COLOR_GOLPEA: case VO_COLOR_OCUPADA: snprintf(buf, n, "%s", PALETA[i].nombre[id]); break;
    case VO_RELLENO:
        if (i == 0) snprintf(buf, n, "%s", id ? "off (outline)" : "no (solo trazo)");
        else snprintf(buf, n, "%d %%", (int)(RELLENO_V[i] * 100.0f + 0.5f));
        break;
    case VO_GROSOR: snprintf(buf, n, "x%d,%d", (int)GROSOR_V[i], (int)(GROSOR_V[i] * 10.0f + 0.5f) % 10); break;
    case VO_TAMANO_PANEL: snprintf(buf, n, "%d %%", (int)(PANEL_V[i] * 100.0f + 0.5f)); break;
    case VO_RESOLUCION: {
        uint32_t w, h;
#ifdef MV_APP
        w = (uint32_t)RES_W[i], h = (uint32_t)RES[i]; /* RKO (11/12/26 10:51) — T9.19 (B): solo 16:9 */
#else
        gxgl_tam((float)RES[i] / 480.0f, eo_opciones()->formato == 1 ? 960.0f / 544.0f : 0.0f, &w, &h);
#endif
        snprintf(buf, n, "%ux%u", (unsigned)w, (unsigned)h);
        break;
    }
    case VO_ASPECTO: snprintf(buf, n, "%s", ASP[id][i]); break;
    case VO_SS: snprintf(buf, n, "%s", SS[id][i]); break;
    case VO_MSAA: snprintf(buf, n, "%s", MS[id][i]); break;
    case VO_REDUCIDO: snprintf(buf, n, "%s", RED[id][i]); break;
    }
}

/* ---------------------------------------------------------------- el fichero ---- */
int vo_cargar(const char* ruta) {
    int r;
    FILE* f;
    aviso[0] = 0, roto = 0;
    if (ruta != NULL && *ruta) setenv("SCON4_ENTRENO_INI", ruta, 1);
    snprintf(ruta_actual, sizeof ruta_actual, "%s", eo_ruta()); /* eo_cargar la vuelve a leer del entorno */
    r = eo_cargar();
    snprintf(ruta_actual, sizeof ruta_actual, "%s", eo_ruta());
    if (r != 0) {
        /* ¿no se puede leer o tiene errores? (eo_cargar da −1 en los dos casos) */
        f = fopen(ruta_actual, "rb");
        if (f == NULL && errno != ENOENT) {
            avisar("entreno.ini: no se puede leer; valores por defecto");
            r = -1;
        } else {
            /* RKO (08/12/26 17:49) — T9.16a (A): decisión del usuario: con errores, TODO por defecto (antes «lo que vale»); así un «formato» mal escrito
             * queda en 16:9 (el defecto de la Vita) y no en 4:3. El fichero no se toca hasta guardar (entonces se aparta como .roto) */
            eo_olvidar_fichero();
            avisar("ini con errores: valores por defecto (el viejo irá a .roto)"); /* cabe en una línea del menú (920 px a 26 px) */
            roto = 1, r = 1;
        }
        if (f) fclose(f);
    }
    eo_formato_defecto(1); /* sin la línea en el fichero (o con errores), 16:9 (H3: pres=169) */
#ifdef MV_APP
    /* RKO (11/12/26 10:51) — T9.19 (B): en la app de la Vita solo 16:9 (decisión del usuario 11/12/26): un «formato = 4:3» guardado se toma como 16:9 y el fichero queda con 16:9 en
     * el siguiente guardado (cuenta como cambio). VO_RES_FIJA: la resolución fija manda sobre la del fichero (sin guardarla) */
    if (eo_opciones()->formato != 1) eo_mutables()->formato = 1;
    if (VO_RES_FIJA != 0) eo_mutables()->res_alto = VO_RES_FIJA;
#endif
    {
        const EntrenoOpciones* o = eo_opciones();
        en_uso_res = o->res_alto, en_uso_formato = o->formato, en_uso_ss = o->ss, msaa_arranque = o->msaa;
    }
    return r;
}

int vo_cambiado(void) { return eo_cambiado(); }
const char* vo_ruta(void) { return eo_ruta(); }

static int fopen_existe(const char* r) {
    FILE* f = fopen(r, "rb");
    if (f) fclose(f);
    return f != NULL;
}

int vo_guardar(void) {
    if (!eo_cambiado()) return 0;
    if (roto) { /* el roto, aparte (si no, eo_guardar conservaría sus líneas malas y el error volvería en cada arranque) */
        char viejo[600];
        int k, ok = 0;
        /* .roto, o .roto1 … .roto9 si ya hay uno (en la Vita, sceIoRename no pisa un fichero que existe) */
        for (k = 0; k < 10 && !ok; k++) {
            if (k == 0) snprintf(viejo, sizeof viejo, "%s.roto", eo_ruta());
            else snprintf(viejo, sizeof viejo, "%s.roto%d", eo_ruta(), k);
            if (fopen_existe(viejo)) continue;
            ok = rename(eo_ruta(), viejo) == 0;
        }
        if (!ok) {
            avisar("entreno.ini tiene errores y no se pudo apartar como .roto: sin guardar");
            return -1;
        }
        roto = 0;
    }
    if (eo_guardar() != 0) {
        avisar("no se pudo guardar entreno.ini");
        return -1;
    }
    return 0;
}

/* ---------------------------------------------------------------- aplicar (lo puro) ---- */
void vo_imagen_tam(VoImagen* im) {
    const EntrenoOpciones* o = eo_opciones();
    int alto = 544, k;
    for (k = 0; k < N_RES; k++)
        if (o->res_alto == RES[k]) alto = RES[k];
    memset(im, 0, sizeof *im);
#ifdef MV_APP
    { /* RKO (11/12/26 10:51) — T9.19 (B): solo 16:9, el ancho de la tabla */
        for (k = 0; k < N_RES; k++)
            if (alto == RES[k]) im->ancho = (uint32_t)RES_W[k], im->alto = (uint32_t)RES[k];
    }
#else
    gxgl_tam((float)alto / 480.0f, o->formato == 1 ? 960.0f / 544.0f : 0.0f, &im->ancho, &im->alto);
#endif
    im->esc_x = (float)im->ancho / (float)GXGL_LOG_ANCHO, im->esc_y = (float)im->alto / (float)GXGL_LOG_ALTO;
#ifdef MV_APP
    im->ancho169 = 1;
#else
    im->ancho169 = o->formato == 1;
#endif
    im->k169 = im->ancho169 ? (float)((640.0 / 480.0) * (double)im->alto / (double)im->ancho) : 0.0f;
    im->ss = o->ss == 2 ? 2 : 1;
    im->marcador = o->marcador ? 1 : 0;
}

int vo_msaa_arranque(void) { return msaa_arranque == 4 ? 2 : msaa_arranque == 2 ? 1 : 0; }

/* para vita_opciones_aplicar.c: lo que queda en uso tras aplicar */
/* RKO (08/12/26 16:36) — T9.16a (B, R7): ss_efectivo = el g->ss de gxgl (ss=2 que no cabe cae a 1: en uso ×1 y la fila sale «pendiente») */
void vo_imagen_en_uso(int ss_efectivo);
void vo_imagen_en_uso(int ss_efectivo) {
    const EntrenoOpciones* o = eo_opciones();
    en_uso_res = o->res_alto, en_uso_formato = o->formato, en_uso_ss = ss_efectivo;
}
void vo_avisar(const char* txt);
void vo_avisar(const char* txt) { avisar(txt); }
