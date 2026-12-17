/* RKO (12/12/26 12:49) — T10.10 (F10, red local; ADR 009): las pantallas de la partida en red que se arranca desde el menú (ventana.h,
 * ventana_red_pantalla): la ESPERA mientras se conecta (el saludo, hasta 120 s; la tarjeta) con «Cancelar», y el AVISO cuando no se juega o
 * la partida termina (el motivo, los mensajes de la red) con «Aceptar». Un frame de la ventana por llamada (va_espera: eventos, la última
 * imagen si la hay y esto encima): quien espera la llama cada ~100 ms, y así Windows no marca la ventana como «No responde».
 * Los botones: el ratón (ImGui), el teclado (Esc / Intro) y el mando, leídos aquí con SDL (entrada_sdl aún no existe en la espera: arranca
 * con el juego). Solo flancos: un botón que ya estaba pulsado al aparecer la pantalla no cuenta hasta soltarlo. */
#include "ventana.h"
#include "ventana_aurora.h"
#include "sobre.h"
#include "textos.h"

#include <imgui.h>
#include <SDL3/SDL.h>

#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <cstring>

extern "C" void gos_host_call(void (*fn)(void*), void* arg);

namespace {

struct Mandos {
    bool iniciado = false;
    SDL_Gamepad* m[8] = {};
    int n = 0;
    bool antes_ok = true, antes_no = true; /* pulsados en el frame anterior (true al empezar: hay que soltar primero) */
} md;

void abrir_mandos() {
    if (!md.iniciado) {
        md.iniciado = SDL_InitSubSystem(SDL_INIT_GAMEPAD);
        if (!md.iniciado) return;
    }
    int n = 0;
    SDL_JoystickID* ids = SDL_GetGamepads(&n);
    /* T10.10 (sesión): SCON4_MANDO_SOLO=N, como entrada_sdl: solo el N-ésimo */
    const char* solo = std::getenv("SCON4_MANDO_SOLO");
    const int s = solo && *solo ? std::atoi(solo) : 0;
    for (int i = 0; ids && i < n && md.n < 8; i++) {
        if (s > 0 && i != s - 1) continue;
        bool ya = false;
        for (int k = 0; k < md.n; k++) ya |= SDL_GetGamepadID(md.m[k]) == ids[i];
        if (!ya)
            if (SDL_Gamepad* g = SDL_OpenGamepad(ids[i])) md.m[md.n++] = g;
    }
    SDL_free(ids);
}

/* ok: A (sur) o Intro; no: B (este) o Esc */
void leer_botones(bool& ok, bool& no) {
    abrir_mandos();
    SDL_UpdateGamepads();
    int nk = 0;
    const bool* k = SDL_GetKeyboardState(&nk);
    bool a = k && (k[SDL_SCANCODE_RETURN] || k[SDL_SCANCODE_KP_ENTER]), b = k && k[SDL_SCANCODE_ESCAPE];
    for (int i = 0; i < md.n; i++) {
        a |= SDL_GetGamepadButton(md.m[i], SDL_GAMEPAD_BUTTON_SOUTH);
        b |= SDL_GetGamepadButton(md.m[i], SDL_GAMEPAD_BUTTON_EAST);
    }
    ok = a && !md.antes_ok, no = b && !md.antes_no;
    md.antes_ok = a, md.antes_no = b;
}

struct Ctx {
    const VentanaRedPantalla* p;
    int pulsado;
};

void dibujar(void* arg) {
    Ctx& c = *static_cast<Ctx*>(arg);
    const VentanaRedPantalla& p = *c.p;
    bool ok = false, no = false;
    leer_botones(ok, no);
    if (p.tipo == 0 ? no : (ok || no)) c.pulsado = 1;

    const ImVec2 pant = ImGui::GetIO().DisplaySize;
    const float ui = std::max(1.f, pant.y / 480.f);
    ImFont* fuente = iz_fuente();
    const float px = fuente ? iz_fuente_px() : 13.f;
    ImGui::SetNextWindowPos(ImVec2(pant.x * 0.5f, pant.y * 0.5f), ImGuiCond_Always, ImVec2(0.5f, 0.5f));
    ImGui::SetNextWindowSize(ImVec2(std::min(440.f * ui, pant.x - 20.f), 0.f), ImGuiCond_Always);
    ImGui::SetNextWindowBgAlpha(0.92f);
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(12.f * ui, 10.f * ui));
    ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, ImVec2(6.f * ui, 5.f * ui));
    ImGui::PushStyleVar(ImGuiStyleVar_FramePadding, ImVec2(6.f * ui, 3.f * ui));
    ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding, 6.f * ui);
    if (fuente) ImGui::PushFont(fuente);
    const ImGuiWindowFlags f = ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoCollapse |
                               ImGuiWindowFlags_NoSavedSettings | ImGuiWindowFlags_NoNav | ImGuiWindowFlags_AlwaysAutoResize;
    const ImVec4 acento(1.f, 0.82f, 0.35f, 1.f), tenue(0.72f, 0.72f, 0.72f, 1.f);
    if (ImGui::Begin("###scon4_red", nullptr, f)) {
        char t[600];
        ImGui::SetWindowFontScale(18.f * ui / px);
        if (p.tipo == 0)
            ImGui::TextColored(acento, "%s", tx(p.fase == 2 ? TextoId::rp_tarjeta : p.fase == 1 ? TextoId::rp_conectando : TextoId::rp_esperando));
        else
            ImGui::TextColored(acento, "%s", tx(p.terminada ? TextoId::rp_terminada : TextoId::rp_no_se_juega));
        ImGui::SetWindowFontScale(13.f * ui / px);
        ImGui::Separator();
        ImGui::PushTextWrapPos(0.f);
        if (p.tipo == 0) {
            if (p.fase == 1) {
                std::snprintf(t, sizeof t, tx(TextoId::rp_otro_pc), p.ip ? p.ip : "");
                ImGui::TextUnformatted(t);
            } else {
                std::snprintf(t, sizeof t, tx(TextoId::rp_este_pc), p.ip && *p.ip ? p.ip : "?", p.puerto);
                ImGui::TextUnformatted(t);
                std::snprintf(t, sizeof t, tx(TextoId::rp_retardo), p.retardo);
                ImGui::TextUnformatted(t);
                ImGui::TextColored(tenue, "%s", tx(TextoId::rp_cortafuegos));
            }
            ImGui::Spacing();
            if (ImGui::Button(tx(TextoId::rp_cancelar))) c.pulsado = 1;
            ImGui::SetWindowFontScale(11.f * ui / px);
            ImGui::TextColored(tenue, "%s", tx(TextoId::rp_pie_cancelar));
        } else {
            ImGui::TextColored(tenue, "%s", tx(TextoId::rp_detalle));
            ImGui::SetWindowFontScale(11.f * ui / px);
            ImGui::TextUnformatted(p.detalle ? p.detalle : "");
            ImGui::SetWindowFontScale(13.f * ui / px);
            ImGui::Spacing();
            if (ImGui::Button(tx(TextoId::rp_aceptar))) c.pulsado = 1;
            ImGui::SetWindowFontScale(11.f * ui / px);
            ImGui::TextColored(tenue, "%s", tx(TextoId::rp_pie_aceptar));
        }
        ImGui::PopTextWrapPos();
    }
    ImGui::End();
    if (fuente) ImGui::PopFont();
    ImGui::PopStyleVar(4);
}

struct Llamada {
    Ctx c;
    int r;
};
void en_host(void* arg) {
    Llamada& l = *static_cast<Llamada*>(arg);
    l.r = va_espera(dibujar, &l.c);
}

} // namespace

extern "C" int ventana_red_pantalla(const VentanaRedPantalla* p, int en_juego) {
    if (p == nullptr || !ventana_activa()) return 0;
    Llamada l{{p, 0}, 0};
    if (en_juego) gos_host_call(en_host, &l);
    else en_host(&l);
    if (l.r != 0) return 2;
    return l.c.pulsado ? 1 : 0;
}

extern "C" void ventana_red_pantalla_fin(void) {
    for (int i = 0; i < md.n; i++) SDL_CloseGamepad(md.m[i]);
    md.n = 0;
    md.antes_ok = md.antes_no = true;
    if (md.iniciado) SDL_QuitSubSystem(SDL_INIT_GAMEPAD), md.iniciado = false;
}
