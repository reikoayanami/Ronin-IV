/* RKO (10/12/26 13:59) — T9.17 (A): las pantallas de la app (app_pantalla.h). Una ventana fija de 960×544 sin marco; fuente de serie de ImGui (ProggyClean, Latín-1:
 * las tildes y la ñ) a 26 px (2×, nítida), como el menú de T9.16a. Solo la Vita. */
#if defined(__vita__)
#include "app_pantalla.h"

#include <stdio.h>
#include <string.h>

#include <vitaGL.h>

#include "imgui.h"
#include "imgui_impl_vgl.h"

int app_pantalla_iniciar(const char* vgl_md5, char* err, unsigned n) {
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO();
    io.IniFilename = NULL, io.LogFilename = NULL;
    io.DisplaySize = ImVec2(960.0f, 544.0f);
    io.MouseDrawCursor = false;
    {
        ImFontConfig fc;
        fc.SizePixels = 26.0f;
        fc.OversampleH = fc.OversampleV = 1;
        fc.PixelSnapH = true;
        io.Fonts->AddFontDefault(&fc);
    }
    ImGui::StyleColorsDark();
    ImGui::GetStyle().ScaleAllSizes(2.0f);
    ImGui::GetStyle().ItemSpacing.y = 4.0f; /* 26 + 4 px por línea: caben 18 */
    if (ivgl_iniciar(NULL, vgl_md5) != 0 || ivgl_fuente() != 0) {
        snprintf(err, n, "backend: %s", ivgl_st.error);
        return -1;
    }
    return 0;
}

static const ImVec4 VERDE(0.45f, 0.90f, 0.45f, 1.0f), ROJO(1.0f, 0.45f, 0.40f, 1.0f), AMARILLO(1.0f, 0.85f, 0.35f, 1.0f), GRIS(0.65f, 0.65f, 0.70f, 1.0f),
    AZUL(0.55f, 0.75f, 1.0f, 1.0f);

/* RKO (10/12/26 14:09) — T9.17 (A), e2: partir en líneas SOLO por los espacios (TextWrapped de ImGui 1.91 también corta tras «.» y «,»: partía «2.1.0»). La
 * primera línea mide ancho1 (lo que queda tras una etiqueta en la misma línea) y las demás, el ancho entero de la ventana. Una palabra más larga que la
 * línea sale entera (no se corta). */
static void partir(const ImVec4* col, const char* txt, float ancho1) {
    const float ancho = ImGui::GetContentRegionMax().x - ImGui::GetStyle().WindowPadding.x;
    char lin[512];
    size_t n = 0;
    const char* p = txt;
    float a = ancho1 > 0.0f ? ancho1 : ancho;
    while (*p) {
        const char* q = p;
        size_t k;
        while (*q == ' ') q++;
        while (*q && *q != ' ') q++;
        k = (size_t)(q - p);
        if (n > 0 && (n + k >= sizeof lin || ImGui::CalcTextSize(lin, lin + n).x + ImGui::CalcTextSize(p, q).x > a)) {
            lin[n] = 0;
            if (col) ImGui::TextColored(*col, "%s", lin);
            else ImGui::TextUnformatted(lin);
            n = 0, a = ancho;
            while (*p == ' ') p++; /* sin espacios al principio de la línea nueva */
            continue;
        }
        if (k >= sizeof lin) k = sizeof lin - 1;
        memcpy(lin + n, p, k), n += k;
        p = q;
    }
    lin[n] = 0;
    if (col) ImGui::TextColored(*col, "%s", lin);
    else ImGui::TextUnformatted(lin);
}

static void par(const char* etiqueta, const char* valor) {
    ImGui::TextColored(GRIS, "%s:", etiqueta);
    ImGui::SameLine();
    partir(NULL, valor, ImGui::GetContentRegionAvail().x);
}

void app_pantalla_frame(const AppVista* v) {
    const int L = v->idioma;
    const IsoBusqueda* b = v->b;
    const IsoCand* c = b->elegida >= 0 ? &b->cand[b->elegida] : NULL;
    char t[512];
    int i;
    ImGuiIO& io = ImGui::GetIO();
    io.DeltaTime = 1.0f / 60.0f;
    ImGui::NewFrame();
    ImGui::SetNextWindowPos(ImVec2(0, 0));
    ImGui::SetNextWindowSize(ImVec2(960, 544));
    ImGui::Begin("scon4", NULL, ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoSavedSettings | ImGuiWindowFlags_NoNav);
    ImGui::TextColored(AZUL, "%s", iso_txt(L, T_TITULO));
    ImGui::SameLine(960.0f - 16.0f - ImGui::CalcTextSize(v->version).x - 24.0f);
    ImGui::TextColored(GRIS, "%s", v->version);
    if (b->prueba) partir(&AMARILLO, iso_txt(L, T_MODO_PRUEBA), 0.0f);
    ImGui::Separator();
    switch (b->veredicto) {
    case ISO_V_ENCONTRADA:
        ImGui::TextColored(VERDE, "%s", iso_txt(L, T_ENCONTRADA));
        ImGui::Spacing();
        par(iso_txt(L, T_RUTA), c->ruta);
        par(iso_txt(L, T_VERSION_LBL), iso_txt(L, T_VERSION_210));
        ImGui::Spacing();
        partir(NULL, iso_txt(L, T_AUN_NO), 0.0f);
        break;
    case ISO_V_NO_ENCONTRADA:
        ImGui::TextColored(ROJO, "%s", iso_txt(L, T_NO_ENCONTRADA));
        partir(NULL, iso_txt(L, T_QUE_PONER), 0.0f);
        ImGui::TextColored(AMARILLO, "%s", b->prueba ? "  ux0:data/scon4/pruebas/iso/" : iso_txt(L, T_QUE_PONER2));
        ImGui::TextColored(GRIS, "%s", iso_txt(L, T_BUSQUE));
        for (i = 0; i < b->n_raices; i++) {
            iso_raiz_txt(L, &b->raiz[i], t, sizeof t);
            ImGui::Bullet();
            partir(NULL, t, ImGui::GetContentRegionAvail().x);
        }
        { /* RKO (10/12/26 14:24) — T9.17 (A), e3 (R3): otro juego y las que no se leen, cada una con su título */
            int g, hay;
            for (g = 0; g < 2; g++)
                for (i = 0, hay = 0; i < b->n_cand; i++) {
                    const IsoCand* o = &b->cand[i];
                    if ((o->estado == ISO_C_NO_LEE) != (g == 1)) continue;
                    if (!hay) ImGui::TextColored(GRIS, "%s", iso_txt(L, g ? T_NO_LEEN : T_IGNORADAS)), hay = 1;
                    iso_cand_txt(L, o, t, sizeof t);
                    ImGui::Bullet();
                    partir(NULL, t, ImGui::GetContentRegionAvail().x);
                }
        }
        break;
    case ISO_V_VERSION:
        ImGui::TextColored(ROJO, "%s", iso_txt(L, T_VERSION));
        ImGui::Spacing();
        par(iso_txt(L, T_RUTA), c->ruta);
        par(iso_txt(L, T_SHA1_LEIDO), c->sha1);
        par(iso_txt(L, T_SHA1_ESPERADO), ISO_SHA1_210);
        ImGui::Spacing();
        partir(NULL, iso_txt(L, T_VERSION_AYUDA), 0.0f);
        break;
    default:
        ImGui::TextColored(ROJO, "%s", iso_txt(L, T_DANADA));
        ImGui::Spacing();
        par(iso_txt(L, T_RUTA), c->ruta);
        snprintf(t, sizeof t, "%s (%llu bytes)", c->motivo, (unsigned long long)c->tam);
        par(iso_txt(L, T_MOTIVO), t);
        ImGui::Spacing();
        partir(NULL, iso_txt(L, T_DANADA_AYUDA), 0.0f);
        break;
    }
    if (v->aviso && v->aviso[0]) ImGui::TextColored(AMARILLO, "%s", v->aviso);
    /* abajo (RKO 10/12/26 14:09 — T9.17 (A), e2: tres líneas propias, nada se pisa): uma0/imc0 (discreto), la memoria y START a la derecha medido */
    {
        const float lh = ImGui::GetTextLineHeightWithSpacing(), pad = ImGui::GetStyle().WindowPadding.y;
        const char* st = iso_txt(L, T_START);
        ImGui::SetCursorPosY(544.0f - pad - 3.0f * lh - 6.0f);
        ImGui::Separator();
        t[0] = 0;
        for (i = 0; i < v->n_sondeo; i++) {
            char l[160];
            iso_sondeo_txt(L, &v->sondeo[i], l, sizeof l);
            snprintf(t + strlen(t), sizeof t - strlen(t), "%s%s", i ? "   " : "", l);
        }
        ImGui::SetWindowFontScale(0.75f); /* discreta: caben las dos en una línea */
        ImGui::TextColored(GRIS, "%s", t[0] ? t : " ");
        ImGui::SetWindowFontScale(1.0f);
        snprintf(t, sizeof t, "%s: %.1f MiB (+ newlib %u)", iso_txt(L, T_MEMORIA), v->libre_mib, v->monton_mib);
        ImGui::TextColored(GRIS, "%s", t);
        ImGui::SetCursorPosX(ImGui::GetContentRegionMax().x - ImGui::CalcTextSize(st).x);
        ImGui::TextColored(AMARILLO, "%s", st);
    }
    ImGui::End();
    ImGui::Render();
    glClearColor(0.06f, 0.07f, 0.10f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);
    ivgl_render();
}
#endif
