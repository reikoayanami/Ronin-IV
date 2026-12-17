/* RKO (10/12/26 08:02) — T9.16b (B): la pestaña «Mandos» del menú de la Vita (menu_vita_b.h; el modelo y el asistente, vita_mandos.h). Solo la Vita. */
#if defined(__vita__)
#include "menu_vita_b.h"

#include <stdio.h>
#include <string.h>

#include "imgui.h"
#include "imgui_internal.h" /* GImGui->NavId: la ayuda de la fila con el foco, como menu_vita.cpp */
extern "C" {
#include "vita_mandos.h"
}
#include "vita_opciones.h" /* RKO (10/12/26 10:42) — T9.16b (B) (R4): las líneas del pie (pendientes y aviso de entreno.ini), como menu_vita.cpp */

static uint64_t g_ahora_ms;

int mvb_entrada(uint32_t botones, uint64_t ahora_us) {
    g_ahora_ms = ahora_us / 1000u;
    if (!vm_asis_activo() && !vm_asis_tragando()) return 0;
    vm_asis_avanzar(botones, g_ahora_ms);
    return 1; /* también el frame en que acaba: el botón que lo acaba no llega a ImGui (vm_asis_tragando hasta soltarlo todo) */
}

void mvb_cerrado(void) { vm_asis_cancelar(); }

static bool con_foco(void) { return GImGui->NavId != 0 && GImGui->LastItemData.ID == GImGui->NavId; }

/* RKO (10/12/26 08:27) — T9.16b (B): COMPACTA (medido en el PC con ImGui sin dibujar, build/t916b/b/alto: a 26 px la pestaña tiene ≈ 6 líneas antes del pie
 * del menú; la 1.ª versión, a dos columnas, ocupaba 280 px y pisaba el pie): tres columnas (A B X / Y Z L / R + los dos botones) y el asistente en 4 líneas */
static const ImVec4 naranja(0.95f, 0.75f, 0.35f, 1), rojo(1.0f, 0.5f, 0.45f, 1), verde(0.55f, 0.85f, 0.55f, 1);

static void cuerpo(int* recien, const char** ayuda, float fx, char* foco, unsigned nfoco) {
    char txt[64];
    const float col = 300.0f * fx / 2.0f;
    if (vm_asis_activo()) {
        /* el asistente: nada enfocable (los botones son suyos) */
        const int a = vm_asis_accion(), paso = vm_asis_paso(), pasos = vm_asis_pasos();
        char hechos[200];
        size_t l = 0;
        if (vm_asis_fase() == VMA_REPOSO) ImGui::TextColored(naranja, "%s: suelta todos los botones...", vm_accion_nombre(a));
        else ImGui::TextColored(verde, "Pulsa el botón para  %s  (paso %d de %d)", vm_accion_nombre(a), paso + 1, pasos);
        /* lo elegido hasta ahora en este asistente, en una línea */
        hechos[0] = 0;
        for (int k = 0; k < paso && pasos > 1; k++) {
            const uint32_t m = vm_asis_provisional(k);
            int n = snprintf(hechos + l, sizeof hechos - l, "%s%s=", l ? "  " : "", vm_accion_nombre(k));
            if (n > 0) l += (size_t)n;
            for (int b = 0; b < VM_BOTONES && l < sizeof hechos; b++)
                if (m & (1u << b)) {
                    n = snprintf(hechos + l, sizeof hechos - l, "%s", vm_boton_nombre(b, 0));
                    if (n > 0) l += (size_t)n;
                    break; /* (con «todo» es uno; mantener puede dejar dos: basta el primero) */
                }
            if (l >= sizeof hechos) break;
        }
        if (hechos[0]) ImGui::TextUnformatted(hechos);
        else ImGui::TextDisabled("(nada elegido aún)");
        vm_botones_txt(a, 0, txt, sizeof txt);
        ImGui::TextDisabled("Select (al soltar): mantener %s   Start: cancelar", txt);
        if (vm_asis_mensaje()[0]) ImGui::TextColored(rojo, "%s", vm_asis_mensaje());
        *ayuda = pasos > 1 ? "Una acción tras otra; un botón no puede ser de dos acciones" : "Si el botón era de otra acción, se intercambian";
        snprintf(foco, nfoco, "asistente: %s %d/%d %s", vm_accion_nombre(a), paso + 1, pasos, vm_asis_fase() == VMA_REPOSO ? "reposo" : "armado");
        return;
    }
    /* la lista: tres columnas (A B X / Y Z L / R); Cruz (o el de confirmar) en una = asignar solo esa */
    for (int k = 0; k < VM_ACCIONES; k++) {
        const float x0 = (float)(k % 3) * col;
        ImGui::PushID(k);
        if (k % 3) ImGui::SameLine(x0);
        ImGui::AlignTextToFramePadding();
        ImGui::Text("%s", vm_accion_nombre(k));
        ImGui::SameLine(x0 + 40.0f * fx / 2.0f);
        vm_botones_txt(k, 0, txt, sizeof txt);
        if (*recien) ImGui::SetKeyboardFocusHere(), *recien = 0;
        if (ImGui::Button(txt, ImVec2(240.0f * fx / 2.0f, 0))) vm_asis_uno(k, g_ahora_ms);
        if (con_foco())
            *ayuda = vm_pstv() ? "Elegir y pulsar el botón (si era de otra acción, se intercambian). START = Start, fijo; cruceta y sticks, fijos"
                               : "Elegir y pulsar el botón, o tocar una esquina de arriba del panel trasero (si era de otra acción, se intercambian)",
            snprintf(foco, nfoco, "%s = %s", vm_accion_nombre(k), txt);
        ImGui::PopID();
    }
    /* en la fila de R: los dos botones */
    ImGui::SameLine(col);
    if (ImGui::Button("Asignar todo")) vm_asis_empezar(g_ahora_ms);
    if (con_foco()) *ayuda = "Las 7 acciones en orden (A, B, X, Y, Z, L, R), pulsando; Start cancela", snprintf(foco, nfoco, "Asignar todo");
    ImGui::SameLine(2.0f * col);
    if (ImGui::Button("Restablecer")) vm_restablecer();
    if (con_foco()) {
        static char ay[200];
        /* RKO (10/12/26 10:05) — T9.16b (B): el de serie de la Vita (decisión del usuario 09:54) */
        snprintf(ay, sizeof ay, "De serie: A Cruz, B Cuadrado, X Círculo, Y Triángulo, Z %s, L L1, R R1. En %s", vm_pstv() ? "R2" : "táctil trasero (esquinas de arriba)",
                 vm_ruta());
        *ayuda = ay, snprintf(foco, nfoco, "Restablecer mandos");
    }
    /* (lo fijo —START = Start, cruceta y sticks— va en la ayuda de abajo: la pestaña no cabe con más líneas sobre el pie del menú) */
    if (*ayuda == NULL) *ayuda = "START = Start (fijo). Cruceta y stick izq. = stick; stick der. = stick C";
}

/* RKO (10/12/26 10:42) — T9.16b (B) (R4 del revisor): la pestaña no pisa el pie. Abajo, fijos sobre el pie, el aviso de mandos.ini (con su alto
 * ya envuelto) y «Cambiado»; encima, la lista (o el asistente) en un hijo del alto que queda, desplazable con el foco: el mismo cálculo de
 * líneas del pie que el hijo «filas» de A en menu_vita.cpp (4 + pendientes + aviso de entreno.ini), NavFlattened. */
void mvb_mandos_dibujar(int* recien, const char** ayuda, float fx, char* foco, unsigned nfoco) {
    const ImGuiStyle& st = ImGui::GetStyle();
    const char* av = vm_asis_activo() ? "" : vm_aviso();
    const bool cambiado = !vm_asis_activo() && vm_cambiado();
    int pend = 0;
    for (int f = 0; f < VO_FILAS; f++) pend += vo_pendiente(f) != 0;
    const char* avo = vo_aviso();
    const float lin = 4.0f + (pend != 0) + (avo && avo[0]);
    ImGui::Spacing();
    float bajo = 0.0f; /* lo que va entre el hijo y el pie */
    if (av[0]) bajo += ImGui::CalcTextSize(av, NULL, false, ImGui::GetContentRegionAvail().x).y + st.ItemSpacing.y;
    if (cambiado) bajo += ImGui::GetTextLineHeightWithSpacing();
    float alto = ImGui::GetWindowHeight() - ImGui::GetTextLineHeightWithSpacing() * (lin + 0.2f) - ImGui::GetCursorPosY() - st.ItemSpacing.y - bajo;
    if (alto < 40.0f) alto = 40.0f;
    ImGui::BeginChild("mandos", ImVec2(0.0f, alto), ImGuiChildFlags_NavFlattened, ImGuiWindowFlags_NoScrollWithMouse);
    cuerpo(recien, ayuda, fx, foco, nfoco);
    ImGui::EndChild();
    ImGui::PushTextWrapPos(0.0f);
    if (av[0]) ImGui::TextColored(rojo, "%s", av);
    ImGui::PopTextWrapPos();
    if (cambiado) ImGui::TextColored(naranja, "Cambiado%s: se guarda al cerrar el menú", vm_es_defecto() ? " (de serie)" : "");
    /* (sin cambios, ninguna línea más: la ruta de mandos.ini sale en la ayuda de «Restablecer») */
}
#else
typedef int menu_vita_b_solo_vita;
#endif
