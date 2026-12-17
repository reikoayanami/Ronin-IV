/* RKO (13/11/26 20:57) — T7.24a (B): pruebas de los marcos decorativos de las bandas (port/src/gfx/marcos.cpp; marcos.h). Sin GPU, sin ventana y sin
 * aurora: ImGui a mano (como test_sobre_soft) y la composición por software de sobre_soft (con las texturas registradas, ss_textura).
 *   1. los patrones: deterministas, del tamaño pedido, oscuros y tenues (luminancia media y contraste acotados), y el mismo dibujo a
 *      otra resolución (en función de la altura);
 *   2. PNG: ida y vuelta RGB; gris, gris+alfa, paleta con tRNS, RGBA de 16 bits y entrelazado leídos a RGBA8; uno dañado, uno que no
 *      es PNG y uno que no existe dan error con mensaje;
 *   3. la geometría de las bandas (mc_bandas) y la UV «cubrir» (mc_uv);
 *   4. el estado MENÚ ↔ escena (mc_estado_paso): encendido con imagen o menú, apagado con MC_ESPERA frames de escena seguidos (la escena
 *      suelta no lo mueve), quieto con frames vacíos, fundidos de MC_SUBIR y MC_BAJAR frames exactos;
 *   5. el dibujo (mc_dibujar) compuesto con sobre_soft: el marco SOLO en las bandas (la imagen, bit a bit igual que sin marco), las
 *      bandas iguales a la textura muestreada, el filo junto a la imagen, las bandas interiores de MENÚ con su alfa, nada en el
 *      combate a 16:9, nada con «negras», un marco que no carga = negras, y un PNG de la carpeta (SCON4_MARCOS_DIR);
 *   6. deja para mirarlas: prueba_marcos/marco_43.png (combate 4:3 en ventana 16:9), marco_menu169.png (frame de MENÚ a 16:9),
 *      marco_ejemplo.png (el asanoha de la carpeta) y serie_960.png / asanoha_960.png (los patrones solos).
 * Uso: test_marcos DIR                       (DIR: carpeta de la build para los PNG)
 *      test_marcos --ejemplo RUTA [ANCHO ALTO] el marco de ejemplo de la sesión (asanoha, 1920×1080 por defecto) en RUTA */
#include <imgui.h>
#include <png.h>

#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <sys/stat.h>
#include <vector>

#include "entreno.h"
#include "marcos.h"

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

using Img = std::vector<uint8_t>;
std::string DIR;

uint64_t fnv(const uint8_t* p, size_t n) {
    uint64_t h = 1469598103934665603ull;
    for (size_t i = 0; i < n; i++) h = (h ^ p[i]) * 1099511628211ull;
    return h;
}

float lum(const uint8_t* p) { return 0.2126f * p[0] + 0.7152f * p[1] + 0.0722f * p[2]; }

/* ------------------------------------------------------------------ 1. patrones ---- */
void patrones() {
    for (int pat : {MC_SEIGAIHA, MC_ASANOHA}) {
        const char* nom = pat == MC_SEIGAIHA ? "seigaiha" : "asanoha";
        Img a(960 * 540 * 4), b(960 * 540 * 4, 7);
        OK(mc_generar(pat, 960, 540, a.data()) == 0, "%s: generar", nom);
        OK(mc_generar(pat, 960, 540, b.data()) == 0 && a == b, "%s: no es determinista", nom);
        double s = 0;
        float mn = 1e9f, mx = -1e9f;
        bool alfa = true;
        for (size_t i = 0; i < 960 * 540; i++) {
            const float l = lum(&a[4 * i]);
            s += l, mn = std::min(mn, l), mx = std::max(mx, l);
            alfa = alfa && a[4 * i + 3] == 255;
        }
        const double media = s / (960.0 * 540.0);
        std::printf("  %s 960×540: luminancia media %.1f, mín %.1f, máx %.1f, fnv %016llx\n", nom, media, mn, mx, (unsigned long long)fnv(a.data(), a.size()));
        OK(alfa, "%s: A != 255", nom);
        OK(media > 8 && media < 32, "%s: no es oscuro y tenue (media %.1f)", nom, media);
        OK(mx < 80 && mx - mn > 15, "%s: las líneas no se ven o destacan demasiado (%.1f-%.1f)", nom, mn, mx);
        OK(mc_escribir_png((DIR + "/" + nom + "_960.png").c_str(), a.data(), 960, 540) == 0, "%s: escribir muestra", nom);
        /* el mismo dibujo al doble: reducido 2×2 se parece al de 960 (las líneas, más finas en proporción, cambian algo) */
        Img c(1920 * 1080 * 4);
        OK(mc_generar(pat, 1920, 1080, c.data()) == 0, "%s: 1920", nom);
        double dif = 0;
        for (int y = 0; y < 540; y++)
            for (int x = 0; x < 960; x++) {
                float l2 = 0;
                for (int k = 0; k < 4; k++) l2 += lum(&c[(((size_t)(2 * y + k / 2)) * 1920 + 2 * x + k % 2) * 4]);
                dif += std::fabs(l2 / 4 - lum(&a[((size_t)y * 960 + x) * 4]));
            }
        dif /= 960.0 * 540.0;
        std::printf("  %s: |1920 reducido − 960| medio %.2f niveles\n", nom, dif);
        OK(dif < 4.0, "%s: otra resolución, otro dibujo (%.2f)", nom, dif);
    }
    OK(mc_generar(7, 16, 9, nullptr) != 0, "patrón que no existe");
    Img x(16 * 9 * 4);
    OK(mc_generar(7, 16, 9, x.data()) != 0, "patrón 7");
    OK(mc_generar(MC_SEIGAIHA, 0, 9, x.data()) != 0, "ancho 0");
}

/* ------------------------------------------------------------------ 2. PNG ---- */
/* un PNG escrito a mano con libpng (tipo de color, profundidad, paleta, tRNS, entrelazado) */
bool png_a_mano(const std::string& ruta, int w, int h, int tipo, int bits, const std::vector<uint8_t>& filas, int entrelazado = 0,
                const std::vector<png_color>* pal = nullptr, const std::vector<uint8_t>* trns = nullptr) {
    FILE* f = std::fopen(ruta.c_str(), "wb");
    if (!f) return false;
    png_structp png = png_create_write_struct(PNG_LIBPNG_VER_STRING, nullptr, nullptr, nullptr);
    png_infop info = png_create_info_struct(png);
    if (setjmp(png_jmpbuf(png))) {
        png_destroy_write_struct(&png, &info);
        std::fclose(f);
        return false;
    }
    png_init_io(png, f);
    png_set_IHDR(png, info, w, h, bits, tipo, entrelazado ? PNG_INTERLACE_ADAM7 : PNG_INTERLACE_NONE, PNG_COMPRESSION_TYPE_DEFAULT,
                 PNG_FILTER_TYPE_DEFAULT);
    if (pal) png_set_PLTE(png, info, pal->data(), (int)pal->size());
    if (trns) png_set_tRNS(png, info, trns->data(), (int)trns->size(), nullptr);
    png_write_info(png, info);
    const size_t fb = filas.size() / h;
    std::vector<png_bytep> p(h);
    for (int y = 0; y < h; y++) p[y] = (png_bytep)&filas[y * fb];
    png_write_image(png, p.data());
    png_write_end(png, nullptr);
    png_destroy_write_struct(&png, &info);
    return std::fclose(f) == 0;
}

void png() {
    char err[200];
    int w = 0, h = 0;
    uint8_t* p = nullptr;
    /* ida y vuelta RGB (la A se pierde: 255) */
    Img a(37 * 23 * 4);
    for (size_t i = 0; i < a.size(); i++) a[i] = (uint8_t)(i * 31 + 7);
    const std::string r1 = DIR + "/rgb.png";
    OK(mc_escribir_png(r1.c_str(), a.data(), 37, 23) == 0, "escribir");
    OK(mc_leer_png(r1.c_str(), &w, &h, &p, err, sizeof err) == 0 && w == 37 && h == 23, "leer RGB: %s", err);
    bool igual = p != nullptr;
    for (size_t i = 0; igual && i < (size_t)37 * 23; i++)
        igual = p[4 * i] == a[4 * i] && p[4 * i + 1] == a[4 * i + 1] && p[4 * i + 2] == a[4 * i + 2] && p[4 * i + 3] == 255;
    OK(igual, "RGB de ida y vuelta distinto");
    std::free(p), p = nullptr;
    /* gris de 8 bits */
    OK(png_a_mano(DIR + "/gris.png", 3, 2, PNG_COLOR_TYPE_GRAY, 8, {10, 20, 30, 40, 50, 60}), "gris a mano");
    OK(mc_leer_png((DIR + "/gris.png").c_str(), &w, &h, &p, err, sizeof err) == 0 && w == 3 && h == 2, "gris: %s", err);
    OK(p && p[4 * 4] == 50 && p[4 * 4 + 1] == 50 && p[4 * 4 + 2] == 50 && p[4 * 4 + 3] == 255, "gris → RGBA");
    std::free(p), p = nullptr;
    /* gris + alfa */
    OK(png_a_mano(DIR + "/grisa.png", 2, 1, PNG_COLOR_TYPE_GRAY_ALPHA, 8, {100, 7, 200, 250}), "gris+alfa a mano");
    OK(mc_leer_png((DIR + "/grisa.png").c_str(), &w, &h, &p, err, sizeof err) == 0, "gris+alfa: %s", err);
    OK(p && p[0] == 100 && p[2] == 100 && p[3] == 7 && p[4] == 200 && p[7] == 250, "gris+alfa → RGBA");
    std::free(p), p = nullptr;
    /* paleta de 4 bits con tRNS */
    std::vector<png_color> pal = {{255, 0, 0}, {0, 255, 0}, {0, 0, 255}};
    std::vector<uint8_t> trns = {255, 128};
    OK(png_a_mano(DIR + "/paleta.png", 3, 1, PNG_COLOR_TYPE_PALETTE, 4, {0x01, 0x20}, 0, &pal, &trns), "paleta a mano");
    OK(mc_leer_png((DIR + "/paleta.png").c_str(), &w, &h, &p, err, sizeof err) == 0 && w == 3, "paleta: %s", err);
    OK(p && p[0] == 255 && p[3] == 255 && p[5] == 255 && p[7] == 128 && p[10] == 255 && p[11] == 255, "paleta → RGBA");
    std::free(p), p = nullptr;
    /* RGBA de 16 bits entrelazado */
    std::vector<uint8_t> f16;
    for (int y = 0; y < 9; y++)
        for (int x = 0; x < 11; x++)
            for (int k = 0; k < 4; k++) f16.push_back((uint8_t)(x * 20 + k)), f16.push_back(0x80);
    OK(png_a_mano(DIR + "/rgba16.png", 11, 9, PNG_COLOR_TYPE_RGBA, 16, f16, 1), "RGBA16 a mano");
    OK(mc_leer_png((DIR + "/rgba16.png").c_str(), &w, &h, &p, err, sizeof err) == 0 && w == 11 && h == 9, "RGBA16: %s", err);
    OK(p && p[(8 * 11 + 5) * 4] == 100 && p[(8 * 11 + 5) * 4 + 3] == 103, "RGBA16 entrelazado → RGBA8");
    std::free(p), p = nullptr;
    /* errores */
    OK(mc_leer_png((DIR + "/no_existe.png").c_str(), &w, &h, &p, err, sizeof err) != 0 && p == nullptr && std::strstr(err, "no se puede abrir"),
       "no existe: «%s»", err);
    { FILE* f = std::fopen((DIR + "/texto.png").c_str(), "wb"); std::fputs("esto no es un PNG\n", f); std::fclose(f); }
    OK(mc_leer_png((DIR + "/texto.png").c_str(), &w, &h, &p, err, sizeof err) != 0 && std::strstr(err, "no es un PNG"), "no PNG: «%s»", err);
    { /* cortado a la mitad */
        FILE* f = std::fopen(r1.c_str(), "rb");
        std::vector<uint8_t> b(100000);
        const size_t n = std::fread(b.data(), 1, b.size(), f);
        std::fclose(f);
        f = std::fopen((DIR + "/cortado.png").c_str(), "wb");
        std::fwrite(b.data(), 1, n / 2, f);
        std::fclose(f);
    }
    OK(mc_leer_png((DIR + "/cortado.png").c_str(), &w, &h, &p, err, sizeof err) != 0 && p == nullptr && std::strstr(err, "dañado"),
       "cortado: «%s»", err);
}

/* ------------------------------------------------------------------ 3. geometría ---- */
SobreMarco marco(float ww, float wh, float ix, float iy, float iw, float ih) {
    SobreMarco m{};
    m.win_w = ww, m.win_h = wh, m.img_x = ix, m.img_y = iy, m.img_w = iw, m.img_h = ih, m.ui = ih / 480.f;
    return m;
}
bool igual(const McRect& r, float x0, float y0, float x1, float y1) { return r.x0 == x0 && r.y0 == y0 && r.x1 == x1 && r.y1 == y1; }

void geometria() {
    McBandas b;
    SobreMarco m = marco(1280, 720, 160, 0, 960, 720); /* 4:3 en 16:9 */
    mc_bandas(&m, &b);
    OK(b.n_fuera == 2 && igual(b.fuera[0], 0, 0, 160, 720) && igual(b.fuera[1], 1120, 0, 1280, 720) && !b.ancha && b.n_dentro == 0,
       "4:3 en 16:9: %d fuera, ancha %d", b.n_fuera, b.ancha);
    m = marco(1280, 720, 0, 0, 1280, 720); /* 16:9 entera */
    mc_bandas(&m, &b);
    OK(b.n_fuera == 0 && b.ancha && b.n_dentro == 2 && igual(b.dentro[0], 0, 0, 160, 720) && igual(b.dentro[1], 1120, 0, 1280, 720) &&
           igual(b.centro, 160, 0, 1120, 720),
       "16:9 entera");
    m = marco(1024, 768, 0, 96, 1024, 576); /* 16:9 en 4:3: arriba y abajo fuera, a los lados dentro */
    mc_bandas(&m, &b);
    OK(b.n_fuera == 2 && igual(b.fuera[0], 0, 0, 1024, 96) && igual(b.fuera[1], 0, 672, 1024, 768) && b.n_dentro == 2 &&
           igual(b.centro, 128, 96, 896, 672),
       "16:9 en 4:3: %d fuera", b.n_fuera);
    m = marco(800, 600, 0, 0, 800, 600); /* 4:3 en 4:3 */
    mc_bandas(&m, &b);
    OK(b.n_fuera == 0 && b.n_dentro == 0 && !b.ancha, "4:3 en 4:3: nada");
    m = marco(2560, 1080, 320, 0, 1920, 1080); /* 16:9 en 21:9 */
    mc_bandas(&m, &b);
    OK(b.n_fuera == 2 && b.n_dentro == 2 && igual(b.centro, 560, 0, 2000, 1080), "16:9 en 21:9");
    float u, v;
    mc_uv(1280, 720, 1920, 1080, 0, 0, &u, &v);
    OK(u == 0.f && v == 0.f, "uv 16:9 (0,0)");
    mc_uv(1280, 720, 1920, 1080, 1280, 720, &u, &v);
    OK(std::fabs(u - 1.f) < 1e-6f && std::fabs(v - 1.f) < 1e-6f, "uv 16:9 (W,H)");
    mc_uv(1024, 768, 1920, 1080, 0, 0, &u, &v); /* 4:3: se recorta a los lados, centrado */
    OK(std::fabs(u - 0.125f) < 1e-5f && v == 0.f, "uv 4:3 recorte: %g %g", u, v);
    mc_uv(2560, 1080, 1920, 1080, 0, 1080, &u, &v); /* 21:9: arriba y abajo */
    OK(u == 0.f && std::fabs(v - (1.f - (1.f - 1920.f * 1080.f / 2560.f / 1080.f) * 0.5f)) < 1e-5f, "uv 21:9: %g", v);
}

/* ------------------------------------------------------------------ 4. estado ---- */
void estado() {
    McEstado e{1, 1.f, 0};
    mc_estado_paso(&e, 0);
    OK(e.menu == 1 && e.alfa == 1.f, "vacío: quieto");
    /* escena suelta (menos de MC_ESPERA frames) entre imágenes: ni se mueve (lo de los logotipos) */
    for (int i = 0; i + 1 < MC_ESPERA; i++) mc_estado_paso(&e, MC_VISTO_ESCENA);
    mc_estado_paso(&e, MC_VISTO_IMAGEN | MC_VISTO_ESCENA);
    OK(e.menu == 1 && e.alfa == 1.f, "escena suelta: quieto (%g)", e.alfa);
    for (int i = 0; i + 1 < MC_ESPERA; i++) mc_estado_paso(&e, MC_VISTO_ESCENA);
    mc_estado_paso(&e, 0); /* un frame vacío corta la cuenta */
    mc_estado_paso(&e, MC_VISTO_ESCENA);
    OK(e.menu == 1 && e.alfa == 1.f, "escena, vacío, escena: quieto");
    mc_estado_paso(&e, 0);
    int n = 0;
    while (e.alfa > 0.f && n < 100) mc_estado_paso(&e, MC_VISTO_ESCENA), n++;
    OK(e.menu == 0 && n == MC_ESPERA - 1 + MC_BAJAR, "apagar en %d frames (MC_ESPERA − 1 + MC_BAJAR = %d)", n, MC_ESPERA - 1 + MC_BAJAR);
    for (int i = 0; i < 30; i++) mc_estado_paso(&e, 0);
    OK(e.menu == 0 && e.alfa == 0.f, "negros de carga: quieto apagado");
    mc_estado_paso(&e, MC_VISTO_IMAGEN | MC_VISTO_ESCENA);
    OK(e.menu == 1 && e.alfa > 0.f, "imagen con escena (el primer frame de un menú): enciende");
    n = 1;
    while (e.alfa < 1.f && n < 100) mc_estado_paso(&e, MC_VISTO_MENU), n++;
    OK(n == MC_SUBIR, "encender en %d frames (MC_SUBIR %d)", n, MC_SUBIR);
    mc_estado_paso(&e, MC_VISTO_MENU);
    OK(e.menu == 1 && e.alfa == 1.f, "menú: sigue");
    /* menú → negro → menú: ni un frame apagado */
    for (int i = 0; i < 12; i++) mc_estado_paso(&e, 0);
    mc_estado_paso(&e, MC_VISTO_IMAGEN);
    OK(e.alfa == 1.f, "menú → negro → menú: sin parpadeo");
    /* gxtrad en 4:3: nada */
    GxTrad tr{};
    tr.st.ancho_imagen = 1, tr.st.ancho_dib[GXTRAD_CLASE_ESCENA] = 5;
    OK(mc_visto(&tr) == 0, "4:3: no se ve nada");
    tr.es.ancho = 1;
    OK(mc_visto(&tr) == (MC_VISTO_IMAGEN | MC_VISTO_ESCENA), "16:9: imagen y escena");
    tr.st.ancho_imagen = 0, tr.st.ancho_frames_menu = 1, tr.st.ancho_dib[GXTRAD_CLASE_ESCENA] = 0;
    OK(mc_visto(&tr) == MC_VISTO_MENU, "16:9: menú");
}

/* ------------------------------------------------------------------ 5. dibujo ---- */
uint64_t g_sig = 100;
std::vector<std::pair<uint64_t, std::pair<int, int>>> g_creadas;
uint64_t crear(uint32_t w, uint32_t h, const void*) {
    g_creadas.push_back({g_sig, {(int)w, (int)h}});
    return g_sig++;
}

Img fondo_liso() {
    Img f(640 * 480 * 4);
    for (size_t i = 0; i < 640 * 480; i++) f[4 * i] = 200, f[4 * i + 1] = 60, f[4 * i + 2] = 30, f[4 * i + 3] = 255;
    return f;
}

/* un frame de ImGui con los marcos y su composición (lienzo w × h) */
Img componer(const SobreMarco& m, const Img& fondo, const char* png = nullptr) {
    ImGuiIO& io = ImGui::GetIO();
    io.DisplaySize = ImVec2(m.win_w, m.win_h);
    io.DeltaTime = 1.f / 60.f;
    ImGui::NewFrame();
    mc_dibujar(&m);
    ImGui::Render();
    int w = 0, h = 0;
    ss_tam(&m, &w, &h);
    Img o((size_t)w * h * 4);
    OK(ss_rasterizar(nullptr, &m, fondo.data(), o.data()) == 0, "ss_rasterizar");
    if (png) {
        SsDibujos* d = ss_guardar();
        ss_componer_guardado(d, &m, fondo.data(), (DIR + "/" + png).c_str());
        ss_liberar(d);
    }
    return o;
}
const uint8_t* px(const Img& i, int w, int x, int y) { return &i[((size_t)y * w + x) * 4]; }

/* ¿la región [x0,x1)×[y0,y1) del lienzo es igual que en la otra? */
int distintos(const Img& a, const Img& b, int w, int x0, int y0, int x1, int y1) {
    int n = 0;
    for (int y = y0; y < y1; y++)
        for (int x = x0; x < x1; x++) n += std::memcmp(px(a, w, x, y), px(b, w, x, y), 4) != 0;
    return n;
}

void dibujo() {
    EntrenoOpciones* o = eo_mutables();
    o->franjas = 1;
    std::snprintf(o->marco, sizeof o->marco, "serie");
    mc_iniciar(crear, 960, 540, 1);
    const Img fondo = fondo_liso();
    /* la textura de serie, para comparar las bandas con ella */
    Img serie(960 * 540 * 4);
    mc_generar(MC_SEIGAIHA, 960, 540, serie.data());

    /* (a) combate 4:3 en ventana 16:9 */
    o->franjas = 0;
    const SobreMarco m43 = marco(1280, 720, 160, 0, 960, 720);
    const Img negras = componer(m43, fondo);
    OK(mc_vigente() == nullptr && g_creadas.empty(), "negras: ni marco ni textura");
    o->franjas = 1;
    const Img c43 = componer(m43, fondo, "marco_43.png");
    OK(mc_vigente() && std::strcmp(mc_vigente(), "serie") == 0 && g_creadas.size() == 1 && g_creadas[0].second.first == 960,
       "serie: una textura de 960×540");
    OK(distintos(c43, negras, 1280, 160, 0, 1120, 720) == 0, "4:3: la imagen no se toca (%d píxeles)",
       distintos(c43, negras, 1280, 160, 0, 1120, 720));
    /* las bandas: la textura escalada (×4/3), salvo el filo (los 2·ui px junto a la imagen) */
    const int filo = 2 * (int)std::max(1.f, std::round(m43.ui));
    double dif = 0;
    int n = 0;
    for (int y = 0; y < 720; y += 7)
        for (int x = 0; x < 160 - filo; x += 3) {
            const float fx = (x + 0.5f) * 0.75f - 0.5f, fy = (y + 0.5f) * 0.75f - 0.5f; /* lienzo 1280 → textura 960 */
            const int sx = std::min(959, std::max(0, (int)std::lround(fx))), sy = std::min(539, std::max(0, (int)std::lround(fy)));
            dif += std::fabs(lum(px(c43, 1280, x, y)) - lum(&serie[((size_t)sy * 960 + sx) * 4])), n++;
        }
    OK(dif / n < 3.0, "banda izquierda ≠ textura (%.2f)", dif / n);
    OK(lum(px(c43, 1280, 50, 300)) > 3 && lum(px(c43, 1280, 50, 300)) < 80, "banda: oscura pero no negra");
    /* el filo: oscuro pegado a la imagen y oro por fuera */
    const uint8_t* oro = px(c43, 1280, 160 - filo + 1, 360);
    const uint8_t* osc = px(c43, 1280, 159, 360);
    OK(oro[0] > oro[2] + 20 && lum(oro) > 40, "filo de oro: %d %d %d", oro[0], oro[1], oro[2]);
    OK(lum(osc) < 12, "filo oscuro: %d %d %d", osc[0], osc[1], osc[2]);
    OK(distintos(c43, negras, 1280, 1120 + filo, 0, 1280, 720) > 100, "banda derecha sin marco");

    /* (b) 16:9 entera: frame de MENÚ (alfa 1) → bandas dentro; combate (alfa 0) → nada */
    const SobreMarco m169 = marco(1280, 720, 0, 0, 1280, 720);
    Img f169(853 * 480 * 4);
    for (size_t i = 0; i < 853 * 480; i++) f169[4 * i] = 30, f169[4 * i + 1] = 90, f169[4 * i + 2] = 200, f169[4 * i + 3] = 255;
    McEstado* e = const_cast<McEstado*>(mc_estado());
    e->menu = 1, e->alfa = 1.f;
    auto componer169 = [&](const char* png) {
        ImGuiIO& io = ImGui::GetIO();
        io.DisplaySize = ImVec2(1280, 720);
        ImGui::NewFrame();
        mc_dibujar(&m169);
        ImGui::Render();
        Img out(1280 * 720 * 4);
        OK(ss_rasterizar_tam(nullptr, &m169, f169.data(), 853, 480, out.data()) == 0, "ss_rasterizar_tam");
        if (png) {
            SsDibujos* d = ss_guardar();
            ss_componer_guardado_tam(d, &m169, f169.data(), 853, 480, (DIR + "/" + png).c_str());
            ss_liberar(d);
        }
        return out;
    };
    const Img menu = componer169("marco_menu169.png");
    o->franjas = 0;
    const Img menu_negras = componer169(nullptr);
    o->franjas = 1;
    OK(distintos(menu, menu_negras, 1280, 160, 0, 1120, 720) == 0, "MENÚ: el 4:3 central no se toca");
    OK(distintos(menu, menu_negras, 1280, 0, 0, 160 - filo, 720) > 160 * 700, "MENÚ: banda interior sin marco");
    GxTrad tr{};
    tr.es.ancho = 1, tr.st.ancho_dib[GXTRAD_CLASE_ESCENA] = 9;
    for (int i = 0; i < MC_ESPERA - 1 + MC_BAJAR; i++) mc_frame(&tr, (uint32_t)i);
    OK(mc_estado()->menu == 0 && mc_estado()->alfa == 0.f, "combate: apagado tras MC_ESPERA − 1 + MC_BAJAR frames");
    const Img combate = componer169(nullptr);
    OK(distintos(combate, menu_negras, 1280, 0, 0, 1280, 720) == 0, "combate a 16:9: nada pintado");
    tr.st.ancho_dib[GXTRAD_CLASE_ESCENA] = 0, tr.st.ancho_imagen = 1;
    mc_frame(&tr, 99);
    const Img medio = componer169(nullptr);
    const float l_menu = lum(px(menu, 1280, 60, 300)), l_medio = lum(px(medio, 1280, 60, 300)), l_neg = lum(px(menu_negras, 1280, 60, 300));
    OK(std::fabs(l_medio - (l_neg + (l_menu - l_neg) * (1.f / (float)MC_SUBIR))) < 2.5f, "fundido: 1/%d del marco (%.1f; negro %.1f, marco %.1f)",
       MC_SUBIR, l_medio, l_neg, l_menu);
    OK(g_creadas.size() == 1, "sin texturas de más al redibujar (%zu)", g_creadas.size());

    /* un marco que no carga: negras y una sola vez */
    std::snprintf(o->marco, sizeof o->marco, "no_existe.png");
    const Img fallo1 = componer(m43, fondo);
    const Img fallo2 = componer(m43, fondo);
    OK(mc_vigente() == nullptr && distintos(fallo1, negras, 1280, 0, 0, 1280, 720) == 0 && fallo1 == fallo2 && g_creadas.size() == 1,
       "marco que no carga: negras");
    std::snprintf(o->marco, sizeof o->marco, "../fuera.png");
    componer(m43, fondo);
    OK(mc_vigente() == nullptr, "nombre con ruta: no");

    /* un PNG de la carpeta (SCON4_MARCOS_DIR = DIR/marcos/): el asanoha a 1280×720 */
    Img as(1280 * 720 * 4);
    mc_generar(MC_ASANOHA, 1280, 720, as.data());
    OK(mc_escribir_png((DIR + "/marcos/asanoha.png").c_str(), as.data(), 1280, 720) == 0, "escribir el ejemplo");
    std::snprintf(o->marco, sizeof o->marco, "asanoha.png");
    const Img ej = componer(m43, fondo, "marco_ejemplo.png");
    OK(mc_vigente() && std::strcmp(mc_vigente(), "asanoha.png") == 0 && g_creadas.size() == 2 && g_creadas[1].second.first == 1280,
       "el PNG de la carpeta");
    OK(distintos(ej, negras, 1280, 160, 0, 1120, 720) == 0, "ejemplo: la imagen no se toca");
    dif = 0, n = 0; /* sin filo: la banda entera es la textura (1:1) */
    for (int y = 0; y < 720; y += 5)
        for (int x = 0; x < 160; x += 2) dif += std::fabs(lum(px(ej, 1280, x, y)) - lum(&as[((size_t)y * 1280 + x) * 4])), n++;
    OK(dif / n < 1.0, "ejemplo: banda ≠ PNG (%.2f)", dif / n);
    /* volver a «serie»: la de la caché, sin otra textura */
    std::snprintf(o->marco, sizeof o->marco, "serie");
    const Img otra = componer(m43, fondo);
    OK(otra == c43 && g_creadas.size() == 2, "vuelta a serie: igual y sin textura nueva");
    mc_terminar();
}

} // namespace

int main(int argc, char** argv) {
    if (argc >= 3 && std::strcmp(argv[1], "--ejemplo") == 0) {
        const int w = argc >= 5 ? std::atoi(argv[3]) : 1920, h = argc >= 5 ? std::atoi(argv[4]) : 1080;
        Img a((size_t)std::max(1, w) * std::max(1, h) * 4);
        if (mc_generar(MC_ASANOHA, w, h, a.data()) != 0 || mc_escribir_png(argv[2], a.data(), w, h) != 0) {
            std::fprintf(stderr, "test_marcos: no se pudo escribir %s\n", argv[2]);
            return 1;
        }
        std::printf("marco de ejemplo (asanoha %d×%d) en %s\n", w, h, argv[2]);
        return 0;
    }
    if (argc < 2) {
        std::fprintf(stderr, "uso: test_marcos DIR | --ejemplo RUTA [ANCHO ALTO]\n");
        return 2;
    }
    DIR = argv[1];
    mkdir(DIR.c_str(), 0755);
    mkdir((DIR + "/marcos").c_str(), 0755);
    setenv("SCON4_MARCOS_DIR", (DIR + "/marcos/").c_str(), 1);
    setenv("SCON4_ENTRENO_INI", (DIR + "/entreno.ini").c_str(), 1); /* nunca el del usuario */
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO();
    io.IniFilename = nullptr, io.LogFilename = nullptr; /* sin imgui.ini en la carpeta de trabajo */
    unsigned char* atlas = nullptr;
    int aw = 0, ah = 0;
    io.Fonts->GetTexDataAsRGBA32(&atlas, &aw, &ah);
    io.Fonts->SetTexID((ImTextureID)1);
    std::printf("1. patrones\n");
    patrones();
    std::printf("2. PNG\n");
    png();
    std::printf("3. geometría\n");
    geometria();
    std::printf("4. estado\n");
    estado();
    std::printf("5. dibujo\n");
    dibujo();
    ImGui::DestroyContext();
    std::printf("test_marcos: %d pruebas, %d fallos (muestras en %s: marco_43.png, marco_menu169.png, marco_ejemplo.png)\n", pruebas, fallos,
                DIR.c_str());
    return fallos ? 1 : 0;
}
