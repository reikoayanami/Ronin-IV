/* RKO (10/12/26 16:18) — T9.18a (B): app_b.c (C) no ve ImGui: aquí, soltar el contexto de ImGui de la pantalla de T9.17 (app_pantalla.cpp) y el atlas y el
 * programa del backend (ivgl_cerrar) antes de mv_iniciar, que crea los suyos (si no, dos contextos y el atlas viejo perdido en la VRAM). Solo la Vita. */
#if defined(__vita__)
#include "imgui.h"
#include "imgui_impl_vgl.h"

extern "C" void appb_imgui_soltar(void);
extern "C" void appb_imgui_soltar(void) {
    if (ImGui::GetCurrentContext() == NULL) return;
    ivgl_cerrar();
    ImGui::DestroyContext();
}

/* RKO (11/12/26 11:08) — T9.19 (C): el aviso del filtro de 1 contra 1, centrado en la lista de primer plano (dentro del frame de ImGui de mv_dibujar) */
extern "C" void appb_imgui_aviso(const char* txt);
extern "C" void appb_imgui_aviso(const char* txt) {
    ImDrawList* dl = ImGui::GetForegroundDrawList();
    const ImVec2 ds = ImGui::GetIO().DisplaySize, t = ImGui::CalcTextSize(txt);
    const ImVec2 p0((ds.x - t.x) * 0.5f - 24.0f, (ds.y - t.y) * 0.5f - 16.0f), p1((ds.x + t.x) * 0.5f + 24.0f, (ds.y + t.y) * 0.5f + 16.0f);
    dl->AddRectFilled(p0, p1, IM_COL32(0, 0, 0, 210), 8.0f);
    dl->AddRect(p0, p1, IM_COL32(255, 200, 60, 255), 8.0f, 0, 2.0f);
    dl->AddText(ImVec2(p0.x + 24.0f, p0.y + 16.0f), IM_COL32(255, 255, 255, 255), txt);
}
#else
typedef int app_b_imgui_solo_vita;
#endif
