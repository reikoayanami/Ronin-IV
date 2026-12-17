/* RKO (08/12/26 15:54) — T9.16a (A): el menú propio de la Vita (menu_vita.h dice qué hace y cómo se maneja). Solo la Vita. */
#if defined(__vita__)
#include "menu_vita.h"

#include <stdio.h>
#include <string.h>

#include <psp2/apputil.h>
#include <psp2/ctrl.h>
#include <psp2/system_param.h>

#include "imgui.h"
#include "imgui_internal.h" /* GImGui->NavId y el texto del elemento con el foco (mv_foco, para el guion de pulsaciones) */
#include "imgui_impl_vgl.h"
extern "C" {
#include "plataforma.h"
}
#include "vita_opciones.h" /* el modelo de B */
#include "menu_vita_b.h"   /* RKO (10/12/26 08:03) — T9.16b (B): la pestaña Mandos */
extern "C" {
#include "vita_mandos.h"   /* RKO (10/12/26 08:03) — T9.16b (B): vm_botones_menu (con sceCtrl…Ext2, L1/R1 a 0x100/0x200) */
}

MvEstado mv_est;

static MvCfg g_cfg;
static char g_error[200];
static int g_iniciado;
static const uint32_t COMBO = SCE_CTRL_SELECT | SCE_CTRL_START;
static uint64_t g_combo_desde; /* 0 = Select+Start no están juntos */
static int g_combo_hecho;      /* ya abrió/cerró con esta pulsación: hasta soltar, nada */
static int g_bloqueo;          /* tras cerrar: nada al juego hasta soltar todo */
static uint32_t g_ant;         /* botones del frame anterior */
static int g_refoco_salir;     /* tras cerrar la confirmación */
static int g_recien;           /* recién abierto: el foco a la 1.ª opción */
static int g_cerrar;           /* lo pide la ventana (cancelar sin nada que cancelar) */
static int g_pest_ir = -1;     /* L1/R1: la pestaña a elegir en el frame siguiente */
static int g_pest_obj = -1;    /* y hasta que se vea: entonces el foco a su 1.ª opción */
static int g_pest_n, g_pest_act;
static char g_pest_nom[8][24];
static char g_foco[96];
static uint32_t g_cambios;
static int g_cerrado;
static bool g_popup_antes;     /* había una ventana emergente en el frame anterior */
/* RKO (08/12/26 17:49) — T9.16a (A): decisión del usuario (08/12/26): la fila de MSAA NO sale en el menú hasta medirlo (msaa del .ini se sigue leyendo y
 * aplicando al arrancar: vo_msaa_arranque; el código de la fila sigue: poner 0 para enseñarla) */
#define MV_OCULTAR_MSAA 1
/* RKO (08/12/26 16:33) — T9.16a (A), R5: Select o Start SOLOS se retienen MV_RETENER_US antes de llegar al juego (si en ese rato llega el otro es el combo y no llega
 * ninguno); soltados antes de tiempo sin combo, llegan como una pulsación de MV_PULSO_FRAMES frames */
#define MV_RETENER_US 150000u
#define MV_PULSO_FRAMES 2
static uint64_t g_solo_desde;  /* desde cuándo hay uno solo abajo (0 = ninguno) */
static uint32_t g_solo_bit;
static uint32_t g_pulso_bit;
static int g_pulso_n;

const char* mv_error(void) { return g_error; }
const char* mv_version(void) { return IMGUI_VERSION; }
int mv_abierto(void) { return mv_est.abierto; }
int mv_salir_pedido(void) { return mv_est.salir; }
const char* mv_foco(void) { return g_foco; }
const char* mv_pestana(void) { return g_pest_act >= 0 && g_pest_act < g_pest_n ? g_pest_nom[g_pest_act] : ""; }
uint32_t mv_cambios(void) {
    const uint32_t c = g_cambios;
    g_cambios = 0;
    return c;
}
int mv_cerrado(void) {
    const int c = g_cerrado;
    g_cerrado = 0;
    return c;
}

int mv_iniciar(const MvCfg* cfg) {
    int confirmar = cfg->confirmar;
    if (g_iniciado) return 0;
    /* RKO (08/12/26 16:33) — T9.16a (A), R6: todo el estado de un uso anterior (otro pase MN en la misma app) fuera */
    memset(&mv_est, 0, sizeof mv_est);
    g_combo_desde = 0, g_combo_hecho = g_bloqueo = g_refoco_salir = g_recien = g_cerrar = 0, g_ant = 0;
    g_pest_ir = g_pest_obj = -1, g_pest_n = g_pest_act = 0, g_foco[0] = 0, g_cambios = 0, g_cerrado = 0, g_popup_antes = false;
    g_solo_desde = 0, g_solo_bit = g_pulso_bit = 0, g_pulso_n = 0;
    g_cfg = *cfg;
    if (g_cfg.fuente_px <= 0) g_cfg.fuente_px = 26;
    if (g_cfg.mantener_ms <= 0) g_cfg.mantener_ms = 600;
    if (confirmar == 0) { /* la región: ✕ o ○ */
        SceAppUtilInitParam ip;
        SceAppUtilBootParam bp;
        int v = SCE_SYSTEM_PARAM_ENTER_BUTTON_CROSS;
        memset(&ip, 0, sizeof ip), memset(&bp, 0, sizeof bp);
        sceAppUtilInit(&ip, &bp); /* si ya estaba iniciada da error y no pasa nada */
        if (sceAppUtilSystemParamGetInt(SCE_SYSTEM_PARAM_ID_ENTER_BUTTON, &v) < 0) v = SCE_SYSTEM_PARAM_ENTER_BUTTON_CROSS;
        confirmar = v == SCE_SYSTEM_PARAM_ENTER_BUTTON_CIRCLE ? 2 : 1;
    }
    g_cfg.confirmar = confirmar;
    sceCtrlSetSamplingMode(SCE_CTRL_MODE_ANALOG);
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO();
    io.IniFilename = NULL, io.LogFilename = NULL; /* nada de ficheros de ImGui: las opciones son de B */
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableGamepad;
    io.BackendFlags |= ImGuiBackendFlags_HasGamepad;
    io.BackendPlatformName = "sceCtrl (SCON4)";
    io.ConfigNavSwapGamepadButtons = confirmar == 2; /* ○ confirma: ImGui cambia «activar» (FaceDown) por «cancelar» (FaceRight) */
    io.ConfigNavCursorVisibleAlways = true;
    io.DisplaySize = ImVec2(960.0f, 544.0f);
    io.MouseDrawCursor = false;
    { /* la fuente de serie (ProggyClean, de diseño a 13 px) a un múltiplo entero: nítida sin filtro. Latín-1 (las tildes y la ñ) */
        ImFontConfig fc;
        fc.SizePixels = (float)g_cfg.fuente_px;
        fc.OversampleH = fc.OversampleV = 1;
        fc.PixelSnapH = true;
        io.Fonts->AddFontDefault(&fc);
    }
    ImGui::StyleColorsDark();
    {
        ImGuiStyle& st = ImGui::GetStyle();
        st.ScaleAllSizes((float)g_cfg.fuente_px / 13.0f);
        st.WindowRounding = 6.0f, st.FrameRounding = 4.0f;
        st.Colors[ImGuiCol_WindowBg].w = 0.94f;
        st.Colors[ImGuiCol_ModalWindowDimBg] = ImVec4(0, 0, 0, 0.55f);
    }
    if (ivgl_iniciar(g_cfg.gxp_dir, g_cfg.vgl_md5) != 0 || ivgl_fuente() != 0) {
        snprintf(g_error, sizeof g_error, "backend: %s", ivgl_st.error);
        return -1;
    }
    g_iniciado = 1;
    return 0;
}

void mv_cerrar(void) {
    if (!g_iniciado) return;
    ivgl_cerrar();
    ImGui::DestroyContext();
    g_iniciado = 0;
}

static void abrir(int si) {
    if (si == mv_est.abierto) return;
    mv_est.abierto = si;
    if (si) mv_est.aperturas++, g_pest_ir = -1, g_recien = 1, ImGui::SetNavCursorVisible(true);
    else mv_est.cierres++, g_bloqueo = 1, g_cerrado = 1, mvb_cerrado(); /* RKO (10/12/26 08:03) — T9.16b (B): un asistente a medias se cancela */
}

/* los botones de sceCtrl a ImGui (con el menú abierto) */
static void a_imgui(uint32_t b, uint8_t lx, uint8_t ly) {
    ImGuiIO& io = ImGui::GetIO();
    static const struct { uint32_t bit; ImGuiKey k; } M[] = {
        {SCE_CTRL_UP, ImGuiKey_GamepadDpadUp},       {SCE_CTRL_DOWN, ImGuiKey_GamepadDpadDown}, {SCE_CTRL_LEFT, ImGuiKey_GamepadDpadLeft},
        {SCE_CTRL_RIGHT, ImGuiKey_GamepadDpadRight}, {SCE_CTRL_CROSS, ImGuiKey_GamepadFaceDown},  {SCE_CTRL_CIRCLE, ImGuiKey_GamepadFaceRight},
        {SCE_CTRL_TRIANGLE, ImGuiKey_GamepadFaceUp},
    };
    for (unsigned i = 0; i < sizeof M / sizeof M[0]; i++) io.AddKeyEvent(M[i].k, (b & M[i].bit) != 0);
    { /* el stick izquierdo, con zona muerta */
        const float x = ((float)lx - 128.0f) / 127.0f, y = ((float)ly - 128.0f) / 127.0f, dz = 0.35f;
        io.AddKeyAnalogEvent(ImGuiKey_GamepadLStickLeft, x < -dz, x < -dz ? -x : 0.0f);
        io.AddKeyAnalogEvent(ImGuiKey_GamepadLStickRight, x > dz, x > dz ? x : 0.0f);
        io.AddKeyAnalogEvent(ImGuiKey_GamepadLStickUp, y < -dz, y < -dz ? -y : 0.0f);
        io.AddKeyAnalogEvent(ImGuiKey_GamepadLStickDown, y > dz, y > dz ? y : 0.0f);
    }
    /* L1/R1: pestaña anterior/siguiente (a ImGui no van: serían «ajuste lento/rápido») */
    const uint32_t nuevo = b & ~g_ant;
    if (g_pest_n > 0 && (nuevo & SCE_CTRL_LTRIGGER)) g_pest_ir = g_pest_obj = MV_PEST_ANT(g_pest_act, g_pest_n); /* T9.18a (B): MV_PEST_* (menu_vita.h) */
    if (g_pest_n > 0 && (nuevo & SCE_CTRL_RTRIGGER)) g_pest_ir = g_pest_obj = MV_PEST_SIG(g_pest_act, g_pest_n);
}

uint32_t mv_entrada(uint32_t b, uint8_t lx, uint8_t ly, uint64_t ahora) {
    const uint64_t t0 = plat_us();
    uint32_t al_juego = b;
    if (!g_iniciado) return b;
    /* Select+Start */
    if ((b & COMBO) == COMBO) {
        if (!g_combo_desde) g_combo_desde = ahora ? ahora : 1;
        if (!g_combo_hecho && ahora - g_combo_desde >= (uint64_t)g_cfg.mantener_ms * 1000u) g_combo_hecho = 1, abrir(!mv_est.abierto);
        al_juego &= ~COMBO;
        g_solo_desde = 0, g_solo_bit = 0;
    } else {
        if (g_combo_desde && (b & COMBO)) al_juego &= ~COMBO; /* soltando: el que queda abajo no se cuela */
        else if (b & COMBO) { /* R5: uno solo abajo: retenido MV_RETENER_US por si llega el otro */
            if (!g_solo_desde || g_solo_bit != (b & COMBO)) g_solo_desde = ahora ? ahora : 1, g_solo_bit = b & COMBO;
            if (ahora - g_solo_desde < MV_RETENER_US) al_juego &= ~COMBO;
        } else if (g_solo_desde) { /* soltado: si no llegó a pasar al juego, una pulsación corta */
            if (ahora - g_solo_desde < MV_RETENER_US) g_pulso_bit = g_solo_bit, g_pulso_n = MV_PULSO_FRAMES;
            g_solo_desde = 0, g_solo_bit = 0;
        }
        if (!(b & COMBO)) g_combo_desde = 0, g_combo_hecho = 0;
    }
    if (g_pulso_n > 0) al_juego |= g_pulso_bit, g_pulso_n--;
    if (g_cerrar) g_cerrar = 0, abrir(0);
    if (mv_est.abierto) {
        /* mientras se mantiene el combo (para cerrar) ImGui no ve nada */
        /* RKO (10/12/26 08:03) — T9.16b (B): mientras el asistente de mandos espera un botón (o se suelta el último), los botones son suyos */
        const int asis = mvb_entrada(b, ahora);
        a_imgui(g_combo_desde || asis ? 0u : vm_botones_menu(b), lx, ly);
        al_juego = 0;
    } else if (g_bloqueo) {
        if ((b & ~VM_CTRL_TRASERO) == 0) g_bloqueo = 0; /* RKO (10/12/26 10:43) — T9.16b (B) (R3): un dedo apoyado en el panel trasero no bloquea */
        else al_juego = 0;
    }
    g_ant = vm_botones_menu(b); /* RKO (10/12/26 08:03) — T9.16b (B): en la convención de a_imgui (igual que b con sceCtrlPeekBufferPositive) */
    mv_est.us_entrada = (uint32_t)(plat_us() - t0);
    return al_juego;
}

/* el texto con el foco (para el .tsv del guion): el último elemento enviado con el NavId */
static void foco_apuntar(const char* txt) {
    ImGuiContext& gx = *GImGui;
    if (gx.NavId != 0 && gx.LastItemData.ID == gx.NavId) snprintf(g_foco, sizeof g_foco, "%s", txt);
}

static void ventana(void) {
    const float fx = (float)g_cfg.fuente_px / 13.0f;
    const char* conf = g_cfg.confirmar == 2 ? "Círculo" : "Cruz";
    const char* canc = g_cfg.confirmar == 2 ? "Cruz" : "Círculo";
    g_foco[0] = 0;
    ImGui::SetNextWindowPos(ImVec2(480.0f, 272.0f), ImGuiCond_Always, ImVec2(0.5f, 0.5f));
    ImGui::SetNextWindowSize(ImVec2(920.0f, 524.0f), ImGuiCond_Always);
    /* (solo Latín-1: la fuente de serie no tiene rayas largas ni «·» bonito) */
    ImGui::Begin("SCON4 - menú", NULL, ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoSavedSettings |
                                           ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoScrollWithMouse);
    /* «Salir del port», arriba del todo, con confirmación */
    if (g_refoco_salir) ImGui::SetKeyboardFocusHere(), g_refoco_salir = 0; /* vuelta de la confirmación con «No»: el foco otra vez aquí */
    if (ImGui::Button("Salir del port")) ImGui::OpenPopup("¿Salir?");
    foco_apuntar("Salir del port");
    ImGui::SetNextWindowPos(ImVec2(480.0f, 272.0f), ImGuiCond_Always, ImVec2(0.5f, 0.5f));
    if (ImGui::BeginPopupModal("¿Salir?", NULL, ImGuiWindowFlags_AlwaysAutoResize | ImGuiWindowFlags_NoMove)) {
        ImGui::TextUnformatted("¿Salir del port? Las opciones se guardan al salir.");
        ImGui::Spacing();
        if (ImGui::IsWindowAppearing()) ImGui::SetKeyboardFocusHere(); /* «No» con el foco al abrir */
        if (ImGui::Button("No, seguir", ImVec2(220.0f * fx / 2.0f, 0))) ImGui::CloseCurrentPopup(), g_refoco_salir = 1;
        foco_apuntar("No, seguir");
        ImGui::SameLine();
        if (ImGui::Button("Sí, salir", ImVec2(220.0f * fx / 2.0f, 0))) mv_est.salir = 1, ImGui::CloseCurrentPopup(), g_cerrar = 1;
        foco_apuntar("Sí, salir");
        { /* cancelar = «No» (una ventana modal de ImGui no se cierra sola con cancelar) */
            ImGuiContext& g = *GImGui;
            if (ImGui::IsKeyPressed(ImGuiKey_NavGamepadCancel, false)) ImGui::CloseCurrentPopup(), g_refoco_salir = 1;
        }
        ImGui::EndPopup();
    }
    ImGui::Separator();
    /* las pestañas y sus filas, del modelo de B */
    /* RKO (10/12/26 08:01) — T9.16b (B): los nombres, del modelo (Imagen, Sonido, Visor, Colores, Mandos) */
    const char* PEST[VO_PESTANAS];
    for (int k = 0; k < VO_PESTANAS; k++) PEST[k] = vo_pestana_nombre(k, 0);
    static const char* const CUANDO[3] = {"al momento", "al cerrar", "al relanzar"};
    static const ImVec4 C_CUANDO[3] = {ImVec4(0.55f, 0.85f, 0.55f, 1), ImVec4(0.55f, 0.75f, 0.95f, 1), ImVec4(0.95f, 0.75f, 0.35f, 1)};
    const int np = VO_PESTANAS;
    const char* ayuda = NULL;
    int pendientes = 0;
    g_pest_n = np;
    if (ImGui::BeginTabBar("pestanas", ImGuiTabBarFlags_NoTooltip)) {
        for (int k = 0; k < np; k++) { if (MV_PEST_OCULTA(k)) continue; /* RKO (10/12/26 16:19) — T9.18a (B): Visor y Colores ocultos en la app (MV_APP) */
            snprintf(g_pest_nom[k], sizeof g_pest_nom[k], "%s", PEST[k]);
            const bool ab = ImGui::BeginTabItem(PEST[k], NULL, g_pest_ir == k ? ImGuiTabItemFlags_SetSelected : 0);
            foco_apuntar(PEST[k]);
            if (ab) {
                int primero = 1;
                g_pest_act = k;
                if (g_pest_obj == k) g_recien = 1, g_pest_obj = -1; /* recién elegida con L1/R1: el foco a su 1.ª opción */
                ImGui::Spacing();
                /* RKO (10/12/26 10:27) — T9.16b (A): las filas genéricas en un hijo del alto que deja el pie (el mismo cálculo de `lineas` que abajo): si no
                 * caben (Colores, 7 filas, pisaba la ayuda en la e3), se desplaza con el foco. NavFlattened: el mando pasa del hijo a la ventana sin más.
                 * La pestaña Mandos (de B) va fuera, como estaba. */
                const bool hijo = k != VO_PEST_MANDOS;
                if (hijo) {
                    int pend = 0;
                    for (int f = 0; f < VO_FILAS; f++) pend += vo_pendiente(f) != 0;
                    const char* av = vo_aviso();
                    const float lin = 4.0f + (pend != 0) + (av && av[0]);
                    const float alto = ImGui::GetWindowHeight() - ImGui::GetTextLineHeightWithSpacing() * (lin + 0.2f) - ImGui::GetCursorPosY() -
                                       ImGui::GetStyle().ItemSpacing.y;
                    ImGui::BeginChild("filas", ImVec2(0.0f, alto > 40.0f ? alto : 40.0f), ImGuiChildFlags_NavFlattened, ImGuiWindowFlags_NoScrollWithMouse);
                    ImGui::PushStyleVar(ImGuiStyleVar_FramePadding, ImVec2(ImGui::GetStyle().FramePadding.x, 2.0f * fx)); /* filas más bajas */
                    ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, ImVec2(ImGui::GetStyle().ItemSpacing.x, 3.0f * fx));
                }
                for (int f = 0; f < VO_FILAS; f++) {
                    const VoFila* o = vo_fila(f);
                    char txt[64];
                    if (o == NULL || o->pestana != k) continue;
                    if (MV_OCULTAR_MSAA && f == VO_MSAA) continue; /* RKO (08/12/26 17:49) — T9.16a (A): decisión del usuario: oculto hasta medirlo */
                    if (vo_oculta(f)) continue; /* RKO (10/12/26 09:35) — T9.16b (B): decisión del usuario (AVISOS 09:19): ni panel ni historial en la Vita */
                    const int v = vo_valor(f);
                    ImGui::PushID(f);
                    ImGui::AlignTextToFramePadding();
                    ImGui::TextUnformatted(o->nombre[0]);
                    ImGui::SameLine(290.0f * fx / 2.0f);
                    ImGui::SetNextItemWidth(330.0f * fx / 2.0f);
                    if (primero && g_recien) ImGui::SetKeyboardFocusHere(), g_recien = 0; /* al abrir, el foco en la 1.ª opción (no en «Salir») */
                    primero = 0;
                    vo_valor_txt(f, v, 0, txt, sizeof txt);
                    if (ImGui::BeginCombo("##v", txt)) {
                        for (int j = 0; j < o->n; j++) {
                            char tj[64];
                            vo_valor_txt(f, j, 0, tj, sizeof tj);
                            ImGui::PushID(j);
                            if (ImGui::Selectable(tj, j == v) && j != v) {
                                if (vo_poner(f, j) == VO_AL_MOMENTO) vo_sonido_aplicar();
                                g_cambios++;
                            }
                            ImGui::PopID();
                            if (j == v) ImGui::SetItemDefaultFocus();
                            foco_apuntar(tj);
                        }
                        ImGui::EndCombo();
                    }
                    foco_apuntar(o->nombre[0]);
                    if (GImGui->NavId != 0 && GImGui->LastItemData.ID == GImGui->NavId) ayuda = o->ayuda[0]; /* la ayuda de la fila con el foco, abajo */
                    ImGui::SameLine(640.0f * fx / 2.0f);
                    ImGui::TextColored(C_CUANDO[o->cuando >= 0 && o->cuando < 3 ? o->cuando : 0], "%s%s", CUANDO[o->cuando >= 0 && o->cuando < 3 ? o->cuando : 0],
                                       vo_pendiente(f) ? " *" : "");
                    ImGui::PopID();
                }
                if (hijo) ImGui::PopStyleVar(2), ImGui::EndChild(); /* T9.16b (A) */
                if (k == VO_PEST_MANDOS) mvb_mandos_dibujar(&g_recien, &ayuda, fx, g_foco, sizeof g_foco); /* RKO (10/12/26 08:03) — T9.16b (B): menu_vita_b.cpp */
                ImGui::EndTabItem();
            }
        }
        ImGui::EndTabBar();
    }
    for (int f = 0; f < VO_FILAS; f++) pendientes += vo_pendiente(f) != 0;
    g_pest_ir = -1;
    /* abajo: lo pendiente y la ayuda */
    const char* aviso = vo_aviso();
    const int lineas = 4 + (pendientes != 0) + (aviso && aviso[0]);
    ImGui::SetCursorPosY(ImGui::GetWindowHeight() - ImGui::GetTextLineHeightWithSpacing() * ((float)lineas + 0.2f));
    ImGui::Separator();
    ImGui::PushTextWrapPos(0.0f);
    ImGui::TextUnformatted(ayuda ? ayuda : " "); /* dos líneas reservadas para la ayuda de la fila con el foco */
    ImGui::PopTextWrapPos();
    ImGui::SetCursorPosY(ImGui::GetWindowHeight() - ImGui::GetTextLineHeightWithSpacing() * ((float)lineas - 2.0f + 0.2f));
    if (pendientes) ImGui::TextColored(ImVec4(0.95f, 0.75f, 0.35f, 1), "* = cambiado, sin aplicar aún");
    if (aviso && aviso[0]) ImGui::TextColored(ImVec4(1.0f, 0.5f, 0.45f, 1), "%s", aviso);
    ImGui::TextDisabled("Se guarda en %s", vo_ruta());
    ImGui::TextDisabled("%s elegir  %s volver  L/R pestaña  Select+Start cerrar", conf, canc);
    /* cancelar sin nada abierto (ni combo ni ventana emergente) cierra el menú */
    {
        ImGuiContext& g = *GImGui; /* ImGuiKey_NavGamepadCancel lo usa */
        /* el cancelar que cierra un combo o la confirmación lo procesa ImGui en NewFrame, antes de esto: se mira si había algo abierto EN EL FRAME
         * ANTERIOR (si no, ese mismo cancelar cerraría también el menú) */
        const bool popup = ImGui::IsPopupOpen("", ImGuiPopupFlags_AnyPopupId);
        if (!popup && !g_popup_antes && ImGui::IsKeyPressed(ImGuiKey_NavGamepadCancel, false) && (g.NavWindow == NULL || g.NavWindow == ImGui::GetCurrentWindow()) &&
            !g.ActiveId)
            g_cerrar = 1;
        if (g_popup_antes && !popup && !mv_est.salir && g.NavId == 0) g_refoco_salir = 1; /* la confirmación cerrada con cancelar */
        g_popup_antes = popup;
    }
    ImGui::End();
}

/* RKO (10/12/26 08:05) — T9.16b (A): mv_sobre (menu_vita.h): lo de quien llama dentro del frame de ImGui, también con el menú cerrado (el visor) */
static void (*g_sobre)(void*);
static void* g_sobre_ud;
void mv_sobre(void (*fn)(void*), void* ud) { g_sobre = fn, g_sobre_ud = ud; }

void mv_dibujar(float dt) {
    if (!g_iniciado || (!mv_est.abierto && g_sobre == NULL)) return; /* T9.16b (A): + g_sobre */
    const uint64_t t0 = plat_us();
    ImGuiIO& io = ImGui::GetIO();
    io.DeltaTime = dt > 0.0f && dt < 1.0f ? dt : 1.0f / 60.0f;
    ImGui::NewFrame();
    if (g_sobre != NULL) g_sobre(g_sobre_ud); /* T9.16b (A): debajo del menú (en la lista de fondo de ImGui) */
    if (mv_est.abierto) ventana();            /* T9.16b (A): antes siempre (solo se llegaba aquí con el menú abierto) */
    ImGui::Render();
    const uint64_t t1 = plat_us();
    ivgl_render();
    mv_est.us_imgui = (uint32_t)(t1 - t0), mv_est.us_gl = (uint32_t)(plat_us() - t1);
    if (mv_est.salir) g_cerrar = 0, abrir(0); /* «Sí, salir»: cerrado YA (mv_cerrado = 1 en este frame: quien lo usa aplica y guarda antes de salir) */
    mv_est.listas = ivgl_st.listas, mv_est.comandos = ivgl_st.comandos, mv_est.vertices = ivgl_st.vertices, mv_est.indices = ivgl_st.indices;
}
#else
typedef int menu_vita_solo_vita;
#endif
