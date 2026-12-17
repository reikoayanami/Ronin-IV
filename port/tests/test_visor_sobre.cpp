/* RKO (11/11/26 20:03) — T7.21a (A): pruebas de las cajas y esferas sobre la imagen (port/src/gfx/visor_sobre.cpp; sobre.h: vs_*). Sin juego, sin
 * GPU y sin ventana: una RAM de consola sintética (24 MiB con las listas de GObj, un CObj y sus WObj en big-endian), un visor_leer
 * de mentira que devuelve el VisorFrame que se le ponga, un GxTrad con las perspectivas «vistas» y un contexto de ImGui a mano.
 *   1. sin cámara en la RAM: nada que proyectar ni que pintar;
 *   2. la instantánea que va con cada imagen: lo leído al cerrar la copia k (geometría y vista) se enseña con la imagen k + 1; si
 *      el contador de frames lógicos salta, se tira;
 *   3. la proyección: la del traductor que casa con el CObj aunque otra tenga más vértices (origen 1), la de más vértices si
 *      ninguna casa (2) y la calculada del CObj si el traductor no vio ninguna (3); vs_proyectar frente a la cuenta hecha aquí;
 *   4. un CObj sucio al cerrar: la vista que rehará el dibujo (C_MTXLookAt con ojo, up del roll y objetivo), no la que tiene;
 *   5. el dibujo: recorte al rectángulo de la imagen, una esfera donde toca y del tamaño que toca (elipse: píxeles no cuadrados),
 *      el color del jugador, la caja roja si golpea y naranja si no, la de distancia sin relleno, la esfera apagada en gris, nada
 *      de lo que queda detrás de la cámara o fuera de la imagen, nada con la capa sin cámara y nada de un luchador cuyo modelo el
 *      juego no dibuja (salvo que tenga cajas de golpe);
 *   6. una muestra en PNG (DIR/muestra.png, con sobre_soft) para mirarla;
 *   7. el coste por frame de vs_cierre y vs_dibujar con 2 y con 4 luchadores (informativo: lo imprime).
 * Uso: test_visor_sobre DIR
 * RKO (12/11/26 18:45) — T7.21b (C): con las opciones de entreno.h (entreno_opciones.cpp de A, tal cual; se cambian con eo_mutables()). Con los
 * valores por defecto, todo lo de arriba sale igual que en T7.21a. Además:
 *   8. el menú de pausa del juego (SlibPause 0x80222FB0 de la RAM sintética): con paso > 0 y cuenta = 0 leídos al cerrar la copia k no
 *      se pinta nada en la imagen k + 2 (ni en la pausa del port sobre ella) hasta la k + 2 del cierre (paso −10); con el parón de un
 *      golpe (paso 8, cuenta > 0) sí, y con ocultar_con_menus = 0 también; vs_menu_cierre (capa de cajas apagada) lo sigue igual;
 *   9. el rastro de los frames activos: se apuntan los activos (no los de arranque ni recuperación, ni un parón ni uno repetido), se pinta
 *      con rastro = 1 donde estuvo la caja (sin repetir la viva), rastro_frames recorta a los más nuevos y se borra al empezar otro
 *      ataque (no al andar);
 *  10. las opciones de dibujo: el color de P1 y de la caja que golpea, relleno de las esferas 0 (solo trazo), esferas apagadas no,
 *      grosor 2 (trazo más ancho). */
extern "C" {
#include "os/visor_data.h"
}
#include "entreno.h"
#include "sobre.h"
#include "visor2d.h"

#include <imgui.h>

#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <sys/stat.h>
#include <time.h>
#include <vector>

namespace {
int fallos = 0;
#define COMPRUEBA(c, ...) \
    do { \
        if (!(c)) { \
            fallos++; \
            std::fprintf(stderr, "FALLO %s:%d: %s — ", __FILE__, __LINE__, #c); \
            std::fprintf(stderr, __VA_ARGS__); \
            std::fprintf(stderr, "\n"); \
        } \
    } while (0)

/* ---- la RAM de consola sintética ---- */
constexpr uint32_t MEM = 0x01800000u;
uint8_t* ram;
GxMemView vista_mem;
void w8(uint32_t a, uint8_t v) { ram[a - 0x80000000u] = v; }
void w16(uint32_t a, uint16_t v) { w8(a, (uint8_t)(v >> 8)), w8(a + 1, (uint8_t)v); }
void w32(uint32_t a, uint32_t v) { w16(a, (uint16_t)(v >> 16)), w16(a + 2, (uint16_t)v); }
void wf(uint32_t a, float f) {
    uint32_t w;
    std::memcpy(&w, &f, 4);
    w32(a, w);
}
uint32_t bits(float f) {
    uint32_t w;
    std::memcpy(&w, &f, 4);
    return w;
}
constexpr uint32_t TABLA = 0x80300000u, GOBJ_OTRO = 0x80301000u, GOBJ_CAM = 0x80301100u, COBJ = 0x80302000u, WOJO = 0x80302100u,
                   WOBJ = 0x80302200u, CHR = 0x80310000u, NODO = 0x80311000u, TAB_ESF = 0x80312000u;
constexpr float FOV = 40.f, ASP = 1.27f;

/* vista «mirando a −z» desde (x, 10, 40): rotación identidad, traslación (−x, −10, −40) */
void poner_vista(float x) {
    const float M[12] = {1, 0, 0, -x, 0, 1, 0, -10, 0, 0, 1, -40};
    for (int i = 0; i < 12; i++) wf(COBJ + 0x54 + 4 * i, M[i]);
}
void montar_camara() {
    w8(0x80277A80u, 2);         /* p_link_max */
    w32(0x80277AA4u, TABLA);    /* tabla de primeros */
    w8(0x80277AC3u, 3);         /* tipo de objeto «CObj» */
    w32(TABLA + 4, GOBJ_OTRO);  /* p_link 1: un GObj cualquiera y luego la cámara */
    w16(GOBJ_OTRO, 0x4000), w8(GOBJ_OTRO + 6, 3), w32(GOBJ_OTRO + 8, GOBJ_CAM), w32(GOBJ_OTRO + 0x28, 0x80305000u);
    w16(GOBJ_CAM, 0), w8(GOBJ_CAM + 6, 3), w32(GOBJ_CAM + 8, 0), w32(GOBJ_CAM + 0x28, COBJ);
    w32(COBJ + 8, 0);
    wf(COBJ + 0x0C, 0), wf(COBJ + 0x10, 640), wf(COBJ + 0x14, 0), wf(COBJ + 0x18, 480);
    w32(COBJ + 0x24, WOJO), w32(COBJ + 0x28, WOBJ);
    wf(COBJ + 0x2C, 0);
    wf(COBJ + 0x38, 0.1f), wf(COBJ + 0x3C, 32768.f), wf(COBJ + 0x40, FOV), wf(COBJ + 0x44, ASP);
    w8(COBJ + 0x50, 1);
    poner_vista(0);
    w32(WOJO + 8, 0), wf(WOJO + 0xC, 0), wf(WOJO + 0x10, 10), wf(WOJO + 0x14, 40);
    w32(WOBJ + 8, 0), wf(WOBJ + 0xC, 0), wf(WOBJ + 0x10, 10), wf(WOBJ + 0x14, 0);
}

/* las de prueba de visor_sobre.cpp (T7.21b; no están en sobre.h) */
extern "C" int vs_rastro(int h, uint32_t* frame_nuevo);

/* ---- el visor_leer de mentira ---- */
VisorFrame que_leer;
uint32_t contador = 100; /* GameState+0x34 */
} // namespace

extern "C" int visor_leer(VisorFrame* f) {
    *f = que_leer;
    f->frame = contador - 1u;
    f->escena = 6;
    return f->n;
}

/* RKO (13/11/26 19:13) — T7.23 (A): la extensión de mentira (una copia de que_leer_x con lo pedido) y cuántas veces se ha pedido */
namespace {
VisorExtra que_leer_x;
int llamadas_extra = 0;
} // namespace
extern "C" int visor_leer_extra(VisorExtra* x, const VisorFrame* f, unsigned que) {
    llamadas_extra++;
    *x = que_leer_x;
    x->frame = f ? f->frame : 0;
    x->que = que;
    if (!(que & VISOR_EXTRA_PROY)) x->n_proy = 0;
    if (!(que & VISOR_EXTRA_AGARRE)) x->n_agarre = 0;
    return x->n_proy + x->n_agarre;
}

namespace {
/* un luchador en (x, 0, 0) con una esfera de radio r en (x, 10, 0); su modelo (c+0x110) con los flags de uno que se dibuja */
constexpr uint32_t MODELO_VISIBLE = 0x00040810u, MODELO_OCULTO = 0x00040811u;
void un_luchador(VisorFrame* f, int i, int hueco, float x, float r) {
    VisorLuchador& l = f->l[i];
    std::memset(&l, 0, sizeof l);
    l.hueco = hueco, l.chr = CHR + 0x1000u * (uint32_t)i, l.x = x;
    w32(l.chr + 0x110, l.chr + 0x800), w32(l.chr + 0x800, MODELO_VISIBLE);
    l.esferas_nodo = 1, l.n_esferas = 1;
    l.esferas[0].radio = r, l.esferas[0].c0[0] = x, l.esferas[0].c0[1] = 10;
    if (f->n < i + 1) f->n = i + 1;
}

/* la proyección de la prueba (C_MTXPerspective + viewport de 640×480) */
struct Proy {
    float p0, p2;
};
Proy proy_de(float fov, float asp) {
    const float c = 1.f / std::tan(fov * 3.14159265358979f / 360.f);
    return {c / asp, c};
}
void poner_persp(GxTrad* tr, uint32_t i, float fov, float asp, uint32_t vertices, float ancho = 640.f, float alto = 480.f) {
    const Proy p = proy_de(fov, asp);
    GxTradPersp& e = tr->es.persp[i];
    e.proy[0] = bits(p.p0), e.proy[1] = bits(0), e.proy[2] = bits(p.p2), e.proy[3] = bits(0), e.proy[4] = bits(-3e-6f), e.proy[5] = bits(-0.1f);
    e.vp[0] = bits(ancho / 2), e.vp[1] = bits(-alto / 2), e.vp[2] = bits(16777215.f);
    e.vp[3] = bits(ancho / 2 + 342), e.vp[4] = bits(alto / 2 + 342), e.vp[5] = bits(16777215.f);
    e.dibujos = 1, e.vertices = vertices;
    if (tr->es.n_persp < i + 1) tr->es.n_persp = i + 1;
}
/* la cuenta, aparte: punto de mundo con la cámara en (cx, 10, 40) mirando a −z */
void esperado(float cx, float fov, float asp, const float p[3], float* px, float* py, float* w) {
    const Proy q = proy_de(fov, asp);
    const float vx = p[0] - cx, vy = p[1] - 10, vw = 40 - p[2];
    *px = 320 + 320 * q.p0 * vx / vw, *py = 240 - 240 * q.p2 * vy / vw, *w = vw;
}

/* ---- ImGui ---- */
struct Caja {
    float x0 = 1e9f, y0 = 1e9f, x1 = -1e9f, y1 = -1e9f;
    int n = 0;
};
/* caja de los vértices de un color (RGB) con alfa a (±1; -1 = cualquiera > 0) de lo dibujado en el frame */
Caja caja_de(ImU32 rgb, int a) {
    Caja c;
    const ImDrawData* dd = ImGui::GetDrawData();
    for (int n = 0; n < dd->CmdListsCount; n++) {
        const ImDrawList* dl = dd->CmdLists[n];
        for (const ImDrawVert& v : dl->VtxBuffer) {
            const int va = (int)(v.col >> IM_COL32_A_SHIFT);
            if ((v.col & 0x00FFFFFFu) != (rgb & 0x00FFFFFFu) || va == 0 || (a >= 0 && std::abs(va - a) > 1)) continue;
            c.x0 = std::min(c.x0, v.pos.x), c.x1 = std::max(c.x1, v.pos.x), c.y0 = std::min(c.y0, v.pos.y), c.y1 = std::max(c.y1, v.pos.y);
            c.n++;
        }
    }
    return c;
}
int vertices() {
    const ImDrawData* dd = ImGui::GetDrawData();
    int t = 0;
    for (int n = 0; n < dd->CmdListsCount; n++) t += dd->CmdLists[n]->VtxBuffer.Size;
    return t;
}
bool recortes_en(const SobreMarco& m) {
    const ImDrawData* dd = ImGui::GetDrawData();
    for (int n = 0; n < dd->CmdListsCount; n++)
        for (const ImDrawCmd& c : dd->CmdLists[n]->CmdBuffer) {
            if (c.ElemCount == 0) continue;
            if (c.ClipRect.x < m.img_x - 0.01f || c.ClipRect.y < m.img_y - 0.01f || c.ClipRect.z > m.img_x + m.img_w + 0.01f ||
                c.ClipRect.w > m.img_y + m.img_h + 0.01f)
                return false;
        }
    return true;
}
void frame(const SobreMarco& m) {
    ImGuiIO& io = ImGui::GetIO();
    io.DisplaySize = ImVec2(m.win_w, m.win_h);
    io.DeltaTime = 1.f / 60.f;
    ImGui::NewFrame();
    vs_dibujar(&m);
    ImGui::Render();
}
ImU32 rgb_sdl(SDL_Color c) { return IM_COL32(c.r, c.g, c.b, 255); }
} // namespace

int main(int argc, char** argv) {
    const std::string dir = argc > 1 ? argv[1] : ".";
    mkdir(dir.c_str(), 0755);
    ram = (uint8_t*)std::calloc(MEM, 1);
    if (!ram) return 2;
    vista_mem.base = ram, vista_mem.size = MEM;
    static GxTrad tr; /* solo se usan persp y n_persp */
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO();
    io.IniFilename = nullptr, io.LogFilename = nullptr;
    unsigned char* atlas;
    int aw, ah;
    io.Fonts->GetTexDataAsRGBA32(&atlas, &aw, &ah);
    io.Fonts->SetTexID((ImTextureID)1);
    io.BackendFlags |= ImGuiBackendFlags_RendererHasVtxOffset;
    const SobreMarco m{1280, 720, 160, 0, 960, 720, 1.5f, 0, 0, 6, 0, 0}; /* RKO (13/11/26 20:53) — T7.24a (A): + hud_estirado y frame_menu (sobre.h) */
    const VsCamara* cam = nullptr;
    float px, py;
    const float origen[3] = {0, 10, 0};

    COMPRUEBA(vs_activo(VISOR_CAPA_CAJAS) == 1 && vs_activo(VISOR_CAPA_PANEL | VISOR_CAPA_HISTORIAL) == 0 && vs_activo(VISOR_CAPA_TODAS) == 1,
              "vs_activo");

    /* 1. sin cámara en la RAM */
    un_luchador(&que_leer, 0, 0, -10, 2);
    vs_cierre(&tr, &vista_mem), contador++;
    vs_cierre(&tr, &vista_mem), contador++;
    vs_instantanea(&cam);
    COMPRUEBA(!cam->valida && vs_proyectar(origen, &px, &py) == 0, "sin CObj no hay cámara");
    frame(m);
    COMPRUEBA(vertices() == 0, "sin cámara no se pinta nada (%d vértices)", vertices());

    /* 2. la instantánea de cada imagen. Cierre A: luchador en −10 y cámara en x = 0; cierre B: luchador en +10 y cámara en x = 5. */
    montar_camara();
    poner_persp(&tr, 0, 25.f, 1.0f, 90000, 256, 256); /* otra perspectiva (la sombra), con MÁS vértices */
    poner_persp(&tr, 1, FOV, ASP, 5000);              /* la del CObj */
    un_luchador(&que_leer, 0, 0, -10, 2);
    poner_vista(0);
    vs_cierre(&tr, &vista_mem), contador++; /* cierre A: lo leído queda pendiente */
    const VisorFrame* f = vs_instantanea(&cam);
    COMPRUEBA(f->n == 1 && !cam->valida, "en el cierre A todavía se ve lo de antes, sin cámara (n = %d, válida = %d)", f->n, cam->valida);
    un_luchador(&que_leer, 0, 0, 10, 2);
    poner_vista(5);
    vs_cierre(&tr, &vista_mem), contador++; /* cierre B: se ve lo del cierre A */
    f = vs_instantanea(&cam);
    COMPRUEBA(f->n == 1 && f->l[0].x == -10.f && f->frame == contador - 2u, "en el cierre B se ve la geometría del A (x = %g, frame %u)",
              f->l[0].x, f->frame);
    COMPRUEBA(cam->valida && cam->vista[3] == 0.f && cam->cobj == COBJ, "y la vista del cierre A (tx = %g)", cam->vista[3]);
    /* 3. la proyección que casa con el CObj, no la de más vértices */
    COMPRUEBA(cam->origen == 1 && std::fabs(cam->proy[2] - proy_de(FOV, ASP).p2) < 1e-6f && cam->vp[0] == 320.f, "origen %d, p2 %g, sx %g",
              cam->origen, cam->proy[2], cam->vp[0]);
    {
        const float pts[4][3] = {{0, 10, 0}, {-10, 0, 0}, {7.5f, 16.5f, -12}, {-3, 2, 30}};
        for (const auto& p : pts) {
            float ex, ey, ew;
            esperado(0, FOV, ASP, p, &ex, &ey, &ew);
            const int r = vs_proyectar(p, &px, &py);
            COMPRUEBA(r == 1 && std::fabs(px - ex) < 2e-3f && std::fabs(py - ey) < 2e-3f, "(%g, %g, %g) → (%g, %g), esperado (%g, %g)", p[0], p[1],
                      p[2], px, py, ex, ey);
        }
        const float detras[3] = {0, 10, 41};
        COMPRUEBA(vs_proyectar(detras, &px, &py) == 0, "un punto detrás de la cámara no se proyecta");
        vs_proyectar(origen, &px, &py);
        COMPRUEBA(std::fabs(px - 320) < 1e-3f && std::fabs(py - 240) < 1e-3f, "el objetivo cae en el centro (%g, %g)", px, py);
    }
    /* 5a. el dibujo de esa imagen: la esfera de radio 2 en (−10, 10, 0) con el color de P1, recortado a la imagen */
    {
        frame(m);
        const Proy q = proy_de(FOV, ASP);
        float ex, ey, ew;
        const float c[3] = {-10, 10, 0};
        esperado(0, FOV, ASP, c, &ex, &ey, &ew);
        const float cx = m.img_x + ex * 1.5f, cy = m.img_y + ey * 1.5f, rx = 2 * q.p0 * 320 / ew * 1.5f, ry = 2 * q.p2 * 240 / ew * 1.5f;
        const Caja b = caja_de(rgb_sdl(visor2d_color_jugador(0)), -1);
        const float tol = 3.5f; /* el trazo (1,6 px × ui) y su antialiasing */
        COMPRUEBA(b.n > 20 && std::fabs(b.x0 - (cx - rx)) < tol && std::fabs(b.x1 - (cx + rx)) < tol && std::fabs(b.y0 - (cy - ry)) < tol &&
                      std::fabs(b.y1 - (cy + ry)) < tol,
                  "esfera en [%g, %g]×[%g, %g], esperada [%g, %g]×[%g, %g] (%d vértices)", b.x0, b.x1, b.y0, b.y1, cx - rx, cx + rx, cy - ry,
                  cy + ry, b.n);
        COMPRUEBA(rx / ry > 1.04f && rx / ry < 1.06f, "elipse: rx / ry = %g (640·p0 / 480·p2 = 1,05)", rx / ry);
        COMPRUEBA(recortes_en(m), "todo recortado al rectángulo de la imagen");
        COMPRUEBA(caja_de(rgb_sdl(visor2d_color_jugador(1)), -1).n == 0, "nada del color de P2");
    }
    /* el contador salta (la capa estuvo apagada): lo pendiente no vale para esta imagen */
    contador += 7;
    vs_cierre(&tr, &vista_mem), contador++;
    vs_instantanea(&cam);
    COMPRUEBA(!cam->valida, "tras un salto del contador no hay cámara");
    frame(m);
    COMPRUEBA(vertices() == 0, "ni se pinta nada (%d vértices)", vertices());
    /* una copia sin frame lógico nuevo (el contador no avanza): lo pendiente sí vale */
    vs_cierre(&tr, &vista_mem);
    vs_instantanea(&cam);
    COMPRUEBA(cam->valida, "con el contador quieto la pendiente vale");
    contador++;

    /* 3b. ninguna casa → la de más vértices (origen 2); el traductor no vio ninguna → la del CObj (origen 3) */
    poner_vista(0);
    vs_cierre(&tr, &vista_mem), contador++;
    tr.es.n_persp = 0;
    poner_persp(&tr, 0, 25.f, 1.0f, 300);
    poner_persp(&tr, 1, 33.f, 1.3f, 900);
    vs_cierre(&tr, &vista_mem), contador++;
    vs_instantanea(&cam);
    COMPRUEBA(cam->valida && cam->origen == 2 && std::fabs(cam->proy[2] - proy_de(33.f, 1.3f).p2) < 1e-6f, "origen %d, p2 %g", cam->origen,
              cam->proy[2]);
    tr.es.n_persp = 0;
    vs_cierre(&tr, &vista_mem), contador++;
    vs_instantanea(&cam);
    COMPRUEBA(cam->valida && cam->origen == 3 && std::fabs(cam->proy[0] - proy_de(FOV, ASP).p0) < 1e-6f && cam->vp[3] == 662.f &&
                  cam->vp[4] == 582.f && cam->vp[1] == -240.f,
              "origen %d, p0 %g, vp (%g, %g, %g)", cam->origen, cam->proy[0], cam->vp[3], cam->vp[4], cam->vp[1]);
    vs_proyectar(origen, &px, &py);
    COMPRUEBA(std::fabs(px - 320) < 1e-3f && std::fabs(py - 240) < 1e-3f, "con la del CObj, el objetivo en el centro (%g, %g)", px, py);
    poner_persp(&tr, 0, FOV, ASP, 5000);

    /* 4. CObj sucio al cerrar: basura en la matriz y ojo en (30, 10, 0) mirando al origen a su altura → mira a −x. Con roll 0, la
     * vista es derecha = (0, 0, −1), arriba = (0, 1, 0), fondo = (1, 0, 0); traslación (0, −10, −30). */
    for (int i = 0; i < 12; i++) wf(COBJ + 0x54 + 4 * i, 123.f + (float)i);
    wf(WOJO + 0xC, 30), wf(WOJO + 0x10, 10), wf(WOJO + 0x14, 0);
    w32(WOJO + 8, 2);
    vs_cierre(&tr, &vista_mem), contador++;
    vs_cierre(&tr, &vista_mem), contador++;
    vs_instantanea(&cam);
    {
        const float E[12] = {0, 0, -1, 0, 0, 1, 0, -10, 1, 0, 0, -30};
        float d = 0;
        for (int i = 0; i < 12; i++) d = std::max(d, std::fabs(cam->vista[i] - E[i]));
        COMPRUEBA(cam->valida && d < 1e-5f, "vista rehecha de ojo/objetivo: error %g (m[0..3] = %g %g %g %g)", d, cam->vista[0], cam->vista[1],
                  cam->vista[2], cam->vista[3]);
        /* con roll de +90° (π/2), el up gira −90° alrededor de la mirada (−x): (0, 1, 0) → (0, 0, 1)… el signo, el de PSMTXRotAxisRad */
        wf(COBJ + 0x2C, 1.5707963f);
        vs_cierre(&tr, &vista_mem), contador++;
        vs_cierre(&tr, &vista_mem), contador++;
        vs_instantanea(&cam);
        /* giro de −π/2 alrededor de d = (−1, 0, 0) de p = (0, 1, 0): p·cos + (d × p)·sin = (d × p)·(−1) = −(0, 0, −1) = (0, 0, 1) */
        const float up[3] = {cam->vista[4], cam->vista[5], cam->vista[6]};
        COMPRUEBA(std::fabs(up[0]) < 1e-5f && std::fabs(up[1]) < 1e-5f && std::fabs(up[2] - 1.f) < 1e-5f, "up con roll π/2: (%g, %g, %g)", up[0],
                  up[1], up[2]);
        /* vista fija (bit 1 de los flags): la matriz tal cual aunque esté sucia */
        w32(COBJ + 8, 2);
        vs_cierre(&tr, &vista_mem), contador++;
        vs_cierre(&tr, &vista_mem), contador++;
        vs_instantanea(&cam);
        COMPRUEBA(cam->vista[0] == 123.f && cam->vista[11] == 134.f, "vista fija: la matriz del CObj tal cual (%g)", cam->vista[0]);
    }
    /* de vuelta a la cámara limpia en (0, 10, 40) */
    w32(COBJ + 8, 0), w32(WOJO + 8, 0), wf(COBJ + 0x2C, 0);
    wf(WOJO + 0xC, 0), wf(WOJO + 0x10, 10), wf(WOJO + 0x14, 40);
    poner_vista(0);

    /* 5b. dos luchadores: P1 con una caja que golpea (roja) y una de distancia; P2 con una caja ocupada (naranja), una esfera
     * apagada (gris, de la RAM) y una esfera detrás de la cámara (no se pinta) */
    std::memset(&que_leer, 0, sizeof que_leer);
    un_luchador(&que_leer, 0, 0, -8, 2);
    un_luchador(&que_leer, 1, 1, 8, 2);
    {
        VisorLuchador& a = que_leer.l[0];
        a.g_activo = 1, a.g_aturd = 20, a.cajas_nodo = 1, a.n_cajas = 2;
        a.cajas[0].radio = 1.5f, a.cajas[0].p0[0] = -6, a.cajas[0].p0[1] = 12, a.cajas[0].p1[0] = -2, a.cajas[0].p1[1] = 12;
        a.cajas[1].radio = -3.f, a.cajas[1].p0[0] = -8, a.cajas[1].p0[1] = 4, a.cajas[1].p1[0] = -8, a.cajas[1].p1[1] = 4;
        VisorLuchador& b = que_leer.l[1];
        b.g_activo = 1, b.g_aturd = 0, b.cajas_nodo = 1, b.n_cajas = 1;
        b.cajas[0].radio = 1.f, b.cajas[0].p0[0] = 6, b.cajas[0].p0[1] = 6, b.cajas[0].p1[0] = 5, b.cajas[0].p1[1] = 6;
        b.n_esferas = 2;
        b.esferas[1].radio = 2, b.esferas[1].c0[0] = 8, b.esferas[1].c0[1] = 10, b.esferas[1].c0[2] = 45; /* detrás de la cámara */
        /* la esfera apagada de P2: nodo c+0x16C con una entrada de flags 0x5 (esfera, bit 0) en (8, 16, 0), radio 1,2, sin matriz */
        const uint32_t chr = b.chr;
        w32(chr + 0x16C, NODO), w32(NODO + 0x34, 2), w32(NODO + 0x3C, TAB_ESF);
        w32(TAB_ESF, 0x4), wf(TAB_ESF + 0x2C, 9.f);                      /* activa: no es de las apagadas */
        w32(TAB_ESF + 0x40, 0x5), wf(TAB_ESF + 0x40 + 0x2C, 1.2f);
        wf(TAB_ESF + 0x40 + 0x20, 8), wf(TAB_ESF + 0x40 + 0x24, 16), wf(TAB_ESF + 0x40 + 0x28, 0);
    }
    vs_cierre(&tr, &vista_mem), contador++;
    vs_cierre(&tr, &vista_mem), contador++;
    f = vs_instantanea(&cam);
    COMPRUEBA(cam->valida && f->n == 2, "dos luchadores (n = %d)", f->n);
    frame(m);
    {
        const Proy q = proy_de(FOV, ASP);
        auto en_imgui = [&](float x, float y, float* X, float* Y) {
            const float p[3] = {x, y, 0};
            float ex, ey, ew;
            esperado(0, FOV, ASP, p, &ex, &ey, &ew);
            *X = m.img_x + ex * 1.5f, *Y = m.img_y + ey * 1.5f;
        };
        const float k = q.p2 * 240 / 40 * 1.5f; /* px de ImGui por unidad de mundo en vertical a distancia 40 */
        const float kx = q.p0 * 320 / 40 * 1.5f;
        const float tol = 3.5f;
        float X0, Y0, X1, Y1;
        /* la caja roja: cápsula de (−6, 12) a (−2, 12) con radio 1,5 */
        const Caja r = caja_de(rgb_sdl(visor2d_color_caja(1)), -1);
        en_imgui(-6, 12, &X0, &Y0), en_imgui(-2, 12, &X1, &Y1);
        COMPRUEBA(r.n > 20 && std::fabs(r.x0 - (X0 - 1.5f * kx)) < tol && std::fabs(r.x1 - (X1 + 1.5f * kx)) < tol &&
                      std::fabs(r.y0 - (Y0 - 1.5f * k)) < tol && std::fabs(r.y1 - (Y0 + 1.5f * k)) < tol,
                  "caja que golpea en [%g, %g]×[%g, %g], esperada [%g, %g]×[%g, %g]", r.x0, r.x1, r.y0, r.y1, X0 - 1.5f * kx, X1 + 1.5f * kx,
                  Y0 - 1.5f * k, Y0 + 1.5f * k);
        /* naranja: la ocupada de P2 (cápsula de (6, 6) a (5, 6), radio 1) y la de distancia de P1 (radio 3 en (−8, 4)), sin relleno */
        const Caja o = caja_de(rgb_sdl(visor2d_color_caja(0)), -1);
        en_imgui(-8, 4, &X0, &Y0), en_imgui(6, 6, &X1, &Y1);
        COMPRUEBA(o.n > 40 && std::fabs(o.x0 - (X0 - 3 * kx)) < tol && std::fabs(o.x1 - (X1 + 1 * kx)) < tol && std::fabs(o.y1 - (Y0 + 3 * k)) < tol,
                  "cajas naranjas en [%g, %g]×[%g, %g]", o.x0, o.x1, o.y0, o.y1);
        /* gris: la esfera apagada de P2 en (8, 16), radio 1,2 */
        const Caja gr = caja_de(IM_COL32(140, 140, 148, 255), -1);
        en_imgui(8, 16, &X0, &Y0);
        COMPRUEBA(gr.n > 20 && std::fabs(gr.x0 - (X0 - 1.2f * kx)) < tol && std::fabs(gr.x1 - (X0 + 1.2f * kx)) < tol &&
                      std::fabs(gr.y0 - (Y0 - 1.2f * k)) < tol && std::fabs(gr.y1 - (Y0 + 1.2f * k)) < tol,
                  "esfera apagada en [%g, %g]×[%g, %g], esperada centro (%g, %g) radio %g (%d vértices)", gr.x0, gr.x1, gr.y0, gr.y1, X0, Y0,
                  1.2f * k, gr.n);
        /* P2: solo su esfera de delante (la de z = 45 queda detrás de la cámara) */
        const Caja p2 = caja_de(rgb_sdl(visor2d_color_jugador(1)), -1);
        en_imgui(8, 10, &X0, &Y0);
        COMPRUEBA(p2.n > 20 && std::fabs(p2.x0 - (X0 - 2 * kx)) < tol && std::fabs(p2.x1 - (X0 + 2 * kx)) < tol && std::fabs(p2.y0 - (Y0 - 2 * k)) < tol &&
                      std::fabs(p2.y1 - (Y0 + 2 * k)) < tol,
                  "esfera de P2 en [%g, %g]×[%g, %g]", p2.x0, p2.x1, p2.y0, p2.y1);
        COMPRUEBA(recortes_en(m), "todo recortado al rectángulo de la imagen");
        /* 6. la muestra */
        const std::string png = dir + "/muestra.png";
        COMPRUEBA(ss_componer(&m, nullptr, png.c_str()) == 0, "ss_componer → %s", png.c_str());
        std::printf("muestra: %s (%d vértices)\n", png.c_str(), vertices());
    }
    /* un luchador delante de la cámara pero fuera de la imagen (muy a la izquierda): ni un vértice */
    {
        VisorFrame guardado = que_leer;
        std::memset(&que_leer, 0, sizeof que_leer);
        un_luchador(&que_leer, 0, 0, -200, 2);
        vs_cierre(&tr, &vista_mem), contador++;
        vs_cierre(&tr, &vista_mem), contador++;
        vs_instantanea(&cam);
        frame(m);
        COMPRUEBA(cam->valida && vertices() == 0, "fuera de la imagen no se pinta (%d vértices)", vertices());
        que_leer = guardado;
        vs_cierre(&tr, &vista_mem), contador++;
        vs_cierre(&tr, &vista_mem), contador++;
        frame(m);
    }
    /* un luchador cuyo modelo el juego no dibuja (aparcado): no se pinta; si además tiene una caja de golpe (ataca sin verse), sí */
    {
        VisorFrame guardado = que_leer;
        std::memset(&que_leer, 0, sizeof que_leer);
        un_luchador(&que_leer, 0, 0, -8, 2);
        un_luchador(&que_leer, 1, 11, 8, 2);
        w32(que_leer.l[1].chr + 0x800, MODELO_OCULTO);
        w32(que_leer.l[1].chr + 0x16C, 0); /* sin esferas apagadas en la RAM */
        vs_cierre(&tr, &vista_mem), contador++;
        vs_cierre(&tr, &vista_mem), contador++;
        frame(m);
        COMPRUEBA(caja_de(rgb_sdl(visor2d_color_jugador(0)), -1).n > 20 && caja_de(rgb_sdl(visor2d_color_jugador(11)), -1).n == 0,
                  "el luchador de modelo oculto no se pinta (%d vértices suyos)", caja_de(rgb_sdl(visor2d_color_jugador(11)), -1).n);
        VisorLuchador& b = que_leer.l[1];
        b.cajas_nodo = 1, b.n_cajas = 1, b.cajas[0].radio = 1.f, b.cajas[0].p0[0] = 6, b.cajas[0].p0[1] = 6, b.cajas[0].p1[0] = 5, b.cajas[0].p1[1] = 6;
        vs_cierre(&tr, &vista_mem), contador++;
        vs_cierre(&tr, &vista_mem), contador++;
        frame(m);
        COMPRUEBA(caja_de(rgb_sdl(visor2d_color_jugador(11)), -1).n > 20 && caja_de(rgb_sdl(visor2d_color_caja(0)), -1).n > 20,
                  "el de modelo oculto que ataca sí se pinta");
        /* sin modelo (c+0x110 = 0): tampoco */
        b.n_cajas = 0;
        w32(b.chr + 0x110, 0);
        vs_cierre(&tr, &vista_mem), contador++;
        vs_cierre(&tr, &vista_mem), contador++;
        frame(m);
        COMPRUEBA(caja_de(rgb_sdl(visor2d_color_jugador(11)), -1).n == 0, "sin modelo no se pinta");
        que_leer = guardado;
        for (int i = 0; i < 2; i++) w32(que_leer.l[i].chr + 0x110, que_leer.l[i].chr + 0x800), w32(que_leer.l[i].chr + 0x800, MODELO_VISIBLE);
        w32(que_leer.l[1].chr + 0x16C, NODO);
        vs_cierre(&tr, &vista_mem), contador++;
        vs_cierre(&tr, &vista_mem), contador++;
        frame(m);
    }
    /* con la pausa se pinta lo mismo (misma instantánea) */
    {
        const int antes = vertices();
        SobreMarco mp = m;
        mp.pausado = 1;
        frame(mp);
        COMPRUEBA(vertices() == antes && antes > 0, "con m->pausado, los mismos dibujos (%d frente a %d vértices)", vertices(), antes);
    }

    /* 8. el menú de pausa del juego (SlibPause: +0x2 paso, +0x6 cuenta). Lo leído al cerrar la copia k va con la imagen k + 2. */
    {
        EntrenoOpciones* eo = eo_mutables();
        const ImU32 c1 = rgb_sdl(visor2d_color_jugador(0));
        auto pausa = [](int16_t paso, int16_t cuenta) { w16(0x80222FB2u, (uint16_t)paso), w16(0x80222FB6u, (uint16_t)cuenta); };
        vs_cierre(&tr, &vista_mem), contador++;
        vs_cierre(&tr, &vista_mem), contador++;
        frame(m);
        const int antes = vertices();
        COMPRUEBA(antes > 0 && vs_menu_juego() == 0, "sin menú se pinta (%d vértices)", antes);
        pausa(0xF, 0);
        vs_cierre(&tr, &vista_mem), contador++; /* el START que lo abre (copia k): esta imagen no lo tiene */
        frame(m);
        COMPRUEBA(vertices() == antes && vs_menu_juego() == 0, "en la imagen k no hay menú (%d vértices)", vertices());
        vs_cierre(&tr, &vista_mem); /* k + 1 (el juego en su pausa: el contador no avanza): tampoco */
        frame(m);
        COMPRUEBA(vertices() == antes && vs_menu_juego() == 0, "en la imagen k + 1 tampoco (%d vértices)", vertices());
        vs_cierre(&tr, &vista_mem); /* k + 2: el menú */
        frame(m);
        COMPRUEBA(vertices() == 0 && vs_menu_juego() == 1, "en la k + 2, con el menú del juego abierto, no se pinta nada (%d vértices)", vertices());
        eo->ocultar_con_menus = 0;
        frame(m);
        COMPRUEBA(vertices() == antes, "con ocultar_con_menus = 0 sí (%d vértices)", vertices());
        eo->ocultar_con_menus = 1;
        SobreMarco mp = m;
        mp.pausado = 1;
        frame(mp);
        COMPRUEBA(vertices() == 0, "en la pausa del port sobre esa imagen, tampoco (%d vértices)", vertices());
        pausa(-10, 0); /* cerrándose: el juego sigue parado, pero el menú ya no se ve (dos imágenes después) */
        vs_cierre(&tr, &vista_mem);
        frame(m);
        COMPRUEBA(vertices() == 0, "la imagen del cierre (paso −10) todavía lleva el menú (%d vértices)", vertices());
        vs_cierre(&tr, &vista_mem);
        frame(m);
        COMPRUEBA(vertices() == 0, "y la siguiente también (%d vértices)", vertices());
        vs_cierre(&tr, &vista_mem);
        frame(m);
        COMPRUEBA(vertices() == antes && vs_menu_juego() == 0, "a la segunda tras el cierre, sin menú (%d vértices)", vertices());
        pausa(8, 3); /* el parón de un golpe (SLIB_SetPause): no es un menú */
        for (int i = 0; i < 3; i++) vs_cierre(&tr, &vista_mem), contador++;
        frame(m);
        COMPRUEBA(vertices() == antes && vs_menu_juego() == 0 && caja_de(c1, -1).n > 20, "con el parón de un golpe sí se pinta (%d vértices)", vertices());
        /* con la capa de cajas apagada, vs_menu_cierre sigue el menú igual */
        pausa(0xF, 0);
        vs_menu_cierre(&vista_mem), vs_menu_cierre(&vista_mem);
        COMPRUEBA(vs_menu_juego() == 0, "vs_menu_cierre: aún no");
        vs_menu_cierre(&vista_mem);
        COMPRUEBA(vs_menu_juego() == 1, "vs_menu_cierre: menú a la segunda");
        pausa(0, 0);
        for (int i = 0; i < 3; i++) vs_cierre(&tr, &vista_mem), contador++;
        COMPRUEBA(vs_menu_juego() == 0, "sin menú otra vez");
    }

    /* 9. el rastro: P1 hace un ataque (acción 160, ataque desde su primera fila) con 3 frames de arranque, 3 activos con la caja que
     * avanza de x = −6 a x = −2 (con un parón en el segundo: misma acción, fa y temporizadores) y 3 de recuperación; luego anda
     * (acción 2, no es ataque) y luego otro ataque (161) */
    {
        EntrenoOpciones* eo = eo_mutables();
        const ImU32 roja = rgb_sdl(visor2d_color_caja(1));
        std::memset(&que_leer, 0, sizeof que_leer);
        un_luchador(&que_leer, 0, 0, -8, 2);
        un_luchador(&que_leer, 1, 1, 8, 2);
        w32(que_leer.l[1].chr + 0x16C, 0);
        VisorLuchador& a = que_leer.l[0];
        auto paso = [&](int32_t curso, int32_t fa, uint32_t f128, int activo, float x) {
            a.curso = curso, a.fa = fa, a.vel = 256, a.f128 = f128, a.g_espera = a.g_dur = -1;
            a.g_activo = activo ? 1 : 0, a.g_aturd = 20, a.cajas_nodo = 1, a.n_cajas = activo ? 1 : 0;
            a.cajas[0].radio = 1.5f, a.cajas[0].p0[0] = x - 2, a.cajas[0].p0[1] = 12, a.cajas[0].p1[0] = x, a.cajas[0].p1[1] = 12;
            vs_cierre(&tr, &vista_mem), contador++;
        };
        contador += 5; /* un salto: fuera el rastro de los golpes de antes (los de 5b) */
        paso(1, 256, 1, 0, 0);
        paso(1, 512, 1, 0, 0);
        COMPRUEBA(vs_rastro(0, nullptr) == 0, "sin ataques no hay rastro");
        int fa = 256;
        for (int i = 0; i < 3; i++) paso(160, fa, 0x80000001u, 0, 0), fa += 256;   /* arranque */
        paso(160, fa, 0x80000001u, 1, -6), fa += 256;                            /* activo 1 */
        paso(160, fa, 0x80000001u, 1, -4);                                       /* activo 2 */
        paso(160, fa, 0x80000001u, 1, -4), fa += 256;                            /* parón: el mismo */
        paso(160, fa, 0x80000001u, 1, -2), fa += 256;                            /* activo 3 */
        vs_cierre(&tr, &vista_mem), contador++; /* el activo 3 pasa a ser la imagen */
        uint32_t fn = 0;
        COMPRUEBA(vs_rastro(0, &fn) == 3 && fn == contador - 2u, "tres frames activos en el rastro (%d, el más nuevo del frame %u)", vs_rastro(0, nullptr),
                  fn);
        frame(m);
        const Caja viva = caja_de(roja, -1);
        eo->rastro = 1, eo->rastro_frames = 10;
        frame(m);
        const Caja con = caja_de(roja, -1);
        COMPRUEBA(viva.n > 20 && con.n > viva.n && con.x0 < viva.x0 - 20.f, "en el frame activo 3, el rastro añade los dos anteriores a la izquierda (%g frente a %g)",
                  con.x0, viva.x0);
        for (int i = 0; i < 3; i++) paso(160, fa, 0x80000001u, 0, 0), fa += 256; /* recuperación */
        frame(m);
        const Caja rec = caja_de(roja, -1);
        COMPRUEBA(vs_rastro(0, nullptr) == 3 && rec.n > 20 && std::fabs(rec.x0 - con.x0) < 0.5f && std::fabs(rec.x1 - viva.x1) < 0.5f,
                  "en la recuperación se ven los tres (x %g-%g; vivo hasta %g)", rec.x0, rec.x1, viva.x1);
        eo->rastro_frames = 1;
        frame(m);
        const Caja uno = caja_de(roja, -1);
        COMPRUEBA(uno.n > 0 && uno.x0 > con.x0 + 20.f && std::fabs(uno.x1 - viva.x1) < 0.5f, "rastro_frames = 1: solo el más nuevo (x %g-%g)", uno.x0, uno.x1);
        eo->rastro_frames = 10;
        eo->rastro = 0;
        frame(m);
        COMPRUEBA(caja_de(roja, -1).n == 0, "con rastro = 0 no se pinta (%d vértices rojos)", caja_de(roja, -1).n);
        eo->rastro = 1;
        paso(2, 256, 1, 0, 0); /* anda: no es un ataque */
        paso(2, 512, 1, 0, 0);
        vs_cierre(&tr, &vista_mem), contador++;
        COMPRUEBA(vs_rastro(0, nullptr) == 3, "al andar el rastro se queda (%d)", vs_rastro(0, nullptr));
        paso(161, 256, 0x80000001u, 0, 0); /* otro ataque */
        vs_cierre(&tr, &vista_mem), contador++;
        COMPRUEBA(vs_rastro(0, nullptr) == 0, "al empezar otro ataque el rastro se borra (%d)", vs_rastro(0, nullptr));
        frame(m);
        COMPRUEBA(caja_de(roja, -1).n == 0, "y ya no se pinta");
        /* el mismo ataque otra vez (fa vuelve atrás) también es otro */
        paso(161, 512, 0x80000001u, 1, 0), paso(161, 768, 0x80000001u, 1, 1);
        paso(161, 256, 0x80000001u, 0, 0);
        vs_cierre(&tr, &vista_mem), contador++;
        COMPRUEBA(vs_rastro(0, nullptr) == 0, "al repetir el ataque (fa vuelve atrás) se borra (%d)", vs_rastro(0, nullptr));
        /* un salto del contador (la capa estuvo apagada): fuera */
        paso(161, 512, 0x80000001u, 1, 0), paso(161, 768, 0x80000001u, 1, 1);
        vs_cierre(&tr, &vista_mem), contador++;
        COMPRUEBA(vs_rastro(0, nullptr) == 2, "dos activos (%d)", vs_rastro(0, nullptr));
        contador += 5;
        vs_cierre(&tr, &vista_mem), contador++;
        COMPRUEBA(vs_rastro(0, nullptr) == 0, "tras un salto del contador no queda rastro (%d)", vs_rastro(0, nullptr));
        eo->rastro = 0;
        /* una muestra con el rastro, para mirarla */
        std::memset(&que_leer, 0, sizeof que_leer);
        un_luchador(&que_leer, 0, 0, -8, 2);
        un_luchador(&que_leer, 1, 1, 8, 2);
        fa = 256;
        for (int i = 0; i < 6; i++) paso(170, fa, 0x80000001u, 1, -7.f + 1.6f * (float)i), fa += 256;
        paso(170, fa, 0x80000001u, 0, 0);
        vs_cierre(&tr, &vista_mem), contador++;
        eo->rastro = 1;
        frame(m);
        const std::string png = dir + "/rastro.png";
        COMPRUEBA(ss_componer(&m, nullptr, png.c_str()) == 0, "ss_componer → %s", png.c_str());
        eo->rastro = 0;
    }

    /* 10. las opciones de dibujo (sobre la imagen del 5b: P1 con una caja roja, P2 con una esfera apagada) */
    {
        EntrenoOpciones* eo = eo_mutables();
        EntrenoOpciones por_defecto;
        eo_por_defecto(&por_defecto);
        std::memset(&que_leer, 0, sizeof que_leer);
        un_luchador(&que_leer, 0, 0, -8, 2);
        un_luchador(&que_leer, 1, 1, 8, 2);
        VisorLuchador& a = que_leer.l[0];
        a.g_activo = 1, a.g_aturd = 20, a.cajas_nodo = 1, a.n_cajas = 1;
        a.cajas[0].radio = 1.5f, a.cajas[0].p0[0] = -6, a.cajas[0].p0[1] = 12, a.cajas[0].p1[0] = -2, a.cajas[0].p1[1] = 12;
        w32(que_leer.l[1].chr + 0x16C, NODO);
        vs_cierre(&tr, &vista_mem), contador++;
        vs_cierre(&tr, &vista_mem), contador++;
        frame(m);
        const ImU32 c1 = rgb_sdl(visor2d_color_jugador(0)), gris = IM_COL32(140, 140, 148, 255);
        const Caja e1 = caja_de(c1, -1), r1 = caja_de(rgb_sdl(visor2d_color_caja(1)), -1);
        COMPRUEBA(e1.n > 20 && r1.n > 20 && caja_de(gris, -1).n > 20 && caja_de(c1, 28).n > 0, "con los valores por defecto, lo de T7.21a");
        eo->jugador[0] = EoColor{255, 0, 255, 255};
        eo->caja_golpea = EoColor{0, 255, 255, 105};
        frame(m);
        COMPRUEBA(caja_de(IM_COL32(255, 0, 255, 255), -1).n == e1.n && caja_de(c1, -1).n == 0, "el color de P1 de las opciones");
        COMPRUEBA(caja_de(IM_COL32(0, 255, 255, 255), 105).n > 0 && caja_de(rgb_sdl(visor2d_color_caja(1)), -1).n == 0, "el de la caja que golpea");
        *eo = por_defecto;
        eo->relleno_esferas = 0.f;
        frame(m);
        COMPRUEBA(caja_de(c1, 28).n == 0 && caja_de(c1, 215).n > 20, "relleno 0: solo el trazo");
        *eo = por_defecto;
        eo->esferas_apagadas = 0;
        frame(m);
        COMPRUEBA(caja_de(gris, -1).n == 0, "esferas apagadas no: nada gris (%d)", caja_de(gris, -1).n);
        *eo = por_defecto;
        eo->grosor = 2.f;
        frame(m);
        const Caja e2 = caja_de(c1, 215);
        COMPRUEBA(e2.n > 20 && e2.x1 - e2.x0 > (e1.x1 - e1.x0) + 1.f, "grosor 2: trazo más ancho (%g frente a %g)", e2.x1 - e2.x0, e1.x1 - e1.x0);
        *eo = por_defecto;
    }

    /* RKO (13/11/26 19:13) — T7.23 (A): 11. los proyectiles. Apagados (por defecto): ni se leen ni cambia un vértice; encendidos: la cápsula de
     * golpe con «proyectil_golpea» si golpea y del color del dueño si no; la de choque (caja 1), solo el trazo del dueño. */
    {
        EntrenoOpciones* eo = eo_mutables();
        EntrenoOpciones por_defecto;
        eo_por_defecto(&por_defecto);
        *eo = por_defecto;
        std::memset(&que_leer, 0, sizeof que_leer);
        un_luchador(&que_leer, 0, 0, -8, 2);
        un_luchador(&que_leer, 1, 1, 8, 2);
        std::memset(&que_leer_x, 0, sizeof que_leer_x);
        que_leer_x.n_proy = 1;
        VisorProy& p = que_leer_x.proy[0];
        p.dueno = que_leer.l[0].chr, p.dueno_hueco = 0, p.golpea = 1, p.touch = 1, p.cajas_nodo = 1, p.n_cajas = 2;
        p.pos[0] = 0, p.pos[1] = 12;
        p.cajas[0].i = 0, p.cajas[0].capsula = 1, p.cajas[0].radio = 1.f, p.cajas[0].p0[0] = 0, p.cajas[0].p0[1] = 12;
        p.cajas[0].p1[0] = -3, p.cajas[0].p1[1] = 12;
        p.cajas[1].i = 1, p.cajas[1].choque = 1, p.cajas[1].radio = 3.f, p.cajas[1].p0[1] = p.cajas[1].p1[1] = 12;
        llamadas_extra = 0;
        vs_cierre(&tr, &vista_mem), contador++;
        vs_cierre(&tr, &vista_mem), contador++;
        frame(m);
        const int v_sin = vertices();
        const ImU32 rojo = IM_COL32(255, 64, 64, 255), c1 = rgb_sdl(visor2d_color_jugador(0));
        COMPRUEBA(llamadas_extra == 0 && caja_de(rojo, -1).n == 0, "proyectiles apagados: se leen (%d) o se pintan", llamadas_extra);
        eo->proyectiles = 1;
        vs_cierre(&tr, &vista_mem), contador++;
        vs_cierre(&tr, &vista_mem), contador++;
        frame(m);
        const Caja r = caja_de(rojo, 105);
        float ex, ey, ew;
        const float c[3] = {-1.5f, 12, 0};
        esperado(0, FOV, ASP, c, &ex, &ey, &ew);
        COMPRUEBA(llamadas_extra == 2 && r.n > 10 && std::fabs((r.x0 + r.x1) * 0.5f - (m.img_x + ex * 1.5f)) < 3.f,
                  "proyectil que golpea: %d lecturas, %d vértices rojos centrados en %g (esperado %g)", llamadas_extra, r.n, (r.x0 + r.x1) * 0.5f,
                  m.img_x + ex * 1.5f);
        COMPRUEBA(vertices() > v_sin, "encendidos no añaden nada (%d frente a %d)", vertices(), v_sin);
        p.golpea = 0;
        vs_cierre(&tr, &vista_mem), contador++;
        vs_cierre(&tr, &vista_mem), contador++;
        frame(m);
        COMPRUEBA(caja_de(rojo, -1).n == 0 && caja_de(c1, 60).n > 10, "proyectil que no golpea: del color del dueño (%d)", caja_de(c1, 60).n);
        eo->proyectil_golpea = EoColor{0, 255, 0, 200};
        p.golpea = 1;
        vs_cierre(&tr, &vista_mem), contador++;
        vs_cierre(&tr, &vista_mem), contador++;
        frame(m);
        COMPRUEBA(caja_de(IM_COL32(0, 255, 0, 255), 200).n > 10, "el color «proyectil_golpea» de las opciones");
        *eo = por_defecto;
        std::memset(&que_leer_x, 0, sizeof que_leer_x);
    }

    /* RKO (13/11/26 19:33) — T7.23 (B): 12. los agarres. Apagados (por defecto): ni se leen ni se pintan; encendidos: el sector de ±20° hacia
     * delante (+x con la orientación −0x4000), relleno con «agarre_conecta» si conectaría, con «agarre_rango» si no, y sin relleno (solo
     * el trazo tenue) si el luchador no puede agarrar; nada mientras agarra. */
    {
        EntrenoOpciones* eo = eo_mutables();
        EntrenoOpciones por_defecto;
        eo_por_defecto(&por_defecto);
        *eo = por_defecto;
        std::memset(&que_leer, 0, sizeof que_leer);
        un_luchador(&que_leer, 0, 0, -8, 2);
        un_luchador(&que_leer, 1, 1, 8, 2);
        std::memset(&que_leer_x, 0, sizeof que_leer_x);
        que_leer_x.n_agarre = 1;
        VisorAgarre& g = que_leer_x.agarre[0];
        g.hueco = 0, g.chr = que_leer.l[0].chr, g.rival_hueco = 1, g.orient = -0x4000, g.suelo = 0;
        g.centro[0] = -8, g.centro[1] = 5, g.n_entradas = 1, g.e[0].flags = 0x205680u, g.e[0].accion = 400, g.e[0].rango = 11.2f;
        g.elegida = 0, g.rango = g.rango_suelo = 11.2f, g.dist = 10.f, g.conecta = 1, g.motivo = VISOR_AG_CONECTA, g.en_rango = 1;
        g.rival_p6[0] = 2, g.rival_p3[0] = 2.5f;
        const ImU32 verde = IM_COL32(60, 255, 110, 255), ambar = IM_COL32(255, 200, 50, 255);
        llamadas_extra = 0;
        vs_cierre(&tr, &vista_mem), contador++;
        vs_cierre(&tr, &vista_mem), contador++;
        frame(m);
        COMPRUEBA(llamadas_extra == 0 && caja_de(verde, -1).n == 0 && caja_de(ambar, -1).n == 0, "agarres apagados: se leen (%d) o se pintan",
                  llamadas_extra);
        eo->agarres = 1;
        vs_cierre(&tr, &vista_mem), contador++;
        vs_cierre(&tr, &vista_mem), contador++;
        frame(m);
        const Caja v = caja_de(verde, 90);
        float ex, ey, ew;
        const float c0[3] = {-8, 0, 0};
        esperado(0, FOV, ASP, c0, &ex, &ey, &ew);
        const float xv = m.img_x + ex * 1.5f;
        COMPRUEBA(llamadas_extra == 2 && v.n >= 12 && v.x0 > xv - 2.f && v.x1 > xv + 20.f,
                  "a tiro: %d lecturas, %d vértices verdes de %g a %g (el luchador en %g)", llamadas_extra, v.n, v.x0, v.x1, xv);
        g.conecta = -1, g.motivo = VISOR_AG_LEJOS, g.dist = 12.f;
        vs_cierre(&tr, &vista_mem), contador++;
        vs_cierre(&tr, &vista_mem), contador++;
        frame(m);
        COMPRUEBA(caja_de(verde, 90).n == 0 && caja_de(ambar, 40).n >= 12, "lejos: ámbar (%d)", caja_de(ambar, 40).n);
        g.conecta = 0, g.motivo = VISOR_AG_NO_PUEDE;
        vs_cierre(&tr, &vista_mem), contador++;
        vs_cierre(&tr, &vista_mem), contador++;
        frame(m);
        COMPRUEBA(caja_de(ambar, 40).n == 0 && caja_de(ambar, 110).n > 0, "no puede: solo el trazo tenue (%d)", caja_de(ambar, 110).n);
        g.agarrando = 1;
        vs_cierre(&tr, &vista_mem), contador++;
        vs_cierre(&tr, &vista_mem), contador++;
        frame(m);
        COMPRUEBA(caja_de(ambar, -1).n == 0 && caja_de(verde, -1).n == 0, "agarrando: nada");
        *eo = por_defecto;
        std::memset(&que_leer_x, 0, sizeof que_leer_x);
    }

    /* 7. el coste de vs_cierre (sin la lectura del juego: aquí visor_leer es una copia) y de vs_dibujar con 2 y con 4 luchadores de 11
     * esferas y una caja cada uno, a los tamaños de un combate (imagen de 960×720) */
    for (int n : {2, 4}) {
        std::memset(&que_leer, 0, sizeof que_leer);
        for (int i = 0; i < n; i++) {
            un_luchador(&que_leer, i, i, -9.f + 6.f * (float)i, 2);
            VisorLuchador& l = que_leer.l[i];
            l.n_esferas = 11;
            for (int k = 0; k < 11; k++) {
                l.esferas[k].radio = 1.1f + 0.12f * (float)k;
                l.esferas[k].c0[0] = l.x + 0.8f * (float)(k % 3 - 1), l.esferas[k].c0[1] = 1.5f + 1.5f * (float)k, l.esferas[k].c0[2] = 0;
            }
            l.cajas_nodo = 1, l.n_cajas = 1, l.g_activo = 1, l.g_aturd = (i & 1) ? 20 : 0;
            l.cajas[0].radio = 2.5f, l.cajas[0].p0[0] = l.x + 2, l.cajas[0].p0[1] = 11, l.cajas[0].p1[0] = l.x + 4, l.cajas[0].p1[1] = 11.5f;
        }
        const int N = 3000;
        timespec t0, t1, t2;
        long long ns_c = 0, ns_d = 0;
        int vtx = 0;
        for (int k = 0; k < N; k++) {
            io.DisplaySize = ImVec2(m.win_w, m.win_h);
            io.DeltaTime = 1.f / 60.f;
            ImGui::NewFrame();
            clock_gettime(CLOCK_MONOTONIC, &t0);
            vs_cierre(&tr, &vista_mem), contador++;
            clock_gettime(CLOCK_MONOTONIC, &t1);
            vs_dibujar(&m);
            clock_gettime(CLOCK_MONOTONIC, &t2);
            ns_c += (t1.tv_sec - t0.tv_sec) * 1000000000LL + (t1.tv_nsec - t0.tv_nsec);
            ns_d += (t2.tv_sec - t1.tv_sec) * 1000000000LL + (t2.tv_nsec - t1.tv_nsec);
            ImGui::Render();
            vtx = vertices();
        }
        std::printf("coste con %d luchadores (%d esferas, %d cajas): vs_cierre %.2f us (con visor_leer de mentira), vs_dibujar %.2f us, %d vértices\n", n,
                    11 * n, n, (double)ns_c / 1e3 / N, (double)ns_d / 1e3 / N, vtx);
        COMPRUEBA(vtx > 0, "el banco pinta");
    }

    ImGui::DestroyContext();
    std::free(ram);
    if (fallos) {
        std::fprintf(stderr, "test_visor_sobre: %d fallos\n", fallos);
        return 1;
    }
    std::printf("test_visor_sobre: bien\n");
    return 0;
}
