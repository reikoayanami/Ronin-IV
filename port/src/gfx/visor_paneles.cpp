/* RKO (11/11/26 19:57) — T7.21a (C): el panel de estado y frame data y el historial de entrada SOBRE la imagen del juego (sobre.h, «C:
 * visor_paneles.cpp»; ADR 006 puntos 16 y 20; docs/f7/mando.md §4.4). Lo mismo que enseña el visor 2D (port/src/visor/visor2d.c),
 * dibujado con ImGui encima de la ventana del juego y con otro diseño: el usuario pidió en T7.12 «diseño legible y con contraste
 * cuando haya imagen».
 *
 * DATOS. Los del visor 2D, sin otra lógica: el VisorFrame de cada frame lógico (visor_leer, que hace B y entrega en vp_logico), la
 * frame data en vivo (visor_fd_paso / visor_fd_ultimo: las reglas de tools/framedata/framedata.py) y el historial de entrada
 * (visor_hist_paso / visor_hist_nota). Las líneas pequeñas del panel son, literalmente, las de visor2d_panel. Aquí solo se elige
 * qué va grande y dónde. SOLO LECTURA: nada de esto toca la RAM de consola, el tiempo virtual ni el EFB (se pinta con ImGui, en la
 * pasada de la superficie); vp_logico corre en el gancho del mando y vp_dibujar en va_frame, los dos en la pila del host.
 *
 * DISEÑO (constantes abajo, para afinarlas en la sesión con el usuario). Una columna por lado: P1 (y P3 debajo) a la izquierda, P2
 * (y P4) a la derecha. Si la ventana es más ancha que la imagen 4:3 y la franja negra da para el panel (en 16:9 mide 106,7 píxeles
 * lógicos y el panel 104), la columna va DENTRO de la franja, de arriba abajo, y no tapa nada del juego; si no (ventana 4:3), encima
 * de la imagen, pegada al lado, por debajo de las barras de vida del juego y con fondo oscuro semitransparente. Nunca baja hasta
 * las tarjetas del mando (sm_tarjetas_alto, de B). En cada columna y por jugador:
 *   - el PANEL: cabecera (Pn + nombre, color del jugador), barras de vida, guardia y chakra con su cifra, el rótulo LIBRE / NO LIBRE
 *     y el hitstun y el blockstun (los del último golpe recibido, como en el visor 2D); el ÚLTIMO MOVIMIENTO en grande: la notación
 *     numérica y la ventaja (verde si es +, rojo si es −), si es en golpe o en bloqueo y el daño, y tres celdas con arranque, activos y
 *     recuperación; y, en pequeño, lo secundario: las líneas de visor2d_panel de la acción, la caja y la posición;
 *   - el HISTORIAL de entrada: una columna con lo más reciente arriba, los frames que duró cada entrada y su notación numérica
 *     (dirección 1-9 + botones, cada botón de su color), como en los juegos de lucha.
 * Con dos jugadores en un lado (4 jugadores) o sobre la imagen, el panel va en modo compacto (sin lo secundario) y los historiales
 * se reparten lo que queda. Los acompañantes (huecos 4-11: clones, marionetas…) van en una línea pequeña cada uno, al pie de la columna.
 * Todo se mide en «píxeles lógicos» (los de la imagen de 640×480) y se multiplica por la escala del panel: m->ui en general; algo
 * menos si la franja es más estrecha que el panel. El texto usa la fuente de la interfaz (iz_fuente(), de
 * B: una TTF del sistema) y, si no la hay, la de serie de ImGui (ProggyClean, mapa de bits de 13 px: sus tamaños se redondean a
 * múltiplos enteros para que no salga borrosa).
 *
 * PRUEBAS: port/tests/test_visor_paneles.cpp (las cifras frente a visor2d_panel, el sitio de cada cosa y las capas, con
 * ss_rasterizar) y, con el juego, SCON4_VENTANA_PANEL_TSV frente a SCON4_FRAMEDATA (build/t721/c/).
 *
 * RKO (12/11/26 18:41) — T7.21b (C): lo pendiente del visor (contrato: entreno.h; decisiones del usuario del 12/11/26).
 *  - LAS OPCIONES (eo_opciones(), en cada vp_dibujar): el color de P1-P4 (cabecera, bordes, historial; su a multiplica la
 *    opacidad), escala_panel (multiplica el tamaño de todo: panel, historial y línea compacta), acompanantes y compacto_43.
 *  - MODO COMPACTO EN 4:3 (compacto_43 = 1, por defecto): en un lado sin franja (la ventana no es más ancha que la imagen) y con el
 *    port SIN pausa, en vez de la columna sobre la imagen va UNA LÍNEA por jugador justo debajo de las barras de vida del juego
 *    (HUD_COMPACTO): el jugador, la notación del último movimiento, la ventaja en color y arranque / activos / recuperación (las
 *    mismas cifras: VpCifras); con la capa del historial, debajo, las últimas entradas en fila (la más reciente a la izquierda).
 *    P1 (y P3 debajo) a la izquierda, P2 (y P4) a la derecha, pegadas al borde de la imagen. En la pausa del port, el panel
 *    entero de T7.21a (la columna sobre la imagen). Con franjas, nada cambia.
 *  - ACOMPAÑANTES (huecos 4-11: clones, marionetas, compañeros que esperan): ocultos por defecto; con acompanantes = 1, una línea
 *    pequeña cada uno con la etiqueta «acomp. N · nombre» (N = hueco + 1; no «PN», que parece un jugador).
 *  - RKO (12/11/26 18:52) — T7.21b (C): CON EL MENÚ DE PAUSA DEL JUEGO abierto en la imagen (vs_menu_juego, de visor_sobre.cpp) y ocultar_con_menus,
 *    lo que va SOBRE la imagen (la columna o el modo compacto) no se pinta: tapaba el texto del menú del entrenamiento; en la franja
 *    sigue (no tapa nada). Decisión de C, para la sesión con el usuario (el contrato solo pedía cajas y esferas).
 *
 * RKO (13/11/26 07:29) — T7.22b (C): LA IMAGEN 16:9 (sobre.h: sm_ancha, sm_hud). La imagen ocupa todo el ancho de una ventana 16:9 (sin franjas) y
 * el HUD del juego queda en su 4:3 central; a los lados quedan dos BANDAS de escenario (106,7 píxeles lógicos cada una, lo que medía
 * la franja de una ventana 16:9 con la imagen 4:3). Decisión de C (para la sesión con el usuario, que dijo en T7.21a «si se ensancha
 * la imagen, los paneles ya no caben en franjas: habrá que reducirlos»):
 *  - jugando (sin la pausa del port) y con compacto_43 (por defecto): el MODO COMPACTO, igual que en la ventana 4:3 pero alineado con
 *    el 4:3 central (debajo de las barras de vida de cada lado, como en 4:3), sin tapar las bandas: lo que se gana a los lados se ve;
 *  - en la pausa del port (o con compacto_43 = no): la COLUMNA entera dentro de cada banda, como en una franja (de arriba abajo y
 *    ajustada a su ancho), pero con el fondo semitransparente porque va sobre el escenario; con el menú de pausa del juego, sigue
 *    (el menú del juego cae en el 4:3 central).
 *  Con una ventana más ancha que la imagen 16:9 (21:9) vuelve a haber franjas: la columna va en ellas, como siempre. */
extern "C" { /* estas dos cabeceras de C no traen su extern "C" */
#include "os/visor_data.h"
#include "os/visor_fd.h"
}

#include "entreno.h" /* eo_opciones (T7.21b) */
#include "sobre.h"
#include "textos.h" /* RKO (15/11/26 12:16) — T8.3b (B): tx(): el panel en español o en inglés */
#include "visor2d.h" /* capas, VisorHist, visor_hist_*, visor2d_panel, visor2d_chakra_pct y los colores de los jugadores */

#include <imgui.h>

#include <algorithm>
#include <cfloat>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <initializer_list>

namespace {

/* ------------------------------------------------------------------ medidas (píxeles lógicos de 640×480) ---- */
constexpr float ANCHO = 104.f;        /* ancho del panel (la franja de una ventana 16:9 mide 106,7) */
constexpr float MARGEN = 1.3f;        /* del panel al borde de la franja o de la imagen */
constexpr float FRANJA_MIN = 80.f;    /* franja más estrecha que aún aloja la columna (encogida); por debajo, sobre la imagen */
constexpr float HUD_ALTO = 120.f;     /* sobre la imagen: la columna empieza debajo de las barras de vida y chakra del juego */
constexpr float ESCALA_SOBRE = 1.0f;  /* sobre la imagen, respecto a m->ui (menos de 1 tapa menos, pero el texto pequeño ya no se lee) */
constexpr float PAD = 4.f;            /* relleno interior de cada caja */
constexpr float SEP = 3.f;            /* entre cajas y entre bloques de una caja */
constexpr float T_PEQ = 7.5f;         /* texto pequeño: etiquetas y lo secundario */
constexpr float T_NORMAL = 10.f;      /* texto normal: cabecera, rótulo de estado, frames del historial */
constexpr float T_MEDIO = 13.f;       /* cifras de las celdas y notación del historial */
constexpr float T_GRANDE = 20.f;      /* la notación del último movimiento y su ventaja */
constexpr float TEXTO_MIN_PX = 9.f;   /* ningún texto por debajo de estos píxeles reales */
constexpr float BARRA_ALTO = 3.5f;    /* barras de vida, guardia y chakra */
constexpr float REDONDEO = 3.f;       /* esquinas de las cajas */
constexpr int SEC_LINEAS = 7;         /* líneas reservadas para lo secundario (así el panel no cambia de alto) */
constexpr int HIST_FILAS_MIN = 3;     /* con menos sitio que esto, el historial no se pinta */
constexpr int HIST_FILAS_MAX = VISOR_HIST_N; /* las que guarda el historial (32) */
constexpr int HIST_FILAS_SOBRE = 10;  /* sobre la imagen, como mucho estas (y solo las que haya: que tape lo justo) */
/* RKO (12/11/26 18:41) — T7.21b (C): el modo compacto en 4:3 */
constexpr float HUD_COMPACTO = 112.f; /* la primera línea compacta empieza aquí: debajo de las barras de vida y los retratos (2 y 4 jugadores) */
constexpr int HIST_COMPACTO = 8;      /* entradas del historial en la línea compacta, como mucho (y las que quepan) */

/* ------------------------------------------------------------------ colores ---- */
constexpr ImU32 COL_FONDO_FRANJA = IM_COL32(18, 18, 24, 255); /* en la franja negra: opaco */
constexpr ImU32 COL_FONDO_SOBRE = IM_COL32(8, 8, 12, 200);    /* sobre la imagen: oscuro, deja ver algo */
constexpr ImU32 COL_TEXTO = IM_COL32(240, 240, 240, 255);
constexpr ImU32 COL_TENUE = IM_COL32(168, 168, 180, 255);
constexpr ImU32 COL_OSCURO = IM_COL32(12, 12, 16, 255);       /* texto sobre un rótulo de color */
constexpr ImU32 COL_CELDA = IM_COL32(255, 255, 255, 22);      /* fondo de las celdas de cifras */
constexpr ImU32 COL_BARRA_FONDO = IM_COL32(58, 58, 68, 255);
constexpr ImU32 COL_VIDA = IM_COL32(96, 224, 112, 255);
constexpr ImU32 COL_VIDA_MEDIA = IM_COL32(240, 208, 64, 255); /* por debajo de la mitad */
constexpr ImU32 COL_VIDA_BAJA = IM_COL32(240, 80, 72, 255);   /* por debajo de un cuarto */
constexpr ImU32 COL_GUARDIA = IM_COL32(255, 176, 64, 255);
constexpr ImU32 COL_CHAKRA = IM_COL32(72, 176, 255, 255);
constexpr ImU32 COL_LIBRE = IM_COL32(96, 224, 128, 255);
constexpr ImU32 COL_NO_LIBRE = IM_COL32(255, 168, 56, 255);
constexpr ImU32 COL_MAS = IM_COL32(112, 255, 136, 255);       /* ventaja positiva */
constexpr ImU32 COL_MENOS = IM_COL32(255, 96, 96, 255);       /* ventaja negativa */
constexpr ImU32 COL_EN_CURSO = IM_COL32(255, 208, 96, 255);
/* botones en el historial, con los colores del mando de GameCube */
constexpr ImU32 COL_BOTON_A = IM_COL32(64, 224, 152, 255);
constexpr ImU32 COL_BOTON_B = IM_COL32(255, 88, 88, 255);
constexpr ImU32 COL_BOTON_XY = IM_COL32(224, 224, 232, 255);
constexpr ImU32 COL_BOTON_Z = IM_COL32(176, 128, 255, 255);
constexpr ImU32 COL_BOTON_LR = IM_COL32(184, 184, 196, 255);
constexpr float BORDE_ALFA = 0.85f;      /* del borde de cada caja, con el color del jugador */
constexpr float HIST_ALFA_MIN = 0.55f;   /* las entradas viejas del historial se apagan hasta aquí */

/* ------------------------------------------------------------------ estado ---- */
struct Coste {
    uint64_t n = 0;
    double suma = 0, max = 0; /* µs */
};
struct Estado {
    VisorFrame f;                 /* el último frame lógico (solo los luchadores válidos están copiados) */
    bool hay = false, iniciado = false, medir = false;
    VisorFd* fd = nullptr;
    VisorHist hist[VISOR_NSLOT];
    FILE* tsv = nullptr;          /* SCON4_VENTANA_PANEL_TSV */
    Coste c_logico, c_dibujar;
};
Estado E;

double ahora_us() {
    return std::chrono::duration<double, std::micro>(std::chrono::steady_clock::now().time_since_epoch()).count();
}
void anotar(Coste& c, double us) {
    c.n++, c.suma += us;
    if (us > c.max) c.max = us;
}

void al_salir() {
    if (E.tsv != nullptr) std::fclose(E.tsv), E.tsv = nullptr;
    if (E.medir)
        std::fprintf(stderr, "scon4: paneles: vp_logico %.2f µs de media (máx. %.1f, %llu llamadas); vp_dibujar %.2f µs de media (máx. %.1f, "
                             "%llu llamadas)\n",
                     E.c_logico.n ? E.c_logico.suma / (double)E.c_logico.n : 0.0, E.c_logico.max, (unsigned long long)E.c_logico.n,
                     E.c_dibujar.n ? E.c_dibujar.suma / (double)E.c_dibujar.n : 0.0, E.c_dibujar.max, (unsigned long long)E.c_dibujar.n);
}

void iniciar() {
    E.iniciado = true;
    E.fd = visor_fd_nuevo();
    const char* v = std::getenv("SCON4_VENTANA_PANEL_COSTE");
    E.medir = v != nullptr && *v != '\0' && std::strcmp(v, "0") != 0;
    v = std::getenv("SCON4_VENTANA_PANEL_TSV");
    if (v != nullptr && *v != '\0') {
        E.tsv = std::fopen(v, "w");
        if (E.tsv == nullptr) std::fprintf(stderr, "scon4: paneles: SCON4_VENTANA_PANEL_TSV: no se puede escribir %s\n", v);
        else
            std::fprintf(E.tsv, "frame\thueco\tnombre\tcpu\tvida\tvmax\tguardia\tgmax\tchakra_pct\testado\tlibre\thitstun\tblockstun\tmov\t"
                                "en_curso\taccion\tnota\tarranque\tactivos\trecuperacion\tventaja\tresultado\tdano\tent_nota\tent_frames\n");
    }
    if (E.medir || E.tsv != nullptr) std::atexit(al_salir);
}

const VisorLuchador* luchador(int hueco) {
    if (!E.hay) return nullptr;
    for (int i = 0; i < E.f.n; i++)
        if (E.f.l[i].hueco == hueco) return &E.f.l[i];
    return nullptr;
}

void num(char* s, size_t n, int32_t v) {
    if (v == VISOR_FD_NADA) std::snprintf(s, n, "-");
    else std::snprintf(s, n, "%d", v);
}

/* Lo que se enseña de un luchador: los campos de VisorLuchador y de visor_fd_ultimo, con su texto. */
/* RKO (15/11/26 12:16) — T8.3b (B): los textos (estado y resultado), en el idioma `idi` (el de la interfaz: lo que se pinta; el TSV de depuración, en español) */
void cifras_de(const VisorLuchador* l, VpCifras* c, Idioma idi = tx_idioma()) {
    std::memset(c, 0, sizeof *c);
    c->hueco = l->hueco, c->cpu = l->cpu;
    std::snprintf(c->nombre, sizeof c->nombre, "%s", l->nombre);
    c->vida = l->vida, c->vmax = l->vmax, c->guardia = l->guardia, c->gmax = l->gmax;
    c->chakra_pct = visor2d_chakra_pct(l);
    c->libre = l->libre != 0, c->hitstun = l->hitstun, c->blockstun = l->blockstun;
    std::snprintf(c->estado, sizeof c->estado, "%s", tx(c->libre ? TextoId::vp_libre : TextoId::vp_no_libre, idi));
    const VisorFdMov* m = E.fd != nullptr ? visor_fd_ultimo(E.fd, l->hueco) : nullptr;
    if (m != nullptr && m->valido) {
        c->mov = 1, c->en_curso = m->en_curso, c->accion = m->accion;
        std::snprintf(c->nota, sizeof c->nota, "%s", m->nota[0] ? m->nota : "?");
        num(c->arranque, sizeof c->arranque, m->arranque);
        num(c->activos, sizeof c->activos, m->activos);
        num(c->recuperacion, sizeof c->recuperacion, m->recuperacion);
        num(c->dano, sizeof c->dano, m->dano);
        if (m->ventaja == VISOR_FD_NADA) std::snprintf(c->ventaja, sizeof c->ventaja, "-");
        else {
            std::snprintf(c->ventaja, sizeof c->ventaja, "%+d", m->ventaja);
            c->signo = m->ventaja > 0 ? 1 : m->ventaja < 0 ? -1 : 0;
        }
        std::snprintf(c->resultado, sizeof c->resultado, "%s", m->golpeo ? tx(TextoId::vp_golpe, idi) : m->bloqueado ? tx(TextoId::vp_bloqueo, idi) : "");
    } else {
        for (char* s : {c->nota, c->arranque, c->activos, c->recuperacion, c->ventaja, c->dano}) s[0] = '-', s[1] = '\0';
    }
}

void frames_txt(char* s, size_t n, uint32_t frames) {
    if (frames > 999) std::snprintf(s, n, "999+"); /* como el visor 2D */
    else std::snprintf(s, n, "%u", (unsigned)frames);
}

void volcar() {
    for (int i = 0; i < E.f.n; i++) {
        const VisorLuchador* l = &E.f.l[i];
        VpCifras c;
        char nota[24] = "", fr[16] = "";
        cifras_de(l, &c, Idioma::es); /* T8.3b (B): el TSV no cambia con el idioma de la interfaz */
        if (l->hueco >= 0 && l->hueco < VISOR_NSLOT && E.hist[l->hueco].n > 0) {
            visor_hist_nota(E.hist[l->hueco].e[0].ent, nota, sizeof nota);
            frames_txt(fr, sizeof fr, E.hist[l->hueco].e[0].frames);
        }
        std::fprintf(E.tsv, "%u\t%d\t%s\t%d\t%d\t%d\t%d\t%d\t%d\t%s\t%d\t%d\t%d\t%d\t%d\t%d\t%s\t%s\t%s\t%s\t%s\t%s\t%s\t%s\t%s\n", (unsigned)E.f.frame,
                     c.hueco, c.nombre, c.cpu, c.vida, c.vmax, c.guardia, c.gmax, c.chakra_pct, c.estado, c.libre, c.hitstun, c.blockstun,
                     c.mov, c.en_curso, c.accion, c.nota, c.arranque, c.activos, c.recuperacion, c.ventaja, c.resultado[0] ? c.resultado : "-",
                     c.dano, nota[0] ? nota : "-", fr[0] ? fr : "-");
    }
}

/* ------------------------------------------------------------------ el pincel ---- */
/* Texto y cajas en una lista de dibujo, o solo las medidas (dl = NULL): el mismo código mide y pinta, y así el alto que se
 * reserva es el que sale. */
struct Pincel {
    ImDrawList* dl;
    ImFont* fuente;
    bool mapa_bits; /* la fuente de serie: tamaños a múltiplos enteros del suyo */
    float k;        /* píxeles reales por píxel lógico */

    float px(float logico) const {
        float p = logico * k;
        if (mapa_bits) {
            const float n = std::floor(p / fuente->FontSize + 0.5f);
            return fuente->FontSize * (n < 1.f ? 1.f : n);
        }
        return p < TEXTO_MIN_PX ? TEXTO_MIN_PX : p;
    }
    float linea(float px_real) const { return std::floor(px_real * 1.12f + 0.5f); } /* alto de una línea de texto */
    float ancho(float px_real, const char* s, const char* fin = nullptr) const {
        return fuente->CalcTextSizeA(px_real, FLT_MAX, 0.f, s, fin).x;
    }
    void texto(float x, float y, float px_real, ImU32 col, const char* s, const char* fin = nullptr) const {
        if (dl != nullptr) dl->AddText(fuente, px_real, ImVec2(std::floor(x), std::floor(y)), col, s, fin);
    }
    void texto_der(float x1, float y, float px_real, ImU32 col, const char* s) const { texto(x1 - ancho(px_real, s), y, px_real, col, s); }
    void texto_centro(float x0, float x1, float y, float px_real, ImU32 col, const char* s) const {
        texto((x0 + x1 - ancho(px_real, s)) * 0.5f, y, px_real, col, s);
    }
    void caja(float x0, float y0, float x1, float y1, ImU32 col, float redondeo = 0.f) const {
        if (dl != nullptr && x1 > x0 && y1 > y0) dl->AddRectFilled(ImVec2(x0, y0), ImVec2(x1, y1), col, redondeo);
    }
    void borde(float x0, float y0, float x1, float y1, ImU32 col, float redondeo, float grosor) const {
        if (dl != nullptr) dl->AddRect(ImVec2(x0, y0), ImVec2(x1, y1), col, redondeo, 0, grosor);
    }
};

/* RKO (12/11/26 18:41) — T7.21b (C): P1-P4 con el color de las opciones (su a multiplica); los acompañantes, con el gris de visor2d */
ImU32 color_jugador(int hueco, float alfa = 1.f) {
    if (hueco >= 0 && hueco < 4) {
        const EoColor& c = eo_opciones()->jugador[hueco];
        return IM_COL32(c.r, c.g, c.b, (int)(alfa * (float)c.a + 0.5f));
    }
    const SDL_Color c = visor2d_color_jugador(hueco);
    return IM_COL32(c.r, c.g, c.b, (int)(alfa * 255.f + 0.5f));
}
ImU32 con_alfa(ImU32 col, float alfa) {
    const ImU32 a = (ImU32)((float)((col >> IM_COL32_A_SHIFT) & 0xFF) * alfa + 0.5f);
    return (col & ~IM_COL32_A_MASK) | (a << IM_COL32_A_SHIFT);
}

/* Una barra con su etiqueta y su cifra. Devuelve la y siguiente. */
float barra(const Pincel& p, float x, float y, float w, const char* etiqueta, const char* valor, float fraccion, ImU32 col, bool compacto) {
    const float pe = p.px(T_PEQ), alto = p.linea(pe), hb = std::max(2.f, std::floor(BARRA_ALTO * p.k + 0.5f));
    fraccion = std::clamp(fraccion, 0.f, 1.f);
    if (compacto) { /* etiqueta, barra y cifra en una línea */
        /* T8.3b (B): la etiqueta más ancha de las tres (en español, «GUARDIA», como antes) */
        float we = 0.f;
        for (TextoId id : {TextoId::vp_vida, TextoId::vp_guardia, TextoId::vp_chakra}) we = std::max(we, p.ancho(pe, tx(id)));
        we += 3.f * p.k;
        const float wv = p.ancho(pe, "9999") + 2.f * p.k;
        const float bx0 = x + we, bx1 = x + w - wv, by = y + std::floor((alto - hb) * 0.5f);
        p.texto(x, y, pe, COL_TENUE, etiqueta);
        p.caja(bx0, by, bx1, by + hb, COL_BARRA_FONDO, hb * 0.5f);
        p.caja(bx0, by, bx0 + (bx1 - bx0) * fraccion, by + hb, col, hb * 0.5f);
        p.texto_der(x + w, y, pe, COL_TEXTO, valor);
        return y + alto + std::floor(1.f * p.k);
    }
    p.texto(x, y, pe, COL_TENUE, etiqueta);
    p.texto_der(x + w, y, pe, COL_TEXTO, valor);
    y += alto;
    p.caja(x, y, x + w, y + hb, COL_BARRA_FONDO, hb * 0.5f);
    p.caja(x, y, x + w * fraccion, y + hb, col, hb * 0.5f);
    return y + hb + std::floor(2.5f * p.k);
}

/* Una celda con su etiqueta pequeña arriba (la corta, si la larga no cabe) y su cifra debajo. Devuelve el alto. */
float celda(const Pincel& p, float x0, float x1, float y, const char* etiqueta, const char* corta, const char* cifra, ImU32 col_cifra) {
    const float pe = p.px(T_PEQ), pc = p.px(T_MEDIO), r = std::floor(1.f * p.k);
    if (p.ancho(pe, etiqueta) > x1 - x0 - 2.f) etiqueta = corta;
    const float alto = r + p.linea(pe) + p.linea(pc) + r;
    p.caja(x0, y, x1, y + alto, COL_CELDA, 2.f * p.k);
    p.texto_centro(x0, x1, y + r, pe, COL_TENUE, etiqueta);
    p.texto_centro(x0, x1, y + r + p.linea(pe), pc, col_cifra, cifra);
    return alto;
}

/* RKO (15/11/26 12:16) — T8.3b (B): las líneas de visor2d_panel (port/src/visor/visor2d.c) que no van ya en grande, compuestas aquí con tx() para que salgan en el
 * idioma de la interfaz (en español, byte a byte las de visor2d_panel: mismos campos y formatos; tiempo() es la suya). La ventana del
 * visor 2D (--visor) sigue con las suyas. */
void tiempo(char* s, size_t n, int32_t t) { /* 1/256 de frame → frames; -1 = sin temporizador */
    if (t == -1) std::snprintf(s, n, "-");
    else if ((t & 0xFF) == 0) std::snprintf(s, n, "%d", t / 256);
    else std::snprintf(s, n, "%.2f", (double)t / 256.0);
}
int lineas_secundarias(const VisorLuchador* l, char L[][128]) {
    char a[16], b[16];
    int n = 0;
    tiempo(a, sizeof a, l->fa);
    std::snprintf(L[n++], 128, tx(TextoId::vp_sec_accion), l->curso, l->pedida, a, (double)l->vel / 256.0);
    tiempo(a, sizeof a, l->g_espera);
    tiempo(b, sizeof b, l->g_dur);
    if (l->n_cajas || l->g_activo || l->g_espera > 0 || l->g_dur > 0)
        std::snprintf(L[n++], 128, tx(TextoId::vp_sec_caja), a, b,
                      visor2d_golpea(l) ? tx(TextoId::vp_sec_golpea) : l->g_activo ? tx(TextoId::vp_sec_activa) : tx(TextoId::vp_sec_ocupada));
    else
        std::snprintf(L[n++], 128, "%s", tx(TextoId::vp_sec_sin_caja));
    std::snprintf(L[n++], 128, tx(TextoId::vp_sec_dano), l->g_dano, l->g_aturd, l->g_guardia, l->n_cajas);
    std::snprintf(L[n++], 128, tx(TextoId::vp_sec_pos), (double)l->x, (double)l->y, (double)l->z, l->n_esferas, l->esferas_off);
    return n;
}

/* Lo secundario: las líneas de visor2d_panel que no van ya en grande, tal cual, partidas por palabras al ancho del panel. */
float secundario(const Pincel& p, float x, float y, float w, const VisorLuchador* l) {
    const float pe = p.px(T_PEQ), alto = p.linea(pe), esp = p.ancho(pe, " ");
    int usadas = 0;
    if (p.dl != nullptr && l != nullptr) {
        char L[4][128];
        const int n = lineas_secundarias(l, L); /* T8.3b (B): solo las que se enseñan (antes, visor2d_panel entero y fuera la cabecera, «vida…»,
                                                   «libre…» y las del último movimiento, que ya están arriba) */
        for (int i = 0; i < n && usadas < SEC_LINEAS; i++) {
            const char* s = L[i];
            while (*s == ' ') s++;
            float cx = x;
            while (*s != '\0' && usadas < SEC_LINEAS) {
                const char* fin = s;
                while (*fin != '\0' && *fin != ' ') fin++;
                const float wp = p.ancho(pe, s, fin);
                if (cx > x && cx + wp > x + w) cx = x, usadas++; /* no cabe: a la línea siguiente */
                if (usadas < SEC_LINEAS) p.texto(cx, y + (float)usadas * alto, pe, COL_TENUE, s, fin);
                cx += wp + esp;
                s = fin;
                while (*s == ' ') s++;
            }
            usadas++;
        }
    }
    return y + (float)SEC_LINEAS * alto;
}

/* El panel de un jugador en (x, y) con ancho w. Devuelve la y de su borde inferior. Con p.dl = NULL solo mide. */
float panel(const Pincel& p, float x, float y, float w, const VpCifras& c, const VisorLuchador* l, bool compacto) {
    const float k = p.k, pad = std::floor(PAD * k), sep = std::floor(SEP * k);
    const float xi = x + pad, wi = w - 2.f * pad, x1 = xi + wi;
    const ImU32 cj = color_jugador(c.hueco);
    char t[48];
    y += pad;

    { /* cabecera: [Pn] nombre … CPU */
        const float pn = p.px(T_NORMAL), h = p.linea(pn) + std::floor(1.f * k);
        std::snprintf(t, sizeof t, "P%d", c.hueco + 1);
        const float we = p.ancho(pn, t) + std::floor(4.f * k);
        p.caja(xi, y, xi + we, y + h, cj, 2.f * k);
        p.texto(xi + std::floor(2.f * k), y + std::floor((h - pn) * 0.5f), pn, COL_OSCURO, t);
        p.texto(xi + we + std::floor(3.f * k), y + std::floor((h - pn) * 0.5f), pn, COL_TEXTO, c.nombre);
        if (c.cpu) p.texto_der(x1, y + std::floor((h - p.px(T_PEQ)) * 0.5f), p.px(T_PEQ), COL_TENUE, tx(TextoId::vp_cpu));
        y += h + sep;
    }
    { /* vida, guardia y chakra */
        const float fv = c.vmax > 0 ? (float)c.vida / (float)c.vmax : 0.f;
        if (compacto) std::snprintf(t, sizeof t, "%d", c.vida);
        else std::snprintf(t, sizeof t, "%d/%d", c.vida, c.vmax);
        y = barra(p, xi, y, wi, tx(TextoId::vp_vida), t, fv, fv < 0.25f ? COL_VIDA_BAJA : fv < 0.5f ? COL_VIDA_MEDIA : COL_VIDA, compacto);
        if (compacto) std::snprintf(t, sizeof t, "%d", c.guardia);
        else std::snprintf(t, sizeof t, "%d/%d", c.guardia, c.gmax);
        y = barra(p, xi, y, wi, tx(TextoId::vp_guardia), t, c.gmax > 0 ? (float)c.guardia / (float)c.gmax : 0.f, COL_GUARDIA, compacto);
        std::snprintf(t, sizeof t, "%d%%", c.chakra_pct);
        y = barra(p, xi, y, wi, tx(TextoId::vp_chakra), t, (float)c.chakra_pct / 100.f, COL_CHAKRA, compacto);
        y += sep - std::floor(2.f * k);
    }
    { /* libre o no, hitstun y blockstun */
        const float pn = p.px(T_NORMAL), h = p.linea(pn) + std::floor(2.f * k);
        const ImU32 ce = c.libre ? COL_LIBRE : COL_NO_LIBRE;
        if (compacto) { /* el rótulo y, al lado, las dos cifras; si con esta fuente no caben, debajo */
            const float pe = p.px(T_PEQ);
            /* T8.3b (B): las medidas, con los textos del idioma (y cifras fijas: el alto no baila) */
            const char* const corto = tx(TextoId::vp_hit_blk);
            const char* const largo = tx(TextoId::vp_hitstun_blockstun);
            char muestra[48];
            float we = std::max(p.ancho(pn, tx(TextoId::vp_no_libre)), p.ancho(pn, tx(TextoId::vp_libre))) + std::floor(5.f * k);
            std::snprintf(muestra, sizeof muestra, corto, 99, 99);
            const bool debajo = we + p.ancho(pe, muestra) + 2.f * k > wi; /* con un texto fijo: el alto no baila */
            if (debajo) we = wi;
            p.caja(xi, y, xi + we, y + h, ce, h * 0.5f);
            p.texto_centro(xi, xi + we, y + std::floor((h - pn) * 0.5f), pn, COL_OSCURO, c.estado);
            std::snprintf(t, sizeof t, debajo ? largo : corto, c.hitstun, c.blockstun);
            std::snprintf(muestra, sizeof muestra, largo, 999, 999);
            if (debajo && p.ancho(pe, muestra) > wi) std::snprintf(t, sizeof t, corto, c.hitstun, c.blockstun);
            if (debajo) y += h + std::floor(1.f * k), p.texto_centro(xi, x1, y, pe, COL_TEXTO, t), y += p.linea(pe) + sep;
            else p.texto_der(x1, y + std::floor((h - pe) * 0.5f), pe, COL_TEXTO, t), y += h + sep;
        } else {
            p.caja(xi, y, x1, y + h, ce, h * 0.5f);
            p.texto_centro(xi, x1, y + std::floor((h - pn) * 0.5f), pn, COL_OSCURO, c.estado);
            y += h + std::floor(2.f * k);
            const float m = std::floor((xi + x1) * 0.5f), g = std::floor(1.f * k);
            std::snprintf(t, sizeof t, "%d", c.hitstun);
            celda(p, xi, m - g, y, tx(TextoId::vp_hitstun), tx(TextoId::vp_hit), t, COL_TEXTO);
            std::snprintf(t, sizeof t, "%d", c.blockstun);
            y += celda(p, m + g, x1, y, tx(TextoId::vp_blockstun), tx(TextoId::vp_blk), t, COL_TEXTO) + sep;
        }
    }
    { /* el último movimiento */
        const float pe = p.px(T_PEQ), pg = p.px(T_GRANDE);
        /* título: «ÚLTIMO» y, a la derecha, la acción (y «en curso») */
        p.texto(xi, y, pe, COL_TENUE, tx(TextoId::vp_ultimo));
        if (c.mov) {
            std::snprintf(t, sizeof t, tx(TextoId::vp_accion), c.en_curso ? tx(TextoId::vp_en_curso) : "", c.accion);
            p.texto_der(x1, y, pe, c.en_curso ? COL_EN_CURSO : COL_TENUE, t);
        }
        y += p.linea(pe);
        /* la notación, grande, y la ventaja, grande y de su color, a la derecha */
        const ImU32 cv = c.signo > 0 ? COL_MAS : c.signo < 0 ? COL_MENOS : COL_TEXTO;
        float pn = pg;
        if (p.ancho(pg, c.nota) + p.ancho(pg, c.ventaja) + 4.f * k > wi) pn = p.px(T_MEDIO); /* una notación larga, más pequeña */
        p.texto(xi, y + (pg - pn), pn, c.mov ? COL_TEXTO : COL_TENUE, c.nota);
        p.texto_der(x1, y, pg, c.mov ? cv : COL_TENUE, c.ventaja);
        y += p.linea(pg);
        /* debajo: a la izquierda el daño y a la derecha, bajo la cifra, de qué es la ventaja (en golpe o en bloqueo) */
        if (c.mov && c.resultado[0]) {
            char izq[24];
            std::snprintf(izq, sizeof izq, tx(TextoId::vp_dano), c.dano);
            std::snprintf(t, sizeof t, tx(TextoId::vp_ventaja_en), c.resultado);
            if (p.ancho(pe, izq) + p.ancho(pe, t) + 3.f * k > wi) std::snprintf(t, sizeof t, tx(TextoId::vp_en), c.resultado);
            p.texto(xi, y, pe, COL_TENUE, izq);
            p.texto_der(x1, y, pe, cv, t);
        } else if (c.mov && !c.en_curso) {
            p.texto_der(x1, y, pe, COL_TENUE, tx(TextoId::vp_no_toco));
        }
        y += p.linea(pe) + std::floor(1.f * k);
        /* arranque, activos y recuperación */
        const float g = std::floor(1.f * k), w3 = std::floor((wi - 2.f * g) / 3.f);
        celda(p, xi, xi + w3, y, tx(TextoId::vp_arranque), tx(TextoId::vp_arr), c.arranque, COL_TEXTO);
        celda(p, xi + w3 + g, xi + 2.f * w3 + g, y, tx(TextoId::vp_activos), tx(TextoId::vp_act), c.activos, COL_TEXTO);
        y += celda(p, xi + 2.f * (w3 + g), x1, y, tx(TextoId::vp_recup), tx(TextoId::vp_rec), c.recuperacion, COL_TEXTO);
    }
    if (!compacto) y = secundario(p, xi, y + sep, wi, l);
    return y + pad;
}

/* La notación de una entrada con cada botón de su color. */
void nota_color(const Pincel& p, float x, float y, float px_real, const char* nota, float alfa) {
    for (const char* s = nota; *s != '\0'; s++) {
        ImU32 col = COL_TEXTO;
        switch (*s) {
        case '5': col = COL_TENUE; break; /* neutro */
        case 'A': col = COL_BOTON_A; break;
        case 'B': col = COL_BOTON_B; break;
        case 'X':
        case 'Y': col = COL_BOTON_XY; break;
        case 'Z': col = COL_BOTON_Z; break;
        case 'L':
        case 'R': col = COL_BOTON_LR; break;
        default: break;
        }
        p.texto(x, y, px_real, con_alfa(col, alfa), s, s + 1);
        x += p.ancho(px_real, s, s + 1);
    }
}

float historial_alto(const Pincel& p, int filas) {
    return std::floor(PAD * p.k) * 2.f + p.linea(p.px(T_PEQ)) + (float)filas * p.linea(p.px(T_MEDIO));
}
int historial_filas(const Pincel& p, float alto) {
    const float resto = alto - std::floor(PAD * p.k) * 2.f - p.linea(p.px(T_PEQ));
    const int n = (int)std::floor(resto / p.linea(p.px(T_MEDIO)));
    return std::min(n, HIST_FILAS_MAX);
}

/* El historial de un jugador: `filas` filas, la más reciente arriba. Devuelve la y de su borde inferior. */
float historial(const Pincel& p, float x, float y, float w, int filas, const VisorHist* h, int hueco) {
    const float pad = std::floor(PAD * p.k), pe = p.px(T_PEQ), pn = p.px(T_MEDIO), pf = p.px(T_NORMAL), alto = p.linea(pn);
    const float xi = x + pad, x1 = x + w - pad;
    char t[24];
    y += pad;
    std::snprintf(t, sizeof t, "P%d", hueco + 1);
    p.texto(xi, y, pe, color_jugador(hueco), t);
    p.texto(xi + p.ancho(pe, t) + p.ancho(pe, " "), y, pe, COL_TENUE, tx(TextoId::vp_entrada));
    p.texto_der(x1, y, pe, COL_TENUE, tx(TextoId::vp_frames));
    y += p.linea(pe);
    for (int k = 0; k < filas; k++, y += alto) {
        if (h == nullptr || k >= h->n) continue;
        const float alfa = filas > 1 ? 1.f - (1.f - HIST_ALFA_MIN) * (float)k / (float)(filas - 1) : 1.f;
        if (k == 0) p.caja(xi - std::floor(1.5f * p.k), y, x1 + std::floor(1.5f * p.k), y + alto, color_jugador(hueco, 0.20f), 2.f * p.k);
        visor_hist_nota(h->e[k].ent, t, sizeof t);
        nota_color(p, xi, y + std::floor((alto - pn) * 0.5f), pn, t, alfa);
        frames_txt(t, sizeof t, h->e[k].frames);
        p.texto_der(x1, y + std::floor((alto - pf) * 0.5f), pf, con_alfa(k == 0 ? COL_TEXTO : COL_TENUE, alfa), t);
    }
    return y + pad;
}

void fondo(const Pincel& p, float x, float y0, float y1, float w, int hueco, bool en_franja) {
    const float r = REDONDEO * p.k;
    p.caja(x, y0, x + w, y1, en_franja ? COL_FONDO_FRANJA : COL_FONDO_SOBRE, r);
    p.borde(x + 0.5f, y0 + 0.5f, x + w - 0.5f, y1 - 0.5f, color_jugador(hueco, BORDE_ALFA), r, std::max(1.f, std::floor(0.7f * p.k)));
}

/* RKO (12/11/26 18:41) — T7.21b (C): ayudas comunes a la columna y a la línea compacta */
float ui_de(const SobreMarco* m) { return m->ui > 0.f ? m->ui : m->img_h / 480.f; }
float escala_panel() {
    const float e = eo_opciones()->escala_panel;
    return std::isfinite(e) && e > 0.f ? e : 1.f;
}
float franja_de(const SobreMarco* m, int lado) { return lado == 0 ? m->img_x : m->win_w - (m->img_x + m->img_w); }
bool hay_franja(const SobreMarco* m, int lado) { return franja_de(m, lado) >= FRANJA_MIN * ui_de(m); }
/* RKO (13/11/26 07:29) — T7.22b (C): la banda de escenario de un lado de la imagen 16:9 (fuera del 4:3 central del HUD; 0 en 4:3) */
float banda_de(const SobreMarco* m) {
    float hx = 0.f, hw = 0.f;
    sm_hud(m, &hx, &hw);
    return hx - m->img_x;
}
bool hay_banda(const SobreMarco* m) { return sm_ancha(m) && banda_de(m) >= FRANJA_MIN * ui_de(m); }

/* La línea de un acompañante: «acomp. N · nombre  acc. A  vida V» (más corta si no cabe), con su color (el gris de visor2d). */
void acompanante(const Pincel& p, float x, float y, float w, const VisorLuchador* l) {
    const float pe = p.px(T_PEQ);
    char t[96];
    std::snprintf(t, sizeof t, tx(TextoId::vp_acomp), l->hueco + 1, l->nombre, l->curso, l->vida, visor2d_golpea(l) ? tx(TextoId::vp_golpea) : "");
    if (p.ancho(pe, t) > w) /* no cabe (fuente de serie): lo mismo, más corto */
        std::snprintf(t, sizeof t, tx(TextoId::vp_acomp_corto), l->hueco + 1, l->nombre, l->curso, l->vida, visor2d_golpea(l) ? tx(TextoId::vp_golpea_corto) : "");
    p.texto(x, y, pe, color_jugador(l->hueco), t);
}

/* Una columna (un lado de la ventana): los paneles y los historiales de sus jugadores y, al pie, sus acompañantes. `pie_filas` =
 * líneas que se reservan al pie (las del lado que más acompañantes tenga: así las dos columnas quedan a la misma altura). */
/* RKO (12/11/26 20:47) — T7.21b (sesión con el usuario): el lado de cada jugador, como el HUD del juego. Con dos jugadores, P1 a la izquierda y P2
 * a la derecha; con más de dos (huecos 0-3), el HUD pone 1P 2P | 3P 4P: P1 y P2 a la izquierda, P3 y P4 a la derecha (antes P1/P3 y
 * P2/P4, y la línea de P2 caía bajo el retrato de 3P). Los acompañantes (huecos 4-11), por la paridad de su hueco, como antes. */
int lado_de(int hueco) {
    int jugadores = 0;
    for (int i = 0; i < E.f.n; i++) jugadores += E.f.l[i].hueco >= 0 && E.f.l[i].hueco < 4;
    if (hueco < 4 && jugadores > 2) return hueco < 2 ? 0 : 1;
    return hueco & 1;
}

void columna(ImDrawList* dl, const SobreMarco* m, int lado, unsigned capas, ImFont* fuente, bool mapa_bits, int pie_filas) {
    const VisorLuchador* jug[2] = {nullptr, nullptr};
    const VisorLuchador* otros[VISOR_NSLOT];
    int nj = 0, no = 0;
    for (int i = 0; i < E.f.n; i++) {
        const VisorLuchador* l = &E.f.l[i];
        if (l->hueco < 0 || l->hueco >= VISOR_NSLOT || lado_de(l->hueco) != lado) continue;
        if (l->hueco < 4) {
            if (nj < 2) jug[nj++] = l;
        } else {
            otros[no++] = l;
        }
    }
    if (nj == 0 && no == 0) return;

    /* dónde: en la franja si da para la columna; si no, sobre la imagen por debajo del HUD del juego */
    const float ui = ui_de(m), escala = escala_panel();
    const float franja = franja_de(m, lado);
    const bool en_franja = hay_franja(m, lado);
    const bool en_banda = !en_franja && hay_banda(m); /* T7.22b (C): como una franja, pero sobre el escenario (fondo semitransparente) */
    float k, x, y0, y1;
    if (en_franja) {
        k = std::min(ui * escala, franja / (ANCHO + 2.f * MARGEN)); /* T7.21b (C): × escala_panel, sin salirse de la franja */
        x = lado == 0 ? m->img_x - (ANCHO + MARGEN) * k : m->img_x + m->img_w + MARGEN * k; /* pegada a la imagen */
        y0 = MARGEN * k, y1 = m->win_h;
    } else if (en_banda) { /* RKO (13/11/26 07:29) — T7.22b (C): imagen 16:9: dentro de la banda de escenario de su lado, de arriba abajo */
        k = std::min(ui * escala, banda_de(m) / (ANCHO + 2.f * MARGEN));
        x = lado == 0 ? m->img_x + MARGEN * k : m->img_x + m->img_w - (ANCHO + MARGEN) * k;
        y0 = m->img_y + MARGEN * k, y1 = m->img_y + m->img_h;
    } else {
        k = ui * ESCALA_SOBRE * escala;
        x = lado == 0 ? m->img_x + MARGEN * k : m->img_x + m->img_w - (ANCHO + MARGEN) * k;
        y0 = m->img_y + HUD_ALTO * ui, y1 = m->img_y + m->img_h;
    }
    const float w = std::floor(ANCHO * k), sep = std::floor(SEP * k);
    x = std::floor(x), y0 = std::floor(y0);
    y1 = std::floor(y1 - sm_tarjetas_alto(m) - MARGEN * k);
    if (y1 - y0 < 40.f * k) return; /* no queda sitio */

    const Pincel medir{nullptr, fuente, mapa_bits, k}, pintar{dl, fuente, mapa_bits, k};
    const bool con_panel = (capas & VISOR_CAPA_PANEL) != 0, con_hist = (capas & VISOR_CAPA_HISTORIAL) != 0;
    dl->PushClipRect(ImVec2(x, y0), ImVec2(x + w, y1), true);

    /* los acompañantes, al pie (solo con el panel): una línea cada uno, como en el visor 2D */
    float pie = 0.f;
    if (con_panel && pie_filas > 0) {
        const float pe = pintar.px(T_PEQ), alto = pintar.linea(pe), pad = std::floor(PAD * k);
        pie = 2.f * pad + (float)pie_filas * alto;
        const float ya = y1 - pie;
        if (no > 0) pintar.caja(x, ya, x + w, y1, en_franja ? COL_FONDO_FRANJA : COL_FONDO_SOBRE, REDONDEO * k);
        for (int i = 0; i < no; i++) acompanante(pintar, x + pad, ya + pad + (float)i * alto, w - 2.f * pad, otros[i]);
        pie += sep;
    }
    if (nj > 0) {
        /* compacto (sin lo secundario) con dos jugadores en el lado, sobre la imagen (que tape lo menos posible) o si con el panel
         * entero no queda sitio para un historial mínimo */
        VpCifras c[2];
        for (int j = 0; j < nj; j++) cifras_de(jug[j], &c[j]);
        const float por_jug = (y1 - pie - y0 - sep * (float)(nj - 1)) / (float)nj;
        bool compacto = nj > 1 || !(en_franja || en_banda); /* T7.22b (C): en la banda, el panel entero como en la franja */
        float alto_panel = con_panel ? panel(medir, x, 0.f, w, c[0], jug[0], compacto) : 0.f;
        if (con_panel && !compacto && (alto_panel > por_jug || (con_hist && por_jug - alto_panel - sep < historial_alto(medir, HIST_FILAS_MIN))))
            compacto = true, alto_panel = panel(medir, x, 0.f, w, c[0], jug[0], true);
        for (int j = 0; j < nj; j++) {
            float y = std::floor(y0 + (float)j * (por_jug + sep));
            const float fin = y + por_jug;
            if (con_panel) {
                fondo(pintar, x, y, std::min(y + alto_panel, fin), w, c[j].hueco, en_franja);
                panel(pintar, x, y, w, c[j], jug[j], compacto);
                y += alto_panel + sep;
            }
            if (con_hist) {
                int filas = historial_filas(medir, fin - y);
                /* en la franja, todo el alto (no tapa nada y no baila); sobre la imagen, lo justo */
                if (!en_franja && filas >= HIST_FILAS_MIN)
                    filas = std::min(filas, std::clamp(E.hist[c[j].hueco].n, HIST_FILAS_MIN, HIST_FILAS_SOBRE));
                if (filas >= HIST_FILAS_MIN) {
                    fondo(pintar, x, y, y + historial_alto(medir, filas), w, c[j].hueco, en_franja);
                    historial(pintar, x, y, w, filas, &E.hist[c[j].hueco], c[j].hueco);
                }
            }
        }
    }
    dl->PopClipRect();
}

/* RKO (12/11/26 18:41) — T7.21b (C): el modo compacto en 4:3 (cabecera). Lo de un jugador en (x, y): [Pn] nota ventaja  arr A · act B ·
 * rec C y, con la capa del historial, debajo, sus últimas entradas en fila (sin la del panel, en la misma línea que el rótulo). Con
 * p.dl = NULL solo mide: devuelve el ancho y deja el alto en *alto. El historial llega como mucho al ancho de la línea del panel o,
 * sin ella, a `ancho_max` (las entradas que quepan). */
float compacta_jugador(const Pincel& p, float x, float y, float ancho_max, const VpCifras& c, bool con_panel, const VisorHist* h, float* alto) {
    const float k = p.k, pad = std::floor(PAD * k), g = std::floor(3.f * k);
    const float pn = p.px(T_NORMAL), pm = p.px(T_MEDIO), pe = p.px(T_PEQ);
    const float h1 = p.linea(pm), h2 = p.linea(pm);
    const ImU32 cj = color_jugador(c.hueco);
    char t[48];
    float cx = x + pad, ancho = 0.f, cy = y + pad;
    /* el jugador: un rótulo de su color */
    std::snprintf(t, sizeof t, "P%d", c.hueco + 1);
    const float wj = p.ancho(pn, t) + std::floor(4.f * k), hj = p.linea(pn) + std::floor(1.f * k);
    p.caja(cx, cy + std::floor((h1 - hj) * 0.5f), cx + wj, cy + std::floor((h1 - hj) * 0.5f) + hj, cj, 2.f * k);
    p.texto(cx + std::floor(2.f * k), cy + std::floor((h1 - pn) * 0.5f), pn, COL_OSCURO, t);
    cx += wj + g;
    if (con_panel) {
        /* la notación y la ventaja, a tamaño medio; la ventaja de su color */
        const ImU32 cv = c.signo > 0 ? COL_MAS : c.signo < 0 ? COL_MENOS : COL_TEXTO;
        p.texto(cx, cy + std::floor((h1 - pm) * 0.5f), pm, c.mov ? COL_TEXTO : COL_TENUE, c.nota);
        cx += std::max(p.ancho(pm, c.nota), p.ancho(pm, "5A")) + g;
        p.texto(cx, cy + std::floor((h1 - pm) * 0.5f), pm, c.mov ? cv : COL_TENUE, c.ventaja);
        cx += std::max(p.ancho(pm, c.ventaja), p.ancho(pm, "+10")) + g;
        if (c.mov && c.en_curso) { /* aún sin terminar: un punto ámbar, como «en curso» en el panel */
            const float r = std::max(1.5f, std::floor(1.6f * k));
            if (p.dl != nullptr) p.dl->AddCircleFilled(ImVec2(cx + r, cy + h1 * 0.5f), r, COL_EN_CURSO, 10);
            cx += 2.f * r + g;
        }
        /* arranque, activos y recuperación: etiqueta pequeña y cifra */
        const char* et[3] = {tx(TextoId::vp_arr_c), tx(TextoId::vp_act_c), tx(TextoId::vp_rec_c)};
        const char* ci[3] = {c.arranque, c.activos, c.recuperacion};
        for (int i = 0; i < 3; i++) {
            p.texto(cx, cy + std::floor((h1 - pe) * 0.5f) + std::floor(1.f * k), pe, COL_TENUE, et[i]);
            cx += p.ancho(pe, et[i]) + std::floor(1.5f * k);
            p.texto(cx, cy + std::floor((h1 - pn) * 0.5f), pn, COL_TEXTO, ci[i]);
            cx += std::max(p.ancho(pn, ci[i]), p.ancho(pn, "99")) + (i < 2 ? g : 0.f);
        }
    }
    ancho = cx - x + pad;
    cy += h1;
    if (h != nullptr) { /* el historial en fila: nota de colores y, en pequeño, los frames */
        if (con_panel) cy += std::floor(1.f * k);
        float hx = x + pad + (con_panel ? 0.f : wj + g);
        const float lim = x + (con_panel ? ancho : ancho_max) - pad; /* con el panel, al ancho de su línea; sin él, hasta ancho_max */
        if (!con_panel) cy -= h1; /* sin el panel, en la misma línea que el rótulo */
        int puestas = 0;
        for (int i = 0; i < h->n && i < HIST_COMPACTO; i++) {
            char nota[24], fr[16];
            visor_hist_nota(h->e[i].ent, nota, sizeof nota);
            frames_txt(fr, sizeof fr, h->e[i].frames);
            const float sn = std::floor(2.f * k), wn = p.ancho(pm, nota), wf = p.ancho(pe, fr), we = wn + sn + wf;
            if (hx + we > lim && puestas > 0) break;
            const float alfa = 1.f - (1.f - HIST_ALFA_MIN) * (float)i / (float)(HIST_COMPACTO - 1);
            nota_color(p, hx, cy + std::floor((h2 - pm) * 0.5f), pm, nota, alfa);
            p.texto(hx + wn + sn, cy + std::floor((h2 - pe) * 0.5f) + std::floor(1.f * k), pe, con_alfa(i == 0 ? COL_TEXTO : COL_TENUE, alfa), fr);
            hx += we + g + std::floor(2.f * k);
            puestas++;
        }
        if (!con_panel) ancho = std::max(ancho, hx - x - g - std::floor(2.f * k) + pad);
        cy += h2;
    }
    *alto = cy + pad - y;
    return ancho;
}

/* Un lado en modo compacto: sus jugadores (P1 y P3 o P2 y P4), cada uno en su caja, una debajo de otra desde HUD_COMPACTO, pegadas al
 * borde de la imagen; y debajo, si se piden, sus acompañantes. */
void compacta(ImDrawList* dl, const SobreMarco* m, int lado, unsigned capas, ImFont* fuente, bool mapa_bits, bool con_acomp) {
    const VisorLuchador* jug[2] = {nullptr, nullptr};
    const VisorLuchador* otros[VISOR_NSLOT];
    int nj = 0, no = 0;
    for (int i = 0; i < E.f.n; i++) {
        const VisorLuchador* l = &E.f.l[i];
        if (l->hueco < 0 || l->hueco >= VISOR_NSLOT || lado_de(l->hueco) != lado) continue;
        if (l->hueco < 4) {
            if (nj < 2) jug[nj++] = l;
        } else if (con_acomp) {
            otros[no++] = l;
        }
    }
    if (nj == 0 && no == 0) return;
    const float ui = ui_de(m), k = ui * ESCALA_SOBRE * escala_panel();
    /* RKO (13/11/26 07:29) — T7.22b (C): alineada con el 4:3 central (el del HUD del juego; en 4:3, la imagen entera) */
    float hx = 0.f, hw = 0.f;
    sm_hud(m, &hx, &hw);
    const float mg = std::floor(MARGEN * k), sep = std::floor(SEP * k), w_max = std::floor(hw * 0.5f - 2.f * mg);
    const float x0 = hx, x1 = hx + hw;
    float y = std::floor(m->img_y + HUD_COMPACTO * ui);
    const float y_fin = m->img_y + m->img_h - sm_tarjetas_alto(m);
    const Pincel medir{nullptr, fuente, mapa_bits, k}, pintar{dl, fuente, mapa_bits, k};
    const bool con_panel = (capas & VISOR_CAPA_PANEL) != 0, con_hist = (capas & VISOR_CAPA_HISTORIAL) != 0;
    dl->PushClipRect(ImVec2(x0, m->img_y), ImVec2(x1, y_fin), true);
    for (int j = 0; j < nj; j++) {
        VpCifras c;
        cifras_de(jug[j], &c);
        const VisorHist* h = con_hist ? &E.hist[c.hueco] : nullptr;
        float alto = 0.f;
        const float w = std::min(w_max, std::floor(compacta_jugador(medir, 0.f, 0.f, w_max, c, con_panel, h, &alto)));
        const float x = lado == 0 ? std::floor(x0 + mg) : std::floor(x1 - mg - w);
        if (y + alto > y_fin) break;
        fondo(pintar, x, y, y + alto, w, c.hueco, false);
        dl->PushClipRect(ImVec2(x, y), ImVec2(x + w, y + alto), true);
        compacta_jugador(pintar, x, y, w, c, con_panel, h, &alto);
        dl->PopClipRect();
        y += alto + sep;
    }
    if (no > 0) { /* los acompañantes: una línea pequeña cada uno, con fondo */
        const float pe = pintar.px(T_PEQ), alto = pintar.linea(pe), pad = std::floor(PAD * k);
        float w = 0.f;
        char t[96];
        for (int i = 0; i < no; i++) { /* el ancho de la más larga (como la pinta acompanante, con el tope de w_max) */
            std::snprintf(t, sizeof t, tx(TextoId::vp_acomp), otros[i]->hueco + 1, otros[i]->nombre, otros[i]->curso, otros[i]->vida,
                          visor2d_golpea(otros[i]) ? tx(TextoId::vp_golpea) : "");
            w = std::max(w, medir.ancho(pe, t));
        }
        w = std::min(w_max, std::floor(w + 2.f * pad + 1.f));
        const float x = lado == 0 ? std::floor(x0 + mg) : std::floor(x1 - mg - w), h = 2.f * pad + (float)no * alto;
        if (y + h <= y_fin) {
            pintar.caja(x, y, x + w, y + h, COL_FONDO_SOBRE, REDONDEO * k);
            for (int i = 0; i < no; i++) acompanante(pintar, x + pad, y + pad + (float)i * alto, w - 2.f * pad, otros[i]);
        }
    }
    dl->PopClipRect();
}

} // namespace

/* ------------------------------------------------------------------ API (sobre.h) ---- */
extern "C" void vp_logico(const VisorFrame* f) {
    if (f == nullptr) return;
    if (!E.iniciado) iniciar();
    const double t0 = E.medir ? ahora_us() : 0.0;
    /* la copia: la cabecera y solo los luchadores válidos (cada uno son ~6 KB) */
    E.f.frame = f->frame, E.f.escena = f->escena;
    E.f.n = std::clamp(f->n, 0, (int)VISOR_NSLOT);
    std::memcpy(E.f.l, f->l, (size_t)E.f.n * sizeof f->l[0]);
    E.hay = true;
    if (E.fd != nullptr) visor_fd_paso(E.fd, &E.f);
    visor_hist_paso(E.hist, &E.f);
    if (E.tsv != nullptr) volcar();
    if (E.medir) anotar(E.c_logico, ahora_us() - t0);
}

extern "C" void vp_dibujar(const SobreMarco* m, unsigned capas) {
    if (m == nullptr || (capas & (VISOR_CAPA_PANEL | VISOR_CAPA_HISTORIAL)) == 0 || !E.hay || E.f.n <= 0) return;
    if (ImGui::GetCurrentContext() == nullptr || !(m->img_w > 0.f) || !(m->img_h > 0.f)) return;
    const double t0 = E.medir ? ahora_us() : 0.0;
    ImFont* fuente = iz_fuente();
    const bool mapa_bits = fuente == nullptr;
    if (fuente == nullptr) fuente = ImGui::GetFont();
    ImDrawList* dl = ImGui::GetBackgroundDrawList();
    /* RKO (12/11/26 18:41) — T7.21b (C): acompañantes solo si se piden; en un lado sin franja y sin la pausa del port, el modo compacto */
    const EntrenoOpciones* o = eo_opciones();
    int acomp[2] = {0, 0}; /* acompañantes (huecos 4-11) de cada lado */
    if (o->acompanantes)
        for (int i = 0; i < E.f.n; i++)
            if (E.f.l[i].hueco >= 4 && E.f.l[i].hueco < VISOR_NSLOT) acomp[E.f.l[i].hueco & 1]++;
    const int pie_filas = std::max(acomp[0], acomp[1]);
    const bool menu = o->ocultar_con_menus && vs_menu_juego(); /* RKO (12/11/26 18:52) — T7.21b (C): el menú de pausa del juego en esta imagen */
    for (int lado = 0; lado < 2; lado++) {
        /* RKO (13/11/26 07:29) — T7.22b (C): con la imagen 16:9, la banda de escenario no tapa el menú del juego (cae en el 4:3 central) */
        if (o->compacto_43 && !m->pausado && !hay_franja(m, lado)) {
            if (!menu) compacta(dl, m, lado, capas, fuente, mapa_bits, o->acompanantes != 0); /* sobre la imagen taparía el menú del juego */
            continue;
        }
        if (menu && !hay_franja(m, lado) && !hay_banda(m)) continue; /* ídem (en la franja o en la banda, no) */
        columna(dl, m, lado, capas, fuente, mapa_bits, pie_filas);
    }
    if (E.medir) anotar(E.c_dibujar, ahora_us() - t0);
}

extern "C" int vp_cifras(int hueco, VpCifras* c) {
    const VisorLuchador* l = luchador(hueco);
    if (l == nullptr || c == nullptr) return 0;
    cifras_de(l, c);
    return 1;
}

/* RKO (15/11/26 12:22) — T8.3b (B): para las pruebas (sobre.h): las líneas secundarias del panel entero del hueco, en el idioma vigente */
extern "C" int vp_secundarias(int hueco, char lineas[][128], int max) {
    const VisorLuchador* l = hueco >= 0 && hueco < VISOR_NSLOT ? luchador(hueco) : nullptr;
    if (l == nullptr || lineas == nullptr || max <= 0) return 0;
    char L[4][128];
    const int n = std::min(lineas_secundarias(l, L), max);
    for (int i = 0; i < n; i++) std::memcpy(lineas[i], L[i], sizeof L[i]);
    return n;
}

extern "C" int vp_historial(int hueco, int k, char* nota, size_t n, uint32_t* frames) {
    if (hueco < 0 || hueco >= VISOR_NSLOT || luchador(hueco) == nullptr) return 0;
    const VisorHist* h = &E.hist[hueco];
    if (k < 0 || k >= h->n) return 0;
    if (nota != nullptr) visor_hist_nota(h->e[k].ent, nota, n);
    if (frames != nullptr) *frames = h->e[k].frames;
    return 1;
}
