/* RKO (10/12/26 08:05) — T9.16b (A): el visor del PC en el banco (visor_vita.h). Lo que en el PC hace interfaz.cpp (B, T7.21a) para la ventana, aquí
 * para la presentación de la Vita (y, sin dibujar, para el banco de Linux del oráculo): vs_cierre en cada copia, vp_logico en cada frame lógico, el
 * marco y el dibujo de las capas. Más lo que visor_sobre.cpp y visor_paneles.cpp toman de interfaz.cpp (iz_fuente, iz_fuente_px, sm_tarjetas_alto):
 * en el banco no hay TTF del sistema ni tarjetas del mando (la fuente de serie de ImGui, la del menú; ninguna tarjeta). C++20 sin excepciones ni RTTI. */
extern "C" {
#include "os/visor_data.h" /* C sin guardas de C++ (como en visor_sobre.cpp: antes que sobre.h) */
}
#include "visor_vita.h"

#include "visor2d.h" /* VISOR_CAPA_* */
#include "entreno.h"  /* eo_opciones: escala_panel (el tamaño de la ventaja) */

#include <imgui.h>

#include <cfloat>
#include <cmath>
#include <cstdio>
#include <cstring>

unsigned vvv_capas;

namespace {
VisorFrame g_vf; /* el de vvv_logico (como g_vf de interfaz.cpp) */

uint32_t bits(float x) {
    uint32_t u;
    std::memcpy(&u, &x, sizeof u);
    return u;
}

/* RKO (10/12/26 09:52) — T9.16b (A), e3: DECISIÓN DEL USUARIO (AVISOS 09:19): en la Vita el visor = las cajas + SOLO la ventaja (+N/−N) en grande encima de
 * cada luchador, del color de su signo; sin el panel de frame data ni el historial (ilegibles en la tele a 960×544). La cifra es la del panel
 * (vp_cifras: la ventaja del último movimiento medido del luchador, «-» si no la hay) y el sitio se proyecta como las cajas: x = la raíz del
 * luchador (x, y, z), y = lo más alto de sus esferas de recepción (centro − semieje), en píxeles lógicos del EFB (640×480). Sin cámara, con el
 * menú de pausa del juego, sin movimiento medido, con el movimiento aún en curso o sin cifra: nada. Lo comparten el dibujo y el oráculo («A»). */
struct Ventaja {
    int hueco, signo;
    char txt[12];
    float px, top; /* píxeles lógicos del EFB: el centro en x y lo más alto del luchador */
    float x0, x1;  /* e5: lo que ocupa a lo ancho (esferas con su semieje), para ponerla al lado si encima pisaría el marcador */
};
int ventajas(Ventaja* out, int max) {
    const VsCamara* c = nullptr;
    const VisorFrame* v = vs_instantanea(&c);
    int n = 0;
    if (c == nullptr || !c->valida || vs_menu_juego()) return 0;
    for (int i = 0; i < v->n && n < max; i++) {
        const VisorLuchador& l = v->l[i];
        VpCifras k;
        if (!vp_cifras(l.hueco, &k) || !k.mov || k.en_curso || k.ventaja[0] == '\0' || std::strcmp(k.ventaja, "-") == 0) continue;
        const float raiz[3] = {l.x, l.y, l.z};
        float px, py;
        if (!vs_proyectar(raiz, &px, &py)) continue;
        float top = py, x0 = px, x1 = px;
        const float* M = c->vista;
        for (int e = 0; e < l.n_esferas; e++) {
            const VisorEsfera& s = l.esferas[e];
            for (int j = 0; j < (s.capsula ? 2 : 1); j++) {
                const float* q = j ? s.c1 : s.c0;
                float qx, qy;
                if (!vs_proyectar(q, &qx, &qy)) continue;
                const float w = -(M[8] * q[0] + M[9] * q[1] + M[10] * q[2] + M[11]);
                const float ey = std::fabs(s.radio) * std::fabs(c->proy[2] * c->vp[1]) / w;
                const float ex = std::fabs(s.radio) * std::fabs(c->proy[0] * c->vp[0]) / w;
                if (qy - ey < top) top = qy - ey;
                if (qx - ex < x0) x0 = qx - ex;
                if (qx + ex > x1) x1 = qx + ex;
            }
        }
        Ventaja& o = out[n++];
        o.hueco = l.hueco, o.signo = k.signo, o.px = px, o.top = top, o.x0 = x0, o.x1 = x1;
        std::snprintf(o.txt, sizeof o.txt, "%s", k.ventaja);
    }
    return n;
}

void dibujar_ventajas(const SobreMarco* m) {
    Ventaja a[VISOR_NSLOT];
    const int n = ventajas(a, VISOR_NSLOT);
    if (n == 0) return;
    ImFont* f = ImGui::GetIO().Fonts->Fonts.Size > 0 ? ImGui::GetIO().Fonts->Fonts[0] : ImGui::GetFont();
    float esc = eo_opciones()->escala_panel;
    if (!(esc > 0.f)) esc = 1.f;
    /* la fuente del menú es ProggyClean horneada a 26 px: múltiplos enteros de 13 px salen nítidos; 52 px (×1) se lee en la tele desde el sofá */
    float px = std::floor(4.f * esc + 0.5f) * 13.f;
    if (px < 39.f) px = 39.f;
    const float kx = m->img_w / 640.f, ky = m->img_h / 480.f, borde = std::floor(px / 13.f);
    ImDrawList* dl = ImGui::GetBackgroundDrawList();
    dl->PushClipRect(ImVec2(m->img_x, m->img_y), ImVec2(m->img_x + m->img_w, m->img_y + m->img_h), true);
    for (int i = 0; i < n; i++) {
        const ImVec2 t = f->CalcTextSizeA(px, FLT_MAX, 0.f, a[i].txt);
        float x = std::floor(m->img_x + a[i].px * kx - t.x * 0.5f), y = std::floor(m->img_y + a[i].top * ky - t.y - 0.25f * px);
        /* RKO (10/12/26 10:27) — T9.16b (A), e5: nunca encima del marcador del juego (barras de vida y reloj: el 23 % de arriba de la imagen; en la e3 el
         * «+12» del clon en el aire salía junto al reloj). Si encima no cabe, AL LADO del luchador (a la derecha; si se sale, a la izquierda), a la altura
         * de su parte de arriba, y siempre por debajo del marcador. */
        const float hud = std::floor(m->img_y + 0.23f * m->img_h);
        if (y < hud) {
            const float gap = 0.25f * px, yl = std::floor(m->img_y + a[i].top * ky);
            y = yl > hud ? yl : hud;
            x = std::floor(m->img_x + a[i].x1 * kx + gap);
            if (x + t.x > m->img_x + m->img_w - 4.f) x = std::floor(m->img_x + a[i].x0 * kx - gap - t.x);
        }
        if (x < m->img_x + 4.f) x = m->img_x + 4.f;
        if (x + t.x > m->img_x + m->img_w - 4.f) x = m->img_x + m->img_w - 4.f - t.x;
        if (y < hud) y = hud;
        if (y + t.y > m->img_y + m->img_h - 4.f) y = m->img_y + m->img_h - 4.f - t.y;
        const ImU32 col = a[i].signo > 0 ? IM_COL32(90, 235, 90, 255) : a[i].signo < 0 ? IM_COL32(255, 80, 80, 255) : IM_COL32(240, 240, 240, 255);
        for (int dy = -1; dy <= 1; dy++) /* el contorno negro: legible sobre cualquier fondo */
            for (int dx = -1; dx <= 1; dx++)
                if (dx || dy) dl->AddText(f, px, ImVec2(x + dx * borde, y + dy * borde), IM_COL32(0, 0, 0, 230), a[i].txt);
        dl->AddText(f, px, ImVec2(x, y), col, a[i].txt);
    }
    dl->PopClipRect();
}
} // namespace

/* ---- lo que visor_sobre.cpp y visor_paneles.cpp piden a interfaz.cpp (sobre.h) ---- */
/* RKO (10/12/26 09:02) — T9.16b (A), e2: la fuente del menú, DADA (no nullptr). Con nullptr, visor_paneles la trata como «de serie a 13 px» y redondea cada
 * tamaño a múltiplos de su FontSize; la del menú está horneada a 26 px (menu_vita.cpp), así que los textos pequeños (los frames del historial, las
 * cabeceras) salían a 26 y el panel compacto se montaba (fotos de la e1, línea 4, frente a la referencia del PC a 16:9). Dada, escala sin redondear. */
extern "C" struct ImFont* iz_fuente(void) { return ImGui::GetCurrentContext() != nullptr && ImGui::GetIO().Fonts->Fonts.Size > 0 ? ImGui::GetIO().Fonts->Fonts[0] : nullptr; }
extern "C" float iz_fuente_px(void) { return 13.f; }
extern "C" float sm_tarjetas_alto(const SobreMarco* m) {
    (void)m;
    return 0.f; /* sin tarjetas del mando en la Vita */
}
extern "C" unsigned iz_capas(void) { return vvv_capas; }

/* ---- el visor ---- */
extern "C" void vvv_cierre(const GxTrad* tr, const GxMemView* mem) { vs_cierre(tr, mem); }

extern "C" void vvv_logico(void) {
    visor_leer(&g_vf);
    vp_logico(&g_vf);
}

extern "C" void vvv_marco(SobreMarco* m, int ancho169, int pausado, uint32_t logico, int32_t escena) {
    std::memset(m, 0, sizeof *m);
    m->win_w = 960.f, m->win_h = 544.f;
    /* como gxgl_presentar a 960×544: 16:9 = la pantalla entera; 4:3 = 544 · 4/3 de ancho, centrado (bandas negras a los lados) */
    m->img_h = 544.f, m->img_y = 0.f;
    m->img_w = ancho169 ? 960.f : 544.f * 4.f / 3.f;
    m->img_x = (960.f - m->img_w) * 0.5f;
    m->ui = m->img_h / 480.f;
    m->pausado = pausado;
    m->logico = logico;
    m->escena = escena;
}

extern "C" void vvv_dibujar(const SobreMarco* m) {
    /* RKO (10/12/26 09:52) — T9.16b (A), e3: la decisión del usuario: cajas + la ventaja grande (con la capa de cajas, el «visor» de la Vita); sin vp_dibujar */
    if (vvv_capas & VISOR_CAPA_CAJAS) vs_dibujar(m), dibujar_ventajas(m);
}

extern "C" void vvv_aviso(const char* t) {
    ImFont* f = ImGui::GetIO().Fonts->Fonts.Size > 0 ? ImGui::GetIO().Fonts->Fonts[0] : ImGui::GetFont();
    const float px = 26.f;
    const ImVec2 sz = f->CalcTextSizeA(px, FLT_MAX, 0.f, t);
    const float x = std::floor((960.f - sz.x) * 0.5f), y = 544.f - sz.y - 14.f;
    ImDrawList* dl = ImGui::GetForegroundDrawList();
    dl->AddRectFilled(ImVec2(x - 10.f, y - 6.f), ImVec2(x + sz.x + 10.f, y + sz.y + 6.f), IM_COL32(0, 0, 0, 200), 6.f);
    dl->AddText(f, px, ImVec2(x, y), IM_COL32(255, 230, 120, 255), t);
}

/* ---- el oráculo ---- */
extern "C" void vvo_cabecera(FILE* f) {
    if (f == nullptr) return;
    std::fprintf(f, "# RKO — T9.16b (A): oráculo del visor (visor_vita.cpp). Floats en hexadecimal (bits IEEE).\n"
                    "# I copia logico_al_cerrar frame_img hay_n menu_juego | cam valida origen cobj vista[12] proy[6] vp[6]\n"
                    "# E hueco k capsula radio px0 py0 px1 py1 ex ey   (esfera de recepción proyectada: centros en píxeles lógicos del EFB 640x480, "
                    "semiejes de la elipse; «-» si queda detrás de la cámara)\n"
                    "# C hueco k golpea radio px0 py0 px1 py1 ex ey   (caja de golpe: p0 → p1)\n"
                    "# A hueco signo «ventaja» px top   (e3: la ventaja grande de la Vita: x de la raíz, lo más alto de las esferas; píxeles lógicos del EFB)\n"
                    "# P logico hueco | los textos del panel (vp_cifras) | S las secundarias | H nota frames (historial)\n");
}

namespace {
/* un punto de mundo → píxeles lógicos (vs_proyectar, el de visor_sobre.cpp) y su distancia w a la cámara (la vista de la instantánea) */
void punto(FILE* f, const VsCamara* c, const float p[3], float radio) {
    float px, py;
    if (!vs_proyectar(p, &px, &py)) {
        std::fprintf(f, " - - - -");
        return;
    }
    const float* M = c->vista;
    const float w = -(M[8] * p[0] + M[9] * p[1] + M[10] * p[2] + M[11]);
    const float ex = std::fabs(radio) * std::fabs(c->proy[0] * c->vp[0]) / w;
    const float ey = std::fabs(radio) * std::fabs(c->proy[2] * c->vp[1]) / w;
    std::fprintf(f, " %08x %08x %08x %08x", bits(px), bits(py), bits(ex), bits(ey));
}
} // namespace

extern "C" void vvo_imagen(FILE* f, int64_t copia, uint32_t logico) {
    if (f == nullptr) return;
    const VsCamara* c = nullptr;
    const VisorFrame* v = vs_instantanea(&c);
    std::fprintf(f, "I %lld %u %u %d %d |", (long long)copia, (unsigned)logico, (unsigned)v->frame, v->n, vs_menu_juego());
    std::fprintf(f, " %d %d %08x", c->valida, c->origen, (unsigned)c->cobj);
    for (float x : c->vista) std::fprintf(f, " %08x", bits(x));
    for (float x : c->proy) std::fprintf(f, " %08x", bits(x));
    for (float x : c->vp) std::fprintf(f, " %08x", bits(x));
    std::fputc('\n', f);
    if (!c->valida) return;
    {
        Ventaja a[VISOR_NSLOT];
        const int n = ventajas(a, VISOR_NSLOT);
        for (int i = 0; i < n; i++) std::fprintf(f, "A %d %d «%s» %08x %08x\n", a[i].hueco, a[i].signo, a[i].txt, bits(a[i].px), bits(a[i].top));
    }
    for (int i = 0; i < v->n; i++) {
        const VisorLuchador& l = v->l[i];
        for (int k = 0; k < l.n_esferas; k++) {
            const VisorEsfera& e = l.esferas[k];
            std::fprintf(f, "E %d %d %d %08x", l.hueco, k, e.capsula, bits(e.radio));
            punto(f, c, e.c0, e.radio);
            punto(f, c, e.capsula ? e.c1 : e.c0, e.radio);
            std::fputc('\n', f);
        }
        const int golpea = visor2d_golpea(&l);
        for (int k = 0; k < l.n_cajas; k++) {
            const VisorCaja& b = l.cajas[k];
            std::fprintf(f, "C %d %d %d %08x", l.hueco, k, golpea, bits(b.radio));
            punto(f, c, b.p0, b.radio);
            punto(f, c, b.p1, b.radio);
            std::fputc('\n', f);
        }
    }
}

extern "C" void vvo_logico(FILE* f, uint32_t logico) {
    if (f == nullptr) return;
    for (int h = 0; h < VISOR_NSLOT; h++) {
        VpCifras c;
        if (!vp_cifras(h, &c)) continue;
        std::fprintf(f, "P %u %d | %d %s %d/%d %d/%d %d%% %d %d %d «%s» %d %d %d «%s» «%s» «%s» «%s» «%s» «%s» %d «%s»\n", (unsigned)logico, h, c.cpu, c.nombre,
                     (int)c.vida, (int)c.vmax, (int)c.guardia, (int)c.gmax, c.chakra_pct, c.libre, (int)c.hitstun, (int)c.blockstun, c.estado, c.mov,
                     c.en_curso, (int)c.accion, c.nota, c.arranque, c.activos, c.recuperacion, c.ventaja, c.dano, c.signo, c.resultado);
        char lineas[16][128];
        const int n = vp_secundarias(h, lineas, 16);
        for (int k = 0; k < n; k++) std::fprintf(f, "S %u %d %d «%s»\n", (unsigned)logico, h, k, lineas[k]);
        for (int k = 0; k < 16; k++) {
            char nota[32];
            uint32_t fr = 0;
            if (!vp_historial(h, k, nota, sizeof nota, &fr)) break;
            std::fprintf(f, "H %u %d %d «%s» %u\n", (unsigned)logico, h, k, nota, (unsigned)fr);
        }
    }
}
