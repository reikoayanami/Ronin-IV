/* RKO (15/11/26 12:11) — T8.3b (B): el color temático de las ventanas del port (entreno.ini [interfaz] color; build/t83b/REGLAS.md). Lo leen el
 * menú F10 (entreno_menu.cpp: fondo, bordes, pestañas, fila seleccionada, casillas y deslizadores, acento) y, por estar dibujado dentro
 * de su ventana, el asistente de mandos (sus filas elegibles son Selectable: la «cabecera» de ImGui que empuja el menú).
 * NO lo leen los paneles del visor ni las tarjetas del mando, ni los colores con significado (cajas de la pestaña «Colores», el verde/
 * ámbar/rojo de estado del asistente, el índigo del mando dibujado): esos no cambian con el tema.
 *
 * `gris` = EXACTAMENTE el aspecto de antes de T8.3b: las constantes COL_* de entreno_menu.cpp (T7.21b) y, para lo que el menú no
 * pintaba a mano (casillas al pasar por encima, marca, deslizador, botones, Selectable, separador), los valores de
 * ImGui::StyleColorsDark de ImGui 1.91.9b (el estilo de serie: ni aurora ni el port lo cambian). El menú empuja esos mismos valores,
 * así que con `gris` la imagen sale idéntica. Los otros seis: la misma paleta oscura teñida del matiz; el texto sigue siendo claro
 * (blanco y el «tenue» de siempre) y el acento, un tono claro del color. Contraste (test_tema): ≥ 4,5:1 (WCAG, texto normal) del texto,
 * el tenue y el acento sobre el fondo y sobre la fila seleccionada, con la ventana al 90 % sobre negro y sobre gris medio, y del texto
 * blanco sobre pestañas, controles y la cabecera de ImGui.
 *
 * C++ estándar, sin ImGui (lo enlazan las pruebas). Los colores empacados (`uint32_t`) siguen el orden de IM_COL32 (R en el byte bajo,
 * A en el alto; el port no define IMGUI_USE_BGRA_PACKED_COLOR: el menú lo comprueba con un static_assert). */
#ifndef SCON4_GFX_TEMA_H
#define SCON4_GFX_TEMA_H

#include <cstdint>

enum class Tema : int { gris, azul, verde, amarillo, rojo, naranja, rosa };
constexpr int TEMA_NUM = 7;

/* un color de ImGui en flotantes (ImVec4) */
struct TemaColor {
    float r, g, b, a;
};

/* como IM_COL32(r, g, b, a) */
constexpr uint32_t tema_rgba8(unsigned r, unsigned g, unsigned b, unsigned a) {
    return (static_cast<uint32_t>(a) << 24) | (static_cast<uint32_t>(b) << 16) | (static_cast<uint32_t>(g) << 8) | static_cast<uint32_t>(r);
}

struct TemaColores {
    /* las constantes de entreno_menu.cpp (gris = idénticas) */
    uint32_t fondo;        /* COL_FONDO: el de la ventana (la A la pone SetNextWindowBgAlpha: 0,90) */
    uint32_t borde;        /* COL_BORDE */
    uint32_t sel;          /* COL_SEL: fondo de la fila seleccionada */
    uint32_t sel_borde;    /* COL_SEL_BORDE */
    TemaColor tenue;       /* COL_TENUE: descripciones, pie */
    TemaColor acento;      /* COL_ACENTO: la etiqueta de la fila seleccionada, la ayuda al editar un color */
    TemaColor pestana;     /* COL_PESTANA */
    TemaColor pestana_sel; /* COL_PESTANA_SEL */
    TemaColor control;     /* COL_CONTROL: ImGuiCol_FrameBg (casillas y deslizadores) */
    /* lo que antes salía del estilo de serie de ImGui (gris = StyleColorsDark) */
    TemaColor control_encima;  /* ImGuiCol_FrameBgHovered */
    TemaColor control_activo;  /* ImGuiCol_FrameBgActive */
    TemaColor marca;           /* ImGuiCol_CheckMark */
    TemaColor agarre;          /* ImGuiCol_SliderGrab */
    TemaColor agarre_activo;   /* ImGuiCol_SliderGrabActive */
    TemaColor boton;           /* ImGuiCol_Button (botones que no son pestañas: «restablecer»…) */
    TemaColor boton_encima;    /* ImGuiCol_ButtonHovered */
    TemaColor boton_activo;    /* ImGuiCol_ButtonActive */
    TemaColor cabecera;        /* ImGuiCol_Header (Selectable elegido: listas del asistente) */
    TemaColor cabecera_encima; /* ImGuiCol_HeaderHovered */
    TemaColor cabecera_activa; /* ImGuiCol_HeaderActive */
    TemaColor separador;       /* ImGuiCol_Separator */
};

/* los colores de un tema (fuera de rango → gris) */
const TemaColores& tema_colores(Tema t);
/* la clave del INI y de SCON4_VENTANA_TEMA: "gris", "azul", "verde", "amarillo", "rojo", "naranja", "rosa" */
const char* tema_clave(Tema t);
/* de la clave al tema (exacta, en minúsculas); false si no es ninguna */
bool tema_de_clave(const char* clave, Tema* t);

#endif
