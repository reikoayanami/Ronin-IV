/* RKO (12/11/26 18:50) — T7.21b (A): el menú de entrenamiento (port/src/gfx/entreno_menu.cpp, em_*) sin juego, sin GPU y sin ventana: ImGui
 * hecho a mano (como test_visor_paneles) y el rasterizador por software (sobre_soft) para las muestras. Comprueba: cerrado no
 * hace nada ni pinta; abrir (START/F10) y abrir en Mandos (F8); la navegación con el mando (filas, valores, pestañas con LB/RB y
 * vuelta, colores canal a canal, restablecer); que la pestaña «Pantalla» no sale mientras eo_formato_disponible() es 0; que la
 * pestaña Mandos pasa la entrada al asistente en cada vuelta (con nav 0 también) y que mientras captura el menú ni cierra ni cambia
 * de pestaña; que cerrar guarda entreno.ini solo si algo cambió; em_cambios; y que la ventana cae centrada dentro de la imagen a
 * 1280×720 y a 960×720 (deja menu_<pestaña>_<tamaño>.png para mirarlas). El asistente (ea_*) es de pega: aquí no hay mandos.
 * Argumento: la carpeta de trabajo (SCON4_ENTRENO_INI apunta dentro: nunca ~/.config).
 * RKO (13/11/26 07:31) — T7.22b (C): con el 16:9 (eo_formato_disponible() = 1) la pestaña «Pantalla» SÍ sale (Visor, Colores, Mandos, Pantalla):
 * su fila cambia el formato, se guarda al cerrar, y con la imagen 16:9 (sin franjas) el panel compacto se puede cambiar.
 * RKO (13/11/26 20:53) — T7.24a (A): las filas nuevas de Pantalla: «Marcador» (centrado / estirado; deshabilitada con 4:3), «Franjas» (marco / negras)
 * y «Marco» (serie y los PNG de SCON4_MARCOS_DIR, en anillo; deshabilitada con negras); sm_hud con hud_estirado; se guardan al
 * cerrar. Muestras: menu_pantalla_marcador_*.png.
 * RKO (15/11/26 08:20) — T8.3 (B): la pestaña «Sonido», la última (Visor, Colores, Mandos, Pantalla, Sonido): volumen general y de la música de 5 en
 * 5 con topes 0 y 100, silencio y «sin hueco»; cada cambio llega al momento a la salida del host (au_* de pega que apuntan lo último
 * recibido) y se guarda al cerrar. Muestras: menu_sonido_*.png.
 * RKO (15/11/26 12:25) — T8.3b (A): la pestaña «Interfaz» (desde la sesión del usuario, tras Visor: Visor, Interfaz, Colores, Mandos, Pantalla, Sonido): «Idioma» (es ↔ en con cualquier toque; tx_idioma al
 * momento: el frame siguiente ya sale en inglés) y «Color de las ventanas» (los siete en anillo); se guardan al cerrar ([interfaz]). Las
 * cuentas de LB/RB que daban la vuelta suben en uno (hay una pestaña más). Una pasada por TODAS las pestañas y filas en inglés y otra
 * en español con el registro de texto de ImGui (LogToBuffer: lo que se dibuja con texto) → menu_en.txt / menu_es.txt; falla si el
 * inglés lleva letras del español (á, ñ, «»…: build/t83b/a/comprobar.py mira además las palabras), si el texto de una pestaña no
 * cambia con el idioma, o si una cadena inglesa del menú no cabe donde sí cabía la española (menu_anchos.tsv). Muestras: menu_*_en_*.png
 * y menu_interfaz_<color>_1280x720.png.
 * RKO (20/11/26 07:02) — T8.17 (C): Sonido con «Volumen de los efectos» (tras la música: au_volumen_efectos) y «Salida mono» (la última: au_salida_mono);
 * con el sonido apagado (au_abierta = 0, de pega) las filas no cambian, dicen «sonido apagado» y el pie lo explica; Interfaz con «Salir del
 * port» (la última): A arma, B desarma sin cerrar el menú, moverse desarma, A otra vez sale (el menú se cierra, guarda y em_salir_pedido = 1;
 * se prueba al final porque se queda pedido). Muestras: menu_sonido_apagado_1280x720.png, menu_salir_*_1280x720.png.
 * RKO (24/11/26 19:37) — T8.27 (A): «Salir del port» es ahora la FILA FIJA DE ARRIBA (en todas las pestañas; ya no está en Interfaz) y abrir con START/F10/el
 * toque de Back deja el foco en ella: tras abrir, abajo lleva a la primera fila; desde la primera, arriba vuelve a ella y desde la última, abajo
 * (las filas ya no dan la vuelta solas: las cuentas de «da la vuelta» suben en uno). EM_SALIR (Back+Start mantenidos) con el menú cerrado abre
 * la pregunta sola (sin pestañas; B, START o F10 dicen que no) y con él abierto arma la fila. Muestras: menu_salir_dialogo_*.png. La navegación
 * de verdad con un mando virtual y la pausa de entrada_sdl, en tests/test_menu_mando.cpp. */
#include "entreno.h"
#include "sobre.h"
#include "textos.h" /* T8.3b (A) */

#include <imgui.h>
#include <imgui_internal.h> /* T8.3b (A): GImGui->LogBuffer (el texto que se ha dibujado) */

#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>

#include <sys/stat.h>

static int fallos, pruebas;
#define OK(c, ...)                                                     \
    do {                                                               \
        pruebas++;                                                     \
        if (!(c)) {                                                    \
            fallos++;                                                  \
            std::fprintf(stderr, "FALLO %s:%d: ", __FILE__, __LINE__); \
            std::fprintf(stderr, __VA_ARGS__);                         \
            std::fputc('\n', stderr);                                  \
        }                                                              \
    } while (0)

/* ------------------------------------------------------------------ de pega: lo de interfaz.cpp (B de T7.21a) y el asistente (B) ---- */
static ImFont* g_fuente = nullptr;
extern "C" struct ImFont* iz_fuente(void) { return g_fuente; }
extern "C" float iz_fuente_px(void) { return g_fuente ? g_fuente->FontSize : 13.f; }

static int ea_llamadas, ea_dibujos, ea_capt;
static uint32_t ea_ult;
extern "C" void ea_dibujar(const SobreMarco*) {
    ea_dibujos++;
    ImGui::TextUnformatted("(asistente de pega)");
}
extern "C" int ea_nav(uint32_t nav) {
    ea_llamadas++;
    ea_ult = nav;
    return ea_capt; /* mientras «captura», todo es suyo */
}
extern "C" int ea_capturando(void) { return ea_capt; }
extern "C" uint32_t ea_cambios(void) { return 0; }

/* RKO (15/11/26 08:20) — T8.3 (B): de pega: la salida de sonido del host (audio/salida.h), lo último que recibe de em_sonido_aplicar */
static int au_g = -1, au_m = -1, au_sil = -1, au_hueco = -1, au_llamadas;
extern "C" void au_volumen(int general, int musica) { au_g = general, au_m = musica, au_llamadas++; }
extern "C" void au_silencio(int on) { au_sil = on; }
extern "C" void au_sin_hueco(int on) { au_hueco = on; }
/* RKO (20/11/26 07:02) — T8.17 (C): de pega: el volumen de los efectos, la salida mono y si la salida está abierta (las pone B en salida.c) */
static int au_fx = -1, au_mono = -1, au_abierta_v = 1;
extern "C" void au_volumen_efectos(int efectos) { au_fx = efectos; }
extern "C" void au_salida_mono(int on) { au_mono = on; }
extern "C" int au_abierta(void) { return au_abierta_v; }

namespace {

SobreMarco marco(float ww, float wh) {
    SobreMarco m{};
    m.win_w = ww, m.win_h = wh;
    m.img_h = std::min(wh, ww * 3.f / 4.f), m.img_w = m.img_h * 4.f / 3.f;
    m.img_x = (ww - m.img_w) * 0.5f, m.img_y = (wh - m.img_h) * 0.5f;
    m.ui = m.img_h / 480.f, m.pausado = 1, m.logico = 2400, m.escena = 6;
    return m;
}

std::vector<uint8_t> g_gris;

/* un frame de ImGui con el menú; devuelve el rectángulo de lo dibujado (x0, y0, x1, y1) y cuántos vértices */
int dibujar(const SobreMarco& m, float caja[4], const char* png = nullptr) {
    ImGuiIO& io = ImGui::GetIO();
    io.DisplaySize = ImVec2(m.win_w, m.win_h);
    io.DeltaTime = 1.f / 60.f;
    ImGui::NewFrame();
    em_dibujar(&m);
    ImGui::Render();
    const ImDrawData* dd = ImGui::GetDrawData();
    caja[0] = caja[1] = 1e9f, caja[2] = caja[3] = -1e9f;
    for (int l = 0; l < dd->CmdListsCount; l++)
        for (const ImDrawVert& v : dd->CmdLists[l]->VtxBuffer) {
            caja[0] = std::min(caja[0], v.pos.x), caja[1] = std::min(caja[1], v.pos.y);
            caja[2] = std::max(caja[2], v.pos.x), caja[3] = std::max(caja[3], v.pos.y);
        }
    if (png != nullptr) OK(ss_componer(&m, g_gris.data(), png) == 0, "no se escribe %s", png);
    return dd->TotalVtxCount;
}

std::string leer(const std::string& r) {
    std::string t;
    FILE* f = std::fopen(r.c_str(), "rb");
    if (!f) return "(no existe)";
    char b[4096];
    size_t n;
    while ((n = std::fread(b, 1, sizeof b, f)) > 0) t.append(b, n);
    std::fclose(f);
    return t;
}

void nav(uint32_t n, int veces = 1) {
    for (int i = 0; i < veces; i++) em_nav(n);
}

/* abrir o cerrar sin guardar nada distinto (para medir): START cierra (guarda si cambió) y abre */
void M_alternar() { em_nav(EM_ABRIR); }

/* RKO (15/11/26 12:25) — T8.3b (A): un frame con el registro de texto de ImGui: todo lo que se ha dibujado como texto (etiquetas, valores, botones,
 * pie), también lo que queda fuera por el desplazamiento */
std::string dibujar_texto(const SobreMarco& m, const char* png = nullptr) {
    ImGuiIO& io = ImGui::GetIO();
    io.DisplaySize = ImVec2(m.win_w, m.win_h);
    io.DeltaTime = 1.f / 60.f;
    ImGui::NewFrame();
    ImGui::LogToBuffer();
    em_dibujar(&m);
    std::string t = GImGui->LogBuffer.c_str();
    ImGui::LogFinish();
    ImGui::Render();
    if (png != nullptr) OK(ss_componer(&m, g_gris.data(), png) == 0, "no se escribe %s", png);
    return t;
}

/* letras y signos del español (UTF-8) que no deben salir en inglés; «» si no hay */
const char* marca_es(const std::string& t) {
    static const char* const M[] = {"\xc3\xa1", "\xc3\xa9", "\xc3\xad", "\xc3\xb3", "\xc3\xba", "\xc3\xb1", "\xc3\x81", "\xc3\x89",
                                    "\xc3\x8d", "\xc3\x93", "\xc3\x9a", "\xc3\x91", "\xc2\xbf", "\xc2\xa1", "\xc2\xab", "\xc2\xbb"};
    for (const char* m : M)
        if (t.find(m) != std::string::npos) return m;
    return "";
}

} // namespace

int main(int argc, char** argv) {
    if (argc < 2) {
        std::fprintf(stderr, "uso: test_entreno_menu DIR\n");
        return 2;
    }
    const std::string dir = argv[1];
    mkdir(dir.c_str(), 0777);
    const std::string ini = dir + "/entreno.ini";
    std::remove(ini.c_str()); /* el de una pasada anterior de esta prueba */
    setenv("SCON4_ENTRENO_INI", ini.c_str(), 1);
    unsetenv("SCON4_VENTANA_VISOR");
    unsetenv("SCON4_VENTANA_TARJETAS");
    unsetenv("SCON4_VENTANA_FORMATO"); /* T7.22b (C) */
    unsetenv("SCON4_VENTANA_IDIOMA"); /* T8.3b (A) */
    unsetenv("SCON4_VENTANA_TEMA");
    /* RKO (13/11/26 20:53) — T7.24a (A): la carpeta de marcos de la prueba (antes de eo_cargar: eo_marcos_dir la fija al primer uso tras cargar) */
    unsetenv("SCON4_VENTANA_MARCADOR");
    unsetenv("SCON4_VENTANA_FRANJAS");
    unsetenv("SCON4_VENTANA_MARCO");
    const std::string marcos = dir + "/marcos";
    mkdir(marcos.c_str(), 0777);
    for (const char* n : {"b.png", "a.png", "leeme.txt"}) {
        FILE* f = std::fopen((marcos + "/" + n).c_str(), "wb");
        if (f) std::fputs("x", f), std::fclose(f);
    }
    setenv("SCON4_MARCOS_DIR", marcos.c_str(), 1);
    OK(eo_cargar() == 0, "eo_cargar");

    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO();
    io.IniFilename = nullptr, io.LogFilename = nullptr;
    io.Fonts->AddFontDefault();
    for (const char* r : {"/usr/share/fonts/liberation/LiberationSans-Regular.ttf", "/usr/share/fonts/TTF/DejaVuSans.ttf",
                          "/usr/share/fonts/noto/NotoSans-Regular.ttf", "/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf"}) {
        struct stat st;
        if (stat(r, &st) == 0 && (g_fuente = io.Fonts->AddFontFromFileTTF(r, 30.f, nullptr, io.Fonts->GetGlyphRangesDefault())) != nullptr) {
            std::printf("entreno_menu: muestras con %s\n", r);
            break;
        }
    }
    unsigned char* atlas = nullptr;
    int aw = 0, ah = 0;
    io.Fonts->GetTexDataAsRGBA32(&atlas, &aw, &ah);
    io.Fonts->SetTexID((ImTextureID)1);
    io.BackendFlags |= ImGuiBackendFlags_RendererHasVtxOffset;
    g_gris.assign(640 * 480 * 4, 90);
    const SobreMarco m169 = marco(1280, 720), m43 = marco(960, 720);
    float c[4];

    /* 1) cerrado: no consume nada (salvo abrir) ni pinta */
    OK(!em_abierto(), "empieza abierto");
    for (uint32_t b = EM_ARRIBA; b <= EM_PESTANA_SIG; b <<= 1) OK(em_nav(b) == 0, "cerrado consume %u", b);
    OK(em_nav(0) == 0, "cerrado consume 0");
    OK(dibujar(m169, c) == 0, "cerrado pinta");
    const uint32_t c0 = em_cambios();

    /* 2) abrir (START / F10): Visor, primera fila; centrado dentro de la imagen */
    OK(em_nav(EM_ABRIR) == 1 && em_abierto(), "no abre");
    OK(em_cambios() == c0 + 1, "em_cambios no cuenta abrir");
    OK(dibujar(m169, c, (dir + "/menu_visor_1280x720.png").c_str()) > 0, "abierto no pinta");
    OK(c[0] >= m169.img_x - 1 && c[2] <= m169.img_x + m169.img_w + 1 && c[1] >= m169.img_y - 1 && c[3] <= m169.img_y + m169.img_h + 1,
       "fuera de la imagen: %.0f %.0f %.0f %.0f", c[0], c[1], c[2], c[3]);
    OK(std::fabs((c[0] + c[2]) * 0.5f - 640.f) < 3.f && std::fabs((c[1] + c[3]) * 0.5f - 360.f) < 3.f, "no está centrado: %.0f %.0f %.0f %.0f",
       c[0], c[1], c[2], c[3]);
    OK(dibujar(m43, c, (dir + "/menu_visor_960x720.png").c_str()) > 0 && c[0] >= -1 && c[2] <= 961 && c[1] >= -1 && c[3] <= 721,
       "960x720: fuera de la ventana");
    { /* RKO (24/11/26 19:37) — T8.27 (A): al abrir, el foco en «Salir del port» (arriba, con su ayuda en el pie y el atajo al lado); abajo, a la primera fila */
        const std::string t = dibujar_texto(m169);
        OK(t.find("Salir del port") != std::string::npos && t.find("Cierra el port") != std::string::npos && t.find("Back+Start") != std::string::npos,
           "al abrir, el foco no está en «Salir del port»:\n%s", t.c_str());
        nav(EM_ABAJO);
        const std::string t2 = dibujar_texto(m169);
        OK(t2.find("Cierra el port") == std::string::npos, "abajo desde «Salir del port» no va a las filas:\n%s", t2.c_str());
        dibujar(m43, c); /* (como antes: el último marco dibujado decide si hay franjas, y lo que sigue cuenta con 960×720) */
    }

    /* RKO (13/11/26 19:11) — T7.23 (A): filas nuevas; las de las capas van al FINAL de Visor (tras «compacto») y los colores tras «caja ocupada».
     * Quien añada filas sube estas cuentas (B: agarres). */
    constexpr int EXTRA_VISOR = 2;   /* proyectiles; agarres (T7.23, B) */
    constexpr int EXTRA_COLORES = 3; /* proyectil_golpea; agarre_rango y agarre_conecta (T7.23, B) */
    /* 3) filas y valores de Visor */
    const EntrenoOpciones* o = eo_opciones();
    nav(EM_ABAJO, 3); /* tarjetas */
    nav(EM_DER);
    OK(o->tarjetas == 1, "tarjetas auto → sí (%d)", o->tarjetas);
    nav(EM_DER);
    OK(o->tarjetas == 0, "sí → no");
    nav(EM_IZQ, 2);
    OK(o->tarjetas == -1, "no → sí → auto (%d)", o->tarjetas);
    nav(EM_ARRIBA, 3); /* cajas */
    nav(EM_ACEPTAR);
    OK(o->capas == 1, "A en «cajas» (%u)", o->capas);
    nav(EM_ABAJO); /* panel */
    nav(EM_DER);
    OK(o->capas == 3, "derecha en «panel» (%u)", o->capas);
    nav(EM_ARRIBA, 3 + EXTRA_VISOR); /* da la vuelta: «Salir del port» (T8.27, A), la última y, tras las nuevas (T7.23), compacto */
    nav(EM_ACEPTAR);
    OK(o->compacto_43 == 0, "la vuelta por arriba no llega a «compacto»");
    nav(EM_ARRIBA, 3); /* rastro (compacto → ocultar → acomp → frames → rastro: 4) */
    nav(EM_ARRIBA);
    nav(EM_ACEPTAR);
    OK(o->rastro == 1, "rastro");
    nav(EM_ABAJO); /* frames del rastro */
    nav(EM_DER, 25);
    OK(o->rastro_frames == 30, "frames del rastro, tope 30 (%d)", o->rastro_frames);
    nav(EM_IZQ, 40);
    OK(o->rastro_frames == 1, "frames del rastro, tope 1 (%d)", o->rastro_frames);
    nav(EM_DER, 5);
    OK(dibujar(m169, c, (dir + "/menu_visor_cambiado_1280x720.png").c_str()) > 0, "visor cambiado");

    /* 4) Colores (RB): relleno, color canal a canal, restablecer */
    nav(EM_PESTANA_SIG, 2); /* RKO (15/11/26 12:47) — T8.3b (orq): Visor → Interfaz → Colores (orden que pidió el usuario) */
    OK(dibujar(m169, c, (dir + "/menu_colores_1280x720.png").c_str()) > 0, "colores");
    dibujar(m43, c, (dir + "/menu_colores_960x720.png").c_str());
    nav(EM_ABAJO, 6 + EXTRA_COLORES); /* relleno */
    nav(EM_DER);
    OK(std::fabs(o->relleno_esferas - 0.16f) < 1e-4f, "relleno 0,11 + 0,05 = 0,16 (%.4f)", o->relleno_esferas);
    nav(EM_DER, 30);
    OK(o->relleno_esferas == 1.f, "relleno, tope 1");
    nav(EM_ABAJO); /* grosor */
    nav(EM_IZQ, 3);
    OK(std::fabs(o->grosor - 0.5f) < 1e-4f, "grosor, tope 0,5 (%.3f)", o->grosor);
    nav(EM_ARRIBA, 7 + EXTRA_COLORES); /* P1 */
    nav(EM_ACEPTAR); /* editar el color */
    nav(EM_DER, 2);
    OK(o->jugador[0].r == 64 + 16, "R + 16 (%d)", o->jugador[0].r);
    nav(EM_ABAJO);
    nav(EM_IZQ);
    OK(o->jugador[0].g == 191 - 8, "G - 8 (%d)", o->jugador[0].g);
    nav(EM_ARRIBA, 2); /* A (da la vuelta por arriba: R → A) */
    nav(EM_IZQ, 40);
    OK(o->jugador[0].a == 0, "A, tope 0 (%d)", o->jugador[0].a);
    OK(dibujar(m169, c, (dir + "/menu_colores_editando_1280x720.png").c_str()) > 0, "colores editando");
    nav(EM_VOLVER); /* termina de editar; el menú sigue abierto */
    OK(em_abierto(), "B al editar un color cierra el menú");
    nav(EM_ABAJO); /* P2: con el mando, izquierda/derecha no hace nada en un color sin editarlo */
    nav(EM_DER);
    OK(o->jugador[1].r == 140, "P2 cambia sin editar");
    nav(EM_ABAJO, 8 + EXTRA_COLORES); /* restablecer */
    nav(EM_ACEPTAR);
    EntrenoOpciones d;
    eo_por_defecto(&d);
    OK(std::memcmp(&o->jugador, &d.jugador, sizeof d.jugador) == 0 && o->relleno_esferas == d.relleno_esferas && o->grosor == d.grosor,
       "restablecer");
    OK(o->rastro == 1 && o->capas == 3, "restablecer toca lo que no es de colores");

    /* 5) Mandos (RB): el asistente recibe cada vuelta, también con nav 0; Pantalla no sale; RB da la vuelta a Visor */
    nav(EM_PESTANA_SIG);
    OK(dibujar(m169, c, (dir + "/menu_mandos_1280x720.png").c_str()) > 0 && ea_dibujos > 0, "mandos: no pinta el asistente");
    dibujar(m43, c, (dir + "/menu_mandos_960x720.png").c_str());
    const int ll = ea_llamadas;
    em_nav(0);
    em_nav(EM_ABAJO);
    OK(ea_llamadas == ll + 2 && ea_ult == EM_ABAJO, "el asistente no recibe cada vuelta");
    ea_capt = 1; /* «captura»: ni cerrar, ni cambiar de pestaña, ni F8 */
    nav(EM_VOLVER);
    nav(EM_ABRIR);
    nav(EM_PESTANA_SIG);
    nav(EM_ASIGNAR);
    OK(em_abierto(), "cierra mientras captura");
    ea_capt = 0;
    /* RKO (13/11/26 07:31) — T7.22b (C): tras Mandos, Pantalla (el formato: derecha, izquierda o A lo cambian); luego Visor */
    OK(eo_formato_disponible() == 1, "el 16:9 no está disponible");
    nav(EM_PESTANA_SIG);
    const int ll1 = ea_llamadas;
    em_nav(0);
    OK(ea_llamadas == ll1, "RB desde Mandos no sale de Mandos (¿falta Pantalla?)");
    OK(o->formato == 0, "el formato no empieza en 4:3");
    nav(EM_DER);
    OK(o->formato == 1, "derecha en «formato»: 4:3 → 16:9 (%d)", o->formato);
    OK(dibujar(m169, c, (dir + "/menu_pantalla_1280x720.png").c_str()) > 0, "pantalla");
    nav(EM_ACEPTAR);
    OK(o->formato == 0, "A en «formato»: 16:9 → 4:3");
    nav(EM_IZQ);
    OK(o->formato == 1, "izquierda en «formato»: 4:3 → 16:9");
    {   /* con la imagen 16:9 (una ventana 16:9 sin franjas): centrado, dentro de la imagen; y el compacto se puede cambiar */
        SobreMarco a = m169;
        a.img_x = 0.f, a.img_y = 0.f, a.img_w = 1280.f, a.img_h = 720.f;
        OK(sm_ancha(&a) && !sm_ancha(&m169) && !sm_ancha(&m43), "sm_ancha");
        float hx = 0.f, hw = 0.f;
        sm_hud(&a, &hx, &hw);
        OK(std::fabs(hx - 160.f) < 0.01f && std::fabs(hw - 960.f) < 0.01f, "sm_hud 16:9: %.1f %.1f", hx, hw);
        sm_hud(&m169, &hx, &hw);
        OK(hx == m169.img_x && hw == m169.img_w, "sm_hud 4:3");
        OK(dibujar(a, c, (dir + "/menu_pantalla_169_1280x720.png").c_str()) > 0, "pantalla 16:9");
        OK(std::fabs((c[0] + c[2]) * 0.5f - 640.f) < 3.f && std::fabs((c[1] + c[3]) * 0.5f - 360.f) < 3.f, "16:9: no está centrado");
        nav(EM_PESTANA_SIG, 2); /* Pantalla → Sonido (T8.3, B) → Visor (T8.3b: Interfaz va tras Visor) */
        nav(EM_ABAJO, 3);    /* de «frames del rastro» (6) a la última fila: compacto (sin franjas: se puede cambiar) */
        dibujar(a, c, (dir + "/menu_visor_169_1280x720.png").c_str()); /* (em_dibujar mira las franjas de ESTE marco) */
        nav(EM_ACEPTAR);
        OK(o->compacto_43 == 1, "16:9 sin franjas: el compacto no se puede cambiar (%d)", o->compacto_43);
        nav(EM_ACEPTAR);
        OK(o->compacto_43 == 0, "16:9: el compacto no vuelve");
        dibujar(m169, c); /* con franjas: deshabilitada */
        nav(EM_ACEPTAR);
        OK(o->compacto_43 == 0, "con franjas el compacto se cambia");
        nav(EM_ARRIBA, 3); /* vuelta a «frames del rastro» */
    }
    /* RKO (13/11/26 20:53) — T7.24a (A): Pantalla, filas nuevas (desde Visor, LB) */
    {
        SobreMarco a = m169; /* la imagen 16:9 en una ventana 16:9, frame de escena, HUD centrado */
        a.img_x = 0.f, a.img_y = 0.f, a.img_w = 1280.f, a.img_h = 720.f;
        float hx = 0.f, hw = 0.f;
        a.hud_estirado = 1;
        sm_hud(&a, &hx, &hw);
        OK(hx == 0.f && hw == 1280.f, "sm_hud con hud_estirado: %.1f %.1f", hx, hw);
        a.hud_estirado = 0;
        nav(EM_PESTANA_ANT, 2); /* Visor → Sonido (T8.3, B) → Pantalla (su fila seleccionada sigue en la primera, «formato») */
        OK(o->formato == 1 && o->marcador == 0 && o->franjas == 0 && std::strcmp(o->marco, "serie") == 0, "Pantalla no empieza como debe");
        nav(EM_ABAJO); /* marcador */
        nav(EM_DER);
        OK(o->marcador == 1, "derecha en «marcador»: centrado → estirado");
        OK(dibujar(a, c, (dir + "/menu_pantalla_marcador_al_seguir_1280x720.png").c_str()) > 0, "marcador (al seguir)");
        nav(EM_ACEPTAR);
        OK(o->marcador == 0, "A en «marcador»: estirado → centrado");
        nav(EM_IZQ);
        OK(o->marcador == 1, "izquierda en «marcador»: centrado → estirado");
        a.hud_estirado = 1; /* la imagen parada ya lo tiene: sin «al seguir» */
        OK(dibujar(a, c, (dir + "/menu_pantalla_marcador_1280x720.png").c_str()) > 0, "marcador");
        eo_mutables()->formato = 0; /* con 4:3 elegido, deshabilitada */
        nav(EM_DER);
        OK(o->marcador == 1, "«marcador» cambia con 4:3");
        OK(dibujar(m43, c, (dir + "/menu_pantalla_marcador_43_960x720.png").c_str()) > 0, "marcador 4:3");
        eo_mutables()->formato = 1;
        nav(EM_ABAJO); /* franjas */
        nav(EM_ABAJO); /* marco: con negras, deshabilitada */
        nav(EM_DER);
        OK(std::strcmp(o->marco, "serie") == 0, "«marco» cambia con franjas negras");
        OK(dibujar(a, c, (dir + "/menu_pantalla_marco_negras_1280x720.png").c_str()) > 0, "marco con negras");
        nav(EM_ARRIBA); /* franjas */
        nav(EM_DER);
        OK(o->franjas == 1, "derecha en «franjas»: negras → marco");
        nav(EM_ACEPTAR);
        OK(o->franjas == 0, "A en «franjas»: marco → negras");
        nav(EM_IZQ);
        OK(o->franjas == 1, "izquierda en «franjas»: negras → marco");
        nav(EM_ABAJO); /* marco: serie → a.png → b.png → serie (en anillo; leeme.txt no cuenta) */
        const char* const ANILLO[] = {"a.png", "b.png", "serie", "a.png"};
        for (const char* esperado : ANILLO) {
            nav(EM_DER);
            OK(std::strcmp(o->marco, esperado) == 0, "derecha en «marco»: %s (esperado %s)", o->marco, esperado);
        }
        nav(EM_IZQ, 2);
        OK(std::strcmp(o->marco, "b.png") == 0, "izquierda ×2 en «marco» desde a.png: %s", o->marco);
        nav(EM_ACEPTAR);
        OK(std::strcmp(o->marco, "serie") == 0, "A en «marco» desde b.png: %s", o->marco);
        std::memcpy(eo_mutables()->marco, "fantasma.png", 13); /* uno que no está en la carpeta: se ve («no está») y el siguiente es serie */
        OK(dibujar(a, c, (dir + "/menu_pantalla_marco_fantasma_1280x720.png").c_str()) > 0, "marco que no está");
        nav(EM_IZQ);
        OK(std::strcmp(o->marco, "serie") == 0, "desde uno que no está: %s", o->marco);
        nav(EM_IZQ);
        OK(std::strcmp(o->marco, "b.png") == 0, "izquierda desde serie: %s", o->marco);
        OK(dibujar(a, c, (dir + "/menu_pantalla_marco_1280x720.png").c_str()) > 0, "marco");
        nav(EM_ARRIBA, 3); /* vuelta a «formato» */
        nav(EM_PESTANA_SIG); /* Pantalla → Sonido */
    }
    /* RKO (15/11/26 08:20) — T8.3 (B): la pestaña Sonido (tras Pantalla): cada cambio, al momento a la salida del host */
    {
        OK(au_llamadas == 0, "el menú llama a au_volumen sin cambiar nada (%d)", au_llamadas);
        OK(o->vol_general == 100 && o->vol_musica == 100 && o->silencio == 0 && o->sin_hueco == 0, "Sonido no empieza en 100/100/no/no");
        OK(o->vol_efectos == 100 && o->mono == 0, "efectos y mono no empiezan en 100/no (%d %d)", o->vol_efectos, o->mono); /* T8.17 (C) */
        OK(dibujar(m169, c, (dir + "/menu_sonido_1280x720.png").c_str()) > 0, "sonido");
        dibujar(m43, c, (dir + "/menu_sonido_960x720.png").c_str());
        nav(EM_IZQ); /* volumen general */
        OK(o->vol_general == 95 && au_g == 95 && au_m == 100, "izquierda en «volumen general»: 95 (%d; au %d %d)", o->vol_general, au_g, au_m);
        nav(EM_DER, 3);
        OK(o->vol_general == 100 && au_g == 100, "volumen general, tope 100 (%d)", o->vol_general);
        nav(EM_IZQ, 30);
        OK(o->vol_general == 0 && au_g == 0, "volumen general, tope 0 (%d)", o->vol_general);
        nav(EM_DER, 8);
        nav(EM_ACEPTAR); /* A no cambia un volumen */
        OK(o->vol_general == 40 && au_g == 40, "volumen general 40 (%d)", o->vol_general);
        nav(EM_ABAJO); /* música */
        nav(EM_IZQ, 4);
        OK(o->vol_musica == 80 && au_m == 80 && au_g == 40, "volumen de la música 80 (%d; au %d %d)", o->vol_musica, au_g, au_m);
        nav(EM_ABAJO); /* T8.17 (C): efectos */
        nav(EM_IZQ, 3);
        OK(o->vol_efectos == 85 && au_fx == 85 && au_m == 80 && au_g == 40, "volumen de los efectos 85 (%d; au %d)", o->vol_efectos, au_fx);
        nav(EM_ACEPTAR); /* A no cambia un volumen */
        nav(EM_DER, 10);
        OK(o->vol_efectos == 100 && au_fx == 100, "volumen de los efectos, tope 100 (%d)", o->vol_efectos);
        nav(EM_IZQ, 6);
        OK(o->vol_efectos == 70 && au_fx == 70, "volumen de los efectos 70 (%d)", o->vol_efectos);
        { /* T8.17 (C): con el sonido apagado (au_abierta = 0) no cambia nada, lo dice al lado y el pie lo explica */
            au_abierta_v = 0;
            const int llamadas = au_llamadas;
            nav(EM_DER);
            nav(EM_ACEPTAR);
            OK(o->vol_efectos == 70 && au_fx == 70 && au_llamadas == llamadas, "con el sonido apagado cambia un volumen (%d)", o->vol_efectos);
            const std::string t = dibujar_texto(m169, (dir + "/menu_sonido_apagado_1280x720.png").c_str());
            OK(t.find("sonido apagado") != std::string::npos && t.find("SCON4_SONIDO=0") != std::string::npos,
               "con el sonido apagado la pestaña no lo dice:\n%s", t.c_str());
            au_abierta_v = 1;
            const std::string t2 = dibujar_texto(m169);
            OK(t2.find("sonido apagado") == std::string::npos && t2.find("Volumen de los efectos") != std::string::npos,
               "con el sonido encendido dice «sonido apagado» o falta la fila de los efectos:\n%s", t2.c_str());
        }
        nav(EM_ABAJO); /* silencio */
        nav(EM_ACEPTAR);
        OK(o->silencio == 1 && au_sil == 1, "A en «silencio»");
        OK(dibujar(m169, c, (dir + "/menu_sonido_silencio_1280x720.png").c_str()) > 0, "sonido con silencio");
        nav(EM_DER);
        OK(o->silencio == 0 && au_sil == 0, "derecha en «silencio»");
        nav(EM_IZQ);
        OK(o->silencio == 1 && au_sil == 1, "izquierda en «silencio»");
        nav(EM_ABAJO); /* sin hueco */
        nav(EM_DER);
        OK(o->sin_hueco == 1 && au_hueco == 1, "derecha en «sin hueco»");
        nav(EM_ACEPTAR);
        OK(o->sin_hueco == 0 && au_hueco == 0, "A en «sin hueco»");
        nav(EM_IZQ);
        OK(o->sin_hueco == 1 && au_hueco == 1, "izquierda en «sin hueco»");
        nav(EM_ABAJO); /* T8.17 (C): mono (la última) */
        OK(o->mono == 0, "mono no empieza en no");
        nav(EM_ACEPTAR);
        OK(o->mono == 1 && au_mono == 1, "A en «mono»");
        nav(EM_DER);
        OK(o->mono == 0 && au_mono == 0, "derecha en «mono»");
        nav(EM_IZQ);
        OK(o->mono == 1 && au_mono == 1, "izquierda en «mono»");
        nav(EM_ABAJO, 2); /* da la vuelta: «Salir del port» (T8.27, A) y volumen general */
        nav(EM_DER);
        OK(o->vol_general == 45, "la vuelta por abajo no llega a «volumen general» (%d)", o->vol_general);
        nav(EM_IZQ);
        au_g = au_m = au_sil = au_hueco = au_fx = au_mono = -1;
        em_sonido_aplicar(); /* lo que hace scon4-core al arrancar: todo, de una vez */
        OK(au_g == 40 && au_m == 80 && au_sil == 1 && au_hueco == 1 && au_fx == 70 && au_mono == 1, "em_sonido_aplicar: %d %d %d %d %d %d", au_g, au_m,
           au_sil, au_hueco, au_fx, au_mono);
        nav(EM_PESTANA_SIG, 2); /* Sonido → Visor → Interfaz (T8.3b: tras Visor) */
    }
    /* RKO (15/11/26 12:25) — T8.3b (A): la pestaña Interfaz (tras Visor desde la sesión del usuario): el idioma, al momento; el color, en anillo */
    {
        SobreMarco a = m169; /* la imagen 16:9 en una ventana 16:9 */
        a.img_x = 0.f, a.img_y = 0.f, a.img_w = 1280.f, a.img_h = 720.f;
        OK(o->idioma == 0 && o->tema == 0 && tx_idioma() == Idioma::es, "Interfaz no empieza en es y gris");
        std::string t = dibujar_texto(m169, (dir + "/menu_interfaz_1280x720.png").c_str());
        OK(t.find("Interfaz") != std::string::npos && t.find("Idioma") != std::string::npos && t.find("Espa\xc3\xb1ol") != std::string::npos &&
               t.find("Color de las ventanas") != std::string::npos && t.find("gris") != std::string::npos && t.find("Entrenamiento") != std::string::npos,
           "Interfaz en es:\n%s", t.c_str());
        nav(EM_DER); /* idioma: es → en, y el frame siguiente ya en inglés */
        OK(o->idioma == 1 && tx_idioma() == Idioma::en, "derecha en «idioma»: es → en (%d)", o->idioma);
        t = dibujar_texto(m169, (dir + "/menu_interfaz_en_1280x720.png").c_str());
        OK(t.find("Interface") != std::string::npos && t.find("Language") != std::string::npos && t.find("English") != std::string::npos &&
               t.find("Window color") != std::string::npos && t.find("gray") != std::string::npos && t.find("Training") != std::string::npos &&
               t.find("Overlay") != std::string::npos && t.find("Entrenamiento") == std::string::npos && *marca_es(t) == 0,
           "Interfaz en en:\n%s", t.c_str());
        nav(EM_ACEPTAR);
        OK(o->idioma == 0 && tx_idioma() == Idioma::es, "A en «idioma»: en → es");
        nav(EM_IZQ);
        OK(o->idioma == 1 && tx_idioma() == Idioma::en, "izquierda en «idioma»: es → en");
        nav(EM_ABAJO); /* color */
        nav(EM_DER);
        OK(o->tema == 1, "derecha en «color»: gris → azul (%d)", o->tema);
        nav(EM_IZQ, 2);
        OK(o->tema == 6, "izquierda ×2 en «color»: azul → gris → rosa (%d)", o->tema);
        nav(EM_ACEPTAR);
        OK(o->tema == 0, "A en «color»: rosa → gris (%d)", o->tema);
        static const char* const NOMBRE_EN[EO_TEMAS] = {"gray", "blue", "green", "yellow", "red", "orange", "pink"};
        for (int k = 0; k < EO_TEMAS; k++) { /* los siete (en inglés; B pinta los colores) */
            OK(o->tema == k, "el anillo de colores no pasa por %d (%d)", k, o->tema);
            t = dibujar_texto(a, (dir + "/menu_interfaz_" + eo_tema_nombre(k) + "_1280x720.png").c_str());
            OK(t.find(NOMBRE_EN[k]) != std::string::npos, "color %d: no dice «%s»", k, NOMBRE_EN[k]);
            nav(EM_DER);
        }
        OK(o->tema == 0, "siete colores y vuelta a gris (%d)", o->tema);
        { /* RKO (20/11/26 07:02) — T8.17 (C): «Salir del port» (la última fila): armar y desarmar; salir de verdad, al final. T8.27 (A): desde la última
           * fila de Interfaz, abajo va a la fila fija de arriba; lo demás, igual */
            /* (aquí la interfaz está en inglés: la fila «idioma» quedó en en; las comprobaciones en español, al final, y se deja como estaba) */
            nav(EM_ABAJO);
            std::string t = dibujar_texto(m169, (dir + "/menu_salir_en_1280x720.png").c_str());
            OK(t.find("Quit the port") != std::string::npos && t.find("Closes the port") != std::string::npos && t.find("Are you sure?") == std::string::npos,
               "Salir sin armar:\n%s", t.c_str());
            nav(EM_DER);
            nav(EM_IZQ);
            nav(EM_ACEPTAR); /* arma */
            t = dibujar_texto(m169, (dir + "/menu_salir_armado_en_1280x720.png").c_str());
            OK(t.find("Are you sure?") != std::string::npos && t.find("Yes, quit") != std::string::npos && t.find("quit the port") != std::string::npos &&
                   *marca_es(t) == 0, "Salir armado:\n%s", t.c_str());
            nav(EM_VOLVER); /* B: no salir; el menú sigue abierto */
            OK(em_abierto() && !em_salir_pedido(), "B con «salir» armado cierra el menú o sale");
            t = dibujar_texto(m169);
            OK(t.find("Are you sure?") == std::string::npos, "B no desarma «salir»");
            nav(EM_ACEPTAR);
            nav(EM_ARRIBA); /* moverse desarma (y mueve) */
            nav(EM_ABAJO);
            t = dibujar_texto(m169);
            OK(t.find("Are you sure?") == std::string::npos, "moverse no desarma «salir»");
            nav(EM_ACEPTAR); /* vuelve a armar … */
            nav(EM_PESTANA_SIG);
            nav(EM_PESTANA_ANT); /* … y cambiar de pestaña desarma */
            t = dibujar_texto(m169);
            OK(em_abierto() && !em_salir_pedido() && t.find("Are you sure?") == std::string::npos, "cambiar de pestaña no desarma «salir»");
            const int idioma = o->idioma;
            tx_idioma(Idioma::es);
            eo_mutables()->idioma = 0;
            nav(EM_ACEPTAR);
            t = dibujar_texto(m169, (dir + "/menu_salir_armado_1280x720.png").c_str());
            OK(t.find("Salir del port") != std::string::npos && t.find("\xc2\xbfSeguro?") != std::string::npos && t.find("S\xc3\xad, salir") != std::string::npos &&
                   t.find("salir del port") != std::string::npos && t.find("Salir") != std::string::npos, "Salir armado en español:\n%s", t.c_str());
            nav(EM_VOLVER);
            tx_idioma(idioma ? Idioma::en : Idioma::es);
            eo_mutables()->idioma = idioma;
            OK(!em_salir_pedido(), "salir pedido sin confirmar");
        }
        nav(EM_ABAJO); /* da la vuelta: idioma */
        nav(EM_ACEPTAR);
        OK(o->idioma == 0 && tx_idioma() == Idioma::es, "la vuelta por abajo no llega a «idioma»");

        /* todas las pestañas y filas, en los dos idiomas, con el registro de texto (lo que de verdad se dibuja) */
        const SobreMarco* marcos[3] = {&m169, &m43, &a};
        static const char* const NOMBRE_P[] = {"visor", "interfaz", "colores", "mandos", "pantalla", "sonido"}; /* el orden de las pestañas */
        constexpr int FILAS_P[] = {12, 2, 13, 0, 4, 6}; /* las de filas() (Mandos: el asistente de pega); T8.17 (C): + efectos y mono; T8.27 (A): «salir», fuera de Interfaz */
        std::string todo[2];
        for (int l = 0; l < 2; l++) {
            tx_idioma(l ? Idioma::en : Idioma::es);
            eo_mutables()->idioma = l;
            nav(EM_PESTANA_ANT); /* Interfaz → Visor */
            for (int p = 0; p < 6; p++) {
                std::string tp;
                /* cada fila seleccionada (su ayuda en el pie): una vuelta entera; T8.27 (A): la vuelta pasa por «Salir del port» (n + 1) */
                for (int k = 0; k < (FILAS_P[p] ? FILAS_P[p] + 1 : 1); k++) {
                    for (const SobreMarco* mm : marcos) {
                        const bool png = k == 0 && mm == &m169;
                        const std::string r = dir + "/menu_" + NOMBRE_P[p] + (l ? "_en" : "_es") + "_1280x720.png";
                        tp += dibujar_texto(*mm, png ? r.c_str() : nullptr);
                    }
                    if (FILAS_P[p]) nav(EM_ABAJO);
                }
                if (l == 1) {
                    std::string sin_pega = tp; /* el asistente de pega no es del menú */
                    for (size_t q; (q = sin_pega.find("(asistente de pega)")) != std::string::npos;) sin_pega.erase(q, 19);
                    const char* mk = marca_es(sin_pega);
                    OK(*mk == 0, "pestaña %s en inglés: lleva «%s»", NOMBRE_P[p], mk);
                }
                todo[l] += std::string("\n==== ") + NOMBRE_P[p] + "\n" + tp;
                nav(EM_PESTANA_SIG);
            }
            nav(EM_PESTANA_SIG); /* Visor → Interfaz */
        }
        OK(todo[0] != todo[1], "el texto del menú no cambia con el idioma");
        for (int l = 0; l < 2; l++) {
            FILE* f = std::fopen((dir + (l ? "/menu_en.txt" : "/menu_es.txt")).c_str(), "wb");
            if (f) std::fwrite(todo[l].data(), 1, todo[l].size(), f), std::fclose(f);
        }
        /* lo que mide cada cadena del menú en cada idioma (px a 1280×720) frente a su sitio: falla si el inglés no cabe donde el español sí */
        if (g_fuente != nullptr) {
            const float ui = m169.ui, ancho = std::min(420.f * ui, m169.img_w - 20.f * ui) - 20.f * ui; /* ANCHO, MARGEN y WindowPadding */
            FILE* f = std::fopen((dir + "/menu_anchos.tsv").c_str(), "wb");
            if (f) std::fprintf(f, "id\tes_px\ten_px\tsitio_px\n");
            int malos = 0;
            for (int i = 0; i < tx_num(); i++) {
                const TextoId id = static_cast<TextoId>(i);
                const std::string nom = tx_nombre(id);
                float px = 11.f * ui, sitio = 0.f;
                if (nom.rfind("em_f_", 0) == 0) sitio = ancho * 0.52f - 8.f * ui;                    /* la columna de las etiquetas */
                else if (nom.rfind("em_a_", 0) == 0 || nom.rfind("em_pie_", 0) == 0) px = 8.5f * ui, sitio = ancho; /* el pie */
                else if (nom.rfind("em_v_", 0) == 0) sitio = ancho * 0.48f - 40.f * ui;             /* la columna de los valores, sin las flechas */
                else continue; /* las pestañas, juntas: abajo */
                const float es = g_fuente->CalcTextSizeA(px, 1e9f, 0.f, tx(id, Idioma::es)).x;
                const float en = g_fuente->CalcTextSizeA(px, 1e9f, 0.f, tx(id, Idioma::en)).x;
                if (f) std::fprintf(f, "%s\t%.0f\t%.0f\t%.0f\n", nom.c_str(), es, en, sitio);
                if (en > sitio + 0.5f && en > es + 0.5f) {
                    malos++;
                    OK(false, "%s: el inglés no cabe (%.0f px; sitio %.0f; el español, %.0f)", nom.c_str(), en, sitio, es);
                }
            }
            /* la fila de las seis pestañas (botones con FramePadding 4 y 3 entre ellos) */
            float pes[2] = {0.f, 0.f};
            for (int l = 0; l < 2; l++)
                for (const TextoId id : {TextoId::em_pestana_visor, TextoId::em_pestana_colores, TextoId::em_pestana_mandos, TextoId::em_pestana_pantalla,
                                         TextoId::em_pestana_sonido, TextoId::em_pestana_interfaz})
                    pes[l] += g_fuente->CalcTextSizeA(11.f * ui, 1e9f, 0.f, tx(id, l ? Idioma::en : Idioma::es)).x + 8.f * ui + 3.f * ui;
            if (f) std::fprintf(f, "(pestañas)\t%.0f\t%.0f\t%.0f\n", pes[0], pes[1], ancho);
            OK(pes[1] <= ancho || pes[1] <= pes[0], "las pestañas en inglés no caben (%.0f px; sitio %.0f)", pes[1], ancho);
            if (f) std::fclose(f);
            std::printf("entreno_menu: anchos de las cadenas del menú en menu_anchos.tsv (%d en inglés no caben donde el español sí)\n", malos);
        }
        tx_idioma(Idioma::es);
        eo_mutables()->idioma = 0;
        /* para el fichero al cerrar: inglés y rojo */
        nav(EM_ACEPTAR); /* idioma: es → en */
        nav(EM_ABAJO);
        nav(EM_DER, 4); /* rojo */
        OK(o->idioma == 1 && o->tema == 4, "Interfaz: en y rojo (%d %d)", o->idioma, o->tema);
        nav(EM_ARRIBA); /* vuelta a «idioma» */
        nav(EM_PESTANA_ANT); /* Interfaz → Visor */
    }
    nav(EM_ARRIBA, 20);
    OK(o->capas == 3, "tras Pantalla no vuelve a Visor");
    nav(EM_PESTANA_ANT); /* LB: de Visor a Sonido (la última; no a Mandos) */
    const int ll2 = ea_llamadas;
    em_nav(0);
    OK(ea_llamadas == ll2, "LB desde Visor va a Mandos (¿no sale Sonido?)");
    nav(EM_PESTANA_ANT); /* de Sonido a Pantalla */
    em_nav(0);
    OK(ea_llamadas == ll2, "LB desde Sonido va a Mandos (¿no sale Pantalla?)");
    nav(EM_PESTANA_ANT); /* y de Pantalla a Mandos */
    em_nav(0);
    OK(ea_llamadas == ll2 + 1, "LB desde Pantalla no va a Mandos");
    nav(EM_PESTANA_SIG, 3); /* Mandos → Pantalla → Sonido → Visor */

    /* 6) cerrar guarda solo si cambió; F8 abre en Mandos */
    OK(leer(ini) == "(no existe)", "se guarda antes de cerrar");
    nav(EM_VOLVER);
    OK(!em_abierto(), "B no cierra");
    const std::string t1 = leer(ini);
    OK(t1.find("capas = cajas, panel\n") != std::string::npos && t1.find("rastro = si\n") != std::string::npos &&
           t1.find("compacto_43 = no\n") != std::string::npos && t1.find("rastro_frames = 6\n") != std::string::npos &&
           t1.find("formato = 16:9\n") != std::string::npos && /* T7.22b (C) */
           t1.find("marcador = estirado\n") != std::string::npos && t1.find("franjas = marco\n") != std::string::npos &&
           t1.find("marco = b.png\n") != std::string::npos && /* T7.24a (A) */
           t1.find("\n[sonido]\n") != std::string::npos && t1.find("volumen = 40\n") != std::string::npos && /* T8.3 (B) */
           t1.find("musica = 80\n") != std::string::npos && t1.find("silencio = si\n") != std::string::npos &&
           t1.find("sin_hueco = si\n") != std::string::npos && t1.find("efectos = 70\n") != std::string::npos && t1.find("mono = si\n") != std::string::npos && /* T8.17 (C) */
           t1.find("\n[interfaz]\n") != std::string::npos && t1.find("\nidioma = en\n") != std::string::npos && /* T8.3b (A) */
           t1.find("\ncolor = rojo\n") != std::string::npos,
       "entreno.ini al cerrar:\n%s", t1.c_str());
    OK(em_nav(EM_ASIGNAR) == 1 && em_abierto(), "F8 no abre");
    const int ll3 = ea_llamadas;
    em_nav(0);
    OK(ea_llamadas == ll3 + 1, "F8 no abre en Mandos");
    nav(EM_ABRIR); /* START cierra; nada cambiado: no se reescribe */
    OK(!em_abierto() && leer(ini) == t1, "cerrar sin cambios reescribe");
    /* RKO (13/11/26 22:01) — T7.24a (sesión con el usuario): F10/START/Back vuelven a la pestaña en que se cerró (aquí, Mandos: se cerró desde F8) */
    {
        const int ll4 = ea_llamadas;
        OK(em_nav(EM_ABRIR) == 1 && em_abierto(), "F10 no abre");
        em_nav(0);
        OK(ea_llamadas == ll4 + 1, "F10 no vuelve a la pestaña en que se cerró (Mandos)");
        nav(EM_ABRIR);
        OK(!em_abierto(), "F10 no cierra");
    }
    /* con el menú cerrado, nada cambia ni se pinta */
    OK(dibujar(m169, c) == 0, "cerrado pinta");

    /* coste (informativo): un frame de ImGui con el menú abierto en Colores, con y sin él (µs de CPU, mediana de 200) */
    {
        em_nav(EM_ABRIR);    /* T7.24a: abre en Mandos, la última */
        nav(EM_PESTANA_SIG, 5); /* Mandos → Pantalla → Sonido (T8.3, B) → Visor → Interfaz (T8.3b) → Colores */
        std::vector<double> con, sin;
        for (int i = 0; i < 400; i++) {
            const bool abierto = i & 1;
            if (abierto != (em_abierto() != 0)) M_alternar();
            const auto t0 = std::chrono::steady_clock::now();
            dibujar(m169, c);
            const double us = std::chrono::duration<double, std::micro>(std::chrono::steady_clock::now() - t0).count();
            (abierto ? con : sin).push_back(us);
        }
        if (em_abierto()) M_alternar();
        std::sort(con.begin(), con.end()), std::sort(sin.begin(), sin.end());
        std::printf("entreno_menu: coste de un frame de ImGui (NewFrame + em_dibujar + Render) a 1280x720: %.1f µs con el menú, "
                    "%.1f µs sin él (medianas)\n", con[con.size() / 2], sin[sin.size() / 2]);
        OK(leer(ini) == t1, "medir el coste reescribe entreno.ini");
    }
    /* RKO (24/11/26 19:37) — T8.27 (A): la pregunta sola (EM_SALIR, Back+Start mantenidos, con el menú cerrado): sin pestañas; abajo y LB/RB no hacen nada;
     * B y START/F10 dicen que no (y no guardan nada); con el menú abierto, EM_SALIR arma la fila de arriba */
    {
        OK(em_nav(EM_SALIR) == 1 && em_abierto() && !em_salir_pedido(), "EM_SALIR no abre la pregunta");
        std::string t = dibujar_texto(m169, (dir + "/menu_salir_dialogo_1280x720.png").c_str());
        /* (aquí, en inglés: «idioma = en» del fichero de antes) */
        OK(t.find("Quit the port?") != std::string::npos && t.find("Yes, quit") != std::string::npos && t.find("Closes the port") != std::string::npos &&
               t.find("Overlay") == std::string::npos && t.find("Colors") == std::string::npos,
           "la pregunta sola:\n%s", t.c_str());
        OK(dibujar(m43, c, (dir + "/menu_salir_dialogo_960x720.png").c_str()) > 0 && c[0] >= m43.img_x - 1 && c[2] <= m43.img_x + m43.img_w + 1,
           "la pregunta, fuera de la imagen");
        nav(EM_ABAJO);
        nav(EM_PESTANA_SIG);
        nav(EM_DER);
        OK(em_abierto() && !em_salir_pedido(), "la pregunta se cierra o sale con abajo/RB/derecha");
        nav(EM_VOLVER);
        OK(!em_abierto() && !em_salir_pedido() && leer(ini) == t1, "B en la pregunta: no cierra, sale o reescribe");
        em_nav(EM_SALIR);
        nav(EM_ABRIR);
        OK(!em_abierto() && !em_salir_pedido(), "START/F10 en la pregunta no dice que no");
        em_nav(EM_ABRIR); /* el menú entero (en Colores), con el foco en una fila … */
        nav(EM_ABAJO, 2);
        em_nav(EM_SALIR); /* … EM_SALIR arma la fila de arriba */
        t = dibujar_texto(m169, (dir + "/menu_salir_mantenido_1280x720.png").c_str());
        OK(em_abierto() && !em_salir_pedido() && t.find("Are you sure?") != std::string::npos && t.find("Colors") != std::string::npos,
           "EM_SALIR con el menú abierto no arma «Salir del port»:\n%s", t.c_str());
        nav(EM_VOLVER); /* no: el menú sigue */
        OK(em_abierto() && !em_salir_pedido(), "B tras EM_SALIR con el menú abierto");
        nav(EM_ABRIR);
        OK(!em_abierto() && leer(ini) == t1, "cerrar tras EM_SALIR reescribe");
    }
    /* RKO (20/11/26 07:02) — T8.17 (C): «Salir del port» de verdad, con el mando: abrir, Interfaz, la última fila, A, A → el menú se cierra, guarda lo
     * cambiado y em_salir_pedido() = 1 (interfaz.cpp sale entonces con exit(0); eso lo prueba salir_menu.py con el juego). T8.27 (A): la fila de arriba */
    {
        OK(!em_salir_pedido(), "salir pedido antes de tiempo");
        em_nav(EM_ABRIR); /* abre en la pestaña en que se cerró (Colores), con el foco en «Salir del port» */
        nav(EM_PESTANA_ANT); /* Colores → Interfaz */
        nav(EM_ABAJO, 2); /* idioma, color */
        nav(EM_DER); /* rojo → naranja: algo que guardar */
        nav(EM_ABAJO); /* salir: de la última fila, a la de arriba */
        nav(EM_ACEPTAR);
        OK(em_abierto() && !em_salir_pedido(), "la primera A sale sin confirmar");
        nav(EM_ACEPTAR);
        OK(!em_abierto() && em_salir_pedido(), "confirmar «salir» no cierra el menú o no lo pide");
        OK(leer(ini).find("\ncolor = naranja\n") != std::string::npos, "salir no guarda entreno.ini:\n%s", leer(ini).c_str());
        OK(em_nav(0) == 0, "tras salir el menú sigue consumiendo");
    }
    ImGui::DestroyContext();
    if (fallos) {
        std::fprintf(stderr, "test_entreno_menu: %d de %d fallan\n", fallos, pruebas);
        return 1;
    }
    std::printf("test_entreno_menu: OK (%d comprobaciones; muestras en %s)\n", pruebas, dir.c_str());
    return 0;
}
