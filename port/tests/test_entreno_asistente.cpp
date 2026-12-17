/* RKO (12/11/26 18:48) — T7.21b (B): el asistente de asignar botones en pantalla (port/src/gfx/entreno_asistente.cpp, ea_*) por la pausa DE VERDAD
 * de la fuente «vivo» (entrada_sdl), sin juego, sin GPU y sin ventana. Un mando virtual de SDL reproduce una tabla (SCON4_MANDO_VIRTUAL);
 * un guion de atajos (SCON4_MANDO_ATAJOS) pausa, abre el menú con «asignar» (F8), navega («m.*») y sigue; un menú mínimo (el de A no
 * hace falta: abre con «asignar»/«menu» y le pasa a la pestaña cada vuelta) aloja ea_dibujar en una ventana de ImGui y, en la pausa
 * del frame 10, compone por software una imagen por paso. Con SCON4_ASISTENTE_VIRTUAL=1 el asistente «pulsa» el mando virtual él mismo
 * en cada paso, con las entradas de SCON4_ASIGNAR_PULSA: aquí A = oeste y B = sur (al revés que el perfil de los virtuales).
 *   1  (frame 10) asigna los 16 pasos y guarda: el mandos.ini sale IGUAL, byte a byte, que el que escribe `scon4-mando asignar
 *      --virtual` con las mismas pulsaciones sobre el mismo fichero de partida; el mando sigue en P1 con el perfil nuevo y, al seguir,
 *      el A de la tabla (sur del virtual) llega al juego como B (frame 150), cuando antes de la pausa era A (frame 5).
 *   2  (frame 20) salta A con «derecha», lo deshace con «izquierda», salta los 16 y descarta: el fichero no cambia.
 *   3  (frame 30) cancela en mitad de la captura (B de otro mando o Esc): el fichero no cambia y el mando vuelve a ser del juego.
 * Uso: test_entreno_asistente CARPETA SCON4-MANDO
 * RKO (15/11/26 12:25) — T8.3b (A): EL IDIOMA. Cada vista nueva que aparece en cualquier pausa se dibuja además en español y en inglés con el
 * registro de texto de ImGui (solo lo que pinta la pestaña) → asistente_es.txt / asistente_en.txt (los mira build/t83b/a/comprobar.py);
 * falla si el inglés lleva letras del español (á, ñ, «»…) o si alguna vista dice lo mismo en los dos idiomas. Las del frame 10 dejan
 * también su imagen en inglés (NN_<vista>_en_1280.png). Lo que va a stderr sigue en español (no se mira aquí). */
#include "entreno.h"
#include "sobre.h"
#include "textos.h" /* T8.3b (A) */

#include "asignacion.h"
#include "entrada_sdl.h"
#include "guion.h"

#include <imgui.h>
#include <imgui_internal.h> /* T8.3b (A): GImGui->LogBuffer */

#include <dirent.h>
#include <sys/stat.h>
#include <sys/wait.h>
#include <unistd.h>

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>

extern "C" void ea_prueba_estado(int* vista, int* paso, int* fase); /* entreno_asistente.cpp, solo pruebas */

namespace {

int fallos = 0;
#define OK(c, ...)                                                                       \
    do {                                                                                 \
        if (!(c)) {                                                                      \
            std::fprintf(stderr, "FALLO %s:%d: ", __FILE__, __LINE__);                   \
            std::fprintf(stderr, __VA_ARGS__);                                           \
            std::fprintf(stderr, "\n");                                                  \
            fallos++;                                                                    \
        }                                                                                \
    } while (0)

ImFont* g_fuente = nullptr;
std::string g_dir;
std::vector<uint8_t> g_gris(640 * 480 * 4, 90);
int g_menu = 0;          /* el menú mínimo, abierto */
uint32_t g_frame = 0;    /* el frame de la pausa (lo da el oyente) */
int g_ultimo[3] = {-1, -1, -1};
int g_compuestas = 0;
int g_vueltas = 0;
std::vector<std::string> g_vistas; /* lo que se ha visto en la pausa del frame 10: «vista.paso.fase» */
std::string g_texto[2];            /* RKO (15/11/26 12:25) — T8.3b (A): el texto dibujado de cada vista nueva, en es y en en */
int g_iguales = 0, g_marcas = 0;   /* vistas con el mismo texto en los dos idiomas; vistas en inglés con letras del español */

SobreMarco marco(float ww, float wh) { /* la imagen 4:3 centrada, como la presenta aurora */
    SobreMarco m{};
    m.win_w = ww, m.win_h = wh;
    m.img_h = std::min(wh, ww * 3.f / 4.f), m.img_w = m.img_h * 4.f / 3.f;
    m.img_x = (ww - m.img_w) * 0.5f, m.img_y = (wh - m.img_h) * 0.5f;
    m.ui = m.img_h / 480.f, m.escena = 6, m.pausado = 1;
    return m;
}

/* un frame de ImGui con una ventana como la del menú (centrada sobre la imagen, letra a 11 px lógicos) y la pestaña «Mandos». RKO (15/11/26
 * 12:45) — T8.3b (A): con `texto`, el registro de lo que la pestaña dibuja como texto */
void frame_imgui(const SobreMarco& m, const char* png, std::string* texto = nullptr) {
    ImGuiIO& io = ImGui::GetIO();
    io.DisplaySize = ImVec2(m.win_w, m.win_h);
    io.DeltaTime = 1.f / 60.f;
    ImGui::NewFrame();
    ImGui::SetNextWindowPos(ImVec2(m.img_x + m.img_w * 0.5f, m.img_y + m.img_h * 0.5f), ImGuiCond_Always, ImVec2(0.5f, 0.5f));
    ImGui::SetNextWindowSize(ImVec2(m.img_w * 0.88f, m.img_h * 0.86f), ImGuiCond_Always);
    ImGui::SetNextWindowBgAlpha(0.9f);
    ImGui::Begin("Entrenamiento (prueba)", nullptr, ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoMove |
                                                      ImGuiWindowFlags_NoSavedSettings);
    if (g_fuente != nullptr) {
        ImGui::PushFont(g_fuente);
        ImGui::SetWindowFontScale(11.f * m.ui / g_fuente->FontSize);
    } else {
        ImGui::SetWindowFontScale(m.ui);
    }
    if (ImGui::BeginTabBar("pestanas")) {
        if (ImGui::BeginTabItem("Visor")) ImGui::EndTabItem();
        if (ImGui::BeginTabItem("Colores")) ImGui::EndTabItem();
        if (ImGui::BeginTabItem("Mandos", nullptr, ImGuiTabItemFlags_SetSelected)) {
            if (texto != nullptr) ImGui::LogToBuffer();
            ea_dibujar(&m);
            if (texto != nullptr) *texto = GImGui->LogBuffer.c_str(), ImGui::LogFinish();
            ImGui::EndTabItem();
        }
        ImGui::EndTabBar();
    }
    if (g_fuente != nullptr) ImGui::PopFont();
    ImGui::End();
    ImGui::Render();
    if (png != nullptr) OK(ss_componer(&m, g_gris.data(), png) == 0, "no se escribe %s", png);
}

/* ------------------------------------------------------------------ el menú mínimo y el oyente de la pausa ---- */
int m_abierto() { return g_menu; }
int m_nav(uint32_t n) {
    if (!g_menu) {
        if (n & (EM_ABRIR | EM_ASIGNAR)) g_menu = 1;
        return 1;
    }
    if ((n & EM_ABRIR) && !ea_capturando()) {
        g_menu = 0;
        return 1;
    }
    return ea_nav(n & ~static_cast<uint32_t>(EM_ABRIR | EM_ASIGNAR));
}
const EntradaSdlMenu MENU = {m_abierto, m_nav};

void oy_atajos(uint32_t, int) {}
void oy_pausa(uint32_t frame) {
    g_frame = frame;
    g_vueltas++;
    if (!g_menu) return;
    int v = 0, p = 0, f = 0;
    ea_prueba_estado(&v, &p, &f);
    const bool nueva = v != g_ultimo[0] || p != g_ultimo[1] || f != g_ultimo[2];
    g_ultimo[0] = v, g_ultimo[1] = p, g_ultimo[2] = f;
    if (nueva) { /* RKO (15/11/26 12:25) — T8.3b (A): la vista en los dos idiomas (y su imagen en inglés, las del frame 10) */
        static const char* const nv[] = {"lista", "preparado", "paso", "revisar", "hecho"};
        const SobreMarco m = marco(1280, 720);
        std::string t[2];
        for (int l = 0; l < 2; l++) {
            tx_idioma(l ? Idioma::en : Idioma::es);
            char b[512];
            if (v == 2) std::snprintf(b, sizeof b, "%s/%02d_paso%02d_en_1280.png", g_dir.c_str(), g_compuestas / 2, p + 1); /* como las de es */
            else std::snprintf(b, sizeof b, "%s/%02d_%s_en_1280.png", g_dir.c_str(), g_compuestas / 2, nv[v]);
            frame_imgui(m, nullptr);
            frame_imgui(m, l == 1 && frame == 10 && (v != 2 || f == ASIG_ARMADO) ? b : nullptr, &t[l]);
            char cab[96];
            std::snprintf(cab, sizeof cab, "\n==== frame %u: %s, paso %d, fase %d\n", frame, nv[v], p + 1, f);
            g_texto[l] += cab + t[l];
        }
        tx_idioma(Idioma::es);
        if (t[0] == t[1]) g_iguales++, std::fprintf(stderr, "FALLO: la vista %s (paso %d) dice lo mismo en los dos idiomas:\n%s\n", nv[v], p + 1, t[1].c_str());
        for (const char* mk : {"\xc3\xa1", "\xc3\xa9", "\xc3\xad", "\xc3\xb3", "\xc3\xba", "\xc3\xb1", "\xc2\xbf", "\xc2\xa1", "\xc2\xab", "\xc2\xbb"})
            if (t[1].find(mk) != std::string::npos) {
                g_marcas++;
                std::fprintf(stderr, "FALLO: la vista %s (paso %d) en inglés lleva «%s»:\n%s\n", nv[v], p + 1, mk, t[1].c_str());
                break;
            }
    }
    if (frame == 10 && nueva) {
        char k[32];
        std::snprintf(k, sizeof k, "%d.%d.%d", v, p, f);
        g_vistas.push_back(k);
        /* una imagen por vista y por paso (en el paso armado, que es el que pide «Pulsa: …»), a 1280×720 y a 960×720 */
        if (v != 2 || f == ASIG_ARMADO) {
            static const char* const nv[] = {"lista", "preparado", "paso", "revisar", "hecho"};
            char b[512];
            for (int t = 0; t < 2; t++) {
                const SobreMarco m = t ? marco(960, 720) : marco(1280, 720);
                /* NN = orden de aparición; los pasos, con su número (paso01 = A … paso16 = C derecha) */
                if (v == 2) std::snprintf(b, sizeof b, "%s/%02d_paso%02d_%s.png", g_dir.c_str(), g_compuestas / 2, p + 1, t ? "960" : "1280");
                else std::snprintf(b, sizeof b, "%s/%02d_%s_%s.png", g_dir.c_str(), g_compuestas / 2, nv[v], t ? "960" : "1280");
                frame_imgui(m, nullptr); /* ImGui no pinta el contenido de una ventana (ni coloca la barra de pestañas) en su primer frame */
                frame_imgui(m, b);
                g_compuestas++;
            }
            return;
        }
    }
    frame_imgui(marco(1280, 720), nullptr); /* las demás vueltas también dibujan (como la ventana de verdad) */
}
const EntradaSdlVisor OYENTE = {oy_atajos, oy_pausa};

/* ------------------------------------------------------------------ ficheros ---- */
std::string leer(const std::string& r) {
    FILE* f = std::fopen(r.c_str(), "rb");
    if (f == nullptr) return "";
    std::string s;
    char b[4096];
    size_t n;
    while ((n = std::fread(b, 1, sizeof b, f)) > 0) s.append(b, n);
    std::fclose(f);
    return s;
}
void escribir(const std::string& r, const std::string& s) {
    FILE* f = std::fopen(r.c_str(), "wb");
    if (f == nullptr) return;
    std::fwrite(s.data(), 1, s.size(), f);
    std::fclose(f);
}

/* `scon4-mando asignar --virtual --fichero INI --paso 3` con el entorno de la prueba (SCON4_ASIGNAR_PULSA); salida → LOG */
int terminal(const char* mando, const std::string& ini, const std::string& log) {
    const pid_t p = fork();
    if (p == 0) {
        FILE* o = std::freopen(log.c_str(), "w", stdout);
        (void)o;
        setenv("SCON4_MANDOS", ini.c_str(), 1);
        execl(mando, mando, "asignar", "--virtual", "--fichero", ini.c_str(), "--paso", "3", static_cast<char*>(nullptr));
        _exit(127);
    }
    int st = 0;
    waitpid(p, &st, 0);
    return WIFEXITED(st) ? WEXITSTATUS(st) : -1;
}

} // namespace

int main(int argc, char** argv) {
    if (argc < 3) {
        std::fprintf(stderr, "uso: test_entreno_asistente CARPETA SCON4-MANDO\n");
        return 2;
    }
    g_dir = argv[1];
    mkdir(g_dir.c_str(), 0777);
    {   /* las imágenes de una pasada anterior, a anterior/ (no pueden pasar por las de esta) */
        const std::string ant = g_dir + "/anterior";
        mkdir(ant.c_str(), 0777);
        if (DIR* d = opendir(g_dir.c_str())) {
            while (const dirent* e = readdir(d)) {
                const std::string n = e->d_name;
                if (n.size() > 4 && n.compare(n.size() - 4, 4, ".png") == 0) std::rename((g_dir + "/" + n).c_str(), (ant + "/" + n).c_str());
            }
            closedir(d);
        }
    }
    const std::string ini = g_dir + "/mandos.ini", ini_t = g_dir + "/mandos_terminal.ini", tabla = g_dir + "/tabla.tsv";
    const std::string previo = "# RKO — mandos.ini de la prueba entreno_asistente: estas líneas tienen que quedar igual\n"
                               "[general]\nsocd = neutro   # comentario en línea\n\n"
                               "[perfil \"otro\"]   # otro mando\ndispositivo = 1234:5678\nA = sur\n\n# --- al final, el nuevo ---\n";
    escribir(ini, previo);
    escribir(ini_t, previo);
    /* A = oeste y B = sur; lo demás, lo canónico */
    setenv("SCON4_ASIGNAR_PULSA", "oeste,sur,este,norte,rb,lt,rt,start,izq.arriba,izq.abajo,izq.izquierda,izq.derecha,"
                                  "der.arriba,der.abajo,der.izquierda,der.derecha", 1);
    setenv("SCON4_ASISTENTE_VIRTUAL", "1", 1);
    {   /* el guion: tres pausas (cabecera). Mientras el asistente captura, las «m.*» pasan al momento (saltar, deshacer, cancelar) y lo
         * demás espera a que acabe: el «nada» de detrás de «Empezar» deja que se capturen los 16 pasos antes de «Guardar» */
        std::string s = "10:pausa,10:asignar,10:m.aceptar,10:m.aceptar,10:nada,10:m.aceptar,10:nada,10:m.aceptar,10:menu,10:pausa,"
                        "20:pausa,20:asignar,20:m.aceptar,20:m.aceptar,20:m.der,20:m.izq";
        for (int k = 0; k < ASIG_PASOS; k++) s += ",20:m.der";
        s += ",20:nada,20:m.volver,20:m.volver,20:menu,20:pausa,"
             "30:pausa,30:asignar,30:m.aceptar,30:m.aceptar,30:m.arriba,30:m.abajo,30:m.volver,30:nada,30:menu,30:pausa";
        setenv("SCON4_MANDO_ATAJOS", s.c_str(), 1);
    }
    {   /* la tabla: el mando virtual 1 en reposo, con A pulsado en los frames 5 y 150 */
        FILE* f = std::fopen(tabla.c_str(), "w");
        OK(f != nullptr, "no se escribe %s", tabla.c_str());
        if (f == nullptr) return 1;
        std::fprintf(f, "# RKO — tabla de test_entreno_asistente\n");
        for (uint32_t fr = 0; fr < 200; fr++) {
            GcPad p[4];
            EntradaFila e;
            gc_reposo(&p[0], 1);
            for (int k = 1; k < 4; k++) gc_reposo(&p[k], 0);
            if (fr == 5 || fr == 150) p[0].boton |= GC_A;
            gc_fila(p, &e);
            guion_escribir_fila(f, fr, &e);
        }
        std::fclose(f);
    }

    /* la terminal, con las mismas pulsaciones sobre una copia del mismo fichero (lo que tiene que salir) */
    const int rt = terminal(argv[2], ini_t, g_dir + "/terminal.out");
    OK(rt == 0, "scon4-mando asignar --virtual salió con %d (mira %s/terminal.out)", rt, g_dir.c_str());

    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO();
    io.IniFilename = nullptr, io.LogFilename = nullptr;
    io.Fonts->AddFontDefault();
    for (const char* r : {"/usr/share/fonts/liberation/LiberationSans-Regular.ttf", "/usr/share/fonts/TTF/DejaVuSans.ttf",
                          "/usr/share/fonts/noto/NotoSans-Regular.ttf", "/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf"}) {
        struct stat st;
        ImFontConfig cfg;
        cfg.OversampleH = 2, cfg.OversampleV = 2;
        if (stat(r, &st) == 0 && (g_fuente = io.Fonts->AddFontFromFileTTF(r, 30.f, &cfg, io.Fonts->GetGlyphRangesDefault())) != nullptr) {
            std::printf("entreno_asistente: imágenes con %s\n", r);
            break;
        }
    }
    unsigned char* atlas = nullptr;
    int aw = 0, ah = 0;
    io.Fonts->GetTexDataAsRGBA32(&atlas, &aw, &ah);
    io.Fonts->SetTexID((ImTextureID)1);
    io.BackendFlags |= ImGuiBackendFlags_RendererHasVtxOffset;

    EntradaConfig c;
    std::memset(&c, 0, sizeof c);
    c.mandos = ini.c_str();
    c.virtual_tabla = tabla.c_str();
    c.ritmo = 0, c.pausa = 1, c.solo_virtuales = 1;
    OK(entrada_sdl_iniciar(&c) == 0, "entrada_sdl_iniciar");
    entrada_sdl_registrar_oyente(&OYENTE, 0);
    entrada_sdl_registrar_menu(&MENU);

    std::string tras1;
    GcPad P[4];
    for (uint32_t fr = 0; fr < 200; fr++) {
        static const uint32_t motor[4] = {0, 0, 0, 0};
        EntradaFila e;
        entrada_sdl_fila(fr, motor, &e);
        gc_de_fila(&e, P);
        if (fr == 5) OK((P[0].boton & (GC_A | GC_B)) == GC_A, "frame 5 (antes): el A de la tabla no llega como A (%04x)", P[0].boton);
        if (fr == 11) {
            tras1 = leer(ini);
            const Perfil* q = nullptr;
            const Identidad* id = entrada_sdl_puerto(1, &q);
            OK(id != nullptr && q != nullptr && !std::strcmp(q->nombre, "scon4 mando virtual 1"),
               "tras guardar: el mando del puerto 1 no tiene el perfil nuevo (%s)", q != nullptr ? q->nombre : "ninguno");
            OK(tras1 == leer(ini_t), "el mandos.ini de la pantalla no es el de la terminal (diff %s %s)", ini.c_str(), ini_t.c_str());
            OK(tras1.rfind(previo, 0) == 0, "el principio del fichero ha cambiado");
            OK(tras1.find("A = oeste\nB = sur\n") != std::string::npos, "el perfil no lleva A = oeste y B = sur");
        }
        if (fr == 21) OK(leer(ini) == tras1, "tras descartar, el fichero ha cambiado");
        if (fr == 31) {
            OK(leer(ini) == tras1, "tras cancelar, el fichero ha cambiado");
            EntradaSdlDisp d[4];
            const int n = entrada_sdl_dispositivos(d, 4);
            OK(n == 1 && !entrada_sdl_del_asistente_id(d[0].id) && d[0].puerto == 1, "tras cancelar, el mando sigue del asistente o sin puerto");
        }
        if (fr == 150) OK((P[0].boton & (GC_A | GC_B)) == GC_B, "frame 150 (después): el A de la tabla (sur) no llega como B (%04x)", P[0].boton);
    }
    /* por dónde ha pasado la pausa del frame 10: lista, preparado, los 16 pasos (reposo y armado), revisar, hecho, lista */
    std::string vistas;
    for (const auto& v : g_vistas) vistas += v + " ";
    std::printf("entreno_asistente: pausa del frame 10: %s\n", vistas.c_str());
    int armados = 0;
    bool revisar = false, hecho = false;
    for (const auto& v : g_vistas) {
        armados += v.rfind("2.", 0) == 0 && v.size() > 2 && v.back() == '0' + ASIG_ARMADO;
        revisar |= v.rfind("3.", 0) == 0, hecho |= v.rfind("4.", 0) == 0;
    }
    OK(armados == ASIG_PASOS && revisar && hecho, "la pausa del frame 10 no ha pasado por los 16 pasos, revisar y hecho (%s)", vistas.c_str());
    OK(g_compuestas >= 2 * (ASIG_PASOS + 4), "solo %d imágenes compuestas", g_compuestas);
    /* RKO (15/11/26 12:25) — T8.3b (A): el texto de cada vista en los dos idiomas */
    for (int l = 0; l < 2; l++) escribir(g_dir + (l ? "/asistente_en.txt" : "/asistente_es.txt"), g_texto[l]);
    OK(!g_texto[1].empty() && g_iguales == 0 && g_marcas == 0, "idioma: %d vistas iguales en es y en, %d en inglés con letras del español (asistente_en.txt)",
       g_iguales, g_marcas);
    /* (el rótulo grande «Pulsa: …» va con AddText, fuera del registro de ImGui: lo cubre el catálogo, test_textos) */
    OK(g_texto[1].find("Map a controller's buttons") != std::string::npos && g_texto[1].find("Step 1 of 16") != std::string::npos &&
           g_texto[1].find("Review the mapping") != std::string::npos && g_texto[1].find("Done") != std::string::npos &&
           g_texto[1].find("Discarded: nothing was saved.") != std::string::npos && g_texto[1].find("Canceled: nothing was saved.") != std::string::npos,
       "al inglés del asistente le falta alguna vista (asistente_en.txt)");
    OK(g_texto[0].find("Asignar los botones de un mando") != std::string::npos && g_texto[0].find("Paso 1 de 16") != std::string::npos &&
           g_texto[0].find("Descartado: no se ha guardado nada.") != std::string::npos,
       "al español del asistente le falta alguna vista (asistente_es.txt)");
    std::printf("entreno_asistente: %d vueltas de pausa, %d imágenes en %s\n", g_vueltas, g_compuestas, g_dir.c_str());
    ImGui::DestroyContext();
    SDL_Quit();
    std::printf("entreno_asistente: %s (%d fallos)\n", fallos ? "FALLA" : "OK", fallos);
    return fallos ? 1 : 0;
}
