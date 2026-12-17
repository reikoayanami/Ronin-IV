/* RKO (11/11/26 19:45) — T7.21a (C): lo que ImGui ha dibujado en un frame, POR SOFTWARE, encima de una captura (sobre.h, «C: sobre_soft.cpp»).
 *
 * Para qué. Con la ventana oculta (SCON4_VENTANA_OCULTA=1) aurora no tiene superficie y no pinta ImGui en ningún sitio, y las capturas
 * son lecturas del EFB, donde ImGui no entra nunca. Para probar sin ventana visible lo que se dibuja SOBRE la imagen (cajas, paneles,
 * historial, tarjetas) hace falta otro camino: este fichero rasteriza las listas de dibujo de ImGui (ImGui::GetDrawData()) en un
 * lienzo de win_w × win_h con la captura canónica escalada al rectángulo de la imagen debajo, y lo escribe en un PNG. No toca la GPU,
 * ni aurora, ni el juego, ni la captura canónica: solo lee los dibujos y el atlas de fuentes de ImGui.
 *
 * Qué imita. Lo que hace el backend de ImGui con la GPU (imgui_impl_wgpu: lo que se ve en la ventana), sin copiar nada de él ni de
 * ningún rasterizador de terceros:
 *   - cada orden de dibujo (ImDrawCmd) es una lista de triángulos con índices; cada vértice trae posición, UV y color RGBA;
 *   - el color de un píxel es el color interpolado por el texel del atlas de fuentes (RGBA32; filtro bilineal y coordenadas pinzadas
 *     al borde); los rellenos lisos apuntan todos al mismo texel blanco;
 *   - recorte por el rectángulo de la orden (ClipRect), con el mismo truncado a enteros que el «scissor» del backend;
 *   - mezcla alfa «sobre» sin premultiplicar, en los 8 bits del lienzo y sin corrección de gamma (como una superficie no sRGB):
 *     color = fuente·a + destino·(1 − a); alfa = a + alfa_destino·(1 − a).
 * Cómo rasteriza. Se muestrea el CENTRO de cada píxel. Los vértices van a punto fijo (1/256 de píxel) y la pertenencia se decide con
 * las tres funciones de arista en enteros de 64 bits (exactas) y la regla «arriba-izquierda»: un píxel con el centro justo en una
 * arista compartida por dos triángulos se pinta una sola vez (si no, la diagonal de cada rectángulo semitransparente saldría doble).
 * Color y UV se interpolan con las coordenadas baricéntricas (las mismas funciones de arista, sin el sesgo de la regla).
 * Lo que NO es: no hay FramebufferScale (el lienzo va en unidades de ImGui: un píxel por unidad; en una pantalla HiDPI la ventana de
 * verdad tiene más píxeles), ni texturas que no sean el atlas (una orden con otra textura se pinta con su color liso y se cuenta;
 * RKO 13/11/26 20:55 — T7.24a (B): salvo las registradas con ss_textura, que se muestrean igual que el atlas),
 * ni «callbacks» de usuario (se saltan). La legibilidad real (fuentes en pantalla, monitor) se mira en la sesión con ventana.
 *
 * Los dibujos de un frame se pueden GUARDAR (ss_guardar: una copia plana de vértices, índices y órdenes, con el atlas de ese
 * momento) para componerlos más tarde: la captura canónica de un frame llega del readback de aurora unos frames después.
 * ImGui::GetDrawData() vale desde ImGui::Render() (aurora lo llama en aurora_end_frame, también con la oculta: imgui::freeze)
 * hasta el siguiente NewFrame. */
#include "sobre.h"

#include <imgui.h>
#include <png.h>

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <memory>
#include <new>
#include <vector>

namespace {

constexpr int TAM_MAX = 8192;          /* lado máximo del lienzo */
constexpr int SUB_BITS = 8;
constexpr int64_t SUB = 1 << SUB_BITS; /* subpíxeles por píxel (punto fijo de los vértices) */
constexpr uint8_t GRIS_SIN_FONDO = 96; /* la imagen, si no se da captura */
constexpr int FONDO_W = 640, FONDO_H = 480; /* el fondo de siempre; RKO (13/11/26 07:34) — T7.22b (C): las _tam lo toman de cualquier tamaño (16:9: 853×480) */
constexpr int FONDO_MAX = 8192;

struct Atlas {
    int w = 0, h = 0;
    std::vector<uint8_t> px; /* RGBA, filas de arriba abajo */
};
struct Vert {
    float x, y, u, v;
    uint32_t col; /* como ImDrawVert::col (IM_COL32) */
};
struct Orden {
    float x0, y0, x1, y1; /* recorte */
    uint32_t idx0, n;     /* en SsDibujos::i (índices ya absolutos sobre SsDibujos::v) */
    bool textura;         /* usa el atlas de fuentes */
    int otra = -1;        /* RKO (13/11/26 20:55) — T7.24a (B): usa la textura registrada SsDibujos::texturas[otra] (ss_textura) */
};

/* La copia del atlas que comparten los dibujos guardados; se rehace si ImGui lo cambia (otra fuente, otro tamaño). */
std::shared_ptr<const Atlas> g_atlas;
/* RKO (13/11/26 20:55) — T7.24a (B): las texturas registradas con ss_textura (los marcos), por ImTextureID */
std::vector<std::pair<ImTextureID, std::shared_ptr<const Atlas>>> g_texturas;

std::shared_ptr<const Atlas> atlas_vigente() {
    unsigned char* px = nullptr;
    int w = 0, h = 0;
    ImGui::GetIO().Fonts->GetTexDataAsRGBA32(&px, &w, &h);
    if (px == nullptr || w <= 0 || h <= 0) return nullptr;
    const size_t n = (size_t)w * (size_t)h * 4;
    if (g_atlas && g_atlas->w == w && g_atlas->h == h && std::memcmp(g_atlas->px.data(), px, n) == 0) return g_atlas;
    auto a = std::make_shared<Atlas>();
    a->w = w, a->h = h;
    a->px.assign(px, px + n);
    g_atlas = a;
    return g_atlas;
}

struct Lienzo {
    int w, h;
    uint8_t* px; /* RGBA */
};

inline uint32_t canal(uint32_t col, int despl) { return (col >> despl) & 0xFFu; }

inline void mezclar(uint8_t* d, uint32_t r, uint32_t g, uint32_t b, uint32_t a) {
    if (a == 0) return;
    if (a >= 255) {
        d[0] = (uint8_t)r, d[1] = (uint8_t)g, d[2] = (uint8_t)b, d[3] = 255;
        return;
    }
    const uint32_t na = 255 - a;
    d[0] = (uint8_t)((r * a + d[0] * na + 127) / 255);
    d[1] = (uint8_t)((g * a + d[1] * na + 127) / 255);
    d[2] = (uint8_t)((b * a + d[2] * na + 127) / 255);
    d[3] = (uint8_t)(a + (d[3] * na + 127) / 255);
}

/* Texel del atlas en (u, v) con filtro bilineal y pinzado al borde; sale en t[4] (0-255, en coma flotante). */
inline void texel(const Atlas& at, float u, float v, float t[4]) {
    const float fx = u * (float)at.w - 0.5f, fy = v * (float)at.h - 0.5f;
    const float bx = std::floor(fx), by = std::floor(fy);
    const float ax = fx - bx, ay = fy - by;
    int x0 = (int)bx, y0 = (int)by, x1 = x0 + 1, y1 = y0 + 1;
    x0 = std::clamp(x0, 0, at.w - 1), x1 = std::clamp(x1, 0, at.w - 1);
    y0 = std::clamp(y0, 0, at.h - 1), y1 = std::clamp(y1, 0, at.h - 1);
    const uint8_t* p00 = &at.px[((size_t)y0 * at.w + x0) * 4];
    const uint8_t* p10 = &at.px[((size_t)y0 * at.w + x1) * 4];
    const uint8_t* p01 = &at.px[((size_t)y1 * at.w + x0) * 4];
    const uint8_t* p11 = &at.px[((size_t)y1 * at.w + x1) * 4];
    for (int k = 0; k < 4; k++) {
        const float arriba = (float)p00[k] + ((float)p10[k] - (float)p00[k]) * ax;
        const float abajo = (float)p01[k] + ((float)p11[k] - (float)p01[k]) * ax;
        t[k] = arriba + (abajo - arriba) * ay;
    }
}

inline int64_t fijo(float f) { return (int64_t)std::llround((double)f * (double)SUB); }

/* ¿Entra en el triángulo un punto que cae justo sobre la arista (dx, dy)? Solo si es de arriba o de la izquierda (con el área
 * positiva de abajo: el interior queda donde la función de arista es > 0; y crece hacia abajo). */
inline int64_t sesgo(int64_t dx, int64_t dy) { return (dy < 0 || (dy == 0 && dx > 0)) ? 0 : -1; }

/* Un triángulo, recortado a [cx0, cx1) × [cy0, cy1) (ya dentro del lienzo). `at` = NULL: sin textura. */
void triangulo(Lienzo& L, const Atlas* at, const Vert* a, const Vert* b, const Vert* c, int cx0, int cy0, int cx1, int cy1) {
    int64_t x0 = fijo(a->x), y0 = fijo(a->y), x1 = fijo(b->x), y1 = fijo(b->y), x2 = fijo(c->x), y2 = fijo(c->y);
    int64_t area = (x1 - x0) * (y2 - y0) - (y1 - y0) * (x2 - x0);
    if (area == 0) return;
    if (area < 0) { /* misma orientación para todos: se cambian b y c */
        std::swap(b, c);
        std::swap(x1, x2), std::swap(y1, y2);
        area = -area;
    }
    /* la caja del triángulo, en píxeles cuyo centro puede caer dentro */
    const int64_t minx = std::min({x0, x1, x2}), maxx = std::max({x0, x1, x2});
    const int64_t miny = std::min({y0, y1, y2}), maxy = std::max({y0, y1, y2});
    const int px0 = (int)std::max<int64_t>(cx0, (minx - SUB / 2 + SUB - 1) >> SUB_BITS); /* techo de (minx − ½) / SUB */
    const int px1 = (int)std::min<int64_t>(cx1 - 1, (maxx - SUB / 2) >> SUB_BITS);        /* suelo de (maxx − ½) / SUB */
    const int py0 = (int)std::max<int64_t>(cy0, (miny - SUB / 2 + SUB - 1) >> SUB_BITS);
    const int py1 = (int)std::min<int64_t>(cy1 - 1, (maxy - SUB / 2) >> SUB_BITS);
    if (px0 > px1 || py0 > py1) return;

    /* funciones de arista: e01 pesa c, e12 pesa a, e20 pesa b */
    const int64_t dx01 = x1 - x0, dy01 = y1 - y0, dx12 = x2 - x1, dy12 = y2 - y1, dx20 = x0 - x2, dy20 = y0 - y2;
    const int64_t s01 = sesgo(dx01, dy01), s12 = sesgo(dx12, dy12), s20 = sesgo(dx20, dy20);
    const int64_t cx = (int64_t)px0 * SUB + SUB / 2, cy = (int64_t)py0 * SUB + SUB / 2; /* centro del primer píxel */
    int64_t f01 = dx01 * (cy - y0) - dy01 * (cx - x0);
    int64_t f12 = dx12 * (cy - y1) - dy12 * (cx - x1);
    int64_t f20 = dx20 * (cy - y2) - dy20 * (cx - x2);

    const bool liso = a->col == b->col && b->col == c->col;
    const bool uv_fijo = at == nullptr || (a->u == b->u && b->u == c->u && a->v == b->v && b->v == c->v);
    /* color de cada vértice, en 0-255 */
    float col[3][4];
    const Vert* vs[3] = {a, b, c};
    for (int k = 0; k < 3; k++) {
        col[k][0] = (float)canal(vs[k]->col, IM_COL32_R_SHIFT), col[k][1] = (float)canal(vs[k]->col, IM_COL32_G_SHIFT);
        col[k][2] = (float)canal(vs[k]->col, IM_COL32_B_SHIFT), col[k][3] = (float)canal(vs[k]->col, IM_COL32_A_SHIFT);
    }
    float tx[4] = {255.f, 255.f, 255.f, 255.f};
    if (at != nullptr && uv_fijo) texel(*at, a->u, a->v, tx);
    uint32_t fijo_rgba[4] = {0, 0, 0, 0};
    if (liso && uv_fijo)
        for (int k = 0; k < 4; k++) fijo_rgba[k] = (uint32_t)(col[0][k] * tx[k] / 255.f + 0.5f);
    const double inv = 1.0 / (double)area;

    for (int y = py0; y <= py1; y++) {
        int64_t e01 = f01, e12 = f12, e20 = f20;
        uint8_t* d = L.px + ((size_t)y * L.w + px0) * 4;
        for (int x = px0; x <= px1; x++, d += 4, e01 -= dy01 * SUB, e12 -= dy12 * SUB, e20 -= dy20 * SUB) {
            if (e01 + s01 < 0 || e12 + s12 < 0 || e20 + s20 < 0) continue;
            if (liso && uv_fijo) {
                mezclar(d, fijo_rgba[0], fijo_rgba[1], fijo_rgba[2], fijo_rgba[3]);
                continue;
            }
            const float la = (float)((double)e12 * inv), lb = (float)((double)e20 * inv), lc = 1.f - la - lb;
            float t[4] = {tx[0], tx[1], tx[2], tx[3]};
            if (!uv_fijo) texel(*at, a->u * la + b->u * lb + c->u * lc, a->v * la + b->v * lb + c->v * lc, t);
            uint32_t o[4];
            for (int k = 0; k < 4; k++) {
                const float cc = liso ? col[0][k] : col[0][k] * la + col[1][k] * lb + col[2][k] * lc;
                const float v = cc * t[k] / 255.f + 0.5f;
                o[k] = v <= 0.f ? 0u : v >= 255.f ? 255u : (uint32_t)v;
            }
            mezclar(d, o[0], o[1], o[2], o[3]);
        }
        f01 += dx01 * SUB, f12 += dx12 * SUB, f20 += dx20 * SUB;
    }
}

/* El lienzo de partida: negro, y la captura (o gris) escalada al rectángulo de la imagen con filtro bilineal. */
void poner_fondo(Lienzo& L, const SobreMarco* m, const uint8_t* fondo, int fw, int fh) { /* T7.22b (C): con su tamaño */
    for (size_t i = 0, n = (size_t)L.w * L.h; i < n; i++) L.px[4 * i] = L.px[4 * i + 1] = L.px[4 * i + 2] = 0, L.px[4 * i + 3] = 255;
    if (!(m->img_w > 0.f) || !(m->img_h > 0.f)) return;
    const int x0 = std::max(0, (int)std::lround(m->img_x)), y0 = std::max(0, (int)std::lround(m->img_y));
    const int x1 = std::min(L.w, (int)std::lround(m->img_x + m->img_w)), y1 = std::min(L.h, (int)std::lround(m->img_y + m->img_h));
    const float kx = (float)fw / m->img_w, ky = (float)fh / m->img_h;
    for (int y = y0; y < y1; y++) {
        uint8_t* d = L.px + ((size_t)y * L.w + x0) * 4;
        if (fondo == nullptr) {
            for (int x = x0; x < x1; x++, d += 4) d[0] = d[1] = d[2] = GRIS_SIN_FONDO;
            continue;
        }
        const float fy = ((float)y + 0.5f - m->img_y) * ky - 0.5f;
        const float by = std::floor(fy), ay = fy - by;
        const int sy0 = std::clamp((int)by, 0, fh - 1), sy1 = std::clamp((int)by + 1, 0, fh - 1);
        for (int x = x0; x < x1; x++, d += 4) {
            const float fx = ((float)x + 0.5f - m->img_x) * kx - 0.5f;
            const float bx = std::floor(fx), ax = fx - bx;
            const int sx0 = std::clamp((int)bx, 0, fw - 1), sx1 = std::clamp((int)bx + 1, 0, fw - 1);
            const uint8_t* p00 = fondo + ((size_t)sy0 * fw + sx0) * 4;
            const uint8_t* p10 = fondo + ((size_t)sy0 * fw + sx1) * 4;
            const uint8_t* p01 = fondo + ((size_t)sy1 * fw + sx0) * 4;
            const uint8_t* p11 = fondo + ((size_t)sy1 * fw + sx1) * 4;
            for (int k = 0; k < 3; k++) {
                const float arriba = (float)p00[k] + ((float)p10[k] - (float)p00[k]) * ax;
                const float abajo = (float)p01[k] + ((float)p11[k] - (float)p01[k]) * ax;
                d[k] = (uint8_t)(arriba + (abajo - arriba) * ay + 0.5f);
            }
        }
    }
}

bool tam_lienzo(const SobreMarco* m, int* w, int* h) {
    if (m == nullptr || !(m->win_w >= 1.f) || !(m->win_h >= 1.f) || m->win_w > (float)TAM_MAX || m->win_h > (float)TAM_MAX) return false;
    *w = (int)std::lround(m->win_w), *h = (int)std::lround(m->win_h);
    return true;
}

/* PNG RGB de 8 bits (la A del lienzo no se escribe: siempre es 255). Sin objetos de C++ a este lado del setjmp de libpng. */
bool escribir_png(const char* ruta, const uint8_t* rgba, int w, int h) {
    FILE* f = std::fopen(ruta, "wb");
    if (f == nullptr) return false;
    uint8_t* fila = static_cast<uint8_t*>(std::malloc((size_t)w * 3));
    png_structp png = png_create_write_struct(PNG_LIBPNG_VER_STRING, nullptr, nullptr, nullptr);
    png_infop info = png != nullptr ? png_create_info_struct(png) : nullptr;
    if (fila == nullptr || png == nullptr || info == nullptr || setjmp(png_jmpbuf(png))) {
        png_destroy_write_struct(&png, &info);
        std::free(fila);
        std::fclose(f);
        return false;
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
    return std::fclose(f) == 0;
}

} // namespace

/* Los dibujos de un frame: todo plano y propio (nada apunta a memoria de ImGui). */
struct SsDibujos {
    std::vector<Vert> v;
    std::vector<uint32_t> i;
    std::vector<Orden> o;
    std::shared_ptr<const Atlas> atlas;
    std::vector<std::shared_ptr<const Atlas>> texturas; /* RKO (13/11/26 20:55) — T7.24a (B): las de ss_textura que usan estos dibujos */
    unsigned otras_texturas = 0; /* órdenes con una textura que no es el atlas ni está registrada (se pintan lisas) */
};

extern "C" SsDibujos* ss_guardar(void) {
    if (ImGui::GetCurrentContext() == nullptr) return nullptr;
    const ImDrawData* dd = ImGui::GetDrawData(); /* NULL antes del primer Render */
    SsDibujos* d = new (std::nothrow) SsDibujos;
    if (d == nullptr) return nullptr;
    d->atlas = atlas_vigente();
    if (dd == nullptr) return d; /* nada dibujado: solo el fondo */
    const ImTextureID tex_atlas = ImGui::GetIO().Fonts->TexID;
    const ImVec2 org = dd->DisplayPos;
    for (int n = 0; n < dd->CmdListsCount; n++) {
        const ImDrawList* l = dd->CmdLists[n];
        const uint32_t v0 = (uint32_t)d->v.size();
        d->v.reserve(d->v.size() + (size_t)l->VtxBuffer.Size);
        for (const ImDrawVert& v : l->VtxBuffer) d->v.push_back({v.pos.x - org.x, v.pos.y - org.y, v.uv.x, v.uv.y, v.col});
        for (const ImDrawCmd& c : l->CmdBuffer) {
            if (c.UserCallback != nullptr || c.ElemCount == 0) continue; /* nada que rasterizar */
            Orden q;
            q.x0 = c.ClipRect.x - org.x, q.y0 = c.ClipRect.y - org.y, q.x1 = c.ClipRect.z - org.x, q.y1 = c.ClipRect.w - org.y;
            q.idx0 = (uint32_t)d->i.size(), q.n = c.ElemCount;
            q.textura = c.GetTexID() == tex_atlas;
            if (!q.textura) { /* RKO (13/11/26 20:55) — T7.24a (B): ¿una registrada? */
                for (const auto& t : g_texturas)
                    if (t.first == c.GetTexID()) {
                        size_t k = 0;
                        while (k < d->texturas.size() && d->texturas[k] != t.second) k++;
                        if (k == d->texturas.size()) d->texturas.push_back(t.second);
                        q.otra = (int)k;
                        break;
                    }
                if (q.otra < 0) d->otras_texturas++;
            }
            for (unsigned k = 0; k < c.ElemCount; k++) d->i.push_back(v0 + c.VtxOffset + l->IdxBuffer[(int)(c.IdxOffset + k)]);
            d->o.push_back(q);
        }
    }
    return d;
}

extern "C" void ss_liberar(SsDibujos* d) { delete d; }

/* RKO (13/11/26 20:55) — T7.24a (B): sobre.h. Los dibujos ya guardados conservan su copia (shared_ptr) aunque se olvide o cambie aquí. */
extern "C" void ss_textura(uint64_t id, int w, int h, const uint8_t* rgba) {
    const ImTextureID tid = (ImTextureID)id;
    for (size_t k = 0; k < g_texturas.size(); k++)
        if (g_texturas[k].first == tid) {
            g_texturas.erase(g_texturas.begin() + (long)k);
            break;
        }
    if (rgba == nullptr || w < 1 || h < 1) return;
    auto a = std::make_shared<Atlas>();
    a->w = w, a->h = h;
    a->px.assign(rgba, rgba + (size_t)w * (size_t)h * 4);
    g_texturas.emplace_back(tid, std::move(a));
}

extern "C" int ss_tam(const SobreMarco* m, int* w, int* h) { return tam_lienzo(m, w, h) ? 0 : -1; }

extern "C" int ss_rasterizar(const SsDibujos* d, const SobreMarco* m, const uint8_t* fondo_rgba_640x480, uint8_t* rgba) {
    return ss_rasterizar_tam(d, m, fondo_rgba_640x480, FONDO_W, FONDO_H, rgba);
}

/* RKO (13/11/26 07:34) — T7.22b (C): lo mismo con el fondo de fw × fh (la captura canónica 16:9) */
extern "C" int ss_rasterizar_tam(const SsDibujos* d, const SobreMarco* m, const uint8_t* fondo_rgba, int fw, int fh, uint8_t* rgba) {
    Lienzo L{};
    if (rgba == nullptr || !tam_lienzo(m, &L.w, &L.h)) return -1;
    if (fondo_rgba != nullptr && (fw < 1 || fh < 1 || fw > FONDO_MAX || fh > FONDO_MAX)) return -1;
    SsDibujos* propio = nullptr;
    if (d == nullptr) { /* los de ahora */
        propio = ss_guardar();
        if (propio == nullptr) return -1;
        d = propio;
    }
    L.px = rgba;
    poner_fondo(L, m, fondo_rgba, fw, fh);
    const Atlas* at = d->atlas.get();
    for (const Orden& q : d->o) {
        /* el recorte, como el «scissor» del backend: se pinza a la ventana y se trunca a enteros (origen y tamaño) */
        const float fx0 = std::max(q.x0, 0.f), fy0 = std::max(q.y0, 0.f);
        const float fx1 = std::min(q.x1, (float)L.w), fy1 = std::min(q.y1, (float)L.h);
        if (fx1 <= fx0 || fy1 <= fy0) continue;
        const int cx0 = (int)fx0, cy0 = (int)fy0;
        const int cx1 = std::min(L.w, cx0 + (int)(fx1 - fx0)), cy1 = std::min(L.h, cy0 + (int)(fy1 - fy0));
        for (uint32_t k = 0; k + 2 < q.n; k += 3) {
            const uint32_t ia = d->i[q.idx0 + k], ib = d->i[q.idx0 + k + 1], ic = d->i[q.idx0 + k + 2];
            if (ia >= d->v.size() || ib >= d->v.size() || ic >= d->v.size()) continue;
            triangulo(L, q.textura ? at : q.otra >= 0 ? d->texturas[(size_t)q.otra].get() : nullptr, &d->v[ia], &d->v[ib], &d->v[ic], cx0,
                      cy0, cx1, cy1);
        }
    }
    if (d->otras_texturas != 0) {
        static bool avisado = false;
        if (!avisado)
            std::fprintf(stderr, "scon4: sobre: %u órdenes de ImGui con una textura que no es el atlas de fuentes: se componen con su "
                                 "color liso\n", d->otras_texturas);
        avisado = true;
    }
    ss_liberar(propio);
    return 0;
}

extern "C" int ss_componer_guardado(const SsDibujos* d, const SobreMarco* m, const uint8_t* fondo_rgba_640x480, const char* ruta_png) {
    return ss_componer_guardado_tam(d, m, fondo_rgba_640x480, FONDO_W, FONDO_H, ruta_png);
}

/* RKO (13/11/26 07:34) — T7.22b (C) */
extern "C" int ss_componer_guardado_tam(const SsDibujos* d, const SobreMarco* m, const uint8_t* fondo_rgba, int fw, int fh, const char* ruta_png) {
    int w = 0, h = 0;
    if (ruta_png == nullptr || !tam_lienzo(m, &w, &h)) return -1;
    uint8_t* px = static_cast<uint8_t*>(std::malloc((size_t)w * h * 4));
    if (px == nullptr) return -1;
    int rc = ss_rasterizar_tam(d, m, fondo_rgba, fw, fh, px);
    if (rc == 0 && !escribir_png(ruta_png, px, w, h)) {
        std::fprintf(stderr, "scon4: sobre: no se puede escribir %s\n", ruta_png);
        rc = -1;
    }
    std::free(px);
    return rc;
}

extern "C" int ss_componer(const SobreMarco* m, const uint8_t* fondo_rgba_640x480, const char* ruta_png) {
    return ss_componer_guardado(nullptr, m, fondo_rgba_640x480, ruta_png);
}

/* La captura canónica como llega del readback de aurora (RGBA8 de GX: teselas de 4×4, 32 bytes de AR y 32 de GB cada una; lo que
 * recibe ac::escribir_png) → RGBA lineal de 640×480 para ss_componer. */
extern "C" void ss_gx_a_rgba(const uint8_t* gx, uint8_t* rgba) { ss_gx_a_rgba_tam(gx, FONDO_W, FONDO_H, rgba); }

/* RKO (13/11/26 07:34) — T7.22b (C): de w × h (teselas de 4×4 completas, como ac::escribir_png: (w + 3) / 4 por fila) */
extern "C" void ss_gx_a_rgba_tam(const uint8_t* gx, int w, int h, uint8_t* rgba) {
    const int tx_n = (w + 3) / 4;
    for (int y = 0; y < h; y++)
        for (int x = 0; x < w; x++) {
            const uint8_t* t = gx + ((size_t)(y / 4) * tx_n + x / 4) * 64;
            const int i = (y % 4) * 4 + x % 4;
            uint8_t* o = rgba + ((size_t)y * w + x) * 4;
            o[0] = t[2 * i + 1], o[1] = t[32 + 2 * i], o[2] = t[32 + 2 * i + 1], o[3] = 255;
        }
}
