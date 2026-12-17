/* RKO (11/11/26 19:48) — T7.21a (C): pruebas del rasterizador por software de lo que ImGui dibuja sobre la imagen (port/src/gfx/sobre_soft.cpp;
 * sobre.h: ss_componer, ss_guardar, ss_rasterizar…). Sin GPU, sin ventana y sin aurora: un contexto de ImGui hecho a mano (la fuente
 * de serie, ProggyClean) y figuras conocidas con sus píxeles:
 *   1. el fondo: la captura 1:1 (bit a bit), escalada al rectángulo de la imagen con franjas negras, y el gris sin captura;
 *   2. un rectángulo opaco: exactamente sus píxeles (los centros que caen dentro) y ninguno más;
 *   3. un rectángulo semitransparente: la mezcla «sobre» exacta en todos sus píxeles (la diagonal de sus dos triángulos, una vez);
 *   4. un cuadrilátero torcido semitransparente: ningún píxel pintado dos veces ni hueco en la arista compartida (regla arriba-izquierda);
 *   5. un círculo relleno con antialiasing: centro, exterior y área (π·r²);
 *   6. un degradado: interpolación del color entre vértices;
 *   7. el recorte de una orden (PushClipRect);
 *   8. texto: cada píxel de cada glifo, igual que su texel del atlas (también con eñe y tildes); al doble de tamaño, ~4 veces la tinta;
 *   9. un triángulo en los dos sentidos de giro: los mismos píxeles;
 *  10. una ventana de ImGui (Begin/Text/End): pinta dentro de su rectángulo y nada fuera;
 *  11. ss_guardar: los dibujos de un frame compuestos después de otro frame distinto salen igual que en el suyo;
 *  12. ss_componer → PNG, leído otra vez con libpng: igual que ss_rasterizar; y que no toca el búfer del fondo;
 *  13. ss_gx_a_rgba: las teselas de 4×4 de GX (AR + GB) a RGBA lineal.
 * Uso: test_sobre_soft DIR   (DIR: carpeta de la build para los PNG; DIR/directo.png es una muestra con varias figuras, para mirarla) */
#include <imgui.h>
#include <imgui_internal.h> /* ImTextCharFromUtf8 */
#include <png.h>

#include <chrono>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <sys/stat.h>
#include <vector>

#include "sobre.h"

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

namespace {

constexpr int W = 1280, H = 720;
using Img = std::vector<uint8_t>;

SobreMarco marco(float ww, float wh, float ix, float iy, float iw, float ih) {
    SobreMarco m{};
    m.win_w = ww, m.win_h = wh, m.img_x = ix, m.img_y = iy, m.img_w = iw, m.img_h = ih, m.ui = ih / 480.f;
    return m;
}

Img liso(uint8_t r, uint8_t g, uint8_t b) {
    Img f(640 * 480 * 4);
    for (size_t i = 0; i < 640 * 480; i++) f[4 * i] = r, f[4 * i + 1] = g, f[4 * i + 2] = b, f[4 * i + 3] = 255;
    return f;
}

template <typename F>
void frame(float w, float h, F&& dibuja) {
    ImGuiIO& io = ImGui::GetIO();
    io.DisplaySize = ImVec2(w, h);
    io.DeltaTime = 1.f / 60.f;
    ImGui::NewFrame();
    dibuja(ImGui::GetBackgroundDrawList());
    ImGui::Render();
}

Img raster(const SobreMarco& m, const uint8_t* fondo, const SsDibujos* d = nullptr) {
    int w = 0, h = 0;
    OK(ss_tam(&m, &w, &h) == 0, "ss_tam");
    Img o((size_t)w * h * 4, 7);
    OK(ss_rasterizar(d, &m, fondo, o.data()) == 0, "ss_rasterizar");
    return o;
}

const uint8_t* px(const Img& i, int w, int x, int y) { return &i[((size_t)y * w + x) * 4]; }
bool es(const uint8_t* p, int r, int g, int b) { return p[0] == r && p[1] == g && p[2] == b && p[3] == 255; }

/* píxeles distintos de (r, g, b) y su caja */
struct Caja {
    int n = 0, x0 = 1 << 30, y0 = 1 << 30, x1 = -1, y1 = -1;
};
Caja distintos(const Img& i, int w, int h, int r, int g, int b) {
    Caja c;
    for (int y = 0; y < h; y++)
        for (int x = 0; x < w; x++)
            if (!es(px(i, w, x, y), r, g, b)) {
                c.n++;
                c.x0 = std::min(c.x0, x), c.y0 = std::min(c.y0, y), c.x1 = std::max(c.x1, x), c.y1 = std::max(c.y1, y);
            }
    return c;
}

bool leer_png(const char* ruta, Img& rgb, int& w, int& h) {
    png_image im;
    std::memset(&im, 0, sizeof im);
    im.version = PNG_IMAGE_VERSION;
    if (!png_image_begin_read_from_file(&im, ruta)) return false;
    im.format = PNG_FORMAT_RGB;
    w = (int)im.width, h = (int)im.height;
    rgb.resize(PNG_IMAGE_SIZE(im));
    return png_image_finish_read(&im, nullptr, rgb.data(), 0, nullptr) != 0;
}

/* ------------------------------------------------------------------ 1 */
void prueba_fondo() {
    Img f(640 * 480 * 4);
    uint32_t s = 12345;
    for (auto& b : f) s = s * 1664525u + 1013904223u, b = (uint8_t)(s >> 24);
    const Img copia = f;
    frame(640, 480, [](ImDrawList*) {});
    {
        const SobreMarco m = marco(640, 480, 0, 0, 640, 480);
        const Img o = raster(m, f.data());
        int mal = 0;
        for (size_t i = 0; i < 640 * 480; i++)
            if (o[4 * i] != f[4 * i] || o[4 * i + 1] != f[4 * i + 1] || o[4 * i + 2] != f[4 * i + 2] || o[4 * i + 3] != 255) mal++;
        OK(mal == 0, "fondo 1:1: %d píxeles distintos de la captura", mal);
        OK(f == copia, "ss_rasterizar ha tocado el fondo");
    }
    frame(W, H, [](ImDrawList*) {});
    {
        const SobreMarco m = marco(W, H, 160, 0, 960, 720);
        const Img c = liso(200, 100, 50);
        const Img o = raster(m, c.data());
        OK(es(px(o, W, 10, 10), 0, 0, 0) && es(px(o, W, 1270, 700), 0, 0, 0), "las franjas no son negras");
        OK(es(px(o, W, 159, 300), 0, 0, 0) && es(px(o, W, 160, 300), 200, 100, 50), "borde izquierdo de la imagen");
        OK(es(px(o, W, 1119, 300), 200, 100, 50) && es(px(o, W, 1120, 300), 0, 0, 0), "borde derecho de la imagen");
        const Caja d = distintos(o, W, H, 0, 0, 0);
        OK(d.n == 960 * 720 && d.x0 == 160 && d.x1 == 1119 && d.y0 == 0 && d.y1 == 719, "la imagen ocupa %d px (%d-%d, %d-%d)", d.n, d.x0,
           d.x1, d.y0, d.y1);
        /* la captura escalada (bilineal): un borde vertical nítido en x = 320 cae en x = 160 + 480 = 640 de la ventana */
        Img b = liso(0, 0, 0);
        for (int y = 0; y < 480; y++)
            for (int x = 320; x < 640; x++) b[((size_t)y * 640 + x) * 4] = 255;
        const Img e = raster(m, b.data());
        OK(px(e, W, 636, 100)[0] == 0 && px(e, W, 643, 100)[0] == 255, "borde escalado: %d %d", px(e, W, 636, 100)[0], px(e, W, 643, 100)[0]);
        OK(px(e, W, 639, 100)[0] > 0 && px(e, W, 640, 100)[0] < 255 && px(e, W, 639, 100)[0] < px(e, W, 640, 100)[0],
           "transición bilineal del borde: %d %d", px(e, W, 639, 100)[0], px(e, W, 640, 100)[0]);
        const Img g = raster(m, nullptr);
        OK(es(px(g, W, 640, 360), 96, 96, 96) && es(px(g, W, 10, 10), 0, 0, 0), "sin captura: gris en la imagen y negro fuera");
    }
    {
        SobreMarco m = marco(0, 0, 0, 0, 0, 0);
        int w, h;
        uint8_t x[4];
        OK(ss_tam(&m, &w, &h) != 0 && ss_rasterizar(nullptr, &m, nullptr, x) != 0, "un marco vacío tiene que dar error");
        OK(ss_tam(nullptr, &w, &h) != 0, "marco NULL");
    }
}

/* ------------------------------------------------------------------ 2, 3, 4, 6, 7, 9 */
void prueba_figuras() {
    const SobreMarco m = marco(W, H, 0, 0, 960, 720);
    const Img negro = liso(0, 0, 0), color = liso(200, 100, 50);

    /* 2: rectángulo opaco */
    frame(W, H, [](ImDrawList* dl) { dl->AddRectFilled(ImVec2(10, 20), ImVec2(50, 40), IM_COL32(255, 0, 0, 255)); });
    {
        const Img o = raster(m, negro.data());
        int rojos = 0, otros = 0;
        for (int y = 0; y < H; y++)
            for (int x = 0; x < W; x++) {
                const uint8_t* p = px(o, W, x, y);
                const bool dentro = x >= 10 && x < 50 && y >= 20 && y < 40;
                if (es(p, 255, 0, 0)) rojos += dentro ? 1 : 1000000;
                else if (!es(p, 0, 0, 0)) otros++;
            }
        OK(rojos == 800 && otros == 0, "rectángulo opaco: %d rojos (800), %d de otro color", rojos, otros);
    }
    /* 3: semitransparente sobre un color: la mezcla exacta, también en la diagonal */
    frame(W, H, [](ImDrawList* dl) { dl->AddRectFilled(ImVec2(100, 100), ImVec2(200, 200), IM_COL32(0, 0, 255, 128)); });
    {
        const Img o = raster(m, color.data());
        int bien = 0, mal = 0;
        for (int y = 100; y < 200; y++)
            for (int x = 100; x < 200; x++) (es(px(o, W, x, y), 100, 50, 153) ? bien : mal)++;
        OK(bien == 10000 && mal == 0, "mezcla: %d bien, %d mal (p. ej. %d %d %d)", bien, mal, px(o, W, 150, 150)[0], px(o, W, 150, 150)[1],
           px(o, W, 150, 150)[2]);
        OK(es(px(o, W, 99, 150), 200, 100, 50) && es(px(o, W, 200, 150), 200, 100, 50) && es(px(o, W, 150, 99), 200, 100, 50) &&
               es(px(o, W, 150, 200), 200, 100, 50),
           "mezcla: se sale del rectángulo");
    }
    /* 4: cuadrilátero torcido, en posiciones con fracción, sin antialiasing: cada píxel, cero o una vez */
    frame(W, H, [](ImDrawList* dl) {
        const ImDrawListFlags f = dl->Flags;
        dl->Flags &= ~(ImDrawListFlags_AntiAliasedFill | ImDrawListFlags_AntiAliasedLines);
        dl->AddQuadFilled(ImVec2(300.3f, 100.7f), ImVec2(431.9f, 121.2f), ImVec2(402.4f, 233.6f), ImVec2(287.1f, 190.5f),
                          IM_COL32(255, 255, 255, 128));
        /* y un abanico de triángulos con el vértice común en el centro de un píxel */
        const ImVec2 c(600.5f, 160.5f);
        for (int k = 0; k < 12; k++) {
            const float a0 = (float)k * 0.5235988f, a1 = (float)(k + 1) * 0.5235988f;
            dl->AddTriangleFilled(c, ImVec2(c.x + 50.f * std::cos(a0), c.y + 50.f * std::sin(a0)),
                                  ImVec2(c.x + 50.f * std::cos(a1), c.y + 50.f * std::sin(a1)), IM_COL32(255, 255, 255, 128));
        }
        dl->Flags = f;
    });
    {
        const Img o = raster(m, negro.data());
        int una = 0, otras = 0, huecos = 0;
        for (int y = 90; y < 240; y++)
            for (int x = 280; x < 660; x++) {
                const int v = px(o, W, x, y)[0];
                if (v == 128) una++;
                else if (v != 0) otras++;
            }
        /* dentro del abanico (radio 40 seguro) no puede quedar ningún píxel sin pintar */
        for (int y = 120; y <= 200; y++)
            for (int x = 560; x <= 640; x++) {
                const float dx = (float)x + 0.5f - 600.5f, dy = (float)y + 0.5f - 160.5f;
                if (dx * dx + dy * dy < 40.f * 40.f && px(o, W, x, y)[0] == 0) huecos++;
            }
        OK(una > 15000 && otras == 0, "aristas compartidas: %d píxeles pintados una vez y %d con otro valor (dos veces)", una, otras);
        OK(huecos == 0, "aristas compartidas: %d huecos en el abanico", huecos);
    }
    /* 6: degradado horizontal de negro a blanco en 256 px */
    frame(W, H, [](ImDrawList* dl) {
        dl->AddRectFilledMultiColor(ImVec2(400, 300), ImVec2(656, 320), IM_COL32(0, 0, 0, 255), IM_COL32(255, 255, 255, 255),
                                    IM_COL32(255, 255, 255, 255), IM_COL32(0, 0, 0, 255));
    });
    {
        const Img o = raster(m, color.data());
        int peor = 0;
        for (int y : {300, 310, 319})
            for (int x = 400; x < 656; x++) {
                const int esp = (int)std::lround(((double)x + 0.5 - 400.0) / 256.0 * 255.0);
                const uint8_t* p = px(o, W, x, y);
                peor = std::max({peor, std::abs(p[0] - esp), std::abs(p[1] - esp), std::abs(p[2] - esp)});
            }
        OK(peor <= 1, "degradado: error máximo %d", peor);
    }
    /* 7: recorte */
    frame(W, H, [](ImDrawList* dl) {
        dl->PushClipRect(ImVec2(500, 400), ImVec2(520, 410), true);
        dl->AddRectFilled(ImVec2(300, 300), ImVec2(700, 500), IM_COL32(0, 255, 0, 255));
        dl->PopClipRect();
    });
    {
        const Img o = raster(m, negro.data());
        const Caja d = distintos(o, W, H, 0, 0, 0);
        OK(d.n == 200 && d.x0 == 500 && d.x1 == 519 && d.y0 == 400 && d.y1 == 409, "recorte: %d px en %d-%d, %d-%d", d.n, d.x0, d.x1, d.y0,
           d.y1);
    }
    /* 9: el mismo triángulo en los dos sentidos */
    Img t[2];
    for (int k = 0; k < 2; k++) {
        frame(W, H, [k](ImDrawList* dl) {
            const ImDrawListFlags f = dl->Flags;
            dl->Flags &= ~ImDrawListFlags_AntiAliasedFill;
            const ImVec2 a(50.2f, 500.9f), b(180.7f, 530.1f), c(90.4f, 650.6f);
            if (k == 0) dl->AddTriangleFilled(a, b, c, IM_COL32(255, 200, 0, 255));
            else dl->AddTriangleFilled(a, c, b, IM_COL32(255, 200, 0, 255));
            dl->Flags = f;
        });
        t[k] = raster(m, negro.data());
    }
    {
        const Caja d = distintos(t[0], W, H, 0, 0, 0);
        const double area = 0.5 * std::fabs((180.7 - 50.2) * (650.6 - 500.9) - (530.1 - 500.9) * (90.4 - 50.2));
        OK(t[0] == t[1], "el sentido de giro del triángulo cambia el resultado");
        OK(std::fabs(d.n - area) < area * 0.01, "triángulo: %d píxeles, área %.1f", d.n, area);
    }
}

/* ------------------------------------------------------------------ 5 */
void prueba_circulo() {
    const SobreMarco m = marco(W, H, 0, 0, 960, 720);
    const Img negro = liso(0, 0, 0);
    frame(W, H, [](ImDrawList* dl) { dl->AddCircleFilled(ImVec2(300, 300), 40, IM_COL32(255, 255, 255, 255), 64); });
    const Img o = raster(m, negro.data());
    double tinta = 0;
    int fuera = 0, dentro_mal = 0;
    for (int y = 0; y < H; y++)
        for (int x = 0; x < W; x++) {
            const int v = px(o, W, x, y)[0];
            const double dx = x + 0.5 - 300, dy = y + 0.5 - 300, r = std::sqrt(dx * dx + dy * dy);
            tinta += v / 255.0;
            if (r > 41.5 && v != 0) fuera++;
            if (r < 38.0 && v != 255) dentro_mal++;
        }
    const double area = 3.14159265358979 * 40 * 40;
    OK(fuera == 0 && dentro_mal == 0, "círculo: %d píxeles fuera y %d sin llenar dentro", fuera, dentro_mal);
    OK(std::fabs(tinta - area) < area * 0.02, "círculo: tinta %.1f frente a π·r² = %.1f", tinta, area);
}

/* ------------------------------------------------------------------ 8 */
double tinta_de(const Img& o, int w, int h) {
    double t = 0;
    for (int y = 0; y < h; y++)
        for (int x = 0; x < w; x++) t += px(o, w, x, y)[0] / 255.0;
    return t;
}

void prueba_texto() {
    const SobreMarco m = marco(W, H, 0, 0, 960, 720);
    const Img negro = liso(0, 0, 0);
    ImFont* fuente = ImGui::GetFont();
    unsigned char* atlas = nullptr;
    int aw = 0, ah = 0;
    ImGui::GetIO().Fonts->GetTexDataAsRGBA32(&atlas, &aw, &ah);
    const char* texto = "Hola 5A +12 ñ á ü É";
    for (const char* q : {"ñ", "á", "é", "í", "ó", "ú", "ü", "Ñ", "¿", "¡", "·", "×"}) {
        unsigned int c = 0;
        ImTextCharFromUtf8(&c, q, nullptr);
        OK(fuente->FindGlyphNoFallback((ImWchar)c) != nullptr, "la fuente de serie no trae «%s»", q);
    }
    frame(W, H, [&](ImDrawList* dl) { dl->AddText(ImVec2(20, 400), IM_COL32(255, 255, 255, 255), texto); });
    const Img o = raster(m, negro.data());
    /* lo esperado: cada glifo, texel a texel, en su sitio (ImGui redondea el origen hacia abajo y avanza AdvanceX) */
    Img esp(o.size(), 0);
    for (size_t i = 0; i < esp.size() / 4; i++) esp[4 * i + 3] = 255;
    float x = 20.f;
    int glifos = 0;
    for (const char* s = texto; *s;) {
        unsigned int c = 0;
        s += ImTextCharFromUtf8(&c, s, nullptr);
        const ImFontGlyph* g = fuente->FindGlyph((ImWchar)c);
        if (g->Visible) {
            const int gw = (int)std::lround(g->X1 - g->X0), gh = (int)std::lround(g->Y1 - g->Y0);
            const int tx = (int)std::lround(g->U0 * (float)aw), ty = (int)std::lround(g->V0 * (float)ah);
            for (int j = 0; j < gh; j++)
                for (int i = 0; i < gw; i++) {
                    const uint8_t a = atlas[((size_t)(ty + j) * aw + tx + i) * 4 + 3];
                    uint8_t* p = &esp[((size_t)(400 + (int)g->Y0 + j) * W + (size_t)((int)x + (int)g->X0 + i)) * 4];
                    p[0] = p[1] = p[2] = a;
                }
            glifos++;
        }
        x += g->AdvanceX;
    }
    int mal = 0;
    for (size_t i = 0; i < o.size(); i++)
        if (o[i] != esp[i]) mal++;
    const double tinta = tinta_de(o, W, H);
    OK(glifos == 13 && tinta > 100, "texto: %d glifos visibles, tinta %.1f", glifos, tinta);
    OK(mal == 0, "texto: %d bytes distintos del atlas", mal);

    /* al doble: casi cuatro veces la tinta. Algo menos: con el filtro bilineal, la tinta de los texeles del borde de cada glifo se
     * reparte con los píxeles de fuera de su rectángulo, que no se pintan (igual que en la GPU); en ProggyClean, que ajusta el
     * rectángulo a la tinta, se pierde un 10 % */
    frame(W, H, [&](ImDrawList* dl) { dl->AddText(fuente, fuente->FontSize * 2.f, ImVec2(20, 500), IM_COL32(255, 255, 255, 255), texto); });
    const Img o2 = raster(m, negro.data());
    const double tinta2 = tinta_de(o2, W, H);
    OK(tinta2 > 4 * tinta * 0.85 && tinta2 < 4 * tinta * 1.01, "texto ×2: tinta %.1f frente a 4 × %.1f", tinta2, tinta);
    /* color y alfa del texto: verde a media opacidad sobre negro → solo el canal verde, a la mitad */
    frame(W, H, [&](ImDrawList* dl) { dl->AddText(ImVec2(20, 400), IM_COL32(0, 255, 0, 128), texto); });
    const Img o3 = raster(m, negro.data());
    double r = 0, g = 0;
    for (size_t i = 0; i < o3.size() / 4; i++) r += o3[4 * i], g += o3[4 * i + 1] / 255.0;
    OK(r == 0 && std::fabs(g - tinta * 128 / 255) < tinta * 0.02, "texto de color: rojo %.0f, verde %.1f (tinta %.1f)", r, g, tinta);
}

/* ------------------------------------------------------------------ 10 */
void prueba_ventana() {
    const SobreMarco m = marco(W, H, 160, 0, 960, 720);
    const Img color = liso(200, 100, 50);
    for (int k = 0; k < 2; k++) { /* dos frames: la ventana aparece en el primero y ya tiene tamaño en el segundo */
        ImGuiIO& io = ImGui::GetIO();
        io.DisplaySize = ImVec2(W, H);
        io.DeltaTime = 1.f / 60.f;
        ImGui::NewFrame();
        ImGui::SetNextWindowPos(ImVec2(700, 450));
        ImGui::SetNextWindowSize(ImVec2(200, 100));
        ImGui::Begin("Prueba", nullptr, ImGuiWindowFlags_NoSavedSettings);
        ImGui::Text("hola desde ImGui");
        ImGui::End();
        ImGui::Render();
    }
    const Img o = raster(m, color.data());
    int dentro = 0, fuera = 0;
    for (int y = 0; y < H; y++)
        for (int x = 160; x < 1120; x++) {
            if (es(px(o, W, x, y), 200, 100, 50)) continue;
            (x >= 700 && x < 900 && y >= 450 && y < 550 ? dentro : fuera)++;
        }
    OK(dentro > 200 * 100 * 9 / 10 && fuera == 0, "ventana de ImGui: %d píxeles dentro (de 20000) y %d fuera", dentro, fuera);
}

/* ------------------------------------------------------------------ 11, 12 */
void prueba_guardar_y_png(const std::string& dir) {
    const SobreMarco m = marco(W, H, 160, 0, 960, 720);
    Img f(640 * 480 * 4);
    for (int y = 0; y < 480; y++)
        for (int x = 0; x < 640; x++) {
            uint8_t* p = &f[((size_t)y * 640 + x) * 4];
            p[0] = (uint8_t)(x * 255 / 639), p[1] = (uint8_t)(y * 255 / 479), p[2] = (uint8_t)((x ^ y) & 0xFF), p[3] = 0; /* A: se ignora */
        }
    const Img copia = f;
    auto figuras = [](ImDrawList* dl) {
        dl->AddRectFilled(ImVec2(0, 0), ImVec2(160, 720), IM_COL32(20, 20, 28, 255));
        dl->AddRectFilled(ImVec2(170, 60), ImVec2(420, 200), IM_COL32(0, 0, 0, 170), 8.f);
        dl->AddRect(ImVec2(170, 60), ImVec2(420, 200), IM_COL32(64, 191, 255, 255), 8.f, 0, 2.f);
        dl->AddText(ImVec2(180, 70), IM_COL32(64, 191, 255, 255), "P1 Naruto   5A  +2");
        dl->AddText(ImGui::GetFont(), 26.f, ImVec2(180, 90), IM_COL32(120, 255, 120, 255), "+2 ñandú");
        dl->AddCircleFilled(ImVec2(640, 360), 60, IM_COL32(255, 40, 40, 128));
        dl->AddCircle(ImVec2(640, 360), 60, IM_COL32(20, 0, 0, 255), 0, 1.5f);
        dl->AddLine(ImVec2(500, 500), ImVec2(900, 620), IM_COL32(255, 220, 60, 255), 3.f);
        dl->AddTriangleFilled(ImVec2(900, 100), ImVec2(1000, 140), ImVec2(930, 220), IM_COL32(140, 255, 90, 100));
    };
    frame(W, H, figuras);
    const Img ahora = raster(m, f.data());
    SsDibujos* d = ss_guardar();
    OK(d != nullptr, "ss_guardar");
    const Img guardado = raster(m, f.data(), d);
    OK(guardado == ahora, "los dibujos guardados no dan lo mismo que los del frame");
    frame(W, H, [](ImDrawList* dl) { dl->AddRectFilled(ImVec2(300, 300), ImVec2(900, 500), IM_COL32(255, 0, 255, 255)); });
    const Img otro = raster(m, f.data());
    const Img despues = raster(m, f.data(), d);
    OK(otro != ahora, "el segundo frame tendría que ser distinto");
    OK(despues == ahora, "los dibujos guardados cambian al dibujar otro frame");

    const std::string ruta = dir + "/guardado.png", ruta2 = dir + "/directo.png";
    OK(ss_componer_guardado(d, &m, f.data(), ruta.c_str()) == 0, "ss_componer_guardado");
    frame(W, H, figuras);
    OK(ss_componer(&m, f.data(), ruta2.c_str()) == 0, "ss_componer");
    OK(f == copia, "ss_componer ha tocado el fondo");
    for (const std::string& r : {ruta, ruta2}) {
        Img rgb;
        int w = 0, h = 0, mal = 0;
        OK(leer_png(r.c_str(), rgb, w, h) && w == W && h == H, "no se lee %s (%d×%d)", r.c_str(), w, h);
        if (w == W && h == H)
            for (size_t i = 0; i < (size_t)W * H; i++)
                if (rgb[3 * i] != ahora[4 * i] || rgb[3 * i + 1] != ahora[4 * i + 1] || rgb[3 * i + 2] != ahora[4 * i + 2]) mal++;
        OK(mal == 0, "%s: %d píxeles distintos del lienzo", r.c_str(), mal);
    }
    OK(ss_componer(&m, f.data(), (dir + "/no/existe/x.png").c_str()) != 0, "una ruta imposible tiene que dar error");
    ss_liberar(d);
    ss_liberar(nullptr);

    /* coste (informativo): la composición de un frame de 1280×720 */
    frame(W, H, figuras);
    Img o((size_t)W * H * 4);
    const auto t0 = std::chrono::steady_clock::now();
    for (int k = 0; k < 20; k++) ss_rasterizar(nullptr, &m, f.data(), o.data());
    const double ms = std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - t0).count() / 20;
    std::printf("sobre_soft: componer 1280×720 (fondo + figuras, sin PNG): %.2f ms\n", ms);
}

/* ------------------------------------------------------------------ 13 */
void prueba_gx() {
    Img rgba(640 * 480 * 4), gx(640 * 480 * 4), o(640 * 480 * 4, 9);
    uint32_t s = 99;
    for (auto& b : rgba) s = s * 1664525u + 1013904223u, b = (uint8_t)(s >> 24);
    for (int y = 0; y < 480; y++)
        for (int x = 0; x < 640; x++) {
            const uint8_t* p = &rgba[((size_t)y * 640 + x) * 4];
            uint8_t* t = &gx[((size_t)(y / 4) * 160 + x / 4) * 64];
            const int i = (y % 4) * 4 + x % 4;
            t[2 * i] = p[3], t[2 * i + 1] = p[0], t[32 + 2 * i] = p[1], t[32 + 2 * i + 1] = p[2];
        }
    ss_gx_a_rgba(gx.data(), o.data());
    int mal = 0;
    for (size_t i = 0; i < 640 * 480; i++)
        if (o[4 * i] != rgba[4 * i] || o[4 * i + 1] != rgba[4 * i + 1] || o[4 * i + 2] != rgba[4 * i + 2] || o[4 * i + 3] != 255) mal++;
    OK(mal == 0, "ss_gx_a_rgba: %d píxeles mal", mal);
}

} // namespace

int main(int argc, char** argv) {
    if (argc < 2) {
        std::fprintf(stderr, "uso: test_sobre_soft DIR\n");
        return 2;
    }
    const std::string dir = argv[1];
    mkdir(dir.c_str(), 0777);

    OK(ss_guardar() == nullptr, "ss_guardar sin contexto de ImGui tiene que dar NULL");
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO();
    io.IniFilename = nullptr, io.LogFilename = nullptr;
    io.Fonts->AddFontDefault();
    unsigned char* atlas = nullptr;
    int aw = 0, ah = 0;
    io.Fonts->GetTexDataAsRGBA32(&atlas, &aw, &ah);
    io.Fonts->SetTexID((ImTextureID)1); /* lo que haría el backend al subir la textura */
    io.BackendFlags |= ImGuiBackendFlags_RendererHasVtxOffset;
    OK(atlas != nullptr && aw > 0 && ah > 0, "sin atlas de fuentes");
    {
        SobreMarco m = marco(64, 48, 0, 0, 64, 48);
        Img o(64 * 48 * 4);
        OK(ss_rasterizar(nullptr, &m, nullptr, o.data()) == 0 && es(px(o, 64, 5, 5), 96, 96, 96), "antes del primer frame: solo el fondo");
    }

    prueba_fondo();
    prueba_figuras();
    prueba_circulo();
    prueba_texto();
    prueba_ventana();
    prueba_guardar_y_png(dir);
    prueba_gx();

    ImGui::DestroyContext();
    std::printf("sobre_soft: %d pruebas, %d fallos (PNG en %s)\n", pruebas, fallos, dir.c_str());
    return fallos ? 1 : 0;
}
