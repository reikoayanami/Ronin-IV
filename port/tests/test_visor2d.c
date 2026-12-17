/* RKO (24/10/26 20:59) — T7.11: pruebas del visor 2D (port/src/visor/visor2d.h), con SDL3 y sin ventana visible. Esqueleto del orquestador;
 * las escribe V2.
 * RKO (24/10/26 21:20) — T7.11 (V2): las pruebas. Sin juego ni ventana visible (SDL_VIDEODRIVER=offscreen y el renderizador por software):
 *   1. dibujo: un VisorFrame sintético (P1 con una caja que golpea y una esfera; P2 con una caja solo ocupada, una esfera y una cápsula de
 *      tipo 8) → en los píxeles donde caen (visor2d_proyectar), los colores esperados en la vista lateral y en la cenital; fondo intacto
 *      lejos de todo;
 *   2. capas: sin la de cajas no hay esfera ni caja; sin panel, la zona del panel queda vacía; sin historial, su columna también;
 *   3. panel: las líneas (nombre, vida, «GOLPEA», frame en 1/256…) y que el texto llega a la imagen;
 *   4. historial: duraciones y notación numérica (diagonales, botones; fuera la orientación 0x100 y la guardia 0x400) y vaciado al
 *      cambiar de luchador o salir del combate;
 *   5. captura a PNG (visor2d_capturar) y vuelta con SDL_LoadPNG;
 *   6. la ventana (offscreen) con visor2d_abrir/visor2d_frame y teclas que se pulsan solas (SCON4_VISOR_TECLAS): F3 quita las cajas,
 *      F1 pausa + F2 avanza exactamente un frame (la lectura se llama una vez por frame), F1 sigue, Esc cierra; y SDL_RenderReadPixels
 *      de la ventana igual que la captura por software del mismo frame.
 *   test_visor2d DIR   (DIR: carpeta de la build para los PNG) */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "visor2d.h"

static int fallos, pruebas;
#define OK(c, ...)                                         \
    do {                                                   \
        pruebas++;                                         \
        if (!(c)) {                                        \
            fallos++;                                      \
            fprintf(stderr, "FALLO %s:%d: ", __FILE__, __LINE__); \
            fprintf(stderr, __VA_ARGS__);                  \
            fputc('\n', stderr);                           \
        }                                                  \
    } while (0)

static void v3(float* v, float x, float y, float z) { v[0] = x, v[1] = y, v[2] = z; }

static VisorFrame F;

static void frame_sintetico(VisorFrame* f) {
    VisorLuchador* a = &f->l[0];
    VisorLuchador* b = &f->l[1];

    memset(f, 0, sizeof *f);
    f->frame = 2699, f->escena = 6, f->n = 2;
    a->hueco = 0, a->chr = 0x80F00000u, a->pj = 3, snprintf(a->nombre, sizeof a->nombre, "Kakashi");
    a->vida = 100, a->vmax = 120, a->guardia = 300, a->gmax = 400, a->chakra = 0x3C00;
    a->pedida = a->curso = 160, a->fa = 15 * 256, a->vel = 0x100, a->libre = 0;
    a->x = -10, a->y = 0, a->z = 0;
    a->g_espera = 0, a->g_dur = 3 * 256, a->g_fin = -1, a->g_activo = 1, a->g_aturd = 20, a->g_dano = 11, a->g_guardia = 11;
    a->cajas_nodo = 1, a->n_cajas = 1;
    a->cajas[0].radio = 1.5f, v3(a->cajas[0].p0, -4, 10, 0), v3(a->cajas[0].p1, -1, 10, 0);
    a->esferas_nodo = 1, a->n_esferas = 1;
    a->esferas[0].radio = 3.0f, v3(a->esferas[0].c0, -10, 8, 0);

    b->hueco = 1, b->chr = 0x80F10000u, b->pj = 4, b->cpu = 0x11, snprintf(b->nombre, sizeof b->nombre, "Neji");
    b->vida = 80, b->vmax = 120, b->chakra = 0x1E00, b->curso = b->pedida = 0, b->libre = 1, b->hitstun = 20;
    b->x = 10, b->y = 0, b->z = 0;
    b->g_espera = 2 * 256, b->g_dur = -1, b->g_fin = -1, b->g_activo = 0, b->g_aturd = 15;
    b->cajas_nodo = 1, b->n_cajas = 1;
    b->cajas[0].radio = 1.2f, v3(b->cajas[0].p0, 5, 15, 0), v3(b->cajas[0].p1, 5, 15, 0);
    b->esferas_nodo = 1, b->n_esferas = 2, b->esferas_off = 1;
    b->esferas[0].radio = 3.0f, v3(b->esferas[0].c0, 10, 8, 0);
    b->esferas[1].radio = 1.0f, b->esferas[1].capsula = 1, v3(b->esferas[1].c0, 12, 1, 0), v3(b->esferas[1].c1, 12, 3, 0);
}

static SDL_Color pixel(SDL_Surface* s, float X, float Y) {
    SDL_Color c = {0, 0, 0, 0};
    int x = (int)(X + 0.5f), y = (int)(Y + 0.5f);
    if (x < 0 || y < 0 || x >= s->w || y >= s->h) return c;
    SDL_ReadSurfacePixel(s, x, y, &c.r, &c.g, &c.b, &c.a);
    return c;
}
static int es_fondo(SDL_Color c) {
    SDL_Color f = visor2d_color_fondo();
    return c.r == f.r && c.g == f.g && c.b == f.b;
}
/* el color de relleno esperado de un objeto de color k con alfa a sobre el fondo, con tolerancia */
static int casi(SDL_Color c, SDL_Color k, float a) {
    SDL_Color f = visor2d_color_fondo();
    int er = f.r + (int)(a * (k.r - f.r)), eg = f.g + (int)(a * (k.g - f.g)), eb = f.b + (int)(a * (k.b - f.b));
    return abs(c.r - er) <= 6 && abs(c.g - eg) <= 6 && abs(c.b - eb) <= 6;
}
static int cuenta(SDL_Surface* s, int x0, int y0, int x1, int y1, int (*pred)(SDL_Color)) {
    int n = 0;
    for (int y = y0; y < y1; y++)
        for (int x = x0; x < x1; x++) n += pred(pixel(s, (float)x, (float)y));
    return n;
}
static int brillante(SDL_Color c) { return c.r > 120 || c.g > 120 || c.b > 120; }
static int no_fondo(SDL_Color c) { return !es_fondo(c); }

static SDL_Surface* sup;
static SDL_Renderer* R;
static void pinta(const VisorVista* v) {
    visor2d_pintar(R, v);
    SDL_RenderPresent(R);
}

static void prueba_dibujo(void) {
    VisorVista v;
    float X, Y, mid[3];
    SDL_Color c;

    memset(&v, 0, sizeof v);
    v.f = &F, v.capas = VISOR_CAPA_TODAS;
    pinta(&v);
    /* caja de P1 (golpea): el punto medio de la cápsula p0→p1, rojo */
    v3(mid, -2.5f, 10, 0);
    visor2d_proyectar(&v, 0, mid, &X, &Y);
    c = pixel(sup, X, Y);
    OK(casi(c, visor2d_color_caja(1), 0.50f), "caja que golpea (lateral) en %.0f,%.0f: %d,%d,%d", X, Y, c.r, c.g, c.b);
    visor2d_proyectar(&v, 1, mid, &X, &Y);
    c = pixel(sup, X, Y + 0); /* cenital: la caja cae en x = -2,5, z = 0 (sobre la línea del eje: un píxel al lado) */
    OK(c.r > 90 && c.g < 80 && c.b < 80, "caja que golpea (cenital) en %.0f,%.0f: %d,%d,%d", X, Y, c.r, c.g, c.b);
    /* esfera de P1: color de P1 */
    visor2d_proyectar(&v, 0, F.l[0].esferas[0].c0, &X, &Y);
    c = pixel(sup, X + 6, Y - 6); /* lejos de la marca del luchador y de la línea del eje */
    OK(casi(c, visor2d_color_jugador(0), 0.30f), "esfera de P1 en %.0f,%.0f: %d,%d,%d", X + 6, Y - 6, c.r, c.g, c.b);
    /* esfera de P2: color de P2 */
    visor2d_proyectar(&v, 0, F.l[1].esferas[0].c0, &X, &Y);
    c = pixel(sup, X - 6, Y - 6);
    OK(casi(c, visor2d_color_jugador(1), 0.30f), "esfera de P2 en %.0f,%.0f: %d,%d,%d", X - 6, Y - 6, c.r, c.g, c.b);
    /* cápsula de tipo 8 de P2: el medio del segmento, color de P2 */
    v3(mid, 12, 2, 0);
    visor2d_proyectar(&v, 0, mid, &X, &Y);
    c = pixel(sup, X, Y);
    OK(casi(c, visor2d_color_jugador(1), 0.30f), "cápsula de P2 en %.0f,%.0f: %d,%d,%d", X, Y, c.r, c.g, c.b);
    /* caja de P2 (solo ocupada): naranja */
    visor2d_proyectar(&v, 0, F.l[1].cajas[0].p1, &X, &Y);
    c = pixel(sup, X + 5, Y);
    OK(casi(c, visor2d_color_caja(0), 0.18f), "caja ocupada de P2 en %.0f,%.0f: %d,%d,%d", X + 5, Y, c.r, c.g, c.b);
    /* cenital: esfera de P1 (x = -10, z = 0) */
    visor2d_proyectar(&v, 1, F.l[0].esferas[0].c0, &X, &Y);
    c = pixel(sup, X - 3, Y - 3);
    OK(casi(c, visor2d_color_jugador(0), 0.30f), "esfera de P1 (cenital) en %.0f,%.0f: %d,%d,%d", X - 3, Y - 3, c.r, c.g, c.b);
    /* fondo lejos de todo (arriba en el centro de la lateral, encima de las cajas) */
    v3(mid, 0, 24, 0);
    visor2d_proyectar(&v, 0, mid, &X, &Y);
    OK(es_fondo(pixel(sup, X + 3, Y)), "fondo en %.0f,%.0f", X + 3, Y);
    /* P1 a la izquierda de P2 en la lateral (el eje va de P1 a P2) */
    {
        float Xa, Xb, Ya, Yb, pa[3] = {F.l[0].x, 0, 0}, pb[3] = {F.l[1].x, 0, 0};
        visor2d_proyectar(&v, 0, pa, &Xa, &Ya);
        visor2d_proyectar(&v, 0, pb, &Xb, &Yb);
        OK(Xa < Xb && Ya == Yb, "eje P1→P2: %.0f < %.0f", Xa, Xb);
    }
    /* texto del panel en la imagen: la zona del panel de P1 (320..796 × 408..520) con píxeles de texto */
    OK(cuenta(sup, 320, 408, 796, 520, brillante) > 1500, "texto del panel de P1: %d píxeles",
       cuenta(sup, 320, 408, 796, 520, brillante));
    OK(cuenta(sup, 800, 408, 1272, 520, brillante) > 1000, "texto del panel de P2");
}

static void prueba_capas(void) {
    VisorVista v;
    float X, Y;

    memset(&v, 0, sizeof v);
    v.f = &F, v.capas = VISOR_CAPA_PANEL | VISOR_CAPA_HISTORIAL;
    pinta(&v);
    visor2d_proyectar(&v, 0, F.l[0].esferas[0].c0, &X, &Y);
    OK(es_fondo(pixel(sup, X + 6, Y - 6)), "sin la capa de cajas no hay esfera");
    v.capas = VISOR_CAPA_CAJAS;
    pinta(&v);
    OK(cuenta(sup, 320, 408, 1272, 712, no_fondo) == 0, "sin la capa de panel, la zona del panel vacía (%d)",
       cuenta(sup, 320, 408, 1272, 712, no_fondo));
    OK(cuenta(sup, 12, 40, 100, 300, brillante) == 0, "sin historial, su columna sin texto");
}

static void prueba_panel(void) {
    VisorVista v;
    char L[16][128];
    int n, golpea = 0, vida = 0, nombre = 0, frame = 0, cpu = 0, esf = 0;

    memset(&v, 0, sizeof v);
    v.f = &F, v.capas = VISOR_CAPA_TODAS;
    n = visor2d_panel(&v, 0, L, 16);
    for (int k = 0; k < n; k++) {
        nombre |= strstr(L[k], "P1 Kakashi") != NULL;
        vida |= strstr(L[k], "vida 100/120") != NULL && strstr(L[k], "chakra 100%") != NULL;
        golpea |= strstr(L[k], "GOLPEA") != NULL;
        frame |= strstr(L[k], "accion 160") != NULL && strstr(L[k], "frame 15") != NULL;
    }
    OK(n >= 6 && nombre && vida && golpea && frame, "panel de P1 (%d líneas): nombre %d vida %d golpea %d frame %d", n, nombre,
       vida, golpea, frame);
    n = visor2d_panel(&v, 1, L, 16);
    for (int k = 0; k < n; k++) {
        cpu |= strstr(L[k], "P2 Neji") != NULL && strstr(L[k], "CPU 0x11") != NULL;
        esf |= strstr(L[k], "esferas 2 (1 off)") != NULL;
    }
    OK(cpu && esf, "panel de P2: cpu %d esferas %d", cpu, esf);
    { /* con la frame data en vivo (lo que dé visor_fd: aquí, sin movimientos medidos o el primero) */
        VisorFd* fd = visor_fd_nuevo();
        int ult = 0;
        visor_fd_paso(fd, &F);
        v.fd = fd;
        n = visor2d_panel(&v, 0, L, 16);
        for (int k = 0; k < n; k++) ult |= !strncmp(L[k], "ultimo", 6);
        OK(ult, "panel con frame data: falta la línea «ultimo»");
        visor_fd_libera(fd);
    }
}

static void prueba_historial(void) {
    static VisorHist h[VISOR_NSLOT];
    static const struct { uint32_t ent; int n; } seq[] = {
        {0x0000, 5}, {0x0101, 3}, {0x0511, 2}, {0x0009, 4}, {0x0006, 1}, {0x2020, 2},
    };
    char nota[24];
    VisorFrame f;

    memset(h, 0, sizeof h);
    frame_sintetico(&f);
    for (unsigned s = 0; s < sizeof seq / sizeof seq[0]; s++)
        for (int k = 0; k < seq[s].n; k++) {
            f.l[0].ent = seq[s].ent;
            visor_hist_paso(h, &f);
            f.frame++;
        }
    OK(h[0].n == 6, "historial: %d entradas (6)", h[0].n);
    visor_hist_nota(h[0].e[0].ent, nota, sizeof nota);
    OK(!strcmp(nota, "5AX") && h[0].e[0].frames == 2, "historial[0] «%s» %u (5AX 2)", nota, h[0].e[0].frames);
    visor_hist_nota(h[0].e[1].ent, nota, sizeof nota);
    OK(!strcmp(nota, "7") && h[0].e[1].frames == 1, "historial[1] «%s» (7)", nota);
    visor_hist_nota(h[0].e[2].ent, nota, sizeof nota);
    OK(!strcmp(nota, "3") && h[0].e[2].frames == 4, "historial[2] «%s» (3)", nota);
    visor_hist_nota(h[0].e[3].ent, nota, sizeof nota);
    OK(!strcmp(nota, "6B") && h[0].e[3].frames == 2, "historial[3] «%s» (6B; sin 0x400 ni 0x100)", nota);
    visor_hist_nota(h[0].e[4].ent, nota, sizeof nota);
    OK(!strcmp(nota, "6") && h[0].e[4].frames == 3, "historial[4] «%s» (6; sin 0x100)", nota);
    OK(h[0].e[5].ent == 0 && h[0].e[5].frames == 5, "historial[5] neutro 5");
    OK(h[1].n == 1 && h[1].e[0].frames == 17, "historial de P2: %d entradas, %u frames", h[1].n, h[1].e[0].frames);
    visor_hist_nota(0x1004 | 0x800 | 0x4000 | 0x200, nota, sizeof nota);
    OK(!strcmp(nota, "8YZLR"), "nota «%s» (8YZLR)", nota); /* RKO (25/10/26 08:59) — T7.12: L/R */
    f.l[0].chr = 0x80F20000u; /* otro luchador en el hueco: se vacía */
    visor_hist_paso(h, &f);
    OK(h[0].n == 1 && h[0].e[0].frames == 1, "historial vaciado al cambiar de luchador");
    f.n = 0;
    visor_hist_paso(h, &f);
    OK(h[0].n == 0 && h[1].n == 0, "historial vaciado fuera del combate");
}

static void prueba_captura(const char* dir) {
    char ruta[1024];
    VisorVista v;
    SDL_Surface* s;

    memset(&v, 0, sizeof v);
    v.f = &F, v.capas = VISOR_CAPA_TODAS, v.rotulo = "test_visor2d";
    snprintf(ruta, sizeof ruta, "%s/sintetico.png", dir);
    OK(visor2d_capturar(&v, ruta) == 0, "visor2d_capturar %s", ruta);
    s = SDL_LoadPNG(ruta);
    OK(s && s->w == VISOR_W && s->h == VISOR_H, "PNG %s: %dx%d", ruta, s ? s->w : 0, s ? s->h : 0);
    if (s) {
        SDL_Surface* c = SDL_ConvertSurface(s, SDL_PIXELFORMAT_RGBA32);
        float X, Y, mid[3] = {-2.5f, 10, 0};
        visor2d_proyectar(&v, 0, mid, &X, &Y);
        OK(c && casi(pixel(c, X, Y), visor2d_color_caja(1), 0.5f), "la caja roja también en el PNG");
        SDL_DestroySurface(c);
        SDL_DestroySurface(s);
    }
}

/* ------------------------------------------------------------------ la ventana ---- */
static int lecturas;
static int leer_falso(VisorFrame* f) {
    frame_sintetico(f);
    f->frame = 100 + (uint32_t)lecturas++;
    return f->n;
}

static void prueba_ventana(const char* dir) {
    VisorOpciones o;
    unsigned pausas = 0, avances = 0;
    char frames[64];

    /* 101: F3 (quita las cajas); 103: F1 (pausa) + F2 (un frame); 104: F2 (otro); 105: F1 (sigue); 107: F3 (vuelven); 108: F7
     * (volcado); 109: Esc */
    setenv("SCON4_VISOR_TECLAS", "101:F3,103:F1,103:F2,104:F2,105:F1,107:F3,108:F7,109:Esc", 1);
    snprintf(frames, sizeof frames, "102,106-107");
    setenv("SCON4_VISOR_FRAMES", frames, 1);
    setenv("SCON4_VISOR_PREFIJO", "ventana", 1);
    setenv("SCON4_VISOR_RITMO", "0", 1);
    memset(&o, 0, sizeof o);
    o.ventana = 1, o.ritmo = 0, o.capturas = dir, o.leer = leer_falso;
    if (visor2d_abrir(&o) != 0) {
        OK(0, "visor2d_abrir (offscreen): %s", SDL_GetError());
        return;
    }
    OK(visor2d_ventana_abierta(), "ventana abierta");
    OK(!strcmp(SDL_GetCurrentVideoDriver(), "offscreen"), "vídeo «%s» (offscreen)", SDL_GetCurrentVideoDriver());
    visor2d_frame(); /* 100 */
    {
        SDL_Surface* w = visor2d_leer_ventana();
        float X, Y, mid[3] = {-2.5f, 10, 0};
        VisorVista v;
        memset(&v, 0, sizeof v);
        v.f = &F, v.capas = VISOR_CAPA_TODAS;
        visor2d_proyectar(&v, 0, mid, &X, &Y);
        OK(w && casi(pixel(w, X, Y), visor2d_color_caja(1), 0.5f), "ventana (SDL_RenderReadPixels): caja roja en %.0f,%.0f", X, Y);
        if (w) SDL_DestroySurface(w);
    }
    visor2d_frame(); /* 101: F3 */
    OK(visor2d_capas() == (VISOR_CAPA_PANEL | VISOR_CAPA_HISTORIAL), "F3 quita las cajas (capas %u)", visor2d_capas());
    visor2d_frame(); /* 102: captura */
    visor2d_frame(); /* 103: pausa y un frame */
    visor2d_frame(); /* 104: sigue en pausa, otro frame */
    visor2d_contadores(&pausas, &avances);
    OK(pausas == 1 && avances == 2, "pausas %u avances %u (1 y 2)", pausas, avances);
    visor2d_frame(); /* 105: F1 sigue */
    visor2d_frame(); /* 106 */
    visor2d_frame(); /* 107: F3 */
    OK(visor2d_capas() == VISOR_CAPA_TODAS, "F3 otra vez: capas %u", visor2d_capas());
    visor2d_frame(); /* 108: F7 */
    {
        char ruta[1024];
        SDL_Surface* s;
        snprintf(ruta, sizeof ruta, "%s/scon4-visor-000108.png", dir);
        s = SDL_LoadPNG(ruta);
        OK(s != NULL, "F7: volcado %s", ruta);
        if (s) SDL_DestroySurface(s);
    }
    visor2d_frame(); /* 109: Esc */
    OK(!visor2d_ventana_abierta(), "Esc cierra el visor");
    visor2d_frame(); /* 110: sin ventana, sigue leyendo sin colgarse */
    OK(lecturas == 11, "una lectura por frame: %d (11)", lecturas);
    {
        char ruta[1024];
        int hay = 1;
        for (unsigned k = 0; k < 3; k++) {
            static const unsigned fr[3] = {102, 106, 107};
            SDL_Surface* s;
            snprintf(ruta, sizeof ruta, "%s/ventana_%06u.png", dir, fr[k]);
            s = SDL_LoadPNG(ruta);
            hay &= s != NULL;
            if (s) SDL_DestroySurface(s);
        }
        OK(hay, "capturas por lotes (SCON4_VISOR_FRAMES=102,106-107) en %s", dir);
    }
    visor2d_cerrar();
}

int main(int argc, char** argv) {
    const char* dir = argc > 1 ? argv[1] : ".";

    setenv("SDL_VIDEO_DRIVER", "offscreen", 1); /* nada de ventanas visibles en el escritorio del usuario */
    SDL_SetHintWithPriority(SDL_HINT_VIDEO_DRIVER, "offscreen", SDL_HINT_OVERRIDE);
    SDL_CreateDirectory(dir);
    frame_sintetico(&F);
    sup = SDL_CreateSurface(VISOR_W, VISOR_H, SDL_PIXELFORMAT_RGBA32);
    R = sup ? SDL_CreateSoftwareRenderer(sup) : NULL;
    if (!R) {
        fprintf(stderr, "test_visor2d: SDL_CreateSoftwareRenderer: %s\n", SDL_GetError());
        return 1;
    }
    prueba_dibujo();
    prueba_capas();
    prueba_panel();
    prueba_historial();
    prueba_captura(dir);
    SDL_DestroyRenderer(R);
    SDL_DestroySurface(sup);
    prueba_ventana(dir);
    SDL_Quit();
    printf("test_visor2d: %d pruebas, %d fallos\n", pruebas, fallos);
    return fallos ? 1 : 0;
}
