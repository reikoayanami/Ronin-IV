/* RKO (24/10/26 20:59) — T7.11: visor 2D en directo (visor2d.h). Esqueleto del orquestador; lo sustituye el agente V2.
 * RKO (24/10/26 21:10) — T7.11 (V2): el visor 2D en directo (ADR 006 punto 15; docs/f7/mando.md §4.3-§4.5), a partir del prototipo de
 * T5.74 (build/t574/mando/sonda/visor2d.c), que dibujaba un frame de un fd.tsv en un PNG.
 *
 * Dibujo: arriba, la vista LATERAL sobre el eje P1→P2 (horizontal) con la altura y (vertical), con zum que sigue a los dos luchadores;
 * abajo a la izquierda, la CENITAL (x, z; también sigue a los dos, con el borde de la arena, ±79); abajo a la derecha, el PANEL de
 * estado y frame data de cada luchador; en los bordes de la lateral, el HISTORIAL de entrada (P1 a la izquierda, P2 a la derecha).
 * Cajas de golpe: cápsulas de barrido p0 → p1 con su radio, rojas si golpean (g_activo y g_aturd ≠ 0) y naranjas si solo están
 * ocupadas (radio < 0, caja de distancia: solo el contorno).
 * Esferas de recepción: color del jugador (las de tipo 8, cápsulas). Texto con SDL_RenderDebugText (fuente 8×8 de SDL, sin ficheros).
 * Sin la libm del host (regla de T5.73: `nm -u scon4-core` solo da fma y truncf): SDL_cosf/SDL_sinf/SDL_sqrtf, que viven en SDL.
 *
 * Ventana: SDL_CreateWindow + el renderizador POR SOFTWARE (no carga Vulkan/GL: Mesa arrastra libLLVM, que con -rdynamic podría
 * resolver contra símbolos del juego, docs/f7/ventana.md §6; tampoco necesita GPU). Una vez por frame lógico, en el gancho del mando
 * (pad.c → gos_visor_frame → visor2d_frame), en la pila del host: instantánea (visor_leer), frame data en vivo (visor_fd_paso),
 * historial, capturas por lotes, eventos y repintado. SOLO LECTURA: nada escribe en la RAM de consola ni llama al juego.
 *
 * Pausa y avance (mando.md §4.5): con la fuente «vivo» (--mando) los lleva entrada_sdl (toque de Back, F1/F2 de mandos.ini, RB en la
 * pausa) y el visor se engancha a su bucle de pausa para repintar y atender la ventana (entrada_sdl_registrar_visor); sin «vivo» los lleva
 * el visor con su teclado: F1 pausa (dentro del gancho, antes de consumir la fila), F2 un frame lógico. El tiempo virtual no avanza
 * durante la pausa (nada pasa por el bucle ocioso): el hash de SCON4_PAD_LOG sale igual con y sin pausas. */
#include "visor2d.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "entrada_sdl.h"
#include "os/gos_host.h" /* RKO (05/11/26 17:43) — T7.14 (A): gos_host_call en vez de pila_host_llamar */

/* ------------------------------------------------------------------ colores y medidas ---- */
static const SDL_Color COL_FONDO = {18, 18, 24, 255};
static const SDL_Color COL_JUG[4] = {{64, 191, 255, 255}, {140, 255, 90, 255}, {255, 220, 60, 255}, {230, 110, 255, 255}};
static const SDL_Color COL_GOLPEA = {255, 40, 40, 255};
static const SDL_Color COL_OCUPADA = {255, 150, 25, 255};
static const SDL_Color COL_PROY = {255, 64, 64, 255}; /* RKO (13/11/26 19:12) — T7.23 (A): el de la TOUCH (fn_8010D7BC) */
/* RKO (13/11/26 19:26) — T7.23 (B): el rango de agarre (los de serie de [colores] agarre_rango / agarre_conecta del visor sobre la imagen) */
static const SDL_Color COL_AGARRE_RANGO = {255, 200, 50, 255};
static const SDL_Color COL_AGARRE_CONECTA = {60, 255, 110, 255};
static const SDL_Color COL_TEXTO = {230, 230, 230, 255};
static const SDL_Color COL_TENUE = {150, 150, 160, 255};
/* RKO (25/10/26 08:18) — T7.12: los acompañantes (huecos 4-11: clones, marionetas, Akamaru…) iban con el color de P1-P4 por hueco & 3 (el clon
 * de P2 en el hueco 11 salía del color de P4). No se sabe aún de quién es cada uno: un color propio, gris claro, y su etiqueta. */
static const SDL_Color COL_ACOMP = {200, 200, 210, 255};
#define A_ESFERA 0.30f
#define A_GOLPEA 0.50f
#define A_OCUPADA 0.18f

/* vista lateral, cenital y panel (coordenadas lógicas de VISOR_W × VISOR_H) */
#define LAT_X 8.0f
#define LAT_Y 24.0f
#define LAT_W 1264.0f
#define LAT_H 376.0f
#define LAT_SUELO (LAT_Y + LAT_H * 0.86f) /* y = 0 */
#define HIST_W 128.0f /* columnas del historial a cada lado de la lateral (16 caracteres: «9999 5ABXYZLR») */
#define CEN_X 8.0f
#define CEN_Y 408.0f
#define CEN_W 304.0f
#define CEN_H 304.0f
#define CEN_ESCALA_MAX 8.0f                      /* px por unidad de la cenital */
#define CEN_ESCALA_MIN ((CEN_W - 16.0f) / 170.0f) /* la arena entera (x y z del juego van de −79 a +79) */
#define PAN_X 320.0f
#define PAN_Y 408.0f
#define PAN_COL 476.0f
#define LINEA 12.0f
#define ESCALA_MAX 14.0f /* px por unidad, la del prototipo */

SDL_Color visor2d_color_jugador(int hueco) { return hueco >= 0 && hueco < 4 ? COL_JUG[hueco] : COL_ACOMP; }
SDL_Color visor2d_color_caja(int golpea) { return golpea ? COL_GOLPEA : COL_OCUPADA; }
SDL_Color visor2d_color_fondo(void) { return COL_FONDO; }
SDL_Color visor2d_color_proy(void) { return COL_PROY; }
int visor2d_golpea(const VisorLuchador* l) { return l->g_activo != 0 && l->g_aturd != 0; }

static SDL_FColor fcol(SDL_Color c, float a) {
    SDL_FColor f = {c.r / 255.0f, c.g / 255.0f, c.b / 255.0f, a};
    return f;
}
static void color(SDL_Renderer* R, SDL_Color c, float a) {
    SDL_SetRenderDrawColor(R, c.r, c.g, c.b, (Uint8)(a * 255.0f + 0.5f));
}

/* ------------------------------------------------------------------ primitivas ---- */
#define SEG 32
static float circ_c[SEG + 1], circ_s[SEG + 1];
static int circ_listo;
static void circ_init(void) {
    if (circ_listo) return;
    for (int i = 0; i <= SEG; i++) {
        float a = (float)i * 2.0f * SDL_PI_F / (float)SEG;
        circ_c[i] = SDL_cosf(a), circ_s[i] = SDL_sinf(a);
    }
    circ_listo = 1;
}

/* polígono convexo: relleno en abanico desde c y contorno opaco */
static void poligono(SDL_Renderer* R, float cx, float cy, const SDL_FPoint* p, int n, SDL_Color col, float alfa, int relleno) {
    if (relleno && alfa > 0.0f) {
        SDL_Vertex vx[2 * SEG + 8];
        int idx[3 * (2 * SEG + 8)], ni = 0;
        SDL_FColor fc = fcol(col, alfa);

        vx[0].position.x = cx, vx[0].position.y = cy, vx[0].color = fc, vx[0].tex_coord.x = vx[0].tex_coord.y = 0;
        for (int i = 0; i < n; i++) vx[i + 1].position = p[i], vx[i + 1].color = fc, vx[i + 1].tex_coord = vx[0].tex_coord;
        for (int i = 0; i < n; i++) idx[ni++] = 0, idx[ni++] = 1 + i, idx[ni++] = 1 + (i + 1) % n;
        SDL_RenderGeometry(R, NULL, vx, n + 1, idx, ni);
    }
    {
        SDL_FPoint q[2 * SEG + 8];
        memcpy(q, p, (size_t)n * sizeof *p);
        q[n] = p[0];
        color(R, col, 1.0f);
        SDL_RenderLines(R, q, n + 1);
    }
}

static void disco(SDL_Renderer* R, float cx, float cy, float r, SDL_Color col, float alfa, int relleno) {
    SDL_FPoint p[SEG];
    circ_init();
    if (r < 1.0f) r = 1.0f;
    for (int i = 0; i < SEG; i++) p[i].x = cx + r * circ_c[i], p[i].y = cy + r * circ_s[i];
    poligono(R, cx, cy, p, SEG, col, alfa, relleno);
}

/* cápsula a → b de radio r (píxeles): la envolvente convexa de los dos círculos */
static void capsula(SDL_Renderer* R, float ax, float ay, float bx, float by, float r, SDL_Color col, float alfa, int relleno) {
    float dx = bx - ax, dy = by - ay, l = SDL_sqrtf(dx * dx + dy * dy), nx, ny;
    SDL_FPoint p[SEG + 2];
    int n = 0;

    if (l < 0.5f) {
        disco(R, bx, by, r, col, alfa, relleno);
        return;
    }
    circ_init();
    if (r < 1.0f) r = 1.0f;
    dx /= l, dy /= l, nx = -dy, ny = dx;
    for (int i = -SEG / 4; i <= SEG / 4; i++) { /* media vuelta alrededor de b, hacia delante */
        int k = (i + SEG) % SEG;
        p[n].x = bx + r * (circ_c[k] * dx + circ_s[k] * nx), p[n].y = by + r * (circ_c[k] * dy + circ_s[k] * ny), n++;
    }
    for (int i = SEG / 4; i <= 3 * SEG / 4; i++) { /* y alrededor de a, hacia atrás */
        p[n].x = ax + r * (circ_c[i] * dx + circ_s[i] * nx), p[n].y = ay + r * (circ_c[i] * dy + circ_s[i] * ny), n++;
    }
    poligono(R, (ax + bx) * 0.5f, (ay + by) * 0.5f, p, n, col, alfa, relleno);
}

static void texto(SDL_Renderer* R, float x, float y, SDL_Color c, const char* s) {
    color(R, c, 1.0f);
    SDL_RenderDebugText(R, x, y, s);
}

/* ------------------------------------------------------------------ historial de entrada ---- */
void visor_hist_nota(uint16_t ent, char* buf, size_t n) {
    static const char dir[16] = {'5', '6', '4', '5', '8', '9', '7', '8', '2', '3', '1', '2', '5', '6', '4', '5'};
    size_t k = 0;

    if (n == 0) return;
#define PON(ch) \
    do {        \
        if (k + 1 < n) buf[k++] = (ch); \
    } while (0)
    PON(dir[ent & 0xF]); /* 1 adelante, 2 atrás, 4 arriba, 8 abajo (opuestas a la vez = neutro en ese eje) */
    if (ent & 0x20) PON('A');
    if (ent & 0x10) PON('B');
    if (ent & 0x2000) PON('X');
    if (ent & 0x200) PON('Y');
    if (ent & 0x4000) PON('Z');
    /* RKO (25/10/26 08:59) — T7.12: las esquivas, ya identificadas con las partidas del usuario (botones crudos del mando frente a `ent` en
     * los mismos frames, tres partidas, cientos de frames sin excepción): L del mando = bit 0x800, R = bit 0x1000. Antes, «e1»/«e2». */
    if (ent & 0x800) PON('L');
    if (ent & 0x1000) PON('R');
#undef PON
    buf[k] = 0;
}

void visor_hist_paso(VisorHist h[VISOR_NSLOT], const VisorFrame* f) {
    int visto[VISOR_NSLOT] = {0};

    for (int i = 0; i < f->n; i++) {
        const VisorLuchador* l = &f->l[i];
        VisorHist* x;
        uint16_t e;

        if (l->hueco < 0 || l->hueco >= VISOR_NSLOT) continue;
        x = &h[l->hueco];
        visto[l->hueco] = 1;
        e = (uint16_t)(l->ent & VISOR_HIST_MASCARA);
        if (x->chr != l->chr || x->pj != l->pj) memset(x, 0, sizeof *x), x->chr = l->chr, x->pj = l->pj;
        if (x->n > 0 && x->e[0].ent == e) {
            if (x->e[0].frames < 0xFFFFFFFFu) x->e[0].frames++;
            continue;
        }
        memmove(&x->e[1], &x->e[0], (size_t)(VISOR_HIST_N - 1) * sizeof x->e[0]);
        x->e[0].ent = e, x->e[0].frames = 1;
        if (x->n < VISOR_HIST_N) x->n++;
    }
    for (int k = 0; k < VISOR_NSLOT; k++)
        if (!visto[k]) memset(&h[k], 0, sizeof h[k]);
}

/* ------------------------------------------------------------------ cámara y proyección ---- */
static const VisorLuchador* luchador_hueco(const VisorFrame* f, int hueco) {
    for (int i = 0; i < f->n; i++)
        if (f->l[i].hueco == hueco) return &f->l[i];
    return NULL;
}

/* el eje, el punto medio y la escala que pide este frame */
static void camara_objetivo(const VisorFrame* f, const VisorCamara* ant, VisorCamara* c) {
    const VisorLuchador *a = luchador_hueco(f, 0), *b = luchador_hueco(f, 1);
    float dist = 0.0f, ymax = 20.0f, e1, e2;

    if (!a && f->n > 0) a = &f->l[0];
    if (!b && f->n > 1) b = &f->l[1] != a ? &f->l[1] : NULL;
    c->lista = 1;
    c->ax = ant && ant->lista ? ant->ax : 1.0f, c->az = ant && ant->lista ? ant->az : 0.0f;
    c->mx = c->mz = 0.0f;
    if (a && b) {
        float dx = b->x - a->x, dz = b->z - a->z;
        dist = SDL_sqrtf(dx * dx + dz * dz);
        if (dist > 0.01f) { /* encima uno de otro: el eje de antes */
            float nx = dx / dist, nz = dz / dist;
            /* RKO (25/10/26 08:47) — T7.12: el eje no se da la vuelta cuando los luchadores se cruzan. Antes era siempre P1→P2 (P1 a la
             * izquierda) y, tras un cruce (el teletransporte de Itachi, las técnicas finales), el juego deja a P1 a la DERECHA de
             * la pantalla —la cámara no gira— pero el visor lo seguía pintando a la izquierda: al usuario le parecía que el control
             * cambiaba de lado. Ahora el sentido sigue al del frame anterior (producto escalar ≥ 0), como la cámara del juego;
             * solo al empezar (sin cámara anterior) P1 va a la izquierda. */
            if (ant && ant->lista && nx * ant->ax + nz * ant->az < 0.0f) nx = -nx, nz = -nz;
            c->ax = nx, c->az = nz;
        }
        c->mx = (a->x + b->x) * 0.5f, c->mz = (a->z + b->z) * 0.5f;
    } else if (a) {
        c->mx = a->x, c->mz = a->z;
    }
    for (int i = 0; i < f->n; i++) { /* lo más alto: luchadores, esferas y cajas */
        const VisorLuchador* l = &f->l[i];
        if (l->y + 16.0f > ymax) ymax = l->y + 16.0f;
        for (int k = 0; k < l->n_esferas; k++) {
            float t = l->esferas[k].c0[1] + SDL_fabsf(l->esferas[k].radio);
            if (t > ymax) ymax = t;
        }
        for (int k = 0; k < l->n_cajas; k++) {
            float t = l->cajas[k].p1[1] + SDL_fabsf(l->cajas[k].radio);
            if (t > ymax) ymax = t;
        }
    }
    e1 = (LAT_W - 2.0f * HIST_W - 40.0f) / (dist + 24.0f);
    e2 = (LAT_SUELO - LAT_Y - 24.0f) / ymax;
    c->escala = e1 < e2 ? e1 : e2;
    if (c->escala > ESCALA_MAX) c->escala = ESCALA_MAX;
    if (c->escala < 1.0f) c->escala = 1.0f;
    /* cenital: también sigue a los dos (la arena entera no cabe con detalle: ±79 en 304 px son 1,7 px/u) */
    c->escala_c = (CEN_W - 48.0f) / (dist + 28.0f);
    if (c->escala_c > CEN_ESCALA_MAX) c->escala_c = CEN_ESCALA_MAX;
    if (c->escala_c < CEN_ESCALA_MIN) c->escala_c = CEN_ESCALA_MIN;
}

static void camara_actual(const VisorVista* v, VisorCamara* c) {
    if (v->cam && v->cam->lista) *c = *v->cam;
    else camara_objetivo(v->f, NULL, c);
}

static void proyectar(const VisorCamara* c, int cenital, const float* p, float* X, float* Y) {
    if (cenital) {
        *X = CEN_X + CEN_W * 0.5f + (p[0] - c->mx) * c->escala_c;
        *Y = CEN_Y + CEN_H * 0.5f - (p[2] - c->mz) * c->escala_c;
    } else {
        float u = (p[0] - c->mx) * c->ax + (p[2] - c->mz) * c->az;
        *X = LAT_X + LAT_W * 0.5f + u * c->escala;
        *Y = LAT_SUELO - p[1] * c->escala;
    }
}

void visor2d_proyectar(const VisorVista* v, int cenital, const float p[3], float* X, float* Y) {
    VisorCamara c;
    camara_actual(v, &c);
    proyectar(&c, cenital, p, X, Y);
}

static float escala_de(const VisorCamara* c, int cenital) { return cenital ? c->escala_c : c->escala; }

/* ------------------------------------------------------------------ vistas ---- */
static void marco(SDL_Renderer* R, float x, float y, float w, float h, const char* titulo) {
    SDL_FRect r = {x, y, w, h};
    SDL_SetRenderDrawColor(R, 70, 70, 82, 255);
    SDL_RenderRect(R, &r);
    if (titulo) texto(R, x + 6, y + 5, COL_TENUE, titulo);
}

/* RKO (13/11/26 19:12) — T7.23 (A): las cajas de los proyectiles (visor_data.h, VisorProy): las que golpean a personajes (la 0 y desde la 2), rojas
 * si el proyectil puede golpear este frame y del color de su dueño si no; la 1 (choque entre proyectiles), solo el contorno, del
 * color del dueño; una cruz pequeña en su posición (+0x100). */
static void dibujar_proyectiles(SDL_Renderer* R, const VisorVista* v, const VisorCamara* c, int cenital) {
    float sc = escala_de(c, cenital);

    for (int i = 0; i < v->x->n_proy; i++) {
        const VisorProy* p = &v->x->proy[i];
        SDL_Color dueno = visor2d_color_jugador(p->dueno_hueco), col;
        float X, Y;

        for (int k = 0; k < p->n_cajas; k++) {
            const VisorProyCaja* b = &p->cajas[k];
            float x0, y0, x1, y1, r = SDL_fabsf(b->radio) * sc;
            int roja = p->golpea && !b->choque;
            col = roja ? COL_PROY : dueno;
            proyectar(c, cenital, b->p0, &x0, &y0);
            proyectar(c, cenital, b->p1, &x1, &y1);
            capsula(R, x1, y1, x0, y0, r, col, b->choque ? 0.0f : roja ? A_GOLPEA : A_OCUPADA, !b->choque);
        }
        proyectar(c, cenital, p->pos, &X, &Y);
        color(R, p->golpea ? COL_PROY : dueno, 1.0f);
        SDL_RenderLine(R, X - 3, Y - 3, X + 3, Y + 3);
        SDL_RenderLine(R, X - 3, Y + 3, X + 3, Y - 3);
    }
}

/* RKO (13/11/26 19:26) — T7.23 (B): el rango de agarre (visor_data.h, VisorAgarre), como en el visor sobre la imagen (visor_sobre.cpp,
 * dibujar_agarres): un sector de ±20° y radio = el rango, con vértice en el hueso 6 del luchador, a ras de suelo (los aéreos, a la
 * altura del hueso); verde si su agarre conectaría pidiéndolo ahora, ámbar si no; solo el contorno si el propio luchador no puede
 * agarrar; los huesos 6 y 3 del rival (lo que mide el juego) y, en la cenital, la distancia y el rango. En la vista lateral el sector
 * se ve de canto (una raya a la altura del suelo). */
static void dibujar_agarres(SDL_Renderer* R, const VisorVista* v, const VisorCamara* c, int cenital) {
    for (int i = 0; i < v->x->n_agarre; i++) {
        const VisorAgarre* g = &v->x->agarre[i];
        const VisorLuchador* l = luchador_hueco(v->f, g->hueco);
        int aereo = g->elegida >= 0 && g->elegida < g->n_entradas && (g->e[g->elegida].flags & 0x100);
        float rg = g->elegida >= 0 ? g->rango : g->rango_suelo, y, th, abre, X0, Y0;
        int tenue = g->motivo == VISOR_AG_NO_PUEDE || g->motivo == VISOR_AG_SIN_ENTRADA || g->motivo == VISOR_AG_SIN_RIVAL;
        SDL_Color col = g->conecta == 1 ? COL_AGARRE_CONECTA : COL_AGARRE_RANGO;
        SDL_FPoint pt[12];
        int n = 0;

        if (!l || g->agarrando || g->agarrado || !(rg > 0.0f)) continue;
        y = aereo ? g->centro[1] : g->suelo;
        th = (float)g->orient * (2.0f * SDL_PI_F / 65536.0f), abre = (float)VISOR_AGARRE_ANG * (2.0f * SDL_PI_F / 65536.0f);
        {
            float p[3] = {g->centro[0], y, g->centro[2]};
            proyectar(c, cenital, p, &X0, &Y0);
        }
        for (int k = 0; k <= 10; k++) {
            float a = th - abre + 2.0f * abre * (float)k / 10.0f;
            float p[3] = {g->centro[0] - rg * SDL_sinf(a), y, g->centro[2] + rg * SDL_cosf(a)};
            proyectar(c, cenital, p, &pt[n].x, &pt[n].y);
            n++;
        }
        pt[n].x = X0, pt[n].y = Y0, n++;
        poligono(R, X0, Y0, pt, n, col, tenue ? 0.0f : 0.25f, !tenue);
        if (tenue || g->rival_hueco < 0) continue;
        {
            float p6[3] = {g->rival_p6[0], y, g->rival_p6[2]}, p3[3] = {g->rival_p3[0], y, g->rival_p3[2]}, X, Y;
            char s[48];
            proyectar(c, cenital, p6, &X, &Y);
            disco(R, X, Y, 2.0f, col, 1.0f, 1);
            proyectar(c, cenital, p3, &X, &Y);
            disco(R, X, Y, 2.0f, col, 1.0f, 1);
            if (cenital) {
                snprintf(s, sizeof s, "%s%.1f/%.1f", g->conecta == 1 ? "AGARRA " : "", g->dist, rg); /* corto: la cenital es estrecha */
                texto(R, pt[5].x + 3, pt[5].y - 4, col, s);
            }
        }
    }
}

static void dibujar_luchadores(SDL_Renderer* R, const VisorVista* v, const VisorCamara* c, int cenital) {
    const VisorFrame* f = v->f;
    float sc = escala_de(c, cenital);

    if (v->capas & VISOR_CAPA_CAJAS) {
        for (int i = 0; i < f->n; i++) { /* primero las esferas de todos, encima las cajas */
            const VisorLuchador* l = &f->l[i];
            SDL_Color col = visor2d_color_jugador(l->hueco);
            for (int k = 0; k < l->n_esferas; k++) {
                const VisorEsfera* e = &l->esferas[k];
                float x0, y0, x1, y1, r = SDL_fabsf(e->radio) * sc;
                proyectar(c, cenital, e->c0, &x0, &y0);
                if (e->capsula) {
                    proyectar(c, cenital, e->c1, &x1, &y1);
                    capsula(R, x0, y0, x1, y1, r, col, A_ESFERA, 1);
                } else {
                    disco(R, x0, y0, r, col, A_ESFERA, 1);
                }
            }
        }
        for (int i = 0; i < f->n; i++) {
            const VisorLuchador* l = &f->l[i];
            int g = visor2d_golpea(l);
            for (int k = 0; k < l->n_cajas; k++) {
                const VisorCaja* b = &l->cajas[k];
                float x0, y0, x1, y1;
                int distancia = b->radio < 0.0f;
                proyectar(c, cenital, b->p0, &x0, &y0);
                proyectar(c, cenital, b->p1, &x1, &y1);
                capsula(R, x0, y0, x1, y1, SDL_fabsf(b->radio) * sc, visor2d_color_caja(g && !distancia),
                        distancia ? 0.0f : g ? A_GOLPEA : A_OCUPADA, !distancia);
                disco(R, x1, y1, 1.5f, visor2d_color_caja(g && !distancia), 1.0f, 1); /* la posición actual */
            }
        }
    }
    if ((v->capas & VISOR_CAPA_CAJAS) && (v->capas & VISOR_CAPA_PROY) && v->x) dibujar_proyectiles(R, v, c, cenital);
    if ((v->capas & VISOR_CAPA_CAJAS) && (v->capas & VISOR_CAPA_AGARRE) && v->x) dibujar_agarres(R, v, c, cenital); /* T7.23 (B) */
    for (int i = 0; i < f->n; i++) { /* la marca de cada luchador */
        const VisorLuchador* l = &f->l[i];
        float p[3] = {l->x, l->y, l->z}, X, Y;
        char s[32];
        proyectar(c, cenital, p, &X, &Y);
        SDL_SetRenderDrawColor(R, 255, 255, 255, 255);
        SDL_RenderLine(R, X - 4, Y, X + 4, Y);
        SDL_RenderLine(R, X, Y - 4, X, Y + 4);
        snprintf(s, sizeof s, cenital ? "P%d" : "P%d %s", l->hueco + 1, l->nombre);
        texto(R, X + 6, Y + 4, visor2d_color_jugador(l->hueco), s);
    }
}

static void vista_lateral(SDL_Renderer* R, const VisorVista* v, const VisorCamara* c) {
    SDL_Rect clip = {(int)LAT_X, (int)LAT_Y, (int)LAT_W, (int)LAT_H};
    char t[96];

    SDL_SetRenderClipRect(R, &clip);
    SDL_SetRenderDrawColor(R, 110, 110, 120, 255); /* suelo (y = 0) */
    SDL_RenderLine(R, LAT_X, LAT_SUELO, LAT_X + LAT_W, LAT_SUELO);
    for (int k = -20; k <= 20; k++) { /* marcas cada 10 unidades sobre el eje */
        float X = LAT_X + LAT_W * 0.5f + (float)(k * 10) * c->escala;
        SDL_RenderLine(R, X, LAT_SUELO, X, LAT_SUELO + (k % 5 ? 3.0f : 6.0f));
    }
    dibujar_luchadores(R, v, c, 0);
    SDL_SetRenderClipRect(R, NULL);
    snprintf(t, sizeof t, "lateral: como la camara (no gira al cruzarse) / altura (%.1f px/u)", (double)c->escala);
    marco(R, LAT_X, LAT_Y, LAT_W, LAT_H, NULL);
    texto(R, LAT_X + LAT_W * 0.5f - (float)strlen(t) * 4.0f, LAT_Y + 5, COL_TENUE, t);
}

static void vista_cenital(SDL_Renderer* R, const VisorVista* v, const VisorCamara* c) {
    SDL_Rect clip = {(int)CEN_X, (int)CEN_Y, (int)CEN_W, (int)CEN_H};
    float a[3] = {-79.0f, 0, -79.0f}, b[3] = {79.0f, 0, 79.0f}, x0, y0, x1, y1;

    SDL_SetRenderClipRect(R, &clip);
    proyectar(c, 1, a, &x0, &y0);
    proyectar(c, 1, b, &x1, &y1);
    {
        SDL_FRect ar = {x0 < x1 ? x0 : x1, y0 < y1 ? y0 : y1, SDL_fabsf(x1 - x0), SDL_fabsf(y1 - y0)};
        SDL_SetRenderDrawColor(R, 60, 60, 72, 255);
        SDL_RenderRect(R, &ar);
    }
    { /* el eje de la vista lateral */
        float p[3] = {c->mx - c->ax * 200.0f, 0, c->mz - c->az * 200.0f}, q[3] = {c->mx + c->ax * 200.0f, 0, c->mz + c->az * 200.0f};
        proyectar(c, 1, p, &x0, &y0);
        proyectar(c, 1, q, &x1, &y1);
        SDL_SetRenderDrawColor(R, 55, 55, 66, 255);
        SDL_RenderLine(R, x0, y0, x1, y1);
    }
    dibujar_luchadores(R, v, c, 1);
    SDL_SetRenderClipRect(R, NULL);
    {
        char t[64];
        snprintf(t, sizeof t, "cenital: x / z (%.1f px/u)", (double)c->escala_c);
        marco(R, CEN_X, CEN_Y, CEN_W, CEN_H, t);
    }
}

/* ------------------------------------------------------------------ panel ---- */
static void tiempo(char* s, size_t n, int32_t t) { /* 1/256 de frame → frames; -1 = sin temporizador */
    if (t == -1) snprintf(s, n, "-");
    else if ((t & 0xFF) == 0) snprintf(s, n, "%d", t / 256);
    else snprintf(s, n, "%.2f", (double)t / 256.0);
}
static void num(char* s, size_t n, int32_t v) {
    if (v == VISOR_FD_NADA) snprintf(s, n, "-");
    else snprintf(s, n, "%d", v);
}

/* RKO (11/11/26 19:53) — T7.21a (C): fuera de visor2d_panel (misma cuenta), para gfx/visor_paneles.cpp */
int visor2d_chakra_pct(const VisorLuchador* l) { return (int)((int64_t)l->chakra * 100 / 0x3C00); }

int visor2d_panel(const VisorVista* v, int i, char L[][128], int max) {
    const VisorLuchador* l;
    char a[16], b[16], c[16], d[16];
    int n = 0;

    if (!v->f || i < 0 || i >= v->f->n) return 0;
    l = &v->f->l[i];
#define LIN(...) \
    do {         \
        if (n < max) snprintf(L[n++], 128, __VA_ARGS__); \
    } while (0)
    if (l->cpu) LIN("P%d %s (pj %d)  CPU 0x%x", l->hueco + 1, l->nombre, l->pj, (unsigned)l->cpu);
    else LIN("P%d %s (pj %d)  jugador", l->hueco + 1, l->nombre, l->pj);
    LIN("vida %d/%d  guardia %d/%d  chakra %d%%", l->vida, l->vmax, l->guardia, l->gmax, visor2d_chakra_pct(l));
    tiempo(a, sizeof a, l->fa);
    LIN("accion %d (pedida %d)  frame %s  vel %.2f", l->curso, l->pedida, a, (double)l->vel / 256.0);
    LIN("libre %s  hitstun %d  blockstun %d", l->libre ? "si" : "no", l->hitstun, l->blockstun);
    tiempo(a, sizeof a, l->g_espera);
    tiempo(b, sizeof b, l->g_dur);
    /* RKO (25/10/26 08:18) — T7.12: en reposo g_espera y g_dur valen 0, no −1: la rama «caja: -» no salía nunca (revisión de T7.11) */
    if (l->n_cajas || l->g_activo || l->g_espera > 0 || l->g_dur > 0)
        LIN("caja: espera %s  dur %s  %s", a, b, visor2d_golpea(l) ? "GOLPEA" : l->g_activo ? "activa (aturd 0)" : "ocupada");
    else
        LIN("caja: -");
    LIN("      dano %d  aturd %d  guardia %d  (%d cajas)", l->g_dano, l->g_aturd, l->g_guardia, l->n_cajas);
    if (v->fd) {
        const VisorFdMov* m = visor_fd_ultimo(v->fd, l->hueco);
        if (m && m->valido) {
            num(a, sizeof a, m->arranque);
            num(b, sizeof b, m->activos);
            num(c, sizeof c, m->recuperacion);
            LIN("ultimo %s (%d)%s", m->nota[0] ? m->nota : "?", m->accion, m->en_curso ? "  en curso" : "");
            LIN("  arranque %s  activos %s  recup %s", a, b, c);
            if (m->ventaja == VISOR_FD_NADA) snprintf(d, sizeof d, "-");
            else snprintf(d, sizeof d, "%+d", m->ventaja);
            num(a, sizeof a, m->dano);
            LIN("  ventaja %s%s  dano %s", d, m->golpeo ? " (golpe)" : m->bloqueado ? " (bloqueo)" : "", a);
        } else {
            LIN("ultimo: -");
        }
    }
    LIN("x %.1f  y %.1f  z %.1f  esferas %d (%d off)", (double)l->x, (double)l->y, (double)l->z, l->n_esferas,
        l->esferas_off);
#undef LIN
    return n;
}

static void panel(SDL_Renderer* R, const VisorVista* v) {
    char L[16][128];
    const VisorFrame* f = v->f;
    float y2 = PAN_Y;

    for (int i = 0; i < f->n && i < 2; i++) { /* los dos primeros, a dos columnas */
        int n = visor2d_panel(v, i, L, 16);
        float x = PAN_X + (float)i * PAN_COL, y = PAN_Y;
        for (int k = 0; k < n; k++, y += LINEA) texto(R, x, y, k ? COL_TEXTO : visor2d_color_jugador(f->l[i].hueco), L[k]);
        if (y > y2) y2 = y;
    }
    y2 += 4.0f;
    for (int i = 2; i < f->n && y2 < VISOR_H - LINEA; i++, y2 += LINEA) { /* los demás (acompañantes), una línea */
        const VisorLuchador* l = &f->l[i];
        char s[128];
        snprintf(s, sizeof s, "P%d %s  accion %d  vida %d/%d  cajas %d%s  esferas %d", l->hueco + 1, l->nombre, l->curso,
                 l->vida, l->vmax, l->n_cajas, visor2d_golpea(l) ? " GOLPEA" : "", l->n_esferas);
        texto(R, PAN_X, y2, visor2d_color_jugador(l->hueco), s);
    }
}

static void historial(SDL_Renderer* R, const VisorVista* v) {
    for (int lado = 0; lado < 2; lado++) {
        const VisorHist* h = &v->hist[lado];
        float x = lado ? LAT_X + LAT_W - HIST_W : LAT_X, y = LAT_Y + 20.0f;
        SDL_FRect fondo = {x + 1, LAT_Y + 1, HIST_W - 2, LAT_H - 2};
        int max = (int)((LAT_H - 26.0f) / LINEA);

        SDL_SetRenderDrawColor(R, 0, 0, 0, 150);
        SDL_RenderFillRect(R, &fondo);
        texto(R, x + 6, LAT_Y + 5, visor2d_color_jugador(lado), lado ? "P2 entrada" : "P1 entrada");
        for (int k = 0; k < h->n && k < max; k++, y += LINEA) {
            char nota[24], s[40];
            visor_hist_nota(h->e[k].ent, nota, sizeof nota);
            if (h->e[k].frames > 999) snprintf(s, sizeof s, "999+ %s", nota);
            else snprintf(s, sizeof s, "%4u %s", (unsigned)h->e[k].frames, nota);
            texto(R, x + 4, y, k ? COL_TEXTO : COL_JUG[lado], s);
        }
    }
}

void visor2d_pintar(SDL_Renderer* R, const VisorVista* v) {
    VisorCamara c;
    char t[200];
    static const VisorFrame vacio;
    VisorVista w = *v;

    if (!w.f) w.f = &vacio;
    if (w.cam) {
        VisorCamara obj;
        camara_objetivo(w.f, w.cam, &obj);
        if (!w.cam->lista) {
            *w.cam = obj;
        } else { /* suavizado: se aleja rápido (que no se salga nadie) y se acerca despacio */
            float k = obj.escala < w.cam->escala ? 0.5f : 0.08f;
            w.cam->escala += (obj.escala - w.cam->escala) * k;
            k = obj.escala_c < w.cam->escala_c ? 0.5f : 0.08f;
            w.cam->escala_c += (obj.escala_c - w.cam->escala_c) * k;
            w.cam->ax = obj.ax, w.cam->az = obj.az, w.cam->mx = obj.mx, w.cam->mz = obj.mz;
        }
        c = *w.cam;
    } else {
        camara_objetivo(w.f, NULL, &c);
    }
    SDL_SetRenderDrawBlendMode(R, SDL_BLENDMODE_BLEND);
    SDL_SetRenderDrawColor(R, COL_FONDO.r, COL_FONDO.g, COL_FONDO.b, 255);
    SDL_RenderClear(R);
    vista_lateral(R, &w, &c);
    vista_cenital(R, &w, &c);
    if ((w.capas & VISOR_CAPA_HISTORIAL) && w.hist) historial(R, &w);
    if (w.capas & VISOR_CAPA_PANEL) panel(R, &w);
    snprintf(t, sizeof t, "frame %u  escena %d  luchadores %d   capas [F3 cajas %s] [F4 panel %s] [F5 entrada %s]%s%s",
             (unsigned)w.f->frame, w.f->escena, w.f->n, w.capas & VISOR_CAPA_CAJAS ? "si" : "no",
             w.capas & VISOR_CAPA_PANEL ? "si" : "no", w.capas & VISOR_CAPA_HISTORIAL ? "si" : "no", w.rotulo ? "   " : "",
             w.rotulo ? w.rotulo : "");
    texto(R, 8, 8, COL_TEXTO, t);
    if (w.f->n == 0) texto(R, LAT_X + LAT_W * 0.5f - 120.0f, LAT_Y + LAT_H * 0.4f, COL_TENUE, "sin combate (escenas 6 y 7)");
    if (w.pausado) {
        SDL_FRect r = {VISOR_W - 150.0f, 2.0f, 142.0f, 18.0f};
        SDL_SetRenderDrawColor(R, 200, 40, 40, 255);
        SDL_RenderFillRect(R, &r);
        texto(R, VISOR_W - 138.0f, 7.0f, COL_TEXTO, "PAUSA F1  F2 +1");
    }
}

/* ------------------------------------------------------------------ captura (renderizador por software) ---- */
static SDL_Surface* cap_sup;
static SDL_Renderer* cap_R;

int visor2d_capturar(const VisorVista* v, const char* ruta) {
    if (!cap_R) {
        cap_sup = SDL_CreateSurface(VISOR_W, VISOR_H, SDL_PIXELFORMAT_RGBA32);
        cap_R = cap_sup ? SDL_CreateSoftwareRenderer(cap_sup) : NULL;
        if (!cap_R) {
            fprintf(stderr, "scon4: visor: no se puede crear el renderizador de capturas: %s\n", SDL_GetError());
            return -1;
        }
    }
    visor2d_pintar(cap_R, v);
    SDL_RenderPresent(cap_R);
    if (!SDL_SavePNG(cap_sup, ruta)) {
        fprintf(stderr, "scon4: visor: no se puede escribir %s: %s\n", ruta, SDL_GetError());
        return -1;
    }
    return 0;
}

/* ------------------------------------------------------------------ la ventana y el enganche ---- */
#define PERIODO_NS 16683333ULL /* 1001/60000 s, como entrada_sdl.c; la fracción (1/3 ns por frame) va aparte */

typedef struct Tecla {
    uint32_t frame;
    SDL_Keycode k;
} Tecla;

static struct {
    VisorOpciones o;
    SDL_Window* win;
    SDL_Renderer* R;
    VisorFrame f;
    VisorExtra x; /* RKO (13/11/26 19:12) — T7.23 (A): la extensión del mismo instante (solo si alguna capa nueva está encendida) */
    VisorFd* fd;
    VisorHist hist[VISOR_NSLOT];
    VisorCamara cam;
    unsigned capas;
    int ritmo, anclado;
    uint64_t ancla, nfr, ult_pintado;
    int pausa, avanzar;      /* pausa propia (sin «vivo») */
    int paso;                /* el frame siguiente es un avance: se pinta aunque vaya deprisa */
    int vivo_frame;          /* entrada_sdl ha llevado el frame anterior (pausa y teclas suyas) */
    int hay_frame;
    const char* dir;         /* SCON4_VISOR_CAPTURAS */
    const char* frames;      /* SCON4_VISOR_FRAMES */
    const char* prefijo;     /* SCON4_VISOR_PREFIJO */
    unsigned ncap;
    Tecla teclas[64];        /* SCON4_VISOR_TECLAS (pruebas): teclas que se pulsan solas en un frame */
    int nteclas, iteclas;
    unsigned npausas, navances;
} V;

/* ¿está fr en «A,B,C-D,E-F/S»? */
static int en_lista(const char* s, uint32_t fr) {
    while (s && *s) {
        char* e;
        unsigned long a = strtoul(s, &e, 10), b = a, paso = 1;
        if (e == s) return 0;
        if (*e == '-') b = strtoul(e + 1, &e, 10);
        if (*e == '/') paso = strtoul(e + 1, &e, 10);
        if (paso == 0) paso = 1;
        if (fr >= a && fr <= b && (fr - a) % paso == 0) return 1;
        if (*e != ',') return 0;
        s = e + 1;
    }
    return 0;
}

static VisorVista vista(void) {
    VisorVista w;
    memset(&w, 0, sizeof w);
    w.f = V.hay_frame ? &V.f : NULL;
    w.fd = V.fd;
    w.hist = V.hist;
    w.capas = V.capas;
    w.pausado = V.pausa || (V.o.vivo && entrada_sdl_pausado());
    w.cam = &V.cam;
    w.x = V.o.leer_extra ? &V.x : NULL; /* T7.23 (A) */
    return w;
}

static void pintar(void) {
    VisorVista w = vista();
    if (!V.R) return;
    visor2d_pintar(V.R, &w);
    SDL_RenderPresent(V.R);
    V.ult_pintado = SDL_GetTicksNS();
}

static void cerrar_ventana(const char* por) {
    if (!V.win) return;
    SDL_DestroyRenderer(V.R);
    SDL_DestroyWindow(V.win);
    V.R = NULL, V.win = NULL, V.pausa = 0, V.avanzar = 0;
    fprintf(stderr, "scon4: visor cerrado (%s); el juego sigue\n", por);
}

/* F7 / atajo «volcado»: la vista de ahora a PNG */
static void volcado(void) {
    char ruta[1200];
    VisorVista w = vista();
    VisorCamara c = V.cam;
    w.cam = &c; /* sin mover la cámara de la ventana */
    snprintf(ruta, sizeof ruta, "%s/scon4-visor-%06u.png", V.dir ? V.dir : ".", (unsigned)V.f.frame);
    if (visor2d_capturar(&w, ruta) == 0) fprintf(stderr, "scon4: visor: volcado en %s\n", ruta);
}

static void cambiar_capa(unsigned c) {
    V.capas ^= c;
}

/* propias = 1: el visor atiende F1/F2/F3/F4/F5/F7 (sin «vivo»); 0: esas teclas las lee entrada_sdl de mandos.ini y llegan por
 * los atajos (cb_atajos). Esc y cerrar la ventana, siempre. */
static void eventos(int propias) {
    SDL_Event e;

    while (V.iteclas < V.nteclas && V.teclas[V.iteclas].frame <= V.f.frame) { /* pruebas: una tecla por llamada */
        if (V.teclas[V.iteclas].frame == V.f.frame) {
            SDL_Event k;
            memset(&k, 0, sizeof k);
            k.type = SDL_EVENT_KEY_DOWN;
            k.key.key = V.teclas[V.iteclas].k;
            k.key.down = true;
            k.key.windowID = V.win ? SDL_GetWindowID(V.win) : 0;
            SDL_PushEvent(&k);
            V.iteclas++;
            break;
        }
        V.iteclas++; /* frame pasado: se descarta */
    }
    while (SDL_PollEvent(&e)) {
        if (!V.win) continue; /* cerrada: solo se vacía la cola */
        switch (e.type) {
        case SDL_EVENT_QUIT:
        case SDL_EVENT_WINDOW_CLOSE_REQUESTED:
            cerrar_ventana("ventana cerrada");
            break;
        case SDL_EVENT_KEY_DOWN:
            if (e.key.repeat) break;
            if (e.key.key == SDLK_ESCAPE) {
                cerrar_ventana("Esc");
                break;
            }
            if (!propias) break;
            switch (e.key.key) {
            case SDLK_F1:
                V.pausa = !V.pausa;
                if (V.pausa) V.npausas++;
                fprintf(stderr, V.pausa ? "scon4: visor: pausa en el frame %u (F1 sigue, F2 un frame)\n" : "scon4: visor: sigue\n",
                        (unsigned)V.f.frame);
                break;
            case SDLK_F2:
                if (V.pausa) V.avanzar = 1, V.navances++;
                break;
            case SDLK_F3: cambiar_capa(VISOR_CAPA_CAJAS); break;
            case SDLK_F4: cambiar_capa(VISOR_CAPA_PANEL); break;
            case SDLK_F5: cambiar_capa(VISOR_CAPA_HISTORIAL); break;
            case SDLK_F7: volcado(); break;
            default: break;
            }
            break;
        default:
            break;
        }
    }
}

static void esperar_ritmo(void) {
    uint64_t t = SDL_GetTicksNS(), lim;
    if (!V.anclado) {
        V.anclado = 1, V.ancla = t, V.nfr = 0;
        return;
    }
    V.nfr++;
    lim = V.ancla + V.nfr * PERIODO_NS + V.nfr / 3;
    if (t < lim) SDL_DelayPrecise(lim - t);
    else if (t - lim > 2 * PERIODO_NS) V.ancla = t, V.nfr = 0; /* carga larga: reanclar, no recuperar a ráfagas */
}

static void capturar_lote(void) {
    char ruta[1200];
    VisorVista w = vista();
    VisorCamara c = V.cam;
    w.cam = &c;
    w.pausado = 0;
    snprintf(ruta, sizeof ruta, "%s/%s_%06u.png", V.dir, V.prefijo, (unsigned)V.f.frame);
    if (visor2d_capturar(&w, ruta) == 0) V.ncap++;
}

static void frame_host(void* p) {
    int propias;
    (void)p;

    V.o.leer(&V.f);
    V.hay_frame = 1;
    if (V.o.leer_extra) { /* T7.23 (A): solo lo que se pinta */
        unsigned que = (V.capas & VISOR_CAPA_PROY ? VISOR_EXTRA_PROY : 0u) | (V.capas & VISOR_CAPA_AGARRE ? VISOR_EXTRA_AGARRE : 0u);
        if (que) V.o.leer_extra(&V.x, &V.f, que);
        else V.x.n_proy = 0, V.x.n_agarre = 0;
    }
    visor_fd_paso(V.fd, &V.f);
    visor_hist_paso(V.hist, &V.f);
    if (V.dir && V.frames && en_lista(V.frames, V.f.frame)) {
        if (!V.win) { /* sin ventana: la cámara la mueve la captura de cada frame pedido */
            VisorVista w = vista();
            char ruta[1200];
            snprintf(ruta, sizeof ruta, "%s/%s_%06u.png", V.dir, V.prefijo, (unsigned)V.f.frame);
            w.pausado = 0;
            w.cam = NULL; /* sin historia de cámara: el encuadre del propio frame */
            if (visor2d_capturar(&w, ruta) == 0) V.ncap++;
        } else {
            capturar_lote();
        }
    }
    if (!V.win) {
        if (SDL_WasInit(SDL_INIT_VIDEO)) eventos(0); /* cerrada: vaciar la cola (entrada_sdl no la vacía con vídeo) */
        return;
    }
    propias = !V.vivo_frame;
    V.vivo_frame = 0;
    if (V.ritmo && !V.o.vivo) esperar_ritmo();
    eventos(propias);
    /* a 59,94 Hz se pinta cada frame; más deprisa (guion sin ritmo), como mucho a ~120 Hz: pintar cuesta ~3 ms con el
     * renderizador por software y la ventana no lo necesita (las capturas por lotes van aparte, en todos sus frames) */
    if (V.pausa || V.paso || SDL_GetTicksNS() - V.ult_pintado >= PERIODO_NS / 2) pintar();
    V.paso = 0;
    if (V.pausa) {
        while (V.win && V.pausa && !V.avanzar) {
            SDL_DelayPrecise(5000000);
            eventos(1);
            if (V.win && SDL_GetTicksNS() - V.ult_pintado > PERIODO_NS) pintar();
        }
        V.anclado = 0; /* tras la pausa, el ritmo vuelve a anclarse */
    }
    V.paso = V.avanzar; /* el frame que avanza se pinta siempre */
    V.avanzar = 0;
}

void visor2d_frame(void) {
    if (!V.o.leer) return;
    gos_host_call(frame_host, NULL);
}

/* ------------------------------------------------------------------ con «vivo»: los avisos de entrada_sdl ---- */
static void cb_atajos(uint32_t flancos, int en_pausa) {
    V.vivo_frame = 1;
    if (!V.win) return;
    if (flancos & (1u << A_VISOR)) cambiar_capa(VISOR_CAPA_CAJAS);
    if (flancos & (1u << A_DATOS)) cambiar_capa(VISOR_CAPA_PANEL);
    if (flancos & (1u << A_ENTRADA)) cambiar_capa(VISOR_CAPA_HISTORIAL);
    if (flancos & (1u << A_VOLCADO)) volcado();
    if (en_pausa && (flancos & ((1u << A_VISOR) | (1u << A_DATOS) | (1u << A_ENTRADA)))) pintar();
}

static void cb_pausa(uint32_t frame) {
    (void)frame;
    if (!V.win) return;
    eventos(0);
    if (V.win && SDL_GetTicksNS() - V.ult_pintado > PERIODO_NS) pintar();
}

static unsigned leer_capas(const char* s) {
    unsigned c = 0;
    if (!s) return VISOR_CAPA_TODAS;
    if (strstr(s, "cajas")) c |= VISOR_CAPA_CAJAS;
    if (strstr(s, "panel")) c |= VISOR_CAPA_PANEL;
    if (strstr(s, "historial") || strstr(s, "entrada")) c |= VISOR_CAPA_HISTORIAL;
    if (strstr(s, "todas")) c = VISOR_CAPA_TODAS;
    if (strstr(s, "proyectiles")) c |= VISOR_CAPA_PROY; /* RKO (13/11/26 19:12) — T7.23 (A): fuera de «todas» */
    if (strstr(s, "agarres")) c |= VISOR_CAPA_AGARRE; /* RKO (13/11/26 19:26) — T7.23 (B): fuera de «todas» */
    return c;
}

static void leer_teclas(const char* s) {
    while (s && *s && V.nteclas < 64) {
        char* e;
        char nom[16];
        int k = 0;
        unsigned long fr = strtoul(s, &e, 10);
        if (e == s || *e != ':') break;
        e++;
        while (*e && *e != ',' && k < 15) nom[k++] = *e++;
        nom[k] = 0;
        V.teclas[V.nteclas].frame = (uint32_t)fr;
        V.teclas[V.nteclas].k = !strcmp(nom, "Esc") ? SDLK_ESCAPE : SDL_GetKeyFromName(nom);
        if (V.teclas[V.nteclas].k != SDLK_UNKNOWN) V.nteclas++;
        else fprintf(stderr, "scon4: SCON4_VISOR_TECLAS: tecla desconocida «%s»\n", nom);
        s = *e == ',' ? e + 1 : e;
    }
}

static void resumen(void) {
    if (V.dir && V.frames) fprintf(stderr, "scon4: visor: %u capturas en %s\n", V.ncap, V.dir);
    if (V.npausas || V.navances) fprintf(stderr, "scon4: visor: %u pausas y %u avances de frame\n", V.npausas, V.navances);
}

int visor2d_abrir(const VisorOpciones* o) {
    static const EntradaSdlVisor cb = {cb_atajos, cb_pausa};
    const char* v;

    memset(&V, 0, sizeof V);
    V.o = *o;
    if (!o->leer) return -1;
    V.capas = leer_capas(getenv("SCON4_VISOR_CAPAS"));
    V.fd = visor_fd_nuevo();
    V.dir = o->capturas && *o->capturas ? o->capturas : NULL;
    V.frames = getenv("SCON4_VISOR_FRAMES");
    V.prefijo = (v = getenv("SCON4_VISOR_PREFIJO")) != NULL && *v ? v : "visor";
    V.ritmo = o->ritmo >= 0 ? o->ritmo : o->ventana;
    if ((v = getenv("SCON4_VISOR_RITMO")) != NULL && *v) V.ritmo = strcmp(v, "0") != 0;
    leer_teclas(getenv("SCON4_VISOR_TECLAS"));
    if (V.dir && !(V.frames && *V.frames))
        fprintf(stderr, "scon4: SCON4_VISOR_CAPTURAS sin SCON4_VISOR_FRAMES: solo los volcados (F7) van a %s\n", V.dir);
    /* RKO (25/10/26 08:20) — T7.12: la carpeta de las capturas se crea si no existe (como en dffview); si no, ninguna se escribía */
    if (V.dir && !SDL_CreateDirectory(V.dir)) fprintf(stderr, "scon4: visor: no se puede crear %s: %s\n", V.dir, SDL_GetError());
    atexit(resumen);
    if (!o->ventana) {
        if (V.dir) fprintf(stderr, "scon4: visor sin ventana: capturas de los frames %s en %s\n", V.frames ? V.frames : "-", V.dir);
        return 0;
    }
    SDL_SetHint(SDL_HINT_NO_SIGNAL_HANDLERS, "1"); /* SIGINT y SIGTERM siguen siendo de scon4-core (informe de UNIMPL) */
    SDL_SetHint(SDL_HINT_VIDEO_ALLOW_SCREENSAVER, "1");
    if (!SDL_InitSubSystem(SDL_INIT_VIDEO)) {
        /* RKO (25/10/26 08:18) — T7.12: sin pantalla (revisión de T7.11), decir cómo sacar las vistas sin ventana */
        fprintf(stderr, "scon4: visor: SDL_InitSubSystem(SDL_INIT_VIDEO): %s\n"
                        "scon4: visor: ¿sin pantalla? Para PNG sin ventana: SDL_VIDEODRIVER=offscreen SCON4_VISOR_CAPTURAS=DIR "
                        "SCON4_VISOR_FRAMES=A,B,C-D\n", SDL_GetError());
        return -1;
    }
    V.win = SDL_CreateWindow("scon4 - visor 2D", VISOR_W, VISOR_H, SDL_WINDOW_RESIZABLE);
    V.R = V.win ? SDL_CreateRenderer(V.win, SDL_SOFTWARE_RENDERER) : NULL;
    if (!V.R) {
        fprintf(stderr, "scon4: visor: no se puede abrir la ventana: %s\n", SDL_GetError());
        if (V.win) SDL_DestroyWindow(V.win);
        V.win = NULL;
        return -1;
    }
    SDL_SetRenderLogicalPresentation(V.R, VISOR_W, VISOR_H, SDL_LOGICAL_PRESENTATION_LETTERBOX);
    if (o->vivo) entrada_sdl_registrar_visor(&cb);
    pintar();
    V.ult_pintado = 0; /* el primer frame del juego se pinta seguro */
    fprintf(stderr, "scon4: visor 2D abierto (vídeo %s, renderizador por software%s). %s; F3 cajas, F4 panel, F5 entrada, F7 "
                    "volcado, Esc cierra el visor\n",
            SDL_GetCurrentVideoDriver(), V.ritmo && !o->vivo ? ", 59,94 Hz" : "",
            o->vivo ? "Pausa y avance con el mando y mandos.ini (toque de Back / F1, RB / F2)" : "F1 pausa, F2 un frame");
    return 0;
}

void visor2d_cerrar(void) {
    cerrar_ventana("fin");
    if (cap_R) SDL_DestroyRenderer(cap_R), cap_R = NULL;
    if (cap_sup) SDL_DestroySurface(cap_sup), cap_sup = NULL;
    if (V.fd) visor_fd_libera(V.fd), V.fd = NULL;
}

int visor2d_ventana_abierta(void) { return V.win != NULL; }
unsigned visor2d_capas(void) { return V.capas; }
void visor2d_contadores(unsigned* pausas, unsigned* avances) {
    if (pausas) *pausas = V.npausas;
    if (avances) *avances = V.navances;
}
SDL_Surface* visor2d_leer_ventana(void) {
    SDL_Surface *s, *c;
    if (!V.R) return NULL;
    s = SDL_RenderReadPixels(V.R, NULL);
    if (!s) return NULL;
    c = SDL_ConvertSurface(s, SDL_PIXELFORMAT_RGBA32);
    SDL_DestroySurface(s);
    return c;
}
