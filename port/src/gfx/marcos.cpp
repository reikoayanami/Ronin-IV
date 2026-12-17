/* RKO (13/11/26 20:52) — T7.24a (B): los marcos decorativos de las bandas (marcos.h: qué, dónde, sin parpadeo, formato de un marco).
 *
 * LOS PATRONES son código propio, sin arte de nadie: se calculan píxel a píxel como campos de distancia (la distancia del centro del
 * píxel a la línea más cercana del dibujo, con un borde suave de un píxel para que las líneas salgan sin dientes), con una viñeta
 * suave y un tramado ordenado de 4×4 (que los degradados oscuros no hagan escalones en 8 bits). Todo depende de la ALTURA de la
 * imagen: a 720, 1080 o 2160 líneas el dibujo es el mismo.
 *   - Seigaiha (olas, el de serie): filas de círculos de radio R separadas R/2 y desplazadas R en las impares; cada fila tapa la
 *     mitad de abajo de la anterior y deja ver las «escamas». En cada escama, MC_ANILLOS anillos concéntricos y un tono un poco
 *     distinto en anillos alternos. Índigo casi negro con las líneas apenas más claras.
 *   - Asanoha (hoja de cáñamo, el de ejemplo de la sesión): la red de triángulos equiláteros con las tres líneas del centro de cada
 *     triángulo a sus vértices. Verde petróleo casi negro.
 * EL FILO junto a la imagen (solo el de serie): una línea oscura pegada a la imagen y otra de oro apagado por fuera, de un píxel cada
 * una a 480 líneas de imagen (más gruesas con la ventana). Rectángulos lisos de ImGui: el mismo dibujo en la GPU y en sobre_soft.
 *
 * LAS TEXTURAS: una por marco usado (caché por nombre: aurora no tiene forma de soltar una textura de ImGui hasta aurora_shutdown,
 * así que no se rehacen al cambiar de tamaño la ventana: el marco se escala con las UV). El de serie se genera la primera vez que se
 * pinta (unos 40 ms a 1920×1080, una vez); un PNG, al elegirlo (en la pausa, desde el menú). Más de MAX_TEXTURAS marcos distintos en
 * una ejecución: el siguiente no carga (aviso) y salen negras. */
#include "marcos.h"

#include "entreno.h" /* eo_opciones()->franjas / ->marco, eo_marcos_dir() */

#include <imgui.h>
#include <png.h>

#include <algorithm>
#include <cerrno>
#include <cmath>
#include <csetjmp>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>

namespace {

/* ------------------------------------------------------------------ constantes (se afinan en la sesión con el usuario) ---- */
constexpr int MC_NIVELES = 24;           /* el alfa del marco interior en pasos enteros: 24/MC_SUBIR al subir, 24/MC_BAJAR al bajar */
static_assert(MC_NIVELES % MC_SUBIR == 0 && MC_NIVELES % MC_BAJAR == 0, "MC_NIVELES tiene que ser múltiplo de MC_SUBIR y MC_BAJAR");
constexpr int MAX_TEXTURAS = 16;
constexpr int LADO_MAX = 4096;           /* un PNG más grande se reduce a la mitad (caja de 2×2) hasta caber */
constexpr int PNG_MAX = 8192;            /* uno más grande no se lee. RKO (13/11/26 21:31) — T7.24a (R): era 16384: un PNG válido de 16384² (1 MB
                                         * en disco, todo ceros) pedía 1 GiB al leerlo + 1 GiB de la copia en obtener = 2,1 GB de pico
                                         * (medido, build/t724a/r/png_malos/bomba.png); con 8192, como mucho ~0,6 GB y LADO_MAX lo deja en 4096 */
constexpr float FILO_PX = 1.f;           /* grosor de cada línea del filo, en píxeles a 480 líneas de imagen (× m->ui) */
constexpr ImU32 FILO_OSCURO = IM_COL32(6, 7, 10, 200);
constexpr ImU32 FILO_ORO = IM_COL32(150, 124, 78, 150);

/* seigaiha */
constexpr float SG_FILAS = 13.5f;        /* radio = alto / SG_FILAS */
constexpr int MC_ANILLOS = 5;
constexpr float SG_FONDO[3] = {15.f, 18.f, 26.f};
constexpr float SG_ALTERNO[3] = {18.f, 21.f, 30.f};
constexpr float SG_LINEA[3] = {44.f, 50.f, 66.f};
/* asanoha */
constexpr float AS_FILAS = 8.f;          /* lado del triángulo = alto / AS_FILAS */
constexpr float AS_FONDO[3] = {12.f, 21.f, 21.f};
constexpr float AS_LINEA[3] = {34.f, 56.f, 53.f};
constexpr float LINEA_MEDIA = 0.85f;     /* medio grosor de las líneas en píxeles a 1080 líneas (mínimo 0,55) */
constexpr float VINETA = 0.30f;          /* oscurecimiento de los bordes de la pantalla */

const float BAYER4[16] = {0, 8, 2, 10, 12, 4, 14, 6, 3, 11, 1, 9, 15, 7, 13, 5};

inline float clamp01(float v) { return v < 0.f ? 0.f : v > 1.f ? 1.f : v; }
/* cobertura de una línea de medio grosor `mg` para un píxel cuyo centro está a `d` de su eje (filtro de caja de 1 px) */
inline float cobertura(float d, float mg) { return clamp01(mg + 0.5f - d); }

inline void poner(uint8_t* p, const float c[3], float vin, int x, int y) {
    const float dz = (BAYER4[(y & 3) * 4 + (x & 3)] + 0.5f) / 16.f - 0.5f;
    for (int k = 0; k < 3; k++) {
        const float v = c[k] * vin + dz;
        p[k] = (uint8_t)(v <= 0.f ? 0 : v >= 255.f ? 255 : (int)std::lround(v));
    }
    p[3] = 255;
}

inline float vineta(float px, float py, int w, int h) {
    const float nx = (px - 0.5f * (float)w) / (0.5f * (float)w), ny = (py - 0.5f * (float)h) / (0.5f * (float)h);
    return 1.f - VINETA * clamp01(0.55f * nx * nx + 0.45f * ny * ny);
}

void seigaiha(int w, int h, uint8_t* rgba) {
    const float R = (float)h / SG_FILAS, hr = 0.5f * R, paso = R / (float)MC_ANILLOS;
    const float mg = std::max(0.55f, LINEA_MEDIA * (float)h / 1080.f);
    for (int y = 0; y < h; y++) {
        const float py = (float)y + 0.5f;
        const int jmax = (int)std::floor((py + R) / hr), jmin = (int)std::ceil((py - R) / hr);
        for (int x = 0; x < w; x++) {
            const float px = (float)x + 0.5f;
            float d = -1.f, delante = 1e9f; /* la escama que se ve y el borde más cercano de las de delante (que no lo cubren) */
            for (int j = jmax; j >= jmin; j--) {
                const float off = (j & 1) ? R : 0.f;
                const float i = std::round((px - off) / (2.f * R));
                const float cx = i * 2.f * R + off, cy = (float)j * hr;
                const float dd = std::hypot(px - cx, py - cy);
                if (dd < R) {
                    d = dd;
                    break;
                }
                delante = std::min(delante, dd - R);
            }
            float c[3];
            if (d < 0.f) { /* no pasa (las filas cubren todo el plano) */
                std::memcpy(c, SG_FONDO, sizeof c);
            } else {
                const float t = d / paso;
                const int banda = std::min(MC_ANILLOS - 1, (int)t);
                const int k = std::max(1, (int)std::lround(t)); /* el anillo más cercano (del 1 al MC_ANILLOS; el centro no tiene línea) */
                const float dist = std::fabs(d - (float)k * paso);
                const float a = std::max(cobertura(dist, mg), cobertura(delante, mg));
                const float* base = (banda & 1) ? SG_ALTERNO : SG_FONDO;
                for (int q = 0; q < 3; q++) c[q] = base[q] + (SG_LINEA[q] - base[q]) * a;
            }
            poner(rgba + ((size_t)y * w + x) * 4, c, vineta(px, py, w, h), x, y);
        }
    }
}

inline float dist_segmento(float px, float py, float ax, float ay, float bx, float by) {
    const float vx = bx - ax, vy = by - ay, wx = px - ax, wy = py - ay;
    const float l2 = vx * vx + vy * vy;
    const float t = l2 > 0.f ? clamp01((wx * vx + wy * vy) / l2) : 0.f;
    return std::hypot(wx - t * vx, wy - t * vy);
}

void asanoha(int w, int h, uint8_t* rgba) {
    const float a = (float)h / AS_FILAS, s3 = a * 0.8660254f;
    const float mg = std::max(0.55f, LINEA_MEDIA * (float)h / 1080.f);
    for (int y = 0; y < h; y++) {
        const float py = (float)y + 0.5f;
        const float v = py / s3;
        const float j = std::floor(v), fv = v - j;
        for (int x = 0; x < w; x++) {
            const float px = (float)x + 0.5f;
            const float u = (px - v * a * 0.5f) / a;
            const float i = std::floor(u), fu = u - i;
            auto P = [&](float ii, float jj, float& ox, float& oy) { ox = a * (ii + jj * 0.5f), oy = s3 * jj; };
            float ax, ay, bx, by, cx, cy;
            if (fu + fv < 1.f) P(i, j, ax, ay), P(i + 1, j, bx, by), P(i, j + 1, cx, cy);
            else P(i + 1, j, ax, ay), P(i + 1, j + 1, bx, by), P(i, j + 1, cx, cy);
            const float gx = (ax + bx + cx) / 3.f, gy = (ay + by + cy) / 3.f;
            const float d = std::min({dist_segmento(px, py, ax, ay, bx, by), dist_segmento(px, py, bx, by, cx, cy),
                                      dist_segmento(px, py, cx, cy, ax, ay), dist_segmento(px, py, gx, gy, ax, ay),
                                      dist_segmento(px, py, gx, gy, bx, by), dist_segmento(px, py, gx, gy, cx, cy)});
            const float k = cobertura(d, mg);
            float c[3];
            for (int q = 0; q < 3; q++) c[q] = AS_FONDO[q] + (AS_LINEA[q] - AS_FONDO[q]) * k;
            poner(rgba + ((size_t)y * w + x) * 4, c, vineta(px, py, w, h), x, y);
        }
    }
}

/* ------------------------------------------------------------------ PNG ---- */
struct ErrPng {
    char msg[160];
};
void png_error_propio(png_structp png, png_const_charp m) {
    ErrPng* e = static_cast<ErrPng*>(png_get_error_ptr(png));
    if (e != nullptr) std::snprintf(e->msg, sizeof e->msg, "%s", m != nullptr ? m : "?");
    png_longjmp(png, 1);
}
void png_aviso_propio(png_structp, png_const_charp) {} /* p. ej. «iCCP: known incorrect sRGB profile»: no impide leerlo */

/* la mitad con una caja de 2×2 (para los PNG enormes) */
void reducir(std::vector<uint8_t>& px, int& w, int& h) {
    const int nw = std::max(1, w / 2), nh = std::max(1, h / 2);
    std::vector<uint8_t> o((size_t)nw * nh * 4);
    for (int y = 0; y < nh; y++)
        for (int x = 0; x < nw; x++)
            for (int k = 0; k < 4; k++) {
                const int x0 = std::min(w - 1, 2 * x), x1 = std::min(w - 1, 2 * x + 1);
                const int y0 = std::min(h - 1, 2 * y), y1 = std::min(h - 1, 2 * y + 1);
                const int s = px[((size_t)y0 * w + x0) * 4 + k] + px[((size_t)y0 * w + x1) * 4 + k] + px[((size_t)y1 * w + x0) * 4 + k] +
                              px[((size_t)y1 * w + x1) * 4 + k];
                o[((size_t)y * nw + x) * 4 + k] = (uint8_t)((s + 2) / 4);
            }
    px.swap(o);
    w = nw, h = nh;
}

/* ------------------------------------------------------------------ el estado ---- */
struct Tex {
    std::string nombre;
    uint64_t id = 0;
    int w = 0, h = 0;
    bool fallo = false;
};

struct Mc {
    bool listo = false;
    McCrearTextura crear = nullptr;
    int serie_w = 1920, serie_h = 1080;
    bool soft = false;
    std::vector<Tex> cache;
    std::vector<uint8_t> serie_px; /* RKO (13/11/26 21:05) — T7.24a (B): el de serie, generado en mc_iniciar (antes del juego: ~70 ms a 1920×1080 que
                                    * en el primer frame se veían como un tirón); se suelta al subirlo */
    McEstado e{1, 1.f, 0}; /* al arrancar, encendido: lo primero que se ve son los logotipos (imágenes 2D a pantalla entera) */
    int nivel = MC_NIVELES;
    std::string vigente; /* el último que se pintó ("" = ninguno) */
    const char* log_ruta = nullptr;
    FILE* log = nullptr;
    uint32_t frames = 0, cambios = 0;
};
Mc g;

const char* env_txt(const char* nombre) {
    const char* v = std::getenv(nombre);
    return v != nullptr && *v != '\0' ? v : nullptr;
}

/* nombre de marco válido: sin rutas ni nombres especiales */
bool nombre_valido(const char* n) {
    return n != nullptr && *n != '\0' && std::strchr(n, '/') == nullptr && std::strchr(n, '\\') == nullptr && std::strcmp(n, ".") != 0 &&
           std::strcmp(n, "..") != 0;
}

Tex* obtener(const char* nombre) {
    for (Tex& t : g.cache)
        if (t.nombre == nombre) return &t;
    Tex t;
    t.nombre = nombre;
    if ((int)g.cache.size() >= MAX_TEXTURAS) {
        std::fprintf(stderr, "scon4: ventana: marco «%s»: ya hay %d marcos cargados en esta ejecución: negras\n", nombre, MAX_TEXTURAS);
        t.fallo = true;
        g.cache.push_back(t);
        return &g.cache.back();
    }
    std::vector<uint8_t> px;
    int w = 0, h = 0;
    char err[200] = "";
    if (std::strcmp(nombre, "serie") == 0) {
        w = g.serie_w, h = g.serie_h;
        if (g.serie_px.size() == (size_t)w * h * 4) px.swap(g.serie_px); /* RKO (13/11/26 21:05) — T7.24a (B): el de mc_iniciar */
        else {
            px.resize((size_t)w * h * 4);
            if (mc_generar(MC_SEIGAIHA, w, h, px.data()) != 0) std::snprintf(err, sizeof err, "no se pudo generar a %d×%d", w, h);
        }
    } else if (!nombre_valido(nombre)) {
        std::snprintf(err, sizeof err, "el nombre no vale (un fichero de %s, sin rutas)", eo_marcos_dir());
    } else {
        const std::string ruta = std::string(eo_marcos_dir()) + nombre;
        uint8_t* p = nullptr;
        if (mc_leer_png(ruta.c_str(), &w, &h, &p, err, sizeof err) == 0) {
            px.assign(p, p + (size_t)w * h * 4);
            std::free(p);
            while (w > LADO_MAX || h > LADO_MAX) reducir(px, w, h);
        }
    }
    if (err[0] == '\0' && g.crear != nullptr) {
        t.id = g.crear((uint32_t)w, (uint32_t)h, px.data());
        if (t.id == 0) std::snprintf(err, sizeof err, "no se pudo crear la textura de %d×%d", w, h);
    } else if (err[0] == '\0') {
        std::snprintf(err, sizeof err, "sin ImGui");
    }
    if (err[0] != '\0') {
        std::fprintf(stderr, "scon4: ventana: marco «%s»: %s: negras\n", nombre, err);
        t.fallo = true;
    } else {
        t.w = w, t.h = h;
        if (g.soft) ss_textura(t.id, w, h, px.data());
        std::fprintf(stderr, "scon4: ventana: marco «%s» (%d×%d%s)\n", nombre, w, h,
                     std::strcmp(nombre, "serie") == 0 ? ", el de serie: seigaiha" : "");
    }
    g.cache.push_back(t);
    return &g.cache.back();
}

inline McRect rect(float x0, float y0, float x1, float y1) { return McRect{x0, y0, x1, y1}; }
inline bool con_area(const McRect& r) { return r.x1 - r.x0 >= 0.5f && r.y1 - r.y0 >= 0.5f; }

/* el filo: dos líneas por fuera de c (la oscura pegada, la de oro por fuera); las de los lados sin banda caen fuera de la ventana */
void filo(ImDrawList* dl, const McRect& c, float ui, float alfa) {
    if (alfa <= 0.f) return;
    const float f = std::max(1.f, std::round(FILO_PX * ui));
    const ImU32 col[2] = {FILO_OSCURO, FILO_ORO};
    for (int k = 0; k < 2; k++) {
        const float o = (float)k * f; /* desplazamiento hacia fuera */
        const ImU32 cc = (col[k] & ~IM_COL32_A_MASK) |
                         ((ImU32)std::lround(((col[k] >> IM_COL32_A_SHIFT) & 0xFF) * clamp01(alfa)) << IM_COL32_A_SHIFT);
        const float x0 = c.x0 - o, y0 = c.y0 - o, x1 = c.x1 + o, y1 = c.y1 + o;
        dl->AddRectFilled(ImVec2(x0 - f, y0 - f), ImVec2(x0, y1 + f), cc);  /* izquierda (con las esquinas) */
        dl->AddRectFilled(ImVec2(x1, y0 - f), ImVec2(x1 + f, y1 + f), cc);  /* derecha */
        dl->AddRectFilled(ImVec2(x0, y0 - f), ImVec2(x1, y0), cc);          /* arriba */
        dl->AddRectFilled(ImVec2(x0, y1), ImVec2(x1, y1 + f), cc);          /* abajo */
    }
}

} // namespace

/* ------------------------------------------------------------------ API (marcos.h) ---- */
extern "C" int mc_generar(int patron, int w, int h, uint8_t* rgba) {
    if (rgba == nullptr || w < 1 || h < 1 || w > PNG_MAX || h > PNG_MAX) return -1;
    if (patron == MC_SEIGAIHA) seigaiha(w, h, rgba);
    else if (patron == MC_ASANOHA) asanoha(w, h, rgba);
    else return -1;
    return 0;
}

extern "C" int mc_leer_png(const char* ruta, int* w, int* h, uint8_t** rgba, char* err, size_t nerr) {
    *rgba = nullptr, *w = *h = 0;
    FILE* f = std::fopen(ruta, "rb");
    if (f == nullptr) {
        std::snprintf(err, nerr, "no se puede abrir %s (%s)", ruta, std::strerror(errno));
        return -1;
    }
    uint8_t firma[8];
    if (std::fread(firma, 1, 8, f) != 8 || png_sig_cmp(firma, 0, 8) != 0) {
        std::fclose(f);
        std::snprintf(err, nerr, "%s no es un PNG", ruta);
        return -1;
    }
    ErrPng e{};
    png_structp png = png_create_read_struct(PNG_LIBPNG_VER_STRING, &e, png_error_propio, png_aviso_propio);
    png_infop info = png != nullptr ? png_create_info_struct(png) : nullptr;
    uint8_t* volatile px = nullptr;
    png_bytep* volatile filas = nullptr;
    if (png == nullptr || info == nullptr || setjmp(png_jmpbuf(png))) {
        png_destroy_read_struct(&png, &info, nullptr);
        std::free(px);
        std::free(filas);
        std::fclose(f);
        std::snprintf(err, nerr, "%s: PNG dañado (%s)", ruta, e.msg[0] ? e.msg : "sin memoria");
        return -1;
    }
    png_init_io(png, f);
    png_set_sig_bytes(png, 8);
    png_read_info(png, info);
    const png_uint_32 ww = png_get_image_width(png, info), hh = png_get_image_height(png, info);
    if (ww < 1 || hh < 1 || ww > (png_uint_32)PNG_MAX || hh > (png_uint_32)PNG_MAX) png_error(png, "tamaño fuera de 1..8192");
    png_set_expand(png); /* paleta → RGB, gris de < 8 bits → 8, tRNS → alfa */
    png_set_strip_16(png);
    png_set_gray_to_rgb(png);
    png_set_filler(png, 0xFF, PNG_FILLER_AFTER); /* sin alfa: A = 255 */
    if (png_get_interlace_type(png, info) != PNG_INTERLACE_NONE) png_set_interlace_handling(png);
    png_read_update_info(png, info);
    if (png_get_rowbytes(png, info) != (size_t)ww * 4) png_error(png, "formato de píxel inesperado tras convertir a RGBA8");
    px = static_cast<uint8_t*>(std::malloc((size_t)ww * hh * 4));
    filas = static_cast<png_bytep*>(std::malloc(sizeof(png_bytep) * hh));
    if (px == nullptr || filas == nullptr) png_error(png, "sin memoria");
    for (png_uint_32 y = 0; y < hh; y++) filas[y] = px + (size_t)y * ww * 4;
    png_read_image(png, filas);
    png_read_end(png, nullptr);
    png_destroy_read_struct(&png, &info, nullptr);
    std::free(filas);
    std::fclose(f);
    *rgba = px, *w = (int)ww, *h = (int)hh;
    return 0;
}

extern "C" int mc_escribir_png(const char* ruta, const uint8_t* rgba, int w, int h) {
    if (rgba == nullptr || w < 1 || h < 1) return -1;
    FILE* f = std::fopen(ruta, "wb");
    if (f == nullptr) return -1;
    uint8_t* volatile fila = static_cast<uint8_t*>(std::malloc((size_t)w * 3));
    png_structp png = png_create_write_struct(PNG_LIBPNG_VER_STRING, nullptr, nullptr, nullptr);
    png_infop info = png != nullptr ? png_create_info_struct(png) : nullptr;
    if (fila == nullptr || png == nullptr || info == nullptr || setjmp(png_jmpbuf(png))) {
        png_destroy_write_struct(&png, &info);
        std::free(fila);
        std::fclose(f);
        return -1;
    }
    png_init_io(png, f);
    png_set_IHDR(png, info, (png_uint_32)w, (png_uint_32)h, 8, PNG_COLOR_TYPE_RGB, PNG_INTERLACE_NONE, PNG_COMPRESSION_TYPE_DEFAULT,
                 PNG_FILTER_TYPE_DEFAULT);
    png_write_info(png, info);
    for (int y = 0; y < h; y++) {
        const uint8_t* o = rgba + (size_t)y * w * 4;
        for (int x = 0; x < w; x++) fila[3 * x] = o[4 * x], fila[3 * x + 1] = o[4 * x + 1], fila[3 * x + 2] = o[4 * x + 2];
        png_write_row(png, fila);
    }
    png_write_end(png, nullptr);
    png_destroy_write_struct(&png, &info);
    std::free(fila);
    return std::fclose(f) == 0 ? 0 : -1;
}

extern "C" void mc_bandas(const SobreMarco* m, McBandas* b) {
    std::memset(b, 0, sizeof *b);
    if (m == nullptr || !(m->win_w > 0.f) || !(m->win_h > 0.f)) return;
    const float W = m->win_w, H = m->win_h;
    /* la imagen, recortada a la ventana y redondeada a unidades enteras (el filo cubre el borde) */
    const float ix0 = std::clamp(std::round(m->img_x), 0.f, W), iy0 = std::clamp(std::round(m->img_y), 0.f, H);
    const float ix1 = std::clamp(std::round(m->img_x + m->img_w), ix0, W), iy1 = std::clamp(std::round(m->img_y + m->img_h), iy0, H);
    b->imagen = rect(ix0, iy0, ix1, iy1);
    b->centro = b->imagen;
    const McRect fuera[4] = {rect(0.f, 0.f, ix0, H), rect(ix1, 0.f, W, H), rect(ix0, 0.f, ix1, iy0), rect(ix0, iy1, ix1, H)};
    for (const McRect& r : fuera)
        if (con_area(r)) b->fuera[b->n_fuera++] = r;
    /* la imagen ancha (sm_ancha, sin depender de sm_hud: con «marcador = estirado», el HUD ocupa la imagen entera pero los frames de
     * MENÚ siguen al 4:3 central) */
    b->ancha = m->img_h > 0.f && m->img_w > m->img_h * (4.f / 3.f) * 1.05f;
    if (b->ancha) {
        const float w43 = m->img_h * (4.f / 3.f);
        const float cx0 = std::clamp(std::round(m->img_x + (m->img_w - w43) * 0.5f), ix0, ix1);
        const float cx1 = std::clamp(std::round(m->img_x + (m->img_w + w43) * 0.5f), cx0, ix1);
        b->centro = rect(cx0, iy0, cx1, iy1);
        const McRect dentro[2] = {rect(ix0, iy0, cx0, iy1), rect(cx1, iy0, ix1, iy1)};
        for (const McRect& r : dentro)
            if (con_area(r)) b->dentro[b->n_dentro++] = r;
    }
}

extern "C" void mc_uv(float win_w, float win_h, int tw, int th, float x, float y, float* u, float* v) {
    if (tw < 1 || th < 1 || !(win_w > 0.f) || !(win_h > 0.f)) {
        *u = *v = 0.f;
        return;
    }
    const float s = std::max(win_w / (float)tw, win_h / (float)th); /* «cubrir»: lo que sobra, recortado centrado */
    const float ox = ((float)tw - win_w / s) * 0.5f, oy = ((float)th - win_h / s) * 0.5f;
    *u = (ox + x / s) / (float)tw;
    *v = (oy + y / s) / (float)th;
}

extern "C" void mc_estado_paso(McEstado* e, unsigned visto) {
    /* RKO (13/11/26 21:05) — T7.24a (B): el apagado espera MC_ESPERA frames de escena seguidos */
    if (visto & (MC_VISTO_IMAGEN | MC_VISTO_MENU)) e->menu = 1, e->escenas = 0;
    else if (visto & MC_VISTO_ESCENA) {
        if (++e->escenas >= MC_ESPERA) e->menu = 0;
    } else e->escenas = 0;
    /* el alfa en pasos enteros de 1/MC_NIVELES (exacto: 0 y 1 se alcanzan sin restos de coma flotante) */
    int n = (int)std::lround(clamp01(e->alfa) * MC_NIVELES);
    n = e->menu ? std::min(MC_NIVELES, n + MC_NIVELES / MC_SUBIR) : std::max(0, n - MC_NIVELES / MC_BAJAR);
    e->alfa = (float)n / (float)MC_NIVELES;
}

extern "C" unsigned mc_visto(const GxTrad* tr) {
    if (tr == nullptr || !tr->es.ancho) return 0;
    unsigned v = 0;
    if (tr->st.ancho_imagen) v |= MC_VISTO_IMAGEN;
    if (tr->st.ancho_frames_menu) v |= MC_VISTO_MENU;
    if (tr->st.ancho_dib[GXTRAD_CLASE_ESCENA]) v |= MC_VISTO_ESCENA;
    return v;
}

extern "C" int mc_leer_entorno(void) {
    g.log_ruta = env_txt("SCON4_VENTANA_MARCOS_LOG");
    if (g.log_ruta != nullptr) {
        FILE* f = std::fopen(g.log_ruta, "w");
        if (f == nullptr) {
            std::fprintf(stderr, "scon4: ventana: SCON4_VENTANA_MARCOS_LOG=%s: no se puede escribir\n", g.log_ruta);
            return -1;
        }
        std::fclose(f);
    }
    return 0;
}

extern "C" void mc_iniciar(McCrearTextura crear, int serie_w, int serie_h, int soft) {
    g.crear = crear;
    if (serie_w >= 16 && serie_h >= 9 && serie_w <= LADO_MAX && serie_h <= LADO_MAX) g.serie_w = serie_w, g.serie_h = serie_h;
    g.soft = soft != 0;
    /* RKO (13/11/26 21:05) — T7.24a (B): el de serie, ya (fuera de los frames del juego) si se va a pintar; si no, cuando se elija */
    if (mc_activo() && g.serie_px.empty()) {
        g.serie_px.resize((size_t)g.serie_w * g.serie_h * 4);
        if (mc_generar(MC_SEIGAIHA, g.serie_w, g.serie_h, g.serie_px.data()) != 0) std::vector<uint8_t>().swap(g.serie_px);
    }
    if (g.log_ruta != nullptr && g.log == nullptr) {
        g.log = std::fopen(g.log_ruta, "w");
        if (g.log != nullptr)
            std::fprintf(g.log, "# RKO — T7.24a (B): SCON4_VENTANA_MARCOS_LOG\nn\tlogico\timagen\tmenu_gx\tescena\tmenu\talfa\tdib_tal\tdib_escena\tdib_hud\n");
    }
    g.listo = true;
}

extern "C" int mc_activo(void) { return eo_opciones()->franjas == 1 ? 1 : 0; }

extern "C" void mc_frame(const GxTrad* tr, uint32_t logico) {
    if (!g.listo) return;
    const unsigned v = mc_visto(tr);
    const int antes = g.e.menu;
    mc_estado_paso(&g.e, v);
    if (g.e.menu != antes) g.cambios++;
    g.frames++;
    if (g.log != nullptr)
        std::fprintf(g.log, "%u\t%u\t%u\t%u\t%u\t%d\t%.4f\t%u\t%u\t%u\n", g.frames, logico, v & MC_VISTO_IMAGEN ? 1u : 0u, v & MC_VISTO_MENU ? 1u : 0u,
                     v & MC_VISTO_ESCENA ? 1u : 0u, g.e.menu, (double)g.e.alfa, tr ? tr->st.ancho_dib[0] : 0u, tr ? tr->st.ancho_dib[1] : 0u,
                     tr ? tr->st.ancho_dib[2] : 0u);
}

extern "C" void mc_dibujar(const SobreMarco* m) {
    if (!g.listo || !mc_activo() || m == nullptr || ImGui::GetCurrentContext() == nullptr) {
        g.vigente.clear();
        return;
    }
    const char* nombre = eo_opciones()->marco[0] != '\0' ? eo_opciones()->marco : "serie";
    Tex* t = obtener(nombre);
    if (t == nullptr || t->fallo) {
        g.vigente.clear();
        return;
    }
    g.vigente = t->nombre;
    McBandas b;
    mc_bandas(m, &b);
    ImDrawList* dl = ImGui::GetBackgroundDrawList();
    const ImTextureID id = (ImTextureID)t->id;
    auto pintar = [&](const McRect& r, float alfa) {
        if (alfa <= 0.f) return;
        float u0, v0, u1, v1;
        mc_uv(m->win_w, m->win_h, t->w, t->h, r.x0, r.y0, &u0, &v0);
        mc_uv(m->win_w, m->win_h, t->w, t->h, r.x1, r.y1, &u1, &v1);
        dl->AddImage(id, ImVec2(r.x0, r.y0), ImVec2(r.x1, r.y1), ImVec2(u0, v0), ImVec2(u1, v1),
                     IM_COL32(255, 255, 255, (int)std::lround(255.f * clamp01(alfa))));
    };
    for (int i = 0; i < b.n_fuera; i++) pintar(b.fuera[i], 1.f);
    const float dentro = b.ancha ? g.e.alfa : 0.f;
    for (int i = 0; i < b.n_dentro; i++) pintar(b.dentro[i], dentro);
    if (t->nombre == "serie") {
        /* el filo de la imagen (si hay bandas fuera) se va mientras llega el del 4:3 central (si hay bandas dentro) */
        if (b.n_fuera) filo(dl, b.imagen, m->ui, 1.f - (b.n_dentro ? dentro : 0.f));
        if (b.n_dentro) filo(dl, b.centro, m->ui, dentro);
    }
}

extern "C" const McEstado* mc_estado(void) { return &g.e; }

extern "C" const char* mc_vigente(void) { return g.vigente.empty() ? nullptr : g.vigente.c_str(); }

extern "C" void mc_terminar(void) {
    if (g.listo && g.frames)
        std::fprintf(stderr, "scon4: ventana: marcos: %u frames, %u cambios de bandas interiores (MENÚ ↔ escena), %zu marcos cargados\n", g.frames,
                     g.cambios, g.cache.size());
    if (g.log != nullptr) std::fclose(g.log);
    if (g.soft)
        for (const Tex& t : g.cache)
            if (!t.fallo) ss_textura(t.id, 0, 0, nullptr);
    g = Mc{};
}
