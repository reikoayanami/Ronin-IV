/* RKO (11/11/26 20:00) — T7.21a (C): pruebas del panel de estado y frame data y del historial de entrada sobre la imagen (port/src/gfx/
 * visor_paneles.cpp; sobre.h: vp_logico, vp_dibujar, vp_cifras, vp_historial). Sin juego, sin GPU y sin ventana: un escenario corto de
 * VisorFrame sintéticos (como los de test_visor_fd.c: un 5B de P1 que conecta y un 6A de P2 bloqueado), un contexto de ImGui hecho
 * a mano y el rasterizador por software (sobre_soft.cpp).
 *   1. LAS CIFRAS: en cada frame del escenario, lo que enseña el panel (vp_cifras) es lo que escribe visor2d_panel con los mismos
 *      frames (otra instancia de visor_fd): vida, guardia, chakra, libre, hitstun, blockstun y el último movimiento (notación, acción,
 *      «en curso», arranque, activos, recuperación, ventaja con su signo, golpe o bloqueo y daño); y el historial (vp_historial), el
 *      de visor_hist_paso. Y las del escenario, las de framedata.py (las mismas de test_visor_fd: 15 / 2 / 29, +5 en golpe; −10 en
 *      bloqueo).
 *   2. EL SITIO: con franjas (1280×720, imagen de 960×720) todo cae dentro de las franjas y nada sobre la imagen; P1 a la izquierda
 *      y P2 a la derecha; no se baja hasta las tarjetas (sm_tarjetas_alto); sin franjas (960×720) va sobre la imagen, pegado a los
 *      lados, por debajo del HUD del juego y con fondo semitransparente; con 4 jugadores, P3 debajo de P1 y P4 debajo de P2; los
 *      acompañantes, al pie de su lado.
 *   3. LAS CAPAS: panel e historial por separado; sin ninguna de las dos (o solo «cajas») no se pinta nada; sin combate, tampoco; en
 *      pausa se pinta lo mismo.
 *   4. El color de la ventaja (verde +, rojo −) llega a la imagen.
 *   5. Coste por frame de vp_logico y vp_dibujar (informativo).
 * Uso: test_visor_paneles DIR   (deja en DIR PNG de muestra: con la fuente de serie y, si el sistema tiene una TTF, con ella)
 * RKO (12/11/26 18:43) — T7.21b (C): con las opciones de entreno.h (entreno_opciones.cpp de A, enlazado tal cual; se cambian con eo_mutables()).
 * Los valores por defecto cambian a propósito dos cosas de T7.21a (decisiones del usuario del 12/11/26): en 4:3 sin franjas el modo
 * compacto (compacto_43 = 1) y los acompañantes ocultos (acompanantes = 0). Las pruebas de T7.21a de esos dos casos siguen, con
 * compacto_43 = 0 y acompanantes = 1 (el dibujo de T7.21a), y se añaden:
 *   6. EL MODO COMPACTO: en 960×720 sin pausa, una línea por jugador justo debajo del HUD del juego (desde y = 168, sin bajar de la
 *      mitad de arriba), P1 a la izquierda y P2 a la derecha, el centro libre, la ventaja con su color; con 4 jugadores P3 debajo de P1
 *      y P4 debajo de P2; con la pausa del port, el panel entero (igual que con compacto_43 = 0); con franjas no cambia nada;
 *   7. LOS ACOMPAÑANTES ocultos por defecto (ni un píxel de su color) y, con acompanantes = 1, su línea (en la franja y en compacto);
 *   8. LOS COLORES Y EL TAMAÑO de las opciones: otro color de P1 llega a la imagen; escala_panel agranda el modo compacto;
 *   9. CON EL MENÚ DE PAUSA DEL JUEGO (vs_menu_juego, aquí de pega): nada sobre la imagen; en las franjas, lo mismo.
 * RKO (13/11/26 07:39) — T7.22b (C): 10. LA IMAGEN 16:9 (1280×720 entera, sin franjas; el HUD del juego en el 4:3 central, x 160-1120): jugando,
 *   el modo compacto es EL MISMO dibujo que en la ventana 4:3 de 960×720, desplazado al 4:3 central (las bandas laterales, limpias);
 *   en la pausa del port (o con compacto_43 = 0), la columna entera en cada banda (x < 160 y x ≥ 1120), P1 a la izquierda, P2 a la
 *   derecha, sin tocar el 4:3 central y con fondo semitransparente; con el menú del juego, el compacto se va y la columna de la
 *   banda (en la pausa) se queda. */
extern "C" {
#include "os/visor_data.h"
#include "os/visor_fd.h"
}
#include <imgui.h>

#include <chrono>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <initializer_list>
#include <string>
#include <sys/stat.h>
#include <vector>

#include "entreno.h"
#include "sobre.h"
#include "textos.h" /* RKO (15/11/26 12:23) — T8.3b (B): el panel en inglés */
#include "visor2d.h"

static int fallos, pruebas;
#define OK(c, ...)                                                 \
    do {                                                           \
        pruebas++;                                                 \
        if (!(c)) {                                                \
            fallos++;                                              \
            std::fprintf(stderr, "FALLO %s:%d: ", __FILE__, __LINE__); \
            std::fprintf(stderr, __VA_ARGS__);                     \
            std::fputc('\n', stderr);                              \
        }                                                          \
    } while (0)

/* ------------------------------------------------------------------ lo que pone B (interfaz.cpp), aquí de pega ---- */
static ImFont* g_fuente = nullptr;
static float g_tarjetas = 0.f;
extern "C" struct ImFont* iz_fuente(void) { return g_fuente; }
extern "C" float iz_fuente_px(void) { return g_fuente ? g_fuente->FontSize : 0.f; }
extern "C" float sm_tarjetas_alto(const SobreMarco*) { return g_tarjetas; }
/* RKO (12/11/26 18:52) — T7.21b (C): y lo que pone visor_sobre.cpp: el menú de pausa del juego en la imagen */
static int g_menu = 0;
extern "C" int vs_menu_juego(void) { return g_menu; }

namespace {

using Img = std::vector<uint8_t>;

/* ------------------------------------------------------------------ el escenario ---- */
constexpr int SN = 420;
constexpr uint32_t SB = 1000;
struct Sint {
    int32_t curso, fa, vel, g_espera, g_dur, vida, guardia, g_num, g_aturd, golpe_recib, hitstun, blockstun;
    uint32_t libre, g_activo, n_recib, f12c, f128, ent, ent_nueva;
};
Sint T[2][SN];

void accion(int h, int a, int b, int32_t act, uint32_t f128) {
    for (int i = a; i <= b; i++) T[h][i].curso = act, T[h][i].fa = (i - a + 1) * 256, T[h][i].libre = 0, T[h][i].f128 = f128;
    for (int i = b + 1; i < SN && T[h][i].curso == 1; i++) T[h][i].fa = (i - b) * 256;
}
#define CAMPO(h, a, b, campo, v) \
    for (int i_ = (a); i_ <= (b); i_++) T[h][i_].campo = (v)

void escenario() {
    std::memset(T, 0, sizeof T);
    for (int h = 0; h < 2; h++)
        for (int i = 0; i < SN; i++) {
            Sint* t = &T[h][i];
            t->curso = 1, t->fa = (i + 1) * 256, t->vel = 256, t->g_espera = t->g_dur = -1;
            t->vida = 100, t->guardia = 1000, t->libre = 1, t->f128 = 1, t->ent = 0x400;
        }
    /* P1: 5B (160) que conecta: arranque 15, 2 activos, recuperación 29; P2 pierde 11 de vida y queda libre 36 frames después: +5 */
    accion(0, 100, 144, 160, 0x80000001u);
    CAMPO(0, 100, 100, ent_nueva, 0x10);
    CAMPO(0, 100, 101, ent, 0x410);
    CAMPO(0, 114, 115, g_activo, 1);
    CAMPO(0, 100, 144, g_aturd, 20);
    CAMPO(0, 100, 144, g_num, 5);
    accion(1, 114, 149, 50, 0x30000u);
    CAMPO(1, 114, SN - 1, n_recib, 1);
    CAMPO(1, 114, 114, f12c, 0x04000000u);
    CAMPO(1, 114, SN - 1, golpe_recib, 5);
    CAMPO(1, 114, SN - 1, hitstun, 20);
    CAMPO(1, 115, SN - 1, vida, 89);
    /* P2: 6A (161) que P1 bloquea: P1 pierde 165 de guardia y queda libre 21 frames después: −10 */
    accion(1, 250, 294, 161, 0x80000001u);
    CAMPO(1, 250, 250, ent_nueva, 0x20);
    CAMPO(1, 249, 251, ent, 0x421);
    CAMPO(1, 264, 265, g_activo, 1);
    CAMPO(1, 250, 294, g_aturd, 20);
    CAMPO(1, 250, 294, g_num, 6);
    accion(0, 264, 284, 52, 1);
    CAMPO(0, 264, SN - 1, n_recib, 1);
    CAMPO(0, 264, 264, f12c, 0x02000000u);
    CAMPO(0, 264, SN - 1, golpe_recib, 6);
    CAMPO(0, 264, SN - 1, blockstun, 16);
    CAMPO(0, 264, SN - 1, guardia, 835);
    /* algo de entrada para el historial de P1: abajo, abajo-adelante, adelante + B, y el botón Z */
    CAMPO(0, 300, 303, ent, 0x408);
    CAMPO(0, 304, 306, ent, 0x409);
    CAMPO(0, 307, 311, ent, 0x411);
    CAMPO(0, 330, 331, ent, 0x4400);
}

VisorFrame F; /* ~70 KB: fuera de la pila */

void luchador_sint(VisorLuchador* l, int hueco, const Sint* t, const char* nombre) {
    std::memset(l, 0, sizeof *l);
    l->hueco = hueco, l->chr = 0x80F00000u + 0x10000u * (uint32_t)hueco, l->pj = 3 + hueco;
    std::snprintf(l->nombre, sizeof l->nombre, "%s", nombre);
    l->vida = t->vida, l->vmax = 100, l->guardia = t->guardia, l->gmax = 1000, l->chakra = 0x0F00 * (hueco + 1);
    l->curso = t->curso, l->pedida = t->curso, l->defecto = 1, l->mov = t->curso >= 0xA0 ? t->curso - 0xA0 : 0;
    l->fa = t->fa, l->vel = t->vel, l->x = (float)(hueco * 10 - 5);
    l->ent = t->ent, l->ent_nueva = t->ent_nueva, l->f128 = t->f128;
    l->f12c = t->f12c | (t->libre << 28), l->libre = t->libre;
    l->g_espera = t->g_espera, l->g_dur = t->g_dur, l->g_fin = -1, l->g_activo = t->g_activo, l->g_num = t->g_num;
    l->g_aturd = t->g_aturd, l->g_dano = t->g_aturd;
    l->n_recib = t->n_recib, l->golpe_recib = t->golpe_recib, l->hitstun = t->hitstun, l->blockstun = t->blockstun;
}

/* el frame i del escenario, con `n` jugadores (2 o 4: P3 y P4 repiten a P1 y P2) y, si se pide, un acompañante en el hueco 11 */
void frame_sint(int i, int n, bool acomp, VisorFrame* f) {
    static const char* const NOMBRES[4] = {"Kakashi", "Neji", "Temari", "Itachi"};
    std::memset(f, 0, sizeof *f);
    f->frame = SB + (uint32_t)i, f->escena = 6;
    for (int h = 0; h < n; h++) luchador_sint(&f->l[f->n++], h, &T[h & 1][i], NOMBRES[h]);
    if (acomp) {
        Sint t = T[1][0];
        luchador_sint(&f->l[f->n], 11, &t, "Clon");
        f->l[f->n++].f0 = 0x01000000u; /* no es un luchador principal */
    }
}

/* ------------------------------------------------------------------ las cifras frente a visor2d_panel ---- */
struct DelVisor { /* lo que dicen las líneas de visor2d_panel */
    int vida = 0, vmax = 0, guardia = 0, gmax = 0, chakra = 0, hitstun = 0, blockstun = 0, accion = 0;
    char libre[8] = "", nota[16] = "", arr[16] = "", act[16] = "", rec[16] = "", vent[16] = "", res[16] = "", dano[16] = "";
    bool mov = false, en_curso = false;
};

bool leer_visor(const VisorVista* v, int i, DelVisor* d) {
    char L[16][128];
    const int n = visor2d_panel(v, i, L, 16);
    bool vida = false, libre = false, ult = false;
    for (int k = 0; k < n; k++) {
        const char* s = L[k];
        if (std::sscanf(s, "vida %d/%d  guardia %d/%d  chakra %d%%", &d->vida, &d->vmax, &d->guardia, &d->gmax, &d->chakra) == 5) vida = true;
        else if (std::sscanf(s, "libre %7s  hitstun %d  blockstun %d", d->libre, &d->hitstun, &d->blockstun) == 3) libre = true;
        else if (!std::strcmp(s, "ultimo: -")) ult = true, d->mov = false;
        else if (std::sscanf(s, "ultimo %15s (%d)", d->nota, &d->accion) == 2) ult = true, d->mov = true, d->en_curso = std::strstr(s, "en curso") != nullptr;
        else if (std::sscanf(s, "  arranque %15s  activos %15s  recup %15s", d->arr, d->act, d->rec) == 3) {
        } else if (std::sscanf(s, "  ventaja %15s", d->vent) == 1) {
            const char* q = std::strstr(s, "dano ");
            if (q) std::sscanf(q, "dano %15s", d->dano);
            std::snprintf(d->res, sizeof d->res, "%s", std::strstr(s, "(golpe)") ? "golpe" : std::strstr(s, "(bloqueo)") ? "bloqueo" : "");
        }
    }
    return vida && libre && ult;
}

/* RKO (15/11/26 12:23) — T8.3b (B): las líneas secundarias del panel entero (vp_secundarias) en español = las de visor2d_panel que no van arriba
 * (el filtro de antes de T8.3b), byte a byte; en inglés, las mismas cifras sin una palabra del español; y vp_cifras en inglés */
int sec_comparadas, sec_con_caja;
void secundarias(const VisorVista* v, int j, int h, int frame) {
    char L[16][128], S[4][128], E[4][128];
    const int n = visor2d_panel(v, j, L, 16);
    char esperadas[8][128];
    int ne = 0;
    for (int i = 1; i < n && ne < 8; i++) {
        const char* s = L[i];
        while (*s == ' ') s++;
        if (!std::strncmp(s, "vida ", 5) || !std::strncmp(s, "libre ", 6) || !std::strncmp(s, "ultimo", 6) || !std::strncmp(s, "arranque ", 9) ||
            !std::strncmp(s, "ventaja ", 8))
            continue;
        std::memcpy(esperadas[ne++], L[i], sizeof L[i]);
    }
    tx_idioma(Idioma::es);
    const int ns = vp_secundarias(h, S, 4);
    bool igual = ns == ne;
    for (int i = 0; igual && i < ns; i++) igual = !std::strcmp(S[i], esperadas[i]);
    OK(igual, "frame %d hueco %d: las líneas secundarias no son las de visor2d_panel (%d frente a %d; 1.ª «%s» / «%s»)", frame, h, ns, ne,
       ns ? S[0] : "", ne ? esperadas[0] : "");
    sec_comparadas++;
    sec_con_caja += ns > 1 && std::strncmp(S[1], "caja: -", 7) != 0;
    tx_idioma(Idioma::en);
    const int ni = vp_secundarias(h, E, 4);
    OK(ni == ns, "frame %d hueco %d: %d líneas en inglés y %d en español", frame, h, ni, ns);
    for (int i = 0; i < ni; i++)
        for (const char* p : {"accion", "pedida", "caja", "espera", "ocupada", "dano", "aturd", "guardia", "esferas", "GOLPEA"})
            OK(std::strstr(E[i], p) == nullptr, "frame %d hueco %d: «%s» en inglés: %s", frame, h, p, E[i]);
    VpCifras c;
    OK(vp_cifras(h, &c) == 1 && !std::strcmp(c.estado, c.libre ? "CAN ACT" : "CAN'T ACT") &&
           (!c.resultado[0] || !std::strcmp(c.resultado, "hit") || !std::strcmp(c.resultado, "block")),
       "frame %d hueco %d: vp_cifras en inglés: «%s» «%s»", frame, h, c.estado, c.resultado);
    tx_idioma(Idioma::es);
}

void prueba_cifras() {
    VisorFd* fd = visor_fd_nuevo();
    static VisorHist hist[VISOR_NSLOT];
    std::memset(hist, 0, sizeof hist);
    int comparados = 0, con_mov = 0, filas_hist = 0;
    VpCifras c;
    OK(vp_cifras(0, &c) == 0 && vp_historial(0, 0, nullptr, 0, nullptr) == 0, "antes del primer frame no hay nada que enseñar");
    for (int i = 0; i < SN; i++) {
        frame_sint(i, 2, i >= 200, &F);
        vp_logico(&F);
        visor_fd_paso(fd, &F);
        visor_hist_paso(hist, &F);
        VisorVista v;
        std::memset(&v, 0, sizeof v);
        v.f = &F, v.fd = fd, v.hist = hist, v.capas = VISOR_CAPA_TODAS;
        for (int j = 0; j < F.n; j++) {
            const int h = F.l[j].hueco;
            DelVisor d;
            OK(leer_visor(&v, j, &d), "frame %d: no entiendo las líneas de visor2d_panel del hueco %d", i, h);
            OK(vp_cifras(h, &c) == 1, "frame %d: vp_cifras(%d)", i, h);
            const bool igual = c.vida == d.vida && c.vmax == d.vmax && c.guardia == d.guardia && c.gmax == d.gmax && c.chakra_pct == d.chakra &&
                               c.hitstun == d.hitstun && c.blockstun == d.blockstun && c.libre == (std::strcmp(d.libre, "si") == 0) &&
                               !std::strcmp(c.estado, c.libre ? "LIBRE" : "NO LIBRE") && (c.mov != 0) == d.mov;
            OK(igual, "frame %d hueco %d: estado distinto (vida %d/%d frente a %d/%d, chakra %d/%d, libre %d/%s, mov %d/%d)", i, h, c.vida,
               c.vmax, d.vida, d.vmax, c.chakra_pct, d.chakra, c.libre, d.libre, c.mov, (int)d.mov);
            if (d.mov) {
                con_mov++;
                const bool m = !std::strcmp(c.nota, d.nota) && c.accion == d.accion && (c.en_curso != 0) == d.en_curso &&
                               !std::strcmp(c.arranque, d.arr) && !std::strcmp(c.activos, d.act) && !std::strcmp(c.recuperacion, d.rec) &&
                               !std::strcmp(c.ventaja, d.vent) && !std::strcmp(c.resultado, d.res) && !std::strcmp(c.dano, d.dano);
                OK(m, "frame %d hueco %d: movimiento distinto: %s (%d) %s/%s/%s %s %s daño %s frente a %s (%d) %s/%s/%s %s %s daño %s", i, h,
                   c.nota, c.accion, c.arranque, c.activos, c.recuperacion, c.ventaja, c.resultado, c.dano, d.nota, d.accion, d.arr, d.act,
                   d.rec, d.vent, d.res, d.dano);
                const int signo = d.vent[0] == '+' && std::atoi(d.vent) > 0 ? 1 : d.vent[0] == '-' && d.vent[1] ? -1 : 0;
                OK(c.signo == signo, "frame %d hueco %d: signo %d de la ventaja %s", i, h, c.signo, d.vent);
            } else {
                OK(!std::strcmp(c.nota, "-") && !std::strcmp(c.ventaja, "-") && !std::strcmp(c.arranque, "-"), "sin movimiento, «-»");
            }
            /* el historial entero de ese hueco */
            for (int k = 0; k <= hist[h].n; k++) {
                char nota[24] = "", esp[24] = "";
                uint32_t fr = 0;
                const int hay = vp_historial(h, k, nota, sizeof nota, &fr);
                if (k == hist[h].n) {
                    OK(hay == 0, "frame %d hueco %d: historial con más de %d filas", i, h, hist[h].n);
                    break;
                }
                visor_hist_nota(hist[h].e[k].ent, esp, sizeof esp);
                OK(hay == 1 && !std::strcmp(nota, esp) && fr == hist[h].e[k].frames, "frame %d hueco %d fila %d: «%s» %u frente a «%s» %u", i, h,
                   k, nota, (unsigned)fr, esp, (unsigned)hist[h].e[k].frames);
                filas_hist++;
            }
            comparados++;
            secundarias(&v, j, h, i);
        }
        /* las del escenario, en dos frames donde ya están cerradas */
        if (i == 200) {
            OK(vp_cifras(0, &c) && !std::strcmp(c.nota, "5B") && c.accion == 160 && !c.en_curso && !std::strcmp(c.arranque, "15") &&
                   !std::strcmp(c.activos, "2") && !std::strcmp(c.recuperacion, "29") && !std::strcmp(c.ventaja, "+5") && c.signo == 1 &&
                   !std::strcmp(c.resultado, "golpe") && !std::strcmp(c.dano, "11"),
               "el 5B de P1: %s (%d) %s/%s/%s %s %s daño %s", c.nota, c.accion, c.arranque, c.activos, c.recuperacion, c.ventaja, c.resultado,
               c.dano);
            OK(vp_cifras(1, &c) && c.vida == 89 && c.hitstun == 20 && c.libre == 1 && c.chakra_pct == 50, "P2 tras el golpe: vida %d, hitstun %d",
               c.vida, c.hitstun);
        }
        if (i == 320) {
            OK(vp_cifras(1, &c) && !std::strcmp(c.nota, "6A") && c.accion == 161 && !std::strcmp(c.arranque, "15") && !std::strcmp(c.activos, "2") &&
                   !std::strcmp(c.recuperacion, "29") && !std::strcmp(c.ventaja, "-10") && c.signo == -1 && !std::strcmp(c.resultado, "bloqueo"),
               "el 6A de P2: %s (%d) %s/%s/%s %s %s", c.nota, c.accion, c.arranque, c.activos, c.recuperacion, c.ventaja, c.resultado);
            OK(vp_cifras(0, &c) && c.guardia == 835 && c.blockstun == 16, "P1 tras bloquear: guardia %d, blockstun %d", c.guardia, c.blockstun);
            char nota[24];
            uint32_t fr = 0;
            OK(vp_historial(0, 1, nota, sizeof nota, &fr) && !std::strcmp(nota, "6B") && fr == 5, "historial de P1: «%s» %u", nota, (unsigned)fr);
            OK(vp_historial(0, 2, nota, sizeof nota, &fr) && !std::strcmp(nota, "3") && fr == 3, "historial de P1: «%s» %u", nota, (unsigned)fr);
            OK(vp_cifras(11, &c) && !std::strcmp(c.nombre, "Clon"), "el acompañante del hueco 11");
        }
    }
    OK(comparados > 2 * SN && con_mov > 400 && filas_hist > 1000, "poco comparado: %d luchadores, %d con movimiento, %d filas", comparados, con_mov,
       filas_hist);
    std::printf("visor_paneles: %d paneles comparados con visor2d_panel (%d con movimiento) y %d filas de historial\n", comparados, con_mov,
                filas_hist);
    OK(sec_comparadas == comparados && sec_con_caja > 0, "líneas secundarias: %d comparadas, %d con caja", sec_comparadas, sec_con_caja);
    std::printf("visor_paneles: %d paneles con sus líneas secundarias iguales a visor2d_panel (%d con caja) y en inglés\n", sec_comparadas,
                sec_con_caja);
    visor_fd_libera(fd);
}

/* ------------------------------------------------------------------ el dibujo ---- */
SobreMarco marco(float ww, float wh) { /* la imagen 4:3 centrada, como la presenta aurora */
    SobreMarco m{};
    m.win_w = ww, m.win_h = wh;
    m.img_h = std::min(wh, ww * 3.f / 4.f), m.img_w = m.img_h * 4.f / 3.f;
    m.img_x = (ww - m.img_w) * 0.5f, m.img_y = (wh - m.img_h) * 0.5f;
    m.ui = m.img_h / 480.f, m.escena = 6;
    return m;
}

Img g_gris; /* la «captura»: gris liso, para ver qué se pinta encima */

Img dibujar(const SobreMarco& m, unsigned capas, const char* png = nullptr) {
    ImGuiIO& io = ImGui::GetIO();
    io.DisplaySize = ImVec2(m.win_w, m.win_h);
    io.DeltaTime = 1.f / 60.f;
    ImGui::NewFrame();
    vp_dibujar(&m, capas);
    ImGui::Render();
    int w = 0, h = 0;
    ss_tam(&m, &w, &h);
    Img o((size_t)w * h * 4);
    OK(ss_rasterizar(nullptr, &m, g_gris.data(), o.data()) == 0, "ss_rasterizar");
    if (png != nullptr) OK(ss_componer(&m, g_gris.data(), png) == 0, "no se escribe %s", png);
    return o;
}

const uint8_t* px(const Img& i, int w, int x, int y) { return &i[((size_t)y * w + x) * 4]; }

struct Zona {
    int n = 0, x0 = 1 << 30, y0 = 1 << 30, x1 = -1, y1 = -1;
    void mas(int x, int y) { n++, x0 = std::min(x0, x), y0 = std::min(y0, y), x1 = std::max(x1, x), y1 = std::max(y1, y); }
};
/* píxeles pintados (distintos del fondo: negro fuera de la imagen, gris dentro) en la franja izquierda, la imagen y la derecha */
void pintados(const Img& o, const SobreMarco& m, Zona z[3]) {
    const int w = (int)m.win_w, h = (int)m.win_h, ix0 = (int)m.img_x, ix1 = (int)(m.img_x + m.img_w);
    for (int y = 0; y < h; y++)
        for (int x = 0; x < w; x++) {
            const uint8_t* p = px(o, w, x, y);
            const bool img = x >= ix0 && x < ix1 && y >= (int)m.img_y && y < (int)(m.img_y + m.img_h);
            const uint8_t f = img ? 90 : 0;
            if (p[0] != f || p[1] != f || p[2] != f) z[x < ix0 ? 0 : x >= ix1 ? 2 : 1].mas(x, y);
        }
}
/* píxeles de un color exacto en x ∈ [xa, xb) */
Zona de_color(const Img& o, int w, int h, int xa, int xb, int r, int g, int b) {
    Zona z;
    for (int y = 0; y < h; y++)
        for (int x = xa; x < xb; x++) {
            const uint8_t* p = px(o, w, x, y);
            if (p[0] == r && p[1] == g && p[2] == b) z.mas(x, y);
        }
    return z;
}

/* RKO (15/11/26 12:24) — T8.3b (B): lo mismo con holgura (±24 por canal): el texto con la TTF suavizada tiene pocos píxeles del color exacto, y
 * cuántos depende de las letras (en inglés, «comp. 12 · Clon a1 h100» dejaba 2 y la prueba de abajo fallaba con el texto bien pintado). Solo
 * desde la fila ya (con holgura también casan los grises del panel de encima). */
Zona cerca_de(const Img& o, int w, int h, int xa, int xb, int r, int g, int b, int ya = 0) {
    Zona z;
    for (int y = ya; y < h; y++)
        for (int x = xa; x < xb; x++) {
            const uint8_t* p = px(o, w, x, y);
            if (std::abs(p[0] - r) <= 24 && std::abs(p[1] - g) <= 24 && std::abs(p[2] - b) <= 24) z.mas(x, y);
        }
    return z;
}

/* píxeles de tono rojo (canal 0: r > g + 80 y r > b + 80) o verde (canal 1: g > r + 80 y g > b + 50) en x ∈ [xa, xb) */
int tono(const Img& o, int w, int h, int xa, int xb, int canal) {
    int n = 0;
    for (int y = 0; y < h; y++)
        for (int x = xa; x < xb; x++) {
            const int r = px(o, w, x, y)[0], g = px(o, w, x, y)[1], b = px(o, w, x, y)[2];
            n += canal == 0 ? r > g + 80 && r > b + 80 : g > r + 80 && g > b + 50;
        }
    return n;
}

void prueba_dibujo(const std::string& dir, const char* sufijo) {
    const unsigned TODO = VISOR_CAPA_PANEL | VISOR_CAPA_HISTORIAL;
    const SobreMarco m = marco(1280, 720); /* 16:9: franjas de 160 */
    const int W = 1280, H = 720;
    const SDL_Color c1 = visor2d_color_jugador(0), c2 = visor2d_color_jugador(1), c3 = visor2d_color_jugador(2), c4 = visor2d_color_jugador(3);
    Zona z[3];

    /* el estado: el frame 320 del escenario ya está dentro (prueba_cifras llegó al final); se repite el final con 2 jugadores */
    for (int i = 0; i < SN; i++) frame_sint(i, 2, false, &F), F.frame += 5000, vp_logico(&F);

    /* con franjas: todo dentro de ellas */
    g_tarjetas = 0.f;
    const Img a = dibujar(m, TODO, (dir + "/paneles_720p" + sufijo + ".png").c_str());
    pintados(a, m, z);
    OK(z[1].n == 0, "con franjas se han pintado %d píxeles sobre la imagen (x %d-%d, y %d-%d)", z[1].n, z[1].x0, z[1].x1, z[1].y0, z[1].y1);
    OK(z[0].n > 20000 && z[2].n > 20000, "poca cosa en las franjas: %d y %d píxeles", z[0].n, z[2].n);
    OK(z[0].x0 >= 0 && z[0].x1 < 160 && z[2].x0 >= 1120 && z[2].x1 < W, "las columnas se salen de las franjas");
    /* P1 a la izquierda y P2 a la derecha (el rótulo «Pn» es una caja lisa del color del jugador) */
    OK(de_color(a, W, H, 0, 160, c1.r, c1.g, c1.b).n > 100 && de_color(a, W, H, 0, 160, c2.r, c2.g, c2.b).n == 0, "P1 no está (solo) a la izquierda");
    OK(de_color(a, W, H, 1120, W, c2.r, c2.g, c2.b).n > 100 && de_color(a, W, H, 1120, W, c1.r, c1.g, c1.b).n == 0, "P2 no está (solo) a la derecha");
    /* la ventaja: +5 de P1 en verde a la izquierda; −10 de P2 en rojo a la derecha (solo con la fuente de serie los glifos son
     * de color liso; con una TTF el borde va suavizado, pero el interior también llega) */
    OK(de_color(a, W, H, 0, 160, 112, 255, 136).n > 20, "la ventaja + de P1 no sale en verde");
    OK(de_color(a, W, H, 1120, W, 255, 96, 96).n > 20, "la ventaja − de P2 no sale en rojo");
    OK(de_color(a, W, H, 0, 160, 255, 96, 96).n == 0 && de_color(a, W, H, 1120, W, 112, 255, 136).n == 0, "los colores de la ventaja, cambiados de lado");

    /* en pausa, lo mismo */
    SobreMarco mp = m;
    mp.pausado = 1;
    OK(dibujar(mp, TODO) == a, "en pausa el dibujo cambia");

    /* las tarjetas del mando: 100 px abajo quedan libres */
    g_tarjetas = 100.f;
    const Img t = dibujar(m, TODO);
    Zona zt[3];
    pintados(t, m, zt);
    OK(zt[0].n > 0 && zt[2].n > 0 && zt[0].y1 < H - 100 && zt[2].y1 < H - 100, "se pisa la zona de las tarjetas: hasta y = %d y %d (límite %d)", zt[0].y1,
       zt[2].y1, H - 100);
    g_tarjetas = 0.f;

    /* capas */
    const Img solo_p = dibujar(m, VISOR_CAPA_PANEL), solo_h = dibujar(m, VISOR_CAPA_HISTORIAL);
    Zona zp[3], zh[3];
    pintados(solo_p, m, zp), pintados(solo_h, m, zh);
    OK(zp[0].n > 0 && zh[0].n > 0 && zp[0].n < z[0].n + 100000 && solo_p != a && solo_h != a && solo_p != solo_h, "las capas no se distinguen");
    OK(zp[0].y1 < 720 * 3 / 4, "solo el panel: llega hasta y = %d", zp[0].y1);
    OK(zh[0].y0 < 20 && zh[0].y1 > 300, "solo el historial: ocupa y %d-%d (tendría que empezar arriba y ser largo)", zh[0].y0, zh[0].y1);
    for (unsigned capas : {0u, (unsigned)VISOR_CAPA_CAJAS}) {
        Zona zn[3];
        pintados(dibujar(m, capas), m, zn);
        OK(zn[0].n + zn[1].n + zn[2].n == 0, "con las capas %u se pinta algo", capas);
    }

    /* sin franjas (ventana 4:3 de 960×720) con el panel de T7.21a (compacto_43 = 0): sobre la imagen, a los lados, bajo el HUD del
     * juego y semitransparente */
    EntrenoOpciones* eo = eo_mutables();
    const SobreMarco m43 = marco(960, 720);
    eo->compacto_43 = 0;
    const Img s = dibujar(m43, TODO, (dir + "/paneles_43" + sufijo + ".png").c_str());
    eo->compacto_43 = 1;
    Zona zs[3];
    pintados(s, m43, zs);
    OK(zs[0].n == 0 && zs[2].n == 0 && zs[1].n > 20000, "sin franjas: %d píxeles sobre la imagen", zs[1].n);
    OK(zs[1].y0 >= 180, "sin franjas: se pinta desde y = %d, encima del HUD del juego (hasta 180)", zs[1].y0);
    {
        int centro = 0;
        for (int y = 0; y < 720; y++)
            for (int x = 160; x < 800; x++) centro += px(s, 960, x, y)[0] != 90;
        OK(centro == 0, "sin franjas: %d píxeles pintados en el centro de la imagen", centro);
        OK(zs[1].x0 >= 0 && zs[1].x1 < 960, "sin franjas: se sale de la imagen");
        OK(de_color(s, 960, 720, 0, 160, c1.r, c1.g, c1.b).n > 50 && de_color(s, 960, 720, 800, 960, c2.r, c2.g, c2.b).n > 50, "sin franjas: P1 izquierda, P2 derecha");
        /* el fondo deja ver la imagen: ni el gris de la captura (90) ni el color del fondo (8): algo entre medias */
        int entre = 0;
        for (int y = 200; y < 600; y++) {
            const uint8_t* p = px(s, 960, 3, y);
            entre += p[0] > 12 && p[0] < 60 && p[0] == p[1];
        }
        OK(entre > 100, "sin franjas: el fondo del panel no es semitransparente (%d)", entre);
    }

    /* 4 jugadores, como el HUD del juego (1P 2P | 3P 4P): P2 debajo de P1 a la izquierda; P4 debajo de P3 a la derecha
     * (RKO (12/11/26 20:49) — T7.21b, sesión con el usuario; antes P1/P3 y P2/P4) */
    for (int i = 0; i < SN; i++) frame_sint(i, 4, false, &F), F.frame += 10000, vp_logico(&F);
    const Img q = dibujar(m, TODO, (dir + "/paneles_4j" + sufijo + ".png").c_str());
    {
        const Zona p1 = de_color(q, W, H, 0, 160, c1.r, c1.g, c1.b), p2 = de_color(q, W, H, 0, 160, c2.r, c2.g, c2.b);
        const Zona p3 = de_color(q, W, H, 1120, W, c3.r, c3.g, c3.b), p4 = de_color(q, W, H, 1120, W, c4.r, c4.g, c4.b);
        OK(p1.n > 50 && p3.n > 50 && p2.n > 50 && p4.n > 50, "4 jugadores: falta alguno (%d %d %d %d)", p1.n, p2.n, p3.n, p4.n);
        OK(p1.y1 < p2.y0 && p3.y1 < p4.y0, "4 jugadores: P2 y P4 no van debajo (P1 hasta %d, P2 desde %d; P3 hasta %d, P4 desde %d)", p1.y1, p2.y0,
           p3.y1, p4.y0);
        OK(de_color(q, W, H, 0, 160, c3.r, c3.g, c3.b).n == 0 && de_color(q, W, H, 0, 160, c4.r, c4.g, c4.b).n == 0, "4 jugadores: P3 o P4 a la izquierda");
        Zona zq[3];
        pintados(q, m, zq);
        OK(zq[1].n == 0, "4 jugadores: %d píxeles sobre la imagen", zq[1].n);
    }
    eo->compacto_43 = 0;
    dibujar(m43, TODO, (dir + "/paneles_4j_43" + sufijo + ".png").c_str());
    eo->compacto_43 = 1;

    /* 6. el modo compacto con 4 jugadores (sigue el estado de arriba): P2 debajo de P1, P4 debajo de P3 (como el HUD), todo arriba */
    {
        const Img cq = dibujar(m43, TODO, (dir + "/paneles_4j_compacto" + sufijo + ".png").c_str());
        const Zona p1 = de_color(cq, 960, 720, 0, 480, c1.r, c1.g, c1.b), p2 = de_color(cq, 960, 720, 0, 480, c2.r, c2.g, c2.b);
        const Zona p3 = de_color(cq, 960, 720, 480, 960, c3.r, c3.g, c3.b), p4 = de_color(cq, 960, 720, 480, 960, c4.r, c4.g, c4.b);
        OK(p1.n > 30 && p2.n > 30 && p3.n > 30 && p4.n > 30, "compacto, 4 jugadores: falta alguno (%d %d %d %d)", p1.n, p2.n, p3.n, p4.n);
        OK(p1.y1 < p2.y0 && p3.y1 < p4.y0, "compacto, 4 jugadores: P2 y P4 no van debajo (P1 hasta %d, P2 desde %d; P3 hasta %d, P4 desde %d)",
           p1.y1, p2.y0, p3.y1, p4.y0);
        Zona zc[3];
        pintados(cq, m43, zc);
        OK(zc[1].y0 >= 168 && zc[1].y1 < 360, "compacto, 4 jugadores: ocupa y %d-%d (desde 168 y en la mitad de arriba)", zc[1].y0, zc[1].y1);
        /* con la pausa del port, el panel entero (el de T7.21a) */
        SobreMarco mp43 = m43;
        mp43.pausado = 1;
        const Img pausa = dibujar(mp43, TODO);
        eo->compacto_43 = 0;
        OK(pausa == dibujar(m43, TODO), "compacto: en la pausa del port no sale el panel entero");
        eo->compacto_43 = 1;
    }

    /* 2 jugadores y un acompañante (hueco 11: lado derecho), al pie; 7. oculto por defecto */
    for (int i = 0; i < SN; i++) frame_sint(i, 2, true, &F), F.frame += 15000, vp_logico(&F);
    {
        const SDL_Color ca = visor2d_color_jugador(11);
        const Img sin = dibujar(m, TODO);
        OK(de_color(sin, W, H, 0, W, ca.r, ca.g, ca.b).n == 0, "el acompañante se ve con acompanantes = 0 (%d píxeles)",
           de_color(sin, W, H, 0, W, ca.r, ca.g, ca.b).n);
        eo->acompanantes = 1;
        const Img ac = dibujar(m, TODO, (dir + "/paneles_acomp" + sufijo + ".png").c_str());
        /* T8.3b (B): el color exacto, nunca por encima de y = 600; y algo de él (con holgura) al pie */
        const Zona za = de_color(ac, W, H, 1120, W, ca.r, ca.g, ca.b), zp = cerca_de(ac, W, H, 1120, W, ca.r, ca.g, ca.b, 601);
        OK(za.n > 0 && za.y0 > 600 && zp.n > 10 && de_color(ac, W, H, 0, 160, ca.r, ca.g, ca.b).n == 0,
           "el acompañante: %d píxeles desde y = %d (%d con holgura al pie)", za.n, za.y0, zp.n);
        const Img acc = dibujar(m43, TODO, (dir + "/paneles_acomp_compacto" + sufijo + ".png").c_str());
        const Zona zac = de_color(acc, 960, 720, 480, 960, ca.r, ca.g, ca.b);
        OK(zac.n > 10 && zac.y0 > 168 && zac.y1 < 360 && de_color(acc, 960, 720, 0, 480, ca.r, ca.g, ca.b).n == 0,
           "el acompañante en compacto: %d píxeles en y %d-%d", zac.n, zac.y0, zac.y1);
        eo->acompanantes = 0;
    }

    /* 6. el modo compacto con 2 jugadores (el estado del final del escenario: +5 de P1 en golpe, −10 de P2 en bloqueo) */
    for (int i = 0; i < SN; i++) frame_sint(i, 2, false, &F), F.frame += 17000, vp_logico(&F);
    {
        const Img cc = dibujar(m43, TODO, (dir + "/paneles_compacto" + sufijo + ".png").c_str());
        Zona zc[3];
        pintados(cc, m43, zc);
        OK(zc[1].n > 2000 && zc[1].y0 >= 168 && zc[1].y1 < 300, "compacto: %d píxeles en y %d-%d (desde 168, poco alto)", zc[1].n, zc[1].y0, zc[1].y1);
        int centro = 0;
        for (int y = 0; y < 720; y++)
            for (int x = 400; x < 560; x++) centro += px(cc, 960, x, y)[0] != 90;
        OK(centro == 0, "compacto: %d píxeles pintados en el centro de la imagen", centro);
        OK(de_color(cc, 960, 720, 0, 480, c1.r, c1.g, c1.b).n > 30 && de_color(cc, 960, 720, 480, 960, c2.r, c2.g, c2.b).n > 30 &&
               de_color(cc, 960, 720, 0, 480, c2.r, c2.g, c2.b).n == 0 && de_color(cc, 960, 720, 480, 960, c1.r, c1.g, c1.b).n == 0,
           "compacto: P1 izquierda, P2 derecha");
        /* (a este tamaño, y con la fuente de serie ampliada, casi ningún píxel del glifo sale con el color exacto: se cuentan los de
         * ese tono; a la izquierda no hay otro verde, a la derecha no hay otro rojo: el historial de P2 no lleva B) */
        OK(tono(cc, 960, 720, 0, 480, 1) > 10 && tono(cc, 960, 720, 480, 960, 0) > 10, "compacto: la ventaja + de P1 en verde (%d) y la − de P2 en rojo (%d)",
           tono(cc, 960, 720, 0, 480, 1), tono(cc, 960, 720, 480, 960, 0));
        /* con franjas, compacto_43 no cambia nada */
        const Img f1 = dibujar(m, TODO);
        eo->compacto_43 = 0;
        OK(f1 == dibujar(m, TODO), "con franjas compacto_43 cambia el dibujo");
        eo->compacto_43 = 1;
        /* 8. escala_panel agranda la línea; otro color de P1 llega a la imagen */
        eo->escala_panel = 1.4f;
        Zona zg[3];
        pintados(dibujar(m43, TODO, (dir + "/paneles_compacto_grande" + sufijo + ".png").c_str()), m43, zg);
        /* (con la fuente de serie los tamaños del texto van a múltiplos de 13 px: crece menos que 1,4²) */
        OK(zg[1].n > zc[1].n * 5 / 4 && zg[1].y0 >= 168, "escala_panel 1,4: %d píxeles frente a %d", zg[1].n, zc[1].n);
        eo->escala_panel = 1.f;
        const EoColor antes = eo->jugador[0];
        eo->jugador[0] = EoColor{255, 0, 255, 255};
        const Img mg = dibujar(m, TODO);
        OK(de_color(mg, W, H, 0, 160, 255, 0, 255).n > 100 && de_color(mg, W, H, 0, 160, c1.r, c1.g, c1.b).n == 0, "el color de P1 de las opciones");
        eo->jugador[0] = antes;
        /* con el menú de pausa del juego abierto: nada sobre la imagen (ni compacto ni la columna); en la franja, igual que sin él */
        g_menu = 1;
        Zona zm[3];
        pintados(dibujar(m43, TODO), m43, zm);
        OK(zm[1].n == 0, "con el menú del juego se pinta sobre la imagen (%d píxeles)", zm[1].n);
        OK(dibujar(m, TODO) == f1, "con el menú del juego cambia lo de las franjas");
        eo->ocultar_con_menus = 0;
        pintados(dibujar(m43, TODO), m43, zm);
        OK(zm[1].n == zc[1].n, "con ocultar_con_menus = 0 se pinta igual (%d frente a %d)", zm[1].n, zc[1].n);
        eo->ocultar_con_menus = 1;
        g_menu = 0;
        /* solo el historial, en compacto: la fila de entradas al lado del rótulo */
        Zona zh2[3];
        pintados(dibujar(m43, VISOR_CAPA_HISTORIAL, (dir + "/paneles_compacto_hist" + sufijo + ".png").c_str()), m43, zh2);
        OK(zh2[1].n > 300 && zh2[1].y0 >= 168 && zh2[1].y1 < 240, "compacto, solo el historial: %d píxeles en y %d-%d", zh2[1].n, zh2[1].y0, zh2[1].y1);

        /* RKO (13/11/26 07:39) — T7.22b (C): 10. la imagen 16:9 a 1280×720 (sin franjas; HUD en x 160-1120) */
        SobreMarco a = m;
        a.img_x = 0.f, a.img_y = 0.f, a.img_w = 1280.f, a.img_h = 720.f;
        OK(sm_ancha(&a) && !sm_ancha(&m) && !sm_ancha(&m43), "sm_ancha");
        const auto pintado = [&](const Img& o, int xa, int xb) { /* píxeles distintos del gris del fondo en x ∈ [xa, xb) */
            int n = 0;
            for (int y = 0; y < H; y++)
                for (int x = xa; x < xb; x++) n += px(o, W, x, y)[0] != 90 || px(o, W, x, y)[1] != 90 || px(o, W, x, y)[2] != 90;
            return n;
        };
        const Img a1 = dibujar(a, TODO, (dir + "/paneles_169_compacto" + sufijo + ".png").c_str());
        OK(pintado(a1, 0, 160) == 0 && pintado(a1, 1120, W) == 0, "16:9 compacto: se pinta en las bandas (%d y %d)", pintado(a1, 0, 160),
           pintado(a1, 1120, W));
        bool igual = pintado(a1, 160, 1120) > 2000;
        for (int y = 0; y < H && igual; y++) igual = std::memcmp(px(a1, W, 160, y), px(cc, 960, 0, y), 960 * 4) == 0;
        OK(igual, "16:9 compacto: no es el dibujo de la ventana 4:3 desplazado al 4:3 central");
        SobreMarco ap = a;
        ap.pausado = 1;
        const Img a2 = dibujar(ap, TODO, (dir + "/paneles_169_pausa" + sufijo + ".png").c_str());
        OK(pintado(a2, 160, 1120) == 0, "16:9 en pausa: %d píxeles en el 4:3 central", pintado(a2, 160, 1120));
        OK(pintado(a2, 0, 160) > 20000 && pintado(a2, 1120, W) > 20000, "16:9 en pausa: poca cosa en las bandas (%d y %d)", pintado(a2, 0, 160),
           pintado(a2, 1120, W));
        OK(de_color(a2, W, H, 0, 160, c1.r, c1.g, c1.b).n > 100 && de_color(a2, W, H, 0, 160, c2.r, c2.g, c2.b).n == 0 &&
               de_color(a2, W, H, 1120, W, c2.r, c2.g, c2.b).n > 100 && de_color(a2, W, H, 1120, W, c1.r, c1.g, c1.b).n == 0,
           "16:9 en pausa: P1 en la banda izquierda y P2 en la derecha");
        int gris = 0; /* semitransparente: el gris del fondo se mezcla (ni negro opaco de franja ni gris intacto) */
        for (int y = 300; y < 400; y++)
            for (int x = 20; x < 140; x++) gris += px(a2, W, x, y)[0] > 20 && px(a2, W, x, y)[0] < 90;
        OK(gris > 100, "16:9 en pausa: el fondo de la columna no es semitransparente (%d)", gris);
        eo->compacto_43 = 0;
        OK(dibujar(a, TODO) == a2, "16:9 con compacto_43 = 0: no es la columna de la banda");
        eo->compacto_43 = 1;
        g_menu = 1;
        OK(pintado(dibujar(a, TODO), 0, W) == 0, "16:9 con el menú del juego: el compacto se pinta");
        OK(dibujar(ap, TODO) == a2, "16:9 con el menú del juego: la columna de la banda cambia");
        g_menu = 0;
        /* RKO (13/11/26 21:05) — T7.24a (A): 11. el marcador estirado (hud_estirado): el HUD ocupa la imagen entera → jugando, el compacto va pegado a
         * los bordes de la imagen (en las antiguas bandas); en la pausa, la columna va sobre la imagen bajo el HUD (no hay bandas libres) */
        SobreMarco ae = a;
        ae.hud_estirado = 1;
        const Img e1 = dibujar(ae, TODO, (dir + "/paneles_169_estirado" + sufijo + ".png").c_str());
        OK(pintado(e1, 0, 160) > 1000 && pintado(e1, 1120, W) > 1000, "estirado: el compacto no llega a los bordes (%d y %d)",
           pintado(e1, 0, 160), pintado(e1, 1120, W));
        OK(de_color(e1, W, H, 0, 640, c1.r, c1.g, c1.b).n > 50 && de_color(e1, W, H, 640, W, c2.r, c2.g, c2.b).n > 50,
           "estirado: P1 a la izquierda y P2 a la derecha");
        OK(!(e1 == a1), "estirado: el compacto es el del HUD centrado");
        SobreMarco aep = ae;
        aep.pausado = 1;
        const Img e2 = dibujar(aep, TODO, (dir + "/paneles_169_estirado_pausa" + sufijo + ".png").c_str());
        OK(!(e2 == a2), "estirado en pausa: la columna sigue en la banda (taparía las barras estiradas)");
        int arriba = 0; /* nada encima de y = 120 lógicos (180 px): ahí van las barras estiradas */
        for (int y = 0; y < 170; y++)
            for (int x = 0; x < W; x++) arriba += px(e2, W, x, y)[0] != 90 || px(e2, W, x, y)[1] != 90 || px(e2, W, x, y)[2] != 90;
        OK(arriba == 0, "estirado en pausa: %d píxeles sobre las barras del HUD", arriba);
    }

    /* sin combate: nada */
    std::memset(&F, 0, sizeof F);
    F.frame = 30000, F.escena = 3;
    vp_logico(&F);
    Zona zn[3];
    pintados(dibujar(m, TODO), m, zn);
    OK(zn[0].n + zn[1].n + zn[2].n == 0, "sin combate se pinta algo");
    VpCifras c;
    OK(vp_cifras(0, &c) == 0, "sin combate no hay cifras");
}

void prueba_coste() {
    const SobreMarco m = marco(1280, 720);
    ImGuiIO& io = ImGui::GetIO();
    io.DisplaySize = ImVec2(m.win_w, m.win_h);
    for (int n : {2, 4}) {
        double t_log = 0, t_dib = 0;
        int vueltas = 0;
        for (int r = 0; r < 5; r++)
            for (int i = 0; i < SN; i++, vueltas++) {
                frame_sint(i, n, false, &F);
                F.frame += 40000u + (uint32_t)(n * 100000 + r * 1000);
                auto t0 = std::chrono::steady_clock::now();
                vp_logico(&F);
                auto t1 = std::chrono::steady_clock::now();
                ImGui::NewFrame();
                auto t2 = std::chrono::steady_clock::now();
                vp_dibujar(&m, VISOR_CAPA_PANEL | VISOR_CAPA_HISTORIAL);
                auto t3 = std::chrono::steady_clock::now();
                ImGui::Render();
                t_log += std::chrono::duration<double, std::micro>(t1 - t0).count();
                t_dib += std::chrono::duration<double, std::micro>(t3 - t2).count();
            }
        std::printf("visor_paneles: coste con %d jugadores: vp_logico %.2f µs, vp_dibujar %.2f µs por frame (%d frames)\n", n, t_log / vueltas,
                    t_dib / vueltas, vueltas);
    }
}

} // namespace

int main(int argc, char** argv) {
    if (argc < 2) {
        std::fprintf(stderr, "uso: test_visor_paneles DIR\n");
        return 2;
    }
    const std::string dir = argv[1];
    mkdir(dir.c_str(), 0777);

    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO();
    io.IniFilename = nullptr, io.LogFilename = nullptr;
    io.Fonts->AddFontDefault();
    /* una TTF del sistema, si la hay, solo para las muestras (como hará la interfaz); la prueba no depende de ella */
    ImFont* ttf = nullptr;
    for (const char* r : {"/usr/share/fonts/liberation/LiberationSans-Regular.ttf", "/usr/share/fonts/TTF/DejaVuSans.ttf",
                          "/usr/share/fonts/noto/NotoSans-Regular.ttf", "/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf"}) {
        struct stat st;
        if (stat(r, &st) == 0 && (ttf = io.Fonts->AddFontFromFileTTF(r, 30.f)) != nullptr) {
            std::printf("visor_paneles: muestras también con %s\n", r);
            break;
        }
    }
    unsigned char* atlas = nullptr;
    int aw = 0, ah = 0;
    io.Fonts->GetTexDataAsRGBA32(&atlas, &aw, &ah);
    io.Fonts->SetTexID((ImTextureID)1);
    io.BackendFlags |= ImGuiBackendFlags_RendererHasVtxOffset;

    g_gris.assign(640 * 480 * 4, 90);
    {   /* antes de ningún frame lógico no se pinta nada */
        const SobreMarco m = marco(1280, 720);
        io.DisplaySize = ImVec2(m.win_w, m.win_h);
        ImGui::NewFrame();
        vp_dibujar(&m, VISOR_CAPA_TODAS);
        vp_dibujar(nullptr, VISOR_CAPA_TODAS);
        ImGui::Render();
        OK(ImGui::GetDrawData()->TotalVtxCount == 0, "se dibuja antes del primer vp_logico");
    }
    escenario();
    prueba_cifras();
    prueba_dibujo(dir, "");
    if (ttf != nullptr) {
        g_fuente = ttf;
        const int antes = fallos;
        prueba_dibujo(dir, "_ttf");
        if (fallos != antes) std::fprintf(stderr, "(los fallos de arriba, con la fuente TTF del sistema)\n");
        g_fuente = nullptr;
    }
    /* RKO (15/11/26 12:23) — T8.3b (B): lo mismo en inglés (mismos sitios y anchos: que el inglés quepa donde cabía el español; deja *_en.png) */
    tx_idioma(Idioma::en);
    {
        const int antes = fallos;
        prueba_dibujo(dir, "_en");
        if (ttf != nullptr) g_fuente = ttf, prueba_dibujo(dir, "_ttf_en"), g_fuente = nullptr;
        if (fallos != antes) std::fprintf(stderr, "(los fallos de arriba, en inglés)\n");
    }
    tx_idioma(Idioma::es);
    prueba_coste();
    ImGui::DestroyContext();
    std::printf("visor_paneles: %d pruebas, %d fallos (PNG en %s)\n", pruebas, fallos, dir.c_str());
    return fallos ? 1 : 0;
}
