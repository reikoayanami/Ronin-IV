/* RKO (15/11/26 12:12) — T8.3b (B): los temas de color de las ventanas del port (port/src/gfx/tema.cpp) sin ImGui ni ventana:
 *  - `gris` es EXACTAMENTE lo de antes: las constantes COL_* de entreno_menu.cpp (T7.21b) y los colores de ImGui::StyleColorsDark que el
 *    menú empuja ahora (ImGui 1.91.9b), valor a valor;
 *  - los seis de color son distintos de gris (fondo, pestaña activa, selección y acento) y distintos entre sí;
 *  - contraste WCAG 2 (≥ 4,5:1, texto normal) del texto blanco, del tenue y del acento sobre el fondo de la ventana (al 90 %, sobre una
 *    imagen negra y sobre una gris media) y sobre la fila seleccionada encima; del texto blanco sobre la pestaña, la pestaña activa, el
 *    control, el botón y la cabecera de ImGui; y que el amarillo no pone texto amarillo sobre claro (el acento, sobre fondo oscuro);
 *  - las claves del INI (ida y vuelta, mayúsculas y basura no valen, fuera de rango → gris);
 *  - y que la medida detecta un fallo (un tema de pega con texto gris sobre gris no pasa). */
#include "tema.h"

#include <cmath>
#include <cstdio>
#include <cstring>
#include <initializer_list>

static int fallos, pruebas;
#define OK(c, ...)                                                     \
    do {                                                               \
        pruebas++;                                                     \
        if (!(c)) {                                                    \
            fallos++;                                                  \
            std::fprintf(stderr, "FALLO %s:%d: ", __FILE__, __LINE__); \
            std::fprintf(stderr, __VA_ARGS__);                         \
            std::fputc('\n', stderr);                                  \
        }                                                              \
    } while (0)

namespace {

struct Rgb {
    double r, g, b; /* 0-1, sRGB */
};

Rgb de8(uint32_t c) { return {(c & 0xFF) / 255.0, ((c >> 8) & 0xFF) / 255.0, ((c >> 16) & 0xFF) / 255.0}; }
double alfa8(uint32_t c) { return ((c >> 24) & 0xFF) / 255.0; }
Rgb def(const TemaColor& c) { return {c.r, c.g, c.b}; }
/* mezcla «encima» como la hace ImGui (en sRGB, sin linealizar) */
Rgb sobre(Rgb arriba, double a, Rgb abajo) {
    return {arriba.r * a + abajo.r * (1 - a), arriba.g * a + abajo.g * (1 - a), arriba.b * a + abajo.b * (1 - a)};
}
double lin(double c) { return c <= 0.04045 ? c / 12.92 : std::pow((c + 0.055) / 1.055, 2.4); }
double lum(Rgb c) { return 0.2126 * lin(c.r) + 0.7152 * lin(c.g) + 0.0722 * lin(c.b); }
double contraste(Rgb a, Rgb b) {
    const double x = lum(a), y = lum(b);
    return (std::fmax(x, y) + 0.05) / (std::fmin(x, y) + 0.05);
}

constexpr double MINIMO = 4.5;
constexpr double OPACIDAD = 0.90; /* OPACIDAD de entreno_menu.cpp (SetNextWindowBgAlpha) */
const Rgb BLANCO{1, 1, 1};        /* ImGuiCol_Text de StyleColorsDark */
const Rgb TEXTO_ASISTENTE{240 / 255.0, 240 / 255.0, 240 / 255.0}, TENUE_ASISTENTE{170 / 255.0, 174 / 255.0, 184 / 255.0};

bool igual(const TemaColor& c, float r, float g, float b, float a) { return c.r == r && c.g == g && c.b == b && c.a == a; }

/* el peor contraste del tema (y qué par); 0 pares fallidos = bien */
double peor(const TemaColores& t, const char** que) {
    double p = 1e9;
    auto mira = [&](double c, const char* q) {
        if (c < p) p = c, *que = q;
    };
    for (Rgb imagen : {Rgb{0, 0, 0}, Rgb{0.5, 0.5, 0.5}}) {
        const Rgb fondo = sobre(de8(t.fondo), OPACIDAD, imagen);
        const Rgb fila = sobre(de8(t.sel), alfa8(t.sel), fondo);
        const Rgb cab = sobre(def(t.cabecera), t.cabecera.a, fondo);
        const Rgb boton = sobre(def(t.boton), t.boton.a, fondo);
        mira(contraste(BLANCO, fondo), "texto / fondo");
        mira(contraste(def(t.tenue), fondo), "tenue / fondo");
        mira(contraste(def(t.acento), fondo), "acento / fondo");
        mira(contraste(BLANCO, fila), "texto / fila seleccionada");
        mira(contraste(def(t.tenue), fila), "tenue / fila seleccionada");
        mira(contraste(def(t.acento), fila), "acento / fila seleccionada");
        mira(contraste(TEXTO_ASISTENTE, cab), "texto del asistente / cabecera");
        mira(contraste(TENUE_ASISTENTE, cab), "tenue del asistente / cabecera");
        mira(contraste(BLANCO, boton), "texto / botón");
        mira(contraste(TENUE_ASISTENTE, fondo), "tenue del asistente / fondo");
    }
    mira(contraste(BLANCO, def(t.pestana)), "texto / pestaña");
    mira(contraste(BLANCO, def(t.pestana_sel)), "texto / pestaña activa");
    mira(contraste(BLANCO, def(t.control)), "texto / control");
    return p;
}

} // namespace

int main() {
    /* la medida: blanco/negro = 21; un tema de pega (tenue gris medio sobre fondo gris) no pasa */
    OK(std::fabs(contraste(BLANCO, Rgb{0, 0, 0}) - 21.0) < 1e-9, "contraste blanco/negro %.3f", contraste(BLANCO, Rgb{0, 0, 0}));
    {
        TemaColores malo = tema_colores(Tema::gris);
        malo.fondo = tema_rgba8(90, 90, 90, 255);
        malo.tenue = TemaColor{0.55f, 0.55f, 0.55f, 1.f};
        const char* q = "";
        OK(peor(malo, &q) < MINIMO, "un tema de pega con poco contraste pasa (%.2f)", peor(malo, &q));
    }

    /* gris = lo de antes, valor a valor */
    const TemaColores& g = tema_colores(Tema::gris);
    OK(g.fondo == tema_rgba8(16, 17, 23, 255) && g.borde == tema_rgba8(255, 255, 255, 60) && g.sel == tema_rgba8(64, 140, 255, 70) &&
           g.sel_borde == tema_rgba8(96, 170, 255, 220),
       "gris: COL_FONDO/BORDE/SEL/SEL_BORDE");
    OK(tema_rgba8(1, 2, 3, 4) == 0x04030201u, "tema_rgba8 no empaca como IM_COL32");
    OK(igual(g.tenue, 0.66f, 0.68f, 0.74f, 1.f) && igual(g.acento, 1.f, 0.82f, 0.30f, 1.f) && igual(g.pestana, 0.17f, 0.19f, 0.25f, 1.f) &&
           igual(g.pestana_sel, 0.23f, 0.45f, 0.86f, 1.f) && igual(g.control, 0.27f, 0.31f, 0.42f, 1.f),
       "gris: COL_TENUE/ACENTO/PESTANA/PESTANA_SEL/CONTROL");
    OK(igual(g.control_encima, 0.26f, 0.59f, 0.98f, 0.40f) && igual(g.control_activo, 0.26f, 0.59f, 0.98f, 0.67f) &&
           igual(g.marca, 0.26f, 0.59f, 0.98f, 1.f) && igual(g.agarre, 0.24f, 0.52f, 0.88f, 1.f) &&
           igual(g.agarre_activo, 0.26f, 0.59f, 0.98f, 1.f),
       "gris: FrameBgHovered/Active, CheckMark, SliderGrab/Active de StyleColorsDark");
    OK(igual(g.boton, 0.26f, 0.59f, 0.98f, 0.40f) && igual(g.boton_encima, 0.26f, 0.59f, 0.98f, 1.f) &&
           igual(g.boton_activo, 0.06f, 0.53f, 0.98f, 1.f) && igual(g.cabecera, 0.26f, 0.59f, 0.98f, 0.31f) &&
           igual(g.cabecera_encima, 0.26f, 0.59f, 0.98f, 0.80f) && igual(g.cabecera_activa, 0.26f, 0.59f, 0.98f, 1.f) &&
           igual(g.separador, 0.43f, 0.43f, 0.50f, 0.50f),
       "gris: Button*, Header*, Separator de StyleColorsDark");

    /* los siete: claves, contraste, distintos */
    const char* const CLAVES[TEMA_NUM] = {"gris", "azul", "verde", "amarillo", "rojo", "naranja", "rosa"};
    for (int i = 0; i < TEMA_NUM; i++) {
        const Tema t = static_cast<Tema>(i);
        const TemaColores& c = tema_colores(t);
        OK(std::strcmp(tema_clave(t), CLAVES[i]) == 0, "clave %d: %s", i, tema_clave(t));
        Tema v = Tema::gris;
        OK(tema_de_clave(CLAVES[i], &v) && v == t, "tema_de_clave(%s)", CLAVES[i]);
        const char* q = "";
        const double p = peor(c, &q);
        OK(p >= MINIMO, "%s: contraste %.2f < %.1f en «%s»", CLAVES[i], p, MINIMO, q);
        std::printf("%-9s peor contraste %.2f:1 (%s)\n", CLAVES[i], p, q);
        /* el acento (texto destacado) es claro: nunca texto de color sobre claro (el amarillo incluido) */
        OK(lum(def(c.acento)) > 0.35, "%s: el acento no es claro (%.3f)", CLAVES[i], lum(def(c.acento)));
        OK(lum(de8(c.fondo)) < 0.02, "%s: el fondo no es oscuro (%.3f)", CLAVES[i], lum(de8(c.fondo)));
        if (i == 0) continue;
        OK(c.fondo != g.fondo && c.sel != g.sel && c.sel_borde != g.sel_borde && !igual(c.pestana_sel, g.pestana_sel.r, g.pestana_sel.g,
                                                                                          g.pestana_sel.b, g.pestana_sel.a),
           "%s: igual que gris en fondo, selección o pestaña activa", CLAVES[i]);
        for (int j = 1; j < i; j++) {
            const TemaColores& d = tema_colores(static_cast<Tema>(j));
            OK(d.fondo != c.fondo && d.sel != c.sel, "%s y %s: mismo fondo o selección", CLAVES[i], CLAVES[j]);
        }
    }
    Tema v = Tema::rojo;
    OK(!tema_de_clave("Azul", &v) && !tema_de_clave("", &v) && !tema_de_clave("azul ", &v) && !tema_de_clave("grey", &v) &&
           !tema_de_clave(nullptr, &v) && v == Tema::rojo,
       "tema_de_clave acepta lo que no es una clave");
    OK(std::strcmp(tema_clave(static_cast<Tema>(99)), "gris") == 0 && tema_colores(static_cast<Tema>(-1)).fondo == g.fondo,
       "fuera de rango no es gris");

    std::printf("tema: %d pruebas, %d fallos\n", pruebas, fallos);
    return fallos ? 1 : 0;
}
