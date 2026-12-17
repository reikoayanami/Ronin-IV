/* RKO (15/11/26 12:11) — T8.3b (B): los siete temas de color de las ventanas del port (tema.h). `gris` copia las constantes de antes (entreno_menu.cpp,
 * T7.21b) y el estilo de serie de ImGui 1.91.9b (StyleColorsDark, imgui_draw.cpp): NO tocar sus valores (la prueba los compara uno a
 * uno). Los otros seis salen de unas pocas cifras por matiz (Matiz, abajo): fondo y pestañas oscuros tenidos, el color en la pestaña
 * activa, la selección, el borde de la fila y los controles, y un acento claro para el texto destacado. Elegidos con
 * build/t83b/b/paleta2.py; test_tema comprueba su contraste. */
#include "tema.h"

#include <cstring>

namespace {

constexpr TemaColor F(float r, float g, float b, float a = 1.f) { return TemaColor{r, g, b, a}; }
constexpr TemaColor B8(unsigned r, unsigned g, unsigned b, float a = 1.f) {
    return TemaColor{static_cast<float>(r) / 255.f, static_cast<float>(g) / 255.f, static_cast<float>(b) / 255.f, a};
}

/* gris: lo de hoy, valor a valor */
constexpr TemaColores GRIS = {
    tema_rgba8(16, 17, 23, 255),   /* COL_FONDO */
    tema_rgba8(255, 255, 255, 60), /* COL_BORDE */
    tema_rgba8(64, 140, 255, 70),  /* COL_SEL */
    tema_rgba8(96, 170, 255, 220), /* COL_SEL_BORDE */
    F(0.66f, 0.68f, 0.74f),        /* COL_TENUE */
    F(1.f, 0.82f, 0.30f),          /* COL_ACENTO */
    F(0.17f, 0.19f, 0.25f),        /* COL_PESTANA */
    F(0.23f, 0.45f, 0.86f),        /* COL_PESTANA_SEL */
    F(0.27f, 0.31f, 0.42f),        /* COL_CONTROL */
    /* StyleColorsDark */
    F(0.26f, 0.59f, 0.98f, 0.40f), /* FrameBgHovered */
    F(0.26f, 0.59f, 0.98f, 0.67f), /* FrameBgActive */
    F(0.26f, 0.59f, 0.98f, 1.00f), /* CheckMark */
    F(0.24f, 0.52f, 0.88f, 1.00f), /* SliderGrab */
    F(0.26f, 0.59f, 0.98f, 1.00f), /* SliderGrabActive */
    F(0.26f, 0.59f, 0.98f, 0.40f), /* Button */
    F(0.26f, 0.59f, 0.98f, 1.00f), /* ButtonHovered */
    F(0.06f, 0.53f, 0.98f, 1.00f), /* ButtonActive */
    F(0.26f, 0.59f, 0.98f, 0.31f), /* Header */
    F(0.26f, 0.59f, 0.98f, 0.80f), /* HeaderHovered */
    F(0.26f, 0.59f, 0.98f, 1.00f), /* HeaderActive */
    F(0.43f, 0.43f, 0.50f, 0.50f), /* Separator (= Border de StyleColorsDark) */
};

/* un matiz: lo que cambia de un tema a otro (RGB de 0-255) */
struct Matiz {
    unsigned fondo[3];     /* fondo de la ventana (muy oscuro, con un toque del color) */
    unsigned borde[3];     /* borde de la ventana y separadores (claro; con alfa) */
    unsigned sel[4];       /* fila seleccionada (RGBA: alfa bajo sobre el fondo) */
    unsigned sel_borde[3]; /* su borde */
    unsigned acento[3];    /* texto destacado (claro) */
    unsigned pestana[3];   /* pestaña sin elegir */
    unsigned activa[3];    /* pestaña elegida (texto blanco encima: ≥ 4,5:1) */
    unsigned control[3];   /* fondo de casillas y deslizadores */
    unsigned base[3];      /* el color «puro» de los widgets de ImGui (marca, deslizador, encima, botones, Selectable) */
};

constexpr TemaColores tenido(const Matiz& m) {
    return TemaColores{
        tema_rgba8(m.fondo[0], m.fondo[1], m.fondo[2], 255),
        tema_rgba8(m.borde[0], m.borde[1], m.borde[2], 70),
        tema_rgba8(m.sel[0], m.sel[1], m.sel[2], m.sel[3]),
        tema_rgba8(m.sel_borde[0], m.sel_borde[1], m.sel_borde[2], 220),
        GRIS.tenue, /* el texto tenue no cambia: neutro y legible en todos */
        B8(m.acento[0], m.acento[1], m.acento[2]),
        B8(m.pestana[0], m.pestana[1], m.pestana[2]),
        B8(m.activa[0], m.activa[1], m.activa[2]),
        B8(m.control[0], m.control[1], m.control[2]),
        B8(m.base[0], m.base[1], m.base[2], 0.40f), /* control encima */
        B8(m.base[0], m.base[1], m.base[2], 0.67f), /* control activo */
        B8(m.acento[0], m.acento[1], m.acento[2]),  /* marca de la casilla: el acento, que destaca sobre el control */
        B8(m.base[0], m.base[1], m.base[2]),        /* agarre del deslizador */
        B8(m.acento[0], m.acento[1], m.acento[2]),  /* agarre al arrastrar */
        B8(m.base[0], m.base[1], m.base[2], 0.40f), /* botón */
        B8(m.activa[0], m.activa[1], m.activa[2]),  /* botón encima: el de la pestaña activa (texto blanco legible) */
        B8(m.base[0], m.base[1], m.base[2]),        /* botón pulsado */
        /* cabecera (Selectable elegido del asistente): como la fila seleccionada del menú (con el color puro al 31 %, el tenue del
         * asistente no llegaba a 4,5:1 en verde, amarillo y naranja) */
        B8(m.sel[0], m.sel[1], m.sel[2], static_cast<float>(m.sel[3]) / 255.f),
        B8(m.sel[0], m.sel[1], m.sel[2], 0.45f), /* cabecera encima */
        B8(m.sel[0], m.sel[1], m.sel[2], 0.60f), /* cabecera activa */
        B8(m.borde[0], m.borde[1], m.borde[2], 0.45f),
    };
}

constexpr Matiz AZUL = {{13, 18, 32}, {150, 190, 255}, {60, 130, 240, 72}, {110, 170, 255}, {140, 200, 255},
                        {36, 48, 78},  {40, 96, 200},   {58, 76, 118},      {77, 143, 250}};
constexpr Matiz VERDE = {{12, 24, 17}, {150, 230, 170}, {50, 170, 90, 64}, {110, 220, 140}, {140, 235, 160},
                         {30, 58, 42}, {28, 120, 64},   {52, 92, 68},      {69, 184, 107}};
constexpr Matiz AMARILLO = {{26, 23, 10}, {250, 220, 120}, {200, 160, 30, 56}, {250, 210, 80}, {255, 215, 90},
                            {62, 54, 24}, {128, 100, 10},  {92, 82, 40},       {219, 179, 41}};
constexpr Matiz ROJO = {{30, 12, 14}, {255, 160, 160}, {240, 70, 70, 70}, {255, 120, 120}, {255, 150, 140},
                        {72, 32, 36}, {176, 40, 46},   {110, 52, 58},     {230, 77, 77}};
constexpr Matiz NARANJA = {{30, 18, 10}, {255, 190, 140}, {240, 120, 30, 64}, {255, 160, 80}, {255, 180, 100},
                           {74, 46, 26}, {170, 80, 16},   {112, 74, 46},      {240, 133, 41}};
constexpr Matiz ROSA = {{30, 13, 26}, {255, 170, 220}, {240, 90, 180, 70}, {255, 130, 200}, {255, 160, 215},
                        {70, 34, 62}, {170, 48, 128},  {106, 56, 96},      {230, 92, 173}};

const TemaColores TEMAS[TEMA_NUM] = {GRIS, tenido(AZUL), tenido(VERDE), tenido(AMARILLO), tenido(ROJO), tenido(NARANJA), tenido(ROSA)};
const char* const CLAVES[TEMA_NUM] = {"gris", "azul", "verde", "amarillo", "rojo", "naranja", "rosa"};

int indice(Tema t) {
    const int i = static_cast<int>(t);
    return i >= 0 && i < TEMA_NUM ? i : 0;
}

} // namespace

const TemaColores& tema_colores(Tema t) { return TEMAS[indice(t)]; }

const char* tema_clave(Tema t) { return CLAVES[indice(t)]; }

bool tema_de_clave(const char* clave, Tema* t) {
    if (clave == nullptr) return false;
    for (int i = 0; i < TEMA_NUM; i++)
        if (std::strcmp(clave, CLAVES[i]) == 0) {
            if (t != nullptr) *t = static_cast<Tema>(i);
            return true;
        }
    return false;
}
