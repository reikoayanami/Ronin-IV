/* RKO (05/11/26 14:39) — T7.13 (B): hsdview, el lado del HOST del spike de ADR 006 (docs/f7/imagen.md §4.2; contrato del
 * orquestador en port/src/hsdview/hsdv.h). Solo preset linux-gcc-ventana.
 *
 *   hsdview ISO [--modelo N] [--anim A] [--velocidad V] [--giro G] [--inclinacion I] [--distancia D] [--frames N] [--oculta]
 *               [--lote L --capturas DIR] [--base NOMBRE] [--escala K] [--datos DIR] [--dff F.dff] [--fifo-log F]
 *               [--sin-limite] [--asincrono] [--lista] [--cambio F:CLAVE=VALOR]...
 *
 * El lado del juego (scon4_hsdv, port/src/hsdview: la RAM de consola, el DOL, el SO del port, el cargador del juego y HSD) corre
 * en sus corrutinas y, al cerrar cada frame (la copia al XFB), llama a host() EN LA PILA DEL HOST con la FIFO de hardware del
 * frame y la vista de la RAM. host() hace lo que hará el bucle real de T7.14:
 *   1. eventos de la ventana y teclas (aurora_update; con --oculta solo se bombea SDL);
 *   2. empieza el frame de aurora (aurora_begin_frame, o a mano sin superficie con --oculta: aurora_comun.cpp);
 *   3. la FIFO entera por gxtrad → aurora::gx::fifo (como gx_backend_aurora): el registro de gxdec vive en un GxTrad que persiste
 *      entre frames, porque HSD no reenvía el estado que cree puesto (imagen.md §3.6);
 *   4. con --lote, una copia del EFB a textura para capturarlo (readback de aurora, como dffview: el EFB, sin ImGui);
 *   5. el panel de ImGui (lo dibuja aurora encima, en la superficie: no entra en el EFB ni en las capturas);
 *   6. aurora_end_frame: vacía la FIFO de aurora (drain: su hilo termina de leer la RAM de consola ANTES de que el juego siga y
 *      la cambie, imagen.md §3.5 punto 2) y presenta;
 *   7. el limitador de 59,94 Hz con el reloj del host (ventana.c), salvo en lote;
 *   8. la HsdvOrden del frame siguiente (modelo, animación, cámara o salir). Es lo ÚNICO que vuelve al juego: nada del host
 *      escribe en la RAM de consola ni en el tiempo virtual, así que con las mismas órdenes la FIFO de cada frame es la misma con
 *      ventana o sin ella (--fifo-log frente a hsdv-volcar).
 * aurora se inicia en la PRIMERA llamada (después de gmem_init, como scon4-core --ventana: la RAM de consola ocupa ya
 * 0x80000000 cuando Dawn y Mesa reservan) y se cierra en main, al volver hsdv_ejecutar (mismo hilo). Si la ventana no se puede
 * pintar (minimizada), el host espera dentro de la llamada: el juego queda parado, no corre sin dibujar.
 *
 *  ISO             G4NJDA o SG4JDA (se ofrecen solo los modelos del catálogo de su versión: el id del disco, 6 bytes en 0)
 *  --modelo N      índice del catálogo (hsdview --lista); por defecto, el primero de la versión
 *  --anim A        animación (-1 = reposo; por defecto -1); --velocidad V, frames de animación por frame (1)
 *  --giro G, --inclinacion I   cámara orbital en grados; --distancia D (0 = encuadre automático, por defecto)
 * RKO (05/11/26 14:48) — T7.13 (B): los números de frame de --frames, --lote y --cambio cuentan, como en hsdv-volcar, desde el PRIMER frame
 * que dibuja el modelo pedido (o dice por qué no: HsdvFrame.modelo ≥ 0 o error): antes llegan los frames de la inicialización de
 * main (los bucles de la tarjeta de memoria del arranque, unas 70 copias) y el host no puede pedir que se salga en ellos. Las
 * capturas y --fifo-log llevan el número absoluto (HsdvFrame.n = frame del .dff de --dff); el informe dice cuál fue el primero.
 *  --frames N      salir tras N frames del modelo
 *  --oculta        sin ventana visible (la de SDL se crea oculta y no se muestra nunca; ver aurora_comun.cpp). Pide --frames o
 *                  --lote: una ventana oculta no se puede cerrar
 *  --lote L        captura los frames L del modelo (desde 0: «0,30,60» o «0-120/30») y sale tras el último; sin limitador.
 *                  Necesita --capturas DIR: DIR/<base>_fNNN.png (NNN = HsdvFrame.n; base = hsdview, o --base), el EFB a 640×480 con
 *                  --escala 1, como dffview --lote y el FIFO Player de Dolphin (tools/oracle/img_cmp.py)
 *  --escala K      EFB de aurora de K × 640×480 (por defecto 1 con --lote u --oculta y 0, el de la ventana, si no)
 *  RKO (06/11/26 21:11) — T7.18 (A): --reduccion caja|punto, --nativa y --solo-nativa, como dffview (la captura canónica de 640×480
 *                  y la nativa; aurora_comun.cpp, «capturas»)
 *  --datos DIR     carpeta de datos de aurora (por defecto <carpeta del ejecutable>/hsdview-datos; nunca ~/.local/share)
 *  --dff F         el lado del juego vuelca la sesión entera en F (HsdvOpciones.volcado_dff: el FIFO Player de Dolphin la lee)
 *  --fifo-log F    una línea por frame «n bytes hash» (FNV-1a de 64 bits de HsdvFrame.fifo tal cual, como SCON4_GXFIFO_LOG)
 *  --sin-limite    sin el limitador de 59,94 Hz; --asincrono, sin GX_AURORA_SET_DRAWS_BLOCKING (como dffview)
 *  --lista         el catálogo y sale
 *  --cambio F:K=V  (diagnóstico, repetible) desde el frame F del modelo, la orden lleva K = V (modelo, anim, velocidad, paso, giro,
 *                  inclinacion, distancia): lo que haría el panel, pero fijado de antemano (ver leer_cambio)
 * Teclas (si ImGui no tiene el teclado): Esc o Q, salir; espacio, pausa de la animación (velocidad 0; el juego sigue dibujando y
 * la cámara se mueve); flechas, girar (←/→) e inclinar (↑/↓) la cámara; Re Pág/Av Pág, acercar y alejar. Ratón fuera del panel:
 * arrastrar con el botón izquierdo gira e inclina, la rueda acerca y aleja (con la distancia fija).
 *
 * POSIX/Linux como dffview (aurora_comun.cpp). El lado del juego no sabe nada de esto (C99, vale para Windows y la Vita). */
#include "aurora_comun.hpp"
#include "gxdec.h"
#include "gxtrad.h"
#include "hsdv.h"

#include <aurora/aurora.h>
#include <aurora/event.h>
#include <aurora/gfx.h>

#include "gx/fifo.hpp" /* interna de aurora (lib): la FIFO que lee su procesador de órdenes */

#include <SDL3/SDL_events.h>
#include <SDL3/SDL_filesystem.h>
#include <SDL3/SDL_keyboard.h>
#include <imgui.h>

#include <cerrno>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>

namespace {

/* ------------------------------------------------------------------ opciones ---- */
struct Opciones {
    const char* iso = nullptr;
    int modelo = -1; /* -1 = el primero de la versión */
    int anim = -1;
    float velocidad = 1.f, giro = 0.f, inclinacion = 0.f, distancia = 0.f;
    long frames = 0;
    bool oculta = false, sin_limite = false, asincrono = false, lista = false;
    const char* lote = nullptr;
    const char* capturas = nullptr;
    const char* base = "hsdview";
    float escala = -1.f; /* < 0 = por defecto (1 con --lote/--oculta, 0 si no) */
    ac::ModoCaptura modo{}; /* RKO (06/11/26 21:11) — T7.18 (A): --reduccion, --nativa, --solo-nativa */
    const char* datos = nullptr;
    const char* dff = nullptr;
    const char* fifo_log = nullptr;
    std::vector<std::string> cambios; /* --cambio F:CLAVE=VALOR (diagnóstico) */
};

/* --cambio F:CLAVE=VALOR: desde el frame F del modelo (contado como --lote), la orden lleva CLAVE = VALOR (modelo, anim, velocidad, paso,
 * giro, inclinacion, distancia). Se aplica al devolver la orden del frame F − 1, así que entra en el frame F como lo haría el
 * panel. Para probar sin ventana lo que el usuario hará con el panel (cambiar de modelo o de animación, girar), con las órdenes
 * fijadas de antemano: dos ejecuciones con los mismos --cambio dan la misma FIFO. */
struct Cambio {
    uint32_t frame;
    std::string clave;
    float valor;
};
bool leer_cambio(const char* t, Cambio& c) {
    char* fin = nullptr;
    const unsigned long f = std::strtoul(t, &fin, 10);
    if (fin == t || *fin != ':' || f == 0) return false;
    const char* igual = std::strchr(fin + 1, '=');
    if (!igual) return false;
    c.frame = (uint32_t)f;
    c.clave.assign(fin + 1, (size_t)(igual - (fin + 1)));
    char* fin2 = nullptr;
    c.valor = std::strtof(igual + 1, &fin2);
    static const char* const CLAVES[] = {"modelo", "anim", "velocidad", "paso", "giro", "inclinacion", "distancia"};
    bool clave = false;
    for (const char* k : CLAVES) clave |= c.clave == k;
    return clave && fin2 != igual + 1 && *fin2 == '\0';
}
void aplicar_cambio(HsdvOrden& o, const Cambio& c) {
    if (c.clave == "modelo") o.modelo = (int)c.valor;
    else if (c.clave == "anim") o.animacion = (int)c.valor;
    else if (c.clave == "velocidad") o.velocidad = c.valor;
    else if (c.clave == "paso") o.paso = (int)c.valor;
    else if (c.clave == "giro") o.giro = c.valor;
    else if (c.clave == "inclinacion") o.inclinacion = c.valor;
    else if (c.clave == "distancia") o.distancia = c.valor;
}

void uso(const char* p) {
    std::fprintf(stderr,
                 "uso: %s ISO [--modelo N] [--anim A] [--velocidad V] [--giro G] [--inclinacion I] [--distancia D]\n"
                 "        [--frames N] [--oculta] [--lote L --capturas DIR] [--base NOMBRE] [--escala K] [--datos DIR]\n"
                 "        [--dff F.dff] [--fifo-log F] [--sin-limite] [--asincrono] [--lista] [--cambio F:CLAVE=VALOR]...\n"
                 "        [--reduccion caja|punto] [--nativa | --solo-nativa]\n",
                 p);
}

/* versión del disco: el id de 6 bytes al principio de la ISO (1 = G4NJDA, 2 = SG4JDA, 0 = otra o ilegible: se ofrece todo) */
int version_iso(const char* ruta, char id[7]) {
    std::memset(id, 0, 7);
    FILE* f = std::fopen(ruta, "rb");
    if (!f) return 0;
    const size_t n = std::fread(id, 1, 6, f);
    std::fclose(f);
    if (n != 6) return 0;
    if (std::strcmp(id, "G4NJDA") == 0) return 1;
    if (std::strcmp(id, "SG4JDA") == 0) return 2;
    return 0;
}

uint64_t fnv1a64(const uint8_t* p, uint32_t n) { /* gxfifo_fnv1a64 (port/src/os/gxfifo.c), para --fifo-log */
    uint64_t h = 0xCBF29CE484222325ull;
    for (uint32_t i = 0; i < n; i++) h = (h ^ p[i]) * 0x100000001B3ull;
    return h;
}

/* ------------------------------------------------------------------ el host ---- */
constexpr uint32_t LOTE_MAX = 1u << 20; /* --lote: frames del juego, como mucho */

struct Medias { /* media móvil exponencial de lo que enseña el panel (ms) */
    double juego = 0, traducir = 0, aurora = 0, frame = 0;
    void sumar(double& m, double x) { m = m == 0 ? x : m * 0.95 + x * 0.05; }
};

struct Host {
    Opciones op;
    int version = 0;
    char id[7] = {};
    std::vector<int> ofrecidos; /* índices del catálogo de la versión de la ISO */
    GxTrad tr{};
    bool aurora_lista = false, fallo = false;
    HsdvOrden orden{};          /* la que se devuelve al juego */
    bool pausa = false;
    float vel_pausa = 1.f;      /* la velocidad de antes de la pausa */
    bool encuadre_auto = true;
    float dist_manual = 50.f;   /* la distancia de la cámara con el encuadre automático quitado */
    ac::Capturas cap;
    ac::Limitador lim;
    std::vector<uint8_t> lote;
    uint32_t lote_ultimo = 0;
    FILE* flog = nullptr;
    /* lo último que ha llegado (para el panel) */
    uint32_t n = 0, len = 0;
    int modelo = -1, animacion = -1, num_anim = 0;
    float anim_frame = 0, anim_fin = 0;
    std::string error;
    /* estadísticas */
    uint32_t frames = 0, frames_error = 0, err_frame = 0, err_pos = 0;
    int err_rc = 0, ult_rc = 0;
    uint64_t bytes = 0, ordenes = 0, dibujos = 0, vertices = 0;
    GxTradStats st{};
    uint32_t ult_dibujos = 0;
    int64_t t_vuelta = 0, t_llegada_ant = 0, t_ini = 0;
    double s_juego = 0, s_traducir = 0, s_aurora = 0; /* sumas (s) para el informe */
    Medias med;
    std::vector<Cambio> cambios; /* --cambio */
    bool empezado = false;       /* ya llegó el primer frame del modelo pedido (o su error) */
    uint32_t primero = 0;        /* su HsdvFrame.n */
};

void sumar(GxTradStats& a, const GxTradStats& b) {
    a.arrays += b.arrays, a.texobj += b.texobj, a.tlut += b.tlut, a.copias += b.copias;
    a.xf_reescritas += b.xf_reescritas, a.dibujos_recortados += b.dibujos_recortados;
    a.dibujos_quitados += b.dibujos_quitados, a.tlut_sin_ranura += b.tlut_sin_ranura, a.tex_fuera += b.tex_fuera;
    a.lod_corregidos += b.lod_corregidos, a.bytes_hash += b.bytes_hash;
}

const char* nombre_rc(int rc) {
    switch (rc) {
    case GXDEC_OK: return "bien";
    case GXDEC_ERR_OPCODE: return "opcode desconocido";
    case GXDEC_ERR_CORTA: return "orden cortada";
    case GXDEC_ERR_MEMORIA: return "fuera de la RAM";
    case GXDEC_ERR_DL_ANIDADA: return "DL anidada";
    default: return "?";
    }
}

float envolver(float g) { /* grados → (-180, 180] */
    g = std::fmod(g, 360.f);
    if (g > 180.f) g -= 360.f;
    if (g <= -180.f) g += 360.f;
    return g;
}

void poner_pausa(Host& h, bool p) {
    if (p == h.pausa) return;
    h.pausa = p;
    if (p) h.vel_pausa = h.orden.velocidad != 0.f ? h.orden.velocidad : 1.f, h.orden.velocidad = 0.f;
    else h.orden.velocidad = h.vel_pausa;
}

void poner_distancia(Host& h) { h.orden.distancia = h.encuadre_auto ? 0.f : h.dist_manual; }

/* Teclas y ratón fuera de ImGui (en la ventana visible; con --oculta no llega nada). Solo cambian h.orden. */
void eventos(Host& h, bool& salir) {
    const bool teclado = ImGui::GetCurrentContext() == nullptr || !ImGui::GetIO().WantCaptureKeyboard;
    for (const AuroraEvent* ev = ac::actualizar(h.op.oculta); ev && ev->type != AURORA_NONE; ++ev) {
        if (ev->type == AURORA_EXIT) salir = true;
        else if (teclado && ev->type == AURORA_SDL_EVENT && ev->sdl.type == SDL_EVENT_KEY_DOWN && !ev->sdl.key.repeat) {
            const SDL_Keycode k = ev->sdl.key.key;
            if (k == SDLK_ESCAPE || k == SDLK_Q) salir = true;
            else if (k == SDLK_SPACE) poner_pausa(h, !h.pausa);
        }
    }
    if (h.op.oculta || !teclado) return;
    const bool* tec = SDL_GetKeyboardState(nullptr); /* teclas mantenidas: giro continuo de 90°/s */
    if (tec == nullptr) return;
    if (tec[SDL_SCANCODE_LEFT]) h.orden.giro = envolver(h.orden.giro - 1.5f);
    if (tec[SDL_SCANCODE_RIGHT]) h.orden.giro = envolver(h.orden.giro + 1.5f);
    if (tec[SDL_SCANCODE_UP]) h.orden.inclinacion = std::fmin(h.orden.inclinacion + 1.f, 89.f);
    if (tec[SDL_SCANCODE_DOWN]) h.orden.inclinacion = std::fmax(h.orden.inclinacion - 1.f, -89.f);
    if (tec[SDL_SCANCODE_PAGEUP] || tec[SDL_SCANCODE_PAGEDOWN]) {
        h.encuadre_auto = false;
        h.dist_manual = std::fmax(1.f, h.dist_manual * (tec[SDL_SCANCODE_PAGEUP] ? 0.98f : 1.02f));
        poner_distancia(h);
    }
}

/* El panel (entre el empiece del frame de ImGui y aurora_end_frame). Solo cambia h.orden. */
void panel(Host& h) {
    ImGuiIO& io = ImGui::GetIO();
    if (!io.WantCaptureMouse && !h.op.oculta) { /* ratón sobre la imagen */
        if (io.MouseDown[0] && (io.MouseDelta.x != 0.f || io.MouseDelta.y != 0.f)) {
            h.orden.giro = envolver(h.orden.giro + io.MouseDelta.x * 0.5f);
            h.orden.inclinacion = std::fmax(-89.f, std::fmin(89.f, h.orden.inclinacion + io.MouseDelta.y * 0.5f));
        }
        if (io.MouseWheel != 0.f && !h.encuadre_auto) {
            h.dist_manual = std::fmax(1.f, h.dist_manual * std::pow(0.9f, io.MouseWheel));
            poner_distancia(h);
        }
    }
    ImGui::SetNextWindowPos(ImVec2(10, 10), ImGuiCond_FirstUseEver);
    ImGui::SetNextWindowSize(ImVec2(380, 0), ImGuiCond_FirstUseEver);
    if (!ImGui::Begin("hsdview")) {
        ImGui::End();
        return;
    }
    ImGui::Text("ISO %s%s", h.id[0] ? h.id : "?", h.version == 0 ? " (versión desconocida: todo el catálogo)" : "");
    if (ImGui::CollapsingHeader("Modelo", ImGuiTreeNodeFlags_DefaultOpen)) {
        const HsdvModelo* actual = hsdv_modelo(h.orden.modelo);
        if (ImGui::BeginCombo("##modelo", actual ? actual->nombre : "?")) {
            for (const int i : h.ofrecidos) {
                const HsdvModelo* m = hsdv_modelo(i);
                ImGui::PushID(i);
                if (ImGui::Selectable(m->nombre, i == h.orden.modelo) && i != h.orden.modelo) {
                    h.orden.modelo = i;
                    h.orden.animacion = -1; /* el modelo nuevo puede tener menos animaciones */
                }
                ImGui::PopID();
            }
            ImGui::EndCombo();
        }
        if (actual) ImGui::TextDisabled("%s · %s · índice %d", actual->fpk, actual->dat, actual->indice);
        if (!h.error.empty()) ImGui::TextColored(ImVec4(1.f, 0.35f, 0.3f, 1.f), "Error: %s", h.error.c_str());
        else if (h.modelo != h.orden.modelo) ImGui::TextDisabled("cargando...");
    }
    if (ImGui::CollapsingHeader("Animación", ImGuiTreeNodeFlags_DefaultOpen)) {
        char et[32];
        std::snprintf(et, sizeof et, h.orden.animacion < 0 ? "reposo" : "%d", h.orden.animacion);
        if (ImGui::BeginCombo("##anim", et)) {
            if (ImGui::Selectable("reposo", h.orden.animacion < 0)) h.orden.animacion = -1;
            for (int a = 0; a < h.num_anim; a++) {
                std::snprintf(et, sizeof et, "%d", a);
                if (ImGui::Selectable(et, a == h.orden.animacion)) h.orden.animacion = a;
            }
            ImGui::EndCombo();
        }
        ImGui::SameLine();
        ImGui::TextDisabled("%d animaciones", h.num_anim);
        bool pausa = h.pausa;
        if (ImGui::Checkbox("pausa (espacio)", &pausa)) poner_pausa(h, pausa);
        ImGui::SameLine();
        ImGui::BeginDisabled(!h.pausa);
        if (ImGui::Button("paso")) h.orden.paso = 1;
        ImGui::EndDisabled();
        if (!h.pausa) ImGui::SliderFloat("velocidad", &h.orden.velocidad, 0.05f, 4.f, "%.2f");
        else ImGui::SliderFloat("velocidad", &h.vel_pausa, 0.05f, 4.f, "%.2f");
        char prog[64];
        std::snprintf(prog, sizeof prog, "%.1f / %.1f", h.anim_frame, h.anim_fin);
        ImGui::ProgressBar(h.anim_fin > 0 ? h.anim_frame / h.anim_fin : 0.f, ImVec2(-1, 0), prog);
    }
    if (ImGui::CollapsingHeader("Cámara", ImGuiTreeNodeFlags_DefaultOpen)) {
        ImGui::SliderFloat("giro", &h.orden.giro, -180.f, 180.f, "%.1f°");
        ImGui::SliderFloat("inclinación", &h.orden.inclinacion, -89.f, 89.f, "%.1f°");
        if (ImGui::Checkbox("encuadre automático", &h.encuadre_auto)) poner_distancia(h);
        ImGui::BeginDisabled(h.encuadre_auto);
        if (ImGui::SliderFloat("distancia", &h.dist_manual, 1.f, 5000.f, "%.1f", ImGuiSliderFlags_Logarithmic)) poner_distancia(h);
        ImGui::EndDisabled();
        if (ImGui::Button("reiniciar cámara")) {
            h.orden.giro = 0.f, h.orden.inclinacion = 0.f, h.encuadre_auto = true;
            poner_distancia(h);
        }
    }
    if (ImGui::CollapsingHeader("Información", ImGuiTreeNodeFlags_DefaultOpen)) {
        if (h.empezado) ImGui::Text("frame %u (del modelo: %u) · FIFO %u bytes · %u dibujos", h.n, h.n - h.primero, h.len, h.ult_dibujos);
        else ImGui::Text("frame %u (inicialización) · FIFO %u bytes · %u dibujos", h.n, h.len, h.ult_dibujos);
        if (h.frames_error == 0) ImGui::Text("gxdec: 0 errores");
        else
            ImGui::TextColored(ImVec4(1.f, 0.35f, 0.3f, 1.f), "gxdec: %u frames con error; el primero, %s en el %u (+%u)",
                               h.frames_error, nombre_rc(h.err_rc), h.err_frame, h.err_pos);
        ImGui::Text("ms por frame: juego %.2f · traducir %.2f · aurora %.2f", h.med.juego, h.med.traducir, h.med.aurora);
        ImGui::Text("frame entero %.2f ms (%.2f fps)", h.med.frame, h.med.frame > 0 ? 1000.0 / h.med.frame : 0.0);
        ImGui::Text("aurora: %u avisos, %u errores", ac::g_avisos.n[LOG_WARNING], ac::g_avisos.n[LOG_ERROR]);
    }
    ImGui::End();
}

void host(const HsdvFrame* f, HsdvOrden* o, void* usuario) {
    Host& h = *static_cast<Host*>(usuario);
    const int64_t t_llegada = ac::reloj_ns();
    h.orden.paso = 0; /* el paso pedido ya se ha aplicado en este frame */
    bool salir = false;

    /* aurora, la primera vez (después de gmem_init: ver la cabecera) */
    if (!h.aurora_lista) {
        ac::Arranque arr;
        arr.prog = "hsdview", arr.app = "hsdview", arr.datos = h.op.datos, arr.datos_defecto = "hsdview-datos";
        arr.oculta = h.op.oculta, arr.escala = h.op.escala;
        if (!ac::iniciar(arr)) {
            h.fallo = true;
            *o = h.orden;
            o->salir = 1;
            return;
        }
        h.aurora_lista = true;
        h.t_ini = t_llegada;
        if (h.op.capturas) h.cap.describir(); /* RKO (06/11/26 21:11) — T7.18 (A) */
    }

    if (h.flog) {
        std::fprintf(h.flog, "%u %u %016llx\n", f->n, f->len, (unsigned long long)fnv1a64(f->fifo, f->len));
        std::fflush(h.flog);
    }
    h.n = f->n, h.len = f->len, h.modelo = f->modelo, h.animacion = f->animacion, h.num_anim = f->num_animaciones;
    h.anim_frame = f->anim_frame, h.anim_fin = f->anim_fin;
    if ((f->error ? f->error : "") != h.error) { /* cada error nuevo, una vez */
        h.error = f->error ? f->error : "";
        if (f->error) std::fprintf(stderr, "hsdview: frame %u, modelo %d: %s\n", f->n, h.orden.modelo, f->error);
    }

    /* eventos y el frame de aurora; con la ventana sin pintar (minimizada), se espera aquí con el juego parado */
    eventos(h, salir);
    while (!salir && !ac::empezar_frame(h.op.oculta)) {
        ac::dormir_ms(10);
        eventos(h, salir);
    }
    if (salir) { /* sin frame de aurora: no hace falta traducir nada más */
        *o = h.orden;
        o->salir = 1;
        return;
    }
    const int64_t t0 = ac::reloj_ns();
    if (!h.op.asincrono && h.frames == 0) {
        ac::aurora_sub(0x0042); /* GX_AURORA_SET_DRAWS_BLOCKING: ningún frame sin geometría mientras compila (dffview) */
        aurora::gx::fifo::write_u8(1);
    }
    const uint32_t ord0 = h.tr.es.dec.n_ordenes, dib0 = h.tr.es.dec.n_dibujos, vtx0 = h.tr.es.dec.n_vertices;
    const int rc = f->len ? gxtrad_frame(&h.tr, f->fifo, f->len, &f->mem) : GXDEC_OK;
    h.ult_rc = rc;
    if (rc != GXDEC_OK) {
        if (h.frames_error++ == 0) h.err_frame = f->n, h.err_rc = rc, h.err_pos = h.tr.es.dec.err_pos;
        if (h.frames_error <= 5) std::fprintf(stderr, "hsdview: frame %u: gxdec %d (%s) en +%u\n", f->n, rc, nombre_rc(rc), h.tr.es.dec.err_pos);
    }
    h.ordenes += h.tr.es.dec.n_ordenes - ord0, h.dibujos += h.tr.es.dec.n_dibujos - dib0, h.vertices += h.tr.es.dec.n_vertices - vtx0;
    h.ult_dibujos = h.tr.es.dec.n_dibujos - dib0;
    if (f->len) sumar(h.st, h.tr.st);
    h.bytes += f->len;
    const int64_t t1 = ac::reloj_ns();
    if (!h.empezado && (f->modelo >= 0 || f->error != nullptr)) h.empezado = true, h.primero = f->n; /* como hsdv-volcar */
    const uint32_t rel = h.empezado ? f->n - h.primero : UINT32_MAX; /* frame del modelo */
    if (h.op.capturas && rel < h.lote.size() && h.lote[rel]) h.cap.pedir(f->n, h.frames);
    panel(h);
    aurora_end_frame();
    const int64_t t2 = ac::reloj_ns();
    h.frames++;
    h.cap.sondear(false);

    /* tiempos: juego = desde que se le devolvió el control; traducir; aurora = empezar y terminar el frame */
    if (h.t_vuelta) {
        const double j = (t_llegada - h.t_vuelta) / 1e6;
        h.med.sumar(h.med.juego, j), h.s_juego += j / 1e3;
    }
    h.med.sumar(h.med.traducir, (t1 - t0) / 1e6), h.s_traducir += (t1 - t0) / 1e9;
    h.med.sumar(h.med.aurora, ((t0 - t_llegada) + (t2 - t1)) / 1e6), h.s_aurora += ((t0 - t_llegada) + (t2 - t1)) / 1e9;
    if (h.t_llegada_ant) h.med.sumar(h.med.frame, (t_llegada - h.t_llegada_ant) / 1e6);
    h.t_llegada_ant = t_llegada;

    if (!h.op.sin_limite) h.lim.esperar();
    for (const Cambio& c : h.cambios) /* --cambio: entra en el frame siguiente */
        if (h.empezado && c.frame == rel + 1) aplicar_cambio(h.orden, c);
    if (h.empezado && h.op.frames > 0 && rel + 1 >= (uint32_t)h.op.frames) salir = true;
    if (h.empezado && h.op.lote && rel >= h.lote_ultimo) salir = true;
    *o = h.orden;
    o->salir = salir ? 1 : 0;
    h.t_vuelta = ac::reloj_ns();
}

void informe(const Host& h, int rc_juego) {
    const double seg = h.t_vuelta > h.t_ini ? (h.t_vuelta - h.t_ini) / 1e9 : 0.0;
    std::printf("hsdview %s (%s): %u frames en %.2f s (%.2f fps); lado del juego rc=%d\n", h.op.iso, h.id[0] ? h.id : "?", h.frames,
                seg, seg > 0 ? h.frames / seg : 0.0, rc_juego);
    if (h.empezado) std::printf("  primer frame del modelo: n = %u (antes, la inicialización de main)\n", h.primero);
    std::printf("  FIFO: %llu bytes, %llu órdenes, %llu dibujos, %llu vértices\n", (unsigned long long)h.bytes,
                (unsigned long long)h.ordenes, (unsigned long long)h.dibujos, (unsigned long long)h.vertices);
    if (h.frames_error)
        std::printf("  errores de gxdec: %u frames; el primero, %d (%s) en el frame %u, +%u\n", h.frames_error, h.err_rc,
                    nombre_rc(h.err_rc), h.err_frame, h.err_pos);
    else
        std::printf("  errores de gxdec: 0\n");
    const GxTradStats& e = h.st;
    std::printf("  gxtrad: LOAD_ARRAYBASE %u, LOAD_TEXOBJ %u, LOAD_TLUT %u, copias %u, XF reescritas %u, dibujos recortados %u y "
                "quitados %u, TLUT sin ranura %u, texturas fuera %u, LOD corregidos %u, %.1f MB hasheados\n",
                e.arrays, e.texobj, e.tlut, e.copias, e.xf_reescritas, e.dibujos_recortados, e.dibujos_quitados, e.tlut_sin_ranura,
                e.tex_fuera, e.lod_corregidos, e.bytes_hash / 1e6);
    if (h.frames)
        std::printf("  coste medio por frame: juego %.2f ms, traducir %.2f ms, aurora (empezar y terminar el frame) %.2f ms\n",
                    h.frames > 1 ? h.s_juego * 1e3 / (h.frames - 1) : 0.0, h.s_traducir * 1e3 / h.frames, h.s_aurora * 1e3 / h.frames);
    if (!h.error.empty()) std::printf("  error del modelo (último frame): %s\n", h.error.c_str());
    ac::imprimir_avisos();
    if (h.op.capturas) std::printf("  capturas: %u escritas, %u perdidas\n", h.cap.ok, h.cap.mal);
    std::fflush(stdout);
}

} // namespace

int main(int argc, char** argv) {
    static Host h; /* GxTrad es grande: fuera de la pila */
    Opciones& op = h.op;
    for (int a = 1; a < argc; a++) {
        const std::string s = argv[a];
        auto sig = [&](const char* nombre) -> const char* {
            if (a + 1 >= argc) {
                std::fprintf(stderr, "hsdview: %s pide un valor\n", nombre);
                std::exit(2);
            }
            return argv[++a];
        };
        if (s == "--modelo") op.modelo = (int)std::strtol(sig("--modelo"), nullptr, 10);
        else if (s == "--anim") op.anim = (int)std::strtol(sig("--anim"), nullptr, 10);
        else if (s == "--velocidad") op.velocidad = std::strtof(sig("--velocidad"), nullptr);
        else if (s == "--giro") op.giro = std::strtof(sig("--giro"), nullptr);
        else if (s == "--inclinacion") op.inclinacion = std::strtof(sig("--inclinacion"), nullptr);
        else if (s == "--distancia") op.distancia = std::strtof(sig("--distancia"), nullptr);
        else if (s == "--frames") op.frames = std::strtol(sig("--frames"), nullptr, 10);
        else if (s == "--oculta") op.oculta = true;
        else if (s == "--lote") op.lote = sig("--lote");
        else if (s == "--capturas") op.capturas = sig("--capturas");
        else if (s == "--base") op.base = sig("--base");
        else if (s == "--escala") op.escala = std::strtof(sig("--escala"), nullptr);
        else if (s == "--reduccion") { /* RKO (06/11/26 21:11) — T7.18 (A) */
            const char* x = sig("--reduccion");
            if (!ac::leer_reduccion(x, op.modo.reduccion)) {
                std::fprintf(stderr, "hsdview: --reduccion %s: caja o punto\n", x);
                return 2;
            }
        }
        else if (s == "--nativa") ac::leer_nativa("1", op.modo);
        else if (s == "--solo-nativa") ac::leer_nativa("solo", op.modo);
        else if (s == "--datos") op.datos = sig("--datos");
        else if (s == "--dff") op.dff = sig("--dff");
        else if (s == "--fifo-log") op.fifo_log = sig("--fifo-log");
        else if (s == "--sin-limite") op.sin_limite = true;
        else if (s == "--asincrono") op.asincrono = true;
        else if (s == "--lista") op.lista = true;
        else if (s == "--cambio") op.cambios.emplace_back(sig("--cambio")); /* RKO (05/11/26 14:44) — T7.13 (B): diagnóstico */
        else if (s == "-h" || s == "--ayuda") {
            uso(argv[0]);
            return 0;
        } else if (!s.empty() && s[0] != '-' && !op.iso) op.iso = argv[a];
        else {
            std::fprintf(stderr, "hsdview: opción desconocida %s\n", argv[a]);
            uso(argv[0]);
            return 2;
        }
    }
    if (op.lista) {
        for (int i = 0; i < hsdv_num_modelos(); i++) {
            const HsdvModelo* m = hsdv_modelo(i);
            std::printf("%2d  %-28s %s  %s  índice %d  %s\n", i, m->nombre, m->fpk, m->dat, m->indice,
                        m->version == 0 ? "G4NJDA y SG4JDA" : m->version == 1 ? "solo G4NJDA" : "solo SG4JDA");
        }
        return 0;
    }
    if (!op.iso) {
        uso(argv[0]);
        return 2;
    }

    /* modelos de la versión de la ISO */
    h.version = version_iso(op.iso, h.id);
    for (int i = 0; i < hsdv_num_modelos(); i++) {
        const HsdvModelo* m = hsdv_modelo(i);
        if (m && (h.version == 0 || m->version == 0 || m->version == h.version)) h.ofrecidos.push_back(i);
    }
    if (h.ofrecidos.empty()) {
        std::fprintf(stderr, "hsdview: el catálogo no tiene modelos para %s\n", h.id[0] ? h.id : op.iso);
        return 2;
    }
    if (op.modelo < 0) op.modelo = h.ofrecidos[0];
    else {
        bool vale = false;
        for (const int i : h.ofrecidos) vale |= i == op.modelo;
        if (!vale) {
            std::fprintf(stderr, "hsdview: --modelo %d no está en el catálogo de %s (hsdview --lista)\n", op.modelo,
                         h.id[0] ? h.id : "esta ISO");
            return 2;
        }
    }

    /* lote: frames del juego, una pasada sin limitador; la ventana oculta solo con un final */
    if (op.lote) {
        if (!op.capturas) {
            std::fprintf(stderr, "hsdview: --lote necesita --capturas\n");
            return 2;
        }
        if (!ac::expandir_lote(op.lote, LOTE_MAX, h.lote, h.lote_ultimo)) {
            std::fprintf(stderr, "hsdview: --lote %s mal escrito (frames del modelo desde 0)\n", op.lote);
            return 2;
        }
        h.lote.resize(h.lote_ultimo + 1);
        op.sin_limite = true;
    }
    if (op.oculta && !op.lote && op.frames <= 0) {
        std::fprintf(stderr, "hsdview: --oculta pide --frames N o --lote L (una ventana oculta no se puede cerrar)\n");
        return 2;
    }
    for (const std::string& t : op.cambios) {
        Cambio c;
        if (!leer_cambio(t.c_str(), c)) {
            std::fprintf(stderr, "hsdview: --cambio %s: F:CLAVE=VALOR con F ≥ 1 y CLAVE modelo, anim, velocidad, paso, giro, "
                                 "inclinacion o distancia\n", t.c_str());
            return 2;
        }
        h.cambios.push_back(c);
    }
    if (op.escala < 0.f) op.escala = op.lote || op.oculta ? 1.f : 0.f;
    if (op.capturas && !SDL_CreateDirectory(op.capturas)) {
        std::fprintf(stderr, "hsdview: no puedo crear %s: %s\n", op.capturas, SDL_GetError());
        return 1;
    }
    h.cap.prog = "hsdview", h.cap.dir = op.capturas, h.cap.base = op.base;
    h.cap.modo = op.modo; /* RKO (06/11/26 21:11) — T7.18 (A) */
    if (op.fifo_log) {
        h.flog = std::fopen(op.fifo_log, "w");
        if (!h.flog) {
            std::fprintf(stderr, "hsdview: no puedo escribir %s: %s\n", op.fifo_log, std::strerror(errno));
            return 1;
        }
        std::fprintf(h.flog, "# RKO — hsdview --fifo-log (T7.13): n bytes hash (FNV-1a 64 de los bytes BE de HsdvFrame.fifo)\n");
    }

    gxtrad_iniciar(&h.tr, ac::sumidero, nullptr);
    h.orden.salir = 0;
    h.orden.modelo = op.modelo;
    h.orden.animacion = op.anim;
    h.orden.velocidad = op.velocidad;
    h.orden.paso = 0;
    h.orden.giro = op.giro;
    h.orden.inclinacion = op.inclinacion;
    h.orden.distancia = op.distancia;
    h.encuadre_auto = op.distancia <= 0.f;
    if (!h.encuadre_auto) h.dist_manual = op.distancia;
    if (op.velocidad == 0.f) h.pausa = true;
    std::fprintf(stderr, "hsdview: %s (%s), modelo %d «%s»%s\n", op.iso, h.id[0] ? h.id : "?", op.modelo, hsdv_modelo(op.modelo)->nombre,
                 op.oculta ? ", sin ventana visible" : "");

    HsdvOpciones hop{};
    hop.iso = op.iso;
    hop.volcado_dff = op.dff;
    const HsdvOrden inicial = h.orden;
    const int rc = hsdv_ejecutar(&hop, &inicial, host, &h);
    if (h.aurora_lista) {
        /* capturas que faltan: frames vacíos hasta que lleguen (como mucho 2 s), como dffview */
        for (int i = 0; i < 120 && !h.cap.pendientes.empty(); i++) {
            ac::actualizar(op.oculta);
            if (ac::empezar_frame(op.oculta)) aurora_end_frame();
            h.cap.sondear(false);
            ac::dormir_ms(16);
        }
        h.cap.sondear(true);
    }
    if (h.flog) std::fclose(h.flog);
    informe(h, rc);
    if (h.aurora_lista) aurora_shutdown();
    gxtrad_cerrar(&h.tr);
    if (rc != 0 || h.fallo) return 1;
    return h.frames_error ? 3 : 0;
}
