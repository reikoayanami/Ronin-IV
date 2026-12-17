/* RKO (11/11/26 19:53) — T7.21a (B): la capa de interfaz de la ventana del juego (sobre.h, interfaz.h): lo que se pinta SOBRE la imagen con el ImGui
 * de aurora. Aquí: las opciones del entorno, el marco de cada frame (dónde cae la imagen dentro de la ventana, con el mismo
 * cálculo que aurora al presentar), quién dibuja y cuándo (las cajas de A, los paneles de C, las tarjetas y el rótulo de pausa de
 * aquí), el frame lógico (visor_leer → vp_logico), los atajos de las capas, la pausa con imagen (con ventana_aurora.cpp:
 * va_pausa) y las composiciones _sobre.png de las pruebas. ADR 006 puntos 16 y 20; docs/f7/mando.md §4.4 y §4.5.
 *
 * REGLAS (sobre.h): solo lectura del juego; solo en la ventana (ImGui lo pinta aurora en la pasada de la superficie: nunca entra
 * en el EFB ni en las capturas); nada cambia si no se activa; todo en el hilo principal y en la pila del host.
 *
 * LAS TARJETAS DEL MANDO (petición del usuario del 06/11/26): «en la ventana, abajo a cada lado, una tarjeta semitransparente con
 * el nombre del mando de cada jugador (P1 a la izquierda, P2 a la derecha); solo en la ventana, nunca en la imagen del juego (ni
 * capturas ni comparaciones)». Una por puerto con mando: P1 abajo a la izquierda, P2 abajo a la derecha, P3 encima de P1 y P4
 * encima de P2. Con franjas negras laterales en las que quepa (TARJETA_ANCHO_MIN), dentro de la franja y en tres líneas («P1» y el
 * estado, el perfil de mandos.ini, el dispositivo que da SDL); si no, encima de la imagen, pegada a la esquina y en una línea.
 * Los datos salen de entrada_sdl_tarjetas en cada frame: cambian solas al conectar, desconectar o cambiar de mando.
 *
 * LA PAUSA CON IMAGEN. Con el port en pausa (entrada_sdl) no llegan copias: el oyente de la pausa (cada ~5 ms) llama aquí y, como
 * mucho a PAUSA_HZ, va_pausa vuelve a presentar la última imagen (la copia de pantalla guardada en cada frame, ac::guardar_copia,
 * con GX_AURORA_PRESENT_COPY) con la interfaz encima y atiende los eventos de la ventana. Con la oculta no hay nada que presentar
 * y la pausa sigue como siempre, salvo con SCON4_VENTANA_PAUSA_IMAGEN=1 (pruebas: hace lo mismo sin superficie).
 *
 * Variables además de las de sobre.h:
 *   SCON4_VENTANA_FUENTE=RUTA|0    la fuente TTF de la interfaz (por defecto la primera de FUENTES que exista; 0 = la de serie de
 *                                  ImGui, ProggyClean). Nunca se copia una fuente al repo: se lee del sistema al arrancar.
 *   SCON4_VENTANA_PAUSA_IMAGEN=1   SOLO PRUEBAS: con la ventana oculta, la pausa hace también los frames de pausa (sin superficie
 *                                  no se ve nada, pero aurora recorre el mismo camino) y, con SCON4_VENTANA_SOBRE_CAPTURAS, lee
 *                                  la copia guardada en el primero de cada pausa: DIR/<base>_fNNN_pausa.png (y _pausa_sobre.png).
 *   SCON4_VENTANA_PAUSA_CERRAR=K   SOLO PRUEBAS (RKO 11/11/26 20:33): en la K-ésima imagen de pausa mete un SDL_EVENT_QUIT en la cola de SDL,
 *                                  como si el usuario cerrara la ventana durante la pausa (con la oculta nadie puede cerrarla):
 *                                  el port tiene que salir limpio con exit(0) desde el bucle de la pausa.
 * RKO (20/11/26 07:01) — T8.17 (C): «Salir del port» del menú F10 (em_salir_pedido, entreno.h) sale por el mismo exit(0) desde el oyente de la pausa.
 * Usa cabeceras internas de aurora 8e356df (webgpu/gpu.hpp: calculate_present_viewport, present_source): revisarlo al cambiar el
 * SHA de aurora (docs/f7/ventana.md §5). */
extern "C" {
#include "os/visor_data.h" /* sin guardas de C++: visor_leer es de C (libscon4_os) */
}
#include "entreno.h" /* eo_opciones (T7.21b) */
#include "interfaz.h"
#include "marcos.h" /* RKO (13/11/26 20:56) — T7.24a (B): los marcos decorativos de las bandas */
#include "sobre.h"
#include "textos.h" /* RKO (15/11/26 12:15) — T8.3b (B): tx(): la interfaz en español o en inglés */

#include "aurora_comun.hpp"
#include "ventana_aurora.h"

#include <imgui.h>

#include <aurora/imgui.h> /* RKO (13/11/26 20:56) — T7.24a (B): aurora_imgui_add_texture (las texturas de los marcos) */

#include <SDL3/SDL_events.h> /* SCON4_VENTANA_PAUSA_CERRAR (pruebas) */
#include <SDL3/SDL_video.h>  /* RKO (13/11/26 20:56) — T7.24a (B): el tamaño del escritorio (el marco de serie se genera a él) */

#include "webgpu/gpu.hpp" /* interna de aurora: calculate_present_viewport, present_source, g_graphicsConfig */

#ifdef SCON4_SDL
#include "entrada_sdl.h" /* tarjetas, atajos y el bucle de la pausa */
#include "visor2d.h"     /* VISOR_CAPA_*, visor2d_color_jugador */
#else
enum { VISOR_CAPA_CAJAS = 1, VISOR_CAPA_PANEL = 2, VISOR_CAPA_HISTORIAL = 4, VISOR_CAPA_TODAS = 7 };
#endif

#include <algorithm>
#include <cfloat>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <initializer_list>
#include <string>
#include <vector>

namespace {

/* ------------------------------------------------------------------ constantes (se afinan en la sesión con el usuario) ---- */
/* Todas las medidas, en píxeles lógicos de la imagen (640×480); se multiplican por m->ui (1 = imagen de 480 líneas). */
constexpr float TARJETA_OPACIDAD = 0.72f;   /* del fondo de la tarjeta (0 = invisible, 1 = opaca) */
constexpr float TARJETA_ANCHO = 132.f;      /* en la franja: como mucho esto (o lo que deje la franja) */
constexpr float TARJETA_ANCHO_MIN = 84.f;   /* si la franja no da para esto (más los márgenes), va encima de la imagen */
constexpr float TARJETA_ANCHO_IMAGEN = 118.f; /* encima de la imagen (una línea) */
constexpr float TARJETA_MARGEN = 5.f;       /* al borde de la ventana o de la imagen, y entre tarjetas */
constexpr float TARJETA_RELLENO = 5.f;      /* del borde de la tarjeta al texto */
constexpr float TARJETA_RADIO = 4.f;        /* esquinas redondeadas */
constexpr float TARJETA_INTERLINEA = 1.5f;
constexpr float TEXTO_JUGADOR = 12.f;       /* «P1» */
constexpr float TEXTO_NOMBRE = 10.f;        /* el perfil de mandos.ini (o el dispositivo si no hay perfil) */
constexpr float NOMBRE_ENCOGE = 0.72f;      /* un nombre largo se encoge hasta esta fracción antes de recortarlo con «...» */
constexpr float TEXTO_DISPOSITIVO = 7.5f;   /* el nombre que da SDL y el estado */
constexpr float TEXTO_COMPACTO = 9.f;       /* la tarjeta de una línea (encima de la imagen) */
constexpr float LUZ_RADIO = 2.6f;           /* la luz de estado (verde: jugando; ámbar: espera START; rojo: desconectado) */
constexpr float PAUSA_Y = 0.30f;            /* centro del rótulo «PAUSA», en fracción del alto de la imagen */
constexpr float PAUSA_TEXTO = 26.f;
constexpr float PAUSA_AYUDA = 8.5f;
constexpr float PAUSA_OPACIDAD = 0.62f;
constexpr int PAUSA_HZ = 60;                /* como mucho, las veces por segundo que la pausa vuelve a presentar */
constexpr float FUENTE_PX = 30.f;           /* tamaño al que se rasteriza la TTF en el atlas (se dibuja reducida o ampliada) */
constexpr ImU32 COL_FONDO = IM_COL32(12, 13, 18, 255); /* la A sale de TARJETA_OPACIDAD */
constexpr ImU32 COL_BORDE = IM_COL32(255, 255, 255, 46);
constexpr ImU32 COL_TEXTO = IM_COL32(240, 240, 240, 255);
constexpr ImU32 COL_TENUE = IM_COL32(170, 174, 184, 255);
constexpr ImU32 COL_VERDE = IM_COL32(96, 214, 120, 255);
constexpr ImU32 COL_AMBAR = IM_COL32(245, 196, 66, 255);
constexpr ImU32 COL_ROJO = IM_COL32(240, 96, 80, 255);
/* color de «P1»…«P4» sin el visor 2D enlazado (con él, visor2d_color_jugador) */
[[maybe_unused]] constexpr ImU32 COL_JUGADOR[4] = {IM_COL32(255, 96, 96, 255), IM_COL32(96, 160, 255, 255), IM_COL32(110, 220, 120, 255),
                                                   IM_COL32(240, 200, 80, 255)};
/* las fuentes TTF que se prueban, en orden (Arch/CachyOS, Debian/Ubuntu, Fedora) */
const char* const FUENTES[] = {
    "/usr/share/fonts/liberation/LiberationSans-Regular.ttf",
    "/usr/share/fonts/truetype/liberation/LiberationSans-Regular.ttf",
    "/usr/share/fonts/liberation-sans/LiberationSans-Regular.ttf",
    "/usr/share/fonts/TTF/DejaVuSans.ttf",
    "/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf",
    "/usr/share/fonts/dejavu-sans-fonts/DejaVuSans.ttf",
    "/usr/share/fonts/noto/NotoSans-Regular.ttf",
    "/usr/share/fonts/truetype/noto/NotoSans-Regular.ttf",
};

#ifndef SCON4_SDL
/* sin SDL3 no hay fuente «vivo» ni tarjetas: la forma de la tarjeta, para que lo demás compile igual */
enum { ENTRADA_SDL_TARJETA_NADA = 0, ENTRADA_SDL_TARJETA_MANDO, ENTRADA_SDL_TARJETA_DESCONECTADO, ENTRADA_SDL_TARJETA_ESPERA };
struct EntradaSdlTarjeta {
    int estado, tipo;
    char perfil[64], dispositivo[96];
};
#endif

struct Guardado { /* SCON4_VENTANA_SOBRE_CAPTURAS: lo dibujado en un frame, hasta que llegan los píxeles de su captura */
    uint32_t frame;
    bool pausa;
    int k; /* T7.21b (A): la composición k-ésima de esa imagen parada (0 = _pausa_sobre.png; k > 0 = _pausa_mKK_sobre.png) */
    SsDibujos* d;
    SobreMarco m;
};

struct Iz {
    bool leido = false, activa = false;
    IzOpciones op{};
    /* del entorno (iz_leer_entorno). RKO (12/11/26 18:48) — T7.21b (A): las capas y las tarjetas son opciones (entreno.h: eo_opciones()->capas
     * y ->tarjetas; SCON4_VENTANA_VISOR y SCON4_VENTANA_TARJETAS las lee eo_cargar, por encima de entreno.ini) */
    bool sobre_capturas = false, pausa_forzada = false;
    uint32_t pausa_cerrar = 0; /* SCON4_VENTANA_PAUSA_CERRAR (pruebas): 0 = no */
    uint32_t tam_w = 1280, tam_h = 720;
    const char* fuente_ruta = nullptr; /* nullptr = la de serie de ImGui */
    /* en marcha */
    ImFont* fuente = nullptr;
    SobreMarco m{};   /* el del último frame con dibujos */
    bool hay_marco = false;
    EntradaSdlTarjeta t[4] = {};
    int64_t ult_pausa_ns = 0;
    uint32_t pausa_frame = 0; /* el frame lógico en que está parado el port (el del aviso de entrada_sdl) */
    uint32_t menu_visto = 0;          /* T7.21b (A): em_cambios() de la última composición de pausa */
    uint32_t comp_frame = UINT32_MAX; /* T7.21b (A): la imagen parada de las composiciones de pausa y cuántas lleva */
    int comp_k = 0;
    std::vector<Guardado> guardados;
    std::vector<uint8_t> rgba; /* ancho×alto×4 (640×480 en 4:3; T7.22b: 853×480 en 16:9): la canónica en RGBA lineal para ss_componer_guardado_tam */
    uint32_t n_frames = 0, n_logicos = 0, n_pausas = 0, n_sobre = 0;
    uint64_t us_frame = 0, us_logico = 0;
};
Iz g;
VisorFrame g_vf; /* la instantánea del frame lógico (visor_leer), para vp_logico: ~70 KiB, fuera de la pila */

/* RKO (13/11/26 20:56) — T7.24a (B): las texturas de los marcos (marcos.h), con el ImGui de aurora */
uint64_t crear_textura(uint32_t w, uint32_t h, const void* rgba8) { return (uint64_t)aurora_imgui_add_texture(w, h, rgba8); }

const char* env_txt(const char* nombre) {
    const char* v = std::getenv(nombre);
    return v != nullptr && *v != '\0' ? v : nullptr;
}

/* RKO (12/11/26 18:48) — T7.21b (A): las capas y las tarjetas, de las opciones (las cambian los atajos y el menú) */
unsigned capas() { return eo_opciones()->capas & VISOR_CAPA_TODAS; }
bool tarjetas() { return eo_opciones()->tarjetas < 0 ? g.op.vivo != 0 : eo_opciones()->tarjetas != 0; }

bool se_puede_leer(const char* ruta) {
    FILE* f = std::fopen(ruta, "rb");
    if (f == nullptr) return false;
    std::fclose(f);
    return true;
}

/* RKO (12/11/26 18:49) — T7.21b (A): leer_capas se ha ido a entreno_opciones.cpp (SCON4_VENTANA_VISOR lo lee eo_cargar) */
std::string nombre_capas(unsigned c) {
    std::string s;
    if (c & VISOR_CAPA_CAJAS) s += "cajas";
    if (c & VISOR_CAPA_PANEL) s += std::string(s.empty() ? "" : ", ") + "panel";
    if (c & VISOR_CAPA_HISTORIAL) s += std::string(s.empty() ? "" : ", ") + "historial";
    return s.empty() ? "ninguna" : s;
}

/* ------------------------------------------------------------------ texto ---- */
ImFont* fuente() { return g.fuente != nullptr ? g.fuente : ImGui::GetFont(); }

ImVec2 medir(const char* s, float px) { return fuente()->CalcTextSizeA(px, FLT_MAX, 0.f, s); }

/* s recortado a `ancho` con «...» si no cabe (sin partir un carácter UTF-8) */
std::string recortar(const char* s, float px, float ancho) {
    std::string t = s;
    if (medir(t.c_str(), px).x <= ancho) return t;
    while (!t.empty()) {
        while (!t.empty()) { /* fuera el último carácter: sus bytes de continuación y su cabeza */
            const unsigned char c = static_cast<unsigned char>(t.back());
            t.pop_back();
            if ((c & 0xC0) != 0x80) break;
        }
        while (!t.empty() && t.back() == ' ') t.pop_back();
        const std::string u = t + "...";
        if (medir(u.c_str(), px).x <= ancho) return u;
    }
    return "";
}

void texto(ImDrawList* dl, float x, float y, float px, ImU32 col, const char* s) {
    dl->AddText(fuente(), px, ImVec2(std::floor(x), std::floor(y)), col, s);
}

ImU32 con_alfa(ImU32 col, float a) {
    const int v = static_cast<int>(std::lround(std::clamp(a, 0.f, 1.f) * 255.f));
    return (col & ~IM_COL32_A_MASK) | (static_cast<ImU32>(v) << IM_COL32_A_SHIFT);
}

/* RKO (12/11/26 18:41) — T7.21b (C): el color de P1-P4, el de las opciones (entreno.h: jugador[k]; por defecto, los de visor2d) */
ImU32 color_jugador(int k) {
    const EoColor& c = eo_opciones()->jugador[k & 3];
    return IM_COL32(c.r, c.g, c.b, 255);
}

/* ------------------------------------------------------------------ el marco ---- */
/* Dónde cae la imagen: el viewport con el que aurora presenta (aurora.cpp, end_frame: calculate_present_viewport de la superficie
 * y de la fuente de presentación, el EFB), pasado de píxeles de la superficie a coordenadas de ImGui. Con la oculta no hay
 * superficie: la «superficie» es el tamaño fingido que ventana_aurora.cpp le ha dado a ImGui (io.DisplaySize). */
void calcular_marco(SobreMarco& m, int pausado, uint32_t logico, int32_t escena) {
    const ImGuiIO& io = ImGui::GetIO();
    m.win_w = io.DisplaySize.x, m.win_h = io.DisplaySize.y;
    float ex = 1.f, ey = 1.f;
    uint32_t sw = static_cast<uint32_t>(std::max(0.f, m.win_w)), sh = static_cast<uint32_t>(std::max(0.f, m.win_h));
    if (!g.op.oculta) {
        const auto& sc = aurora::webgpu::g_graphicsConfig.surfaceConfiguration;
        if (sc.width != 0 && sc.height != 0) {
            sw = sc.width, sh = sc.height;
            ex = io.DisplayFramebufferScale.x > 0.f ? io.DisplayFramebufferScale.x : 1.f;
            ey = io.DisplayFramebufferScale.y > 0.f ? io.DisplayFramebufferScale.y : 1.f;
        }
    }
    const auto& fuente_pres = aurora::webgpu::present_source();
    const auto vp = aurora::webgpu::calculate_present_viewport(sw, sh, fuente_pres.size.width, fuente_pres.size.height);
    if (vp.width > 0.f && vp.height > 0.f) {
        m.img_x = vp.left / ex, m.img_y = vp.top / ey, m.img_w = vp.width / ex, m.img_h = vp.height / ey;
    } else { /* sin superficie ni EFB (no debería pasar): la ventana entera */
        m.img_x = 0.f, m.img_y = 0.f, m.img_w = m.win_w, m.img_h = m.win_h;
    }
    m.ui = std::max(0.25f, m.img_h / 480.f);
    m.pausado = pausado;
    m.logico = logico;
    m.escena = escena;
}

/* ------------------------------------------------------------------ las tarjetas ---- */
struct Disposicion {
    bool hay = false;    /* alguna tarjeta que pintar */
    bool franja = false; /* dentro de las franjas laterales (tres líneas); si no, encima de la imagen (una línea) */
    float w = 0, h = 0, mg = 0;
    float x[2] = {}; /* columna izquierda (P1, P3) y derecha (P2, P4) */
    float y[2] = {}; /* fila de abajo (P1, P2) y de arriba (P3, P4) */
    int filas = 0;
};

Disposicion disponer(const SobreMarco& m) {
    Disposicion d;
    if (!tarjetas()) return d;
    const bool abajo = g.t[0].estado != ENTRADA_SDL_TARJETA_NADA || g.t[1].estado != ENTRADA_SDL_TARJETA_NADA;
    const bool arriba = g.t[2].estado != ENTRADA_SDL_TARJETA_NADA || g.t[3].estado != ENTRADA_SDL_TARJETA_NADA;
    if (!abajo && !arriba) return d;
    d.hay = true;
    d.filas = arriba ? 2 : 1;
    const float ui = m.ui;
    d.mg = TARJETA_MARGEN * ui;
    const float fi = m.img_x, fd = m.win_w - (m.img_x + m.img_w); /* las franjas laterales */
    const float hueco = std::min(fi, fd) - 2.f * d.mg;
    d.franja = hueco >= TARJETA_ANCHO_MIN * ui;
    float base; /* el borde de abajo de la fila de abajo */
    if (d.franja) {
        d.w = std::min(TARJETA_ANCHO * ui, hueco);
        d.h = (2.f * TARJETA_RELLENO + TEXTO_JUGADOR + TEXTO_NOMBRE + TEXTO_DISPOSITIVO + 2.f * TARJETA_INTERLINEA) * ui;
        d.x[0] = (fi - d.w) * 0.5f;
        d.x[1] = m.img_x + m.img_w + (fd - d.w) * 0.5f;
        base = m.win_h - d.mg;
    } else {
        d.w = std::min(TARJETA_ANCHO_IMAGEN * ui, (m.img_w - 3.f * d.mg) * 0.5f);
        d.h = (2.f * TARJETA_RELLENO * 0.7f + TEXTO_COMPACTO) * ui;
        d.x[0] = m.img_x + d.mg;
        d.x[1] = m.img_x + m.img_w - d.mg - d.w;
        base = m.img_y + m.img_h - d.mg;
    }
    d.y[0] = base - d.h;
    d.y[1] = d.y[0] - d.mg - d.h;
    return d;
}

ImU32 color_estado(int estado) {
    return estado == ENTRADA_SDL_TARJETA_MANDO ? COL_VERDE : estado == ENTRADA_SDL_TARJETA_ESPERA ? COL_AMBAR : COL_ROJO;
}

const char* texto_estado(int estado) { /* RKO (15/11/26 12:15) — T8.3b (B): tx() */
    return estado == ENTRADA_SDL_TARJETA_ESPERA ? tx(TextoId::iz_pulsa_start) : estado == ENTRADA_SDL_TARJETA_DESCONECTADO ? tx(TextoId::iz_desconectado) : "";
}

/* RKO (15/11/26 12:15) — T8.3b (B): los nombres que pone el port a lo que no trae el suyo (el teclado, los perfiles de serie de mandos.c), en el
 * idioma de la interfaz; los de mandos.ini y los de los mandos, tal cual */
const char* nombre_visible(const char* n) {
    for (TextoId id : {TextoId::iz_teclado, TextoId::iz_teclado_serie, TextoId::iz_gamepad_serie})
        if (std::strcmp(n, tx(id, Idioma::es)) == 0) return tx(id);
    return n;
}

void tarjeta(ImDrawList* dl, const SobreMarco& m, const Disposicion& d, int k) {
    const EntradaSdlTarjeta& t = g.t[k];
    if (t.estado == ENTRADA_SDL_TARJETA_NADA) return;
    const float ui = m.ui;
    const float x0 = std::floor(d.x[k & 1]), y0 = std::floor(d.y[k >> 1]), x1 = std::floor(x0 + d.w), y1 = std::floor(y0 + d.h);
    dl->AddRectFilled(ImVec2(x0, y0), ImVec2(x1, y1), con_alfa(COL_FONDO, TARJETA_OPACIDAD), TARJETA_RADIO * ui);
    dl->AddRect(ImVec2(x0, y0), ImVec2(x1, y1), COL_BORDE, TARJETA_RADIO * ui, 0, std::max(1.f, std::floor(0.75f * ui)));
    char pj[8];
    std::snprintf(pj, sizeof pj, "P%d", k + 1);
    const char* nombre = nombre_visible(t.perfil[0] != '\0' ? t.perfil : t.dispositivo); /* T8.3b (B): nombre_visible */
    const ImU32 cj = color_jugador(k), ce = color_estado(t.estado);
    const float luz = LUZ_RADIO * ui;
    if (d.franja) { /* tres líneas: «P1» + estado · perfil · dispositivo */
        const float rel = TARJETA_RELLENO * ui, ancho = d.w - 2.f * rel;
        float y = y0 + rel;
        const float pj_px = TEXTO_JUGADOR * ui, est_px = TEXTO_DISPOSITIVO * ui;
        texto(dl, x0 + rel, y, pj_px, cj, pj);
        dl->AddCircleFilled(ImVec2(x1 - rel - luz, y + pj_px * 0.5f), luz, ce);
        const float pj_w = medir(pj, pj_px).x;
        const std::string est = recortar(texto_estado(t.estado), est_px, ancho - pj_w - 3.f * luz - 2.f * rel);
        if (!est.empty())
            texto(dl, x1 - rel - 3.f * luz - medir(est.c_str(), est_px).x, y + (pj_px - est_px) * 0.6f, est_px, ce, est.c_str());
        y += pj_px + TARJETA_INTERLINEA * ui;
        /* el nombre, entero si cabe encogiéndolo hasta NOMBRE_ENCOGE; si no, recortado con «...» */
        float npx = TEXTO_NOMBRE * ui;
        const float nw = medir(nombre, npx).x;
        if (nw > ancho) npx = std::max(npx * NOMBRE_ENCOGE, npx * ancho / nw);
        texto(dl, x0 + rel, y + (TEXTO_NOMBRE * ui - npx) * 0.5f, npx, COL_TEXTO, recortar(nombre, npx, ancho).c_str());
        y += TEXTO_NOMBRE * ui + TARJETA_INTERLINEA * ui;
        if (t.perfil[0] != '\0' && std::strcmp(t.perfil, t.dispositivo) != 0)
            texto(dl, x0 + rel, y, est_px, COL_TENUE, recortar(nombre_visible(t.dispositivo), est_px, ancho).c_str());
    } else { /* una línea: luz · «P1» · nombre (o el estado) */
        const float rel = TARJETA_RELLENO * 0.7f * ui, px = TEXTO_COMPACTO * ui, y = y0 + rel;
        float x = x0 + rel + luz;
        dl->AddCircleFilled(ImVec2(x, y + px * 0.5f), luz, ce);
        x += luz + rel * 0.8f;
        texto(dl, x, y, px, cj, pj);
        x += medir(pj, px).x + rel;
        const bool jugando = t.estado == ENTRADA_SDL_TARJETA_MANDO;
        texto(dl, x, y, px, jugando ? COL_TEXTO : ce, recortar(jugando ? nombre : texto_estado(t.estado), px, x1 - rel - x).c_str());
    }
}

/* ------------------------------------------------------------------ el rótulo de la pausa ---- */
void rotulo_pausa(ImDrawList* dl, const SobreMarco& m) {
    const float ui = m.ui, px = PAUSA_TEXTO * ui, pa = PAUSA_AYUDA * ui, rel = 7.f * ui;
    char ayuda[128];
    /* T7.21b (A); RKO (12/11/26 20:27) — Back abre el menú. RKO (15/11/26 12:15) — T8.3b (B): el texto, de tx() */
    std::snprintf(ayuda, sizeof ayuda, tx(TextoId::iz_pausa_ayuda), static_cast<unsigned>(g.pausa_frame));
    const char* pausa = tx(TextoId::iz_pausa);
    const ImVec2 t = medir(pausa, px), a = medir(ayuda, pa);
    const float w = std::max(t.x, a.x) + 2.f * rel, h = px + pa + 2.5f * rel;
    const float cx = m.img_x + m.img_w * 0.5f, cy = m.img_y + m.img_h * PAUSA_Y;
    const float x0 = std::floor(cx - w * 0.5f), y0 = std::floor(cy - h * 0.5f);
    dl->AddRectFilled(ImVec2(x0, y0), ImVec2(x0 + w, y0 + h), con_alfa(COL_FONDO, PAUSA_OPACIDAD), TARJETA_RADIO * ui);
    dl->AddRect(ImVec2(x0, y0), ImVec2(x0 + w, y0 + h), COL_BORDE, TARJETA_RADIO * ui, 0, std::max(1.f, std::floor(0.75f * ui)));
    texto(dl, cx - t.x * 0.5f, y0 + rel, px, COL_TEXTO, pausa);
    texto(dl, cx - a.x * 0.5f, y0 + rel + px + 0.5f * rel, pa, COL_TENUE, ayuda);
}

/* ------------------------------------------------------------------ los dibujos de un frame ---- */
void dibujar(const SobreMarco& m) {
    mc_dibujar(&m); /* RKO (13/11/26 20:56) — T7.24a (B): el marco de las bandas, lo PRIMERO de la lista de fondo (cajas y paneles van encima) */
#ifdef SCON4_SDL /* sin SDL3 no hay fuente «vivo» ni visor (visor_sobre.cpp y visor_paneles.cpp usan port/src/visor): solo el marco */
    if (tarjetas()) entrada_sdl_tarjetas(g.t); /* antes que los paneles: sm_tarjetas_alto las necesita */
    if (capas() & VISOR_CAPA_CAJAS) vs_dibujar(&m); /* las cajas debajo de los paneles (los dos, en la lista de fondo de ImGui) */
    if (capas() & (VISOR_CAPA_PANEL | VISOR_CAPA_HISTORIAL)) vp_dibujar(&m, capas());
#endif
    ImDrawList* dl = ImGui::GetForegroundDrawList();
    const Disposicion d = disponer(m);
    if (d.hay)
        for (int k = 0; k < 4; k++) tarjeta(dl, m, d, k);
    if (m.pausado && !em_abierto()) rotulo_pausa(dl, m); /* T7.21b (A): con el menú abierto, el menú (que dice el frame) */
#ifdef SCON4_SDL
    em_dibujar(&m); /* T7.21b (A): el menú de entrenamiento, encima de todo (solo si está abierto: en la pausa) */
#endif
}

/* ------------------------------------------------------------------ la fuente ---- */
/* Antes del primer frame de ImGui (el atlas se construye entonces: aurora, imgui::new_frame → CreateDeviceObjects si no está
 * hecho). La de serie se añade primero para que siga siendo la fuente por defecto (io.Fonts->Fonts[0]). */
void cargar_fuente() {
    if (g.fuente_ruta == nullptr || ImGui::GetCurrentContext() == nullptr) return;
    ImGuiIO& io = ImGui::GetIO();
    if (io.Fonts->Fonts.Size == 0) io.Fonts->AddFontDefault();
    ImFontConfig cfg;
    cfg.OversampleH = 2, cfg.OversampleV = 2;
    g.fuente = io.Fonts->AddFontFromFileTTF(g.fuente_ruta, FUENTE_PX, &cfg, io.Fonts->GetGlyphRangesDefault());
    if (g.fuente == nullptr) std::fprintf(stderr, "scon4: ventana: no se puede cargar la fuente %s: la de serie de ImGui\n", g.fuente_ruta);
}

/* ------------------------------------------------------------------ atajos y pausa (entrada_sdl) ---- */
#ifdef SCON4_SDL
void oy_atajos(uint32_t f, int en_pausa) {
    const unsigned antes = capas();
    unsigned& c = eo_mutables()->capas; /* T7.21b (A): las de las opciones (las ve el menú y se guardan al cerrarlo) */
    if (f & (1u << A_VISOR)) c ^= VISOR_CAPA_CAJAS;
    if (f & (1u << A_DATOS)) c ^= VISOR_CAPA_PANEL;
    if (f & (1u << A_ENTRADA)) c ^= VISOR_CAPA_HISTORIAL;
    if ((f & (1u << A_PANTALLA)) && g.activa) va_pantalla_completa();
    if (capas() != antes) {
        std::fprintf(stderr, "scon4: ventana: capas sobre la imagen: %s\n", nombre_capas(capas()).c_str());
        if (en_pausa) g.ult_pausa_ns = 0; /* que se vea ya */
    }
}

void oy_pausa(uint32_t frame) {
    /* RKO (20/11/26 07:01) — T8.17 (C): «Salir del port» confirmado en el menú (em_salir_pedido; el menú ya se cerró y guardó entreno.ini): el mismo camino
     * que cerrar la ventana durante la pausa, también sin imagen de pausa (la oculta de las pruebas) */
    if (em_salir_pedido()) {
        std::fprintf(stderr, "scon4: salir del port desde el menú (frame lógico %u)\n", static_cast<unsigned>(frame));
        std::exit(0); /* atexit: la tarjeta (nunca a medias), el WAV y el audio, ventana_cerrar, el .dff, la grabación y el informe de UNIMPL */
    }
    /* RKO (12/12/26 12:48) — T10.10: «Crear» / «Unirse» confirmados en la pestaña Red: lo mismo, relanzando el port en red al final del camino de
     * salida (core/red_menu.c); si no se puede, em_red_lanzar vuelve y la pausa sigue */
    if (em_red_pedida()) {
        std::fprintf(stderr, "scon4: partida en red desde el menú (frame lógico %u)\n", static_cast<unsigned>(frame));
        em_red_lanzar();
    }
    if (!iz_pausa_imagen()) return;
    const int64_t ahora = ac::reloj_ns();
    if (!g.op.oculta && ahora - g.ult_pausa_ns < 1000000000LL / PAUSA_HZ) return; /* con la oculta (pruebas), en cada vuelta */
    g.ult_pausa_ns = ahora;
    g.pausa_frame = frame;
    g.n_pausas++;
    if (g.pausa_cerrar != 0 && g.n_pausas == g.pausa_cerrar) { /* pruebas: como si el usuario cerrara la ventana ahora */
        SDL_Event e{};
        e.type = SDL_EVENT_QUIT;
        SDL_PushEvent(&e);
    }
    if (va_pausa() != 0) {
        std::fprintf(stderr, "scon4: ventana cerrada por el usuario durante la pausa (frame lógico %u)\n", static_cast<unsigned>(frame));
        std::exit(0); /* atexit: ventana_cerrar, el .dff, la grabación y el informe de UNIMPL (como el cierre de ventana.c) */
    }
}

const EntradaSdlVisor OYENTE = {oy_atajos, oy_pausa};
constexpr uint32_t OYENTE_ATAJOS = (1u << A_VISOR) | (1u << A_DATOS) | (1u << A_ENTRADA) | (1u << A_PANTALLA);
/* RKO (12/11/26 18:48) — T7.21b (A): el menú de entrenamiento (entreno_menu.cpp) en la pausa de entrada_sdl */
const EntradaSdlMenu MENU = {em_abierto, em_nav};
static_assert(+EM_ARRIBA == +ENTRADA_SDL_NAV_ARRIBA && +EM_ABAJO == +ENTRADA_SDL_NAV_ABAJO && +EM_IZQ == +ENTRADA_SDL_NAV_IZQ &&
                  +EM_DER == +ENTRADA_SDL_NAV_DER && +EM_ACEPTAR == +ENTRADA_SDL_NAV_ACEPTAR && +EM_VOLVER == +ENTRADA_SDL_NAV_VOLVER &&
                  +EM_PESTANA_ANT == +ENTRADA_SDL_NAV_PESTANA_ANT && +EM_PESTANA_SIG == +ENTRADA_SDL_NAV_PESTANA_SIG &&
                  +EM_ABRIR == +ENTRADA_SDL_NAV_ABRIR && +EM_ASIGNAR == +ENTRADA_SDL_NAV_ASIGNAR &&
                  +EM_SALIR == +ENTRADA_SDL_NAV_SALIR, /* RKO (24/11/26 19:28) — T8.27 (A) */
              "entreno.h (EM_*) y entrada_sdl.h (ENTRADA_SDL_NAV_*) tienen que coincidir");
#endif

} // namespace

/* ------------------------------------------------------------------ API (sobre.h, interfaz.h) ---- */
extern "C" int iz_leer_entorno(int vivo, int oculta, int capturas) {
    g = Iz{};
    g.op.vivo = vivo, g.op.oculta = oculta;
    /* RKO (12/11/26 18:48) — T7.21b (A): entreno.ini (SCON4_ENTRENO_INI o ~/.config/scon4/entreno.ini) y, por encima, SCON4_VENTANA_VISOR y
     * SCON4_VENTANA_TARJETAS (con los mismos mensajes que antes): validados aquí, antes de cualquier efecto */
    if (eo_cargar() != 0) return -1;
    eo_formato_defecto(oculta ? 0 : 1); /* RKO (13/11/26 10:52) — T7.22b (sesión con el usuario): 16:9 por defecto con la ventana visible */
    eo_franjas_defecto(oculta ? 0 : 1); /* RKO (13/11/26 20:56) — T7.24a (B): marco con la ventana visible, negras con la oculta (las pruebas no cambian) */
    if (mc_leer_entorno() != 0) return -1; /* RKO (13/11/26 20:56) — T7.24a (B): SCON4_VENTANA_MARCOS_LOG */
    if (const char* v = env_txt("SCON4_VENTANA_SOBRE_CAPTURAS")) {
        if (std::strcmp(v, "0") != 0 && std::strcmp(v, "1") != 0) {
            std::fprintf(stderr, "scon4: ventana: SCON4_VENTANA_SOBRE_CAPTURAS=%s no vale (0 o 1)\n", v);
            return -1;
        }
        g.sobre_capturas = v[0] == '1';
        if (g.sobre_capturas && !capturas) {
            std::fprintf(stderr, "scon4: ventana: SCON4_VENTANA_SOBRE_CAPTURAS=1 va con SCON4_VENTANA_CAPTURAS y SCON4_VENTANA_LOTE "
                                 "(compone lo dibujado sobre cada captura)\n");
            return -1;
        }
    }
    if (const char* v = env_txt("SCON4_VENTANA_SOBRE_TAM")) {
        unsigned w = 0, h = 0;
        char cola = 0;
        if (std::sscanf(v, "%ux%u%c", &w, &h, &cola) != 2 || w < 320 || h < 240 || w > 7680 || h > 4320) {
            std::fprintf(stderr, "scon4: ventana: SCON4_VENTANA_SOBRE_TAM=%s no vale (ANCHOxALTO, de 320x240 a 7680x4320)\n", v);
            return -1;
        }
        g.tam_w = w, g.tam_h = h;
        if (!oculta) std::fprintf(stderr, "scon4: ventana: SCON4_VENTANA_SOBRE_TAM solo cuenta con la ventana oculta: no hace nada\n");
    }
    if (const char* v = env_txt("SCON4_VENTANA_PAUSA_IMAGEN")) {
        if (std::strcmp(v, "0") != 0 && std::strcmp(v, "1") != 0) {
            std::fprintf(stderr, "scon4: ventana: SCON4_VENTANA_PAUSA_IMAGEN=%s no vale (0 o 1; solo pruebas con la oculta)\n", v);
            return -1;
        }
        g.pausa_forzada = v[0] == '1';
    }
    if (const char* v = env_txt("SCON4_VENTANA_PAUSA_CERRAR")) {
        char* fin = nullptr;
        const long k = std::strtol(v, &fin, 10);
        if (*fin != '\0' || k < 1 || k > 1000000) {
            std::fprintf(stderr, "scon4: ventana: SCON4_VENTANA_PAUSA_CERRAR=%s no vale (la imagen de pausa en que se cierra, ≥ 1; solo pruebas)\n", v);
            return -1;
        }
        g.pausa_cerrar = static_cast<uint32_t>(k);
    }
    if (const char* v = env_txt("SCON4_VENTANA_FUENTE")) {
        if (std::strcmp(v, "0") != 0) {
            if (!se_puede_leer(v)) {
                std::fprintf(stderr, "scon4: ventana: SCON4_VENTANA_FUENTE=%s: no se puede leer (una fuente .ttf, o 0 = la de serie)\n", v);
                return -1;
            }
            g.fuente_ruta = v;
        }
    } else {
        for (const char* r : FUENTES)
            if (se_puede_leer(r)) {
                g.fuente_ruta = r;
                break;
            }
    }
    g.leido = true;
    return 0;
}

extern "C" int iz_iniciar(const IzOpciones* o, int* activa) {
    if (!g.leido && iz_leer_entorno(o->vivo, o->oculta, 1) != 0) return -1;
    g.op = *o;
    /* RKO (13/11/26 21:11) — T7.24a (B, a petición del orquestador): ImGui no guarda imgui.ini en ningún sitio (aurora le pone <datos>/user/imgui.ini al crear el
     * contexto, en aurora_initialize, antes de esto). Nada de la interfaz depende de él: las ventanas (el menú) se colocan con ImGuiCond_Always. */
    if (ImGui::GetCurrentContext() != nullptr) ImGui::GetIO().IniFilename = nullptr;
    /* algo que hacer: una capa pedida, las tarjetas, las composiciones de prueba, o fuente «vivo» (atajos F3/F4/F5 y pausa) */
    /* RKO (13/11/26 20:56) — T7.24a (B): o las franjas con marco (por defecto con la ventana visible; con la oculta, SCON4_VENTANA_FRANJAS=marco) */
    g.activa = capas() != 0 || tarjetas() || g.sobre_capturas || o->vivo != 0 || mc_activo() != 0;
    if (activa != nullptr) *activa = g.activa ? 1 : 0;
    if (!g.activa) return 0;
    cargar_fuente();
    { /* RKO (13/11/26 20:56) — T7.24a (B): los marcos. El de serie se genera al tamaño del escritorio (1080 a 2160 líneas, 16:9); con la
       * oculta, a 1920×1080 siempre (las composiciones de prueba no dependen del monitor) */
        int sw = 1920, sh = 1080;
        if (!o->oculta)
            if (const SDL_DisplayMode* dm = SDL_GetDesktopDisplayMode(SDL_GetPrimaryDisplay()); dm != nullptr && dm->h > 1080)
                sh = std::min(2160, dm->h), sw = (sh * 16 + 8) / 9;
        mc_iniciar(crear_textura, sw, sh, g.sobre_capturas ? 1 : 0);
    }
#ifdef SCON4_SDL
    if (o->vivo) entrada_sdl_registrar_oyente(&OYENTE, OYENTE_ATAJOS);
    if (o->vivo) entrada_sdl_registrar_menu(&MENU); /* T7.21b (A): START / F10 en la pausa, F8 */
#endif
    g.rgba.resize(static_cast<size_t>(640) * 480 * 4);
    char tam[48] = "";
    if (o->oculta) std::snprintf(tam, sizeof tam, "; oculta: ImGui a %ux%u", g.tam_w, g.tam_h);
    std::fprintf(stderr, "scon4: ventana: interfaz sobre la imagen: capas %s%s; tarjetas del mando %s; pausa con imagen %s; fuente %s%s%s\n",
                 nombre_capas(capas()).c_str(), o->vivo ? " (F3/F4/F5 las cambian)" : "", tarjetas() ? "sí" : "no",
                 iz_pausa_imagen() ? "sí" : "no", g.fuente != nullptr ? g.fuente_ruta : "la de serie de ImGui",
                 g.sobre_capturas ? "; composiciones _sobre.png" : "", tam);
    /* RKO (13/11/26 20:56) — T7.24a (B) */
    std::fprintf(stderr, "scon4: ventana: franjas: %s%s%s (carpeta de marcos %s)\n", mc_activo() ? "marco «" : "negras",
                 mc_activo() ? (eo_opciones()->marco[0] ? eo_opciones()->marco : "serie") : "", mc_activo() ? "»" : "", eo_marcos_dir());
    return 0;
}

extern "C" void iz_frame(const GxTrad* tr, const GxMemView* mem, uint32_t logico, int32_t escena, int presentado) {
    if (!g.activa || ImGui::GetCurrentContext() == nullptr) return;
    if (!presentado && !g.op.oculta) return; /* minimizada: no se ve nada (con la oculta se dibuja: las pruebas lo componen) */
    const int64_t t0 = ac::reloj_ns();
#ifdef SCON4_SDL
    /* RKO (12/11/26 19:06) — T7.21b (C, a petición de A): con fuente «vivo», vs_cierre en CADA copia aunque las cajas estén apagadas (≈ 3 µs): así,
     * encenderlas en la pausa (menú o F3) las enseña ya sobre la imagen parada y el rastro sigue al día */
    if (vs_activo(capas() | (g.op.vivo ? static_cast<unsigned>(VISOR_CAPA_CAJAS) : 0u))) vs_cierre(tr, mem); /* en CADA copia mientras lo pida (A: guarda la instantánea de la imagen siguiente) */
    else vs_menu_cierre(mem); /* RKO (12/11/26 18:52) — T7.21b (C): sin cajas, solo el menú del juego (para los paneles sobre la imagen) */
#else
    (void)tr, (void)mem;
#endif
    mc_frame(tr, logico); /* RKO (13/11/26 20:56) — T7.24a (B): el estado de las bandas interiores (MENÚ ↔ escena), solo en los frames del juego */
    calcular_marco(g.m, 0, logico, escena);
    g.m.hud_estirado = tr != nullptr && tr->st.ancho_hud_estirado != 0; /* RKO (13/11/26 20:50) — T7.24a (A): de la imagen que se ve (sobre.h); la pausa los conserva */
    g.m.frame_menu = tr != nullptr && tr->st.ancho_frames_menu != 0;
    g.hay_marco = true;
    dibujar(g.m);
    g.n_frames++;
    g.us_frame += static_cast<uint64_t>((ac::reloj_ns() - t0) / 1000);
}

extern "C" void iz_pausa_dibujar(void) {
    if (!g.activa || ImGui::GetCurrentContext() == nullptr) return;
    calcular_marco(g.m, 1, g.hay_marco ? g.m.logico : 0, g.hay_marco ? g.m.escena : 0);
    g.hay_marco = true;
    dibujar(g.m);
}

extern "C" void iz_logico(void*) {
    if (!g.activa) return;
    const int64_t t0 = ac::reloj_ns();
    visor_leer(&g_vf);
#ifdef SCON4_SDL
    vp_logico(&g_vf);
#endif
    g.n_logicos++;
    g.us_logico += static_cast<uint64_t>((ac::reloj_ns() - t0) / 1000);
}

extern "C" unsigned iz_capas(void) { return capas(); }

extern "C" float sm_tarjetas_alto(const SobreMarco* m) {
    if (!g.activa || m == nullptr) return 0.f;
    const Disposicion d = disponer(*m);
    if (!d.hay) return 0.f;
    return m->win_h - d.y[d.filas - 1] + d.mg; /* del borde de abajo de la ventana al de arriba de la tarjeta más alta, más el margen */
}

extern "C" int iz_pausa_imagen(void) { return g.activa && g.op.vivo && (!g.op.oculta || g.pausa_forzada) ? 1 : 0; }

extern "C" int iz_sobre_capturas(void) { return g.activa && g.sobre_capturas ? 1 : 0; }

extern "C" int iz_tam_fingido(uint32_t* w, uint32_t* h) {
    if (!g.activa || !g.op.oculta) return 0;
    *w = g.tam_w, *h = g.tam_h;
    return 1;
}

extern "C" void iz_guardar_dibujos(uint32_t frame, int pausa) {
    if (!iz_sobre_capturas() || !g.hay_marco) return;
    SsDibujos* d = ss_guardar();
    if (d == nullptr) return;
    int k = 0;
    if (pausa) { /* T7.21b (A): la k-ésima composición de esta imagen parada */
        if (frame != g.comp_frame) g.comp_frame = frame, g.comp_k = 0;
        k = g.comp_k++;
    }
    g.guardados.push_back(Guardado{frame, pausa != 0, k, d, g.m});
}

extern "C" void iz_captura(uint32_t frame, int pausa, const uint8_t* gx, const char* dir, const char* base) {
    iz_captura_tam(frame, pausa, gx, 640, 480, dir, base);
}

/* RKO (13/11/26 07:34) — T7.22b (C): con el tamaño de la captura (la canónica 16:9 es de 853×480): el fondo del _sobre.png, a su tamaño */
extern "C" void iz_captura_tam(uint32_t frame, int pausa, const uint8_t* gx, uint32_t ancho, uint32_t alto, const char* dir, const char* base) {
    if (!iz_sobre_capturas() || gx == nullptr || ancho == 0 || alto == 0 || ancho > 8192 || alto > 8192) return;
    for (size_t i = 0; i < g.guardados.size(); i++) {
        Guardado& q = g.guardados[i];
        if (q.frame != frame || q.pausa != (pausa != 0)) continue;
        char ruta[4096];
        char suf[24] = "";
        if (pausa) std::snprintf(suf, sizeof suf, q.k ? "_pausa_m%02d" : "_pausa", q.k); /* T7.21b (A) */
        std::snprintf(ruta, sizeof ruta, "%s/%s_f%03u%s_sobre.png", dir, base, frame, suf);
        g.rgba.resize(static_cast<size_t>(ancho) * alto * 4);
        ss_gx_a_rgba_tam(gx, static_cast<int>(ancho), static_cast<int>(alto), g.rgba.data());
        const int rc = ss_componer_guardado_tam(q.d, &q.m, g.rgba.data(), static_cast<int>(ancho), static_cast<int>(alto), ruta);
        if (rc == 0) g.n_sobre++;
        std::fprintf(stderr, "scon4: ventana: composición del frame %u%s %s\n", frame, rc == 0 ? " →" : ": no se pudo escribir", ruta);
        ss_liberar(q.d);
        g.guardados.erase(g.guardados.begin() + static_cast<long>(i));
        return;
    }
}

/* RKO (12/11/26 18:48) — T7.21b (A): pruebas (SCON4_VENTANA_SOBRE_CAPTURAS): ¿ha cambiado el menú desde la última composición de pausa? Así
 * va_pausa vuelve a leer la copia guardada y sale otra composición de la misma imagen parada (_pausa_mKK_sobre.png) por cada paso
 * del menú. Sin composiciones pedidas, 0 siempre. */
extern "C" int iz_pausa_releer(void) {
    if (!iz_sobre_capturas()) return 0;
    const uint32_t v = em_cambios();
    if (v == g.menu_visto) return 0;
    g.menu_visto = v;
    return 1;
}

extern "C" void iz_cifras(uint32_t* frames, uint64_t* us_frame, uint32_t* logicos, uint64_t* us_logico) {
    *frames = g.n_frames, *us_frame = g.us_frame, *logicos = g.n_logicos, *us_logico = g.us_logico;
}

extern "C" struct ImFont* iz_fuente(void) { return g.fuente; }
extern "C" float iz_fuente_px(void) { return g.fuente != nullptr ? FUENTE_PX : 13.f; }

extern "C" void iz_terminar(void) {
    if (!g.activa) return;
    /* RKO (12/11/26 19:01) — T7.21b (A): cerrar la ventana con el menú abierto también lo cierra: se guarda lo cambiado (solo si cambió) */
    if (em_abierto() && eo_cambiado()) eo_guardar();
    mc_terminar(); /* RKO (13/11/26 20:56) — T7.24a (B) */
    /* el oyente de entrada_sdl se queda registrado: con g.activa = false ya no presenta ni cambia nada */
    for (Guardado& q : g.guardados) ss_liberar(q.d);
    g.guardados.clear();
    if (g.n_pausas || g.n_sobre)
        std::fprintf(stderr, "scon4: ventana: interfaz: %u imágenes de pausa, %u composiciones _sobre.png\n", g.n_pausas, g.n_sobre);
    g.activa = false;
    g.fuente = nullptr; /* RKO (12/11/26 07:31) — T7.21a (R): aurora_shutdown (después) destruye el contexto de ImGui y su atlas: que iz_fuente() no
                         * devuelva un ImFont* colgando */
}
